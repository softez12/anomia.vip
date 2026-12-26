#include "skins/icons.hpp"
#include "core/log.hpp"

namespace nl::features {

Icons& Icons::Instance() {
    static Icons icons;
    return icons;
}

bool Icons::Resolve() {
    return true;
}

bool Icons::OpenVpk(const std::string& path) {
    vpk_open_ = !path.empty();
    if (!vpk_open_) {
        Log::Error("error", "econ images | pak01_dir.vpk not opened");
    }
    return vpk_open_;
}

bool Icons::LoadItemsGame(const std::string& path) {
    if (path.empty()) {
        Log::Error("error", "skins | items_game.txt not found in vpk");
        return false;
    }
    return true;
}

bool Icons::Generate(int def_index, int paint_kit) {
    if (!vpk_open_) {
        Log::Error("error", "icon gen | hooks not installed (see wl_inventory.log)");
        return false;
    }
    icons_.push_back({def_index, paint_kit, "", 0, 0});
    return true;
}

} // namespace nl::features
