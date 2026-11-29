// ============================================================
// Smoke.h
// SMOKE クラスの宣言
// ミサイルの通った跡に残る、炎と煙の粒。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Effect.h"
#include "Framework\Graphics\BillBoard.h"
#include "Framework\Math\Vector3.h"
#include <vector>

// ─── ミサイルの通った跡に残る、炎と煙の粒
class SMOKE : public EFFECT
{
public:
	static constexpr float SMOKE_LIFE_TIME = 0.8f; // 粒が出てから消えるまでの時間

	// ─── 粒の大きさ
	static constexpr float SMOKE_SIZE_START = 0.15f;
	static constexpr float SMOKE_SIZE_END   = 1.5f;

	static constexpr float SMOKE_SPIN_MAX = XMConvertToRadians(120.0f); // 回る速さの上限

	// ─── 色が切り替わる時点
	static constexpr float SMOKE_RATE_YELLOW = 0.15f;
	static constexpr float SMOKE_RATE_RED    = 0.35f;
	static constexpr float SMOKE_RATE_BLACK  = 0.5f;

	static constexpr float SMOKE_BRIGHTNESS = 0.6f; // 黄色と赤の明るさ
	static constexpr float SMOKE_ALPHA      = 0.6f; // 黒い煙の、一番濃いときの濃さ

private:
	static constexpr int SMOKE_MAX = 2048; // 同時に出せる粒の数

	// ─── 粒 1 つの状態
	struct SMOKE_PARTICLE
	{
		VECTOR3 position;
		float   age      = 0.0f;
		float   angle    = 0.0f;
		float   spin     = 0.0f;
		bool    isActive = false;
	};

	SMOKE_PARTICLE m_smoke[SMOKE_MAX];
	int            m_nextIndex = 0; // 次に使う粒の番号

	// ─── 描画データの作業用
	std::vector<BILLBOARD_INSTANCE> m_fireInstances;
	std::vector<BILLBOARD_INSTANCE> m_smokeInstances;

	BILL_BOARD m_billBoard; // 粒を描くビルボード

	// ─── 粒の状態から、描画データを作る
	void BuildInstances();

public:
	SMOKE(SCENE* pScene) : EFFECT(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── position に粒を 1 つ出す
	void Emit(const VECTOR3& position);

	// ─── 今出ている粒の数
	int GetActiveCount() const;
};
