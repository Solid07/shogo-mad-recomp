#pragma once

// Private client flags on first-person flash sprites. Their positions hold
// the weapon-local muzzle offset captured when the shot was fired.
constexpr unsigned kViewFlash = 1u << 16;
constexpr unsigned kDualFlash = 1u << 17;
