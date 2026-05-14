#pragma once
#include <vector>
#include <iostream>
class Player {
private:
	Player() {}
public:
	static Player& instance();
	void haveMaterials(int water, int light);
	void havePlantBox();
	int water = 0;
	int light = 0;
	int posX = 0;
	int posY = 0;
	std::vector<std::pair<int, int>> haveLeaves;
	std::vector<std::pair<int, int>> haveStems;
	std::vector<std::pair<int, int>> haveRoots;
	std::vector<std::pair<int, int>> connectMaterials;
	int score = 0;
	int hasDiamond = 0;
};
