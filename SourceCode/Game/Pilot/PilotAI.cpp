// ============================================================
// PilotAI.cpp
// PILOT_AI クラスの実装
// AI の操縦者。敵と自動モードのプレイヤーが使う。
// 制作者：Chan WingChung
// ============================================================

#include "PilotAI.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\CoreClass\StateMachine.h"
#include "Framework\Manager\GameObjectManager.h"
#include "Framework\Time\GameTime.h"

#include "Game\Aircraft\Aircraft.h"
#include "Game\Aircraft\FlightSystem.h"
#include "Game\Weapon\WeaponSystem.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\Weapon\Missile.h"
#include "Game\Enemy\Enemy.h"
#include "Game\Enemy\EnemyManager.h"
#include "Game\Player\Player.h"

#include "Game\Pilot\AI\AIChase.h"
#include "Game\Pilot\AI\AIEscape.h"
#include "Game\Pilot\AI\AISearch.h"
#include "Game\Pilot\AI\AIAttack.h"
#include "Game\Pilot\AI\AIDamage.h"

// ------------------------------------------------------------
// ~PILOT_AI
// ステートとステートマシンを解放する
// 引数：なし
// ------------------------------------------------------------
PILOT_AI::~PILOT_AI()
{
	for (STATE* lState : m_moveStatesList)   delete lState;
	for (STATE* lState : m_attackStatesList) delete lState;
	m_moveStatesList.clear();
	m_attackStatesList.clear();

	delete m_pMoveStateMachine;
	delete m_pAttackStateMachine;
	m_pMoveStateMachine   = nullptr;
	m_pAttackStateMachine = nullptr;
}

// ------------------------------------------------------------
// Initialize
// マネージャを探して、ステートを作る
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::Initialize()
{
	if (m_pAircraft == nullptr) return;

	FindManagers();

	// ─── ステートマシンは持ち主に登録せず、ここで持つ
	m_pMoveStateMachine   = new STATE_MACHINE(m_pAircraft);
	m_pAttackStateMachine = new STATE_MACHINE(m_pAircraft);

	// ─── 移動のステート
	m_moveStatesList.resize(AI_MOVE_STATE_COUNT);
	m_moveStatesList[AI_MOVE_STATE_CHASE]  = new AI_CHASE(this, m_pMoveStateMachine);
	m_moveStatesList[AI_MOVE_STATE_ESCAPE] = new AI_ESCAPE(this, m_pMoveStateMachine);

	// ─── 攻撃のステート
	m_attackStatesList.resize(AI_ATTACK_STATE_COUNT);
	m_attackStatesList[AI_ATTACK_STATE_SEARCH] = new AI_SEARCH(this, m_pAttackStateMachine);
	m_attackStatesList[AI_ATTACK_STATE_ATTACK] = new AI_ATTACK(this, m_pAttackStateMachine);
	m_attackStatesList[AI_ATTACK_STATE_DAMAGE] = new AI_DAMAGE(this, m_pAttackStateMachine);

	for (STATE* lState : m_moveStatesList)   lState->Initialize();
	for (STATE* lState : m_attackStatesList) lState->Initialize();
}

// ------------------------------------------------------------
// Enter
// 操縦を任されたとき、追尾と索敵から始める
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::Enter()
{
	m_input.Clear();

	FindManagers();

	m_pTarget            = nullptr;
	m_pLastThreat        = nullptr;
	m_bUseFlareForThreat = false;

	// ─── 全機が同時に撃たないよう、最初の 1 発をばらつかせる
	m_missileWaitTimer = RandomFloat(m_param.missileWaitMin, m_param.missileWaitMax);

	UpdateTarget();

	ChangeChaseState();
	ChangeSearchState();
}

// ------------------------------------------------------------
// Update
// 目標を選んで、ステートから操縦入力を作る
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::Update()
{
	m_input.Clear();
	m_input.bKeepLevel = true;

	if (m_pAircraft == nullptr) return;

	FindManagers();

	if (m_missileWaitTimer > 0.0f)
	{
		m_missileWaitTimer -= GAME_TIME::GetDeltaTime();
	}

	UpdateTarget();

	if (m_pMoveStateMachine != nullptr)   m_pMoveStateMachine->Update();
	if (m_pAttackStateMachine != nullptr) m_pAttackStateMachine->Update();

	UpdateGun();
}

// ------------------------------------------------------------
// FindManagers
// シーンのマネージャを、見つかるまで探す
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::FindManagers()
{
	if (m_pAircraft == nullptr) return;
	if (m_pMissileManager != nullptr && m_pEnemyManager != nullptr) return;

	SCENE* lScene = m_pAircraft->GetScene();
	if (lScene == nullptr) return;

	if (m_pMissileManager == nullptr) m_pMissileManager = lScene->GetManager<MISSILE_MANAGER>();
	if (m_pEnemyManager == nullptr)   m_pEnemyManager   = lScene->GetManager<ENEMY_MANAGER>();
}

// ------------------------------------------------------------
// UpdateTarget
// 追う目標を選ぶ
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::UpdateTarget()
{
	SCENE* lScene = m_pAircraft->GetScene();
	if (lScene == nullptr)
	{
		m_pTarget = nullptr;
		return;
	}

	switch (m_param.targetType)
	{
	case AI_TARGET_PLAYER:
	{
		// ─── 撃墜されたプレイヤーは追わない
		PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(lScene);
		const bool lIsAlive = GAME_OBJECT_MANAGER::IsAlive(lScene, lPlayer) && lPlayer->IsActive();
		m_pTarget = lIsAlive ? lPlayer : nullptr;
		break;
	}
	case AI_TARGET_NEAREST_ENEMY:
		m_pTarget = (m_pEnemyManager != nullptr) ? m_pEnemyManager->GetNearestEnemy(m_pAircraft->GetPosition()) : nullptr;
		break;
	default:
		m_pTarget = nullptr;
		break;
	}
}

// ------------------------------------------------------------
// UpdateGun
// 近い目標を正面に捉えていたら、マシンガンを撃つ
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::UpdateGun()
{
	if (!m_param.bUseGun) return;
	if (m_pTarget == nullptr) return;

	m_input.bFireGun = IsInCone(m_pAircraft->GetPosition(), m_pAircraft->GetForward(), m_pTarget->GetPosition(), m_param.gunRange, m_param.gunAngle);
}

// ------------------------------------------------------------
// SteerTo
// direction の向きへ機首を向ける操縦桿の量を作る
// 引数：direction - 向きたい方向
//        throttle - スロットル
// ------------------------------------------------------------
void PILOT_AI::SteerTo(const VECTOR3& direction, float throttle)
{
	m_input.throttle = throttle;

	FLIGHT_SYSTEM* lFlightSystem = m_pAircraft->GetFlightSystem();
	if (lFlightSystem == nullptr) return;

	const VECTOR3 lDir = NormalizeVec3(direction, m_pAircraft->GetForward());

	// ─── 機首から見た向きのずれ
	const float lLocalX = lDir * lFlightSystem->GetAimRight();
	const float lLocalY = lDir * lFlightSystem->GetAimUp();
	const float lLocalZ = lDir * lFlightSystem->GetAimForward();

	const float lYawError   = atan2f(lLocalX, lLocalZ);
	const float lPitchError = atan2f(-lLocalY, sqrtf(lLocalX * lLocalX + lLocalZ * lLocalZ));

	// ─── ずれを操縦桿の量にする
	const float lTurnRate = lFlightSystem->GetTurnRate(throttle);
	if (lTurnRate <= MATH_EPSILON) return;

	m_input.yaw   = ClampFloat(lYawError   * m_param.steerResponse / lTurnRate, -1.0f, 1.0f);
	m_input.pitch = ClampFloat(lPitchError * m_param.steerResponse / lTurnRate, -1.0f, 1.0f);
}

// ------------------------------------------------------------
// CanAttackTarget
// 目標を、ミサイルを撃てる距離と角度に捉えているか
// 引数：なし
// ------------------------------------------------------------
bool PILOT_AI::CanAttackTarget() const
{
	if (m_pTarget == nullptr) return false;

	return IsInCone(m_pAircraft->GetPosition(), m_pAircraft->GetForward(), m_pTarget->GetPosition(), m_param.attackRange, m_param.attackAngle);
}

// ------------------------------------------------------------
// IsMissileReady
// ミサイルを撃てる状態か
// 引数：なし
// ------------------------------------------------------------
bool PILOT_AI::IsMissileReady() const
{
	if (m_missileWaitTimer > 0.0f) return false;

	WEAPON_SYSTEM* lWeaponSystem = m_pAircraft->GetWeaponSystem();
	if (lWeaponSystem == nullptr) return false;
	if (lWeaponSystem->GetMissileCount() <= 0) return false;

	// ─── 目標を追うミサイルが多すぎるなら待つ
	if (m_param.missileIncomingMax != AI_INCOMING_NO_LIMIT && m_pMissileManager != nullptr && m_pTarget != nullptr)
	{
		if (m_pMissileManager->GetHomingCount(m_pTarget) >= m_param.missileIncomingMax) return false;
	}

	return true;
}

// ------------------------------------------------------------
// FireMissile
// 目標へミサイルを撃つ
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::FireMissile()
{
	if (m_pTarget == nullptr) return;

	m_input.bFireMissile   = true;
	m_input.pMissileTarget = m_pTarget;

	m_missileWaitTimer = RandomFloat(m_param.missileWaitMin, m_param.missileWaitMax);
}

// ------------------------------------------------------------
// GetIncomingMissile
// 回避を始める距離まで近づいた、自分を追うミサイル
// 引数：なし
// ------------------------------------------------------------
MISSILE* PILOT_AI::GetIncomingMissile() const
{
	if (m_pMissileManager == nullptr) return nullptr;

	return m_pMissileManager->GetIncomingMissile(m_pAircraft, m_param.evadeDistance);
}

// ------------------------------------------------------------
// TryUseFlare
// 引きつけたミサイルにフレアを使う
// 引数：pMissile - 追ってきているミサイル
// ------------------------------------------------------------
void PILOT_AI::TryUseFlare(MISSILE* pMissile)
{
	if (pMissile == nullptr) return;

	WEAPON_SYSTEM* lWeaponSystem = m_pAircraft->GetWeaponSystem();
	if (lWeaponSystem == nullptr) return;

	// ─── 使うかどうかはミサイル 1 発につき 1 回だけ決める
	if (pMissile != m_pLastThreat)
	{
		m_pLastThreat        = pMissile;
		m_bUseFlareForThreat = (RandomFloat(0.0f, 1.0f) < m_param.flareRate);
	}

	if (!m_bUseFlareForThreat) return;
	if (lWeaponSystem->GetFlareCount() <= 0) return;

	const float lDistance = (pMissile->GetPosition() - m_pAircraft->GetPosition()).Length();
	if (lDistance > m_param.flareDistance) return;

	m_input.bUseFlare    = true;
	m_bUseFlareForThreat = false;
}

// ------------------------------------------------------------
// OnDamaged
// 被弾したので、少しのあいだ攻撃を止める
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::OnDamaged()
{
	ChangeDamageState();
}

// ------------------------------------------------------------
// ChangeChaseState
// 移動を追尾にする
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::ChangeChaseState()
{
	if (m_pMoveStateMachine == nullptr) return;

	m_moveState = AI_MOVE_STATE_CHASE;
	m_pMoveStateMachine->ChangeState(m_moveStatesList[m_moveState]);
}

// ------------------------------------------------------------
// ChangeEscapeState
// 移動を回避にする
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::ChangeEscapeState()
{
	if (m_pMoveStateMachine == nullptr) return;

	m_moveState = AI_MOVE_STATE_ESCAPE;
	m_pMoveStateMachine->ChangeState(m_moveStatesList[m_moveState]);
}

// ------------------------------------------------------------
// ChangeSearchState
// 攻撃を索敵にする
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::ChangeSearchState()
{
	if (m_pAttackStateMachine == nullptr) return;

	m_attackState = AI_ATTACK_STATE_SEARCH;
	m_pAttackStateMachine->ChangeState(m_attackStatesList[m_attackState]);
}

// ------------------------------------------------------------
// ChangeAttackState
// 攻撃を攻撃中にする
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::ChangeAttackState()
{
	if (m_pAttackStateMachine == nullptr) return;

	m_attackState = AI_ATTACK_STATE_ATTACK;
	m_pAttackStateMachine->ChangeState(m_attackStatesList[m_attackState]);
}

// ------------------------------------------------------------
// ChangeDamageState
// 攻撃を被弾中にする
// 引数：なし
// ------------------------------------------------------------
void PILOT_AI::ChangeDamageState()
{
	if (m_pAttackStateMachine == nullptr) return;

	m_attackState = AI_ATTACK_STATE_DAMAGE;
	m_pAttackStateMachine->ChangeState(m_attackStatesList[m_attackState]);
}
