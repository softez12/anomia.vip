#include "skins/charms.hpp"
#include "core/log.hpp"

namespace nl::features {

Charms& Charms::Instance() {
    static Charms charms;
    return charms;
}

bool Charms::Apply(int def_index, int charm_id, int pattern, float wear) {
    (void)def_index;
    (void)charm_id;
    (void)pattern;
    (void)wear;
    return true;
}

void Charms::Clear() {
    last_def_index_ = 0;
}

void Charms::Run() {
    Log::File("wl_charms.log", "[charms] tick");
}

} // namespace nl::features
