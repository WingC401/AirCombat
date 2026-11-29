// ============================================================
// main.cpp
// プログラムの入り口
// ウィンドウを作り、メインループを回す
// 制作者：Chan WingChung
// ============================================================

#include "main.h"
#include <thread>
#include "Framework\Manager\SceneManager.h"
#include "Framework\Input\Input.h"
#include "Game\\Scenes\\TitleScene.h"
#include "Game\\Scenes\\LoadingScene.h"

const char* CLASS_NAME = "AppClass";
const char* WINDOW_NAME = "Air Combat";

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

HWND g_window;

// ------------------------------------------------------------
// GetWindow
// ウィンドウのハンドルを返す
// 引数：なし
// ------------------------------------------------------------
HWND GetWindow()
{
	return g_window;
}


// ------------------------------------------------------------
// WinMain
// プログラムの入り口。ウィンドウを作り、メインループを回す
// 引数：hInstance - アプリケーションのインスタンス
//        hPrevInstance - 使わない
//        lpCmdLine - コマンドラインの文字列
//        nCmdShow - ウィンドウの表示のしかた
// ------------------------------------------------------------
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{


	WNDCLASSEX lWcex;
	{
		lWcex.cbSize = sizeof(WNDCLASSEX);
		lWcex.style = 0;
		lWcex.lpfnWndProc = WndProc;
		lWcex.cbClsExtra = 0;
		lWcex.cbWndExtra = 0;
		lWcex.hInstance = hInstance;
		lWcex.hIcon = nullptr;
		lWcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
		lWcex.hbrBackground = nullptr;
		lWcex.lpszMenuName = nullptr;
		lWcex.lpszClassName = CLASS_NAME;
		lWcex.hIconSm = nullptr;

		RegisterClassEx(&lWcex);


		RECT lRc = { 0, 0, (LONG)SCREEN_WIDTH, (LONG)SCREEN_HEIGHT };
		AdjustWindowRect(&lRc, WS_OVERLAPPEDWINDOW, FALSE);

		g_window = CreateWindowEx(0, CLASS_NAME, WINDOW_NAME, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
			lRc.right - lRc.left, lRc.bottom - lRc.top, nullptr, nullptr, hInstance, nullptr);
	}

	CoInitializeEx(nullptr, COINITBASE_MULTITHREADED);

	SCENE_MANAGER lSceneManager;

	lSceneManager.Initialize();

	// ─── このゲームの、ローディング画面と最初のシーンを決める
	lSceneManager.SetLoadingScene<LOADING_SCENE>();
	lSceneManager.ChangeScene<TITLE_SCENE>();

	ShowWindow(g_window, nCmdShow);
	UpdateWindow(g_window);

	DWORD lDwExecLastTime;
	DWORD lDwCurrentTime;
	timeBeginPeriod(1);
	lDwExecLastTime = timeGetTime();
	lDwCurrentTime = 0;


	MSG lMsg;
	while (1)
	{
		if (PeekMessage(&lMsg, NULL, 0, 0, PM_REMOVE))
		{
			if (lMsg.message == WM_QUIT)
			{
				break;
			}
			else
			{
				TranslateMessage(&lMsg);
				DispatchMessage(&lMsg);
			}
		}
		else
		{
			lDwCurrentTime = timeGetTime();

			if ((lDwCurrentTime - lDwExecLastTime) >= (1000 / 60))
			{
				lDwExecLastTime = lDwCurrentTime;

				lSceneManager.Update();
				lSceneManager.Draw();
			}
		}
	}

	timeEndPeriod(1);

	UnregisterClass(CLASS_NAME, lWcex.hInstance);

	lSceneManager.Finalize();

	CoUninitialize();

	return (int)lMsg.wParam;
}

// ------------------------------------------------------------
// WndProc
// ウィンドウに届いたメッセージを処理する
// 引数：hWnd - ウィンドウのハンドル
//        uMsg - メッセージの種類
//        wParam - メッセージの追加情報 1
//        lParam - メッセージの追加情報 2
// ------------------------------------------------------------
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	switch (uMsg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_MOUSEWHEEL:
		// ─── ホイールを回した量を GAME_INPUT に渡す
		GAME_INPUT::AddMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam));
		break;

	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			DestroyWindow(hWnd);
			break;
		}
		break;

	default:
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

