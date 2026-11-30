#pragma once
// a window wider than 16:9 filled in a level (src/game/ultrawide.cpp)
#include <cstdint>

namespace game {

// the client's frame begins (src/game/fov.cpp)
void WideNextFrame();
// how much wider than 16:9 the frame being drawn is: 1 out of a level, on a window no wider, or with the option off
float WideFactor();
// each picture shown: the toolkit is told the frame's shape
void UpdateWideFrame();
// the scene being set up is one of the level's view (the world's, the gun's): its shape is the frame's
void WideScene();
// a run of flat quads just written to the push buffer (from start to end; text or pictures): drawn in to the middle
void WideFlat(uint32_t start, uint32_t end, bool text);
// a mission's start screen is up, a picture over the whole frame: the frame stays 16:9 (src/game/menu_mouse.cpp)
void WideHold();

}  // namespace game
