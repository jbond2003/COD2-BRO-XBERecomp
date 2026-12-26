// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Live_ReturnFalse_220FC0 (00220FC0): returns false in al (ret 8)
void Live_ReturnFalse_220FC0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 00220FC0 xor al, al
    return Ret(c, 0x8);  // 00220FC2 ret 0x08
}

// Live_CopyNetAddress (00221010): a network address record copied from eax to ecx: the three words at +4, the byte
// at +0x30, the words at +0x34..+0x3C and the 32 words at +0x10 (in: EAX, ECX)
void Live_CopyNetAddress(X86Context& c) {
    Push(c, c.esi);  // 00221010 push esi
    Push(c, c.edi);  // 00221011 push edi
    c.edx = c.eax + 0x4u;  // 00221012 lea edx, [eax+0x04]
    c.edi = R32(c.edx);  // 00221015 mov edi, [edx]
    c.esi = c.ecx + 0x4u;  // 00221017 lea esi, [ecx+0x04]
    W32(c.esi, c.edi);  // 0022101A mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 0022101C mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 0022101F mov [esi+0x04], edi
    c.edx = R32(c.edx + 0x8u);  // 00221022 mov edx, [edx+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00221025 mov [esi+0x08], edx
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x30u)));  // 00221028 mov dl, byte ptr [eax+0x30]
    W8(c.ecx + 0x30u, uint8_t((c.edx & 0xFF)));  // 0022102B mov byte ptr [ecx+0x30], dl
    c.edx = R32(c.eax + 0x34u);  // 0022102E mov edx, [eax+0x34]
    W32(c.ecx + 0x34u, c.edx);  // 00221031 mov [ecx+0x34], edx
    c.edx = R32(c.eax + 0x38u);  // 00221034 mov edx, [eax+0x38]
    W32(c.ecx + 0x38u, c.edx);  // 00221037 mov [ecx+0x38], edx
    c.edx = R32(c.eax + 0x3Cu);  // 0022103A mov edx, [eax+0x3C]
    W32(c.ecx + 0x3Cu, c.edx);  // 0022103D mov [ecx+0x3C], edx
    c.edi = c.ecx + 0x10u;  // 00221040 lea edi, [ecx+0x10]
    c.esi = c.eax + 0x10u;  // 00221043 lea esi, [eax+0x10]
    c.ecx = 0x8u;  // 00221046 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 0022104B rep movsd
    c.edi = Pop(c);  // 0022104D pop edi
    c.esi = Pop(c);  // 0022104E pop esi
    return Ret(c);  // 0022104F ret
}

// Rumble_Clear (00221050): a rumble record (ecx) cleared: two vectors, its flag byte, mode 2 and its two counters
// (in: ECX)
void Rumble_Clear(X86Context& c) {
    c.eax = 0u;  // 00221050 xor eax, eax
    c.edx = c.ecx + 0x4u;  // 00221052 lea edx, [ecx+0x04]
    W32(c.edx, c.eax);  // 00221055 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 00221057 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 0022105A mov [edx+0x08], eax
    c.edx = c.ecx + 0x10u;  // 0022105D lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 00221060 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 00221062 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 00221065 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.eax);  // 00221068 mov [edx+0x0C], eax
    W32(c.edx + 0x10u, c.eax);  // 0022106B mov [edx+0x10], eax
    W32(c.edx + 0x14u, c.eax);  // 0022106E mov [edx+0x14], eax
    W32(c.edx + 0x18u, c.eax);  // 00221071 mov [edx+0x18], eax
    W32(c.edx + 0x1Cu, c.eax);  // 00221074 mov [edx+0x1C], eax
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));  // 00221077 mov byte ptr [ecx+0x30], al
    W32(c.ecx + 0x34u, 0x2u);  // 0022107A mov dword ptr [ecx+0x34], 0x02
    W32(c.ecx + 0x3Cu, c.eax);  // 00221081 mov [ecx+0x3C], eax
    W32(c.ecx + 0x38u, c.eax);  // 00221084 mov [ecx+0x38], eax
    return Ret(c);  // 00221087 ret
}

// Live_StartPlayerQuery (00221090): a player's (eax, or 0 in a one-player session) query started (0x379FFE) with its
// buffers in the session (edi) and its busy flag set (in: EAX, EDI)
void Live_StartPlayerQuery(X86Context& c) {
    Push(c, c.esi);  // 00221090 push esi
    c.esi = c.eax;  // 00221091 mov esi, eax
    if (R32(c.edi + 0x4470u) == 0x1u) {  // 0022109A jnz 0x0022109E
        c.esi = 0u;  // 0022109C xor esi, esi
    }
    c.eax = c.esi;  // 0022109E mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 002210A0 imul eax, eax, 0xFE8
    c.eax = c.eax + c.edi;  // 002210A6 add eax, edi
    c.ecx = c.eax + 0x74u;  // 002210A8 lea ecx, [eax+0x74]
    Push(c, c.ecx);  // 002210AB push ecx
    c.eax = c.eax + 0x78u;  // 002210AC add eax, 0x78
    Push(c, c.eax);  // 002210AF push eax
    c.edx = c.esi + c.esi * 2 + 0x1110u;  // 002210B0 lea edx, [esi+esi*2+0x1110]
    c.eax = c.edi + c.edx * 4;  // 002210B7 lea eax, [edi+edx*4]
    Push(c, c.eax);  // 002210BA push eax
    Push(c, 0x0u);  // 002210BB push 0x00
    Push(c, 0xFAu);  // 002210BD push 0xFA
    Push(c, c.esi);  // 002210C2 push esi
    CallAt(c, 0x00379FFE, 0x002210C8);  // 002210C3 call 0x00379FFE
    c.ecx = c.esi + c.esi * 2;  // 002210C8 lea ecx, [esi+esi*2]
    W8(c.edi + c.ecx * 4 + 0x443Cu, uint8_t(0x1u));  // 002210CB mov byte ptr [edi+ecx*4+0x443C], 0x01
    c.esi = Pop(c);  // 002210D3 pop esi
    return Ret(c);  // 002210D4 ret
}

// Live_ReturnZero_2210E0 (002210E0): returns 0 (ret 8)
void Live_ReturnZero_2210E0(X86Context& c) {
    c.eax = 0u;  // 002210E0 xor eax, eax
    return Ret(c, 0x8);  // 002210E2 ret 0x08
}

// Live_ReturnZero_2210F0 (002210F0): returns 0 (ret 0x10)
void Live_ReturnZero_2210F0(X86Context& c) {
    c.eax = 0u;  // 002210F0 xor eax, eax
    return Ret(c, 0x10);  // 002210F2 ret 0x10
}

// Pad_GetState (00221150): the pad record (eax, 0 when only one pad +0x4470 is in use) inside the pad list
// (ecx+0x30, 0xFE8 bytes each) (in: ECX)
void Pad_GetState(X86Context& c) {
    if (R32(c.ecx + 0x4470u) == 0x1u) {  // 00221157 jnz 0x0022115B
        c.eax = 0u;  // 00221159 xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022115B imul eax, eax, 0xFE8
    c.eax = c.eax + c.ecx * 1 + 0x30u;  // 00221161 lea eax, [eax+ecx*1+0x30]
    return Ret(c);  // 00221165 ret
}

// Pad_EmptyUnused_221170 (00221170)
void Pad_EmptyUnused_221170(X86Context& c) {
    return Ret(c);  // 00221170 ret
}

// Pad_EmptyUnused_221180 (00221180)
void Pad_EmptyUnused_221180(X86Context& c) {
    return Ret(c);  // 00221180 ret
}

// Live_EmptyUnused_2211A0 (002211A0)
void Live_EmptyUnused_2211A0(X86Context& c) {
    return Ret(c);  // 002211A0 ret
}

// Live_ReturnZero_2211B0 (002211B0): returns 0
void Live_ReturnZero_2211B0(X86Context& c) {
    c.eax = 0u;  // 002211B0 xor eax, eax
    return Ret(c);  // 002211B2 ret
}

// Live_EmptyUnused_2211C0 (002211C0)
void Live_EmptyUnused_2211C0(X86Context& c) {
    return Ret(c);  // 002211C0 ret
}

// Live_EmptyUnused_2211D0 (002211D0)
void Live_EmptyUnused_2211D0(X86Context& c) {
    return Ret(c);  // 002211D0 ret
}

// Live_ReturnMinusOne (002211E0): returns -1 (in: EAX)
void Live_ReturnMinusOne(X86Context& c) {
    c.eax = c.eax | 0xFFFFFFFFu;  // 002211E0 or eax, 0xFFFFFFFF
    return Ret(c);  // 002211E3 ret
}

// Live_EmptyUnused_2211F0 (002211F0)
void Live_EmptyUnused_2211F0(X86Context& c) {
    return Ret(c);  // 002211F0 ret
}

// Live_Stub_221200 (00221200): does nothing
void Live_Stub_221200(X86Context& c) {
    return Ret(c);  // 00221200 ret
}

// Live_EmptyUnused_221210 (00221210)
void Live_EmptyUnused_221210(X86Context& c) {
    return Ret(c);  // 00221210 ret
}

// Live_EmptyUnused_221220 (00221220)
void Live_EmptyUnused_221220(X86Context& c) {
    return Ret(c);  // 00221220 ret
}

// Live_ReturnZero_221250 (00221250): returns 0
void Live_ReturnZero_221250(X86Context& c) {
    c.eax = 0u;  // 00221250 xor eax, eax
    return Ret(c);  // 00221252 ret
}

// Live_GetDrivePrefix (00221260): returns the drive prefix "d:" (0x83CAD8)
void Live_GetDrivePrefix(X86Context& c) {
    c.eax = 0x83CAD8u;  // 00221260 mov eax, 0x83CAD8
    return Ret(c);  // 00221265 ret
}

// Live_GetEmptyString_221270 (00221270): returns the empty string (0x82DFEB)
void Live_GetEmptyString_221270(X86Context& c) {
    c.eax = 0x82DFEBu;  // 00221270 mov eax, 0x82DFEB
    return Ret(c);  // 00221275 ret
}

// Live_EmptyUnused_221280 (00221280)
void Live_EmptyUnused_221280(X86Context& c) {
    return Ret(c);  // 00221280 ret
}

// Live_ReleaseBuffer (00221370): a buffer (ecx+0x60) freed: one item (0x3E7440) or eax of them (0x3E7490) (in: ECX,
// EAX)
void Live_ReleaseBuffer(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00221370 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00221376 jnz 0x0022137D
        return Jump(c, 0x003E7440);  // 00221378 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0022137D shl eax, 0x02
    Push(c, c.eax);  // 00221380 push eax
    CallAt(c, 0x003E7490, 0x00221386);  // 00221381 call 0x003E7490
    return Ret(c);  // 00221386 ret
}

// Live_SendVectorEvent (00221390): when the session (ecx) has a handle (+0x4434) a three-float vector and two
// arguments passed to it (0xE0781) (ret 0xC) (in: ECX)
void Live_SendVectorEvent(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4434u);  // 00221390 mov eax, [ecx+0x4434]
    ua = c.eax;
    Push(c, c.esi);  // 00221398 push esi
    if (ua != 0) {  // 00221399 jz 0x002213C4
        c.ecx = R32(c.esp + 0x10u);  // 0022139B mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0xCu);  // 0022139F mov edx, [esp+0x0C]
        Push(c, c.ecx);  // 002213A3 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 002213A4 mov ecx, [esp+0x0C]
        c.esi = R32(c.ecx);  // 002213A8 mov esi, [ecx]
        Push(c, c.edx);  // 002213AA push edx
        c.esp = c.esp - 0xCu;  // 002213AB sub esp, 0x0C
        c.edx = c.esp;  // 002213AE mov edx, esp
        W32(c.edx, c.esi);  // 002213B0 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 002213B2 mov esi, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 002213B5 mov ecx, [ecx+0x08]
        W32(c.edx + 0x4u, c.esi);  // 002213B8 mov [edx+0x04], esi
        Push(c, c.eax);  // 002213BB push eax
        W32(c.edx + 0x8u, c.ecx);  // 002213BC mov [edx+0x08], ecx
        CallAt(c, 0x000E0781, 0x002213C4);  // 002213BF call 0x000E0781
    }
    c.esi = Pop(c);  // 002213C4 pop esi
    return Ret(c, 0xC);  // 002213C5 ret 0x0C
}

// Live_ReadSessionInfo (002216E0): a 0x81-word record (edx) cleared; when the argument's kind is 2 it is read
// (0x379EC6) and checked (0x221450): true when that gives 0 (ret 4) (in: EDX)
void Live_ReadSessionInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 002216E0 push edi
    c.eax = 0u;  // 002216E1 xor eax, eax
    c.ecx = 0x81u;  // 002216E3 mov ecx, 0x81
    c.edi = c.edx;  // 002216E8 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 002216EA rep stosd
    c.eax = R32(c.esp + 0x8u);  // 002216EC mov eax, [esp+0x08]
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    c.edi = Pop(c);  // 002216F4 pop edi
    if (ua != ub) goto loc_0022170B;  // 002216F5 jnz 0x0022170B
    Push(c, c.edx);  // 002216F7 push edx
    CallAt(c, 0x00379EC6, 0x002216FD);  // 002216F8 call 0x00379EC6
    CallAt(c, 0x00221450, 0x00221702);  // 002216FD call 0x00221450
    if (c.eax != 0) goto loc_0022170B;  // 00221704 jnz 0x0022170B
    SetLow8(c.eax, 0x1u);  // 00221706 mov al, 0x01
    return Ret(c, 0x4);  // 00221708 ret 0x04
loc_0022170B:
    SetLow8(c.eax, 0u);  // 0022170B xor al, al
    return Ret(c, 0x4);  // 0022170D ret 0x04
}

// Live_UpdatePlayerState (00221710): the player's (0 in a one-player session) state at +0x64 set to 0 or 2 by its
// flag (+0x70) when it was 1 and no busy bits are set, then the session updated (0x2214B0) (in: ECX)
void Live_UpdatePlayerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00221710 push ebx
    c.ebx = c.ecx;  // 00221711 mov ebx, ecx
    c.edx = R32(c.ebx + 0x4470u);  // 00221713 mov edx, [ebx+0x4470]
    c.ecx = 0x1u;  // 00221719 mov ecx, 0x01
    if (c.edx == c.ecx) {  // 00221720 jnz 0x00221724
        c.eax = 0u;  // 00221722 xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00221724 imul eax, eax, 0xFE8
    c.edx = R32(c.eax + c.ebx * 1 + 0x3Cu);  // 0022172A mov edx, [eax+ebx*1+0x3C]
    ua = c.edx; ub = 0x10003u;
    c.eax = c.eax + c.ebx * 1 + 0x30u;  // 00221734 lea eax, [eax+ebx*1+0x30]
    if ((ua & ub) == 0) {  // 00221738 jnz 0x00221750
        if (R32(c.eax + 0x34u) == c.ecx) {  // 0022173D jnz 0x0022174D
            SetLow8(c.edx, uint32_t(R8(c.eax + 0x40u)));  // 0022173F mov dl, byte ptr [eax+0x40]
            c.ecx = 0u;  // 00221742 xor ecx, ecx
            SetLow8(c.ecx, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 00221746 setnz cl
            c.ecx = c.ecx - 1u;  // 00221749 dec ecx
            c.ecx = c.ecx & 0x2u;  // 0022174A and ecx, 0x02
        }
        W32(c.eax + 0x34u, c.ecx);  // 0022174D mov [eax+0x34], ecx
    }
    CallAt(c, 0x002214B0, 0x00221755);  // 00221750 call 0x002214B0
    c.ebx = Pop(c);  // 00221755 pop ebx
    return Ret(c);  // 00221756 ret
}

// Live_TogglePlayerFlags (002218D0): the player's (eax, 0 in a one-player session) flag bits edx toggled at +0x6C
// and sent to the service (0xD3EE3) (in: EAX, ESI, EDX)
void Live_TogglePlayerFlags(X86Context& c) {
    Push(c, c.edi);  // 002218D0 push edi
    c.edi = c.eax;  // 002218D1 mov edi, eax
    if (R32(c.esi + 0x4470u) == 0x1u) {  // 002218DA jnz 0x002218DE
        c.edi = 0u;  // 002218DC xor edi, edi
    }
    c.eax = c.edi;  // 002218DE mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 002218E0 imul eax, eax, 0xFE8
    c.ecx = c.eax + c.esi * 1 + 0x6Cu;  // 002218E6 lea ecx, [eax+esi*1+0x6C]
    c.eax = R32(c.ecx);  // 002218EA mov eax, [ecx]
    if ((c.edx & c.eax) != 0) {  // 002218EE jz 0x002218F8
        c.edx = ~c.edx;  // 002218F0 not edx
        c.edx = c.edx & c.eax;  // 002218F2 and edx, eax
        W32(c.ecx, c.edx);  // 002218F4 mov [ecx], edx
        goto loc_002218FC;  // 002218F6 jmp 0x002218FC
    }
    c.eax = c.eax | c.edx;  // 002218F8 or eax, edx
    W32(c.ecx, c.eax);  // 002218FA mov [ecx], eax
loc_002218FC:
    c.edx = R32(c.esi + 0x4414u);  // 002218FC mov edx, [esi+0x4414]
    c.eax = R32(c.esi + 0x4410u);  // 00221902 mov eax, [esi+0x4410]
    c.ecx = R32(c.ecx);  // 00221908 mov ecx, [ecx]
    Push(c, 0x0u);  // 0022190A push 0x00
    Push(c, 0x0u);  // 0022190C push 0x00
    Push(c, c.edx);  // 0022190E push edx
    c.edx = R32(c.esi + 0x14u);  // 0022190F mov edx, [esi+0x14]
    Push(c, c.eax);  // 00221912 push eax
    Push(c, c.ecx);  // 00221913 push ecx
    Push(c, c.edi);  // 00221914 push edi
    Push(c, c.edx);  // 00221915 push edx
    CallAt(c, 0x000D3EE3, 0x0022191B);  // 00221916 call 0x000D3EE3
    c.edi = Pop(c);  // 0022191B pop edi
    return Ret(c);  // 0022191C ret
}

// Live_SetPlayerStateFlag (00221920): a state flag (ebx) set or cleared (the byte argument) in a local player's word
// (+0x6C of the player ecx, player 0 when +0x4470 is 1) of the session (esi); when it changed, sent to the online
// service (0xD3EE3 with the session handle +0x14 and +0x4410/+0x4414), and for flag 0x10 the matching notification
// (0xD4ACA, 3, set or not) (ret 4) (in: ESI, EAX, EBX)
void Live_SetPlayerStateFlag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(c.esi + 0x4470u) == 0x1u) {  // 00221927 jnz 0x0022192B
        c.ecx = 0u;  // 00221929 xor ecx, ecx
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0022192B mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 00221931 push edi
    if (ua != 0) {  // 00221932 jz 0x00221985
        c.eax = c.ecx;  // 00221934 mov eax, ecx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00221936 imul eax, eax, 0xFE8
        c.edx = c.eax + c.esi * 1 + 0x6Cu;  // 0022193C lea edx, [eax+esi*1+0x6C]
        c.eax = R32(c.edx);  // 00221940 mov eax, [edx]
        c.edi = c.eax;  // 00221942 mov edi, eax
        c.edi = c.edi & c.ebx;  // 00221944 and edi, ebx
        if (c.edi == c.ebx) goto loc_002219D0;  // 00221948 jz 0x002219D0
        Push(c, 0x0u);  // 0022194E push 0x00
        c.eax = c.eax | c.ebx;  // 00221950 or eax, ebx
        Push(c, 0x0u);  // 00221952 push 0x00
        W32(c.edx, c.eax);  // 00221954 mov [edx], eax
        c.edx = R32(c.esi + 0x4414u);  // 00221956 mov edx, [esi+0x4414]
        Push(c, c.edx);  // 0022195C push edx
        c.edx = R32(c.esi + 0x4410u);  // 0022195D mov edx, [esi+0x4410]
        Push(c, c.edx);  // 00221963 push edx
        Push(c, c.eax);  // 00221964 push eax
        c.eax = R32(c.esi + 0x14u);  // 00221965 mov eax, [esi+0x14]
        Push(c, c.ecx);  // 00221968 push ecx
        Push(c, c.eax);  // 00221969 push eax
        CallAt(c, 0x000D3EE3, 0x0022196F);  // 0022196A call 0x000D3EE3
        if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;  // 00221972 jz 0x002219D0
        c.ecx = R32(c.esi + 0x14u);  // 00221974 mov ecx, [esi+0x14]
        Push(c, 0x1u);  // 00221977 push 0x01
        Push(c, 0x3u);  // 00221979 push 0x03
        Push(c, c.ecx);  // 0022197B push ecx
        CallAt(c, 0x000D4ACA, 0x00221981);  // 0022197C call 0x000D4ACA
        c.edi = Pop(c);  // 00221981 pop edi
        return Ret(c, 0x4);  // 00221982 ret 0x04
    }
    c.edx = c.ecx;  // 00221985 mov edx, ecx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));  // 00221987 imul edx, edx, 0xFE8
    c.edi = R32(c.edx + c.esi * 1 + 0x6Cu);  // 0022198D mov edi, [edx+esi*1+0x6C]
    ua = c.ebx; ub = c.edi;
    c.edx = c.edx + c.esi * 1 + 0x6Cu;  // 00221993 lea edx, [edx+esi*1+0x6C]
    if ((ua & ub) == 0) goto loc_002219D0;  // 00221997 jz 0x002219D0
    Push(c, 0x0u);  // 00221999 push 0x00
    c.eax = c.ebx;  // 0022199B mov eax, ebx
    c.eax = ~c.eax;  // 0022199D not eax
    c.eax = c.eax & c.edi;  // 0022199F and eax, edi
    Push(c, 0x0u);  // 002219A1 push 0x00
    W32(c.edx, c.eax);  // 002219A3 mov [edx], eax
    c.edx = R32(c.esi + 0x4414u);  // 002219A5 mov edx, [esi+0x4414]
    Push(c, c.edx);  // 002219AB push edx
    c.edx = R32(c.esi + 0x4410u);  // 002219AC mov edx, [esi+0x4410]
    Push(c, c.edx);  // 002219B2 push edx
    Push(c, c.eax);  // 002219B3 push eax
    c.eax = R32(c.esi + 0x14u);  // 002219B4 mov eax, [esi+0x14]
    Push(c, c.ecx);  // 002219B7 push ecx
    Push(c, c.eax);  // 002219B8 push eax
    CallAt(c, 0x000D3EE3, 0x002219BE);  // 002219B9 call 0x000D3EE3
    if (((c.ebx & 0xFF) & 0x10u) == 0) goto loc_002219D0;  // 002219C1 jz 0x002219D0
    c.ecx = R32(c.esi + 0x14u);  // 002219C3 mov ecx, [esi+0x14]
    Push(c, 0x0u);  // 002219C6 push 0x00
    Push(c, 0x3u);  // 002219C8 push 0x03
    Push(c, c.ecx);  // 002219CA push ecx
    CallAt(c, 0x000D4ACA, 0x002219D0);  // 002219CB call 0x000D4ACA
loc_002219D0:
    c.edi = Pop(c);  // 002219D0 pop edi
    return Ret(c, 0x4);  // 002219D1 ret 0x04
}

// Live_TogglePlayerReady (00221D50): the player's (eax, 0 in a one-player session) ready bit (bit 0 at +0x6C)
// toggled and sent to the service (0xD3EE3) (in: EAX, EDX)
void Live_TogglePlayerReady(X86Context& c) {
    Push(c, c.esi);  // 00221D50 push esi
    c.esi = c.eax;  // 00221D51 mov esi, eax
    c.eax = R32(c.edx + 0x4470u);  // 00221D53 mov eax, [edx+0x4470]
    if (c.eax != 0x1u) goto loc_00221D64;  // 00221D5C jnz 0x00221D64
    c.esi = 0u;  // 00221D5E xor esi, esi
    if (c.eax != c.eax) goto loc_00221D64;  // 00221D62 jnz 0x00221D64
loc_00221D64:
    c.eax = c.esi;  // 00221D64 mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00221D66 imul eax, eax, 0xFE8
    c.ecx = c.eax + c.edx * 1 + 0x6Cu;  // 00221D6C lea ecx, [eax+edx*1+0x6C]
    c.eax = R32(c.ecx);  // 00221D70 mov eax, [ecx]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00221D74 jz 0x00221D7B
        c.eax = c.eax & 0xFFFFFFFEu;  // 00221D76 and eax, 0xFFFFFFFE
        goto loc_00221D7E;  // 00221D79 jmp 0x00221D7E
    }
    c.eax = c.eax | 0x1u;  // 00221D7B or eax, 0x01
loc_00221D7E:
    Push(c, 0x0u);  // 00221D7E push 0x00
    W32(c.ecx, c.eax);  // 00221D80 mov [ecx], eax
    c.eax = R32(c.edx + 0x4414u);  // 00221D82 mov eax, [edx+0x4414]
    c.ecx = R32(c.ecx);  // 00221D88 mov ecx, [ecx]
    Push(c, 0x0u);  // 00221D8A push 0x00
    Push(c, c.eax);  // 00221D8C push eax
    c.eax = R32(c.edx + 0x4410u);  // 00221D8D mov eax, [edx+0x4410]
    c.edx = R32(c.edx + 0x14u);  // 00221D93 mov edx, [edx+0x14]
    Push(c, c.eax);  // 00221D96 push eax
    Push(c, c.ecx);  // 00221D97 push ecx
    Push(c, c.esi);  // 00221D98 push esi
    Push(c, c.edx);  // 00221D99 push edx
    CallAt(c, 0x000D3EE3, 0x00221D9F);  // 00221D9A call 0x000D3EE3
    c.esi = Pop(c);  // 00221D9F pop esi
    return Ret(c);  // 00221DA0 ret
}

// Live_SetPresence (00221E60): the presence value esi sent (0xD4D25) in a 0x18-byte record and kept at +0x4430 of
// the session (edi) (in: EDI, ESI)
void Live_SetPresence(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00221E60 sub esp, 0x18
    c.eax = 0u;  // 00221E63 xor eax, eax
    c.ecx = 0u;  // 00221E65 xor ecx, ecx
    c.edx = 0u;  // 00221E67 xor edx, edx
    W32(c.esp + 0x8u, c.eax);  // 00221E69 mov [esp+0x08], eax
    c.eax = c.esp;  // 00221E6D lea eax, [esp]
    W32(c.esp + 0xCu, c.ecx);  // 00221E70 mov [esp+0x0C], ecx
    c.ecx = R32(0x7CFF9Cu);  // 00221E74 mov ecx, [0x007CFF9C]
    Push(c, c.eax);  // 00221E7A push eax
    W32(c.esp + 0x18u, c.edx);  // 00221E7B mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.edx);  // 00221E7F mov [esp+0x14], edx
    c.edx = R32(c.edi + 0x14u);  // 00221E83 mov edx, [edi+0x14]
    Push(c, c.ecx);  // 00221E86 push ecx
    Push(c, c.edx);  // 00221E87 push edx
    W32(c.esp + 0xCu, 0x18u);  // 00221E88 mov dword ptr [esp+0x0C], 0x18
    W32(c.esp + 0x10u, c.esi);  // 00221E90 mov [esp+0x10], esi
    CallAt(c, 0x000D4D25, 0x00221E99);  // 00221E94 call 0x000D4D25
    W32(c.edi + 0x4430u, c.esi);  // 00221E99 mov [edi+0x4430], esi
    c.esp = c.esp + 0x18u;  // 00221E9F add esp, 0x18
    return Ret(c);  // 00221EA2 ret
}

// Live_GetPrivilegeBits (00222040): the service's flags read (0xD35AE): 0x20000 when that bit is set, else the
// 0x10000 bit (in: ECX)
void Live_GetPrivilegeBits(X86Context& c) {
    Push(c, c.ecx);  // 00222040 push ecx
    if (R32(c.ecx + 0x4470u) == 0x1u) {  // 00222048 jnz 0x0022204C
        c.eax = 0u;  // 0022204A xor eax, eax
    }
    c.edx = c.esp;  // 0022204C lea edx, [esp]
    Push(c, c.edx);  // 0022204F push edx
    Push(c, 0x0u);  // 00222050 push 0x00
    Push(c, c.eax);  // 00222052 push eax
    c.eax = R32(c.ecx + 0x14u);  // 00222053 mov eax, [ecx+0x14]
    Push(c, c.eax);  // 00222056 push eax
    CallAt(c, 0x000D35AE, 0x0022205C);  // 00222057 call 0x000D35AE
    c.eax = R32(c.esp);  // 0022205C mov eax, [esp]
    if ((c.eax & 0x20000u) != 0) {  // 00222064 jz 0x0022206D
        c.eax = 0x20000u;  // 00222066 mov eax, 0x20000
        c.ecx = Pop(c);  // 0022206B pop ecx
        return Ret(c);  // 0022206C ret
    }
    c.eax = c.eax & 0x10000u;  // 0022206D and eax, 0x10000
    c.ecx = Pop(c);  // 00222072 pop ecx
    return Ret(c);  // 00222073 ret
}

// Live_SendIfSignedIn (00222080): when signed in (+0x442C bit 0) and online (+0x44CB) the session's +0x28 sent
// (0xD35A4) (in: EAX, ECX)
void Live_SendIfSignedIn(X86Context& c) {
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002220A0;  // 00222087 jz 0x002220A0
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x44CBu)));  // 00222089 mov cl, byte ptr [eax+0x44CB]
    if ((c.ecx & 0xFF) == 0) goto loc_002220A0;  // 00222091 jz 0x002220A0
    c.ecx = R32(c.eax + 0x28u);  // 00222093 mov ecx, [eax+0x28]
    c.edx = R32(c.eax + 0x14u);  // 00222096 mov edx, [eax+0x14]
    Push(c, c.ecx);  // 00222099 push ecx
    Push(c, c.edx);  // 0022209A push edx
    CallAt(c, 0x000D35A4, 0x002220A0);  // 0022209B call 0x000D35A4
loc_002220A0:
    return Ret(c);  // 002220A0 ret
}

// Live_SendArgIfSignedIn (002220B0): when signed in (+0x442C bit 0) and online (+0x44CB) the argument sent (0xD35A4)
// (ret 4) (in: EAX, ECX)
void Live_SendArgIfSignedIn(X86Context& c) {
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002220D1;  // 002220B7 jz 0x002220D1
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x44CBu)));  // 002220B9 mov cl, byte ptr [eax+0x44CB]
    if ((c.ecx & 0xFF) == 0) goto loc_002220D1;  // 002220C1 jz 0x002220D1
    c.ecx = R32(c.esp + 0x4u);  // 002220C3 mov ecx, [esp+0x04]
    c.edx = R32(c.eax + 0x14u);  // 002220C7 mov edx, [eax+0x14]
    Push(c, c.ecx);  // 002220CA push ecx
    Push(c, c.edx);  // 002220CB push edx
    CallAt(c, 0x000D35A4, 0x002220D1);  // 002220CC call 0x000D35A4
loc_002220D1:
    return Ret(c, 0x4);  // 002220D1 ret 0x04
}

// Live_EmptyUnused_222140 (00222140)
void Live_EmptyUnused_222140(X86Context& c) {
    return Ret(c);  // 00222140 ret
}

// Live_GetEmptyString_222190 (00222190): returns the empty string (0x82DFEB)
void Live_GetEmptyString_222190(X86Context& c) {
    c.eax = 0x82DFEBu;  // 00222190 mov eax, 0x82DFEB
    return Ret(c);  // 00222195 ret
}

// Live_GetEmptyString_2221A0 (002221A0): returns the empty string (0x82DFEB)
void Live_GetEmptyString_2221A0(X86Context& c) {
    c.eax = 0x82DFEBu;  // 002221A0 mov eax, 0x82DFEB
    return Ret(c);  // 002221A5 ret
}

// Live_Call2931C0Ret1 (002226B0): 0x2931C0 run, then 1 returned
void Live_Call2931C0Ret1(X86Context& c) {
    CallAt(c, 0x002931C0, 0x002226B5);  // 002226B0 call 0x002931C0
    c.eax = 0x1u;  // 002226B5 mov eax, 0x01
    return Ret(c);  // 002226BA ret
}

// Live_GoOnline (002226C0): the session (0x95F6FC) marked online and told so (0xD35B8); returns true
void Live_GoOnline(X86Context& c) {
    c.eax = R32(0x95F6FCu);  // 002226C0 mov eax, [0x0095F6FC]
    W8(c.eax + 0x44CBu, uint8_t(0x1u));  // 002226C5 mov byte ptr [eax+0x44CB], 0x01
    c.ecx = R32(0x95F6FCu);  // 002226CC mov ecx, [0x0095F6FC]
    c.edx = R32(c.ecx + 0x14u);  // 002226D2 mov edx, [ecx+0x14]
    Push(c, 0x0u);  // 002226D5 push 0x00
    Push(c, c.edx);  // 002226D7 push edx
    CallAt(c, 0x000D35B8, 0x002226DD);  // 002226D8 call 0x000D35B8
    SetLow8(c.eax, 0x1u);  // 002226DD mov al, 0x01
    return Ret(c);  // 002226DF ret
}

// Live_ToggleReadyOnce (002227C0): once (0x8DD1CD) the player's ready bit toggled (Live_TogglePlayerReady) and the
// flag at 0x8DD120 cleared (in: EAX, ECX)
void Live_ToggleReadyOnce(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x8DD1CDu)));  // 002227C0 mov al, byte ptr [0x008DD1CD]
    if ((c.eax & 0xFF) == 0) {  // 002227C7 jnz 0x002227DD
        c.eax = R32(c.ecx + 0x44D0u);  // 002227C9 mov eax, [ecx+0x44D0]
        c.edx = c.ecx;  // 002227CF mov edx, ecx
        CallAt(c, 0x00221D50, 0x002227D6);  // 002227D1 call 0x00221D50
        W8(0x8DD1CDu, uint8_t(0x1u));  // 002227D6 mov byte ptr [0x008DD1CD], 0x01
    }
    W8(0x8DD120u, uint8_t(0x0u));  // 002227DD mov byte ptr [0x008DD120], 0x00
    return Ret(c);  // 002227E4 ret
}

// Live_LaunchMultiplayer (00222820): the session record (0x8DD130, 0x27 words) cleared and filled from the argument
// (0x55 bytes), marked set (0x8DD1CE), the player's address (+0x34 of the player record) copied in twice, converted
// (0x1E7911) and the command load_mp_exe run (ret 4) (in: ECX)
void Live_LaunchMultiplayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00222820 push ebp
    Push(c, c.esi);  // 00222821 push esi
    c.esi = R32(c.esp + 0xCu);  // 00222822 mov esi, [esp+0x0C]
    c.ebp = c.ecx;  // 00222826 mov ebp, ecx
    Push(c, c.edi);  // 00222828 push edi
    c.eax = 0u;  // 00222829 xor eax, eax
    c.ecx = 0x27u;  // 0022282B mov ecx, 0x27
    c.edi = 0x8DD130u;  // 00222830 mov edi, 0x8DD130
    x86_rep_stos(c, kernel::g_base, 4);  // 00222835 rep stosd
    W8(0x8DD1CEu, uint8_t(0x1u));  // 00222837 mov byte ptr [0x008DD1CE], 0x01
    c.ecx = 0x15u;  // 0022283E mov ecx, 0x15
    c.edi = 0x8DD130u;  // 00222843 mov edi, 0x8DD130
    x86_rep_movs(c, kernel::g_base, 4);  // 00222848 rep movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 0022284A movsw
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);  // 00222853 mov eax, [ebp+0x44D0]
    if (ua == ub) {  // 00222859 jnz 0x0022285D
        c.eax = 0u;  // 0022285B xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022285D imul eax, eax, 0xFE8
    c.eax = c.eax + c.ebp * 1 + 0x34u;  // 00222863 lea eax, [eax+ebp*1+0x34]
    c.ecx = R32(c.eax);  // 00222867 mov ecx, [eax]
    W32(0x8DD188u, c.ecx);  // 00222869 mov [0x008DD188], ecx
    c.edx = R32(c.eax + 0x4u);  // 0022286F mov edx, [eax+0x04]
    W32(0x8DD18Cu, c.edx);  // 00222872 mov [0x008DD18C], edx
    c.eax = R32(c.eax + 0x8u);  // 00222878 mov eax, [eax+0x08]
    Push(c, 0x8DD194u);  // 0022287B push 0x8DD194
    W32(0x8DD190u, c.eax);  // 00222880 mov [0x008DD190], eax
    CallAt(c, 0x001E7911, 0x0022288A);  // 00222885 call 0x001E7911
    ua = R32(c.ebp + 0x4470u); ub = 0x1u;
    c.eax = R32(c.ebp + 0x44D0u);  // 00222891 mov eax, [ebp+0x44D0]
    if (ua == ub) {  // 00222897 jnz 0x0022289B
        c.eax = 0u;  // 00222899 xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022289B imul eax, eax, 0xFE8
    c.ecx = c.eax + c.ebp * 1 + 0x34u;  // 002228A1 lea ecx, [eax+ebp*1+0x34]
    c.eax = R32(0x8DCF18u);  // 002228A5 mov eax, [0x008DCF18]
    c.edx = c.eax + c.eax * 2;  // 002228AA lea edx, [eax+eax*2]
    c.eax = c.edx * 4 + 0x8DD19Cu;  // 002228AD lea eax, [edx*4+0x8DD19C]
    c.edx = R32(c.ecx);  // 002228B4 mov edx, [ecx]
    W32(c.eax, c.edx);  // 002228B6 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 002228B8 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 002228BB mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002228BE mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 002228C1 mov [eax+0x08], ecx
    c.eax = 0x82C51Cu;  // 002228C4 mov eax, 0x82C51C
    CallAt(c, 0x002B1EB0, 0x002228CE);  // 002228C9 call 0x002B1EB0
    c.edi = Pop(c);  // 002228CE pop edi
    c.esi = Pop(c);  // 002228CF pop esi
    c.ebp = Pop(c);  // 002228D0 pop ebp
    return Ret(c, 0x4);  // 002228D1 ret 0x04
}

// Live_SendVectorToSession (00222990): the three-float vector at the argument's +4 passed with the session's
// presence (+0x4430) to 0x2217D0; its byte result returned (ret 4)
void Live_SendVectorToSession(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00222990 mov edx, [esp+0x04]
    c.ecx = R32(0x95F6FCu);  // 00222994 mov ecx, [0x0095F6FC]
    c.eax = R32(c.ecx + 0x4430u);  // 0022299A mov eax, [ecx+0x4430]
    Push(c, c.esi);  // 002229A0 push esi
    Push(c, c.edi);  // 002229A1 push edi
    c.edx = c.edx + 0x4u;  // 002229A2 add edx, 0x04
    c.edi = R32(c.edx);  // 002229A5 mov edi, [edx]
    c.esp = c.esp - 0xCu;  // 002229A7 sub esp, 0x0C
    c.esi = c.esp;  // 002229AA mov esi, esp
    W32(c.esi, c.edi);  // 002229AC mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 002229AE mov edi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002229B1 mov edx, [edx+0x08]
    W32(c.esi + 0x4u, c.edi);  // 002229B4 mov [esi+0x04], edi
    W32(c.esi + 0x8u, c.edx);  // 002229B7 mov [esi+0x08], edx
    CallAt(c, 0x002217D0, 0x002229BF);  // 002229BA call 0x002217D0
    c.edi = Pop(c);  // 002229BF pop edi
    c.eax = (c.eax & 0xFF);  // 002229C0 movzx eax, al
    c.esi = Pop(c);  // 002229C3 pop esi
    return Ret(c, 0x4);  // 002229C4 ret 0x04
}

// Live_Callback_223130 (00223130): calls 0x2931C0 and returns 1 (ret 4)
void Live_Callback_223130(X86Context& c) {
    CallAt(c, 0x002931C0, 0x00223135);  // 00223130 call 0x002931C0
    c.eax = 0x1u;  // 00223135 mov eax, 0x01
    return Ret(c, 0x4);  // 0022313A ret 0x04
}

// CL_GetConfigStringText (0027AB20): (index in EAX; called from 0x0032fd80): cl.configstrings[index]'s text (+6),
// null outside 0-0x3ff or for an unset string.
void CL_GetConfigStringText(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_0027AB3A;  // 0027AB22 jl 0x0027AB3A
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_0027AB3A;  // 0027AB29 jnl 0x0027AB3A
    c.eax = R32(c.eax * 4 + 0x9606B8u);  // 0027AB2B mov eax, [eax*4+0x9606B8]
    if (c.eax == 0) goto loc_0027AB3A;  // 0027AB34 jz 0x0027AB3A
    c.eax = c.eax + 0x6u;  // 0027AB36 add eax, 0x06
    return Ret(c);  // 0027AB39 ret
loc_0027AB3A:
    c.eax = 0u;  // 0027AB3A xor eax, eax
    return Ret(c);  // 0027AB3C ret
}

// SCR_InitLoadingSpinner (002982D0): the four loading spinner images (0x1080-byte DDS copies from 0x8D5B38 on,
// aligned allocations) loaded as spinner_a..d into the 8 icon frames a a a b c d c b
void SCR_InitLoadingSpinner(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 002982D0 sub esp, 0x28
    Push(c, c.ebx);  // 002982D3 push ebx
    Push(c, c.ebp);  // 002982D4 push ebp
    Push(c, c.esi);  // 002982D5 push esi
    Push(c, c.edi);  // 002982D6 push edi
    Push(c, 0x30000u);  // 002982D7 push 0x30000
    Push(c, 0x80u);  // 002982DC push 0x80
    Push(c, 0x1080u);  // 002982E1 push 0x1080
    CallAt(c, 0x00093950, 0x002982EB);  // 002982E6 call 0x00093950
    Push(c, 0x30000u);  // 002982EB push 0x30000
    c.ebx = c.eax;  // 002982F0 mov ebx, eax
    Push(c, 0x80u);  // 002982F2 push 0x80
    c.ecx = 0x420u;  // 002982F7 mov ecx, 0x420
    c.esi = 0x8D5B38u;  // 002982FC mov esi, 0x8D5B38
    c.edi = c.ebx;  // 00298301 mov edi, ebx
    Push(c, 0x1080u);  // 00298303 push 0x1080
    x86_rep_movs(c, kernel::g_base, 4);  // 00298308 rep movsd
    CallAt(c, 0x00093950, 0x0029830F);  // 0029830A call 0x00093950
    Push(c, 0x30000u);  // 0029830F push 0x30000
    c.ebp = c.eax;  // 00298314 mov ebp, eax
    Push(c, 0x80u);  // 00298316 push 0x80
    c.ecx = 0x420u;  // 0029831B mov ecx, 0x420
    c.esi = 0x8D6BB8u;  // 00298320 mov esi, 0x8D6BB8
    c.edi = c.ebp;  // 00298325 mov edi, ebp
    Push(c, 0x1080u);  // 00298327 push 0x1080
    x86_rep_movs(c, kernel::g_base, 4);  // 0029832C rep movsd
    CallAt(c, 0x00093950, 0x00298333);  // 0029832E call 0x00093950
    Push(c, 0x30000u);  // 00298333 push 0x30000
    c.edi = c.eax;  // 00298338 mov edi, eax
    Push(c, 0x80u);  // 0029833A push 0x80
    c.ecx = 0x420u;  // 0029833F mov ecx, 0x420
    c.esi = 0x8D7C38u;  // 00298344 mov esi, 0x8D7C38
    Push(c, 0x1080u);  // 00298349 push 0x1080
    W32(c.esp + 0x40u, c.eax);  // 0029834E mov [esp+0x40], eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00298352 rep movsd
    CallAt(c, 0x00093950, 0x00298359);  // 00298354 call 0x00093950
    c.edi = c.eax;  // 00298359 mov edi, eax
    c.esp = c.esp + 0x30u;  // 0029835B add esp, 0x30
    c.ecx = 0x420u;  // 0029835E mov ecx, 0x420
    c.esi = 0x8D8CB8u;  // 00298363 mov esi, 0x8D8CB8
    x86_rep_movs(c, kernel::g_base, 4);  // 00298368 rep movsd
    Push(c, 0x8377A4u);  // 0029836A push 0x8377A4
    c.ecx = c.esp + 0x1Cu;  // 0029836F lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00298373 mov [esp+0x18], eax
    CallAt(c, 0x00011060, 0x0029837C);  // 00298377 call 0x00011060
    Push(c, 0x1080u);  // 0029837C push 0x1080
    Push(c, c.ebx);  // 00298381 push ebx
    c.eax = c.esp + 0x20u;  // 00298382 lea eax, [esp+0x20]
    Push(c, 0x0u);  // 00298386 push 0x00
    Push(c, c.eax);  // 00298388 push eax
    CallAt(c, 0x000635A0, 0x0029838E);  // 00298389 call 0x000635A0
    c.esp = c.esp + 0x10u;  // 0029838E add esp, 0x10
    Push(c, 0x837798u);  // 00298391 push 0x837798
    c.ecx = c.esp + 0x1Cu;  // 00298396 lea ecx, [esp+0x1C]
    W32(0x95F5E4u, c.eax);  // 0029839A mov [0x0095F5E4], eax
    W32(0x95F5E8u, c.eax);  // 0029839F mov [0x0095F5E8], eax
    W32(0x95F5ECu, c.eax);  // 002983A4 mov [0x0095F5EC], eax
    CallAt(c, 0x00011060, 0x002983AE);  // 002983A9 call 0x00011060
    Push(c, 0x1080u);  // 002983AE push 0x1080
    Push(c, c.ebp);  // 002983B3 push ebp
    c.ecx = c.esp + 0x20u;  // 002983B4 lea ecx, [esp+0x20]
    Push(c, 0x0u);  // 002983B8 push 0x00
    Push(c, c.ecx);  // 002983BA push ecx
    CallAt(c, 0x000635A0, 0x002983C0);  // 002983BB call 0x000635A0
    c.esp = c.esp + 0x10u;  // 002983C0 add esp, 0x10
    Push(c, 0x83778Cu);  // 002983C3 push 0x83778C
    c.ecx = c.esp + 0x1Cu;  // 002983C8 lea ecx, [esp+0x1C]
    W32(0x95F5F0u, c.eax);  // 002983CC mov [0x0095F5F0], eax
    CallAt(c, 0x00011060, 0x002983D6);  // 002983D1 call 0x00011060
    c.edx = R32(c.esp + 0x10u);  // 002983D6 mov edx, [esp+0x10]
    Push(c, 0x1080u);  // 002983DA push 0x1080
    Push(c, c.edx);  // 002983DF push edx
    c.eax = c.esp + 0x20u;  // 002983E0 lea eax, [esp+0x20]
    Push(c, 0x0u);  // 002983E4 push 0x00
    Push(c, c.eax);  // 002983E6 push eax
    CallAt(c, 0x000635A0, 0x002983EC);  // 002983E7 call 0x000635A0
    c.esp = c.esp + 0x10u;  // 002983EC add esp, 0x10
    Push(c, 0x837780u);  // 002983EF push 0x837780
    c.ecx = c.esp + 0x1Cu;  // 002983F4 lea ecx, [esp+0x1C]
    W32(0x95F5F4u, c.eax);  // 002983F8 mov [0x0095F5F4], eax
    CallAt(c, 0x00011060, 0x00298402);  // 002983FD call 0x00011060
    Push(c, 0x1080u);  // 00298402 push 0x1080
    c.ecx = R32(c.esp + 0x18u);  // 00298407 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0029840B push ecx
    c.edx = c.esp + 0x20u;  // 0029840C lea edx, [esp+0x20]
    Push(c, 0x0u);  // 00298410 push 0x00
    Push(c, c.edx);  // 00298412 push edx
    CallAt(c, 0x000635A0, 0x00298418);  // 00298413 call 0x000635A0
    c.ecx = R32(0x95F5F0u);  // 00298418 mov ecx, [0x0095F5F0]
    c.esp = c.esp + 0x10u;  // 0029841E add esp, 0x10
    c.edi = Pop(c);  // 00298421 pop edi
    c.esi = Pop(c);  // 00298422 pop esi
    W32(0x95F5F8u, c.eax);  // 00298423 mov [0x0095F5F8], eax
    c.eax = R32(0x95F5F4u);  // 00298428 mov eax, [0x0095F5F4]
    c.ebp = Pop(c);  // 0029842D pop ebp
    W32(0x95F5FCu, c.eax);  // 0029842E mov [0x0095F5FC], eax
    W32(0x95F600u, c.ecx);  // 00298433 mov [0x0095F600], ecx
    c.ebx = Pop(c);  // 00298439 pop ebx
    c.esp = c.esp + 0x28u;  // 0029843A add esp, 0x28
    return Ret(c);  // 0029843D ret
}

// CL_GetTable928368 (002ACB70): the word at 0x928368 + eax*4 (in: EAX)
void CL_GetTable928368(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x928368u);  // 002ACB70 mov eax, [eax*4+0x928368]
    return Ret(c);  // 002ACB77 ret
}

// CL_GetTable935128 (002ACB80): the word at 0x935128 + eax*4 (in: EAX)
void CL_GetTable935128(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935128u);  // 002ACB80 mov eax, [eax*4+0x935128]
    return Ret(c);  // 002ACB87 ret
}

// CL_GetTable935338 (002ACBA0): the word at 0x935338 + eax*4 (in: EAX)
void CL_GetTable935338(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x935338u);  // 002ACBA0 mov eax, [eax*4+0x935338]
    return Ret(c);  // 002ACBA7 ret
}

// CL_GetGlobal929B14 (002ACBB0): the word at 0x929B14
void CL_GetGlobal929B14(X86Context& c) {
    c.eax = R32(0x929B14u);  // 002ACBB0 mov eax, [0x00929B14]
    return Ret(c);  // 002ACBB5 ret
}

// CL_GetGlobal92F5EC (002ACBD0): the word at 0x92F5EC
void CL_GetGlobal92F5EC(X86Context& c) {
    c.eax = R32(0x92F5ECu);  // 002ACBD0 mov eax, [0x0092F5EC]
    return Ret(c);  // 002ACBD5 ret
}

// CL_GetGlobal95F4D4 (002ACBE0): the word at 0x95F4D4
void CL_GetGlobal95F4D4(X86Context& c) {
    c.eax = R32(0x95F4D4u);  // 002ACBE0 mov eax, [0x0095F4D4]
    return Ret(c);  // 002ACBE5 ret
}

// CL_GetFirstWord_2ACBF0 (002ACBF0): the word at eax (in: EAX)
void CL_GetFirstWord_2ACBF0(X86Context& c) {
    c.eax = R32(c.eax);  // 002ACBF0 mov eax, [eax]
    return Ret(c);  // 002ACBF2 ret
}

// CL_GetTable8D237C (002AD420): the word at 0x8D237C + eax*4 (in: EAX)
void CL_GetTable8D237C(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D237Cu);  // 002AD420 mov eax, [eax*4+0x8D237C]
    return Ret(c);  // 002AD427 ret
}

// CL_ParseSnapshot (002CCE80)
// CL_ParseSnapshot: a snapshot read from the message (eax) into a zeroed 0x550-byte frame: valid (+0) 1, the delta
// byte (+4, 0xff past the end), the message's long (+8, MSG_ReadLong), the command number 0x9315fc (+0xc), the player
// state copied from the client's (0x95f534 +4, its +0x23c; 0x520 bytes at +0x20) and the server time 0x931600
// (+0x548); it becomes the current snapshot (0x960160) and its copy (0x9622d0). eax the command number less the
// previous snapshot's plus one
void CL_ParseSnapshot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CCE80 push ebp
    c.ebp = c.esp;  // 002CCE81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CCE83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x558u;  // 002CCE86 sub esp, 0x558
    Push(c, c.esi);  // 002CCE8C push esi
    c.esi = c.eax;  // 002CCE8D mov esi, eax
    Push(c, c.edi);  // 002CCE8F push edi
    c.eax = 0u;  // 002CCE90 xor eax, eax
    c.ecx = 0x154u;  // 002CCE92 mov ecx, 0x154
    c.edi = c.esp + 0x10u;  // 002CCE97 lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 002CCE9B rep stosd
    c.eax = R32(0x931600u);  // 002CCE9D mov eax, [0x00931600]
    W32(c.esp + 0x558u, c.eax);  // 002CCEA2 mov [esp+0x558], eax
    c.eax = c.esi;  // 002CCEA9 mov eax, esi
    CallAt(c, 0x002AA5B0, 0x002CCEB0);  // 002CCEAB call 0x002AA5B0
    c.ecx = R32(0x9315FCu);  // 002CCEB0 mov ecx, [0x009315FC]
    c.edx = R32(c.esi + 0x4u);  // 002CCEB6 mov edx, [esi+0x04]
    W32(c.esp + 0x18u, c.eax);  // 002CCEB9 mov [esp+0x18], eax
    c.eax = R32(c.esi + 0x10u);  // 002CCEBD mov eax, [esi+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002CCEC0 mov [esp+0x1C], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edx * 1)));  // 002CCEC4 mov cl, byte ptr [eax+edx*1]
    c.edx = R32(c.esi + 0xCu);  // 002CCEC7 mov edx, [esi+0x0C]
    c.eax = c.eax + 1u;  // 002CCECA inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esi + 0x10u, c.eax);  // 002CCECD mov [esi+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002CCED0 jle 0x002CCED5
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002CCED2 or cl, 0xFF
    }
    c.eax = (c.ecx & 0xFF);  // 002CCED5 movzx eax, cl
    c.ecx = R32(0x95F534u);  // 002CCED8 mov ecx, [0x0095F534]
    W32(c.esp + 0x14u, c.eax);  // 002CCEDE mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0x4u);  // 002CCEE2 mov eax, [ecx+0x04]
    c.esi = R32(c.eax + 0x23Cu);  // 002CCEE5 mov esi, [eax+0x23C]
    W32(c.esp + 0x10u, 0x1u);  // 002CCEEB mov dword ptr [esp+0x10], 0x01
    c.ecx = 0x148u;  // 002CCEF3 mov ecx, 0x148
    c.edi = c.esp + 0x30u;  // 002CCEF8 lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 002CCEFC rep movsd
    c.ecx = R32(0x96016Cu);  // 002CCEFE mov ecx, [0x0096016C]
    c.eax = R32(c.esp + 0x1Cu);  // 002CCF04 mov eax, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 002CCF08 inc ecx
    c.eax = c.eax - c.ecx;  // 002CCF09 sub eax, ecx
    c.ecx = 0x154u;  // 002CCF0B mov ecx, 0x154
    c.esi = c.esp + 0x10u;  // 002CCF10 lea esi, [esp+0x10]
    c.edi = 0x960160u;  // 002CCF14 mov edi, 0x960160
    x86_rep_movs(c, kernel::g_base, 4);  // 002CCF19 rep movsd
    c.ecx = 0x154u;  // 002CCF1B mov ecx, 0x154
    c.esi = c.esp + 0x10u;  // 002CCF20 lea esi, [esp+0x10]
    c.edi = 0x9622D0u;  // 002CCF24 mov edi, 0x9622D0
    x86_rep_movs(c, kernel::g_base, 4);  // 002CCF29 rep movsd
    c.edi = Pop(c);  // 002CCF2B pop edi
    c.esi = Pop(c);  // 002CCF2C pop esi
    c.esp = c.ebp;  // 002CCF2D mov esp, ebp
    c.ebp = Pop(c);  // 002CCF2F pop ebp
    return Ret(c);  // 002CCF30 ret
}

// CL_ActivateMoveUpDown_f (002CD4D0): /0x002bb8c0 +/-activatemoveup, 0x002bb890/0x002bb870 +/-activatemelee,
// 0x002bb840/0x002bb820 +/-activatereload, 0x002abe70/0x002abe60 +/-analogsticklean).
void CL_ActivateMoveUpDown_f(X86Context& c) {
    c.eax = R32(0x9605FCu);  // 002CD4D0 mov eax, [0x009605FC]
    if (c.eax != 0) goto loc_002CD4EA;  // 002CD4D7 jnz 0x002CD4EA
    if ((R32(0x960240u) & 0x106000u) != 0) goto loc_002CD4EA;  // 002CD4E3 jnz 0x002CD4EA
    return Jump(c, 0x002C7DE0);  // 002CD4E5 jmp 0x002C7DE0
loc_002CD4EA:
    Push(c, c.esi);  // 002CD4EA push esi
    c.esi = 0x9340B0u;  // 002CD4EB mov esi, 0x9340B0
    CallAt(c, 0x002ABFE0, 0x002CD4F5);  // 002CD4F0 call 0x002ABFE0
    c.esi = Pop(c);  // 002CD4F5 pop esi
    return Ret(c);  // 002CD4F6 ret
}

// IN_GrenadeAttackUp (002CD500): "-grenadeattack": its key up; with cvar 0x00927de8 also key 0x00934020 up, else
// with 0x0093efe8 cl_altFireButtonDown 0.
void IN_GrenadeAttackUp(X86Context& c) {
    Push(c, c.esi);  // 002CD500 push esi
    c.esi = 0x934038u;  // 002CD501 mov esi, 0x934038
    CallAt(c, 0x002ABF50, 0x002CD50B);  // 002CD506 call 0x002ABF50
    c.eax = R32(0x927DE8u);  // 002CD50B mov eax, [0x00927DE8]
    c.ecx = R32(c.eax + 0x20u);  // 002CD510 mov ecx, [eax+0x20]
    if (c.ecx != 0) {  // 002CD515 jz 0x002CD523
        c.esi = 0x934020u;  // 002CD517 mov esi, 0x934020
        CallAt(c, 0x002ABF50, 0x002CD521);  // 002CD51C call 0x002ABF50
        c.esi = Pop(c);  // 002CD521 pop esi
        return Ret(c);  // 002CD522 ret
    }
    c.ecx = R32(0x93EFE8u);  // 002CD523 mov ecx, [0x0093EFE8]
    c.eax = R32(c.ecx + 0x20u);  // 002CD529 mov eax, [ecx+0x20]
    if (c.eax != 0) {  // 002CD52E jz 0x002CD53F
        Push(c, 0x0u);  // 002CD530 push 0x00
        Push(c, 0x835190u);  // 002CD532 push 0x835190
        CallAt(c, 0x0029FDD0, 0x002CD53C);  // 002CD537 call 0x0029FDD0
        c.esp = c.esp + 0x8u;  // 002CD53C add esp, 0x08
    }
    c.esi = Pop(c);  // 002CD53F pop esi
    return Ret(c);  // 002CD540 ret
}

// CL_ConfigstringModified (002CD690)
// CL_ConfigstringModified: the "cs" command: configstring argv(1) (an error unless 0..1023) set to argv(2) when it
// differs (0x11DD20); the system info read again when it was configstring 1. eax as the game leaves it: 0 when
// unchanged, else the setter's
void CL_ConfigstringModified(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    goto loc_002CD690;
loc_002CCE00:
    c.eax = R32(0x9606BCu);  // 002CCE00 mov eax, [0x009606BC]
    ua = c.eax;
    Push(c, c.esi);  // 002CCE07 push esi
    Push(c, c.edi);  // 002CCE08 push edi
    if (ua != 0) {  // 002CCE09 jz 0x002CCE10
        c.esi = c.eax + 0x6u;  // 002CCE0B lea esi, [eax+0x06]
        goto loc_002CCE12;  // 002CCE0E jmp 0x002CCE12
    }
    c.esi = 0u;  // 002CCE10 xor esi, esi
loc_002CCE12:
    c.edi = 0x8340DCu;  // 002CCE12 mov edi, 0x8340DC
    c.ecx = c.esi;  // 002CCE17 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE1E);  // 002CCE19 call 0x002B8F50
    Push(c, c.eax);  // 002CCE1E push eax
    CallAt(c, 0x001EEB81, 0x002CCE24);  // 002CCE1F call 0x001EEB81
    c.edi = 0x8340D0u;  // 002CCE24 mov edi, 0x8340D0
    c.ecx = c.esi;  // 002CCE29 mov ecx, esi
    W32(0x9617A4u, c.eax);  // 002CCE2B mov [0x009617A4], eax
    CallAt(c, 0x002B8F50, 0x002CCE35);  // 002CCE30 call 0x002B8F50
    Push(c, c.eax);  // 002CCE35 push eax
    CallAt(c, 0x001EEB81, 0x002CCE3B);  // 002CCE36 call 0x001EEB81
    c.esp = c.esp + 0x8u;  // 002CCE3B add esp, 0x08
    if (c.eax == 0) {  // 002CCE40 jnz 0x002CCE47
        CallAt(c, 0x0029FD60, 0x002CCE47);  // 002CCE42 call 0x0029FD60
    }
    c.edi = 0x8340C8u;  // 002CCE47 mov edi, 0x8340C8
    c.ecx = c.esi;  // 002CCE4C mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE53);  // 002CCE4E call 0x002B8F50
    c.edi = 0x8340BCu;  // 002CCE53 mov edi, 0x8340BC
    c.ecx = c.esi;  // 002CCE58 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE5F);  // 002CCE5A call 0x002B8F50
    c.edi = 0x8340A8u;  // 002CCE5F mov edi, 0x8340A8
    c.ecx = c.esi;  // 002CCE64 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE6B);  // 002CCE66 call 0x002B8F50
    c.edi = 0x834090u;  // 002CCE6B mov edi, 0x834090
    c.ecx = c.esi;  // 002CCE70 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE77);  // 002CCE72 call 0x002B8F50
    c.edi = Pop(c);  // 002CCE77 pop edi
    c.esi = Pop(c);  // 002CCE78 pop esi
    return Ret(c);  // 002CCE79 ret
loc_002CD690:
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 002CD697 mov eax, 0x82DFEB
    if (ua > ub) {  // 002CD69C jbe 0x002CD6A3
        c.eax = R32(0x92DF94u);  // 002CD69E mov eax, [0x0092DF94]
    }
    Push(c, c.ebp);  // 002CD6A3 push ebp
    Push(c, c.edi);  // 002CD6A4 push edi
    Push(c, c.eax);  // 002CD6A5 push eax
    CallAt(c, 0x001EEB81, 0x002CD6AB);  // 002CD6A6 call 0x001EEB81
    c.edi = c.eax;  // 002CD6AB mov edi, eax
    c.esp = c.esp + 0x4u;  // 002CD6AD add esp, 0x04
    if (int32_t(c.edi) >= 0) {  // 002CD6B2 jl 0x002CD6BC
        if (int32_t(c.edi) < int32_t(0x400u)) goto loc_002CD6CB;  // 002CD6BA jl 0x002CD6CB
    }
    Push(c, 0x8352ECu);  // 002CD6BC push 0x8352EC
    Push(c, 0x1u);  // 002CD6C1 push 0x01
    CallAt(c, 0x002938F0, 0x002CD6C8);  // 002CD6C3 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002CD6C8 add esp, 0x08
loc_002CD6CB:
    ua = R32(0x934248u); ub = 0x2u;
    c.ecx = 0x82DFEBu;  // 002CD6D2 mov ecx, 0x82DFEB
    if (ua > ub) {  // 002CD6D7 jbe 0x002CD6DF
        c.ecx = R32(0x92DF98u);  // 002CD6D9 mov ecx, [0x0092DF98]
    }
    c.eax = R32(c.edi * 4 + 0x9606B8u);  // 002CD6DF mov eax, [edi*4+0x9606B8]
    ua = c.eax;
    c.ebp = c.edi * 4 + 0x9606B8u;  // 002CD6E8 lea ebp, [edi*4+0x9606B8]
    if (ua != 0) {  // 002CD6EF jz 0x002CD6F6
        c.eax = c.eax + 0x6u;  // 002CD6F1 add eax, 0x06
        goto loc_002CD6F8;  // 002CD6F4 jmp 0x002CD6F8
    }
    c.eax = 0u;  // 002CD6F6 xor eax, eax
loc_002CD6F8:
    Push(c, c.ebx);  // 002CD6F8 push ebx
    Push(c, c.esi);  // 002CD6F9 push esi
    c.esi = c.ecx;  // 002CD6FA mov esi, ecx
    // 002CD6FC lea esp, [esp] (filler)
loc_002CD700:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 002CD700 mov bl, byte ptr [eax]
    SetLow8(c.edx, (c.ebx & 0xFF));  // 002CD702 mov dl, bl
    fa = (c.ebx & 0xFF); fb = uint32_t(R8(c.esi));  // 002CD704 cmp bl, byte ptr [esi]
    if ((c.ebx & 0xFF) != uint32_t(R8(c.esi))) goto loc_002CD724;  // 002CD706 jnz 0x002CD724
    if ((c.edx & 0xFF) != 0) {  // 002CD70A jz 0x002CD720
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 002CD70C mov bl, byte ptr [eax+0x01]
        SetLow8(c.edx, (c.ebx & 0xFF));  // 002CD70F mov dl, bl
        fa = (c.ebx & 0xFF); fb = uint32_t(R8(c.esi + 0x1u));  // 002CD711 cmp bl, byte ptr [esi+0x01]
        if ((c.ebx & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_002CD724;  // 002CD714 jnz 0x002CD724
        c.eax = c.eax + 0x2u;  // 002CD716 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 002CD719 add esi, 0x02
        if ((c.edx & 0xFF) != 0) goto loc_002CD700;  // 002CD71E jnz 0x002CD700
    }
    c.eax = 0u;  // 002CD720 xor eax, eax
    goto loc_002CD729;  // 002CD722 jmp 0x002CD729
loc_002CD724:
    c.eax = fa < fb ? 0xFFFFFFFFu : 0u;  // 002CD724 sbb eax, eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 1u;  // 002CD726 sbb eax, 0xFFFFFFFF
loc_002CD729:
    ua = c.eax;
    c.esi = Pop(c);  // 002CD72B pop esi
    c.ebx = Pop(c);  // 002CD72C pop ebx
    if (ua == 0) goto loc_002CD743;  // 002CD72D jz 0x002CD743
    Push(c, c.ecx);  // 002CD72F push ecx
    c.ecx = c.ebp;  // 002CD730 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x002CD737);  // 002CD732 call 0x0011DD20
    if (c.edi != 0x1u) goto loc_002CD743;  // 002CD73A jnz 0x002CD743
    c.edi = Pop(c);  // 002CD73C pop edi
    c.ebp = Pop(c);  // 002CD73D pop ebp
    goto loc_002CCE00;  // 002CD73E jmp 0x002CCE00
loc_002CD743:
    c.edi = Pop(c);  // 002CD743 pop edi
    c.ebp = Pop(c);  // 002CD744 pop ebp
    return Ret(c);  // 002CD745 ret
}

// CL_InitRef (002F10D0): Q3's CL_InitRef: the renderer's import table (0x22 words of client functions) passed to
// GetRefAPI (0x247980, version 14); an error when that fails, the 0x28 words of exports kept at 0x9284E8, and
// cl_paused set to 0x82E098
void CL_InitRef(X86Context& c) {
    c.esp = c.esp - 0x88u;  // 002F10D0 sub esp, 0x88
    Push(c, c.esi);  // 002F10D6 push esi
    Push(c, c.edi);  // 002F10D7 push edi
    c.edi = 0u;  // 002F10D8 xor edi, edi
    c.eax = c.esp + 0x8u;  // 002F10DA lea eax, [esp+0x08]
    c.edx = 0xEu;  // 002F10DE mov edx, 0x0E
    W32(c.esp + 0x34u, 0x2BA5C0u);  // 002F10E3 mov dword ptr [esp+0x34], 0x2BA5C0
    W32(c.esp + 0x38u, 0x2B1DC0u);  // 002F10EB mov dword ptr [esp+0x38], 0x2B1DC0
    W32(c.esp + 0x3Cu, 0x2AAAC0u);  // 002F10F3 mov dword ptr [esp+0x3C], 0x2AAAC0
    W32(c.esp + 0x40u, 0x2AAAA0u);  // 002F10FB mov dword ptr [esp+0x40], 0x2AAAA0
    W32(c.esp + 0x44u, 0x2C63A0u);  // 002F1103 mov dword ptr [esp+0x44], 0x2C63A0
    W32(c.esp + 0x8u, 0x2AB760u);  // 002F110B mov dword ptr [esp+0x08], 0x2AB760
    W32(c.esp + 0xCu, 0x2938F0u);  // 002F1113 mov dword ptr [esp+0x0C], 0x2938F0
    W32(c.esp + 0x10u, 0x2B3250u);  // 002F111B mov dword ptr [esp+0x10], 0x2B3250
    W32(c.esp + 0x14u, c.edi);  // 002F1123 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 002F1127 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 002F112B mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 002F112F mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 002F1133 mov [esp+0x24], edi
    W32(c.esp + 0x54u, 0x2A1FD0u);  // 002F1137 mov dword ptr [esp+0x54], 0x2A1FD0
    W32(c.esp + 0x58u, 0x297A30u);  // 002F113F mov dword ptr [esp+0x58], 0x297A30
    W32(c.esp + 0x60u, 0x2979F0u);  // 002F1147 mov dword ptr [esp+0x60], 0x2979F0
    W32(c.esp + 0x5Cu, 0x2A1FB0u);  // 002F114F mov dword ptr [esp+0x5C], 0x2A1FB0
    W32(c.esp + 0x68u, 0x29D4A0u);  // 002F1157 mov dword ptr [esp+0x68], 0x29D4A0
    W32(c.esp + 0x6Cu, 0x2A1B30u);  // 002F115F mov dword ptr [esp+0x6C], 0x2A1B30
    W32(c.esp + 0x70u, 0x297D70u);  // 002F1167 mov dword ptr [esp+0x70], 0x297D70
    W32(c.esp + 0x74u, 0x297AF0u);  // 002F116F mov dword ptr [esp+0x74], 0x297AF0
    W32(c.esp + 0x78u, 0x297A60u);  // 002F1177 mov dword ptr [esp+0x78], 0x297A60
    W32(c.esp + 0x7Cu, 0x2AAC90u);  // 002F117F mov dword ptr [esp+0x7C], 0x2AAC90
    W32(c.esp + 0x28u, 0x29C2D0u);  // 002F1187 mov dword ptr [esp+0x28], 0x29C2D0
    W32(c.esp + 0x2Cu, 0x299710u);  // 002F118F mov dword ptr [esp+0x2C], 0x299710
    W32(c.esp + 0x30u, 0x29E6E0u);  // 002F1197 mov dword ptr [esp+0x30], 0x29E6E0
    W32(c.esp + 0x48u, 0x29C4F0u);  // 002F119F mov dword ptr [esp+0x48], 0x29C4F0
    W32(c.esp + 0x4Cu, 0x29E700u);  // 002F11A7 mov dword ptr [esp+0x4C], 0x29E700
    W32(c.esp + 0x80u, 0x2AB710u);  // 002F11AF mov dword ptr [esp+0x80], 0x2AB710
    W32(c.esp + 0x84u, 0x27F8E0u);  // 002F11BA mov dword ptr [esp+0x84], 0x27F8E0
    W32(c.esp + 0x88u, 0x2AB470u);  // 002F11C5 mov dword ptr [esp+0x88], 0x2AB470
    W32(c.esp + 0x8Cu, 0x2BB7C0u);  // 002F11D0 mov dword ptr [esp+0x8C], 0x2BB7C0
    CallAt(c, 0x00247980, 0x002F11E0);  // 002F11DB call 0x00247980
    if (c.eax == c.edi) {  // 002F11E2 jnz 0x002F11F2
        Push(c, 0x834438u);  // 002F11E4 push 0x834438
        Push(c, c.edi);  // 002F11E9 push edi
        CallAt(c, 0x002938F0, 0x002F11EF);  // 002F11EA call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F11EF add esp, 0x08
    }
    Push(c, 0x1u);  // 002F11F2 push 0x01
    c.esi = c.eax;  // 002F11F4 mov esi, eax
    Push(c, 0x82E098u);  // 002F11F6 push 0x82E098
    c.ecx = 0x28u;  // 002F11FB mov ecx, 0x28
    c.edi = 0x9284E8u;  // 002F1200 mov edi, 0x9284E8
    Push(c, 0x82CA00u);  // 002F1205 push 0x82CA00
    x86_rep_movs(c, kernel::g_base, 4);  // 002F120A rep movsd
    CallAt(c, 0x0029C030, 0x002F1211);  // 002F120C call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F1211 add esp, 0x0C
    c.edi = Pop(c);  // 002F1214 pop edi
    c.esi = Pop(c);  // 002F1215 pop esi
    c.esp = c.esp + 0x88u;  // 002F1216 add esp, 0x88
    return Ret(c);  // 002F121C ret
}

// CL_DrawActiveFrame (002F1D70): CG_DrawActiveFrame with the argument, 0x9606B0 and 0x92BE94
void CL_DrawActiveFrame(X86Context& c) {
    c.eax = R32(0x92BE94u);  // 002F1D70 mov eax, [0x0092BE94]
    c.ecx = R32(0x9606B0u);  // 002F1D75 mov ecx, [0x009606B0]
    Push(c, c.eax);  // 002F1D7B push eax
    c.eax = R32(c.esp + 0x8u);  // 002F1D7C mov eax, [esp+0x08]
    Push(c, 0x0u);  // 002F1D80 push 0x00
    Push(c, 0x0u);  // 002F1D82 push 0x00
    CallAt(c, 0x0028B340, 0x002F1D89);  // 002F1D84 call 0x0028B340
    c.esp = c.esp + 0xCu;  // 002F1D89 add esp, 0x0C
    return Ret(c);  // 002F1D8C ret
}

// CL_MapLoading (002F2890): the map loading state set: cvars set, the client state cleared, the server name copied
// and the screen updated (the run-on part follows)
void CL_MapLoading(X86Context& c) {
    Push(c, c.ebx);  // 002F2890 push ebx
    Push(c, 0x1u);  // 002F2891 push 0x01
    Push(c, 0x82DFEBu);  // 002F2893 push 0x82DFEB
    c.ebx = 0u;  // 002F2898 xor ebx, ebx
    Push(c, 0x8344C8u);  // 002F289A push 0x8344C8
    W8(0x95F916u, uint8_t(0x1u));  // 002F289F mov byte ptr [0x0095F916], 0x01
    W32(0x92BDF4u, c.ebx);  // 002F28A6 mov [0x0092BDF4], ebx
    CallAt(c, 0x0029C030, 0x002F28B1);  // 002F28AC call 0x0029C030
    c.eax = R32(0x947704u);  // 002F28B1 mov eax, [0x00947704]
    c.esp = c.esp + 0xCu;  // 002F28B6 add esp, 0x0C
    if (c.eax == c.ebx) goto loc_002F28E1;  // 002F28BB jz 0x002F28E1
    if (R32(c.eax + 0x20u) == c.ebx) goto loc_002F28E1;  // 002F28C0 jz 0x002F28E1
    Push(c, 0x1u);  // 002F28C2 push 0x01
    Push(c, 0x82E058u);  // 002F28C4 push 0x82E058
    Push(c, 0x835238u);  // 002F28C9 push 0x835238
    CallAt(c, 0x0029C030, 0x002F28D3);  // 002F28CE call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F28D3 add esp, 0x0C
    CallAt(c, 0x002CD020, 0x002F28DB);  // 002F28D6 call 0x002CD020
    W32(0x92BDF0u, c.ebx);  // 002F28DB mov [0x0092BDF0], ebx
loc_002F28E1:
    Push(c, 0x7Fu);  // 002F28E1 push 0x7F
    Push(c, 0x8344BCu);  // 002F28E3 push 0x8344BC
    Push(c, 0x92BE00u);  // 002F28E8 push 0x92BE00
    CallAt(c, 0x001EED80, 0x002F28F2);  // 002F28ED call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002F28F2 add esp, 0x0C
    W8(0x92BE7Fu, uint8_t((c.ebx & 0xFF)));  // 002F28F5 mov byte ptr [0x0092BE7F], bl
    W32(0x92BDF0u, 0x1u);  // 002F28FB mov dword ptr [0x0092BDF0], 0x01
    CallAt(c, 0x002F1E60, 0x002F290A);  // 002F2905 call 0x002F1E60
    c.ebx = R32(0x95F4C4u);  // 002F290A mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x002F2915);  // 002F2910 call 0x002C8D60
    c.eax = R32(0x95F4C4u);  // 002F2915 mov eax, [0x0095F4C4]
    Push(c, c.eax);  // 002F291A push eax
    CallAt(c, 0x002C8C20, 0x002F2920);  // 002F291B call 0x002C8C20
    c.ebx = Pop(c);  // 002F2920 pop ebx
    return Ret(c);  // 002F2921 ret
}

// Console_Key (002F2930): Q3's Console_Key, cut down: ctrl-L (L with a modifier, 0x934750) adds "clear" to the
// command buffer; enter (0x0D, 0xBF) adds the edit line as a command (a backslash put in front unless the client is
// in state 2, a leading slash or backslash dropped), clears the field and updates the screen when disconnected
// (0x2F1E60); tab, 0xA3, 0xA4, 0xCD and 0xCE do nothing, nor 0xA5 and 0xA6 with a modifier; other keys go to the
// edit field (0x2C78D0) (in: EAX)
void Console_Key(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x100u;  // 002F2930 sub esp, 0x100
    if (c.eax == 0x6Cu) {  // 002F2939 jnz 0x002F2955
        if ((uint32_t(R8(0x934750u)) & 0x3u) == 0) goto loc_002F29B1;  // 002F2942 jz 0x002F29B1
        c.eax = 0x83457Cu;  // 002F2944 mov eax, 0x83457C
        CallAt(c, 0x002AABB0, 0x002F294E);  // 002F2949 call 0x002AABB0
        c.esp = c.esp + 0x100u;  // 002F294E add esp, 0x100
        return Ret(c);  // 002F2954 ret
    }
    if (c.eax == 0xDu) goto loc_002F29C6;  // 002F2958 jz 0x002F29C6
    if (c.eax == 0xBFu) goto loc_002F29C6;  // 002F295F jz 0x002F29C6
    if (c.eax == 0x9u) goto loc_002F2AC6;  // 002F2964 jz 0x002F2AC6
    if (c.eax == 0xA4u) goto loc_002F2AC6;  // 002F296F jz 0x002F2AC6
    if (c.eax == 0xA3u) goto loc_002F2AC6;  // 002F297A jz 0x002F2AC6
    if (c.eax == 0xCEu) goto loc_002F2AC6;  // 002F2985 jz 0x002F2AC6
    if (c.eax == 0xCDu) goto loc_002F2AC6;  // 002F2990 jz 0x002F2AC6
    if (c.eax != 0xA5u) {  // 002F299B jz 0x002F29A4
        if (c.eax != 0xA6u) goto loc_002F29B1;  // 002F29A2 jnz 0x002F29B1
    }
    if ((uint32_t(R8(0x934750u)) & 0x3u) != 0) goto loc_002F2AC6;  // 002F29AB jnz 0x002F2AC6
loc_002F29B1:
    Push(c, c.eax);  // 002F29B1 push eax
    c.eax = 0x92E830u;  // 002F29B2 mov eax, 0x92E830
    CallAt(c, 0x002C78D0, 0x002F29BC);  // 002F29B7 call 0x002C78D0
    c.esp = c.esp + 0x4u;  // 002F29BC add esp, 0x04
    c.esp = c.esp + 0x100u;  // 002F29BF add esp, 0x100
    return Ret(c);  // 002F29C5 ret
loc_002F29C6:
    c.eax = R32(0x92BDF0u);  // 002F29C6 mov eax, [0x0092BDF0]
    Push(c, c.esi);  // 002F29CB push esi
    ua = c.eax; ub = 0x2u;
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));  // 002F29CF mov al, byte ptr [0x0092E84C]
    Push(c, c.edi);  // 002F29D4 push edi
    c.esi = 0x100u;  // 002F29D5 mov esi, 0x100
    if (ua == ub) goto loc_002F2A2B;  // 002F29DA jz 0x002F2A2B
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;  // 002F29DE jz 0x002F2A7A
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A2B;  // 002F29E6 jz 0x002F2A2B
    Push(c, 0xFFu);  // 002F29E8 push 0xFF
    c.eax = c.esp + 0xCu;  // 002F29ED lea eax, [esp+0x0C]
    Push(c, 0x92E84Cu);  // 002F29F1 push 0x92E84C
    Push(c, c.eax);  // 002F29F6 push eax
    CallAt(c, 0x001EED80, 0x002F29FC);  // 002F29F7 call 0x001EED80
    c.ecx = c.esp + 0x14u;  // 002F29FC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002F2A00 push ecx
    Push(c, 0x834578u);  // 002F2A01 push 0x834578
    c.edi = 0x92E84Cu;  // 002F2A06 mov edi, 0x92E84C
    W8(c.esp + 0x11Bu, uint8_t(0x0u));  // 002F2A0B mov byte ptr [esp+0x11B], 0x00
    CallAt(c, 0x002A9460, 0x002F2A18);  // 002F2A13 call 0x002A9460
    c.eax = R32(0x92E830u);  // 002F2A18 mov eax, [0x0092E830]
    c.esp = c.esp + 0x14u;  // 002F2A1D add esp, 0x14
    c.eax = c.eax + 1u;  // 002F2A20 inc eax
    W32(0x92E830u, c.eax);  // 002F2A21 mov [0x0092E830], eax
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));  // 002F2A26 mov al, byte ptr [0x0092E84C]
loc_002F2A2B:
    if ((c.eax & 0xFF) == 0x5Cu) goto loc_002F2A7A;  // 002F2A2D jz 0x002F2A7A
    if ((c.eax & 0xFF) == 0x2Fu) goto loc_002F2A7A;  // 002F2A31 jz 0x002F2A7A
    Push(c, 0x4u);  // 002F2A33 push 0x04
    Push(c, 0x82AC38u);  // 002F2A35 push 0x82AC38
    Push(c, 0x92E84Cu);  // 002F2A3A push 0x92E84C
    CallAt(c, 0x001F1486, 0x002F2A44);  // 002F2A3F call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F2A44 add esp, 0x0C
    if (c.eax == 0) goto loc_002F2A6A;  // 002F2A49 jz 0x002F2A6A
    Push(c, 0x4u);  // 002F2A4B push 0x04
    Push(c, 0x834570u);  // 002F2A4D push 0x834570
    Push(c, 0x92E84Cu);  // 002F2A52 push 0x92E84C
    CallAt(c, 0x001F1486, 0x002F2A5C);  // 002F2A57 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F2A5C add esp, 0x0C
    if (c.eax == 0) goto loc_002F2A6A;  // 002F2A61 jz 0x002F2A6A
    c.eax = 0x92E84Cu;  // 002F2A63 mov eax, 0x92E84C
    goto loc_002F2A7F;  // 002F2A68 jmp 0x002F2A7F
loc_002F2A6A:
    SetLow8(c.eax, uint32_t(R8(0x92E84Cu)));  // 002F2A6A mov al, byte ptr [0x0092E84C]
    if ((c.eax & 0xFF) == 0) goto loc_002F2AC4;  // 002F2A71 jz 0x002F2AC4
    c.eax = 0x92E84Cu;  // 002F2A73 mov eax, 0x92E84C
    goto loc_002F2A7F;  // 002F2A78 jmp 0x002F2A7F
loc_002F2A7A:
    c.eax = 0x92E84Du;  // 002F2A7A mov eax, 0x92E84D
loc_002F2A7F:
    CallAt(c, 0x002AABB0, 0x002F2A84);  // 002F2A7F call 0x002AABB0
    c.eax = 0x82D288u;  // 002F2A84 mov eax, 0x82D288
    CallAt(c, 0x002AABB0, 0x002F2A8E);  // 002F2A89 call 0x002AABB0
    c.eax = 0u;  // 002F2A8E xor eax, eax
    c.ecx = 0x40u;  // 002F2A90 mov ecx, 0x40
    c.edi = 0x92E84Cu;  // 002F2A95 mov edi, 0x92E84C
    x86_rep_stos(c, kernel::g_base, 4);  // 002F2A9A rep stosd
    W32(0x92E830u, c.eax);  // 002F2A9C mov [0x0092E830], eax
    W32(0x92E834u, c.eax);  // 002F2AA1 mov [0x0092E834], eax
    c.eax = R32(0x92BDF0u);  // 002F2AA6 mov eax, [0x0092BDF0]
    ua = c.eax;
    W32(0x92E838u, c.esi);  // 002F2AAD mov [0x0092E838], esi
    W32(0x92E848u, 0x1u);  // 002F2AB3 mov dword ptr [0x0092E848], 0x01
    if (ua != 0) goto loc_002F2AC4;  // 002F2ABD jnz 0x002F2AC4
    CallAt(c, 0x002F1E60, 0x002F2AC4);  // 002F2ABF call 0x002F1E60
loc_002F2AC4:
    c.edi = Pop(c);  // 002F2AC4 pop edi
    c.esi = Pop(c);  // 002F2AC5 pop esi
loc_002F2AC6:
    c.esp = c.esp + 0x100u;  // 002F2AC6 add esp, 0x100
    return Ret(c);  // 002F2ACC ret
}

// CL_FinishLoading (002F2AD0): the hunk users started (CL_StartHunkUsers), the cvar 0x835238 set to 0x82E098, the
// screen updated (SCR_UpdateScreen) and the cvar 0x82CA00 set
void CL_FinishLoading(X86Context& c) {
    CallAt(c, 0x002F0A50, 0x002F2AD5);  // 002F2AD0 call 0x002F0A50
    Push(c, 0x1u);  // 002F2AD5 push 0x01
    Push(c, 0x82E098u);  // 002F2AD7 push 0x82E098
    Push(c, 0x835238u);  // 002F2ADC push 0x835238
    CallAt(c, 0x0029C030, 0x002F2AE6);  // 002F2AE1 call 0x0029C030
    CallAt(c, 0x002F1E60, 0x002F2AEB);  // 002F2AE6 call 0x002F1E60
    Push(c, 0x1u);  // 002F2AEB push 0x01
    Push(c, 0x82E058u);  // 002F2AED push 0x82E058
    Push(c, 0x82CA00u);  // 002F2AF2 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002F2AFC);  // 002F2AF7 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002F2AFC add esp, 0x18
    return Ret(c);  // 002F2AFF ret
}

// CL_UpdateLoadingProgress (002F2B00): (progress 0..1 on the stack): the pak load-progress callback (+0x35c of
// 0x0095f638) SV_SpawnServer installs - S_UpdateChannels on the sound system 0x0095f4c4, then the loading screen's
// SetProgress (0x0033ac80).
void CL_UpdateLoadingProgress(X86Context& c) {
    c.eax = R32(0x95F4C4u);  // 002F2B00 mov eax, [0x0095F4C4]
    Push(c, c.eax);  // 002F2B05 push eax
    CallAt(c, 0x002C8C20, 0x002F2B0B);  // 002F2B06 call 0x002C8C20
    c.ecx = R32(c.esp + 0x4u);  // 002F2B0B mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 002F2B0F push ecx
    CallAt(c, 0x0033AC80, 0x002F2B15);  // 002F2B10 call 0x0033AC80
    return Ret(c);  // 002F2B15 ret
}

// CL_ConnectFromInfo (002F2CE0): a server info record (esi): its name copied (0x1EED80), the record cleared
// (Com_Memset), 0x95F514 cleared and the connect started (0x2F2B80) (in: ESI)
void CL_ConnectFromInfo(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002F2CE0 sub esp, 0x80
    Push(c, c.edi);  // 002F2CE6 push edi
    c.edi = R32(c.esi);  // 002F2CE7 mov edi, [esi]
    Push(c, 0x7Fu);  // 002F2CE9 push 0x7F
    c.eax = c.esi + 0x4u;  // 002F2CEB lea eax, [esi+0x04]
    Push(c, c.eax);  // 002F2CEE push eax
    c.ecx = c.esp + 0xCu;  // 002F2CEF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F2CF3 push ecx
    CallAt(c, 0x001EED80, 0x002F2CF9);  // 002F2CF4 call 0x001EED80
    Push(c, 0x8Cu);  // 002F2CF9 push 0x8C
    Push(c, 0x0u);  // 002F2CFE push 0x00
    Push(c, c.esi);  // 002F2D00 push esi
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002F2D01 mov byte ptr [esp+0x9B], 0x00
    CallAt(c, 0x002971A0, 0x002F2D0E);  // 002F2D09 call 0x002971A0
    c.edx = c.esp + 0x1Cu;  // 002F2D0E lea edx, [esp+0x1C]
    Push(c, c.edi);  // 002F2D12 push edi
    Push(c, c.edx);  // 002F2D13 push edx
    W32(0x95F514u, 0x0u);  // 002F2D14 mov dword ptr [0x0095F514], 0x00
    CallAt(c, 0x002F2B80, 0x002F2D23);  // 002F2D1E call 0x002F2B80
    c.esp = c.esp + 0x20u;  // 002F2D23 add esp, 0x20
    c.edi = Pop(c);  // 002F2D26 pop edi
    c.esp = c.esp + 0x80u;  // 002F2D27 add esp, 0x80
    return Ret(c);  // 002F2D2D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00220FC0) { decomp::exact::Live_ReturnFalse_220FC0(ctx); }
DECOMP_FUNC(00221010) { decomp::exact::Live_CopyNetAddress(ctx); }
DECOMP_FUNC(00221050) { decomp::exact::Rumble_Clear(ctx); }
DECOMP_FUNC(00221090) { decomp::exact::Live_StartPlayerQuery(ctx); }
DECOMP_FUNC(002210E0) { decomp::exact::Live_ReturnZero_2210E0(ctx); }
DECOMP_FUNC(002210F0) { decomp::exact::Live_ReturnZero_2210F0(ctx); }
DECOMP_FUNC(00221150) { decomp::exact::Pad_GetState(ctx); }
DECOMP_FUNC(00221170) { decomp::exact::Pad_EmptyUnused_221170(ctx); }
DECOMP_FUNC(00221180) { decomp::exact::Pad_EmptyUnused_221180(ctx); }
DECOMP_FUNC(002211A0) { decomp::exact::Live_EmptyUnused_2211A0(ctx); }
DECOMP_FUNC(002211B0) { decomp::exact::Live_ReturnZero_2211B0(ctx); }
DECOMP_FUNC(002211C0) { decomp::exact::Live_EmptyUnused_2211C0(ctx); }
DECOMP_FUNC(002211D0) { decomp::exact::Live_EmptyUnused_2211D0(ctx); }
DECOMP_FUNC(002211E0) { decomp::exact::Live_ReturnMinusOne(ctx); }
DECOMP_FUNC(002211F0) { decomp::exact::Live_EmptyUnused_2211F0(ctx); }
DECOMP_FUNC(00221200) { decomp::exact::Live_Stub_221200(ctx); }
DECOMP_FUNC(00221210) { decomp::exact::Live_EmptyUnused_221210(ctx); }
DECOMP_FUNC(00221220) { decomp::exact::Live_EmptyUnused_221220(ctx); }
DECOMP_FUNC(00221250) { decomp::exact::Live_ReturnZero_221250(ctx); }
DECOMP_FUNC(00221260) { decomp::exact::Live_GetDrivePrefix(ctx); }
DECOMP_FUNC(00221270) { decomp::exact::Live_GetEmptyString_221270(ctx); }
DECOMP_FUNC(00221280) { decomp::exact::Live_EmptyUnused_221280(ctx); }
DECOMP_FUNC(00221370) { decomp::exact::Live_ReleaseBuffer(ctx); }
DECOMP_FUNC(00221390) { decomp::exact::Live_SendVectorEvent(ctx); }
DECOMP_FUNC(002216E0) { decomp::exact::Live_ReadSessionInfo(ctx); }
DECOMP_FUNC(00221710) { decomp::exact::Live_UpdatePlayerState(ctx); }
DECOMP_FUNC(002218D0) { decomp::exact::Live_TogglePlayerFlags(ctx); }
DECOMP_FUNC(00221920) { decomp::exact::Live_SetPlayerStateFlag(ctx); }
DECOMP_FUNC(00221D50) { decomp::exact::Live_TogglePlayerReady(ctx); }
DECOMP_FUNC(00221E60) { decomp::exact::Live_SetPresence(ctx); }
DECOMP_FUNC(00222040) { decomp::exact::Live_GetPrivilegeBits(ctx); }
DECOMP_FUNC(00222080) { decomp::exact::Live_SendIfSignedIn(ctx); }
DECOMP_FUNC(002220B0) { decomp::exact::Live_SendArgIfSignedIn(ctx); }
DECOMP_FUNC(00222140) { decomp::exact::Live_EmptyUnused_222140(ctx); }
DECOMP_FUNC(00222190) { decomp::exact::Live_GetEmptyString_222190(ctx); }
DECOMP_FUNC(002221A0) { decomp::exact::Live_GetEmptyString_2221A0(ctx); }
DECOMP_FUNC(002226B0) { decomp::exact::Live_Call2931C0Ret1(ctx); }
DECOMP_FUNC(002226C0) { decomp::exact::Live_GoOnline(ctx); }
DECOMP_FUNC(002227C0) { decomp::exact::Live_ToggleReadyOnce(ctx); }
DECOMP_FUNC(00222820) { decomp::exact::Live_LaunchMultiplayer(ctx); }
DECOMP_FUNC(00222990) { decomp::exact::Live_SendVectorToSession(ctx); }
DECOMP_FUNC(00223130) { decomp::exact::Live_Callback_223130(ctx); }
DECOMP_FUNC(0027AB20) { decomp::exact::CL_GetConfigStringText(ctx); }
DECOMP_FUNC(002982D0) { decomp::exact::SCR_InitLoadingSpinner(ctx); }
DECOMP_FUNC(002ACB70) { decomp::exact::CL_GetTable928368(ctx); }
DECOMP_FUNC(002ACB80) { decomp::exact::CL_GetTable935128(ctx); }
DECOMP_FUNC(002ACBA0) { decomp::exact::CL_GetTable935338(ctx); }
DECOMP_FUNC(002ACBB0) { decomp::exact::CL_GetGlobal929B14(ctx); }
DECOMP_FUNC(002ACBD0) { decomp::exact::CL_GetGlobal92F5EC(ctx); }
DECOMP_FUNC(002ACBE0) { decomp::exact::CL_GetGlobal95F4D4(ctx); }
DECOMP_FUNC(002ACBF0) { decomp::exact::CL_GetFirstWord_2ACBF0(ctx); }
DECOMP_FUNC(002AD420) { decomp::exact::CL_GetTable8D237C(ctx); }
DECOMP_FUNC(002CCE80) { decomp::exact::CL_ParseSnapshot(ctx); }
DECOMP_FUNC(002CD4D0) { decomp::exact::CL_ActivateMoveUpDown_f(ctx); }
DECOMP_FUNC(002CD500) { decomp::exact::IN_GrenadeAttackUp(ctx); }
DECOMP_FUNC(002CD690) { decomp::exact::CL_ConfigstringModified(ctx); }
DECOMP_FUNC(002F10D0) { decomp::exact::CL_InitRef(ctx); }
DECOMP_FUNC(002F1D70) { decomp::exact::CL_DrawActiveFrame(ctx); }
DECOMP_FUNC(002F2890) { decomp::exact::CL_MapLoading(ctx); }
DECOMP_FUNC(002F2930) { decomp::exact::Console_Key(ctx); }
DECOMP_FUNC(002F2AD0) { decomp::exact::CL_FinishLoading(ctx); }
DECOMP_FUNC(002F2B00) { decomp::exact::CL_UpdateLoadingProgress(ctx); }
DECOMP_FUNC(002F2CE0) { decomp::exact::CL_ConnectFromInfo(ctx); }
