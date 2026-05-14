#pragma once
#include "../event.h"
#include <random>
#include "../../Sprite/object.h"
#include "../../time.h"
#include <GWLib.h>
#include "../../Master.h"
#include "../eventManager.h"
#include "../../Sprite/gauge/Gauge.h"
#include <iostream>
#include "../../grow.h"
#include "../../Sound/soundManager.h"
#include "../../ResourceParticles/resourceParticles.h"

extern Object thunder;

extern int ThunderSprite;
#define thunderNum 10
#define maxDuration 2000
class Thunderstorm : public Event {
public:
	int aliveTime = 0;
	bool execute() override;
	void graphic() override;
	int thunderTiming[thunderNum];
private:
	void isThunderAlive();
	void setInit();
	void eraseTiles(std::pair<int, int> position);
	void setThunderPos(int row, int col);
	Object* createAirTile(int row, int col);
	void backgroundRain(int duration);
	void removeRainBackground();
};