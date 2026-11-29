// ============================================================
// PostProcess.h
// POST_PROCESS ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once
#include <d3d11.h>
#include "Framework\CoreClass\GameObject.h"

class POST_PROCESS : public GAME_OBJECT
{
protected:
    bool m_bEnable = false;

public:
	POST_PROCESS(SCENE_MANAGER* pSceneManager, SCENE* pScene)
        : GAME_OBJECT(pSceneManager, pScene) { }

    void Initialize() override {}
    void Finalize()   override {}

    virtual void BeginPostProcess() = 0;
    virtual void EndPostProcess()   = 0;

    void SetEnable(bool bEnable) { m_bEnable = bEnable; }
    bool IsEnable() const        { return m_bEnable; }

};