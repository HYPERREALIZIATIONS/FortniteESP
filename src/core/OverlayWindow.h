#pragma once

#include <windows.h>
#include <functional>

namespace esp {

// Creates a transparent, topmost, click-through layered window that covers the
// primary monitor. The window itself does no drawing; the Renderer pushes
// pixels into it. Messages are dispatched via a callback set with SetOnMessage.
class OverlayWindow {
public:
    using MessageFn = std::function<void(UINT msg, WPARAM, LPARAM)>;

    OverlayWindow();
    ~OverlayWindow();

    bool Create(int width, int height);
    void Destroy();

    HWND GetHwnd() const { return hwnd_; }

    void SetMessageCallback(MessageFn fn) { onMessage_ = std::move(fn); }

    // Run a message pump until the window is destroyed or stopRequested.
    void RunMessageLoop();

    // Pump any pending messages once (non-blocking). Used by AppLoop.
    void PumpMessages();

    // Whether the loop should stop (window destroyed / quit posted).
    bool IsStopRequested() const { return stopRequested_; }

    // Signal the loop to exit (thread-safe).
    void RequestStop() { stopRequested_ = true; }

private:
    static LRESULT CALLBACK WndProcStatic(HWND, UINT, WPARAM, LPARAM);
    LRESULT WndProc(HWND, UINT, WPARAM, LPARAM);

    HWND hwnd_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    bool stopRequested_ = false;
    MessageFn onMessage_;
    ATOM windowClass_ = 0;
};

} // namespace esp
