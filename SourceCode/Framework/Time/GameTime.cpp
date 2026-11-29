// ============================================================
// GameTime.cpp
// GAME_TIME クラスの実装
// フレーム間の経過時間を管理する
// 制作者：Chan WingChung
// ============================================================

#include "GameTime.h"

std::chrono::steady_clock::time_point GAME_TIME::m_prevTime;
float GAME_TIME::m_deltaTime = GAME_TIME::DEFAULT_DELTA_TIME;
bool GAME_TIME::m_bStarted = false;

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void GAME_TIME::Initialize()
{
	m_deltaTime = DEFAULT_DELTA_TIME;
	m_bStarted = false;
}

// ------------------------------------------------------------
// Update
// 毎フレーム 1 回、最初に呼ぶ
// 引数：なし
// ------------------------------------------------------------
void GAME_TIME::Update()
{
	const std::chrono::steady_clock::time_point lNow = std::chrono::steady_clock::now();

	if (m_bStarted)
	{
		// ─── 前のフレームからの経過時間を秒で求める
		m_deltaTime = std::chrono::duration<float>(lNow - m_prevTime).count();

		if (m_deltaTime > MAX_DELTA_TIME)
		{
			m_deltaTime = MAX_DELTA_TIME;
		}
	}
	else
	{
		// ─── 最初のフレームは前の時刻がないので、既定値を使う
		m_deltaTime = DEFAULT_DELTA_TIME;
		m_bStarted = true;
	}

	m_prevTime = lNow;
}
