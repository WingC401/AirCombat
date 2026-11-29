// ============================================================
// PilotManual.h
// PILOT_MANUAL クラスの宣言
// マウス・キーで操縦する操縦者。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"
#include "Game\Pilot\Pilot.h"

class PLAYER;

// ─── 手動の操縦者
class PILOT_MANUAL : public PILOT
{
private:
	// ─── キーの割り当て
	static constexpr BYTE KEY_GUN         = 'J';
	static constexpr BYTE KEY_MISSILE     = 'K';
	static constexpr BYTE KEY_FLARE       = 'L';
	static constexpr BYTE KEY_LOCK_CHANGE = 'Q';

	// ─── 向きの入力
	static constexpr float MOUSE_SENSITIVITY = XMConvertToRadians(0.1f);  // マウス 1 ドット分の角度
	static constexpr float KEY_TURN_RATE     = XMConvertToRadians(90.0f); // キーで曲がる速さ

	static constexpr float THROTTLE_SLOW = 0.5f; // 減速中のスロットル

	PLAYER* m_pPlayer = nullptr;

public:
	PILOT_MANUAL(GAME_OBJECT* pOwner);

	void Update() override;
};
