#include"framework.h"

void framework::update(float elapsed_time/*Elapsed seconds from last frame*/)
{
#ifdef USE_IMGUI
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
#endif



#ifdef USE_IMGUI
	ImGui::Begin("ImGUI");
	//ここに処理を書いていく
	ImGui::Text("TestHello!");
	ImGui::Button(u8"テストぼたん");
	//ImGui::SliderFloat(u8"背景色", &color, 0.0f, 10.0f);
	ImGui::SliderInt3("RGB", rgb, 0, 255);



	ImGui::End();
#endif
}