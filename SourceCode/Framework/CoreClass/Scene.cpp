// ============================================================
// Scene.cpp
// SCENE クラスの実装
// シーンの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#include "Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "main.h"
#include "Framework\Manager\SceneManager.h"
#include "Framework\CoreClass\Manager.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Input\Input.h"
#include "Framework\CoreClass\GameObject.h"
#include "Framework\Graphics\PostProcess\PostProcess.h"


// ------------------------------------------------------------
// SCENE
// コンストラクタ。GAME_OBJECT を管理するマネージャを、最初に用意する
// 引数：pSceneManager - シーンマネージャ
//        pInput - 入力
// ------------------------------------------------------------
SCENE::SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput) : m_pSceneManager(pSceneManager), m_pInput(pInput)
{
	// ─── GAME_OBJECT を管理するマネージャは、どのシーンでも最初に用意する
	m_pGameObjectManager = new GAME_OBJECT_MANAGER(this, pSceneManager);
	m_pGameObjectManager->Initialize();
	m_managerList.push_back(m_pGameObjectManager);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void SCENE::Finalize()
{
	// ─── マネージャの終了処理。追加したときと逆の順に行う
	// (後から追加したマネージャほど、先に追加したものを参照しているため。
	//  GAME_OBJECT の解放は、最初に追加した GAME_OBJECT_MANAGER が最後に行う)
	for (auto lIt = m_managerList.rbegin(); lIt != m_managerList.rend(); ++lIt)
	{
		if (*lIt != nullptr) (*lIt)->Finalize();
	}

	// ─── マネージャの解放
	for (auto lManager : m_managerList)
	{
		delete lManager;
	}
	m_managerList.clear();
	m_pGameObjectManager = nullptr;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void SCENE::Update()
{
	// ─── マネージャの更新
	for (auto lManager : m_managerList)
	{
		if (lManager != nullptr) lManager->Update();
	}

	// ─── 全部の更新が終わった後の処理
	for (auto lManager : m_managerList)
	{
		if (lManager != nullptr) lManager->LateUpdate();
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void SCENE::Draw()
{
	if (m_pGameObjectManager == nullptr) return;

	// ─── 奥のものから描くように、フィールドのオブジェクトを、視点から遠い順に並べる
	GAME_OBJECT* lViewPoint = m_pGameObjectManager->GetViewPoint();
	if (lViewPoint != nullptr)
	{
		m_pGameObjectManager->SortByDistance(LAYER_FIELD, lViewPoint->GetPosition());
	}

	// ─── ポストプロセスの開始。
	// 追加した順に始めて、逆の順に終える
	std::vector<POST_PROCESS*> lPostProcessList = m_pGameObjectManager->GetGameObjects<POST_PROCESS>();
	for (POST_PROCESS* lPostProcess : lPostProcessList)
	{
		if (lPostProcess != nullptr) lPostProcess->BeginPostProcess();
	}

	// ─── レイヤーの順に、マネージャに描かせる。
	// GAME_OBJECT_MANAGER がそのレイヤーのオブジェクトを描き、続けて、そのレイヤーを担当するマネージャが描く
	for (int lLayer = 0; lLayer < LAYER_MAX; ++lLayer)
	{
		// ─── ポストプロセスのレイヤーは、下でまとめて合成する
		if (lLayer == LAYER_POST_PROCESS) continue;

		for (auto lManager : m_managerList)
		{
			if (lManager != nullptr) lManager->DrawLayer(lLayer);
		}
	}

	// ─── ポストプロセスの合成
	for (auto lIt = lPostProcessList.rbegin(); lIt != lPostProcessList.rend(); ++lIt)
	{
		if (*lIt != nullptr) (*lIt)->EndPostProcess();
	}
}

