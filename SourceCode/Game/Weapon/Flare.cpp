// ============================================================
// Flare.cpp
// FLARE クラスの実装
// ミサイルを引き寄せるおとり。FLARE_MANAGER がまとめて生成し、使い回す
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Flare.h"

#include "Framework\Time\GameTime.h"
#include "Framework\Math\Easing.h"
#include "Game\Weapon\FlareManager.h"
#include "Game\Weapon\MissileManager.h"

#include "Framework\CoreClass\Scene.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void FLARE::Initialize()
{
	m_bActive = false;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void FLARE::Finalize()
{
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void FLARE::Update()
{
	if (!m_bActive) return;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	m_age += lDeltaTime;

	// ─── ミサイルを引き寄せる時間
	if (m_decoyTimer > 0.0f)
	{
		m_decoyTimer -= lDeltaTime;
	}

	// ─── 見えている時間も、引き寄せる時間も過ぎたら消える
	if (m_age >= FLARE_LIFE_TIME && m_decoyTimer <= 0.0f)
	{
		Deactivate();
		return;
	}

	// ─── 空気抵抗で減速しながら落ちていく
	m_velocity *= powf(FLARE_DRAG, lDeltaTime);
	m_velocity.y -= FLARE_GRAVITY * lDeltaTime;

	const VECTOR3 lPrevPosition = m_position;
	m_position += m_velocity * lDeltaTime;

	// ─── 見えているあいだは、通った跡に光の粒を残す
	if (IsVisible())
	{
		EmitTrail(lPrevPosition, m_position);
	}
}

// ------------------------------------------------------------
// EmitTrail
// このフレームに通った跡に、一定の間隔で軌跡の粒を出す
// 引数：from - 始点
//        to - 終点
// ------------------------------------------------------------
void FLARE::EmitTrail(const VECTOR3& from, const VECTOR3& to)
{
	if (m_pFlareManager == nullptr) return;

	const VECTOR3 lPath = to - from;
	const float lMoved = lPath.Length();
	if (lMoved <= 0.0001f) return;

	const VECTOR3 lDirection = lPath * (1.0f / lMoved);

	// ─── 前のフレームからの続きで、一定の間隔ごとに 1 つずつ置いていく
	float lDistance = FLARE_TRAIL_INTERVAL - m_trailDistance;
	while (lDistance <= lMoved)
	{
		m_pFlareManager->EmitTrail(from + lDirection * lDistance, GetAlpha());
		lDistance += FLARE_TRAIL_INTERVAL;
	}

	// ─── 最後に出した位置から、このフレームの終わりまでの距離を覚えておく
	m_trailDistance = lMoved - (lDistance - FLARE_TRAIL_INTERVAL);
}

// ------------------------------------------------------------
// GetAlpha
// 今の濃さを返す
// 引数：なし
// ------------------------------------------------------------
float FLARE::GetAlpha() const
{
	if (!IsVisible()) return 0.0f;

	// ─── 途中までは濃さを変えず、最後だけなめらかに薄くして消す
	const float lRate = ClampFloat(m_age / FLARE_LIFE_TIME, 0.0f, 1.0f);
	if (lRate <= FLARE_FADE_START) return 1.0f;

	const float lFadeRate = (lRate - FLARE_FADE_START) / (1.0f - FLARE_FADE_START);
	return 1.0f - EaseInOutQuad(lFadeRate);
}

// ------------------------------------------------------------
// Activate
// decoyTime: ミサイルを引き寄せる時間
// 引数：pManager - このオブジェクトを管理するマネージャ
//        position - 位置
//        velocity - 速度
//        decoyTime - ミサイルを引き寄せる時間
// ------------------------------------------------------------
void FLARE::Activate(FLARE_MANAGER* pManager, const VECTOR3& position, const VECTOR3& velocity, float decoyTime)
{
	if (pManager == nullptr) return;

	m_pFlareManager = pManager;
	m_position = position;
	m_velocity = velocity;
	m_age = 0.0f;
	m_decoyTimer = decoyTime;
	m_trailDistance = 0.0f;

	m_bActive = true;
}

// ------------------------------------------------------------
// Deactivate
// 待機に戻す
// 引数：なし
// ------------------------------------------------------------
void FLARE::Deactivate()
{
	if (m_bActive && m_pScene != nullptr)
	{
		// ─── 自分を追いかけていたミサイルは目標を失う
		MISSILE_MANAGER* lMissileManager = m_pScene->GetManager<MISSILE_MANAGER>();
		if (lMissileManager != nullptr)
		{
			lMissileManager->LoseTarget(this);
		}
	}

	WEAPON::Deactivate();
	m_age = 0.0f;
	m_decoyTimer = 0.0f;
}
