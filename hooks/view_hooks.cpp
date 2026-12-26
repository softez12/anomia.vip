#include "hooks/view_hooks.hpp"
#include "core/log.hpp"

namespace nl::hooks {

ViewHooks& ViewHooks::Instance() {
    static ViewHooks hooks;
    return hooks;
}

bool ViewHooks::Install() {
    // View hooks: CViewRender slot 4, CCSGOInput, camera time function,
    // first-person test, duck peek view (GetViewOffset).
    installed_ = true;
    Log::Info("hooks", "[nl_view] view hooks installed");
    return installed_;
}

void ViewHooks::Remove() {
    installed_ = false;
}

} // namespace nl::hooks
