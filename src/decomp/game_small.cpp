// Small game functions: server set-up, entity script methods (look targets, turning, sounds, spawning), HUD
// elements, rumble, and front-end menus, dialogs and movie streams.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Path_RemainingLength: a path's remaining length in xmm0: 0 when it has no points (+0x380), else +0x3b8 plus +0x3b0, the last segment's +0x3c8 when at the end, and the lengths (+0x14 of 0x1c-byte points) from the current point back to the first (+0x386)
void Path_RemainingLength(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 001FAB40 push esi
    SetLow16(c.esi, uint32_t(R16(c.ecx + 0x380u)));  // 001FAB41 mov si, [ecx+0x380]
    // test si, si
    if (int16_t(((c.esi & 0xFFFF) & (c.esi & 0xFFFF))) == 0) {  // 001FAB4B jnz 0x001FAB52
        c.xmm[0] = X86Xmm{};  // 001FAB4D xorps xmm0, xmm0
        c.esi = Pop(c);  // 001FAB50 pop esi
        return Ret(c);  // 001FAB51 ret
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x388u)));  // 001FAB52 mov ax, [ecx+0x388]
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x386u)));  // 001FAB59 mov dx, [ecx+0x386]
    flags_a = (c.eax & 0xFFFF); flags_b = (c.edx & 0xFFFF);  // 001FAB60 cmp ax, dx
    LoadSS(c, 0, R32(c.ecx + 0x3B8u));  // 001FAB63 movss xmm0, dword ptr [ecx+0x3B8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x3B0u);  // 001FAB6B addss xmm0, [ecx+0x3B0]
    if ((flags_a & 0xFFFFu) != (flags_b & 0xFFFFu)) {  // 001FAB73 jz 0x001FABB7
        c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 001FAB75 movsx eax, ax
        c.esi = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001FAB78 movsx esi, si
        c.eax = c.eax - 1u;  // 001FAB7B dec eax
        flags_a = c.esi; c.esi = c.esi - 0x2u;  // 001FAB7C sub esi, 0x02
        // cmp eax, esi
        if (c.eax == c.esi) {  // 001FAB81 jnz 0x001FAB93
            LoadSS(c, 1, R32(c.ecx + 0x3C8u));  // 001FAB83 movss xmm1, dword ptr [ecx+0x3C8]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 001FAB8B addss xmm1, xmm0
            c.xmm[0] = c.xmm[1];  // 001FAB8F movaps xmm0, xmm1
            c.eax = c.eax - 1u;  // 001FAB92 dec eax
        }
        c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 001FAB93 movsx edx, dx
        // cmp eax, edx
        if (int32_t(c.eax) < int32_t(c.edx)) {  // 001FAB98 jl 0x001FABB7
            c.esi = Pop(c);  // 001FABB7 pop esi
            return Ret(c);  // 001FABB8 ret
        }
        c.esi = c.eax;  // 001FAB9A mov esi, eax
        c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));  // 001FAB9C imul esi, esi, 0x1C
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 001FAB9F sub eax, edx
        c.ecx = c.esi + c.ecx * 1 + 0x14u;  // 001FABA1 lea ecx, [esi+ecx*1+0x14]
        c.eax = c.eax + 1u;  // 001FABA5 inc eax
        do {
            LoadSS(c, 1, R32(c.ecx));  // 001FABA6 movss xmm1, dword ptr [ecx]
            flags_a = c.ecx; c.ecx = c.ecx - 0x1Cu;  // 001FABAA sub ecx, 0x1C
            c.eax = c.eax - 1u; flags_a = c.eax;  // 001FABAD dec eax
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 001FABAE addss xmm1, xmm0
            c.xmm[0] = c.xmm[1];  // 001FABB2 movaps xmm0, xmm1
        } while (flags_a != 0);  // 001FABB5 jnz 0x001FABA6
    }
    c.esi = Pop(c);  // 001FABB7 pop esi
    return Ret(c);  // 001FABB8 ret
}

// SV_AddOperatorCommands: the server's operator commands added once (0x2ba680 for each name and handler)
void SV_AddOperatorCommands(X86Context& c) {
    c.eax = R32(0x98F2CCu);  // 002F4770 mov eax, [0x0098F2CC]
    // test eax, eax
    if (c.eax == 0) {  // 002F4777 jnz 0x002F48AD
        Push(c, 0x2CFC20u);  // 002F477D push 0x2CFC20
        Push(c, 0x82ABDCu);  // 002F4782 push 0x82ABDC
        W32(0x98F2CCu, 0x1u);  // 002F4787 mov dword ptr [0x0098F2CC], 0x01
        CallAt(c, 0x002BA680, 0x002F4796);  // 002F4791 call 0x002BA680
        Push(c, 0x2CFBA0u);  // 002F4796 push 0x2CFBA0
        Push(c, 0x82C874u);  // 002F479B push 0x82C874
        CallAt(c, 0x002BA680, 0x002F47A5);  // 002F47A0 call 0x002BA680
        Push(c, 0x2C00B0u);  // 002F47A5 push 0x2C00B0
        Push(c, 0x82ABF4u);  // 002F47AA push 0x82ABF4
        CallAt(c, 0x002BA680, 0x002F47B4);  // 002F47AF call 0x002BA680
        Push(c, 0x2C0100u);  // 002F47B4 push 0x2C0100
        Push(c, 0x832F1Cu);  // 002F47B9 push 0x832F1C
        CallAt(c, 0x002BA680, 0x002F47C3);  // 002F47BE call 0x002BA680
        Push(c, 0x2A8870u);  // 002F47C3 push 0x2A8870
        Push(c, 0x832F10u);  // 002F47C8 push 0x832F10
        CallAt(c, 0x002BA680, 0x002F47D2);  // 002F47CD call 0x002BA680
        Push(c, 0x2A8840u);  // 002F47D2 push 0x2A8840
        Push(c, 0x832F08u);  // 002F47D7 push 0x832F08
        CallAt(c, 0x002BA680, 0x002F47E1);  // 002F47DC call 0x002BA680
        Push(c, 0x2CFA40u);  // 002F47E1 push 0x2CFA40
        Push(c, 0x82C894u);  // 002F47E6 push 0x82C894
        CallAt(c, 0x002BA680, 0x002F47F0);  // 002F47EB call 0x002BA680
        Push(c, 0x2CF920u);  // 002F47F0 push 0x2CF920
        Push(c, 0x82C51Cu);  // 002F47F5 push 0x82C51C
        CallAt(c, 0x002BA680, 0x002F47FF);  // 002F47FA call 0x002BA680
        c.esp = c.esp + 0x40u;  // 002F47FF add esp, 0x40
        Push(c, 0x2F3F40u);  // 002F4802 push 0x2F3F40
        Push(c, 0x832F00u);  // 002F4807 push 0x832F00
        CallAt(c, 0x002BA680, 0x002F4811);  // 002F480C call 0x002BA680
        Push(c, 0x2F3F40u);  // 002F4811 push 0x2F3F40
        Push(c, 0x832EFCu);  // 002F4816 push 0x832EFC
        CallAt(c, 0x002BA680, 0x002F4820);  // 002F481B call 0x002BA680
        Push(c, 0x2F3F40u);  // 002F4820 push 0x2F3F40
        Push(c, 0x832FA8u);  // 002F4825 push 0x832FA8
        CallAt(c, 0x002BA680, 0x002F482F);  // 002F482A call 0x002BA680
        Push(c, 0x2F4550u);  // 002F482F push 0x2F4550
        Push(c, 0x832EF0u);  // 002F4834 push 0x832EF0
        CallAt(c, 0x002BA680, 0x002F483E);  // 002F4839 call 0x002BA680
        Push(c, 0x2F4510u);  // 002F483E push 0x2F4510
        Push(c, 0x832EDCu);  // 002F4843 push 0x832EDC
        CallAt(c, 0x002BA680, 0x002F484D);  // 002F4848 call 0x002BA680
        Push(c, 0x2C5130u);  // 002F484D push 0x2C5130
        Push(c, 0x832EC8u);  // 002F4852 push 0x832EC8
        CallAt(c, 0x002BA680, 0x002F485C);  // 002F4857 call 0x002BA680
        Push(c, 0x2C5200u);  // 002F485C push 0x2C5200
        Push(c, 0x832EB8u);  // 002F4861 push 0x832EB8
        CallAt(c, 0x002BA680, 0x002F486B);  // 002F4866 call 0x002BA680
        Push(c, 0x2C51A0u);  // 002F486B push 0x2C51A0
        Push(c, 0x832EA4u);  // 002F4870 push 0x832EA4
        CallAt(c, 0x002BA680, 0x002F487A);  // 002F4875 call 0x002BA680
        c.esp = c.esp + 0x40u;  // 002F487A add esp, 0x40
        Push(c, 0x2C5140u);  // 002F487D push 0x2C5140
        Push(c, 0x832E94u);  // 002F4882 push 0x832E94
        CallAt(c, 0x002BA680, 0x002F488C);  // 002F4887 call 0x002BA680
        Push(c, 0x2A8880u);  // 002F488C push 0x2A8880
        Push(c, 0x832E88u);  // 002F4891 push 0x832E88
        CallAt(c, 0x002BA680, 0x002F489B);  // 002F4896 call 0x002BA680
        Push(c, 0x2AF760u);  // 002F489B push 0x2AF760
        Push(c, 0x832E7Cu);  // 002F48A0 push 0x832E7C
        CallAt(c, 0x002BA680, 0x002F48AA);  // 002F48A5 call 0x002BA680
        c.esp = c.esp + 0x18u;  // 002F48AA add esp, 0x18
    }
    return Ret(c);  // 002F48AD ret
}

// SV_Init: the server's commands added and its dvars registered, the handles kept
void SV_Init(X86Context& c) {
    CallAt(c, 0x002F4770, 0x002F48E5);  // 002F48E0 call 0x002F4770
    Push(c, 0x24u);  // 002F48E5 push 0x24
    Push(c, 0x82E058u);  // 002F48E7 push 0x82E058
    Push(c, 0x832FECu);  // 002F48EC push 0x832FEC
    CallAt(c, 0x0029C2D0, 0x002F48F6);  // 002F48F1 call 0x0029C2D0
    Push(c, 0x44u);  // 002F48F6 push 0x44
    Push(c, 0x832C10u);  // 002F48F8 push 0x832C10
    Push(c, 0x835230u);  // 002F48FD push 0x835230
    W32(0x929BF0u, c.eax);  // 002F4902 mov [0x00929BF0], eax
    CallAt(c, 0x0029C2D0, 0x002F490C);  // 002F4907 call 0x0029C2D0
    Push(c, 0x0u);  // 002F490C push 0x00
    Push(c, 0x82E098u);  // 002F490E push 0x82E098
    Push(c, 0x832C00u);  // 002F4913 push 0x832C00
    W32(0x929C08u, c.eax);  // 002F4918 mov [0x00929C08], eax
    CallAt(c, 0x0029C2D0, 0x002F4922);  // 002F491D call 0x0029C2D0
    Push(c, 0x48u);  // 002F4922 push 0x48
    Push(c, 0x82E098u);  // 002F4924 push 0x82E098
    Push(c, 0x8340D0u);  // 002F4929 push 0x8340D0
    W32(0x929CCCu, c.eax);  // 002F492E mov [0x00929CCC], eax
    CallAt(c, 0x0029C2D0, 0x002F4938);  // 002F4933 call 0x0029C2D0
    Push(c, 0x48u);  // 002F4938 push 0x48
    Push(c, 0x82E098u);  // 002F493A push 0x82E098
    Push(c, 0x8340DCu);  // 002F493F push 0x8340DC
    CallAt(c, 0x0029C2D0, 0x002F4949);  // 002F4944 call 0x0029C2D0
    Push(c, 0x48u);  // 002F4949 push 0x48
    Push(c, 0x82DFEBu);  // 002F494B push 0x82DFEB
    Push(c, 0x8340C8u);  // 002F4950 push 0x8340C8
    W32(0x93E6BCu, c.eax);  // 002F4955 mov [0x0093E6BC], eax
    CallAt(c, 0x0029C2D0, 0x002F495F);  // 002F495A call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F495F add esp, 0x48
    Push(c, 0x48u);  // 002F4962 push 0x48
    Push(c, 0x82DFEBu);  // 002F4964 push 0x82DFEB
    Push(c, 0x8340BCu);  // 002F4969 push 0x8340BC
    CallAt(c, 0x0029C2D0, 0x002F4973);  // 002F496E call 0x0029C2D0
    Push(c, 0x48u);  // 002F4973 push 0x48
    Push(c, 0x82DFEBu);  // 002F4975 push 0x82DFEB
    Push(c, 0x8340A8u);  // 002F497A push 0x8340A8
    CallAt(c, 0x0029C2D0, 0x002F4984);  // 002F497F call 0x0029C2D0
    Push(c, 0x48u);  // 002F4984 push 0x48
    Push(c, 0x82DFEBu);  // 002F4986 push 0x82DFEB
    Push(c, 0x834090u);  // 002F498B push 0x834090
    CallAt(c, 0x0029C2D0, 0x002F4995);  // 002F4990 call 0x0029C2D0
    Push(c, 0x100u);  // 002F4995 push 0x100
    Push(c, 0x82DFEBu);  // 002F499A push 0x82DFEB
    Push(c, 0x8344C8u);  // 002F499F push 0x8344C8
    CallAt(c, 0x0029C2D0, 0x002F49A9);  // 002F49A4 call 0x0029C2D0
    Push(c, 0x0u);  // 002F49A9 push 0x00
    Push(c, 0x82E098u);  // 002F49AB push 0x82E098
    Push(c, 0x832BF0u);  // 002F49B0 push 0x832BF0
    CallAt(c, 0x0029C2D0, 0x002F49BA);  // 002F49B5 call 0x0029C2D0
    Push(c, 0x40u);  // 002F49BA push 0x40
    Push(c, 0x82E098u);  // 002F49BC push 0x82E098
    Push(c, 0x82C89Cu);  // 002F49C1 push 0x82C89C
    W32(0x929B5Cu, c.eax);  // 002F49C6 mov [0x00929B5C], eax
    CallAt(c, 0x0029C2D0, 0x002F49D0);  // 002F49CB call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F49D0 add esp, 0x48
    Push(c, 0x0u);  // 002F49D3 push 0x00
    Push(c, 0x82E058u);  // 002F49D5 push 0x82E058
    Push(c, 0x832BD8u);  // 002F49DA push 0x832BD8
    W32(0x93F800u, c.eax);  // 002F49DF mov [0x0093F800], eax
    CallAt(c, 0x0029C2D0, 0x002F49E9);  // 002F49E4 call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 002F49E9 add esp, 0x0C
    W32(0x933EE0u, c.eax);  // 002F49EC mov [0x00933EE0], eax
    return Ret(c);  // 002F49F1 ret
}

// Scr_TeamFromString: the team number of the script string (esi) written to edi (0..5 by name); false and 0 for an unknown name
void Scr_TeamFromString(X86Context& c) {
    Push(c, c.esi);  // 002F4A50 push esi
    Push(c, 0x984B08u);  // 002F4A51 push 0x984B08
    CallAt(c, 0x0011D820, 0x002F4A5B);  // 002F4A56 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A5B add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A60 jz 0x002F4A6B
        W32(c.edi, 0x0u);  // 002F4A62 mov dword ptr [edi], 0x00
        SetLow8(c.eax, 0x1u);  // 002F4A68 mov al, 0x01
        return Ret(c);  // 002F4A6A ret
    }
    Push(c, c.esi);  // 002F4A6B push esi
    Push(c, 0x984AC4u);  // 002F4A6C push 0x984AC4
    CallAt(c, 0x0011D820, 0x002F4A76);  // 002F4A71 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A76 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A7B jz 0x002F4A86
        W32(c.edi, 0x1u);  // 002F4A7D mov dword ptr [edi], 0x01
        SetLow8(c.eax, 0x1u);  // 002F4A83 mov al, 0x01
        return Ret(c);  // 002F4A85 ret
    }
    Push(c, c.esi);  // 002F4A86 push esi
    Push(c, 0x984B74u);  // 002F4A87 push 0x984B74
    CallAt(c, 0x0011D820, 0x002F4A91);  // 002F4A8C call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A91 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A96 jz 0x002F4AA1
        W32(c.edi, 0x2u);  // 002F4A98 mov dword ptr [edi], 0x02
        SetLow8(c.eax, 0x1u);  // 002F4A9E mov al, 0x01
        return Ret(c);  // 002F4AA0 ret
    }
    Push(c, c.esi);  // 002F4AA1 push esi
    Push(c, 0x984B04u);  // 002F4AA2 push 0x984B04
    CallAt(c, 0x0011D820, 0x002F4AAC);  // 002F4AA7 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AAC add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4AB1 jz 0x002F4ABC
        W32(c.edi, 0x3u);  // 002F4AB3 mov dword ptr [edi], 0x03
        SetLow8(c.eax, 0x1u);  // 002F4AB9 mov al, 0x01
        return Ret(c);  // 002F4ABB ret
    }
    Push(c, c.esi);  // 002F4ABC push esi
    Push(c, 0x984AE0u);  // 002F4ABD push 0x984AE0
    CallAt(c, 0x0011D820, 0x002F4AC7);  // 002F4AC2 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AC7 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4ACC jz 0x002F4AD7
        W32(c.edi, 0x4u);  // 002F4ACE mov dword ptr [edi], 0x04
        SetLow8(c.eax, 0x1u);  // 002F4AD4 mov al, 0x01
        return Ret(c);  // 002F4AD6 ret
    }
    Push(c, c.esi);  // 002F4AD7 push esi
    Push(c, 0x984B48u);  // 002F4AD8 push 0x984B48
    CallAt(c, 0x0011D820, 0x002F4AE2);  // 002F4ADD call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AE2 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4AE7 jz 0x002F4AF2
        W32(c.edi, 0x5u);  // 002F4AE9 mov dword ptr [edi], 0x05
        SetLow8(c.eax, 0x1u);  // 002F4AEF mov al, 0x01
        return Ret(c);  // 002F4AF1 ret
    }
    W32(c.edi, 0x0u);  // 002F4AF2 mov dword ptr [edi], 0x00
    SetLow8(c.eax, (0u));  // 002F4AF8 xor al, al
    return Ret(c);  // 002F4AFA ret
}

// SetFlag95F91F_IfZero: the flag 0x95f91f set to whether the argument byte is 0
void SetFlag95F91F_IfZero(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002F5140 mov al, [esp+0x04]
    // test al, al
    SetLow8(c.eax, (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) ? 1u : 0u);  // 002F5146 setz al
    W8(0x95F91Fu, uint8_t((c.eax & 0xFF)));  // 002F5149 mov [0x0095F91F], al
    return Ret(c);  // 002F514E ret
}

// Crt_CallFree: the argument passed on to 0x1ef056
void Crt_CallFree(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5340 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002F5344 push eax
    CallAt(c, 0x001EF056, 0x002F534A);  // 002F5345 call 0x001EF056
    c.esp = c.esp + 0x4u;  // 002F534A add esp, 0x04
    return Ret(c);  // 002F534D ret
}

// HudElem_SetDefaultScale: the float at +0x34 of the HUD element set to 0x82eed0 when there is one
void HudElem_SetDefaultScale(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F60F0 mov eax, [esp+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 002F60F6 jz 0x002F6105
        LoadSS(c, 0, R32(0x82EED0u));  // 002F60F8 movss xmm0, dword ptr [0x0082EED0]
        W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F6100 movss [eax+0x34], xmm0
    }
    return Ret(c);  // 002F6105 ret
}

// GScr_ClearLookTarget: entity method: the look target of the entity's actor (+0x248) cleared, for a valid handle
void GScr_ClearLookTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6950 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6954 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6956 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6960 jnl 0x002F69C6
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6962 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6969 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F696E jnz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6970 mov eax, [eax*8+0x97A968]
        c.ecx = 0u;  // 002F6977 xor ecx, ecx
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 002F697B jz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.eax = R32(c.eax + 0x248u);  // 002F697D mov eax, [eax+0x248]
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 002F6985 jz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.xmm[0] = X86Xmm{};  // 002F6987 xorps xmm0, xmm0
        W32(c.eax + 0x1C8u, c.ecx);  // 002F698A mov [eax+0x1C8], ecx
        W32(c.eax + 0x1CCu, c.ecx);  // 002F6990 mov [eax+0x1CC], ecx
        W32(c.eax + 0x1D0u, c.xmm[0].u[0]);  // 002F6996 movss [eax+0x1D0], xmm0
        W32(c.eax + 0x1D4u, c.xmm[0].u[0]);  // 002F699E movss [eax+0x1D4], xmm0
        W32(c.eax + 0x1D8u, c.xmm[0].u[0]);  // 002F69A6 movss [eax+0x1D8], xmm0
        W32(c.eax + 0x1DCu, c.xmm[0].u[0]);  // 002F69AE movss [eax+0x1DC], xmm0
        W32(c.eax + 0x1E0u, c.xmm[0].u[0]);  // 002F69B6 movss [eax+0x1E0], xmm0
        W32(c.eax + 0x1E4u, c.xmm[0].u[0]);  // 002F69BE movss [eax+0x1E4], xmm0
    }
    return Ret(c);  // 002F69C6 ret
}

// GScr_SetLookAtPoint: entity method: the actor's look target set to the point (an error when the actor cannot look)
void GScr_SetLookAtPoint(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6AC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6AC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6AC6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6AD0 jnl 0x002F6B69
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6AD6 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6ADD shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6AE2 jnz 0x002F6B69
            return Ret(c);  // 002F6B69 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6AE8 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6AF1 jz 0x002F6B69
            return Ret(c);  // 002F6B69 ret
        }
        Push(c, c.esi);  // 002F6AF3 push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6AF4 mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6AFC jz 0x002F6B68
            c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 002F6AFE cvtsi2ss xmm1, [eax+0x350]
            c.xmm[0] = X86Xmm{};  // 002F6B06 xorps xmm0, xmm0
            // comiss xmm0, xmm1
            if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 002F6B0C jb 0x002F6B1E
                Push(c, 0x831938u);  // 002F6B0E push 0x831938
                CallAt(c, 0x002A93D0, 0x002F6B18);  // 002F6B13 call 0x002A93D0
                c.xmm[0] = X86Xmm{};  // 002F6B18 xorps xmm0, xmm0
                c.esp = c.esp + 0x4u;  // 002F6B1B add esp, 0x04
            }
            c.eax = R32(c.esp + 0xCu);  // 002F6B1E mov eax, [esp+0x0C]
            W32(c.esi + 0x1C8u, 0x1u);  // 002F6B22 mov dword ptr [esi+0x1C8], 0x01
            W32(c.esi + 0x1CCu, 0x0u);  // 002F6B2C mov dword ptr [esi+0x1CC], 0x00
            c.ecx = R32(c.eax);  // 002F6B36 mov ecx, [eax]
            W32(c.esi + 0x1D0u, c.ecx);  // 002F6B38 mov [esi+0x1D0], ecx
            c.edx = R32(c.eax + 0x4u);  // 002F6B3E mov edx, [eax+0x04]
            W32(c.esi + 0x1D4u, c.edx);  // 002F6B41 mov [esi+0x1D4], edx
            c.eax = R32(c.eax + 0x8u);  // 002F6B47 mov eax, [eax+0x08]
            W32(c.esi + 0x1D8u, c.eax);  // 002F6B4A mov [esi+0x1D8], eax
            W32(c.esi + 0x1DCu, c.xmm[0].u[0]);  // 002F6B50 movss [esi+0x1DC], xmm0
            W32(c.esi + 0x1E0u, c.xmm[0].u[0]);  // 002F6B58 movss [esi+0x1E0], xmm0
            W32(c.esi + 0x1E4u, c.xmm[0].u[0]);  // 002F6B60 movss [esi+0x1E4], xmm0
        }
        c.esi = Pop(c);  // 002F6B68 pop esi
    }
    return Ret(c);  // 002F6B69 ret
}

// GScr_ClearAimFlag: entity method: the word +0x200 of the entity's actor cleared, for a valid handle
void GScr_ClearAimFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6CF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6CF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6CF6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6D00 jnl 0x002F6D2F
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D02 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6D09 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6D0E jnz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D10 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6D19 jz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        c.eax = R32(c.eax + 0x248u);  // 002F6D1B mov eax, [eax+0x248]
        // test eax, eax
        if (c.eax == 0) {  // 002F6D23 jz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        W32(c.eax + 0x200u, 0x0u);  // 002F6D25 mov dword ptr [eax+0x200], 0x00
    }
    return Ret(c);  // 002F6D2F ret
}

// GScr_SetTurnSpeed: entity method: the actor's turn speed set from the argument (scaled by 0x83ee64), mode 2 (an error when it has no actor)
void GScr_SetTurnSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6F40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6F44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6F46 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6F50 jnl 0x002F6FAD
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6F52 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6F59 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6F5E jnz 0x002F6FAD
            return Ret(c);  // 002F6FAD ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6F60 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6F69 jz 0x002F6FAD
            return Ret(c);  // 002F6FAD ret
        }
        Push(c, c.esi);  // 002F6F6B push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6F6C mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6F74 jz 0x002F6FAC
            // cmp byte ptr [eax+0x297], 0x02
            if ((uint32_t(R8(c.eax + 0x297u)) & 0xFFu) == (0x2u & 0xFFu)) {  // 002F6F7D jnz 0x002F6F8C
                Push(c, 0x8319F4u);  // 002F6F7F push 0x8319F4
                CallAt(c, 0x002A93D0, 0x002F6F89);  // 002F6F84 call 0x002A93D0
                c.esp = c.esp + 0x4u;  // 002F6F89 add esp, 0x04
            }
            LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F6F8C movss xmm0, dword ptr [esp+0x0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 002F6F92 mulss xmm0, [0x0083EE64]
            W32(c.esi + 0x1B0u, 0x2u);  // 002F6F9A mov dword ptr [esi+0x1B0], 0x02
            W32(c.esi + 0x1B8u, c.xmm[0].u[0]);  // 002F6FA4 movss [esi+0x1B8], xmm0
        }
        c.esi = Pop(c);  // 002F6FAC pop esi
    }
    return Ret(c);  // 002F6FAD ret
}

// GScr_SetTurnRange: entity method: the actor's turn range set from the two arguments (scaled by 0x83ee64), mode 2
void GScr_SetTurnRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6FB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6FB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6FB6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6FC0 jnl 0x002F7033
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6FC2 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6FC9 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6FCE jnz 0x002F7033
            return Ret(c);  // 002F7033 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6FD0 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6FD9 jz 0x002F7033
            return Ret(c);  // 002F7033 ret
        }
        Push(c, c.esi);  // 002F6FDB push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6FDC mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6FE4 jz 0x002F7032
            // cmp byte ptr [eax+0x297], 0x02
            if ((uint32_t(R8(c.eax + 0x297u)) & 0xFFu) == (0x2u & 0xFFu)) {  // 002F6FED jnz 0x002F6FFC
                Push(c, 0x8319F4u);  // 002F6FEF push 0x8319F4
                CallAt(c, 0x002A93D0, 0x002F6FF9);  // 002F6FF4 call 0x002A93D0
                c.esp = c.esp + 0x4u;  // 002F6FF9 add esp, 0x04
            }
            LoadSS(c, 0, R32(0x83EE64u));  // 002F6FFC movss xmm0, dword ptr [0x0083EE64]
            LoadSS(c, 1, R32(c.esp + 0xCu));  // 002F7004 movss xmm1, dword ptr [esp+0x0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F700A mulss xmm1, xmm0
            W32(c.esi + 0x1B4u, c.xmm[1].u[0]);  // 002F700E movss [esi+0x1B4], xmm1
            LoadSS(c, 1, R32(c.esp + 0x10u));  // 002F7016 movss xmm1, dword ptr [esp+0x10]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F701C mulss xmm1, xmm0
            W32(c.esi + 0x1B0u, 0x1u);  // 002F7020 mov dword ptr [esi+0x1B0], 0x01
            W32(c.esi + 0x1B8u, c.xmm[1].u[0]);  // 002F702A movss [esi+0x1B8], xmm1
        }
        c.esi = Pop(c);  // 002F7032 pop esi
    }
    return Ret(c);  // 002F7033 ret
}

// GScr_GetEntityScriptObject: the script object (+0x224) of the entity the handle names; 0 for a bad handle
void GScr_GetEntityScriptObject(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9AD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9AD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9AD6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F9AE0 jnl 0x002F9AFB
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9AE2 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F9AE9 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F9AEE jnz 0x002F9AFB
            c.eax = 0u;  // 002F9AFB xor eax, eax
            return Ret(c);  // 002F9AFD ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9AF0 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax != 0) {  // 002F9AF9 jnz 0x002F9AFE
            c.eax = R32(c.eax + 0x224u);  // 002F9AFE mov eax, [eax+0x224]
            return Ret(c);  // 002F9B04 ret
        }
    }
    c.eax = 0u;  // 002F9AFB xor eax, eax
    return Ret(c);  // 002F9AFD ret
    c.eax = R32(c.eax + 0x224u);  // 002F9AFE mov eax, [eax+0x224]
    return Ret(c);  // 002F9B04 ret
}

// Entity_SetOriginReset: the entity's origin set to the vector (also kept at +0x150), its velocity and angular speed cleared
void Entity_SetOriginReset(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB160 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 002FB164 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 002FB168 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002FB16A xorps xmm0, xmm0
    W32(c.eax + 0x44u, c.edx);  // 002FB16D mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x4u);  // 002FB170 mov edx, [ecx+0x04]
    W32(c.eax + 0x48u, c.edx);  // 002FB173 mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x8u);  // 002FB176 mov edx, [ecx+0x08]
    W32(c.eax + 0x4Cu, c.edx);  // 002FB179 mov [eax+0x4C], edx
    c.edx = 0u;  // 002FB17C xor edx, edx
    W32(c.eax + 0x38u, c.edx);  // 002FB17E mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002FB181 mov [eax+0x3C], edx
    W32(c.eax + 0x40u, c.edx);  // 002FB184 mov [eax+0x40], edx
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002FB187 movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002FB18C movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002FB191 movss [eax+0x50], xmm0
    c.edx = R32(c.ecx);  // 002FB196 mov edx, [ecx]
    W32(c.eax + 0x150u, c.edx);  // 002FB198 mov [eax+0x150], edx
    c.edx = R32(c.ecx + 0x4u);  // 002FB19E mov edx, [ecx+0x04]
    W32(c.eax + 0x154u, c.edx);  // 002FB1A1 mov [eax+0x154], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002FB1A7 mov ecx, [ecx+0x08]
    W32(c.eax + 0x158u, c.ecx);  // 002FB1AA mov [eax+0x158], ecx
    return Ret(c);  // 002FB1B0 ret
}

// GScr_SetAnimTreeFlags: entity method: the anim tree's flags word (+0x4a of +0x244) set from the argument and passed on (0x200a00) when it has a tree
void GScr_SetAnimTreeFlags(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD426 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002FD430 jnl 0x002FD481
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD432 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002FD439 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002FD43E jnz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD440 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002FD449 jz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.ecx = R32(c.eax + 0x244u);  // 002FD44B mov ecx, [eax+0x244]
        // test ecx, ecx
        if (c.ecx == 0) {  // 002FD453 jz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.edx = R32(c.esp + 0x8u);  // 002FD455 mov edx, [esp+0x08]
        SetLow16(c.edx, uint32_t(R16(c.edx)));  // 002FD459 mov dx, [edx]
        W16(c.ecx + 0x4Au, uint16_t((c.edx & 0xFFFF)));  // 002FD45C mov [ecx+0x4A], dx
        c.ecx = R32(c.eax + 0x23Cu);  // 002FD460 mov ecx, [eax+0x23C]
        flags_a = c.ecx;  // 002FD466 test ecx, ecx
        W16(c.esp + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 002FD468 mov [esp+0x04], dx
        if (flags_a != 0) {  // 002FD46D jnz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.ecx = R32(c.esp + 0x4u);  // 002FD46F mov ecx, [esp+0x04]
        Push(c, c.ebx);  // 002FD473 push ebx
        c.ebx = R32(c.eax + 0x244u);  // 002FD474 mov ebx, [eax+0x244]
        Push(c, c.ecx);  // 002FD47A push ecx
        CallAt(c, 0x00200A00, 0x002FD480);  // 002FD47B call 0x00200A00
        c.ebx = Pop(c);  // 002FD480 pop ebx
    }
    return Ret(c);  // 002FD481 ret
}

// Vehicle_DrawCountWarning: the warning text drawn when the active vehicle list (0x95f4a4) is not complete
void Vehicle_DrawCountWarning(X86Context& c) {
    c.ecx = R32(0x95F4A4u);  // 002FD6E0 mov ecx, [0x0095F4A4]
    c.esp = c.esp - 0x10u;  // 002FD6E6 sub esp, 0x10
    // test ecx, ecx
    if (c.ecx != 0) {  // 002FD6EB jz 0x002FD735
        CallAt(c, 0x000445D0, 0x002FD6F2);  // 002FD6ED call 0x000445D0
        // test al, al
        if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 002FD6F4 jz 0x002FD735
            c.esp = c.esp + 0x10u;  // 002FD735 add esp, 0x10
            return Ret(c);  // 002FD738 ret
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD6F6 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1] = X86Xmm{};  // 002FD6FE xorps xmm1, xmm1
        Push(c, 0x3F800000u);  // 002FD701 push 0x3F800000
        Push(c, 0x0u);  // 002FD706 push 0x00
        Push(c, 0x14u);  // 002FD708 push 0x14
        Push(c, 0x14u);  // 002FD70A push 0x14
        Push(c, 0x83234Cu);  // 002FD70C push 0x83234C
        c.eax = c.esp + 0x14u;  // 002FD711 lea eax, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002FD715 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FD71B movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002FD721 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002FD727 movss [esp+0x20], xmm0
        CallAt(c, 0x0023BF30, 0x002FD732);  // 002FD72D call 0x0023BF30
        c.esp = c.esp + 0x14u;  // 002FD732 add esp, 0x14
    }
    c.esp = c.esp + 0x10u;  // 002FD735 add esp, 0x10
    return Ret(c);  // 002FD738 ret
}

// Scr_FreeStrings: the script string table (0x95f4cc in esi) freed (0x2c8bc0)
void Scr_FreeStrings(X86Context& c) {
    Push(c, c.esi);  // 002FF840 push esi
    c.esi = R32(0x95F4CCu);  // 002FF841 mov esi, [0x0095F4CC]
    CallAt(c, 0x002C8BC0, 0x002FF84C);  // 002FF847 call 0x002C8BC0
    c.esi = Pop(c);  // 002FF84C pop esi
    return Ret(c);  // 002FF84D ret
}

// GScr_StopSoundOnEntity: entity method: the entity's sound stopped (0x2cf330), its sound object made when missing
void GScr_StopSoundOnEntity(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003019B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003019B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003019B6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 003019C0 jnl 0x00301A47
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003019C6 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 003019CD shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 003019D2 jnz 0x00301A47
            return Ret(c);  // 00301A47 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 003019D4 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 003019DD jz 0x00301A47
            return Ret(c);  // 00301A47 ret
        }
        c.ecx = uint32_t(R8(c.eax));  // 003019DF movzx ecx, byte ptr [eax]
        flags_a = c.ecx; c.ecx = c.ecx - 0xBu; flags_b = 0xBu;  // 003019E2 sub ecx, 0x0B
        Push(c, c.esi);  // 003019E5 push esi
        if (flags_a == flags_b) {  // 003019E6 jnz 0x00301A14
            c.esi = R32(c.eax + 0x240u);  // 003019E8 mov esi, [eax+0x240]
            c.eax = R32(c.esi);  // 003019EE mov eax, [esi]
            c.ecx = R32(c.eax + 0x254u);  // 003019F0 mov ecx, [eax+0x254]
            // test ecx, ecx
            if (c.ecx == 0) {  // 003019F8 jnz 0x00301A12
                c.ecx = R32(0x987A90u);  // 003019FA mov ecx, [0x00987A90]
                Push(c, c.ecx);  // 00301A00 push ecx
                Push(c, c.eax);  // 00301A01 push eax
                CallAt(c, 0x002C4A00, 0x00301A07);  // 00301A02 call 0x002C4A00
                c.edx = R32(c.esi);  // 00301A07 mov edx, [esi]
                c.esp = c.esp + 0x8u;  // 00301A09 add esp, 0x08
                W32(c.edx + 0x254u, c.eax);  // 00301A0C mov [edx+0x254], eax
            }
            c.eax = R32(c.esi);  // 00301A12 mov eax, [esi]
        }
        c.ecx = uint32_t(R8(c.esp + 0x20u));  // 00301A14 movzx ecx, byte ptr [esp+0x20]
        c.esi = R32(c.eax + 0x254u);  // 00301A19 mov esi, [eax+0x254]
        c.edx = R32(c.esp + 0x1Cu);  // 00301A1F mov edx, [esp+0x1C]
        c.eax = R32(c.esp + 0x18u);  // 00301A23 mov eax, [esp+0x18]
        Push(c, c.ecx);  // 00301A27 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00301A28 mov ecx, [esp+0x18]
        Push(c, 0x0u);  // 00301A2C push 0x00
        Push(c, 0x0u);  // 00301A2E push 0x00
        Push(c, c.edx);  // 00301A30 push edx
        c.edx = uint32_t(R16(c.esp + 0x20u));  // 00301A31 movzx edx, word ptr [esp+0x20]
        Push(c, c.eax);  // 00301A36 push eax
        c.eax = uint32_t(R16(c.esp + 0x20u));  // 00301A37 movzx eax, word ptr [esp+0x20]
        Push(c, c.ecx);  // 00301A3C push ecx
        Push(c, c.edx);  // 00301A3D push edx
        CallAt(c, 0x002CF330, 0x00301A43);  // 00301A3E call 0x002CF330
        c.esp = c.esp + 0x1Cu;  // 00301A43 add esp, 0x1C
        c.esi = Pop(c);  // 00301A46 pop esi
    }
    return Ret(c);  // 00301A47 ret
}

// GScr_PlaySoundAtVolume: entity method: a sound played at the entity's position, the volume clamped at 0x83eb4c
void GScr_PlaySoundAtVolume(X86Context& c) {
    float flags_fa = 0;
    float flags_fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301A50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301A54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301A56 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 00301A60 jnl 0x00301AE6
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301A66 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 00301A6D shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 00301A72 jnz 0x00301AE6
            return Ret(c);  // 00301AE6 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301A74 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 00301A7D jz 0x00301AE6
            return Ret(c);  // 00301AE6 ret
        }
        Push(c, c.edi);  // 00301A7F push edi
        c.edi = R32(c.esp + 0xCu);  // 00301A80 mov edi, [esp+0x0C]
        // cmp edi, 0xFFFFFFFF
        if (c.edi != 0xFFFFFFFFu) {  // 00301A87 jz 0x00301AE5
            Push(c, c.ebx);  // 00301A89 push ebx
            Push(c, c.esi);  // 00301A8A push esi
            CallAt(c, 0x00252BD0, 0x00301A90);  // 00301A8B call 0x00252BD0
            LoadSS(c, 2, R32(c.esp + 0x18u));  // 00301A90 movss xmm2, dword ptr [esp+0x18]
            LoadSS(c, 0, R32(0x83EB4Cu));  // 00301A96 movss xmm0, dword ptr [0x0083EB4C]
            flags_fa = c.xmm[0].f[0]; flags_fb = c.xmm[2].f[0];  // 00301A9E comiss xmm0, xmm2
            c.esi = c.eax;  // 00301AA1 mov esi, eax
            W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301AA3 movss [esp+0x10], xmm2
            c.edi = (c.edi & 0xFFFF);  // 00301AA9 movzx edi, di
            if (flags_fa > flags_fb) {  // 00301AAC jbe 0x00301AB7
                c.xmm[2] = X86Xmm{};  // 00301AAE xorps xmm2, xmm2
                W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301AB1 movss [esp+0x10], xmm2
            }
            c.ebx = R32(c.esp + 0x1Cu);  // 00301AB7 mov ebx, [esp+0x1C]
            Push(c, c.ebx);  // 00301ABB push ebx
            Push(c, c.edi);  // 00301ABC push edi
            Push(c, c.esi);  // 00301ABD push esi
            CallAt(c, 0x002C3BD0, 0x00301AC3);  // 00301ABE call 0x002C3BD0
            c.eax = uint32_t(R8(c.esp + 0x30u));  // 00301AC3 movzx eax, byte ptr [esp+0x30]
            c.ecx = R32(c.esp + 0x2Cu);  // 00301AC8 mov ecx, [esp+0x2C]
            c.edx = R32(c.esp + 0x1Cu);  // 00301ACC mov edx, [esp+0x1C]
            Push(c, c.eax);  // 00301AD0 push eax
            Push(c, 0x0u);  // 00301AD1 push 0x00
            Push(c, 0x0u);  // 00301AD3 push 0x00
            Push(c, c.ecx);  // 00301AD5 push ecx
            Push(c, c.ebx);  // 00301AD6 push ebx
            Push(c, c.edx);  // 00301AD7 push edx
            Push(c, c.esi);  // 00301AD8 push esi
            c.eax = c.edi;  // 00301AD9 mov eax, edi
            CallAt(c, 0x002CF090, 0x00301AE0);  // 00301ADB call 0x002CF090
            c.esp = c.esp + 0x28u;  // 00301AE0 add esp, 0x28
            c.esi = Pop(c);  // 00301AE3 pop esi
            c.ebx = Pop(c);  // 00301AE4 pop ebx
        }
        c.edi = Pop(c);  // 00301AE5 pop edi
    }
    return Ret(c);  // 00301AE6 ret
}

// Rumble_Start: a rumble of the client's slot set up from its name, length and strength (errors for negative values)
void Rumble_Start(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 00301C80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00301C84 push esi
    c.esi = R32(c.eax);  // 00301C85 mov esi, [eax]
    Push(c, c.edi);  // 00301C87 push edi
    c.edi = 0u;  // 00301C88 xor edi, edi
    // cmp esi, edi
    if (int32_t(c.esi) >= int32_t(c.edi)) {  // 00301C8C jl 0x00301D1E
        // cmp esi, 0x10
        if (c.esi >= 0x10u) {  // 00301C95 jnb 0x00301D1E
            c.edi = Pop(c);  // 00301D1E pop edi
            c.esi = Pop(c);  // 00301D1F pop esi
            return Ret(c);  // 00301D20 ret
        }
        c.ecx = R32(c.esp + 0x10u);  // 00301C9B mov ecx, [esp+0x10]
        c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 00301C9F imul esi, esi, 0x7C
        c.eax = R32(c.ecx);  // 00301CA2 mov eax, [ecx]
        c.esi = c.esi + 0x94CC88u;  // 00301CA4 add esi, 0x94CC88
        // cmp eax, edi
        if (c.eax != c.edi) {  // 00301CAC jz 0x00301CB3
            c.edx = c.eax + 0x6u;  // 00301CAE lea edx, [eax+0x06]
        } else {
            c.edx = 0u;  // 00301CB3 xor edx, edx
        }
        Push(c, c.ebx);  // 00301CB5 push ebx
        Push(c, c.ebp);  // 00301CB6 push ebp
        CallAt(c, 0x0023EC30, 0x00301CBC);  // 00301CB7 call 0x0023EC30
        c.ebx = R32(c.esp + 0x1Cu);  // 00301CBC mov ebx, [esp+0x1C]
        flags_a = c.ebx; flags_b = c.edi;  // 00301CC0 cmp ebx, edi
        W32(c.esp + 0x14u, c.eax);  // 00301CC2 mov [esp+0x14], eax
        if (int32_t(flags_a) < int32_t(flags_b)) {  // 00301CC6 jnl 0x00301CD6
            Push(c, c.ebx);  // 00301CC8 push ebx
            Push(c, 0x8323E4u);  // 00301CC9 push 0x8323E4
            CallAt(c, 0x002A93D0, 0x00301CD3);  // 00301CCE call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 00301CD3 add esp, 0x08
        }
        c.ebp = R32(c.esp + 0x20u);  // 00301CD6 mov ebp, [esp+0x20]
        // cmp ebp, edi
        if (int32_t(c.ebp) < int32_t(c.edi)) {  // 00301CDC jnl 0x00301CEC
            Push(c, c.ebp);  // 00301CDE push ebp
            Push(c, 0x8323D4u);  // 00301CDF push 0x8323D4
            CallAt(c, 0x002A93D0, 0x00301CE9);  // 00301CE4 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 00301CE9 add esp, 0x08
        }
        c.edx = R32(c.esp + 0x14u);  // 00301CEC mov edx, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 00301CF0 xorps xmm0, xmm0
        W32(c.esi + 0x34u, c.ebp);  // 00301CF3 mov [esi+0x34], ebp
        c.ebp = Pop(c);  // 00301CF6 pop ebp
        W32(c.esi + 0x30u, c.ebx);  // 00301CF7 mov [esi+0x30], ebx
        W32(c.esi + 0x3Cu, c.edi);  // 00301CFA mov [esi+0x3C], edi
        W32(c.esi + 0x40u, c.edi);  // 00301CFD mov [esi+0x40], edi
        W32(c.esi + 0x44u, c.edi);  // 00301D00 mov [esi+0x44], edi
        W32(c.esi + 0x48u, c.edi);  // 00301D03 mov [esi+0x48], edi
        W32(c.esi + 0x5Cu, c.edi);  // 00301D06 mov [esi+0x5C], edi
        W32(c.esi + 0x60u, c.edi);  // 00301D09 mov [esi+0x60], edi
        W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 00301D0C movss [esi+0x64], xmm0
        W32(c.esi + 0x68u, c.edi);  // 00301D11 mov [esi+0x68], edi
        W32(c.esi, 0x3u);  // 00301D14 mov dword ptr [esi], 0x03
        W32(c.esi + 0x38u, c.edx);  // 00301D1A mov [esi+0x38], edx
        c.ebx = Pop(c);  // 00301D1D pop ebx
    }
    c.edi = Pop(c);  // 00301D1E pop edi
    c.esi = Pop(c);  // 00301D1F pop esi
    return Ret(c);  // 00301D20 ret
}

// HudElem_SetupFromArgs: a HUD element's fields filled from the arguments (0x300f20) and updated (0x2d7fe0)
void HudElem_SetupFromArgs(X86Context& c) {
    Push(c, c.ebx);  // 00302740 push ebx
    Push(c, c.esi);  // 00302741 push esi
    Push(c, c.edi);  // 00302742 push edi
    c.ebx = R32(c.esp + 0x10u);  // 00302743 mov ebx, [esp+0x10]
    c.edi = c.eax;  // 00302747 mov edi, eax
    c.eax = c.edi + 0x3A0u;  // 00302749 lea eax, [edi+0x3A0]
    Push(c, c.eax);  // 0030274F push eax
    c.ecx = c.edi + 0x390u;  // 00302750 lea ecx, [edi+0x390]
    Push(c, c.ecx);  // 00302756 push ecx
    c.edx = c.edi + 0x310u;  // 00302757 lea edx, [edi+0x310]
    Push(c, c.edx);  // 0030275D push edx
    c.eax = c.edi + 0x388u;  // 0030275E lea eax, [edi+0x388]
    Push(c, c.eax);  // 00302764 push eax
    c.ecx = c.edi + 0x2F4u;  // 00302765 lea ecx, [edi+0x2F4]
    Push(c, c.ecx);  // 0030276B push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0030276C mov ecx, [esp+0x30]
    c.edx = c.edi + 0x300u;  // 00302770 lea edx, [edi+0x300]
    Push(c, c.edx);  // 00302776 push edx
    c.edx = R32(c.esp + 0x30u);  // 00302777 mov edx, [esp+0x30]
    c.eax = c.edi + 0x150u;  // 0030277B lea eax, [edi+0x150]
    Push(c, c.eax);  // 00302781 push eax
    c.eax = R32(c.esp + 0x30u);  // 00302782 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00302786 push ecx
    Push(c, c.edx);  // 00302787 push edx
    Push(c, c.eax);  // 00302788 push eax
    c.esi = c.edi + 0x38u;  // 00302789 lea esi, [edi+0x38]
    CallAt(c, 0x00300F20, 0x00302791);  // 0030278C call 0x00300F20
    c.esp = c.esp + 0x28u;  // 00302791 add esp, 0x28
    CallAt(c, 0x002D7FE0, 0x00302799);  // 00302794 call 0x002D7FE0
    c.edi = Pop(c);  // 00302799 pop edi
    c.esi = Pop(c);  // 0030279A pop esi
    c.ebx = Pop(c);  // 0030279B pop ebx
    return Ret(c);  // 0030279C ret
}

// HudElem_StartFade: a HUD element's fade set up: start time, length (ms), the start and end colours, mode 5
void HudElem_StartFade(X86Context& c) {
    c.ecx = R32(0x98540Cu);  // 00302800 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00302806 mulss xmm0, [0x0083EB9C]
    W32(c.esi + 0x18u, c.ecx);  // 0030280E mov [esi+0x18], ecx
    Push(c, c.edi);  // 00302811 push edi
    c.edi = c.esi + 0x14u;  // 00302812 lea edi, [esi+0x14]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00302815 cvttss2si edx, xmm0
    W32(c.edi + 0x8u, c.edx);  // 00302819 mov [edi+0x08], edx
    c.edx = R32(c.esi + 0x140u);  // 0030281C mov edx, [esi+0x140]
    W32(c.edi + 0xCu, c.edx);  // 00302822 mov [edi+0x0C], edx
    c.edx = R32(c.esi + 0x144u);  // 00302825 mov edx, [esi+0x144]
    c.ecx = c.esi + 0x140u;  // 0030282B lea ecx, [esi+0x140]
    W32(c.edi + 0x10u, c.edx);  // 00302831 mov [edi+0x10], edx
    c.edx = R32(c.esi + 0x148u);  // 00302834 mov edx, [esi+0x148]
    W32(c.edi + 0x14u, c.edx);  // 0030283A mov [edi+0x14], edx
    c.edx = R32(c.eax);  // 0030283D mov edx, [eax]
    W32(c.edi + 0x18u, c.edx);  // 0030283F mov [edi+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 00302842 mov edx, [eax+0x04]
    W32(c.edi + 0x1Cu, c.edx);  // 00302845 mov [edi+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00302848 mov eax, [eax+0x08]
    W32(c.edi + 0x20u, c.eax);  // 0030284B mov [edi+0x20], eax
    W32(c.edi, 0x5u);  // 0030284E mov dword ptr [edi], 0x05
    c.eax = R32(0x98540Cu);  // 00302854 mov eax, [0x0098540C]
    CallAt(c, 0x002D62C0, 0x0030285E);  // 00302859 call 0x002D62C0
    c.edi = c.esi;  // 0030285E mov edi, esi
    CallAt(c, 0x002D7FE0, 0x00302865);  // 00302860 call 0x002D7FE0
    c.edi = Pop(c);  // 00302865 pop edi
    return Ret(c);  // 00302866 ret
}

// GScr_GetModelName: entity method: the entity's model name, or an error when it has none
void GScr_GetModelName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304500 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304504 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304506 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 00304510 jnl 0x0030456F
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304512 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 00304519 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 0030451E jnz 0x0030456F
            return Ret(c);  // 0030456F ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 00304520 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 00304529 jz 0x0030456F
            return Ret(c);  // 0030456F ret
        }
        c.ecx = R32(c.eax + 0x2A4u);  // 0030452B mov ecx, [eax+0x2A4]
        // test ch, 0x10
        if (int8_t((((c.ecx >> 8) & 0xFF) & 0x10u)) == 0) {  // 00304534 jnz 0x00304563
            c.eax = R32(c.eax + 0x25Cu);  // 00304536 mov eax, [eax+0x25C]
            // test eax, eax
            if (c.eax != 0) {  // 0030453E jz 0x00304552
                c.eax = c.eax + 0x6u;  // 00304540 add eax, 0x06
                Push(c, c.eax);  // 00304543 push eax
                Push(c, 0x8320E4u);  // 00304544 push 0x8320E4
                CallAt(c, 0x002A93D0, 0x0030454E);  // 00304549 call 0x002A93D0
                c.esp = c.esp + 0x8u;  // 0030454E add esp, 0x08
                return Ret(c);  // 00304551 ret
            }
            c.eax = 0u;  // 00304552 xor eax, eax
            Push(c, c.eax);  // 00304554 push eax
            Push(c, 0x8320E4u);  // 00304555 push 0x8320E4
            CallAt(c, 0x002A93D0, 0x0030455F);  // 0030455A call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 0030455F add esp, 0x08
            return Ret(c);  // 00304562 ret
        }
        Push(c, c.eax);  // 00304563 push eax
        c.eax = R32(0x95F4F4u);  // 00304564 mov eax, [0x0095F4F4]
        Push(c, c.eax);  // 00304569 push eax
        CallAt(c, 0x002E8EF0, 0x0030456F);  // 0030456A call 0x002E8EF0
    }
    return Ret(c);  // 0030456F ret
}

// GScr_GetTagOrigin: entity method: the position of the entity's anim tree (0x2066e0) written to the argument
void GScr_GetTagOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003050B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003050B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003050B6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 003050BB sub esp, 0x0C
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 003050C3 jnl 0x00305107
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003050C5 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 003050CC shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 003050D1 jnz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 003050D3 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 003050DC jz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.eax = R32(c.eax + 0x244u);  // 003050DE mov eax, [eax+0x244]
        // test eax, eax
        if (c.eax == 0) {  // 003050E6 jz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.ecx = c.esp;  // 003050E8 lea ecx, [esp]
        CallAt(c, 0x002066E0, 0x003050F0);  // 003050EB call 0x002066E0
        c.ecx = R32(c.esp);  // 003050F0 mov ecx, [esp]
        c.eax = R32(c.esp + 0x14u);  // 003050F3 mov eax, [esp+0x14]
        c.edx = R32(c.esp + 0x4u);  // 003050F7 mov edx, [esp+0x04]
        W32(c.eax, c.ecx);  // 003050FB mov [eax], ecx
        c.ecx = R32(c.esp + 0x8u);  // 003050FD mov ecx, [esp+0x08]
        W32(c.eax + 0x4u, c.edx);  // 00305101 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 00305104 mov [eax+0x08], ecx
    }
    c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
    return Ret(c);  // 0030510A ret
}

// Spawn_EntityAtPoint: an entity spawned from the class name at the point, its script object returned
void Spawn_EntityAtPoint(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00305330 mov eax, [esp+0x10]
    // test eax, eax
    if (c.eax == 0) {  // 00305336 jnz 0x0030533D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00305338 or eax, 0xFFFFFFFF
    } else {
        c.eax = R32(c.eax + 0x28u);  // 0030533D mov eax, [eax+0x28]
    }
    Push(c, c.esi);  // 00305340 push esi
    Push(c, c.edi);  // 00305341 push edi
    CallAt(c, 0x002D7030, 0x00305347);  // 00305342 call 0x002D7030
    c.esi = c.eax;  // 00305347 mov esi, eax
    c.eax = R32(c.esp + 0xCu);  // 00305349 mov eax, [esp+0x0C]
    c.edi = c.esi + 0x25Cu;  // 0030534D lea edi, [esi+0x25C]
    Push(c, c.eax);  // 00305353 push eax
    c.ecx = c.edi;  // 00305354 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030535B);  // 00305356 call 0x0011D600
    c.edi = R32(c.edi);  // 0030535B mov edi, [edi]
    // test edi, edi
    if (c.edi != 0) {  // 0030535F jz 0x00305366
        c.edx = c.edi + 0x6u;  // 00305361 lea edx, [edi+0x06]
    } else {
        c.edx = 0u;  // 00305366 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030536D);  // 00305368 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030536D mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x10u);  // 00305373 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00305377 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 00305379 mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 0030537F mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 00305382 mov ecx, [esp+0x14]
    W32(c.esi + 0x144u, c.edx);  // 00305386 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 0030538C mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 0030538F mov [esi+0x148], eax
    c.eax = R32(c.ecx);  // 00305395 mov eax, [ecx]
    // test eax, eax
    if (c.eax != 0) {  // 00305399 jz 0x003053A0
        c.eax = c.eax + 0x6u;  // 0030539B add eax, 0x06
    } else {
        c.eax = 0u;  // 003053A0 xor eax, eax
    }
    Push(c, c.eax);  // 003053A2 push eax
    CallAt(c, 0x0025E9B0, 0x003053A8);  // 003053A3 call 0x0025E9B0
    c.esp = c.esp + 0x4u;  // 003053A8 add esp, 0x04
    CallAt(c, 0x002FB310, 0x003053B0);  // 003053AB call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 003053B0 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 003053B6 pop edi
    c.esi = Pop(c);  // 003053B7 pop esi
    return Ret(c);  // 003053B8 ret
}

// Spawn_EntityAtPointAngles: an entity spawned with an origin, angles and a target name, its script object returned
void Spawn_EntityAtPointAngles(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00306030 mov eax, [esp+0x18]
    // test eax, eax
    if (c.eax != 0) {  // 00306036 jz 0x0030603D
        c.eax = R32(c.eax + 0x28u);  // 00306038 mov eax, [eax+0x28]
    } else {
        c.eax = c.eax | 0xFFFFFFFFu;  // 0030603D or eax, 0xFFFFFFFF
    }
    Push(c, c.esi);  // 00306040 push esi
    Push(c, c.edi);  // 00306041 push edi
    CallAt(c, 0x002D7030, 0x00306047);  // 00306042 call 0x002D7030
    c.esi = c.eax;  // 00306047 mov esi, eax
    c.edi = c.esi + 0x25Cu;  // 00306049 lea edi, [esi+0x25C]
    Push(c, 0x984C00u);  // 0030604F push 0x984C00
    c.ecx = c.edi;  // 00306054 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030605B);  // 00306056 call 0x0011D600
    c.edi = R32(c.edi);  // 0030605B mov edi, [edi]
    // test edi, edi
    if (c.edi != 0) {  // 0030605F jz 0x00306066
        c.edx = c.edi + 0x6u;  // 00306061 lea edx, [edi+0x06]
    } else {
        c.edx = 0u;  // 00306066 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030606D);  // 00306068 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030606D mov [esi+0x260], eax
    c.eax = R32(c.esp + 0xCu);  // 00306073 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 00306077 mov eax, [eax]
    // test eax, eax
    if (c.eax != 0) {  // 0030607B jz 0x00306082
        c.ecx = c.eax + 0x6u;  // 0030607D lea ecx, [eax+0x06]
    } else {
        c.ecx = 0u;  // 00306082 xor ecx, ecx
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00306084 or eax, 0xFFFFFFFF
    c.edx = c.esi;  // 00306087 mov edx, esi
    CallAt(c, 0x002D7C60, 0x0030608E);  // 00306089 call 0x002D7C60
    c.eax = R32(c.esi + 0x258u);  // 0030608E mov eax, [esi+0x258]
    // test eax, eax
    if (c.eax == 0) {  // 00306096 jnz 0x003060A8
        Push(c, 0x0u);  // 00306098 push 0x00
        Push(c, c.esi);  // 0030609A push esi
        CallAt(c, 0x002BE420, 0x003060A0);  // 0030609B call 0x002BE420
        c.esp = c.esp + 0x8u;  // 003060A0 add esp, 0x08
        c.edi = Pop(c);  // 003060A3 pop edi
        c.eax = 0u;  // 003060A4 xor eax, eax
        c.esi = Pop(c);  // 003060A6 pop esi
        return Ret(c);  // 003060A7 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 003060A8 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 003060AC push ecx
    c.ecx = c.esi + 0x264u;  // 003060AD lea ecx, [esi+0x264]
    CallAt(c, 0x0011D600, 0x003060B8);  // 003060B3 call 0x0011D600
    c.eax = R32(c.esp + 0x18u);  // 003060B8 mov eax, [esp+0x18]
    c.edx = R32(c.eax);  // 003060BC mov edx, [eax]
    W32(c.esi + 0x140u, c.edx);  // 003060BE mov [esi+0x140], edx
    c.ecx = R32(c.eax + 0x4u);  // 003060C4 mov ecx, [eax+0x04]
    W32(c.esi + 0x144u, c.ecx);  // 003060C7 mov [esi+0x144], ecx
    c.edx = R32(c.eax + 0x8u);  // 003060CD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 003060D0 mov eax, [esp+0x1C]
    W32(c.esi + 0x148u, c.edx);  // 003060D4 mov [esi+0x148], edx
    c.ecx = R32(c.eax);  // 003060DA mov ecx, [eax]
    W32(c.esi + 0x150u, c.ecx);  // 003060DC mov [esi+0x150], ecx
    c.edx = R32(c.eax + 0x4u);  // 003060E2 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 003060E5 mov ecx, [esp+0x14]
    W32(c.esi + 0x154u, c.edx);  // 003060E9 mov [esi+0x154], edx
    c.eax = R32(c.eax + 0x8u);  // 003060EF mov eax, [eax+0x08]
    W32(c.esi + 0x158u, c.eax);  // 003060F2 mov [esi+0x158], eax
    c.eax = R32(c.ecx);  // 003060F8 mov eax, [ecx]
    // test eax, eax
    if (c.eax != 0) {  // 003060FC jz 0x00306103
        c.eax = c.eax + 0x6u;  // 003060FE add eax, 0x06
    } else {
        c.eax = 0u;  // 00306103 xor eax, eax
    }
    Push(c, 0x0u);  // 00306105 push 0x00
    Push(c, c.eax);  // 00306107 push eax
    c.eax = c.esi;  // 00306108 mov eax, esi
    CallAt(c, 0x00260330, 0x0030610F);  // 0030610A call 0x00260330
    c.esp = c.esp + 0x8u;  // 0030610F add esp, 0x08
    CallAt(c, 0x002FB310, 0x00306117);  // 00306112 call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 00306117 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 0030611D pop edi
    c.esi = Pop(c);  // 0030611E pop esi
    return Ret(c);  // 0030611F ret
}

// Spawn_ItemAtPoint: an item spawned from the class name at the point, its script object returned; an error and 0 when spawning fails
void Spawn_ItemAtPoint(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 003061E0 mov eax, [esp+0x0C]
    // test eax, eax
    if (c.eax == 0) {  // 003061E6 jnz 0x003061ED
        c.eax = c.eax | 0xFFFFFFFFu;  // 003061E8 or eax, 0xFFFFFFFF
    } else {
        c.eax = R32(c.eax + 0x28u);  // 003061ED mov eax, [eax+0x28]
    }
    Push(c, c.ebx);  // 003061F0 push ebx
    Push(c, c.esi);  // 003061F1 push esi
    Push(c, c.edi);  // 003061F2 push edi
    CallAt(c, 0x002D7030, 0x003061F8);  // 003061F3 call 0x002D7030
    c.ebx = R32(c.esp + 0x10u);  // 003061F8 mov ebx, [esp+0x10]
    c.edi = c.eax;  // 003061FC mov edi, eax
    c.esi = c.edi + 0x25Cu;  // 003061FE lea esi, [edi+0x25C]
    Push(c, c.ebx);  // 00306204 push ebx
    c.ecx = c.esi;  // 00306205 mov ecx, esi
    CallAt(c, 0x0011D600, 0x0030620C);  // 00306207 call 0x0011D600
    c.esi = R32(c.esi);  // 0030620C mov esi, [esi]
    // test esi, esi
    if (c.esi != 0) {  // 00306210 jz 0x00306217
        c.edx = c.esi + 0x6u;  // 00306212 lea edx, [esi+0x06]
    } else {
        c.edx = 0u;  // 00306217 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030621E);  // 00306219 call 0x00292FE0
    W32(c.edi + 0x260u, c.eax);  // 0030621E mov [edi+0x260], eax
    c.eax = R32(c.esp + 0x14u);  // 00306224 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00306228 mov ecx, [eax]
    W32(c.edi + 0x140u, c.ecx);  // 0030622A mov [edi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 00306230 mov edx, [eax+0x04]
    W32(c.edi + 0x144u, c.edx);  // 00306233 mov [edi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 00306239 mov eax, [eax+0x08]
    W32(c.edi + 0x148u, c.eax);  // 0030623C mov [edi+0x148], eax
    W32(c.edi + 0x2A0u, 0x0u);  // 00306242 mov dword ptr [edi+0x2A0], 0x00
    CallAt(c, 0x00260220, 0x00306251);  // 0030624C call 0x00260220
    // test eax, eax
    if (c.eax != 0) {  // 00306253 jz 0x0030625F
        c.eax = R32(c.edi + 0x224u);  // 00306255 mov eax, [edi+0x224]
        c.edi = Pop(c);  // 0030625B pop edi
        c.esi = Pop(c);  // 0030625C pop esi
        c.ebx = Pop(c);  // 0030625D pop ebx
        return Ret(c);  // 0030625E ret
    }
    c.eax = R32(c.ebx);  // 0030625F mov eax, [ebx]
    // test eax, eax
    if (c.eax != 0) {  // 00306263 jz 0x0030627C
        c.eax = c.eax + 0x6u;  // 00306265 add eax, 0x06
        Push(c, c.eax);  // 00306268 push eax
        Push(c, 0x832598u);  // 00306269 push 0x832598
        CallAt(c, 0x002A93D0, 0x00306273);  // 0030626E call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 00306273 add esp, 0x08
        c.edi = Pop(c);  // 00306276 pop edi
        c.esi = Pop(c);  // 00306277 pop esi
        c.eax = 0u;  // 00306278 xor eax, eax
        c.ebx = Pop(c);  // 0030627A pop ebx
        return Ret(c);  // 0030627B ret
    }
    c.eax = 0u;  // 0030627C xor eax, eax
    Push(c, c.eax);  // 0030627E push eax
    Push(c, 0x832598u);  // 0030627F push 0x832598
    CallAt(c, 0x002A93D0, 0x00306289);  // 00306284 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00306289 add esp, 0x08
    c.edi = Pop(c);  // 0030628C pop edi
    c.esi = Pop(c);  // 0030628D pop esi
    c.eax = 0u;  // 0030628E xor eax, eax
    c.ebx = Pop(c);  // 00306290 pop ebx
    return Ret(c);  // 00306291 ret
}

// GScr_SetEntityMethods: the entity method table of the level (0x95f49c): about thirty handlers set
void GScr_SetEntityMethods(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 003088B0 mov eax, [0x0095F49C]
    W32(c.eax + 0x73Cu, 0x307090u);  // 003088B5 mov dword ptr [eax+0x73C], 0x307090
    c.ecx = R32(0x95F49Cu);  // 003088BF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x740u, 0x2F71A0u);  // 003088C5 mov dword ptr [ecx+0x740], 0x2F71A0
    c.edx = R32(0x95F49Cu);  // 003088CF mov edx, [0x0095F49C]
    W32(c.edx + 0x744u, 0x2F7120u);  // 003088D5 mov dword ptr [edx+0x744], 0x2F7120
    c.eax = R32(0x95F49Cu);  // 003088DF mov eax, [0x0095F49C]
    W32(c.eax + 0x748u, 0x2F70B0u);  // 003088E4 mov dword ptr [eax+0x748], 0x2F70B0
    c.ecx = R32(0x95F49Cu);  // 003088EE mov ecx, [0x0095F49C]
    W32(c.ecx + 0x74Cu, 0x2F7040u);  // 003088F4 mov dword ptr [ecx+0x74C], 0x2F7040
    c.edx = R32(0x95F49Cu);  // 003088FE mov edx, [0x0095F49C]
    W32(c.edx + 0x750u, 0x2F6FB0u);  // 00308904 mov dword ptr [edx+0x750], 0x2F6FB0
    c.eax = R32(0x95F49Cu);  // 0030890E mov eax, [0x0095F49C]
    W32(c.eax + 0x754u, 0x2F6F40u);  // 00308913 mov dword ptr [eax+0x754], 0x2F6F40
    c.ecx = R32(0x95F49Cu);  // 0030891D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x758u, 0x302A80u);  // 00308923 mov dword ptr [ecx+0x758], 0x302A80
    c.edx = R32(0x95F49Cu);  // 0030892D mov edx, [0x0095F49C]
    W32(c.edx + 0x75Cu, 0x307010u);  // 00308933 mov dword ptr [edx+0x75C], 0x307010
    c.eax = R32(0x95F49Cu);  // 0030893D mov eax, [0x0095F49C]
    W32(c.eax + 0x760u, 0x2F6E20u);  // 00308942 mov dword ptr [eax+0x760], 0x2F6E20
    c.ecx = R32(0x95F49Cu);  // 0030894C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x764u, 0x2F6DE0u);  // 00308952 mov dword ptr [ecx+0x764], 0x2F6DE0
    c.edx = R32(0x95F49Cu);  // 0030895C mov edx, [0x0095F49C]
    W32(c.edx + 0x768u, 0x2F6D70u);  // 00308962 mov dword ptr [edx+0x768], 0x2F6D70
    c.eax = R32(0x95F49Cu);  // 0030896C mov eax, [0x0095F49C]
    W32(c.eax + 0x76Cu, 0x2F6D30u);  // 00308971 mov dword ptr [eax+0x76C], 0x2F6D30
    c.ecx = R32(0x95F49Cu);  // 0030897B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x770u, 0x2F6CF0u);  // 00308981 mov dword ptr [ecx+0x770], 0x2F6CF0
    c.edx = R32(0x95F49Cu);  // 0030898B mov edx, [0x0095F49C]
    W32(c.edx + 0x774u, 0x2F6CA0u);  // 00308991 mov dword ptr [edx+0x774], 0x2F6CA0
    c.eax = R32(0x95F49Cu);  // 0030899B mov eax, [0x0095F49C]
    W32(c.eax + 0x778u, 0x2F6C10u);  // 003089A0 mov dword ptr [eax+0x778], 0x2F6C10
    c.ecx = R32(0x95F49Cu);  // 003089AA mov ecx, [0x0095F49C]
    W32(c.ecx + 0x77Cu, 0x3053C0u);  // 003089B0 mov dword ptr [ecx+0x77C], 0x3053C0
    c.edx = R32(0x95F49Cu);  // 003089BA mov edx, [0x0095F49C]
    W32(c.edx + 0x780u, 0x2F6BC0u);  // 003089C0 mov dword ptr [edx+0x780], 0x2F6BC0
    c.eax = R32(0x95F49Cu);  // 003089CA mov eax, [0x0095F49C]
    W32(c.eax + 0x784u, 0x2F6B80u);  // 003089CF mov dword ptr [eax+0x784], 0x2F6B80
    c.ecx = R32(0x95F49Cu);  // 003089D9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x788u, 0x2F6AC0u);  // 003089DF mov dword ptr [ecx+0x788], 0x2F6AC0
    c.edx = R32(0x95F49Cu);  // 003089E9 mov edx, [0x0095F49C]
    W32(c.edx + 0x78Cu, 0x2F69D0u);  // 003089EF mov dword ptr [edx+0x78C], 0x2F69D0
    c.eax = R32(0x95F49Cu);  // 003089F9 mov eax, [0x0095F49C]
    W32(c.eax + 0x790u, 0x2F6950u);  // 003089FE mov dword ptr [eax+0x790], 0x2F6950
    c.ecx = R32(0x95F49Cu);  // 00308A08 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x794u, 0x308150u);  // 00308A0E mov dword ptr [ecx+0x794], 0x308150
    c.edx = R32(0x95F49Cu);  // 00308A18 mov edx, [0x0095F49C]
    W32(c.edx + 0x798u, 0x2F68F0u);  // 00308A1E mov dword ptr [edx+0x798], 0x2F68F0
    return Ret(c);  // 00308A28 ret
}

// Scr_CallWithEmptyString: an empty script string passed with the two arguments to 0x308cc0, the result returned
void Scr_CallWithEmptyString(X86Context& c) {
    Push(c, c.ecx);  // 00308FB0 push ecx
    Push(c, c.esi);  // 00308FB1 push esi
    Push(c, 0x0u);  // 00308FB2 push 0x00
    c.ecx = c.esp + 0x8u;  // 00308FB4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00308FBD);  // 00308FB8 call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 00308FBD mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00308FC1 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00308FC5 push eax
    c.ecx = c.esp + 0x8u;  // 00308FC6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00308FCA push ecx
    Push(c, c.edx);  // 00308FCB push edx
    CallAt(c, 0x00308CC0, 0x00308FD1);  // 00308FCC call 0x00308CC0
    c.esp = c.esp + 0xCu;  // 00308FD1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00308FD4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00308FD8 mov esi, eax
    CallAt(c, 0x0011D640, 0x00308FDF);  // 00308FDA call 0x0011D640
    c.eax = c.esi;  // 00308FDF mov eax, esi
    c.esi = Pop(c);  // 00308FE1 pop esi
    c.ecx = Pop(c);  // 00308FE2 pop ecx
    return Ret(c);  // 00308FE3 ret
}

// FE_SplitPlayTime_Advance: the front end's flow step: the next state set on the current screen, or the screen popped
void FE_SplitPlayTime_Advance(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030D1E0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0030D1E6 mov eax, [ecx+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0030D1E9 mov eax, [eax+0x3C]
    Push(c, c.esi);  // 0030D1EC push esi
    c.esi = R32(c.eax + 0x48u);  // 0030D1ED mov esi, [eax+0x48]
    c.edx = 0u;  // 0030D1F0 xor edx, edx
    // cmp esi, edx
    if (c.esi == c.edx) {  // 0030D1F4 jnz 0x0030D201
        W32(c.eax + 0x48u, 0x1u);  // 0030D1F6 mov dword ptr [eax+0x48], 0x01
        SetLow8(c.eax, 0x1u);  // 0030D1FD mov al, 0x01
        c.esi = Pop(c);  // 0030D1FF pop esi
        return Ret(c);  // 0030D200 ret
    }
    c.eax = R32(c.eax + 0x4Cu);  // 0030D201 mov eax, [eax+0x4C]
    // cmp eax, 0x01
    if (c.eax != 0x1u) {  // 0030D207 jz 0x0030D22A
        // cmp eax, 0x03
        if (c.eax == 0x3u) {  // 0030D20C jz 0x0030D22A
            W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D22A mov [0x0095F91A], dl
            c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
            Push(c, 0x1u);  // 0030D232 push 0x01
            CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
            SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
            c.esi = Pop(c);  // 0030D239 pop esi
            return Ret(c);  // 0030D23A ret
        }
        W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D20E mov [0x0095F91A], dl
        c.eax = R32(c.ecx + 0x4u);  // 0030D214 mov eax, [ecx+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0030D217 mov eax, [eax+0x3C]
        // cmp [eax+0x5C], edx
        if (R32(c.eax + 0x5Cu) != c.edx) {  // 0030D21D jnz 0x0030D230
            c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
            Push(c, 0x1u);  // 0030D232 push 0x01
            CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
            SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
            c.esi = Pop(c);  // 0030D239 pop esi
            return Ret(c);  // 0030D23A ret
        }
        c.eax = R32(c.ecx);  // 0030D21F mov eax, [ecx]
        Push(c, 0x2u);  // 0030D221 push 0x02
        CallAt(c, R32(c.eax + 0xCu), 0x0030D226);  // 0030D223 call [eax+0x0C]
        SetLow8(c.eax, 0x1u);  // 0030D226 mov al, 0x01
        c.esi = Pop(c);  // 0030D228 pop esi
        return Ret(c);  // 0030D229 ret
    }
    W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D22A mov [0x0095F91A], dl
    c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
    Push(c, 0x1u);  // 0030D232 push 0x01
    CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
    c.esi = Pop(c);  // 0030D239 pop esi
    return Ret(c);  // 0030D23A ret
}

// ControllerConfigMenu_SetTexts: the controller config menu's two texts set, its state reset and every item refreshed (ret 8)
void ControllerConfigMenu_SetTexts(X86Context& c) {
    Push(c, c.esi);  // 0030E6F0 push esi
    c.eax = c.esp + 0xCu;  // 0030E6F1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0030E6F5 push eax
    c.ecx = c.edi + 0x50u;  // 0030E6F6 lea ecx, [edi+0x50]
    CallAt(c, 0x0011D600, 0x0030E6FE);  // 0030E6F9 call 0x0011D600
    c.ecx = c.esp + 0x8u;  // 0030E6FE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030E702 push ecx
    c.ecx = c.edi + 0x4Cu;  // 0030E703 lea ecx, [edi+0x4C]
    CallAt(c, 0x0011D600, 0x0030E70B);  // 0030E706 call 0x0011D600
    LoadSS(c, 0, R32(0x83EB34u));  // 0030E70B movss xmm0, dword ptr [0x0083EB34]
    c.eax = 0u;  // 0030E713 xor eax, eax
    W32(c.edi + 0x34u, c.eax);  // 0030E715 mov [edi+0x34], eax
    W32(c.edi + 0x44u, c.eax);  // 0030E718 mov [edi+0x44], eax
    W32(c.edi + 0x48u, c.eax);  // 0030E71B mov [edi+0x48], eax
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 0030E71E movss [edi+0x54], xmm0
    W8(c.edi + 0x59u, uint8_t((c.eax & 0xFF)));  // 0030E723 mov [edi+0x59], al
    c.esi = 0u;  // 0030E726 xor esi, esi
    do {
        c.edx = R32(c.edi + 0x4u);  // 0030E728 mov edx, [edi+0x04]
        c.ecx = R32(c.esi + c.edx * 1);  // 0030E72B mov ecx, [esi+edx*1]
        c.eax = R32(c.ecx);  // 0030E72E mov eax, [ecx]
        Push(c, 0x1u);  // 0030E730 push 0x01
        CallAt(c, R32(c.eax + 0x20u), 0x0030E735);  // 0030E732 call [eax+0x20]
        c.esi = c.esi + 0x4u;  // 0030E735 add esi, 0x04
        // cmp esi, 0x0C
    } while (int32_t(c.esi) < int32_t(0xCu));  // 0030E73B jl 0x0030E728
    c.ecx = c.esp + 0x8u;  // 0030E73D lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0030E746);  // 0030E741 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0030E746 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0030E74F);  // 0030E74A call 0x0011D640
    c.esi = Pop(c);  // 0030E74F pop esi
    return Ret(c, 0x8);  // 0030E750 ret 0x08
}

// UIText_ReplaceNewlines: the text's "\n" pairs replaced by a space and a line feed, the result assigned to edi
void UIText_ReplaceNewlines(X86Context& c) {
    Push(c, c.esi);  // 0030F4D0 push esi
    Push(c, 0x0u);  // 0030F4D1 push 0x00
    Push(c, 0x82D278u);  // 0030F4D3 push 0x82D278
    c.ecx = c.esp + 0x10u;  // 0030F4D8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D6A0, 0x0030F4E1);  // 0030F4DC call 0x0011D6A0
    c.esi = c.eax;  // 0030F4E1 mov esi, eax
    // test esi, esi
    if (int32_t(c.esi) > 0) {  // 0030F4E5 jle 0x0030F51A
        do {
            Push(c, 0x20u);  // 0030F4E7 push 0x20
            Push(c, c.esi);  // 0030F4E9 push esi
            c.ecx = c.esp + 0x10u;  // 0030F4EA lea ecx, [esp+0x10]
            CallAt(c, 0x0011D7A0, 0x0030F4F3);  // 0030F4EE call 0x0011D7A0
            Push(c, 0xAu);  // 0030F4F3 push 0x0A
            c.eax = c.esi + 0x1u;  // 0030F4F5 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0030F4F8 push eax
            c.ecx = c.esp + 0x10u;  // 0030F4F9 lea ecx, [esp+0x10]
            CallAt(c, 0x0011D7A0, 0x0030F502);  // 0030F4FD call 0x0011D7A0
            c.esi = c.esi + 0x2u;  // 0030F502 add esi, 0x02
            Push(c, c.esi);  // 0030F505 push esi
            Push(c, 0x82D278u);  // 0030F506 push 0x82D278
            c.ecx = c.esp + 0x10u;  // 0030F50B lea ecx, [esp+0x10]
            CallAt(c, 0x0011D6A0, 0x0030F514);  // 0030F50F call 0x0011D6A0
            c.esi = c.eax;  // 0030F514 mov esi, eax
            // test esi, esi
        } while (int32_t(c.esi) > 0);  // 0030F518 jnle 0x0030F4E7
    }
    c.ecx = c.esp + 0x8u;  // 0030F51A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030F51E push ecx
    c.ecx = c.edi;  // 0030F51F mov ecx, edi
    CallAt(c, 0x0011D5E0, 0x0030F526);  // 0030F521 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0030F526 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0030F52F);  // 0030F52A call 0x0011D640
    c.eax = c.edi;  // 0030F52F mov eax, edi
    c.esi = Pop(c);  // 0030F531 pop esi
    return Ret(c);  // 0030F532 ret
}

// DialogMgr_DrawOverlay: the front end's overlay step for a dialog (eax): a sound played or the result kept and the dialog closed
void DialogMgr_DrawOverlay(X86Context& c) {
    uint32_t flags_a = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3Cu)));  // 00314550 mov cl, [eax+0x3C]
    // test cl, cl
    if (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) == 0) {  // 00314555 jnz 0x003145B2
        SetLow8(c.ecx, uint32_t(R8(0x8DD1CFu)));  // 00314557 mov cl, [0x008DD1CF]
        c.eax = 0x1u;  // 0031455D mov eax, 0x01
        // cmp cl, al
        if (((c.ecx & 0xFF) & 0xFFu) == ((c.eax & 0xFF) & 0xFFu)) {  // 00314564 jnz 0x00314583
            SetLow8(c.ecx, uint32_t(R8(0x8DCE30u)));  // 00314566 mov cl, [0x008DCE30]
            flags_a = (c.ecx & 0xFF);  // 0031456C test cl, cl
            c.ecx = R32(0x95F8F8u);  // 0031456E mov ecx, [0x0095F8F8]
            c.edx = R32(c.ecx);  // 00314574 mov edx, [ecx]
            if (flags_a == 0) {  // 00314576 jnz 0x0031457E
                Push(c, 0xEu);  // 00314578 push 0x0E
                CallAt(c, R32(c.edx + 0xCu), 0x0031457D);  // 0031457A call [edx+0x0C]
                return Ret(c);  // 0031457D ret
            }
            Push(c, c.eax);  // 0031457E push eax
            CallAt(c, R32(c.edx + 0xCu), 0x00314582);  // 0031457F call [edx+0x0C]
            return Ret(c);  // 00314582 ret
        }
        c.ecx = R32(0x95F8F8u);  // 00314583 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 00314589 mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x3Cu);  // 0031458C mov ecx, [edx+0x3C]
        W8(c.ecx + 0x94u, uint8_t(0x0u));  // 0031458F mov byte ptr [ecx+0x94], 0x00
        c.edx = R32(0x95F8F8u);  // 00314596 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0031459C mov ecx, [edx+0x04]
        c.edx = R32(c.ecx + 0x3Cu);  // 0031459F mov edx, [ecx+0x3C]
        W32(c.edx + 0x4Cu, c.eax);  // 003145A2 mov [edx+0x4C], eax
        c.ecx = R32(0x95F8F8u);  // 003145A5 mov ecx, [0x0095F8F8]
        c.eax = R32(c.ecx);  // 003145AB mov eax, [ecx]
        Push(c, 0xFu);  // 003145AD push 0x0F
        CallAt(c, R32(c.eax + 0xCu), 0x003145B2);  // 003145AF call [eax+0x0C]
    }
    return Ret(c);  // 003145B2 ret
}

// DialogMgr_DrawIfActive: the dialog's child (+0x34) drawn when the dialog is shown and the front end is not paused
void DialogMgr_DrawIfActive(X86Context& c) {
    // cmp byte ptr [0x0095F91B], 0x01
    if ((uint32_t(R8(0x95F91Bu)) & 0xFFu) == (0x1u & 0xFFu)) {  // 003145C7 jnz 0x003145E0
        SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003145C9 mov al, [0x0095F91E]
        // test al, al
        if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 003145D0 jnz 0x003145E0
            return Ret(c);  // 003145E0 ret
        }
        Push(c, c.esi);  // 003145D2 push esi
        c.esi = R32(c.ecx + 0x34u);  // 003145D3 mov esi, [ecx+0x34]
        // test esi, esi
        if (c.esi != 0) {  // 003145D8 jz 0x003145DF
            CallAt(c, 0x00310010, 0x003145DF);  // 003145DA call 0x00310010
        }
        c.esi = Pop(c);  // 003145DF pop esi
    }
    return Ret(c);  // 003145E0 ret
}

// UIMenu_AddItem: a menu item (0x18 bytes) made and put in the slot of the argument, 0 when the allocation fails (ret 0xc)
void UIMenu_AddItem(X86Context& c) {
    Push(c, c.ebx);  // 003151C0 push ebx
    Push(c, 0x18u);  // 003151C1 push 0x18
    c.ebx = c.ecx;  // 003151C3 mov ebx, ecx
    CallAt(c, 0x00042C10, 0x003151CA);  // 003151C5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 003151CA add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 003151CF jz 0x003151F5
        c.ecx = R32(c.esp + 0x10u);  // 003151D1 mov ecx, [esp+0x10]
        Push(c, c.esi);  // 003151D5 push esi
        Push(c, c.edi);  // 003151D6 push edi
        c.edi = R32(c.esp + 0x14u);  // 003151D7 mov edi, [esp+0x14]
        Push(c, c.ecx);  // 003151DB push ecx
        c.ecx = c.ebx;  // 003151DC mov ecx, ebx
        c.esi = c.eax;  // 003151DE mov esi, eax
        CallAt(c, 0x00011BA0, 0x003151E5);  // 003151E0 call 0x00011BA0
        c.edx = R32(c.ebx + 0x4u);  // 003151E5 mov edx, [ebx+0x04]
        c.ecx = R32(c.esp + 0x10u);  // 003151E8 mov ecx, [esp+0x10]
        c.edi = Pop(c);  // 003151EC pop edi
        c.esi = Pop(c);  // 003151ED pop esi
        W32(c.edx + c.ecx * 4, c.eax);  // 003151EE mov [edx+ecx*4], eax
        c.ebx = Pop(c);  // 003151F1 pop ebx
        return Ret(c, 0xC);  // 003151F2 ret 0x0C
    }
    c.edx = R32(c.ebx + 0x4u);  // 003151F5 mov edx, [ebx+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 003151F8 mov ecx, [esp+0x08]
    c.eax = 0u;  // 003151FC xor eax, eax
    W32(c.edx + c.ecx * 4, c.eax);  // 003151FE mov [edx+ecx*4], eax
    c.ebx = Pop(c);  // 00315201 pop ebx
    return Ret(c, 0xC);  // 00315202 ret 0x0C
}

// Stream_ReadVec3BE: three big-endian floats read from the stream (ecx: position, eax: base) into edi
void Stream_ReadVec3BE(X86Context& c) {
    Push(c, c.ecx);  // 00316480 push ecx
    c.edx = 0u;  // 00316481 xor edx, edx
    Push(c, c.ebx);  // 00316483 push ebx
    Push(c, c.esi);  // 00316484 push esi
    c.esi = R32(c.ecx);  // 00316485 mov esi, [ecx]
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 00316487 mov dh, [esi+eax*1+0x03]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 0031648B movzx ebx, byte ptr [esi+eax*1+0x01]
    c.esi = c.esi + 0x4u;  // 00316490 add esi, 0x04
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 - 0x2u)));  // 00316493 mov dl, [esi+eax*1-0x02]
    c.edx = c.edx << 0x8u;  // 00316497 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 0031649A or edx, ebx
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 - 0x4u));  // 0031649C movzx ebx, byte ptr [esi+eax*1-0x04]
    c.edx = c.edx << 0x8u;  // 003164A1 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164A4 or edx, ebx
    W32(c.esp + 0x8u, c.edx);  // 003164A6 mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003164AA movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx, c.esi);  // 003164B0 mov [ecx], esi
    W32(c.edi, c.xmm[0].u[0]);  // 003164B2 movss [edi], xmm0
    c.esi = R32(c.ecx);  // 003164B6 mov esi, [ecx]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 003164B8 movzx ebx, byte ptr [esi+eax*1+0x01]
    c.edx = 0u;  // 003164BD xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 003164BF mov dh, [esi+eax*1+0x03]
    c.esi = c.esi + 0x4u;  // 003164C3 add esi, 0x04
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 - 0x2u)));  // 003164C6 mov dl, [esi+eax*1-0x02]
    c.edx = c.edx << 0x8u;  // 003164CA shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164CD or edx, ebx
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 - 0x4u));  // 003164CF movzx ebx, byte ptr [esi+eax*1-0x04]
    c.edx = c.edx << 0x8u;  // 003164D4 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164D7 or edx, ebx
    W32(c.esp + 0x8u, c.edx);  // 003164D9 mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003164DD movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx, c.esi);  // 003164E3 mov [ecx], esi
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 003164E5 movss [edi+0x04], xmm0
    c.esi = R32(c.ecx);  // 003164EA mov esi, [ecx]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 003164EC movzx ebx, byte ptr [esi+eax*1+0x01]
    c.edx = 0u;  // 003164F1 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 003164F3 mov dh, [esi+eax*1+0x03]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x2u)));  // 003164F7 mov dl, [esi+eax*1+0x02]
    c.eax = uint32_t(R8(c.esi + c.eax * 1));  // 003164FB movzx eax, byte ptr [esi+eax*1]
    c.edx = c.edx << 0x8u;  // 003164FF shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 00316502 or edx, ebx
    c.edx = c.edx << 0x8u;  // 00316504 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 00316507 or edx, eax
    c.esi = c.esi + 0x4u;  // 00316509 add esi, 0x04
    W32(c.ecx, c.esi);  // 0031650C mov [ecx], esi
    W32(c.esp + 0x8u, c.edx);  // 0031650E mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00316512 movss xmm0, dword ptr [esp+0x08]
    c.esi = Pop(c);  // 00316518 pop esi
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00316519 movss [edi+0x08], xmm0
    c.ebx = Pop(c);  // 0031651E pop ebx
    c.ecx = Pop(c);  // 0031651F pop ecx
    return Ret(c);  // 00316520 ret
}

// Stream_ReadString: a counted string read from the stream in place: its bytes moved down two and ended with zeros; the string's address returned
void Stream_ReadString(X86Context& c) {
    uint32_t flags_a = 0;
    c.edx = 0u;  // 00316530 xor edx, edx
    Push(c, c.esi);  // 00316532 push esi
    c.esi = R32(c.eax);  // 00316533 mov esi, [eax]
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.ecx * 1 + 0x1u)));  // 00316535 mov dh, [esi+ecx*1+0x01]
    Push(c, c.edi);  // 00316539 push edi
    c.edi = c.esi + 0x2u;  // 0031653A lea edi, [esi+0x02]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 0031653D mov dl, [esi+ecx*1]
    W32(c.eax, c.edi);  // 00316540 mov [eax], edi
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 00316542 movsx edx, dx
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 00316547 jle 0x00316563
        Push(c, c.ebp);  // 00316549 push ebp
        c.ebp = c.edx;  // 0031654A mov ebp, edx
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.eax);  // 00316550 mov edx, [eax]
            c.esi = c.edx + c.ecx * 1;  // 00316552 lea esi, [edx+ecx*1]
            SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00316555 mov dl, [esi]
            W8(c.esi - 0x2u, uint8_t((c.edx & 0xFF)));  // 00316557 mov [esi-0x02], dl
            c.esi = R32(c.eax);  // 0031655A mov esi, [eax]
            c.esi = c.esi + 1u;  // 0031655C inc esi
            c.ebp = c.ebp - 1u; flags_a = c.ebp;  // 0031655D dec ebp
            W32(c.eax, c.esi);  // 0031655E mov [eax], esi
        } while (flags_a != 0);  // 00316560 jnz 0x00316550
        c.ebp = Pop(c);  // 00316562 pop ebp
    }
    c.edx = R32(c.eax);  // 00316563 mov edx, [eax]
    W8(c.edx + c.ecx * 1 - 0x2u, uint8_t(0x0u));  // 00316565 mov byte ptr [edx+ecx*1-0x02], 0x00
    c.eax = R32(c.eax);  // 0031656A mov eax, [eax]
    W8(c.eax + c.ecx * 1 - 0x1u, uint8_t(0x0u));  // 0031656C mov byte ptr [eax+ecx*1-0x01], 0x00
    c.eax = c.edi + c.ecx * 1 - 0x2u;  // 00316571 lea eax, [edi+ecx*1-0x02]
    c.edi = Pop(c);  // 00316575 pop edi
    c.esi = Pop(c);  // 00316576 pop esi
    return Ret(c);  // 00316577 ret
}

// HudCompAmmo_Update: the ammo HUD's four texts updated (0x3166a0) and two of them redrawn (ret 8)
void HudCompAmmo_Update(X86Context& c) {
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 00319310 movss xmm3, dword ptr [esp+0x08]
    Push(c, c.ebx);  // 00319316 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00319317 mov bl, [esp+0x08]
    Push(c, c.esi);  // 0031931B push esi
    c.esi = c.ecx;  // 0031931C mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 0031931E mov edx, [esi+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319321 mov al, bl
    c.xmm[0] = c.xmm[3];  // 00319323 movaps xmm0, xmm3
    CallAt(c, 0x003166A0, 0x0031932B);  // 00319326 call 0x003166A0
    c.edx = R32(c.esi + 0xCu);  // 0031932B mov edx, [esi+0x0C]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0031932E mov al, bl
    CallAt(c, 0x003166A0, 0x00319335);  // 00319330 call 0x003166A0
    c.edx = R32(c.esi + 0x10u);  // 00319335 mov edx, [esi+0x10]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319338 mov al, bl
    CallAt(c, 0x003166A0, 0x0031933F);  // 0031933A call 0x003166A0
    c.edx = R32(c.esi + 0x14u);  // 0031933F mov edx, [esi+0x14]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319342 mov al, bl
    CallAt(c, 0x003166A0, 0x00319349);  // 00319344 call 0x003166A0
    c.ecx = R32(c.esi + 0x8u);  // 00319349 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031934C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xC4u), 0x00319354);  // 0031934E call [eax+0xC4]
    c.ecx = R32(c.esi + 0x14u);  // 00319354 mov ecx, [esi+0x14]
    c.edx = R32(c.ecx);  // 00319357 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xC4u), 0x0031935F);  // 00319359 call [edx+0xC4]
    c.esi = Pop(c);  // 0031935F pop esi
    c.ebx = Pop(c);  // 00319360 pop ebx
    return Ret(c, 0x8);  // 00319361 ret 0x08
}

// CreateProfileMenu_Draw: the create profile menu's children drawn and the movie frame shown when one plays
void CreateProfileMenu_Draw(X86Context& c) {
    uint32_t flags_a = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B6B0 mov al, [0x0095F91E]
    flags_a = (c.eax & 0xFF);  // 0031B6B5 test al, al
    Push(c, c.edi);  // 0031B6B7 push edi
    c.edi = c.ecx;  // 0031B6B8 mov edi, ecx
    if (flags_a == 0) {  // 0031B6BA jnz 0x0031B6EF
        Push(c, c.esi);  // 0031B6BC push esi
        c.esi = R32(c.edi + 0x34u);  // 0031B6BD mov esi, [edi+0x34]
        // test esi, esi
        if (c.esi != 0) {  // 0031B6C2 jz 0x0031B6C9
            CallAt(c, 0x00310010, 0x0031B6C9);  // 0031B6C4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031B6C9 mov eax, [edi+0x38]
        flags_a = c.eax;  // 0031B6CC test eax, eax
        c.esi = Pop(c);  // 0031B6CE pop esi
        if (flags_a != 0) {  // 0031B6CF jz 0x0031B6D8
            c.ecx = c.eax;  // 0031B6D1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031B6D3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031B6D8);  // 0031B6D5 call [eax+0x3C]
        }
        c.ecx = c.edi;  // 0031B6D8 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031B6DF);  // 0031B6DA call 0x00314C30
        c.ecx = R32(c.edi + 0x3Cu);  // 0031B6DF mov ecx, [edi+0x3C]
        c.edx = R32(c.ecx);  // 0031B6E2 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x0031B6E7);  // 0031B6E4 call [edx+0x44]
        c.ecx = R32(c.edi + 0x40u);  // 0031B6E7 mov ecx, [edi+0x40]
        c.eax = R32(c.ecx);  // 0031B6EA mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x0031B6EF);  // 0031B6EC call [eax+0x44]
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031B6EF mov al, [0x0095F916]
    flags_a = (c.eax & 0xFF);  // 0031B6F4 test al, al
    c.edi = Pop(c);  // 0031B6F6 pop edi
    if (flags_a == 0) {  // 0031B6F7 jnz 0x0031B728
        c.ecx = R32(0x95F454u);  // 0031B6F9 mov ecx, [0x0095F454]
        // test ecx, ecx
        if (c.ecx == 0) {  // 0031B701 jz 0x0031B728
            return Ret(c);  // 0031B728 ret
        }
        c.edx = R32(c.ecx);  // 0031B703 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x8u), 0x0031B708);  // 0031B705 call [edx+0x08]
        CallAt(c, 0x0030FCA0, 0x0031B70D);  // 0031B708 call 0x0030FCA0
        c.ecx = R32(0x95F454u);  // 0031B70D mov ecx, [0x0095F454]
        CallAt(c, 0x000CF100, 0x0031B718);  // 0031B713 call 0x000CF100
        c.ecx = R32(0x95F458u);  // 0031B718 mov ecx, [0x0095F458]
        Push(c, c.ecx);  // 0031B71E push ecx
        W32(c.ecx + 0x60u, c.eax);  // 0031B71F mov [ecx+0x60], eax
        CallAt(c, 0x0005E270, 0x0031B727);  // 0031B722 call 0x0005E270
        c.ecx = Pop(c);  // 0031B727 pop ecx
    }
    return Ret(c);  // 0031B728 ret
}

// DialogMgr_OnButtonUp: a dialog's button release handled: the button's flash started on its own side (ret 8)
void DialogMgr_OnButtonUp(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(0x95F8F8u);  // 0031F7F0 mov eax, [0x0095F8F8]
    Push(c, c.esi);  // 0031F7F5 push esi
    c.esi = c.ecx;  // 0031F7F6 mov esi, ecx
    c.ecx = 0u;  // 0031F7F8 xor ecx, ecx
    flags_a = c.eax; flags_b = c.ecx;  // 0031F7FA cmp eax, ecx
    Push(c, c.edi);  // 0031F7FC push edi
    if (flags_a != flags_b) {  // 0031F7FD jz 0x0031F80A
        c.eax = R32(c.eax + 0x4u);  // 0031F7FF mov eax, [eax+0x04]
        c.edx = R32(c.eax + 0x3Cu);  // 0031F802 mov edx, [eax+0x3C]
        W8(c.edx + 0x35u, uint8_t((c.ecx & 0xFF)));  // 0031F805 mov [edx+0x35], cl
    } else {
        c.eax = R32(0x95F8FCu);  // 0031F80A mov eax, [0x0095F8FC]
        c.edx = R32(c.eax + 0x4u);  // 0031F80F mov edx, [eax+0x04]
        c.eax = R32(c.edx + 0x1Cu);  // 0031F812 mov eax, [edx+0x1C]
        W8(c.eax + 0x34u, uint8_t((c.ecx & 0xFF)));  // 0031F815 mov [eax+0x34], cl
    }
    c.edi = R32(c.esp + 0xCu);  // 0031F818 mov edi, [esp+0x0C]
    // cmp edi, 0x02
    if (c.edi != 0x2u) {  // 0031F81F jz 0x0031F884
        c.ecx = R32(c.esp + 0x10u);  // 0031F821 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0031F825 push ecx
        Push(c, c.edi);  // 0031F826 push edi
        c.ecx = c.esi;  // 0031F827 mov ecx, esi
        CallAt(c, 0x0030EC70, 0x0031F82E);  // 0031F829 call 0x0030EC70
        // cmp edi, 0x04
        if (c.edi == 0x4u) {  // 0031F831 jnz 0x0031F85B
            c.ecx = R32(c.esi + 0x1Cu);  // 0031F833 mov ecx, [esi+0x1C]
            SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0031F836 mov al, [ecx+0x44]
            c.edx = 0u;  // 0031F839 xor edx, edx
            SetLow8(c.edx, (c.eax & 0xFF));  // 0031F83B mov dl, al
            c.edx = c.edx >> 0x2u;  // 0031F83D shr edx, 0x02
            // test dl, 0x01
            if (int8_t(((c.edx & 0xFF) & 0x1u)) == 0) {  // 0031F843 jz 0x0031F884
                c.edi = Pop(c);  // 0031F884 pop edi
                c.esi = Pop(c);  // 0031F885 pop esi
                return Ret(c, 0x8);  // 0031F886 ret 0x08
            }
            SetLow8(c.eax, ((c.eax & 0xFF) | 0x1u));  // 0031F845 or al, 0x01
            W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F847 mov [ecx+0x44], al
            c.ecx = R32(c.ecx);  // 0031F84A mov ecx, [ecx]
            c.eax = R32(c.ecx);  // 0031F84C mov eax, [ecx]
            Push(c, 0x3F800000u);  // 0031F84E push 0x3F800000
            CallAt(c, R32(c.eax + 0x78u), 0x0031F856);  // 0031F853 call [eax+0x78]
            c.edi = Pop(c);  // 0031F856 pop edi
            c.esi = Pop(c);  // 0031F857 pop esi
            return Ret(c, 0x8);  // 0031F858 ret 0x08
        }
        // cmp edi, 0x08
        if (c.edi != 0x8u) {  // 0031F85E jnz 0x0031F884
            c.edi = Pop(c);  // 0031F884 pop edi
            c.esi = Pop(c);  // 0031F885 pop esi
            return Ret(c, 0x8);  // 0031F886 ret 0x08
        }
        c.ecx = R32(c.esi + 0x1Cu);  // 0031F860 mov ecx, [esi+0x1C]
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0031F863 mov al, [ecx+0x44]
        c.edx = 0u;  // 0031F866 xor edx, edx
        SetLow8(c.edx, (c.eax & 0xFF));  // 0031F868 mov dl, al
        c.edx = c.edx >> 0x2u;  // 0031F86A shr edx, 0x02
        // test dl, 0x01
        if (int8_t(((c.edx & 0xFF) & 0x1u)) == 0) {  // 0031F870 jz 0x0031F884
            c.edi = Pop(c);  // 0031F884 pop edi
            c.esi = Pop(c);  // 0031F885 pop esi
            return Ret(c, 0x8);  // 0031F886 ret 0x08
        }
        SetLow8(c.eax, ((c.eax & 0xFF) | 0x2u));  // 0031F872 or al, 0x02
        W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F874 mov [ecx+0x44], al
        c.ecx = R32(c.ecx + 0x4u);  // 0031F877 mov ecx, [ecx+0x04]
        c.eax = R32(c.ecx);  // 0031F87A mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0031F87C push 0x3F800000
        CallAt(c, R32(c.eax + 0x78u), 0x0031F884);  // 0031F881 call [eax+0x78]
    }
    c.edi = Pop(c);  // 0031F884 pop edi
    c.esi = Pop(c);  // 0031F885 pop esi
    return Ret(c, 0x8);  // 0031F886 ret 0x08
}

// DialogMgr_ResetAndStop: the dialog's state reset (+0x38 from 0x8ddaa8) and the movie stopped
void DialogMgr_ResetAndStop(X86Context& c) {
    c.eax = 0u;  // 0031F900 xor eax, eax
    W32(c.ecx + 0x40u, c.eax);  // 0031F902 mov [ecx+0x40], eax
    LoadSS(c, 0, R32(0x8DDAA8u));  // 0031F905 movss xmm0, dword ptr [0x008DDAA8]
    Push(c, 0x1u);  // 0031F90D push 0x01
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 0031F90F movss [ecx+0x38], xmm0
    W8(c.ecx + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 0031F914 mov [ecx+0x3C], al
    CallAt(c, 0x00316320, 0x0031F91C);  // 0031F917 call 0x00316320
    c.ecx = Pop(c);  // 0031F91C pop ecx
    return Ret(c);  // 0031F91D ret
}

// HudCompAmmo_Setup: the ammo HUD's seven texts found by name in the layout (0x321650) (ret 4)
void HudCompAmmo_Setup(X86Context& c) {
    Push(c, c.esi);  // 00324640 push esi
    Push(c, c.edi);  // 00324641 push edi
    c.edi = R32(c.esp + 0xCu);  // 00324642 mov edi, [esp+0x0C]
    Push(c, 0x82DF98u);  // 00324646 push 0x82DF98
    c.eax = c.edi;  // 0032464B mov eax, edi
    c.esi = c.ecx;  // 0032464D mov esi, ecx
    CallAt(c, 0x00321650, 0x00324654);  // 0032464F call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 00324654 mov [esi+0x08], eax
    Push(c, 0x82DF84u);  // 00324657 push 0x82DF84
    c.eax = c.edi;  // 0032465C mov eax, edi
    CallAt(c, 0x00321650, 0x00324663);  // 0032465E call 0x00321650
    W32(c.esi + 0xCu, c.eax);  // 00324663 mov [esi+0x0C], eax
    Push(c, 0x82DF74u);  // 00324666 push 0x82DF74
    c.eax = c.edi;  // 0032466B mov eax, edi
    CallAt(c, 0x00321650, 0x00324672);  // 0032466D call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00324672 mov [esi+0x10], eax
    Push(c, 0x82DF60u);  // 00324675 push 0x82DF60
    c.eax = c.edi;  // 0032467A mov eax, edi
    CallAt(c, 0x00321650, 0x00324681);  // 0032467C call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 00324681 mov [esi+0x14], eax
    Push(c, 0x82DF50u);  // 00324684 push 0x82DF50
    c.eax = c.edi;  // 00324689 mov eax, edi
    CallAt(c, 0x00321650, 0x00324690);  // 0032468B call 0x00321650
    W32(c.esi + 0x18u, c.eax);  // 00324690 mov [esi+0x18], eax
    Push(c, 0x82DF3Cu);  // 00324693 push 0x82DF3C
    c.eax = c.edi;  // 00324698 mov eax, edi
    CallAt(c, 0x00321650, 0x0032469F);  // 0032469A call 0x00321650
    W32(c.esi + 0x1Cu, c.eax);  // 0032469F mov [esi+0x1C], eax
    Push(c, 0x82DF2Cu);  // 003246A2 push 0x82DF2C
    c.eax = c.edi;  // 003246A7 mov eax, edi
    CallAt(c, 0x00321650, 0x003246AE);  // 003246A9 call 0x00321650
    c.edi = Pop(c);  // 003246AE pop edi
    W32(c.esi + 0x20u, c.eax);  // 003246AF mov [esi+0x20], eax
    c.esi = Pop(c);  // 003246B2 pop esi
    return Ret(c, 0x4);  // 003246B3 ret 0x04
}

// Panel_ReadTextDesc: a text panel's description read from the stream: colour, string, font and three flags (ret 4)
void Panel_ReadTextDesc(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 0032C0B0 push ebx
    c.ebx = c.eax;  // 0032C0B1 mov ebx, eax
    c.eax = R32(c.edi);  // 0032C0B3 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x2u)));  // 0032C0B5 mov cl, [eax+ebx*1+0x02]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032C0B9 mov dl, [eax+ebx*1+0x01]
    c.eax = c.eax + 0x4u;  // 0032C0BD add eax, 0x04
    Push(c, c.ebp);  // 0032C0C0 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0032C0C1 mov ebp, [esp+0x0C]
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0032C0C5 mov [esp+0x0C], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x4u)));  // 0032C0C9 mov cl, [eax+ebx*1-0x04]
    W8(c.esp + 0xDu, uint8_t((c.edx & 0xFF)));  // 0032C0CD mov [esp+0x0D], dl
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 - 0x1u)));  // 0032C0D1 mov dl, [eax+ebx*1-0x01]
    W32(c.edi, c.eax);  // 0032C0D5 mov [edi], eax
    W8(c.esp + 0xEu, uint8_t((c.ecx & 0xFF)));  // 0032C0D7 mov [esp+0x0E], cl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 0032C0DB mov [esp+0x0F], dl
    c.eax = R32(c.esp + 0xCu);  // 0032C0DF mov eax, [esp+0x0C]
    W32(c.ebp + 0x8u, c.eax);  // 0032C0E3 mov [ebp+0x08], eax
    c.eax = R32(c.edi);  // 0032C0E6 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C0E8 mov cl, [eax+ebx*1]
    c.eax = c.eax + 1u;  // 0032C0EB inc eax
    flags_a = (c.ecx & 0xFF);  // 0032C0EC test cl, cl
    W32(c.edi, c.eax);  // 0032C0EE mov [edi], eax
    SetLow8(c.eax, (flags_a != 0) ? 1u : 0u);  // 0032C0F0 setnz al
    flags_a = (c.eax & 0xFF);  // 0032C0F3 test al, al
    W8(c.ebp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0032C0F5 mov [ebp+0x0C], al
    if (flags_a != 0) {  // 0032C0F8 jz 0x0032C142
        Push(c, c.esi);  // 0032C0FA push esi
        c.eax = c.edi;  // 0032C0FB mov eax, edi
        c.ecx = c.ebx;  // 0032C0FD mov ecx, ebx
        CallAt(c, 0x00316530, 0x0032C104);  // 0032C0FF call 0x00316530
        c.esi = c.eax;  // 0032C104 mov esi, eax
        W32(c.ebp + 0x4u, c.eax);  // 0032C106 mov [ebp+0x04], eax
        CallAt(c, 0x00322B30, 0x0032C10E);  // 0032C109 call 0x00322B30
        W32(c.ebp, c.eax);  // 0032C10E mov [ebp], eax
        c.eax = R32(c.edi);  // 0032C111 mov eax, [edi]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C113 mov cl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C116 inc eax
        W32(c.edi, c.eax);  // 0032C117 mov [edi], eax
        // test cl, cl
        SetLow8(c.ecx, (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) ? 1u : 0u);  // 0032C11B setnz cl
        W8(c.ebp + 0xDu, uint8_t((c.ecx & 0xFF)));  // 0032C11E mov [ebp+0x0D], cl
        c.eax = R32(c.edi);  // 0032C121 mov eax, [edi]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C123 mov cl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C126 inc eax
        W32(c.edi, c.eax);  // 0032C127 mov [edi], eax
        // test cl, cl
        SetLow8(c.edx, (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) ? 1u : 0u);  // 0032C12B setnz dl
        W8(c.ebp + 0xEu, uint8_t((c.edx & 0xFF)));  // 0032C12E mov [ebp+0x0E], dl
        c.eax = R32(c.edi);  // 0032C131 mov eax, [edi]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C133 mov bl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C136 inc eax
        W32(c.edi, c.eax);  // 0032C137 mov [edi], eax
        // test bl, bl
        SetLow8(c.eax, (int8_t(((c.ebx & 0xFF) & (c.ebx & 0xFF))) != 0) ? 1u : 0u);  // 0032C13B setnz al
        W8(c.ebp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0032C13E mov [ebp+0x0F], al
        c.esi = Pop(c);  // 0032C141 pop esi
    }
    c.ebp = Pop(c);  // 0032C142 pop ebp
    c.ebx = Pop(c);  // 0032C143 pop ebx
    return Ret(c, 0x4);  // 0032C144 ret 0x04
}

// UIMenu_AddSoundItem: a sound menu item (0x18 bytes) made and put in the slot of the argument, 0 when the allocation fails (ret 8)
void UIMenu_AddSoundItem(X86Context& c) {
    Push(c, c.esi);  // 0032E9B0 push esi
    Push(c, c.edi);  // 0032E9B1 push edi
    Push(c, 0x18u);  // 0032E9B2 push 0x18
    c.esi = c.ecx;  // 0032E9B4 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0032E9BB);  // 0032E9B6 call 0x00042C10
    c.edi = c.eax;  // 0032E9BB mov edi, eax
    c.esp = c.esp + 0x4u;  // 0032E9BD add esp, 0x04
    // test edi, edi
    if (c.edi != 0) {  // 0032E9C2 jz 0x0032E9E5
        c.eax = R32(c.esp + 0x10u);  // 0032E9C4 mov eax, [esp+0x10]
        Push(c, 0x1u);  // 0032E9C8 push 0x01
        Push(c, c.esi);  // 0032E9CA push esi
        Push(c, c.eax);  // 0032E9CB push eax
        c.eax = 0x8u;  // 0032E9CC mov eax, 0x08
        CallAt(c, 0x0032A7E0, 0x0032E9D6);  // 0032E9D1 call 0x0032A7E0
        c.ecx = R32(c.esi + 0x4u);  // 0032E9D6 mov ecx, [esi+0x04]
        c.edx = R32(c.esp + 0xCu);  // 0032E9D9 mov edx, [esp+0x0C]
        c.edi = Pop(c);  // 0032E9DD pop edi
        W32(c.ecx + c.edx * 4, c.eax);  // 0032E9DE mov [ecx+edx*4], eax
        c.esi = Pop(c);  // 0032E9E1 pop esi
        return Ret(c, 0x8);  // 0032E9E2 ret 0x08
    }
    c.ecx = R32(c.esi + 0x4u);  // 0032E9E5 mov ecx, [esi+0x04]
    c.edx = R32(c.esp + 0xCu);  // 0032E9E8 mov edx, [esp+0x0C]
    c.eax = 0u;  // 0032E9EC xor eax, eax
    c.edi = Pop(c);  // 0032E9EE pop edi
    W32(c.ecx + c.edx * 4, c.eax);  // 0032E9EF mov [ecx+edx*4], eax
    c.esi = Pop(c);  // 0032E9F2 pop esi
    return Ret(c, 0x8);  // 0032E9F3 ret 0x08
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001FAB40) { Path_RemainingLength(ctx); }
DECOMP_FUNC(002F4770) { SV_AddOperatorCommands(ctx); }
DECOMP_FUNC(002F48E0) { SV_Init(ctx); }
DECOMP_FUNC(002F4A50) { Scr_TeamFromString(ctx); }
DECOMP_FUNC(002F5140) { SetFlag95F91F_IfZero(ctx); }
DECOMP_FUNC(002F5340) { Crt_CallFree(ctx); }
DECOMP_FUNC(002F60F0) { HudElem_SetDefaultScale(ctx); }
DECOMP_FUNC(002F6950) { GScr_ClearLookTarget(ctx); }
DECOMP_FUNC(002F6AC0) { GScr_SetLookAtPoint(ctx); }
DECOMP_FUNC(002F6CF0) { GScr_ClearAimFlag(ctx); }
DECOMP_FUNC(002F6F40) { GScr_SetTurnSpeed(ctx); }
DECOMP_FUNC(002F6FB0) { GScr_SetTurnRange(ctx); }
DECOMP_FUNC(002F9AD0) { GScr_GetEntityScriptObject(ctx); }
DECOMP_FUNC(002FB160) { Entity_SetOriginReset(ctx); }
DECOMP_FUNC(002FD420) { GScr_SetAnimTreeFlags(ctx); }
DECOMP_FUNC(002FD6E0) { Vehicle_DrawCountWarning(ctx); }
DECOMP_FUNC(002FF840) { Scr_FreeStrings(ctx); }
DECOMP_FUNC(003019B0) { GScr_StopSoundOnEntity(ctx); }
DECOMP_FUNC(00301A50) { GScr_PlaySoundAtVolume(ctx); }
DECOMP_FUNC(00301C80) { Rumble_Start(ctx); }
DECOMP_FUNC(00302740) { HudElem_SetupFromArgs(ctx); }
DECOMP_FUNC(00302800) { HudElem_StartFade(ctx); }
DECOMP_FUNC(00304500) { GScr_GetModelName(ctx); }
DECOMP_FUNC(003050B0) { GScr_GetTagOrigin(ctx); }
DECOMP_FUNC(00305330) { Spawn_EntityAtPoint(ctx); }
DECOMP_FUNC(00306030) { Spawn_EntityAtPointAngles(ctx); }
DECOMP_FUNC(003061E0) { Spawn_ItemAtPoint(ctx); }
DECOMP_FUNC(003088B0) { GScr_SetEntityMethods(ctx); }
DECOMP_FUNC(00308FB0) { Scr_CallWithEmptyString(ctx); }
DECOMP_FUNC(0030D1E0) { FE_SplitPlayTime_Advance(ctx); }
DECOMP_FUNC(0030E6F0) { ControllerConfigMenu_SetTexts(ctx); }
DECOMP_FUNC(0030F4D0) { UIText_ReplaceNewlines(ctx); }
DECOMP_FUNC(00314550) { DialogMgr_DrawOverlay(ctx); }
DECOMP_FUNC(003145C0) { DialogMgr_DrawIfActive(ctx); }
DECOMP_FUNC(003151C0) { UIMenu_AddItem(ctx); }
DECOMP_FUNC(00316480) { Stream_ReadVec3BE(ctx); }
DECOMP_FUNC(00316530) { Stream_ReadString(ctx); }
DECOMP_FUNC(00319310) { HudCompAmmo_Update(ctx); }
DECOMP_FUNC(0031B6B0) { CreateProfileMenu_Draw(ctx); }
DECOMP_FUNC(0031F7F0) { DialogMgr_OnButtonUp(ctx); }
DECOMP_FUNC(0031F900) { DialogMgr_ResetAndStop(ctx); }
DECOMP_FUNC(00324640) { HudCompAmmo_Setup(ctx); }
DECOMP_FUNC(0032C0B0) { Panel_ReadTextDesc(ctx); }
DECOMP_FUNC(0032E9B0) { UIMenu_AddSoundItem(ctx); }
