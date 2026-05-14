#include "sceneManager.h"

SceneType nowScene = GAME_END;

void setScene(SceneType scene) {
	nowScene = scene;
}
SceneType getScene() {
	return nowScene;
}