// ============================================================
// AIEscape.h
// AI_ESCAPE クラスの宣言
// 移動ステート: ミサイルや近すぎる目標から離れる。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Pilot\AI\AIState.h"

// ─── 移動ステート: 回避
class AI_ESCAPE : public AI_STATE
{
public:
	// ─── 逃げる向きに混ぜる上下と横の量
	static constexpr float AI_ESCAPE_MISSILE_CLIMB = 0.3f; // ミサイルから逃げるときの上下
	static constexpr float AI_ESCAPE_BREAK_SIDE    = 0.5f; // 目標から離れるときの横
	static constexpr float AI_ESCAPE_BREAK_CLIMB   = 0.2f; // 目標から離れるときの上下

	static constexpr float AI_ESCAPE_MISSILE_TIME = 1.0f; // ミサイルを振り切ってからも回避を続ける時間

private:
	float m_timer     = 0.0f; // 回避を続ける残り時間
	float m_sideSign  = 1.0f; // 逃げる左右の向き
	float m_climbSign = 1.0f; // 逃げる上下の向き

public:
	AI_ESCAPE(PILOT_AI* pPilot, STATE_MACHINE* pMachine) : AI_STATE(pPilot, pMachine) {}

	void Enter()  override;
	void Update() override;
};
