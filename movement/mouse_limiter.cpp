#include "movement/mouse_limiter.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

MouseLimiter& MouseLimiter::Instance() {
    static MouseLimiter limiter;
    return limiter;
}

void MouseLimiter::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    auto& cfg = Config::Instance();
    active_ = cfg.GetBool(cfg::keys::kMovementMouseLimiter, false);
    if (!active_) return;
    const float divisor = cfg.GetFloat(cfg::keys::kMovementMouseLimiterDivisor, 2.f);
    if (divisor > 0.f) {
        cmd->mouse_dx = static_cast<int>(cmd->mouse_dx / divisor);
        cmd->mouse_dy = static_cast<int>(cmd->mouse_dy / divisor);
    }
}

} // namespace nl::features
