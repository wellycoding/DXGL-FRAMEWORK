#include "Player.h"

Player::Player() {
	pos = Vector3(15.0f, 0.0f, 15.0f);
}
Player::Player(Vector3 position) {
	pos = position;
};
Player::~Player() {

}