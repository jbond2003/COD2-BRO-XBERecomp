// The client game's view and drawing helpers, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom
// engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. Each function was checked against
// the game's own code; where his version adds a feature of his engine, this one keeps the game's behaviour.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kVa = 0x002A93D0;          // va(format, ...)
constexpr uint32_t kCvarSet2 = 0x0029C030;    // Cvar_Set2(name, value, force)
constexpr uint32_t kCvarUpdate = 0x00296EC0;  // the cgame's cvar copy update (ebx: the vmCvar)
constexpr uint32_t kSetColor = 0x0092852C;    // the renderer's SetColor, a function pointer
constexpr uint32_t kStretchPic = 0x00928530;  // the renderer's DrawStretchPic, a function pointer

constexpr uint32_t kViewSize = 0x0094C1A0;  // vmCvar cg_viewsize: handle +0, integer +0xC

void SetViewSize(int32_t delta) {
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kViewSize + 0xC) + delta)});  // "%i"
    Call(kCvarSet2, {0x0083428C, text, 1});  // "cg_viewsize"
}

}  // namespace

// "sizedown" / "sizeup": cg_viewsize 10 smaller or bigger
void CG_SizeDown_f() { SetViewSize(-10); }
void CG_SizeUp_f() { SetViewSize(10); }

// Q3's CG_CalcVrect: cg_viewsize kept in 30..100 (the cvar set back and its copy updated), the refdef that percentage
// of the screen (0x0097589c x 0x009758a0), centred; its height times 0.85 ([0x0083f008]) while letterboxed
// (0x0094ad64); even sizes.
void CG_CalcVrect() {
    int32_t size = title_global<int32_t>(kViewSize + 0xC);
    const auto clamp_to = [](uint32_t text, int32_t value) {
        const uint32_t name = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(kViewSize) * 0x2C);
        Call(kCvarSet2, {name, text, 1});
        CallReg(&X86Context::ebx, kViewSize, kCvarUpdate, {});
        return value;
    };
    if (size < 30)
        size = clamp_to(0x00838A60, 30);  // "30"
    else if (size > 100)
        size = clamp_to(0x00834298, 100);  // "100"
    int32_t height_size = size;
    if (title_global<uint32_t>(0x0094AD64)) height_size = int32_t(float(size) * g(0x0083F008));
    const int32_t width = title_global<int32_t>(0x0097589C), height = title_global<int32_t>(0x009758A0);
    const int32_t w = (width * size / 100) & ~1;
    const int32_t h = (height * height_size / 100) & ~1;
    title_global<int32_t>(0x00972B90) = (width - w) / 2;
    title_global<int32_t>(0x00972B94) = (height - h) / 2;
    title_global<int32_t>(0x00972B98) = w;
    title_global<int32_t>(0x00972B9C) = h;
}

// a rectangle of one colour in 640x480 HUD units, scaled to the screen by 0x009758b8 / 0x009758bc
void CG_FillRect(uint32_t color, float x, float y, float w, float h) {
    const uint32_t set_color = title_global<uint32_t>(kSetColor);
    Call(set_color, {color});
    const float sx = g(0x009758B8), sy = g(0x009758BC);
    Call(title_global<uint32_t>(kStretchPic), {Bits(x * sx), Bits(y * sy), Bits(w * sx), Bits(h * sy), 0, 0, 0,
                                               Bits(1.0f), title_global<uint32_t>(0x00975C3C)});  // white
    Call(set_color, {0});
}

}  // namespace decomp

DECOMP_FUNC(0027BF50) {
    decomp::CG_SizeDown_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027BF80) {
    decomp::CG_SizeUp_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C3F0) {
    decomp::CG_CalcVrect();
    decomp::ReturnCdecl(ctx);
}

// colour in eax, then x, y, w, h
DECOMP_FUNC(00277BD0) {
    decomp::CG_FillRect(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
