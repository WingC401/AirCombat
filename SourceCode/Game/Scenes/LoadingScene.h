// ============================================================
// LoadingScene.h
// LOADING_SCENE クラスの宣言
// シーンを切り替えるあいだに出す、ローディング画面。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Scene.h"

// ─── シーンを切り替えるあいだに出す、ローディング画面
class LOADING_SCENE : public SCENE
{
public:
	LOADING_SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput) : SCENE(pSceneManager, pInput) {}

	void Initialize() override;
};
