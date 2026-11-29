// ============================================================
// Renderer.h
// RENDERER クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

struct VERTEX_3D
{
	XMFLOAT3 position;
	XMFLOAT3 normal;
	XMFLOAT4 diffuse;
	XMFLOAT2 texCoord;
};

struct MATERIAL
{
	XMFLOAT4 ambient;
	XMFLOAT4 diffuse;
	XMFLOAT4 specular;
	XMFLOAT4 emission;
	float    shininess;
	BOOL     textureEnable;
	float    dummy[2];
};

struct LIGHT
{
	BOOL     enable;
	BOOL     dummy[3];
	XMFLOAT4 direction;
	XMFLOAT4 diffuse;
	XMFLOAT4 ambient;
};

class RENDERER
{
private:

	static D3D_FEATURE_LEVEL m_featureLevel;

	static ID3D11Device*           m_pDevice;
	static ID3D11DeviceContext*    m_pDeviceContext;
	static IDXGISwapChain*         m_pSwapChain;
	static ID3D11RenderTargetView* m_pRenderTargetView;
	static ID3D11DepthStencilView* m_pDepthStencilView;

	static ID3D11Buffer* m_pWorldBuffer;
	static ID3D11Buffer* m_pViewBuffer;
	static ID3D11Buffer* m_pProjectionBuffer;
	static ID3D11Buffer* m_pMaterialBuffer;
	static ID3D11Buffer* m_pLightBuffer;

	static ID3D11DepthStencilState* m_pDepthStateEnable;
	static ID3D11DepthStencilState* m_pDepthStateDisable;

	static ID3D11BlendState* m_pBlendState;
	static ID3D11BlendState* m_pBlendStateAdd;

public:
	static void Initialize();
	static void Finalize();
	static void Begin();
	static void End();

	static void SetDepthEnable(bool bEnable);
	static void SetAddBlendEnable(bool bEnable);
	static void SetWorldViewProjection2D();
	static void SetWorldMatrix(XMMATRIX worldMatrix);
	static void SetViewMatrix(XMMATRIX viewMatrix);
	static void SetProjectionMatrix(XMMATRIX projectionMatrix);
	static void SetMaterial(MATERIAL material);
	static void SetLight(LIGHT light);

	static ID3D11Device*        GetDevice( void )        { return m_pDevice; }
	static ID3D11DeviceContext* GetDeviceContext( void ) { return m_pDeviceContext; }

	static void CreateVertexShader(ID3D11VertexShader** pVertexShader, ID3D11InputLayout** pVertexLayout, const char* pFileName);

	// ─── インスタンス描画用の頂点シェーダーを作る
	static void CreateVertexShaderInstanced(ID3D11VertexShader** pVertexShader, ID3D11InputLayout** pVertexLayout, const char* pFileName);
	static void CreatePixelShader(ID3D11PixelShader** pPixelShader, const char* pFileName);

	static void DrawLine(const XMFLOAT3& from, const XMFLOAT3& to, const XMFLOAT4& color);
};
