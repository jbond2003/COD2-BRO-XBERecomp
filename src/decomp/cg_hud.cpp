// The client game's HUD, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. His side anchoring for wide screens is
// left out: this port's ultrawide HUD (src/game/ultrawide.cpp) places these texts where the game draws them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kLocHashKey = 0x00024440;     // Loc_HashKey(eax text)
constexpr uint32_t kZoneFindByHash = 0x002984F0;  // Zone_FindByHash(eax zone, key)
constexpr uint32_t kVa = 0x002A93D0;             // va(format, ...)
constexpr uint32_t kDrawTextFn = 0x00928578;     // the renderer's text draw, a function pointer

// (x, y, font 4, scale 1/3, colour, text, 16, 0, style 3)
void DrawText(float x, float y, const float color[4], uint32_t text) {
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    Call(title_global<uint32_t>(kDrawTextFn),
         {Bits(x), Bits(y), 4, Bits(0x1.555556p-2f), c.addr(), text, Bits(16.0f), 0, 3});
}

}  // namespace

// a timer element's value in ms (+0x5c its end or start time against cg.time 0x0097253c): types 4, 6, 8 count down
// (+999, +99 or exact, for the display's rounding), 5, 7, 9 count up; never below 0
int32_t HudElem_GetTimerValue(uint32_t elem) {
    const int32_t now = title_global<int32_t>(0x0097253C);
    const int32_t time = at<int32_t>(elem, 0x5C);
    int32_t value;
    switch (at<uint32_t>(elem, 0)) {
    case 4: value = time - now + 999; break;
    case 6: value = time - now + 99; break;
    case 8: value = time - now; break;
    case 5:
    case 7:
    case 9: value = now - time; break;
    default: return 0;
    }
    return value >= 0 ? value : 0;
}

// the timer as text, "m:ss" or "h:mm:ss"
uint32_t HudElem_FormatTimer(uint32_t elem) {
    const int32_t seconds = HudElem_GetTimerValue(elem) / 1000;
    const int32_t hours = seconds / 3600;
    const int32_t rest = seconds - hours * 3600;
    const int32_t minutes = rest / 60;
    const int32_t secs = rest - minutes * 60;
    if (hours) return Call(kVa, {0x00839968, uint32_t(hours), uint32_t(minutes), uint32_t(secs)});  // "%i:%02i:%02i"
    return Call(kVa, {0x00839960, uint32_t(minutes), uint32_t(secs)});                           // "%i:%02i"
}

// the timer as text with tenths, "m:ss.t" or "h:mm:ss.t"
uint32_t HudElem_FormatTenthsTimer(uint32_t elem) {
    const int32_t total = HudElem_GetTimerValue(elem) / 100;
    const int32_t hours = total / 36000;
    const int32_t rest = total - hours * 36000;
    const int32_t minutes = rest / 600;
    const int32_t rest2 = rest - minutes * 600;
    const int32_t secs = rest2 / 10;
    const int32_t tenths = rest2 - secs * 10;
    if (hours)
        return Call(kVa, {0x00839950, uint32_t(hours), uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i:%02i.%i"
    return Call(kVa, {0x00839944, uint32_t(minutes), uint32_t(secs), uint32_t(tenths)});  // "%i:%02i.%i"
}

// HUD element types: 1 label, 2 value, 4-7 timers are text; 3 a material, 8 and 9 clocks have a size
bool HudElemIsText(int32_t type) { return type == 1 || type == 2 || (type >= 4 && type <= 7); }
bool HudElemIsSized(int32_t type) { return type == 3 || type == 8 || type == 9; }

// a size field of the element, or the layout's font height (+0x28) when it is 0
float HudElemSize(uint32_t elem, uint32_t offset, uint32_t layout) {
    const int32_t v = at<int32_t>(elem, offset);
    return v ? float(v) : at<float>(layout, 0x28);
}

// a size scaling from its old value (from_offset) to its new one (to_offset) over +0x48 ms from +0x44
float HudElemScaledSize(uint32_t elem, uint32_t to_offset, uint32_t from_offset, uint32_t layout) {
    const float to = HudElemSize(elem, to_offset, layout);
    const int32_t duration = at<int32_t>(elem, 0x48);
    if (duration <= 0) return to;
    const int32_t t = title_global<int32_t>(0x0097253C) - at<int32_t>(elem, 0x44);
    if (t >= duration) return to;
    const float from = HudElemSize(elem, from_offset, layout);
    const float step = g(0x0083EB20) / float(duration) * float(t);  // each step rounded as the game does
    const float change = step * (to - from);
    return change + from;
}

// the element's width: a text's (layout +0x1c) or its size, plus the label's width (layout +0x14)
float HudElem_GetWidth(uint32_t elem, uint32_t layout) {
    const int32_t type = at<int32_t>(elem, 0);
    if (HudElemIsText(type)) return at<float>(layout, 0x1C) + at<float>(layout, 0x14);
    if (!HudElemIsSized(type)) return 0.0f;
    return at<float>(layout, 0x14) + HudElemScaledSize(elem, 0x30, 0x3C, layout);
}

// the element's height: a text's font height or its size; never below the font height when it has a label (+0x10)
float HudElem_GetHeight(uint32_t elem, uint32_t layout) {
    const int32_t type = at<int32_t>(elem, 0);
    const float font_height = at<float>(layout, 0x28);
    float height;
    if (HudElemIsText(type))
        height = font_height;
    else if (HudElemIsSized(type))
        height = HudElemScaledSize(elem, 0x34, 0x40, layout);
    else
        return 0.0f;
    if (at<uint32_t>(layout, 0x10) && font_height > height) return font_height;
    return height;
}

void CG_FillRect(uint32_t color, float x, float y, float w, float h);  // cgame.cpp

// a bar filled to fraction (flags: 4 vertical, 1 filled from the far end, 2 centred; 0x10 a background in back_color,
// or white at 0.25 without one, with the bar inset by 2, or 6 / 12 with 0x20, not at all with 0x40; 0x100 the fill
// blended towards full_color by fraction; without 8 every alpha times the HUD alpha 0x0094b5d8)
void CG_DrawBar(float x, float y, float w, float h, uint32_t color, float fraction, uint32_t flags, uint32_t back_color,
                uint32_t full_color) {
    const float one = g(0x0083EB20);
    float back[4] = {one, one, one, g(0x0083EC24)};
    float fill[4] = {at<float>(color, 0), at<float>(color, 4), at<float>(color, 8), at<float>(color, 12)};
    const bool has_back = flags & 0x10;
    if (has_back && back_color) {
        for (uint32_t i = 0; i < 4; i++) back[i] = at<float>(back_color, i * 4);
    }
    if (!(flags & 8)) {
        const float alpha = g(0x0094B5D8);
        fill[3] = alpha * fill[3];
        if (full_color) at<float>(full_color, 12) = at<float>(full_color, 12) * alpha;
        back[3] = g(0x0094B5D8) * back[3];
    }
    const bool blended = flags & 0x100;
    float blend[4] = {};
    if (blended) {
        const float rest = one - fraction;
        for (uint32_t i = 0; i < 4; i++) {
            const float to = at<float>(full_color, i * 4) * fraction;  // two steps, as the game rounds them
            const float from = rest * fill[i];
            blend[i] = to + from;
        }
    }
    if (has_back) {
        GuestArray<float, 4> b({back[0], back[1], back[2], back[3]});
        CG_FillRect(b.addr(), x, y, w, h);
        if (!(flags & 0x40)) {
            if (flags & 0x20) {
                y = y + g(0x0083ECD0);
                h = h - g(0x0083ECCC);
            } else {
                x = x + g(0x0083EBA8);
                y = y + g(0x0083EBA8);
                w = w - g(0x0083100C);
                h = h - g(0x0083100C);
            }
        }
    }
    const float* c = blended ? blend : fill;
    GuestArray<float, 4> bar({c[0], c[1], c[2], c[3]});
    if (flags & 4) {
        if (flags & 1) {
            const float empty = (one - fraction) * h;
            y = empty + y;
        } else if (flags & 2) {
            const float empty = (one - fraction) * h * g(0x0083EB24);
            y = empty + y;
        }
        CG_FillRect(bar.addr(), x, y, w, h * fraction);
    } else {
        if (flags & 1) {
            const float empty = (one - fraction) * w;
            x = empty + x;
        } else if (flags & 2) {
            const float empty = (one - fraction) * w * g(0x0083EB24);
            x = empty + x;
        }
        CG_FillRect(bar.addr(), x, y, w * fraction, h);
    }
}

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

DECOMP_FUNC(0027BD90) {
    decomp::CG_DrawCheckpointReached();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h, colour, fraction on the stack; flags in ebx, background colour in ecx, full colour in edx
DECOMP_FUNC(00279900) {
    using namespace decomp;
    CG_DrawBar(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), Arg(ctx, 4), ArgF(ctx, 5), ctx.ebx, ctx.ecx,
               ctx.edx);
    ReturnCdecl(ctx);
}

// the element in ecx; the value or text in eax
DECOMP_FUNC(00275D00) {
    ctx.eax = uint32_t(decomp::HudElem_GetTimerValue(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002778E0) {
    ctx.eax = decomp::HudElem_FormatTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277850) {
    ctx.eax = decomp::HudElem_FormatTenthsTimer(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in esi; the size in xmm0
DECOMP_FUNC(00279750) {
    ctx.xmm[0].f[0] = decomp::HudElem_GetWidth(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002796A0) {
    ctx.xmm[0].f[0] = decomp::HudElem_GetHeight(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}
