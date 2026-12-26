#pragma once
#include "core/types.hpp"
#include <cstdint>

namespace sdk {

struct TraceFilter {
    uint64_t mask = 0x1c1003;
    int skip_entity = -1;
    int team = 0;
};

struct TraceResult {
    bool hit = false;
    bool started_solid = false;
    float fraction = 1.f;
    Vec3 end_pos{};
    Vec3 normal{};
    int hit_entity = -1;
    int hit_group = 0;
    int hit_box = 0;
    float damage = 0.f;
};

struct BulletParams {
    Vec3 origin{};
    Vec3 direction{};
    float range = 8192.f;
    float range_modifier = 0.98f;
    float penetration = 1.f;
    int damage = 0;
    int hit_group = 0;
    int hit_box = 0;
    int team = 0;
    int attacker = -1;
};

class Trace {
public:
    static Trace& Instance();
    bool Resolve();
    TraceResult Line(const Vec3& start, const Vec3& end, const TraceFilter& filter = {});
    TraceResult Hull(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, const TraceFilter& filter = {});
    TraceResult Bullet(const BulletParams& params);
    bool CanPenetrate(const Vec3& start, const Vec3& end, float* damage_out = nullptr);
    float Damage(const Vec3& start, const Vec3& end, int hit_group, int hit_box, int target);
    bool IsVisible(const Vec3& start, const Vec3& end, int skip_entity = -1);

private:
    void* engine_trace_ = nullptr;
};

} // namespace sdk
