#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>

namespace cine {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    constexpr Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    constexpr Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
};

inline Vec3 Normalize(const Vec3& v) {
    const float len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (len < 1e-6f) return {0.0f, 0.0f, 1.0f};
    return {v.x / len, v.y / len, v.z / len};
}

inline Vec3 RotateY(const Vec3& v, float degrees) {
    const float rad = degrees * (std::numbers::pi_v<float> / 180.0f);
    const float c = std::cos(rad);
    const float s = std::sin(rad);
    return {v.x * c + v.z * s, v.y, -v.x * s + v.z * c};
}

// 1. Physical Camera & Exposure (EV100)
struct CameraParams {
    float aperture = 2.8f;              // f-stop (N)
    float shutterSpeed = 1.0f / 48.0f;  // 24 fps, 180-degree shutter
    float iso = 100.0f;
    float exposureCompensation = 0.0f;  // +/- EV stops
};

inline float ComputeEV100(const CameraParams& cam) {
    const float ev100 = std::log2((cam.aperture * cam.aperture) / cam.shutterSpeed * (100.0f / cam.iso));
    return ev100 - cam.exposureCompensation;
}

inline float ComputeExposureScale(const CameraParams& cam) {
    const float maxLuminance = 1.2f * std::pow(2.0f, ComputeEV100(cam));
    return 1.0f / std::max(maxLuminance, 0.0001f);
}

// 2. Kelvin Color Temperature -> Linear RGB (Ready for Shader UBOs)
inline Vec3 KelvinToLinearRGB(float kelvin) {
    const float temp = std::clamp(kelvin, 1000.0f, 40000.0f) / 100.0f;
    float r = 1.0f, g = 1.0f, b = 1.0f;

    if (temp <= 66.0f) {
        r = 1.0f;
        g = std::clamp((99.4708025861f * std::log(temp) - 161.1195681631f) / 255.0f, 0.0f, 1.0f);
    } else {
        r = std::clamp((329.698727446f * std::pow(temp - 60.0f, -0.1332047592f)) / 255.0f, 0.0f, 1.0f);
        g = std::clamp((288.1221695283f * std::pow(temp - 60.0f, -0.0755148492f)) / 255.0f, 0.0f, 1.0f);
    }

    if (temp < 66.0f) {
        b = (temp <= 19.0f)
                ? 0
