#include <GWLib.h>
#include "object.h"

Object::Object() {}

void Object::setXAndY(float x,float y)
{
	this->x = x;
	this->y = y;
}
void Object::setPicture(const char* picture) {
	this->handle = CreateSprite(picture);
	this->width = GetSpriteTextureWidth(this->handle);
	this->height = GetSpriteTextureHeight(this->handle);
}
void Object::setPicture(const char* picture,float scale) {
	this->handle = CreateSprite(picture);
	this->scale = scale;
	this->width = GetSpriteTextureWidth(this->handle) * scale;
	this->height = GetSpriteTextureHeight(this->handle) * scale;
}
Object Object::updatePos(float vecX,float vecY) {
	this->x += vecX;
	this->y += vecY;
	return *this;
}
