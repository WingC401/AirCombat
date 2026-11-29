// ============================================================
// DamageFlash.h
// DAMAGE_FLASH クラスの宣言
// 被弾の演出。画面の周りを一瞬赤く光らせて、すぐに消す
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"

// ─── 被弾の演出
class DAMAGE_FLASH : public UI_OBJECT
{
public:
	static constexpr float DAMAGE_FLASH_TIME  = 0.5f; // 光ってから消えるまでの時間
	static constexpr float DAMAGE_FLASH_ALPHA = 0.7f; // 光った瞬間の濃さ

private:
	ID3D11Buffer* m_pVertexBuffer = nullptr;

	ID3D11ShaderResourceView* m_pTexture = nullptr;

	float m_timer = 0.0f; // 消えるまでの残り時間

public:
	DAMAGE_FLASH(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── 光らせる
	void Play() { m_timer = DAMAGE_FLASH_TIME; }
};
