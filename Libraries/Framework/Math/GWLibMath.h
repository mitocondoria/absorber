#pragma once

#include <random>

constexpr float PI = 3.14159265358979323846f;

inline float ToRadian(float degree) {
    return degree * (3.14159265358979323846f / 180.0f);
}

inline float ToDegree(float radian) {
    return radian * (180.0f / 3.14159265358979323846f);
}

inline float Clamp(float value, float minVal, float maxVal) {
    return (value < minVal) ? minVal : (value > maxVal ? maxVal : value);
}

inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float Distance2D(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

// 2Dベクトルの角度差（符号付き、-PI～PI）
inline float AngleBetween2D(float x1, float y1, float x2, float y2) {
    float angle = std::atan2(x2, y2) - std::atan2(x1, y1);
    // [-PI, PI]に正規化
    while (angle > PI) angle -= 2.0f * PI;
    while (angle < -PI) angle += 2.0f * PI;
    return angle;
}

// 整数乱数 [min, max] を返す
inline int Random(int minVal, int maxVal) {
    static thread_local std::mt19937 mt{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(mt);
}

// 浮動小数乱数 [min, max) を返す
inline float Random(float minVal, float maxVal) {
    static thread_local std::mt19937 mt{ std::random_device{}() };
    std::uniform_real_distribution<float> dist(minVal, maxVal);
    return dist(mt);
}