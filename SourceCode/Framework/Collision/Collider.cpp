// ============================================================
// Collider.cpp
// COLLIDER クラスの実装
// OBB の当たり判定のコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#include "Collider.h"
#include "Framework\CoreClass\GameObject.h"
#include "Framework\Graphics\Renderer.h"
#include <cmath>

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void COLLIDER::Initialize()
{

}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void COLLIDER::Finalize()
{
    m_pOwnerObject = nullptr;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void COLLIDER::Update()
{
	if (m_pOwnerObject != nullptr)
	{
		m_colliderPosition = m_pOwnerObject->GetPosition();
		m_colliderRotation = m_pOwnerObject->GetRotation();
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void COLLIDER::Draw()
{
#ifdef _DEBUG
	RENDERER::SetWorldMatrix(XMMatrixIdentity());
	DrawOBB(m_colliderPosition, m_colliderSize, m_colliderRotation, VECTOR3(1.0f, 0.0f, 0.0f));
#endif
}

// ------------------------------------------------------------
// DebugDrawLine3D
// デバッグ用の線を、3D 空間に描く
// 引数：from - 始点
//        to - 終点
//        color - 色
// ------------------------------------------------------------
void COLLIDER::DebugDrawLine3D(const VECTOR3& from, const VECTOR3& to, const VECTOR3& color)
{
    XMFLOAT3 lP0(from.x, from.y, from.z);
    XMFLOAT3 lP1(to.x, to.y, to.z);
    XMFLOAT4 lCol(color.x, color.y, color.z, 1.0f);

    RENDERER::DrawLine(lP0, lP1, lCol);
}

// ------------------------------------------------------------
// DrawOBB
// 箱の枠線を描く
// 引数：center - 中心の位置
//        size - 大きさ
//        rotation - 回転
//        color - 色
// ------------------------------------------------------------
void COLLIDER::DrawOBB( const VECTOR3& center, const VECTOR3& size, const VECTOR3& rotation, const VECTOR3& color)
{
    if (size.x == 0.0f && size.y == 0.0f && size.z == 0.0f) return;

    VECTOR3 lHalf(
        size.x * 0.5f,
        size.y * 0.5f,
        size.z * 0.5f
    );

    // ─── ローカル頂点
    VECTOR3 lLocal[8] =
    {
        // ─── 手前
        VECTOR3(-lHalf.x, -lHalf.y, -lHalf.z), // 0 左下手前
        VECTOR3(lHalf.x, -lHalf.y, -lHalf.z), // 1 右下手前
        VECTOR3(lHalf.x,  lHalf.y, -lHalf.z), // 2 右上手前
        VECTOR3(-lHalf.x,  lHalf.y, -lHalf.z), // 3 左上手前

        // ─── 奥
        VECTOR3(-lHalf.x, -lHalf.y,  lHalf.z), // 4 左下奥
        VECTOR3(lHalf.x, -lHalf.y,  lHalf.z), // 5 右下奥
        VECTOR3(lHalf.x,  lHalf.y,  lHalf.z), // 6 右上奥
        VECTOR3(-lHalf.x,  lHalf.y,  lHalf.z)  // 7 左上奥
    };

    // ─── 回転→平行移動したワールド座標
    VECTOR3 lV[8];
    for (int lI = 0; lI < 8; ++lI)
    {
        VECTOR3 lR = RotateByEuler(lLocal[lI], rotation);
        lV[lI] = VECTOR3(
            center.x + lR.x,
            center.y + lR.y,
            center.z + lR.z
        );
    }

    // ─── 手前の四角形
    DebugDrawLine3D(lV[0], lV[1], color);
    DebugDrawLine3D(lV[1], lV[2], color);
    DebugDrawLine3D(lV[2], lV[3], color);
    DebugDrawLine3D(lV[3], lV[0], color);

    // ─── 奥の四角形
    DebugDrawLine3D(lV[4], lV[5], color);
    DebugDrawLine3D(lV[5], lV[6], color);
    DebugDrawLine3D(lV[6], lV[7], color);
    DebugDrawLine3D(lV[7], lV[4], color);

    // ─── 側面
    DebugDrawLine3D(lV[0], lV[4], color);
    DebugDrawLine3D(lV[1], lV[5], color);
    DebugDrawLine3D(lV[2], lV[6], color);
    DebugDrawLine3D(lV[3], lV[7], color);
}