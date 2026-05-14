#include "soundManager.h"
int backgroundBGM = -1;

int masterVolume = 1.0F;

void setBackgroundSE(int se) {
	backgroundBGM = se;
}
int getBackgroundSE() {
	return backgroundBGM;
}
void setMasterVolumeSE(int se) {
	masterVolume = se;
}
int getMasterVolumeSE() {
	return masterVolume;
}
int wood_buttonSE = -1;
int errorSE = -1;
int growSE = -1;
int thunderSE = -1;
int messageSE = -1;
int gameOverSE = -1;
int sunnySE = -1;
int rainSE = -1;
int spreadPaperSE = -1;
void initSE() {
	wood_buttonSE = CreateSEOgg("assets/sounds/wood_button.ogg");
	errorSE = CreateSEOgg("assets/sounds/error.ogg");
	growSE = CreateSEOgg("assets/sounds/grow.ogg");
    thunderSE = CreateSEOgg("assets/sounds/thunder.ogg");
	messageSE = CreateSEOgg("assets/sounds/message.ogg");
	gameOverSE = CreateSEOgg("assets/sounds/game_over.ogg");
	sunnySE = CreateSEOgg("assets/sounds/sunny.ogg");
	rainSE = CreateSEOgg("assets/sounds/rain.ogg");
	spreadPaperSE = CreateSEOgg("assets/sounds/spread_paper.ogg");
}
void releaseSE() {
	ReleaseSE(wood_buttonSE);
	ReleaseSE(errorSE);
	ReleaseSE(growSE);
	ReleaseSE(thunderSE);
	ReleaseSE(messageSE);
	ReleaseSE(gameOverSE);
	ReleaseSE(sunnySE);
	ReleaseSE(rainSE);
	ReleaseSE(spreadPaperSE);
}

int getWoodButtonSE() {
	return wood_buttonSE;
}
int getErrorSE() {
	return errorSE;
}
int getGrowSE() {
	return growSE;
}
int getThunderSE() {
	return thunderSE;
}
int getMessageSE() {
	return messageSE;
}
int getGameOverSE() {
	return gameOverSE;
}
int getSunnySE() {
	return sunnySE;
}
int getRainSE() {
	return rainSE;
}
int getSpreadPaperSE() {
	return spreadPaperSE;
}