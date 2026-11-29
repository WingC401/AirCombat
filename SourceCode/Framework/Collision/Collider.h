// ============================================================
// Collider.h
// COLLIDER クラスの宣言
// OBB の当たり判定のコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Framework\CoreClass\Component.h"
#include "Framework\Math\Vector3.h"

class COLLIDER : public COMPONENT
{
private:
	VECTOR3 m_colliderPosition;
	VECTOR3 m_colliderRotation;
	VECTOR3 m_colliderSize = VECTOR3(1.0f, 1.0f, 1.0f);

	bool m_bEnable = true;

	void    DebugDrawLine3D(const VECTOR3& from, const VECTOR3& to, const VECTOR3& color);
	void    DrawOBB(const VECTOR3& center, const VECTOR3& size, const VECTOR3& rotation, const VECTOR3& color);

public:
	COLLIDER(GAME_OBJECT* pOwner) : COMPONENT(pOwner) {}
	~COLLIDER() override = default;

	VECTOR3 GetColliderPosition() const { return m_colliderPosition; }
	VECTOR3 GetColliderRotation() const { return m_colliderRotation; }

	void    SetColliderSize(const VECTOR3& size) { m_colliderSize = size; }
	VECTOR3 GetColliderSize() const              { return m_colliderSize; }

	void SetEnable(bool bEnable) { m_bEnable = bEnable; }
	bool IsEnable() const        { return m_bEnable; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;
};
