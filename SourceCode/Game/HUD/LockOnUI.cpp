// ============================================================
// LockOnUI.cpp
// LOCK_ON_UI クラスの実装
// ロックオンと、敵のいる方向の表示。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "LockOnUI.h"

#include "Framework\Graphics\Renderer.h"
#include "Game\Enemy\EnemyManager.h"
#include "Game\System\WarningManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"
#include "Game\Player\Player.h"
#include "Game\Player\LockOnSystem.h"
#include "Game\Enemy\Enemy.h"

#include <string.h>

// ─── 表示の色
static const XMFLOAT3 LOCKON_LOCKED_COLOR = { 1.0f, 0.1f, 0.1f };
static const XMFLOAT3 LOCKON_COLOR = { 1.0f, 1.0f, 1.0f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_UI::Initialize()
{
	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(VERTEX_3D) * VERTEX_MAX;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pVertexBuffer);

	CreateShader();

	m_vertices.reserve(VERTEX_MAX);

	// ─── プレイヤーとロックオン、カメラ、敵
	if (m_pScene == nullptr) return;

	m_pCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	m_pEnemyManager = m_pScene->GetManager<ENEMY_MANAGER>();
	m_pPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
	if (m_pPlayer != nullptr)
	{
		m_pLockOnSystem = m_pPlayer->GetLockOnSystem();
	}
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_UI::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_UI::Update()
{
	// ─── ロックオンしていない敵の色
	m_normalColor = LOCKON_COLOR;
	m_normalColor = WARNING_MANAGER::ApplyColor(m_pScene, m_normalColor);
}

// ------------------------------------------------------------
// AddTriangle
// 形を頂点にして追加する
// 引数：a - 1 つ目の値
//        b - 2 つ目の値
//        c - 3 つ目の値
//        color - 色
// ------------------------------------------------------------
void LOCK_ON_UI::AddTriangle(const XMFLOAT2& a, const XMFLOAT2& b, const XMFLOAT2& c, const XMFLOAT4& color)
{
	// ─── 入りきらないぶんは描かない
	if (static_cast<int>(m_vertices.size()) + 6 > VERTEX_MAX) return;

	VERTEX_3D lVertex{};
	lVertex.normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
	lVertex.diffuse = color;
	lVertex.texCoord = XMFLOAT2(0.0f, 0.0f);

	// ─── カリングで消えないよう、表向きと裏向きの両方を入れる
	const XMFLOAT2 lOrder[6] = { a, b, c, a, c, b };
	for (const XMFLOAT2& lPosition : lOrder)
	{
		lVertex.position = XMFLOAT3(lPosition.x, lPosition.y, 0.0f);
		m_vertices.push_back(lVertex);
	}
}

// ------------------------------------------------------------
// AddLine
// from から to へ、太さ width の線
// 引数：from - 始点
//        to - 終点
//        width - 幅
//        color - 色
// ------------------------------------------------------------
void LOCK_ON_UI::AddLine(const XMFLOAT2& from, const XMFLOAT2& to, float width, const XMFLOAT4& color)
{
	const float lDx = to.x - from.x;
	const float lDy = to.y - from.y;
	const float lLength = sqrtf(lDx * lDx + lDy * lDy);
	if (lLength <= 0.0001f) return;

	// ─── 線に直角な向きへ、太さの半分ずつ広げた細長い四角形にする
	const float lNx = -lDy / lLength * (width * 0.5f);
	const float lNy = lDx / lLength * (width * 0.5f);

	const XMFLOAT2 lP0(from.x + lNx, from.y + lNy);
	const XMFLOAT2 lP1(to.x + lNx, to.y + lNy);
	const XMFLOAT2 lP2(to.x - lNx, to.y - lNy);
	const XMFLOAT2 lP3(from.x - lNx, from.y - lNy);

	AddTriangle(lP0, lP1, lP2, color);
	AddTriangle(lP0, lP2, lP3, color);
}

// ------------------------------------------------------------
// AddFrame
// center を中心にした、1 辺 size の四角い枠
// 引数：center - 中心の位置
//        size - 大きさ
//        width - 幅
//        color - 色
// ------------------------------------------------------------
void LOCK_ON_UI::AddFrame(const XMFLOAT2& center, float size, float width, const XMFLOAT4& color)
{
	const float lHalf = size * 0.5f;
	// ─── 角が欠けないよう、線を太さの半分だけ長く引く
	const float lExtend = width * 0.5f;

	const float lLeft = center.x - lHalf;
	const float lRight = center.x + lHalf;
	const float lTop = center.y - lHalf;
	const float lBottom = center.y + lHalf;

	AddLine(XMFLOAT2(lLeft - lExtend, lTop), XMFLOAT2(lRight + lExtend, lTop), width, color);
	AddLine(XMFLOAT2(lLeft - lExtend, lBottom), XMFLOAT2(lRight + lExtend, lBottom), width, color);
	AddLine(XMFLOAT2(lLeft, lTop - lExtend), XMFLOAT2(lLeft, lBottom + lExtend), width, color);
	AddLine(XMFLOAT2(lRight, lTop - lExtend), XMFLOAT2(lRight, lBottom + lExtend), width, color);
}

// ------------------------------------------------------------
// AddTicks
// 枠の各辺の中央から内側へ伸びる、短い目印
// 引数：center - 中心の位置
//        size - 大きさ
//        length - 長さ
//        width - 幅
//        color - 色
// ------------------------------------------------------------
void LOCK_ON_UI::AddTicks(const XMFLOAT2& center, float size, float length, float width, const XMFLOAT4& color)
{
	const float lHalf = size * 0.5f;

	AddLine(XMFLOAT2(center.x, center.y - lHalf), XMFLOAT2(center.x, center.y - lHalf + length), width, color);
	AddLine(XMFLOAT2(center.x, center.y + lHalf), XMFLOAT2(center.x, center.y + lHalf - length), width, color);
	AddLine(XMFLOAT2(center.x - lHalf, center.y), XMFLOAT2(center.x - lHalf + length, center.y), width, color);
	AddLine(XMFLOAT2(center.x + lHalf, center.y), XMFLOAT2(center.x + lHalf - length, center.y), width, color);
}

// ------------------------------------------------------------
// AddArrow
// position に、direction の向きを指す矢印
// 引数：position - 位置
//        direction - 向き
//        size - 大きさ
//        color - 色
// ------------------------------------------------------------
void LOCK_ON_UI::AddArrow(const XMFLOAT2& position, const XMFLOAT2& direction, float size, const XMFLOAT4& color)
{
	// ─── direction に直角な向き
	const XMFLOAT2 lSide(-direction.y, direction.x);

	// ─── 先端と、後ろの左右の角
	const XMFLOAT2 lTip(position.x + direction.x * size, position.y + direction.y * size);
	const XMFLOAT2 lBaseLeft(position.x + lSide.x * size * 0.5f, position.y + lSide.y * size * 0.5f);
	const XMFLOAT2 lBaseRight(position.x - lSide.x * size * 0.5f, position.y - lSide.y * size * 0.5f);

	AddTriangle(lTip, lBaseLeft, lBaseRight, color);
}

// ------------------------------------------------------------
// AddEnemyMark
// 敵 1 機ぶんの表示を追加する。
// isLocked: ロックオンしている敵か / isMissileReady: 今撃てばミサイルが追える状態か
// 引数：enemyPosition - 敵の位置
//        bLocked - ロックオンしている敵か
//        bMissileReady - ミサイルが追える状態か
//        view - ビュー行列
//        projection - プロジェクション行列
// ------------------------------------------------------------
void LOCK_ON_UI::AddEnemyMark(const VECTOR3& enemyPosition, bool bLocked, bool bMissileReady, const XMMATRIX& view, const XMMATRIX& projection)
{
	const float lAlpha = bLocked ? LOCKON_LOCKED_ALPHA : LOCKON_ALPHA;
	const XMFLOAT3& lBaseColor = bLocked ? LOCKON_LOCKED_COLOR : m_normalColor;
	const XMFLOAT4 lColor(lBaseColor.x, lBaseColor.y, lBaseColor.z, lAlpha);

	// ─── 敵の位置を、カメラから見た位置 → 画面に映す前の位置 の順に変換する
	const XMVECTOR lWorldPosition = XMVectorSet(enemyPosition.x, enemyPosition.y, enemyPosition.z, 1.0f);
	const XMVECTOR lViewPosition = XMVector4Transform(lWorldPosition, view);
	const XMVECTOR lClipPosition = XMVector4Transform(lViewPosition, projection);

	const float lClipW = XMVectorGetW(lClipPosition);

	// ─── カメラの前にいるなら、画面の中での位置を求める
	bool lIsOnScreen = false;
	float lScreenX = 0.0f;
	float lScreenY = 0.0f;
	if (lClipW > 0.0001f)
	{
		const float lNdcX = XMVectorGetX(lClipPosition) / lClipW;
		const float lNdcY = XMVectorGetY(lClipPosition) / lClipW;

		if (fabsf(lNdcX) <= 1.0f && fabsf(lNdcY) <= 1.0f)
		{
			lIsOnScreen = true;
			// ─── 画面のドットの位置に直す
			lScreenX = (lNdcX * 0.5f + 0.5f) * SCREEN_WIDTH;
			lScreenY = (1.0f - (lNdcY * 0.5f + 0.5f)) * SCREEN_HEIGHT;
		}
	}

	// ─── 画面の中: 敵に重ねて枠を出す
	if (lIsOnScreen)
	{
		const XMFLOAT2 lCenter(lScreenX, lScreenY);

		if (bLocked)
		{
			AddFrame(lCenter, LOCKON_FRAME_SIZE, LOCKON_LOCKED_LINE_WIDTH, lColor);

			// ─── ミサイルが追える状態のときだけ、内側の目印を出す
			if (bMissileReady)
			{
				AddTicks(lCenter, LOCKON_FRAME_SIZE, LOCKON_TICK_LENGTH, LOCKON_LINE_WIDTH, lColor);
			}
		}
		else
		{
			AddFrame(lCenter, LOCKON_FRAME_SIZE, LOCKON_LINE_WIDTH, lColor);
		}
		return;
	}

	// ─── 画面の外: カメラから見て敵がどちらにいるかを、画面上の向きにする
	float lDirectionX = XMVectorGetX(lViewPosition);
	float lDirectionY = -XMVectorGetY(lViewPosition);
	const float lLength = sqrtf(lDirectionX * lDirectionX + lDirectionY * lDirectionY);
	if (lLength > 0.0001f)
	{
		lDirectionX /= lLength;
		lDirectionY /= lLength;
	}
	else
	{
		// ─── 真後ろにいるときは、下を指す
		lDirectionX = 0.0f;
		lDirectionY = 1.0f;
	}

	// ─── 画面の中心からその向きへ進んで、画面の端より少し内側のだ円に当たった所に矢印を置く
	const float lRadiusX = SCREEN_WIDTH * 0.5f - LOCKON_ARROW_MARGIN;
	const float lRadiusY = SCREEN_HEIGHT * 0.5f - LOCKON_ARROW_MARGIN;
	const float lRateX = lDirectionX / lRadiusX;
	const float lRateY = lDirectionY / lRadiusY;
	const float lDistance = 1.0f / sqrtf(lRateX * lRateX + lRateY * lRateY);

	const XMFLOAT2 lPosition(SCREEN_WIDTH * 0.5f + lDirectionX * lDistance, SCREEN_HEIGHT * 0.5f + lDirectionY * lDistance);
	const float lSize = bLocked ? LOCKON_ARROW_SIZE * 1.4f : LOCKON_ARROW_SIZE;

	AddArrow(lPosition, XMFLOAT2(lDirectionX, lDirectionY), lSize, lColor);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_UI::Draw()
{
	if (m_pVertexBuffer == nullptr) return;

	if (m_pPlayer == nullptr || m_pLockOnSystem == nullptr) return;
	if (m_pCamera == nullptr || m_pEnemyManager == nullptr) return;

	// ─── 撃墜されているあいだは出さない
	if (m_pPlayer->IsDead()) return;

	// ─── 出撃中の敵 1 機ごとに、枠か矢印を作る
	m_vertices.clear();

	const XMMATRIX lView = m_pCamera->GetViewMatrix();
	const XMMATRIX lProjection = m_pCamera->GetProjectionMatrix();
	const ENEMY* lLockTarget = m_pLockOnSystem->GetTarget();
	const bool lIsMissileReady = (m_pLockOnSystem->GetMissileTarget() != nullptr);

	for (int lI = 0; lI < ENEMY_MANAGER::ENEMY_MAX; lI++)
	{
		ENEMY* lEnemy = m_pEnemyManager->GetEnemy(lI);
		if (lEnemy == nullptr) continue;
		if (!lEnemy->IsActive()) continue;

		AddEnemyMark(lEnemy->GetPosition(), lEnemy == lLockTarget, lIsMissileReady, lView, lProjection);
	}

	const int lVertexCount = static_cast<int>(m_vertices.size());
	if (lVertexCount == 0) return;

	// ─── 頂点バッファへ書き込む
	D3D11_MAPPED_SUBRESOURCE lMsr{};
	HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	if (FAILED(lHr) || lMsr.pData == nullptr) return;

	memcpy(lMsr.pData, m_vertices.data(), sizeof(VERTEX_3D) * lVertexCount);

	RENDERER::GetDeviceContext()->Unmap(m_pVertexBuffer, 0);

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定
	RENDERER::SetWorldMatrix(XMMatrixIdentity());

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
	lMaterial.textureEnable = false;
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// ─── 通常の合成で描く
	RENDERER::GetDeviceContext()->Draw(lVertexCount, 0);
}
