#ifndef SCENE_WIU_H
#define SCENE_WIU_H

#include "Scene.h"
#include "Mesh.h"
#include "AltAzCamera.h"
#include "MatrixStack.h"
#include "Light.h"
#include "Vector3.h"
#include "FPCamera.h"
#include "Player.h"
#include "Entities.h"

class SceneWIU : public Scene
{
public:

	enum GEOMETRY_TYPE
	{
		GEO_AXES,
		GEO_SPHERE,
		GEO_PLAYER,
		GEO_CUBE,
		GEO_PLANE,
		GEO_MODEL,
		GEO_MODEL2,
		GEO_MODEL3,
		GEO_TEXT,
		GEO_UI,
		GEO_MAPUI,
		GEO_LEFT,
		GEO_RIGHT,
		GEO_TOP,
		GEO_BOTTOM,
		GEO_FRONT,
		GEO_BACK,
		GEO_TREE,
		GEO_TREE2,
		GEO_TREE3,
		GEO_TREE4,
		GEO_TREENEW,
		GEO_GRASS,
		GEO_BUSH1,
		GEO_BUSH2,
		GEO_BUSH3,
		GEO_BUSH4,
		GEO_ROCK,
		GEO_LOG,
		GEO_LOG2,
		GEO_FLOWER,
		GEO_ROCKNEW,
		GEO_PAPER,
		GEO_GHOST,
		GEO_WIN,
		NUM_GEOMETRY,
	};

	enum UNIFORM_TYPE
	{
		U_MVP = 0,
		U_MODELVIEW,
		U_MODELVIEW_INVERSE_TRANSPOSE,
		U_MATERIAL_AMBIENT,
		U_MATERIAL_DIFFUSE,
		U_MATERIAL_SPECULAR,
		U_MATERIAL_SHININESS,
		U_LIGHT0_TYPE,
		U_LIGHT0_POSITION,
		U_LIGHT0_COLOR,
		U_LIGHT0_POWER,
		U_LIGHT0_KC,
		U_LIGHT0_KL,
		U_LIGHT0_KQ,
		U_LIGHT0_SPOTDIRECTION,
		U_LIGHT0_COSCUTOFF,
		U_LIGHT0_COSINNER,
		U_LIGHT0_EXPONENT,
		U_LIGHT1_TYPE,
		U_LIGHT1_POSITION,
		U_LIGHT1_COLOR,
		U_LIGHT1_POWER,
		U_LIGHT1_KC,
		U_LIGHT1_KL,
		U_LIGHT1_KQ,
		U_LIGHT1_SPOTDIRECTION,
		U_LIGHT1_COSCUTOFF,
		U_LIGHT1_COSINNER,
		U_LIGHT1_EXPONENT,
		U_NUMLIGHTS,
		U_COLOR_TEXTURE_ENABLED,
		U_COLOR_TEXTURE,
		U_LIGHTENABLED,
		U_TEXT_ENABLED,
		U_TEXT_COLOR,
		U_TOTAL,
	};

	SceneWIU();
	~SceneWIU();

	virtual void Init();
	virtual void Update(double dt);
	virtual void Render();
	virtual void Exit();

private:
	void RenderSkybox();
	void HandleKeyPress();
	void RenderMesh(Mesh* mesh, bool enableLight);
	void RenderMeshOnScreen(Mesh* mesh, float x, float y, float sizex, float sizey, float angleDeg);
	void RenderText(Mesh* mesh, std::string text, glm::vec3 color);
	void RenderTextOnScreen(Mesh* mesh, std::string text, glm::vec3 color, float size, float x, float y);

	unsigned m_vertexArrayID;
	Mesh* meshList[NUM_GEOMETRY];

	unsigned m_programID;
	unsigned m_parameters[U_TOTAL];

	struct UI {
		float height = 150;
		float width = 150;
	};
	UI ui;

	const float screenHeight = 600.f;
	const float screenWidth = 800.f;

	//AltAzCamera camera;
	FPCamera camera;
	int projType = 1; // fix to 0 for orthographic, 1 for projection
	glm::vec3 ghostPos;
	MatrixStack modelStack, viewStack, projectionStack;

	static const int NUM_LIGHTS = 2;
	Light light[NUM_LIGHTS];
	bool enableLight;
	float gameWidth;
	float flashTimer = 0.f;
	bool flashOn = false;
	bool flashing = false;
	int maxFlashes = 0;
	float pRadius;
	float paperYOffset;
	bool win;
	bool cutscene;
	glm::vec3 previousPos;
	glm::vec3 previousRight;
	glm::vec3 previousView;
	glm::vec3 previousTarget;
	glm::vec3 previousUp;

	Player player;
	Entity tree;

	float eyeLevel = -5.f;
	const float skyboxSize = 7.f;
	float fps = 0;
	int lightPower = 3;
	bool showCoord;
	int numPage;
};
#endif