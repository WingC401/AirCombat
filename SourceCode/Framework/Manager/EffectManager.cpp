// ============================================================
// EffectManager.cpp
// EFFECT_MANAGER クラスの実装
// エフェクトをまとめて管理する。
// 制作者：Chan WingChung
// ============================================================

#include "EffectManager.h"

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void EFFECT_MANAGER::Finalize()
{
	// ─── エフェクトの終了処理と解放
	for (EFFECT* lEffect : m_effectList)
	{
		if (lEffect != nullptr) lEffect->Finalize();
		delete lEffect;
	}
	m_effectList.clear();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void EFFECT_MANAGER::Update()
{
	for (EFFECT* lEffect : m_effectList)
	{
		if (lEffect != nullptr) lEffect->Update();
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void EFFECT_MANAGER::Draw()
{
	for (EFFECT* lEffect : m_effectList)
	{
		if (lEffect != nullptr) lEffect->Draw();
	}
}
