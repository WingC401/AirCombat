// ============================================================
// Skybox.h
// SKYBOX ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

class SKYBOX: public GAME_OBJECT
{
private:
	class MODEL* m_pModel;

	ID3D11InputLayout*  m_pVertexLayout = nullptr;
	ID3D11VertexShader* m_pVertexShader = nullptr;
	ID3D11PixelShader*  m_pPixelShader  = nullptr;

	ID3D11ShaderResourceView* m_pTexture = nullptr;

public:
	SKYBOX(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_FIELD; }

	void Initialize();
	void Finalize();
	void Update();
	void Draw();
};