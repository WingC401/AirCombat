// ============================================================
// Scene.h
// SCENE クラスの宣言
// シーンの基底クラス。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <list>
#include <vector>

#include "Framework\CoreClass\GameObjectLayer.h"

class GAME_OBJECT;
class GAME_OBJECT_MANAGER;
class SCENE_MANAGER;
class GAME_INPUT;
class RENDERER;
class MANAGER;

// ─── シーンの基底クラス
class SCENE
{
protected:
	std::list<MANAGER*>  m_managerList;                  // マネージャ
	GAME_OBJECT_MANAGER* m_pGameObjectManager = nullptr; // GAME_OBJECT を管理するマネージャ

	SCENE_MANAGER* m_pSceneManager = nullptr;

	int m_sceneName = -1; // シーンの種類

	GAME_INPUT* m_pInput    = nullptr;
	RENDERER*   m_pRenderer = nullptr;

public:
	SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput);
	virtual ~SCENE() {}

	// ─── このシーンが使うリソースを先に読み込む
	virtual void Preload() {}

	virtual void Initialize() = 0;
	virtual void Finalize();
	virtual void Update();
	virtual void Draw();

	void      SetRenderer(RENDERER* pRenderer) { m_pRenderer = pRenderer; }

	SCENE_MANAGER* GetSceneManager() { return m_pSceneManager; }

	int GetSceneName() const { return m_sceneName; }

	// ─── このシーンのあいだ、マウスで操作するか
	virtual bool IsMouseCapture() const { return false; }

	// ─── GAME_OBJECT の追加・検索は、このマネージャから行う
	GAME_OBJECT_MANAGER* GetGameObjectManager() const { return m_pGameObjectManager; }

	template <typename T>
	T* AddManager()
	{
		T* lManager = new T(this);
		lManager->Initialize();
		m_managerList.push_back(lManager);

		return lManager;
	}

	template <typename T>
	T* GetManager()
	{
		for (auto lMgr : m_managerList)
		{
			T* lFind = dynamic_cast<T*>(lMgr);
			if (lFind != nullptr)
			{
				return lFind;
			}
		}

		return nullptr;
	}
};
