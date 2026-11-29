// ============================================================
// ScoreManager.h
// SCORE_MANAGER クラスの宣言
// ゲームのルールを管理する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Manager.h"

// ─── ゲームのルールを管理する
class SCORE_MANAGER : public MANAGER
{
public:
	static constexpr float GAME_TIME = 300.0f; // 制限時間

	// ─── 1 秒生き残るごとに入る点と、敵を 1 機撃墜したときに入る点
	static constexpr int SURVIVE_SCORE = 10;
	static constexpr int KILL_SCORE    = 100;

	static constexpr float RESULT_DELAY = 2.0f; // プレイヤーが撃墜されてから、リザルトへ移るまでの時間

private:
	float m_remainTime = GAME_TIME;

	// ─── 生き残った時間
	float m_surviveTime = 0.0f;
	int   m_killCount   = 0;

	// ─── プレイヤーが撃墜されたかと、リザルトへ移るまでの残り時間
	bool  m_bPlayerDown = false;
	float m_resultTimer = 0.0f;

	bool m_bFinished = false; // リザルトへの切り替えを済ませたか
	bool m_bPaused   = false; // 時間とスコアを止めているか

	// ─── 最後に遊んだゲームの結果
	static int m_lastScore;

	// ─── ゲームを終えて、リザルトへ移る
	void Finish();

public:
	SCORE_MANAGER(SCENE* pScene) : MANAGER(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	void AddKill() { if (!m_bPaused) m_killCount++; }
	void OnPlayerShotDown();

	// ─── 自動モードのあいだは、時間とスコアを止める
	void SetPaused(bool bPaused) { m_bPaused = bPaused; }

	float GetRemainTime() const { return m_remainTime; }

	// ─── 生き残った秒数
	int GetSurviveTime() const { return static_cast<int>(m_surviveTime); }
	int GetScore() const       { return GetSurviveTime() * SURVIVE_SCORE + m_killCount * KILL_SCORE; }

	static int GetLastScore() { return m_lastScore; }
};
