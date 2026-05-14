#pragma once
#include "../object.h"
#include <GWLib.h>
#include "../../Master.h"
#include "../../Player/player.h"
class Cloud : public Object {
public:
	Cloud() {}
	void renderCloud();
	void flowing();
};
void initCloudPic();
void releaseCloudPic();
