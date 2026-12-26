#include "skins/inventory.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"

namespace nl::features {

Inventory& Inventory::Instance() {
    static Inventory inventory;
    return inventory;
}

bool Inventory::AddItem(const InventoryItem& item) {
    items_.push_back(item);
    return true;
}

bool Inventory::RemoveItem(int def_index) {
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (it->def_index == def_index) {
            items_.erase(it);
            return true;
        }
    }
    return false;
}

void Inventory::Run() {
    auto& cfg = Config::Instance();
    auto_rotate_ = cfg.GetBool(cfg::keys::kInventoryAutoRotate, false);
    both_ = cfg.GetBool(cfg::keys::kInventoryBoth, false);
}

} // namespace nl::features
