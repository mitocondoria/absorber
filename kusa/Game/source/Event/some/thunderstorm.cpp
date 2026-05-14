#include "thunderstorm.h"


int ThunderSprite = -1;
Object thunder;
bool Thunderstorm::execute() {
	Player& player = Player::instance();
	isThunderAlive();
	if (duration == 0) setInit();
	for (int timing : thunderTiming) {
		if (duration == timing) {
			std::pair<int, int> position;
			switch (rand() % 2) {
			case 0: {
				if (player.haveStems.empty())break;
				PlaySE(getThunderSE(), false, 0.2F);
				int randomStem = rand() % player.haveStems.size();
				position = player.haveStems[randomStem];
				eraseTiles(position);
				break;
			}
			case 1: {
				if (player.haveLeaves.empty())break;
				PlaySE(getThunderSE(), false, 0.2F);
				int randomLeave = rand() % player.haveLeaves.size();
				position = player.haveLeaves[randomLeave];
				eraseTiles(position);
				break;
			}
			}
		}
	}
    Time::instance().collectLightMagnification = 0.8;
	Time::instance().collectWaterMagnification = 5;
	animateLog();
	backgroundRain(duration);
	duration++;
	bool durate = duration % maxDuration != 0;
	if (!durate) {
		logPicture = -1;
		Time::instance().collectLightMagnification = 1;
		Time::instance().collectWaterMagnification = 1;
		removeRainBackground();
		StopSE(getBackgroundSE());
		PlaySE(getSunnySE(), true, 0.1F);
		setBackgroundSE(getSunnySE());
	}
	return durate;
}
void Thunderstorm::eraseTiles(std::pair<int,int> position) {
	Map& map = Map::instance();
	auto [row, col] = position;
	int dx[4]{ 1,-1,0,0 };
	int dy[4]{ 0,0,1,-1 };
	for (int i = 0; i < 4; i++) {
		if (col + dy[i] < 0 || col + dy[i] >= WORLD_COL || row + dx[i] < 0 || row + dx[i] >= WORLD_ROW)continue;
		if (map.tileMap[col + dy[i]][row + dx[i]]->kind != "stem" && map.tileMap[col + dy[i]][row + dx[i]]->kind != "leave") continue;
		map.tileMap[col + dy[i]][row + dx[i]] = createAirTile(row + dx[i], col + dy[i]);
		eraseResourceParticles(row + dx[i], col + dy[i]);
	}
	map.tileMap[col][row] = createAirTile(row, col);
	eraseResourceParticles(row, col);
	setThunderPos(row, col);
	secureRoute();
}

void Thunderstorm::graphic() {
	EventManager& event = EventManager::instance();
	if (!event.isExecuting)return;
	RenderSpritePos(thunder.handle, thunder.x, thunder.y);
	RenderSpritePos(event.danger.handle, SCREEN_WIDTH - event.danger.width, SCREEN_HEIGHT / 2 - event.danger.height + sinf(Time::instance().timer) * logShake);
	RenderSpritePos(logPicture, SCREEN_WIDTH - event.danger.width, SCREEN_HEIGHT / 2 - event.danger.height + sinf(Time::instance().timer) * logShake);
}
void Thunderstorm::isThunderAlive() {
	if (aliveTime == 0) {
		thunder.handle = -1;
	}
	else {
		aliveTime--;
	}
}
void Thunderstorm::setInit() {
	for (int i = 0; i < thunderNum; i++) {
		thunderTiming[i] = rand() % maxDuration;
	}
	thunder.width = GetSpriteTextureWidth(ThunderSprite);
	thunder.height = GetSpriteTextureHeight(ThunderSprite);
}
void Thunderstorm::setThunderPos(int row, int col) {
	Plant& plant = Plant::instance();
	Player& player = Player::instance();
	aliveTime = 3;
	thunder.handle = ThunderSprite;
	int thunderX = row * 32 - plant.mapX + plant.x + player.posX;
	int thunderY = col * 32 - plant.mapY + plant.y + player.posY;
	thunder.setXAndY(thunderX, thunderY - thunder.height);
}
Object* Thunderstorm::createAirTile(int row, int col) {
	Map& map = Map::instance();
	Object* air = new Object();
	air->kind = "air";
	air->width = 32;
	air->height = 32;
	air->mapY = map.tileMap[col][row]->mapY;
	air->mapX = map.tileMap[col][row]->mapX;
	air->x = map.tileMap[col][row]->x;
	air->y = map.tileMap[col][row]->y;
	return air;
}
void Thunderstorm::backgroundRain(int duration) {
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
void Thunderstorm::removeRainBackground() {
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