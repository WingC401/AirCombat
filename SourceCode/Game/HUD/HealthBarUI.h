// ============================================================
// HealthBarUI.h
// HEALTH_BAR_UI クラスの宣言
// プレイヤーの HP を、横長の四角形の長さで表示する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\Image2D.h"

// ─── プレイヤーの HP を、横長の四角形の長さで表示する
class HEALTH_BAR_UI : public IMAGE_2D
{
public:
	// ─── バーの高さと、下の「HIT」の表示との間隔
	static constexpr float HEALTH_BAR_HEIGHT = 14.0f;
	static constexpr float HEALTH_BAR_SPACE  = 10.0f;

	// ─── 濃さ
	static constexpr float HEALTH_BAR_ALPHA      = 0.8f;
	static constexpr float HEALTH_BAR_BACK_ALPHA = 0.2f;

private:
	// ─── 残っている HP の割合と、今の色
	float    m_healthRate = 1.0f;
	XMFLOAT3 m_barColor{ 1.0f, 1.0f, 1.0f };

public:
	HEALTH_BAR_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : IMAGE_2D(pSceneManager, pScene) {}

	void Initialize() override;
	void Update()     override;
	void Draw()       override;
};
