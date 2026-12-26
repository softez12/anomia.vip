#include "protection/wingless_helper.hpp"
#include "core/log.hpp"

namespace nl::protection {

WinglessHelper& WinglessHelper::Instance() {
    static WinglessHelper helper;
    return helper;
}

bool WinglessHelper::Init() {
    Log::Info("ghfix", "[ghfix] %s", Version());
    return true;
}

bool WinglessHelper::LateCommand(const std::string& command) {
    (void)command;
    return true;
}

bool WinglessHelper::AtomicMovement() { return true; }
bool WinglessHelper::SortedJump() { return true; }
bool WinglessHelper::NativeApiV2() { return true; }

} // namespace nl::protection
