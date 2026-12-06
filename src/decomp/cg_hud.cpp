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
constexpr uint32_t kGetHudElemText = 0x0027CC80;   // CG_GetHudElemText(eax index)
constexpr uint32_t kSubstituteLabel = 0x00275B60;  // HudElem_SubstituteLabel(edx size, edi layout, buffer)
constexpr uint32_t kLocCountChars = 0x002C0120;    // Loc_CountChars(edx text)
constexpr uint32_t kTextWidth = 0x0023FC70;        // RE_TextWidth(text, font, scale, 0, 0)
constexpr uint32_t kTextHeightFn = 0x00928574;     // the renderer's text height, a function pointer
constexpr uint32_t kEmpty = 0x0082DFEB;            // ""
constexpr uint32_t kAlignedText = 0x00277700;      // CG_DrawHudElemAlignedText
constexpr uint32_t kDrawMaterial = 0x0027F040;     // CG_DrawHudElemMaterial
constexpr uint32_t kLoadingIcon = 0x002960A0;      // SCR_UpdateLoadingIcon
constexpr uint32_t kRegisterShader = 0x0023EC30;   // RE_RegisterShader(edx name)
constexpr uint32_t kDrawRotatedPic = 0x0027CF40;   // CG_DrawRotatedPic(x, y, w, h, shader; xmm0 angle)
constexpr uint32_t kSetColorFn = 0x0092852C;       // the renderer's SetColor, a function pointer
constexpr uint32_t kStretchPicFn = 0x00928530;     // the renderer's DrawStretchPic, a function pointer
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
    const uint32_t now = title_global<uint32_t>(0x0097253C);
    const uint32_t time = at<uint32_t>(elem, 0x5C);
    int32_t value;
    switch (at<uint32_t>(elem, 0)) {
    case 4: value = Wrap(time - now + 999); break;
    case 6: value = Wrap(time - now + 99); break;
    case 8: value = Wrap(time - now); break;
    case 5:
    case 7:
    case 9: value = Wrap(now - time); break;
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
    const int32_t t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x44));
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

// The layout CG_DrawHudElemText fills for an element: +0 x, +4 y, +8 width, +0xc height, +0x10 label text,
// +0x14 its width, +0x18 value text, +0x1c its width, +0x20 font, +0x24 scale, +0x28 font height, +0x2c fixed
// character width (0 for the font's own), +0x30 colour (4 floats, 0..1).

namespace {

// a text's width: printable characters times the fixed width, or the font's measure
float LayoutTextWidth(uint32_t layout, uint32_t text, float zero) {
    const float fixed = at<float>(layout, 0x2C);
    if (!(fixed == zero)) return float(int32_t(CallReg(&X86Context::edx, text, kLocCountChars, {}))) * fixed;
    return float(int32_t(Call(kTextWidth, {text, at<uint32_t>(layout, 0x20), at<uint32_t>(layout, 0x24), 0, 0})));
}

// a position moving from +from to +to over +0x58 ms from +0x54, then aligned by +align (1 centred, 2 right / bottom)
float LayoutPosition(uint32_t elem, uint32_t to, uint32_t from, uint32_t align, float extent, float one, float half) {
    const int32_t move = at<int32_t>(elem, 0x58);
    float v;
    int32_t t;
    if (move > 0 && (t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x54))) < move) {
        const float per_ms = one / float(move);
        const float moved = float(Wrap((at<uint32_t>(elem, to) - at<uint32_t>(elem, from)) * uint32_t(t))) * per_ms;
        v = moved + float(at<int32_t>(elem, from));
    } else {
        v = float(at<int32_t>(elem, to));
    }
    switch (at<int32_t>(elem, align)) {
    case 1: v = v - extent * half; break;
    case 2: v = v - extent; break;
    default: break;
    }
    return v;
}

}  // namespace

// a HUD element's layout: its font, label and value texts with their widths, size, position and colour
void CG_DrawHudElemText(uint32_t layout, uint32_t elem, uint32_t buffer, uint32_t size) {
    const float font_scale = at<float>(elem, 0x0C);
    switch (at<int32_t>(elem, 0x10)) {
    case 0: {
        at<int32_t>(layout, 0x20) = 0;
        const float scale = font_scale * g(0x0083EC24);
        at<float>(layout, 0x24) = scale;
        at<float>(layout, 0x28) = float(int32_t(Call(title_global<uint32_t>(kTextHeightFn), {0, Bits(scale)})));
        at<float>(layout, 0x2C) = 0.0f;
        break;
    }
    case 1:
        at<int32_t>(layout, 0x20) = 4;
        at<float>(layout, 0x24) = font_scale * g(0x0083ED74);
        at<float>(layout, 0x28) = g(0x0083EBB8);
        at<float>(layout, 0x2C) = g(0x0083EBB8);
        break;
    case 2:
        at<int32_t>(layout, 0x20) = 5;
        at<float>(layout, 0x24) = font_scale * g(0x0083ED74);
        at<float>(layout, 0x28) = g(0x0083EBB8);
        at<float>(layout, 0x2C) = g(0x0083ED78);
        break;
    default: break;
    }
    const uint32_t label = at<uint32_t>(elem, 0x2C);
    at<uint32_t>(layout, 0x10) = label ? CallEax(kGetHudElemText, label, {}) : kEmpty;
    uint32_t value = kEmpty;
    switch (at<int32_t>(elem, 0)) {
    case 1:
        if (at<uint32_t>(elem, 0x68)) value = CallEax(kGetHudElemText, at<uint32_t>(elem, 0x68), {});
        break;
    case 2: {
        const uint64_t number = std::bit_cast<uint64_t>(double(at<float>(elem, 0x64)));
        value = Call(kVa, {0x008324D4, uint32_t(number), uint32_t(number >> 32)});  // "%g"
        break;
    }
    case 4:
    case 5: value = CallReg(&X86Context::ecx, elem, 0x002778E0, {}); break;  // HudElem_FormatTimer
    case 6:
    case 7: value = CallReg(&X86Context::ecx, elem, 0x00277850, {}); break;  // HudElem_FormatTenthsTimer
    default: break;
    }
    at<uint32_t>(layout, 0x18) = value;
    if (at<char>(at<uint32_t>(layout, 0x10), 0) && at<char>(at<uint32_t>(layout, 0x18), 0))
        CallRegs(kSubstituteLabel, {{&X86Context::edx, size}, {&X86Context::edi, layout}}, {buffer});
    const uint32_t label_text = at<uint32_t>(layout, 0x10);
    at<float>(layout, 0x14) = at<char>(label_text, 0) ? LayoutTextWidth(layout, label_text, g(0x0083EAFC)) : 0.0f;
    const uint32_t value_text = at<uint32_t>(layout, 0x18);
    at<float>(layout, 0x1C) = at<char>(value_text, 0) ? LayoutTextWidth(layout, value_text, 0.0f) : 0.0f;
    const float w = HudElem_GetWidth(elem, layout);
    at<float>(layout, 0x08) = w;
    const float h = HudElem_GetHeight(elem, layout);
    at<float>(layout, 0x0C) = h;
    const float one = g(0x0083EB20), half = g(0x0083EB24);
    at<float>(layout, 0x00) = LayoutPosition(elem, 0x04, 0x4C, 0x14, w, one, half);
    at<float>(layout, 0x04) = LayoutPosition(elem, 0x08, 0x50, 0x18, h, one, half);
    // the colour from the bytes +0x1c, fading from +0x20 over +0x28 ms from +0x24
    const float to_unit = g(0x0083EB30);  // 1/255
    const int32_t fade = at<int32_t>(elem, 0x28);
    int32_t t;
    if (fade > 0 && (t = Wrap(title_global<uint32_t>(0x0097253C) - at<uint32_t>(elem, 0x24))) < fade && t >= 0) {
        const float frac = float(t) / float(fade);
        for (uint32_t i = 0; i < 4; i++) {
            const int32_t to = at<uint8_t>(elem, 0x1C + i), from = at<uint8_t>(elem, 0x20 + i);
            const float moved = float(to - from) * frac;
            const float c = moved + float(from);
            at<float>(layout, 0x30 + i * 4) = c * to_unit;
        }
    } else {
        for (uint32_t i = 0; i < 4; i++) at<float>(layout, 0x30 + i * 4) = float(at<uint8_t>(elem, 0x1C + i)) * to_unit;
    }
}

// a clock element (types 8 and 9): its material (+0x38) as the face, and "<material name>needle" turned by the timer
// (a full turn per +0x60 ms, else 65536 / 1.09227 ms), sized like a material element and aligned by +0x18
void CG_DrawHudElemClock(uint32_t elem, uint32_t layout) {
    const uint32_t material = at<uint32_t>(elem, 0x38);
    if (!material) return;
    GuestArray<char, 0x80> name({});
    char* n = static_cast<char*>(kernel::HostPtr(name.addr()));
    const char* source = static_cast<const char*>(kernel::HostPtr(material + 0x58));
    uint32_t len = 0;
    while ((n[len] = source[len]) != 0) len++;
    std::memcpy(n + len, kernel::HostPtr(0x0083993C), 7);  // "needle"
    const uint32_t needle = CallReg(&X86Context::edx, name.addr(), kRegisterShader, {});
    const float value = float(HudElem_GetTimerValue(elem));
    const int32_t period = at<int32_t>(elem, 0x60);
    int32_t turn;
    if (period) {
        const float turns = value * g(0x0083EBCC) / float(period);
        turn = sse_cvtt(turns * g(0x0083EBD8)) & 0xFFFF;
    } else {
        turn = sse_cvtt(value * g(0x0083F06C)) & 0xFFFF;
    }
    const float angle = float(turn) * g(0x0083EBD4);
    const float w = HudElemScaledSize(elem, 0x30, 0x3C, layout);
    const float h = HudElemScaledSize(elem, 0x34, 0x40, layout);
    const float x = at<float>(layout, 0x00), top = at<float>(layout, 0x04), box_h = at<float>(layout, 0x0C);
    float y;
    switch (at<int32_t>(elem, 0x18)) {
    case 0: y = top; break;
    case 1: {
        const float space = (box_h - h) * g(0x0083EB24);
        y = space + top;
        break;
    }
    case 2: y = (box_h + top) - h; break;
    default: y = 0.0f; break;
    }
    const uint32_t set_color = title_global<uint32_t>(kSetColorFn);
    Call(set_color, {layout + 0x30});
    const float xs = g(0x009758B8), ys = g(0x009758BC);
    Call(title_global<uint32_t>(kStretchPicFn), {Bits(xs * x), Bits(ys * y), Bits(xs * w), Bits(ys * h), 0, 0,
                                                 Bits(1.0f), Bits(1.0f), material});
    t_ctx->xmm[0].f[0] = angle;  // CG_DrawRotatedPic takes the angle in xmm0
    Call(kDrawRotatedPic, {Bits(x), Bits(y), Bits(w), Bits(h), needle});
    Call(set_color, {0});
}

// one script HUD element on screen: its layout (CG_DrawHudElemText), then the label and the value text, its material
// or its clock; an element at sort -777 ([0x0083ebb4]) also turns the loading icon while the game is not paused
void CG_DrawHudElem(uint32_t elem) {
    GuestArray<uint8_t, 0x2040> frame({});  // the layout (0x40 bytes), then the text buffer (0x2000)
    const uint32_t layout = frame.addr(), buffer = frame.addr() + 0x40;
    CG_DrawHudElemText(layout, elem, buffer, 0x2000);
    const auto aligned_text = [&](uint32_t text) {  // CG_DrawHudElemAlignedText(eax layout, text, elem)
        CallRegs(kAlignedText, {{&X86Context::eax, layout}, {&X86Context::esi, elem}, {&X86Context::ebx, elem}},
                 {text, elem});
    };
    const uint32_t label = at<uint32_t>(layout, 0x10);
    if (at<char>(label, 0)) {
        aligned_text(label);
        at<float>(layout, 0x00) = at<float>(layout, 0x00) + at<float>(layout, 0x14);
    }
    switch (at<int32_t>(elem, 0)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        if (at<char>(at<uint32_t>(layout, 0x18), 0)) aligned_text(at<uint32_t>(layout, 0x18));
        break;
    case 3:  // CG_DrawHudElemMaterial(esi elem, ebx layout)
        CallRegs(kDrawMaterial, {{&X86Context::esi, elem}, {&X86Context::ebx, layout}}, {});
        break;
    case 8:
    case 9: CG_DrawHudElemClock(elem, layout); break;
    default: break;
    }
    const uint32_t paused = Call(kCvarGet, {0x0082CA00, 0x0082E098, 0});  // "cl_paused", "0"
    if (at<float>(elem, 0x6C) == g(0x0083EBB4) && !at<uint32_t>(paused, 0x20)) Call(kLoadingIcon, {0});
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

// a HUD component's colour (the manager's components from +8, the component's SetColor, virtual +0x70) from the
// four colours green, green-yellow (0x7d blue), cyan and blue by index; an index out of 0..3 takes blue. eax: as the
// component's SetColor leaves it (the component, 0, without one)
uint32_t HudManager_SetComponentColor(uint32_t manager, uint32_t component, int32_t color) {
    static constexpr uint32_t kColors[4] = {0xFF00FF00, 0xFF7DFF00, 0xFFFFFF00, 0xFFFF0000};  // RGBA bytes
    const uint32_t comp = at<uint32_t>(manager, 0x08 + component * 4);
    if (comp == 0) return 0;
    const uint32_t rgba = color >= 0 && color <= 3 ? kColors[color] : kColors[3];
    return CallReg(&X86Context::ecx, comp, at<uint32_t>(at<uint32_t>(comp, 0), 0x70), {rgba});
}

// the tank shells count's frame: while shown (+4) with an element (+8), the "tankshells" ammo (the game's ammo lookup,
// the interface 0x0095f49c +0x84, for the player 0x0095f8c8, by a script string made of 0x0082dd9c) and, when there
// is one, its count (+0x798) into +0x10
void HudCompTankShells_Update(uint32_t self) {
    if (at<uint8_t>(self, 4) == 0 || at<uint32_t>(self, 8) == 0) return;
    GuestArray<uint32_t, 1> name({0});
    CallReg(&X86Context::ecx, name.addr(), 0x0011EB50, {0x0082DD9C});  // ScriptString(text)
    const uint32_t player = title_global<uint32_t>(0x0095F8C8);
    const uint32_t ammo = CallReg(&X86Context::ecx, name.addr(), at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x84),
                                  {name.addr(), player, 0, 0, 0});
    CallReg(&X86Context::ecx, name.addr(), 0x0011D640, {});  // ScriptString_Release
    if (ammo != 0) at<uint8_t>(self, 0x10) = uint8_t(Call(at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x798), {ammo}));
}

// a scalar SSE load (movss from memory): the value in lane 0, the other lanes cleared
static X86Xmm SsLoad(uint32_t va) {
    X86Xmm r;
    r.u[0] = title_global<uint32_t>(va), r.u[1] = r.u[2] = r.u[3] = 0;
    return r;
}

// the compass marker's pulse (this: +0x10 its scale, +0x14 its phase, +0x18 on) from its start time (xmm2): the pulse
// count (0x0094bd2c) and length in ms (0x0094ac44) give the step; while cg.time (0x0097253c) is within the length after
// a start above -1 (0x0083eb34), the time since the start is reduced step by step, the phase is the rest over the
// step, the scale rises to 1 (0x0083eb20) by twice (0x0083eba8) the phase up to a half (0x0083eb24) and falls after it,
// and a phase past the first step is halved. eax: the steps taken (or the count); edx: the length; xmm0..xmm3 as the
// game's code leaves them
void HudCompCompass_UpdateMarkerPulse(uint32_t self) {
    X86Context& ctx = *t_ctx;
    X86Xmm &x0 = ctx.xmm[0], &x1 = ctx.xmm[1], &x2 = ctx.xmm[2], &x3 = ctx.xmm[3];
    at<uint8_t>(self, 0x18) = 0;
    const int32_t count = title_global<int32_t>(0x0094BD2C);
    ctx.eax = uint32_t(count);
    if (count <= 0) return;
    const int32_t length = title_global<int32_t>(0x0094AC44);
    ctx.edx = uint32_t(length);
    if (length <= 0) return;
    x0 = SsLoad(0x0083EB34);
    const float start = x2.f[0];
    if (x0.f[0] >= start) return;
    x0.f[0] = float(title_global<int32_t>(0x0097253C));
    x1.f[0] = float(length);
    x3 = x1;
    x3.f[0] = x3.f[0] + start;
    if (x0.f[0] >= x3.f[0]) return;
    x3.f[0] = float(count);
    x1.f[0] = x1.f[0] / x3.f[0];
    x0.f[0] = x0.f[0] - start;
    uint32_t steps = 0;
    while (x0.f[0] > x1.f[0]) {
        x0.f[0] = x0.f[0] - x1.f[0];
        steps++;
    }
    x0.f[0] = x0.f[0] / x1.f[0];
    x1 = SsLoad(0x0083EB24);
    x2 = x0;
    if (x0.f[0] > x1.f[0]) {
        x3 = SsLoad(0x0083EB20);
        x2.f[0] = x2.f[0] - x1.f[0];
        x2.f[0] = x2.f[0] * g(0x0083EBA8);
        x3.f[0] = x3.f[0] - x2.f[0];
        at<float>(self, 0x10) = x3.f[0];
    } else {
        x2.f[0] = x2.f[0] * g(0x0083EBA8);
        at<float>(self, 0x10) = x2.f[0];
    }
    at<float>(self, 0x14) = x0.f[0];
    if (steps != 0) {
        x0.f[0] = x0.f[0] * x1.f[0];
        at<float>(self, 0x14) = x0.f[0];
    }
    at<uint8_t>(self, 0x18) = 1;
    ctx.eax = steps;
}

// a method of the compass's frame (+0x10) that answers on the x87 stack (+0x9c its centre x, +0xa0 its centre y)
static double FrameCentre(uint32_t compass, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = at<uint32_t>(compass, 0x10);
    CallReg(&X86Context::ecx, frame, at<uint32_t>(at<uint32_t>(frame, 0), slot), {});
    const double v = X87_ST(0);
    x87_pop(ctx);
    return v;
}

// a compass marker (+0 x, +4 y, +8 alpha, +0xc shown) placed for a distance and an angle in degrees: the distance
// clamped between the far (0x00949080) and near (0x00947cd0) cvars gives the alpha (1 at near to 0x009486f0 at
// far), clamped between near and the inner cvar (0x00949620) the radius (0x0094ab20 to 1, times 0x0094bc08 and
// 0x0083f020); the marker sits about the frame's centre along the angle, x scaled by 0.75 (0x0083eb58) in
// widescreen (0x00948f64), a scale the game keeps in the angle's argument slot (angle_slot, when there is one).
// With pulse set, the pulse is updated from its start time. The cvars are read as truncated integers
void HudCompCompass_PlaceMarker(uint32_t compass, uint32_t marker, float distance, float angle, float pulse_start,
                                uint8_t pulse, uint32_t angle_slot) {
    X86Context& ctx = *t_ctx;
    const int32_t far_limit = sse_cvtt(g(0x00949080));
    const int32_t near_limit = sse_cvtt(g(0x00947CD0));
    const int32_t inner_limit = sse_cvtt(g(0x00949620));
    const int32_t inner_scale = sse_cvtt(g(0x0094AB20));
    const int32_t far_alpha = sse_cvtt(g(0x009486F0));
    float clamped = distance;
    if (distance > float(far_limit))
        clamped = float(far_limit);
    else if (float(near_limit) > distance)
        clamped = float(near_limit);
    const float one = g(0x0083EB20);
    const float alpha_range = float(Wrap(uint32_t(far_limit) - uint32_t(near_limit)));
    float alpha = 0.0f;
    if (!(alpha_range == 0.0f)) {
        alpha = clamped - float(near_limit);
        alpha = alpha / alpha_range;
        alpha = alpha * (float(far_alpha) - one);
        alpha = alpha + one;
    }
    float near_clamped = distance;
    if (distance > float(near_limit))
        near_clamped = float(near_limit);
    else if (float(inner_limit) > distance)
        near_clamped = float(inner_limit);
    const float radius_range = float(Wrap(uint32_t(near_limit) - uint32_t(inner_limit)));
    float radius = 0.0f;
    if (!(radius_range == 0.0f)) {
        const float inner = float(inner_scale);
        radius = near_clamped - float(inner_limit);
        radius = radius / radius_range;
        radius = radius * (one - inner);
        radius = radius + inner;
        radius = radius * g(0x0094BC08);
        radius = radius * g(0x0083F020);
    }
    float radians = angle * g(0x0083ED00);
    radians = radians * g(0x0083ECFC);
    GuestArray<float, 2> sc({0.0f, 0.0f});
    CallRegs(0x000110F0, {{&X86Context::eax, sc.addr()}, {&X86Context::ecx, sc.addr() + 4}}, {Bits(radians)});
    const float sine = at<float>(sc.addr(), 0), cosine = at<float>(sc.addr(), 4);
    const float scale = title_global<uint32_t>(0x00948F64) != 0 ? g(0x0083EB58) : one;
    if (angle_slot) kernel::G<float>(angle_slot) = scale;
    const double cx = FrameCentre(compass, 0x9C);
    at<float>(marker, 0) = float(X87(cx - X87(X87(double(scale) * double(sine)) * double(radius))));
    const double cy = FrameCentre(compass, 0xA0);
    at<float>(marker, 8) = alpha;
    at<uint8_t>(marker, 0xC) = 1;
    at<float>(marker, 4) = float(X87(cy - X87(double(cosine) * double(radius))));
    if (pulse != 0) {
        ctx.xmm[2].f[0] = pulse_start;
        HudCompCompass_UpdateMarkerPulse(marker);
    }
}

// the compass's objective markers (this +0x1210, 0x1c bytes each): each active objective (0x009730c8, 16 of 0x98
// bytes: state 4, a position not all zero) but the one hidden (+0x13d0 on, +0x13d2 its index) is placed by its yaw
// from the view origin (0x00972bb0) less the compass's reference yaw (this +0x38 with 0x00948db4 set, else the
// view's 0x00972bf4), in 1/65536 turns, and its flat distance (through __CIsqrt), pulsing from its start time
// (+0x10); +0x19 set when it lies above (height past 0x0094aa00), +0x1a when below (under 0x00948660)
void HudCompCompass_UpdateObjectives(uint32_t compass) {
    X86Context& ctx = *t_ctx;
    for (int32_t i = 0; i < 16; i++) {
        const uint32_t objective = 0x009730C8 + uint32_t(i) * 0x98;
        const uint32_t marker = compass + 0x1210 + uint32_t(i) * 0x1C;
        at<uint8_t>(marker, 0xC) = 0;
        if (at<int32_t>(objective, 0) != 4) continue;
        if (at<int16_t>(compass, 0x13D0) != 0 && int32_t(at<int16_t>(compass, 0x13D2)) == i) continue;
        if (at<float>(objective, 4) == 0.0f && at<float>(objective, 8) == 0.0f && at<float>(objective, 0xC) == 0.0f) continue;
        GuestArray<float, 3> delta({at<float>(objective, 4) - g(0x00972BB0), at<float>(objective, 8) - g(0x00972BB4), 0.0f});
        const float height = at<float>(objective, 0xC) - g(0x00972BB8);
        const float reference = title_global<uint32_t>(0x00948DB4) != 0 ? at<float>(compass, 0x38) : g(0x00972BF4);
        CallReg(&X86Context::ecx, delta.addr(), 0x002A1830, {});
        float yaw = ctx.xmm[0].f[0] - reference;
        yaw = yaw * g(0x0083EBD8);
        const uint32_t turns = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
        const float angle = float(X87(double(float(int32_t(turns))) * double(g(0x0083EBD4))));
        const double dx = double(at<float>(delta.addr(), 0)), dy = double(at<float>(delta.addr(), 4));
        double sum = X87(X87(dy * dy) + X87(dx * dx));
        sum = X87(sum + X87(double(g(0x0083EAFC)) * double(g(0x0083EAFC))));
        x87_push(ctx, double(float(sum)));
        Call(0x0033ACF4, {});
        const float distance = float(X87_ST(0));
        x87_pop(ctx);
        const float pulse_start = float(at<int32_t>(objective, 0x10));
        HudCompCompass_PlaceMarker(compass, marker, distance, angle, pulse_start, 1, 0);
        at<uint8_t>(marker, 0x19) = 0;
        at<uint8_t>(marker, 0x1A) = 0;
        if (height > g(0x0094AA00))
            at<uint8_t>(marker, 0x19) = 1;
        else if (g(0x00948660) > height)
            at<uint8_t>(marker, 0x1A) = 1;
    }
}

// the stance icon (this: +0x04 shown, +0x0c its three pictures 8 bytes apart, +0x24 the stance, +0x28 the time it
// changed, +0x2c the last flags, +0x30 fading): the stance from the player's flags (0x0097257c & 0x10003: 1 prone 2,
// 2 crouched 1, else standing 0), the change time reset to cg.time (0x0097253c) when the flags change or it lies
// ahead; for a second after a change the stance's picture faded by its virtual +0x78 (the ms left times 0.001 and
// 0.8, 0x0083eb4c and 0x0083ebc0). eax, ecx and edx as the game's code leaves them where no call follows
void HudCompStance_Update(uint32_t self) {
    X86Context& ctx = *t_ctx;
    if (at<uint8_t>(self, 0x04) == 0) {
        ctx.eax &= ~0xFFu;
        ctx.ecx = 0;
        return;
    }
    const int32_t now = title_global<int32_t>(0x0097253C);
    if (at<int32_t>(self, 0x28) > now || at<uint32_t>(self, 0x2C) != (title_global<uint32_t>(0x0097257C) & 0x10003))
        at<int32_t>(self, 0x28) = now;
    const uint32_t flags = title_global<uint32_t>(0x0097257C) & 0x10003;
    at<uint32_t>(self, 0x2C) = flags;
    at<uint32_t>(self, 0x24) = (flags & 1) ? 2 : (flags & 2) ? 1 : 0;
    const uint32_t changed = at<uint32_t>(self, 0x28);
    const uint32_t time = title_global<uint32_t>(0x0097253C);
    if (Wrap(changed + 1000) <= Wrap(time)) {
        at<uint8_t>(self, 0x30) = 0;
        ctx.eax = changed, ctx.ecx = 0, ctx.edx = time;
        return;
    }
    const uint32_t picture = at<uint32_t>(self, 0x0C + at<uint32_t>(self, 0x24) * 8);
    float fade = float(Wrap(changed - time + 1000));
    fade = fade * g(0x0083EB4C);
    fade = fade * g(0x0083EBC0);
    ctx.xmm[0].f[0] = fade;
    ctx.eax = CallReg(&X86Context::ecx, picture, at<uint32_t>(at<uint32_t>(picture, 0), 0x78), {Bits(fade)});
    at<uint8_t>(self, 0x30) = 1;
}

// the HUD manager's components (this +0x04 ... +0x40) shown (1) or hidden (0) in the order given, each by its virtual
// +0x14 (the game loads the virtual tables into eax and edx in turn); after the first, the compass (+0x04) gets its
// +0x3c flag. eax: the last call's answer
// one show or hide call: the virtual table in eax, or in edx with eax still the previous call's answer
static uint32_t ShowCall(uint32_t comp, uint32_t vtable, bool in_edx, uint32_t previous, uint32_t show) {
    if (in_edx)
        return CallRegs(at<uint32_t>(vtable, 0x14),
                        {{&X86Context::ecx, comp}, {&X86Context::edx, vtable}, {&X86Context::eax, previous}}, {show});
    return CallRegs(at<uint32_t>(vtable, 0x14), {{&X86Context::ecx, comp}, {&X86Context::eax, vtable}}, {show});
}
struct ShowEntry {
    uint32_t offset, show;
};
static uint32_t HudManager_ShowComponents(uint32_t self, uint8_t compass_flag, std::initializer_list<ShowEntry> list) {
    uint32_t r = 0, i = 0;
    for (const ShowEntry& e : list) {
        const uint32_t comp = at<uint32_t>(self, e.offset);
        const uint32_t vtable = at<uint32_t>(comp, 0);
        r = ShowCall(comp, vtable, i % 2 != 0, r, e.show);
        if (i++ == 0) at<uint8_t>(at<uint32_t>(self, 0x04), 0x3C) = compass_flag;
    }
    return r;
}

// the second layout: the compass (its flag set) and +0x08, +0x0c, +0x18, +0x1c, +0x20 shown, the rest hidden
uint32_t HudManager_Layout2(uint32_t self) {
    return HudManager_ShowComponents(self, 1, {{0x04, 1}, {0x08, 1}, {0x0C, 1}, {0x10, 0}, {0x14, 0}, {0x18, 1}, {0x1C, 1},
                                               {0x20, 1}, {0x28, 0}, {0x2C, 0}, {0x30, 0}, {0x34, 0}, {0x38, 0}});
}

// every component hidden (the compass' flag cleared)
uint32_t HudManager_HideAll(uint32_t self) {
    return HudManager_ShowComponents(self, 0, {{0x04, 0}, {0x08, 0}, {0x0C, 0}, {0x10, 0}, {0x14, 0}, {0x18, 0}, {0x1C, 0},
                                               {0x20, 0}, {0x28, 0}, {0x2C, 0}, {0x30, 0}, {0x34, 0}, {0x38, 0}, {0x40, 0}});
}

// the default layout: the compass (its flag cleared) and +0x08 ... +0x18, +0x30, +0x34 shown, the rest hidden, +0x40
// hidden and shown again
uint32_t HudManager_LayoutDefault(uint32_t self) {
    return HudManager_ShowComponents(self, 0, {{0x04, 1}, {0x08, 1}, {0x0C, 1}, {0x10, 1}, {0x14, 1}, {0x18, 1}, {0x1C, 0},
                                               {0x20, 0}, {0x28, 0}, {0x2C, 0}, {0x30, 1}, {0x34, 1}, {0x38, 0}, {0x40, 0},
                                               {0x40, 1}});
}

// the HUD manager's layout (this +0x5c) set to mode when it changes: 0 the default layout, 1 everything hidden, 2 the
// second layout, 3 the third (below); other modes only stored. eax: the
// mode, or the layout call's answer
uint32_t HudManager_SetLayoutMode(uint32_t self, uint32_t mode) {
    if (mode == at<uint32_t>(self, 0x5C)) return mode;
    at<uint32_t>(self, 0x5C) = mode;
    switch (mode) {
    case 0: return HudManager_LayoutDefault(self);
    case 1: return HudManager_HideAll(self);
    case 2: return HudManager_Layout2(self);
    case 3: {
        // the game's code at 0x003246c0 (reached only by this jump, so not a function of its own): the default layout,
        // then the components +0x08, +0x0c, +0x30, +0x34 hidden and +0x28, +0x2c, +0x38 shown
        HudManager_LayoutDefault(self);
        uint32_t r = 0, i = 0;
        for (const ShowEntry& e : {ShowEntry{0x08, 0}, {0x0C, 0}, {0x28, 1}, {0x2C, 1}, {0x30, 0}, {0x34, 0}, {0x38, 1}}) {
            const uint32_t comp = at<uint32_t>(self, e.offset);
            const uint32_t vtable = at<uint32_t>(comp, 0);  // the game loads it into eax and edx in turn
            r = ShowCall(comp, vtable, i++ % 2 != 0, r, e.show);
        }
        return r;
    }
    default: return mode;
    }
}

// the weapon name text's style (this +0x0c, its virtual +0x3c): white (four 0xff bytes, four times over), font 7,
// scale 10, the shader 0x0082dde0 and the vectors (0, 0, 0, 1), (0, 0, 0, 1), (0, 1, 1, 0), all in the game's frame
// below the return address (esp, at entry) since the call takes their addresses. eax: the call's answer
uint32_t HudCompWeaponName_Setup(uint32_t self, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = esp - 0x40;
    const uint32_t zero = 0, one = title_global<uint32_t>(0x0083EB20);
    const uint32_t vectors[12] = {zero, zero, zero, one, zero, zero, zero, one, zero, one, one, zero};
    for (uint32_t i = 0; i < 12; i++) title_global<uint32_t>(frame + 0x10 + i * 4) = vectors[i];
    for (uint32_t i = 0; i < 16; i++) title_global<uint8_t>(frame + i) = 0xFF;
    ctx.xmm[0] = X86Xmm{};
    ctx.xmm[1] = SsLoad(0x0083EB20);
    const uint32_t text = at<uint32_t>(self, 0x0C);
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = frame;
    const uint32_t vtable = at<uint32_t>(text, 0);
    const uint32_t r = CallRegs(at<uint32_t>(vtable, 0x3C),
                                {{&X86Context::ecx, text}, {&X86Context::eax, vtable}, {&X86Context::edx, frame + 0x10}},
                                {frame + 0x10, frame, 7, 0x41200000, 0x0082DDE0});
    ctx.esp = saved_esp;
    return r;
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

// the layout in eax, the element in ebx; the label buffer and its size on the stack
DECOMP_FUNC(0027F460) {
    decomp::CG_DrawHudElemText(ctx.eax, ctx.ebx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the element in ecx
DECOMP_FUNC(002820F0) {
    decomp::CG_DrawHudElem(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax, its layout in ebx
DECOMP_FUNC(0027F1F0) {
    decomp::CG_DrawHudElemClock(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the manager in esi, the component in edx, the colour index in edi
DECOMP_FUNC(00317AC0) {
    ctx.eax = decomp::HudManager_SetComponentColor(ctx.esi, ctx.edx, int32_t(ctx.edi));
    decomp::ReturnCdecl(ctx);
}

// thiscall: the component in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(00318780) {
    decomp::HudCompTankShells_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// this in ecx, the start time in xmm2
DECOMP_FUNC(003111A0) {
    decomp::HudCompCompass_UpdateMarkerPulse(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, one stack argument (unused) that the callee removes
DECOMP_FUNC(003116F0) {
    decomp::HudCompStance_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}

// this in ecx, the mode in eax
DECOMP_FUNC(0032CE80) {
    ctx.eax = decomp::HudManager_SetLayoutMode(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// this in ecx, one stack argument (unused) that the callee removes; its frame from the entry esp
DECOMP_FUNC(00318B30) {
    ctx.eax = decomp::HudCompWeaponName_Setup(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 4;
}

// this in esi
DECOMP_FUNC(00319C20) {
    ctx.eax = decomp::HudManager_Layout2(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(00319CB0) {
    ctx.eax = decomp::HudManager_HideAll(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(00319D50) {
    ctx.eax = decomp::HudManager_LayoutDefault(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// The HUD's destructors: each component's children (HUD elements and texts, each with a vtable whose first slot is
// its deleting destructor) deleted with flag 1, the component's own vtable set and finally the base HudComponent's
// (0x8286fc); the deleting destructors free the object (Z_Free, 0x428d0) when bit 0 of their flags is set.
namespace decomp {
namespace {

constexpr uint32_t kZFree = 0x000428D0;          // Z_Free(pointer)
constexpr uint32_t kHudComponentVtable = 0x008286FC;

// a child's deleting destructor (its vtable slot 0) with flag 1, when there is a child; the game loads the vtable
// into eax or edx in turn
void DeleteChild(uint32_t child, bool vtable_in_edx) {
    if (child == 0) return;
    const uint32_t vtable = at<uint32_t>(child, 0);
    CallRegs(at<uint32_t>(vtable, 0),
             {{&X86Context::ecx, child}, {vtable_in_edx ? &X86Context::edx : &X86Context::eax, vtable}}, {1});
}

// the children at the given offsets deleted in order, the vtable in eax, edx, eax, ...
void DeleteChildren(uint32_t self, std::initializer_list<uint32_t> offsets) {
    bool in_edx = false;
    for (const uint32_t off : offsets) {
        DeleteChild(at<uint32_t>(self, off), in_edx);
        in_edx = !in_edx;
    }
}

// the object freed when bit 0 of the flags is set; the object back in eax
uint32_t DeleteIfFlagged(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kZFree, {self});
    return self;
}

// a component deleted: its vtable, its children, the base vtable, the object freed by the flags
uint32_t HudComp_DeletingDtor(uint32_t self, uint32_t flags, uint32_t vtable, std::initializer_list<uint32_t> children) {
    at<uint32_t>(self, 0) = vtable;
    DeleteChildren(self, children);
    at<uint32_t>(self, 0) = kHudComponentVtable;
    return DeleteIfFlagged(self, flags);
}

// HudCompCompass_Dtor (and HudCompGrenadeCook_Dtor below; eax not kept by either, their one caller sets it): the
// compass's eight pictures deleted (+0x14, +0x18, +0x2c, +0x30, +0x20, +0x24, +0x28, +0x1c)
void HudCompCompass_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082884C;
    DeleteChildren(self, {0x14, 0x18, 0x2C, 0x30, 0x20, 0x24, 0x28, 0x1C});
    at<uint32_t>(self, 0) = kHudComponentVtable;
}

// HudCompGrenadeCook_Dtor: the six pictures at +0x08.. (the vtable always in eax) and the text at +0x20 deleted
void HudCompGrenadeCook_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5BC;
    for (uint32_t i = 0; i < 6; i++) DeleteChild(at<uint32_t>(self, 0x08 + i * 4), false);
    DeleteChild(at<uint32_t>(self, 0x20), true);
    at<uint32_t>(self, 0) = kHudComponentVtable;
}

// HudManager_Dtor: the manager's fifteen components deleted (+0x04 to +0x38, then +0x40, +0x3c) and its three
// arrays (+0x48, +0x4c, +0x50) freed (eax not kept: no caller reads it)
void HudManager_Dtor(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5D8;
    DeleteChildren(self, {0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x40, 0x3C});
    Call(kZFree, {at<uint32_t>(self, 0x48)});
    Call(kZFree, {at<uint32_t>(self, 0x4C)});
    Call(kZFree, {at<uint32_t>(self, 0x50)});
}

}  // namespace
}  // namespace decomp

// the deleting destructors: this in ecx, the flags on the stack (ret 4); the object back in eax
#define HUD_DELETING_DTOR(addr, vtable, ...)                                                                \
    DECOMP_FUNC(addr) {                                                                                     \
        ctx.eax = decomp::HudComp_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), vtable, {__VA_ARGS__});       \
        ctx.esp += 4 + 4;                                                                                   \
    }

HUD_DELETING_DTOR(00011FD0, 0x008290A8, 0x14)              // HudCompHealth
HUD_DELETING_DTOR(00012010, 0x00828DDC, 0x0C, 0x10)        // HudCompAmmo
HUD_DELETING_DTOR(00012050, 0x008287E4, 0x10, 0x08, 0x0C)  // HudCompGrenades
HUD_DELETING_DTOR(000120A0, 0x00829D28, 0x08, 0x0C)        // HudCompWeaponName
HUD_DELETING_DTOR(000120E0, 0x00829D0C, 0x218)             // HudCompHint

// HudCompTankShells: no children
DECOMP_FUNC(00012400) {
    ctx.eax = decomp::HudComp_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x008286FC, {});
    ctx.esp += 4 + 4;
}

// HudManager: HudManager_Dtor, then freed by the flags
DECOMP_FUNC(000123B0) {
    decomp::HudManager_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// HudCompGrenadeCook: its destructor (this in edi), then freed by the flags
DECOMP_FUNC(00012420) {
    decomp::HudCompGrenadeCook_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// HudCompCompass: its destructor (this in esi), then freed by the flags
DECOMP_FUNC(00012440) {
    decomp::HudCompCompass_Dtor(ctx.ecx);
    ctx.eax = decomp::DeleteIfFlagged(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// this in esi
DECOMP_FUNC(00318380) {
    decomp::HudCompCompass_Dtor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// this in edi
DECOMP_FUNC(00318F30) {
    decomp::HudCompGrenadeCook_Dtor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// this in ecx
DECOMP_FUNC(00319F20) {
    decomp::HudManager_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the compass in ebx, the marker in esi, the distance in xmm0; the angle, pulse start and pulse flag on the stack
// (ret 0x0c)
DECOMP_FUNC(00337810) {
    decomp::HudCompCompass_PlaceMarker(ctx.ebx, ctx.esi, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1),
                                       uint8_t(decomp::Arg(ctx, 2)), ctx.esp + 4);
    ctx.esp += 4 + 0x0C;
}

// the compass in eax
DECOMP_FUNC(003379B0) {
    decomp::HudCompCompass_UpdateObjectives(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
