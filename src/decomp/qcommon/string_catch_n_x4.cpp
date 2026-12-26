// qcommon/string_catch_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Catch_00015461 (00015461)
void Catch_00015461(X86Context& c) {
    W32(c.ebp - 0x10u, c.esp);  // 00015461 mov [ebp-0x10], esp
    c.eax = R32(c.ebp + 0x8u);  // 00015464 mov eax, [ebp+0x08]
    W32(c.ebp - 0x1Cu, c.eax);  // 00015467 mov [ebp-0x1C], eax
    W8(c.ebp - 0x4u, uint8_t(0x2u));  // 0001546A mov byte ptr [ebp-0x04], 0x02
    c.eax = c.eax + 1u;  // 0001546E inc eax
    Push(c, c.eax);  // 0001546F push eax
    CallAt(c, 0x00042C10, 0x00015475);  // 00015470 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00015475 add esp, 0x04
    W32(c.ebp - 0x14u, c.eax);  // 00015478 mov [ebp-0x14], eax
    W32(c.ebp - 0x4u, 0x1u);  // 0001547B mov dword ptr [ebp-0x04], 0x01
    c.eax = 0x15488u;  // 00015482 mov eax, 0x15488
    return Ret(c);  // 00015487 ret
}

// Catch_00015488 (00015488)
void Catch_00015488(X86Context& c) {
    c.ebx = R32(c.ebp - 0x1Cu);  // 00015488 mov ebx, [ebp-0x1C]
    c.esi = R32(c.ebp - 0x18u);  // 0001548B mov esi, [ebp-0x18]
    c.eax = R32(c.ebp - 0x14u);  // 0001548E mov eax, [ebp-0x14]
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00015491 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.edx = R32(c.ebp + 0xCu);  // 00015498 mov edx, [ebp+0x0C]
    if (int32_t(c.edx) == 0) goto loc_000154C3;  // 0001549D jbe 0x000154C3
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 000154A3 jb 0x000154AA
        c.esi = R32(c.esi + 0x4u);  // 000154A5 mov esi, [esi+0x04]
        goto loc_000154AD;  // 000154A8 jmp 0x000154AD
    }
    c.esi = c.esi + 0x4u;  // 000154AA add esi, 0x04
loc_000154AD:
    c.ecx = c.edx;  // 000154AD mov ecx, edx
    c.edi = c.eax;  // 000154AF mov edi, eax
    c.ecx = c.ecx >> 2u;  // 000154B1 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000154B4 rep movsd
    c.ecx = c.edx;  // 000154B6 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 000154B8 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000154BB rep movsb
    c.esi = R32(c.ebp - 0x18u);  // 000154BD mov esi, [ebp-0x18]
    c.edx = R32(c.ebp + 0xCu);  // 000154C0 mov edx, [ebp+0x0C]
loc_000154C3:
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 000154C7 jb 0x000154DB
        c.eax = R32(c.esi + 0x4u);  // 000154C9 mov eax, [esi+0x04]
        Push(c, c.eax);  // 000154CC push eax
        CallAt(c, 0x000428D0, 0x000154D2);  // 000154CD call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000154D2 add esp, 0x04
        c.edx = R32(c.ebp + 0xCu);  // 000154D5 mov edx, [ebp+0x0C]
        c.eax = R32(c.ebp - 0x14u);  // 000154D8 mov eax, [ebp-0x14]
    }
    c.ecx = c.esi + 0x4u;  // 000154DB lea ecx, [esi+0x04]
    W8(c.ecx, uint8_t(0x0u));  // 000154DE mov byte ptr [ecx], 0x00
    W32(c.ecx, c.eax);  // 000154E1 mov [ecx], eax
    W32(c.esi + 0x18u, c.ebx);  // 000154E3 mov [esi+0x18], ebx
    W32(c.esi + 0x14u, c.edx);  // 000154E6 mov [esi+0x14], edx
    if (c.ebx < 0x10u) c.eax = c.ecx;  // 000154EC cmovb eax, ecx
    W8(c.eax + c.edx * 1, uint8_t(0x0u));  // 000154EF mov byte ptr [eax+edx*1], 0x00
    c.ecx = R32(c.ebp - 0xCu);  // 000154F3 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000154F6 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000154FD pop edi
    c.esi = Pop(c);  // 000154FE pop esi
    c.ebx = Pop(c);  // 000154FF pop ebx
    c.esp = c.ebp;  // 00015500 mov esp, ebp
    c.ebp = Pop(c);  // 00015502 pop ebp
    return Ret(c, 0x8);  // 00015503 ret 0x08
}

// Catch_00015506 (00015506)
void Catch_00015506(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 00015506 mov esi, [ebp-0x18]
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 0001550D jb 0x0001551B
        c.ecx = R32(c.esi + 0x4u);  // 0001550F mov ecx, [esi+0x04]
        Push(c, c.ecx);  // 00015512 push ecx
        CallAt(c, 0x000428D0, 0x00015518);  // 00015513 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00015518 add esp, 0x04
    }
    W32(c.esi + 0x18u, 0xFu);  // 0001551B mov dword ptr [esi+0x18], 0x0F
    W32(c.esi + 0x14u, 0x0u);  // 00015522 mov dword ptr [esi+0x14], 0x00
    W8(c.esi + 0x4u, uint8_t(0x0u));  // 00015529 mov byte ptr [esi+0x04], 0x00
    Push(c, 0x0u);  // 0001552D push 0x00
    Push(c, 0x0u);  // 0001552F push 0x00
    CallAt(c, 0x001F2302, 0x00015536);  // 00015531 call 0x001F2302
    x86_trap(c, 0x15536, "int3");  // 00015536 int3
}

// Catch_000155AF (000155AF)
void Catch_000155AF(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 000155AF mov eax, [ebp-0x14]
    Push(c, c.eax);  // 000155B2 push eax
    CallAt(c, 0x000428D0, 0x000155B8);  // 000155B3 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 000155B8 add esp, 0x04
    Push(c, 0x0u);  // 000155BB push 0x00
    Push(c, 0x0u);  // 000155BD push 0x00
    CallAt(c, 0x001F2302, 0x000155C4);  // 000155BF call 0x001F2302
    x86_trap(c, 0x155C4, "int3");  // 000155C4 int3
}

// Catch_00015638 (00015638)
void Catch_00015638(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00015638 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0001563B push eax
    CallAt(c, 0x000428D0, 0x00015641);  // 0001563C call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00015641 add esp, 0x04
    Push(c, 0x0u);  // 00015644 push 0x00
    Push(c, 0x0u);  // 00015646 push 0x00
    CallAt(c, 0x001F2302, 0x0001564D);  // 00015648 call 0x001F2302
    x86_trap(c, 0x1564D, "int3");  // 0001564D int3
}

// Catch_000156DB (000156DB)
void Catch_000156DB(X86Context& c) {
    c.esi = R32(c.ebp + 0x8u);  // 000156DB mov esi, [ebp+0x08]
    CallAt(c, 0x00015280, 0x000156E3);  // 000156DE call 0x00015280
    Push(c, 0x0u);  // 000156E3 push 0x00
    Push(c, 0x0u);  // 000156E5 push 0x00
    CallAt(c, 0x001F2302, 0x000156EC);  // 000156E7 call 0x001F2302
    x86_trap(c, 0x156EC, "int3");  // 000156EC int3
}

// Catch_000158BE (000158BE)
void Catch_000158BE(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 000158BE mov eax, [ebp-0x14]
    Push(c, c.eax);  // 000158C1 push eax
    CallAt(c, 0x000428D0, 0x000158C7);  // 000158C2 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 000158C7 add esp, 0x04
    Push(c, 0x0u);  // 000158CA push 0x00
    Push(c, 0x0u);  // 000158CC push 0x00
    CallAt(c, 0x001F2302, 0x000158D3);  // 000158CE call 0x001F2302
    x86_trap(c, 0x158D3, "int3");  // 000158D3 int3
}

// Catch_0001FEC9 (0001FEC9)
void Catch_0001FEC9(X86Context& c) {
    c.edi = R32(c.ebp + 0x8u);  // 0001FEC9 mov edi, [ebp+0x08]
    c.esi = c.edi + 0x4u;  // 0001FECC lea esi, [edi+0x04]
    CallAt(c, 0x00015810, 0x0001FED4);  // 0001FECF call 0x00015810
    c.edx = R32(c.edi + 0x8u);  // 0001FED4 mov edx, [edi+0x08]
    W32(c.ebp - 0x18u, c.edx);  // 0001FED7 mov [ebp-0x18], edx
    c.eax = R32(c.edi + 0x18u);  // 0001FEDA mov eax, [edi+0x18]
    c.edi = R32(c.edi + 0x14u);  // 0001FEDD mov edi, [edi+0x14]
    Push(c, c.eax);  // 0001FEE0 push eax
    Push(c, c.edi);  // 0001FEE1 push edi
    c.edx = c.ebp - 0x18u;  // 0001FEE2 lea edx, [ebp-0x18]
    CallAt(c, 0x00023290, 0x0001FEEA);  // 0001FEE5 call 0x00023290
    c.esp = c.esp + 0x8u;  // 0001FEEA add esp, 0x08
    Push(c, 0x0u);  // 0001FEED push 0x00
    Push(c, 0x0u);  // 0001FEEF push 0x00
    CallAt(c, 0x001F2302, 0x0001FEF6);  // 0001FEF1 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0001FEF6 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0001FEF9 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001FF00 pop edi
    c.esi = Pop(c);  // 0001FF01 pop esi
    c.ebx = Pop(c);  // 0001FF02 pop ebx
    c.esp = c.ebp;  // 0001FF03 mov esp, ebp
    c.ebp = Pop(c);  // 0001FF05 pop ebp
    return Ret(c, 0x4);  // 0001FF06 ret 0x04
}

// Catch_0002032E (0002032E)
void Catch_0002032E(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x2Cu);  // 0002032E mov eax, [ebp-0x2C]
    Push(c, c.eax);  // 00020331 push eax
    c.edi = R32(c.ebp - 0x14u);  // 00020332 mov edi, [ebp-0x14]
    c.esi = R32(c.ebp - 0x1Cu);  // 00020335 mov esi, [ebp-0x1C]
    c.eax = c.esi;  // 00020338 mov eax, esi
    CallAt(c, 0x00023510, 0x0002033F);  // 0002033A call 0x00023510
    Push(c, c.esi);  // 0002033F push esi
    CallAt(c, 0x000428D0, 0x00020345);  // 00020340 call 0x000428D0
    c.esp = c.esp + 0x8u;  // 00020345 add esp, 0x08
    Push(c, 0x0u);  // 00020348 push 0x00
    Push(c, 0x0u);  // 0002034A push 0x00
    CallAt(c, 0x001F2302, 0x00020351);  // 0002034C call 0x001F2302
    c.edi = R32(c.ebx + 0x8u);  // 00020351 mov edi, [ebx+0x08]
    c.ecx = c.edi;  // 00020354 mov ecx, edi
    c.esi = R32(c.ebp + 0xCu);  // 00020356 mov esi, [ebp+0x0C]
    c.ecx = c.ecx - c.esi;  // 00020359 sub ecx, esi
    c.eax = 0x92492493u;  // 0002035B mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00020360 imul ecx
    c.edx = c.edx + c.ecx;  // 00020362 add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 00020364 sar edx, 0x04
    c.ecx = c.edx;  // 00020367 mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 00020369 shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 0002036C add ecx, edx
    c.eax = R32(c.ebp + 0x10u);  // 0002036E mov eax, [ebp+0x10]
    ua = c.ecx; ub = c.eax;
    c.ecx = c.edi;  // 00020373 mov ecx, edi
    if (ua < ub) {  // 00020375 jnb 0x00020406
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 0002037B imul eax, eax, 0x1C
        W32(c.ebp - 0x18u, c.eax);  // 0002037E mov [ebp-0x18], eax
        c.eax = c.eax + c.esi;  // 00020381 add eax, esi
        c.edx = R32(c.ebp - 0x30u);  // 00020383 mov edx, [ebp-0x30]
        Push(c, c.edx);  // 00020386 push edx
        Push(c, c.ebx);  // 00020387 push ebx
        Push(c, c.eax);  // 00020388 push eax
        Push(c, c.esi);  // 00020389 push esi
        CallAt(c, 0x000235B0, 0x0002038F);  // 0002038A call 0x000235B0
        c.esp = c.esp + 0x10u;  // 0002038F add esp, 0x10
        W32(c.ebp - 0x4u, 0x2u);  // 00020392 mov dword ptr [ebp-0x04], 0x02
        c.edi = R32(c.ebx + 0x8u);  // 00020399 mov edi, [ebx+0x08]
        c.eax = c.ebp - 0x54u;  // 0002039C lea eax, [ebp-0x54]
        Push(c, c.eax);  // 0002039F push eax
        c.ecx = c.edi;  // 000203A0 mov ecx, edi
        c.ecx = c.ecx - c.esi;  // 000203A2 sub ecx, esi
        c.eax = 0x92492493u;  // 000203A4 mov eax, 0x92492493
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000203A9 imul ecx
        c.edx = c.edx + c.ecx;  // 000203AB add edx, ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000203AD sar edx, 0x04
        c.ecx = c.edx;  // 000203B0 mov ecx, edx
        c.ecx = c.ecx >> 31u;  // 000203B2 shr ecx, 0x1F
        c.ecx = c.ecx + c.edx;  // 000203B5 add ecx, edx
        c.esi = R32(c.ebp + 0x10u);  // 000203B7 mov esi, [ebp+0x10]
        c.esi = c.esi - c.ecx;  // 000203BA sub esi, ecx
        c.ecx = c.ebx;  // 000203BC mov ecx, ebx
        CallAt(c, 0x00020470, 0x000203C3);  // 000203BE call 0x00020470
        W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000203C3 mov dword ptr [ebp-0x04], 0xFFFFFFFF
        c.eax = R32(c.ebp - 0x18u);  // 000203CA mov eax, [ebp-0x18]
        c.edx = R32(c.ebx + 0x8u);  // 000203CD mov edx, [ebx+0x08]
        c.edx = c.edx + c.eax;  // 000203D0 add edx, eax
        W32(c.ebx + 0x8u, c.edx);  // 000203D2 mov [ebx+0x08], edx
        c.edi = c.edx;  // 000203D5 mov edi, edx
        c.edi = c.edi - c.eax;  // 000203D7 sub edi, eax
        c.eax = R32(c.ebp + 0xCu);  // 000203D9 mov eax, [ebp+0x0C]
        goto loc_00020439;  // 000203DC jmp 0x00020439
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 00020406 imul eax, eax, 0x1C
    W32(c.ebp - 0x18u, c.eax);  // 00020409 mov [ebp-0x18], eax
    c.ecx = c.ecx - c.eax;  // 0002040C sub ecx, eax
    W32(c.ebp - 0x24u, c.ecx);  // 0002040E mov [ebp-0x24], ecx
    c.eax = R32(c.ebp - 0x38u);  // 00020411 mov eax, [ebp-0x38]
    Push(c, c.eax);  // 00020414 push eax
    Push(c, c.ebx);  // 00020415 push ebx
    Push(c, c.edi);  // 00020416 push edi
    Push(c, c.ecx);  // 00020417 push ecx
    c.ecx = c.edi;  // 00020418 mov ecx, edi
    CallAt(c, 0x000235B0, 0x0002041F);  // 0002041A call 0x000235B0
    c.esp = c.esp + 0x10u;  // 0002041F add esp, 0x10
    W32(c.ebx + 0x8u, c.eax);  // 00020422 mov [ebx+0x08], eax
    c.ecx = c.edi;  // 00020425 mov ecx, edi
    c.eax = R32(c.ebp - 0x24u);  // 00020427 mov eax, [ebp-0x24]
    c.ebx = c.esi;  // 0002042A mov ebx, esi
    CallAt(c, 0x000232F0, 0x00020431);  // 0002042C call 0x000232F0
    c.ecx = R32(c.ebp - 0x18u);  // 00020431 mov ecx, [ebp-0x18]
    c.edi = c.ecx + c.esi * 1;  // 00020434 lea edi, [ecx+esi*1]
    c.eax = c.esi;  // 00020437 mov eax, esi
loc_00020439:
    c.ebx = c.ebp - 0x54u;  // 00020439 lea ebx, [ebp-0x54]
    CallAt(c, 0x000232D0, 0x00020441);  // 0002043C call 0x000232D0
    if (R32(c.ebp - 0x3Cu) >= 0x10u) {  // 00020445 jb 0x00020453
        c.edx = R32(c.ebp - 0x50u);  // 00020447 mov edx, [ebp-0x50]
        Push(c, c.edx);  // 0002044A push edx
        CallAt(c, 0x000428D0, 0x00020450);  // 0002044B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00020450 add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00020453 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00020456 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0002045D pop edi
    c.esi = Pop(c);  // 0002045E pop esi
    c.ebx = Pop(c);  // 0002045F pop ebx
    c.esp = c.ebp;  // 00020460 mov esp, ebp
    c.ebp = Pop(c);  // 00020462 pop ebp
    return Ret(c, 0x10);  // 00020463 ret 0x10
}

// Catch_000203DE (000203DE)
void Catch_000203DE(X86Context& c) {
    c.eax = R32(c.ebp + 0x10u);  // 000203DE mov eax, [ebp+0x10]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 000203E1 imul eax, eax, 0x1C
    c.edx = R32(c.ebp - 0x34u);  // 000203E4 mov edx, [ebp-0x34]
    Push(c, c.edx);  // 000203E7 push edx
    c.ecx = R32(c.ebp + 0x8u);  // 000203E8 mov ecx, [ebp+0x08]
    c.edi = R32(c.ecx + 0x8u);  // 000203EB mov edi, [ecx+0x08]
    c.edi = c.edi + c.eax;  // 000203EE add edi, eax
    c.edx = R32(c.ebp + 0xCu);  // 000203F0 mov edx, [ebp+0x0C]
    c.eax = c.eax + c.edx;  // 000203F3 add eax, edx
    CallAt(c, 0x00023510, 0x000203FA);  // 000203F5 call 0x00023510
    c.esp = c.esp + 0x4u;  // 000203FA add esp, 0x04
    Push(c, 0x0u);  // 000203FD push 0x00
    Push(c, 0x0u);  // 000203FF push 0x00
    CallAt(c, 0x001F2302, 0x00020406);  // 00020401 call 0x001F2302
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 00020406 imul eax, eax, 0x1C
    W32(c.ebp - 0x18u, c.eax);  // 00020409 mov [ebp-0x18], eax
    c.ecx = c.ecx - c.eax;  // 0002040C sub ecx, eax
    W32(c.ebp - 0x24u, c.ecx);  // 0002040E mov [ebp-0x24], ecx
    c.eax = R32(c.ebp - 0x38u);  // 00020411 mov eax, [ebp-0x38]
    Push(c, c.eax);  // 00020414 push eax
    Push(c, c.ebx);  // 00020415 push ebx
    Push(c, c.edi);  // 00020416 push edi
    Push(c, c.ecx);  // 00020417 push ecx
    c.ecx = c.edi;  // 00020418 mov ecx, edi
    CallAt(c, 0x000235B0, 0x0002041F);  // 0002041A call 0x000235B0
    c.esp = c.esp + 0x10u;  // 0002041F add esp, 0x10
    W32(c.ebx + 0x8u, c.eax);  // 00020422 mov [ebx+0x08], eax
    c.ecx = c.edi;  // 00020425 mov ecx, edi
    c.eax = R32(c.ebp - 0x24u);  // 00020427 mov eax, [ebp-0x24]
    c.ebx = c.esi;  // 0002042A mov ebx, esi
    CallAt(c, 0x000232F0, 0x00020431);  // 0002042C call 0x000232F0
    c.ecx = R32(c.ebp - 0x18u);  // 00020431 mov ecx, [ebp-0x18]
    c.edi = c.ecx + c.esi * 1;  // 00020434 lea edi, [ecx+esi*1]
    c.eax = c.esi;  // 00020437 mov eax, esi
    c.ebx = c.ebp - 0x54u;  // 00020439 lea ebx, [ebp-0x54]
    CallAt(c, 0x000232D0, 0x00020441);  // 0002043C call 0x000232D0
    if (R32(c.ebp - 0x3Cu) >= 0x10u) {  // 00020445 jb 0x00020453
        c.edx = R32(c.ebp - 0x50u);  // 00020447 mov edx, [ebp-0x50]
        Push(c, c.edx);  // 0002044A push edx
        CallAt(c, 0x000428D0, 0x00020450);  // 0002044B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00020450 add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00020453 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00020456 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0002045D pop edi
    c.esi = Pop(c);  // 0002045E pop esi
    c.ebx = Pop(c);  // 0002045F pop ebx
    c.esp = c.ebp;  // 00020460 mov esp, ebp
    c.ebp = Pop(c);  // 00020462 pop ebp
    return Ret(c, 0x10);  // 00020463 ret 0x10
}

// Catch_00021460 (00021460)
void Catch_00021460(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 00021460 mov edx, [ebp-0x14]
    Push(c, c.edx);  // 00021463 push edx
    CallAt(c, 0x000428D0, 0x00021469);  // 00021464 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021469 add esp, 0x04
    Push(c, 0x0u);  // 0002146C push 0x00
    Push(c, 0x0u);  // 0002146E push 0x00
    CallAt(c, 0x001F2302, 0x00021475);  // 00021470 call 0x001F2302
    x86_trap(c, 0x21475, "int3");  // 00021475 int3
}

// Catch_0002164F (0002164F)
void Catch_0002164F(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0002164F mov eax, [ebp-0x14]
    Push(c, c.eax);  // 00021652 push eax
    CallAt(c, 0x000428D0, 0x00021658);  // 00021653 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021658 add esp, 0x04
    Push(c, 0x0u);  // 0002165B push 0x00
    Push(c, 0x0u);  // 0002165D push 0x00
    CallAt(c, 0x001F2302, 0x00021664);  // 0002165F call 0x001F2302
    x86_trap(c, 0x21664, "int3");  // 00021664 int3
}

// Catch_00021A8A (00021A8A)
void Catch_00021A8A(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 00021A8A mov eax, [ebp-0x18]
    Push(c, c.eax);  // 00021A8D push eax
    CallAt(c, 0x000428D0, 0x00021A93);  // 00021A8E call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021A93 add esp, 0x04
    c.edx = 0u;  // 00021A96 xor edx, edx
    Push(c, c.edx);  // 00021A98 push edx
    Push(c, c.edx);  // 00021A99 push edx
    CallAt(c, 0x001F2302, 0x00021A9F);  // 00021A9A call 0x001F2302
    x86_trap(c, 0x21A9F, "int3");  // 00021A9F int3
}

// Catch_00021B10 (00021B10)
void Catch_00021B10(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 00021B10 mov edx, [ebp-0x14]
    Push(c, c.edx);  // 00021B13 push edx
    CallAt(c, 0x000428D0, 0x00021B19);  // 00021B14 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021B19 add esp, 0x04
    Push(c, 0x0u);  // 00021B1C push 0x00
    Push(c, 0x0u);  // 00021B1E push 0x00
    CallAt(c, 0x001F2302, 0x00021B25);  // 00021B20 call 0x001F2302
    x86_trap(c, 0x21B25, "int3");  // 00021B25 int3
}

// Catch_00021F6A (00021F6A)
void Catch_00021F6A(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 00021F6A mov eax, [ebp-0x18]
    Push(c, c.eax);  // 00021F6D push eax
    CallAt(c, 0x000428D0, 0x00021F73);  // 00021F6E call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021F73 add esp, 0x04
    c.edx = 0u;  // 00021F76 xor edx, edx
    Push(c, c.edx);  // 00021F78 push edx
    Push(c, c.edx);  // 00021F79 push edx
    CallAt(c, 0x001F2302, 0x00021F7F);  // 00021F7A call 0x001F2302
    x86_trap(c, 0x21F7F, "int3");  // 00021F7F int3
}

// Catch_00021FF0 (00021FF0)
void Catch_00021FF0(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 00021FF0 mov edx, [ebp-0x14]
    Push(c, c.edx);  // 00021FF3 push edx
    CallAt(c, 0x000428D0, 0x00021FF9);  // 00021FF4 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00021FF9 add esp, 0x04
    Push(c, 0x0u);  // 00021FFC push 0x00
    Push(c, 0x0u);  // 00021FFE push 0x00
    CallAt(c, 0x001F2302, 0x00022005);  // 00022000 call 0x001F2302
    x86_trap(c, 0x22005, "int3");  // 00022005 int3
}

// Catch_000224EA (000224EA)
void Catch_000224EA(X86Context& c) {
    c.eax = R32(c.ebp - 0x18u);  // 000224EA mov eax, [ebp-0x18]
    Push(c, c.eax);  // 000224ED push eax
    CallAt(c, 0x000428D0, 0x000224F3);  // 000224EE call 0x000428D0
    c.esp = c.esp + 0x4u;  // 000224F3 add esp, 0x04
    c.edx = 0u;  // 000224F6 xor edx, edx
    Push(c, c.edx);  // 000224F8 push edx
    Push(c, c.edx);  // 000224F9 push edx
    CallAt(c, 0x001F2302, 0x000224FF);  // 000224FA call 0x001F2302
    x86_trap(c, 0x224FF, "int3");  // 000224FF int3
}

// Catch_00023454 (00023454)
void Catch_00023454(X86Context& c) {
    c.ebx = R32(c.ebp - 0x14u);  // 00023454 mov ebx, [ebp-0x14]
    if (c.ebx == R32(c.ebp + 0x10u)) goto loc_00023476;  // 0002345A jz 0x00023476
    c.esi = R32(c.ebp + 0x8u);  // 0002345C mov esi, [ebp+0x08]
loc_00023460:
    c.eax = R32(c.ebp + 0xCu);  // 00023460 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00023463 mov eax, [eax+0x04]
    Push(c, c.eax);  // 00023466 push eax
    c.edi = c.ebp - 0x18u;  // 00023467 lea edi, [ebp-0x18]
    CallAt(c, 0x000157D0, 0x0002346F);  // 0002346A call 0x000157D0
    c.ebx = R32(c.ebx);  // 0002346F mov ebx, [ebx]
    if (c.ebx != R32(c.ebp + 0x10u)) goto loc_00023460;  // 00023474 jnz 0x00023460
loc_00023476:
    Push(c, 0x0u);  // 00023476 push 0x00
    Push(c, 0x0u);  // 00023478 push 0x00
    CallAt(c, 0x001F2302, 0x0002347F);  // 0002347A call 0x001F2302
    x86_trap(c, 0x2347F, "int3");  // 0002347F int3
}

// Catch_000234E3 (000234E3)
void Catch_000234E3(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 000234E3 mov esi, [ebp-0x14]
    c.edi = R32(c.ebp + 0x8u);  // 000234E6 mov edi, [ebp+0x08]
    if (c.esi == c.edi) goto loc_000234FC;  // 000234EB jz 0x000234FC
    // 000234ED lea ecx, [ecx] (filler)
loc_000234F0:
    CallAt(c, 0x00023580, 0x000234F5);  // 000234F0 call 0x00023580
    c.esi = c.esi + 0x1Cu;  // 000234F5 add esi, 0x1C
    if (c.esi != c.edi) goto loc_000234F0;  // 000234FA jnz 0x000234F0
loc_000234FC:
    Push(c, 0x0u);  // 000234FC push 0x00
    Push(c, 0x0u);  // 000234FE push 0x00
    CallAt(c, 0x001F2302, 0x00023505);  // 00023500 call 0x001F2302
    x86_trap(c, 0x23505, "int3");  // 00023505 int3
}

// Catch_00023617 (00023617)
void Catch_00023617(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 00023617 mov esi, [ebp-0x14]
    c.edi = R32(c.ebp + 0xCu);  // 0002361A mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0002362D;  // 0002361F jz 0x0002362D
loc_00023621:
    CallAt(c, 0x00023580, 0x00023626);  // 00023621 call 0x00023580
    c.esi = c.esi + 0x1Cu;  // 00023626 add esi, 0x1C
    if (c.esi != c.edi) goto loc_00023621;  // 0002362B jnz 0x00023621
loc_0002362D:
    Push(c, 0x0u);  // 0002362D push 0x00
    Push(c, 0x0u);  // 0002362F push 0x00
    CallAt(c, 0x001F2302, 0x00023636);  // 00023631 call 0x001F2302
    x86_trap(c, 0x23636, "int3");  // 00023636 int3
}

// Catch_00028C5B (00028C5B)
void Catch_00028C5B(X86Context& c) {
    c.ecx = R32(c.ebp + 0x8u);  // 00028C5B mov ecx, [ebp+0x08]
    CallAt(c, 0x00028AD0, 0x00028C63);  // 00028C5E call 0x00028AD0
    Push(c, 0x0u);  // 00028C63 push 0x00
    Push(c, 0x0u);  // 00028C65 push 0x00
    CallAt(c, 0x001F2302, 0x00028C6C);  // 00028C67 call 0x001F2302
    x86_trap(c, 0x28C6C, "int3");  // 00028C6C int3
}

// Catch_00028DD8 (00028DD8)
void Catch_00028DD8(X86Context& c) {
    c.eax = R32(c.ebp - 0x20u);  // 00028DD8 mov eax, [ebp-0x20]
    Push(c, c.eax);  // 00028DDB push eax
    CallAt(c, 0x000428D0, 0x00028DE1);  // 00028DDC call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00028DE1 add esp, 0x04
    Push(c, 0x0u);  // 00028DE4 push 0x00
    Push(c, 0x0u);  // 00028DE6 push 0x00
    CallAt(c, 0x001F2302, 0x00028DED);  // 00028DE8 call 0x001F2302
    c.edx = R32(c.esi + 0x8u);  // 00028DED mov edx, [esi+0x08]
    W32(c.ebp - 0x2Cu, c.edx);  // 00028DF0 mov [ebp-0x2C], edx
    c.ecx = c.edx;  // 00028DF3 mov ecx, edx
    c.edi = R32(c.ebp + 0x8u);  // 00028DF5 mov edi, [ebp+0x08]
    c.ecx = c.ecx - c.edi;  // 00028DF8 sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00028DFA sar ecx, 0x02
    c.eax = c.ebx * 4;  // 00028DFD lea eax, [ebx*4]
    W32(c.ebp - 0x1Cu, c.eax);  // 00028E04 mov [ebp-0x1C], eax
    if (c.ecx >= c.ebx) goto loc_00028E84;  // 00028E09 jnb 0x00028E84
    c.eax = c.eax + c.edi;  // 00028E0B add eax, edi
    c.ecx = R32(c.ebp - 0x38u);  // 00028E0D mov ecx, [ebp-0x38]
    Push(c, c.ecx);  // 00028E10 push ecx
    Push(c, c.eax);  // 00028E11 push eax
    Push(c, c.edi);  // 00028E12 push edi
    CallAt(c, 0x0001B880, 0x00028E18);  // 00028E13 call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E18 add esp, 0x0C
    W32(c.ebp - 0x4u, 0x2u);  // 00028E1B mov dword ptr [ebp-0x04], 0x02
    c.eax = R32(c.esi + 0x8u);  // 00028E22 mov eax, [esi+0x08]
    c.edx = c.eax;  // 00028E25 mov edx, eax
    c.edx = c.edx - c.edi;  // 00028E27 sub edx, edi
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028E29 sar edx, 0x02
    c.ebx = c.ebx - c.edx;  // 00028E2C sub ebx, edx
    W32(c.ebp - 0x3Cu, c.ebx);  // 00028E2E mov [ebp-0x3C], ebx
    W32(c.ebp - 0x40u, c.eax);  // 00028E31 mov [ebp-0x40], eax
    W32(c.ebp - 0x44u, c.eax);  // 00028E34 mov [ebp-0x44], eax
    c.ecx = R32(c.ebp - 0x48u);  // 00028E37 mov ecx, [ebp-0x48]
    W8(c.ebp - 0x12u, uint8_t((c.ecx & 0xFF)));  // 00028E3A mov byte ptr [ebp-0x12], cl
    Push(c, c.ecx);  // 00028E3D push ecx
    Push(c, c.ebx);  // 00028E3E push ebx
    Push(c, c.eax);  // 00028E3F push eax
    c.edx = c.ebp - 0x18u;  // 00028E40 lea edx, [ebp-0x18]
    CallAt(c, 0x0001B810, 0x00028E48);  // 00028E43 call 0x0001B810
    c.esp = c.esp + 0xCu;  // 00028E48 add esp, 0x0C
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028E4B mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.ebp - 0x1Cu);  // 00028E52 mov eax, [ebp-0x1C]
    c.edx = R32(c.esi + 0x8u);  // 00028E55 mov edx, [esi+0x08]
    c.edx = c.edx + c.eax;  // 00028E58 add edx, eax
    W32(c.esi + 0x8u, c.edx);  // 00028E5A mov [esi+0x08], edx
    c.esi = c.edx;  // 00028E5D mov esi, edx
    c.esi = c.esi - c.eax;  // 00028E5F sub esi, eax
    if (c.edi == c.esi) goto loc_00028EBC;  // 00028E63 jz 0x00028EBC
loc_00028E65:
    c.eax = R32(c.ebp - 0x18u);  // 00028E65 mov eax, [ebp-0x18]
    W32(c.edi, c.eax);  // 00028E68 mov [edi], eax
    c.edi = c.edi + 0x4u;  // 00028E6A add edi, 0x04
    if (c.edi != c.esi) goto loc_00028E65;  // 00028E6F jnz 0x00028E65
    c.ecx = R32(c.ebp - 0xCu);  // 00028E71 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028E74 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028E7B pop edi
    c.esi = Pop(c);  // 00028E7C pop esi
    c.ebx = Pop(c);  // 00028E7D pop ebx
    c.esp = c.ebp;  // 00028E7E mov esp, ebp
    c.ebp = Pop(c);  // 00028E80 pop ebp
    return Ret(c, 0x8);  // 00028E81 ret 0x08
loc_00028E84:
    c.ebx = c.edx;  // 00028E84 mov ebx, edx
    c.ebx = c.ebx - c.eax;  // 00028E86 sub ebx, eax
    c.ecx = R32(c.ebp - 0x4Cu);  // 00028E88 mov ecx, [ebp-0x4C]
    Push(c, c.ecx);  // 00028E8B push ecx
    Push(c, c.edx);  // 00028E8C push edx
    Push(c, c.ebx);  // 00028E8D push ebx
    CallAt(c, 0x0001B880, 0x00028E93);  // 00028E8E call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E93 add esp, 0x0C
    W32(c.esi + 0x8u, c.eax);  // 00028E96 mov [esi+0x08], eax
    c.eax = R32(c.ebp - 0x2Cu);  // 00028E99 mov eax, [ebp-0x2C]
    c.ecx = c.ebx;  // 00028E9C mov ecx, ebx
    c.edx = c.edi;  // 00028E9E mov edx, edi
    CallAt(c, 0x0001B640, 0x00028EA5);  // 00028EA0 call 0x0001B640
    c.edx = R32(c.ebp - 0x1Cu);  // 00028EA5 mov edx, [ebp-0x1C]
    c.eax = c.edx + c.edi * 1;  // 00028EA8 lea eax, [edx+edi*1]
    if (c.edi == c.eax) goto loc_00028EBC;  // 00028EAD jz 0x00028EBC
loc_00028EB0:
    c.ecx = R32(c.ebp - 0x18u);  // 00028EB0 mov ecx, [ebp-0x18]
    W32(c.edi, c.ecx);  // 00028EB3 mov [edi], ecx
    c.edi = c.edi + 0x4u;  // 00028EB5 add edi, 0x04
    if (c.edi != c.eax) goto loc_00028EB0;  // 00028EBA jnz 0x00028EB0
loc_00028EBC:
    c.ecx = R32(c.ebp - 0xCu);  // 00028EBC mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028EBF mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028EC6 pop edi
    c.esi = Pop(c);  // 00028EC7 pop esi
    c.ebx = Pop(c);  // 00028EC8 pop ebx
    c.esp = c.ebp;  // 00028EC9 mov esp, ebp
    c.ebp = Pop(c);  // 00028ECB pop ebp
    return Ret(c, 0x8);  // 00028ECC ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00015461) { decomp::exact::Catch_00015461(ctx); }
DECOMP_FUNC(00015488) { decomp::exact::Catch_00015488(ctx); }
DECOMP_FUNC(00015506) { decomp::exact::Catch_00015506(ctx); }
DECOMP_FUNC(000155AF) { decomp::exact::Catch_000155AF(ctx); }
DECOMP_FUNC(00015638) { decomp::exact::Catch_00015638(ctx); }
DECOMP_FUNC(000156DB) { decomp::exact::Catch_000156DB(ctx); }
DECOMP_FUNC(000158BE) { decomp::exact::Catch_000158BE(ctx); }
DECOMP_FUNC(0001FEC9) { decomp::exact::Catch_0001FEC9(ctx); }
DECOMP_FUNC(0002032E) { decomp::exact::Catch_0002032E(ctx); }
DECOMP_FUNC(000203DE) { decomp::exact::Catch_000203DE(ctx); }
DECOMP_FUNC(00021460) { decomp::exact::Catch_00021460(ctx); }
DECOMP_FUNC(0002164F) { decomp::exact::Catch_0002164F(ctx); }
DECOMP_FUNC(00021A8A) { decomp::exact::Catch_00021A8A(ctx); }
DECOMP_FUNC(00021B10) { decomp::exact::Catch_00021B10(ctx); }
DECOMP_FUNC(00021F6A) { decomp::exact::Catch_00021F6A(ctx); }
DECOMP_FUNC(00021FF0) { decomp::exact::Catch_00021FF0(ctx); }
DECOMP_FUNC(000224EA) { decomp::exact::Catch_000224EA(ctx); }
DECOMP_FUNC(00023454) { decomp::exact::Catch_00023454(ctx); }
DECOMP_FUNC(000234E3) { decomp::exact::Catch_000234E3(ctx); }
DECOMP_FUNC(00023617) { decomp::exact::Catch_00023617(ctx); }
DECOMP_FUNC(00028C5B) { decomp::exact::Catch_00028C5B(ctx); }
DECOMP_FUNC(00028DD8) { decomp::exact::Catch_00028DD8(ctx); }
