// ============================================================
// UIObject.h
// UI_OBJECT クラスの宣言
// 画面に直接描くものの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

// ─── 画面に直接描くものの基底クラス
class UI_OBJECT : public GAME_OBJECT
{
protected:
	// ─── 画面に描くためのシェーダー
	ID3D11InputLayout*  m_pVertexLayout = nullptr;
	ID3D11VertexShader* m_pVertexShader = nullptr;
	ID3D11PixelShader*  m_pPixelShader  = nullptr;

	// ─── 加算合成で描くかと、表示するか
	bool m_bAdditive = false;
	bool m_bVisible  = true;

	// ─── シェーダーを読み込む / 解放する
	void CreateShader();
	void ReleaseShader();

	// ─── 描く準備: シェーダーを設定して、画面のドット数で位置を決められるようにする
	void BeginDraw();

public:
	UI_OBJECT(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) {}

	void SetAdditive(bool bAdditive) { m_bAdditive = bAdditive; }
	void SetVisible(bool bVisible)   { m_bVisible = bVisible; }

	bool IsVisible() const { return m_bVisible; }
};
