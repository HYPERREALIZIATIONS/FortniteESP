#pragma once

#include <cmath>

namespace esp {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}

    Vec2 operator+(const Vec2& o) const { return Vec2(x + o.x, y + o.y); }
    Vec2 operator-(const Vec2& o) const { return Vec2(x - o.x, y - o.y); }
    Vec2 operator*(float s) const { return Vec2(x * s, y * s); }

    float Length() const { return std::sqrt(x * x + y * y); }
    void Normalize() {
        float len = Length();
        if (len > 1e-6f) { x /= len; y /= len; }
    }
};

inline float Distance(const Vec2& a, const Vec2& b) {
    return (a - b).Length();
}

// Linear interpolation between a and b by t in [0,1].
inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline Vec2 Lerp(const Vec2& a, const Vec2& b, float t) {
    return Vec2(Lerp(a.x, b.x, t), Lerp(a.y, b.y, t));
}

// Angle in radians from point 'from' to point 'to' (screen space, y down).
inline float AngleTo(const Vec2& from, const Vec2& to) {
    return std::atan2(to.y - from.y, to.x - from.x);
}

} // namespace esp
