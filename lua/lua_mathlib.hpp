#pragma once
#include "core/types.hpp"

namespace nl::lua {

class MathLib {
public:
    static MathLib& Instance();
    void Register();
    float AngleNormalize(float angle);
    float AngleDiff(float dest, float src);
    float VectorLerp(float a, float b, float t);
    Vec3 VectorVectorsFLU(const Vec3& forward);
    float Approach(float target, float value, float speed);
    float RemapValClamped(float val, float a, float b, float c, float d);
    float SmoothCurve(float x);
    float Snap(float value, float step);
    float Sign(float x);
    float Clamp(float value, float min, float max);
};

} // namespace nl::lua
