#include "core/globals.hpp"

namespace nl {

FrameData& Globals::Frame() {
    static FrameData frame;
    return frame;
}

bool& Globals::Shutdown() {
    static bool shutdown = false;
    return shutdown;
}

} // namespace nl
