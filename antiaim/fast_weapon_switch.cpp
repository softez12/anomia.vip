#include "antiaim/fast_weapon_switch.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"

namespace nl::features {

FastWeaponSwitch& FastWeaponSwitch::Instance() {
    static FastWeaponSwitch sw;
    return sw;
}

void FastWeaponSwitch::Run(sdk::CUserCmd* cmd) {
    if (!cmd) return;
    active_ = Config::Instance().GetBool(cfg::keys::kAntiaimFastWeaponSwitch, false);
    if (!active_) return;
    const auto& frame = Globals::Frame();
    if (frame.weapon_id == 0) return;
    Log::File("wl_antiaim.log", "[antiaim] fast weapon switch | cmd %d | weapon %d", cmd->command_number, frame.weapon_id);
}

} // namespace nl::features
