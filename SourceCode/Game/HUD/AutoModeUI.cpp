// ============================================================
// AutoModeUI.cpp
// AUTO_MODE_UI クラスの実装
// 自動モードのあいだ、画面の左下に表示する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "AutoModeUI.h"

#include "Framework\Manager\GameObjectManager.h"
#include "Game\HUD\WeaponUI.h"
#include "Game\Player\Player.h"

// ------------------------------------------------------------
// Initialize
// 画像を読み込んで、左下に置く
// 引数：なし
// ------------------------------------------------------------
void AUTO_MODE_UI::Initialize()
{
	IMAGE_2D::Initialize("Asset\\Texture\\autoMode.png");

	// ─── 警告の画像と同じ大きさにする
	const float lWidth  = WEAPON_UI::GetRowWidth();
	const float lHeight = lWidth * AUTO_MODE_ASPECT;

	SetRect(AUTO_MODE_MARGIN_LEFT, SCREEN_HEIGHT - AUTO_MODE_MARGIN_BOTTOM - lHeight, lWidth, lHeight);
	SetColor(XMFLOAT4(AUTO_MODE_RED, AUTO_MODE_GREEN, AUTO_MODE_BLUE, AUTO_MODE_ALPHA));
	SetVisible(false);

	m_pPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
}

// ------------------------------------------------------------
// Update
// 自動モードのあいだだけ表示する
// 引数：なし
// ------------------------------------------------------------
void AUTO_MODE_UI::Update()
{
	if (m_pPlayer == nullptr)
	{
		m_pPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
	}

	SetVisible(m_pPlayer != nullptr && m_pPlayer->IsAutoMode());
}
