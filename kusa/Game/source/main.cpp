#include <GWLib.h>
#include <chrono>
#include "Game.h"
#include "Master.h"
#include "UtilityAsset.h"

#if USE_IMGUI
#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#endif

#if USE_IMGUI
// GWLibライブラリーデバッグ情報
extern Sprite gaSprites[SPRITE_MAX];
void DebugUsage()
{
	int sprite = 0;
	for(int i=0; i<SPRITE_MAX; i++){
		if(gaSprites[i].flag) sprite++;
	}

	int texture = GetTextureUseCount();
	int se = GetSEUseCount();

	ImGui::Begin("GWLib");
	ImGui::Text("SE : %d / %d", se, SE_MAX);
	ImGui::Text("Sprite : %d / %d", sprite, SPRITE_MAX);
	ImGui::Text("Texture : %d / %d", texture, TEXTURE_MAX);
	ImGui::End();
}
#endif

// エントリーポイント
int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	bool isFullscreen = false;
#ifndef _DEBUG
	isFullscreen = MessageBox(nullptr, "GWLib", "フルスクリーンモードで起動しますか？", MB_YESNO) == IDYES;
#endif
#if USE_IMGUI
	ImGui::CreateContext();
#endif
	// GWLibの初期化
	if(!InitializeGWLib("GWLib", SCREEN_WIDTH, SCREEN_HEIGHT, isFullscreen)){
		return true;
	}

	InitializeSound();

	UtilityAsset::Initialize();

	Game::instance().GameInitialize();
	auto startTime = std::chrono::high_resolution_clock::now();
	long long stackDeltaTime = 0;
	int frameCount = 0;
	while (!IsQuitMessage())
	{
		auto nowTime = std::chrono::high_resolution_clock::now();

		auto deltaTime = std::chrono::duration_cast<std::chrono::milliseconds>(nowTime - startTime).count();
		frameCount++;
		if (!UpdateWindowMessage())
		{
			UpdateInput();

#if USE_IMGUI
			// imgui update
			ImGuiIO &io = ImGui::GetIO();
			io.DeltaTime = 1.0f / 60.0f;
			io.DisplaySize.x = SCREEN_WIDTH;
			io.DisplaySize.y = SCREEN_HEIGHT;
			io.MouseDown[0] = GetKeyState(VK_LBUTTON) & 0x8000;
			io.MouseDown[1] = GetKeyState(VK_RBUTTON) & 0x8000;
			//	int mx, my;
		//	GetMousePosition(&mx, &my);
		//	io.MousePos = { (float)mx, (float)my };
			ImGui_ImplDX11_NewFrame();
			ImGui_ImplWin32_NewFrame();
			ImGui::NewFrame();
#endif

			// ゲーム更新
			Game::instance().GameUpdate();

			// 描画の開始
			BeginRenderScene();

			// 画面のクリア
			ClearDisp();

			SetDefaultRenderState();

			// ゲーム描画
			Game::instance().GameRender();

			// UI描画
			Game::instance().GameRenderUI();

#if USE_IMGUI
			DebugUsage();

			// Render dear imgui into screen
			ImGui::Render();
			ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
#endif

			// 描画の終了
			EndRenderScene();
			// 画面の表示
			FlipDisp();
		}
		stackDeltaTime += deltaTime;
		if (stackDeltaTime >= 1000) {
			Game::instance().fps = frameCount;
			frameCount = 0;
			stackDeltaTime -= 1000;
		}
		startTime = nowTime;
	}

	Game::instance().GameFinalize();

	UtilityAsset::Release();

	FinalizeSound();

	// GWLibの解放
	FinalizeGWLib();

	return 0;
}
