// ============================================================
// FlightSystem.h
// FLIGHT_SYSTEM クラスの宣言
// 操縦入力で機体を動かすコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"
#include "Framework\CoreClass\Component.h"
#include "Game\Aircraft\FlightInput.h"
#include "Game\Aircraft\FlightParam.h"

// ─── 機体の飛行を動かすコンポーネント
class FLIGHT_SYSTEM : public COMPONENT
{
public:
	// ─── 速いほど曲がりにくくする倍率
	static constexpr float FLIGHT_TURN_SCALE_BASE   = 1.6f;
	static constexpr float FLIGHT_TURN_SCALE_OFFSET = 0.6f;
	static constexpr float FLIGHT_TURN_SCALE_MIN    = 0.5f;
	static constexpr float FLIGHT_TURN_SCALE_MAX    = 1.5f;

	static constexpr float FLIGHT_LEVEL_PITCH_ROLL = XMConvertToRadians(10.0f); // 機首を戻し始める傾き
	static constexpr float FLIGHT_GIMBAL_LIMIT     = 0.9999f;                   // 真上・真下とみなす値

private:
	FLIGHT_PARAM m_param;

	XMFLOAT4X4 m_aimMatrix{}; // 機首の向き

	// ─── 旋回の速さと見た目の傾き
	float m_yawRate   = 0.0f;
	float m_pitchRate = 0.0f;
	float m_bank      = 0.0f;

	float   m_idleTimer = 0.0f;                      // 操作していない時間
	float   m_moveSpeed = 0.0f;                      // 目標の速さ
	VECTOR3 m_velocity  = VECTOR3(0.0f, 0.0f, 0.0f); // 移動の慣性

	static VECTOR3 MatrixToRotation(const XMMATRIX& matrix);

public:
	FLIGHT_SYSTEM(GAME_OBJECT* pOwner) : COMPONENT(pOwner) {}

	void Initialize() override;

	void Update(const FLIGHT_INPUT& input);
	void Reset();

	// ─── 飛行性能
	void                SetParam(const FLIGHT_PARAM& param) { m_param = param; }
	const FLIGHT_PARAM& GetParam() const                    { return m_param; }

	float GetTurnRate(float throttle) const;

	// ─── 飛行の状態
	float GetMoveSpeed() const { return m_moveSpeed; }
	float GetYawRate() const   { return m_yawRate; }
	float GetPitchRate() const { return m_pitchRate; }

	// ─── 機首の向きの軸
	VECTOR3 GetAimRight() const   { return VECTOR3(m_aimMatrix._11, m_aimMatrix._12, m_aimMatrix._13); }
	VECTOR3 GetAimUp() const      { return VECTOR3(m_aimMatrix._21, m_aimMatrix._22, m_aimMatrix._23); }
	VECTOR3 GetAimForward() const { return VECTOR3(m_aimMatrix._31, m_aimMatrix._32, m_aimMatrix._33); }
};
