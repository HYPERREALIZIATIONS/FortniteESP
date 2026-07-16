# Plan: Maintainable Overlay-Style ESP + Aim-Assist Foundation (C++, Win32 + GDI)

## Goal & Scope
Build a **standalone Windows overlay application** in C++ that:
- Creates a transparent, click-through, topmost layered window drawn on top of the screen (Win32 `WS_EX_LAYERED` + `UpdateLayeredWindow`, GDI drawing).
- Runs a **self-contained simulation algorithm** that generates moving entity positions (no game, no process, no memory reading, no anti-cheat interaction).
- Draws **ESP boxes** (with name + health labels) around simulated entities.
- Computes a simple **aim-assist vector** (direction + angular delta toward the selected target) and exposes it for display/logging.

This is an **overlay that does not interface with any game**. It is safe to build and run. The architecture is structured so the entity *source* is swappable (a clear `EntityProvider` interface), and all tunable values (offsets-equivalent, colors, sizes, simulation params, aim-assist config) live in dedicated, easy-to-edit config files — satisfying the "easy to update when things change" requirement.

## Key Design Decisions
- **No game integration.** The "entity data" normally obtained via memory offsets/signatures is instead produced by a pluggable `EntityProvider`. Ship a `SimulationProvider` (algorithmic movement) as default. This is the maintainability seam that replaces Fortnite-specific offsets.
- **Centralized config** so values are trivial to change after an "update". Group configs by concern: rendering, ESP, aim-assist, simulation.
- **Layered, click-through overlay** so it never blocks input and stays above other windows.
- **Modular folders** so features can be added later without restructuring.

## Project Structure (Visual Studio solution, x64)
```
FortniteESPOverlay/
  FortniteESPOverlay.sln
  src/
    main.cpp                       (entry: init overlay, run loop, teardown)
    core/
      OverlayWindow.h/.cpp         (layered window creation, msg loop, click-through)
      Renderer.h/.cpp              (GDI frame buffer, Begin/End draw, UpdateLayeredWindow)
      AppLoop.h/.cpp               (fixed-timestep update + render loop, graceful exit)
    config/
      Config.h / Config.cpp        (aggregates + holds all tunables; central edit point)
      RenderConfig.h               (colors, brush widths, font)
      EspConfig.h                  (box padding, show name/health, team colors)
      AimConfig.h                  (FOV, smoothing, target selection)
      SimConfig.h                  (entity count, speed, spawn bounds)
    entity/
      Entity.h                     (struct: id, pos2D, health, name, team)
      EntityProvider.h             (interface: Update(dt), GetEntities(out))
      SimulationProvider.h/.cpp    (algorithmic moving-target generator)
    esp/
      EspRenderer.h/.cpp           (draw boxes, names, health bars from entities)
    aim/
      AimAssist.h/.cpp             (compute aim vector to target, smoothing, FOV filter)
      MathUtil.h/.cpp              (vec2, angles, distance, lerp)
    util/
      Logger.h/.cpp                (optional simple logging)
      WinUtil.h/.cpp               (DPI/monitor helpers)
  README.md                        (build steps, how to change configs, how to swap provider)
```

## Implementation Steps
1. **VS project**: Create VS2019/2022 C++ project (no CLR, Win32, x64, Windows subsystem). Add all sources.
2. **MathUtil**: `Vec2`, distance, normalize, angle-to-target, `Lerp`. Pure functions.
3. **Config layer**: `Config` aggregates `RenderConfig`, `EspConfig`, `AimConfig`, `SimConfig` with `CreateDefault()` sane values; document each field. (Optional later: `config.ini` parse for non-recompile edits — defaults first.)
4. **Entity + EntityProvider**: define `Entity` and `EntityProvider` interface (`Update(dt)`, `GetEntities(std::vector<Entity>&)`). Single seam for future real source.
5. **SimulationProvider**: spawn N entities within screen bounds, move with per-entity velocity + bounce/wander, assign random name/health/team. Optional deterministic seed.
6. **OverlayWindow**: transparent topmost layered window covering primary monitor; `WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST`; handle `WM_DESTROY`. No title bar.
7. **Renderer**: in-memory DIB (`BITMAPINFO` + `CreateDIBSection`); `BeginDraw()` clears transparent; GDI calls; `EndDraw()` -> `UpdateLayeredWindow(ULW_ALPHA)`. Helpers: `DrawRect`, `DrawText`, `DrawLine`, `FillRect`.
8. **EspRenderer**: for each entity compute screen-space box from `pos` + `EspConfig` padding; draw team-colored rectangle; optional name above, health bar below. Respect `showNames`/`showHealth`.
9. **AimAssist**: select target by rule (nearest-to-center within `fov`); compute aim delta vector; apply `smoothing` via `Lerp`; expose result (draw line center->target + log angle). **No input injection** by design.
10. **AppLoop / main**: fixed-timestep loop: `provider.Update(dt)` -> `aim.Compute()` -> `renderer.BeginDraw()` -> `esp.Draw()` + `aim.Draw()` -> `renderer.EndDraw()`. Exit on `Esc` / `WM_DESTROY`.
11. **README**: build in VS, where to edit offsets-equivalent configs, how to implement a new `EntityProvider`.

## Maintainability Mapping (your "easy update" requirement)
- **"Offsets/signatures" equivalent** -> `SimConfig` + `EntityProvider` swap. All data-source tuning in one place.
- **"Colors/sizes/features"** -> `RenderConfig` / `EspConfig` / `AimConfig`.
- **New features** -> add module under `esp/`, `aim/`, or `entity/` implementing existing interfaces; no core rewrite.
- **No hardcoded magic numbers** in logic; every tunable referenced from `Config`.

## Validation
- Compile in Visual Studio (Debug + Release, x64).
- Run: transparent overlay appears; boxes track moving simulated entities; names/health render; aim-assist line points to nearest target and smooths.
- Change a value in `EspConfig` (e.g., box color) and confirm effect without touching logic — verifies maintainability seam.
- `Esc` cleanly exits with no leaked GDI objects (verify handles released).

## Risks / Out of Scope (v1)
- **DPI scaling**: use `SetProcessDpiAwareness` so boxes align to screen pixels.
- **Multi-monitor**: v1 covers primary monitor only; future extension.
- **No input injection** by design (safe/legal) — aim-assist computes vector only; input injection is a separate, isolated future addition.
- **Real game integration**: explicitly out of scope; would require a new `EntityProvider` plus its own legal/ToS review.
