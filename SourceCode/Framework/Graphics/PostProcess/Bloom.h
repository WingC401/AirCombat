// ============================================================
// Bloom.h
// BLOOM クラスの宣言
// ブルーム: 画面の中で特に明るい部分だけを、にじませて光らせる。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Framework\Graphics\PostProcess\PostProcess.h"

// ─── ブルーム: 画面の中で特に明るい部分だけを、にじませて光らせる
class BLOOM : public POST_PROCESS
{
public:
	static constexpr float BLOOM_THRESHOLD       = 1.0f; // これより明るい部分だけが光る
	static constexpr float BLOOM_INTENSITY       = 1.2f; // にじみを足す強さ
	static constexpr int   BLOOM_BLUR_COUNT      = 3;    // ぼかしを繰り返す回数
	static constexpr int   BLOOM_DOWN_SCALE      = 2;    // ぼかしに使う描画先の小ささ
	static constexpr float BLOOM_MONOCHROME_TIME = 0.3f; // 画面を白黒にする・元に戻すのにかける時間

private:
	// ─── シーンを描く先
	ID3D11Texture2D*        m_pSceneTexture = nullptr;
	ID3D11RenderTargetView* m_pSceneRTV     = nullptr;

	// ─── シーンをまとめた結果
	ID3D11Texture2D*          m_pResolveTexture = nullptr;
	ID3D11RenderTargetView*   m_pResolveRTV     = nullptr;
	ID3D11ShaderResourceView* m_pResolveSRV     = nullptr;

	// ─── 明るい部分と、ぼかしの途中結果
	ID3D11Texture2D*          m_pBrightTexture = nullptr;
	ID3D11RenderTargetView*   m_pBrightRTV     = nullptr;
	ID3D11ShaderResourceView* m_pBrightSRV     = nullptr;

	ID3D11Texture2D*          m_pBlurTexture = nullptr;
	ID3D11RenderTargetView*   m_pBlurRTV     = nullptr;
	ID3D11ShaderResourceView* m_pBlurSRV     = nullptr;

	// ─── 画面全体を覆う四角形
	ID3D11Buffer* m_pVertexBuffer = nullptr;
	int           m_vertexCount   = 0;

	ID3D11InputLayout*  m_pVertexLayout         = nullptr;
	ID3D11VertexShader* m_pVertexShader         = nullptr;
	ID3D11PixelShader*  m_pBrightPixelShader    = nullptr;
	ID3D11PixelShader*  m_pBlurPixelShader      = nullptr;
	ID3D11PixelShader*  m_pCompositePixelShader = nullptr;

	ID3D11Buffer* m_pParamBuffer = nullptr; // シェーダーへ渡す値を入れるバッファ

	bool  m_bMonochrome    = false; // 画面を白黒にするか
	float m_monochromeRate = 0.0f;  // 今の白黒の割合

	// ─── 始める前の描画先
	ID3D11RenderTargetView* m_pPrevRTV = nullptr;
	ID3D11DepthStencilView* m_pPrevDSV = nullptr;

	// ─── 描画先を作る
	void CreateRenderTarget(int width, int height, int sampleCount,
		ID3D11Texture2D** pTexture,
		ID3D11RenderTargetView** pRtv,
		ID3D11ShaderResourceView** pSrv);

	// ─── 今の画面の奥行きバッファが、何サンプルのマルチサンプルかを調べる
	int  GetScreenSampleCount();
	void CreateQuadMesh();

	void SetViewport(int width, int height);

	// ─── source を読んで、pixelShader で target 全体に描く
	void DrawPass(ID3D11RenderTargetView* pTarget, ID3D11PixelShader* pPixelShader,
		ID3D11ShaderResourceView* pSource, const XMFLOAT2& blurStep);

public:
	BLOOM(SCENE_MANAGER* pSceneManager, SCENE* pScene) : POST_PROCESS(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override {}

	void BeginPostProcess() override;
	void EndPostProcess()   override;

	// ─── 画面を白黒にする / 元の色に戻す
	void SetMonochrome(bool bMonochrome) { m_bMonochrome = bMonochrome; }
};
