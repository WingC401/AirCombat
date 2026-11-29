// ============================================================
// Model.cpp
// MODEL クラスの実装
// FBX などのモデルを読み込んで描く。
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Model.h"
#include "Framework\Graphics\Renderer.h"

#include <vector>

std::unordered_map<std::string, MODEL*> MODEL::m_modelPool;

// ------------------------------------------------------------
// LoadShared
// 初めてのファイルは読み込み、2 回目からは読み込み済みのモデルを返す。
// 返したモデルは共有なので、受け取った側で解放しない。
// ローディング画面の別スレッドからも呼ばれるので、描画の命令は使わない
// 引数：pFileName - ファイル名
// ------------------------------------------------------------
MODEL* MODEL::LoadShared(const char* pFileName)
{
	if (m_modelPool.count(pFileName) > 0)
	{
		return m_modelPool[pFileName];
	}

	MODEL* lModel = new MODEL();
	lModel->Load(pFileName);

	m_modelPool[pFileName] = lModel;

	return lModel;
}

// ------------------------------------------------------------
// UnloadShared
// 使い回していたモデルを全部解放する
// 引数：なし
// ------------------------------------------------------------
void MODEL::UnloadShared()
{
	for (std::pair<const std::string, MODEL*> lPair : m_modelPool)
	{
		if (lPair.second == nullptr) continue;

		lPair.second->Finalize();
		delete lPair.second;
	}
	m_modelPool.clear();
}

// ------------------------------------------------------------
// Load
// ファイルから読み込む
// 引数：pFileName - ファイル名
// ------------------------------------------------------------
void MODEL::Load(const char* pFileName)
{
	m_pAiScene = aiImportFile(pFileName, aiProcessPreset_TargetRealtime_MaxQuality | aiProcess_ConvertToLeftHanded);
	assert(m_pAiScene);
	if (m_pAiScene == nullptr) return;

	m_pVertexBuffer = new ID3D11Buffer*[m_pAiScene->mNumMeshes];
	m_pIndexBuffer  = new ID3D11Buffer*[m_pAiScene->mNumMeshes];

	for (unsigned int lM = 0; lM < m_pAiScene->mNumMeshes; lM++)
	{
		aiMesh* lMesh = m_pAiScene->mMeshes[lM];

		// ─── 頂点バッファ
		{
			std::vector<VERTEX_3D> lVertices(lMesh->mNumVertices);

			for (unsigned int lV = 0; lV < lMesh->mNumVertices; lV++)
			{
				lVertices[lV].position = XMFLOAT3(lMesh->mVertices[lV].x, lMesh->mVertices[lV].y, lMesh->mVertices[lV].z);
				lVertices[lV].normal   = XMFLOAT3(lMesh->mNormals[lV].x, lMesh->mNormals[lV].y, lMesh->mNormals[lV].z);
				lVertices[lV].diffuse  = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);

				// ─── UV の無いメッシュは 0 にする
				if (lMesh->HasTextureCoords(0))
				{
					lVertices[lV].texCoord = XMFLOAT2(lMesh->mTextureCoords[0][lV].x, lMesh->mTextureCoords[0][lV].y);
				}
				else
				{
					lVertices[lV].texCoord = XMFLOAT2(0.0f, 0.0f);
				}
			}

			D3D11_BUFFER_DESC lBd = {};
			lBd.Usage     = D3D11_USAGE_DEFAULT;
			lBd.ByteWidth = sizeof(VERTEX_3D) * lMesh->mNumVertices;
			lBd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

			D3D11_SUBRESOURCE_DATA lSd = {};
			lSd.pSysMem = lVertices.data();

			RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pVertexBuffer[lM]);
		}

		// ─── インデックスバッファ
		{
			std::vector<unsigned int> lIndices;
			lIndices.reserve(lMesh->mNumFaces * 3);

			for (unsigned int lF = 0; lF < lMesh->mNumFaces; lF++)
			{
				const aiFace& lFace = lMesh->mFaces[lF];

				// ─── 三角形以外はスキップ
				if (lFace.mNumIndices != 3) continue;

				lIndices.push_back(lFace.mIndices[0]);
				lIndices.push_back(lFace.mIndices[1]);
				lIndices.push_back(lFace.mIndices[2]);
			}

			D3D11_BUFFER_DESC lBd = {};
			lBd.Usage     = D3D11_USAGE_DEFAULT;
			lBd.ByteWidth = sizeof(unsigned int) * static_cast<UINT>(lIndices.size());
			lBd.BindFlags = D3D11_BIND_INDEX_BUFFER;

			D3D11_SUBRESOURCE_DATA lSd = {};
			lSd.pSysMem = lIndices.data();

			RENDERER::GetDevice()->CreateBuffer(&lBd, &lSd, &m_pIndexBuffer[lM]);
		}
	}

	// ─── 埋め込みテクスチャ
	for (unsigned int lI = 0; lI < m_pAiScene->mNumTextures; lI++)
	{
		aiTexture* lAiTexture = m_pAiScene->mTextures[lI];

		TexMetadata  lMetadata;
		ScratchImage lImage;
		LoadFromWICMemory(lAiTexture->pcData, lAiTexture->mWidth, WIC_FLAGS_NONE, &lMetadata, lImage);

		ID3D11ShaderResourceView* lTexture = nullptr;
		CreateShaderResourceView(RENDERER::GetDevice(), lImage.GetImages(), lImage.GetImageCount(), lMetadata, &lTexture);
		assert(lTexture);

		m_texture[lAiTexture->mFilename.data] = lTexture;
	}
}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void MODEL::Finalize()
{
	if (m_pAiScene == nullptr) return;

	for (unsigned int lM = 0; lM < m_pAiScene->mNumMeshes; lM++)
	{
		if (m_pVertexBuffer[lM] != nullptr) m_pVertexBuffer[lM]->Release();
		if (m_pIndexBuffer[lM] != nullptr)  m_pIndexBuffer[lM]->Release();
	}

	delete[] m_pVertexBuffer;
	delete[] m_pIndexBuffer;
	m_pVertexBuffer = nullptr;
	m_pIndexBuffer  = nullptr;

	for (std::pair<const std::string, ID3D11ShaderResourceView*> lPair : m_texture)
	{
		if (lPair.second != nullptr) lPair.second->Release();
	}
	m_texture.clear();

	aiReleaseImport(m_pAiScene);
	m_pAiScene = nullptr;
}

// ------------------------------------------------------------
// Draw
// 描画する
// 引数：なし
// ------------------------------------------------------------
void MODEL::Draw()
{
	if (m_pAiScene == nullptr) return;

	RENDERER::GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	MATERIAL lMaterial = {};

	for (unsigned int lM = 0; lM < m_pAiScene->mNumMeshes; lM++)
	{
		aiMesh* lMesh = m_pAiScene->mMeshes[lM];

		// ─── マテリアル設定
		aiString  lTexture;
		aiColor3D lDiffuse;
		float     lOpacity = 1.0f;

		aiMaterial* lAiMaterial = m_pAiScene->mMaterials[lMesh->mMaterialIndex];
		lAiMaterial->GetTexture(aiTextureType_DIFFUSE, 0, &lTexture);
		lAiMaterial->Get(AI_MATKEY_COLOR_DIFFUSE, lDiffuse);
		lAiMaterial->Get(AI_MATKEY_OPACITY, lOpacity);

		if (lTexture == aiString(""))
		{
			lMaterial.textureEnable = false;
		}
		else
		{
			RENDERER::GetDeviceContext()->PSSetShaderResources(0, 1, &m_texture[lTexture.data]);
			lMaterial.textureEnable = true;
		}

		lMaterial.diffuse = XMFLOAT4(lDiffuse.r, lDiffuse.g, lDiffuse.b, lOpacity);
		lMaterial.ambient = lMaterial.diffuse;
		RENDERER::SetMaterial(lMaterial);

		// ─── バッファ設定
		UINT lStride = sizeof(VERTEX_3D);
		UINT lOffset = 0;
		RENDERER::GetDeviceContext()->IASetVertexBuffers(0, 1, &m_pVertexBuffer[lM], &lStride, &lOffset);
		RENDERER::GetDeviceContext()->IASetIndexBuffer(m_pIndexBuffer[lM], DXGI_FORMAT_R32_UINT, 0);

		RENDERER::GetDeviceContext()->DrawIndexed(lMesh->mNumFaces * 3, 0, 0);
	}
}
