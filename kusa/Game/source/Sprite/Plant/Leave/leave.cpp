#include "leave.h"
LeaveMaster& LeaveMaster::instance() {
	static LeaveMaster leaveMaster;
	return leaveMaster;
}
Leave::Leave() {
	this->collect_speed = 5;
	this->cost_water = 6;
	this->cost_light = 5;
}