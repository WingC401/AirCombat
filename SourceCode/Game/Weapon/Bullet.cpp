// ============================================================
// Bullet.cpp
// BULLET クラスの実装
// マシンガンの弾。BULLET_MANAGER がまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Bullet.h"

#include "Framework\Time\GameTime.h"
#include "Game\Weapon\BulletManager.h"
#include "Game\Enemy\EnemyManager.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"
#include "Game\Enemy\Enemy.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void BULLET::Initialize()
{
    m_bActive = false;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void BULLET::Finalize()
{
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void BULLET::Update()
{
    if (!m_bActive) return;

    const float lDeltaTime = GAME_TIME::GetDeltaTime();

    // ─── 寿命
    m_lifeTimer -= lDeltaTime;
    if (m_lifeTimer <= 0.0f)
    {
        Deactivate();
        return;
    }

    // ─── 前進
    const VECTOR3 lPrevPosition = m_position;
    m_position += m_direction * (BULLET_SPEED * lDeltaTime);

    // ─── 命中判定。速いので「このフレームに通った線分」と相手の距離で調べる
    GAME_OBJECT* lTarget = FindHitTarget(lPrevPosition, m_position);
    if (lTarget != nullptr)
    {
        lTarget->TakeDamage(m_damage);
        Deactivate();
    }
}

// ------------------------------------------------------------
// FindHitTarget
// このフレームに通った線分に当たった相手を探す
// 引数：from - 始点
//        to - 終点
// ------------------------------------------------------------
GAME_OBJECT* BULLET::FindHitTarget(const VECTOR3& from, const VECTOR3& to) const
{
    if (m_pScene == nullptr) return nullptr;

    // ─── 敵が撃った弾はプレイヤーだけを調べる
    if (m_gameObjectType == OBJECT_TYPE_ENEMY_BULLET)
    {
        PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pScene);
        if (!GAME_OBJECT_MANAGER::IsAlive(m_pScene, lPlayer)) return nullptr;

        if (DistancePointToSegment(lPlayer->GetPosition(), from, to) <= BULLET_HIT_RADIUS) return lPlayer;
        return nullptr;
    }

    // ─── プレイヤーが撃った弾は、出撃中の敵を調べる
    if (m_pBulletManager == nullptr) return nullptr;

    ENEMY_MANAGER* lEnemyManager = m_pBulletManager->GetEnemyManager();
    if (lEnemyManager == nullptr) return nullptr;

    GAME_OBJECT* lNearest = nullptr;
    float lNearestDistance = 0.0f;

    for (int lI = 0; lI < ENEMY_MANAGER::ENEMY_MAX; lI++)
    {
        ENEMY* lEnemy = lEnemyManager->GetEnemy(lI);
        if (lEnemy == nullptr) continue;
        if (!lEnemy->IsActive()) continue;

        const VECTOR3 lEnemyPosition = lEnemy->GetPosition();
        if (DistancePointToSegment(lEnemyPosition, from, to) > BULLET_HIT_RADIUS) continue;

        const float lDistance = (lEnemyPosition - from).Length();
        if (lNearest == nullptr || lDistance < lNearestDistance)
        {
            lNearestDistance = lDistance;
            lNearest = lEnemy;
        }
    }

    return lNearest;
}

// ------------------------------------------------------------
// Activate
// 使い始める
// 引数：pManager - このオブジェクトを管理するマネージャ
//        pOwner - 持ち主
//        position - 位置
//        direction - 向き
//        damage - 与えるダメージ
// ------------------------------------------------------------
void BULLET::Activate(BULLET_MANAGER* pManager, GAME_OBJECT* pOwner, const VECTOR3& position, const VECTOR3& direction, float damage)
{
    if (pManager == nullptr) return;

    m_pBulletManager = pManager;
    m_pOwner = pOwner;

    m_position = position;
    m_direction = NormalizeVec3(direction, VECTOR3(0.0f, 0.0f, 1.0f));

    // ─── 進行方向へ向ける
    m_rotation.y = atan2f(m_direction.x, m_direction.z);
    m_rotation.x = -asinf(ClampFloat(m_direction.y, -1.0f, 1.0f));
    m_rotation.z = 0.0f;

    m_lifeTimer = BULLET_LIFE_TIME;
    m_damage = damage;

    // ─── 撃った側の陣営に合わせる
    if (pOwner != nullptr && pOwner->GetGameObjectType() == OBJECT_TYPE_ENEMY)
    {
        m_gameObjectType = OBJECT_TYPE_ENEMY_BULLET;
    }
    else
    {
        m_gameObjectType = OBJECT_TYPE_PLAYER_BULLET;
    }

    m_bActive = true;
}

// ------------------------------------------------------------
// Deactivate
// 待機に戻す
// 引数：なし
// ------------------------------------------------------------
void BULLET::Deactivate()
{
    WEAPON::Deactivate();
    m_lifeTimer = 0.0f;
}
