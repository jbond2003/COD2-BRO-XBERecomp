#pragma once
#include <algorithm>
#include <cstdint>

namespace game {

// cg_fov: horizontal degrees on a 4:3 picture, 70 the game's own (src/game/fov.cpp)
inline constexpr uint32_t kDefaultFov = 70;
inline constexpr uint32_t kMinFov = 60;
inline constexpr uint32_t kMaxFov = 120;

inline uint32_t ClampFov(uint32_t degrees) { return std::clamp(degrees, kMinFov, kMaxFov); }
// the gun in hand has a field of view of its own, in the same measure and with the same limits
inline uint32_t ClampGunFov(uint32_t degrees) { return ClampFov(degrees); }

}  // namespace game
