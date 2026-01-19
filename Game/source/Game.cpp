#include <GWLib.h>
#include "../stage.h"
#include "Game.h"
#include "UtilityAsset.h"
#include "Sprite/object.h"
#include "Player/player.h"
#include "Sprite/gauge/Gauge.h"
#include "Map/map.h"
# include <iostream>
#include <queue>

#if USE_IMGUI
#include "imgui/imgui.h"
#include "SystemGUI.h"
void DebugMenu();
#endif
#include "Sprite/Plant/grower.h"
#include "Sprite/Plant/Stem/stem.h"
#include "Sprite/Plant/root/root.h"
#include "Sprite/Plant/Leave/leave.h"
#include "Sprite/Treasures/treasure.h"
//独自関数
void RenderNumber(int num, float x, float y, float scale, float space);
void reset();
void grow();
void suction();
void secureRoute();
float mouseVecX(float x);
float mouseVecY(float y);
void updatePos(POINT mousePos);
bool withinRange(int num, int min, int max);
bool canEnter(std::string s1, int col, int row, Grower grower);
bool canEnter(std::string s1, std::string s2, int col, int row, Grower grower);
void mousePredictionPlace();
void mousePredictionPlaceRange();
//Root setRootDetail(float mapX, float mapY, float width, float height);
//植物の情報
Player player;
//ゲージ画像
Object gauge_window;
//植物画像
Object plant;
//水ゲージ画像
Gauge water_gauge;
//光ゲージ画像
Gauge light_gauge;
//光資源画像
int temp_light;
//水資源画像
int temp_water;
//根画像
Object root_icon;
Gauge root_water_gauge;
Gauge root_light_gauge;
int temp_root = -1;
//茎画像
Object stem_icon;
Gauge stem_water_gauge;
Gauge stem_light_gauge;
int temp_stem = -1;
//葉画像
Object leave_icon;
Gauge leave_water_gauge;
Gauge leave_light_gauge;
int temp_leave = -1;
//ダイヤモンド画像
Treasure diamond;
//資源の増減時間制限
int material_num_limite = 60;
//Map
Map map;
//マウスの情報a
Object mouse;
int click_mode = 0;
//ゲーム情報
int debug = 0;
bool isGameover = false;
bool isClear = false;
int gameoverPhoto = -1;
int clearPhoto = -1;
float leftUp[2];//0がx,1がy
float rightDown[2];//0がx,1がy
Object background;
Object score_board;
Object continue_button;
int predictionLine = -1;
//タイルの設置
int dragPoint[2];//0がx,1がy
int dropPoint[2];//0がx,1がy
bool isDrag = false;
// 初期化処理
void GameInitialize()
{
	//ランダムのシード値変更
	srand((unsigned int)time(nullptr));
	//プレイヤーのあれこれ
	player.haveMaterials(150, 150);
	player.havePlantBox();
	player.timer = 0;
	player.score = 0;
	click_mode = 0;
	//ゲームオーバー&クリアUI
	isGameover = false;
	isClear = false;
	gameoverPhoto = CreateSprite("assets/gameover.png");
	clearPhoto = CreateSprite("assets/clear.png");
	continue_button.setPicture("assets/continue.png");
	continue_button.setXAndY(SCREEN_WIDTH / 2 - continue_button.width / 2, SCREEN_HEIGHT / 2 - continue_button.height / 2 + 100);
	//背景画像
	background.setPicture("assets/background.png");
	background.setXAndY(-(background.width / 4),-(background.height / 4));
	//スコアボード
	score_board.setPicture("assets/score_board.png");
	//水ゲージと光ゲージの土台
	gauge_window.setXAndY(SCREEN_WIDTH - 256, 0);
	//根源の種画像の設定
	plant.setPicture("assets/seed.png");
	plant.setScale(0.5);
	plant.setXAndY(SCREEN_WIDTH / 2 - plant.width / 2, SCREEN_HEIGHT / 2 - plant.height / 2);
	plant.mapX = WORLD_WIDTH / 2;
	plant.mapY = WORLD_HEIGHT / 2;
	plant.kind = "plant";
	//水ゲージ
	water_gauge.setPicture("assets/Gauge/water_gauge.png");
	water_gauge.setXAndY(gauge_window.x, gauge_window.y);
	water_gauge.setNumberXAndY(SCREEN_WIDTH - water_gauge.numberWidth, water_gauge.y);
	temp_water = CreateSprite("assets/Material/water_material.png");
	//光ゲージ
	light_gauge.setPicture("assets/Gauge/light_gauge.png");
	light_gauge.setXAndY(gauge_window.x, water_gauge.y + water_gauge.height);
	light_gauge.setNumberXAndY(SCREEN_WIDTH - light_gauge.numberWidth, light_gauge.y);
	temp_light = CreateSprite("assets/Material/light_material.png");
	//根ボタン
	if (true) {
		root_icon.setPicture("assets/OperationUi/root_icon.png");
		root_icon.setScale(0.7);
		root_icon.setXAndY(SCREEN_WIDTH - root_icon.width * 1.5, SCREEN_HEIGHT - root_icon.height * 1.5);
		root_water_gauge.handle = water_gauge.handle;
		root_water_gauge.width = GetSpriteTextureWidth(root_water_gauge.handle);
		root_water_gauge.height = GetSpriteTextureHeight(root_water_gauge.handle);
		root_water_gauge.setScale(0.4);
		root_water_gauge.setXAndY(root_icon.x - root_water_gauge.width, root_icon.y + root_icon.height);
		root_water_gauge.setNumberXAndY(root_icon.x, root_icon.y + root_icon.height);
		root_light_gauge.handle = light_gauge.handle;
		root_light_gauge.width = GetSpriteTextureWidth(root_light_gauge.handle);
		root_light_gauge.height = GetSpriteTextureHeight(root_light_gauge.handle);
		root_light_gauge.setScale(0.4);
		root_light_gauge.setXAndY(root_icon.x + root_icon.width - root_light_gauge.width, root_icon.y + root_icon.height);
		root_light_gauge.setNumberXAndY(root_icon.x + root_icon.width, root_icon.y + root_icon.height);
		temp_root = CreateSprite("assets/root.png");
	}
	//茎ボタン
	if (true) {
		stem_icon.setPicture("assets/OperationUi/stem_icon.png");
		stem_icon.setScale(0.7);
		stem_icon.setXAndY(root_icon.x - root_icon.width * 2, root_icon.y);
		stem_water_gauge.handle = water_gauge.handle;
		stem_water_gauge.width = GetSpriteTextureWidth(stem_water_gauge.handle);
		stem_water_gauge.height = GetSpriteTextureHeight(stem_water_gauge.handle);
		stem_water_gauge.setScale(0.4);
		stem_water_gauge.setXAndY(stem_icon.x - stem_water_gauge.width, stem_icon.y + stem_icon.height);
		stem_water_gauge.setNumberXAndY(stem_icon.x, stem_icon.y + stem_icon.height);
		stem_light_gauge.handle = light_gauge.handle;
		stem_light_gauge.width = GetSpriteTextureWidth(stem_light_gauge.handle);
		stem_light_gauge.height = GetSpriteTextureHeight(stem_light_gauge.handle);
		stem_light_gauge.setScale(0.4);
		stem_light_gauge.setXAndY(stem_icon.x + stem_icon.width - stem_light_gauge.width, stem_icon.y + stem_icon.height);
		stem_light_gauge.setNumberXAndY(stem_icon.x + stem_icon.width, stem_icon.y + stem_icon.height);
		temp_stem = CreateSprite("assets/stem.png");
	}
	//葉ボタン
	if (true) {
		leave_icon.setPicture("assets/OperationUi/leave_icon.png");
		leave_icon.setScale(0.7);
		leave_icon.setXAndY(stem_icon.x - stem_icon.width * 2, stem_icon.y);
		leave_water_gauge.handle = water_gauge.handle;
		leave_water_gauge.width = GetSpriteTextureWidth(leave_water_gauge.handle);
		leave_water_gauge.height = GetSpriteTextureHeight(leave_water_gauge.handle);
		leave_water_gauge.setScale(0.4);
		leave_water_gauge.setXAndY(leave_icon.x - leave_water_gauge.width, leave_icon.y + leave_icon.height);
		leave_water_gauge.setNumberXAndY(leave_icon.x, leave_icon.y + leave_icon.height);
		leave_light_gauge.handle = light_gauge.handle;
		leave_light_gauge.width = GetSpriteTextureWidth(leave_light_gauge.handle);
		leave_light_gauge.height = GetSpriteTextureHeight(leave_light_gauge.handle);
		leave_light_gauge.setScale(0.4);
		leave_light_gauge.setXAndY(leave_icon.x + leave_icon.width - leave_light_gauge.width, leave_icon.y + leave_icon.height);
		leave_light_gauge.setNumberXAndY(leave_icon.x + leave_icon.width, leave_icon.y + leave_icon.height);
		temp_leave = CreateSprite("assets/leave.png");
	}
	//設置予想画像
	predictionLine = CreateSprite("assets/predictionLine.png");
	//ダイヤモンド画像
	diamond.setPicture("assets/diamond.png");
	//マウス
	mouse.setPicture("assets/mouse.png");
	//マップ設定
	map.setMaterials(plant,temp_water,temp_light,diamond);
}
void reset() {
	player.haveMaterials(150, 150);
	player.havePlantBox();
	player.timer = 0;
	player.score = 0;
	click_mode = 0;
	isGameover = false;
	isClear = false;
	plant.setXAndY(SCREEN_WIDTH / 2 - plant.width / 2, SCREEN_HEIGHT / 2 - plant.height / 2);
	plant.mapX = WORLD_WIDTH / 2;
	plant.mapY = WORLD_HEIGHT / 2;
	map.setMaterials(plant, temp_water, temp_light, diamond);
}

// 終了処理
void GameFinalize()
{
	ReleaseSprite(gameoverPhoto);
	ReleaseSprite(score_board.handle);
	ReleaseSprite(continue_button.handle);
	ReleaseSprite(plant.handle);
	ReleaseSprite(water_gauge.handle);
	ReleaseSprite(light_gauge.handle);
	ReleaseSprite(root_icon.handle);
	ReleaseSprite(stem_icon.handle);
	ReleaseSprite(leave_icon.handle);
	ReleaseSprite(diamond.handle);
	ReleaseSprite(predictionLine);
	ReleaseSprite(temp_root);
	ReleaseSprite(temp_light);
	ReleaseSprite(temp_leave);
	ReleaseSprite(temp_water);
	ReleaseSprite(temp_stem);
}


// 更新
void GameUpdate()
{
	StageInitialive();
	player.timer++;
	POINT mousePos;
	GetCursorPos(&mousePos);
	mouse.x = mousePos.x - mouse.width;
	mouse.y = mousePos.y - mouse.height;
	mouse.mapX = mouse.x + plant.mapX - plant.x;
	mouse.mapY = mouse.y + plant.mapY - plant.y;
	int material_num_limite = 60;
	if (player.timer % material_num_limite == 0 && player.light > 0) {
		player.light--;
	}
	if (player.timer % material_num_limite == 0 && player.water > 0) {
		player.water--;
	}
	if (player.water <= 0 || player.light <= 0) {
		isGameover = true;
	}
	if (player.clearPoint >= map.diamond_num) isClear = true;
	grow();
	suction();
	updatePos(mousePos);
}
float mouseVecX(float x) {
	float vecX = 0.0f;
	if (x <= 0) {
		vecX = 5.0f;
	}
	else if (x >= SCREEN_WIDTH) {
		vecX = -5.0f;
	}
	return vecX;
}
float mouseVecY(float y) {
	float vecY = 0.0f;
	if (y <= 0) {
		vecY = 5.0f;
	}
	else if (mouse.y >= SCREEN_HEIGHT) {
		vecY = -5.0f;
	}
	return vecY;
}
void updatePos(POINT mousePos) {
	
	float vecX = 0;
	float vecY = 0;
	if (map.materials[0][0].x < map.materials[0][0].mapX) {
		if (IsKeyPress('A')) vecX += 5.0f;
		if (mousePos.x <= 0) vecX += 5.0f;
		if (map.materials[0][0].x + vecX >= map.materials[0][0].mapX) vecX = -map.materials[0][0].x;
	}
	if (map.materials[0][WORLD_ROW-1].x > SCREEN_WIDTH) {
		if (IsKeyPress('D')) vecX += -5.0f;
		if (mousePos.x >= SCREEN_WIDTH) vecX += -5.0f;
		if (map.materials[0][WORLD_ROW-1].x + vecX <= SCREEN_WIDTH) vecX = -(map.materials[0][WORLD_ROW-1].x - SCREEN_WIDTH);
	}
	if (map.materials[0][0].y < map.materials[0][0].mapY) {
		if (IsKeyPress('W')) vecY += 5.0f;
		if (mousePos.y <= 0) vecY += 5.0f;
		if (map.materials[0][0].y + vecY >= map.materials[0][0].mapY) vecY = -map.materials[0][0].y;
	}
	if (map.materials[WORLD_COL - 1][0].y > SCREEN_HEIGHT) {
		if (IsKeyPress('S')) vecY += -5.0f;
		if (mousePos.y >= SCREEN_HEIGHT) vecY += -5.0f;
		if (map.materials[WORLD_COL - 1][0].y + vecY <= SCREEN_HEIGHT) vecY = -(map.materials[WORLD_COL - 1][0].y - SCREEN_HEIGHT);
	}
	plant.updatePos(vecX, vecY);
	for (int i = 0; i < map.materials.size();i++) {
		for (int j = 0;j < map.materials[i].size();j++) {
			map.materials[i][j].updatePos(vecX, vecY);
			if (map.materials[i][j].x + map.materials[i][j].width >= 0
				&& map.materials[i][j].x < 0) {
				leftUp[0] = j;
			}
			if (map.materials[i][j].y + map.materials[i][j].height >= 0
				&& map.materials[i][j].y < 0) {
				leftUp[1] = i;
			}
			if (map.materials[i][j].x + map.materials[i][j].width >= SCREEN_WIDTH+32
				&& map.materials[i][j].x < SCREEN_WIDTH+32) {
				rightDown[0] = j;
			}
			if (map.materials[i][j].y + map.materials[i][j].height >= SCREEN_HEIGHT+32
				&& map.materials[i][j].y < SCREEN_HEIGHT+32) {
				rightDown[1] = i;
			}
		}
	}
	background.updatePos(vecX,vecY);
}
void canPutPlace() {
	bool visited[WORLD_COL][WORLD_ROW];
	std::memset(visited, false, sizeof(visited));
	std::queue<std::pair<int, int>> queue;
	player.connectMaterials.clear();
	queue.push({ WORLD_COL / 2,WORLD_ROW / 2 });
	visited[WORLD_COL / 2][WORLD_ROW / 2] = true;
	int dx[4] = { 1, -1, 0, 0 };
	int dy[4] = { 0, 0, 1, -1 };
	while (!queue.empty()) {
		auto [x, y] = queue.front();
		queue.pop();
		for (int i = 0; i < 4; i++) {
			int nx = x + dx[i];
			int ny = y + dy[i];
			if (nx < 0 || nx >= WORLD_ROW || ny < 0 || ny >= WORLD_COL) continue;
			if (visited[ny][nx] || (map.materials[ny][nx].kind == "air")) continue;
			if (map.materials[ny][nx].kind == "water")
			{
				for (int j = 0; j < 4; j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (map.materials[nny][nnx].kind != "root") continue;
					player.connectMaterials.push_back(map.materials[ny][nx]);
					break;
				}
			}
			if (map.materials[ny][nx].kind == "light")
			{
				for (int j = 0; j < 4; j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (map.materials[nny][nnx].kind != "leave") continue;
					player.connectMaterials.push_back(map.materials[ny][nx]);
					break;
				}
			}
			visited[ny][nx] = true;
			queue.push({ nx,ny });
		}
	}
}
void secureRoute() {
	bool visited[WORLD_COL][WORLD_ROW];
	std::memset(visited, false, sizeof(visited));
	std::queue<std::pair<int, int>> queue;
	player.connectMaterials.clear();
	queue.push({ WORLD_COL/2,WORLD_ROW/2});
	visited[WORLD_COL/2][WORLD_ROW/2] = true;
	int dx[4] = { 1, -1, 0, 0 };
	int dy[4] = { 0, 0, 1, -1 };
	while (!queue.empty()) {
		auto [x, y] = queue.front();
		queue.pop();
		for (int i = 0;i < 4;i++) {
			int nx = x + dx[i];
			int ny = y + dy[i];
			if (nx < 0 || nx >= WORLD_ROW || ny < 0 || ny >= WORLD_COL) continue;
			if (visited[ny][nx]) continue;
			if (map.materials[ny][nx].kind == "air") continue;
			if (map.materials[ny][nx].kind == "water") 
			{
				for (int j = 0;j < 4;j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (nnx < 0 || nnx >= WORLD_ROW || nny < 0 || nny >= WORLD_COL) continue;
					if (map.materials[nny][nnx].kind != "root") continue;
					player.connectMaterials.push_back(map.materials[ny][nx]);
					break;
				}
			}
			if (map.materials[ny][nx].kind == "light")
			{
				for (int j = 0;j < 4;j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (nnx < 0 || nnx >= WORLD_ROW || nny < 0 || nny >= WORLD_COL) continue;
					if (map.materials[nny][nnx].kind != "leave") continue;
					player.connectMaterials.push_back(map.materials[ny][nx]);
					break;
				}
			}
			visited[ny][nx] = true;
			queue.push({nx,ny});
		}
	}
}
void suction() {
	if (player.timer % material_num_limite == 0) {
		for (Object obj : player.connectMaterials) {
			if (obj.kind == "water") {
				Root root;
				player.water += obj.interfaceFunc(root.collect_speed);
			}
			if (obj.kind == "light") {
				Leave leave;
				player.light += obj.interfaceFunc(leave.collect_speed);
			}
	    }
	}
}

void grow() {
	if (IsKeyPush(VK_LBUTTON))
	{
		HitBox mousePoint(mouse.x, mouse.y, mouse.width, mouse.height, HitBox::TOP_LEFT);
		if (isGameover || isClear) {
			HitBox continueBox(continue_button.x, continue_button.y, continue_button.width, continue_button.height, HitBox::TOP_LEFT);
			if (HitCheck(mousePoint, continueBox)) {
				reset();
			}
		}
		bool first_touch = true;
		HitBox rootBox(root_icon.x, root_icon.y, root_icon.width, root_icon.height, HitBox::TOP_LEFT);
		if (HitCheck(mousePoint, rootBox))
		{
			click_mode = 1;
			first_touch = false;
		}
		HitBox stemBox(stem_icon.x, stem_icon.y, stem_icon.width, stem_icon.height, HitBox::TOP_LEFT);
		if (HitCheck(mousePoint, stemBox))
		{
			click_mode = 2;
			first_touch = false;
		}
		HitBox leaveBox(leave_icon.x, leave_icon.y, leave_icon.width, leave_icon.height, HitBox::TOP_LEFT);
		if (HitCheck(mousePoint, leaveBox))
		{
			click_mode = 3;
			first_touch = false;
		}
		if (first_touch) {
			dragPoint[0] = mouse.mapX / 32;
			dragPoint[1] = mouse.mapY / 32;
			isDrag = true;
		}
		/*if (click_mode == 1 && first_touch) {
			Root root;
			int row = mouse.mapX / 32;
			int col = mouse.mapY / 32;
			if (canEnter("plant", "root", col, row, root)) {
				player.water -= root.cost_water;
				player.light -= root.cost_light;
				root.mapX = map.materials[col][row].mapX;
				root.mapY = map.materials[col][row].mapY;
				root.x = map.materials[col][row].x;
				root.y = map.materials[col][row].y;
				root.width = map.materials[col][row].width;
				root.height = map.materials[col][row].height;
				root.handle = temp_root;
				root.kind = "root";
				if (map.materials[col][row].kind == "diamond") player.clearPoint++;
				player.score++;
				map.materials[col][row] = root;
				secureRoute();
			}
		}
		if (click_mode == 2 && first_touch) {
			Stem stem;
			int row = mouse.mapX / 32;
			int col = mouse.mapY / 32;
			if (canEnter("plant", "stem", col, row, stem)) {
				player.water -= stem.cost_water;
				player.light -= stem.cost_light;
				stem.mapX = map.materials[col][row].mapX;
				stem.mapY = map.materials[col][row].mapY;
				stem.x = map.materials[col][row].x;
				stem.y = map.materials[col][row].y;
				stem.width = map.materials[col][row].width;
				stem.height = map.materials[col][row].height;
				stem.handle = temp_stem;
				stem.kind = "stem";
				if (map.materials[col][row].kind == "diamond") player.clearPoint++;
				player.score++;
				map.materials[col][row] = stem;
				secureRoute();
			}
		}
		if (click_mode == 3 && first_touch) {
			Leave leave;
			int row = mouse.mapX / 32;
			int col = mouse.mapY / 32;
			if (canEnter("leave", "stem", col, row, leave)) {
				player.water -= leave.cost_water;
				player.light -= leave.cost_light;
				leave.mapX = map.materials[col][row].mapX;
				leave.mapY = map.materials[col][row].mapY;
				leave.x = map.materials[col][row].x;
				leave.y = map.materials[col][row].y;
				leave.width = map.materials[col][row].width;
				leave.height = map.materials[col][row].height;
				leave.handle = temp_leave;
				leave.kind = "leave";
				if (map.materials[col][row].kind == "diamond") player.clearPoint++;
				player.score++;
				map.materials[col][row] = leave;
				secureRoute();
			}
		}*/
	}
	if (IsKeyPress(VK_LBUTTON)) {
		if (isDrag) {
			dropPoint[0] = mouse.mapX / 32;
			dropPoint[1] = mouse.mapY / 32;
		}
	}
	if (IsKeyRelease(VK_LBUTTON)) {
		if (click_mode == 0 || !isDrag) return;
		isDrag = false;
		int row = 0;
		int col = 0;
		int toRow = 0;
		int toCol = 0;
		Root root;
		Stem stem;
		Leave leave;
		if (dropPoint[0] >= dragPoint[0]) {
			row = dragPoint[0];
			toRow = dropPoint[0];
		}
		else {
			row = dropPoint[0];
			toRow = dragPoint[0];
		}
		if (dropPoint[1] >= dragPoint[1]) {
			col = dragPoint[1];
			toCol = dropPoint[1];
		}
		else {
			col = dropPoint[1];
			toCol = dragPoint[1];
		}
		for (int i = 0;col <= toCol;col++) {
			for (int j = 0;row <= toRow;row++) {
				if (click_mode == 1 && canEnter("plant", "root", col, row, root)) {
					player.water -= root.cost_water;
					player.light -= root.cost_light;
					root.mapX = map.materials[col][row].mapX;
					root.mapY = map.materials[col][row].mapY;
					root.x = map.materials[col][row].x;
					root.y = map.materials[col][row].y;
					root.width = map.materials[col][row].width;
					root.height = map.materials[col][row].height;
					root.handle = temp_root;
					root.kind = "root";
					if (map.materials[col][row].kind == "diamond") player.clearPoint++;
					player.score++;
					map.materials[col][row] = root;
					secureRoute();
				}
				if (click_mode == 2 && canEnter("plant", "stem", col, row, stem)) {
					player.water -= stem.cost_water;
					player.light -= stem.cost_light;
					stem.mapX = map.materials[col][row].mapX;
					stem.mapY = map.materials[col][row].mapY;
					stem.x = map.materials[col][row].x;
					stem.y = map.materials[col][row].y;
					stem.width = map.materials[col][row].width;
					stem.height = map.materials[col][row].height;
					stem.handle = temp_stem;
					stem.kind = "stem";
					if (map.materials[col][row].kind == "diamond") player.clearPoint++;
					player.score++;
					map.materials[col][row] = stem;
					secureRoute();
				}
				if (click_mode == 3 && canEnter("leave", "stem", col, row, leave)) {
					player.water -= leave.cost_water;
					player.light -= leave.cost_light;
					leave.mapX = map.materials[col][row].mapX;
					leave.mapY = map.materials[col][row].mapY;
					leave.x = map.materials[col][row].x;
					leave.y = map.materials[col][row].y;
					leave.width = map.materials[col][row].width;
					leave.height = map.materials[col][row].height;
					leave.handle = temp_leave;
					leave.kind = "leave";
					if (map.materials[col][row].kind == "diamond") player.clearPoint++;
					player.score++;
					map.materials[col][row] = leave;
					secureRoute();
				}
			}
		}
	}
	if (IsKeyPush(VK_RBUTTON))
	{
		isDrag = false;
		click_mode = 0;
		dragPoint[0] = 0;
		dragPoint[1] = 0;
		dropPoint[0] = 0;
		dropPoint[1] = 0;
	}
}
	bool canEnter(std::string s1, std::string s2, int col, int row, Grower grower) {
		if (row < 0 || row >= WORLD_ROW || col < 0 || col >= WORLD_COL) return false;
		if (map.materials[col][row].kind != "air" && map.materials[col][row].kind != "diamond")return false;
		if (player.water - grower.cost_water <= 0 || player.light - grower.cost_light <= 0) return false;
		int dx[4]{ 1,-1,0,0 };
		int dy[4]{ 0,0,1,-1 };
		for (int i = 0;i < 4;i++) {
			if (row+dx[i] < 0 || row+dx[i] >= WORLD_ROW || col+dy[i] < 0 || col+dy[i] >= WORLD_COL) continue;
			if (map.materials[col+dy[i]][row + dx[i]].kind == s1 || map.materials[col + dy[i]][row + dx[i]].kind == s2) return true;
		}
		return false;
	}
	bool canEnter(std::string s1, int col, int row, Grower grower) {
		if (row < 0 || row >= WORLD_ROW || col < 0 || col >= WORLD_COL) return false;
		if (map.materials[col][row].kind != "air" && map.materials[col][row].kind != "diamond")return false;
		if (player.water - grower.cost_water > 0 && player.light - grower.cost_light > 0) return false;
		int dx[4]{ 1,-1,0,0 };
		int dy[4]{ 0,0,1,-1 };
		for (int i = 0;i < 4;i++) {
			if (row + dx[i] < 0 || row + dx[i] >= WORLD_ROW || col + dy[i] < 0 || col + dy[i] >= WORLD_COL) continue;
			if (map.materials[col + dy[i]][row + dx[i]].kind == s1) return true;
		}
		return false;
	}
	bool withinRange(int num, int min, int max) {
		if (num < min) return false;
		if (num >= max) return false;
		return true;
	}
	//Root setRootDetail(float mapX,float mapY,float width,float height) {
	//	Root root;
	//	root.root_handle = hWindowFrame[5];
	//	root.mapX = mapX;
	//	root.mapY = mapY;
	//	root.x = root.mapX - plant.mapX + plant.x;
	//	root.y = root.mapY - plant.mapY + plant.y;
	//	root.width = width;
	//	root.height = height;
	//	for (int col = 0;col < map.materials.size();col++) {
	//		for (int row = 0;row < map.materials[col].size();row++) {
	//			if (map.materials[col][row].mapX <= mouse.mapX 
	//				&& map.materials[col][row].mapX + map.materials[col][row].width >= mouse.mapX
	//				&& map.materials[col][row].mapY <= mouse.mapY
	//				&& map.materials[col][row].mapY + map.materials[col][row].height >= mouse.mapY) {
	//				root.toCol = col;
	//				root.toRow = row;
	//			}
	//		}
	//	}
	//	return root;
	//}
	// 描画
	void GameRender()
	{
		if (!isGameover && !isClear) {
			/*RenderSpritePos(background.handle,background.x,background.y,false);*/
			for (int col = leftUp[1]; col <= rightDown[1];col++) {
				for (int row = leftUp[0];row <= rightDown[0];row++) {
					if(map.materials[col][row].handle != -1)RenderSpriteScale(map.materials[col][row].handle, map.materials[col][row].x, map.materials[col][row].y, map.materials[col][row].scale, false);
					if (map.materials[col][row].canPutPhoto != -1)RenderSpritePos(map.materials[col][row].handle, map.materials[col][row].x, map.materials[col][row].y, false);
				}
			}
			/*for (int i = 0;i < player.root.size();i++) {
				RenderSpritePos(player.root[i].handle,player.root[i].x, player.root[i].y,false);
			}*/
			RenderSpriteScale(plant.handle, plant.x, plant.y,plant.scale, false);
		}

	}


	// UI描画
	void GameRenderUI()
	{

		if (isGameover) {
			//ゲームオーバーの時のUI
			RenderSpritePos(gameoverPhoto, 0, 0, false);
			RenderSpritePos(continue_button.handle, continue_button.x, continue_button.y, false);
		}
		else if (isClear) {
			RenderSpritePos(clearPhoto,0,0,false);
			RenderSpritePos(continue_button.handle, continue_button.x, continue_button.y, false);
		}
		else {
			if (isDrag) {
				mousePredictionPlaceRange();
			}
			else {
				mousePredictionPlace();
			}
			RenderSpriteTiled(hWindowFrame[5], 32, gauge_window.x, gauge_window.y, 256, 64);
			//水ゲージ
			RenderSpritePos(water_gauge.handle, water_gauge.x, water_gauge.y, false);
			RenderNumber(player.water, water_gauge.numberX, water_gauge.numberY, 0.3f, 20);
			//光ゲージ
			RenderSpritePos(light_gauge.handle, light_gauge.x, light_gauge.y, false);
			RenderNumber(player.light, light_gauge.numberX, light_gauge.numberY, 0.3f, 20);
			//根を生やすボタン
			RenderSpriteTiled(hWindowFrame[3], 32, SCREEN_WIDTH - 128 * root_icon.scale, SCREEN_HEIGHT - 128 * root_icon.scale, 128 * root_icon.scale, 128 * root_icon.scale);
			if (click_mode == 1) {
				RenderSpriteTiled(hWindowFrame[4], 32, SCREEN_WIDTH - 128 * root_icon.scale, SCREEN_HEIGHT - 128 * root_icon.scale, 128 * root_icon.scale, 128 * root_icon.scale);
			}
			RenderSpriteScale(root_icon.handle, root_icon.x, root_icon.y, root_icon.scale, false);
			Root root;
			RenderSpriteScale(root_water_gauge.handle, root_water_gauge.x, root_water_gauge.y, root_water_gauge.scale, false);
			RenderNumber(root.cost_water, root_water_gauge.numberX, root_water_gauge.numberY, root_water_gauge.scale - 0.25, root_water_gauge.numberWidth / root_water_gauge.scale);
			RenderSpriteScale(root_light_gauge.handle, root_light_gauge.x, root_light_gauge.y, root_light_gauge.scale, false);
			RenderNumber(root.cost_light, root_light_gauge.numberX, root_light_gauge.numberY, root_light_gauge.scale - 0.25, root_light_gauge.numberWidth / root_light_gauge.scale);
			//茎を生やすボタン
			RenderSpriteTiled(hWindowFrame[3], 32, SCREEN_WIDTH - 256 * stem_icon.scale, SCREEN_HEIGHT - 128 * stem_icon.scale, 128 * stem_icon.scale, 128 * stem_icon.scale);
			if (click_mode == 2) {
				RenderSpriteTiled(hWindowFrame[4], 32, SCREEN_WIDTH - 256 * stem_icon.scale, SCREEN_HEIGHT - 128 * stem_icon.scale, 128 * stem_icon.scale, 128 * stem_icon.scale);
			}
			RenderSpriteScale(stem_icon.handle, stem_icon.x, stem_icon.y, stem_icon.scale, false);
			Stem stem;
			RenderSpriteScale(stem_water_gauge.handle, stem_water_gauge.x, stem_water_gauge.y, stem_water_gauge.scale, false);
			RenderNumber(stem.cost_water, stem_water_gauge.numberX, stem_water_gauge.numberY, stem_water_gauge.scale - 0.25, stem_water_gauge.numberWidth / stem_water_gauge.scale);
			RenderSpriteScale(stem_light_gauge.handle, stem_light_gauge.x, stem_light_gauge.y, stem_light_gauge.scale, false);
			RenderNumber(stem.cost_light, stem_light_gauge.numberX, stem_light_gauge.numberY, stem_light_gauge.scale - 0.25, stem_light_gauge.numberWidth / stem_light_gauge.scale);
			//葉を生やすボタン
			RenderSpriteTiled(hWindowFrame[3], 32, SCREEN_WIDTH - 384 * leave_icon.scale, SCREEN_HEIGHT - 128 * leave_icon.scale, 128 * leave_icon.scale, 128 * leave_icon.scale);
			if (click_mode == 3) {
				RenderSpriteTiled(hWindowFrame[4], 32, SCREEN_WIDTH - 384 * leave_icon.scale, SCREEN_HEIGHT - 128 * leave_icon.scale, 128 * leave_icon.scale, 128 * leave_icon.scale);
			}
			RenderSpriteScale(leave_icon.handle, leave_icon.x, leave_icon.y, leave_icon.scale, false);
			Leave leave;
			RenderSpriteScale(leave_water_gauge.handle, leave_water_gauge.x, leave_water_gauge.y, leave_water_gauge.scale, false);
			RenderNumber(leave.cost_water, leave_water_gauge.numberX, leave_water_gauge.numberY, leave_water_gauge.scale - 0.25, leave_water_gauge.numberWidth / leave_water_gauge.scale);
			RenderSpriteScale(leave_light_gauge.handle, leave_light_gauge.x, leave_light_gauge.y, leave_light_gauge.scale, false);
			RenderNumber(leave.cost_light, leave_light_gauge.numberX, leave_light_gauge.numberY, leave_light_gauge.scale - 0.25, leave_light_gauge.numberWidth / leave_light_gauge.scale);
			//ダイヤモンドの数
			for (int i = 0;i < player.clearPoint;i++) {
				RenderSpritePos(diamond.handle, score_board.width + i * diamond.width,(float) 0, false);
			}
		}
		//スコアボード
		RenderSpritePos(score_board.handle, 0, 0, false);
		RenderNumber(player.score, 100, 60, 0.3f, 20);
		//マウス
		RenderSpritePos(mouse.handle, mouse.x, mouse.y, false);
		//デバック用
		RenderNumber(dropPoint[0], 100, SCREEN_HEIGHT - 100, 0.5f, 30);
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
		int row = 0;
		int col = 0;
		int toRow = 0;
		int toCol = 0;
		Root root;
		Stem stem;
		Leave leave;
		if (dropPoint[0] >= dragPoint[0]) {
			row = dragPoint[0];
			toRow = dropPoint[0];
		}
		else {
			row = dropPoint[0];
			toRow = dragPoint[0];
		}
		if (dropPoint[1] >= dragPoint[1]) {
			col = dragPoint[1];
			toCol = dropPoint[1];
		}
		else {
			col = dropPoint[1];
			toCol = dragPoint[1];
		}
		for (int i = 0;col <= toCol;col++) {
			for (int j = 0;row <= toRow;row++) {
				if ((click_mode != 1 || !canEnter("plant", "root", col, row, root))
					&& (click_mode != 2 || !canEnter("plant", "stem", col, row, stem))
					&& (click_mode != 3 || !canEnter("leave", "stem", col, row, leave))) continue;

				int screen_x = row * 32 - plant.mapX + plant.x;
				int screen_y = col * 32 - plant.mapY + plant.y;
				if (toRow - row >= 2) {
					bool temp = false;
				}
				RenderSpritePos(predictionLine, screen_x, screen_y, false);
			}
		}
	}
	void mousePredictionPlace() {
		if (click_mode == 0) return;
		int world_row = mouse.mapX / 32;
		int world_col = mouse.mapY / 32;
		Root root;
		Stem stem;
		Leave leave;
		if ((click_mode != 1 || !canEnter("plant", "root", world_col, world_row, root))
			&& (click_mode != 2 || !canEnter("plant", "stem", world_col, world_row, stem))
			&& (click_mode != 3 || !canEnter("leave", "stem", world_col, world_row, leave))) {
			return;
		}
		int screen_x = world_row * 32 - plant.mapX + plant.x;
		int screen_y = world_col * 32 - plant.mapY + plant.y;
		RenderSpritePos(predictionLine, screen_x, screen_y, false);
	}