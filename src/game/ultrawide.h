#pragma once
// a level's picture drawn for the window's own shape, or the one picked in the settings (src/game/ultrawide.cpp)
#include <cstdint>

namespace game {

// the client's frame begins (src/game/fov.cpp): the shape picked is told to the toolkit and to the game
void WideNextFrame();
// how much wider than 16:9 the frame being drawn is (less than 1: narrower): 1 out of a level and on a 16:9 picture
float WideFactor();
// the shape the frame is shown at (GameInfo::frame_aspect in src/common/game_info.cpp)
float WideShape();
// the scene being set up is one of the level's view (the world's, the gun's): its shape is the frame's
void WideScene();
// a run of flat quads just written to the push buffer (from start to end; text or pictures): its x scaled about the middle
void WideFlat(uint32_t start, uint32_t end, bool text);
// how far right (less than 0: left) one of the HUD's things is drawn ahead of WideFlat, so that it ends as far from
// its side of the picture as on a 16:9 one: by where it lies, from left to right in the frame's 640. 0 for one in the
// middle, which stays in the middle.
float WideEdgeShift(float left, float right);
// the same for a line of text the game draws itself (a checkpoint's, "Objectives updated."): by where it begins and
// ends. 0 for a centred one, or one that begins away from the frame's sides (a soldier's name by the crosshair).
float WideLineShift(float left, float right);
// a mission's start screen is up, a picture over the whole frame: the frame stays 16:9 (src/game/menu_mouse.cpp)
void WideHold();

}  // namespace game
