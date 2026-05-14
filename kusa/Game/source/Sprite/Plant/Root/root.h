#pragma once
#include <iostream>
#include "../grower.h"
#include "../../gauge/Gauge.h"
#include "../../../Map/map.h"
#include "../../Button/button.h"
class RootMaster {
private:
    RootMaster(){}
public :
    static RootMaster& instance();
	Button root_button;
    Gauge root_water_gauge;
    Gauge root_light_gauge;
    int temp_root[4];
};

class Root : public Grower {
public:
	Root();
};
std::pair<int, int> rootConnection(int x, int y);
