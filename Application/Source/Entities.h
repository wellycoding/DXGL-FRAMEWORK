#pragma once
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

class Entity {
public:
	Entity();
	~Entity();

	void __init__pos(int posX, int posY, int listY, int type);
	void __init__bush(int bush, int type);
	void __init__log(int posX, int posY, int listY, int type, int rotation);
	void __init__paper(int posX, int posY, int listY, int rotation);

	Vector3 getTreeArrayInfo(int idx);
	int getTreeMaxSize();

	const static int MAX_SIZE = 222;
	int entityPos[3][MAX_SIZE];
	int logPos[4][MAX_SIZE / 10];
	int type;
	int bushTypeData[1000];
	float treeRadius = 1.5f;

	const static int MAX_PAPER_SIZE = 8; 
	int paperPos[3][MAX_PAPER_SIZE];
};

