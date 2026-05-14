#include "Collision.h"

#include <algorithm>
#include <math.h>

inline float signf(float v) { return (v >= 0.0f) ? 1.0f : -1.0f; }
inline float clampf(float v, float lo, float hi) { return std::max(lo, std::min(v, hi)); }

// 円と円の当たり判定
bool HitCheck(HitCircle circle1, HitCircle circle2, HitResult* res)
{
	const float distX = circle1.posX - circle2.posX;
	const float distY = circle1.posY - circle2.posY;
	const float radiusSum = circle1.radius + circle2.radius;

	const float distSqrt = distX * distX + distY * distY;
	const float radiusSumSqrt = radiusSum * radiusSum;

	// 半径の和よりも2円間の距離が近いと当たっている
	const bool hit = (distSqrt < radiusSumSqrt);

	if (!hit) { return false; }

	if (res)
	{
		res->isHit = true;

		const float dist = (float)sqrt(std::max(distSqrt, 0.0f));

		// 完全に円が重なっている場合を除いて
		if (dist > 0.0f)
		{
			// 2円が重ならなくなる距離
			float overlap = radiusSum - dist;
			res->pushX = distX / dist * overlap;
			res->pushY = distY / dist * overlap;
		}
	}

	return true;
}

// 円と四角の当たり判定
bool HitCheck(HitCircle circle, HitBox box, HitResult* res)
{
	const float halfW = box.width * 0.5f;
	const float halfH = box.height * 0.5f;

	// 円中心を矩形中心基準の座標へ
	const float distX = circle.posX - box.posX;
	const float distY = circle.posY - box.posY;

	// 矩形の範囲 [-halfW, halfW], [-halfH, halfH] にクランプ → 最近接点
	const float qx = clampf(distX, -halfW, halfW);
	const float qy = clampf(distY, -halfH, halfH);

	// 最近点（ワールド座標）
	const float cx = box.posX + qx;
	const float cy = box.posY + qy;

	// 最近点→円中心ベクトル
	const float vx = circle.posX - cx;
	const float vy = circle.posY - cy;

	const float d2 = vx * vx + vy * vy;
	const float r2 = circle.radius * circle.radius;

	// ヒット判定（触れているだけも含めるなら <= に）
	if (d2 > r2) return false;

	if (res) {
		res->isHit = true;

		const float distance = (float)sqrt(std::max(d2, 0.0f));

		// 通常ケース：最近点が円の外側にある
		if (distance > 0.0f)
		{
			float overlap = circle.radius - distance;
			res->pushX = vx / distance;
			res->pushY = vy / distance;
		}
		else
		{
			// 円中心が矩形の“内側”にある（最近点 = 円中心）
			// 近い方の面へ押し出す（内接まで）：面までの距離 + 半径
			const float gapX = halfW - (float)fabs(distX); // 中心→最近の左右面まで
			const float gapY = halfH - (float)fabs(distY); // 中心→最近の上下面まで

			if (gapX < gapY)
			{
				float overlap = gapX + circle.radius;
				res->pushX = signf(distX) * overlap;
				res->pushY = 0.0f;
			}
			else
			{
				float overlap = gapY + circle.radius;
				res->pushX = 0.0f;
				res->pushY = signf(distY) * overlap;
			}
		}
	}
	return true;
}

// 四角と四角の当たり判定
bool HitCheck(HitBox box1, HitBox box2, HitResult* res)
{
	const float dx = box1.posX - box2.posX;   // b → a
	const float dy = box1.posY - box2.posY;

	const float ax = (float)fabs(dx);
	const float ay = (float)fabs(dy);

	const float ahx = box1.width * 0.5f;
	const float ahy = box1.height * 0.5f;
	const float bhx = box2.width * 0.5f;
	const float bhy = box2.height * 0.5f;

	const float rangeX = ahx + bhx;
	const float rangeY = ahy + bhy;

	// 触れているだけをヒットに含めたければ、 ">=" を ">" に
	if (ax >= rangeX) { return false; }
	if (ay >= rangeY) { return false; }

	if (res)
	{
		res->isHit = true;

		const float overlapX = rangeX - ax;
		const float overlapY = rangeY - ay;

		if (overlapX < overlapY)
		{
			// X軸で解決（b→a の符号）
			res->pushX = signf(dx) * overlapX;
			res->pushY = 0.0f;
		}
		else 
		{
			// Y軸で解決
			res->pushX = 0.0f;
			res->pushY = signf(dy) * overlapY;
		}
	}
	return true;
}

HitBox::HitBox(float _x, float _y, float _width, float _height, PIVOT pivot)
{
	initialize(_x, _y, _width, _height, pivot);
}

void HitBox::initialize(float _x, float _y, float _width, float _height, PIVOT pivot)
{
	width = _width;
	height = _height;

	float halfW = _width * 0.5f;
	float halfH = _height * 0.5f;

	// pivot の数値は [行*10 + 列] で表現している
	// 列 ( 0=Left,1=Center,2=Right )
	// 行 ( 0=Top, 1=Center, 2=Bottom )
	int offsetX = -(pivot % 10) + 1;
	int offsetY = -(pivot / 10) + 1;

	posX = _x + halfW * offsetX;
	posY = _y + halfH * offsetY;
}

void HitBox::SetFromEdges(float top, float bottom, float left, float right)
{
	width = right - left;
	height = bottom - top;
	posX = left + width * 0.5f;
	posY = top + height * 0.5f;
}