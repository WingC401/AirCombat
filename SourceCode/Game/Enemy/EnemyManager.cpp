// ============================================================
// EnemyManager.cpp
// ENEMY_MANAGER クラスの実装
// 敵をまとめて生成し、番号で管理する。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "EnemyManager.h"

#include "Framework\Time\GameTime.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"
#include "Game\Enemy\Enemy.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void ENEMY_MANAGER::Initialize()
{
	if (m_pCurrentScene == nullptr) return;

	// ─── 先にまとめて生成し、番号を付けてから出撃させる
	CreatePool(ENEMY_MAX);
	for (int lI = 0; lI < ENEMY_MAX; lI++)
	{
		m_poolList[lI]->SetEnemyIndex(lI);

		Spawn(lI);
	}
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void ENEMY_MANAGER::Finalize()
{
	// ─── 敵の本体はシーンが解放する
	ClearPool();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void ENEMY_MANAGER::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── 撃墜された敵は、決まった時間が過ぎたらまた出撃させる
	for (int lI = 0; lI < ENEMY_MAX; lI++)
	{
		ENEMY* lEnemy = m_poolList[lI];
		if (lEnemy == nullptr) continue;
		if (lEnemy->IsActive()) continue;

		m_respawnTimer[lI] += lDeltaTime;
		if (m_respawnTimer[lI] >= ENEMY_RESPAWN_TIME)
		{
			Spawn(lI);
		}
	}
}

// ------------------------------------------------------------
// GetStartPosition
// index 番の敵が出撃する位置
// 引数：index - 番号
// ------------------------------------------------------------
VECTOR3 ENEMY_MANAGER::GetStartPosition(int index) const
{
	// ─── プレイヤーの位置を基準にする
	VECTOR3 lBasePosition(0.0f, 0.0f, 0.0f);
	if (m_pCurrentScene != nullptr)
	{
		PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pCurrentScene);
		if (lPlayer != nullptr)
		{
			lBasePosition = lPlayer->GetPosition();
		}
	}

	const float lX = lBasePosition.x + (index - (ENEMY_MAX - 1) * 0.5f) * ENEMY_INTERVAL;
	const float lY = lBasePosition.y + (((index % 2) == 0) ? ENEMY_HEIGHT : -ENEMY_HEIGHT);
	const float lZ = lBasePosition.z + ENEMY_DISTANCE + (index % 3) * ENEMY_INTERVAL;

	return VECTOR3(lX, lY, lZ);
}

// ------------------------------------------------------------
// Spawn
// index 番の敵を出撃させる
// 引数：index - 番号
// ------------------------------------------------------------
bool ENEMY_MANAGER::Spawn(int index)
{
	ENEMY* lEnemy = GetEnemy(index);
	if (lEnemy == nullptr) return false;
	if (lEnemy->IsActive()) return false;

	// ─── プレイヤーの方を向かせて出撃させる
	lEnemy->Activate(GetStartPosition(index), VECTOR3(0.0f, XM_PI, 0.0f));
	m_respawnTimer[index] = 0.0f;
	return true;
}

// ------------------------------------------------------------
// GetEnemy
// index 番の敵、範囲外なら nullptr
// 引数：index - 番号
// ------------------------------------------------------------
ENEMY* ENEMY_MANAGER::GetEnemy(int index) const
{
	if (index < 0 || index >= ENEMY_MAX) return nullptr;

	return m_poolList[index];
}

// ------------------------------------------------------------
// GetNearestEnemy
// position に一番近い出撃中の敵
// 引数：position - 位置
// ------------------------------------------------------------
ENEMY* ENEMY_MANAGER::GetNearestEnemy(const VECTOR3& position) const
{
	ENEMY* lNearest = nullptr;
	float lNearestDistance = 0.0f;

	for (ENEMY* lEnemy : m_poolList)
	{
		if (lEnemy == nullptr) continue;
		if (!lEnemy->IsActive()) continue;

		const float lDistance = (lEnemy->GetPosition() - position).Length();
		if (lNearest == nullptr || lDistance < lNearestDistance)
		{
			lNearestDistance = lDistance;
			lNearest = lEnemy;
		}
	}

	return lNearest;
}
