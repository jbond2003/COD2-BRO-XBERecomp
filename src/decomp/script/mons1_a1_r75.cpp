// script / MONS1 mission section, agent 1 round 75: mons1 level script functions (one per code shape; the functions of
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_mons1_WaitLoop_6D34E0 (006D34E0): a piece of FUN_006d3490 (+0x50); the texts r_zfar; calls Scr_Wait; the script interface's 0x9223C4, 0x922A08, 0x922A10, 0x9222EC; a loop
void BroLvl_mons1_WaitLoop_6D34E0(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 006D34E0 sub esp, 0x14
    c.eax = R32(0x921FDCu);  // 006D34E3 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(c.eax + 0x8ACu));  // 006D34E8 movss xmm0, dword ptr [eax+0x8AC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x9B0u);  // 006D34F0 subss xmm0, [eax+0x9B0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDC8u));  // 006D34F8 mulss xmm0, [0x0083EDC8]
    Push(c, c.esi);  // 006D3500 push esi
    c.esi = R32(c.eax + 0x8ACu);  // 006D3501 mov esi, [eax+0x8AC]
    W32(c.esp + 0x4u, c.esi);  // 006D3507 mov [esp+0x04], esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006D350B movss [esp+0x10], xmm0
    CallAt(c, R32(0x9223C4u), 0x006D3517);  // 006D3511 call [0x009223C4]
    goto loc_006D3520;  // 006D3517 jmp 0x006D3520
loc_006D3520:
    c.ecx = R32(0x921FDCu);  // 006D3520 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9B0u);  // 006D3526 mov eax, [ecx+0x9B0]
    W32(c.esp + 0x8u, c.esi);  // 006D352C mov [esp+0x08], esi
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 006D3530 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.eax);  // 006D3536 mov [esp+0x0C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 006D353F jbe 0x006D3548
        c.eax = 0x1u;  // 006D3541 mov eax, 0x01
        goto loc_006D354A;  // 006D3546 jmp 0x006D354A
    }
    c.eax = 0u;  // 006D3548 xor eax, eax
loc_006D354A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006D354A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006D3555 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006D3559 jnp 0x006D35AE
        x87_push(c, double(F(c.esp + 0x4u)));  // 006D355B fld [esp+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D355F fsub [esp+0x10]
        FstpF(c, c.esp + 0x14u);  // 006D3563 fstp [esp+0x14]
        c.esi = R32(c.esp + 0x14u);  // 006D3567 mov esi, [esp+0x14]
        Push(c, c.esi);  // 006D356B push esi
        Push(c, 0x44160000u);  // 006D356C push 0x44160000
        CallAt(c, R32(0x922A08u), 0x006D3577);  // 006D3571 call [0x00922A08]
        Push(c, 0x3E6872B0u);  // 006D3577 push 0x3E6872B0
        Push(c, 0x3E90624Eu);  // 006D357C push 0x3E90624E
        Push(c, 0x3EBEF9DBu);  // 006D3581 push 0x3EBEF9DB
        CallAt(c, R32(0x922A10u), 0x006D358C);  // 006D3586 call [0x00922A10]
        Push(c, c.esi);  // 006D358C push esi
        Push(c, 0x83C34Cu);  // 006D358D push 0x83C34C
        CallAt(c, R32(0x9222ECu), 0x006D3598);  // 006D3592 call [0x009222EC]
        Push(c, 0x3E800000u);  // 006D3598 push 0x3E800000
        W32(c.esp + 0x24u, c.esi);  // 006D359D mov [esp+0x24], esi
        CallAt(c, 0x0011E4F0, 0x006D35A6);  // 006D35A1 call 0x0011E4F0
        c.esp = c.esp + 0x20u;  // 006D35A6 add esp, 0x20
        goto loc_006D3520;  // 006D35A9 jmp 0x006D3520
    }
    c.ecx = R32(c.ecx + 0x9B0u);  // 006D35AE mov ecx, [ecx+0x9B0]
    Push(c, c.ecx);  // 006D35B4 push ecx
    Push(c, 0x44160000u);  // 006D35B5 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x006D35C0);  // 006D35BA call [0x00922A08]
    Push(c, 0x3E6872B0u);  // 006D35C0 push 0x3E6872B0
    Push(c, 0x3E90624Eu);  // 006D35C5 push 0x3E90624E
    Push(c, 0x3EBEF9DBu);  // 006D35CA push 0x3EBEF9DB
    CallAt(c, R32(0x922A10u), 0x006D35D5);  // 006D35CF call [0x00922A10]
    c.edx = R32(0x921FDCu);  // 006D35D5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9B0u);  // 006D35DB mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 006D35E1 push eax
    Push(c, 0x83C34Cu);  // 006D35E2 push 0x83C34C
    CallAt(c, R32(0x9222ECu), 0x006D35ED);  // 006D35E7 call [0x009222EC]
    c.esp = c.esp + 0x1Cu;  // 006D35ED add esp, 0x1C
    c.esi = Pop(c);  // 006D35F0 pop esi
    c.esp = c.esp + 0x14u;  // 006D35F1 add esp, 0x14
    return Ret(c);  // 006D35F4 ret
}

// BroLvl_mons1_WaitLoop_6D3519 (006D3519): a piece of FUN_006d3490 (+0x89); the texts r_zfar; calls Scr_Wait; the script interface's 0x922A08, 0x922A10, 0x9222EC; a loop
void BroLvl_mons1_WaitLoop_6D3519(X86Context& c) {
    c.esp = c.esp;  // 006D3519 lea esp, [esp]
loc_006D3520:
    c.ecx = R32(0x921FDCu);  // 006D3520 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9B0u);  // 006D3526 mov eax, [ecx+0x9B0]
    W32(c.esp + 0x8u, c.esi);  // 006D352C mov [esp+0x08], esi
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 006D3530 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.eax);  // 006D3536 mov [esp+0x0C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 006D353F jbe 0x006D3548
        c.eax = 0x1u;  // 006D3541 mov eax, 0x01
        goto loc_006D354A;  // 006D3546 jmp 0x006D354A
    }
    c.eax = 0u;  // 006D3548 xor eax, eax
loc_006D354A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006D354A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006D3555 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006D3559 jnp 0x006D35AE
        x87_push(c, double(F(c.esp + 0x4u)));  // 006D355B fld [esp+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006D355F fsub [esp+0x10]
        FstpF(c, c.esp + 0x14u);  // 006D3563 fstp [esp+0x14]
        c.esi = R32(c.esp + 0x14u);  // 006D3567 mov esi, [esp+0x14]
        Push(c, c.esi);  // 006D356B push esi
        Push(c, 0x44160000u);  // 006D356C push 0x44160000
        CallAt(c, R32(0x922A08u), 0x006D3577);  // 006D3571 call [0x00922A08]
        Push(c, 0x3E6872B0u);  // 006D3577 push 0x3E6872B0
        Push(c, 0x3E90624Eu);  // 006D357C push 0x3E90624E
        Push(c, 0x3EBEF9DBu);  // 006D3581 push 0x3EBEF9DB
        CallAt(c, R32(0x922A10u), 0x006D358C);  // 006D3586 call [0x00922A10]
        Push(c, c.esi);  // 006D358C push esi
        Push(c, 0x83C34Cu);  // 006D358D push 0x83C34C
        CallAt(c, R32(0x9222ECu), 0x006D3598);  // 006D3592 call [0x009222EC]
        Push(c, 0x3E800000u);  // 006D3598 push 0x3E800000
        W32(c.esp + 0x24u, c.esi);  // 006D359D mov [esp+0x24], esi
        CallAt(c, 0x0011E4F0, 0x006D35A6);  // 006D35A1 call 0x0011E4F0
        c.esp = c.esp + 0x20u;  // 006D35A6 add esp, 0x20
        goto loc_006D3520;  // 006D35A9 jmp 0x006D3520
    }
    c.ecx = R32(c.ecx + 0x9B0u);  // 006D35AE mov ecx, [ecx+0x9B0]
    Push(c, c.ecx);  // 006D35B4 push ecx
    Push(c, 0x44160000u);  // 006D35B5 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x006D35C0);  // 006D35BA call [0x00922A08]
    Push(c, 0x3E6872B0u);  // 006D35C0 push 0x3E6872B0
    Push(c, 0x3E90624Eu);  // 006D35C5 push 0x3E90624E
    Push(c, 0x3EBEF9DBu);  // 006D35CA push 0x3EBEF9DB
    CallAt(c, R32(0x922A10u), 0x006D35D5);  // 006D35CF call [0x00922A10]
    c.edx = R32(0x921FDCu);  // 006D35D5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9B0u);  // 006D35DB mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 006D35E1 push eax
    Push(c, 0x83C34Cu);  // 006D35E2 push 0x83C34C
    CallAt(c, R32(0x9222ECu), 0x006D35ED);  // 006D35E7 call [0x009222EC]
    c.esp = c.esp + 0x1Cu;  // 006D35ED add esp, 0x1C
    c.esi = Pop(c);  // 006D35F0 pop esi
    c.esp = c.esp + 0x14u;  // 006D35F1 add esp, 0x14
    return Ret(c);  // 006D35F4 ret
}

// BroLvl_mons1_WaitTill_6D58A0 (006D58A0): the texts MON_E11L07_KEL_HawkMEDIC; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C, 0x9221A4; an SEH frame
void BroLvl_mons1_WaitTill_6D58A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D58A0 push 0xFFFFFFFF
    Push(c, 0x35FADBu);  // 006D58A2 push 0x35FADB
    c.eax = R32(c.fs_base);  // 006D58A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D58AD push eax
    W32(c.fs_base, c.esp);  // 006D58AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D58B5 push ecx
    Push(c, c.esi);  // 006D58B6 push esi
    c.esi = R32(c.esp + 0x18u);  // 006D58B7 mov esi, [esp+0x18]
    c.eax = 0xD2E602ECu;  // 006D58BB mov eax, 0xD2E602EC
    Push(c, c.eax);  // 006D58C0 push eax
    Push(c, c.ecx);  // 006D58C1 push ecx
    c.eax = c.esp;  // 006D58C2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D58C4 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006D58C8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D58CF);  // 006D58CA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006D58CF add esp, 0x08
    Push(c, 0x819F44u);  // 006D58D2 push 0x819F44
    c.ecx = c.esp + 0x1Cu;  // 006D58D7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006D58E0);  // 006D58DB call 0x0011EB50
    Push(c, 0x0u);  // 006D58E0 push 0x00
    Push(c, 0xCBB3B1A5u);  // 006D58E2 push 0xCBB3B1A5
    c.eax = c.esp + 0x20u;  // 006D58E7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006D58EB push eax
    Push(c, c.esi);  // 006D58EC push esi
    W32(c.esp + 0x20u, 0x0u);  // 006D58ED mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x006D58FB);  // 006D58F5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006D58FB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006D58FE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006D5902 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D590F);  // 006D590A call 0x0011D640
    c.eax = 0xCBB3B1A5u;  // 006D590F mov eax, 0xCBB3B1A5
    Push(c, c.eax);  // 006D5914 push eax
    Push(c, c.ecx);  // 006D5915 push ecx
    c.eax = c.esp;  // 006D5916 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D5918 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006D591C mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D5923);  // 006D591E call 0x0011E570
    c.eax = R32(0x921FDCu);  // 006D5923 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006D5928 add esp, 0x08
    if (c.eax != 0) {  // 006D592D jz 0x006D5934
        c.eax = c.eax + 0x4u;  // 006D592F add eax, 0x04
        goto loc_006D5936;  // 006D5932 jmp 0x006D5936
    }
    c.eax = 0u;  // 006D5934 xor eax, eax
loc_006D5936:
    c.ecx = R32(c.eax);  // 006D5936 mov ecx, [eax]
    Push(c, 0x3CB2CB7Fu);  // 006D5938 push 0x3CB2CB7F
    Push(c, c.ecx);  // 006D593D push ecx
    CallAt(c, R32(0x9221A4u), 0x006D5944);  // 006D593E call [0x009221A4]
    c.ecx = R32(c.esp + 0x10u);  // 006D5944 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 006D5948 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006D594B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D5952 pop esi
    c.esp = c.esp + 0x10u;  // 006D5953 add esp, 0x10
    return Ret(c);  // 006D5956 ret
}

// BroLvl_mons1_WaitLoop_6DAC00 (006DAC00): the texts BG_Mons_4_Battle, BG_MX_MON_Ending; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922308, 0x92230C; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_6DAC00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DAC00 push 0xFFFFFFFF
    Push(c, 0x35FE66u);  // 006DAC02 push 0x35FE66
    c.eax = R32(c.fs_base);  // 006DAC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DAC0D push eax
    W32(c.fs_base, c.esp);  // 006DAC0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006DAC15 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 006DAC16 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_006DAC95;  // 006DAC1C jz 0x006DAC95
    Push(c, 0x81A464u);  // 006DAC1E push 0x81A464
    c.ecx = c.esp + 0x1Cu;  // 006DAC23 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006DAC2C);  // 006DAC27 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006DAC2C lea eax, [esp+0x18]
    Push(c, c.eax);  // 006DAC30 push eax
    W32(c.esp + 0x10u, 0x0u);  // 006DAC31 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x006DAC3F);  // 006DAC39 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006DAC3F add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006DAC42 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006DAC46 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DAC53);  // 006DAC4E call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 006DAC53 mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x971u)));  // 006DAC59 mov al, byte ptr [ecx+0x971]
    if ((c.eax & 0xFF) != 0) goto loc_006DAC80;  // 006DAC61 jnz 0x006DAC80
loc_006DAC63:
    Push(c, 0x3DCCCCCDu);  // 006DAC63 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DAC6D);  // 006DAC68 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 006DAC6D mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x971u)));  // 006DAC73 mov al, byte ptr [edx+0x971]
    c.esp = c.esp + 0x4u;  // 006DAC79 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006DAC63;  // 006DAC7E jz 0x006DAC63
loc_006DAC80:
    Push(c, 0x0u);  // 006DAC80 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006DAC88);  // 006DAC82 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006DAC88 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DAC92);  // 006DAC8D call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006DAC92 add esp, 0x08
loc_006DAC95:
    Push(c, 0x81A478u);  // 006DAC95 push 0x81A478
    c.ecx = c.esp + 0x4u;  // 006DAC9A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DACA3);  // 006DAC9E call 0x0011EB50
    c.eax = c.esp;  // 006DACA3 lea eax, [esp]
    Push(c, c.eax);  // 006DACA6 push eax
    W32(c.esp + 0x10u, 0x1u);  // 006DACA7 mov dword ptr [esp+0x10], 0x01
    CallAt(c, R32(0x922308u), 0x006DACB5);  // 006DACAF call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006DACB5 add esp, 0x04
    c.ecx = c.esp;  // 006DACB8 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006DACBB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DACC8);  // 006DACC3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006DACC8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006DACCC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006DACD3 add esp, 0x10
    return Ret(c);  // 006DACD6 ret
}

// BroLvl_mons1_Wait_6DBDB0 (006DBDB0): the texts MON_E05L12_KEL_TheresMore, MON_E05L11_BLO_TheyreFlan; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_Wait_6DBDB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DBDB0 push 0xFFFFFFFF
    Push(c, 0x35FF36u);  // 006DBDB2 push 0x35FF36
    c.eax = R32(c.fs_base);  // 006DBDB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DBDBD push eax
    W32(c.fs_base, c.esp);  // 006DBDBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DBDC5 sub esp, 0x08
    Push(c, 0x41200000u);  // 006DBDC8 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006DBDD2);  // 006DBDCD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DBDD2 add esp, 0x04
    Push(c, 0x81A4E4u);  // 006DBDD5 push 0x81A4E4
    c.ecx = c.esp + 0x4u;  // 006DBDDA lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006DBDE3);  // 006DBDDE call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DBDE3 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x858u);  // 006DBDE8 mov eax, [eax+0x858]
    Push(c, 0x0u);  // 006DBDEE push 0x00
    Push(c, 0x0u);  // 006DBDF0 push 0x00
    c.ecx = c.esp + 0x8u;  // 006DBDF2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DBDF6 push ecx
    Push(c, c.eax);  // 006DBDF7 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006DBDF8 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x006DBE06);  // 006DBE00 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DBE06 add esp, 0x10
    c.ecx = c.esp;  // 006DBE09 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DBE0C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DBE19);  // 006DBE14 call 0x0011D640
    Push(c, 0x40000000u);  // 006DBE19 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DBE23);  // 006DBE1E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DBE23 add esp, 0x04
    Push(c, 0x81A4C8u);  // 006DBE26 push 0x81A4C8
    c.ecx = c.esp + 0x8u;  // 006DBE2B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DBE34);  // 006DBE2F call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006DBE34 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9FCu);  // 006DBE3A mov eax, [edx+0x9FC]
    Push(c, 0x0u);  // 006DBE40 push 0x00
    Push(c, 0x0u);  // 006DBE42 push 0x00
    c.ecx = c.esp + 0xCu;  // 006DBE44 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DBE48 push ecx
    Push(c, c.eax);  // 006DBE49 push eax
    W32(c.esp + 0x20u, 0x1u);  // 006DBE4A mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x006DBE58);  // 006DBE52 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006DBE58 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DBE5B lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DBE5F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DBE6C);  // 006DBE67 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006DBE6C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006DBE70 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006DBE77 add esp, 0x14
    return Ret(c);  // 006DBE7A ret
}

// BroLvl_mons1_RunOn_6DF450 (006DF450): the texts targetname; calls ScriptString_FromText, ScriptString_Release, FUN_006df3e0; the script interface's 0x9221C4, 0x9221CC; an SEH frame
void BroLvl_mons1_RunOn_6DF450(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DF450 push 0xFFFFFFFF
    Push(c, 0x36034Fu);  // 006DF452 push 0x36034F
    c.eax = R32(c.fs_base);  // 006DF457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DF45D push eax
    W32(c.fs_base, c.esp);  // 006DF45E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DF465 sub esp, 0x08
    Push(c, c.esi);  // 006DF468 push esi
    Push(c, c.edi);  // 006DF469 push edi
    Push(c, 0x0u);  // 006DF46A push 0x00
    Push(c, 0x0u);  // 006DF46C push 0x00
    Push(c, 0x0u);  // 006DF46E push 0x00
    c.eax = c.esp + 0x2Cu;  // 006DF470 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 006DF474 push 0xD786B4C
    Push(c, c.eax);  // 006DF479 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006DF47A mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006DF488);  // 006DF482 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DF488 add esp, 0x14
    Push(c, 0x82DDA8u);  // 006DF48B push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 006DF490 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006DF494 mov edi, eax
    CallAt(c, 0x0011EB50, 0x006DF49B);  // 006DF496 call 0x0011EB50
    Push(c, 0x0u);  // 006DF49B push 0x00
    Push(c, 0x0u);  // 006DF49D push 0x00
    c.ecx = c.esp + 0x10u;  // 006DF49F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DF4A3 push ecx
    c.edx = c.esp + 0x30u;  // 006DF4A4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006DF4A8 push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006DF4A9 mov byte ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221CCu), 0x006DF4B4);  // 006DF4AE call [0x009221CC]
    c.esi = c.eax;  // 006DF4B4 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006DF4B6 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006DF4BC jnz 0x006DF4C0
        c.esi = 0u;  // 006DF4BE xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 006DF4C0 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 006DF4C4 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x006DF4CE);  // 006DF4C9 call 0x0011D640
    Push(c, c.esi);  // 006DF4CE push esi
    Push(c, c.ecx);  // 006DF4CF push ecx
    c.eax = c.esp;  // 006DF4D0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006DF4D2 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 006DF4D6 mov [eax], edi
    CallAt(c, 0x006DF3E0, 0x006DF4DD);  // 006DF4D8 call 0x006DF3E0
    c.esp = c.esp + 0x8u;  // 006DF4DD add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006DF4E0 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006DF4E4 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006DF4EE);  // 006DF4E9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006DF4EE lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006DF4F2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DF4FF);  // 006DF4FA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006DF4FF mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006DF503 pop edi
    W32(c.fs_base, c.ecx);  // 006DF504 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DF50B pop esi
    c.esp = c.esp + 0x14u;  // 006DF50C add esp, 0x14
    return Ret(c);  // 006DF50F ret
}

// BroLvl_mons1_RunOn_6E28C0 (006E28C0): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame
void BroLvl_mons1_RunOn_6E28C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E28C0 push 0xFFFFFFFF
    Push(c, 0x3605F7u);  // 006E28C2 push 0x3605F7
    c.eax = R32(c.fs_base);  // 006E28C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E28CD push eax
    W32(c.fs_base, c.esp);  // 006E28CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006E28D5 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 006E28D8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 006E28E0 movss [esp], xmm0
    c.eax = R32(c.esp);  // 006E28E5 mov eax, [esp]
    LoadSS(c, 0, R32(0x922EB8u));  // 006E28E8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 006E28F0 push eax
    c.eax = R32(0x922EB4u);  // 006E28F1 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 006E28F6 push eax
    Push(c, c.eax);  // 006E28F7 push eax
    c.esp = c.esp - 0xCu;  // 006E28F8 sub esp, 0x0C
    c.ecx = c.esp;  // 006E28FB mov ecx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006E28FD movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 006E2903 mov edx, [esp+0x1C]
    W32(c.ecx, c.edx);  // 006E2907 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006E2909 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 006E290F mov eax, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 006E2913 mov [ecx+0x04], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006E2916 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 006E291C mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006E2920 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006E2921 mov [ecx+0x08], edx
    c.eax = c.esp + 0x4Cu;  // 006E2924 lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 006E2928 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E292A mov [esp+0x1C], esp
    Push(c, c.eax);  // 006E292E push eax
    W32(c.esp + 0x38u, 0x0u);  // 006E292F mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x006E293C);  // 006E2937 call 0x0011D5E0
    c.edx = R32(c.esp + 0x40u);  // 006E293C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 006E2940 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 006E2944 sub esp, 0x0C
    c.ecx = c.esp;  // 006E2947 mov ecx, esp
    W32(c.ecx, c.edx);  // 006E2949 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 006E294B mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 006E294F mov [ecx+0x04], eax
    Push(c, c.ecx);  // 006E2952 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006E2953 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x4Cu);  // 006E2956 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 006E295A mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006E295C mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 006E2960 mov [eax], ecx
    CallAt(c, 0x006DAF10, 0x006E2967);  // 006E2962 call 0x006DAF10
    c.esp = c.esp + 0x2Cu;  // 006E2967 add esp, 0x2C
    c.ecx = c.esp + 0x30u;  // 006E296A lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006E296E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E297B);  // 006E2976 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006E297B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006E297F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006E2986 add esp, 0x1C
    return Ret(c);  // 006E2989 ret
}

// BroLvl_mons1_RunOn_6E2990 (006E2990): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame
void BroLvl_mons1_RunOn_6E2990(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E2990 push 0xFFFFFFFF
    Push(c, 0x360609u);  // 006E2992 push 0x360609
    c.eax = R32(c.fs_base);  // 006E2997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E299D push eax
    W32(c.fs_base, c.esp);  // 006E299E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E29A5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 006E29A6 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x28u);  // 006E29AE mov edx, [esp+0x28]
    W32(c.esp, c.xmm[0].u[0]);  // 006E29B2 movss [esp], xmm0
    c.eax = R32(c.esp);  // 006E29B7 mov eax, [esp]
    Push(c, c.eax);  // 006E29BA push eax
    c.eax = R32(0x922EB4u);  // 006E29BB mov eax, [0x00922EB4]
    Push(c, c.eax);  // 006E29C0 push eax
    Push(c, c.eax);  // 006E29C1 push eax
    c.eax = R32(c.esp + 0x38u);  // 006E29C2 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E29C6 sub esp, 0x0C
    c.ecx = c.esp;  // 006E29C9 mov ecx, esp
    W32(c.ecx, c.edx);  // 006E29CB mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 006E29CD mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 006E29D1 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 006E29D4 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006E29D5 mov [ecx+0x08], edx
    c.eax = c.esp + 0x40u;  // 006E29D8 lea eax, [esp+0x40]
    c.ecx = c.esp;  // 006E29DC mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006E29DE mov [esp+0x44], esp
    Push(c, c.eax);  // 006E29E2 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006E29E3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x006E29F0);  // 006E29EB call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 006E29F0 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 006E29F4 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E29F8 sub esp, 0x0C
    c.ecx = c.esp;  // 006E29FB mov ecx, esp
    W32(c.ecx, c.edx);  // 006E29FD mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 006E29FF mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 006E2A03 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 006E2A06 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006E2A07 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 006E2A0A mov ecx, [esp+0x40]
    c.eax = c.esp;  // 006E2A0E mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006E2A10 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006E2A14 mov [eax], ecx
    CallAt(c, 0x006DAF10, 0x006E2A1B);  // 006E2A16 call 0x006DAF10
    c.esp = c.esp + 0x2Cu;  // 006E2A1B add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 006E2A1E lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006E2A22 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E2A2F);  // 006E2A2A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006E2A2F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006E2A33 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006E2A3A add esp, 0x10
    return Ret(c);  // 006E2A3D ret
}

// BroLvl_mons1_RunOn_6E2B00 (006E2B00): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame
void BroLvl_mons1_RunOn_6E2B00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E2B00 push 0xFFFFFFFF
    Push(c, 0x36062Du);  // 006E2B02 push 0x36062D
    c.eax = R32(c.fs_base);  // 006E2B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E2B0D push eax
    W32(c.fs_base, c.esp);  // 006E2B0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E2B15 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 006E2B16 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x38u);  // 006E2B1E mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 006E2B22 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 006E2B26 movss [esp], xmm0
    c.eax = R32(c.esp);  // 006E2B2B mov eax, [esp]
    Push(c, c.eax);  // 006E2B2E push eax
    Push(c, c.ecx);  // 006E2B2F push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006E2B30 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 006E2B34 push edx
    c.edx = R32(c.esp + 0x38u);  // 006E2B35 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E2B39 sub esp, 0x0C
    c.eax = c.esp;  // 006E2B3C mov eax, esp
    W32(c.eax, c.ecx);  // 006E2B3E mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 006E2B40 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 006E2B44 mov [eax+0x04], edx
    Push(c, c.ecx);  // 006E2B47 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E2B48 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 006E2B4B lea edx, [esp+0x40]
    c.ecx = c.esp;  // 006E2B4F mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 006E2B51 mov [esp+0x54], esp
    Push(c, c.edx);  // 006E2B55 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 006E2B56 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x006E2B63);  // 006E2B5E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 006E2B63 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 006E2B67 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 006E2B6B sub esp, 0x0C
    c.eax = c.esp;  // 006E2B6E mov eax, esp
    W32(c.eax, c.ecx);  // 006E2B70 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 006E2B72 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 006E2B76 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 006E2B79 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 006E2B7D push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E2B7E mov [eax+0x08], ecx
    c.eax = c.esp;  // 006E2B81 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 006E2B83 mov [esp+0x64], esp
    W32(c.eax, c.edx);  // 006E2B87 mov [eax], edx
    CallAt(c, 0x006DAF10, 0x006E2B8E);  // 006E2B89 call 0x006DAF10
    c.esp = c.esp + 0x2Cu;  // 006E2B8E add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 006E2B91 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006E2B95 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E2BA2);  // 006E2B9D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006E2BA2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006E2BA6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006E2BAD add esp, 0x10
    return Ret(c);  // 006E2BB0 ret
}

// BroLvl_mons1_RunOn_6F3110 (006F3110): calls Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, FUN_006eece0, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_mons1_RunOn_6F3110(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F3110 push 0xFFFFFFFF
    Push(c, 0x36170Eu);  // 006F3112 push 0x36170E
    c.eax = R32(c.fs_base);  // 006F3117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F311D push eax
    W32(c.fs_base, c.esp);  // 006F311E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006F3125 sub esp, 0x10
    Push(c, c.ebx);  // 006F3128 push ebx
    c.ebx = 0u;  // 006F3129 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006F312B mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006F312F mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006F3133 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006F3137 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 006F313B push ebx
    c.ecx = c.esp + 0xCu;  // 006F313C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F3140 push ecx
    c.eax = 0xD786B4Cu;  // 006F3141 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006F3146 push eax
    c.edx = c.esp + 0x34u;  // 006F3147 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006F314B push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006F314C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x006F3156);  // 006F3151 call 0x0011F5D0
    c.esp = c.esp + 0x4u;  // 006F3156 add esp, 0x04
    c.ecx = c.esp;  // 006F3159 mov ecx, esp
    c.eax = c.esp + 0x14u;  // 006F315B lea eax, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 006F315F mov [esp+0x10], esp
    Push(c, c.eax);  // 006F3163 push eax
    W32(c.ecx, c.ebx);  // 006F3164 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F3166 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F3169 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F3171);  // 006F316C call 0x0045C270
    Push(c, c.ecx);  // 006F3171 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006F3172 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006F3176 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006F3178 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006F317C mov [eax], ecx
    CallAt(c, 0x006EECE0, 0x006F3183);  // 006F317E call 0x006EECE0
    c.eax = R32(c.esp + 0x18u);  // 006F3183 mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 006F3187 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006F318C mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 006F3190 jz 0x006F319B
        Push(c, c.eax);  // 006F3192 push eax
        CallAt(c, 0x002F5E10, 0x006F3198);  // 006F3193 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F3198 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 006F319B lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006F319F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F31AC);  // 006F31A7 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006F31AC mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006F31B0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F31B7 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006F31B8 add esp, 0x1C
    return Ret(c);  // 006F31BB ret
}

// BroLvl_mons1_KickDoorSetup_WaitTillLoop_6FE190 (006FE190): a piece of BroLvl_mons1_KickDoorSetup (+0x710); the texts sound_done; calls ScrField_script_sound, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScriptString_Copy, Scr_HashName, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_KickDoorSetup_WaitTillLoop_6FE190(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006FE190 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006FE196 push 0xFFFFFFFF
    Push(c, 0x3621BCu);  // 006FE198 push 0x3621BC
    Push(c, c.eax);  // 006FE19D push eax
    W32(c.fs_base, c.esp);  // 006FE19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006FE1A5 sub esp, 0x0C
    Push(c, c.ebx);  // 006FE1A8 push ebx
    Push(c, c.esi);  // 006FE1A9 push esi
    c.esi = R32(c.esp + 0x24u);  // 006FE1AA mov esi, [esp+0x24]
    Push(c, c.edi);  // 006FE1AE push edi
    c.ebx = 0x4DCDBD16u;  // 006FE1AF mov ebx, 0x4DCDBD16
loc_006FE1B4:
    Push(c, c.ecx);  // 006FE1B4 push ecx
    c.eax = c.esp;  // 006FE1B5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006FE1B7 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006FE1BB mov [eax], esi
    CallAt(c, 0x00190700, 0x006FE1C2);  // 006FE1BD call 0x00190700
    Push(c, c.eax);  // 006FE1C2 push eax
    c.eax = c.esp + 0x18u;  // 006FE1C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FE1C7 push eax
    CallAt(c, 0x0011D8B0, 0x006FE1CD);  // 006FE1C8 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 006FE1CD mov ecx, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 006FE1D3 add esp, 0x0C
    Push(c, c.eax);  // 006FE1D6 push eax
    c.ecx = c.ecx + 0x8B4u;  // 006FE1D7 add ecx, 0x8B4
    CallAt(c, 0x00461120, 0x006FE1E2);  // 006FE1DD call 0x00461120
    Push(c, c.eax);  // 006FE1E2 push eax
    c.ecx = c.esp + 0x2Cu;  // 006FE1E3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5E0, 0x006FE1EC);  // 006FE1E7 call 0x0011D5E0
    c.edi = c.eax;  // 006FE1EC mov edi, eax
    c.ecx = c.esp + 0x14u;  // 006FE1EE lea ecx, [esp+0x14]
    Push(c, 0x808CC0u);  // 006FE1F2 push 0x808CC0
    Push(c, c.ecx);  // 006FE1F7 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 006FE1F8 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D890, 0x006FE205);  // 006FE200 call 0x0011D890
    c.eax = R32(c.eax);  // 006FE205 mov eax, [eax]
    Push(c, 0x0u);  // 006FE207 push 0x00
    Push(c, 0x0u);  // 006FE209 push 0x00
    Push(c, c.eax);  // 006FE20B push eax
    Push(c, c.edi);  // 006FE20C push edi
    Push(c, c.esi);  // 006FE20D push esi
    CallAt(c, R32(0x9221DCu), 0x006FE214);  // 006FE20E call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 006FE214 add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 006FE217 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006FE21B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FE228);  // 006FE223 call 0x0011D640
    Push(c, c.ebx);  // 006FE228 push ebx
    Push(c, c.ecx);  // 006FE229 push ecx
    c.eax = c.esp;  // 006FE22A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006FE22C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006FE230 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006FE237);  // 006FE232 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FE237 add esp, 0x08
    goto loc_006FE1B4;  // 006FE23A jmp 0x006FE1B4
}

// BroLvl_piano_lupo_RunOn_6FFBF0_MONS1 (006FFBF0): calls ScriptString_Copy, FUN_00642c70, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_RunOn_642E40, 0x00642E40, of PIANLUPO)
void BroLvl_piano_lupo_RunOn_6FFBF0_MONS1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006FFBF0 push 0xFFFFFFFF
    Push(c, 0x3623A0u);  // 006FFBF2 push 0x3623A0
    c.eax = R32(c.fs_base);  // 006FFBF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FFBFD push eax
    W32(c.fs_base, c.esp);  // 006FFBFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006FFC05 sub esp, 0x18
    c.edx = R32(c.esp + 0x30u);  // 006FFC08 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x83EB24u));  // 006FFC0C movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83ECE8u));  // 006FFC14 movss xmm1, dword ptr [0x0083ECE8]
    Push(c, c.edx);  // 006FFC1C push edx
    c.esp = c.esp - 0x18u;  // 006FFC1D sub esp, 0x18
    c.edx = c.esp;  // 006FFC20 mov edx, esp
    c.eax = 0x3u;  // 006FFC22 mov eax, 0x03
    W32(c.edx, c.eax);  // 006FFC27 mov [edx], eax
    c.ecx = 0xDu;  // 006FFC29 mov ecx, 0x0D
    W32(c.edx + 0x4u, c.ecx);  // 006FFC2E mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FFC31 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 006FFC37 mov eax, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 006FFC3B mov [edx+0x08], eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006FFC3E movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 006FFC44 movss xmm1, dword ptr [0x0083EBF8]
    c.ecx = R32(c.esp + 0x28u);  // 006FFC4C mov ecx, [esp+0x28]
    W32(c.edx + 0xCu, c.ecx);  // 006FFC50 mov [edx+0x0C], ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 006FFC53 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 006FFC59 mov eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FFC5D movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 006FFC63 mov ecx, [esp+0x30]
    W32(c.edx + 0x10u, c.eax);  // 006FFC67 mov [edx+0x10], eax
    Push(c, c.ecx);  // 006FFC6A push ecx
    W32(c.edx + 0x14u, c.ecx);  // 006FFC6B mov [edx+0x14], ecx
    c.edx = c.esp + 0x4Cu;  // 006FFC6E lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 006FFC72 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 006FFC74 mov [esp+0x50], esp
    Push(c, c.edx);  // 006FFC78 push edx
    W32(c.esp + 0x44u, 0x0u);  // 006FFC79 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x006FFC86);  // 006FFC81 call 0x0011D5E0
    Push(c, c.ecx);  // 006FFC86 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 006FFC87 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 006FFC8B mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006FFC8D mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006FFC91 mov [eax], ecx
    CallAt(c, 0x006FF9C0, 0x006FFC98);  // 006FFC93 call 0x006FF9C0
    c.esp = c.esp + 0x24u;  // 006FFC98 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 006FFC9B lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006FFC9F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FFCAC);  // 006FFCA7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006FFCAC mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006FFCB0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 006FFCB7 add esp, 0x24
    return Ret(c);  // 006FFCBA ret
}

// BroLvl_mons1_WaitLoop_6DB3B0 (006DB3B0): a piece of FUN_00668a90 (+0x330); calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_668DC0, 0x00668DC0, of TROINA)
void BroLvl_mons1_WaitLoop_6DB3B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006DB3B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DB3B6 push 0xFFFFFFFF
    Push(c, 0x35FEBEu);  // 006DB3B8 push 0x35FEBE
    Push(c, c.eax);  // 006DB3BD push eax
    W32(c.fs_base, c.esp);  // 006DB3BE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006DB3C5 push esi
    c.ecx = R32(c.esp + 0x38u);  // 006DB3C6 mov ecx, [esp+0x38]
    ua = c.ecx; ub = R32(0x922EB4u);
    W32(c.esp + 0xCu, 0x0u);  // 006DB3D0 mov dword ptr [esp+0x0C], 0x00
    if (ua == ub) goto loc_006DB3F7;  // 006DB3D8 jz 0x006DB3F7
    c.eax = R32(0x921FDCu);  // 006DB3DA mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB3E1 jz 0x006DB3E8
        c.eax = c.eax + 0x4u;  // 006DB3E3 add eax, 0x04
        goto loc_006DB3EA;  // 006DB3E6 jmp 0x006DB3EA
    }
    c.eax = 0u;  // 006DB3E8 xor eax, eax
loc_006DB3EA:
    c.eax = R32(c.eax);  // 006DB3EA mov eax, [eax]
    Push(c, c.ecx);  // 006DB3EC push ecx
    Push(c, c.eax);  // 006DB3ED push eax
    CallAt(c, R32(0x922188u), 0x006DB3F4);  // 006DB3EE call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB3F4 add esp, 0x08
loc_006DB3F7:
    c.esi = R32(c.esp + 0x34u);  // 006DB3F7 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_006DB440;  // 006DB401 jz 0x006DB440
    c.eax = R32(0x921FDCu);  // 006DB403 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB40A jz 0x006DB411
        c.eax = c.eax + 0x4u;  // 006DB40C add eax, 0x04
        goto loc_006DB413;  // 006DB40F jmp 0x006DB413
    }
    c.eax = 0u;  // 006DB411 xor eax, eax
loc_006DB413:
    c.eax = R32(c.eax);  // 006DB413 mov eax, [eax]
    Push(c, c.esi);  // 006DB415 push esi
    Push(c, c.eax);  // 006DB416 push eax
    CallAt(c, R32(0x9221A4u), 0x006DB41D);  // 006DB417 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 006DB41D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DB422 add esp, 0x08
    if (c.eax != 0) {  // 006DB427 jz 0x006DB42E
        c.eax = c.eax + 0x4u;  // 006DB429 add eax, 0x04
        goto loc_006DB430;  // 006DB42C jmp 0x006DB430
    }
    c.eax = 0u;  // 006DB42E xor eax, eax
loc_006DB430:
    c.eax = R32(c.eax);  // 006DB430 mov eax, [eax]
    Push(c, c.esi);  // 006DB432 push esi
    Push(c, c.eax);  // 006DB433 push eax
    CallAt(c, R32(0x922188u), 0x006DB43A);  // 006DB434 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB43A add esp, 0x08
    c.ecx = c.ecx;  // 006DB43D lea ecx, [ecx]
loc_006DB440:
    Push(c, 0x0u);  // 006DB440 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DB447);  // 006DB442 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB447 add esp, 0x04
    goto loc_006DB440;  // 006DB44A jmp 0x006DB440
}

// BroLvl_mons1_WaitTill_6D6750 (006D6750): the texts script_origin, building_fall; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame (the same code as BroLvl_prologue_WaitTill_41EDB0, 0x0041EDB0, of PROLOGUE)
void BroLvl_mons1_WaitTill_6D6750(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D6750 push 0xFFFFFFFF
    Push(c, 0x35FC03u);  // 006D6752 push 0x35FC03
    c.eax = R32(c.fs_base);  // 006D6757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D675D push eax
    W32(c.fs_base, c.esp);  // 006D675E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D6765 sub esp, 0x08
    Push(c, c.esi);  // 006D6768 push esi
    Push(c, 0x83AB88u);  // 006D6769 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 006D676E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D6777);  // 006D6772 call 0x0011EB50
    Push(c, 0x0u);  // 006D6777 push 0x00
    c.eax = c.esp + 0x24u;  // 006D6779 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006D677D push eax
    c.ecx = c.esp + 0xCu;  // 006D677E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D6782 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 006D6783 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x006D6791);  // 006D678B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006D6791 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006D6794 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006D6798 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D679A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D67A7);  // 006D67A2 call 0x0011D640
    Push(c, 0x7F92ACu);  // 006D67A7 push 0x7F92AC
    c.ecx = c.esp + 0xCu;  // 006D67AC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D67B5);  // 006D67B0 call 0x0011EB50
    Push(c, 0x0u);  // 006D67B5 push 0x00
    Push(c, 0x0u);  // 006D67B7 push 0x00
    Push(c, 0x75C3B1BCu);  // 006D67B9 push 0x75C3B1BC
    c.edx = c.esp + 0x14u;  // 006D67BE lea edx, [esp+0x14]
    Push(c, c.edx);  // 006D67C2 push edx
    Push(c, c.esi);  // 006D67C3 push esi
    W32(c.esp + 0x28u, 0x1u);  // 006D67C4 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x006D67D2);  // 006D67CC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006D67D2 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D67D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D67D9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D67E6);  // 006D67E1 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 006D67E6 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 006D67EB push eax
    Push(c, c.ecx);  // 006D67EC push ecx
    c.eax = c.esp;  // 006D67ED mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006D67EF mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006D67F3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D67FA);  // 006D67F5 call 0x0011E570
    Push(c, c.esi);  // 006D67FA push esi
    CallAt(c, R32(0x922540u), 0x006D6801);  // 006D67FB call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 006D6801 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006D6805 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 006D6808 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D680F pop esi
    c.esp = c.esp + 0x14u;  // 006D6810 add esp, 0x14
    return Ret(c);  // 006D6813 ret
}

// BroLvl_mons1_WaitLoop_6DB450 (006DB450): calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_668E60, 0x00668E60, of TROINA)
void BroLvl_mons1_WaitLoop_6DB450(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006DB450 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DB456 push 0xFFFFFFFF
    Push(c, 0x35FED0u);  // 006DB458 push 0x35FED0
    Push(c, c.eax);  // 006DB45D push eax
    W32(c.fs_base, c.esp);  // 006DB45E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 006DB465 push esi
    c.eax = R32(c.esp + 0x14u);  // 006DB466 mov eax, [esp+0x14]
    Push(c, 0x6730AE8u);  // 006DB46A push 0x6730AE8
    Push(c, c.eax);  // 006DB46F push eax
    W32(c.esp + 0x14u, 0x0u);  // 006DB470 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x006DB47E);  // 006DB478 call [0x00922188]
    c.ecx = R32(c.esp + 0x40u);  // 006DB47E mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 006DB482 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 006DB487 add esp, 0x08
    if (c.ecx == c.eax) goto loc_006DB4AB;  // 006DB48C jz 0x006DB4AB
    c.eax = R32(0x921FDCu);  // 006DB48E mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB495 jz 0x006DB49C
        c.eax = c.eax + 0x4u;  // 006DB497 add eax, 0x04
        goto loc_006DB49E;  // 006DB49A jmp 0x006DB49E
    }
    c.eax = 0u;  // 006DB49C xor eax, eax
loc_006DB49E:
    c.eax = R32(c.eax);  // 006DB49E mov eax, [eax]
    Push(c, c.ecx);  // 006DB4A0 push ecx
    Push(c, c.eax);  // 006DB4A1 push eax
    CallAt(c, R32(0x922188u), 0x006DB4A8);  // 006DB4A2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB4A8 add esp, 0x08
loc_006DB4AB:
    c.esi = R32(c.esp + 0x34u);  // 006DB4AB mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_006DB4F1;  // 006DB4B5 jz 0x006DB4F1
    c.eax = R32(0x921FDCu);  // 006DB4B7 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB4BE jz 0x006DB4C5
        c.eax = c.eax + 0x4u;  // 006DB4C0 add eax, 0x04
        goto loc_006DB4C7;  // 006DB4C3 jmp 0x006DB4C7
    }
    c.eax = 0u;  // 006DB4C5 xor eax, eax
loc_006DB4C7:
    c.ecx = R32(c.eax);  // 006DB4C7 mov ecx, [eax]
    Push(c, c.esi);  // 006DB4C9 push esi
    Push(c, c.ecx);  // 006DB4CA push ecx
    CallAt(c, R32(0x9221A4u), 0x006DB4D1);  // 006DB4CB call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 006DB4D1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DB4D6 add esp, 0x08
    if (c.eax != 0) {  // 006DB4DB jz 0x006DB4E2
        c.eax = c.eax + 0x4u;  // 006DB4DD add eax, 0x04
        goto loc_006DB4E4;  // 006DB4E0 jmp 0x006DB4E4
    }
    c.eax = 0u;  // 006DB4E2 xor eax, eax
loc_006DB4E4:
    c.eax = R32(c.eax);  // 006DB4E4 mov eax, [eax]
    Push(c, c.esi);  // 006DB4E6 push esi
    Push(c, c.eax);  // 006DB4E7 push eax
    CallAt(c, R32(0x922188u), 0x006DB4EE);  // 006DB4E8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB4EE add esp, 0x08
loc_006DB4F1:
    Push(c, 0x0u);  // 006DB4F1 push 0x00
    CallAt(c, 0x0011E4F0, 0x006DB4F8);  // 006DB4F3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB4F8 add esp, 0x04
    goto loc_006DB4F1;  // 006DB4FB jmp 0x006DB4F1
}

// BroLvl_mons1_Wait_6D6A70 (006D6A70): the texts Stopwatch; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A58, 0x922A60, 0x922900, 0x92291C; an SEH frame (the same code as BroLvl_troina_Wait_667EC0, 0x00667EC0, of TROINA)
void BroLvl_mons1_Wait_6D6A70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D6A70 push 0xFFFFFFFF
    Push(c, 0x35FC58u);  // 006D6A72 push 0x35FC58
    c.eax = R32(c.fs_base);  // 006D6A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D6A7D push eax
    W32(c.fs_base, c.esp);  // 006D6A7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006D6A85 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 006D6A88 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006D6A8C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 006D6A8D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x006D6A9B);  // 006D6A95 call [0x0092248C]
    c.eax = R32(c.eax);  // 006D6A9B mov eax, [eax]
    Push(c, 0x32u);  // 006D6A9D push 0x32
    Push(c, c.eax);  // 006D6A9F push eax
    W32(c.esp + 0xCu, c.eax);  // 006D6AA0 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x006D6AAA);  // 006D6AA4 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 006D6AAA mov ecx, [esp+0x0C]
    Push(c, 0xF0u);  // 006D6AAE push 0xF0
    Push(c, c.ecx);  // 006D6AB3 push ecx
    CallAt(c, R32(0x922A50u), 0x006D6ABA);  // 006D6AB4 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 006D6ABA mov edx, [esp+0x14]
    Push(c, 0x1u);  // 006D6ABE push 0x01
    Push(c, c.edx);  // 006D6AC0 push edx
    CallAt(c, R32(0x922A58u), 0x006D6AC7);  // 006D6AC1 call [0x00922A58]
    c.eax = R32(c.esp + 0x1Cu);  // 006D6AC7 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 006D6ACB push 0x01
    Push(c, c.eax);  // 006D6ACD push eax
    CallAt(c, R32(0x922A60u), 0x006D6AD4);  // 006D6ACE call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 006D6AD4 add esp, 0x24
    Push(c, 0x7F6484u);  // 006D6AD7 push 0x7F6484
    c.ecx = c.esp + 0x8u;  // 006D6ADC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D6AE5);  // 006D6AE0 call 0x0011EB50
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 006D6AE5 cvtsi2ss xmm0, [esp+0x1C]
    Push(c, 0x40u);  // 006D6AEB push 0x40
    Push(c, 0x40u);  // 006D6AED push 0x40
    c.ecx = c.esp + 0xCu;  // 006D6AEF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D6AF3 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006D6AF4 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 006D6AFA mov edx, [esp+0x28]
    Push(c, 0x42700000u);  // 006D6AFE push 0x42700000
    Push(c, c.edx);  // 006D6B03 push edx
    c.eax = c.esp + 0x14u;  // 006D6B04 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006D6B08 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006D6B09 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006D6B11 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922900u), 0x006D6B1D);  // 006D6B17 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 006D6B1D add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 006D6B20 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D6B24 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D6B31);  // 006D6B2C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006D6B31 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 006D6B35 push ecx
    CallAt(c, 0x0011E4F0, 0x006D6B3B);  // 006D6B36 call 0x0011E4F0
    c.edx = c.esp + 0x4u;  // 006D6B3B lea edx, [esp+0x04]
    Push(c, c.edx);  // 006D6B3F push edx
    CallAt(c, R32(0x92291Cu), 0x006D6B46);  // 006D6B40 call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 006D6B46 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006D6B4A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 006D6B51 add esp, 0x20
    return Ret(c);  // 006D6B54 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D34E0) { decomp::BroLvl_mons1_WaitLoop_6D34E0(ctx); }
DECOMP_FUNC(006D3519) { decomp::BroLvl_mons1_WaitLoop_6D3519(ctx); }
DECOMP_FUNC(006D58A0) { decomp::BroLvl_mons1_WaitTill_6D58A0(ctx); }
DECOMP_FUNC(006DAC00) { decomp::BroLvl_mons1_WaitLoop_6DAC00(ctx); }
DECOMP_FUNC(006DBDB0) { decomp::BroLvl_mons1_Wait_6DBDB0(ctx); }
DECOMP_FUNC(006DF450) { decomp::BroLvl_mons1_RunOn_6DF450(ctx); }
DECOMP_FUNC(006E28C0) { decomp::BroLvl_mons1_RunOn_6E28C0(ctx); }
DECOMP_FUNC(006E2990) { decomp::BroLvl_mons1_RunOn_6E2990(ctx); }
DECOMP_FUNC(006E2B00) { decomp::BroLvl_mons1_RunOn_6E2B00(ctx); }
DECOMP_FUNC(006F3110) { decomp::BroLvl_mons1_RunOn_6F3110(ctx); }
DECOMP_FUNC(006FE190) { decomp::BroLvl_mons1_KickDoorSetup_WaitTillLoop_6FE190(ctx); }
DECOMP_FUNC(006FFBF0) { decomp::BroLvl_piano_lupo_RunOn_6FFBF0_MONS1(ctx); }
DECOMP_FUNC(006DB3B0) { decomp::BroLvl_mons1_WaitLoop_6DB3B0(ctx); }
DECOMP_FUNC(006D6750) { decomp::BroLvl_mons1_WaitTill_6D6750(ctx); }
DECOMP_FUNC(006DB450) { decomp::BroLvl_mons1_WaitLoop_6DB450(ctx); }
DECOMP_FUNC(006D6A70) { decomp::BroLvl_mons1_Wait_6D6A70(ctx); }
