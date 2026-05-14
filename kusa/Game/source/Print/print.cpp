#include "print.h"
#include "DirectX.h"
#include <DirectXTex.h>
#include <wincodec.h>
#include <windows.h>
#include <iostream>
#include <gdiplus.h>
#include "../Sprite/object.h"
#include "../Map/map.h"
#include <filesystem>

std::filesystem::path getExe();

void pngMiniMap() {
	Plant& plant = Plant::instance();
	Map& map = Map::instance();

	ID3D11Texture2D* renderTexture = nullptr;
	ID3D11RenderTargetView* rtv = nullptr;

	D3D11_TEXTURE2D_DESC desc{};
	desc.Width = 2560;  // ミニマップサイズ
	desc.Height = 1440;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	// デバイス取得
	ID3D11Device* device = GetDevice();
	ID3D11DeviceContext* context = GetDeviceContext();
	if (!device || !context) {
		OutputDebugStringA("[printMiniMap] No device/context\n");
		return;
	}

	// テクスチャ作成
	HRESULT hr = device->CreateTexture2D(&desc, nullptr, &renderTexture);
	if (FAILED(hr) || !renderTexture) {
		OutputDebugStringA("[printMiniMap] CreateTexture2D failed\n");
		return;
	}

	// RTV作成
	hr = device->CreateRenderTargetView(renderTexture, nullptr, &rtv);
	if (FAILED(hr) || !rtv) {
		OutputDebugStringA("[printMiniMap] CreateRenderTargetView failed\n");
		if (renderTexture) { renderTexture->Release(); renderTexture = nullptr; }
		return;
	}

	// バインドして描画
	ID3D11RenderTargetView* prevRTV = GetRTV();
	context->OMSetRenderTargets(1, &rtv, nullptr);

	// ビューポートはテクスチャサイズに合わせる
	D3D11_VIEWPORT vp{};
	vp.Width = static_cast<FLOAT>(desc.Width);
	vp.Height = static_cast<FLOAT>(desc.Height);
	vp.MinDepth = 0.0f;
	vp.MaxDepth = 1.0f;
	vp.TopLeftX = 0;
	vp.TopLeftY = 0;
	context->RSSetViewports(1, &vp);

	float clearColor[4] = { 256,256,256, 1 };
	context->ClearRenderTargetView(rtv, clearColor);

	float scale = ((WORLD_COL + WORLD_ROW) / 2.0f) / 30.0f;
	float initX = SCREEN_WIDTH / 2.0f - WORLD_WIDTH / scale / 2.0f;
	float initY = SCREEN_HEIGHT / 2.0f - WORLD_HEIGHT / scale / 2.0f;

	// ミニマップ描画（スケールは既存ロジック）
	for (int col = 0; col < map.backgroundMap.size(); col++) {
		for (int row = 0; row < map.backgroundMap[col].size(); row++) {
			RenderSpriteScale(map.backgroundMap[col][row].handle
				, initX + 3200.0f / scale * (float)row
				, initY + 3200.0f / scale * (float)col
				, map.backgroundMap[col][row].scale / scale
				, false);
		}
	}
	for (int col = 0; col < map.tileMap.size(); col++) {
		for (int row = 0; row < map.tileMap[col].size(); row++) {
			if (map.tileMap[col][row]->handle != -1) {
				RenderSpriteRot(map.tileMap[col][row]->handle
					, initX + map.tileMap[col][row]->mapX / scale
					, initY + map.tileMap[col][row]->mapY / scale
					, ToRadian(map.tileMap[col][row]->rotate)
					, map.tileMap[col][row]->scale / scale
					, false);
			}
		}
	}
	RenderSpriteScale(plant.handle
		, initX + plant.mapX / scale
		, initY + plant.mapY / scale
		, plant.scale / scale
		, false);

	// 描画を確実に完了させる
	context->Flush();

	// 元の RTV に戻す
	context->OMSetRenderTargets(1, &prevRTV, nullptr);
	D3D11_VIEWPORT vp2{};
	vp2.Width = static_cast<FLOAT>(SCREEN_WIDTH);
	vp2.Height = static_cast<FLOAT>(SCREEN_HEIGHT);
	vp2.MinDepth = 0.0f;
	vp2.MaxDepth = 1.0f;
	vp2.TopLeftX = 0;
	vp2.TopLeftY = 0;
	context->RSSetViewports(1, &vp2);

	// キャプチャして保存（WIC を使うので COM 初期化）
	DirectX::ScratchImage image;
	hr = S_OK;
	if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
		hr = DirectX::CaptureTexture(device, context, renderTexture, image);
		if (SUCCEEDED(hr)) {
			auto path = getExe() / "miniMap.png";
			hr = DirectX::SaveToWICFile(
				image.GetImages(),
				image.GetImageCount(),
				DirectX::WIC_FLAGS_NONE,
				GUID_ContainerFormatPng,
				path.c_str()
			);
			if (FAILED(hr)) {
				OutputDebugStringA("[printMiniMap] SaveToWICFile failed\n");
			}
		}
		else {
			OutputDebugStringA("[printMiniMap] CaptureTexture failed\n");
		}
		CoUninitialize();
	}
	else {
		OutputDebugStringA("[printMiniMap] CoInitializeEx failed\n");
	}

	// 解放
	if (rtv) { rtv->Release(); rtv = nullptr; }
	if (renderTexture) { renderTexture->Release(); renderTexture = nullptr; }
	auto path = getExe() / "miniMap.png";
	printMiniMap(path.c_str());
}

#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

void printMiniMap(const wchar_t* filePath)
{
	// GDI+初期化
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

	// プリンターDC取得
	HDC hdcPrinter = CreateDC("WINSPOOL", NULL, NULL, NULL);
	if (!hdcPrinter) {
		std::cout << "プリンター取得失敗\n";
		return;
	}

	DOCINFO docInfo = {};
	docInfo.cbSize = sizeof(DOCINFO);
	docInfo.lpszDocName = "MiniMap Print";

	StartDoc(hdcPrinter, &docInfo);
	StartPage(hdcPrinter);

	// PNG読み込み
	Image image(filePath);

	// Graphics作成（これが超重要）
	Graphics graphics(hdcPrinter);

	// 印刷サイズ取得
	int printerWidth = GetDeviceCaps(hdcPrinter, HORZRES);
	int printerHeight = GetDeviceCaps(hdcPrinter, VERTRES);

	// 画像描画（全体にフィット）
	graphics.DrawImage(&image, 0, 0, printerWidth, printerHeight);

	EndPage(hdcPrinter);
	EndDoc(hdcPrinter);

	DeleteDC(hdcPrinter);

	GdiplusShutdown(gdiplusToken);
}
std::filesystem::path getExe() {
	wchar_t buffer[MAX_PATH];
	GetModuleFileNameW(NULL, buffer, MAX_PATH);

	std::filesystem::path exePath(buffer);
	return exePath.parent_path();
}