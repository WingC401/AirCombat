// ============================================================
// GameTime.h
// GAME_TIME クラスの宣言
// フレーム間の経過時間を管理する
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include <chrono>

// ─── フレーム間の経過時間を管理する
class GAME_TIME
{
private:
	static constexpr float MAX_DELTA_TIME     = 0.05f;        // 1 フレームの経過時間の上限
	static constexpr float DEFAULT_DELTA_TIME = 1.0f / 60.0f; // 最初のフレームで使う経過時間

	static std::chrono::steady_clock::time_point m_prevTime;
	static float                                 m_deltaTime;
	static bool                                  m_bStarted;

public:
	static void Initialize();
	static void Update();

	// ─── 前のフレームからの経過時間
	static float GetDeltaTime() { return m_deltaTime; }
};
