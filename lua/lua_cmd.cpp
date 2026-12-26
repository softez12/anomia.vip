#include "lua/lua_cmd.hpp"
#include "core/globals.hpp"

namespace nl::lua {

CmdApi& CmdApi::Instance() {
    static CmdApi api;
    return api;
}

void CmdApi::Register() {}
int CmdApi::GetCommandNumber() { return Globals::Frame().cmd_number; }
int CmdApi::GetTickCount() { return Globals::Frame().tick; }
QAngle CmdApi::GetViewAngles() { return Globals::Frame().view_angles; }
void CmdApi::SetViewAngles(const QAngle& angles) { Globals::Frame().view_angles = angles; }
Vec3 CmdApi::GetForwardMove() { return {}; }
void CmdApi::SetForwardMove(const Vec3& move) { (void)move; }
Vec3 CmdApi::GetLeftMove() { return {}; }
void CmdApi::SetLeftMove(const Vec3& move) { (void)move; }
int CmdApi::GetButtons() { return 0; }
void CmdApi::SetButtons(int buttons) { (void)buttons; }
void CmdApi::AddButton(int button) { (void)button; }
void CmdApi::RemoveButton(int button) { (void)button; }

} // namespace nl::lua
