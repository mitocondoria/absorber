#pragma once
#include <string>

class Object {
public:
	Object();
	int dicreaseAmount(int decrease) { 
		if (this->amount - decrease < 0) {
			int temp = this->amount;
			this->amount = 0;
			return temp;
		}
		this->amount -= decrease;
		return decrease;
	}
	virtual int getDistanceToSeed() {
		return -1;
	}
	virtual void setDistanceToSeed(int distance) {};
	void setPicture(const char* picture);
	void setScale(float scale);
	void setXAndY(float x,float y);
	void updatePos(float vecX,float vecY);
	int handle = -1;
	int rotate = 0;
	bool temporaryBlock = false;
	float x = 0.0f;
	float y = 0.0f;
	float mapX = 0.0f;
	float mapY = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float scale = 1.0f;
	int amount = 0;
	std::string kind = "";
};
class Plant : public Object {
private:
	Plant(){}
public:
	static Plant& instance();
};
class Seed : public Object {
public:
	int distanceToSeed = 0;
	int getDistanceToSeed() override {
		return distanceToSeed;
	}
};