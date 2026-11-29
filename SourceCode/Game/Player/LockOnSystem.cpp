// ============================================================
// LockOnSystem.cpp
// LOCK_ON_SYSTEM クラスの実装
// ロックオンする敵を決めるコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "LockOnSystem.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"
#include "Game\Enemy\Enemy.h"
#include "Game\Enemy\EnemyManager.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_SYSTEM::Initialize()
{
	if (m_pOwnerObject == nullptr) return;

	m_pScene = m_pOwnerObject->GetScene();
	m_pCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
}

// ------------------------------------------------------------
// IsOnScreen
// pEnemy が出撃中で、画面に映っているか
// 引数：pEnemy - 敵
//        centerDistance - 画面の中央からの距離の 2 乗の受け取り先
// ------------------------------------------------------------
bool LOCK_ON_SYSTEM::IsOnScreen(const ENEMY* pEnemy, float& centerDistance) const
{
	if (pEnemy == nullptr) return false;
	if (!pEnemy->IsActive()) return false;
	if (m_pCamera == nullptr) return false;

	XMFLOAT2 lScreenPosition;
	if (!m_pCamera->GetScreenPosition(pEnemy->GetPosition(), lScreenPosition)) return false;

	centerDistance = lScreenPosition.x * lScreenPosition.x + lScreenPosition.y * lScreenPosition.y;
	return true;
}

// ------------------------------------------------------------
// CanHome
// pEnemy が出撃中で、ミサイルが追える距離と角度の中にいるか
// 引数：pEnemy - 敵
// ------------------------------------------------------------
bool LOCK_ON_SYSTEM::CanHome(const ENEMY* pEnemy) const
{
	if (pEnemy == nullptr) return false;
	if (!pEnemy->IsActive()) return false;
	if (m_pOwnerObject == nullptr) return false;

	return IsInCone(m_pOwnerObject->GetPosition(), m_pOwnerObject->GetForward(), pEnemy->GetPosition(), LOCK_ON_RANGE, LOCK_ON_ANGLE);
}

// ------------------------------------------------------------
// Update
// ロックオンする相手を決める
// 引数：なし
// ------------------------------------------------------------
void LOCK_ON_SYSTEM::Update()
{
	if (m_pScene == nullptr) return;

	// ─── 敵のマネージャはプレイヤーより後に追加されるので、最初に使うときに取得する
	if (m_pEnemyManager == nullptr)
	{
		m_pEnemyManager = m_pScene->GetManager<ENEMY_MANAGER>();
	}
	if (m_pEnemyManager == nullptr) return;

	// ─── 相手が撃墜されていたら外す
	if (m_pTarget != nullptr && !m_pTarget->IsActive())
	{
		m_pTarget = nullptr;
	}

	// ─── 自動モードでは、外から決められた相手のまま
	if (m_bForced) return;

	// ─── 今の相手が画面に映っているなら、そのまま
	float lDistance = 0.0f;
	if (IsOnScreen(m_pTarget, lDistance)) return;

	// ─── 映っていなければ、画面に映っている敵の中で、一番画面の中央に近い敵に移る
	ENEMY* lNearest = nullptr;
	float lNearestDistance = 0.0f;

	for (int lI = 0; lI < ENEMY_MANAGER::ENEMY_MAX; lI++)
	{
		ENEMY* lEnemy = m_pEnemyManager->GetEnemy(lI);
		if (!IsOnScreen(lEnemy, lDistance)) continue;

		if (lNearest == nullptr || lDistance < lNearestDistance)
		{
			lNearestDistance = lDistance;
			lNearest = lEnemy;
		}
	}

	// ─── 画面に敵が 1 機も映っていないときは、今の相手をそのまま残す
	if (lNearest != nullptr)
	{
		m_pTarget = lNearest;
	}
}

// ------------------------------------------------------------
// ChangeTarget
// ロックオンする相手を、画面に映っている別の敵に切り替える
// 引数：direction - 向き
// ------------------------------------------------------------
void LOCK_ON_SYSTEM::ChangeTarget(int direction)
{
	if (m_pEnemyManager == nullptr) return;

	// ─── 今の相手の次の番号から順に探して
	// 最初に見つかった「画面に映っている敵」に移る
	const int lEnemyCount = ENEMY_MANAGER::ENEMY_MAX;
	const int lStartIndex = (m_pTarget != nullptr) ? m_pTarget->GetEnemyIndex() : -1;
	const int lStep = (direction >= 0) ? 1 : -1;

	for (int lI = 1; lI < lEnemyCount + 1; lI++)
	{
		const int lIndex = (((lStartIndex + lStep * lI) % lEnemyCount) + lEnemyCount) % lEnemyCount;

		ENEMY* lEnemy = m_pEnemyManager->GetEnemy(lIndex);
		float lDistance = 0.0f;
		if (IsOnScreen(lEnemy, lDistance))
		{
			m_pTarget = lEnemy;
			return;
		}
	}
}
