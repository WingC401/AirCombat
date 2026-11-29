// ============================================================
// EffectManager.h
// EFFECT_MANAGER クラスの宣言
// エフェクトをまとめて管理する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <vector>

#include "Framework\CoreClass\Manager.h"
#include "Framework\CoreClass\Effect.h"
#include "Framework\CoreClass\Scene.h"

// ─── エフェクトをまとめて管理する
class EFFECT_MANAGER : public MANAGER
{
private:
	std::vector<EFFECT*> m_effectList; // 追加した順に並ぶ

public:
	EFFECT_MANAGER(SCENE* pScene) : MANAGER(pScene) {}

	void Finalize() override;
	void Update()   override;
	void Draw()     override;

	// ─── エフェクトを作って追加する
	template <typename T>
	T* AddEffect()
	{
		T* lEffect = new T(m_pCurrentScene);
		lEffect->Initialize();
		m_effectList.push_back(lEffect);

		return lEffect;
	}

	// ─── T 型のエフェクトを探す
	template <typename T>
	T* GetEffect() const
	{
		for (EFFECT* lEffect : m_effectList)
		{
			T* lFind = dynamic_cast<T*>(lEffect);
			if (lFind != nullptr)
			{
				return lFind;
			}
		}
		return nullptr;
	}

	// ─── scene の EFFECT_MANAGER から、T 型のエフェクトを探す
	template <typename T>
	static T* Find(SCENE* pScene)
	{
		if (pScene == nullptr) return nullptr;

		EFFECT_MANAGER* lEffectManager = pScene->GetManager<EFFECT_MANAGER>();
		if (lEffectManager == nullptr) return nullptr;

		return lEffectManager->GetEffect<T>();
	}
};
