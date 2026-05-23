#pragma once

namespace gcore {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct IVec2 {
    int x = 0;
    int y = 0;
};

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

float length(Vec2 value);
float distance(Vec2 a, Vec2 b);
bool contains(Rect rect, Vec2 point);
Rect inset(Rect rect, float amount);

} // namespace gcore
