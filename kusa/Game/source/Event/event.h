#pragma once
class Event {
public :
	virtual bool execute() {
		return false;
	}
	virtual void graphic() {
		return;
	}
	void animateLog() {
		logShake *= 0.9;
		if (duration % 240 == 0) logShake = 10;
	}
	int duration = 0;
	int logPicture = -1;
	float logShake = 0;
};