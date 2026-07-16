# FortniteESPOverlay

A maintainable, standalone **Windows overlay** written in C++ (Win32 + GDI).

It creates a transparent, click-through, topmost window drawn on top of the
screen and renders an **ESP** (boxes, names, health bars) around all tracked
*players*. The players are produced by a **pluggable data source** — by default
a self-contained simulation algorithm (no game, no memory, no anti-cheat
interaction).

This is intentionally an overlay that does **not** interface with any game.
The architecture is structured so the entity source is swappable (`EntityProvider`)
and every tunable lives in a central `Config` layer — making it easy to update
values without touching logic.

> The aimbot module from the original design has been removed per request.
> The aim-assist math is therefore not included.

## Build (Visual Studio 2019 / 2022)
1. Open `FortniteESPOverlay.sln`.
2. Select configuration `Debug` or `Release` and platform `x64`.
3. Build (`Ctrl+Shift+B`).
4. Run (`F5`). A transparent overlay appears over the primary monitor.
5. Press `Esc` to exit cleanly.

## Project layout
```
src/
  main.cpp                 entry point
  core/                    OverlayWindow, Renderer, AppLoop
  config/                  central tunables (Render/Esp/Sim)
  entity/                  Entity, EntityProvider, SimulationProvider
  esp/                     EspRenderer (all players)
  aim/                     (removed; kept for future extensions)
  util/                    Logger, WinUtil
```

## How to update things later ("offsets / signatures" equivalent)
- All data-source tuning (entity count, speed, spawn bounds) -> `config/SimConfig.h`.
- All visual tuning (colors, box size, show name/health) -> `config/EspConfig.h` and `config/RenderConfig.h`.
- To feed a *real* source later, implement `entity/EntityProvider.h` (e.g. a
  `MyRealProvider`) and swap it in `main.cpp`. No core rewrite required.

## Notes / scope
- Covers the **primary monitor** only (multi-monitor is a future extension).
- Uses `SetProcessDpiAwareness` so boxes align to screen pixels.
- No input injection; rendering only.
