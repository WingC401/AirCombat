// ============================================================
// Input.h
// GAME_INPUT クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"

class GAME_INPUT
{
private:
	static BYTE m_oldKeyState[256];
	static BYTE m_keyState[256];

	// ─── マウス
	static bool m_bMouseCapture; // マウスで操作するか
	static bool m_bMouseHolding; // 今、カーソルを中央に固定している最中か

	// ─── このフレームの、マウスの移動量
	static int m_mouseMoveX;
	static int m_mouseMoveY;

	// ─── このフレームの、ホイールを回した量と、次のフレームへ持ち越す端数
	static int m_mouseWheel;
	static int m_mouseWheelStock;

	// ─── マウスの移動量とホイールの量を更新する
	static void MouseUpdate();

public:
	GAME_INPUT() {}

	static void Initialize();
	static void Finalize();
	static void Update();

	// ─── マウスのボタンも、キーと同じように調べられる
	static bool GetKeyPress( BYTE keyCode );
	static bool GetKeyTrigger( BYTE keyCode );

	// ─── マウス
	static void SetMouseCapture( bool bCapture );
	static int  GetMouseMoveX() { return m_mouseMoveX; }
	static int  GetMouseMoveY() { return m_mouseMoveY; }
	static int  GetMouseWheel() { return m_mouseWheel; }
	static void AddMouseWheel( int delta );

};
