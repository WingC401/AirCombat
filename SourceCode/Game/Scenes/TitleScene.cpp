// ============================================================
// TitleScene.cpp
// TITLE_SCENE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "TitleScene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "SceneName.h"
#include "GameScene.h"

#include "Framework\\Manager\\SceneManager.h"
#include "Framework\\Input\\Input.h"

#include "Framework\Graphics\Model.h"
#include "Framework\Graphics\Texture.h"

#include "Framework\UI\Image2D.h"

#include "Game\System\Camera.h"
#include "Game\Effect\Skybox.h"
#include "Game\Effect\Wave.h"
#include "Game\Player\Player.h"
#include "Game\Effect\Particle.h"
#include "Game\Effect\WaveImpact.h"

// ------------------------------------------------------------
// Preload
// このシーンが使うモデルとテクスチャを先に読み込む
// 引数：なし
// ------------------------------------------------------------
void TITLE_SCENE::Preload()
{
	// ─── モデル
	MODEL::LoadShared("Asset\\Model\\Field\\skybox.fbx");
	MODEL::LoadShared("Asset\\Model\\Character\\Player\\Player.fbx");

	// ─── テクスチャ
	TEXTURE::Load("Asset\\Texture\\title.png");
	TEXTURE::Load("Asset\\Texture\\PressEnter.png");
	TEXTURE::Load("asset\\texture\\particle.png");
	TEXTURE::Load("asset\\texture\\wave.png");
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void TITLE_SCENE::Initialize()
{
	if (m_pGameObjectManager == nullptr) return;

	m_sceneName = SCENE_NAME_TITLE;
	
	// ─── タイトルのロゴ
	IMAGE_2D* lTitleLogo = m_pGameObjectManager->AddGameObject<IMAGE_2D>(LAYER_UI);
	lTitleLogo->Initialize("Asset\\Texture\\title.png");
	// ─── 画像の縦横の比に合わせて置く
	lTitleLogo->SetRect(-45.0f, -70.0f, 1000.0f, 1000.0f * 768.0f / 1344.0f);

	// ─── 「Press Enter」の表示
	IMAGE_2D* lPressEnter = m_pGameObjectManager->AddGameObject<IMAGE_2D>(LAYER_UI);
	lPressEnter->Initialize("Asset\\Texture\\PressEnter.png");
	lPressEnter->SetRect(300.0f, 600.0f, 250.0f, 100.0f);

	m_pGameObjectManager->AddGameObject<SKYBOX>(LAYER_BACKGROUND);
	CAMERA* lCamera = m_pGameObjectManager->AddGameObject<CAMERA>(LAYER_BACKGROUND);
	PLAYER* lPlayer = m_pGameObjectManager->AddGameObject<PLAYER>(LAYER_FIELD);
	lPlayer->SetPosition(VECTOR3(0.0f, 0.0f, 0.0f));
	lCamera->SetPosition(VECTOR3(1.5f, 1.0f, 1.5f));
	lCamera->SetTarget(lPlayer->GetPosition() + VECTOR3(1.0f, 0.0f, 0.0f));

	WAVE* lWave = m_pGameObjectManager->AddGameObject<WAVE>(LAYER_FIELD);
	lWave->SetPosition(VECTOR3(0.0f, -0.5f, 0.0f));

	m_pGameObjectManager->AddGameObject<PARTICLE>(LAYER_FIELD)->SetPosition(VECTOR3(0.0f, -0.5f, 0.0f));
	m_pGameObjectManager->AddGameObject<WAVE_IMPACT>(LAYER_FIELD)->SetPosition(VECTOR3(0.0f, -0.5f, 0.0f));
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void TITLE_SCENE::Update()
{
	// ─── シーンの切り替えの予約
	if (m_pSceneManager != nullptr && GAME_INPUT::GetKeyTrigger(VK_RETURN))
	{
		m_pSceneManager->ChangeScene<GAME_SCENE>();
	}

	SCENE::Update();
}
