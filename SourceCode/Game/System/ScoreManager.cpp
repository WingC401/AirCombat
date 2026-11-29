// ============================================================
// ScoreManager.cpp
// SCORE_MANAGER クラスの実装
// ゲームのルールを管理する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "ScoreManager.h"

#include "Framework\Time\GameTime.h"
#include "Framework\Manager\SceneManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Game\Scenes\ResultScene.h"

int SCORE_MANAGER::m_lastScore = 0;

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void SCORE_MANAGER::Initialize()
{
	m_remainTime = GAME_TIME;
	m_surviveTime = 0.0f;
	m_killCount = 0;
	m_bPlayerDown = false;
	m_resultTimer = 0.0f;
	m_bFinished = false;
	m_bPaused = false;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void SCORE_MANAGER::Finalize()
{
	// ─── ゲームが終わるときに結果を残す
	m_lastScore = GetScore();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void SCORE_MANAGER::Update()
{
	if (m_bFinished) return;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── プレイヤーが撃墜された後は、少し待ってからリザルトへ
	if (m_bPlayerDown)
	{
		m_resultTimer -= lDeltaTime;
		if (m_resultTimer <= 0.0f)
		{
			Finish();
		}
		return;
	}

	// ─── 止めているあいだは、時間を進めない
	if (m_bPaused) return;

	// ─── 生き残った時間を増やして、残り時間を減らす
	m_surviveTime += lDeltaTime;
	m_remainTime -= lDeltaTime;
	if (m_remainTime > 0.0f) return;

	// ─── 時間切れ: 最後まで生き残った
	m_remainTime = 0.0f;
	m_surviveTime = GAME_TIME;
	Finish();
}

// ------------------------------------------------------------
// OnPlayerShotDown
// プレイヤーが撃墜されたときに呼ぶ
// 引数：なし
// ------------------------------------------------------------
void SCORE_MANAGER::OnPlayerShotDown()
{
	if (m_bPlayerDown || m_bFinished) return;

	m_bPlayerDown = true;
	m_resultTimer = RESULT_DELAY;
}

// ------------------------------------------------------------
// Finish
// ゲームを終えて、リザルトへ移る
// 引数：なし
// ------------------------------------------------------------
void SCORE_MANAGER::Finish()
{
	if (m_bFinished) return;
	m_bFinished = true;

	if (m_pCurrentScene == nullptr) return;

	SCENE_MANAGER* lSceneManager = m_pCurrentScene->GetSceneManager();
	if (lSceneManager != nullptr)
	{
		lSceneManager->ChangeScene<RESULT_SCENE>();
	}
}
