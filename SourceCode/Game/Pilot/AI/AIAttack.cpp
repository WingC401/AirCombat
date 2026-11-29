// ============================================================
// AIAttack.cpp
// AI_ATTACK クラスの実装
// 攻撃ステート: 目標を捉え続けたらミサイルを撃つ。
// 制作者：Chan WingChung
// ============================================================

#include "AIAttack.h"

#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// Enter
// このステートに入ったときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void AI_ATTACK::Enter()
{
	m_lockTimer = 0.0f;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void AI_ATTACK::Update()
{
	if (m_pPilot == nullptr) return;

	// ─── 正面から外れたら索敵に戻る
	if (!m_pPilot->CanAttackTarget())
	{
		m_pPilot->ChangeSearchState();
		return;
	}

	m_lockTimer += GAME_TIME::GetDeltaTime();

	// ─── 捉え続けて撃てる状態なら発射
	if (m_lockTimer >= m_pPilot->GetParam().lockTime && m_pPilot->IsMissileReady())
	{
		m_pPilot->FireMissile();
		m_pPilot->ChangeSearchState();
	}
}
