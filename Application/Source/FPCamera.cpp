#include "FPCamera.h"
#include "KeyboardController.h"
#include "CollisionDetection.h"
#include "MouseController.h"
#include <iostream>
using std::cout;
using std::endl;
//Include GLFW
#include <GLFW/glfw3.h>

FPCamera::FPCamera() : isDirty(false)
{
	this->position = glm::vec3(0, 0, 0);
	this->target = glm::vec3(0, 0, 0);
	this->up = glm::vec3(0, 1, 0);
	this->right = glm::vec3(1, 0, 0);
}

FPCamera::~FPCamera()
{
}

void FPCamera::Init(glm::vec3 position, glm::vec3 target, glm::vec3 up, glm::vec3 right)
{
	this->position = position;
	this->target = target;
	this->up = up;
	this->right = right;
	this->isDirty = true;
	this->view = glm::normalize(target - position);
	cCottage = false;
	Refresh();
}

void FPCamera::Reset()
{
}

void FPCamera::Update(double dt)
{
	static bool firstMouse = true;
	static float lastX = 0.0f;
	static float lastY = 0.0f;
	static const float ROTATE_SPEED = 100.0f;
	static const float ZOOM_SPEED = 50.0f;
	glm::vec3 cameraPos = GetCameraPos();
	if (isDirty) {
		target = position + view; // rebuild target from forward vector
		right = glm::normalize(glm::cross(view, up));
		up = glm::normalize(glm::cross(right, view)); // keep orthogonal
		isDirty = false;
	}


	mouseX = MouseController::GetInstance()->GetMousePositionX();
	mouseY = MouseController::GetInstance()->GetMousePositionY();
	float offsetPosXR = position.x + hitboxLength;
	float offsetPosXL = position.x - hitboxLength;
	float offsetPosZR = position.z + hitboxLength;
	float offsetPosZL = position.z - hitboxLength;

	if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_W)) {
		position += view * ZOOM_SPEED * static_cast<float>(dt);
		target += view * ZOOM_SPEED * static_cast<float>(dt);
		isDirty = true;
	}
	if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_S)) {
		position -= view * ZOOM_SPEED * static_cast<float>(dt);
		target -= view * ZOOM_SPEED * static_cast<float>(dt);
		isDirty = true;
	}
	if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_D)) {
		position += right * ZOOM_SPEED * static_cast<float>(dt);
		target += right * ZOOM_SPEED * static_cast<float>(dt);
		isDirty = true;
	}
	if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_A)) {
		position -= right * ZOOM_SPEED * static_cast<float>(dt);
		target -= right * ZOOM_SPEED * static_cast<float>(dt);
		isDirty = true;
	}


	else if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_LEFT)) {
		float angle = ROTATE_SPEED * static_cast<float>(dt);

		glm::mat4 yaw = glm::rotate(
			glm::mat4(1.f),
			glm::radians(angle),
			glm::vec3(up.x, up.y, up.z)
		);

		glm::vec3 rotatedView = yaw * glm::vec4(view, 0.f);
		target = position + rotatedView;

		isDirty = true;
	}
	else if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_RIGHT)) {
		float angle = -ROTATE_SPEED * static_cast<float>(dt);

		glm::mat4 yaw = glm::rotate(
			glm::mat4(1.f),
			glm::radians(angle),
			glm::vec3(up.x, up.y, up.z)
		);

		glm::vec3 rotatedView = yaw * glm::vec4(view, 0.f);
		target = position + rotatedView;

		isDirty = true;
	}
	else if(KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_UP)) {
		right.y = 0; // Right vector should not point any y direction
		
		float angle = ROTATE_SPEED * static_cast<float>(dt);
		glm::mat4 pitch = glm::rotate(
			glm::mat4(1.f), 
			glm::radians(angle), 
			glm::vec3(right.x, right.y, right.z)
		); 

		glm::vec3 rotatedView = pitch * glm::vec4(view, 0.f);
		target = position + rotatedView;
		isDirty = true;
	}
	else if (KeyboardController::GetInstance()->IsKeyDown(GLFW_KEY_DOWN)) {
		right.y = 0; // Right vector should not point any y direction

		float angle = -ROTATE_SPEED * static_cast<float>(dt);
		glm::mat4 pitch = glm::rotate(
			glm::mat4(1.f),
			glm::radians(angle),
			glm::vec3(right.x, right.y, right.z)
		);

		glm::vec3 rotatedView = pitch * glm::vec4(view, 0.f);
		target = position + rotatedView;
		isDirty = true;
	}

	if (firstMouse)
	{
		lastX = (float)mouseX;
		lastY = (float)mouseY;
		firstMouse = false;
	}

	float xOffset = lastX - (float)mouseX;
	float yOffset = (float)mouseY - lastY;
	lastX = (float)mouseX;
	lastY = (float)mouseY;

	if (xOffset != 0.0f)
	{
		float angle = xOffset * SENSITIVITY * static_cast<float>(dt);

		glm::mat4 yaw = glm::rotate(
			glm::mat4(1.f),
			glm::radians(angle),
			up
		);

		glm::vec3 rotatedView = yaw * glm::vec4(view, 0.f);
		view = glm::normalize(rotatedView);
		target = position + view;

		isDirty = true;
	}

	this->Refresh();
}


void FPCamera::Refresh()
{
	if (!this->isDirty) return;
	target = position + view; // keep target in sync
	right = glm::normalize(glm::cross(view, up));
	up = glm::normalize(glm::cross(right, view)); // keep orthogonal
	isDirty = false;
}


float FPCamera::GetCameraX() {
	return position.x;
}

float FPCamera::GetCameraZ() {
	return position.z;
}

glm::vec3 FPCamera::GetCameraPos() {
	return position;
}

bool FPCamera::GetcCottage() {
	return cCottage;
}