#include "tutorial.h"

Object text;

Button nextButton;
Button backButton;
Button finishButton;
Button skipButton;

Object guide;
int guideAnim[2]{
	-1,
	-1
};
int animIndex = 0;
#define MAX_STEP 13
struct Serif {
	int serif[MAX_STEP];
	Object picture[MAX_STEP];
	int x = 0;
	int y = 0;
	int index = 0;
};
Serif serif;

//cpp内でのみ使用する関数
void clickTutorial();


void resetTutorial() {
	serif.x = guide.x + guide.width;
	serif.y = guide.y - guide.height;
	serif.index = 0;
}

void tutorialInit() {
	Operation& operation = Operation::instance();
	//ネクストボタン設定
	nextButton.setPicture("assets/Tutorial/next.png");
	nextButton.setXAndY(SCREEN_WIDTH - nextButton.width / 2 - 100, SCREEN_HEIGHT - 200);
	//バックボタン設定
	backButton.setPicture("assets/Tutorial/back.png");
	backButton.setXAndY(100, SCREEN_HEIGHT - 200);
	//finishButton設定
	finishButton.setPicture("assets/Tutorial/finish.png");
	finishButton.setXAndY(SCREEN_WIDTH - nextButton.width / 2 - 100, SCREEN_HEIGHT - 200);
	//finishButton設定
	skipButton.setPicture("assets/Tutorial/skip.png");
	skipButton.setXAndY(0, SCREEN_HEIGHT - skipButton.height);
	//図解説明の画像
	memset(serif.picture, -1, MAX_STEP);
	serif.picture[2].setPicture("assets/Tutorial/pictures/WASD.png");
	serif.picture[2].x = SCREEN_WIDTH / 2 - serif.picture[2].width / 2;
	serif.picture[2].y = SCREEN_HEIGHT / 2 - 100;
	serif.picture[3].setPicture("assets/Tutorial/pictures/gauge.png");
	serif.picture[3].x = SCREEN_WIDTH / 2 - serif.picture[3].width / 2;
	serif.picture[3].y = SCREEN_HEIGHT / 2 - 100;
	serif.picture[4].setPicture("assets/Tutorial/pictures/button.png");
	serif.picture[4].x = SCREEN_WIDTH / 2 - serif.picture[4].width / 2;
	serif.picture[4].y = SCREEN_HEIGHT / 2 -100;
	serif.picture[5].setPicture("assets/Tutorial/pictures/drag.png");
	serif.picture[5].x = SCREEN_WIDTH / 2 - serif.picture[5].width / 2;
	serif.picture[5].y = SCREEN_HEIGHT / 2 -220;
	serif.picture[6].setPicture("assets/Tutorial/pictures/cost.png");
	serif.picture[6].setScale(3.0f);
	serif.picture[6].x = SCREEN_WIDTH / 2 - serif.picture[6].width / 2;
	serif.picture[6].y = SCREEN_HEIGHT / 2 - 100;
	serif.picture[7].setPicture("assets/Tutorial/pictures/button.png");
	serif.picture[7].x = SCREEN_WIDTH / 2 - serif.picture[7].width / 2;
	serif.picture[7].y = SCREEN_HEIGHT / 2 -100;
	serif.picture[8].handle = CreateSprite();
	serif.picture[8].setPicture("assets/Tutorial/pictures/leave.png");
	serif.picture[8].x = SCREEN_WIDTH / 2 - serif.picture[8].width / 2;
	serif.picture[8].y = SCREEN_HEIGHT / 2 - serif.picture[8].height;
	serif.picture[9].setPicture("assets/Tutorial/pictures/stem.png");
	serif.picture[9].x = SCREEN_WIDTH / 2 - serif.picture[9].width / 2;
	serif.picture[9].y = SCREEN_HEIGHT / 2 - serif.picture[9].height;
	serif.picture[10].setPicture("assets/Tutorial/pictures/root.png");
	serif.picture[10].x = SCREEN_WIDTH / 2 - serif.picture[10].width / 2;
	serif.picture[10].y = SCREEN_HEIGHT / 2 - serif.picture[10].height;
	serif.picture[11].setPicture("assets/Tutorial/pictures/.png");
	serif.picture[11].x = SCREEN_WIDTH / 2 - serif.picture[11].width / 2;
	serif.picture[11].y = SCREEN_HEIGHT / 2 - 100;
	//フォントの設定
	text.handle = CreateFont("assets/Font/font.tfd");
	//ガイド
	guideAnim[0] = CreateSprite("assets/Tutorial/seed1.png");
	guideAnim[1] = CreateSprite("assets/Tutorial/seed2.png");
	guide.width = GetSpriteTextureWidth(guideAnim[0]);
	guide.height = GetSpriteTextureHeight(guideAnim[0]);
	guide.setScale(2.0f);
	guide.x = SCREEN_WIDTH / 2 - magicNum(300);
	guide.y = SCREEN_HEIGHT / 2 + magicNum(150);
	//セリフ
	serif.x = guide.x + guide.width - magicNum(40);
	serif.y = guide.y - guide.height + magicNum(75);
	for (int i = 0; i < MAX_STEP;i++) {
		std::string path = "assets/Tutorial/sentence/sentence"+std::to_string(i+1)+".png";
		serif.serif[i] = CreateSprite(path.c_str());
	}
}
void tutorialRelease() {
	//ネクストボタン設定
	ReleaseSprite(nextButton.handle);
	//finishButton設定
	ReleaseSprite(finishButton.handle);
	//図解説明の画像
	for (Object picture : serif.picture) {
		ReleaseSprite(picture.handle);
	}
	//フォントの設定
	ReleaseFont(text.handle);
	//ガイド
	ReleaseSprite(guide.handle);
	for (int serif : serif.serif) {
		ReleaseSprite(serif);
	}
}
bool tutorialUpdate() {
	Time& clock = Time::instance();
	clock.timer++;
	animIndex = repeatIndex(std::size(guideAnim),3.0f);
	clickTutorial();
	if (serif.index == MAX_STEP) {
		setFadeScene(GAME);
		clock.timer = getSaveTimer();
		setFade(FADE_OUT);
	}
	Operation::instance().inRangeWindow();
	return true;
}
bool renderTutorial() {
	if (!(getScene() == TUTORIAL))return false;
	RenderSpriteScale(guideAnim[animIndex], guide.x, guide.y, guide.scale);
	if (serif.index < MAX_STEP) {
		RenderSpriteScale(serif.serif[serif.index], serif.x, serif.y, 1.0f);
		RenderSpriteScale(serif.picture[serif.index].handle, serif.picture[serif.index].x, serif.picture[serif.index].y, serif.picture[serif.index].scale);
	}
	if (serif.index < MAX_STEP - 1) {
		RenderButton(nextButton);
	}
	else {
		RenderButton(finishButton);
	}
	if(serif.index > 0) {
		RenderButton(backButton);
	}
	RenderButton(skipButton);
	//UIの強調表示
	switch (serif.index) {
	case 3:
		RenderSpriteTiled(hWindowFrame[8], 32, SCREEN_WIDTH - 256, 0, 256, 64);//ゲージの枠
		break;
	case 4:
		RenderSpriteTiled(hWindowFrame[8], 32, SCREEN_WIDTH - 300, SCREEN_HEIGHT - 120, 300, 120);//ボタンの枠
		break;
	case 6:
		RenderSpriteTiled(hWindowFrame[8], 32, SCREEN_WIDTH - 290, SCREEN_HEIGHT - 47, 96, 32);//コストの枠
		break;
	case 7:
		RenderSpriteTiled(hWindowFrame[8], 32, SCREEN_WIDTH - 300, SCREEN_HEIGHT - 120, 300, 120);//ボタンの枠
		break;
	}
	Operation operation = Operation::instance();
	RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
	return true;
}
void clickTutorial() {
	Operation& operation = Operation::instance();
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 0,0, HitBox::TOP_LEFT);
	HitBox nextButtonBox(nextButton.x, nextButton.y, nextButton.width, nextButton.height, HitBox::TOP_LEFT);
	finishButton.isMatchCorsor = false;
	nextButton.isMatchCorsor = false;
	if (HitCheck(mousePoint, nextButtonBox)) {
		nextButton.isMatchCorsor = true;
		finishButton.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getWoodButtonSE(), false, 0.3F);
			serif.index++;
		}
	}
	HitBox skipButtonBox(skipButton.x, skipButton.y, skipButton.width, skipButton.height, HitBox::TOP_LEFT);
	skipButton.isMatchCorsor = false;
	if (HitCheck(mousePoint, skipButtonBox)) {
		skipButton.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getWoodButtonSE(), false, 0.3F);
			serif.index = MAX_STEP;
		}
	}
	if (serif.index <= 0)return;
	HitBox backButtonBox(backButton.x, backButton.y, backButton.width, backButton.height, HitBox::TOP_LEFT);
	backButton.isMatchCorsor = false;
	if (HitCheck(mousePoint, backButtonBox)) {
	    backButton.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getWoodButtonSE(), false, 0.3F);
			serif.index--;
		}
	}
}