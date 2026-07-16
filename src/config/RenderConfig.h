#pragma once

#include <cstdint>

namespace esp {

// Rendering-level tunables (framebuffer, font, base colors).
struct RenderConfig {
    int width = 1920;          // overlay width (matches viewport)
    int height = 1080;         // overlay height
    int fontHeight = 16;       // name/health text height in px
    const char* fontFace = "Consolas";
    uint32_t backgroundColor = 0x00000000; // fully transparent
};

} // namespace esp
