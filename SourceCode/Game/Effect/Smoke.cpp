// ============================================================
// Smoke.cpp
// SMOKE クラスの実装
// ミサイルの通った跡に残る、炎と煙の粒。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Smoke.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"

#include <stdlib.h>
#include <string.h>

// ─── 色
static const XMFLOAT3 SMOKE_COLOR_YELLOW = { 3.0f, 2.4f, 0.6f };
static const XMFLOAT3 SMOKE_COLOR_RED = { 3.0f, 0.5f, 0.1f };
static const XMFLOAT3 SMOKE_COLOR_BLACK = { 0.0f, 0.0f, 0.0f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void SMOKE::Initialize()
{
	// ─── 赤から黒へ変わる途中の粒は「光る部分」と「黒い煙の部分」の両方で描くので、2 倍用意する
	m_billBoard.Initialize("Asset\\Texture\\smoke.png", SMOKE_MAX * 2);

	m_fireInstances.reserve(SMOKE_MAX);
	m_smokeInstances.reserve(SMOKE_MAX * 2);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void SMOKE::Finalize()
{
	m_billBoard.Finalize();
}

// ------------------------------------------------------------
// Emit
// position に粒を 1 つ出す
// 引数：position - 位置
// ------------------------------------------------------------
void SMOKE::Emit(const VECTOR3& position)
{
	SMOKE_PARTICLE& lSmoke = m_smoke[m_nextIndex];

	lSmoke.position = position;
	lSmoke.age = 0.0f;
	// ─── 同じ絵が並んで見えないよう、最初の向きと回る速さを粒ごとに変える
	lSmoke.angle = RandomFloat(0.0f, XM_2PI);
	lSmoke.spin = RandomFloat(-SMOKE_SPIN_MAX, SMOKE_SPIN_MAX);
	lSmoke.isActive = true;

	m_nextIndex = (m_nextIndex + 1) % SMOKE_MAX;
}

// ------------------------------------------------------------
// GetActiveCount
// 今出ている粒の数
// 引数：なし
// ------------------------------------------------------------
int SMOKE::GetActiveCount() const
{
	int lCount = 0;

	for (int lI = 0; lI < SMOKE_MAX; lI++)
	{
		if (m_smoke[lI].isActive) lCount++;
	}

	return lCount;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void SMOKE::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	for (int lI = 0; lI < SMOKE_MAX; lI++)
	{
		SMOKE_PARTICLE& lSmoke = m_smoke[lI];
		if (!lSmoke.isActive) continue;

		// ─── 寿命
		lSmoke.age += lDeltaTime;
		if (lSmoke.age >= SMOKE_LIFE_TIME)
		{
			lSmoke.isActive = false;
			continue;
		}

		// ─── 回転
		lSmoke.angle += lSmoke.spin * lDeltaTime;
	}
}

// ------------------------------------------------------------
// BuildInstances
// 粒の状態から、描画データを作る
// 引数：なし
// ------------------------------------------------------------
void SMOKE::BuildInstances()
{
	m_fireInstances.clear();
	m_smokeInstances.clear();

	if (m_pScene == nullptr) return;

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera == nullptr) return;

	// ─── 板をカメラの方へ向ける回転
	const XMMATRIX lFacing = BILL_BOARD::GetFacingMatrix(lCamera->GetViewMatrix());

	for (int lI = 0; lI < SMOKE_MAX; lI++)
	{
		const SMOKE_PARTICLE& lSmoke = m_smoke[lI];
		if (!lSmoke.isActive) continue;

		// ─── 寿命に対する割合
		const float lRate = ClampFloat(lSmoke.age / SMOKE_LIFE_TIME, 0.0f, 1.0f);

		// ─── 大きさ: 最初は速く、だんだんゆっくり広がる
		const float lSizeRate = 1.0f - (1.0f - lRate) * (1.0f - lRate);
		const float lSize = LerpFloat(SMOKE_SIZE_START, SMOKE_SIZE_END, lSizeRate);

		// ─── 色は下で決める
		BILLBOARD_INSTANCE lInstance = BILL_BOARD::MakeInstance(lSmoke.position, lSize, lSmoke.angle, XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), lFacing);

		// ─── 光る部分: 黄色 → 赤。そのあと、黒い煙に入れ替わりながら消える
		if (lRate < SMOKE_RATE_BLACK)
		{
			XMFLOAT3 lColor = SMOKE_COLOR_YELLOW;
			float lAlpha = SMOKE_BRIGHTNESS;

			if (lRate >= SMOKE_RATE_RED)
			{
				// ─── 赤のまま、光を弱めていく
				const float lT = (lRate - SMOKE_RATE_RED) / (SMOKE_RATE_BLACK - SMOKE_RATE_RED);
				lColor = SMOKE_COLOR_RED;
				lAlpha *= (1.0f - lT);
			}
			else if (lRate >= SMOKE_RATE_YELLOW)
			{
				// ─── 黄色から赤へ
				const float lT = (lRate - SMOKE_RATE_YELLOW) / (SMOKE_RATE_RED - SMOKE_RATE_YELLOW);
				lColor.x = LerpFloat(SMOKE_COLOR_YELLOW.x, SMOKE_COLOR_RED.x, lT);
				lColor.y = LerpFloat(SMOKE_COLOR_YELLOW.y, SMOKE_COLOR_RED.y, lT);
				lColor.z = LerpFloat(SMOKE_COLOR_YELLOW.z, SMOKE_COLOR_RED.z, lT);
			}

			lInstance.color = XMFLOAT4(lColor.x, lColor.y, lColor.z, lAlpha);
			m_fireInstances.push_back(lInstance);
		}

		// ─── 黒い煙の部分: 赤い光が弱まるのに合わせて現れ、そのあとだんだん透明になる
		if (lRate > SMOKE_RATE_RED)
		{
			float lAlpha = SMOKE_ALPHA;

			if (lRate < SMOKE_RATE_BLACK)
			{
				lAlpha *= (lRate - SMOKE_RATE_RED) / (SMOKE_RATE_BLACK - SMOKE_RATE_RED);
			}
			else
			{
				lAlpha *= 1.0f - (lRate - SMOKE_RATE_BLACK) / (1.0f - SMOKE_RATE_BLACK);
			}

			lInstance.color = XMFLOAT4(SMOKE_COLOR_BLACK.x, SMOKE_COLOR_BLACK.y, SMOKE_COLOR_BLACK.z, lAlpha);
			m_smokeInstances.push_back(lInstance);
		}
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void SMOKE::Draw()
{
	BuildInstances();

	const int lSmokeCount = static_cast<int>(m_smokeInstances.size());
	const int lFireCount = static_cast<int>(m_fireInstances.size());
	if (lSmokeCount + lFireCount == 0) return;

	// ─── 描画データを 1 つにまとめる
	m_smokeInstances.insert(m_smokeInstances.end(), m_fireInstances.begin(), m_fireInstances.end());
	if (!m_billBoard.SetInstances(m_smokeInstances.data(), lSmokeCount + lFireCount)) return;

	m_billBoard.Begin();

	// ─── 黒い煙の部分
	m_billBoard.Draw(0, lSmokeCount, false);

	// ─── 光る部分。後半に入っている
	m_billBoard.Draw(lSmokeCount, lFireCount, true);

	m_billBoard.End();
}

