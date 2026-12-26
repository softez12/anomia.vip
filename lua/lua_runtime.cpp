#include "lua/lua_runtime.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"
#include "lua/lua_api.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace nl::lua {

LuaRuntime& LuaRuntime::Instance() {
    static LuaRuntime runtime;
    return runtime;
}

bool LuaRuntime::Init() {
    auto& cfg = Config::Instance();
    hot_reload_ = cfg.GetBool(cfg::keys::kLuaHotReload, false);
    output_ = cfg.GetBool(cfg::keys::kLuaOutput, false);
    allow_insecure_ = cfg.GetBool(cfg::keys::kLuaAllowInsecure, false);
    Api::Instance().RegisterAll();
    initialized_ = true;
    Log::Info("lua", "[lua] runtime initialized");
    return true;
}

void LuaRuntime::Shutdown() {
    scripts_.clear();
    initialized_ = false;
}

void LuaRuntime::Tick() {
    if (!initialized_) return;
    if (hot_reload_) {
        for (auto& script : scripts_) {
            if (!script.path.empty()) Reload(script.name);
        }
    }
}

bool LuaRuntime::LoadScript(const std::string& name, const std::string& source, const std::string& path) {
    for (auto& script : scripts_) {
        if (script.name == name) {
            script.source = source;
            script.path = path;
            script.loaded = true;
            return true;
        }
    }
    scripts_.push_back({name, source, path, true, true});
    return true;
}

bool LuaRuntime::LoadFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        Log::Error("lua error", "[lua error] cannot open %s", path.c_str());
        return false;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    return LoadScript(path, buffer.str(), path);
}

bool LuaRuntime::Reload(const std::string& name) {
    for (auto& script : scripts_) {
        if (script.name == name && !script.path.empty()) {
            return LoadFile(script.path);
        }
    }
    return false;
}

void LuaRuntime::Unload(const std::string& name) {
    scripts_.erase(std::remove_if(scripts_.begin(), scripts_.end(),
                                  [&name](const LuaScript& s) { return s.name == name; }),
                   scripts_.end());
}

void LuaRuntime::OnError(const std::string& script, const std::string& error) {
    Log::Error("lua error", "[lua error] %s: %s", script.c_str(), error.c_str());
}

} // namespace nl::lua
