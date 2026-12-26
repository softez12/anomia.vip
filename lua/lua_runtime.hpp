#pragma once
#include <string>
#include <vector>

namespace nl::lua {

struct LuaScript {
    std::string name;
    std::string source;
    std::string path;
    bool loaded = false;
    bool enabled = true;
};

class LuaRuntime {
public:
    static LuaRuntime& Instance();
    bool Init();
    void Shutdown();
    void Tick();
    bool LoadScript(const std::string& name, const std::string& source, const std::string& path = {});
    bool LoadFile(const std::string& path);
    bool Reload(const std::string& name);
    void Unload(const std::string& name);
    void SetHotReload(bool enabled) { hot_reload_ = enabled; }
    void SetOutput(bool enabled) { output_ = enabled; }
    void SetAllowInsecure(bool enabled) { allow_insecure_ = enabled; }
    bool allow_insecure() const { return allow_insecure_; }
    bool hot_reload() const { return hot_reload_; }
    bool output() const { return output_; }
    const std::vector<LuaScript>& scripts() const { return scripts_; }
    void OnError(const std::string& script, const std::string& error);

private:
    std::vector<LuaScript> scripts_;
    bool initialized_ = false;
    bool hot_reload_ = false;
    bool output_ = false;
    bool allow_insecure_ = false;
};

} // namespace nl::lua
