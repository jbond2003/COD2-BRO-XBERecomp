// script / KASSRINE mission section, agent 1 round 74: kassrine level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_WaitLoop_53148A (0053148A): a piece of FUN_00531400 (+0x8A); calls Scr_Wait, BroScr_TriggerOff, BroScr_TriggerOn; a loop
void BroLvl_kasserine_WaitLoop_53148A(X86Context& c) {
    uint32_t ua = 0;
    c.ebx = c.ebx;  // 0053148A lea ebx, [ebx]
loc_00531490:
    Push(c, 0x3F800000u);  // 00531490 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053149A);  // 00531495 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053149A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x938u)));  // 0053149F mov cl, byte ptr [eax+0x938]
    c.esp = c.esp + 0x4u;  // 005314A5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00531490;  // 005314AA jz 0x00531490
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A4u)));  // 005314AC mov cl, byte ptr [eax+0x9A4]
    ua = (c.ecx & 0xFF);
    c.esi = R32(c.esp + 0x1Cu);  // 005314B4 mov esi, [esp+0x1C]
    if (ua != 0) goto loc_00531500;  // 005314B8 jnz 0x00531500
    Push(c, 0x3F800000u);  // 005314BA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005314C4);  // 005314BF call 0x0011E4F0
    c.eax = c.esp;  // 005314C4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005314C6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005314CA mov [eax], esi
    CallAt(c, 0x0019B830, 0x005314D1);  // 005314CC call 0x0019B830
    c.eax = R32(0x921E04u);  // 005314D1 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A4u)));  // 005314D6 mov cl, byte ptr [eax+0x9A4]
    c.esp = c.esp + 0x4u;  // 005314DC add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00531500;  // 005314E1 jnz 0x00531500
loc_005314E3:
    Push(c, 0x3F800000u);  // 005314E3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005314ED);  // 005314E8 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005314ED mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x9A4u)));  // 005314F3 mov al, byte ptr [ecx+0x9A4]
    c.esp = c.esp + 0x4u;  // 005314F9 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005314E3;  // 005314FE jz 0x005314E3
loc_00531500:
    Push(c, c.ecx);  // 00531500 push ecx
    c.eax = c.esp;  // 00531501 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00531503 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00531507 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0053150E);  // 00531509 call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 0053150E mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00531512 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00531515 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053151C pop esi
    c.esp = c.esp + 0x14u;  // 0053151D add esp, 0x14
    return Ret(c);  // 00531520 ret
}

// BroLvl_kasserine_WaitLoop_532980 (00532980): a piece of FUN_005326b0 (+0x2D0); calls Scr_Wait; the script interface's 0x922188, 0x9226F8; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_WaitLoop_532980(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E04u);  // 00532980 mov eax, [0x00921E04]
    c.esp = c.esp - 0x18u;  // 00532985 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 0053298A push esi
    if (ua != 0) {  // 0053298B jz 0x00532992
        c.eax = c.eax + 0x4u;  // 0053298D add eax, 0x04
        goto loc_00532994;  // 00532990 jmp 0x00532994
    }
    c.eax = 0u;  // 00532992 xor eax, eax
loc_00532994:
    c.eax = R32(c.eax);  // 00532994 mov eax, [eax]
    Push(c, 0x6F5F7F2Au);  // 00532996 push 0x6F5F7F2A
    Push(c, c.eax);  // 0053299B push eax
    CallAt(c, R32(0x922188u), 0x005329A2);  // 0053299C call [0x00922188]
    c.esi = R32(c.esp + 0x28u);  // 005329A2 mov esi, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005329A6 add esp, 0x08
    c.esp = c.esp;  // 005329A9 lea esp, [esp]
loc_005329B0:
    c.xmm[0] = X86Xmm{};  // 005329B0 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ED9Cu));  // 005329B3 movss xmm1, dword ptr [0x0083ED9C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005329BB movss [esp+0x04], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005329C1 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EE3Cu));  // 005329C7 movss xmm0, dword ptr [0x0083EE3C]
    Push(c, 0x1u);  // 005329CF push 0x01
    c.eax = c.esp + 0x8u;  // 005329D1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005329D5 push eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005329D6 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x802494u));  // 005329DC movss xmm0, dword ptr [0x00802494]
    c.ecx = c.esp + 0x18u;  // 005329E4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005329E8 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005329E9 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 005329EF movss xmm0, dword ptr [0x007F5CFC]
    Push(c, c.esi);  // 005329F7 push esi
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 005329F8 movss [esp+0x18], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005329FE movss [esp+0x28], xmm0
    CallAt(c, R32(0x9226F8u), 0x00532A0A);  // 00532A04 call [0x009226F8]
    Push(c, 0x40000000u);  // 00532A0A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00532A14);  // 00532A0F call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00532A14 add esp, 0x14
    goto loc_005329B0;  // 00532A17 jmp 0x005329B0
}

// BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532B99 (00532B99): a piece of BroLvl_kasserine_MashCampDoors (+0x179); the texts rotatedone; calls ScrWait_NotifyName, Scr_Wait; the script interface's 0x9227B0, 0x922574, 0x922570; a loop; no return of its own (runs on or jumps on)
void BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532B99(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00532B99 lea esp, [esp]
loc_00532BA0:
    c.ecx = R32(0x921E04u);  // 00532BA0 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x928u)));  // 00532BA6 mov al, byte ptr [ecx+0x928]
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 00532BAE mov byte ptr [esp+0x2C], al
    if (ua == ub) goto loc_00532C2B;  // 00532BB2 jz 0x00532C2B
    ua = (c.eax & 0xFF);
    Push(c, 0x3E99999Au);  // 00532BB6 push 0x3E99999A
    Push(c, 0x0u);  // 00532BBB push 0x00
    Push(c, 0x3E99999Au);  // 00532BBD push 0x3E99999A
    if (ua != 0) {  // 00532BC2 jz 0x00532BEA
        c.edx = c.edi;  // 00532BC4 mov edx, edi
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x5Au));  // 00532BC6 imul edx, edx, 0x5A
        W32(c.esp + 0x24u, c.edx);  // 00532BC9 mov [esp+0x24], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00532BCD fild [esp+0x24]
        FstpF(c, c.esp + 0x24u);  // 00532BD1 fstp [esp+0x24]
        c.eax = R32(c.esp + 0x24u);  // 00532BD5 mov eax, [esp+0x24]
        Push(c, c.eax);  // 00532BD9 push eax
        Push(c, c.esi);  // 00532BDA push esi
        CallAt(c, R32(0x9227B0u), 0x00532BE1);  // 00532BDB call [0x009227B0]
        Push(c, c.esi);  // 00532BE1 push esi
        CallAt(c, R32(0x922574u), 0x00532BE8);  // 00532BE2 call [0x00922574]
        goto loc_00532C0E;  // 00532BE8 jmp 0x00532C0E
    }
    c.ecx = c.edi;  // 00532BEA mov ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0xFFFFFFA6u));  // 00532BEC imul ecx, ecx, 0xFFFFFFA6
    W32(c.esp + 0x24u, c.ecx);  // 00532BEF mov [esp+0x24], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00532BF3 fild [esp+0x24]
    FstpF(c, c.esp + 0x24u);  // 00532BF7 fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 00532BFB mov edx, [esp+0x24]
    Push(c, c.edx);  // 00532BFF push edx
    Push(c, c.esi);  // 00532C00 push esi
    CallAt(c, R32(0x9227B0u), 0x00532C07);  // 00532C01 call [0x009227B0]
    Push(c, c.esi);  // 00532C07 push esi
    CallAt(c, R32(0x922570u), 0x00532C0E);  // 00532C08 call [0x00922570]
loc_00532C0E:
    c.esp = c.esp + 0x18u;  // 00532C0E add esp, 0x18
    Push(c, 0x83ABC8u);  // 00532C11 push 0x83ABC8
    Push(c, c.ecx);  // 00532C16 push ecx
    c.eax = c.esp;  // 00532C17 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00532C19 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00532C1D mov [eax], esi
    CallAt(c, 0x0011E750, 0x00532C24);  // 00532C1F call 0x0011E750
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x34u)));  // 00532C24 mov bl, byte ptr [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00532C28 add esp, 0x08
loc_00532C2B:
    Push(c, 0x3E4CCCCDu);  // 00532C2B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00532C35);  // 00532C30 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00532C35 add esp, 0x04
    goto loc_00532BA0;  // 00532C38 jmp 0x00532BA0
}

// BroLvl_kasserine_WaitTill_534F00 (00534F00): the texts ev03_second_house_take_positions_trigger; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_kasserine_WaitTill_534F00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00534F00 push 0xFFFFFFFF
    Push(c, 0x349A3Eu);  // 00534F02 push 0x349A3E
    c.eax = R32(c.fs_base);  // 00534F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00534F0D push eax
    W32(c.fs_base, c.esp);  // 00534F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00534F15 sub esp, 0x08
    Push(c, c.esi);  // 00534F18 push esi
    Push(c, 0x802768u);  // 00534F19 push 0x802768
    c.ecx = c.esp + 0x8u;  // 00534F1E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00534F27);  // 00534F22 call 0x0011EB50
    Push(c, 0x0u);  // 00534F27 push 0x00
    Push(c, 0x0u);  // 00534F29 push 0x00
    Push(c, 0x0u);  // 00534F2B push 0x00
    c.eax = c.esp + 0x10u;  // 00534F2D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00534F31 push 0xD786B4C
    Push(c, c.eax);  // 00534F36 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00534F37 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00534F45);  // 00534F3F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00534F45 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00534F48 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00534F4C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00534F4E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00534F5B);  // 00534F56 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00534F5B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00534F60 push eax
    Push(c, c.ecx);  // 00534F61 push ecx
    c.eax = c.esp;  // 00534F62 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00534F64 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00534F68 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00534F6F);  // 00534F6A call 0x0011E570
    c.eax = R32(0x921E04u);  // 00534F6F mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00534F74 add esp, 0x08
    if (c.eax != 0) {  // 00534F79 jz 0x00534F80
        c.eax = c.eax + 0x4u;  // 00534F7B add eax, 0x04
        goto loc_00534F82;  // 00534F7E jmp 0x00534F82
    }
    c.eax = 0u;  // 00534F80 xor eax, eax
loc_00534F82:
    c.ecx = R32(c.eax);  // 00534F82 mov ecx, [eax]
    Push(c, 0x4CCCA06Eu);  // 00534F84 push 0x4CCCA06E
    Push(c, c.ecx);  // 00534F89 push ecx
    CallAt(c, R32(0x9221A4u), 0x00534F90);  // 00534F8A call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 00534F90 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00534F94 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 00534F97 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00534F9E pop esi
    c.esp = c.esp + 0x14u;  // 00534F9F add esp, 0x14
    return Ret(c);  // 00534FA2 ret
}

// BroLvl_kasserine_RunOn_536A80 (00536A80): the texts friendly_chain_4600, 4600; calls ScriptString_FromText, FUN_00531e10, ScriptString_Release; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasserine_RunOn_536A80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00536A80 push 0xFFFFFFFF
    Push(c, 0x349C0Cu);  // 00536A82 push 0x349C0C
    c.eax = R32(c.fs_base);  // 00536A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00536A8D push eax
    W32(c.fs_base, c.esp);  // 00536A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00536A95 sub esp, 0x0C
    Push(c, c.esi);  // 00536A98 push esi
    Push(c, 0x802A50u);  // 00536A99 push 0x802A50
    c.ecx = c.esp + 0x8u;  // 00536A9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00536AA7);  // 00536AA2 call 0x0011EB50
    Push(c, c.ecx);  // 00536AA7 push ecx
    c.ecx = c.esp;  // 00536AA8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00536AAA mov [esp+0x0C], esp
    Push(c, 0x802A48u);  // 00536AAE push 0x802A48
    W32(c.esp + 0x20u, 0x0u);  // 00536AB3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00536AC0);  // 00536ABB call 0x0011EB50
    Push(c, c.ecx);  // 00536AC0 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00536AC1 mov [esp+0x14], esp
    c.esi = c.esp;  // 00536AC5 mov esi, esp
    Push(c, 0x0u);  // 00536AC7 push 0x00
    Push(c, 0x0u);  // 00536AC9 push 0x00
    Push(c, 0x0u);  // 00536ACB push 0x00
    c.eax = c.esp + 0x18u;  // 00536ACD lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00536AD1 push 0xD786B4C
    Push(c, c.eax);  // 00536AD6 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00536AD7 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00536AE2);  // 00536ADC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00536AE2 add esp, 0x14
    W32(c.esi, c.eax);  // 00536AE5 mov [esi], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00536AE7 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x00531E10, 0x00536AF1);  // 00536AEC call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00536AF1 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00536AF4 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00536AF8 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00536B05);  // 00536B00 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00536B05 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00536B09 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00536B10 pop esi
    c.esp = c.esp + 0x18u;  // 00536B11 add esp, 0x18
    return Ret(c);  // 00536B14 ret
}

// BroLvl_kasserine_WaitTill_5393B0 (005393B0): calls Scr_WaitTill, ScriptString_Copy, BroLvl_kasserine_FriendlyChainNode, ScriptString_Release; an SEH frame
void BroLvl_kasserine_WaitTill_5393B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005393B0 push 0xFFFFFFFF
    Push(c, 0x349DCEu);  // 005393B2 push 0x349DCE
    c.eax = R32(c.fs_base);  // 005393B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005393BD push eax
    W32(c.fs_base, c.esp);  // 005393BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005393C5 push ecx
    Push(c, c.esi);  // 005393C6 push esi
    c.eax = 0xE2A210CFu;  // 005393C7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005393CC push eax
    Push(c, c.ecx);  // 005393CD push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005393CE mov ecx, [esp+0x24]
    c.eax = c.esp;  // 005393D2 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 005393D4 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 005393DC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005393E0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005393E7);  // 005393E2 call 0x0011E570
    c.edx = R32(0x921E04u);  // 005393E7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x998u);  // 005393ED mov eax, [edx+0x998]
    c.esi = R32(c.esp + 0x28u);  // 005393F3 mov esi, [esp+0x28]
    c.ecx = 0u;  // 005393F7 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005393F9 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 005393FE setl cl
    c.eax = c.ecx;  // 00539401 mov eax, ecx
    if (c.eax != 0) {  // 00539405 jz 0x00539421
        Push(c, c.ecx);  // 00539407 push ecx
        c.edx = c.esp + 0x28u;  // 00539408 lea edx, [esp+0x28]
        c.ecx = c.esp;  // 0053940C mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0053940E mov [esp+0x20], esp
        Push(c, c.edx);  // 00539412 push edx
        CallAt(c, 0x0011D5E0, 0x00539418);  // 00539413 call 0x0011D5E0
        Push(c, c.esi);  // 00539418 push esi
        CallAt(c, 0x00535C50, 0x0053941E);  // 00539419 call 0x00535C50
        c.esp = c.esp + 0x8u;  // 0053941E add esp, 0x08
    }
    c.ecx = c.esp + 0x24u;  // 00539421 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00539425 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00539432);  // 0053942D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00539432 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00539436 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053943D pop esi
    c.esp = c.esp + 0x10u;  // 0053943E add esp, 0x10
    return Ret(c);  // 00539441 ret
}

// BroLvl_kasserine_WaitFramesLoop_5397B0 (005397B0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitFrames; the script interface's 0x922188; a loop
void BroLvl_kasserine_WaitFramesLoop_5397B0(X86Context& c) {
    Push(c, c.esi);  // 005397B0 push esi
    Push(c, c.edi);  // 005397B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 005397B2 mov edi, [esp+0x0C]
    Push(c, 0xF394BDFAu);  // 005397B6 push 0xF394BDFA
    Push(c, c.edi);  // 005397BB push edi
    CallAt(c, R32(0x922188u), 0x005397C2);  // 005397BC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005397C2 add esp, 0x08
loc_005397C5:
    Push(c, c.edi);  // 005397C5 push edi
    CallAt(c, 0x0011DB20, 0x005397CB);  // 005397C6 call 0x0011DB20
    c.esi = c.eax;  // 005397CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005397CD add esp, 0x04
    if (c.esi == 0) {  // 005397D2 jnz 0x005397D9
        c.esi = 0x922E94u;  // 005397D4 mov esi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005397D9 push 0x744FCCC2
    c.ecx = c.esi;  // 005397DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005397E5);  // 005397E0 call 0x0011DB70
    if (c.eax == 0) {  // 005397E7 jnz 0x00539803
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005397E9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 005397EE mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 005397F2 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005397F6 push ecx
        Push(c, 0x744FCCC2u);  // 005397F7 push 0x744FCCC2
        c.ecx = c.esi;  // 005397FC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00539803);  // 005397FE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 00539806 jnz 0x00539814
        Push(c, 0x0u);  // 00539808 push 0x00
        CallAt(c, 0x0011E540, 0x0053980F);  // 0053980A call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0053980F add esp, 0x04
        goto loc_005397C5;  // 00539812 jmp 0x005397C5
    }
    c.edi = Pop(c);  // 00539814 pop edi
    c.esi = Pop(c);  // 00539815 pop esi
    return Ret(c);  // 00539816 ret
}

// BroLvl_kasserine_WaitTill_545240 (00545240): calls Scr_AddThreadImport, Scr_WaitTill
void BroLvl_kasserine_WaitTill_545240(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00545240 mov eax, [0x00921E04]
    Push(c, c.ecx);  // 00545245 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00545246 mov ecx, [esp+0x08]
    W8(c.eax + 0x871u, uint8_t(0x0u));  // 0054524A mov byte ptr [eax+0x871], 0x00
    c.eax = c.esp;  // 00545251 mov eax, esp
    Push(c, 0x535FB0u);  // 00545253 push 0x535FB0
    Push(c, 0x0u);  // 00545258 push 0x00
    Push(c, 0x0u);  // 0054525A push 0x00
    Push(c, 0x0u);  // 0054525C push 0x00
    Push(c, 0x0u);  // 0054525E push 0x00
    W32(c.eax, c.ecx);  // 00545260 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00545267);  // 00545262 call 0x0011A910
    c.eax = R32(0x921E04u);  // 00545267 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054526C add esp, 0x18
    if (c.eax != 0) {  // 00545271 jz 0x00545278
        c.ecx = c.eax + 0x4u;  // 00545273 lea ecx, [eax+0x04]
        goto loc_0054527A;  // 00545276 jmp 0x0054527A
    }
    c.ecx = 0u;  // 00545278 xor ecx, ecx
loc_0054527A:
    c.edx = R32(c.ecx);  // 0054527A mov edx, [ecx]
    Push(c, c.ecx);  // 0054527C push ecx
    c.eax = c.esp;  // 0054527D mov eax, esp
    Push(c, 0x536000u);  // 0054527F push 0x536000
    Push(c, 0x0u);  // 00545284 push 0x00
    Push(c, 0x0u);  // 00545286 push 0x00
    Push(c, 0x0u);  // 00545288 push 0x00
    Push(c, 0x0u);  // 0054528A push 0x00
    W32(c.eax, c.edx);  // 0054528C mov [eax], edx
    CallAt(c, 0x0011A910, 0x00545293);  // 0054528E call 0x0011A910
    c.eax = R32(0x921E04u);  // 00545293 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00545298 add esp, 0x18
    if (c.eax != 0) {  // 0054529D jz 0x005452A4
        c.eax = c.eax + 0x4u;  // 0054529F add eax, 0x04
        goto loc_005452A6;  // 005452A2 jmp 0x005452A6
    }
    c.eax = 0u;  // 005452A4 xor eax, eax
loc_005452A6:
    c.eax = R32(c.eax);  // 005452A6 mov eax, [eax]
    c.ecx = 0xC5786C03u;  // 005452A8 mov ecx, 0xC5786C03
    Push(c, c.ecx);  // 005452AD push ecx
    Push(c, c.ecx);  // 005452AE push ecx
    c.ecx = c.esp;  // 005452AF mov ecx, esp
    W32(c.ecx, c.eax);  // 005452B1 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005452B8);  // 005452B3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005452B8 add esp, 0x08
    return Ret(c);  // 005452BB ret
}

// BroLvl_kasserine_RunOn_5496A0 (005496A0): a piece of FUN_00548590 (+0x1110); the texts 4250, 4300, 4350, 4400; calls ScriptString_FromText, FUN_00543320
void BroLvl_kasserine_RunOn_5496A0(X86Context& c) {
    Push(c, c.ecx);  // 005496A0 push ecx
    Push(c, c.ecx);  // 005496A1 push ecx
    c.ecx = c.esp;  // 005496A2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005496A4 mov [esp+0x04], esp
    Push(c, 0x803E7Cu);  // 005496A8 push 0x803E7C
    CallAt(c, 0x0011EB50, 0x005496B2);  // 005496AD call 0x0011EB50
    Push(c, c.ecx);  // 005496B2 push ecx
    c.eax = c.esp;  // 005496B3 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005496B5 mov [esp+0x08], esp
    W32(c.eax, 0x109Au);  // 005496B9 mov dword ptr [eax], 0x109A
    CallAt(c, 0x00543320, 0x005496C4);  // 005496BF call 0x00543320
    c.esp = c.esp + 0x4u;  // 005496C4 add esp, 0x04
    c.ecx = c.esp;  // 005496C7 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005496C9 mov [esp+0x04], esp
    Push(c, 0x803E74u);  // 005496CD push 0x803E74
    CallAt(c, 0x0011EB50, 0x005496D7);  // 005496D2 call 0x0011EB50
    Push(c, c.ecx);  // 005496D7 push ecx
    c.eax = c.esp;  // 005496D8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005496DA mov [esp+0x08], esp
    W32(c.eax, 0x10CCu);  // 005496DE mov dword ptr [eax], 0x10CC
    CallAt(c, 0x00543320, 0x005496E9);  // 005496E4 call 0x00543320
    c.esp = c.esp + 0x4u;  // 005496E9 add esp, 0x04
    c.ecx = c.esp;  // 005496EC mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005496EE mov [esp+0x04], esp
    Push(c, 0x803E6Cu);  // 005496F2 push 0x803E6C
    CallAt(c, 0x0011EB50, 0x005496FC);  // 005496F7 call 0x0011EB50
    Push(c, c.ecx);  // 005496FC push ecx
    c.eax = c.esp;  // 005496FD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005496FF mov [esp+0x08], esp
    W32(c.eax, 0x10FEu);  // 00549703 mov dword ptr [eax], 0x10FE
    CallAt(c, 0x00543320, 0x0054970E);  // 00549709 call 0x00543320
    c.esp = c.esp + 0x4u;  // 0054970E add esp, 0x04
    c.ecx = c.esp;  // 00549711 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00549713 mov [esp+0x04], esp
    Push(c, 0x803E64u);  // 00549717 push 0x803E64
    CallAt(c, 0x0011EB50, 0x00549721);  // 0054971C call 0x0011EB50
    Push(c, c.ecx);  // 00549721 push ecx
    c.eax = c.esp;  // 00549722 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00549724 mov [esp+0x08], esp
    W32(c.eax, 0x1130u);  // 00549728 mov dword ptr [eax], 0x1130
    CallAt(c, 0x00543320, 0x00549733);  // 0054972E call 0x00543320
    c.esp = c.esp + 0xCu;  // 00549733 add esp, 0x0C
    return Ret(c);  // 00549736 ret
}

// BroLvl_kassrine_Event4Supply_WaitTill_535CF0 (00535CF0): a piece of BroLvl_oran_Event4Supply (+0x450); calls Scr_WaitTill; the script interface's 0x922188, 0x9221A4 (the same code as BroLvl_oran_Event4Supply_WaitTill_46E770, 0x0046E770, of ORAN)
void BroLvl_kassrine_Event4Supply_WaitTill_535CF0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00535CF0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00535CF7 jz 0x00535CFE
        c.eax = c.eax + 0x4u;  // 00535CF9 add eax, 0x04
        goto loc_00535D00;  // 00535CFC jmp 0x00535D00
    }
    c.eax = 0u;  // 00535CFE xor eax, eax
loc_00535D00:
    c.eax = R32(c.eax);  // 00535D00 mov eax, [eax]
    Push(c, 0x83DB64C4u);  // 00535D02 push 0x83DB64C4
    Push(c, c.eax);  // 00535D07 push eax
    CallAt(c, R32(0x922188u), 0x00535D0E);  // 00535D08 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00535D0E add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00535D11 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00535D16 push eax
    Push(c, c.ecx);  // 00535D17 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00535D18 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00535D1C mov eax, esp
    W32(c.eax, c.ecx);  // 00535D1E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00535D25);  // 00535D20 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00535D25 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00535D2A add esp, 0x08
    if (c.eax != 0) {  // 00535D2F jz 0x00535D47
        c.edx = R32(c.eax + 0x4u);  // 00535D31 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00535D34 add eax, 0x04
        Push(c, 0x83DB64C4u);  // 00535D37 push 0x83DB64C4
        Push(c, c.edx);  // 00535D3C push edx
        CallAt(c, R32(0x9221A4u), 0x00535D43);  // 00535D3D call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00535D43 add esp, 0x08
        return Ret(c);  // 00535D46 ret
    }
    c.eax = 0u;  // 00535D47 xor eax, eax
    c.edx = R32(c.eax);  // 00535D49 mov edx, [eax]
    Push(c, 0x83DB64C4u);  // 00535D4B push 0x83DB64C4
    Push(c, c.edx);  // 00535D50 push edx
    CallAt(c, R32(0x9221A4u), 0x00535D57);  // 00535D51 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00535D57 add esp, 0x08
    return Ret(c);  // 00535D5A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0053148A) { decomp::BroLvl_kasserine_WaitLoop_53148A(ctx); }
DECOMP_FUNC(00532980) { decomp::BroLvl_kasserine_WaitLoop_532980(ctx); }
DECOMP_FUNC(00532B99) { decomp::BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532B99(ctx); }
DECOMP_FUNC(00534F00) { decomp::BroLvl_kasserine_WaitTill_534F00(ctx); }
DECOMP_FUNC(00536A80) { decomp::BroLvl_kasserine_RunOn_536A80(ctx); }
DECOMP_FUNC(005393B0) { decomp::BroLvl_kasserine_WaitTill_5393B0(ctx); }
DECOMP_FUNC(005397B0) { decomp::BroLvl_kasserine_WaitFramesLoop_5397B0(ctx); }
DECOMP_FUNC(00545240) { decomp::BroLvl_kasserine_WaitTill_545240(ctx); }
DECOMP_FUNC(005496A0) { decomp::BroLvl_kasserine_RunOn_5496A0(ctx); }
DECOMP_FUNC(00535CF0) { decomp::BroLvl_kassrine_Event4Supply_WaitTill_535CF0(ctx); }
