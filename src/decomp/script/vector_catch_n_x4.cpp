// script/vector_catch_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Catch_0017CE0E (0017CE0E)
void Catch_0017CE0E(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0017CE0E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0017CE11 push edx
    CallAt(c, 0x002F5E10, 0x0017CE17);  // 0017CE12 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017CE17 add esp, 0x04
    c.edx = 0u;  // 0017CE1A xor edx, edx
    Push(c, c.edx);  // 0017CE1C push edx
    Push(c, c.edx);  // 0017CE1D push edx
    CallAt(c, 0x001F2302, 0x0017CE23);  // 0017CE1E call 0x001F2302
    x86_trap(c, 0x17CE23, "int3");  // 0017CE23 int3
}

// Catch_0017D061 (0017D061)
void Catch_0017D061(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017D061 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017D064 push eax
    CallAt(c, 0x002F5E10, 0x0017D06A);  // 0017D065 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017D06A add esp, 0x04
    Push(c, 0x0u);  // 0017D06D push 0x00
    Push(c, 0x0u);  // 0017D06F push 0x00
    CallAt(c, 0x001F2302, 0x0017D076);  // 0017D071 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017D076 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D079 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D07C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D07E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D080 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D085 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D08C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D08F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D092 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D093 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D096 push esi
    if (ua < ub) {  // 0017D097 jnb 0x0017D0F6
        c.ecx = c.ecx + c.edi;  // 0017D099 add ecx, edi
        Push(c, c.ecx);  // 0017D09B push ecx
        Push(c, c.eax);  // 0017D09C push eax
        Push(c, c.edi);  // 0017D09D push edi
        CallAt(c, 0x0017BBB0, 0x0017D0A3);  // 0017D09E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D0A3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D0A6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D0A8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D0AB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D0AD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D0B0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D0B1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D0B4 sub ebx, edx
        Push(c, c.ebx);  // 0017D0B6 push ebx
        Push(c, c.eax);  // 0017D0B7 push eax
        c.ecx = c.esi;  // 0017D0B8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D0BA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D0C6);  // 0017D0C1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D0C6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D0C9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D0CC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D0CE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D0D1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D0D4 mov esi, ebx
        Push(c, c.ecx);  // 0017D0D6 push ecx
        c.esi = c.esi - c.eax;  // 0017D0D7 sub esi, eax
        Push(c, c.esi);  // 0017D0D9 push esi
        Push(c, c.edi);  // 0017D0DA push edi
        CallAt(c, 0x0017B630, 0x0017D0E0);  // 0017D0DB call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D0E0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D0E3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D0E6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D0ED pop edi
        c.esi = Pop(c);  // 0017D0EE pop esi
        c.ebx = Pop(c);  // 0017D0EF pop ebx
        c.esp = c.ebp;  // 0017D0F0 mov esp, ebp
        c.ebp = Pop(c);  // 0017D0F2 pop ebp
        return Ret(c, 0xC);  // 0017D0F3 ret 0x0C
    }
    Push(c, c.eax);  // 0017D0F6 push eax
    c.ebx = c.eax;  // 0017D0F7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D0F9 sub ebx, ecx
    Push(c, c.eax);  // 0017D0FB push eax
    Push(c, c.ebx);  // 0017D0FC push ebx
    CallAt(c, 0x0017BBB0, 0x0017D102);  // 0017D0FD call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D102 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D105 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D108 push eax
    Push(c, c.ebx);  // 0017D109 push ebx
    Push(c, c.edi);  // 0017D10A push edi
    CallAt(c, 0x0017B650, 0x0017D110);  // 0017D10B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D110 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D113 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D116 push ecx
    c.edx = c.edx + c.edi;  // 0017D117 add edx, edi
    Push(c, c.edx);  // 0017D119 push edx
    Push(c, c.edi);  // 0017D11A push edi
    CallAt(c, 0x0017B630, 0x0017D120);  // 0017D11B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D120 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017D123 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D126 pop edi
    c.esi = Pop(c);  // 0017D127 pop esi
    W32(c.fs_base, c.ecx);  // 0017D128 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D12F pop ebx
    c.esp = c.ebp;  // 0017D130 mov esp, ebp
    c.ebp = Pop(c);  // 0017D132 pop ebp
    return Ret(c, 0xC);  // 0017D133 ret 0x0C
}

// Catch_0017D2B1 (0017D2B1)
void Catch_0017D2B1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017D2B1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017D2B4 push eax
    CallAt(c, 0x002F5E10, 0x0017D2BA);  // 0017D2B5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017D2BA add esp, 0x04
    Push(c, 0x0u);  // 0017D2BD push 0x00
    Push(c, 0x0u);  // 0017D2BF push 0x00
    CallAt(c, 0x001F2302, 0x0017D2C6);  // 0017D2C1 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017D2C6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D2C9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D2CC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D2CE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D2D0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D2D5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D2DC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D2DF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D2E2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D2E3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D2E6 push esi
    if (ua < ub) {  // 0017D2E7 jnb 0x0017D346
        c.ecx = c.ecx + c.edi;  // 0017D2E9 add ecx, edi
        Push(c, c.ecx);  // 0017D2EB push ecx
        Push(c, c.eax);  // 0017D2EC push eax
        Push(c, c.edi);  // 0017D2ED push edi
        CallAt(c, 0x0017BBB0, 0x0017D2F3);  // 0017D2EE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D2F3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D2F6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D2F8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D2FB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D2FD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D300 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D301 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D304 sub ebx, edx
        Push(c, c.ebx);  // 0017D306 push ebx
        Push(c, c.eax);  // 0017D307 push eax
        c.ecx = c.esi;  // 0017D308 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D30A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D316);  // 0017D311 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D316 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D319 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D31C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D31E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D321 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D324 mov esi, ebx
        Push(c, c.ecx);  // 0017D326 push ecx
        c.esi = c.esi - c.eax;  // 0017D327 sub esi, eax
        Push(c, c.esi);  // 0017D329 push esi
        Push(c, c.edi);  // 0017D32A push edi
        CallAt(c, 0x0017B630, 0x0017D330);  // 0017D32B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D330 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D333 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D336 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D33D pop edi
        c.esi = Pop(c);  // 0017D33E pop esi
        c.ebx = Pop(c);  // 0017D33F pop ebx
        c.esp = c.ebp;  // 0017D340 mov esp, ebp
        c.ebp = Pop(c);  // 0017D342 pop ebp
        return Ret(c, 0xC);  // 0017D343 ret 0x0C
    }
    Push(c, c.eax);  // 0017D346 push eax
    c.ebx = c.eax;  // 0017D347 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D349 sub ebx, ecx
    Push(c, c.eax);  // 0017D34B push eax
    Push(c, c.ebx);  // 0017D34C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D352);  // 0017D34D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D352 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D355 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D358 push eax
    Push(c, c.ebx);  // 0017D359 push ebx
    Push(c, c.edi);  // 0017D35A push edi
    CallAt(c, 0x0017B650, 0x0017D360);  // 0017D35B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D360 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D363 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D366 push ecx
    c.edx = c.edx + c.edi;  // 0017D367 add edx, edi
    Push(c, c.edx);  // 0017D369 push edx
    Push(c, c.edi);  // 0017D36A push edi
    CallAt(c, 0x0017B630, 0x0017D370);  // 0017D36B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D370 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017D373 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D376 pop edi
    c.esi = Pop(c);  // 0017D377 pop esi
    W32(c.fs_base, c.ecx);  // 0017D378 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D37F pop ebx
    c.esp = c.ebp;  // 0017D380 mov esp, ebp
    c.ebp = Pop(c);  // 0017D382 pop ebp
    return Ret(c, 0xC);  // 0017D383 ret 0x0C
}

// Catch_0017D501 (0017D501)
void Catch_0017D501(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017D501 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017D504 push eax
    CallAt(c, 0x002F5E10, 0x0017D50A);  // 0017D505 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017D50A add esp, 0x04
    Push(c, 0x0u);  // 0017D50D push 0x00
    Push(c, 0x0u);  // 0017D50F push 0x00
    CallAt(c, 0x001F2302, 0x0017D516);  // 0017D511 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017D516 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D519 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D51C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D51E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D520 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D525 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D52C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D52F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D532 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D533 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D536 push esi
    if (ua < ub) {  // 0017D537 jnb 0x0017D596
        c.ecx = c.ecx + c.edi;  // 0017D539 add ecx, edi
        Push(c, c.ecx);  // 0017D53B push ecx
        Push(c, c.eax);  // 0017D53C push eax
        Push(c, c.edi);  // 0017D53D push edi
        CallAt(c, 0x0017BBB0, 0x0017D543);  // 0017D53E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D543 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D546 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D548 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D54B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D54D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D550 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D551 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D554 sub ebx, edx
        Push(c, c.ebx);  // 0017D556 push ebx
        Push(c, c.eax);  // 0017D557 push eax
        c.ecx = c.esi;  // 0017D558 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D55A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D566);  // 0017D561 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D566 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D569 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D56C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D56E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D571 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D574 mov esi, ebx
        Push(c, c.ecx);  // 0017D576 push ecx
        c.esi = c.esi - c.eax;  // 0017D577 sub esi, eax
        Push(c, c.esi);  // 0017D579 push esi
        Push(c, c.edi);  // 0017D57A push edi
        CallAt(c, 0x0017B630, 0x0017D580);  // 0017D57B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D580 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D583 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D586 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D58D pop edi
        c.esi = Pop(c);  // 0017D58E pop esi
        c.ebx = Pop(c);  // 0017D58F pop ebx
        c.esp = c.ebp;  // 0017D590 mov esp, ebp
        c.ebp = Pop(c);  // 0017D592 pop ebp
        return Ret(c, 0xC);  // 0017D593 ret 0x0C
    }
    Push(c, c.eax);  // 0017D596 push eax
    c.ebx = c.eax;  // 0017D597 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D599 sub ebx, ecx
    Push(c, c.eax);  // 0017D59B push eax
    Push(c, c.ebx);  // 0017D59C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D5A2);  // 0017D59D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D5A2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D5A5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D5A8 push eax
    Push(c, c.ebx);  // 0017D5A9 push ebx
    Push(c, c.edi);  // 0017D5AA push edi
    CallAt(c, 0x0017B650, 0x0017D5B0);  // 0017D5AB call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D5B0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D5B3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D5B6 push ecx
    c.edx = c.edx + c.edi;  // 0017D5B7 add edx, edi
    Push(c, c.edx);  // 0017D5B9 push edx
    Push(c, c.edi);  // 0017D5BA push edi
    CallAt(c, 0x0017B630, 0x0017D5C0);  // 0017D5BB call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D5C0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017D5C3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D5C6 pop edi
    c.esi = Pop(c);  // 0017D5C7 pop esi
    W32(c.fs_base, c.ecx);  // 0017D5C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D5CF pop ebx
    c.esp = c.ebp;  // 0017D5D0 mov esp, ebp
    c.ebp = Pop(c);  // 0017D5D2 pop ebp
    return Ret(c, 0xC);  // 0017D5D3 ret 0x0C
}

// Catch_0017D7F1 (0017D7F1)
void Catch_0017D7F1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017D7F1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017D7F4 push eax
    CallAt(c, 0x002F5E10, 0x0017D7FA);  // 0017D7F5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017D7FA add esp, 0x04
    Push(c, 0x0u);  // 0017D7FD push 0x00
    Push(c, 0x0u);  // 0017D7FF push 0x00
    CallAt(c, 0x001F2302, 0x0017D806);  // 0017D801 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017D806 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D809 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D80C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D80E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D810 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D815 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D81C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D81F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D822 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D823 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D826 push esi
    if (ua < ub) {  // 0017D827 jnb 0x0017D886
        c.ecx = c.ecx + c.edi;  // 0017D829 add ecx, edi
        Push(c, c.ecx);  // 0017D82B push ecx
        Push(c, c.eax);  // 0017D82C push eax
        Push(c, c.edi);  // 0017D82D push edi
        CallAt(c, 0x0017BBB0, 0x0017D833);  // 0017D82E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D833 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D836 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D838 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D83B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D83D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D840 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D841 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D844 sub ebx, edx
        Push(c, c.ebx);  // 0017D846 push ebx
        Push(c, c.eax);  // 0017D847 push eax
        c.ecx = c.esi;  // 0017D848 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D84A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D856);  // 0017D851 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D856 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D859 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D85C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D85E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D861 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D864 mov esi, ebx
        Push(c, c.ecx);  // 0017D866 push ecx
        c.esi = c.esi - c.eax;  // 0017D867 sub esi, eax
        Push(c, c.esi);  // 0017D869 push esi
        Push(c, c.edi);  // 0017D86A push edi
        CallAt(c, 0x0017B630, 0x0017D870);  // 0017D86B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D870 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D873 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D876 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D87D pop edi
        c.esi = Pop(c);  // 0017D87E pop esi
        c.ebx = Pop(c);  // 0017D87F pop ebx
        c.esp = c.ebp;  // 0017D880 mov esp, ebp
        c.ebp = Pop(c);  // 0017D882 pop ebp
        return Ret(c, 0xC);  // 0017D883 ret 0x0C
    }
    Push(c, c.eax);  // 0017D886 push eax
    c.ebx = c.eax;  // 0017D887 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D889 sub ebx, ecx
    Push(c, c.eax);  // 0017D88B push eax
    Push(c, c.ebx);  // 0017D88C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D892);  // 0017D88D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D892 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D895 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D898 push eax
    Push(c, c.ebx);  // 0017D899 push ebx
    Push(c, c.edi);  // 0017D89A push edi
    CallAt(c, 0x0017B650, 0x0017D8A0);  // 0017D89B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D8A0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D8A3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D8A6 push ecx
    c.edx = c.edx + c.edi;  // 0017D8A7 add edx, edi
    Push(c, c.edx);  // 0017D8A9 push edx
    Push(c, c.edi);  // 0017D8AA push edi
    CallAt(c, 0x0017B630, 0x0017D8B0);  // 0017D8AB call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D8B0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017D8B3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D8B6 pop edi
    c.esi = Pop(c);  // 0017D8B7 pop esi
    W32(c.fs_base, c.ecx);  // 0017D8B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D8BF pop ebx
    c.esp = c.ebp;  // 0017D8C0 mov esp, ebp
    c.ebp = Pop(c);  // 0017D8C2 pop ebp
    return Ret(c, 0xC);  // 0017D8C3 ret 0x0C
}

// Catch_0017DAE1 (0017DAE1)
void Catch_0017DAE1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017DAE1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017DAE4 push eax
    CallAt(c, 0x002F5E10, 0x0017DAEA);  // 0017DAE5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017DAEA add esp, 0x04
    Push(c, 0x0u);  // 0017DAED push 0x00
    Push(c, 0x0u);  // 0017DAEF push 0x00
    CallAt(c, 0x001F2302, 0x0017DAF6);  // 0017DAF1 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017DAF6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017DAF9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017DAFC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017DAFE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DB00 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017DB05 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017DB0C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017DB0F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DB12 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017DB13 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017DB16 push esi
    if (ua < ub) {  // 0017DB17 jnb 0x0017DB76
        c.ecx = c.ecx + c.edi;  // 0017DB19 add ecx, edi
        Push(c, c.ecx);  // 0017DB1B push ecx
        Push(c, c.eax);  // 0017DB1C push eax
        Push(c, c.edi);  // 0017DB1D push edi
        CallAt(c, 0x0017BBB0, 0x0017DB23);  // 0017DB1E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017DB23 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017DB26 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017DB28 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017DB2B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017DB2D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017DB30 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017DB31 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017DB34 sub ebx, edx
        Push(c, c.ebx);  // 0017DB36 push ebx
        Push(c, c.eax);  // 0017DB37 push eax
        c.ecx = c.esi;  // 0017DB38 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017DB3A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0017CBE0, 0x0017DB46);  // 0017DB41 call 0x0017CBE0
        c.ebx = R32(c.esi + 0x8u);  // 0017DB46 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017DB49 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017DB4C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017DB4E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017DB51 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017DB54 mov esi, ebx
        Push(c, c.ecx);  // 0017DB56 push ecx
        c.esi = c.esi - c.eax;  // 0017DB57 sub esi, eax
        Push(c, c.esi);  // 0017DB59 push esi
        Push(c, c.edi);  // 0017DB5A push edi
        CallAt(c, 0x0017B630, 0x0017DB60);  // 0017DB5B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017DB60 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017DB63 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017DB66 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017DB6D pop edi
        c.esi = Pop(c);  // 0017DB6E pop esi
        c.ebx = Pop(c);  // 0017DB6F pop ebx
        c.esp = c.ebp;  // 0017DB70 mov esp, ebp
        c.ebp = Pop(c);  // 0017DB72 pop ebp
        return Ret(c, 0xC);  // 0017DB73 ret 0x0C
    }
    Push(c, c.eax);  // 0017DB76 push eax
    c.ebx = c.eax;  // 0017DB77 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017DB79 sub ebx, ecx
    Push(c, c.eax);  // 0017DB7B push eax
    Push(c, c.ebx);  // 0017DB7C push ebx
    CallAt(c, 0x0017BBB0, 0x0017DB82);  // 0017DB7D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017DB82 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017DB85 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017DB88 push eax
    Push(c, c.ebx);  // 0017DB89 push ebx
    Push(c, c.edi);  // 0017DB8A push edi
    CallAt(c, 0x0017B650, 0x0017DB90);  // 0017DB8B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017DB90 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017DB93 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017DB96 push ecx
    c.edx = c.edx + c.edi;  // 0017DB97 add edx, edi
    Push(c, c.edx);  // 0017DB99 push edx
    Push(c, c.edi);  // 0017DB9A push edi
    CallAt(c, 0x0017B630, 0x0017DBA0);  // 0017DB9B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017DBA0 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017DBA3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017DBA6 pop edi
    c.esi = Pop(c);  // 0017DBA7 pop esi
    W32(c.fs_base, c.ecx);  // 0017DBA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017DBAF pop ebx
    c.esp = c.ebp;  // 0017DBB0 mov esp, ebp
    c.ebp = Pop(c);  // 0017DBB2 pop ebp
    return Ret(c, 0xC);  // 0017DBB3 ret 0x0C
}

// Catch_0017DFB1 (0017DFB1)
void Catch_0017DFB1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 0017DFB1 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 0017DFB4 push eax
    CallAt(c, 0x002F5E10, 0x0017DFBA);  // 0017DFB5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017DFBA add esp, 0x04
    Push(c, 0x0u);  // 0017DFBD push 0x00
    Push(c, 0x0u);  // 0017DFBF push 0x00
    CallAt(c, 0x001F2302, 0x0017DFC6);  // 0017DFC1 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 0017DFC6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017DFC9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017DFCC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017DFCE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DFD0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017DFD5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017DFDC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017DFDF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DFE2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017DFE3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017DFE6 push esi
    if (ua < ub) {  // 0017DFE7 jnb 0x0017E046
        c.ecx = c.ecx + c.edi;  // 0017DFE9 add ecx, edi
        Push(c, c.ecx);  // 0017DFEB push ecx
        Push(c, c.eax);  // 0017DFEC push eax
        Push(c, c.edi);  // 0017DFED push edi
        CallAt(c, 0x0017BBB0, 0x0017DFF3);  // 0017DFEE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017DFF3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017DFF6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017DFF8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017DFFB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017DFFD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017E000 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017E001 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017E004 sub ebx, edx
        Push(c, c.ebx);  // 0017E006 push ebx
        Push(c, c.eax);  // 0017E007 push eax
        c.ecx = c.esi;  // 0017E008 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017E00A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017E016);  // 0017E011 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017E016 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017E019 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017E01C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017E01E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017E021 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017E024 mov esi, ebx
        Push(c, c.ecx);  // 0017E026 push ecx
        c.esi = c.esi - c.eax;  // 0017E027 sub esi, eax
        Push(c, c.esi);  // 0017E029 push esi
        Push(c, c.edi);  // 0017E02A push edi
        CallAt(c, 0x0017B630, 0x0017E030);  // 0017E02B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017E030 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017E033 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017E036 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017E03D pop edi
        c.esi = Pop(c);  // 0017E03E pop esi
        c.ebx = Pop(c);  // 0017E03F pop ebx
        c.esp = c.ebp;  // 0017E040 mov esp, ebp
        c.ebp = Pop(c);  // 0017E042 pop ebp
        return Ret(c, 0xC);  // 0017E043 ret 0x0C
    }
    Push(c, c.eax);  // 0017E046 push eax
    c.ebx = c.eax;  // 0017E047 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017E049 sub ebx, ecx
    Push(c, c.eax);  // 0017E04B push eax
    Push(c, c.ebx);  // 0017E04C push ebx
    CallAt(c, 0x0017BBB0, 0x0017E052);  // 0017E04D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017E052 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017E055 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017E058 push eax
    Push(c, c.ebx);  // 0017E059 push ebx
    Push(c, c.edi);  // 0017E05A push edi
    CallAt(c, 0x0017B650, 0x0017E060);  // 0017E05B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017E060 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017E063 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017E066 push ecx
    c.edx = c.edx + c.edi;  // 0017E067 add edx, edi
    Push(c, c.edx);  // 0017E069 push edx
    Push(c, c.edi);  // 0017E06A push edi
    CallAt(c, 0x0017B630, 0x0017E070);  // 0017E06B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017E070 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 0017E073 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E076 pop edi
    c.esi = Pop(c);  // 0017E077 pop esi
    W32(c.fs_base, c.ecx);  // 0017E078 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E07F pop ebx
    c.esp = c.ebp;  // 0017E080 mov esp, ebp
    c.ebp = Pop(c);  // 0017E082 pop ebp
    return Ret(c, 0xC);  // 0017E083 ret 0x0C
}

// Catch_0017E0F9 (0017E0F9)
void Catch_0017E0F9(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0017E0F9 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0017E101);  // 0017E0FC call 0x0045E780
    Push(c, 0x0u);  // 0017E101 push 0x00
    Push(c, 0x0u);  // 0017E103 push 0x00
    CallAt(c, 0x001F2302, 0x0017E10A);  // 0017E105 call 0x001F2302
    x86_trap(c, 0x17E10A, "int3");  // 0017E10A int3
}

// Catch_0017E179 (0017E179)
void Catch_0017E179(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0017E179 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0017E181);  // 0017E17C call 0x0045E780
    Push(c, 0x0u);  // 0017E181 push 0x00
    Push(c, 0x0u);  // 0017E183 push 0x00
    CallAt(c, 0x001F2302, 0x0017E18A);  // 0017E185 call 0x001F2302
    x86_trap(c, 0x17E18A, "int3");  // 0017E18A int3
}

// Catch_0017E1F9 (0017E1F9)
void Catch_0017E1F9(X86Context& c) {
    c.ecx = R32(c.ebp - 0x14u);  // 0017E1F9 mov ecx, [ebp-0x14]
    CallAt(c, 0x0045E780, 0x0017E201);  // 0017E1FC call 0x0045E780
    Push(c, 0x0u);  // 0017E201 push 0x00
    Push(c, 0x0u);  // 0017E203 push 0x00
    CallAt(c, 0x001F2302, 0x0017E20A);  // 0017E205 call 0x001F2302
    x86_trap(c, 0x17E20A, "int3");  // 0017E20A int3
}

// Catch_0017E275 (0017E275)
void Catch_0017E275(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0017E275 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0017E278 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0017E29A;  // 0017E27D jz 0x0017E29A
    c.ebx = R32(c.ebp - 0x14u);  // 0017E27F mov ebx, [ebp-0x14]
loc_0017E282:
    c.edx = R32(c.ebp + 0x8u);  // 0017E282 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0017E285 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0017E288 push eax
    c.eax = c.ebp + 0xCu;  // 0017E289 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017E28C push eax
    c.ecx = c.ebx;  // 0017E28D mov ecx, ebx
    CallAt(c, 0x0017CEA0, 0x0017E294);  // 0017E28F call 0x0017CEA0
    c.esi = R32(c.esi);  // 0017E294 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0017E282;  // 0017E298 jnz 0x0017E282
loc_0017E29A:
    Push(c, 0x0u);  // 0017E29A push 0x00
    Push(c, 0x0u);  // 0017E29C push 0x00
    CallAt(c, 0x001F2302, 0x0017E2A3);  // 0017E29E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017E2A3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E2A6 pop edi
    c.esi = Pop(c);  // 0017E2A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017E2A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E2AF pop ebx
    c.esp = c.ebp;  // 0017E2B0 mov esp, ebp
    c.ebp = Pop(c);  // 0017E2B2 pop ebp
    return Ret(c, 0x10);  // 0017E2B3 ret 0x10
}

// Catch_0017E325 (0017E325)
void Catch_0017E325(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0017E325 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0017E328 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0017E34A;  // 0017E32D jz 0x0017E34A
    c.ebx = R32(c.ebp - 0x14u);  // 0017E32F mov ebx, [ebp-0x14]
loc_0017E332:
    c.edx = R32(c.ebp + 0x8u);  // 0017E332 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0017E335 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0017E338 push eax
    c.eax = c.ebp + 0xCu;  // 0017E339 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017E33C push eax
    c.ecx = c.ebx;  // 0017E33D mov ecx, ebx
    CallAt(c, 0x0078AEF0, 0x0017E344);  // 0017E33F call 0x0078AEF0
    c.esi = R32(c.esi);  // 0017E344 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0017E332;  // 0017E348 jnz 0x0017E332
loc_0017E34A:
    Push(c, 0x0u);  // 0017E34A push 0x00
    Push(c, 0x0u);  // 0017E34C push 0x00
    CallAt(c, 0x001F2302, 0x0017E353);  // 0017E34E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017E353 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E356 pop edi
    c.esi = Pop(c);  // 0017E357 pop esi
    W32(c.fs_base, c.ecx);  // 0017E358 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E35F pop ebx
    c.esp = c.ebp;  // 0017E360 mov esp, ebp
    c.ebp = Pop(c);  // 0017E362 pop ebp
    return Ret(c, 0x10);  // 0017E363 ret 0x10
}

// Catch_0017E52C (0017E52C)
void Catch_0017E52C(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0017E52C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0017E52F lea ecx, [esi+0x04]
    CallAt(c, 0x0045F3A0, 0x0017E537);  // 0017E532 call 0x0045F3A0
    c.eax = R32(c.esi + 0x18u);  // 0017E537 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0017E53A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0017E53D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0017E540 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0017E543 push ecx
    Push(c, c.eax);  // 0017E544 push eax
    Push(c, c.esi);  // 0017E545 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0017E546 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x0017E54E);  // 0017E549 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 0017E54E add esp, 0x0C
    Push(c, 0x0u);  // 0017E551 push 0x00
    Push(c, 0x0u);  // 0017E553 push 0x00
    CallAt(c, 0x001F2302, 0x0017E55A);  // 0017E555 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017E55A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E55D pop edi
    c.esi = Pop(c);  // 0017E55E pop esi
    W32(c.fs_base, c.ecx);  // 0017E55F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E566 pop ebx
    c.esp = c.ebp;  // 0017E567 mov esp, ebp
    c.ebp = Pop(c);  // 0017E569 pop ebp
    return Ret(c, 0x4);  // 0017E56A ret 0x04
}

// Catch_0017E63C (0017E63C)
void Catch_0017E63C(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0017E63C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0017E63F lea ecx, [esi+0x04]
    CallAt(c, 0x0045CA00, 0x0017E647);  // 0017E642 call 0x0045CA00
    c.eax = R32(c.esi + 0x18u);  // 0017E647 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0017E64A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0017E64D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0017E650 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0017E653 push ecx
    Push(c, c.eax);  // 0017E654 push eax
    Push(c, c.esi);  // 0017E655 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0017E656 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x0017E65E);  // 0017E659 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 0017E65E add esp, 0x0C
    Push(c, 0x0u);  // 0017E661 push 0x00
    Push(c, 0x0u);  // 0017E663 push 0x00
    CallAt(c, 0x001F2302, 0x0017E66A);  // 0017E665 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017E66A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E66D pop edi
    c.esi = Pop(c);  // 0017E66E pop esi
    W32(c.fs_base, c.ecx);  // 0017E66F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E676 pop ebx
    c.esp = c.ebp;  // 0017E677 mov esp, ebp
    c.ebp = Pop(c);  // 0017E679 pop ebp
    return Ret(c, 0x4);  // 0017E67A ret 0x04
}

// Catch_0017F398 (0017F398)
void Catch_0017F398(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0017F398 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0017F39B push eax
    CallAt(c, 0x002F5E10, 0x0017F3A1);  // 0017F39C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F3A1 add esp, 0x04
    Push(c, 0x0u);  // 0017F3A4 push 0x00
    Push(c, 0x0u);  // 0017F3A6 push 0x00
    CallAt(c, 0x001F2302, 0x0017F3AD);  // 0017F3A8 call 0x001F2302
    x86_trap(c, 0x17F3AD, "int3");  // 0017F3AD int3
}

// Catch_0017F428 (0017F428)
void Catch_0017F428(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0017F428 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 0017F42B push eax
    CallAt(c, 0x002F5E10, 0x0017F431);  // 0017F42C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F431 add esp, 0x04
    Push(c, 0x0u);  // 0017F434 push 0x00
    Push(c, 0x0u);  // 0017F436 push 0x00
    CallAt(c, 0x001F2302, 0x0017F43D);  // 0017F438 call 0x001F2302
    x86_trap(c, 0x17F43D, "int3");  // 0017F43D int3
}

// Catch_0017F545 (0017F545)
void Catch_0017F545(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0017F545 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0017F548 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0017F56A;  // 0017F54D jz 0x0017F56A
    c.ebx = R32(c.ebp - 0x14u);  // 0017F54F mov ebx, [ebp-0x14]
loc_0017F552:
    c.edx = R32(c.ebp + 0x8u);  // 0017F552 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0017F555 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0017F558 push eax
    c.eax = c.ebp + 0xCu;  // 0017F559 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017F55C push eax
    c.ecx = c.ebx;  // 0017F55D mov ecx, ebx
    CallAt(c, 0x0017EC00, 0x0017F564);  // 0017F55F call 0x0017EC00
    c.esi = R32(c.esi);  // 0017F564 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0017F552;  // 0017F568 jnz 0x0017F552
loc_0017F56A:
    Push(c, 0x0u);  // 0017F56A push 0x00
    Push(c, 0x0u);  // 0017F56C push 0x00
    CallAt(c, 0x001F2302, 0x0017F573);  // 0017F56E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017F573 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F576 pop edi
    c.esi = Pop(c);  // 0017F577 pop esi
    W32(c.fs_base, c.ecx);  // 0017F578 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F57F pop ebx
    c.esp = c.ebp;  // 0017F580 mov esp, ebp
    c.ebp = Pop(c);  // 0017F582 pop ebp
    return Ret(c, 0x10);  // 0017F583 ret 0x10
}

// Catch_0017F68E (0017F68E)
void Catch_0017F68E(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0017F68E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0017F691 push edx
    CallAt(c, 0x002F5E10, 0x0017F697);  // 0017F692 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F697 add esp, 0x04
    c.edx = 0u;  // 0017F69A xor edx, edx
    Push(c, c.edx);  // 0017F69C push edx
    Push(c, c.edx);  // 0017F69D push edx
    CallAt(c, 0x001F2302, 0x0017F6A3);  // 0017F69E call 0x001F2302
    x86_trap(c, 0x17F6A3, "int3");  // 0017F6A3 int3
}

// Catch_0017F72E (0017F72E)
void Catch_0017F72E(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 0017F72E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 0017F731 push edx
    CallAt(c, 0x002F5E10, 0x0017F737);  // 0017F732 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F737 add esp, 0x04
    c.edx = 0u;  // 0017F73A xor edx, edx
    Push(c, c.edx);  // 0017F73C push edx
    Push(c, c.edx);  // 0017F73D push edx
    CallAt(c, 0x001F2302, 0x0017F743);  // 0017F73E call 0x001F2302
    x86_trap(c, 0x17F743, "int3");  // 0017F743 int3
}

// Catch_0017F81C (0017F81C)
void Catch_0017F81C(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 0017F81C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 0017F81F lea ecx, [esi+0x04]
    CallAt(c, 0x00461490, 0x0017F827);  // 0017F822 call 0x00461490
    c.eax = R32(c.esi + 0x18u);  // 0017F827 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 0017F82A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 0017F82D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 0017F830 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 0017F833 push ecx
    Push(c, c.eax);  // 0017F834 push eax
    Push(c, c.esi);  // 0017F835 push esi
    W32(c.ebp + 0x8u, c.edx);  // 0017F836 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x0017F83E);  // 0017F839 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 0017F83E add esp, 0x0C
    Push(c, 0x0u);  // 0017F841 push 0x00
    Push(c, 0x0u);  // 0017F843 push 0x00
    CallAt(c, 0x001F2302, 0x0017F84A);  // 0017F845 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017F84A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F84D pop edi
    c.esi = Pop(c);  // 0017F84E pop esi
    W32(c.fs_base, c.ecx);  // 0017F84F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F856 pop ebx
    c.esp = c.ebp;  // 0017F857 mov esp, ebp
    c.ebp = Pop(c);  // 0017F859 pop ebp
    return Ret(c, 0x4);  // 0017F85A ret 0x04
}

// Catch_0017F8C5 (0017F8C5)
void Catch_0017F8C5(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0017F8C5 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0017F8C8 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0017F8EA;  // 0017F8CD jz 0x0017F8EA
    c.ebx = R32(c.ebp - 0x14u);  // 0017F8CF mov ebx, [ebp-0x14]
loc_0017F8D2:
    c.edx = R32(c.ebp + 0x8u);  // 0017F8D2 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0017F8D5 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0017F8D8 push eax
    c.eax = c.ebp + 0xCu;  // 0017F8D9 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017F8DC push eax
    c.ecx = c.ebx;  // 0017F8DD mov ecx, ebx
    CallAt(c, 0x0017F440, 0x0017F8E4);  // 0017F8DF call 0x0017F440
    c.esi = R32(c.esi);  // 0017F8E4 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0017F8D2;  // 0017F8E8 jnz 0x0017F8D2
loc_0017F8EA:
    Push(c, 0x0u);  // 0017F8EA push 0x00
    Push(c, 0x0u);  // 0017F8EC push 0x00
    CallAt(c, 0x001F2302, 0x0017F8F3);  // 0017F8EE call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017F8F3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F8F6 pop edi
    c.esi = Pop(c);  // 0017F8F7 pop esi
    W32(c.fs_base, c.ecx);  // 0017F8F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F8FF pop ebx
    c.esp = c.ebp;  // 0017F900 mov esp, ebp
    c.ebp = Pop(c);  // 0017F902 pop ebp
    return Ret(c, 0x10);  // 0017F903 ret 0x10
}

// Catch_0017F975 (0017F975)
void Catch_0017F975(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 0017F975 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 0017F978 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0017F99A;  // 0017F97D jz 0x0017F99A
    c.ebx = R32(c.ebp - 0x14u);  // 0017F97F mov ebx, [ebp-0x14]
loc_0017F982:
    c.edx = R32(c.ebp + 0x8u);  // 0017F982 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0017F985 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0017F988 push eax
    c.eax = c.ebp + 0xCu;  // 0017F989 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017F98C push eax
    c.ecx = c.ebx;  // 0017F98D mov ecx, ebx
    CallAt(c, 0x0017F490, 0x0017F994);  // 0017F98F call 0x0017F490
    c.esi = R32(c.esi);  // 0017F994 mov esi, [esi]
    if (c.esi != c.edi) goto loc_0017F982;  // 0017F998 jnz 0x0017F982
loc_0017F99A:
    Push(c, 0x0u);  // 0017F99A push 0x00
    Push(c, 0x0u);  // 0017F99C push 0x00
    CallAt(c, 0x001F2302, 0x0017F9A3);  // 0017F99E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 0017F9A3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F9A6 pop edi
    c.esi = Pop(c);  // 0017F9A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017F9A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F9AF pop ebx
    c.esp = c.ebp;  // 0017F9B0 mov esp, ebp
    c.ebp = Pop(c);  // 0017F9B2 pop ebp
    return Ret(c, 0x10);  // 0017F9B3 ret 0x10
}

// Catch_001801BC (001801BC)
void Catch_001801BC(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 001801BC mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 001801BF lea ecx, [esi+0x04]
    CallAt(c, 0x00462260, 0x001801C7);  // 001801C2 call 0x00462260
    c.eax = R32(c.esi + 0x18u);  // 001801C7 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 001801CA mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 001801CD mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 001801D0 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 001801D3 push ecx
    Push(c, c.eax);  // 001801D4 push eax
    Push(c, c.esi);  // 001801D5 push esi
    W32(c.ebp + 0x8u, c.edx);  // 001801D6 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x001801DE);  // 001801D9 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 001801DE add esp, 0x0C
    Push(c, 0x0u);  // 001801E1 push 0x00
    Push(c, 0x0u);  // 001801E3 push 0x00
    CallAt(c, 0x001F2302, 0x001801EA);  // 001801E5 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 001801EA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001801ED pop edi
    c.esi = Pop(c);  // 001801EE pop esi
    W32(c.fs_base, c.ecx);  // 001801EF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001801F6 pop ebx
    c.esp = c.ebp;  // 001801F7 mov esp, ebp
    c.ebp = Pop(c);  // 001801F9 pop ebp
    return Ret(c, 0x4);  // 001801FA ret 0x04
}

// Catch_001802CC (001802CC)
void Catch_001802CC(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 001802CC mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 001802CF lea ecx, [esi+0x04]
    CallAt(c, 0x004622E0, 0x001802D7);  // 001802D2 call 0x004622E0
    c.eax = R32(c.esi + 0x18u);  // 001802D7 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 001802DA mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 001802DD mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 001802E0 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 001802E3 push ecx
    Push(c, c.eax);  // 001802E4 push eax
    Push(c, c.esi);  // 001802E5 push esi
    W32(c.ebp + 0x8u, c.edx);  // 001802E6 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x001802EE);  // 001802E9 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 001802EE add esp, 0x0C
    Push(c, 0x0u);  // 001802F1 push 0x00
    Push(c, 0x0u);  // 001802F3 push 0x00
    CallAt(c, 0x001F2302, 0x001802FA);  // 001802F5 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 001802FA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001802FD pop edi
    c.esi = Pop(c);  // 001802FE pop esi
    W32(c.fs_base, c.ecx);  // 001802FF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00180306 pop ebx
    c.esp = c.ebp;  // 00180307 mov esp, ebp
    c.ebp = Pop(c);  // 00180309 pop ebp
    return Ret(c, 0x4);  // 0018030A ret 0x04
}

// Catch_00180A88 (00180A88)
void Catch_00180A88(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00180A88 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 00180A8B push eax
    CallAt(c, 0x002F5E10, 0x00180A91);  // 00180A8C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00180A91 add esp, 0x04
    Push(c, 0x0u);  // 00180A94 push 0x00
    Push(c, 0x0u);  // 00180A96 push 0x00
    CallAt(c, 0x001F2302, 0x00180A9D);  // 00180A98 call 0x001F2302
    x86_trap(c, 0x180A9D, "int3");  // 00180A9D int3
}

// Catch_00180B18 (00180B18)
void Catch_00180B18(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 00180B18 mov eax, [ebp-0x14]
    Push(c, c.eax);  // 00180B1B push eax
    CallAt(c, 0x002F5E10, 0x00180B21);  // 00180B1C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00180B21 add esp, 0x04
    Push(c, 0x0u);  // 00180B24 push 0x00
    Push(c, 0x0u);  // 00180B26 push 0x00
    CallAt(c, 0x001F2302, 0x00180B2D);  // 00180B28 call 0x001F2302
    x86_trap(c, 0x180B2D, "int3");  // 00180B2D int3
}

// Catch_001E644E (001E644E)
void Catch_001E644E(X86Context& c) {
    c.edx = R32(c.ebp - 0x14u);  // 001E644E mov edx, [ebp-0x14]
    Push(c, c.edx);  // 001E6451 push edx
    CallAt(c, 0x002F5E10, 0x001E6457);  // 001E6452 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001E6457 add esp, 0x04
    c.edx = 0u;  // 001E645A xor edx, edx
    Push(c, c.edx);  // 001E645C push edx
    Push(c, c.edx);  // 001E645D push edx
    CallAt(c, 0x001F2302, 0x001E6463);  // 001E645E call 0x001F2302
    x86_trap(c, 0x1E6463, "int3");  // 001E6463 int3
}

// Catch_001E6681 (001E6681)
void Catch_001E6681(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebp - 0x18u);  // 001E6681 mov eax, [ebp-0x18]
    Push(c, c.eax);  // 001E6684 push eax
    CallAt(c, 0x002F5E10, 0x001E668A);  // 001E6685 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001E668A add esp, 0x04
    Push(c, 0x0u);  // 001E668D push 0x00
    Push(c, 0x0u);  // 001E668F push 0x00
    CallAt(c, 0x001F2302, 0x001E6696);  // 001E6691 call 0x001F2302
    c.eax = R32(c.esi + 0x8u);  // 001E6696 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 001E6699 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 001E669C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 001E669E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 001E66A0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 001E66A5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 001E66AC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 001E66AF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 001E66B2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 001E66B3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 001E66B6 push esi
    if (ua < ub) {  // 001E66B7 jnb 0x001E6716
        c.ecx = c.ecx + c.edi;  // 001E66B9 add ecx, edi
        Push(c, c.ecx);  // 001E66BB push ecx
        Push(c, c.eax);  // 001E66BC push eax
        Push(c, c.edi);  // 001E66BD push edi
        CallAt(c, 0x0017BBB0, 0x001E66C3);  // 001E66BE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 001E66C3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 001E66C6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 001E66C8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 001E66CB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 001E66CD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 001E66D0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 001E66D1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 001E66D4 sub ebx, edx
        Push(c, c.ebx);  // 001E66D6 push ebx
        Push(c, c.eax);  // 001E66D7 push eax
        c.ecx = c.esi;  // 001E66D8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 001E66DA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x001E66E6);  // 001E66E1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 001E66E6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 001E66E9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 001E66EC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 001E66EE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 001E66F1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 001E66F4 mov esi, ebx
        Push(c, c.ecx);  // 001E66F6 push ecx
        c.esi = c.esi - c.eax;  // 001E66F7 sub esi, eax
        Push(c, c.esi);  // 001E66F9 push esi
        Push(c, c.edi);  // 001E66FA push edi
        CallAt(c, 0x0017B630, 0x001E6700);  // 001E66FB call 0x0017B630
        c.esp = c.esp + 0xCu;  // 001E6700 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 001E6703 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 001E6706 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001E670D pop edi
        c.esi = Pop(c);  // 001E670E pop esi
        c.ebx = Pop(c);  // 001E670F pop ebx
        c.esp = c.ebp;  // 001E6710 mov esp, ebp
        c.ebp = Pop(c);  // 001E6712 pop ebp
        return Ret(c, 0xC);  // 001E6713 ret 0x0C
    }
    Push(c, c.eax);  // 001E6716 push eax
    c.ebx = c.eax;  // 001E6717 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 001E6719 sub ebx, ecx
    Push(c, c.eax);  // 001E671B push eax
    Push(c, c.ebx);  // 001E671C push ebx
    CallAt(c, 0x0017BBB0, 0x001E6722);  // 001E671D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 001E6722 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 001E6725 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 001E6728 push eax
    Push(c, c.ebx);  // 001E6729 push ebx
    Push(c, c.edi);  // 001E672A push edi
    CallAt(c, 0x0017B650, 0x001E6730);  // 001E672B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 001E6730 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 001E6733 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 001E6736 push ecx
    c.edx = c.edx + c.edi;  // 001E6737 add edx, edi
    Push(c, c.edx);  // 001E6739 push edx
    Push(c, c.edi);  // 001E673A push edi
    CallAt(c, 0x0017B630, 0x001E6740);  // 001E673B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 001E6740 add esp, 0x2C
    c.ecx = R32(c.ebp - 0xCu);  // 001E6743 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E6746 pop edi
    c.esi = Pop(c);  // 001E6747 pop esi
    W32(c.fs_base, c.ecx);  // 001E6748 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E674F pop ebx
    c.esp = c.ebp;  // 001E6750 mov esp, ebp
    c.ebp = Pop(c);  // 001E6752 pop ebp
    return Ret(c, 0xC);  // 001E6753 ret 0x0C
}

// Catch_001E6835 (001E6835)
void Catch_001E6835(X86Context& c) {
    c.esi = R32(c.ebp - 0x18u);  // 001E6835 mov esi, [ebp-0x18]
    c.edi = R32(c.ebp + 0xCu);  // 001E6838 mov edi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_001E685A;  // 001E683D jz 0x001E685A
    c.ebx = R32(c.ebp - 0x14u);  // 001E683F mov ebx, [ebp-0x14]
loc_001E6842:
    c.edx = R32(c.ebp + 0x8u);  // 001E6842 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 001E6845 mov eax, [edx+0x04]
    Push(c, c.eax);  // 001E6848 push eax
    c.eax = c.ebp + 0xCu;  // 001E6849 lea eax, [ebp+0x0C]
    Push(c, c.eax);  // 001E684C push eax
    c.ecx = c.ebx;  // 001E684D mov ecx, ebx
    CallAt(c, 0x0045D440, 0x001E6854);  // 001E684F call 0x0045D440
    c.esi = R32(c.esi);  // 001E6854 mov esi, [esi]
    if (c.esi != c.edi) goto loc_001E6842;  // 001E6858 jnz 0x001E6842
loc_001E685A:
    Push(c, 0x0u);  // 001E685A push 0x00
    Push(c, 0x0u);  // 001E685C push 0x00
    CallAt(c, 0x001F2302, 0x001E6863);  // 001E685E call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 001E6863 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E6866 pop edi
    c.esi = Pop(c);  // 001E6867 pop esi
    W32(c.fs_base, c.ecx);  // 001E6868 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E686F pop ebx
    c.esp = c.ebp;  // 001E6870 mov esp, ebp
    c.ebp = Pop(c);  // 001E6872 pop ebp
    return Ret(c, 0x10);  // 001E6873 ret 0x10
}

// Catch_001E694C (001E694C)
void Catch_001E694C(X86Context& c) {
    c.esi = R32(c.ebp - 0x14u);  // 001E694C mov esi, [ebp-0x14]
    c.ecx = c.esi + 0x4u;  // 001E694F lea ecx, [esi+0x04]
    CallAt(c, 0x0045CA00, 0x001E6957);  // 001E6952 call 0x0045CA00
    c.eax = R32(c.esi + 0x18u);  // 001E6957 mov eax, [esi+0x18]
    c.edx = R32(c.esi + 0x8u);  // 001E695A mov edx, [esi+0x08]
    c.esi = R32(c.esi + 0x14u);  // 001E695D mov esi, [esi+0x14]
    c.ecx = c.ebp + 0x8u;  // 001E6960 lea ecx, [ebp+0x08]
    Push(c, c.ecx);  // 001E6963 push ecx
    Push(c, c.eax);  // 001E6964 push eax
    Push(c, c.esi);  // 001E6965 push esi
    W32(c.ebp + 0x8u, c.edx);  // 001E6966 mov [ebp+0x08], edx
    CallAt(c, 0x0017B630, 0x001E696E);  // 001E6969 call 0x0017B630
    c.esp = c.esp + 0xCu;  // 001E696E add esp, 0x0C
    Push(c, 0x0u);  // 001E6971 push 0x00
    Push(c, 0x0u);  // 001E6973 push 0x00
    CallAt(c, 0x001F2302, 0x001E697A);  // 001E6975 call 0x001F2302
    c.ecx = R32(c.ebp - 0xCu);  // 001E697A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E697D pop edi
    c.esi = Pop(c);  // 001E697E pop esi
    W32(c.fs_base, c.ecx);  // 001E697F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E6986 pop ebx
    c.esp = c.ebp;  // 001E6987 mov esp, ebp
    c.ebp = Pop(c);  // 001E6989 pop ebp
    return Ret(c, 0x4);  // 001E698A ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0017CE0E) { decomp::exact::Catch_0017CE0E(ctx); }
DECOMP_FUNC(0017D061) { decomp::exact::Catch_0017D061(ctx); }
DECOMP_FUNC(0017D2B1) { decomp::exact::Catch_0017D2B1(ctx); }
DECOMP_FUNC(0017D501) { decomp::exact::Catch_0017D501(ctx); }
DECOMP_FUNC(0017D7F1) { decomp::exact::Catch_0017D7F1(ctx); }
DECOMP_FUNC(0017DAE1) { decomp::exact::Catch_0017DAE1(ctx); }
DECOMP_FUNC(0017DFB1) { decomp::exact::Catch_0017DFB1(ctx); }
DECOMP_FUNC(0017E0F9) { decomp::exact::Catch_0017E0F9(ctx); }
DECOMP_FUNC(0017E179) { decomp::exact::Catch_0017E179(ctx); }
DECOMP_FUNC(0017E1F9) { decomp::exact::Catch_0017E1F9(ctx); }
DECOMP_FUNC(0017E275) { decomp::exact::Catch_0017E275(ctx); }
DECOMP_FUNC(0017E325) { decomp::exact::Catch_0017E325(ctx); }
DECOMP_FUNC(0017E52C) { decomp::exact::Catch_0017E52C(ctx); }
DECOMP_FUNC(0017E63C) { decomp::exact::Catch_0017E63C(ctx); }
DECOMP_FUNC(0017F398) { decomp::exact::Catch_0017F398(ctx); }
DECOMP_FUNC(0017F428) { decomp::exact::Catch_0017F428(ctx); }
DECOMP_FUNC(0017F545) { decomp::exact::Catch_0017F545(ctx); }
DECOMP_FUNC(0017F68E) { decomp::exact::Catch_0017F68E(ctx); }
DECOMP_FUNC(0017F72E) { decomp::exact::Catch_0017F72E(ctx); }
DECOMP_FUNC(0017F81C) { decomp::exact::Catch_0017F81C(ctx); }
DECOMP_FUNC(0017F8C5) { decomp::exact::Catch_0017F8C5(ctx); }
DECOMP_FUNC(0017F975) { decomp::exact::Catch_0017F975(ctx); }
DECOMP_FUNC(001801BC) { decomp::exact::Catch_001801BC(ctx); }
DECOMP_FUNC(001802CC) { decomp::exact::Catch_001802CC(ctx); }
DECOMP_FUNC(00180A88) { decomp::exact::Catch_00180A88(ctx); }
DECOMP_FUNC(00180B18) { decomp::exact::Catch_00180B18(ctx); }
DECOMP_FUNC(001E644E) { decomp::exact::Catch_001E644E(ctx); }
DECOMP_FUNC(001E6681) { decomp::exact::Catch_001E6681(ctx); }
DECOMP_FUNC(001E6835) { decomp::exact::Catch_001E6835(ctx); }
DECOMP_FUNC(001E694C) { decomp::exact::Catch_001E694C(ctx); }
