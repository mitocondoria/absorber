#include "player.h"
#include <vector>
Player::Player() {}
void Player::haveMaterials(int water,int light){
	this->water = water;
	this->light = light;
}
void Player::havePlantBox() {
	this->connectMaterials = std::vector<Object>();
}