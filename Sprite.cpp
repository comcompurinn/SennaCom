#include"Sprite.h"
#include"misc.h"
#include<sstream>

Sprite::Sprite(ID3D11Device* device)
{
	struct vertex
	{
		{ { -0.5, +0.5, 0 }, { 1, 1, 1, 1 } },
		{ { +0.5, +0.5, 0 }, { 1, 0, 0, 1 } },
		{ { -0.5, -0.5, 0 }, { 0, 0, 1, 1 } },
		{ { +0.5, -0.5, 0 }, { 0, 1, 0, 1 } }
	};
}

