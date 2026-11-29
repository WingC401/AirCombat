// ============================================================
// PlayerManual.cpp
// PLAYER_MANUAL クラスの実装
// 手動操作のモードのステート。
// 制作者：Chan WingChung
// ============================================================

#include "PlayerManual.h"

#include "Framework\Input\Input.h"

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void PLAYER_MANUAL::Update()
{
	if (m_pPlayer == nullptr) return;

	if (GAME_INPUT::GetKeyTrigger(KEY_AUTO_MODE))
	{
		m_pPlayer->SetAutoMode(true);
	}
}
