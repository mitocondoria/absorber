#pragma once

struct HitCircle
{
	float posX = 0.0f;
	float posY = 0.0f;
	float radius = 0.0f;

	HitCircle() {}
	HitCircle(float _x, float _y, float _radius) : posX(_x), posY(_y), radius(_radius) {}
};

struct HitBox
{
	float posX = 0.0f;
	float posY = 0.0f;
	float width = 0.0f;
	float height = 0.0f;

	enum PIVOT
	{
		TOP_LEFT,
		TOP_CENTER,
		TOP_RIGHT,
		CENTER_LEFT = 10,
		CENTER,
		CENTER_RIGHT,
		BOTTOM_LEFT = 20,
		BOTTOM_CENTER,
		BOTTOM_RIGHT,
	};

	HitBox() {}
	HitBox(float _x, float _y, float _width, float _height, PIVOT pivot);

private:
	void initialize(float _x, float _y, float _width, float _height, PIVOT pivot);

	void SetFromEdges(float top, float bottom, float left, float right);
};

struct HitResult
{
	bool  isHit = false;
	float pushX = 0.0f;	// ‰Ÿ‚µ•Ô‚µƒxƒNƒgƒ‹
	float pushY = 0.0f;	// ‰Ÿ‚µ•Ô‚µƒxƒNƒgƒ‹
};

// ‰~‚Æ‰~‚Ì“–‚½‚è”»’è
bool HitCheck(HitCircle circle1, HitCircle circle2, HitResult* res = nullptr);

// ‰~‚ÆŽlŠp‚Ì“–‚½‚è”»’è
bool HitCheck(HitCircle circle, HitBox box, HitResult* res = nullptr);

// ŽlŠp‚ÆŽlŠp‚Ì“–‚½‚è”»’è
bool HitCheck(HitBox box1, HitBox box2, HitResult* res = nullptr);