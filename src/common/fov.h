#pragma once
#include <algorithm>
#include <cstdint>

namespace game {

// cg_fov: horizontal degrees on a 4:3 picture, 70 the game's own (src/game/fov.cpp)
inline constexpr uint32_t kDefaultFov = 70;
inline constexpr uint32_t kMinFov = 60;
inline constexpr uint32_t kMaxFov = 120;

inline uint32_t ClampFov(uint32_t degrees) { return std::clamp(degrees, kMinFov, kMaxFov); }
// The gun in hand has a field of view of its own, in the same measure. It ends at 90: a wider one shows what the
// game keeps under the screen's bottom (the Garand's pose has a fist beside the stock there, in the picture from
// about 92; a player's report at 120, and his choice of this limit).
inline constexpr uint32_t kMaxGunFov = 90;
inline uint32_t ClampGunFov(uint32_t degrees) { return std::clamp(degrees, kMinFov, kMaxGunFov); }

}  // namespace game
