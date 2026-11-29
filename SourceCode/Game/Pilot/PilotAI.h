// ============================================================
// PilotAI.h
// PILOT_AI クラスの宣言
// AI の操縦者。敵と自動モードのプレイヤーが使う。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"
#include "Game\Pilot\Pilot.h"
#include "Game\Pilot\AIParam.h"
#include <vector>

class STATE;
class STATE_MACHINE;
class MISSILE;
class MISSILE_MANAGER;
class ENEMY_MANAGER;

// ─── AI の操縦者
class PILOT_AI : public PILOT
{
private:
	enum AI_MOVE_STATE
	{
		AI_MOVE_STATE_CHASE,
		AI_MOVE_STATE_ESCAPE,
		AI_MOVE_STATE_COUNT
	};
	enum AI_ATTACK_STATE
	{
		AI_ATTACK_STATE_SEARCH,
		AI_ATTACK_STATE_ATTACK,
		AI_ATTACK_STATE_DAMAGE,
		AI_ATTACK_STATE_COUNT
	};

	AI_PARAM m_param;

	// ─── シーンのマネージャ
	MISSILE_MANAGER* m_pMissileManager = nullptr;
	ENEMY_MANAGER*   m_pEnemyManager   = nullptr;

	// ─── 移動のステート
	STATE_MACHINE*      m_pMoveStateMachine = nullptr;
	std::vector<STATE*> m_moveStatesList;
	AI_MOVE_STATE       m_moveState         = AI_MOVE_STATE_CHASE;

	// ─── 攻撃のステート
	STATE_MACHINE*      m_pAttackStateMachine = nullptr;
	std::vector<STATE*> m_attackStatesList;
	AI_ATTACK_STATE     m_attackState         = AI_ATTACK_STATE_SEARCH;

	GAME_OBJECT* m_pTarget          = nullptr; // 追っている目標
	float        m_missileWaitTimer = 0.0f;    // 次にミサイルを撃てるまでの時間

	// ─── フレア
	MISSILE* m_pLastThreat        = nullptr; // 最後に気づいたミサイル
	bool     m_bUseFlareForThreat = false;   // そのミサイルにフレアを使うか

	void FindManagers();
	void UpdateTarget();
	void UpdateGun();

public:
	PILOT_AI(GAME_OBJECT* pOwner) : PILOT(pOwner) {}
	~PILOT_AI();

	void Initialize() override;
	void Update()     override;
	void Enter()      override;

	// ─── 性格
	void            SetParam(const AI_PARAM& param) { m_param = param; }
	const AI_PARAM& GetParam() const                { return m_param; }

	GAME_OBJECT* GetTarget() const { return m_pTarget; }

	// ─── 飛行
	void SteerTo(const VECTOR3& direction, float throttle);

	// ─── 攻撃
	bool CanAttackTarget() const;
	bool IsMissileReady() const;
	void FireMissile();

	// ─── 回避
	MISSILE* GetIncomingMissile() const;
	void     TryUseFlare(MISSILE* pMissile);

	void OnDamaged();

	// ─── ステートの切り替え
	void ChangeChaseState();
	void ChangeEscapeState();
	void ChangeSearchState();
	void ChangeAttackState();
	void ChangeDamageState();
};
