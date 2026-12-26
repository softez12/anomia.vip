#include "auth/steam.hpp"
#include "core/module.hpp"

namespace nl::auth {

Steam& Steam::Instance() {
    static Steam steam;
    return steam;
}

bool Steam::Init() {
    // steam_api64.dll exports used: SteamAPI_SteamUser_v023, SteamAPI_SteamFriends_v018,
    // SteamAPI_SteamUtils_v010, SteamAPI_ISteamUser_GetSteamID,
    // SteamAPI_ISteamFriends_GetMediumFriendAvatar, SteamAPI_ISteamUtils_GetImageRGBA.
    return nl::FindModule("steam_api64.dll").valid();
}

uint64_t Steam::SteamId() { return 0; }
std::string Steam::PersonaName() { return {}; }
SteamAvatar Steam::Avatar(int size) { (void)size; return {}; }
bool Steam::RequestAvatar(uint64_t steam_id) { (void)steam_id; return true; }

} // namespace nl::auth
