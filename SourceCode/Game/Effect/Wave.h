// ============================================================
// Wave.h
// WAVE ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"
#include "Framework\Graphics\Renderer.h"

class WAVE : public GAME_OBJECT
{
private:
    static const int GRID = 21; // ç°ÇÃ m_vertex[21][21] Ç…çáÇÌÇπÇÈ

    ID3D11Buffer*             m_pVertexBuffer{};
    ID3D11Buffer*             m_pIndexBuffer{};
    ID3D11ShaderResourceView* m_pTexture{};
    ID3D11VertexShader*       m_pVertexShader{};
    ID3D11PixelShader*        m_pPixelShader{};
    ID3D11InputLayout*        m_pVertexLayout{};

    VERTEX_3D m_vertex[GRID][GRID];

    float m_time{};

public:
    WAVE(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_FIELD; }

    void Initialize() override;
    void Finalize()   override;
    void Update()     override;
    void Draw()       override;
};
