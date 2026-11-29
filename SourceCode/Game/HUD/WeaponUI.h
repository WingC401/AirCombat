// ============================================================
// WeaponUI.h
// WEAPON_UI クラスの宣言
// ミサイルとフレアの残りを、画面の右下にアイコンで表示する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"
#include "Framework\Graphics\Renderer.h"
#include <vector>

class PLAYER;
class WEAPON_SYSTEM;

// ─── ミサイルとフレアの残りを、画面の右下にアイコンで表示する
class WEAPON_UI : public UI_OBJECT
{
public:
	static constexpr float WEAPON_ICON_HEIGHT = 110.0f; // アイコンの高さ

	// ─── 画像の縦横の比
	static constexpr float WEAPON_MISSILE_ASPECT = 198.0f / 524.0f;
	static constexpr float WEAPON_FLARE_ASPECT   = 381.0f / 715.0f;

	// ─── 画面の右端・下端からの距離、アイコン同士の間隔、ミサイルとフレアの間の間隔
	static constexpr float WEAPON_MARGIN_RIGHT  = 40.0f;
	static constexpr float WEAPON_MARGIN_BOTTOM = 40.0f;
	static constexpr float WEAPON_ICON_SPACE    = 14.0f;
	static constexpr float WEAPON_GROUP_SPACE   = 40.0f;

	// ─── 濃さ
	static constexpr float WEAPON_ALPHA       = 0.8f;
	static constexpr float WEAPON_EMPTY_ALPHA = 0.4f;

private:
	static constexpr int VERTEX_MAX = 256; // 1 フレームに描ける頂点の数

	ID3D11Buffer* m_pVertexBuffer = nullptr;

	ID3D11ShaderResourceView* m_pMissileTexture = nullptr;
	ID3D11ShaderResourceView* m_pFlareTexture   = nullptr;

	// ─── プレイヤーと、その武器
	PLAYER*        m_pPlayer       = nullptr;
	WEAPON_SYSTEM* m_pWeaponSystem = nullptr;

	std::vector<VERTEX_3D> m_vertices; // このフレームに描く頂点

	XMFLOAT3 m_iconColor{ 1.0f, 1.0f, 1.0f }; // 今の色

	void AddQuad(float x, float y, float width, float height, float v0, float v1, float alpha);
	void AddIcon(float x, float y, float width, float height, float rate);

public:
	WEAPON_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;

	// ─── アイコンの並び全体の横幅と、左端・上端の位置
	static float GetRowWidth();
	static float GetRowLeft();
	static float GetRowTop();
};
