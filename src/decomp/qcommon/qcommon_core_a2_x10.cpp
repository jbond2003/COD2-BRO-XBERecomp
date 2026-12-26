// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// std_UninitializedFillN4_2 (0001B810)
// std_UninitializedFillN4_2: count words at dest set to *value (no stores through a null dest, which still moves
// on), the arguments' slots (dest +8, count +0xc from the frame) run on as the game runs them; returns dest's end
void std_UninitializedFillN4_2(X86Context& c) {
    Push(c, c.ebp);  // 0001B810 push ebp
    c.ebp = c.esp;  // 0001B811 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0001B813 push 0xFFFFFFFF
    Push(c, 0x372410u);  // 0001B815 push 0x372410
    c.eax = R32(c.fs_base);  // 0001B81A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0001B820 push eax
    W32(c.fs_base, c.esp);  // 0001B821 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0001B828 sub esp, 0x08
    Push(c, c.ebx);  // 0001B82B push ebx
    Push(c, c.esi);  // 0001B82C push esi
    Push(c, c.edi);  // 0001B82D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001B82E mov [ebp-0x10], esp
    c.ecx = R32(c.ebp + 0xCu);  // 0001B831 mov ecx, [ebp+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 0001B834 mov eax, [ebp+0x08]
    W32(c.ebp - 0x4u, 0x0u);  // 0001B837 mov dword ptr [ebp-0x04], 0x00
    // 0001B83E mov edi, edi (filler)
loc_0001B840:
    if (int32_t(c.ecx) != 0) {  // 0001B842 jbe 0x0001B85B
        W32(c.ebp - 0x14u, c.eax);  // 0001B844 mov [ebp-0x14], eax
        if (c.eax != 0) {  // 0001B849 jz 0x0001B84F
            c.esi = R32(c.edx);  // 0001B84B mov esi, [edx]
            W32(c.eax, c.esi);  // 0001B84D mov [eax], esi
        }
        c.ecx = c.ecx - 1u;  // 0001B84F dec ecx
        W32(c.ebp + 0xCu, c.ecx);  // 0001B850 mov [ebp+0x0C], ecx
        c.eax = c.eax + 0x4u;  // 0001B853 add eax, 0x04
        W32(c.ebp + 0x8u, c.eax);  // 0001B856 mov [ebp+0x08], eax
        goto loc_0001B840;  // 0001B859 jmp 0x0001B840
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0001B85B mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 0001B862 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0001B865 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001B86C pop edi
    c.esi = Pop(c);  // 0001B86D pop esi
    c.ebx = Pop(c);  // 0001B86E pop ebx
    c.esp = c.ebp;  // 0001B86F mov esp, ebp
    c.ebp = Pop(c);  // 0001B871 pop ebp
    return Ret(c);  // 0001B872 ret
}

// PtrVector_Resize (00028470)
// PtrVector_Resize (edi the vector, the new size; ret 4): within the capacity, new entries cleared; beyond it a new
// zeroed block of exactly that size (Mem_AlignedAlloc), the old entries copied and the old block freed
void PtrVector_Resize(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 00028470 mov eax, [edi+0x04]
    Push(c, c.ebp);  // 00028473 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00028474 mov ebp, [esp+0x08]
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_000284AF;  // 0002847A jnle 0x000284AF
    c.eax = R32(c.edi + 0x8u);  // 0002847C mov eax, [edi+0x08]
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_0002851C;  // 00028481 jle 0x0002851C
    c.ecx = R32(c.edi);  // 00028487 mov ecx, [edi]
    c.eax = c.ecx + c.eax * 4;  // 00028489 lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.ebp * 4;  // 0002848C lea ecx, [ecx+ebp*4]
    if (c.eax == c.ecx) goto loc_0002851C;  // 00028491 jz 0x0002851C
loc_00028497:
    if (c.eax != 0) {  // 00028499 jz 0x000284A1
        W32(c.eax, 0x0u);  // 0002849B mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 000284A1 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00028497;  // 000284A6 jnz 0x00028497
    W32(c.edi + 0x8u, c.ebp);  // 000284A8 mov [edi+0x08], ebp
    c.ebp = Pop(c);  // 000284AB pop ebp
    return Ret(c, 0x4);  // 000284AC ret 0x04
loc_000284AF:
    Push(c, c.ebx);  // 000284AF push ebx
    Push(c, c.esi);  // 000284B0 push esi
    Push(c, 0x0u);  // 000284B1 push 0x00
    c.ebx = c.ebp * 4;  // 000284B3 lea ebx, [ebp*4]
    Push(c, 0x4u);  // 000284BA push 0x04
    Push(c, c.ebx);  // 000284BC push ebx
    CallAt(c, 0x00093950, 0x000284C2);  // 000284BD call 0x00093950
    c.esi = c.eax;  // 000284C2 mov esi, eax
    c.ecx = c.ebx + c.esi * 1;  // 000284C4 lea ecx, [ebx+esi*1]
    c.esp = c.esp + 0xCu;  // 000284C7 add esp, 0x0C
    if (c.esi == c.ecx) goto loc_000284E1;  // 000284CC jz 0x000284E1
    // 000284CE mov edi, edi (filler)
loc_000284D0:
    if (c.eax != 0) {  // 000284D2 jz 0x000284DA
        W32(c.eax, 0x0u);  // 000284D4 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 000284DA add eax, 0x04
    if (c.eax != c.ecx) goto loc_000284D0;  // 000284DF jnz 0x000284D0
loc_000284E1:
    c.ecx = R32(c.edi + 0x8u);  // 000284E1 mov ecx, [edi+0x08]
    c.eax = 0u;  // 000284E4 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_00028500;  // 000284E8 jle 0x00028500
    // 000284EA lea ebx, [ebx] (filler)
loc_000284F0:
    c.ecx = R32(c.edi);  // 000284F0 mov ecx, [edi]
    c.edx = R32(c.ecx + c.eax * 4);  // 000284F2 mov edx, [ecx+eax*4]
    W32(c.esi + c.eax * 4, c.edx);  // 000284F5 mov [esi+eax*4], edx
    c.ecx = R32(c.edi + 0x8u);  // 000284F8 mov ecx, [edi+0x08]
    c.eax = c.eax + 1u;  // 000284FB inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_000284F0;  // 000284FE jl 0x000284F0
loc_00028500:
    c.eax = R32(c.edi);  // 00028500 mov eax, [edi]
    if (c.eax != 0) {  // 00028504 jz 0x00028515
        Push(c, c.eax);  // 00028506 push eax
        CallAt(c, 0x000939B0, 0x0002850C);  // 00028507 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0002850C add esp, 0x04
        W32(c.edi, 0x0u);  // 0002850F mov dword ptr [edi], 0x00
    }
    W32(c.edi, c.esi);  // 00028515 mov [edi], esi
    c.esi = Pop(c);  // 00028517 pop esi
    W32(c.edi + 0x4u, c.ebp);  // 00028518 mov [edi+0x04], ebp
    c.ebx = Pop(c);  // 0002851B pop ebx
loc_0002851C:
    W32(c.edi + 0x8u, c.ebp);  // 0002851C mov [edi+0x08], ebp
    c.ebp = Pop(c);  // 0002851F pop ebp
    return Ret(c, 0x4);  // 00028520 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001B810) { decomp::exact::std_UninitializedFillN4_2(ctx); }
DECOMP_FUNC(00028470) { decomp::exact::PtrVector_Resize(ctx); }
