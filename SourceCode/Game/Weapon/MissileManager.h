// ============================================================
// MissileManager.h
// MISSILE_MANAGER クラスの宣言
// ミサイルをまとめて生成し、使い回す。描画に使う円柱のメッシュもここで 1 つだけ持つ
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\PoolManager.h"
#include "Framework\Math\Vector3.h"
#include <vector>

class MISSILE;
class GAME_OBJECT;
class SMOKE;

// ─── ミサイルをまとめて生成し、使い回す
class MISSILE_MANAGER : public POOL_MANAGER<MISSILE>
{
private:
	static constexpr int MISSILE_MAX       = 32; // 同時に飛ばせるミサイルの数
	static constexpr int CYLINDER_DIVISION = 12; // 円柱の分割数

	SMOKE* m_pSmoke = nullptr; // ミサイルの通った跡に出す煙

	// ─── 全ミサイルで共有する円柱メッシュとシェーダー
	ID3D11Buffer*       m_pVertexBuffer = nullptr;
	ID3D11InputLayout*  m_pVertexLayout = nullptr;
	ID3D11VertexShader* m_pVertexShader = nullptr;
	ID3D11PixelShader*  m_pPixelShader  = nullptr;
	int                 m_vertexCount   = 0;

	void CreateCylinderMesh();

public:
	MISSILE_MANAGER(SCENE* pScene) : POOL_MANAGER<MISSILE>(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;

	// ─── ミサイルを発射する
	MISSILE* Spawn(GAME_OBJECT* pOwner, GAME_OBJECT* pTarget, const VECTOR3& position, const VECTOR3& direction, float damage);

	// ─── target を追いかけているミサイルのうち、maxDistance 以内で一番近いもの
	MISSILE* GetIncomingMissile(const GAME_OBJECT* pTarget, float maxDistance) const;

	// ─── target を追いかけている最中のミサイルの数
	int GetHomingCount(const GAME_OBJECT* pTarget) const;

	// ─── from を追いかけているミサイルのうち、center から range 以内のものの目標を to に変える
	void ChangeTarget(const GAME_OBJECT* pFrom, GAME_OBJECT* pTo, const VECTOR3& center, float range);

	// ─── target を追いかけているミサイルの目標を外す
	void LoseTarget(const GAME_OBJECT* pTarget);

	// ─── 円柱メッシュを描画する
	void DrawMesh();

	SMOKE* GetSmoke() const { return m_pSmoke; }
};
