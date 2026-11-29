// ============================================================
// AIDamage.h
// AI_DAMAGE クラスの宣言
// 攻撃ステート: 被弾して、少しのあいだ攻撃しない。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Pilot\AI\AIState.h"

// ─── 攻撃ステート: 被弾
class AI_DAMAGE : public AI_STATE
{
private:
	float m_timer = 0.0f; // 攻撃に戻るまでの残り時間

public:
	AI_DAMAGE(PILOT_AI* pPilot, STATE_MACHINE* pMachine) : AI_STATE(pPilot, pMachine) {}

	void Enter()  override;
	void Update() override;
};
