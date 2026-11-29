// ============================================================
// WaveImpact.h
// WAVE_IMPACT ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

#include "Game\Effect\Particle.h"

class WAVE_IMPACT : public PARTICLE
{
private:
	int                  m_spawnTimer   = 0;
	static constexpr int SPAWN_INTERVAL = 10;
public:
	WAVE_IMPACT(SCENE_MANAGER* pSceneManager, SCENE* pScene) : PARTICLE(pSceneManager, pScene) { m_gameObjectType = OBJECT_TYPE_EFFECT; }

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