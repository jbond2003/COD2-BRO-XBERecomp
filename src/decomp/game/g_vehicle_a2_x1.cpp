// game/g_vehicle: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Vehicle_Controller (0025B950)
// a vehicle's bone controller: the body's pitch and roll (+0x280, +0x288) on tag +0x2bc, the turret's yaw (+0x294)
// on tag +0x2c0 and pitch (+0x290) on tag +0x2c4 (DObj_SetControlTagAngles 0x002de420; tags below 0 skipped), the
// angles in the game's own stack places; eax as the game leaves it
void Vehicle_Controller(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x18u;  // 0025B950 sub esp, 0x18
    Push(c, c.esi);  // 0025B953 push esi
    Push(c, c.edi);  // 0025B954 push edi
    c.edi = R32(c.esp + 0x24u);  // 0025B955 mov edi, [esp+0x24]
    c.esi = R32(c.edi + 0x248u);  // 0025B959 mov esi, [edi+0x248]
    LoadSS(c, 0, R32(c.esi + 0x280u));  // 0025B95F movss xmm0, dword ptr [esi+0x280]
    c.eax = R32(c.esi + 0x2BCu);  // 0025B967 mov eax, [esi+0x2BC]
    ua = c.eax;
    LoadSS(c, 1, R32(c.esi + 0x288u));  // 0025B96F movss xmm1, dword ptr [esi+0x288]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0025B977 movss [esp+0x08], xmm0
    c.xmm[0] = X86Xmm{};  // 0025B97D xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025B980 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0025B986 movss [esp+0x10], xmm1
    if (int32_t(ua) >= 0) {  // 0025B98C jl 0x0025B9A7
        Push(c, 0x0u);  // 0025B98E push 0x00
        Push(c, c.eax);  // 0025B990 push eax
        c.eax = c.esp + 0x10u;  // 0025B991 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0025B995 push eax
        Push(c, 0x82EEC0u);  // 0025B996 push 0x82EEC0
        Push(c, c.edi);  // 0025B99B push edi
        CallAt(c, 0x002DE420, 0x0025B9A1);  // 0025B99C call 0x002DE420
        c.xmm[0] = X86Xmm{};  // 0025B9A1 xorps xmm0, xmm0
        c.esp = c.esp + 0x14u;  // 0025B9A4 add esp, 0x14
    }
    LoadSS(c, 1, R32(c.esi + 0x294u));  // 0025B9A7 movss xmm1, dword ptr [esi+0x294]
    c.eax = R32(c.esi + 0x2C0u);  // 0025B9AF mov eax, [esi+0x2C0]
    ua = c.eax;
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0025B9B7 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(c.esi + 0x290u));  // 0025B9BD movss xmm1, dword ptr [esi+0x290]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0025B9C5 movss [esp+0x08], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025B9CB movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0025B9D1 movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025B9D7 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025B9DD movss [esp+0x1C], xmm0
    if (int32_t(ua) >= 0) {  // 0025B9E3 jl 0x0025B9FB
        Push(c, 0x0u);  // 0025B9E5 push 0x00
        Push(c, c.eax);  // 0025B9E7 push eax
        c.ecx = c.esp + 0x10u;  // 0025B9E8 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0025B9EC push ecx
        Push(c, 0x82EEC0u);  // 0025B9ED push 0x82EEC0
        Push(c, c.edi);  // 0025B9F2 push edi
        CallAt(c, 0x002DE420, 0x0025B9F8);  // 0025B9F3 call 0x002DE420
        c.esp = c.esp + 0x14u;  // 0025B9F8 add esp, 0x14
    }
    c.esi = R32(c.esi + 0x2C4u);  // 0025B9FB mov esi, [esi+0x2C4]
    if (int32_t(c.esi) >= 0) {  // 0025BA03 jl 0x0025BA1B
        Push(c, 0x0u);  // 0025BA05 push 0x00
        Push(c, c.esi);  // 0025BA07 push esi
        c.edx = c.esp + 0x1Cu;  // 0025BA08 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0025BA0C push edx
        Push(c, 0x82EEC0u);  // 0025BA0D push 0x82EEC0
        Push(c, c.edi);  // 0025BA12 push edi
        CallAt(c, 0x002DE420, 0x0025BA18);  // 0025BA13 call 0x002DE420
        c.esp = c.esp + 0x14u;  // 0025BA18 add esp, 0x14
    }
    c.edi = Pop(c);  // 0025BA1B pop edi
    c.esi = Pop(c);  // 0025BA1C pop esi
    c.esp = c.esp + 0x18u;  // 0025BA1D add esp, 0x18
    return Ret(c);  // 0025BA20 ret
}

// Vehicle_PlaneSlideMove (002611E0)
// Vehicle_PlaneSlideMove(ent, gravity, msec): Quake's PM_SlideMove on a vehicle slot (ent +0x248): its position (+0xc0)
// moved by its velocity (+0x100) over msec, in up to four traces (SV_Trace with the def's mins +0x1a0 and maxs +0x1b0,
// the entity's number +0x224 and mask +0x2a8), the velocity clipped against each plane hit. With gravity, the end
// velocity (the frame's +0x30) loses 0x83f194 * msec / 1000 from its z, the velocity takes the mean of the two, and
// both are clipped on the ground's normal when the ground trace hit a plane (that normal also the first plane). The
// velocity's own direction is a plane too. A trace that starts solid stops the vehicle's fall and returns 1; a plane
// already in the list nudges the velocity by its normal; a sixth plane, or a crease of two planes the move goes into
// a third, stops the velocity. Clipping scales the dot product by 0x83ee34 into a plane and 0x83ee30 out of it
// (overbounce). With gravity the velocity ends as the end velocity. Returns 1 when a trace hit something and none hit
// an entity whose type (its first byte) is 0x0e or 1, else 0. The frame (an aligned 0x124 bytes), its locals, the
// calls and their registers are the game's, as are the registers it leaves (the original is never called)
void Vehicle_PlaneSlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002611E0 push ebp
    c.ebp = c.esp;  // 002611E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002611E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 002611E6 sub esp, 0x124
    c.eax = R32(c.ebp + 0x8u);  // 002611EC mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x248u);  // 002611EF mov eax, [eax+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 002611F5 movsx ecx, word ptr [eax+0x178]
    c.edx = R32(c.ecx * 4 + 0x950A28u);  // 002611FC mov edx, [ecx*4+0x950A28]
    c.ecx = R32(c.ebp + 0xCu);  // 00261203 mov ecx, [ebp+0x0C]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0x10u)));  // 00261206 cvtsi2ss xmm0, [ebp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0026120B mulss xmm0, [0x0083EB4C]
    Push(c, c.ebx);  // 00261213 push ebx
    c.ebx = c.eax + 0xC0u;  // 00261214 lea ebx, [eax+0xC0]
    c.eax = 0u;  // 0026121A xor eax, eax
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 0026121E push esi
    Push(c, c.edi);  // 0026121F push edi
    W32(c.esp + 0x20u, c.edx);  // 00261220 mov [esp+0x20], edx
    W32(c.esp + 0xC0u, c.eax);  // 00261224 mov [esp+0xC0], eax
    W32(c.esp + 0x1Cu, c.eax);  // 0026122B mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026122F movss [esp+0x24], xmm0
    if (ua == ub) goto loc_00261312;  // 00261235 jz 0x00261312
    LoadSS(c, 1, R32(c.ebx + 0x40u));  // 0026123B movss xmm1, dword ptr [ebx+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F194u));  // 00261240 mulss xmm0, [0x0083F194]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00261248 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x44u));  // 0026124E movss xmm1, dword ptr [ebx+0x44]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00261253 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x48u));  // 00261259 movss xmm1, dword ptr [ebx+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0026125E subss xmm1, xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00261262 movss [esp+0x38], xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x48u));  // 00261268 addss xmm1, [ebx+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0026126D mulss xmm1, [0x0083EB24]
    W32(c.ebx + 0x48u, c.xmm[1].u[0]);  // 00261275 movss [ebx+0x48], xmm1
    if (R32(0x9885B0u) == c.eax) goto loc_00261354;  // 00261280 jz 0x00261354
    LoadSS(c, 0, R32(c.ebx + 0x44u));  // 00261286 movss xmm0, dword ptr [ebx+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x988584u));  // 0026128B mulss xmm0, [0x00988584]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x988588u));  // 00261293 mulss xmm1, [0x00988588]
    LoadSS(c, 2, R32(c.ebx + 0x40u));  // 0026129B movss xmm2, dword ptr [ebx+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002612A0 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x988580u));  // 002612A4 movss xmm1, dword ptr [0x00988580]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002612AC mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002612B0 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002612B4 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002612BA jbe 0x002612C6
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE34u));  // 002612BC mulss xmm0, [0x0083EE34]
        goto loc_002612CE;  // 002612C4 jmp 0x002612CE
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE30u));  // 002612C6 mulss xmm0, [0x0083EE30]
loc_002612CE:
    c.xmm[2] = c.xmm[0];  // 002612CE movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002612D1 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.ebx + 0x40u));  // 002612D5 movss xmm1, dword ptr [ebx+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002612DA subss xmm1, xmm2
    W32(c.ebx + 0x40u, c.xmm[1].u[0]);  // 002612DE movss [ebx+0x40], xmm1
    LoadSS(c, 2, R32(c.ebx + 0x44u));  // 002612E3 movss xmm2, dword ptr [ebx+0x44]
    c.xmm[1] = c.xmm[0];  // 002612E8 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x988584u));  // 002612EB mulss xmm1, [0x00988584]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002612F3 subss xmm2, xmm1
    W32(c.ebx + 0x44u, c.xmm[2].u[0]);  // 002612F7 movss [ebx+0x44], xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x988588u));  // 002612FC mulss xmm0, [0x00988588]
    LoadSS(c, 1, R32(c.ebx + 0x48u));  // 00261304 movss xmm1, dword ptr [ebx+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00261309 subss xmm1, xmm0
    W32(c.ebx + 0x48u, c.xmm[1].u[0]);  // 0026130D movss [ebx+0x48], xmm1
loc_00261312:
    if (R32(0x9885B0u) == c.eax) goto loc_00261354;  // 00261318 jz 0x00261354
    LoadSS(c, 0, R32(0x988580u));  // 0026131A movss xmm0, dword ptr [0x00988580]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00261322 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(0x988584u));  // 0026132B movss xmm0, dword ptr [0x00988584]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00261333 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(0x988588u));  // 0026133C movss xmm0, dword ptr [0x00988588]
    c.edi = 0x1u;  // 00261344 mov edi, 0x01
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 00261349 movss [esp+0xD8], xmm0
    goto loc_0026135A;  // 00261352 jmp 0x0026135A
loc_00261354:
    W32(c.esp + 0x14u, c.eax);  // 00261354 mov [esp+0x14], eax
    c.edi = c.eax;  // 00261358 mov edi, eax
loc_0026135A:
    c.ecx = c.edi;  // 0026135A mov ecx, edi
    c.ecx = c.ecx << 4u;  // 0026135C shl ecx, 0x04
    c.eax = c.ebx + 0x40u;  // 0026135F lea eax, [ebx+0x40]
    c.esi = c.esp + c.ecx * 1 + 0xD0u;  // 00261362 lea esi, [esp+ecx*1+0xD0]
    W32(c.esp + 0x10u, c.eax);  // 00261369 mov [esp+0x10], eax
    CallAt(c, 0x002A3240, 0x00261372);  // 0026136D call 0x002A3240
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00261372 fstp st0
    c.eax = R32(c.esp + 0x20u);  // 00261374 mov eax, [esp+0x20]
    c.edx = c.eax + 0x1B0u;  // 00261378 lea edx, [eax+0x1B0]
    c.eax = c.eax + 0x1A0u;  // 0026137E add eax, 0x1A0
    c.edi = c.edi + 1u;  // 00261383 inc edi
    W32(c.esp + 0x50u, c.eax);  // 00261384 mov [esp+0x50], eax
    c.eax = c.edi;  // 00261388 mov eax, edi
    c.eax = c.eax << 4u;  // 0026138A shl eax, 0x04
    c.ecx = c.esp + c.eax * 1 + 0xD4u;  // 0026138D lea ecx, [esp+eax*1+0xD4]
    W32(c.esp + 0x28u, 0x0u);  // 00261394 mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x54u, c.edx);  // 0026139C mov [esp+0x54], edx
    W32(c.esp + 0x20u, c.ecx);  // 002613A0 mov [esp+0x20], ecx
    goto loc_002613B0;  // 002613A4 jmp 0x002613B0
loc_002613B0:
    c.ecx = R32(c.ebp + 0x8u);  // 002613B0 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0x2A8u);  // 002613B3 mov edx, [ecx+0x2A8]
    c.eax = R32(c.ecx + 0x224u);  // 002613B9 mov eax, [ecx+0x224]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002613BF movss xmm0, dword ptr [esp+0x24]
    c.esi = R32(c.esp + 0x10u);  // 002613C5 mov esi, [esp+0x10]
    LoadSS(c, 1, R32(c.esi));  // 002613C9 movss xmm1, dword ptr [esi]
    c.ecx = R32(c.esp + 0x54u);  // 002613CD mov ecx, [esp+0x54]
    Push(c, 0x0u);  // 002613D1 push 0x00
    Push(c, 0x0u);  // 002613D3 push 0x00
    Push(c, 0x0u);  // 002613D5 push 0x00
    Push(c, 0x0u);  // 002613D7 push 0x00
    Push(c, 0x1u);  // 002613D9 push 0x01
    Push(c, c.edx);  // 002613DB push edx
    c.edx = R32(c.esp + 0x68u);  // 002613DC mov edx, [esp+0x68]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002613E0 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx));  // 002613E4 addss xmm1, [ebx]
    Push(c, c.eax);  // 002613E8 push eax
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 002613E9 movss [esp+0x9C], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x44u));  // 002613F2 movss xmm1, dword ptr [ebx+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002613F7 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 002613FB addss xmm1, [ebx+0x04]
    c.eax = c.esp + 0x9Cu;  // 00261400 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 00261407 push eax
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00261408 movss [esp+0xA4], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x48u));  // 00261411 movss xmm1, dword ptr [ebx+0x48]
    Push(c, c.ecx);  // 00261416 push ecx
    Push(c, c.edx);  // 00261417 push edx
    c.eax = c.esp + 0xB8u;  // 00261418 lea eax, [esp+0xB8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0026141F mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x8u));  // 00261423 addss xmm1, [ebx+0x08]
    Push(c, c.eax);  // 00261428 push eax
    W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 00261429 movss [esp+0xB4], xmm1
    CallAt(c, 0x002E9AF0, 0x00261437);  // 00261432 call 0x002E9AF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xF8u)));  // 00261437 mov al, byte ptr [esp+0xF8]
    c.esp = c.esp + 0x2Cu;  // 0026143E add esp, 0x2C
    if ((c.eax & 0xFF) != 0) goto loc_00261A60;  // 00261443 jnz 0x00261A60
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 00261449 movss xmm0, dword ptr [esp+0xB0]
    c.xmm[3] = X86Xmm{};  // 00261452 xorps xmm3, xmm3
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 00261458 jbe 0x00261483
        LoadSS(c, 1, R32(c.esp + 0x90u));  // 0026145A movss xmm1, dword ptr [esp+0x90]
        W32(c.ebx, c.xmm[1].u[0]);  // 00261463 movss [ebx], xmm1
        LoadSS(c, 1, R32(c.esp + 0x94u));  // 00261467 movss xmm1, dword ptr [esp+0x94]
        W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 00261470 movss [ebx+0x04], xmm1
        LoadSS(c, 1, R32(c.esp + 0x98u));  // 00261475 movss xmm1, dword ptr [esp+0x98]
        W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 0026147E movss [ebx+0x08], xmm1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0026148A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00261A20;  // 0026148E jnp 0x00261A20
    c.ecx = R32(c.esp + 0xC0u);  // 00261494 mov ecx, [esp+0xC0]
    if (c.ecx == 0) goto loc_002614F6;  // 0026149D jz 0x002614F6
    c.eax = c.ecx;  // 0026149F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002614A1 and eax, 0xFFF
    c.edx = 0u;  // 002614A6 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002614C8;  // 002614AD jnl 0x002614C8
    c.esi = c.ecx;  // 002614AF mov esi, ecx
    c.esi = c.esi >> 12u;  // 002614B1 shr esi, 0x0C
    ua = c.esi; ub = R32(c.eax * 8 + 0x97A96Cu);
    c.esi = R32(c.esp + 0x10u);  // 002614BB mov esi, [esp+0x10]
    if (ua != ub) goto loc_002614C8;  // 002614BF jnz 0x002614C8
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002614C1 mov edx, [eax*8+0x97A968]
loc_002614C8:
    if (uint32_t(R8(c.edx)) == 0xEu) goto loc_002614EE;  // 002614CB jz 0x002614EE
    c.edx = 0u;  // 002614CD xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002614E9;  // 002614D4 jnl 0x002614E9
    c.ecx = c.ecx >> 12u;  // 002614D6 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_002614E9;  // 002614E0 jnz 0x002614E9
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002614E2 mov edx, [eax*8+0x97A968]
loc_002614E9:
    if (uint32_t(R8(c.edx)) != 0x1u) goto loc_002614F6;  // 002614EC jnz 0x002614F6
loc_002614EE:
    W32(c.esp + 0x1Cu, 0x1u);  // 002614EE mov dword ptr [esp+0x1C], 0x01
loc_002614F6:
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002614F6 movss xmm1, dword ptr [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002614FC mulss xmm0, xmm1
    c.eax = 0u;  // 00261500 xor eax, eax
    ua = c.edi; ub = 0x5u;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00261505 subss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00261509 movss [esp+0x24], xmm1
    if (int32_t(ua) >= int32_t(ub)) goto loc_00261A74;  // 0026150F jnl 0x00261A74
    ua = c.edi;
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 00261517 movss xmm0, dword ptr [esp+0xA4]
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 00261520 movss xmm1, dword ptr [esp+0xA8]
    LoadSS(c, 2, R32(c.esp + 0xA0u));  // 00261529 movss xmm2, dword ptr [esp+0xA0]
    if (int32_t(ua) <= 0) goto loc_002615A2;  // 00261532 jle 0x002615A2
    c.ecx = c.esp + 0xD4u;  // 00261534 lea ecx, [esp+0xD4]
    goto loc_00261540;  // 0026153B jmp 0x00261540
loc_00261540:
    LoadSS(c, 4, R32(c.ecx - 0x4u));  // 00261540 movss xmm4, dword ptr [ecx-0x04]
    LoadSS(c, 5, R32(c.ecx + 0x4u));  // 00261545 movss xmm5, dword ptr [ecx+0x04]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0026154A mulss xmm5, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0026154E mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00261552 addss xmm4, xmm5
    c.xmm[5] = c.xmm[0];  // 00261556 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx));  // 00261559 mulss xmm5, [ecx]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0026155D addss xmm4, xmm5
    if (!(c.xmm[4].f[0] > F(0x83ED08u))) {  // 00261568 jnbe 0x00261574
        c.eax = c.eax + 1u;  // 0026156A inc eax
        c.ecx = c.ecx + 0x10u;  // 0026156B add ecx, 0x10
        if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00261540;  // 00261570 jl 0x00261540
        goto loc_002615A2;  // 00261572 jmp 0x002615A2
    }
    ua = c.eax; ub = c.edi;
    LoadSS(c, 4, R32(c.esi));  // 00261576 movss xmm4, dword ptr [esi]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0026157A addss xmm4, xmm2
    W32(c.esi, c.xmm[4].u[0]);  // 0026157E movss [esi], xmm4
    c.xmm[4] = c.xmm[0];  // 00261582 movaps xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ebx + 0x44u));  // 00261585 addss xmm4, [ebx+0x44]
    W32(c.ebx + 0x44u, c.xmm[4].u[0]);  // 0026158A movss [ebx+0x44], xmm4
    c.xmm[4] = c.xmm[1];  // 0026158F movaps xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ebx + 0x48u));  // 00261592 addss xmm4, [ebx+0x48]
    W32(c.ebx + 0x48u, c.xmm[4].u[0]);  // 00261597 movss [ebx+0x48], xmm4
    if (int32_t(ua) < int32_t(ub)) goto loc_00261A0A;  // 0026159C jl 0x00261A0A
loc_002615A2:
    c.eax = R32(c.esp + 0x20u);  // 002615A2 mov eax, [esp+0x20]
    W32(c.eax - 0x4u, c.xmm[2].u[0]);  // 002615A6 movss [eax-0x04], xmm2
    W32(c.eax, c.xmm[0].u[0]);  // 002615AB movss [eax], xmm0
    c.edi = c.edi + 1u;  // 002615AF inc edi
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002615B0 movss [eax+0x04], xmm1
    c.eax = c.eax + 0x10u;  // 002615B5 add eax, 0x10
    c.ecx = 0u;  // 002615B8 xor ecx, ecx
    ua = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 002615BC mov [esp+0x14], edi
    W32(c.esp + 0x20u, c.eax);  // 002615C0 mov [esp+0x20], eax
    W32(c.esp + 0x18u, c.ecx);  // 002615C4 mov [esp+0x18], ecx
    if (int32_t(ua) <= 0) goto loc_00261A0A;  // 002615C8 jle 0x00261A0A
    c.eax = c.esp + 0xD4u;  // 002615CE lea eax, [esp+0xD4]
    goto loc_002615E0;  // 002615D5 jmp 0x002615E0
loc_002615E0:
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 002615E0 movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 002615E5 mulss xmm0, [esi]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002615E9 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x48u));  // 002615EE mulss xmm1, [ebx+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002615F3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax));  // 002615F7 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x44u));  // 002615FB mulss xmm1, [ebx+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00261600 addss xmm0, xmm1
    if (c.xmm[0].f[0] >= F(0x83EBF8u)) {  // 0026160B jb 0x0026161E
        c.ecx = c.ecx + 1u;  // 0026160D inc ecx
        c.eax = c.eax + 0x10u;  // 0026160E add eax, 0x10
        if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002615E0;  // 00261613 jl 0x002615E0
        W32(c.esp + 0x18u, c.ecx);  // 00261615 mov [esp+0x18], ecx
        goto loc_00261A0A;  // 00261619 jmp 0x00261A0A
    }
    c.edx = R32(c.esp + 0x10u);  // 0026161E mov edx, [esp+0x10]
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 00261622 movss xmm1, dword ptr [edx+0x08]
    c.eax = c.ecx;  // 00261627 mov eax, ecx
    c.eax = c.eax << 4u;  // 00261629 shl eax, 0x04
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + c.eax * 1 + 0xD8u));  // 0026162C mulss xmm1, [esp+eax*1+0xD8]
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0xD4u));  // 00261635 movss xmm0, dword ptr [esp+eax*1+0xD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 0026163E mulss xmm0, [edx+0x04]
    c.edi = c.esp + c.eax * 1 + 0xD0u;  // 00261643 lea edi, [esp+eax*1+0xD0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026164A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi));  // 0026164E movss xmm1, dword ptr [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00261652 mulss xmm1, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00261656 addss xmm0, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.ecx);  // 0026165D mov [esp+0x18], ecx
    if (fa > fb) {  // 00261661 jbe 0x0026166D
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE34u));  // 00261663 mulss xmm0, [0x0083EE34]
        goto loc_00261675;  // 0026166B jmp 0x00261675
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE30u));  // 0026166D mulss xmm0, [0x0083EE30]
loc_00261675:
    LoadSS(c, 1, R32(c.edi));  // 00261675 movss xmm1, dword ptr [edi]
    LoadSS(c, 4, R32(c.edx));  // 00261679 movss xmm4, dword ptr [edx]
    LoadSS(c, 5, R32(c.edx + 0x4u));  // 0026167D movss xmm5, dword ptr [edx+0x04]
    LoadSS(c, 6, R32(c.edx + 0x8u));  // 00261682 movss xmm6, dword ptr [edx+0x08]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00261687 movss xmm2, dword ptr [esp+0x38]
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 0026168D movss xmm3, dword ptr [edi+0x04]
    LoadSS(c, 7, R32(c.edi));  // 00261692 movss xmm7, dword ptr [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00261696 mulss xmm1, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0026169A subss xmm4, xmm1
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 0026169E movss xmm1, dword ptr [edi+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002616A3 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 002616A7 mulss xmm0, [edi+0x08]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 002616AC subss xmm6, xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 002616B0 movss xmm0, dword ptr [edi+0x08]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 002616B5 subss xmm5, xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 002616B9 movss xmm1, dword ptr [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002616BF mulss xmm0, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002616C3 mulss xmm3, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002616C7 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002616CB movss xmm3, dword ptr [esp+0x30]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002616D1 mulss xmm7, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002616D5 addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 002616D9 xorps xmm7, xmm7
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 002616DF movss [esp+0x40], xmm4
    W32(c.esp + 0x44u, c.xmm[5].u[0]);  // 002616E5 movss [esp+0x44], xmm5
    W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 002616EB movss [esp+0x48], xmm6
    if (fa > fb) {  // 002616F1 jbe 0x002616FD
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE34u));  // 002616F3 mulss xmm0, [0x0083EE34]
        goto loc_00261705;  // 002616FB jmp 0x00261705
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE30u));  // 002616FD mulss xmm0, [0x0083EE30]
loc_00261705:
    LoadSS(c, 7, R32(c.edi));  // 00261705 movss xmm7, dword ptr [edi]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 00261709 mulss xmm7, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0026170D subss xmm3, xmm7
    LoadSS(c, 7, R32(c.edi + 0x4u));  // 00261711 movss xmm7, dword ptr [edi+0x04]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 00261716 mulss xmm7, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0026171A subss xmm1, xmm7
    LoadSS(c, 7, R32(c.edi + 0x8u));  // 0026171E movss xmm7, dword ptr [edi+0x08]
    c.esi = c.esp + c.eax * 1 + 0xD8u;  // 00261723 lea esi, [esp+eax*1+0xD8]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0026172A mulss xmm7, xmm0
    c.ecx = 0u;  // 0026172E xor ecx, ecx
    c.eax = c.esp + c.eax * 1 + 0xD4u;  // 00261730 lea eax, [esp+eax*1+0xD4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 00261737 subss xmm2, xmm7
    W32(c.esp + 0x58u, c.esi);  // 0026173B mov [esp+0x58], esi
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0026173F movss [esp+0x68], xmm2
    W32(c.esp + 0x2Cu, c.ecx);  // 00261745 mov [esp+0x2C], ecx
    W32(c.esp + 0x5Cu, c.eax);  // 00261749 mov [esp+0x5C], eax
    c.esi = c.esp + 0xD8u;  // 0026174D lea esi, [esp+0xD8]
loc_00261754:
    if (c.ecx == R32(c.esp + 0x18u)) goto loc_002619D4;  // 00261758 jz 0x002619D4
    c.xmm[2] = M128(c.esi + 0xFFFFFFF8u);  // 0026175E movaps xmm2, [esi-0x08]
    c.xmm[0] = M128(c.esp + 0x40u);  // 00261762 movaps xmm0, [esp+0x40]
    MulPs(c.xmm[0], c.xmm[2]);  // 00261767 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0026176A movaps xmm2, xmm0
    c.xmm[7] = c.xmm[0];  // 0026176D movaps xmm7, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00261770 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 00261774 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00261778 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026177C addss xmm0, xmm2
    M128(c.esp + 0x120u) = c.xmm[0];  // 00261780 movaps [esp+0x120], xmm0
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 00261788 movss xmm0, dword ptr [esp+0x120]
    if (c.xmm[0].f[0] >= F(0x83EBF8u)) goto loc_002619CE;  // 00261798 jnb 0x002619CE
    c.xmm[0] = c.xmm[4];  // 0026179E movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi - 0x8u));  // 002617A1 mulss xmm0, [esi-0x08]
    c.xmm[2] = c.xmm[5];  // 002617A6 movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi - 0x4u));  // 002617A9 mulss xmm2, [esi-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002617AE addss xmm0, xmm2
    c.xmm[2] = c.xmm[6];  // 002617B2 movaps xmm2, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi));  // 002617B5 mulss xmm2, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002617B9 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002617BD xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002617C3 jbe 0x002617CF
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE34u));  // 002617C5 mulss xmm0, [0x0083EE34]
        goto loc_002617D7;  // 002617CD jmp 0x002617D7
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE30u));  // 002617CF mulss xmm0, [0x0083EE30]
loc_002617D7:
    LoadSS(c, 2, R32(c.esi - 0x8u));  // 002617D7 movss xmm2, dword ptr [esi-0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002617DC mulss xmm2, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002617E0 subss xmm4, xmm2
    LoadSS(c, 2, R32(c.esi - 0x4u));  // 002617E4 movss xmm2, dword ptr [esi-0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002617E9 mulss xmm2, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 002617ED subss xmm5, xmm2
    LoadSS(c, 2, R32(c.esi));  // 002617F1 movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002617F5 mulss xmm2, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 002617F9 subss xmm6, xmm2
    c.xmm[0] = c.xmm[3];  // 002617FD movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi - 0x8u));  // 00261800 mulss xmm0, [esi-0x08]
    c.xmm[2] = c.xmm[1];  // 00261805 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi - 0x4u));  // 00261808 mulss xmm2, [esi-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026180D addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 00261811 movss xmm2, dword ptr [esp+0x68]
    c.xmm[7] = c.xmm[2];  // 00261817 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esi));  // 0026181A mulss xmm7, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0026181E addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 00261822 xorps xmm7, xmm7
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00261828 movss [esp+0x40], xmm4
    W32(c.esp + 0x44u, c.xmm[5].u[0]);  // 0026182E movss [esp+0x44], xmm5
    W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 00261834 movss [esp+0x48], xmm6
    if (fa > fb) {  // 0026183A jbe 0x00261846
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE34u));  // 0026183C mulss xmm0, [0x0083EE34]
        goto loc_0026184E;  // 00261844 jmp 0x0026184E
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE30u));  // 00261846 mulss xmm0, [0x0083EE30]
loc_0026184E:
    c.eax = R32(c.esp + 0x5Cu);  // 0026184E mov eax, [esp+0x5C]
    c.xmm[7] = c.xmm[0];  // 00261852 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esi - 0x8u));  // 00261855 mulss xmm7, [esi-0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0026185A subss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 0026185E movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esi - 0x4u));  // 00261861 mulss xmm7, [esi-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi));  // 00261866 mulss xmm0, [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0026186A subss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0026186E subss xmm1, xmm7
    c.xmm[0] = c.xmm[4];  // 00261872 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00261875 mulss xmm0, [edi]
    c.xmm[7] = c.xmm[5];  // 00261879 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.eax));  // 0026187C mulss xmm7, [eax]
    c.eax = R32(c.esp + 0x58u);  // 00261880 mov eax, [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00261884 addss xmm0, xmm7
    c.xmm[7] = c.xmm[6];  // 00261888 movaps xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.eax));  // 0026188B mulss xmm7, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0026188F addss xmm0, xmm7
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0026189A movss [esp+0x68], xmm2
    if (fa >= fb) goto loc_002619D4;  // 002618A0 jnb 0x002619D4
    c.xmm[1] = M128(c.esi + 0xFFFFFFF8u);  // 002618A6 movaps xmm1, [esi-0x08]
    c.xmm[0] = M128(c.edi);  // 002618AA movaps xmm0, [edi]
    c.xmm[2] = c.xmm[0];  // 002618AD movaps xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 002618B0 movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 002618B3 shufps xmm2, xmm0, 0xC9
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 002618B7 shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 002618BB mulps xmm2, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 002618BE mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 002618C1 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002618C4 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 002618C7 shufps xmm1, xmm0, 0xC9
    c.ecx = c.esp + 0x70u;  // 002618CB lea ecx, [esp+0x70]
    M128(c.esp + 0x70u) = c.xmm[1];  // 002618CF movaps [esp+0x70], xmm1
    CallAt(c, 0x002A3180, 0x002618D9);  // 002618D4 call 0x002A3180
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 002618D9 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 002618DF movss xmm2, dword ptr [esp+0x78]
    c.edx = R32(c.esp + 0x10u);  // 002618E5 mov edx, [esp+0x10]
    LoadSS(c, 4, R32(c.edx));  // 002618E9 movss xmm4, dword ptr [edx]
    c.xmm[0] = c.xmm[1];  // 002618ED movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x44u));  // 002618F0 mulss xmm0, [ebx+0x44]
    c.xmm[3] = c.xmm[2];  // 002618F5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ebx + 0x48u));  // 002618F8 mulss xmm3, [ebx+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002618FD addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x70u));  // 00261901 movss xmm3, dword ptr [esp+0x70]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00261907 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026190B addss xmm0, xmm4
    c.xmm[6] = c.xmm[2];  // 0026190F movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00261912 mulss xmm6, xmm0
    W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 00261916 movss [esp+0x48], xmm6
    c.xmm[4] = c.xmm[3];  // 0026191C movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0026191F mulss xmm4, xmm0
    c.xmm[5] = c.xmm[1];  // 00261923 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 00261926 mulss xmm5, xmm0
    c.xmm[0] = c.xmm[3];  // 0026192A movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0026192D mulss xmm0, [esp+0x30]
    c.xmm[6] = c.xmm[1];  // 00261933 movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x34u));  // 00261936 mulss xmm6, [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0026193C addss xmm0, xmm6
    c.xmm[6] = c.xmm[2];  // 00261940 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x38u));  // 00261943 mulss xmm6, [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00261949 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 0026194D movss xmm6, dword ptr [esp+0x48]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00261953 mulss xmm2, xmm0
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00261957 movss [esp+0x40], xmm4
    W32(c.esp + 0x44u, c.xmm[5].u[0]);  // 0026195D movss [esp+0x44], xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00261963 mulss xmm3, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00261967 mulss xmm1, xmm0
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0026196B movss [esp+0x68], xmm2
    c.eax = 0u;  // 00261971 xor eax, eax
    c.ecx = c.esp + 0xD4u;  // 00261973 lea ecx, [esp+0xD4]
    // 0026197A lea ebx, [ebx] (filler)
loc_00261980:
    if (c.eax == R32(c.esp + 0x18u)) goto loc_002619BA;  // 00261984 jz 0x002619BA
    if (c.eax == R32(c.esp + 0x2Cu)) goto loc_002619BA;  // 0026198A jz 0x002619BA
    LoadSS(c, 0, R32(c.ecx - 0x4u));  // 0026198C movss xmm0, dword ptr [ecx-0x04]
    LoadSS(c, 7, R32(c.ecx + 0x4u));  // 00261991 movss xmm7, dword ptr [ecx+0x04]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 00261996 mulss xmm7, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026199A mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0026199E addss xmm0, xmm7
    c.xmm[7] = c.xmm[5];  // 002619A2 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx));  // 002619A5 mulss xmm7, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002619A9 addss xmm0, xmm7
    if (!(c.xmm[0].f[0] >= F(0x83EBF8u))) goto loc_00261A92;  // 002619B4 jb 0x00261A92
loc_002619BA:
    c.eax = c.eax + 1u;  // 002619BA inc eax
    c.ecx = c.ecx + 0x10u;  // 002619BB add ecx, 0x10
    if (int32_t(c.eax) < int32_t(R32(c.esp + 0x14u))) goto loc_00261980;  // 002619C2 jl 0x00261980
    c.edx = R32(c.esp + 0x10u);  // 002619C4 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x2Cu);  // 002619C8 mov ecx, [esp+0x2C]
    goto loc_002619D4;  // 002619CC jmp 0x002619D4
loc_002619CE:
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 002619CE movss xmm2, dword ptr [esp+0x68]
loc_002619D4:
    c.eax = R32(c.esp + 0x14u);  // 002619D4 mov eax, [esp+0x14]
    c.ecx = c.ecx + 1u;  // 002619D8 inc ecx
    c.esi = c.esi + 0x10u;  // 002619D9 add esi, 0x10
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x2Cu, c.ecx);  // 002619DE mov [esp+0x2C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00261754;  // 002619E2 jl 0x00261754
    W32(c.edx, c.xmm[4].u[0]);  // 002619E8 movss [edx], xmm4
    W32(c.ebx + 0x44u, c.xmm[5].u[0]);  // 002619EC movss [ebx+0x44], xmm5
    W32(c.ebx + 0x48u, c.xmm[6].u[0]);  // 002619F1 movss [ebx+0x48], xmm6
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 002619F6 movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002619FC movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00261A02 movss [esp+0x38], xmm2
    c.edi = c.eax;  // 00261A08 mov edi, eax
loc_00261A0A:
    c.eax = R32(c.esp + 0x28u);  // 00261A0A mov eax, [esp+0x28]
    c.eax = c.eax + 1u;  // 00261A0E inc eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x28u, c.eax);  // 00261A12 mov [esp+0x28], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002613B0;  // 00261A16 jl 0x002613B0
    c.esi = R32(c.esp + 0x10u);  // 00261A1C mov esi, [esp+0x10]
loc_00261A20:
    c.eax = R32(c.ebp + 0xCu);  // 00261A20 mov eax, [ebp+0x0C]
    if (c.eax != 0) {  // 00261A25 jz 0x00261A47
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 00261A27 movss xmm0, dword ptr [esp+0x30]
        W32(c.esi, c.xmm[0].u[0]);  // 00261A2D movss [esi], xmm0
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 00261A31 movss xmm0, dword ptr [esp+0x34]
        W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 00261A37 movss [ebx+0x44], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 00261A3C movss xmm0, dword ptr [esp+0x38]
        W32(c.ebx + 0x48u, c.xmm[0].u[0]);  // 00261A42 movss [ebx+0x48], xmm0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00261A47 mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 00261A4D jnz 0x00261A57
        c.eax = R32(c.esp + 0x28u);  // 00261A4F mov eax, [esp+0x28]
        if (c.eax != 0) goto loc_00261A68;  // 00261A55 jnz 0x00261A68
    }
    c.eax = 0u;  // 00261A57 xor eax, eax
    c.edi = Pop(c);  // 00261A59 pop edi
    c.esi = Pop(c);  // 00261A5A pop esi
    c.ebx = Pop(c);  // 00261A5B pop ebx
    c.esp = c.ebp;  // 00261A5C mov esp, ebp
    c.ebp = Pop(c);  // 00261A5E pop ebp
    return Ret(c);  // 00261A5F ret
loc_00261A60:
    c.xmm[0] = X86Xmm{};  // 00261A60 xorps xmm0, xmm0
    W32(c.ebx + 0x48u, c.xmm[0].u[0]);  // 00261A63 movss [ebx+0x48], xmm0
loc_00261A68:
    c.eax = 0x1u;  // 00261A68 mov eax, 0x01
    c.edi = Pop(c);  // 00261A6D pop edi
    c.esi = Pop(c);  // 00261A6E pop esi
    c.ebx = Pop(c);  // 00261A6F pop ebx
    c.esp = c.ebp;  // 00261A70 mov esp, ebp
    c.ebp = Pop(c);  // 00261A72 pop ebp
    return Ret(c);  // 00261A73 ret
loc_00261A74:
    c.ecx = R32(c.esp + 0x1Cu);  // 00261A74 mov ecx, [esp+0x1C]
    W32(c.ebx + 0x48u, c.xmm[3].u[0]);  // 00261A78 movss [ebx+0x48], xmm3
    ua = c.ecx;
    W32(c.ebx + 0x44u, c.xmm[3].u[0]);  // 00261A7F movss [ebx+0x44], xmm3
    W32(c.esi, c.xmm[3].u[0]);  // 00261A84 movss [esi], xmm3
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 00261A88 setz al
    c.edi = Pop(c);  // 00261A8B pop edi
    c.esi = Pop(c);  // 00261A8C pop esi
    c.ebx = Pop(c);  // 00261A8D pop ebx
    c.esp = c.ebp;  // 00261A8E mov esp, ebp
    c.ebp = Pop(c);  // 00261A90 pop ebp
    return Ret(c);  // 00261A91 ret
loc_00261A92:
    c.xmm[0] = X86Xmm{};  // 00261A92 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00261A95 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00261A99 pop edi
    W32(c.ebx + 0x48u, c.xmm[0].u[0]);  // 00261A9A movss [ebx+0x48], xmm0
    c.eax = 0u;  // 00261A9F xor eax, eax
    W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 00261AA1 movss [ebx+0x44], xmm0
    ua = c.ecx;
    c.esi = Pop(c);  // 00261AA8 pop esi
    W32(c.edx, c.xmm[0].u[0]);  // 00261AA9 movss [edx], xmm0
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 00261AAD setz al
    c.ebx = Pop(c);  // 00261AB0 pop ebx
    c.esp = c.ebp;  // 00261AB1 mov esp, ebp
    c.ebp = Pop(c);  // 00261AB3 pop ebp
    return Ret(c);  // 00261AB4 ret
}

// G_TryPushingEntity (00267020)
// G_TryPushingEntity: ent moved by the pusher's move (eax) and turned about the pusher's origin by its amove (the
// transposed axes of amove, right negated). A pusher with contents flag 0x4000000 pushes only what stands on it. Where
// the entity is not blocked there it goes (PushedTo). Otherwise, while half its size (+0xf0, x87) is over 4 and over 0,
// it is tried at offsets in shells: z by -a..+a for a = 0, 4, 8, ..., x by -c..+c and y by -e..+e for c, e = 4, 8, ...
// below that half size, stepping by 2a, 2c and 2e (an offset of 0 in z tried once). No place free: 0 when the entity is
// blocked where it stands, else it loses its ground entity and stays (1, pushed_p left as it is). The frame, locals
// and calls sit where the game's do
void G_TryPushingEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00267020 push ebp
    c.ebp = c.esp;  // 00267021 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00267023 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00267026 sub esp, 0x94
    c.ecx = R32(c.ebp + 0xCu);  // 0026702C mov ecx, [ebp+0x0C]
    ua = R32(c.ecx + 0x10u); ub = 0x4000000u;
    Push(c, c.ebx);  // 00267036 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00267037 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0026703A push esi
    Push(c, c.edi);  // 0026703B push edi
    if ((ua & ub) != 0) {  // 0026703C jz 0x0026704D
        c.edx = R32(c.ebx + 0xCu);  // 0026703E mov edx, [ebx+0x0C]
        if (c.edx != R32(c.ecx + 0x224u)) goto loc_00267649;  // 00267047 jnz 0x00267649
    }
    LoadSS(c, 0, R32(c.eax));  // 0026704D movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x140u));  // 00267051 addss xmm0, [ebx+0x140]
    c.ecx = R32(c.ebp + 0x10u);  // 00267059 mov ecx, [ebp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026705C movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00267062 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x144u));  // 00267067 addss xmm0, [ebx+0x144]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026706F movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00267075 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x148u));  // 0026707A addss xmm0, [ebx+0x148]
    c.eax = c.esp + 0x58u;  // 00267082 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00267086 push eax
    Push(c, c.ecx);  // 00267087 push ecx
    c.esi = c.esp + 0x78u;  // 00267088 lea esi, [esp+0x78]
    c.edi = c.esp + 0x6Cu;  // 0026708C lea edi, [esp+0x6C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00267090 movss [esp+0x30], xmm0
    CallAt(c, 0x002A2AF0, 0x0026709B);  // 00267096 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0026709B xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0026709E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x6Cu);  // 002670A1 subss xmm1, [esp+0x6C]
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 002670A7 movss [esp+0x6C], xmm1
    c.xmm[1] = c.xmm[0];  // 002670AD movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x70u);  // 002670B0 subss xmm1, [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x74u);  // 002670B6 subss xmm0, [esp+0x74]
    c.esp = c.esp + 0x8u;  // 002670BC add esp, 0x08
    c.edi = 0u;  // 002670BF xor edi, edi
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 002670C1 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002670C7 movss [esp+0x6C], xmm0
    c.eax = 0u;  // 002670CD xor eax, eax
    c.ecx = c.esp + 0x80u;  // 002670CF lea ecx, [esp+0x80]
    goto loc_002670E0;  // 002670D6 jmp 0x002670E0
loc_002670E0:
    c.edx = R32(c.esp + c.eax * 4 + 0x58u);  // 002670E0 mov edx, [esp+eax*4+0x58]
    W32(c.ecx - 0x4u, c.edx);  // 002670E4 mov [ecx-0x04], edx
    c.edx = R32(c.esp + c.eax * 4 + 0x64u);  // 002670E7 mov edx, [esp+eax*4+0x64]
    W32(c.ecx, c.edx);  // 002670EB mov [ecx], edx
    c.edx = R32(c.esp + c.eax * 4 + 0x70u);  // 002670ED mov edx, [esp+eax*4+0x70]
    W32(c.ecx + 0x4u, c.edx);  // 002670F1 mov [ecx+0x04], edx
    c.eax = c.eax + 1u;  // 002670F4 inc eax
    c.ecx = c.ecx + 0xCu;  // 002670F5 add ecx, 0x0C
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_002670E0;  // 002670FB jl 0x002670E0
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 002670FD movss xmm6, dword ptr [esp+0x20]
    c.esi = R32(c.ebp + 0xCu);  // 00267103 mov esi, [ebp+0x0C]
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 00267106 movss xmm5, dword ptr [esp+0x28]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esi + 0x148u);  // 0026710C subss xmm5, [esi+0x148]
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 00267114 movss xmm1, dword ptr [esp+0x84]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 0026711D movss xmm4, dword ptr [esp+0x24]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esi + 0x144u);  // 00267123 subss xmm4, [esi+0x144]
    LoadSS(c, 2, R32(c.esp + 0x8Cu));  // 0026712B movss xmm2, dword ptr [esp+0x8C]
    LoadSS(c, 7, R32(c.esp + 0x98u));  // 00267134 movss xmm7, dword ptr [esp+0x98]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0026713D mulss xmm1, xmm5
    c.xmm[3] = c.xmm[6];  // 00267141 movaps xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x140u);  // 00267144 subss xmm3, [esi+0x140]
    c.xmm[0] = c.xmm[3];  // 0026714C movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 0026714F mulss xmm0, [esp+0x7C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00267155 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 00267159 movss xmm1, dword ptr [esp+0x80]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00267162 mulss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00267166 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 0026716A movss xmm1, dword ptr [esp+0x90]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00267173 mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00267177 mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0026717B addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x88u));  // 0026717F movss xmm2, dword ptr [esp+0x88]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00267188 mulss xmm2, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0026718C addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x9Cu));  // 00267190 movss xmm2, dword ptr [esp+0x9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00267199 subss xmm0, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0026719D addss xmm6, xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002671A1 movss xmm0, dword ptr [esp+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002671A7 mulss xmm2, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002671AB mulss xmm7, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002671AF addss xmm2, xmm7
    LoadSS(c, 7, R32(c.esp + 0x94u));  // 002671B3 movss xmm7, dword ptr [esp+0x94]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002671BC subss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002671C0 addss xmm0, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002671C4 mulss xmm7, xmm3
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002671C8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002671CE movss xmm0, dword ptr [esp+0x28]
    c.eax = c.esp + 0x20u;  // 002671D4 lea eax, [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002671D8 addss xmm2, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 002671DC subss xmm2, xmm5
    Push(c, c.eax);  // 002671E0 push eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002671E1 addss xmm0, xmm2
    c.eax = c.ebx;  // 002671E5 mov eax, ebx
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 002671E7 movss [esp+0x24], xmm6
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002671ED movss [esp+0x2C], xmm0
    CallAt(c, 0x00262BE0, 0x002671F8);  // 002671F3 call 0x00262BE0
    c.esp = c.esp + 0x4u;  // 002671F8 add esp, 0x04
    if (c.eax == 0) {  // 002671FD jnz 0x0026729F
        c.ecx = R32(c.ebx + 0xCu);  // 00267203 mov ecx, [ebx+0x0C]
        if (c.ecx != R32(c.esi + 0x224u)) {  // 0026720C jz 0x00267211
            W32(c.ebx + 0xCu, c.edi);  // 0026720E mov [ebx+0x0C], edi
        }
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00267211 movss xmm0, dword ptr [esp+0x20]
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 00267217 movss xmm1, dword ptr [esp+0x24]
        LoadSS(c, 2, R32(c.esp + 0x28u));  // 0026721D movss xmm2, dword ptr [esp+0x28]
        W32(c.ebx + 0x140u, c.xmm[0].u[0]);  // 00267223 movss [ebx+0x140], xmm0
        W32(c.ebx + 0x144u, c.xmm[1].u[0]);  // 0026722B movss [ebx+0x144], xmm1
        W32(c.ebx + 0x148u, c.xmm[2].u[0]);  // 00267233 movss [ebx+0x148], xmm2
        c.eax = R32(c.ebx + 0x23Cu);  // 0026723B mov eax, [ebx+0x23C]
        ua = c.eax; ub = c.edi;
        W32(c.ebx + 0x20u, c.xmm[0].u[0]);  // 00267243 movss [ebx+0x20], xmm0
        W32(c.ebx + 0x24u, c.xmm[1].u[0]);  // 00267248 movss [ebx+0x24], xmm1
        W32(c.ebx + 0x28u, c.xmm[2].u[0]);  // 0026724D movss [ebx+0x28], xmm2
        if (ua == ub) goto loc_002675BE;  // 00267252 jz 0x002675BE
        c.edx = R32(c.ebp + 0x10u);  // 00267258 mov edx, [ebp+0x10]
        LoadSS(c, 3, R32(c.edx + 0x4u));  // 0026725B movss xmm3, dword ptr [edx+0x04]
        c.edx = R32(c.eax + 0x58u);  // 00267260 mov edx, [eax+0x58]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBD8u));  // 00267263 mulss xmm3, [0x0083EBD8]
        c.ecx = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 0026726B cvttss2si ecx, xmm3
        c.ecx = c.ecx & 0xFFFFu;  // 0026726F and ecx, 0xFFFF
        c.edx = c.edx + c.ecx;  // 00267275 add edx, ecx
        W32(c.eax + 0x58u, c.edx);  // 00267277 mov [eax+0x58], edx
        c.edx = R32(c.ebx + 0x23Cu);  // 0026727A mov edx, [ebx+0x23C]
        W32(c.edx, c.xmm[0].u[0]);  // 00267280 movss [edx], xmm0
        c.eax = R32(c.ebx + 0x23Cu);  // 00267284 mov eax, [ebx+0x23C]
        W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0026728A movss [eax+0x04], xmm1
        c.ecx = R32(c.ebx + 0x23Cu);  // 0026728F mov ecx, [ebx+0x23C]
        W32(c.ecx + 0x8u, c.xmm[2].u[0]);  // 00267295 movss [ecx+0x08], xmm2
        goto loc_00267636;  // 0026729A jmp 0x00267636
    }
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 0026729F fld [ebx+0xF0]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 002672A5 fdiv [0x0083ED38]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002672AB fstp [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83F1E0u); x87_push(c, kernel::G<double>(ea)); }  // 002672AF fld [0x0083F1E0]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, kernel::G<double>(ea)); }  // 002672B5 fld [esp+0x38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002672B9 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002672BB fstp st0
    if (!(da > db)) goto loc_00267501;  // 002672BD jbe 0x00267501
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002672C3 fld [0x0083ED20]
    c.xmm[4] = X86Xmm{};  // 002672C9 xorps xmm4, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, kernel::G<double>(ea)); }  // 002672CC fld [esp+0x38]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 002672D0 movss [esp+0x18], xmm4
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002672D6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002672D8 fstp st0
    if (!(da > db)) goto loc_00267501;  // 002672DA jbe 0x00267501
loc_002672E0:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002672E0 movss xmm1, dword ptr [esp+0x18]
    c.xmm[5] = c.xmm[4];  // 002672E6 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 002672E9 subss xmm5, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x38u, c.xmm[5].u[0]);  // 002672F0 movss [esp+0x38], xmm5
    if (!(fa >= fb)) goto loc_002674D9;  // 002672F6 jb 0x002674D9
    goto loc_00267310;  // 002672FC jmp 0x00267310
loc_002672FE:
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 002672FE movss xmm5, dword ptr [esp+0x38]
    goto loc_00267310;  // 00267304 jmp 0x00267310
loc_00267310:
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 00267310 fld [ebx+0xF0]
    LoadSS(c, 3, R32(0x83100Cu));  // 00267316 movss xmm3, dword ptr [0x0083100C]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0026731E fdiv [0x0083ED38]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 00267324 movss [esp+0x14], xmm3
    { uint32_t ea = (uint32_t)(0x83F1E0u); x87_push(c, kernel::G<double>(ea)); }  // 0026732A fld [0x0083F1E0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00267330 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00267332 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00267334 fstp st0
    if (!(da > db)) goto loc_002674B2;  // 00267336 jbe 0x002674B2
    goto loc_00267344;  // 0026733C jmp 0x00267344
loc_0026733E:
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0026733E movss xmm3, dword ptr [esp+0x14]
loc_00267344:
    c.xmm[2] = c.xmm[4];  // 00267344 movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00267347 subss xmm2, xmm3
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0026734E movss [esp+0x30], xmm2
    if (!(fa >= fb)) goto loc_0026748A;  // 00267354 jb 0x0026748A
    goto loc_00267362;  // 0026735A jmp 0x00267362
loc_0026735C:
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0026735C movss xmm2, dword ptr [esp+0x30]
loc_00267362:
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 00267362 fld [ebx+0xF0]
    LoadSS(c, 1, R32(0x83100Cu));  // 00267368 movss xmm1, dword ptr [0x0083100C]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00267370 fdiv [0x0083ED38]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00267376 movss [esp+0x1C], xmm1
    { uint32_t ea = (uint32_t)(0x83F1E0u); x87_push(c, kernel::G<double>(ea)); }  // 0026737C fld [0x0083F1E0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00267382 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00267384 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00267386 fstp st0
    if (!(da > db)) goto loc_00267466;  // 00267388 jbe 0x00267466
    goto loc_00267396;  // 0026738E jmp 0x00267396
loc_00267390:
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00267390 movss xmm1, dword ptr [esp+0x1C]
loc_00267396:
    c.xmm[0] = c.xmm[4];  // 00267396 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00267399 subss xmm0, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002673A0 movss [esp+0x34], xmm0
    if (!(fa >= fb)) goto loc_0026743E;  // 002673A6 jb 0x0026743E
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002673AC movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002673B2 addss xmm1, xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002673B6 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002673BC movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002673C2 addss xmm1, xmm5
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002673C6 movss [esp+0x48], xmm1
    goto loc_002673E0;  // 002673CC jmp 0x002673E0
loc_002673CE:
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002673CE movss xmm0, dword ptr [esp+0x34]
    goto loc_002673E0;  // 002673D4 jmp 0x002673E0
loc_002673E0:
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002673E0 movss xmm1, dword ptr [esp+0x24]
    c.ecx = c.esp + 0x40u;  // 002673E6 lea ecx, [esp+0x40]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002673EA addss xmm1, xmm0
    Push(c, c.ecx);  // 002673EE push ecx
    c.eax = c.ebx;  // 002673EF mov eax, ebx
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002673F1 movss [esp+0x48], xmm1
    CallAt(c, 0x00262BE0, 0x002673FC);  // 002673F7 call 0x00262BE0
    c.esp = c.esp + 0x4u;  // 002673FC add esp, 0x04
    if (c.eax == 0) goto loc_00267529;  // 00267401 jz 0x00267529
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00267407 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[0] = c.xmm[1];  // 0026740D movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00267410 mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00267418 addss xmm0, [esp+0x34]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00267421 movss [esp+0x34], xmm0
    if (fa >= fb) goto loc_002673CE;  // 00267427 jnb 0x002673CE
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00267429 movss xmm2, dword ptr [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0026742F movss xmm3, dword ptr [esp+0x14]
    c.xmm[4] = X86Xmm{};  // 00267435 xorps xmm4, xmm4
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 00267438 movss xmm5, dword ptr [esp+0x38]
loc_0026743E:
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0026743E fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83100Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00267442 fadd [0x0083100C]
    FstpF(c, c.esp + 0x1Cu);  // 00267448 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0026744C fld [esp+0x1C]
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 00267450 fld [ebx+0xF0]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00267456 fdiv [0x0083ED38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026745C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026745E fstp st0
    if (da > db) goto loc_00267390;  // 00267460 jnbe 0x00267390
loc_00267466:
    c.xmm[0] = c.xmm[3];  // 00267466 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 00267469 mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00267471 addss xmm0, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00267478 movss [esp+0x30], xmm0
    if (fa >= fb) goto loc_0026735C;  // 0026747E jnb 0x0026735C
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00267484 movss xmm1, dword ptr [esp+0x18]
loc_0026748A:
    x87_push(c, double(F(c.esp + 0x14u)));  // 0026748A fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83100Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026748E fadd [0x0083100C]
    FstpF(c, c.esp + 0x14u);  // 00267494 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00267498 fld [esp+0x14]
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 0026749C fld [ebx+0xF0]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 002674A2 fdiv [0x0083ED38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002674A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002674AA fstp st0
    if (da > db) goto loc_0026733E;  // 002674AC jnbe 0x0026733E
loc_002674B2:
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[4].f[0]));  // 002674B5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002674D9;  // 002674B9 jnp 0x002674D9
    c.xmm[0] = c.xmm[1];  // 002674BB movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 002674BE mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002674C6 addss xmm0, xmm5
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002674CD movss [esp+0x38], xmm0
    if (fa >= fb) goto loc_002672FE;  // 002674D3 jnb 0x002672FE
loc_002674D9:
    x87_push(c, double(F(c.esp + 0x18u)));  // 002674D9 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83100Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002674DD fadd [0x0083100C]
    FstpF(c, c.esp + 0x18u);  // 002674E3 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002674E7 fld [esp+0x18]
    x87_push(c, double(F(c.ebx + 0xF0u)));  // 002674EB fld [ebx+0xF0]
    { uint32_t ea = (uint32_t)(0x83ED38u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 002674F1 fdiv [0x0083ED38]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002674F7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002674F9 fstp st0
    if (da > db) goto loc_002672E0;  // 002674FB jnbe 0x002672E0
loc_00267501:
    c.eax = c.ebx + 0x140u;  // 00267501 lea eax, [ebx+0x140]
    Push(c, c.eax);  // 00267507 push eax
    c.eax = c.ebx;  // 00267508 mov eax, ebx
    CallAt(c, 0x00262BE0, 0x0026750F);  // 0026750A call 0x00262BE0
    c.esp = c.esp + 0x4u;  // 0026750F add esp, 0x04
    if (c.eax != 0) goto loc_00267649;  // 00267514 jnz 0x00267649
    W32(c.ebx + 0xCu, c.edi);  // 0026751A mov [ebx+0x0C], edi
    c.eax = 0x1u;  // 0026751D mov eax, 0x01
    c.edi = Pop(c);  // 00267522 pop edi
    c.esi = Pop(c);  // 00267523 pop esi
    c.ebx = Pop(c);  // 00267524 pop ebx
    c.esp = c.ebp;  // 00267525 mov esp, ebp
    c.ebp = Pop(c);  // 00267527 pop ebp
    return Ret(c);  // 00267528 ret
loc_00267529:
    c.edx = R32(c.ebx + 0xCu);  // 00267529 mov edx, [ebx+0x0C]
    if (c.edx != R32(c.esi + 0x224u)) {  // 00267532 jz 0x00267537
        W32(c.ebx + 0xCu, c.edi);  // 00267534 mov [ebx+0x0C], edi
    }
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00267537 movss xmm1, dword ptr [esp+0x40]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026753D movss xmm0, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00267543 movss xmm2, dword ptr [esp+0x48]
    W32(c.ebx + 0x140u, c.xmm[1].u[0]);  // 00267549 movss [ebx+0x140], xmm1
    W32(c.ebx + 0x144u, c.xmm[0].u[0]);  // 00267551 movss [ebx+0x144], xmm0
    W32(c.ebx + 0x148u, c.xmm[2].u[0]);  // 00267559 movss [ebx+0x148], xmm2
    c.eax = R32(c.ebx + 0x23Cu);  // 00267561 mov eax, [ebx+0x23C]
    ua = c.eax; ub = c.edi;
    W32(c.ebx + 0x20u, c.xmm[1].u[0]);  // 00267569 movss [ebx+0x20], xmm1
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 0026756E movss [ebx+0x24], xmm0
    W32(c.ebx + 0x28u, c.xmm[2].u[0]);  // 00267573 movss [ebx+0x28], xmm2
    if (ua == ub) goto loc_002675BE;  // 00267578 jz 0x002675BE
    c.ecx = R32(c.ebp + 0x10u);  // 0026757A mov ecx, [ebp+0x10]
    LoadSS(c, 3, R32(c.ecx + 0x4u));  // 0026757D movss xmm3, dword ptr [ecx+0x04]
    c.ecx = R32(c.eax + 0x58u);  // 00267582 mov ecx, [eax+0x58]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBD8u));  // 00267585 mulss xmm3, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 0026758D cvttss2si edx, xmm3
    c.edx = c.edx & 0xFFFFu;  // 00267591 and edx, 0xFFFF
    c.ecx = c.ecx + c.edx;  // 00267597 add ecx, edx
    W32(c.eax + 0x58u, c.ecx);  // 00267599 mov [eax+0x58], ecx
    c.eax = R32(c.ebx + 0x23Cu);  // 0026759C mov eax, [ebx+0x23C]
    W32(c.eax, c.xmm[1].u[0]);  // 002675A2 movss [eax], xmm1
    c.ecx = R32(c.ebx + 0x23Cu);  // 002675A6 mov ecx, [ebx+0x23C]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002675AC movss [ecx+0x04], xmm0
    c.edx = R32(c.ebx + 0x23Cu);  // 002675B1 mov edx, [ebx+0x23C]
    W32(c.edx + 0x8u, c.xmm[2].u[0]);  // 002675B7 movss [edx+0x08], xmm2
    goto loc_00267636;  // 002675BC jmp 0x00267636
loc_002675BE:
    c.eax = R32(c.ebx + 0x240u);  // 002675BE mov eax, [ebx+0x240]
    if (c.eax == c.edi) goto loc_00267636;  // 002675C6 jz 0x00267636
    c.ecx = R32(c.ebp + 0x10u);  // 002675C8 mov ecx, [ebp+0x10]
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002675CB movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x138u));  // 002675D0 addss xmm0, [eax+0x138]
    LoadSS(c, 1, R32(0x83EBD8u));  // 002675D8 movss xmm1, dword ptr [0x0083EBD8]
    LoadSS(c, 2, R32(0x83EBD4u));  // 002675E0 movss xmm2, dword ptr [0x0083EBD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002675E8 mulss xmm0, xmm1
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002675EC cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 002675F0 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002675F6 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002675FA mulss xmm0, xmm2
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 002675FE movss [eax+0x138], xmm0
    c.ebx = R32(c.ebx + 0x240u);  // 00267606 mov ebx, [ebx+0x240]
    LoadSS(c, 0, R32(c.ebx + 0x14Cu));  // 0026760C movss xmm0, dword ptr [ebx+0x14C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00267614 addss xmm0, [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00267619 mulss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026761D cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 00267621 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00267626 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026762A mulss xmm0, xmm2
    W32(c.ebx + 0x14Cu, c.xmm[0].u[0]);  // 0026762E movss [ebx+0x14C], xmm0
loc_00267636:
    W32(0x95BEF8u, R32(0x95BEF8u) + 0x14u);  // 00267636 add dword ptr [0x0095BEF8], 0x14
    c.eax = 0x1u;  // 0026763D mov eax, 0x01
    c.edi = Pop(c);  // 00267642 pop edi
    c.esi = Pop(c);  // 00267643 pop esi
    c.ebx = Pop(c);  // 00267644 pop ebx
    c.esp = c.ebp;  // 00267645 mov esp, ebp
    c.ebp = Pop(c);  // 00267647 pop ebp
    return Ret(c);  // 00267648 ret
loc_00267649:
    c.edi = Pop(c);  // 00267649 pop edi
    c.esi = Pop(c);  // 0026764A pop esi
    c.eax = 0u;  // 0026764B xor eax, eax
    c.ebx = Pop(c);  // 0026764D pop ebx
    c.esp = c.ebp;  // 0026764E mov esp, ebp
    c.ebp = Pop(c);  // 00267650 pop ebp
    return Ret(c);  // 00267651 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0025B950) { decomp::exact::Vehicle_Controller(ctx); }
DECOMP_FUNC(002611E0) { decomp::exact::Vehicle_PlaneSlideMove(ctx); }
DECOMP_FUNC(00267020) { decomp::exact::G_TryPushingEntity(ctx); }
