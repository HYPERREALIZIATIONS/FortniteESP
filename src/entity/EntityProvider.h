#pragma once

#include "Entity.h"
#include <vector>

namespace esp {

// The single seam between the overlay and where entity data comes from.
// Implement this to supply players from any source (simulation, shared memory,
// a real game data feed, etc.) without touching ESP or rendering code.
class EntityProvider {
public:
    virtual ~EntityProvider() = default;

    // Advance the simulation/feed by dt seconds.
    virtual void Update(float dt) = 0;

    // Fill 'out' with the current set of tracked entities (all players).
    virtual void GetEntities(std::vector<Entity>& out) = 0;

    // Called once with the overlay bounds (screen pixels). Implementations may
    // use this to seed spawn bounds or clamp positions.
    virtual void OnViewport(int width, int height) = 0;
};

} // namespace esp
