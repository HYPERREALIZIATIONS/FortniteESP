#include "WinUtil.h"
#include <shellscalingapi.h>

#pragma comment(lib, "Shcore.lib")

namespace esp {
namespace WinUtil {

void SetDpiAware() {
    // Prefer per-monitor aware; fall back to system DPI aware.
    if (FAILED(SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE))) {
        SetProcessDPIAware();
    }
}

void GetPrimaryMonitorSize(int& width, int& height) {
    width = GetSystemMetrics(SM_CXSCREEN);
    height = GetSystemMetrics(SM_CYSCREEN);
    if (width <= 0) width = 1920;
    if (height <= 0) height = 1080;
}

} // namespace WinUtil
} // namespace esp
