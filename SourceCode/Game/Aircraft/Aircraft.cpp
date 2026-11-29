// ============================================================
// Aircraft.cpp
// AIRCRAFT クラスの実装
// 戦闘機の基底クラス。プレイヤーと敵が使う。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Aircraft.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Model.h"
#include "Framework\Manager\EffectManager.h"
#include "Framework\Collision\Collider.h"
#include "Framework\CoreClass\Scene.h"

#include "Game\Aircraft\FlightSystem.h"
#include "Game\Pilot\Pilot.h"
#include "Game\Weapon\WeaponSystem.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\System\ScoreManager.h"
#include "Game\Effect\Explosion.h"

// ------------------------------------------------------------
// FindManagers
// シーンのマネージャを探して持っておく
// 引数：なし
// ------------------------------------------------------------
void AIRCRAFT::FindManagers()
{
	if (m_pScene == nullptr) return;

	m_pMissileManager = m_pScene->GetManager<MISSILE_MANAGER>();
	m_pScoreManager   = m_pScene->GetManager<SCORE_MANAGER>();
	m_pExplosion      = EFFECT_MANAGER::Find<EXPLOSION>(m_pScene);
}

// ------------------------------------------------------------
// TakeDamage
// ダメージを受ける
// 引数：damage - 受けるダメージ
// ------------------------------------------------------------
void AIRCRAFT::TakeDamage(float damage)
{
	if (!CanTakeDamage()) return;

	m_health -= damage;

	const bool lIsShotDown = (m_health <= 0.0f);
	if (lIsShotDown)
	{
		ShotDown();
	}

	OnDamaged(lIsShotDown);
}

// ------------------------------------------------------------
// ShotDown
// 撃墜される、体当たりのときは直接呼ぶ
// 引数：なし
// ------------------------------------------------------------
void AIRCRAFT::ShotDown()
{
	if (!IsActive()) return;

	m_health = 0.0f;

	if (m_pExplosion != nullptr)
	{
		m_pExplosion->Spawn(m_position);
	}

	// ─── 自分を追うミサイルに目標が消えたことを伝える
	if (m_pMissileManager != nullptr)
	{
		m_pMissileManager->LoseTarget(this);
	}

	COLLIDER* lCollider = GetComponent<COLLIDER>();
	if (lCollider != nullptr)
	{
		lCollider->SetEnable(false);
	}

	OnShotDown();
}

// ------------------------------------------------------------
// DrawModel
// 機体を今の位置・向き・大きさで描く
// 引数：なし
// ------------------------------------------------------------
void AIRCRAFT::DrawModel()
{
	if (m_pModel == nullptr) return;

	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── マトリクス設定
	const XMMATRIX lScale  = XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
	const XMMATRIX lOffset = XMMatrixRotationRollPitchYaw(m_modelRotationOffset.x, m_modelRotationOffset.y, m_modelRotationOffset.z);
	const XMMATRIX lRot    = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
	const XMMATRIX lTrans  = XMMatrixTranslation(m_position.x, m_position.y, m_position.z);

	RENDERER::SetWorldMatrix(lScale * lOffset * lRot * lTrans);

	m_pModel->Draw();
}

// ------------------------------------------------------------
// GetMoveSpeed
// 今の目標の速さ
// 引数：なし
// ------------------------------------------------------------
float AIRCRAFT::GetMoveSpeed() const
{
	if (m_pFlightSystem == nullptr) return 0.0f;

	return m_pFlightSystem->GetMoveSpeed();
}

// ------------------------------------------------------------
// SetPilot
// 操縦者を差し替える
// 引数：pPilot - 新しい操縦者
// ------------------------------------------------------------
void AIRCRAFT::SetPilot(PILOT* pPilot)
{
	if (pPilot == m_pPilot) return;

	if (m_pPilot != nullptr)
	{
		m_pPilot->Exit();
	}

	m_pPilot = pPilot;

	if (m_pPilot != nullptr)
	{
		m_pPilot->Enter();
	}
}

// ------------------------------------------------------------
// UpdateFlight
// 操縦者の入力で飛んで、武器を使う
// 引数：なし
// ------------------------------------------------------------
void AIRCRAFT::UpdateFlight()
{
	if (m_pPilot == nullptr) return;

	m_pPilot->Update();
	const FLIGHT_INPUT& lInput = m_pPilot->GetInput();

	if (m_pFlightSystem != nullptr)
	{
		m_pFlightSystem->Update(lInput);
	}

	UseWeapons(lInput);
}

// ------------------------------------------------------------
// UseWeapons
// 操縦入力のボタンで武器を使う
// 引数：input - 操縦入力
// ------------------------------------------------------------
void AIRCRAFT::UseWeapons(const FLIGHT_INPUT& input)
{
	if (m_pWeaponSystem == nullptr) return;

	if (input.bFireGun)
	{
		m_pWeaponSystem->FireGun();
	}

	if (input.bFireMissile)
	{
		m_pWeaponSystem->FireMissile(input.pMissileTarget);
	}

	// ─── フレアは今の速度を引き継ぐ
	if (input.bUseFlare)
	{
		m_pWeaponSystem->UseFlare(GetForward() * GetMoveSpeed());
	}
}
