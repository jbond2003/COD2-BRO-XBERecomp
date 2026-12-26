// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// SV_IsClientReady (00298070): 0 when +0xC is set and either 0x940A04's +0x20 is set or +0x10 differs from
// 0x93F7FC's +0x20, else 1 (in: ECX)
void SV_IsClientReady(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0xCu);  // 00298070 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_0029809B;  // 00298075 jz 0x0029809B
    c.edx = R32(0x940A04u);  // 00298077 mov edx, [0x00940A04]
    Push(c, c.esi);  // 0029807D push esi
    c.esi = R32(c.edx + 0x20u);  // 0029807E mov esi, [edx+0x20]
    ua = c.esi;
    c.esi = Pop(c);  // 00298083 pop esi
    if (ua == 0) {  // 00298084 jnz 0x00298098
        if (c.eax == 0) goto loc_0029809B;  // 00298088 jz 0x0029809B
        c.eax = R32(c.ecx + 0x10u);  // 0029808A mov eax, [ecx+0x10]
        c.ecx = R32(0x93F7FCu);  // 0029808D mov ecx, [0x0093F7FC]
        if (c.eax == R32(c.ecx + 0x20u)) goto loc_0029809B;  // 00298096 jz 0x0029809B
    }
    c.eax = 0u;  // 00298098 xor eax, eax
    return Ret(c);  // 0029809A ret
loc_0029809B:
    c.eax = 0x1u;  // 0029809B mov eax, 0x01
    return Ret(c);  // 002980A0 ret
}

// SV_ClearAcknowledgedCommands (002A8610)
// SV_ClearAcknowledgedCommands: a client's reliable commands (texts +0xc, lengths +0x10, 0x40 of them) cleared
// back from the one before its sequence (+0x1c) until the sequence's own slot or an empty one: each text's bytes
// zeroed and its pointer and length set to 0. Nothing when the client has none (+4). eax as the game leaves it
void SV_ClearAcknowledgedCommands(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x4u);  // 002A8610 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_002A8677;  // 002A8615 jz 0x002A8677
    c.eax = R32(c.esi + 0x1Cu);  // 002A8617 mov eax, [esi+0x1C]
    Push(c, c.ebx);  // 002A861A push ebx
    c.edx = c.eax - 0x1u;  // 002A861B lea edx, [eax-0x01]
    c.ebx = c.eax;  // 002A861E mov ebx, eax
    c.eax = R32(c.esi + 0xCu);  // 002A8620 mov eax, [esi+0x0C]
    c.edx = c.edx & 0x3Fu;  // 002A8623 and edx, 0x3F
    Push(c, c.edi);  // 002A8626 push edi
    c.edi = R32(c.eax + c.edx * 4);  // 002A8627 mov edi, [eax+edx*4]
    c.ebx = c.ebx & 0x3Fu;  // 002A862A and ebx, 0x3F
    if (c.edi == 0) goto loc_002A8675;  // 002A862F jz 0x002A8675
    Push(c, c.ebp);  // 002A8631 push ebp
loc_002A8632:
    c.ecx = R32(c.esi + 0x10u);  // 002A8632 mov ecx, [esi+0x10]
    c.ecx = R32(c.ecx + c.edx * 4);  // 002A8635 mov ecx, [ecx+edx*4]
    c.ebp = c.ecx;  // 002A8638 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 002A863A shr ecx, 0x02
    c.eax = 0u;  // 002A863D xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 002A863F rep stosd
    c.ecx = c.ebp;  // 002A8641 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 002A8643 and ecx, 0x03
    c.edx = c.edx - 1u;  // 002A8646 dec edx
    ua = c.edx;
    x86_rep_stos(c, kernel::g_base, 1);  // 002A8647 rep stosb
    c.eax = R32(c.esi + 0xCu);  // 002A8649 mov eax, [esi+0x0C]
    W32(c.eax + c.edx * 4 + 0x4u, 0x0u);  // 002A864C mov dword ptr [eax+edx*4+0x04], 0x00
    c.ecx = R32(c.esi + 0x10u);  // 002A8654 mov ecx, [esi+0x10]
    W32(c.ecx + c.edx * 4 + 0x4u, 0x0u);  // 002A8657 mov dword ptr [ecx+edx*4+0x04], 0x00
    if (int32_t(ua) < 0) {  // 002A865F jns 0x002A8666
        c.edx = 0x3Fu;  // 002A8661 mov edx, 0x3F
    }
    if (c.edx != c.ebx) {  // 002A8668 jz 0x002A8674
        c.eax = R32(c.esi + 0xCu);  // 002A866A mov eax, [esi+0x0C]
        c.edi = R32(c.eax + c.edx * 4);  // 002A866D mov edi, [eax+edx*4]
        if (c.edi != 0) goto loc_002A8632;  // 002A8672 jnz 0x002A8632
    }
    c.ebp = Pop(c);  // 002A8674 pop ebp
loc_002A8675:
    c.edi = Pop(c);  // 002A8675 pop edi
    c.ebx = Pop(c);  // 002A8676 pop ebx
loc_002A8677:
    return Ret(c);  // 002A8677 ret
}

// Table_GetOrDefault (002A8680): entry ecx of the table (+0xC) when it has one (+4) and its flag (+0x10) is set,
// else the default 0x8FEF0C (in: EAX, ECX)
void Table_GetOrDefault(X86Context& c) {
    c.edx = R32(c.eax + 0x4u);  // 002A8680 mov edx, [eax+0x04]
    if (c.edx != 0) {  // 002A8685 jz 0x002A8690
        c.edx = R32(c.eax + 0x10u);  // 002A8687 mov edx, [eax+0x10]
        if (R32(c.edx + c.ecx * 4) != 0x0u) goto loc_002A8696;  // 002A868E jnz 0x002A8696
    }
    c.eax = R32(0x8FEF0Cu);  // 002A8690 mov eax, [0x008FEF0C]
    return Ret(c);  // 002A8695 ret
loc_002A8696:
    c.eax = R32(c.eax + 0xCu);  // 002A8696 mov eax, [eax+0x0C]
    c.eax = R32(c.eax + c.ecx * 4);  // 002A8699 mov eax, [eax+ecx*4]
    return Ret(c);  // 002A869C ret
}

// SV_GameSystemCalls (002A8750): __break 1 "Bad game system trap" with the trap number; -1.
void SV_GameSystemCalls(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002A8750 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 002A8754 mov ecx, [eax]
    Push(c, c.ecx);  // 002A8756 push ecx
    Push(c, 0x832DF8u);  // 002A8757 push 0x832DF8
    Push(c, 0x1u);  // 002A875C push 0x01
    CallAt(c, 0x002938F0, 0x002A8763);  // 002A875E call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002A8763 add esp, 0x0C
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A8766 or eax, 0xFFFFFFFF
    return Ret(c);  // 002A8769 ret
}

// SV_GetClientView (002A8790): a client's (eax, 0 or 1 after a warning) 11-word view copied from the server's client
// table (0x927E8C, 0xEC0 each) to edx (in: EAX)
void SV_GetClientView(X86Context& c) {
    if (int32_t(c.eax) >= 0) {  // 002A8792 jl 0x002A8799
        if (int32_t(c.eax) < int32_t(0x1u)) goto loc_002A87A9;  // 002A8797 jl 0x002A87A9
    }
    Push(c, c.eax);  // 002A8799 push eax
    Push(c, 0x832E34u);  // 002A879A push 0x832E34
    Push(c, 0x1u);  // 002A879F push 0x01
    CallAt(c, 0x002938F0, 0x002A87A6);  // 002A87A1 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002A87A6 add esp, 0x0C
loc_002A87A9:
    c.ecx = R32(0x927E8Cu);  // 002A87A9 mov ecx, [0x00927E8C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xEC0u));  // 002A87AF imul eax, eax, 0xEC0
    Push(c, c.esi);  // 002A87B5 push esi
    Push(c, c.edi);  // 002A87B6 push edi
    c.esi = c.eax + c.ecx * 1 + 0x30u;  // 002A87B7 lea esi, [eax+ecx*1+0x30]
    c.ecx = 0xBu;  // 002A87BB mov ecx, 0x0B
    c.edi = c.edx;  // 002A87C0 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002A87C2 rep movsd
    c.edi = Pop(c);  // 002A87C4 pop edi
    c.esi = Pop(c);  // 002A87C5 pop esi
    return Ret(c);  // 002A87C6 ret
}

// SV_EmptyUnused_2A87D0 (002A87D0)
void SV_EmptyUnused_2A87D0(X86Context& c) {
    return Ret(c);  // 002A87D0 ret
}

// SV_SendClientView (002A8800): a client's view (11 words at edx) copied into eax+0x30 and its game told (VM_Call 6)
// (in: EAX, EDX)
void SV_SendClientView(X86Context& c) {
    Push(c, c.esi);  // 002A8800 push esi
    Push(c, c.edi);  // 002A8801 push edi
    c.edi = c.eax + 0x30u;  // 002A8802 lea edi, [eax+0x30]
    c.eax = R32(c.eax + 0x164u);  // 002A8805 mov eax, [eax+0x164]
    c.esi = c.edx;  // 002A880B mov esi, edx
    c.edx = R32(0x95F50Cu);  // 002A880D mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002A8813 push eax
    c.ecx = 0xBu;  // 002A8814 mov ecx, 0x0B
    Push(c, 0x6u);  // 002A8819 push 0x06
    x86_rep_movs(c, kernel::g_base, 4);  // 002A881B rep movsd
    CallAt(c, 0x002A84E0, 0x002A8822);  // 002A881D call 0x002A84E0
    c.esp = c.esp + 0x8u;  // 002A8822 add esp, 0x08
    c.edi = Pop(c);  // 002A8825 pop edi
    c.esi = Pop(c);  // 002A8826 pop esi
    return Ret(c);  // 002A8827 ret
}

// SV_EmptyUnused_2A8830 (002A8830)
void SV_EmptyUnused_2A8830(X86Context& c) {
    return Ret(c);  // 002A8830 ret
}

// SV_GetSnapshotNum (002A8CA0): +0x20 of 0x93F7FC
void SV_GetSnapshotNum(X86Context& c) {
    c.eax = R32(0x93F7FCu);  // 002A8CA0 mov eax, [0x0093F7FC]
    c.eax = R32(c.eax + 0x20u);  // 002A8CA5 mov eax, [eax+0x20]
    return Ret(c);  // 002A8CA8 ret
}

// SV_UpdateServerCommandsToClient (002B80F0)
// SV_UpdateServerCommandsToClient: the reliable commands the client has not acknowledged (+0x1c) up to its last
// (+0x18) written to the message: for each the byte 5, its sequence (4 bytes, low first) and its text
// (MSG_WriteString 0x002b1b60, the string in eax and the message in ebx; the text +0xc of its slot modulo 0x40, or
// the empty string at 0x008fef0c when the client has no commands +4 or the slot's length +0x10 is 0); then the last
// sent (+0x20) is the last. eax as the game leaves it
void SV_UpdateServerCommandsToClient(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B80F0 push ecx
    c.ecx = R32(c.esi + 0x18u);  // 002B80F1 mov ecx, [esi+0x18]
    Push(c, c.ebx);  // 002B80F4 push ebx
    c.ebx = c.eax;  // 002B80F5 mov ebx, eax
    c.eax = R32(c.esi + 0x1Cu);  // 002B80F7 mov eax, [esi+0x1C]
    c.eax = c.eax + 1u;  // 002B80FA inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x4u, c.eax);  // 002B80FD mov [esp+0x04], eax
    if (int32_t(ua) > int32_t(ub)) goto loc_002B81AB;  // 002B8101 jnle 0x002B81AB
    Push(c, c.ebp);  // 002B8107 push ebp
    c.ebp = R32(0x8FEF0Cu);  // 002B8108 mov ebp, [0x008FEF0C]
    Push(c, c.edi);  // 002B810E push edi
    goto loc_002B8115;  // 002B810F jmp 0x002B8115
loc_002B8111:
    c.eax = R32(c.esp + 0xCu);  // 002B8111 mov eax, [esp+0x0C]
loc_002B8115:
    c.edx = R32(c.ebx + 0xCu);  // 002B8115 mov edx, [ebx+0x0C]
    c.ecx = R32(c.ebx + 0x4u);  // 002B8118 mov ecx, [ebx+0x04]
    W8(c.ecx + c.edx * 1, uint8_t(0x5u));  // 002B811B mov byte ptr [ecx+edx*1], 0x05
    c.ecx = R32(c.ebx + 0xCu);  // 002B811F mov ecx, [ebx+0x0C]
    c.edx = R32(c.ebx + 0x4u);  // 002B8122 mov edx, [ebx+0x04]
    c.ecx = c.ecx + 1u;  // 002B8125 inc ecx
    W32(c.ebx + 0xCu, c.ecx);  // 002B8126 mov [ebx+0x0C], ecx
    W8(c.ecx + c.edx * 1, uint8_t((c.eax & 0xFF)));  // 002B8129 mov byte ptr [ecx+edx*1], al
    c.edi = R32(c.ebx + 0xCu);  // 002B812C mov edi, [ebx+0x0C]
    c.edx = R32(c.ebx + 0x4u);  // 002B812F mov edx, [ebx+0x04]
    c.edi = c.edi + 1u;  // 002B8132 inc edi
    W32(c.ebx + 0xCu, c.edi);  // 002B8133 mov [ebx+0x0C], edi
    c.ecx = c.edi;  // 002B8136 mov ecx, edi
    W8(c.ecx + c.edx * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B8138 mov byte ptr [ecx+edx*1], ah
    c.edx = R32(c.ebx + 0xCu);  // 002B813B mov edx, [ebx+0x0C]
    c.ecx = R32(c.ebx + 0x4u);  // 002B813E mov ecx, [ebx+0x04]
    c.edx = c.edx + 1u;  // 002B8141 inc edx
    W32(c.ebx + 0xCu, c.edx);  // 002B8142 mov [ebx+0x0C], edx
    c.edi = c.edx;  // 002B8145 mov edi, edx
    c.edx = R32(c.esp + 0xCu);  // 002B8147 mov edx, [esp+0x0C]
    c.edx = c.edx >> 16u;  // 002B814B shr edx, 0x10
    W8(c.edi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002B814E mov byte ptr [edi+ecx*1], dl
    c.ecx = R32(c.ebx + 0xCu);  // 002B8151 mov ecx, [ebx+0x0C]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xFu)));  // 002B8154 mov dl, byte ptr [esp+0x0F]
    c.ecx = c.ecx + 1u;  // 002B8158 inc ecx
    W32(c.ebx + 0xCu, c.ecx);  // 002B8159 mov [ebx+0x0C], ecx
    c.edi = c.ecx;  // 002B815C mov edi, ecx
    c.ecx = R32(c.ebx + 0x4u);  // 002B815E mov ecx, [ebx+0x04]
    W8(c.edi + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002B8161 mov byte ptr [edi+ecx*1], dl
    W32(c.ebx + 0xCu, R32(c.ebx + 0xCu) + 1u);  // 002B8164 inc [ebx+0x0C]
    c.ecx = R32(c.esi + 0x4u);  // 002B8167 mov ecx, [esi+0x04]
    c.eax = c.eax & 0x3Fu;  // 002B816A and eax, 0x3F
    if (c.ecx == 0) {  // 002B816F jnz 0x002B8175
        c.eax = c.ebp;  // 002B8171 mov eax, ebp
        goto loc_002B8188;  // 002B8173 jmp 0x002B8188
    }
    c.ecx = R32(c.esi + 0x10u);  // 002B8175 mov ecx, [esi+0x10]
    if (R32(c.ecx + c.eax * 4) == 0x0u) {  // 002B817C jnz 0x002B8182
        c.eax = c.ebp;  // 002B817E mov eax, ebp
        goto loc_002B8188;  // 002B8180 jmp 0x002B8188
    }
    c.edx = R32(c.esi + 0xCu);  // 002B8182 mov edx, [esi+0x0C]
    c.eax = R32(c.edx + c.eax * 4);  // 002B8185 mov eax, [edx+eax*4]
loc_002B8188:
    CallAt(c, 0x002B1B60, 0x002B818D);  // 002B8188 call 0x002B1B60
    c.eax = R32(c.esp + 0xCu);  // 002B818D mov eax, [esp+0x0C]
    c.ecx = R32(c.esi + 0x18u);  // 002B8191 mov ecx, [esi+0x18]
    c.eax = c.eax + 1u;  // 002B8194 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 002B8197 mov [esp+0x0C], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B8111;  // 002B819B jle 0x002B8111
    c.edi = Pop(c);  // 002B81A1 pop edi
    c.eax = c.ecx;  // 002B81A2 mov eax, ecx
    c.ebp = Pop(c);  // 002B81A4 pop ebp
    W32(c.esi + 0x20u, c.eax);  // 002B81A5 mov [esi+0x20], eax
    c.ebx = Pop(c);  // 002B81A8 pop ebx
    c.ecx = Pop(c);  // 002B81A9 pop ecx
    return Ret(c);  // 002B81AA ret
loc_002B81AB:
    c.ecx = R32(c.esi + 0x18u);  // 002B81AB mov ecx, [esi+0x18]
    W32(c.esi + 0x20u, c.ecx);  // 002B81AE mov [esi+0x20], ecx
    c.ebx = Pop(c);  // 002B81B1 pop ebx
    c.ecx = Pop(c);  // 002B81B2 pop ecx
    return Ret(c);  // 002B81B3 ret
}

// Netchan_ProcessClient (002B81C0): Netchan_Process of the client's channel (eax+0x690) (in: EAX)
void Netchan_ProcessClient(X86Context& c) {
    c.eax = c.eax + 0x690u;  // 002B81C0 add eax, 0x690
    return Jump(c, 0x002B13B0);  // 002B81C5 jmp 0x002B13B0
}

// Netchan_SendClientByte8 (002B81D0): the byte 8 appended to the message (eax) and sent (Netchan_Transmit) on the
// client's channel (the argument +0x690) (in: EAX)
void Netchan_SendClientByte8(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002B81D0 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0xCu);  // 002B81D3 mov edx, [eax+0x0C]
    W8(c.ecx + c.edx * 1, uint8_t(0x8u));  // 002B81D6 mov byte ptr [ecx+edx*1], 0x08
    c.ecx = R32(c.eax + 0xCu);  // 002B81DA mov ecx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002B81DD inc ecx
    W32(c.eax + 0xCu, c.ecx);  // 002B81DE mov [eax+0x0C], ecx
    c.eax = R32(c.eax + 0x4u);  // 002B81E1 mov eax, [eax+0x04]
    Push(c, c.eax);  // 002B81E4 push eax
    c.eax = R32(c.esp + 0x8u);  // 002B81E5 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 002B81E9 push ecx
    c.eax = c.eax + 0x690u;  // 002B81EA add eax, 0x690
    CallAt(c, 0x002B1480, 0x002B81F4);  // 002B81EF call 0x002B1480
    c.esp = c.esp + 0x8u;  // 002B81F4 add esp, 0x08
    return Ret(c);  // 002B81F7 ret
}

// SV_ConnectionlessPacket (002B8200): a connectionless packet: its command line tokenized and the known commands
// handled (in: EAX)
void SV_ConnectionlessPacket(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002B8200 push ebx
    Push(c, c.ebp);  // 002B8201 push ebp
    Push(c, c.esi);  // 002B8202 push esi
    Push(c, c.edi);  // 002B8203 push edi
    c.edi = c.eax;  // 002B8204 mov edi, eax
    W32(c.edi + 0x10u, 0x0u);  // 002B8206 mov dword ptr [edi+0x10], 0x00
    CallAt(c, 0x002AA5B0, 0x002B8212);  // 002B820D call 0x002AA5B0
    CallAt(c, 0x002AA480, 0x002B8217);  // 002B8212 call 0x002AA480
    Push(c, 0x0u);  // 002B8217 push 0x00
    CallAt(c, 0x002AA8B0, 0x002B821E);  // 002B8219 call 0x002AA8B0
    c.eax = R32(0x934248u);  // 002B821E mov eax, [0x00934248]
    c.esp = c.esp + 0x4u;  // 002B8223 add esp, 0x04
    ua = c.eax;
    c.esi = 0x82DFEBu;  // 002B8228 mov esi, 0x82DFEB
    if (int32_t(ua) != 0) {  // 002B822D jbe 0x002B8235
        c.esi = R32(0x92DF90u);  // 002B822F mov esi, [0x0092DF90]
    }
    c.edi = R32(c.esp + 0x14u);  // 002B8235 mov edi, [esp+0x14]
    c.ebx = R32(c.esp + 0x18u);  // 002B8239 mov ebx, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 002B823D mov ebp, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 002B8241 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 002B8245 mov edx, [esp+0x24]
    c.esp = c.esp - 0x14u;  // 002B8249 sub esp, 0x14
    c.eax = c.esp;  // 002B824C mov eax, esp
    W32(c.eax, c.edi);  // 002B824E mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 002B8250 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 002B8253 mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.ecx);  // 002B8256 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edx);  // 002B8259 mov [eax+0x10], edx
    CallAt(c, 0x002AA2F0, 0x002B8261);  // 002B825C call 0x002AA2F0
    c.esp = c.esp + 0x14u;  // 002B8261 add esp, 0x14
    if (c.esi != 0) {  // 002B8266 jz 0x002B827F
        Push(c, 0x1869Fu);  // 002B8268 push 0x1869F
        Push(c, 0x8341E4u);  // 002B826D push 0x8341E4
        Push(c, c.esi);  // 002B8272 push esi
        CallAt(c, 0x000441C0, 0x002B8278);  // 002B8273 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002B8278 add esp, 0x0C
        if (c.eax == 0) goto loc_002B82A2;  // 002B827D jz 0x002B82A2
    }
    c.ecx = R32(c.esp + 0x20u);  // 002B827F mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 002B8283 mov edx, [esp+0x24]
    c.esp = c.esp - 0x14u;  // 002B8287 sub esp, 0x14
    c.eax = c.esp;  // 002B828A mov eax, esp
    W32(c.eax, c.edi);  // 002B828C mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 002B828E mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 002B8291 mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.ecx);  // 002B8294 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edx);  // 002B8297 mov [eax+0x10], edx
    CallAt(c, 0x002AA2F0, 0x002B829F);  // 002B829A call 0x002AA2F0
    c.esp = c.esp + 0x14u;  // 002B829F add esp, 0x14
loc_002B82A2:
    c.edi = Pop(c);  // 002B82A2 pop edi
    c.esi = Pop(c);  // 002B82A3 pop esi
    c.ebp = Pop(c);  // 002B82A4 pop ebp
    c.ebx = Pop(c);  // 002B82A5 pop ebx
    return Ret(c);  // 002B82A6 ret
}

// SV_SendServerCommandSlot (002B82B0): the client's command sequence (+0x18) raised and the command edx added in its
// slot (of 64) (in: EAX)
void SV_SendServerCommandSlot(X86Context& c) {
    c.ecx = R32(c.eax + 0x18u);  // 002B82B0 mov ecx, [eax+0x18]
    c.ecx = c.ecx + 1u;  // 002B82B3 inc ecx
    W32(c.eax + 0x18u, c.ecx);  // 002B82B4 mov [eax+0x18], ecx
    Push(c, c.edx);  // 002B82B7 push edx
    c.ecx = c.ecx & 0x3Fu;  // 002B82B8 and ecx, 0x3F
    Push(c, c.ecx);  // 002B82BB push ecx
    CallAt(c, 0x002AF3D0, 0x002B82C1);  // 002B82BC call 0x002AF3D0
    c.esp = c.esp + 0x8u;  // 002B82C1 add esp, 0x08
    return Ret(c);  // 002B82C4 ret
}

// SV_ClearServer (002B82D0): the server's state cleared: client frames and script strings released
void SV_ClearServer(X86Context& c) {
    Push(c, c.ebp);  // 002B82D0 push ebp
    c.ebp = c.esp;  // 002B82D1 mov ebp, esp
    c.esp = c.esp - 0x8u;  // 002B82D3 sub esp, 0x08
    Push(c, c.ebx);  // 002B82D6 push ebx
    Push(c, c.esi);  // 002B82D7 push esi
    c.esi = R32(0x927E8Cu);  // 002B82D8 mov esi, [0x00927E8C]
    if (c.esi != 0) {  // 002B82E0 jz 0x002B82E7
        CallAt(c, 0x002AF4F0, 0x002B82E7);  // 002B82E2 call 0x002AF4F0
    }
    c.esi = 0x964CE0u;  // 002B82E7 mov esi, 0x964CE0
    // 002B82EC lea esp, [esp] (filler)
loc_002B82F0:
    c.ecx = R32(c.esi);  // 002B82F0 mov ecx, [esi]
    if (c.ecx != 0) {  // 002B82F4 jz 0x002B8301
        CallAt(c, 0x0011D5B0, 0x002B82FB);  // 002B82F6 call 0x0011D5B0
        W32(c.esi, 0x0u);  // 002B82FB mov dword ptr [esi], 0x00
    }
    c.esi = c.esi + 0x4u;  // 002B8301 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x965CE0u)) goto loc_002B82F0;  // 002B830A jl 0x002B82F0
    Push(c, 0x406u);  // 002B830C push 0x406
    Push(c, 0x0u);  // 002B8311 push 0x00
    Push(c, 0x964CD0u);  // 002B8313 push 0x964CD0
    W32(c.ebp - 0x8u, 0x1018u);  // 002B8318 mov dword ptr [ebp-0x08], 0x1018
    W32(c.ebp - 0x4u, 0x0u);  // 002B831F mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x00293BE0, 0x002B832B);  // 002B8326 call 0x00293BE0
    c.esp = c.esp + 0xCu;  // 002B832B add esp, 0x0C
    c.ecx = R32(c.ebp - 0x8u);  // 002B832E mov ecx, [ebp-0x08]
    c.eax = c.ecx;  // 002B8331 mov eax, ecx
    c.ecx = c.ecx & 0x3u;  // 002B8333 and ecx, 0x03
    if (c.ecx == 0) goto loc_002B835E;  // 002B8336 jz 0x002B835E
    c.eax = c.eax & 0xFFFFFFFCu;  // 002B8338 and eax, 0xFFFFFFFC
    c.ebx = 0x964CD0u;  // 002B833B mov ebx, 0x964CD0
    c.ebx = c.ebx + c.eax;  // 002B8340 add ebx, eax
    c.eax = R32(c.ebp - 0x4u);  // 002B8342 mov eax, [ebp-0x04]
    if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 002B8348 jl 0x002B8357
        W16(c.ebx, uint16_t((c.eax & 0xFFFF)));  // 002B834A mov word ptr [ebx], ax
        if (c.ecx == 0x2u) goto loc_002B835E;  // 002B8350 jz 0x002B835E
        W8(c.ebx + 0x2u, uint8_t((c.eax & 0xFF)));  // 002B8352 mov byte ptr [ebx+0x02], al
        goto loc_002B835E;  // 002B8355 jmp 0x002B835E
    }
    if (c.ecx == 0x0u) goto loc_002B835E;  // 002B835A jz 0x002B835E
    W8(c.ebx, uint8_t((c.eax & 0xFF)));  // 002B835C mov byte ptr [ebx], al
loc_002B835E:
    c.esi = Pop(c);  // 002B835E pop esi
    W32(0x92F548u, 0x0u);  // 002B835F mov dword ptr [0x0092F548], 0x00
    c.ebx = Pop(c);  // 002B8369 pop ebx
    c.esp = c.ebp;  // 002B836A mov esp, ebp
    c.ebp = Pop(c);  // 002B836C pop ebp
    return Ret(c);  // 002B836D ret
}

// SV_EntityVisibleFromPoint (002CA1A0)
// SV_EntityVisibleFromPoint: whether the entity of a handle can be seen from a point (Q3's PVS test of
// SV_AddEntitiesVisibleFromPoint): not when it is unlinked (+0xd0) or hidden (+0xd4 bit 1); always when broadcast
// (+0xd4 bit 0x20), when +0x1a8 is set or when it has no clusters (+0x1b4); else the point's leaf, area, cluster
// and PVS row: not when neither of the entity's areas (+0x1fc, +0x200) is connected to the point's; then visible
// when one of its clusters (+0x1b8) is in the row; else when it has a last cluster (+0x1f8), the clusters from the
// last one looked at up to it searched, read as Q3 does (not visible when the first in the row is the last one)
void SV_EntityVisibleFromPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 002CA1A0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002CA1A4 mov eax, ecx
    Push(c, c.ebp);  // 002CA1A6 push ebp
    c.eax = c.eax & 0xFFFu;  // 002CA1A7 and eax, 0xFFF
    c.ebp = 0u;  // 002CA1AC xor ebp, ebp
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002CA1CA;  // 002CA1B3 jnl 0x002CA1CA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002CA1B5 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002CA1BC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CA1CA;  // 002CA1C1 jnz 0x002CA1CA
    c.ebp = R32(c.eax * 8 + 0x97A968u);  // 002CA1C3 mov ebp, [eax*8+0x97A968]
loc_002CA1CA:
    c.eax = R32(c.ebp + 0xD0u);  // 002CA1CA mov eax, [ebp+0xD0]
    if (c.eax != 0) {  // 002CA1D2 jz 0x002CA1DE
        c.eax = R32(c.ebp + 0xD4u);  // 002CA1D4 mov eax, [ebp+0xD4]
        if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_002CA1E2;  // 002CA1DC jz 0x002CA1E2
    }
    c.eax = 0u;  // 002CA1DE xor eax, eax
    c.ebp = Pop(c);  // 002CA1E0 pop ebp
    return Ret(c);  // 002CA1E1 ret
loc_002CA1E2:
    if (((c.eax & 0xFF) & 0x20u) == 0) {  // 002CA1E4 jnz 0x002CA1F0
        c.eax = R32(c.ebp + 0x1A8u);  // 002CA1E6 mov eax, [ebp+0x1A8]
        if (c.eax == 0) goto loc_002CA1F7;  // 002CA1EE jz 0x002CA1F7
    }
    c.eax = 0x1u;  // 002CA1F0 mov eax, 0x01
    c.ebp = Pop(c);  // 002CA1F5 pop ebp
    return Ret(c);  // 002CA1F6 ret
loc_002CA1F7:
    c.eax = R32(c.ebp + 0x1B4u);  // 002CA1F7 mov eax, [ebp+0x1B4]
    ua = c.eax;
    Push(c, c.ebx);  // 002CA1FF push ebx
    Push(c, c.esi);  // 002CA200 push esi
    if (ua == 0) goto loc_002CA2C8;  // 002CA201 jz 0x002CA2C8
    c.edx = R32(c.esp + 0x10u);  // 002CA207 mov edx, [esp+0x10]
    c.eax = 0u;  // 002CA20B xor eax, eax
    CallAt(c, 0x002C1060, 0x002CA212);  // 002CA20D call 0x002C1060
    c.edx = c.eax;  // 002CA212 mov edx, eax
    CallAt(c, 0x002AB2E0, 0x002CA219);  // 002CA214 call 0x002AB2E0
    c.esi = c.eax;  // 002CA219 mov esi, eax
    c.eax = c.edx;  // 002CA21B mov eax, edx
    CallAt(c, 0x002AB300, 0x002CA222);  // 002CA21D call 0x002AB300
    c.ecx = c.eax;  // 002CA222 mov ecx, eax
    CallAt(c, 0x002AAF90, 0x002CA229);  // 002CA224 call 0x002AAF90
    c.ecx = R32(c.ebp + 0x1FCu);  // 002CA229 mov ecx, [ebp+0x1FC]
    c.edx = c.esi;  // 002CA22F mov edx, esi
    c.ebx = c.eax;  // 002CA231 mov ebx, eax
    CallAt(c, 0x002AAEC0, 0x002CA238);  // 002CA233 call 0x002AAEC0
    if (c.eax == 0) {  // 002CA23A jnz 0x002CA24D
        c.ecx = R32(c.ebp + 0x200u);  // 002CA23C mov ecx, [ebp+0x200]
        c.edx = c.esi;  // 002CA242 mov edx, esi
        CallAt(c, 0x002AAEC0, 0x002CA249);  // 002CA244 call 0x002AAEC0
        if (c.eax == 0) goto loc_002CA2C2;  // 002CA24B jz 0x002CA2C2
    }
    c.ecx = R32(c.ebp + 0x1B4u);  // 002CA24D mov ecx, [ebp+0x1B4]
    Push(c, c.edi);  // 002CA253 push edi
    c.eax = 0u;  // 002CA254 xor eax, eax
    c.edi = 0u;  // 002CA256 xor edi, edi
    if (int32_t(c.ecx) <= 0) goto loc_002CA28A;  // 002CA25A jle 0x002CA28A
    c.esi = c.ebp + 0x1B8u;  // 002CA25C lea esi, [ebp+0x1B8]
loc_002CA262:
    c.eax = R32(c.esi);  // 002CA262 mov eax, [esi]
    c.ecx = c.eax;  // 002CA264 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 002CA266 and ecx, 0x07
    c.edx = 0x1u;  // 002CA269 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002CA26E shl edx, cl
    c.ecx = c.eax;  // 002CA270 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 002CA272 sar ecx, 0x03
    SetLow8(c.ecx, uint32_t(R8(c.ecx + c.ebx * 1)));  // 002CA275 mov cl, byte ptr [ecx+ebx*1]
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) != 0) goto loc_002CA28A;  // 002CA27A jnz 0x002CA28A
    c.ecx = R32(c.ebp + 0x1B4u);  // 002CA27C mov ecx, [ebp+0x1B4]
    c.edi = c.edi + 1u;  // 002CA282 inc edi
    c.esi = c.esi + 0x4u;  // 002CA283 add esi, 0x04
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_002CA262;  // 002CA288 jl 0x002CA262
loc_002CA28A:
    ua = c.edi; ub = R32(c.ebp + 0x1B4u);
    c.edi = Pop(c);  // 002CA290 pop edi
    if (ua != ub) goto loc_002CA2C8;  // 002CA291 jnz 0x002CA2C8
    c.ebp = R32(c.ebp + 0x1F8u);  // 002CA293 mov ebp, [ebp+0x1F8]
    if (c.ebp == 0) goto loc_002CA2C2;  // 002CA29B jz 0x002CA2C2
    if (int32_t(c.eax) > int32_t(c.ebp)) goto loc_002CA2C8;  // 002CA29F jnle 0x002CA2C8
loc_002CA2A1:
    c.ecx = c.eax;  // 002CA2A1 mov ecx, eax
    c.ecx = c.ecx & 0x7u;  // 002CA2A3 and ecx, 0x07
    c.edx = 0x1u;  // 002CA2A6 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002CA2AB shl edx, cl
    c.ecx = c.eax;  // 002CA2AD mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 3u);  // 002CA2AF sar ecx, 0x03
    SetLow8(c.ecx, uint32_t(R8(c.ecx + c.ebx * 1)));  // 002CA2B2 mov cl, byte ptr [ecx+ebx*1]
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 002CA2B7 jnz 0x002CA2BE
        c.eax = c.eax + 1u;  // 002CA2B9 inc eax
        if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_002CA2A1;  // 002CA2BC jle 0x002CA2A1
    }
    if (c.eax != c.ebp) goto loc_002CA2C8;  // 002CA2C0 jnz 0x002CA2C8
loc_002CA2C2:
    c.esi = Pop(c);  // 002CA2C2 pop esi
    c.ebx = Pop(c);  // 002CA2C3 pop ebx
    c.eax = 0u;  // 002CA2C4 xor eax, eax
    c.ebp = Pop(c);  // 002CA2C6 pop ebp
    return Ret(c);  // 002CA2C7 ret
loc_002CA2C8:
    c.esi = Pop(c);  // 002CA2C8 pop esi
    c.ebx = Pop(c);  // 002CA2C9 pop ebx
    c.eax = 0x1u;  // 002CA2CA mov eax, 0x01
    c.ebp = Pop(c);  // 002CA2CF pop ebp
    return Ret(c);  // 002CA2D0 ret
}

// SV_ClientEnterWorld (002CA2E0): a client (ebx) given its player entity (added to the list 0x97A8C0 and connected
// when new) and its game told (VM_Call 3); the run-on part follows (in: EBX, EDX)
void SV_ClientEnterWorld(X86Context& c) {
    c.eax = R32(0x927E8Cu);  // 002CA2E0 mov eax, [0x00927E8C]
    c.ecx = c.ebx;  // 002CA2E5 mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 002CA2E7 sub ecx, eax
    c.eax = 0x22B63CBFu;  // 002CA2E9 mov eax, 0x22B63CBF
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002CA2EE imul ecx
    c.ecx = R32(0x95F534u);  // 002CA2F0 mov ecx, [0x0095F534]
    c.edx = uint32_t(int32_t(c.edx) >> 9u);  // 002CA2F6 sar edx, 0x09
    c.eax = c.edx;  // 002CA2F9 mov eax, edx
    c.eax = c.eax >> 31u;  // 002CA2FB shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002CA2FE add eax, edx
    Push(c, c.esi);  // 002CA300 push esi
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 002CA301 mov esi, [ecx+eax*4+0x04]
    c.eax = R32(c.esi + 0x224u);  // 002CA305 mov eax, [esi+0x224]
    W32(c.ebx + 0x164u, c.eax);  // 002CA30B mov [ebx+0x164], eax
    c.eax = R32(c.esi + 0x224u);  // 002CA311 mov eax, [esi+0x224]
    if (c.eax == 0) {  // 002CA319 jnz 0x002CA327
        Push(c, c.edi);  // 002CA31B push edi
        c.edi = 0x97A8C0u;  // 002CA31C mov edi, 0x97A8C0
        CallAt(c, 0x0024F060, 0x002CA326);  // 002CA321 call 0x0024F060
        c.edi = Pop(c);  // 002CA326 pop edi
    }
    W32(c.ebx + 0x168u, 0xFFFFFFFFu);  // 002CA327 mov dword ptr [ebx+0x168], 0xFFFFFFFF
    c.eax = R32(c.esi + 0x224u);  // 002CA331 mov eax, [esi+0x224]
    Push(c, c.eax);  // 002CA337 push eax
    CallAt(c, 0x00251730, 0x002CA33D);  // 002CA338 call 0x00251730
    c.esi = R32(c.esi + 0x224u);  // 002CA33D mov esi, [esi+0x224]
    c.edx = R32(0x95F50Cu);  // 002CA343 mov edx, [0x0095F50C]
    Push(c, c.esi);  // 002CA349 push esi
    Push(c, 0x3u);  // 002CA34A push 0x03
    CallAt(c, 0x002A84E0, 0x002CA351);  // 002CA34C call 0x002A84E0
    c.esp = c.esp + 0xCu;  // 002CA351 add esp, 0x0C
    c.esi = Pop(c);  // 002CA354 pop esi
    return Ret(c);  // 002CA355 ret
}

// SV_AreaEntities (002CC400)
// SV_AreaEntities: the entities in the box mins to maxs (4 floats each) whose contents match contentmask, at most
// maxcount into list, gathered by SV_AreaEntities_r (0x002c72e0) from the sector tree at 0x00935664; returns their
// count. The query record is 16-aligned on the stack: mins +0x10, maxs +0x20, list +0x30, count +0x34, maxcount
// +0x38, contentmask +0x3c
void SV_AreaEntities(X86Context& c) {
    Push(c, c.ebp);  // 002CC400 push ebp
    c.ebp = c.esp;  // 002CC401 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CC403 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 002CC406 sub esp, 0x50
    c.edx = R32(c.ecx);  // 002CC409 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002CC40B mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002CC40F mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002CC412 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002CC416 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002CC419 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 002CC41C mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002CC420 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 002CC423 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 002CC427 mov edx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 002CC429 mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002CC42D mov ecx, [ebp+0x08]
    W32(c.esp + 0x20u, c.edx);  // 002CC430 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 002CC434 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CC437 mov eax, [eax+0x0C]
    W32(c.esp + 0x30u, c.ecx);  // 002CC43A mov [esp+0x30], ecx
    c.ecx = c.esp;  // 002CC43E lea ecx, [esp]
    W32(c.esp + 0x28u, c.edx);  // 002CC441 mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0xCu);  // 002CC445 mov edx, [ebp+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 002CC448 mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0x10u);  // 002CC44C mov eax, [ebp+0x10]
    Push(c, c.ecx);  // 002CC44F push ecx
    Push(c, 0x935664u);  // 002CC450 push 0x935664
    W32(c.esp + 0x3Cu, 0x0u);  // 002CC455 mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x40u, c.edx);  // 002CC45D mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 002CC461 mov [esp+0x44], eax
    CallAt(c, 0x002C72E0, 0x002CC46A);  // 002CC465 call 0x002C72E0
    c.eax = R32(c.esp + 0x3Cu);  // 002CC46A mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 002CC46E add esp, 0x08
    c.esp = c.ebp;  // 002CC471 mov esp, ebp
    c.ebp = Pop(c);  // 002CC473 pop ebp
    return Ret(c);  // 002CC474 ret
}

// SV_TraceStaticModel (002CC880)
// SV_TraceStaticModel: a trace (tw: fraction +0x20; results its first 0x40 bytes) from start to end against one static
// model (its XModel +0x68, origin +0x90, axis +0xb8) for the contents mask. The model's skeleton is built on the
// stack (alloca: 64 bytes a bone of its first lod's skeleton, none when it has none), the segment taken into the
// model's space and traced (0x23d070) into a record on the frame that starts from the trace's fraction. On a hit
// (not below 0) the record's end position is start + (end - start) * fraction, its normal turned back into the world
// and normalized (__CIsqrt; left as it is when its length is exactly 0) and the record copied into the trace. The
// frame and the skeleton sit where the game's do, so the callees see the same stack
void SV_TraceStaticModel(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.ebx);  // 002CC880 push ebx
    c.ebx = c.esp;  // 002CC881 mov ebx, esp
    Push(c, c.ecx);  // 002CC883 push ecx
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CC884 and esp, 0xFFFFFFF0
    c.esp = c.esp + 0x4u;  // 002CC887 add esp, 0x04
    Push(c, c.ebp);  // 002CC88A push ebp
    c.ebp = c.esp;  // 002CC88B mov ebp, esp
    c.esp = c.esp - 0x68u;  // 002CC88D sub esp, 0x68
    Push(c, c.esi);  // 002CC890 push esi
    c.esi = c.ecx;  // 002CC891 mov esi, ecx
    c.ecx = R32(c.ebx + 0x8u);  // 002CC893 mov ecx, [ebx+0x08]
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 002CC896 movss xmm0, dword ptr [ecx+0x20]
    c.ecx = R32(c.esi + 0x68u);  // 002CC89B mov ecx, [esi+0x68]
    c.edx = R32(c.ecx + 0x24u);  // 002CC89E mov edx, [ecx+0x24]
    c.ecx = c.ecx + 0x24u;  // 002CC8A1 add ecx, 0x24
    Push(c, c.edi);  // 002CC8A4 push edi
    c.edi = c.eax;  // 002CC8A5 mov edi, eax
    c.eax = 0u;  // 002CC8A7 xor eax, eax
    ua = c.edx;
    W32(c.ebp - 0x30u, c.eax);  // 002CC8AB mov [ebp-0x30], eax
    W32(c.ebp - 0x2Cu, c.eax);  // 002CC8AE mov [ebp-0x2C], eax
    W32(c.ebp - 0x40u, c.xmm[0].u[0]);  // 002CC8B1 movss [ebp-0x40], xmm0
    if (ua != 0) goto loc_002CC8C9;  // 002CC8B6 jnz 0x002CC8C9
    c.edx = c.ecx;  // 002CC8B8 mov edx, ecx
    // 002CC8BA lea ebx, [ebx] (filler)
loc_002CC8C0:
    c.edx = c.edx + 0x4u;  // 002CC8C0 add edx, 0x04
    c.eax = c.eax + 1u;  // 002CC8C3 inc eax
    if (R32(c.edx) == 0x0u) goto loc_002CC8C0;  // 002CC8C7 jz 0x002CC8C0
loc_002CC8C9:
    c.edx = R32(c.esi + 0x68u);  // 002CC8C9 mov edx, [esi+0x68]
    c.edx = R32(c.edx + c.eax * 4 + 0x24u);  // 002CC8CC mov edx, [edx+eax*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 002CC8D0 mov eax, [edx+0x08]
    if (c.eax == 0) goto loc_002CC8FA;  // 002CC8D5 jz 0x002CC8FA
    c.edx = R32(c.ecx);  // 002CC8D7 mov edx, [ecx]
    c.eax = 0u;  // 002CC8D9 xor eax, eax
    if (c.edx != 0) goto loc_002CC8EB;  // 002CC8DD jnz 0x002CC8EB
loc_002CC8E0:
    c.edx = R32(c.ecx + 0x4u);  // 002CC8E0 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002CC8E3 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002CC8E6 inc eax
    if (c.edx == 0) goto loc_002CC8E0;  // 002CC8E9 jz 0x002CC8E0
loc_002CC8EB:
    c.ecx = R32(c.esi + 0x68u);  // 002CC8EB mov ecx, [esi+0x68]
    c.eax = R32(c.ecx + c.eax * 4 + 0x24u);  // 002CC8EE mov eax, [ecx+eax*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002CC8F2 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 002CC8F5 mov eax, [ecx+0x10]
    goto loc_002CC8FC;  // 002CC8F8 jmp 0x002CC8FC
loc_002CC8FA:
    c.eax = 0u;  // 002CC8FA xor eax, eax
loc_002CC8FC:
    c.eax = c.eax << 6u;  // 002CC8FC shl eax, 0x06
    c.eax = c.eax + 0x3u;  // 002CC8FF add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 002CC902 and eax, 0xFFFFFFFC
    CallAt(c, 0x001F0FB0, 0x002CC90A);  // 002CC905 call 0x001F0FB0
    c.eax = c.esp;  // 002CC90A mov eax, esp
    Push(c, 0x0u);  // 002CC90C push 0x00
    Push(c, c.eax);  // 002CC90E push eax
    W32(c.ebp - 0x4u, c.eax);  // 002CC90F mov [ebp-0x04], eax
    c.eax = R32(c.esi + 0x68u);  // 002CC912 mov eax, [esi+0x68]
    Push(c, c.eax);  // 002CC915 push eax
    CallAt(c, 0x0023DF00, 0x002CC91B);  // 002CC916 call 0x0023DF00
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 002CC91B movss xmm1, dword ptr [edi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x94u);  // 002CC920 subss xmm1, [esi+0x94]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 002CC928 movss xmm2, dword ptr [edi+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x98u);  // 002CC92D subss xmm2, [esi+0x98]
    LoadSS(c, 3, R32(c.esi + 0xD0u));  // 002CC935 movss xmm3, dword ptr [esi+0xD0]
    LoadSS(c, 4, R32(c.esi + 0xC4u));  // 002CC93D movss xmm4, dword ptr [esi+0xC4]
    LoadSS(c, 0, R32(c.edi));  // 002CC945 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x90u);  // 002CC949 subss xmm0, [esi+0x90]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CC951 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002CC955 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CC959 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xB8u));  // 002CC95D movss xmm4, dword ptr [esi+0xB8]
    c.eax = R32(c.ebx + 0xCu);  // 002CC965 mov eax, [ebx+0x0C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002CC968 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CC96C addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xC8u));  // 002CC970 movss xmm4, dword ptr [esi+0xC8]
    W32(c.ebp - 0x1Cu, c.xmm[3].u[0]);  // 002CC978 movss [ebp-0x1C], xmm3
    LoadSS(c, 3, R32(c.esi + 0xD4u));  // 002CC97D movss xmm3, dword ptr [esi+0xD4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CC985 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002CC989 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CC98D addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xBCu));  // 002CC991 movss xmm4, dword ptr [esi+0xBC]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002CC999 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CC99D addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xC4u));  // 002CC9A1 movss xmm4, dword ptr [esi+0xC4]
    W32(c.ebp - 0x18u, c.xmm[3].u[0]);  // 002CC9A9 movss [ebp-0x18], xmm3
    LoadSS(c, 3, R32(c.esi + 0xD8u));  // 002CC9AE movss xmm3, dword ptr [esi+0xD8]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CC9B6 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi + 0xCCu));  // 002CC9BA movss xmm2, dword ptr [esi+0xCC]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002CC9C2 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esi + 0xC0u));  // 002CC9C6 movss xmm1, dword ptr [esi+0xC0]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CC9CE addss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002CC9D2 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x98u);  // 002CC9D7 subss xmm2, [esi+0x98]
    c.edx = R32(c.ebx + 0x10u);  // 002CC9DF mov edx, [ebx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CC9E2 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax));  // 002CC9E6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x90u);  // 002CC9EA subss xmm0, [esi+0x90]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002CC9F2 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002CC9F6 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x94u);  // 002CC9FB subss xmm1, [esi+0x94]
    W32(c.ebp - 0x14u, c.xmm[3].u[0]);  // 002CCA03 movss [ebp-0x14], xmm3
    LoadSS(c, 3, R32(c.esi + 0xD0u));  // 002CCA08 movss xmm3, dword ptr [esi+0xD0]
    c.eax = R32(c.esi + 0x68u);  // 002CCA10 mov eax, [esi+0x68]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCA13 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002CCA17 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CCA1B addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xB8u));  // 002CCA1F movss xmm4, dword ptr [esi+0xB8]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002CCA27 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CCA2B addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xC8u));  // 002CCA2F movss xmm4, dword ptr [esi+0xC8]
    W32(c.ebp - 0x10u, c.xmm[3].u[0]);  // 002CCA37 movss [ebp-0x10], xmm3
    LoadSS(c, 3, R32(c.esi + 0xD4u));  // 002CCA3C movss xmm3, dword ptr [esi+0xD4]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCA44 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002CCA48 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CCA4C addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0xBCu));  // 002CCA50 movss xmm4, dword ptr [esi+0xBC]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002CCA58 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CCA5C addss xmm3, xmm4
    W32(c.ebp - 0xCu, c.xmm[3].u[0]);  // 002CCA60 movss [ebp-0x0C], xmm3
    LoadSS(c, 3, R32(c.esi + 0xD8u));  // 002CCA65 movss xmm3, dword ptr [esi+0xD8]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCA6D mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi + 0xCCu));  // 002CCA71 movss xmm2, dword ptr [esi+0xCC]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002CCA79 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esi + 0xC0u));  // 002CCA7D movss xmm1, dword ptr [esi+0xC0]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCA85 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CCA89 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002CCA8D addss xmm3, xmm1
    W32(c.ebp - 0x8u, c.xmm[3].u[0]);  // 002CCA91 movss [ebp-0x08], xmm3
    Push(c, c.edx);  // 002CCA96 push edx
    c.ecx = c.ebp - 0x10u;  // 002CCA97 lea ecx, [ebp-0x10]
    Push(c, c.ecx);  // 002CCA9A push ecx
    c.ecx = R32(c.ebp - 0x4u);  // 002CCA9B mov ecx, [ebp-0x04]
    c.edx = c.ebp - 0x1Cu;  // 002CCA9E lea edx, [ebp-0x1C]
    Push(c, c.edx);  // 002CCAA1 push edx
    Push(c, c.ecx);  // 002CCAA2 push ecx
    c.edx = c.ebp - 0x60u;  // 002CCAA3 lea edx, [ebp-0x60]
    Push(c, c.edx);  // 002CCAA6 push edx
    Push(c, c.eax);  // 002CCAA7 push eax
    CallAt(c, 0x0023D070, 0x002CCAAD);  // 002CCAA8 call 0x0023D070
    c.esp = c.esp + 0x24u;  // 002CCAAD add esp, 0x24
    if (int32_t(c.eax) < 0) goto loc_002CCC43;  // 002CCAB2 jl 0x002CCC43
    c.eax = R32(c.ebx + 0xCu);  // 002CCAB8 mov eax, [ebx+0x0C]
    LoadSS(c, 3, R32(c.ebp - 0x40u));  // 002CCABB movss xmm3, dword ptr [ebp-0x40]
    LoadSS(c, 0, R32(c.eax));  // 002CCAC0 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 002CCAC4 subss xmm0, [edi]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002CCAC8 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 002CCACD subss xmm1, [edi+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002CCAD2 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x8u);  // 002CCAD7 subss xmm2, [edi+0x08]
    LoadSS(c, 4, R32(c.ebp - 0x48u));  // 002CCADC movss xmm4, dword ptr [ebp-0x48]
    LoadSS(c, 5, R32(c.ebp - 0x50u));  // 002CCAE1 movss xmm5, dword ptr [ebp-0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CCAE6 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edi + 0x4u));  // 002CCAEA addss xmm1, [edi+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CCAEF mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.edi + 0x8u));  // 002CCAF3 addss xmm2, [edi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CCAF8 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi));  // 002CCAFC addss xmm0, [edi]
    LoadSS(c, 3, R32(c.ebp - 0x4Cu));  // 002CCB00 movss xmm3, dword ptr [ebp-0x4C]
    W32(c.ebp - 0x5Cu, c.xmm[1].u[0]);  // 002CCB05 movss [ebp-0x5C], xmm1
    LoadSS(c, 1, R32(c.esi + 0xC0u));  // 002CCB0A movss xmm1, dword ptr [esi+0xC0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002CCB12 mulss xmm1, xmm4
    W32(c.ebp - 0x60u, c.xmm[0].u[0]);  // 002CCB16 movss [ebp-0x60], xmm0
    LoadSS(c, 0, R32(c.esi + 0xBCu));  // 002CCB1B movss xmm0, dword ptr [esi+0xBC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CCB23 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CCB27 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0xB8u));  // 002CCB2B movss xmm1, dword ptr [esi+0xB8]
    W32(c.ebp - 0x58u, c.xmm[2].u[0]);  // 002CCB33 movss [ebp-0x58], xmm2
    LoadSS(c, 2, R32(c.esi + 0xCCu));  // 002CCB38 movss xmm2, dword ptr [esi+0xCC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002CCB40 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CCB44 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0xC8u));  // 002CCB48 movss xmm1, dword ptr [esi+0xC8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002CCB50 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002CCB54 mulss xmm2, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CCB58 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0xC4u));  // 002CCB5C movss xmm2, dword ptr [esi+0xC4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002CCB64 mulss xmm2, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CCB68 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0xD4u));  // 002CCB6C movss xmm2, dword ptr [esi+0xD4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CCB74 mulss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xD8u));  // 002CCB78 movss xmm3, dword ptr [esi+0xD8]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002CCB80 mulss xmm3, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CCB84 addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xD0u));  // 002CCB88 movss xmm3, dword ptr [esi+0xD0]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002CCB90 mulss xmm3, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002CCB94 addss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 002CCB98 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCB9B mulss xmm3, xmm2
    W32(c.ebp - 0x8u, c.xmm[2].u[0]);  // 002CCB9F movss [ebp-0x08], xmm2
    c.xmm[2] = c.xmm[1];  // 002CCBA4 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002CCBA7 mulss xmm2, xmm1
    W32(c.ebp - 0xCu, c.xmm[1].u[0]);  // 002CCBAB movss [ebp-0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 002CCBB0 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002CCBB3 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CCBB7 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002CCBBB addss xmm3, xmm1
    W32(c.ebp - 0x4u, c.xmm[3].u[0]);  // 002CCBBF movss [ebp-0x04], xmm3
    x87_push(c, double(F(c.ebp + 0xFFFFFFFCu)));  // 002CCBC4 fld [ebp-0x04]
    W32(c.ebp - 0x30u, 0x0u);  // 002CCBC7 mov dword ptr [ebp-0x30], 0x00
    W32(c.ebp - 0x10u, c.xmm[0].u[0]);  // 002CCBCE movss [ebp-0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x002CCBD8);  // 002CCBD3 call 0x0033ACF4
    FstpF(c, c.ebp + 0xFFFFFFFCu);  // 002CCBD8 fstp [ebp-0x04]
    x87_push(c, double(F(c.ebp + 0xFFFFFFFCu)));  // 002CCBDB fld [ebp-0x04]
    FstpF(c, c.ebp + 0xFFFFFFFCu);  // 002CCBDE fstp [ebp-0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 002CCBE1 fld [0x0083EAFC]
    x87_push(c, double(F(c.ebp + 0xFFFFFFFCu)));  // 002CCBE7 fld [ebp-0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002CCBEA fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CCBEC fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002CCBEE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CCBF2 jnp 0x002CCC18
        LoadSS(c, 0, R32(0x83EB20u));  // 002CCBF4 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ebp - 0x4u);  // 002CCBFC divss xmm0, [ebp-0x04]
        c.xmm[1] = c.xmm[0];  // 002CCC01 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp - 0x10u));  // 002CCC04 mulss xmm1, [ebp-0x10]
        c.xmm[2] = c.xmm[0];  // 002CCC09 movaps xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebp - 0xCu));  // 002CCC0C mulss xmm2, [ebp-0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp - 0x8u));  // 002CCC11 mulss xmm0, [ebp-0x08]
        goto loc_002CCC27;  // 002CCC16 jmp 0x002CCC27
    }
    LoadSS(c, 0, R32(c.ebp - 0x8u));  // 002CCC18 movss xmm0, dword ptr [ebp-0x08]
    LoadSS(c, 2, R32(c.ebp - 0xCu));  // 002CCC1D movss xmm2, dword ptr [ebp-0x0C]
    LoadSS(c, 1, R32(c.ebp - 0x10u));  // 002CCC22 movss xmm1, dword ptr [ebp-0x10]
loc_002CCC27:
    c.edi = R32(c.ebx + 0x8u);  // 002CCC27 mov edi, [ebx+0x08]
    c.ecx = 0x10u;  // 002CCC2A mov ecx, 0x10
    c.esi = c.ebp - 0x60u;  // 002CCC2F lea esi, [ebp-0x60]
    W32(c.ebp - 0x50u, c.xmm[1].u[0]);  // 002CCC32 movss [ebp-0x50], xmm1
    W32(c.ebp - 0x4Cu, c.xmm[2].u[0]);  // 002CCC37 movss [ebp-0x4C], xmm2
    W32(c.ebp - 0x48u, c.xmm[0].u[0]);  // 002CCC3C movss [ebp-0x48], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002CCC41 rep movsd
loc_002CCC43:
    c.esp = c.ebp - 0x70u;  // 002CCC43 lea esp, [ebp-0x70]
    c.edi = Pop(c);  // 002CCC46 pop edi
    c.esi = Pop(c);  // 002CCC47 pop esi
    c.esp = c.ebp;  // 002CCC48 mov esp, ebp
    c.ebp = Pop(c);  // 002CCC4A pop ebp
    c.esp = c.ebx;  // 002CCC4B mov esp, ebx
    c.ebx = Pop(c);  // 002CCC4D pop ebx
    return Ret(c);  // 002CCC4E ret
}

// SV_InitGameProgs (002F2D30): Q3's SV_InitGameProgs - VM_Create("game", SV_GameSystemCalls) into gvm (__break 0
// when null), no saved game buffer, VM_Call(0, Com_Milliseconds(), 0, savegame, sv +0), the client's +0x164
// cleared.
void SV_InitGameProgs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x2A8750u);  // 002F2D30 push 0x2A8750
    Push(c, 0x832DF0u);  // 002F2D35 push 0x832DF0
    CallAt(c, 0x002F2B80, 0x002F2D3F);  // 002F2D3A call 0x002F2B80
    c.esp = c.esp + 0x8u;  // 002F2D3F add esp, 0x08
    ua = c.eax;
    W32(0x95F50Cu, c.eax);  // 002F2D44 mov [0x0095F50C], eax
    if (ua == 0) {  // 002F2D49 jnz 0x002F2D59
        Push(c, 0x832DD4u);  // 002F2D4B push 0x832DD4
        Push(c, c.eax);  // 002F2D50 push eax
        CallAt(c, 0x002938F0, 0x002F2D56);  // 002F2D51 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F2D56 add esp, 0x08
    }
    c.eax = R32(0x964CD0u);  // 002F2D59 mov eax, [0x00964CD0]
    c.ecx = R32(c.esp + 0x4u);  // 002F2D5E mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002F2D62 push eax
    Push(c, c.ecx);  // 002F2D63 push ecx
    Push(c, 0x0u);  // 002F2D64 push 0x00
    W32(0x965CE4u, 0x0u);  // 002F2D66 mov dword ptr [0x00965CE4], 0x00
    W32(0x965CE0u, 0x0u);  // 002F2D70 mov dword ptr [0x00965CE0], 0x00
    CallAt(c, 0x0029C6B0, 0x002F2D7F);  // 002F2D7A call 0x0029C6B0
    c.edx = R32(0x95F50Cu);  // 002F2D7F mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002F2D85 push eax
    Push(c, 0x0u);  // 002F2D86 push 0x00
    CallAt(c, 0x002A84E0, 0x002F2D8D);  // 002F2D88 call 0x002A84E0
    c.edx = R32(0x927E8Cu);  // 002F2D8D mov edx, [0x00927E8C]
    c.esp = c.esp + 0x14u;  // 002F2D93 add esp, 0x14
    W32(c.edx + 0x164u, 0x0u);  // 002F2D96 mov dword ptr [edx+0x164], 0x00
    return Ret(c);  // 002F2DA0 ret
}

// SV_RestartClient (002F2E70): the client restarted: connected again, its game called and a game frame run (in: EDI,
// EDX)
void SV_RestartClient(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x927E8Cu);  // 002F2E70 mov eax, [0x00927E8C]
    c.ecx = c.edi;  // 002F2E75 mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 002F2E77 sub ecx, eax
    c.eax = 0x22B63CBFu;  // 002F2E79 mov eax, 0x22B63CBF
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F2E7E imul ecx
    c.ecx = R32(0x95F534u);  // 002F2E80 mov ecx, [0x0095F534]
    c.edx = uint32_t(int32_t(c.edx) >> 9u);  // 002F2E86 sar edx, 0x09
    c.eax = c.edx;  // 002F2E89 mov eax, edx
    c.eax = c.eax >> 31u;  // 002F2E8B shr eax, 0x1F
    Push(c, c.ebx);  // 002F2E8E push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002F2E8F mov ebx, [esp+0x0C]
    c.eax = c.eax + c.edx;  // 002F2E93 add eax, edx
    Push(c, c.esi);  // 002F2E95 push esi
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 002F2E96 mov esi, [ecx+eax*4+0x04]
    c.eax = R32(c.esi + 0x224u);  // 002F2E9A mov eax, [esi+0x224]
    W32(c.edi + 0x164u, c.eax);  // 002F2EA0 mov [edi+0x164], eax
    c.eax = R32(c.esi + 0x224u);  // 002F2EA6 mov eax, [esi+0x224]
    Push(c, c.eax);  // 002F2EAC push eax
    CallAt(c, 0x00251730, 0x002F2EB2);  // 002F2EAD call 0x00251730
    c.edx = R32(0x95F50Cu);  // 002F2EB2 mov edx, [0x0095F50C]
    W32(c.edi + 0x168u, 0xFFFFFFFFu);  // 002F2EB8 mov dword ptr [edi+0x168], 0xFFFFFFFF
    c.esi = R32(c.esi + 0x224u);  // 002F2EC2 mov esi, [esi+0x224]
    Push(c, c.esi);  // 002F2EC8 push esi
    Push(c, 0x3u);  // 002F2EC9 push 0x03
    CallAt(c, 0x002A84E0, 0x002F2ED0);  // 002F2ECB call 0x002A84E0
    c.eax = R32(c.esp + 0x18u);  // 002F2ED0 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F2ED4 add esp, 0x0C
    if (c.eax != 0) {  // 002F2ED9 jz 0x002F2EDF
        if (c.ebx != 0) goto loc_002F2F45;  // 002F2EDD jnz 0x002F2F45
    }
    Push(c, 0x32u);  // 002F2EDF push 0x32
    CallAt(c, 0x002C4E50, 0x002F2EE6);  // 002F2EE1 call 0x002C4E50
    c.eax = R32(0x93FC28u);  // 002F2EE6 mov eax, [0x0093FC28]
    c.esp = c.esp + 0x4u;  // 002F2EEB add esp, 0x04
    c.eax = c.eax + 1u;  // 002F2EEE inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 002F2EEF mov [0x0093FC28], eax
    c.esi = 0x1u;  // 002F2EF4 mov esi, 0x01
    if (ua == 0) {  // 002F2EF9 jnz 0x002F2F01
        W32(0x93FC28u, c.esi);  // 002F2EFB mov [0x0093FC28], esi
    }
    c.edx = R32(0x95F50Cu);  // 002F2F01 mov edx, [0x0095F50C]
    Push(c, c.ebx);  // 002F2F07 push ebx
    Push(c, 0x7u);  // 002F2F08 push 0x07
    W32(0x95F510u, c.esi);  // 002F2F0A mov [0x0095F510], esi
    CallAt(c, 0x002A84E0, 0x002F2F15);  // 002F2F10 call 0x002A84E0
    c.eax = R32(0x93FC28u);  // 002F2F15 mov eax, [0x0093FC28]
    c.esp = c.esp + 0x8u;  // 002F2F1A add esp, 0x08
    c.eax = c.eax + 1u;  // 002F2F1D inc eax
    ua = c.eax;
    W32(0x93FC28u, c.eax);  // 002F2F1E mov [0x0093FC28], eax
    if (ua == 0) {  // 002F2F23 jnz 0x002F2F2B
        W32(0x93FC28u, c.esi);  // 002F2F25 mov [0x0093FC28], esi
    }
    Push(c, 0x32u);  // 002F2F2B push 0x32
    W32(0x95F510u, c.esi);  // 002F2F2D mov [0x0095F510], esi
    CallAt(c, 0x00274660, 0x002F2F38);  // 002F2F33 call 0x00274660
    c.esp = c.esp + 0x4u;  // 002F2F38 add esp, 0x04
    W32(0x95F510u, 0x0u);  // 002F2F3B mov dword ptr [0x0095F510], 0x00
loc_002F2F45:
    c.esi = Pop(c);  // 002F2F45 pop esi
    c.ebx = Pop(c);  // 002F2F46 pop ebx
    return Ret(c);  // 002F2F47 ret
}

// CheckReloadStatus (002F3DE0): the name in SmokeDoggy's notes: with a server whose map (+0x28) is not the loaded
// one, the reload name (0x93EF68) and pending flag (0x929C00) cleared, 0; a pending restart runs SV_MapRestart(0),
// 1; a reload name runs the save it names (0x2A1FD0 twice, the save's map name, 0x2C8D60, Z_Free), then the restart
// (SV_MapRestart(1)) or, failing that, "spdevmap %s" with sv_cheats on else "spmap %s" queued
void CheckReloadStatus(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002F3DE0 push ebp
    c.ebp = c.esp;  // 002F3DE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002F3DE3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x108u;  // 002F3DE6 sub esp, 0x108
    c.eax = R32(0x927E8Cu);  // 002F3DEC mov eax, [0x00927E8C]
    Push(c, c.ebx);  // 002F3DF1 push ebx
    Push(c, c.ebp);  // 002F3DF2 push ebp
    c.ebx = 0u;  // 002F3DF3 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 002F3DF7 push esi
    Push(c, c.edi);  // 002F3DF8 push edi
    if (ua == ub) goto loc_002F3E1C;  // 002F3DF9 jz 0x002F3E1C
    c.eax = R32(c.eax + 0x28u);  // 002F3DFB mov eax, [eax+0x28]
    if (c.eax == R32(0x964CD8u)) goto loc_002F3E1C;  // 002F3E04 jz 0x002F3E1C
    W8(0x93EF68u, uint8_t((c.ebx & 0xFF)));  // 002F3E06 mov byte ptr [0x0093EF68], bl
    W32(0x929C00u, c.ebx);  // 002F3E0C mov [0x00929C00], ebx
loc_002F3E12:
    c.eax = 0u;  // 002F3E12 xor eax, eax
    c.edi = Pop(c);  // 002F3E14 pop edi
    c.esi = Pop(c);  // 002F3E15 pop esi
    c.ebp = Pop(c);  // 002F3E16 pop ebp
    c.ebx = Pop(c);  // 002F3E17 pop ebx
    c.esp = c.ebp;  // 002F3E18 mov esp, ebp
    c.ebp = Pop(c);  // 002F3E1A pop ebp
    return Ret(c);  // 002F3E1B ret
loc_002F3E1C:
    if (R32(0x929C00u) != c.ebx) {  // 002F3E22 jz 0x002F3E3A
        Push(c, c.ebx);  // 002F3E24 push ebx
        CallAt(c, 0x002F2F50, 0x002F3E2A);  // 002F3E25 call 0x002F2F50
        c.esp = c.esp + 0x4u;  // 002F3E2A add esp, 0x04
        c.eax = 0x1u;  // 002F3E2D mov eax, 0x01
        c.edi = Pop(c);  // 002F3E32 pop edi
        c.esi = Pop(c);  // 002F3E33 pop esi
        c.ebp = Pop(c);  // 002F3E34 pop ebp
        c.ebx = Pop(c);  // 002F3E35 pop ebx
        c.esp = c.ebp;  // 002F3E36 mov esp, ebp
        c.ebp = Pop(c);  // 002F3E38 pop ebp
        return Ret(c);  // 002F3E39 ret
    }
    if (uint32_t(R8(0x93EF68u)) == (c.ebx & 0xFF)) goto loc_002F3E12;  // 002F3E40 jz 0x002F3E12
    c.eax = 0u;  // 002F3E42 xor eax, eax
loc_002F3E44:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93EF68u)));  // 002F3E44 mov cl, byte ptr [eax+0x93EF68]
    W8(c.esp + c.eax * 1 + 0x18u, uint8_t((c.ecx & 0xFF)));  // 002F3E4A mov byte ptr [esp+eax*1+0x18], cl
    c.eax = c.eax + 1u;  // 002F3E4E inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002F3E44;  // 002F3E51 jnz 0x002F3E44
    c.ecx = c.esp + 0x18u;  // 002F3E53 lea ecx, [esp+0x18]
    Push(c, c.ebx);  // 002F3E57 push ebx
    Push(c, c.ecx);  // 002F3E58 push ecx
    W8(0x93EF68u, uint8_t((c.ebx & 0xFF)));  // 002F3E59 mov byte ptr [0x0093EF68], bl
    CallAt(c, 0x002A1FD0, 0x002F3E64);  // 002F3E5F call 0x002A1FD0
    c.esp = c.esp + 0x8u;  // 002F3E64 add esp, 0x08
    if (int32_t(c.eax) < 0) goto loc_002F3E12;  // 002F3E69 jl 0x002F3E12
    c.edx = c.esp + 0x14u;  // 002F3E6B lea edx, [esp+0x14]
    Push(c, c.edx);  // 002F3E6F push edx
    c.eax = c.esp + 0x1Cu;  // 002F3E70 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002F3E74 push eax
    CallAt(c, 0x002A1FD0, 0x002F3E7A);  // 002F3E75 call 0x002A1FD0
    c.ebp = R32(c.esp + 0x1Cu);  // 002F3E7A mov ebp, [esp+0x1C]
    c.ecx = uint32_t(R8(c.ebp + 0x4u));  // 002F3E7E movzx ecx, byte ptr [ebp+0x04]
    c.edx = c.ecx;  // 002F3E82 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002F3E84 shr ecx, 0x02
    c.esi = c.ebp + 0x5u;  // 002F3E87 lea esi, [ebp+0x05]
    c.edi = c.esp + 0xA0u;  // 002F3E8A lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002F3E91 rep movsd
    c.ecx = c.edx;  // 002F3E93 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002F3E95 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002F3E98 rep movsb
    c.eax = uint32_t(R8(c.ebp + 0x4u));  // 002F3E9A movzx eax, byte ptr [ebp+0x04]
    W8(c.esp + c.eax * 1 + 0xA0u, uint8_t((c.ebx & 0xFF)));  // 002F3E9E mov byte ptr [esp+eax*1+0xA0], bl
    c.ebx = R32(0x95F4C4u);  // 002F3EA5 mov ebx, [0x0095F4C4]
    c.esp = c.esp + 0x8u;  // 002F3EAB add esp, 0x08
    CallAt(c, 0x002C8D60, 0x002F3EB3);  // 002F3EAE call 0x002C8D60
    Push(c, c.ebp);  // 002F3EB3 push ebp
    CallAt(c, 0x000428D0, 0x002F3EB9);  // 002F3EB4 call 0x000428D0
    c.ecx = R32(0x93FCF0u);  // 002F3EB9 mov ecx, [0x0093FCF0]
    c.eax = R32(c.ecx + 0x20u);  // 002F3EBF mov eax, [ecx+0x20]
    c.esp = c.esp + 0x4u;  // 002F3EC2 add esp, 0x04
    if (c.eax == 0) goto loc_002F3EF0;  // 002F3EC7 jz 0x002F3EF0
    c.edx = R32(0x929C08u);  // 002F3EC9 mov edx, [0x00929C08]
    c.eax = R32(c.edx + 0x4u);  // 002F3ECF mov eax, [edx+0x04]
    c.ecx = c.esp + 0x98u;  // 002F3ED2 lea ecx, [esp+0x98]
    CallAt(c, 0x002B00F0, 0x002F3EDE);  // 002F3ED9 call 0x002B00F0
    if (c.eax != 0) goto loc_002F3EF0;  // 002F3EE0 jnz 0x002F3EF0
    Push(c, 0x1u);  // 002F3EE2 push 0x01
    CallAt(c, 0x002F2F50, 0x002F3EE9);  // 002F3EE4 call 0x002F2F50
    c.esp = c.esp + 0x4u;  // 002F3EE9 add esp, 0x04
    if (c.eax != 0) goto loc_002F3F2B;  // 002F3EEE jnz 0x002F3F2B
loc_002F3EF0:
    Push(c, 0x8340D0u);  // 002F3EF0 push 0x8340D0
    CallAt(c, 0x00299710, 0x002F3EFA);  // 002F3EF5 call 0x00299710
    c.esp = c.esp + 0x4u;  // 002F3EFA add esp, 0x04
    if (c.eax == 0) goto loc_002F3F14;  // 002F3EFF jz 0x002F3F14
    c.ecx = R32(c.eax + 0x20u);  // 002F3F01 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002F3F14;  // 002F3F06 jz 0x002F3F14
    c.eax = c.esp + 0x18u;  // 002F3F08 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002F3F0C push eax
    Push(c, 0x832F98u);  // 002F3F0D push 0x832F98
    goto loc_002F3F1E;  // 002F3F12 jmp 0x002F3F1E
loc_002F3F14:
    c.ecx = c.esp + 0x18u;  // 002F3F14 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002F3F18 push ecx
    Push(c, 0x832F8Cu);  // 002F3F19 push 0x832F8C
loc_002F3F1E:
    CallAt(c, 0x002A93D0, 0x002F3F23);  // 002F3F1E call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F3F23 add esp, 0x08
    CallAt(c, 0x002AABB0, 0x002F3F2B);  // 002F3F26 call 0x002AABB0
loc_002F3F2B:
    c.edi = Pop(c);  // 002F3F2B pop edi
    c.eax = 0x1u;  // 002F3F2C mov eax, 0x01
    c.esi = Pop(c);  // 002F3F31 pop esi
    c.ebp = Pop(c);  // 002F3F32 pop ebp
    c.ebx = Pop(c);  // 002F3F33 pop ebx
    c.esp = c.ebp;  // 002F3F34 mov esp, ebp
    c.ebp = Pop(c);  // 002F3F36 pop ebp
    return Ret(c);  // 002F3F37 ret
}

// StaticInit_Vec4 (003767B0)
// a constant 4-vector (a, a, b, a) built on the frame and stored with movaps; xmm0 the vector, xmm1 b
void StaticInit_Vec4(X86Context& c) {
    Push(c, c.ebp);  // 003767B0 push ebp
    c.ebp = c.esp;  // 003767B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003767B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003767B6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83F1F4u));  // 003767B9 movss xmm0, dword ptr [0x0083F1F4]
    LoadSS(c, 1, R32(0x83F180u));  // 003767C1 movss xmm1, dword ptr [0x0083F180]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003767C9 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003767CF movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003767D5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003767DB movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 003767E0 movaps xmm0, [esp]
    M128(0x960110u) = c.xmm[0];  // 003767E4 movaps [0x00960110], xmm0
    c.esp = c.ebp;  // 003767EB mov esp, ebp
    c.ebp = Pop(c);  // 003767ED pop ebp
    return Ret(c);  // 003767EE ret
}

// StaticInit_Vec4_003767F0 (003767F0)
// a constant 4-vector (a, a, b, a) built on the frame and stored with movaps; xmm0 the vector, xmm1 b
void StaticInit_Vec4_003767F0(X86Context& c) {
    Push(c, c.ebp);  // 003767F0 push ebp
    c.ebp = c.esp;  // 003767F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003767F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003767F6 sub esp, 0x10
    LoadSS(c, 0, R32(0x830C1Cu));  // 003767F9 movss xmm0, dword ptr [0x00830C1C]
    LoadSS(c, 1, R32(0x83ECDCu));  // 00376801 movss xmm1, dword ptr [0x0083ECDC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376809 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0037680F movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376815 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 0037681B movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 00376820 movaps xmm0, [esp]
    M128(0x95FF70u) = c.xmm[0];  // 00376824 movaps [0x0095FF70], xmm0
    c.esp = c.ebp;  // 0037682B mov esp, ebp
    c.ebp = Pop(c);  // 0037682D pop ebp
    return Ret(c);  // 0037682E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00298070) { decomp::exact::SV_IsClientReady(ctx); }
DECOMP_FUNC(002A8610) { decomp::exact::SV_ClearAcknowledgedCommands(ctx); }
DECOMP_FUNC(002A8680) { decomp::exact::Table_GetOrDefault(ctx); }
DECOMP_FUNC(002A8750) { decomp::exact::SV_GameSystemCalls(ctx); }
DECOMP_FUNC(002A8790) { decomp::exact::SV_GetClientView(ctx); }
DECOMP_FUNC(002A87D0) { decomp::exact::SV_EmptyUnused_2A87D0(ctx); }
DECOMP_FUNC(002A8800) { decomp::exact::SV_SendClientView(ctx); }
DECOMP_FUNC(002A8830) { decomp::exact::SV_EmptyUnused_2A8830(ctx); }
DECOMP_FUNC(002A8CA0) { decomp::exact::SV_GetSnapshotNum(ctx); }
DECOMP_FUNC(002B80F0) { decomp::exact::SV_UpdateServerCommandsToClient(ctx); }
DECOMP_FUNC(002B81C0) { decomp::exact::Netchan_ProcessClient(ctx); }
DECOMP_FUNC(002B81D0) { decomp::exact::Netchan_SendClientByte8(ctx); }
DECOMP_FUNC(002B8200) { decomp::exact::SV_ConnectionlessPacket(ctx); }
DECOMP_FUNC(002B82B0) { decomp::exact::SV_SendServerCommandSlot(ctx); }
DECOMP_FUNC(002B82D0) { decomp::exact::SV_ClearServer(ctx); }
DECOMP_FUNC(002CA1A0) { decomp::exact::SV_EntityVisibleFromPoint(ctx); }
DECOMP_FUNC(002CA2E0) { decomp::exact::SV_ClientEnterWorld(ctx); }
DECOMP_FUNC(002CC400) { decomp::exact::SV_AreaEntities(ctx); }
DECOMP_FUNC(002CC880) { decomp::exact::SV_TraceStaticModel(ctx); }
DECOMP_FUNC(002F2D30) { decomp::exact::SV_InitGameProgs(ctx); }
DECOMP_FUNC(002F2E70) { decomp::exact::SV_RestartClient(ctx); }
DECOMP_FUNC(002F3DE0) { decomp::exact::CheckReloadStatus(ctx); }
DECOMP_FUNC(003767B0) { decomp::exact::StaticInit_Vec4(ctx); }
DECOMP_FUNC(003767F0) { decomp::exact::StaticInit_Vec4_003767F0(ctx); }
