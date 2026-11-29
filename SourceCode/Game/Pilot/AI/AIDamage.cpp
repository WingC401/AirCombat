// ============================================================
// AIDamage.cpp
// AI_DAMAGE クラスの実装
// 攻撃ステート: 被弾して、少しのあいだ攻撃しない。
// 制作者：Chan WingChung
// ============================================================

#include "AIDamage.h"

#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// Enter
// このステートに入ったときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void AI_DAMAGE::Enter()
{
	if (m_pPilot == nullptr) return;

	m_timer = m_pPilot->GetParam().damageTime;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void AI_DAMAGE::Update()
{
	if (m_pPilot == nullptr) return;

	m_timer -= GAME_TIME::GetDeltaTime();
	if (m_timer <= 0.0f)
	{
		m_pPilot->ChangeSearchState();
	}
}
