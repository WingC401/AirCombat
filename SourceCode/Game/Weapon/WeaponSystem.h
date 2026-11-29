// ============================================================
// WeaponSystem.h
// WEAPON_SYSTEM クラスの宣言
// 機体の武器の残りと補充を管理するコンポーネント。
// プレイヤーと敵の両方が使う
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Component.h"
#include "Framework\Math\Vector3.h"

class MISSILE_MANAGER;
class BULLET_MANAGER;
class FLARE_MANAGER;

// ─── 機体の武器をまとめたコンポーネント
class WEAPON_SYSTEM : public COMPONENT
{
public:
	static constexpr int   WEAPON_SLOT_MAX   = 8;     // 1 種類の武器に持てる枠の数の上限
	static constexpr float WEAPON_NO_RELOAD  = -1.0f; // 補充時間にこの値を渡すと、使った枠は補充されない
	static constexpr float WEAPON_GUN_OFFSET = 1.5f;  // マシンガンの弾を出す位置

private:
	// ─── 弾を出すためのマネージャ
	MISSILE_MANAGER* m_pMissileManager = nullptr;
	BULLET_MANAGER*  m_pBulletManager  = nullptr;
	FLARE_MANAGER*   m_pFlareManager   = nullptr;

	// ─── ミサイル: 枠の数、補充時間、ダメージ、出す位置
	int   m_missileSlot        = 0;
	float m_missileReloadTime  = 0.0f;
	float m_missileDamage      = 0.0f;
	float m_missileSideOffset  = 0.0f;
	float m_missileFrontOffset = 0.0f;

	// ─── マシンガン: 撃つ間隔、ダメージ、次に撃てるまでの残り時間
	float m_gunInterval = 0.0f;
	float m_gunDamage   = 0.0f;
	float m_gunTimer    = 0.0f;

	// ─── フレア: 枠の数、補充時間
	int   m_flareSlot       = 0;
	float m_flareReloadTime = 0.0f;

	// ─── 枠ごとの、補充が終わるまでの残り時間
	float m_missileTimer[WEAPON_SLOT_MAX] = {};
	float m_flareTimer[WEAPON_SLOT_MAX]   = {};

	static int   CountReady(const float* pTimers, int slot);
	static float GetReloadRate(float timer, float reloadTime);

public:
	WEAPON_SYSTEM(GAME_OBJECT* pOwner) : COMPONENT(pOwner) {}

	void Initialize() override;
	void Update()     override;

	// ─── 武器の設定
	void SetMissile(int slot, float reloadTime, float damage, float sideOffset, float frontOffset);
	void SetGun(float interval, float damage);
	void SetFlare(int slot, float reloadTime);

	void ReloadAll();

	bool FireMissile(GAME_OBJECT* pTarget);
	bool FireGun();
	bool UseFlare(const VECTOR3& velocity);

	// ─── 枠の数と、今すぐ使える数
	int GetMissileSlot() const  { return m_missileSlot; }
	int GetFlareSlot() const    { return m_flareSlot; }
	int GetMissileCount() const { return CountReady(m_missileTimer, m_missileSlot); }
	int GetFlareCount() const   { return CountReady(m_flareTimer, m_flareSlot); }

	// ─── slot 番の枠の、補充の進み具合
	float GetMissileReloadRate(int slot) const;
	float GetFlareReloadRate(int slot) const;
};
