// ============================================================
// ReticleUI.cpp
// RETICLE_UI クラスの実装
// 画面の中央に出す照準。画像は使わず、細い円の枠を計算して描く
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "ReticleUI.h"

#include "Framework\Graphics\Renderer.h"
#include "Game\System\WarningManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"

#include <vector>

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void RETICLE_UI::Initialize()
{
	// ─── 中心が原点の、円の枠。外側の円と内側の円のあいだを、短い四角形でつないでいく
	const float lOuterRadius = RETICLE_SIZE * 0.5f;
	const float lInnerRadius = lOuterRadius - RETICLE_LINE_WIDTH;

	std::vector<VERTEX_3D> lVertices;
	lVertices.reserve(RETICLE_DIVISION * 12);

	// ─── 三角形を 1 枚追加する。カリングで消えないよう、表向きと裏向きの両方を入れる
	auto lAddTriangle = [&lVertices](const XMFLOAT3& a, const XMFLOAT3& b, const XMFLOAT3& c)
	{
		VERTEX_3D lVertex{};
		lVertex.normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
		lVertex.diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		lVertex.texCoord = XMFLOAT2(0.0f, 0.0f);

		const XMFLOAT3 lOrder[6] = { a, b, c, a, c, b };
		for (const XMFLOAT3& lPosition : lOrder)
		{
			lVertex.position = lPosition;
			lVertices.push_back(lVertex);
		}
	};

	for (int lI = 0; lI < RETICLE_DIVISION; lI++)
	{
		const float lAngle0 = XM_2PI * lI / RETICLE_DIVISION;
		const float lAngle1 = XM_2PI * (lI + 1) / RETICLE_DIVISION;

		const XMFLOAT3 lOuter0(cosf(lAngle0) * lOuterRadius, sinf(lAngle0) * lOuterRadius, 0.0f);
		const XMFLOAT3 lOuter1(cosf(lAngle1) * lOuterRadius, sinf(lAngle1) * lOuterRadius, 0.0f);
		const XMFLOAT3 lInner0(cosf(lAngle0) * lInnerRadius, sinf(lAngle0) * lInnerRadius, 0.0f);
		const XMFLOAT3 lInner1(cosf(lAngle1) * lInnerRadius, sinf(lAngle1) * lInnerRadius, 0.0f);

		lAddTriangle(lOuter0, lOuter1, lInner1);
		lAddTriangle(lOuter0, lInner1, lInner0);
	}

	m_vertexCount = static_cast<int>(lVertices.size());

	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DEFAULT;
	lBd.ByteWidth = static_cast<UINT>(sizeof(VERTEX_3D) * lVertices.size());
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA lSd{};
	lSd.pSysMem = lVertices.data();

	RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);

	CreateShader();
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void RETICLE_UI::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void RETICLE_UI::Update()
{
	// ─── 撃墜されているあいだは出さない
	PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
	m_bVisible = (lPlayer != nullptr && !lPlayer->IsDead());

	// ─── 色
	m_color = XMFLOAT3(1.0f, 1.0f, 1.0f);
	m_color = WARNING_MANAGER::ApplyColor(m_pScene, m_color);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void RETICLE_UI::Draw()
{
	if (!m_bVisible) return;
	if (m_pVertexBuffer == nullptr) return;

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定
	RENDERER::SetWorldMatrix(XMMatrixTranslation(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f));

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { m_color.x, m_color.y, m_color.z, RETICLE_ALPHA };
	lMaterial.textureEnable = false;
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// ─── 加算合成で描く
	RENDERER::SetAddBlendEnable(true);

	RENDERER::GetDeviceContext()->Draw(m_vertexCount, 0);

	RENDERER::SetAddBlendEnable(false);
}
