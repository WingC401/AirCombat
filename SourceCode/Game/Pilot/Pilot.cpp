// ============================================================
// Pilot.cpp
// PILOT クラスの実装
// 機体の操縦者の基底コンポーネント。
// 制作者：Chan WingChung
// ============================================================

#include "Pilot.h"

#include "Game\Aircraft\Aircraft.h"

// ------------------------------------------------------------
// PILOT
// 操縦する機体を覚えておく
// 引数：pOwner - 持ち主
// ------------------------------------------------------------
PILOT::PILOT(GAME_OBJECT* pOwner) : COMPONENT(pOwner)
{
	m_pAircraft = dynamic_cast<AIRCRAFT*>(pOwner);
}
