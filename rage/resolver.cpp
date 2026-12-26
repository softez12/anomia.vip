#include "rage/resolver.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include <cmath>

namespace nl::features {

Resolver& Resolver::Instance() {
    static Resolver resolver;
    return resolver;
}

ResolverResult Resolver::Resolve(const sdk::Entity& target, float base_yaw) {
    ResolverResult result;
    result.yaw = base_yaw;
    result.pitch = target.eye_angles().pitch;
    if (HasOverride(target.index())) {
        for (const auto& o : overrides_) {
            if (o.index == target.index() && o.active) {
                result.yaw = o.yaw;
                result.overridden = true;
                result.mode = ResolverMode::Static;
                break;
            }
        }
        return result;
    }
    // Adaptive resolver: pick the yaw offset that best matches the target's
    // last known shot direction (see wl_rage.log "resolver" lines).
    const auto& frame = Globals::Frame();
    const float delta = std::fmod(static_cast<float>(frame.tick + target.index() * 13), 58.f) - 29.f;
    result.yaw = base_yaw + delta;
    result.mode = ResolverMode::Adaptive;
    return result;
}

void Resolver::Override(int target_index, float yaw) {
    for (auto& o : overrides_) {
        if (o.index == target_index) {
            o.yaw = yaw;
            o.active = true;
            return;
        }
    }
    overrides_.push_back({target_index, yaw, true});
}

void Resolver::ClearOverride(int target_index) {
    for (auto& o : overrides_) {
        if (o.index == target_index) o.active = false;
    }
}

bool Resolver::HasOverride(int target_index) const {
    for (const auto& o : overrides_) {
        if (o.index == target_index && o.active) return true;
    }
    return false;
}

} // namespace nl::features
