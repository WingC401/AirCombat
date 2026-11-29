// ============================================================
// BulletManager.h
// BULLET_MANAGER クラスの宣言
// マシンガンの弾をまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\PoolManager.h"
#include "Framework\Math\Vector3.h"
#include <vector>

class BULLET;
class GAME_OBJECT;
class ENEMY_MANAGER;

// ─── マシンガンの弾をまとめて生成し、使い回す
class BULLET_MANAGER : public POOL_MANAGER<BULLET>
{
private:
    static constexpr int BULLET_MAX = 128; // 同時に飛ばせる弾の数

    // ─── 弾のメッシュの分割数
    static constexpr int SPHERE_SLICE = 10;
    static constexpr int SPHERE_STACK = 6;

    // ─── 弾 1 発ぶんの描画データ
    struct BULLET_INSTANCE
    {
        XMFLOAT4X4 world;
        XMFLOAT4   color;
    };

    ENEMY_MANAGER* m_pEnemyManager = nullptr; // 命中判定で使う敵の一覧

    // ─── 全弾で共有するメッシュ、弾ごとのデータを入れるバッファ、インスタンス描画用のシェーダー
    ID3D11Buffer*       m_pVertexBuffer   = nullptr;
    ID3D11Buffer*       m_pInstanceBuffer = nullptr;
    ID3D11InputLayout*  m_pVertexLayout   = nullptr;
    ID3D11VertexShader* m_pVertexShader   = nullptr;
    ID3D11PixelShader*  m_pPixelShader    = nullptr;
    int                 m_vertexCount     = 0;

    void CreateSphereMesh();
    void CreateInstanceBuffer();
    void CreateInstancedShader();

public:
    BULLET_MANAGER(SCENE* pScene) : POOL_MANAGER<BULLET>(pScene) {}

    void Initialize() override;
    void Finalize()   override;
    void Update()     override;
    void Draw()       override;

    // ─── 弾を撃つ
    BULLET* Spawn(GAME_OBJECT* pOwner, const VECTOR3& position, const VECTOR3& direction, float damage);


    ENEMY_MANAGER* GetEnemyManager() const { return m_pEnemyManager; }
};
