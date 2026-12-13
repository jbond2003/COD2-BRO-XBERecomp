// collision / cm, agent 3 round 18: small functions (0x2BB2E0).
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

// CM_AllocLeafList (002BB2E0): (esi the list) a list allocated (0x42C10) and filled
void CM_AllocLeafList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x927B28u);  // 002BB2E0 mov ecx, [0x00927B28]
    c.edx = R32(0x929B00u);  // 002BB2E6 mov edx, [0x00929B00]
    c.eax = R32(c.esi);  // 002BB2EC mov eax, [esi]
    c.ecx = c.ecx + 1u;  // 002BB2EE inc ecx
    ua = c.ecx; ub = c.edx;
    W32(0x927B28u, c.ecx);  // 002BB2F1 mov [0x00927B28], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002BB2F7 jle 0x002BB2FF
        W32(0x929B00u, c.ecx);  // 002BB2F9 mov [0x00929B00], ecx
    }
    Push(c, c.ebx);  // 002BB2FF push ebx
    Push(c, c.edi);  // 002BB300 push edi
    c.edi = c.eax + c.eax * 2;  // 002BB301 lea edi, [eax+eax*2]
    c.edi = c.edi * 4 + 0x4u;  // 002BB304 lea edi, [edi*4+0x04]
    Push(c, c.edi);  // 002BB30B push edi
    CallAt(c, 0x00042C10, 0x002BB311);  // 002BB30C call 0x00042C10
    Push(c, c.edi);  // 002BB311 push edi
    c.ebx = c.eax;  // 002BB312 mov ebx, eax
    Push(c, 0x0u);  // 002BB314 push 0x00
    Push(c, c.ebx);  // 002BB316 push ebx
    CallAt(c, 0x002971A0, 0x002BB31C);  // 002BB317 call 0x002971A0
    c.ecx = R32(c.esi);  // 002BB31C mov ecx, [esi]
    c.esp = c.esp + 0x10u;  // 002BB31E add esp, 0x10
    c.eax = 0u;  // 002BB321 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002BB360;  // 002BB325 jle 0x002BB360
    c.edx = c.ebx + 0x8u;  // 002BB327 lea edx, [ebx+0x08]
    c.ebx = c.ebx;  // 002BB32A lea ebx, [ebx]
loc_002BB330:
    c.ecx = c.ecx - c.eax;  // 002BB330 sub ecx, eax
    c.ecx = c.ecx + c.ecx * 2;  // 002BB332 lea ecx, [ecx+ecx*2]
    c.ecx = R32(c.esi + c.ecx * 4 - 0x8u);  // 002BB335 mov ecx, [esi+ecx*4-0x08]
    W32(c.edx - 0x4u, c.ecx);  // 002BB339 mov [edx-0x04], ecx
    c.ecx = R32(c.esi);  // 002BB33C mov ecx, [esi]
    c.ecx = c.ecx - c.eax;  // 002BB33E sub ecx, eax
    c.ecx = c.ecx + c.ecx * 2;  // 002BB340 lea ecx, [ecx+ecx*2]
    c.ecx = R32(c.esi + c.ecx * 4 - 0x4u);  // 002BB343 mov ecx, [esi+ecx*4-0x04]
    W32(c.edx, c.ecx);  // 002BB347 mov [edx], ecx
    c.ecx = R32(c.esi);  // 002BB349 mov ecx, [esi]
    c.ecx = c.ecx - c.eax;  // 002BB34B sub ecx, eax
    c.ecx = c.ecx + c.ecx * 2;  // 002BB34D lea ecx, [ecx+ecx*2]
    c.ecx = R32(c.esi + c.ecx * 4);  // 002BB350 mov ecx, [esi+ecx*4]
    W32(c.edx + 0x4u, c.ecx);  // 002BB353 mov [edx+0x04], ecx
    c.ecx = R32(c.esi);  // 002BB356 mov ecx, [esi]
    c.eax = c.eax + 1u;  // 002BB358 inc eax
    c.edx = c.edx + 0xCu;  // 002BB359 add edx, 0x0C
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002BB330;  // 002BB35E jl 0x002BB330
loc_002BB360:
    c.edx = R32(c.esi);  // 002BB360 mov edx, [esi]
    c.edi = Pop(c);  // 002BB362 pop edi
    W32(c.ebx, c.edx);  // 002BB363 mov [ebx], edx
    c.eax = c.ebx;  // 002BB365 mov eax, ebx
    c.ebx = Pop(c);  // 002BB367 pop ebx
    return Ret(c);  // 002BB368 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002BB2E0) { decomp::CM_AllocLeafList(ctx); }
