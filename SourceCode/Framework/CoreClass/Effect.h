// ============================================================
// Effect.h
// EFFECT クラスの宣言
// エフェクトの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

class SCENE;

// ─── エフェクトの基底クラス
class EFFECT
{
protected:
	SCENE* m_pScene = nullptr;

public:
	EFFECT(SCENE* pScene) : m_pScene(pScene) {}
	virtual ~EFFECT() {}

	virtual void Initialize() {}
	virtual void Finalize()   {}
	virtual void Update()     {}
	virtual void Draw()       {}
};
