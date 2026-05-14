#pragma once
class Button {
public:
	Button() {}
	void setPicture(const char* path);
	void setPictureAndFrame(const char* path);
	void setXAndY(float x, float y);
	void setXAndYAndFrame(float x, float y);
	void setScale(float scale);
	void setScaleAndFrame(float scale);
	float scale = 1.0f;
	float frameX = 0.0f;
	float frameY = 0.0f;
	float x = 0.0f;
	float y = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float widthFrame = 0.0f;
	float heightFrame = 0.0f;
	int handle = -1;
	bool isMatchCorsor = false;
};
void RenderButtonAndFrame(Button button,int* frame);
void RenderButton(Button button);