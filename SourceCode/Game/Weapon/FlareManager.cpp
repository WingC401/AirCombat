// ============================================================
// FlareManager.cpp
// FLARE_MANAGER クラスの実装
// フレアをまとめて生成し、使い回す。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "FlareManager.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"
#include "Framework\Manager\EffectManager.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\Effect\FlareTrail.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Framework\CoreClass\GameObject.h"
#include "Game\System\Camera.h"
#include "Game\Weapon\Flare.h"

#include <stdlib.h>
#include <string.h>

// ─── 色
static const XMFLOAT3 FLARE_COLOR = { 2.0f, 1.6f, 0.5f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void FLARE_MANAGER::Initialize()
{
	m_billBoard.Initialize("Asset\\Texture\\flare.png", FLARE_MAX);

	m_instances.reserve(FLARE_MAX);

	if (m_pCurrentScene == nullptr) return;

	// ─── 軌跡の粒
	m_pFlareTrail = EFFECT_MANAGER::Find<FLARE_TRAIL>(m_pCurrentScene);

	// ─── 先にまとめて生成し、未使用の状態で待機させる
	CreatePool(FLARE_MAX);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void FLARE_MANAGER::Finalize()
{
	// ─── フレア本体はシーンが解放する
	ClearPool();
	m_burstList.clear();
	m_pFlareTrail = nullptr;

	m_billBoard.Finalize();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void FLARE_MANAGER::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── 撃ち出している途中のものを進める
	for (size_t lI = 0; lI < m_burstList.size(); )
	{
		FLARE_BURST& lBurst = m_burstList[lI];

		// ─── 撃っている途中で機体がいなくなったら、そこでやめる
		bool lIsFinished = (m_pCurrentScene == nullptr) || !GAME_OBJECT_MANAGER::IsAlive(m_pCurrentScene, lBurst.owner);

		if (!lIsFinished)
		{
			lBurst.timer -= lDeltaTime;
			while (lBurst.timer <= 0.0f && lBurst.nextIndex < FLARE_SIDE_COUNT)
			{
				FirePair(lBurst.owner, lBurst.ownerVelocity, lBurst.nextIndex);
				lBurst.nextIndex++;
				lBurst.timer += FLARE_FIRE_INTERVAL;
			}

			lIsFinished = (lBurst.nextIndex >= FLARE_SIDE_COUNT);
		}

		if (lIsFinished)
		{
			m_burstList.erase(m_burstList.begin() + lI);
		}
		else
		{
			lI++;
		}
	}
}

// ------------------------------------------------------------
// FirePair
// owner の左右へ 1 発ずつ撃ち出す。
// おとり役にするフレアを返す
// 引数：pOwner - 持ち主
//        ownerVelocity - 撃った機体の速度
//        index - 番号
// ------------------------------------------------------------
FLARE* FLARE_MANAGER::FirePair(GAME_OBJECT* pOwner, const VECTOR3& ownerVelocity, int index)
{
	if (pOwner == nullptr) return nullptr;

	const VECTOR3 lPosition = pOwner->GetPosition();
	const VECTOR3 lRight = pOwner->GetRight();
	const VECTOR3 lUp = pOwner->GetUp();
	const VECTOR3 lForward = pOwner->GetForward();

	// ─── 何発目かで速さを変えて、扇のように広げる
	const float lRate = static_cast<float>(index) / static_cast<float>(FLARE_SIDE_COUNT);

	// ─── おとり役は最初の 1 組のうち、左右どちらか 1 発
	const int lDecoySide = (index == 0) ? (rand() % 2) : -1;
	FLARE* lDecoy = nullptr;

	for (int lSide = 0; lSide < 2; lSide++)
	{
		FLARE* lFlare = FindFree();
		if (lFlare == nullptr) break;

		const float lSideSign = (lSide == 0) ? -1.0f : 1.0f;

		// ─── 機体の速度を引き継いだうえで、横・上・後ろへ撃ち出す
		const VECTOR3 lVelocity =
			ownerVelocity * FLARE_INHERIT_RATE +
			lRight * (lSideSign * FLARE_SIDE_SPEED * (1.0f - 0.5f * lRate)) +
			lUp * (FLARE_UP_SPEED * (1.0f - lRate)) +
			lForward * (-FLARE_BACK_SPEED * lRate);

		const bool lIsDecoy = (lSide == lDecoySide);
		lFlare->Activate(this, lPosition, lVelocity, lIsDecoy ? FLARE::FLARE_DECOY_TIME : 0.0f);

		if (lIsDecoy) lDecoy = lFlare;
	}

	return lDecoy;
}

// ------------------------------------------------------------
// Spawn
// owner の左右へフレアを数発ずつ撃ち出し、owner を追いかけている近くのミサイルを引き寄せる。
// ownerVelocity: owner の今の速度。
// 戻り値はミサイルが追いかけるフレア
// 引数：pOwner - 持ち主
//        ownerVelocity - 撃った機体の速度
// ------------------------------------------------------------
FLARE* FLARE_MANAGER::Spawn(GAME_OBJECT* pOwner, const VECTOR3& ownerVelocity)
{
	if (pOwner == nullptr) return nullptr;

	// ─── 最初の 1 組はすぐに撃ち出す。そのうちの 1 発が、ミサイルが追いかけるおとりになる
	FLARE* lDecoy = FirePair(pOwner, ownerVelocity, 0);
	if (lDecoy == nullptr) return nullptr;

	// ─── 残りは時間をずらして Update で撃ち出す
	FLARE_BURST lBurst;
	lBurst.owner = pOwner;
	lBurst.ownerVelocity = ownerVelocity;
	lBurst.nextIndex = 1;
	lBurst.timer = FLARE_FIRE_INTERVAL;
	m_burstList.push_back(lBurst);

	// ─── owner を追いかけている近くのミサイルを、フレアへ引き寄せる
	if (m_pCurrentScene != nullptr)
	{
		MISSILE_MANAGER* lMissileManager = m_pCurrentScene->GetManager<MISSILE_MANAGER>();
		if (lMissileManager != nullptr)
		{
			lMissileManager->ChangeTarget(pOwner, lDecoy, pOwner->GetPosition(), FLARE_EFFECT_RANGE);
		}
	}

	return lDecoy;
}

// ------------------------------------------------------------
// EmitTrail
// position に軌跡の粒を 1 つ出す
// 引数：position - 位置
//        alpha - 濃さ
// ------------------------------------------------------------
void FLARE_MANAGER::EmitTrail(const VECTOR3& position, float alpha)
{
	if (m_pFlareTrail == nullptr) return;

	m_pFlareTrail->Emit(position, alpha);
}

// ------------------------------------------------------------
// BuildInstances
// フレアの状態から、描画データを作る
// 引数：なし
// ------------------------------------------------------------
void FLARE_MANAGER::BuildInstances()
{
	m_instances.clear();

	if (m_pCurrentScene == nullptr) return;

	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pCurrentScene);
	if (lCamera == nullptr) return;

	// ─── 板をカメラの方へ向ける回転
	const XMMATRIX lFacing = BILL_BOARD::GetFacingMatrix(lCamera->GetViewMatrix());

	for (FLARE* lFlare : m_poolList)
	{
		if (lFlare == nullptr) continue;
		if (!lFlare->IsVisible()) continue;

		const XMFLOAT4 lColor(FLARE_COLOR.x, FLARE_COLOR.y, FLARE_COLOR.z, lFlare->GetAlpha());

		m_instances.push_back(BILL_BOARD::MakeInstance(lFlare->GetPosition(), FLARE::FLARE_SIZE, 0.0f, lColor, lFacing));
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void FLARE_MANAGER::Draw()
{
	BuildInstances();

	const int lInstanceCount = static_cast<int>(m_instances.size());
	if (!m_billBoard.SetInstances(m_instances.data(), lInstanceCount)) return;

	// ─── 光って見えるよう、加算合成でまとめて描く
	m_billBoard.Begin();
	m_billBoard.Draw(0, lInstanceCount, true);
	m_billBoard.End();
}

