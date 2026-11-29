// ============================================================
// Explosion.cpp
// EXPLOSION クラスの実装
// 爆発。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Explosion.h"

#include "Framework\Graphics\Texture.h"
#include "Framework\Time\GameTime.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"

#include <stdlib.h>
#include <string.h>

// ─── 色
static const XMFLOAT3 EXPLOSION_COLOR_YELLOW = { 3.0f, 2.4f, 1.0f };
static const XMFLOAT3 EXPLOSION_COLOR_RED = { 2.5f, 0.8f, 0.2f };
static const XMFLOAT3 EXPLOSION_COLOR_DARK = { 0.8f, 0.15f, 0.05f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void EXPLOSION::Initialize()
{
	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(VERTEX_3D) * EXPLOSION_VERTEX * EXPLOSION_MAX;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pVertexBuffer);

	// ─── テクスチャ読み込み
	m_pTexture = TEXTURE::Load("Asset\\Texture\\explosion.png");

	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");

	m_vertices.reserve(EXPLOSION_VERTEX * EXPLOSION_MAX);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void EXPLOSION::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// Spawn
// position で爆発を起こす
// 引数：position - 位置
// ------------------------------------------------------------
void EXPLOSION::Spawn(const VECTOR3& position)
{
	EXPLOSION_PARTICLE& lExplosion = m_explosion[m_nextIndex];

	lExplosion.position = position;
	lExplosion.age = 0.0f;
	lExplosion.angle = RandomFloat(0.0f, XM_2PI);
	lExplosion.isActive = true;

	m_nextIndex = (m_nextIndex + 1) % EXPLOSION_MAX;
}

// ------------------------------------------------------------
// GetActiveCount
// 今出ている爆発の数
// 引数：なし
// ------------------------------------------------------------
int EXPLOSION::GetActiveCount() const
{
	int lCount = 0;

	for (int lI = 0; lI < EXPLOSION_MAX; lI++)
	{
		if (m_explosion[lI].isActive) lCount++;
	}

	return lCount;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void EXPLOSION::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	for (int lI = 0; lI < EXPLOSION_MAX; lI++)
	{
		EXPLOSION_PARTICLE& lExplosion = m_explosion[lI];
		if (!lExplosion.isActive) continue;

		// ─── 寿命
		lExplosion.age += lDeltaTime;
		if (lExplosion.age >= EXPLOSION_LIFE_TIME)
		{
			lExplosion.isActive = false;
		}
	}
}

// ------------------------------------------------------------
// BuildVertices
// 爆発の状態から、頂点を作る
// 引数：なし
// ------------------------------------------------------------
void EXPLOSION::BuildVertices()
{
	m_vertices.clear();

	if (m_pScene == nullptr) return;

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera == nullptr) return;

	// ─── カメラの右と上の向き。
	// この 2 つの向きに板を広げると、常にカメラの方を向く板になる
	const XMMATRIX lInvView = XMMatrixInverse(nullptr, lCamera->GetViewMatrix());
	XMFLOAT3 lCameraRight, lCameraUp;
	XMStoreFloat3(&lCameraRight, lInvView.r[0]);
	XMStoreFloat3(&lCameraUp, lInvView.r[1]);
	const VECTOR3 lRight(lCameraRight.x, lCameraRight.y, lCameraRight.z);
	const VECTOR3 lUp(lCameraUp.x, lCameraUp.y, lCameraUp.z);

	const int lFrameCount = EXPLOSION_FRAME_X * EXPLOSION_FRAME_Y;
	// ─── コマ 1 つぶんの、画像の中での幅と高さ
	const float lFrameU = EXPLOSION_FRAME_PIXEL / EXPLOSION_TEXTURE_SIZE;
	const float lFrameV = EXPLOSION_FRAME_PIXEL / EXPLOSION_TEXTURE_SIZE;

	for (int lI = 0; lI < EXPLOSION_MAX; lI++)
	{
		const EXPLOSION_PARTICLE& lExplosion = m_explosion[lI];
		if (!lExplosion.isActive) continue;

		// ─── 寿命に対する割合
		const float lRate = ClampFloat(lExplosion.age / EXPLOSION_LIFE_TIME, 0.0f, 1.0f);

		// ─── 今のコマと、その画像の中での範囲
		int lFrame = static_cast<int>(lRate * lFrameCount);
		if (lFrame >= lFrameCount) lFrame = lFrameCount - 1;

		const float lU0 = lFrameU * (lFrame % EXPLOSION_FRAME_X);
		const float lV0 = lFrameV * (lFrame / EXPLOSION_FRAME_X);
		const float lU1 = lU0 + lFrameU;
		const float lV1 = lV0 + lFrameV;

		// ─── 色: 明るい黄色から赤になり、そのあとは暗い赤になりながら薄くなって消える
		XMFLOAT4 lColor;
		if (lRate < EXPLOSION_RATE_RED)
		{
			const float lT = lRate / EXPLOSION_RATE_RED;
			lColor.x = LerpFloat(EXPLOSION_COLOR_YELLOW.x, EXPLOSION_COLOR_RED.x, lT);
			lColor.y = LerpFloat(EXPLOSION_COLOR_YELLOW.y, EXPLOSION_COLOR_RED.y, lT);
			lColor.z = LerpFloat(EXPLOSION_COLOR_YELLOW.z, EXPLOSION_COLOR_RED.z, lT);
			lColor.w = 1.0f;
		}
		else
		{
			const float lT = (lRate - EXPLOSION_RATE_RED) / (1.0f - EXPLOSION_RATE_RED);
			lColor.x = LerpFloat(EXPLOSION_COLOR_RED.x, EXPLOSION_COLOR_DARK.x, lT);
			lColor.y = LerpFloat(EXPLOSION_COLOR_RED.y, EXPLOSION_COLOR_DARK.y, lT);
			lColor.z = LerpFloat(EXPLOSION_COLOR_RED.z, EXPLOSION_COLOR_DARK.z, lT);
			lColor.w = 1.0f - lT;
		}

		// ─── 板の横と縦の向き
		const float lCosAngle = cosf(lExplosion.angle);
		const float lSinAngle = sinf(lExplosion.angle);
		const VECTOR3 lAxisX = (lRight * lCosAngle + lUp * lSinAngle) * EXPLOSION_SIZE;
		const VECTOR3 lAxisY = (lUp * lCosAngle - lRight * lSinAngle) * EXPLOSION_SIZE;

		// ─── 四隅の位置と、画像の中での位置
		const VECTOR3 lCorner[4] =
		{
			lExplosion.position - lAxisX + lAxisY,
			lExplosion.position + lAxisX + lAxisY,
			lExplosion.position - lAxisX - lAxisY,
			lExplosion.position + lAxisX - lAxisY,
		};
		const XMFLOAT2 lTexCoord[4] =
		{
			XMFLOAT2(lU0, lV0),
			XMFLOAT2(lU1, lV0),
			XMFLOAT2(lU0, lV1),
			XMFLOAT2(lU1, lV1),
		};

		// ─── 三角形 2 枚。カリングで消えないよう、表向きと裏向きの両方を入れる
		const int lOrder[EXPLOSION_VERTEX] = { 0, 1, 2, 1, 3, 2, 0, 2, 1, 1, 2, 3 };

		VERTEX_3D lVertex{};
		lVertex.normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
		lVertex.diffuse = lColor;

		for (int lK = 0; lK < EXPLOSION_VERTEX; lK++)
		{
			const VECTOR3& lPosition = lCorner[lOrder[lK]];
			lVertex.position = XMFLOAT3(lPosition.x, lPosition.y, lPosition.z);
			lVertex.texCoord = lTexCoord[lOrder[lK]];
			m_vertices.push_back(lVertex);
		}
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void EXPLOSION::Draw()
{
	if (m_pVertexBuffer == nullptr) return;

	BuildVertices();

	const int lVertexCount = static_cast<int>(m_vertices.size());
	if (lVertexCount == 0) return;

	// ─── 頂点バッファへ書き込む
	D3D11_MAPPED_SUBRESOURCE lMsr{};
	HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	if (FAILED(lHr) || lMsr.pData == nullptr) return;

	memcpy(lMsr.pData, m_vertices.data(), sizeof(VERTEX_3D) * lVertexCount);

	RENDERER::GetDeviceContext()->Unmap(m_pVertexBuffer, 0);

	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── マトリクス設定
	RENDERER::SetWorldMatrix(XMMatrixIdentity());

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
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// ─── 光って見えるよう加算合成で描く。板の透明な部分が後ろの物を隠さないよう、奥行きは書き込まない
	RENDERER::SetDepthEnable(false);
	RENDERER::SetAddBlendEnable(true);

	RENDERER::GetDeviceContext()->Draw(lVertexCount, 0);

	RENDERER::SetAddBlendEnable(false);
	RENDERER::SetDepthEnable(true);
}
