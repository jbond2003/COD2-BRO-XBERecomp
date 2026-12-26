// ui / ui_menu, agent 3 round 17: small functions (0x30C5B0, 0x30C630, 0x30CC10, 0x30EE80, 0x30F3D0, 0x30F3E0,
// 0x30FA20).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// UI_NoOp_30C5B0 (0030C5B0): an empty function (ret)
void UI_NoOp_30C5B0(X86Context& c) {
    return Ret(c);  // 0030C5B0 ret
}

// UI_RectEquals (0030C630): (eax the rect; three packed words) whether the rect's six shorts equal the arguments'
void UI_RectEquals(X86Context& c) {
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 0030C630 mov cx, word ptr [eax]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.esp + 0x4u))) goto loc_0030C685;  // 0030C638 jnz 0x0030C685
    c.ecx = R32(c.esp + 0x4u);  // 0030C63A mov ecx, [esp+0x04]
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 0030C63E mov dx, word ptr [eax+0x02]
    c.ecx = c.ecx >> 16u;  // 0030C642 shr ecx, 0x10
    if ((c.edx & 0xFFFF) != (c.ecx & 0xFFFF)) goto loc_0030C685;  // 0030C648 jnz 0x0030C685
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x4u)));  // 0030C64A mov cx, word ptr [eax+0x04]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.esp + 0x8u))) goto loc_0030C685;  // 0030C653 jnz 0x0030C685
    c.ecx = R32(c.esp + 0x8u);  // 0030C655 mov ecx, [esp+0x08]
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x6u)));  // 0030C659 mov dx, word ptr [eax+0x06]
    c.ecx = c.ecx >> 16u;  // 0030C65D shr ecx, 0x10
    if ((c.edx & 0xFFFF) != (c.ecx & 0xFFFF)) goto loc_0030C685;  // 0030C663 jnz 0x0030C685
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x8u)));  // 0030C665 mov cx, word ptr [eax+0x08]
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.esp + 0xCu))) goto loc_0030C685;  // 0030C66E jnz 0x0030C685
    SetLow16(c.edx, uint32_t(R16(c.eax + 0xAu)));  // 0030C670 mov dx, word ptr [eax+0x0A]
    c.eax = R32(c.esp + 0xCu);  // 0030C674 mov eax, [esp+0x0C]
    c.eax = c.eax >> 16u;  // 0030C678 shr eax, 0x10
    if ((c.edx & 0xFFFF) != (c.eax & 0xFFFF)) goto loc_0030C685;  // 0030C67E jnz 0x0030C685
    SetLow8(c.eax, 0x1u);  // 0030C680 mov al, 0x01
    return Ret(c, 0xC);  // 0030C682 ret 0x0C
loc_0030C685:
    SetLow8(c.eax, 0u);  // 0030C685 xor al, al
    return Ret(c, 0xC);  // 0030C687 ret 0x0C
}

// UI_GetPage44 (0030CC10): the current page table's word +0x44
void UI_GetPage44(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030CC10 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030CC15 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x44u);  // 0030CC18 mov eax, [ecx+0x44]
    return Ret(c);  // 0030CC1B ret
}

// UI_ListCallCurrent (0030EE80): (ecx the list) the current entry's +0x28 method called when there is one
void UI_ListCallCurrent(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0030EE80 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) >= 0) {  // 0030EE85 jl 0x0030EE92
        c.ecx = R32(c.ecx + 0x4u);  // 0030EE87 mov ecx, [ecx+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 0030EE8A mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 0030EE8D mov edx, [ecx]
        return Jump(c, R32(c.edx + 0x28u));  // 0030EE8F jmp [edx+0x28]
    }
    return Ret(c);  // 0030EE92 ret
}

// UI_NoOp_30F3D0 (0030F3D0): an empty function (ret)
void UI_NoOp_30F3D0(X86Context& c) {
    return Ret(c);  // 0030F3D0 ret
}

// UI_NoOp_30F3E0 (0030F3E0): an empty function (ret)
void UI_NoOp_30F3E0(X86Context& c) {
    return Ret(c);  // 0030F3E0 ret
}

// UI_ScaleListOffsets (0030FA20): (edx the list, xmm0 the scale) each entry's short offset scaled
void UI_ScaleListOffsets(X86Context& c) {
    c.ecx = R32(c.edx + 0x1Cu);  // 0030FA20 mov ecx, [edx+0x1C]
    c.eax = 0u;  // 0030FA23 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0030FA54;  // 0030FA27 jle 0x0030FA54
    Push(c, c.esi);  // 0030FA29 push esi
    c.ebx = c.ebx;  // 0030FA2A lea ebx, [ebx]
loc_0030FA30:
    c.ecx = R32(c.edx + 0x18u);  // 0030FA30 mov ecx, [edx+0x18]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 4 + 0x2u)))));  // 0030FA33 movsx esi, word ptr [ecx+eax*4+0x02]
    c.ecx = c.ecx + c.eax * 4 + 0x2u;  // 0030FA38 lea ecx, [ecx+eax*4+0x02]
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0030FA3C cvtsi2ss xmm1, esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030FA40 mulss xmm1, xmm0
    c.esi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0030FA44 cvttss2si esi, xmm1
    W16(c.ecx, uint16_t((c.esi & 0xFFFF)));  // 0030FA48 mov word ptr [ecx], si
    c.ecx = R32(c.edx + 0x1Cu);  // 0030FA4B mov ecx, [edx+0x1C]
    c.eax = c.eax + 1u;  // 0030FA4E inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0030FA30;  // 0030FA51 jl 0x0030FA30
    c.esi = Pop(c);  // 0030FA53 pop esi
loc_0030FA54:
    return Ret(c);  // 0030FA54 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030C5B0) { decomp::UI_NoOp_30C5B0(ctx); }
DECOMP_FUNC(0030C630) { decomp::UI_RectEquals(ctx); }
DECOMP_FUNC(0030CC10) { decomp::UI_GetPage44(ctx); }
DECOMP_FUNC(0030EE80) { decomp::UI_ListCallCurrent(ctx); }
DECOMP_FUNC(0030F3D0) { decomp::UI_NoOp_30F3D0(ctx); }
DECOMP_FUNC(0030F3E0) { decomp::UI_NoOp_30F3E0(ctx); }
DECOMP_FUNC(0030FA20) { decomp::UI_ScaleListOffsets(ctx); }
