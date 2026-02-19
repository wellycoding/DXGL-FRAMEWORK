#include "SceneWIU.h"
#include "GL\glew.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// GLM Headers
#include <glm\glm.hpp>
#include <glm\gtc\matrix_transform.hpp>
#include <glm\gtc\type_ptr.hpp>
#include <glm\gtc\matrix_inverse.hpp>

//Include GLFW
#include <GLFW/glfw3.h>

#include "shader.hpp"
#include "Application.h"
#include "MeshBuilder.h"
#include "KeyboardController.h"
#include "LoadTGA.h"
#include "Light.h"
#include "FPCamera.h"
#include "Player.h"
#include "CollisionDetection.h"
#include "Entities.h"
#include <cstdlib>
using std::cout;
using std::endl;
using std::to_string;

SceneWIU::SceneWIU()
{
}

SceneWIU::~SceneWIU()
{
}

void SceneWIU::Init()
{
	// Set background color to dark blue
	glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

	//Enable depth buffer and depth testing
	glEnable(GL_DEPTH_TEST);

	//Enable back face culling
	glEnable(GL_CULL_FACE);

	//Default to fill mode
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	// Generate a default VAO for now
	glGenVertexArrays(1, &m_vertexArrayID);
	glBindVertexArray(m_vertexArrayID);

	// Load the shader programs
	//m_programID = LoadShaders("Shader//Shading.vertexshader", "Shader//Lightsource.fragmentshader");
	//m_programID = LoadShaders("Shader//Texture.vertexshader", "Shader//Texture.fragmentshader");
	m_programID = LoadShaders("Shader//Texture.vertexshader", "Shader//Text.fragmentshader");
	glUseProgram(m_programID);

	// Get a handle for our "MVP" uniform
	m_parameters[U_MVP] = glGetUniformLocation(m_programID, "MVP");
	m_parameters[U_MODELVIEW] = glGetUniformLocation(m_programID, "MV");
	m_parameters[U_MODELVIEW_INVERSE_TRANSPOSE] = glGetUniformLocation(m_programID, "MV_inverse_transpose");
	m_parameters[U_MATERIAL_AMBIENT] = glGetUniformLocation(m_programID, "material.kAmbient");
	m_parameters[U_MATERIAL_DIFFUSE] = glGetUniformLocation(m_programID, "material.kDiffuse");
	m_parameters[U_MATERIAL_SPECULAR] = glGetUniformLocation(m_programID, "material.kSpecular");
	m_parameters[U_MATERIAL_SHININESS] = glGetUniformLocation(m_programID, "material.kShininess");
	m_parameters[U_LIGHT0_TYPE] = glGetUniformLocation(m_programID, "lights[0].type");
	m_parameters[U_LIGHT0_POSITION] = glGetUniformLocation(m_programID, "lights[1].position_cameraspace");
	m_parameters[U_LIGHT0_COLOR] = glGetUniformLocation(m_programID, "lights[0].color");
	m_parameters[U_LIGHT0_POWER] = glGetUniformLocation(m_programID, "lights[0].power");
	m_parameters[U_LIGHT0_KC] = glGetUniformLocation(m_programID, "lights[0].kC");
	m_parameters[U_LIGHT0_KL] = glGetUniformLocation(m_programID, "lights[0].kL");
	m_parameters[U_LIGHT0_KQ] = glGetUniformLocation(m_programID, "lights[0].kQ");
	m_parameters[U_LIGHT0_SPOTDIRECTION] = glGetUniformLocation(m_programID, "lights[0].spotDirection");
	m_parameters[U_LIGHT0_COSCUTOFF] = glGetUniformLocation(m_programID, "lights[0].cosCutoff");
	m_parameters[U_LIGHT0_COSINNER] = glGetUniformLocation(m_programID, "lights[0].cosInner");
	m_parameters[U_LIGHT0_EXPONENT] = glGetUniformLocation(m_programID, "lights[0].exponent");
	m_parameters[U_LIGHT1_TYPE] = glGetUniformLocation(m_programID, "lights[1].type");
	m_parameters[U_LIGHT1_POSITION] = glGetUniformLocation(m_programID, "lights[1].position_cameraspace");
	m_parameters[U_LIGHT1_COLOR] = glGetUniformLocation(m_programID, "lights[1].color");
	m_parameters[U_LIGHT1_POWER] = glGetUniformLocation(m_programID, "lights[1].power");
	m_parameters[U_LIGHT1_KC] = glGetUniformLocation(m_programID, "lights[1].kC");
	m_parameters[U_LIGHT1_KL] = glGetUniformLocation(m_programID, "lights[1].kL");
	m_parameters[U_LIGHT1_KQ] = glGetUniformLocation(m_programID, "lights[1].kQ");
	m_parameters[U_LIGHT1_SPOTDIRECTION] = glGetUniformLocation(m_programID, "lights[1].spotDirection");
	m_parameters[U_LIGHT1_COSCUTOFF] = glGetUniformLocation(m_programID, "lights[1].cosCutoff");
	m_parameters[U_LIGHT1_COSINNER] = glGetUniformLocation(m_programID, "lights[1].cosInner");
	m_parameters[U_LIGHT1_EXPONENT] = glGetUniformLocation(m_programID, "lights[1].exponent");
	m_parameters[U_LIGHTENABLED] = glGetUniformLocation(m_programID, "lightEnabled");
	m_parameters[U_NUMLIGHTS] = glGetUniformLocation(m_programID, "numLights");
	m_parameters[U_COLOR_TEXTURE_ENABLED] = glGetUniformLocation(m_programID, "colorTextureEnabled");
	m_parameters[U_COLOR_TEXTURE] = glGetUniformLocation(m_programID, "colorTexture");
	m_parameters[U_TEXT_ENABLED] = glGetUniformLocation(m_programID, "textEnabled");
	m_parameters[U_TEXT_COLOR] = glGetUniformLocation(m_programID, "textColor");

	srand(static_cast<unsigned int>(time(0)));
	// Initialise camera properties
	struct position {
		int x = 15;
		int y = 0;
		int z = 15;
	};
	position Position;
	camera.Init(glm::vec3(Position.x, Position.y, Position.z), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1.5f));
	gameWidth = 50.0f;

	// Init VBO here
	for (int i = 0; i < NUM_GEOMETRY; ++i)
	{
		meshList[i] = nullptr;
	}
	for (int b = 0; b < (gameWidth * skyboxSize + 50); b++) {
		int randBushInt = rand() % 5;
		tree.__init__bush(b, randBushInt);
	} 
	for (int t = 0; t < tree.MAX_SIZE; t++) {
		int randX = rand() % 75 * (skyboxSize / 2);
		int randZ = rand() % 75 * (skyboxSize / 2);
		int randType = rand() % 4;
		if (randX != 80 && randZ != 120) {
			tree.__init__pos(randX, randZ, t, randType);
		}
	}
	for (int p = 0; p < tree.MAX_PAPER_SIZE; p++) {
		int randX = rand() % 75 * (skyboxSize / 2);
		int randZ = rand() % 75 * (skyboxSize / 2);
		int randRot = rand() % 5;
		int rotation;
		switch (randRot) {
		case(0):
			rotation = 0;
			break;
		case(1):
			rotation = 90;
			break;
		case(2):
			rotation = 180;
			break;
		case(3):
			rotation = 45;
			break;
		case(4):
			rotation = 135;
			break;
		default:
			cout << "Unable to rotate object." << endl;
		}
		tree.__init__paper(randX, randZ, p, rotation);
	}
	for (int t = 0; t < tree.MAX_SIZE; t++) {
		int randX = rand() % 75 * (skyboxSize);
		int randZ = rand() % 75 * (skyboxSize);
		int randType = rand() % 2;
		int rotation = rand() % 2;
		if (rotation == 0) {
			tree.__init__log(randX, randZ, t, randType, 90);
		}
		else {
			tree.__init__log(randX, randZ, t, randType, 180);
		}

	}
	pRadius = 2.5f;
	Mesh::SetMaterialLoc(
		m_parameters[U_MATERIAL_AMBIENT],
		m_parameters[U_MATERIAL_DIFFUSE],
		m_parameters[U_MATERIAL_SPECULAR],
		m_parameters[U_MATERIAL_SHININESS]
	);

	meshList[GEO_AXES] = MeshBuilder::GenerateAxes("Axes", 10000.f, 10000.f, 10000.f);
	meshList[GEO_SPHERE] = MeshBuilder::GenerateSphere("Sun", glm::vec3(1.f, 1.f, 1.f), 1.f, 16, 16);
	meshList[GEO_PLAYER] = MeshBuilder::GenerateSphere("Player", glm::vec3(1.f, 1.f, 1.f), 1.f, 3, 3);
	meshList[GEO_PLANE] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 10.f);
	meshList[GEO_UI] = MeshBuilder::GenerateQuad("UIBox", glm::vec3(1.f, 1.f, 1.f));
	meshList[GEO_UI]->textureID = LoadTGA("Image//color.tga");
	meshList[GEO_MAPUI] = MeshBuilder::GenerateQuad("MAPUIBox", glm::vec3(1.f, 1.f, 1.f));
	meshList[GEO_MAPUI]->textureID = LoadTGA("Image//map.tga");
	// SKybox 
	meshList[GEO_LEFT] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_LEFT]->textureID = LoadTGA("Image//LeftBox.tga");
	meshList[GEO_RIGHT] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_RIGHT]->textureID = LoadTGA("Image//RightBox.tga");
	meshList[GEO_BOTTOM] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_BOTTOM]->textureID = LoadTGA("Image//BottomBox.tga");
	meshList[GEO_TOP] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_TOP]->textureID = LoadTGA("Image//TopBox.tga");
	meshList[GEO_BACK] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_BACK]->textureID = LoadTGA("Image//BackBox.tga");
	meshList[GEO_FRONT] = MeshBuilder::GenerateQuad("Plane", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_FRONT]->textureID = LoadTGA("Image//FrontBox.tga");
	meshList[GEO_TEXT] = MeshBuilder::GenerateText("text", 16, 16);
	meshList[GEO_TEXT]->textureID = LoadTGA("Image//font.tga");
	meshList[GEO_WIN] = MeshBuilder::GenerateQuad("Win", glm::vec3(1.f, 1.f, 1.f), 100.f);
	meshList[GEO_WIN]->textureID = LoadTGA("Image//win.tga");

	meshList[GEO_MODEL] = MeshBuilder::GenerateOBJHTML("model1", "Models//house_type01.obj", "Models//house_type01.mtl");
	meshList[GEO_MODEL2] = MeshBuilder::GenerateOBJHTML("model2", "Models//cottage_obj.obj", "Models//cottage_obj.mtl");
	meshList[GEO_MODEL2]->textureID = LoadTGA("Image//cottage_diffuse.tga");
	meshList[GEO_TREE] = MeshBuilder::GenerateOBJHTML("tree1", "Models//tree_1.obj", "Models//tree_1.mtl");
	meshList[GEO_TREENEW] = MeshBuilder::GenerateOBJHTML("tree_1", "Models//tree1.obj", "Models//tree1.mtl");
	meshList[GEO_TREE2] = MeshBuilder::GenerateOBJHTML("tree2", "Models//tree_2.obj", "Models//tree_2.mtl");
	meshList[GEO_TREE3] = MeshBuilder::GenerateOBJHTML("tree1", "Models//tree2_1obj.obj", "Models//tree2_1obj.mtl");
	meshList[GEO_TREE4] = MeshBuilder::GenerateOBJHTML("tree2", "Models//tree2_2obj.obj", "Models//tree2_2obj.mtl");
	meshList[GEO_FLOWER] = MeshBuilder::GenerateOBJHTML("flower", "Models//redflower.obj", "Models//redflower.mtl");

	meshList[GEO_GRASS] = MeshBuilder::GenerateOBJHTML("grass", "Models//grass.obj", "Models//grass.mtl");
	meshList[GEO_BUSH1] = MeshBuilder::GenerateOBJHTML("bush1", "Models//bush_1obj.obj", "Models//bush_1obj.mtl");
	meshList[GEO_BUSH2] = MeshBuilder::GenerateOBJHTML("bush2", "Models//bush_2obj.obj", "Models//bush_2obj.mtl");
	meshList[GEO_BUSH3] = MeshBuilder::GenerateOBJHTML("bush3", "Models//bush_3obj.obj", "Models//bush_3obj.mtl");
	meshList[GEO_BUSH4] = MeshBuilder::GenerateOBJHTML("bush4", "Models//bush_4obj.obj", "Models//bush_4obj.mtl");
	meshList[GEO_ROCK] = MeshBuilder::GenerateOBJHTML("rock", "Models//rock.obj", "Models//rock.mtl");
	meshList[GEO_LOG] = MeshBuilder::GenerateOBJHTML("log", "Models//log.obj", "Models//log.mtl");
	meshList[GEO_LOG2] = MeshBuilder::GenerateOBJHTML("log2", "Models//log2.obj", "Models//log2.mtl");
	meshList[GEO_ROCKNEW] = MeshBuilder::GenerateOBJHTML("rocknew", "Models//rocknew.obj", "Models//rocknew.mtl");
	meshList[GEO_PAPER] = MeshBuilder::GenerateOBJHTML("paper", "Models//paper.obj", "Models//paper.mtl");
	meshList[GEO_GHOST] = MeshBuilder::GenerateOBJHTML("ghost", "Models//ghostNew.obj", "Models//ghostNew.mtl");

	glm::mat4 projection = glm::perspective(45.0f, 4.0f / 3.0f, 0.1f, 1000.0f);
	projectionStack.LoadMatrix(projection);
	lightPower = 0;
	glUniform1i(m_parameters[U_NUMLIGHTS], 2);

	light[0].position = glm::vec3(0, 5, 0);
	light[0].color = glm::vec3(1, 1, 1);
	light[0].type = Light::LIGHT_POINT;
	light[0].power = 0.75f;
	light[0].kC = 1.f;
	light[0].kL = 0.01f;
	light[0].kQ = 0.001f;
	light[0].cosCutoff = 35.f;
	light[0].cosInner = 30.f;
	light[0].exponent = 3.f;
	light[0].spotDirection = glm::vec3(0.f, 1.f, 0.f);

	light[1].position = glm::vec3(0, 25, 0);
	light[1].color = glm::vec3(1, 1, 1);
	light[1].type = Light::LIGHT_DIRECTIONAL;
	light[1].power = lightPower;
	light[1].kC = 1.f;
	light[1].kL = 0.01f;
	light[1].kQ = 0.001f;
	light[1].cosCutoff = 45.f;
	light[1].cosInner = 30.f;
	light[1].exponent = 3.f;
	light[1].spotDirection = glm::vec3(0.f, 1.f, 0.f);

	glUniform3fv(m_parameters[U_LIGHT0_COLOR], 1, &light[0].color.r);
	glUniform1i(m_parameters[U_LIGHT0_TYPE], light[0].type);
	glUniform1f(m_parameters[U_LIGHT0_POWER], light[0].power);
	glUniform1f(m_parameters[U_LIGHT0_KC], light[0].kC);
	glUniform1f(m_parameters[U_LIGHT0_KL], light[0].kL);
	glUniform1f(m_parameters[U_LIGHT0_KQ], light[0].kQ);
	glUniform1f(m_parameters[U_LIGHT0_COSCUTOFF], cosf(glm::radians<float>(light[0].cosCutoff)));
	glUniform1f(m_parameters[U_LIGHT0_COSINNER], cosf(glm::radians<float>(light[0].cosInner)));
	glUniform1f(m_parameters[U_LIGHT0_EXPONENT], light[0].exponent);

	glUniform3fv(m_parameters[U_LIGHT1_COLOR], 1, &light[1].color.r);
	glUniform1i(m_parameters[U_LIGHT1_TYPE], light[1].type);
	glUniform1f(m_parameters[U_LIGHT1_POWER], light[1].power);
	glUniform1f(m_parameters[U_LIGHT1_KC], light[1].kC);
	glUniform1f(m_parameters[U_LIGHT1_KL], light[1].kL);
	glUniform1f(m_parameters[U_LIGHT1_KQ], light[1].kQ);
	glUniform1f(m_parameters[U_LIGHT1_COSCUTOFF], cosf(glm::radians<float>(light[1].cosCutoff)));
	glUniform1f(m_parameters[U_LIGHT1_COSINNER], cosf(glm::radians<float>(light[1].cosInner)));
	glUniform1f(m_parameters[U_LIGHT1_EXPONENT], light[1].exponent);


		if (light[0].type == Light::LIGHT_DIRECTIONAL) {

		}
		else if (light[0].type == Light::LIGHT_SPOT) {
			glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[0].position, 1);
			glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
			glm::vec3 spotDirection_cameraspace = viewStack.Top() * glm::vec4(light[0].spotDirection, 0);
			glUniform3fv(m_parameters[U_LIGHT0_SPOTDIRECTION], 1, glm::value_ptr(spotDirection_cameraspace));
		}
		else {
			// for point light
			glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[0].position, 1);
			glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));

		}

		if (light[1].type == Light::LIGHT_DIRECTIONAL) {

		}
		else if (light[1].type == Light::LIGHT_SPOT) {
			glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[1].position, 1);
			glUniform3fv(m_parameters[U_LIGHT1_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
			glm::vec3 spotDirection_cameraspace = viewStack.Top() * glm::vec4(light[1].spotDirection, 0);
			glUniform3fv(m_parameters[U_LIGHT1_SPOTDIRECTION], 1, glm::value_ptr(spotDirection_cameraspace));
		}
		else {
			glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[1].position, 1);
			glUniform3fv(m_parameters[U_LIGHT1_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));

		}
	
	win = false;
	cutscene = false;
	enableLight = true;
	showCoord = false;
	paperYOffset = 3;
	numPage = 0;
	ghostPos = glm::vec3(270, (player.pos.y - 15), 250);
	previousPos = camera.position;
	previousRight = camera.right;
	previousView = camera.view;

}

void SceneWIU::Update(double dt)
{
	HandleKeyPress();
	if (win) return;
	if (KeyboardController::GetInstance()->IsKeyPressed('Z')) {
		camera.Init(glm::vec3(player.pos.x, player.pos.y, player.pos.z), glm::vec3(0, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1.5f));
	}

	if (maxFlashes == 3) {
		flashing = false;
		maxFlashes = 0;
	}
	if (rand() % 10000 < 23 && maxFlashes < 3) {
		flashing = !flashing; // toggle flashing mode on/off
	}

	if (flashing) {
		flashTimer += dt;
		if (flashTimer > 0.2f) {
			flashOn = !flashOn;  // toggle ON/OFF
			maxFlashes++;
			flashTimer = 0.f;
		}
		lightPower = flashOn ? 10.f : 0.f;

	}
	else {
		lightPower = 0.f; // off when not flashing
	}

	glUniform1f(m_parameters[U_LIGHT1_POWER], lightPower);


	if (KeyboardController::GetInstance()->IsKeyDown('I'))
		light[0].position.z -= static_cast<float>(dt) * 5.f;
	if (KeyboardController::GetInstance()->IsKeyDown('K'))
		light[0].position.z += static_cast<float>(dt) * 5.f;
	if (KeyboardController::GetInstance()->IsKeyDown('J'))
		light[0].position.x -= static_cast<float>(dt) * 5.f;
	if (KeyboardController::GetInstance()->IsKeyDown('L'))
		light[0].position.x += static_cast<float>(dt) * 5.f;
	if (KeyboardController::GetInstance()->IsKeyDown('O'))
		light[0].position.y -= static_cast<float>(dt) * 5.f;
	if (KeyboardController::GetInstance()->IsKeyDown('P'))
		light[0].position.y += static_cast<float>(dt) * 5.f;

	float temp = 1.f / dt;
	fps = glm::round(temp * 100.f) / 100.f;
	glm::vec3 cameraPos = camera.GetCameraPos();

	if (KeyboardController::GetInstance()->IsKeyPressed('C')) {
		showCoord = !showCoord;
	}


	for (int ct = 0; ct < tree.MAX_SIZE; ct++) {
		glm::vec3 treePos(tree.entityPos[0][ct], 0, tree.entityPos[1][ct]);
		glm::vec3 camPos(camera.position.x, 0, camera.position.z);

		if (CollisionCircleToCircle(treePos, tree.treeRadius, camPos, pRadius)) {
			ResolveCircleToCircle(treePos, tree.treeRadius, camPos, pRadius);
			camera.position.x = camPos.x;
			camera.position.z = camPos.z;
		}
	
	}


	float limit = 350.0f - hitboxLength;
	if (camera.position.x > limit) camera.position.x = limit;
	if (camera.position.x < 0) camera.position.x = 0;
	if (camera.position.z > limit) camera.position.z = limit;
	if (camera.position.z < 0) camera.position.z = 0;

	if (camera.target.x > limit) camera.target.x = limit;
	if (camera.target.x < 0) camera.target.x = 0;
	if (camera.target.z > limit) camera.target.z = limit;
	if (camera.target.z < 0) camera.target.z = 0;

	glm::vec3 cottagePos = glm::vec3(camera.cottageX, 0, camera.cottageZ);
	if (OverlapCircleToAABB(camera.position, cottagePos, 60, 40, pRadius)) {
		camera.cCottage = true;
		ResolveCircleToAABB(camera.position, cottagePos, 60, 40, pRadius);
	}
	else {
		camera.cCottage = false;
	}

	for (int p = 0; p < tree.MAX_PAPER_SIZE; p++) {
		glm::vec3 paperLoc = glm::vec3(tree.paperPos[0][p], paperYOffset, tree.paperPos[1][p]);
		if (OverlapCircleToAABB(camera.position, paperLoc, 5, 10, pRadius)) {
			if (KeyboardController::GetInstance()->IsKeyPressed('E')) {
				numPage++;
				tree.paperPos[0][p] = -100;
				tree.paperPos[1][p] = -100;
				cout << numPage << endl;
			}
		}
	}


	camera.Update(dt);
}

void SceneWIU::RenderMesh(Mesh* mesh, bool enableLight)
{
	glm::mat4 MVP = projectionStack.Top() * viewStack.Top() * modelStack.Top();
	glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE, glm::value_ptr(MVP));

	glm::mat4 modelView = viewStack.Top() * modelStack.Top();
	glUniformMatrix4fv(m_parameters[U_MODELVIEW], 1, GL_FALSE, glm::value_ptr(modelView));

	if (enableLight) {
		glm::mat4 modelView_inverse_transpose = glm::inverseTranspose(modelView);
		glUniformMatrix4fv(m_parameters[U_MODELVIEW_INVERSE_TRANSPOSE], 1, GL_FALSE,
			glm::value_ptr(modelView_inverse_transpose));

		// load material
		glUniform3fv(m_parameters[U_MATERIAL_AMBIENT], 1, &mesh->material.kAmbient.r);
		glUniform3fv(m_parameters[U_MATERIAL_DIFFUSE], 1, &mesh->material.kDiffuse.r);
		glUniform3fv(m_parameters[U_MATERIAL_SPECULAR], 1, &mesh->material.kSpecular.r);
		glUniform1f(m_parameters[U_MATERIAL_SHININESS], mesh->material.kShininess);
	}

	if (mesh->textureID > 0) {
		glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 1);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mesh->textureID);
		glUniform1i(m_parameters[U_COLOR_TEXTURE], 0);
	}
	else {
		glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 0);
	}

	glUniform1i(m_parameters[U_LIGHTENABLED], enableLight ? 1 : 0);

	mesh->Render();

	if (mesh->textureID > 0) {
		glBindTexture(GL_TEXTURE_2D, 0);
	}
}

void SceneWIU::Render()
{
	// Clear color buffer every frame
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Load view matrix stack and set it with camera position, target position and up direction
	viewStack.LoadIdentity();
	viewStack.LookAt(
		camera.position.x, camera.position.y, camera.position.z,
		camera.target.x, camera.target.y, camera.target.z,
		camera.up.x, camera.up.y, camera.up.z
	);

	// Load identity matrix into the model stack
	modelStack.LoadIdentity();

	if (light[0].type == Light::LIGHT_DIRECTIONAL)
	{
		glm::vec3 lightDir(light[0].position.x, light[0].position.y, light[0].position.z);
		glm::vec3 lightDirection_cameraspace = viewStack.Top() * glm::vec4(lightDir, 0);
		glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightDirection_cameraspace));
	}
	else if (light[0].type == Light::LIGHT_SPOT)
	{
		// Calculate the light position in camera space
		glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[0].position, 1);
		glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
	}
	else {
		// Calculate the light position in camera space
		glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[0].position, 1);
		glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
	}

	modelStack.PushMatrix();
	RenderMesh(meshList[GEO_AXES], true);
	modelStack.PopMatrix();

	if (light[1].type == Light::LIGHT_DIRECTIONAL)
	{
		glm::vec3 lightDir(light[1].position.x, light[1].position.y, light[1].position.z);
		glm::vec3 lightDirection_cameraspace = viewStack.Top() * glm::vec4(lightDir, 0);
		glUniform3fv(m_parameters[U_LIGHT1_POSITION], 1, glm::value_ptr(lightDirection_cameraspace));
	}
	else if (light[1].type == Light::LIGHT_SPOT)
	{
		// Calculate the light position in camera space
		glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[1].position, 1);
		glUniform3fv(m_parameters[U_LIGHT1_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
	}
	else {
		// Calculate the light position in camera space
		glm::vec3 lightPosition_cameraspace = viewStack.Top() * glm::vec4(light[0].position, 1);
		glUniform3fv(m_parameters[U_LIGHT0_POSITION], 1, glm::value_ptr(lightPosition_cameraspace));
	}

	modelStack.PushMatrix();
	RenderSkybox();
	modelStack.PopMatrix();
	float cottageX = 345;
	float cottageZ = 45;
	modelStack.PushMatrix();
	meshList[GEO_MODEL2]->material.kAmbient = glm::vec3(0.1f, 0.1f, 0.1f);
	meshList[GEO_MODEL2]->material.kDiffuse = glm::vec3(0.5f, 0.5f, 0.5f);
	meshList[GEO_MODEL2]->material.kSpecular = glm::vec3(0.9f, 0.9f, 0.9f);
	modelStack.Translate(cottageX, eyeLevel, cottageZ);
	modelStack.Rotate(90, 0, 1, 0);
	RenderMesh(meshList[GEO_MODEL2], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	//modelStack.Translate(cottageX - 75, eyeLevel, cottageZ);
	modelStack.Translate(cottageX - 15, eyeLevel + 8, cottageZ);
	modelStack.Scale(2.5f, 2.5f, 2.5f);
	modelStack.Rotate(-90, 0, 1, 0);
	RenderText(meshList[GEO_TEXT], "Pages collected: " + to_string(numPage), glm::vec3(0.7f, 0.4f, 0.15f));
	modelStack.PopMatrix();

	int rSize = 25;
	for (int rockX = 0; rockX < gameWidth * skyboxSize; rockX += rSize) {

		modelStack.PushMatrix();
		modelStack.Translate(rockX, eyeLevel, -rSize);
		modelStack.Scale(rSize, rSize, rSize);
		RenderMesh(meshList[GEO_ROCK], true);
		modelStack.PopMatrix();
	}
	for (int rockZ = 0; rockZ < gameWidth * skyboxSize; rockZ += rSize) {
		modelStack.PushMatrix();
		modelStack.Translate(-rSize, eyeLevel, rockZ);
		modelStack.Scale(rSize, rSize, rSize);
		RenderMesh(meshList[GEO_ROCK], true);
		modelStack.PopMatrix();
	}
	int bushIdx = 0;
	for (int bushx = -20; bushx < gameWidth * skyboxSize; bushx += 17.5f) {
		for (int bushz = -20; bushz < gameWidth * skyboxSize; bushz += 17.5f) {
			modelStack.PushMatrix();
			modelStack.Translate(bushx, eyeLevel - 2.5f, bushz);
			modelStack.Scale(2, 2, 2);
			if (tree.bushTypeData[bushIdx] == 0) {
				RenderMesh(meshList[GEO_BUSH1], true);
			}
			else if (tree.bushTypeData[bushIdx] == 1) {
				RenderMesh(meshList[GEO_BUSH2], true);
			}
			else if (tree.bushTypeData[bushIdx] == 2) {
				RenderMesh(meshList[GEO_BUSH3], true);
			}
			else if (tree.bushTypeData[bushIdx] == 3) {
				RenderMesh(meshList[GEO_BUSH4], true);
			}
			modelStack.PopMatrix();
			bushIdx++;
		}
	}
	for (int grassx = 0; grassx < gameWidth * skyboxSize; grassx += 15) {
		for (int grassz = 0; grassz < gameWidth * skyboxSize; grassz += 15) {
			modelStack.PushMatrix();
			modelStack.Translate(grassx, eyeLevel, grassz);
			modelStack.Scale(3, 3, 3);
			RenderMesh(meshList[GEO_GRASS], true);
			modelStack.PopMatrix();
		}
	}

	for (int t = 0; t < tree.MAX_SIZE; t++) {
		modelStack.PushMatrix();
		modelStack.Translate(tree.entityPos[0][t], eyeLevel, tree.entityPos[1][t]);
		if (tree.entityPos[2][t] == 0) {
			RenderMesh(meshList[GEO_TREENEW], true);
		}
		else if (tree.entityPos[2][t] == 1) {
			RenderMesh(meshList[GEO_TREE], true);
		}
		else if (tree.entityPos[2][t] == 2) {
			RenderMesh(meshList[GEO_TREE2], true);
		}
		else if (tree.entityPos[2][t] == 3) {
			RenderMesh(meshList[GEO_TREE3], true);
		}
		modelStack.PopMatrix();
	}
	for (int r = 0; r < tree.MAX_SIZE; r++) {
		modelStack.PushMatrix();
		modelStack.Translate(tree.logPos[0][r], eyeLevel + 1.5, tree.logPos[1][r]);
		modelStack.Rotate(tree.logPos[3][r], 1, 0, 0);
		if (tree.logPos[2][r] == 0) {
			RenderMesh(meshList[GEO_LOG], true);
		}
		else if (tree.logPos[2][r] == 1) {
			RenderMesh(meshList[GEO_LOG2], true);
		}
		modelStack.PopMatrix();
	}
	for (int p = 0; p < tree.MAX_PAPER_SIZE; p++) {
		modelStack.PushMatrix();
		modelStack.Translate(tree.paperPos[0][p], eyeLevel + paperYOffset + 2, tree.paperPos[1][p]);
		modelStack.Rotate(tree.paperPos[2][p], 0, 1, 0);
		modelStack.Scale(0.025f, 0.025f, 0.025f);
		RenderMesh(meshList[GEO_PAPER], true);
		modelStack.PopMatrix();

		modelStack.PushMatrix();
		modelStack.Translate(tree.paperPos[0][p], eyeLevel + paperYOffset, tree.paperPos[1][p]);
		modelStack.Rotate(tree.paperPos[2][p], 0, 1, 0);
		modelStack.Scale(2.5f, 2.5f, 2.5f);
		RenderText(meshList[GEO_TEXT], "E", glm::vec3(0.85f, 0.7f, 0.7f));
		modelStack.PopMatrix();
	}

	int mapx = screenWidth - ui.width / 2;
	int mapy = screenHeight - ui.height / 2;
	float offset = 25.5f;
	std::string temp("FPS:" + to_string(fps));
	RenderTextOnScreen(meshList[GEO_TEXT], temp.substr(0, 9), glm::vec3(0, 1, 0), 40, 0, 0);
	if (showCoord) {
		std::string coordX("Coordinate X: " + to_string(camera.GetCameraX()));
		RenderTextOnScreen(meshList[GEO_TEXT], coordX.substr(0, 20), glm::vec3(1, 0, 0), 25, 0, screenHeight - 25);
		std::string coordZ("Coordinate Z: " + to_string(camera.GetCameraZ()));
		RenderTextOnScreen(meshList[GEO_TEXT], coordZ.substr(0, 20), glm::vec3(0, 0, 1), 25, 0, screenHeight - (25 * 2 - 1));
	}
	if (camera.cCottage) {
		if (numPage != tree.MAX_PAPER_SIZE) {
			RenderTextOnScreen(meshList[GEO_TEXT], "You didn't collect enough pages", glm::vec3(1, 0, 0), 35, 0, 0);
		}
		else if (numPage == tree.MAX_PAPER_SIZE) {
			win = true;
		}
	}
	float darkDegree = 0.85f;
	RenderTextOnScreen(meshList[GEO_TEXT], "Pages: " + to_string(numPage) + "/" + to_string(tree.MAX_PAPER_SIZE), glm::vec3(darkDegree, darkDegree, darkDegree), 30, screenWidth / 2 - 125, screenHeight - 85);
	RenderMeshOnScreen(meshList[GEO_MAPUI], mapx, mapy, ui.width, ui.height, 0);
	RenderMeshOnScreen(meshList[GEO_SPHERE], 
		(mapx - camera.GetCameraZ() / 3) + ui.width / 2 - offset, 
		(mapy - camera.GetCameraX() / 3) + ui.height / 2 - offset, 3, 3, 0);
	if (numPage == tree.MAX_PAPER_SIZE) RenderTextOnScreen(meshList[GEO_TEXT], "You have collected all pages!", glm::vec3(0.8f, 0.8f, 0.8f), 25, 0, screenHeight - 135);
	if (win) {
		RenderMeshOnScreen(meshList[GEO_WIN], 400, 300, 8, 7, 180);
	}

}

void SceneWIU::RenderSkybox() {
	int offsetY = 45;

	modelStack.PushMatrix();
	modelStack.Translate(0.f, offsetY + gameWidth * (skyboxSize / 2), -(gameWidth * (skyboxSize)));
	modelStack.Rotate(0, 0, 0, 1);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_FRONT], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	modelStack.Translate(0.f, offsetY + gameWidth * (skyboxSize / 2), gameWidth * (skyboxSize));
	modelStack.Rotate(-180, 0, 1, 0);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_BACK], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	modelStack.Translate(0.f, offsetY + gameWidth * (skyboxSize), 0.f);
	modelStack.Rotate(90, 1, 0, 0);
	modelStack.Rotate(90, 0, 0, 1);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_TOP], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	modelStack.Translate(0.f, offsetY + -gameWidth, 0.f);
	modelStack.Rotate(-90, 1, 0, 0);
	modelStack.Rotate(90, 0, 0, 1);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_BOTTOM], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	modelStack.Translate(-gameWidth * (skyboxSize), offsetY + gameWidth * (skyboxSize / 2), 0.f);
	modelStack.Rotate(90, 0, 1, 0);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_LEFT], false);
	modelStack.PopMatrix();

	modelStack.PushMatrix();
	modelStack.Translate(gameWidth * (skyboxSize), offsetY + gameWidth * (skyboxSize / 2), 0.f);
	modelStack.Rotate(-90, 0, 1, 0);
	modelStack.Scale(skyboxSize, skyboxSize, skyboxSize);
	RenderMesh(meshList[GEO_RIGHT], false);
	modelStack.PopMatrix();

}

void SceneWIU::RenderText(Mesh* mesh, std::string text, glm::vec3 color)
{
	if (!mesh || mesh->textureID <= 0) //Proper error check
		return;
	// Enable blending
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	// Disable back face culling
	glDisable(GL_CULL_FACE);
	glUniform1i(m_parameters[U_TEXT_ENABLED], 1);
	glUniform3fv(m_parameters[U_TEXT_COLOR], 1, &color.r);
	glUniform1i(m_parameters[U_LIGHTENABLED], 0);
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 1);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mesh->textureID);
	glUniform1i(m_parameters[U_COLOR_TEXTURE], 0);
	for (unsigned i = 0; i < text.length(); ++i)
	{
		glm::mat4 characterSpacing = glm::translate(glm::mat4(1), glm::vec3(i * 0.1f, 0, 0));
		glm::mat4 MVP = projectionStack.Top() * viewStack.Top() * modelStack.Top() * (characterSpacing);
		glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE, glm::value_ptr(MVP));
		mesh->Render((unsigned)text[i] * 6, 6);
	}
	glBindTexture(GL_TEXTURE_2D, 0);
	glUniform1i(m_parameters[U_TEXT_ENABLED], 0);
	glEnable(GL_CULL_FACE);
	glDisable(GL_BLEND);
}

void SceneWIU::Exit()
{
	// Cleanup VBO here
	for (int i = 0; i < NUM_GEOMETRY; ++i)
	{
		if (meshList[i])
		{
			delete meshList[i];
		}
	}
	glDeleteVertexArrays(1, &m_vertexArrayID);
	glDeleteProgram(m_programID);
}

void SceneWIU::RenderMeshOnScreen(Mesh* mesh, float x, float y, float sizex, float sizey, float angleDeg)
{
	glDisable(GL_DEPTH_TEST);
	glm::mat4 ortho = glm::ortho(0.f, screenWidth, 0.f, screenHeight, -100.f, 100.f); // dimension of screen UI
	projectionStack.PushMatrix();
	projectionStack.LoadMatrix(ortho);
	viewStack.PushMatrix();
	viewStack.LoadIdentity(); //No need camera for ortho mode
	modelStack.PushMatrix();
	modelStack.LoadIdentity();
	modelStack.Translate(x, y, 0);
	modelStack.Scale(sizex, sizey, 1);
	modelStack.Rotate(angleDeg, 0, 0, 1);
	RenderMesh(mesh, false); //UI should not have light
	projectionStack.PopMatrix();
	viewStack.PopMatrix();
	modelStack.PopMatrix();
	glEnable(GL_DEPTH_TEST);
}

void SceneWIU::RenderTextOnScreen(Mesh* mesh, std::string text, glm::vec3 color, float size, float x, float y)
{
	if (!mesh || mesh->textureID <= 0) //Proper error check
		return;
	// Enable blending
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_DEPTH_TEST);
	glm::mat4 ortho = glm::ortho(0.f, screenWidth, 0.f, screenHeight, -100.f, 100.f); // dimension of screen UI
	projectionStack.PushMatrix();
	projectionStack.LoadMatrix(ortho);
	viewStack.PushMatrix();
	viewStack.LoadIdentity(); //No need camera for orthomode
	modelStack.PushMatrix();
	modelStack.LoadIdentity(); //Reset modelStack
	modelStack.Translate(x, y, 0);
	modelStack.Scale(size, size, size);
	glUniform1i(m_parameters[U_TEXT_ENABLED], 1);
	glUniform3fv(m_parameters[U_TEXT_COLOR], 1, &color.r);
	glUniform1i(m_parameters[U_LIGHTENABLED], 0);
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 1);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mesh->textureID);
	glUniform1i(m_parameters[U_COLOR_TEXTURE], 0);

	for (unsigned i = 0; i < text.length(); ++i)
	{
		glm::mat4 characterSpacing = glm::translate(
			glm::mat4(1.f),
			glm::vec3(0.5f + i * 1.0f, 0.5f, 0)
		);
		glm::mat4 MVP = projectionStack.Top() *
			viewStack.Top() * modelStack.Top() * characterSpacing;
		glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE,
			glm::value_ptr(MVP));
		mesh->Render((unsigned)text[i] * 6, 6);
	}
	glBindTexture(GL_TEXTURE_2D, 0);
	glUniform1i(m_parameters[U_TEXT_ENABLED], 0);
	projectionStack.PopMatrix();
	viewStack.PopMatrix();
	modelStack.PopMatrix();
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
}

void SceneWIU::HandleKeyPress()
{
	if (KeyboardController::GetInstance() -> IsKeyPressed(GLFW_KEY_TAB))
	{
		if (light[0].type == Light::LIGHT_POINT) {
			light[0].type = Light::LIGHT_DIRECTIONAL;
		}
		else {
			light[0].type = Light::LIGHT_POINT;
		}
		glUniform1i(m_parameters[U_LIGHT0_TYPE],
			light[0].type);
	}
	if (KeyboardController::GetInstance()->IsKeyPressed(0x31))
	{
		// Key press to enable culling
		glEnable(GL_CULL_FACE);
	}
	if (KeyboardController::GetInstance()->IsKeyPressed(0x32))
	{
		// Key press to disable culling
		glDisable(GL_CULL_FACE);
	}
	if (KeyboardController::GetInstance()->IsKeyPressed(0x33))
	{
		// Key press to enable fill mode for the polygon
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); //default fill mode
	}
	if (KeyboardController::GetInstance()->IsKeyPressed(0x34))
	{
		// Key press to enable wireframe mode for the polygon
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); //wireframe mode
	}

	if (KeyboardController::GetInstance()->IsKeyPressed(VK_SPACE))
	{
		// Change to black background
		glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	}

	if (KeyboardController::GetInstance()->IsKeyPressed(GLFW_KEY_0))
	{
		// Toggle light on or off
	/*	enableLight = !enableLight;*/

		if (light[0].power <= 0.1f)
			light[0].power = 1.f;
		else
			light[0].power = 0.1f;
		glUniform1f(m_parameters[U_LIGHT0_POWER], light[0].power);
	}
}
