#pragma once
/**
 *	@file
 *	@brief	GameWorks Library 関連
 */

// Win32API Header
#include <Windows.h>
#include <assert.h>
#include <stdio.h>
#include <FreeImage/x64/FreeImage.h>

// GWLib Header
#include "Debug.h"
#include "Window.h"
#include "DirectX.h"
#include "Texture.h"
#include "Helper/2DHelper.h"
#include "Helper/Input.h"
#include "Helper/Font.h"
#include "Sound.h"
#include "Logger.h"
#include "Math/GWLibMath.h"
#include "Math/Collision.h"
#include "Math/Easing.h"


// GWLibの初期化
bool InitializeGWLib(const char* pName, int width, int height, bool isFullscreen);
// GWLibの解放
void FinalizeGWLib(void);
