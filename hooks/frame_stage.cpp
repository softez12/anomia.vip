#include "hooks/frame_stage.hpp"
#include "core/globals.hpp"
#include "core/log.hpp"
#include "visuals/visuals.hpp"

namespace nl::hooks {

FrameStageHook& FrameStageHook::Instance() {
    static FrameStageHook hook;
    return hook;
}

bool FrameStageHook::Install() {
    installed_ = true;
    Log::Info("hooks", "[hooks] FrameStageNotify installed");
    return installed_;
}

void FrameStageHook::Remove() {
    installed_ = false;
}

void FrameStageHook::OnFrameStage(int stage) {
    features::Visuals::Instance().OnFrameStage(stage);
}

} // namespace nl::hooks
