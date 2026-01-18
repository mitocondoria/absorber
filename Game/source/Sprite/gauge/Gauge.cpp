#include "Gauge.h"
#include <GWLib.h>
#include "../../UtilityAsset.h"

Gauge::Gauge() {}

void Gauge::setNumberXAndY(float x,float y) {
	this->numberX = x;
	this->numberY = y;
}
void Gauge::setScaleNum() {
	this->numberWidth *= this->scale;
	this->numberHeight *= this->scale;
}