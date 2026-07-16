#pragma once

#include "aim/MathUtil.h"
#include <cstdint>

namespace esp {

// A tracked player/entity. In this overlay build the positions are produced by
// a data source (default: SimulationProvider). To track real players later,
// implement EntityProvider and populate these fields from your source.
struct Entity {
    uint64_t id = 0;          // stable unique id
    Vec2 screenPos = {};      // position in screen pixels (top-left origin)
    float health = 100.0f;    // 0..maxHealth
    float maxHealth = 100.0f;
    int team = 0;             // team id (for team-colored boxes)
    bool visible = true;      // whether the target is currently visible
    const char* name = "";    // display name (static string ok for sim)
    float distance = 0.0f;    // distance from local player (sim units / meters)

    float HealthFraction() const {
        if (maxHealth <= 0.0f) return 0.0f;
        float f = health / maxHealth;
        return f < 0.0f ? 0.0f : (f > 1.0f ? 1.0f : f);
    }
};

} // namespace esp
