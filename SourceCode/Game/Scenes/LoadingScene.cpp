// ============================================================
// LoadingScene.cpp
// LOADING_SCENE クラスの実装
// シーンを切り替えるあいだに出す、ローディング画面。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "LoadingScene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "SceneName.h"

#include "Game\HUD\LoadingIcon.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void LOADING_SCENE::Initialize()
{
	if (m_pGameObjectManager == nullptr) return;

	m_sceneName = SCENE_NAME_LOADING;

	// ─── 右下で回る目印
	m_pGameObjectManager->AddGameObject<LOADING_ICON>(LAYER_UI);
}
