// ============================================================
// Aircraft.h
// AIRCRAFT クラスの宣言
// 戦闘機の基底クラス。プレイヤーと敵が使う。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

class MODEL;
class MISSILE_MANAGER;
class SCORE_MANAGER;
class EXPLOSION;
class WEAPON_SYSTEM;
class FLIGHT_SYSTEM;
class PILOT;
struct FLIGHT_INPUT;

// ─── 戦闘機の基底クラス
class AIRCRAFT : public GAME_OBJECT
{
protected:
	// ─── 機体のモデルとシェーダー
	MODEL*              m_pModel        = nullptr;
	ID3D11InputLayout*  m_pVertexLayout = nullptr;
	ID3D11VertexShader* m_pVertexShader = nullptr;
	ID3D11PixelShader*  m_pPixelShader  = nullptr;

	VECTOR3 m_modelRotationOffset{ 0.0f, 0.0f, 0.0f }; // モデルの向きの補正

	float m_health = 0.0f; // 体力

	// ─── シーンのマネージャ
	MISSILE_MANAGER* m_pMissileManager = nullptr;
	SCORE_MANAGER*   m_pScoreManager   = nullptr;
	EXPLOSION*       m_pExplosion      = nullptr;

	// ─── コンポーネント
	WEAPON_SYSTEM* m_pWeaponSystem = nullptr; // 武器
	FLIGHT_SYSTEM* m_pFlightSystem = nullptr; // 飛行
	PILOT*         m_pPilot        = nullptr; // 今の操縦者

	void FindManagers();
	void DrawModel();

	// ─── 操縦者の入力で飛んで、武器を使う
	void UpdateFlight();
	void UseWeapons(const FLIGHT_INPUT& input);

	// ─── 被弾と撃墜
	virtual bool CanTakeDamage() const     { return IsActive() && !m_bDestroy; }
	virtual void OnDamaged(bool bShotDown) {}
	virtual void OnShotDown()              {}

public:
	AIRCRAFT(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) {}

	float          GetHealth() const       { return m_health; }
	WEAPON_SYSTEM* GetWeaponSystem() const { return m_pWeaponSystem; }
	FLIGHT_SYSTEM* GetFlightSystem() const { return m_pFlightSystem; }
	PILOT*         GetPilot() const        { return m_pPilot; }

	float GetMoveSpeed() const;
	void  SetPilot(PILOT* pPilot);

	void TakeDamage(float damage) override;
	void ShotDown();
};
