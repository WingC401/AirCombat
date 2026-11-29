// ============================================================
// FlightSystem.cpp
// FLIGHT_SYSTEM クラスの実装
// 操縦入力で機体を動かすコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#include "FlightSystem.h"

#include "Framework\CoreClass\GameObject.h"
#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// MatrixToRotation
// 向きの行列から、機体の角度を求める
// 引数：matrix - 行列
// ------------------------------------------------------------
VECTOR3 FLIGHT_SYSTEM::MatrixToRotation(const XMMATRIX& matrix)
{
	XMFLOAT4X4 lM;
	XMStoreFloat4x4(&lM, matrix);

	VECTOR3 lRotation;

	// ─── 上下の角度
	const float lSinPitch = ClampFloat(-lM._32, -1.0f, 1.0f);
	lRotation.x = asinf(lSinPitch);

	if (fabsf(lSinPitch) < FLIGHT_GIMBAL_LIMIT)
	{
		lRotation.y = atan2f(lM._31, lM._33);
		lRotation.z = atan2f(lM._12, lM._22);
	}
	else
	{
		// ─── 真上・真下では傾きを 0 にする
		lRotation.y = atan2f(-lM._13, lM._11);
		lRotation.z = 0.0f;
	}

	return lRotation;
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void FLIGHT_SYSTEM::Initialize()
{
	Reset();
}

// ------------------------------------------------------------
// Reset
// 今の機体の向きから飛び始める状態に戻す
// 引数：なし
// ------------------------------------------------------------
void FLIGHT_SYSTEM::Reset()
{
	if (m_pOwnerObject == nullptr) return;

	// ─── 機首の向きと見た目の傾きを分ける
	const VECTOR3 lRot = m_pOwnerObject->GetRotation();
	XMStoreFloat4x4(&m_aimMatrix, XMMatrixRotationRollPitchYaw(lRot.x, lRot.y, 0.0f));
	m_bank = lRot.z;

	m_yawRate   = 0.0f;
	m_pitchRate = 0.0f;
	m_idleTimer = 0.0f;

	// ─── 基本の速さから始める
	m_moveSpeed = m_param.moveSpeed;
	m_velocity  = m_pOwnerObject->GetForward() * m_moveSpeed;
}

// ------------------------------------------------------------
// GetTurnRate
// スロットルに応じた旋回の速さの上限
// 引数：throttle - 基本の速さに掛ける倍率
// ------------------------------------------------------------
float FLIGHT_SYSTEM::GetTurnRate(float throttle) const
{
	const float lScale = FLIGHT_TURN_SCALE_BASE / (FLIGHT_TURN_SCALE_OFFSET + throttle);
	return m_param.turnRateMax * ClampFloat(lScale, FLIGHT_TURN_SCALE_MIN, FLIGHT_TURN_SCALE_MAX);
}

// ------------------------------------------------------------
// Update
// 操縦入力で、向き・速さ・位置を動かす
// 引数：input - 操縦入力
// ------------------------------------------------------------
void FLIGHT_SYSTEM::Update(const FLIGHT_INPUT& input)
{
	if (m_pOwnerObject == nullptr) return;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	m_moveSpeed = m_param.moveSpeed * input.throttle;

	// ─── 操縦桿の量を旋回の速さにする
	const float lTurnRate        = GetTurnRate(input.throttle);
	const float lYawInput        = ClampFloat(input.yaw,   -1.0f, 1.0f);
	const float lPitchInput      = ClampFloat(input.pitch, -1.0f, 1.0f);
	const float lYawRateTarget   = lYawInput   * lTurnRate;
	const float lPitchRateTarget = lPitchInput * lTurnRate;

	const bool lHasInput = (fabsf(lYawInput) > MATH_EPSILON) || (fabsf(lPitchInput) > MATH_EPSILON);

	m_yawRate   = LerpFloat(m_yawRate,   lYawRateTarget,   LerpRate(m_param.turnLerp, lDeltaTime));
	m_pitchRate = LerpFloat(m_pitchRate, lPitchRateTarget, LerpRate(m_param.turnLerp, lDeltaTime));

	// ─── 機首の向きを、機体から見た左右と上下に回す
	XMMATRIX lAim = XMLoadFloat4x4(&m_aimMatrix);
	lAim = XMMatrixRotationRollPitchYaw(m_pitchRate * lDeltaTime, m_yawRate * lDeltaTime, 0.0f) * lAim;

	// ─── 水平に戻る
	if (lHasInput)
	{
		m_idleTimer = 0.0f;
	}
	else
	{
		m_idleTimer += lDeltaTime;
	}

	const bool lIsIdle = (m_idleTimer >= m_param.autoLevelDelay);
	if (lIsIdle || input.bKeepLevel)
	{
		const VECTOR3 lAimRotation = MatrixToRotation(lAim);

		// ─── 傾きを戻す
		const float lRollMax  = m_param.autoLevelRollRate * lDeltaTime;
		const float lRollStep = ClampFloat(-lAimRotation.z, -lRollMax, lRollMax);
		lAim = XMMatrixRotationZ(lRollStep) * lAim;

		// ─── 機首を戻す
		if (lIsIdle && !input.bKeepLevel && fabsf(lAimRotation.z) < FLIGHT_LEVEL_PITCH_ROLL)
		{
			const float lPitchMax  = m_param.autoLevelPitchRate * lDeltaTime;
			const float lPitchStep = ClampFloat(-lAimRotation.x, -lPitchMax, lPitchMax);
			lAim = XMMatrixRotationX(lPitchStep) * lAim;
		}
	}

	// ─── 行列のゆがみを直す
	const XMVECTOR lForwardAxis = XMVector3Normalize(lAim.r[2]);
	const XMVECTOR lRightAxis   = XMVector3Normalize(XMVector3Cross(lAim.r[1], lForwardAxis));
	const XMVECTOR lUpAxis      = XMVector3Cross(lForwardAxis, lRightAxis);
	lAim.r[0] = XMVectorSetW(lRightAxis, 0.0f);
	lAim.r[1] = XMVectorSetW(lUpAxis, 0.0f);
	lAim.r[2] = XMVectorSetW(lForwardAxis, 0.0f);
	lAim.r[3] = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

	XMStoreFloat4x4(&m_aimMatrix, lAim);

	// ─── 見た目の傾き
	const float lBankTarget = ClampFloat(-(m_yawRate / m_param.turnRateMax) * m_param.bankAngle, -m_param.bankAngle, m_param.bankAngle);
	m_bank = LerpFloat(m_bank, lBankTarget, LerpRate(m_param.bankLerp, lDeltaTime));

	m_pOwnerObject->SetRotation(MatrixToRotation(XMMatrixRotationZ(m_bank) * lAim));

	// ─── 前進
	const VECTOR3 lVelocityTarget = m_pOwnerObject->GetForward() * m_moveSpeed;
	m_velocity = LerpVec3(m_velocity, lVelocityTarget, LerpRate(m_param.velocityLerp, lDeltaTime));

	m_pOwnerObject->SetPosition(m_pOwnerObject->GetPosition() + m_velocity * lDeltaTime);
}
