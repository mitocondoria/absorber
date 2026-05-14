#include "root.h"

RootMaster& RootMaster::instance() {
	static RootMaster rootMaster;
	return rootMaster;
}

Root::Root() {
	this->collect_speed = 5;
	this->cost_water = 3;
	this->cost_light = 3;
}
std::pair<int, int> rootConnection(int x, int y) {
	Map& map = Map::instance();
	bool up = (y > 0 && (map.tileMap[y - 1][x]->kind == "root" || map.tileMap[y - 1][x]->kind == "plant" || map.tileMap[y - 1][x]->kind == "water"));
	bool down = (y < WORLD_COL - 1 && (map.tileMap[y + 1][x]->kind == "root" || map.tileMap[y + 1][x]->kind == "plant" || map.tileMap[y + 1][x]->kind == "water"));
	bool left = (x > 0 && (map.tileMap[y][x - 1]->kind == "root" || map.tileMap[y][x - 1]->kind == "plant" || map.tileMap[y][x - 1]->kind == "water"));
	bool right = (x < WORLD_ROW - 1 && (map.tileMap[y][x + 1]->kind == "root" || map.tileMap[y][x + 1]->kind == "plant" || map.tileMap[y][x + 1]->kind == "water"));
	return connection(up,down,left,right);
}