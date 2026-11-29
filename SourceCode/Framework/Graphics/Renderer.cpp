// ============================================================
// Renderer.cpp
// RENDERER クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Renderer.h"
#include <io.h>

D3D_FEATURE_LEVEL       RENDERER::m_featureLevel = D3D_FEATURE_LEVEL_11_0;

ID3D11Device*           RENDERER::m_pDevice{};
ID3D11DeviceContext*    RENDERER::m_pDeviceContext{};
IDXGISwapChain*         RENDERER::m_pSwapChain{};
ID3D11RenderTargetView* RENDERER::m_pRenderTargetView{};
ID3D11DepthStencilView* RENDERER::m_pDepthStencilView{};

ID3D11Buffer*			RENDERER::m_pWorldBuffer{};
ID3D11Buffer*			RENDERER::m_pViewBuffer{};
ID3D11Buffer*			RENDERER::m_pProjectionBuffer{};
ID3D11Buffer*			RENDERER::m_pMaterialBuffer{};
ID3D11Buffer*			RENDERER::m_pLightBuffer{};

ID3D11DepthStencilState* RENDERER::m_pDepthStateEnable{};
ID3D11DepthStencilState* RENDERER::m_pDepthStateDisable{};

ID3D11BlendState*		RENDERER::m_pBlendState{};
ID3D11BlendState*		RENDERER::m_pBlendStateAdd{};

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void RENDERER::Initialize()
{
	HRESULT lHr = S_OK;

	// ─── デバイス、スワップチェーン作成
	DXGI_SWAP_CHAIN_DESC lSwapChainDesc{};
	lSwapChainDesc.BufferCount = 1;
	lSwapChainDesc.BufferDesc.Width = SCREEN_WIDTH;
	lSwapChainDesc.BufferDesc.Height = SCREEN_HEIGHT;
	lSwapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	lSwapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
	lSwapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	lSwapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	lSwapChainDesc.OutputWindow = GetWindow();
	lSwapChainDesc.SampleDesc.Count = 4;
	lSwapChainDesc.SampleDesc.Quality = 0;
	lSwapChainDesc.Windowed = TRUE;

	lHr = D3D11CreateDeviceAndSwapChain( NULL,
										D3D_DRIVER_TYPE_HARDWARE,
										NULL,
										0,
										NULL,
										0,
										D3D11_SDK_VERSION,
										&lSwapChainDesc,
										&m_pSwapChain,
										&m_pDevice,
										&m_featureLevel,
										&m_pDeviceContext );

	// ─── レンダーターゲットビュー作成
	ID3D11Texture2D* lRenderTarget{};
	m_pSwapChain->GetBuffer( 0, __uuidof( ID3D11Texture2D ), ( LPVOID* )&lRenderTarget );
	m_pDevice->CreateRenderTargetView( lRenderTarget, NULL, &m_pRenderTargetView );
	lRenderTarget->Release();

	// ─── デプスステンシルバッファ作成
	ID3D11Texture2D* lDepthStencile{};
	D3D11_TEXTURE2D_DESC lTextureDesc{};
	lTextureDesc.Width = lSwapChainDesc.BufferDesc.Width;
	lTextureDesc.Height = lSwapChainDesc.BufferDesc.Height;
	lTextureDesc.MipLevels = 1;
	lTextureDesc.ArraySize = 1;
	lTextureDesc.Format = DXGI_FORMAT_D16_UNORM;
	lTextureDesc.SampleDesc = lSwapChainDesc.SampleDesc;
	lTextureDesc.Usage = D3D11_USAGE_DEFAULT;
	lTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	lTextureDesc.CPUAccessFlags = 0;
	lTextureDesc.MiscFlags = 0;
	m_pDevice->CreateTexture2D(&lTextureDesc, NULL, &lDepthStencile);

	// ─── デプスステンシルビュー作成
	D3D11_DEPTH_STENCIL_VIEW_DESC lDepthStencilViewDesc{};
	lDepthStencilViewDesc.Format = lTextureDesc.Format;
	lDepthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
	lDepthStencilViewDesc.Flags = 0;
	m_pDevice->CreateDepthStencilView(lDepthStencile, &lDepthStencilViewDesc, &m_pDepthStencilView);
	lDepthStencile->Release();

	m_pDeviceContext->OMSetRenderTargets(1, &m_pRenderTargetView, m_pDepthStencilView);

	// ─── ビューポート設定
	D3D11_VIEWPORT lViewport;
	lViewport.Width = (FLOAT)SCREEN_WIDTH;
	lViewport.Height = (FLOAT)SCREEN_HEIGHT;
	lViewport.MinDepth = 0.0f;
	lViewport.MaxDepth = 1.0f;
	lViewport.TopLeftX = 0;
	lViewport.TopLeftY = 0;
	m_pDeviceContext->RSSetViewports( 1, &lViewport );

	// ─── ラスタライザステート設定
	D3D11_RASTERIZER_DESC lRasterizerDesc{};
	lRasterizerDesc.FillMode = D3D11_FILL_SOLID; 
	lRasterizerDesc.CullMode = D3D11_CULL_BACK; 
	lRasterizerDesc.DepthClipEnable = TRUE; 
	lRasterizerDesc.MultisampleEnable = FALSE; 

	ID3D11RasterizerState *lRs;
	m_pDevice->CreateRasterizerState( &lRasterizerDesc, &lRs );

	m_pDeviceContext->RSSetState( lRs );

	// ─── ブレンドステート設定
	D3D11_BLEND_DESC lBlendDesc{};
	lBlendDesc.AlphaToCoverageEnable = FALSE;
	lBlendDesc.IndependentBlendEnable = FALSE;
	lBlendDesc.RenderTarget[0].BlendEnable = TRUE;
	lBlendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	lBlendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	lBlendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	lBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	lBlendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	lBlendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	lBlendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	m_pDevice->CreateBlendState( &lBlendDesc, &m_pBlendState );

	// ─── 加算合成
	lBlendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	lBlendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	lBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ZERO;
	lBlendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
	m_pDevice->CreateBlendState( &lBlendDesc, &m_pBlendStateAdd );

	float lBlendFactor[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	m_pDeviceContext->OMSetBlendState(m_pBlendState, lBlendFactor, 0xffffffff );

	// ─── デプスステンシルステート設定
	D3D11_DEPTH_STENCIL_DESC lDepthStencilDesc{};
	lDepthStencilDesc.DepthEnable = TRUE;
	lDepthStencilDesc.DepthWriteMask	= D3D11_DEPTH_WRITE_MASK_ALL;
	lDepthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	lDepthStencilDesc.StencilEnable = FALSE;

	m_pDevice->CreateDepthStencilState( &lDepthStencilDesc, &m_pDepthStateEnable );//深度有効ステート

	lDepthStencilDesc.DepthWriteMask	= D3D11_DEPTH_WRITE_MASK_ZERO;
	m_pDevice->CreateDepthStencilState( &lDepthStencilDesc, &m_pDepthStateDisable );//深度無効ステート

	m_pDeviceContext->OMSetDepthStencilState( m_pDepthStateEnable, NULL );

	// ─── サンプラーステート設定
	D3D11_SAMPLER_DESC lSamplerDesc{};
	lSamplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
	lSamplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	lSamplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	lSamplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	lSamplerDesc.MaxAnisotropy = 4;
	lSamplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	ID3D11SamplerState* lSamplerState{};
	m_pDevice->CreateSamplerState( &lSamplerDesc, &lSamplerState );

	m_pDeviceContext->PSSetSamplers( 0, 1, &lSamplerState );

	// ─── 定数バッファ生成
	D3D11_BUFFER_DESC lBufferDesc{};
	lBufferDesc.ByteWidth = sizeof(XMFLOAT4X4);
	lBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	lBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	lBufferDesc.CPUAccessFlags = 0;
	lBufferDesc.MiscFlags = 0;
	lBufferDesc.StructureByteStride = sizeof(float);

	m_pDevice->CreateBuffer( &lBufferDesc, NULL, &m_pWorldBuffer );
	m_pDeviceContext->VSSetConstantBuffers( 0, 1, &m_pWorldBuffer);

	m_pDevice->CreateBuffer( &lBufferDesc, NULL, &m_pViewBuffer );
	m_pDeviceContext->VSSetConstantBuffers( 1, 1, &m_pViewBuffer );

	m_pDevice->CreateBuffer( &lBufferDesc, NULL, &m_pProjectionBuffer );
	m_pDeviceContext->VSSetConstantBuffers( 2, 1, &m_pProjectionBuffer );

	lBufferDesc.ByteWidth = sizeof(MATERIAL);

	m_pDevice->CreateBuffer( &lBufferDesc, NULL, &m_pMaterialBuffer );
	m_pDeviceContext->VSSetConstantBuffers( 3, 1, &m_pMaterialBuffer );
	m_pDeviceContext->PSSetConstantBuffers( 3, 1, &m_pMaterialBuffer );

	lBufferDesc.ByteWidth = sizeof(LIGHT);

	m_pDevice->CreateBuffer( &lBufferDesc, NULL, &m_pLightBuffer );
	m_pDeviceContext->VSSetConstantBuffers( 4, 1, &m_pLightBuffer );
	m_pDeviceContext->PSSetConstantBuffers( 4, 1, &m_pLightBuffer );

	// ─── ライト初期化
	LIGHT lLight{};
	lLight.enable = true;
	lLight.direction = XMFLOAT4(0.0f, -1.0f, 0.0f, 0.0f);
	lLight.ambient = XMFLOAT4(0.1f, 0.1f, 0.1f, 1.0f);
	lLight.diffuse = XMFLOAT4(1.5f, 1.5f, 1.5f, 1.0f);
	SetLight(lLight);

	// ─── マテリアル初期化
	MATERIAL lMaterial{};
	lMaterial.diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lMaterial.ambient = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	SetMaterial(lMaterial);

}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void RENDERER::Finalize()
{

	m_pWorldBuffer->Release();
	m_pViewBuffer->Release();
	m_pProjectionBuffer->Release();
	m_pLightBuffer->Release();
	m_pMaterialBuffer->Release();

	m_pDeviceContext->ClearState();
	m_pRenderTargetView->Release();
	m_pSwapChain->Release();
	m_pDeviceContext->Release();
	m_pDevice->Release();

}

// ------------------------------------------------------------
// Begin
// 描画を始める
// 引数：なし
// ------------------------------------------------------------
void RENDERER::Begin()
{
	float lClearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	m_pDeviceContext->ClearRenderTargetView( m_pRenderTargetView, lClearColor );
	m_pDeviceContext->ClearDepthStencilView( m_pDepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
}

// ------------------------------------------------------------
// End
// 描画を終える
// 引数：なし
// ------------------------------------------------------------
void RENDERER::End()
{
	m_pSwapChain->Present( 1, 0 );
}

// ------------------------------------------------------------
// SetDepthEnable
// 奥行きバッファへ書き込むかを切り替える
// 引数：bEnable - 有効にするか
// ------------------------------------------------------------
void RENDERER::SetDepthEnable( bool bEnable )
{
	if( bEnable )
		m_pDeviceContext->OMSetDepthStencilState( m_pDepthStateEnable, NULL );
	else
		m_pDeviceContext->OMSetDepthStencilState( m_pDepthStateDisable, NULL );

}

// ------------------------------------------------------------
// SetAddBlendEnable
// 加算合成に切り替える / 通常の合成に戻す
// 引数：bEnable - 有効にするか
// ------------------------------------------------------------
void RENDERER::SetAddBlendEnable(bool bEnable)
{
	float lBlendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

	if (bEnable)
		m_pDeviceContext->OMSetBlendState(m_pBlendStateAdd, lBlendFactor, 0xffffffff);
	else
		m_pDeviceContext->OMSetBlendState(m_pBlendState, lBlendFactor, 0xffffffff);

}

// ------------------------------------------------------------
// SetWorldViewProjection2D
// 2D 用の行列を設定する
// 引数：なし
// ------------------------------------------------------------
void RENDERER::SetWorldViewProjection2D()
{
	SetWorldMatrix(XMMatrixIdentity());
	SetViewMatrix(XMMatrixIdentity());

	XMMATRIX lProjection;
	lProjection = XMMatrixOrthographicOffCenterLH(0.0f, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 1.0f);
	SetProjectionMatrix(lProjection);
}

// ------------------------------------------------------------
// SetWorldMatrix
// ワールド行列をシェーダーへ渡す
// 引数：worldMatrix - ワールド行列
// ------------------------------------------------------------
void RENDERER::SetWorldMatrix(XMMATRIX worldMatrix)
{
	XMFLOAT4X4 lWorldf;
	XMStoreFloat4x4(&lWorldf, XMMatrixTranspose(worldMatrix));
	m_pDeviceContext->UpdateSubresource(m_pWorldBuffer, 0, NULL, &lWorldf, 0, 0);
}

// ------------------------------------------------------------
// SetViewMatrix
// ビュー行列をシェーダーへ渡す
// 引数：viewMatrix - ビュー行列
// ------------------------------------------------------------
void RENDERER::SetViewMatrix(XMMATRIX viewMatrix)
{
	XMFLOAT4X4 lViewf;
	XMStoreFloat4x4(&lViewf, XMMatrixTranspose(viewMatrix));
	m_pDeviceContext->UpdateSubresource(m_pViewBuffer, 0, NULL, &lViewf, 0, 0);
}

// ------------------------------------------------------------
// SetProjectionMatrix
// プロジェクション行列をシェーダーへ渡す
// 引数：projectionMatrix - プロジェクション行列
// ------------------------------------------------------------
void RENDERER::SetProjectionMatrix(XMMATRIX projectionMatrix)
{
	XMFLOAT4X4 lProjectionf;
	XMStoreFloat4x4(&lProjectionf, XMMatrixTranspose(projectionMatrix));
	m_pDeviceContext->UpdateSubresource(m_pProjectionBuffer, 0, NULL, &lProjectionf, 0, 0);

}

// ------------------------------------------------------------
// SetMaterial
// マテリアルをシェーダーへ渡す
// 引数：material - マテリアル
// ------------------------------------------------------------
void RENDERER::SetMaterial( MATERIAL material )
{
	m_pDeviceContext->UpdateSubresource( m_pMaterialBuffer, 0, NULL, &material, 0, 0 );
}

// ------------------------------------------------------------
// SetLight
// ライトをシェーダーへ渡す
// 引数：light - ライト
// ------------------------------------------------------------
void RENDERER::SetLight( LIGHT light )
{
	m_pDeviceContext->UpdateSubresource(m_pLightBuffer, 0, NULL, &light, 0, 0);
}

// ------------------------------------------------------------
// CreateVertexShader
// 頂点シェーダーと入力レイアウトを、ファイルから作る
// 引数：pVertexShader - 作った頂点シェーダーの受け取り先
//        pVertexLayout - 作った入力レイアウトの受け取り先
//        pFileName - ファイル名
// ------------------------------------------------------------
void RENDERER::CreateVertexShader( ID3D11VertexShader** pVertexShader, ID3D11InputLayout** pVertexLayout, const char* pFileName )
{

	FILE* lFile;
	long int lFsize;

	lFile = fopen(pFileName, "rb");
	assert(lFile);

	lFsize = _filelength(_fileno(lFile));
	unsigned char* lBuffer = new unsigned char[lFsize];
	fread(lBuffer, lFsize, 1, lFile);
	fclose(lFile);

	m_pDevice->CreateVertexShader(lBuffer, lFsize, NULL, pVertexShader);

	D3D11_INPUT_ELEMENT_DESC lLayout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 4 * 3, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 4 * 6, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 4 * 10, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	UINT lNumElements = ARRAYSIZE(lLayout);

	m_pDevice->CreateInputLayout(lLayout,
		lNumElements,
		lBuffer,
		lFsize,
		pVertexLayout);

	delete[] lBuffer;
}

// ------------------------------------------------------------
// CreateVertexShaderInstanced
// インスタンス描画用の頂点シェーダーを作る。
// 入力レイアウトは、通常の頂点 + インスタンスごとのワールド行列と色
// 引数：pVertexShader - 作った頂点シェーダーの受け取り先
//        pVertexLayout - 作った入力レイアウトの受け取り先
//        pFileName - ファイル名
// ------------------------------------------------------------
void RENDERER::CreateVertexShaderInstanced( ID3D11VertexShader** pVertexShader, ID3D11InputLayout** pVertexLayout, const char* pFileName )
{

	FILE* lFile;
	long int lFsize;

	lFile = fopen(pFileName, "rb");
	assert(lFile);

	lFsize = _filelength(_fileno(lFile));
	unsigned char* lBuffer = new unsigned char[lFsize];
	fread(lBuffer, lFsize, 1, lFile);
	fclose(lFile);

	m_pDevice->CreateVertexShader(lBuffer, lFsize, NULL, pVertexShader);

	// ─── スロット 0 は頂点ごと、スロット 1 はインスタンスごとのデータ
	D3D11_INPUT_ELEMENT_DESC lLayout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 0,      D3D11_INPUT_PER_VERTEX_DATA,   0 },
		{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 4 * 3,  D3D11_INPUT_PER_VERTEX_DATA,   0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 4 * 6,  D3D11_INPUT_PER_VERTEX_DATA,   0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       0, 4 * 10, D3D11_INPUT_PER_VERTEX_DATA,   0 },
		{ "I_WORLD",  0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 4 * 0,  D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "I_WORLD",  1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 4 * 4,  D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "I_WORLD",  2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 4 * 8,  D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "I_WORLD",  3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 4 * 12, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "I_COLOR",  0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 4 * 16, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
	};
	UINT lNumElements = ARRAYSIZE(lLayout);

	m_pDevice->CreateInputLayout(lLayout,
		lNumElements,
		lBuffer,
		lFsize,
		pVertexLayout);

	delete[] lBuffer;
}

// ------------------------------------------------------------
// CreatePixelShader
// ピクセルシェーダーを、ファイルから作る
// 引数：pPixelShader - 作ったピクセルシェーダーの受け取り先
//        pFileName - ファイル名
// ------------------------------------------------------------
void RENDERER::CreatePixelShader( ID3D11PixelShader** pPixelShader, const char* pFileName )
{
	FILE* lFile;
	long int lFsize;

	lFile = fopen(pFileName, "rb");
	assert(lFile);

	lFsize = _filelength(_fileno(lFile));
	unsigned char* lBuffer = new unsigned char[lFsize];
	fread(lBuffer, lFsize, 1, lFile);
	fclose(lFile);

	m_pDevice->CreatePixelShader(lBuffer, lFsize, NULL, pPixelShader);

	delete[] lBuffer;
}

// ------------------------------------------------------------
// DrawLine
// 線を描く
// 引数：from - 始点
//        to - 終点
//        color - 色
// ------------------------------------------------------------
void RENDERER::DrawLine(const XMFLOAT3& from, const XMFLOAT3& to, const XMFLOAT4& color)
{
	// ─── 頂点2つだけのライン
	VERTEX_3D lVertices[2]{};

	lVertices[0].position = from;
	lVertices[0].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);      // ラインなので使わない
	lVertices[0].diffuse = color;
	lVertices[0].texCoord = XMFLOAT2(0.0f, 0.0f);

	lVertices[1].position = to;
	lVertices[1].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertices[1].diffuse = color;
	lVertices[1].texCoord = XMFLOAT2(1.0f, 0.0f);

	// ─── 一時的な頂点バッファを作成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_IMMUTABLE;
	lBd.ByteWidth = sizeof(lVertices);
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = 0;
	lBd.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA lInitData{};
	lInitData.pSysMem = lVertices;

	ID3D11Buffer* lVertexBuffer = nullptr;
	HRESULT lHr = m_pDevice->CreateBuffer(&lBd, &lInitData, &lVertexBuffer);
	if (FAILED(lHr) || lVertexBuffer == nullptr)
	{
		return;
	}

	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	m_pDeviceContext->IASetVertexBuffers(0, 1, &lVertexBuffer, &lStride, &lOffset);
	m_pDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

	m_pDeviceContext->Draw(2, 0);

	lVertexBuffer->Release();

}

