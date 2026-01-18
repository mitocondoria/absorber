#include "map.h"
#include <GWLib.h>
#include "../Sprite/object.h"
#include "../Game.h"
#include <stdio.h>
#include <stdlib.h>
#include "../Sprite/Treasures/treasure.h"
std::vector<std::vector<Object>> setWaterMaterial(Object plant, int i, std::vector<std::vector<Object>> materials,int temp_water);
std::vector<std::vector<Object>> setLightMaterial(Object plant, int i, std::vector<std::vector<Object>> materials,int temp_light);
Map::Map() {}

void Map::setMaterials(Object plant,int temp_water,int temp_light,Object diamond) {
	this->materials = std::vector<std::vector<Object>>(WORLD_COL, std::vector<Object>(WORLD_ROW));
	for (int i = 0;i < this->materials.size();i++) {
		for (int j = 0;j < this->materials[i].size();j++) {
			Object air;
			air.kind = "air";
			air.width = 32;
			air.height = 32;
			air.mapY = i * 32;
			air.mapX = j * 32;
			air.x = air.mapX - plant.mapX + plant.x;
			air.y = air.mapY - plant.mapY + plant.y;
			this->materials[i][j] = air;
		}
	}
	this->materials[WORLD_COL/2][WORLD_ROW/2] = plant;
	for (int i = 0;i < WATER_SOURCE_AMOUNT;i++) {
		this->materials = setWaterMaterial(plant, i, this->materials,temp_water);
	}
	for (int i = 0;i < LIGHT_SOURCE_AMOUNT;i++) {
		this->materials = setLightMaterial(plant, i, this->materials,temp_light);
	}
	for (int i = 0;i < diamond_num;i++) {
		bool flg = true;
		while (flg) {
			int col = rand() % WORLD_COL;
			int row = rand() % WORLD_ROW;
			if (sqrt((col - WORLD_COL / 2) * (col - WORLD_COL / 2) + (row - WORLD_ROW / 2) * (row - WORLD_ROW / 2)) > diamond_radius
				&& materials[col][row].kind == "air") {
				Treasure treasure;
				treasure.handle = diamond.handle;
				treasure.mapX = this->materials[col][row].mapX;
				treasure.mapY = this->materials[col][row].mapY;
				treasure.x = this->materials[col][row].x;
				treasure.y = this->materials[col][row].y;
				treasure.kind = "diamond";
				this->materials[col][row] = treasure;
				flg = false;
			}
		}
	}
}
std::vector<std::vector<Object>> setWaterMaterial(Object plant,int i, std::vector<std::vector<Object>> materials,int temp_water) {
	
	bool able = false;
	while (!able) {
		int mapX = plant.mapX;
		int mapY = plant.mapY;
		int row = rand() % WORLD_ROW;
		int col = rand() % WORLD_COL / 2 + WORLD_COL / 2;
		int dx[]{ -1,1,0,0 };
		int dy[]{0,0,1,-1};
		if (materials[col][row].kind != "air") {
			continue;
		}
		able = true;
		int mass = rand() % MAX_WATER_MASS + 1;
		if (mass < 5) {
			mass = 5;
		}
		for (int j = 0;j < mass;j++) {
			Object water;
			water.amount = 100;
			water.handle = temp_water;
			water.kind = "water";
			water.width = GetSpriteTextureWidth(water.handle);
			water.height = GetSpriteTextureHeight(water.handle);
			water.mapX = materials[col][row].mapX;
			water.mapY = materials[col][row].mapY;
			water.x = materials[col][row].x;
			water.y = materials[col][row].y;
			materials[col][row] = water;
			switch (rand() % 2 + 1) {
			case 1:
				row += (rand() % 2) ? +1.0 : -1.0;
				if (row < 0) {
					row = 0;
				}
				if (row >= WORLD_ROW) {
					row = WORLD_ROW - 1;
				}
				break;
			case 2:
				col += (rand() % 2) ? +1.0 : -1.0;
				if (col < 0) col = 0;
				if (col >= WORLD_COL) {
					col = WORLD_COL - 1;
				}
				break;
			}

		}
	}
	return materials;
}
std::vector<std::vector<Object>> setLightMaterial(Object plant, int i,std::vector<std::vector<Object>> materials, int temp_light) {
	bool able = false;
	while (!able) {
		int mapX = plant.mapX;
		int mapY = plant.mapY;
		int row = rand() % WORLD_ROW;
		int col = rand() % WORLD_COL / 2;
		if (materials[col][row].kind != "air") {
			continue;
		}
		able = true;
		int mass = rand() % MAX_LIGHT_MASS + 1;
		if (mass < 5) {
			mass = 5;
		}
		for (int j = 0;j < mass;j++) {
			Object light;
			light.amount = 100;
			light.handle = temp_light;
			light.kind = "light";
			light.width = GetSpriteTextureWidth(light.handle);
			light.height = GetSpriteTextureHeight(light.handle);
			light.mapX = materials[col][row].mapX;
			light.mapY = materials[col][row].mapY;
			light.x = materials[col][row].x;
			light.y = materials[col][row].y;
			materials[col][row] = light;
			switch (rand() % 2 + 1) {
			case 1:
				row += (rand() % 2) ? +1.0 : -1.0;
				if (row < 0) {
					row = 0;
				}
				if (row >= WORLD_ROW) {
					row = WORLD_ROW - 1;
				}
				break;
			case 2:
				col += (rand() % 2) ? +1.0 : -1.0;
				if (col < 0) {
					col = 0;
				}
				if (col >= WORLD_COL) {
					col = WORLD_COL - 1;
				}
				break;
			}

		}
	}
	return materials;
}