// ============================================================
// Explosion.h
// EXPLOSION クラスの宣言
// 爆発。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Effect.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Math\Vector3.h"
#include <vector>

// ─── 爆発
class EXPLOSION : public EFFECT
{
public:
	static constexpr float EXPLOSION_LIFE_TIME = 1.2f; // 爆発が始まってから消えるまでの時間
	static constexpr float EXPLOSION_SIZE      = 6.0f; // 爆発の大きさ

	// ─── 画像に並んでいるコマの数
	static constexpr int EXPLOSION_FRAME_X = 13;
	static constexpr int EXPLOSION_FRAME_Y = 13;

	// ─── 画像全体の大きさと、コマ 1 つの大きさ
	static constexpr float EXPLOSION_TEXTURE_SIZE = 512.0f;
	static constexpr float EXPLOSION_FRAME_PIXEL  = 39.0f;

	static constexpr float EXPLOSION_RATE_RED = 0.4f; // 色が切り替わる時点

private:
	static constexpr int EXPLOSION_MAX    = 16; // 同時に出せる爆発の数
	static constexpr int EXPLOSION_VERTEX = 12; // 爆発 1 つを描くのに使う頂点の数

	// ─── 爆発 1 つの状態
	struct EXPLOSION_PARTICLE
	{
		VECTOR3 position;
		float   age = 0.0f;

		// ─── 板の面の中での回転
		float angle    = 0.0f;
		bool  isActive = false;
	};
	EXPLOSION_PARTICLE m_explosion[EXPLOSION_MAX];
	int                m_nextIndex = 0; // 次に使う番号

	std::vector<VERTEX_3D> m_vertices; // このフレームに描く頂点

	ID3D11Buffer*             m_pVertexBuffer = nullptr;
	ID3D11InputLayout*        m_pVertexLayout = nullptr;
	ID3D11VertexShader*       m_pVertexShader = nullptr;
	ID3D11PixelShader*        m_pPixelShader  = nullptr;
	ID3D11ShaderResourceView* m_pTexture      = nullptr;

	// ─── 爆発の状態から、頂点を作る
	void BuildVertices();

public:
	EXPLOSION(SCENE* pScene) : EFFECT(pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── position で爆発を起こす
	void Spawn(const VECTOR3& position);

	// ─── 今出ている爆発の数
	int GetActiveCount() const;
};
