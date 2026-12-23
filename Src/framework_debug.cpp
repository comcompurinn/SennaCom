#include"framework.h"
#include <sstream>


void framework::calculate_frame_stats()
{
	if (++frames_per_second, (tictoc.time_stamp() - count_by_seconds) >= 1.0f)
	{
		float fps = static_cast<float>(frames_per_second);
		std::wostringstream outs;
		outs.precision(6);
		outs << L"X3DGP" << L" : FPS : " << fps << L" / " << L"Frame Time : " << 1000.0f / fps << L" (ms)";
		SetWindowTextW(hwnd, outs.str().c_str());

		frames_per_second = 0;
		count_by_seconds += 1.0f;
	}
}
