// ============================================================
// FlightParam.h
// FLIGHT_PARAM 構造体の宣言
// 機体ごとの飛行性能。
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include "main.h"

// ─── 飛行性能
struct FLIGHT_PARAM
{
	// ─── 速さと旋回
	float moveSpeed   = 20.0f;                      // 基本の速さ
	float turnRateMax = XMConvertToRadians(150.0f); // 旋回の速さの上限
	float bankAngle   = XMConvertToRadians(60.0f);  // 旋回中に傾ける角度

	// ─── 水平に戻る動き
	float autoLevelDelay     = 0.5f;                      // 戻り始めるまでの時間
	float autoLevelRollRate  = XMConvertToRadians(90.0f); // 傾きが戻る速さ
	float autoLevelPitchRate = XMConvertToRadians(15.0f); // 機首が戻る速さ

	// ─── 滑らかさ
	float turnLerp     = 0.25f; // 旋回の速さ
	float bankLerp     = 0.08f; // 見た目の傾き
	float velocityLerp = 0.10f; // 移動の慣性
};
