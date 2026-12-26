#pragma once
#include <cstdint>

namespace nl::protection {

class AntiDebug {
public:
    static AntiDebug& Instance();
    bool Init();
    bool Detected();
    bool IsDebuggerPresent();
    bool CheckRemoteDebugger();
    bool CheckHardwareBreakpoints();
    bool CheckTiming();
    bool CheckNtQuery();
    bool CheckParentProcess();

private:
    bool detected_ = false;
};

} // namespace nl::protection
