#include "title.h"
#include "../Sprite/object.h"
#include "../Master.h"
#include "../Operation.h"
#include "../time.h"
#include "../Animation/animation.h"
#include "../Sprite/Button/button.h"
#include "../Scene/SceneManager.h"
#include "../Fade/fade.h"
#include "../Sound/soundManager.h"
#include <cmath>
void moveBackground();
void judgeClick();
int seedAnim[8];
int seedAnimIndex = 0;
Object skyBackground1;
Object skyBackground2;
Object groundBackground1;
Object groundBackground2;
Button start;
Button exitGame;
int titleLogo = -1;
void initTitle() {
	//タイトルロゴ
	titleLogo = CreateSprite("assets/Title/title.png");
	//空の背景の初期設定
	skyBackground1.setPicture("assets/Title/titleSky.png");
	skyBackground1.setScale(SCALE);
	skyBackground1.x = 0;
	skyBackground1.y = 0;
	skyBackground2.setPicture("assets/Title/titleSky.png");
	skyBackground2.setScale(SCALE);
	skyBackground2.x = skyBackground1.width;
	skyBackground2.y = 0;
	//草原の背景の初期設定
	groundBackground1.setPicture("assets/Title/titleGround.png");
	groundBackground1.setScale(SCALE);
	groundBackground1.x = 0;
	groundBackground1.y = skyBackground1.height;
	groundBackground2.setPicture("assets/Title/titleGround.png");
	groundBackground2.setScale(SCALE);
	groundBackground2.x = groundBackground1.width;
	groundBackground2.y = groundBackground1.y;
	//種のアニメーションの初期設定
	seedAnim[0] = CreateSprite("assets/Title/seed1.png");
	seedAnim[1] = CreateSprite("assets/Title/seed2.png");
	seedAnim[2] = CreateSprite("assets/Title/seed3.png");
	seedAnim[3] = CreateSprite("assets/Title/seed4.png");
	seedAnim[4] = CreateSprite("assets/Title/seed5.png");
	seedAnim[5] = CreateSprite("assets/Title/seed6.png");
	seedAnim[6] = CreateSprite("assets/Title/seed7.png");
	seedAnim[7] = CreateSprite("assets/Title/seed8.png");
	//スタートボタンの初期設定
	start.setPicture("assets/Title/start.png");
	start.setXAndY(SCREEN_WIDTH - start.width - 50
		, SCREEN_HEIGHT - 200);
	//Exitボタンの初期設定
	exitGame.setPicture("assets/Title/exit.png");
	exitGame.setXAndY(SCREEN_WIDTH - exitGame.width - 50, SCREEN_HEIGHT - 100);
	
}
bool updateTitle() {
	Time& clock = Time::instance();
	clock.timer++;
	seedAnimIndex = repeatIndex(std::size(seedAnim), 7.0f);
	moveBackground();
	judgeClick();
	return true;
}
void judgeClick() {
	Operation& operation = Operation::instance();
    Time& clock = Time::instance();
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 2, 2, HitBox::TOP_LEFT);
	HitBox startBox(start.x, start.y, start.width, start.height, HitBox::TOP_LEFT);
	start.isMatchCorsor = false;
	if (HitCheck(mousePoint, startBox)) {
		start.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getSpreadPaperSE(),false,0.5F);
			setFadeScene(TUTORIAL);
			clock.timer = 0;
			setFade(FADE_OUT);
		}
	}
	HitBox exitBox(exitGame.x, exitGame.y, exitGame.width, exitGame.height, HitBox::TOP_LEFT);
	exitGame.isMatchCorsor = false;
	if (HitCheck(mousePoint, exitBox)) {
		exitGame.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			PlaySE(getSpreadPaperSE(),false,0.5F);
			std::exit(0);
		}
	}
}
void moveBackground() {
	int skyMoveSpeed = 1;
	int groundMoveSpeed = 3;
	skyBackground1.x -= skyMoveSpeed;
	if (skyBackground1.x <= -SCREEN_WIDTH) {
		skyBackground1.x = SCREEN_WIDTH + (skyBackground1.x + SCREEN_WIDTH);
	}
	skyBackground2.x -= skyMoveSpeed;
	if (skyBackground2.x <= -SCREEN_WIDTH) {
		skyBackground2.x = SCREEN_WIDTH + (skyBackground2.x+SCREEN_WIDTH);
	}
    groundBackground1.x -= groundMoveSpeed;
	if (groundBackground1.x <= -SCREEN_WIDTH) {
		groundBackground1.x = SCREEN_WIDTH + (groundBackground1.x + SCREEN_WIDTH);
	}
	groundBackground2.x -= groundMoveSpeed;
	if (groundBackground2.x <= -SCREEN_WIDTH) {
		groundBackground2.x = SCREEN_WIDTH + (groundBackground2.x + SCREEN_WIDTH);
	}
}
bool renderTitle() {
	if (!(getScene() == TITLE))return false;
	RenderSpriteScale(skyBackground1.handle, skyBackground1.x, skyBackground1.y, skyBackground1.scale);
	RenderSpriteScale(skyBackground2.handle, skyBackground2.x, skyBackground2.y, skyBackground2.scale);
	RenderSpriteScale(groundBackground1.handle, groundBackground1.x, groundBackground1.y, groundBackground1.scale);
	RenderSpriteScale(groundBackground2.handle, groundBackground2.x, groundBackground2.y, groundBackground2.scale);
	RenderButton(start);
	RenderButton(exitGame);
	RenderSpritePos(titleLogo,SCREEN_WIDTH/2 - 250,(int)magicNum(100));
	RenderSpritePos(seedAnim[seedAnimIndex],SCREEN_WIDTH / 2 - 32,SCREEN_HEIGHT / 2 + (int)magicNum(150));
	Operation operation = Operation::instance();
	RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
	return true;
}
void releaseTitle() {
	ReleaseSprite(titleLogo);
	ReleaseSprite(skyBackground1.handle);
	ReleaseSprite(skyBackground2.handle);
	ReleaseSprite(groundBackground1.handle);
	ReleaseSprite(groundBackground2.handle);
	for (int anim : seedAnim) {
		ReleaseSprite(anim);
	}
	ReleaseSprite(start.handle);
	ReleaseSprite(exitGame.handle);
}