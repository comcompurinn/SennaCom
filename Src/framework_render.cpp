#include"framework.h"


void framework::render(float elapsed_time/*Elapsed seconds from last frame*/)
{

	HRESULT hr{ S_OK };
	FLOAT color[4]{
	static_cast<float>(rgb[0]) / 255.0f,
	static_cast<float>(rgb[1]) / 255.0f,
	static_cast<float>(rgb[2]) / 255.0f,
	1.0f
	};
	immediate_context->ClearRenderTargetView(render_target_view, color);
	immediate_context->ClearDepthStencilView(depth_stencil_view,
		D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
	immediate_context->OMSetRenderTargets(1, &render_target_view, depth_stencil_view);
	//サンプラーステートバインド
	immediate_context->PSSetSamplers(0, 3, sampler_states);
	// 深度テストOFF・深度書き込みOFF
	immediate_context->OMSetDepthStencilState(
		   depth_stencil_states[2], 1);

	// Render the first sprite
	sprites[0]->render(immediate_context, 0, 0, 1280, 720, 1, 1, 1, 1, 0);
	sprites[1]->render(immediate_context, 500, 200, 200, 200, 1, 1, 1, 1, 0, 0, 0, 140, 240);
#ifdef USE_IMGUI
	ImGui::Render();

	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

#endif

	UINT sync_interval{ 0 };
	swap_chain->Present(sync_interval, 0);

}