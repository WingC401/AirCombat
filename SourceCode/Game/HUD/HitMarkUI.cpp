// ============================================================
// HitMarkUI.cpp
// HIT_MARK_UI クラスの実装
// プレイヤーの攻撃が敵に当たったときに、一瞬だけ出す「HIT」の表示。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "HitMarkUI.h"

#include "Framework\Time\GameTime.h"

#include "Game\HUD\WeaponUI.h"

// ------------------------------------------------------------
// GetHeight
// 表示する場所の高さと、上端の位置
// 引数：なし
// ------------------------------------------------------------
float HIT_MARK_UI::GetHeight()
{
	// ─── 横幅を下のアイコンの並びに合わせて、高さは画像の比から決める
	return WEAPON_UI::GetRowWidth() * HIT_MARK_ASPECT;
}

// ------------------------------------------------------------
// GetTop
// 表示する場所の、上端の位置を返す
// 引数：なし
// ------------------------------------------------------------
float HIT_MARK_UI::GetTop()
{
	return WEAPON_UI::GetRowTop() - HIT_MARK_SPACE - GetHeight();
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void HIT_MARK_UI::Initialize()
{
	IMAGE_2D::Initialize("Asset\\Texture\\hit.png");

	// ─── ミサイルとフレアのアイコンのすぐ上に、同じ横幅で置く
	SetRect(WEAPON_UI::GetRowLeft(), GetTop(), WEAPON_UI::GetRowWidth(), GetHeight());

	// ─── 光って見えるよう、加算合成で描く
	SetAdditive(true);

	m_timer = 0.0f;
	SetVisible(false);
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void HIT_MARK_UI::Update()
{
	if (m_timer > 0.0f)
	{
		m_timer -= GAME_TIME::GetDeltaTime();
	}

	// ─── 出ていないあいだは隠す
	SetVisible(m_timer > 0.0f);
	if (m_timer <= 0.0f) return;

	// ─── 赤で出して、最後だけ薄くして消す
	const float lFadeRate = ClampFloat(m_timer / HIT_MARK_FADE_TIME, 0.0f, 1.0f);
	SetColor(XMFLOAT4(1.0f, 0.1f, 0.1f, HIT_MARK_ALPHA * lFadeRate));
}
