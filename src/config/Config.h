#pragma once

#include "RenderConfig.h"
#include "EspConfig.h"
#include "SimConfig.h"

namespace esp {

// Central configuration aggregate. This is the single place to edit tunables
// when you need to "update things" (colors, sizes, counts, speeds). Logic
// files must read values from here rather than hardcoding constants.
struct Config {
    RenderConfig render;
    EspConfig esp;
    SimConfig sim;

    // Returns the process-wide config instance.
    static Config& Get() {
        static Config instance;
        return instance;
    }

    // Reset to default values (call after editing defaults above, or to
    // programmatically reload from a file later).
    static Config CreateDefault() { return Config{}; }
};

} // namespace esp
