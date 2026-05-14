#include "click.h"
#include "../Operation.h"
#include "../Game.h"
#include "../Player/player.h"
#include "../Map/map.h"
#include "../Sprite/Plant/Root/root.h"
#include "../Sprite/Plant/Stem/stem.h"
#include "../Sprite/Plant/Leave/leave.h"
#include "../grow.h"
#include "../Scene/SceneManager.h"
#include "../Fade/fade.h"
#include "../Option/option.h"
#include "../time.h"
void clickManager() {
	push();
	press();
	release();
}
void gameFinishClick() {
	Operation& operation = Operation::instance();
	Game& game = Game::instance();
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 2, 2, HitBox::TOP_LEFT);
	HitBox continueBox(operation.continue_button.x, operation.continue_button.y, operation.continue_button.width, operation.continue_button.height, HitBox::TOP_LEFT);
	operation.continue_button.isMatchCorsor = false;
	if (HitCheck(mousePoint, continueBox)) {
		operation.continue_button.isMatchCorsor = true;
		if (IsKeyPush(VK_LBUTTON)) {
			setFadeScene(TITLE);
			setFade(FADE_OUT);
			PlaySE(getWoodButtonSE(), false, 0.3F);
			game.reset();
		}
	}
	return;
}
void push() {
	Operation& operation = Operation::instance();
	Time& clock = Time::instance();
	Game& game = Game::instance();
	Map& map = Map::instance();
	Player& player = Player::instance();
	HitBox mousePoint(operation.nowVec.screenX, operation.nowVec.screenY, 2, 2, HitBox::TOP_LEFT);
	bool first_touch = true;
	RootMaster::instance().root_button.isMatchCorsor = false;
	HitBox rootBox(RootMaster::instance().root_button.frameX, RootMaster::instance().root_button.frameY, RootMaster::instance().root_button.widthFrame, RootMaster::instance().root_button.heightFrame, HitBox::TOP_LEFT);
	if (HitCheck(mousePoint, rootBox))
	{
		if(IsKeyPush(VK_LBUTTON))selectRootButton(first_touch);
		RootMaster::instance().root_button.isMatchCorsor = true;
	}
	StemMaster::instance().stem_button.isMatchCorsor = false;
	HitBox stemBox(StemMaster::instance().stem_button.frameX, StemMaster::instance().stem_button.frameY, StemMaster::instance().stem_button.widthFrame, StemMaster::instance().stem_button.heightFrame, HitBox::TOP_LEFT);
	if (HitCheck(mousePoint, stemBox))
	{
		if (IsKeyPush(VK_LBUTTON))selectStemButton(first_touch);
		StemMaster::instance().stem_button.isMatchCorsor = true;
	}
	LeaveMaster::instance().leave_button.isMatchCorsor = false;
	HitBox leaveBox(LeaveMaster::instance().leave_button.frameX, LeaveMaster::instance().leave_button.frameY, LeaveMaster::instance().leave_button.widthFrame, LeaveMaster::instance().leave_button.heightFrame, HitBox::TOP_LEFT);
	if (HitCheck(mousePoint, leaveBox))
	{
		if (IsKeyPush(VK_LBUTTON))selectLeaveButton(first_touch);
		LeaveMaster::instance().leave_button.isMatchCorsor = true;
	}
	getOptionButton().isMatchCorsor = false;
	HitBox optionBox(getOptionButton().x, getOptionButton().y, getOptionButton().width, getOptionButton().height, HitBox::TOP_LEFT);
	if (HitCheck(mousePoint, optionBox))
	{
		if (IsKeyPush(VK_LBUTTON)) {
			setScene(OPTION);
			setSaveTimer(clock.timer);
			PlaySE(getWoodButtonSE(), false, 0.3F);
		}
		getOptionButton().isMatchCorsor = true;
	}
	if (IsKeyPush(VK_LBUTTON) && first_touch) {
		startDrag();
	}
	if (IsKeyPush(VK_RBUTTON)) {
		cancelDrag();
	}
}
void press() {
	if (IsKeyPress(VK_LBUTTON)) {
		draging();
	}
}
void release() {
	if (IsKeyRelease(VK_LBUTTON)) {
		decideTile();
	}
}