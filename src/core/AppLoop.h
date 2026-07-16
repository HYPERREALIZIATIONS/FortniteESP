#pragma once

#include "core/OverlayWindow.h"
#include "core/Renderer.h"
#include "entity/EntityProvider.h"
#include "esp/EspRenderer.h"
#include <vector>

namespace esp {

// Fixed-timestep update + render loop. Owns the provider (data source) and the
// ESP renderer. The loop is decoupled from Windows message pumping so the same
// structure works regardless of where entity data comes from.
class AppLoop {
public:
    AppLoop(EntityProvider* provider, OverlayWindow* window, Renderer* renderer);
    ~AppLoop();

    // Set the fixed simulation step (seconds). Default 1/60.
    void SetFixedStep(float step) { fixedStep_ = step; }

    // Run until the window requests stop. Returns exit code.
    int Run();

private:
    void Tick(float dt);

    EntityProvider* provider_ = nullptr;
    OverlayWindow* window_ = nullptr;
    Renderer* renderer_ = nullptr;
    EspRenderer esp_;
    std::vector<Entity> entities_;
    float fixedStep_ = 1.0f / 60.0f;
    float accumulator_ = 0.0f;
    uint64_t lastTimeMs_ = 0;
};

} // namespace esp
