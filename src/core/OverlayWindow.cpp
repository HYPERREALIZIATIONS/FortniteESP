#include "OverlayWindow.h"
#include "util/Logger.h"

namespace esp {

OverlayWindow::OverlayWindow() = default;

OverlayWindow::~OverlayWindow() {
    Destroy();
}

bool OverlayWindow::Create(int width, int height) {
    width_ = width;
    height_ = height;

    const wchar_t* cls = L"FortniteESPOverlayClass";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProcStatic;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass_ = RegisterClassExW(&wc);
    if (!windowClass_) {
        Logger::Error("OverlayWindow: RegisterClassExW failed");
        return false;
    }

    hwnd_ = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        cls,
        L"FortniteESPOverlay",
        WS_POPUP,
        0, 0, width_, height_,
        nullptr, nullptr, GetModuleHandleW(nullptr), this);
    if (!hwnd_) {
        Logger::Error("OverlayWindow: CreateWindowExW failed");
        return false;
    }

    // Position at screen origin, covering the primary monitor.
    SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, width_, height_,
                 SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW);
    ShowWindow(hwnd_, SW_SHOW);
    return true;
}

void OverlayWindow::Destroy() {
    if (hwnd_) {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
    if (windowClass_) {
        UnregisterClassW(L"FortniteESPOverlayClass", GetModuleHandleW(nullptr));
        windowClass_ = 0;
    }
}

LRESULT CALLBACK OverlayWindow::WndProcStatic(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    OverlayWindow* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(l);
        self = static_cast<OverlayWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    } else {
        self = reinterpret_cast<OverlayWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    if (self) return self->WndProc(hwnd, msg, w, l);
    return DefWindowProcW(hwnd, msg, w, l);
}

LRESULT OverlayWindow::WndProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (onMessage_) onMessage_(msg, w, l);

    switch (msg) {
    case WM_DESTROY:
        stopRequested_ = true;
        PostQuitMessage(0);
        return 0;
    case WM_HOTKEY:
        // Reserved for future global hotkeys (e.g. toggle ESP).
        return 0;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

void OverlayWindow::RunMessageLoop() {
    MSG msg{};
    while (!stopRequested_) {
        // Non-blocking: process any queued messages then return to caller.
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                stopRequested_ = true;
                return;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        // Yield to avoid busy-spinning the CPU when idle.
        Sleep(1);
    }
}

void OverlayWindow::PumpMessages() {
    MSG msg{};
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            stopRequested_ = true;
            return;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

} // namespace esp
