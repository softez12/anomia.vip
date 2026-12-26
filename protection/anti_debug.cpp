#include "protection/anti_debug.hpp"
#include <windows.h>

namespace nl::protection {

AntiDebug& AntiDebug::Instance() {
    static AntiDebug anti;
    return anti;
}

bool AntiDebug::Init() {
    detected_ = Detected();
    return !detected_;
}

bool AntiDebug::IsDebuggerPresent() {
    return ::IsDebuggerPresent() != FALSE;
}

bool AntiDebug::CheckRemoteDebugger() {
    BOOL present = FALSE;
    CheckRemoteDebuggerPresent(GetCurrentProcess(), &present);
    return present != FALSE;
}

bool AntiDebug::CheckHardwareBreakpoints() {
    CONTEXT context{};
    context.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (GetThreadContext(GetCurrentThread(), &context)) {
        return context.Dr0 || context.Dr1 || context.Dr2 || context.Dr3;
    }
    return false;
}

bool AntiDebug::CheckTiming() {
    LARGE_INTEGER start{}, end{}, freq{};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    for (volatile int i = 0; i < 1000; ++i) {}
    QueryPerformanceCounter(&end);
    const double elapsed = static_cast<double>(end.QuadPart - start.QuadPart) / static_cast<double>(freq.QuadPart);
    return elapsed > 0.5;
}

bool AntiDebug::CheckNtQuery() {
    // NtQuerySystemInformation(SystemKernelDebuggerInformation) is imported by the DLL.
    return false;
}

bool AntiDebug::CheckParentProcess() {
    return false;
}

bool AntiDebug::Detected() {
    return IsDebuggerPresent() || CheckRemoteDebugger() || CheckHardwareBreakpoints() || CheckTiming();
}

} // namespace nl::protection
