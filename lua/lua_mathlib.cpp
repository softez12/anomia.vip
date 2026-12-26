#include "lua/lua_mathlib.hpp"
#include <cmath>

namespace nl::lua {

MathLib& MathLib::Instance() {
    static MathLib math;
    return math;
}

void MathLib::Register() {}

float MathLib::AngleNormalize(float angle) {
    while (angle > 180.f) angle -= 360.f;
    while (angle < -180.f) angle += 360.f;
    return angle;
}

float MathLib::AngleDiff(float dest, float src) {
    return AngleNormalize(dest - src);
}

float MathLib::VectorLerp(float a, float b, float t) {
    return a + (b - a) * t;
}

Vec3 MathLib::VectorVectorsFLU(const Vec3& forward) {
    return forward.normalized();
}

float MathLib::Approach(float target, float value, float speed) {
    const float delta = target - value;
    if (delta > speed) return value + speed;
    if (delta < -speed) return value - speed;
    return target;
}

float MathLib::RemapValClamped(float val, float a, float b, float c, float d) {
    if (b == a) return c;
    const float t = (val - a) / (b - a);
    const float clamped = t < 0.f ? 0.f : (t > 1.f ? 1.f : t);
    return c + (d - c) * clamped;
}

float MathLib::SmoothCurve(float x) {
    return x * x * (3.f - 2.f * x);
}

float MathLib::Snap(float value, float step) {
    return step == 0.f ? value : std::round(value / step) * step;
}

float MathLib::Sign(float x) {
    return x > 0.f ? 1.f : (x < 0.f ? -1.f : 0.f);
}

float MathLib::Clamp(float value, float min, float max) {
    return value < min ? min : (value > max ? max : value);
}

} // namespace nl::lua
