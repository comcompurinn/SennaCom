#include"Sprite.h"
#include"misc.h"
#include<sstream>

Sprite::Sprite(ID3D11Device* device)
{
	struct vertex vertices[]  
	{
		{ { -0.5, +0.5, 0 }, { 1, 1, 1, 1 } },
		{ { +0.5, +0.5, 0 }, { 1, 0, 0, 1 } },
		{ { -0.5, -0.5, 0 }, { 0, 0, 1, 1 } },
		{ { +0.5, -0.5, 0 }, { 0, 1, 0, 1 } }
	};
	D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(vertices);
	buffer_desc.Usage = D3D11_USAGE_DEFAULT;
	buffer_desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	buffer_desc.CPUAccessFlags = 0;
	buffer_desc.MiscFlags = 0; 
	buffer_desc.StructureByteStride = 0;

}

