#include "Operation.h"
#include "Master.h"
#include "Player/player.h"
#include "Map/map.h"
Operation& Operation::instance() {
	static Operation operation;
	return operation;
}

void Operation::updatePos() {
	Map& map = Map::instance();
	Plant& plant = Plant::instance();
	Player& player = Player::instance();
	float vecX = 0;
	float vecY = 0;
	if (map.tileMap[0][0]->x + player.posX < map.tileMap[0][0]->mapX) {
		if (IsKeyPress('A')) vecX += 5.0f;
		if (nowVec.screenX <= 0) vecX += 5.0f;
		if (map.tileMap[0][0]->x + player.posX + vecX >= map.tileMap[0][0]->mapX) vecX = -(map.tileMap[0][0]->x + player.posX);
	}
	if (map.tileMap[0][WORLD_ROW - 1]->x + player.posX > SCREEN_WIDTH) {
		if (IsKeyPress('D')) vecX += -5.0f;
		if (nowVec.screenX >= SCREEN_WIDTH) vecX += -5.0f;
		if (map.tileMap[0][WORLD_ROW - 1]->x + player.posX + vecX <= SCREEN_WIDTH) vecX = -(map.tileMap[0][WORLD_ROW - 1]->x + player.posX - SCREEN_WIDTH);
	}
	if (map.tileMap[0][0]->y + player.posY < map.tileMap[0][0]->mapY) {
		if (IsKeyPress('W')) vecY += 5.0f;
		if (nowVec.screenY <= 0) vecY += 5.0f;
		if (map.tileMap[0][0]->y + player.posY + vecY >= map.tileMap[0][0]->mapY) vecY = -(map.tileMap[0][0]->y + player.posY);
	}
	if (map.tileMap[WORLD_COL - 1][0]->y + player.posY > SCREEN_HEIGHT) {
		if (IsKeyPress('S')) vecY += -5.0f;
		if (nowVec.screenY >= SCREEN_HEIGHT) vecY += -5.0f;
		if (map.tileMap[WORLD_COL - 1][0]->y + player.posY + vecY <= SCREEN_HEIGHT) vecY = -(map.tileMap[WORLD_COL - 1][0]->y + player.posY - SCREEN_HEIGHT);
	}
	player.posX += vecX;
	player.posY += vecY;
}
Vec Operation::getMousePos() {
	Plant& plant = Plant::instance();
	Player& player = Player::instance();
	RECT rect;
	GetClientRect(GetWindowHandle(), &rect);
	float resolutionWidth = rect.right - rect.left;
	float resolutionHeight = rect.bottom - rect.top;
	float scaleX = resolutionWidth / SCREEN_WIDTH;
	float scaleY = resolutionHeight / SCREEN_HEIGHT;
	POINT mousePos;
	GetCursorPos(&mousePos);
	ScreenToClient(GetWindowHandle(), &mousePos);
	Vec vec;
	vec.screenX = mousePos.x / scaleX;
	vec.screenY = mousePos.y / scaleY;
	vec.mapX = vec.screenX + plant.mapX - (plant.x + player.posX);
	vec.mapY = vec.screenY + plant.mapY - (plant.y + player.posY);
	return vec;
}

void Operation::inRangeWindow() {
	Plant& plant = Plant::instance();
	Player& player = Player::instance();
	leftUp[0] = (plant.mapX - player.posX - (SCREEN_WIDTH / 2));
	leftUp[1] = (plant.mapY - player.posY - (SCREEN_HEIGHT / 2));
	rightDown[0] = (plant.mapX - player.posX + (SCREEN_WIDTH / 2)) + 32;
	rightDown[1] = (plant.mapY - player.posY + (SCREEN_HEIGHT / 2)) + 32;
}