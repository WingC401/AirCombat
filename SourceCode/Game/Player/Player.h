// ============================================================
// Player.h
// PLAYER クラスの宣言
// プレイヤーの戦闘機。手動と自動モードで操縦者を差し替える。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Game\Aircraft\Aircraft.h"

class LOCK_ON_SYSTEM;
class PILOT_MANUAL;
class PILOT_AI;

// ─── プレイヤーの戦闘機
class PLAYER : public AIRCRAFT
{
private:
	enum PLAYER_MODE
	{
		PLAYER_MODE_MANUAL,
		PLAYER_MODE_AUTO,
		PLAYER_MODE_COUNT,
	};

public:
	// ─── 飛行
	static constexpr float MOVE_SPEED  = 20.0f; // 基本の速さ
	static constexpr float BOOST_POWER = 2.0f;  // 加速中のスロットル

	// ─── 体力と被弾時のカメラの揺れ
	static constexpr int   PLAYER_HEALTH_MAX            = 100;
	static constexpr float PLAYER_DAMAGE_SHAKE_STRENGTH = 0.6f;  // 揺れの強さ
	static constexpr float PLAYER_DAMAGE_SHAKE_TIME     = 0.35f; // 揺れが続く時間

	// ─── 初期位置と大きさ
	const VECTOR3 PLAYER_START_POS      = { 0.0f, 0.0f, -50.0f };
	const VECTOR3 PLAYER_SCALE          = { 0.01f, 0.01f, 0.01f };
	const VECTOR3 PLAYER_COLLIDER_SCALE = { 1.0f, .5f, 1.0f };

	// ─── ミサイル
	static constexpr int   PLAYER_MISSILE_SLOT         = 2;     // 発射枠の数
	static constexpr float PLAYER_MISSILE_RELOAD_TIME  = 3.0f;  // 補充時間
	static constexpr float PLAYER_MISSILE_DAMAGE       = 50.0f; // 1 発のダメージ
	static constexpr float PLAYER_MISSILE_OFFSET_SIDE  = 0.5f;  // 出す位置の左右のずれ
	static constexpr float PLAYER_MISSILE_OFFSET_FRONT = 1.0f;  // 出す位置の前へのずれ

	// ─── マシンガン
	static constexpr float PLAYER_GUN_INTERVAL = 0.08f; // 撃つ間隔
	static constexpr float PLAYER_GUN_DAMAGE   = 10.0f; // 1 発のダメージ

	// ─── フレア
	static constexpr int   PLAYER_FLARE_SLOT        = 2;     // 予備の数
	static constexpr float PLAYER_FLARE_RELOAD_TIME = 12.0f; // 補充時間

private:
	PLAYER_MODE m_playerMode = PLAYER_MODE_MANUAL;

	// ─── 操縦者
	PILOT_MANUAL* m_pPilotManual = nullptr;
	PILOT_AI*     m_pPilotAI     = nullptr;

	LOCK_ON_SYSTEM* m_pLockOnSystem = nullptr;

	// ─── 被弾と撃墜
	bool m_bDead = false;
	bool CanTakeDamage() const     override;
	void OnDamaged(bool bShotDown) override;
	void OnShotDown()              override;

	void UpdateMotionBlur();

public:
	PLAYER(SCENE_MANAGER* pSceneManager, SCENE* pScene) : AIRCRAFT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_PLAYER; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	bool IsDead() const            { return m_bDead; }
	bool IsActive() const override { return !m_bDead; }

	LOCK_ON_SYSTEM* GetLockOnSystem() const { return m_pLockOnSystem; }

	// ─── 自動モード
	bool IsAutoMode() const { return m_playerMode == PLAYER_MODE_AUTO; }
	void SetAutoMode(bool bAuto);

	void OnCollisionEnter(GAME_OBJECT* pOther) override;
};
