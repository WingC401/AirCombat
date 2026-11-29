// ============================================================
// Skybox.cpp
// SKYBOX クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Skybox.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Graphics\Texture.h"
#include "Framework\CoreClass\Scene.h"
#include "Framework\Manager\GameObjectManager.h"
#include "Game\System\Camera.h"
#include "Framework\Graphics\Model.h"

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void SKYBOX::Initialize()
{
	// ─── モデル
	m_pModel = MODEL::LoadShared("Asset\\Model\\Field\\skybox.fbx");

	// ─── シェーダー読み込み
	RENDERER::CreateVertexShader(&m_pVertexShader, &m_pVertexLayout,
		"shader\\unlitTextureVS.cso");
	RENDERER::CreatePixelShader(&m_pPixelShader,
		"shader\\unlitTexturePS.cso");

	m_scale = { 500.0f, 500.0f, 500.0f };
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void SKYBOX::Finalize()
{
	// ─── モデルは共有物なので、ここでは解放しない
	m_pModel = nullptr;

	if (m_pVertexLayout != nullptr) { m_pVertexLayout->Release(); m_pVertexLayout = nullptr; }
	if (m_pVertexShader != nullptr) { m_pVertexShader->Release(); m_pVertexShader = nullptr; }
	if (m_pPixelShader != nullptr) { m_pPixelShader->Release(); m_pPixelShader = nullptr; }
}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void SKYBOX::Update()
{
	// ─── 空は常にカメラの周りに置く
	CAMERA* lCamera = GAME_OBJECT_MANAGER::Find<CAMERA>(m_pScene);
	if (lCamera != nullptr)
	{
		m_position = lCamera->GetPosition();
	}
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void SKYBOX::Draw()
{
	// ─── 入力レイアウト設定
	RENDERER::GetDeviceContext()->IASetInputLayout(m_pVertexLayout);

	// ─── シェーダ設定
	RENDERER::GetDeviceContext()->VSSetShader(m_pVertexShader, NULL, 0);
	RENDERER::GetDeviceContext()->PSSetShader(m_pPixelShader, NULL, 0);

	// ─── マトリクス設定
	XMMATRIX lWorld, lScale, lRot, lTrans;
	lScale = XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
	lRot = XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z);
	lTrans = XMMatrixTranslation(m_position.x, m_position.y, m_position.z);
	lWorld = lScale * lRot * lTrans;

	RENDERER::SetWorldMatrix(lWorld);

	// ─── マテリアル設定
	MATERIAL lMaterial{};
	lMaterial.diffuse = { 1.0f,1.0f,1.0f,1.0f };
	lMaterial.textureEnable = true;
	RENDERER::SetMaterial(lMaterial);

	if (m_pModel != nullptr) m_pModel->Draw();
}
