#include "misc/vote_reveal.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"

namespace nl::features {

VoteReveal& VoteReveal::Instance() {
    static VoteReveal reveal;
    return reveal;
}

void VoteReveal::Run() {
    active_ = Config::Instance().GetBool(cfg::keys::kMiscVoteReveal, false);
}

} // namespace nl::features
