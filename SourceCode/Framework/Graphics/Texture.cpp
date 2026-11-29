// ============================================================
// Texture.cpp
// TEXTURE クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include "Texture.h"
#include "Framework\Graphics\Renderer.h"
#include "Framework\Manager\SceneManager.h"

std::unordered_map<std::string, ID3D11ShaderResourceView*> TEXTURE::m_texturePool;

// ------------------------------------------------------------
// Load
// ファイルから読み込む
// 引数：pFileName - ファイル名
// ------------------------------------------------------------
ID3D11ShaderResourceView* TEXTURE::Load(const char* pFileName)
{
	if (m_texturePool.count(pFileName) > 0)
	{
		return m_texturePool[pFileName];
	}

	wchar_t lWFileName[512];
	mbstowcs(lWFileName, pFileName, strlen(pFileName)+1);

	TexMetadata lMetadata;
	ScratchImage lImage;
	ID3D11ShaderResourceView* lTexture;
	LoadFromWICFile(lWFileName, WIC_FLAGS_NONE, &lMetadata, lImage);
	CreateShaderResourceView(RENDERER::GetDevice(), lImage.GetImages(), lImage.GetImageCount(), lMetadata, &lTexture);
	assert(lTexture);

	m_texturePool[pFileName] = lTexture;

	return lTexture;
}