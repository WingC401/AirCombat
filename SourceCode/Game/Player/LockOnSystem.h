// ============================================================
// LockOnSystem.h
// LOCK_ON_SYSTEM クラスの宣言
// ロックオンする敵を決めるコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"
#include "Framework\CoreClass\Component.h"

class SCENE;
class CAMERA;
class ENEMY;
class ENEMY_MANAGER;

// ─── ロックオンする敵を決めるコンポーネント
class LOCK_ON_SYSTEM : public COMPONENT
{
public:
	// ─── ミサイルが追える距離と角度
	static constexpr float LOCK_ON_RANGE = 400.0f;
	static constexpr float LOCK_ON_ANGLE = XMConvertToRadians(30.0f);

private:
	SCENE*         m_pScene        = nullptr;
	CAMERA*        m_pCamera       = nullptr;
	ENEMY_MANAGER* m_pEnemyManager = nullptr;

	ENEMY* m_pTarget = nullptr; // ロックオンしている敵
	bool   m_bForced = false;   // 自動モードで決められた相手を使うか

	bool IsOnScreen(const ENEMY* pEnemy, float& centerDistance) const;
	bool CanHome(const ENEMY* pEnemy) const;

public:
	LOCK_ON_SYSTEM(GAME_OBJECT* pOwner) : COMPONENT(pOwner) {}

	void Initialize() override;
	void Update()     override;

	void ChangeTarget(int direction);
	void ClearTarget() { m_pTarget = nullptr; }

	// ─── 自動モードでは、AI が追っている敵をロックオンする
	void SetForcedTarget(ENEMY* pTarget) { m_pTarget = pTarget; m_bForced = true; }
	void ReleaseForcedTarget()           { m_bForced = false; }

	ENEMY* GetTarget() const        { return m_pTarget; }
	ENEMY* GetMissileTarget() const { return CanHome(m_pTarget) ? m_pTarget : nullptr; }
};
