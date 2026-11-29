// ============================================================
// WeaponSystem.cpp
// WEAPON_SYSTEM クラスの実装
// 機体の武器の残りと補充を管理するコンポーネント。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "WeaponSystem.h"

#include "Framework\CoreClass\GameObject.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Time\GameTime.h"

#include "Game\Weapon\MissileManager.h"
#include "Game\Weapon\BulletManager.h"
#include "Game\Weapon\FlareManager.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void WEAPON_SYSTEM::Initialize()
{
	if (m_pOwnerObject == nullptr) return;

	SCENE* lScene = m_pOwnerObject->GetScene();
	if (lScene == nullptr) return;

	// ─── タイトルなど、マネージャのないシーンでは nullptr
	m_pMissileManager = lScene->GetManager<MISSILE_MANAGER>();
	m_pBulletManager = lScene->GetManager<BULLET_MANAGER>();
	m_pFlareManager = lScene->GetManager<FLARE_MANAGER>();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void WEAPON_SYSTEM::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── マシンガンの撃つ間隔
	if (m_gunTimer > 0.0f)
	{
		m_gunTimer -= lDeltaTime;
	}

	// ─── 使った枠の補充を進める
	for (int lI = 0; lI < m_missileSlot; lI++)
	{
		if (m_missileTimer[lI] > 0.0f)
		{
			m_missileTimer[lI] -= lDeltaTime;
		}
	}

	// ─── フレアは、補充しない設定のときは進めない
	if (m_flareReloadTime < 0.0f) return;

	for (int lI = 0; lI < m_flareSlot; lI++)
	{
		if (m_flareTimer[lI] > 0.0f)
		{
			m_flareTimer[lI] -= lDeltaTime;
		}
	}
}

// ------------------------------------------------------------
// SetMissile
// ミサイルの設定
// 引数：slot - 枠の数
//        reloadTime - 補充時間
//        damage - 1 発のダメージ
//        sideOffset - 出す位置
//        frontOffset - 出す位置
// ------------------------------------------------------------
void WEAPON_SYSTEM::SetMissile(int slot, float reloadTime, float damage, float sideOffset, float frontOffset)
{
	m_missileSlot = (slot < 0) ? 0 : ((slot > WEAPON_SLOT_MAX) ? WEAPON_SLOT_MAX : slot);
	m_missileReloadTime = reloadTime;
	m_missileDamage = damage;
	m_missileSideOffset = sideOffset;
	m_missileFrontOffset = frontOffset;
}

// ------------------------------------------------------------
// SetGun
// マシンガンの設定
// 引数：interval - 撃つ間隔
//        damage - 1 発のダメージ
// ------------------------------------------------------------
void WEAPON_SYSTEM::SetGun(float interval, float damage)
{
	m_gunInterval = interval;
	m_gunDamage = damage;
}

// ------------------------------------------------------------
// SetFlare
// フレアの設定
// 引数：slot - 枠の数
//        reloadTime - 補充時間。WEAPON_NO_RELOAD なら補充しない
// ------------------------------------------------------------
void WEAPON_SYSTEM::SetFlare(int slot, float reloadTime)
{
	m_flareSlot = (slot < 0) ? 0 : ((slot > WEAPON_SLOT_MAX) ? WEAPON_SLOT_MAX : slot);
	m_flareReloadTime = reloadTime;
}

// ------------------------------------------------------------
// ReloadAll
// 全部の枠を、使える状態に戻す
// 引数：なし
// ------------------------------------------------------------
void WEAPON_SYSTEM::ReloadAll()
{
	m_gunTimer = 0.0f;

	for (int lI = 0; lI < WEAPON_SLOT_MAX; lI++)
	{
		m_missileTimer[lI] = 0.0f;
		m_flareTimer[lI] = 0.0f;
	}
}

// ------------------------------------------------------------
// FireMissile
// ミサイルを 1 発撃つ。撃てたら true
// 引数：pTarget - 追いかける相手
// ------------------------------------------------------------
bool WEAPON_SYSTEM::FireMissile(GAME_OBJECT* pTarget)
{
	if (m_pOwnerObject == nullptr) return false;
	if (m_pMissileManager == nullptr) return false;

	// ─── 補充の済んでいる枠を探して、そこから撃つ
	for (int lI = 0; lI < m_missileSlot; lI++)
	{
		if (m_missileTimer[lI] > 0.0f) continue;

		// ─── 枠ごとに、左、右と入れ替えて出す
		const float lSide = (lI % 2 == 0) ? -m_missileSideOffset : m_missileSideOffset;
		const VECTOR3 lForward = m_pOwnerObject->GetForward();
		const VECTOR3 lPosition = m_pOwnerObject->GetPosition()
			+ m_pOwnerObject->GetRight() * lSide + lForward * m_missileFrontOffset;

		if (m_pMissileManager->Spawn(m_pOwnerObject, pTarget, lPosition, lForward, m_missileDamage) == nullptr) return false;

		m_missileTimer[lI] = m_missileReloadTime;
		return true;
	}

	return false;
}

// ------------------------------------------------------------
// FireGun
// マシンガンを撃つ。撃てたら true
// 引数：なし
// ------------------------------------------------------------
bool WEAPON_SYSTEM::FireGun()
{
	if (m_pOwnerObject == nullptr) return false;
	if (m_pBulletManager == nullptr) return false;

	// ─── 前の 1 発から間隔が空くまでは撃たない
	if (m_gunTimer > 0.0f) return false;

	// ─── 機首の少し前から、正面へ撃つ
	const VECTOR3 lForward = m_pOwnerObject->GetForward();
	const VECTOR3 lPosition = m_pOwnerObject->GetPosition() + lForward * WEAPON_GUN_OFFSET;

	if (m_pBulletManager->Spawn(m_pOwnerObject, lPosition, lForward, m_gunDamage) == nullptr) return false;

	m_gunTimer = m_gunInterval;
	return true;
}

// ------------------------------------------------------------
// UseFlare
// フレアを 1 つ出す。出せたら true
// 引数：velocity - 機体の今の速度
// ------------------------------------------------------------
bool WEAPON_SYSTEM::UseFlare(const VECTOR3& velocity)
{
	if (m_pOwnerObject == nullptr) return false;
	if (m_pFlareManager == nullptr) return false;

	// ─── 使える枠を探して使う
	for (int lI = 0; lI < m_flareSlot; lI++)
	{
		if (m_flareTimer[lI] > 0.0f) continue;

		// ─── 左右へ数発ずつ撃ち出す
		if (m_pFlareManager->Spawn(m_pOwnerObject, velocity) == nullptr) return false;

		// ─── 補充しない設定のときは、ReloadAll で戻すまで使えないままにする
		m_flareTimer[lI] = (m_flareReloadTime >= 0.0f) ? m_flareReloadTime : 1.0f;
		return true;
	}

	return false;
}

// ------------------------------------------------------------
// CountReady
// pTimers の先頭から slot 個のうち、今すぐ使える枠の数
// 引数：pTimers - 枠ごとの残り時間
//        slot - 枠の数
// ------------------------------------------------------------
int WEAPON_SYSTEM::CountReady(const float* pTimers, int slot)
{
	if (pTimers == nullptr) return 0;

	int lCount = 0;
	for (int lI = 0; lI < slot; lI++)
	{
		if (pTimers[lI] <= 0.0f) lCount++;
	}
	return lCount;
}

// ------------------------------------------------------------
// GetReloadRate
// 補充の進み具合
// 引数：timer - 補充が終わるまでの残り時間
//        reloadTime - 補充時間
// ------------------------------------------------------------
float WEAPON_SYSTEM::GetReloadRate(float timer, float reloadTime)
{
	if (timer <= 0.0f) return 1.0f;
	if (reloadTime <= 0.0f) return 0.0f;

	return 1.0f - ClampFloat(timer / reloadTime, 0.0f, 1.0f);
}

// ------------------------------------------------------------
// GetMissileReloadRate
// slot 番のミサイルの枠の、補充の進み具合
// 引数：slot - 枠の番号
// ------------------------------------------------------------
float WEAPON_SYSTEM::GetMissileReloadRate(int slot) const
{
	if (slot < 0 || slot >= m_missileSlot) return 0.0f;

	return GetReloadRate(m_missileTimer[slot], m_missileReloadTime);
}

// ------------------------------------------------------------
// GetFlareReloadRate
// slot 番のフレアの枠の、補充の進み具合
// 引数：slot - 枠の番号
// ------------------------------------------------------------
float WEAPON_SYSTEM::GetFlareReloadRate(int slot) const
{
	if (slot < 0 || slot >= m_flareSlot) return 0.0f;

	return GetReloadRate(m_flareTimer[slot], m_flareReloadTime);
}
