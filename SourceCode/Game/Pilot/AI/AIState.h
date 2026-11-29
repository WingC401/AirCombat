// ============================================================
// AIState.h
// AI_STATE クラスの宣言
// AI のステートの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\State.h"
#include "Game\Pilot\PilotAI.h"
#include "Game\Aircraft\Aircraft.h"

// ─── AI のステートの基底クラス
class AI_STATE : public STATE
{
protected:
	PILOT_AI* m_pPilot    = nullptr; // 持ち主の操縦者
	AIRCRAFT* m_pAircraft = nullptr; // 操縦している機体

public:
	AI_STATE(PILOT_AI* pPilot, STATE_MACHINE* pMachine)
		: STATE((pPilot != nullptr) ? pPilot->GetAircraft() : nullptr, pMachine)
	{
		m_pPilot    = pPilot;
		m_pAircraft = (pPilot != nullptr) ? pPilot->GetAircraft() : nullptr;
	}

	void Initialize() override {}
	void Enter()      override {}
	void Update()     override {}
	void Exit()       override {}
};
