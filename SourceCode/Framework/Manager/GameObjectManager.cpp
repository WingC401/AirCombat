// ============================================================
// GameObjectManager.cpp
// GAME_OBJECT_MANAGER クラスの実装
// シーンの中の GAME_OBJECT を、レイヤーごとに持って管理する。
// 制作者：Chan WingChung
// ============================================================

#include "GameObjectManager.h"

#include "Framework\CoreClass\GameObject.h"

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void GAME_OBJECT_MANAGER::Finalize()
{
	// ─── オブジェクトの終了処理と解放
	for (int lI = 0; lI < LAYER_MAX; ++lI)
	{
		for (auto lGameObject : m_gameObject[lI])
		{
			if (lGameObject != nullptr) lGameObject->Finalize();
			delete lGameObject;
		}
		m_gameObject[lI].clear();
	}
}

// ------------------------------------------------------------
// Update
// 全部のオブジェクトを、レイヤーの順に更新する
// 引数：なし
// ------------------------------------------------------------
void GAME_OBJECT_MANAGER::Update()
{
	for (int lI = 0; lI < LAYER_MAX; ++lI)
	{
		for (auto lGameObject : m_gameObject[lI])
		{
			lGameObject->Update();
		}
	}
}

// ------------------------------------------------------------
// LateUpdate
// 破棄の予約がされたオブジェクトを解放する
// 引数：なし
// ------------------------------------------------------------
void GAME_OBJECT_MANAGER::LateUpdate()
{
	// ─── 破棄フラグの立ったオブジェクトを解放
	for (int lI = 0; lI < LAYER_MAX; ++lI)
	{
		m_gameObject[lI].remove_if([](GAME_OBJECT* pGameObject)
			{
				return pGameObject->ObjectDestroy();
			});
	}
}

// ------------------------------------------------------------
// DrawLayer
// layer のオブジェクトを描く
// 引数：layer - レイヤー
// ------------------------------------------------------------
void GAME_OBJECT_MANAGER::DrawLayer(int layer)
{
	if (layer < 0 || layer >= LAYER_MAX) return;

	for (auto lGameObject : m_gameObject[layer])
	{
		if (lGameObject == nullptr) continue;
		lGameObject->Draw();
	}
}

// ------------------------------------------------------------
// SortByDistance
// layer のオブジェクトを、position から遠い順に並べ替える
// 引数：layer - レイヤー
//        position - 位置
// ------------------------------------------------------------
void GAME_OBJECT_MANAGER::SortByDistance(int layer, const VECTOR3& position)
{
	if (layer < 0 || layer >= LAYER_MAX) return;

	// ─── [&] を付けると、ラムダ式の中から position を参照できる
	m_gameObject[layer].sort([&](GAME_OBJECT* pObject1, GAME_OBJECT* pObject2)
		{
			return pObject1->GetDistanceToCamera(position) > pObject2->GetDistanceToCamera(position);
		}
	);
}

// ------------------------------------------------------------
// IsAlive
// 指定したオブジェクトが、まだシーンに存在するか
// 引数：pTarget - 目標
// ------------------------------------------------------------
bool GAME_OBJECT_MANAGER::IsAlive(const GAME_OBJECT* pTarget) const
{
	if (pTarget == nullptr) return false;

	for (int lI = 0; lI < LAYER_MAX; ++lI)
	{
		for (auto lGameObject : m_gameObject[lI])
		{
			if (lGameObject == pTarget)
			{
				return !lGameObject->GetDestroyFlag() && lGameObject->IsActive();
			}
		}
	}
	return false;
}

// ------------------------------------------------------------
// GetViewPoint
// 視点になっているオブジェクトを探す
// 引数：なし
// ------------------------------------------------------------
GAME_OBJECT* GAME_OBJECT_MANAGER::GetViewPoint() const
{
	for (int lI = 0; lI < LAYER_MAX; ++lI)
	{
		for (auto lGameObject : m_gameObject[lI])
		{
			if (lGameObject != nullptr && lGameObject->IsViewPoint()) return lGameObject;
		}
	}
	return nullptr;
}

// ------------------------------------------------------------
// IsAlive
// pTarget が、pScene の中にまだ存在するか
// 引数：pScene - シーン
//        pTarget - 目標
// ------------------------------------------------------------
bool GAME_OBJECT_MANAGER::IsAlive(SCENE* pScene, const GAME_OBJECT* pTarget)
{
	if (pScene == nullptr) return false;

	GAME_OBJECT_MANAGER* lGameObjectManager = pScene->GetGameObjectManager();
	if (lGameObjectManager == nullptr) return false;

	return lGameObjectManager->IsAlive(pTarget);
}
