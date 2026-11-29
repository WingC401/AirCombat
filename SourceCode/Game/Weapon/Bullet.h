// ============================================================
// Bullet.h
// BULLET クラスの宣言
// マシンガンの弾。BULLET_MANAGER がまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Game\Weapon\Weapon.h"

class BULLET_MANAGER;

// ─── マシンガンの弾
class BULLET : public WEAPON
{
public:
	// ─── 速さと、撃ってから消えるまでの時間
	static constexpr float BULLET_SPEED     = 200.0f;
	static constexpr float BULLET_LIFE_TIME = 1.5f;

	static constexpr float BULLET_HIT_RADIUS = 2.5f; // 相手にこの距離まで近づいたら命中

	// ─── 見た目
	static constexpr float BULLET_RADIUS = 0.06f;
	static constexpr float BULLET_LENGTH = 3.0f;

private:
	BULLET_MANAGER* m_pBulletManager = nullptr;

	float m_lifeTimer = 0.0f;

	// ─── このフレームに通った線分に当たった相手を探す
	GAME_OBJECT* FindHitTarget(const VECTOR3& from, const VECTOR3& to) const;

public:
	BULLET(SCENE_MANAGER* pSceneManager, SCENE* pScene) : WEAPON(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_PLAYER_BULLET; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	void Activate(BULLET_MANAGER* pManager, GAME_OBJECT* pOwner, const VECTOR3& position, const VECTOR3& direction, float damage);
	void Deactivate() override;
};
