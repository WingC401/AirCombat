// ============================================================
// TitleScene.h
// TITLE_SCENE クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Scene.h"

class TITLE_SCENE : public SCENE
{
public:
	TITLE_SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput) : SCENE(pSceneManager, pInput) {}

	// ─── このシーンが使うモデルとテクスチャを先に読み込む
	void Preload()    override;
	void Initialize() override;
	void Update()     override;
};