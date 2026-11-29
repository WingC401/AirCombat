// ============================================================
// UIObject.cpp
// UI_OBJECT クラスの実装
// 画面に直接描くものの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#include "UIObject.h"

#include "Framework\Graphics\Renderer.h"

// ------------------------------------------------------------
// CreateShader
// シェーダーを読み込む / 解放する
// 引数：なし
// ------------------------------------------------------------
void UI_OBJECT::CreateShader()
{
	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");
}

// ------------------------------------------------------------
// ReleaseShader
// シェーダーを解放する
// 引数：なし
// ------------------------------------------------------------
void UI_OBJECT::ReleaseShader()
{
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// BeginDraw
// 描く準備: シェーダーを設定して、画面のドット数で位置を決められるようにする
// 引数：なし
// ------------------------------------------------------------
void UI_OBJECT::BeginDraw()
{
	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── 2D の投影
	RENDERER::SetWorldViewProjection2D();
}
