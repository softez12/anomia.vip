#pragma once
#include "core/hooks.hpp"
#include "core/types.hpp"
#include "sdk/usercmd.hpp"
#include <memory>

namespace nl::hooks {

class CreateMoveHook {
public:
    static constexpr size_t kCreateMoveIndex = 5; // CCSGOInput vfunc index

    static CreateMoveHook& Instance();
    bool Install();
    void Remove();
    void OnCreateMove(sdk::CUserCmd* cmd);
    bool installed() const { return installed_; }
    void SanitizeVec(Vec3& v, float max_abs);

private:
    bool installed_ = false;
    std::unique_ptr<Hook> hook_;
};

} // namespace nl::hooks
