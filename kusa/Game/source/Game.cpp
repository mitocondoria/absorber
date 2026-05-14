#include <GWLib.h>
#include "../stage.h"
#include "Game.h"
#include "Master.h"
#include "UtilityAsset.h"
#include "Sprite/object.h"
#include "Player/player.h"
#include "Sprite/gauge/Gauge.h"
# include <iostream>
#include <queue>
#pragma comment(lib, "winmm.lib")
#if USE_IMGUI
#include "imgui/imgui.h"
#include "SystemGUI.h"
#endif
#include "Math/myMath.h"
#include "Sound/soundManager.h"
#include "Sprite/Background/background.h"
#include "Sprite/Plant/grower.h"
#include "Sprite/Plant/Stem/stem.h"
#include "Sprite/Plant/root/root.h"
#include "Sprite/Plant/Leave/leave.h"
#include "Sprite/Treasures/treasure.h"
#include "Event/event.h"
#include "Event/eventManager.h"
#include "Event/some/thunderstorm.h"
#include "suction.h"
#include "Operation.h"
#include "Map/map.h"
#include "time.h"
#include "grow.h"
#include "Title/title.h"
#include "Tutorial/tutorial.h"
#include "Click/click.h"
#include "clear.h"
#include "Sprite/Button/button.h"
#include "Fade/fade.h"
#include "Scene/SceneManager.h"
#include "ResourceParticles/resourceParticles.h"
#include "Option/option.h"
//独自関数
void RenderNumber(int num, float x, float y, float scale, float space);
bool withinRange(int num, int min, int max);
void mousePredictionPlace();
void mousePredictionPlaceRange();
void EventRender();
void eventInit();
void GameMainUpdate();
void RenderMainGame();
void RenderMainGameUI();
void RenderGameOverUI();
//ゲーム情報
bool gameOverOnlyFirst = true;
int gameoverPhoto = -1;
Object score_board;
//ダイヤモンド画像
Treasure diamond;
int disDiamond = -1;
Game& Game::instance() {
	static Game game;
	return game;
}
// 初期化処理
void Game::GameInitialize()
{
	Player& player = Player::instance();
	Time& clock = Time::instance();
	Operation& operation = Operation::instance();
	//ランダムのシード値変更
	srand((unsigned int)time(nullptr));
	//依存関係の明示
	Plant& plant = Plant::instance();
	RootMaster& rootMaster = RootMaster::instance();
	StemMaster& stemMaster = StemMaster::instance();
	LeaveMaster& leaveMaster = LeaveMaster::instance();
	//シーン
	setScene(TITLE);
	//プレイヤーのあれこれ
	player.haveMaterials(150, 150);
	player.havePlantBox();
	clock.timer = 0;
	player.score = 0;
	operation.mouse.click_mode = 0;
	//フェードイン・フェードアウトの画像
	initFade();
	//ゲームオーバー&クリアUI
	initClear();
	gameoverPhoto = CreateSprite("assets/gameover.png");
	operation.continue_button.setPicture("assets/continue.png");
	operation.continue_button.setXAndY(SCREEN_WIDTH - operation.continue_button.width - 50, SCREEN_HEIGHT - operation.continue_button.height - 100);
	//スコアボード
	score_board.setPicture("assets/score_board.png");
	//水ゲージと光ゲージの土台
	GaugeMaster::instance().gauge_window.setXAndY(SCREEN_WIDTH - 256, 0);
	//根源の種画像の設定
	plant.setPicture("assets/seed.png");
	plant.setScale(0.5);
	plant.setXAndY(SCREEN_WIDTH / 2 - plant.width / 2, SCREEN_HEIGHT / 2 - plant.height / 2);
	plant.mapX = WORLD_WIDTH / 2;
	plant.mapY = WORLD_HEIGHT / 2;
	plant.kind = "plant";
	//背景画像
	Background& background = Background::instance();
	background.main = CreateSprite("assets/Background/background.png");
	background.sky = CreateSprite("assets/Background/sky.png");
	background.dirt = CreateSprite("assets/Background/dirt.png");
	background.rain0 = CreateSprite("assets/Background/background_rain0.png");
	background.rain1 = CreateSprite("assets/Background/background_rain1.png");
	//水ゲージ
	water_gauge.setPicture("assets/Gauge/water_gauge.png");
	water_gauge.setXAndY(GaugeMaster::instance().gauge_window.x, GaugeMaster::instance().gauge_window.y);
	water_gauge.setNumberXAndY(SCREEN_WIDTH - water_gauge.numberWidth, water_gauge.y);
	temp_water = CreateSprite("assets/Material/water_material.png");
	temp_depletion_water = CreateSprite("assets/Material/depletionWater.png");
	//光ゲージ
	light_gauge.setPicture("assets/Gauge/light_gauge.png");
	light_gauge.setXAndY(GaugeMaster::instance().gauge_window.x, water_gauge.y + water_gauge.height);
	light_gauge.setNumberXAndY(SCREEN_WIDTH - light_gauge.numberWidth, light_gauge.y);
	temp_light = CreateSprite("assets/Material/light_material.png");
	temp_depletion_light = CreateSprite("assets/Material/depletionLight.png");
	//障害物石画像
	temp_stone = CreateSprite("assets/stone.png");
	//根ボタン
	if (true) {
		rootMaster.root_button.setPictureAndFrame("assets/OperationUi/root_icon.png");
		rootMaster.root_button.setScale(0.7);
		rootMaster.root_button.setXAndYAndFrame(SCREEN_WIDTH - rootMaster.root_button.width * 1.5 - 20, SCREEN_HEIGHT - rootMaster.root_button.height * 1.5 - 20);
		rootMaster.root_water_gauge.handle = water_gauge.handle;
		rootMaster.root_water_gauge.width = GetSpriteTextureWidth(rootMaster.root_water_gauge.handle);
		rootMaster.root_water_gauge.height = GetSpriteTextureHeight(rootMaster.root_water_gauge.handle);
		rootMaster.root_water_gauge.setScale(0.4);
		rootMaster.root_water_gauge.setXAndY(rootMaster.root_button.x - rootMaster.root_water_gauge.width, rootMaster.root_button.y + rootMaster.root_button.height);
		rootMaster.root_water_gauge.setNumberXAndY(rootMaster.root_button.x, rootMaster.root_button.y + rootMaster.root_button.height);
		rootMaster.root_light_gauge.handle = light_gauge.handle;
		rootMaster.root_light_gauge.width = GetSpriteTextureWidth(rootMaster.root_light_gauge.handle);
		rootMaster.root_light_gauge.height = GetSpriteTextureHeight(rootMaster.root_light_gauge.handle);
		rootMaster.root_light_gauge.setScale(0.4);
		rootMaster.root_light_gauge.setXAndY(rootMaster.root_button.x + rootMaster.root_button.width - rootMaster.root_light_gauge.width, rootMaster.root_button.y + rootMaster.root_button.height);
		rootMaster.root_light_gauge.setNumberXAndY(rootMaster.root_button.x + rootMaster.root_button.width, rootMaster.root_button.y + rootMaster.root_button.height);
		rootMaster.temp_root[0] = CreateSprite("assets/Root/root360.png");
		rootMaster.temp_root[1] = CreateSprite("assets/Root/root270.png");
		rootMaster.temp_root[2] = CreateSprite("assets/Root/root90.png");
		rootMaster.temp_root[3] = CreateSprite("assets/Root/root180.png");
	}
	//葉ボタン
	if (true) {
		leaveMaster.leave_button.setPictureAndFrame("assets/OperationUi/leave_icon.png");
		leaveMaster.leave_button.setScale(0.7);
		leaveMaster.leave_button.setXAndYAndFrame(rootMaster.root_button.x - rootMaster.root_button.width * 2, rootMaster.root_button.y);
		leaveMaster.leave_water_gauge.handle = water_gauge.handle;
		leaveMaster.leave_water_gauge.width = GetSpriteTextureWidth(leaveMaster.leave_water_gauge.handle);
		leaveMaster.leave_water_gauge.height = GetSpriteTextureHeight(leaveMaster.leave_water_gauge.handle);
		leaveMaster.leave_water_gauge.setScale(0.4);
		leaveMaster.leave_water_gauge.setXAndY(leaveMaster.leave_button.x - leaveMaster.leave_water_gauge.width, leaveMaster.leave_button.y + leaveMaster.leave_button.height);
		leaveMaster.leave_water_gauge.setNumberXAndY(leaveMaster.leave_button.x, leaveMaster.leave_button.y + leaveMaster.leave_button.height);
		leaveMaster.leave_light_gauge.handle = light_gauge.handle;
		leaveMaster.leave_light_gauge.width = GetSpriteTextureWidth(leaveMaster.leave_light_gauge.handle);
		leaveMaster.leave_light_gauge.height = GetSpriteTextureHeight(leaveMaster.leave_light_gauge.handle);
		leaveMaster.leave_light_gauge.setScale(0.4);
		leaveMaster.leave_light_gauge.setXAndY(leaveMaster.leave_button.x + leaveMaster.leave_button.width - leaveMaster.leave_light_gauge.width, leaveMaster.leave_button.y + leaveMaster.leave_button.height);
		leaveMaster.leave_light_gauge.setNumberXAndY(leaveMaster.leave_button.x + leaveMaster.leave_button.width, leaveMaster.leave_button.y + leaveMaster.leave_button.height);
		leaveMaster.temp_leave = CreateSprite("assets/leave.png");
	}
	//茎ボタン
	if (true) {
		stemMaster.stem_button.setPictureAndFrame("assets/OperationUi/stem_icon.png");
		stemMaster.stem_button.setScale(0.7);
		stemMaster.stem_button.setXAndYAndFrame(leaveMaster.leave_button.x - leaveMaster.leave_button.width * 2, leaveMaster.leave_button.y);
		stemMaster.stem_water_gauge.handle = water_gauge.handle;
		stemMaster.stem_water_gauge.width = GetSpriteTextureWidth(stemMaster.stem_water_gauge.handle);
		stemMaster.stem_water_gauge.height = GetSpriteTextureHeight(stemMaster.stem_water_gauge.handle);
		stemMaster.stem_water_gauge.setScale(0.4);
		stemMaster.stem_water_gauge.setXAndY(stemMaster.stem_button.x - stemMaster.stem_water_gauge.width, stemMaster.stem_button.y + stemMaster.stem_button.height);
		stemMaster.stem_water_gauge.setNumberXAndY(stemMaster.stem_button.x, stemMaster.stem_button.y + stemMaster.stem_button.height);
		stemMaster.stem_light_gauge.handle = light_gauge.handle;
		stemMaster.stem_light_gauge.width = GetSpriteTextureWidth(stemMaster.stem_light_gauge.handle);
		stemMaster.stem_light_gauge.height = GetSpriteTextureHeight(stemMaster.stem_light_gauge.handle);
		stemMaster.stem_light_gauge.setScale(0.4);
		stemMaster.stem_light_gauge.setXAndY(stemMaster.stem_button.x + stemMaster.stem_button.width - stemMaster.stem_light_gauge.width, stemMaster.stem_button.y + stemMaster.stem_button.height);
		stemMaster.stem_light_gauge.setNumberXAndY(stemMaster.stem_button.x + stemMaster.stem_button.width, stemMaster.stem_button.y + stemMaster.stem_button.height);
		stemMaster.temp_stem[0] = CreateSprite("assets/Stem/stem360.png");
		stemMaster.temp_stem[1] = CreateSprite("assets/Stem/stem270.png");
		stemMaster.temp_stem[2] = CreateSprite("assets/Stem/stem90.png");
		stemMaster.temp_stem[3] = CreateSprite("assets/Stem/stem180.png");
	}
	//背景オブジェクト
	initCloudPic();
	//タイトル
	initTitle();
	//チュートリアル
	tutorialInit();
	//オプション
	initOption();
	//設置予想画像
	setPredictionLinePic(CreateSprite("assets/predictionLine.png"));
	//資源輸送パーティクル画像
	initResourceParticles();
	//ダイヤモンド画像
	diamond.setPicture("assets/bloom.png");
	disDiamond = CreateSprite("assets/disBloom.png");
	//マウス
	operation.mouse.photo = CreateSprite("assets/mouse.png");
	operation.mouse.width = GetSpriteTextureWidth(operation.mouse.photo);
	operation.mouse.height = GetSpriteTextureHeight(operation.mouse.photo);
	ShowCursor(false);
	operation.nowVec = operation.getMousePos();
	operation.keepVec = operation.nowVec;
	//イベント
	EventManager::instance().setUnCofirmedCooltime();
	eventInit();
	//サウンド
	initSE();
	PlaySE(getSunnySE(),true,0.05F);
	setBackgroundSE(getSunnySE());
	//マップ設定
	Map& map = Map::instance();
	map.setMaterials(temp_water, temp_light, temp_stone,diamond);
	map.initBackground();
}
void eventInit() {
	ThunderSprite = CreateSprite("assets/Event/thunder.png");
	EventManager::instance().benefit.setPicture("assets/message/benefit.png");
	EventManager::instance().note.setPicture("assets/message/note.png");
	EventManager::instance().danger.setPicture("assets/message/danger.png");
	//ログ
	EventManager::instance().thunderstormLog = CreateSprite("assets/message/thunder.png");
	EventManager::instance().rainLog = CreateSprite("assets/message/rain.png");
	EventManager::instance().sunnyLog = CreateSprite("assets/message/sunny.png");
}
void Game::reset() {
	Player& player = Player::instance();
	Time& clock = Time::instance();
	Map& map = Map::instance();
	player.haveMaterials(150, 150);
	player.havePlantBox();
	clock.timer = 0;
	player.score = 0;
	player.posX = 0;
	player.posY = 0;
	player.haveLeaves.clear();
	player.haveStems.clear();
	player.haveRoots.clear();
	getResourceParticles().clear();
	setSaveTimer(0);
	Operation::instance().mouse.click_mode = 0;
	EventManager::instance().event = nullptr;
	gameOverOnlyFirst = true;
	EventManager::instance().isExecuting = false;
	StopSE(getBackgroundSE());
	PlaySE(getSunnySE(), false, 0.05F);
	setBackgroundSE(getSunnySE());
	resetTutorial();
	EventManager::instance().eventUnConfirmedCooltime = 0;
	player.hasDiamond = 0;
	Plant::instance().setXAndY(SCREEN_WIDTH / 2 - Plant::instance().width / 2, SCREEN_HEIGHT / 2 - Plant::instance().height / 2);
	Plant::instance().mapX = WORLD_WIDTH / 2;
	Plant::instance().mapY = WORLD_HEIGHT / 2;
	map.setMaterials(temp_water, temp_light,temp_stone,diamond);
	map.initBackground();
}

// 終了処理
void Game::GameFinalize()
{
	ReleaseSprite(gameoverPhoto);
	ReleaseSprite(score_board.handle);
	ReleaseSprite(Operation::instance().continue_button.handle);
	ReleaseSprite(Plant::instance().handle);
	ReleaseSprite(water_gauge.handle);
	ReleaseSprite(light_gauge.handle);
	ReleaseSprite(RootMaster::instance().root_button.handle);
	ReleaseSprite(StemMaster::instance().stem_button.handle);
	ReleaseSprite(LeaveMaster::instance().leave_button.handle);
	ReleaseSprite(diamond.handle);
	ReleaseSprite(getPredictionLinePic());
	Background& background = Background::instance();
	ReleaseSprite(background.main);
	ReleaseSprite(background.sky);
	ReleaseSprite(background.dirt);
	releaseCloudPic();
	for (int root : RootMaster::instance().temp_root) {
		ReleaseSprite(root);
	}
	for (int stem : StemMaster::instance().temp_stem) {
		ReleaseSprite(stem);
	}
	ReleaseSprite(LeaveMaster::instance().temp_leave);
	releaseTitle();
	tutorialRelease();
	releaseOption();
	releaseFade();
	releaseResourceParticles();
	releaseSE();
	releaseClear();
	ReleaseSprite(temp_water);
	ReleaseSprite(temp_stone);
	ReleaseSprite(temp_light);
	ReleaseSprite(temp_water);
	ReleaseSprite(temp_depletion_water);
	ReleaseSprite(temp_depletion_light);
	ReleaseSE(getWoodButtonSE());
	ReleaseSE(getErrorSE());
	ReleaseSE(getGrowSE());
	ReleaseSE(getThunderSE());
	ReleaseSE(getMessageSE());
}


// 更新
void Game::GameUpdate()
{
	Operation& operation = Operation::instance();
	operation.nowVec = operation.getMousePos();
	operation.mouse.mouseRot = 0.0f;
	if (IsKeyPress(VK_LBUTTON))operation.mouse.mouseRot = -15.0f;
	switch (getScene()) {
	case TITLE:
		updateTitle();
		break;
	case TUTORIAL:
		tutorialUpdate();
		break;
	case GAME:
		GameMainUpdate();
		break;
	case OPTION:
		updateOption();
		break;
	case GAMEOVER:
		gameFinishClick();
		break;
	case CLEAR:
		gameFinishClick();
		updateClear();
		break;
	}
}    
void GameMainUpdate() {
	Time& clock = Time::instance();
	clock.timer++;
	Operation& operation = Operation::instance();
	Player& player = Player::instance();
	Map& map = Map::instance();
	if (clock.timer % clock.indecreaseTime == 0 && player.light > 0 && player.water > 0) {
		player.light--;
		player.water--;
	}
	if (player.water <= 0 || player.light <= 0) {
		setFadeScene(GAMEOVER);
		setFade(FADE_OUT);
		if (gameOverOnlyFirst) {
			StopSE(getBackgroundSE());
			PlaySE(getGameOverSE(), false, 0.5F);
			gameOverOnlyFirst = false;
		}
	}
	else {
		EventManager::instance().decideEvent(EventManager::instance().event);
	}
	if (player.hasDiamond >= map.diamond_num) {
		setFadeScene(CLEAR);
		setFade(FADE_OUT);
	}
	clickManager();
	for (auto& cloud : map.cloudMap) {
		cloud.flowing();
	}
	if (clock.timer % clock.indecreaseTime == 0) {
		Suction::instance().suction();
	}
	updateResourceParticle();
	operation.updatePos();
	operation.inRangeWindow();
	operation.keepVec = operation.nowVec;
}

	bool withinRange(int num, int min, int max) {
		if (num < min) return false;
		if (num >= max) return false;
		return true;
	}
	// 描画
	void Game::GameRender()
	{
		if (getScene() == GAME || getScene() == TUTORIAL || getScene() == OPTION) {
			RenderMainGame();
		}

	}
	void RenderMainGame() {
		Operation& operation = Operation::instance();
		Plant& plant = Plant::instance();
		Map& map = Map::instance();
		Player& player = Player::instance();
		for (int col = operation.leftUp[1] / 3200; col <= operation.rightDown[1] / 3200;col++) {
			for (int row = operation.leftUp[0] / 3200;row <= operation.rightDown[0] / 3200;row++) {
				RenderSpritePos(map.backgroundMap[col][row].handle
					, map.backgroundMap[col][row].x + player.posX
					, map.backgroundMap[col][row].y + player.posY, false);
			}
		}
		for (Cloud& cloud : map.cloudMap) {
			cloud.renderCloud();
		}
		if (getScene() != TUTORIAL) {
			for (int col = operation.leftUp[1] / 32; col <= operation.rightDown[1] / 32;col++) {
				for (int row = operation.leftUp[0] / 32;row <= operation.rightDown[0] / 32;row++) {
					if (map.tileMap[col][row]->handle != -1) {
						RenderSpriteRot(map.tileMap[col][row]->handle
							, map.tileMap[col][row]->x + player.posX
							, map.tileMap[col][row]->y + player.posY
							, ToRadian(map.tileMap[col][row]->rotate)
							, map.tileMap[col][row]->scale
							, false);
					}
				}
			}
			for (ResourceParticles& resourceParticle : getResourceParticles()) {
				if (operation.leftUp[1] / 32 > (resourceParticle.mapY+resourceParticle.height) / 32
					&& operation.rightDown[1] / 32 <= resourceParticle.mapY / 32
					&& operation.leftUp[0] / 32 > (resourceParticle.mapX + resourceParticle.width) / 32
					&& operation.rightDown[0] / 32 <= resourceParticle.mapX / 32)continue;
				RenderSpriteScale(resourceParticle.handle
					, resourceParticle.x + player.posX
					, resourceParticle.y + player.posY
					, resourceParticle.scale);
			}
			/*for (int col = operation.leftUp[1] / 32; col <= operation.rightDown[1] / 32;col++) {
				for (int row = operation.leftUp[0] / 32;row <= operation.rightDown[0] / 32;row++) {
					if (map.tileMap[col][row]->handle != -1) {
						RenderNumber(map.tileMap[col][row]->getDistanceToSeed()
							, map.tileMap[col][row]->x + player.posX
							, map.tileMap[col][row]->y + player.posY
							, 0.2f
							, 10);
					}
				}
			}*/
		}
		RenderSpriteScale(plant.handle
			, plant.x + player.posX
			, plant.y + player.posY
			, plant.scale
			, false);
		if (getScene() != TUTORIAL) {
			EventRender();
		}
	}
	void EventRender() {
		if (EventManager::instance().event == nullptr) return;
		EventManager::instance().event->graphic();
	}

	// UI描画
	void Game::GameRenderUI()
	{
		switch (getScene()) {
		case TITLE:
			renderTitle();
			break;
		case TUTORIAL:
			RenderMainGameUI();
			renderTutorial();
			break;
		case GAME:
			RenderMainGameUI();
			break;
		case OPTION:
			RenderMainGameUI();
			RenderOption();
			break;
		case GAMEOVER:
			RenderGameOverUI();
			break;
		case CLEAR:
			RenderClear();
			break;
		}
		fadeManager();
	}
	void RenderGameOverUI() {
		Operation& operation = Operation::instance();
		RenderSpriteScale(gameoverPhoto, 0, 0, SCALE);
		RenderButton(operation.continue_button);
		RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
	}
	void RenderMainGameUI() {
		Operation& operation = Operation::instance();
		Plant& plant = Plant::instance();
		Map& map = Map::instance();
		Player& player = Player::instance();
		GaugeMaster& gaugeMaster = GaugeMaster::instance();
		RootMaster& rootMas = RootMaster::instance();
		StemMaster& stemMas = StemMaster::instance();
		LeaveMaster& leaveMas = LeaveMaster::instance();
		if (getScene() != TUTORIAL) {
			if (operation.isDrag) {
				mousePredictionPlaceRange();
			}
			else {
				mousePredictionPlace();
			}
		}
		RenderSpriteTiled(hWindowFrame[5], 32, gaugeMaster.gauge_window.x, gaugeMaster.gauge_window.y, 256, 64);
		//水ゲージ
		RenderSpritePos(water_gauge.handle, water_gauge.x, water_gauge.y, false);
		RenderNumber(player.water, water_gauge.numberX, water_gauge.numberY + 8, 0.2f, 20);
		//光ゲージ
		RenderSpritePos(light_gauge.handle, light_gauge.x, light_gauge.y, false);
		RenderNumber(player.light, light_gauge.numberX, light_gauge.numberY, 0.2f, 20);
		//根を生やすボタン
		RenderButtonAndFrame(rootMas.root_button, hWindowFrame[3]);
		if (operation.mouse.click_mode == 1) {
			RenderButtonAndFrame(rootMas.root_button, hWindowFrame[4]);
		}
		Root root;
		RenderSpriteScale(rootMas.root_water_gauge.handle, rootMas.root_water_gauge.x, rootMas.root_water_gauge.y, rootMas.root_water_gauge.scale, false);
		RenderNumber(root.cost_water, rootMas.root_water_gauge.numberX, rootMas.root_water_gauge.numberY, rootMas.root_water_gauge.scale - 0.25, rootMas.root_water_gauge.numberWidth / rootMas.root_water_gauge.scale);
		RenderSpriteScale(rootMas.root_light_gauge.handle, rootMas.root_light_gauge.x, rootMas.root_light_gauge.y, rootMas.root_light_gauge.scale, false);
		RenderNumber(root.cost_light, rootMas.root_light_gauge.numberX, rootMas.root_light_gauge.numberY, rootMas.root_light_gauge.scale - 0.25, rootMas.root_light_gauge.numberWidth / rootMas.root_light_gauge.scale);
		//茎を生やすボタン
		RenderButtonAndFrame(stemMas.stem_button, hWindowFrame[3]);
		if (operation.mouse.click_mode == 2) {
			RenderButtonAndFrame(stemMas.stem_button, hWindowFrame[4]);
		}
		Stem stem;
		RenderSpriteScale(stemMas.stem_water_gauge.handle, stemMas.stem_water_gauge.x, stemMas.stem_water_gauge.y, stemMas.stem_water_gauge.scale, false);
		RenderNumber(stem.cost_water, stemMas.stem_water_gauge.numberX, stemMas.stem_water_gauge.numberY, stemMas.stem_water_gauge.scale - 0.25, stemMas.stem_water_gauge.numberWidth / stemMas.stem_water_gauge.scale);
		RenderSpriteScale(stemMas.stem_light_gauge.handle, stemMas.stem_light_gauge.x, stemMas.stem_light_gauge.y, stemMas.stem_light_gauge.scale, false);
		RenderNumber(stem.cost_light, stemMas.stem_light_gauge.numberX, stemMas.stem_light_gauge.numberY, stemMas.stem_light_gauge.scale - 0.25, stemMas.stem_light_gauge.numberWidth / stemMas.stem_light_gauge.scale);
		//葉を生やすボタン
		RenderButtonAndFrame(leaveMas.leave_button, hWindowFrame[3]);
		if (operation.mouse.click_mode == 3) {
			RenderButtonAndFrame(leaveMas.leave_button, hWindowFrame[4]);
		}
		Leave leave;
		RenderSpriteScale(leaveMas.leave_water_gauge.handle, leaveMas.leave_water_gauge.x, leaveMas.leave_water_gauge.y, leaveMas.leave_water_gauge.scale, false);
		RenderNumber(leave.cost_water, leaveMas.leave_water_gauge.numberX, leaveMas.leave_water_gauge.numberY, leaveMas.leave_water_gauge.scale - 0.25, leaveMas.leave_water_gauge.numberWidth / leaveMas.leave_water_gauge.scale);
		RenderSpriteScale(leaveMas.leave_light_gauge.handle, leaveMas.leave_light_gauge.x, leaveMas.leave_light_gauge.y, leaveMas.leave_light_gauge.scale, false);
		RenderNumber(leave.cost_light, leaveMas.leave_light_gauge.numberX, leaveMas.leave_light_gauge.numberY, leaveMas.leave_light_gauge.scale - 0.25, leaveMas.leave_light_gauge.numberWidth / leaveMas.leave_light_gauge.scale);
		//ダイヤモンドの数
		for (int i = 0;i < map.diamond_num;i++) {
			RenderSpriteTiled(hWindowFrame[WindowNoDiamond], 32, score_board.width + i * diamond.width * 2, 0, diamond.width * 2, diamond.height * 2);
			int nowPic = disDiamond;
			if (i < player.hasDiamond)nowPic = diamond.handle;
			if (nowPic == diamond.handle)RenderSpriteTiled(hWindowFrame[WindowGetDiamond], 32, score_board.width + i * diamond.width * 2, 0, diamond.width * 2, diamond.height * 2);
			RenderSpritePos(nowPic, (score_board.width + diamond.width / 2) + i * (diamond.width * 2), (float)diamond.height / 2, false);
		}
		//スコアボード
		RenderSpritePos(score_board.handle, 0, 0, false);
		RenderNumber(player.score, 100, 60, 0.3f, 20);
		//設定ボタン
		RenderButton(getOptionButton());
		//マウス
		if(getScene() == GAME)RenderSpriteRot(operation.mouse.photo, operation.nowVec.screenX, operation.nowVec.screenY, ToRadian(operation.mouse.mouseRot));
		//デバック用
		/*RenderNumber(, 200, SCREEN_HEIGHT - 100, 0.5f, 30);*/
	}
	void RenderNumber(int num, float x, float y, float scale, float space)
	{
		if (num == 0) {
			RenderSpriteScale(hNumber[0], x, y, scale);
		}
		int digit = 1;
		for (int i = 0; digit <= num; i++) {
			RenderSpriteScale(hNumber[(num / digit) % 10], x - i * space, y, scale);
			digit *= 10;
		}
	}
	void mousePredictionPlaceRange() {
		Player& player = Player::instance();
		Root root;
		Stem stem;
		Leave leave;
		if (predictionPlaces.size() > 3) {
			bool temp = false;
		}
		for (int i = 0;i < predictionPlaces.size();i++) {
			auto [row, col] = predictionPlaces[i];
			if ((Operation::instance().mouse.click_mode != 1 || !canEnter("plant", "root", col, row, root))
				&& (Operation::instance().mouse.click_mode != 2 || !canEnter("plant", "stem", col, row, stem))
				&& (Operation::instance().mouse.click_mode != 3 || !canEnter("leave", "stem", col, row, leave))) continue;
			int screen_x = row * 32 - Plant::instance().mapX + Plant::instance().x + Player::instance().posX;
			int screen_y = col * 32 - Plant::instance().mapY + Plant::instance().y + Player::instance().posY;
			RenderSpritePos(getPredictionLinePic(), screen_x, screen_y, false);
		}
	}
	void mousePredictionPlace() {
		Operation& operation = Operation::instance();
		Player& player = Player::instance();
		if (operation.mouse.click_mode == 0) return;
		int world_row = operation.nowVec.mapX / 32;
		int world_col = operation.nowVec.mapY / 32;
		Root root;
		Stem stem;
		Leave leave;
		if ((operation.mouse.click_mode != 1 || !canEnter("plant", "root", world_col, world_row, root))
			&& (operation.mouse.click_mode != 2 || !canEnter("plant", "stem", world_col, world_row, stem))
			&& (operation.mouse.click_mode != 3 || !canEnter("leave", "stem", world_col, world_row, leave))) {
			return;
		}
		int screen_x = world_row * 32 - Plant::instance().mapX + Plant::instance().x + Player::instance().posX;
		int screen_y = world_col * 32 - Plant::instance().mapY + Plant::instance().y + Player::instance().posY;
		RenderSpritePos(getPredictionLinePic(), screen_x, screen_y, false);
	} 