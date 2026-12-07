// The client HUD elements' field setters (the 16 elements at 0x94cc88, 0x7c bytes each, +0 in use): one small
// function per field, each setting it on an element in use and doing nothing otherwise.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: eax the element's address (or what the game left there), ecx the word or byte
// stored, xmm0 the float stored (its upper lanes cleared), as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHudElems = 0x0094CC88;  // the 16 client HUD elements, 0x7c bytes each

// the element of an index (its address; the game skips a 0 result), when it is in use
bool ElemInUse(X86Context& c) {
    c.eax = kernel::R32(c.esp + 4) * 0x7Cu + kHudElems;
    return c.eax != 0 && kernel::R32(c.eax) != 0;
}

}  // namespace

// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    c.ecx = kernel::R32(c.esp + 8);
    kernel::W32(c.eax + off, c.ecx);
}

// HudElem_SetFloat (index, value): the float at off set, through xmm0
void HudElem_SetFloat(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    c.xmm[0].u[0] = kernel::R32(c.esp + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    kernel::W32(c.eax + off, c.xmm[0].u[0]);
}

// HudElem_SetByte (index, value): the byte at off set, through cl
void HudElem_SetByte(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    const uint8_t v = kernel::G<uint8_t>(c.esp + 8);
    c.ecx = (c.ecx & 0xFFFFFF00u) | v;
    kernel::G<uint8_t>(c.eax + off) = v;
}

}  // namespace decomp

// the words at +4, +8, +0x14 and +0x18
DECOMP_FUNC(00015C50) {
    decomp::HudElem_SetWord(ctx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015C90) {
    decomp::HudElem_SetWord(ctx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015CD0) {
    decomp::HudElem_SetWord(ctx, 0x14);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015D10) {
    decomp::HudElem_SetWord(ctx, 0x18);
    decomp::ReturnCdecl(ctx);
}
// +0x6c and the colour (+0xc)
DECOMP_FUNC(00015D50) {
    decomp::HudElem_SetFloat(ctx, 0x6C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015D90) {
    decomp::HudElem_SetFloat(ctx, 0x0C);
    decomp::ReturnCdecl(ctx);
}
// the byte at +0x1f
DECOMP_FUNC(00015DD0) {
    decomp::HudElem_SetByte(ctx, 0x1F);
    decomp::ReturnCdecl(ctx);
}
