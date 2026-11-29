// ============================================================
// PlayerState.h
// PLAYER_STATE クラスの宣言
// プレイヤーのステートの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\State.h"
#include "Game\Player\Player.h"

// ─── プレイヤーのステートの基底クラス
class PLAYER_STATE : public STATE
{
protected:
	PLAYER* m_pPlayer = nullptr;

public:
	PLAYER_STATE(GAME_OBJECT* pOwner, STATE_MACHINE* pMachine) : STATE(pOwner, pMachine)
	{
		m_pPlayer = static_cast<PLAYER*>(pOwner);
	}
};
