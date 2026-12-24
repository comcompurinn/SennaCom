#include "framework.h"

framework::framework(HWND hwnd) : hwnd(hwnd)
{
}

int framework::run()
{
	MSG msg{};

	if (!initialize())
	{
		return 0;
	}

#ifdef USE_IMGUI
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::GetIO().Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\consola.ttf", 14.0f, nullptr, glyphRangesJapanese);
	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(device, immediate_context);
	ImGui::StyleColorsDark();
#endif

	while (WM_QUIT != msg.message)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			tictoc.tick();
			calculate_frame_stats();
			update(tictoc.time_interval());
			render(tictoc.time_interval());
		}
	}

#ifdef USE_IMGUI
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
#endif


#if 1
	BOOL fullscreen{};
	swap_chain->GetFullscreenState(&fullscreen, 0);
	if (fullscreen)
	{
		swap_chain->SetFullscreenState(FALSE, 0);
	}
#endif

	return uninitialize() ? static_cast<int>(msg.wParam) : 0;
}


bool framework::uninitialize()
{
	// スプライトの解放
	for (int i = 0; i < 8; ++i)
	{
		if (sprites[i] != nullptr)
		{
			delete sprites[i];
			sprites[i] = nullptr;
		}
	}
	device->Release();
	immediate_context->Release();
	swap_chain->Release();
	render_target_view->Release();
	depth_stencil_view->Release();
	for (int i = 0; i < 3; ++i)
	{
		if (sampler_states[i] != nullptr)
		{
			sampler_states[i]->Release();
			sampler_states[i] = nullptr;
		}


	}

	// 深度ステンシルステートの解放
	for (int i = 0; i < 4; ++i)
	{
		if (depth_stencil_states[i] != nullptr)
		{
			depth_stencil_states[i]->Release();
			depth_stencil_states[i] = nullptr;
		}
	}
		
	
	return true;
}

framework::~framework()
{


}