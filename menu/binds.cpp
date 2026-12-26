#include "menu/binds.hpp"
#include <windows.h>

namespace nl::menu {

Binds& Binds::Instance() {
    static Binds binds;
    return binds;
}

void Binds::Update() {
    for (auto& bind : binds_) {
        const bool down = bind.keycode > 0 && (GetAsyncKeyState(bind.keycode) & 0x8000) != 0;
        if (bind.mode == 0) {
            bind.active = down;
        } else if (bind.mode == 1) {
            if (down && !bind.active) bind.toggled = !bind.toggled;
            bind.active = bind.toggled;
        } else {
            bind.active = true;
        }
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

void Binds::Set(const std::string& key, int keycode, int mode) {
    for (auto& bind : binds_) {
        if (bind.key == key) {
            bind.keycode = keycode;
            bind.mode = mode;
            return;
        }
    }
    binds_.push_back({key, keycode, mode, false, false});
}

void Binds::Clear() {
    binds_.clear();
}

} // namespace nl::menu
