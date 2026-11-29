// ============================================================
// PoolManager.h
// POOL_MANAGER クラスの宣言
// 同じ種類の GAME_OBJECT を、最初にまとめて生成して使い回すマネージャの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <vector>

#include "Framework\CoreClass\Manager.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

// ─── 同じ種類の GAME_OBJECT を、最初にまとめて生成して使い回すマネージャの基底クラス
template <typename T>
class POOL_MANAGER : public MANAGER
{
protected:
	std::vector<T*> m_poolList; // 生成したオブジェクトの一覧

	// ─── count 個をまとめて生成する
	void CreatePool(int count)
	{
		if (m_pCurrentScene == nullptr) return;

		GAME_OBJECT_MANAGER* lGameObjectManager = m_pCurrentScene->GetGameObjectManager();
		if (lGameObjectManager == nullptr) return;

		m_poolList.reserve(count);
		for (int lI = 0; lI < count; lI++)
		{
			T* lObject = lGameObjectManager->AddGameObject<T>(LAYER_FIELD);
			m_poolList.push_back(lObject);
		}
	}

	// ─── 一覧を空にする
	void ClearPool() { m_poolList.clear(); }

	// ─── 待機中のオブジェクトを 1 つ探す
	T* FindFree() const
	{
		for (T* lObject : m_poolList)
		{
			if (lObject == nullptr) continue;
			if (lObject->IsActive()) continue;

			return lObject;
		}

		return nullptr;
	}

public:
	POOL_MANAGER(SCENE* pScene) : MANAGER(pScene) {}

	// ─── 全体の数と、使われている最中の数
	int GetActiveCount() const
	{
		int lCount = 0;

		for (T* lObject : m_poolList)
		{
			if (lObject != nullptr && lObject->IsActive()) lCount++;
		}

		return lCount;
	}
};
