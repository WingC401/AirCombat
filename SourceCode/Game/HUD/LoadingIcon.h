// ============================================================
// LoadingIcon.h
// LOADING_ICON クラスの宣言
// ローディング画面の右下で回り続ける目印
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"

// ─── ローディング画面の右下で回り続ける目印
class LOADING_ICON : public UI_OBJECT
{
public:
	// ─── 大きさと、画面の右端・下端からの距離
	static constexpr float LOADING_ICON_SIZE   = 96.0f;
	static constexpr float LOADING_ICON_MARGIN = 48.0f;

	static constexpr float LOADING_ICON_SPEED = XMConvertToRadians(360.0f); // 回る速さ

private:
	ID3D11Buffer* m_pVertexBuffer = nullptr;

	ID3D11ShaderResourceView* m_pTexture = nullptr;

	float m_angle = 0.0f; // 今の回転の角度

public:
	LOADING_ICON(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;
};
