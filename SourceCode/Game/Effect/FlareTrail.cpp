// ============================================================
// FlareTrail.cpp
// FLARE_TRAIL クラスの実装
// フレアの通った跡に残る、光の粒。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "FlareTrail.h"

#include "Framework\Time\GameTime.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"

// ─── 色
static const XMFLOAT3 FLARE_TRAIL_COLOR = { 1.6f, 0.9f, 0.25f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void FLARE_TRAIL::Initialize()
{
	m_billBoard.Initialize("Asset\\Texture\\flare.png", TRAIL_MAX);

	m_instances.reserve(TRAIL_MAX);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void FLARE_TRAIL::Finalize()
{
	m_billBoard.Finalize();
}

// ------------------------------------------------------------
// Emit
// position に粒を 1 つ出す
// 引数：position - 位置
//        alpha - 濃さ
// ------------------------------------------------------------
void FLARE_TRAIL::Emit(const VECTOR3& position, float alpha)
{
	FLARE_TRAIL_PARTICLE& lTrail = m_trail[m_nextIndex];

	lTrail.position = position;
	lTrail.age = 0.0f;
	lTrail.alpha = alpha;
	lTrail.isActive = true;

	m_nextIndex = (m_nextIndex + 1) % TRAIL_MAX;
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void FLARE_TRAIL::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── 粒の寿命を進める
	for (int lI = 0; lI < TRAIL_MAX; lI++)
	{
		FLARE_TRAIL_PARTICLE& lTrail = m_trail[lI];
		if (!lTrail.isActive) continue;

		lTrail.age += lDeltaTime;
		if (lTrail.age >= TRAIL_LIFE_TIME)
		{
			lTrail.isActive = false;
		}
	}
}

// ------------------------------------------------------------
// BuildInstances
// 粒の状態から、描画データを作る
// 引数：なし
// ------------------------------------------------------------
void FLARE_TRAIL::BuildInstances()
{
	m_instances.clear();

	if (m_pScene == nullptr) return;

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera == nullptr) return;

	// ─── 板をカメラの方へ向ける回転
	const XMMATRIX lFacing = BILL_BOARD::GetFacingMatrix(lCamera->GetViewMatrix());

	// ─── 小さく・薄くなりながら消える
	for (int lI = 0; lI < TRAIL_MAX; lI++)
	{
		const FLARE_TRAIL_PARTICLE& lTrail = m_trail[lI];
		if (!lTrail.isActive) continue;

		const float lRate = ClampFloat(lTrail.age / TRAIL_LIFE_TIME, 0.0f, 1.0f);
		const XMFLOAT4 lColor(FLARE_TRAIL_COLOR.x, FLARE_TRAIL_COLOR.y, FLARE_TRAIL_COLOR.z, lTrail.alpha * (1.0f - lRate));

		m_instances.push_back(BILL_BOARD::MakeInstance(lTrail.position, TRAIL_SIZE * (1.0f - lRate), 0.0f, lColor, lFacing));
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void FLARE_TRAIL::Draw()
{
	BuildInstances();

	const int lInstanceCount = static_cast<int>(m_instances.size());
	if (!m_billBoard.SetInstances(m_instances.data(), lInstanceCount)) return;

	// ─── 光って見えるよう、加算合成でまとめて描く
	m_billBoard.Begin();
	m_billBoard.Draw(0, lInstanceCount, true);
	m_billBoard.End();
}
