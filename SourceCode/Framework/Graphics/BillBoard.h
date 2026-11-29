// ============================================================
// BillBoard.h
// BILL_BOARD クラスの宣言
// 常にカメラの方を向く板を、インスタンス描画でまとめて描く。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"

// ─── ビルボード 1 枚ぶんの描画データ
struct BILLBOARD_INSTANCE
{
	XMFLOAT4X4 world;
	XMFLOAT4   color;
};

// ─── 常にカメラの方を向く板を、インスタンス描画でまとめて描く
class BILL_BOARD
{
private:
	// ─── 全部の板で共有するメッシュ、板ごとのデータを入れるバッファ、シェーダー、テクスチャ
	ID3D11Buffer*             m_pVertexBuffer   = nullptr;
	ID3D11Buffer*             m_pInstanceBuffer = nullptr;
	ID3D11InputLayout*        m_pVertexLayout   = nullptr;
	ID3D11VertexShader*       m_pVertexShader   = nullptr;
	ID3D11PixelShader*        m_pPixelShader    = nullptr;
	ID3D11ShaderResourceView* m_pTexture        = nullptr;
	int                       m_vertexCount     = 0;

	int m_instanceMax = 0; // 一度に渡せる描画データの数

	// ─── 板のメッシュを作る
	void CreateQuadMesh();

public:
	// ─── fileName: 板に貼る画像、instanceMax: 一度に描く板の数の上限
	void Initialize(const char* pFileName, int instanceMax);
	void Finalize();

	static XMMATRIX           GetFacingMatrix(const XMMATRIX& view);
	static BILLBOARD_INSTANCE MakeInstance(const VECTOR3& position, float size, float angle, const XMFLOAT4& color, const XMMATRIX& facing);

	// ─── 描画データをバッファへ書き込む
	bool SetInstances(const BILLBOARD_INSTANCE* pInstances, int count);

	void Begin();
	void Draw(int start, int count, bool bAdditive);
	void End();
};
