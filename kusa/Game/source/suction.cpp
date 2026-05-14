#include "suction.h"
Suction& Suction::instance() {
	static Suction suction;
	return suction;
}
//void Suction::suction() {
//	Player& player = Player::instance();
//	Map& map = Map::instance();
//	for (std::pair<int, int> pair : player.connectMaterials) {
//		auto [x, y] = pair;
//		if (map.tileMap[y][x].kind == "water") {
//			Root root;
//			player.water += map.tileMap[y][x].dicreaseAmount(root.collect_speed) * Time::instance().collectWaterMagnification;
//			if (map.tileMap[y][x].amount <= 0) {
//				map.tileMap[y][x].handle = temp_depletion_water;
//			}
//		}
//		if (map.tileMap[y][x].kind == "light") {
//			Leave leave;
//			player.light += map.tileMap[y][x].dicreaseAmount(leave.collect_speed) * Time::instance().collectLightMagnification;
//			if (map.tileMap[y][x].amount <= 0) {
//				map.tileMap[y][x].handle = temp_depletion_light;
//			}
//		}
//	}
//}
void Suction::suction() {
	Player& player = Player::instance();
	Map& map = Map::instance();
	for (std::pair<int, int> pair : player.connectMaterials) {
		auto [x, y] = pair;
		if (map.tileMap[y][x]->kind == "water") {
			if (map.tileMap[y][x]->amount > 0) {
				Root root;
				ResourceParticles resourceParticle;
				resourceParticle.handle = getWaterParticlePic();
				resourceParticle.width = GetSpriteTextureWidth(resourceParticle.handle);
				resourceParticle.height = GetSpriteTextureWidth(resourceParticle.handle);
				resourceParticle.x = map.tileMap[y][x]->x;
				resourceParticle.y = map.tileMap[y][x]->y;
				resourceParticle.mapX = map.tileMap[y][x]->mapX;
				resourceParticle.mapY = map.tileMap[y][x]->mapY;
				resourceParticle.amount += map.tileMap[y][x]->dicreaseAmount(root.collect_speed) * Time::instance().collectWaterMagnification;
				getResourceParticles().push_back(resourceParticle);
			}
			else {
				map.tileMap[y][x]->handle = temp_depletion_water;
			}
		}
		if (map.tileMap[y][x]->kind == "light") {
			Leave leave;
			if (map.tileMap[y][x]->amount > 0) {
				ResourceParticles resourceParticle;
				resourceParticle.handle = getLightParticlePic();
				resourceParticle.width = GetSpriteTextureWidth(resourceParticle.handle);
				resourceParticle.height = GetSpriteTextureWidth(resourceParticle.handle);
				resourceParticle.x = map.tileMap[y][x]->x;
				resourceParticle.y = map.tileMap[y][x]->y;
				resourceParticle.mapX = map.tileMap[y][x]->mapX;
				resourceParticle.mapY = map.tileMap[y][x]->mapY;
				resourceParticle.amount += map.tileMap[y][x]->dicreaseAmount(leave.collect_speed) * Time::instance().collectLightMagnification;
				getResourceParticles().push_back(resourceParticle);
			}
			else {
				map.tileMap[y][x]->handle = temp_depletion_light;
			}
		}
	}
}