#pragma once
#include "../object.h"
class Grower : public Object {
public :
	Grower();
	int collect_speed = 0;
	int cost_water = 0;
	int cost_light = 0;
};
