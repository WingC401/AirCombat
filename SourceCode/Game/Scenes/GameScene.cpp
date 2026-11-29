// ============================================================
// GameScene.cpp
// GAME_SCENE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "GameScene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "SceneName.h"
#include "ResultScene.h"

#include "Framework\\Manager\\SceneManager.h"
#include "Framework\\Input\\Input.h"

#include "Framework\Graphics\Model.h"
#include "Framework\Graphics\Texture.h"

#include "Game\HUD\DamageFlash.h"
#include "Game\HUD\LockOnUI.h"
#include "Game\HUD\WeaponUI.h"
#include "Game\HUD\GameTimeUI.h"
#include "Game\HUD\ReticleUI.h"
#include "Game\HUD\HitMarkUI.h"
#include "Game\HUD\HealthBarUI.h"
#include "Game\HUD\AutoModeUI.h"

#include "Game\System\Camera.h"
#include "Game\Player\Player.h"
#include "Game\Effect\Skybox.h"
#include "Framework\Graphics\PostProcess\MotionBlur.h"
#include "Framework\Graphics\PostProcess\Bloom.h"
#include "Framework\Manager\ColliderManager.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\Weapon\FlareManager.h"
#include "Game\Enemy\EnemyManager.h"
#include "Game\Weapon\BulletManager.h"
#include "Game\System\ScoreManager.h"
#include "Framework\Manager\EffectManager.h"
#include "Game\Effect\Smoke.h"
#include "Game\Effect\FlareTrail.h"
#include "Game\Effect\Explosion.h"
#include "Game\System\WarningManager.h"

// ------------------------------------------------------------
// Preload
// このシーンが使うモデルとテクスチャを先に読み込む
// 引数：なし
// ------------------------------------------------------------
void GAME_SCENE::Preload()
{
	// ─── モデル
	MODEL::LoadShared("Asset\\Model\\Field\\skybox.fbx");
	MODEL::LoadShared("Asset\\Model\\Character\\Player\\Player.fbx");
	MODEL::LoadShared("Asset\\Model\\Character\\Enemy\\Shooter.fbx");

	// ─── テクスチャ
	TEXTURE::Load("Asset\\Texture\\smoke.png");
	TEXTURE::Load("Asset\\Texture\\flare.png");
	TEXTURE::Load("Asset\\Texture\\explosion.png");
	TEXTURE::Load("Asset\\Texture\\damage.png");
	TEXTURE::Load("Asset\\Texture\\missileIcon.png");
	TEXTURE::Load("Asset\\Texture\\flareIcon.png");
	TEXTURE::Load("Asset\\Texture\\number.png");
	TEXTURE::Load("Asset\\Texture\\hit.png");
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void GAME_SCENE::Initialize()
{
	if (m_pGameObjectManager == nullptr) return;

	m_sceneName = SCENE_NAME_GAME;

	// ─── 制限時間とスコア、武器
	AddManager<SCORE_MANAGER>();
	// ─── エフェクト。ミサイルやフレアが使うので、それらより先に追加する
	EFFECT_MANAGER* lEffectManager = AddManager<EFFECT_MANAGER>();
	lEffectManager->AddEffect<SMOKE>();
	lEffectManager->AddEffect<FLARE_TRAIL>();
	lEffectManager->AddEffect<EXPLOSION>();
	AddManager<MISSILE_MANAGER>();
	AddManager<FLARE_MANAGER>();
	AddManager<BULLET_MANAGER>();
	// ─── ミサイル警報
	AddManager<WARNING_MANAGER>();

	m_pGameObjectManager->AddGameObject<CAMERA>(LAYER_BACKGROUND);
	m_pGameObjectManager->AddGameObject<SKYBOX>(LAYER_BACKGROUND);

	m_pGameObjectManager->AddGameObject<PLAYER>(LAYER_FIELD);

	// ─── 敵
	AddManager<ENEMY_MANAGER>();

	m_pGameObjectManager->AddGameObject<MOTION_BLUR>(LAYER_POST_PROCESS);
	// ─── 明るい部分を光らせる。この行を消せばブルームなしに戻る
	m_pGameObjectManager->AddGameObject<BLOOM>(LAYER_POST_PROCESS);

	// ─── ロックオンと、敵のいる方向の表示
	m_pGameObjectManager->AddGameObject<LOCK_ON_UI>(LAYER_UI);

	// ─── 照準
	m_pGameObjectManager->AddGameObject<RETICLE_UI>(LAYER_UI);

	// ─── ミサイルとフレアの残り。その上に「HIT」の表示、さらに上に HP バー
	m_pGameObjectManager->AddGameObject<WEAPON_UI>(LAYER_UI);
	m_pGameObjectManager->AddGameObject<HIT_MARK_UI>(LAYER_UI);
	m_pGameObjectManager->AddGameObject<HEALTH_BAR_UI>(LAYER_UI);

	// ─── ゲームの残り時間
	m_pGameObjectManager->AddGameObject<GAME_TIME_UI>(LAYER_UI);

	// ─── 自動モードの表示
	m_pGameObjectManager->AddGameObject<AUTO_MODE_UI>(LAYER_UI);

	// ─── 被弾の演出
	m_pGameObjectManager->AddGameObject<DAMAGE_FLASH>(LAYER_UI);

	// ─── 当たり判定
	AddManager<COLLIDER_MANAGER>();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void GAME_SCENE::Update()
{
	// ─── シーンの切り替えの予約
	if (m_pSceneManager != nullptr && GAME_INPUT::GetKeyTrigger(VK_RETURN))
	{
		m_pSceneManager->ChangeScene<RESULT_SCENE>();
	}

	SCENE::Update();
}
