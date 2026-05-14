#include "stem.h"
Stem::Stem() {
	this->cost_water = 2;
	this->cost_light = 2;
}

StemMaster& StemMaster::instance() {
	static StemMaster stemMaster;
	return stemMaster;
}
std::pair<int, int> stemConnection(int x, int y) {
	Map& map = Map::instance();
	bool up = (y > 0 && (map.tileMap[y - 1][x]->kind == "stem" || map.tileMap[y - 1][x]->kind == "plant" || map.tileMap[y - 1][x]->kind == "leave"));
	bool down = (y < WORLD_COL - 1 && (map.tileMap[y + 1][x]->kind == "stem" || map.tileMap[y + 1][x]->kind == "plant" || map.tileMap[y + 1][x]->kind == "leave"));
	bool left = (x > 0 && (map.tileMap[y][x - 1]->kind == "stem" || map.tileMap[y][x - 1]->kind == "plant" || map.tileMap[y][x - 1]->kind == "leave"));
	bool right = (x < WORLD_ROW - 1 && (map.tileMap[y][x + 1]->kind == "stem" || map.tileMap[y][x + 1]->kind == "plant" || map.tileMap[y][x + 1]->kind == "leave"));
	return connection(up, down, left, right);
}
