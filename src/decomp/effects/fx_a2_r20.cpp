// agent 2, round 20: fx instance setup, drafted by tools/decomp/draft.py and reviewed against the game's listing,
// register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r20.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FxInstance_Init (00095360): (def, time), this in ecx: the instance reset for def (+0x48) at time (+0x40): its
// element list (+0x54) sized for def's +0x56, its slot list (+0x5c) cleared and reserved for def's +0x5e entries,
// each filled from def's entry table (+0x58, 0x2c bytes each) through def's segment table (+0x50); def's live counts
// (+0xac, +0xb0) raised and its peak (+0xb4) kept; returns this (ret 8)
void FxInstance_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00095360 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00095363 movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 00095369 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 0009536D push ebx
    Push(c, c.ebp);  // 0009536E push ebp
    Push(c, c.esi);  // 0009536F push esi
    c.esi = c.ecx;  // 00095370 mov esi, ecx
    c.ecx = R32(c.esi + 0x4Cu);  // 00095372 mov ecx, [esi+0x4C]
    Push(c, c.edi);  // 00095375 push edi
    c.ecx = c.ecx & 0xFFFF0000u;  // 00095376 and ecx, 0xFFFF0000
    W32(c.esi + 0x4Cu, c.ecx);  // 0009537C mov [esi+0x4C], ecx
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0009537F movss [esi+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00095384 xorps xmm0, xmm0
    c.edi = 0u;  // 00095387 xor edi, edi
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00095389 movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, c.eax);  // 0009538E mov [esi+0x48], eax
    W16(c.esi + 0x4Eu, uint16_t((c.edi & 0xFFFF)));  // 00095391 mov word ptr [esi+0x4E], di
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x56u)))));  // 00095395 movsx edx, word ptr [eax+0x56]
    c.ecx = c.esp + 0x24u;  // 00095399 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0009539D push ecx
    Push(c, c.edx);  // 0009539E push edx
    c.ecx = c.esi + 0x54u;  // 0009539F lea ecx, [esi+0x54]
    W32(c.esp + 0x2Cu, c.edi);  // 000953A2 mov [esp+0x2C], edi
    CallAt(c, 0x00095A00, 0x000953AB);  // 000953A6 call 0x00095A00
    c.ebx = c.esi + 0x5Cu;  // 000953AB lea ebx, [esi+0x5C]
    Push(c, c.esi);  // 000953AE push esi
    W32(c.ebx, c.edi);  // 000953AF mov [ebx], edi
    W16(c.ebx + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 000953B1 mov word ptr [ebx+0x04], di
    W16(c.ebx + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 000953B5 mov word ptr [ebx+0x06], di
    CallAt(c, 0x0001C140, 0x000953BE);  // 000953B9 call 0x0001C140
    c.eax = R32(c.esi + 0x48u);  // 000953BE mov eax, [esi+0x48]
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x5Eu)))));  // 000953C1 movsx ebp, word ptr [eax+0x5E]
    c.esp = c.esp + 0x4u;  // 000953C5 add esp, 0x04
    if (c.ebp == c.edi) goto loc_00095429;  // 000953CA jz 0x00095429
    Push(c, c.ebp);  // 000953CC push ebp
    c.ecx = c.ebx;  // 000953CD mov ecx, ebx
    CallAt(c, 0x00095BC0, 0x000953D4);  // 000953CF call 0x00095BC0
    if (int32_t(c.ebp) <= int32_t(c.edi)) goto loc_00095429;  // 000953D6 jle 0x00095429
    goto loc_000953E0;  // 000953D8 jmp 0x000953E0
loc_000953E0:
    c.ecx = R32(c.esi + 0x48u);  // 000953E0 mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x58u);  // 000953E3 mov edx, [ecx+0x58]
    c.ecx = R32(c.ecx + 0x50u);  // 000953E6 mov ecx, [ecx+0x50]
    c.eax = c.edx + c.edi * 1;  // 000953E9 lea eax, [edx+edi*1]
    c.edx = R32(c.eax + 0x20u);  // 000953EC mov edx, [eax+0x20]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3Cu));  // 000953EF imul edx, edx, 0x3C
    c.edx = R32(c.edx + c.ecx * 1 + 0x14u);  // 000953F2 mov edx, [edx+ecx*1+0x14]
    c.ecx = R32(c.eax + 0x24u);  // 000953F6 mov ecx, [eax+0x24]
    c.edx = R32(c.edx);  // 000953F9 mov edx, [edx]
    c.ecx = R32(c.edx + c.ecx * 4);  // 000953FB mov ecx, [edx+ecx*4]
    c.eax = R32(c.eax + 0x28u);  // 000953FE mov eax, [eax+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00095401 mov [esp+0x10], ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00095405 mov ecx, [ecx+0x04]
    LoadSS(c, 0, R32(c.ecx + c.eax * 4));  // 00095408 movss xmm0, dword ptr [ecx+eax*4]
    c.edx = c.esp + 0x10u;  // 0009540D lea edx, [esp+0x10]
    Push(c, c.edx);  // 00095411 push edx
    c.ecx = c.ebx;  // 00095412 mov ecx, ebx
    W32(c.esp + 0x18u, c.eax);  // 00095414 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00095418 movss [esp+0x1C], xmm0
    CallAt(c, 0x00095C70, 0x00095423);  // 0009541E call 0x00095C70
    c.edi = c.edi + 0x2Cu;  // 00095423 add edi, 0x2C
    c.ebp = c.ebp - 1u;  // 00095426 dec ebp
    if (c.ebp != 0) goto loc_000953E0;  // 00095427 jnz 0x000953E0
loc_00095429:
    c.eax = R32(c.esi + 0x48u);  // 00095429 mov eax, [esi+0x48]
    c.ecx = R32(c.eax + 0xACu);  // 0009542C mov ecx, [eax+0xAC]
    c.eax = c.eax + 0xACu;  // 00095432 add eax, 0xAC
    c.ecx = c.ecx + 1u;  // 00095437 inc ecx
    W32(c.eax, c.ecx);  // 00095438 mov [eax], ecx
    c.eax = R32(c.esi + 0x48u);  // 0009543A mov eax, [esi+0x48]
    c.ebx = R32(c.eax + 0xACu);  // 0009543D mov ebx, [eax+0xAC]
    c.edi = R32(c.eax + 0xB0u);  // 00095443 mov edi, [eax+0xB0]
    c.edx = R32(c.eax + 0xB4u);  // 00095449 mov edx, [eax+0xB4]
    c.eax = c.eax + 0xACu;  // 0009544F add eax, 0xAC
    c.ebx = c.ebx + 1u;  // 00095454 inc ebx
    c.edi = c.edi + 1u;  // 00095455 inc edi
    c.ecx = c.edi;  // 00095456 mov ecx, edi
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.ebx);  // 0009545A mov [eax], ebx
    W32(c.eax + 0x4u, c.edi);  // 0009545C mov [eax+0x04], edi
    if (int32_t(ua) > int32_t(ub)) {  // 0009545F jle 0x00095464
        W32(c.eax + 0x8u, c.ecx);  // 00095461 mov [eax+0x08], ecx
    }
    c.edi = Pop(c);  // 00095464 pop edi
    c.eax = c.esi;  // 00095465 mov eax, esi
    c.esi = Pop(c);  // 00095467 pop esi
    c.ebp = Pop(c);  // 00095468 pop ebp
    c.ebx = Pop(c);  // 00095469 pop ebx
    c.esp = c.esp + 0xCu;  // 0009546A add esp, 0x0C
    return Ret(c, 0x8);  // 0009546D ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00095360) { decomp::FxInstance_Init(ctx); }
