// ============================================================
// AIChase.h
// AI_CHASE クラスの宣言
// 移動ステート: 目標の少し先を狙って追いかける。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Pilot\AI\AIState.h"

// ─── 移動ステート: 追尾
class AI_CHASE : public AI_STATE
{
private:
	// ─── 目標の速度を求めるための、前のフレームの目標
	GAME_OBJECT* m_pPrevTarget   = nullptr;
	VECTOR3      m_prevTargetPos = VECTOR3(0.0f, 0.0f, 0.0f);

public:
	AI_CHASE(PILOT_AI* pPilot, STATE_MACHINE* pMachine) : AI_STATE(pPilot, pMachine) {}

	void Enter()  override;
	void Update() override;
};
