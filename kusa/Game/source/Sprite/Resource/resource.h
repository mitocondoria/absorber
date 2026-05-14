#pragma once
#include "../object.h"
class Water : public Object {
public:
	int distanceToSeed = -1;
	int getDistanceToSeed() override {
		return distanceToSeed;
	}
	void setDistanceToSeed(int distance) override {
		distanceToSeed = distance;
	};
};
class Light : public Object {
public:
	int distanceToSeed = -1;
	int getDistanceToSeed() override {
		return distanceToSeed;
	}
	void setDistanceToSeed(int distance) override {
		distanceToSeed = distance;
	};
};