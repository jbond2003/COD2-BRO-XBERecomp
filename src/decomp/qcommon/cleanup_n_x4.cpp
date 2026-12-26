// qcommon/cleanup_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Cleanup_0033AFD0 (0033AFD0)
void Cleanup_0033AFD0(X86Context& c) {
    c.ecx = c.ebp - 0x10u;  // 0033AFD0 lea ecx, [ebp-0x10]
    return Jump(c, 0x0011D640);  // 0033AFD3 jmp 0x0011D640
}

// Cleanup_0033AFD8 (0033AFD8)
void Cleanup_0033AFD8(X86Context& c) {
    c.eax = 0x8446F8u;  // 0033AFD8 mov eax, 0x8446F8
    return Jump(c, 0x001F1EC0);  // 0033AFDD jmp 0x001F1EC0
}

// Cleanup_0033AFF0 (0033AFF0)
void Cleanup_0033AFF0(X86Context& c) {
    c.ecx = c.ebp - 0x10u;  // 0033AFF0 lea ecx, [ebp-0x10]
    return Jump(c, 0x0011D640);  // 0033AFF3 jmp 0x0011D640
}

// Cleanup_0033AFF8 (0033AFF8)
void Cleanup_0033AFF8(X86Context& c) {
    c.eax = R32(c.ebp - 0x14u);  // 0033AFF8 mov eax, [ebp-0x14]
    c.eax = c.eax & 0x1u;  // 0033AFFB and eax, 0x01
    if (c.eax != 0) {  // 0033AFFE jz 0x0033B010
        W32(c.ebp - 0x14u, R32(c.ebp - 0x14u) & 0xFFFFFFFEu);  // 0033B004 and dword ptr [ebp-0x14], 0xFFFFFFFE
        c.ecx = R32(c.ebp + 0x4u);  // 0033B008 mov ecx, [ebp+0x04]
        return Jump(c, 0x0011D640);  // 0033B00B jmp 0x0011D640
    }
    return Ret(c);  // 0033B010 ret
}

// Cleanup_0033E0E0 (0033E0E0)
void Cleanup_0033E0E0(X86Context& c) {
    goto loc_0033E0E0;
loc_00014750:
    Push(c, c.esi);  // 00014750 push esi
    c.esi = c.ecx;  // 00014751 mov esi, ecx
    if (R32(c.esi + 0x18u) >= 0x10u) {  // 00014757 jb 0x00014765
        c.eax = R32(c.esi + 0x4u);  // 00014759 mov eax, [esi+0x04]
        Push(c, c.eax);  // 0001475C push eax
        CallAt(c, 0x000428D0, 0x00014762);  // 0001475D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00014762 add esp, 0x04
    }
    c.eax = 0u;  // 00014765 xor eax, eax
    W32(c.esi + 0x18u, 0xFu);  // 00014767 mov dword ptr [esi+0x18], 0x0F
    W32(c.esi + 0x14u, c.eax);  // 0001476E mov [esi+0x14], eax
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00014771 mov byte ptr [esi+0x04], al
    c.esi = Pop(c);  // 00014774 pop esi
    return Ret(c);  // 00014775 ret
loc_0033E0E0:
    c.ecx = c.ebp - 0x50u;  // 0033E0E0 lea ecx, [ebp-0x50]
    goto loc_00014750;  // 0033E0E3 jmp 0x00014750
}

// Cleanup_0033E110 (0033E110)
void Cleanup_0033E110(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033E110 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033E113 add ecx, 0x04
    goto loc_0045E6B0;  // 0033E116 jmp 0x0045E6B0
loc_0045E6B0:
    Push(c, c.esi);  // 0045E6B0 push esi
    c.esi = c.ecx;  // 0045E6B1 mov esi, ecx
    CallAt(c, 0x0045CA00, 0x0045E6B8);  // 0045E6B3 call 0x0045CA00
    c.eax = R32(c.esi + 0x4u);  // 0045E6B8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045E6BB push eax
    CallAt(c, 0x002F5E10, 0x0045E6C1);  // 0045E6BC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045E6C1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0045E6C4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0045E6CB pop esi
    return Ret(c);  // 0045E6CC ret
}

// Cleanup_0033E130 (0033E130)
void Cleanup_0033E130(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033E130 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033E133 add ecx, 0x04
    goto loc_0045EA10;  // 0033E136 jmp 0x0045EA10
loc_0045EA10:
    Push(c, c.esi);  // 0045EA10 push esi
    c.esi = c.ecx;  // 0045EA11 mov esi, ecx
    CallAt(c, 0x0045E540, 0x0045EA18);  // 0045EA13 call 0x0045E540
    c.eax = R32(c.esi + 0x4u);  // 0045EA18 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045EA1B push eax
    CallAt(c, 0x002F5E10, 0x0045EA21);  // 0045EA1C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045EA21 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0045EA24 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0045EA2B pop esi
    return Ret(c);  // 0045EA2C ret
}

// Cleanup_0033E560 (0033E560)
void Cleanup_0033E560(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033E560 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033E563 add ecx, 0x04
    goto loc_0045F610;  // 0033E566 jmp 0x0045F610
loc_0045F610:
    Push(c, c.esi);  // 0045F610 push esi
    c.esi = c.ecx;  // 0045F611 mov esi, ecx
    CallAt(c, 0x0045F3A0, 0x0045F618);  // 0045F613 call 0x0045F3A0
    c.eax = R32(c.esi + 0x4u);  // 0045F618 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045F61B push eax
    CallAt(c, 0x002F5E10, 0x0045F621);  // 0045F61C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045F621 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0045F624 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0045F62B pop esi
    return Ret(c);  // 0045F62C ret
}

// Cleanup_0033E6E0 (0033E6E0)
void Cleanup_0033E6E0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033E6E0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033E6E3 add ecx, 0x04
    goto loc_0045F630;  // 0033E6E6 jmp 0x0045F630
loc_0045F630:
    Push(c, c.esi);  // 0045F630 push esi
    c.esi = c.ecx;  // 0045F631 mov esi, ecx
    CallAt(c, 0x0045F110, 0x0045F638);  // 0045F633 call 0x0045F110
    c.eax = R32(c.esi + 0x4u);  // 0045F638 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045F63B push eax
    CallAt(c, 0x002F5E10, 0x0045F641);  // 0045F63C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045F641 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0045F644 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0045F64B pop esi
    return Ret(c);  // 0045F64C ret
}

// Cleanup_0033E848 (0033E848)
void Cleanup_0033E848(X86Context& c) {
    c.ecx = c.ebp - 0x1Cu;  // 0033E848 lea ecx, [ebp-0x1C]
    goto loc_00458CD0;  // 0033E84B jmp 0x00458CD0
loc_00458CD0:
    c.ecx = c.ecx + 0x4u;  // 00458CD0 add ecx, 0x04
    return Jump(c, 0x0011D640);  // 00458CD3 jmp 0x0011D640
}

// Cleanup_0033E8A8 (0033E8A8)
void Cleanup_0033E8A8(X86Context& c) {
    c.ecx = c.ebp - 0x1Cu;  // 0033E8A8 lea ecx, [ebp-0x1C]
    goto loc_0045E530;  // 0033E8AB jmp 0x0045E530
loc_0045E530:
    c.eax = R32(c.ecx + 0x4u);  // 0045E530 mov eax, [ecx+0x04]
    if (c.eax != 0) {  // 0045E535 jz 0x0045E53E
        Push(c, c.eax);  // 0045E537 push eax
        CallAt(c, 0x002F5E10, 0x0045E53D);  // 0045E538 call 0x002F5E10
        c.ecx = Pop(c);  // 0045E53D pop ecx
    }
    return Ret(c);  // 0045E53E ret
}

// Cleanup_0033E9E0 (0033E9E0)
void Cleanup_0033E9E0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033E9E0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033E9E3 add ecx, 0x04
    goto loc_004617E0;  // 0033E9E6 jmp 0x004617E0
loc_004617E0:
    Push(c, c.esi);  // 004617E0 push esi
    c.esi = c.ecx;  // 004617E1 mov esi, ecx
    CallAt(c, 0x004613C0, 0x004617E8);  // 004617E3 call 0x004613C0
    c.eax = R32(c.esi + 0x4u);  // 004617E8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 004617EB push eax
    CallAt(c, 0x002F5E10, 0x004617F1);  // 004617EC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004617F1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 004617F4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 004617FB pop esi
    return Ret(c);  // 004617FC ret
}

// Cleanup_0033EA00 (0033EA00)
void Cleanup_0033EA00(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EA00 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EA03 add ecx, 0x04
    goto loc_00461800;  // 0033EA06 jmp 0x00461800
loc_00461800:
    Push(c, c.esi);  // 00461800 push esi
    c.esi = c.ecx;  // 00461801 mov esi, ecx
    CallAt(c, 0x00461400, 0x00461808);  // 00461803 call 0x00461400
    c.eax = R32(c.esi + 0x4u);  // 00461808 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046180B push eax
    CallAt(c, 0x002F5E10, 0x00461811);  // 0046180C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461811 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00461814 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046181B pop esi
    return Ret(c);  // 0046181C ret
}

// Cleanup_0033EA20 (0033EA20)
void Cleanup_0033EA20(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EA20 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EA23 add ecx, 0x04
    goto loc_00461820;  // 0033EA26 jmp 0x00461820
loc_00461820:
    Push(c, c.esi);  // 00461820 push esi
    c.esi = c.ecx;  // 00461821 mov esi, ecx
    CallAt(c, 0x004613C0, 0x00461828);  // 00461823 call 0x004613C0
    c.eax = R32(c.esi + 0x4u);  // 00461828 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046182B push eax
    CallAt(c, 0x002F5E10, 0x00461831);  // 0046182C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461831 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00461834 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046183B pop esi
    return Ret(c);  // 0046183C ret
}

// Cleanup_0033EA40 (0033EA40)
void Cleanup_0033EA40(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EA40 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EA43 add ecx, 0x04
    goto loc_00461A80;  // 0033EA46 jmp 0x00461A80
loc_00461A80:
    Push(c, c.esi);  // 00461A80 push esi
    c.esi = c.ecx;  // 00461A81 mov esi, ecx
    CallAt(c, 0x00461450, 0x00461A88);  // 00461A83 call 0x00461450
    c.eax = R32(c.esi + 0x4u);  // 00461A88 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00461A8B push eax
    CallAt(c, 0x002F5E10, 0x00461A91);  // 00461A8C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461A91 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00461A94 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 00461A9B pop esi
    return Ret(c);  // 00461A9C ret
}

// Cleanup_0033EA60 (0033EA60)
void Cleanup_0033EA60(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EA60 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EA63 add ecx, 0x04
    goto loc_004622A0;  // 0033EA66 jmp 0x004622A0
loc_004622A0:
    Push(c, c.esi);  // 004622A0 push esi
    c.esi = c.ecx;  // 004622A1 mov esi, ecx
    CallAt(c, 0x00461490, 0x004622A8);  // 004622A3 call 0x00461490
    c.eax = R32(c.esi + 0x4u);  // 004622A8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 004622AB push eax
    CallAt(c, 0x002F5E10, 0x004622B1);  // 004622AC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004622B1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 004622B4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 004622BB pop esi
    return Ret(c);  // 004622BC ret
}

// Cleanup_0033EB00 (0033EB00)
void Cleanup_0033EB00(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EB00 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EB03 add ecx, 0x04
    goto loc_004622C0;  // 0033EB06 jmp 0x004622C0
loc_004622C0:
    Push(c, c.esi);  // 004622C0 push esi
    c.esi = c.ecx;  // 004622C1 mov esi, ecx
    CallAt(c, 0x00461AA0, 0x004622C8);  // 004622C3 call 0x00461AA0
    c.eax = R32(c.esi + 0x4u);  // 004622C8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 004622CB push eax
    CallAt(c, 0x002F5E10, 0x004622D1);  // 004622CC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004622D1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 004622D4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 004622DB pop esi
    return Ret(c);  // 004622DC ret
}

// Cleanup_0033EB40 (0033EB40)
void Cleanup_0033EB40(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EB40 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EB43 add ecx, 0x04
    goto loc_00462410;  // 0033EB46 jmp 0x00462410
loc_00462410:
    Push(c, c.esi);  // 00462410 push esi
    c.esi = c.ecx;  // 00462411 mov esi, ecx
    CallAt(c, 0x00463C30, 0x00462418);  // 00462413 call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 00462418 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046241B push eax
    CallAt(c, 0x002F5E10, 0x00462421);  // 0046241C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00462421 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00462424 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046242B pop esi
    return Ret(c);  // 0046242C ret
}

// Cleanup_0033EB60 (0033EB60)
void Cleanup_0033EB60(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EB60 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EB63 add ecx, 0x04
    goto loc_00462470;  // 0033EB66 jmp 0x00462470
loc_00462470:
    Push(c, c.esi);  // 00462470 push esi
    c.esi = c.ecx;  // 00462471 mov esi, ecx
    CallAt(c, 0x00462260, 0x00462478);  // 00462473 call 0x00462260
    c.eax = R32(c.esi + 0x4u);  // 00462478 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046247B push eax
    CallAt(c, 0x002F5E10, 0x00462481);  // 0046247C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00462481 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00462484 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046248B pop esi
    return Ret(c);  // 0046248C ret
}

// Cleanup_0033EB80 (0033EB80)
void Cleanup_0033EB80(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0033EB80 lea ecx, [ebp-0x60]
    goto loc_0045F370;  // 0033EB83 jmp 0x0045F370
loc_0045F370:
    return Jump(c, 0x0045F0A0);  // 0045F370 jmp 0x0045F0A0
}

// Cleanup_0033EB88 (0033EB88)
void Cleanup_0033EB88(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0033EB88 lea ecx, [ebp-0x38]
    goto loc_0045F380;  // 0033EB8B jmp 0x0045F380
loc_0045F380:
    c.ecx = c.ecx + 0x4u;  // 0045F380 add ecx, 0x04
    return Jump(c, 0x0045F0A0);  // 0045F383 jmp 0x0045F0A0
}

// Cleanup_0033EBA0 (0033EBA0)
void Cleanup_0033EBA0(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0033EBA0 lea ecx, [ebp-0x60]
    goto loc_0045F360;  // 0033EBA3 jmp 0x0045F360
loc_0045F360:
    return Jump(c, 0x0045F1A0);  // 0045F360 jmp 0x0045F1A0
}

// Cleanup_0033EBA8 (0033EBA8)
void Cleanup_0033EBA8(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0033EBA8 lea ecx, [ebp-0x38]
    goto loc_0045F390;  // 0033EBAB jmp 0x0045F390
loc_0045F390:
    c.ecx = c.ecx + 0x4u;  // 0045F390 add ecx, 0x04
    return Jump(c, 0x0045F1A0);  // 0045F393 jmp 0x0045F1A0
}

// Cleanup_0033EC28 (0033EC28)
void Cleanup_0033EC28(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0033EC28 lea ecx, [ebp-0x38]
    goto loc_0045F210;  // 0033EC2B jmp 0x0045F210
loc_0045F210:
    c.ecx = c.ecx + 0x4u;  // 0045F210 add ecx, 0x04
    return Jump(c, 0x0045EBE0);  // 0045F213 jmp 0x0045EBE0
}

// Cleanup_0033EC48 (0033EC48)
void Cleanup_0033EC48(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0033EC48 lea ecx, [ebp-0x38]
    goto loc_0045F230;  // 0033EC4B jmp 0x0045F230
loc_0045F230:
    c.ecx = c.ecx + 0x4u;  // 0045F230 add ecx, 0x04
    return Jump(c, 0x0045EC50);  // 0045F233 jmp 0x0045EC50
}

// Cleanup_0033EC60 (0033EC60)
void Cleanup_0033EC60(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0033EC60 lea ecx, [ebp-0x60]
    goto loc_0045F240;  // 0033EC63 jmp 0x0045F240
loc_0045F240:
    return Jump(c, 0x0045EBE0);  // 0045F240 jmp 0x0045EBE0
}

// Cleanup_0033EC80 (0033EC80)
void Cleanup_0033EC80(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0033EC80 lea ecx, [ebp-0x60]
    goto loc_004603F0;  // 0033EC83 jmp 0x004603F0
loc_004603F0:
    return Jump(c, 0x00460F10);  // 004603F0 jmp 0x00460F10
}

// Cleanup_0033EC88 (0033EC88)
void Cleanup_0033EC88(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0033EC88 lea ecx, [ebp-0x38]
    goto loc_00461500;  // 0033EC8B jmp 0x00461500
loc_00461500:
    c.ecx = c.ecx + 0x4u;  // 00461500 add ecx, 0x04
    return Jump(c, 0x00460F10);  // 00461503 jmp 0x00460F10
}

// Cleanup_0033ECA0 (0033ECA0)
void Cleanup_0033ECA0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033ECA0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033ECA3 add ecx, 0x04
    goto loc_00463CE0;  // 0033ECA6 jmp 0x00463CE0
loc_00463CE0:
    Push(c, c.esi);  // 00463CE0 push esi
    c.esi = c.ecx;  // 00463CE1 mov esi, ecx
    CallAt(c, 0x004622E0, 0x00463CE8);  // 00463CE3 call 0x004622E0
    c.eax = R32(c.esi + 0x4u);  // 00463CE8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00463CEB push eax
    CallAt(c, 0x002F5E10, 0x00463CF1);  // 00463CEC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00463CF1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00463CF4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 00463CFB pop esi
    return Ret(c);  // 00463CFC ret
}

// Cleanup_0033ECE0 (0033ECE0)
void Cleanup_0033ECE0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033ECE0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033ECE3 add ecx, 0x04
    goto loc_00464450;  // 0033ECE6 jmp 0x00464450
loc_00464450:
    Push(c, c.esi);  // 00464450 push esi
    c.esi = c.ecx;  // 00464451 mov esi, ecx
    CallAt(c, 0x00463C30, 0x00464458);  // 00464453 call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 00464458 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046445B push eax
    CallAt(c, 0x002F5E10, 0x00464461);  // 0046445C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00464461 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00464464 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046446B pop esi
    return Ret(c);  // 0046446C ret
}

// Cleanup_0033ED00 (0033ED00)
void Cleanup_0033ED00(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033ED00 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033ED03 add ecx, 0x04
    goto loc_00464470;  // 0033ED06 jmp 0x00464470
loc_00464470:
    Push(c, c.esi);  // 00464470 push esi
    c.esi = c.ecx;  // 00464471 mov esi, ecx
    CallAt(c, 0x00462430, 0x00464478);  // 00464473 call 0x00462430
    c.eax = R32(c.esi + 0x4u);  // 00464478 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046447B push eax
    CallAt(c, 0x002F5E10, 0x00464481);  // 0046447C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00464481 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00464484 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046448B pop esi
    return Ret(c);  // 0046448C ret
}

// Cleanup_0033ED60 (0033ED60)
void Cleanup_0033ED60(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033ED60 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033ED63 add ecx, 0x04
    goto loc_00464BE0;  // 0033ED66 jmp 0x00464BE0
loc_00464BE0:
    Push(c, c.esi);  // 00464BE0 push esi
    c.esi = c.ecx;  // 00464BE1 mov esi, ecx
    CallAt(c, 0x00463C30, 0x00464BE8);  // 00464BE3 call 0x00463C30
    c.eax = R32(c.esi + 0x4u);  // 00464BE8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00464BEB push eax
    CallAt(c, 0x002F5E10, 0x00464BF1);  // 00464BEC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00464BF1 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00464BF4 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 00464BFB pop esi
    return Ret(c);  // 00464BFC ret
}

// Cleanup_0033EDA0 (0033EDA0)
void Cleanup_0033EDA0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EDA0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EDA3 add ecx, 0x04
    goto loc_00465700;  // 0033EDA6 jmp 0x00465700
loc_00465700:
    Push(c, c.esi);  // 00465700 push esi
    c.esi = c.ecx;  // 00465701 mov esi, ecx
    CallAt(c, 0x00465680, 0x00465708);  // 00465703 call 0x00465680
    c.eax = R32(c.esi + 0x4u);  // 00465708 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046570B push eax
    CallAt(c, 0x002F5E10, 0x00465711);  // 0046570C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00465711 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00465714 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046571B pop esi
    return Ret(c);  // 0046571C ret
}

// Cleanup_0033EDC0 (0033EDC0)
void Cleanup_0033EDC0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0033EDC0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0033EDC3 add ecx, 0x04
    goto loc_00465810;  // 0033EDC6 jmp 0x00465810
loc_00465810:
    Push(c, c.esi);  // 00465810 push esi
    c.esi = c.ecx;  // 00465811 mov esi, ecx
    CallAt(c, 0x004656C0, 0x00465818);  // 00465813 call 0x004656C0
    c.eax = R32(c.esi + 0x4u);  // 00465818 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0046581B push eax
    CallAt(c, 0x002F5E10, 0x00465821);  // 0046581C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00465821 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 00465824 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0046582B pop esi
    return Ret(c);  // 0046582C ret
}

// Cleanup_003407BA (003407BA)
void Cleanup_003407BA(X86Context& c) {
    c.ecx = c.ebp - 0x54u;  // 003407BA lea ecx, [ebp-0x54]
    goto loc_004B1260;  // 003407BD jmp 0x004B1260
loc_004B1260:
    Push(c, c.ebx);  // 004B1260 push ebx
    c.ebx = c.ecx;  // 004B1261 mov ebx, ecx
    Push(c, c.esi);  // 004B1263 push esi
    c.esi = R32(c.ebx);  // 004B1264 mov esi, [ebx]
    if (c.esi == 0) goto loc_004B1292;  // 004B1268 jz 0x004B1292
    c.eax = R32(c.ebx + 0x8u);  // 004B126A mov eax, [ebx+0x08]
    c.eax = c.eax + c.eax * 8;  // 004B126D lea eax, [eax+eax*8]
    Push(c, c.edi);  // 004B1270 push edi
    c.edi = c.esi + c.eax * 4;  // 004B1271 lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_004B1286;  // 004B1276 jz 0x004B1286
loc_004B1278:
    c.ecx = c.esi;  // 004B1278 mov ecx, esi
    CallAt(c, 0x00458CC0, 0x004B127F);  // 004B127A call 0x00458CC0
    c.esi = c.esi + 0x24u;  // 004B127F add esi, 0x24
    if (c.esi != c.edi) goto loc_004B1278;  // 004B1284 jnz 0x004B1278
loc_004B1286:
    c.ecx = R32(c.ebx);  // 004B1286 mov ecx, [ebx]
    Push(c, c.ecx);  // 004B1288 push ecx
    CallAt(c, 0x002F5E10, 0x004B128E);  // 004B1289 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B128E add esp, 0x04
    c.edi = Pop(c);  // 004B1291 pop edi
loc_004B1292:
    c.esi = Pop(c);  // 004B1292 pop esi
    c.ebx = Pop(c);  // 004B1293 pop ebx
    return Ret(c);  // 004B1294 ret
}

// Cleanup_003431D0 (003431D0)
void Cleanup_003431D0(X86Context& c) {
    goto loc_003431D0;
loc_00013DE0:
    W32(c.ecx, 0x7F48C4u);  // 00013DE0 mov dword ptr [ecx], 0x7F48C4
    return Ret(c);  // 00013DE6 ret
loc_003431D0:
    c.ecx = c.ebp - 0x1Cu;  // 003431D0 lea ecx, [ebp-0x1C]
    goto loc_00013DE0;  // 003431D3 jmp 0x00013DE0
}

// Cleanup_003431D8 (003431D8)
void Cleanup_003431D8(X86Context& c) {
    goto loc_003431D8;
loc_00014C80:
    Push(c, c.esi);  // 00014C80 push esi
    c.esi = c.ecx;  // 00014C81 mov esi, ecx
    c.ecx = c.esi + 0xCu;  // 00014C83 lea ecx, [esi+0x0C]
    CallAt(c, 0x0011D640, 0x00014C8B);  // 00014C86 call 0x0011D640
    W32(c.esi, 0x7F48C4u);  // 00014C8B mov dword ptr [esi], 0x7F48C4
    c.esi = Pop(c);  // 00014C91 pop esi
    return Ret(c);  // 00014C92 ret
loc_003431D8:
    c.ecx = c.ebp - 0x1Cu;  // 003431D8 lea ecx, [ebp-0x1C]
    goto loc_00014C80;  // 003431DB jmp 0x00014C80
}

// Cleanup_00343290 (00343290)
void Cleanup_00343290(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 00343290 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 00343293 add ecx, 0x04
    goto loc_004B1A80;  // 00343296 jmp 0x004B1A80
loc_004B1A80:
    Push(c, c.esi);  // 004B1A80 push esi
    c.esi = c.ecx;  // 004B1A81 mov esi, ecx
    CallAt(c, 0x004B12A0, 0x004B1A88);  // 004B1A83 call 0x004B12A0
    c.eax = R32(c.esi + 0x4u);  // 004B1A88 mov eax, [esi+0x04]
    Push(c, c.eax);  // 004B1A8B push eax
    CallAt(c, 0x002F5E10, 0x004B1A91);  // 004B1A8C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B1A91 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 004B1A94 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 004B1A9B pop esi
    return Ret(c);  // 004B1A9C ret
}

// Cleanup_00343354 (00343354)
void Cleanup_00343354(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 00343354 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x8A0u;  // 00343357 add ecx, 0x8A0
    goto loc_004B1C40;  // 0034335D jmp 0x004B1C40
loc_004B1C40:
    Push(c, c.ebx);  // 004B1C40 push ebx
    c.ebx = c.ecx;  // 004B1C41 mov ebx, ecx
    Push(c, c.esi);  // 004B1C43 push esi
    c.esi = R32(c.ebx);  // 004B1C44 mov esi, [ebx]
    if (c.esi == 0) goto loc_004B1C72;  // 004B1C48 jz 0x004B1C72
    c.eax = R32(c.ebx + 0x8u);  // 004B1C4A mov eax, [ebx+0x08]
    c.eax = c.eax + c.eax * 2;  // 004B1C4D lea eax, [eax+eax*2]
    Push(c, c.edi);  // 004B1C50 push edi
    c.edi = c.esi + c.eax * 8;  // 004B1C51 lea edi, [esi+eax*8]
    if (c.esi == c.edi) goto loc_004B1C66;  // 004B1C56 jz 0x004B1C66
loc_004B1C58:
    c.ecx = c.esi;  // 004B1C58 mov ecx, esi
    CallAt(c, 0x004B1650, 0x004B1C5F);  // 004B1C5A call 0x004B1650
    c.esi = c.esi + 0x18u;  // 004B1C5F add esi, 0x18
    if (c.esi != c.edi) goto loc_004B1C58;  // 004B1C64 jnz 0x004B1C58
loc_004B1C66:
    c.ecx = R32(c.ebx);  // 004B1C66 mov ecx, [ebx]
    Push(c, c.ecx);  // 004B1C68 push ecx
    CallAt(c, 0x002F5E10, 0x004B1C6E);  // 004B1C69 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B1C6E add esp, 0x04
    c.edi = Pop(c);  // 004B1C71 pop edi
loc_004B1C72:
    c.esi = Pop(c);  // 004B1C72 pop esi
    c.ebx = Pop(c);  // 004B1C73 pop ebx
    return Ret(c);  // 004B1C74 ret
}

// Cleanup_003482D9 (003482D9)
void Cleanup_003482D9(X86Context& c) {
    c.ecx = c.ebp + 0xCu;  // 003482D9 lea ecx, [ebp+0x0C]
    goto loc_0052DD50;  // 003482DC jmp 0x0052DD50
loc_0052DD50:
    Push(c, c.esi);  // 0052DD50 push esi
    c.esi = c.ecx;  // 0052DD51 mov esi, ecx
    CallAt(c, 0x0052DC30, 0x0052DD58);  // 0052DD53 call 0x0052DC30
    c.eax = R32(c.esi + 0x4u);  // 0052DD58 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052DD5B push eax
    CallAt(c, 0x002F5E10, 0x0052DD61);  // 0052DD5C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052DD61 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0052DD64 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0052DD6B pop esi
    return Ret(c);  // 0052DD6C ret
}

// Cleanup_00349340 (00349340)
void Cleanup_00349340(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 00349340 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 00349343 add ecx, 0x04
    goto loc_0052E760;  // 00349346 jmp 0x0052E760
loc_0052E760:
    Push(c, c.esi);  // 0052E760 push esi
    c.esi = c.ecx;  // 0052E761 mov esi, ecx
    CallAt(c, 0x0052DE80, 0x0052E768);  // 0052E763 call 0x0052DE80
    c.eax = R32(c.esi + 0x4u);  // 0052E768 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052E76B push eax
    CallAt(c, 0x002F5E10, 0x0052E771);  // 0052E76C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052E771 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0052E774 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0052E77B pop esi
    return Ret(c);  // 0052E77C ret
}

// Cleanup_003493F8 (003493F8)
void Cleanup_003493F8(X86Context& c) {
    c.ecx = c.ebp - 0x1Cu;  // 003493F8 lea ecx, [ebp-0x1C]
    goto loc_0052D770;  // 003493FB jmp 0x0052D770
loc_0052D770:
    c.eax = R32(c.ecx + 0x4u);  // 0052D770 mov eax, [ecx+0x04]
    if (c.eax != 0) {  // 0052D775 jz 0x0052D77E
        Push(c, c.eax);  // 0052D777 push eax
        CallAt(c, 0x002F5E10, 0x0052D77D);  // 0052D778 call 0x002F5E10
        c.ecx = Pop(c);  // 0052D77D pop ecx
    }
    return Ret(c);  // 0052D77E ret
}

// Cleanup_0034E020 (0034E020)
void Cleanup_0034E020(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0034E020 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0034E023 add ecx, 0x04
    goto loc_005B4EF0;  // 0034E026 jmp 0x005B4EF0
loc_005B4EF0:
    Push(c, c.esi);  // 005B4EF0 push esi
    c.esi = c.ecx;  // 005B4EF1 mov esi, ecx
    CallAt(c, 0x005B4C40, 0x005B4EF8);  // 005B4EF3 call 0x005B4C40
    c.eax = R32(c.esi + 0x4u);  // 005B4EF8 mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B4EFB push eax
    CallAt(c, 0x002F5E10, 0x005B4F01);  // 005B4EFC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B4F01 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 005B4F04 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 005B4F0B pop esi
    return Ret(c);  // 005B4F0C ret
}

// Cleanup_0034E140 (0034E140)
void Cleanup_0034E140(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0034E140 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0034E143 add ecx, 0x04
    goto loc_005B5B30;  // 0034E146 jmp 0x005B5B30
loc_005B5B30:
    Push(c, c.esi);  // 005B5B30 push esi
    c.esi = c.ecx;  // 005B5B31 mov esi, ecx
    CallAt(c, 0x005B5AB0, 0x005B5B38);  // 005B5B33 call 0x005B5AB0
    c.eax = R32(c.esi + 0x4u);  // 005B5B38 mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B5B3B push eax
    CallAt(c, 0x002F5E10, 0x005B5B41);  // 005B5B3C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B5B41 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 005B5B44 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 005B5B4B pop esi
    return Ret(c);  // 005B5B4C ret
}

// Cleanup_0034E160 (0034E160)
void Cleanup_0034E160(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0034E160 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 0034E163 add ecx, 0x04
    goto loc_005B5B50;  // 0034E166 jmp 0x005B5B50
loc_005B5B50:
    Push(c, c.esi);  // 005B5B50 push esi
    c.esi = c.ecx;  // 005B5B51 mov esi, ecx
    CallAt(c, 0x005B5AF0, 0x005B5B58);  // 005B5B53 call 0x005B5AF0
    c.eax = R32(c.esi + 0x4u);  // 005B5B58 mov eax, [esi+0x04]
    Push(c, c.eax);  // 005B5B5B push eax
    CallAt(c, 0x002F5E10, 0x005B5B61);  // 005B5B5C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005B5B61 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 005B5B64 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 005B5B6B pop esi
    return Ret(c);  // 005B5B6C ret
}

// Cleanup_0034E180 (0034E180)
void Cleanup_0034E180(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0034E180 lea ecx, [ebp-0x60]
    goto loc_005B5470;  // 0034E183 jmp 0x005B5470
loc_005B5470:
    return Jump(c, 0x005B5020);  // 005B5470 jmp 0x005B5020
}

// Cleanup_0034E188 (0034E188)
void Cleanup_0034E188(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0034E188 lea ecx, [ebp-0x38]
    goto loc_005B5480;  // 0034E18B jmp 0x005B5480
loc_005B5480:
    c.ecx = c.ecx + 0x4u;  // 005B5480 add ecx, 0x04
    return Jump(c, 0x005B5020);  // 005B5483 jmp 0x005B5020
}

// Cleanup_0034E1A8 (0034E1A8)
void Cleanup_0034E1A8(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0034E1A8 lea ecx, [ebp-0x38]
    goto loc_005B5490;  // 0034E1AB jmp 0x005B5490
loc_005B5490:
    c.ecx = c.ecx + 0x4u;  // 005B5490 add ecx, 0x04
    return Jump(c, 0x0045EBE0);  // 005B5493 jmp 0x0045EBE0
}

// Cleanup_0034E602 (0034E602)
void Cleanup_0034E602(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 0034E602 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x944u;  // 0034E605 add ecx, 0x944
    goto loc_005B4BD0;  // 0034E60B jmp 0x005B4BD0
loc_005B4BD0:
    c.eax = R32(c.ecx);  // 005B4BD0 mov eax, [ecx]
    if (c.eax != 0) {  // 005B4BD4 jz 0x005B4BDD
        Push(c, c.eax);  // 005B4BD6 push eax
        CallAt(c, 0x002F5E10, 0x005B4BDC);  // 005B4BD7 call 0x002F5E10
        c.ecx = Pop(c);  // 005B4BDC pop ecx
    }
    return Ret(c);  // 005B4BDD ret
}

// Cleanup_003638A6 (003638A6)
void Cleanup_003638A6(X86Context& c) {
    c.ecx = c.ebp - 0x24u;  // 003638A6 lea ecx, [ebp-0x24]
    goto loc_0045D5E0;  // 003638A9 jmp 0x0045D5E0
loc_0045D5E0:
    c.eax = R32(c.ecx);  // 0045D5E0 mov eax, [ecx]
    if (c.eax != 0) {  // 0045D5E4 jz 0x0045D5ED
        Push(c, c.eax);  // 0045D5E6 push eax
        CallAt(c, 0x002F5E10, 0x0045D5EC);  // 0045D5E7 call 0x002F5E10
        c.ecx = Pop(c);  // 0045D5EC pop ecx
    }
    return Ret(c);  // 0045D5ED ret
}

// Cleanup_00368D7C (00368D7C)
void Cleanup_00368D7C(X86Context& c) {
    goto loc_00368D7C;
loc_0011D2C0:
    return Jump(c, 0x0078B9D0);  // 0011D2C0 jmp 0x0078B9D0
loc_00368D7C:
    c.ecx = c.ebp - 0x40u;  // 00368D7C lea ecx, [ebp-0x40]
    goto loc_0011D2C0;  // 00368D7F jmp 0x0011D2C0
}

// Cleanup_003696E0 (003696E0)
void Cleanup_003696E0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 003696E0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 003696E3 add ecx, 0x04
    goto loc_0078B160;  // 003696E6 jmp 0x0078B160
loc_0078B160:
    Push(c, c.esi);  // 0078B160 push esi
    c.esi = c.ecx;  // 0078B161 mov esi, ecx
    CallAt(c, 0x0078ADE0, 0x0078B168);  // 0078B163 call 0x0078ADE0
    c.eax = R32(c.esi + 0x4u);  // 0078B168 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078B16B push eax
    CallAt(c, 0x002F5E10, 0x0078B171);  // 0078B16C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078B171 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0078B174 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0078B17B pop esi
    return Ret(c);  // 0078B17C ret
}

// Cleanup_00369958 (00369958)
void Cleanup_00369958(X86Context& c) {
    c.ecx = c.ebp - 0x1Cu;  // 00369958 lea ecx, [ebp-0x1C]
    goto loc_0045D5A0;  // 0036995B jmp 0x0045D5A0
loc_0045D5A0:
    Push(c, c.ebx);  // 0045D5A0 push ebx
    c.ebx = c.ecx;  // 0045D5A1 mov ebx, ecx
    Push(c, c.esi);  // 0045D5A3 push esi
    c.esi = R32(c.ebx + 0x4u);  // 0045D5A4 mov esi, [ebx+0x04]
    if (c.esi == 0) goto loc_0045D5D1;  // 0045D5A9 jz 0x0045D5D1
    c.eax = R32(c.ebx + 0xCu);  // 0045D5AB mov eax, [ebx+0x0C]
    Push(c, c.edi);  // 0045D5AE push edi
    c.edi = c.esi + c.eax * 4;  // 0045D5AF lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_0045D5C4;  // 0045D5B4 jz 0x0045D5C4
loc_0045D5B6:
    c.ecx = c.esi;  // 0045D5B6 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045D5BD);  // 0045D5B8 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045D5BD add esi, 0x04
    if (c.esi != c.edi) goto loc_0045D5B6;  // 0045D5C2 jnz 0x0045D5B6
loc_0045D5C4:
    c.ecx = R32(c.ebx + 0x4u);  // 0045D5C4 mov ecx, [ebx+0x04]
    Push(c, c.ecx);  // 0045D5C7 push ecx
    CallAt(c, 0x002F5E10, 0x0045D5CD);  // 0045D5C8 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045D5CD add esp, 0x04
    c.edi = Pop(c);  // 0045D5D0 pop edi
loc_0045D5D1:
    c.esi = Pop(c);  // 0045D5D1 pop esi
    c.ebx = Pop(c);  // 0045D5D2 pop ebx
    return Ret(c);  // 0045D5D3 ret
}

// Cleanup_003699F0 (003699F0)
void Cleanup_003699F0(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 003699F0 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 003699F3 add ecx, 0x04
    goto loc_0078D620;  // 003699F6 jmp 0x0078D620
loc_0078D620:
    Push(c, c.esi);  // 0078D620 push esi
    c.esi = c.ecx;  // 0078D621 mov esi, ecx
    CallAt(c, 0x0078D500, 0x0078D628);  // 0078D623 call 0x0078D500
    c.eax = R32(c.esi + 0x4u);  // 0078D628 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D62B push eax
    CallAt(c, 0x002F5E10, 0x0078D631);  // 0078D62C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D631 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0078D634 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0078D63B pop esi
    return Ret(c);  // 0078D63C ret
}

// Cleanup_00369A10 (00369A10)
void Cleanup_00369A10(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 00369A10 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 00369A13 add ecx, 0x04
    goto loc_0078D640;  // 00369A16 jmp 0x0078D640
loc_0078D640:
    Push(c, c.esi);  // 0078D640 push esi
    c.esi = c.ecx;  // 0078D641 mov esi, ecx
    CallAt(c, 0x0078D540, 0x0078D648);  // 0078D643 call 0x0078D540
    c.eax = R32(c.esi + 0x4u);  // 0078D648 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D64B push eax
    CallAt(c, 0x002F5E10, 0x0078D651);  // 0078D64C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D651 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0078D654 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0078D65B pop esi
    return Ret(c);  // 0078D65C ret
}

// Cleanup_00369A30 (00369A30)
void Cleanup_00369A30(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 00369A30 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x4u;  // 00369A33 add ecx, 0x04
    goto loc_0078D660;  // 00369A36 jmp 0x0078D660
loc_0078D660:
    Push(c, c.esi);  // 0078D660 push esi
    c.esi = c.ecx;  // 0078D661 mov esi, ecx
    CallAt(c, 0x0078D580, 0x0078D668);  // 0078D663 call 0x0078D580
    c.eax = R32(c.esi + 0x4u);  // 0078D668 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0078D66B push eax
    CallAt(c, 0x002F5E10, 0x0078D671);  // 0078D66C call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0078D671 add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0078D674 mov dword ptr [esi+0x04], 0x00
    c.esi = Pop(c);  // 0078D67B pop esi
    return Ret(c);  // 0078D67C ret
}

// Cleanup_00369A70 (00369A70)
void Cleanup_00369A70(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 00369A70 lea ecx, [ebp-0x60]
    goto loc_00460F00;  // 00369A73 jmp 0x00460F00
loc_00460F00:
    return Jump(c, 0x0045FE40);  // 00460F00 jmp 0x0045FE40
}

// Cleanup_00369A78 (00369A78)
void Cleanup_00369A78(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 00369A78 lea ecx, [ebp-0x38]
    goto loc_00461440;  // 00369A7B jmp 0x00461440
loc_00461440:
    c.ecx = c.ecx + 0x4u;  // 00461440 add ecx, 0x04
    return Jump(c, 0x0045FE40);  // 00461443 jmp 0x0045FE40
}

// Cleanup_00369A98 (00369A98)
void Cleanup_00369A98(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 00369A98 lea ecx, [ebp-0x38]
    goto loc_0078C0B0;  // 00369A9B jmp 0x0078C0B0
loc_0078C0B0:
    c.ecx = c.ecx + 0x4u;  // 0078C0B0 add ecx, 0x04
    return Jump(c, 0x0078B9D0);  // 0078C0B3 jmp 0x0078B9D0
}

// Cleanup_00369AB8 (00369AB8)
void Cleanup_00369AB8(X86Context& c) {
    c.ecx = c.ebp - 0xC8u;  // 00369AB8 lea ecx, [ebp-0xC8]
    goto loc_0078C0D0;  // 00369ABE jmp 0x0078C0D0
loc_0078C0D0:
    c.ecx = c.ecx + 0x4u;  // 0078C0D0 add ecx, 0x04
    return Jump(c, 0x0078C060);  // 0078C0D3 jmp 0x0078C060
}

// Cleanup_00369AD8 (00369AD8)
void Cleanup_00369AD8(X86Context& c) {
    c.ecx = c.ebp - 0x44u;  // 00369AD8 lea ecx, [ebp-0x44]
    goto loc_0078C0C0;  // 00369ADB jmp 0x0078C0C0
loc_0078C0C0:
    c.ecx = c.ecx + 0x4u;  // 0078C0C0 add ecx, 0x04
    return Jump(c, 0x0078C000);  // 0078C0C3 jmp 0x0078C000
}

// Cleanup_00369B58 (00369B58)
void Cleanup_00369B58(X86Context& c) {
    goto loc_00369B58;
loc_0011D350:
    return Jump(c, 0x0078D8A0);  // 0011D350 jmp 0x0078D8A0
loc_00369B58:
    c.ecx = R32(c.ebp - 0x10u);  // 00369B58 mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x840u;  // 00369B5B add ecx, 0x840
    goto loc_0011D350;  // 00369B61 jmp 0x0011D350
}

// Cleanup_00369B9E (00369B9E)
void Cleanup_00369B9E(X86Context& c) {
    goto loc_00369B9E;
loc_0011D360:
    return Jump(c, 0x0078D910);  // 0011D360 jmp 0x0078D910
loc_00369B9E:
    c.ecx = R32(c.ebp - 0x10u);  // 00369B9E mov ecx, [ebp-0x10]
    c.ecx = c.ecx + 0x938u;  // 00369BA1 add ecx, 0x938
    goto loc_0011D360;  // 00369BA7 jmp 0x0011D360
}

// Cleanup_0036F8E0 (0036F8E0)
void Cleanup_0036F8E0(X86Context& c) {
    c.ecx = c.ebp - 0x28u;  // 0036F8E0 lea ecx, [ebp-0x28]
    goto loc_0045F870;  // 0036F8E3 jmp 0x0045F870
loc_0045F870:
    Push(c, c.ebx);  // 0045F870 push ebx
    c.ebx = c.ecx;  // 0045F871 mov ebx, ecx
    Push(c, c.esi);  // 0045F873 push esi
    c.esi = R32(c.ebx);  // 0045F874 mov esi, [ebx]
    if (c.esi == 0) goto loc_0045F8A2;  // 0045F878 jz 0x0045F8A2
    c.eax = R32(c.ebx + 0x8u);  // 0045F87A mov eax, [ebx+0x08]
    c.eax = c.eax + c.eax * 4;  // 0045F87D lea eax, [eax+eax*4]
    Push(c, c.edi);  // 0045F880 push edi
    c.edi = c.esi + c.eax * 8;  // 0045F881 lea edi, [esi+eax*8]
    if (c.esi == c.edi) goto loc_0045F896;  // 0045F886 jz 0x0045F896
loc_0045F888:
    c.ecx = c.esi;  // 0045F888 mov ecx, esi
    CallAt(c, 0x0011AA90, 0x0045F88F);  // 0045F88A call 0x0011AA90
    c.esi = c.esi + 0x28u;  // 0045F88F add esi, 0x28
    if (c.esi != c.edi) goto loc_0045F888;  // 0045F894 jnz 0x0045F888
loc_0045F896:
    c.ecx = R32(c.ebx);  // 0045F896 mov ecx, [ebx]
    Push(c, c.ecx);  // 0045F898 push ecx
    CallAt(c, 0x002F5E10, 0x0045F89E);  // 0045F899 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045F89E add esp, 0x04
    c.edi = Pop(c);  // 0045F8A1 pop edi
loc_0045F8A2:
    c.esi = Pop(c);  // 0045F8A2 pop esi
    c.ebx = Pop(c);  // 0045F8A3 pop ebx
    return Ret(c);  // 0045F8A4 ret
}

// Cleanup_0036F900 (0036F900)
void Cleanup_0036F900(X86Context& c) {
    c.ecx = c.ebp - 0x28u;  // 0036F900 lea ecx, [ebp-0x28]
    goto loc_004603B0;  // 0036F903 jmp 0x004603B0
loc_004603B0:
    Push(c, c.ebx);  // 004603B0 push ebx
    c.ebx = c.ecx;  // 004603B1 mov ebx, ecx
    Push(c, c.esi);  // 004603B3 push esi
    c.esi = R32(c.ebx);  // 004603B4 mov esi, [ebx]
    if (c.esi == 0) goto loc_004603E2;  // 004603B8 jz 0x004603E2
    c.eax = R32(c.ebx + 0x8u);  // 004603BA mov eax, [ebx+0x08]
    c.eax = c.eax + c.eax * 4;  // 004603BD lea eax, [eax+eax*4]
    Push(c, c.edi);  // 004603C0 push edi
    c.edi = c.esi + c.eax * 8;  // 004603C1 lea edi, [esi+eax*8]
    if (c.esi == c.edi) goto loc_004603D6;  // 004603C6 jz 0x004603D6
loc_004603C8:
    c.ecx = c.esi;  // 004603C8 mov ecx, esi
    CallAt(c, 0x0045F220, 0x004603CF);  // 004603CA call 0x0045F220
    c.esi = c.esi + 0x28u;  // 004603CF add esi, 0x28
    if (c.esi != c.edi) goto loc_004603C8;  // 004603D4 jnz 0x004603C8
loc_004603D6:
    c.ecx = R32(c.ebx);  // 004603D6 mov ecx, [ebx]
    Push(c, c.ecx);  // 004603D8 push ecx
    CallAt(c, 0x002F5E10, 0x004603DE);  // 004603D9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004603DE add esp, 0x04
    c.edi = Pop(c);  // 004603E1 pop edi
loc_004603E2:
    c.esi = Pop(c);  // 004603E2 pop esi
    c.ebx = Pop(c);  // 004603E3 pop ebx
    return Ret(c);  // 004603E4 ret
}

// Cleanup_0036F960 (0036F960)
void Cleanup_0036F960(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0036F960 lea ecx, [ebp-0x60]
    goto loc_00464A10;  // 0036F963 jmp 0x00464A10
loc_00464A10:
    return Jump(c, 0x00463C70);  // 00464A10 jmp 0x00463C70
}

// Cleanup_0036F968 (0036F968)
void Cleanup_0036F968(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0036F968 lea ecx, [ebp-0x38]
    goto loc_00465280;  // 0036F96B jmp 0x00465280
loc_00465280:
    c.ecx = c.ecx + 0x4u;  // 00465280 add ecx, 0x04
    return Jump(c, 0x00463C70);  // 00465283 jmp 0x00463C70
}

// Cleanup_0036F980 (0036F980)
void Cleanup_0036F980(X86Context& c) {
    c.ecx = c.ebp - 0x60u;  // 0036F980 lea ecx, [ebp-0x60]
    goto loc_00465290;  // 0036F983 jmp 0x00465290
loc_00465290:
    return Jump(c, 0x00464A20);  // 00465290 jmp 0x00464A20
}

// Cleanup_0036F988 (0036F988)
void Cleanup_0036F988(X86Context& c) {
    c.ecx = c.ebp - 0x38u;  // 0036F988 lea ecx, [ebp-0x38]
    goto loc_00465660;  // 0036F98B jmp 0x00465660
loc_00465660:
    c.ecx = c.ecx + 0x4u;  // 00465660 add ecx, 0x04
    return Jump(c, 0x00464A20);  // 00465663 jmp 0x00464A20
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0033AFD0) { decomp::exact::Cleanup_0033AFD0(ctx); }
DECOMP_FUNC(0033AFD8) { decomp::exact::Cleanup_0033AFD8(ctx); }
DECOMP_FUNC(0033AFF0) { decomp::exact::Cleanup_0033AFF0(ctx); }
DECOMP_FUNC(0033AFF8) { decomp::exact::Cleanup_0033AFF8(ctx); }
DECOMP_FUNC(0033E0E0) { decomp::exact::Cleanup_0033E0E0(ctx); }
DECOMP_FUNC(0033E110) { decomp::exact::Cleanup_0033E110(ctx); }
DECOMP_FUNC(0033E130) { decomp::exact::Cleanup_0033E130(ctx); }
DECOMP_FUNC(0033E560) { decomp::exact::Cleanup_0033E560(ctx); }
DECOMP_FUNC(0033E6E0) { decomp::exact::Cleanup_0033E6E0(ctx); }
DECOMP_FUNC(0033E848) { decomp::exact::Cleanup_0033E848(ctx); }
DECOMP_FUNC(0033E8A8) { decomp::exact::Cleanup_0033E8A8(ctx); }
DECOMP_FUNC(0033E9E0) { decomp::exact::Cleanup_0033E9E0(ctx); }
DECOMP_FUNC(0033EA00) { decomp::exact::Cleanup_0033EA00(ctx); }
DECOMP_FUNC(0033EA20) { decomp::exact::Cleanup_0033EA20(ctx); }
DECOMP_FUNC(0033EA40) { decomp::exact::Cleanup_0033EA40(ctx); }
DECOMP_FUNC(0033EA60) { decomp::exact::Cleanup_0033EA60(ctx); }
DECOMP_FUNC(0033EB00) { decomp::exact::Cleanup_0033EB00(ctx); }
DECOMP_FUNC(0033EB40) { decomp::exact::Cleanup_0033EB40(ctx); }
DECOMP_FUNC(0033EB60) { decomp::exact::Cleanup_0033EB60(ctx); }
DECOMP_FUNC(0033EB80) { decomp::exact::Cleanup_0033EB80(ctx); }
DECOMP_FUNC(0033EB88) { decomp::exact::Cleanup_0033EB88(ctx); }
DECOMP_FUNC(0033EBA0) { decomp::exact::Cleanup_0033EBA0(ctx); }
DECOMP_FUNC(0033EBA8) { decomp::exact::Cleanup_0033EBA8(ctx); }
DECOMP_FUNC(0033EC28) { decomp::exact::Cleanup_0033EC28(ctx); }
DECOMP_FUNC(0033EC48) { decomp::exact::Cleanup_0033EC48(ctx); }
DECOMP_FUNC(0033EC60) { decomp::exact::Cleanup_0033EC60(ctx); }
DECOMP_FUNC(0033EC80) { decomp::exact::Cleanup_0033EC80(ctx); }
DECOMP_FUNC(0033EC88) { decomp::exact::Cleanup_0033EC88(ctx); }
DECOMP_FUNC(0033ECA0) { decomp::exact::Cleanup_0033ECA0(ctx); }
DECOMP_FUNC(0033ECE0) { decomp::exact::Cleanup_0033ECE0(ctx); }
DECOMP_FUNC(0033ED00) { decomp::exact::Cleanup_0033ED00(ctx); }
DECOMP_FUNC(0033ED60) { decomp::exact::Cleanup_0033ED60(ctx); }
DECOMP_FUNC(0033EDA0) { decomp::exact::Cleanup_0033EDA0(ctx); }
DECOMP_FUNC(0033EDC0) { decomp::exact::Cleanup_0033EDC0(ctx); }
DECOMP_FUNC(003407BA) { decomp::exact::Cleanup_003407BA(ctx); }
DECOMP_FUNC(003431D0) { decomp::exact::Cleanup_003431D0(ctx); }
DECOMP_FUNC(003431D8) { decomp::exact::Cleanup_003431D8(ctx); }
DECOMP_FUNC(00343290) { decomp::exact::Cleanup_00343290(ctx); }
DECOMP_FUNC(00343354) { decomp::exact::Cleanup_00343354(ctx); }
DECOMP_FUNC(003482D9) { decomp::exact::Cleanup_003482D9(ctx); }
DECOMP_FUNC(00349340) { decomp::exact::Cleanup_00349340(ctx); }
DECOMP_FUNC(003493F8) { decomp::exact::Cleanup_003493F8(ctx); }
DECOMP_FUNC(0034E020) { decomp::exact::Cleanup_0034E020(ctx); }
DECOMP_FUNC(0034E140) { decomp::exact::Cleanup_0034E140(ctx); }
DECOMP_FUNC(0034E160) { decomp::exact::Cleanup_0034E160(ctx); }
DECOMP_FUNC(0034E180) { decomp::exact::Cleanup_0034E180(ctx); }
DECOMP_FUNC(0034E188) { decomp::exact::Cleanup_0034E188(ctx); }
DECOMP_FUNC(0034E1A8) { decomp::exact::Cleanup_0034E1A8(ctx); }
DECOMP_FUNC(0034E602) { decomp::exact::Cleanup_0034E602(ctx); }
DECOMP_FUNC(003638A6) { decomp::exact::Cleanup_003638A6(ctx); }
DECOMP_FUNC(00368D7C) { decomp::exact::Cleanup_00368D7C(ctx); }
DECOMP_FUNC(003696E0) { decomp::exact::Cleanup_003696E0(ctx); }
DECOMP_FUNC(00369958) { decomp::exact::Cleanup_00369958(ctx); }
DECOMP_FUNC(003699F0) { decomp::exact::Cleanup_003699F0(ctx); }
DECOMP_FUNC(00369A10) { decomp::exact::Cleanup_00369A10(ctx); }
DECOMP_FUNC(00369A30) { decomp::exact::Cleanup_00369A30(ctx); }
DECOMP_FUNC(00369A70) { decomp::exact::Cleanup_00369A70(ctx); }
DECOMP_FUNC(00369A78) { decomp::exact::Cleanup_00369A78(ctx); }
DECOMP_FUNC(00369A98) { decomp::exact::Cleanup_00369A98(ctx); }
DECOMP_FUNC(00369AB8) { decomp::exact::Cleanup_00369AB8(ctx); }
DECOMP_FUNC(00369AD8) { decomp::exact::Cleanup_00369AD8(ctx); }
DECOMP_FUNC(00369B58) { decomp::exact::Cleanup_00369B58(ctx); }
DECOMP_FUNC(00369B9E) { decomp::exact::Cleanup_00369B9E(ctx); }
DECOMP_FUNC(0036F8E0) { decomp::exact::Cleanup_0036F8E0(ctx); }
DECOMP_FUNC(0036F900) { decomp::exact::Cleanup_0036F900(ctx); }
DECOMP_FUNC(0036F960) { decomp::exact::Cleanup_0036F960(ctx); }
DECOMP_FUNC(0036F968) { decomp::exact::Cleanup_0036F968(ctx); }
DECOMP_FUNC(0036F980) { decomp::exact::Cleanup_0036F980(ctx); }
DECOMP_FUNC(0036F988) { decomp::exact::Cleanup_0036F988(ctx); }
