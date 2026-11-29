// ============================================================
// Model.h
// MODEL クラスの宣言
// FBX などのモデルを読み込んで描く。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <string>
#include <unordered_map>

#include "assimp\cimport.h"
#include "assimp\Scene.h"
#include "assimp\postprocess.h"
#pragma comment (lib, "assimp-vc143-mt.lib")

#include "Framework\CoreClass\Component.h"

// ─── モデル
class MODEL : public COMPONENT
{
private:
	const aiScene* m_pAiScene = nullptr;

	// ─── メッシュごとのバッファ
	ID3D11Buffer** m_pVertexBuffer = nullptr;
	ID3D11Buffer** m_pIndexBuffer  = nullptr;

	std::unordered_map<std::string, ID3D11ShaderResourceView*> m_texture; // 埋め込みテクスチャ

	static std::unordered_map<std::string, MODEL*> m_modelPool; // 読み込んだモデルの置き場

public:
	using COMPONENT::COMPONENT;

	void Load(const char* pFileName);
	void Finalize() override;
	void Draw()     override;

	// ─── 読み込んだモデルの使い回し
	static MODEL* LoadShared(const char* pFileName);
	static void   UnloadShared();
};
