// ============================================================
// PlayerManual.h
// PLAYER_MANUAL クラスの宣言
// 手動操作のモードのステート。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Player\PlayerState.h"

// ─── 手動操作のモード
class PLAYER_MANUAL : public PLAYER_STATE
{
private:
	static constexpr BYTE KEY_AUTO_MODE = 'P'; // 自動モードへ切り替えるキー

public:
	PLAYER_MANUAL(GAME_OBJECT* pOwner, STATE_MACHINE* pMachine) : PLAYER_STATE(pOwner, pMachine) {}

	void Initialize() override {}
	void Enter()      override {}
	void Update()     override;
	void Exit()       override {}
};
