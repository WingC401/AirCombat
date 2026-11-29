// ============================================================
// LockOnUI.h
// LOCK_ON_UI クラスの宣言
// ロックオンと、敵のいる方向の表示。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\UIObject.h"
#include "Framework\Graphics\Renderer.h"
#include <vector>

class PLAYER;
class CAMERA;
class ENEMY_MANAGER;
class LOCK_ON_SYSTEM;

// ─── ロックオンと、敵のいる方向の表示
class LOCK_ON_UI : public UI_OBJECT
{
public:
	// ─── 枠の 1 辺の長さと、線の太さ
	static constexpr float LOCKON_FRAME_SIZE = 56.0f;
	static constexpr float LOCKON_LINE_WIDTH = 2.0f;

	// ─── ロックオンしている敵の、枠の線の太さと、内側の目印の長さ
	static constexpr float LOCKON_LOCKED_LINE_WIDTH = 4.0f;
	static constexpr float LOCKON_TICK_LENGTH       = 12.0f;

	// ─── 矢印の大きさと、画面の端からの距離
	static constexpr float LOCKON_ARROW_SIZE   = 22.0f;
	static constexpr float LOCKON_ARROW_MARGIN = 60.0f;

	// ─── 濃さ
	static constexpr float LOCKON_ALPHA        = 1.0f;
	static constexpr float LOCKON_LOCKED_ALPHA = 1.0f;

private:
	static constexpr int VERTEX_MAX = 2048; // 1 フレームに描ける頂点の数

	ID3D11Buffer* m_pVertexBuffer = nullptr;

	// ─── プレイヤーとロックオン、カメラ、敵
	PLAYER*         m_pPlayer       = nullptr;
	LOCK_ON_SYSTEM* m_pLockOnSystem = nullptr;
	CAMERA*         m_pCamera       = nullptr;
	ENEMY_MANAGER*  m_pEnemyManager = nullptr;

	std::vector<VERTEX_3D> m_vertices; // このフレームに描く頂点

	XMFLOAT3 m_normalColor{ 1.0f, 1.0f, 1.0f }; // ロックオンしていない敵の、今の色

	void AddTriangle(const XMFLOAT2& a, const XMFLOAT2& b, const XMFLOAT2& c, const XMFLOAT4& color);
	void AddLine(const XMFLOAT2& from, const XMFLOAT2& to, float width, const XMFLOAT4& color);
	void AddFrame(const XMFLOAT2& center, float size, float width, const XMFLOAT4& color);
	void AddTicks(const XMFLOAT2& center, float size, float length, float width, const XMFLOAT4& color);
	void AddArrow(const XMFLOAT2& position, const XMFLOAT2& direction, float size, const XMFLOAT4& color);

	// ─── 敵 1 機ぶんの表示を追加する
	void AddEnemyMark(const VECTOR3& enemyPosition, bool bLocked, bool bMissileReady, const XMMATRIX& view, const XMMATRIX& projection);

public:
	LOCK_ON_UI(SCENE_MANAGER* pSceneManager, SCENE* pScene) : UI_OBJECT(pSceneManager, pScene) {}

	void Initialize() override;
	void Finalize()   override;
	void Update()     override;
	void Draw()       override;
};
