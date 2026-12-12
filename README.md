# MacroTap — Geode Android project

Target: Geometry Dash 2.2081, Geode SDK version from `mod.json`, Android ARM64.

## GitHub Actions build

The project includes `.github/workflows/build.yml`.

1. Create a GitHub repository and upload the contents of this folder (the `CMakeLists.txt`, `mod.json`, `src/`, and `.github/` must be at the repository root).
2. Push to `main`/`master`, open a pull request, or run **Actions → Build MacroTap (Android) → Run workflow**.
3. Open the completed workflow run and download the `MacroTap-Android64` artifact. It contains the `.geode` package if compilation succeeds.

The workflow uses the official `geode-sdk/build-geode-mod` action and the SDK version declared in `mod.json`. The build has not been run in this environment because the Geode SDK/Android build toolchain is not installed here.

## Current implementation status

Included in this source tree:
- Pause-layer entry button and MacroTap popup scaffold.
- Configurable macro directory and selected-macro settings.
- In-level transparent touch-target scaffold.
- Android ARM64 GitHub Actions build workflow.

**Not yet implemented:** the actual xdBot macro file picker, draggable/resizable position editor, and playback integration. `XDBotBridge.cpp` intentionally returns unavailable. The xdBot package contains Android binaries but no supported public C++ API; calling a private method by a hard-coded offset is not a safe integration. Therefore this project must not be described as a completed macro-toggle mod yet.

## xdBot integration

The inspected xdBot package metadata declares `{gd_dir}/macros` as the default `macros_folder`. The bridge remains isolated in `src/XDBotBridge.*` so it can be implemented once a supported API or compatible source is available.
