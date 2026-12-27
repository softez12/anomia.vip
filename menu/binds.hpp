#pragma once
#include "core/types.hpp"
#include <string>
#include <vector>

namespace nl::menu {

struct Bind {
    std::string key;      // feature config key this bind belongs to
    int keycode = 0;      // Win32 virtual-key code, 0 = unassigned
    int mode = 0;         // 0 hold, 1 toggle, 2 always
    bool active = false;  // effective state after mode processing
    bool toggled = false; // latch for toggle mode
    bool prev_down = false;
};

class Binds {
public:
    static Binds& Instance();
    void Update();
    bool Down(const std::string& key);          // effective (post-mode) state
    bool Active(const std::string& key);        // alias of Down()
    bool IsBound(const std::string& key) const;
    bool GateActive(const std::string& feature_key) const;
    void Set(const std::string& key, int keycode, int mode);
    void Remove(const std::string& key);
    void Clear();
    void SyncFromConfig();
    const std::vector<Bind>& binds() const { return binds_; }

private:
    std::vector<Bind> binds_;
};

} // namespace nl::menu
