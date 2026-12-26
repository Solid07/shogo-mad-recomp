#pragma once

// Shared by the Display menu and the world renderer. Angles are the
// horizontal coverage across all three screens with the normal game lens.
namespace shogo {
constexpr int kTripleMin = 145;
constexpr int kTripleMax = 200;
constexpr int kTripleDefault = 170;
constexpr int kTripleStep = 5;
constexpr int kTripleStops = (kTripleMax - kTripleMin) / kTripleStep + 1;

inline int tripleFov(float value)
{
    if (!(value >= kTripleMin && value <= kTripleMax)) return kTripleDefault;
    return kTripleMin + int((value - kTripleMin) / kTripleStep + 0.5f) * kTripleStep;
}
}
