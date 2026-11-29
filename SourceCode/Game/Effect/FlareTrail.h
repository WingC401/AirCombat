// ============================================================
// FlareTrail.h
// FLARE_TRAIL クラスの宣言
// フレアの通った跡に残る、光の粒。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Effect.h"
#include "Framework\Graphics\BillBoard.h"
#include "Framework\Math\Vector3.h"
#include <vector>

// ─── フレアの通った跡に残る、光の粒
class FLARE_TRAIL : public EFFECT
{
private:
	static constexpr int TRAIL_MAX = 2048; // 同時に出せる粒の数

	// ─── 粒が出てから消えるまでの時間と、出た直後の大きさ
	static constexpr float TRAIL_LIFE_TIME = 0.5f;
	static constexpr float TRAIL_SIZE      = 0.3f;

	// ─── 粒 1 つの状態
	struct FLARE_TRAIL_PARTICLE
	{
		VECTOR3 position;
		float   age = 0.0f;

		// ─── 出たときの濃さ
		float alpha    = 1.0f;
		bool  isActive = false;
	};
	FLARE_TRAIL_PARTICLE m_trail[TRAIL_MAX];
	int                  m_nextIndex = 0; // 次に使う粒の番号

	std::vector<BILLBOARD_INSTANCE> m_instances; // 描画データの作業用

	BILL_BOARD m_billBoard; // 粒を描くビルボード

	// ─── 粒の状態から、描画データを作る
	void BuildInstances();

public:
	FLARE_TRAIL(SCENE* pScene) : EFFECT(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── position に粒を 1 つ出す
	void Emit(const VECTOR3& position, float alpha);
};
