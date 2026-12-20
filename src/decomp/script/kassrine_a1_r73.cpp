// script / KASSRINE mission section, agent 1 round 73: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_WaitTill_531260 (00531260): a piece of FUN_00530f20 (+0x340); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_531260(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00531260 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) == 0) goto loc_0053129B;  // 00531266 jz 0x0053129B
    c.eax = R32(0x921E04u);  // 00531268 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053126F jz 0x00531276
        c.eax = c.eax + 0x4u;  // 00531271 add eax, 0x04
        goto loc_00531278;  // 00531274 jmp 0x00531278
    }
    c.eax = 0u;  // 00531276 xor eax, eax
loc_00531278:
    c.eax = R32(c.eax);  // 00531278 mov eax, [eax]
    c.ecx = 0x5B5A6E37u;  // 0053127A mov ecx, 0x5B5A6E37
    Push(c, c.ecx);  // 0053127F push ecx
    Push(c, c.ecx);  // 00531280 push ecx
    c.ecx = c.esp;  // 00531281 mov ecx, esp
    W32(c.ecx, c.eax);  // 00531283 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0053128A);  // 00531285 call 0x0011E570
    c.ecx = R32(0x921E04u);  // 0053128A mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00531290 add esp, 0x08
    W8(c.ecx + 0x8FCu, uint8_t(0x1u));  // 00531293 mov byte ptr [ecx+0x8FC], 0x01
    return Ret(c);  // 0053129A ret
loc_0053129B:
    c.edx = R32(0x921E04u);  // 0053129B mov edx, [0x00921E04]
    W8(c.edx + 0x8FCu, uint8_t(0x1u));  // 005312A1 mov byte ptr [edx+0x8FC], 0x01
    return Ret(c);  // 005312A8 ret
}

// BroLvl_kasserine_WaitLoop_5313A0 (005313A0): a piece of FUN_00530f20 (+0x480); calls Scr_Wait, BroScr_TriggerOff, BroScr_TriggerOn; a loop
void BroLvl_kasserine_WaitLoop_5313A0(X86Context& c) {
    Push(c, c.esi);  // 005313A0 push esi
    Push(c, 0x3F800000u);  // 005313A1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005313AB);  // 005313A6 call 0x0011E4F0
    c.esi = R32(c.esp + 0xCu);  // 005313AB mov esi, [esp+0x0C]
    c.eax = c.esp;  // 005313AF mov eax, esp
    W32(c.eax, c.esi);  // 005313B1 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005313B8);  // 005313B3 call 0x0019B830
    c.eax = R32(0x921E04u);  // 005313B8 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8C0u);  // 005313BD mov eax, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 005313C3 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x7u)) goto loc_005313EE;  // 005313C9 jnl 0x005313EE
    goto loc_005313D0;  // 005313CB jmp 0x005313D0
loc_005313D0:
    Push(c, 0x40400000u);  // 005313D0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005313DA);  // 005313D5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005313DA mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 005313E0 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 005313E6 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x7u)) goto loc_005313D0;  // 005313EC jl 0x005313D0
loc_005313EE:
    Push(c, c.ecx);  // 005313EE push ecx
    c.eax = c.esp;  // 005313EF mov eax, esp
    W32(c.eax, c.esi);  // 005313F1 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005313F8);  // 005313F3 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005313F8 add esp, 0x04
    c.esi = Pop(c);  // 005313FB pop esi
    return Ret(c);  // 005313FC ret
}

// BroLvl_kasserine_Wait_531EE0 (00531EE0): a piece of FUN_00531e10 (+0xD0); calls Scr_Wait; the script interface's 0x922188, 0x9221A4; no return of its own (runs on or jumps on)
void BroLvl_kasserine_Wait_531EE0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00531EE0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00531EE7 jz 0x00531EEE
        c.eax = c.eax + 0x4u;  // 00531EE9 add eax, 0x04
        goto loc_00531EF0;  // 00531EEC jmp 0x00531EF0
    }
    c.eax = 0u;  // 00531EEE xor eax, eax
loc_00531EF0:
    c.eax = R32(c.eax);  // 00531EF0 mov eax, [eax]
    Push(c, 0x1884384Bu);  // 00531EF2 push 0x1884384B
    Push(c, c.eax);  // 00531EF7 push eax
    CallAt(c, R32(0x922188u), 0x00531EFE);  // 00531EF8 call [0x00922188]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 00531EFE cvtsi2ss xmm0, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00531F04 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 00531F07 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00531F11);  // 00531F0C call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00531F11 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00531F16 add esp, 0x04
    if (c.eax != 0) {  // 00531F1B jz 0x00531F22
        c.eax = c.eax + 0x4u;  // 00531F1D add eax, 0x04
        goto loc_00531F24;  // 00531F20 jmp 0x00531F24
    }
    c.eax = 0u;  // 00531F22 xor eax, eax
loc_00531F24:
    c.eax = R32(c.eax);  // 00531F24 mov eax, [eax]
    W32(c.esp + 0x8u, 0x1884384Bu);  // 00531F26 mov dword ptr [esp+0x08], 0x1884384B
    W32(c.esp + 0x4u, c.eax);  // 00531F2E mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00531F32 jmp [0x009221A4]
}

// BroLvl_kasserine_Wait_5321A0 (005321A0): a piece of FUN_00532010 (+0x190); calls Scr_Wait, BroScr_TriggerOff; the script interface's 0x922574, 0x922570
void BroLvl_kasserine_Wait_5321A0(X86Context& c) {
    Push(c, c.esi);  // 005321A0 push esi
    Push(c, 0x3F800000u);  // 005321A1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005321AB);  // 005321A6 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005321AB mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Cu)));  // 005321B0 mov cl, byte ptr [eax+0x84C]
    c.esp = c.esp + 0x4u;  // 005321B6 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005321BB jz 0x005321D6
        c.esi = R32(c.esp + 0x8u);  // 005321BD mov esi, [esp+0x08]
        Push(c, c.esi);  // 005321C1 push esi
        CallAt(c, R32(0x922574u), 0x005321C8);  // 005321C2 call [0x00922574]
        c.eax = c.esp;  // 005321C8 mov eax, esp
        W32(c.eax, c.esi);  // 005321CA mov [eax], esi
        CallAt(c, 0x0019B830, 0x005321D1);  // 005321CC call 0x0019B830
        c.esp = c.esp + 0x4u;  // 005321D1 add esp, 0x04
        c.esi = Pop(c);  // 005321D4 pop esi
        return Ret(c);  // 005321D5 ret
    }
    c.esi = Pop(c);  // 005321D6 pop esi
    return Jump(c, R32(0x922570u));  // 005321D7 jmp [0x00922570]
}

// BroLvl_kasserine_Wait_532220 (00532220): a piece of FUN_00532010 (+0x210); calls Scr_Wait, BroScr_TriggerOff; the script interface's 0x922574, 0x922570
void BroLvl_kasserine_Wait_532220(X86Context& c) {
    Push(c, c.esi);  // 00532220 push esi
    Push(c, 0x3F800000u);  // 00532221 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053222B);  // 00532226 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053222B mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8DCu)));  // 00532230 mov cl, byte ptr [eax+0x8DC]
    c.esp = c.esp + 0x4u;  // 00532236 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0053223B jz 0x00532256
        c.esi = R32(c.esp + 0x8u);  // 0053223D mov esi, [esp+0x08]
        Push(c, c.esi);  // 00532241 push esi
        CallAt(c, R32(0x922574u), 0x00532248);  // 00532242 call [0x00922574]
        c.eax = c.esp;  // 00532248 mov eax, esp
        W32(c.eax, c.esi);  // 0053224A mov [eax], esi
        CallAt(c, 0x0019B830, 0x00532251);  // 0053224C call 0x0019B830
        c.esp = c.esp + 0x4u;  // 00532251 add esp, 0x04
        c.esi = Pop(c);  // 00532254 pop esi
        return Ret(c);  // 00532255 ret
    }
    c.esi = Pop(c);  // 00532256 pop esi
    return Jump(c, R32(0x922570u));  // 00532257 jmp [0x00922570]
}

// BroLvl_kasserine_Wait_5322F0 (005322F0): a piece of FUN_00532010 (+0x2E0); calls Scr_Wait, BroScr_TriggerOff
void BroLvl_kasserine_Wait_5322F0(X86Context& c) {
    Push(c, 0x3F800000u);  // 005322F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005322FA);  // 005322F5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005322FA mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00532300 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532306 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x3u)) {  // 0053230C jnle 0x00532317
        if (R32(c.ecx + 0x87Cu) != 0x3u) goto loc_00532326;  // 00532315 jnz 0x00532326
    }
    Push(c, c.ecx);  // 00532317 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00532318 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 0053231C mov eax, esp
    W32(c.eax, c.ecx);  // 0053231E mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00532325);  // 00532320 call 0x0019B830
    c.ecx = Pop(c);  // 00532325 pop ecx
loc_00532326:
    return Ret(c);  // 00532326 ret
}

// BroLvl_kasserine_WaitLoop_5323D0 (005323D0): a piece of FUN_00532010 (+0x3C0); calls Scr_Wait, BroScr_TriggerOff; a loop
void BroLvl_kasserine_WaitLoop_5323D0(X86Context& c) {
    Push(c, 0x3F800000u);  // 005323D0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005323DA);  // 005323D5 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 005323DA mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8C0u);  // 005323DF mov eax, [eax+0x8C0]
    c.esp = c.esp + 0x4u;  // 005323E5 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x3u)) goto loc_0053240E;  // 005323EB jnl 0x0053240E
    c.ecx = c.ecx;  // 005323ED lea ecx, [ecx]
loc_005323F0:
    Push(c, 0x3F800000u);  // 005323F0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005323FA);  // 005323F5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005323FA mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00532400 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x4u;  // 00532406 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_005323F0;  // 0053240C jl 0x005323F0
loc_0053240E:
    c.edx = R32(c.esp + 0x4u);  // 0053240E mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00532412 push ecx
    c.eax = c.esp;  // 00532413 mov eax, esp
    W32(c.eax, c.edx);  // 00532415 mov [eax], edx
    CallAt(c, 0x0019B830, 0x0053241C);  // 00532417 call 0x0019B830
    c.ecx = Pop(c);  // 0053241C pop ecx
    return Ret(c);  // 0053241D ret
}

// BroLvl_kasserine_WaitTill_532950 (00532950): a piece of FUN_005326b0 (+0x2A0); calls Scr_WaitTill; the script interface's 0x922540; no return of its own (runs on or jumps on)
void BroLvl_kasserine_WaitTill_532950(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00532950 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00532957 jz 0x0053295E
        c.eax = c.eax + 0x4u;  // 00532959 add eax, 0x04
        goto loc_00532960;  // 0053295C jmp 0x00532960
    }
    c.eax = 0u;  // 0053295E xor eax, eax
loc_00532960:
    c.eax = R32(c.eax);  // 00532960 mov eax, [eax]
    c.ecx = 0x6F5F7F2Au;  // 00532962 mov ecx, 0x6F5F7F2A
    Push(c, c.ecx);  // 00532967 push ecx
    Push(c, c.ecx);  // 00532968 push ecx
    c.ecx = c.esp;  // 00532969 mov ecx, esp
    W32(c.ecx, c.eax);  // 0053296B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00532972);  // 0053296D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00532972 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 00532975 jmp [0x00922540]
}

// BroLvl_kasserine_MashCampDoors_WaitLoop_532CA0 (00532CA0): a piece of BroLvl_kasserine_MashCampDoors (+0x280); calls Scr_Wait; the script interface's 0x922188, 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_MashCampDoors_WaitLoop_532CA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E04u);  // 00532CA0 mov eax, [0x00921E04]
    ua = c.eax;
    Push(c, c.esi);  // 00532CA7 push esi
    if (ua != 0) {  // 00532CA8 jz 0x00532CAF
        c.eax = c.eax + 0x4u;  // 00532CAA add eax, 0x04
        goto loc_00532CB1;  // 00532CAD jmp 0x00532CB1
    }
    c.eax = 0u;  // 00532CAF xor eax, eax
loc_00532CB1:
    c.eax = R32(c.eax);  // 00532CB1 mov eax, [eax]
    Push(c, 0xBD5D9742u);  // 00532CB3 push 0xBD5D9742
    Push(c, c.eax);  // 00532CB8 push eax
    CallAt(c, R32(0x922188u), 0x00532CBF);  // 00532CB9 call [0x00922188]
    c.esi = R32(c.esp + 0x10u);  // 00532CBF mov esi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00532CC3 add esp, 0x08
    goto loc_00532CD0;  // 00532CC6 jmp 0x00532CD0
loc_00532CD0:
    Push(c, 0x3E8u);  // 00532CD0 push 0x3E8
    Push(c, c.esi);  // 00532CD5 push esi
    CallAt(c, R32(0x922B94u), 0x00532CDC);  // 00532CD6 call [0x00922B94]
    Push(c, 0x3F000000u);  // 00532CDC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00532CE6);  // 00532CE1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00532CE6 add esp, 0x0C
    goto loc_00532CD0;  // 00532CE9 jmp 0x00532CD0
}

// BroLvl_kasserine_WaitTill_532CF0 (00532CF0): calls Scr_WaitTill; the script interface's 0x922188, 0x9221A4
void BroLvl_kasserine_WaitTill_532CF0(X86Context& c) {
    Push(c, c.esi);  // 00532CF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00532CF1 mov esi, [esp+0x08]
    Push(c, 0x9D0B017Du);  // 00532CF5 push 0x9D0B017D
    Push(c, c.esi);  // 00532CFA push esi
    CallAt(c, R32(0x922188u), 0x00532D01);  // 00532CFB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00532D01 add esp, 0x08
    c.eax = 0x3D70A110u;  // 00532D04 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00532D09 push eax
    Push(c, c.ecx);  // 00532D0A push ecx
    c.eax = c.esp;  // 00532D0B mov eax, esp
    W32(c.eax, c.esi);  // 00532D0D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00532D14);  // 00532D0F call 0x0011E570
    Push(c, 0x9D0B017Du);  // 00532D14 push 0x9D0B017D
    Push(c, c.esi);  // 00532D19 push esi
    CallAt(c, R32(0x9221A4u), 0x00532D20);  // 00532D1A call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00532D20 add esp, 0x10
    c.esi = Pop(c);  // 00532D23 pop esi
    return Ret(c);  // 00532D24 ret
}

// BroLvl_kasserine_WaitTill_532D30 (00532D30): a piece of FUN_00532cf0 (+0x40); calls Scr_WaitTill
void BroLvl_kasserine_WaitTill_532D30(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00532D30 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00532D37 jz 0x00532D3E
        c.eax = c.eax + 0x4u;  // 00532D39 add eax, 0x04
        goto loc_00532D40;  // 00532D3C jmp 0x00532D40
    }
    c.eax = 0u;  // 00532D3E xor eax, eax
loc_00532D40:
    c.eax = R32(c.eax);  // 00532D40 mov eax, [eax]
    c.ecx = 0xBB9D630Fu;  // 00532D42 mov ecx, 0xBB9D630F
    Push(c, c.ecx);  // 00532D47 push ecx
    Push(c, c.ecx);  // 00532D48 push ecx
    c.ecx = c.esp;  // 00532D49 mov ecx, esp
    W32(c.ecx, c.eax);  // 00532D4B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00532D52);  // 00532D4D call 0x0011E570
    c.ecx = R32(0x921E04u);  // 00532D52 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00532D58 add esp, 0x08
    W8(c.ecx + 0x96Cu, uint8_t(0x1u));  // 00532D5B mov byte ptr [ecx+0x96C], 0x01
    return Ret(c);  // 00532D62 ret
}

// BroLvl_kasserine_Wait_533550 (00533550): the texts BG_Kasserine_Ext; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92230C, 0x922314, 0x922308; an SEH frame
void BroLvl_kasserine_Wait_533550(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00533550 push 0xFFFFFFFF
    Push(c, 0x3498C4u);  // 00533552 push 0x3498C4
    c.eax = R32(c.fs_base);  // 00533557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053355D push eax
    W32(c.fs_base, c.esp);  // 0053355E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00533565 push ecx
    Push(c, 0x40000000u);  // 00533566 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00533570);  // 0053356B call 0x0011E4F0
    Push(c, 0x0u);  // 00533570 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00533578);  // 00533572 call [0x0092230C]
    Push(c, 0x3F800000u);  // 00533578 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x00533583);  // 0053357D call [0x00922314]
    Push(c, 0x3DCCCCCDu);  // 00533583 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0053358D);  // 00533588 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0053358D add esp, 0x10
    Push(c, 0x802578u);  // 00533590 push 0x802578
    c.ecx = c.esp + 0x4u;  // 00533595 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0053359E);  // 00533599 call 0x0011EB50
    c.eax = c.esp;  // 0053359E lea eax, [esp]
    Push(c, c.eax);  // 005335A1 push eax
    W32(c.esp + 0x10u, 0x0u);  // 005335A2 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x005335B0);  // 005335AA call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005335B0 add esp, 0x04
    c.ecx = c.esp;  // 005335B3 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005335B6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005335C3);  // 005335BE call 0x0011D640
    c.ecx = R32(0x921E04u);  // 005335C3 mov ecx, [0x00921E04]
    W32(c.ecx + 0x868u, 0x2D7828FEu);  // 005335C9 mov dword ptr [ecx+0x868], 0x2D7828FE
    c.ecx = R32(c.esp + 0x4u);  // 005335D3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005335D7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005335DE add esp, 0x10
    return Ret(c);  // 005335E1 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_kasserine_WaitTill_534240 (00534240): calls Scr_WaitTill; the script interface's 0x922188, 0x922540
void BroLvl_kasserine_WaitTill_534240(X86Context& c) {
    Push(c, c.esi);  // 00534240 push esi
    c.esi = R32(c.esp + 0x8u);  // 00534241 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00534245 push 0x6730AE8
    Push(c, c.esi);  // 0053424A push esi
    CallAt(c, R32(0x922188u), 0x00534251);  // 0053424B call [0x00922188]
    c.eax = R32(0x921E04u);  // 00534251 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00534256 add esp, 0x08
    if (c.eax != 0) {  // 0053425B jz 0x00534262
        c.ecx = c.eax + 0x4u;  // 0053425D lea ecx, [eax+0x04]
        goto loc_00534264;  // 00534260 jmp 0x00534264
    }
    c.ecx = 0u;  // 00534262 xor ecx, ecx
loc_00534264:
    c.eax = 0x57A1ECB3u;  // 00534264 mov eax, 0x57A1ECB3
    Push(c, c.eax);  // 00534269 push eax
    Push(c, c.ecx);  // 0053426A push ecx
    c.ecx = R32(c.ecx);  // 0053426B mov ecx, [ecx]
    c.eax = c.esp;  // 0053426D mov eax, esp
    W32(c.eax, c.ecx);  // 0053426F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00534276);  // 00534271 call 0x0011E570
    Push(c, c.esi);  // 00534276 push esi
    CallAt(c, R32(0x922540u), 0x0053427D);  // 00534277 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0053427D add esp, 0x0C
    c.esi = Pop(c);  // 00534280 pop esi
    return Ret(c);  // 00534281 ret
}

// BroLvl_kasserine_WaitTill_534E90 (00534E90): a piece of FUN_00534dc0 (+0xD0); the texts 1100; calls Scr_WaitTill, ScriptString_FromText, BroScr_DeleteFriendlyChainTrigger
void BroLvl_kasserine_WaitTill_534E90(X86Context& c) {
    Push(c, c.ecx);  // 00534E90 push ecx
    c.eax = 0xE2A210CFu;  // 00534E91 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00534E96 push eax
    Push(c, c.ecx);  // 00534E97 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00534E98 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00534E9C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00534E9E mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00534EA2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00534EA9);  // 00534EA4 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00534EA9 add esp, 0x04
    c.ecx = c.esp;  // 00534EAC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00534EAE mov [esp+0x0C], esp
    Push(c, 0x832FE4u);  // 00534EB2 push 0x832FE4
    CallAt(c, 0x0011EB50, 0x00534EBC);  // 00534EB7 call 0x0011EB50
    CallAt(c, 0x001A7D10, 0x00534EC1);  // 00534EBC call 0x001A7D10
    c.esp = c.esp + 0x8u;  // 00534EC1 add esp, 0x08
    return Ret(c);  // 00534EC4 ret
}

// BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_536000 (00536000): a piece of BroLvl_kasserine_GetPanzerAndHanomag (+0x240); calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop
void BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_536000(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00536000 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00536007 jz 0x0053600E
        c.eax = c.eax + 0x4u;  // 00536009 add eax, 0x04
        goto loc_00536010;  // 0053600C jmp 0x00536010
    }
    c.eax = 0u;  // 0053600E xor eax, eax
loc_00536010:
    c.eax = R32(c.eax);  // 00536010 mov eax, [eax]
    Push(c, 0xC5786C03u);  // 00536012 push 0xC5786C03
    Push(c, c.eax);  // 00536017 push eax
    CallAt(c, R32(0x922188u), 0x0053601E);  // 00536018 call [0x00922188]
    c.eax = R32(0x921E04u);  // 0053601E mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E8u)));  // 00536023 mov cl, byte ptr [eax+0x8E8]
    c.esp = c.esp + 0x8u;  // 00536029 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0053604C;  // 0053602E jnz 0x0053604C
loc_00536030:
    Push(c, 0x3E4CCCCDu);  // 00536030 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0053603A);  // 00536035 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053603A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E8u)));  // 0053603F mov cl, byte ptr [eax+0x8E8]
    c.esp = c.esp + 0x4u;  // 00536045 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00536030;  // 0053604A jz 0x00536030
loc_0053604C:
    c.eax = R32(c.eax + 0x4u);  // 0053604C mov eax, [eax+0x04]
    Push(c, 0xC5786C03u);  // 0053604F push 0xC5786C03
    Push(c, c.eax);  // 00536054 push eax
    CallAt(c, R32(0x9221A4u), 0x0053605B);  // 00536055 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0053605B add esp, 0x08
    return Ret(c);  // 0053605E ret
}

// BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_5362D0 (005362D0): a piece of BroLvl_kasserine_GetPanzerAndHanomag (+0x510); calls Scr_Wait; the script interface's 0x922188, 0x922A38; a loop
void BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_5362D0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005362D0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005362D7 jz 0x005362DE
        c.eax = c.eax + 0x4u;  // 005362D9 add eax, 0x04
        goto loc_005362E0;  // 005362DC jmp 0x005362E0
    }
    c.eax = 0u;  // 005362DE xor eax, eax
loc_005362E0:
    c.eax = R32(c.eax);  // 005362E0 mov eax, [eax]
    Push(c, 0xF95C2FCFu);  // 005362E2 push 0xF95C2FCF
    Push(c, c.eax);  // 005362E7 push eax
    CallAt(c, R32(0x922188u), 0x005362EE);  // 005362E8 call [0x00922188]
    c.eax = R32(0x921E04u);  // 005362EE mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 005362F3 mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x8u;  // 005362F9 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0053631D;  // 005362FE jnz 0x0053631D
loc_00536300:
    Push(c, 0x3DCCCCCDu);  // 00536300 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0053630A);  // 00536305 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0053630A mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x908u)));  // 00536310 mov al, byte ptr [ecx+0x908]
    c.esp = c.esp + 0x4u;  // 00536316 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00536300;  // 0053631B jz 0x00536300
loc_0053631D:
    c.edx = R32(c.esp + 0x8u);  // 0053631D mov edx, [esp+0x08]
    Push(c, c.edx);  // 00536321 push edx
    CallAt(c, R32(0x922A38u), 0x00536328);  // 00536322 call [0x00922A38]
    c.ecx = Pop(c);  // 00536328 pop ecx
    return Ret(c);  // 00536329 ret
}

// BroLvl_kasserine_WaitTill_536B20 (00536B20): a piece of FUN_00536a80 (+0xA0); the texts 4450; calls Scr_WaitTill, ScriptString_FromText, BroLvl_kasserine_FriendlyChainNode
void BroLvl_kasserine_WaitTill_536B20(X86Context& c) {
    Push(c, c.ecx);  // 00536B20 push ecx
    c.eax = 0xE2A210CFu;  // 00536B21 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00536B26 push eax
    Push(c, c.ecx);  // 00536B27 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00536B28 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00536B2C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00536B2E mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00536B32 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00536B39);  // 00536B34 call 0x0011E570
    c.edx = R32(0x921E04u);  // 00536B39 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x998u);  // 00536B3F mov eax, [edx+0x998]
    c.ecx = 0u;  // 00536B45 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00536B47 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1162u)) ? 1u : 0u);  // 00536B4F setl cl
    c.eax = c.ecx;  // 00536B52 mov eax, ecx
    if (c.eax != 0) {  // 00536B56 jz 0x00536B7E
        Push(c, c.ecx);  // 00536B58 push ecx
        c.ecx = c.esp;  // 00536B59 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 00536B5B mov [esp+0x0C], esp
        Push(c, 0x802A64u);  // 00536B5F push 0x802A64
        CallAt(c, 0x0011EB50, 0x00536B69);  // 00536B64 call 0x0011EB50
        Push(c, c.ecx);  // 00536B69 push ecx
        c.eax = c.esp;  // 00536B6A mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00536B6C mov [esp+0x10], esp
        W32(c.eax, 0x1162u);  // 00536B70 mov dword ptr [eax], 0x1162
        CallAt(c, 0x00535C50, 0x00536B7B);  // 00536B76 call 0x00535C50
        c.esp = c.esp + 0x8u;  // 00536B7B add esp, 0x08
    }
    c.ecx = Pop(c);  // 00536B7E pop ecx
    return Ret(c);  // 00536B7F ret
}

// BroLvl_kasserine_WaitTill_53A070 (0053A070): calls Scr_StartThread_ent_ent_ent_KASSRINE, Scr_WaitTill
void BroLvl_kasserine_WaitTill_53A070(X86Context& c) {
    Push(c, c.esi);  // 0053A070 push esi
    c.esi = R32(c.esp + 0x8u);  // 0053A071 mov esi, [esp+0x08]
    c.eax = c.esp + 0x10u;  // 0053A075 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0053A079 push eax
    c.ecx = c.esp + 0x10u;  // 0053A07A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0053A07E push ecx
    Push(c, c.ecx);  // 0053A07F push ecx
    c.eax = c.esp;  // 0053A080 mov eax, esp
    Push(c, 0x531B70u);  // 0053A082 push 0x531B70
    Push(c, 0x0u);  // 0053A087 push 0x00
    Push(c, 0x0u);  // 0053A089 push 0x00
    Push(c, 0x0u);  // 0053A08B push 0x00
    Push(c, 0x0u);  // 0053A08D push 0x00
    W32(c.eax, c.esi);  // 0053A08F mov [eax], esi
    CallAt(c, 0x005652E0, 0x0053A096);  // 0053A091 call 0x005652E0
    c.esp = c.esp + 0x20u;  // 0053A096 add esp, 0x20
    c.eax = 0x5DCE489Bu;  // 0053A099 mov eax, 0x5DCE489B
    Push(c, c.eax);  // 0053A09E push eax
    Push(c, c.ecx);  // 0053A09F push ecx
    c.eax = c.esp;  // 0053A0A0 mov eax, esp
    W32(c.eax, c.esi);  // 0053A0A2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053A0A9);  // 0053A0A4 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0053A0A9 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x95Cu);  // 0053A0AE mov ecx, [eax+0x95C]
    c.esp = c.esp + 0x8u;  // 0053A0B4 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 0053A0B7 inc ecx
    W32(c.eax + 0x95Cu, c.ecx);  // 0053A0B8 mov [eax+0x95C], ecx
    c.esi = Pop(c);  // 0053A0BE pop esi
    return Ret(c);  // 0053A0BF ret
}

// BroLvl_kasserine_WaitLoop_53B010 (0053B010): a piece of FUN_0053af90 (+0x80); calls Scr_AddThreadImport, Scr_Wait; a loop
void BroLvl_kasserine_WaitLoop_53B010(X86Context& c) {
    c.eax = R32(0x921E04u);  // 0053B010 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053B017 jz 0x0053B01E
        c.ecx = c.eax + 0x4u;  // 0053B019 lea ecx, [eax+0x04]
        goto loc_0053B020;  // 0053B01C jmp 0x0053B020
    }
    c.ecx = 0u;  // 0053B01E xor ecx, ecx
loc_0053B020:
    Push(c, c.ecx);  // 0053B020 push ecx
    c.ecx = R32(c.ecx);  // 0053B021 mov ecx, [ecx]
    c.eax = c.esp;  // 0053B023 mov eax, esp
    Push(c, 0x531530u);  // 0053B025 push 0x531530
    Push(c, 0x0u);  // 0053B02A push 0x00
    Push(c, 0x0u);  // 0053B02C push 0x00
    Push(c, 0x0u);  // 0053B02E push 0x00
    Push(c, 0x0u);  // 0053B030 push 0x00
    W32(c.eax, c.ecx);  // 0053B032 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0053B039);  // 0053B034 call 0x0011A910
    c.ecx = R32(0x921E04u);  // 0053B039 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8A0u);  // 0053B03F mov eax, [ecx+0x8A0]
    c.esp = c.esp + 0x18u;  // 0053B045 add esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x4u)) goto loc_0053B075;  // 0053B04B jnl 0x0053B075
    c.ecx = c.ecx;  // 0053B04D lea ecx, [ecx]
loc_0053B050:
    Push(c, 0x3DCCCCCDu);  // 0053B050 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0053B05A);  // 0053B055 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053B05A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8A0u);  // 0053B05F mov ecx, [eax+0x8A0]
    c.esp = c.esp + 0x4u;  // 0053B065 add esp, 0x04
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0053B050;  // 0053B06B jl 0x0053B050
    W8(c.eax + 0x944u, uint8_t(0x1u));  // 0053B06D mov byte ptr [eax+0x944], 0x01
    return Ret(c);  // 0053B074 ret
loc_0053B075:
    W8(c.ecx + 0x944u, uint8_t(0x1u));  // 0053B075 mov byte ptr [ecx+0x944], 0x01
    return Ret(c);  // 0053B07C ret
}

// BroLvl_kasserine_Wait_53BA70 (0053BA70): calls Scr_AddThreadImport, Scr_Wait; the script interface's 0x922188, 0x9221A4
void BroLvl_kasserine_Wait_53BA70(X86Context& c) {
    Push(c, c.esi);  // 0053BA70 push esi
    c.esi = R32(c.esp + 0x8u);  // 0053BA71 mov esi, [esp+0x08]
    Push(c, 0x9D0B017Du);  // 0053BA75 push 0x9D0B017D
    Push(c, c.esi);  // 0053BA7A push esi
    CallAt(c, R32(0x922188u), 0x0053BA81);  // 0053BA7B call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0053BA81 add esp, 0x04
    c.eax = c.esp;  // 0053BA84 mov eax, esp
    Push(c, 0x532CF0u);  // 0053BA86 push 0x532CF0
    Push(c, 0x0u);  // 0053BA8B push 0x00
    Push(c, 0x0u);  // 0053BA8D push 0x00
    Push(c, 0x0u);  // 0053BA8F push 0x00
    Push(c, 0x0u);  // 0053BA91 push 0x00
    W32(c.eax, c.esi);  // 0053BA93 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0053BA9A);  // 0053BA95 call 0x0011A910
    c.eax = R32(c.esp + 0x24u);  // 0053BA9A mov eax, [esp+0x24]
    Push(c, c.eax);  // 0053BA9E push eax
    CallAt(c, 0x0011E4F0, 0x0053BAA4);  // 0053BA9F call 0x0011E4F0
    Push(c, 0x9D0B017Du);  // 0053BAA4 push 0x9D0B017D
    Push(c, c.esi);  // 0053BAA9 push esi
    CallAt(c, R32(0x9221A4u), 0x0053BAB0);  // 0053BAAA call [0x009221A4]
    c.esp = c.esp + 0x24u;  // 0053BAB0 add esp, 0x24
    c.esi = Pop(c);  // 0053BAB3 pop esi
    return Ret(c);  // 0053BAB4 ret
}

// BroLvl_kasserine_WaitTill_53BEA0 (0053BEA0): a piece of FUN_0053bac0 (+0x3E0); calls Scr_WaitTill, Scr_WaitFrames, Scr_AddThreadImport
void BroLvl_kasserine_WaitTill_53BEA0(X86Context& c) {
    Push(c, c.esi);  // 0053BEA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0053BEA1 mov esi, [esp+0x08]
    c.eax = 0xEB04625Eu;  // 0053BEA5 mov eax, 0xEB04625E
    Push(c, c.eax);  // 0053BEAA push eax
    Push(c, c.ecx);  // 0053BEAB push ecx
    c.eax = c.esp;  // 0053BEAC mov eax, esp
    W32(c.eax, c.esi);  // 0053BEAE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053BEB5);  // 0053BEB0 call 0x0011E570
    Push(c, 0x0u);  // 0053BEB5 push 0x00
    CallAt(c, 0x0011E540, 0x0053BEBC);  // 0053BEB7 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0053BEBC add esp, 0x08
    c.eax = c.esp;  // 0053BEBF mov eax, esp
    Push(c, 0x53BEA0u);  // 0053BEC1 push 0x53BEA0
    Push(c, 0x0u);  // 0053BEC6 push 0x00
    Push(c, 0x0u);  // 0053BEC8 push 0x00
    Push(c, 0x0u);  // 0053BECA push 0x00
    Push(c, 0x0u);  // 0053BECC push 0x00
    W32(c.eax, c.esi);  // 0053BECE mov [eax], esi
    CallAt(c, 0x0011A910, 0x0053BED5);  // 0053BED0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0053BED5 add esp, 0x18
    c.esi = Pop(c);  // 0053BED8 pop esi
    return Ret(c);  // 0053BED9 ret
}

// BroLvl_kasserine_WaitTill_533F70_KASSRINE (00533F70): a piece of FUN_005326b0 (+0x2A0); calls Scr_WaitTill; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_WaitTill_532950, 0x00532950, of KASSRINE)
void BroLvl_kasserine_WaitTill_533F70_KASSRINE(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00533F70 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00533F77 jz 0x00533F7E
        c.eax = c.eax + 0x4u;  // 00533F79 add eax, 0x04
        goto loc_00533F80;  // 00533F7C jmp 0x00533F80
    }
    c.eax = 0u;  // 00533F7E xor eax, eax
loc_00533F80:
    c.eax = R32(c.eax);  // 00533F80 mov eax, [eax]
    c.ecx = 0x6F5F7F2Au;  // 00533F82 mov ecx, 0x6F5F7F2A
    Push(c, c.ecx);  // 00533F87 push ecx
    Push(c, c.ecx);  // 00533F88 push ecx
    c.ecx = c.esp;  // 00533F89 mov ecx, esp
    W32(c.ecx, c.eax);  // 00533F8B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00533F92);  // 00533F8D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00533F92 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 00533F95 jmp [0x00922540]
}

// BroLvl_kasserine_Wait_535D60_KASSRINE (00535D60): a piece of FUN_00531e10 (+0xD0); calls Scr_Wait; the script interface's 0x922188, 0x9221A4; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_Wait_531EE0, 0x00531EE0, of KASSRINE)
void BroLvl_kasserine_Wait_535D60_KASSRINE(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00535D60 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00535D67 jz 0x00535D6E
        c.eax = c.eax + 0x4u;  // 00535D69 add eax, 0x04
        goto loc_00535D70;  // 00535D6C jmp 0x00535D70
    }
    c.eax = 0u;  // 00535D6E xor eax, eax
loc_00535D70:
    c.eax = R32(c.eax);  // 00535D70 mov eax, [eax]
    Push(c, 0x83DB64C4u);  // 00535D72 push 0x83DB64C4
    Push(c, c.eax);  // 00535D77 push eax
    CallAt(c, R32(0x922188u), 0x00535D7E);  // 00535D78 call [0x00922188]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 00535D7E cvtsi2ss xmm0, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00535D84 add esp, 0x04
    W32(c.esp, c.xmm[0].u[0]);  // 00535D87 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00535D91);  // 00535D8C call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00535D91 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00535D96 add esp, 0x04
    if (c.eax != 0) {  // 00535D9B jz 0x00535DA2
        c.eax = c.eax + 0x4u;  // 00535D9D add eax, 0x04
        goto loc_00535DA4;  // 00535DA0 jmp 0x00535DA4
    }
    c.eax = 0u;  // 00535DA2 xor eax, eax
loc_00535DA4:
    c.eax = R32(c.eax);  // 00535DA4 mov eax, [eax]
    W32(c.esp + 0x8u, 0x83DB64C4u);  // 00535DA6 mov dword ptr [esp+0x08], 0x83DB64C4
    W32(c.esp + 0x4u, c.eax);  // 00535DAE mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00535DB2 jmp [0x009221A4]
}

// BroLvl_kasserine_pass__WarnMissionFail_Wait_5338F0_KASSRINE (005338F0): the texts kasserine_pass::WarnMissionFail; calls Scr_HashName, Scr_Wait; the script interface's 0x9221C0, 0x922364, 0x9221BC (the same code as BroLvl_kasserine_pass__WarnMissionFail_Wait_4EE2E0, 0x004EE2E0, of KASSPASS)
void BroLvl_kasserine_pass__WarnMissionFail_Wait_5338F0_KASSRINE(X86Context& c) {
    Push(c, c.ecx);  // 005338F0 push ecx
    Push(c, c.esi);  // 005338F1 push esi
    c.eax = c.esp + 0x4u;  // 005338F2 lea eax, [esp+0x04]
    Push(c, 0x8025C8u);  // 005338F6 push 0x8025C8
    Push(c, c.eax);  // 005338FB push eax
    CallAt(c, 0x0011D890, 0x00533901);  // 005338FC call 0x0011D890
    c.eax = R32(c.eax);  // 00533901 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 00533903 mov esi, [esp+0x14]
    Push(c, c.eax);  // 00533907 push eax
    Push(c, 0xE2A210CFu);  // 00533908 push 0xE2A210CF
    Push(c, c.esi);  // 0053390D push esi
    CallAt(c, R32(0x9221C0u), 0x00533914);  // 0053390E call [0x009221C0]
    Push(c, 0xC98E7B6Fu);  // 00533914 push 0xC98E7B6F
    CallAt(c, R32(0x922364u), 0x0053391F);  // 00533919 call [0x00922364]
    Push(c, 0x40E00000u);  // 0053391F push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x00533929);  // 00533924 call 0x0011E4F0
    c.ecx = c.esp + 0x20u;  // 00533929 lea ecx, [esp+0x20]
    Push(c, 0x8025C8u);  // 0053392D push 0x8025C8
    Push(c, c.ecx);  // 00533932 push ecx
    CallAt(c, 0x0011D890, 0x00533938);  // 00533933 call 0x0011D890
    c.eax = R32(c.eax);  // 00533938 mov eax, [eax]
    Push(c, c.eax);  // 0053393A push eax
    Push(c, 0xE2A210CFu);  // 0053393B push 0xE2A210CF
    Push(c, c.esi);  // 00533940 push esi
    CallAt(c, R32(0x9221BCu), 0x00533947);  // 00533941 call [0x009221BC]
    c.esp = c.esp + 0x30u;  // 00533947 add esp, 0x30
    c.esi = Pop(c);  // 0053394A pop esi
    c.ecx = Pop(c);  // 0053394B pop ecx
    return Ret(c);  // 0053394C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531260) { decomp::BroLvl_kasserine_WaitTill_531260(ctx); }
DECOMP_FUNC(005313A0) { decomp::BroLvl_kasserine_WaitLoop_5313A0(ctx); }
DECOMP_FUNC(00531EE0) { decomp::BroLvl_kasserine_Wait_531EE0(ctx); }
DECOMP_FUNC(005321A0) { decomp::BroLvl_kasserine_Wait_5321A0(ctx); }
DECOMP_FUNC(00532220) { decomp::BroLvl_kasserine_Wait_532220(ctx); }
DECOMP_FUNC(005322F0) { decomp::BroLvl_kasserine_Wait_5322F0(ctx); }
DECOMP_FUNC(005323D0) { decomp::BroLvl_kasserine_WaitLoop_5323D0(ctx); }
DECOMP_FUNC(00532950) { decomp::BroLvl_kasserine_WaitTill_532950(ctx); }
DECOMP_FUNC(00532CA0) { decomp::BroLvl_kasserine_MashCampDoors_WaitLoop_532CA0(ctx); }
DECOMP_FUNC(00532CF0) { decomp::BroLvl_kasserine_WaitTill_532CF0(ctx); }
DECOMP_FUNC(00532D30) { decomp::BroLvl_kasserine_WaitTill_532D30(ctx); }
DECOMP_FUNC(00533550) { decomp::BroLvl_kasserine_Wait_533550(ctx); }
DECOMP_FUNC(00534240) { decomp::BroLvl_kasserine_WaitTill_534240(ctx); }
DECOMP_FUNC(00534E90) { decomp::BroLvl_kasserine_WaitTill_534E90(ctx); }
DECOMP_FUNC(00536000) { decomp::BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_536000(ctx); }
DECOMP_FUNC(005362D0) { decomp::BroLvl_kasserine_GetPanzerAndHanomag_WaitLoop_5362D0(ctx); }
DECOMP_FUNC(00536B20) { decomp::BroLvl_kasserine_WaitTill_536B20(ctx); }
DECOMP_FUNC(0053A070) { decomp::BroLvl_kasserine_WaitTill_53A070(ctx); }
DECOMP_FUNC(0053B010) { decomp::BroLvl_kasserine_WaitLoop_53B010(ctx); }
DECOMP_FUNC(0053BA70) { decomp::BroLvl_kasserine_Wait_53BA70(ctx); }
DECOMP_FUNC(0053BEA0) { decomp::BroLvl_kasserine_WaitTill_53BEA0(ctx); }
DECOMP_FUNC(00533F70) { decomp::BroLvl_kasserine_WaitTill_533F70_KASSRINE(ctx); }
DECOMP_FUNC(00535D60) { decomp::BroLvl_kasserine_Wait_535D60_KASSRINE(ctx); }
DECOMP_FUNC(005338F0) { decomp::BroLvl_kasserine_pass__WarnMissionFail_Wait_5338F0_KASSRINE(ctx); }
