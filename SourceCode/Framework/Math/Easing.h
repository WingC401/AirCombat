// ============================================================
// Easing.h
// イージングの関数
// 制作者：Chan WingChung
// ============================================================

#include <cmath>

inline float EaseInOutQuad(float t) {
    return t < 0.5f ? 2.0f * t * t : -1.0f + (4.0f - 2.0f * t) * t;
}

inline float EaseOutCubic(float t) {
    t -= 1.0f;
    return t * t * t + 1.0f;
}

inline float EaseOutQuint(float t) {
    return 1.0f - powf(1.0f - t, 5.0f);
}