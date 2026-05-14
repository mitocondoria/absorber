#pragma once
#include <cmath>
# include <iostream>
struct Vec
{
	float screenX;
	float screenY;
	float mapX;
	float mapY;
};
std::pair<float,float> myLerp(Vec fromVec, Vec toVec, int pointNum);
float myPythagoras(float dx, float dy);