// ============================================================
// AISearch.h
// AI_SEARCH クラスの宣言
// 攻撃ステート: 目標を撃てる位置に捉えるのを待つ。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Pilot\AI\AIState.h"

// ─── 攻撃ステート: 索敵
class AI_SEARCH : public AI_STATE
{
public:
	AI_SEARCH(PILOT_AI* pPilot, STATE_MACHINE* pMachine) : AI_STATE(pPilot, pMachine) {}

	void Update() override;
};
