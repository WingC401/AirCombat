// ============================================================
// SceneManager.h
// SCENE_MANAGER クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "main.h"
#include "Framework\CoreClass\Scene.h"
#include <thread>
#include <atomic>

class GAME_INPUT;
class RENDERER;

class SCENE_MANAGER
{
private:
	static constexpr float LOADING_MIN_TIME = 1.0f; // ローディング画面を、最低でもこの時間は出しておく

	SCENE* m_pCurrentScene = nullptr;
	SCENE* m_pNextScene    = nullptr;

	// ─── ローディング
	SCENE* m_pLoadingScene = nullptr; // 読み込みが終わるのを待っている、次のシーン

	// ─── 次のシーンのリソースを読み込むスレッドと、それが終わったかどうか
	std::thread       m_loadingThread;
	std::atomic<bool> m_bLoadingFinished{ false };

	float m_loadingTimer = 0.0f; // ローディング画面を出してからの時間

	// ─── 読み込みが終わっていたら、ローディング画面から次のシーンへ切り替える
	void LoadingProcess();

	GAME_INPUT* m_pInput    = nullptr;
	RENDERER*   m_pRenderer = nullptr;

	// ─── ローディング画面のシーンを作る関数 (SetLoadingScene で登録する
	std::function<SCENE*()> m_createLoadingScene;

	// ─── 予約されているシーンへの切り替えを始める
	void ChangeSceneProcess();

public:
	void Initialize();
	void Finalize();
	void Update();
	void Draw();

	SCENE* GetScene() const { return m_pCurrentScene; }

	// ─── シーンを切り替えるあいだに出す、ローディング画面のシーンを決める
	template <typename T>
	void SetLoadingScene()
	{
		m_createLoadingScene = [this]() -> SCENE* { return new T(this, m_pInput); };
	}

	// ─── シーンの切り替えを予約する
	template <typename T>
	void ChangeScene()
	{
		// ─── すでに予約があれば解放する
		if (m_pNextScene != nullptr)
		{
			delete m_pNextScene;
		}
		m_pNextScene = new T(this, m_pInput);
	}
};
