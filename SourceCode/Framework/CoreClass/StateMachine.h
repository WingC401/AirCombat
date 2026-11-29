// ============================================================
// StateMachine.h
// STATE_MACHINE ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once
#include "Framework\CoreClass\Component.h"
#include "Framework\Math\Vector3.h"

class STATE;

class STATE_MACHINE : public COMPONENT
{
private:
	STATE* m_pCurrentState = nullptr;

public:
	STATE_MACHINE(GAME_OBJECT* pOwner) : COMPONENT(pOwner) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	void ChangeState(STATE* pState);

};