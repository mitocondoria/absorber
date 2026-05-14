#include "Gauge.h"

GaugeMaster& GaugeMaster::instance() {
	static GaugeMaster gaugeMaster;
	return gaugeMaster;
}


Gauge::Gauge() {}

void Gauge::setNumberXAndY(float x,float y) {
	this->numberX = x;
	this->numberY = y;
}