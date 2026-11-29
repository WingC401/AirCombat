// ============================================================
// Texture.h
// TEXTURE ƒNƒ‰ƒX‚ÌéŒ¾
// §ìÒFChan WingChung
// ============================================================

#pragma once

#include <string>
#include <unordered_map>

class TEXTURE
{
private:
	static std::unordered_map<std::string, ID3D11ShaderResourceView*> m_texturePool;

public:
	static ID3D11ShaderResourceView* Load(const char* pFileName);
};