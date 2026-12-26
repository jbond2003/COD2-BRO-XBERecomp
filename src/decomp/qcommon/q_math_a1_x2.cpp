// qcommon/q_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// VectorConstruct (00011240)
// VectorConstruct (array, element size, count, constructor; popped): the constructor run on each element in turn
// (ecx the element)
void VectorConstruct(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00011240 mov eax, [esp+0x0C]
    c.eax = c.eax - 1u;  // 00011244 dec eax
    if (int32_t(c.eax) < 0) goto loc_0001126D;  // 00011245 js 0x0001126D
    Push(c, c.ebx);  // 00011247 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00011248 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0001124C push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0001124D mov ebp, [esp+0x10]
    Push(c, c.esi);  // 00011251 push esi
    c.esi = R32(c.esp + 0x10u);  // 00011252 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00011256 push edi
    c.edi = c.eax + 0x1u;  // 00011257 lea edi, [eax+0x01]
    // 0001125A lea ebx, [ebx] (filler)
loc_00011260:
    c.ecx = c.esi;  // 00011260 mov ecx, esi
    CallAt(c, c.ebx, 0x00011264);  // 00011262 call ebx
    c.esi = c.esi + c.ebp;  // 00011264 add esi, ebp
    c.edi = c.edi - 1u;  // 00011266 dec edi
    if (c.edi != 0) goto loc_00011260;  // 00011267 jnz 0x00011260
    c.edi = Pop(c);  // 00011269 pop edi
    c.esi = Pop(c);  // 0001126A pop esi
    c.ebp = Pop(c);  // 0001126B pop ebp
    c.ebx = Pop(c);  // 0001126C pop ebx
loc_0001126D:
    return Ret(c, 0x10);  // 0001126D ret 0x10
}

// VectorDestruct (00011280)
// VectorDestruct (array, element size, count, destructor; popped): the destructor run on each element from the last
// to the first (ecx the element)
void VectorDestruct(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00011280 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 00011284 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00011285 mov ebx, [esp+0x0C]
    c.ecx = c.ebx;  // 00011289 mov ecx, ebx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 0001128B imul ecx, eax
    Push(c, c.esi);  // 0001128E push esi
    c.esi = R32(c.esp + 0xCu);  // 0001128F mov esi, [esp+0x0C]
    c.esi = c.esi + c.ecx;  // 00011293 add esi, ecx
    c.eax = c.eax - 1u;  // 00011295 dec eax
    if (int32_t(c.eax) < 0) goto loc_000112AC;  // 00011296 js 0x000112AC
    Push(c, c.ebp);  // 00011298 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00011299 mov ebp, [esp+0x1C]
    Push(c, c.edi);  // 0001129D push edi
    c.edi = c.eax + 0x1u;  // 0001129E lea edi, [eax+0x01]
loc_000112A1:
    c.esi = c.esi - c.ebx;  // 000112A1 sub esi, ebx
    c.ecx = c.esi;  // 000112A3 mov ecx, esi
    CallAt(c, c.ebp, 0x000112A7);  // 000112A5 call ebp
    c.edi = c.edi - 1u;  // 000112A7 dec edi
    if (c.edi != 0) goto loc_000112A1;  // 000112A8 jnz 0x000112A1
    c.edi = Pop(c);  // 000112AA pop edi
    c.ebp = Pop(c);  // 000112AB pop ebp
loc_000112AC:
    c.esi = Pop(c);  // 000112AC pop esi
    c.ebx = Pop(c);  // 000112AD pop ebx
    return Ret(c, 0x10);  // 000112AE ret 0x10
}

// ReturnEcx (00221190): ecx returned in eax (through the stack)
void ReturnEcx(X86Context& c) {
    Push(c, c.ecx);  // 00221190 push ecx
    c.eax = R32(c.esp);  // 00221191 mov eax, [esp]
    c.ecx = Pop(c);  // 00221194 pop ecx
    return Ret(c);  // 00221195 ret
}

// ClearWordReturn0 (00236690): the word at eax cleared, 0 returned (in: EAX)
void ClearWordReturn0(X86Context& c) {
    W32(c.eax, 0x0u);  // 00236690 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 00236696 xor eax, eax
    return Ret(c);  // 00236698 ret
}

// Clear20Bytes (00236800): the five words at eax set to zero (in: EAX)
void Clear20Bytes(X86Context& c) {
    c.ecx = 0u;  // 00236800 xor ecx, ecx
    W32(c.eax, c.ecx);  // 00236802 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 00236804 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 00236807 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0023680A mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0023680D mov [eax+0x10], ecx
    return Ret(c);  // 00236810 ret
}

// VectorNormalizeFast (00297670): the vector at eax scaled by its fast inverse square root (0x5F3759DF, one Newton
// step) (in: EAX)
void VectorNormalizeFast(X86Context& c) {
    Push(c, c.ecx);  // 00297670 push ecx
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00297671 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00297676 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 0029767B movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0029767F mulss xmm0, xmm0
    c.xmm[3] = c.xmm[2];  // 00297683 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00297686 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0029768A addss xmm0, xmm3
    c.xmm[2] = c.xmm[1];  // 0029768E movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00297691 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00297695 addss xmm0, xmm2
    W32(c.esp, c.xmm[0].u[0]);  // 00297699 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 0029769E mov ecx, [esp]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 002976A1 sar ecx, 0x01
    c.edx = 0x5F3759DFu;  // 002976A3 mov edx, 0x5F3759DF
    c.edx = c.edx - c.ecx;  // 002976A8 sub edx, ecx
    c.xmm[1] = c.xmm[0];  // 002976AA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 002976AD mulss xmm1, [0x0083EB24]
    LoadSS(c, 0, R32(0x83EAF4u));  // 002976B5 movss xmm0, dword ptr [0x0083EAF4]
    W32(c.esp, c.edx);  // 002976BD mov [esp], edx
    LoadSS(c, 2, R32(c.esp));  // 002976C0 movss xmm2, dword ptr [esp]
    c.xmm[3] = c.xmm[2];  // 002976C5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002976C8 mulss xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002976CC mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.eax));  // 002976D0 movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002976D4 subss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002976D8 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002976DC mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 002976E0 movss [eax], xmm1
    c.xmm[1] = c.xmm[0];  // 002976E4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002976E7 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002976EC mulss xmm0, [eax+0x08]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002976F1 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002976F6 movss [eax+0x08], xmm0
    c.ecx = Pop(c);  // 002976FB pop ecx
    return Ret(c);  // 002976FC ret
}

// Vec3_Length (00297890): the length of the vector at eax: the sum of squares (SSE) through 0x33ACF4 (sqrt), on the
// x87 stack (in: EAX)
void Vec3_Length(X86Context& c) {
    Push(c, c.ecx);  // 00297890 push ecx
    LoadSS(c, 2, R32(c.eax));  // 00297891 movss xmm2, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00297895 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0029789A movss xmm0, dword ptr [eax+0x08]
    c.xmm[3] = c.xmm[2];  // 0029789F movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002978A2 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002978A6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002978A9 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002978AD movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002978B0 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002978B4 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002978B8 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 002978BC movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002978C1 fld [esp]
    CallAt(c, 0x0033ACF4, 0x002978C9);  // 002978C4 call 0x0033ACF4
    FstpF(c, c.esp);  // 002978C9 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002978CC fld [esp]
    c.ecx = Pop(c);  // 002978CF pop ecx
    return Ret(c);  // 002978D0 ret
}

// Math_AcosClamped (002978E0): the arc cosine (_CIacos, 0x1F0FF4, x87) of the argument, returned in xmm0; pi
// (0x83ED00) when above pi or below -pi (0x83ED48)
void Math_AcosClamped(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 002978E0 fld [esp+0x04]
    CallAt(c, 0x001F0FF4, 0x002978E9);  // 002978E4 call 0x001F0FF4
    FstpF(c, c.esp + 0x4u);  // 002978E9 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002978ED fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 002978F1 fstp [esp+0x04]
    x87_push(c, double(F(0x83ED00u)));  // 002978F5 fld [0x0083ED00]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002978FB fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002978FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00297901 fstp st0
    if (!(da > db)) {  // 00297903 jnbe 0x00297918
        LoadSS(c, 1, R32(0x83ED48u));  // 00297905 movss xmm1, dword ptr [0x0083ED48]
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 0029790D movss xmm0, dword ptr [esp+0x04]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00297920;  // 00297916 jbe 0x00297920
    }
    LoadSS(c, 0, R32(0x83ED00u));  // 00297918 movss xmm0, dword ptr [0x0083ED00]
loc_00297920:
    return Ret(c);  // 00297920 ret
}

// Clear16BytesB (002B8440): the four words at eax set to zero (in: EAX)
void Clear16BytesB(X86Context& c) {
    c.ecx = 0u;  // 002B8440 xor ecx, ecx
    W32(c.eax, c.ecx);  // 002B8442 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 002B8444 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002B8447 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 002B844A mov [eax+0x0C], ecx
    return Ret(c);  // 002B844D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011240) { decomp::exact::VectorConstruct(ctx); }
DECOMP_FUNC(00011280) { decomp::exact::VectorDestruct(ctx); }
DECOMP_FUNC(00221190) { decomp::exact::ReturnEcx(ctx); }
DECOMP_FUNC(00236690) { decomp::exact::ClearWordReturn0(ctx); }
DECOMP_FUNC(00236800) { decomp::exact::Clear20Bytes(ctx); }
DECOMP_FUNC(00297670) { decomp::exact::VectorNormalizeFast(ctx); }
DECOMP_FUNC(00297890) { decomp::exact::Vec3_Length(ctx); }
DECOMP_FUNC(002978E0) { decomp::exact::Math_AcosClamped(ctx); }
DECOMP_FUNC(002B8440) { decomp::exact::Clear16BytesB(ctx); }
