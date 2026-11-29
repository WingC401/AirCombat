// ============================================================
// Weapon.h
// WEAPON クラスの宣言
// 撃ち出すものの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

// ─── 撃ち出すものの基底クラス
class WEAPON : public GAME_OBJECT
{
protected:
	GAME_OBJECT* m_pOwner = nullptr; // 撃った本人

	VECTOR3 m_direction{ 0.0f, 0.0f, 1.0f }; // 進行方向

	float m_damage = 0.0f; // 当たったときに与えるダメージ

	bool m_bActive = false; // 使われている最中か

public:
	WEAPON(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) {}

	// ─── 待機に戻す
	virtual void Deactivate()
	{
		m_bActive = false;
		m_pOwner = nullptr;
	}

	bool IsActive() const override { return m_bActive; }

	VECTOR3      GetDirection() const { return m_direction; }
};
