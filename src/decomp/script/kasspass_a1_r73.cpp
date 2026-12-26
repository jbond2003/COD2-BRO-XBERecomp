// script / KASSPASS mission section, agent 1 round 73: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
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

// BroLvl_kasserine_pass_WaitTill_4EBF10 (004EBF10): calls Scr_WaitTill, ScrField_Default_4D917BA7; the script interface's 0x922188
void BroLvl_kasserine_pass_WaitTill_4EBF10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 004EBF10 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EBF11 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004EBF15 push 0x6730AE8
    Push(c, c.esi);  // 004EBF1A push esi
    CallAt(c, R32(0x922188u), 0x004EBF21);  // 004EBF1B call [0x00922188]
    Push(c, 0x2F9D0580u);  // 004EBF21 push 0x2F9D0580
    Push(c, c.esi);  // 004EBF26 push esi
    CallAt(c, R32(0x922188u), 0x004EBF2D);  // 004EBF27 call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 004EBF2D mov al, byte ptr [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 004EBF31 add esp, 0x10
    ua = (c.eax & 0xFF);
    c.eax = 0x36CA8C2Cu;  // 004EBF36 mov eax, 0x36CA8C2C
    if (ua == 0) {  // 004EBF3B jnz 0x004EBF42
        c.eax = 0x3D70A110u;  // 004EBF3D mov eax, 0x3D70A110
    }
    Push(c, c.eax);  // 004EBF42 push eax
    Push(c, c.ecx);  // 004EBF43 push ecx
    c.eax = c.esp;  // 004EBF44 mov eax, esp
    W32(c.eax, c.esi);  // 004EBF46 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EBF4D);  // 004EBF48 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004EBF4D add esp, 0x08
    Push(c, c.ecx);  // 004EBF50 push ecx
    c.eax = c.esp;  // 004EBF51 mov eax, esp
    W32(c.eax, c.esi);  // 004EBF53 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004EBF5A);  // 004EBF55 call 0x0012DAB0
    c.esp = c.esp + 0x4u;  // 004EBF5A add esp, 0x04
    W32(c.eax, 0x1u);  // 004EBF5D mov dword ptr [eax], 0x01
    c.esi = Pop(c);  // 004EBF63 pop esi
    return Ret(c);  // 004EBF64 ret
}

// BroLvl_kasserine_pass_WaitTill_4EDCC0 (004EDCC0): a piece of FUN_004edc60 (+0x60); calls Scr_WaitTill; the script interface's 0x922E0C, 0x92255C
void BroLvl_kasserine_pass_WaitTill_4EDCC0(X86Context& c) {
    c.eax = R32(0x921DD0u);  // 004EDCC0 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 004EDCC5 push 0x01
    Push(c, c.eax);  // 004EDCC7 push eax
    CallAt(c, R32(0x922E0Cu), 0x004EDCCE);  // 004EDCC8 call [0x00922E0C]
    c.ecx = R32(0x921DD0u);  // 004EDCCE mov ecx, [0x00921DD0]
    Push(c, 0x0u);  // 004EDCD4 push 0x00
    Push(c, c.ecx);  // 004EDCD6 push ecx
    CallAt(c, R32(0x92255Cu), 0x004EDCDD);  // 004EDCD7 call [0x0092255C]
    c.eax = R32(0x921DBCu);  // 004EDCDD mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 004EDCE2 add esp, 0x10
    if (c.eax != 0) {  // 004EDCE7 jz 0x004EDCEE
        c.ecx = c.eax + 0x4u;  // 004EDCE9 lea ecx, [eax+0x04]
        goto loc_004EDCF0;  // 004EDCEC jmp 0x004EDCF0
    }
    c.ecx = 0u;  // 004EDCEE xor ecx, ecx
loc_004EDCF0:
    c.edx = R32(c.ecx);  // 004EDCF0 mov edx, [ecx]
    c.eax = 0xD06E3679u;  // 004EDCF2 mov eax, 0xD06E3679
    Push(c, c.eax);  // 004EDCF7 push eax
    Push(c, c.ecx);  // 004EDCF8 push ecx
    c.eax = c.esp;  // 004EDCF9 mov eax, esp
    W32(c.eax, c.edx);  // 004EDCFB mov [eax], edx
    CallAt(c, 0x0011E570, 0x004EDD02);  // 004EDCFD call 0x0011E570
    c.eax = R32(0x921DD0u);  // 004EDD02 mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004EDD07 push 0x00
    Push(c, c.eax);  // 004EDD09 push eax
    CallAt(c, R32(0x922E0Cu), 0x004EDD10);  // 004EDD0A call [0x00922E0C]
    c.ecx = R32(0x921DD0u);  // 004EDD10 mov ecx, [0x00921DD0]
    Push(c, 0x1u);  // 004EDD16 push 0x01
    Push(c, c.ecx);  // 004EDD18 push ecx
    CallAt(c, R32(0x92255Cu), 0x004EDD1F);  // 004EDD19 call [0x0092255C]
    c.esp = c.esp + 0x18u;  // 004EDD1F add esp, 0x18
    return Ret(c);  // 004EDD22 ret
}

// BroLvl_kasserine_pass_WaitLoop_4EDE40 (004EDE40): calls Scr_Wait; the script interface's 0x922188, 0x922D14; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitLoop_4EDE40(X86Context& c) {
    Push(c, c.esi);  // 004EDE40 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDE41 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004EDE45 push 0x6730AE8
    Push(c, c.esi);  // 004EDE4A push esi
    CallAt(c, R32(0x922188u), 0x004EDE51);  // 004EDE4B call [0x00922188]
    Push(c, 0x8B10F692u);  // 004EDE51 push 0x8B10F692
    Push(c, c.esi);  // 004EDE56 push esi
    CallAt(c, R32(0x922188u), 0x004EDE5D);  // 004EDE57 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 004EDE5D add esp, 0x10
loc_004EDE60:
    Push(c, 0x1u);  // 004EDE60 push 0x01
    Push(c, c.esi);  // 004EDE62 push esi
    CallAt(c, R32(0x922D14u), 0x004EDE69);  // 004EDE63 call [0x00922D14]
    Push(c, 0x3DCCCCCDu);  // 004EDE69 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004EDE73);  // 004EDE6E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004EDE73 add esp, 0x0C
    goto loc_004EDE60;  // 004EDE76 jmp 0x004EDE60
}

// BroLvl_kasserine_pass__WarnMissionFail_Wait_4EE2E0 (004EE2E0): the texts kasserine_pass::WarnMissionFail; calls Scr_HashName, Scr_Wait; the script interface's 0x9221C0, 0x922364, 0x9221BC
void BroLvl_kasserine_pass__WarnMissionFail_Wait_4EE2E0(X86Context& c) {
    Push(c, c.ecx);  // 004EE2E0 push ecx
    Push(c, c.esi);  // 004EE2E1 push esi
    c.eax = c.esp + 0x4u;  // 004EE2E2 lea eax, [esp+0x04]
    Push(c, 0x7FFC44u);  // 004EE2E6 push 0x7FFC44
    Push(c, c.eax);  // 004EE2EB push eax
    CallAt(c, 0x0011D890, 0x004EE2F1);  // 004EE2EC call 0x0011D890
    c.eax = R32(c.eax);  // 004EE2F1 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 004EE2F3 mov esi, [esp+0x14]
    Push(c, c.eax);  // 004EE2F7 push eax
    Push(c, 0xE2A210CFu);  // 004EE2F8 push 0xE2A210CF
    Push(c, c.esi);  // 004EE2FD push esi
    CallAt(c, R32(0x9221C0u), 0x004EE304);  // 004EE2FE call [0x009221C0]
    Push(c, 0x4BCBF269u);  // 004EE304 push 0x4BCBF269
    CallAt(c, R32(0x922364u), 0x004EE30F);  // 004EE309 call [0x00922364]
    Push(c, 0x40E00000u);  // 004EE30F push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x004EE319);  // 004EE314 call 0x0011E4F0
    c.ecx = c.esp + 0x20u;  // 004EE319 lea ecx, [esp+0x20]
    Push(c, 0x7FFC44u);  // 004EE31D push 0x7FFC44
    Push(c, c.ecx);  // 004EE322 push ecx
    CallAt(c, 0x0011D890, 0x004EE328);  // 004EE323 call 0x0011D890
    c.eax = R32(c.eax);  // 004EE328 mov eax, [eax]
    Push(c, c.eax);  // 004EE32A push eax
    Push(c, 0xE2A210CFu);  // 004EE32B push 0xE2A210CF
    Push(c, c.esi);  // 004EE330 push esi
    CallAt(c, R32(0x9221BCu), 0x004EE337);  // 004EE331 call [0x009221BC]
    c.esp = c.esp + 0x30u;  // 004EE337 add esp, 0x30
    c.esi = Pop(c);  // 004EE33A pop esi
    c.ecx = Pop(c);  // 004EE33B pop ecx
    return Ret(c);  // 004EE33C ret
}

// BroLvl_kasserine_pass_Wait_4F0210 (004F0210): a piece of FUN_004f00b0 (+0x160); calls Scr_Wait; the script interface's 0x922188, 0x9221A4
void BroLvl_kasserine_pass_Wait_4F0210(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F0210 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F0217 jz 0x004F021E
        c.eax = c.eax + 0x4u;  // 004F0219 add eax, 0x04
        goto loc_004F0220;  // 004F021C jmp 0x004F0220
    }
    c.eax = 0u;  // 004F021E xor eax, eax
loc_004F0220:
    c.eax = R32(c.eax);  // 004F0220 mov eax, [eax]
    Push(c, 0x16F32A11u);  // 004F0222 push 0x16F32A11
    Push(c, c.eax);  // 004F0227 push eax
    CallAt(c, R32(0x922188u), 0x004F022E);  // 004F0228 call [0x00922188]
    Push(c, 0x41A00000u);  // 004F022E push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x004F0238);  // 004F0233 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F0238 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004F023D add esp, 0x0C
    if (c.eax != 0) {  // 004F0242 jz 0x004F0259
        c.eax = c.eax + 0x4u;  // 004F0244 add eax, 0x04
        c.eax = R32(c.eax);  // 004F0247 mov eax, [eax]
        Push(c, 0x16F32A11u);  // 004F0249 push 0x16F32A11
        Push(c, c.eax);  // 004F024E push eax
        CallAt(c, R32(0x9221A4u), 0x004F0255);  // 004F024F call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004F0255 add esp, 0x08
        return Ret(c);  // 004F0258 ret
    }
    c.eax = 0u;  // 004F0259 xor eax, eax
    c.eax = R32(c.eax);  // 004F025B mov eax, [eax]
    Push(c, 0x16F32A11u);  // 004F025D push 0x16F32A11
    Push(c, c.eax);  // 004F0262 push eax
    CallAt(c, R32(0x9221A4u), 0x004F0269);  // 004F0263 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F0269 add esp, 0x08
    return Ret(c);  // 004F026C ret
}

// BroLvl_kasserine_pass_WaitTill_4F07E0 (004F07E0): calls Scr_WaitTill; the script interface's 0x922188, 0x922D0C, 0x922D24
void BroLvl_kasserine_pass_WaitTill_4F07E0(X86Context& c) {
    Push(c, c.esi);  // 004F07E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F07E1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 004F07E5 push 0x6730AE8
    Push(c, c.esi);  // 004F07EA push esi
    CallAt(c, R32(0x922188u), 0x004F07F1);  // 004F07EB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F07F1 add esp, 0x08
    c.eax = 0x32304Cu;  // 004F07F4 mov eax, 0x32304C
    Push(c, c.eax);  // 004F07F9 push eax
    Push(c, c.ecx);  // 004F07FA push ecx
    c.eax = c.esp;  // 004F07FB mov eax, esp
    W32(c.eax, c.esi);  // 004F07FD mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0804);  // 004F07FF call 0x0011E570
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 004F0804 cvtsi2ss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004F080A add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 004F080D movss [esp], xmm0
    Push(c, c.esi);  // 004F0812 push esi
    CallAt(c, R32(0x922D0Cu), 0x004F0819);  // 004F0813 call [0x00922D0C]
    c.eax = R32(c.esp + 0x18u);  // 004F0819 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004F081D push eax
    Push(c, c.esi);  // 004F081E push esi
    CallAt(c, R32(0x922D24u), 0x004F0825);  // 004F081F call [0x00922D24]
    c.esp = c.esp + 0x10u;  // 004F0825 add esp, 0x10
    c.esi = Pop(c);  // 004F0828 pop esi
    return Ret(c);  // 004F0829 ret
}

// BroLvl_kasserine_pass_WaitLoop_4F1248 (004F1248): a piece of FUN_004f1160 (+0xE8); calls Scr_Wait; the script interface's 0x922230, 0x922238, 0x922794; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitLoop_4F1248(X86Context& c) {
    c.esp = c.esp;  // 004F1248 lea esp, [esp]
loc_004F1250:
    Push(c, 0x3F000000u);  // 004F1250 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004F125B);  // 004F1255 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F125B fadd [0x0083EB24]
    FstpF(c, c.esp);  // 004F1261 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F1269);  // 004F1264 call 0x0011E4F0
    Push(c, 0x43800000u);  // 004F1269 push 0x43800000
    Push(c, 0xC3800000u);  // 004F126E push 0xC3800000
    CallAt(c, R32(0x922238u), 0x004F1279);  // 004F1273 call [0x00922238]
    Push(c, 0x43800000u);  // 004F1279 push 0x43800000
    FstpF(c, c.esp + 0x3Cu);  // 004F127E fstp [esp+0x3C]
    Push(c, 0xC3800000u);  // 004F1282 push 0xC3800000
    CallAt(c, R32(0x922238u), 0x004F128D);  // 004F1287 call [0x00922238]
    x87_push(c, double(F(c.esp + 0x40u)));  // 004F128D fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F1291 fadd [esp+0x28]
    Push(c, 0x0u);  // 004F1295 push 0x00
    Push(c, 0x0u);  // 004F1297 push 0x00
    Push(c, 0x3E800000u);  // 004F1299 push 0x3E800000
    FstpF(c, c.esp + 0x40u);  // 004F129E fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 004F12A2 mov ecx, [esp+0x40]
    c.eax = c.esp + 0x28u;  // 004F12A6 lea eax, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F12AA fadd [esp+0x38]
    Push(c, c.eax);  // 004F12AE push eax
    Push(c, c.esi);  // 004F12AF push esi
    FstpF(c, c.esp + 0x4Cu);  // 004F12B0 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 004F12B4 mov edx, [esp+0x4C]
    W32(c.esp + 0x30u, c.ecx);  // 004F12B8 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004F12BC mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.edi);  // 004F12C0 mov [esp+0x38], edi
    CallAt(c, R32(0x922794u), 0x004F12CA);  // 004F12C4 call [0x00922794]
    c.esp = c.esp + 0x28u;  // 004F12CA add esp, 0x28
    goto loc_004F1250;  // 004F12CD jmp 0x004F1250
}

// BroLvl_kasserine_pass_WaitTill_4F2190 (004F2190): a piece of FUN_004f20c0 (+0xD0); calls Scr_WaitTill; the script interface's 0x922188, 0x9221A4; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_WaitTill_4F2190(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F2190 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F2197 jz 0x004F219E
        c.eax = c.eax + 0x4u;  // 004F2199 add eax, 0x04
        goto loc_004F21A0;  // 004F219C jmp 0x004F21A0
    }
    c.eax = 0u;  // 004F219E xor eax, eax
loc_004F21A0:
    c.eax = R32(c.eax);  // 004F21A0 mov eax, [eax]
    Push(c, 0x9B55953Au);  // 004F21A2 push 0x9B55953A
    Push(c, c.eax);  // 004F21A7 push eax
    CallAt(c, R32(0x922188u), 0x004F21AE);  // 004F21A8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004F21AE add esp, 0x08
    c.eax = 0x6730AE8u;  // 004F21B1 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F21B6 push eax
    Push(c, c.ecx);  // 004F21B7 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 004F21B8 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 004F21BC mov eax, esp
    W32(c.eax, c.ecx);  // 004F21BE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F21C5);  // 004F21C0 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F21C5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F21CA add esp, 0x08
    if (c.eax != 0) {  // 004F21CF jz 0x004F21D6
        c.eax = c.eax + 0x4u;  // 004F21D1 add eax, 0x04
        goto loc_004F21D8;  // 004F21D4 jmp 0x004F21D8
    }
    c.eax = 0u;  // 004F21D6 xor eax, eax
loc_004F21D8:
    c.edx = R32(c.eax);  // 004F21D8 mov edx, [eax]
    W32(c.esp + 0x8u, 0x72F5FEECu);  // 004F21DA mov dword ptr [esp+0x08], 0x72F5FEEC
    W32(c.esp + 0x4u, c.edx);  // 004F21E2 mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 004F21E6 jmp [0x009221A4]
}

// BroLvl_kasserine_pass_Wait_4F6BB0 (004F6BB0): a piece of FUN_004f6880 (+0x330); the texts KPA_ADDL24_DEN_LookoutHes; calls Scr_Wait, ScriptString_FromText, BroLvl_kasserine_pass_PlayDialogWithNotify
void BroLvl_kasserine_pass_Wait_4F6BB0(X86Context& c) {
    Push(c, c.ecx);  // 004F6BB0 push ecx
    Push(c, 0x3F000000u);  // 004F6BB1 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F6BBB);  // 004F6BB6 call 0x0011E4F0
    W32(c.esp + 0x4u, c.esp);  // 004F6BBB mov [esp+0x04], esp
    c.eax = c.esp;  // 004F6BBF mov eax, esp
    Push(c, c.ecx);  // 004F6BC1 push ecx
    c.ecx = c.esp;  // 004F6BC2 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F6BC4 mov [esp+0x08], esp
    Push(c, 0x8005B8u);  // 004F6BC8 push 0x8005B8
    W8(c.eax, uint8_t(0x0u));  // 004F6BCD mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004F6BD5);  // 004F6BD0 call 0x0011EB50
    Push(c, c.ecx);  // 004F6BD5 push ecx
    c.ecx = R32(0x921DBCu);  // 004F6BD6 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 004F6BDC mov edx, [ecx+0x974]
    c.eax = c.esp;  // 004F6BE2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F6BE4 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F6BE8 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F6BEF);  // 004F6BEA call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F6BEF add esp, 0x10
    return Ret(c);  // 004F6BF2 ret
}

// BroLvl_kasserine_pass_WaitOnObject_4FB4F0 (004FB4F0): calls DynArray_ReserveString_PROLOGUE, Scr_WaitOnObject; the script interface's 0x922494, 0x9224A4
void BroLvl_kasserine_pass_WaitOnObject_4FB4F0(X86Context& c) {
    Push(c, c.esi);  // 004FB4F0 push esi
    c.esi = R32(0x921DBCu);  // 004FB4F1 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 004FB4F7 mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 004FB4FD add esi, 0x9A8
    Push(c, c.edi);  // 004FB503 push edi
    c.edi = R32(c.esp + 0xCu);  // 004FB504 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 004FB50A jb 0x004FB51B
        c.ecx = c.edi + 0x4u;  // 004FB50C lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 004FB50F push ecx
        c.edx = c.edi + 0x1u;  // 004FB510 lea edx, [edi+0x01]
        Push(c, c.edx);  // 004FB513 push edx
        c.ecx = c.esi;  // 004FB514 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x004FB51B);  // 004FB516 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 004FB51B mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 004FB51D lea eax, [eax+edi*4]
    Push(c, c.eax);  // 004FB520 push eax
    CallAt(c, R32(0x922494u), 0x004FB527);  // 004FB521 call [0x00922494]
    c.esi = c.eax;  // 004FB527 mov esi, eax
    Push(c, 0x0u);  // 004FB529 push 0x00
    Push(c, c.esi);  // 004FB52B push esi
    CallAt(c, R32(0x9224A4u), 0x004FB532);  // 004FB52C call [0x009224A4]
    Push(c, c.esi);  // 004FB532 push esi
    CallAt(c, 0x0011E780, 0x004FB538);  // 004FB533 call 0x0011E780
    c.ecx = R32(0x921DBCu);  // 004FB538 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 004FB53E add esp, 0x10
    c.edi = Pop(c);  // 004FB541 pop edi
    W32(c.ecx + 0x844u, c.esi);  // 004FB542 mov [ecx+0x844], esi
    c.esi = Pop(c);  // 004FB548 pop esi
    return Ret(c);  // 004FB549 ret
}

// BroLvl_kasserine_pass_RunOn_4FBB80 (004FBB80): calls ScriptString_Copy, BroLvl_kasserine_pass_PlayDialogWithNotify, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_RunOn_4FBB80(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 004FBB80 push 0xFFFFFFFF
    Push(c, 0x346B14u);  // 004FBB82 push 0x346B14
    c.eax = R32(c.fs_base);  // 004FBB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FBB8D push eax
    W32(c.fs_base, c.esp);  // 004FBB8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FBB95 push ecx
    Push(c, c.ecx);  // 004FBB96 push ecx
    c.eax = c.esp;  // 004FBB97 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 004FBB99 mov [esp+0x04], esp
    Push(c, c.ecx);  // 004FBB9D push ecx
    W8(c.eax, uint8_t(0x1u));  // 004FBB9E mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x20u;  // 004FBBA1 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 004FBBA5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004FBBA7 mov [esp+0x08], esp
    Push(c, c.eax);  // 004FBBAB push eax
    W32(c.esp + 0x18u, 0x0u);  // 004FBBAC mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x004FBBB9);  // 004FBBB4 call 0x0011D5E0
    Push(c, c.ecx);  // 004FBBB9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004FBBBA mov ecx, [esp+0x20]
    c.eax = c.esp;  // 004FBBBE mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004FBBC0 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004FBBC4 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004FBBCB);  // 004FBBC6 call 0x004F4900
    c.esp = c.esp + 0xCu;  // 004FBBCB add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004FBBCE lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004FBBD2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FBBDF);  // 004FBBDA call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004FBBDF mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004FBBE3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004FBBEA add esp, 0x10
    return Ret(c);  // 004FBBED ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_kasserine_pass_RunOn_4FF5C0 (004FF5C0): the texts tag_driver; calls ScriptString_FromText, FUN_004ff420
void BroLvl_kasserine_pass_RunOn_4FF5C0(X86Context& c) {
    Push(c, c.ecx);  // 004FF5C0 push ecx
    Push(c, c.ecx);  // 004FF5C1 push ecx
    c.ecx = c.esp;  // 004FF5C2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004FF5C4 mov [esp+0x04], esp
    Push(c, 0x7F5C28u);  // 004FF5C8 push 0x7F5C28
    CallAt(c, 0x0011EB50, 0x004FF5D2);  // 004FF5CD call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 004FF5D2 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 004FF5D6 push eax
    Push(c, c.ecx);  // 004FF5D7 push ecx
    c.ecx = R32(0x921DBCu);  // 004FF5D8 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 004FF5DE mov edx, [ecx+0x880]
    c.eax = c.esp;  // 004FF5E4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FF5E6 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004FF5EA mov [eax], edx
    CallAt(c, 0x004FF420, 0x004FF5F1);  // 004FF5EC call 0x004FF420
    c.esp = c.esp + 0x10u;  // 004FF5F1 add esp, 0x10
    return Ret(c);  // 004FF5F4 ret
}

// BroLvl_kasserine_pass_Wait_500000 (00500000): calls Scr_Wait; the script interface's 0x922230; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_Wait_500000(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00500000 push 0xFFFFFFFF
    Push(c, 0x3470D0u);  // 00500002 push 0x3470D0
    c.eax = R32(c.fs_base);  // 00500007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050000D push eax
    W32(c.fs_base, c.esp);  // 0050000E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00500015 sub esp, 0x64
    Push(c, c.esi);  // 00500018 push esi
    Push(c, c.edi);  // 00500019 push edi
    Push(c, 0x3F800000u);  // 0050001A push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00500025);  // 0050001F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00500025 fadd [0x0083EB24]
    FstpF(c, c.esp);  // 0050002B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00500033);  // 0050002E call 0x0011E4F0
    c.eax = R32(0x922EC0u);  // 00500033 mov eax, [0x00922EC0]
    c.edx = R32(c.esp + 0x84u);  // 00500038 mov edx, [esp+0x84]
    c.esp = c.esp + 0x4u;  // 0050003F add esp, 0x04
    return Jump(c, 0x00500042);  // 0050003F runs on into 00500042
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_kasserine_pass_SniperKillPlayer_RunOnLoop_502EE0 (00502EE0): a piece of BroLvl_kasserine_pass_SniperKillPlayer (+0x160); calls Scr_WaitTillOutputEnt_KASSPASS; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_pass_SniperKillPlayer_RunOnLoop_502EE0(X86Context& c) {
    Push(c, c.ecx);  // 00502EE0 push ecx
    Push(c, c.esi);  // 00502EE1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00502EE2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00502EE6 push edi
    Push(c, 0x6730AE8u);  // 00502EE7 push 0x6730AE8
    Push(c, c.esi);  // 00502EEC push esi
    CallAt(c, R32(0x922188u), 0x00502EF3);  // 00502EED call [0x00922188]
    LoadSS(c, 0, R32(0x922EACu));  // 00502EF3 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 00502EFB add esp, 0x08
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00502EFE movss [esp+0x10], xmm0
    c.edi = 0xCE270885u;  // 00502F04 mov edi, 0xCE270885
    c.esp = c.esp;  // 00502F09 lea esp, [esp]
loc_00502F10:
    c.eax = c.esp + 0x10u;  // 00502F10 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00502F14 push eax
    Push(c, c.edi);  // 00502F15 push edi
    Push(c, c.ecx);  // 00502F16 push ecx
    c.eax = c.esp;  // 00502F17 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00502F19 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00502F1D mov [eax], esi
    CallAt(c, 0x0052D8C0, 0x00502F24);  // 00502F1F call 0x0052D8C0
    c.esp = c.esp + 0xCu;  // 00502F24 add esp, 0x0C
    goto loc_00502F10;  // 00502F27 jmp 0x00502F10
}

// BroLvl_kasserine_pass_Wait_503560 (00503560): the texts KPA_E06L05_HAS_WeHaveToDo, KPA_E06L06_DEN_GrabThatSp; calls ScriptString_FromText, FUN_004fbb80, Scr_Wait
void BroLvl_kasserine_pass_Wait_503560(X86Context& c) {
    Push(c, c.ecx);  // 00503560 push ecx
    Push(c, c.ecx);  // 00503561 push ecx
    c.ecx = c.esp;  // 00503562 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00503564 mov [esp+0x04], esp
    Push(c, 0x800EE0u);  // 00503568 push 0x800EE0
    CallAt(c, 0x0011EB50, 0x00503572);  // 0050356D call 0x0011EB50
    Push(c, c.ecx);  // 00503572 push ecx
    c.ecx = R32(0x921DBCu);  // 00503573 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 00503579 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0050357F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00503581 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 00503585 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x0050358C);  // 00503587 call 0x004FBB80
    Push(c, 0x3F000000u);  // 0050358C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00503596);  // 00503591 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00503596 add esp, 0x08
    c.ecx = c.esp;  // 00503599 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0050359B mov [esp+0x04], esp
    Push(c, 0x800EC4u);  // 0050359F push 0x800EC4
    CallAt(c, 0x0011EB50, 0x005035A9);  // 005035A4 call 0x0011EB50
    Push(c, c.ecx);  // 005035A9 push ecx
    c.ecx = R32(0x921DBCu);  // 005035AA mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 005035B0 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 005035B6 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005035B8 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 005035BC mov [eax], edx
    CallAt(c, 0x004FBB80, 0x005035C3);  // 005035BE call 0x004FBB80
    c.esp = c.esp + 0xCu;  // 005035C3 add esp, 0x0C
    return Ret(c);  // 005035C6 ret
}

// BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_507770 (00507770): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x700); calls FUN_004f95e0
void BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_507770(X86Context& c) {
    Push(c, c.ecx);  // 00507770 push ecx
    c.edx = R32(c.esp + 0xCu);  // 00507771 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 00507775 push ecx
    c.eax = c.esp;  // 00507776 mov eax, esp
    W32(c.eax, 0x1u);  // 00507778 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 0050777E push ecx
    c.eax = c.esp;  // 0050777F mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00507781 mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 00507784 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0050778C movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 00507792 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00507796 push eax
    Push(c, c.ecx);  // 00507797 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00507798 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0050779C mov eax, esp
    Push(c, c.ecx);  // 0050779E push ecx
    W8(c.eax, uint8_t(0x0u));  // 0050779F mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 005077A2 push ecx
    c.eax = c.esp;  // 005077A3 mov eax, esp
    Push(c, c.ecx);  // 005077A5 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005077A6 mov ecx, [esp+0x24]
    W32(c.eax, c.edx);  // 005077AA mov [eax], edx
    c.eax = c.esp;  // 005077AC mov eax, esp
    W32(c.eax, c.ecx);  // 005077AE mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x005077B5);  // 005077B0 call 0x004F95E0
    c.esp = c.esp + 0x20u;  // 005077B5 add esp, 0x20
    return Ret(c);  // 005077B8 ret
}

// BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_5077C0 (005077C0): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x750); calls FUN_004f95e0
void BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_5077C0(X86Context& c) {
    Push(c, c.ecx);  // 005077C0 push ecx
    c.edx = R32(c.esp + 0x10u);  // 005077C1 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 005077C5 push ecx
    c.eax = c.esp;  // 005077C6 mov eax, esp
    W32(c.eax, 0x1u);  // 005077C8 mov dword ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EACu));  // 005077CE movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(c.esp + 0x20u);  // 005077D6 mov eax, [esp+0x20]
    Push(c, c.eax);  // 005077DA push eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005077DB movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 005077E1 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 005077E5 push ecx
    Push(c, c.ecx);  // 005077E6 push ecx
    c.eax = c.esp;  // 005077E7 mov eax, esp
    Push(c, c.edx);  // 005077E9 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 005077EA mov edx, [esp+0x1C]
    W8(c.eax, uint8_t(0x0u));  // 005077EE mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 005077F1 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005077F2 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 005077F6 mov eax, esp
    W32(c.eax, c.ecx);  // 005077F8 mov [eax], ecx
    Push(c, c.ecx);  // 005077FA push ecx
    c.eax = c.esp;  // 005077FB mov eax, esp
    W32(c.eax, c.edx);  // 005077FD mov [eax], edx
    CallAt(c, 0x004F95E0, 0x00507804);  // 005077FF call 0x004F95E0
    c.esp = c.esp + 0x20u;  // 00507804 add esp, 0x20
    return Ret(c);  // 00507807 ret
}

// BroLvl_kasserine_pass_Wait_50D8E0 (0050D8E0): the texts death; calls Scr_EndOnString, Scr_Wait, Scr_AddThreadImport; the script interface's 0x922230
void BroLvl_kasserine_pass_Wait_50D8E0(X86Context& c) {
    Push(c, c.esi);  // 0050D8E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0050D8E1 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 0050D8E5 push 0x831F60
    Push(c, c.ecx);  // 0050D8EA push ecx
    c.eax = c.esp;  // 0050D8EB mov eax, esp
    W32(c.eax, c.esi);  // 0050D8ED mov [eax], esi
    CallAt(c, 0x0011D930, 0x0050D8F4);  // 0050D8EF call 0x0011D930
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 0050D8F4 cvtsi2ss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0050D8FA add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 0050D8FD movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0050D907);  // 0050D902 call 0x0011E4F0
    Push(c, 0x40000000u);  // 0050D907 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0050D912);  // 0050D90C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0050D912 fadd [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 0050D918 add esp, 0x04
    FstpF(c, c.esp);  // 0050D91B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0050D923);  // 0050D91E call 0x0011E4F0
    c.eax = c.esp;  // 0050D923 mov eax, esp
    Push(c, 0x509920u);  // 0050D925 push 0x509920
    Push(c, 0x0u);  // 0050D92A push 0x00
    Push(c, 0x0u);  // 0050D92C push 0x00
    Push(c, 0x0u);  // 0050D92E push 0x00
    Push(c, 0x0u);  // 0050D930 push 0x00
    W32(c.eax, c.esi);  // 0050D932 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0050D939);  // 0050D934 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050D939 add esp, 0x18
    c.esi = Pop(c);  // 0050D93C pop esi
    return Ret(c);  // 0050D93D ret
}

// BroLvl_kasserine_pass_RunOn_5158C0 (005158C0): calls ScriptString_Copy, FUN_00513e30, ScriptString_Release; an SEH frame
void BroLvl_kasserine_pass_RunOn_5158C0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 005158C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005158C6 push 0xFFFFFFFF
    Push(c, 0x3482FEu);  // 005158C8 push 0x3482FE
    Push(c, c.eax);  // 005158CD push eax
    W32(c.fs_base, c.esp);  // 005158CE mov fs:[0x00000000], esp
    c.eax = 0xD786B4Cu;  // 005158D5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005158DA push eax
    c.eax = R32(c.esp + 0x1Cu);  // 005158DB mov eax, [esp+0x1C]
    Push(c, c.eax);  // 005158DF push eax
    Push(c, c.ecx);  // 005158E0 push ecx
    c.edx = c.esp + 0x20u;  // 005158E1 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 005158E5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005158E7 mov [esp+0x24], esp
    Push(c, c.edx);  // 005158EB push edx
    W32(c.esp + 0x18u, 0x0u);  // 005158EC mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x005158F9);  // 005158F4 call 0x0011D5E0
    Push(c, c.ecx);  // 005158F9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005158FA mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005158FE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00515900 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00515904 mov [eax], ecx
    CallAt(c, 0x00513E30, 0x0051590B);  // 00515906 call 0x00513E30
    c.esp = c.esp + 0x10u;  // 0051590B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0051590E lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00515912 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051591F);  // 0051591A call 0x0011D640
    c.ecx = R32(c.esp);  // 0051591F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00515922 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00515929 add esp, 0x0C
    return Ret(c);  // 0051592C ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_kasserine_pass_SpringfieldPickup_Wait_5297E0 (005297E0): a piece of BroLvl_kasserine_pass_SpringfieldPickup (+0x5F0); calls Scr_Wait, Scr_AddThreadImport
void BroLvl_kasserine_pass_SpringfieldPickup_Wait_5297E0(X86Context& c) {
    Push(c, 0x40400000u);  // 005297E0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005297EA);  // 005297E5 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 005297EA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 005297EF add esp, 0x04
    if (c.eax != 0) {  // 005297F4 jz 0x005297FB
        c.eax = c.eax + 0x4u;  // 005297F6 add eax, 0x04
        goto loc_005297FD;  // 005297F9 jmp 0x005297FD
    }
    c.eax = 0u;  // 005297FB xor eax, eax
loc_005297FD:
    c.eax = R32(c.eax);  // 005297FD mov eax, [eax]
    Push(c, c.ecx);  // 005297FF push ecx
    c.ecx = c.esp;  // 00529800 mov ecx, esp
    Push(c, 0x528E40u);  // 00529802 push 0x528E40
    Push(c, 0x0u);  // 00529807 push 0x00
    Push(c, 0x0u);  // 00529809 push 0x00
    Push(c, 0x0u);  // 0052980B push 0x00
    Push(c, 0x0u);  // 0052980D push 0x00
    W32(c.ecx, c.eax);  // 0052980F mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00529816);  // 00529811 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00529816 add esp, 0x18
    return Ret(c);  // 00529819 ret
}

// BroLvl_kasspass_SpitfireLandingGear_Wait_4EAD50 (004EAD50): a piece of BroLvl_oran_SpitfireLandingGear (+0x170); calls Scr_Wait, ScriptString_Release; the script interface's 0x9221DC; an SEH frame (the same code as BroLvl_oran_SpitfireLandingGear_Wait_46BFC0, 0x0046BFC0, of ORAN)
void BroLvl_kasspass_SpitfireLandingGear_Wait_4EAD50(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 004EAD50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004EAD56 push 0xFFFFFFFF
    Push(c, 0x345E78u);  // 004EAD58 push 0x345E78
    Push(c, c.eax);  // 004EAD5D push eax
    W32(c.fs_base, c.esp);  // 004EAD5E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x18u);  // 004EAD65 mov eax, [esp+0x18]
    Push(c, c.eax);  // 004EAD69 push eax
    W32(c.esp + 0xCu, 0x0u);  // 004EAD6A mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011E4F0, 0x004EAD77);  // 004EAD72 call 0x0011E4F0
    c.edx = R32(c.esp + 0x14u);  // 004EAD77 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 004EAD7B push 0x00
    Push(c, 0x0u);  // 004EAD7D push 0x00
    Push(c, 0x0u);  // 004EAD7F push 0x00
    c.ecx = c.esp + 0x24u;  // 004EAD81 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004EAD85 push ecx
    Push(c, c.edx);  // 004EAD86 push edx
    CallAt(c, R32(0x9221DCu), 0x004EAD8D);  // 004EAD87 call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004EAD8D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004EAD90 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 004EAD94 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EADA1);  // 004EAD9C call 0x0011D640
    c.ecx = R32(c.esp);  // 004EADA1 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 004EADA4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 004EADAB add esp, 0x0C
    return Ret(c);  // 004EADAE ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B7D0_KASSPASS (0050B7D0): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x700); calls FUN_004f95e0 (the same code as BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_507770, 0x00507770, of KASSPASS)
void BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B7D0_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 0050B7D0 push ecx
    c.edx = R32(c.esp + 0xCu);  // 0050B7D1 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0050B7D5 push ecx
    c.eax = c.esp;  // 0050B7D6 mov eax, esp
    W32(c.eax, 0x1u);  // 0050B7D8 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 0050B7DE push ecx
    c.eax = c.esp;  // 0050B7DF mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050B7E1 mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0050B7E4 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0050B7EC movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0050B7F2 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0050B7F6 push eax
    Push(c, c.ecx);  // 0050B7F7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0050B7F8 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0050B7FC mov eax, esp
    Push(c, c.ecx);  // 0050B7FE push ecx
    W8(c.eax, uint8_t(0x0u));  // 0050B7FF mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0050B802 push ecx
    c.eax = c.esp;  // 0050B803 mov eax, esp
    Push(c, c.ecx);  // 0050B805 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0050B806 mov ecx, [esp+0x24]
    W32(c.eax, c.edx);  // 0050B80A mov [eax], edx
    c.eax = c.esp;  // 0050B80C mov eax, esp
    W32(c.eax, c.ecx);  // 0050B80E mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x0050B815);  // 0050B810 call 0x004F95E0
    c.esp = c.esp + 0x20u;  // 0050B815 add esp, 0x20
    return Ret(c);  // 0050B818 ret
}

// BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B820_KASSPASS (0050B820): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x700); calls FUN_004f95e0 (the same code as BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_507770, 0x00507770, of KASSPASS)
void BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B820_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 0050B820 push ecx
    c.edx = R32(c.esp + 0xCu);  // 0050B821 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0050B825 push ecx
    c.eax = c.esp;  // 0050B826 mov eax, esp
    W32(c.eax, 0x1u);  // 0050B828 mov dword ptr [eax], 0x01
    Push(c, c.ecx);  // 0050B82E push ecx
    c.eax = c.esp;  // 0050B82F mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050B831 mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 0050B834 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0050B83C movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0050B842 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0050B846 push eax
    Push(c, c.ecx);  // 0050B847 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0050B848 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0050B84C mov eax, esp
    Push(c, c.ecx);  // 0050B84E push ecx
    W8(c.eax, uint8_t(0x0u));  // 0050B84F mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0050B852 push ecx
    c.eax = c.esp;  // 0050B853 mov eax, esp
    Push(c, c.ecx);  // 0050B855 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0050B856 mov ecx, [esp+0x24]
    W32(c.eax, c.edx);  // 0050B85A mov [eax], edx
    c.eax = c.esp;  // 0050B85C mov eax, esp
    W32(c.eax, c.ecx);  // 0050B85E mov [eax], ecx
    CallAt(c, 0x004F95E0, 0x0050B865);  // 0050B860 call 0x004F95E0
    c.esp = c.esp + 0x20u;  // 0050B865 add esp, 0x20
    return Ret(c);  // 0050B868 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EBF10) { decomp::BroLvl_kasserine_pass_WaitTill_4EBF10(ctx); }
DECOMP_FUNC(004EDCC0) { decomp::BroLvl_kasserine_pass_WaitTill_4EDCC0(ctx); }
DECOMP_FUNC(004EDE40) { decomp::BroLvl_kasserine_pass_WaitLoop_4EDE40(ctx); }
DECOMP_FUNC(004EE2E0) { decomp::BroLvl_kasserine_pass__WarnMissionFail_Wait_4EE2E0(ctx); }
DECOMP_FUNC(004F0210) { decomp::BroLvl_kasserine_pass_Wait_4F0210(ctx); }
DECOMP_FUNC(004F07E0) { decomp::BroLvl_kasserine_pass_WaitTill_4F07E0(ctx); }
DECOMP_FUNC(004F1248) { decomp::BroLvl_kasserine_pass_WaitLoop_4F1248(ctx); }
DECOMP_FUNC(004F2190) { decomp::BroLvl_kasserine_pass_WaitTill_4F2190(ctx); }
DECOMP_FUNC(004F6BB0) { decomp::BroLvl_kasserine_pass_Wait_4F6BB0(ctx); }
DECOMP_FUNC(004FB4F0) { decomp::BroLvl_kasserine_pass_WaitOnObject_4FB4F0(ctx); }
DECOMP_FUNC(004FBB80) { decomp::BroLvl_kasserine_pass_RunOn_4FBB80(ctx); }
DECOMP_FUNC(004FF5C0) { decomp::BroLvl_kasserine_pass_RunOn_4FF5C0(ctx); }
DECOMP_FUNC(00500000) { decomp::BroLvl_kasserine_pass_Wait_500000(ctx); }
DECOMP_FUNC(00502EE0) { decomp::BroLvl_kasserine_pass_SniperKillPlayer_RunOnLoop_502EE0(ctx); }
DECOMP_FUNC(00503560) { decomp::BroLvl_kasserine_pass_Wait_503560(ctx); }
DECOMP_FUNC(00507770) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_507770(ctx); }
DECOMP_FUNC(005077C0) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_5077C0(ctx); }
DECOMP_FUNC(0050D8E0) { decomp::BroLvl_kasserine_pass_Wait_50D8E0(ctx); }
DECOMP_FUNC(005158C0) { decomp::BroLvl_kasserine_pass_RunOn_5158C0(ctx); }
DECOMP_FUNC(005297E0) { decomp::BroLvl_kasserine_pass_SpringfieldPickup_Wait_5297E0(ctx); }
DECOMP_FUNC(004EAD50) { decomp::BroLvl_kasspass_SpitfireLandingGear_Wait_4EAD50(ctx); }
DECOMP_FUNC(0050B7D0) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B7D0_KASSPASS(ctx); }
DECOMP_FUNC(0050B820) { decomp::BroLvl_kasserine_pass_Molloy1761Engineers_RunOn_50B820_KASSPASS(ctx); }
