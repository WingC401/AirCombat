// ============================================================
// PlayerAuto.h
// PLAYER_AUTO クラスの宣言
// 自動モードのステート。カメラとモードの切り替えを見る。
// 制作者：Chan WingChung
// ============================================================

#pragma once
#include "Game\Player\PlayerState.h"
#include "Game\Pilot\AIParam.h"

class ENEMY_MANAGER;

// ─── 自動モード
class PLAYER_AUTO : public PLAYER_STATE
{
private:
	// ─── キーの割り当て
	static constexpr BYTE KEY_MANUAL_MODE = 'O'; // 手動へ戻す
	static constexpr BYTE KEY_NEXT_CAMERA = 'P'; // カメラを次へ

	// ─── 自動モードの AI の性格
	static constexpr float AUTO_ESCAPE_THROTTLE = 2.0f;                      // 回避中のスロットル
	static constexpr float AUTO_ATTACK_RANGE    = 250.0f;                    // ミサイルを撃つ距離
	static constexpr float AUTO_ATTACK_ANGLE    = XMConvertToRadians(30.0f); // ミサイルを撃つ角度
	static constexpr float AUTO_LOCK_TIME       = 0.0f;                      // 捉えてから撃つまでの時間
	static constexpr float AUTO_MISSILE_WAIT    = 1.0f;                      // ミサイルを撃つ間隔
	static constexpr float AUTO_FLARE_RATE      = 1.0f;                      // フレアを使う確率

	static constexpr int CAMERA_PLAYER = -1; // カメラがプレイヤーを映しているときの番号

	ENEMY_MANAGER* m_pEnemyManager = nullptr;

	int m_cameraEnemyIndex = CAMERA_PLAYER; // カメラが追っている敵の番号

	void NextCamera();
	void CameraUpdate();
	void SetCameraEnemy(int index);
	void LockOnUpdate();

public:
	PLAYER_AUTO(GAME_OBJECT* pOwner, STATE_MACHINE* pMachine) : PLAYER_STATE(pOwner, pMachine) {}

	void Initialize() override {}
	void Enter()      override;
	void Update()     override;
	void Exit()       override;

	static AI_PARAM MakeAIParam();
};
