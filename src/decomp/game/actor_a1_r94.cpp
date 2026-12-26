// game / actor, agent 1 round 94: the move along the path
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// Actor_MoveAlongPathWithTeam (00214C80): (eax the actor, more on the stack) the actor's next step along its path: behind a leader (Actor_UpdateFollowLeader), else the point ahead on the path (Path_GetLookaheadPoint) with the way round a blocker (Path_TryDodge), the path dropped (Actor_ClearPath) once it is done
void Actor_MoveAlongPathWithTeam(X86Context& c) {
    bool f_215007 = false, f_215C89 = false, f_215CD4 = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xB0u;  // 00214C80 sub esp, 0xB0
    Push(c, c.edi);  // 00214C86 push edi
    c.edi = c.eax;  // 00214C87 mov edi, eax
    c.ecx = c.edi;  // 00214C89 mov ecx, edi
    CallAt(c, 0x001FD6F0, 0x00214C90);  // 00214C8B call 0x001FD6F0
    c.eax = R32(0x98540Cu);  // 00214C90 mov eax, [0x0098540C]
    if (int32_t(c.eax) < int32_t(R32(c.edi + 0x7C0u))) {  // 00214C9B jnl 0x00214CAC
        c.eax = 0x1u;  // 00214C9D mov eax, 0x01
        c.edi = Pop(c);  // 00214CA2 pop edi
        c.esp = c.esp + 0xB0u;  // 00214CA3 add esp, 0xB0
        return Ret(c, 0x4);  // 00214CA9 ret 0x04
    }
    c.ecx = R32(c.edi + 0x1390u);  // 00214CAC mov ecx, [edi+0x1390]
    Push(c, c.esi);  // 00214CB2 push esi
    c.esi = 0u;  // 00214CB3 xor esi, esi
    if (c.ecx != c.esi) {  // 00214CB7 jz 0x00214CD7
        c.ecx = R32(0x8DDA9Cu);  // 00214CB9 mov ecx, [0x008DDA9C]
        c.ecx = c.ecx + c.eax;  // 00214CBF add ecx, eax
        c.esi = Pop(c);  // 00214CC1 pop esi
        W32(c.edi + 0x7C0u, c.ecx);  // 00214CC2 mov [edi+0x7C0], ecx
        c.eax = 0x1u;  // 00214CC8 mov eax, 0x01
        c.edi = Pop(c);  // 00214CCD pop edi
        c.esp = c.esp + 0xB0u;  // 00214CCE add esp, 0xB0
        return Ret(c, 0x4);  // 00214CD4 ret 0x04
    }
    c.eax = R32(c.edi);  // 00214CD7 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00214CD9 movss xmm0, dword ptr [eax+0x140]
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00214CE1 cvtsi2ss xmm1, [0x008DDA9C]
    LoadSS(c, 2, R32(c.edi + 0x2C8u));  // 00214CE9 movss xmm2, dword ptr [edi+0x2C8]
    LoadSS(c, 5, R32(0x83EB20u));  // 00214CF1 movss xmm5, dword ptr [0x0083EB20]
    c.xmm[7] = X86Xmm{};  // 00214CF9 xorps xmm7, xmm7
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00214CFC movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00214D02 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00214D0A movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00214D10 movss xmm0, dword ptr [eax+0x148]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00214D18 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00214D1E movss xmm0, dword ptr [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00214D26 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi + 0x2C4u));  // 00214D2A movss xmm1, dword ptr [edi+0x2C4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00214D32 mulss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00214D36 mulss xmm1, xmm0
    c.xmm[6] = c.xmm[2];  // 00214D3A movaps xmm6, xmm2
    c.xmm[0] = c.xmm[1];  // 00214D3D movaps xmm0, xmm1
    Push(c, c.ebx);  // 00214D40 push ebx
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 00214D41 mulss xmm6, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00214D45 mulss xmm0, xmm1
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00214D49 addss xmm6, xmm0
    fa = c.xmm[5].f[0]; fb = c.xmm[6].f[0];
    c.ebx = c.edi + 0x3C0u;  // 00214D50 lea ebx, [edi+0x3C0]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00214D56 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00214D5C movss [esp+0x24], xmm2
    W32(c.esp + 0x88u, c.xmm[6].u[0]);  // 00214D62 movss [esp+0x88], xmm6
    W32(c.esp + 0x30u, c.ebx);  // 00214D6B mov [esp+0x30], ebx
    if (!(fa > fb)) goto loc_00214DF0;  // 00214D6F jbe 0x00214DF0
    LoadSS(c, 0, R32(c.ebx + 0x39Cu));  // 00214D71 movss xmm0, dword ptr [ebx+0x39C]
    LoadSS(c, 1, R32(c.ebx + 0x3A0u));  // 00214D79 movss xmm1, dword ptr [ebx+0x3A0]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 00214D84 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00214DC0;  // 00214D88 jp 0x00214DC0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[7].f[0]));  // 00214D8D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00214DC0;  // 00214D91 jp 0x00214DC0
    if (int16_t(uint32_t(R16(c.edi + 0x746u))) <= int16_t((c.esi & 0xFFFF))) {  // 00214D9A jnle 0x00214DB2
        CallAt(c, 0x001FFDB0, 0x00214DA1);  // 00214D9C call 0x001FFDB0
        c.ebx = Pop(c);  // 00214DA1 pop ebx
        c.esi = Pop(c);  // 00214DA2 pop esi
        c.eax = 0x1u;  // 00214DA3 mov eax, 0x01
        c.edi = Pop(c);  // 00214DA8 pop edi
        c.esp = c.esp + 0xB0u;  // 00214DA9 add esp, 0xB0
        return Ret(c, 0x4);  // 00214DAF ret 0x04
    }
    c.ebx = Pop(c);  // 00214DB2 pop ebx
    c.esi = Pop(c);  // 00214DB3 pop esi
    c.eax = 0u;  // 00214DB4 xor eax, eax
    c.edi = Pop(c);  // 00214DB6 pop edi
    c.esp = c.esp + 0xB0u;  // 00214DB7 add esp, 0xB0
    return Ret(c, 0x4);  // 00214DBD ret 0x04
loc_00214DC0:
    LoadSS(c, 2, R32(0x830C14u));  // 00214DC0 movss xmm2, dword ptr [0x00830C14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00214DC8 mulss xmm0, xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00214DCC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F270u));  // 00214DD2 movss xmm0, dword ptr [0x0083F270]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00214DDA mulss xmm1, xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00214DDE movss [esp+0x24], xmm1
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00214DE4 movss [esp+0x88], xmm0
    c.xmm[6] = c.xmm[0];  // 00214DED movaps xmm6, xmm0
loc_00214DF0:
    c.edx = R32(c.edi + 0x4u);  // 00214DF0 mov edx, [edi+0x04]
    c.ecx = R32(c.edx + 0x4u);  // 00214DF3 mov ecx, [edx+0x04]
    LoadSS(c, 4, R32(0x83EE38u));  // 00214DF6 movss xmm4, dword ptr [0x0083EE38]
    Push(c, c.ebp);  // 00214DFE push ebp
    c.ebp = 0x1u;  // 00214DFF mov ebp, 0x01
    W32(c.esp + 0xACu, c.esi);  // 00214E04 mov [esp+0xAC], esi
    W32(c.esp + 0xB0u, 0x2u);  // 00214E0B mov dword ptr [esp+0xB0], 0x02
    W32(c.esp + 0xB4u, c.ebp);  // 00214E16 mov [esp+0xB4], ebp
    W32(c.esp + 0xB8u, c.esi);  // 00214E1D mov [esp+0xB8], esi
    W32(c.esp + 0xBCu, c.esi);  // 00214E24 mov [esp+0xBC], esi
    c.ecx = R32(c.esp + c.ecx * 4 + 0xACu);  // 00214E2B mov ecx, [esp+ecx*4+0xAC]
    c.eax = c.ebp;  // 00214E32 mov eax, ebp
    c.eax = c.eax << (c.ecx & 31);  // 00214E34 shl eax, cl
    c.xmm[0] = c.xmm[5];  // 00214E36 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[6].f[0];  // 00214E39 divss xmm0, xmm6
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00214E3D movss [esp+0x94], xmm0
    c.eax = ~c.eax;  // 00214E46 not eax
    W32(c.esp + 0x78u, c.eax);  // 00214E48 mov [esp+0x78], eax
    ua = R32(c.esp + 0xC4u); ub = c.esi;
    W32(c.esp + 0x20u, c.esi);  // 00214E53 mov [esp+0x20], esi
    if (ua == ub) goto loc_00214E9A;  // 00214E57 jz 0x00214E9A
    LoadSS(c, 1, R32(c.edi + 0x7B8u));  // 00214E59 movss xmm1, dword ptr [edi+0x7B8]
    LoadSS(c, 2, R32(0x83F26Cu));  // 00214E61 movss xmm2, dword ptr [0x0083F26C]
    c.xmm[0] = c.xmm[1];  // 00214E69 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00214E6C mulss xmm0, [0x0083EB24]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00214E84;  // 00214E77 jbe 0x00214E84
    fa = c.xmm[4].f[0]; fb = c.xmm[1].f[0];
    c.xmm[0] = c.xmm[2];  // 00214E7C movaps xmm0, xmm2
    if (!(fa > fb)) goto loc_00214E84;  // 00214E7F jbe 0x00214E84
    c.xmm[1] = c.xmm[4];  // 00214E81 movaps xmm1, xmm4
loc_00214E84:
    c.xmm[2] = c.xmm[0];  // 00214E84 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00214E87 mulss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 00214E8B mulss xmm1, xmm1
    W32(c.esp + 0xA4u, c.xmm[2].u[0]);  // 00214E8F movss [esp+0xA4], xmm2
    goto loc_00214EB3;  // 00214E98 jmp 0x00214EB3
loc_00214E9A:
    LoadSS(c, 0, R32(0x83EEFCu));  // 00214E9A movss xmm0, dword ptr [0x0083EEFC]
    LoadSS(c, 1, R32(0x83EE3Cu));  // 00214EA2 movss xmm1, dword ptr [0x0083EE3C]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00214EAA movss [esp+0xA4], xmm0
loc_00214EB3:
    fa = c.xmm[1].f[0]; fb = c.xmm[6].f[0];
    c.xmm[3] = c.xmm[1];  // 00214EB6 movaps xmm3, xmm1
    if (!(fa > fb)) {  // 00214EB9 jnbe 0x00214EBE
        c.xmm[3] = c.xmm[6];  // 00214EBB movaps xmm3, xmm6
    }
    LoadSS(c, 0, R32(c.edi + 0x7BCu));  // 00214EBE movss xmm0, dword ptr [edi+0x7BC]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EC84u)));  // 00214ECD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00214EFA;  // 00214ED1 jp 0x00214EFA
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 00214ED3 movss xmm0, dword ptr [edx+0x18]
    if (c.xmm[0].f[0] > F(c.edi + 0x7BCu)) {  // 00214EDF jbe 0x00214EEB
        LoadSS(c, 0, R32(c.edi + 0x7BCu));  // 00214EE1 movss xmm0, dword ptr [edi+0x7BC]
        goto loc_00214EF0;  // 00214EE9 jmp 0x00214EF0
    }
    LoadSS(c, 0, R32(c.edx + 0x18u));  // 00214EEB movss xmm0, dword ptr [edx+0x18]
loc_00214EF0:
    if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_00214F02;  // 00214EF3 jbe 0x00214F02
    c.xmm[0] = c.xmm[4];  // 00214EF5 movaps xmm0, xmm4
    goto loc_00214F02;  // 00214EF8 jmp 0x00214F02
loc_00214EFA:
    LoadSS(c, 0, R32(c.edi + 0x7BCu));  // 00214EFA movss xmm0, dword ptr [edi+0x7BC]
loc_00214F02:
    c.xmm[2] = c.xmm[0];  // 00214F02 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00214F05 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.edi + 0x2A4u));  // 00214F09 movss xmm0, dword ptr [edi+0x2A4]
    W32(c.esp + 0xA8u, c.xmm[2].u[0]);  // 00214F11 movss [esp+0xA8], xmm2
    LoadSS(c, 2, R32(c.edi + 0x2A0u));  // 00214F1A movss xmm2, dword ptr [edi+0x2A0]
    c.xmm[4] = c.xmm[2];  // 00214F22 movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00214F25 mulss xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 00214F29 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00214F2C mulss xmm2, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00214F30 addss xmm4, xmm2
    fa = c.xmm[4].f[0]; fb = c.xmm[5].f[0];
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 00214F37 mov byte ptr [esp+0x1F], 0x01
    if (!(fa >= fb)) {  // 00214F3C jnb 0x00214F43
        W8(c.esp + 0x1Fu, uint8_t(0x0u));  // 00214F3E mov byte ptr [esp+0x1F], 0x00
    }
    c.eax = R32(c.edi + 0x7C8u);  // 00214F43 mov eax, [edi+0x7C8]
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x7DFu)));  // 00214F49 mov cl, byte ptr [edi+0x7DF]
    W8(c.esp + 0x4Fu, uint8_t((c.eax == c.edi) ? 1u : 0u));  // 00214F51 setz byte ptr [esp+0x4F]
    if ((c.ecx & 0xFF) == 0) {  // 00214F58 jnz 0x00214F63
        ua = c.eax; ub = c.esi;
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 00214F5C mov byte ptr [esp+0x13], 0x00
        if (ua == ub) goto loc_00214F68;  // 00214F61 jz 0x00214F68
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00214F63 mov byte ptr [esp+0x13], 0x01
loc_00214F68:
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00214F68 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = F(c.ebx + 0x3B4u);
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00214F77 movss [esp+0x18], xmm3
    W32(c.esp + 0x30u, c.esi);  // 00214F7D mov [esp+0x30], esi
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00214F81 movss [esp+0x90], xmm1
    W32(c.esp + 0x48u, c.esi);  // 00214F8A mov [esp+0x48], esi
    W32(c.esp + 0x68u, c.ebp);  // 00214F8E mov [esp+0x68], ebp
    if (!(fa >= fb)) {  // 00214F92 jnb 0x00214F98
        W32(c.esp + 0x68u, c.esi);  // 00214F94 mov [esp+0x68], esi
    }
    if (R32(c.edi + 0x278u) == c.ebp) {  // 00214F9E jnz 0x00214FC6
        LoadSS(c, 0, R32(0x8DDAA0u));  // 00214FA0 movss xmm0, dword ptr [0x008DDAA0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00214FA8 mulss xmm0, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 00214FB0 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00214FB3 mulss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00214FB7 mulss xmm1, xmm6
        W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00214FBB movss [esp+0x98], xmm1
        goto loc_00214FCF;  // 00214FC4 jmp 0x00214FCF
    }
    W32(c.esp + 0x98u, c.xmm[7].u[0]);  // 00214FC6 movss [esp+0x98], xmm7
loc_00214FCF:
    c.ebp = R32(0x985378u);  // 00214FCF mov ebp, [0x00985378]
    c.edx = c.ebp + 0xC60u;  // 00214FD5 lea edx, [ebp+0xC60]
    if (c.ebp >= c.edx) goto loc_00215676;  // 00214FDD jnb 0x00215676
loc_00214FE3:
    c.eax = R32(c.ebp + 0x5Cu);  // 00214FE3 mov eax, [ebp+0x5C]
    if (int32_t(c.eax) < 0) goto loc_00215520;  // 00214FE8 jl 0x00215520
    c.ecx = R32(c.ebp + 0x4u);  // 00214FEE mov ecx, [ebp+0x04]
    c.eax = 0x1u;  // 00214FF1 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00214FF6 shl eax, cl
    c.eax = c.eax & R32(c.esp + 0x78u);  // 00214FF8 and eax, [esp+0x78]
    c.ecx = R32(c.ebp);  // 00214FFC mov ecx, [ebp]
    c.esi = R32(c.ecx + 0x240u);  // 00214FFF mov esi, [ecx+0x240]
    f_215007 = c.eax != 0;  // 00215005 neg eax (the flags 00215007 uses)
    c.eax = 0u - c.eax;  // 00215005 neg eax
    SetLow8(c.eax, (c.eax & 0xFF) - (c.eax & 0xFF) - ((f_215007) ? 1u : 0u));  // 00215007 sbb al, al
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 00215009 inc al
    if (c.esi != 0) {  // 0021500D jz 0x00215020
        if ((c.eax & 0xFF) != 0) goto loc_00215520;  // 00215011 jnz 0x00215520
        if (c.ebp == R32(c.edi + 0x4u)) goto loc_00215520;  // 0021501A jz 0x00215520
    }
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00215020 movss xmm1, dword ptr [ecx+0x28]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00215025 movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 4, R32(c.ecx + 0x20u));  // 0021502B movss xmm4, dword ptr [ecx+0x20]
    LoadSS(c, 5, R32(c.ecx + 0x24u));  // 00215030 movss xmm5, dword ptr [ecx+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00215035 subss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00215039 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0021503C mulss xmm1, xmm0
    fa = c.xmm[1].f[0]; fb = F(0x83EB6Cu);
    W32(c.esp + 0x5Cu, c.xmm[4].u[0]);  // 00215047 movss [esp+0x5C], xmm4
    W32(c.esp + 0x60u, c.xmm[5].u[0]);  // 0021504D movss [esp+0x60], xmm5
    if (fa >= fb) goto loc_00215520;  // 00215053 jnb 0x00215520
    c.xmm[2] = c.xmm[4];  // 00215059 movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x50u);  // 0021505C subss xmm2, [esp+0x50]
    c.xmm[3] = c.xmm[5];  // 00215062 movaps xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x54u);  // 00215065 subss xmm3, [esp+0x54]
    c.xmm[0] = c.xmm[3];  // 0021506B movaps xmm0, xmm3
    c.xmm[1] = c.xmm[2];  // 0021506E movaps xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00215071 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00215075 mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00215079 addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x18u);
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 00215082 movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[3].u[0]);  // 00215088 movss [esp+0x80], xmm3
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00215091 movss [esp+0x14], xmm0
    if (fa >= fb) goto loc_00215520;  // 00215097 jnb 0x00215520
    c.xmm[0] = c.xmm[3];  // 0021509D movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002150A0 mulss xmm0, [esp+0x28]
    c.xmm[1] = c.xmm[2];  // 002150A6 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002150A9 mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002150AF addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x98u);  // 002150B3 subss xmm0, [esp+0x98]
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002150BF movss [esp+0x2C], xmm0
    if (!(fa >= fb)) goto loc_002150F8;  // 002150C5 jb 0x002150F8
    c.edx = R32(c.esp + 0x34u);  // 002150C7 mov edx, [esp+0x34]
    LoadSS(c, 1, R32(c.edx + 0x3ACu));  // 002150CB movss xmm1, dword ptr [edx+0x3AC]
    LoadSS(c, 6, R32(c.edx + 0x3A8u));  // 002150D3 movss xmm6, dword ptr [edx+0x3A8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002150DB mulss xmm1, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002150DF mulss xmm6, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002150E3 addss xmm1, xmm6
    if (!(c.xmm[7].f[0] >= c.xmm[1].f[0])) goto loc_002150F8;  // 002150EA jb 0x002150F8
    c.edx = R32(c.esp + 0x68u);  // 002150EC mov edx, [esp+0x68]
    if (c.edx == 0) goto loc_00215520;  // 002150F2 jz 0x00215520
loc_002150F8:
    LoadSS(c, 1, R32(0x83EE3Cu));  // 002150F8 movss xmm1, dword ptr [0x0083EE3C]
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 00215105 jbe 0x0021510B
        SetLow8(c.ebx, 0x1u);  // 00215107 mov bl, 0x01
        goto loc_0021510D;  // 00215109 jmp 0x0021510D
    }
    SetLow8(c.ebx, 0u);  // 0021510B xor bl, bl
loc_0021510D:
    ua = c.esi;
    W8(c.esp + 0x1Eu, uint8_t((c.ebx & 0xFF)));  // 0021510F mov byte ptr [esp+0x1E], bl
    if (ua == 0) goto loc_00215368;  // 00215113 jz 0x00215368
    c.ecx = c.esi;  // 00215119 mov ecx, esi
    CallAt(c, 0x001FD6F0, 0x00215120);  // 0021511B call 0x001FD6F0
    c.eax = R32(c.esi + 0x7C8u);  // 00215120 mov eax, [esi+0x7C8]
    if (c.eax != 0) goto loc_00215171;  // 00215128 jnz 0x00215171
    c.eax = R32(c.esi + 0x1390u);  // 0021512A mov eax, [esi+0x1390]
    if (c.eax != 0) goto loc_00215171;  // 00215132 jnz 0x00215171
    c.xmm[6].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00215134 cvtsi2ss xmm6, [0x008DDA9C]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 0021513C movss xmm1, dword ptr [0x0083EB9C]
    LoadSS(c, 7, R32(c.esi + 0x2C8u));  // 00215144 movss xmm7, dword ptr [esi+0x2C8]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[6].f[0];  // 0021514C divss xmm1, xmm6
    LoadSS(c, 6, R32(c.esi + 0x2C4u));  // 00215150 movss xmm6, dword ptr [esi+0x2C4]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 00215158 mulss xmm7, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0021515C mulss xmm6, xmm1
    W32(c.esp + 0x3Cu, c.xmm[7].u[0]);  // 00215160 movss [esp+0x3C], xmm7
    c.xmm[7] = X86Xmm{};  // 00215166 xorps xmm7, xmm7
    W32(c.esp + 0x38u, c.xmm[6].u[0]);  // 00215169 movss [esp+0x38], xmm6
    goto loc_00215180;  // 0021516F jmp 0x00215180
loc_00215171:
    W32(c.esp + 0x3Cu, c.xmm[7].u[0]);  // 00215171 movss [esp+0x3C], xmm7
    W32(c.esp + 0x38u, c.xmm[7].u[0]);  // 00215177 movss [esp+0x38], xmm7
    c.xmm[6] = c.xmm[7];  // 0021517D movaps xmm6, xmm7
loc_00215180:
    if ((c.ebx & 0xFF) == 0) goto loc_002151E2;  // 00215182 jz 0x002151E2
    c.eax = R32(c.edi + 0x1390u);  // 00215184 mov eax, [edi+0x1390]
    if (c.eax != 0) goto loc_002151E2;  // 0021518C jnz 0x002151E2
    c.ebx = c.esi + 0x39Cu;  // 0021518E lea ebx, [esi+0x39C]
    c.eax = c.ebx;  // 00215194 mov eax, ebx
    CallAt(c, 0x00013860, 0x0021519B);  // 00215196 call 0x00013860
    if (c.eax == 0) goto loc_002151B8;  // 0021519D jz 0x002151B8
    c.eax = c.ebx;  // 0021519F mov eax, ebx
    CallAt(c, 0x00013860, 0x002151A6);  // 002151A1 call 0x00013860
    c.ecx = R32(c.eax + 0x244u);  // 002151A6 mov ecx, [eax+0x244]
    if (c.ecx == 0) goto loc_002151B8;  // 002151AE jz 0x002151B8
    c.eax = R32(c.esi);  // 002151B0 mov eax, [esi]
    W32(c.edi + 0x1390u, c.eax);  // 002151B2 mov [edi+0x1390], eax
loc_002151B8:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002151B8 movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x80u));  // 002151BE movss xmm3, dword ptr [esp+0x80]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 002151C7 movss xmm2, dword ptr [esp+0x7C]
    LoadSS(c, 5, R32(c.esp + 0x60u));  // 002151CD movss xmm5, dword ptr [esp+0x60]
    LoadSS(c, 4, R32(c.esp + 0x5Cu));  // 002151D3 movss xmm4, dword ptr [esp+0x5C]
    c.xmm[7] = X86Xmm{};  // 002151D9 xorps xmm7, xmm7
loc_002151DC:
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 002151DC movss xmm6, dword ptr [esp+0x38]
loc_002151E2:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Fu)));  // 002151E2 mov al, byte ptr [esp+0x4F]
    if ((c.eax & 0xFF) != 0) goto loc_0021527C;  // 002151E8 jnz 0x0021527C
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 002151EE movss xmm1, dword ptr [esp+0x3C]
    c.xmm[7] = c.xmm[1];  // 002151F4 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002151F7 mulss xmm7, xmm1
    c.xmm[1] = c.xmm[6];  // 002151FB movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002151FE mulss xmm1, xmm6
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 00215202 addss xmm7, xmm1
    fa = c.xmm[7].f[0]; fb = F(0x83EB20u);
    c.xmm[7] = X86Xmm{};  // 0021520D xorps xmm7, xmm7
    if (!(fa >= fb)) goto loc_0021527C;  // 00215210 jb 0x0021527C
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00215212 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] >= F(c.esp + 0x90u)) goto loc_00215520;  // 00215220 jnb 0x00215520
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00215226 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0021522C mulss xmm1, [esp+0x28]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x24u));  // 00215232 mulss xmm6, [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00215238 addss xmm1, xmm6
    if (!(c.xmm[7].f[0] > c.xmm[1].f[0])) goto loc_002153A1;  // 0021523F jbe 0x002153A1
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00215245 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) goto loc_002153EF;  // 0021524B jnz 0x002153EF
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Fu)));  // 00215251 mov al, byte ptr [esp+0x1F]
    if ((c.eax & 0xFF) == 0) {  // 00215257 jnz 0x00215265
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Eu)));  // 00215259 mov al, byte ptr [esp+0x1E]
        if ((c.eax & 0xFF) != 0) goto loc_002153EF;  // 0021525F jnz 0x002153EF
    }
    c.ecx = R32(c.ebp);  // 00215265 mov ecx, [ebp]
    c.eax = R32(c.ecx + 0x224u);  // 00215268 mov eax, [ecx+0x224]
    c.edx = R32(c.edi);  // 0021526E mov edx, [edi]
    if (R32(c.edx + 0x224u) <= c.eax) goto loc_00215520;  // 00215276 jbe 0x00215520
loc_0021527C:
    c.eax = R32(c.esp + 0x68u);  // 0021527C mov eax, [esp+0x68]
    if (c.eax != 0) goto loc_00215510;  // 00215282 jnz 0x00215510
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x94u));  // 00215288 mulss xmm0, [esp+0x94]
    c.ebx = R32(c.esp + 0x34u);  // 00215291 mov ebx, [esp+0x34]
    c.edx = R32(c.ebp);  // 00215295 mov edx, [ebp]
    c.eax = R32(c.ebx + 0x38Cu);  // 00215298 mov eax, [ebx+0x38C]
    ua = R32(c.edx + 0x224u); ub = c.eax;
    c.xmm[6] = c.xmm[0];  // 002152A4 movaps xmm6, xmm0
    c.xmm[0] = c.xmm[7];  // 002152A7 movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 002152AA subss xmm0, xmm6
    c.xmm[1] = c.xmm[0];  // 002152AE movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002152B1 mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002152B7 mulss xmm0, [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002152BD addss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002152C1 addss xmm0, xmm3
    W32(c.esp + 0x2Cu, c.xmm[6].u[0]);  // 002152C5 movss [esp+0x2C], xmm6
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 002152CB movss [esp+0x9C], xmm1
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 002152D4 movss [esp+0xA0], xmm0
    if (ua != ub) goto loc_002155B6;  // 002152DD jnz 0x002155B6
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002152E3 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00215425;  // 002152E9 jz 0x00215425
    if (uint32_t(R16(c.ebx + 0x384u)) == 0x0u) {  // 002152F7 jnz 0x00215306
        if ((uint32_t(R8(c.ebx + 0x3BCu)) & 0x2u) == 0) goto loc_002155B6;  // 00215300 jz 0x002155B6
    }
    if ((uint32_t(R8(c.ebx + 0x3BCu)) & 0x1u) != 0) goto loc_002155B6;  // 0021530D jnz 0x002155B6
    x87_push(c, double(F(c.esp + 0x14u)));  // 00215313 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x0021531C);  // 00215317 call 0x0033ACF4
    FstpF(c, c.esp + 0x44u);  // 0021531C fstp [esp+0x44]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00215320 fld [esp+0x44]
    c.xmm[7] = X86Xmm{};  // 00215324 xorps xmm7, xmm7
    { uint32_t ea = (uint32_t)(0x83F26Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00215327 fadd [0x0083F26C]
    x87_push(c, double(F(c.ebx + 0x3B0u)));  // 0021532D fld [ebx+0x3B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00215333 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00215335 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00215337 fstp st0
    if (da > db) goto loc_00215510;  // 00215339 jnbe 0x00215510
    LoadSS(c, 1, R32(c.esp + 0x9Cu));  // 0021533F movss xmm1, dword ptr [esp+0x9C]
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 00215348 movss xmm6, dword ptr [esp+0x2C]
    LoadSS(c, 5, R32(c.esp + 0x60u));  // 0021534E movss xmm5, dword ptr [esp+0x60]
    LoadSS(c, 4, R32(c.esp + 0x5Cu));  // 00215354 movss xmm4, dword ptr [esp+0x5C]
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 0021535A movss xmm0, dword ptr [esp+0xA0]
    goto loc_002155B9;  // 00215363 jmp 0x002155B9
loc_00215368:
    if ((R32(c.edi + 0x310u) & 0x2000000u) == 0) goto loc_00215520;  // 00215372 jz 0x00215520
    if ((c.eax & 0xFF) != 0) goto loc_0021527C;  // 0021537A jnz 0x0021527C
    c.ecx = R32(c.ecx + 0x23Cu);  // 00215380 mov ecx, [ecx+0x23C]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00215386 movss xmm1, dword ptr [ecx+0x10]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0021538B movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00215391 movss xmm1, dword ptr [ecx+0x14]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00215396 movss [esp+0x3C], xmm1
    goto loc_002151DC;  // 0021539C jmp 0x002151DC
loc_002153A1:
    LoadSS(c, 1, R32(c.esp + 0x98u));  // 002153A1 movss xmm1, dword ptr [esp+0x98]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002153AA addss xmm0, xmm1
    if (c.xmm[7].f[0] >= c.xmm[0].f[0]) goto loc_00215520;  // 002153B1 jnb 0x00215520
    if (c.esi == 0) goto loc_002153EF;  // 002153B9 jz 0x002153EF
    c.eax = R32(c.ebp);  // 002153BB mov eax, [ebp]
    c.ecx = R32(c.edi);  // 002153BE mov ecx, [edi]
    c.eax = R32(c.eax + 0x224u);  // 002153C0 mov eax, [eax+0x224]
    if (R32(c.ecx + 0x224u) <= c.eax) goto loc_002153EF;  // 002153CC jbe 0x002153EF
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002153CE movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002153D4 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002153D8 movss xmm3, dword ptr [esp+0x38]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002153DE mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002153E2 addss xmm0, xmm3
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00215520;  // 002153E9 jnbe 0x00215520
loc_002153EF:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002153EF movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 002153F5 movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002153FE movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00215404 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0021540D movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x48u, c.ebp);  // 00215413 mov [esp+0x48], ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00215417 movss [esp+0x88], xmm0
    goto loc_00215520;  // 00215420 jmp 0x00215520
loc_00215425:
    if (R32(c.edi + 0x278u) != 0x1u) goto loc_002155B6;  // 0021542C jnz 0x002155B6
    c.eax = R32(0x98540Cu);  // 00215432 mov eax, [0x0098540C]
    if (int32_t(c.eax) >= int32_t(R32(c.edi + 0x7C4u))) goto loc_002155B6;  // 0021543D jnl 0x002155B6
    c.xmm[7] = X86Xmm{};  // 00215443 xorps xmm7, xmm7
    if (c.xmm[7].f[0] >= c.xmm[6].f[0]) goto loc_00215520;  // 00215449 jnb 0x00215520
    c.xmm[2] = c.xmm[0];  // 0021544F movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00215452 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 00215456 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00215459 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0021545D addss xmm2, xmm0
    if (c.xmm[2].f[0] >= F(0x83EE3Cu)) goto loc_00215520;  // 00215468 jnb 0x00215520
loc_0021546E:
    c.edx = c.esp + 0x6Cu;  // 0021546E lea edx, [esp+0x6C]
    c.esi = c.esp + 0x50u;  // 00215472 lea esi, [esp+0x50]
    c.ecx = c.ebx;  // 00215476 mov ecx, ebx
    CallAt(c, 0x001FABD0, 0x0021547D);  // 00215478 call 0x001FABD0
    if (c.eax == 0) goto loc_00215510;  // 0021547F jz 0x00215510
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x6Cu);  // 00215485 subss xmm4, [esp+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x70u);  // 0021548B subss xmm5, [esp+0x70]
    c.xmm[2] = c.xmm[4];  // 00215491 movaps xmm2, xmm4
    c.xmm[3] = c.xmm[5];  // 00215494 movaps xmm3, xmm5
    c.xmm[0] = c.xmm[3];  // 00215497 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0021549A mulss xmm0, [esp+0x28]
    c.xmm[1] = c.xmm[2];  // 002154A0 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002154A3 mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002154A9 addss xmm0, xmm1
    if (c.xmm[7].f[0] >= c.xmm[0].f[0]) goto loc_00215510;  // 002154B0 jnb 0x00215510
loc_002154B2:
    LoadSS(c, 1, R32(c.ebx + 0x3ACu));  // 002154B2 movss xmm1, dword ptr [ebx+0x3AC]
    LoadSS(c, 0, R32(c.ebx + 0x3A8u));  // 002154BA movss xmm0, dword ptr [ebx+0x3A8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002154C2 mulss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002154C6 mulss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002154CA addss xmm1, xmm0
    if (c.xmm[7].f[0] >= c.xmm[1].f[0]) goto loc_00215520;  // 002154D1 jnb 0x00215520
    c.xmm[0] = c.xmm[7];  // 002154D3 movaps xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002154D6 subss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002154DA movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x3ACu));  // 002154DD mulss xmm0, [ebx+0x3AC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x3A8u));  // 002154E5 mulss xmm1, [ebx+0x3A8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002154ED addss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002154F1 addss xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 002154F5 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002154F8 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002154FC movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002154FF mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00215503 addss xmm2, xmm0
    if (c.xmm[2].f[0] >= F(0x83EE3Cu)) goto loc_00215520;  // 0021550E jnb 0x00215520
loc_00215510:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00215510 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00215516 movss [esp+0x18], xmm0
    W32(c.esp + 0x30u, c.ebp);  // 0021551C mov [esp+0x30], ebp
loc_00215520:
    c.ecx = R32(0x985378u);  // 00215520 mov ecx, [0x00985378]
    c.ebp = c.ebp + 0x60u;  // 00215526 add ebp, 0x60
    c.ecx = c.ecx + 0xC60u;  // 00215529 add ecx, 0xC60
    if (c.ebp < c.ecx) goto loc_00214FE3;  // 00215531 jb 0x00214FE3
    c.edx = R32(c.esp + 0x48u);  // 00215537 mov edx, [esp+0x48]
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 0021553B movss xmm5, dword ptr [esp+0x18]
    c.ebp = 0u;  // 00215541 xor ebp, ebp
    if (c.edx == c.ebp) goto loc_00215682;  // 00215545 jz 0x00215682
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 0021554B movss xmm0, dword ptr [esp+0x90]
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) goto loc_00215682;  // 00215557 jbe 0x00215682
    c.eax = R32(c.edx);  // 0021555D mov eax, [edx]
    c.eax = R32(c.eax + 0x240u);  // 0021555F mov eax, [eax+0x240]
    if (c.eax == c.ebp) goto loc_00215EFE;  // 00215567 jz 0x00215EFE
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 0021556D movss xmm1, dword ptr [esp+0x88]
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 00215576 movss xmm2, dword ptr [esp+0x84]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0021557F mulss xmm1, [esp+0x28]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 00215585 mulss xmm2, [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0021558B addss xmm1, xmm2
    if (c.xmm[7].f[0] > c.xmm[1].f[0]) goto loc_00215EFE;  // 00215592 jnbe 0x00215EFE
    c.eax = R32(c.eax + 0x250u);  // 00215598 mov eax, [eax+0x250]
    if (c.eax != 0x987B98u) goto loc_0021564A;  // 002155A3 jnz 0x0021564A
    W32(c.esp + 0x20u, 0x2u);  // 002155A9 mov dword ptr [esp+0x20], 0x02
    goto loc_00215682;  // 002155B1 jmp 0x00215682
loc_002155B6:
    c.xmm[7] = X86Xmm{};  // 002155B6 xorps xmm7, xmm7
loc_002155B9:
    c.xmm[2] = c.xmm[0];  // 002155B9 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002155BC mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002155C0 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002155C3 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002155C7 addss xmm2, xmm0
    if (!(c.xmm[2].f[0] >= F(0x83EEFCu))) goto loc_00215615;  // 002155D2 jb 0x00215615
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002155D4 movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] >= F(0x83F268u)) goto loc_00215520;  // 002155E1 jnb 0x00215520
    c.edx = c.esp + 0x6Cu;  // 002155E7 lea edx, [esp+0x6C]
    c.esi = c.esp + 0x50u;  // 002155EB lea esi, [esp+0x50]
    c.ecx = c.ebx;  // 002155EF mov ecx, ebx
    CallAt(c, 0x001FABD0, 0x002155F6);  // 002155F1 call 0x001FABD0
    if (c.eax == 0) goto loc_00215520;  // 002155F8 jz 0x00215520
loc_002155FE:
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x6Cu);  // 002155FE subss xmm4, [esp+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x70u);  // 00215604 subss xmm5, [esp+0x70]
    c.xmm[2] = c.xmm[4];  // 0021560A movaps xmm2, xmm4
    c.xmm[3] = c.xmm[5];  // 0021560D movaps xmm3, xmm5
    goto loc_002154B2;  // 00215610 jmp 0x002154B2
loc_00215615:
    if (!(c.xmm[7].f[0] >= c.xmm[6].f[0])) goto loc_0021546E;  // 00215618 jb 0x0021546E
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0021561E movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] >= F(0x83F268u)) goto loc_00215520;  // 0021562B jnb 0x00215520
    c.edx = c.esp + 0x6Cu;  // 00215631 lea edx, [esp+0x6C]
    c.esi = c.esp + 0x50u;  // 00215635 lea esi, [esp+0x50]
    c.ecx = c.ebx;  // 00215639 mov ecx, ebx
    CallAt(c, 0x001FABD0, 0x00215640);  // 0021563B call 0x001FABD0
    if (c.eax == 0) goto loc_00215510;  // 00215642 jz 0x00215510
    goto loc_002155FE;  // 00215648 jmp 0x002155FE
loc_0021564A:
    if (c.eax != 0x987BE8u) goto loc_00215665;  // 0021564F jnz 0x00215665
    if (!(c.xmm[0].f[0] >= F(c.esp + 0xA4u))) goto loc_00215665;  // 00215659 jb 0x00215665
    W32(c.esp + 0x20u, 0x2u);  // 0021565B mov dword ptr [esp+0x20], 0x02
    goto loc_00215682;  // 00215663 jmp 0x00215682
loc_00215665:
    c.esi = c.edx;  // 00215665 mov esi, edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00215667 movss [esp+0x18], xmm0
    W32(c.esp + 0x30u, c.esi);  // 0021566D mov [esp+0x30], esi
    c.xmm[5] = c.xmm[0];  // 00215671 movaps xmm5, xmm0
    goto loc_00215686;  // 00215674 jmp 0x00215686
loc_00215676:
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 00215676 movss xmm5, dword ptr [esp+0x18]
    c.edx = R32(c.esp + 0x48u);  // 0021567C mov edx, [esp+0x48]
    c.ebp = 0u;  // 00215680 xor ebp, ebp
loc_00215682:
    c.esi = R32(c.esp + 0x30u);  // 00215682 mov esi, [esp+0x30]
loc_00215686:
    ua = c.esi; ub = c.ebp;
    W32(c.edi + 0x7C8u, c.ebp);  // 00215688 mov [edi+0x7C8], ebp
    W32(c.edi + 0x7CCu, c.ebp);  // 0021568E mov [edi+0x7CC], ebp
    if (ua == ub) goto loc_00215F53;  // 00215694 jz 0x00215F53
    if (R32(0x94D744u) != c.ebp) goto loc_00215F53;  // 002156A0 jnz 0x00215F53
    c.edx = R32(c.esi);  // 002156A6 mov edx, [esi]
    c.ebx = R32(c.esp + 0x34u);  // 002156A8 mov ebx, [esp+0x34]
    c.eax = R32(c.edx + 0x224u);  // 002156AC mov eax, [edx+0x224]
    if (R32(c.ebx + 0x38Cu) != c.eax) {  // 002156B8 jz 0x002156DE
        W32(c.edi + 0x7C4u, c.ebp);  // 002156BA mov [edi+0x7C4], ebp
        if (int16_t(uint32_t(R16(c.ebx + 0x384u))) < int16_t((c.ebp & 0xFFFF))) {  // 002156C7 jnl 0x002156D0
            W16(c.ebx + 0x384u, uint16_t((c.ebp & 0xFFFF)));  // 002156C9 mov word ptr [ebx+0x384], bp
        }
        c.eax = R32(c.esi);  // 002156D0 mov eax, [esi]
        c.ecx = R32(c.eax + 0x224u);  // 002156D2 mov ecx, [eax+0x224]
        W32(c.ebx + 0x38Cu, c.ecx);  // 002156D8 mov [ebx+0x38C], ecx
    }
    c.ecx = R32(c.esi + 0x4u);  // 002156DE mov ecx, [esi+0x04]
    c.eax = R32(c.esp + 0x78u);  // 002156E1 mov eax, [esp+0x78]
    c.edx = 0x1u;  // 002156E5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002156EA shl edx, cl
    if ((c.eax & c.edx) == 0) {  // 002156EE jnz 0x0021572E
        if (c.xmm[5].f[0] >= F(0x83EEFCu)) goto loc_00216066;  // 002156F7 jnb 0x00216066
        c.ecx = R32(c.edi + 0x4u);  // 002156FD mov ecx, [edi+0x04]
        if (R32(c.ecx + 0x3Cu) == c.esi) {  // 00215703 jnz 0x0021570A
            CallAt(c, 0x001FFDB0, 0x0021570A);  // 00215705 call 0x001FFDB0
        }
        c.edx = R32(0x98540Cu);  // 0021570A mov edx, [0x0098540C]
        c.ebp = Pop(c);  // 00215710 pop ebp
        c.ebx = Pop(c);  // 00215711 pop ebx
        c.edx = c.edx + 0x1F4u;  // 00215712 add edx, 0x1F4
        c.esi = Pop(c);  // 00215718 pop esi
        W32(c.edi + 0x7C0u, c.edx);  // 00215719 mov [edi+0x7C0], edx
        c.eax = 0x1u;  // 0021571F mov eax, 0x01
        c.edi = Pop(c);  // 00215724 pop edi
        c.esp = c.esp + 0xB0u;  // 00215725 add esp, 0xB0
        return Ret(c, 0x4);  // 0021572B ret 0x04
    }
    c.eax = R32(c.esi);  // 0021572E mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00215730 movss xmm0, dword ptr [eax+0x140]
    c.ebp = R32(c.eax + 0x240u);  // 00215738 mov ebp, [eax+0x240]
    c.ecx = R32(c.ebx + 0x3BCu);  // 0021573E mov ecx, [ebx+0x3BC]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00215744 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0021574A movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00215752 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00215758 movss xmm0, dword ptr [eax+0x148]
    c.eax = R32(c.edi + 0x278u);  // 00215760 mov eax, [edi+0x278]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x78u, c.ebp);  // 00215769 mov [esp+0x78], ebp
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0021576D movss [esp+0x64], xmm0
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00215773 mov byte ptr [esp+0x13], 0x00
    if (ua != ub) {  // 00215778 jz 0x00215781
        if (((c.ecx & 0xFF) & 0x2u) == 0) goto loc_0021579C;  // 0021577D jz 0x0021579C
        goto loc_00215786;  // 0021577F jmp 0x00215786
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) goto loc_002157A6;  // 00215784 jnz 0x002157A6
loc_00215786:
    LoadSS(c, 0, R32(0x83EB3Cu));  // 00215786 movss xmm0, dword ptr [0x0083EB3C]
    if (!(c.xmm[0].f[0] > F(c.ebx + 0x3B0u))) goto loc_002157A6;  // 00215795 jbe 0x002157A6
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_002157A6;  // 0021579A jnz 0x002157A6
loc_0021579C:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0021579C mov byte ptr [esp+0x13], 0x01
    goto loc_00215D4F;  // 002157A1 jmp 0x00215D4F
loc_002157A6:
    LoadSS(c, 4, R32(c.esp + 0x50u));  // 002157A6 movss xmm4, dword ptr [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 002157AC movss xmm3, dword ptr [esp+0x54]
loc_002157B2:
    c.eax = R32(0x98540Cu);  // 002157B2 mov eax, [0x0098540C]
    if (int32_t(c.eax) < int32_t(R32(c.edi + 0x7C4u))) goto loc_00216066;  // 002157BD jl 0x00216066
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x380u)))));  // 002157C3 movsx ecx, word ptr [ebx+0x380]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x384u)))));  // 002157CA movsx edx, word ptr [ebx+0x384]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x388u)))));  // 002157D1 movsx eax, word ptr [ebx+0x388]
    c.esi = c.ecx;  // 002157D8 mov esi, ecx
    c.esi = c.esi - c.edx;  // 002157DA sub esi, edx
    c.esi = c.esi - 1u;  // 002157DC dec esi
    if (int32_t(c.esi) > int32_t(c.eax)) c.esi = c.eax;  // 002157DF cmovnle esi, eax
    c.ecx = c.ecx - 1u;  // 002157E2 dec ecx
    if (c.esi == c.ecx) {  // 002157E5 jnz 0x00215815
        c.xmm[1] = c.xmm[3];  // 002157E7 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x3D0u);  // 002157EA subss xmm1, [ebx+0x3D0]
        c.xmm[2] = c.xmm[1];  // 002157F2 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002157F5 mulss xmm2, xmm1
        c.xmm[0] = c.xmm[4];  // 002157F9 movaps xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x3CCu);  // 002157FC subss xmm0, [ebx+0x3CC]
        c.xmm[1] = c.xmm[0];  // 00215804 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00215807 mulss xmm1, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021580B addss xmm2, xmm1
        if (c.xmm[2].f[0] >= c.xmm[5].f[0]) goto loc_00215865;  // 00215812 jnb 0x00215865
        c.esi = c.esi - 1u;  // 00215814 dec esi
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x386u)))));  // 00215815 movsx eax, word ptr [ebx+0x386]
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00215865;  // 0021581E jl 0x00215865
    c.eax = c.esi;  // 00215820 mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 00215822 imul eax, eax, 0x1C
    c.eax = c.eax + c.ebx;  // 00215825 add eax, ebx
    goto loc_00215830;  // 00215827 jmp 0x00215830
loc_00215830:
    c.xmm[1] = c.xmm[3];  // 00215830 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 00215833 subss xmm1, [eax+0x04]
    c.xmm[2] = c.xmm[1];  // 00215838 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021583B mulss xmm2, xmm1
    c.xmm[0] = c.xmm[4];  // 0021583F movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 00215842 subss xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 00215846 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00215849 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021584D addss xmm2, xmm1
    if (c.xmm[2].f[0] >= c.xmm[5].f[0]) goto loc_00215865;  // 00215854 jnb 0x00215865
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x386u)))));  // 00215856 movsx ecx, word ptr [ebx+0x386]
    c.esi = c.esi - 1u;  // 0021585D dec esi
    c.eax = c.eax - 0x1Cu;  // 0021585E sub eax, 0x1C
    if (int32_t(c.esi) >= int32_t(c.ecx)) goto loc_00215830;  // 00215863 jnl 0x00215830
loc_00215865:
    LoadSS(c, 0, R32(c.ebx + 0x3B8u));  // 00215865 movss xmm0, dword ptr [ebx+0x3B8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 00215870 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00215874 jnp 0x002158A6
        x87_push(c, double(F(c.esp + 0x18u)));  // 00215876 fld [esp+0x18]
        CallAt(c, 0x0033ACF4, 0x0021587F);  // 0021587A call 0x0033ACF4
        FstpF(c, c.esp + 0x44u);  // 0021587F fstp [esp+0x44]
        x87_push(c, double(F(c.esp + 0x44u)));  // 00215883 fld [esp+0x44]
        { uint32_t ea = (uint32_t)(0x83F26Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00215887 fadd [0x0083F26C]
        x87_push(c, double(F(c.ebx + 0x3B0u)));  // 0021588D fld [ebx+0x3B0]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00215893 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00215895 fstp st0
        if (da >= db) {  // 00215897 jb 0x002158A3
            W32(c.esp + 0x48u, 0x1u);  // 00215899 mov dword ptr [esp+0x48], 0x01
            goto loc_002158BD;  // 002158A1 jmp 0x002158BD
        }
        c.xmm[7] = X86Xmm{};  // 002158A3 xorps xmm7, xmm7
    }
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x386u)))));  // 002158A6 movsx edx, word ptr [ebx+0x386]
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x48u, 0x0u);  // 002158AF mov dword ptr [esp+0x48], 0x00
    if (int32_t(ua) < int32_t(ub)) goto loc_00215BF0;  // 002158B7 jl 0x00215BF0
loc_002158BD:
    x87_push(c, double(F(c.esp + 0x28u)));  // 002158BD fld [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002158C1 movss xmm0, dword ptr [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002158C7 fmul [esp+0x28]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002158CB movss [esp+0x84], xmm0
    x87_push(c, double(F(c.esp + 0x24u)));  // 002158D4 fld [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002158D8 movss xmm0, dword ptr [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002158DE fmul [esp+0x24]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002158E2 movss [esp+0x88], xmm0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002158EB faddp st1, st0
    FstpF(c, c.esp + 0x2Cu);  // 002158ED fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 002158F1 fld [esp+0x2C]
    CallAt(c, 0x0033ACF4, 0x002158FA);  // 002158F5 call 0x0033ACF4
    FstpF(c, c.esp + 0x44u);  // 002158FA fstp [esp+0x44]
    x87_push(c, double(F(c.esp + 0x44u)));  // 002158FE fld [esp+0x44]
    FstpF(c, c.esp + 0x2Cu);  // 00215902 fstp [esp+0x2C]
    x87_push(c, double(F(0x83EAFCu)));  // 00215906 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0021590C fld [esp+0x2C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00215910 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00215912 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00215914 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00215918 jnp 0x00215939
        LoadSS(c, 5, R32(0x83EB20u));  // 0021591A movss xmm5, dword ptr [0x0083EB20]
        c.xmm[5].f[0] = c.xmm[5].f[0] / F(c.esp + 0x2Cu);  // 00215922 divss xmm5, [esp+0x2C]
        c.xmm[1] = c.xmm[5];  // 00215928 movaps xmm1, xmm5
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0021592B mulss xmm1, [esp+0x24]
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x28u));  // 00215931 mulss xmm5, [esp+0x28]
        goto loc_0021594B;  // 00215937 jmp 0x0021594B
    }
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 00215939 movss xmm1, dword ptr [esp+0x84]
    LoadSS(c, 5, R32(c.esp + 0x88u));  // 00215942 movss xmm5, dword ptr [esp+0x88]
loc_0021594B:
    LoadSS(c, 6, R32(0x83F26Cu));  // 0021594B movss xmm6, dword ptr [0x0083F26C]
    LoadSS(c, 3, R32(c.esp + 0x5Cu));  // 00215953 movss xmm3, dword ptr [esp+0x5C]
    LoadSS(c, 4, R32(c.esp + 0x60u));  // 00215959 movss xmm4, dword ptr [esp+0x60]
    c.xmm[2] = X86Xmm{};  // 0021595F xorps xmm2, xmm2
    LoadSS(c, 7, R32(c.esp + 0x64u));  // 00215962 movss xmm7, dword ptr [esp+0x64]
    c.xmm[0] = c.xmm[1];  // 00215968 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0021596B mulss xmm0, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0021596F subss xmm3, xmm0
    c.xmm[0] = c.xmm[5];  // 00215973 movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00215976 mulss xmm0, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0021597A subss xmm4, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0021597E addss xmm0, xmm3
    LoadSS(c, 3, R32(0x83EF00u));  // 00215982 movss xmm3, dword ptr [0x0083EF00]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0021598A subss xmm2, xmm1
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0021598E movss [esp+0xA0], xmm2
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00215997 movss [esp+0x38], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0021599D mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002159A1 addss xmm1, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002159A5 mulss xmm5, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002159A9 mulss xmm2, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002159AD addss xmm2, xmm4
    c.xmm[0] = c.xmm[5];  // 002159B1 movaps xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002159B4 addss xmm0, xmm2
    ua = c.ebp;
    c.ebp = R32(c.edi + 0x310u);  // 002159BA mov ebp, [edi+0x310]
    W32(c.esp + 0x40u, c.xmm[7].u[0]);  // 002159C0 movss [esp+0x40], xmm7
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 002159C6 movss [esp+0x3C], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 002159CC movss [esp+0x6C], xmm1
    W32(c.esp + 0x94u, c.xmm[5].u[0]);  // 002159D2 movss [esp+0x94], xmm5
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002159DB movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[7].u[0]);  // 002159E1 movss [esp+0x74], xmm7
    if (ua != 0) {  // 002159E7 jz 0x002159FA
        c.eax = R32(c.esp + 0x78u);  // 002159E9 mov eax, [esp+0x78]
        c.ecx = R32(c.eax);  // 002159ED mov ecx, [eax]
        c.ebx = R32(c.ecx + 0x224u);  // 002159EF mov ebx, [ecx+0x224]
        c.ebp = c.ebp | 0x4u;  // 002159F5 or ebp, 0x04
        goto loc_00215A02;  // 002159F8 jmp 0x00215A02
    }
    c.ebx = 0u;  // 002159FA xor ebx, ebx
    c.ebp = c.ebp | 0x4004u;  // 002159FC or ebp, 0x4004
loc_00215A02:
    LoadSS(c, 0, R32(0x83EEFCu));  // 00215A02 movss xmm0, dword ptr [0x0083EEFC]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x18u))) goto loc_00215B1C;  // 00215A0F jbe 0x00215B1C
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 00215A15 movss xmm1, dword ptr [esp+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x54u);  // 00215A1B subss xmm1, [esp+0x54]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00215A21 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 00215A27 subss xmm0, [esp+0x50]
    c.xmm[2] = c.xmm[1];  // 00215A2D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00215A30 mulss xmm2, xmm1
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00215A34 movss [esp+0x80], xmm1
    c.xmm[1] = c.xmm[0];  // 00215A3D movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00215A40 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00215A44 addss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00215A48 movss [esp+0x14], xmm2
    x87_push(c, double(F(c.esp + 0x14u)));  // 00215A4E fld [esp+0x14]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00215A52 movss [esp+0x7C], xmm0
    CallAt(c, 0x0033ACF4, 0x00215A5D);  // 00215A58 call 0x0033ACF4
    FstpF(c, c.esp + 0x44u);  // 00215A5D fstp [esp+0x44]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00215A61 fld [esp+0x44]
    FstpF(c, c.esp + 0x14u);  // 00215A65 fstp [esp+0x14]
    x87_push(c, double(F(0x83EAFCu)));  // 00215A69 fld [0x0083EAFC]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00215A6F movss xmm2, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00215A75 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00215A79 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00215A7B fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00215A7D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00215A81 jnp 0x00215AA3
        LoadSS(c, 0, R32(0x83EB20u));  // 00215A83 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00215A8B divss xmm0, xmm2
        c.xmm[1] = c.xmm[0];  // 00215A8F movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x7Cu));  // 00215A92 mulss xmm1, [esp+0x7C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 00215A98 mulss xmm0, [esp+0x80]
        goto loc_00215AB2;  // 00215AA1 jmp 0x00215AB2
    }
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 00215AA3 movss xmm0, dword ptr [esp+0x80]
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00215AAC movss xmm1, dword ptr [esp+0x7C]
loc_00215AB2:
    LoadSS(c, 3, R32(0x83F26Cu));  // 00215AB2 movss xmm3, dword ptr [0x0083F26C]
    if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) goto loc_00215B1C;  // 00215ABD jbe 0x00215B1C
    c.edx = R32(c.edi);  // 00215ABF mov edx, [edi]
    c.eax = R32(c.edx + 0x224u);  // 00215AC1 mov eax, [edx+0x224]
    c.ecx = c.esp + 0x50u;  // 00215AC7 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00215ACB push ecx
    c.xmm[2] = c.xmm[3];  // 00215ACC movaps xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0x60u));  // 00215ACF movss xmm3, dword ptr [esp+0x60]
    Push(c, c.ebp);  // 00215AD5 push ebp
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00215AD6 mulss xmm1, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00215ADA subss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 00215ADE movss xmm1, dword ptr [esp+0x68]
    Push(c, c.eax);  // 00215AE4 push eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00215AE5 mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00215AE9 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00215AED movss xmm0, dword ptr [esp+0x70]
    Push(c, c.ebx);  // 00215AF3 push ebx
    c.edx = c.esp + 0xBCu;  // 00215AF4 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 00215AFB push edx
    W32(c.esp + 0xC0u, c.xmm[3].u[0]);  // 00215AFC movss [esp+0xC0], xmm3
    W32(c.esp + 0xC4u, c.xmm[1].u[0]);  // 00215B05 movss [esp+0xC4], xmm1
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00215B0E movss [esp+0xC8], xmm0
    CallAt(c, 0x0020C040, 0x00215B1C);  // 00215B17 call 0x0020C040
loc_00215B1C:
    c.ecx = R32(c.esp + 0x48u);  // 00215B1C mov ecx, [esp+0x48]
    c.eax = R32(c.edi);  // 00215B20 mov eax, [edi]
    c.eax = R32(c.eax + 0x224u);  // 00215B22 mov eax, [eax+0x224]
    Push(c, c.ecx);  // 00215B28 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00215B29 mov ecx, [esp+0x38]
    Push(c, c.ebp);  // 00215B2D push ebp
    Push(c, c.eax);  // 00215B2E push eax
    Push(c, c.ebx);  // 00215B2F push ebx
    Push(c, c.esi);  // 00215B30 push esi
    c.edx = c.esp + 0x80u;  // 00215B31 lea edx, [esp+0x80]
    Push(c, c.edx);  // 00215B38 push edx
    c.eax = c.esp + 0x68u;  // 00215B39 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00215B3D push eax
    c.eax = c.esp + 0x54u;  // 00215B3E lea eax, [esp+0x54]
    CallAt(c, 0x00214050, 0x00215B47);  // 00215B42 call 0x00214050
    if (c.eax != 0) goto loc_00215F22;  // 00215B49 jnz 0x00215F22
    c.edx = R32(c.esp + 0x48u);  // 00215B4F mov edx, [esp+0x48]
    c.ecx = R32(c.edi);  // 00215B53 mov ecx, [edi]
    c.eax = R32(c.ecx + 0x224u);  // 00215B55 mov eax, [ecx+0x224]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00215B5B movss xmm0, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x94u));  // 00215B61 movss xmm2, dword ptr [esp+0x94]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00215B6A movss xmm1, dword ptr [esp+0x3C]
    Push(c, c.edx);  // 00215B70 push edx
    Push(c, c.ebp);  // 00215B71 push ebp
    Push(c, c.eax);  // 00215B72 push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00215B73 subss xmm0, xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00215B77 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 00215B7D movss xmm0, dword ptr [esp+0xAC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF00u));  // 00215B86 mulss xmm0, [0x0083EF00]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00215B8E subss xmm1, xmm0
    Push(c, c.ebx);  // 00215B92 push ebx
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00215B93 movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00215B99 movss xmm1, dword ptr [esp+0x7C]
    Push(c, c.esi);  // 00215B9F push esi
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00215BA0 subss xmm1, xmm2
    c.eax = c.esp + 0x80u;  // 00215BA4 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00215BAB push eax
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 00215BAC movss [esp+0x84], xmm1
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 00215BB5 movss xmm1, dword ptr [esp+0x88]
    c.ecx = c.esp + 0x68u;  // 00215BBE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00215BC2 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 00215BC3 mov ecx, [esp+0x50]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00215BC7 subss xmm1, xmm0
    c.eax = c.esp + 0x54u;  // 00215BCB lea eax, [esp+0x54]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00215BCF movss [esp+0x8C], xmm1
    CallAt(c, 0x00214050, 0x00215BDD);  // 00215BD8 call 0x00214050
    if (c.eax != 0) goto loc_00215F22;  // 00215BDF jnz 0x00215F22
    c.xmm[7] = X86Xmm{};  // 00215BE5 xorps xmm7, xmm7
    c.ebp = R32(c.esp + 0x78u);  // 00215BE8 mov ebp, [esp+0x78]
    c.ebx = R32(c.esp + 0x34u);  // 00215BEC mov ebx, [esp+0x34]
loc_00215BF0:
    if (c.ebp == 0) goto loc_00215C1A;  // 00215BF2 jz 0x00215C1A
    c.eax = R32(c.edi + 0x28u);  // 00215BF4 mov eax, [edi+0x28]
    if (c.eax != 0xD6u) {  // 00215BFC jz 0x00215C05
        if (c.eax != 0xD7u) goto loc_00215C1A;  // 00215C03 jnz 0x00215C1A
    }
    c.eax = R32(c.ebp + 0x28u);  // 00215C05 mov eax, [ebp+0x28]
    if (c.eax == 0xD6u) goto loc_00215C1A;  // 00215C0D jz 0x00215C1A
    if (c.eax != 0xD7u) goto loc_00215D10;  // 00215C14 jnz 0x00215D10
loc_00215C1A:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00215C1A movss xmm0, dword ptr [esp+0x18]
    if (!(c.xmm[0].f[0] >= F(0x83EEFCu))) goto loc_00215C61;  // 00215C27 jb 0x00215C61
    if (R32(c.edi + 0x278u) == 0x1u) goto loc_00216066;  // 00215C30 jz 0x00216066
    if (!(c.xmm[0].f[0] >= F(0x83F268u))) goto loc_00215C61;  // 00215C3D jb 0x00215C61
    LoadSS(c, 0, R32(c.ebx + 0x3B0u));  // 00215C3F movss xmm0, dword ptr [ebx+0x3B0]
    if (c.xmm[0].f[0] >= F(0x83EB3Cu)) goto loc_00215D10;  // 00215C4E jnb 0x00215D10
    if ((uint32_t(R8(c.ebx + 0x3BCu)) & 0x1u) != 0) goto loc_00215D10;  // 00215C5B jnz 0x00215D10
loc_00215C61:
    SetLow16(c.ecx, uint32_t(R16(c.ebx + 0x384u)));  // 00215C61 mov cx, word ptr [ebx+0x384]
    f_215C89 = (c.ecx & 0xFFFF) != 0;  // 00215C68 test cx, cx (the flags 00215C89 uses)
    if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 00215C6B jnl 0x00215C89
        LoadSS(c, 0, R32(0x83EB3Cu));  // 00215C6D movss xmm0, dword ptr [0x0083EB3C]
        if (!(c.xmm[0].f[0] > F(c.ebx + 0x3B0u))) goto loc_00215CB3;  // 00215C7C jbe 0x00215CB3
        if ((uint32_t(R8(c.ebx + 0x3BCu)) & 0x1u) == 0) goto loc_00215CE3;  // 00215C85 jz 0x00215CE3
        goto loc_00215CB3;  // 00215C87 jmp 0x00215CB3
    }
    if (f_215C89) goto loc_00215CB3;  // 00215C89 jnz 0x00215CB3
    if (c.ebp == 0) goto loc_00215CB3;  // 00215C8D jz 0x00215CB3
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x7DFu)));  // 00215C8F mov al, byte ptr [ebp+0x7DF]
    if ((c.eax & 0xFF) != 0) {  // 00215C97 jz 0x00215CA2
        if (R32(c.ebp + 0x278u) == 0x7u) goto loc_00215D10;  // 00215CA0 jz 0x00215D10
    }
    c.edx = R32(c.ebp + 0x20u);  // 00215CA2 mov edx, [ebp+0x20]
    c.eax = R32(c.ebp + c.edx * 4 + 0x8u);  // 00215CA5 mov eax, [ebp+edx*4+0x08]
    if (c.eax == 0xAu) goto loc_00215D10;  // 00215CAC jz 0x00215D10
    if (c.eax == 0xBu) goto loc_00215D10;  // 00215CB1 jz 0x00215D10
loc_00215CB3:
    c.eax = 0x10624DD3u;  // 00215CB3 mov eax, 0x10624DD3
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(R32(0x98540Cu)); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00215CB8 imul [0x0098540C]
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00215CBE sar edx, 0x05
    c.eax = c.edx;  // 00215CC1 mov eax, edx
    c.eax = c.eax >> 31u;  // 00215CC3 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00215CC6 add eax, edx
    c.eax = c.eax & 0x80000003u;  // 00215CC8 and eax, 0x80000003
    f_215CD4 = c.eax != 0;  // 00215CC8 and eax, 0x80000003 (the flags 00215CD4 uses)
    if (int32_t(c.eax) < 0) {  // 00215CCD jns 0x00215CD4
        c.eax = c.eax - 1u;  // 00215CCF dec eax
        c.eax = c.eax | 0xFFFFFFFCu;  // 00215CD0 or eax, 0xFFFFFFFC
        c.eax = c.eax + 1u;  // 00215CD3 inc eax
        f_215CD4 = c.eax != 0;  // 00215CD3 inc eax (the flags 00215CD4 uses)
    }
    if (f_215CD4) goto loc_00215EDE;  // 00215CD4 jnz 0x00215EDE
    if (int16_t((c.ecx & 0xFFFF)) >= 0) goto loc_00215EBC;  // 00215CDD jnl 0x00215EBC
loc_00215CE3:
    if (c.ebp == 0) goto loc_00215EB1;  // 00215CE5 jz 0x00215EB1
    c.eax = R32(c.ebp + 0x278u);  // 00215CEB mov eax, [ebp+0x278]
    if (c.eax == 0x1u) goto loc_00215D10;  // 00215CF4 jz 0x00215D10
    if (c.eax == 0x7u) goto loc_00215D10;  // 00215CF9 jz 0x00215D10
    c.ecx = R32(c.ebp + 0x20u);  // 00215CFB mov ecx, [ebp+0x20]
    c.eax = R32(c.ebp + c.ecx * 4 + 0x8u);  // 00215CFE mov eax, [ebp+ecx*4+0x08]
    if (c.eax == 0xAu) goto loc_00215D10;  // 00215D05 jz 0x00215D10
    if (c.eax != 0xBu) goto loc_00215EB1;  // 00215D0A jnz 0x00215EB1
loc_00215D10:
    c.edx = R32(0x98540Cu);  // 00215D10 mov edx, [0x0098540C]
    c.eax = R32(c.edi + 0x278u);  // 00215D16 mov eax, [edi+0x278]
    c.edx = c.edx + 0x3E8u;  // 00215D1C add edx, 0x3E8
    ua = c.eax; ub = 0x1u;
    W32(c.edi + 0x7C4u, c.edx);  // 00215D25 mov [edi+0x7C4], edx
    if (ua == ub) goto loc_00216066;  // 00215D2B jz 0x00216066
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 00215D31 mov cl, byte ptr [esp+0x13]
    if ((c.ecx & 0xFF) != 0) goto loc_00215E9F;  // 00215D37 jnz 0x00215E9F
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 00215D3D movss xmm5, dword ptr [esp+0x18]
    c.esi = R32(c.esp + 0x30u);  // 00215D43 mov esi, [esp+0x30]
    W32(c.esp + 0x20u, 0x1u);  // 00215D47 mov dword ptr [esp+0x20], 0x01
loc_00215D4F:
    c.edx = 0u;  // 00215D4F xor edx, edx
    if (c.ebp == c.edx) goto loc_00215D97;  // 00215D53 jz 0x00215D97
    c.ecx = R32(c.ebp + 0x7C8u);  // 00215D55 mov ecx, [ebp+0x7C8]
    if (c.ecx == c.edx) goto loc_00215D7B;  // 00215D5D jz 0x00215D7B
    if (c.ecx == c.edi) goto loc_00215D7B;  // 00215D61 jz 0x00215D7B
    c.ecx = R32(c.ebp + 0x7CCu);  // 00215D63 mov ecx, [ebp+0x7CC]
    if (c.ecx == R32(c.edi)) goto loc_00215D7B;  // 00215D6B jz 0x00215D7B
    c.ecx = R32(c.edi + 0x20u);  // 00215D6D mov ecx, [edi+0x20]
    if (R32(c.edi + c.ecx * 4 + 0x8u) != 0x6u) goto loc_00215E61;  // 00215D75 jnz 0x00215E61
loc_00215D7B:
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x7DFu)));  // 00215D7B mov cl, byte ptr [ebp+0x7DF]
    if ((c.ecx & 0xFF) == 0) goto loc_002157A6;  // 00215D83 jz 0x002157A6
    c.ecx = R32(c.ebp + 0x7CCu);  // 00215D89 mov ecx, [ebp+0x7CC]
    if (c.ecx == R32(c.edi)) goto loc_002157A6;  // 00215D91 jz 0x002157A6
loc_00215D97:
    if (c.eax == 0x1u) {  // 00215D9A jnz 0x00215DAD
        LoadSS(c, 0, R32(0x83EEFCu));  // 00215D9C movss xmm0, dword ptr [0x0083EEFC]
        if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_002157A6;  // 00215DA7 jbe 0x002157A6
    }
    c.eax = R32(c.edi + 0x4u);  // 00215DAD mov eax, [edi+0x04]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00215DB0 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x14u);  // 00215DB6 subss xmm0, [eax+0x14]
    c.xmm[1] = c.xmm[0];  // 00215DBB movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00215DBE mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB6Cu));  // 00215DC2 movss xmm0, dword ptr [0x0083EB6C]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002157A6;  // 00215DCD jbe 0x002157A6
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00215DD3 movss xmm1, dword ptr [eax+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x5Cu);  // 00215DD8 subss xmm1, [esp+0x5C]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 00215DDE movss xmm0, dword ptr [eax+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 00215DE3 subss xmm0, [esp+0x60]
    c.xmm[2] = c.xmm[1];  // 00215DE9 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00215DEC mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 00215DF0 movss xmm1, dword ptr [esp+0xA8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00215DF9 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00215DFD addss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002157A6;  // 00215E04 jbe 0x002157A6
    if (c.ebp != c.edx) {  // 00215E0C jz 0x00215E47
        LoadSS(c, 2, R32(c.eax + 0x10u));  // 00215E0E movss xmm2, dword ptr [eax+0x10]
        LoadSS(c, 3, R32(c.esp + 0x54u));  // 00215E13 movss xmm3, dword ptr [esp+0x54]
        LoadSS(c, 1, R32(c.eax + 0xCu));  // 00215E19 movss xmm1, dword ptr [eax+0x0C]
        LoadSS(c, 4, R32(c.esp + 0x50u));  // 00215E1E movss xmm4, dword ptr [esp+0x50]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00215E24 subss xmm2, xmm3
        c.xmm[6] = c.xmm[2];  // 00215E28 movaps xmm6, xmm2
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 00215E2B mulss xmm6, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 00215E2F subss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 00215E33 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00215E36 mulss xmm2, xmm1
        c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 00215E3A addss xmm6, xmm2
        if (!(c.xmm[6].f[0] > c.xmm[0].f[0])) goto loc_002157B2;  // 00215E41 jbe 0x002157B2
    }
    if (int16_t(uint32_t(R16(c.ebx + 0x384u))) < int16_t((c.edx & 0xFFFF))) {  // 00215E4E jnl 0x00215E57
        W16(c.ebx + 0x384u, uint16_t((c.edx & 0xFFFF)));  // 00215E50 mov word ptr [ebx+0x384], dx
    }
    W32(c.edi + 0x7C8u, c.edi);  // 00215E57 mov [edi+0x7C8], edi
    c.ecx = R32(c.esi);  // 00215E5D mov ecx, [esi]
    goto loc_00215E83;  // 00215E5F jmp 0x00215E83
loc_00215E61:
    if (int16_t(uint32_t(R16(c.ebx + 0x384u))) < int16_t((c.edx & 0xFFFF))) {  // 00215E68 jnl 0x00215E71
        W16(c.ebx + 0x384u, uint16_t((c.edx & 0xFFFF)));  // 00215E6A mov word ptr [ebx+0x384], dx
    }
    c.eax = R32(c.ebp + 0x7C8u);  // 00215E71 mov eax, [ebp+0x7C8]
    W32(c.edi + 0x7C8u, c.eax);  // 00215E77 mov [edi+0x7C8], eax
    c.ecx = R32(c.ebp + 0x7CCu);  // 00215E7D mov ecx, [ebp+0x7CC]
loc_00215E83:
    W32(c.edi + 0x7CCu, c.ecx);  // 00215E83 mov [edi+0x7CC], ecx
    c.eax = R32(0x98540Cu);  // 00215E89 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F4u;  // 00215E8E add eax, 0x1F4
    W32(c.edi + 0x7C0u, c.eax);  // 00215E93 mov [edi+0x7C0], eax
    W32(c.edi + 0x7C4u, c.edx);  // 00215E99 mov [edi+0x7C4], edx
loc_00215E9F:
    c.ebp = Pop(c);  // 00215E9F pop ebp
    c.ebx = Pop(c);  // 00215EA0 pop ebx
    c.esi = Pop(c);  // 00215EA1 pop esi
    c.eax = 0x1u;  // 00215EA2 mov eax, 0x01
    c.edi = Pop(c);  // 00215EA7 pop edi
    c.esp = c.esp + 0xB0u;  // 00215EA8 add esp, 0xB0
    return Ret(c, 0x4);  // 00215EAE ret 0x04
loc_00215EB1:
    W16(c.ebx + 0x384u, uint16_t(0x0u));  // 00215EB1 mov word ptr [ebx+0x384], 0x00
    goto loc_00215EDE;  // 00215EBA jmp 0x00215EDE
loc_00215EBC:
    if (uint32_t(R16(c.ebx + 0x384u)) != 0x0u) goto loc_00215ED9;  // 00215EC4 jnz 0x00215ED9
    c.eax = R32(c.esp + 0x68u);  // 00215EC6 mov eax, [esp+0x68]
    if (c.eax != 0) goto loc_00215ED9;  // 00215ECC jnz 0x00215ED9
    W16(c.ebx + 0x384u, uint16_t(0xFFFFu));  // 00215ECE mov word ptr [ebx+0x384], 0xFFFF
    goto loc_00215EDE;  // 00215ED7 jmp 0x00215EDE
loc_00215ED9:
    CallAt(c, 0x001FFDB0, 0x00215EDE);  // 00215ED9 call 0x001FFDB0
loc_00215EDE:
    if (c.ebp != 0) {  // 00215EE0 jz 0x00215EEC
        c.ecx = R32(c.ebp + 0x7CCu);  // 00215EE2 mov ecx, [ebp+0x7CC]
        if (c.ecx == R32(c.edi)) goto loc_00215EFE;  // 00215EEA jz 0x00215EFE
    }
    c.edx = R32(c.esp + 0x30u);  // 00215EEC mov edx, [esp+0x30]
    W32(c.edi + 0x7C8u, c.edi);  // 00215EF0 mov [edi+0x7C8], edi
    c.eax = R32(c.edx);  // 00215EF6 mov eax, [edx]
    W32(c.edi + 0x7CCu, c.eax);  // 00215EF8 mov [edi+0x7CC], eax
loc_00215EFE:
    c.ecx = R32(0x98540Cu);  // 00215EFE mov ecx, [0x0098540C]
    c.ebp = Pop(c);  // 00215F04 pop ebp
    c.ebx = Pop(c);  // 00215F05 pop ebx
    c.ecx = c.ecx + 0x1F4u;  // 00215F06 add ecx, 0x1F4
    c.esi = Pop(c);  // 00215F0C pop esi
    W32(c.edi + 0x7C0u, c.ecx);  // 00215F0D mov [edi+0x7C0], ecx
    c.eax = 0x1u;  // 00215F13 mov eax, 0x01
    c.edi = Pop(c);  // 00215F18 pop edi
    c.esp = c.esp + 0xB0u;  // 00215F19 add esp, 0xB0
    return Ret(c, 0x4);  // 00215F1F ret 0x04
loc_00215F22:
    c.edx = R32(0x98540Cu);  // 00215F22 mov edx, [0x0098540C]
    c.ecx = R32(c.edi + 0x278u);  // 00215F28 mov ecx, [edi+0x278]
    c.ebp = Pop(c);  // 00215F2E pop ebp
    c.eax = 0x1u;  // 00215F2F mov eax, 0x01
    c.ebx = Pop(c);  // 00215F34 pop ebx
    c.edx = c.edx + 0x3E8u;  // 00215F35 add edx, 0x3E8
    if (c.ecx == c.eax) c.eax = R32(c.esp + 0x18u);  // 00215F3D cmovz eax, [esp+0x18]
    c.esi = Pop(c);  // 00215F42 pop esi
    W32(c.edi + 0x7C4u, c.edx);  // 00215F43 mov [edi+0x7C4], edx
    c.edi = Pop(c);  // 00215F49 pop edi
    c.esp = c.esp + 0xB0u;  // 00215F4A add esp, 0xB0
    return Ret(c, 0x4);  // 00215F50 ret 0x04
loc_00215F53:
    if (R32(c.esp + 0x68u) != c.ebp) goto loc_00215FC2;  // 00215F57 jnz 0x00215FC2
    if (c.edx == c.ebp) goto loc_00215FC2;  // 00215F5B jz 0x00215FC2
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 00215F5D movss xmm0, dword ptr [esp+0x88]
    c.xmm[1] = c.xmm[0];  // 00215F66 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00215F69 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 00215F6D movss xmm0, dword ptr [esp+0x84]
    c.xmm[2] = c.xmm[0];  // 00215F76 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00215F79 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00215F7D movss xmm0, dword ptr [esp+0x8C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00215F86 addss xmm1, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00215FC2;  // 00215F8D jbe 0x00215FC2
    c.ecx = R32(c.esp + 0x34u);  // 00215F8F mov ecx, [esp+0x34]
    if (uint32_t(R16(c.ecx + 0x384u)) == (c.ebp & 0xFFFF)) {  // 00215F9A jnz 0x00215FA5
        W16(c.ecx + 0x384u, uint16_t(0xFFFFu));  // 00215F9C mov word ptr [ecx+0x384], 0xFFFF
    }
    c.eax = R32(c.edx);  // 00215FA5 mov eax, [edx]
    c.eax = R32(c.eax + 0x224u);  // 00215FA7 mov eax, [eax+0x224]
    c.ebp = Pop(c);  // 00215FAD pop ebp
    c.ebx = Pop(c);  // 00215FAE pop ebx
    c.esi = Pop(c);  // 00215FAF pop esi
    W32(c.ecx + 0x38Cu, c.eax);  // 00215FB0 mov [ecx+0x38C], eax
    c.eax = 0u;  // 00215FB6 xor eax, eax
    c.edi = Pop(c);  // 00215FB8 pop edi
    c.esp = c.esp + 0xB0u;  // 00215FB9 add esp, 0xB0
    return Ret(c, 0x4);  // 00215FBF ret 0x04
loc_00215FC2:
    c.ebx = R32(c.esp + 0x34u);  // 00215FC2 mov ebx, [esp+0x34]
    SetLow16(c.ebp, uint32_t(R16(c.ebx + 0x384u)));  // 00215FC6 mov bp, word ptr [ebx+0x384]
    c.esi = 0u;  // 00215FCD xor esi, esi
    if ((c.ebp & 0xFFFF) == (c.esi & 0xFFFF)) goto loc_00216035;  // 00215FD2 jz 0x00216035
    c.ecx = R32(c.ebx + 0x38Cu);  // 00215FD4 mov ecx, [ebx+0x38C]
    ua = c.ecx; ub = c.esi;
    c.eax = c.ebx + 0x38Cu;  // 00215FDC lea eax, [ebx+0x38C]
    if (ua != ub) {  // 00215FE2 jz 0x00216029
        CallAt(c, 0x00013860, 0x00215FE9);  // 00215FE4 call 0x00013860
        LoadSS(c, 1, R32(c.esp + 0x54u));  // 00215FE9 movss xmm1, dword ptr [esp+0x54]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);  // 00215FEF subss xmm1, [eax+0x144]
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 00215FF7 movss xmm0, dword ptr [esp+0x50]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 00215FFD subss xmm0, [eax+0x140]
        c.eax = c.eax + 0x140u;  // 00216005 add eax, 0x140
        c.xmm[2] = c.xmm[1];  // 0021600A movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0021600D mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 00216011 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00216014 mulss xmm1, xmm0
        LoadSS(c, 0, R32(0x83F268u));  // 00216018 movss xmm0, dword ptr [0x0083F268]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00216020 addss xmm2, xmm1
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00216066;  // 00216027 jnbe 0x00216066
    }
    if (int16_t((c.ebp & 0xFFFF)) >= int16_t((c.esi & 0xFFFF))) goto loc_00216035;  // 0021602C jnl 0x00216035
    W16(c.ebx + 0x384u, uint16_t((c.esi & 0xFFFF)));  // 0021602E mov word ptr [ebx+0x384], si
loc_00216035:
    if (R32(c.ebx + 0x38Cu) == c.esi) goto loc_00216060;  // 0021603B jz 0x00216060
    W32(c.ebx + 0x38Cu, c.esi);  // 0021603D mov [ebx+0x38C], esi
    c.ecx = R32(c.edi + 0x278u);  // 00216043 mov ecx, [edi+0x278]
    c.eax = 0x1u;  // 00216049 mov eax, 0x01
    if (c.ecx == c.eax) goto loc_00216060;  // 00216050 jz 0x00216060
    c.ecx = R32(0x98540Cu);  // 00216052 mov ecx, [0x0098540C]
    if (int32_t(c.ecx) >= int32_t(R32(c.edi + 0x7C4u))) goto loc_0021606A;  // 0021605E jnl 0x0021606A
loc_00216060:
    W32(c.edi + 0x7C4u, c.esi);  // 00216060 mov [edi+0x7C4], esi
loc_00216066:
    c.eax = R32(c.esp + 0x20u);  // 00216066 mov eax, [esp+0x20]
loc_0021606A:
    c.ebp = Pop(c);  // 0021606A pop ebp
    c.ebx = Pop(c);  // 0021606B pop ebx
    c.esi = Pop(c);  // 0021606C pop esi
    c.edi = Pop(c);  // 0021606D pop edi
    c.esp = c.esp + 0xB0u;  // 0021606E add esp, 0xB0
    return Ret(c, 0x4);  // 00216074 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00214C80) { decomp::Actor_MoveAlongPathWithTeam(ctx); }
