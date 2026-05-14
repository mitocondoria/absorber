#include "resourceParticles.h"

#include <GWLib.h>
#include <cmath>
#include "../Master.h"
#include "../Map/map.h"
#include "../Sprite/object.h"
#include "../Player/player.h"

std::vector<ResourceParticles> resourceParticles;

int waterParticlePic = -1;
int lightParticlePic = -1;

float progressSpeed = 0.05f;

bool combineResourceParticles(std::vector<ResourceParticles>& resourceParticles,int iterator);


void initResourceParticles() {
	waterParticlePic = CreateSprite("assets/ResourceParticle/water_particle.png");
	lightParticlePic = CreateSprite("assets/ResourceParticle/light_particle.png");
}
void releaseResourceParticles() {
	ReleaseSprite(waterParticlePic);
	ReleaseSprite(lightParticlePic);
}
int getWaterParticlePic() {
	return waterParticlePic;
}
int getLightParticlePic() {
	return lightParticlePic;
}

std::vector<ResourceParticles>& getResourceParticles() {
	return resourceParticles;
}

void updateResourceParticle() {
	for (int i = resourceParticles.size()-1; i >= 0 ;i--) {
		ResourceParticles& resourceParticle = resourceParticles[i];
		// タイル境界にいる（progress==0.0f）なら次の方向を決める
		if (resourceParticle.progress == 0.0f) {
			if (restartResourceParticle(resourceParticles, i)) {
				continue;
			}
		}

		bool finished = false;
		float move = proccedResourceParticle(resourceParticle, finished);
		proccedCoordinate(resourceParticle, move);

		// 完了したフレームなら正確にグリッドにスナップしておく（浮動小数点誤差対策）
		if (finished) {
			resourceParticle.mapX = std::round(resourceParticle.mapX / 32.0f) * 32.0f;
			resourceParticle.mapY = std::round(resourceParticle.mapY / 32.0f) * 32.0f;
			resourceParticle.x = resourceParticle.mapX - Plant::instance().mapX + Plant::instance().x;
			resourceParticle.y = resourceParticle.mapY - Plant::instance().mapY + Plant::instance().y;
		}

		if (reachSeed(resourceParticle)) {
			resourceParticles.erase(resourceParticles.begin() + i);
		}
	}
}

void proccedCoordinate(ResourceParticles& resourceParticle, float moveDistance) {
	// moveDistance はピクセル単位での移動量（フレーム毎）
	switch (resourceParticle.direction) {
	case UP:
		resourceParticle.mapY -= moveDistance;
		break;
	case DOWN:
		resourceParticle.mapY += moveDistance;
		break;
	case LEFT:
		resourceParticle.mapX -= moveDistance;
		break;
	case RIGHT:
		resourceParticle.mapX += moveDistance;
		break;
	case STAY:
		break;
	}
	resourceParticle.x = resourceParticle.mapX - Plant::instance().mapX + Plant::instance().x;
	resourceParticle.y = resourceParticle.mapY - Plant::instance().mapY + Plant::instance().y;
}

float proccedResourceParticle(ResourceParticles& resourceParticle, bool& finished) {
	// 進捗は 0.0 -> 1.0 を一マス移動とする
	float prev = resourceParticle.progress;
	float add = progressSpeed;
	float next = prev + add;
	float move; // ピクセルでの移動量を返す
	finished = false;

	if (next >= 1.0f) {
		// 今フレームでマス移動が完了する
		float remainProgress = 1.0f - prev; // そのフレームで残るべき進行割合
		move = 32.0f * remainProgress;
		// 完了フラグを立て、次フレームで restartResourceParticle を呼べるよう progress を 0 にする
		resourceParticle.progress = 0.0f;
		finished = true;
	}
	else {
		move = 32.0f * add;
		resourceParticle.progress = next;
	}

	return move;
}

bool restartResourceParticle(std::vector<ResourceParticles>& resourceParticles,int iterator) {
	if(combineResourceParticles(resourceParticles,iterator)) return true;
	Map& map = Map::instance();
	// dx/dy は (x, y) の変化量
	int dx[4]{ -1,1,0,0 };
	int dy[4]{ 0,0,-1,1 };
	// 一貫して col = mapY/32, row = mapX/32 を使用する
	int col = static_cast<int>(resourceParticles[iterator].mapY) / 32;
	int row = static_cast<int>(resourceParticles[iterator].mapX) / 32;
	int shortestDistance = 10000;
	std::pair<int, int> nextTile = { col,row };
	for (int i = 0; i < 4; i++) {
		int nx = row + dx[i];
		int ny = col + dy[i];
		if (nx < 0 || nx >= WORLD_ROW || ny < 0 || ny >= WORLD_COL) continue;
		if (map.tileMap[ny][nx]->getDistanceToSeed() == -1) continue;
		if (map.tileMap[ny][nx]->kind == "water") continue;
		if (map.tileMap[ny][nx]->kind == "light") continue;
		if (map.tileMap[col][row]->kind == "root" 
			&& (map.tileMap[ny][nx]->kind == "stem" || map.tileMap[ny][nx]->kind == "leave"))continue;
		if (map.tileMap[col][row]->kind == "stem"
			&& (map.tileMap[ny][nx]->kind == "root"))continue;
		if (map.tileMap[col][row]->kind == "leave"
			&& map.tileMap[ny][nx]->kind == "root")continue;
		int nowDis = map.tileMap[col][row]->getDistanceToSeed();
		int nextDis = map.tileMap[ny][nx]->getDistanceToSeed();
		if (nowDis < nextDis) continue;
		if (shortestDistance <= nextDis) continue;
		shortestDistance = nextDis;
		nextTile = { ny,nx };
	}
	auto [nextCol, nextRow] = nextTile;
	if (nextCol == col && nextRow == row) {
		resourceParticles[iterator].direction = STAY;
	}
	else if (nextRow - row == 0 && nextCol - col <= -1) {
		resourceParticles[iterator].direction = UP;
	}
	else if (nextRow - row == 0 && nextCol - col >= 1) {
		resourceParticles[iterator].direction = DOWN;
	}
	else if (nextRow - row <= -1 && nextCol - col == 0) {
		resourceParticles[iterator].direction = LEFT;
	}
	else if (nextRow - row >= 1 && nextCol - col == 0) {
		resourceParticles[iterator].direction = RIGHT;
	}
	return false;
}

bool reachSeed(ResourceParticles& resourceParticle) {
	Map& map = Map::instance();
	// ここも col = mapY/32, row = mapX/32 に統一（map のインデックス順に合わせる）
	int col = static_cast<int>(resourceParticle.mapY) / 32;
	int row = static_cast<int>(resourceParticle.mapX) / 32;
	if (map.tileMap[col][row]->getDistanceToSeed() != 0) return false;
	Player& player = Player::instance();
	if (resourceParticle.handle == waterParticlePic) {
		player.water += resourceParticle.amount;
	}
	else if (resourceParticle.handle == lightParticlePic) {
		player.light += resourceParticle.amount;
	}
	resourceParticle.amount = 0;
	return true;
}
void eraseResourceParticles(int row, int col) {
	auto& vec = getResourceParticles();
	// 後ろから走査して該当タイルのパーティクルを全て削除する
	for (int i = static_cast<int>(vec.size()) - 1; i >= 0; --i) {
		int resourceCol = static_cast<int>(vec[i].mapY) / 32;
		int resourceRow = static_cast<int>(vec[i].mapX) / 32;
		// 一貫して col = mapY/32, row = mapX/32 の慣例に合わせる
		if (resourceCol == col && resourceRow == row) {
			vec.erase(vec.begin() + i);
		}
	}
}
bool combineResourceParticles(std::vector<ResourceParticles>& resourceParticles,int iterator) {
		// 同じタイルに複数のパーティクルがいる場合、amount を合算して一つのパーティクルにまとめる
	bool found = false;
	for (int j = iterator - 1; j >= 0;j--) {
		int rpRow = static_cast<int>(resourceParticles[iterator].mapX) / 32;
		int rpCol = static_cast<int>(resourceParticles[iterator].mapY) / 32;
		int crpRow = static_cast<int>(resourceParticles[j].mapX) / 32;
		int crpCol = static_cast<int>(resourceParticles[j].mapY) / 32;
		if (rpCol == crpCol
			&& rpRow == crpRow
			&& resourceParticles[iterator].handle == resourceParticles[j].handle) {
			found = true;
			resourceParticles[j].amount += resourceParticles[iterator].amount;
			break;
		}
	}
	if (found) {
		resourceParticles.erase(resourceParticles.begin()+iterator);
		return true;
	}
	else {
		return false;
	}
}