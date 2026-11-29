// ============================================================
// Pilot.h
// PILOT クラスの宣言
// 機体の操縦者の基底コンポーネント。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Component.h"
#include "Game\Aircraft\FlightInput.h"

class AIRCRAFT;

// ─── 操縦者の基底コンポーネント
class PILOT : public COMPONENT
{
protected:
	AIRCRAFT*    m_pAircraft = nullptr; // 操縦する機体
	FLIGHT_INPUT m_input;               // このフレームの操縦入力

public:
	PILOT(GAME_OBJECT* pOwner);

	// ─── 操縦を任されたとき・外されたとき
	virtual void Enter() {}
	virtual void Exit()  {}

	AIRCRAFT*           GetAircraft() const { return m_pAircraft; }
	const FLIGHT_INPUT& GetInput() const    { return m_input; }
};
