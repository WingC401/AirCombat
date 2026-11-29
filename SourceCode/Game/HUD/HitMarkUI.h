// ============================================================
// HitMarkUI.h
// HIT_MARK_UI クラスの宣言
// プレイヤーの攻撃が敵に当たったときに、一瞬だけ出す「HIT」の表示。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\Image2D.h"

// ─── プレイヤーの攻撃が敵に当たったときに、一瞬だけ出す「HIT」の表示
class HIT_MARK_UI : public IMAGE_2D
{
public:
	// ─── 出ている時間と、そのうち最後に薄くなって消えるまでの時間
	static constexpr float HIT_MARK_TIME      = 0.5f;
	static constexpr float HIT_MARK_FADE_TIME = 0.15f;

	static constexpr float HIT_MARK_ALPHA = 0.7f; // 濃さ

	// ─── 画像の縦横の比と、下のアイコンとの間隔
	static constexpr float HIT_MARK_ASPECT = 140.0f / 524.0f;
	static constexpr float HIT_MARK_SPACE  = 10.0f;

private:
	float m_timer = 0.0f; // 消えるまでの残り時間

public:
	HIT_MARK_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : IMAGE_2D(pSceneManager, pScene) {}

	void Initialize() override;
	void Update()     override;

	// ─── 表示する
	void Show() { m_timer = HIT_MARK_TIME; }

	// ─── 表示する場所の高さと、上端の位置
	static float GetHeight();
	static float GetTop();
};
