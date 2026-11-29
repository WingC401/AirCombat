// ============================================================
// Camera.h
// CAMERA クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

class CAMERA : public GAME_OBJECT
{
private:
	XMMATRIX m_projection;
	XMMATRIX m_view;

	VECTOR3 m_target{ 0.0f, 0.0f, 0.0f };
	VECTOR3 m_up{ 0.0f, 0.0f, 0.0f };

	GAME_OBJECT* m_pFollowTarget = nullptr; // 後ろから追いかける相手

	// ─── 揺れ
	float   m_shakeStrength = 0.0f;
	float   m_shakeTime     = 0.0f;
	float   m_shakeTimer    = 0.0f;
	VECTOR3 m_shakeOffset{ 0.0f, 0.0f, 0.0f }; // このフレームの、カメラのずれ

	// ─── 揺れを進めて、このフレームのずれを決める
	void ShakeUpdate();

public:
	CAMERA(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_NONE; }

	void Initialize();

	// ─── このオブジェクトが視点になる
	bool IsViewPoint() const override { return true; }
	void Finalize();
	void Update();
	void Draw();

	// ─── position が画面に映っているかを調べる
	bool GetScreenPosition(const VECTOR3& position, XMFLOAT2& screenPosition) const;

	XMMATRIX GetViewMatrix() const       { return m_view; }
	XMMATRIX GetProjectionMatrix() const { return m_projection; }

	VECTOR3 GetTarget() const                { return m_target; }
	void    SetTarget(const VECTOR3& target) { m_target = target; }

	VECTOR3 GetUp() const { return m_up; }

	void SetFollowTarget(GAME_OBJECT* pTarget) { m_pFollowTarget = pTarget; }

	// ─── カメラを揺らす
	void Shake(float strength, float time);

	void CameraControl();

	void TitleSceneUpdate();
};