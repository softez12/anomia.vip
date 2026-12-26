#include "auth/tickets.hpp"
#include <windows.h>
#include <shellapi.h>

namespace nl::auth {

Tickets& Tickets::Instance() {
    static Tickets tickets;
    return tickets;
}

bool Tickets::Open(const std::string& url) {
    return reinterpret_cast<intptr_t>(ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) > 32;
}

} // namespace nl::auth
