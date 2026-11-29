// ============================================================
// Bloom.cpp
// BLOOM クラスの実装
// ブルーム: 画面の中で特に明るい部分だけを、にじませて光らせる。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Bloom.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"

// ─── シェーダーへ渡す値
struct BLOOM_PARAM
{
	// ─── ぼかすときに、隣の点を読みに行く幅
	XMFLOAT2 blurStep;
	float threshold;
	float intensity;
	// ─── 白黒にする割合
	float monochrome;
	// ─── 16 バイト単位にそろえるための詰め物
	float dummy[3];
};

// ─── 描画先の形式。1 を超える明るさも記録できる
static const DXGI_FORMAT BLOOM_FORMAT = DXGI_FORMAT_R16G16B16A16_FLOAT;

// ------------------------------------------------------------
// CreateRenderTarget
// 描画先を作る。sampleCount が 2 以上ならマルチサンプル
// 引数：width - 幅
//        height - 高さ
//        sampleCount - マルチサンプルの数
//        pTexture - テクスチャ
//        pRtv - 描画先の受け取り先
//        pSrv - シェーダーで読むための受け取り先
// ------------------------------------------------------------
void BLOOM::CreateRenderTarget(int width, int height, int sampleCount,
	ID3D11Texture2D** pTexture,
	ID3D11RenderTargetView** pRtv,
	ID3D11ShaderResourceView** pSrv)
{
	if (pTexture == nullptr || pRtv == nullptr) return;

	D3D11_TEXTURE2D_DESC lDesc{};
	lDesc.Width = width;
	lDesc.Height = height;
	lDesc.MipLevels = 1;
	lDesc.ArraySize = 1;
	lDesc.Format = BLOOM_FORMAT;
	lDesc.SampleDesc.Count = sampleCount;
	lDesc.SampleDesc.Quality = 0;
	lDesc.Usage = D3D11_USAGE_DEFAULT;
	lDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

	HRESULT lHr = RENDERER::GetDevice()->CreateTexture2D(&lDesc, nullptr, pTexture);
	assert(SUCCEEDED(lHr) && (*pTexture != nullptr));

	lHr = RENDERER::GetDevice()->CreateRenderTargetView(*pTexture, nullptr, pRtv);
	assert(SUCCEEDED(lHr) && (*pRtv != nullptr));

	// ─── シェーダーで読む用
	if (pSrv != nullptr)
	{
		lHr = RENDERER::GetDevice()->CreateShaderResourceView(*pTexture, nullptr, pSrv);
		assert(SUCCEEDED(lHr) && (*pSrv != nullptr));
	}
}

// ------------------------------------------------------------
// GetScreenSampleCount
// 今の画面の奥行きバッファが、何サンプルのマルチサンプルかを調べる
// 引数：なし
// ------------------------------------------------------------
int BLOOM::GetScreenSampleCount()
{
	// ─── 今使われている奥行きバッファを取り出して、その設定を見る
	ID3D11RenderTargetView* lRtv = nullptr;
	ID3D11DepthStencilView* lDsv = nullptr;
	RENDERER::GetDeviceContext()->OMGetRenderTargets(1, &lRtv, &lDsv);

	int lSampleCount = 1;
	if (lDsv != nullptr)
	{
		ID3D11Resource* lResource = nullptr;
		lDsv->GetResource(&lResource);
		if (lResource != nullptr)
		{
			D3D11_TEXTURE2D_DESC lDesc{};
			static_cast<ID3D11Texture2D*>(lResource)->GetDesc(&lDesc);
			if (lDesc.SampleDesc.Count > 0)
			{
				lSampleCount = static_cast<int>(lDesc.SampleDesc.Count);
			}
			lResource->Release();
		}
	}

	// ─── OMGetRenderTargets で増えた参照を戻す
	if (lRtv != nullptr) lRtv->Release();
	if (lDsv != nullptr) lDsv->Release();

	return lSampleCount;
}

// ------------------------------------------------------------
// CreateQuadMesh
// 四角形のメッシュを作る
// 引数：なし
// ------------------------------------------------------------
void BLOOM::CreateQuadMesh()
{
	// ─── 画面全体を覆う四角形。位置はそのまま画面の座標として使う。
	// 左上、右上、左下、右下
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
		lVertex[lI].normal = XMFLOAT3(0.0f, 0.0f, 0.0f);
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
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void BLOOM::Initialize()
{
	// ─── シーンを描く先。画面の奥行きバッファと一緒に使うので、マルチサンプルの数を画面に合わせる
	CreateRenderTarget(SCREEN_WIDTH, SCREEN_HEIGHT, GetScreenSampleCount(), &m_pSceneTexture, &m_pSceneRTV, nullptr);

	// ─── シーンをまとめた結果を入れる先と、ぼかしに使う小さい描画先
	CreateRenderTarget(SCREEN_WIDTH, SCREEN_HEIGHT, 1, &m_pResolveTexture, &m_pResolveRTV, &m_pResolveSRV);
	CreateRenderTarget(SCREEN_WIDTH / BLOOM_DOWN_SCALE, SCREEN_HEIGHT / BLOOM_DOWN_SCALE, 1, &m_pBrightTexture, &m_pBrightRTV, &m_pBrightSRV);
	CreateRenderTarget(SCREEN_WIDTH / BLOOM_DOWN_SCALE, SCREEN_HEIGHT / BLOOM_DOWN_SCALE, 1, &m_pBlurTexture, &m_pBlurRTV, &m_pBlurSRV);

	CreateQuadMesh();

	// ─── シェーダー読み込み
	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\bloomVS.cso");

	RENDERER::CreatePixelShader(&m_pBrightPixelShader,
		"shader\\bloomBrightPS.cso");
	RENDERER::CreatePixelShader(&m_pBlurPixelShader,
		"shader\\bloomBlurPS.cso");
	RENDERER::CreatePixelShader(&m_pCompositePixelShader,
		"shader\\bloomCompositePS.cso");

	// ─── シェーダーへ渡す値を入れるバッファ
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DEFAULT;
	lBd.ByteWidth = sizeof(BLOOM_PARAM);
	lBd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	lBd.CPUAccessFlags = 0;

	RENDERER::GetDevice()->CreateBuffer(&lBd, nullptr, &m_pParamBuffer);

	m_bEnable = true;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void BLOOM::Finalize()
{
	if (m_pParamBuffer != nullptr) { m_pParamBuffer->Release(); m_pParamBuffer = nullptr; }

	if (m_pCompositePixelShader != nullptr) { m_pCompositePixelShader->Release(); m_pCompositePixelShader = nullptr; }
	if (m_pBlurPixelShader != nullptr) { m_pBlurPixelShader->Release(); m_pBlurPixelShader = nullptr; }
	if (m_pBrightPixelShader != nullptr) { m_pBrightPixelShader->Release(); m_pBrightPixelShader = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }

	if (m_pBlurSRV != nullptr) { m_pBlurSRV->Release(); m_pBlurSRV = nullptr; }
	if (m_pBlurRTV != nullptr) { m_pBlurRTV->Release(); m_pBlurRTV = nullptr; }
	if (m_pBlurTexture != nullptr) { m_pBlurTexture->Release(); m_pBlurTexture = nullptr; }

	if (m_pBrightSRV != nullptr) { m_pBrightSRV->Release(); m_pBrightSRV = nullptr; }
	if (m_pBrightRTV != nullptr) { m_pBrightRTV->Release(); m_pBrightRTV = nullptr; }
	if (m_pBrightTexture != nullptr) { m_pBrightTexture->Release(); m_pBrightTexture = nullptr; }

	if (m_pResolveSRV != nullptr) { m_pResolveSRV->Release(); m_pResolveSRV = nullptr; }
	if (m_pResolveRTV != nullptr) { m_pResolveRTV->Release(); m_pResolveRTV = nullptr; }
	if (m_pResolveTexture != nullptr) { m_pResolveTexture->Release(); m_pResolveTexture = nullptr; }

	if (m_pSceneRTV != nullptr) { m_pSceneRTV->Release(); m_pSceneRTV = nullptr; }
	if (m_pSceneTexture != nullptr) { m_pSceneTexture->Release(); m_pSceneTexture = nullptr; }

	if (m_pPrevRTV != nullptr) { m_pPrevRTV->Release(); m_pPrevRTV = nullptr; }
	if (m_pPrevDSV != nullptr) { m_pPrevDSV->Release(); m_pPrevDSV = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void BLOOM::Update()
{
	// ─── 白黒の割合を、決まった時間をかけて切り替える
	const float lStep = GAME_TIME::GetDeltaTime() / BLOOM_MONOCHROME_TIME;
	const float lTarget = m_bMonochrome ? 1.0f : 0.0f;

	m_monochromeRate += ClampFloat(lTarget - m_monochromeRate, -lStep, lStep);
}

// ------------------------------------------------------------
// BeginPostProcess
// シーンを描く前に呼ぶ
// 引数：なし
// ------------------------------------------------------------
void BLOOM::BeginPostProcess()
{
	if (!m_bEnable) return;
	if (m_pSceneRTV == nullptr) return;

	// ─── 今の描画先を覚えておく
	RENDERER::GetDeviceContext()->OMGetRenderTargets(1, &m_pPrevRTV, &m_pPrevDSV);

	// ─── シーンの描画先を、明るさを記録できる描画先に切り替える
	RENDERER::GetDeviceContext()->OMSetRenderTargets(1, &m_pSceneRTV, m_pPrevDSV);

	float lClearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	RENDERER::GetDeviceContext()->ClearRenderTargetView(m_pSceneRTV, lClearColor);
}

// ------------------------------------------------------------
// SetViewport
// 描画する範囲を、描画先の大きさに合わせる
// 引数：width - 幅
//        height - 高さ
// ------------------------------------------------------------
void BLOOM::SetViewport(int width, int height)
{
	D3D11_VIEWPORT lViewport;
	lViewport.Width = (FLOAT)width;
	lViewport.Height = (FLOAT)height;
	lViewport.MinDepth = 0.0f;
	lViewport.MaxDepth = 1.0f;
	lViewport.TopLeftX = 0;
	lViewport.TopLeftY = 0;
	RENDERER::GetDeviceContext()->RSSetViewports(1, &lViewport);
}

// ------------------------------------------------------------
// DrawPass
// source を読んで、pixelShader で target 全体に描く
// 引数：pTarget - 目標
//        pPixelShader - 作ったピクセルシェーダーの受け取り先
//        pSource - 読むテクスチャ
//        blurStep - ぼかすときに、隣の点を読みに行く幅
// ------------------------------------------------------------
void BLOOM::DrawPass(ID3D11RenderTargetView* pTarget, ID3D11PixelShader* pPixelShader,
	ID3D11ShaderResourceView* pSource, const XMFLOAT2& blurStep)
{
	ID3D11DeviceContext* lContext = RENDERER::GetDeviceContext();

	// ─── 描画先
	lContext->OMSetRenderTargets(1, &pTarget, nullptr);

	// ─── シェーダーへ渡す値
	BLOOM_PARAM lParam{};
	lParam.blurStep = blurStep;
	lParam.threshold = BLOOM_THRESHOLD;
	lParam.intensity = BLOOM_INTENSITY;
	lParam.monochrome = m_monochromeRate;
	lContext->UpdateSubresource(m_pParamBuffer, 0, nullptr, &lParam, 0, 0);
	lContext->PSSetConstantBuffers(6, 1, &m_pParamBuffer);

	lContext->PSSetShader(pPixelShader, NULL, 0);
	lContext->PSSetShaderResources(0, 1, &pSource);

	lContext->Draw(m_vertexCount, 0);

	// ─── 読んでいたテクスチャを外す
	ID3D11ShaderResourceView* lNullSRV = nullptr;
	lContext->PSSetShaderResources(0, 1, &lNullSRV);
}

// ------------------------------------------------------------
// EndPostProcess
// シーンを描いた後に呼ぶ
// 引数：なし
// ------------------------------------------------------------
void BLOOM::EndPostProcess()
{
	// ─── Begin で描画先を切り替えていなければ、何もしない
	if (m_pPrevRTV == nullptr) return;

	ID3D11DeviceContext* lContext = RENDERER::GetDeviceContext();

	// ─── 描画先から外してから、マルチサンプルのシーンを普通のテクスチャへまとめる
	lContext->OMSetRenderTargets(1, &m_pResolveRTV, nullptr);
	lContext->ResolveSubresource(m_pResolveTexture, 0, m_pSceneTexture, 0, BLOOM_FORMAT);

	// ─── 画面全体を覆う四角形を描く準備
	lContext->IASetInputLayout(m_pVertexLayout);

	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	lContext->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);
	lContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	lContext->VSSetShader(m_pVertexShader, NULL, 0);

	// ─── 四角形が奥行きを書き換えないようにする
	RENDERER::SetDepthEnable(false);

	const int lSmallWidth = SCREEN_WIDTH / BLOOM_DOWN_SCALE;
	const int lSmallHeight = SCREEN_HEIGHT / BLOOM_DOWN_SCALE;
	SetViewport(lSmallWidth, lSmallHeight);

	// ─── 1. 明るい部分だけを、小さい描画先へ取り出す
	DrawPass(m_pBrightRTV, m_pBrightPixelShader, m_pResolveSRV, XMFLOAT2(0.0f, 0.0f));

	// ─── 2. 横と縦に分けてぼかす
	for (int lI = 0; lI < BLOOM_BLUR_COUNT; lI++)
	{
		// ─── 繰り返すたびに、読みに行く幅を広げる
		const float lScale = static_cast<float>(lI + 1);

		DrawPass(m_pBlurRTV, m_pBlurPixelShader, m_pBrightSRV, XMFLOAT2(lScale / lSmallWidth, 0.0f));
		DrawPass(m_pBrightRTV, m_pBlurPixelShader, m_pBlurSRV, XMFLOAT2(0.0f, lScale / lSmallHeight));
	}

	// ─── 3. 元の描画先に戻して、「シーン + ぼかした光」を描く
	SetViewport(SCREEN_WIDTH, SCREEN_HEIGHT);

	lContext->PSSetShaderResources(1, 1, &m_pBrightSRV);
	DrawPass(m_pPrevRTV, m_pCompositePixelShader, m_pResolveSRV, XMFLOAT2(0.0f, 0.0f));

	ID3D11ShaderResourceView* lNullSRV = nullptr;
	lContext->PSSetShaderResources(1, 1, &lNullSRV);

	// ─── 描画先を、奥行きも含めて元に戻す
	lContext->OMSetRenderTargets(1, &m_pPrevRTV, m_pPrevDSV);

	RENDERER::SetDepthEnable(true);

	// ─── Begin で増えた参照を戻す
	if (m_pPrevRTV != nullptr) { m_pPrevRTV->Release(); m_pPrevRTV = nullptr; }
	if (m_pPrevDSV != nullptr) { m_pPrevDSV->Release(); m_pPrevDSV = nullptr; }
}
