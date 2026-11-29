// ============================================================
// Enemy.h
// ENEMY クラスの宣言
// 敵の戦闘機。操縦は PILOT_AI が行う。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Game\Aircraft\Aircraft.h"

class MODEL;
class PILOT_AI;

// ─── 敵の戦闘機
class ENEMY : public AIRCRAFT
{
public:
	const VECTOR3 ENEMY_SCALE          = { 0.001f, 0.001f, 0.001f };
	const VECTOR3 ENEMY_COLLIDER_SCALE = { 1.0f, .5f, 1.0f };

	static constexpr float ENEMY_HEALTH_MAX       = 100.0f;
	static constexpr float ENEMY_MODEL_YAW_OFFSET = XM_PI; // モデルが前後逆向きなので回す角度

	// ─── 飛行
	static constexpr float ENEMY_MOVE_SPEED = 20.0f;                     // 基本の速さ
	static constexpr float ENEMY_TURN_RATE  = XMConvertToRadians(60.0f); // 旋回の速さの上限
	static constexpr float ENEMY_BANK_ANGLE = XMConvertToRadians(55.0f); // 旋回中に傾ける角度

	// ─── ミサイル
	static constexpr int   ENEMY_MISSILE_SLOT         = 1;     // 発射枠の数
	static constexpr float ENEMY_MISSILE_RELOAD_TIME  = 5.0f;  // 補充時間
	static constexpr float ENEMY_MISSILE_DAMAGE       = 20.0f; // 1 発のダメージ
	static constexpr float ENEMY_MISSILE_OFFSET_SIDE  = 0.0f;  // 出す位置の左右のずれ
	static constexpr float ENEMY_MISSILE_OFFSET_FRONT = 1.5f;  // 出す位置の前へのずれ

	static constexpr int ENEMY_FLARE_MAX = 4; // フレアの数

private:
	// ─── 全機で共有するモデルとシェーダー
	static MODEL*              m_pSharedModel;
	static ID3D11InputLayout*  m_pSharedVertexLayout;
	static ID3D11VertexShader* m_pSharedVertexShader;
	static ID3D11PixelShader*  m_pSharedPixelShader;
	static int                 m_sharedCount;

	int  m_enemyIndex = -1;   // ENEMY_MANAGER の中での番号
	bool m_bActive    = true; // 出撃中か

	PILOT_AI* m_pPilotAI = nullptr; // 操縦者

public:
	ENEMY(SCENE_MANAGER* pSceneManager, SCENE* pScene) : AIRCRAFT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_ENEMY; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── 出撃と待機
	void Activate(const VECTOR3& position, const VECTOR3& rotation);
	void Deactivate();

	// ─── 被弾と撃墜
	void OnDamaged(bool bShotDown) override;
	void OnShotDown()              override;

	bool IsActive() const override { return m_bActive; }

	int  GetEnemyIndex() const    { return m_enemyIndex; }
	void SetEnemyIndex(int index) { m_enemyIndex = index; }
};
