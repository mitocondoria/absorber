#include "fade.h"
#include "../Sprite/object.h"
#include "../Operation.h"
#include "../time.h"
#include "../Scene/SceneManager.h"
#include <GWLib.h>
fadeState fade_state = FADE_END;
Object fade;
float alpha = 0;
float fadeSpeed = 255.0f;
int to_scene = -1;

void initFade() {
	fade.handle = CreateSprite("assets/fade.png");
}
void releaseFade() {
	ReleaseSprite(fade.handle);
}
void fadeManager() {
	switch (fade_state) {
	case FADE_OUT:
		RenderFadeOut();
		break;
	case FADE_IN:
		RenderFadeIn();
		break;
	}
}
void RenderFadeOut() {
	Time& time = Time::instance();
	if (alpha + time.frame * fadeSpeed < 255) {
		alpha += time.frame * fadeSpeed;
	}
	else {
		alpha = 255;
		fade_state = FADE_IN;
		setScene((SceneType)to_scene);
	}
	SetSpriteAlpha(fade.handle,alpha);
	RenderSprite(fade.handle);
}
void RenderFadeIn() {
	Time& time = Time::instance();
	if (alpha - time.frame * fadeSpeed > 0) {
		alpha -= time.frame * fadeSpeed;
	}
	else {
		alpha = 0;
		setFadeScene(-1);
		fade_state = FADE_END;
	}
	SetSpriteAlpha(fade.handle, alpha);
	RenderSprite(fade.handle);
}
void setFade(fadeState fadeState) {
	fade_state = fadeState;
}
void setFadeScene(int scene) {
	to_scene = scene;
}