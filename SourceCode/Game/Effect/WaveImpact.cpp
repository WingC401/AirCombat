// ============================================================
// WaveImpact.cpp
// WAVE_IMPACT クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "WaveImpact.h"

#include "Framework\Graphics\Renderer.h"
#include "Framework\Math\Easing.h"
#include "Framework\Graphics\Texture.h"

#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"

#include "Game\System\Camera.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void WAVE_IMPACT::Initialize()
{
	VERTEX_3D lVertex[4];

	lVertex[0].position = XMFLOAT3(-1.0f, 1.0f, 0.0f);
	lVertex[0].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
	lVertex[0].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[0].texCoord = XMFLOAT2(0.0f, 0.0f);

	lVertex[1].position = XMFLOAT3(1.0f, 1.0f, 0.0f);
	lVertex[1].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
	lVertex[1].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[1].texCoord = XMFLOAT2(1.0f, 0.0f);

	lVertex[2].position = XMFLOAT3(-1.0f, -1.0f, 0.0f);
	lVertex[2].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
	lVertex[2].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[2].texCoord = XMFLOAT2(0.0f, 1.0f);

	lVertex[3].position = XMFLOAT3(1.0f, -1.0f, 0.0f);
	lVertex[3].normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
	lVertex[3].diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
	lVertex[3].texCoord = XMFLOAT2(1.0f, 1.0f);

	// ─── 頂点バッファ生成
	D3D11_BUFFER_DESC lBd{};
	lBd.Usage = D3D11_USAGE_DYNAMIC;
	lBd.ByteWidth = sizeof(VERTEX_3D) * 4;
	lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	lBd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	D3D11_SUBRESOURCE_DATA lSd{};
	lSd.pSysMem = lVertex;

	RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer);

	// ─── テクスチャ読み込み
	m_pTexture = TEXTURE::Load("asset\\texture\\wave.png");

	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");

	for (int lI = 0; lI < PARTICLE_MAX; lI++) {
		m_particle[lI].enable = false;
		m_particle[lI].color = { 1.0f, 1.0f, 1.0f, 1.0f };
	}

	m_position = { 0.0f, 0.0f, 0.0f };
	m_scale = { 5.0f, 5.0f, 5.0f };
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void WAVE_IMPACT::Finalize()
{
	if (m_pVertexBuffer != nullptr) { m_pVertexBuffer->Release(); m_pVertexBuffer = nullptr; }
	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void WAVE_IMPACT::Update()
{
	m_spawnTimer++;

	if (m_spawnTimer >= SPAWN_INTERVAL)
	{
		m_spawnTimer = 0;

		for (int lI = 0; lI < PARTICLE_MAX; lI++)
		{
			if (m_particle[lI].enable == false)
			{
				m_particle[lI].enable = true;
				m_particle[lI].life = 120;
				m_particle[lI].remainLife = m_particle[lI].life;
				m_particle[lI].position = m_position;

				m_particle[lI].scale = m_scale * 0.1f;
				break; 
			}
		}
	}

	for (int lI = 0; lI < PARTICLE_MAX; lI++)
	{
		if (m_particle[lI].enable == true)
		{
			float lRatio = (float)m_particle[lI].remainLife / (float)m_particle[lI].life;
			float lT = 1.0f - lRatio;

			float lEased = EaseOutQuint(lT);

			float lS = 0.1f + 0.9f * lEased;
			m_particle[lI].scale = m_scale * lS;

			m_particle[lI].color.w = 1.0f - lEased;

			m_particle[lI].remainLife--;
			if (m_particle[lI].remainLife <= 0)
			{
				m_particle[lI].enable = false;
			}
		}
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void WAVE_IMPACT::Draw()
{
	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── ビュー行列取得
	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera == nullptr) return;

	XMMATRIX lView = lCamera->GetViewMatrix();

	// ─── ビューの逆行列
	XMMATRIX lInvView;
	lInvView = XMMatrixInverse(nullptr, lView);
	lInvView.r[3] = XMVectorSet(0.0f, 0.0f, 0.0f, XMVectorGetW(lInvView.r[3])); // 平行移動成分をゼロにする

	// ─── 頂点バッファ設定
	UINT lStride = sizeof(VERTEX_3D);
	UINT lOffset = 0;
	RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &lStride, &lOffset);

	// ─── テクスチャ設定
	RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_pTexture);

	// ─── プリミティブトポロジ設定
	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	RENDERER::SetDepthEnable(false);

	for (int lI = 0; lI < PARTICLE_MAX; lI++)
	{
		if (m_particle[lI].enable == true)
		{
			MATERIAL lMaterial{};
			lMaterial.diffuse = m_particle[lI].color;
			lMaterial.textureEnable = true;
			RENDERER::SetMaterial(lMaterial);

			// ─── マトリクス設定
			XMMATRIX lWorld, lScaleM, lRotM, lTransM;

			lScaleM = XMMatrixScaling(m_particle[lI].scale.x,
				m_particle[lI].scale.y,
				m_particle[lI].scale.z);

			// ─── 水平に寝かせる
			lRotM = XMMatrixRotationX(XM_PIDIV2);

			lTransM = XMMatrixTranslation(m_particle[lI].position.x,
				m_particle[lI].position.y,
				m_particle[lI].position.z);

			lWorld = lScaleM * lRotM * lTransM;
			RENDERER::SetWorldMatrix(lWorld);

			RENDERER::SetWorldMatrix(lWorld);

			// ─── ポリゴン描画
			RENDERER::GetDeviceContext()->Draw(4, 0);
		}
	}

	RENDERER::SetDepthEnable(true);
}
