#include "auth/http.hpp"
#include "core/log.hpp"
#include <windows.h>
#include <winhttp.h>

namespace nl::auth {

HttpClient& HttpClient::Instance() {
    static HttpClient client;
    return client;
}

bool HttpClient::Init() {
    session_ = WinHttpOpen(L"neverlose/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                           WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session_) {
        Log::Error("error", "http | WinHttpOpen failed");
        return false;
    }
    return true;
}

HttpResult HttpClient::Get(const std::string& url, const std::unordered_map<std::string, std::string>& headers) {
    (void)headers;
    HttpResult result;
    if (!session_) return result;
    std::wstring wurl(url.begin(), url.end());
    URL_COMPONENTS components{};
    components.dwStructSize = sizeof(components);
    wchar_t host[256]{};
    wchar_t path[1024]{};
    components.lpszHostName = host;
    components.dwHostNameLength = 256;
    components.lpszUrlPath = path;
    components.dwUrlPathLength = 1024;
    if (!WinHttpCrackUrl(wurl.c_str(), 0, 0, &components)) return result;
    void* connect = WinHttpConnect(session_, host, components.nPort, 0);
    if (!connect) return result;
    void* request = WinHttpOpenRequest(connect, L"GET", path, nullptr, WINHTTP_NO_REFERER,
                                       WINHTTP_DEFAULT_ACCEPT_TYPES,
                                       components.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (!request) {
        WinHttpCloseHandle(connect);
        return result;
    }
    if (WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(request, nullptr)) {
        DWORD status = 0;
        DWORD size = sizeof(status);
        WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX);
        result.status = static_cast<int>(status);
        result.ok = status >= 200 && status < 300;
        DWORD available = 0;
        while (WinHttpQueryDataAvailable(request, &available) && available > 0) {
            std::string chunk(available, '\0');
            DWORD read = 0;
            WinHttpReadData(request, chunk.data(), available, &read);
            result.body.append(chunk.data(), read);
        }
    }
    WinHttpCloseHandle(request);
    WinHttpCloseHandle(connect);
    return result;
}

HttpResult HttpClient::Post(const std::string& url, const std::string& body, const std::unordered_map<std::string, std::string>& headers) {
    (void)url;
    (void)body;
    (void)headers;
    return {};
}

void HttpClient::Shutdown() {
    if (session_) {
        WinHttpCloseHandle(session_);
        session_ = nullptr;
    }
}

} // namespace nl::auth
