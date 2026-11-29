// ============================================================
// AIParam.h
// AI_PARAM 構造体の宣言
// AI の性格。初期値は敵の値。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"

constexpr int AI_INCOMING_NO_LIMIT = -1; // 目標を追うミサイルの数に上限を付けない

// ─── 目標の選び方
enum AI_TARGET_TYPE
{
	AI_TARGET_PLAYER,        // プレイヤー
	AI_TARGET_NEAREST_ENEMY, // 一番近い敵
};

// ─── AI の性格
struct AI_PARAM
{
	AI_TARGET_TYPE targetType = AI_TARGET_PLAYER;

	// ─── 飛行
	float moveThrottle   = 1.0f; // 追尾中のスロットル
	float escapeThrottle = 1.4f; // 回避中のスロットル
	float steerResponse  = 2.0f; // 向きのずれを旋回の速さに変える係数

	// ─── 追尾
	float keepDistance = 40.0f; // これより近づいたら離れる
	float breakTime    = 3.0f;  // 離れ続ける時間
	float leadTimeMax  = 1.5f;  // 先読みする時間の上限

	// ─── ミサイル
	float attackRange        = 180.0f;                    // 撃つ距離
	float attackAngle        = XMConvertToRadians(25.0f); // 撃つ角度
	float lockTime           = 1.5f;                      // 捉え続けてから撃つまでの時間
	float missileWaitMin     = 5.0f;                      // 次に撃つまでの時間の最小
	float missileWaitMax     = 10.0f;                     // 次に撃つまでの時間の最大
	int   missileIncomingMax = 1;                         // 目標を追うミサイルの数の上限

	// ─── マシンガン
	bool  bUseGun  = false;                    // 使うか
	float gunRange = 150.0f;                   // 撃つ距離
	float gunAngle = XMConvertToRadians(3.0f); // 撃つ角度

	// ─── 回避
	float evadeDistance = 100.0f; // 回避を始める距離
	float flareDistance = 50.0f;  // フレアを使う距離
	float flareRate     = 0.5f;   // フレアを使う確率

	float damageTime = 0.3f; // 被弾してから攻撃に戻るまでの時間
};
