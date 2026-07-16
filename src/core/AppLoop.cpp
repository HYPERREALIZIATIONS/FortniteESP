#include "AppLoop.h"
#include "config/Config.h"
#include "util/Logger.h"
#include <windows.h>

namespace esp {

AppLoop::AppLoop(EntityProvider* provider, OverlayWindow* window, Renderer* renderer)
    : provider_(provider), window_(window), renderer_(renderer) {}

AppLoop::~AppLoop() = default;

void AppLoop::Tick(float dt) {
    provider_->Update(dt);

    renderer_->BeginDraw();
    provider_->GetEntities(entities_);
    esp_.Draw(*renderer_, entities_); // ESP for ALL players
    renderer_->EndDraw();
}

int AppLoop::Run() {
    if (!provider_ || !window_ || !renderer_) {
        Logger::Error("AppLoop: null dependency");
        return 1;
    }

    lastTimeMs_ = GetTickCount64();
    Logger::Info("AppLoop started (tracking %d players)", Config::Get().sim.entityCount);

    while (!window_->IsStopRequested()) {
        // Pump Windows messages (handles Esc / WM_DESTROY / quit).
        window_->PumpMessages();
        if (window_->IsStopRequested()) break;

        uint64_t now = GetTickCount64();
        float frameTime = static_cast<float>(now - lastTimeMs_) / 1000.0f;
        lastTimeMs_ = now;
        if (frameTime > 0.25f) frameTime = 0.25f; // clamp after stalls

        accumulator_ += frameTime;
        while (accumulator_ >= fixedStep_) {
            Tick(fixedStep_);
            accumulator_ -= fixedStep_;
        }

        // Throttle to ~target FPS to avoid needless redraws.
        Sleep(1);
    }

    Logger::Info("AppLoop stopped");
    return 0;
}

} // namespace esp
