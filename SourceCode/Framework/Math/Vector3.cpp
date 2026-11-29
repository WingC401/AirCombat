// ============================================================
// Vector3.cpp
// VECTOR3 クラスの実装
// 制作者：Chan WingChung
// ============================================================

#include "Vector3.h"

#include <stdlib.h>
#include <DirectXMath.h>

// ------------------------------------------------------------
// operator=
// 標準的なオブジェクトの保守
// 代入
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
VECTOR3& VECTOR3::operator=(const VECTOR3& a)
{
	x = a.x;
	y = a.y;
	z = a.z;
	return *this;
}

// ------------------------------------------------------------
// operator==
// 等しさのチェック
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
bool VECTOR3::operator==(const VECTOR3& a) const
{
	return x == a.x && y == a.y && z == a.z;
}

// ------------------------------------------------------------
// operator!=
// 2 つのベクトルが違うか
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
bool VECTOR3::operator!=(const VECTOR3& a) const
{
	return x != a.x || y != a.y || z != a.z;
}

// ------------------------------------------------------------
// operator+=
// 組み合わせ代入演算
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
VECTOR3& VECTOR3::operator +=(const VECTOR3& a)
{
	x += a.x;
	y += a.y;
	z += a.z;
	return *this;
}

// ------------------------------------------------------------
// operator-=
// ベクトルを引く
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
VECTOR3& VECTOR3::operator -=(const VECTOR3& a)
{
	x -= a.x;
	y -= a.y;
	z -= a.z;
	return *this;
}

// ------------------------------------------------------------
// operator*=
// ベクトルに数を掛ける
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
VECTOR3& VECTOR3::operator *=(const float a)
{
	x *= a;
	y *= a;
	z *= a;
	return *this;
}

// ------------------------------------------------------------
// operator/=
// ベクトルを数で割る
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
VECTOR3& VECTOR3::operator /=(const float a)
{
	float lOneOverA = 1.0f / a;
	x *= lOneOverA;
	y *= lOneOverA;
	z *= lOneOverA;
	return *this;
}

// ------------------------------------------------------------
// Normalize
// ベクトルを正規化する
// 引数：なし
// ------------------------------------------------------------
void VECTOR3::Normalize()
{
	float lMagSq = x * x + y * y + z * z;
	if (lMagSq > 0.0f) {	// 0除算をチェックする
		float lOneOverMag = static_cast<float>(1.0f / sqrt(lMagSq));
		x *= lOneOverMag;
		y *= lOneOverMag;
		z *= lOneOverMag;
	}
}

// ------------------------------------------------------------
// Length
// 長さ
// 引数：なし
// ------------------------------------------------------------
float VECTOR3::Length() const
{
	return static_cast<float>(sqrt(x * x + y * y + z * z));
}

// ------------------------------------------------------------
// operator*
// ベクトルの内積
// 標準の乗算記号をこれにオーバーロードする
// 引数：a - 1 つ目の値
// ------------------------------------------------------------
float VECTOR3::operator *(const VECTOR3& a) const
{
	return x * a.x + y * a.y + z * a.z;
}

// ------------------------------------------------------------
// LerpVec3
// a から b へ、t の割合だけ近づけたベクトルを返す
// 引数：a - 1 つ目の値
//        b - 2 つ目の値
//        t - 割合
// ------------------------------------------------------------
VECTOR3 LerpVec3(const VECTOR3& a, const VECTOR3& b, float t)
{
	return a + (b - a) * t;
}

// ------------------------------------------------------------
// LerpFloat
// a から b へ、t の割合だけ近づけた値を返す
// 引数：a - 1 つ目の値
//        b - 2 つ目の値
//        t - 割合
// ------------------------------------------------------------
float LerpFloat(float a, float b, float t)
{
	return a + (b - a) * t;
}

// ------------------------------------------------------------
// ClampFloat
// value を、mn 以上 mx 以下に収めて返す
// 引数：v - ベクトル
//        mn - 下限
//        mx - 上限
// ------------------------------------------------------------
float ClampFloat(float v, float mn, float mx)
{
	if (v < mn) return mn;
	if (v > mx) return mx;
	return v;
}

// ------------------------------------------------------------
// LerpRate
// 「60fps のとき 1 フレームに近づく割合」を、経過時間に合った割合に直す。
// Lerp の t に使うと、フレームレートが変わっても同じ速さで目標値に近づく
// 引数：ratePerFrame - 60fps のとき、1 フレームに近づく割合
//        deltaTime - 前のフレームからの経過時間
// ------------------------------------------------------------
float LerpRate(float ratePerFrame, float deltaTime)
{
	const float lRate = ClampFloat(ratePerFrame, 0.0f, 1.0f);
	return 1.0f - powf(1.0f - lRate, deltaTime * 60.0f);
}

// ------------------------------------------------------------
// WrapAngleRad
// 角度を -PI から PI の範囲に収める
// 引数：angle - 角度
// ------------------------------------------------------------
float WrapAngleRad(float angle)
{
	const float lPi = 3.14159265f;
	const float lTwoPi = lPi * 2.0f;

	while (angle > lPi) angle -= lTwoPi;
	while (angle < -lPi) angle += lTwoPi;
	return angle;
}

// ------------------------------------------------------------
// NormalizeVec3
// 長さ 1 のベクトルにする
// 引数：v - ベクトル
//        fallback - 計算できないときに返す値
// ------------------------------------------------------------
VECTOR3 NormalizeVec3(const VECTOR3& v, const VECTOR3& fallback)
{
	const float lLength = v.Length();
	if (lLength <= MATH_EPSILON) return fallback;

	return v * (1.0f / lLength);
}

// ------------------------------------------------------------
// CrossVec3
// 外積
// 引数：a - 1 つ目の値
//        b - 2 つ目の値
// ------------------------------------------------------------
VECTOR3 CrossVec3(const VECTOR3& a, const VECTOR3& b)
{
	return VECTOR3(
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x);
}

// ------------------------------------------------------------
// RotateTowardVec3
// from を to の向きへ、最大 maxAngle だけ回した向きを返す
// 引数：from - 始点
//        to - 終点
//        maxAngle - 変えられる角度の上限
// ------------------------------------------------------------
VECTOR3 RotateTowardVec3(const VECTOR3& from, const VECTOR3& to, float maxAngle)
{
	VECTOR3 lTarget = to;

	// ─── 2 つの向きのなす角
	float lCosAngle = ClampFloat(from * lTarget, -1.0f, 1.0f);

	// ─── ほぼ真後ろのときは回る向きが決まらないので、目標を少しずらす
	if (lCosAngle < -0.999f)
	{
		lTarget = NormalizeVec3(lTarget + VECTOR3(0.2f, 0.2f, 0.0f), to);
		lCosAngle = ClampFloat(from * lTarget, -1.0f, 1.0f);
	}

	const float lAngle = acosf(lCosAngle);

	// ─── 回せる角度の中に収まるなら、目標の向きにする
	if (lAngle <= maxAngle || lAngle <= MATH_EPSILON) return lTarget;

	// ─── 球面線形補間で、maxAngle の分だけ目標へ回す
	const float lRate = maxAngle / lAngle;
	const float lSinAngle = sinf(lAngle);
	const float lFromWeight = sinf((1.0f - lRate) * lAngle) / lSinAngle;
	const float lToWeight = sinf(lRate * lAngle) / lSinAngle;

	return NormalizeVec3(from * lFromWeight + lTarget * lToWeight, lTarget);
}

// ------------------------------------------------------------
// DistancePointToSegment
// 点 p と、線分 a-b の距離
// 引数：p - 点の位置
//        a - 1 つ目の値
//        b - 2 つ目の値
// ------------------------------------------------------------
float DistancePointToSegment(const VECTOR3& p, const VECTOR3& a, const VECTOR3& b)
{
	const VECTOR3 lAb = b - a;
	const float lLengthSq = lAb * lAb;

	// ─── 線分の長さがほぼ 0 なら、点同士の距離
	if (lLengthSq <= 0.000001f)
	{
		return (p - a).Length();
	}

	// ─── p から線分へ下ろした足の位置
	const float lRate = ClampFloat(((p - a) * lAb) / lLengthSq, 0.0f, 1.0f);
	const VECTOR3 lNearest = a + lAb * lRate;

	return (p - lNearest).Length();
}

// ------------------------------------------------------------
// RotateByEuler
// v を、オイラー角 rotation で回す。機体の描画と同じ順番で回す
// 引数：v - 回すベクトル
//        rotation - 回転
// ------------------------------------------------------------
VECTOR3 RotateByEuler(const VECTOR3& v, const VECTOR3& rotation)
{
	const DirectX::XMMATRIX lRot = DirectX::XMMatrixRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);
	const DirectX::XMVECTOR lOut = DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(v.x, v.y, v.z, 0.0f), lRot);

	DirectX::XMFLOAT3 lResult;
	DirectX::XMStoreFloat3(&lResult, lOut);

	return VECTOR3(lResult.x, lResult.y, lResult.z);
}

// ------------------------------------------------------------
// RandomFloat
// mn 以上 mx 以下の乱数
// 引数：mn - 下限
//        mx - 上限
// ------------------------------------------------------------
float RandomFloat(float mn, float mx)
{
	const float lRate = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
	return mn + (mx - mn) * lRate;
}

// ------------------------------------------------------------
// RandomSign
// 1 か -1 を同じ確率で返す
// 引数：なし
// ------------------------------------------------------------
float RandomSign()
{
	return (rand() % 2 == 0) ? 1.0f : -1.0f;
}

// ------------------------------------------------------------
// IsInCone
// target が、origin から見て forward の向きの range 以内・angle 以内にあるか
// 引数：origin - 見る位置
//        forward - 見る向き
//        target - 調べる位置
//        range - 距離の上限
//        angle - 正面からの角度の上限
// ------------------------------------------------------------
bool IsInCone(const VECTOR3& origin, const VECTOR3& forward, const VECTOR3& target, float range, float angle)
{
	const VECTOR3 lToTarget = target - origin;
	const float   lDistance = lToTarget.Length();
	if (lDistance > range || lDistance <= MATH_EPSILON) return false;

	const float lCosAngle = forward * (lToTarget * (1.0f / lDistance));
	return lCosAngle >= cosf(angle);
}
