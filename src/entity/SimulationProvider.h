#pragma once

#include "EntityProvider.h"

namespace esp {

// Self-contained algorithmic player generator. Produces moving, bouncing
// entities within the viewport. No external process, no memory reading.
class SimulationProvider : public EntityProvider {
public:
    void Update(float dt) override;
    void GetEntities(std::vector<Entity>& out) override;
    void OnViewport(int width, int height) override;

private:
    struct SimEntity {
        uint64_t id = 0;
        Vec2 pos = {};
        Vec2 vel = {};
        float health = 100.0f;
        int team = 0;
        const char* name = nullptr;
    };

    int viewportW_ = 1920;
    int viewportH_ = 1080;
    uint64_t nextId_ = 1;
    Vec2 localPos_ = {};   // simulated "you"
    std::vector<SimEntity> entities_;
};

} // namespace esp
