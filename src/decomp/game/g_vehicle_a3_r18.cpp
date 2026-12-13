// game / g_vehicle, agent 3 round 18: small functions (0x231520, 0x24F700).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// G_ForEachVehicle (00231520): 0x22D230 run on each vehicle in the list at 0x8FEB70
void G_ForEachVehicle(X86Context& c) {
    Push(c, c.esi);  // 00231520 push esi
    Push(c, c.edi);  // 00231521 push edi
    c.edi = R32(0x8FEB9Cu);  // 00231522 mov edi, [0x008FEB9C]
    c.esi = 0x8FEB70u;  // 00231528 mov esi, 0x8FEB70
    c.edi = c.edi * 4 + 0x8FEB70u;  // 0023152D lea edi, [edi*4+0x8FEB70]
    if (c.edi == c.esi) goto loc_00231547;  // 00231536 jz 0x00231547
loc_00231538:
    c.eax = R32(c.esi);  // 00231538 mov eax, [esi]
    Push(c, c.eax);  // 0023153A push eax
    CallAt(c, 0x0022D230, 0x00231540);  // 0023153B call 0x0022D230
    c.esi = c.esi + 0x4u;  // 00231540 add esi, 0x04
    if (c.esi != c.edi) goto loc_00231538;  // 00231545 jnz 0x00231538
loc_00231547:
    c.edi = Pop(c);  // 00231547 pop edi
    c.esi = Pop(c);  // 00231548 pop esi
    return Ret(c);  // 00231549 ret
}

// G_UpdateVehicleList (0024F700): the vehicle list at 0x984CE0 copied and updated (0x28570)
void G_UpdateVehicleList(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x984CE8u);  // 0024F700 mov ecx, [0x00984CE8]
    c.esp = c.esp - 0x20u;  // 0024F706 sub esp, 0x20
    if (int32_t(c.ecx) <= 0) goto loc_0024F72F;  // 0024F70B jle 0x0024F72F
    c.eax = R32(0x984CE0u);  // 0024F70D mov eax, [0x00984CE0]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0024F712 movss xmm0, dword ptr [esp+0x0C]
    goto loc_0024F720;  // 0024F718 jmp 0x0024F720
loc_0024F720:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0024F720 movaps xmm1, [eax]
    c.edx = c.esp;  // 0024F723 lea edx, [esp]
    c.eax = c.eax + 0x30u;  // 0024F726 add eax, 0x30
    c.ecx = c.ecx - 1u;  // 0024F729 dec ecx
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0024F72A movups [edx], xmm1
    if (ua != 0) goto loc_0024F720;  // 0024F72D jnz 0x0024F720
loc_0024F72F:
    Push(c, c.esi);  // 0024F72F push esi
    Push(c, 0x0u);  // 0024F730 push 0x00
    c.esi = 0x984CE0u;  // 0024F732 mov esi, 0x984CE0
    CallAt(c, 0x00028570, 0x0024F73C);  // 0024F737 call 0x00028570
    c.ecx = R32(0x97A8B8u);  // 0024F73C mov ecx, [0x0097A8B8]
    if (int32_t(c.ecx) <= 0) goto loc_0024F77B;  // 0024F744 jle 0x0024F77B
    c.eax = R32(0x97A8B0u);  // 0024F746 mov eax, [0x0097A8B0]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0024F74B movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0024F751 movss xmm1, dword ptr [esp+0x20]
    goto loc_0024F760;  // 0024F757 jmp 0x0024F760
loc_0024F760:
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0024F760 movaps xmm2, [eax+0x10]
    c.edx = c.esp + 0x4u;  // 0024F764 lea edx, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0024F768 movups [edx], xmm2
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0024F76B movaps xmm2, [eax]
    c.edx = c.esp + 0x14u;  // 0024F76E lea edx, [esp+0x14]
    c.eax = c.eax + 0x30u;  // 0024F772 add eax, 0x30
    c.ecx = c.ecx - 1u;  // 0024F775 dec ecx
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0024F776 movups [edx], xmm2
    if (ua != 0) goto loc_0024F760;  // 0024F779 jnz 0x0024F760
loc_0024F77B:
    Push(c, 0x0u);  // 0024F77B push 0x00
    c.esi = 0x97A8B0u;  // 0024F77D mov esi, 0x97A8B0
    CallAt(c, 0x00028690, 0x0024F787);  // 0024F782 call 0x00028690
    c.esi = Pop(c);  // 0024F787 pop esi
    c.esp = c.esp + 0x20u;  // 0024F788 add esp, 0x20
    return Ret(c);  // 0024F78B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00231520) { decomp::G_ForEachVehicle(ctx); }
DECOMP_FUNC(0024F700) { decomp::G_UpdateVehicleList(ctx); }
