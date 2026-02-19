#pragma once
#include <glm\glm.hpp>
#include <glm\gtc\matrix_transform.hpp>
#include <glm\gtc\type_ptr.hpp>
#include <glm\gtc\matrix_inverse.hpp>
#include "Vector3.h"
bool CollisionSkybox(float limitVal, glm::vec3 playerPos);
//bool CollisionSkyboxCircle(Vector3 axisLimit, Vector3 playerPos, float radius);
bool CollisionCircleToPoint(glm::vec3 pos, float radius, glm::vec3 secondPos);
void ResolveCircleToPoint(glm::vec3 &pos, float radius, glm::vec3 &secondPos);
void ResolveCollisionSkybox(Vector3 &skybox, glm::vec3 &playerPos);
bool OverlapCircleToAABB(glm::vec3& pos1, glm::vec3 pos2, float width, float depth, float radius);
void ResolveCircleToAABB(glm::vec3& pos1, glm::vec3 pos2, float width, float depth, float radii);
bool CollisionCircleToCircle(glm::vec3 c1, float r1, glm::vec3 c2, float r2);
void ResolveCircleToCircle(glm::vec3 c1, float r1, glm::vec3& c2, float r2);

// player hitbox
const int hitboxLength = 3;