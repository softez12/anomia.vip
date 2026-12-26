#pragma once
#include <string>
#include <unordered_map>

namespace nl::lua {

struct HttpResponse {
    int status = 0;
    std::string body;
    std::unordered_map<std::string, std::string> headers;
    bool ok = false;
};

class Http {
public:
    static Http& Instance();
    void Register();
    HttpResponse Get(const std::string& url, const std::unordered_map<std::string, std::string>& headers = {}, int timeout_ms = 5000);
    HttpResponse Post(const std::string& url, const std::string& body, const std::unordered_map<std::string, std::string>& headers = {}, int timeout_ms = 5000);
    bool IsAllowed(const std::string& url) const;
    void SetAllowInsecure(bool allow) { allow_insecure_ = allow; }
    int pending() const { return pending_; }

private:
    bool allow_insecure_ = false;
    int pending_ = 0;
};

} // namespace nl::lua
