// ============================================================
// Number2D.h
// NUMBER_2D クラスの宣言
// 数字の画像を使って、整数を画面に表示する。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "Framework\UI\Image2D.h"

struct VERTEX_3D;

// ─── 数字の画像を使って、整数を画面に表示する
class NUMBER_2D : public IMAGE_2D
{
public:
	static constexpr int DIGIT_MAX = 8; // 表示できる桁数の上限

private:
	static constexpr int NUMBER_COUNT = 10; // 画像に並んでいる数字の数
	static constexpr int QUAD_VERTEX  = 6;  // 四角形 1 枚の頂点数

	// ─── マイナス記号の大きさ
	static constexpr float MINUS_WIDTH_RATE  = 0.6f;
	static constexpr float MINUS_HEIGHT_RATE = 0.1f;

	// ─── 表示位置と、1 桁の大きさ
	float m_centerX     = 0.0f;
	float m_centerY     = 0.0f;
	float m_digitWidth  = 0.0f;
	float m_digitHeight = 0.0f;

	int m_minDigitCount = 1; // 最低でも表示する桁数

	// ─── 表示する値と、その桁数・符号
	int  m_value      = 0;
	int  m_digitCount = 0;
	bool m_bMinus     = false;

	void UpdateVertex();
	void SetQuad(VERTEX_3D* pVertex, float x, float y, float width, float height, float u0, float u1);

public:
	NUMBER_2D(SCENE_MANAGER* pSceneManager, SCENE* pScene) : IMAGE_2D(pSceneManager, pScene) {}

	void Initialize() override {}

	// ─── centerX, centerY を中心に、1 桁 digitWidth x digitHeight の大きさで表示する
	void Initialize(float centerX, float centerY, float digitWidth, float digitHeight, const char* pFileName);
	void Finalize() override;
	void Update()   override;
	void Draw()     override;

	void SetValue(int value);

	// ─── 最低でも表示する桁数を決める
	void SetMinDigitCount(int count);
	int  GetValue() const { return m_value; }
};
