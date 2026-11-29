// ============================================================
// WarningManager.cpp
// WARNING_MANAGER クラスの実装
// ミサイル警報。敵のミサイルがプレイヤーを追っているあいだ、UI を赤く点滅させる。
// ミサイルがフレアの効く距離に入ったら、HP バーの上に警告の画像を点滅で出す
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "WarningManager.h"

#include "Framework\Time\GameTime.h"
#include "Game\Weapon\MissileManager.h"
#include "Game\Weapon\FlareManager.h"
#include "Framework\UI\Image2D.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\Player\Player.h"
#include "Game\HUD\WeaponUI.h"
#include "Game\HUD\HitMarkUI.h"
#include "Game\HUD\HealthBarUI.h"

// ─── 警報のときの色
static const XMFLOAT3 WARNING_COLOR = { 1.0f, 0.1f, 0.1f };

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void WARNING_MANAGER::Initialize()
{
	if (m_pCurrentScene == nullptr) return;

	m_pWarningImage = new IMAGE_2D(m_pCurrentScene->GetSceneManager(), m_pCurrentScene);
	m_pWarningImage->Initialize("Asset\\Texture\\missileWarning.png");

	// ─── HP バーのすぐ上に、アイコンの並びと同じ横幅で置く
	const float lWidth = WEAPON_UI::GetRowWidth();
	const float lHeight = lWidth * WARNING_IMAGE_ASPECT;
	const float lHealthBarTop = HIT_MARK_UI::GetTop() - HEALTH_BAR_UI::HEALTH_BAR_SPACE - HEALTH_BAR_UI::HEALTH_BAR_HEIGHT;

	m_pWarningImage->SetRect(WEAPON_UI::GetRowLeft(), lHealthBarTop - WARNING_IMAGE_SPACE - lHeight, lWidth, lHeight);
	m_pWarningImage->SetColor(XMFLOAT4(WARNING_COLOR.x, WARNING_COLOR.y, WARNING_COLOR.z, WARNING_IMAGE_ALPHA));
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void WARNING_MANAGER::Finalize()
{
	if (m_pWarningImage == nullptr) return;

	m_pWarningImage->Finalize();
	delete m_pWarningImage;
	m_pWarningImage = nullptr;
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void WARNING_MANAGER::Draw()
{
	if (m_pWarningImage == nullptr) return;
	if (m_level != WARNING_LEVEL_DANGER) return;

	// ─── 他の UI が赤くなるのと同じタイミングで出す
	if (!IsRed()) return;

	m_pWarningImage->Draw();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void WARNING_MANAGER::Update()
{
	m_level = WARNING_LEVEL_NONE;

	if (m_pCurrentScene == nullptr) return;

	PLAYER* lPlayer = GAME_OBJECT_MANAGER::Find<PLAYER>(m_pCurrentScene);
	MISSILE_MANAGER* lMissileManager = m_pCurrentScene->GetManager<MISSILE_MANAGER>();

	// ─── プレイヤーを追っているミサイルがあるかを調べる
	if (lPlayer != nullptr && lMissileManager != nullptr && !lPlayer->IsDead())
	{
		if (lMissileManager->GetIncomingMissile(lPlayer, FLARE_MANAGER::FLARE_EFFECT_RANGE)!= nullptr)
		{
			m_level = WARNING_LEVEL_DANGER;
		}
		else if (lMissileManager->GetHomingCount(lPlayer) > 0)
		{
			m_level = WARNING_LEVEL_CAUTION;
		}
	}

	// ─── 警報がなければ、次に始まるときのために点滅を最初に戻す
	if (m_level == WARNING_LEVEL_NONE)
	{
		m_blinkPhase = 0.0f;
		return;
	}

	// ─── 点滅を進める
	const float lBlinkRate = (m_level == WARNING_LEVEL_DANGER) ? WARNING_BLINK_DANGER : WARNING_BLINK_CAUTION;
	m_blinkPhase += lBlinkRate * GAME_TIME::GetDeltaTime();
	m_blinkPhase -= floorf(m_blinkPhase);
}

// ------------------------------------------------------------
// ApplyColor
// color を、警報の状態に合わせた色にして返す
// 引数：color - 色
// ------------------------------------------------------------
XMFLOAT3 WARNING_MANAGER::ApplyColor(const XMFLOAT3& color) const
{
	return IsRed() ? WARNING_COLOR : color;
}

// ------------------------------------------------------------
// ApplyColor
// scene の WARNING_MANAGER を探して、上と同じことをする。UI から使う
// 引数：pScene - シーン
//        color - 色
// ------------------------------------------------------------
XMFLOAT3 WARNING_MANAGER::ApplyColor(SCENE* pScene, const XMFLOAT3& color)
{
	if (pScene == nullptr) return color;

	WARNING_MANAGER* lWarningManager = pScene->GetManager<WARNING_MANAGER>();
	if (lWarningManager == nullptr) return color;

	return lWarningManager->ApplyColor(color);
}
