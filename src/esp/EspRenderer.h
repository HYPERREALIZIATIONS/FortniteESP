#pragma once

#include "core/Renderer.h"
#include "entity/Entity.h"
#include <vector>

namespace esp {

// Draws ESP for ALL tracked players: boxes, names, health bars.
class EspRenderer {
public:
    // Render every entity in 'entities' using the configured style.
    void Draw(Renderer& r, const std::vector<Entity>& entities) const;

private:
    uint32_t TeamColor(const Entity& e) const;
    float DistanceScale(float distance) const;
};

} // namespace esp
