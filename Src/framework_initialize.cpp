#include"framework.h"

bool framework::initialize()
{
	HRESULT hr{ S_OK };
	FLOAT color[]{ 0.0, 0.0f, 0.0f, 1.0f };
	UINT create_device_flags{ 0 };
#ifdef _DEBUG

	create_device_flags |= D3D11_CREATE_DEVICE_DEBUG;

#endif // DEBUG
	D3D_FEATURE_LEVEL feature_levels{ D3D_FEATURE_LEVEL_11_0 };

	DXGI_SWAP_CHAIN_DESC swap_chain_desc{};
	swap_chain_desc.BufferCount = 1;
	swap_chain_desc.BufferDesc.Width = SCREEN_WIDTH;
	swap_chain_desc.BufferDesc.Height = SCREEN_HEIGHT;
	swap_chain_desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swap_chain_desc.BufferDesc.RefreshRate.Numerator = 60;
	swap_chain_desc.BufferDesc.RefreshRate.Denominator = 1;
	swap_chain_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swap_chain_desc.OutputWindow = hwnd;
	swap_chain_desc.SampleDesc.Count = 1;
	swap_chain_desc.SampleDesc.Quality = 0;
	swap_chain_desc.Windowed = !FULLSCREEN;

	hr = D3D11CreateDeviceAndSwapChain(
		NULL,
		D3D_DRIVER_TYPE_HARDWARE,
		NULL,
		create_device_flags,
		&feature_levels,
		1,
		D3D11_SDK_VERSION,
		&swap_chain_desc,
		&swap_chain,
		&device,
		NULL,
		&immediate_context);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));


	ID3D11Texture2D* back_buffer{};
	hr = swap_chain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<LPVOID*>(&back_buffer));
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	hr = device->CreateRenderTargetView(back_buffer, NULL, &render_target_view);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	back_buffer->Release();

	// ③深度ステンシルビューの作成
	ID3D11Texture2D* depth_stencil_buffer{};
	D3D11_TEXTURE2D_DESC texture2d_desc{};
	texture2d_desc.Width = SCREEN_WIDTH;
	texture2d_desc.Height = SCREEN_HEIGHT;
	texture2d_desc.MipLevels = 1;
	texture2d_desc.ArraySize = 1;
	texture2d_desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	texture2d_desc.SampleDesc.Count = 1;
	texture2d_desc.SampleDesc.Quality = 0;
	texture2d_desc.Usage = D3D11_USAGE_DEFAULT;
	texture2d_desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	texture2d_desc.CPUAccessFlags = 0;
	texture2d_desc.MiscFlags = 0;
	hr = device->CreateTexture2D(&texture2d_desc, NULL, &depth_stencil_buffer);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	D3D11_DEPTH_STENCIL_VIEW_DESC depth_stencil_view_desc{};
	depth_stencil_view_desc.Format = texture2d_desc.Format;
	depth_stencil_view_desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depth_stencil_view_desc.Texture2D.MipSlice = 0;
	hr = device->CreateDepthStencilView(depth_stencil_buffer, &depth_stencil_view_desc, &depth_stencil_view);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	depth_stencil_buffer->Release();
	// ④ビューポートの設定
	D3D11_VIEWPORT viewport{};
	viewport.TopLeftX = 0;
	viewport.TopLeftY = 0;
	viewport.Width = static_cast<float>(SCREEN_WIDTH);
	viewport.Height = static_cast<float>(SCREEN_HEIGHT);
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
	immediate_context->RSSetViewports(1, &viewport);
	//サンプラーステートオブジェクト生成	
	D3D11_SAMPLER_DESC sampler_desc;
	sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	//なんかレベル帯ディテールとは違うんかな？知らんけど書かれてるから書いとく
	sampler_desc.MipLODBias = 0.0f;
	sampler_desc.MaxAnisotropy = 16;
	sampler_desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	
	sampler_desc.BorderColor[0] = 0.0f;
	sampler_desc.BorderColor[1] = 0.0f;
	sampler_desc.BorderColor[2] = 0.0f;
	sampler_desc.BorderColor[3] = 0.0f;
	sampler_desc.MinLOD = 0.0f;
	sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;

	// ポイントサンプリング
sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
hr = device->CreateSamplerState(&sampler_desc, &sampler_states[0]);
_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

// リニアサンプリング
sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
hr = device->CreateSamplerState(&sampler_desc, &sampler_states[1]);
_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

// 異方性フィルタリング
sampler_desc.Filter = D3D11_FILTER_ANISOTROPIC;
hr = device->CreateSamplerState(&sampler_desc, &sampler_states[2]);
_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	//深度ステンシルステートの生成
	// 深度ステンシルステートの生成
	D3D11_DEPTH_STENCIL_DESC depth_stencil_desc{};
	//有効無効
	depth_stencil_desc.DepthEnable = TRUE;
  //書き込みを有効化
	depth_stencil_desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	//手前または同じ深度度なら描画を「許可
	depth_stencil_desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = device->CreateDepthStencilState(
		&depth_stencil_desc, &depth_stencil_states[0]);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	// 深度テストON・書き込みOFF
	depth_stencil_desc.DepthEnable = TRUE;
	depth_stencil_desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depth_stencil_desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = device->CreateDepthStencilState(
		&depth_stencil_desc, &depth_stencil_states[1]);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	// 深度テストON・書き込みOFF
	depth_stencil_desc.DepthEnable = FALSE;
	depth_stencil_desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depth_stencil_desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = device->CreateDepthStencilState(
		&depth_stencil_desc, &depth_stencil_states[2]);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	// 深度テストON・書き込みOFF
	depth_stencil_desc.DepthEnable = FALSE;
	depth_stencil_desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depth_stencil_desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

	hr = device->CreateDepthStencilState(
		&depth_stencil_desc, &depth_stencil_states[3]);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	//スプライトオブジェの生成
	sprites[0] = new Sprite(device , L".\\resources\\cyberpunk.jpg");
	sprites[1] = new Sprite(device, L".\\resources\\player-sprites.png");




	return true;

}