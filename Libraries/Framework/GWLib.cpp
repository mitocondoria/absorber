/**
 *	@file
 *	@brief	GameWorks Library 関連
 */
#include "GWLib.h"

// GWLibの初期化
bool InitializeGWLib(const char* pName, int width, int height, bool isFullscreen)
{
	// ウィンドウの生成
	if (!CreateGameWindow(pName, 0, 0, width, height, isFullscreen))
	{
		return false;
	}
	// ロガー系初期化
	if(!InitializeLogger()) return false;
	// DirectXの初期化
	if (!InitializeDirectX(GetWindowHandle(), width, height, isFullscreen))
	{
		return false;
	}
	// サウンド初期化
	if (!InitializeSound())
	{
		return false;
	}

	// 入力システムの初期化
	InitializeInput();

	return true;
}


// GWLibの解放
void FinalizeGWLib(void)
{
	// 入力システムの解放
	FinalizeInput();

	// サウンドの終了処理
	FinalizeSound();

	// DirectXの終了処理
	FinalizeDirectX();
}

