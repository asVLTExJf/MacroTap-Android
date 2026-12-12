#include "XDBotBridge.hpp"

namespace XDBotBridge {
    bool isAvailable() {
        // TODO: resolve an official/exported xdBot API or obtain source-level
        // integration from the xdBot author. Do NOT call private C++ symbols
        // by hard-coded offsets: ASLR, compiler, and updates make that unsafe.
        return false;
    }

    bool selectMacro(std::string const&) {
        return false;
    }

    bool togglePlayback() {
        return false;
    }
}
