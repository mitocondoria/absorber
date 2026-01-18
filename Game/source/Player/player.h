#pragma once
#include <vector>
#include "../Sprite/Plant/Root/root.h"
#include "../Sprite/Plant/Stem/stem.h"
#include "../Sprite/Plant/Leave/leave.h"
static class Player {
public:
	Player();
	void haveMaterials(int water,int light);
	void havePlantBox();
	int timer;
	int water = 0;
	int light = 0;
	std::vector<Object> connectMaterials;
	int score = 0;
	int clearPoint = 0;
};
