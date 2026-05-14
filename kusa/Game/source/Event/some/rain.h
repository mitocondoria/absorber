#pragma once
#include "../event.h"
#include <random>
#include "../../Sprite/object.h"
#include "../eventManager.h"
#include <GWLib.h>
#include "../../time.h"
#include "../../Master.h"
#include "../../Sound/soundManager.h"
#include "../../Sprite/gauge/Gauge.h"
#include "../../Sprite/Background/background.h"
#define maxDuration 2000
class Rain : public Event {
public: 
	bool execute() override;
	void graphic() override;
private:
	void backgroundRain(int duration);
	void removeRainBackground();
};