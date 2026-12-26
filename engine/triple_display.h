#pragma once
#include <algorithm>
#include <array>
#include <optional>

namespace shogo {
struct DisplayBounds { int x, y, w, h; };

inline std::optional<DisplayBounds> tripleSpan(std::array<DisplayBounds, 3> displays)
{
    std::sort(displays.begin(), displays.end(), [](auto a, auto b) { return a.x < b.x; });
    const auto left = displays[0];
    if (left.w <= 0 || left.h <= 0) return {};
    for (int i = 1; i < 3; ++i) {
        const auto b = displays[i];
        if (b.x != left.x + i * left.w || b.y != left.y || b.w != left.w || b.h != left.h) return {};
    }
    return DisplayBounds{left.x, left.y, 3 * left.w, left.h};
}

bool separateSpaces();
void spanPresentation(bool active);
}  // namespace shogo
