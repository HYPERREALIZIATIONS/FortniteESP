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
    bool showDistance = false;   // (reserved) draw distance text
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
