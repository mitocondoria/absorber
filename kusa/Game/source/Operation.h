#pragma once
#include "Math/myMath.h"
#include "Sprite/object.h"
#include "Sprite/Button/button.h"
#include <GWLib.h>
struct Mouse {
	int photo = -1;
	int width = 0;
	int height = 0;
	int mouseRot = 0.0f;
	int click_mode = 0;
};

class Operation {
private:
	Operation() {}
public:
	static Operation& instance();
	void updatePos();
	void inRangeWindow();
	Vec getMousePos();
	Button continue_button;
	Mouse mouse;
	Vec nowVec;
	Vec keepVec;
	bool isDrag = false;
	float leftUp[2];//0‚ªx,1‚ªy
    float rightDown[2];//0‚ªx,1‚ªy
};