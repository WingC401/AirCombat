// ============================================================
// Flare.h
// FLARE クラスの宣言
// ミサイルを引き寄せるおとり。FLARE_MANAGER がまとめて生成し、使い回す
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Game\Weapon\Weapon.h"

class FLARE_MANAGER;

// ─── ミサイルを引き寄せるおとり
class FLARE : public WEAPON
{
public:
	static constexpr float FLARE_LIFE_TIME      = 2.0f;  // 見えている時間
	static constexpr float FLARE_DECOY_TIME     = 2.0f;  // ミサイルを引き寄せ続ける時間
	static constexpr float FLARE_SIZE           = 0.5f;  // 見た目の大きさ
	static constexpr float FLARE_FADE_START     = 0.8f;  // 薄くなり始める時点
	static constexpr float FLARE_GRAVITY        = 12.0f; // 落下の加速
	static constexpr float FLARE_DRAG           = 0.3f;  // 速度が 1 秒で残る割合
	static constexpr float FLARE_TRAIL_INTERVAL = 0.25f; // 軌跡の粒を出す間隔

private:
	FLARE_MANAGER* m_pFlareManager = nullptr;

	VECTOR3 m_velocity{ 0.0f, 0.0f, 0.0f };
	float   m_age        = 0.0f; // 出してからの時間
	float   m_decoyTimer = 0.0f; // ミサイルを引き寄せる残り時間

	float m_trailDistance = 0.0f; // 最後に軌跡の粒を出してから進んだ距離

	// ─── このフレームに通った跡に、一定の間隔で軌跡の粒を出す
	void EmitTrail(const VECTOR3& from, const VECTOR3& to);

public:
	FLARE(SCENE_MANAGER* pSceneManager, SCENE* pScene) : WEAPON(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_EFFECT; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	// ─── 描画は FLARE_MANAGER がインスタンス描画でまとめて行うので、ここでは描かない

	// ─── decoyTime: ミサイルを引き寄せる時間
	void Activate(FLARE_MANAGER* pManager, const VECTOR3& position, const VECTOR3& velocity, float decoyTime);
	void Deactivate() override;


	// ─── 見えているかと、今の濃さ
	bool  IsVisible() const { return m_bActive && m_age < FLARE_LIFE_TIME; }
	float GetAlpha() const;
};
