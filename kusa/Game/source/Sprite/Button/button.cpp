#include "button.h"
#include <GWLib.h>
void RenderButtonAndFrame(Button button,int* frame) {
	if (button.isMatchCorsor) {
		RenderSpriteTiled(frame, 32, button.frameX-5, button.frameY-5, button.widthFrame+10, button.heightFrame+10);
		RenderSpriteScale(button.handle,
			button.x,
			button.y,
			button.scale);
	}
	else {
		RenderSpriteTiled(frame, 32, button.frameX, button.frameY, button.widthFrame, button.heightFrame);
		RenderSpriteScale(button.handle,
			button.x,
			button.y,
			button.scale);
	}
}
void RenderButton(Button button) {
	if (button.isMatchCorsor) {
		float rate = 1.2f;
		RenderSpriteScale(button.handle,
			button.x - (button.width*rate-button.width) / 2.0f,
			button.y - (button.height * rate - button.height) / 2.0f,
			button.scale * rate,false);
	}
	else {
		RenderSpriteScale(button.handle,
			button.x,
			button.y,
			button.scale);
	}
}
void Button::setXAndY(float x, float y)
{
	this->x = x;
	this->y = y;
}
void Button::setXAndYAndFrame(float x, float y) {
	this->x = x;
	this->y = y;
	this->frameX = this->x - (widthFrame - width) / 2;
	this->frameY = this->y - (heightFrame - height) / 2;
}
void Button::setPicture(const char* picture) {
	this->handle = CreateSprite(picture);
	this->width = GetSpriteTextureWidth(this->handle);
	this->height = GetSpriteTextureHeight(this->handle);
}
void Button::setPictureAndFrame(const char* picture) {
	this->handle = CreateSprite(picture);
	this->width = GetSpriteTextureWidth(this->handle);
	this->height = GetSpriteTextureHeight(this->handle);
	this->widthFrame = this->width * 1.4f;
	this->heightFrame = this->height * 1.4f;
}
void Button::setScale(float scale) {
	this->scale = scale;
	this->width *= scale;
	this->height *= scale;
}
void Button::setScaleAndFrame(float scale) {
	this->scale = scale;
	this->width *= scale;
	this->height *= scale;
	this->widthFrame *= scale;
	this->heightFrame *= scale;
}