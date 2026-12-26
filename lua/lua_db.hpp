#pragma once
#include <string>
#include <unordered_map>

namespace nl::lua {

class Db {
public:
    static Db& Instance();
    void Register();
    bool Open(const std::string& script);
    bool Set(const std::string& key, const std::string& value);
    std::string Get(const std::string& key, const std::string& fallback = {});
    bool Save();
    bool Load();
    void SetDirectory(const std::string& directory) { directory_ = directory; }
    const std::string& directory() const { return directory_; }

private:
    std::string directory_ = "C:\\wingless\\scripts\\data";
    std::unordered_map<std::string, std::string> values_;
};

} // namespace nl::lua
