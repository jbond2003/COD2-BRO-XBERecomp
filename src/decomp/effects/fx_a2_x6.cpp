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

// DObj_GetOwnerPlacement (00284A80)
// DObj_GetOwnerPlacement: an entity's (eax) placement for its effects: with a pose (+0x88) its origin (+0x60) into
// origin (ecx) and an axis from its angles (+0x70) into axis (ebx): forward and up from AngleVectors (0x2a2af0: the
// angles and forward on the stack, right in edi, up in esi), the second row the right vector negated (0 - each);
// without one the refdef's origin and axis (0x972fd8, 0x972fe4)
void DObj_GetOwnerPlacement(X86Context& c) {
    c.eax = R32(c.eax + 0x88u);  // 00284A80 mov eax, [eax+0x88]
    c.esp = c.esp - 0xCu;  // 00284A86 sub esp, 0x0C
    if (c.eax != 0) {  // 00284A8B jz 0x00284AE4
        c.edx = R32(c.eax + 0x60u);  // 00284A8D mov edx, [eax+0x60]
        Push(c, c.esi);  // 00284A90 push esi
        W32(c.ecx, c.edx);  // 00284A91 mov [ecx], edx
        c.edx = R32(c.eax + 0x64u);  // 00284A93 mov edx, [eax+0x64]
        Push(c, c.edi);  // 00284A96 push edi
        W32(c.ecx + 0x4u, c.edx);  // 00284A97 mov [ecx+0x04], edx
        c.edx = R32(c.eax + 0x68u);  // 00284A9A mov edx, [eax+0x68]
        c.eax = c.eax + 0x70u;  // 00284A9D add eax, 0x70
        Push(c, c.ebx);  // 00284AA0 push ebx
        c.esi = c.ebx + 0x18u;  // 00284AA1 lea esi, [ebx+0x18]
        Push(c, c.eax);  // 00284AA4 push eax
        c.edi = c.esp + 0x10u;  // 00284AA5 lea edi, [esp+0x10]
        W32(c.ecx + 0x8u, c.edx);  // 00284AA9 mov [ecx+0x08], edx
        CallAt(c, 0x002A2AF0, 0x00284AB1);  // 00284AAC call 0x002A2AF0
        c.xmm[0] = X86Xmm{};  // 00284AB1 xorps xmm0, xmm0
        c.xmm[1] = c.xmm[0];  // 00284AB4 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 00284AB7 subss xmm1, [esp+0x10]
        c.esp = c.esp + 0x8u;  // 00284ABD add esp, 0x08
        W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 00284AC0 movss [ebx+0x0C], xmm1
        c.xmm[1] = c.xmm[0];  // 00284AC5 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 00284AC8 subss xmm1, [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00284ACE subss xmm0, [esp+0x10]
        c.edi = Pop(c);  // 00284AD4 pop edi
        W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 00284AD5 movss [ebx+0x10], xmm1
        W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 00284ADA movss [ebx+0x14], xmm0
        c.esi = Pop(c);  // 00284ADF pop esi
        c.esp = c.esp + 0xCu;  // 00284AE0 add esp, 0x0C
        return Ret(c);  // 00284AE3 ret
    }
    LoadSS(c, 0, R32(0x972FD8u));  // 00284AE4 movss xmm0, dword ptr [0x00972FD8]
    W32(c.ecx, c.xmm[0].u[0]);  // 00284AEC movss [ecx], xmm0
    LoadSS(c, 0, R32(0x972FDCu));  // 00284AF0 movss xmm0, dword ptr [0x00972FDC]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00284AF8 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(0x972FE0u));  // 00284AFD movss xmm0, dword ptr [0x00972FE0]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00284B05 movss [ecx+0x08], xmm0
    LoadSS(c, 0, R32(0x972FE4u));  // 00284B0A movss xmm0, dword ptr [0x00972FE4]
    W32(c.ebx, c.xmm[0].u[0]);  // 00284B12 movss [ebx], xmm0
    LoadSS(c, 0, R32(0x972FE8u));  // 00284B16 movss xmm0, dword ptr [0x00972FE8]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00284B1E movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(0x972FECu));  // 00284B23 movss xmm0, dword ptr [0x00972FEC]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00284B2B movss [ebx+0x08], xmm0
    LoadSS(c, 0, R32(0x972FF0u));  // 00284B30 movss xmm0, dword ptr [0x00972FF0]
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);  // 00284B38 movss [ebx+0x0C], xmm0
    LoadSS(c, 0, R32(0x972FF4u));  // 00284B3D movss xmm0, dword ptr [0x00972FF4]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 00284B45 movss [ebx+0x10], xmm0
    LoadSS(c, 0, R32(0x972FF8u));  // 00284B4A movss xmm0, dword ptr [0x00972FF8]
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 00284B52 movss [ebx+0x14], xmm0
    LoadSS(c, 0, R32(0x972FFCu));  // 00284B57 movss xmm0, dword ptr [0x00972FFC]
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 00284B5F movss [ebx+0x18], xmm0
    LoadSS(c, 0, R32(0x973000u));  // 00284B64 movss xmm0, dword ptr [0x00973000]
    W32(c.ebx + 0x1Cu, c.xmm[0].u[0]);  // 00284B6C movss [ebx+0x1C], xmm0
    LoadSS(c, 0, R32(0x973004u));  // 00284B71 movss xmm0, dword ptr [0x00973004]
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);  // 00284B79 movss [ebx+0x20], xmm0
    c.esp = c.esp + 0xCu;  // 00284B7E add esp, 0x0C
    return Ret(c);  // 00284B81 ret
}

// ParamChoice_GetFlags (002990D0)
// a parameter choice's (eax) flags: bits 1, 2, 4, 8 and 0x10 for parameters 0xd, 0xe, 0x12, 0x16 and 0x20 whose
// value (0x24940) is there and not 0
void ParamChoice_GetFlags(X86Context& c) {
    Push(c, c.ebx);  // 002990D0 push ebx
    Push(c, c.esi);  // 002990D1 push esi
    Push(c, c.edi);  // 002990D2 push edi
    c.edi = c.eax;  // 002990D3 mov edi, eax
    c.ebx = 0xDu;  // 002990D5 mov ebx, 0x0D
    c.esi = 0u;  // 002990DA xor esi, esi
    CallAt(c, 0x00024940, 0x002990E1);  // 002990DC call 0x00024940
    if (c.eax == 0) goto loc_002990EF;  // 002990E3 jz 0x002990EF
    if (R32(c.eax) == 0x0u) goto loc_002990EF;  // 002990E8 jz 0x002990EF
    c.esi = 0x1u;  // 002990EA mov esi, 0x01
loc_002990EF:
    c.ebx = 0xEu;  // 002990EF mov ebx, 0x0E
    CallAt(c, 0x00024940, 0x002990F9);  // 002990F4 call 0x00024940
    if (c.eax == 0) goto loc_00299105;  // 002990FB jz 0x00299105
    if (R32(c.eax) == 0x0u) goto loc_00299105;  // 00299100 jz 0x00299105
    c.esi = c.esi | 0x2u;  // 00299102 or esi, 0x02
loc_00299105:
    c.ebx = 0x12u;  // 00299105 mov ebx, 0x12
    CallAt(c, 0x00024940, 0x0029910F);  // 0029910A call 0x00024940
    if (c.eax == 0) goto loc_0029911B;  // 00299111 jz 0x0029911B
    if (R32(c.eax) == 0x0u) goto loc_0029911B;  // 00299116 jz 0x0029911B
    c.esi = c.esi | 0x4u;  // 00299118 or esi, 0x04
loc_0029911B:
    c.ebx = 0x16u;  // 0029911B mov ebx, 0x16
    CallAt(c, 0x00024940, 0x00299125);  // 00299120 call 0x00024940
    if (c.eax == 0) goto loc_00299131;  // 00299127 jz 0x00299131
    if (R32(c.eax) == 0x0u) goto loc_00299131;  // 0029912C jz 0x00299131
    c.esi = c.esi | 0x8u;  // 0029912E or esi, 0x08
loc_00299131:
    c.ebx = 0x20u;  // 00299131 mov ebx, 0x20
    CallAt(c, 0x00024940, 0x0029913B);  // 00299136 call 0x00024940
    if (c.eax == 0) goto loc_00299147;  // 0029913D jz 0x00299147
    if (R32(c.eax) == 0x0u) goto loc_00299147;  // 00299142 jz 0x00299147
    c.esi = c.esi | 0x10u;  // 00299144 or esi, 0x10
loc_00299147:
    c.edi = Pop(c);  // 00299147 pop edi
    c.eax = c.esi;  // 00299148 mov eax, esi
    c.esi = Pop(c);  // 0029914A pop esi
    c.ebx = Pop(c);  // 0029914B pop ebx
    return Ret(c);  // 0029914C ret
}

// ZoneAliasList_NextVariant (00299280)
// ZoneAliasList_NextVariant: the next variant of a name among the 99 zones of a list (eax, +4 on): the first zone
// whose hash table (0x231f0 with the zone's +8 and the key's address) finds the key gives an index (0 past +0x10) into
// its entries (+0x14); an entry with variants (+0 the count, +4 the values) gives its only value, or the next in turn
// (+8, wrapping), its value; 0 with none
void ZoneAliasList_NextVariant(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00299280 push ebx
    Push(c, c.esi);  // 00299281 push esi
    Push(c, c.edi);  // 00299282 push edi
    c.edi = c.eax;  // 00299283 mov edi, eax
    c.ebx = 0u;  // 00299285 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 00299287 add edi, 0x04
    // 0029928A lea ebx, [ebx] (filler)
loc_00299290:
    c.esi = R32(c.edi);  // 00299290 mov esi, [edi]
    if (c.esi == 0) goto loc_002992BB;  // 00299294 jz 0x002992BB
    c.eax = c.esp + 0x10u;  // 00299296 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0029929A push eax
    c.ecx = c.esi + 0x8u;  // 0029929B lea ecx, [esi+0x08]
    Push(c, c.ecx);  // 0029929E push ecx
    CallAt(c, 0x000231F0, 0x002992A4);  // 0029929F call 0x000231F0
    if (c.eax == 0) goto loc_002992BB;  // 002992A6 jz 0x002992BB
    c.eax = R32(c.eax);  // 002992A8 mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 002992AD jb 0x002992B1
        c.eax = 0u;  // 002992AF xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 002992B1 mov edx, [esi+0x14]
    c.ecx = R32(c.edx + c.eax * 4);  // 002992B4 mov ecx, [edx+eax*4]
    if (c.ecx != 0) goto loc_002992CC;  // 002992B9 jnz 0x002992CC
loc_002992BB:
    c.ebx = c.ebx + 1u;  // 002992BB inc ebx
    c.edi = c.edi + 0x4u;  // 002992BC add edi, 0x04
    if (int32_t(c.ebx) < int32_t(0x63u)) goto loc_00299290;  // 002992C2 jl 0x00299290
loc_002992C4:
    c.edi = Pop(c);  // 002992C4 pop edi
    c.esi = Pop(c);  // 002992C5 pop esi
    c.eax = 0u;  // 002992C6 xor eax, eax
    c.ebx = Pop(c);  // 002992C8 pop ebx
    return Ret(c, 0x4);  // 002992C9 ret 0x04
loc_002992CC:
    c.esi = R32(c.ecx);  // 002992CC mov esi, [ecx]
    if (c.esi == 0) goto loc_002992C4;  // 002992D0 jz 0x002992C4
    if (c.esi == 0x1u) {  // 002992D5 jnz 0x002992E2
        c.eax = R32(c.ecx + 0x4u);  // 002992D7 mov eax, [ecx+0x04]
        c.eax = R32(c.eax);  // 002992DA mov eax, [eax]
        c.edi = Pop(c);  // 002992DC pop edi
        c.esi = Pop(c);  // 002992DD pop esi
        c.ebx = Pop(c);  // 002992DE pop ebx
        return Ret(c, 0x4);  // 002992DF ret 0x04
    }
    c.eax = R32(c.ecx + 0x8u);  // 002992E2 mov eax, [ecx+0x08]
    c.eax = c.eax + 1u;  // 002992E5 inc eax
    c.edx = 0u;  // 002992E6 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x2992E8, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x2992E8, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002992E8 div esi
    c.eax = c.edx;  // 002992EA mov eax, edx
    ua = c.eax; ub = c.esi;
    W32(c.ecx + 0x8u, c.eax);  // 002992EE mov [ecx+0x08], eax
    if (ua >= ub) {  // 002992F1 jb 0x002992F5
        c.eax = 0u;  // 002992F3 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002992F5 mov ecx, [ecx+0x04]
    c.eax = R32(c.ecx + c.eax * 4);  // 002992F8 mov eax, [ecx+eax*4]
    c.edi = Pop(c);  // 002992FB pop edi
    c.esi = Pop(c);  // 002992FC pop esi
    c.ebx = Pop(c);  // 002992FD pop ebx
    return Ret(c, 0x4);  // 002992FE ret 0x04
}

// FX_AxesFromForward (0029A430)
// FX_AxesFromForward: two axes at right angles to a unit forward vector (edi): right (esi) is (f2, -f0, f1) with its
// part along forward taken out (r - (f . r) f), then normalized unless its length (__CIsqrt, as a float) is
// 0x83eafc exactly; up (ebx) is right x forward. Every value read from memory where the game reads it
void FX_AxesFromForward(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 0029A430 push ecx
    c.xmm[1] = X86Xmm{};  // 0029A431 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 0029A434 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0029A437 subss xmm0, [edi]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0029A43B movss [esi+0x04], xmm0
    c.eax = R32(c.edi + 0x4u);  // 0029A440 mov eax, [edi+0x04]
    W32(c.esi + 0x8u, c.eax);  // 0029A443 mov [esi+0x08], eax
    c.ecx = R32(c.edi + 0x8u);  // 0029A446 mov ecx, [edi+0x08]
    W32(c.esi, c.ecx);  // 0029A449 mov [esi], ecx
    LoadSS(c, 0, R32(c.edi));  // 0029A44B movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0029A44F mulss xmm0, [esi]
    LoadSS(c, 2, R32(c.edi + 0x8u));  // 0029A453 movss xmm2, dword ptr [edi+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x8u));  // 0029A458 mulss xmm2, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029A45D addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0029A461 movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi + 0x4u));  // 0029A466 mulss xmm2, [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029A46B addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0029A46F subss xmm1, xmm0
    LoadSS(c, 0, R32(c.edi));  // 0029A473 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A477 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi));  // 0029A47B addss xmm0, [esi]
    W32(c.esi, c.xmm[0].u[0]);  // 0029A47F movss [esi], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0029A483 movss xmm0, dword ptr [edi+0x04]
    LoadSS(c, 2, R32(c.esi));  // 0029A488 movss xmm2, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A48C mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 0029A490 addss xmm0, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0029A495 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0029A49A movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A49F mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 0029A4A3 addss xmm0, [esi+0x08]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0029A4A8 movss xmm1, dword ptr [esi+0x04]
    c.xmm[3] = c.xmm[0];  // 0029A4AD movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0029A4B0 mulss xmm3, xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0029A4B4 movss [esi+0x08], xmm0
    c.xmm[0] = c.xmm[2];  // 0029A4B9 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029A4BC mulss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0029A4C0 addss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 0029A4C4 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A4C7 mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0029A4CB addss xmm3, xmm0
    W32(c.esp, c.xmm[3].u[0]);  // 0029A4CF movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 0029A4D4 fld [esp]
    CallAt(c, 0x0033ACF4, 0x0029A4DC);  // 0029A4D7 call 0x0033ACF4
    FstpF(c, c.esp);  // 0029A4DC fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0029A4DF fld [esp]
    FstpF(c, c.esp);  // 0029A4E2 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 0029A4E5 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 0029A4EB fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A4EE fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A4F0 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0029A4F2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0029A4F6 jnp 0x0029A52D
        LoadSS(c, 0, R32(0x83EB20u));  // 0029A4F8 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 0029A500 divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esi));  // 0029A505 movss xmm1, dword ptr [esi]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A509 mulss xmm1, xmm0
        W32(c.esi, c.xmm[1].u[0]);  // 0029A50D movss [esi], xmm1
        LoadSS(c, 1, R32(c.esi + 0x4u));  // 0029A511 movss xmm1, dword ptr [esi+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A516 mulss xmm1, xmm0
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 0029A51A movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(c.esi + 0x8u));  // 0029A51F movss xmm1, dword ptr [esi+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A524 mulss xmm1, xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 0029A528 movss [esi+0x08], xmm1
    }
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0029A52D movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 0029A532 mulss xmm0, [edi+0x08]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0029A537 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x4u));  // 0029A53C mulss xmm1, [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029A541 subss xmm0, xmm1
    W32(c.ebx, c.xmm[0].u[0]);  // 0029A545 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0029A549 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 0029A54E mulss xmm0, [edi]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 0029A552 movss xmm1, dword ptr [edi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 0029A557 mulss xmm1, [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029A55B subss xmm0, xmm1
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 0029A55F movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0029A564 movss xmm0, dword ptr [edi+0x04]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0029A569 movss xmm1, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 0029A56E mulss xmm0, [esi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi));  // 0029A572 mulss xmm1, [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029A576 subss xmm0, xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0029A57A movss [ebx+0x08], xmm0
    c.ecx = Pop(c);  // 0029A57F pop ecx
    return Ret(c);  // 0029A580 ret
}

// FxSoundComponent_SetParent (0029B010)
// a sound component's (ecx) parent set (+0x14): when its sound (handle +0x64) is live, the sound's parent (+0x28)
// set too and its voice (+0) moved to the parent's position (+0x30, 0xc4690)
void FxSoundComponent_SetParent(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0029B010 sub esp, 0x0C
    Push(c, c.esi);  // 0029B013 push esi
    c.esi = R32(c.esp + 0x14u);  // 0029B014 mov esi, [esp+0x14]
    W32(c.ecx + 0x14u, c.esi);  // 0029B018 mov [ecx+0x14], esi
    c.ecx = R32(c.ecx + 0x64u);  // 0029B01B mov ecx, [ecx+0x64]
    c.eax = c.ecx;  // 0029B01E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029B020 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029B0A7;  // 0029B02A jnl 0x0029B0A7
    c.edx = c.ecx;  // 0029B02C mov edx, ecx
    Push(c, c.edi);  // 0029B02E push edi
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029B02F mov edi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 0029B036 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0029B0A6;  // 0029B03B jnz 0x0029B0A6
    c.eax = R32(c.eax * 8 + 0x962860u);  // 0029B03D mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_0029B0A6;  // 0029B046 jz 0x0029B0A6
    c.eax = c.ecx;  // 0029B048 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029B04A and eax, 0xFFF
    c.edx = 0u;  // 0029B04F xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029B06D;  // 0029B056 jnl 0x0029B06D
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0029B058 mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029B05F shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0029B06D;  // 0029B064 jnz 0x0029B06D
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0029B066 mov edx, [eax*8+0x962860]
loc_0029B06D:
    W32(c.edx + 0x28u, c.esi);  // 0029B06D mov [edx+0x28], esi
    c.edx = R32(c.edx);  // 0029B070 mov edx, [edx]
    if (c.edx == 0xFFFFFFFFu) goto loc_0029B0A6;  // 0029B075 jz 0x0029B0A6
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 0029B077 movss xmm0, dword ptr [esi+0x30]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0029B07C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 0029B082 movss xmm0, dword ptr [esi+0x34]
    c.eax = c.esp + 0x8u;  // 0029B087 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0029B08B push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0029B08C movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 0029B092 movss xmm0, dword ptr [esi+0x38]
    Push(c, c.edx);  // 0029B097 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0029B098 movss [esp+0x18], xmm0
    CallAt(c, 0x000C4690, 0x0029B0A3);  // 0029B09E call 0x000C4690
    c.esp = c.esp + 0x8u;  // 0029B0A3 add esp, 0x08
loc_0029B0A6:
    c.edi = Pop(c);  // 0029B0A6 pop edi
loc_0029B0A7:
    c.esi = Pop(c);  // 0029B0A7 pop esi
    c.esp = c.esp + 0xCu;  // 0029B0A8 add esp, 0x0C
    return Ret(c, 0x4);  // 0029B0AB ret 0x04
}

// ShakeRumble_Start (0029B1F0)
// ShakeRumble_Start (ecx the shake description: two channels of 0x20 bytes from +4, each {start, strength, hold,
// fade out, fade in, the sound name}): the manager's next id taken (its first word, counted on); each channel with a
// strength above 0x83eafc gets a record from the small heap (0x95f5c8, 0x30 bytes) set up by ShakeRumbleRecord_Init
// (0x24110: the record in esi, the fade out in xmm1, the name copied into its by-value slot by ScriptString_Copy
// 0x11d5e0), appended to the channel's list (the manager's +0x10 / +0x20: end node, count at -0xc). The id written to
// out and out answered. The calls run at the game's stack depth: the name's slot is the one the game pushes
void ShakeRumble_Start(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0029B1F0 push ecx
    Push(c, c.ebx);  // 0029B1F1 push ebx
    Push(c, c.ebp);  // 0029B1F2 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0029B1F3 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 0029B1F7 mov eax, [ebp]
    Push(c, c.esi);  // 0029B1FA push esi
    Push(c, c.edi);  // 0029B1FB push edi
    W32(c.esp + 0x10u, c.eax);  // 0029B1FC mov [esp+0x10], eax
    c.eax = c.eax + 1u;  // 0029B200 inc eax
    c.edi = c.ecx;  // 0029B201 mov edi, ecx
    W32(c.ebp, c.eax);  // 0029B203 mov [ebp], eax
    c.edi = c.edi + 0x14u;  // 0029B206 add edi, 0x14
    c.ebp = c.ebp + 0x10u;  // 0029B209 add ebp, 0x10
    W32(c.esp + 0x18u, 0x2u);  // 0029B20C mov dword ptr [esp+0x18], 0x02
    goto loc_0029B220;  // 0029B214 jmp 0x0029B220
loc_0029B220:
    LoadSS(c, 0, R32(c.edi - 0xCu));  // 0029B220 movss xmm0, dword ptr [edi-0x0C]
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_0029B289;  // 0029B22C jbe 0x0029B289
    c.ecx = R32(0x95F5C8u);  // 0029B22E mov ecx, [0x0095F5C8]
    Push(c, 0x0u);  // 0029B234 push 0x00
    Push(c, 0x30u);  // 0029B236 push 0x30
    CallAt(c, 0x00044850, 0x0029B23D);  // 0029B238 call 0x00044850
    c.esi = c.eax;  // 0029B23D mov esi, eax
    if (c.esi != 0) {  // 0029B241 jz 0x0029B274
        Push(c, c.ecx);  // 0029B243 push ecx
        c.eax = c.edi + 0x4u;  // 0029B244 lea eax, [edi+0x04]
        c.ecx = c.esp;  // 0029B247 mov ecx, esp
        Push(c, c.eax);  // 0029B249 push eax
        CallAt(c, 0x0011D5E0, 0x0029B24F);  // 0029B24A call 0x0011D5E0
        c.eax = R32(c.edi);  // 0029B24F mov eax, [edi]
        c.ecx = R32(c.edi - 0x8u);  // 0029B251 mov ecx, [edi-0x08]
        c.edx = R32(c.edi - 0xCu);  // 0029B254 mov edx, [edi-0x0C]
        c.ebx = R32(c.edi - 0x10u);  // 0029B257 mov ebx, [edi-0x10]
        LoadSS(c, 1, R32(c.edi - 0x4u));  // 0029B25A movss xmm1, dword ptr [edi-0x04]
        Push(c, c.eax);  // 0029B25F push eax
        Push(c, c.ecx);  // 0029B260 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0029B261 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0029B265 push edx
        c.edx = R32(c.esp + 0x20u);  // 0029B266 mov edx, [esp+0x20]
        Push(c, c.ecx);  // 0029B26A push ecx
        Push(c, c.ebx);  // 0029B26B push ebx
        Push(c, c.edx);  // 0029B26C push edx
        CallAt(c, 0x00024110, 0x0029B272);  // 0029B26D call 0x00024110
        goto loc_0029B276;  // 0029B272 jmp 0x0029B276
    }
    c.eax = 0u;  // 0029B274 xor eax, eax
loc_0029B276:
    c.ecx = c.ebp - 0x4u;  // 0029B276 lea ecx, [ebp-0x04]
    W32(c.eax, c.ecx);  // 0029B279 mov [eax], ecx
    c.ecx = R32(c.ebp);  // 0029B27B mov ecx, [ebp]
    W32(c.eax + 0x4u, c.ecx);  // 0029B27E mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 0029B281 mov [ecx], eax
    W32(c.ebp, c.eax);  // 0029B283 mov [ebp], eax
    W32(c.ebp - 0xCu, R32(c.ebp - 0xCu) + 1u);  // 0029B286 inc [ebp-0x0C]
loc_0029B289:
    c.eax = R32(c.esp + 0x18u);  // 0029B289 mov eax, [esp+0x18]
    c.edi = c.edi + 0x20u;  // 0029B28D add edi, 0x20
    c.ebp = c.ebp + 0x10u;  // 0029B290 add ebp, 0x10
    c.eax = c.eax - 1u;  // 0029B293 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0029B294 mov [esp+0x18], eax
    if (ua != 0) goto loc_0029B220;  // 0029B298 jnz 0x0029B220
    c.eax = R32(c.esp + 0x1Cu);  // 0029B29A mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 0029B29E mov edx, [esp+0x10]
    c.edi = Pop(c);  // 0029B2A2 pop edi
    c.esi = Pop(c);  // 0029B2A3 pop esi
    c.ebp = Pop(c);  // 0029B2A4 pop ebp
    W32(c.eax, c.edx);  // 0029B2A5 mov [eax], edx
    c.ebx = Pop(c);  // 0029B2A7 pop ebx
    c.ecx = Pop(c);  // 0029B2A8 pop ecx
    return Ret(c, 0xC);  // 0029B2A9 ret 0x0C
}

// FX_FreeEffectsById (0029B620)
// every effect in a list (esi: count +0, from +4) with the id (+0x4c) freed: its components destroyed (0x296d10)
// and its memory back to the small heap 0x95f5bc (0x44910), replaced by the last one; eax the count
void FX_FreeEffectsById(X86Context& c) {
    c.eax = R32(c.esi);  // 0029B620 mov eax, [esi]
    Push(c, c.ebp);  // 0029B622 push ebp
    c.ebp = 0u;  // 0029B623 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_0029B671;  // 0029B627 jbe 0x0029B671
    Push(c, c.ebx);  // 0029B629 push ebx
    Push(c, c.edi);  // 0029B62A push edi
    c.edi = c.esi + 0x4u;  // 0029B62B lea edi, [esi+0x04]
    // 0029B62E mov edi, edi (filler)
loc_0029B630:
    c.ebx = R32(c.edi);  // 0029B630 mov ebx, [edi]
    c.eax = R32(c.esp + 0x10u);  // 0029B632 mov eax, [esp+0x10]
    if (R32(c.ebx + 0x4Cu) == c.eax) {  // 0029B639 jnz 0x0029B665
        if (c.ebx != 0) {  // 0029B63D jz 0x0029B651
            Push(c, c.ebx);  // 0029B63F push ebx
            CallAt(c, 0x00296D10, 0x0029B645);  // 0029B640 call 0x00296D10
            c.ecx = R32(0x95F5BCu);  // 0029B645 mov ecx, [0x0095F5BC]
            Push(c, c.ebx);  // 0029B64B push ebx
            CallAt(c, 0x00044910, 0x0029B651);  // 0029B64C call 0x00044910
        }
        c.ecx = R32(c.esi);  // 0029B651 mov ecx, [esi]
        c.edx = R32(c.esi + c.ecx * 4);  // 0029B653 mov edx, [esi+ecx*4]
        W32(c.edi, c.edx);  // 0029B656 mov [edi], edx
        c.eax = R32(c.esi);  // 0029B658 mov eax, [esi]
        if (c.eax != 0) {  // 0029B65C jz 0x0029B661
            c.eax = c.eax - 1u;  // 0029B65E dec eax
            W32(c.esi, c.eax);  // 0029B65F mov [esi], eax
        }
        c.ebp = c.ebp - 1u;  // 0029B661 dec ebp
        c.edi = c.edi - 0x4u;  // 0029B662 sub edi, 0x04
    }
    c.eax = R32(c.esi);  // 0029B665 mov eax, [esi]
    c.ebp = c.ebp + 1u;  // 0029B667 inc ebp
    c.edi = c.edi + 0x4u;  // 0029B668 add edi, 0x04
    if (c.ebp < c.eax) goto loc_0029B630;  // 0029B66D jb 0x0029B630
    c.edi = Pop(c);  // 0029B66F pop edi
    c.ebx = Pop(c);  // 0029B670 pop ebx
loc_0029B671:
    c.ebp = Pop(c);  // 0029B671 pop ebp
    return Ret(c, 0x4);  // 0029B672 ret 0x04
}

// Entity_EndSoundNotify (0029B7F0)
// an entity's (eax) sound notification ended: its notify handle (+0x3c4) released (0x2b75c0) and cleared with +0x3c8
void Entity_EndSoundNotify(X86Context& c) {
    Push(c, c.esi);  // 0029B7F0 push esi
    c.esi = c.eax;  // 0029B7F1 mov esi, eax
    if (c.esi == 0) goto loc_0029B81B;  // 0029B7F5 jz 0x0029B81B
    c.eax = R32(c.esi + 0x3C4u);  // 0029B7F7 mov eax, [esi+0x3C4]
    if (c.eax == 0) goto loc_0029B81B;  // 0029B7FF jz 0x0029B81B
    Push(c, c.eax);  // 0029B801 push eax
    CallAt(c, 0x002B75C0, 0x0029B807);  // 0029B802 call 0x002B75C0
    W32(c.esi + 0x3C4u, 0x0u);  // 0029B807 mov dword ptr [esi+0x3C4], 0x00
    W32(c.esi + 0x3C8u, 0x0u);  // 0029B811 mov dword ptr [esi+0x3C8], 0x00
loc_0029B81B:
    c.esi = Pop(c);  // 0029B81B pop esi
    return Ret(c);  // 0029B81C ret
}

// FX_UpdateEffect (0029B8F0)
// FX_UpdateEffect: an effect's components updated with the time (nothing while +0x50 bit 1 is set; the list pruned
// first by 0x296C90 when bit 0 is). A finished component (+0x18) has its entity's notify (+0x3c4) sent and cleared
// (Scr_Notify 0x2B75C0, the entity in esi) and is removed; a slot whose component was removed by the update itself
// is done again
void FX_UpdateEffect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0029B8F0 push ecx
    c.eax = R32(c.ebx + 0x50u);  // 0029B8F1 mov eax, [ebx+0x50]
    c.eax = c.eax >> 1u;  // 0029B8F4 shr eax, 0x01
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_0029B9BE;  // 0029B8F8 jnz 0x0029B9BE
    ua = uint32_t(R8(c.ebx + 0x50u)); ub = 0x1u;
    Push(c, c.esi);  // 0029B902 push esi
    if ((ua & ub) != 0) {  // 0029B903 jz 0x0029B90C
        c.esi = c.ebx;  // 0029B905 mov esi, ebx
        CallAt(c, 0x00296C90, 0x0029B90C);  // 0029B907 call 0x00296C90
    }
    Push(c, c.ebp);  // 0029B90C push ebp
    c.ebp = R32(c.ebx);  // 0029B90D mov ebp, [ebx]
    c.esi = 0u;  // 0029B90F xor esi, esi
    ua = c.ebp;
    W32(c.esp + 0x8u, c.esi);  // 0029B913 mov [esp+0x08], esi
    if (int32_t(ua) == 0) goto loc_0029B9BC;  // 0029B917 jbe 0x0029B9BC
    Push(c, c.edi);  // 0029B91D push edi
    c.edi = c.ebx + 0x4u;  // 0029B91E lea edi, [ebx+0x04]
loc_0029B921:
    c.ecx = R32(c.edi);  // 0029B921 mov ecx, [edi]
    c.eax = R32(c.esp + 0x14u);  // 0029B923 mov eax, [esp+0x14]
    c.edx = R32(c.ecx);  // 0029B927 mov edx, [ecx]
    Push(c, c.eax);  // 0029B929 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0029B92D);  // 0029B92A call [edx+0x04]
    if (int32_t(c.ebp) > int32_t(R32(c.ebx))) goto loc_0029B9A6;  // 0029B92F jnle 0x0029B9A6
    c.ecx = R32(c.edi);  // 0029B931 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 0029B933 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x18u), 0x0029B938);  // 0029B935 call [edx+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_0029B9AB;  // 0029B93A jz 0x0029B9AB
    c.eax = R32(c.edi);  // 0029B93C mov eax, [edi]
    c.ecx = R32(c.eax + 0xCu);  // 0029B93E mov ecx, [eax+0x0C]
    c.eax = c.ecx;  // 0029B941 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029B943 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029B98A;  // 0029B94D jnl 0x0029B98A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0029B94F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0029B956 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0029B98A;  // 0029B95B jnz 0x0029B98A
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0029B95D mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0029B986;  // 0029B966 jz 0x0029B986
    c.eax = R32(c.esi + 0x3C4u);  // 0029B968 mov eax, [esi+0x3C4]
    if (c.eax == 0) goto loc_0029B986;  // 0029B970 jz 0x0029B986
    Push(c, c.eax);  // 0029B972 push eax
    CallAt(c, 0x002B75C0, 0x0029B978);  // 0029B973 call 0x002B75C0
    c.eax = 0u;  // 0029B978 xor eax, eax
    W32(c.esi + 0x3C4u, c.eax);  // 0029B97A mov [esi+0x3C4], eax
    W32(c.esi + 0x3C8u, c.eax);  // 0029B980 mov [esi+0x3C8], eax
loc_0029B986:
    c.esi = R32(c.esp + 0xCu);  // 0029B986 mov esi, [esp+0x0C]
loc_0029B98A:
    c.ecx = R32(c.edi);  // 0029B98A mov ecx, [edi]
    if (c.ecx != 0) {  // 0029B98E jz 0x0029B996
        c.edx = R32(c.ecx);  // 0029B990 mov edx, [ecx]
        Push(c, 0x1u);  // 0029B992 push 0x01
        CallAt(c, R32(c.edx), 0x0029B996);  // 0029B994 call [edx]
    }
    c.eax = R32(c.ebx);  // 0029B996 mov eax, [ebx]
    c.ecx = R32(c.ebx + c.eax * 4);  // 0029B998 mov ecx, [ebx+eax*4]
    W32(c.edi, c.ecx);  // 0029B99B mov [edi], ecx
    c.eax = R32(c.ebx);  // 0029B99D mov eax, [ebx]
    if (c.eax == 0) goto loc_0029B9A6;  // 0029B9A1 jz 0x0029B9A6
    c.eax = c.eax - 1u;  // 0029B9A3 dec eax
    W32(c.ebx, c.eax);  // 0029B9A4 mov [ebx], eax
loc_0029B9A6:
    c.edi = c.edi - 0x4u;  // 0029B9A6 sub edi, 0x04
    c.esi = c.esi - 1u;  // 0029B9A9 dec esi
    c.ebp = c.ebp - 1u;  // 0029B9AA dec ebp
loc_0029B9AB:
    c.esi = c.esi + 1u;  // 0029B9AB inc esi
    c.edi = c.edi + 0x4u;  // 0029B9AC add edi, 0x04
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0xCu, c.esi);  // 0029B9B1 mov [esp+0x0C], esi
    if (ua < ub) goto loc_0029B921;  // 0029B9B5 jb 0x0029B921
    c.edi = Pop(c);  // 0029B9BB pop edi
loc_0029B9BC:
    c.ebp = Pop(c);  // 0029B9BC pop ebp
    c.esi = Pop(c);  // 0029B9BD pop esi
loc_0029B9BE:
    c.ecx = Pop(c);  // 0029B9BE pop ecx
    return Ret(c, 0x4);  // 0029B9BF ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00284A80) { decomp::exact::DObj_GetOwnerPlacement(ctx); }
DECOMP_FUNC(002990D0) { decomp::exact::ParamChoice_GetFlags(ctx); }
DECOMP_FUNC(00299280) { decomp::exact::ZoneAliasList_NextVariant(ctx); }
DECOMP_FUNC(0029A430) { decomp::exact::FX_AxesFromForward(ctx); }
DECOMP_FUNC(0029B010) { decomp::exact::FxSoundComponent_SetParent(ctx); }
DECOMP_FUNC(0029B1F0) { decomp::exact::ShakeRumble_Start(ctx); }
DECOMP_FUNC(0029B620) { decomp::exact::FX_FreeEffectsById(ctx); }
DECOMP_FUNC(0029B7F0) { decomp::exact::Entity_EndSoundNotify(ctx); }
DECOMP_FUNC(0029B8F0) { decomp::exact::FX_UpdateEffect(ctx); }
