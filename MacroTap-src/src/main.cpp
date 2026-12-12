#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("MacroTap loaded. xdBot playback bridge must be implemented for this exact build.");
}
