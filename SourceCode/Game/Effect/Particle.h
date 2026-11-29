// ============================================================
// Particle.h
// PARTICLE ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\GameObject.h"

class PARTICLE : public GAME_OBJECT
{
public:
	struct PARTICLE_DATA
	{
		bool     enable;
		int      remainLife;
		int      life;
		VECTOR3  scale;
		VECTOR3  position;
		VECTOR3  velocity;
		XMFLOAT4 color;
	};

protected:
	ID3D11Buffer* m_pVertexBuffer;

	ID3D11InputLayout*  m_pVertexLayout;
	ID3D11VertexShader* m_pVertexShader;
	ID3D11PixelShader*  m_pPixelShader;

	ID3D11ShaderResourceView* m_pTexture;

	static const int PARTICLE_MAX = 10000;
	PARTICLE_DATA    m_particle[PARTICLE_MAX];

	bool m_bUseGravity = true;
	bool m_bUseNoise   = false;

	VECTOR3 m_velocity;

public:
	PARTICLE(SCENE_MANAGER* pSceneManager, SCENE* pScene) : GAME_OBJECT(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_EFFECT; }

	virtual void Initialize();
	virtual void Finalize();
	virtual void Update();
	virtual void Draw();

	PARTICLE* SetColor(XMFLOAT4 color)
	{
		for (int lI = 0; lI < PARTICLE_MAX; lI++)
		{
			m_particle[lI].color = color;
		}
		return this;
	}

	PARTICLE* SetPosition(VECTOR3 position)
	{
		m_position = position;
		return this;
	}

	PARTICLE* SetScale(VECTOR3 scale)
	{
		m_scale = scale;
		return this;
	}
};