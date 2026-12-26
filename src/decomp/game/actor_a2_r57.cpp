// game / actor, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// Actor_UpdateTurnAnims (00207D70): (the actor; ret 4) his anim script updated and the anims of its two angles (+0x90, +0x94 of his anim record, clamped to 15 degrees either way) weighted and set as goal weights on his anim tree, made first when he has none; 1 when the script's anim is gone and his state was taken off
void Actor_UpdateTurnAnims(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00207D70 push ebp
    c.ebp = c.esp;  // 00207D71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00207D73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x144u;  // 00207D76 sub esp, 0x144
    Push(c, c.ebx);  // 00207D7C push ebx
    Push(c, c.esi);  // 00207D7D push esi
    Push(c, c.edi);  // 00207D7E push edi
    c.edi = R32(c.ebp + 0x8u);  // 00207D7F mov edi, [ebp+0x08]
    c.ebx = R32(c.edi + 0x136Cu);  // 00207D82 mov ebx, [edi+0x136C]
    c.eax = R32(c.edi);  // 00207D88 mov eax, [edi]
    c.esi = c.edi;  // 00207D8A mov esi, edi
    W32(c.esp + 0x54u, c.ebx);  // 00207D8C mov [esp+0x54], ebx
    W32(c.esp + 0x3Cu, c.eax);  // 00207D90 mov [esp+0x3C], eax
    CallAt(c, 0x00205DD0, 0x00207D99);  // 00207D94 call 0x00205DD0
    c.ecx = uint32_t(R8(c.ebx + 0x3u));  // 00207D99 movzx ecx, byte ptr [ebx+0x03]
    c.edx = R32(0x95F4D8u);  // 00207D9D mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 00207DA3 mov eax, [edx+ecx*4]
    W32(c.esp + 0x7Cu, c.eax);  // 00207DA6 mov [esp+0x7C], eax
    c.eax = R32(c.edi);  // 00207DAA mov eax, [edi]
    c.ecx = R32(c.eax + 0x254u);  // 00207DAC mov ecx, [eax+0x254]
    c.esi = 0u;  // 00207DB2 xor esi, esi
    if (c.ecx == c.esi) {  // 00207DB6 jnz 0x00207DD0
        c.ecx = R32(0x987A90u);  // 00207DB8 mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00207DBE push ecx
        Push(c, c.eax);  // 00207DBF push eax
        CallAt(c, 0x002C4A00, 0x00207DC5);  // 00207DC0 call 0x002C4A00
        c.edx = R32(c.edi);  // 00207DC5 mov edx, [edi]
        c.esp = c.esp + 0x8u;  // 00207DC7 add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00207DCA mov [edx+0x254], eax
    }
    c.ecx = R32(c.edi + 0x1370u);  // 00207DD0 mov ecx, [edi+0x1370]
    c.eax = R32(c.edi);  // 00207DD6 mov eax, [edi]
    c.eax = R32(c.eax + 0x254u);  // 00207DD8 mov eax, [eax+0x254]
    c.edx = c.ecx;  // 00207DDE mov edx, ecx
    c.edx = c.edx >> 16u;  // 00207DE0 shr edx, 0x10
    ua = (c.edx & 0xFFFF); ub = (c.esi & 0xFFFF);
    W32(c.esp + 0x24u, c.eax);  // 00207DE6 mov [esp+0x24], eax
    W32(c.esp + 0x58u, c.ecx);  // 00207DEA mov [esp+0x58], ecx
    if (ua == ub) {  // 00207DEE jnz 0x00207E47
        c.esi = c.edi;  // 00207DF0 mov esi, edi
        CallAt(c, 0x00205EF0, 0x00207DF7);  // 00207DF2 call 0x00205EF0
        c.ecx = R32(c.edi + 0x4u);  // 00207DF7 mov ecx, [edi+0x04]
        c.esi = R32(c.ecx + 0x3Cu);  // 00207DFA mov esi, [ecx+0x3C]
        c.edx = R32(c.edi + 0xA0u);  // 00207DFD mov edx, [edi+0xA0]
        ua = 0u; ub = c.esi;
        c.esi = 0u - c.esi;  // 00207E03 neg esi
        c.esi = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 00207E05 sbb esi, esi
        W32(c.edi + c.edx * 8 + 0x38u, 0x1u);  // 00207E07 mov dword ptr [edi+edx*8+0x38], 0x01
        c.eax = R32(c.edi + 0xA0u);  // 00207E0F mov eax, [edi+0xA0]
        c.esi = c.esi & 0xFFFFFFFDu;  // 00207E15 and esi, 0xFFFFFFFD
        c.esi = c.esi + 0x5u;  // 00207E18 add esi, 0x05
        W32(c.edi + c.eax * 8 + 0x3Cu, c.esi);  // 00207E1B mov [edi+eax*8+0x3C], esi
        W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);  // 00207E1F inc [edi+0xA0]
        c.eax = c.edi;  // 00207E25 mov eax, edi
        CallAt(c, 0x001FD860, 0x00207E2C);  // 00207E27 call 0x001FD860
        c.ecx = R32(c.edi + 0xBCu);  // 00207E2C mov ecx, [edi+0xBC]
        W32(c.edi + c.ecx * 4 + 0xA4u, c.esi);  // 00207E32 mov [edi+ecx*4+0xA4], esi
        c.eax = 0x1u;  // 00207E39 mov eax, 0x01
        c.edi = Pop(c);  // 00207E3E pop edi
        c.esi = Pop(c);  // 00207E3F pop esi
        c.ebx = Pop(c);  // 00207E40 pop ebx
        c.esp = c.ebp;  // 00207E41 mov esp, ebp
        c.ebp = Pop(c);  // 00207E43 pop ebp
        return Ret(c, 0x4);  // 00207E44 ret 0x04
    }
    c.ecx = (c.ecx & 0xFFFF);  // 00207E47 movzx ecx, cx
    Push(c, c.esi);  // 00207E4A push esi
    Push(c, c.eax);  // 00207E4B push eax
    c.eax = c.ecx;  // 00207E4C mov eax, ecx
    W32(c.esp + 0x7Cu, c.ecx);  // 00207E4E mov [esp+0x7C], ecx
    CallAt(c, 0x002C9A90, 0x00207E57);  // 00207E52 call 0x002C9A90
    LoadSS(c, 0, R32(c.ebx + 0x94u));  // 00207E57 movss xmm0, dword ptr [ebx+0x94]
    LoadSS(c, 2, R32(0x83EF10u));  // 00207E5F movss xmm2, dword ptr [0x0083EF10]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00207E67 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x90u));  // 00207E6D movss xmm0, dword ptr [ebx+0x90]
    c.esp = c.esp + 0x8u;  // 00207E75 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00207E7B movss [esp+0x18], xmm0
    if (fa >= fb) {  // 00207E81 jb 0x00207E96
        c.xmm[0] = X86Xmm{};  // 00207E83 xorps xmm0, xmm0
        W32(c.esp + 0x50u, 0x2u);  // 00207E86 mov dword ptr [esp+0x50], 0x02
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00207E8E movss [esp+0x20], xmm0
        goto loc_00207EE8;  // 00207E94 jmp 0x00207EE8
    }
    c.xmm[1] = X86Xmm{};  // 00207E96 xorps xmm1, xmm1
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00207E9C jbe 0x00207EB2
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00207E9E divss xmm0, xmm2
        W32(c.esp + 0x50u, 0x1u);  // 00207EA2 mov dword ptr [esp+0x50], 0x01
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00207EAA movss [esp+0x20], xmm0
        goto loc_00207EE5;  // 00207EB0 jmp 0x00207EE5
    }
    fa = c.xmm[0].f[0]; fb = F(0x83EF14u);
    W32(c.esp + 0x50u, c.esi);  // 00207EB9 mov [esp+0x50], esi
    if (fa > fb) {  // 00207EBD jbe 0x00207EDF
        x87_push(c, double(F(c.esp + 0x18u)));  // 00207EBF fld [esp+0x18]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00207EC3 fabs
        FstpF(c, c.esp + 0x18u);  // 00207EC5 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x18u)));  // 00207EC9 fld [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00207ECD fdiv [0x0083EF10]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00207ED3 fsubr [0x0083EB20]
        FstpF(c, c.esp + 0x20u);  // 00207ED9 fstp [esp+0x20]
        goto loc_00207EE5;  // 00207EDD jmp 0x00207EE5
    }
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00207EDF movss [esp+0x20], xmm1
loc_00207EE5:
    c.xmm[0] = X86Xmm{};  // 00207EE5 xorps xmm0, xmm0
loc_00207EE8:
    LoadSS(c, 1, R32(0x8DDAA4u));  // 00207EE8 movss xmm1, dword ptr [0x008DDAA4]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00207EF0 movss [esp+0x48], xmm1
    W32(c.esp + 0x5Cu, c.esi);  // 00207EF6 mov [esp+0x5C], esi
    c.ebx = c.ebx;  // 00207EFA lea ebx, [ebx]
loc_00207F00:
    if (R32(c.esp + 0x5Cu) == 0x1u) {  // 00207F05 jnz 0x00207F12
        if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) goto loc_0020838C;  // 00207F0C jnb 0x0020838C
    }
    c.edx = R32(c.esp + 0x58u);  // 00207F12 mov edx, [esp+0x58]
    c.eax = R32(0x95F524u);  // 00207F16 mov eax, [0x0095F524]
    c.ecx = uint32_t(R16(c.esp + 0x5Au));  // 00207F1B movzx ecx, word ptr [esp+0x5A]
    W32(c.esp + 0x14u, c.edx);  // 00207F20 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 00207F24 mov edx, [eax+0x04]
    if (c.ecx >= R32(c.edx)) {  // 00207F29 jb 0x00207F2D
        c.ecx = 0u;  // 00207F2B xor ecx, ecx
    }
    c.esi = R32(c.edx + 0x4u);  // 00207F2D mov esi, [edx+0x04]
    c.eax = R32(c.esp + 0x74u);  // 00207F30 mov eax, [esp+0x74]
    c.ecx = c.ecx + c.ecx * 2;  // 00207F34 lea ecx, [ecx+ecx*2]
    c.ecx = c.esi + c.ecx * 4 + 0x4u;  // 00207F37 lea ecx, [esi+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 00207F3D jb 0x00207F41
        c.eax = 0u;  // 00207F3F xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 00207F41 mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00207F44 imul eax, eax, 0x38
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x36u));  // 00207F47 movzx eax, word ptr [eax+ecx*1+0x36]
    SetLow16(c.eax, (c.eax & 0xFFFF) + uint32_t(R16(c.esp + 0x5Cu)));  // 00207F4C add ax, word ptr [esp+0x5C]
    c.esi = R32(c.esp + 0x14u);  // 00207F51 mov esi, [esp+0x14]
    c.ebx = R32(c.esp + 0x50u);  // 00207F55 mov ebx, [esp+0x50]
    c.edi = R32(c.edx);  // 00207F59 mov edi, [edx]
    c.esi = c.esi >> 16u;  // 00207F5B shr esi, 0x10
    c.ecx = c.esi;  // 00207F5E mov ecx, esi
    c.eax = c.eax + c.ebx;  // 00207F60 add eax, ebx
    if (c.ecx >= c.edi) {  // 00207F64 jb 0x00207F68
        c.ecx = 0u;  // 00207F66 xor ecx, ecx
    }
    c.ebx = R32(c.edx + 0x4u);  // 00207F68 mov ebx, [edx+0x04]
    c.edi = (c.eax & 0xFFFF);  // 00207F6B movzx edi, ax
    c.ecx = c.ecx + c.ecx * 2;  // 00207F6E lea ecx, [ecx+ecx*2]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00207F71 lea ecx, [ebx+ecx*4+0x04]
    c.ebx = R32(c.ecx);  // 00207F75 mov ebx, [ecx]
    c.eax = c.edi;  // 00207F77 mov eax, edi
    if (c.eax >= c.ebx) {  // 00207F7B jb 0x00207F7F
        c.eax = 0u;  // 00207F7D xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 00207F7F mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00207F82 imul eax, eax, 0x38
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x20u));  // 00207F85 movzx eax, word ptr [eax+ecx*1+0x20]
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 00207F8A movss xmm2, dword ptr [esp+0x70]
    c.ecx = R32(c.esp + 0x7Cu);  // 00207F90 mov ecx, [esp+0x7C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB34u));  // 00207F94 mulss xmm2, [0x0083EB34]
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.ecx + 0x838u);  // 00207F9C divss xmm2, [ecx+0x838]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00207FA4 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 00207FA8 mulss xmm1, [0x0083EB24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00207FB0 subss xmm1, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00207FB7 jbe 0x00207FBE
        c.xmm[1] = c.xmm[0];  // 00207FB9 movaps xmm1, xmm0
        goto loc_00207FCB;  // 00207FBC jmp 0x00207FCB
    }
    c.eax = c.eax - 1u;  // 00207FBE dec eax
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00207FBF cvtsi2ss xmm2, eax
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) goto loc_00207FCB;  // 00207FC6 jb 0x00207FCB
    c.xmm[1] = c.xmm[2];  // 00207FC8 movaps xmm1, xmm2
loc_00207FCB:
    c.eax = R32(c.edx);  // 00207FCB mov eax, [edx]
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00207FCD cvttss2si ebx, xmm1
    c.ecx = c.esi;  // 00207FD1 mov ecx, esi
    ua = c.ecx; ub = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.ebx));  // 00207FD5 cvtsi2ss xmm2, ebx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00207FD9 subss xmm1, xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00207FDD movss [esp+0x2C], xmm1
    if (ua >= ub) {  // 00207FE3 jb 0x00207FE7
        c.ecx = 0u;  // 00207FE5 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 00207FE7 mov edx, [edx+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 00207FEA lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 00207FED lea ecx, [edx+ecx*4+0x04]
    c.edx = R32(c.ecx);  // 00207FF1 mov edx, [ecx]
    c.eax = c.edi;  // 00207FF3 mov eax, edi
    if (c.eax >= c.edx) {  // 00207FF7 jb 0x00207FFB
        c.eax = 0u;  // 00207FF9 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 00207FFB mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00207FFE imul eax, eax, 0x38
    SetLow16(c.eax, uint32_t(R16(c.eax + c.ecx * 1 + 0x36u)));  // 00208001 mov ax, word ptr [eax+ecx*1+0x36]
    c.ecx = R32(c.esp + 0x24u);  // 00208006 mov ecx, [esp+0x24]
    SetLow16(c.eax, (c.eax & 0xFFFF) + (c.ebx & 0xFFFF));  // 0020800A add ax, bx
    c.esi = (c.eax & 0xFFFF);  // 0020800D movzx esi, ax
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.esi * 2 + 0x18u)));  // 00208010 mov ax, word ptr [ecx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00208018 jz 0x00208033
        c.eax = (c.eax & 0xFFFF);  // 0020801A movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 0020801D lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00208020 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x965D14u));  // 00208023 movss xmm1, dword ptr [edx+0x965D14]
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0020802B movss [esp+0x4C], xmm1
        goto loc_00208039;  // 00208031 jmp 0x00208039
    }
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00208033 movss [esp+0x4C], xmm0
loc_00208039:
    x87_push(c, double(F(0x83EB20u)));  // 00208039 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020803F fsub [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 00208043 fstp [esp+0x28]
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00208047 fld [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020804B fsub [esp+0x28]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0020804F fabs
    FstpF(c, c.esp + 0x30u);  // 00208051 fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00208055 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208059 fmul [esp+0x48]
    FstpF(c, c.esp + 0x30u);  // 0020805D fstp [esp+0x30]
    x87_push(c, double(F(0x83EAFCu)));  // 00208061 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00208067 fld [esp+0x30]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020806B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020806D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0020806F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00208073 jnp 0x00208085
        LoadSS(c, 1, R32(0x83EB20u));  // 00208075 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x30u);  // 0020807D divss xmm1, [esp+0x30]
        goto loc_00208088;  // 00208083 jmp 0x00208088
    }
    c.xmm[1] = c.xmm[0];  // 00208085 movaps xmm1, xmm0
loc_00208088:
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00208088 movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 0020808E movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00208099 movss [esp+0x44], xmm1
    W32(0x928588u, c.ecx);  // 0020809F mov [0x00928588], ecx
    if (fa > fb) {  // 002080A5 jbe 0x002080AA
        c.xmm[2] = c.xmm[0];  // 002080A7 movaps xmm2, xmm0
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.esi * 2 + 0x18u)));  // 002080AA mov ax, word ptr [ecx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002080B2 movss [esp+0x38], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002080B8 movss [esp+0x34], xmm2
    if (ua == 0) {  // 002080BE jnz 0x002080F1
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 002080C3 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208188;  // 002080C7 jnp 0x00208188
        c.eax = R32(c.esp + 0x24u);  // 002080CD mov eax, [esp+0x24]
        Push(c, c.eax);  // 002080D1 push eax
        c.eax = c.esi;  // 002080D2 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x002080D9);  // 002080D4 call 0x002C3ED0
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 002080D9 movss xmm2, dword ptr [esp+0x38]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 002080DF movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[0] = X86Xmm{};  // 002080E7 xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 002080EA add esp, 0x04
        c.ecx = c.eax;  // 002080ED mov ecx, eax
        goto loc_00208100;  // 002080EF jmp 0x00208100
    }
    c.eax = (c.eax & 0xFFFF);  // 002080F1 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002080F4 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002080F7 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002080FA add ecx, 0x965CF0
loc_00208100:
    if (c.esi == 0) {  // 00208102 jnz 0x0020811B
        LoadSS(c, 1, R32(0x83EB20u));  // 00208104 movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0020810C movss [esp+0x34], xmm1
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00208112 movss [esp+0x38], xmm0
        c.xmm[2] = c.xmm[1];  // 00208118 movaps xmm2, xmm1
    }
    c.xmm[1] = c.xmm[2];  // 0020811B movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 0020811E subss xmm1, [ecx+0x24]
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00208123 movss [esp+0x78], xmm1
    c.edx = R32(c.esp + 0x78u);  // 00208129 mov edx, [esp+0x78]
    c.edx = c.edx & 0x7FFFFFFFu;  // 0020812D and edx, 0x7FFFFFFF
    W32(c.esp + 0x28u, c.edx);  // 00208133 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00208137 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 0020813D mulss xmm1, [esp+0x38]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[2].u[0]);  // 00208146 movss [ecx+0x20], xmm2
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 0020814B movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 00208150 jbe 0x00208159
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00208152 movss [ecx+0x1C], xmm0
        goto loc_0020816B;  // 00208157 jmp 0x0020816B
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00208159 movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00208161 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208170;  // 00208165 jp 0x00208170
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00208167 mulss xmm2, xmm3
loc_0020816B:
    W32(c.ecx + 0x24u, c.xmm[2].u[0]);  // 0020816B movss [ecx+0x24], xmm2
loc_00208170:
    LoadSS(c, 0, R32(0x83EB20u));  // 00208170 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00208178 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020817D mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00208183 mov word ptr [ecx], 0x00
loc_00208188:
    c.eax = R32(c.esp + 0x44u);  // 00208188 mov eax, [esp+0x44]
    Push(c, c.eax);  // 0020818C push eax
    c.eax = c.esi;  // 0020818D mov eax, esi
    CallAt(c, 0x002CF220, 0x00208194);  // 0020818F call 0x002CF220
    Push(c, 0x0u);  // 00208194 push 0x00
    Push(c, c.esi);  // 00208196 push esi
    CallAt(c, 0x002BE5A0, 0x0020819C);  // 00208197 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 0020819C add esp, 0x0C
    c.edx = c.esi;  // 0020819F mov edx, esi
    CallAt(c, 0x002AEBF0, 0x002081A6);  // 002081A1 call 0x002AEBF0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002081A6 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[2] = X86Xmm{};  // 002081AC xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002081B2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208377;  // 002081B6 jnp 0x00208377
    c.ecx = R32(0x95F524u);  // 002081BC mov ecx, [0x0095F524]
    c.edx = R32(c.ecx + 0x4u);  // 002081C2 mov edx, [ecx+0x04]
    c.ecx = uint32_t(R16(c.esp + 0x16u));  // 002081C5 movzx ecx, word ptr [esp+0x16]
    if (c.ecx >= R32(c.edx)) {  // 002081CC jb 0x002081D0
        c.ecx = 0u;  // 002081CE xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 002081D0 mov edx, [edx+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 002081D3 lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 002081D6 lea ecx, [edx+ecx*4+0x04]
    c.edx = R32(c.ecx);  // 002081DA mov edx, [ecx]
    c.eax = c.edi;  // 002081DC mov eax, edi
    if (c.eax >= c.edx) {  // 002081E0 jb 0x002081E4
        c.eax = 0u;  // 002081E2 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002081E4 mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002081E7 imul eax, eax, 0x38
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x36u));  // 002081EA movzx eax, word ptr [eax+ecx*1+0x36]
    c.ecx = R32(c.esp + 0x24u);  // 002081EF mov ecx, [esp+0x24]
    SetLow16(c.eax, (c.eax & 0xFFFF) + (c.ebx & 0xFFFF));  // 002081F3 add ax, bx
    c.eax = c.eax + 1u;  // 002081F6 inc eax
    c.esi = (c.eax & 0xFFFF);  // 002081F7 movzx esi, ax
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.esi * 2 + 0x18u)));  // 002081FA mov ax, word ptr [ecx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00208202 jz 0x0020821D
        c.eax = (c.eax & 0xFFFF);  // 00208204 movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 00208207 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 0020820A shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 0020820D movss xmm0, dword ptr [edx+0x965D14]
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00208215 movss [esp+0x40], xmm0
        goto loc_00208223;  // 0020821B jmp 0x00208223
    }
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0020821D movss [esp+0x40], xmm2
loc_00208223:
    x87_push(c, double(F(c.esp + 0x40u)));  // 00208223 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208227 fsub [esp+0x2C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0020822B fabs
    FstpF(c, c.esp + 0x14u);  // 0020822D fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00208231 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208235 fmul [esp+0x48]
    FstpF(c, c.esp + 0x30u);  // 00208239 fstp [esp+0x30]
    x87_push(c, double(F(0x83EAFCu)));  // 0020823D fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00208243 fld [esp+0x30]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00208247 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00208249 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0020824B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020824F jnp 0x00208261
        LoadSS(c, 0, R32(0x83EB20u));  // 00208251 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x30u);  // 00208259 divss xmm0, [esp+0x30]
        goto loc_00208264;  // 0020825F jmp 0x00208264
    }
    c.xmm[0] = c.xmm[2];  // 00208261 movaps xmm0, xmm2
loc_00208264:
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00208264 movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0020826F movss [esp+0x18], xmm0
    W32(0x928588u, c.ecx);  // 00208275 mov [0x00928588], ecx
    if (fa > fb) {  // 0020827B jbe 0x00208280
        c.xmm[1] = c.xmm[2];  // 0020827D movaps xmm1, xmm2
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.esi * 2 + 0x18u)));  // 00208280 mov ax, word ptr [ecx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00208288 movss [esp+0x10], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0020828E movss [esp+0x1C], xmm1
    if (ua == 0) {  // 00208294 jnz 0x002082C3
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00208299 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208359;  // 0020829D jnp 0x00208359
        Push(c, c.ecx);  // 002082A3 push ecx
        c.eax = c.esi;  // 002082A4 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x002082AB);  // 002082A6 call 0x002C3ED0
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 002082AB movss xmm1, dword ptr [esp+0x20]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 002082B1 movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[2] = X86Xmm{};  // 002082B9 xorps xmm2, xmm2
        c.esp = c.esp + 0x4u;  // 002082BC add esp, 0x04
        c.ecx = c.eax;  // 002082BF mov ecx, eax
        goto loc_002082D2;  // 002082C1 jmp 0x002082D2
    }
    c.eax = (c.eax & 0xFFFF);  // 002082C3 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002082C6 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002082C9 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002082CC add ecx, 0x965CF0
loc_002082D2:
    if (c.esi == 0) {  // 002082D4 jnz 0x002082ED
        LoadSS(c, 0, R32(0x83EB20u));  // 002082D6 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002082DE movss [esp+0x1C], xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002082E4 movss [esp+0x10], xmm2
        c.xmm[1] = c.xmm[0];  // 002082EA movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 002082ED movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 002082F0 subss xmm0, [ecx+0x24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002082F5 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 002082FB mov eax, [esp+0x0C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002082FF and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 00208304 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00208308 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0020830E mulss xmm0, [esp+0x10]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00208317 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 0020831C movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00208321 jbe 0x0020832A
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00208323 movss [ecx+0x1C], xmm2
        goto loc_0020833C;  // 00208328 jmp 0x0020833C
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0020832A movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00208332 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208341;  // 00208336 jp 0x00208341
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00208338 mulss xmm1, xmm3
loc_0020833C:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 0020833C movss [ecx+0x24], xmm1
loc_00208341:
    LoadSS(c, 0, R32(0x83EB20u));  // 00208341 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00208349 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020834E mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00208354 mov word ptr [ecx], 0x00
loc_00208359:
    c.ecx = R32(c.esp + 0x18u);  // 00208359 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0020835D push ecx
    c.eax = c.esi;  // 0020835E mov eax, esi
    CallAt(c, 0x002CF220, 0x00208365);  // 00208360 call 0x002CF220
    Push(c, 0x0u);  // 00208365 push 0x00
    Push(c, c.esi);  // 00208367 push esi
    CallAt(c, 0x002BE5A0, 0x0020836D);  // 00208368 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 0020836D add esp, 0x0C
    c.edx = c.esi;  // 00208370 mov edx, esi
    CallAt(c, 0x002AEBF0, 0x00208377);  // 00208372 call 0x002AEBF0
loc_00208377:
    c.eax = R32(c.esp + 0x5Cu);  // 00208377 mov eax, [esp+0x5C]
    c.xmm[0] = X86Xmm{};  // 0020837B xorps xmm0, xmm0
    c.eax = c.eax + 1u;  // 0020837E inc eax
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x5Cu, c.eax);  // 00208382 mov [esp+0x5C], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00207F00;  // 00208386 jle 0x00207F00
loc_0020838C:
    c.ebx = R32(c.esp + 0x24u);  // 0020838C mov ebx, [esp+0x24]
    c.edi = 0u;  // 00208390 xor edi, edi
    goto loc_002083A0;  // 00208392 jmp 0x002083A0
loc_00208394:
    c.xmm[0] = X86Xmm{};  // 00208394 xorps xmm0, xmm0
    goto loc_002083A0;  // 00208397 jmp 0x002083A0
loc_002083A0:
    c.edx = R32(0x95F524u);  // 002083A0 mov edx, [0x0095F524]
    c.edx = R32(c.edx + 0x4u);  // 002083A6 mov edx, [edx+0x04]
    c.ecx = uint32_t(R16(c.esp + 0x5Au));  // 002083A9 movzx ecx, word ptr [esp+0x5A]
    if (c.ecx >= R32(c.edx)) {  // 002083B0 jb 0x002083B4
        c.ecx = 0u;  // 002083B2 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 002083B4 mov edx, [edx+0x04]
    c.eax = R32(c.esp + 0x74u);  // 002083B7 mov eax, [esp+0x74]
    c.ecx = c.ecx + c.ecx * 2;  // 002083BB lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 002083BE lea ecx, [edx+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 002083C4 jb 0x002083C8
        c.eax = 0u;  // 002083C6 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002083C8 mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002083CB imul eax, eax, 0x38
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.ecx * 1 + 0x36u)));  // 002083CE mov cx, word ptr [eax+ecx*1+0x36]
    c.eax = R32(c.esp + 0x50u);  // 002083D3 mov eax, [esp+0x50]
    SetLow16(c.ecx, (c.ecx & 0xFFFF) + (c.edi & 0xFFFF));  // 002083D7 add cx, di
    if (c.edi != c.eax) goto loc_00208561;  // 002083DC jnz 0x00208561
    c.esi = (c.ecx & 0xFFFF);  // 002083E2 movzx esi, cx
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 002083E5 mov ax, word ptr [ebx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002083ED jz 0x00208408
        c.eax = (c.eax & 0xFFFF);  // 002083EF movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 002083F2 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 002083F5 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x965D14u));  // 002083F8 movss xmm1, dword ptr [edx+0x965D14]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00208400 movss [esp+0x18], xmm1
        goto loc_0020840E;  // 00208406 jmp 0x0020840E
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00208408 movss [esp+0x18], xmm0
loc_0020840E:
    x87_push(c, double(F(0x83EB20u)));  // 0020840E fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208414 fsub [esp+0x20]
    FstpF(c, c.esp + 0x40u);  // 00208418 fstp [esp+0x40]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0020841C fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208420 fsub [esp+0x40]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00208424 fabs
    FstpF(c, c.esp + 0xCu);  // 00208426 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0020842A fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020842E fmul [esp+0x48]
    FstpF(c, c.esp + 0x10u);  // 00208432 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 00208436 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0020843C fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00208440 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00208442 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00208444 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00208448 jnp 0x0020845A
        LoadSS(c, 1, R32(0x83EB20u));  // 0020844A movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x10u);  // 00208452 divss xmm1, [esp+0x10]
        goto loc_0020845D;  // 00208458 jmp 0x0020845D
    }
    c.xmm[1] = c.xmm[0];  // 0020845A movaps xmm1, xmm0
loc_0020845D:
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0020845D movss xmm2, dword ptr [esp+0x40]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00208463 movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0020846E movss [esp+0x44], xmm1
    W32(0x928588u, c.ebx);  // 00208474 mov [0x00928588], ebx
    if (fa > fb) {  // 0020847A jbe 0x0020847F
        c.xmm[2] = c.xmm[0];  // 0020847C movaps xmm2, xmm0
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 0020847F mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00208487 movss [esp+0x14], xmm1
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0020848D movss [esp+0x1C], xmm2
    if (ua == 0) {  // 00208493 jnz 0x002084C2
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00208498 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208558;  // 0020849C jnp 0x00208558
        Push(c, c.ebx);  // 002084A2 push ebx
        c.eax = c.esi;  // 002084A3 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x002084AA);  // 002084A5 call 0x002C3ED0
        LoadSS(c, 2, R32(c.esp + 0x20u));  // 002084AA movss xmm2, dword ptr [esp+0x20]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 002084B0 movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[0] = X86Xmm{};  // 002084B8 xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 002084BB add esp, 0x04
        c.ecx = c.eax;  // 002084BE mov ecx, eax
        goto loc_002084D1;  // 002084C0 jmp 0x002084D1
    }
    c.eax = (c.eax & 0xFFFF);  // 002084C2 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002084C5 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002084C8 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002084CB add ecx, 0x965CF0
loc_002084D1:
    if (c.esi == 0) {  // 002084D3 jnz 0x002084EC
        LoadSS(c, 1, R32(0x83EB20u));  // 002084D5 movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002084DD movss [esp+0x1C], xmm1
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002084E3 movss [esp+0x14], xmm0
        c.xmm[2] = c.xmm[1];  // 002084E9 movaps xmm2, xmm1
    }
    c.xmm[1] = c.xmm[2];  // 002084EC movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 002084EF subss xmm1, [ecx+0x24]
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 002084F4 movss [esp+0x78], xmm1
    c.eax = R32(c.esp + 0x78u);  // 002084FA mov eax, [esp+0x78]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002084FE and eax, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 00208503 mov [esp+0x0C], eax
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00208507 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0020850D mulss xmm1, [esp+0x14]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[2].u[0]);  // 00208516 movss [ecx+0x20], xmm2
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 0020851B movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 00208520 jbe 0x00208529
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00208522 movss [ecx+0x1C], xmm0
        goto loc_0020853B;  // 00208527 jmp 0x0020853B
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00208529 movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00208531 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00208540;  // 00208535 jp 0x00208540
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00208537 mulss xmm2, xmm3
loc_0020853B:
    W32(c.ecx + 0x24u, c.xmm[2].u[0]);  // 0020853B movss [ecx+0x24], xmm2
loc_00208540:
    LoadSS(c, 0, R32(0x83EB20u));  // 00208540 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00208548 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 0020854D mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00208553 mov word ptr [ecx], 0x00
loc_00208558:
    c.ecx = R32(c.esp + 0x44u);  // 00208558 mov ecx, [esp+0x44]
    goto loc_002087FE;  // 0020855C jmp 0x002087FE
loc_00208561:
    c.eax = c.eax + 1u;  // 00208561 inc eax
    if (c.edi != c.eax) goto loc_002086E8;  // 00208564 jnz 0x002086E8
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0020856A movss xmm2, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00208573 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002086E8;  // 00208577 jnp 0x002086E8
    c.esi = (c.ecx & 0xFFFF);  // 0020857D movzx esi, cx
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 00208580 mov ax, word ptr [ebx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00208588 jz 0x002085A3
        c.eax = (c.eax & 0xFFFF);  // 0020858A movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 0020858D lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00208590 shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x965D14u));  // 00208593 movss xmm1, dword ptr [edx+0x965D14]
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0020859B movss [esp+0x38], xmm1
        goto loc_002085A9;  // 002085A1 jmp 0x002085A9
    }
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002085A3 movss [esp+0x38], xmm0
loc_002085A9:
    x87_push(c, double(F(c.esp + 0x38u)));  // 002085A9 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002085AD fsub [esp+0x20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002085B1 fabs
    FstpF(c, c.esp + 0xCu);  // 002085B3 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002085B7 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002085BB fmul [esp+0x48]
    FstpF(c, c.esp + 0x10u);  // 002085BF fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002085C3 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002085C9 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002085CD fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002085CF fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002085D1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002085D5 jnp 0x002085E7
        LoadSS(c, 1, R32(0x83EB20u));  // 002085D7 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x10u);  // 002085DF divss xmm1, [esp+0x10]
        goto loc_002085EA;  // 002085E5 jmp 0x002085EA
    }
    c.xmm[1] = c.xmm[0];  // 002085E7 movaps xmm1, xmm0
loc_002085EA:
    LoadSS(c, 3, R32(0x83EB4Cu));  // 002085EA movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002085F5 movss [esp+0x4C], xmm1
    W32(0x928588u, c.ebx);  // 002085FB mov [0x00928588], ebx
    if (fa > fb) {  // 00208601 jbe 0x00208606
        c.xmm[2] = c.xmm[0];  // 00208603 movaps xmm2, xmm0
    }
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 00208606 mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0020860E movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 00208614 movss [esp+0x2C], xmm2
    if (ua == 0) {  // 0020861A jnz 0x00208649
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0020861F lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002086DF;  // 00208623 jnp 0x002086DF
        Push(c, c.ebx);  // 00208629 push ebx
        c.eax = c.esi;  // 0020862A mov eax, esi
        CallAt(c, 0x002C3ED0, 0x00208631);  // 0020862C call 0x002C3ED0
        LoadSS(c, 2, R32(c.esp + 0x30u));  // 00208631 movss xmm2, dword ptr [esp+0x30]
        LoadSS(c, 3, R32(0x83EB4Cu));  // 00208637 movss xmm3, dword ptr [0x0083EB4C]
        c.xmm[0] = X86Xmm{};  // 0020863F xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 00208642 add esp, 0x04
        c.ecx = c.eax;  // 00208645 mov ecx, eax
        goto loc_00208658;  // 00208647 jmp 0x00208658
    }
    c.eax = (c.eax & 0xFFFF);  // 00208649 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 0020864C lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 0020864F shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00208652 add ecx, 0x965CF0
loc_00208658:
    if (c.esi == 0) {  // 0020865A jnz 0x00208673
        LoadSS(c, 1, R32(0x83EB20u));  // 0020865C movss xmm1, dword ptr [0x0083EB20]
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00208664 movss [esp+0x2C], xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0020866A movss [esp+0x28], xmm0
        c.xmm[2] = c.xmm[1];  // 00208670 movaps xmm2, xmm1
    }
    c.xmm[1] = c.xmm[2];  // 00208673 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 00208676 subss xmm1, [ecx+0x24]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0020867B movss [esp+0x7C], xmm1
    c.eax = R32(c.esp + 0x7Cu);  // 00208681 mov eax, [esp+0x7C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00208685 and eax, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 0020868A mov [esp+0x0C], eax
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0020868E movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00208694 mulss xmm1, [esp+0x28]
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[2].u[0]);  // 0020869D movss [ecx+0x20], xmm2
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 002086A2 movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 002086A7 jbe 0x002086B0
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002086A9 movss [ecx+0x1C], xmm0
        goto loc_002086C2;  // 002086AE jmp 0x002086C2
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 002086B0 movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002086B8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002086C7;  // 002086BC jp 0x002086C7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002086BE mulss xmm2, xmm3
loc_002086C2:
    W32(c.ecx + 0x24u, c.xmm[2].u[0]);  // 002086C2 movss [ecx+0x24], xmm2
loc_002086C7:
    LoadSS(c, 0, R32(0x83EB20u));  // 002086C7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 002086CF movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 002086D4 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 002086DA mov word ptr [ecx], 0x00
loc_002086DF:
    c.ecx = R32(c.esp + 0x4Cu);  // 002086DF mov ecx, [esp+0x4C]
    goto loc_002087FE;  // 002086E3 jmp 0x002087FE
loc_002086E8:
    c.esi = (c.ecx & 0xFFFF);  // 002086E8 movzx esi, cx
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 002086EB mov ax, word ptr [ebx+esi*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002086F3 jz 0x0020870E
        c.eax = (c.eax & 0xFFFF);  // 002086F5 movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 002086F8 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 002086FB shl edx, 0x04
        LoadSS(c, 1, R32(c.edx + 0x965D14u));  // 002086FE movss xmm1, dword ptr [edx+0x965D14]
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00208706 movss [esp+0x34], xmm1
        goto loc_00208714;  // 0020870C jmp 0x00208714
    }
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0020870E movss [esp+0x34], xmm0
loc_00208714:
    x87_push(c, double(F(c.esp + 0x34u)));  // 00208714 fld [esp+0x34]
    LoadSS(c, 4, R32(0x83EB20u));  // 00208718 movss xmm4, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208720 fsub [0x0083EB20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00208726 fabs
    FstpF(c, c.esp + 0xCu);  // 00208728 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0020872C fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208730 fmul [esp+0x48]
    FstpF(c, c.esp + 0x10u);  // 00208734 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 00208738 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0020873E fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00208742 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00208744 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00208746 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020874A jnp 0x00208757
        c.xmm[3] = c.xmm[4];  // 0020874C movaps xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.esp + 0x10u);  // 0020874F divss xmm3, [esp+0x10]
        goto loc_0020875A;  // 00208755 jmp 0x0020875A
    }
    c.xmm[3] = c.xmm[0];  // 00208757 movaps xmm3, xmm0
loc_0020875A:
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.esi * 2 + 0x18u)));  // 0020875A mov ax, word ptr [ebx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 00208762 movss [esp+0x24], xmm3
    W32(0x928588u, c.ebx);  // 00208768 mov [0x00928588], ebx
    c.xmm[1] = c.xmm[0];  // 0020876E movaps xmm1, xmm0
    if (ua == 0) goto loc_002087FA;  // 00208771 jz 0x002087FA
    c.eax = (c.eax & 0xFFFF);  // 00208777 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 0020877A lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 0020877D shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00208780 add ecx, 0x965CF0
    if (c.esi == 0) {  // 00208788 jnz 0x00208790
        c.xmm[1] = c.xmm[4];  // 0020878A movaps xmm1, xmm4
        c.xmm[3] = c.xmm[0];  // 0020878D movaps xmm3, xmm0
    }
    c.xmm[2] = c.xmm[1];  // 00208790 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x24u);  // 00208793 subss xmm2, [ecx+0x24]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 00208798 movss [esp+0x70], xmm2
    c.eax = R32(c.esp + 0x70u);  // 0020879E mov eax, [esp+0x70]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002087A2 and eax, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 002087A7 mov [esp+0x0C], eax
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002087AB movss xmm2, dword ptr [esp+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002087B1 mulss xmm2, xmm3
    LoadSS(c, 3, R32(0x83EB4Cu));  // 002087B5 movss xmm3, dword ptr [0x0083EB4C]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 002087C0 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 002087C5 movss [ecx+0x1C], xmm2
    if (fa > fb) {  // 002087CA jbe 0x002087D3
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002087CC movss [ecx+0x1C], xmm0
        goto loc_002087E5;  // 002087D1 jmp 0x002087E5
    }
    LoadSS(c, 2, R32(c.ecx + 0x24u));  // 002087D3 movss xmm2, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 002087DB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002087EA;  // 002087DF jp 0x002087EA
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002087E1 mulss xmm1, xmm3
loc_002087E5:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002087E5 movss [ecx+0x24], xmm1
loc_002087EA:
    W32(c.ecx + 0x28u, c.xmm[4].u[0]);  // 002087EA movss [ecx+0x28], xmm4
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 002087EF mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 002087F5 mov word ptr [ecx], 0x00
loc_002087FA:
    c.ecx = R32(c.esp + 0x24u);  // 002087FA mov ecx, [esp+0x24]
loc_002087FE:
    c.eax = c.esi;  // 002087FE mov eax, esi
    Push(c, c.ecx);  // 00208800 push ecx
    CallAt(c, 0x002CF220, 0x00208806);  // 00208801 call 0x002CF220
    Push(c, 0x0u);  // 00208806 push 0x00
    Push(c, c.esi);  // 00208808 push esi
    CallAt(c, 0x002BE5A0, 0x0020880E);  // 00208809 call 0x002BE5A0
    c.edx = c.esi;  // 0020880E mov edx, esi
    c.esp = c.esp + 0xCu;  // 00208810 add esp, 0x0C
    CallAt(c, 0x002AEBF0, 0x00208818);  // 00208813 call 0x002AEBF0
    c.edi = c.edi + 1u;  // 00208818 inc edi
    if (int32_t(c.edi) < int32_t(0x3u)) goto loc_00208394;  // 0020881C jl 0x00208394
    LoadSS(c, 0, R32(0x83EB20u));  // 00208822 movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(c.esp + 0x74u);  // 0020882A mov eax, [esp+0x74]
    Push(c, 0x0u);  // 0020882E push 0x00
    c.esi = 0x1u;  // 00208830 mov esi, 0x01
    Push(c, c.esi);  // 00208835 push esi
    c.edx = c.esp + 0x98u;  // 00208836 lea edx, [esp+0x98]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0020883D movss [esp+0xA4], xmm0
    c.xmm[0] = X86Xmm{};  // 00208846 xorps xmm0, xmm0
    Push(c, c.edx);  // 00208849 push edx
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0020884A movss [esp+0xA4], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00208853 movss [esp+0xA0], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0020885C movss [esp+0x9C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00208865 movaps xmm1, [esp+0x9C]
    Push(c, c.eax);  // 0020886D push eax
    Push(c, c.ebx);  // 0020886E push ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xA4u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020886F movaps [esp+0xA4], xmm1
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00208877 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00208880 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00208889 movss [esp+0xBC], xmm0
    W8(0x929CC8u, uint8_t(0x1u));  // 00208892 mov byte ptr [0x00929CC8], 0x01
    W32(0x92980Cu, c.esi);  // 00208899 mov [0x0092980C], esi
    CallAt(c, 0x002E67D0, 0x002088A4);  // 0020889F call 0x002E67D0
    c.edi = R32(c.esp + 0x68u);  // 002088A4 mov edi, [esp+0x68]
    c.eax = R32(c.edi + 0x24Cu);  // 002088A8 mov eax, [edi+0x24C]
    c.ecx = 0u;  // 002088AE xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x2u)));  // 002088B0 mov cx, word ptr [eax+0x02]
    c.esp = c.esp + 0x14u;  // 002088B4 add esp, 0x14
    c.ecx = c.ecx & 0xFDFFu;  // 002088B7 and ecx, 0xFDFF
    c.ecx = c.ecx | 0x20u;  // 002088BD or ecx, 0x20
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));  // 002088C0 mov word ptr [eax+0x02], cx
    if ((uint32_t(R8(0x98EEDCu)) & 0x1u) != 0) goto loc_0020890B;  // 002088CB jnz 0x0020890B
    W32(0x98EEDCu, R32(0x98EEDCu) | c.esi);  // 002088CD or [0x0098EEDC], esi
    c.ecx = 0u;  // 002088D3 xor ecx, ecx
    c.edx = 0x838914u;  // 002088D5 mov edx, 0x838914
    SetLow8(c.eax, 0x74u);  // 002088DA mov al, 0x74
    c.esp = c.esp;  // 002088DC lea esp, [esp]
loc_002088E0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002088EA;  // 002088E2 jl 0x002088EA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002088EA;  // 002088E6 jnle 0x002088EA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002088E8 add al, 0x20
loc_002088EA:
    c.ebx = c.ecx;  // 002088EA mov ebx, ecx
    c.ebx = c.ebx >> 27u;  // 002088EC shr ebx, 0x1B
    c.ecx = c.ecx << 5u;  // 002088EF shl ecx, 0x05
    c.ebx = c.ebx | c.ecx;  // 002088F2 or ebx, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002088F4 movsx eax, al
    c.ebx = c.ebx ^ c.eax;  // 002088F7 xor ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002088F9 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002088FC inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.ebx;  // 002088FF mov ecx, ebx
    if (ua != 0) goto loc_002088E0;  // 00208901 jnz 0x002088E0
    W32(0x98EED8u, c.ebx);  // 00208903 mov [0x0098EED8], ebx
    goto loc_00208911;  // 00208909 jmp 0x00208911
loc_0020890B:
    c.ebx = R32(0x98EED8u);  // 0020890B mov ebx, [0x0098EED8]
loc_00208911:
    c.eax = R32(c.edi + 0x22Cu);  // 00208911 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_00208986;  // 00208919 jz 0x00208986
    if (c.ebx != 0) {  // 0020891D jz 0x00208927
        Push(c, c.ebx);  // 0020891F push ebx
        CallAt(c, 0x0023A440, 0x00208925);  // 00208920 call 0x0023A440
        goto loc_0020892A;  // 00208925 jmp 0x0020892A
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00208927 or eax, 0xFFFFFFFF
loc_0020892A:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) != 0) goto loc_00208972;  // 00208931 jnz 0x00208972
    W32(0x98B840u, R32(0x98B840u) | c.esi);  // 00208933 or [0x0098B840], esi
    c.edx = 0u;  // 00208939 xor edx, edx
    c.esi = 0x832B04u;  // 0020893B mov esi, 0x832B04
    SetLow8(c.ecx, 0x74u);  // 00208940 mov cl, 0x74
loc_00208942:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0020894F;  // 00208945 jl 0x0020894F
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0020894F;  // 0020894A jnle 0x0020894F
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 0020894C add cl, 0x20
loc_0020894F:
    c.edi = c.edx;  // 0020894F mov edi, edx
    c.edi = c.edi >> 27u;  // 00208951 shr edi, 0x1B
    c.edx = c.edx << 5u;  // 00208954 shl edx, 0x05
    c.edi = c.edi | c.edx;  // 00208957 or edi, edx
    c.ecx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 00208959 movsx ecx, cl
    c.edi = c.edi ^ c.ecx;  // 0020895C xor edi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 0020895E mov cl, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 00208961 inc esi
    ua = (c.ecx & 0xFF);
    c.edx = c.edi;  // 00208964 mov edx, edi
    if (ua != 0) goto loc_00208942;  // 00208966 jnz 0x00208942
    c.edi = R32(c.esp + 0x54u);  // 00208968 mov edi, [esp+0x54]
    W32(0x98B83Cu, c.edx);  // 0020896C mov [0x0098B83C], edx
loc_00208972:
    if (int32_t(c.eax) >= 0) goto loc_00208982;  // 00208974 jnl 0x00208982
    if (c.ebx != R32(0x98B83Cu)) goto loc_00208982;  // 0020897C jnz 0x00208982
    c.esi = 0u;  // 0020897E xor esi, esi
    goto loc_00208989;  // 00208980 jmp 0x00208989
loc_00208982:
    c.esi = c.eax;  // 00208982 mov esi, eax
    goto loc_00208989;  // 00208984 jmp 0x00208989
loc_00208986:
    c.esi = c.esi | 0xFFFFFFFFu;  // 00208986 or esi, 0xFFFFFFFF
loc_00208989:
    if (int32_t(c.esi) >= 0) {  // 0020898B jl 0x002089B7
        CallAt(c, 0x002D7210, 0x00208992);  // 0020898D call 0x002D7210
        c.eax = R32(c.edi + 0x22Cu);  // 00208992 mov eax, [edi+0x22C]
        c.ecx = R32(c.eax + 0x20u);  // 00208998 mov ecx, [eax+0x20]
        if (c.ecx != 0) {  // 0020899D jz 0x002089AA
            c.edx = uint32_t(R8(c.eax + 0x60u));  // 0020899F movzx edx, byte ptr [eax+0x60]
            c.edx = c.edx << 6u;  // 002089A3 shl edx, 0x06
            c.ecx = c.edx + c.ecx * 1 + 0x30u;  // 002089A6 lea ecx, [edx+ecx*1+0x30]
        }
        c.esi = c.esi << 6u;  // 002089AA shl esi, 0x06
        c.esi = c.esi + c.ecx;  // 002089AD add esi, ecx
        if (c.esi != 0) goto loc_00208A56;  // 002089B1 jnz 0x00208A56
    }
    c.edi = R32(c.ebp + 0x8u);  // 002089B7 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x136Cu);  // 002089BA mov eax, [edi+0x136C]
    if (c.eax == 0) goto loc_002089FC;  // 002089C2 jz 0x002089FC
    c.ecx = R32(c.eax + 0x1A0u);  // 002089C4 mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 002089CA mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002089CC and eax, 0xFFF
    c.edx = 0u;  // 002089D1 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002089EF;  // 002089D8 jnl 0x002089EF
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002089DA mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002089E1 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002089EF;  // 002089E6 jnz 0x002089EF
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002089E8 mov edx, [eax*8+0x97A968]
loc_002089EF:
    if (c.edx != R32(c.edi)) goto loc_002089FC;  // 002089F1 jnz 0x002089FC
    Push(c, c.edi);  // 002089F3 push edi
    CallAt(c, 0x00205C00, 0x002089F9);  // 002089F4 call 0x00205C00
    c.esp = c.esp + 0x4u;  // 002089F9 add esp, 0x04
loc_002089FC:
    c.eax = R32(c.edi + 0x4u);  // 002089FC mov eax, [edi+0x04]
    c.ecx = R32(c.edi + 0xA0u);  // 002089FF mov ecx, [edi+0xA0]
    W32(c.edi + 0x136Cu, 0x0u);  // 00208A05 mov dword ptr [edi+0x136C], 0x00
    c.esi = R32(c.eax + 0x3Cu);  // 00208A0F mov esi, [eax+0x3C]
    ua = 0u; ub = c.esi;
    c.esi = 0u - c.esi;  // 00208A12 neg esi
    c.esi = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 00208A14 sbb esi, esi
    W32(c.edi + c.ecx * 8 + 0x38u, 0x1u);  // 00208A16 mov dword ptr [edi+ecx*8+0x38], 0x01
    c.edx = R32(c.edi + 0xA0u);  // 00208A1E mov edx, [edi+0xA0]
    c.esi = c.esi & 0xFFFFFFFDu;  // 00208A24 and esi, 0xFFFFFFFD
    c.esi = c.esi + 0x5u;  // 00208A27 add esi, 0x05
    W32(c.edi + c.edx * 8 + 0x3Cu, c.esi);  // 00208A2A mov [edi+edx*8+0x3C], esi
    W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);  // 00208A2E inc [edi+0xA0]
    c.eax = c.edi;  // 00208A34 mov eax, edi
    CallAt(c, 0x001FD860, 0x00208A3B);  // 00208A36 call 0x001FD860
    c.eax = R32(c.edi + 0xBCu);  // 00208A3B mov eax, [edi+0xBC]
    W32(c.edi + c.eax * 4 + 0xA4u, c.esi);  // 00208A41 mov [edi+eax*4+0xA4], esi
    c.eax = 0x1u;  // 00208A48 mov eax, 0x01
    c.edi = Pop(c);  // 00208A4D pop edi
    c.esi = Pop(c);  // 00208A4E pop esi
    c.ebx = Pop(c);  // 00208A4F pop ebx
    c.esp = c.ebp;  // 00208A50 mov esp, ebp
    c.ebp = Pop(c);  // 00208A52 pop ebp
    return Ret(c, 0x4);  // 00208A53 ret 0x04
loc_00208A56:
    if (c.eax == 0) goto loc_00208ACC;  // 00208A58 jz 0x00208ACC
    c.ebx = R32(0x98EED8u);  // 00208A5A mov ebx, [0x0098EED8]
    if (c.ebx != 0) {  // 00208A62 jz 0x00208A6C
        Push(c, c.ebx);  // 00208A64 push ebx
        CallAt(c, 0x0023A440, 0x00208A6A);  // 00208A65 call 0x0023A440
        goto loc_00208A6F;  // 00208A6A jmp 0x00208A6F
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00208A6C or eax, 0xFFFFFFFF
loc_00208A6F:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) != 0) goto loc_00208AB8;  // 00208A76 jnz 0x00208AB8
    W32(0x98B840u, R32(0x98B840u) | 0x1u);  // 00208A78 or dword ptr [0x0098B840], 0x01
    c.edx = 0u;  // 00208A7F xor edx, edx
    c.esi = 0x832B04u;  // 00208A81 mov esi, 0x832B04
    SetLow8(c.ecx, 0x74u);  // 00208A86 mov cl, 0x74
loc_00208A88:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_00208A95;  // 00208A8B jl 0x00208A95
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_00208A95;  // 00208A90 jnle 0x00208A95
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 00208A92 add cl, 0x20
loc_00208A95:
    c.edi = c.edx;  // 00208A95 mov edi, edx
    c.edi = c.edi >> 27u;  // 00208A97 shr edi, 0x1B
    c.edx = c.edx << 5u;  // 00208A9A shl edx, 0x05
    c.edi = c.edi | c.edx;  // 00208A9D or edi, edx
    c.ecx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 00208A9F movsx ecx, cl
    c.edi = c.edi ^ c.ecx;  // 00208AA2 xor edi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 00208AA4 mov cl, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 00208AA7 inc esi
    ua = (c.ecx & 0xFF);
    c.edx = c.edi;  // 00208AAA mov edx, edi
    if (ua != 0) goto loc_00208A88;  // 00208AAC jnz 0x00208A88
    c.edi = R32(c.esp + 0x54u);  // 00208AAE mov edi, [esp+0x54]
    W32(0x98B83Cu, c.edx);  // 00208AB2 mov [0x0098B83C], edx
loc_00208AB8:
    if (int32_t(c.eax) >= 0) goto loc_00208AC8;  // 00208ABA jnl 0x00208AC8
    if (c.ebx != R32(0x98B83Cu)) goto loc_00208AC8;  // 00208AC2 jnz 0x00208AC8
    c.esi = 0u;  // 00208AC4 xor esi, esi
    goto loc_00208ACF;  // 00208AC6 jmp 0x00208ACF
loc_00208AC8:
    c.esi = c.eax;  // 00208AC8 mov esi, eax
    goto loc_00208ACF;  // 00208ACA jmp 0x00208ACF
loc_00208ACC:
    c.esi = c.esi | 0xFFFFFFFFu;  // 00208ACC or esi, 0xFFFFFFFF
loc_00208ACF:
    if (int32_t(c.esi) >= 0) goto loc_00208B76;  // 00208AD1 jnl 0x00208B76
    c.edi = R32(c.ebp + 0x8u);  // 00208AD7 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x136Cu);  // 00208ADA mov eax, [edi+0x136C]
    if (c.eax == 0) goto loc_00208B1C;  // 00208AE2 jz 0x00208B1C
    c.ecx = R32(c.eax + 0x1A0u);  // 00208AE4 mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 00208AEA mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00208AEC and eax, 0xFFF
    c.edx = 0u;  // 00208AF1 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00208B0F;  // 00208AF8 jnl 0x00208B0F
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00208AFA mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00208B01 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00208B0F;  // 00208B06 jnz 0x00208B0F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00208B08 mov edx, [eax*8+0x97A968]
loc_00208B0F:
    if (c.edx != R32(c.edi)) goto loc_00208B1C;  // 00208B11 jnz 0x00208B1C
    Push(c, c.edi);  // 00208B13 push edi
    CallAt(c, 0x00205C00, 0x00208B19);  // 00208B14 call 0x00205C00
    c.esp = c.esp + 0x4u;  // 00208B19 add esp, 0x04
loc_00208B1C:
    c.edx = R32(c.edi + 0x4u);  // 00208B1C mov edx, [edi+0x04]
    c.eax = R32(c.edi + 0xA0u);  // 00208B1F mov eax, [edi+0xA0]
    W32(c.edi + 0x136Cu, 0x0u);  // 00208B25 mov dword ptr [edi+0x136C], 0x00
    c.esi = R32(c.edx + 0x3Cu);  // 00208B2F mov esi, [edx+0x3C]
    ua = 0u; ub = c.esi;
    c.esi = 0u - c.esi;  // 00208B32 neg esi
    c.esi = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 00208B34 sbb esi, esi
    W32(c.edi + c.eax * 8 + 0x38u, 0x1u);  // 00208B36 mov dword ptr [edi+eax*8+0x38], 0x01
    c.ecx = R32(c.edi + 0xA0u);  // 00208B3E mov ecx, [edi+0xA0]
    c.esi = c.esi & 0xFFFFFFFDu;  // 00208B44 and esi, 0xFFFFFFFD
    c.esi = c.esi + 0x5u;  // 00208B47 add esi, 0x05
    W32(c.edi + c.ecx * 8 + 0x3Cu, c.esi);  // 00208B4A mov [edi+ecx*8+0x3C], esi
    W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);  // 00208B4E inc [edi+0xA0]
    c.eax = c.edi;  // 00208B54 mov eax, edi
    CallAt(c, 0x001FD860, 0x00208B5B);  // 00208B56 call 0x001FD860
    c.edx = R32(c.edi + 0xBCu);  // 00208B5B mov edx, [edi+0xBC]
    W32(c.edi + c.edx * 4 + 0xA4u, c.esi);  // 00208B61 mov [edi+edx*4+0xA4], esi
    c.eax = 0x1u;  // 00208B68 mov eax, 0x01
    c.edi = Pop(c);  // 00208B6D pop edi
    c.esi = Pop(c);  // 00208B6E pop esi
    c.ebx = Pop(c);  // 00208B6F pop ebx
    c.esp = c.ebp;  // 00208B70 mov esp, ebp
    c.ebp = Pop(c);  // 00208B72 pop ebp
    return Ret(c, 0x4);  // 00208B73 ret 0x04
loc_00208B76:
    c.eax = c.esp + 0xD0u;  // 00208B76 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 00208B7D push eax
    Push(c, c.edi);  // 00208B7E push edi
    CallAt(c, 0x002DE120, 0x00208B84);  // 00208B7F call 0x002DE120
    c.ecx = c.esp + 0x110u;  // 00208B84 lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 00208B8B push ecx
    c.ecx = c.esi;  // 00208B8C mov ecx, esi
    c.eax = c.edi;  // 00208B8E mov eax, edi
    CallAt(c, 0x002D6800, 0x00208B95);  // 00208B90 call 0x002D6800
    if ((uint32_t(R8(0x98EEDCu)) & 0x2u) != 0) goto loc_00208BDD;  // 00208B9C jnz 0x00208BDD
    W32(0x98EEDCu, R32(0x98EEDCu) | 0x2u);  // 00208B9E or dword ptr [0x0098EEDC], 0x02
    c.ecx = 0u;  // 00208BA5 xor ecx, ecx
    c.edx = 0x831E14u;  // 00208BA7 mov edx, 0x831E14
    SetLow8(c.eax, 0x74u);  // 00208BAC mov al, 0x74
    c.edi = c.edi;  // 00208BAE mov edi, edi
loc_00208BB0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_00208BBA;  // 00208BB2 jl 0x00208BBA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_00208BBA;  // 00208BB6 jnle 0x00208BBA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 00208BB8 add al, 0x20
loc_00208BBA:
    c.esi = c.ecx;  // 00208BBA mov esi, ecx
    c.esi = c.esi >> 27u;  // 00208BBC shr esi, 0x1B
    c.ecx = c.ecx << 5u;  // 00208BBF shl ecx, 0x05
    c.esi = c.esi | c.ecx;  // 00208BC2 or esi, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00208BC4 movsx eax, al
    c.esi = c.esi ^ c.eax;  // 00208BC7 xor esi, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 00208BC9 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 00208BCC inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.esi;  // 00208BCF mov ecx, esi
    if (ua != 0) goto loc_00208BB0;  // 00208BD1 jnz 0x00208BB0
    c.edi = c.ecx;  // 00208BD3 mov edi, ecx
    W32(0x98EED4u, c.edi);  // 00208BD5 mov [0x0098EED4], edi
    goto loc_00208BE3;  // 00208BDB jmp 0x00208BE3
loc_00208BDD:
    c.edi = R32(0x98EED4u);  // 00208BDD mov edi, [0x0098EED4]
loc_00208BE3:
    c.ecx = R32(c.esp + 0x3Cu);  // 00208BE3 mov ecx, [esp+0x3C]
    c.ebx = R32(c.ecx + 0x22Cu);  // 00208BE7 mov ebx, [ecx+0x22C]
    if (c.ebx == 0) goto loc_00208C3D;  // 00208BEF jz 0x00208C3D
    if (c.edi != 0) {  // 00208BF3 jz 0x00208C01
        Push(c, c.edi);  // 00208BF5 push edi
        c.eax = c.ebx;  // 00208BF6 mov eax, ebx
        CallAt(c, 0x0023A440, 0x00208BFD);  // 00208BF8 call 0x0023A440
        c.esi = c.eax;  // 00208BFD mov esi, eax
        goto loc_00208C04;  // 00208BFF jmp 0x00208C04
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 00208C01 or esi, 0xFFFFFFFF
loc_00208C04:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) == 0) {  // 00208C0B jnz 0x00208C29
        c.eax = R32(0x98B840u);  // 00208C0D mov eax, [0x0098B840]
        c.eax = c.eax | 0x1u;  // 00208C12 or eax, 0x01
        c.edx = 0x832B04u;  // 00208C15 mov edx, 0x832B04
        W32(0x98B840u, c.eax);  // 00208C1A mov [0x0098B840], eax
        CallAt(c, 0x00292FE0, 0x00208C24);  // 00208C1F call 0x00292FE0
        W32(0x98B83Cu, c.eax);  // 00208C24 mov [0x0098B83C], eax
    }
    if (int32_t(c.esi) >= 0) goto loc_00208C39;  // 00208C2B jnl 0x00208C39
    if (c.edi != R32(0x98B83Cu)) goto loc_00208C39;  // 00208C33 jnz 0x00208C39
    c.eax = 0u;  // 00208C35 xor eax, eax
    goto loc_00208C40;  // 00208C37 jmp 0x00208C40
loc_00208C39:
    c.eax = c.esi;  // 00208C39 mov eax, esi
    goto loc_00208C40;  // 00208C3B jmp 0x00208C40
loc_00208C3D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00208C3D or eax, 0xFFFFFFFF
loc_00208C40:
    if (int32_t(c.eax) >= 0) goto loc_00208CEF;  // 00208C42 jnl 0x00208CEF
    c.edx = R32(c.ebp + 0x8u);  // 00208C48 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x136Cu);  // 00208C4B mov eax, [edx+0x136C]
    if (c.eax == 0) goto loc_00208C92;  // 00208C53 jz 0x00208C92
    c.ecx = R32(c.eax + 0x1A0u);  // 00208C55 mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 00208C5B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00208C5D and eax, 0xFFF
    c.edx = 0u;  // 00208C62 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00208C80;  // 00208C69 jnl 0x00208C80
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00208C6B mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00208C72 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00208C80;  // 00208C77 jnz 0x00208C80
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00208C79 mov edx, [eax*8+0x97A968]
loc_00208C80:
    c.edi = R32(c.ebp + 0x8u);  // 00208C80 mov edi, [ebp+0x08]
    if (c.edx != R32(c.edi)) goto loc_00208C95;  // 00208C85 jnz 0x00208C95
    Push(c, c.edi);  // 00208C87 push edi
    CallAt(c, 0x00205C00, 0x00208C8D);  // 00208C88 call 0x00205C00
    c.esp = c.esp + 0x4u;  // 00208C8D add esp, 0x04
    goto loc_00208C95;  // 00208C90 jmp 0x00208C95
loc_00208C92:
    c.edi = R32(c.ebp + 0x8u);  // 00208C92 mov edi, [ebp+0x08]
loc_00208C95:
    c.eax = R32(c.edi + 0x4u);  // 00208C95 mov eax, [edi+0x04]
    c.ecx = R32(c.edi + 0xA0u);  // 00208C98 mov ecx, [edi+0xA0]
    W32(c.edi + 0x136Cu, 0x0u);  // 00208C9E mov dword ptr [edi+0x136C], 0x00
    c.esi = R32(c.eax + 0x3Cu);  // 00208CA8 mov esi, [eax+0x3C]
    ua = 0u; ub = c.esi;
    c.esi = 0u - c.esi;  // 00208CAB neg esi
    c.esi = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 00208CAD sbb esi, esi
    W32(c.edi + c.ecx * 8 + 0x38u, 0x1u);  // 00208CAF mov dword ptr [edi+ecx*8+0x38], 0x01
    c.edx = R32(c.edi + 0xA0u);  // 00208CB7 mov edx, [edi+0xA0]
    c.esi = c.esi & 0xFFFFFFFDu;  // 00208CBD and esi, 0xFFFFFFFD
    c.esi = c.esi + 0x5u;  // 00208CC0 add esi, 0x05
    W32(c.edi + c.edx * 8 + 0x3Cu, c.esi);  // 00208CC3 mov [edi+edx*8+0x3C], esi
    W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);  // 00208CC7 inc [edi+0xA0]
    c.eax = c.edi;  // 00208CCD mov eax, edi
    CallAt(c, 0x001FD860, 0x00208CD4);  // 00208CCF call 0x001FD860
    c.eax = R32(c.edi + 0xBCu);  // 00208CD4 mov eax, [edi+0xBC]
    W32(c.edi + c.eax * 4 + 0xA4u, c.esi);  // 00208CDA mov [edi+eax*4+0xA4], esi
    c.eax = 0x1u;  // 00208CE1 mov eax, 0x01
    c.edi = Pop(c);  // 00208CE6 pop edi
    c.esi = Pop(c);  // 00208CE7 pop esi
    c.ebx = Pop(c);  // 00208CE8 pop ebx
    c.esp = c.ebp;  // 00208CE9 mov esp, ebp
    c.ebp = Pop(c);  // 00208CEB pop ebp
    return Ret(c, 0x4);  // 00208CEC ret 0x04
loc_00208CEF:
    if (c.ebx == 0) {  // 00208CF1 jnz 0x00208D0C
        c.ecx = c.esp + 0x90u;  // 00208CF3 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 00208CFA push ecx
        CallAt(c, 0x0001C140, 0x00208D00);  // 00208CFB call 0x0001C140
        c.esp = c.esp + 0x4u;  // 00208D00 add esp, 0x04
        c.esi = c.esp + 0x90u;  // 00208D03 lea esi, [esp+0x90]
        goto loc_00208D16;  // 00208D0A jmp 0x00208D16
    }
    c.edx = R32(c.ebx + 0x20u);  // 00208D0C mov edx, [ebx+0x20]
    c.eax = c.eax << 6u;  // 00208D0F shl eax, 0x06
    c.esi = c.eax + c.edx * 1 + 0x30u;  // 00208D12 lea esi, [eax+edx*1+0x30]
loc_00208D16:
    c.edi = c.esp + 0xD0u;  // 00208D16 lea edi, [esp+0xD0]
    c.ecx = 0x10u;  // 00208D1D mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 00208D22 rep movsd
    c.ecx = R32(c.esp + 0x54u);  // 00208D24 mov ecx, [esp+0x54]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00208D28 movaps xmm0, [esp+0x100]
    c.eax = c.ecx + 0x160u;  // 00208D30 lea eax, [ecx+0x160]
    c.edx = c.eax;  // 00208D36 mov edx, eax
    c.esi = R32(c.edx);  // 00208D38 mov esi, [edx]
    W32(c.esp + 0x90u, c.esi);  // 00208D3A mov [esp+0x90], esi
    c.esi = R32(c.edx + 0x4u);  // 00208D41 mov esi, [edx+0x04]
    W32(c.esp + 0x94u, c.esi);  // 00208D44 mov [esp+0x94], esi
    c.esi = R32(c.edx + 0x8u);  // 00208D4B mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00208D4E mov edx, [edx+0x0C]
    W32(c.esp + 0x9Cu, c.edx);  // 00208D51 mov [esp+0x9C], edx
    c.edx = c.eax + 0x10u;  // 00208D58 lea edx, [eax+0x10]
    W32(c.esp + 0x98u, c.esi);  // 00208D5B mov [esp+0x98], esi
    c.esi = R32(c.edx);  // 00208D62 mov esi, [edx]
    W32(c.esp + 0x80u, c.esi);  // 00208D64 mov [esp+0x80], esi
    c.esi = R32(c.edx + 0x4u);  // 00208D6B mov esi, [edx+0x04]
    W32(c.esp + 0x84u, c.esi);  // 00208D6E mov [esp+0x84], esi
    c.esi = R32(c.edx + 0x8u);  // 00208D75 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00208D78 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 00208D7B add eax, 0x20
    W32(c.esp + 0x8Cu, c.edx);  // 00208D7E mov [esp+0x8C], edx
    c.edx = R32(c.eax);  // 00208D85 mov edx, [eax]
    c.xmm[1] = c.xmm[0];  // 00208D87 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00208D8A shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00208D8E movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00208D91 movaps xmm1, [esp+0x90]
    MulPS(c.xmm[1], c.xmm[2]);  // 00208D99 mulps xmm1, xmm2
    W32(c.esp + 0x60u, c.edx);  // 00208D9C mov [esp+0x60], edx
    c.edx = R32(c.eax + 0x4u);  // 00208DA0 mov edx, [eax+0x04]
    c.xmm[2] = c.xmm[0];  // 00208DA3 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00208DA6 shufps xmm2, xmm0, 0x55
    W32(c.esp + 0x64u, c.edx);  // 00208DAA mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 00208DAE mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00208DB1 mov eax, [eax+0x0C]
    W32(c.esp + 0x88u, c.esi);  // 00208DB4 mov [esp+0x88], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00208DBB movaps xmm3, [esp+0x80]
    c.esi = R32(c.esp + 0x3Cu);  // 00208DC3 mov esi, [esp+0x3C]
    MulPS(c.xmm[3], c.xmm[2]);  // 00208DC7 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00208DCA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00208DCD shufps xmm2, xmm0, 0xAA
    AddPS(c.xmm[1], c.xmm[3]);  // 00208DD1 addps xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x150u));  // 00208DD4 movss xmm3, dword ptr [ecx+0x150]
    W32(c.esp + 0x68u, c.edx);  // 00208DDC mov [esp+0x68], edx
    W32(c.esp + 0x6Cu, c.eax);  // 00208DE0 mov [esp+0x6C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00208DE4 movaps xmm0, [esp+0x60]
    MulPS(c.xmm[0], c.xmm[2]);  // 00208DE9 mulps xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x148u));  // 00208DEC movss xmm2, dword ptr [esp+0x148]
    AddPS(c.xmm[1], c.xmm[0]);  // 00208DF5 addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x140u));  // 00208DF8 movss xmm0, dword ptr [esp+0x140]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00208E01 movaps [esp+0x100], xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x108u);  // 00208E09 subss xmm2, [esp+0x108]
    LoadSS(c, 1, R32(c.esp + 0x144u));  // 00208E12 movss xmm1, dword ptr [esp+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x104u);  // 00208E1B subss xmm1, [esp+0x104]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x100u);  // 00208E24 subss xmm0, [esp+0x100]
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 00208E2D movss [esp+0x98], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x148u);  // 00208E36 subss xmm2, [esi+0x148]
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00208E3E movss [esp+0x68], xmm2
    x87_push(c, double(F(c.esp + 0x68u)));  // 00208E44 fld [esp+0x68]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208E48 fmul [esp+0x68]
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00208E4C movss [esp+0x94], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x144u);  // 00208E55 subss xmm1, [esi+0x144]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00208E5D movss [esp+0x64], xmm1
    x87_push(c, double(F(c.esp + 0x64u)));  // 00208E63 fld [esp+0x64]
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208E67 fmul [esp+0x64]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00208E6B movss [esp+0x90], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 00208E74 subss xmm0, [esi+0x140]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00208E7C movss [esp+0x60], xmm0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00208E82 faddp st1, st0
    W32(c.esp + 0x80u, c.xmm[3].u[0]);  // 00208E84 movss [esp+0x80], xmm3
    x87_push(c, double(F(c.esp + 0x60u)));  // 00208E8D fld [esp+0x60]
    LoadSS(c, 3, R32(c.ecx + 0x154u));  // 00208E91 movss xmm3, dword ptr [ecx+0x154]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208E99 fmul [esp+0x60]
    W32(c.esp + 0x84u, c.xmm[3].u[0]);  // 00208E9D movss [esp+0x84], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x158u));  // 00208EA6 movss xmm3, dword ptr [ecx+0x158]
    W32(c.esp + 0x88u, c.xmm[3].u[0]);  // 00208EAE movss [esp+0x88], xmm3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00208EB7 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x00208EBE);  // 00208EB9 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00208EBE fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00208EC2 fld [esp+0x0C]
    FstpF(c, c.esp + 0x3Cu);  // 00208EC6 fstp [esp+0x3C]
    x87_push(c, double(F(0x8DDAA0u)));  // 00208ECA fld [0x008DDAA0]
    { uint32_t ea = (uint32_t)(0x83ED04u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00208ED0 fmul [0x0083ED04]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00208ED6 fld [esp+0x3C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00208EDA fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00208EDC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00208EDE fstp st0
    if (da > db) {  // 00208EE0 jbe 0x00208F0F
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 00208EE2 movss xmm0, dword ptr [esp+0x90]
        W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 00208EEB movss [esi+0x140], xmm0
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 00208EF3 movss xmm0, dword ptr [esp+0x94]
        W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 00208EFC movss [esi+0x144], xmm0
        LoadSS(c, 0, R32(c.esp + 0x98u));  // 00208F04 movss xmm0, dword ptr [esp+0x98]
        goto loc_00208F6E;  // 00208F0D jmp 0x00208F6E
    }
    LoadSS(c, 0, R32(0x83ED04u));  // 00208F0F movss xmm0, dword ptr [0x0083ED04]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x3Cu);  // 00208F17 divss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x8DDAA0u));  // 00208F1D mulss xmm0, [0x008DDAA0]
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 00208F25 movss xmm1, dword ptr [esp+0x60]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 00208F2B movss xmm2, dword ptr [esp+0x64]
    LoadSS(c, 3, R32(c.esp + 0x68u));  // 00208F31 movss xmm3, dword ptr [esp+0x68]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00208F37 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x140u));  // 00208F3B addss xmm1, [esi+0x140]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00208F43 mulss xmm2, xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 00208F47 movss [esi+0x140], xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x144u));  // 00208F4F addss xmm2, [esi+0x144]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00208F57 mulss xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 00208F5B movaps xmm0, xmm3
    W32(c.esi + 0x144u, c.xmm[2].u[0]);  // 00208F5E movss [esi+0x144], xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x148u));  // 00208F66 addss xmm0, [esi+0x148]
loc_00208F6E:
    LoadSS(c, 2, R32(0x83EBCCu));  // 00208F6E movss xmm2, dword ptr [0x0083EBCC]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 00208F76 movss [esi+0x148], xmm0
    LoadSS(c, 1, R32(0x8DDAA0u));  // 00208F7E movss xmm1, dword ptr [0x008DDAA0]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 00208F86 movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x154u);  // 00208F8F subss xmm0, [esi+0x154]
    c.xmm[3] = c.xmm[1];  // 00208F97 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00208F9A mulss xmm3, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00208FDB;  // 00208FA1 jbe 0x00208FDB
    c.xmm[3] = X86Xmm{};  // 00208FA3 xorps xmm3, xmm3
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 00208FA9 jbe 0x00208FB2
        c.eax = 0x1u;  // 00208FAB mov eax, 0x01
        goto loc_00208FBE;  // 00208FB0 jmp 0x00208FBE
    }
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 00208FB5 jbe 0x00208FBC
        c.eax = c.eax | 0xFFFFFFFFu;  // 00208FB7 or eax, 0xFFFFFFFF
        goto loc_00208FBE;  // 00208FBA jmp 0x00208FBE
    }
    c.eax = 0u;  // 00208FBC xor eax, eax
loc_00208FBE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00208FBE cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00208FC2 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00208FC6 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x154u));  // 00208FCA addss xmm0, [esi+0x154]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00208FD2 movss [esp+0x84], xmm0
loc_00208FDB:
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 00208FDB movss xmm0, dword ptr [esp+0x80]
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 00208FE4 movss [esi+0x150], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 00208FEC movss xmm0, dword ptr [esp+0x84]
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 00208FF5 movss [esi+0x154], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 00208FFD movss xmm0, dword ptr [esp+0x88]
    Push(c, 0x0u);  // 00209006 push 0x00
    Push(c, c.esi);  // 00209008 push esi
    W32(c.esi + 0x158u, c.xmm[0].u[0]);  // 00209009 movss [esi+0x158], xmm0
    CallAt(c, 0x002E3F10, 0x00209016);  // 00209011 call 0x002E3F10
    c.eax = R32(c.ebp + 0x8u);  // 00209016 mov eax, [ebp+0x08]
    c.xmm[0] = X86Xmm{};  // 00209019 xorps xmm0, xmm0
    W32(c.eax + 0x2A8u, c.xmm[0].u[0]);  // 0020901C movss [eax+0x2A8], xmm0
    W32(c.eax + 0x2A4u, c.xmm[0].u[0]);  // 00209024 movss [eax+0x2A4], xmm0
    W32(c.eax + 0x2A0u, c.xmm[0].u[0]);  // 0020902C movss [eax+0x2A0], xmm0
    W32(c.eax + 0x2CCu, c.xmm[0].u[0]);  // 00209034 movss [eax+0x2CC], xmm0
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);  // 0020903C movss [eax+0x2C8], xmm0
    W32(c.eax + 0x2C4u, c.xmm[0].u[0]);  // 00209044 movss [eax+0x2C4], xmm0
    c.eax = R32(c.eax);  // 0020904C mov eax, [eax]
    c.esi = c.eax + 0x140u;  // 0020904E lea esi, [eax+0x140]
    Push(c, c.eax);  // 00209054 push eax
    CallAt(c, 0x00207780, 0x0020905A);  // 00209055 call 0x00207780
    c.esp = c.esp + 0xCu;  // 0020905A add esp, 0x0C
    c.edi = Pop(c);  // 0020905D pop edi
    c.esi = Pop(c);  // 0020905E pop esi
    c.eax = 0u;  // 0020905F xor eax, eax
    c.ebx = Pop(c);  // 00209061 pop ebx
    c.esp = c.ebp;  // 00209062 mov esp, ebp
    c.ebp = Pop(c);  // 00209064 pop ebp
    return Ret(c, 0x4);  // 00209065 ret 0x04
}

// ActorMove_SlideMove (0020AE40): (whether gravity acts) an actor's slide move over the frame: capsule traces along his velocity, up to 5 clip planes gathered, the velocity clipped against them and along the crease of two, stopped in a corner
void ActorMove_SlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020AE40 push ebp
    c.ebp = c.esp;  // 0020AE41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020AE43 and esp, 0xFFFFFFF0
    c.eax = 0x1A34u;  // 0020AE46 mov eax, 0x1A34
    CallAt(c, 0x001F0FB0, 0x0020AE50);  // 0020AE4B call 0x001F0FB0
    c.ecx = R32(c.ebp + 0x8u);  // 0020AE50 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 0020AE53 push ebx
    c.ebx = R32(0x95F450u);  // 0020AE54 mov ebx, [0x0095F450]
    c.eax = 0u;  // 0020AE5A xor eax, eax
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 0020AE5E push esi
    Push(c, c.edi);  // 0020AE5F push edi
    W32(c.esp + 0x140u, c.eax);  // 0020AE60 mov [esp+0x140], eax
    if (ua == ub) goto loc_0020AFE3;  // 0020AE67 jz 0x0020AFE3
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 0020AE6D movss xmm0, dword ptr [ebx+0x10]
    LoadSS(c, 1, R32(c.ebx + 0x4Cu));  // 0020AE72 movss xmm1, dword ptr [ebx+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x98A4E0u);  // 0020AE77 mulss xmm1, [0x0098A4E0]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020AE7F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020AE85 movss xmm0, dword ptr [ebx+0x14]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0020AE8A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 0020AE90 movss xmm0, dword ptr [ebx+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0020AE95 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebx + 0x18u));  // 0020AE99 movss xmm1, dword ptr [ebx+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0020AE9E addss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 0020AEA2 mulss xmm1, [0x0083EB24]
    W32(c.ebx + 0x18u, c.xmm[1].u[0]);  // 0020AEAA movss [ebx+0x18], xmm1
    ua = R32(0x98A4E8u); ub = c.eax;
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020AEB5 movss [esp+0x48], xmm0
    if (ua == ub) goto loc_0020AFE3;  // 0020AEBB jz 0x0020AFE3
    LoadSS(c, 3, R32(0x98A508u));  // 0020AEC1 movss xmm3, dword ptr [0x0098A508]
    if (!(c.xmm[3].f[0] >= F(0x83ED28u))) goto loc_0020AF56;  // 0020AED0 jb 0x0020AF56
    LoadSS(c, 1, R32(c.ebx + 0x10u));  // 0020AED6 movss xmm1, dword ptr [ebx+0x10]
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020AEDB movss xmm0, dword ptr [ebx+0x14]
    LoadSS(c, 2, R32(c.ebx + 0x18u));  // 0020AEE0 movss xmm2, dword ptr [ebx+0x18]
    c.xmm[4] = c.xmm[1];  // 0020AEE5 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0020AEE8 mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 0020AEEC movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020AEEF mulss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0020AEF3 movaps xmm0, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 0020AEF6 addss xmm4, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0020AEFA mulss xmm0, xmm2
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_0020AF56;  // 0020AF01 jb 0x0020AF56
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 0020AF03 movss xmm0, dword ptr [ebx+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A500u);  // 0020AF08 mulss xmm0, [0x0098A500]
    c.xmm[1] = X86Xmm{};  // 0020AF10 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0020AF13 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020AF17 movss xmm0, dword ptr [ebx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A504u);  // 0020AF1C mulss xmm0, [0x0098A504]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0020AF24 subss xmm1, xmm0
    W32(c.ebx + 0x18u, c.xmm[1].u[0]);  // 0020AF28 movss [ebx+0x18], xmm1
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 0020AF2D movss xmm0, dword ptr [ebx+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);  // 0020AF32 mulss xmm0, [0x0098A508]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0020AF3A movss [ebx+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020AF3F movss xmm0, dword ptr [ebx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);  // 0020AF44 mulss xmm0, [0x0098A508]
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 0020AF4C movss [ebx+0x14], xmm0
    goto loc_0020AFE3;  // 0020AF51 jmp 0x0020AFE3
loc_0020AF56:
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 0020AF56 movss xmm0, dword ptr [ebx+0x18]
    LoadSS(c, 2, R32(c.ebx + 0x10u));  // 0020AF5B movss xmm2, dword ptr [ebx+0x10]
    LoadSS(c, 1, R32(0x98A500u));  // 0020AF60 movss xmm1, dword ptr [0x0098A500]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0020AF68 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0020AF6C mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0020AF70 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.ebx + 0x14u));  // 0020AF74 movss xmm2, dword ptr [ebx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x98A504u);  // 0020AF79 mulss xmm2, [0x0098A504]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0020AF81 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 0020AF85 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0020AF8B jbe 0x0020AF97
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1BCu);  // 0020AF8D mulss xmm0, [0x0083F1BC]
        goto loc_0020AF9F;  // 0020AF95 jmp 0x0020AF9F
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1B8u);  // 0020AF97 mulss xmm0, [0x0083F1B8]
loc_0020AF9F:
    c.xmm[2] = c.xmm[0];  // 0020AF9F movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0020AFA2 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.ebx + 0x10u));  // 0020AFA6 movss xmm1, dword ptr [ebx+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0020AFAB subss xmm1, xmm2
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 0020AFAF movss [ebx+0x10], xmm1
    LoadSS(c, 2, R32(c.ebx + 0x14u));  // 0020AFB4 movss xmm2, dword ptr [ebx+0x14]
    c.xmm[1] = c.xmm[0];  // 0020AFB9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x98A504u);  // 0020AFBC mulss xmm1, [0x0098A504]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0020AFC4 subss xmm2, xmm1
    W32(c.ebx + 0x14u, c.xmm[2].u[0]);  // 0020AFC8 movss [ebx+0x14], xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);  // 0020AFCD mulss xmm0, [0x0098A508]
    LoadSS(c, 1, R32(c.ebx + 0x18u));  // 0020AFD5 movss xmm1, dword ptr [ebx+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0020AFDA subss xmm1, xmm0
    W32(c.ebx + 0x18u, c.xmm[1].u[0]);  // 0020AFDE movss [ebx+0x18], xmm1
loc_0020AFE3:
    ua = R32(0x98A4E8u); ub = c.eax;
    LoadSS(c, 0, R32(0x98A4E0u));  // 0020AFE9 movss xmm0, dword ptr [0x0098A4E0]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020AFF1 movss [esp+0x3C], xmm0
    if (ua != ub) {  // 0020AFF7 jz 0x0020B033
        LoadSS(c, 0, R32(0x98A500u));  // 0020AFF9 movss xmm0, dword ptr [0x0098A500]
        W32(c.esp + 0x1B0u, c.xmm[0].u[0]);  // 0020B001 movss [esp+0x1B0], xmm0
        LoadSS(c, 0, R32(0x98A504u));  // 0020B00A movss xmm0, dword ptr [0x0098A504]
        W32(c.esp + 0x1B4u, c.xmm[0].u[0]);  // 0020B012 movss [esp+0x1B4], xmm0
        LoadSS(c, 0, R32(0x98A508u));  // 0020B01B movss xmm0, dword ptr [0x0098A508]
        c.edi = 0x1u;  // 0020B023 mov edi, 0x01
        W32(c.esp + 0x1B8u, c.xmm[0].u[0]);  // 0020B028 movss [esp+0x1B8], xmm0
        goto loc_0020B039;  // 0020B031 jmp 0x0020B039
    }
    W32(c.esp + 0x18u, c.eax);  // 0020B033 mov [esp+0x18], eax
    c.edi = c.eax;  // 0020B037 mov edi, eax
loc_0020B039:
    c.eax = c.edi;  // 0020B039 mov eax, edi
    c.eax = c.eax << 4u;  // 0020B03B shl eax, 0x04
    c.esi = c.esp + c.eax * 1 + 0x1B0u;  // 0020B03E lea esi, [esp+eax*1+0x1B0]
    c.eax = c.ebx + 0x10u;  // 0020B045 lea eax, [ebx+0x10]
    CallAt(c, 0x002A3240, 0x0020B04D);  // 0020B048 call 0x002A3240
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020B04D fstp st0
    c.ecx = R32(c.ebx + 0x44u);  // 0020B04F mov ecx, [ebx+0x44]
    c.eax = c.ecx;  // 0020B052 mov eax, ecx
    c.edi = c.edi + 1u;  // 0020B054 inc edi
    c.edx = 0u;  // 0020B055 xor edx, edx
    c.eax = c.eax & 0xFFFu;  // 0020B057 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x18u, c.edi);  // 0020B061 mov [esp+0x18], edi
    W32(c.esp + 0x38u, c.edx);  // 0020B065 mov [esp+0x38], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020B098;  // 0020B069 jnl 0x0020B098
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0020B06B mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0020B072 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0020B098;  // 0020B077 jnz 0x0020B098
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0020B079 mov esi, [eax*8+0x97A968]
    c.edi = c.edi << 4u;  // 0020B080 shl edi, 0x04
    c.ecx = c.esp + c.edi * 1 + 0x1B4u;  // 0020B083 lea ecx, [esp+edi*1+0x1B4]
    W32(c.esp + 0x38u, c.esi);  // 0020B08A mov [esp+0x38], esi
    W32(c.esp + 0x34u, c.edx);  // 0020B08E mov [esp+0x34], edx
    W32(c.esp + 0x68u, c.ecx);  // 0020B092 mov [esp+0x68], ecx
    goto loc_0020B0C0;  // 0020B096 jmp 0x0020B0C0
loc_0020B098:
    c.esi = R32(c.esp + 0x38u);  // 0020B098 mov esi, [esp+0x38]
    c.edi = c.edi << 4u;  // 0020B09C shl edi, 0x04
    c.ecx = c.esp + c.edi * 1 + 0x1B4u;  // 0020B09F lea ecx, [esp+edi*1+0x1B4]
    W32(c.esp + 0x34u, c.edx);  // 0020B0A6 mov [esp+0x34], edx
    W32(c.esp + 0x68u, c.ecx);  // 0020B0AA mov [esp+0x68], ecx
    goto loc_0020B0C0;  // 0020B0AE jmp 0x0020B0C0
loc_0020B0B0:
    c.esi = R32(c.esp + 0x38u);  // 0020B0B0 mov esi, [esp+0x38]
    goto loc_0020B0C0;  // 0020B0B4 jmp 0x0020B0C0
loc_0020B0C0:
    ua = c.esi;
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0020B0C2 movss xmm0, dword ptr [esp+0x3C]
    LoadSS(c, 1, R32(c.ebx + 0x10u));  // 0020B0C8 movss xmm1, dword ptr [ebx+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B0CD mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx);  // 0020B0D1 addss xmm1, [ebx]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0020B0D5 movss [esp+0x90], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x14u));  // 0020B0DE movss xmm1, dword ptr [ebx+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B0E3 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x4u);  // 0020B0E7 addss xmm1, [ebx+0x04]
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 0020B0EC movss [esp+0x94], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x18u));  // 0020B0F5 movss xmm1, dword ptr [ebx+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B0FA mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x8u);  // 0020B0FE addss xmm1, [ebx+0x08]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 0020B103 movss [esp+0x98], xmm1
    if (ua == 0) goto loc_0020B39E;  // 0020B10C jz 0x0020B39E
    c.eax = R32(c.esi + 0x450u);  // 0020B112 mov eax, [esi+0x450]
    if (c.eax == 0) goto loc_0020B39E;  // 0020B11A jz 0x0020B39E
    c.eax = R32(c.esi + 0x454u);  // 0020B120 mov eax, [esi+0x454]
    if (c.eax == 0) goto loc_0020B39E;  // 0020B128 jz 0x0020B39E
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020B12E movaps xmm0, [ebx]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020B131 movaps xmm2, [esp+0x90]
    c.eax = c.ebx + 0x70u;  // 0020B139 lea eax, [ebx+0x70]
    c.edx = c.eax;  // 0020B13C mov edx, eax
    c.ecx = R32(c.edx);  // 0020B13E mov ecx, [edx]
    W32(c.esp + 0xE0u, c.ecx);  // 0020B140 mov [esp+0xE0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0020B147 mov ecx, [edx+0x04]
    W32(c.esp + 0xE4u, c.ecx);  // 0020B14A mov [esp+0xE4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0020B151 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0020B154 mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0020B157 movaps xmm1, xmm0
    W32(c.esp + 0xE8u, c.ecx);  // 0020B15A mov [esp+0xE8], ecx
    c.ecx = R32(c.ebx + 0x60u);  // 0020B161 mov ecx, [ebx+0x60]
    W32(c.esp + 0xECu, c.edx);  // 0020B164 mov [esp+0xEC], edx
    c.edx = R32(c.ebx + 0x64u);  // 0020B16B mov edx, [ebx+0x64]
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020B16E movaps xmm3, [esp+0xE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 0020B176 maxps xmm0, xmm2
    W32(c.esp + 0xF0u, c.ecx);  // 0020B179 mov [esp+0xF0], ecx
    c.ecx = R32(c.ebx + 0x68u);  // 0020B180 mov ecx, [ebx+0x68]
    W32(c.esp + 0xF4u, c.edx);  // 0020B183 mov [esp+0xF4], edx
    c.edx = R32(c.ebx + 0x6Cu);  // 0020B18A mov edx, [ebx+0x6C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 0020B18D minps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0020B190 movaps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0020B193 movss xmm0, dword ptr [0x0083EB24]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0020B19B shufps xmm0, xmm0, 0x00
    W32(c.esp + 0xF8u, c.ecx);  // 0020B19F mov [esp+0xF8], ecx
    W32(c.esp + 0xFCu, c.edx);  // 0020B1A6 mov [esp+0xFC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0020B1AD movaps xmm4, [esp+0xF0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 0020B1B5 addps xmm4, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0020B1B8 mulps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020B1BB movaps xmm0, [eax]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020B1BE subps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020B1C1 movaps [esp+0x150], xmm0
    LoadSS(c, 0, R32(c.esp + 0x150u));  // 0020B1C9 movss xmm0, dword ptr [esp+0x150]
    LoadSS(c, 3, R32(c.esp + 0x158u));  // 0020B1D2 movss xmm3, dword ptr [esp+0x158]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 0020B1DE jbe 0x0020B1E3
        c.xmm[0] = c.xmm[3];  // 0020B1E0 movaps xmm0, xmm3
    }
    c.xmm[3] = X86Xmm{};  // 0020B1E3 xorps xmm3, xmm3
    W32(c.esp + 0xB8u, c.xmm[3].u[0]);  // 0020B1E6 movss [esp+0xB8], xmm3
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0020B1EF movss [esp+0xBC], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0020B1F8 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0020B201 movss [esp+0xB0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020B20A movaps xmm3, [esp+0xB0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020B212 subps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 0020B215 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EBA8u);  // 0020B218 mulss xmm3, [0x0083EBA8]
    W32(c.esp + 0x108u, c.xmm[3].u[0]);  // 0020B220 movss [esp+0x108], xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020B229 movaps xmm3, [esi+0x440]
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 0020B230 movss [esp+0x10C], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 0020B239 movss [esp+0x104], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 0020B242 movss [esp+0x100], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020B24B movaps xmm0, [esp+0x100]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0020B253 addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020B256 movaps xmm0, [0x0082E3C0]
    c.eax = c.esi + 0x440u;  // 0020B25D lea eax, [esi+0x440]
    c.edi = c.esi + 0x430u;  // 0020B263 lea edi, [esi+0x430]
    c.xmm[4] = c.xmm[2];  // 0020B269 movaps xmm4, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 0020B26C subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020B26F movaps xmm3, [edi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0020B272 subps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 0020B275 maxps xmm3, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 0020B278 cmpps xmm3, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 0020B27C movmskps ecx, xmm3
    c.ecx = c.ecx & 0x7u;  // 0020B27F and ecx, 0x07
    ua = (c.ecx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020B285 movaps [esp+0x170], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020B28D movaps [esp+0x190], xmm2
    if (ua != ub) {  // 0020B295 jz 0x0020B2F8
        if ((uint32_t(R8(0x98F1B0u)) & 0x1u) == 0) {  // 0020B29E jnz 0x0020B2C2
            c.ecx = R32(0x98F1B0u);  // 0020B2A0 mov ecx, [0x0098F1B0]
            LoadSS(c, 0, R32(0x83EC30u));  // 0020B2A6 movss xmm0, dword ptr [0x0083EC30]
            c.ecx = c.ecx | 0x1u;  // 0020B2AE or ecx, 0x01
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0020B2B1 shufps xmm0, xmm0, 0x00
            W32(0x98F1B0u, c.ecx);  // 0020B2B5 mov [0x0098F1B0], ecx
            { uint32_t ea = (uint32_t)(0x98F1A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020B2BB movaps [0x0098F1A0], xmm0
        }
        c.edx = R32(c.esi + 0x454u);  // 0020B2C2 mov edx, [esi+0x454]
        c.ecx = R32(c.esi + 0x450u);  // 0020B2C8 mov ecx, [esi+0x450]
        { uint32_t ea = (uint32_t)(0x98F1A0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020B2CE subps xmm1, [0x0098F1A0]
        Push(c, c.edx);  // 0020B2D5 push edx
        { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020B2D6 movups [edi], xmm1
        { uint32_t ea = (uint32_t)(0x98F1A0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020B2D9 movaps xmm0, [0x0098F1A0]
        Push(c, c.ecx);  // 0020B2E0 push ecx
        Push(c, c.edi);  // 0020B2E1 push edi
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0020B2E2 addps xmm2, xmm0
        c.edi = c.eax;  // 0020B2E5 mov edi, eax
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020B2E7 movups [eax], xmm2
        CallAt(c, 0x002CB0F0, 0x0020B2EF);  // 0020B2EA call 0x002CB0F0
        c.ebx = R32(0x95F450u);  // 0020B2EF mov ebx, [0x0095F450]
        c.esp = c.esp + 0xCu;  // 0020B2F5 add esp, 0x0C
    }
    c.edi = R32(c.esp + 0x18u);  // 0020B2F8 mov edi, [esp+0x18]
    c.eax = 0u;  // 0020B2FC xor eax, eax
    c.edx = c.esp + 0xA30u;  // 0020B2FE lea edx, [esp+0xA30]
    W32(c.esp + 0x1A30u, c.edx);  // 0020B305 mov [esp+0x1A30], edx
    W32(c.esp + 0x1A34u, c.eax);  // 0020B30C mov [esp+0x1A34], eax
    W32(c.esp + 0xA24u, c.eax);  // 0020B313 mov [esp+0xA24], eax
    c.eax = R32(c.esi + 0x450u);  // 0020B31A mov eax, [esi+0x450]
    c.edx = c.esp + 0xA30u;  // 0020B320 lea edx, [esp+0xA30]
    Push(c, c.edx);  // 0020B327 push edx
    Push(c, c.eax);  // 0020B328 push eax
    c.ecx = c.esp + 0x228u;  // 0020B329 lea ecx, [esp+0x228]
    W32(c.esp + 0xA28u, c.ecx);  // 0020B330 mov [esp+0xA28], ecx
    c.ecx = R32(0x98A54Cu);  // 0020B337 mov ecx, [0x0098A54C]
    Push(c, c.ecx);  // 0020B33D push ecx
    c.ecx = R32(c.esi + 0x454u);  // 0020B33E mov ecx, [esi+0x454]
    c.edx = c.esp + 0x19Cu;  // 0020B344 lea edx, [esp+0x19C]
    Push(c, c.edx);  // 0020B34B push edx
    c.eax = c.esp + 0x180u;  // 0020B34C lea eax, [esp+0x180]
    Push(c, c.eax);  // 0020B353 push eax
    c.eax = c.esp + 0x234u;  // 0020B354 lea eax, [esp+0x234]
    CallAt(c, 0x002C6630, 0x0020B360);  // 0020B35B call 0x002C6630
    c.ecx = R32(0x98A54Cu);  // 0020B360 mov ecx, [0x0098A54C]
    c.edx = R32(c.ebx + 0x44u);  // 0020B366 mov edx, [ebx+0x44]
    Push(c, c.ecx);  // 0020B369 push ecx
    Push(c, c.edx);  // 0020B36A push edx
    c.eax = c.esp + 0xACu;  // 0020B36B lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0020B372 push eax
    c.ecx = c.ebx + 0x70u;  // 0020B373 lea ecx, [ebx+0x70]
    Push(c, c.ecx);  // 0020B376 push ecx
    c.edx = c.ebx + 0x60u;  // 0020B377 lea edx, [ebx+0x60]
    Push(c, c.edx);  // 0020B37A push edx
    Push(c, c.ebx);  // 0020B37B push ebx
    c.eax = c.esp + 0x13Cu;  // 0020B37C lea eax, [esp+0x13C]
    Push(c, c.eax);  // 0020B383 push eax
    c.ecx = c.esp + 0x250u;  // 0020B384 lea ecx, [esp+0x250]
    Push(c, c.ecx);  // 0020B38B push ecx
    c.edx = c.esp + 0xA64u;  // 0020B38C lea edx, [esp+0xA64]
    Push(c, c.edx);  // 0020B393 push edx
    CallAt(c, 0x002E95B0, 0x0020B399);  // 0020B394 call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 0020B399 add esp, 0x38
    goto loc_0020B3D7;  // 0020B39C jmp 0x0020B3D7
loc_0020B39E:
    c.ecx = R32(0x98A54Cu);  // 0020B39E mov ecx, [0x0098A54C]
    c.eax = R32(c.ebx + 0x44u);  // 0020B3A4 mov eax, [ebx+0x44]
    Push(c, 0x0u);  // 0020B3A7 push 0x00
    Push(c, 0x0u);  // 0020B3A9 push 0x00
    Push(c, 0x0u);  // 0020B3AB push 0x00
    Push(c, 0x0u);  // 0020B3AD push 0x00
    Push(c, 0x1u);  // 0020B3AF push 0x01
    Push(c, c.ecx);  // 0020B3B1 push ecx
    Push(c, c.eax);  // 0020B3B2 push eax
    c.edx = c.esp + 0xACu;  // 0020B3B3 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 0020B3BA push edx
    c.eax = c.ebx + 0x70u;  // 0020B3BB lea eax, [ebx+0x70]
    Push(c, c.eax);  // 0020B3BE push eax
    c.ecx = c.ebx + 0x60u;  // 0020B3BF lea ecx, [ebx+0x60]
    Push(c, c.ecx);  // 0020B3C2 push ecx
    c.edx = c.esp + 0x138u;  // 0020B3C3 lea edx, [esp+0x138]
    Push(c, c.edx);  // 0020B3CA push edx
    CallAt(c, 0x002E9AF0, 0x0020B3D0);  // 0020B3CB call 0x002E9AF0
    c.edi = R32(c.esp + 0x44u);  // 0020B3D0 mov edi, [esp+0x44]
    c.esp = c.esp + 0x2Cu;  // 0020B3D4 add esp, 0x2C
loc_0020B3D7:
    LoadSS(c, 3, R32(c.esp + 0x130u));  // 0020B3D7 movss xmm3, dword ptr [esp+0x130]
    c.xmm[6] = X86Xmm{};  // 0020B3E0 xorps xmm6, xmm6
    fa = c.xmm[3].f[0]; fb = c.xmm[6].f[0];
    c.ebx = R32(0x95F450u);  // 0020B3E6 mov ebx, [0x0095F450]
    if (!(fa > fb)) goto loc_0020B45E;  // 0020B3EC jbe 0x0020B45E
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 0020B3EE movss xmm0, dword ptr [esp+0x110]
    fa = c.xmm[3].f[0]; fb = F(0x83EB20u);
    W32(c.ebx, c.xmm[0].u[0]);  // 0020B3FE movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 0020B402 movss xmm0, dword ptr [esp+0x114]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0020B40B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 0020B40F movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 0020B414 movss xmm0, dword ptr [esp+0x118]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0020B41D movss [ebx+0x08], xmm0
    if (EvenParity(ua & ub)) goto loc_0020B46D;  // 0020B422 jp 0x0020B46D
loc_0020B424:
    c.eax = R32(c.ebp + 0x8u);  // 0020B424 mov eax, [ebp+0x08]
    if (c.eax != 0) {  // 0020B429 jz 0x0020B44C
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 0020B42B movss xmm0, dword ptr [esp+0x40]
        W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0020B431 movss [ebx+0x10], xmm0
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 0020B436 movss xmm0, dword ptr [esp+0x44]
        W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 0020B43C movss [ebx+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 0020B441 movss xmm0, dword ptr [esp+0x48]
        W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 0020B447 movss [ebx+0x18], xmm0
    }
    c.ecx = R32(c.esp + 0x34u);  // 0020B44C mov ecx, [esp+0x34]
    c.eax = 0u;  // 0020B450 xor eax, eax
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 0020B454 setnz al
    c.edi = Pop(c);  // 0020B457 pop edi
    c.esi = Pop(c);  // 0020B458 pop esi
    c.ebx = Pop(c);  // 0020B459 pop ebx
    c.esp = c.ebp;  // 0020B45A mov esp, ebp
    c.ebp = Pop(c);  // 0020B45C pop ebp
    return Ret(c);  // 0020B45D ret
loc_0020B45E:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14Du)));  // 0020B45E mov al, byte ptr [esp+0x14D]
    if ((c.eax & 0xFF) != 0) goto loc_0020BDE5;  // 0020B467 jnz 0x0020BDE5
loc_0020B46D:
    LoadSS(c, 2, R32(c.esp + 0x128u));  // 0020B46D movss xmm2, dword ptr [esp+0x128]
    LoadSS(c, 5, R32(0x83ED28u));  // 0020B476 movss xmm5, dword ptr [0x0083ED28]
    fa = c.xmm[5].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 0020B481 movss xmm0, dword ptr [esp+0x124]
    LoadSS(c, 1, R32(c.esp + 0x120u));  // 0020B48A movss xmm1, dword ptr [esp+0x120]
    c.ecx = R32(c.esp + 0x140u);  // 0020B493 mov ecx, [esp+0x140]
    W8(c.ebx + 0x121u, uint8_t(0x1u));  // 0020B49A mov byte ptr [ebx+0x121], 0x01
    if (!(fa > fb)) goto loc_0020B4ED;  // 0020B4A1 jbe 0x0020B4ED
    c.eax = R32(c.ebx + 0x10Cu);  // 0020B4A3 mov eax, [ebx+0x10C]
    if (c.eax != 0) goto loc_0020B4ED;  // 0020B4AB jnz 0x0020B4ED
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[6].f[0]));  // 0020B4B0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020B4B4 jp 0x0020B4BF
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[6].f[0]));  // 0020B4B9 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020B4ED;  // 0020B4BD jnp 0x0020B4ED
    }
    c.eax = R32(c.ebx);  // 0020B4BF mov eax, [ebx]
    W32(c.ebx + 0x10Cu, c.ecx);  // 0020B4C1 mov [ebx+0x10C], ecx
    W32(c.ebx + 0x110u, c.eax);  // 0020B4C7 mov [ebx+0x110], eax
    c.edx = R32(c.ebx + 0x4u);  // 0020B4CD mov edx, [ebx+0x04]
    W32(c.ebx + 0x114u, c.edx);  // 0020B4D0 mov [ebx+0x114], edx
    W32(c.ebx + 0x118u, c.xmm[1].u[0]);  // 0020B4D6 movss [ebx+0x118], xmm1
    W32(c.ebx + 0x11Cu, c.xmm[0].u[0]);  // 0020B4DE movss [ebx+0x11C], xmm0
    W8(c.ebx + 0x120u, uint8_t(0x0u));  // 0020B4E6 mov byte ptr [ebx+0x120], 0x00
loc_0020B4ED:
    Push(c, c.ecx);  // 0020B4ED push ecx
    CallAt(c, 0x001FE370, 0x0020B4F3);  // 0020B4EE call 0x001FE370
    LoadSS(c, 4, R32(c.esp + 0x40u));  // 0020B4F3 movss xmm4, dword ptr [esp+0x40]
    c.esp = c.esp + 0x4u;  // 0020B4F9 add esp, 0x04
    ua = c.edi; ub = 0x5u;
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 0020B4FF mulss xmm3, xmm4
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0020B503 subss xmm4, xmm3
    W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 0020B507 movss [esp+0x3C], xmm4
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020BE48;  // 0020B50D jnl 0x0020BE48
    c.eax = 0u;  // 0020B513 xor eax, eax
    if (int32_t(c.edi) <= 0) goto loc_0020B58A;  // 0020B517 jle 0x0020B58A
    c.ecx = c.esp + 0x1B8u;  // 0020B519 lea ecx, [esp+0x1B8]
loc_0020B520:
    x87_push(c, double(F(c.esp + 0x124u)));  // 0020B520 fld [esp+0x124]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B527 fmul [ecx-0x04]
    x87_push(c, double(F(c.esp + 0x120u)));  // 0020B52A fld [esp+0x120]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B531 fmul [ecx-0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020B534 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x128u)));  // 0020B536 fld [esp+0x128]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B53D fmul [ecx]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020B53F faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83F1C8u); x87_push(c, kernel::G<double>(ea)); }  // 0020B541 fld [0x0083F1C8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0020B547 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020B549 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020B54B fstp st0
    if (!(da > db)) {  // 0020B54D jnbe 0x0020B559
        c.eax = c.eax + 1u;  // 0020B54F inc eax
        c.ecx = c.ecx + 0x10u;  // 0020B550 add ecx, 0x10
        if (int32_t(c.eax) < int32_t(c.edi)) goto loc_0020B520;  // 0020B555 jl 0x0020B520
        goto loc_0020B58A;  // 0020B557 jmp 0x0020B58A
    }
    ua = c.eax; ub = c.edi;
    c.xmm[3] = c.xmm[1];  // 0020B55B movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.ebx + 0x10u);  // 0020B55E addss xmm3, [ebx+0x10]
    W32(c.ebx + 0x10u, c.xmm[3].u[0]);  // 0020B563 movss [ebx+0x10], xmm3
    LoadSS(c, 3, R32(c.ebx + 0x14u));  // 0020B568 movss xmm3, dword ptr [ebx+0x14]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 0020B56D addss xmm3, xmm0
    W32(c.ebx + 0x14u, c.xmm[3].u[0]);  // 0020B571 movss [ebx+0x14], xmm3
    LoadSS(c, 3, R32(c.ebx + 0x18u));  // 0020B576 movss xmm3, dword ptr [ebx+0x18]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 0020B57B addss xmm3, xmm2
    W32(c.ebx + 0x18u, c.xmm[3].u[0]);  // 0020B57F movss [ebx+0x18], xmm3
    if (int32_t(ua) < int32_t(ub)) goto loc_0020BDC3;  // 0020B584 jl 0x0020BDC3
loc_0020B58A:
    c.eax = R32(c.esp + 0x68u);  // 0020B58A mov eax, [esp+0x68]
    W32(c.eax - 0x4u, c.xmm[1].u[0]);  // 0020B58E movss [eax-0x04], xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 0020B593 movss [eax], xmm0
    c.edi = c.edi + 1u;  // 0020B597 inc edi
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 0020B598 movss [eax+0x04], xmm2
    c.eax = c.eax + 0x10u;  // 0020B59D add eax, 0x10
    c.esi = 0u;  // 0020B5A0 xor esi, esi
    ua = c.edi;
    W32(c.esp + 0x18u, c.edi);  // 0020B5A4 mov [esp+0x18], edi
    W32(c.esp + 0x68u, c.eax);  // 0020B5A8 mov [esp+0x68], eax
    W32(c.esp + 0x30u, c.esi);  // 0020B5AC mov [esp+0x30], esi
    if (int32_t(ua) <= 0) goto loc_0020BDC3;  // 0020B5B0 jle 0x0020BDC3
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0020B5B6 movaps xmm1, [ebx+0x10]
    c.eax = c.esp + 0x1B0u;  // 0020B5BA lea eax, [esp+0x1B0]
loc_0020B5C1:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020B5C1 movaps xmm2, [eax]
    { uint32_t ea = (uint32_t)(0x83F1B0u); x87_push(c, kernel::G<double>(ea)); }  // 0020B5C4 fld [0x0083F1B0]
    c.xmm[0] = c.xmm[1];  // 0020B5CA movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020B5CD mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0020B5D0 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0020B5D3 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0020B5D6 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0020B5DA shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0020B5DE addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0020B5E2 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020B5E6 movaps [esp+0x160], xmm0
    x87_push(c, double(F(c.esp + 0x160u)));  // 0020B5EE fld [esp+0x160]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020B5F5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020B5F7 fstp st0
    if (da >= db) {  // 0020B5F9 jb 0x0020B60C
        c.esi = c.esi + 1u;  // 0020B5FB inc esi
        c.eax = c.eax + 0x10u;  // 0020B5FC add eax, 0x10
        if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0020B5C1;  // 0020B601 jl 0x0020B5C1
        W32(c.esp + 0x30u, c.esi);  // 0020B603 mov [esp+0x30], esi
        goto loc_0020BDC3;  // 0020B607 jmp 0x0020BDC3
    }
    c.xmm[0] = c.xmm[6];  // 0020B60C movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x160u);  // 0020B60F subss xmm0, [esp+0x160]
    fa = c.xmm[0].f[0]; fb = F(0x98A530u);
    W32(c.esp + 0x30u, c.esi);  // 0020B61F mov [esp+0x30], esi
    if (fa > fb) {  // 0020B623 jbe 0x0020B62D
        W32(0x98A530u, c.xmm[0].u[0]);  // 0020B625 movss [0x0098A530], xmm0
    }
    c.eax = c.esi;  // 0020B62D mov eax, esi
    c.eax = c.eax << 4u;  // 0020B62F shl eax, 0x04
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x1B8u));  // 0020B632 movss xmm0, dword ptr [esp+eax*1+0x1B8]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    c.edx = c.esp + c.eax * 1 + 0x1B0u;  // 0020B63E lea edx, [esp+eax*1+0x1B0]
    W32(c.esp + 0x6Cu, c.edx);  // 0020B645 mov [esp+0x6C], edx
    if (!(fa >= fb)) goto loc_0020B6AC;  // 0020B649 jb 0x0020B6AC
    LoadSS(c, 1, R32(c.ebx + 0x10u));  // 0020B64B movss xmm1, dword ptr [ebx+0x10]
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020B650 movss xmm0, dword ptr [ebx+0x14]
    LoadSS(c, 2, R32(c.ebx + 0x18u));  // 0020B655 movss xmm2, dword ptr [ebx+0x18]
    c.xmm[3] = c.xmm[1];  // 0020B65A movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0020B65D mulss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0020B661 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B664 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0020B668 movaps xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 0020B66B addss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0020B66F mulss xmm0, xmm2
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_0020B6AC;  // 0020B676 jb 0x0020B6AC
    LoadSS(c, 0, R32(c.edx));  // 0020B678 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x10u);  // 0020B67C mulss xmm0, [ebx+0x10]
    LoadSS(c, 3, R32(c.edx + 0x8u));  // 0020B681 movss xmm3, dword ptr [edx+0x08]
    LoadSS(c, 4, R32(c.edx + 0x8u));  // 0020B686 movss xmm4, dword ptr [edx+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ebx + 0x10u);  // 0020B68B mulss xmm3, [ebx+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.ebx + 0x14u);  // 0020B690 mulss xmm4, [ebx+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 0020B695 subss xmm6, xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 0020B699 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x14u);  // 0020B69E mulss xmm0, [ebx+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 0020B6A3 subss xmm6, xmm0
    goto loc_0020B71C;  // 0020B6A7 jmp 0x0020B71C
loc_0020B6AC:
    LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0020B6AC movss xmm0, dword ptr [ebx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);  // 0020B6B1 mulss xmm0, [edx+0x04]
    LoadSS(c, 1, R32(c.edx));  // 0020B6B6 movss xmm1, dword ptr [edx]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x10u);  // 0020B6BA mulss xmm1, [ebx+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0020B6BF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0020B6C3 movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x18u);  // 0020B6C8 mulss xmm1, [ebx+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0020B6CD addss xmm0, xmm1
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) {  // 0020B6D4 jbe 0x0020B6E0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1BCu);  // 0020B6D6 mulss xmm0, [0x0083F1BC]
        goto loc_0020B6E8;  // 0020B6DE jmp 0x0020B6E8
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1B8u);  // 0020B6E0 mulss xmm0, [0x0083F1B8]
loc_0020B6E8:
    LoadSS(c, 1, R32(c.edx));  // 0020B6E8 movss xmm1, dword ptr [edx]
    LoadSS(c, 3, R32(c.ebx + 0x10u));  // 0020B6EC movss xmm3, dword ptr [ebx+0x10]
    LoadSS(c, 4, R32(c.ebx + 0x14u));  // 0020B6F1 movss xmm4, dword ptr [ebx+0x14]
    LoadSS(c, 6, R32(c.ebx + 0x18u));  // 0020B6F6 movss xmm6, dword ptr [ebx+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B6FB mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0020B6FF subss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0020B703 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edx + 0x4u);  // 0020B706 mulss xmm1, [edx+0x04]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0020B70B subss xmm4, xmm1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0020B70F movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0020B714 mulss xmm1, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 0020B718 subss xmm6, xmm1
loc_0020B71C:
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 0020B71C movss xmm0, dword ptr [edx+0x08]
    LoadSS(c, 7, R32(c.esp + 0x48u));  // 0020B721 movss xmm7, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0020B727 movss xmm2, dword ptr [esp+0x40]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    LoadSS(c, 5, R32(c.esp + 0x44u));  // 0020B730 movss xmm5, dword ptr [esp+0x44]
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0020B736 movss [esp+0x20], xmm3
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0020B73C movss [esp+0x24], xmm4
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 0020B742 movss [esp+0x28], xmm6
    if (!(fa >= fb)) goto loc_0020B798;  // 0020B748 jb 0x0020B798
    c.xmm[0] = c.xmm[5];  // 0020B74A movaps xmm0, xmm5
    c.xmm[1] = c.xmm[2];  // 0020B74D movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0020B750 mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 0020B754 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0020B758 addss xmm0, xmm1
    c.xmm[1] = c.xmm[7];  // 0020B75C movaps xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 0020B75F mulss xmm1, xmm7
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0020B798;  // 0020B766 jb 0x0020B798
    LoadSS(c, 1, R32(c.edx));  // 0020B768 movss xmm1, dword ptr [edx]
    c.xmm[0] = X86Xmm{};  // 0020B76C xorps xmm0, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0020B76F mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0020B773 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 0020B777 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 0020B77C mulss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0020B780 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 0020B784 movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0020B789 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 0020B78D movss xmm2, dword ptr [edx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0020B792 mulss xmm2, xmm5
    goto loc_0020B7FD;  // 0020B796 jmp 0x0020B7FD
loc_0020B798:
    LoadSS(c, 1, R32(c.edx));  // 0020B798 movss xmm1, dword ptr [edx]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 0020B79C movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 0020B7A1 mulss xmm0, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0020B7A5 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0020B7A9 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 0020B7AD movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[7].f[0];  // 0020B7B2 mulss xmm0, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0020B7B6 addss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 0020B7BA xorps xmm0, xmm0
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0020B7C0 jbe 0x0020B7CC
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F1BCu);  // 0020B7C2 mulss xmm1, [0x0083F1BC]
        goto loc_0020B7D4;  // 0020B7CA jmp 0x0020B7D4
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F1B8u);  // 0020B7CC mulss xmm1, [0x0083F1B8]
loc_0020B7D4:
    c.xmm[0] = c.xmm[1];  // 0020B7D4 movaps xmm0, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edx);  // 0020B7D7 mulss xmm1, [edx]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0020B7DB subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 0020B7DF movaps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0020B7E2 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.edx + 0x4u);  // 0020B7E5 mulss xmm2, [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x8u);  // 0020B7EA mulss xmm0, [edx+0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 0020B7EF subss xmm5, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[0].f[0];  // 0020B7F3 subss xmm7, xmm0
    c.xmm[2] = c.xmm[5];  // 0020B7F7 movaps xmm2, xmm5
    c.xmm[0] = c.xmm[7];  // 0020B7FA movaps xmm0, xmm7
loc_0020B7FD:
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0020B7FD movaps xmm5, [edx]
    W32(c.esp + 0x1Cu, 0x0u);  // 0020B800 mov dword ptr [esp+0x1C], 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x200u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0020B808 movaps [esp+0x200], xmm5
    c.ecx = c.esp + 0x1B8u;  // 0020B810 lea ecx, [esp+0x1B8]
    goto loc_0020B820;  // 0020B817 jmp 0x0020B820
loc_0020B820:
    if (R32(c.esp + 0x1Cu) == c.esi) goto loc_0020BD08;  // 0020B824 jz 0x0020BD08
    x87_push(c, double(F(c.esp + 0x20u)));  // 0020B82A fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B82E fmul [ecx-0x08]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0020B831 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B835 fmul [ecx-0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020B838 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x28u)));  // 0020B83A fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020B83E fmul [ecx]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020B840 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83F1B0u); x87_push(c, kernel::G<double>(ea)); }  // 0020B842 fld [0x0083F1B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0020B848 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020B84A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020B84C fstp st0
    if (da >= db) goto loc_0020BD08;  // 0020B84E jnb 0x0020BD08
    LoadSS(c, 5, R32(c.ecx));  // 0020B854 movss xmm5, dword ptr [ecx]
    if (!(c.xmm[5].f[0] >= F(0x83ED28u))) goto loc_0020B8BC;  // 0020B85F jb 0x0020B8BC
    c.xmm[5] = c.xmm[4];  // 0020B861 movaps xmm5, xmm4
    c.xmm[7] = c.xmm[3];  // 0020B864 movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 0020B867 mulss xmm7, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0020B86B mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B86F addss xmm5, xmm7
    c.xmm[7] = c.xmm[6];  // 0020B873 movaps xmm7, xmm6
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 0020B876 mulss xmm7, xmm6
    if (!(c.xmm[5].f[0] >= c.xmm[7].f[0])) goto loc_0020B8BC;  // 0020B87D jb 0x0020B8BC
    LoadSS(c, 7, R32(c.ecx - 0x8u));  // 0020B87F movss xmm7, dword ptr [ecx-0x08]
    c.xmm[6] = X86Xmm{};  // 0020B884 xorps xmm6, xmm6
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 0020B887 mulss xmm7, xmm3
    c.xmm[5] = c.xmm[6];  // 0020B88B movaps xmm5, xmm6
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 0020B88E subss xmm5, xmm7
    c.xmm[7] = c.xmm[4];  // 0020B892 movaps xmm7, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.ecx - 0x4u);  // 0020B895 mulss xmm7, [ecx-0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 0020B89A subss xmm5, xmm7
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0020B89E movss [esp+0x28], xmm5
    LoadSS(c, 5, R32(c.ecx));  // 0020B8A4 movss xmm5, dword ptr [ecx]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0020B8A8 mulss xmm5, xmm3
    c.xmm[3] = c.xmm[5];  // 0020B8AC movaps xmm3, xmm5
    LoadSS(c, 5, R32(c.ecx));  // 0020B8AF movss xmm5, dword ptr [ecx]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0020B8B3 mulss xmm5, xmm4
    c.xmm[4] = c.xmm[5];  // 0020B8B7 movaps xmm4, xmm5
    goto loc_0020B924;  // 0020B8BA jmp 0x0020B924
loc_0020B8BC:
    LoadSS(c, 5, R32(c.ecx - 0x8u));  // 0020B8BC movss xmm5, dword ptr [ecx-0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 0020B8C1 mulss xmm5, xmm3
    c.xmm[7] = c.xmm[4];  // 0020B8C5 movaps xmm7, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.ecx - 0x4u);  // 0020B8C8 mulss xmm7, [ecx-0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B8CD addss xmm5, xmm7
    LoadSS(c, 7, R32(c.ecx));  // 0020B8D1 movss xmm7, dword ptr [ecx]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[6].f[0];  // 0020B8D5 mulss xmm7, xmm6
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B8D9 addss xmm5, xmm7
    c.xmm[7] = X86Xmm{};  // 0020B8DD xorps xmm7, xmm7
    if (c.xmm[7].f[0] > c.xmm[5].f[0]) {  // 0020B8E3 jbe 0x0020B8EF
        c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x83F1BCu);  // 0020B8E5 mulss xmm5, [0x0083F1BC]
        goto loc_0020B8F7;  // 0020B8ED jmp 0x0020B8F7
    }
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x83F1B8u);  // 0020B8EF mulss xmm5, [0x0083F1B8]
loc_0020B8F7:
    c.xmm[7] = c.xmm[5];  // 0020B8F7 movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.ecx - 0x8u);  // 0020B8FA mulss xmm7, [ecx-0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0020B8FF subss xmm3, xmm7
    c.xmm[7] = c.xmm[5];  // 0020B903 movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.ecx - 0x4u);  // 0020B906 mulss xmm7, [ecx-0x04]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0020B90B subss xmm4, xmm7
    LoadSS(c, 7, R32(c.ecx));  // 0020B90F movss xmm7, dword ptr [ecx]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 0020B913 mulss xmm7, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0020B917 subss xmm6, xmm7
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 0020B91B movss [esp+0x28], xmm6
    c.xmm[6] = X86Xmm{};  // 0020B921 xorps xmm6, xmm6
loc_0020B924:
    LoadSS(c, 5, R32(c.ecx));  // 0020B924 movss xmm5, dword ptr [ecx]
    fa = c.xmm[5].f[0]; fb = F(0x83ED28u);
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0020B92F movss [esp+0x20], xmm3
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0020B935 movss [esp+0x24], xmm4
    if (!(fa >= fb)) goto loc_0020B98F;  // 0020B93B jb 0x0020B98F
    c.xmm[5] = c.xmm[2];  // 0020B93D movaps xmm5, xmm2
    c.xmm[7] = c.xmm[1];  // 0020B940 movaps xmm7, xmm1
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[1].f[0];  // 0020B943 mulss xmm7, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 0020B947 mulss xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B94B addss xmm5, xmm7
    c.xmm[7] = c.xmm[0];  // 0020B94F movaps xmm7, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 0020B952 mulss xmm7, xmm0
    if (!(c.xmm[5].f[0] >= c.xmm[7].f[0])) goto loc_0020B98F;  // 0020B959 jb 0x0020B98F
    LoadSS(c, 5, R32(c.ecx - 0x8u));  // 0020B95B movss xmm5, dword ptr [ecx-0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0020B960 mulss xmm5, xmm1
    c.xmm[0] = c.xmm[6];  // 0020B964 movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0020B967 subss xmm0, xmm5
    c.xmm[5] = c.xmm[2];  // 0020B96B movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.ecx - 0x4u);  // 0020B96E mulss xmm5, [ecx-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0020B973 subss xmm0, xmm5
    LoadSS(c, 5, R32(c.ecx));  // 0020B977 movss xmm5, dword ptr [ecx]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0020B97B mulss xmm5, xmm1
    c.xmm[1] = c.xmm[5];  // 0020B97F movaps xmm1, xmm5
    LoadSS(c, 5, R32(c.ecx));  // 0020B982 movss xmm5, dword ptr [ecx]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 0020B986 mulss xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 0020B98A movaps xmm2, xmm5
    goto loc_0020B9EB;  // 0020B98D jmp 0x0020B9EB
loc_0020B98F:
    LoadSS(c, 5, R32(c.ecx - 0x8u));  // 0020B98F movss xmm5, dword ptr [ecx-0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0020B994 mulss xmm5, xmm1
    c.xmm[7] = c.xmm[2];  // 0020B998 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.ecx - 0x4u);  // 0020B99B mulss xmm7, [ecx-0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B9A0 addss xmm5, xmm7
    LoadSS(c, 7, R32(c.ecx));  // 0020B9A4 movss xmm7, dword ptr [ecx]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];  // 0020B9A8 mulss xmm7, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020B9AC addss xmm5, xmm7
    if (c.xmm[6].f[0] > c.xmm[5].f[0]) {  // 0020B9B3 jbe 0x0020B9BF
        c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x83F1BCu);  // 0020B9B5 mulss xmm5, [0x0083F1BC]
        goto loc_0020B9C7;  // 0020B9BD jmp 0x0020B9C7
    }
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(0x83F1B8u);  // 0020B9BF mulss xmm5, [0x0083F1B8]
loc_0020B9C7:
    c.xmm[6] = c.xmm[5];  // 0020B9C7 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.ecx - 0x8u);  // 0020B9CA mulss xmm6, [ecx-0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 0020B9CF subss xmm1, xmm6
    c.xmm[6] = c.xmm[5];  // 0020B9D3 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.ecx - 0x4u);  // 0020B9D6 mulss xmm6, [ecx-0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0020B9DB subss xmm2, xmm6
    LoadSS(c, 6, R32(c.ecx));  // 0020B9DF movss xmm6, dword ptr [ecx]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[5].f[0];  // 0020B9E3 mulss xmm6, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0020B9E7 subss xmm0, xmm6
loc_0020B9EB:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0020B9EB movaps xmm5, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x200u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0020B9F0 mulps xmm5, [esp+0x200]
    c.xmm[6] = c.xmm[5];  // 0020B9F8 movaps xmm6, xmm5
    c.xmm[7] = c.xmm[5];  // 0020B9FB movaps xmm7, xmm5
    { X86Xmm a = c.xmm[6], b = c.xmm[5]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 0020B9FE shufps xmm6, xmm5, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[5]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 0020BA02 shufps xmm7, xmm5, 0x55
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0020BA06 addss xmm5, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0020BA0A addss xmm5, xmm6
    c.xmm[6] = X86Xmm{};  // 0020BA0E xorps xmm6, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0020BA11 movaps [esp+0x1A0], xmm5
    LoadSS(c, 5, R32(c.esp + 0x1A0u));  // 0020BA19 movss xmm5, dword ptr [esp+0x1A0]
    if (c.xmm[5].f[0] >= c.xmm[6].f[0]) goto loc_0020BDDA;  // 0020BA25 jnb 0x0020BDDA
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020BA2B movaps xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFF8u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020BA2E movaps xmm2, [ecx-0x08]
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0020BA32 movaps xmm5, [0x0082E680]
    c.xmm[1] = c.xmm[0];  // 0020BA39 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0020BA3C shufps xmm1, xmm0, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0020BA40 mulps xmm1, xmm2
    c.xmm[3] = c.xmm[2];  // 0020BA43 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 0020BA46 shufps xmm3, xmm2, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020BA4A mulps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020BA4D subps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 0020BA50 shufps xmm0, xmm0, 0xC9
    c.xmm[1] = c.xmm[0];  // 0020BA54 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0020BA57 mulps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 0020BA5A movaps xmm3, xmm1
    c.xmm[4] = c.xmm[1];  // 0020BA5D movaps xmm4, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0020BA60 shufps xmm3, xmm1, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0020BA64 shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 0020BA68 addss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0020BA6C addss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020BA73 movaps [esp+0x50], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020BA78 movaps [esp+0xD0], xmm1
    if (!((fa < fb || fa > fb))) {  // 0020BA80 jnz 0x0020BAB0
        c.eax = R32(c.esp + 0xD0u);  // 0020BA82 mov eax, [esp+0xD0]
        W32(c.esp + 0x70u, c.eax);  // 0020BA89 mov [esp+0x70], eax
        c.eax = R32(c.esp + 0xD4u);  // 0020BA8D mov eax, [esp+0xD4]
        W32(c.esp + 0x74u, c.eax);  // 0020BA94 mov [esp+0x74], eax
        c.eax = R32(c.esp + 0xD8u);  // 0020BA98 mov eax, [esp+0xD8]
        W32(c.esp + 0x78u, c.eax);  // 0020BA9F mov [esp+0x78], eax
        c.eax = R32(c.esp + 0xDCu);  // 0020BAA3 mov eax, [esp+0xDC]
        W32(c.esp + 0x7Cu, c.eax);  // 0020BAAA mov [esp+0x7C], eax
        goto loc_0020BAF4;  // 0020BAAE jmp 0x0020BAF4
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020BAB0 movaps [esp+0xA0], xmm1
    { float a = c.xmm[3].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0020BAB8 rsqrtss xmm3, xmm1
    W32(c.esp + 0xA0u, c.xmm[3].u[0]);  // 0020BABC movss [esp+0xA0], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020BAC5 movaps xmm3, [esp+0xA0]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0020BACD mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 0020BAD1 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0020BAD4 mulss xmm4, xmm3
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020BAD8 movaps xmm3, [0x0082E660]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 0020BADF subss xmm3, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0020BAE3 mulss xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x82E670u);  // 0020BAE7 mulss xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0020BAEF movaps [esp+0x70], xmm3
loc_0020BAF4:
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0020BAF4 movss xmm1, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[6].f[0]));  // 0020BAFD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020BB01 jnp 0x0020BB1A
        c.xmm[1].u[0] = c.xmm[1].u[0];  // 0020BB03 movss xmm1, xmm1
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0020BB07 shufps xmm1, xmm1, 0x00
        c.xmm[3] = c.xmm[1];  // 0020BB0B movaps xmm3, xmm1
        { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0020BB0E shufps xmm3, xmm1, 0x00
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 0020BB12 divps xmm0, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020BB15 movaps [esp+0x50], xmm0
    }
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0020BB1A movaps xmm1, [ebx+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020BB1E mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0020BB21 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0020BB24 shufps xmm1, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 0020BB28 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0020BB2B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0020BB2F addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0020BB33 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x210u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020BB37 movaps [esp+0x210], xmm0
    LoadSS(c, 0, R32(c.esp + 0x210u));  // 0020BB3F movss xmm0, dword ptr [esp+0x210]
    c.xmm[3] = c.xmm[0];  // 0020BB48 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x50u);  // 0020BB4B mulss xmm3, [esp+0x50]
    c.xmm[4] = c.xmm[0];  // 0020BB51 movaps xmm4, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x58u);  // 0020BB54 mulss xmm0, [esp+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x54u);  // 0020BB5A mulss xmm4, [esp+0x54]
    c.xmm[6] = c.xmm[0];  // 0020BB60 movaps xmm6, xmm0
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020BB63 movaps xmm0, [edx]
    c.xmm[1] = c.xmm[0];  // 0020BB66 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0020BB69 shufps xmm1, xmm0, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0020BB6D mulps xmm1, xmm2
    c.xmm[7] = c.xmm[2];  // 0020BB70 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[2]; c.xmm[7].u[2] = b.u[0]; c.xmm[7].u[3] = b.u[3]; }  // 0020BB73 shufps xmm7, xmm2, 0xC9
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020BB77 mulps xmm0, xmm7
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020BB7A subps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0020BB7D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0020BB80 shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[1];  // 0020BB84 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0020BB87 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0020BB8A movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 0020BB8D movaps xmm7, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0020BB90 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[0]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 0020BB94 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0020BB98 addss xmm0, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0020BB9C addss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0020BBA3 movss [esp+0x20], xmm3
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0020BBA9 movss [esp+0x24], xmm4
    W32(c.esp + 0x28u, c.xmm[6].u[0]);  // 0020BBAF movss [esp+0x28], xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020BBB5 movaps [esp+0x50], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020BBBA movaps [esp+0xC0], xmm0
    if (!((fa < fb || fa > fb))) {  // 0020BBC2 jnz 0x0020BBFE
        c.edx = R32(c.esp + 0xC0u);  // 0020BBC4 mov edx, [esp+0xC0]
        c.eax = R32(c.esp + 0xC4u);  // 0020BBCB mov eax, [esp+0xC4]
        W32(c.esp + 0x80u, c.edx);  // 0020BBD2 mov [esp+0x80], edx
        c.edx = R32(c.esp + 0xC8u);  // 0020BBD9 mov edx, [esp+0xC8]
        W32(c.esp + 0x84u, c.eax);  // 0020BBE0 mov [esp+0x84], eax
        c.eax = R32(c.esp + 0xCCu);  // 0020BBE7 mov eax, [esp+0xCC]
        W32(c.esp + 0x88u, c.edx);  // 0020BBEE mov [esp+0x88], edx
        W32(c.esp + 0x8Cu, c.eax);  // 0020BBF5 mov [esp+0x8C], eax
        goto loc_0020BC45;  // 0020BBFC jmp 0x0020BC45
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020BBFE movaps [esp+0xA0], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 0020BC06 rsqrtss xmm2, xmm0
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0020BC0A movss [esp+0xA0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020BC13 movaps xmm2, [esp+0xA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0020BC1B mulss xmm0, xmm2
    c.xmm[5] = c.xmm[0];  // 0020BC1F movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 0020BC22 mulss xmm5, xmm2
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020BC26 movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0020BC2D subss xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0020BC31 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x82E670u);  // 0020BC35 mulss xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020BC3D movaps [esp+0x80], xmm2
loc_0020BC45:
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 0020BC45 movss xmm0, dword ptr [esp+0x80]
    c.xmm[7] = X86Xmm{};  // 0020BC4E xorps xmm7, xmm7
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 0020BC54 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020BC58 jnp 0x0020BC71
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 0020BC5A movss xmm0, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0020BC5E shufps xmm0, xmm0, 0x00
        c.xmm[2] = c.xmm[0];  // 0020BC62 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0020BC65 shufps xmm2, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 0020BC69 divps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020BC6C movaps [esp+0x50], xmm1
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0020BC71 mulps xmm1, [esp+0x40]
    c.xmm[0] = c.xmm[1];  // 0020BC76 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 0020BC79 shufps xmm0, xmm1, 0xAA
    c.xmm[2] = c.xmm[1];  // 0020BC7D movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0020BC80 shufps xmm2, xmm1, 0x55
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0020BC84 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 0020BC88 movss xmm2, dword ptr [esp+0x54]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0020BC8E addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0020BC92 movss xmm0, dword ptr [esp+0x58]
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020BC98 movaps [esp+0x180], xmm1
    LoadSS(c, 5, R32(c.esp + 0x180u));  // 0020BCA0 movss xmm5, dword ptr [esp+0x180]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0020BCA9 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 0020BCAF mulss xmm1, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0020BCB3 mulss xmm2, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 0020BCB7 mulss xmm0, xmm5
    c.eax = 0u;  // 0020BCBB xor eax, eax
    c.edx = c.esp + 0x1B8u;  // 0020BCBD lea edx, [esp+0x1B8]
loc_0020BCC4:
    if (c.eax != c.esi) {  // 0020BCC6 jz 0x0020BCFC
        if (c.eax != R32(c.esp + 0x1Cu)) {  // 0020BCCC jz 0x0020BCF8
            x87_push(c, double(F(c.esp + 0x24u)));  // 0020BCCE fld [esp+0x24]
            { uint32_t ea = (uint32_t)(c.edx + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020BCD2 fmul [edx-0x04]
            x87_push(c, double(F(c.esp + 0x20u)));  // 0020BCD5 fld [esp+0x20]
            { uint32_t ea = (uint32_t)(c.edx + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020BCD9 fmul [edx-0x08]
            { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020BCDC faddp st1, st0
            x87_push(c, double(F(c.esp + 0x28u)));  // 0020BCDE fld [esp+0x28]
            { uint32_t ea = (uint32_t)(c.edx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0020BCE2 fmul [edx]
            { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0020BCE4 faddp st1, st0
            { uint32_t ea = (uint32_t)(0x83F1B0u); x87_push(c, kernel::G<double>(ea)); }  // 0020BCE6 fld [0x0083F1B0]
            { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0020BCEC fxch st1
            da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020BCEE fcomip st0, st1
            { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020BCF0 fstp st0
            if (!(da >= db)) goto loc_0020BE63;  // 0020BCF2 jb 0x0020BE63
        }
        c.esi = R32(c.esp + 0x30u);  // 0020BCF8 mov esi, [esp+0x30]
    }
    c.eax = c.eax + 1u;  // 0020BCFC inc eax
    c.edx = c.edx + 0x10u;  // 0020BCFD add edx, 0x10
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_0020BCC4;  // 0020BD02 jl 0x0020BCC4
    c.edx = R32(c.esp + 0x6Cu);  // 0020BD04 mov edx, [esp+0x6C]
loc_0020BD08:
    c.eax = R32(c.esp + 0x1Cu);  // 0020BD08 mov eax, [esp+0x1C]
    c.eax = c.eax + 1u;  // 0020BD0C inc eax
    c.ecx = c.ecx + 0x10u;  // 0020BD0D add ecx, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 0020BD12 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0020B820;  // 0020BD16 jl 0x0020B820
    c.eax = R32(c.ebx + 0x10Cu);  // 0020BD1C mov eax, [ebx+0x10C]
    if (c.eax != 0) goto loc_0020BDA2;  // 0020BD24 jnz 0x0020BDA2
    c.xmm[7] = c.xmm[4];  // 0020BD2A movaps xmm7, xmm4
    c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.ebx + 0x14u);  // 0020BD2D subss xmm7, [ebx+0x14]
    c.xmm[5] = c.xmm[3];  // 0020BD32 movaps xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.ebx + 0x10u);  // 0020BD35 subss xmm5, [ebx+0x10]
    W32(c.esp + 0x54u, c.xmm[7].u[0]);  // 0020BD3A movss [esp+0x54], xmm7
    c.xmm[7] = X86Xmm{};  // 0020BD40 xorps xmm7, xmm7
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[7].f[0]));  // 0020BD46 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 0020BD4A movss [esp+0x50], xmm5
    if (!EvenParity(ua & ub)) {  // 0020BD50 jp 0x0020BD67
        LoadSS(c, 5, R32(c.esp + 0x54u));  // 0020BD52 movss xmm5, dword ptr [esp+0x54]
        SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[7].f[0]));  // 0020BD5B lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020BDA2;  // 0020BD5F jnp 0x0020BDA2
        LoadSS(c, 5, R32(c.esp + 0x50u));  // 0020BD61 movss xmm5, dword ptr [esp+0x50]
    }
    c.ecx = R32(c.esp + 0x140u);  // 0020BD67 mov ecx, [esp+0x140]
    W32(c.ebx + 0x10Cu, c.ecx);  // 0020BD6E mov [ebx+0x10C], ecx
    c.edx = R32(c.ebx);  // 0020BD74 mov edx, [ebx]
    W32(c.ebx + 0x110u, c.edx);  // 0020BD76 mov [ebx+0x110], edx
    c.eax = R32(c.ebx + 0x4u);  // 0020BD7C mov eax, [ebx+0x04]
    W32(c.ebx + 0x118u, c.xmm[5].u[0]);  // 0020BD7F movss [ebx+0x118], xmm5
    LoadSS(c, 5, R32(c.esp + 0x54u));  // 0020BD87 movss xmm5, dword ptr [esp+0x54]
    W32(c.ebx + 0x114u, c.eax);  // 0020BD8D mov [ebx+0x114], eax
    W32(c.ebx + 0x11Cu, c.xmm[5].u[0]);  // 0020BD93 movss [ebx+0x11C], xmm5
    W8(c.ebx + 0x120u, uint8_t(0x0u));  // 0020BD9B mov byte ptr [ebx+0x120], 0x00
loc_0020BDA2:
    W32(c.ebx + 0x10u, c.xmm[3].u[0]);  // 0020BDA2 movss [ebx+0x10], xmm3
    W32(c.ebx + 0x14u, c.xmm[4].u[0]);  // 0020BDA7 movss [ebx+0x14], xmm4
    W32(c.ebx + 0x18u, c.xmm[6].u[0]);  // 0020BDAC movss [ebx+0x18], xmm6
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0020BDB1 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0020BDB7 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0020BDBD movss [esp+0x48], xmm0
loc_0020BDC3:
    c.eax = R32(c.esp + 0x34u);  // 0020BDC3 mov eax, [esp+0x34]
    c.eax = c.eax + 1u;  // 0020BDC7 inc eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x34u, c.eax);  // 0020BDCB mov [esp+0x34], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0020B0B0;  // 0020BDCF jl 0x0020B0B0
    goto loc_0020B424;  // 0020BDD5 jmp 0x0020B424
loc_0020BDDA:
    LoadSS(c, 6, R32(c.esp + 0x28u));  // 0020BDDA movss xmm6, dword ptr [esp+0x28]
    goto loc_0020BD08;  // 0020BDE0 jmp 0x0020BD08
loc_0020BDE5:
    c.ecx = R32(c.esp + 0x34u);  // 0020BDE5 mov ecx, [esp+0x34]
    ua = c.ecx;
    c.eax = R32(0x95F450u);  // 0020BDEB mov eax, [0x0095F450]
    W32(c.eax + 0x18u, c.xmm[6].u[0]);  // 0020BDF0 movss [eax+0x18], xmm6
    if (ua != 0) goto loc_0020BE0D;  // 0020BDF5 jnz 0x0020BE0D
    SetLow8(c.ecx, uint32_t(R8(0x98A52Du)));  // 0020BDF7 mov cl, byte ptr [0x0098A52D]
    if ((c.ecx & 0xFF) == 0) goto loc_0020BE0D;  // 0020BDFF jz 0x0020BE0D
    c.eax = 0x2u;  // 0020BE01 mov eax, 0x02
    c.edi = Pop(c);  // 0020BE06 pop edi
    c.esi = Pop(c);  // 0020BE07 pop esi
    c.ebx = Pop(c);  // 0020BE08 pop ebx
    c.esp = c.ebp;  // 0020BE09 mov esp, ebp
    c.ebp = Pop(c);  // 0020BE0B pop ebp
    return Ret(c);  // 0020BE0C ret
loc_0020BE0D:
    c.ecx = R32(c.eax + 0x10Cu);  // 0020BE0D mov ecx, [eax+0x10C]
    if (c.ecx == 0) {  // 0020BE15 jnz 0x0020BE3C
        c.ecx = R32(c.esp + 0x140u);  // 0020BE17 mov ecx, [esp+0x140]
        c.edx = R32(c.eax);  // 0020BE1E mov edx, [eax]
        W32(c.eax + 0x10Cu, c.ecx);  // 0020BE20 mov [eax+0x10C], ecx
        W32(c.eax + 0x110u, c.edx);  // 0020BE26 mov [eax+0x110], edx
        c.ecx = R32(c.eax + 0x4u);  // 0020BE2C mov ecx, [eax+0x04]
        W32(c.eax + 0x114u, c.ecx);  // 0020BE2F mov [eax+0x114], ecx
        W8(c.eax + 0x120u, uint8_t(0x1u));  // 0020BE35 mov byte ptr [eax+0x120], 0x01
    }
    c.eax = 0x1u;  // 0020BE3C mov eax, 0x01
    c.edi = Pop(c);  // 0020BE41 pop edi
    c.esi = Pop(c);  // 0020BE42 pop esi
    c.ebx = Pop(c);  // 0020BE43 pop ebx
    c.esp = c.ebp;  // 0020BE44 mov esp, ebp
    c.ebp = Pop(c);  // 0020BE46 pop ebp
    return Ret(c);  // 0020BE47 ret
loc_0020BE48:
    W32(c.ebx + 0x18u, c.xmm[6].u[0]);  // 0020BE48 movss [ebx+0x18], xmm6
    W32(c.ebx + 0x14u, c.xmm[6].u[0]);  // 0020BE4D movss [ebx+0x14], xmm6
    W32(c.ebx + 0x10u, c.xmm[6].u[0]);  // 0020BE52 movss [ebx+0x10], xmm6
    c.eax = 0x1u;  // 0020BE57 mov eax, 0x01
    c.edi = Pop(c);  // 0020BE5C pop edi
    c.esi = Pop(c);  // 0020BE5D pop esi
    c.ebx = Pop(c);  // 0020BE5E pop ebx
    c.esp = c.ebp;  // 0020BE5F mov esp, ebp
    c.ebp = Pop(c);  // 0020BE61 pop ebp
    return Ret(c);  // 0020BE62 ret
loc_0020BE63:
    W32(c.ebx + 0x18u, c.xmm[7].u[0]);  // 0020BE63 movss [ebx+0x18], xmm7
    c.edi = Pop(c);  // 0020BE68 pop edi
    W32(c.ebx + 0x14u, c.xmm[7].u[0]);  // 0020BE69 movss [ebx+0x14], xmm7
    c.esi = Pop(c);  // 0020BE6E pop esi
    W32(c.ebx + 0x10u, c.xmm[7].u[0]);  // 0020BE6F movss [ebx+0x10], xmm7
    c.eax = 0x1u;  // 0020BE74 mov eax, 0x01
    c.ebx = Pop(c);  // 0020BE79 pop ebx
    c.esp = c.ebp;  // 0020BE7A mov esp, ebp
    c.ebp = Pop(c);  // 0020BE7C pop ebp
    return Ret(c);  // 0020BE7D ret
}

// Turret_Think (0026C550): a turret's gunner each frame: the target's angles, sight traces from his eye to the enemy, a new target or the enemy tracked, aim given back when it is lost, the end notify
void Turret_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0026C550 push ebp
    c.ebp = c.esp;  // 0026C551 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026C553 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 0026C556 sub esp, 0x74
    c.ecx = R32(c.ebp + 0x8u);  // 0026C559 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 0026C55C push ebx
    Push(c, c.esi);  // 0026C55D push esi
    c.esi = R32(c.ecx + 0x24Cu);  // 0026C55E mov esi, [ecx+0x24C]
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x2u)));  // 0026C564 mov ax, word ptr [esi+0x02]
    ua = (c.eax & 0xFF); ub = 0x20u;
    Push(c, c.edi);  // 0026C56A push edi
    W32(c.esp + 0x18u, c.esi);  // 0026C56B mov [esp+0x18], esi
    if ((ua & ub) == 0) {  // 0026C56F jnz 0x0026C5A3
        LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0026C571 movss xmm0, dword ptr [esi+0x3C]
        c.eax = c.esp + 0x38u;  // 0026C576 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0026C57A push eax
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0026C57B movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(c.esi + 0x40u));  // 0026C581 movss xmm0, dword ptr [esi+0x40]
        Push(c, c.ecx);  // 0026C586 push ecx
        c.edx = 0u;  // 0026C587 xor edx, edx
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0026C589 movss [esp+0x44], xmm0
        CallAt(c, 0x0024E300, 0x0026C594);  // 0026C58F call 0x0024E300
        c.esp = c.esp + 0x8u;  // 0026C594 add esp, 0x08
        c.eax = 0x1u;  // 0026C597 mov eax, 0x01
        c.edi = Pop(c);  // 0026C59C pop edi
        c.esi = Pop(c);  // 0026C59D pop esi
        c.ebx = Pop(c);  // 0026C59E pop ebx
        c.esp = c.ebp;  // 0026C59F mov esp, ebp
        c.ebp = Pop(c);  // 0026C5A1 pop ebp
        return Ret(c);  // 0026C5A2 ret
    }
    ua = (c.eax & 0xFF); ub = 0x10u;
    c.ebx = R32(c.ebp + 0xCu);  // 0026C5A5 mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebx + 0x4u);  // 0026C5A8 mov ecx, [ebx+0x04]
    c.ecx = R32(c.ecx + 0x3Cu);  // 0026C5AB mov ecx, [ecx+0x3C]
    W32(c.esp + 0x20u, c.ecx);  // 0026C5AE mov [esp+0x20], ecx
    if ((ua & ub) == 0) goto loc_0026C5C1;  // 0026C5B2 jz 0x0026C5C1
    c.eax = R32(c.esi + 0x4Cu);  // 0026C5B4 mov eax, [esi+0x4C]
    if (c.eax == 0) goto loc_0026C5C1;  // 0026C5B9 jz 0x0026C5C1
    W32(c.esp + 0x20u, c.eax);  // 0026C5BB mov [esp+0x20], eax
    c.ecx = c.eax;  // 0026C5BF mov ecx, eax
loc_0026C5C1:
    c.edx = R32(c.esi + 0x8u);  // 0026C5C1 mov edx, [esi+0x08]
    c.edi = R32(0x98540Cu);  // 0026C5C4 mov edi, [0x0098540C]
    W32(c.esp + 0x24u, c.edx);  // 0026C5CA mov [esp+0x24], edx
    c.edx = R32(c.ebx + 0x24u);  // 0026C5CE mov edx, [ebx+0x24]
    c.eax = c.edi;  // 0026C5D1 mov eax, edi
    c.eax = c.eax - c.edx;  // 0026C5D3 sub eax, edx
    c.edx = 0u;  // 0026C5D5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) >= int32_t(0x3E8u)) ? 1u : 0u);  // 0026C5DC setnl dl
    ua = c.ecx;
    W32(c.esp + 0x2Cu, c.edx);  // 0026C5E1 mov [esp+0x2C], edx
    if (ua != 0) goto loc_0026C62C;  // 0026C5E5 jnz 0x0026C62C
    c.eax = R32(c.esi + 0x4Cu);  // 0026C5E7 mov eax, [esi+0x4C]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.ecx);  // 0026C5EC mov [esp+0x1C], ecx
    if (ua == 0) goto loc_0026C621;  // 0026C5F0 jz 0x0026C621
    c.eax = c.eax - R32(0x985378u);  // 0026C5F2 sub eax, [0x00985378]
    c.ecx = c.eax;  // 0026C5F8 mov ecx, eax
    c.eax = 0x2AAAAAABu;  // 0026C5FA mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026C5FF imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026C601 sar edx, 0x04
    c.eax = c.edx;  // 0026C604 mov eax, edx
    c.eax = c.eax >> 31u;  // 0026C606 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026C609 add eax, edx
    c.eax = c.eax + c.eax * 4;  // 0026C60B lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 0026C60E shl eax, 0x04
    if (int32_t(R32(c.eax + c.ebx * 1 + 0x86Cu)) > int32_t(c.edi)) goto loc_0026C621;  // 0026C618 jnle 0x0026C621
    W32(c.esi + 0x4Cu, 0x0u);  // 0026C61A mov dword ptr [esi+0x4C], 0x00
loc_0026C621:
    Push(c, c.ebx);  // 0026C621 push ebx
    CallAt(c, 0x001FC360, 0x0026C627);  // 0026C622 call 0x001FC360
    goto loc_0026C90E;  // 0026C627 jmp 0x0026C90E
loc_0026C62C:
    c.ecx = c.ecx - R32(0x985378u);  // 0026C62C sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 0026C632 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026C637 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026C639 sar edx, 0x04
    c.eax = c.edx;  // 0026C63C mov eax, edx
    c.eax = c.eax >> 31u;  // 0026C63E shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026C641 add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 0026C643 lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 0026C646 shl ecx, 0x04
    c.esi = c.ecx + c.ebx * 1 + 0x850u;  // 0026C649 lea esi, [ecx+ebx*1+0x850]
    c.ecx = R32(c.esp + 0x20u);  // 0026C650 mov ecx, [esp+0x20]
    c.edi = c.edi + 0x7D0u;  // 0026C654 add edi, 0x7D0
    W32(c.esi + 0x1Cu, c.edi);  // 0026C65A mov [esi+0x1C], edi
    c.eax = R32(c.ecx);  // 0026C65D mov eax, [ecx]
    c.edi = R32(c.ebp + 0x8u);  // 0026C65F mov edi, [ebp+0x08]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 0026C662 movss xmm2, dword ptr [eax+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x144u);  // 0026C66A subss xmm2, [edi+0x144]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0026C672 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x148u);  // 0026C67A subss xmm0, [edi+0x148]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 0026C682 movss xmm1, dword ptr [eax+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x140u);  // 0026C68A subss xmm1, [edi+0x140]
    c.eax = R32(c.ecx + 0x30u);  // 0026C692 mov eax, [ecx+0x30]
    ua = c.eax;
    c.xmm[3] = c.xmm[2];  // 0026C697 movaps xmm3, xmm2
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0026C69A movss [esp+0x48], xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0026C6A0 mulss xmm3, xmm2
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0026C6A4 movss [esp+0x44], xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 0026C6AA mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 0026C6AE movaps xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0026C6B1 addss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0026C6B5 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0026C6B9 addss xmm0, xmm2
    W32(c.esp + 0x1Cu, c.esi);  // 0026C6BD mov [esp+0x1C], esi
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0026C6C1 movss [esp+0x40], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026C6C7 movss [esp+0x38], xmm0
    if (ua != 0) goto loc_0026CB73;  // 0026C6CD jnz 0x0026CB73
    c.eax = R32(c.esp + 0x18u);  // 0026C6D3 mov eax, [esp+0x18]
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 0026C6D7 movss xmm1, dword ptr [eax+0x48]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0026CB73;  // 0026C6DF jbe 0x0026CB73
    if (uint32_t(R8(c.esi)) != 0x0u) {  // 0026C6E8 jz 0x0026C71D
        Push(c, c.ecx);  // 0026C6EA push ecx
        c.ecx = R32(c.eax + 0x44u);  // 0026C6EB mov ecx, [eax+0x44]
        c.edx = 0x1u;  // 0026C6EE mov edx, 0x01
        CallAt(c, 0x00267C30, 0x0026C6F8);  // 0026C6F3 call 0x00267C30
        c.esp = c.esp + 0x4u;  // 0026C6F8 add esp, 0x04
        if (c.eax != 0) {  // 0026C6FD jz 0x0026C71A
            c.eax = R32(c.esp + 0x18u);  // 0026C6FF mov eax, [esp+0x18]
            W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xEFu));  // 0026C703 and byte ptr [eax+0x02], 0xEF
            W32(c.esi + 0x1Cu, 0x0u);  // 0026C707 mov dword ptr [esi+0x1C], 0x00
            c.eax = 0x1u;  // 0026C70E mov eax, 0x01
            c.edi = Pop(c);  // 0026C713 pop edi
            c.esi = Pop(c);  // 0026C714 pop esi
            c.ebx = Pop(c);  // 0026C715 pop ebx
            c.esp = c.ebp;  // 0026C716 mov esp, ebp
            c.ebp = Pop(c);  // 0026C718 pop ebp
            return Ret(c);  // 0026C719 ret
        }
        c.edi = R32(c.ebp + 0x8u);  // 0026C71A mov edi, [ebp+0x08]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0026C71D mov eax, [esp+0x2C]
    if (c.eax == 0) goto loc_0026C8F6;  // 0026C723 jz 0x0026C8F6
    c.edi = c.edi + 0x150u;  // 0026C729 add edi, 0x150
    c.esi = c.esp + 0x2Cu;  // 0026C72F lea esi, [esp+0x2C]
    CallAt(c, 0x00013C60, 0x0026C738);  // 0026C733 call 0x00013C60
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0026C738 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x48u);  // 0026C73E mulss xmm0, [esp+0x48]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0026C744 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x44u);  // 0026C74A mulss xmm1, [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026C750 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0026C754 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x40u);  // 0026C75A mulss xmm1, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026C760 addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x28u, 0x1u);  // 0026C76B mov dword ptr [esp+0x28], 0x01
    if (!(fa >= fb)) {  // 0026C773 jnb 0x0026C77D
        W32(c.esp + 0x28u, 0x0u);  // 0026C775 mov dword ptr [esp+0x28], 0x00
    }
    c.edx = R32(c.esp + 0x18u);  // 0026C77D mov edx, [esp+0x18]
    c.eax = R32(c.edx + 0x4Cu);  // 0026C781 mov eax, [edx+0x4C]
    ua = c.eax;
    c.edi = R32(c.esp + 0x20u);  // 0026C786 mov edi, [esp+0x20]
    c.esi = R32(0x98540Cu);  // 0026C78A mov esi, [0x0098540C]
    if (ua != 0) {  // 0026C790 jz 0x0026C7C6
        if (c.eax == c.edi) goto loc_0026C995;  // 0026C794 jz 0x0026C995
        c.eax = c.eax - R32(0x985378u);  // 0026C79A sub eax, [0x00985378]
        c.ecx = c.eax;  // 0026C7A0 mov ecx, eax
        c.eax = 0x2AAAAAABu;  // 0026C7A2 mov eax, 0x2AAAAAAB
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026C7A7 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026C7A9 sar edx, 0x04
        c.eax = c.edx;  // 0026C7AC mov eax, edx
        c.eax = c.eax >> 31u;  // 0026C7AE shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 0026C7B1 add eax, edx
        c.eax = c.eax + c.eax * 4;  // 0026C7B3 lea eax, [eax+eax*4]
        c.eax = c.eax << 4u;  // 0026C7B6 shl eax, 0x04
        if (int32_t(R32(c.eax + c.ebx * 1 + 0x86Cu)) > int32_t(c.esi)) goto loc_0026C995;  // 0026C7C0 jnle 0x0026C995
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0026C7C6 mov eax, [esp+0x1C]
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0026C7CD jnz 0x0026C7DB
        c.ecx = R32(c.esp + 0x28u);  // 0026C7CF mov ecx, [esp+0x28]
        if (c.ecx != 0) goto loc_0026C995;  // 0026C7D5 jnz 0x0026C995
    }
    c.edx = R32(c.eax + 0x18u);  // 0026C7DB mov edx, [eax+0x18]
    c.ecx = c.esi;  // 0026C7DE mov ecx, esi
    c.ecx = c.ecx - c.edx;  // 0026C7E0 sub ecx, edx
    if (int32_t(c.ecx) >= int32_t(0x1388u)) goto loc_0026C995;  // 0026C7E8 jnl 0x0026C995
    c.edx = R32(c.edi);  // 0026C7EE mov edx, [edi]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0026C7F0 movaps xmm1, [eax+0x20]
    { uint32_t ea = (uint32_t)(c.edx + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026C7F4 movaps xmm0, [edx+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0026C7FB subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0026C7FE mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0026C801 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0026C804 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0026C807 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0026C80B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0026C80F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026C813 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026C817 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x83ED4Cu));  // 0026C81C movss xmm0, dword ptr [0x0083ED4C]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x70u))) goto loc_0026C995;  // 0026C829 jbe 0x0026C995
    c.eax = R32(c.ebx + 0x4u);  // 0026C82F mov eax, [ebx+0x04]
    c.esi = c.esp + 0x70u;  // 0026C832 lea esi, [esp+0x70]
    CallAt(c, 0x00207D40, 0x0026C83B);  // 0026C836 call 0x00207D40
    c.esi = c.esp + 0x40u;  // 0026C83B lea esi, [esp+0x40]
    c.eax = c.edi;  // 0026C83F mov eax, edi
    CallAt(c, 0x00207D40, 0x0026C846);  // 0026C841 call 0x00207D40
    c.eax = R32(0x82E290u);  // 0026C846 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 0026C84B mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 0026C851 mov edx, [0x0082E298]
    c.esi = R32(0x82E29Cu);  // 0026C857 mov esi, [0x0082E29C]
    W32(c.esp + 0x60u, c.eax);  // 0026C85D mov [esp+0x60], eax
    W32(c.esp + 0x50u, c.eax);  // 0026C861 mov [esp+0x50], eax
    c.eax = R32(c.edi);  // 0026C865 mov eax, [edi]
    c.eax = R32(c.eax + 0x224u);  // 0026C867 mov eax, [eax+0x224]
    Push(c, 0x0u);  // 0026C86D push 0x00
    W32(c.esp + 0x68u, c.ecx);  // 0026C86F mov [esp+0x68], ecx
    W32(c.esp + 0x58u, c.ecx);  // 0026C873 mov [esp+0x58], ecx
    c.ecx = R32(c.ebx);  // 0026C877 mov ecx, [ebx]
    c.ecx = R32(c.ecx + 0x224u);  // 0026C879 mov ecx, [ecx+0x224]
    Push(c, 0x801003u);  // 0026C87F push 0x801003
    Push(c, c.eax);  // 0026C884 push eax
    W32(c.esp + 0x74u, c.edx);  // 0026C885 mov [esp+0x74], edx
    W32(c.esp + 0x64u, c.edx);  // 0026C889 mov [esp+0x64], edx
    Push(c, c.ecx);  // 0026C88D push ecx
    c.edx = c.esp + 0x60u;  // 0026C88E lea edx, [esp+0x60]
    Push(c, c.edx);  // 0026C892 push edx
    c.eax = c.esp + 0x40u;  // 0026C893 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0026C897 push eax
    c.eax = c.esp + 0x58u;  // 0026C898 lea eax, [esp+0x58]
    c.ebx = c.esp + 0x78u;  // 0026C89C lea ebx, [esp+0x78]
    c.edi = c.esp + 0x88u;  // 0026C8A0 lea edi, [esp+0x88]
    W32(c.esp + 0x44u, 0x0u);  // 0026C8A7 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x84u, c.esi);  // 0026C8AF mov [esp+0x84], esi
    W32(c.esp + 0x74u, c.esi);  // 0026C8B6 mov [esp+0x74], esi
    CallAt(c, 0x002E9840, 0x0026C8BF);  // 0026C8BA call 0x002E9840
    c.eax = R32(c.esp + 0x44u);  // 0026C8BF mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0026C8C3 add esp, 0x18
    if (c.eax != 0) goto loc_0026C98C;  // 0026C8C8 jnz 0x0026C98C
    c.ecx = R32(c.esp + 0x20u);  // 0026C8CE mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 0026C8D2 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EB40u));  // 0026C8D6 movss xmm0, dword ptr [0x0083EB40]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x38u);
    W32(c.edx + 0x4Cu, c.ecx);  // 0026C8E3 mov [edx+0x4C], ecx
    if (!(fa > fb)) goto loc_0026C8F3;  // 0026C8E6 jbe 0x0026C8F3
    c.eax = R32(c.esp + 0x1Cu);  // 0026C8E8 mov eax, [esp+0x1C]
    W32(c.eax + 0x1Cu, 0x0u);  // 0026C8EC mov dword ptr [eax+0x1C], 0x00
loc_0026C8F3:
    c.ebx = R32(c.ebp + 0xCu);  // 0026C8F3 mov ebx, [ebp+0x0C]
loc_0026C8F6:
    c.eax = R32(c.esp + 0x20u);  // 0026C8F6 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0026C8FA mov edx, [esp+0x24]
    ua = c.edx; ub = R32(c.eax);
    c.esi = R32(c.esp + 0x18u);  // 0026C900 mov esi, [esp+0x18]
    if (ua != ub) goto loc_0026C90E;  // 0026C904 jnz 0x0026C90E
    W32(c.esp + 0x24u, 0x0u);  // 0026C906 mov dword ptr [esp+0x24], 0x00
loc_0026C90E:
    c.eax = R32(c.esi + 0xCu);  // 0026C90E mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_0026CCC0;  // 0026C913 jz 0x0026CCC0
    c.edi = R32(c.eax + 0x244u);  // 0026C919 mov edi, [eax+0x244]
    ua = c.edi;
    W32(c.esp + 0x38u, c.edi);  // 0026C921 mov [esp+0x38], edi
    if (ua == 0) goto loc_0026CCC0;  // 0026C925 jz 0x0026CCC0
    c.eax = R32(0x985378u);  // 0026C92B mov eax, [0x00985378]
    c.ecx = c.edi;  // 0026C930 mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 0026C932 sub ecx, eax
    c.eax = 0x2AAAAAABu;  // 0026C934 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026C939 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026C93B sar edx, 0x04
    c.eax = c.edx;  // 0026C93E mov eax, edx
    c.eax = c.eax >> 31u;  // 0026C940 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026C943 add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 0026C945 lea ecx, [eax+eax*4]
    c.eax = R32(c.edi + 0x30u);  // 0026C948 mov eax, [edi+0x30]
    c.ecx = c.ecx << 4u;  // 0026C94B shl ecx, 0x04
    ua = c.eax;
    c.esi = c.ecx + c.ebx * 1 + 0x850u;  // 0026C950 lea esi, [ecx+ebx*1+0x850]
    W32(c.esp + 0x1Cu, c.esi);  // 0026C957 mov [esp+0x1C], esi
    if (ua != 0) goto loc_0026CC0E;  // 0026C95B jnz 0x0026CC0E
    c.eax = R32(0x98540Cu);  // 0026C961 mov eax, [0x0098540C]
    c.eax = c.eax - R32(c.esi + 0x18u);  // 0026C966 sub eax, [esi+0x18]
    if (int32_t(c.eax) >= int32_t(0x1388u)) goto loc_0026CC0E;  // 0026C96E jnl 0x0026CC0E
    c.eax = R32(c.esp + 0x18u);  // 0026C974 mov eax, [esp+0x18]
    if ((uint32_t(R8(c.eax + 0x2u)) & 0x40u) == 0) goto loc_0026CB80;  // 0026C97C jz 0x0026CB80
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0026C982 movss xmm1, dword ptr [eax+0x18]
    goto loc_0026CB8D;  // 0026C987 jmp 0x0026CB8D
loc_0026C98C:
    c.ebx = R32(c.ebp + 0xCu);  // 0026C98C mov ebx, [ebp+0x0C]
    c.esi = R32(0x98540Cu);  // 0026C98F mov esi, [0x0098540C]
loc_0026C995:
    c.ecx = R32(c.esp + 0x18u);  // 0026C995 mov ecx, [esp+0x18]
    c.edi = R32(c.ecx + 0x4Cu);  // 0026C999 mov edi, [ecx+0x4C]
    if (c.edi == 0) goto loc_0026C8F6;  // 0026C99E jz 0x0026C8F6
    c.edx = R32(0x985378u);  // 0026C9A4 mov edx, [0x00985378]
    c.ecx = c.edi;  // 0026C9AA mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0026C9AC sub ecx, edx
    c.eax = 0x2AAAAAABu;  // 0026C9AE mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026C9B3 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026C9B5 sar edx, 0x04
    c.eax = c.edx;  // 0026C9B8 mov eax, edx
    c.eax = c.eax >> 31u;  // 0026C9BA shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026C9BD add eax, edx
    c.edx = c.eax + c.eax * 4;  // 0026C9BF lea edx, [eax+eax*4]
    c.edx = c.edx << 4u;  // 0026C9C2 shl edx, 0x04
    c.eax = c.edx + c.ebx * 1 + 0x850u;  // 0026C9C5 lea eax, [edx+ebx*1+0x850]
    c.esi = c.esi - R32(c.eax + 0x18u);  // 0026C9CC sub esi, [eax+0x18]
    if (int32_t(c.esi) >= int32_t(0x1388u)) goto loc_0026CB63;  // 0026C9D5 jnl 0x0026CB63
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0026C9DB movaps xmm1, [eax+0x20]
    c.eax = R32(c.edi);  // 0026C9DF mov eax, [edi]
    { uint32_t ea = (uint32_t)(c.eax + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026C9E1 movaps xmm0, [eax+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0026C9E8 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0026C9EB mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0026C9EE movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0026C9F1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0026C9F4 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0026C9F8 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0026C9FC addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026CA00 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026CA04 movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83ED4Cu));  // 0026CA09 movss xmm0, dword ptr [0x0083ED4C]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x60u))) goto loc_0026CB53;  // 0026CA16 jbe 0x0026CB53
    c.eax = R32(c.ebx + 0x4u);  // 0026CA1C mov eax, [ebx+0x04]
    c.esi = c.esp + 0x70u;  // 0026CA1F lea esi, [esp+0x70]
    CallAt(c, 0x00207D40, 0x0026CA28);  // 0026CA23 call 0x00207D40
    c.edi = R32(c.esp + 0x18u);  // 0026CA28 mov edi, [esp+0x18]
    c.eax = R32(c.edi + 0x4Cu);  // 0026CA2C mov eax, [edi+0x4C]
    c.esi = c.esp + 0x40u;  // 0026CA2F lea esi, [esp+0x40]
    CallAt(c, 0x00207D40, 0x0026CA38);  // 0026CA33 call 0x00207D40
    c.ecx = R32(0x82E294u);  // 0026CA38 mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 0026CA3E mov edx, [0x0082E298]
    c.eax = R32(0x82E290u);  // 0026CA44 mov eax, [0x0082E290]
    c.esi = R32(0x82E29Cu);  // 0026CA49 mov esi, [0x0082E29C]
    W32(c.esp + 0x54u, c.ecx);  // 0026CA4F mov [esp+0x54], ecx
    W32(c.esp + 0x64u, c.ecx);  // 0026CA53 mov [esp+0x64], ecx
    c.ecx = R32(c.edi + 0x4Cu);  // 0026CA57 mov ecx, [edi+0x4C]
    Push(c, 0x0u);  // 0026CA5A push 0x00
    W32(c.esp + 0x5Cu, c.edx);  // 0026CA5C mov [esp+0x5C], edx
    W32(c.esp + 0x6Cu, c.edx);  // 0026CA60 mov [esp+0x6C], edx
    c.edx = R32(c.ecx);  // 0026CA64 mov edx, [ecx]
    c.ecx = R32(c.ebx);  // 0026CA66 mov ecx, [ebx]
    c.ecx = R32(c.ecx + 0x224u);  // 0026CA68 mov ecx, [ecx+0x224]
    W32(c.esp + 0x54u, c.eax);  // 0026CA6E mov [esp+0x54], eax
    W32(c.esp + 0x64u, c.eax);  // 0026CA72 mov [esp+0x64], eax
    c.eax = R32(c.edx + 0x224u);  // 0026CA76 mov eax, [edx+0x224]
    Push(c, 0x801003u);  // 0026CA7C push 0x801003
    Push(c, c.eax);  // 0026CA81 push eax
    Push(c, c.ecx);  // 0026CA82 push ecx
    c.edx = c.esp + 0x70u;  // 0026CA83 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0026CA87 push edx
    c.eax = c.esp + 0x40u;  // 0026CA88 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0026CA8C push eax
    c.eax = c.esp + 0x58u;  // 0026CA8D lea eax, [esp+0x58]
    c.ebx = c.esp + 0x68u;  // 0026CA91 lea ebx, [esp+0x68]
    c.edi = c.esp + 0x88u;  // 0026CA95 lea edi, [esp+0x88]
    W32(c.esp + 0x44u, 0x0u);  // 0026CA9C mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x74u, c.esi);  // 0026CAA4 mov [esp+0x74], esi
    W32(c.esp + 0x84u, c.esi);  // 0026CAA8 mov [esp+0x84], esi
    CallAt(c, 0x002E9840, 0x0026CAB4);  // 0026CAAF call 0x002E9840
    c.eax = R32(c.esp + 0x44u);  // 0026CAB4 mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0026CAB8 add esp, 0x18
    if (c.eax != 0) {  // 0026CABD jz 0x0026CACF
        c.ecx = R32(c.esp + 0x18u);  // 0026CABF mov ecx, [esp+0x18]
        W32(c.ecx + 0x4Cu, 0x0u);  // 0026CAC3 mov dword ptr [ecx+0x4C], 0x00
        goto loc_0026C8F3;  // 0026CACA jmp 0x0026C8F3
    }
    c.eax = R32(c.esp + 0x18u);  // 0026CACF mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x20u);  // 0026CAD3 mov edx, [esp+0x20]
    if (R32(c.eax + 0x4Cu) != c.edx) goto loc_0026C8F3;  // 0026CADA jnz 0x0026C8F3
    c.ecx = c.eax;  // 0026CAE0 mov ecx, eax
    if ((uint32_t(R8(c.ecx + 0x2u)) & 0x10u) != 0) goto loc_0026CB3F;  // 0026CAE6 jnz 0x0026CB3F
    c.eax = R32(c.esp + 0x28u);  // 0026CAE8 mov eax, [esp+0x28]
    if (c.eax == 0) goto loc_0026CB3F;  // 0026CAEE jz 0x0026CB3F
    c.eax = R32(c.ebp + 0x8u);  // 0026CAF0 mov eax, [ebp+0x08]
    c.xmm[0] = X86Xmm{};  // 0026CAF3 xorps xmm0, xmm0
    c.edx = c.esp + 0x2Cu;  // 0026CAF6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0026CAFA push edx
    Push(c, c.eax);  // 0026CAFB push eax
    c.edx = 0x1u;  // 0026CAFC mov edx, 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0026CB01 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026CB07 movss [esp+0x38], xmm0
    CallAt(c, 0x0024E300, 0x0026CB12);  // 0026CB0D call 0x0024E300
    c.esp = c.esp + 0x8u;  // 0026CB12 add esp, 0x08
    if (c.eax != 0) goto loc_0026CB3F;  // 0026CB17 jnz 0x0026CB3F
    LoadSS(c, 0, R32(0x83EB40u));  // 0026CB19 movss xmm0, dword ptr [0x0083EB40]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x38u))) goto loc_0026CD62;  // 0026CB26 jbe 0x0026CD62
    c.ecx = R32(c.esp + 0x1Cu);  // 0026CB2C mov ecx, [esp+0x1C]
    W32(c.ecx + 0x1Cu, c.eax);  // 0026CB30 mov [ecx+0x1C], eax
    c.eax = 0x1u;  // 0026CB33 mov eax, 0x01
    c.edi = Pop(c);  // 0026CB38 pop edi
    c.esi = Pop(c);  // 0026CB39 pop esi
    c.ebx = Pop(c);  // 0026CB3A pop ebx
    c.esp = c.ebp;  // 0026CB3B mov esp, ebp
    c.ebp = Pop(c);  // 0026CB3D pop ebp
    return Ret(c);  // 0026CB3E ret
loc_0026CB3F:
    c.edx = R32(c.esp + 0x1Cu);  // 0026CB3F mov edx, [esp+0x1C]
    W32(c.edx + 0x1Cu, 0x0u);  // 0026CB43 mov dword ptr [edx+0x1C], 0x00
    c.eax = 0u;  // 0026CB4A xor eax, eax
    c.edi = Pop(c);  // 0026CB4C pop edi
    c.esi = Pop(c);  // 0026CB4D pop esi
    c.ebx = Pop(c);  // 0026CB4E pop ebx
    c.esp = c.ebp;  // 0026CB4F mov esp, ebp
    c.ebp = Pop(c);  // 0026CB51 pop ebp
    return Ret(c);  // 0026CB52 ret
loc_0026CB53:
    c.eax = R32(c.esp + 0x18u);  // 0026CB53 mov eax, [esp+0x18]
    W32(c.eax + 0x4Cu, 0x0u);  // 0026CB57 mov dword ptr [eax+0x4C], 0x00
    goto loc_0026C8F6;  // 0026CB5E jmp 0x0026C8F6
loc_0026CB63:
    c.ecx = R32(c.esp + 0x18u);  // 0026CB63 mov ecx, [esp+0x18]
    W32(c.ecx + 0x4Cu, 0x0u);  // 0026CB67 mov dword ptr [ecx+0x4C], 0x00
    goto loc_0026C8F6;  // 0026CB6E jmp 0x0026C8F6
loc_0026CB73:
    W32(c.esp + 0x1Cu, 0x0u);  // 0026CB73 mov dword ptr [esp+0x1C], 0x00
    goto loc_0026C8F6;  // 0026CB7B jmp 0x0026C8F6
loc_0026CB80:
    LoadSS(c, 1, R32(c.esi + 0x28u));  // 0026CB80 movss xmm1, dword ptr [esi+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EEACu);  // 0026CB85 addss xmm1, [0x0083EEAC]
loc_0026CB8D:
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 0026CB8D movss xmm0, dword ptr [esi+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 0026CB92 mov eax, [ebp+0x08]
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0026CB95 movss [esp+0x68], xmm1
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 0026CB9B movss xmm1, dword ptr [esi+0x24]
    c.edx = c.esp + 0x40u;  // 0026CBA0 lea edx, [esp+0x40]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0026CBA4 movss [esp+0x6C], xmm0
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0026CBAA movss [esp+0x64], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0026CBB0 movss [esp+0x60], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026CBB6 movaps xmm0, [esp+0x60]
    Push(c, 0x1u);  // 0026CBBB push 0x01
    Push(c, c.edx);  // 0026CBBD push edx
    c.edi = c.esp + 0x34u;  // 0026CBBE lea edi, [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026CBC2 movaps [esp+0x48], xmm0
    CallAt(c, 0x0025D1E0, 0x0026CBCC);  // 0026CBC7 call 0x0025D1E0
    c.esp = c.esp + 0x8u;  // 0026CBCC add esp, 0x08
    if (c.eax == 0) goto loc_0026CC15;  // 0026CBD1 jz 0x0026CC15
    c.ecx = R32(c.ebp + 0x8u);  // 0026CBD3 mov ecx, [ebp+0x08]
    c.eax = c.edi;  // 0026CBD6 mov eax, edi
    Push(c, c.eax);  // 0026CBD8 push eax
    Push(c, c.ecx);  // 0026CBD9 push ecx
    c.edx = 0x1u;  // 0026CBDA mov edx, 0x01
    CallAt(c, 0x0024E300, 0x0026CBE4);  // 0026CBDF call 0x0024E300
    c.eax = R32(c.esp + 0x20u);  // 0026CBE4 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x40u);  // 0026CBE8 mov edx, [esp+0x40]
    c.ecx = 0u;  // 0026CBEC xor ecx, ecx
    W32(c.esi + 0x1Cu, c.ecx);  // 0026CBEE mov [esi+0x1C], ecx
    c.esi = R32(c.eax + 0x4Cu);  // 0026CBF1 mov esi, [eax+0x4C]
    c.esp = c.esp + 0x8u;  // 0026CBF4 add esp, 0x08
    if (c.esi != c.edx) goto loc_0026CD62;  // 0026CBF9 jnz 0x0026CD62
    W32(c.eax + 0x4Cu, c.ecx);  // 0026CBFF mov [eax+0x4C], ecx
    c.eax = 0x1u;  // 0026CC02 mov eax, 0x01
    c.edi = Pop(c);  // 0026CC07 pop edi
    c.esi = Pop(c);  // 0026CC08 pop esi
    c.ebx = Pop(c);  // 0026CC09 pop ebx
    c.esp = c.ebp;  // 0026CC0A mov esp, ebp
    c.ebp = Pop(c);  // 0026CC0C pop ebp
    return Ret(c);  // 0026CC0D ret
loc_0026CC0E:
    W32(c.esi + 0x18u, 0x0u);  // 0026CC0E mov dword ptr [esi+0x18], 0x00
loc_0026CC15:
    c.esi = R32(c.esp + 0x18u);  // 0026CC15 mov esi, [esp+0x18]
loc_0026CC19:
    c.ecx = R32(c.esp + 0x24u);  // 0026CC19 mov ecx, [esp+0x24]
    if (c.ecx == 0) goto loc_0026CD1C;  // 0026CC1F jz 0x0026CD1C
    c.edx = R32(c.ebp + 0x8u);  // 0026CC25 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.edx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0026CC28 movaps xmm1, [edx+0x140]
    { uint32_t ea = (uint32_t)(c.ecx + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026CC2F movaps xmm0, [ecx+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0026CC36 subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0026CC39 mulps xmm0, xmm0
    c.eax = c.ecx + 0x140u;  // 0026CC3C lea eax, [ecx+0x140]
    c.xmm[1] = c.xmm[0];  // 0026CC42 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0026CC45 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0026CC48 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0026CC4C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0026CC50 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026CC54 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026CC58 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 0026CC5D movss xmm0, dword ptr [esi+0x48]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x70u))) goto loc_0026CD1C;  // 0026CC67 jbe 0x0026CD1C
    c.edi = R32(c.ecx + 0x244u);  // 0026CC6D mov edi, [ecx+0x244]
    if (c.edi != 0) goto loc_0026CCD8;  // 0026CC75 jnz 0x0026CCD8
    Push(c, c.ecx);  // 0026CC77 push ecx
    c.ecx = c.esp;  // 0026CC78 mov ecx, esp
    W32(c.ecx, c.edi);  // 0026CC7A mov [ecx], edi
    c.ecx = R32(c.ebx + 0x82Cu);  // 0026CC7C mov ecx, [ebx+0x82C]
    c.edx = R32(c.ebx + 0x828u);  // 0026CC82 mov edx, [ebx+0x828]
    Push(c, c.ecx);  // 0026CC88 push ecx
    Push(c, c.edx);  // 0026CC89 push edx
    Push(c, c.eax);  // 0026CC8A push eax
    c.eax = c.ebx;  // 0026CC8B mov eax, ebx
    CallAt(c, 0x0020EB50, 0x0026CC92);  // 0026CC8D call 0x0020EB50
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0026CC99 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026CD1C;  // 0026CC9D jnp 0x0026CD1C
    c.ecx = R32(c.esp + 0x24u);  // 0026CC9F mov ecx, [esp+0x24]
    c.eax = R32(c.ebp + 0x8u);  // 0026CCA3 mov eax, [ebp+0x08]
    Push(c, 0x1u);  // 0026CCA6 push 0x01
    CallAt(c, 0x0025F290, 0x0026CCAD);  // 0026CCA8 call 0x0025F290
    c.esp = c.esp + 0x4u;  // 0026CCAD add esp, 0x04
    if (c.eax == 0) goto loc_0026CD1C;  // 0026CCB2 jz 0x0026CD1C
    c.eax = 0x1u;  // 0026CCB4 mov eax, 0x01
    c.edi = Pop(c);  // 0026CCB9 pop edi
    c.esi = Pop(c);  // 0026CCBA pop esi
    c.ebx = Pop(c);  // 0026CCBB pop ebx
    c.esp = c.ebp;  // 0026CCBC mov esp, ebp
    c.ebp = Pop(c);  // 0026CCBE pop ebp
    return Ret(c);  // 0026CCBF ret
loc_0026CCC0:
    c.eax = R32(c.esp + 0x1Cu);  // 0026CCC0 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0026CC19;  // 0026CCC6 jz 0x0026CC19
    W32(c.eax + 0x18u, 0x0u);  // 0026CCCC mov dword ptr [eax+0x18], 0x00
    goto loc_0026CC19;  // 0026CCD3 jmp 0x0026CC19
loc_0026CCD8:
    c.edx = R32(0x985378u);  // 0026CCD8 mov edx, [0x00985378]
    c.ecx = c.edi;  // 0026CCDE mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 0026CCE0 sub ecx, edx
    c.eax = 0x2AAAAAABu;  // 0026CCE2 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0026CCE7 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0026CCE9 sar edx, 0x04
    c.eax = c.edx;  // 0026CCEC mov eax, edx
    c.eax = c.eax >> 31u;  // 0026CCEE shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0026CCF1 add eax, edx
    c.eax = c.eax + c.eax * 4;  // 0026CCF3 lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 0026CCF6 shl eax, 0x04
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x850u)));  // 0026CCF9 mov cl, byte ptr [eax+ebx*1+0x850]
    if ((c.ecx & 0xFF) == 0) goto loc_0026CD1C;  // 0026CD02 jz 0x0026CD1C
    c.ecx = R32(c.esi + 0x44u);  // 0026CD04 mov ecx, [esi+0x44]
    Push(c, c.edi);  // 0026CD07 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0026CD08 mov edi, [ebp+0x08]
    c.edx = 0x1u;  // 0026CD0B mov edx, 0x01
    CallAt(c, 0x00267C30, 0x0026CD15);  // 0026CD10 call 0x00267C30
    c.esp = c.esp + 0x4u;  // 0026CD15 add esp, 0x04
    if (c.eax != 0) goto loc_0026CD62;  // 0026CD1A jnz 0x0026CD62
loc_0026CD1C:
    c.eax = R32(c.esp + 0x1Cu);  // 0026CD1C mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 0026CD22 jz 0x0026CD29
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0026CD5A;  // 0026CD27 jnz 0x0026CD5A
    }
    c.esi = R32(c.ebp + 0x8u);  // 0026CD29 mov esi, [ebp+0x08]
    c.eax = R32(c.esi + 0x24Cu);  // 0026CD2C mov eax, [esi+0x24C]
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xB7u));  // 0026CD32 and byte ptr [eax+0x02], 0xB7
    W32(c.eax + 0xCu, 0x0u);  // 0026CD36 mov dword ptr [eax+0x0C], 0x00
    c.edi = R32(c.esi + 0x24Cu);  // 0026CD3D mov edi, [esi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0026CD43 mov al, byte ptr [edi+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0026CD48 jz 0x0026CD56
        c.ecx = R32(0x97A860u);  // 0026CD4A mov ecx, [0x0097A860]
        Push(c, c.ecx);  // 0026CD50 push ecx
        CallAt(c, 0x002B75C0, 0x0026CD56);  // 0026CD51 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t(0x0u));  // 0026CD56 mov byte ptr [edi+0x01], 0x00
loc_0026CD5A:
    c.edi = R32(c.ebp + 0x8u);  // 0026CD5A mov edi, [ebp+0x08]
    CallAt(c, 0x0024FCC0, 0x0026CD62);  // 0026CD5D call 0x0024FCC0
loc_0026CD62:
    c.edi = Pop(c);  // 0026CD62 pop edi
    c.esi = Pop(c);  // 0026CD63 pop esi
    c.eax = 0x1u;  // 0026CD64 mov eax, 0x01
    c.ebx = Pop(c);  // 0026CD69 pop ebx
    c.esp = c.ebp;  // 0026CD6A mov esp, ebp
    c.ebp = Pop(c);  // 0026CD6C pop ebp
    return Ret(c);  // 0026CD6D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00207D70) { decomp::Actor_UpdateTurnAnims(ctx); }
DECOMP_FUNC(0020AE40) { decomp::ActorMove_SlideMove(ctx); }
DECOMP_FUNC(0026C550) { decomp::Turret_Think(ctx); }
