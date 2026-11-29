// ============================================================
// BulletManager.cpp
// BULLET_MANAGER クラスの実装
// マシンガンの弾をまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "BulletManager.h"

#include "Framework\Graphics\Renderer.h"
#include "Game\Enemy\EnemyManager.h"

#include "Framework\CoreClass\Scene.h"

#include "Game\Weapon\Bullet.h"

#include <string.h>

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::Initialize()
{
    CreateSphereMesh();
    CreateInstanceBuffer();
    CreateInstancedShader();

    if (m_pCurrentScene == nullptr) return;

    // ─── 先にまとめて生成し、未使用の状態で待機させる
    CreatePool(BULLET_MAX);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::Finalize()
{
    // ─── 弾の本体はシーンが解放する
    ClearPool();
    m_pEnemyManager = nullptr;

    if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
    if (m_pInstanceBuffer != nullptr) { m_pInstanceBuffer->Release(); m_pInstanceBuffer = nullptr; }
    if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
    if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
    if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::Update()
{
    // ─── 敵のマネージャは後から追加されるので、まだ持っていなければここで取得する
    if (m_pEnemyManager == nullptr && m_pCurrentScene != nullptr)
    {
        m_pEnemyManager = m_pCurrentScene->GetManager<ENEMY_MANAGER>();
    }
}

// ------------------------------------------------------------
// CreateSphereMesh
// 半径 1、長さ 1 の球のメッシュを作る
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::CreateSphereMesh()
{
    // ─── 半径 1、長さ 1 の球。太さと長さは描画時のスケールで決める
    std::vector<VERTEX_3D> lVertices;
    lVertices.reserve(SPHERE_SLICE * SPHERE_STACK * 12);

    // ─── 球の表面の点
    auto lGetPoint = [](int stack, int slice)
    {
        const float lPhi = XM_PI * stack / SPHERE_STACK;
        const float lTheta = XM_2PI * slice / SPHERE_SLICE;
        return XMFLOAT3(sinf(lPhi) * cosf(lTheta), sinf(lPhi) * sinf(lTheta), -0.5f * cosf(lPhi));
    };

    // ─── 三角形を 1 枚追加する。カリングで消えないよう、表向きと裏向きの両方を入れる
    auto lAddTriangle = [&lVertices](const XMFLOAT3& a, const XMFLOAT3& b, const XMFLOAT3& c)
    {
        VERTEX_3D lVertex{};
        lVertex.diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
        lVertex.texCoord = XMFLOAT2(0.0f, 0.0f);

        const XMFLOAT3 lOrder[6] = { a, b, c, a, c, b };
        for (const XMFLOAT3& lPosition : lOrder)
        {
            lVertex.position = lPosition;
            lVertex.normal = lPosition;
            lVertices.push_back(lVertex);
        }
    };

    for (int lStack = 0; lStack < SPHERE_STACK; lStack++)
    {
        for (int lSlice = 0; lSlice < SPHERE_SLICE; lSlice++)
        {
            const XMFLOAT3 lP00 = lGetPoint(lStack, lSlice);
            const XMFLOAT3 lP01 = lGetPoint(lStack, lSlice + 1);
            const XMFLOAT3 lP10 = lGetPoint(lStack + 1, lSlice);
            const XMFLOAT3 lP11 = lGetPoint(lStack + 1, lSlice + 1);

            lAddTriangle(lP00, lP10, lP11);
            lAddTriangle(lP00, lP11, lP01);
        }
    }

    m_vertexCount = static_cast<int>(lVertices.size());

    // ─── 頂点バッファ生成
    D3D11_BUFFER_DESC lBd{};
    lBd.Usage = D3D11_USAGE_DEFAULT;
    lBd.ByteWidth = static_cast<UINT>(sizeof(VERTEX_3D) * lVertices.size());
    lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    lBd.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA lSd{};
    lSd.pSysMem = lVertices.data();

    RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);
}

// ------------------------------------------------------------
// CreateInstanceBuffer
// 弾ごとのデータを入れるバッファを作る
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::CreateInstanceBuffer()
{
    // ─── 毎フレーム書き換えるので、書き込みできる設定にする
    D3D11_BUFFER_DESC lBd{};
    lBd.Usage = D3D11_USAGE_DYNAMIC;
    lBd.ByteWidth = sizeof(BULLET_INSTANCE) * BULLET_MAX;
    lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pInstanceBuffer);
}

// ------------------------------------------------------------
// CreateInstancedShader
// インスタンス描画用のシェーダーと入力レイアウトを作る
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::CreateInstancedShader()
{
	RENDERER::CreateVertexShaderInstanced(&m_pVertexShader, &m_pVertexLayout,
		"shader\\bulletInstancedVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\bulletInstancedPS.cso");
}

// ------------------------------------------------------------
// Spawn
// 弾を撃つ
// 引数：pOwner - 持ち主
//        position - 位置
//        direction - 向き
//        damage - 与えるダメージ
// ------------------------------------------------------------
BULLET* BULLET_MANAGER::Spawn(GAME_OBJECT* pOwner, const VECTOR3& position, const VECTOR3& direction, float damage)
{
    // ─── 未使用の弾を探す
    BULLET* lBullet = FindFree();
    if (lBullet == nullptr) return nullptr;

    lBullet->Activate(this, pOwner, position, direction, damage);
    return lBullet;
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void BULLET_MANAGER::Draw()
{
    if (m_pVertexBuffer == nullptr || m_pInstanceBuffer == nullptr) return;
    if (m_pVertexShader == nullptr || m_pVertexLayout == nullptr || m_pPixelShader == nullptr) return;

    // ─── 飛んでいる弾の描画データを集める
    BULLET_INSTANCE lInstances[BULLET_MAX];
    int lInstanceCount = 0;

    for (BULLET* lBullet : m_poolList)
    {
        if (lBullet == nullptr) continue;
        if (!lBullet->IsActive()) continue;
        if (lInstanceCount >= BULLET_MAX) break;

        const VECTOR3 lPosition = lBullet->GetPosition();
        const VECTOR3 lRotation = lBullet->GetRotation();

        // ─── 球を進行方向に引き延ばす
        XMMATRIX lWorld, lScale, lRot, lTrans;
        lScale = XMMatrixScaling(BULLET::BULLET_RADIUS, BULLET::BULLET_RADIUS, BULLET::BULLET_LENGTH);
        lRot = XMMatrixRotationRollPitchYaw(lRotation.x, lRotation.y, 0.0f);
        lTrans = XMMatrixTranslation(lPosition.x, lPosition.y, lPosition.z);
        lWorld = lScale * lRot * lTrans;

        // ─── シェーダー側で 4 行をそのまま行列に組み直すので、転置しないで渡す
        XMStoreFloat4x4(&lInstances[lInstanceCount].world, lWorld);

        // ─── 敵の弾は赤っぽく、自分の弾は黄色っぽくする
        if (lBullet->GetGameObjectType() == GAME_OBJECT::OBJECT_TYPE_ENEMY_BULLET)
        {
            lInstances[lInstanceCount].color = XMFLOAT4(2.5f, 0.8f, 0.5f, 1.0f);
        }
        else
        {
            lInstances[lInstanceCount].color = XMFLOAT4(2.5f, 2.0f, 0.8f, 1.0f);
        }

        lInstanceCount++;
    }

    if (lInstanceCount == 0) return;

    // ─── 弾ごとのデータをバッファへ書き込む
    D3D11_MAPPED_SUBRESOURCE lMsr{};
    HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pInstanceBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
    if (FAILED(lHr) || lMsr.pData == nullptr) return;

    memcpy(lMsr.pData, lInstances, sizeof(BULLET_INSTANCE) * lInstanceCount);

    RENDERER::GetDeviceContext()->Unmap(m_pInstanceBuffer, 0);

    // ─── 入力レイアウト設定
    RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

    // ─── シェーダ設定
    RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
    RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

    // ─── このシェーダーはライトを見る。弾は光って見せたいので、ライトを切って色をそのまま出す
    LIGHT lLight{};
    lLight.enable = false;
    RENDERER::SetLight(lLight);

    // ─── マテリアル設定
    MATERIAL lMaterial{};
    lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
    lMaterial.textureEnable = false;
    RENDERER::SetMaterial(lMaterial);

    // ─── 頂点バッファ設定
    ID3D11Buffer* lBuffers[2] = { m_pVertexBuffer, m_pInstanceBuffer };
    UINT lStrides[2] = { sizeof(VERTEX_3D), sizeof(BULLET_INSTANCE) };
    UINT lOffsets[2] = { 0, 0 };
    RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 2, lBuffers, lStrides, lOffsets);

    // ─── プリミティブトポロジ設定
    RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    // ─── 全弾を 1 回の描画命令でまとめて描く
    RENDERER::GetDeviceContext()->DrawInstanced(m_vertexCount, lInstanceCount, 0, 0);
}
