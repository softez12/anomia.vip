#include "lua/lua_db.hpp"
#include "core/log.hpp"
#include <cctype>

namespace nl::lua {

Db& Db::Instance() {
    static Db db;
    return db;
}

void Db::Register() {}

bool Db::Open(const std::string& script) {
    for (char c : script) {
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-')) {
            Log::Error("lua error", "db: names are letters, digits, _ and -");
            return false;
        }
    }
    return true;
}

bool Db::Set(const std::string& key, const std::string& value) {
    values_[key] = value;
    return true;
}

std::string Db::Get(const std::string& key, const std::string& fallback) {
    auto it = values_.find(key);
    return it == values_.end() ? fallback : it->second;
}

bool Db::Save() { return true; }
bool Db::Load() { return true; }

} // namespace nl::lua
