// script / TUNISIA mission section, agent 1 round 73: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_tunisia_WaitNotify_4B3E40 (004B3E40): the texts novistarget, turret_on_vistarget; calls Scr_EndOnString, ScrWait_NotifyName, ScrField_Default_4D917BA7
void BroLvl_tunisia_WaitNotify_4B3E40(X86Context& c) {
    Push(c, c.esi);  // 004B3E40 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B3E41 mov esi, [esp+0x08]
    Push(c, 0x7FCEC8u);  // 004B3E45 push 0x7FCEC8
    Push(c, c.ecx);  // 004B3E4A push ecx
    c.eax = c.esp;  // 004B3E4B mov eax, esp
    W32(c.eax, c.esi);  // 004B3E4D mov [eax], esi
    CallAt(c, 0x0011D930, 0x004B3E54);  // 004B3E4F call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004B3E54 add esp, 0x08
    Push(c, 0x83A9B4u);  // 004B3E57 push 0x83A9B4
    Push(c, c.ecx);  // 004B3E5C push ecx
    c.eax = c.esp;  // 004B3E5D mov eax, esp
    W32(c.eax, c.esi);  // 004B3E5F mov [eax], esi
    CallAt(c, 0x0011E750, 0x004B3E66);  // 004B3E61 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 004B3E66 add esp, 0x04
    c.eax = c.esp;  // 004B3E69 mov eax, esp
    W32(c.eax, c.esi);  // 004B3E6B mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004B3E72);  // 004B3E6D call 0x0012DAB0
    c.esp = c.esp + 0x4u;  // 004B3E72 add esp, 0x04
    W32(c.eax, 0x1u);  // 004B3E75 mov dword ptr [eax], 0x01
    c.esi = Pop(c);  // 004B3E7B pop esi
    return Ret(c);  // 004B3E7C ret
}

// BroLvl_tunisia_WaitLoop_4B49C0 (004B49C0): a piece of FUN_004b48b0 (+0x110); calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9222CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4B49C0(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B49C0 mov eax, [0x00921D6C]
    c.esp = c.esp - 0x18u;  // 004B49C5 sub esp, 0x18
    if (c.eax != 0) {  // 004B49CA jz 0x004B49D1
        c.eax = c.eax + 0x4u;  // 004B49CC add eax, 0x04
        goto loc_004B49D3;  // 004B49CF jmp 0x004B49D3
    }
    c.eax = 0u;  // 004B49D1 xor eax, eax
loc_004B49D3:
    c.eax = R32(c.eax);  // 004B49D3 mov eax, [eax]
    Push(c, 0x4BEBC305u);  // 004B49D5 push 0x4BEBC305
    Push(c, c.eax);  // 004B49DA push eax
    CallAt(c, R32(0x922188u), 0x004B49E1);  // 004B49DB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004B49E1 add esp, 0x08
loc_004B49E4:
    c.eax = R32(0x921D6Cu);  // 004B49E4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004B49E9 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004B49EF push ecx
    c.edx = c.esp + 0x10u;  // 004B49F0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B49F4 push edx
    CallAt(c, R32(0x922B20u), 0x004B49FB);  // 004B49F5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B49FB mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 004B49FD mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B4A01 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x8u;  // 004B4A04 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004B4A08 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004B4A0C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004B4A0F push ecx
    Push(c, 0x0u);  // 004B4A10 push 0x00
    W32(c.esp + 0x18u, c.eax);  // 004B4A12 mov [esp+0x18], eax
    CallAt(c, R32(0x9222CCu), 0x004B4A1C);  // 004B4A16 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004B4A1C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B4A26);  // 004B4A21 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004B4A26 add esp, 0x14
    goto loc_004B49E4;  // 004B4A29 jmp 0x004B49E4
}

// BroLvl_tunisia_WaitLoop_4B4DF0 (004B4DF0): a piece of FUN_004b4d30 (+0xC0); calls Scr_Wait; the script interface's 0x9221A4; a loop
void BroLvl_tunisia_WaitLoop_4B4DF0(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4DF0 mov eax, [0x00921D6C]
    if (uint32_t(R8(c.eax + 0x904u)) == 0x1u) goto loc_004B4E1D;  // 004B4DFC jz 0x004B4E1D
    c.edi = c.edi;  // 004B4DFE mov edi, edi
loc_004B4E00:
    Push(c, 0x3F800000u);  // 004B4E00 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004B4E0A);  // 004B4E05 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004B4E0A mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x904u)));  // 004B4E0F mov cl, byte ptr [eax+0x904]
    c.esp = c.esp + 0x4u;  // 004B4E15 add esp, 0x04
    if ((c.ecx & 0xFF) != 0x1u) goto loc_004B4E00;  // 004B4E1B jnz 0x004B4E00
loc_004B4E1D:
    c.eax = R32(c.eax + 0x4u);  // 004B4E1D mov eax, [eax+0x04]
    Push(c, 0x4C4F35C1u);  // 004B4E20 push 0x4C4F35C1
    Push(c, c.eax);  // 004B4E25 push eax
    CallAt(c, R32(0x9221A4u), 0x004B4E2C);  // 004B4E26 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B4E2C add esp, 0x08
    return Ret(c);  // 004B4E2F ret
}

// BroLvl_tunisia_WaitLoop_4B5C60 (004B5C60): calls BroScr_SetFlakAutomated, Scr_Wait; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4B5C60(X86Context& c) {
    Push(c, c.esi);  // 004B5C60 push esi
    c.esi = R32(c.esp + 0xCu);  // 004B5C61 mov esi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 004B5C65 push 0x6730AE8
    Push(c, c.esi);  // 004B5C6A push esi
    CallAt(c, R32(0x922188u), 0x004B5C71);  // 004B5C6B call [0x00922188]
    Push(c, 0xB6A4530u);  // 004B5C71 push 0xB6A4530
    Push(c, c.esi);  // 004B5C76 push esi
    CallAt(c, R32(0x922188u), 0x004B5C7D);  // 004B5C77 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 004B5C7D add esp, 0x10
loc_004B5C80:
    Push(c, c.ecx);  // 004B5C80 push ecx
    c.eax = c.esp;  // 004B5C81 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004B5C83 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004B5C86 push ecx
    c.eax = c.esp;  // 004B5C87 mov eax, esp
    W32(c.eax, c.esi);  // 004B5C89 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004B5C90);  // 004B5C8B call 0x0015AAE0
    Push(c, 0x40400000u);  // 004B5C90 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004B5C9A);  // 004B5C95 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004B5C9A add esp, 0x08
    c.eax = c.esp;  // 004B5C9D mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004B5C9F mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004B5CA2 push ecx
    c.eax = c.esp;  // 004B5CA3 mov eax, esp
    W32(c.eax, c.esi);  // 004B5CA5 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004B5CAC);  // 004B5CA7 call 0x0015AAE0
    Push(c, 0x3F000000u);  // 004B5CAC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004B5CB6);  // 004B5CB1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004B5CB6 add esp, 0x0C
    goto loc_004B5C80;  // 004B5CB9 jmp 0x004B5C80
}

// BroLvl_tunisia_WaitLoop_4B767D (004B767D): a piece of FUN_004b7410 (+0x26D); calls Scr_Wait; the script interface's 0x922890, 0x922980, 0x922230, 0x922894; a loop
void BroLvl_tunisia_WaitLoop_4B767D(X86Context& c) {
    c.ecx = c.ecx;  // 004B767D lea ecx, [ecx]
loc_004B7680:
    Push(c, 0x41700000u);  // 004B7680 push 0x41700000
    Push(c, 0x0u);  // 004B7685 push 0x00
    Push(c, c.edi);  // 004B7687 push edi
    CallAt(c, R32(0x922890u), 0x004B768E);  // 004B7688 call [0x00922890]
    Push(c, 0x3F800000u);  // 004B768E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004B7698);  // 004B7693 call 0x0011E4F0
    Push(c, 0x37FF641Au);  // 004B7698 push 0x37FF641A
    Push(c, c.esi);  // 004B769D push esi
    CallAt(c, R32(0x922980u), 0x004B76A4);  // 004B769E call [0x00922980]
    c.esp = c.esp + 0x18u;  // 004B76A4 add esp, 0x18
    if (c.eax == 0x1u) goto loc_004B7680;  // 004B76AA jz 0x004B7680
    Push(c, 0x3F19999Au);  // 004B76AC push 0x3F19999A
    CallAt(c, R32(0x922230u), 0x004B76B7);  // 004B76B1 call [0x00922230]
    FstpF(c, c.esp);  // 004B76B7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B76BF);  // 004B76BA call 0x0011E4F0
    Push(c, 0x41700000u);  // 004B76BF push 0x41700000
    Push(c, c.edi);  // 004B76C4 push edi
    CallAt(c, R32(0x922894u), 0x004B76CB);  // 004B76C5 call [0x00922894]
    c.esp = c.esp + 0xCu;  // 004B76CB add esp, 0x0C
    c.edi = Pop(c);  // 004B76CE pop edi
    c.esi = Pop(c);  // 004B76CF pop esi
    return Ret(c);  // 004B76D0 ret
}

// BroLvl_tunisia_Wait_4BECD0 (004BECD0): calls Scr_Wait; the script interface's 0x922890, 0x922214, 0x922210, 0x922894
void BroLvl_tunisia_Wait_4BECD0(X86Context& c) {
    Push(c, c.esi);  // 004BECD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004BECD1 mov esi, [esp+0x08]
    Push(c, 0x41200000u);  // 004BECD5 push 0x41200000
    Push(c, 0x0u);  // 004BECDA push 0x00
    Push(c, c.esi);  // 004BECDC push esi
    CallAt(c, R32(0x922890u), 0x004BECE3);  // 004BECDD call [0x00922890]
    c.eax = R32(c.esp + 0x18u);  // 004BECE3 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004BECE7 push eax
    CallAt(c, 0x0011E4F0, 0x004BECED);  // 004BECE8 call 0x0011E4F0
    Push(c, c.esi);  // 004BECED push esi
    CallAt(c, R32(0x922214u), 0x004BECF4);  // 004BECEE call [0x00922214]
    c.esp = c.esp + 0x14u;  // 004BECF4 add esp, 0x14
    if (c.eax == 0) goto loc_004BED18;  // 004BECF9 jz 0x004BED18
    Push(c, c.esi);  // 004BECFB push esi
    CallAt(c, R32(0x922210u), 0x004BED02);  // 004BECFC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BED02 add esp, 0x04
    if (c.eax == 0) goto loc_004BED18;  // 004BED07 jz 0x004BED18
    Push(c, 0x40A00000u);  // 004BED09 push 0x40A00000
    Push(c, c.esi);  // 004BED0E push esi
    CallAt(c, R32(0x922894u), 0x004BED15);  // 004BED0F call [0x00922894]
    c.esp = c.esp + 0x8u;  // 004BED15 add esp, 0x08
loc_004BED18:
    c.esi = Pop(c);  // 004BED18 pop esi
    return Ret(c);  // 004BED19 ret
}

// BroLvl_tunisia_RunOn_4C7130 (004C7130): calls Scr_WaitTillOutputEnt_ORAN; the script interface's 0x922214, 0x9223C4
void BroLvl_tunisia_RunOn_4C7130(X86Context& c) {
    Push(c, c.ecx);  // 004C7130 push ecx
    c.edx = R32(c.esp + 0xCu);  // 004C7131 mov edx, [esp+0x0C]
    Push(c, c.esi);  // 004C7135 push esi
    c.ecx = c.esp + 0x4u;  // 004C7136 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004C713A push ecx
    c.eax = 0x6730AE8u;  // 004C713B mov eax, 0x6730AE8
    Push(c, c.eax);  // 004C7140 push eax
    Push(c, c.ecx);  // 004C7141 push ecx
    c.eax = c.esp;  // 004C7142 mov eax, esp
    W32(c.esp + 0x10u, 0x0u);  // 004C7144 mov dword ptr [esp+0x10], 0x00
    W32(c.eax, c.edx);  // 004C714C mov [eax], edx
    CallAt(c, 0x004B1590, 0x004C7153);  // 004C714E call 0x004B1590
    c.esi = R32(c.esp + 0x10u);  // 004C7153 mov esi, [esp+0x10]
    Push(c, c.esi);  // 004C7157 push esi
    CallAt(c, R32(0x922214u), 0x004C715E);  // 004C7158 call [0x00922214]
    c.esp = c.esp + 0x10u;  // 004C715E add esp, 0x10
    if (c.eax == 0) goto loc_004C719D;  // 004C7163 jz 0x004C719D
    c.eax = R32(0x921D6Cu);  // 004C7165 mov eax, [0x00921D6C]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_004C719D;  // 004C7170 jnz 0x004C719D
    c.ecx = R32(c.eax + 0x92Cu);  // 004C7172 mov ecx, [eax+0x92C]
    c.eax = R32(c.eax + 0x908u);  // 004C7178 mov eax, [eax+0x908]
    c.esi = c.eax + c.ecx * 1;  // 004C717E lea esi, [eax+ecx*1]
    CallAt(c, R32(0x9223C4u), 0x004C7187);  // 004C7181 call [0x009223C4]
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_004C719D;  // 004C7189 jle 0x004C719D
    CallAt(c, R32(0x9223C4u), 0x004C7191);  // 004C718B call [0x009223C4]
    c.ecx = R32(0x921D6Cu);  // 004C7191 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x908u, c.eax);  // 004C7197 mov [ecx+0x908], eax
loc_004C719D:
    c.esi = Pop(c);  // 004C719D pop esi
    c.ecx = Pop(c);  // 004C719E pop ecx
    return Ret(c);  // 004C719F ret
}

// BroLvl_tunisia_Event5WaitHere_RunOn_4CDEE0 (004CDEE0): a piece of BroLvl_tunisia_Event5WaitHere (+0x1F0); calls BroLvl_tunisia_FlakDeath, BroLvl_tunisia_Event3TankWait; the script interface's 0x922210
void BroLvl_tunisia_Event5WaitHere_RunOn_4CDEE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921D88u);  // 004CDEE0 mov ecx, [0x00921D88]
    c.eax = R32(c.esp + 0x8u);  // 004CDEE6 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ecx;
    c.ecx = R32(0x921D6Cu);  // 004CDEEC mov ecx, [0x00921D6C]
    if (ua != ub) {  // 004CDEF2 jz 0x004CDEFC
        if (c.eax != R32(c.ecx + 0x6ECu)) goto loc_004CDF40;  // 004CDEFA jnz 0x004CDF40
    }
    c.eax = R32(c.ecx + 0x8F4u);  // 004CDEFC mov eax, [ecx+0x8F4]
    Push(c, c.eax);  // 004CDF02 push eax
    CallAt(c, R32(0x922210u), 0x004CDF09);  // 004CDF03 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CDF09 add esp, 0x04
    if (c.eax != 0) {  // 004CDF0E jz 0x004CDF3B
        Push(c, c.ecx);  // 004CDF10 push ecx
        c.ecx = R32(0x921D6Cu);  // 004CDF11 mov ecx, [0x00921D6C]
        c.edx = R32(c.ecx + 0x8F4u);  // 004CDF17 mov edx, [ecx+0x8F4]
        c.eax = c.esp;  // 004CDF1D mov eax, esp
        W32(c.eax, c.edx);  // 004CDF1F mov [eax], edx
        CallAt(c, 0x004CADD0, 0x004CDF26);  // 004CDF21 call 0x004CADD0
        c.eax = R32(0x921D6Cu);  // 004CDF26 mov eax, [0x00921D6C]
        c.ecx = R32(c.eax + 0x900u);  // 004CDF2B mov ecx, [eax+0x900]
        c.esp = c.esp + 0x4u;  // 004CDF31 add esp, 0x04
        c.ecx = c.ecx + 1u;  // 004CDF34 inc ecx
        W32(c.eax + 0x900u, c.ecx);  // 004CDF35 mov [eax+0x900], ecx
    }
    return Jump(c, 0x004BC0C0);  // 004CDF3B jmp 0x004BC0C0
loc_004CDF40:
    return Ret(c);  // 004CDF40 ret
}

// BroLvl_tunisia_Wait_4D2080 (004D2080): calls Scr_Wait, Scr_AddThreadImport; the script interface's 0x922188, 0x9228C0
void BroLvl_tunisia_Wait_4D2080(X86Context& c) {
    Push(c, c.esi);  // 004D2080 push esi
    c.esi = R32(c.esp + 0x8u);  // 004D2081 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004D2085 push 0x6730AE8
    Push(c, c.esi);  // 004D208A push esi
    CallAt(c, R32(0x922188u), 0x004D2091);  // 004D208B call [0x00922188]
    Push(c, 0x40200000u);  // 004D2091 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x004D209B);  // 004D2096 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004D209B add esp, 0x08
    c.eax = c.esp;  // 004D209E mov eax, esp
    Push(c, 0x4CEFF0u);  // 004D20A0 push 0x4CEFF0
    Push(c, 0x0u);  // 004D20A5 push 0x00
    Push(c, 0x0u);  // 004D20A7 push 0x00
    Push(c, 0x0u);  // 004D20A9 push 0x00
    Push(c, 0x0u);  // 004D20AB push 0x00
    W32(c.eax, c.esi);  // 004D20AD mov [eax], esi
    CallAt(c, 0x0011A910, 0x004D20B4);  // 004D20AF call 0x0011A910
    Push(c, 0x1u);  // 004D20B4 push 0x01
    Push(c, c.esi);  // 004D20B6 push esi
    CallAt(c, R32(0x9228C0u), 0x004D20BD);  // 004D20B7 call [0x009228C0]
    c.esp = c.esp + 0x20u;  // 004D20BD add esp, 0x20
    c.esi = Pop(c);  // 004D20C0 pop esi
    return Ret(c);  // 004D20C1 ret
}

// BroLvl_tunisia_RunOn_4D61B0 (004D61B0): calls BroLvl_tunisia_PathExitSwitch, BroLvl_tunisia_FriendWait, BroLvl_tunisia_TankPathSwitches
void BroLvl_tunisia_RunOn_4D61B0(X86Context& c) {
    Push(c, c.esi);  // 004D61B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004D61B1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004D61B5 push edi
    c.edi = R32(c.esp + 0x10u);  // 004D61B6 mov edi, [esp+0x10]
    Push(c, c.edi);  // 004D61BA push edi
    Push(c, c.ecx);  // 004D61BB push ecx
    c.eax = c.esp;  // 004D61BC mov eax, esp
    W32(c.eax, c.esi);  // 004D61BE mov [eax], esi
    CallAt(c, 0x004C9510, 0x004D61C5);  // 004D61C0 call 0x004C9510
    c.esp = c.esp + 0x4u;  // 004D61C5 add esp, 0x04
    c.eax = c.esp;  // 004D61C8 mov eax, esp
    W32(c.eax, c.esi);  // 004D61CA mov [eax], esi
    CallAt(c, 0x004C6110, 0x004D61D1);  // 004D61CC call 0x004C6110
    c.esp = c.esp + 0x4u;  // 004D61D1 add esp, 0x04
    Push(c, c.edi);  // 004D61D4 push edi
    Push(c, c.ecx);  // 004D61D5 push ecx
    c.eax = c.esp;  // 004D61D6 mov eax, esp
    W32(c.eax, c.esi);  // 004D61D8 mov [eax], esi
    CallAt(c, 0x004D52D0, 0x004D61DF);  // 004D61DA call 0x004D52D0
    c.esp = c.esp + 0x8u;  // 004D61DF add esp, 0x08
    c.edi = Pop(c);  // 004D61E2 pop edi
    c.esi = Pop(c);  // 004D61E3 pop esi
    return Ret(c);  // 004D61E4 ret
}

// BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD (004DBDFD): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop
void BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 004DBDFD lea ecx, [ecx]
loc_004DBE00:
    c.edx = c.esp + 0xCu;  // 004DBE00 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004DBE04 push edx
    Push(c, c.edi);  // 004DBE05 push edi
    Push(c, c.ecx);  // 004DBE06 push ecx
    c.eax = c.esp;  // 004DBE07 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 004DBE09 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 004DBE0D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x004DBE14);  // 004DBE0F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 004DBE14 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 004DBE18 push 0x832B28
    Push(c, c.eax);  // 004DBE1D push eax
    CallAt(c, 0x0011D7C0, 0x004DBE23);  // 004DBE1E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 004DBE23 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_004DBE00;  // 004DBE28 jz 0x004DBE00
    Push(c, 0x6EE43305u);  // 004DBE2A push 0x6EE43305
    Push(c, c.ebx);  // 004DBE2F push ebx
    CallAt(c, R32(0x9221A4u), 0x004DBE36);  // 004DBE30 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004DBE36 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004DBE39 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004DBE3D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DBE4A);  // 004DBE45 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 004DBE4A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004DBE4E pop edi
    c.esi = Pop(c);  // 004DBE4F pop esi
    W32(c.fs_base, c.ecx);  // 004DBE50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DBE57 pop ebx
    c.esp = c.esp + 0x44u;  // 004DBE58 add esp, 0x44
    return Ret(c);  // 004DBE5B ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B3E40) { decomp::BroLvl_tunisia_WaitNotify_4B3E40(ctx); }
DECOMP_FUNC(004B49C0) { decomp::BroLvl_tunisia_WaitLoop_4B49C0(ctx); }
DECOMP_FUNC(004B4DF0) { decomp::BroLvl_tunisia_WaitLoop_4B4DF0(ctx); }
DECOMP_FUNC(004B5C60) { decomp::BroLvl_tunisia_WaitLoop_4B5C60(ctx); }
DECOMP_FUNC(004B767D) { decomp::BroLvl_tunisia_WaitLoop_4B767D(ctx); }
DECOMP_FUNC(004BECD0) { decomp::BroLvl_tunisia_Wait_4BECD0(ctx); }
DECOMP_FUNC(004C7130) { decomp::BroLvl_tunisia_RunOn_4C7130(ctx); }
DECOMP_FUNC(004CDEE0) { decomp::BroLvl_tunisia_Event5WaitHere_RunOn_4CDEE0(ctx); }
DECOMP_FUNC(004D2080) { decomp::BroLvl_tunisia_Wait_4D2080(ctx); }
DECOMP_FUNC(004D61B0) { decomp::BroLvl_tunisia_RunOn_4D61B0(ctx); }
DECOMP_FUNC(004DBDFD) { decomp::BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD(ctx); }
