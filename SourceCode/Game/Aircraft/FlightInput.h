// ============================================================
// FlightInput.h
// FLIGHT_INPUT 構造体の宣言
// 操縦者が機体に渡す、1 フレーム分の操縦入力。
// 制作者：Chan WingChung
// ============================================================

#pragma once

class GAME_OBJECT;

constexpr float FLIGHT_THROTTLE_NORMAL = 1.0f; // 基本の速さのスロットル

// ─── 操縦入力
struct FLIGHT_INPUT
{
	// ─── 操縦桿とスロットル
	float pitch      = 0.0f;                   // 上下、-1～1、下が +
	float yaw        = 0.0f;                   // 左右、-1～1、右が +
	float throttle   = FLIGHT_THROTTLE_NORMAL; // 基本の速さに掛ける倍率
	bool  bKeepLevel = false;                  // 操作中も傾きを水平に戻すか

	// ─── 武器のボタン
	bool bFireGun     = false;
	bool bFireMissile = false;
	bool bUseFlare    = false;

	GAME_OBJECT* pMissileTarget = nullptr; // ミサイルの目標

	// ─── 何も操作していない状態に戻す
	void Clear() { *this = FLIGHT_INPUT(); }
};
