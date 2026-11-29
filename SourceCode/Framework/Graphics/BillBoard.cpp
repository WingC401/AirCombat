// ============================================================
// BillBoard.cpp
// BILL_BOARD クラスの実装
// 常にカメラの方を向く板を、インスタンス描画でまとめて描く。
// 制作者：Chan WingChung
// ============================================================

#include "BillBoard.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Texture.h"

#include <string.h>

// ------------------------------------------------------------
// Initialize
// fileName: 板に貼る画像、instanceMax: 一度に描く板の数の上限
// 引数：pFileName - ファイル名
//        instanceMax - 一度に描く数の上限
// ------------------------------------------------------------
void BILL_BOARD::Initialize(const char* pFileName, int instanceMax)
{
	CreateQuadMesh();

	// ─── 板ごとのデータを入れるバッファ
	m_instanceMax = instanceMax;

	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(BILLBOARD_INSTANCE) * m_instanceMax;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pInstanceBuffer);

	// ─── テクスチャ読み込み
	m_pTexture = TEXTURE::Load(pFileName);

	// ─── シェーダー読み込み
	RENDERER::CreateVertexShaderInstanced(&m_pVertexShader, &m_pVertexLayout,
		"shader\\bulletInstancedVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\bulletInstancedPS.cso");
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void BILL_BOARD::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	if (m_pInstanceBuffer != nullptr) { m_pInstanceBuffer->Release(); m_pInstanceBuffer = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// CreateQuadMesh
// 板のメッシュを作る
// 引数：なし
// ------------------------------------------------------------
void BILL_BOARD::CreateQuadMesh()
{
	// ─── 左上、右上、左下、右下
	const XMFLOAT3 lPosition[4] =
	{
		XMFLOAT3(-1.0f, 1.0f, 0.0f),
		XMFLOAT3(1.0f, 1.0f, 0.0f),
		XMFLOAT3(-1.0f, -1.0f, 0.0f),
		XMFLOAT3(1.0f, -1.0f, 0.0f),
	};
	const XMFLOAT2 lTexCoord[4] =
	{
		XMFLOAT2(0.0f, 0.0f),
		XMFLOAT2(1.0f, 0.0f),
		XMFLOAT2(0.0f, 1.0f),
		XMFLOAT2(1.0f, 1.0f),
	};

	// ─── 三角形 2 枚。カリングで消えないよう、表向きと裏向きの両方を入れる
	const int lOrder[12] = { 0, 1, 2, 1, 3, 2, 0, 2, 1, 1, 2, 3 };

	VERTEX_3D lVertex[12]{};
	for (int lI = 0; lI < 12; lI++)
	{
		lVertex[lI].position = lPosition[lOrder[lI]];
		lVertex[lI].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
		lVertex[lI].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		lVertex[lI].texCoord = lTexCoord[lOrder[lI]];
	}
	m_vertexCount = 12;

	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DEFAULT;
	lBd.ByteWidth = sizeof(lVertex);
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA lSd{};
	lSd.pSysMem = lVertex;

	RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);
}

// ------------------------------------------------------------
// GetFacingMatrix
// 板をカメラの方へ向ける回転
// 引数：view - ビュー行列
// ------------------------------------------------------------
XMMATRIX BILL_BOARD::GetFacingMatrix(const XMMATRIX& view)
{
	XMMATRIX lInvView = XMMatrixInverse(nullptr, view);
	lInvView.r[3] = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);

	return lInvView;
}

// ------------------------------------------------------------
// MakeInstance
// 板 1 枚ぶんの描画データを作る。
// size: 板の中心から端までの長さ、angle: 板の面の中での回転、facing: GetFacingMatrix の結果
// 引数：position - 位置
//        size - 大きさ
//        angle - 角度
//        color - 色
//        facing - 板をカメラの方へ向ける回転
// ------------------------------------------------------------
BILLBOARD_INSTANCE BILL_BOARD::MakeInstance(const VECTOR3& position, float size, float angle, const XMFLOAT4& color, const XMMATRIX& facing)
{
	// ─── マトリクス設定
	XMMATRIX lWorld, lScale, lRot, lTrans;
	lScale = XMMatrixScaling(size, size, size);
	lRot = XMMatrixRotationZ(angle);
	lTrans = XMMatrixTranslation(position.x, position.y, position.z);
	lWorld = lScale * lRot * facing * lTrans;

	BILLBOARD_INSTANCE lInstance{};
	// ─── シェーダー側で 4 行をそのまま行列に組み直すので、転置しないで渡す
	XMStoreFloat4x4(&lInstance.world, lWorld);
	lInstance.color = color;

	return lInstance;
}

// ------------------------------------------------------------
// SetInstances
// 描画データをバッファへ書き込む
// 引数：pInstances - 描画データの配列
//        count - 数
// ------------------------------------------------------------
bool BILL_BOARD::SetInstances(const BILLBOARD_INSTANCE* pInstances, int count)
{
	if (m_pVertexBuffer == nullptr || m_pInstanceBuffer == nullptr) return false;
	if (m_pVertexShader == nullptr || m_pVertexLayout == nullptr || m_pPixelShader == nullptr) return false;
	if (pInstances == nullptr || count <= 0) return false;

	// ─── バッファに入る数まで
	if (count > m_instanceMax) count = m_instanceMax;

	D3D11_MAPPED_SUBRESOURCE lMsr{};
	HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pInstanceBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	if (FAILED(lHr) || lMsr.pData == nullptr) return false;

	memcpy(lMsr.pData, pInstances, sizeof(BILLBOARD_INSTANCE) * count);

	RENDERER::GetDeviceContext()->Unmap(m_pInstanceBuffer, 0);

	return true;
}

// ------------------------------------------------------------
// Begin
// 描く準備
// 引数：なし
// ------------------------------------------------------------
void BILL_BOARD::Begin()
{
	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── このシェーダーはライトを見る。色をそのまま出したいので、ライトを切る
	LIGHT lLight{};
	lLight.enable = false;
	RENDERER::SetLight(lLight);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	// ─── 頂点バッファ設定
	ID3D11Buffer* lBuffers[2] = { m_pVertexBuffer, m_pInstanceBuffer };
	UINT lStrides[2] = { sizeof(VERTEX_3D), sizeof(BILLBOARD_INSTANCE) };
	UINT lOffsets[2] = { 0, 0 };
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 2, lBuffers, lStrides, lOffsets);

	// ─── テクスチャ設定
	RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// ─── 板同士が隠し合わないよう、奥行きは書き込まない
	RENDERER::SetDepthEnable(false);
}

// ------------------------------------------------------------
// Draw
// 書き込んだ描画データの start 番目から count 枚を描く
// 引数：start - 始まりの位置
//        count - 数
//        bAdditive - 加算合成で描くか
// ------------------------------------------------------------
void BILL_BOARD::Draw(int start, int count, bool bAdditive)
{
	if (count <= 0) return;

	if (bAdditive) RENDERER::SetAddBlendEnable(true);

	RENDERER::GetDeviceContext()->DrawInstanced(m_vertexCount, count, 0, start);

	if (bAdditive) RENDERER::SetAddBlendEnable(false);
}

// ------------------------------------------------------------
// End
// 描き終わり
// 引数：なし
// ------------------------------------------------------------
void BILL_BOARD::End()
{
	RENDERER::SetDepthEnable(true);
}
