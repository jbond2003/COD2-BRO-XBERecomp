// renderer / tr_main, agent 3 round 18: small functions (0x234BF0, 0x234C00, 0x234C40, 0x234C70, 0x235D00, 0x2367D0).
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

// R_CallImportF8 (00234BF0): (eax, ecx) the import at 0x9284F8 called
void R_CallImportF8(X86Context& c) {
    Push(c, c.eax);  // 00234BF0 push eax
    Push(c, c.ecx);  // 00234BF1 push ecx
    CallAt(c, R32(0x9284F8u), 0x00234BF8);  // 00234BF2 call [0x009284F8]
    c.esp = c.esp + 0x8u;  // 00234BF8 add esp, 0x08
    return Ret(c);  // 00234BFB ret
}

// R_CallImport84 (00234C00): (eax, ecx, edx; seven arguments) the import at 0x928584 called
void R_CallImport84(X86Context& c) {
    Push(c, c.eax);  // 00234C00 push eax
    c.eax = R32(c.esp + 0x20u);  // 00234C01 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 00234C05 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00234C06 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 00234C0A push 0x00
    Push(c, c.edx);  // 00234C0C push edx
    c.edx = R32(c.esp + 0x24u);  // 00234C0D mov edx, [esp+0x24]
    Push(c, c.eax);  // 00234C11 push eax
    c.eax = R32(c.esp + 0x24u);  // 00234C12 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00234C16 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00234C17 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 00234C1B push edx
    c.edx = R32(c.esp + 0x24u);  // 00234C1C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00234C20 push eax
    c.eax = R32(c.esp + 0x24u);  // 00234C21 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00234C25 push ecx
    Push(c, c.edx);  // 00234C26 push edx
    Push(c, c.eax);  // 00234C27 push eax
    CallAt(c, R32(0x928584u), 0x00234C2E);  // 00234C28 call [0x00928584]
    c.esp = c.esp + 0x2Cu;  // 00234C2E add esp, 0x2C
    return Ret(c);  // 00234C31 ret
}

// R_CallImport78 (00234C40): (eax, ecx, edx; six arguments) the import at 0x928578 called
void R_CallImport78(X86Context& c) {
    c.edx = R32(c.esp + 0x1Cu);  // 00234C40 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234C44 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00234C45 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00234C49 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00234C4A mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 00234C4E push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00234C4F mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234C53 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00234C54 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00234C58 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00234C59 mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 00234C5D push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00234C5E mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00234C62 push eax
    Push(c, c.ecx);  // 00234C63 push ecx
    Push(c, c.edx);  // 00234C64 push edx
    CallAt(c, R32(0x928578u), 0x00234C6B);  // 00234C65 call [0x00928578]
    c.esp = c.esp + 0x24u;  // 00234C6B add esp, 0x24
    return Ret(c);  // 00234C6E ret
}

// R_CallImport74 (00234C70): (ecx; one argument) the import at 0x928574 called
void R_CallImport74(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00234C70 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00234C74 push eax
    Push(c, c.ecx);  // 00234C75 push ecx
    CallAt(c, R32(0x928574u), 0x00234C7C);  // 00234C76 call [0x00928574]
    c.esp = c.esp + 0x8u;  // 00234C7C add esp, 0x08
    return Ret(c);  // 00234C7F ret
}

// R_CallScaledImport (00235D00): (eax; the value) the import at 0x95E6B4 called with the value scaled by 0x8DB12C
void R_CallScaledImport(X86Context& c) {
    LoadSS(c, 0, R32(0x8DB12Cu));  // 00235D00 movss xmm0, dword ptr [0x008DB12C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 00235D08 mulss xmm0, [esp+0x04]
    Push(c, c.ecx);  // 00235D0E push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00235D0F movss [esp], xmm0
    Push(c, c.eax);  // 00235D14 push eax
    CallAt(c, R32(0x95E6B4u), 0x00235D1B);  // 00235D15 call [0x0095E6B4]
    c.esp = c.esp + 0x8u;  // 00235D1B add esp, 0x08
    return Ret(c);  // 00235D1E ret
}

// R_RunCallbacks (002367D0): (eax the list) each callback of the list called
void R_RunCallbacks(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002367D0 mov ecx, [eax+0x10]
    Push(c, c.esi);  // 002367D3 push esi
    Push(c, c.edi);  // 002367D4 push edi
    c.esi = c.eax + 0x14u;  // 002367D5 lea esi, [eax+0x14]
    c.edi = c.eax + c.ecx * 4 + 0x14u;  // 002367D8 lea edi, [eax+ecx*4+0x14]
    if (c.esi == c.edi) goto loc_002367E9;  // 002367DE jz 0x002367E9
loc_002367E0:
    CallAt(c, R32(c.esi), 0x002367E2);  // 002367E0 call [esi]
    c.esi = c.esi + 0x4u;  // 002367E2 add esi, 0x04
    if (c.esi != c.edi) goto loc_002367E0;  // 002367E7 jnz 0x002367E0
loc_002367E9:
    c.edi = Pop(c);  // 002367E9 pop edi
    c.esi = Pop(c);  // 002367EA pop esi
    return Ret(c);  // 002367EB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00234BF0) { decomp::R_CallImportF8(ctx); }
DECOMP_FUNC(00234C00) { decomp::R_CallImport84(ctx); }
DECOMP_FUNC(00234C40) { decomp::R_CallImport78(ctx); }
DECOMP_FUNC(00234C70) { decomp::R_CallImport74(ctx); }
DECOMP_FUNC(00235D00) { decomp::R_CallScaledImport(ctx); }
DECOMP_FUNC(002367D0) { decomp::R_RunCallbacks(ctx); }
