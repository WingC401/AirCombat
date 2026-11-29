// ============================================================
// Number2D.cpp
// NUMBER_2D クラスの実装
// 数字の画像を使って、整数を画面に表示する。
// 制作者：Chan WingChung
// ============================================================

#include "Number2D.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Texture.h"

#include <string.h>

// ------------------------------------------------------------
// Initialize
// centerX, centerY を中心に、1 桁 digitWidth x digitHeight の大きさで表示する
// 引数：centerX - 中心の X 位置
//        centerY - 中心の Y 位置
//        digitWidth - 数字 1 桁の幅
//        digitHeight - 数字 1 桁の高さ
//        pFileName - ファイル名
// ------------------------------------------------------------
void NUMBER_2D::Initialize(float centerX, float centerY, float digitWidth, float digitHeight, const char* pFileName)
{
	m_centerX = centerX;
	m_centerY = centerY;
	m_digitWidth = digitWidth;
	m_digitHeight = digitHeight;

	// ─── 頂点バッファ生成。
	// 数字の桁数ぶん + マイナス記号 1 枚
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(VERTEX_3D) * QUAD_VERTEX * (DIGIT_MAX + 1);
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	RENDERER::GetDevice()->CreateBuffer(&lBd, NULL, &m_pVertexBuffer);

	m_pTexture = TEXTURE::Load(pFileName);

	CreateShader();

	SetValue(0);
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void NUMBER_2D::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	ReleaseShader();
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void NUMBER_2D::Update()
{
}

// ------------------------------------------------------------
// SetValue
// 表示する値を変える
// 引数：value - 値
// ------------------------------------------------------------
void NUMBER_2D::SetValue(int value)
{
	m_value = value;
	UpdateVertex();
}

// ------------------------------------------------------------
// SetMinDigitCount
// 最低でも表示する桁数を決める
// 引数：count - 数
// ------------------------------------------------------------
void NUMBER_2D::SetMinDigitCount(int count)
{
	if (count < 1) count = 1;
	if (count > DIGIT_MAX) count = DIGIT_MAX;

	m_minDigitCount = count;
	UpdateVertex();
}

// ------------------------------------------------------------
// SetQuad
// 四角形 1 枚ぶんの頂点を書き込む
// 引数：pVertex - 頂点の書き込み先
//        x - X 位置
//        y - Y 位置
//        width - 幅
//        height - 高さ
//        u0 - 画像の横の範囲の始まり
//        u1 - 画像の横の範囲の終わり
// ------------------------------------------------------------
void NUMBER_2D::SetQuad(VERTEX_3D* pVertex, float x, float y, float width, float height, float u0, float u1)
{
	// ─── 左上、右上、左下 / 右上、右下、左下 の順
	const XMFLOAT3 lPosition[QUAD_VERTEX] =
	{
		XMFLOAT3(x, y, 0.0f),
		XMFLOAT3(x + width, y, 0.0f),
		XMFLOAT3(x, y + height, 0.0f),
		XMFLOAT3(x + width, y, 0.0f),
		XMFLOAT3(x + width, y + height, 0.0f),
		XMFLOAT3(x, y + height, 0.0f),
	};
	const XMFLOAT2 lTexCoord[QUAD_VERTEX] =
	{
		XMFLOAT2(u0, 0.0f),
		XMFLOAT2(u1, 0.0f),
		XMFLOAT2(u0, 1.0f),
		XMFLOAT2(u1, 0.0f),
		XMFLOAT2(u1, 1.0f),
		XMFLOAT2(u0, 1.0f),
	};

	for (int lI = 0; lI < QUAD_VERTEX; lI++)
	{
		pVertex[lI].position = lPosition[lI];
		pVertex[lI].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
		pVertex[lI].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		pVertex[lI].texCoord = lTexCoord[lI];
	}
}

// ------------------------------------------------------------
// UpdateVertex
// 今の値に合わせて頂点を作り直す
// 引数：なし
// ------------------------------------------------------------
void NUMBER_2D::UpdateVertex()
{
	if (m_pVertexBuffer == nullptr) return;

	// ─── 符号と、各桁の数字を取り出す
	m_bMinus = (m_value < 0);

	long long lRest = m_value;
	if (lRest < 0) lRest = -lRest;

	int lDigits[DIGIT_MAX] = {};
	m_digitCount = 0;
	do
	{
		lDigits[m_digitCount] = static_cast<int>(lRest % NUMBER_COUNT);
		lRest /= NUMBER_COUNT;
		m_digitCount++;
	} while (lRest > 0 && m_digitCount < DIGIT_MAX);

	// ─── 最低の桁数に足りないぶんは、上の桁を 0 で埋める
	if (m_digitCount < m_minDigitCount)
	{
		m_digitCount = m_minDigitCount;
	}

	// ─── 全体が中心にくるように、左端の位置を決める
	const int lCellCount = m_digitCount + (m_bMinus ? 1 : 0);
	float lX = m_centerX - m_digitWidth * lCellCount * 0.5f;
	const float lY = m_centerY - m_digitHeight * 0.5f;

	VERTEX_3D lVertex[QUAD_VERTEX * (DIGIT_MAX + 1)] = {};

	// ─── マイナス記号
	if (m_bMinus)
	{
		const float lWidth = m_digitWidth * MINUS_WIDTH_RATE;
		const float lHeight = m_digitHeight * MINUS_HEIGHT_RATE;
		SetQuad(&lVertex[QUAD_VERTEX * DIGIT_MAX],
			lX + (m_digitWidth - lWidth) * 0.5f, m_centerY - lHeight * 0.5f, lWidth, lHeight, 0.0f, 0.0f);

		lX += m_digitWidth;
	}

	// ─── 数字
	const float lCellU = 1.0f / NUMBER_COUNT;
	for (int lI = 0; lI < m_digitCount; lI++)
	{
		const int lNumber = lDigits[m_digitCount - 1 - lI];
		SetQuad(&lVertex[QUAD_VERTEX * lI], lX, lY, m_digitWidth, m_digitHeight, lCellU * lNumber, lCellU * (lNumber + 1));

		lX += m_digitWidth;
	}

	// ─── 頂点バッファへ書き込む
	D3D11_MAPPED_SUBRESOURCE lMsr{};
	HRESULT lHr = RENDERER::GetDeviceContext()->Map(m_pVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &lMsr);
	if (FAILED(lHr) || lMsr.pData == nullptr) return;

	memcpy(lMsr.pData, lVertex, sizeof(lVertex));

	RENDERER::GetDeviceContext()->Unmap(m_pVertexBuffer, 0);
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void NUMBER_2D::Draw()
{
	if (!m_bVisible) return;
	if (m_pVertexBuffer == nullptr) return;

	// ─── シェーダーと、2D の投影の設定
	BeginDraw();

	// ─── マトリクス設定
	RENDERER::SetWorldMatrix(XMMatrixIdentity());

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── テクスチャ設定
	RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	if (m_bAdditive) RENDERER::SetAddBlendEnable(true);

	// ─── 数字
	MATERIAL lMaterial{};
	lMaterial.diffuse = m_color;
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	RENDERER::GetDeviceContext()->Draw(QUAD_VERTEX * m_digitCount, 0);

	// ─── マイナス記号
	if (m_bMinus)
	{
		lMaterial.textureEnable = false;
		RENDERER::SetMaterial(lMaterial);

		RENDERER::GetDeviceContext()->Draw(QUAD_VERTEX, QUAD_VERTEX * DIGIT_MAX);
	}

	if (m_bAdditive) RENDERER::SetAddBlendEnable(false);
}
