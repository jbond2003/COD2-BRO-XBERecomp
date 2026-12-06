// Small client game pieces, decompiled: the view direction icon drawn on the screen, a HUD element's material drawn
// and a controller rumble stopped.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kSetColor = 0x0092852C;        // the renderer's SetColor (a function pointer)
constexpr uint32_t kDrawStretchPic = 0x00928530;  // the renderer's DrawStretchPic (a function pointer)

}  // namespace

// CG_DrawViewDirIcon: while the HUD flags (0x97257C) have 0x1000000 and not 0x2000000, the view direction icon
// (shader 0x975C48) drawn at the view direction's screen position (CG_ProjectViewDirToScreen 0x27FF20) scaled by
// 0x9725D8 and the icon's size (0x9758B8 by 0x9758BC, times 0x83EC84), placed from the screen's centre (0x972B98,
// 0x972B9C less the size, by 0x83EB24) and its corner (0x972B90, 0x972B94)
void CG_DrawViewDirIcon() {
    const uint32_t flags = title_global<uint32_t>(0x0097257C);
    const float scale = g(0x009725D8);
    if (!(flags & 0x1000000) || (flags & 0x2000000)) return;
    GuestArray<float, 2> pos({0.0f, 0.0f});  // y, x
    CallRegs(0x0027FF20, {{&X86Context::esi, pos.addr()}, {&X86Context::edi, pos.addr() + 4}}, {});
    const float size_x = g(0x009758B8), size_y = g(0x009758BC);
    float x = at<float>(pos.addr(), 4) * scale;
    x = x * size_x;
    float y = at<float>(pos.addr(), 0) * scale;
    y = y * size_y;
    const float w = size_x * g(0x0083EC84);
    const float h = size_y * g(0x0083EC84);
    Call(title_global<uint32_t>(kSetColor), {0});
    const float half = g(0x0083EB24);
    float sy = float(title_global<int32_t>(0x00972B9C)) - h;
    sy = sy * half;
    sy = sy + float(title_global<int32_t>(0x00972B94));
    sy = sy + y;
    float sx = float(title_global<int32_t>(0x00972B98)) - w;
    sx = sx * half;
    sx = sx + float(title_global<int32_t>(0x00972B90));
    sx = sx + x;
    Call(title_global<uint32_t>(kDrawStretchPic), {Bits(sx), Bits(sy), Bits(w), Bits(h), 0, 0, 0x3F800000,
                                                   0x3F800000, title_global<uint32_t>(0x00975C48)});
}

// a HUD element's size from its start (+0x3c or +0x40) to its end (+0x30 or +0x34) over the scale time (+0x48 ms
// from +0x44); a size of 0 is the draw info's default (+0x28)
float ElemSize(uint32_t elem, uint32_t draw, uint32_t to_field, uint32_t from_field, int32_t now) {
    const int32_t to_i = at<int32_t>(elem, to_field);
    const float to = to_i != 0 ? float(to_i) : at<float>(draw, 0x28);
    const int32_t duration = at<int32_t>(elem, 0x48);
    const int32_t t = Wrap(uint32_t(now) - at<uint32_t>(elem, 0x44));
    if (duration <= 0 || t >= duration) return to;
    const int32_t from_i = at<int32_t>(elem, from_field);
    const float from = from_i != 0 ? float(from_i) : at<float>(draw, 0x28);
    float f = g(0x0083EB20) / float(duration);
    f = f * float(t);
    f = f * (to - from);
    return f + from;
}

// CG_DrawHudElemMaterial: a HUD element's material (+0x38) drawn, unless hidden by 0x93FCD8 or without one: its
// width and height scaled in over time (ElemSize), x from the draw info's left (+4) and width (+0xc) by the
// alignment (+0x18: 0 left, 1 centre, 2 right, else 0; the game places by the height), its colour (+0x30);
// rotated (0x27CF40, the angle +0x78 in xmm0) unless the angle is exactly 0x83EAFC (0x2779E0, the material in eax)
void CG_DrawHudElemMaterial(uint32_t elem, uint32_t draw) {
    if (at<uint32_t>(title_global<uint32_t>(0x0093FCD8), 0x20) != 0 || at<uint32_t>(elem, 0x38) == 0) return;
    const int32_t now = title_global<int32_t>(0x0097253C);
    const float width = ElemSize(elem, draw, 0x30, 0x3C, now);
    const float height = ElemSize(elem, draw, 0x34, 0x40, now);
    float x;
    switch (at<int32_t>(elem, 0x18)) {
    case 0: x = at<float>(draw, 4); break;
    case 1: x = (at<float>(draw, 0xC) - height) * g(0x0083EB24); x = x + at<float>(draw, 4); break;
    case 2: x = at<float>(draw, 0xC) + at<float>(draw, 4); x = x - height; break;
    default: x = 0.0f; break;
    }
    Call(title_global<uint32_t>(kSetColor), {draw + 0x30});
    const float angle = at<float>(elem, 0x78);
    if (angle == g(0x0083EAFC)) {
        CallEax(0x002779E0, at<uint32_t>(elem, 0x38), {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height)});
    } else {
        t_ctx->xmm[0].u[0] = Bits(angle);
        Call(0x0027CF40, {at<uint32_t>(draw, 0), Bits(x), Bits(width), Bits(height), at<uint32_t>(elem, 0x38)});
    }
    Call(title_global<uint32_t>(kSetColor), {0});
}

// Rumble_Stop: in each of the rumble's two lists (+8 and +0x18: the first node, the list's own end node at +4, the
// count before), the first node of that id (+8) unlinked and counted out, its alias (+0x28) released (0x11D640) and
// the node freed to the pool 0x95F5C8 (0x44910); a node whose next is 0 is the end and is not looked at
void Rumble_Stop(uint32_t rumble, uint32_t id) {
    for (uint32_t list = rumble + 8; list != rumble + 0x28; list += 0x10) {
        uint32_t node = at<uint32_t>(list, 0);
        uint32_t next = node != 0 ? at<uint32_t>(node, 0) : 0;
        if (node == list + 4 || next == 0) continue;
        while (at<uint32_t>(node, 8) != id) {
            node = next;
            next = at<uint32_t>(next, 0);
            if (next == 0) break;
        }
        if (next == 0) continue;
        at<uint32_t>(at<uint32_t>(node, 0), 4) = at<uint32_t>(node, 4);
        at<uint32_t>(at<uint32_t>(node, 4), 0) = at<uint32_t>(node, 0);
        at<uint32_t>(node, 0) = 0;
        at<uint32_t>(node, 4) = 0;
        at<uint32_t>(list, -4u)--;
        CallReg(&X86Context::ecx, node + 0x28, 0x0011D640, {});
        CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F5C8), 0x00044910, {node});
    }
}

}  // namespace decomp

DECOMP_FUNC(002824F0) {
    decomp::CG_DrawViewDirIcon();
    decomp::ReturnCdecl(ctx);
}

// the element in esi, the draw info in ebx
DECOMP_FUNC(0027F040) {
    decomp::CG_DrawHudElemMaterial(ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the rumble in eax, the id on the stack (ret 4); eax 0 after
DECOMP_FUNC(00298CA0) {
    decomp::Rumble_Stop(ctx.eax, decomp::Arg(ctx, 0));
    ctx.eax = 0;
    ctx.esp += 4 + 4;
}
