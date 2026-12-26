#include "menu/localization.hpp"
#include "core/log.hpp"

namespace nl::menu {

Localization& Localization::Instance() {
    static Localization localization;
    return localization;
}

bool Localization::Init() {
    // Strings are loaded from localize.dll / the embedded language table.
    return true;
}

const std::string& Localization::Get(const std::string& key) const {
    static const std::string empty;
    auto it = strings_.find(key);
    return it == strings_.end() ? empty : it->second;
}

void Localization::Set(const std::string& key, const std::string& value) {
    strings_[key] = value;
}

void Localization::SetLanguage(const std::string& language) {
    language_ = language;
}

} // namespace nl::menu
