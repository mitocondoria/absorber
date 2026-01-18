#pragma once

#define SCREEN_WIDTH	1280
#define SCREEN_HEIGHT	720
#define WORLD_ROW	100
#define WORLD_COL	100
#define WORLD_WIDTH	WORLD_ROW * 32
#define WORLD_HEIGHT WORLD_COL * 32
#define WATER_SOURCE_AMOUNT 15
#define LIGHT_SOURCE_AMOUNT 15
#define MAX_WATER_MASS 20
#define MAX_LIGHT_MASS 20

void GameInitialize();	// èâä˙âª
void GameFinalize();	// èIóπ

void GameUpdate();		// çXêV

void GameRender();		// ï`âÊ
void GameRenderUI();	// UIï`âÊ