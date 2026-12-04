// The client game's HUD, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. His side anchoring for wide screens is
// left out: this port's ultrawide HUD (src/game/ultrawide.cpp) places these texts where the game draws them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kLocHashKey = 0x00024440;     // Loc_HashKey(eax text)
constexpr uint32_t kZoneFindByHash = 0x002984F0;  // Zone_FindByHash(eax zone, key)
constexpr uint32_t kDrawTextFn = 0x00928578;     // the renderer's text draw, a function pointer

// (x, y, font 4, scale 1/3, colour, text, 16, 0, style 3)
void DrawText(float x, float y, const float color[4], uint32_t text) {
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    Call(title_global<uint32_t>(kDrawTextFn),
         {Bits(x), Bits(y), 4, Bits(0x1.555556p-2f), c.addr(), text, Bits(16.0f), 0, 3});
}

}  // namespace

// HUD notices: the timed message configstring (0x00975810, green, fading with its timer 0x0095f65c / 3) unless
// letterboxed, "Quad Speed" while 0x0095bd54 > 190, and "INGAME_CHECKPOINT_REACHED" (localized) while the checkpoint
// timer (+0x34c of 0x0095f4e0) runs; the timers count down by the frame time 0x008ddaa0.
void CG_DrawCheckpointReached() {
    const uint32_t letterbox = Call(kCvarGet, {0x00835390, 0x0082e098, 0});
    const float one = g(0x0083eb20);
    float& message_time = title_global<float>(0x0095f65c);
    const float t = message_time;
    if (t > 0.0f && !at<uint32_t>(letterbox, 0x20)) {
        const float color[4] = {0.0f, one, 0.0f, t / g(0x0083ec9c)};
        message_time = t - g(0x008ddaa0);
        const uint32_t string = title_global<uint32_t>(0x00975810);
        DrawText(30.0f, 314.0f, color, string ? string + 6 : 0);
    }
    if (title_global<int32_t>(0x0095bd54) > 0xbe) {
        const float white[4] = {one, one, one, one};
        DrawText(500.0f, 64.0f, white, 0x00839ab8);
    }
    const uint32_t game = title_global<uint32_t>(0x0095f4e0);
    float& checkpoint = at<float>(game, 0x34c);
    if (checkpoint > 0.0f) {
        const float color[4] = {one, one, 0.0f, checkpoint / g(0x0083ece8)};
        checkpoint = checkpoint - g(0x008ddaa0);
        uint32_t text = 0x00839a9c;
        const uint32_t zone = title_global<uint32_t>(0x0095f5d8);
        const uint32_t key = CallEax(kLocHashKey, text, {});
        const uint32_t entry = CallEax(kZoneFindByHash, zone, {key});
        if (entry) {
            text = at<uint32_t>(entry, 8);
            if (!text) text = 0x008379b4;
        }
        DrawText(50.0f, 64.0f, color, text);
    }
}

}  // namespace decomp

X86_FUNC(sub_0027BD90) {
    decomp::Entry entry(ctx);
    decomp::CG_DrawCheckpointReached();
    decomp::ReturnCdecl(ctx);
}
