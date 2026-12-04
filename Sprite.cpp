#include"Sprite.h"
#include"misc.h"
#include<sstream>
#include <memory>  // unique_ptr、make_unique
#include <cstdio>  // FILE、freadなど
#include<WICTextureLoader.h>
Sprite::Sprite(ID3D11Device* device,const wchar_t* filename)
{
	struct vertex vertices[]  
	{
          { { -1.0, +1.0, 0 }, { 1, 1, 1, 1 }, { 0, 0 } },
          { { +1.0, +1.0, 0 }, { 1, 1, 1, 1 }, { 1, 0 } },
          { { -1.0, -1.0, 0 }, { 1, 1, 1, 1 }, { 0, 1 } },
          { { +1.0, -1.0, 0 }, { 1, 1, 1, 1 }, { 1, 1 } },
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
			 D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
			 { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0,
			 D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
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
	//画像ファイルのロードのため
	ID3D11Resource* resource{};
	hr = DirectX::CreateWICTextureFromFile(device, filename, &resource, &shader_resource_view);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	resource->Release();
	//テクスチャ情報取得
	{
		ID3D11Texture2D* texture2d{ };
		hr = resource->QueryInterface<ID3D11Texture2D>(&texture2d);
		_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
		texture2d->GetDesc(&texture2d_desc);
		texture2d->Release();
	}

}



Sprite::~Sprite()
{
	vertex_shader->Release();
	pixel_shader->Release();
	input_layout->Release();
	vertex_buffer->Release();
	if (shader_resource_view)
	{
		shader_resource_view->Release();
		shader_resource_view = nullptr;
	}
}

void Sprite::update_vertex_buffer(ID3D11DeviceContext* immediate_context, 
float dx, float dy, float dw,  float dh,
float r, float g, float b, float a, float angle,
	float sx, float sy, float sw, float sh
   )
{
	//	角度関数オブジェクト
	auto rotate = [](float& x, float& y, float cx, float cy, float angle)
		{
			x -= cx;
			y -= cy;
			float cos{ cosf(DirectX::XMConvertToRadians(angle)) };
			float sin{ sinf(DirectX::XMConvertToRadians(angle)) };
			float tx{ x }, ty{ y };
			x = cos * tx + -sin * ty;
			y = sin * tx + cos * ty;
			x += cx;
			y += cy;

		};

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
	//回転の中心を矩形の中心点にした場合
	float cx = dx + dw * 0.5f;
	float cy = dy + dh * 0.5f;
	rotate(x0, y0, cx, cy, angle);
	rotate(x1, y1, cx, cy, angle);
	rotate(x2, y2, cx, cy, angle);
	rotate(x3, y3, cx, cy, angle);
	
	//NDC座標系への変換
	x0 = 2.0f * x0 / viewport.Width - 1.0f;
	y0 = 1.0f - 2.0f * y0 / viewport.Height;
	x1 = 2.0f * x1 / viewport.Width - 1.0f;
	y1 = 1.0f - 2.0f * y1 / viewport.Height;
	x2 = 2.0f * x2 / viewport.Width - 1.0f;
	y2 = 1.0f - 2.0f * y2 / viewport.Height;
	x3 = 2.0f * x3 / viewport.Width - 1.0f;
	y3 = 1.0f - 2.0f * y3 / viewport.Height;


	//計算kじぇっかで頂点バッファオブジェクトの更新
	HRESULT hr{ S_OK };
	D3D11_MAPPED_SUBRESOURCE mapped_subresource{};
	hr = immediate_context->Map(Sprite::vertex_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped_subresource);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));

	vertex* vertices{ reinterpret_cast<vertex*>(mapped_subresource.pData) };
	if (vertices != nullptr)
	{
		vertices[0].position = { x0, y0 , 0 };
		vertices[1].position = { x1, y1 , 0 };
		vertices[2].position = { x2, y2 , 0 };
		vertices[3].position = { x3, y3 , 0 };


		vertices[0].color = vertices[1].color =
		vertices[2].color = vertices[3].color = { r, g, b, a };



		vertices[0].texcood = { 0, 0 };
		vertices[1].texcood = { 1, 0 };
		vertices[2].texcood = { 0, 1 };
		vertices[3].texcood = { 1, 1 };
	}
	
	immediate_context->Unmap(vertex_buffer, 0);
}
void Sprite::render(ID3D11DeviceContext* immediate_context,
	float dx, float dy, float dw, float dh, float r, float g, float b, float a,float angle
)
{
	update_vertex_buffer(immediate_context, dx, dy, dw, dh, r, g, b, a,angle, 0, 0, 0, 0);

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
	immediate_context->PSSetShaderResources(0, 1, &shader_resource_view);
	
	//プリミティブの描画
	immediate_context->Draw(4, 0);
}
//スプライトシート用オーバーライド
void Sprite::render(ID3D11DeviceContext* immediate_context,
	float dx, float dy, float dw, float dh, float r, float g, float b, float a, float angle,
	int sx, int sy, int sw, int sh
)
{
	update_vertex_buffer(immediate_context, dx, dy, dw, dh, r, g, b, a, angle, sx, sy, sw, sh);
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
	immediate_context->PSSetShaderResources(0, 1, &shader_resource_view);
	//スプライトシート用テクスチャ座標計算
	float u0 = static_cast<float>(sx) / texture2d_desc.Width;
	float v0 = static_cast<float>(sy) / texture2d_desc.Height;
	float u1 = static_cast<float>(sx + sw) / texture2d_desc.Width;
	float v1 = static_cast<float>(sy + sh) / texture2d_desc.Height;
	//頂点バッファの更新
	D3D11_MAPPED_SUBRESOURCE mapped_subresource{};
	HRESULT hr{ S_OK };
	hr = immediate_context->Map(Sprite::vertex_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped_subresource);
	_ASSERT_EXPR(SUCCEEDED(hr), hr_trace(hr));
	vertex* vertices{ reinterpret_cast<vertex*>(mapped_subresource.pData) };
	if (vertices != nullptr)
	{
		vertices[0].texcood = { u0 , v0 };
		vertices[1].texcood = { u1 , v0 };
		vertices[2].texcood = { u0 , v1 };
		vertices[3].texcood = { u1 , v1 };
	}
	immediate_context->Unmap(vertex_buffer, 0);
	//プリミティブの描画
	immediate_context->Draw(4, 0);

	}

