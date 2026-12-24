#pragma once

#include <windows.h>
#include <tchar.h>
#include<cstdint>
//ユニット1
#include <d3d11.h> 
#include "misc.h"
#include "high_resolution_timer.h"
#include "Sprite.h"

#ifdef USE_IMGUI
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
extern ImWchar glyphRangesJapanese[];
#endif

#define SCREEN_WIDTH 1680
#define SCREEN_HEIGHT 920
#define FULLSCREEN FALSE
#define APPLICATION_NAME L"SENNA_CORE"


class framework
{
public:
	CONST HWND hwnd;


	framework(HWND hwnd);
	~framework();

	framework(const framework&) = delete;
	framework& operator=(const framework&) = delete;
	framework(framework&&) noexcept = delete;
	framework& operator=(framework&&) noexcept = delete;

private:
	bool initialize();
	void update(float elapsed_time/*Elapsed seconds from last frame*/);
	void render(float elapsed_time/*Elapsed seconds from last frame*/);
	bool uninitialize();
	//FLOAT rgb[4]{ 0.0f, 0.0f, 0.7f, 1.0f };
	int rgb[3]{ 0, 0, 179  };
	public:
	//上をフロートへ変換
	int run();
	Sprite* sprites[8]{};
	ID3D11SamplerState* sampler_states[3]{};
	ID3D11DepthStencilState* depth_stencil_states[4]{};

	LRESULT CALLBACK handle_message(
		HWND hwnd,
		UINT msg,
		WPARAM wparam,
		LPARAM lparam
	);
	private:
	void calculate_frame_stats();
	

private:
	high_resolution_timer tictoc; // 高精度タイマー
	uint32_t frames_per_second{ 0 }; // FPS計測用カウンタ
	float count_by_seconds{ 0.0f }; // FPS更新タイミング管理
	//ユニット１
	//device: 3Dモデルやテクスチャなどの「リソースを作成」する機能。
	ID3D11Device* device = nullptr;
	//immediate_context: 「描画せよ」という「命令を発行」する機能。
	ID3D11DeviceContext* immediate_context = nullptr;
	//swap_chain: 描画した結果をウィンドウに「表示（フリップ）」する機能。
	IDXGISwapChain* swap_chain = nullptr;
	//render_target_view: 画面（色）の書き込み先。
	ID3D11RenderTargetView* render_target_view = nullptr;
	//depth_stencil_view: 奥行き（前後関係）の判定用バッファ。
	ID3D11DepthStencilView* depth_stencil_view = nullptr;
	
};

