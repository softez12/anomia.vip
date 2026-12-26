#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

struct LuaTraceResult {
    bool hit = false;
    float fraction = 1.f;
    Vec3 end_pos{};
    Vec3 normal{};
    int entity = -1;
    int hit_group = 0;
    int hit_box = 0;
    float damage = 0.f;
};

class TraceApi {
public:
    static TraceApi& Instance();
    void Register();
    LuaTraceResult Line(const Vec3& start, const Vec3& end, int skip_entity = -1);
    LuaTraceResult Hull(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, int skip_entity = -1);
    LuaTraceResult Bullet(const Vec3& start, const Vec3& end, int skip_entity = -1);
    bool CanPenetrate(const Vec3& start, const Vec3& end);
    float Damage(const Vec3& start, const Vec3& end, int hit_group, int hit_box, int target);
};

} // namespace nl::lua
