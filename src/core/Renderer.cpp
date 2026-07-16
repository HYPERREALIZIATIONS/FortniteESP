#include "Renderer.h"
#include "config/Config.h"
#include "util/Logger.h"
#include <cstring>

namespace esp {

Renderer::Renderer() = default;

Renderer::~Renderer() {
    ReleaseResources();
}

void Renderer::ReleaseResources() {
    if (hfont_) { DeleteObject(hfont_); hfont_ = nullptr; }
    if (hbmp_) { DeleteObject(hbmp_); hbmp_ = nullptr; }
    if (hdcMem_) { DeleteDC(hdcMem_); hdcMem_ = nullptr; }
    if (hdcScreen_) { ReleaseDC(hwnd_, hdcScreen_); hdcScreen_ = nullptr; }
    hwnd_ = nullptr;
    pixels_ = nullptr;
}

bool Renderer::Attach(HWND hwnd, int width, int height) {
    ReleaseResources();

    hwnd_ = hwnd;
    width_ = width;
    height_ = height;

    hdcScreen_ = GetDC(hwnd);
    if (!hdcScreen_) {
        Logger::Error("Renderer: GetDC failed");
        return false;
    }

    hdcMem_ = CreateCompatibleDC(hdcScreen_);
    if (!hdcMem_) {
        Logger::Error("Renderer: CreateCompatibleDC failed");
        return false;
    }

    // Describe a 32-bit ARGB DIB.
    BITMAPINFOHEADER& bih = bmi_.bmiHeader;
    bih.biSize = sizeof(BITMAPINFOHEADER);
    bih.biWidth = width_;
    bih.biHeight = -height_; // top-down so y=0 is the top
    bih.biPlanes = 1;
    bih.biBitCount = 32;
    bih.biCompression = BI_RGB;
    bih.biSizeImage = 0;
    bih.biXPelsPerMeter = 0;
    bih.biYPelsPerMeter = 0;
    bih.biClrUsed = 0;
    bih.biClrImportant = 0;

    hbmp_ = CreateDIBSection(hdcMem_, &bmi_, DIB_RGB_COLORS, &pixels_, nullptr, 0);
    if (!hbmp_ || !pixels_) {
        Logger::Error("Renderer: CreateDIBSection failed");
        return false;
    }
    SelectObject(hdcMem_, hbmp_);

    // Create the font used for text.
    const auto& rc = Config::Get().render;
    fontHeight_ = rc.fontHeight;
    hfont_ = CreateFontA(
        fontHeight_, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, rc.fontFace);
    if (hfont_) SelectObject(hdcMem_, hfont_);

    // Initialize transparent.
    BeginDraw();
    EndDraw();

    return true;
}

void Renderer::BeginDraw() {
    if (!hdcMem_) return;
    // Clear the whole buffer to fully transparent black (alpha = 0).
    SelectObject(hdcMem_, GetStockObject(NULL_PEN));
    SelectObject(hdcMem_, GetStockObject(NULL_BRUSH));
    if (pixels_) {
        std::memset(pixels_, 0, static_cast<size_t>(width_) * height_ * 4);
    }
}

void Renderer::EndDraw() {
    if (!hwnd_ || !hdcMem_ || !hbmp_) return;

    // GDI draws into the DIB with alpha left at 0, which UpdateLayeredWindow
    // would treat as fully transparent. Fix up alpha: any pixel with non-zero
    // color but zero alpha (GDI-drawn) becomes opaque. FillRect already sets
    // its own alpha, so we only touch alpha==0 pixels here.
    if (pixels_) {
        uint8_t* px = static_cast<uint8_t*>(pixels_);
        size_t count = static_cast<size_t>(width_) * height_;
        for (size_t i = 0; i < count; ++i) {
            if (px[3] == 0 && (px[0] | px[1] | px[2]) != 0) {
                // GDI left alpha at 0 for drawn pixels. Make them opaque.
                // Premultiplied alpha with a=255 means RGB stays unchanged.
                px[3] = 255;
            }
            px += 4;
        }
    }

    POINT ptSrc{ 0, 0 };
    SIZE size{ width_, height_ };
    BLENDFUNCTION blend{};
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = 255; // per-pixel alpha in the DIB controls transparency
    blend.AlphaFormat = AC_SRC_ALPHA;

    // Destination is the window's current top-left position.
    RECT wr;
    GetWindowRect(hwnd_, &wr);
    POINT dst{ wr.left, wr.top };

    if (!UpdateLayeredWindow(hwnd_, nullptr, &dst, &size, hdcMem_,
                             &ptSrc, 0, &blend, ULW_ALPHA)) {
        Logger::Error("Renderer: UpdateLayeredWindow failed");
    }
}

void Renderer::DrawRect(float x, float y, float w, float h, uint32_t rgb, float lineWidth) {
    if (!hdcMem_) return;
    HPEN pen = CreatePen(PS_SOLID, static_cast<int>(lineWidth), rgb & 0x00FFFFFF);
    SelectObject(hdcMem_, pen);
    SelectObject(hdcMem_, GetStockObject(NULL_BRUSH));
    Rectangle(hdcMem_, static_cast<int>(x), static_cast<int>(y),
              static_cast<int>(x + w), static_cast<int>(y + h));
    DeleteObject(pen);
}

void Renderer::FillRect(float x, float y, float w, float h, uint32_t rgb, uint8_t alpha) {
    if (!hdcMem_) return;
    // Compose an ARGB pixel directly into the DIB for proper alpha blending.
    if (pixels_) {
        int x0 = static_cast<int>(x), y0 = static_cast<int>(y);
        int x1 = static_cast<int>(x + w), y1 = static_cast<int>(y + h);
        if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0;
        if (x1 > width_) x1 = width_; if (y1 > height_) y1 = height_;
        uint8_t b = rgb & 0xFF;
        uint8_t g = (rgb >> 8) & 0xFF;
        uint8_t r = (rgb >> 16) & 0xFF;
        // UpdateLayeredWindow expects premultiplied alpha.
        uint8_t pa = static_cast<uint8_t>((r * alpha) / 255);
        uint8_t pg = static_cast<uint8_t>((g * alpha) / 255);
        uint8_t pb = static_cast<uint8_t>((b * alpha) / 255);
        for (int yy = y0; yy < y1; ++yy) {
            uint8_t* row = static_cast<uint8_t*>(pixels_) + (static_cast<size_t>(yy) * width_ + x0) * 4;
            for (int xx = x0; xx < x1; ++xx) {
                row[0] = pb; row[1] = pg; row[2] = pa; row[3] = alpha;
                row += 4;
            }
        }
    }
}

void Renderer::DrawLine(float x0, float y0, float x1, float y1, uint32_t rgb, float lineWidth) {
    if (!hdcMem_) return;
    HPEN pen = CreatePen(PS_SOLID, static_cast<int>(lineWidth), rgb & 0x00FFFFFF);
    SelectObject(hdcMem_, pen);
    SelectObject(hdcMem_, GetStockObject(NULL_BRUSH));
    MoveToEx(hdcMem_, static_cast<int>(x0), static_cast<int>(y0), nullptr);
    LineTo(hdcMem_, static_cast<int>(x1), static_cast<int>(y1));
    DeleteObject(pen);
}

void Renderer::DrawText(const char* text, float x, float y, uint32_t rgb) {
    if (!hdcMem_ || !text) return;
    SetTextColor(hdcMem_, rgb & 0x00FFFFFF);
    SetBkMode(hdcMem_, TRANSPARENT);
    TextOutA(hdcMem_, static_cast<int>(x), static_cast<int>(y), text, static_cast<int>(strlen(text)));
}

} // namespace esp
