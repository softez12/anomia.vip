#pragma once
#include <string>

namespace nl::auth {

struct UpdateInfo {
    std::string version;
    std::string url;
    bool available = false;
};

class Updater {
public:
    static Updater& Instance();
    bool Check();
    bool Download(const std::string& url, const std::string& path);
    const UpdateInfo& info() const { return info_; }

private:
    UpdateInfo info_;
};

} // namespace nl::auth
