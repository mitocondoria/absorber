#pragma once
enum SceneType
{
	TITLE,
	TUTORIAL,
	GAME,
	OPTION,
	GAMEOVER,
	CLEAR,
	GAME_END
};
void setScene(SceneType scene);
SceneType getScene();

