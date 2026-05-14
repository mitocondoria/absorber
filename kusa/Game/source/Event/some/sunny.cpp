#include "sunny.h"

bool Sunny::execute() {
	Time::instance().collectLightMagnification = 5;
	Time::instance().collectWaterMagnification = 0.8;
	animateLog();
	duration++;
	bool durate = duration % maxDuration != 0;
	if (!durate) {
		logPicture = -1;
		Time::instance().collectLightMagnification = 1;
		Time::instance().collectWaterMagnification = 1;
		StopSE(getBackgroundSE());
		PlaySE(getSunnySE(), true, 0.1F);
		setBackgroundSE(getSunnySE());
	}
	return durate;
}
void Sunny::graphic() {
	if (!EventManager::instance().isExecuting)return;
	RenderSpritePos(EventManager::instance().benefit.handle, SCREEN_WIDTH - EventManager::instance().danger.width, SCREEN_HEIGHT / 2 - EventManager::instance().danger.height + sinf(Time::instance().timer) * logShake);
	RenderSpritePos(logPicture, SCREEN_WIDTH - EventManager::instance().danger.width, SCREEN_HEIGHT / 2 - EventManager::instance().danger.height + sinf(Time::instance().timer) * logShake);
}