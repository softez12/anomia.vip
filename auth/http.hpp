#pragma once
#include <string>
#include <unordered_map>

namespace nl::auth {

struct HttpResult {
    int status = 0;
    std::string body;
    bool ok = false;
};

class HttpClient {
public:
    static HttpClient& Instance();
    bool Init();
    HttpResult Get(const std::string& url, const std::unordered_map<std::string, std::string>& headers = {});
    HttpResult Post(const std::string& url, const std::string& body, const std::unordered_map<std::string, std::string>& headers = {});
    void Shutdown();

private:
    void* session_ = nullptr;
    void* connect_ = nullptr;
};

} // namespace nl::auth
