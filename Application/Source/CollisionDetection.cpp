#include "CollisionDetection.h"
#include <iostream>

bool CollisionSkybox(float limitVal, glm::vec3 playerPos) {
	float offsetPosXR = playerPos.x + hitboxLength;
	float offsetPosXL = playerPos.x - hitboxLength;
	float offsetPosZR = playerPos.z + hitboxLength;
	float offsetPosZL = playerPos.z - hitboxLength;

	if (offsetPosXR >= limitVal) return true;  // right wall
	if (offsetPosXL <= -limitVal) return true;  // left wall
	if (offsetPosZR >= limitVal) return true;  // front wall
	if (offsetPosZL <= -limitVal) return true;  // back wall

	return false;
}

//bool CollisionSkyboxCircle(Vector3 axisLimit, Vector3 playerPos, float radius) {
//	if (playerPos.x + radius >= axisLimit.x || playerPos.x - radius <= axisLimit.x
//		|| playerPos.z + radius >= axisLimit.z || playerPos.z - radius <= axisLimit.z) {
//		return true;
//	}
//	return false;
//
//}
void ResolveCollisionSkybox(Vector3 &skybox, glm::vec3 &playerPos) {
	if (playerPos.x > skybox.x - hitboxLength) {
		playerPos.x = skybox.x - hitboxLength;
	}
	else if (playerPos.x < -skybox.x + hitboxLength) {
		playerPos.x = -skybox.x + hitboxLength;
	}

	if (playerPos.z > skybox.z - hitboxLength) {
		playerPos.z = skybox.z - hitboxLength;
	}
	else if (playerPos.z < -skybox.z + hitboxLength) {
		playerPos.z = -skybox.z + hitboxLength;
	}
}

bool CollisionCircleToPoint(glm::vec3 circleCenter, float radius, glm::vec3 point) {
	float dx = point.x - circleCenter.x;
	float dz = point.z - circleCenter.z;
	float distanceSquared = dx * dx + dz * dz;

	return distanceSquared <= radius * radius;
}

void ResolveCircleToPoint(glm::vec3 &pos, float radius, glm::vec3 &secondPos) {
	float dx = secondPos.x - pos.x;
	float dy = secondPos.z - pos.z;
	float distSq = dx * dx + dy * dy;

	if (distSq < radius * radius) {
		float dist = sqrt(distSq);

		// Exit function when 0 divide 0
		if (dist == 0.0f) {
			secondPos.x = pos.x + radius;
			secondPos.z = pos.z;
			return;
		}

		float nx = dx / dist;
		float ny = dy / dist;

		secondPos.x = pos.x + nx * radius;
		secondPos.z = pos.z + ny * radius;
	}

}

bool OverlapCircleToAABB(glm::vec3& pos1, glm::vec3 pos2, float width, float depth, float radius) {
	bool insideX = pos1.x > pos2.x - width / 2  && pos1.x < pos2.x + width / 2;
	bool insideZ = pos1.z > pos2.z - depth / 2  && pos1.z < pos2.z + depth / 2;

	if (insideX && insideZ) {
		return true;
	}
	return false;

}


void ResolveCircleToAABB(glm::vec3& pos1, glm::vec3 pos2, float width, float depth, float radii) {
	int offSet = 7;
	float overlapLeft = pos1.x - (pos2.x - width / 2 + offSet);
	float overlapRight = (pos2.x + width / 2 + offSet) - pos1.x;
	float overlapBottom = pos1.z - (pos2.z - depth / 2 + offSet);
	float overlapTop = (pos2.z + depth / +offSet) - pos1.z;

	float minOverlap = std::min({ overlapLeft, overlapRight, overlapBottom, overlapTop });

	if (minOverlap == overlapLeft) {
		pos1.x = pos2.x - width / 2 - radii;
	}
	else if (minOverlap == overlapRight) {
		pos1.x = pos2.x + width / 2 + radii;
	}
	else if (minOverlap == overlapBottom) {
		pos1.z = pos2.z - depth / 2 - radii;
	}
	else {
		pos1.z = pos2.z + depth / 2 + radii;
	}
}

bool CollisionCircleToCircle(glm::vec3 c1, float r1, glm::vec3 c2, float r2) {
	float dx = c2.x - c1.x;
	float dz = c2.z - c1.z;
	float distSq = dx * dx + dz * dz;
	float radiusSum = r1 + r2;
	return distSq <= radiusSum * radiusSum;
}

void ResolveCircleToCircle(glm::vec3 c1, float r1, glm::vec3& c2, float r2) {
	float dx = c2.x - c1.x;
	float dz = c2.z - c1.z;
	float distSq = dx * dx + dz * dz;

	float radiusSum = r1 + r2;

	if (distSq < radiusSum * radiusSum) {
		float dist = sqrt(distSq);

		if (dist == 0.0f) {
			// Arbitrary push if centers overlap exactly
			c2.x = c1.x + radiusSum;
			c2.z = c1.z;
			return;
		}
		float nx = dx / dist;
		float nz = dz / dist;
		c2.x = c1.x + nx * radiusSum;
		c2.z = c1.z + nz * radiusSum;
	}
}
