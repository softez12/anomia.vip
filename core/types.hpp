#pragma once
#include <cmath>
#include <cstdint>

namespace nl {

struct Vec2 {
    float x = 0.f, y = 0.f;
    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
};

struct Vec3 {
    float x = 0.f, y = 0.f, z = 0.f;
    Vec3() = default;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    Vec3 operator/(float s) const { return {x / s, y / s, z / s}; }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float length_sqr() const { return dot(*this); }
    float length() const { return std::sqrt(length_sqr()); }
    float length_2d() const { return std::sqrt(x * x + y * y); }
    Vec3 normalized() const {
        const float len = length();
        return len > 1e-6f ? *this / len : Vec3{};
    }
};

struct QAngle {
    float pitch = 0.f, yaw = 0.f, roll = 0.f;
    QAngle() = default;
    QAngle(float p, float y, float r) : pitch(p), yaw(y), roll(r) {}
    QAngle operator+(const QAngle& o) const { return {pitch + o.pitch, yaw + o.yaw, roll + o.roll}; }
    QAngle operator-(const QAngle& o) const { return {pitch - o.pitch, yaw - o.yaw, roll - o.roll}; }
};

struct Color {
    uint8_t r = 255, g = 255, b = 255, a = 255;
    constexpr Color() = default;
    constexpr Color(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_ = 255) : r(r_), g(g_), b(b_), a(a_) {}
    uint32_t packed() const {
        return uint32_t(r) | (uint32_t(g) << 8) | (uint32_t(b) << 16) | (uint32_t(a) << 24);
    }
};

struct Matrix3x4 {
    float m[3][4]{};
};

struct VMatrix {
    float m[4][4]{};
};

struct AABB {
    Vec3 min{}, max{};
};

struct VPlane {
    Vec3 normal{};
    float dist = 0.f;
};

struct Rect {
    int x = 0, y = 0, w = 0, h = 0;
};

struct Transform {
    Vec3 position{};
    float scale = 1.f;
    float qx = 0.f, qy = 0.f, qz = 0.f, qw = 1.f;
};

} // namespace nl

// The SDK layer uses the shared math types and the memory helpers directly.
namespace sdk {
using namespace nl;
} // namespace sdk
