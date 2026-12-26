#include "auth/update.hpp"
#include "auth/http.hpp"

namespace nl::auth {

Updater& Updater::Instance() {
    static Updater updater;
    return updater;
}

bool Updater::Check() {
    return false;
}

bool Updater::Download(const std::string& url, const std::string& path) {
    (void)url;
    (void)path;
    return false;
}

} // namespace nl::auth
