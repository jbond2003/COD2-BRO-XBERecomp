// game / bg_pmove, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// PM_ViewHeightAdjust (002ED090): the player's view height moved to the stance's (stand, crouch, prone) over its lerp time along a curve (PM_EvalLerpCurve), and the forward push the prone moves give (PM_StepSlideMove)
void PM_ViewHeightAdjust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x24u;  // 002ED090 sub esp, 0x24
    Push(c, c.ebp);  // 002ED093 push ebp
    c.ebp = R32(0x92EFF4u);  // 002ED094 mov ebp, [0x0092EFF4]
    c.ecx = R32(c.ebp);  // 002ED09A mov ecx, [ebp]
    c.edx = R32(c.ecx + 0xA8u);  // 002ED09D mov edx, [ecx+0xA8]
    Push(c, c.esi);  // 002ED0A3 push esi
    c.esi = 0u;  // 002ED0A4 xor esi, esi
    if (c.edx == c.esi) goto loc_002ED63A;  // 002ED0A8 jz 0x002ED63A
    LoadSS(c, 0, R32(c.ecx + 0xACu));  // 002ED0AE movss xmm0, dword ptr [ecx+0xAC]
    c.xmm[3] = X86Xmm{};  // 002ED0B6 xorps xmm3, xmm3
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002ED0BC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ED63A;  // 002ED0C0 jnp 0x002ED63A
    LoadSS(c, 1, R32(c.ecx + 0xACu));  // 002ED0C6 movss xmm1, dword ptr [ecx+0xAC]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002ED0CE cvtsi2ss xmm0, edx
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002ED0D5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002ED0D9 jp 0x002ED0E7
        if (R32(c.ecx + 0xB0u) == c.esi) goto loc_002ED48C;  // 002ED0E1 jz 0x002ED48C
    }
    ua = c.edx; ub = R32(c.ecx + 0x420u);
    W32(c.esp + 0xCu, c.esi);  // 002ED0ED mov [esp+0x0C], esi
    if (ua == ub) goto loc_002ED1AD;  // 002ED0F1 jz 0x002ED1AD
    if (c.edx == R32(c.ecx + 0x424u)) goto loc_002ED1AD;  // 002ED0FD jz 0x002ED1AD
    if (c.edx == R32(c.ecx + 0x428u)) goto loc_002ED1AD;  // 002ED109 jz 0x002ED1AD
    W32(c.ecx + 0xB0u, c.esi);  // 002ED10F mov [ecx+0xB0], esi
    c.eax = R32(c.ebp);  // 002ED115 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xA8u)));  // 002ED118 cvtsi2ss xmm0, [eax+0xA8]
    fa = c.xmm[0].f[0]; fb = F(c.eax + 0xACu);
    LoadSS(c, 0, R32(0x95FFA4u));  // 002ED127 movss xmm0, dword ptr [0x0095FFA4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB60u));  // 002ED12F mulss xmm0, [0x0083EB60]
    if (fa > fb) {  // 002ED137 jbe 0x002ED173
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0xACu));  // 002ED139 addss xmm0, [eax+0xAC]
        W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 002ED141 movss [eax+0xAC], xmm0
        c.ebp = R32(c.ebp);  // 002ED149 mov ebp, [ebp]
        c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0xA8u)));  // 002ED14C cvtsi2ss xmm0, [ebp+0xA8]
        LoadSS(c, 1, R32(c.ebp + 0xACu));  // 002ED154 movss xmm1, dword ptr [ebp+0xAC]
        if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002ED48C;  // 002ED15F jb 0x002ED48C
        c.esi = Pop(c);  // 002ED165 pop esi
        W32(c.ebp + 0xACu, c.xmm[0].u[0]);  // 002ED166 movss [ebp+0xAC], xmm0
        c.ebp = Pop(c);  // 002ED16E pop ebp
        c.esp = c.esp + 0x24u;  // 002ED16F add esp, 0x24
        return Ret(c);  // 002ED172 ret
    }
    LoadSS(c, 1, R32(c.eax + 0xACu));  // 002ED173 movss xmm1, dword ptr [eax+0xAC]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002ED17B subss xmm1, xmm0
    W32(c.eax + 0xACu, c.xmm[1].u[0]);  // 002ED17F movss [eax+0xAC], xmm1
    c.ebp = R32(c.ebp);  // 002ED187 mov ebp, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0xA8u)));  // 002ED18A cvtsi2ss xmm0, [ebp+0xA8]
    if (!(c.xmm[0].f[0] >= F(c.ebp + 0xACu))) goto loc_002ED48C;  // 002ED199 jb 0x002ED48C
    c.esi = Pop(c);  // 002ED19F pop esi
    W32(c.ebp + 0xACu, c.xmm[0].u[0]);  // 002ED1A0 movss [ebp+0xAC], xmm0
    c.ebp = Pop(c);  // 002ED1A8 pop ebp
    c.esp = c.esp + 0x24u;  // 002ED1A9 add esp, 0x24
    return Ret(c);  // 002ED1AC ret
loc_002ED1AD:
    c.edx = R32(c.ecx + 0xB0u);  // 002ED1AD mov edx, [ecx+0xB0]
    ua = c.edx; ub = c.esi;
    Push(c, c.ebx);  // 002ED1B5 push ebx
    Push(c, c.edi);  // 002ED1B6 push edi
    if (ua == ub) goto loc_002ED3AC;  // 002ED1B7 jz 0x002ED3AC
    c.ebx = R32(c.ecx + 0xB8u);  // 002ED1BD mov ebx, [ecx+0xB8]
    c.edi = R32(c.ecx + 0xB4u);  // 002ED1C3 mov edi, [ecx+0xB4]
    Push(c, c.ebx);  // 002ED1C9 push ebx
    c.eax = c.edi;  // 002ED1CA mov eax, edi
    CallAt(c, 0x002AD680, 0x002ED1D1);  // 002ED1CC call 0x002AD680
    c.esi = c.eax;  // 002ED1D1 mov esi, eax
    c.eax = R32(c.ebp + 0x4u);  // 002ED1D3 mov eax, [ebp+0x04]
    c.eax = c.eax - c.edx;  // 002ED1D6 sub eax, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x64u));  // 002ED1D8 imul eax, eax, 0x64
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002ED1DB cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x2ED1DC, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2ED1DC, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2ED1DC, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002ED1DC idiv esi
    c.esi = 0u;  // 002ED1DE xor esi, esi
    c.esp = c.esp + 0x4u;  // 002ED1E0 add esp, 0x04
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 002ED1E5 mov [esp+0x14], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002ED200;  // 002ED1E9 jnl 0x002ED200
    W32(c.esp + 0x14u, c.esi);  // 002ED1EB mov [esp+0x14], esi
    c.eax = c.esi;  // 002ED1EF mov eax, esi
loc_002ED1F1:
    if (c.edi != R32(c.ecx + 0x420u)) goto loc_002ED236;  // 002ED1F7 jnz 0x002ED236
    c.edi = 0x8D2270u;  // 002ED1F9 mov edi, 0x8D2270
    goto loc_002ED279;  // 002ED1FE jmp 0x002ED279
loc_002ED200:
    ua = c.eax; ub = 0x64u;
    if (int32_t(ua) > int32_t(ub)) {  // 002ED203 jle 0x002ED20F
        W32(c.esp + 0x14u, 0x64u);  // 002ED205 mov dword ptr [esp+0x14], 0x64
        goto loc_002ED211;  // 002ED20D jmp 0x002ED211
    }
    if (ua != ub) goto loc_002ED1F1;  // 002ED20F jnz 0x002ED1F1
loc_002ED211:
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 002ED211 cvtsi2ss xmm0, edi
    W32(c.ecx + 0xACu, c.xmm[0].u[0]);  // 002ED215 movss [ecx+0xAC], xmm0
    c.eax = R32(c.ebp);  // 002ED21D mov eax, [ebp]
    W32(c.eax + 0xB0u, c.esi);  // 002ED220 mov [eax+0xB0], esi
    c.ecx = R32(c.ebp);  // 002ED226 mov ecx, [ebp]
    W32(c.ecx + 0xBCu, c.xmm[3].u[0]);  // 002ED229 movss [ecx+0xBC], xmm3
    goto loc_002ED3AC;  // 002ED231 jmp 0x002ED3AC
loc_002ED236:
    if (c.edi == R32(c.ecx + 0x424u)) {  // 002ED23C jnz 0x002ED274
        ua = c.ebx; ub = c.esi;
        c.ebx = c.esp + 0x10u;  // 002ED240 lea ebx, [esp+0x10]
        if (ua != ub) {  // 002ED244 jz 0x002ED25D
            c.edi = 0x8D2190u;  // 002ED246 mov edi, 0x8D2190
            CallAt(c, 0x002AD5E0, 0x002ED250);  // 002ED24B call 0x002AD5E0
            c.eax = R32(c.ebp);  // 002ED250 mov eax, [ebp]
            W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 002ED253 movss [eax+0xAC], xmm0
            goto loc_002ED28D;  // 002ED25B jmp 0x002ED28D
        }
        c.edi = 0x8D2318u;  // 002ED25D mov edi, 0x8D2318
        CallAt(c, 0x002AD5E0, 0x002ED267);  // 002ED262 call 0x002AD5E0
        c.ecx = R32(c.ebp);  // 002ED267 mov ecx, [ebp]
        W32(c.ecx + 0xACu, c.xmm[0].u[0]);  // 002ED26A movss [ecx+0xAC], xmm0
        goto loc_002ED28D;  // 002ED272 jmp 0x002ED28D
    }
    c.edi = 0x8D2200u;  // 002ED274 mov edi, 0x8D2200
loc_002ED279:
    c.ebx = c.esp + 0x10u;  // 002ED279 lea ebx, [esp+0x10]
    CallAt(c, 0x002AD5E0, 0x002ED282);  // 002ED27D call 0x002AD5E0
    c.edx = R32(c.ebp);  // 002ED282 mov edx, [ebp]
    W32(c.edx + 0xACu, c.xmm[0].u[0]);  // 002ED285 movss [edx+0xAC], xmm0
loc_002ED28D:
    c.edi = R32(c.ebp);  // 002ED28D mov edi, [ebp]
    x87_push(c, double(F(c.edi + 0xBCu)));  // 002ED290 fld [edi+0xBC]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ED296 fsub [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002ED29A fabs
    x87_push(c, double(F(0x83EDC8u)));  // 002ED29C fld [0x0083EDC8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002ED2A2 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ED2A4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ED2A6 fstp st0
    if (!(da > db)) goto loc_002ED3AC;  // 002ED2A8 jbe 0x002ED3AC
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 002ED2AE movss xmm0, dword ptr [edi+0x10]
    ua = R32(c.edi + 0x60u); ub = c.esi;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002ED2B6 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 002ED2BC movss xmm0, dword ptr [edi+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002ED2C1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002ED2C7 movss xmm0, dword ptr [edi+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002ED2CC movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002ED2D2 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xBCu);  // 002ED2D8 subss xmm0, [edi+0xBC]
    if (ua == ub) {  // 002ED2E0 jnz 0x002ED2EA
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002ED2E2 mulss xmm0, [0x0083EB24]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x95FFA4u);  // 002ED2EA divss xmm0, [0x0095FFA4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002ED2F2 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x95FF80u));  // 002ED2F8 movss xmm0, dword ptr [0x0095FF80]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002ED300 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x95FF84u));  // 002ED306 movss xmm0, dword ptr [0x0095FF84]
    c.esi = c.esp + 0x1Cu;  // 002ED30E lea esi, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002ED312 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 002ED318 movss [esp+0x24], xmm3
    CallAt(c, 0x00297770, 0x002ED323);  // 002ED31E call 0x00297770
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002ED323 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002ED329 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED32F mulss xmm1, xmm0
    W32(c.edi + 0x10u, c.xmm[1].u[0]);  // 002ED333 movss [edi+0x10], xmm1
    c.eax = R32(c.ebp);  // 002ED338 mov eax, [ebp]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002ED33B movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED341 mulss xmm1, xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002ED345 movss [eax+0x14], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002ED34A movss xmm1, dword ptr [esp+0x24]
    c.ecx = R32(c.ebp);  // 002ED350 mov ecx, [ebp]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED353 mulss xmm1, xmm0
    Push(c, 0x1u);  // 002ED357 push 0x01
    W32(c.ecx + 0x18u, c.xmm[1].u[0]);  // 002ED359 movss [ecx+0x18], xmm1
    CallAt(c, 0x002EC330, 0x002ED363);  // 002ED35E call 0x002EC330
    c.ebp = R32(0x92EFF4u);  // 002ED363 mov ebp, [0x0092EFF4]
    c.edx = R32(c.ebp);  // 002ED369 mov edx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002ED36C movss xmm0, dword ptr [esp+0x2C]
    c.xmm[3] = X86Xmm{};  // 002ED372 xorps xmm3, xmm3
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002ED375 movss [edx+0x10], xmm0
    c.eax = R32(c.ebp);  // 002ED37A mov eax, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002ED37D movss xmm0, dword ptr [esp+0x30]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002ED383 movss [eax+0x14], xmm0
    c.ecx = R32(c.ebp);  // 002ED388 mov ecx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002ED38B movss xmm0, dword ptr [esp+0x34]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 002ED391 movss [ecx+0x18], xmm0
    c.edx = R32(c.ebp);  // 002ED396 mov edx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002ED399 movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x4u;  // 002ED39F add esp, 0x04
    W32(c.edx + 0xBCu, c.xmm[0].u[0]);  // 002ED3A2 movss [edx+0xBC], xmm0
    c.esi = 0u;  // 002ED3AA xor esi, esi
loc_002ED3AC:
    c.ecx = R32(c.ebp);  // 002ED3AC mov ecx, [ebp]
    if (R32(c.ecx + 0xB0u) == c.esi) goto loc_002ED534;  // 002ED3B5 jz 0x002ED534
    c.eax = R32(c.ecx + 0xA8u);  // 002ED3BB mov eax, [ecx+0xA8]
    c.edx = R32(c.ecx + 0xB4u);  // 002ED3C1 mov edx, [ecx+0xB4]
    if (c.eax == c.edx) goto loc_002ED48A;  // 002ED3C9 jz 0x002ED48A
    if (int32_t(c.eax) < int32_t(c.edx)) {  // 002ED3CF jnl 0x002ED3D9
        if (R32(c.ecx + 0xB8u) == c.esi) goto loc_002ED3ED;  // 002ED3D7 jz 0x002ED3ED
    }
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002ED48A;  // 002ED3DB jle 0x002ED48A
    if (R32(c.ecx + 0xB8u) == c.esi) goto loc_002ED48A;  // 002ED3E7 jz 0x002ED48A
loc_002ED3ED:
    c.edi = R32(c.ecx + 0xB8u);  // 002ED3ED mov edi, [ecx+0xB8]
    c.ebx = R32(c.esp + 0x14u);  // 002ED3F3 mov ebx, [esp+0x14]
    c.edi = c.edi ^ 0x1u;  // 002ED3F7 xor edi, 0x01
    W32(c.ecx + 0xB8u, c.edi);  // 002ED3FA mov [ecx+0xB8], edi
    c.eax = R32(c.ebp);  // 002ED400 mov eax, [ebp]
    c.ecx = R32(c.eax + 0xB8u);  // 002ED403 mov ecx, [eax+0xB8]
    c.edx = 0x64u;  // 002ED409 mov edx, 0x64
    c.edx = c.edx - c.ebx;  // 002ED40E sub edx, ebx
    ua = c.ecx; ub = c.esi;
    c.ecx = R32(c.eax + 0xB4u);  // 002ED412 mov ecx, [eax+0xB4]
    if (ua != ub) {  // 002ED418 jz 0x002ED43A
        if (c.ecx == R32(c.eax + 0x428u)) {  // 002ED420 jnz 0x002ED42A
            c.ecx = R32(c.eax + 0x424u);  // 002ED422 mov ecx, [eax+0x424]
            goto loc_002ED458;  // 002ED428 jmp 0x002ED458
        }
        if (c.ecx != R32(c.eax + 0x424u)) goto loc_002ED45E;  // 002ED430 jnz 0x002ED45E
        c.ecx = R32(c.eax + 0x420u);  // 002ED432 mov ecx, [eax+0x420]
        goto loc_002ED458;  // 002ED438 jmp 0x002ED458
    }
    if (c.ecx == R32(c.eax + 0x420u)) {  // 002ED440 jnz 0x002ED44A
        c.ecx = R32(c.eax + 0x424u);  // 002ED442 mov ecx, [eax+0x424]
        goto loc_002ED458;  // 002ED448 jmp 0x002ED458
    }
    if (c.ecx != R32(c.eax + 0x424u)) goto loc_002ED45E;  // 002ED450 jnz 0x002ED45E
    c.ecx = R32(c.eax + 0x428u);  // 002ED452 mov ecx, [eax+0x428]
loc_002ED458:
    W32(c.eax + 0xB4u, c.ecx);  // 002ED458 mov [eax+0xB4], ecx
loc_002ED45E:
    if (c.edx != 0x64u) goto loc_002ED492;  // 002ED461 jnz 0x002ED492
    c.eax = R32(c.ebp);  // 002ED463 mov eax, [ebp]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xB4u)));  // 002ED466 cvtsi2ss xmm0, [eax+0xB4]
    W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 002ED46E movss [eax+0xAC], xmm0
    c.edx = R32(c.ebp);  // 002ED476 mov edx, [ebp]
    W32(c.edx + 0xB0u, c.esi);  // 002ED479 mov [edx+0xB0], esi
    c.eax = R32(c.ebp);  // 002ED47F mov eax, [ebp]
    W32(c.eax + 0xBCu, c.xmm[3].u[0]);  // 002ED482 movss [eax+0xBC], xmm3
loc_002ED48A:
    c.edi = Pop(c);  // 002ED48A pop edi
    c.ebx = Pop(c);  // 002ED48B pop ebx
loc_002ED48C:
    c.esi = Pop(c);  // 002ED48C pop esi
    c.ebp = Pop(c);  // 002ED48D pop ebp
    c.esp = c.esp + 0x24u;  // 002ED48E add esp, 0x24
    return Ret(c);  // 002ED491 ret
loc_002ED492:
    c.ecx = R32(c.ebp);  // 002ED492 mov ecx, [ebp]
    c.eax = R32(c.ecx + 0xB8u);  // 002ED495 mov eax, [ecx+0xB8]
    Push(c, c.eax);  // 002ED49B push eax
    c.eax = R32(c.ecx + 0xB4u);  // 002ED49C mov eax, [ecx+0xB4]
    CallAt(c, 0x002AD680, 0x002ED4A7);  // 002ED4A2 call 0x002AD680
    c.edi = R32(c.ebp + 0x4u);  // 002ED4A7 mov edi, [ebp+0x04]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ED4AA cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002ED4AE cvtsi2ss xmm1, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002ED4B2 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB94u));  // 002ED4B6 mulss xmm0, [0x0083EB94]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002ED4BE cvttss2si eax, xmm0
    c.edi = c.edi - c.eax;  // 002ED4C2 sub edi, eax
    W32(c.ecx + 0xB0u, c.edi);  // 002ED4C4 mov [ecx+0xB0], edi
    c.eax = R32(c.ebp);  // 002ED4CA mov eax, [ebp]
    c.ecx = R32(c.eax + 0xB4u);  // 002ED4CD mov ecx, [eax+0xB4]
    c.edi = R32(c.eax + 0x420u);  // 002ED4D3 mov edi, [eax+0x420]
    c.esp = c.esp + 0x4u;  // 002ED4D9 add esp, 0x04
    if (c.ecx == c.edi) {  // 002ED4DE jnz 0x002ED4E7
        c.edi = 0x8D2270u;  // 002ED4E0 mov edi, 0x8D2270
        goto loc_002ED510;  // 002ED4E5 jmp 0x002ED510
    }
    if (c.ecx == R32(c.eax + 0x424u)) {  // 002ED4ED jnz 0x002ED50B
        ua = R32(c.eax + 0xB8u); ub = c.esi;
        c.eax = c.edx;  // 002ED4F5 mov eax, edx
        c.ebx = c.esp + 0x10u;  // 002ED4F7 lea ebx, [esp+0x10]
        if (ua != ub) {  // 002ED4FB jz 0x002ED504
            c.edi = 0x8D2190u;  // 002ED4FD mov edi, 0x8D2190
            goto loc_002ED516;  // 002ED502 jmp 0x002ED516
        }
        c.edi = 0x8D2318u;  // 002ED504 mov edi, 0x8D2318
        goto loc_002ED516;  // 002ED509 jmp 0x002ED516
    }
    c.edi = 0x8D2200u;  // 002ED50B mov edi, 0x8D2200
loc_002ED510:
    c.eax = c.edx;  // 002ED510 mov eax, edx
    c.ebx = c.esp + 0x10u;  // 002ED512 lea ebx, [esp+0x10]
loc_002ED516:
    CallAt(c, 0x002AD5E0, 0x002ED51B);  // 002ED516 call 0x002AD5E0
    c.ecx = R32(c.ebp);  // 002ED51B mov ecx, [ebp]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002ED51E movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 002ED524 pop edi
    c.ebx = Pop(c);  // 002ED525 pop ebx
    c.esi = Pop(c);  // 002ED526 pop esi
    W32(c.ecx + 0xBCu, c.xmm[0].u[0]);  // 002ED527 movss [ecx+0xBC], xmm0
    c.ebp = Pop(c);  // 002ED52F pop ebp
    c.esp = c.esp + 0x24u;  // 002ED530 add esp, 0x24
    return Ret(c);  // 002ED533 ret
loc_002ED534:
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0xA8u)));  // 002ED534 cvtsi2ss xmm0, [ecx+0xA8]
    LoadSS(c, 1, R32(c.ecx + 0xACu));  // 002ED53C movss xmm1, dword ptr [ecx+0xAC]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002ED547 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ED48A;  // 002ED54B jnp 0x002ED48A
    c.edx = R32(c.ebp + 0x4u);  // 002ED551 mov edx, [ebp+0x04]
    W32(c.ecx + 0xB0u, c.edx);  // 002ED554 mov [ecx+0xB0], edx
    c.eax = R32(c.ebp);  // 002ED55A mov eax, [ebp]
    c.ecx = R32(c.eax + 0xA8u);  // 002ED55D mov ecx, [eax+0xA8]
    if (c.ecx != R32(c.eax + 0x420u)) goto loc_002ED5A3;  // 002ED569 jnz 0x002ED5A3
    W32(c.eax + 0xB8u, 0x1u);  // 002ED56B mov dword ptr [eax+0xB8], 0x01
    c.ebp = R32(c.ebp);  // 002ED575 mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x424u);  // 002ED578 mov eax, [ebp+0x424]
    LoadSS(c, 1, R32(c.ebp + 0xACu));  // 002ED57E movss xmm1, dword ptr [ebp+0xAC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ED586 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002ED595;  // 002ED58D jnbe 0x002ED595
    c.eax = R32(c.ebp + 0x420u);  // 002ED58F mov eax, [ebp+0x420]
loc_002ED595:
    c.edi = Pop(c);  // 002ED595 pop edi
    c.ebx = Pop(c);  // 002ED596 pop ebx
    c.esi = Pop(c);  // 002ED597 pop esi
    W32(c.ebp + 0xB4u, c.eax);  // 002ED598 mov [ebp+0xB4], eax
    c.ebp = Pop(c);  // 002ED59E pop ebp
    c.esp = c.esp + 0x24u;  // 002ED59F add esp, 0x24
    return Ret(c);  // 002ED5A2 ret
loc_002ED5A3:
    if (c.ecx == R32(c.eax + 0x424u)) {  // 002ED5A9 jnz 0x002ED5FA
        LoadSS(c, 1, R32(c.eax + 0xACu));  // 002ED5AB movss xmm1, dword ptr [eax+0xAC]
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002ED5B3 cvtsi2ss xmm0, ecx
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002ED5BA jbe 0x002ED5DD
            W32(c.eax + 0xB8u, 0x1u);  // 002ED5BC mov dword ptr [eax+0xB8], 0x01
            c.ebp = R32(c.ebp);  // 002ED5C6 mov ebp, [ebp]
            c.ecx = R32(c.ebp + 0x424u);  // 002ED5C9 mov ecx, [ebp+0x424]
            c.edi = Pop(c);  // 002ED5CF pop edi
            c.ebx = Pop(c);  // 002ED5D0 pop ebx
            c.esi = Pop(c);  // 002ED5D1 pop esi
            W32(c.ebp + 0xB4u, c.ecx);  // 002ED5D2 mov [ebp+0xB4], ecx
            c.ebp = Pop(c);  // 002ED5D8 pop ebp
            c.esp = c.esp + 0x24u;  // 002ED5D9 add esp, 0x24
            return Ret(c);  // 002ED5DC ret
        }
        W32(c.eax + 0xB8u, c.esi);  // 002ED5DD mov [eax+0xB8], esi
        c.ebp = R32(c.ebp);  // 002ED5E3 mov ebp, [ebp]
        c.ecx = R32(c.ebp + 0x424u);  // 002ED5E6 mov ecx, [ebp+0x424]
        c.edi = Pop(c);  // 002ED5EC pop edi
        c.ebx = Pop(c);  // 002ED5ED pop ebx
        c.esi = Pop(c);  // 002ED5EE pop esi
        W32(c.ebp + 0xB4u, c.ecx);  // 002ED5EF mov [ebp+0xB4], ecx
        c.ebp = Pop(c);  // 002ED5F5 pop ebp
        c.esp = c.esp + 0x24u;  // 002ED5F6 add esp, 0x24
        return Ret(c);  // 002ED5F9 ret
    }
    if (c.ecx != R32(c.eax + 0x428u)) goto loc_002ED48A;  // 002ED600 jnz 0x002ED48A
    W32(c.eax + 0xB8u, c.esi);  // 002ED606 mov [eax+0xB8], esi
    c.ebp = R32(c.ebp);  // 002ED60C mov ebp, [ebp]
    c.eax = R32(c.ebp + 0x424u);  // 002ED60F mov eax, [ebp+0x424]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ED615 cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.ebp + 0xACu)) goto loc_002ED595;  // 002ED620 jnbe 0x002ED595
    c.edx = R32(c.ebp + 0x428u);  // 002ED626 mov edx, [ebp+0x428]
    c.edi = Pop(c);  // 002ED62C pop edi
    c.ebx = Pop(c);  // 002ED62D pop ebx
    c.esi = Pop(c);  // 002ED62E pop esi
    W32(c.ebp + 0xB4u, c.edx);  // 002ED62F mov [ebp+0xB4], edx
    c.ebp = Pop(c);  // 002ED635 pop ebp
    c.esp = c.esp + 0x24u;  // 002ED636 add esp, 0x24
    return Ret(c);  // 002ED639 ret
loc_002ED63A:
    c.esi = Pop(c);  // 002ED63A pop esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002ED63B cvtsi2ss xmm0, edx
    W32(c.ecx + 0xACu, c.xmm[0].u[0]);  // 002ED63F movss [ecx+0xAC], xmm0
    c.ebp = Pop(c);  // 002ED647 pop ebp
    c.esp = c.esp + 0x24u;  // 002ED648 add esp, 0x24
    return Ret(c);  // 002ED64B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002ED090) { decomp::PM_ViewHeightAdjust(ctx); }
