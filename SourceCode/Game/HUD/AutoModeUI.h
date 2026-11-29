// ============================================================
// AutoModeUI.h
// AUTO_MODE_UI クラスの宣言
// 自動モードのあいだ、画面の左下に表示する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\Image2D.h"

class PLAYER;

// ─── 自動モードの表示
class AUTO_MODE_UI : public IMAGE_2D
{
public:
	static constexpr float AUTO_MODE_ASPECT        = 136.0f / 512.0f; // 画像の縦横の比
	static constexpr float AUTO_MODE_MARGIN_LEFT   = 40.0f;           // 画面の左端からの距離
	static constexpr float AUTO_MODE_MARGIN_BOTTOM = 40.0f;           // 画面の下端からの距離

	// ─── 色、警報で赤くしない
	static constexpr float AUTO_MODE_RED   = 0.0f;
	static constexpr float AUTO_MODE_GREEN = 1.0f;
	static constexpr float AUTO_MODE_BLUE  = 1.0f;
	static constexpr float AUTO_MODE_ALPHA = 0.7f;

private:
	PLAYER* m_pPlayer = nullptr;

public:
	AUTO_MODE_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : IMAGE_2D(pSceneManager, pScene) {}

	void Initialize() override;
	void Update()     override;
};
