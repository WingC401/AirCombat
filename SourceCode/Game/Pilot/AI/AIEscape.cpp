// ============================================================
// AIEscape.cpp
// AI_ESCAPE クラスの実装
// 移動ステート: ミサイルや近すぎる目標から離れる。
// 制作者：Chan WingChung
// ============================================================

#include "AIEscape.h"

#include "Framework\Time\GameTime.h"
#include "Game\Weapon\Missile.h"

// ------------------------------------------------------------
// Enter
// このステートに入ったときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void AI_ESCAPE::Enter()
{
	if (m_pPilot == nullptr) return;

	m_timer = m_pPilot->GetParam().breakTime;

	// ─── 逃げる向きは入ったときに決める
	m_sideSign  = RandomSign();
	m_climbSign = RandomSign();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void AI_ESCAPE::Update()
{
	if (m_pPilot == nullptr || m_pAircraft == nullptr) return;

	const AI_PARAM& lParam = m_pPilot->GetParam();
	const VECTOR3   lUp(0.0f, 1.0f, 0.0f);

	MISSILE* lMissile = m_pPilot->GetIncomingMissile();
	if (lMissile != nullptr)
	{
		// ─── ミサイルの進む向きの真横へ逃げる
		const VECTOR3 lSide      = NormalizeVec3(CrossVec3(lUp, lMissile->GetDirection()), m_pAircraft->GetRight());
		const VECTOR3 lEscapeDir = lSide * m_sideSign + lUp * (AI_ESCAPE_MISSILE_CLIMB * m_climbSign);

		m_pPilot->TryUseFlare(lMissile);
		m_pPilot->SteerTo(lEscapeDir, lParam.escapeThrottle);

		if (m_timer < AI_ESCAPE_MISSILE_TIME)
		{
			m_timer = AI_ESCAPE_MISSILE_TIME;
		}
	}
	else
	{
		// ─── 近すぎる目標から斜めに離れる
		VECTOR3 lEscapeDir = m_pAircraft->GetForward();

		GAME_OBJECT* lTarget = m_pPilot->GetTarget();
		if (lTarget != nullptr)
		{
			const VECTOR3 lAway = NormalizeVec3(m_pAircraft->GetPosition() - lTarget->GetPosition(), m_pAircraft->GetForward());
			const VECTOR3 lSide = NormalizeVec3(CrossVec3(lUp, lAway), m_pAircraft->GetRight());
			lEscapeDir = lAway + lSide * (AI_ESCAPE_BREAK_SIDE * m_sideSign) + lUp * (AI_ESCAPE_BREAK_CLIMB * m_climbSign);
		}

		m_pPilot->SteerTo(lEscapeDir, lParam.escapeThrottle);
	}

	// ─── 時間が過ぎてミサイルもなければ追尾に戻る
	m_timer -= GAME_TIME::GetDeltaTime();
	if (m_timer <= 0.0f && lMissile == nullptr)
	{
		m_pPilot->ChangeChaseState();
	}
}
