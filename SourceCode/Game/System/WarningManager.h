// ============================================================
// WarningManager.h
// WARNING_MANAGER クラスの宣言
// ミサイル警報。敵のミサイルがプレイヤーを追っているあいだ、UI を赤く点滅させるための状態を持つ。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Manager.h"
#include "main.h"

class IMAGE_2D;

// ─── ミサイル警報
class WARNING_MANAGER : public MANAGER
{
public:
	enum WARNING_LEVEL
	{
		WARNING_LEVEL_NONE,      // ミサイルに追われていない
		WARNING_LEVEL_CAUTION,   // 追われている
		WARNING_LEVEL_DANGER,    // ミサイルが近い
	};

	// ─── ミサイルが「近い」とする距離は、フレアの効く距離と同じ

	// ─── 警告の画像の、縦横の比と、下の HP バーとの間隔、濃さ
	static constexpr float WARNING_IMAGE_ASPECT = 136.0f / 512.0f;
	static constexpr float WARNING_IMAGE_SPACE  = 10.0f;
	static constexpr float WARNING_IMAGE_ALPHA  = 0.9f;

	// ─── 点滅の速さ
	static constexpr float WARNING_BLINK_CAUTION = 2.0f;
	static constexpr float WARNING_BLINK_DANGER  = 5.0f;

private:
	WARNING_LEVEL m_level      = WARNING_LEVEL_NONE;
	float         m_blinkPhase = 0.0f; // 点滅の進み具合

	IMAGE_2D* m_pWarningImage = nullptr; // 警告の画像

public:
	// ─── 警告の画像を描くので、UI のレイヤーで Draw を呼んでもらう
	WARNING_MANAGER(SCENE* pScene) : MANAGER(pScene) { m_drawLayer = LAYER_UI; }

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	bool            IsRed() const    { return m_level != WARNING_LEVEL_NONE && m_blinkPhase < 0.5f; }
	XMFLOAT3        ApplyColor(const XMFLOAT3& color) const;
	static XMFLOAT3 ApplyColor(SCENE* pScene, const XMFLOAT3& color);
};
