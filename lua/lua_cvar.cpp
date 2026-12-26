#include "lua/lua_cvar.hpp"
#include "core/convars.hpp"

namespace nl::lua {

CvarApi& CvarApi::Instance() {
    static CvarApi api;
    return api;
}

void CvarApi::Register() {}
bool CvarApi::GetBool(const std::string& name, bool fallback) { return ConVars::Instance().GetBool(name.c_str(), fallback); }
int CvarApi::GetInt(const std::string& name, int fallback) { return ConVars::Instance().GetInt(name.c_str(), fallback); }
float CvarApi::GetFloat(const std::string& name, float fallback) { return ConVars::Instance().GetFloat(name.c_str(), fallback); }
std::string CvarApi::GetString(const std::string& name, const std::string& fallback) { (void)name; return fallback; }
bool CvarApi::Set(const std::string& name, const std::string& value) { (void)name; (void)value; return true; }

} // namespace nl::lua
