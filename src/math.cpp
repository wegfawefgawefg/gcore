#include "gcore/math.hpp"

#include <cmath>

namespace gcore {

float length(Vec2 value) {
    return std::sqrt(value.x * value.x + value.y * value.y);
}

float distance(Vec2 a, Vec2 b) {
    return length(Vec2{a.x - b.x, a.y - b.y});
}

bool contains(Rect rect, Vec2 point) {
    return point.x >= rect.x && point.y >= rect.y && point.x <= rect.x + rect.w &&
           point.y <= rect.y + rect.h;
}

Rect inset(Rect rect, float amount) {
    rect.x += amount;
    rect.y += amount;
    rect.w -= amount * 2.0f;
    rect.h -= amount * 2.0f;
    return rect;
}

} // namespace gcore
