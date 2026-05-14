#pragma once
#include <iostream>
#include "../grower.h"
#include "../../gauge/Gauge.h"
#include "../../../Map/map.h"
#include "../../Button/button.h"

class StemMaster {
private:
	StemMaster(){}
public:
	static StemMaster& instance();
	Button stem_button;
	Gauge stem_water_gauge;
	Gauge stem_light_gauge;
	int temp_stem[4];
};

class Stem : public Grower {
public:
	Stem();
};
std::pair<int, int> stemConnection(int x, int y);
