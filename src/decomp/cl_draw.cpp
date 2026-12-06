// The client's small screen draws, decompiled: a console character, the loading icon, the front end's pillarbox
// bars, and the console's typed characters filtered.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A front-end quad is a 0x64-byte record on the stack: set up (0x5ddb0), placed (0x5ded0: x0, y0, x1, y1), given a
// texture (0x5de20), colour (0x5deb0), alpha (0x5df20) or blend mode (0x5de40), then drawn (0x5e270).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kQuadInit = 0x0005DDB0;
constexpr uint32_t kQuadRect = 0x0005DED0;
constexpr uint32_t kQuadTexture = 0x0005DE20;
constexpr uint32_t kQuadBlend = 0x0005DE40;
constexpr uint32_t kQuadColor = 0x0005DEB0;
constexpr uint32_t kQuadAlpha = 0x0005DF20;
constexpr uint32_t kQuadDraw = 0x0005E270;

// SCR_DrawSmallChar (the character in ecx; x and y in the 640x480 console grid on the stack): white, 8 wide and a
// third of the scale high, the virtual screen (0x92bf3c by 0x92bf40) scaled to 640x480, y moved down 16; the
// character's text made with va("%c") and drawn by the renderer's stretched text (0x928578). The width and height
// are stored over the two argument slots, as the game's code does
uint32_t SCR_DrawSmallChar(uint32_t ch) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t x_slot = entry - 0x14, y_slot = entry - 0x18, color = entry - 0x10;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(color + i * 4, title_global<uint32_t>(0x0083EB20));
    const float width = float(title_global<int32_t>(0x0092BF3C));
    const float height = float(title_global<int32_t>(0x0092BF40));
    const float sx = g(0x0083EC0C) / width;
    const float x = float(int32_t(kernel::R32(entry + 4))) * sx;
    const float w = sx * g(0x0083ED78);
    kernel::G<float>(x_slot) = x;
    kernel::G<float>(entry + 4) = w;
    const float sy = g(0x0083EC08) / height;
    float y = float(int32_t(kernel::R32(entry + 8))) + g(0x0083EBB8);
    y = y * sy;
    const float h = sy * g(0x0083ED74);
    kernel::G<float>(y_slot) = y;
    kernel::G<float>(entry + 8) = h;
    c.xmm[0].u[0] = Bits(w), c.xmm[1].u[0] = Bits(h), c.xmm[2].u[0] = Bits(y);  // as the game's code leaves them
    c.esp = entry - 0x18;
    const uint32_t text = Call(0x002A93D0, {0x0083401C, ch});  // va("%c", ch)
    const uint32_t r = Call(title_global<uint32_t>(0x00928578), {Bits(x), Bits(y), 5, Bits(h), color, text, Bits(w), 0, 0});
    c.esp = entry;
    return r;
}

// SCR_DrawLoadingIcon: the loading icon's quad at its rectangle (0x8fef54..60: x0, y0, x1, y1 stored as x1 first),
// the current frame's texture (0x95f5e4 by the frame 0x95f604), blend mode 2, drawn
uint32_t SCR_DrawLoadingIcon() {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t quad = entry - 0x64;
    c.esp = quad;
    Call(kQuadInit, {quad});
    Call(kQuadRect, {quad, title_global<uint32_t>(0x008FEF60), title_global<uint32_t>(0x008FEF58), title_global<uint32_t>(0x008FEF5C),
                     title_global<uint32_t>(0x008FEF54)});
    Call(kQuadTexture, {quad, title_global<uint32_t>(0x0095F5E4 + title_global<uint32_t>(0x0095F604) * 4)});
    Call(kQuadBlend, {quad, 2, 0});
    const uint32_t r = Call(kQuadDraw, {quad});
    c.esp = entry;
    return r;
}

// UI_DrawPillarboxBars (a menu on the stack, ret 4): two black bars, 0 to 80 and 560 to 640, the full height, their
// alpha the menu's picture's (+0xc, vtable +0x28, on the x87 stack) less 100
uint32_t UI_DrawPillarboxBars(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t quad = entry - 0x64;
    ctx.esp = quad;
    Call(kQuadInit, {quad});
    const uint32_t picture = at<uint32_t>(menu, 0xC);
    CallReg(&X86Context::ecx, picture, at<uint32_t>(at<uint32_t>(picture, 0), 0x28), {});
    X87_ST(0) = x87_prec(ctx, X87_ST(0) - double(g(0x0083EB90)));
    const float alpha = float(X87_ST(0));
    x87_pop(ctx);
    Call(kQuadAlpha, {quad, Bits(alpha)});
    Call(kQuadRect, {quad, 0, 0, 0x42A00000, 0x43F00000});
    Call(kQuadColor, {quad, 0xFF000000});
    Call(kQuadDraw, {quad});
    Call(kQuadRect, {quad, 0x440C0000, 0, 0x44200000, 0x43F00000});
    const uint32_t r = Call(kQuadDraw, {quad});
    ctx.esp = entry;
    return r;
}

// CL_CharEventFiltered (the character in eax): the console key's characters (` and ~) dropped; others go to the
// console field (0x92e830, CL_CharEvent with the character in ebx) while the console is open (0x92bdf4 bit 0) or
// no front end is up (0x92bdf0); eax the call's, else as the tests leave it
uint32_t CL_CharEventFiltered(uint32_t ch) {
    if (ch == 0x60 || ch == 0x7E) return ch;
    if ((title_global<uint8_t>(0x0092BDF4) & 1) == 0) {
        const uint32_t fe = title_global<uint32_t>(0x0092BDF0);
        if (fe != 0) return fe;
    }
    return CallRegs(0x002C77D0, {{&X86Context::eax, 0x0092E830}, {&X86Context::ebx, ch}}, {});
}

}  // namespace
}  // namespace decomp

// the character in ecx; x and y on the stack
DECOMP_FUNC(002B2C60) {
    ctx.eax = decomp::SCR_DrawSmallChar(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00292E60) {
    ctx.eax = decomp::SCR_DrawLoadingIcon();
    decomp::ReturnCdecl(ctx);
}

// the menu on the stack (ret 4)
DECOMP_FUNC(00310E10) {
    ctx.eax = decomp::UI_DrawPillarboxBars(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the character in eax
DECOMP_FUNC(002CD090) {
    ctx.eax = decomp::CL_CharEventFiltered(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
