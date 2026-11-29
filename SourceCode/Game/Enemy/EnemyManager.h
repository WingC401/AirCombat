// ============================================================
// EnemyManager.h
// ENEMY_MANAGER クラスの宣言
// 敵をまとめて生成し、番号で管理する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\PoolManager.h"
#include "Framework\Math\Vector3.h"
#include <vector>

class ENEMY;

// ─── 敵をまとめて生成し、番号で管理する
class ENEMY_MANAGER : public POOL_MANAGER<ENEMY>
{
public:
	static constexpr int   ENEMY_MAX          = 5;     // 敵の数
	static constexpr float ENEMY_RESPAWN_TIME = 15.0f; // 撃墜されてから、また出撃するまでの時間

private:
	// ─── 出撃するときの配置
	static constexpr float ENEMY_DISTANCE = 300.0f;
	static constexpr float ENEMY_INTERVAL = 60.0f;
	static constexpr float ENEMY_HEIGHT   = 20.0f;

	float m_respawnTimer[ENEMY_MAX] = {}; // 番号ごとの、撃墜されてからの経過時間

	// ─── index 番の敵が出撃する位置
	VECTOR3 GetStartPosition(int index) const;

public:
	ENEMY_MANAGER(SCENE* pScene) : POOL_MANAGER<ENEMY>(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	// ─── index 番の敵を出撃させる
	bool Spawn(int index);

	// ─── index 番の敵
	ENEMY* GetEnemy(int index) const;

	// ─── position に一番近い出撃中の敵
	ENEMY* GetNearestEnemy(const VECTOR3& position) const;
};
