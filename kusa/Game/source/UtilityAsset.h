#pragma once

enum WindowAssetIndex
{
	WindowGreenFrame,
	WindowNoFrame,
	WindowBrownWood,
	WindowButtonBasic,
	WindowButtonGreen,
	WindowGauge,
	WindowGetDiamond,
	WindowNoDiamond,
	WindowAccentLine,
	WindowAssetMax
};

extern int hWindowFrame[WindowAssetMax][9];

extern int hNumber[10];

namespace UtilityAsset
{
	void Initialize();

	void Release();
}