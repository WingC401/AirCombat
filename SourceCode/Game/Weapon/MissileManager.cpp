// ============================================================
// MissileManager.cpp
// MISSILE_MANAGER クラスの実装
// ミサイルをまとめて生成し、使い回す。描画に使う円柱のメッシュもここで 1 つだけ持つ
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "MissileManager.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Manager\EffectManager.h"
#include "Game\Effect\Smoke.h"

#include "Framework\CoreClass\Scene.h"

#include "Game\Weapon\Missile.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void MISSILE_MANAGER::Initialize()
{
	CreateCylinderMesh();

	// ─── シェーダー読み込み
	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");

	if (m_pCurrentScene == nullptr) return;

	// ─── 煙
	m_pSmoke = EFFECT_MANAGER::Find<SMOKE>(m_pCurrentScene);

	// ─── 先にまとめて生成し、未使用の状態で待機させる
	CreatePool(MISSILE_MAX);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void MISSILE_MANAGER::Finalize()
{
	// ─── ミサイル本体はシーンが解放する
	ClearPool();

	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void MISSILE_MANAGER::Update()
{
}

// ------------------------------------------------------------
// CreateCylinderMesh
// 円柱のメッシュを作る
// 引数：なし
// ------------------------------------------------------------
void MISSILE_MANAGER::CreateCylinderMesh()
{
	// ─── 半径 1、長さ 1 の円柱。大きさは描画時のスケールで決める
	std::vector<VERTEX_3D> lVertices;
	lVertices.reserve(CYLINDER_DIVISION * 24);

	// ─── 三角形を 1 枚追加する。カリングで消えないよう、表向きと裏向きの両方を入れる
	auto lAddTriangle = [&lVertices](const XMFLOAT3& a, const XMFLOAT3& b, const XMFLOAT3& c, float brightness)
	{
		VERTEX_3D lVertex{};
		lVertex.normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
		lVertex.diffuse = XMFLOAT4(brightness, brightness, brightness, 1.0f);
		lVertex.texCoord = XMFLOAT2(0.0f, 0.0f);

		const XMFLOAT3 lOrder[6] = { a, b, c, a, c, b };
		for (const XMFLOAT3& lPosition : lOrder)
		{
			lVertex.position = lPosition;
			lVertices.push_back(lVertex);
		}
	};

	const XMFLOAT3 lBackCenter(0.0f, 0.0f, -0.5f);
	const XMFLOAT3 lFrontCenter(0.0f, 0.0f, 0.5f);

	for (int lI = 0; lI < CYLINDER_DIVISION; lI++)
	{
		const float lAngle0 = XM_2PI * lI / CYLINDER_DIVISION;
		const float lAngle1 = XM_2PI * (lI + 1) / CYLINDER_DIVISION;

		const XMFLOAT3 lBack0(cosf(lAngle0), sinf(lAngle0), -0.5f);
		const XMFLOAT3 lBack1(cosf(lAngle1), sinf(lAngle1), -0.5f);
		const XMFLOAT3 lFront0(cosf(lAngle0), sinf(lAngle0), 0.5f);
		const XMFLOAT3 lFront1(cosf(lAngle1), sinf(lAngle1), 0.5f);

		// ─── ライティングなしのシェーダーなので、上側を明るく・下側を暗くして立体に見せる
		const float lBrightness = 0.7f + 0.3f * sinf((lAngle0 + lAngle1) * 0.5f);

		// ─── 側面
		lAddTriangle(lBack0, lFront0, lFront1, lBrightness);
		lAddTriangle(lBack0, lFront1, lBack1, lBrightness);

		// ─── 後ろと前のふた
		lAddTriangle(lBackCenter, lBack0, lBack1, 0.45f);
		lAddTriangle(lFrontCenter, lFront0, lFront1, 0.9f);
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
}

// ------------------------------------------------------------
// Spawn
// ミサイルを発射する
// 引数：pOwner - 持ち主
//        pTarget - 目標
//        position - 位置
//        direction - 向き
//        damage - 与えるダメージ
// ------------------------------------------------------------
MISSILE* MISSILE_MANAGER::Spawn(GAME_OBJECT* pOwner, GAME_OBJECT* pTarget, const VECTOR3& position, const VECTOR3& direction, float damage)
{
	// ─── 未使用のミサイルを探す
	MISSILE* lMissile = FindFree();
	if (lMissile == nullptr) return nullptr;

	lMissile->Activate(this, pOwner, pTarget, position, direction, damage);
	return lMissile;
}

// ------------------------------------------------------------
// GetIncomingMissile
// target を追いかけているミサイルのうち、maxDistance 以内で一番近いもの
// 引数：pTarget - 目標
//        maxDistance - 探す距離の上限
// ------------------------------------------------------------
MISSILE* MISSILE_MANAGER::GetIncomingMissile(const GAME_OBJECT* pTarget, float maxDistance) const
{
	if (pTarget == nullptr) return nullptr;

	MISSILE* lNearest = nullptr;
	float lNearestDistance = maxDistance;

	const VECTOR3 lTargetPosition = pTarget->GetPosition();

	for (MISSILE* lMissile : m_poolList)
	{
		if (lMissile == nullptr) continue;
		if (!lMissile->IsHoming()) continue;
		if (lMissile->GetTarget() != pTarget) continue;

		const float lDistance = (lMissile->GetPosition() - lTargetPosition).Length();
		if (lDistance <= lNearestDistance)
		{
			lNearestDistance = lDistance;
			lNearest = lMissile;
		}
	}

	return lNearest;
}

// ------------------------------------------------------------
// GetHomingCount
// target を追いかけている最中のミサイルの数
// 引数：pTarget - 目標
// ------------------------------------------------------------
int MISSILE_MANAGER::GetHomingCount(const GAME_OBJECT* pTarget) const
{
	int lCount = 0;

	for (MISSILE* lMissile : m_poolList)
	{
		if (lMissile == nullptr) continue;
		if (!lMissile->IsHoming()) continue;

		if (lMissile->GetTarget() == pTarget) lCount++;
	}

	return lCount;
}

// ------------------------------------------------------------
// ChangeTarget
// from を追いかけているミサイルのうち、center から range 以内のものの目標を to に変える
// 引数：pFrom - 今の目標
//        pTo - 新しい目標
//        center - 中心の位置
//        range - 範囲
// ------------------------------------------------------------
void MISSILE_MANAGER::ChangeTarget(const GAME_OBJECT* pFrom, GAME_OBJECT* pTo, const VECTOR3& center, float range)
{
	for (MISSILE* lMissile : m_poolList)
	{
		if (lMissile == nullptr) continue;
		if (!lMissile->IsHoming()) continue;
		if (lMissile->GetTarget() != pFrom) continue;

		const float lDistance = (lMissile->GetPosition() - center).Length();
		if (lDistance <= range)
		{
			lMissile->SetTarget(pTo);
		}
	}
}

// ------------------------------------------------------------
// LoseTarget
// target を追いかけているミサイルの目標を外す
// 引数：pTarget - 目標
// ------------------------------------------------------------
void MISSILE_MANAGER::LoseTarget(const GAME_OBJECT* pTarget)
{
	for (MISSILE* lMissile : m_poolList)
	{
		if (lMissile == nullptr) continue;

		if (lMissile->GetTarget() == pTarget)
		{
			lMissile->SetTarget(nullptr);
		}
	}
}

// ------------------------------------------------------------
// DrawMesh
// 円柱メッシュを描画する
// 引数：なし
// ------------------------------------------------------------
void MISSILE_MANAGER::DrawMesh()
{
	if (m_pVertexBuffer == nullptr) return;

	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	RENDERER::GetDeviceContext()->Draw(m_vertexCount, 0);
}
