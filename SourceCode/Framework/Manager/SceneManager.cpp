// ============================================================
// SceneManager.cpp
// SCENE_MANAGER クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "SceneManager.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Graphics\Model.h"
#include "Framework\Input\Input.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::Initialize()
{
	GAME_TIME::Initialize();

	m_pInput = new GAME_INPUT();
	m_pInput->Initialize();

	m_pRenderer = new RENDERER();
	m_pRenderer->Initialize();

}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::Finalize()
{
	if (m_pInput != nullptr) m_pInput->Finalize();

	// ─── 読み込みの途中なら、終わるのを待ってから片付ける
	if (m_loadingThread.joinable())
	{
		m_loadingThread.join();
	}
	if (m_pLoadingScene)
	{
		// ─── 初期化前のシーンなので Finalize は不要
		delete m_pLoadingScene;
		m_pLoadingScene = nullptr;
	}

	if (m_pCurrentScene)
	{
		m_pCurrentScene->Finalize();
		delete m_pCurrentScene;
		m_pCurrentScene = nullptr;
	}

	if (m_pNextScene)
	{
		// ─── 初期化前のシーンなので Finalize は不要
		delete m_pNextScene;
		m_pNextScene = nullptr;
	}

	// ─── 使い回していたモデルを解放する
	MODEL::UnloadShared();

	if (m_pRenderer != nullptr) m_pRenderer->Finalize();

	delete m_pInput;
	m_pInput = nullptr;
	delete m_pRenderer;
	m_pRenderer = nullptr;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::Update()
{
	// ─── 経過時間を最初に更新する
	GAME_TIME::Update();

	if (m_pInput != nullptr) m_pInput->Update();

	// ─── 最初のシーンが始まる前は、まだシーンがない
	if (m_pCurrentScene != nullptr) m_pCurrentScene->Update();

	// ─── 更新が終わってからシーンを切り替える
	ChangeSceneProcess();

	// ─── ローディング中なら、読み込みが終わったかを見る
	LoadingProcess();
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::Draw()
{
	if (m_pRenderer == nullptr) return;

	m_pRenderer->Begin();

	if (m_pCurrentScene != nullptr) m_pCurrentScene->Draw();

	m_pRenderer->End();
}

// ------------------------------------------------------------
// ChangeSceneProcess
// 予約されているシーンへの切り替えを始める
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::ChangeSceneProcess()
{
	if (m_pNextScene == nullptr) return;

	// ─── ローディング中に出された予約は、今の読み込みが終わってから扱う
	if (m_pLoadingScene != nullptr) return;

	// ─── 現在のシーンを終了処理してから解放
	if (m_pCurrentScene)
	{
		m_pCurrentScene->Finalize();
		delete m_pCurrentScene;
	}

	// ─── 次のシーンは、読み込みが終わるまで待たせておく
	m_pLoadingScene = m_pNextScene;
	m_pNextScene = nullptr;
	m_pLoadingScene->SetRenderer(m_pRenderer);

	// ─── そのあいだはローディング画面を出す
	m_pCurrentScene = m_createLoadingScene ? m_createLoadingScene() : nullptr;
	if (m_pCurrentScene != nullptr)
	{
		m_pCurrentScene->SetRenderer(m_pRenderer);
		m_pCurrentScene->Initialize();
	}

	// ─── ローディング中は、マウスでの操作をやめる
	GAME_INPUT::SetMouseCapture(false);

	m_loadingTimer = 0.0f;
	m_bLoadingFinished = false;

	// ─── 次のシーンが使うリソースを、別スレッドで読み込む
	SCENE* lLoadingScene = m_pLoadingScene;
	m_loadingThread = std::thread([this, lLoadingScene]()
		{
			// ─── 画像の読み込みに必要な準備
			const HRESULT lHr = CoInitializeEx(nullptr, COINITBASE_MULTITHREADED);

			if (lLoadingScene != nullptr) lLoadingScene->Preload();

			if (SUCCEEDED(lHr))
			{
				CoUninitialize();
			}

			m_bLoadingFinished = true;
		});
}

// ------------------------------------------------------------
// LoadingProcess
// 読み込みが終わっていたら、ローディング画面から次のシーンへ切り替える
// 引数：なし
// ------------------------------------------------------------
void SCENE_MANAGER::LoadingProcess()
{
	if (m_pLoadingScene == nullptr) return;

	m_loadingTimer += GAME_TIME::GetDeltaTime();

	// ─── 読み込みが終わっていて、最低の表示時間も過ぎたら切り替える
	if (!m_bLoadingFinished) return;
	if (m_loadingTimer < LOADING_MIN_TIME) return;

	if (m_loadingThread.joinable())
	{
		m_loadingThread.join();
	}

	// ─── ローディング画面を片付ける
	if (m_pCurrentScene)
	{
		m_pCurrentScene->Finalize();
		delete m_pCurrentScene;
	}

	// ─── 次のシーンを始める
	m_pCurrentScene = m_pLoadingScene;
	m_pLoadingScene = nullptr;

	m_pCurrentScene->Initialize();

	// ─── マウスで操作するシーンなら、カーソルを隠して、ウィンドウの中央に固定する
	GAME_INPUT::SetMouseCapture(m_pCurrentScene->IsMouseCapture());
}
