#pragma once
#include "../grower.h"
#include "../../gauge/Gauge.h"
#include "../../Button/button.h"
class LeaveMaster {
private:
    LeaveMaster(){}
public:
    static LeaveMaster& instance();
    Button leave_button;
    Gauge leave_water_gauge;
    Gauge leave_light_gauge;
    int temp_leave;
};
class Leave : public Grower {
public:
	Leave();
};