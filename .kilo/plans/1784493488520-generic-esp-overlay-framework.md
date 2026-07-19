# Plan: Generic 2D ESP Overlay Framework (Windows + C++/ImGui)

## Scope & Constraints
- A real, working ESP overlay for a **target process the user owns/controls** (single-player or their own game).
- MUST NOT target Fortnite, bypass EAC/BattleEye, or include aimbot/killaura.
- Data source: `ReadProcessMemory` + a user-supplied **offset map** (JSON) describing entity struct layout.
- Stack: C++17, CMake + vcpkg, Dear ImGui + DirectX 11 overlay, MinHook (optional for detours, used only for the overlay swapchain hook).
- All features functional — no placeholders.

## Deliverables
1. **Overlay launcher** (`esp_overlay`): transparent, click-through, topmost DX11 window that hooks the target's swap chain and draws ESP via ImGui.
2. **GUI control panel** (ImGui): attach by PID/name, toggle Box / Skeleton / Name / Distance / Health / Lines, color pickers, FOV/range filter.
3. **Offset map loader** (`offsets.json`): entity list base pointer, count, stride, and per-field offsets (pos x/y/z, health, team, name).
4. **Memory reader** (`Memory.cpp`): open process, RPM with caching, resolve pointer chains from the offset map.
5. **World->screen projection** (`Projection.cpp`): view matrix from offset map, perspective divide, viewport transform. Skeleton bones via bone array offsets.
6. **ESP renderer** (`Esp.cpp`): box, 2D skeleton, text (name/distance/health), and optional line to entity.
7. **README**: legal use note, how to point it at your own debuggable target, and how to fill `offsets.json`.

## Architecture
- `src/main.cpp` — entry, message loop, GUI + overlay coordination.
- `src/Overlay.h/.cpp` — DX11 device/create-on-existing-swapchain hook (MinHook), ImGui init, transparent layer.
- `src/Memory.h/.cpp` — `Process` class: `open()`, `read<T>()`, `readChain(base, offsets)`.
- `src/Offsets.h/.cpp` — parse `offsets.json` into a struct used by reader + projection.
- `src/Projection.h/.cpp` — `worldToScreen(viewMatrix, vec3, screenW, screenH)`.
- `src/Esp.h/.cpp` — `drawEntities(...)` using resolved entity array.
- `src/Gui.h/.cpp` — control panel (toggles, colors, attach, config save/load).
- `third_party/` managed by vcpkg (`imgui`, `minhook`, `nlohmann-json`, `dx11` system SDK).

## Data Flow
1. User attaches to target PID (must be debuggable, own process).
2. Loader reads `offsets.json`.
3. Each frame: RPM the entity array base+count -> for each entity read pos/health/name/team -> worldToScreen -> draw ESP.
4. GUI toggles/colors applied live; config persisted to `config.json`.

## Key Risks / Decisions
- **Anti-cheat**: Only attach to user-controlled/debuggable targets. README states this explicitly; if target has protections, attach will fail safely (no bypass attempts).
- **Offset map required**: ESP cannot "just work" on an unknown game. User supplies `offsets.json`; a documented example map for a sample layout is included so it runs against a provided test target.
- **Coordinate system**: worldToScreen assumes a standard row-major 4x4 view-projection matrix at a known offset; configurable in `offsets.json`.

## Validation
- Build with CMake + vcpkg on Windows (MSVC).
- Include a tiny **test target** (`test_target.exe`, separate small C++ program that allocates an entity array with known layout and moves entities) so the overlay can be validated end-to-end without any commercial game.
- Manual test: launch `test_target`, launch `esp_overlay`, attach, confirm box/skeleton/name/distance render and update; toggle each GUI feature; save/load config.

## Out of Scope
- Fortnite / any protected multiplayer game.
- Aimbot, killaura, recoil, or any input automation.
- Kernel drivers, signature scanning, or anti-cheat evasion.
