#pragma once
#include <vector>
#include "Vector3.h"
class Player
{
public:
	Player();
	Player(Vector3 position);
	~Player();

	Vector3 pos;
};

