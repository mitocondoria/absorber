#include "UtilityAsset.h"

#include <string>
#include <GWLib.h>


int hWindowFrame[WindowAssetMax][9];

int hNumber[10];

void UtilityAsset::Initialize()
{
	// デフォルトウィンドウアセットの読み込み
	for (int i = 0; i < WindowAssetIndex::WindowAssetMax; ++i)
	{
		std::string fileName = "assets/Window/window" + std::to_string(i + 1) + ".png";

		CreateSpriteMatrix(fileName.c_str(), 3, 3, hWindowFrame[i]);
	}

	// 数字フォント読み込み
	CreateSpriteMatrix("assets/Font/number.png", 10, 1, hNumber);
}

void UtilityAsset::Release()
{
	for (int i = 0; i < WindowAssetIndex::WindowAssetMax; ++i)
	{
		ReleaseSpriteMatrix(hWindowFrame[i], 9);
	}

	ReleaseSpriteMatrix(hNumber, 10);
}