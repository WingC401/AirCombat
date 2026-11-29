// ============================================================
// GameObject.cpp
// GAME_OBJECT クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "GameObject.h"
#include "Framework\CoreClass\Component.h"
#include "Framework\CoreClass\State.h"

// ------------------------------------------------------------
// ~GAME_OBJECT
// 基底クラスのポインタで delete されるので仮想デストラクタにする
// 引数：なし
// ------------------------------------------------------------
GAME_OBJECT::~GAME_OBJECT()
{
	// ─── コンポーネントを終了処理してから解放
	for (COMPONENT* lComponent : m_componentsList)
	{
		lComponent->Finalize();
		delete lComponent;
	}
	m_componentsList.clear();

	for (COMPONENT* lComponent : m_pendingComponentsList)
	{
		delete lComponent;
	}
	m_pendingComponentsList.clear();

	// ─── ステートを解放
	for (STATE* lState : m_statesList)
	{
		delete lState;
	}
	m_statesList.clear();
}

// ------------------------------------------------------------
// ObjectDestroy
// 破棄の予約がされていれば、終了処理をして解放する
// 引数：なし
// ------------------------------------------------------------
bool GAME_OBJECT::ObjectDestroy()
{
	if (m_bDestroy) {
		Finalize();
		delete this;
		return true;
	}
	else {
		return false;
	}
}

// ------------------------------------------------------------
// GetRight
// 今の向きから見た、右の方向を返す
// 引数：なし
// ------------------------------------------------------------
VECTOR3 GAME_OBJECT::GetRight() const
{
	XMMATRIX lMatrix;
	lMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);

	VECTOR3 lRight;
	XMStoreFloat3((XMFLOAT3*)&lRight, lMatrix.r[0]);
	lRight.Normalize();

	return lRight;
}

// ------------------------------------------------------------
// GetForward
// 今の向きから見た、前の方向を返す
// 引数：なし
// ------------------------------------------------------------
VECTOR3 GAME_OBJECT::GetForward() const
{
	XMMATRIX lMatrix;
	lMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);

	VECTOR3 lForward;
	XMStoreFloat3((XMFLOAT3*)&lForward, lMatrix.r[2]);
	lForward.Normalize();

	return lForward;
}

// ------------------------------------------------------------
// GetUp
// 今の向きから見た、上の方向を返す
// 引数：なし
// ------------------------------------------------------------
VECTOR3 GAME_OBJECT::GetUp() const
{
	XMMATRIX lMatrix;
	lMatrix = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);

	VECTOR3 lUp;
	XMStoreFloat3((XMFLOAT3*)&lUp, lMatrix.r[1]);
	lUp.Normalize();

	return lUp;
}

// ------------------------------------------------------------
// GetDistanceToCamera
// position までの距離を返す
// 引数：position - 位置
// ------------------------------------------------------------
float GAME_OBJECT::GetDistanceToCamera(VECTOR3 position) const
{
	VECTOR3 lDirection = position - m_position;
	return lDirection.Length();
}

// ------------------------------------------------------------
// RegisterPendingComponents
// 予約コンポーネントをアタッチ
// 引数：なし
// ------------------------------------------------------------
void GAME_OBJECT::RegisterPendingComponents()
{
	// ─── 追加待ちのコンポーネントを登録
	for (auto lComponent : m_pendingComponentsList)
	{
		m_componentsList.push_back(lComponent);
	}

	// ─── コンポーネントをすべて初期化
	for (auto lComponent : m_pendingComponentsList)
	{
		lComponent->Initialize();
	}

	m_pendingComponentsList.clear();
}