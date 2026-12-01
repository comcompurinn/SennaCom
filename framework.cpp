#include "framework.h"

framework::framework(HWND hwnd) : hwnd(hwnd)
{
}



bool framework::uninitialize()
{

	device->Release();
	immediate_context->Release();
	swap_chain->Release();
	render_target_view->Release();
	depth_stencil_view->Release();

	return true;
}

framework::~framework()
{

}