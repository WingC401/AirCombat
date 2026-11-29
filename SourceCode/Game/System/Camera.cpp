// ============================================================
// Camera.cpp
// CAMERA クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Camera.h"

#include "Framework\Manager\SceneManager.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Input\Input.h"
#include "Framework\Time\GameTime.h"
#include <stdlib.h>
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "Game\\Scenes\\SceneName.h"

#include "Framework\CoreClass\StateMachine.h"

#include "Game\Player\Player.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void CAMERA::Initialize()
{
	m_position = VECTOR3(0.0f, 0.0f, -10.0f);
	m_target = VECTOR3(0.0f, 0.0f, 0.0f);
	m_up = VECTOR3(0.0f, 1.0f, 0.0f);

	// ─── 最初の描画より前に、画面に映っているかを調べられても困らないよう、行列を先に用意しておく
	m_projection = XMMatrixPerspectiveFovLH(1.0f, (float)SCREEN_WIDTH / SCREEN_HEIGHT, 1.0f, 1000.0f);
	m_view = XMMatrixIdentity();

	RegisterPendingComponents();
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void CAMERA::Finalize()
{
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void CAMERA::Update()
{
	if (m_pScene == nullptr) return;

	if (m_pScene->GetSceneName() == SCENE_NAME_TITLE)
	{
		TitleSceneUpdate();
		return;
	}

	CameraControl();

	// ─── 揺れのぶんだけ、位置と注視点をずらす
	ShakeUpdate();

	XMFLOAT3 lPos = XMFLOAT3(m_position.x + m_shakeOffset.x, m_position.y + m_shakeOffset.y, m_position.z + m_shakeOffset.z);
	XMFLOAT3 lTarget = XMFLOAT3(m_target.x + m_shakeOffset.x, m_target.y + m_shakeOffset.y, m_target.z + m_shakeOffset.z);
	XMFLOAT3 lUp = XMFLOAT3(m_up.x, m_up.y, m_up.z);

	m_view = XMMatrixLookAtLH(
		XMLoadFloat3(&lPos),
		XMLoadFloat3(&lTarget),
		XMLoadFloat3(&lUp)
	);

}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void CAMERA::Draw()
{
	m_projection = XMMatrixPerspectiveFovLH(1.0f, (float)SCREEN_WIDTH / SCREEN_HEIGHT, 1.0f, 1000.0f);
	RENDERER::SetProjectionMatrix(m_projection);

	XMFLOAT3 lUp = XMFLOAT3(m_up.x, m_up.y, m_up.z);

	// ─── 揺れのぶんだけ、位置と注視点を一緒にずらす
	XMFLOAT3 lPos = XMFLOAT3(m_position.x + m_shakeOffset.x, m_position.y + m_shakeOffset.y, m_position.z + m_shakeOffset.z);
	XMFLOAT3 lTarget = XMFLOAT3(m_target.x + m_shakeOffset.x, m_target.y + m_shakeOffset.y, m_target.z + m_shakeOffset.z);

	m_view = XMMatrixLookAtLH(
		XMLoadFloat3(&lPos),
		XMLoadFloat3(&lTarget),
		XMLoadFloat3(&lUp)
	);

	RENDERER::SetViewMatrix(m_view);
}

// ------------------------------------------------------------
// GetScreenPosition
// position が画面に映っているかを調べる。映っていれば true を返して、
// screenPosition に画面の中での位置を入れる
// 引数：position - 位置
//        screenPosition - 画面の中での位置の受け取り先
// ------------------------------------------------------------
bool CAMERA::GetScreenPosition(const VECTOR3& position, XMFLOAT2& screenPosition) const
{
	// ─── ワールドの位置を、カメラから見た位置 → 画面に映す前の位置 の順に変換する
	const XMVECTOR lWorldPosition = XMVectorSet(position.x, position.y, position.z, 1.0f);
	const XMVECTOR lClipPosition = XMVector4Transform(XMVector4Transform(lWorldPosition, m_view), m_projection);

	// ─── カメラより後ろにあるものは映らない
	const float lClipW = XMVectorGetW(lClipPosition);
	if (lClipW <= 0.0001f) return false;

	// ─── 画面の中での位置。この範囲の外なら、画面からはみ出している
	screenPosition.x = XMVectorGetX(lClipPosition) / lClipW;
	screenPosition.y = XMVectorGetY(lClipPosition) / lClipW;

	return fabsf(screenPosition.x) <= 1.0f && fabsf(screenPosition.y) <= 1.0f;
}

// ------------------------------------------------------------
// Shake
// カメラを揺らす
// 引数：strength - 強さ
//        time - 時間
// ------------------------------------------------------------
void CAMERA::Shake(float strength, float time)
{
	if (time <= 0.0f) return;

	m_shakeStrength = strength;
	m_shakeTime = time;
	m_shakeTimer = time;
}

// ------------------------------------------------------------
// ShakeUpdate
// 揺れを進めて、このフレームのずれを決める
// 引数：なし
// ------------------------------------------------------------
void CAMERA::ShakeUpdate()
{
	m_shakeOffset = VECTOR3(0.0f, 0.0f, 0.0f);

	if (m_shakeTimer <= 0.0f) return;

	m_shakeTimer -= GAME_TIME::GetDeltaTime();
	if (m_shakeTimer <= 0.0f) return;

	// ─── 残り時間に合わせて弱くしながら、毎フレームでたらめな向きへずらす
	const float lStrength = m_shakeStrength * (m_shakeTimer / m_shakeTime);

	m_shakeOffset.x = RandomFloat(-1.0f, 1.0f) * lStrength;
	m_shakeOffset.y = RandomFloat(-1.0f, 1.0f) * lStrength;
	m_shakeOffset.z = RandomFloat(-1.0f, 1.0f) * lStrength;
}

// ------------------------------------------------------------
// CameraControl
// プレイヤーを、後ろから追いかけるカメラの動き
// 引数：なし
// ------------------------------------------------------------
void CAMERA::CameraControl()
{
	SCENE* lScene = m_pScene;
	PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(lScene);
	if (lPlayer == nullptr) return;

	// ─── 追いかける相手を決める。指定がない・すでにいないときはプレイヤー
	if (m_pFollowTarget != nullptr && !GAME_OBJECT_MANAGER::IsAlive(lScene, m_pFollowTarget))
	{
		m_pFollowTarget = nullptr;
	}
	GAME_OBJECT* lFollowTarget = (m_pFollowTarget != nullptr) ? m_pFollowTarget : lPlayer;

	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	const float lBaseDistance = 12.0f;   // 基本距離
	const float lMaxExtraDist = 2.0f;    // 速度演出で離す
	const float lHeight = 0.7f;          // 機体より少し上
	const float lLookAhead = 8.0f;       // 先読み
	const float lSideOffset = 0.6f;      // 右肩越し
	const float lPosLerp = 0.10f;        // 位置追従の重さ
	const float lTargetLerp = 0.18f;     // 注視点追従
	const float lUpLerp = 0.12f;         // バンク追従の滑らかさ

	VECTOR3 lPos = lFollowTarget->GetPosition();

	VECTOR3 lFwd = lFollowTarget->GetForward();
	lFwd.Normalize();
	VECTOR3 lRight = lFollowTarget->GetRight();
	lRight.Normalize();
	VECTOR3 lUp = lFollowTarget->GetUp();
	lUp.Normalize();

	float lSpd = 0.0f;
	// ─── 速度で距離を変えるのは、プレイヤーを追うときだけ
	if (lFollowTarget == lPlayer)
	{
		lSpd = lPlayer->GetMoveSpeed() / (lPlayer->MOVE_SPEED * lPlayer->BOOST_POWER);
	}
	if (lSpd > 1.0f) lSpd = 1.0f;
	if (lSpd < 0.0f) lSpd = 0.0f;

	float lDist = lBaseDistance + lMaxExtraDist * lSpd;

	VECTOR3 lDesiredTarget = lPos + lUp * lHeight + lFwd * lLookAhead;

	VECTOR3 lDesiredPos = lDesiredTarget - lFwd * lDist + lUp * lHeight;

	VECTOR3 lCurPos = m_position;
	VECTOR3 lCurTarget = m_target;

	VECTOR3 lNewPos = LerpVec3(lCurPos, lDesiredPos, LerpRate(lPosLerp, lDeltaTime));
	VECTOR3 lNewTarget = LerpVec3(lCurTarget, lDesiredTarget, LerpRate(lTargetLerp, lDeltaTime));

	m_position = lNewPos;
	m_target = lNewTarget;

	VECTOR3 lCurUp = m_up;
	VECTOR3 lNewUp = LerpVec3(lCurUp, lUp, LerpRate(lUpLerp, lDeltaTime));
	lNewUp.Normalize();
	
	m_up = lNewUp;
}

// ------------------------------------------------------------
// TitleSceneUpdate
// タイトル画面でのカメラの動き
// 引数：なし
// ------------------------------------------------------------
void CAMERA::TitleSceneUpdate()
{

}
