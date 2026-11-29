// ============================================================
// HealthBarUI.cpp
// HEALTH_BAR_UI クラスの実装
// プレイヤーの HP を、横長の四角形の長さで表示する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "HealthBarUI.h"

#include "Game\System\WarningManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"

#include "Game\HUD\WeaponUI.h"
#include "Game\HUD\HitMarkUI.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void HEALTH_BAR_UI::Initialize()
{
	// ─── 画像は使わず、色だけの四角形で描く
	IMAGE_2D::Initialize(nullptr);

	// ─── 加算合成で描く
	SetAdditive(true);

	m_healthRate = 1.0f;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void HEALTH_BAR_UI::Update()
{
	PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);

	// ─── 撃墜されているあいだは出さない
	SetVisible(lPlayer != nullptr && !lPlayer->IsDead());
	if (lPlayer == nullptr) return;

	// ─── 残っている HP の割合
	m_healthRate = ClampFloat(lPlayer->GetHealth() / static_cast<float>(lPlayer->PLAYER_HEALTH_MAX), 0.0f, 1.0f);

	// ─── 色
	m_barColor = XMFLOAT3(1.0f, 1.0f, 1.0f);
	m_barColor = WARNING_MANAGER::ApplyColor(m_pScene, m_barColor);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void HEALTH_BAR_UI::Draw()
{
	// ─── 「HIT」の表示のすぐ上に、アイコンの並びと同じ横幅で置く
	const float lX = WEAPON_UI::GetRowLeft();
	const float lY = HIT_MARK_UI::GetTop() - HEALTH_BAR_SPACE - HEALTH_BAR_HEIGHT;
	const float lWidth = WEAPON_UI::GetRowWidth();

	// ─── 下地
	SetRect(lX, lY, lWidth, HEALTH_BAR_HEIGHT);
	SetColor(XMFLOAT4(m_barColor.x, m_barColor.y, m_barColor.z, HEALTH_BAR_BACK_ALPHA));
	IMAGE_2D::Draw();

	// ─── 残っている分
	SetRect(lX, lY, lWidth * m_healthRate, HEALTH_BAR_HEIGHT);
	SetColor(XMFLOAT4(m_barColor.x, m_barColor.y, m_barColor.z, HEALTH_BAR_ALPHA));
	IMAGE_2D::Draw();
}
