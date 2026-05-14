#include "option.h"
#include <GWLib.h>
#include "../Operation.h"
#include "../Sprite/object.h"
#include "../Master.h"
#include "../Scene/SceneManager.h"
#include "../Tutorial/tutorial.h"
Button backTutorial;
Object background;
Button backGame;
Button optionButton;

int saveTimer = 0;

int getSaveTimer() {
	return saveTimer;
}

void setSaveTimer(int timer) {
	saveTimer = timer;
}

//cppì‡Ç≈ÇÃÇ›égópÇ∑ÇÈä÷êî
void clickOption();

void initOption() {
	optionButton.setPicture("assets/option.png");
	optionButton.setXAndY(0, 96);
	background.setPicture("assets/Option/background.png");
	background.setScale(10.0f);
	background.setXAndY(SCREEN_WIDTH / 2 - background.width / 2, SCREEN_HEIGHT / 2 - background.height / 2);
	SetSpriteAlpha(background.handle, 127);
	backGame.setPicture("assets/Option/backGame.png");
	backGame.setXAndY(background.x,background.y);
	backTutorial.setPicture("assets/Option/backTutorial.png");
	backTutorial.setXAndY(background.x + background.width - backTutorial.width, background.y + background.height - backTutorial.height);
}
void releaseOption() {
	ReleaseSprite(backTutorial.handle);
	ReleaseSprite(backGame.handle);
	ReleaseSprite(background.handle);
}
void updateOption() {
	clickOption();
}
void clickOption() {
	Operation& operation = Operation::instance();
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 0, 0, HitBox::TOP_LEFT);
	HitBox backTutorialHitBox(backTutorial.x, backTutorial.y, backTutorial.width, backTutorial.height, HitBox::TOP_LEFT);
	backTutorial.isMatchCorsor = false;
	if (HitCheck(mousePoint,backTutorialHitBox)) {
		backTutorial.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			resetTutorial();
			setFadeScene(TUTORIAL);
			setFade(FADE_OUT);
			PlaySE(getWoodButtonSE(), false, 0.3F);
		}
	}
	HitBox backGameHitBox(backGame.x, backGame.y, backGame.width, backGame.height, HitBox::TOP_LEFT);
	backGame.isMatchCorsor = false;
	if (HitCheck(mousePoint, backGameHitBox)) {
		backGame.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getWoodButtonSE(), false, 0.3F);
			setScene(GAME);
		}
	}
}
void RenderOption() {
	Operation& operation = Operation::instance();
	RenderSpriteScale(background.handle, background.x, background.y, background.scale);
	RenderButton(backTutorial);
	RenderButton(backGame);
	RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
}
Button& getOptionButton() {
	return optionButton;
}