#pragma once

#include <windows.h>
#include <cstdint>

namespace esp {

// GDI-based framebuffer renderer backed by a DIB section. Draws into an
// offscreen bitmap, then pushes it to a layered window via UpdateLayeredWindow
// so the overlay is transparent and click-through.
class Renderer {
public:
    Renderer();
    ~Renderer();

    // Attach to an existing layered window handle.
    bool Attach(HWND hwnd, int width, int height);

    // Begin a frame: clear to transparent.
    void BeginDraw();

    // Present the frame to the layered window.
    void EndDraw();

    // --- drawing primitives (GDI) ---
    void DrawRect(float x, float y, float w, float h, uint32_t rgb, float lineWidth);
    void FillRect(float x, float y, float w, float h, uint32_t rgb, uint8_t alpha);
    void DrawLine(float x0, float y0, float x1, float y1, uint32_t rgb, float lineWidth);
    void DrawText(const char* text, float x, float y, uint32_t rgb);

private:
    void ReleaseResources();

    HWND hwnd_ = nullptr;
    int width_ = 0;
    int height_ = 0;

    HDC hdcScreen_ = nullptr;
    HDC hdcMem_ = nullptr;
    HBITMAP hbmp_ = nullptr;
    void* pixels_ = nullptr;        // DIB pixel buffer
    BITMAPINFO bmi_{};

    HFONT hfont_ = nullptr;
    int fontHeight_ = 16;
};

} // namespace esp
