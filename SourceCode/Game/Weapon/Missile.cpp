// ============================================================
// Missile.cpp
// MISSILE クラスの実装
// ホーミングミサイル。MISSILE_MANAGER がまとめて生成し、使い回す
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Missile.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\Effect\Smoke.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void MISSILE::Initialize()
{
	m_bActive = false;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void MISSILE::Finalize()
{
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void MISSILE::Update()
{
	if (!m_bActive) return;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── 寿命
	m_lifeTimer -= lDeltaTime;
	if (m_lifeTimer <= 0.0f)
	{
		Deactivate();
		return;
	}

	// ─── 目標がすでに破棄されていたら、目標を失って直進する
	if (m_pTarget != nullptr && !GAME_OBJECT_MANAGER::IsAlive(m_pScene, m_pTarget))
	{
		m_pTarget = nullptr;
	}

	// ─── ホーミング
	if (m_pTarget != nullptr && m_homingTimer > 0.0f)
	{
		m_homingTimer -= lDeltaTime;
		TrackTarget(lDeltaTime);
		Homing(lDeltaTime);
	}

	// ─── 前進
	const VECTOR3 lPrevPosition = m_position;
	m_position += m_direction * (m_speed * lDeltaTime);

	// ─── 通った跡に煙を残す
	EmitSmoke(lPrevPosition, m_position);

	// ─── 進行方向へ機首を向ける
	m_rotation.y = atan2f(m_direction.x, m_direction.z);
	m_rotation.x = -asinf(ClampFloat(m_direction.y, -1.0f, 1.0f));

	// ─── 命中判定。速いので「このフレームに通った線分」と目標の距離で調べる
	if (m_pTarget != nullptr)
	{
		const float lDistance = DistancePointToSegment(m_pTarget->GetPosition(), lPrevPosition, m_position);
		if (lDistance <= MISSILE_HIT_RADIUS)
		{
			m_pTarget->TakeDamage(m_damage);
			Deactivate();
		}
	}
}

// ------------------------------------------------------------
// TrackTarget
// 目標の速度を、1 フレーム前の位置との差から測る
// 引数：deltaTime - 前のフレームからの経過時間
// ------------------------------------------------------------
void MISSILE::TrackTarget(float deltaTime)
{
	if (m_pTarget == nullptr) return;

	const VECTOR3 lTargetPosition = m_pTarget->GetPosition();

	// ─── 目標が変わったときは、測り直す
	if (m_pTrackTarget != m_pTarget)
	{
		m_pTrackTarget = m_pTarget;
		m_trackPosition = lTargetPosition;
		m_targetVelocity = VECTOR3(0.0f, 0.0f, 0.0f);
		return;
	}

	// ─── 1 フレームで動いた分から、速度を出す
	if (deltaTime > 0.0001f)
	{
		m_targetVelocity = (lTargetPosition - m_trackPosition) * (1.0f / deltaTime);
	}
	m_trackPosition = lTargetPosition;
}

// ------------------------------------------------------------
// Homing
// 目標の方向へ、旋回性能の範囲で向きを変える
// 引数：deltaTime - 前のフレームからの経過時間
// ------------------------------------------------------------
void MISSILE::Homing(float deltaTime)
{
	if (m_pTarget == nullptr) return;

	VECTOR3 lAimPosition = m_pTarget->GetPosition();

	// ─── 先読み: 今の距離を飛ぶのにかかる時間を出して、そのあいだに目標が進む分だけ、狙う位置を先へずらす
	if (m_leadTime > 0.0f && m_speed > 0.0001f)
	{
		const float lDistance = (lAimPosition - m_position).Length();
		const float lReachTime = ClampFloat(lDistance / m_speed, 0.0f, m_leadTime);

		lAimPosition += m_targetVelocity * lReachTime;
	}

	const VECTOR3 lToTarget = lAimPosition - m_position;
	if (lToTarget.Length() <= 0.0001f) return;

	const VECTOR3 lTargetDirection = NormalizeVec3(lToTarget, m_direction);

	// ─── 1 フレームに曲がれる角度までしか向きを変えない
	m_direction = RotateTowardVec3(m_direction, lTargetDirection, m_turnRate * deltaTime);
}

// ------------------------------------------------------------
// EmitSmoke
// このフレームに通った跡に、一定の間隔で煙を出す
// 引数：from - 始点
//        to - 終点
// ------------------------------------------------------------
void MISSILE::EmitSmoke(const VECTOR3& from, const VECTOR3& to)
{
	if (m_pMissileManager == nullptr) return;

	SMOKE* lSmoke = m_pMissileManager->GetSmoke();
	if (lSmoke == nullptr) return;

	const VECTOR3 lPath = to - from;
	const float lMoved = lPath.Length();
	if (lMoved <= 0.0001f) return;

	const VECTOR3 lDirection = lPath * (1.0f / lMoved);
	// ─── 煙はミサイルの後ろの端から出す
	const VECTOR3 lTailOffset = lDirection * (-MISSILE_LENGTH * 0.5f);

	// ─── 前のフレームからの続きで、一定の間隔ごとに 1 つずつ置いていく
	float lDistance = MISSILE_SMOKE_INTERVAL - m_smokeDistance;
	while (lDistance <= lMoved)
	{
		lSmoke->Emit(from + lDirection * lDistance + lTailOffset);
		lDistance += MISSILE_SMOKE_INTERVAL;
	}

	// ─── 最後に出した位置から、このフレームの終わりまでの距離を覚えておく
	m_smokeDistance = lMoved - (lDistance - MISSILE_SMOKE_INTERVAL);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void MISSILE::Draw()
{
	if (!m_bActive) return;
	if (m_pMissileManager == nullptr) return;

	// ─── マトリクス設定
	XMMATRIX lWorld, lScale, lRot, lTrans;
	lScale = XMMatrixScaling(MISSILE_RADIUS, MISSILE_RADIUS, MISSILE_LENGTH);
	lRot = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, 0.0f);
	lTrans = XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
	lWorld = lScale * lRot * lTrans;

	RENDERER::SetWorldMatrix(lWorld);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	if (m_gameObjectType == OBJECT_TYPE_ENEMY_BULLET)
	{
		lMaterial.diffuse = { 1.0f, 0.45f, 0.3f, 1.0f };
	}
	else
	{
		lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
	}
	lMaterial.textureEnable = false;
	RENDERER::SetMaterial(lMaterial);

	m_pMissileManager->DrawMesh();
}

// ------------------------------------------------------------
// Activate
// 使い始める
// 引数：pManager - このオブジェクトを管理するマネージャ
//        pOwner - 持ち主
//        pTarget - 目標
//        position - 位置
//        direction - 向き
//        damage - 与えるダメージ
// ------------------------------------------------------------
void MISSILE::Activate(MISSILE_MANAGER* pManager, GAME_OBJECT* pOwner, GAME_OBJECT* pTarget, const VECTOR3& position, const VECTOR3& direction, float damage)
{
	if (pManager == nullptr) return;

	m_pMissileManager = pManager;
	m_pOwner = pOwner;
	m_pTarget = pTarget;

	m_position = position;
	m_direction = NormalizeVec3(direction, VECTOR3(0.0f, 0.0f, 1.0f));

	m_homingTimer = MISSILE_HOMING_TIME;
	m_lifeTimer = MISSILE_LIFE_TIME;
	m_damage = damage;
	m_smokeDistance = 0.0f;

	// ─── 目標の速度は、最初のフレームで測り直す
	m_pTrackTarget = nullptr;
	m_targetVelocity = VECTOR3(0.0f, 0.0f, 0.0f);

	// ─── 撃った側の陣営に合わせる
	if (pOwner != nullptr && pOwner->GetGameObjectType() == OBJECT_TYPE_ENEMY)
	{
		m_gameObjectType = OBJECT_TYPE_ENEMY_BULLET;
		m_speed = MISSILE_SPEED_ENEMY;
		m_turnRate = MISSILE_TURN_RATE_ENEMY;
		m_leadTime = MISSILE_LEAD_TIME_ENEMY;
	}
	else
	{
		m_gameObjectType = OBJECT_TYPE_PLAYER_BULLET;
		m_speed = MISSILE_SPEED;
		m_turnRate = MISSILE_TURN_RATE;
		m_leadTime = MISSILE_LEAD_TIME;
	}

	m_bActive = true;
}

// ------------------------------------------------------------
// Deactivate
// 待機に戻す
// 引数：なし
// ------------------------------------------------------------
void MISSILE::Deactivate()
{
	WEAPON::Deactivate();
	m_pTarget = nullptr;
	m_homingTimer = 0.0f;
	m_lifeTimer = 0.0f;
}
