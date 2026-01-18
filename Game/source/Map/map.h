#pragma once
#include "../Sprite/object.h"
#include "../Game.h"
#include <vector>
#include <GWLib.h>

class Map {
public:
	Map();
	std::vector<std::vector<Object>> materials;
	void setMaterials(Object plant,int temp_water,int temp_light,Object diamond);
	int diamond_num = 4;
	int diamond_radius = min(WORLD_COL,WORLD_ROW) / 2 - 10;
};
