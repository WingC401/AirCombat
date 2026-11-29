// ============================================================
// Enemy.cpp
// ENEMY クラスの実装
// 敵の戦闘機。操縦は PILOT_AI が行う。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Enemy.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Model.h"
#include "Framework\Collision\Collider.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Aircraft\FlightSystem.h"
#include "Game\Pilot\PilotAI.h"
#include "Game\Weapon\WeaponSystem.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\System\ScoreManager.h"
#include "Game\HUD\HitMarkUI.h"

MODEL*              ENEMY::m_pSharedModel        = nullptr;
ID3D11InputLayout*  ENEMY::m_pSharedVertexLayout = nullptr;
ID3D11VertexShader* ENEMY::m_pSharedVertexShader = nullptr;
ID3D11PixelShader*  ENEMY::m_pSharedPixelShader  = nullptr;
int                 ENEMY::m_sharedCount         = 0;

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void ENEMY::Initialize()
{
	// ─── モデルとシェーダーは最初の 1 機が読み込み、全機で共有する
	if (m_sharedCount == 0)
	{
		m_pSharedModel = MODEL::LoadShared("Asset\\Model\\Character\\Enemy\\Shooter.fbx");

		RENDERER::CreateVertexShader(&m_pSharedVertexShader, &m_pSharedVertexLayout, "shader\\unlitTextureVS.cso");
		RENDERER::CreatePixelShader(&m_pSharedPixelShader, "shader\\unlitTexturePS.cso");
	}
	m_sharedCount++;

	m_pModel        = m_pSharedModel;
	m_pVertexLayout = m_pSharedVertexLayout;
	m_pVertexShader = m_pSharedVertexShader;
	m_pPixelShader  = m_pSharedPixelShader;

	m_modelRotationOffset = VECTOR3(0.0f, ENEMY_MODEL_YAW_OFFSET, 0.0f);

	m_scale  = ENEMY_SCALE;
	m_health = ENEMY_HEALTH_MAX;

	// ─── 武器
	m_pWeaponSystem = AddComponent<WEAPON_SYSTEM>(this);
	if (m_pWeaponSystem != nullptr)
	{
		m_pWeaponSystem->SetMissile(ENEMY_MISSILE_SLOT, ENEMY_MISSILE_RELOAD_TIME, ENEMY_MISSILE_DAMAGE, ENEMY_MISSILE_OFFSET_SIDE, ENEMY_MISSILE_OFFSET_FRONT);
		m_pWeaponSystem->SetFlare(ENEMY_FLARE_MAX, WEAPON_SYSTEM::WEAPON_NO_RELOAD);
	}

	// ─── 飛行
	m_pFlightSystem = AddComponent<FLIGHT_SYSTEM>(this);
	if (m_pFlightSystem != nullptr)
	{
		FLIGHT_PARAM lFlightParam;
		lFlightParam.moveSpeed   = ENEMY_MOVE_SPEED;
		lFlightParam.turnRateMax = ENEMY_TURN_RATE;
		lFlightParam.bankAngle   = ENEMY_BANK_ANGLE;
		m_pFlightSystem->SetParam(lFlightParam);
	}

	// ─── 操縦者、性格は AI_PARAM の初期値
	m_pPilotAI = AddComponent<PILOT_AI>(this);

	FindManagers();

	// ─── コライダー
	COLLIDER* lCollider = AddComponent<COLLIDER>(this);
	if (lCollider != nullptr)
	{
		lCollider->SetColliderSize(ENEMY_COLLIDER_SCALE);
	}

	RegisterPendingComponents();

	// ─── ENEMY_MANAGER が出撃させるまで待機
	Deactivate();
}

// ------------------------------------------------------------
// Activate
// 出撃させる
// 引数：position - 位置
//        rotation - 回転
// ------------------------------------------------------------
void ENEMY::Activate(const VECTOR3& position, const VECTOR3& rotation)
{
	m_position = position;
	m_rotation = rotation;
	m_health   = ENEMY_HEALTH_MAX;

	if (m_pWeaponSystem != nullptr)
	{
		m_pWeaponSystem->ReloadAll();
	}

	if (m_pFlightSystem != nullptr)
	{
		m_pFlightSystem->Reset();
	}

	m_bActive = true;

	// ─── 操縦を最初から始める
	if (m_pPilot == m_pPilotAI && m_pPilotAI != nullptr)
	{
		m_pPilotAI->Enter();
	}
	else
	{
		SetPilot(m_pPilotAI);
	}

	COLLIDER* lCollider = GetComponent<COLLIDER>();
	if (lCollider != nullptr)
	{
		lCollider->SetEnable(true);
	}
}

// ------------------------------------------------------------
// Deactivate
// 待機に戻す
// 引数：なし
// ------------------------------------------------------------
void ENEMY::Deactivate()
{
	m_bActive = false;

	// ─── 自分を追うミサイルに目標が消えたことを伝える
	if (m_pMissileManager != nullptr)
	{
		m_pMissileManager->LoseTarget(this);
	}

	COLLIDER* lCollider = GetComponent<COLLIDER>();
	if (lCollider != nullptr)
	{
		lCollider->SetEnable(false);
	}
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void ENEMY::Finalize()
{
	if (m_pMissileManager != nullptr)
	{
		m_pMissileManager->LoseTarget(this);
	}

	// ─── 共有のシェーダーは最後の 1 機が解放する
	m_sharedCount--;
	if (m_sharedCount == 0)
	{
		m_pSharedModel = nullptr;

		if (m_pSharedVertexLayout != nullptr) { m_pSharedVertexLayout->Release(); m_pSharedVertexLayout = nullptr; }
		if (m_pSharedVertexShader != nullptr) { m_pSharedVertexShader->Release(); m_pSharedVertexShader = nullptr; }
		if (m_pSharedPixelShader != nullptr)  { m_pSharedPixelShader->Release();  m_pSharedPixelShader  = nullptr; }
	}

	m_pModel        = nullptr;
	m_pVertexLayout = nullptr;
	m_pVertexShader = nullptr;
	m_pPixelShader  = nullptr;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void ENEMY::Update()
{
	if (!m_bActive) return;

	if (m_pWeaponSystem != nullptr)
	{
		m_pWeaponSystem->Update();
	}

	UpdateFlight();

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
void ENEMY::Draw()
{
	if (!m_bActive) return;

	DrawModel();
}

// ------------------------------------------------------------
// OnDamaged
// 被弾したときの処理
// 引数：bShotDown - 撃墜されたか
// ------------------------------------------------------------
void ENEMY::OnDamaged(bool bShotDown)
{
	// ─── 当たったことを表示する
	HIT_MARK_UI* lHitMarkUI = GAME_OBJECT_MANAGER::Find<HIT_MARK_UI>(m_pScene);
	if (lHitMarkUI != nullptr)
	{
		lHitMarkUI->Show();
	}

	if (bShotDown)
	{
		if (m_pScoreManager != nullptr)
		{
			m_pScoreManager->AddKill();
		}
		return;
	}

	if (m_pPilotAI != nullptr)
	{
		m_pPilotAI->OnDamaged();
	}
}

// ------------------------------------------------------------
// OnShotDown
// 撃墜されたら待機に戻す
// 引数：なし
// ------------------------------------------------------------
void ENEMY::OnShotDown()
{
	m_bActive = false;
}
