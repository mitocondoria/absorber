#pragma once
#include <string>
class Object {
public:
	Object();
	int interfaceFunc(int decrease) { 
		if (this->amount - decrease < 0) {
			int temp = this->amount;
			this->amount = 0;
			return temp;
		}
		this->amount -= decrease;
		return decrease;
	}
	void setPicture(const char* picture);
	void setPicture(const char* picture,float scale);
	void setXAndY(float x,float y);
	Object updatePos(float vecX,float vecY);
	int handle = -1;
	int canPutPhoto = -1;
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
