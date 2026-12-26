#pragma once
#include "core/types.hpp"

namespace nl::features {

class Manual {
public:
    static Manual& Instance();
    void OnKey(int key, bool down);
    int side() const { return side_; }
    bool active() const { return side_ != 0; }
    float Apply(float yaw) const;

private:
    int side_ = 0;
};

} // namespace nl::features
