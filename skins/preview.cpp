#include "skins/preview.hpp"
#include "core/log.hpp"

namespace nl::features {

Preview& Preview::Instance() {
    static Preview preview;
    return preview;
}

bool Preview::ShowAgent(int team, int agent) {
    (void)team;
    (void)agent;
    open_ = true;
    return true;
}

bool Preview::ShowWeapon(int def_index, int paint_kit) {
    (void)def_index;
    (void)paint_kit;
    open_ = true;
    return true;
}

void Preview::Close() {
    open_ = false;
}

void Preview::Run() {
    if (open_) {
        Log::File("wl_preview.log", "[preview] active");
    }
}

} // namespace nl::features
