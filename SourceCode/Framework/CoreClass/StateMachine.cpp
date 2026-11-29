// ============================================================
// StateMachine.cpp
// STATE_MACHINE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "StateMachine.h"
#include "Framework\CoreClass\State.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void STATE_MACHINE::Initialize()
{

}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void STATE_MACHINE::Finalize()
{

}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void STATE_MACHINE::Update()
{
	if (m_pCurrentState)
	{
		m_pCurrentState->Update();
	}
}

// ------------------------------------------------------------
// ChangeState
// ステートを切り替える
// 引数：pState - 次のステート
// ------------------------------------------------------------
void STATE_MACHINE::ChangeState(STATE* pState)
{
	if (pState == nullptr) return;

	if (m_pCurrentState)
	{
		m_pCurrentState->Exit();
	}

	m_pCurrentState = pState;
	m_pCurrentState->Enter();
}