#pragma once
#include <GWLib.h>
#include <vector>
#include <queue>
#include <stdio.h>
#include <stdlib.h>
#include "../Sprite/Background/background.h"
#include "../Master.h"
#include "../Sprite/gauge/Gauge.h"
#include "../Sprite/Plant/grower.h"
#include "../Sprite/Treasures/treasure.h"
#include "../Sprite/Object/cloud.h"
#include "../Sprite/Resource/resource.h"
//…ƒQ[ƒW‰æ‘œ
extern Gauge water_gauge;
//ŒõƒQ[ƒW‰æ‘œ
extern Gauge light_gauge;
//Œõ‘Œ¹‰æ‘œ
extern int temp_light;
extern int temp_depletion_light;
//…‘Œ¹‰æ‘œ
extern int temp_water;
extern int temp_depletion_water;
//áŠQ•¨Î‰æ‘œ
extern int temp_stone;
extern std::queue<std::pair<int, int>> stackTile;
extern std::vector<std::pair<int, int>> predictionPlaces;
class Map {
private:
	Map() {}
public:
	static Map& instance();
	std::vector<std::vector<Object*>> tileMap;
	std::vector<std::vector<Object>> backgroundMap;
	std::vector<Cloud> cloudMap;
	void setMaterials(int temp_water, int temp_light, int temp_stone, Object diamond);
	void initBackground();
	int diamond_num = 4;
	int diamond_radius = WORLD_COL / 2 - 5;
	int disappear_resource = 5;
	int oneResourceNear = 15;
};
