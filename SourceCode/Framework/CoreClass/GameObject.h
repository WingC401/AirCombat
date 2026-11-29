// ============================================================
// GameObject.h
// GAME_OBJECT クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"
#include <list>

class SCENE;
class SCENE_MANAGER;
class STATE;
class COMPONENT;

class GAME_OBJECT
{
public:

	enum GAME_OBJECT_TYPE
	{
		OBJECT_TYPE_NONE = 0,
		OBJECT_TYPE_PLAYER,
		OBJECT_TYPE_ENEMY,
		OBJECT_TYPE_PLAYER_BULLET,
		OBJECT_TYPE_ENEMY_BULLET,
		OBJECT_TYPE_FIELD,
		OBJECT_TYPE_EFFECT
	};

protected:
	bool m_bDestroy = false;
	
	VECTOR3 m_position{ 0.0f, 0.0f, 0.0f };
	VECTOR3 m_rotation{ 0.0f, 0.0f, 0.0f };
	VECTOR3 m_scale{ 1.0f, 1.0f, 1.0f };

	SCENE_MANAGER* m_pSceneManager = nullptr;
	SCENE*         m_pScene        = nullptr;

	std::vector<STATE*> m_statesList;

	std::list<COMPONENT*> m_pendingComponentsList;
	std::list<COMPONENT*> m_componentsList;

	GAME_OBJECT_TYPE m_gameObjectType = GAME_OBJECT_TYPE::OBJECT_TYPE_NONE;

public:
	GAME_OBJECT(SCENE_MANAGER* pSceneManager, SCENE* pScene)
		: m_pSceneManager(pSceneManager), m_pScene(pScene) {}
	virtual ~GAME_OBJECT();

	virtual void Initialize() {}
	virtual void Finalize()   {}
	virtual void Update()     {}
	virtual void Draw()       {}

	void SetDestroy()           { m_bDestroy = true; }
	bool GetDestroyFlag() const { return m_bDestroy; }
	bool ObjectDestroy();

	// ─── 使われている最中か
	virtual bool IsActive() const { return true; }

	// ─── 視点か
	virtual bool IsViewPoint() const { return false; }

	VECTOR3 GetPosition() const { return m_position; }
	VECTOR3 GetRotation() const { return m_rotation; }
	VECTOR3 GetRight() const;
	VECTOR3 GetForward() const;
	VECTOR3 GetUp() const;
	float   GetDistanceToCamera(VECTOR3 position) const;
	SCENE*  GetScene() const    { return m_pScene; }

	void SetPosition(const VECTOR3& position) { m_position = position; }
	void SetRotation(const VECTOR3& rotation) { m_rotation = rotation; }
	void SetScale(const VECTOR3& scale)       { m_scale = scale; }

	GAME_OBJECT_TYPE GetGameObjectType() const                { return m_gameObjectType; }

	// ─── ダメージを受ける
	virtual void TakeDamage(float damage) {}

	virtual void OnCollisionEnter(GAME_OBJECT* pOther) {};
	virtual void OnCollisionExit(GAME_OBJECT* pOther)  {};

	// ─── コンポーネントを追加
	template<typename T>
	T* AddComponent(GAME_OBJECT* pOwner)
	{
		T* lNewComponent = new T(pOwner);
		m_pendingComponentsList.push_back(lNewComponent);
		return lNewComponent;
	}
	// ─── 予約コンポーネントをアタッチ
	void RegisterPendingComponents();
	template<typename T>
	T* GetComponent()
	{
		for (COMPONENT* lComponent : m_componentsList) {
			T* lCastedComponent = dynamic_cast<T*>(lComponent);
			if (lCastedComponent) {
				return lCastedComponent;
			}
		}
		return nullptr;
	}
};
