#include "myMath.h"
std::pair<float,float> myLerp(Vec fromVec, Vec toVec, int pointNum) {
	float dxs = toVec.screenX - fromVec.screenX;
	float dys = toVec.screenY - fromVec.screenY;
	float dx = dxs / pointNum;
	float dy = dys / pointNum;
	return {dx,dy};
}
float myPythagoras(float dx,float dy) {
	return sqrt(dx * dx + dy * dy);
}