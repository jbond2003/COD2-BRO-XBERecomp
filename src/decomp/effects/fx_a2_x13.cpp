// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// ParamChoiceList_PickRandom (00298F50)
// ParamChoiceList_PickRandom: one of a list's choices (list: +0 the count, +4 on the choices) picked at random by
// weight: a choice's weight is its parameter set's field 0x21 (the set's +0x20 field defs, +0x1e their count; its
// value index in the choice's +0 table, the value at the def's +8), 1.0 when it has none; the first 32 weights are
// kept in the game's frame (frame: 0x80 bytes below the return address, the weights from +0xc). The game's rand
// (0x8d5a70) scaled by (sum - 0x83eafc) / 0x83ebc8 plus 0x83eafc at the x87 precision picks the choice whose
// running sum passes it, else the last. ecx the count - 1, edx the list, xmm0 to xmm3 as the game leaves them
void ParamChoiceList_PickRandom(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8Cu;  // 00298F50 sub esp, 0x8C
    c.edx = R32(c.esp + 0x90u);  // 00298F56 mov edx, [esp+0x90]
    c.eax = R32(c.edx);  // 00298F5D mov eax, [edx]
    ua = c.eax;
    c.xmm[3] = X86Xmm{};  // 00298F61 xorps xmm3, xmm3
    c.xmm[1] = c.xmm[3];  // 00298F64 movaps xmm1, xmm3
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00298F67 movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, 0x0u);  // 00298F6D mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) == 0) goto loc_0029902E;  // 00298F75 jbe 0x0029902E
    LoadSS(c, 2, R32(0x83EB20u));  // 00298F7B movss xmm2, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00298F83 push ebx
    Push(c, c.ebp);  // 00298F84 push ebp
    Push(c, c.esi);  // 00298F85 push esi
    Push(c, c.edi);  // 00298F86 push edi
    c.ebx = c.edx + 0x4u;  // 00298F87 lea ebx, [edx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 00298F8A mov [esp+0x10], eax
    // 00298F8E mov edi, edi (filler)
loc_00298F90:
    c.edi = R32(c.ebx);  // 00298F90 mov edi, [ebx]
    c.esi = R32(c.edi + 0x4u);  // 00298F92 mov esi, [edi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 00298F95 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 00298F99 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00298FBA;  // 00298F9D jbe 0x00298FBA
    c.edx = R32(c.esi + 0x20u);  // 00298F9F mov edx, [esi+0x20]
loc_00298FA2:
    c.ebp = R32(c.edx);  // 00298FA2 mov ebp, [edx]
    if (uint32_t(R16(c.ebp)) == 0x21u) goto loc_00298FEC;  // 00298FA9 jz 0x00298FEC
    c.eax = c.eax + 1u;  // 00298FAB inc eax
    c.edx = c.edx + 0x4u;  // 00298FAC add edx, 0x04
    if (c.eax < c.ecx) goto loc_00298FA2;  // 00298FB1 jb 0x00298FA2
    c.edx = R32(c.esp + 0xA0u);  // 00298FB3 mov edx, [esp+0xA0]
loc_00298FBA:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00298FBA or eax, 0xFFFFFFFF
loc_00298FBD:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00298FBD movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_00298FF5;  // 00298FC3 jz 0x00298FF5
    c.ecx = R32(c.edi);  // 00298FC5 mov ecx, [edi]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 00298FC7 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_00298FF5;  // 00298FCE jz 0x00298FF5
    c.esi = R32(c.esi + 0x20u);  // 00298FD0 mov esi, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 00298FD3 movzx eax, ax
    c.eax = R32(c.esi + c.eax * 4);  // 00298FD6 mov eax, [esi+eax*4]
    c.eax = R32(c.eax + 0x8u);  // 00298FD9 mov eax, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 00298FDC movzx ecx, cx
    c.eax = c.eax + c.ecx * 4;  // 00298FDF lea eax, [eax+ecx*4]
    if (c.eax == 0) goto loc_00298FF5;  // 00298FE4 jz 0x00298FF5
    LoadSS(c, 0, R32(c.eax));  // 00298FE6 movss xmm0, dword ptr [eax]
    goto loc_00298FF8;  // 00298FEA jmp 0x00298FF8
loc_00298FEC:
    c.edx = R32(c.esp + 0xA0u);  // 00298FEC mov edx, [esp+0xA0]
    goto loc_00298FBD;  // 00298FF3 jmp 0x00298FBD
loc_00298FF5:
    c.xmm[0] = c.xmm[2];  // 00298FF5 movaps xmm0, xmm2
loc_00298FF8:
    c.eax = R32(c.esp + 0x18u);  // 00298FF8 mov eax, [esp+0x18]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 00298FFF jnl 0x0029900B
        W32(c.esp + c.eax * 4 + 0x1Cu, c.xmm[0].u[0]);  // 00299001 movss [esp+eax*4+0x1C], xmm0
        W32(c.esp + 0x18u, R32(c.esp + 0x18u) + 1u);  // 00299007 inc [esp+0x18]
    }
    c.eax = R32(c.esp + 0x10u);  // 0029900B mov eax, [esp+0x10]
    c.ebx = c.ebx + 0x4u;  // 0029900F add ebx, 0x04
    c.eax = c.eax - 1u;  // 00299012 dec eax
    ua = c.eax;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00299013 addss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00299017 movaps xmm1, xmm0
    W32(c.esp + 0x10u, c.eax);  // 0029901A mov [esp+0x10], eax
    if (ua != 0) goto loc_00298F90;  // 0029901E jnz 0x00298F90
    c.edi = Pop(c);  // 00299024 pop edi
    c.esi = Pop(c);  // 00299025 pop esi
    c.ebp = Pop(c);  // 00299026 pop ebp
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00299027 movss [esp+0x08], xmm1
    c.ebx = Pop(c);  // 0029902D pop ebx
loc_0029902E:
    c.eax = R32(0x8D5A70u);  // 0029902E mov eax, [0x008D5A70]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00299033 imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 00299039 add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 0029903E mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00299043 shr eax, 0x11
    ua = c.eax;
    W32(c.esp, c.eax);  // 00299048 mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0029904B fild [esp]
    if (int32_t(ua) < 0) {  // 0029904E jnl 0x00299056
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00299050 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp);  // 00299056 fstp [esp]
    c.ecx = R32(c.edx);  // 00299059 mov ecx, [edx]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0029905B fld [esp+0x04]
    c.eax = 0u;  // 0029905F xor eax, eax
    c.ecx = c.ecx - 1u;  // 00299061 dec ecx
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(0x83EAFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00299062 fsub [0x0083EAFC]
    c.xmm[0] = c.xmm[3];  // 00299068 movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029906B fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EBC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029906E fdiv [0x0083EBC8]
    { uint32_t ea = (uint32_t)(0x83EAFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00299074 fadd [0x0083EAFC]
    FstpF(c, c.esp + 0x4u);  // 0029907A fstp [esp+0x04]
    if (ua == 0) goto loc_002990AC;  // 0029907E jz 0x002990AC
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00299080 movss xmm1, dword ptr [esp+0x04]
loc_00299086:
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00299089 jb 0x0029909A
        LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0xCu));  // 0029908B movss xmm2, dword ptr [esp+eax*4+0x0C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00299091 addss xmm2, xmm0
        if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002990B8;  // 00299098 jnbe 0x002990B8
    }
    LoadSS(c, 2, R32(c.esp + c.eax * 4 + 0xCu));  // 0029909A movss xmm2, dword ptr [esp+eax*4+0x0C]
    c.eax = c.eax + 1u;  // 002990A0 inc eax
    ua = c.eax; ub = c.ecx;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002990A3 addss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002990A7 movaps xmm0, xmm2
    if (ua < ub) goto loc_00299086;  // 002990AA jb 0x00299086
loc_002990AC:
    c.eax = R32(c.edx);  // 002990AC mov eax, [edx]
    c.eax = R32(c.edx + c.eax * 4);  // 002990AE mov eax, [edx+eax*4]
    c.esp = c.esp + 0x8Cu;  // 002990B1 add esp, 0x8C
    return Ret(c);  // 002990B7 ret
loc_002990B8:
    c.eax = R32(c.edx + c.eax * 4 + 0x4u);  // 002990B8 mov eax, [edx+eax*4+0x04]
    c.esp = c.esp + 0x8Cu;  // 002990BC add esp, 0x8C
    return Ret(c);  // 002990C2 ret
}

// FxComponent_GetEntityOrigin (0029AF30)
// a component's (ecx) entity's origin (+0x140, four dwords) into out (eax); with no entity, from address 0x140
void FxComponent_GetEntityOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0xCu);  // 0029AF30 mov edx, [ecx+0x0C]
    c.ecx = c.edx;  // 0029AF33 mov ecx, edx
    Push(c, c.esi);  // 0029AF35 push esi
    c.ecx = c.ecx & 0xFFFu;  // 0029AF36 and ecx, 0xFFF
    c.esi = 0u;  // 0029AF3C xor esi, esi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0029AF5D;  // 0029AF44 jnl 0x0029AF5D
    Push(c, c.edi);  // 0029AF46 push edi
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 0029AF47 mov edi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0029AF4E shr edx, 0x0C
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 0029AF53 pop edi
    if (ua != ub) goto loc_0029AF5D;  // 0029AF54 jnz 0x0029AF5D
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 0029AF56 mov esi, [ecx*8+0x97A968]
loc_0029AF5D:
    c.esi = c.esi + 0x140u;  // 0029AF5D add esi, 0x140
    c.ecx = R32(c.esi);  // 0029AF63 mov ecx, [esi]
    c.edx = c.eax;  // 0029AF65 mov edx, eax
    W32(c.edx, c.ecx);  // 0029AF67 mov [edx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0029AF69 mov ecx, [esi+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0029AF6C mov [edx+0x04], ecx
    c.ecx = R32(c.esi + 0x8u);  // 0029AF6F mov ecx, [esi+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0029AF72 mov [edx+0x08], ecx
    c.ecx = R32(c.esi + 0xCu);  // 0029AF75 mov ecx, [esi+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0029AF78 mov [edx+0x0C], ecx
    c.esi = Pop(c);  // 0029AF7B pop esi
    return Ret(c);  // 0029AF7C ret
}

// FxComponent_GetPosition (0029B0F0)
// a component's (edx) position into `out` (eax, 16 bytes): its parent's (+0x14) origin (+0x30), else its entity's
// (handle +0xc in the entity table 0x97a968) origin (+0x140) with x again in the fourth lane
void FxComponent_GetPosition(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0029B0F0 push ebp
    c.ebp = c.esp;  // 0029B0F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029B0F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0029B0F6 sub esp, 0x18
    c.ecx = R32(c.edx + 0x14u);  // 0029B0F9 mov ecx, [edx+0x14]
    ua = c.ecx;
    Push(c, c.esi);  // 0029B0FE push esi
    Push(c, c.edi);  // 0029B0FF push edi
    if (ua != 0) {  // 0029B100 jz 0x0029B123
        c.ecx = c.ecx + 0x30u;  // 0029B102 add ecx, 0x30
        c.esi = R32(c.ecx);  // 0029B105 mov esi, [ecx]
        c.edx = c.eax;  // 0029B107 mov edx, eax
        W32(c.edx, c.esi);  // 0029B109 mov [edx], esi
        c.esi = R32(c.ecx + 0x4u);  // 0029B10B mov esi, [ecx+0x04]
        W32(c.edx + 0x4u, c.esi);  // 0029B10E mov [edx+0x04], esi
        c.esi = R32(c.ecx + 0x8u);  // 0029B111 mov esi, [ecx+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0029B114 mov [edx+0x08], esi
        c.ecx = R32(c.ecx + 0xCu);  // 0029B117 mov ecx, [ecx+0x0C]
        W32(c.edx + 0xCu, c.ecx);  // 0029B11A mov [edx+0x0C], ecx
        c.edi = Pop(c);  // 0029B11D pop edi
        c.esi = Pop(c);  // 0029B11E pop esi
        c.esp = c.ebp;  // 0029B11F mov esp, ebp
        c.ebp = Pop(c);  // 0029B121 pop ebp
        return Ret(c);  // 0029B122 ret
    }
    c.edx = R32(c.edx + 0xCu);  // 0029B123 mov edx, [edx+0x0C]
    c.ecx = c.edx;  // 0029B126 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 0029B128 and ecx, 0xFFF
    c.esi = 0u;  // 0029B12E xor esi, esi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0029B14D;  // 0029B136 jnl 0x0029B14D
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 0029B138 mov edi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0029B13F shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0029B14D;  // 0029B144 jnz 0x0029B14D
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 0029B146 mov esi, [ecx*8+0x97A968]
loc_0029B14D:
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 0029B14D movss xmm0, dword ptr [esi+0x140]
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 0029B155 movss xmm1, dword ptr [esi+0x144]
    LoadSS(c, 2, R32(c.esi + 0x148u));  // 0029B15D movss xmm2, dword ptr [esi+0x148]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029B165 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0029B16B movss [esp+0x18], xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0029B171 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0029B177 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029B17D movaps xmm0, [esp+0x10]
    c.edi = Pop(c);  // 0029B182 pop edi
    M128(c.eax) = c.xmm[0];  // 0029B183 movaps [eax], xmm0
    c.esi = Pop(c);  // 0029B186 pop esi
    c.esp = c.ebp;  // 0029B187 mov esp, ebp
    c.ebp = Pop(c);  // 0029B189 pop ebp
    return Ret(c);  // 0029B18A ret
}

// FX_LimitSoundComponents (0029B680)
// FX_LimitSoundComponents: among the lists (a count, then component lists) the playing sound components (+0x2a bit
// 2) of one alias (+4) on one entity are counted; at the limit or over it the one of highest priority (+0x28, the
// first found on a tie) is stopped (+0x10) and removed. eax the count
void FX_LimitSoundComponents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 0029B680 sub esp, 0x24
    Push(c, c.ebx);  // 0029B683 push ebx
    Push(c, c.ebp);  // 0029B684 push ebp
    Push(c, c.esi);  // 0029B685 push esi
    c.esi = R32(c.esp + 0x34u);  // 0029B686 mov esi, [esp+0x34]
    c.edx = R32(c.esi);  // 0029B68A mov edx, [esi]
    c.eax = 0u;  // 0029B68C xor eax, eax
    c.ebx = 0u;  // 0029B68E xor ebx, ebx
    c.ecx = 0u;  // 0029B690 xor ecx, ecx
    c.ebp = 0u;  // 0029B692 xor ebp, ebp
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0029B696 mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.ebx);  // 0029B69A mov [esp+0x18], ebx
    W32(c.esp + 0x20u, c.eax);  // 0029B69E mov [esp+0x20], eax
    W32(c.esp + 0x14u, c.eax);  // 0029B6A2 mov [esp+0x14], eax
    W8(c.esp + 0xFu, uint8_t((c.ebx & 0xFF)));  // 0029B6A6 mov byte ptr [esp+0x0F], bl
    W32(c.esp + 0x2Cu, c.edx);  // 0029B6AA mov [esp+0x2C], edx
    if (ua <= ub) goto loc_0029B7E4;  // 0029B6AE jbe 0x0029B7E4
    c.eax = c.esi + 0x4u;  // 0029B6B4 lea eax, [esi+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0029B6B7 mov [esp+0x1C], eax
    Push(c, c.edi);  // 0029B6BB push edi
    // 0029B6BC lea esp, [esp] (filler)
loc_0029B6C0:
    c.edx = R32(c.esp + 0x20u);  // 0029B6C0 mov edx, [esp+0x20]
    c.eax = R32(c.edx);  // 0029B6C4 mov eax, [edx]
    c.edx = R32(c.eax);  // 0029B6C6 mov edx, [eax]
    c.edi = 0u;  // 0029B6C8 xor edi, edi
    ua = c.edx;
    W32(c.esp + 0x2Cu, c.edx);  // 0029B6CC mov [esp+0x2C], edx
    if (int32_t(ua) == 0) goto loc_0029B78A;  // 0029B6D0 jbe 0x0029B78A
    c.eax = c.eax + 0x4u;  // 0029B6D6 add eax, 0x04
    W32(c.esp + 0x28u, c.eax);  // 0029B6D9 mov [esp+0x28], eax
    // 0029B6DD lea ecx, [ecx] (filler)
loc_0029B6E0:
    c.eax = R32(c.eax);  // 0029B6E0 mov eax, [eax]
    if (c.eax == 0) goto loc_0029B76A;  // 0029B6E4 jz 0x0029B76A
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x2Au)));  // 0029B6EA mov dl, byte ptr [eax+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 0029B6ED shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0029B76A;  // 0029B6F3 jz 0x0029B76A
    c.esi = R32(c.eax + 0xCu);  // 0029B6F5 mov esi, [eax+0x0C]
    c.edx = c.esi;  // 0029B6F8 mov edx, esi
    c.edx = c.edx & 0xFFFu;  // 0029B6FA and edx, 0xFFF
    c.ebx = 0u;  // 0029B700 xor ebx, ebx
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_0029B71D;  // 0029B708 jnl 0x0029B71D
    c.esi = c.esi >> 12u;  // 0029B70A shr esi, 0x0C
    if (c.esi != R32(c.edx * 8 + 0x97A96Cu)) goto loc_0029B71D;  // 0029B714 jnz 0x0029B71D
    c.ebx = R32(c.edx * 8 + 0x97A968u);  // 0029B716 mov ebx, [edx*8+0x97A968]
loc_0029B71D:
    if (R32(c.esp + 0x40u) != c.ebx) goto loc_0029B76A;  // 0029B721 jnz 0x0029B76A
    c.edx = R32(c.esp + 0x3Cu);  // 0029B723 mov edx, [esp+0x3C]
    if (c.edx != R32(c.eax + 0x4u)) goto loc_0029B76A;  // 0029B72A jnz 0x0029B76A
    c.edx = R32(c.esp + 0x14u);  // 0029B72C mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x44u);  // 0029B730 mov esi, [esp+0x44]
    c.edx = c.edx + 1u;  // 0029B734 inc edx
    ua = c.edx; ub = c.esi;
    W32(c.esp + 0x14u, c.edx);  // 0029B737 mov [esp+0x14], edx
    if (int32_t(ua) >= int32_t(ub)) {  // 0029B73B jl 0x0029B742
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 0029B73D mov byte ptr [esp+0x13], 0x01
    }
    if (c.ecx == 0) {  // 0029B744 jnz 0x0029B752
        c.ecx = c.eax;  // 0029B746 mov ecx, eax
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x28u)))));  // 0029B748 movsx eax, word ptr [eax+0x28]
        W32(c.esp + 0x18u, c.eax);  // 0029B74C mov [esp+0x18], eax
        goto loc_0029B762;  // 0029B750 jmp 0x0029B762
    }
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x28u)))));  // 0029B752 movsx edx, word ptr [eax+0x28]
    if (int32_t(c.edx) <= int32_t(R32(c.esp + 0x18u))) goto loc_0029B76A;  // 0029B75A jle 0x0029B76A
    c.ecx = c.eax;  // 0029B75C mov ecx, eax
    W32(c.esp + 0x18u, c.edx);  // 0029B75E mov [esp+0x18], edx
loc_0029B762:
    W32(c.esp + 0x1Cu, c.ebp);  // 0029B762 mov [esp+0x1C], ebp
    W32(c.esp + 0x24u, c.edi);  // 0029B766 mov [esp+0x24], edi
loc_0029B76A:
    c.eax = R32(c.esp + 0x28u);  // 0029B76A mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0029B76E mov edx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 0029B772 inc edi
    c.eax = c.eax + 0x4u;  // 0029B773 add eax, 0x04
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x28u, c.eax);  // 0029B778 mov [esp+0x28], eax
    if (ua < ub) goto loc_0029B6E0;  // 0029B77C jb 0x0029B6E0
    c.ebx = R32(c.esp + 0x1Cu);  // 0029B782 mov ebx, [esp+0x1C]
    c.esi = R32(c.esp + 0x38u);  // 0029B786 mov esi, [esp+0x38]
loc_0029B78A:
    c.edx = R32(c.esp + 0x20u);  // 0029B78A mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x30u);  // 0029B78E mov eax, [esp+0x30]
    c.ebp = c.ebp + 1u;  // 0029B792 inc ebp
    c.edx = c.edx + 0x4u;  // 0029B793 add edx, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, c.edx);  // 0029B798 mov [esp+0x20], edx
    if (ua < ub) goto loc_0029B6C0;  // 0029B79C jb 0x0029B6C0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0029B7A2 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0029B7DF;  // 0029B7A8 jz 0x0029B7DF
    c.edx = R32(c.ecx);  // 0029B7AA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x10u), 0x0029B7AF);  // 0029B7AC call [edx+0x10]
    c.eax = R32(c.esi + c.ebx * 4 + 0x4u);  // 0029B7AF mov eax, [esi+ebx*4+0x04]
    c.edi = R32(c.esp + 0x24u);  // 0029B7B3 mov edi, [esp+0x24]
    c.ecx = R32(c.eax + c.edi * 4 + 0x4u);  // 0029B7B7 mov ecx, [eax+edi*4+0x04]
    if (c.ecx != 0) {  // 0029B7BD jz 0x0029B7C5
        c.edx = R32(c.ecx);  // 0029B7BF mov edx, [ecx]
        Push(c, 0x1u);  // 0029B7C1 push 0x01
        CallAt(c, R32(c.edx), 0x0029B7C5);  // 0029B7C3 call [edx]
    }
    c.eax = R32(c.esi + c.ebx * 4 + 0x4u);  // 0029B7C5 mov eax, [esi+ebx*4+0x04]
    c.ecx = R32(c.eax);  // 0029B7C9 mov ecx, [eax]
    c.edx = R32(c.eax + c.ecx * 4);  // 0029B7CB mov edx, [eax+ecx*4]
    W32(c.eax + c.edi * 4 + 0x4u, c.edx);  // 0029B7CE mov [eax+edi*4+0x04], edx
    c.eax = R32(c.esi + c.ebx * 4 + 0x4u);  // 0029B7D2 mov eax, [esi+ebx*4+0x04]
    c.ecx = R32(c.eax);  // 0029B7D6 mov ecx, [eax]
    if (c.ecx == 0) goto loc_0029B7DF;  // 0029B7DA jz 0x0029B7DF
    c.ecx = c.ecx - 1u;  // 0029B7DC dec ecx
    W32(c.eax, c.ecx);  // 0029B7DD mov [eax], ecx
loc_0029B7DF:
    c.eax = R32(c.esp + 0x14u);  // 0029B7DF mov eax, [esp+0x14]
    c.edi = Pop(c);  // 0029B7E3 pop edi
loc_0029B7E4:
    c.esi = Pop(c);  // 0029B7E4 pop esi
    c.ebp = Pop(c);  // 0029B7E5 pop ebp
    c.ebx = Pop(c);  // 0029B7E6 pop ebx
    c.esp = c.esp + 0x24u;  // 0029B7E7 add esp, 0x24
    return Ret(c, 0x10);  // 0029B7EA ret 0x10
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00298F50) { decomp::exact::ParamChoiceList_PickRandom(ctx); }
DECOMP_FUNC(0029AF30) { decomp::exact::FxComponent_GetEntityOrigin(ctx); }
DECOMP_FUNC(0029B0F0) { decomp::exact::FxComponent_GetPosition(ctx); }
DECOMP_FUNC(0029B680) { decomp::exact::FX_LimitSoundComponents(ctx); }
