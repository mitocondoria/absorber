#pragma once


class Time {
private:
	Time(){}
public :
	static Time& instance();
	float collectLightMagnification = 1;
	float collectWaterMagnification = 1;
	int indecreaseTime = 60;
	int timer = 0;
	float frame = 1.0f / 60.0f;
};
