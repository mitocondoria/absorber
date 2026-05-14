#pragma once
#include "Player/player.h"
#include "Map/map.h"
#include "time.h"
#include "Sprite/Plant/Leave/leave.h"
#include "Sprite/Plant/Root/root.h"
#include "ResourceParticles/resourceParticles.h"
class Suction {
private:
	Suction() {}
public:
	static Suction& instance();
	void suction();
};