// ============================================================
// MotionBlur.cpp
// MOTION_BLUR クラスの実装
// スピード線: 画面の外側に、中心から外へ流れる線を出す。線の上だけ、絵を外へずらしてぼかす。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "MotionBlur.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Time\GameTime.h"

// ─── シェーダーへ渡す値
struct MOTION_BLUR_PARAM
{
	// ─── 線の集まる点
	XMFLOAT2 center;
	// ─── 全体の強さ
	float power;
	// ─── 経過時間
	float time;

	float lineCount;
	float lineDensity;
	float distortion;
	float maskSize;

	float maskEdge;
	// ─── 画面の横と縦の比
	float aspect;
	float animationSpeed;
	// ─── 16 バイト単位にそろえるための詰め物
	float dummy;
};

// ------------------------------------------------------------
// CreateQuadMesh
// 画面全体を覆う四角形を作る
// 引数：なし
// ------------------------------------------------------------
void MOTION_BLUR::CreateQuadMesh()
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
void MOTION_BLUR::Initialize()
{
	// ─── 今の描画先の形式とマルチサンプルの設定を調べる。
	// 自分の描画先を同じ設定で作らないと、画面の奥行きバッファと一緒に使えない
	DXGI_FORMAT lFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
	DXGI_SAMPLE_DESC lSampleDesc{};
	lSampleDesc.Count = 1;
	lSampleDesc.Quality = 0;

	ID3D11RenderTargetView* lScreenRTV = nullptr;
	ID3D11DepthStencilView* lScreenDSV = nullptr;
	RENDERER::GetDeviceContext()->OMGetRenderTargets(1, &lScreenRTV, &lScreenDSV);

	if (lScreenRTV != nullptr)
	{
		ID3D11Resource* lResource = nullptr;
		lScreenRTV->GetResource(&lResource);
		if (lResource != nullptr)
		{
			D3D11_TEXTURE2D_DESC lDesc{};
			static_cast<ID3D11Texture2D*>(lResource)->GetDesc(&lDesc);
			lFormat = lDesc.Format;
			lSampleDesc = lDesc.SampleDesc;
			lResource->Release();
		}
	}

	// ─── OMGetRenderTargets で増えた参照を戻す
	if (lScreenRTV != nullptr) lScreenRTV->Release();
	if (lScreenDSV != nullptr) lScreenDSV->Release();

	// ─── シーンを描く先
	D3D11_TEXTURE2D_DESC lDesc{};
	lDesc.Width = SCREEN_WIDTH;
	lDesc.Height = SCREEN_HEIGHT;
	lDesc.MipLevels = 1;
	lDesc.ArraySize = 1;
	lDesc.Format = lFormat;
	lDesc.SampleDesc = lSampleDesc;
	lDesc.Usage = D3D11_USAGE_DEFAULT;
	lDesc.BindFlags = D3D11_BIND_RENDER_TARGET;

	HRESULT lHr = RENDERER::GetDevice()->CreateTexture2D(&lDesc, nullptr, &m_pSceneTexture);
	if (SUCCEEDED(lHr) && m_pSceneTexture != nullptr)
	{
		RENDERER::GetDevice()->CreateRenderTargetView(m_pSceneTexture, nullptr, &m_pSceneRTV);
	}

	// ─── シーンをまとめた結果を入れる先
	lDesc.SampleDesc.Count = 1;
	lDesc.SampleDesc.Quality = 0;
	lDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	lHr = RENDERER::GetDevice()->CreateTexture2D(&lDesc, nullptr, &m_pResolveTexture);
	if (SUCCEEDED(lHr) && m_pResolveTexture != nullptr)
	{
		RENDERER::GetDevice()->CreateShaderResourceView(m_pResolveTexture, nullptr, &m_pResolveSRV);
	}

	CreateQuadMesh();

	// ─── シェーダー読み込み
	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\bloomVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\motionBlurPS.cso");

	// ─── シェーダーへ渡す値を入れるバッファ
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DEFAULT;
	lBd.ByteWidth = sizeof(MOTION_BLUR_PARAM);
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
void MOTION_BLUR::Finalize()
{
	if (m_pParamBuffer != nullptr) { m_pParamBuffer->Release(); m_pParamBuffer = nullptr; }

	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }

	if (m_pResolveSRV != nullptr) { m_pResolveSRV->Release(); m_pResolveSRV = nullptr; }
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
void MOTION_BLUR::Update()
{
	const float lDeltaTime = GAME_TIME::GetDeltaTime();

	// ─── 線の出る場所を切り替えるための時間
	m_time += lDeltaTime;
	if (m_time > 1000.0f) m_time -= 1000.0f;

	// ─── 旋回の強さ
	const float lTurnLength = ClampFloat(sqrtf(m_turn.x * m_turn.x + m_turn.y * m_turn.y), 0.0f, 1.0f);

	// ─── 目標の強さ: 加速と旋回の、強い方
	float lPowerTarget = MOTION_BLUR_TURN_POWER * lTurnLength;
	if (m_bBoost && lPowerTarget < MOTION_BLUR_BOOST_POWER)
	{
		lPowerTarget = MOTION_BLUR_BOOST_POWER;
	}

	// ─── 目標の、線の集まる点: 曲がっていく方向へずらす
	const float lCenterTargetX = 0.5f + ClampFloat(m_turn.x, -1.0f, 1.0f) * MOTION_BLUR_CENTER_SHIFT;
	const float lCenterTargetY = 0.5f + ClampFloat(m_turn.y, -1.0f, 1.0f) * MOTION_BLUR_CENTER_SHIFT;

	// ─── 急に変わらないよう、少しずつ近づける
	const float lRate = ClampFloat(MOTION_BLUR_RESPONSE * lDeltaTime, 0.0f, 1.0f);
	m_power += (lPowerTarget - m_power) * lRate;
	m_center.x += (lCenterTargetX - m_center.x) * lRate;
	m_center.y += (lCenterTargetY - m_center.y) * lRate;
}

// ------------------------------------------------------------
// BeginPostProcess
// シーンを描く前に呼ぶ
// 引数：なし
// ------------------------------------------------------------
void MOTION_BLUR::BeginPostProcess()
{
	if (!m_bEnable) return;

	// ─── 効果がほとんど出ていないあいだは、何もしない
	if (m_power < 0.01f) return;

	if (m_pSceneRTV == nullptr || m_pResolveSRV == nullptr) return;
	if (m_pVertexShader == nullptr || m_pVertexLayout == nullptr || m_pPixelShader == nullptr) return;
	if (m_pVertexBuffer == nullptr || m_pParamBuffer == nullptr) return;

	// ─── 今の描画先を覚えておく
	RENDERER::GetDeviceContext()->OMGetRenderTargets(1, &m_pPrevRTV, &m_pPrevDSV);

	// ─── シーンの描画先を、自分の描画先に切り替える
	RENDERER::GetDeviceContext()->OMSetRenderTargets(1, &m_pSceneRTV, m_pPrevDSV);

	float lClearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
	RENDERER::GetDeviceContext()->ClearRenderTargetView(m_pSceneRTV, lClearColor);
}

// ------------------------------------------------------------
// EndPostProcess
// シーンを描いた後に呼ぶ
// 引数：なし
// ------------------------------------------------------------
void MOTION_BLUR::EndPostProcess()
{
	// ─── Begin で描画先を切り替えていなければ、何もしない
	if (m_pPrevRTV == nullptr) return;

	ID3D11DeviceContext* lContext = RENDERER::GetDeviceContext();

	// ─── 元の描画先に戻す
	lContext->OMSetRenderTargets(1, &m_pPrevRTV, nullptr);

	// ─── シーンを、シェーダーで読めるテクスチャへ移す
	D3D11_TEXTURE2D_DESC lDesc{};
	m_pSceneTexture->GetDesc(&lDesc);
	if (lDesc.SampleDesc.Count > 1)
	{
		lContext->ResolveSubresource(m_pResolveTexture, 0, m_pSceneTexture, 0, lDesc.Format);
	}
	else
	{
		lContext->CopyResource(m_pResolveTexture, m_pSceneTexture);
	}

	// ─── 画面全体を覆う四角形を描く準備
	lContext->IASetInputLayout(m_pVertexLayout);

	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	lContext->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);
	lContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	lContext->VSSetShader(m_pVertexShader, NULL, 0);
	lContext->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── シェーダーへ渡す値
	MOTION_BLUR_PARAM lParam{};
	lParam.center = m_center;
	lParam.power = ClampFloat(m_power, 0.0f, 1.0f);
	lParam.time = m_time;
	lParam.lineCount = MOTION_BLUR_LINE_COUNT;
	lParam.lineDensity = MOTION_BLUR_LINE_DENSITY;
	lParam.distortion = MOTION_BLUR_DISTORTION;
	lParam.maskSize = MOTION_BLUR_MASK_SIZE;
	lParam.maskEdge = MOTION_BLUR_MASK_EDGE;
	lParam.aspect = static_cast<float>(SCREEN_WIDTH) / static_cast<float>(SCREEN_HEIGHT);
	lParam.animationSpeed = MOTION_BLUR_ANIMATION_SPEED;
	lContext->UpdateSubresource(m_pParamBuffer, 0, nullptr, &lParam, 0, 0);
	lContext->PSSetConstantBuffers(5, 1, &m_pParamBuffer);

	lContext->PSSetShaderResources(0, 1, &m_pResolveSRV);

	// ─── 四角形が奥行きを書き換えないようにする
	RENDERER::SetDepthEnable(false);

	lContext->Draw(m_vertexCount, 0);

	// ─── 読んでいたテクスチャを外す
	ID3D11ShaderResourceView* lNullSRV = nullptr;
	lContext->PSSetShaderResources(0, 1, &lNullSRV);

	// ─── 描画先を、奥行きも含めて元に戻す
	lContext->OMSetRenderTargets(1, &m_pPrevRTV, m_pPrevDSV);

	RENDERER::SetDepthEnable(true);

	// ─── Begin で増えた参照を戻す
	if (m_pPrevRTV != nullptr) { m_pPrevRTV->Release(); m_pPrevRTV = nullptr; }
	if (m_pPrevDSV != nullptr) { m_pPrevDSV->Release(); m_pPrevDSV = nullptr; }
}
