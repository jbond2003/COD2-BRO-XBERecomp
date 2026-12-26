// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0011F3B0 (0011F3B0): not in the symbol list
void Func_0011F3B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0011F3B0 push 0xFFFFFFFF
    c.eax = R32(c.fs_base);  // 0011F3B2 mov eax, fs:[0x00000000]
    Push(c, 0x36B052u);  // 0011F3B8 push 0x36B052
    Push(c, c.eax);  // 0011F3BD push eax
    c.eax = 0x1008u;  // 0011F3BE mov eax, 0x1008
    W32(c.fs_base, c.esp);  // 0011F3C3 mov fs:[0x00000000], esp
    CallAt(c, 0x001F0FB0, 0x0011F3CF);  // 0011F3CA call 0x001F0FB0
    Push(c, c.ebx);  // 0011F3CF push ebx
    Push(c, c.ebp);  // 0011F3D0 push ebp
    Push(c, c.esi);  // 0011F3D1 push esi
    Push(c, c.edi);  // 0011F3D2 push edi
    c.edi = R32(c.esp + 0x1028u);  // 0011F3D3 mov edi, [esp+0x1028]
    c.ebx = 0u;  // 0011F3DA xor ebx, ebx
    Push(c, c.ebx);  // 0011F3DC push ebx
    Push(c, c.ebx);  // 0011F3DD push ebx
    c.ecx = c.edi;  // 0011F3DE mov ecx, edi
    CallAt(c, 0x0045D480, 0x0011F3E5);  // 0011F3E0 call 0x0045D480
    W32(c.esp + 0x10u, c.ebx);  // 0011F3E5 mov [esp+0x10], ebx
    W32(c.esp + 0x1020u, c.ebx);  // 0011F3E9 mov [esp+0x1020], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0011F3F0 mov [esp+0x14], ebx
    Push(c, 0x400u);  // 0011F3F4 push 0x400
    c.eax = c.esp + 0x1Cu;  // 0011F3F9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0011F3FD push eax
    c.ecx = c.esp + 0x18u;  // 0011F3FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0011F402 push ecx
    c.edx = c.esp + 0x20u;  // 0011F403 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0011F407 push edx
    W8(c.esp + 0x1030u, uint8_t(0x1u));  // 0011F408 mov byte ptr [esp+0x1030], 0x01
    CallAt(c, R32(0x9221D0u), 0x0011F416);  // 0011F410 call [0x009221D0]
    c.ebp = c.eax;  // 0011F416 mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 0011F418 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0011F41C add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1020u, uint8_t((c.ebx & 0xFF)));  // 0011F421 mov byte ptr [esp+0x1020], bl
    if (ua == ub) goto loc_0011F440;  // 0011F428 jz 0x0011F440
    c.ecx = c.eax;  // 0011F42A mov ecx, eax
    c.eax = c.eax + 0x4u;  // 0011F42C add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 0011F42F dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t((c.ebx & 0xFFFF))) goto loc_0011F440;  // 0011F435 jnle 0x0011F440
    Push(c, c.ecx);  // 0011F437 push ecx
    CallAt(c, 0x002F5E10, 0x0011F43D);  // 0011F438 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011F43D add esp, 0x04
loc_0011F440:
    c.eax = R32(c.esp + 0x10u);  // 0011F440 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1020u, 0xFFFFFFFFu);  // 0011F446 mov dword ptr [esp+0x1020], 0xFFFFFFFF
    if (ua == ub) goto loc_0011F469;  // 0011F451 jz 0x0011F469
    c.ecx = c.eax;  // 0011F453 mov ecx, eax
    c.eax = c.eax + 0x4u;  // 0011F455 add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 0011F458 dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t((c.ebx & 0xFFFF))) goto loc_0011F469;  // 0011F45E jnle 0x0011F469
    Push(c, c.ecx);  // 0011F460 push ecx
    CallAt(c, 0x002F5E10, 0x0011F466);  // 0011F461 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011F466 add esp, 0x04
loc_0011F469:
    c.eax = R32(c.edi + 0x8u);  // 0011F469 mov eax, [edi+0x08]
    c.eax = c.eax + c.ebp;  // 0011F46C add eax, ebp
    Push(c, c.eax);  // 0011F46E push eax
    c.ecx = c.edi;  // 0011F46F mov ecx, edi
    CallAt(c, 0x0011F6A0, 0x0011F476);  // 0011F471 call 0x0011F6A0
    c.esi = 0u;  // 0011F476 xor esi, esi
    if (int32_t(c.ebp) <= int32_t(c.ebx)) goto loc_0011F4A2;  // 0011F47A jle 0x0011F4A2
    // 0011F47C lea esp, [esp] (filler)
loc_0011F480:
    c.eax = R32(c.esp + c.esi * 4 + 0x18u);  // 0011F480 mov eax, [esp+esi*4+0x18]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0011F487 mov [esp+0x10], eax
    if (ua == ub) {  // 0011F48B jnz 0x0011F491
        W32(c.esp + 0x10u, c.ebx);  // 0011F48D mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x10u;  // 0011F491 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0011F495 push ecx
    c.ecx = c.edi;  // 0011F496 mov ecx, edi
    CallAt(c, 0x001E5EC0, 0x0011F49D);  // 0011F498 call 0x001E5EC0
    c.esi = c.esi + 1u;  // 0011F49D inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_0011F480;  // 0011F4A0 jl 0x0011F480
loc_0011F4A2:
    c.ecx = R32(c.esp + 0x1018u);  // 0011F4A2 mov ecx, [esp+0x1018]
    c.edi = Pop(c);  // 0011F4A9 pop edi
    c.esi = Pop(c);  // 0011F4AA pop esi
    c.ebp = Pop(c);  // 0011F4AB pop ebp
    c.ebx = Pop(c);  // 0011F4AC pop ebx
    W32(c.fs_base, c.ecx);  // 0011F4AD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1014u;  // 0011F4B4 add esp, 0x1014
    return Ret(c);  // 0011F4BA ret
}

// Func_0011F4C0 (0011F4C0): not in the symbol list
void Func_0011F4C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0011F4C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011F4C6 push 0xFFFFFFFF
    Push(c, 0x36B072u);  // 0011F4C8 push 0x36B072
    Push(c, c.eax);  // 0011F4CD push eax
    c.eax = 0x1008u;  // 0011F4CE mov eax, 0x1008
    W32(c.fs_base, c.esp);  // 0011F4D3 mov fs:[0x00000000], esp
    CallAt(c, 0x001F0FB0, 0x0011F4DF);  // 0011F4DA call 0x001F0FB0
    Push(c, c.ebx);  // 0011F4DF push ebx
    Push(c, c.ebp);  // 0011F4E0 push ebp
    c.ebp = R32(c.esp + 0x1020u);  // 0011F4E1 mov ebp, [esp+0x1020]
    Push(c, c.edi);  // 0011F4E8 push edi
    c.ebx = 0u;  // 0011F4E9 xor ebx, ebx
    Push(c, c.ebx);  // 0011F4EB push ebx
    Push(c, c.ebx);  // 0011F4EC push ebx
    c.ecx = c.ebp;  // 0011F4ED mov ecx, ebp
    CallAt(c, 0x0045C4A0, 0x0011F4F4);  // 0011F4EF call 0x0045C4A0
    W32(c.esp + 0xCu, c.ebx);  // 0011F4F4 mov [esp+0x0C], ebx
    W32(c.esp + 0x101Cu, c.ebx);  // 0011F4F8 mov [esp+0x101C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0011F4FF mov [esp+0x10], ebx
    Push(c, 0x400u);  // 0011F503 push 0x400
    c.eax = c.esp + 0x18u;  // 0011F508 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0011F50C push eax
    c.ecx = c.esp + 0x14u;  // 0011F50D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0011F511 push ecx
    c.edx = c.esp + 0x1Cu;  // 0011F512 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0011F516 push edx
    W8(c.esp + 0x102Cu, uint8_t(0x1u));  // 0011F517 mov byte ptr [esp+0x102C], 0x01
    CallAt(c, R32(0x9221D0u), 0x0011F525);  // 0011F51F call [0x009221D0]
    c.edi = c.eax;  // 0011F525 mov edi, eax
    c.eax = R32(c.esp + 0x20u);  // 0011F527 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0011F52B add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x101Cu, uint8_t((c.ebx & 0xFF)));  // 0011F530 mov byte ptr [esp+0x101C], bl
    if (ua == ub) goto loc_0011F54F;  // 0011F537 jz 0x0011F54F
    c.ecx = c.eax;  // 0011F539 mov ecx, eax
    c.eax = c.eax + 0x4u;  // 0011F53B add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 0011F53E dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t((c.ebx & 0xFFFF))) goto loc_0011F54F;  // 0011F544 jnle 0x0011F54F
    Push(c, c.ecx);  // 0011F546 push ecx
    CallAt(c, 0x002F5E10, 0x0011F54C);  // 0011F547 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011F54C add esp, 0x04
loc_0011F54F:
    c.eax = R32(c.esp + 0xCu);  // 0011F54F mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x101Cu, 0xFFFFFFFFu);  // 0011F555 mov dword ptr [esp+0x101C], 0xFFFFFFFF
    if (ua == ub) goto loc_0011F578;  // 0011F560 jz 0x0011F578
    c.ecx = c.eax;  // 0011F562 mov ecx, eax
    c.eax = c.eax + 0x4u;  // 0011F564 add eax, 0x04
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) - 1u));  // 0011F567 dec word ptr [eax]
    if (int16_t(uint32_t(R16(c.eax))) > int16_t((c.ebx & 0xFFFF))) goto loc_0011F578;  // 0011F56D jnle 0x0011F578
    Push(c, c.ecx);  // 0011F56F push ecx
    CallAt(c, 0x002F5E10, 0x0011F575);  // 0011F570 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011F575 add esp, 0x04
loc_0011F578:
    if (int32_t(c.edi) <= int32_t(c.ebx)) goto loc_0011F5AA;  // 0011F57A jle 0x0011F5AA
    c.eax = R32(c.ebp + 0x8u);  // 0011F57C mov eax, [ebp+0x08]
    Push(c, c.esi);  // 0011F57F push esi
    c.eax = c.eax + c.edi;  // 0011F580 add eax, edi
    Push(c, c.eax);  // 0011F582 push eax
    c.ecx = c.ebp;  // 0011F583 mov ecx, ebp
    CallAt(c, 0x0011F6F0, 0x0011F58A);  // 0011F585 call 0x0011F6F0
    c.esi = 0u;  // 0011F58A xor esi, esi
    if (int32_t(c.edi) <= int32_t(c.ebx)) goto loc_0011F5A9;  // 0011F58E jle 0x0011F5A9
loc_0011F590:
    c.ecx = R32(c.esp + c.esi * 4 + 0x18u);  // 0011F590 mov ecx, [esp+esi*4+0x18]
    c.edx = c.esp + 0x10u;  // 0011F594 lea edx, [esp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 0011F598 mov [esp+0x10], ecx
    Push(c, c.edx);  // 0011F59C push edx
    c.ecx = c.ebp;  // 0011F59D mov ecx, ebp
    CallAt(c, 0x0045C550, 0x0011F5A4);  // 0011F59F call 0x0045C550
    c.esi = c.esi + 1u;  // 0011F5A4 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0011F590;  // 0011F5A7 jl 0x0011F590
loc_0011F5A9:
    c.esi = Pop(c);  // 0011F5A9 pop esi
loc_0011F5AA:
    c.ecx = R32(c.esp + 0x1014u);  // 0011F5AA mov ecx, [esp+0x1014]
    c.edi = Pop(c);  // 0011F5B1 pop edi
    c.ebp = Pop(c);  // 0011F5B2 pop ebp
    c.ebx = Pop(c);  // 0011F5B3 pop ebx
    W32(c.fs_base, c.ecx);  // 0011F5B4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1014u;  // 0011F5BB add esp, 0x1014
    return Ret(c);  // 0011F5C1 ret
}

// Func_0030F550 (0030F550): not in the symbol list
void Func_0030F550(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0030F550 mov eax, [esp+0x04]
    c.esp = c.esp - 0x200u;  // 0030F554 sub esp, 0x200
    ua = c.eax;
    Push(c, c.ebx);  // 0030F55C push ebx
    c.ebx = c.ecx;  // 0030F55D mov ebx, ecx
    if (ua == 0) {  // 0030F55F jnz 0x0030F56B
        c.ebx = Pop(c);  // 0030F561 pop ebx
        c.esp = c.esp + 0x200u;  // 0030F562 add esp, 0x200
        return Ret(c, 0x4);  // 0030F568 ret 0x04
    }
    Push(c, c.edi);  // 0030F56B push edi
    Push(c, 0x200u);  // 0030F56C push 0x200
    Push(c, c.eax);  // 0030F571 push eax
    c.eax = c.esp + 0x10u;  // 0030F572 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0030F576 push eax
    CallAt(c, 0x001EED80, 0x0030F57C);  // 0030F577 call 0x001EED80
    c.eax = 0u;  // 0030F57C xor eax, eax
    c.ecx = 0x80u;  // 0030F57E mov ecx, 0x80
    c.edi = 0x926E88u;  // 0030F583 mov edi, 0x926E88
    x86_rep_stos(c, kernel::g_base, 4);  // 0030F588 rep stosd
    c.ecx = c.esp + 0x14u;  // 0030F58A lea ecx, [esp+0x14]
    Push(c, 0x82D6E4u);  // 0030F58E push 0x82D6E4
    Push(c, c.ecx);  // 0030F593 push ecx
    CallAt(c, 0x001EEEA4, 0x0030F599);  // 0030F594 call 0x001EEEA4
    c.esp = c.esp + 0x14u;  // 0030F599 add esp, 0x14
    if (c.eax == 0) goto loc_0030F607;  // 0030F59E jz 0x0030F607
    Push(c, c.esi);  // 0030F5A0 push esi
loc_0030F5A1:
    c.edx = R32(c.ebx);  // 0030F5A1 mov edx, [ebx]
    Push(c, c.eax);  // 0030F5A3 push eax
    c.ecx = c.ebx;  // 0030F5A4 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x138u), 0x0030F5AC);  // 0030F5A6 call [edx+0x138]
    if (c.eax == 0) goto loc_0030F5D9;  // 0030F5AE jz 0x0030F5D9
    c.edx = c.eax;  // 0030F5B0 mov edx, eax
loc_0030F5B2:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0030F5B2 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0030F5B4 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0030F5B2;  // 0030F5B7 jnz 0x0030F5B2
    c.edi = 0x926E88u;  // 0030F5B9 mov edi, 0x926E88
    c.eax = c.eax - c.edx;  // 0030F5BE sub eax, edx
    c.edi = c.edi - 1u;  // 0030F5C0 dec edi
loc_0030F5C1:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0030F5C1 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0030F5C4 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0030F5C1;  // 0030F5C7 jnz 0x0030F5C1
    c.ecx = c.eax;  // 0030F5C9 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0030F5CB shr ecx, 0x02
    c.esi = c.edx;  // 0030F5CE mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0030F5D0 rep movsd
    c.ecx = c.eax;  // 0030F5D2 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0030F5D4 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0030F5D7 rep movsb
loc_0030F5D9:
    Push(c, 0x82D6E4u);  // 0030F5D9 push 0x82D6E4
    Push(c, 0x0u);  // 0030F5DE push 0x00
    CallAt(c, 0x001EEEA4, 0x0030F5E5);  // 0030F5E0 call 0x001EEEA4
    c.esp = c.esp + 0x8u;  // 0030F5E5 add esp, 0x08
    if (c.eax == 0) goto loc_0030F606;  // 0030F5EA jz 0x0030F606
    c.edi = 0x926E88u;  // 0030F5EC mov edi, 0x926E88
    c.edi = c.edi - 1u;  // 0030F5F1 dec edi
loc_0030F5F2:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0030F5F2 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0030F5F5 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0030F5F2;  // 0030F5F8 jnz 0x0030F5F2
    SetLow16(c.ecx, uint32_t(R16(0x82D6E4u)));  // 0030F5FA mov cx, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.ecx & 0xFFFF)));  // 0030F601 mov word ptr [edi], cx
    goto loc_0030F5A1;  // 0030F604 jmp 0x0030F5A1
loc_0030F606:
    c.esi = Pop(c);  // 0030F606 pop esi
loc_0030F607:
    c.edi = Pop(c);  // 0030F607 pop edi
    c.eax = 0x926E88u;  // 0030F608 mov eax, 0x926E88
    c.ebx = Pop(c);  // 0030F60D pop ebx
    c.esp = c.esp + 0x200u;  // 0030F60E add esp, 0x200
    return Ret(c, 0x4);  // 0030F614 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011F3B0) { decomp::exact::Func_0011F3B0(ctx); }
DECOMP_FUNC(0011F4C0) { decomp::exact::Func_0011F4C0(ctx); }
DECOMP_FUNC(0030F550) { decomp::exact::Func_0030F550(ctx); }
