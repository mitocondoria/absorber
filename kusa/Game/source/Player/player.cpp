#include "player.h"
Player& Player::instance() {
	static Player player;
	return player;
}
void Player::haveMaterials(int water,int light){
	this->water = water;
	this->light = light;
}
void Player::havePlantBox() {
	this->connectMaterials = std::vector<std::pair<int,int>>();
}