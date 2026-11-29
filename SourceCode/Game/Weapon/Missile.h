// ============================================================
// Missile.h
// MISSILE クラスの宣言
// ホーミングミサイル。MISSILE_MANAGER がまとめて生成し、使い回す
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Game\Weapon\Weapon.h"

class MISSILE_MANAGER;

// ─── ホーミングミサイル
class MISSILE : public WEAPON
{
public:
	// ─── 飛行
	static constexpr float MISSILE_SPEED           = 80.0f;
	static constexpr float MISSILE_SPEED_ENEMY     = 70.0f;
	static constexpr float MISSILE_TURN_RATE       = XMConvertToRadians(70.0f);
	static constexpr float MISSILE_TURN_RATE_ENEMY = XMConvertToRadians(45.0f);

	// ─── 先読みする時間の上限
	static constexpr float MISSILE_LEAD_TIME       = 0.0f;
	static constexpr float MISSILE_LEAD_TIME_ENEMY = 2.0f;

	static constexpr float MISSILE_HOMING_TIME = 6.0f;  // ホーミングが効く時間
	static constexpr float MISSILE_LIFE_TIME   = 12.0f; // 発射してから消えるまでの時間
	static constexpr float MISSILE_HIT_RADIUS  = 3.0f;  // 目標にこの距離まで近づいたら命中

	// ─── 見た目
	static constexpr float MISSILE_RADIUS = 0.1f;
	static constexpr float MISSILE_LENGTH = 1.5f;

	static constexpr float MISSILE_SMOKE_INTERVAL = 3.0f; // 煙を出す間隔

private:
	MISSILE_MANAGER* m_pMissileManager = nullptr;

	GAME_OBJECT* m_pTarget = nullptr; // 追いかける目標

	float m_homingTimer = 0.0f;
	float m_lifeTimer   = 0.0f;

	// ─── このミサイルの速さ・旋回性能・先読みする時間の上限
	float m_speed    = MISSILE_SPEED;
	float m_turnRate = MISSILE_TURN_RATE;
	float m_leadTime = MISSILE_LEAD_TIME;

	// ─── 先読み
	GAME_OBJECT* m_pTrackTarget = nullptr;
	VECTOR3      m_trackPosition{ 0.0f, 0.0f, 0.0f };
	VECTOR3      m_targetVelocity{ 0.0f, 0.0f, 0.0f };

	// ─── 目標の速度を、1 フレーム前の位置との差から測る
	void TrackTarget(float deltaTime);

	float m_smokeDistance = 0.0f; // 最後に煙を出してから進んだ距離

	void Homing(float deltaTime);
	void EmitSmoke(const VECTOR3& from, const VECTOR3& to);

public:
	MISSILE(SCENE_MANAGER* pSceneManager, SCENE* pScene) : WEAPON(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_PLAYER_BULLET; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	void Activate(MISSILE_MANAGER* pManager, GAME_OBJECT* pOwner, GAME_OBJECT* pTarget, const VECTOR3& position, const VECTOR3& direction, float damage);
	void Deactivate() override;

	// ─── 目標を追いかけている最中か
	bool IsHoming() const { return m_bActive && m_pTarget != nullptr && m_homingTimer > 0.0f; }

	GAME_OBJECT* GetTarget() const { return m_pTarget; }

	// ─── 目標を変える
	void SetTarget(GAME_OBJECT* pTarget) { m_pTarget = pTarget; }
};
