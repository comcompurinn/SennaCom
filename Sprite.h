#include<d3d11.h>
#include<DirectXMath.h>

//スプライトクラス作成
	
class Sprite
{
public:
	ID3D11VertexShader* vertex_shader;
	ID3D11PixelShader* pixel_shader;
	ID3D11InputLayout* input_layout;
	ID3D11Buffer* vertex_buffer;
	//メンバ関数定義
	void render(ID3D11DeviceContext* immediate_context);
	//コンストラクタデストラクタ
	Sprite(ID3D11Device* device);
	~Sprite();
	struct vertex
	{
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT4 color;
	};

};
//メンバ変数定義

