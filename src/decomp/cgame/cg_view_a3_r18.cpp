// cgame / cg_view, agent 3 round 18: small functions (0x277450, 0x27AAD0, 0x27E5E0, 0x2B71D0).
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

// CG_CheckFade (00277450): the fade started (0x928550) once its time comes
void CG_CheckFade(X86Context& c) {
    Push(c, c.esi);  // 00277450 push esi
    c.esi = R32(0x949354u);  // 00277451 mov esi, [0x00949354]
    c.edx = 0u;  // 00277457 xor edx, edx
    if (c.esi == c.edx) {  // 0027745B jnz 0x00277464
        c.eax = 0x1u;  // 0027745D mov eax, 0x01
        c.esi = Pop(c);  // 00277462 pop esi
        return Ret(c);  // 00277463 ret
    }
    if (c.eax == c.edx) goto loc_0027748A;  // 00277466 jz 0x0027748A
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_0027748A;  // 0027746A jle 0x0027748A
    c.eax = c.eax - R32(0x97253Cu);  // 0027746C sub eax, [0x0097253C]
    c.eax = c.eax + c.ecx;  // 00277472 add eax, ecx
    if (int32_t(c.eax) <= 0) goto loc_0027748A;  // 00277476 jle 0x0027748A
    CallAt(c, R32(0x928550u), 0x0027747E);  // 00277478 call [0x00928550]
    c.eax = 0x1u;  // 0027747E mov eax, 0x01
    W32(0x973A64u, c.eax);  // 00277483 mov [0x00973A64], eax
    c.esi = Pop(c);  // 00277488 pop esi
    return Ret(c);  // 00277489 ret
loc_0027748A:
    W32(0x973A64u, c.edx);  // 0027748A mov [0x00973A64], edx
    c.eax = 0u;  // 00277490 xor eax, eax
    c.esi = Pop(c);  // 00277492 pop esi
    return Ret(c);  // 00277493 ret
}

// CG_RunClientFrame (0027AAD0): the client frame (0x2F1E60) run once per 100 ms while 0x98AD4C is clear
void CG_RunClientFrame(X86Context& c) {
    c.eax = R32(0x971AA4u);  // 0027AAD0 mov eax, [0x00971AA4]
    if (c.eax != 0) goto loc_0027AB12;  // 0027AAD7 jnz 0x0027AB12
    c.eax = R32(0x98AD4Cu);  // 0027AAD9 mov eax, [0x0098AD4C]
    if (c.eax != 0) goto loc_0027AB12;  // 0027AAE0 jnz 0x0027AB12
    CallAt(c, 0x002B1CA0, 0x0027AAE7);  // 0027AAE2 call 0x002B1CA0
    c.ecx = R32(0x98AD50u);  // 0027AAE7 mov ecx, [0x0098AD50]
    if (int32_t(c.ecx) <= int32_t(c.eax)) {  // 0027AAEF jnle 0x0027AAF8
        c.edx = c.eax - 0x64u;  // 0027AAF1 lea edx, [eax-0x64]
        if (int32_t(c.ecx) > int32_t(c.edx)) goto loc_0027AB12;  // 0027AAF6 jnle 0x0027AB12
    }
    W32(0x98AD50u, c.eax);  // 0027AAF8 mov [0x0098AD50], eax
    W32(0x98AD4Cu, 0x1u);  // 0027AAFD mov dword ptr [0x0098AD4C], 0x01
    CallAt(c, 0x002F1E60, 0x0027AB0C);  // 0027AB07 call 0x002F1E60
    W32(0x98AD4Cu, R32(0x98AD4Cu) - 1u);  // 0027AB0C dec [0x0098AD4C]
loc_0027AB12:
    return Jump(c, R32(0x9284F4u));  // 0027AB12 jmp [0x009284F4]
}

// CG_BuildSinTable (0027E5E0): a table of 128 values (0x27CA20)
void CG_BuildSinTable(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB24u));  // 0027E5E0 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp - 0x400u;  // 0027E5E8 sub esp, 0x400
    Push(c, c.ebx);  // 0027E5EE push ebx
    Push(c, c.esi);  // 0027E5EF push esi
    Push(c, c.edi);  // 0027E5F0 push edi
    c.esi = c.esp + 0xCu;  // 0027E5F1 lea esi, [esp+0x0C]
    c.edi = 0x82EEC0u;  // 0027E5F5 mov edi, 0x82EEC0
    CallAt(c, 0x0027CA20, 0x0027E5FF);  // 0027E5FA call 0x0027CA20
    c.esi = c.esp + 0x14u;  // 0027E5FF lea esi, [esp+0x14]
    c.ebx = 0x7Fu;  // 0027E603 mov ebx, 0x7F
    goto loc_0027E610;  // 0027E608 jmp 0x0027E610
loc_0027E610:
    LoadSS(c, 0, R32(0x83EB24u));  // 0027E610 movss xmm0, dword ptr [0x0083EB24]
    c.edi = c.esi - 0x8u;  // 0027E618 lea edi, [esi-0x08]
    CallAt(c, 0x0027CA20, 0x0027E620);  // 0027E61B call 0x0027CA20
    c.esi = c.esi + 0x8u;  // 0027E620 add esi, 0x08
    c.ebx = c.ebx - 1u;  // 0027E623 dec ebx
    if (c.ebx != 0) goto loc_0027E610;  // 0027E624 jnz 0x0027E610
    c.edi = Pop(c);  // 0027E626 pop edi
    c.esi = Pop(c);  // 0027E627 pop esi
    c.ebx = Pop(c);  // 0027E628 pop ebx
    c.esp = c.esp + 0x400u;  // 0027E629 add esp, 0x400
    return Ret(c);  // 0027E62F ret
}

// CG_InitViewModels (002B71D0): (ebx the object) its five models set up (0x1ECC0) and 0x2AE840 run
void CG_InitViewModels(X86Context& c) {
    Push(c, c.esi);  // 002B71D0 push esi
    Push(c, c.edi);  // 002B71D1 push edi
    c.esi = c.ebx + 0xCu;  // 002B71D2 lea esi, [ebx+0x0C]
    c.edi = 0x5u;  // 002B71D5 mov edi, 0x05
    c.ebx = c.ebx;  // 002B71DA lea ebx, [ebx]
loc_002B71E0:
    c.ecx = c.esi;  // 002B71E0 mov ecx, esi
    CallAt(c, 0x0001ECC0, 0x002B71E7);  // 002B71E2 call 0x0001ECC0
    c.esi = c.esi + 0x40u;  // 002B71E7 add esi, 0x40
    c.edi = c.edi - 1u;  // 002B71EA dec edi
    if (c.edi != 0) goto loc_002B71E0;  // 002B71EB jnz 0x002B71E0
    c.ecx = c.ebx;  // 002B71ED mov ecx, ebx
    CallAt(c, 0x002AE840, 0x002B71F4);  // 002B71EF call 0x002AE840
    c.edi = Pop(c);  // 002B71F4 pop edi
    c.eax = c.ebx;  // 002B71F5 mov eax, ebx
    c.esi = Pop(c);  // 002B71F7 pop esi
    return Ret(c);  // 002B71F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00277450) { decomp::CG_CheckFade(ctx); }
DECOMP_FUNC(0027AAD0) { decomp::CG_RunClientFrame(ctx); }
DECOMP_FUNC(0027E5E0) { decomp::CG_BuildSinTable(ctx); }
DECOMP_FUNC(002B71D0) { decomp::CG_InitViewModels(ctx); }
