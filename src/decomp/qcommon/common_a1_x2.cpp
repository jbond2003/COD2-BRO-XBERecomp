// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Thunk_ZFree (00011050)
// a jump to Z_Free (the deleting part of a destructor)
void Thunk_ZFree(X86Context& c) {
    return Jump(c, 0x000428D0);  // 00011050 jmp 0x000428D0
}

// FastSinCos (000110F0)
// FastSinCos: the sine and cosine of an angle (radians) at once, as the game's packed SSE code computes them: the four
// lanes {angle + c, angle, angle + c, angle} (c = 0x0083efe0, a quarter turn) reduced into one period by the rounding
// constant 0x008febd0 and the masks and constants from 0x0082e0b0, then a polynomial of odd powers to the ninth. Lane 0
// is the sine and lane 1 the cosine. xmm0 to xmm6 end as the game leaves them
void FastSinCos(X86Context& c) {
    Push(c, c.ebp);  // 000110F0 push ebp
    c.ebp = c.esp;  // 000110F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000110F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000110F6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 000110F9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFE0u));  // 000110FC movss xmm1, dword ptr [0x0083EFE0]
    c.xmm[3] = M128(0x8FEBD0u);  // 00011104 movaps xmm3, [0x008FEBD0]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0001110B movss [esp+0x08], xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 00011111 movss [esp], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00011116 movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0001111C movss [esp+0x04], xmm0
    c.xmm[0] = M128(c.esp);  // 00011122 movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 00011126 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 00011129 movss xmm0, dword ptr [ebp+0x08]
    c.xmm[5] = M128(0x82E250u);  // 0001112E movaps xmm5, [0x0082E250]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00011135 shufps xmm0, xmm0, 0x00
    AddPs(c.xmm[0], c.xmm[1]);  // 00011139 addps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0001113C movaps xmm1, xmm0
    c.xmm[0] = M128(0x82E0B0u);  // 0001113F movaps xmm0, [0x0082E0B0]
    c.xmm[2] = c.xmm[0];  // 00011146 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00011149 andnps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0001114C movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0001114F xorps xmm1, xmm2
    c.xmm[2] = M128(0x82E1E0u);  // 00011152 movaps xmm2, [0x0082E1E0]
    MulPs(c.xmm[1], c.xmm[2]);  // 00011159 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 0001115C movaps xmm2, xmm1
    SubPs(c.xmm[2], c.xmm[3]);  // 0001115F subps xmm2, xmm3
    AddPs(c.xmm[2], c.xmm[3]);  // 00011162 addps xmm2, xmm3
    c.xmm[3] = M128(0x82E1F0u);  // 00011165 movaps xmm3, [0x0082E1F0]
    SubPs(c.xmm[2], c.xmm[1]);  // 0001116C subps xmm2, xmm1
    c.xmm[1] = M128(0x82E200u);  // 0001116F movaps xmm1, [0x0082E200]
    SubPs(c.xmm[2], c.xmm[3]);  // 00011176 subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00011179 andnps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 0001117C subps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0001117F movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[0]);  // 00011182 mulps xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 00011185 movaps xmm3, xmm2
    MulPs(c.xmm[3], c.xmm[2]);  // 00011188 mulps xmm3, xmm2
    c.xmm[1] = c.xmm[0];  // 0001118B movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[2]);  // 0001118E mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00011191 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 00011194 mulps xmm2, xmm3
    c.xmm[4] = c.xmm[2];  // 00011197 movaps xmm4, xmm2
    MulPs(c.xmm[4], c.xmm[3]);  // 0001119A mulps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0001119D mulps xmm4, xmm5
    c.xmm[5] = M128(0x82E240u);  // 000111A0 movaps xmm5, [0x0082E240]
    c.xmm[6] = c.xmm[1];  // 000111A7 movaps xmm6, xmm1
    MulPs(c.xmm[6], c.xmm[3]);  // 000111AA mulps xmm6, xmm3
    c.xmm[3] = M128(0x82E230u);  // 000111AD movaps xmm3, [0x0082E230]
    MulPs(c.xmm[6], c.xmm[5]);  // 000111B4 mulps xmm6, xmm5
    AddPs(c.xmm[4], c.xmm[6]);  // 000111B7 addps xmm4, xmm6
    MulPs(c.xmm[2], c.xmm[3]);  // 000111BA mulps xmm2, xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 000111BD addps xmm4, xmm2
    c.xmm[2] = M128(0x82E220u);  // 000111C0 movaps xmm2, [0x0082E220]
    MulPs(c.xmm[1], c.xmm[2]);  // 000111C7 mulps xmm1, xmm2
    AddPs(c.xmm[4], c.xmm[1]);  // 000111CA addps xmm4, xmm1
    c.xmm[1] = M128(0x82E210u);  // 000111CD movaps xmm1, [0x0082E210]
    MulPs(c.xmm[0], c.xmm[1]);  // 000111D4 mulps xmm0, xmm1
    AddPs(c.xmm[4], c.xmm[0]);  // 000111D7 addps xmm4, xmm0
    M128(c.esp) = c.xmm[4];  // 000111DA movaps [esp], xmm4
    LoadSS(c, 0, R32(c.esp));  // 000111DE movss xmm0, dword ptr [esp]
    W32(c.eax, c.xmm[0].u[0]);  // 000111E3 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000111E7 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx, c.xmm[0].u[0]);  // 000111ED movss [ecx], xmm0
    c.esp = c.ebp;  // 000111F1 mov esp, ebp
    c.ebp = Pop(c);  // 000111F3 pop ebp
    return Ret(c);  // 000111F4 ret
}

// Cmd_EmptyStub_248C10 (00248C10): an empty console command
void Cmd_EmptyStub_248C10(X86Context& c) {
    return Ret(c);  // 00248C10 ret
}

// Cmd_EmptyUnused_248C20 (00248C20)
void Cmd_EmptyUnused_248C20(X86Context& c) {
    return Ret(c);  // 00248C20 ret
}

// Cmd_EmptyStub_248C40 (00248C40): an empty console command
void Cmd_EmptyStub_248C40(X86Context& c) {
    return Ret(c);  // 00248C40 ret
}

// Cmd_EmptyStub_248C50 (00248C50): an empty console command
void Cmd_EmptyStub_248C50(X86Context& c) {
    return Ret(c);  // 00248C50 ret
}

// Cmd_EmptyStub_248CA0 (00248CA0): an empty console command
void Cmd_EmptyStub_248CA0(X86Context& c) {
    return Ret(c);  // 00248CA0 ret
}

// Cmd_EmptyStub_248CB0 (00248CB0): an empty console command
void Cmd_EmptyStub_248CB0(X86Context& c) {
    return Ret(c);  // 00248CB0 ret
}

// Cmd_ToggleDebugView5_f (00248CC0): the renderer's debug view mode toggled between 5 and 0
void Cmd_ToggleDebugView5_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CC5);  // 00248CC0 call 0x00045620
    if (c.eax == 0x5u) {  // 00248CC8 jnz 0x00248CD5
        Push(c, 0x0u);  // 00248CCA push 0x00
        CallAt(c, 0x00045610, 0x00248CD1);  // 00248CCC call 0x00045610
        c.esp = c.esp + 0x4u;  // 00248CD1 add esp, 0x04
        return Ret(c);  // 00248CD4 ret
    }
    Push(c, 0x5u);  // 00248CD5 push 0x05
    CallAt(c, 0x00045610, 0x00248CDC);  // 00248CD7 call 0x00045610
    c.ecx = Pop(c);  // 00248CDC pop ecx
    return Ret(c);  // 00248CDD ret
}

// Cmd_ToggleDebugView4_f (00248CE0): the renderer's debug view mode toggled between 4 and 0
void Cmd_ToggleDebugView4_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248CE5);  // 00248CE0 call 0x00045620
    if (c.eax == 0x4u) {  // 00248CE8 jnz 0x00248CF5
        Push(c, 0x0u);  // 00248CEA push 0x00
        CallAt(c, 0x00045610, 0x00248CF1);  // 00248CEC call 0x00045610
        c.esp = c.esp + 0x4u;  // 00248CF1 add esp, 0x04
        return Ret(c);  // 00248CF4 ret
    }
    Push(c, 0x4u);  // 00248CF5 push 0x04
    CallAt(c, 0x00045610, 0x00248CFC);  // 00248CF7 call 0x00045610
    c.ecx = Pop(c);  // 00248CFC pop ecx
    return Ret(c);  // 00248CFD ret
}

// Cmd_ToggleDebugView3_f (00248D00): the renderer's debug view mode toggled between 3 and 0
void Cmd_ToggleDebugView3_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D05);  // 00248D00 call 0x00045620
    if (c.eax == 0x3u) {  // 00248D08 jnz 0x00248D15
        Push(c, 0x0u);  // 00248D0A push 0x00
        CallAt(c, 0x00045610, 0x00248D11);  // 00248D0C call 0x00045610
        c.esp = c.esp + 0x4u;  // 00248D11 add esp, 0x04
        return Ret(c);  // 00248D14 ret
    }
    Push(c, 0x3u);  // 00248D15 push 0x03
    CallAt(c, 0x00045610, 0x00248D1C);  // 00248D17 call 0x00045610
    c.ecx = Pop(c);  // 00248D1C pop ecx
    return Ret(c);  // 00248D1D ret
}

// Cmd_ToggleDebugView1_f (00248D20): the renderer's debug view mode toggled between 1 and 0
void Cmd_ToggleDebugView1_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D25);  // 00248D20 call 0x00045620
    if (c.eax == 0x1u) {  // 00248D28 jnz 0x00248D35
        Push(c, 0x0u);  // 00248D2A push 0x00
        CallAt(c, 0x00045610, 0x00248D31);  // 00248D2C call 0x00045610
        c.esp = c.esp + 0x4u;  // 00248D31 add esp, 0x04
        return Ret(c);  // 00248D34 ret
    }
    Push(c, 0x1u);  // 00248D35 push 0x01
    CallAt(c, 0x00045610, 0x00248D3C);  // 00248D37 call 0x00045610
    c.ecx = Pop(c);  // 00248D3C pop ecx
    return Ret(c);  // 00248D3D ret
}

// Cmd_ToggleDebugView2_f (00248D40): the renderer's debug view mode toggled between 2 and 0
void Cmd_ToggleDebugView2_f(X86Context& c) {
    CallAt(c, 0x00045620, 0x00248D45);  // 00248D40 call 0x00045620
    if (c.eax == 0x2u) {  // 00248D48 jnz 0x00248D55
        Push(c, 0x0u);  // 00248D4A push 0x00
        CallAt(c, 0x00045610, 0x00248D51);  // 00248D4C call 0x00045610
        c.esp = c.esp + 0x4u;  // 00248D51 add esp, 0x04
        return Ret(c);  // 00248D54 ret
    }
    Push(c, 0x2u);  // 00248D55 push 0x02
    CallAt(c, 0x00045610, 0x00248D5C);  // 00248D57 call 0x00045610
    c.ecx = Pop(c);  // 00248D5C pop ecx
    return Ret(c);  // 00248D5D ret
}

// Cmd_ToggleFlag902B68To2_f (00248D60): the byte 0x902B68 toggled between 2 and 0 (in: EAX)
void Cmd_ToggleFlag902B68To2_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) == 0x2u) ? 1u : 0u);  // 00248D67 setz al
    SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00248D6A dec al
    c.eax = c.eax & 0x2u;  // 00248D6C and eax, 0x02
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));  // 00248D6F mov byte ptr [0x00902B68], al
    return Ret(c);  // 00248D74 ret
}

// Cmd_EmptyStub_248D80 (00248D80): an empty console command
void Cmd_EmptyStub_248D80(X86Context& c) {
    return Ret(c);  // 00248D80 ret
}

// Cmd_ToggleFlag902B68To1_f (00248DA0): the byte 0x902B68 set to 1 unless it is 1, else 0 (in: EAX)
void Cmd_ToggleFlag902B68To1_f(X86Context& c) {
    SetLow8(c.eax, (uint32_t(R8(0x902B68u)) != 0x1u) ? 1u : 0u);  // 00248DA7 setnz al
    W8(0x902B68u, uint8_t((c.eax & 0xFF)));  // 00248DAA mov byte ptr [0x00902B68], al
    return Ret(c);  // 00248DAF ret
}

// Cmd_EmptyStub_248DC0 (00248DC0): an empty console command
void Cmd_EmptyStub_248DC0(X86Context& c) {
    return Ret(c);  // 00248DC0 ret
}

// Cmd_JumpToNode_f (00258D90): the jumptonode command: the player teleported to a path node by number
void Cmd_JumpToNode_f(X86Context& c) {
    c.eax = R32(0x954F34u);  // 00258D90 mov eax, [0x00954F34]
    c.esp = c.esp - 0x90u;  // 00258D95 sub esp, 0x90
    if (c.eax == 0) {  // 00258D9D jnz 0x00258DC1
        c.eax = R32(c.esp + 0x94u);  // 00258D9F mov eax, [esp+0x94]
        c.eax = R32(c.eax + 0x224u);  // 00258DA6 mov eax, [eax+0x224]
        Push(c, c.eax);  // 00258DAC push eax
        c.eax = 0x83BD78u;  // 00258DAD mov eax, 0x83BD78
        CallAt(c, 0x002BFFD0, 0x00258DB7);  // 00258DB2 call 0x002BFFD0
        c.esp = c.esp + 0x4u;  // 00258DB7 add esp, 0x04
        c.esp = c.esp + 0x90u;  // 00258DBA add esp, 0x90
        return Ret(c);  // 00258DC0 ret
    }
    if (R32(0x934248u) != 0x2u) {  // 00258DC8 jz 0x00258DEC
        c.ecx = R32(c.esp + 0x94u);  // 00258DCA mov ecx, [esp+0x94]
        c.eax = R32(c.ecx + 0x224u);  // 00258DD1 mov eax, [ecx+0x224]
        Push(c, c.eax);  // 00258DD7 push eax
        c.eax = 0x83BC64u;  // 00258DD8 mov eax, 0x83BC64
        CallAt(c, 0x002BFFD0, 0x00258DE2);  // 00258DDD call 0x002BFFD0
        c.esp = c.esp + 0x4u;  // 00258DE2 add esp, 0x04
        c.esp = c.esp + 0x90u;  // 00258DE5 add esp, 0x90
        return Ret(c);  // 00258DEB ret
    }
    c.edx = R32(0x92DF94u);  // 00258DEC mov edx, [0x0092DF94]
    Push(c, c.esi);  // 00258DF2 push esi
    Push(c, 0x7Fu);  // 00258DF3 push 0x7F
    Push(c, c.edx);  // 00258DF5 push edx
    c.eax = c.esp + 0x1Cu;  // 00258DF6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00258DFA push eax
    CallAt(c, 0x001EED80, 0x00258E00);  // 00258DFB call 0x001EED80
    c.ecx = c.esp + 0x20u;  // 00258E00 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00258E04 push ecx
    W8(c.esp + 0xA3u, uint8_t(0x0u));  // 00258E05 mov byte ptr [esp+0xA3], 0x00
    CallAt(c, 0x001EEB81, 0x00258E12);  // 00258E0D call 0x001EEB81
    c.edx = R32(0x95F4F4u);  // 00258E12 mov edx, [0x0095F4F4]
    c.esp = c.esp + 0x10u;  // 00258E18 add esp, 0x10
    if (int32_t(c.eax) < 0) goto loc_00258E7D;  // 00258E1D jl 0x00258E7D
    c.ecx = R32(c.edx + 0x194u);  // 00258E1F mov ecx, [edx+0x194]
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x4u))) goto loc_00258E7D;  // 00258E28 jnl 0x00258E7D
    W16(c.esp + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 00258E2A mov word ptr [esp+0x06], ax
    Push(c, c.edi);  // 00258E2F push edi
    c.eax = c.esp + 0xAu;  // 00258E30 lea eax, [esp+0x0A]
    CallAt(c, 0x000145D0, 0x00258E39);  // 00258E34 call 0x000145D0
    LoadSS(c, 1, R32(c.eax + 0x50u));  // 00258E39 movss xmm1, dword ptr [eax+0x50]
    c.xmm[0] = X86Xmm{};  // 00258E3E xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x9Cu);  // 00258E41 mov edi, [esp+0x9C]
    c.ecx = c.eax + 0x44u;  // 00258E48 lea ecx, [eax+0x44]
    c.eax = c.edi;  // 00258E4B mov eax, edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00258E4D movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00258E53 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00258E59 movss [esp+0x14], xmm0
    CallAt(c, 0x0024EEC0, 0x00258E64);  // 00258E5F call 0x0024EEC0
    c.eax = c.esp + 0xCu;  // 00258E64 lea eax, [esp+0x0C]
    c.edx = c.edi;  // 00258E68 mov edx, edi
    CallAt(c, 0x0024EBF0, 0x00258E6F);  // 00258E6A call 0x0024EBF0
    CallAt(c, 0x002D7FE0, 0x00258E74);  // 00258E6F call 0x002D7FE0
    c.edi = Pop(c);  // 00258E74 pop edi
    c.esi = Pop(c);  // 00258E75 pop esi
    c.esp = c.esp + 0x90u;  // 00258E76 add esp, 0x90
    return Ret(c);  // 00258E7C ret
loc_00258E7D:
    c.edx = R32(c.edx + 0x194u);  // 00258E7D mov edx, [edx+0x194]
    c.eax = R32(c.edx + 0x4u);  // 00258E83 mov eax, [edx+0x04]
    c.ecx = R32(c.esp + 0x98u);  // 00258E86 mov ecx, [esp+0x98]
    c.esi = R32(c.ecx + 0x224u);  // 00258E8D mov esi, [ecx+0x224]
    Push(c, c.eax);  // 00258E93 push eax
    Push(c, 0x83BC3Cu);  // 00258E94 push 0x83BC3C
    CallAt(c, 0x002A93D0, 0x00258E9E);  // 00258E99 call 0x002A93D0
    Push(c, c.esi);  // 00258E9E push esi
    CallAt(c, 0x002BFFD0, 0x00258EA4);  // 00258E9F call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 00258EA4 add esp, 0x0C
    c.esi = Pop(c);  // 00258EA7 pop esi
    c.esp = c.esp + 0x90u;  // 00258EA8 add esp, 0x90
    return Ret(c);  // 00258EAE ret
}

// SP_trigger_damage (00259260): spawn of trigger_damage: its keys read and the trigger linked
void SP_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00259260 push ebx
    c.ebx = R32(0x98E8E4u);  // 00259261 mov ebx, [0x0098E8E4]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025926A push esi
    Push(c, c.edi);  // 0025926B push edi
    if ((ua & ub) == 0) {  // 0025926C jnz 0x00259286
        c.ebx = c.ebx | 0x1u;  // 0025926E or ebx, 0x01
        c.edx = 0x833C88u;  // 00259271 mov edx, 0x833C88
        W32(0x98E8E4u, c.ebx);  // 00259276 mov [0x0098E8E4], ebx
        CallAt(c, 0x00292FE0, 0x00259281);  // 0025927C call 0x00292FE0
        W32(0x98E8E0u, c.eax);  // 00259281 mov [0x0098E8E0], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 00259289 jnz 0x002592A3
        c.ebx = c.ebx | 0x2u;  // 0025928B or ebx, 0x02
        c.edx = 0x83B648u;  // 0025928E mov edx, 0x83B648
        W32(0x98E8E4u, c.ebx);  // 00259293 mov [0x0098E8E4], ebx
        CallAt(c, 0x00292FE0, 0x0025929E);  // 00259299 call 0x00292FE0
        W32(0x98E8DCu, c.eax);  // 0025929E mov [0x0098E8DC], eax
    }
    c.esi = R32(c.esp + 0x10u);  // 002592A3 mov esi, [esp+0x10]
    c.edx = R32(0x98E8E0u);  // 002592A7 mov edx, [0x0098E8E0]
    c.edi = c.esi + 0x384u;  // 002592AD lea edi, [esi+0x384]
    Push(c, c.edi);  // 002592B3 push edi
    Push(c, 0x3F000000u);  // 002592B4 push 0x3F000000
    CallAt(c, 0x00249DA0, 0x002592BE);  // 002592B9 call 0x00249DA0
    c.edx = R32(0x98E8DCu);  // 002592BE mov edx, [0x0098E8DC]
    c.ebx = c.esi + 0x388u;  // 002592C4 lea ebx, [esi+0x388]
    Push(c, c.ebx);  // 002592CA push ebx
    Push(c, 0x0u);  // 002592CB push 0x00
    CallAt(c, 0x00249DA0, 0x002592D2);  // 002592CD call 0x00249DA0
    LoadSS(c, 0, R32(c.ebx));  // 002592D2 movss xmm0, dword ptr [ebx]
    c.esp = c.esp + 0x10u;  // 002592D6 add esp, 0x10
    if (!(c.xmm[0].f[0] >= F(c.edi))) goto loc_002592F7;  // 002592DC jb 0x002592F7
    LoadSS(c, 0, R32(c.edi));  // 002592DE movss xmm0, dword ptr [edi]
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002592F7;  // 002592E9 jb 0x002592F7
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);  // 002592EB subss xmm0, [0x0083EB90]
    W32(c.ebx, c.xmm[0].u[0]);  // 002592F3 movss [ebx], xmm0
loc_002592F7:
    c.ebx = R32(0x98E8E4u);  // 002592F7 mov ebx, [0x0098E8E4]
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 00259300 jnz 0x0025931A
        c.ebx = c.ebx | 0x4u;  // 00259302 or ebx, 0x04
        c.edx = 0x839C9Cu;  // 00259305 mov edx, 0x839C9C
        W32(0x98E8E4u, c.ebx);  // 0025930A mov [0x0098E8E4], ebx
        CallAt(c, 0x00292FE0, 0x00259315);  // 00259310 call 0x00292FE0
        W32(0x98E8D8u, c.eax);  // 00259315 mov [0x0098E8D8], eax
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 0025931D jnz 0x00259337
        c.ebx = c.ebx | 0x8u;  // 0025931F or ebx, 0x08
        c.edx = 0x839C90u;  // 00259322 mov edx, 0x839C90
        W32(0x98E8E4u, c.ebx);  // 00259327 mov [0x0098E8E4], ebx
        CallAt(c, 0x00292FE0, 0x00259332);  // 0025932D call 0x00292FE0
        W32(0x98E8D4u, c.eax);  // 00259332 mov [0x0098E8D4], eax
    }
    c.edx = R32(0x98E8D8u);  // 00259337 mov edx, [0x0098E8D8]
    c.edi = c.esi + 0x370u;  // 0025933D lea edi, [esi+0x370]
    Push(c, 0x0u);  // 00259343 push 0x00
    CallAt(c, 0x00249D40, 0x0025934A);  // 00259345 call 0x00249D40
    c.edx = R32(0x98E8D4u);  // 0025934A mov edx, [0x0098E8D4]
    c.edi = c.esi + 0x3B4u;  // 00259350 lea edi, [esi+0x3B4]
    Push(c, 0x0u);  // 00259356 push 0x00
    CallAt(c, 0x00249D40, 0x0025935D);  // 00259358 call 0x00249D40
    c.eax = 0x5u;  // 0025935D mov eax, 0x05
    c.esp = c.esp + 0x8u;  // 00259362 add esp, 0x08
    c.ebx = c.esi;  // 00259365 mov ebx, esi
    W32(c.esi + 0x350u, 0x7D00u);  // 00259367 mov dword ptr [esi+0x350], 0x7D00
    W32(c.esi + 0x29Cu, 0x1u);  // 00259371 mov dword ptr [esi+0x29C], 0x01
    W32(c.esi + 0x33Cu, 0xAu);  // 0025937B mov dword ptr [esi+0x33C], 0x0A
    W32(c.esi + 0x340u, c.eax);  // 00259385 mov [esi+0x340], eax
    W32(c.esi + 0x344u, c.eax);  // 0025938B mov [esi+0x344], eax
    CallAt(c, 0x00255150, 0x00259396);  // 00259391 call 0x00255150
    c.edi = c.esi;  // 00259396 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0025939D);  // 00259398 call 0x002D7FE0
    c.edi = Pop(c);  // 0025939D pop edi
    c.esi = Pop(c);  // 0025939E pop esi
    c.ebx = Pop(c);  // 0025939F pop ebx
    return Ret(c);  // 002593A0 ret
}

// SP_trigger_hurt (002593F0): spawn of trigger_hurt: trigger made, its sound and damage keys read
void SP_trigger_hurt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002593F0 push ebx
    Push(c, c.esi);  // 002593F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 002593F2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002593F6 push edi
    c.ebx = c.esi;  // 002593F7 mov ebx, esi
    CallAt(c, 0x00255150, 0x002593FE);  // 002593F9 call 0x00255150
    Push(c, 0x0u);  // 002593FE push 0x00
    Push(c, 0x1u);  // 00259400 push 0x01
    Push(c, 0xA0u);  // 00259402 push 0xA0
    Push(c, 0x839CB0u);  // 00259407 push 0x839CB0
    c.ebx = 0x40u;  // 0025940C mov ebx, 0x40
    CallAt(c, 0x002C39A0, 0x00259416);  // 00259411 call 0x002C39A0
    W8(c.esi + 0x295u, uint8_t((c.eax & 0xFF)));  // 00259416 mov byte ptr [esi+0x295], al
    SetLow8(c.eax, uint32_t(R8(0x98E8F0u)));  // 0025941C mov al, byte ptr [0x0098E8F0]
    c.ebx = 0x1u;  // 00259421 mov ebx, 0x01
    c.esp = c.esp + 0x10u;  // 00259426 add esp, 0x10
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {  // 0025942B jnz 0x00259448
        c.eax = R32(0x98E8F0u);  // 0025942D mov eax, [0x0098E8F0]
        c.eax = c.eax | c.ebx;  // 00259432 or eax, ebx
        c.edx = 0x83B060u;  // 00259434 mov edx, 0x83B060
        W32(0x98E8F0u, c.eax);  // 00259439 mov [0x0098E8F0], eax
        CallAt(c, 0x00292FE0, 0x00259443);  // 0025943E call 0x00292FE0
        W32(0x98E8ECu, c.eax);  // 00259443 mov [0x0098E8EC], eax
    }
    c.edx = R32(0x98E8ECu);  // 00259448 mov edx, [0x0098E8EC]
    c.edi = c.esi + 0x358u;  // 0025944E lea edi, [esi+0x358]
    Push(c, 0x32u);  // 00259454 push 0x32
    CallAt(c, 0x00249D40, 0x0025945B);  // 00259456 call 0x00249D40
    c.eax = R32(c.edi);  // 0025945B mov eax, [edi]
    c.esp = c.esp + 0x4u;  // 0025945D add esp, 0x04
    if (c.eax == 0) {  // 00259462 jnz 0x0025946A
        W32(c.edi, 0x32u);  // 00259464 mov dword ptr [edi], 0x32
    }
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = (c.ebx & 0xFF);
    W32(c.esi + 0x134u, 0x405C0008u);  // 00259470 mov dword ptr [esi+0x134], 0x405C0008
    W32(c.esi + 0x33Cu, c.ebx);  // 0025947A mov [esi+0x33C], ebx
    if ((ua & ub) == 0) {  // 00259480 jnz 0x0025948C
        W32(c.esi + 0x338u, 0x3u);  // 00259482 mov dword ptr [esi+0x338], 0x03
    }
    SetLow8(c.ecx, uint32_t(R8(0x98E8F0u)));  // 0025948C mov cl, byte ptr [0x0098E8F0]
    c.eax = 0x2u;  // 00259492 mov eax, 0x02
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 00259499 jnz 0x002594B8
        c.ecx = R32(0x98E8F0u);  // 0025949B mov ecx, [0x0098E8F0]
        c.ecx = c.ecx | c.eax;  // 002594A1 or ecx, eax
        c.edx = 0x839CA8u;  // 002594A3 mov edx, 0x839CA8
        W32(0x98E8F0u, c.ecx);  // 002594A8 mov [0x0098E8F0], ecx
        CallAt(c, 0x00292FE0, 0x002594B3);  // 002594AE call 0x00292FE0
        W32(0x98E8E8u, c.eax);  // 002594B3 mov [0x0098E8E8], eax
    }
    c.edx = R32(0x98E8E8u);  // 002594B8 mov edx, [0x0098E8E8]
    c.eax = c.esp + 0x10u;  // 002594BE lea eax, [esp+0x10]
    Push(c, c.eax);  // 002594C2 push eax
    Push(c, 0x0u);  // 002594C3 push 0x00
    CallAt(c, 0x00249DA0, 0x002594CA);  // 002594C5 call 0x00249DA0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002594CA movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0x8u;  // 002594D0 add esp, 0x08
    c.edi = Pop(c);  // 002594D3 pop edi
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);  // 002594D4 movss [esi+0x38C], xmm0
    c.esi = Pop(c);  // 002594DC pop esi
    c.ebx = Pop(c);  // 002594DD pop ebx
    return Ret(c);  // 002594DE ret
}

// SP_trigger_multiple (00259530): spawn of trigger_multiple: wait and random keys read, trigger made and linked
void SP_trigger_multiple(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00259530 push ebx
    c.ebx = R32(0x98E8FCu);  // 00259531 mov ebx, [0x0098E8FC]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0025953A push esi
    Push(c, c.edi);  // 0025953B push edi
    if ((ua & ub) == 0) {  // 0025953C jnz 0x00259556
        c.ebx = c.ebx | 0x1u;  // 0025953E or ebx, 0x01
        c.edx = 0x833C88u;  // 00259541 mov edx, 0x833C88
        W32(0x98E8FCu, c.ebx);  // 00259546 mov [0x0098E8FC], ebx
        CallAt(c, 0x00292FE0, 0x00259551);  // 0025954C call 0x00292FE0
        W32(0x98E8F8u, c.eax);  // 00259551 mov [0x0098E8F8], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 00259559 jnz 0x00259573
        c.ebx = c.ebx | 0x2u;  // 0025955B or ebx, 0x02
        c.edx = 0x83B648u;  // 0025955E mov edx, 0x83B648
        W32(0x98E8FCu, c.ebx);  // 00259563 mov [0x0098E8FC], ebx
        CallAt(c, 0x00292FE0, 0x0025956E);  // 00259569 call 0x00292FE0
        W32(0x98E8F4u, c.eax);  // 0025956E mov [0x0098E8F4], eax
    }
    c.edi = R32(c.esp + 0x10u);  // 00259573 mov edi, [esp+0x10]
    c.edx = R32(0x98E8F8u);  // 00259577 mov edx, [0x0098E8F8]
    c.esi = c.edi + 0x384u;  // 0025957D lea esi, [edi+0x384]
    Push(c, c.esi);  // 00259583 push esi
    Push(c, 0x3F000000u);  // 00259584 push 0x3F000000
    CallAt(c, 0x00249DA0, 0x0025958E);  // 00259589 call 0x00249DA0
    c.edx = R32(0x98E8F4u);  // 0025958E mov edx, [0x0098E8F4]
    c.ebx = c.edi + 0x388u;  // 00259594 lea ebx, [edi+0x388]
    Push(c, c.ebx);  // 0025959A push ebx
    Push(c, 0x0u);  // 0025959B push 0x00
    CallAt(c, 0x00249DA0, 0x002595A2);  // 0025959D call 0x00249DA0
    LoadSS(c, 0, R32(c.ebx));  // 002595A2 movss xmm0, dword ptr [ebx]
    c.esp = c.esp + 0x10u;  // 002595A6 add esp, 0x10
    if (!(c.xmm[0].f[0] >= F(c.esi))) goto loc_002595C7;  // 002595AC jb 0x002595C7
    LoadSS(c, 0, R32(c.esi));  // 002595AE movss xmm0, dword ptr [esi]
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_002595C7;  // 002595B9 jb 0x002595C7
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);  // 002595BB subss xmm0, [0x0083EB90]
    W32(c.ebx, c.xmm[0].u[0]);  // 002595C3 movss [ebx], xmm0
loc_002595C7:
    c.eax = 0x9u;  // 002595C7 mov eax, 0x09
    c.ebx = c.edi;  // 002595CC mov ebx, edi
    W32(c.edi + 0x338u, c.eax);  // 002595CE mov [edi+0x338], eax
    W32(c.edi + 0x33Cu, c.eax);  // 002595D4 mov [edi+0x33C], eax
    CallAt(c, 0x00255150, 0x002595DF);  // 002595DA call 0x00255150
    c.eax = c.edi;  // 002595DF mov eax, edi
    CallAt(c, 0x002482F0, 0x002595E6);  // 002595E1 call 0x002482F0
    CallAt(c, 0x002D7FE0, 0x002595EB);  // 002595E6 call 0x002D7FE0
    c.edi = Pop(c);  // 002595EB pop edi
    c.esi = Pop(c);  // 002595EC pop esi
    c.ebx = Pop(c);  // 002595ED pop ebx
    return Ret(c);  // 002595EE ret
}

// Z_FreeThunk_278EA0 (00278EA0): Z_Free of eax
void Z_FreeThunk_278EA0(X86Context& c) {
    Push(c, c.eax);  // 00278EA0 push eax
    CallAt(c, 0x000428D0, 0x00278EA6);  // 00278EA1 call 0x000428D0
    c.ecx = Pop(c);  // 00278EA6 pop ecx
    return Ret(c);  // 00278EA7 ret
}

// Mem_AllocZeroed_278EB0 (00278EB0): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_278EB0(X86Context& c) {
    Push(c, c.esi);  // 00278EB0 push esi
    Push(c, c.edi);  // 00278EB1 push edi
    CallAt(c, 0x00042C10, 0x00278EB7);  // 00278EB2 call 0x00042C10
    Push(c, c.edi);  // 00278EB7 push edi
    c.esi = c.eax;  // 00278EB8 mov esi, eax
    Push(c, 0x0u);  // 00278EBA push 0x00
    Push(c, c.esi);  // 00278EBC push esi
    CallAt(c, 0x002971A0, 0x00278EC2);  // 00278EBD call 0x002971A0
    c.esp = c.esp + 0x10u;  // 00278EC2 add esp, 0x10
    c.eax = c.esi;  // 00278EC5 mov eax, esi
    c.esi = Pop(c);  // 00278EC7 pop esi
    return Ret(c);  // 00278EC8 ret
}

// Com_SetBit0Field50 (00296CE0): bit 0 of the word at eax+0x50 set (in: EAX)
void Com_SetBit0Field50(X86Context& c) {
    W32(c.eax + 0x50u, R32(c.eax + 0x50u) | 0x1u);  // 00296CE0 or dword ptr [eax+0x50], 0x01
    return Ret(c);  // 00296CE4 ret
}

// Cvar_Update (00296EC0)
// Cvar_Update: a vmCvar (its handle +0, modification count +4, value text +0x10, the float and int values +8 and +0xc)
// brought up to date from its cvar (the 44-byte records at 0x00940a10): nothing when the count matches or the cvar
// has no string; an error for a handle past 0x009476f8 and for a value of more than 127 characters (Com_Error
// 0x002938f0), then the value copied (Q_strncpyz 0x001eed80, 127 at most, the last byte cleared) with the cvar's
// float and int values. eax, ecx and edx as the game leaves them
void Cvar_Update(X86Context& c) {
    c.eax = R32(c.ebx);  // 00296EC0 mov eax, [ebx]
    if (c.eax >= R32(0x9476F8u)) {  // 00296EC8 jb 0x00296ED9
        Push(c, 0x837AD8u);  // 00296ECA push 0x837AD8
        Push(c, 0x1u);  // 00296ECF push 0x01
        CallAt(c, 0x002938F0, 0x00296ED6);  // 00296ED1 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00296ED6 add esp, 0x08
    }
    c.ecx = R32(c.ebx + 0x4u);  // 00296ED9 mov ecx, [ebx+0x04]
    Push(c, c.esi);  // 00296EDC push esi
    c.esi = R32(c.ebx);  // 00296EDD mov esi, [ebx]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 00296EDF imul esi, esi, 0x2C
    c.esi = c.esi + 0x940A10u;  // 00296EE2 add esi, 0x940A10
    c.eax = R32(c.esi + 0x18u);  // 00296EE8 mov eax, [esi+0x18]
    if (c.eax == c.ecx) goto loc_00296F5A;  // 00296EED jz 0x00296F5A
    c.ecx = R32(c.esi + 0x4u);  // 00296EEF mov ecx, [esi+0x04]
    if (c.ecx == 0) goto loc_00296F5A;  // 00296EF4 jz 0x00296F5A
    W32(c.ebx + 0x4u, c.eax);  // 00296EF6 mov [ebx+0x04], eax
    c.ecx = R32(c.esi + 0x4u);  // 00296EF9 mov ecx, [esi+0x04]
    c.eax = c.ecx;  // 00296EFC mov eax, ecx
    Push(c, c.edi);  // 00296EFE push edi
    c.edi = c.eax + 0x1u;  // 00296EFF lea edi, [eax+0x01]
loc_00296F02:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00296F02 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00296F04 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_00296F02;  // 00296F07 jnz 0x00296F02
    c.eax = c.eax - c.edi;  // 00296F09 sub eax, edi
    c.eax = c.eax + 1u;  // 00296F0B inc eax
    if (c.eax <= 0x80u) goto loc_00296F37;  // 00296F11 jbe 0x00296F37
    c.eax = c.ecx;  // 00296F13 mov eax, ecx
    c.edi = c.eax + 0x1u;  // 00296F15 lea edi, [eax+0x01]
loc_00296F18:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00296F18 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00296F1A inc eax
    if ((c.edx & 0xFF) != 0) goto loc_00296F18;  // 00296F1D jnz 0x00296F18
    Push(c, 0x80u);  // 00296F1F push 0x80
    c.eax = c.eax - c.edi;  // 00296F24 sub eax, edi
    Push(c, c.eax);  // 00296F26 push eax
    Push(c, c.ecx);  // 00296F27 push ecx
    Push(c, 0x837A98u);  // 00296F28 push 0x837A98
    Push(c, 0x1u);  // 00296F2D push 0x01
    CallAt(c, 0x002938F0, 0x00296F34);  // 00296F2F call 0x002938F0
    c.esp = c.esp + 0x14u;  // 00296F34 add esp, 0x14
loc_00296F37:
    c.ecx = R32(c.esi + 0x4u);  // 00296F37 mov ecx, [esi+0x04]
    Push(c, 0x7Fu);  // 00296F3A push 0x7F
    Push(c, c.ecx);  // 00296F3C push ecx
    c.edi = c.ebx + 0x10u;  // 00296F3D lea edi, [ebx+0x10]
    Push(c, c.edi);  // 00296F40 push edi
    CallAt(c, 0x001EED80, 0x00296F46);  // 00296F41 call 0x001EED80
    W8(c.edi + 0x7Fu, uint8_t(0x0u));  // 00296F46 mov byte ptr [edi+0x7F], 0x00
    c.edx = R32(c.esi + 0x1Cu);  // 00296F4A mov edx, [esi+0x1C]
    W32(c.ebx + 0x8u, c.edx);  // 00296F4D mov [ebx+0x08], edx
    c.eax = R32(c.esi + 0x20u);  // 00296F50 mov eax, [esi+0x20]
    c.esp = c.esp + 0xCu;  // 00296F53 add esp, 0x0C
    W32(c.ebx + 0xCu, c.eax);  // 00296F56 mov [ebx+0x0C], eax
    c.edi = Pop(c);  // 00296F59 pop edi
loc_00296F5A:
    c.esi = Pop(c);  // 00296F5A pop esi
    return Ret(c);  // 00296F5B ret
}

// generateHashValue (00296F60)
// generateHashValue: a cvar name's hash: each character made lower case times 0x77 plus its place, summed, the low 8
// bits (an error, Com_Error 0x002938f0, for no name)
void generateHashValue(X86Context& c) {
    Push(c, c.ebx);  // 00296F60 push ebx
    Push(c, c.esi);  // 00296F61 push esi
    c.esi = c.eax;  // 00296F62 mov esi, eax
    if (c.esi == 0) {  // 00296F66 jnz 0x00296F77
        Push(c, 0x837B5Cu);  // 00296F68 push 0x837B5C
        Push(c, 0x1u);  // 00296F6D push 0x01
        CallAt(c, 0x002938F0, 0x00296F74);  // 00296F6F call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00296F74 add esp, 0x08
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00296F77 mov al, byte ptr [esi]
    c.ebx = 0u;  // 00296F79 xor ebx, ebx
    if ((c.eax & 0xFF) == 0) goto loc_00296FA4;  // 00296F7D jz 0x00296FA4
    Push(c, c.edi);  // 00296F7F push edi
    c.edi = 0x77u;  // 00296F80 mov edi, 0x77
    c.edi = c.edi - c.esi;  // 00296F85 sub edi, esi
loc_00296F87:
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00296F87 movsx eax, al
    Push(c, c.eax);  // 00296F8A push eax
    CallAt(c, 0x001EED48, 0x00296F90);  // 00296F8B call 0x001EED48
    c.ecx = c.edi + c.esi * 1;  // 00296F90 lea ecx, [edi+esi*1]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 00296F93 imul eax, ecx
    c.ebx = c.ebx + c.eax;  // 00296F96 add ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 00296F98 mov al, byte ptr [esi+0x01]
    c.esp = c.esp + 0x4u;  // 00296F9B add esp, 0x04
    c.esi = c.esi + 1u;  // 00296F9E inc esi
    if ((c.eax & 0xFF) != 0) goto loc_00296F87;  // 00296FA1 jnz 0x00296F87
    c.edi = Pop(c);  // 00296FA3 pop edi
loc_00296FA4:
    c.eax = c.ebx;  // 00296FA4 mov eax, ebx
    c.esi = Pop(c);  // 00296FA6 pop esi
    c.eax = c.eax & 0xFFu;  // 00296FA7 and eax, 0xFF
    c.ebx = Pop(c);  // 00296FAC pop ebx
    return Ret(c);  // 00296FAD ret
}

// Com_FreeOwnedBuffer (00296FB0): when eax owns the buffer (0x95F5A0) and the argument is 0, the buffer at 0x95F59C
// freed and both cleared (in: EAX)
void Com_FreeOwnedBuffer(X86Context& c) {
    if (c.eax == R32(0x95F5A0u)) {  // 00296FB6 jnz 0x00296FE3
        c.eax = R32(c.esp + 0x4u);  // 00296FB8 mov eax, [esp+0x04]
        if (c.eax == 0) {  // 00296FBE jnz 0x00296FD9
            c.ecx = R32(0x95F59Cu);  // 00296FC0 mov ecx, [0x0095F59C]
            Push(c, c.ecx);  // 00296FC6 push ecx
            CallAt(c, 0x000428D0, 0x00296FCC);  // 00296FC7 call 0x000428D0
            c.esp = c.esp + 0x4u;  // 00296FCC add esp, 0x04
            W32(0x95F59Cu, 0x0u);  // 00296FCF mov dword ptr [0x0095F59C], 0x00
        }
        W32(0x95F5A0u, 0x0u);  // 00296FD9 mov dword ptr [0x0095F5A0], 0x00
    }
    return Ret(c);  // 00296FE3 ret
}

// Hunk_AllocShared (00296FF0): the one shared hunk block (0x95F59C) handed to a new user (the argument, kept at
// 0x95F5A0, the old user stored at ebx): made the first time (Z_Malloc of eax bytes, "hunk", common.cpp line 0xCF4)
// and zeroed; 0 for a size not above 0 (in: EAX, EBX)
void Hunk_AllocShared(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00296FF0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00296FF1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00296FF5 push esi
    c.esi = c.eax;  // 00296FF6 mov esi, eax
    if (int32_t(c.esi) <= 0) {  // 00296FFA jnle 0x00297001
        c.esi = Pop(c);  // 00296FFC pop esi
        c.eax = 0u;  // 00296FFD xor eax, eax
        c.ebp = Pop(c);  // 00296FFF pop ebp
        return Ret(c);  // 00297000 ret
    }
    c.edx = R32(0x95F59Cu);  // 00297001 mov edx, [0x0095F59C]
    if (c.edx != 0) {  // 00297009 jz 0x00297021
        c.eax = R32(0x95F5A0u);  // 0029700B mov eax, [0x0095F5A0]
        ua = c.eax;
        W32(c.ebx, c.eax);  // 00297012 mov [ebx], eax
        if (ua != 0) goto loc_00297061;  // 00297014 jnz 0x00297061
        c.esi = Pop(c);  // 00297016 pop esi
        W32(0x95F5A0u, c.ebp);  // 00297017 mov [0x0095F5A0], ebp
        c.eax = c.edx;  // 0029701D mov eax, edx
        c.ebp = Pop(c);  // 0029701F pop ebp
        return Ret(c);  // 00297020 ret
    }
    Push(c, c.edi);  // 00297021 push edi
    Push(c, 0xCF4u);  // 00297022 push 0xCF4
    Push(c, 0x837B7Cu);  // 00297027 push 0x837B7C
    Push(c, 0x83534Cu);  // 0029702C push 0x83534C
    Push(c, c.esi);  // 00297031 push esi
    CallAt(c, 0x00042C20, 0x00297037);  // 00297032 call 0x00042C20
    c.edx = c.eax;  // 00297037 mov edx, eax
    c.ecx = c.esi;  // 00297039 mov ecx, esi
    c.ecx = c.ecx >> 2u;  // 0029703B shr ecx, 0x02
    c.eax = 0u;  // 0029703E xor eax, eax
    c.edi = c.edx;  // 00297040 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 00297042 rep stosd
    c.esp = c.esp + 0x10u;  // 00297044 add esp, 0x10
    c.ecx = c.esi;  // 00297047 mov ecx, esi
    c.ecx = c.ecx & 0x3u;  // 00297049 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 0029704C rep stosb
    W32(0x95F59Cu, c.edx);  // 0029704E mov [0x0095F59C], edx
    W32(c.ebx, 0x0u);  // 00297054 mov dword ptr [ebx], 0x00
    c.edi = Pop(c);  // 0029705A pop edi
    W32(0x95F5A0u, c.ebp);  // 0029705B mov [0x0095F5A0], ebp
loc_00297061:
    c.esi = Pop(c);  // 00297061 pop esi
    c.eax = c.edx;  // 00297062 mov eax, edx
    c.ebp = Pop(c);  // 00297064 pop ebp
    return Ret(c);  // 00297065 ret
}

// Z_MallocDebug_297070 (00297070): Z_MallocDebug of eax bytes (line 0xCC5)
void Z_MallocDebug_297070(X86Context& c) {
    Push(c, 0xCC5u);  // 00297070 push 0xCC5
    Push(c, 0x837B7Cu);  // 00297075 push 0x837B7C
    Push(c, 0x83534Cu);  // 0029707A push 0x83534C
    Push(c, c.eax);  // 0029707F push eax
    CallAt(c, 0x00042C20, 0x00297085);  // 00297080 call 0x00042C20
    c.esp = c.esp + 0x10u;  // 00297085 add esp, 0x10
    return Ret(c);  // 00297088 ret
}

// Com_ErrorTest_f (00297090): the error test command: a drop error with developer above 1, else a fatal error
void Com_ErrorTest_f(X86Context& c) {
    if (int32_t(R32(0x934248u)) > int32_t(0x1u)) {  // 00297097 jle 0x002970A9
        Push(c, 0x837D08u);  // 00297099 push 0x837D08
        Push(c, 0x1u);  // 0029709E push 0x01
        CallAt(c, 0x002938F0, 0x002970A5);  // 002970A0 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002970A5 add esp, 0x08
        return Ret(c);  // 002970A8 ret
    }
    Push(c, 0x837CF0u);  // 002970A9 push 0x837CF0
    Push(c, 0x0u);  // 002970AE push 0x00
    CallAt(c, 0x002938F0, 0x002970B5);  // 002970B0 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002970B5 add esp, 0x08
    return Ret(c);  // 002970B8 ret
}

// Com_AddStartupCommands (002970C0)
// Com_AddStartupCommands: every console line that is not empty added to the command buffer with a newline (each
// part only when it fits); returns whether any of them is not a "set" line. ecx and edx as the game leaves them
void Com_AddStartupCommands(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002970C0 sub esp, 0x08
    c.ecx = R32(0x9403E0u);  // 002970C3 mov ecx, [0x009403E0]
    Push(c, c.edi);  // 002970C9 push edi
    c.eax = 0u;  // 002970CA xor eax, eax
    c.edi = 0u;  // 002970CC xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x8u, c.eax);  // 002970D0 mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.edi);  // 002970D4 mov [esp+0x04], edi
    if (int32_t(ua) <= 0) goto loc_00297194;  // 002970D8 jle 0x00297194
    Push(c, c.ebx);  // 002970DE push ebx
    Push(c, c.ebp);  // 002970DF push ebp
    Push(c, c.esi);  // 002970E0 push esi
loc_002970E1:
    c.eax = R32(c.edi * 4 + 0x93FCF8u);  // 002970E1 mov eax, [edi*4+0x93FCF8]
    if (c.eax == 0) goto loc_0029717B;  // 002970EA jz 0x0029717B
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029717B;  // 002970F3 jz 0x0029717B
    Push(c, 0x3u);  // 002970F9 push 0x03
    Push(c, 0x837D70u);  // 002970FB push 0x837D70
    Push(c, c.eax);  // 00297100 push eax
    CallAt(c, 0x000441C0, 0x00297106);  // 00297101 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00297106 add esp, 0x0C
    if (c.eax != 0) {  // 0029710B jz 0x00297115
        W32(c.esp + 0x14u, 0x1u);  // 0029710D mov dword ptr [esp+0x14], 0x01
    }
    c.esi = R32(c.edi * 4 + 0x93FCF8u);  // 00297115 mov esi, [edi*4+0x93FCF8]
    c.eax = c.esi;  // 0029711C mov eax, esi
    c.edx = c.eax + 0x1u;  // 0029711E lea edx, [eax+0x01]
loc_00297121:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00297121 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00297123 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00297121;  // 00297126 jnz 0x00297121
    c.ecx = R32(0x93532Cu);  // 00297128 mov ecx, [0x0093532C]
    c.ebp = R32(0x935328u);  // 0029712E mov ebp, [0x00935328]
    c.eax = c.eax - c.edx;  // 00297134 sub eax, edx
    c.edx = R32(0x935330u);  // 00297136 mov edx, [0x00935330]
    c.ebx = c.edx + c.eax * 1;  // 0029713C lea ebx, [edx+eax*1]
    if (int32_t(c.ebx) < int32_t(c.ecx)) {  // 00297141 jnl 0x00297160
        c.ecx = c.eax;  // 00297143 mov ecx, eax
        c.ecx = c.ecx >> 2u;  // 00297145 shr ecx, 0x02
        c.edi = c.edx + c.ebp * 1;  // 00297148 lea edi, [edx+ebp*1]
        x86_rep_movs(c, kernel::g_base, 4);  // 0029714B rep movsd
        c.ecx = c.eax;  // 0029714D mov ecx, eax
        c.ecx = c.ecx & 0x3u;  // 0029714F and ecx, 0x03
        c.edx = c.ebx;  // 00297152 mov edx, ebx
        x86_rep_movs(c, kernel::g_base, 1);  // 00297154 rep movsb
        c.edi = R32(c.esp + 0x10u);  // 00297156 mov edi, [esp+0x10]
        W32(0x935330u, c.edx);  // 0029715A mov [0x00935330], edx
    }
    c.ecx = R32(0x93532Cu);  // 00297160 mov ecx, [0x0093532C]
    c.eax = c.edx + 0x1u;  // 00297166 lea eax, [edx+0x01]
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0029717B;  // 0029716B jnl 0x0029717B
    SetLow8(c.ecx, uint32_t(R8(0x82D288u)));  // 0029716D mov cl, byte ptr [0x0082D288]
    W8(c.edx + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 00297173 mov byte ptr [edx+ebp*1], cl
    W32(0x935330u, c.eax);  // 00297176 mov [0x00935330], eax
loc_0029717B:
    c.eax = R32(0x9403E0u);  // 0029717B mov eax, [0x009403E0]
    c.edi = c.edi + 1u;  // 00297180 inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00297183 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002970E1;  // 00297187 jl 0x002970E1
    c.eax = R32(c.esp + 0x14u);  // 0029718D mov eax, [esp+0x14]
    c.esi = Pop(c);  // 00297191 pop esi
    c.ebp = Pop(c);  // 00297192 pop ebp
    c.ebx = Pop(c);  // 00297193 pop ebx
loc_00297194:
    c.edi = Pop(c);  // 00297194 pop edi
    c.esp = c.esp + 0x8u;  // 00297195 add esp, 0x08
    return Ret(c);  // 00297198 ret
}

// Com_Memset (002971A0)
// Com_Memset: count bytes at dest set to value's low byte: under 8 bytes by a word, half word and byte; else by
// Com_Memset32 with value spread over a word (value << 8 | value, then that | itself << 16, from the whole word
// passed), then the last 1 to 3 bytes. Returns, with ecx and edx, what the game leaves
void Com_Memset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002971A0 push ebp
    c.ebp = c.esp;  // 002971A1 mov ebp, esp
    Push(c, c.ecx);  // 002971A3 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 002971A4 mov ecx, [ebp+0x10]
    ua = c.ecx; ub = 0x8u;
    c.edx = R32(c.ebp + 0xCu);  // 002971AA mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 002971AD push ebx
    if (ua < ub) {  // 002971AE jnb 0x002971EF
        c.edx = R32(c.ebp + 0x8u);  // 002971B0 mov edx, [ebp+0x08]
        c.eax = R32(c.ebp + 0xCu);  // 002971B3 mov eax, [ebp+0x0C]
        SetHigh8(c.eax, (c.eax & 0xFF));  // 002971B6 mov ah, al
        c.ebx = c.eax;  // 002971B8 mov ebx, eax
        c.ebx = c.ebx & 0xFFFFu;  // 002971BA and ebx, 0xFFFF
        c.eax = c.eax << 16u;  // 002971C0 shl eax, 0x10
        c.eax = c.eax + c.ebx;  // 002971C3 add eax, ebx
        c.ecx = R32(c.ebp + 0x10u);  // 002971C5 mov ecx, [ebp+0x10]
        if (int32_t(c.ecx) >= int32_t(0x4u)) {  // 002971CB jl 0x002971D5
            W32(c.edx, c.eax);  // 002971CD mov [edx], eax
            c.edx = c.edx + 0x4u;  // 002971CF add edx, 0x04
            c.ecx = c.ecx - 0x4u;  // 002971D2 sub ecx, 0x04
        }
        if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 002971D8 jl 0x002971E3
            W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 002971DA mov word ptr [edx], ax
            c.edx = c.edx + 0x2u;  // 002971DD add edx, 0x02
            c.ecx = c.ecx - 0x2u;  // 002971E0 sub ecx, 0x02
        }
        if (c.ecx != 0x0u) {  // 002971E6 jz 0x002971EA
            W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002971E8 mov byte ptr [edx], al
        }
        c.ebx = Pop(c);  // 002971EA pop ebx
        c.esp = c.ebp;  // 002971EB mov esp, ebp
        c.ebp = Pop(c);  // 002971ED pop ebp
        return Ret(c);  // 002971EE ret
    }
    c.eax = c.edx;  // 002971EF mov eax, edx
    c.eax = c.eax << 8u;  // 002971F1 shl eax, 0x08
    c.eax = c.eax | c.edx;  // 002971F4 or eax, edx
    c.edx = c.eax;  // 002971F6 mov edx, eax
    c.edx = c.edx << 16u;  // 002971F8 shl edx, 0x10
    c.eax = c.eax | c.edx;  // 002971FB or eax, edx
    c.ecx = c.ecx >> 2u;  // 002971FD shr ecx, 0x02
    Push(c, c.ecx);  // 00297200 push ecx
    Push(c, c.eax);  // 00297201 push eax
    W32(c.ebp - 0x4u, c.eax);  // 00297202 mov [ebp-0x04], eax
    c.eax = R32(c.ebp + 0x8u);  // 00297205 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 00297208 push eax
    CallAt(c, 0x00293BE0, 0x0029720E);  // 00297209 call 0x00293BE0
    c.esp = c.esp + 0xCu;  // 0029720E add esp, 0x0C
    c.ecx = R32(c.ebp + 0x10u);  // 00297211 mov ecx, [ebp+0x10]
    c.eax = c.ecx;  // 00297214 mov eax, ecx
    c.ecx = c.ecx & 0x3u;  // 00297216 and ecx, 0x03
    if (c.ecx == 0) goto loc_0029723F;  // 00297219 jz 0x0029723F
    c.eax = c.eax & 0xFFFFFFFCu;  // 0029721B and eax, 0xFFFFFFFC
    c.ebx = R32(c.ebp + 0x8u);  // 0029721E mov ebx, [ebp+0x08]
    c.ebx = c.ebx + c.eax;  // 00297221 add ebx, eax
    c.eax = R32(c.ebp - 0x4u);  // 00297223 mov eax, [ebp-0x04]
    if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 00297229 jl 0x00297238
        W16(c.ebx, uint16_t((c.eax & 0xFFFF)));  // 0029722B mov word ptr [ebx], ax
        if (c.ecx == 0x2u) goto loc_0029723F;  // 00297231 jz 0x0029723F
        W8(c.ebx + 0x2u, uint8_t((c.eax & 0xFF)));  // 00297233 mov byte ptr [ebx+0x02], al
        goto loc_0029723F;  // 00297236 jmp 0x0029723F
    }
    if (c.ecx == 0x0u) goto loc_0029723F;  // 0029723B jz 0x0029723F
    W8(c.ebx, uint8_t((c.eax & 0xFF)));  // 0029723D mov byte ptr [ebx], al
loc_0029723F:
    c.ebx = Pop(c);  // 0029723F pop ebx
    c.esp = c.ebp;  // 00297240 mov esp, ebp
    c.ebp = Pop(c);  // 00297242 pop ebp
    return Ret(c);  // 00297243 ret
}

// Mem_AllocZeroed_297250 (00297250): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_297250(X86Context& c) {
    Push(c, c.esi);  // 00297250 push esi
    Push(c, c.edi);  // 00297251 push edi
    CallAt(c, 0x00042C10, 0x00297257);  // 00297252 call 0x00042C10
    Push(c, c.edi);  // 00297257 push edi
    c.esi = c.eax;  // 00297258 mov esi, eax
    Push(c, 0x0u);  // 0029725A push 0x00
    Push(c, c.esi);  // 0029725C push esi
    CallAt(c, 0x002971A0, 0x00297262);  // 0029725D call 0x002971A0
    c.esp = c.esp + 0x10u;  // 00297262 add esp, 0x10
    c.eax = c.esi;  // 00297265 mov eax, esi
    c.esi = Pop(c);  // 00297267 pop esi
    return Ret(c);  // 00297268 ret
}

// Z_FreeThunk_297270 (00297270): Z_Free of eax
void Z_FreeThunk_297270(X86Context& c) {
    Push(c, c.eax);  // 00297270 push eax
    CallAt(c, 0x000428D0, 0x00297276);  // 00297271 call 0x000428D0
    c.ecx = Pop(c);  // 00297276 pop ecx
    return Ret(c);  // 00297277 ret
}

// Q_fmod (002974A0)
// Q_fmod: a - b wrapped into [-180, 180] (the raw difference kept in a's stack slot); xmm0 the answer, xmm1 360 and
// xmm2 -180
void Q_fmod(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 002974A0 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002974A4 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 002974A8 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x002974B3);  // 002974AE call 0x0033ACDA
    FstpF(c, c.esp + 0x4u);  // 002974B3 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002974B7 fld [esp+0x04]
    LoadSS(c, 1, R32(0x83EBCCu));  // 002974BB movss xmm1, dword ptr [0x0083EBCC]
    FstpF(c, c.esp + 0x4u);  // 002974C3 fstp [esp+0x04]
    x87_push(c, double(F(0x83EB60u)));  // 002974C7 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002974CD movss xmm0, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002974D3 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002974D7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002974D9 fstp st0
    if (da > db) {  // 002974DB jbe 0x002974E1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002974DD subss xmm0, xmm1
    }
    LoadSS(c, 2, R32(0x83EBD0u));  // 002974E1 movss xmm2, dword ptr [0x0083EBD0]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002974EC jbe 0x002974F2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002974EE addss xmm0, xmm1
    }
    return Ret(c);  // 002974F2 ret
}

// Rand_NextFloat (00297930): the seed at ecx advanced (times 0x10DCD plus 1) and its low 16 bits over 65536 in xmm0
// (in: ECX)
void Rand_NextFloat(X86Context& c) {
    c.eax = R32(c.ecx);  // 00297930 mov eax, [ecx]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));  // 00297932 imul eax, eax, 0x10DCD
    c.eax = c.eax + 1u;  // 00297938 inc eax
    W32(c.ecx, c.eax);  // 00297939 mov [ecx], eax
    c.eax = c.eax & 0xFFFFu;  // 0029793B and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00297940 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB40u);  // 00297944 divss xmm0, [0x0083EB40]
    return Ret(c);  // 0029794C ret
}

// FS_FreePackList (00297950)
// FS_FreePackList: each pack of the list freed with its hash table at +0x8c, following +0x90
void FS_FreePackList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00297950 push esi
    c.esi = c.eax;  // 00297951 mov esi, eax
    if (c.esi == 0) goto loc_00297982;  // 00297955 jz 0x00297982
    Push(c, c.edi);  // 00297957 push edi
    goto loc_00297960;  // 00297958 jmp 0x00297960
loc_00297960:
    c.eax = R32(c.esi + 0x8Cu);  // 00297960 mov eax, [esi+0x8C]
    c.edi = R32(c.esi + 0x90u);  // 00297966 mov edi, [esi+0x90]
    Push(c, c.eax);  // 0029796C push eax
    CallAt(c, 0x000428D0, 0x00297972);  // 0029796D call 0x000428D0
    Push(c, c.esi);  // 00297972 push esi
    CallAt(c, 0x000428D0, 0x00297978);  // 00297973 call 0x000428D0
    c.esp = c.esp + 0x8u;  // 00297978 add esp, 0x08
    ua = c.edi;
    c.esi = c.edi;  // 0029797D mov esi, edi
    if (ua != 0) goto loc_00297960;  // 0029797F jnz 0x00297960
    c.edi = Pop(c);  // 00297981 pop edi
loc_00297982:
    c.esi = Pop(c);  // 00297982 pop esi
    return Ret(c);  // 00297983 ret
}

// FS_BuildOSPath (00297EF0)
// FS_BuildOSPath: game, base and qpath joined into out as "game/base/qpath" (a missing or empty base read as "", and
// then left out with its slash), every slash after game turned into a backslash. A path of 0x80 characters or more
// is an error (Com_Error 0, 0x008380a8), or with quiet an empty out. ecx comes back as qpath's length (the game keeps
// it in the slot it saved ecx in); eax and edx as the game leaves them
void FS_BuildOSPath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00297EF0 push ecx
    Push(c, c.ebx);  // 00297EF1 push ebx
    Push(c, c.ebp);  // 00297EF2 push ebp
    Push(c, c.esi);  // 00297EF3 push esi
    c.ebx = c.eax;  // 00297EF4 mov ebx, eax
    ua = c.ebx;
    Push(c, c.edi);  // 00297EF8 push edi
    c.esi = c.ecx;  // 00297EF9 mov esi, ecx
    if (ua != 0) {  // 00297EFB jz 0x00297F02
        if (uint32_t(R8(c.ebx)) != 0x0u) goto loc_00297F07;  // 00297F00 jnz 0x00297F07
    }
    c.ebx = 0x93FC30u;  // 00297F02 mov ebx, 0x93FC30
loc_00297F07:
    c.eax = c.esi;  // 00297F07 mov eax, esi
    c.edx = c.eax + 0x1u;  // 00297F09 lea edx, [eax+0x01]
    // 00297F0C lea esp, [esp] (filler)
loc_00297F10:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00297F10 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00297F12 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00297F10;  // 00297F15 jnz 0x00297F10
    c.eax = c.eax - c.edx;  // 00297F17 sub eax, edx
    c.ebp = c.eax;  // 00297F19 mov ebp, eax
    c.eax = c.ebx;  // 00297F1B mov eax, ebx
    c.edx = c.eax + 0x1u;  // 00297F1D lea edx, [eax+0x01]
loc_00297F20:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00297F20 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00297F22 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00297F20;  // 00297F25 jnz 0x00297F20
    c.ecx = R32(c.esp + 0x18u);  // 00297F27 mov ecx, [esp+0x18]
    c.eax = c.eax - c.edx;  // 00297F2B sub eax, edx
    c.edi = c.ecx + 0x1u;  // 00297F2D lea edi, [ecx+0x01]
loc_00297F30:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00297F30 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 00297F32 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_00297F30;  // 00297F35 jnz 0x00297F30
    c.ecx = c.ecx - c.edi;  // 00297F37 sub ecx, edi
    W32(c.esp + 0x10u, c.ecx);  // 00297F39 mov [esp+0x10], ecx
    c.ecx = c.ecx + c.eax;  // 00297F3D add ecx, eax
    c.ecx = c.ecx + c.ebp * 1 + 0x2u;  // 00297F3F lea ecx, [ecx+ebp*1+0x02]
    if (int32_t(c.ecx) >= int32_t(0x80u)) {  // 00297F49 jl 0x00297F6F
        c.ecx = R32(c.esp + 0x20u);  // 00297F4B mov ecx, [esp+0x20]
        if (c.ecx != 0) {  // 00297F51 jz 0x00297F60
            c.edx = R32(c.esp + 0x1Cu);  // 00297F53 mov edx, [esp+0x1C]
            c.edi = Pop(c);  // 00297F57 pop edi
            c.esi = Pop(c);  // 00297F58 pop esi
            c.ebp = Pop(c);  // 00297F59 pop ebp
            W8(c.edx, uint8_t(0x0u));  // 00297F5A mov byte ptr [edx], 0x00
            c.ebx = Pop(c);  // 00297F5D pop ebx
            c.ecx = Pop(c);  // 00297F5E pop ecx
            return Ret(c);  // 00297F5F ret
        }
        Push(c, 0x8380A8u);  // 00297F60 push 0x8380A8
        Push(c, 0x0u);  // 00297F65 push 0x00
        CallAt(c, 0x002938F0, 0x00297F6C);  // 00297F67 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297F6C add esp, 0x08
    }
    c.edi = R32(c.esp + 0x1Cu);  // 00297F6F mov edi, [esp+0x1C]
    c.ecx = c.ebp;  // 00297F73 mov ecx, ebp
    c.edx = c.ecx;  // 00297F75 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00297F77 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00297F7A rep movsd
    c.ecx = c.edx;  // 00297F7C mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00297F7E and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00297F81 rep movsb
    c.ecx = R32(c.esp + 0x1Cu);  // 00297F83 mov ecx, [esp+0x1C]
    c.edx = c.ecx + c.ebp * 1;  // 00297F87 lea edx, [ecx+ebp*1]
    c.ecx = c.eax;  // 00297F8A mov ecx, eax
    c.esi = c.ebx;  // 00297F8C mov esi, ebx
    c.ebx = c.ecx;  // 00297F8E mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 00297F90 shr ecx, 0x02
    W8(c.edx, uint8_t(0x2Fu));  // 00297F93 mov byte ptr [edx], 0x2F
    c.edi = c.edx + 0x1u;  // 00297F96 lea edi, [edx+0x01]
    x86_rep_movs(c, kernel::g_base, 4);  // 00297F99 rep movsd
    c.ecx = c.ebx;  // 00297F9B mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00297F9D and ecx, 0x03
    ua = c.eax;
    x86_rep_movs(c, kernel::g_base, 1);  // 00297FA2 rep movsb
    if (ua != 0) {  // 00297FA4 jz 0x00297FB4
        c.esi = R32(c.esp + 0x1Cu);  // 00297FA6 mov esi, [esp+0x1C]
        c.ecx = c.eax + c.ebp * 1;  // 00297FAA lea ecx, [eax+ebp*1]
        W8(c.ecx + c.esi * 1 + 0x1u, uint8_t(0x2Fu));  // 00297FAD mov byte ptr [ecx+esi*1+0x01], 0x2F
        goto loc_00297FB7;  // 00297FB2 jmp 0x00297FB7
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00297FB4 or eax, 0xFFFFFFFF
loc_00297FB7:
    c.ecx = R32(c.esp + 0x10u);  // 00297FB7 mov ecx, [esp+0x10]
    c.edi = R32(c.esp + 0x1Cu);  // 00297FBB mov edi, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 00297FBF mov esi, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 00297FC3 inc ecx
    c.eax = c.eax + c.ebp;  // 00297FC4 add eax, ebp
    c.edi = c.eax + c.edi * 1 + 0x2u;  // 00297FC6 lea edi, [eax+edi*1+0x02]
    c.eax = c.ecx;  // 00297FCA mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 00297FCC shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00297FCF rep movsd
    c.ecx = c.eax;  // 00297FD1 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00297FD3 and ecx, 0x03
    c.eax = c.edx;  // 00297FD6 mov eax, edx
    x86_rep_movs(c, kernel::g_base, 1);  // 00297FD8 rep movsb
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00297FF7;  // 00297FDD jz 0x00297FF7
loc_00297FE0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00297FE0 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 00297FE5 jz 0x00297FEC
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_00297FEF;  // 00297FEA jnz 0x00297FEF
    }
    W8(c.eax, uint8_t(0x5Cu));  // 00297FEC mov byte ptr [eax], 0x5C
loc_00297FEF:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00297FEF mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00297FF2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00297FE0;  // 00297FF5 jnz 0x00297FE0
loc_00297FF7:
    c.edi = Pop(c);  // 00297FF7 pop edi
    c.esi = Pop(c);  // 00297FF8 pop esi
    c.ebp = Pop(c);  // 00297FF9 pop ebp
    c.ebx = Pop(c);  // 00297FFA pop ebx
    c.ecx = Pop(c);  // 00297FFB pop ecx
    return Ret(c);  // 00297FFC ret
}

// Com_HashEntName (00298550): the case-insensitive hash of the name at eax's first word (+6), or of no name, stored
// at esi (in: EAX, ESI)
void Com_HashEntName(X86Context& c) {
    c.eax = R32(c.eax);  // 00298550 mov eax, [eax]
    if (c.eax != 0) {  // 00298554 jz 0x00298563
        c.edx = c.eax + 0x6u;  // 00298556 lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x0029855E);  // 00298559 call 0x00292FE0
        W32(c.esi, c.eax);  // 0029855E mov [esi], eax
        c.eax = c.esi;  // 00298560 mov eax, esi
        return Ret(c);  // 00298562 ret
    }
    c.edx = 0u;  // 00298563 xor edx, edx
    CallAt(c, 0x00292FE0, 0x0029856A);  // 00298565 call 0x00292FE0
    W32(c.esi, c.eax);  // 0029856A mov [esi], eax
    c.eax = c.esi;  // 0029856C mov eax, esi
    return Ret(c);  // 0029856E ret
}

// Com_EmptyStub_2A8190 (002A8190): does nothing (ret 4)
void Com_EmptyStub_2A8190(X86Context& c) {
    return Ret(c, 0x4);  // 002A8190 ret 0x04
}

// Com_GetField04_2A81A0 (002A81A0): the word at eax+4 (in: EAX)
void Com_GetField04_2A81A0(X86Context& c) {
    c.eax = R32(c.eax + 0x4u);  // 002A81A0 mov eax, [eax+0x04]
    return Ret(c);  // 002A81A3 ret
}

// Com_SetSlot04 (002A81B0): ecx stored at eax+4 + edx*4 (in: EAX, EDX, ECX)
void Com_SetSlot04(X86Context& c) {
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);  // 002A81B0 mov [eax+edx*4+0x04], ecx
    return Ret(c);  // 002A81B4 ret
}

// Com_EmptyUnused_2A81C0 (002A81C0)
void Com_EmptyUnused_2A81C0(X86Context& c) {
    return Ret(c);  // 002A81C0 ret
}

// Com_EmptyUnused_2A81D0 (002A81D0)
void Com_EmptyUnused_2A81D0(X86Context& c) {
    return Ret(c);  // 002A81D0 ret
}

// Com_CopyRecord30 (002A81E0): 12 words copied from eax to edx (in: EAX, EDX)
void Com_CopyRecord30(X86Context& c) {
    Push(c, c.esi);  // 002A81E0 push esi
    Push(c, c.edi);  // 002A81E1 push edi
    c.ecx = 0xCu;  // 002A81E2 mov ecx, 0x0C
    c.esi = c.eax;  // 002A81E7 mov esi, eax
    c.edi = c.edx;  // 002A81E9 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002A81EB rep movsd
    c.edi = Pop(c);  // 002A81ED pop edi
    c.esi = Pop(c);  // 002A81EE pop esi
    return Ret(c);  // 002A81EF ret
}

// Com_EmptyUnused_2A81F0 (002A81F0)
void Com_EmptyUnused_2A81F0(X86Context& c) {
    return Ret(c);  // 002A81F0 ret
}

// Com_ReturnOneFloat (002A8320): returns 1.0 (0x83EB20) in xmm0
void Com_ReturnOneFloat(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 002A8320 movss xmm0, dword ptr [0x0083EB20]
    return Ret(c);  // 002A8328 ret
}

// Com_GetField08_2A8390 (002A8390): the word at eax+8 (in: EAX)
void Com_GetField08_2A8390(X86Context& c) {
    c.eax = R32(c.eax + 0x8u);  // 002A8390 mov eax, [eax+0x08]
    return Ret(c);  // 002A8393 ret
}

// Com_ReturnZero_2A83A0 (002A83A0): returns 0
void Com_ReturnZero_2A83A0(X86Context& c) {
    c.eax = 0u;  // 002A83A0 xor eax, eax
    return Ret(c);  // 002A83A2 ret
}

// Com_EmptyUnused_2A83B0 (002A83B0)
void Com_EmptyUnused_2A83B0(X86Context& c) {
    return Ret(c);  // 002A83B0 ret
}

// Com_EmptyUnused_2A83C0 (002A83C0)
void Com_EmptyUnused_2A83C0(X86Context& c) {
    return Ret(c);  // 002A83C0 ret
}

// Com_EmptyUnused_2A83D0 (002A83D0)
void Com_EmptyUnused_2A83D0(X86Context& c) {
    return Ret(c);  // 002A83D0 ret
}

// Com_IncGlobal8D508C (002A83E0): the word at 0x8D508C raised by one
void Com_IncGlobal8D508C(X86Context& c) {
    W32(0x8D508Cu, R32(0x8D508Cu) + 1u);  // 002A83E0 inc [0x008D508C]
    return Ret(c);  // 002A83E6 ret
}

// Com_EmptyUnused_2A83F0 (002A83F0)
void Com_EmptyUnused_2A83F0(X86Context& c) {
    return Ret(c);  // 002A83F0 ret
}

// Com_EmptyUnused_2A8400 (002A8400)
void Com_EmptyUnused_2A8400(X86Context& c) {
    return Ret(c);  // 002A8400 ret
}

// ReadVec3FromStream (002A8490): three floats read from the stream pointer at eax (advanced) into ecx (in: EAX, ECX)
void ReadVec3FromStream(X86Context& c) {
    Push(c, c.ecx);  // 002A8490 push ecx
    c.edx = R32(c.eax);  // 002A8491 mov edx, [eax]
    Push(c, c.esi);  // 002A8493 push esi
    c.esi = R32(c.edx);  // 002A8494 mov esi, [edx]
    c.edx = c.edx + 0x4u;  // 002A8496 add edx, 0x04
    W32(c.eax, c.edx);  // 002A8499 mov [eax], edx
    W32(c.esp + 0x4u, c.esi);  // 002A849B mov [esp+0x04], esi
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002A849F movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx, c.xmm[0].u[0]);  // 002A84A5 movss [ecx], xmm0
    c.edx = R32(c.eax);  // 002A84A9 mov edx, [eax]
    c.esi = R32(c.edx);  // 002A84AB mov esi, [edx]
    W32(c.esp + 0x4u, c.esi);  // 002A84AD mov [esp+0x04], esi
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002A84B1 movss xmm0, dword ptr [esp+0x04]
    c.edx = c.edx + 0x4u;  // 002A84B7 add edx, 0x04
    W32(c.eax, c.edx);  // 002A84BA mov [eax], edx
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002A84BC movss [ecx+0x04], xmm0
    c.edx = R32(c.eax);  // 002A84C1 mov edx, [eax]
    c.esi = R32(c.edx);  // 002A84C3 mov esi, [edx]
    W32(c.esp + 0x4u, c.esi);  // 002A84C5 mov [esp+0x04], esi
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002A84C9 movss xmm0, dword ptr [esp+0x04]
    c.edx = c.edx + 0x4u;  // 002A84CF add edx, 0x04
    W32(c.eax, c.edx);  // 002A84D2 mov [eax], edx
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002A84D4 movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002A84D9 pop esi
    c.ecx = Pop(c);  // 002A84DA pop ecx
    return Ret(c);  // 002A84DB ret
}

// Com_SetGlobal964CD0 (002A86D0): eax stored at 0x964CD0 (in: EAX)
void Com_SetGlobal964CD0(X86Context& c) {
    W32(0x964CD0u, c.eax);  // 002A86D0 mov [0x00964CD0], eax
    return Ret(c);  // 002A86D5 ret
}

// Cmd_Invert_f (002A8840): invert, 0x002c5130 loadgame_continue, 0x002a8880 stringUsage, 0x002af760 frontend.
void Cmd_Invert_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x929C0Cu);  // 002A8840 mov eax, [0x00929C0C]
    ua = c.eax;
    W8(0x8DCE71u, uint8_t(0x1u));  // 002A8847 mov byte ptr [0x008DCE71], 0x01
    if (ua == 0) goto loc_002A886B;  // 002A884E jz 0x002A886B
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002A8850 movss xmm0, dword ptr [eax+0x1C]
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002A886B;  // 002A885C jbe 0x002A886B
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 002A885E mulss xmm0, [0x0083EB34]
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002A8866 movss [eax+0x1C], xmm0
loc_002A886B:
    return Ret(c);  // 002A886B ret
}

// Com_SetFlag93FCD0 (002A8870): sets the byte flag 0x93FCD0
void Com_SetFlag93FCD0(X86Context& c) {
    W8(0x93FCD0u, uint8_t(0x1u));  // 002A8870 mov byte ptr [0x0093FCD0], 0x01
    return Ret(c);  // 002A8877 ret
}

// Com_EmptyStub_2A8880 (002A8880): does nothing
void Com_EmptyStub_2A8880(X86Context& c) {
    return Ret(c);  // 002A8880 ret
}

// Com_SplitTime (002A8890): a time in seconds (eax, at most 359999) split into days, hours, minutes and seconds,
// stored through the four arguments (seconds first) (in: EAX, EDX)
void Com_SplitTime(X86Context& c) {
    Push(c, c.esi);  // 002A8890 push esi
    c.esi = c.eax;  // 002A8891 mov esi, eax
    if (int32_t(c.esi) > int32_t(0x57E3Fu)) {  // 002A8899 jle 0x002A88A0
        c.esi = 0x57E3Fu;  // 002A889B mov esi, 0x57E3F
    }
    c.eax = c.esi;  // 002A88A0 mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A88A2 cdq
    c.ecx = 0x15180u;  // 002A88A3 mov ecx, 0x15180
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88A8, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88A8, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88A8, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A88A8 idiv ecx
    c.eax = 0xC22E4507u;  // 002A88AA mov eax, 0xC22E4507
    c.ecx = c.edx;  // 002A88AF mov ecx, edx
    c.esi = c.esi - c.ecx;  // 002A88B1 sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002A88B3 imul esi
    c.edx = c.edx + c.esi;  // 002A88B5 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 16u);  // 002A88B7 sar edx, 0x10
    c.eax = c.edx;  // 002A88BA mov eax, edx
    c.eax = c.eax >> 31u;  // 002A88BC shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002A88BF add eax, edx
    c.edx = R32(c.esp + 0x14u);  // 002A88C1 mov edx, [esp+0x14]
    W32(c.edx, c.eax);  // 002A88C5 mov [edx], eax
    c.eax = c.ecx;  // 002A88C7 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A88C9 cdq
    c.esi = 0xE10u;  // 002A88CA mov esi, 0xE10
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2A88CF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88CF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88CF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A88CF idiv esi
    c.eax = 0x91A2B3C5u;  // 002A88D1 mov eax, 0x91A2B3C5
    c.esi = c.edx;  // 002A88D6 mov esi, edx
    c.ecx = c.ecx - c.esi;  // 002A88D8 sub ecx, esi
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002A88DA imul ecx
    c.edx = c.edx + c.ecx;  // 002A88DC add edx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 002A88DE mov ecx, [esp+0x10]
    c.edx = uint32_t(int32_t(c.edx) >> 11u);  // 002A88E2 sar edx, 0x0B
    c.eax = c.edx;  // 002A88E5 mov eax, edx
    c.eax = c.eax >> 31u;  // 002A88E7 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002A88EA add eax, edx
    W32(c.ecx, c.eax);  // 002A88EC mov [ecx], eax
    c.eax = c.esi;  // 002A88EE mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002A88F0 cdq
    c.ecx = 0x3Cu;  // 002A88F1 mov ecx, 0x3C
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2A88F6, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2A88F6, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2A88F6, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002A88F6 idiv ecx
    c.eax = 0x88888889u;  // 002A88F8 mov eax, 0x88888889
    c.ecx = c.edx;  // 002A88FD mov ecx, edx
    c.esi = c.esi - c.ecx;  // 002A88FF sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002A8901 imul esi
    c.edx = c.edx + c.esi;  // 002A8903 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002A8905 sar edx, 0x05
    c.eax = c.edx;  // 002A8908 mov eax, edx
    c.eax = c.eax >> 31u;  // 002A890A shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002A890D add eax, edx
    c.edx = R32(c.esp + 0xCu);  // 002A890F mov edx, [esp+0x0C]
    W32(c.edx, c.eax);  // 002A8913 mov [edx], eax
    c.eax = R32(c.esp + 0x8u);  // 002A8915 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 002A8919 mov [eax], ecx
    c.esi = Pop(c);  // 002A891B pop esi
    return Ret(c);  // 002A891C ret
}

// Com_ClearState (002A8920): 0x93EF68 and 0x929C00 cleared
void Com_ClearState(X86Context& c) {
    c.eax = 0u;  // 002A8920 xor eax, eax
    W8(0x93EF68u, uint8_t((c.eax & 0xFF)));  // 002A8922 mov byte ptr [0x0093EF68], al
    W32(0x929C00u, c.eax);  // 002A8927 mov [0x00929C00], eax
    return Ret(c);  // 002A892C ret
}

// Com_CountRecords (002A8930): the number of 28-byte records between 0x95FEFC and 0x95FF00, 0 when there is no list
// (in: EDX)
void Com_CountRecords(X86Context& c) {
    c.eax = R32(0x95FEFCu);  // 002A8930 mov eax, [0x0095FEFC]
    if (c.eax == 0) {  // 002A8937 jnz 0x002A893A
        return Ret(c);  // 002A8939 ret
    }
    c.ecx = R32(0x95FF00u);  // 002A893A mov ecx, [0x0095FF00]
    c.ecx = c.ecx - c.eax;  // 002A8940 sub ecx, eax
    c.eax = 0x92492493u;  // 002A8942 mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002A8947 imul ecx
    c.edx = c.edx + c.ecx;  // 002A8949 add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002A894B sar edx, 0x04
    c.eax = c.edx;  // 002A894E mov eax, edx
    c.eax = c.eax >> 31u;  // 002A8950 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002A8953 add eax, edx
    return Ret(c);  // 002A8955 ret
}

// Com_IsAsianLanguage (002A8B30): whether the language is an Asian one (0x93E750)
void Com_IsAsianLanguage(X86Context& c) {
    c.eax = R32(0x93E750u);  // 002A8B30 mov eax, [0x0093E750]
    return Ret(c);  // 002A8B35 ret
}

// IsDoubleByteLead (002A8B60): 1 when al is 0xA1..0xF7 and cl 0xA1..0xFE, else 0 (in: EAX, ECX)
void IsDoubleByteLead(X86Context& c) {
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002A8B78;  // 002A8B62 jb 0x002A8B78
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002A8B78;  // 002A8B66 jnbe 0x002A8B78
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002A8B78;  // 002A8B6B jbe 0x002A8B78
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002A8B78;  // 002A8B70 jnb 0x002A8B78
    c.eax = 0x1u;  // 002A8B72 mov eax, 0x01
    return Ret(c);  // 002A8B77 ret
loc_002A8B78:
    c.eax = 0u;  // 002A8B78 xor eax, eax
    return Ret(c);  // 002A8B7A ret
}

// Com_GetModeName (002A8C80): entry eax (0..13) of the table at 0x8D4CA8 (8 bytes each), else the first (in: EAX)
void Com_GetModeName(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_002A8C91;  // 002A8C82 jl 0x002A8C91
    if (int32_t(c.eax) >= int32_t(0xEu)) goto loc_002A8C91;  // 002A8C87 jnl 0x002A8C91
    c.eax = R32(c.eax * 8 + 0x8D4CA8u);  // 002A8C89 mov eax, [eax*8+0x8D4CA8]
    return Ret(c);  // 002A8C90 ret
loc_002A8C91:
    c.eax = R32(0x8D4CA8u);  // 002A8C91 mov eax, [0x008D4CA8]
    return Ret(c);  // 002A8C96 ret
}

// Com_ClearField0C (002A8CB0): the word at eax+0xC cleared (in: EAX)
void Com_ClearField0C(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);  // 002A8CB0 mov dword ptr [eax+0x0C], 0x00
    return Ret(c);  // 002A8CB7 ret
}

// Com_GetSlot10 (002A8CC0): the word at eax+0x10 + ecx*4 (in: EAX, ECX)
void Com_GetSlot10(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x10u);  // 002A8CC0 mov eax, [eax+ecx*4+0x10]
    return Ret(c);  // 002A8CC4 ret
}

// StringOrEmpty (002AD150): eax stored at ecx, or the empty string 0x95F4DD when it is empty (in: EAX, ECX)
void StringOrEmpty(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 002AD153 jnz 0x002AD15C
        W32(c.ecx, 0x95F4DDu);  // 002AD155 mov dword ptr [ecx], 0x95F4DD
        return Ret(c);  // 002AD15B ret
    }
    W32(c.ecx, c.eax);  // 002AD15C mov [ecx], eax
    return Ret(c);  // 002AD15E ret
}

// Com_GetField20Bits (002AD6B0): bits 20..24 of 0x95FFE4, 0 when bit 13 is set
void Com_GetField20Bits(X86Context& c) {
    c.eax = R32(0x95FFE4u);  // 002AD6B0 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 002AD6B8 jz 0x002AD6BD
        c.eax = 0u;  // 002AD6BA xor eax, eax
        return Ret(c);  // 002AD6BC ret
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002AD6BD sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 002AD6C0 and eax, 0x1F
    return Ret(c);  // 002AD6C3 ret
}

// Com_GetRecord34 (002AD740): record eax (0..0x95F4D4, an error otherwise) of 52 bytes at 0x96BD10 (in: EAX)
void Com_GetRecord34(X86Context& c) {
    if (int32_t(c.eax) >= 0) {  // 002AD742 jl 0x002AD74C
        if (int32_t(c.eax) <= int32_t(R32(0x95F4D4u))) goto loc_002AD75C;  // 002AD74A jle 0x002AD75C
    }
    Push(c, c.eax);  // 002AD74C push eax
    Push(c, 0x837524u);  // 002AD74D push 0x837524
    Push(c, 0x1u);  // 002AD752 push 0x01
    CallAt(c, 0x002938F0, 0x002AD759);  // 002AD754 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002AD759 add esp, 0x0C
loc_002AD75C:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 002AD75C imul eax, eax, 0x34
    c.eax = c.eax + 0x96BD10u;  // 002AD75F add eax, 0x96BD10
    return Ret(c);  // 002AD764 ret
}

// Range_IsValid (002AD7F0): 1 when +4 is set, +0 is 0 and +8 is not negative, else 0 (in: EAX)
void Range_IsValid(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002AD7F0 mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_002AD809;  // 002AD7F5 jz 0x002AD809
    if (R32(c.eax) != 0x0u) goto loc_002AD809;  // 002AD7FA jnz 0x002AD809
    c.ecx = R32(c.eax + 0x8u);  // 002AD7FC mov ecx, [eax+0x08]
    if (int32_t(c.ecx) < 0) goto loc_002AD809;  // 002AD801 jl 0x002AD809
    c.eax = 0x1u;  // 002AD803 mov eax, 0x01
    return Ret(c);  // 002AD808 ret
loc_002AD809:
    c.eax = 0u;  // 002AD809 xor eax, eax
    return Ret(c);  // 002AD80B ret
}

// ProneBlend_Update (002AD810): (blend in EDX, time in ESI): 0 without a running blend (+4) or with +0 set, or
// when a blend out has ended (start cleared); else 1 (an ended blend in clears its duration).
void ProneBlend_Update(X86Context& c) {
    c.eax = R32(c.edx + 0x4u);  // 002AD810 mov eax, [edx+0x04]
    if (c.eax == 0) goto loc_002AD832;  // 002AD815 jz 0x002AD832
    if (R32(c.edx) != 0x0u) goto loc_002AD832;  // 002AD81A jnz 0x002AD832
    c.ecx = R32(c.edx + 0x8u);  // 002AD81C mov ecx, [edx+0x08]
    if (c.ecx == 0) goto loc_002AD842;  // 002AD821 jz 0x002AD842
    if (int32_t(c.ecx) >= 0) goto loc_002AD835;  // 002AD823 jnl 0x002AD835
    c.eax = c.eax - c.ecx;  // 002AD825 sub eax, ecx
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002AD842;  // 002AD829 jnl 0x002AD842
    W32(c.edx + 0x4u, 0x0u);  // 002AD82B mov dword ptr [edx+0x04], 0x00
loc_002AD832:
    c.eax = 0u;  // 002AD832 xor eax, eax
    return Ret(c);  // 002AD834 ret
loc_002AD835:
    c.ecx = c.ecx + c.eax;  // 002AD835 add ecx, eax
    if (int32_t(c.ecx) >= int32_t(c.esi)) goto loc_002AD842;  // 002AD839 jnl 0x002AD842
    W32(c.edx + 0x8u, 0x0u);  // 002AD83B mov dword ptr [edx+0x08], 0x00
loc_002AD842:
    c.eax = 0x1u;  // 002AD842 mov eax, 0x01
    return Ret(c);  // 002AD847 ret
}

// Fade_Start (002AD850): +0x14 set to xmm0, +0x18 to 0.0 and the state +0x1C to 2 (in: EAX, XMM0)
void Fade_Start(X86Context& c) {
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002AD850 movss [eax+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002AD855 xorps xmm0, xmm0
    W32(c.eax + 0x1Cu, 0x2u);  // 002AD858 mov dword ptr [eax+0x1C], 0x02
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002AD85F movss [eax+0x18], xmm0
    return Ret(c);  // 002AD864 ret
}

// Fill23Words (002AD8A0): the 23 words at ecx set to eax (in: ECX, EAX)
void Fill23Words(X86Context& c) {
    W32(c.ecx, c.eax);  // 002AD8A0 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 002AD8A2 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 002AD8A5 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 002AD8A8 mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, c.eax);  // 002AD8AB mov [ecx+0x10], eax
    W32(c.ecx + 0x14u, c.eax);  // 002AD8AE mov [ecx+0x14], eax
    W32(c.ecx + 0x18u, c.eax);  // 002AD8B1 mov [ecx+0x18], eax
    W32(c.ecx + 0x1Cu, c.eax);  // 002AD8B4 mov [ecx+0x1C], eax
    W32(c.ecx + 0x20u, c.eax);  // 002AD8B7 mov [ecx+0x20], eax
    W32(c.ecx + 0x24u, c.eax);  // 002AD8BA mov [ecx+0x24], eax
    W32(c.ecx + 0x28u, c.eax);  // 002AD8BD mov [ecx+0x28], eax
    W32(c.ecx + 0x2Cu, c.eax);  // 002AD8C0 mov [ecx+0x2C], eax
    W32(c.ecx + 0x30u, c.eax);  // 002AD8C3 mov [ecx+0x30], eax
    W32(c.ecx + 0x34u, c.eax);  // 002AD8C6 mov [ecx+0x34], eax
    W32(c.ecx + 0x38u, c.eax);  // 002AD8C9 mov [ecx+0x38], eax
    W32(c.ecx + 0x3Cu, c.eax);  // 002AD8CC mov [ecx+0x3C], eax
    W32(c.ecx + 0x40u, c.eax);  // 002AD8CF mov [ecx+0x40], eax
    W32(c.ecx + 0x44u, c.eax);  // 002AD8D2 mov [ecx+0x44], eax
    W32(c.ecx + 0x48u, c.eax);  // 002AD8D5 mov [ecx+0x48], eax
    W32(c.ecx + 0x4Cu, c.eax);  // 002AD8D8 mov [ecx+0x4C], eax
    W32(c.ecx + 0x50u, c.eax);  // 002AD8DB mov [ecx+0x50], eax
    W32(c.ecx + 0x54u, c.eax);  // 002AD8DE mov [ecx+0x54], eax
    W32(c.ecx + 0x58u, c.eax);  // 002AD8E1 mov [ecx+0x58], eax
    return Ret(c);  // 002AD8E4 ret
}

// Com_FindValue (002B8400): 0x29A6C0 of ecx and eax, its +4 when found, else 0
void Com_FindValue(X86Context& c) {
    Push(c, c.eax);  // 002B8400 push eax
    Push(c, c.ecx);  // 002B8401 push ecx
    CallAt(c, 0x0029A6C0, 0x002B8407);  // 002B8402 call 0x0029A6C0
    c.esp = c.esp + 0x8u;  // 002B8407 add esp, 0x08
    if (c.eax == 0) {  // 002B840C jnz 0x002B840F
        return Ret(c);  // 002B840E ret
    }
    c.eax = R32(c.eax + 0x4u);  // 002B840F mov eax, [eax+0x04]
    return Ret(c);  // 002B8412 ret
}

// Cvar_InfoStringBuffer (002B8520): the info string for flag 4 copied into ebx (esi bytes; an error when below 1)
// (in: ESI, EBX)
void Cvar_InfoStringBuffer(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x1u)) {  // 002B8523 jnl 0x002B8535
        Push(c, c.esi);  // 002B8525 push esi
        Push(c, 0x832E58u);  // 002B8526 push 0x832E58
        Push(c, 0x1u);  // 002B852B push 0x01
        CallAt(c, 0x002938F0, 0x002B8532);  // 002B852D call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002B8532 add esp, 0x0C
    }
    Push(c, c.edi);  // 002B8535 push edi
    c.edi = 0x4u;  // 002B8536 mov edi, 0x04
    CallAt(c, 0x00299630, 0x002B8540);  // 002B853B call 0x00299630
    c.ecx = c.esi - 0x1u;  // 002B8540 lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 002B8543 push ecx
    Push(c, c.eax);  // 002B8544 push eax
    Push(c, c.ebx);  // 002B8545 push ebx
    CallAt(c, 0x001EED80, 0x002B854B);  // 002B8546 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B854B add esp, 0x0C
    W8(c.ebx + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B854E mov byte ptr [ebx+esi*1-0x01], 0x00
    c.edi = Pop(c);  // 002B8553 pop edi
    return Ret(c);  // 002B8554 ret
}

// Big5LeadToIndex (002B8890): the glyph index (95 per row) of the double-byte character ecx (0xA1..0xF7 lead), 0
// when it is not one (in: ECX)
void Big5LeadToIndex(X86Context& c) {
    c.eax = c.ecx;  // 002B8890 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B8892 shr eax, 0x08
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002B88BE;  // 002B8897 jb 0x002B88BE
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002B88BE;  // 002B889B jnbe 0x002B88BE
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B88BE;  // 002B88A0 jbe 0x002B88BE
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B88BE;  // 002B88A5 jnb 0x002B88BE
    c.ecx = c.ecx - 0xA1A0u;  // 002B88A7 sub ecx, 0xA1A0
    c.eax = c.ecx;  // 002B88AD mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B88AF shr eax, 0x08
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x5Fu));  // 002B88B2 imul eax, eax, 0x5F
    c.ecx = c.ecx & 0xFFu;  // 002B88B5 and ecx, 0xFF
    c.eax = c.eax + c.ecx;  // 002B88BB add eax, ecx
    return Ret(c);  // 002B88BD ret
loc_002B88BE:
    c.eax = 0u;  // 002B88BE xor eax, eax
    return Ret(c);  // 002B88C0 ret
}

// ShiftJisToIndex (002B88D0): the glyph index (188 per row) of the Shift-JIS character ecx, 0 when it is not one
// (in: ECX)
void ShiftJisToIndex(X86Context& c) {
    c.eax = c.ecx;  // 002B88D0 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B88D2 shr eax, 0x08
    if ((c.eax & 0xFF) >= 0x81u) {  // 002B88D7 jb 0x002B88DD
        if ((c.eax & 0xFF) <= 0x9Fu) goto loc_002B88E5;  // 002B88DB jbe 0x002B88E5
    }
    if ((c.eax & 0xFF) < 0xE0u) goto loc_002B8936;  // 002B88DF jb 0x002B8936
    if ((c.eax & 0xFF) > 0xEFu) goto loc_002B8936;  // 002B88E3 jnbe 0x002B8936
loc_002B88E5:
    if ((c.ecx & 0xFF) >= 0x40u) {  // 002B88E8 jb 0x002B88EF
        if ((c.ecx & 0xFF) <= 0x7Eu) goto loc_002B88F9;  // 002B88ED jbe 0x002B88F9
    }
    if ((c.ecx & 0xFF) < 0x80u) goto loc_002B8936;  // 002B88F2 jb 0x002B8936
    if ((c.ecx & 0xFF) > 0xFCu) goto loc_002B8936;  // 002B88F7 jnbe 0x002B8936
loc_002B88F9:
    c.ecx = c.ecx - 0x8140u;  // 002B88F9 sub ecx, 0x8140
    c.eax = c.ecx;  // 002B88FF mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002B8901 and eax, 0xFF
    if (c.eax >= 0x40u) {  // 002B8909 jb 0x002B890C
        c.ecx = c.ecx - 1u;  // 002B890B dec ecx
    }
    c.edx = c.ecx;  // 002B890C mov edx, ecx
    c.edx = c.edx & 0xFF00u;  // 002B890E and edx, 0xFF00
    if (c.edx >= 0x5F00u) {  // 002B891A jb 0x002B8922
        c.ecx = c.ecx - 0x4000u;  // 002B891C sub ecx, 0x4000
    }
    c.eax = c.ecx;  // 002B8922 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B8924 shr eax, 0x08
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xBCu));  // 002B8927 imul eax, eax, 0xBC
    c.ecx = c.ecx & 0xFFu;  // 002B892D and ecx, 0xFF
    c.eax = c.eax + c.ecx;  // 002B8933 add eax, ecx
    return Ret(c);  // 002B8935 ret
loc_002B8936:
    c.eax = 0u;  // 002B8936 xor eax, eax
    return Ret(c);  // 002B8938 ret
}

// Gb2312ToIndex (002B8940): the glyph index (96 per row) of the GB2312 character ecx, 0 when it is not one (in: ECX)
void Gb2312ToIndex(X86Context& c) {
    c.eax = c.ecx;  // 002B8940 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B8942 shr eax, 0x08
    if ((c.eax & 0xFF) < 0xB0u) goto loc_002B8971;  // 002B8947 jb 0x002B8971
    if ((c.eax & 0xFF) > 0xC8u) goto loc_002B8971;  // 002B894B jnbe 0x002B8971
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002B8971;  // 002B8950 jbe 0x002B8971
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002B8971;  // 002B8955 jnb 0x002B8971
    c.ecx = c.ecx - 0xB0A0u;  // 002B8957 sub ecx, 0xB0A0
    c.eax = c.ecx;  // 002B895D mov eax, ecx
    c.eax = c.eax >> 8u;  // 002B895F shr eax, 0x08
    c.eax = c.eax + c.eax * 2;  // 002B8962 lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 002B8965 shl eax, 0x05
    c.ecx = c.ecx & 0xFFu;  // 002B8968 and ecx, 0xFF
    c.eax = c.eax + c.ecx;  // 002B896E add eax, ecx
    return Ret(c);  // 002B8970 ret
loc_002B8971:
    c.eax = 0u;  // 002B8971 xor eax, eax
    return Ret(c);  // 002B8973 ret
}

// Info_ValueForKey (002B8F50)
// Info_ValueForKey: the value of key in an info string ("\\key\\value\\key\\value", keys compared by the
// game's Q_stricmpn) copied into the next of two static buffers (0x00927320, 0x400 bytes each, the one in use at
// 0x0098ad28), or "" when there is no such key; a string of 0x400 bytes or more is an error (Com_Error, ERR_DROP).
// The key is copied into its 0x2000-byte frame below the stack probe; ecx and edx as the game leaves them
void Info_ValueForKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x2000u;  // 002B8F50 mov eax, 0x2000
    CallAt(c, 0x001F0FB0, 0x002B8F5A);  // 002B8F55 call 0x001F0FB0
    Push(c, c.esi);  // 002B8F5A push esi
    c.esi = c.ecx;  // 002B8F5B mov esi, ecx
    if (c.esi == 0) goto loc_002B901F;  // 002B8F5F jz 0x002B901F
    if (c.edi == 0) goto loc_002B901F;  // 002B8F67 jz 0x002B901F
    c.eax = c.esi;  // 002B8F6D mov eax, esi
    c.edx = c.eax + 0x1u;  // 002B8F6F lea edx, [eax+0x01]
loc_002B8F72:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B8F72 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B8F74 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B8F72;  // 002B8F77 jnz 0x002B8F72
    c.eax = c.eax - c.edx;  // 002B8F79 sub eax, edx
    if (c.eax >= 0x400u) {  // 002B8F80 jb 0x002B8F91
        Push(c, 0x833808u);  // 002B8F82 push 0x833808
        Push(c, 0x1u);  // 002B8F87 push 0x01
        CallAt(c, 0x002938F0, 0x002B8F8E);  // 002B8F89 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B8F8E add esp, 0x08
    }
    c.ecx = R32(0x98AD28u);  // 002B8F91 mov ecx, [0x0098AD28]
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002B8F97 mov al, byte ptr [esi]
    c.ecx = c.ecx ^ 0x1u;  // 002B8F99 xor ecx, 0x01
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    W32(0x98AD28u, c.ecx);  // 002B8F9E mov [0x0098AD28], ecx
    if (ua != ub) goto loc_002B8FA7;  // 002B8FA4 jnz 0x002B8FA7
loc_002B8FA6:
    c.esi = c.esi + 1u;  // 002B8FA6 inc esi
loc_002B8FA7:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002B8FA7 mov al, byte ptr [esi]
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    c.edx = c.esp + 0x4u;  // 002B8FAB lea edx, [esp+0x04]
    if (ua == ub) goto loc_002B8FC0;  // 002B8FAF jz 0x002B8FC0
loc_002B8FB1:
    if ((c.eax & 0xFF) == 0) goto loc_002B901F;  // 002B8FB3 jz 0x002B901F
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002B8FB5 mov byte ptr [edx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B8FB7 mov al, byte ptr [esi+0x01]
    c.edx = c.edx + 1u;  // 002B8FBA inc edx
    c.esi = c.esi + 1u;  // 002B8FBB inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002B8FB1;  // 002B8FBE jnz 0x002B8FB1
loc_002B8FC0:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B8FC0 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002B8FC3 inc esi
    c.ecx = c.ecx << 10u;  // 002B8FC4 shl ecx, 0x0A
    c.ecx = c.ecx + 0x927320u;  // 002B8FC7 add ecx, 0x927320
    ua = (c.eax & 0xFF); ub = 0x5Cu;
    W8(c.edx, uint8_t(0x0u));  // 002B8FCF mov byte ptr [edx], 0x00
    if (ua == ub) goto loc_002B8FE3;  // 002B8FD2 jz 0x002B8FE3
loc_002B8FD4:
    if ((c.eax & 0xFF) == 0) goto loc_002B8FE3;  // 002B8FD6 jz 0x002B8FE3
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 002B8FD8 mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B8FDA mov al, byte ptr [esi+0x01]
    c.ecx = c.ecx + 1u;  // 002B8FDD inc ecx
    c.esi = c.esi + 1u;  // 002B8FDE inc esi
    if ((c.eax & 0xFF) != 0x5Cu) goto loc_002B8FD4;  // 002B8FE1 jnz 0x002B8FD4
loc_002B8FE3:
    Push(c, 0x1869Fu);  // 002B8FE3 push 0x1869F
    c.eax = c.esp + 0x8u;  // 002B8FE8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002B8FEC push eax
    Push(c, c.edi);  // 002B8FED push edi
    W8(c.ecx, uint8_t(0x0u));  // 002B8FEE mov byte ptr [ecx], 0x00
    CallAt(c, 0x000441C0, 0x002B8FF6);  // 002B8FF1 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B8FF6 add esp, 0x0C
    if (c.eax != 0) {  // 002B8FFB jz 0x002B900A
        if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B901F;  // 002B9000 jz 0x002B901F
        c.ecx = R32(0x98AD28u);  // 002B9002 mov ecx, [0x0098AD28]
        goto loc_002B8FA6;  // 002B9008 jmp 0x002B8FA6
    }
    c.eax = R32(0x98AD28u);  // 002B900A mov eax, [0x0098AD28]
    c.eax = c.eax << 10u;  // 002B900F shl eax, 0x0A
    c.eax = c.eax + 0x927320u;  // 002B9012 add eax, 0x927320
    c.esi = Pop(c);  // 002B9017 pop esi
    c.esp = c.esp + 0x2000u;  // 002B9018 add esp, 0x2000
    return Ret(c);  // 002B901E ret
loc_002B901F:
    c.eax = 0x82DFEBu;  // 002B901F mov eax, 0x82DFEB
    c.esi = Pop(c);  // 002B9024 pop esi
    c.esp = c.esp + 0x2000u;  // 002B9025 add esp, 0x2000
    return Ret(c);  // 002B902B ret
}

// Q_stricmpFull (002B9030): Q_stricmpn2 with the length 99999
void Q_stricmpFull(X86Context& c) {
    c.eax = 0x1869Fu;  // 002B9030 mov eax, 0x1869F
    return Jump(c, 0x002B0050);  // 002B9035 jmp 0x002B0050
}

// Q_isfilename (002B9040): 1 for a letter, digit, '_' or '-', else 0 (in: EAX)
void Q_isfilename(X86Context& c) {
    if (int32_t(c.eax) >= int32_t(0x61u)) {  // 002B9043 jl 0x002B904A
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002B9068;  // 002B9048 jle 0x002B9068
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {  // 002B904D jl 0x002B9054
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002B9068;  // 002B9052 jle 0x002B9068
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {  // 002B9057 jl 0x002B905E
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002B9068;  // 002B905C jle 0x002B9068
    }
    if (c.eax == 0x5Fu) goto loc_002B9068;  // 002B9061 jz 0x002B9068
    if (c.eax != 0x2Du) goto loc_002B9073;  // 002B9066 jnz 0x002B9073
loc_002B9068:
    if (c.eax == 0x20u) goto loc_002B9073;  // 002B906B jz 0x002B9073
    c.eax = 0x1u;  // 002B906D mov eax, 0x01
    return Ret(c);  // 002B9072 ret
loc_002B9073:
    c.eax = 0u;  // 002B9073 xor eax, eax
    return Ret(c);  // 002B9075 ret
}

// Com_ParseUnget (002B90D0): the pushed back token used when there is one, then COM_ParseExt of ecx (in: ECX)
void Com_ParseUnget(X86Context& c) {
    c.eax = R32(0x8D4CA0u);  // 002B90D0 mov eax, [0x008D4CA0]
    c.edx = R32(c.eax + 0x84u);  // 002B90D5 mov edx, [eax+0x84]
    if (c.edx != 0) {  // 002B90DD jz 0x002B90FD
        c.edx = R32(c.eax + 0x98u);  // 002B90DF mov edx, [eax+0x98]
        W32(c.eax + 0x84u, 0x0u);  // 002B90E5 mov dword ptr [eax+0x84], 0x00
        W32(c.ecx, c.edx);  // 002B90EF mov [ecx], edx
        c.edx = R32(c.eax + 0x94u);  // 002B90F1 mov edx, [eax+0x94]
        W32(c.eax + 0x80u, c.edx);  // 002B90F7 mov [eax+0x80], edx
    }
    Push(c, 0x1u);  // 002B90FD push 0x01
    Push(c, c.ecx);  // 002B90FF push ecx
    CallAt(c, 0x002B0250, 0x002B9105);  // 002B9100 call 0x002B0250
    c.esp = c.esp + 0x8u;  // 002B9105 add esp, 0x08
    return Ret(c);  // 002B9108 ret
}

// Loc_ResetGlobalStringFile (002CA5C0): / 0x002ca5d0 (two identical copies): Loc_ResetStringFileState(0x0095fe70,
// 0).
void Loc_ResetGlobalStringFile(X86Context& c) {
    Push(c, c.ebx);  // 002CA5C0 push ebx
    Push(c, 0x0u);  // 002CA5C1 push 0x00
    c.ebx = 0x95FE70u;  // 002CA5C3 mov ebx, 0x95FE70
    CallAt(c, 0x002C5AC0, 0x002CA5CD);  // 002CA5C8 call 0x002C5AC0
    c.ebx = Pop(c);  // 002CA5CD pop ebx
    return Ret(c);  // 002CA5CE ret
}

// Loc_ResetGlobalStringFile_2 (002CA5D0)
void Loc_ResetGlobalStringFile_2(X86Context& c) {
    Push(c, c.ebx);  // 002CA5D0 push ebx
    Push(c, 0x0u);  // 002CA5D1 push 0x00
    c.ebx = 0x95FE70u;  // 002CA5D3 mov ebx, 0x95FE70
    CallAt(c, 0x002C5AC0, 0x002CA5DD);  // 002CA5D8 call 0x002C5AC0
    c.ebx = Pop(c);  // 002CA5DD pop ebx
    return Ret(c);  // 002CA5DE ret
}

// Loc_ClearStrings (002CA5E0): empties the localized-string map (0x0095fee8) and the two current-file strings.
void Loc_ClearStrings(X86Context& c) {
    c.eax = R32(0x95FEECu);  // 002CA5E0 mov eax, [0x0095FEEC]
    c.ecx = R32(c.eax + 0x4u);  // 002CA5E5 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 002CA5E8 push ecx
    c.ecx = 0x95FEE8u;  // 002CA5E9 mov ecx, 0x95FEE8
    CallAt(c, 0x000200D0, 0x002CA5F3);  // 002CA5EE call 0x000200D0
    c.eax = R32(0x95FEECu);  // 002CA5F3 mov eax, [0x0095FEEC]
    W32(c.eax + 0x4u, c.eax);  // 002CA5F8 mov [eax+0x04], eax
    c.eax = R32(0x95FEECu);  // 002CA5FB mov eax, [0x0095FEEC]
    W32(0x95FEF0u, 0x0u);  // 002CA600 mov dword ptr [0x0095FEF0], 0x00
    W32(c.eax, c.eax);  // 002CA60A mov [eax], eax
    c.eax = R32(0x95FEECu);  // 002CA60C mov eax, [0x0095FEEC]
    Push(c, 0x0u);  // 002CA611 push 0x00
    W32(c.eax + 0x8u, c.eax);  // 002CA613 mov [eax+0x08], eax
    Push(c, 0x82DFEBu);  // 002CA616 push 0x82DFEB
    c.ecx = 0x95FE74u;  // 002CA61B mov ecx, 0x95FE74
    W32(0x95FE70u, 0x0u);  // 002CA620 mov dword ptr [0x0095FE70], 0x00
    CallAt(c, 0x00015920, 0x002CA62F);  // 002CA62A call 0x00015920
    Push(c, 0x0u);  // 002CA62F push 0x00
    Push(c, 0x82DFEBu);  // 002CA631 push 0x82DFEB
    c.ecx = 0x95FE90u;  // 002CA636 mov ecx, 0x95FE90
    CallAt(c, 0x00015920, 0x002CA640);  // 002CA63B call 0x00015920
    return Ret(c);  // 002CA640 ret
}

// Loc_FindGlobalFlagBit (002CA650): (name in EDX): Loc_FindFlagBit in the string file state 0x0095fe70.
void Loc_FindGlobalFlagBit(X86Context& c) {
    Push(c, 0x95FE70u);  // 002CA650 push 0x95FE70
    CallAt(c, 0x002C5700, 0x002CA65A);  // 002CA655 call 0x002C5700
    return Ret(c);  // 002CA65A ret
}

// Loc_RegisterFlag (002CA660): a localisation flag registered (in: EAX)
void Loc_RegisterFlag(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 002CA660 sub esp, 0x1C
    Push(c, c.ebx);  // 002CA663 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 002CA664 mov ebx, [esp+0x24]
    Push(c, c.ebp);  // 002CA668 push ebp
    Push(c, c.esi);  // 002CA669 push esi
    Push(c, c.edi);  // 002CA66A push edi
    c.esi = c.eax;  // 002CA66B mov esi, eax
    Push(c, c.ebx);  // 002CA66D push ebx
    c.edx = c.esi;  // 002CA66E mov edx, esi
    CallAt(c, 0x002C5700, 0x002CA675);  // 002CA670 call 0x002C5700
    c.ebp = c.eax;  // 002CA675 mov ebp, eax
    if (c.ebp != 0) goto loc_002CA74A;  // 002CA679 jnz 0x002CA74A
    W32(c.esp + 0x24u, c.eax);  // 002CA67F mov [esp+0x24], eax
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 002CA683 mov byte ptr [esp+0x14], al
    c.eax = c.esi;  // 002CA687 mov eax, esi
    W32(c.esp + 0x28u, 0xFu);  // 002CA689 mov dword ptr [esp+0x28], 0x0F
    c.edx = c.eax + 0x1u;  // 002CA691 lea edx, [eax+0x01]
loc_002CA694:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA694 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CA696 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA694;  // 002CA699 jnz 0x002CA694
    c.eax = c.eax - c.edx;  // 002CA69B sub eax, edx
    Push(c, c.eax);  // 002CA69D push eax
    Push(c, c.esi);  // 002CA69E push esi
    c.ecx = c.esp + 0x18u;  // 002CA69F lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002CA6A8);  // 002CA6A3 call 0x00015920
    c.edi = c.ebx + 0x88u;  // 002CA6A8 lea edi, [ebx+0x88]
    c.ecx = c.esp + 0x10u;  // 002CA6AE lea ecx, [esp+0x10]
    c.eax = c.edi;  // 002CA6B2 mov eax, edi
    CallAt(c, 0x0001F370, 0x002CA6B9);  // 002CA6B4 call 0x0001F370
    if (R32(c.esp + 0x28u) >= 0x10u) {  // 002CA6BE jb 0x002CA6CD
        c.eax = R32(c.esp + 0x14u);  // 002CA6C0 mov eax, [esp+0x14]
        Push(c, c.eax);  // 002CA6C4 push eax
        CallAt(c, 0x000428D0, 0x002CA6CA);  // 002CA6C5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CA6CA add esp, 0x04
    }
    c.eax = R32(c.edi + 0x4u);  // 002CA6CD mov eax, [edi+0x04]
    if (c.eax != 0) {  // 002CA6D2 jz 0x002CA6EC
        c.ecx = R32(c.edi + 0x8u);  // 002CA6D4 mov ecx, [edi+0x08]
        c.ecx = c.ecx - c.eax;  // 002CA6D7 sub ecx, eax
        c.eax = 0x92492493u;  // 002CA6D9 mov eax, 0x92492493
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002CA6DE imul ecx
        c.edx = c.edx + c.ecx;  // 002CA6E0 add edx, ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002CA6E2 sar edx, 0x04
        c.eax = c.edx;  // 002CA6E5 mov eax, edx
        c.eax = c.eax >> 31u;  // 002CA6E7 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 002CA6EA add eax, edx
    }
    c.ecx = c.eax - 0x1u;  // 002CA6EC lea ecx, [eax-0x01]
    c.ebp = 0x1u;  // 002CA6EF mov ebp, 0x01
    c.eax = c.esi;  // 002CA6F4 mov eax, esi
    c.ebp = c.ebp << (c.ecx & 31);  // 002CA6F6 shl ebp, cl
    W32(c.esp + 0x28u, 0xFu);  // 002CA6F8 mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, 0x0u);  // 002CA700 mov dword ptr [esp+0x24], 0x00
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 002CA708 mov byte ptr [esp+0x14], 0x00
    c.edx = c.eax + 0x1u;  // 002CA70D lea edx, [eax+0x01]
loc_002CA710:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA710 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CA712 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA710;  // 002CA715 jnz 0x002CA710
    c.eax = c.eax - c.edx;  // 002CA717 sub eax, edx
    Push(c, c.eax);  // 002CA719 push eax
    Push(c, c.esi);  // 002CA71A push esi
    c.ecx = c.esp + 0x18u;  // 002CA71B lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002CA724);  // 002CA71F call 0x00015920
    c.ecx = c.ebx + 0x98u;  // 002CA724 lea ecx, [ebx+0x98]
    Push(c, c.ecx);  // 002CA72A push ecx
    c.eax = c.esp + 0x14u;  // 002CA72B lea eax, [esp+0x14]
    CallAt(c, 0x0001F460, 0x002CA734);  // 002CA72F call 0x0001F460
    W32(c.eax, c.ebp);  // 002CA734 mov [eax], ebp
    if (R32(c.esp + 0x28u) < 0x10u) goto loc_002CA74A;  // 002CA73B jb 0x002CA74A
    c.edx = R32(c.esp + 0x14u);  // 002CA73D mov edx, [esp+0x14]
    Push(c, c.edx);  // 002CA741 push edx
    CallAt(c, 0x000428D0, 0x002CA747);  // 002CA742 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002CA747 add esp, 0x04
loc_002CA74A:
    if (R32(c.ebx + 0x54u) >= 0x10u) {  // 002CA74E jb 0x002CA755
        c.eax = R32(c.ebx + 0x40u);  // 002CA750 mov eax, [ebx+0x40]
        goto loc_002CA758;  // 002CA753 jmp 0x002CA758
    }
    c.eax = c.ebx + 0x40u;  // 002CA755 lea eax, [ebx+0x40]
loc_002CA758:
    c.ecx = R32(c.esp + 0x34u);  // 002CA758 mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 002CA75C push ecx
    Push(c, c.eax);  // 002CA75D push eax
    Push(c, 0x82D7D0u);  // 002CA75E push 0x82D7D0
    CallAt(c, 0x002A93D0, 0x002CA768);  // 002CA763 call 0x002A93D0
    c.ecx = c.eax;  // 002CA768 mov ecx, eax
    c.esp = c.esp + 0xCu;  // 002CA76A add esp, 0x0C
    W32(c.esp + 0x28u, 0xFu);  // 002CA76D mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, 0x0u);  // 002CA775 mov dword ptr [esp+0x24], 0x00
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 002CA77D mov byte ptr [esp+0x14], 0x00
    c.esi = c.ecx + 0x1u;  // 002CA782 lea esi, [ecx+0x01]
loc_002CA785:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002CA785 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002CA787 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002CA785;  // 002CA78A jnz 0x002CA785
    c.ecx = c.ecx - c.esi;  // 002CA78C sub ecx, esi
    Push(c, c.ecx);  // 002CA78E push ecx
    Push(c, c.eax);  // 002CA78F push eax
    c.ecx = c.esp + 0x18u;  // 002CA790 lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002CA799);  // 002CA794 call 0x00015920
    c.edi = c.ebx + 0x78u;  // 002CA799 lea edi, [ebx+0x78]
    c.esi = c.esp + 0x10u;  // 002CA79C lea esi, [esp+0x10]
    c.ebx = c.esp + 0x34u;  // 002CA7A0 lea ebx, [esp+0x34]
    CallAt(c, 0x0001F2E0, 0x002CA7A9);  // 002CA7A4 call 0x0001F2E0
    if (R32(c.esp + 0x28u) >= 0x10u) {  // 002CA7AE jb 0x002CA7BD
        c.edx = R32(c.esp + 0x14u);  // 002CA7B0 mov edx, [esp+0x14]
        Push(c, c.edx);  // 002CA7B4 push edx
        CallAt(c, 0x000428D0, 0x002CA7BA);  // 002CA7B5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CA7BA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 002CA7BD mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 002CA7C1 mov eax, [esp+0x34]
    if (c.eax != R32(c.ecx + 0x7Cu)) {  // 002CA7C8 jz 0x002CA7CD
        W32(c.eax + 0x60u, R32(c.eax + 0x60u) | c.ebp);  // 002CA7CA or [eax+0x60], ebp
    }
    c.edi = Pop(c);  // 002CA7CD pop edi
    c.esi = Pop(c);  // 002CA7CE pop esi
    c.ebp = Pop(c);  // 002CA7CF pop ebp
    c.ebx = Pop(c);  // 002CA7D0 pop ebx
    c.esp = c.esp + 0x1Cu;  // 002CA7D1 add esp, 0x1C
    return Ret(c, 0x8);  // 002CA7D4 ret 0x08
}

// Loc_ClearStringsThunk (002CA9B0): a jump to Loc_ClearStrings
void Loc_ClearStringsThunk(X86Context& c) {
    return Jump(c, 0x002CA5E0);  // 002CA9B0 jmp 0x002CA5E0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011050) { decomp::exact::Thunk_ZFree(ctx); }
DECOMP_FUNC(000110F0) { decomp::exact::FastSinCos(ctx); }
DECOMP_FUNC(00248C10) { decomp::exact::Cmd_EmptyStub_248C10(ctx); }
DECOMP_FUNC(00248C20) { decomp::exact::Cmd_EmptyUnused_248C20(ctx); }
DECOMP_FUNC(00248C40) { decomp::exact::Cmd_EmptyStub_248C40(ctx); }
DECOMP_FUNC(00248C50) { decomp::exact::Cmd_EmptyStub_248C50(ctx); }
DECOMP_FUNC(00248CA0) { decomp::exact::Cmd_EmptyStub_248CA0(ctx); }
DECOMP_FUNC(00248CB0) { decomp::exact::Cmd_EmptyStub_248CB0(ctx); }
DECOMP_FUNC(00248CC0) { decomp::exact::Cmd_ToggleDebugView5_f(ctx); }
DECOMP_FUNC(00248CE0) { decomp::exact::Cmd_ToggleDebugView4_f(ctx); }
DECOMP_FUNC(00248D00) { decomp::exact::Cmd_ToggleDebugView3_f(ctx); }
DECOMP_FUNC(00248D20) { decomp::exact::Cmd_ToggleDebugView1_f(ctx); }
DECOMP_FUNC(00248D40) { decomp::exact::Cmd_ToggleDebugView2_f(ctx); }
DECOMP_FUNC(00248D60) { decomp::exact::Cmd_ToggleFlag902B68To2_f(ctx); }
DECOMP_FUNC(00248D80) { decomp::exact::Cmd_EmptyStub_248D80(ctx); }
DECOMP_FUNC(00248DA0) { decomp::exact::Cmd_ToggleFlag902B68To1_f(ctx); }
DECOMP_FUNC(00248DC0) { decomp::exact::Cmd_EmptyStub_248DC0(ctx); }
DECOMP_FUNC(00258D90) { decomp::exact::Cmd_JumpToNode_f(ctx); }
DECOMP_FUNC(00259260) { decomp::exact::SP_trigger_damage(ctx); }
DECOMP_FUNC(002593F0) { decomp::exact::SP_trigger_hurt(ctx); }
DECOMP_FUNC(00259530) { decomp::exact::SP_trigger_multiple(ctx); }
DECOMP_FUNC(00278EA0) { decomp::exact::Z_FreeThunk_278EA0(ctx); }
DECOMP_FUNC(00278EB0) { decomp::exact::Mem_AllocZeroed_278EB0(ctx); }
DECOMP_FUNC(00296CE0) { decomp::exact::Com_SetBit0Field50(ctx); }
DECOMP_FUNC(00296EC0) { decomp::exact::Cvar_Update(ctx); }
DECOMP_FUNC(00296F60) { decomp::exact::generateHashValue(ctx); }
DECOMP_FUNC(00296FB0) { decomp::exact::Com_FreeOwnedBuffer(ctx); }
DECOMP_FUNC(00296FF0) { decomp::exact::Hunk_AllocShared(ctx); }
DECOMP_FUNC(00297070) { decomp::exact::Z_MallocDebug_297070(ctx); }
DECOMP_FUNC(00297090) { decomp::exact::Com_ErrorTest_f(ctx); }
DECOMP_FUNC(002970C0) { decomp::exact::Com_AddStartupCommands(ctx); }
DECOMP_FUNC(002971A0) { decomp::exact::Com_Memset(ctx); }
DECOMP_FUNC(00297250) { decomp::exact::Mem_AllocZeroed_297250(ctx); }
DECOMP_FUNC(00297270) { decomp::exact::Z_FreeThunk_297270(ctx); }
DECOMP_FUNC(002974A0) { decomp::exact::Q_fmod(ctx); }
DECOMP_FUNC(00297930) { decomp::exact::Rand_NextFloat(ctx); }
DECOMP_FUNC(00297950) { decomp::exact::FS_FreePackList(ctx); }
DECOMP_FUNC(00297EF0) { decomp::exact::FS_BuildOSPath(ctx); }
DECOMP_FUNC(00298550) { decomp::exact::Com_HashEntName(ctx); }
DECOMP_FUNC(002A8190) { decomp::exact::Com_EmptyStub_2A8190(ctx); }
DECOMP_FUNC(002A81A0) { decomp::exact::Com_GetField04_2A81A0(ctx); }
DECOMP_FUNC(002A81B0) { decomp::exact::Com_SetSlot04(ctx); }
DECOMP_FUNC(002A81C0) { decomp::exact::Com_EmptyUnused_2A81C0(ctx); }
DECOMP_FUNC(002A81D0) { decomp::exact::Com_EmptyUnused_2A81D0(ctx); }
DECOMP_FUNC(002A81E0) { decomp::exact::Com_CopyRecord30(ctx); }
DECOMP_FUNC(002A81F0) { decomp::exact::Com_EmptyUnused_2A81F0(ctx); }
DECOMP_FUNC(002A8320) { decomp::exact::Com_ReturnOneFloat(ctx); }
DECOMP_FUNC(002A8390) { decomp::exact::Com_GetField08_2A8390(ctx); }
DECOMP_FUNC(002A83A0) { decomp::exact::Com_ReturnZero_2A83A0(ctx); }
DECOMP_FUNC(002A83B0) { decomp::exact::Com_EmptyUnused_2A83B0(ctx); }
DECOMP_FUNC(002A83C0) { decomp::exact::Com_EmptyUnused_2A83C0(ctx); }
DECOMP_FUNC(002A83D0) { decomp::exact::Com_EmptyUnused_2A83D0(ctx); }
DECOMP_FUNC(002A83E0) { decomp::exact::Com_IncGlobal8D508C(ctx); }
DECOMP_FUNC(002A83F0) { decomp::exact::Com_EmptyUnused_2A83F0(ctx); }
DECOMP_FUNC(002A8400) { decomp::exact::Com_EmptyUnused_2A8400(ctx); }
DECOMP_FUNC(002A8490) { decomp::exact::ReadVec3FromStream(ctx); }
DECOMP_FUNC(002A86D0) { decomp::exact::Com_SetGlobal964CD0(ctx); }
DECOMP_FUNC(002A8840) { decomp::exact::Cmd_Invert_f(ctx); }
DECOMP_FUNC(002A8870) { decomp::exact::Com_SetFlag93FCD0(ctx); }
DECOMP_FUNC(002A8880) { decomp::exact::Com_EmptyStub_2A8880(ctx); }
DECOMP_FUNC(002A8890) { decomp::exact::Com_SplitTime(ctx); }
DECOMP_FUNC(002A8920) { decomp::exact::Com_ClearState(ctx); }
DECOMP_FUNC(002A8930) { decomp::exact::Com_CountRecords(ctx); }
DECOMP_FUNC(002A8B30) { decomp::exact::Com_IsAsianLanguage(ctx); }
DECOMP_FUNC(002A8B60) { decomp::exact::IsDoubleByteLead(ctx); }
DECOMP_FUNC(002A8C80) { decomp::exact::Com_GetModeName(ctx); }
DECOMP_FUNC(002A8CB0) { decomp::exact::Com_ClearField0C(ctx); }
DECOMP_FUNC(002A8CC0) { decomp::exact::Com_GetSlot10(ctx); }
DECOMP_FUNC(002AD150) { decomp::exact::StringOrEmpty(ctx); }
DECOMP_FUNC(002AD6B0) { decomp::exact::Com_GetField20Bits(ctx); }
DECOMP_FUNC(002AD740) { decomp::exact::Com_GetRecord34(ctx); }
DECOMP_FUNC(002AD7F0) { decomp::exact::Range_IsValid(ctx); }
DECOMP_FUNC(002AD810) { decomp::exact::ProneBlend_Update(ctx); }
DECOMP_FUNC(002AD850) { decomp::exact::Fade_Start(ctx); }
DECOMP_FUNC(002AD8A0) { decomp::exact::Fill23Words(ctx); }
DECOMP_FUNC(002B8400) { decomp::exact::Com_FindValue(ctx); }
DECOMP_FUNC(002B8520) { decomp::exact::Cvar_InfoStringBuffer(ctx); }
DECOMP_FUNC(002B8890) { decomp::exact::Big5LeadToIndex(ctx); }
DECOMP_FUNC(002B88D0) { decomp::exact::ShiftJisToIndex(ctx); }
DECOMP_FUNC(002B8940) { decomp::exact::Gb2312ToIndex(ctx); }
DECOMP_FUNC(002B8F50) { decomp::exact::Info_ValueForKey(ctx); }
DECOMP_FUNC(002B9030) { decomp::exact::Q_stricmpFull(ctx); }
DECOMP_FUNC(002B9040) { decomp::exact::Q_isfilename(ctx); }
DECOMP_FUNC(002B90D0) { decomp::exact::Com_ParseUnget(ctx); }
DECOMP_FUNC(002CA5C0) { decomp::exact::Loc_ResetGlobalStringFile(ctx); }
DECOMP_FUNC(002CA5D0) { decomp::exact::Loc_ResetGlobalStringFile_2(ctx); }
DECOMP_FUNC(002CA5E0) { decomp::exact::Loc_ClearStrings(ctx); }
DECOMP_FUNC(002CA650) { decomp::exact::Loc_FindGlobalFlagBit(ctx); }
DECOMP_FUNC(002CA660) { decomp::exact::Loc_RegisterFlag(ctx); }
DECOMP_FUNC(002CA9B0) { decomp::exact::Loc_ClearStringsThunk(ctx); }
