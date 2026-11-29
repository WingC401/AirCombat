// ============================================================
// Player.cpp
// PLAYER クラスの実装
// プレイヤーの戦闘機。手動と自動モードで操縦者を差し替える。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Player.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Model.h"
#include "Framework\Graphics\PostProcess\MotionBlur.h"
#include "Framework\Graphics\PostProcess\Bloom.h"
#include "Framework\Collision\Collider.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\CoreClass\StateMachine.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Scenes\SceneName.h"
#include "Game\Aircraft\FlightSystem.h"
#include "Game\Pilot\PilotManual.h"
#include "Game\Pilot\PilotAI.h"
#include "Game\Player\PlayerManual.h"
#include "Game\Player\PlayerAuto.h"
#include "Game\Player\LockOnSystem.h"
#include "Game\Weapon\WeaponSystem.h"
#include "Game\System\ScoreManager.h"
#include "Game\System\Camera.h"
#include "Game\HUD\DamageFlash.h"
#include "Game\Enemy\Enemy.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void PLAYER::Initialize()
{
	if (m_pScene == nullptr) return;

	m_pModel = MODEL::LoadShared("Asset\\Model\\Character\\Player\\Player.fbx");

	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout, "shader\\unlitTextureVS.cso");
	RENDERER::CreatePixelShader(&m_pPixelShader, "shader\\unlitTexturePS.cso");

	m_scale    = PLAYER_SCALE;
	m_position = PLAYER_START_POS;
	m_health   = static_cast<float>(PLAYER_HEALTH_MAX);

	// ─── 飛行
	m_pFlightSystem = AddComponent<FLIGHT_SYSTEM>(this);
	if (m_pFlightSystem != nullptr)
	{
		FLIGHT_PARAM lFlightParam;
		lFlightParam.moveSpeed = MOVE_SPEED;
		m_pFlightSystem->SetParam(lFlightParam);
	}

	// ─── 操縦者、最初は手動
	m_pPilotManual = AddComponent<PILOT_MANUAL>(this);
	m_pPilotAI     = AddComponent<PILOT_AI>(this);
	if (m_pPilotAI != nullptr)
	{
		m_pPilotAI->SetParam(PLAYER_AUTO::MakeAIParam());
	}
	SetPilot(m_pPilotManual);

	// ─── モードのステート
	STATE_MACHINE* lStateMachine = AddComponent<STATE_MACHINE>(this);
	if (lStateMachine != nullptr)
	{
		m_statesList.resize(PLAYER_MODE_COUNT);
		m_statesList[PLAYER_MODE_MANUAL] = new PLAYER_MANUAL(this, lStateMachine);
		m_statesList[PLAYER_MODE_AUTO]   = new PLAYER_AUTO(this, lStateMachine);
		m_playerMode = PLAYER_MODE_MANUAL;
		lStateMachine->ChangeState(m_statesList[m_playerMode]);
	}

	FindManagers();

	// ─── 武器
	m_pWeaponSystem = AddComponent<WEAPON_SYSTEM>(this);
	if (m_pWeaponSystem != nullptr)
	{
		m_pWeaponSystem->SetMissile(PLAYER_MISSILE_SLOT, PLAYER_MISSILE_RELOAD_TIME, PLAYER_MISSILE_DAMAGE, PLAYER_MISSILE_OFFSET_SIDE, PLAYER_MISSILE_OFFSET_FRONT);
		m_pWeaponSystem->SetGun(PLAYER_GUN_INTERVAL, PLAYER_GUN_DAMAGE);
		m_pWeaponSystem->SetFlare(PLAYER_FLARE_SLOT, PLAYER_FLARE_RELOAD_TIME);
	}

	m_pLockOnSystem = AddComponent<LOCK_ON_SYSTEM>(this);

	// ─── コライダー
	COLLIDER* lCollider = AddComponent<COLLIDER>(this);
	if (lCollider != nullptr)
	{
		lCollider->SetColliderSize(PLAYER_COLLIDER_SCALE);
	}

	RegisterPendingComponents();
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void PLAYER::Finalize()
{
	// ─── モデルは共有なので解放しない
	m_pModel = nullptr;

	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr)  { m_pPixelShader->Release();  m_pPixelShader  = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void PLAYER::Update()
{
	if (m_pScene == nullptr) return;
	if (m_pScene->GetSceneName() == SCENE_NAME_TITLE) return;
	if (m_bDead) return;

	if (m_pWeaponSystem != nullptr)
	{
		m_pWeaponSystem->Update();
	}

	if (m_pLockOnSystem != nullptr)
	{
		m_pLockOnSystem->Update();
	}

	// ─── モードの切り替え
	STATE_MACHINE* lStateMachine = GetComponent<STATE_MACHINE>();
	if (lStateMachine != nullptr)
	{
		lStateMachine->Update();
	}

	UpdateFlight();
	if (!IsAutoMode())
	{
		UpdateMotionBlur();
	}

	COLLIDER* lCollider = GetComponent<COLLIDER>();
	if (lCollider != nullptr)
	{
		lCollider->Update();
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void PLAYER::Draw()
{
	if (m_bDead) return;

	DrawModel();
}

// ------------------------------------------------------------
// SetAutoMode
// 自動モードと手動を切り替える
// 引数：bAuto - 自動モードにするか
// ------------------------------------------------------------
void PLAYER::SetAutoMode(bool bAuto)
{
	STATE_MACHINE* lStateMachine = GetComponent<STATE_MACHINE>();
	if (lStateMachine == nullptr) return;

	m_playerMode = bAuto ? PLAYER_MODE_AUTO : PLAYER_MODE_MANUAL;
	lStateMachine->ChangeState(m_statesList[m_playerMode]);

	// ─── 自動モードのあいだは時間とスコアを止める
	if (m_pScoreManager != nullptr)
	{
		m_pScoreManager->SetPaused(bAuto);
	}

	if (bAuto)
	{
		SetPilot(m_pPilotAI);
	}
	else
	{
		SetPilot(m_pPilotManual);
	}
}

// ------------------------------------------------------------
// UpdateMotionBlur
// 加速と旋回をスピード線に伝える
// 引数：なし
// ------------------------------------------------------------
void PLAYER::UpdateMotionBlur()
{
	if (m_pScene == nullptr || m_pPilot == nullptr || m_pFlightSystem == nullptr) return;

	MOTION_BLUR* lMotionBlur = GAME_OBJECT_MANAGER::Find<MOTION_BLUR>(m_pScene);
	if (lMotionBlur == nullptr) return;

	lMotionBlur->SetBoost(m_pPilot->GetInput().throttle > FLIGHT_THROTTLE_NORMAL);

	const float lTurnRateMax = m_pFlightSystem->GetParam().turnRateMax;
	lMotionBlur->SetTurn(m_pFlightSystem->GetYawRate() / lTurnRateMax, m_pFlightSystem->GetPitchRate() / lTurnRateMax);
}

// ------------------------------------------------------------
// CanTakeDamage
// 今ダメージを受けるか、自動モードのあいだは無敵
// 引数：なし
// ------------------------------------------------------------
bool PLAYER::CanTakeDamage() const
{
	if (m_bDead) return false;
	if (IsAutoMode()) return false;

	return true;
}

// ------------------------------------------------------------
// OnDamaged
// 被弾したら画面の周りを赤くして、カメラを揺らす
// 引数：bShotDown - 撃墜されたか
// ------------------------------------------------------------
void PLAYER::OnDamaged(bool bShotDown)
{
	DAMAGE_FLASH* lDamageFlash = GAME_OBJECT_MANAGER::Find<DAMAGE_FLASH>(m_pScene);
	if (lDamageFlash != nullptr)
	{
		lDamageFlash->Play();
	}

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera != nullptr)
	{
		lCamera->Shake(PLAYER_DAMAGE_SHAKE_STRENGTH, PLAYER_DAMAGE_SHAKE_TIME);
	}
}

// ------------------------------------------------------------
// OnShotDown
// 撃墜されたら、リザルトへ移る準備を始める
// 引数：なし
// ------------------------------------------------------------
void PLAYER::OnShotDown()
{
	m_bDead = true;

	if (m_pLockOnSystem != nullptr)
	{
		m_pLockOnSystem->ClearTarget();
	}

	if (m_pScoreManager != nullptr)
	{
		m_pScoreManager->OnPlayerShotDown();
	}

	// ─── リザルトへ移るまで白黒にする
	BLOOM* lBloom = GAME_OBJECT_MANAGER::Find<BLOOM>(m_pScene);
	if (lBloom != nullptr)
	{
		lBloom->SetMonochrome(true);
	}

	MOTION_BLUR* lMotionBlur = GAME_OBJECT_MANAGER::Find<MOTION_BLUR>(m_pScene);
	if (lMotionBlur != nullptr)
	{
		lMotionBlur->Stop();
	}
}

// ------------------------------------------------------------
// OnCollisionEnter
// 他のオブジェクトと当たり始めたときに呼ばれる
// 引数：pOther - 当たった相手
// ------------------------------------------------------------
void PLAYER::OnCollisionEnter(GAME_OBJECT* pOther)
{
	if (pOther == nullptr) return;
	if (pOther->GetGameObjectType() != OBJECT_TYPE_ENEMY) return;

	// ─── 自動モードのあいだはぶつからない
	if (IsAutoMode()) return;

	ENEMY* lEnemy = dynamic_cast<ENEMY*>(pOther);
	if (lEnemy == nullptr || !lEnemy->IsActive()) return;

	// ─── 機体同士がぶつかったら両方撃墜
	lEnemy->ShotDown();
	ShotDown();
}
