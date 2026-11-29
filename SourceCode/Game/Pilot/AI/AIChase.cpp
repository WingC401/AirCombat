// ============================================================
// AIChase.cpp
// AI_CHASE クラスの実装
// 移動ステート: 目標の少し先を狙って追いかける。
// 制作者：Chan WingChung
// ============================================================

#include "AIChase.h"

#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// Enter
// このステートに入ったときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void AI_CHASE::Enter()
{
	m_pPrevTarget = nullptr;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void AI_CHASE::Update()
{
	if (m_pPilot == nullptr || m_pAircraft == nullptr) return;

	const AI_PARAM& lParam = m_pPilot->GetParam();

	// ─── 自分を追うミサイルが近ければ回避
	if (m_pPilot->GetIncomingMissile() != nullptr)
	{
		m_pPilot->ChangeEscapeState();
		return;
	}

	// ─── 目標がいなければ水平に直進
	GAME_OBJECT* lTarget = m_pPilot->GetTarget();
	if (lTarget == nullptr)
	{
		VECTOR3 lForward = m_pAircraft->GetForward();
		lForward.y = 0.0f;
		m_pPilot->SteerTo(lForward, lParam.moveThrottle);
		m_pPrevTarget = nullptr;
		return;
	}

	const VECTOR3 lMyPos    = m_pAircraft->GetPosition();
	const VECTOR3 lTarPos   = lTarget->GetPosition();
	const float   lDistance = (lTarPos - lMyPos).Length();

	// ─── 目標の速度
	const float lDeltaTime = GAME_TIME::GetDeltaTime();
	VECTOR3 lTarVelocity(0.0f, 0.0f, 0.0f);
	if (lTarget == m_pPrevTarget && lDeltaTime > MATH_EPSILON)
	{
		lTarVelocity = (lTarPos - m_prevTargetPos) * (1.0f / lDeltaTime);
	}
	m_pPrevTarget   = lTarget;
	m_prevTargetPos = lTarPos;

	// ─── 近づきすぎたら離れる
	if (lDistance < lParam.keepDistance)
	{
		m_pPilot->ChangeEscapeState();
		return;
	}

	// ─── 自分が届くまでに目標が進む先を狙う
	const float lSpeed    = m_pAircraft->GetMoveSpeed();
	const float lLeadTime = (lSpeed > MATH_EPSILON) ? ClampFloat(lDistance / lSpeed, 0.0f, lParam.leadTimeMax) : lParam.leadTimeMax;
	const VECTOR3 lLeadPos = lTarPos + lTarVelocity * lLeadTime;

	m_pPilot->SteerTo(lLeadPos - lMyPos, lParam.moveThrottle);
}
