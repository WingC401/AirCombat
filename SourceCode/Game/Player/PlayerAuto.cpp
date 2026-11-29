// ============================================================
// PlayerAuto.cpp
// PLAYER_AUTO クラスの実装
// 自動モードのステート。カメラとモードの切り替えを見る。
// 制作者：Chan WingChung
// ============================================================

#include "PlayerAuto.h"

#include "Framework\Input\Input.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "Framework\Graphics\PostProcess\MotionBlur.h"

#include "Game\System\Camera.h"
#include "Game\Enemy\Enemy.h"
#include "Game\Enemy\EnemyManager.h"
#include "Game\Player\LockOnSystem.h"
#include "Game\Pilot\PilotAI.h"

// ------------------------------------------------------------
// MakeAIParam
// 自動モードの AI の性格を作る
// 引数：なし
// ------------------------------------------------------------
AI_PARAM PLAYER_AUTO::MakeAIParam()
{
	AI_PARAM lParam;

	lParam.targetType         = AI_TARGET_NEAREST_ENEMY;
	lParam.escapeThrottle     = AUTO_ESCAPE_THROTTLE;
	lParam.attackRange        = AUTO_ATTACK_RANGE;
	lParam.attackAngle        = AUTO_ATTACK_ANGLE;
	lParam.lockTime           = AUTO_LOCK_TIME;
	lParam.missileWaitMin     = AUTO_MISSILE_WAIT;
	lParam.missileWaitMax     = AUTO_MISSILE_WAIT;
	lParam.missileIncomingMax = AI_INCOMING_NO_LIMIT;
	lParam.bUseGun            = true;
	lParam.flareRate          = AUTO_FLARE_RATE;

	return lParam;
}

// ------------------------------------------------------------
// Enter
// このステートに入ったときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::Enter()
{
	if (m_pPlayer == nullptr) return;

	SCENE* lScene = m_pPlayer->GetScene();
	if (lScene == nullptr) return;

	m_pEnemyManager = lScene->GetManager<ENEMY_MANAGER>();

	// ─── スピード線を止める
	MOTION_BLUR* lMotionBlur = GAME_OBJECT_MANAGER::Find<MOTION_BLUR>(lScene);
	if (lMotionBlur != nullptr)
	{
		lMotionBlur->Stop();
	}

	// ─── まずプレイヤーを映す
	SetCameraEnemy(CAMERA_PLAYER);
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::Update()
{
	if (m_pPlayer == nullptr) return;

	if (GAME_INPUT::GetKeyTrigger(KEY_MANUAL_MODE))
	{
		m_pPlayer->SetAutoMode(false);
		return;
	}

	if (GAME_INPUT::GetKeyTrigger(KEY_NEXT_CAMERA))
	{
		NextCamera();
	}
	CameraUpdate();

	LockOnUpdate();
}

// ------------------------------------------------------------
// Exit
// このステートから出るときに呼ばれる
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::Exit()
{
	if (m_pPlayer == nullptr) return;

	SetCameraEnemy(CAMERA_PLAYER);

	// ─── ロックオンを手動の選び方に戻す
	LOCK_ON_SYSTEM* lLockOnSystem = m_pPlayer->GetLockOnSystem();
	if (lLockOnSystem != nullptr)
	{
		lLockOnSystem->ReleaseForcedTarget();
	}
}

// ------------------------------------------------------------
// LockOnUpdate
// AI が追っている敵にロックオン枠を出す
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::LockOnUpdate()
{
	LOCK_ON_SYSTEM* lLockOnSystem = m_pPlayer->GetLockOnSystem();
	PILOT_AI*       lPilotAI      = dynamic_cast<PILOT_AI*>(m_pPlayer->GetPilot());
	if (lLockOnSystem == nullptr || lPilotAI == nullptr) return;

	lLockOnSystem->SetForcedTarget(dynamic_cast<ENEMY*>(lPilotAI->GetTarget()));
}

// ------------------------------------------------------------
// NextCamera
// カメラを次へ移す、最後の敵の次はプレイヤー
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::NextCamera()
{
	if (m_pEnemyManager == nullptr) return;

	for (int lI = m_cameraEnemyIndex + 1; lI < ENEMY_MANAGER::ENEMY_MAX; lI++)
	{
		ENEMY* lEnemy = m_pEnemyManager->GetEnemy(lI);
		if (lEnemy != nullptr && lEnemy->IsActive())
		{
			SetCameraEnemy(lI);
			return;
		}
	}

	SetCameraEnemy(CAMERA_PLAYER);
}

// ------------------------------------------------------------
// CameraUpdate
// 映している敵が撃墜されたら次へ移す
// 引数：なし
// ------------------------------------------------------------
void PLAYER_AUTO::CameraUpdate()
{
	if (m_pEnemyManager == nullptr) return;
	if (m_cameraEnemyIndex == CAMERA_PLAYER) return;

	ENEMY* lEnemy = m_pEnemyManager->GetEnemy(m_cameraEnemyIndex);
	if (lEnemy == nullptr || !lEnemy->IsActive())
	{
		NextCamera();
	}
}

// ------------------------------------------------------------
// SetCameraEnemy
// カメラで index 番の敵を映す
// 引数：index - 番号、CAMERA_PLAYER ならプレイヤー
// ------------------------------------------------------------
void PLAYER_AUTO::SetCameraEnemy(int index)
{
	if (m_pPlayer == nullptr) return;

	ENEMY* lEnemy = nullptr;
	if (m_pEnemyManager != nullptr)
	{
		lEnemy = m_pEnemyManager->GetEnemy(index);
	}

	m_cameraEnemyIndex = (lEnemy != nullptr) ? index : CAMERA_PLAYER;

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pPlayer->GetScene());
	if (lCamera != nullptr)
	{
		lCamera->SetFollowTarget(lEnemy);
	}
}
