#pragma once

#include <windows.h>

namespace esp {

// Small Windows helpers (DPI awareness, monitor bounds).
namespace WinUtil {

// Make the process DPI-aware so overlay pixels align with the screen.
void SetDpiAware();

// Get the primary monitor's work area size in pixels.
void GetPrimaryMonitorSize(int& width, int& height);

} // namespace WinUtil

} // namespace esp
