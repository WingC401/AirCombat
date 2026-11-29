// ============================================================
// SceneName.h
// シーンの種類の定義
// SCENE には番号として渡し、Framework 側は中身を見ない
// 制作者：Chan WingChung
// ============================================================

#pragma once

// ─── シーンの種類
enum SCENE_NAME
{
	SCENE_NAME_TITLE = 0,
	SCENE_NAME_GAME = 1,
	SCENE_NAME_RESULT = 2,
	SCENE_NAME_LOADING = 3,
	SCENE_NAME_MAX = 4,
};
