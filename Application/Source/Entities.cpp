
#include "GL\glew.h"

// GLM Headers
#include <glm\glm.hpp>
#include <glm\gtc\matrix_transform.hpp>
#include <glm\gtc\type_ptr.hpp>
#include <glm\gtc\matrix_inverse.hpp>

//Include GLFW
#include <GLFW/glfw3.h>

#include "shader.hpp"
#include "Vector3.h"
#include "Entities.h"

Entity::Entity()
{
	for (int y = 0; y < MAX_SIZE; y++) {
		for (int x = 0; x < 2; x++) {
			entityPos[x][y] = -1;
		}
	}

	//for (int y = 0; y < MAX_PAPER_SIZE; y++) {
	//	for (int x = 0; x < 2; x++) {
	//		secondaryEntityPos[x][y] = -1;
	//	}
	//}
}

Entity::~Entity()
{
}

void Entity::__init__pos(int posX, int posY, int listY, int type)
{
	entityPos[0][listY] = posX;
	entityPos[1][listY] = posY;
	entityPos[2][listY] = type;
}

void Entity::__init__bush(int bush, int type) {
	bushTypeData[bush] = type;
}

void Entity::__init__log(int posX, int posY, int listY, int type, int rotation) {
	logPos[0][listY] = posX;
	logPos[1][listY] = posY;
	logPos[2][listY] = type;
	logPos[3][listY] = rotation;
}

void Entity::__init__paper(int posX, int posY, int listY, int rotation) {
	paperPos[0][listY] = posX;
	paperPos[1][listY] = posY;
	paperPos[2][listY] = rotation;
}

Vector3 Entity::getTreeArrayInfo(int idx) {
	return Vector3(entityPos[0][idx], entityPos[1][idx], entityPos[2][idx]);
}

int Entity::getTreeMaxSize() {
	return MAX_SIZE;
}