// script / MONS1 mission section, agent 1 round 74: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_mons1_WaitLoop_6D2DD0 (006D2DD0): the texts death; calls Scr_EndOnString, Scr_Wait; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitLoop_6D2DD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D2DD0 push 0xFFFFFFFF
    Push(c, 0x35F78Au);  // 006D2DD2 push 0x35F78A
    c.eax = R32(c.fs_base);  // 006D2DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D2DDD push eax
    W32(c.fs_base, c.esp);  // 006D2DDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D2DE5 push ecx
    Push(c, 0x831F60u);  // 006D2DE6 push 0x831F60
    Push(c, c.ecx);  // 006D2DEB push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 006D2DEC mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 006D2DF0 mov eax, esp
    W32(c.esp + 0x14u, 0x0u);  // 006D2DF2 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x8u, c.esp);  // 006D2DFA mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006D2DFE mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006D2E05);  // 006D2E00 call 0x0011D930
    c.ecx = R32(c.esp + 0x2Cu);  // 006D2E05 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006D2E09 add esp, 0x08
    if (c.ecx == 0) goto loc_006D2E33;  // 006D2E0E jz 0x006D2E33
    c.eax = R32(0x921FDCu);  // 006D2E10 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006D2E17 jz 0x006D2E1E
        c.eax = c.eax + 0x4u;  // 006D2E19 add eax, 0x04
        goto loc_006D2E20;  // 006D2E1C jmp 0x006D2E20
    }
    c.eax = 0u;  // 006D2E1E xor eax, eax
loc_006D2E20:
    c.eax = R32(c.eax);  // 006D2E20 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006D2E22 add ecx, 0x06
    Push(c, c.ecx);  // 006D2E25 push ecx
    Push(c, c.ecx);  // 006D2E26 push ecx
    c.ecx = c.esp;  // 006D2E27 mov ecx, esp
    W32(c.ecx, c.eax);  // 006D2E29 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006D2E30);  // 006D2E2B call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006D2E30 add esp, 0x08
loc_006D2E33:
    Push(c, 0x3D4CCCCDu);  // 006D2E33 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006D2E3D);  // 006D2E38 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D2E3D add esp, 0x04
    goto loc_006D2E33;  // 006D2E40 jmp 0x006D2E33
}

// BroLvl_mons1_WaitTill_6D5740 (006D5740): the texts event11_fc_outsideBarn_1; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4; an SEH frame
void BroLvl_mons1_WaitTill_6D5740(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D5740 push 0xFFFFFFFF
    Push(c, 0x35FAB7u);  // 006D5742 push 0x35FAB7
    c.eax = R32(c.fs_base);  // 006D5747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D574D push eax
    W32(c.fs_base, c.esp);  // 006D574E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006D5755 sub esp, 0x08
    Push(c, c.esi);  // 006D5758 push esi
    Push(c, 0x819EE0u);  // 006D5759 push 0x819EE0
    c.ecx = c.esp + 0x8u;  // 006D575E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D5767);  // 006D5762 call 0x0011EB50
    Push(c, 0x0u);  // 006D5767 push 0x00
    Push(c, 0x0u);  // 006D5769 push 0x00
    Push(c, 0x0u);  // 006D576B push 0x00
    c.eax = c.esp + 0x10u;  // 006D576D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006D5771 push 0xD786B4C
    Push(c, c.eax);  // 006D5776 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006D5777 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D5785);  // 006D577F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5785 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D5788 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006D578C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006D578E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D579B);  // 006D5796 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006D579B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006D57A0 push eax
    Push(c, c.ecx);  // 006D57A1 push ecx
    c.eax = c.esp;  // 006D57A2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D57A4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D57A8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D57AF);  // 006D57AA call 0x0011E570
    c.ecx = R32(0x921FDCu);  // 006D57AF mov ecx, [0x00921FDC]
    W8(c.ecx + 0x980u, uint8_t(0x1u));  // 006D57B5 mov byte ptr [ecx+0x980], 0x01
    c.ecx = R32(c.esp + 0x14u);  // 006D57BC mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006D57C0 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006D57C3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006D57CA pop esi
    c.esp = c.esp + 0x14u;  // 006D57CB add esp, 0x14
    return Ret(c);  // 006D57CE ret
}

// BroLvl_mons1_WaitTill_6DD310 (006DD310): the texts event5_setup_mill_assault; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4; an SEH frame
void BroLvl_mons1_WaitTill_6DD310(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD310 push 0xFFFFFFFF
    Push(c, 0x3600E3u);  // 006DD312 push 0x3600E3
    c.eax = R32(c.fs_base);  // 006DD317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD31D push eax
    W32(c.fs_base, c.esp);  // 006DD31E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006DD325 sub esp, 0x08
    c.eax = R32(0x921FDCu);  // 006DD328 mov eax, [0x00921FDC]
    Push(c, c.esi);  // 006DD32D push esi
    Push(c, 0x81A708u);  // 006DD32E push 0x81A708
    c.ecx = c.esp + 0x8u;  // 006DD333 lea ecx, [esp+0x08]
    W8(c.eax + 0xA94u, uint8_t(0x0u));  // 006DD337 mov byte ptr [eax+0xA94], 0x00
    CallAt(c, 0x0011EB50, 0x006DD343);  // 006DD33E call 0x0011EB50
    Push(c, 0x0u);  // 006DD343 push 0x00
    Push(c, 0x0u);  // 006DD345 push 0x00
    Push(c, 0x0u);  // 006DD347 push 0x00
    c.ecx = c.esp + 0x10u;  // 006DD349 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006DD34D push 0xD786B4C
    Push(c, c.ecx);  // 006DD352 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 006DD353 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DD361);  // 006DD35B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006DD361 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006DD364 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006DD368 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006DD36A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD377);  // 006DD372 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006DD377 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006DD37C push eax
    Push(c, c.ecx);  // 006DD37D push ecx
    c.eax = c.esp;  // 006DD37E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006DD380 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006DD384 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006DD38B);  // 006DD386 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 006DD38B mov edx, [0x00921FDC]
    c.ecx = R32(c.esp + 0x14u);  // 006DD391 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006DD395 add esp, 0x08
    W8(c.edx + 0xA94u, uint8_t(0x1u));  // 006DD398 mov byte ptr [edx+0xA94], 0x01
    W32(c.fs_base, c.ecx);  // 006DD39F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DD3A6 pop esi
    c.esp = c.esp + 0x14u;  // 006DD3A7 add esp, 0x14
    return Ret(c);  // 006DD3AA ret
}

// BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEA10 (006DEA10): a piece of BroLvl_mons1_CheckGarandBazooka (+0x310); calls Scr_Wait; the script interface's 0x9223C4; a loop
void BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEA10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 006DEA10 push ecx
    Push(c, c.esi);  // 006DEA11 push esi
    CallAt(c, R32(0x9223C4u), 0x006DEA18);  // 006DEA12 call [0x009223C4]
    c.esi = c.eax;  // 006DEA18 mov esi, eax
    c.eax = R32(0x921FDCu);  // 006DEA1A mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x981u)));  // 006DEA1F mov cl, byte ptr [eax+0x981]
    if ((c.ecx & 0xFF) != 0) goto loc_006DEA99;  // 006DEA27 jnz 0x006DEA99
    c.eax = R32(c.esp + 0x10u);  // 006DEA29 mov eax, [esp+0x10]
    W32(c.esp + 0x4u, c.eax);  // 006DEA2D mov [esp+0x04], eax
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 006DEA31 movss xmm0, dword ptr [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 006DEA37 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006DEA3F movss [esp+0x04], xmm0
loc_006DEA45:
    CallAt(c, R32(0x9223C4u), 0x006DEA4B);  // 006DEA45 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 006DEA4B movss xmm1, dword ptr [esp+0x04]
    c.eax = c.eax - c.esi;  // 006DEA51 sub eax, esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DEA53 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006DEA5A jbe 0x006DEA63
        c.eax = 0x1u;  // 006DEA5C mov eax, 0x01
        goto loc_006DEA65;  // 006DEA61 jmp 0x006DEA65
    }
    c.eax = 0u;  // 006DEA63 xor eax, eax
loc_006DEA65:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006DEA65 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006DEA70 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DEA74 jnp 0x006DEA94
        Push(c, 0x3E800000u);  // 006DEA76 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x006DEA80);  // 006DEA7B call 0x0011E4F0
        c.eax = R32(0x921FDCu);  // 006DEA80 mov eax, [0x00921FDC]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x981u)));  // 006DEA85 mov cl, byte ptr [eax+0x981]
        c.esp = c.esp + 0x4u;  // 006DEA8B add esp, 0x04
        if ((c.ecx & 0xFF) == 0) goto loc_006DEA45;  // 006DEA90 jz 0x006DEA45
        goto loc_006DEA99;  // 006DEA92 jmp 0x006DEA99
    }
    c.eax = R32(0x921FDCu);  // 006DEA94 mov eax, [0x00921FDC]
loc_006DEA99:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x981u)));  // 006DEA99 mov cl, byte ptr [eax+0x981]
    ua = (c.ecx & 0xFF);
    c.esi = Pop(c);  // 006DEAA1 pop esi
    if (ua == 0) {  // 006DEAA2 jnz 0x006DEAAB
        W8(c.eax + 0x87Cu, uint8_t(0x1u));  // 006DEAA4 mov byte ptr [eax+0x87C], 0x01
    }
    c.ecx = Pop(c);  // 006DEAAB pop ecx
    return Ret(c);  // 006DEAAC ret
}

// BroLvl_mons1_WaitFramesLoop_6E3F80 (006E3F80): the texts debug_delaney_movement; calls ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Scr_WaitFrames, Scr_Wait; the script interface's 0x9222E4, 0x9222DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitFramesLoop_6E3F80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E3F80 push 0xFFFFFFFF
    Push(c, 0x360803u);  // 006E3F82 push 0x360803
    c.eax = R32(c.fs_base);  // 006E3F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E3F8D push eax
    W32(c.fs_base, c.esp);  // 006E3F8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E3F95 push ecx
    Push(c, c.ebx);  // 006E3F96 push ebx
    c.eax = c.esp + 0x4u;  // 006E3F97 lea eax, [esp+0x04]
    Push(c, 0x81AC08u);  // 006E3F9B push 0x81AC08
    Push(c, c.eax);  // 006E3FA0 push eax
    CallAt(c, 0x0011A6B0, 0x006E3FA6);  // 006E3FA1 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 006E3FA6 push 0x82DFEB
    Push(c, c.eax);  // 006E3FAB push eax
    W32(c.esp + 0x20u, 0x0u);  // 006E3FAC mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x006E3FB9);  // 006E3FB4 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006E3FB9 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006E3FBC lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006E3FC0 mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006E3FC2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E3FCF);  // 006E3FCA call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006E3FF0;  // 006E3FD1 jz 0x006E3FF0
    Push(c, 0x82E098u);  // 006E3FD3 push 0x82E098
    Push(c, 0x81AC08u);  // 006E3FD8 push 0x81AC08
    CallAt(c, R32(0x9222E4u), 0x006E3FE3);  // 006E3FDD call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 006E3FE3 add esp, 0x08
    goto loc_006E3FF0;  // 006E3FE6 jmp 0x006E3FF0
loc_006E3FF0:
    Push(c, 0x81AC08u);  // 006E3FF0 push 0x81AC08
    CallAt(c, R32(0x9222DCu), 0x006E3FFB);  // 006E3FF5 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 006E3FFB add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_006E401B;  // 006E4000 jle 0x006E401B
loc_006E4002:
    Push(c, 0x0u);  // 006E4002 push 0x00
    CallAt(c, 0x0011E540, 0x006E4009);  // 006E4004 call 0x0011E540
    Push(c, 0x81AC08u);  // 006E4009 push 0x81AC08
    CallAt(c, R32(0x9222DCu), 0x006E4014);  // 006E400E call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 006E4014 add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_006E4002;  // 006E4019 jnle 0x006E4002
loc_006E401B:
    Push(c, 0x3F800000u);  // 006E401B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E4025);  // 006E4020 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E4025 add esp, 0x04
    goto loc_006E3FF0;  // 006E4028 jmp 0x006E3FF0
}

// BroLvl_mons1_RunOn_6E6540 (006E6540): the texts pitch, stop_wind_mill; calls ScriptString_FromRep, ScriptString_FromText, FUN_006e4ee0; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_RunOn_6E6540(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 006E6540 push 0xFFFFFFFF
    Push(c, 0x3609BEu);  // 006E6542 push 0x3609BE
    c.eax = R32(c.fs_base);  // 006E6547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E654D push eax
    W32(c.fs_base, c.esp);  // 006E654E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E6555 sub esp, 0x0C
    Push(c, c.ecx);  // 006E6558 push ecx
    c.ecx = c.esp;  // 006E6559 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006E655B mov [esp+0x08], esp
    Push(c, 0x0u);  // 006E655F push 0x00
    CallAt(c, 0x0011D5D0, 0x006E6566);  // 006E6561 call 0x0011D5D0
    LoadSS(c, 0, R32(0x83EF10u));  // 006E6566 movss xmm0, dword ptr [0x0083EF10]
    Push(c, c.ecx);  // 006E656E push ecx
    c.eax = c.esp;  // 006E656F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006E6571 mov [esp+0x08], esp
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006E6575 movss [esp+0x08], xmm0
    W8(c.eax, uint8_t(0x1u));  // 006E657B mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x8u);  // 006E657E mov eax, [esp+0x08]
    Push(c, c.eax);  // 006E6582 push eax
    Push(c, c.ecx);  // 006E6583 push ecx
    c.ecx = c.esp;  // 006E6584 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006E6586 mov [esp+0x10], esp
    Push(c, 0x81AC44u);  // 006E658A push 0x81AC44
    W32(c.esp + 0x28u, 0x0u);  // 006E658F mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x006E659C);  // 006E6597 call 0x0011EB50
    Push(c, c.ecx);  // 006E659C push ecx
    c.ecx = c.esp;  // 006E659D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E659F mov [esp+0x1C], esp
    Push(c, 0x81ACE0u);  // 006E65A3 push 0x81ACE0
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006E65A8 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006E65B2);  // 006E65AD call 0x0011EB50
    Push(c, c.ecx);  // 006E65B2 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006E65B3 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006E65B7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006E65B9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006E65BD mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006E65BF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x006E4EE0, 0x006E65CC);  // 006E65C7 call 0x006E4EE0
    x86_trap(c, 0x6E65CC, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006E65CC int3
}

// BroLvl_mons1_RunOn_6F2560 (006F2560): a piece of FUN_006f24d0 (+0x90); calls PtrVector_Assign_PROLOGUE_45C270, FUN_006ed8d0, Scr_Free; an SEH frame
void BroLvl_mons1_RunOn_6F2560(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006F2560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006F2566 push 0xFFFFFFFF
    Push(c, 0x3615BAu);  // 006F2568 push 0x3615BA
    Push(c, c.eax);  // 006F256D push eax
    W32(c.fs_base, c.esp);  // 006F256E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 006F2575 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006F257A push eax
    Push(c, c.eax);  // 006F257B push eax
    c.eax = R32(c.esp + 0x28u);  // 006F257C mov eax, [esp+0x28]
    Push(c, c.eax);  // 006F2580 push eax
    c.esp = c.esp - 0xCu;  // 006F2581 sub esp, 0x0C
    c.ecx = c.esp;  // 006F2584 mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 006F2586 lea edx, [esp+0x2C]
    W32(c.esp + 0x38u, c.esp);  // 006F258A mov [esp+0x38], esp
    Push(c, c.edx);  // 006F258E push edx
    W32(c.esp + 0x24u, 0x0u);  // 006F258F mov dword ptr [esp+0x24], 0x00
    W32(c.ecx, 0x0u);  // 006F2597 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F259D mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F25A4 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F25B0);  // 006F25AB call 0x0045C270
    Push(c, c.ecx);  // 006F25B0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006F25B1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006F25B5 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F25B7 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 006F25BB mov [eax], ecx
    CallAt(c, 0x006ED8D0, 0x006F25C2);  // 006F25BD call 0x006ED8D0
    c.eax = R32(c.esp + 0x30u);  // 006F25C2 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006F25C6 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006F25CB mov dword ptr [esp+0x08], 0xFFFFFFFF
    if (ua != 0) {  // 006F25D3 jz 0x006F25DE
        Push(c, c.eax);  // 006F25D5 push eax
        CallAt(c, 0x002F5E10, 0x006F25DB);  // 006F25D6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F25DB add esp, 0x04
    }
    c.ecx = R32(c.esp);  // 006F25DE mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006F25E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006F25E8 add esp, 0x0C
    return Ret(c);  // 006F25EB ret
}

// BroLvl_mons1_RunOn_6F25F0 (006F25F0): calls PtrVector_Assign_PROLOGUE_45C270, FUN_006ed8d0, Scr_Free; an SEH frame
void BroLvl_mons1_RunOn_6F25F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006F25F0 push 0xFFFFFFFF
    Push(c, 0x3615CCu);  // 006F25F2 push 0x3615CC
    c.eax = R32(c.fs_base);  // 006F25F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F25FD push eax
    W32(c.fs_base, c.esp);  // 006F25FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F2605 push ecx
    c.eax = R32(0x922EA4u);  // 006F2606 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 006F260B push eax
    Push(c, c.eax);  // 006F260C push eax
    Push(c, c.ecx);  // 006F260D push ecx
    c.eax = c.esp;  // 006F260E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F2610 mov [esp+0x0C], esp
    W8(c.eax, uint8_t(0x1u));  // 006F2614 mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 006F2617 sub esp, 0x0C
    c.ecx = c.esp;  // 006F261A mov ecx, esp
    c.eax = c.esp + 0x30u;  // 006F261C lea eax, [esp+0x30]
    W32(c.esp + 0x18u, c.esp);  // 006F2620 mov [esp+0x18], esp
    Push(c, c.eax);  // 006F2624 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006F2625 mov dword ptr [esp+0x28], 0x00
    W32(c.ecx, 0x0u);  // 006F262D mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 006F2633 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 006F263A mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x006F2646);  // 006F2641 call 0x0045C270
    Push(c, c.ecx);  // 006F2646 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 006F2647 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 006F264B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F264D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006F2651 mov [eax], ecx
    CallAt(c, 0x006ED8D0, 0x006F2658);  // 006F2653 call 0x006ED8D0
    c.eax = R32(c.esp + 0x34u);  // 006F2658 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 006F265C add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006F2661 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    if (ua != 0) {  // 006F2669 jz 0x006F2674
        Push(c, c.eax);  // 006F266B push eax
        CallAt(c, 0x002F5E10, 0x006F2671);  // 006F266C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F2671 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 006F2674 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006F2678 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006F267F add esp, 0x10
    return Ret(c);  // 006F2682 ret
}

// BroLvl_mons1_LevelScript_mons1_CallFunctionByHash_WaitTill_7026C0 (007026C0): a piece of LevelScript_mons1_CallFunctionByHash (+0x22A0); calls Scr_WaitTill, Scr_Wait, Scr_AddThreadImport
void BroLvl_mons1_LevelScript_mons1_CallFunctionByHash_WaitTill_7026C0(X86Context& c) {
    c.eax = R32(0x921FDCu);  // 007026C0 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007026C7 jz 0x007026CE
        c.ecx = c.eax + 0x4u;  // 007026C9 lea ecx, [eax+0x04]
        goto loc_007026D0;  // 007026CC jmp 0x007026D0
    }
    c.ecx = 0u;  // 007026CE xor ecx, ecx
loc_007026D0:
    c.eax = 0x6867A9EEu;  // 007026D0 mov eax, 0x6867A9EE
    Push(c, c.eax);  // 007026D5 push eax
    Push(c, c.ecx);  // 007026D6 push ecx
    c.ecx = R32(c.ecx);  // 007026D7 mov ecx, [ecx]
    c.eax = c.esp;  // 007026D9 mov eax, esp
    W32(c.eax, c.ecx);  // 007026DB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007026E2);  // 007026DD call 0x0011E570
    Push(c, 0x40000000u);  // 007026E2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007026EC);  // 007026E7 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 007026EC mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 007026F1 add esp, 0x0C
    if (c.eax != 0) {  // 007026F6 jz 0x007026FD
        c.eax = c.eax + 0x4u;  // 007026F8 add eax, 0x04
        goto loc_007026FF;  // 007026FB jmp 0x007026FF
    }
    c.eax = 0u;  // 007026FD xor eax, eax
loc_007026FF:
    c.edx = R32(c.eax);  // 007026FF mov edx, [eax]
    Push(c, c.ecx);  // 00702701 push ecx
    c.ecx = c.esp;  // 00702702 mov ecx, esp
    Push(c, 0x6FAFE0u);  // 00702704 push 0x6FAFE0
    Push(c, 0x0u);  // 00702709 push 0x00
    Push(c, 0x0u);  // 0070270B push 0x00
    Push(c, 0x0u);  // 0070270D push 0x00
    Push(c, 0x0u);  // 0070270F push 0x00
    W32(c.ecx, c.edx);  // 00702711 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00702718);  // 00702713 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00702718 add esp, 0x18
    return Ret(c);  // 0070271B ret
}

// BroLvl_piano_lupo_RunOn_6EE7F0_MONS1 (006EE7F0): calls ScriptString_Copy, FUN_00626dd0, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_RunOn_626EC0, 0x00626EC0, of PIANLUPO)
void BroLvl_piano_lupo_RunOn_6EE7F0_MONS1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EE7F0 push 0xFFFFFFFF
    Push(c, 0x361195u);  // 006EE7F2 push 0x361195
    c.eax = R32(c.fs_base);  // 006EE7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EE7FD push eax
    W32(c.fs_base, c.esp);  // 006EE7FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EE805 push ecx
    c.eax = R32(0x922EA4u);  // 006EE806 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006EE80B mov edx, [esp+0x20]
    Push(c, c.eax);  // 006EE80F push eax
    Push(c, c.ecx);  // 006EE810 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE811 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006EE815 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EE817 mov [esp+0x08], esp
    Push(c, c.edx);  // 006EE81B push edx
    Push(c, c.ecx);  // 006EE81C push ecx
    W32(c.eax, c.ecx);  // 006EE81D mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 006EE81F lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006EE823 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006EE825 mov [esp+0x34], esp
    Push(c, c.eax);  // 006EE829 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006EE82A mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006EE837);  // 006EE832 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006EE837 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 006EE83B mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006EE83F push ecx
    Push(c, c.ecx);  // 006EE840 push ecx
    c.eax = c.esp;  // 006EE841 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006EE843 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 006EE847 mov [eax], edx
    CallAt(c, 0x006EE700, 0x006EE84E);  // 006EE849 call 0x006EE700
    c.esp = c.esp + 0x18u;  // 006EE84E add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006EE851 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006EE855 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EE862);  // 006EE85D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006EE862 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006EE866 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EE86D add esp, 0x10
    return Ret(c);  // 006EE870 ret
}

// BroLvl_mons1_RunOn_6E30C0 (006E30C0): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DD70, 0x0066DD70, of TROINA)
void BroLvl_mons1_RunOn_6E30C0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 006E30C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006E30C6 push 0xFFFFFFFF
    Push(c, 0x3606A7u);  // 006E30C8 push 0x3606A7
    Push(c, c.eax);  // 006E30CD push eax
    W32(c.fs_base, c.esp);  // 006E30CE mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 006E30D5 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 006E30DA mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 006E30DE mov edx, [esp+0x28]
    Push(c, c.eax);  // 006E30E2 push eax
    Push(c, c.eax);  // 006E30E3 push eax
    c.esp = c.esp - 0xCu;  // 006E30E4 sub esp, 0x0C
    c.eax = c.esp;  // 006E30E7 mov eax, esp
    W32(c.eax, c.ecx);  // 006E30E9 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E30EB mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 006E30EF mov [eax+0x04], edx
    Push(c, c.ecx);  // 006E30F2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E30F3 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 006E30F6 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 006E30FA mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006E30FC mov [esp+0x3C], esp
    Push(c, c.edx);  // 006E3100 push edx
    W32(c.esp + 0x24u, 0x0u);  // 006E3101 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x006E310E);  // 006E3109 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 006E310E mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006E3112 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 006E3116 sub esp, 0x0C
    c.eax = c.esp;  // 006E3119 mov eax, esp
    W32(c.eax, c.ecx);  // 006E311B mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 006E311D mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 006E3121 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 006E3124 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006E3128 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E3129 mov [eax+0x08], ecx
    c.eax = c.esp;  // 006E312C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006E312E mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 006E3132 mov [eax], edx
    CallAt(c, 0x006DB450, 0x006E3139);  // 006E3134 call 0x006DB450
    x86_trap(c, 0x6E3139, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006E3139 int3
}

// BroLvl_mons1_RunOn_6E3030 (006E3030): calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DCE0, 0x0066DCE0, of TROINA)
void BroLvl_mons1_RunOn_6E3030(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 006E3030 push 0xFFFFFFFF
    Push(c, 0x360695u);  // 006E3032 push 0x360695
    c.eax = R32(c.fs_base);  // 006E3037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E303D push eax
    W32(c.fs_base, c.esp);  // 006E303E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E3045 push ecx
    c.eax = R32(0x922EB4u);  // 006E3046 mov eax, [0x00922EB4]
    c.ecx = R32(0x922EC4u);  // 006E304B mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 006E3051 mov edx, [0x00922EC8]
    Push(c, c.eax);  // 006E3057 push eax
    Push(c, c.eax);  // 006E3058 push eax
    c.esp = c.esp - 0xCu;  // 006E3059 sub esp, 0x0C
    c.eax = c.esp;  // 006E305C mov eax, esp
    W32(c.eax, c.ecx);  // 006E305E mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 006E3060 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 006E3066 mov [eax+0x04], edx
    Push(c, c.ecx);  // 006E3069 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E306A mov [eax+0x08], ecx
    c.edx = c.esp + 0x3Cu;  // 006E306D lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 006E3071 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E3073 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E3077 push edx
    W32(c.esp + 0x28u, 0x0u);  // 006E3078 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x006E3085);  // 006E3080 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006E3085 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006E3089 mov edx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 006E308D sub esp, 0x0C
    c.eax = c.esp;  // 006E3090 mov eax, esp
    W32(c.eax, c.ecx);  // 006E3092 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 006E3094 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 006E3098 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 006E309B mov edx, [esp+0x38]
    Push(c, c.ecx);  // 006E309F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006E30A0 mov [eax+0x08], ecx
    c.eax = c.esp;  // 006E30A3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006E30A5 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 006E30A9 mov [eax], edx
    CallAt(c, 0x006DB450, 0x006E30B0);  // 006E30AB call 0x006DB450
    x86_trap(c, 0x6E30B0, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006E30B0 int3
}

// BroLvl_mons1_RunOn_6E76A0 (006E76A0): the texts pitch, stop_wind_mill; calls ScriptString_FromRep, ScriptString_FromText, FUN_006e4ee0; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_mons1_RunOn_6E6540, 0x006E6540, of MONS1)
void BroLvl_mons1_RunOn_6E76A0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 006E76A0 push 0xFFFFFFFF
    Push(c, 0x360AABu);  // 006E76A2 push 0x360AAB
    c.eax = R32(c.fs_base);  // 006E76A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E76AD push eax
    W32(c.fs_base, c.esp);  // 006E76AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E76B5 sub esp, 0x0C
    Push(c, c.ecx);  // 006E76B8 push ecx
    c.ecx = c.esp;  // 006E76B9 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006E76BB mov [esp+0x08], esp
    Push(c, 0x0u);  // 006E76BF push 0x00
    CallAt(c, 0x0011D5D0, 0x006E76C6);  // 006E76C1 call 0x0011D5D0
    LoadSS(c, 0, R32(0x81AD34u));  // 006E76C6 movss xmm0, dword ptr [0x0081AD34]
    Push(c, c.ecx);  // 006E76CE push ecx
    c.eax = c.esp;  // 006E76CF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006E76D1 mov [esp+0x08], esp
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006E76D5 movss [esp+0x08], xmm0
    W8(c.eax, uint8_t(0x1u));  // 006E76DB mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x8u);  // 006E76DE mov eax, [esp+0x08]
    Push(c, c.eax);  // 006E76E2 push eax
    Push(c, c.ecx);  // 006E76E3 push ecx
    c.ecx = c.esp;  // 006E76E4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006E76E6 mov [esp+0x10], esp
    Push(c, 0x81AC44u);  // 006E76EA push 0x81AC44
    W32(c.esp + 0x28u, 0x0u);  // 006E76EF mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x006E76FC);  // 006E76F7 call 0x0011EB50
    Push(c, c.ecx);  // 006E76FC push ecx
    c.ecx = c.esp;  // 006E76FD mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E76FF mov [esp+0x1C], esp
    Push(c, 0x81AD20u);  // 006E7703 push 0x81AD20
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006E7708 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006E7712);  // 006E770D call 0x0011EB50
    Push(c, c.ecx);  // 006E7712 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006E7713 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006E7717 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006E7719 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006E771D mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006E771F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x006E4EE0, 0x006E772C);  // 006E7727 call 0x006E4EE0
    x86_trap(c, 0x6E772C, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006E772C int3
}

// BroLvl_mons1_RunOn_6E7730 (006E7730): the texts pitch, stop_wind_mill; calls ScriptString_FromRep, ScriptString_FromText, FUN_006e4ee0; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_mons1_RunOn_6E6540, 0x006E6540, of MONS1)
void BroLvl_mons1_RunOn_6E7730(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 006E7730 push 0xFFFFFFFF
    Push(c, 0x360AC5u);  // 006E7732 push 0x360AC5
    c.eax = R32(c.fs_base);  // 006E7737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E773D push eax
    W32(c.fs_base, c.esp);  // 006E773E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E7745 sub esp, 0x0C
    Push(c, c.ecx);  // 006E7748 push ecx
    c.ecx = c.esp;  // 006E7749 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006E774B mov [esp+0x08], esp
    Push(c, 0x0u);  // 006E774F push 0x00
    CallAt(c, 0x0011D5D0, 0x006E7756);  // 006E7751 call 0x0011D5D0
    LoadSS(c, 0, R32(0x81AD4Cu));  // 006E7756 movss xmm0, dword ptr [0x0081AD4C]
    Push(c, c.ecx);  // 006E775E push ecx
    c.eax = c.esp;  // 006E775F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006E7761 mov [esp+0x08], esp
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006E7765 movss [esp+0x08], xmm0
    W8(c.eax, uint8_t(0x1u));  // 006E776B mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x8u);  // 006E776E mov eax, [esp+0x08]
    Push(c, c.eax);  // 006E7772 push eax
    Push(c, c.ecx);  // 006E7773 push ecx
    c.ecx = c.esp;  // 006E7774 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006E7776 mov [esp+0x10], esp
    Push(c, 0x81AC44u);  // 006E777A push 0x81AC44
    W32(c.esp + 0x28u, 0x0u);  // 006E777F mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x006E778C);  // 006E7787 call 0x0011EB50
    Push(c, c.ecx);  // 006E778C push ecx
    c.ecx = c.esp;  // 006E778D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E778F mov [esp+0x1C], esp
    Push(c, 0x81AD38u);  // 006E7793 push 0x81AD38
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006E7798 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x006E77A2);  // 006E779D call 0x0011EB50
    Push(c, c.ecx);  // 006E77A2 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006E77A3 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006E77A7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006E77A9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006E77AD mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006E77AF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x006E4EE0, 0x006E77BC);  // 006E77B7 call 0x006E4EE0
    x86_trap(c, 0x6E77BC, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 006E77BC int3
}

// BroLvl_piano_lupo_RunOn_6EEAB0_MONS1 (006EEAB0): calls ScriptString_Copy, FUN_006EE9B0, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_RunOn_627130, 0x00627130, of PIANLUPO)
void BroLvl_piano_lupo_RunOn_6EEAB0_MONS1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EEAB0 push 0xFFFFFFFF
    Push(c, 0x3611D3u);  // 006EEAB2 push 0x3611D3
    c.eax = R32(c.fs_base);  // 006EEAB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EEABD push eax
    W32(c.fs_base, c.esp);  // 006EEABE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EEAC5 push ecx
    c.eax = R32(0x922EA4u);  // 006EEAC6 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006EEACB mov edx, [esp+0x20]
    Push(c, c.eax);  // 006EEACF push eax
    Push(c, c.ecx);  // 006EEAD0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006EEAD1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006EEAD5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EEAD7 mov [esp+0x08], esp
    Push(c, c.ecx);  // 006EEADB push ecx
    W32(c.eax, c.ecx);  // 006EEADC mov [eax], ecx
    c.eax = c.esp;  // 006EEADE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006EEAE0 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006EEAE4 push ecx
    W32(c.eax, c.edx);  // 006EEAE5 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 006EEAE7 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006EEAEB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006EEAED mov [esp+0x34], esp
    Push(c, c.eax);  // 006EEAF1 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006EEAF2 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006EEAFF);  // 006EEAFA call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006EEAFF mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 006EEB03 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006EEB07 push ecx
    Push(c, c.ecx);  // 006EEB08 push ecx
    c.eax = c.esp;  // 006EEB09 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006EEB0B mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 006EEB0F mov [eax], edx
    CallAt(c, 0x006EE9B0, 0x006EEB16);  // 006EEB11 call 0x006EE9B0
    c.esp = c.esp + 0x18u;  // 006EEB16 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006EEB19 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006EEB1D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EEB2A);  // 006EEB25 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006EEB2A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006EEB2E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EEB35 add esp, 0x10
    return Ret(c);  // 006EEB38 ret
}

// BroLvl_mons1_Wait_6DEE60 (006DEE60): the texts death; calls Scr_EndOnString, Scr_Wait, ScriptString_Release; the script interface's 0x9221DC; an SEH frame (the same code as BroLvl_prologue_Wait_4207B0, 0x004207B0, of PROLOGUE)
void BroLvl_mons1_Wait_6DEE60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DEE60 push 0xFFFFFFFF
    Push(c, 0x3602D1u);  // 006DEE62 push 0x3602D1
    c.eax = R32(c.fs_base);  // 006DEE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DEE6D push eax
    W32(c.fs_base, c.esp);  // 006DEE6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006DEE75 push ecx
    Push(c, c.esi);  // 006DEE76 push esi
    c.esi = R32(c.esp + 0x18u);  // 006DEE77 mov esi, [esp+0x18]
    Push(c, 0x831F60u);  // 006DEE7B push 0x831F60
    Push(c, c.ecx);  // 006DEE80 push ecx
    c.eax = c.esp;  // 006DEE81 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 006DEE83 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 006DEE8B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006DEE8F mov [eax], esi
    CallAt(c, 0x0011D930, 0x006DEE96);  // 006DEE91 call 0x0011D930
    c.ecx = R32(c.esp + 0x28u);  // 006DEE96 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006DEE9A add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 006DEE9D mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006DEEA1 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DEEAE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DEEB2 jnp 0x006DEEBD
        Push(c, c.ecx);  // 006DEEB4 push ecx
        CallAt(c, 0x0011E4F0, 0x006DEEBA);  // 006DEEB5 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DEEBA add esp, 0x04
    }
    Push(c, 0x0u);  // 006DEEBD push 0x00
    Push(c, 0x0u);  // 006DEEBF push 0x00
    Push(c, 0x0u);  // 006DEEC1 push 0x00
    c.eax = c.esp + 0x28u;  // 006DEEC3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DEEC7 push eax
    Push(c, c.esi);  // 006DEEC8 push esi
    CallAt(c, R32(0x9221DCu), 0x006DEECF);  // 006DEEC9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006DEECF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006DEED2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006DEED6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DEEE3);  // 006DEEDE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006DEEE3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006DEEE7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006DEEEE pop esi
    c.esp = c.esp + 0x10u;  // 006DEEEF add esp, 0x10
    return Ret(c);  // 006DEEF2 ret
}

// BroLvl_piano_lupo_Wait_6DF730_MONS1 (006DF730): a piece of FUN_00611f10 (+0x120); calls Scr_Wait; the script interface's 0x922210, 0x922D10, 0x922D14 (the same code as BroLvl_piano_lupo_Wait_612030, 0x00612030, of PIANLUPO)
void BroLvl_piano_lupo_Wait_6DF730_MONS1(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 006DF730 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006DF734 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 006DF738 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DF745 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DF749 jnp 0x006DF754
        Push(c, c.ecx);  // 006DF74B push ecx
        CallAt(c, 0x0011E4F0, 0x006DF751);  // 006DF74C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DF751 add esp, 0x04
    }
    Push(c, c.esi);  // 006DF754 push esi
    c.esi = R32(c.esp + 0x8u);  // 006DF755 mov esi, [esp+0x08]
    Push(c, c.esi);  // 006DF759 push esi
    CallAt(c, R32(0x922210u), 0x006DF760);  // 006DF75A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006DF760 add esp, 0x04
    if (c.eax == 0) goto loc_006DF7AA;  // 006DF765 jz 0x006DF7AA
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 006DF767 mov al, byte ptr [esp+0x0C]
    if ((c.eax & 0xFF) == 0x1u) {  // 006DF76D jnz 0x006DF78C
        Push(c, c.esi);  // 006DF76F push esi
        CallAt(c, R32(0x922D10u), 0x006DF776);  // 006DF770 call [0x00922D10]
        c.esp = c.esp + 0x4u;  // 006DF776 add esp, 0x04
        if (c.eax == 0x1u) goto loc_006DF7AA;  // 006DF77C jz 0x006DF7AA
        Push(c, 0x1u);  // 006DF77E push 0x01
        Push(c, c.esi);  // 006DF780 push esi
        CallAt(c, R32(0x922D14u), 0x006DF787);  // 006DF781 call [0x00922D14]
        c.esp = c.esp + 0x8u;  // 006DF787 add esp, 0x08
        c.esi = Pop(c);  // 006DF78A pop esi
        return Ret(c);  // 006DF78B ret
    }
    if ((c.eax & 0xFF) != 0) goto loc_006DF7AA;  // 006DF78E jnz 0x006DF7AA
    Push(c, c.esi);  // 006DF790 push esi
    CallAt(c, R32(0x922D10u), 0x006DF797);  // 006DF791 call [0x00922D10]
    c.esp = c.esp + 0x4u;  // 006DF797 add esp, 0x04
    if (c.eax == 0) goto loc_006DF7AA;  // 006DF79C jz 0x006DF7AA
    Push(c, 0x0u);  // 006DF79E push 0x00
    Push(c, c.esi);  // 006DF7A0 push esi
    CallAt(c, R32(0x922D14u), 0x006DF7A7);  // 006DF7A1 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006DF7A7 add esp, 0x08
loc_006DF7AA:
    c.esi = Pop(c);  // 006DF7AA pop esi
    return Ret(c);  // 006DF7AB ret
}

// BroLvl_mons1_WaitLoop_6DB500 (006DB500): a piece of FUN_00668e60 (+0xB0); calls Scr_Wait; the script interface's 0x9221A4, 0x922188; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_668F10, 0x00668F10, of TROINA)
void BroLvl_mons1_WaitLoop_6DB500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EB4u);  // 006DB500 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 006DB505 push esi
    c.esi = R32(c.esp + 0x34u);  // 006DB506 mov esi, [esp+0x34]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 006DB50C push edi
    if (ua != ub) {  // 006DB50D jz 0x006DB526
        c.edi = R32(c.esp + 0xCu);  // 006DB50F mov edi, [esp+0x0C]
        Push(c, c.esi);  // 006DB513 push esi
        Push(c, c.edi);  // 006DB514 push edi
        CallAt(c, R32(0x9221A4u), 0x006DB51B);  // 006DB515 call [0x009221A4]
        Push(c, c.esi);  // 006DB51B push esi
        Push(c, c.edi);  // 006DB51C push edi
        CallAt(c, R32(0x922188u), 0x006DB523);  // 006DB51D call [0x00922188]
        c.esp = c.esp + 0x10u;  // 006DB523 add esp, 0x10
    }
    c.esi = R32(c.esp + 0x34u);  // 006DB526 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_006DB570;  // 006DB530 jz 0x006DB570
    c.eax = R32(0x921FDCu);  // 006DB532 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB539 jz 0x006DB540
        c.eax = c.eax + 0x4u;  // 006DB53B add eax, 0x04
        goto loc_006DB542;  // 006DB53E jmp 0x006DB542
    }
    c.eax = 0u;  // 006DB540 xor eax, eax
loc_006DB542:
    c.eax = R32(c.eax);  // 006DB542 mov eax, [eax]
    Push(c, c.esi);  // 006DB544 push esi
    Push(c, c.eax);  // 006DB545 push eax
    CallAt(c, R32(0x9221A4u), 0x006DB54C);  // 006DB546 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 006DB54C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006DB551 add esp, 0x08
    if (c.eax != 0) {  // 006DB556 jz 0x006DB55D
        c.eax = c.eax + 0x4u;  // 006DB558 add eax, 0x04
        goto loc_006DB55F;  // 006DB55B jmp 0x006DB55F
    }
    c.eax = 0u;  // 006DB55D xor eax, eax
loc_006DB55F:
    c.eax = R32(c.eax);  // 006DB55F mov eax, [eax]
    Push(c, c.esi);  // 006DB561 push esi
    Push(c, c.eax);  // 006DB562 push eax
    CallAt(c, R32(0x922188u), 0x006DB569);  // 006DB563 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB569 add esp, 0x08
    c.esp = c.esp;  // 006DB56C lea esp, [esp]
loc_006DB570:
    Push(c, 0x3D4CCCCDu);  // 006DB570 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB57A);  // 006DB575 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB57A add esp, 0x04
    goto loc_006DB570;  // 006DB57D jmp 0x006DB570
}

// BroLvl_mons1_RunOn_6EE5B0 (006EE5B0): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430BA0, 0x00430BA0, of PROLOGUE)
void BroLvl_mons1_RunOn_6EE5B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006EE5B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EE5B6 push 0xFFFFFFFF
    Push(c, 0x36114Fu);  // 006EE5B8 push 0x36114F
    Push(c, c.eax);  // 006EE5BD push eax
    W32(c.fs_base, c.esp);  // 006EE5BE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 006EE5C5 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 006EE5C9 mov edx, [esp+0x28]
    Push(c, c.eax);  // 006EE5CD push eax
    Push(c, c.ecx);  // 006EE5CE push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006EE5CF mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006EE5D3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006EE5D5 mov [esp+0x38], esp
    Push(c, c.edx);  // 006EE5D9 push edx
    Push(c, c.ecx);  // 006EE5DA push ecx
    W32(c.eax, c.ecx);  // 006EE5DB mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 006EE5DD lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006EE5E1 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006EE5E3 mov [esp+0x40], esp
    Push(c, c.eax);  // 006EE5E7 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006EE5E8 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006EE5F5);  // 006EE5F0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006EE5F5 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006EE5F9 push ecx
    c.edx = c.esp + 0x28u;  // 006EE5FA lea edx, [esp+0x28]
    Push(c, c.edx);  // 006EE5FE push edx
    Push(c, c.ecx);  // 006EE5FF push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006EE600 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006EE604 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006EE606 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006EE60A mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006EE611);  // 006EE60C call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 006EE611 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006EE615 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006EE61A mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 006EE61F jz 0x006EE62A
        Push(c, c.eax);  // 006EE621 push eax
        CallAt(c, 0x002F5E10, 0x006EE627);  // 006EE622 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE627 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 006EE62A lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006EE62E mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EE63B);  // 006EE636 call 0x0011D640
    c.ecx = R32(c.esp);  // 006EE63B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006EE63E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006EE645 add esp, 0x0C
    return Ret(c);  // 006EE648 ret
}

// BroLvl_kasserine_pass_RunOn_6E5710_MONS1 (006E5710): the texts targetname; calls ScriptString_FromText, ScriptString_Release, FUN_004f4730; the script interface's 0x9221CC; an SEH frame (the same code as BroLvl_kasserine_pass_RunOn_4F4850, 0x004F4850, of KASSPASS)
void BroLvl_kasserine_pass_RunOn_6E5710_MONS1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E5710 push 0xFFFFFFFF
    Push(c, 0x360900u);  // 006E5712 push 0x360900
    c.eax = R32(c.fs_base);  // 006E5717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E571D push eax
    W32(c.fs_base, c.esp);  // 006E571E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006E5725 sub esp, 0x08
    Push(c, c.esi);  // 006E5728 push esi
    Push(c, 0x82DDA8u);  // 006E5729 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 006E572E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 006E5732 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x006E573F);  // 006E573A call 0x0011EB50
    Push(c, 0x0u);  // 006E573F push 0x00
    Push(c, 0x0u);  // 006E5741 push 0x00
    c.eax = c.esp + 0xCu;  // 006E5743 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006E5747 push eax
    c.ecx = c.esp + 0x2Cu;  // 006E5748 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006E574C push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006E574D mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x006E5758);  // 006E5752 call [0x009221CC]
    c.esi = c.eax;  // 006E5758 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006E575A add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 006E5760 jnz 0x006E5764
        c.esi = 0u;  // 006E5762 xor esi, esi
    }
    c.ecx = c.esp + 0x4u;  // 006E5764 lea ecx, [esp+0x04]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 006E5768 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x006E5772);  // 006E576D call 0x0011D640
    if (c.esi == 0) goto loc_006E5791;  // 006E5774 jz 0x006E5791
    if (c.esi == 0xFFFFFFFFu) goto loc_006E5791;  // 006E5779 jz 0x006E5791
    c.edx = R32(c.esp + 0x1Cu);  // 006E577B mov edx, [esp+0x1C]
    Push(c, c.esi);  // 006E577F push esi
    Push(c, c.ecx);  // 006E5780 push ecx
    c.eax = c.esp;  // 006E5781 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006E5783 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006E5787 mov [eax], edx
    CallAt(c, 0x006E55F0, 0x006E578E);  // 006E5789 call 0x006E55F0
    c.esp = c.esp + 0x8u;  // 006E578E add esp, 0x08
loc_006E5791:
    c.ecx = c.esp + 0x20u;  // 006E5791 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006E5795 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E57A2);  // 006E579D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006E57A2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006E57A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E57AD pop esi
    c.esp = c.esp + 0x14u;  // 006E57AE add esp, 0x14
    return Ret(c);  // 006E57B1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2DD0) { decomp::BroLvl_mons1_WaitLoop_6D2DD0(ctx); }
DECOMP_FUNC(006D5740) { decomp::BroLvl_mons1_WaitTill_6D5740(ctx); }
DECOMP_FUNC(006DD310) { decomp::BroLvl_mons1_WaitTill_6DD310(ctx); }
DECOMP_FUNC(006DEA10) { decomp::BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEA10(ctx); }
DECOMP_FUNC(006E3F80) { decomp::BroLvl_mons1_WaitFramesLoop_6E3F80(ctx); }
DECOMP_FUNC(006E6540) { decomp::BroLvl_mons1_RunOn_6E6540(ctx); }
DECOMP_FUNC(006F2560) { decomp::BroLvl_mons1_RunOn_6F2560(ctx); }
DECOMP_FUNC(006F25F0) { decomp::BroLvl_mons1_RunOn_6F25F0(ctx); }
DECOMP_FUNC(007026C0) { decomp::BroLvl_mons1_LevelScript_mons1_CallFunctionByHash_WaitTill_7026C0(ctx); }
DECOMP_FUNC(006EE7F0) { decomp::BroLvl_piano_lupo_RunOn_6EE7F0_MONS1(ctx); }
DECOMP_FUNC(006E30C0) { decomp::BroLvl_mons1_RunOn_6E30C0(ctx); }
DECOMP_FUNC(006E3030) { decomp::BroLvl_mons1_RunOn_6E3030(ctx); }
DECOMP_FUNC(006E76A0) { decomp::BroLvl_mons1_RunOn_6E76A0(ctx); }
DECOMP_FUNC(006E7730) { decomp::BroLvl_mons1_RunOn_6E7730(ctx); }
DECOMP_FUNC(006EEAB0) { decomp::BroLvl_piano_lupo_RunOn_6EEAB0_MONS1(ctx); }
DECOMP_FUNC(006DEE60) { decomp::BroLvl_mons1_Wait_6DEE60(ctx); }
DECOMP_FUNC(006DF730) { decomp::BroLvl_piano_lupo_Wait_6DF730_MONS1(ctx); }
DECOMP_FUNC(006DB500) { decomp::BroLvl_mons1_WaitLoop_6DB500(ctx); }
DECOMP_FUNC(006EE5B0) { decomp::BroLvl_mons1_RunOn_6EE5B0(ctx); }
DECOMP_FUNC(006E5710) { decomp::BroLvl_kasserine_pass_RunOn_6E5710_MONS1(ctx); }
