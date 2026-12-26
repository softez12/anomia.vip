#include "lua/lua_trace.hpp"
#include "sdk/trace.hpp"

namespace nl::lua {

TraceApi& TraceApi::Instance() {
    static TraceApi api;
    return api;
}

void TraceApi::Register() {}

LuaTraceResult TraceApi::Line(const Vec3& start, const Vec3& end, int skip_entity) {
    sdk::TraceFilter filter;
    filter.skip_entity = skip_entity;
    const sdk::TraceResult result = sdk::Trace::Instance().Line(start, end, filter);
    return {result.hit, result.fraction, result.end_pos, result.normal, result.hit_entity,
            result.hit_group, result.hit_box, result.damage};
}

LuaTraceResult TraceApi::Hull(const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, int skip_entity) {
    sdk::TraceFilter filter;
    filter.skip_entity = skip_entity;
    const sdk::TraceResult result = sdk::Trace::Instance().Hull(start, end, mins, maxs, filter);
    return {result.hit, result.fraction, result.end_pos, result.normal, result.hit_entity,
            result.hit_group, result.hit_box, result.damage};
}

LuaTraceResult TraceApi::Bullet(const Vec3& start, const Vec3& end, int skip_entity) {
    sdk::TraceFilter filter;
    filter.skip_entity = skip_entity;
    const sdk::TraceResult result = sdk::Trace::Instance().Line(start, end, filter);
    return {result.hit, result.fraction, result.end_pos, result.normal, result.hit_entity,
            result.hit_group, result.hit_box, result.damage};
}

bool TraceApi::CanPenetrate(const Vec3& start, const Vec3& end) {
    return sdk::Trace::Instance().CanPenetrate(start, end);
}

float TraceApi::Damage(const Vec3& start, const Vec3& end, int hit_group, int hit_box, int target) {
    return sdk::Trace::Instance().Damage(start, end, hit_group, hit_box, target);
}

} // namespace nl::lua
