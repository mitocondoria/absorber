#pragma once
#include "../object.h"
class Background {
private:
	Background(){}
public:
	static Background& instance();
	int main = -1;
	int dirt = -1;
	int sky = -1;
	int rain0 = -1;
	int rain1 = -1;
};
