#pragma once
#include "core/types.hpp"
#include "sdk/entity.hpp"
#include <vector>

namespace nl::features {

enum class ResolverMode { None, Static, Jitter, Spin, Adaptive };

struct ResolverResult {
    float yaw = 0.f;
    float pitch = 0.f;
    ResolverMode mode = ResolverMode::None;
    bool overridden = false;
};

class Resolver {
public:
    static Resolver& Instance();
    ResolverResult Resolve(const sdk::Entity& target, float base_yaw);
    void Override(int target_index, float yaw);
    void ClearOverride(int target_index);
    bool HasOverride(int target_index) const;

private:
    struct OverrideEntry {
        int index = -1;
        float yaw = 0.f;
        bool active = false;
    };
    std::vector<OverrideEntry> overrides_;
};

} // namespace nl::features
