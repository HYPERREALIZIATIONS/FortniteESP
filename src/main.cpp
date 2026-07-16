#include "core/OverlayWindow.h"
#include "core/Renderer.h"
#include "core/AppLoop.h"
#include "config/Config.h"
#include "entity/SimulationProvider.h"
#include "util/Logger.h"
#include "util/WinUtil.h"
#include <windows.h>
#include <cstdlib>

namespace {

// Hotkey / input hook is intentionally minimal: Esc exits the overlay.
void HandleKey(uint32_t vk) {
    if (vk == VK_ESCAPE) {
        Logger::Info("Esc pressed - stopping");
        // The AppLoop checks IsStopRequested via the window; post quit.
        PostQuitMessage(0);
    }
}

// Low-level keyboard hook so Esc works even though the overlay is click-through.
HHOOK g_kbHook = nullptr;
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (wParam == WM_KEYDOWN) {
            DWORD vk = static_cast<DWORD>(lParam >> 16) & 0xFF; // scancode-based; simplified
            // Use the virtual key from wParam when available.
            vk = static_cast<DWORD>(wParam);
            HandleKey(vk);
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    esp::Logger::Init();
    esp::WinUtil::SetDpiAware();

    esp::Logger::Info("Starting FortniteESPOverlay (overlay ESP, no aimbot)");

    int w = 0, h = 0;
    esp::WinUtil::GetPrimaryMonitorSize(w, h);

    auto& cfg = esp::Config::Get();
    cfg.render.width = w;
    cfg.render.height = h;

    esp::OverlayWindow window;
    if (!window.Create(w, h)) {
        esp::Logger::Error("Failed to create overlay window");
        return 1;
    }

    esp::Renderer renderer;
    if (!renderer.Attach(window.GetHwnd(), w, h)) {
        esp::Logger::Error("Failed to attach renderer");
        return 1;
    }

    // Data source: algorithmic simulation of all players.
    esp::SimulationProvider provider;
    provider.OnViewport(w, h);
    std::srand(cfg.sim.seed);

    // Install a global keyboard hook for Esc-to-exit.
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandleW(nullptr), 0);

    esp::AppLoop loop(&provider, &window, &renderer);
    int code = loop.Run();

    if (g_kbHook) UnhookWindowsHookEx(g_kbHook);
    esp::Logger::Shutdown();
    return code;
}
