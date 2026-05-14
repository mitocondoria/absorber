#include "clear.h"
#include "Map/map.h"
#include "Animation/animation.h"
#include "Operation.h"
#include "time.h"
#include "Sound/soundManager.h"
#include "Print/print.h"

int bloomAnim[6];
int bloomAnimIndex = 0;

int clearPhoto = -1;
Button print_button;

void initClear() {
	print_button.setPicture("assets/Clear/print.png");
	print_button.setXAndY(SCREEN_WIDTH / 2 - print_button.width / 2, SCREEN_HEIGHT - print_button.height);
	clearPhoto = CreateSprite("assets/clear.png");
	for (int i = 0; i < std::size(bloomAnim);i++) {
		std::string path = "assets/Clear/bloom" + std::to_string(i) + ".png";
		bloomAnim[i] = CreateSprite(path.c_str());
	}
}
void releaseClear() {
	ReleaseSprite(print_button.handle);
	ReleaseSprite(clearPhoto);
	for (int i = 0; i < std::size(bloomAnim); i++) {
		ReleaseSprite(bloomAnim[i]);
	}
}
void updateClear() {
	Time& clock = Time::instance();
	clock.timer++;
	ClickClear();
}
void ClickClear() {
	Operation& operation = Operation::instance();
	print_button.isMatchCorsor = false;
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 2, 2, HitBox::TOP_LEFT);
	HitBox printButtonBox(print_button.x, print_button.y, print_button.width, print_button.height, HitBox::TOP_LEFT);
	if (HitCheck(mousePoint,printButtonBox)) {
		print_button.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getWoodButtonSE());
			pngMiniMap();
		}
	}
}

void RenderClear() {
	float scale = ((WORLD_COL + WORLD_ROW) / 2.0f) / 10.0f;
	float initX = SCREEN_WIDTH / 2.0f - WORLD_WIDTH / scale / 2.0f;
    float initY = SCREEN_HEIGHT / 2.0f - WORLD_HEIGHT / scale / 2.0f + 150.0f;
	RenderBackground();
	RenderMiniMapBackground(scale,initX,initY);
	RenderMiniMapObject(scale, initX, initY);
	RenderSeedAnim();
	RenderButton(print_button);
	Operation& operation = Operation::instance();
	RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
}
void RenderBackground() {
	Operation& operation = Operation::instance();
	RenderSpriteScale(clearPhoto, 0, 0, SCALE);
	RenderButton(operation.continue_button);
}
void RenderMiniMapBackground(float scale,float initX,float initY) {
	Plant& plant = Plant::instance();
	Map& map = Map::instance();

	for (int col = 0; col < map.backgroundMap.size(); col++) {
		for (int row = 0; row < map.backgroundMap[col].size(); row++) {
			RenderSpriteScale(map.backgroundMap[col][row].handle
				, initX + 3200.0f/scale * (float)row
				, initY + 3200.0f/scale * (float)col
				, map.backgroundMap[col][row].scale / scale
				, false);
		}
	}
}
void RenderMiniMapObject(float scale, float initX, float initY) {
	Plant& plant = Plant::instance();
	Map& map = Map::instance();

	for (int col = 0; col < map.tileMap.size(); col++) {
		for (int row = 0; row < map.tileMap[col].size(); row++) {
			if (map.tileMap[col][row]->handle != -1) {
				RenderSpriteRot(map.tileMap[col][row]->handle
					, initX + map.tileMap[col][row]->mapX / scale
					, initY + map.tileMap[col][row]->mapY / scale
					, ToRadian(map.tileMap[col][row]->rotate)
					, map.tileMap[col][row]->scale / scale
					, false);
			}
		}
	}
	RenderSpriteScale(plant.handle
		, initX + plant.mapX / scale
		, initY + plant.mapY / scale
		, plant.scale / scale
		, false);
}

void RenderSeedAnim() {
	bloomAnimIndex = sigmaIndex(std::size(bloomAnim),4.0f,bloomAnimIndex);
	RenderSpriteScale(bloomAnim[bloomAnimIndex],SCREEN_WIDTH - 175, SCREEN_HEIGHT / 2 + 10,2.0f);
}