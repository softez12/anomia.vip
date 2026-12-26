#pragma once
#include <string>
#include <unordered_map>

namespace nl::menu {

class Localization {
public:
    static Localization& Instance();
    bool Init();
    const std::string& Get(const std::string& key) const;
    void Set(const std::string& key, const std::string& value);
    void SetLanguage(const std::string& language);
    const std::string& language() const { return language_; }

private:
    std::unordered_map<std::string, std::string> strings_;
    std::string language_ = "en";
};

} // namespace nl::menu
