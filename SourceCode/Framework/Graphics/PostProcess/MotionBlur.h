// ============================================================
// MotionBlur.h
// MOTION_BLUR クラスの宣言
// スピード線: 画面の外側に、中心から外へ流れる線を出す。線の上だけ、絵を外へずらしてぼかす。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Framework\Graphics\PostProcess\PostProcess.h"

// ─── スピード線: 画面の外側に、中心から外へ流れる線を出す
class MOTION_BLUR : public POST_PROCESS
{
public:
	// ─── 線の出方
	static constexpr float MOTION_BLUR_LINE_COUNT      = 40.0f; // 画面を 1 周、この数に区切る
	static constexpr float MOTION_BLUR_LINE_DENSITY    = 0.5f;  // そのうち、線が出る区切りの割合
	static constexpr float MOTION_BLUR_DISTORTION      = 0.07f; // 線の上で、絵を外へずらす幅
	static constexpr float MOTION_BLUR_ANIMATION_SPEED = 20.0f; // 線の出る場所が切り替わる速さ

	// ─── 線が出る範囲
	static constexpr float MOTION_BLUR_MASK_SIZE = 0.3f; // 線の集まる点から、この距離までは何も出さない
	static constexpr float MOTION_BLUR_MASK_EDGE = 0.3f; // そこから、この距離をかけて、だんだん線が濃くなる

	// ─── 強さ
	static constexpr float MOTION_BLUR_BOOST_POWER  = 1.0f;
	static constexpr float MOTION_BLUR_TURN_POWER   = 0.6f;
	static constexpr float MOTION_BLUR_CENTER_SHIFT = 0.2f; // いっぱいに旋回しているとき、線の集まる点を画面の中央からずらす幅
	static constexpr float MOTION_BLUR_RESPONSE     = 6.0f; // 強さと、線の集まる点が、目標へ近づく速さ

private:
	// ─── シーンを描く先
	ID3D11Texture2D*        m_pSceneTexture = nullptr;
	ID3D11RenderTargetView* m_pSceneRTV     = nullptr;

	// ─── シーンをまとめた結果
	ID3D11Texture2D*          m_pResolveTexture = nullptr;
	ID3D11ShaderResourceView* m_pResolveSRV     = nullptr;

	// ─── 画面全体を覆う四角形
	ID3D11Buffer* m_pVertexBuffer = nullptr;
	int           m_vertexCount   = 0;

	ID3D11InputLayout*  m_pVertexLayout = nullptr;
	ID3D11VertexShader* m_pVertexShader = nullptr;
	ID3D11PixelShader*  m_pPixelShader  = nullptr;

	ID3D11Buffer* m_pParamBuffer = nullptr; // シェーダーへ渡す値を入れるバッファ

	// ─── 始める前の描画先
	ID3D11RenderTargetView* m_pPrevRTV = nullptr;
	ID3D11DepthStencilView* m_pPrevDSV = nullptr;

	// ─── 目標
	bool     m_bBoost = false;     // 加速しているか
	XMFLOAT2 m_turn{ 0.0f, 0.0f }; // 旋回の向きと強さ

	// ─── 今の状態
	float    m_power = 0.0f;         // 強さ
	XMFLOAT2 m_center{ 0.5f, 0.5f }; // 線の集まる点
	float    m_time  = 0.0f;         // 線の出る場所を切り替えるための、経過時間

	// ─── 画面全体を覆う四角形を作る
	void CreateQuadMesh();

public:
	MOTION_BLUR(SCENE_MANAGER* pSceneManager, SCENE* pScene) : POST_PROCESS(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override {}

	void BeginPostProcess() override;
	void EndPostProcess()   override;

	void SetBoost(bool bBoost)     { m_bBoost = bBoost; }
	void SetTurn(float x, float y) { m_turn = XMFLOAT2(x, y); }
	void Stop()                    { m_bBoost = false; m_turn = XMFLOAT2(0.0f, 0.0f); }
};
