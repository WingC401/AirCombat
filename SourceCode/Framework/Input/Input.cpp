// ============================================================
// Input.cpp
// GAME_INPUT クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "Input.h"

BYTE GAME_INPUT::m_oldKeyState[256];
BYTE GAME_INPUT::m_keyState[256];

bool GAME_INPUT::m_bMouseCapture = false;
bool GAME_INPUT::m_bMouseHolding = false;
int GAME_INPUT::m_mouseMoveX = 0;
int GAME_INPUT::m_mouseMoveY = 0;
int GAME_INPUT::m_mouseWheel = 0;
int GAME_INPUT::m_mouseWheelStock = 0;

// ------------------------------------------------------------
// Initialize
// 初期化する
// 引数：なし
// ------------------------------------------------------------
void GAME_INPUT::Initialize()
{

	memset( m_oldKeyState, 0, 256 );
	memset( m_keyState, 0, 256 );

}

// ------------------------------------------------------------
// Finalize
// 終了処理
// 引数：なし
// ------------------------------------------------------------
void GAME_INPUT::Finalize()
{

	// ─── 隠していたカーソルを元に戻す
	SetMouseCapture( false );

}

// ------------------------------------------------------------
// Update
// 毎フレームの更新
// 引数：なし
// ------------------------------------------------------------
void GAME_INPUT::Update()
{

	memcpy( m_oldKeyState, m_keyState, 256 );

	GetKeyboardState( m_keyState );

	// ─── マウスのボタンは、今押されているかを直接調べて入れ直す
	m_keyState[VK_LBUTTON] = (GetAsyncKeyState( VK_LBUTTON ) & 0x8000) ? 0x80 : 0;
	m_keyState[VK_RBUTTON] = (GetAsyncKeyState( VK_RBUTTON ) & 0x8000) ? 0x80 : 0;
	m_keyState[VK_MBUTTON] = (GetAsyncKeyState( VK_MBUTTON ) & 0x8000) ? 0x80 : 0;

	MouseUpdate();

}

// ------------------------------------------------------------
// MouseUpdate
// マウスの移動量とホイールの量を更新する
// 引数：なし
// ------------------------------------------------------------
void GAME_INPUT::MouseUpdate()
{
	m_mouseMoveX = 0;
	m_mouseMoveY = 0;

	// ─── たまっているホイールの量を、刻みの数に直して取り出す
	m_mouseWheel = m_mouseWheelStock / WHEEL_DELTA;
	m_mouseWheelStock -= m_mouseWheel * WHEEL_DELTA;

	// ─── マウスで操作するのは、ウィンドウが一番手前にあるあいだだけ
	HWND lWindow = GetWindow();
	const bool lIsActive = m_bMouseCapture && lWindow != nullptr && GetForegroundWindow() == lWindow;

	if (!lIsActive)
	{
		// ─── 固定をやめて、カーソルを見えるように戻す
		if (m_bMouseHolding)
		{
			ShowCursor( TRUE );
			m_bMouseHolding = false;
		}
		return;
	}

	// ─── ウィンドウの中央の位置
	POINT lCenter = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
	ClientToScreen( lWindow, &lCenter );

	if (m_bMouseHolding)
	{
		// ─── 中央からどれだけ動いたかが、このフレームの移動量
		POINT lCursor;
		if (GetCursorPos( &lCursor ))
		{
			m_mouseMoveX = lCursor.x - lCenter.x;
			m_mouseMoveY = lCursor.y - lCenter.y;
		}
	}
	else
	{
		// ─── 固定を始めたフレームは、カーソルを隠すだけにする
		ShowCursor( FALSE );
		m_bMouseHolding = true;
	}

	// ─── カーソルを中央に戻す
	SetCursorPos( lCenter.x, lCenter.y );
}

// ------------------------------------------------------------
// SetMouseCapture
// マウス
// マウスで操作するかを切り替える
// 引数：bCapture - マウスで操作するか
// ------------------------------------------------------------
void GAME_INPUT::SetMouseCapture( bool bCapture )
{
	m_bMouseCapture = bCapture;

	// ─── やめるときは、すぐにカーソルを見えるように戻す
	if (!bCapture && m_bMouseHolding)
	{
		ShowCursor( TRUE );
		m_bMouseHolding = false;
	}
}

// ------------------------------------------------------------
// AddMouseWheel
// ホイールが回されたときに、ウィンドウの処理から呼ぶ
// 引数：delta - ホイールを回した量
// ------------------------------------------------------------
void GAME_INPUT::AddMouseWheel( int delta )
{
	m_mouseWheelStock += delta;
}

// ------------------------------------------------------------
// GetKeyPress
// マウスのボタンも、キーと同じように調べられる
// 引数：keyCode - キーの番号
// ------------------------------------------------------------
bool GAME_INPUT::GetKeyPress(BYTE keyCode)
{
	return (m_keyState[keyCode] & 0x80);
}

// ------------------------------------------------------------
// GetKeyTrigger
// キーが、このフレームに押されたか
// 引数：keyCode - キーの番号
// ------------------------------------------------------------
bool GAME_INPUT::GetKeyTrigger(BYTE keyCode)
{
	return ((m_keyState[keyCode] & 0x80) && !(m_oldKeyState[keyCode] & 0x80));
}
