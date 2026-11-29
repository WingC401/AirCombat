// ============================================================
// Wave.cpp
// WAVE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Wave.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void WAVE::Initialize()
{

	// ─── 頂点バッファ生成
	{
		for (int lX = 0; lX < 21; lX++)
		{
			for (int lZ = 0; lZ < 21; lZ++)
			{
				m_vertex[lX][lZ].position =
					XMFLOAT3((lX - 10) * 5.0f, 0.0f, (lZ - 10) * -5.0f);
				m_vertex[lX][lZ].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
				m_vertex[lX][lZ].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				m_vertex[lX][lZ].texCoord = XMFLOAT2(lX, lZ);
			}
		}

		// ─── 法線ベクトル算出

		D3D11_BUFFER_DESC lBd;
		ZeroMemory(&lBd, sizeof(lBd));
		lBd.Usage = D3D11_USAGE_DYNAMIC;
		lBd.ByteWidth = sizeof(VERTEX_3D) * 21 * 21;
		lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		D3D11_SUBRESOURCE_DATA lSd;
		ZeroMemory(&lSd, sizeof(lSd));
		lSd.pSysMem = m_vertex;

		RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);
	}

	// ─── インデックスバッファ生成
	{
		unsigned int lIndex[((21 + 1) * 2) * 20 - 2];

		int lI = 0;
		for (int lX = 0; lX < 20; lX++)
		{
			for (int lZ = 0; lZ < 21; lZ++)
			{
				lIndex[lI] = lX * 21 + lZ;
				lI++;

				lIndex[lI] = (lX + 1) * 21 + lZ;
				lI++;
			}

			if (lX == 19)
				break;

			lIndex[lI] = (lX + 1) * 21 + 20;
			lI++;

			lIndex[lI] = (lX + 1) * 21;
			lI++;
		}

		D3D11_BUFFER_DESC lBd;
		ZeroMemory(&lBd, sizeof(lBd));
		lBd.Usage = D3D11_USAGE_DEFAULT;
		lBd.ByteWidth = sizeof(unsigned int) * ((22 * 2) * 20 - 2);
		lBd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		lBd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA lSd;
		ZeroMemory(&lSd, sizeof(lSd));
		lSd.pSysMem = lIndex;

		RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pIndexBuffer);
	}

	// ─── テクスチャ読み込み
	TexMetadata lMetadata;
	ScratchImage lImage;
	LoadFromWICFile(L"asset\\texture\\water.jpg", WIC_FLAGS_NONE, &lMetadata, lImage);
	CreateShaderResourceView(RENDERER::GetDevice(), lImage.GetImages(), 
							lImage.GetImageCount(), lMetadata, &m_pTexture);
	assert(m_pTexture);

	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void WAVE::Finalize()
{

	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	if (m_pTexture != nullptr) { m_pTexture->Release(); m_pTexture = nullptr; }

	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }

}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void WAVE::Update()
{
	const float lDt = 1.0f / 60.0f;
	m_time += lDt;

	// ─── パラメータ
	const float lAmax = 0.5f;      // 外周の最大高さ
	const float lP = 1.2f;      // 外周へ強くする指数
	const float lLambda = 10.0f;   // 波長
	const float lSpeed = 10.0f;    // 波の進む速さ
	const float lBowlDepth = 1.0f;   // 凹みの深さ
	const float lBowlSigma = 15.0f;  // 凹みの半径

	// ─── 中心※水面の中心にしたいなら 0,0 でOK
	const float lCx = 0.0f;
	const float lCz = 0.0f;

	// ─── メッシュの最大半径
	// 今の頂点配置: x,z が -50 ～ +50 くらい
	const float lRmax = 15.0f;

	const float lK = 2.0f * 3.14159265f / lLambda; // 波数
	const float lW = lSpeed * lK;                   // 角周波数

	for (int lX = 0; lX < 21; lX++)
	{
		for (int lZ = 0; lZ < 21; lZ++)
		{
			float lWx = m_vertex[lX][lZ].position.x;
			float lWz = m_vertex[lX][lZ].position.z;

			float lDx = lWx - lCx;
			float lDz = lWz - lCz;
			float lR = sqrtf(lDx * lDx + lDz * lDz);

			// ─── 0～1に正規化して、外周ほど大きく
			float lRn = lR / lRmax;
			if (lRn < 0.0f) lRn = 0.0f;
			if (lRn > 1.0f) lRn = 1.0f;

			// ─── 外側ほど強い振幅カーブ
			float lAmp = lAmax * powf(lRn, lP);

			// ─── 同心円波
			float lWave = lAmp * sinf(lK * lR - lW * m_time);
			lWave += (lAmp * 0.35f) * sinf(lK * 2.1f * lR - lW * 1.25f * m_time);

			// ─── 中心の凹み
			float lSigma2 = lBowlSigma * lBowlSigma;
			float lBowl = -lBowlDepth * expf(-(lR * lR) / (2.0f * lSigma2));

			// ─── 合成
			float lY = lWave + lBowl;

			m_vertex[lX][lZ].position.y = lY;
		}
	}

	// ─── 頂点バッファ更新
	D3D11_MAPPED_SUBRESOURCE lMsr;
	RENDERER::GetDeviceContext()->Map(m_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	memcpy(lMsr.pData, m_vertex, sizeof(VERTEX_3D) * 21 * 21);
	RENDERER::GetDeviceContext()->Unmap(m_pVertexBuffer, 0);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void WAVE::Draw()
{
	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── ワールドマトリクス設定
	XMMATRIX lWorld, lScale, lRot, lTrans;
	lScale = XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
	lRot = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
	lTrans = XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
	lWorld = lScale * lRot * lTrans;
	RENDERER::SetWorldMatrix(lWorld);

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── インデックスバッファ設定
	RENDERER::GetDeviceContext()->IASetIndexBuffer(
		m_pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	// ─── テクスチャ設定
	RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	// ─── ポリゴン描画
	RENDERER::GetDeviceContext()->DrawIndexed((22 * 2) * 20 - 2, 0, 0);

}
