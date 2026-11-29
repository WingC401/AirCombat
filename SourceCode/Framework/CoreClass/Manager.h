// ============================================================
// Manager.h
// MANAGER クラスの宣言
// シーンが持つマネージャの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObjectLayer.h"

class SCENE;

// ─── シーンが持つマネージャの基底クラス
class MANAGER
{
protected:
    SCENE* m_pCurrentScene = nullptr;

    int m_drawLayer = LAYER_FIELD; // Draw を呼んでもらうレイヤー

public:
    MANAGER() = default;
    MANAGER(SCENE* pScene) : m_pCurrentScene(pScene) {}
    virtual ~MANAGER() {}

    virtual void Initialize()         {};
    virtual void Finalize()           {};
    virtual void Update()             {};
    virtual void LateUpdate()         {};
    virtual void Draw()               {};
    virtual void DrawLayer(int layer) { if (layer == m_drawLayer) Draw(); }
};
