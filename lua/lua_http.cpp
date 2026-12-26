#include "lua/lua_http.hpp"
#include "core/log.hpp"

namespace nl::lua {

Http& Http::Instance() {
    static Http http;
    return http;
}

void Http::Register() {}

bool Http::IsAllowed(const std::string& url) const {
    if (url.rfind("http://", 0) != 0 && url.rfind("https://", 0) != 0) {
        Log::Error("lua error", "bad url (http:// or https:// only)");
        return false;
    }
    if (url.rfind("http://", 0) == 0 && !allow_insecure_) {
        Log::Error("lua error", "%s needs \"allow insecure\" (lua page) and a script opt-in", url.c_str());
        return false;
    }
    return true;
}

HttpResponse Http::Get(const std::string& url, const std::unordered_map<std::string, std::string>& headers, int timeout_ms) {
    (void)headers;
    (void)timeout_ms;
    HttpResponse response;
    if (!IsAllowed(url)) return response;
    if (pending_ >= 8) {
        Log::Error("lua error", "too many requests running");
        return response;
    }
    ++pending_;
    --pending_;
    return response;
}

HttpResponse Http::Post(const std::string& url, const std::string& body, const std::unordered_map<std::string, std::string>& headers, int timeout_ms) {
    (void)body;
    return Get(url, headers, timeout_ms);
}

} // namespace nl::lua
