#include "sdk/econ.hpp"
#include "core/log.hpp"
#include <fstream>

namespace sdk {

Econ& Econ::Instance() {
    static Econ econ;
    return econ;
}

bool Econ::Resolve() {
    inventory_ = nullptr;
    return true;
}

bool Econ::LoadItemsGame(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        Log::Error("error", "skins | items_game.txt not found in vpk");
        return false;
    }
    // items_game.txt is a Valve KeyValues file; the production build parses it
    // from pak01_dir.vpk. The reconstructed tree keeps the item table empty
    // until the VPK reader is wired.
    return true;
}

const EconItem* Econ::FindItem(int def_index) const {
    auto it = by_def_.find(def_index);
    return it == by_def_.end() ? nullptr : &items_[it->second];
}

bool Econ::ApplySkin(int def_index, int paint_kit, int wear, int seed, int stat_trak) {
    (void)def_index;
    (void)paint_kit;
    (void)wear;
    (void)seed;
    (void)stat_trak;
    return true;
}

} // namespace sdk
