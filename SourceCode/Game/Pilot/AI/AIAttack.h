// ============================================================
// AIAttack.h
// AI_ATTACK クラスの宣言
// 攻撃ステート: 目標を捉え続けたらミサイルを撃つ。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Pilot\AI\AIState.h"

// ─── 攻撃ステート: 攻撃
class AI_ATTACK : public AI_STATE
{
private:
	float m_lockTimer = 0.0f; // 捉え続けた時間

public:
	AI_ATTACK(PILOT_AI* pPilot, STATE_MACHINE* pMachine) : AI_STATE(pPilot, pMachine) {}

	void Enter()  override;
	void Update() override;
};
