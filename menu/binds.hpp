#pragma once
#include "core/types.hpp"
#include <string>
#include <vector>

namespace nl::menu {

struct Bind {
    std::string key;
    int keycode = 0;
    int mode = 0; // 0 hold, 1 toggle, 2 always
    bool active = false;
    bool toggled = false;
};

class Binds {
public:
    static Binds& Instance();
    void Update();
    bool Down(const std::string& key);
    bool Active(const std::string& key);
    void Set(const std::string& key, int keycode, int mode);
    void Clear();
    const std::vector<Bind>& binds() const { return binds_; }

private:
    std::vector<Bind> binds_;
};

} // namespace nl::menu
