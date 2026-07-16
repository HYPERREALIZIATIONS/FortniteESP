#pragma once

namespace esp {

// Simulation data-source tunables. This is the "offsets/signatures" equivalent:
// everything that controls how players are produced lives here.
struct SimConfig {
    int entityCount = 12;     // number of players to simulate
    int teamCount = 2;        // number of teams (for coloring)
    float minSpeed = 40.0f;   // px/sec
    float maxSpeed = 160.0f;  // px/sec
    int seed = 1337;          // PRNG seed (reproducible spawns)
};

} // namespace esp
