// ============================================================
// GameScene.h
// GAME_SCENE クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Framework\CoreClass\Scene.h"

class GAME_SCENE : public SCENE
{
public:
	GAME_SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput) : SCENE(pSceneManager, pInput) {}

	// ─── このシーンが使うモデルとテクスチャを先に読み込む
	void Preload()    override;
	void Initialize() override;
	void Update()     override;

	// ─── ゲーム中は、マウスで操作する
	bool IsMouseCapture() const override { return true; }
};
