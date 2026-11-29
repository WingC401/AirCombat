// ============================================================
// ReticleUI.h
// RETICLE_UI クラスの宣言
// 画面の中央に出す照準。画像は使わず、細い円の枠を計算して描く
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"

// ─── 画面の中央に出す照準
class RETICLE_UI : public UI_OBJECT
{
public:
	// ─── 円の直径と、線の太さ
	static constexpr float RETICLE_SIZE       = 50.0f;
	static constexpr float RETICLE_LINE_WIDTH = 2.0f;

	static constexpr float RETICLE_ALPHA = 0.8f; // 濃さ

private:
	static constexpr int RETICLE_DIVISION = 48; // 円を、この数の短い線に分けて描く

	ID3D11Buffer* m_pVertexBuffer = nullptr;
	int           m_vertexCount   = 0;

	XMFLOAT3 m_color{ 1.0f, 1.0f, 1.0f }; // 今の色

public:
	RETICLE_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;
};
