#pragma once
#include "../event.h"
#include <random>
#include "../../Sprite/object.h"
#include "../../time.h"
#include <GWLib.h>
#include "../../Master.h"
#include "../eventManager.h"
#include "../../Sound/soundManager.h"
#include "../../Sprite/gauge/Gauge.h"
#define maxDuration 2000
class Sunny : public Event {
public :
	bool execute() override;
	void graphic() override;
};
