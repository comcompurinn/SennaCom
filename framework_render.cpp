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
	immediate_context->PSSetSamplers(0, 1, &sampler_states[0]);
	immediate_context->PSSetSamplers(0, 1, &sampler_states[1]);
	immediate_context->PSSetSamplers(0, 1, &sampler_states[2]);

	// Render the first sprite
	sprites[0]->render(immediate_context, 600, 50, 100, 100, 0.0f, 1.0f, 1.0f, 0.5f,30);

#ifdef USE_IMGUI
	ImGui::Render();

	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

#endif

	UINT sync_interval{ 0 };
	swap_chain->Present(sync_interval, 0);

}