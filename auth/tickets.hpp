#pragma once
#include <string>

namespace nl::auth {

class Tickets {
public:
    static Tickets& Instance();
    std::string TicketsUrl() const { return "https://neverlose.cc/tickets/"; }
    std::string TermsUrl() const { return "https://neverlose.cc/help/terms/"; }
    std::string LuaDocsUrl() const { return "https://lua.neverlose.cc"; }
    std::string LuaApiRepo() const { return "https://github.com/PbLJk/neverlose-lua-api"; }
    std::string YougameUrl() const { return "https://yougame.biz/threads/396526/"; }
    bool Open(const std::string& url);
};

} // namespace nl::auth
