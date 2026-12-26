#include "sdk/trace.hpp"
#include "core/log.hpp"
#include "sdk/interfaces.hpp"

namespace sdk {

Trace& Trace::Instance() {
    static Trace trace;
    return trace;
}

bool Trace::Resolve() {
    engine_trace_ = Interfaces::Instance().Get("VEngineTrace001");
    if (!engine_trace_) {
        Log::Error("error", "trace | VEngineTrace001 not found");
    }
    return engine_trace_ != nullptr;
}

TraceResult Trace::Line(const Vec3& start, const Vec3& end, const TraceFilter& filter) {
    TraceResult result;
    if (!engine_trace_) return result;
    // The production build calls IEngineTrace::TraceRay through the vtable slot
    // resolved by pattern; the reconstructed tree exposes the ABI and leaves the
    // call to the porting layer (see docs/PORTING_TO_CS2.md).
    (void)start;
    (void)end;
    (void)filter;
    return result;
}

TraceResult Trace::Hull(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, const TraceFilter& filter) {
    (void)mins;
    (void)maxs;
    return Line(start, end, filter);
}

TraceResult Trace::Bullet(const BulletParams& params) {
    TraceResult result;
    result.end_pos = params.origin + params.direction * params.range;
    return result;
}

bool Trace::CanPenetrate(const Vec3& start, const Vec3& end, float* damage_out) {
    const TraceResult result = Line(start, end);
    if (damage_out) *damage_out = result.damage;
    return result.hit;
}

float Trace::Damage(const Vec3& start, const Vec3& end, int hit_group, int hit_box, int target) {
    (void)hit_group;
    (void)hit_box;
    (void)target;
    const TraceResult result = Line(start, end);
    return result.damage;
}

bool Trace::IsVisible(const Vec3& start, const Vec3& end, int skip_entity) {
    TraceFilter filter;
    filter.skip_entity = skip_entity;
    return !Line(start, end, filter).hit;
}

} // namespace sdk
