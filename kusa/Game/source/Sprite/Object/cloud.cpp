#include "cloud.h"

int cloud = -1;
void Cloud::renderCloud() {
	Player& player = Player::instance();
	int x = this->x + player.posX;
	int y = this->y + player.posY;
	RenderSpritePos(cloud, x, y + 32);
	RenderSpritePos(cloud, x + 32, y + 32);
	RenderSpritePos(cloud, x + 32, y);
	RenderSpritePos(cloud, x, y);
	this->width = 64;
	this->height = 64;
}
void Cloud::flowing() {
	this->x += 1;
	this->mapX += 1;
	if (this->mapX > WORLD_WIDTH) {
		Plant& plant = Plant::instance();
		this->mapX = -this->width;
		this->x = this->mapX - plant.mapX + plant.x;
	}
}
void initCloudPic() {
	cloud = CreateSprite("assets/Object/cloud.png");
}
void releaseCloudPic() {
	ReleaseSprite(cloud);
}