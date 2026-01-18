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
void Object::setScale(float scale) {
	this->scale = scale;
	this->width *= scale;
	this->height *= scale;
}
Object Object::updatePos(float vecX,float vecY) {
	this->x += vecX;
	this->y += vecY;
	return *this;
}
