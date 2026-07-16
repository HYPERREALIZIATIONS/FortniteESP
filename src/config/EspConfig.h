#pragma once

#include <cstdint>

namespace esp {

// ESP visual tunables. Change these to restyle boxes without touching logic.
struct EspConfig {
    float boxWidth = 48.0f;      // box width in px
    float boxHeight = 96.0f;     // box height in px
    float lineWidth = 2.0f;      // box border thickness in px
    bool showName = true;        // draw player name above box
    bool showHealth = true;      // draw health bar below box
    bool showDistance = true;    // draw distance text under name
    bool boxEnemiesOnly = true;  // only box opponents (team != local team)
    int localTeam = 0;           // the team considered "us" (not boxed)

    // Distance-based box scaling (like a real ESP projecting by range).
    float boxScaleMin = 0.45f;   // scale at/above maxDistance
    float boxScaleMax = 1.6f;    // scale at/near 0 distance
    float boxMaxDistance = 400.0f;// distance (sim units) mapped to min scale

    float nameOffsetY = 4.0f;    // gap between box top and name
    float healthBarHeight = 4.0f;

    // Team colors as 0xRRGGBB (alpha handled by renderer).
    uint32_t colorEnemy = 0xFF0000;  // red
    uint32_t colorAlly = 0x00FF00;   // green
    uint32_t colorNeutral = 0xFFFF00;// yellow
    uint32_t colorHealthFull = 0x00FF00;
    uint32_t colorHealthLow = 0xFF0000;
    uint32_t colorText = 0xFFFFFF;   // white

    // Vertical gap reserved above the box for the name text.
    float nameHeight = 18.0f;
};

} // namespace esp
