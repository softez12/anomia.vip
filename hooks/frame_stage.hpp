#pragma once

namespace nl::hooks {

class FrameStageHook {
public:
    static FrameStageHook& Instance();
    bool Install();
    void Remove();
    void OnFrameStage(int stage);
    bool installed() const { return installed_; }

private:
    bool installed_ = false;
};

} // namespace nl::hooks
