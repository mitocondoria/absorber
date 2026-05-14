#include "animation.h"
#include <cmath>
#include "../time.h"
#include <GWLib.h>
int repeatIndex(float size,float speed) {
	return (int)static_cast<int>(std::round(((sinf(speed * ToRadian(Time::instance().timer)) + 1.0f) / 2.0f) * (size - 1.0f)));
}
int sigmaIndex(float size, float speed, int index) {
	if (Time::instance().timer % (int)speed != 0) return index;
	index++;
	if (index >= size) index = 0;
	return index;
}