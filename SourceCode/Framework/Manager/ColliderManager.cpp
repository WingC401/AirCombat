// ============================================================
// ColliderManager.cpp
// COLLIDER_MANAGER クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "ColliderManager.h"
#include "Framework\Collision\Collider.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"
#include <unordered_set> 
#include <cmath>

// ------------------------------------------------------------
// BuildObbAxes
// OBB のローカル X/Y/Z 軸をワールド空間に変換
// 引数：pC - コライダー
//        axes - 軸
// ------------------------------------------------------------
inline void COLLIDER_MANAGER::BuildObbAxes(const COLLIDER* pC, VECTOR3 axes[3]) const
{
    if (pC == nullptr) return;

    const VECTOR3 lRot = pC->GetColliderRotation();

    axes[0] = RotateByEuler(VECTOR3(1.0f, 0.0f, 0.0f), lRot); // ローカルX
    axes[1] = RotateByEuler(VECTOR3(0.0f, 1.0f, 0.0f), lRot); // ローカルY
    axes[2] = RotateByEuler(VECTOR3(0.0f, 0.0f, 1.0f), lRot); // ローカルZ
}

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void COLLIDER_MANAGER::Initialize()
{
    m_collideObjectList.clear();
    m_prevCollideObjectList.clear();
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void COLLIDER_MANAGER::Finalize()
{
    ClearList();
}

// ------------------------------------------------------------
// ClearList
// 一覧を空にする
// 引数：なし
// ------------------------------------------------------------
void COLLIDER_MANAGER::ClearList()
{
    m_collideObjectList.clear();
    m_prevCollideObjectList.clear();
}

// ------------------------------------------------------
// 3D 衝突判定ヘルパー
// ------------------------------------------------------

// ------------------------------------------------------------
// ObbVsObb
// OBB vs OBB
// 引数：pC1 - 1 つ目のコライダー
//        pC2 - 2 つ目のコライダー
// ------------------------------------------------------------
bool COLLIDER_MANAGER::ObbVsObb(const COLLIDER* pC1, const COLLIDER* pC2) const
{
    if (pC1 == nullptr || pC2 == nullptr) return false;

    const VECTOR3 C1 = pC1->GetColliderPosition();
    const VECTOR3 C2 = pC2->GetColliderPosition();

    const VECTOR3 lSize1 = pC1->GetColliderSize();
    const VECTOR3 lSize2 = pC2->GetColliderSize();

    const float lE1[3] = {
        lSize1.x * 0.5f,
        lSize1.y * 0.5f,
        lSize1.z * 0.5f
    };
    const float lE2[3] = {
        lSize2.x * 0.5f,
        lSize2.y * 0.5f,
        lSize2. z * 0.5f
    };

    VECTOR3 lA[3];
    VECTOR3 lB[3];
    BuildObbAxes(pC1, lA);
    BuildObbAxes(pC2, lB);

    float lR[3][3];
    float lAbsR[3][3];
    const float EPSILON = 1e-5f;

    for (int lI = 0; lI < 3; ++lI)
    {
        for (int lJ = 0; lJ < 3; ++lJ)
        {
            lR[lI][lJ] = lA[lI] * lB[lJ];
            lAbsR[lI][lJ] = std::fabs(lR[lI][lJ]) + EPSILON;
        }
    }

    // ─── C2 - C1 を Box1 のローカル座標系で表現
    const VECTOR3 lTWorld = C2 - C1;
    float lT[3] = {
        lTWorld * lA[0],
        lTWorld * lA[1],
        lTWorld * lA[2]
    };

    float lRa, lRb;

    // ─── 1) A0, A1, A2 軸
    lRa = lE1[0];
    lRb = lE2[0] * lAbsR[0][0] + lE2[1] * lAbsR[0][1] + lE2[2] * lAbsR[0][2];
    if (std::fabs(lT[0]) > lRa + lRb) return false;

    lRa = lE1[1];
    lRb = lE2[0] * lAbsR[1][0] + lE2[1] * lAbsR[1][1] + lE2[2] * lAbsR[1][2];
    if (std::fabs(lT[1]) > lRa + lRb) return false;

    lRa = lE1[2];
    lRb = lE2[0] * lAbsR[2][0] + lE2[1] * lAbsR[2][1] + lE2[2] * lAbsR[2][2];
    if (std::fabs(lT[2]) > lRa + lRb) return false;

    // ─── 2) B0, B1, B2 軸
    lRa = lE1[0] * lAbsR[0][0] + lE1[1] * lAbsR[1][0] + lE1[2] * lAbsR[2][0];
    lRb = lE2[0];
    if (std::fabs(lT[0] * lR[0][0] + lT[1] * lR[1][0] + lT[2] * lR[2][0]) > lRa + lRb) return false;

    lRa = lE1[0] * lAbsR[0][1] + lE1[1] * lAbsR[1][1] + lE1[2] * lAbsR[2][1];
    lRb = lE2[1];
    if (std::fabs(lT[0] * lR[0][1] + lT[1] * lR[1][1] + lT[2] * lR[2][1]) > lRa + lRb) return false;

    lRa = lE1[0] * lAbsR[0][2] + lE1[1] * lAbsR[1][2] + lE1[2] * lAbsR[2][2];
    lRb = lE2[2];
    if (std::fabs(lT[0] * lR[0][2] + lT[1] * lR[1][2] + lT[2] * lR[2][2]) > lRa + lRb) return false;

    // ─── 3) A × B

    // L = A0 x B0
    lRa = lE1[1] * lAbsR[2][0] + lE1[2] * lAbsR[1][0];
    lRb = lE2[1] * lAbsR[0][2] + lE2[2] * lAbsR[0][1];
    if (std::fabs(lT[2] * lR[1][0] - lT[1] * lR[2][0]) > lRa + lRb) return false;

    // L = A0 x B1
    lRa = lE1[1] * lAbsR[2][1] + lE1[2] * lAbsR[1][1];
    lRb = lE2[0] * lAbsR[0][2] + lE2[2] * lAbsR[0][0];
    if (std::fabs(lT[2] * lR[1][1] - lT[1] * lR[2][1]) > lRa + lRb) return false;

    // L = A0 x B2
    lRa = lE1[1] * lAbsR[2][2] + lE1[2] * lAbsR[1][2];
    lRb = lE2[0] * lAbsR[0][1] + lE2[1] * lAbsR[0][0];
    if (std::fabs(lT[2] * lR[1][2] - lT[1] * lR[2][2]) > lRa + lRb) return false;

    // L = A1 x B0
    lRa = lE1[0] * lAbsR[2][0] + lE1[2] * lAbsR[0][0];
    lRb = lE2[1] * lAbsR[1][2] + lE2[2] * lAbsR[1][1];
    if (std::fabs(lT[0] * lR[2][0] - lT[2] * lR[0][0]) > lRa + lRb) return false;

    // L = A1 x B1
    lRa = lE1[0] * lAbsR[2][1] + lE1[2] * lAbsR[0][1];
    lRb = lE2[0] * lAbsR[1][2] + lE2[2] * lAbsR[1][0];
    if (std::fabs(lT[0] * lR[2][1] - lT[2] * lR[0][1]) > lRa + lRb) return false;

    // L = A1 x B2
    lRa = lE1[0] * lAbsR[2][2] + lE1[2] * lAbsR[0][2];
    lRb = lE2[0] * lAbsR[1][1] + lE2[1] * lAbsR[1][0];
    if (std::fabs(lT[0] * lR[2][2] - lT[2] * lR[0][2]) > lRa + lRb) return false;

    // L = A2 x B0
    lRa = lE1[0] * lAbsR[1][0] + lE1[1] * lAbsR[0][0];
    lRb = lE2[1] * lAbsR[2][2] + lE2[2] * lAbsR[2][1];
    if (std::fabs(lT[1] * lR[0][0] - lT[0] * lR[1][0]) > lRa + lRb) return false;

    // L = A2 x B1
    lRa = lE1[0] * lAbsR[1][1] + lE1[1] * lAbsR[0][1];
    lRb = lE2[0] * lAbsR[2][2] + lE2[2] * lAbsR[2][0];
    if (std::fabs(lT[1] * lR[0][1] - lT[0] * lR[1][1]) > lRa + lRb) return false;

    // L = A2 x B2
    lRa = lE1[0] * lAbsR[1][2] + lE1[1] * lAbsR[0][2];
    lRb = lE2[0] * lAbsR[2][1] + lE2[1] * lAbsR[2][0];
    if (std::fabs(lT[1] * lR[0][2] - lT[0] * lR[1][2]) > lRa + lRb) return false;

    // ─── すべての軸で分離が見つからなかった → 交差
    return true;
}

// ------------------------------------------------------------
// FindPairIndex
// ペア管理
// 引数：pA - 1 つ目のオブジェクト
//        pB - 2 つ目のオブジェクト
// ------------------------------------------------------------
int COLLIDER_MANAGER::FindPairIndex(GAME_OBJECT* pA, GAME_OBJECT* pB) const
{
    if (pA == nullptr || pB == nullptr) return -1;

    for (size_t lI = 0; lI + 1 < m_collideObjectList.size(); lI += 2)
    {
        if ((m_collideObjectList[lI] == pA && m_collideObjectList[lI + 1] == pB) ||
            (m_collideObjectList[lI] == pB && m_collideObjectList[lI + 1] == pA))
        {
            return static_cast<int>(lI);
        }
    }
    return -1;
}

// ------------------------------------------------------------
// PushPairNormalized
// 当たっている組を、順番をそろえて記録する
// 引数：pX - X の受け取り先
//        pY - Y の受け取り先
// ------------------------------------------------------------
void COLLIDER_MANAGER::PushPairNormalized(GAME_OBJECT* pX, GAME_OBJECT* pY)
{
    if (pX == nullptr || pY == nullptr) return;

    // ─── 常にポインタの小さい方を先にすることで順不同を吸収
    GAME_OBJECT* lA = (pX < pY) ? pX : pY;
    GAME_OBJECT* lB = (pX < pY) ? pY : pX;

    if (FindPairIndex(lA, lB) >= 0)
        return;

    m_collideObjectList.push_back(lA);
    m_collideObjectList.push_back(lB);
}

// ------------------------------------------------------------
// PairExistsIn
// その組が一覧の中にあるか
// 引数：flatList - 結果を入れる一覧
//        pA - 1 つ目のオブジェクト
//        pB - 2 つ目のオブジェクト
// ------------------------------------------------------------
bool COLLIDER_MANAGER::PairExistsIn(
    const std::vector<GAME_OBJECT*>& flatList,
    GAME_OBJECT* pA, GAME_OBJECT* pB) const
{
    if (pA == nullptr || pB == nullptr) return false;

    for (size_t lI = 0; lI + 1 < flatList.size(); lI += 2)
    {
        GAME_OBJECT* lX = flatList[lI];
        GAME_OBJECT* lY = flatList[lI + 1];

        if (lX == nullptr || lY == nullptr) continue;

        if ((lX == pA && lY == pB) || (lX == pB && lY == pA))
        {
            return true;
        }
    }
    return false;
}

// ------------------------------------------------------------
// CanCollide
// Update：シーンからコライダーを集めて3D判定
// 種類の組み合わせとして、当たり判定の対象になるか
// 引数：typeA - 1 つ目のオブジェクトの種類
//        typeB - 2 つ目のオブジェクトの種類
// ------------------------------------------------------------
static bool CanCollide(GAME_OBJECT::GAME_OBJECT_TYPE typeA, GAME_OBJECT::GAME_OBJECT_TYPE typeB)
{
    // ─── 同じ種類同士は判定しない
    if (typeA == typeB) return false;

    // ─── 種類なし・エフェクトは判定しない
    if (typeA == GAME_OBJECT::OBJECT_TYPE_NONE || typeB == GAME_OBJECT::OBJECT_TYPE_NONE) return false;
    if (typeA == GAME_OBJECT::OBJECT_TYPE_EFFECT || typeB == GAME_OBJECT::OBJECT_TYPE_EFFECT) return false;

    // ─── 自分の陣営の弾には当たらない
    if ((typeA == GAME_OBJECT::OBJECT_TYPE_PLAYER && typeB == GAME_OBJECT::OBJECT_TYPE_PLAYER_BULLET) ||
        (typeA == GAME_OBJECT::OBJECT_TYPE_PLAYER_BULLET && typeB == GAME_OBJECT::OBJECT_TYPE_PLAYER))
    {
        return false;
    }
    if ((typeA == GAME_OBJECT::OBJECT_TYPE_ENEMY && typeB == GAME_OBJECT::OBJECT_TYPE_ENEMY_BULLET) ||
        (typeA == GAME_OBJECT::OBJECT_TYPE_ENEMY_BULLET && typeB == GAME_OBJECT::OBJECT_TYPE_ENEMY))
    {
        return false;
    }

    // ─── 弾同士は判定しない
    if ((typeA == GAME_OBJECT::OBJECT_TYPE_PLAYER_BULLET && typeB == GAME_OBJECT::OBJECT_TYPE_ENEMY_BULLET) ||
        (typeA == GAME_OBJECT::OBJECT_TYPE_ENEMY_BULLET && typeB == GAME_OBJECT::OBJECT_TYPE_PLAYER_BULLET))
    {
        return false;
    }

    return true;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void COLLIDER_MANAGER::Update()
{
    if (m_pCurrentScene == nullptr) return;

    GAME_OBJECT_MANAGER* lGameObjectManager = m_pCurrentScene->GetGameObjectManager();
    if (lGameObjectManager == nullptr) return;

    const std::list<GAME_OBJECT*> lObjects = lGameObjectManager->GetGameObjectList();
    const std::unordered_set<GAME_OBJECT*> lAlive(lObjects.begin(), lObjects.end());

    // ─── 前フレームのペアから、すでに解放されたオブジェクトを含むものを取り除く
    m_prevCollideObjectList.clear();
    for (size_t lI = 0; lI + 1 < m_collideObjectList.size(); lI += 2)
    {
        GAME_OBJECT* lA = m_collideObjectList[lI];
        GAME_OBJECT* lB = m_collideObjectList[lI + 1];
        if (lAlive.count(lA) != 0 && lAlive.count(lB) != 0)
        {
            m_prevCollideObjectList.push_back(lA);
            m_prevCollideObjectList.push_back(lB);
        }
    }
    m_collideObjectList.clear();

    // ─── 有効なコライダーを持つオブジェクトを集める
    struct COLLIDER_ENTRY
    {
        GAME_OBJECT* object = nullptr;
        COLLIDER* collider = nullptr;
    };
    std::vector<COLLIDER_ENTRY> lEntries;

    for (GAME_OBJECT* lObj : lObjects)
    {
        if (lObj == nullptr) continue;
        if (lObj->GetDestroyFlag()) continue;

        COLLIDER* lCol = lObj->GetComponent<COLLIDER>();
        if (lCol == nullptr) continue;
        // ─── 未使用の弾などはコライダーを無効にしてあるので除く
        if (!lCol->IsEnable()) continue;

        lEntries.push_back(COLLIDER_ENTRY{ lObj, lCol });
    }

    // ─── 総当たりで判定
    const size_t lCount = lEntries.size();
    for (size_t lI = 0; lI + 1 < lCount; ++lI)
    {
        COLLIDER_ENTRY& lE1 = lEntries[lI];
        for (size_t lJ = lI + 1; lJ < lCount; ++lJ)
        {
            COLLIDER_ENTRY& lE2 = lEntries[lJ];

            if (!CanCollide(lE1.object->GetGameObjectType(), lE2.object->GetGameObjectType())) continue;

            if (ObbVsObb(lE1.collider, lE2.collider))
            {
                PushPairNormalized(lE1.object, lE2.object);
            }
        }
    }

    // ─── Enter: 今フレームにあって前フレームに無いペア
    for (size_t lI = 0; lI + 1 < m_collideObjectList.size(); lI += 2)
    {
        GAME_OBJECT* lA = m_collideObjectList[lI];
        GAME_OBJECT* lB = m_collideObjectList[lI + 1];
        if (!PairExistsIn(m_prevCollideObjectList, lA, lB))
        {
            if (lA) lA->OnCollisionEnter(lB);
            if (lB) lB->OnCollisionEnter(lA);
        }
    }

    // ─── Exit: 前フレームにあって今フレームに無いペア
    for (size_t lI = 0; lI + 1 < m_prevCollideObjectList.size(); lI += 2)
    {
        GAME_OBJECT* lA = m_prevCollideObjectList[lI];
        GAME_OBJECT* lB = m_prevCollideObjectList[lI + 1];
        if (!PairExistsIn(m_collideObjectList, lA, lB))
        {
            if (lA) lA->OnCollisionExit(lB);
            if (lB) lB->OnCollisionExit(lA);
        }
    }
}

