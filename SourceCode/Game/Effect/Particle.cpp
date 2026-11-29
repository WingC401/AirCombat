// ============================================================
// Particle.cpp
// PARTICLE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Particle.h"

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
void PARTICLE::Initialize()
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
	m_pTexture = TEXTURE::Load("asset\\texture\\particle.png");

	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");

	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");

	for (int lI = 0; lI < PARTICLE_MAX; lI++) {
		m_particle[lI].enable = false;
		m_particle[lI].color = { 1.0f, 1.0f, 1.0f, 1.0f };
	}

	m_position = { 0.0f, 0.0f, 0.0f };
	m_scale = { 0.1f, 0.1f, 0.1f };
	m_bUseGravity = false;
	m_bUseNoise = false;
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void PARTICLE::Finalize()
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
void PARTICLE::Update()
{
	int lCount = 25;

	for (int lI = 0; lI < PARTICLE_MAX; lI++)
	{
		if (m_particle[lI].enable == false)
		{
			m_particle[lI].enable = true;
			m_particle[lI].life = 120;
			m_particle[lI].remainLife = m_particle[lI].life;
			m_particle[lI].position = m_position;

			float lScale = RandomFloat(0.03f, 0.05f);
			m_particle[lI].scale = VECTOR3(lScale, lScale, lScale);

			float lRed = RandomFloat(0.7f, 1.0f);
			float lAlpha = RandomFloat(0.5f, 1.0f);
			m_particle[lI].color = XMFLOAT4(lRed, 1.0f, 1.0f, lAlpha);

			// ─── 円形
			float lTheta = RandomFloat(0.0f, XM_2PI);
			float lPhi = RandomFloat(0.0f, XM_PIDIV2);
			float lSpeed = RandomFloat(1.0f, 1.5f);

			m_particle[lI].velocity.x = lSpeed * sinf(lPhi) * cosf(lTheta);
			m_particle[lI].velocity.y = 0.0f;
			m_particle[lI].velocity.z = lSpeed * sinf(lPhi) * sinf(lTheta);

			lCount--;
			if (lCount <= 0)
			{
				break;
			}
		}
	}

	for (int lI = 0; lI < PARTICLE_MAX; lI++)
	{
		if (m_particle[lI].enable == true)
		{

			// ─── 重力を適用
			if (m_bUseGravity)
			{
				m_particle[lI].velocity += VECTOR3(0.0f, -0.01f, 0.0f);
			}

			if (m_bUseNoise)
			{
				float lT = static_cast<float>(m_particle[lI].life - m_particle[lI].remainLife);
				m_particle[lI].velocity.x += 0.002f * sinf(0.3f * lT + lI);
				m_particle[lI].velocity.z += 0.002f * cosf(0.5f * lT + lI);
			}

			// ─── 空気抵抗
			m_particle[lI].velocity *= 0.98;

			m_particle[lI].position += m_particle[lI].velocity;

			if (m_particle[lI].position.y < 0.0f)
			{
				m_particle[lI].velocity.y *= -0.8f; // 反発係数を適用
			}

			m_particle[lI].remainLife--;
			if (m_particle[lI].remainLife <= 0)
			{
				m_particle[lI].enable = false;
			}

			m_particle[lI].color.w = EaseOutCubic(((float)m_particle[lI].remainLife / m_particle[lI].life));

			m_particle[lI].scale = m_scale * EaseOutCubic(((float)m_particle[lI].remainLife / m_particle[lI].life));
		}
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void PARTICLE::Draw()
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
			XMMATRIX lWorld, lScale, lRot, lTrans;
			lScale = XMMatrixScaling(m_particle[lI].scale.x,
				m_particle[lI].scale.y,
				m_particle[lI].scale.z);
			lTrans = XMMatrixTranslation(m_particle[lI].position.x,
				m_particle[lI].position.y,
				m_particle[lI].position.z);
			lWorld = lScale * lInvView * lTrans;

			RENDERER::SetWorldMatrix(lWorld);

			// ─── ポリゴン描画
			RENDERER::GetDeviceContext()->Draw(4, 0);
		}
	}

	RENDERER::SetDepthEnable(true);
}
