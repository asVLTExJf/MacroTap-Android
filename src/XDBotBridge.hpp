#pragma once
#include <string>

// Integration boundary for xdBot 2.7.7. The public package does not expose
// a stable playback API, so this bridge intentionally fails closed until an
// ABI-safe method is confirmed for the exact installed Android build.
namespace XDBotBridge {
    bool isAvailable();
    bool selectMacro(std::string const& absolutePath);
    bool togglePlayback();
}
