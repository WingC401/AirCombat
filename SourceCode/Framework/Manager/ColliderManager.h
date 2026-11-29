// ============================================================
// ColliderManager.h
// COLLIDER_MANAGER クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Manager.h"
#include "Framework\CoreClass\GameObject.h"
#include <vector>

class COLLIDER;

class COLLIDER_MANAGER : public MANAGER
{
private:
    std::vector<GAME_OBJECT*> m_collideObjectList; // 今フレームの衝突ペア

    std::vector<GAME_OBJECT*> m_prevCollideObjectList; // 前フレームの衝突ペア

private:
    // ─── ペア管理
    int  FindPairIndex(GAME_OBJECT* pA, GAME_OBJECT* pB) const;
    void PushPairNormalized(GAME_OBJECT* pX, GAME_OBJECT* pY);
    bool PairExistsIn(
        const std::vector<GAME_OBJECT*>& flatList,
        GAME_OBJECT* pA, GAME_OBJECT* pB) const;

    // ─── OBB 同士の衝突判定
    bool ObbVsObb(const COLLIDER* pC1, const COLLIDER* pC2) const;

    inline void    BuildObbAxes(const COLLIDER* pC, VECTOR3 axes[3]) const;

public:
    COLLIDER_MANAGER(SCENE* pScene) : MANAGER(pScene) {}
    virtual ~COLLIDER_MANAGER() {}

    void Initialize() override;
    void Finalize()   override;
    void Update()     override; // ← ここで3Dコリジョン判定を行う

    void ClearList();
};
