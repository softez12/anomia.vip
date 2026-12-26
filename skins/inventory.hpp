#pragma once
#include "sdk/econ.hpp"
#include <vector>

namespace nl::features {

struct InventoryItem {
    int def_index = 0;
    int paint_kit = 0;
    int wear = 0;
    int seed = 0;
    int stat_trak = 0;
    int team = 0;
    bool equipped = false;
};

class Inventory {
public:
    static Inventory& Instance();
    void Run();
    bool AddItem(const InventoryItem& item);
    bool RemoveItem(int def_index);
    const std::vector<InventoryItem>& items() const { return items_; }
    bool auto_rotate() const { return auto_rotate_; }
    bool both() const { return both_; }

private:
    std::vector<InventoryItem> items_;
    bool auto_rotate_ = false;
    bool both_ = false;
};

} // namespace nl::features
