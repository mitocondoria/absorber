#pragma once
#include "../object.h"

class Grower : public Object {
public :
	Grower();
	int getDistanceToSeed() override{
		return distanceToSeed;
	}
	void setDistanceToSeed(int distance) override {
		distanceToSeed = distance;
	}
	int collect_speed = 0;
	int cost_water = 0;
	int cost_light = 0;
	int distanceToSeed = -1;
};
enum Connection {
	CROSS,
	T,
	CORNER,
	LINE
};
std::pair<int, int> connection(int up, int down, int left, int right);
