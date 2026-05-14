#include "grower.h"
Grower::Grower(){}
std::pair<int, int> connection(int up, int down, int left, int right) {
	int count = up + down + left + right;

	if (count == 4) {
		return{ CROSS, 0 };
	}

	if (count == 3)
	{
		if (!up)    return { T, 180 };
		if (!down)  return { T,0 };
		if (!left)  return { T, 90 };
		if (!right) return { T, -90 };
	}

	if (count == 2)
	{
		if (up && down)   return { LINE, 0 };
		if (left && right) return { LINE, 90 };

		if (up && right)   return { CORNER, 0 };
		if (up && left)    return { CORNER, -90 };
		if (down && right) return { CORNER, 90 };
		if (down && left)  return { CORNER, 180 };
	}

	if (count == 1)
	{
		if (left || right) return { LINE, 90 };
		if (up || down)    return { LINE, 0 };
	}
	return { CROSS,0 };
}