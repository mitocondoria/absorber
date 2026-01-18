#pragma once
#include "../object.h"
class Gauge : public Object {
public :
	Gauge();
	void setNumberXAndY(float x,float y);
	void setScaleNum();
	float numberX = 0.0f;
	float numberY = 0.0f;
	float numberWidth = 70.0f;
	float numberHeight = 100.0f;
};
