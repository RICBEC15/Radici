#pragma once

// Small vector helpers for the character core. Units are centimeters, axes follow Unreal:
// X forward (the character faces +X), Y to the side, Z up, feet on Z = 0.

#include <cmath>

namespace radici::character {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

inline Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(Vec3 a) { return {-a.x, -a.y, -a.z}; }
inline Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline Vec3 operator*(float s, Vec3 a) { return {a.x * s, a.y * s, a.z * s}; }
inline Vec3 mul(Vec3 a, Vec3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline float length(Vec3 a) { return std::sqrt(dot(a, a)); }
inline Vec3 normalized(Vec3 a) {
    const float len = length(a);
    return len > 1e-12f ? a * (1.0f / len) : Vec3{0.0f, 0.0f, 1.0f};
}
inline Vec3 lerp3(Vec3 a, Vec3 b, float t) { return a + (b - a) * t; }
inline float lerp1(float a, float b, float t) { return a + (b - a) * t; }
inline float clamp1(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

}  // namespace radici::character
