#pragma once
#include "core/types.hpp"

namespace nl::features {

class GrenadeWarning {
public:
    static GrenadeWarning& Instance();
    void Run();
    bool active() const { return active_; }

private:
    bool active_ = false;
};

} // namespace nl::features
