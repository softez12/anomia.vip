#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "menu/binds.hpp"
#include "config/config.hpp"

namespace nl::menu {

Binds& Binds::Instance() {
    static Binds binds;
    return binds;
}

void Binds::Update() {
    for (auto& bind : binds_) {
        const bool down = bind.keycode > 0 && (GetAsyncKeyState(bind.keycode) & 0x8000) != 0;
        if (bind.mode == 2) {
            bind.active = true; // always-on: key is just a label in the UI
        } else if (bind.mode == 1) {
            if (down && !bind.prev_down) bind.toggled = !bind.toggled;
            bind.active = bind.toggled;
        } else {
            bind.active = down;
        }
        bind.prev_down = down;
    }
}

bool Binds::Down(const std::string& key) {
    for (const auto& bind : binds_) {
        if (bind.key == key) return bind.active;
    }
    return false;
}

bool Binds::Active(const std::string& key) {
    return Down(key);
}

bool Binds::IsBound(const std::string& key) const {
    for (const auto& bind : binds_) {
        if (bind.key == key) return bind.keycode > 0 || bind.mode == 2;
    }
    return false;
}

bool Binds::GateActive(const std::string& feature_key) const {
    for (const auto& bind : binds_) {
        if (bind.key == feature_key) {
            if (bind.keycode <= 0 && bind.mode != 2) return true; // no key assigned -> ungated
            return bind.active;
        }
    }
    return true; // no bind registered -> feature behaves as before
}

void Binds::Set(const std::string& key, int keycode, int mode) {
    for (auto& bind : binds_) {
        if (bind.key == key) {
            bind.keycode = keycode;
            bind.mode = mode;
            bind.prev_down = false;
            return;
        }
    }
    binds_.push_back({key, keycode, mode, false, false, false});
}

void Binds::Remove(const std::string& key) {
    for (auto it = binds_.begin(); it != binds_.end(); ++it) {
        if (it->key == key) {
            binds_.erase(it);
            return;
        }
    }
}

void Binds::Clear() {
    binds_.clear();
}

void Binds::SyncFromConfig() {
    // Every "<feature>_bind" Keybind entry in the config becomes a live bind.
    const auto values = Config::Instance().values(); // copy: Set() touches binds_, not config
    for (const auto& [config_key, value] : values) {
        if (value.type != ConfigValue::Type::Keybind) continue;
        static const std::string kSuffix = "_bind";
        if (config_key.size() <= kSuffix.size() ||
            config_key.compare(config_key.size() - kSuffix.size(), kSuffix.size(), kSuffix) != 0) {
            continue;
        }
        const std::string feature = config_key.substr(0, config_key.size() - kSuffix.size());
        Set(feature, value.keybind.key, value.keybind.mode);
    }
}

} // namespace nl::menu
