#pragma once
#include <string>

namespace nl::protection {

class WinglessHelper {
public:
    static WinglessHelper& Instance();
    bool Init();
    const char* Version() const { return "Wingless Helper late-command API v2"; }
    const char* Description() const {
        return "Wingless Helper: late Lua, atomic movement, sorted jump, native API v2";
    }
    bool LateCommand(const std::string& command);
    bool AtomicMovement();
    bool SortedJump();
    bool NativeApiV2();
    const char* MovementServicesClass() const { return "CPlayer_MovementServices"; }
    const char* LastMovementImpulses() const { return "m_vecLastMovementImpulses"; }
    const char* QuantizeMovementInput() const { return "sv_quantize_movement_input"; }
    const char* SubtickMovementViewAngles() const { return "sv_subtick_movement_view_angles"; }
};

} // namespace nl::protection
