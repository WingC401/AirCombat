// ============================================================
// Image2D.cpp
// IMAGE_2D クラスの実装
// 画面に、画像 1 枚を表示する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Image2D.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Texture.h"

// ------------------------------------------------------------
// Initialize
// fileName: 表示する画像
// 引数：pFileName - ファイル名
// ------------------------------------------------------------
void IMAGE_2D::Initialize(const char* pFileName)
{
	// ─── 1 辺 1 の四角形。描くときに、位置と大きさに合わせて動かす
	VERTEX_3D lVertex[4];

	lVertex[0].position = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[0].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[0].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[0].texCoord = XMFLOAT2(0.0f, 0.0f);

	lVertex[1].position = XMFLOAT3(1.0f, 0.0f, 0.0f);
	lVertex[1].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[1].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[1].texCoord = XMFLOAT2(1.0f, 0.0f);

	lVertex[2].position = XMFLOAT3(0.0f, 1.0f, 0.0f);
	lVertex[2].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex[2].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[2].texCoord = XMFLOAT2(0.0f, 1.0f);

	lVertex[3].position = XMFLOAT3(1.0f, 1.0f, 0.0f);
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
	if (pFileName != nullptr)
	{
		m_pTexture = TEXTURE::Load(pFileName);
	}

	CreateShader();
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void IMAGE_2D::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void IMAGE_2D::Draw()
{
	if (!m_bVisible) return;
	if (m_pVertexBuffer == nullptr) return;
	if (m_width <= 0.0f || m_height <= 0.0f) return;

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定

	XMMATRIX lWorld, lScale, lTrans;
	lScale = XMMatrixScaling(m_width, m_height, 1.0f);
	lTrans = XMMatrixTranslation(m_x, m_y, 0.0f);
	lWorld = lScale * lTrans;

	RENDERER::SetWorldMatrix(lWorld);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = m_color;
	lMaterial.textureEnable = (m_pTexture != nullptr);
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── テクスチャ設定
	if (m_pTexture != nullptr)
	{
		RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);
	}

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ─── ポリゴン描画
	if (m_bAdditive) RENDERER::SetAddBlendEnable(true);

	RENDERER::GetDeviceContext()->Draw(4, 0);

	if (m_bAdditive) RENDERER::SetAddBlendEnable(false);
}
