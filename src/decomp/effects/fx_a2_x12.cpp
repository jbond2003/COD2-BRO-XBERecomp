// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FX_SortEffects_r (00238390)
// FX_SortEffects_r: the effects lo..hi (0x00988804) sorted by their keys, quicksort leaving runs of five or fewer:
// the median of the first, middle and last moved before the last as the pivot, the two scans from either end swapping
// until they cross, the pivot put back, the left part sorted by recursion and the right part by the loop. Returns
// what the game leaves in eax: the span of the last part left (hi - lo of the call that ends it)
void FX_SortEffects_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00238390 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00238391 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00238395 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00238396 mov ebp, [esp+0x10]
    c.eax = c.ebp;  // 0023839A mov eax, ebp
    c.eax = c.eax - c.ebx;  // 0023839C sub eax, ebx
    if (int32_t(c.eax) <= int32_t(0x4u)) goto loc_00238524;  // 002383A1 jle 0x00238524
    Push(c, c.esi);  // 002383A7 push esi
    Push(c, c.edi);  // 002383A8 push edi
    // 002383A9 lea esp, [esp] (filler)
loc_002383B0:
    c.ecx = R32(0x988804u);  // 002383B0 mov ecx, [0x00988804]
    c.eax = c.ebx + c.ebp * 1;  // 002383B6 lea eax, [ebx+ebp*1]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002383B9 cdq
    c.eax = c.eax - c.edx;  // 002383BA sub eax, edx
    c.edx = R32(c.ecx + c.ebx * 4);  // 002383BC mov edx, [ecx+ebx*4]
    c.edx = R32(c.edx + 0x4u);  // 002383BF mov edx, [edx+0x04]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 002383C2 sar eax, 0x01
    if (c.edx == 0) {  // 002383C6 jnz 0x002383CD
        c.edx = c.edx | 0xFFFFFFFFu;  // 002383C8 or edx, 0xFFFFFFFF
        goto loc_002383D0;  // 002383CB jmp 0x002383D0
    }
    c.edx = R32(c.edx + 0x50u);  // 002383CD mov edx, [edx+0x50]
loc_002383D0:
    c.esi = R32(c.ecx + c.eax * 4);  // 002383D0 mov esi, [ecx+eax*4]
    c.edi = R32(c.esi + 0x4u);  // 002383D3 mov edi, [esi+0x04]
    if (c.edi == 0) {  // 002383D8 jnz 0x002383DF
        c.edi = c.edi | 0xFFFFFFFFu;  // 002383DA or edi, 0xFFFFFFFF
        goto loc_002383E2;  // 002383DD jmp 0x002383E2
    }
    c.edi = R32(c.edi + 0x50u);  // 002383DF mov edi, [edi+0x50]
loc_002383E2:
    if (c.edx > c.edi) {  // 002383E4 jbe 0x002383FB
        c.edx = R32(c.ecx + c.ebx * 4);  // 002383E6 mov edx, [ecx+ebx*4]
        W32(c.ecx + c.ebx * 4, c.esi);  // 002383E9 mov [ecx+ebx*4], esi
        c.ecx = R32(0x988804u);  // 002383EC mov ecx, [0x00988804]
        W32(c.ecx + c.eax * 4, c.edx);  // 002383F2 mov [ecx+eax*4], edx
        c.ecx = R32(0x988804u);  // 002383F5 mov ecx, [0x00988804]
    }
    c.edx = R32(c.ecx + c.ebx * 4);  // 002383FB mov edx, [ecx+ebx*4]
    c.edx = R32(c.edx + 0x4u);  // 002383FE mov edx, [edx+0x04]
    if (c.edx == 0) {  // 00238403 jnz 0x0023840A
        c.edi = c.edi | 0xFFFFFFFFu;  // 00238405 or edi, 0xFFFFFFFF
        goto loc_0023840D;  // 00238408 jmp 0x0023840D
    }
    c.edi = R32(c.edx + 0x50u);  // 0023840A mov edi, [edx+0x50]
loc_0023840D:
    c.edx = R32(c.ecx + c.ebp * 4);  // 0023840D mov edx, [ecx+ebp*4]
    c.esi = R32(c.edx + 0x4u);  // 00238410 mov esi, [edx+0x04]
    if (c.esi == 0) {  // 00238415 jnz 0x0023841C
        c.esi = c.esi | 0xFFFFFFFFu;  // 00238417 or esi, 0xFFFFFFFF
        goto loc_0023841F;  // 0023841A jmp 0x0023841F
    }
    c.esi = R32(c.esi + 0x50u);  // 0023841C mov esi, [esi+0x50]
loc_0023841F:
    if (c.edi > c.esi) {  // 00238421 jbe 0x00238438
        c.esi = R32(c.ecx + c.ebx * 4);  // 00238423 mov esi, [ecx+ebx*4]
        W32(c.ecx + c.ebx * 4, c.edx);  // 00238426 mov [ecx+ebx*4], edx
        c.edx = R32(0x988804u);  // 00238429 mov edx, [0x00988804]
        W32(c.edx + c.ebp * 4, c.esi);  // 0023842F mov [edx+ebp*4], esi
        c.ecx = R32(0x988804u);  // 00238432 mov ecx, [0x00988804]
    }
    c.edx = R32(c.ecx + c.eax * 4);  // 00238438 mov edx, [ecx+eax*4]
    c.edx = R32(c.edx + 0x4u);  // 0023843B mov edx, [edx+0x04]
    if (c.edx == 0) {  // 00238440 jnz 0x00238447
        c.edi = c.edi | 0xFFFFFFFFu;  // 00238442 or edi, 0xFFFFFFFF
        goto loc_0023844A;  // 00238445 jmp 0x0023844A
    }
    c.edi = R32(c.edx + 0x50u);  // 00238447 mov edi, [edx+0x50]
loc_0023844A:
    c.edx = R32(c.ecx + c.ebp * 4);  // 0023844A mov edx, [ecx+ebp*4]
    c.esi = R32(c.edx + 0x4u);  // 0023844D mov esi, [edx+0x04]
    if (c.esi == 0) {  // 00238452 jnz 0x00238459
        c.esi = c.esi | 0xFFFFFFFFu;  // 00238454 or esi, 0xFFFFFFFF
        goto loc_0023845C;  // 00238457 jmp 0x0023845C
    }
    c.esi = R32(c.esi + 0x50u);  // 00238459 mov esi, [esi+0x50]
loc_0023845C:
    if (c.edi > c.esi) {  // 0023845E jbe 0x00238475
        c.esi = R32(c.ecx + c.eax * 4);  // 00238460 mov esi, [ecx+eax*4]
        W32(c.ecx + c.eax * 4, c.edx);  // 00238463 mov [ecx+eax*4], edx
        c.ecx = R32(0x988804u);  // 00238466 mov ecx, [0x00988804]
        W32(c.ecx + c.ebp * 4, c.esi);  // 0023846C mov [ecx+ebp*4], esi
        c.ecx = R32(0x988804u);  // 0023846F mov ecx, [0x00988804]
    }
    c.esi = R32(c.ecx + c.eax * 4);  // 00238475 mov esi, [ecx+eax*4]
    c.edi = R32(c.ecx + c.ebp * 4 - 0x4u);  // 00238478 mov edi, [ecx+ebp*4-0x04]
    c.edx = c.ebp - 0x1u;  // 0023847C lea edx, [ebp-0x01]
    W32(c.ecx + c.eax * 4, c.edi);  // 0023847F mov [ecx+eax*4], edi
    c.eax = R32(0x988804u);  // 00238482 mov eax, [0x00988804]
    W32(c.eax + c.edx * 4, c.esi);  // 00238487 mov [eax+edx*4], esi
    c.eax = R32(0x988804u);  // 0023848A mov eax, [0x00988804]
    c.ecx = R32(c.eax + c.edx * 4);  // 0023848F mov ecx, [eax+edx*4]
    c.ecx = R32(c.ecx + 0x4u);  // 00238492 mov ecx, [ecx+0x04]
    ua = c.ecx;
    c.esi = c.ebx;  // 00238497 mov esi, ebx
    if (ua == 0) {  // 00238499 jnz 0x002384A0
        c.edi = c.edi | 0xFFFFFFFFu;  // 0023849B or edi, 0xFFFFFFFF
        goto loc_002384A3;  // 0023849E jmp 0x002384A3
    }
    c.edi = R32(c.ecx + 0x50u);  // 002384A0 mov edi, [ecx+0x50]
loc_002384A3:
    c.ecx = R32(c.eax + c.esi * 4 + 0x4u);  // 002384A3 mov ecx, [eax+esi*4+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 002384A7 mov ecx, [ecx+0x04]
    c.esi = c.esi + 1u;  // 002384AA inc esi
    if (c.ecx == 0) {  // 002384AD jnz 0x002384B4
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 002384AF or ecx, 0xFFFFFFFF
        goto loc_002384B7;  // 002384B2 jmp 0x002384B7
    }
    c.ecx = R32(c.ecx + 0x50u);  // 002384B4 mov ecx, [ecx+0x50]
loc_002384B7:
    if (c.ecx < c.edi) goto loc_002384A3;  // 002384B9 jb 0x002384A3
    goto loc_002384C0;  // 002384BB jmp 0x002384C0
loc_002384C0:
    c.ecx = R32(c.eax + c.edx * 4 - 0x4u);  // 002384C0 mov ecx, [eax+edx*4-0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 002384C4 mov ecx, [ecx+0x04]
    c.edx = c.edx - 1u;  // 002384C7 dec edx
    if (c.ecx == 0) {  // 002384CA jnz 0x002384D1
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 002384CC or ecx, 0xFFFFFFFF
        goto loc_002384D4;  // 002384CF jmp 0x002384D4
    }
    c.ecx = R32(c.ecx + 0x50u);  // 002384D1 mov ecx, [ecx+0x50]
loc_002384D4:
    if (c.ecx > c.edi) goto loc_002384C0;  // 002384D6 jnbe 0x002384C0
    ua = c.edx; ub = c.esi;
    c.ecx = R32(c.eax + c.esi * 4);  // 002384DA mov ecx, [eax+esi*4]
    if (int32_t(ua) >= int32_t(ub)) {  // 002384DD jl 0x002384F8
        c.ebp = R32(c.eax + c.edx * 4);  // 002384DF mov ebp, [eax+edx*4]
        W32(c.eax + c.esi * 4, c.ebp);  // 002384E2 mov [eax+esi*4], ebp
        c.eax = R32(0x988804u);  // 002384E5 mov eax, [0x00988804]
        c.ebp = R32(c.esp + 0x18u);  // 002384EA mov ebp, [esp+0x18]
        W32(c.eax + c.edx * 4, c.ecx);  // 002384EE mov [eax+edx*4], ecx
        c.eax = R32(0x988804u);  // 002384F1 mov eax, [0x00988804]
        goto loc_002384A3;  // 002384F6 jmp 0x002384A3
    }
    c.edi = R32(c.eax + c.ebp * 4 - 0x4u);  // 002384F8 mov edi, [eax+ebp*4-0x04]
    W32(c.eax + c.esi * 4, c.edi);  // 002384FC mov [eax+esi*4], edi
    c.eax = R32(0x988804u);  // 002384FF mov eax, [0x00988804]
    Push(c, c.edx);  // 00238504 push edx
    Push(c, c.ebx);  // 00238505 push ebx
    W32(c.eax + c.ebp * 4 - 0x4u, c.ecx);  // 00238506 mov [eax+ebp*4-0x04], ecx
    CallAt(c, 0x00238390, 0x0023850F);  // 0023850A call 0x00238390
    c.ebx = c.esi + 0x1u;  // 0023850F lea ebx, [esi+0x01]
    c.ecx = c.ebp;  // 00238512 mov ecx, ebp
    c.ecx = c.ecx - c.ebx;  // 00238514 sub ecx, ebx
    c.esp = c.esp + 0x8u;  // 00238516 add esp, 0x08
    if (int32_t(c.ecx) > int32_t(0x4u)) goto loc_002383B0;  // 0023851C jnle 0x002383B0
    c.edi = Pop(c);  // 00238522 pop edi
    c.esi = Pop(c);  // 00238523 pop esi
loc_00238524:
    c.ebp = Pop(c);  // 00238524 pop ebp
    c.ebx = Pop(c);  // 00238525 pop ebx
    return Ret(c);  // 00238526 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00238390) { decomp::exact::FX_SortEffects_r(ctx); }
