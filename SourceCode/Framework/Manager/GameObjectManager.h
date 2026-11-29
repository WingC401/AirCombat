// ============================================================
// GameObjectManager.h
// GAME_OBJECT_MANAGER クラスの宣言
// シーンの中の GAME_OBJECT を、レイヤーごとに持って管理する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <list>
#include <vector>

#include "Framework\CoreClass\Manager.h"
#include "Framework\\CoreClass\\Scene.h"
#include "Framework\CoreClass\GameObjectLayer.h"
#include "Framework\Math\Vector3.h"

class GAME_OBJECT;
class SCENE_MANAGER;

// ─── シーンの中の GAME_OBJECT を、レイヤーごとに持って管理する
class GAME_OBJECT_MANAGER : public MANAGER
{
private:
	std::list<GAME_OBJECT*> m_gameObject[LAYER_MAX]; // レイヤーごとのオブジェクト

	SCENE_MANAGER* m_pSceneManager = nullptr; // オブジェクトを作るときに渡す

public:
	GAME_OBJECT_MANAGER(SCENE* pScene, SCENE_MANAGER* pSceneManager) : MANAGER(pScene), m_pSceneManager(pSceneManager) {}

	void Finalize()           override;
	void Update()             override;
	void LateUpdate()         override;
	void DrawLayer(int layer) override;

	// ─── layer のオブジェクトを、position から遠い順に並べ替える
	void SortByDistance(int layer, const VECTOR3& position);

	// ─── 指定したオブジェクトが、まだシーンに存在するか
	bool IsAlive(const GAME_OBJECT* pTarget) const;

	// ─── pScene の中から、T 型のオブジェクトを 1 つ探す
	template <typename T>
	static T* Find(SCENE* pScene)
	{
		if (pScene == nullptr) return nullptr;

		GAME_OBJECT_MANAGER* lGameObjectManager = pScene->GetGameObjectManager();
		if (lGameObjectManager == nullptr) return nullptr;

		return lGameObjectManager->GetGameObject<T>();
	}

	// ─── pTarget が、pScene の中にまだ存在するか
	static bool IsAlive(SCENE* pScene, const GAME_OBJECT* pTarget);

	// ─── 視点になっているオブジェクトを探す
	GAME_OBJECT* GetViewPoint() const;

	// ─── オブジェクトを作って、layer に追加する
	template <typename T>
	T* AddGameObject(int layer)
	{
		T* lGameObject = new T(m_pSceneManager, m_pCurrentScene);
		lGameObject->Initialize();
		m_gameObject[layer].push_back(lGameObject);

		return lGameObject;
	}

	// ─── T 型のオブジェクトを 1 つ探す
	template <typename T>
	T* GetGameObject()
	{
		for (int lI = 0; lI < LAYER_MAX; lI++)
		{
			for (auto lObj : m_gameObject[lI])
			{
				T* lFind = dynamic_cast<T*>(lObj);
				if (lFind != nullptr)
				{
					return lFind;
				}
			}
		}
		return nullptr;
	}

	// ─── T 型のオブジェクトを全部探す
	template <typename T>
	std::vector<T*> GetGameObjects()
	{
		std::vector<T*> lFinds;
		for (int lI = 0; lI < LAYER_MAX; lI++)
		{
			for (auto lObj : m_gameObject[lI])
			{
				T* lFind = dynamic_cast<T*>(lObj);
				if (lFind != nullptr)
				{
					lFinds.push_back(lFind);
				}
			}
		}
		return lFinds;
	}

	// ─── 全部のレイヤーのオブジェクトを、1 つのリストにして返す
	std::list<GAME_OBJECT*> GetGameObjectList() const
	{
		std::list<GAME_OBJECT*> lAllObjects;
		for (int lI = 0; lI < LAYER_MAX; lI++)
		{
			lAllObjects.insert(lAllObjects.end(), m_gameObject[lI].begin(), m_gameObject[lI].end());
		}
		return lAllObjects;
	}
};
