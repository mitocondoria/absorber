#pragma once
#include <vector>

enum Direction {
	UP,
	DOWN,
	LEFT,
	RIGHT,
	STAY
};
class ResourceParticles {
public:
	int handle = -1;
	float width = 0.0f;
	float height = 0.0f;
	float x = 0.0f;
	float y = 0.0f;
	float mapX = 0.0f;
	float mapY = 0.0f;
	int amount = 0;
	Direction direction;
	int scale = 1;
	float progress = 0.0f;//0.0f~0.99f
};
std::vector<ResourceParticles>& getResourceParticles();

void initResourceParticles();
void releaseResourceParticles();

int getWaterParticlePic();
int getLightParticlePic();
void updateResourceParticle();
// proccedCoordinate は移動量を受け取るように変更
void proccedCoordinate(ResourceParticles& resourceParticle, float moveDistance);
// proccedResourceParticle はフレームで移動するピクセル量を返し、完了フラグを out で返す
float proccedResourceParticle(ResourceParticles& resourceParticle, bool& finished);
bool restartResourceParticle(std::vector<ResourceParticles>& resourceParticles,int iterator);
bool reachSeed(ResourceParticles& resourceParticle);
void eraseResourceParticles(int row, int col);
