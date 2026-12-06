// Small client game pieces, decompiled: the view direction icon drawn on the screen and a controller rumble stopped.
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

// the rumble in eax, the id on the stack (ret 4); eax 0 after
DECOMP_FUNC(00298CA0) {
    decomp::Rumble_Stop(ctx.eax, decomp::Arg(ctx, 0));
    ctx.eax = 0;
    ctx.esp += 4 + 4;
}
