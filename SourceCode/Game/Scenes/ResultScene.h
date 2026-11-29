// ============================================================
// ResultScene.h
// RESULT_SCENE クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\CoreClass\Scene.h"

class RESULT_SCENE : public SCENE
{
private:
	// ─── スコアの表示
	static constexpr float SCORE_DIGIT_WIDTH  = 100.0f;
	static constexpr float SCORE_DIGIT_HEIGHT = 200.0f;
public:
	RESULT_SCENE(SCENE_MANAGER* pSceneManager, GAME_INPUT* pInput) : SCENE(pSceneManager, pInput) {}

	// ─── このシーンが使うモデルとテクスチャを先に読み込む
	void Preload()    override;
	void Initialize() override;
	void Update()     override;
};