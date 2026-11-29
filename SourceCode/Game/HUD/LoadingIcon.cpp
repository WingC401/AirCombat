// ============================================================
// LoadingIcon.cpp
// LOADING_ICON クラスの実装
// ローディング画面の右下で回り続ける目印
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "LoadingIcon.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Texture.h"
#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void LOADING_ICON::Initialize()
{
	// ─── 中心が原点の四角形。描くときに回して、画面の右下へ動かす
	const float lHalf = LOADING_ICON_SIZE * 0.5f;

	VERTEX_3D lVertex[4];

	lVertex[0].position = XMFLOAT3(-lHalf, -lHalf, 0.0f);
	lVertex[0].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[0].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[0].texCoord = XMFLOAT2(0.0f, 0.0f);

	lVertex[1].position = XMFLOAT3(lHalf, -lHalf, 0.0f);
	lVertex[1].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[1].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[1].texCoord = XMFLOAT2(1.0f, 0.0f);

	lVertex[2].position = XMFLOAT3(-lHalf, lHalf, 0.0f);
	lVertex[2].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[2].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[2].texCoord = XMFLOAT2(0.0f, 1.0f);

	lVertex[3].position = XMFLOAT3(lHalf, lHalf, 0.0f);
	lVertex[3].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[3].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[3].texCoord = XMFLOAT2(1.0f, 1.0f);

	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DEFAULT;
	lBd.ByteWidth = sizeof(VERTEX_3D) * 4;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA lSd{};
	lSd.pSysMem = lVertex;

	RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);

	// ─── テクスチャ読み込み
	m_pTexture = TEXTURE::Load("Asset\\Texture\\loading.png");

	CreateShader();

	m_angle = 0.0f;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void LOADING_ICON::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void LOADING_ICON::Update()
{
	// ─── 時計回りに回し続ける
	m_angle = WrapAngleRad(m_angle + LOADING_ICON_SPEED * GAME_TIME::GetDeltaTime());
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void LOADING_ICON::Draw()
{
	if (m_pVertexBuffer == nullptr) return;

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定

	const float lCenterX = SCREEN_WIDTH - LOADING_ICON_MARGIN - LOADING_ICON_SIZE * 0.5f;
	const float lCenterY = SCREEN_HEIGHT - LOADING_ICON_MARGIN - LOADING_ICON_SIZE * 0.5f;

	XMMATRIX lWorld, lRot, lTrans;
	lRot = XMMatrixRotationZ(m_angle);
	lTrans = XMMatrixTranslation(lCenterX, lCenterY, 0.0f);
	lWorld = lRot * lTrans;

	RENDERER::SetWorldMatrix(lWorld);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── テクスチャ設定
	RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ─── ポリゴン描画
	RENDERER::GetDeviceContext()->Draw(4, 0);
}
