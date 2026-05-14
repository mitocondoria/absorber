#include "map.h"

Map& Map::instance() {
	static Map map;
	return map;
}

//êÖÉQÅ[ÉWâÊëú
Gauge water_gauge;
//åıÉQÅ[ÉWâÊëú
Gauge light_gauge;
//åıéëåπâÊëú
int temp_light = -1;
int temp_depletion_light = -1;
//êÖéëåπâÊëú
int temp_water = -1;
int temp_depletion_water = -1;
//è·äQï®êŒâÊëú
int temp_stone = -1;
std::queue<std::pair<int, int>> stackTile;
std::vector<std::pair<int, int>> predictionPlaces;

void setWaterMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_water);
void setLightMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_light);
void setStoneMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_stone);
std::pair<int, int> setRandomMass(std::vector<std::vector<Object*>>& materials, int col, int row);
void setCloud(std::vector<Cloud>& cloudMap);
void setSeed(std::vector<std::vector<Object*>>& materials);
int getDistanceToSeed(int row, int col);
bool otherResourceIf(int col, int row, std::vector<std::vector<Object*>>& materials);
bool oneResourceIf(int col, int row, std::vector<std::vector<Object*>>& materials);

void Map::setMaterials(int temp_water, int temp_light, int temp_stone, Object diamond) {
	Plant& plant = Plant::instance();
	tileMap = std::vector<std::vector<Object*>>(WORLD_COL, std::vector<Object*>(WORLD_ROW));
	for (int col = 0; col < tileMap.size(); col++) {
		for (int row = 0; row < tileMap[col].size(); row++) {
			Object* air = new Object();
			air->kind = "air";
			air->width = 32;
			air->height = 32;
			air->mapY = col * 32;
			air->mapX = row * 32;
			air->x = air->mapX - plant.mapX + plant.x;
			air->y = air->mapY - plant.mapY + plant.y;
			tileMap[col][row] = air;
		}
	}
	for (int i = 0; i < 7; i++) {
		setCloud(this->cloudMap);
	}
	setSeed(tileMap);
	for (int i = 0; i < WATER_SOURCE_AMOUNT; i++) {
		setWaterMaterial(plant, i, tileMap, temp_water);
	}
	for (int i = 0; i < LIGHT_SOURCE_AMOUNT; i++) {
		setLightMaterial(plant, i, tileMap, temp_light);
	}
	for (int i = 0; i < STONE_SOURCE_AMOUNT; i++) {
		setStoneMaterial(plant, i, tileMap, temp_stone);
	}
	for (int i = 0; i < diamond_num; i++) {
		bool flg = true;
		while (flg) {
			int col = rand() % WORLD_COL;
			int row = rand() % WORLD_ROW;
			if (getDistanceToSeed(row, col) <= diamond_radius
				|| tileMap[col][row]->kind != "air") continue;
			Treasure* treasure = new Treasure();
			treasure->handle = diamond.handle;
			treasure->mapX = tileMap[col][row]->mapX;
			treasure->mapY = tileMap[col][row]->mapY;
			treasure->x = tileMap[col][row]->x;
			treasure->y = tileMap[col][row]->y;
			treasure->kind = "diamond";
			tileMap[col][row] = treasure;
			flg = false;
		}
	}
}
int getDistanceToSeed(int row, int col) {
	return sqrt((col - WORLD_COL / 2) * (col - WORLD_COL / 2) + (row - WORLD_ROW / 2) * (row - WORLD_ROW / 2));
}
void setSeed(std::vector<std::vector<Object*>>& tileMap) {
	Plant& plant = Plant::instance();
	Seed* seed = new Seed();
	seed->kind = "plant";
	seed->width = 32;
	seed->height = 32;
	seed->mapY = WORLD_COL / 2 * 32;
	seed->mapX = WORLD_ROW / 2 * 32;
	seed->x = seed->mapX - plant.mapX + plant.x;
	seed->y = seed->mapY - plant.mapY + plant.y;
	tileMap[WORLD_COL / 2][WORLD_ROW / 2] = seed;
}
void setCloud(std::vector<Cloud>& cloudMap) {
	Plant& plant = Plant::instance();
	Cloud cloud;
	cloud.kind = "cloud";
	cloud.mapY = (rand() % WORLD_COL / 4) * 32;
	cloud.mapX = (rand() % WORLD_COL) * 32;
	cloud.x = cloud.mapX - plant.mapX + plant.x;
	cloud.y = cloud.mapY - plant.mapY + plant.y;
	cloudMap.push_back(cloud);
}
void Map::initBackground() {
	Background& backgroundPic = Background::instance();
	Plant& plant = Plant::instance();
	this->backgroundMap = std::vector<std::vector<Object>>(WORLD_COL / 100, std::vector<Object>(WORLD_ROW / 100));
	for (int col = 0; col < this->backgroundMap.size(); col++) {
		for (int row = 0; row < this->backgroundMap[col].size(); row++) {
			Object background;
			background.kind = "background";
			background.width = 3200;
			background.height = 3200;
			background.mapY = col * 3200;
			background.mapX = row * 3200;
			background.x = background.mapX - plant.mapX + plant.x;
			background.y = background.mapY - plant.mapY + plant.y;
			if (background.mapY <= plant.mapY + plant.height
				&& background.mapY + background.height >= plant.mapY) background.handle = backgroundPic.main;
			if (background.mapY > plant.mapY + plant.height) background.handle = backgroundPic.dirt;
			if (background.mapY + background.height < plant.mapY) background.handle = backgroundPic.sky;
			this->backgroundMap[col][row] = background;
		}
	}
}
void setWaterMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_water) {

	bool able = false;
	while (!able) {
		int row = rand() % WORLD_ROW;
		int col = rand() % WORLD_COL / 2 + WORLD_COL / 2;
		int dx[]{ -1,1,0,0 };
		int dy[]{ 0,0,1,-1 };
		if (i == 0) {
			if (oneResourceIf(col, row, materials))continue;
		}
		else {
			if (otherResourceIf(col, row, materials))continue;
		}
		able = true;
		int mass = rand() % MAX_WATER_MASS + 1;
		if (mass < 5) {
			mass = 5;
		}
		for (int j = 0; j < mass; j++) {
			Water* water = new Water();
			water->amount = 100;
			water->handle = temp_water;
			water->kind = "water";
			water->width = GetSpriteTextureWidth(water->handle);
			water->height = GetSpriteTextureHeight(water->handle);
			water->mapX = materials[col][row]->mapX;
			water->mapY = materials[col][row]->mapY;
			water->x = materials[col][row]->x;
			water->y = materials[col][row]->y;
			materials[col][row] = water;
			auto [y, x] = setRandomMass(materials, col, row);
			col = y;
			row = x;
		}
	}
}
void setLightMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_light) {
	bool able = false;
	while (!able) {
		int row = rand() % WORLD_ROW;
		int col = rand() % WORLD_COL / 2;
		if (i == 0) {
			if (oneResourceIf(col, row, materials))continue;
		}
		else {
			if (otherResourceIf(col, row, materials))continue;
		}
		able = true;
		int mass = rand() % MAX_LIGHT_MASS + 1;
		if (mass < 5) {
			mass = 5;
		}
		for (int j = 0; j < mass; j++) {
			Light* light = new Light();
			light->amount = 100;
			light->handle = temp_light;
			light->kind = "light";
			light->width = GetSpriteTextureWidth(light->handle);
			light->height = GetSpriteTextureHeight(light->handle);
			light->mapX = materials[col][row]->mapX;
			light->mapY = materials[col][row]->mapY;
			light->x = materials[col][row]->x;
			light->y = materials[col][row]->y;
			materials[col][row] = light;
			auto [y, x] = setRandomMass(materials, col, row);
			col = y;
			row = x;
		}
	}
}
void setStoneMaterial(Object plant, int i, std::vector<std::vector<Object*>>& materials, int temp_stone) {

	bool able = false;
	while (!able) {
		int row = rand() % WORLD_ROW;
		int col = rand() % WORLD_COL / 2 + WORLD_COL / 2;
		int dx[]{ -1,1,0,0 };
		int dy[]{ 0,0,1,-1 };
		if (otherResourceIf(col, row, materials))continue;
		able = true;
		int mass = rand() % MAX_STONE_MASS + 1;
		if (mass < 5) {
			mass = 5;
		}
		for (int j = 0; j < mass; j++) {
			Object* stone = new Object();
			stone->handle = temp_stone;
			stone->kind = "stone";
			stone->width = GetSpriteTextureWidth(stone->handle);
			stone->height = GetSpriteTextureHeight(stone->handle);
			stone->mapX = materials[col][row]->mapX;
			stone->mapY = materials[col][row]->mapY;
			stone->x = materials[col][row]->x;
			stone->y = materials[col][row]->y;
			materials[col][row] = stone;
			auto [y, x] = setRandomMass(materials, col, row);
			col = y;
			row = x;
		}
	}
}
bool otherResourceIf(int col, int row, std::vector<std::vector<Object*>>& materials) {
	if (materials[col][row]->kind != "air" ||
		getDistanceToSeed(row, col) <= Map::instance().disappear_resource) {
		return true;
	}
	return false;
}
bool oneResourceIf(int col, int row, std::vector<std::vector<Object*>>& materials) {
	int distance = getDistanceToSeed(row, col);
	if (materials[col][row]->kind != "air"
		|| (distance <= Map::instance().disappear_resource
			|| distance > Map::instance().oneResourceNear)) {
		return true;
	}
	return false;
}
std::pair<int, int> setRandomMass(std::vector<std::vector<Object*>>& materials, int col, int row) {
	std::string cantEnter;
	std::vector<int> c_r = std::vector<int>();
	int vecX = 0;
	int vecY = 0;
	switch (rand() % 2 + 1) {
	case 1:
		vecX = (rand() % 2 == 0) ? +1.0 : -1.0;
		if (row + vecX < 0) break;
		if (row + vecX >= WORLD_ROW) break;
		cantEnter = materials[col][row + vecX]->kind;
		if (cantEnter == "plant"
			|| cantEnter == "diamond"
			|| cantEnter == "water"
			|| cantEnter == "light") break;
		row += vecX;
		break;
	case 2:
		vecY = (rand() % 2 == 0) ? +1.0 : -1.0;
		if (col + vecY < 0) break;
		if (col + vecY >= WORLD_COL) break;
		cantEnter = materials[col + vecY][row]->kind;
		if (cantEnter == "plant"
			|| cantEnter == "diamond"
			|| cantEnter == "water"
			|| cantEnter == "light") break;
		col += vecY;
		break;
	}
	return { col,row };
}