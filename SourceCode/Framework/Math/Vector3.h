// ============================================================
// Vector3.h
// VECTOR3 クラスの宣言
// 制作者：Chan WingChung
// ============================================================

#pragma once

#include <math.h>

class VECTOR3
{
public:
	float x, y, z;

	// ─── コンストラクタ
	VECTOR3() { Zero(); }
	VECTOR3(const VECTOR3 &a) : x(a.x), y(a.y), z(a.z) {}
	VECTOR3(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}

// ─── 標準的なオブジェクトの保守
	VECTOR3& operator =(const VECTOR3& a);

	// ─── 等しさのチェック
	bool operator ==(const VECTOR3& a) const;
	bool operator !=(const VECTOR3& a) const;

// ─── ベクトル操作
	void Zero() { x = y = z = 0.0f; }
	
	// ─── 単項式のマイナスは、反転したベクトルを返す
	VECTOR3 operator -() const { return VECTOR3(-x, -y, -z); }

	// ─── 二項式の + と - はベクトルを加算し、減算する
	VECTOR3 operator +(const VECTOR3& a) const { return VECTOR3(x + a.x, y + a.y, z + a.z); }
	VECTOR3 operator -(const VECTOR3& a) const { return VECTOR3(x - a.x, y - a.y, z - a.z); }

	// ─── スカラーによる乗算と除算
	VECTOR3 operator *(float a) const { return VECTOR3(x * a, y * a, z * a); }
	VECTOR3 operator /(float a) const { 
		float lOneOverA = 1.0f / a;
		return VECTOR3(x * lOneOverA, y * lOneOverA, z * lOneOverA); 
	}

	// ─── 組み合わせ代入演算
	VECTOR3& operator +=(const VECTOR3& a);
	VECTOR3& operator -=(const VECTOR3& a);
	VECTOR3& operator *=(const float a);
	VECTOR3& operator /=(const float a);

	// ─── ベクトルを正規化する
	void Normalize();
	
	// ─── 長さ
	float Length() const;

	 // ─── ベクトルの内積
	float operator *(const VECTOR3& a) const;
};

// ─── 計算で 0 とみなす小さな値
constexpr float MATH_EPSILON = 0.0001f;

VECTOR3 LerpVec3(const VECTOR3& a, const VECTOR3& b, float t);
float LerpFloat(float a, float b, float t);
float ClampFloat(float v, float mn, float mx);
// ─── 「60fps のとき 1 フレームに近づく割合」を、経過時間に合った割合に直す
float LerpRate(float ratePerFrame, float deltaTime);

// ─── 角度を -PI から PI の範囲に収める
float WrapAngleRad(float angle);
// ─── 長さ 1 のベクトルにする
VECTOR3 NormalizeVec3(const VECTOR3& v, const VECTOR3& fallback);
// ─── 外積
VECTOR3 CrossVec3(const VECTOR3& a, const VECTOR3& b);
// ─── from を to の向きへ、最大 maxAngle だけ回した向きを返す
VECTOR3 RotateTowardVec3(const VECTOR3& from, const VECTOR3& to, float maxAngle);
// ─── 点 p と、線分 a-b の距離
float DistancePointToSegment(const VECTOR3& p, const VECTOR3& a, const VECTOR3& b);

// ─── v を、オイラー角 rotation で回す。XMMatrixRotationRollPitchYaw と同じ順番
VECTOR3 RotateByEuler(const VECTOR3& v, const VECTOR3& rotation);

// ─── mn 以上 mx 以下の乱数
float RandomFloat(float mn, float mx);
// ─── 1 か -1 を同じ確率で返す
float RandomSign();
// ─── target が、origin から見て forward の向きの range 以内・angle 以内にあるか
bool IsInCone(const VECTOR3& origin, const VECTOR3& forward, const VECTOR3& target, float range, float angle);
