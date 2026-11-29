// ============================================================
// PilotManual.cpp
// PILOT_MANUAL クラスの実装
// マウス・キーで操縦する操縦者。
// 制作者：Chan WingChung
// ============================================================

#include "PilotManual.h"

#include "Framework\Input\Input.h"
#include "Framework\Time\GameTime.h"
#include "Game\Aircraft\FlightSystem.h"
#include "Game\Player\Player.h"
#include "Game\Player\LockOnSystem.h"
#include "Game\Enemy\Enemy.h"

// ------------------------------------------------------------
// PILOT_MANUAL
// 持ち主のプレイヤーを覚えておく
// 引数：pOwner - 持ち主
// ------------------------------------------------------------
PILOT_MANUAL::PILOT_MANUAL(GAME_OBJECT* pOwner) : PILOT(pOwner)
{
	m_pPlayer = dynamic_cast<PLAYER*>(pOwner);
}

// ------------------------------------------------------------
// Update
// マウス・キーから操縦入力を作る
// 引数：なし
// ------------------------------------------------------------
void PILOT_MANUAL::Update()
{
	m_input.Clear();

	if (m_pPlayer == nullptr) return;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── スロットル、Ctrl で加速・Shift で減速
	if (GAME_INPUT::GetKeyPress(VK_CONTROL))
	{
		m_input.throttle = m_pPlayer->BOOST_POWER;
	}
	if (GAME_INPUT::GetKeyPress(VK_SHIFT))
	{
		m_input.throttle = THROTTLE_SLOW;
	}

	// ─── このフレームに向きを変えたい角度
	float lYawAngle   = GAME_INPUT::GetMouseMoveX() * MOUSE_SENSITIVITY;
	float lPitchAngle = GAME_INPUT::GetMouseMoveY() * MOUSE_SENSITIVITY;

	if (GAME_INPUT::GetKeyPress('A')) lYawAngle   -= KEY_TURN_RATE * lDeltaTime;
	if (GAME_INPUT::GetKeyPress('D')) lYawAngle   += KEY_TURN_RATE * lDeltaTime;
	if (GAME_INPUT::GetKeyPress('W')) lPitchAngle -= KEY_TURN_RATE * lDeltaTime;
	if (GAME_INPUT::GetKeyPress('S')) lPitchAngle += KEY_TURN_RATE * lDeltaTime;

	// ─── 角度を操縦桿の量にする
	FLIGHT_SYSTEM* lFlightSystem = m_pPlayer->GetFlightSystem();
	if (lFlightSystem != nullptr)
	{
		const float lMaxStep = lFlightSystem->GetTurnRate(m_input.throttle) * lDeltaTime;
		if (lMaxStep > MATH_EPSILON)
		{
			m_input.yaw   = ClampFloat(lYawAngle   / lMaxStep, -1.0f, 1.0f);
			m_input.pitch = ClampFloat(lPitchAngle / lMaxStep, -1.0f, 1.0f);
		}
	}

	// ─── 武器
	m_input.bFireGun     = GAME_INPUT::GetKeyPress(VK_LBUTTON)   || GAME_INPUT::GetKeyPress(KEY_GUN);
	m_input.bFireMissile = GAME_INPUT::GetKeyTrigger(VK_RBUTTON) || GAME_INPUT::GetKeyTrigger(KEY_MISSILE);
	m_input.bUseFlare    = GAME_INPUT::GetKeyTrigger(VK_MBUTTON) || GAME_INPUT::GetKeyTrigger(KEY_FLARE);

	// ─── ロックオン
	LOCK_ON_SYSTEM* lLockOnSystem = m_pPlayer->GetLockOnSystem();
	if (lLockOnSystem == nullptr) return;

	m_input.pMissileTarget = lLockOnSystem->GetMissileTarget();

	// ─── ロックオンの切り替え、奥と Q で次・手前で前
	const int lWheel = GAME_INPUT::GetMouseWheel();
	if (lWheel > 0 || GAME_INPUT::GetKeyTrigger(KEY_LOCK_CHANGE))
	{
		lLockOnSystem->ChangeTarget(1);
	}
	else if (lWheel < 0)
	{
		lLockOnSystem->ChangeTarget(-1);
	}
}
