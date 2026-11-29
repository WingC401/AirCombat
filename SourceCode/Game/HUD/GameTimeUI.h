// ============================================================
// GameTimeUI.h
// GAME_TIME_UI クラスの宣言
// ゲームの残り時間を、画面の右上に表示する
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\Number2D.h"

// ─── ゲームの残り時間を、画面の右上に表示する
class GAME_TIME_UI : public NUMBER_2D
{
public:
	// ─── 数字 1 桁の大きさ
	static constexpr float GAME_TIME_DIGIT_WIDTH  = 40.0f;
	static constexpr float GAME_TIME_DIGIT_HEIGHT = 80.0f;

	static constexpr int GAME_TIME_DIGIT_COUNT = 3; // 表示する桁数

	// ─── 画面の右端・上端からの距離
	static constexpr float GAME_TIME_MARGIN_RIGHT = 40.0f;
	static constexpr float GAME_TIME_MARGIN_TOP   = 30.0f;

	static constexpr float GAME_TIME_ALPHA = 0.8f; // 濃さ

public:
	GAME_TIME_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : NUMBER_2D(pSceneManager, pScene) {}

	void Initialize() override;
	void Update()     override;
};
