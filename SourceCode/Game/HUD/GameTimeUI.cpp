// ============================================================
// GameTimeUI.cpp
// GAME_TIME_UI クラスの実装
// ゲームの残り時間を、画面の右上に表示する
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "GameTimeUI.h"

#include "Game\System\ScoreManager.h"
#include "Game\System\WarningManager.h"

#include "Framework\CoreClass\Scene.h"

#include <math.h>

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void GAME_TIME_UI::Initialize()
{
	// ─── 全体の右端と上端が、画面の端から決まった距離になるように中心を決める
	const float lWidth = GAME_TIME_DIGIT_WIDTH * GAME_TIME_DIGIT_COUNT;
	const float lCenterX = SCREEN_WIDTH - GAME_TIME_MARGIN_RIGHT - lWidth * 0.5f;
	const float lCenterY = GAME_TIME_MARGIN_TOP + GAME_TIME_DIGIT_HEIGHT * 0.5f;

	NUMBER_2D::Initialize(lCenterX, lCenterY, GAME_TIME_DIGIT_WIDTH, GAME_TIME_DIGIT_HEIGHT, "Asset\\Texture\\number.png");

	SetMinDigitCount(GAME_TIME_DIGIT_COUNT);
	// ─── 加算合成で描く
	SetAdditive(true);
	SetValue(static_cast<int>(ceilf(SCORE_MANAGER::GAME_TIME)));
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void GAME_TIME_UI::Update()
{
	if (m_pScene == nullptr) return;

	// ─── 色
	XMFLOAT3 lColor(1.0f, 1.0f, 1.0f);
	lColor = WARNING_MANAGER::ApplyColor(m_pScene, lColor);
	SetColor(XMFLOAT4(lColor.x, lColor.y, lColor.z, GAME_TIME_ALPHA));
	SCORE_MANAGER* lScoreManager = m_pScene->GetManager<SCORE_MANAGER>();
	if (lScoreManager == nullptr) return;

	// ─── 残り秒数
	const int lCount = static_cast<int>(ceilf(lScoreManager->GetRemainTime()));

	// ─── 数字が変わったときだけ、表示を作り直す
	if (lCount != GetValue())
	{
		SetValue(lCount);
	}
}
