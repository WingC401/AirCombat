// ============================================================
// Image2D.h
// IMAGE_2D クラスの宣言
// 画面に、画像 1 枚を表示する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"

// ─── 画面に、画像 1 枚を表示する
class IMAGE_2D : public UI_OBJECT
{
protected:
	ID3D11Buffer* m_pVertexBuffer = nullptr;

	ID3D11ShaderResourceView* m_pTexture = nullptr; // 表示する画像

	// ─── 左上の位置と大きさ
	float m_x      = 0.0f;
	float m_y      = 0.0f;
	float m_width  = 0.0f;
	float m_height = 0.0f;

	XMFLOAT4 m_color{ 1.0f, 1.0f, 1.0f, 1.0f };

public:
	IMAGE_2D(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override {}

	// ─── fileName: 表示する画像
	void Initialize(const char* pFileName);
	void Finalize() override;
	void Update()   override {}
	void Draw()     override;

	void SetRect(float x, float y, float width, float height) { m_x = x; m_y = y; m_width = width; m_height = height; }
	void SetColor(const XMFLOAT4& color) { m_color = color; }
};
