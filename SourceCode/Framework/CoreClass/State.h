// ============================================================
// State.h
// STATE ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

class STATE_MACHINE;
class GAME_OBJECT;

class STATE
{
protected:
	GAME_OBJECT*   m_pStateOwner;
	STATE_MACHINE* m_pStateMachine;

public:
	STATE(GAME_OBJECT* pOwner, STATE_MACHINE* pMachine) : m_pStateOwner(pOwner), m_pStateMachine(pMachine) {}
	virtual ~STATE() {}

	virtual void Initialize() = 0;
	virtual void Enter()      = 0;
	virtual void Update()     = 0;
	virtual void Exit()       = 0;

};
