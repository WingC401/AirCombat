// ============================================================
// FlareManager.h
// FLARE_MANAGER クラスの宣言
// フレアをまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\PoolManager.h"
#include "Framework\Graphics\BillBoard.h"
#include "Framework\Math\Vector3.h"
#include <vector>

class FLARE;
class GAME_OBJECT;
class FLARE_TRAIL;

// ─── フレアをまとめて生成し、使い回す
class FLARE_MANAGER : public POOL_MANAGER<FLARE>
{
public:
static constexpr float FLARE_EFFECT_RANGE = 150.0f; // フレアを出したとき、この距離以内にいるミサイルを引き寄せる

private:
	static constexpr int FLARE_MAX = 64; // 同時に出せるフレアの数

	// ─── 1 回で左右それぞれに撃ち出す数と、1 発ずつ時間をずらして撃ち出す間隔
	static constexpr int   FLARE_SIDE_COUNT    = 3;
	static constexpr float FLARE_FIRE_INTERVAL = 0.15f;

	static constexpr float FLARE_INHERIT_RATE = 0.7f; // 撃った機体の速度を引き継ぐ割合

	// ─── 撃ち出す速さ : 横、上、後ろ
	static constexpr float FLARE_SIDE_SPEED = 14.0f;
	static constexpr float FLARE_UP_SPEED   = 4.0f;
	static constexpr float FLARE_BACK_SPEED = 6.0f;

	// ─── 撃ち出している途中の 1 回ぶん
	struct FLARE_BURST
	{
		GAME_OBJECT* owner = nullptr;
		VECTOR3      ownerVelocity; // 撃ち始めたときの機体の速度

		// ─── 次に撃つのが何発目かと、それまでの残り時間
		int   nextIndex = 0;
		float timer     = 0.0f;
	};
	std::vector<FLARE_BURST> m_burstList;

	// ─── owner の左右へ 1 発ずつ撃ち出す
	FLARE* FirePair(GAME_OBJECT* pOwner, const VECTOR3& ownerVelocity, int index);

	FLARE_TRAIL* m_pFlareTrail = nullptr; // 軌跡の粒

	std::vector<BILLBOARD_INSTANCE> m_instances; // 描画データの作業用

	BILL_BOARD m_billBoard; // フレア本体を描くビルボード

	// ─── フレアの状態から、描画データを作る
	void BuildInstances();

public:
	FLARE_MANAGER(SCENE* pScene) : POOL_MANAGER<FLARE>(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── owner の左右へフレアを数発ずつ撃ち出し、owner を追いかけている近くのミサイルを引き寄せる
	FLARE* Spawn(GAME_OBJECT* pOwner, const VECTOR3& ownerVelocity);

	// ─── position に軌跡の粒を 1 つ出す
	void EmitTrail(const VECTOR3& position, float alpha);
};
