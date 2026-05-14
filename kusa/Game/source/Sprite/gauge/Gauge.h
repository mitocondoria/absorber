#pragma once
#include "../object.h"
#include <GWLib.h>
#include "../../UtilityAsset.h"
class GaugeMaster {
private:
	GaugeMaster(){}
public :
	static GaugeMaster& instance();
	Object gauge_window;
};
//ƒQ[ƒW‰æ‘œ

class Gauge : public Object {
public :
	Gauge();
	void setNumberXAndY(float x,float y);
	float numberX = 0.0f;
	float numberY = 0.0f;
	float numberWidth = 70.0f;
	float numberHeight = 100.0f;
};
