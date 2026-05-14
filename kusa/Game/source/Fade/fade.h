#pragma once
enum fadeState {
	FADE_OUT,
	FADE_IN,
	FADE_END
};
void initFade();
void releaseFade();
void fadeManager();
void RenderFadeOut();
void RenderFadeIn();
void setFade(fadeState fadeState);
void setFadeScene(int scene);