#include "rain.h"
#include "../../Map/map.h"
bool Rain::execute() {
	Time::instance().collectWaterMagnification = 5;
	Time::instance().collectLightMagnification = 0.8;
	animateLog();
	backgroundRain(duration);
	duration++;
	bool durate = duration % maxDuration != 0;
	if (!durate) {
		Time::instance().collectWaterMagnification = 1;
		Time::instance().collectLightMagnification = 1;
		removeRainBackground();
		StopSE(getBackgroundSE());
		PlaySE(getSunnySE(), true, 0.1F);
		setBackgroundSE(getSunnySE());
	}
	return durate;
}
void Rain::graphic() {
	EventManager& eventManager = EventManager::instance();
	if (!eventManager.isExecuting)return;
	RenderSpritePos(eventManager.benefit.handle, SCREEN_WIDTH - eventManager.benefit.width, SCREEN_HEIGHT / 2 - eventManager.benefit.height + sinf(Time::instance().timer) * logShake);
	RenderSpritePos(logPicture, SCREEN_WIDTH - eventManager.benefit.width, SCREEN_HEIGHT / 2 - eventManager.benefit.height + sinf(Time::instance().timer) * logShake);
}
void Rain::backgroundRain(int duration) {
	Map& map = Map::instance();
	Background& background = Background::instance();
	switch (duration % 4) {
	case 0:
		for (int col = 0; col < std::size(map.backgroundMap); col++) {
			for (int row = 0; row < std::size(map.backgroundMap[col]); row++) {
				if (map.backgroundMap[col][row].handle == background.main
					|| map.backgroundMap[col][row].handle == background.rain1) {
					map.backgroundMap[col][row].handle = background.rain0;
				}
			}
		}
		break;
	case 2:
		for (int col = 0; col < std::size(map.backgroundMap); col++) {
			for (int row = 0; row < std::size(map.backgroundMap[col]); row++) {
				if (map.backgroundMap[col][row].handle == background.main
					|| map.backgroundMap[col][row].handle == background.rain0) {
					map.backgroundMap[col][row].handle = background.rain1;
				}
			}
		}
		break;
	}
}
void Rain::removeRainBackground() {
	Map& map = Map::instance();
	Background& background = Background::instance();
	for (int col = 0; col < std::size(map.backgroundMap); col++) {
		for (int row = 0; row < std::size(map.backgroundMap[col]); row++) {
			if (map.backgroundMap[col][row].handle == background.rain0
				|| map.backgroundMap[col][row].handle == background.rain1) {
				map.backgroundMap[col][row].handle = background.main;
			}
		}
	}
}