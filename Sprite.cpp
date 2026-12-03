#include"Sprite.h"
#include"misc.h"
#include<sstream>
#include <memory>  // unique_ptr、make_unique
#include <cstdio>  // FILE、freadなど
Sprite::Sprite(ID3D11Device* device)
{
	struct vertex vertices[]  
	{
		{ { -0.5, +0.5, 0 }, { 1, 1, 1, 1 } },
		{ { +0.5, +0.5, 0 }, { 1, 0, 0, 1 } },
		{ { -0.5, -0.5, 0 }, { 0, 0, 1, 1 } },
		{ { +0.5, -0.5, 0 }, { 0, 1, 0, 1 } }
	};
	//頂点バッファ
	HRESULT hr{ S_OK };
			{
	D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(vertices);
	buffer_desc.Usage = D3D11_USAGE_DYNAMIC;
	buffer_desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	buffer_desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	buffer_desc.MiscFlags = 0; 
	buffer_desc.StructureByteStride = 0;
	D3D11_SUBRESOURCE_DATA subresources_data{};
	subresources_data.pSysMem = vertices;
	subresources_data.SysMemPitch = 0;
	subresources_data.SysMemSlicePitch = 0;
	hr = device->CreateBuffer(&buffer_desc, &subresources_data, &vertex_buffer);
	  _ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	}

	
	//頂点シェーダ―オブジェクトの生成
	
	const char* cso_name("Sprite_vs.cso");
	FILE* fp{};
	fopen_s(&fp,cso_name,"rb");
	_ASSERT_EXPR_A(fp,"CSO file not found");
	fseek(fp, 0, SEEK_END);
	long cso_sz{ftell(fp)};
	fseek(fp,0, SEEK_SET);
	std::unique_ptr<unsigned char[]> cso_data {std::make_unique<unsigned char[]>(cso_sz)};
	fread(cso_data.get(),cso_sz,1,fp);
	fclose(fp);
	
	hr = device->CreateVertexShader(cso_data.get(), cso_sz, nullptr, &vertex_shader);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	
	//入力レイアウトの生成
	{
		D3D11_INPUT_ELEMENT_DESC input_element_desc[]
		{
			{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0,
			 D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0,
			 D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }
		};
		hr = device->CreateInputLayout(input_element_desc, _countof(input_element_desc), cso_data.get(), cso_sz, &input_layout);
		_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	}
	//ピクセルシェーダーの生成

	{
	const char* cso_name("Sprite_ps.cso");
	FILE* fp{};
	fopen_s(&fp, cso_name, "rb");
	_ASSERT_EXPR_A(fp, "CSO file not found");
	fseek(fp, 0, SEEK_END);
	long cso_sz{ ftell(fp) };
	fseek(fp, 0, SEEK_SET);
	std::unique_ptr<unsigned char[]> cso_data{ std::make_unique<unsigned char[]>(cso_sz) };
	fread(cso_data.get(), cso_sz, 1, fp);
	fclose(fp);

	hr = device->CreatePixelShader(cso_data.get(), cso_sz, nullptr, &pixel_shader);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	
	}

}
Sprite::~Sprite()
{
	vertex_shader->Release();
	pixel_shader->Release();
	input_layout->Release();
	vertex_buffer->Release();
}
void Sprite::render(ID3D11DeviceContext* immediate_context,
	float dx, float dy, float dw, float dh
)
{
//スクリーンサイズの取得
	D3D11_VIEWPORT viewport{};
	UINT num_vewports{ 1 };
	immediate_context->RSGetViewports(&num_vewports, &viewport);

	// left-top 
	 float x0{ dx };
	  float y0{ dy };
	  // right-top
	  float x1{ dx + dw };
	  float y1{ dy };
	  // left-bottom
	  float x2{ dx };
	  float y2{ dy + dh };
	  // right-bottom
	  float x3{ dx + dw };
	  float y3{ dy + dh };


	  x0 = 2.0f * x0 / viewport.Width - 1.0f;
	  y0 = 1.0f - 2.0f * y0 / viewport.Height;
	  x1 = 2.0f * x1 / viewport.Width - 1.0f;
	  y1 = 1.0f - 2.0f * y1 / viewport.Height;
	  x2 = 2.0f * x2 / viewport.Width - 1.0f;
	  y2 = 1.0f - 2.0f * y2 / viewport.Height;
	  x3 = 2.0f * x3 / viewport.Width - 1.0f;
	  y3 = 1.0f - 2.0f * y3 / viewport.Height;


//頂点バッファのバインド
	UINT stride{ sizeof(vertex) };
	UINT offset{ 0 };
	immediate_context->IASetVertexBuffers(0, 1, &vertex_buffer, &stride, &offset);
	//プリミティブタイプののデータ順序のバインド
	immediate_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//入力レイアウトのバインド
	immediate_context->IASetInputLayout(input_layout);
	//シェーダーたちのバインド
	immediate_context->VSSetShader(vertex_shader, nullptr, 0);
	immediate_context->PSSetShader(pixel_shader, nullptr, 0);
	//プリミティブの描画
	immediate_context->Draw(4, 0);
}

