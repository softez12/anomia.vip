#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nl::auth {

struct SteamAvatar {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> rgba;
};

class Steam {
public:
    static Steam& Instance();
    bool Init();
    uint64_t SteamId();
    std::string PersonaName();
    SteamAvatar Avatar(int size = 64);
    bool RequestAvatar(uint64_t steam_id);
};

} // namespace nl::auth
