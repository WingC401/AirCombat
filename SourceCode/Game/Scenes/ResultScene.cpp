// ============================================================
// ResultScene.cpp
// RESULT_SCENE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "ResultScene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "SceneName.h"
#include "TitleScene.h"

#include "Framework\\Manager\\SceneManager.h"
#include "Framework\\Input\\Input.h"

#include "Framework\Graphics\Model.h"
#include "Framework\Graphics\Texture.h"

#include "Framework\UI\Image2D.h"
#include "Framework\UI\Number2D.h"
#include "Game\System\ScoreManager.h"

// ------------------------------------------------------------
// Preload
// このシーンが使うモデルとテクスチャを先に読み込む
// 引数：なし
// ------------------------------------------------------------
void RESULT_SCENE::Preload()
{
	// ─── テクスチャ
	TEXTURE::Load("Asset\\Texture\\result.jpg");
	TEXTURE::Load("Asset\\Texture\\number.png");
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void RESULT_SCENE::Initialize()
{
	if (m_pGameObjectManager == nullptr) return;

	m_sceneName = SCENE_NAME_RESULT;

	// ─── 背景
	IMAGE_2D* lBackground = m_pGameObjectManager->AddGameObject<IMAGE_2D>(LAYER_UI);
	lBackground->Initialize("Asset\\Texture\\result.jpg");
	lBackground->SetRect(0.0f, 0.0f, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT);

	// ─── 最後に遊んだゲームのスコア
	NUMBER_2D* lScore = m_pGameObjectManager->AddGameObject<NUMBER_2D>(LAYER_UI);
	lScore->Initialize(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, SCORE_DIGIT_WIDTH, SCORE_DIGIT_HEIGHT, "Asset\\Texture\\number.png");
	lScore->SetValue(SCORE_MANAGER::GetLastScore());
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void RESULT_SCENE::Update()
{
	// ─── シーンの切り替えの予約
	if (m_pSceneManager != nullptr && GAME_INPUT::GetKeyTrigger(VK_RETURN))
	{
		m_pSceneManager->ChangeScene<TITLE_SCENE>();
	}

	SCENE::Update();
}
