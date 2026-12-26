// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] * b.f[i]; }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] + b.f[i]; }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Movss (00044BC0)
void Movss(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044BC0 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00044BC4 movss xmm0, dword ptr [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044BCA imul eax, eax, 0xD0
    W32(c.eax + 0x901B30u, c.xmm[0].u[0]);  // 00044BD0 movss [eax+0x901B30], xmm0
    return Ret(c);  // 00044BD8 ret
}

// Movss_00044BE0 (00044BE0)
void Movss_00044BE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044BE0 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00044BE4 movss xmm0, dword ptr [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044BEA imul eax, eax, 0xD0
    W32(c.eax + 0x901B34u, c.xmm[0].u[0]);  // 00044BF0 movss [eax+0x901B34], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044BF8 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x901B38u, c.xmm[0].u[0]);  // 00044BFE movss [eax+0x901B38], xmm0
    return Ret(c);  // 00044C06 ret
}

// OceanPair (00044C10)
// the ocean's pair setters (set, which, x, y; cdecl): set, eax the set's offset and xmm0 y; ignored, eax which - 2
// (the three-way ones, as their switch leaves it) or which, xmm0 unchanged
void OceanPair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00044C10 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00044C14 sub eax, 0x00
    if (ua != ub) {  // 00044C17 jz 0x00044C6D
        c.eax = c.eax - 1u;  // 00044C19 dec eax
        if (c.eax != 0) {  // 00044C1A jz 0x00044C46
            c.eax = c.eax - 1u;  // 00044C1C dec eax
            if (c.eax != 0) goto loc_00044C93;  // 00044C1D jnz 0x00044C93
            c.eax = R32(c.esp + 0x4u);  // 00044C1F mov eax, [esp+0x04]
            LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044C23 movss xmm0, dword ptr [esp+0x0C]
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044C29 imul eax, eax, 0xD0
            W32(c.eax + 0x901B50u, c.xmm[0].u[0]);  // 00044C2F movss [eax+0x901B50], xmm0
            LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044C37 movss xmm0, dword ptr [esp+0x10]
            W32(c.eax + 0x901B54u, c.xmm[0].u[0]);  // 00044C3D movss [eax+0x901B54], xmm0
            return Ret(c);  // 00044C45 ret
        }
        c.eax = R32(c.esp + 0x4u);  // 00044C46 mov eax, [esp+0x04]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044C4A movss xmm0, dword ptr [esp+0x0C]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044C50 imul eax, eax, 0xD0
        W32(c.eax + 0x901B48u, c.xmm[0].u[0]);  // 00044C56 movss [eax+0x901B48], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044C5E movss xmm0, dword ptr [esp+0x10]
        W32(c.eax + 0x901B4Cu, c.xmm[0].u[0]);  // 00044C64 movss [eax+0x901B4C], xmm0
        return Ret(c);  // 00044C6C ret
    }
    c.eax = R32(c.esp + 0x4u);  // 00044C6D mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044C71 movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044C77 imul eax, eax, 0xD0
    W32(c.eax + 0x901B40u, c.xmm[0].u[0]);  // 00044C7D movss [eax+0x901B40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044C85 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B44u, c.xmm[0].u[0]);  // 00044C8B movss [eax+0x901B44], xmm0
loc_00044C93:
    return Ret(c);  // 00044C93 ret
}

// OceanPair_00044CA0 (00044CA0)
// the ocean's pair setters (set, which, x, y; cdecl): set, eax the set's offset and xmm0 y; ignored, eax which - 2
// (the three-way ones, as their switch leaves it) or which, xmm0 unchanged
void OceanPair_00044CA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00044CA0 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00044CA4 sub eax, 0x00
    if (ua != ub) {  // 00044CA7 jz 0x00044CFD
        c.eax = c.eax - 1u;  // 00044CA9 dec eax
        if (c.eax != 0) {  // 00044CAA jz 0x00044CD6
            c.eax = c.eax - 1u;  // 00044CAC dec eax
            if (c.eax != 0) goto loc_00044D23;  // 00044CAD jnz 0x00044D23
            c.eax = R32(c.esp + 0x4u);  // 00044CAF mov eax, [esp+0x04]
            LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044CB3 movss xmm0, dword ptr [esp+0x0C]
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044CB9 imul eax, eax, 0xD0
            W32(c.eax + 0x901B70u, c.xmm[0].u[0]);  // 00044CBF movss [eax+0x901B70], xmm0
            LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044CC7 movss xmm0, dword ptr [esp+0x10]
            W32(c.eax + 0x901B74u, c.xmm[0].u[0]);  // 00044CCD movss [eax+0x901B74], xmm0
            return Ret(c);  // 00044CD5 ret
        }
        c.eax = R32(c.esp + 0x4u);  // 00044CD6 mov eax, [esp+0x04]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044CDA movss xmm0, dword ptr [esp+0x0C]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044CE0 imul eax, eax, 0xD0
        W32(c.eax + 0x901B68u, c.xmm[0].u[0]);  // 00044CE6 movss [eax+0x901B68], xmm0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044CEE movss xmm0, dword ptr [esp+0x10]
        W32(c.eax + 0x901B6Cu, c.xmm[0].u[0]);  // 00044CF4 movss [eax+0x901B6C], xmm0
        return Ret(c);  // 00044CFC ret
    }
    c.eax = R32(c.esp + 0x4u);  // 00044CFD mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044D01 movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044D07 imul eax, eax, 0xD0
    W32(c.eax + 0x901B60u, c.xmm[0].u[0]);  // 00044D0D movss [eax+0x901B60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044D15 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B64u, c.xmm[0].u[0]);  // 00044D1B movss [eax+0x901B64], xmm0
loc_00044D23:
    return Ret(c);  // 00044D23 ret
}

// OceanPair_00044D30 (00044D30)
// the ocean's pair setters (set, which, x, y; cdecl): set, eax the set's offset and xmm0 y; ignored, eax which - 2
// (the three-way ones, as their switch leaves it) or which, xmm0 unchanged
void OceanPair_00044D30(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00044D30 mov eax, [esp+0x08]
    if (c.eax > 0x3u) goto loc_00044DDF;  // 00044D37 jnbe 0x00044DDF
    switch (R32(c.eax * 4 + 0x44DE0u)) {  // 00044D3D jmp [eax*4+0x44DE0]
    case 0x44D44u: goto loc_00044D44;
    case 0x44D6Bu: goto loc_00044D6B;
    case 0x44D92u: goto loc_00044D92;
    case 0x44DB9u: goto loc_00044DB9;
    default: return Jump(c, R32(c.eax * 4 + 0x44DE0u));
    }
loc_00044D44:
    c.eax = R32(c.esp + 0x4u);  // 00044D44 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044D48 movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044D4E imul eax, eax, 0xD0
    W32(c.eax + 0x901B80u, c.xmm[0].u[0]);  // 00044D54 movss [eax+0x901B80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044D5C movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B84u, c.xmm[0].u[0]);  // 00044D62 movss [eax+0x901B84], xmm0
    return Ret(c);  // 00044D6A ret
loc_00044D6B:
    c.eax = R32(c.esp + 0x4u);  // 00044D6B mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044D6F movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044D75 imul eax, eax, 0xD0
    W32(c.eax + 0x901B88u, c.xmm[0].u[0]);  // 00044D7B movss [eax+0x901B88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044D83 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B8Cu, c.xmm[0].u[0]);  // 00044D89 movss [eax+0x901B8C], xmm0
    return Ret(c);  // 00044D91 ret
loc_00044D92:
    c.eax = R32(c.esp + 0x4u);  // 00044D92 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044D96 movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044D9C imul eax, eax, 0xD0
    W32(c.eax + 0x901B90u, c.xmm[0].u[0]);  // 00044DA2 movss [eax+0x901B90], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044DAA movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B94u, c.xmm[0].u[0]);  // 00044DB0 movss [eax+0x901B94], xmm0
    return Ret(c);  // 00044DB8 ret
loc_00044DB9:
    c.eax = R32(c.esp + 0x4u);  // 00044DB9 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044DBD movss xmm0, dword ptr [esp+0x0C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044DC3 imul eax, eax, 0xD0
    W32(c.eax + 0x901B98u, c.xmm[0].u[0]);  // 00044DC9 movss [eax+0x901B98], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00044DD1 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x901B9Cu, c.xmm[0].u[0]);  // 00044DD7 movss [eax+0x901B9C], xmm0
loc_00044DDF:
    return Ret(c);  // 00044DDF ret
}

// OceanWave (00044DF0)
void OceanWave(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044DF0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044DF4 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044DF8 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044DFB movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044E01 add eax, ecx
    W32(c.eax * 4 + 0x901BA0u, c.xmm[0].u[0]);  // 00044E03 movss [eax*4+0x901BA0], xmm0
    return Ret(c);  // 00044E0C ret
}

// OceanWave_00044E10 (00044E10)
void OceanWave_00044E10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044E10 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044E14 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044E18 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044E1B movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044E21 add eax, ecx
    W32(c.eax * 4 + 0x901BB0u, c.xmm[0].u[0]);  // 00044E23 movss [eax*4+0x901BB0], xmm0
    return Ret(c);  // 00044E2C ret
}

// OceanWave_00044E30 (00044E30)
void OceanWave_00044E30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044E30 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044E34 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044E38 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044E3B movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044E41 add eax, ecx
    W32(c.eax * 4 + 0x901BC0u, c.xmm[0].u[0]);  // 00044E43 movss [eax*4+0x901BC0], xmm0
    return Ret(c);  // 00044E4C ret
}

// OceanWave_00044E50 (00044E50)
void OceanWave_00044E50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044E50 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044E54 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044E58 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044E5B movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044E61 add eax, ecx
    W32(c.eax * 4 + 0x901BD0u, c.xmm[0].u[0]);  // 00044E63 movss [eax*4+0x901BD0], xmm0
    return Ret(c);  // 00044E6C ret
}

// OceanWave_00044E70 (00044E70)
void OceanWave_00044E70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044E70 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044E74 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044E78 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044E7B movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044E81 add eax, ecx
    W32(c.eax * 4 + 0x901BE0u, c.xmm[0].u[0]);  // 00044E83 movss [eax*4+0x901BE0], xmm0
    return Ret(c);  // 00044E8C ret
}

// OceanWave_00044E90 (00044E90)
void OceanWave_00044E90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00044E90 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00044E94 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00044E98 imul eax, eax, 0x34
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00044E9B movss xmm0, dword ptr [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 00044EA1 add eax, ecx
    W32(c.eax * 4 + 0x901BF0u, c.xmm[0].u[0]);  // 00044EA3 movss [eax*4+0x901BF0], xmm0
    return Ret(c);  // 00044EAC ret
}

// cdOcean_ResetWaveSets (00044EB0)
// the ocean's four wave sets (0x00901b30, 0xd0 bytes each) given their defaults
void cdOcean_ResetWaveSets(X86Context& c) {
    Push(c, c.esi);  // 00044EB0 push esi
    c.esi = 0x901B30u;  // 00044EB1 mov esi, 0x901B30
loc_00044EB6:
    c.ecx = c.esi;  // 00044EB6 mov ecx, esi
    CallAt(c, 0x000449B0, 0x00044EBD);  // 00044EB8 call 0x000449B0
    c.esi = c.esi + 0xD0u;  // 00044EBD add esi, 0xD0
    if (int32_t(c.esi) < int32_t(0x901E70u)) goto loc_00044EB6;  // 00044EC9 jl 0x00044EB6
    c.esi = Pop(c);  // 00044ECB pop esi
    return Ret(c);  // 00044ECC ret
}

// Water_GetHeight (00044EE0)
// Water_GetHeight: the height of wave set `index`'s ocean at (x, y): its base height plus, for each of the four waves,
// amplitude (kept only where the amplitude rounds to 1 or more) * (1 - min(1, distance / max(1, falloff))) *
// sin(pi * 2 * (phase - (speed * time - round(speed)) + distance / max(1, length))), where distance is how far (x, y)
// lies from the wave's origin along its direction. Returns the set's address (the game's eax) and fills `frame` and
// `regs` with what the game's registers and aligned frame hold at its end.
void Water_GetHeight(X86Context& c) {
    Push(c, c.ebp);  // 00044EE0 push ebp
    c.ebp = c.esp;  // 00044EE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00044EE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA0u;  // 00044EE6 sub esp, 0xA0
    c.eax = R32(c.ebp + 0x8u);  // 00044EEC mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(0x901E90u));  // 00044EEF movss xmm0, dword ptr [0x00901E90]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 00044EF7 imul eax, eax, 0xD0
    LoadSS(c, 1, R32(0x7B3390u));  // 00044EFD movss xmm1, dword ptr [0x007B3390]
    c.xmm[4] = M128(0x897920u);  // 00044F05 movaps xmm4, [0x00897920]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00044F0C shufps xmm0, xmm0, 0x00
    M128(c.esp + 0x80u) = c.xmm[0];  // 00044F10 movaps [esp+0x80], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 00044F18 movss xmm0, dword ptr [0x0083EB60]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00044F20 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 00044F24 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 00044F27 shufps xmm2, xmm0, 0x00
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00044F2B shufps xmm1, xmm1, 0x00
    M128(c.esp + 0x60u) = c.xmm[1];  // 00044F2F movaps [esp+0x60], xmm1
    c.eax = c.eax + 0x901B30u;  // 00044F34 add eax, 0x901B30
    c.xmm[0] = M128(c.eax + 0x70u);  // 00044F39 movaps xmm0, [eax+0x70]
    MulPs(c.xmm[0], c.xmm[1]);  // 00044F3D mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00044F40 movaps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 00044F43 xorps xmm0, xmm0
    DivPs(c.xmm[1], c.xmm[2]);  // 00044F46 divps xmm1, xmm2
    LoadSS(c, 2, R32(0x83EFE0u));  // 00044F49 movss xmm2, dword ptr [0x0083EFE0]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00044F51 movss [esp+0x08], xmm2
    W32(c.esp, c.xmm[2].u[0]);  // 00044F57 movss [esp], xmm2
    c.xmm[2] = c.xmm[1];  // 00044F5C movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x11u);  // 00044F5F shufps xmm2, xmm1, 0x11
    c.xmm[3] = c.xmm[1];  // 00044F63 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 00044F66 shufps xmm3, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[2], 0x88u);  // 00044F6A shufps xmm3, xmm2, 0x88
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00044F6E movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00044F74 movss [esp+0x04], xmm0
    c.xmm[0] = M128(c.esp);  // 00044F7A movaps xmm0, [esp]
    AddPs(c.xmm[3], c.xmm[0]);  // 00044F7E addps xmm3, xmm0
    c.xmm[0] = M128(0x7B3270u);  // 00044F81 movaps xmm0, [0x007B3270]
    c.xmm[2] = c.xmm[0];  // 00044F88 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00044F8B andnps xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 00044F8E movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00044F91 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 00044F94 xorps xmm2, xmm3
    { uint32_t ea = (uint32_t)(0x7B33A0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00044F97 mulps xmm2, [0x007B33A0]
    c.xmm[3] = c.xmm[2];  // 00044F9E movaps xmm3, xmm2
    SubPs(c.xmm[3], c.xmm[4]);  // 00044FA1 subps xmm3, xmm4
    AddPs(c.xmm[3], c.xmm[4]);  // 00044FA4 addps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[2]);  // 00044FA7 subps xmm3, xmm2
    { uint32_t ea = (uint32_t)(0x7B33B0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 00044FAA subps xmm3, [0x007B33B0]
    c.xmm[2] = c.xmm[0];  // 00044FB1 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00044FB4 andnps xmm2, xmm3
    { uint32_t ea = (uint32_t)(0x7B33C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00044FB7 subps xmm2, [0x007B33C0]
    c.xmm[5] = c.xmm[2];  // 00044FBE movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[2]);  // 00044FC1 mulps xmm5, xmm2
    c.xmm[6] = c.xmm[5];  // 00044FC4 movaps xmm6, xmm5
    MulPs(c.xmm[6], c.xmm[5]);  // 00044FC7 mulps xmm6, xmm5
    M128(c.esp + 0x10u) = c.xmm[6];  // 00044FCA movaps [esp+0x10], xmm6
    c.xmm[3] = c.xmm[2];  // 00044FCF movaps xmm3, xmm2
    MulPs(c.xmm[3], c.xmm[5]);  // 00044FD2 mulps xmm3, xmm5
    c.xmm[5] = c.xmm[2];  // 00044FD5 movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[6]);  // 00044FD8 mulps xmm5, xmm6
    c.xmm[7] = c.xmm[5];  // 00044FDB movaps xmm7, xmm5
    { uint32_t ea = (uint32_t)(0x7B33F0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00044FDE mulps xmm5, [0x007B33F0]
    MulPs(c.xmm[7], c.xmm[6]);  // 00044FE5 mulps xmm7, xmm6
    c.xmm[6] = c.xmm[7];  // 00044FE8 movaps xmm6, xmm7
    { uint32_t ea = (uint32_t)(0x7B3410u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00044FEB mulps xmm6, [0x007B3410]
    M128(c.esp + 0x30u) = c.xmm[6];  // 00044FF2 movaps [esp+0x30], xmm6
    c.xmm[6] = c.xmm[3];  // 00044FF7 movaps xmm6, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00044FFA mulps xmm6, [esp+0x10]
    { uint32_t ea = (uint32_t)(0x7B3400u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00044FFF mulps xmm6, [0x007B3400]
    { uint32_t ea = (uint32_t)(0x7B33E0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00045006 mulps xmm3, [0x007B33E0]
    c.xmm[7] = c.xmm[6];  // 0004500D movaps xmm7, xmm6
    c.xmm[6] = M128(c.esp + 0x30u);  // 00045010 movaps xmm6, [esp+0x30]
    AddPs(c.xmm[6], c.xmm[7]);  // 00045015 addps xmm6, xmm7
    AddPs(c.xmm[6], c.xmm[5]);  // 00045018 addps xmm6, xmm5
    AddPs(c.xmm[6], c.xmm[3]);  // 0004501B addps xmm6, xmm3
    c.xmm[3] = c.xmm[1];  // 0004501E movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x33u);  // 00045021 shufps xmm3, xmm1, 0x33
    c.xmm[5] = c.xmm[1];  // 00045025 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x22u);  // 00045028 shufps xmm5, xmm1, 0x22
    c.xmm[1] = M128(c.esp);  // 0004502C movaps xmm1, [esp]
    ShufPs(c.xmm[5], c.xmm[3], 0x88u);  // 00045030 shufps xmm5, xmm3, 0x88
    AddPs(c.xmm[5], c.xmm[1]);  // 00045034 addps xmm5, xmm1
    c.xmm[1] = c.xmm[0];  // 00045037 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 0004503A andnps xmm1, xmm5
    M128(c.esp + 0x30u) = c.xmm[6];  // 0004503D movaps [esp+0x30], xmm6
    c.xmm[3] = c.xmm[1];  // 00045042 movaps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00045045 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00045048 xorps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x7B33A0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004504B mulps xmm1, [0x007B33A0]
    c.xmm[3] = c.xmm[1];  // 00045052 movaps xmm3, xmm1
    SubPs(c.xmm[3], c.xmm[4]);  // 00045055 subps xmm3, xmm4
    AddPs(c.xmm[3], c.xmm[4]);  // 00045058 addps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[1]);  // 0004505B subps xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x7B33B0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0004505E subps xmm3, [0x007B33B0]
    c.xmm[1] = c.xmm[0];  // 00045065 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 00045068 andnps xmm1, xmm3
    c.xmm[5] = c.xmm[1];  // 0004506B movaps xmm5, xmm1
    { uint32_t ea = (uint32_t)(0x7B33C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a - b; } }  // 0004506E subps xmm5, [0x007B33C0]
    c.xmm[3] = c.xmm[5];  // 00045075 movaps xmm3, xmm5
    MulPs(c.xmm[3], c.xmm[5]);  // 00045078 mulps xmm3, xmm5
    c.xmm[6] = c.xmm[3];  // 0004507B movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[3]);  // 0004507E mulps xmm6, xmm3
    c.xmm[1] = c.xmm[5];  // 00045081 movaps xmm1, xmm5
    MulPs(c.xmm[1], c.xmm[3]);  // 00045084 mulps xmm1, xmm3
    c.xmm[3] = c.xmm[5];  // 00045087 movaps xmm3, xmm5
    MulPs(c.xmm[3], c.xmm[6]);  // 0004508A mulps xmm3, xmm6
    c.xmm[7] = c.xmm[3];  // 0004508D movaps xmm7, xmm3
    { uint32_t ea = (uint32_t)(0x7B33F0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00045090 mulps xmm3, [0x007B33F0]
    MulPs(c.xmm[7], c.xmm[6]);  // 00045097 mulps xmm7, xmm6
    { uint32_t ea = (uint32_t)(0x7B3410u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 0004509A mulps xmm7, [0x007B3410]
    M128(c.esp + 0x10u) = c.xmm[7];  // 000450A1 movaps [esp+0x10], xmm7
    c.xmm[7] = c.xmm[1];  // 000450A6 movaps xmm7, xmm1
    { uint32_t ea = (uint32_t)(0x7B33E0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000450A9 mulps xmm1, [0x007B33E0]
    MulPs(c.xmm[7], c.xmm[6]);  // 000450B0 mulps xmm7, xmm6
    { uint32_t ea = (uint32_t)(0x7B3400u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 000450B3 mulps xmm7, [0x007B3400]
    c.xmm[6] = M128(c.esp + 0x10u);  // 000450BA movaps xmm6, [esp+0x10]
    AddPs(c.xmm[6], c.xmm[7]);  // 000450BF addps xmm6, xmm7
    AddPs(c.xmm[6], c.xmm[3]);  // 000450C2 addps xmm6, xmm3
    AddPs(c.xmm[6], c.xmm[1]);  // 000450C5 addps xmm6, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000450C8 movss xmm1, dword ptr [0x0083EB20]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000450D0 shufps xmm1, xmm1, 0x00
    M128(c.esp + 0x10u) = c.xmm[6];  // 000450D4 movaps [esp+0x10], xmm6
    c.xmm[6] = M128(c.eax + 0x80u);  // 000450D9 movaps xmm6, [eax+0x80]
    c.ecx = c.eax + 0xA0u;  // 000450E0 lea ecx, [eax+0xA0]
    c.edx = R32(c.ecx);  // 000450E6 mov edx, [ecx]
    W32(c.esp, c.edx);  // 000450E8 mov [esp], edx
    c.edx = R32(c.ecx + 0x4u);  // 000450EB mov edx, [ecx+0x04]
    c.xmm[3] = c.xmm[1];  // 000450EE movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 000450F1 shufps xmm3, xmm1, 0x00
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 000450F5 maxps xmm3, xmm6
    c.xmm[6] = M128(c.eax + 0x90u);  // 000450F8 movaps xmm6, [eax+0x90]
    M128(c.esp + 0x40u) = c.xmm[3];  // 000450FF movaps [esp+0x40], xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = 1.0f / b; } }  // 00045104 rcpps xmm3, xmm3
    M128(c.esp + 0x70u) = c.xmm[3];  // 00045107 movaps [esp+0x70], xmm3
    W32(c.esp + 0x4u, c.edx);  // 0004510C mov [esp+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 00045110 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00045113 mov ecx, [ecx+0x0C]
    c.xmm[3] = c.xmm[1];  // 00045116 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 00045119 shufps xmm3, xmm1, 0x00
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 0004511D maxps xmm3, xmm6
    LoadSS(c, 6, R32(0x83EAFCu));  // 00045120 movss xmm6, dword ptr [0x0083EAFC]
    M128(c.esp + 0x90u) = c.xmm[3];  // 00045128 movaps [esp+0x90], xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = 1.0f / b; } }  // 00045130 rcpps xmm3, xmm3
    M128(c.esp + 0x50u) = c.xmm[3];  // 00045133 movaps [esp+0x50], xmm3
    W32(c.esp + 0x8u, c.edx);  // 00045138 mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.ecx);  // 0004513C mov [esp+0x0C], ecx
    c.xmm[3] = M128(c.esp);  // 00045140 movaps xmm3, [esp]
    AddPs(c.xmm[3], c.xmm[4]);  // 00045144 addps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[4]);  // 00045147 subps xmm3, xmm4
    ShufPs(c.xmm[6], c.xmm[6], 0x00u);  // 0004514A shufps xmm6, xmm6, 0x00
    c.xmm[7] = c.xmm[6];  // 0004514E movaps xmm7, xmm6
    ShufPs(c.xmm[7], c.xmm[6], 0x00u);  // 00045151 shufps xmm7, xmm6, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = sse_max(a, b); } }  // 00045155 maxps xmm7, xmm3
    c.xmm[3] = c.xmm[1];  // 00045158 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 0004515B shufps xmm3, xmm1, 0x00
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 0004515F minps xmm3, xmm7
    c.xmm[7] = c.xmm[3];  // 00045162 movaps xmm7, xmm3
    c.xmm[3] = M128(c.esp);  // 00045165 movaps xmm3, [esp]
    MulPs(c.xmm[3], c.xmm[7]);  // 00045169 mulps xmm3, xmm7
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 0004516C movss xmm7, dword ptr [ebp+0x0C]
    M128(c.esp) = c.xmm[3];  // 00045171 movaps [esp], xmm3
    LoadSS(c, 3, R32(c.ebp + 0x10u));  // 00045175 movss xmm3, dword ptr [ebp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0004517A movss [esp+0x2C], xmm3
    W32(c.esp + 0x28u, c.xmm[7].u[0]);  // 00045180 movss [esp+0x28], xmm7
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 00045186 movss [esp+0x24], xmm3
    W32(c.esp + 0x20u, c.xmm[7].u[0]);  // 0004518C movss [esp+0x20], xmm7
    c.xmm[3] = M128(c.esp + 0x20u);  // 00045192 movaps xmm3, [esp+0x20]
    { uint32_t ea = (uint32_t)(0x7B33D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00045197 mulps xmm2, [0x007B33D0]
    { uint32_t ea = (uint32_t)(0x7B33D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0004519E mulps xmm5, [0x007B33D0]
    c.xmm[7] = c.xmm[2];  // 000451A5 movaps xmm7, xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 000451A8 movaps xmm2, [esp+0x30]
    AddPs(c.xmm[2], c.xmm[7]);  // 000451AD addps xmm2, xmm7
    M128(c.esp + 0x20u) = c.xmm[3];  // 000451B0 movaps [esp+0x20], xmm3
    c.xmm[7] = c.xmm[2];  // 000451B5 movaps xmm7, xmm2
    c.xmm[2] = M128(c.eax + 0x50u);  // 000451B8 movaps xmm2, [eax+0x50]
    SubPs(c.xmm[3], c.xmm[2]);  // 000451BC subps xmm3, xmm2
    c.xmm[2] = c.xmm[3];  // 000451BF movaps xmm2, xmm3
    c.xmm[3] = M128(c.esp + 0x10u);  // 000451C2 movaps xmm3, [esp+0x10]
    MulPs(c.xmm[2], c.xmm[7]);  // 000451C7 mulps xmm2, xmm7
    AddPs(c.xmm[3], c.xmm[5]);  // 000451CA addps xmm3, xmm5
    c.xmm[7] = M128(c.eax + 0x60u);  // 000451CD movaps xmm7, [eax+0x60]
    c.xmm[5] = c.xmm[3];  // 000451D1 movaps xmm5, xmm3
    c.xmm[3] = M128(c.esp + 0x20u);  // 000451D4 movaps xmm3, [esp+0x20]
    SubPs(c.xmm[3], c.xmm[7]);  // 000451D9 subps xmm3, xmm7
    MulPs(c.xmm[3], c.xmm[5]);  // 000451DC mulps xmm3, xmm5
    c.xmm[5] = c.xmm[3];  // 000451DF movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xFFu);  // 000451E2 shufps xmm5, xmm3, 0xFF
    c.xmm[7] = c.xmm[5];  // 000451E6 movaps xmm7, xmm5
    c.xmm[5] = c.xmm[3];  // 000451E9 movaps xmm5, xmm3
    AddPs(c.xmm[5], c.xmm[7]);  // 000451EC addps xmm5, xmm7
    c.xmm[7] = c.xmm[3];  // 000451EF movaps xmm7, xmm3
    ShufPs(c.xmm[7], c.xmm[3], 0x55u);  // 000451F2 shufps xmm7, xmm3, 0x55
    AddPs(c.xmm[3], c.xmm[7]);  // 000451F6 addps xmm3, xmm7
    M128(c.esp + 0x10u) = c.xmm[3];  // 000451F9 movaps [esp+0x10], xmm3
    c.xmm[3] = c.xmm[2];  // 000451FE movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xFFu);  // 00045201 shufps xmm3, xmm2, 0xFF
    c.xmm[7] = c.xmm[3];  // 00045205 movaps xmm7, xmm3
    c.xmm[3] = c.xmm[2];  // 00045208 movaps xmm3, xmm2
    AddPs(c.xmm[3], c.xmm[7]);  // 0004520B addps xmm3, xmm7
    c.xmm[7] = c.xmm[2];  // 0004520E movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0x55u);  // 00045211 shufps xmm7, xmm2, 0x55
    AddPs(c.xmm[2], c.xmm[7]);  // 00045215 addps xmm2, xmm7
    c.xmm[7] = M128(c.esp + 0x10u);  // 00045218 movaps xmm7, [esp+0x10]
    ShufPs(c.xmm[2], c.xmm[3], 0x20u);  // 0004521D shufps xmm2, xmm3, 0x20
    ShufPs(c.xmm[7], c.xmm[5], 0x20u);  // 00045221 shufps xmm7, xmm5, 0x20
    ShufPs(c.xmm[2], c.xmm[7], 0x88u);  // 00045225 shufps xmm2, xmm7, 0x88
    c.xmm[7] = M128(0x7B32A0u);  // 00045229 movaps xmm7, [0x007B32A0]
    c.xmm[3] = c.xmm[2];  // 00045230 movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00045233 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00045236 andnps xmm2, xmm3
    c.xmm[3] = M128(c.eax + 0xC0u);  // 00045239 movaps xmm3, [eax+0xC0]
    M128(c.esp + 0x10u) = c.xmm[3];  // 00045240 movaps [esp+0x10], xmm3
    LoadSS(c, 3, R32(0x83EBA8u));  // 00045245 movss xmm3, dword ptr [0x0083EBA8]
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0004524D shufps xmm3, xmm3, 0x00
    M128(c.esp + 0x20u) = c.xmm[2];  // 00045251 movaps [esp+0x20], xmm2
    M128(c.esp + 0x30u) = c.xmm[3];  // 00045256 movaps [esp+0x30], xmm3
    c.xmm[3] = M128(c.esp + 0x50u);  // 0004525B movaps xmm3, [esp+0x50]
    c.xmm[5] = c.xmm[3];  // 00045260 movaps xmm5, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00045263 mulps xmm5, [esp+0x90]
    SubPs(c.xmm[7], c.xmm[5]);  // 0004526B subps xmm7, xmm5
    MulPs(c.xmm[7], c.xmm[3]);  // 0004526E mulps xmm7, xmm3
    MulPs(c.xmm[2], c.xmm[7]);  // 00045271 mulps xmm2, xmm7
    c.xmm[3] = c.xmm[2];  // 00045274 movaps xmm3, xmm2
    c.xmm[2] = M128(c.esp + 0x10u);  // 00045277 movaps xmm2, [esp+0x10]
    AddPs(c.xmm[2], c.xmm[4]);  // 0004527C addps xmm2, xmm4
    SubPs(c.xmm[2], c.xmm[4]);  // 0004527F subps xmm2, xmm4
    c.xmm[5] = c.xmm[2];  // 00045282 movaps xmm5, xmm2
    c.xmm[2] = M128(c.esp + 0x80u);  // 00045285 movaps xmm2, [esp+0x80]
    c.xmm[7] = c.xmm[2];  // 0004528D movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0x00u);  // 00045290 shufps xmm7, xmm2, 0x00
    c.xmm[2] = M128(c.esp + 0x10u);  // 00045294 movaps xmm2, [esp+0x10]
    MulPs(c.xmm[2], c.xmm[7]);  // 00045299 mulps xmm2, xmm7
    SubPs(c.xmm[2], c.xmm[5]);  // 0004529C subps xmm2, xmm5
    c.xmm[5] = M128(c.eax + 0xB0u);  // 0004529F movaps xmm5, [eax+0xB0]
    SubPs(c.xmm[5], c.xmm[2]);  // 000452A6 subps xmm5, xmm2
    AddPs(c.xmm[5], c.xmm[3]);  // 000452A9 addps xmm5, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000452AC mulps xmm5, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000452B1 mulps xmm5, [esp+0x60]
    c.xmm[2] = c.xmm[0];  // 000452B6 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 000452B9 andnps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 000452BC movaps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000452BF movaps xmm2, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 000452C2 xorps xmm2, xmm3
    { uint32_t ea = (uint32_t)(0x7B33A0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000452C5 mulps xmm2, [0x007B33A0]
    c.xmm[3] = c.xmm[2];  // 000452CC movaps xmm3, xmm2
    SubPs(c.xmm[3], c.xmm[4]);  // 000452CF subps xmm3, xmm4
    AddPs(c.xmm[3], c.xmm[4]);  // 000452D2 addps xmm3, xmm4
    SubPs(c.xmm[3], c.xmm[2]);  // 000452D5 subps xmm3, xmm2
    { uint32_t ea = (uint32_t)(0x7B33B0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000452D8 subps xmm3, [0x007B33B0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 000452DF andnps xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x7B33C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000452E2 subps xmm0, [0x007B33C0]
    c.xmm[3] = c.xmm[0];  // 000452E9 movaps xmm3, xmm0
    MulPs(c.xmm[3], c.xmm[0]);  // 000452EC mulps xmm3, xmm0
    c.xmm[4] = c.xmm[3];  // 000452EF movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[3]);  // 000452F2 mulps xmm4, xmm3
    c.xmm[2] = c.xmm[0];  // 000452F5 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 000452F8 mulps xmm2, xmm3
    c.xmm[7] = c.xmm[2];  // 000452FB movaps xmm7, xmm2
    { uint32_t ea = (uint32_t)(0x7B33E0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000452FE mulps xmm2, [0x007B33E0]
    c.xmm[3] = c.xmm[0];  // 00045305 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(0x7B33D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00045308 mulps xmm0, [0x007B33D0]
    MulPs(c.xmm[3], c.xmm[4]);  // 0004530F mulps xmm3, xmm4
    c.xmm[5] = c.xmm[3];  // 00045312 movaps xmm5, xmm3
    { uint32_t ea = (uint32_t)(0x7B33F0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00045315 mulps xmm3, [0x007B33F0]
    MulPs(c.xmm[5], c.xmm[4]);  // 0004531C mulps xmm5, xmm4
    { uint32_t ea = (uint32_t)(0x7B3410u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0004531F mulps xmm5, [0x007B3410]
    MulPs(c.xmm[7], c.xmm[4]);  // 00045326 mulps xmm7, xmm4
    { uint32_t ea = (uint32_t)(0x7B3400u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00045329 mulps xmm7, [0x007B3400]
    AddPs(c.xmm[5], c.xmm[7]);  // 00045330 addps xmm5, xmm7
    AddPs(c.xmm[5], c.xmm[3]);  // 00045333 addps xmm5, xmm3
    c.xmm[3] = M128(c.esp + 0x70u);  // 00045336 movaps xmm3, [esp+0x70]
    AddPs(c.xmm[5], c.xmm[2]);  // 0004533B addps xmm5, xmm2
    c.xmm[2] = c.xmm[3];  // 0004533E movaps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00045341 mulps xmm2, [esp+0x40]
    c.xmm[4] = c.xmm[2];  // 00045346 movaps xmm4, xmm2
    c.xmm[2] = M128(0x7B32A0u);  // 00045349 movaps xmm2, [0x007B32A0]
    SubPs(c.xmm[2], c.xmm[4]);  // 00045350 subps xmm2, xmm4
    MulPs(c.xmm[2], c.xmm[3]);  // 00045353 mulps xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 00045356 movaps xmm3, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 00045359 movaps xmm2, [esp+0x20]
    MulPs(c.xmm[2], c.xmm[3]);  // 0004535E mulps xmm2, xmm3
    c.xmm[3] = c.xmm[1];  // 00045361 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 00045364 shufps xmm3, xmm1, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 00045368 minps xmm3, xmm2
    c.xmm[2] = M128(0x7B3290u);  // 0004536B movaps xmm2, [0x007B3290]
    AddPs(c.xmm[5], c.xmm[0]);  // 00045372 addps xmm5, xmm0
    c.xmm[1] = c.xmm[6];  // 00045375 movaps xmm1, xmm6
    ShufPs(c.xmm[1], c.xmm[6], 0x00u);  // 00045378 shufps xmm1, xmm6, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 0004537C maxps xmm1, xmm3
    SubPs(c.xmm[2], c.xmm[1]);  // 0004537F subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00045382 mulps xmm2, [esp]
    c.xmm[0] = c.xmm[5];  // 00045386 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[2]);  // 00045389 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0004538C movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x0Eu);  // 0004538F shufps xmm1, xmm0, 0x0E
    AddPs(c.xmm[0], c.xmm[1]);  // 00045393 addps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 00045396 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x01u);  // 00045399 shufps xmm1, xmm0, 0x01
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0004539D addss xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 000453A1 movaps xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000453A4 addss xmm0, xmm1
    M128(c.esp + 0x40u) = c.xmm[0];  // 000453A8 movaps [esp+0x40], xmm0
    x87_push(c, double(F(c.esp + 0x40u)));  // 000453AD fld [esp+0x40]
    c.esp = c.ebp;  // 000453B1 mov esp, ebp
    c.ebp = Pop(c);  // 000453B3 pop ebp
    return Ret(c);  // 000453B4 ret
}

// R_GetDebugViewMode (00045620)
void R_GetDebugViewMode(X86Context& c) {
    c.eax = R32(0x901E94u);  // 00045620 mov eax, [0x00901E94]
    return Ret(c);  // 00045625 ret
}

// Func_000462F0 (000462F0)
// the simple instance shader's init: nothing on this build
void Func_000462F0(X86Context& c) {
    return Ret(c);  // 000462F0 ret
}

// cdSimpleInstance_AddInstance (000463C0)
// cdSimpleInstance_AddInstance: a record (0x80 bytes) put last on a simple instance list (ecx: +0xc the count, +0x10
// the records): the matrix's 16 words, its third row replaced by the cross product of the first two (the game's
// shuffled SSE form), +0x40 the scale, +0x50 the colour, +0x60 the frame's first row and +0x70 its last row plus its
// second and third rows times 0x83ec24
void cdSimpleInstance_AddInstance(X86Context& c) {
    Push(c, c.ebp);  // 000463C0 push ebp
    c.ebp = c.esp;  // 000463C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000463C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 000463C6 sub esp, 0x28
    c.eax = c.ecx;  // 000463C9 mov eax, ecx
    c.edx = R32(c.ebp + 0x8u);  // 000463CB mov edx, [ebp+0x08]
    Push(c, c.esi);  // 000463CE push esi
    c.esi = R32(c.eax + 0x10u);  // 000463CF mov esi, [eax+0x10]
    Push(c, c.edi);  // 000463D2 push edi
    c.edi = R32(c.eax + 0xCu);  // 000463D3 mov edi, [eax+0x0C]
    c.edi = c.edi << 7u;  // 000463D6 shl edi, 0x07
    c.edi = c.edi + c.esi;  // 000463D9 add edi, esi
    c.esi = c.edx;  // 000463DB mov esi, edx
    c.ecx = 0x10u;  // 000463DD mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000463E2 rep movsd
    c.ecx = c.edx + 0x10u;  // 000463E4 lea ecx, [edx+0x10]
    c.esi = R32(c.ecx);  // 000463E7 mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 000463E9 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 000463ED mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 000463F0 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 000463F4 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000463F7 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000463FA mov [esp+0x1C], ecx
    c.ecx = R32(c.edx);  // 000463FE mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00046400 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00046404 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00046407 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0004640B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0004640E mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 00046411 mov [esp+0x28], ecx
    c.ecx = R32(c.eax + 0xCu);  // 00046415 mov ecx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00046418 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x10u);  // 0004641C mov edx, [eax+0x10]
    c.xmm[0] = M128(c.esp + 0x20u);  // 0004641F movaps xmm0, [esp+0x20]
    c.ecx = c.ecx << 7u;  // 00046424 shl ecx, 0x07
    c.ecx = c.ecx + c.edx * 1 + 0x20u;  // 00046427 lea ecx, [ecx+edx*1+0x20]
    W32(c.esp + 0x18u, c.esi);  // 0004642B mov [esp+0x18], esi
    c.xmm[1] = M128(c.esp + 0x10u);  // 0004642F movaps xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 00046434 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 00046437 shufps xmm2, xmm0, 0xC9
    c.xmm[3] = c.xmm[1];  // 0004643B movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 0004643E shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 00046442 mulps xmm2, xmm1
    MulPs(c.xmm[0], c.xmm[3]);  // 00046445 mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 00046448 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0004644B movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 0004644E shufps xmm1, xmm0, 0xC9
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 00046452 movss xmm0, dword ptr [ebp+0x0C]
    M128(c.esp + 0x20u) = c.xmm[1];  // 00046457 movaps [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 0004645C mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 00046460 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00046462 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 00046466 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 00046469 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 0004646D mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00046470 mov edx, [esp+0x2C]
    W32(c.ecx + 0xCu, c.edx);  // 00046474 mov [ecx+0x0C], edx
    c.ecx = R32(c.eax + 0xCu);  // 00046477 mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 0004647A mov edx, [eax+0x10]
    c.ecx = c.ecx << 7u;  // 0004647D shl ecx, 0x07
    W32(c.ecx + c.edx * 1 + 0x40u, c.xmm[0].u[0]);  // 00046480 movss [ecx+edx*1+0x40], xmm0
    c.ecx = R32(c.eax + 0xCu);  // 00046486 mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 00046489 mov edx, [eax+0x10]
    c.ecx = c.ecx << 7u;  // 0004648C shl ecx, 0x07
    c.ecx = c.ecx + c.edx * 1 + 0x50u;  // 0004648F lea ecx, [ecx+edx*1+0x50]
    c.edx = R32(c.ebp + 0x10u);  // 00046493 mov edx, [ebp+0x10]
    c.esi = R32(c.edx);  // 00046496 mov esi, [edx]
    W32(c.ecx, c.esi);  // 00046498 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 0004649A mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 0004649D mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000464A0 mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000464A3 mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000464A6 mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000464A9 mov [ecx+0x0C], edx
    c.ecx = R32(c.eax + 0xCu);  // 000464AC mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 000464AF mov edx, [eax+0x10]
    c.ecx = c.ecx << 7u;  // 000464B2 shl ecx, 0x07
    c.edx = c.ecx + c.edx * 1 + 0x60u;  // 000464B5 lea edx, [ecx+edx*1+0x60]
    c.ecx = R32(c.ebp + 0x14u);  // 000464B9 mov ecx, [ebp+0x14]
    c.esi = c.ecx;  // 000464BC mov esi, ecx
    c.edi = R32(c.esi);  // 000464BE mov edi, [esi]
    W32(c.edx, c.edi);  // 000464C0 mov [edx], edi
    c.edi = R32(c.esi + 0x4u);  // 000464C2 mov edi, [esi+0x04]
    W32(c.edx + 0x4u, c.edi);  // 000464C5 mov [edx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 000464C8 mov edi, [esi+0x08]
    W32(c.edx + 0x8u, c.edi);  // 000464CB mov [edx+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 000464CE mov esi, [esi+0x0C]
    W32(c.edx + 0xCu, c.esi);  // 000464D1 mov [edx+0x0C], esi
    c.esi = R32(c.eax + 0xCu);  // 000464D4 mov esi, [eax+0x0C]
    c.edi = R32(c.eax + 0x10u);  // 000464D7 mov edi, [eax+0x10]
    LoadSS(c, 0, R32(0x83EC24u));  // 000464DA movss xmm0, dword ptr [0x0083EC24]
    c.esi = c.esi << 7u;  // 000464E2 shl esi, 0x07
    c.esi = c.esi + c.edi * 1 + 0x70u;  // 000464E5 lea esi, [esi+edi*1+0x70]
    c.edx = c.ecx + 0x30u;  // 000464E9 lea edx, [ecx+0x30]
    c.edi = R32(c.edx);  // 000464EC mov edi, [edx]
    W32(c.esi, c.edi);  // 000464EE mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 000464F0 mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 000464F3 mov [esi+0x04], edi
    c.edi = R32(c.edx + 0x8u);  // 000464F6 mov edi, [edx+0x08]
    W32(c.esi + 0x8u, c.edi);  // 000464F9 mov [esi+0x08], edi
    c.edx = R32(c.edx + 0xCu);  // 000464FC mov edx, [edx+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 000464FF mov [esi+0x0C], edx
    c.xmm[1] = M128(c.ecx + 0x20u);  // 00046502 movaps xmm1, [ecx+0x20]
    c.edx = R32(c.eax + 0xCu);  // 00046506 mov edx, [eax+0x0C]
    c.esi = R32(c.eax + 0x10u);  // 00046509 mov esi, [eax+0x10]
    c.edx = c.edx << 7u;  // 0004650C shl edx, 0x07
    c.xmm[2] = M128(c.edx + c.esi + 0x70u);  // 0004650F movaps xmm2, [edx+esi*1+0x70]
    c.edx = c.edx + c.esi * 1 + 0x70u;  // 00046514 lea edx, [edx+esi*1+0x70]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00046518 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0004651C mulps xmm1, xmm0
    AddPs(c.xmm[2], c.xmm[1]);  // 0004651F addps xmm2, xmm1
    M128(c.edx) = c.xmm[2];  // 00046522 movaps [edx], xmm2
    c.xmm[1] = M128(c.ecx + 0x10u);  // 00046525 movaps xmm1, [ecx+0x10]
    c.ecx = R32(c.eax + 0xCu);  // 00046529 mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x10u);  // 0004652C mov edx, [eax+0x10]
    c.ecx = c.ecx << 7u;  // 0004652F shl ecx, 0x07
    c.ecx = c.ecx + c.edx * 1 + 0x70u;  // 00046532 lea ecx, [ecx+edx*1+0x70]
    MulPs(c.xmm[1], c.xmm[0]);  // 00046536 mulps xmm1, xmm0
    c.xmm[0] = M128(c.ecx);  // 00046539 movaps xmm0, [ecx]
    AddPs(c.xmm[0], c.xmm[1]);  // 0004653C addps xmm0, xmm1
    M128(c.ecx) = c.xmm[0];  // 0004653F movaps [ecx], xmm0
    c.ecx = R32(c.eax + 0xCu);  // 00046542 mov ecx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 00046545 inc ecx
    c.edi = Pop(c);  // 00046546 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00046547 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0004654A pop esi
    c.esp = c.ebp;  // 0004654B mov esp, ebp
    c.ebp = Pop(c);  // 0004654D pop ebp
    return Ret(c, 0x10);  // 0004654E ret 0x10
}

// cdDebug_InitMaterial (00046870)
// a cdDebug material: its shader (+4) the cdDebug shader (0x00901ec4), its other words (+0, +8 .. +0x14) 0
void cdDebug_InitMaterial(X86Context& c) {
    c.eax = c.ecx;  // 00046870 mov eax, ecx
    c.ecx = 0u;  // 00046872 xor ecx, ecx
    W32(c.eax, c.ecx);  // 00046874 mov [eax], ecx
    c.edx = R32(0x901EC4u);  // 00046876 mov edx, [0x00901EC4]
    W32(c.eax + 0x4u, c.edx);  // 0004687C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0004687F mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00046882 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00046885 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00046888 mov [eax+0x14], ecx
    return Ret(c);  // 0004688B ret
}

// cd_Register2 (00046900)
// the copies: start, then the class's vtable, name, creator, globals and constants
void cd_Register2(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00046900 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00046905 sub esp, 0x20
    Push(c, c.esi);  // 00046908 push esi
    c.esi = c.ecx;  // 00046909 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004690B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004690E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00046914 inc edx
    c.eax = c.esp + 0x4u;  // 00046915 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00046919 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004691F mov edx, [esi]
    Push(c, c.eax);  // 00046921 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00046925);  // 00046922 call [edx+0x04]
    c.edx = R32(c.esi);  // 00046925 mov edx, [esi]
    Push(c, c.esi);  // 00046927 push esi
    c.eax = c.esp + 0x8u;  // 00046928 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004692C push eax
    c.ecx = c.esi;  // 0004692D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00046932);  // 0004692F call [edx+0x04]
    Push(c, c.eax);  // 00046932 push eax
    c.ecx = 0x902AC0u;  // 00046933 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004693D);  // 00046938 call 0x00093C70
    c.ecx = R32(0x8996E4u);  // 0004693D mov ecx, [0x008996E4]
    Push(c, c.ecx);  // 00046943 push ecx
    Push(c, 0x897AD0u);  // 00046944 push 0x897AD0
    Push(c, 0x901F88u);  // 00046949 push 0x901F88
    CallAt(c, 0x000761F0, 0x00046953);  // 0004694E call 0x000761F0
    c.edx = R32(0x8997D8u);  // 00046953 mov edx, [0x008997D8]
    Push(c, c.edx);  // 00046959 push edx
    Push(c, 0x901F90u);  // 0004695A push 0x901F90
    CallAt(c, 0x00076210, 0x00046964);  // 0004695F call 0x00076210
    c.esp = c.esp + 0x14u;  // 00046964 add esp, 0x14
    c.esi = Pop(c);  // 00046967 pop esi
    c.esp = c.esp + 0x20u;  // 00046968 add esp, 0x20
    return Ret(c);  // 0004696B ret
}

// Shader_GetName (00046DD0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName(X86Context& c) {
    Push(c, c.esi);  // 00046DD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00046DD1 mov esi, [esp+0x08]
    Push(c, 0x7B3EF0u);  // 00046DD5 push 0x7B3EF0
    c.ecx = c.esi;  // 00046DDA mov ecx, esi
    CallAt(c, 0x00011060, 0x00046DE1);  // 00046DDC call 0x00011060
    c.eax = c.esi;  // 00046DE1 mov eax, esi
    c.esi = Pop(c);  // 00046DE3 pop esi
    return Ret(c, 0x4);  // 00046DE4 ret 0x04
}

// ShaderPCUV_InitMaterial (00047200)
// a ShaderPCUV material: its three parameters at +0x1c, +0x20, +0x24 and its shader (+4) ShaderPCUV's (0x00901ecc)
void ShaderPCUV_InitMaterial(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00047200 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 00047204 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00047206 mov ecx, [esp+0x04]
    W32(c.eax + 0x1Cu, c.ecx);  // 0004720A mov [eax+0x1C], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0004720D mov ecx, [esp+0x0C]
    W32(c.eax + 0x20u, c.edx);  // 00047211 mov [eax+0x20], edx
    W32(c.eax + 0x24u, c.ecx);  // 00047214 mov [eax+0x24], ecx
    c.edx = R32(0x901ECCu);  // 00047217 mov edx, [0x00901ECC]
    W32(c.eax + 0x4u, c.edx);  // 0004721D mov [eax+0x04], edx
    return Ret(c, 0xC);  // 00047220 ret 0x0C
}

// cd_Register2_00047230 (00047230)
void cd_Register2_00047230(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00047230 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00047235 sub esp, 0x20
    Push(c, c.esi);  // 00047238 push esi
    c.esi = c.ecx;  // 00047239 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004723B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004723E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00047244 inc edx
    c.eax = c.esp + 0x4u;  // 00047245 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00047249 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004724F mov edx, [esi]
    Push(c, c.eax);  // 00047251 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00047255);  // 00047252 call [edx+0x04]
    c.edx = R32(c.esi);  // 00047255 mov edx, [esi]
    Push(c, c.esi);  // 00047257 push esi
    c.eax = c.esp + 0x8u;  // 00047258 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004725C push eax
    c.ecx = c.esi;  // 0004725D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00047262);  // 0004725F call [edx+0x04]
    Push(c, c.eax);  // 00047262 push eax
    c.ecx = 0x902AC0u;  // 00047263 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004726D);  // 00047268 call 0x00093C70
    c.ecx = R32(0x8998D4u);  // 0004726D mov ecx, [0x008998D4]
    Push(c, c.ecx);  // 00047273 push ecx
    Push(c, 0x897C00u);  // 00047274 push 0x897C00
    Push(c, 0x901F98u);  // 00047279 push 0x901F98
    CallAt(c, 0x000761F0, 0x00047283);  // 0004727E call 0x000761F0
    c.edx = R32(0x8999C8u);  // 00047283 mov edx, [0x008999C8]
    Push(c, c.edx);  // 00047289 push edx
    Push(c, 0x901FA0u);  // 0004728A push 0x901FA0
    CallAt(c, 0x00076210, 0x00047294);  // 0004728F call 0x00076210
    c.esp = c.esp + 0x14u;  // 00047294 add esp, 0x14
    c.esi = Pop(c);  // 00047297 pop esi
    c.esp = c.esp + 0x20u;  // 00047298 add esp, 0x20
    return Ret(c);  // 0004729B ret
}

// ShaderPCUV_AddToList (000474E0)
// the position-color-UV class: a material blended (its blend mode +0x20 other than 0 and 1) sorted by depth on the
// translucent list, an opaque one by the class's number
void ShaderPCUV_AddToList(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x9025A8u);  // 000474E0 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 000474E5 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000474E8 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 000474EB lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 000474EE mov [0x009025A8], ecx
    c.ecx = R32(c.esp + 0xCu);  // 000474F4 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 000474F8 push esi
    if (ua != 0) {  // 000474F9 jz 0x00047516
        c.edx = R32(c.esp + 0x8u);  // 000474FB mov edx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 000474FF mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 00047502 mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.edx);  // 00047506 mov [eax+0x10], edx
        W32(c.eax, 0x7B4154u);  // 00047509 mov dword ptr [eax], 0x7B4154
        W32(c.eax + 0x14u, c.ecx);  // 0004750F mov [eax+0x14], ecx
        c.esi = c.eax;  // 00047512 mov esi, eax
        goto loc_00047518;  // 00047514 jmp 0x00047518
    }
    c.esi = 0u;  // 00047516 xor esi, esi
loc_00047518:
    c.eax = R32(c.ecx + 0x20u);  // 00047518 mov eax, [ecx+0x20]
    if (c.eax == 0) goto loc_00047557;  // 0004751D jz 0x00047557
    if (c.eax == 0x1u) goto loc_00047557;  // 00047522 jz 0x00047557
    c.ecx = c.esi;  // 00047524 mov ecx, esi
    CallAt(c, 0x00046DF0, 0x0004752B);  // 00047526 call 0x00046DF0
    FstpF(c, c.esi + 0x8u);  // 0004752B fstp [esi+0x08]
    c.eax = R32(0x90259Cu);  // 0004752E mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x308u);  // 00047533 mov ecx, [eax+0x308]
    W32(c.esi + 0x4u, c.ecx);  // 00047539 mov [esi+0x04], ecx
    c.edx = R32(0x90259Cu);  // 0004753C mov edx, [0x0090259C]
    W32(c.edx + 0x308u, c.esi);  // 00047542 mov [edx+0x308], esi
    c.eax = R32(0x90259Cu);  // 00047548 mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 0004754D inc [eax+0x310]
    c.esi = Pop(c);  // 00047553 pop esi
    return Ret(c, 0xC);  // 00047554 ret 0x0C
loc_00047557:
    c.eax = R32(0x901ECCu);  // 00047557 mov eax, [0x00901ECC]
    c.ecx = R32(c.eax + 0x8u);  // 0004755C mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 0004755F mov [esi+0x08], ecx
    c.edx = R32(0x90259Cu);  // 00047562 mov edx, [0x0090259C]
    c.eax = R32(c.edx + 0x304u);  // 00047568 mov eax, [edx+0x304]
    W32(c.esi + 0x4u, c.eax);  // 0004756E mov [esi+0x04], eax
    c.ecx = R32(0x90259Cu);  // 00047571 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.esi);  // 00047577 mov [ecx+0x304], esi
    c.eax = R32(0x90259Cu);  // 0004757D mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 00047582 inc [eax+0x30C]
    c.esi = Pop(c);  // 00047588 pop esi
    return Ret(c, 0xC);  // 00047589 ret 0x0C
}

// Shader_GetName_00047650 (00047650)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_00047650(X86Context& c) {
    Push(c, c.esi);  // 00047650 push esi
    c.esi = R32(c.esp + 0x8u);  // 00047651 mov esi, [esp+0x08]
    Push(c, 0x7B4188u);  // 00047655 push 0x7B4188
    c.ecx = c.esi;  // 0004765A mov ecx, esi
    CallAt(c, 0x00011060, 0x00047661);  // 0004765C call 0x00011060
    c.eax = c.esi;  // 00047661 mov eax, esi
    c.esi = Pop(c);  // 00047663 pop esi
    return Ret(c, 0x4);  // 00047664 ret 0x04
}

// nglSetTextureAnimFrame (000476B0)
// the texture frame (0x009026fc) of a shader's material (`self` +0xc; its frame set at +0x8c: a 64-bit mask of the
// frames it has, then the frames from +8): the one for the frame index at 0x00902918 when the mask has it (the
// index's bit as the game's code tests it: 1 << (index & 31) sign-extended to 64 bits), else the current scene's
// default texture (+0x3d4)
void nglSetTextureAnimFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000476B0 push ecx
    Push(c, c.ebx);  // 000476B1 push ebx
    c.ebx = R32(c.ecx + 0xCu);  // 000476B2 mov ebx, [ecx+0x0C]
    c.ecx = R32(0x902918u);  // 000476B5 mov ecx, [0x00902918]
    Push(c, c.esi);  // 000476BB push esi
    c.eax = 0x1u;  // 000476BC mov eax, 0x01
    Push(c, c.edi);  // 000476C1 push edi
    c.edi = R32(c.ebx + 0x8Cu);  // 000476C2 mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 000476C8 mov esi, [edi]
    c.edi = R32(c.edi + 0x4u);  // 000476CA mov edi, [edi+0x04]
    c.eax = c.eax << (c.ecx & 31);  // 000476CD shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000476CF cdq
    c.esi = c.esi & c.eax;  // 000476D0 and esi, eax
    c.edi = c.edi & c.edx;  // 000476D2 and edi, edx
    if (c.esi != c.eax) goto loc_00047707;  // 000476D6 jnz 0x00047707
    if (c.edi != c.edx) goto loc_00047707;  // 000476DA jnz 0x00047707
    c.edi = R32(c.ebx + 0x8Cu);  // 000476DC mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 000476E2 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 000476E4 mov ebx, [edi+0x04]
    c.esi = c.esi & c.eax;  // 000476E7 and esi, eax
    c.ebx = c.ebx & c.edx;  // 000476E9 and ebx, edx
    if (c.esi == c.eax) {  // 000476ED jnz 0x000476F7
        ua = c.ebx; ub = c.edx;
        c.eax = c.edi + c.ecx * 4 + 0x8u;  // 000476F1 lea eax, [edi+ecx*4+0x08]
        if (ua == ub) goto loc_000476FB;  // 000476F5 jz 0x000476FB
    }
    c.eax = c.esp + 0xCu;  // 000476F7 lea eax, [esp+0x0C]
loc_000476FB:
    c.eax = R32(c.eax);  // 000476FB mov eax, [eax]
    c.edi = Pop(c);  // 000476FD pop edi
    c.esi = Pop(c);  // 000476FE pop esi
    W32(0x9026FCu, c.eax);  // 000476FF mov [0x009026FC], eax
    c.ebx = Pop(c);  // 00047704 pop ebx
    c.ecx = Pop(c);  // 00047705 pop ecx
    return Ret(c);  // 00047706 ret
loc_00047707:
    c.ecx = R32(0x90259Cu);  // 00047707 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x3D4u);  // 0004770D mov edx, [ecx+0x3D4]
    c.edi = Pop(c);  // 00047713 pop edi
    c.esi = Pop(c);  // 00047714 pop esi
    W32(0x9026FCu, c.edx);  // 00047715 mov [0x009026FC], edx
    c.ebx = Pop(c);  // 0004771B pop ebx
    c.ecx = Pop(c);  // 0004771C pop ecx
    return Ret(c);  // 0004771D ret
}

// Shader_AddOpaqueByClass (000479B0)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x2u) != 0) goto loc_00047A20;  // 000479B7 jnz 0x00047A20
    c.eax = R32(0x9025A8u);  // 000479B9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 000479BE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000479C1 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 000479C4 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 000479C7 mov [0x009025A8], ecx
    if (ua != 0) {  // 000479CD jz 0x000479EC
        c.edx = R32(c.esp + 0x4u);  // 000479CF mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 000479D3 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 000479D7 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 000479DA mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 000479DE mov [eax+0x10], ecx
        W32(c.eax, 0x7B43E4u);  // 000479E1 mov dword ptr [eax], 0x7B43E4
        W32(c.eax + 0x14u, c.edx);  // 000479E7 mov [eax+0x14], edx
        goto loc_000479EE;  // 000479EA jmp 0x000479EE
    }
    c.eax = 0u;  // 000479EC xor eax, eax
loc_000479EE:
    c.ecx = R32(0x901ED4u);  // 000479EE mov ecx, [0x00901ED4]
    c.edx = R32(c.ecx + 0x8u);  // 000479F4 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000479F7 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 000479FA mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 00047A00 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 00047A06 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 00047A09 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 00047A0F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 00047A15 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 00047A1A inc [eax+0x30C]
loc_00047A20:
    return Ret(c, 0xC);  // 00047A20 ret 0x0C
}

// cd_Register3 (00047A50)
void cd_Register3(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00047A50 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00047A55 sub esp, 0x20
    Push(c, c.esi);  // 00047A58 push esi
    c.esi = c.ecx;  // 00047A59 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00047A5B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00047A5E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00047A64 inc edx
    c.eax = c.esp + 0x4u;  // 00047A65 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00047A69 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00047A6F mov edx, [esi]
    Push(c, c.eax);  // 00047A71 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00047A75);  // 00047A72 call [edx+0x04]
    c.edx = R32(c.esi);  // 00047A75 mov edx, [esi]
    Push(c, c.esi);  // 00047A77 push esi
    c.eax = c.esp + 0x8u;  // 00047A78 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00047A7C push eax
    c.ecx = c.esi;  // 00047A7D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00047A82);  // 00047A7F call [edx+0x04]
    Push(c, c.eax);  // 00047A82 push eax
    c.ecx = 0x902AC0u;  // 00047A83 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00047A8D);  // 00047A88 call 0x00093C70
    c.ecx = R32(0x899B44u);  // 00047A8D mov ecx, [0x00899B44]
    Push(c, c.ecx);  // 00047A93 push ecx
    Push(c, 0x897D30u);  // 00047A94 push 0x897D30
    Push(c, 0x901FACu);  // 00047A99 push 0x901FAC
    CallAt(c, 0x000761F0, 0x00047AA3);  // 00047A9E call 0x000761F0
    c.edx = R32(0x899C38u);  // 00047AA3 mov edx, [0x00899C38]
    Push(c, c.edx);  // 00047AA9 push edx
    Push(c, 0x901FB4u);  // 00047AAA push 0x901FB4
    CallAt(c, 0x00076210, 0x00047AB4);  // 00047AAF call 0x00076210
    c.eax = R32(0x899D30u);  // 00047AB4 mov eax, [0x00899D30]
    Push(c, c.eax);  // 00047AB9 push eax
    Push(c, 0x901FA8u);  // 00047ABA push 0x901FA8
    CallAt(c, 0x00076210, 0x00047AC4);  // 00047ABF call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 00047AC4 add esp, 0x1C
    c.esi = Pop(c);  // 00047AC7 pop esi
    c.esp = c.esp + 0x20u;  // 00047AC8 add esp, 0x20
    return Ret(c);  // 00047ACB ret
}

// cd_Init (00047AD0)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init(X86Context& c) {
    Push(c, 0xCu);  // 00047AD0 push 0x0C
    CallAt(c, 0x00042C10, 0x00047AD7);  // 00047AD2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00047AD7 add esp, 0x04
    if (c.eax != 0) {  // 00047ADC jz 0x00047B05
        W32(c.eax, 0x7B3EC0u);  // 00047ADE mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00047AE4 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 00047AEA mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 00047AED mov [0x00909904], eax
        W32(c.eax, 0x7B43ECu);  // 00047AF2 mov dword ptr [eax], 0x7B43EC
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xFDu));  // 00047AF8 and byte ptr [0x00901E8D], 0xFD
        W32(0x901ED4u, c.eax);  // 00047AFF mov [0x00901ED4], eax
        return Ret(c);  // 00047B04 ret
    }
    W32(0x901ED4u, 0x0u);  // 00047B05 mov dword ptr [0x00901ED4], 0x00
    return Ret(c);  // 00047B0F ret
}

// cd_Construct (00047D70)
// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00047D70 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00047D76 jz 0x00047D7E
        W32(c.eax, 0x7B441Cu);  // 00047D78 mov dword ptr [eax], 0x7B441C
    }
    return Ret(c);  // 00047D7E ret
}

// cd_RegisterName (00047D80)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00047D80 sub esp, 0x20
    Push(c, 0x7B4410u);  // 00047D83 push 0x7B4410
    c.ecx = c.esp + 0x4u;  // 00047D88 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00047D91);  // 00047D8C call 0x00011060
    Push(c, 0x47D70u);  // 00047D91 push 0x47D70
    c.eax = c.esp + 0x4u;  // 00047D96 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00047D9A push eax
    c.ecx = 0x902AD4u;  // 00047D9B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x00047DA5);  // 00047DA0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 00047DA5 add esp, 0x20
    return Ret(c);  // 00047DA8 ret
}

// cd_RegisterName_00052E50 (00052E50)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_00052E50(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00052E50 sub esp, 0x20
    Push(c, 0x7B71BCu);  // 00052E53 push 0x7B71BC
    c.ecx = c.esp + 0x4u;  // 00052E58 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00052E61);  // 00052E5C call 0x00011060
    Push(c, 0x52E40u);  // 00052E61 push 0x52E40
    c.eax = c.esp + 0x4u;  // 00052E66 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00052E6A push eax
    c.ecx = 0x902AD4u;  // 00052E6B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x00052E75);  // 00052E70 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 00052E75 add esp, 0x20
    return Ret(c);  // 00052E78 ret
}

// Shader_GetName_00052E80 (00052E80)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_00052E80(X86Context& c) {
    Push(c, c.esi);  // 00052E80 push esi
    c.esi = R32(c.esp + 0x8u);  // 00052E81 mov esi, [esp+0x08]
    Push(c, 0x7B71BCu);  // 00052E85 push 0x7B71BC
    c.ecx = c.esi;  // 00052E8A mov ecx, esi
    CallAt(c, 0x00011060, 0x00052E91);  // 00052E8C call 0x00011060
    c.eax = c.esi;  // 00052E91 mov eax, esi
    c.esi = Pop(c);  // 00052E93 pop esi
    return Ret(c, 0x4);  // 00052E94 ret 0x04
}

// cd_Init_00053240 (00053240)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init_00053240(X86Context& c) {
    Push(c, 0xCu);  // 00053240 push 0x0C
    CallAt(c, 0x00042C10, 0x00053247);  // 00053242 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00053247 add esp, 0x04
    if (c.eax != 0) {  // 0005324C jz 0x00053275
        W32(c.eax, 0x7B3EC0u);  // 0005324E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00053254 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0005325A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0005325D mov [0x00909904], eax
        W32(c.eax, 0x7B7478u);  // 00053262 mov dword ptr [eax], 0x7B7478
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0x7Fu));  // 00053268 and byte ptr [0x00901E8E], 0x7F
        W32(0x901F68u, c.eax);  // 0005326F mov [0x00901F68], eax
        return Ret(c);  // 00053274 ret
    }
    W32(0x901F68u, 0x0u);  // 00053275 mov dword ptr [0x00901F68], 0x00
    return Ret(c);  // 0005327F ret
}

// cdWorld_AddToList (000532A0)
void cdWorld_AddToList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000532A0 push ebp
    c.ebp = c.esp;  // 000532A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000532A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 000532A6 sub esp, 0x48
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 000532A9 mov al, byte ptr [0x00901E8E]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 000532B0 push esi
    Push(c, c.edi);  // 000532B1 push edi
    if (int8_t(ua) < 0) goto loc_000533F3;  // 000532B2 js 0x000533F3
    c.esi = R32(c.ebp + 0x8u);  // 000532B8 mov esi, [ebp+0x08]
    c.edi = R32(c.ebp + 0xCu);  // 000532BB mov edi, [ebp+0x0C]
    c.xmm[0] = M128(c.edi + 0x10u);  // 000532BE movaps xmm0, [edi+0x10]
    c.eax = c.esi;  // 000532C2 mov eax, esi
    c.ecx = R32(c.eax);  // 000532C4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000532C6 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 000532C9 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000532CD mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 000532D0 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 000532D4 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 000532D7 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 000532DB mov [esp+0x1C], edx
    c.xmm[2] = M128(c.esp + 0x10u);  // 000532DF movaps xmm2, [esp+0x10]
    c.eax = c.esi + 0x10u;  // 000532E4 lea eax, [esi+0x10]
    c.ecx = R32(c.eax);  // 000532E7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000532E9 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 000532EC mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000532F0 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 000532F3 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 000532F7 mov edx, [eax+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000532FA mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000532FE mov [esp+0x3C], edx
    c.xmm[3] = M128(c.esp + 0x30u);  // 00053302 movaps xmm3, [esp+0x30]
    c.eax = c.esi + 0x20u;  // 00053307 lea eax, [esi+0x20]
    c.ecx = R32(c.eax);  // 0005330A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0005330C mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0005330F mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00053313 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 00053316 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 0005331A mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 0005331D mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00053321 mov [esp+0x4C], edx
    c.eax = c.esi + 0x30u;  // 00053325 lea eax, [esi+0x30]
    c.ecx = R32(c.eax);  // 00053328 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0005332A mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0005332D mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00053331 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 00053334 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 00053338 mov edx, [eax+0x0C]
    c.eax = R32(c.edi + 0x20u);  // 0005333B mov eax, [edi+0x20]
    c.xmm[1] = c.xmm[0];  // 0005333E movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00053341 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 00053345 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 00053348 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0005334C mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 00053350 movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[2]);  // 00053355 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00053358 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0005335B shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0005335F mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00053362 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00053365 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x40u);  // 00053369 movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 0005336E push eax
    c.ecx = c.esp + 0x44u;  // 0005336F lea ecx, [esp+0x44]
    AddPs(c.xmm[1], c.xmm[3]);  // 00053373 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 00053376 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 00053379 addps xmm1, xmm0
    Push(c, c.ecx);  // 0005337C push ecx
    M128(c.esp + 0x48u) = c.xmm[1];  // 0005337D movaps [esp+0x48], xmm1
    CallAt(c, 0x00029200, 0x00053387);  // 00053382 call 0x00029200
    c.esp = c.esp + 0x8u;  // 00053387 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_000533F3;  // 0005338C jz 0x000533F3
    c.eax = R32(0x9025A8u);  // 0005338E mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 00053393 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00053396 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.edx = c.eax + 0x1Cu;  // 00053399 lea edx, [eax+0x1C]
    W32(0x9025A8u, c.edx);  // 0005339C mov [0x009025A8], edx
    if (ua != 0) {  // 000533A2 jz 0x000533B8
        c.ecx = R32(c.ebp + 0x10u);  // 000533A4 mov ecx, [ebp+0x10]
        W32(c.eax + 0xCu, c.esi);  // 000533A7 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edi);  // 000533AA mov [eax+0x10], edi
        W32(c.eax, 0x7B7470u);  // 000533AD mov dword ptr [eax], 0x7B7470
        W32(c.eax + 0x14u, c.ecx);  // 000533B3 mov [eax+0x14], ecx
        goto loc_000533BA;  // 000533B6 jmp 0x000533BA
    }
    c.eax = 0u;  // 000533B8 xor eax, eax
loc_000533BA:
    W32(c.eax + 0x18u, 0x0u);  // 000533BA mov dword ptr [eax+0x18], 0x00
    c.edx = R32(0x901F68u);  // 000533C1 mov edx, [0x00901F68]
    c.ecx = R32(c.edx + 0x8u);  // 000533C7 mov ecx, [edx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 000533CA mov [eax+0x08], ecx
    c.edx = R32(0x90259Cu);  // 000533CD mov edx, [0x0090259C]
    c.ecx = R32(c.edx + 0x304u);  // 000533D3 mov ecx, [edx+0x304]
    W32(c.eax + 0x4u, c.ecx);  // 000533D9 mov [eax+0x04], ecx
    c.edx = R32(0x90259Cu);  // 000533DC mov edx, [0x0090259C]
    W32(c.edx + 0x304u, c.eax);  // 000533E2 mov [edx+0x304], eax
    c.eax = R32(0x90259Cu);  // 000533E8 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 000533ED inc [eax+0x30C]
loc_000533F3:
    c.edi = Pop(c);  // 000533F3 pop edi
    c.esi = Pop(c);  // 000533F4 pop esi
    c.esp = c.ebp;  // 000533F5 mov esp, ebp
    c.ebp = Pop(c);  // 000533F7 pop ebp
    return Ret(c, 0xC);  // 000533F8 ret 0x0C
}

// cd_Construct_00053400 (00053400)
// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct_00053400(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00053400 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00053406 jz 0x0005340E
        W32(c.eax, 0x7B74A4u);  // 00053408 mov dword ptr [eax], 0x7B74A4
    }
    return Ret(c);  // 0005340E ret
}

// cd_RegisterName_00053410 (00053410)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_00053410(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00053410 sub esp, 0x20
    Push(c, 0x7B749Cu);  // 00053413 push 0x7B749C
    c.ecx = c.esp + 0x4u;  // 00053418 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00053421);  // 0005341C call 0x00011060
    Push(c, 0x53400u);  // 00053421 push 0x53400
    c.eax = c.esp + 0x4u;  // 00053426 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0005342A push eax
    c.ecx = 0x902AD4u;  // 0005342B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x00053435);  // 00053430 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 00053435 add esp, 0x20
    return Ret(c);  // 00053438 ret
}

// Shader_InitVertexShaders (00053F20)
void Shader_InitVertexShaders(X86Context& c) {
    Push(c, c.ebx);  // 00053F20 push ebx
    Push(c, c.ebp);  // 00053F21 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00053F22 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00053F26 push esi
    Push(c, c.edi);  // 00053F27 push edi
    c.esi = 0x89FC4Cu;  // 00053F28 mov esi, 0x89FC4C
    c.edi = 0x902208u;  // 00053F2D mov edi, 0x902208
    c.ebx = 0x2u;  // 00053F32 mov ebx, 0x02
loc_00053F37:
    c.eax = R32(c.esi);  // 00053F37 mov eax, [esi]
    Push(c, c.eax);  // 00053F39 push eax
    Push(c, c.ebp);  // 00053F3A push ebp
    Push(c, c.edi);  // 00053F3B push edi
    CallAt(c, 0x000761F0, 0x00053F41);  // 00053F3C call 0x000761F0
    c.esp = c.esp + 0xCu;  // 00053F41 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 00053F44 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 00053F47 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 00053F4A dec ebx
    if (c.ebx != 0) goto loc_00053F37;  // 00053F4B jnz 0x00053F37
    c.edi = Pop(c);  // 00053F4D pop edi
    c.esi = Pop(c);  // 00053F4E pop esi
    c.ebp = Pop(c);  // 00053F4F pop ebp
    c.ebx = Pop(c);  // 00053F50 pop ebx
    return Ret(c);  // 00053F51 ret
}

// Shader_InitPixelShaders (00053FA0)
// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders(X86Context& c) {
    Push(c, c.esi);  // 00053FA0 push esi
    Push(c, c.edi);  // 00053FA1 push edi
    c.esi = 0u;  // 00053FA2 xor esi, esi
    c.edi = 0x4u;  // 00053FA4 mov edi, 0x04
    // 00053FA9 lea esp, [esp] (filler)
loc_00053FB0:
    c.eax = R32(c.esi + 0x8A0460u);  // 00053FB0 mov eax, [esi+0x8A0460]
    Push(c, c.eax);  // 00053FB6 push eax
    c.ecx = c.esi + 0x90222Cu;  // 00053FB7 lea ecx, [esi+0x90222C]
    Push(c, c.ecx);  // 00053FBD push ecx
    CallAt(c, 0x00076210, 0x00053FC3);  // 00053FBE call 0x00076210
    c.esp = c.esp + 0x8u;  // 00053FC3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 00053FC6 add esi, 0x04
    c.edi = c.edi - 1u;  // 00053FC9 dec edi
    if (c.edi != 0) goto loc_00053FB0;  // 00053FCA jnz 0x00053FB0
    c.edi = Pop(c);  // 00053FCC pop edi
    c.esi = Pop(c);  // 00053FCD pop esi
    return Ret(c);  // 00053FCE ret
}

// Shader_InitPixelShaders_00053FD0 (00053FD0)
// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders_00053FD0(X86Context& c) {
    Push(c, c.esi);  // 00053FD0 push esi
    Push(c, c.edi);  // 00053FD1 push edi
    c.esi = 0u;  // 00053FD2 xor esi, esi
    c.edi = 0x2u;  // 00053FD4 mov edi, 0x02
    // 00053FD9 lea esp, [esp] (filler)
loc_00053FE0:
    c.eax = R32(c.esi + 0x8A0650u);  // 00053FE0 mov eax, [esi+0x8A0650]
    Push(c, c.eax);  // 00053FE6 push eax
    c.ecx = c.esi + 0x90223Cu;  // 00053FE7 lea ecx, [esi+0x90223C]
    Push(c, c.ecx);  // 00053FED push ecx
    CallAt(c, 0x00076210, 0x00053FF3);  // 00053FEE call 0x00076210
    c.esp = c.esp + 0x8u;  // 00053FF3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 00053FF6 add esi, 0x04
    c.edi = c.edi - 1u;  // 00053FF9 dec edi
    if (c.edi != 0) goto loc_00053FE0;  // 00053FFA jnz 0x00053FE0
    c.edi = Pop(c);  // 00053FFC pop edi
    c.esi = Pop(c);  // 00053FFD pop esi
    return Ret(c);  // 00053FFE ret
}

// Shader_GetName_00054000 (00054000)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_00054000(X86Context& c) {
    Push(c, c.esi);  // 00054000 push esi
    c.esi = R32(c.esp + 0x8u);  // 00054001 mov esi, [esp+0x08]
    Push(c, 0x7B749Cu);  // 00054005 push 0x7B749C
    c.ecx = c.esi;  // 0005400A mov ecx, esi
    CallAt(c, 0x00011060, 0x00054011);  // 0005400C call 0x00011060
    c.eax = c.esi;  // 00054011 mov eax, esi
    c.esi = Pop(c);  // 00054013 pop esi
    return Ret(c, 0x4);  // 00054014 ret 0x04
}

// Shader_AddOpaqueByClass_00054360 (00054360)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass_00054360(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Cu)) & 0x2u) != 0) goto loc_000543D0;  // 00054367 jnz 0x000543D0
    c.eax = R32(0x9025A8u);  // 00054369 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0005436E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00054371 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 00054374 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 00054377 mov [0x009025A8], ecx
    if (ua != 0) {  // 0005437D jz 0x0005439C
        c.edx = R32(c.esp + 0x4u);  // 0005437F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 00054383 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 00054387 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0005438A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0005438E mov [eax+0x10], ecx
        W32(c.eax, 0x7B7740u);  // 00054391 mov dword ptr [eax], 0x7B7740
        W32(c.eax + 0x14u, c.edx);  // 00054397 mov [eax+0x14], edx
        goto loc_0005439E;  // 0005439A jmp 0x0005439E
    }
    c.eax = 0u;  // 0005439C xor eax, eax
loc_0005439E:
    c.ecx = R32(0x901F78u);  // 0005439E mov ecx, [0x00901F78]
    c.edx = R32(c.ecx + 0x8u);  // 000543A4 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 000543A7 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 000543AA mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 000543B0 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 000543B6 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 000543B9 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 000543BF mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 000543C5 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 000543CA inc [eax+0x30C]
loc_000543D0:
    return Ret(c, 0xC);  // 000543D0 ret 0x0C
}

// cd_Register3_000543E0 (000543E0)
void cd_Register3_000543E0(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 000543E0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 000543E5 sub esp, 0x20
    Push(c, c.esi);  // 000543E8 push esi
    c.esi = c.ecx;  // 000543E9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 000543EB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 000543EE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 000543F4 inc edx
    c.eax = c.esp + 0x4u;  // 000543F5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 000543F9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 000543FF mov edx, [esi]
    Push(c, c.eax);  // 00054401 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00054405);  // 00054402 call [edx+0x04]
    c.edx = R32(c.esi);  // 00054405 mov edx, [esi]
    Push(c, c.esi);  // 00054407 push esi
    c.eax = c.esp + 0x8u;  // 00054408 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0005440C push eax
    c.ecx = c.esi;  // 0005440D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00054412);  // 0005440F call [edx+0x04]
    Push(c, c.eax);  // 00054412 push eax
    c.ecx = 0x902AC0u;  // 00054413 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0005441D);  // 00054418 call 0x00093C70
    c.ecx = R32(0x8A0844u);  // 0005441D mov ecx, [0x008A0844]
    Push(c, c.ecx);  // 00054423 push ecx
    Push(c, 0x8993B0u);  // 00054424 push 0x8993B0
    Push(c, 0x90224Cu);  // 00054429 push 0x90224C
    CallAt(c, 0x000761F0, 0x00054433);  // 0005442E call 0x000761F0
    c.edx = R32(0x8A0938u);  // 00054433 mov edx, [0x008A0938]
    Push(c, c.edx);  // 00054439 push edx
    Push(c, 0x902248u);  // 0005443A push 0x902248
    CallAt(c, 0x00076210, 0x00054444);  // 0005443F call 0x00076210
    c.eax = R32(0x8A0A30u);  // 00054444 mov eax, [0x008A0A30]
    Push(c, c.eax);  // 00054449 push eax
    Push(c, 0x902254u);  // 0005444A push 0x902254
    CallAt(c, 0x00076210, 0x00054454);  // 0005444F call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 00054454 add esp, 0x1C
    c.esi = Pop(c);  // 00054457 pop esi
    c.esp = c.esp + 0x20u;  // 00054458 add esp, 0x20
    return Ret(c);  // 0005445B ret
}

// cd_Init_00054460 (00054460)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init_00054460(X86Context& c) {
    Push(c, 0xCu);  // 00054460 push 0x0C
    CallAt(c, 0x00042C10, 0x00054467);  // 00054462 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00054467 add esp, 0x04
    if (c.eax != 0) {  // 0005446C jz 0x00054495
        W32(c.eax, 0x7B3EC0u);  // 0005446E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00054474 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0005447A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0005447D mov [0x00909904], eax
        W32(c.eax, 0x7B7748u);  // 00054482 mov dword ptr [eax], 0x7B7748
        W8(0x901E8Cu, uint8_t(uint32_t(R8(0x901E8Cu)) & 0xFDu));  // 00054488 and byte ptr [0x00901E8C], 0xFD
        W32(0x901F78u, c.eax);  // 0005448F mov [0x00901F78], eax
        return Ret(c);  // 00054494 ret
    }
    W32(0x901F78u, 0x0u);  // 00054495 mov dword ptr [0x00901F78], 0x00
    return Ret(c);  // 0005449F ret
}

// cd_RegisterName_000546B0 (000546B0)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_000546B0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000546B0 sub esp, 0x20
    Push(c, 0x7B776Cu);  // 000546B3 push 0x7B776C
    c.ecx = c.esp + 0x4u;  // 000546B8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x000546C1);  // 000546BC call 0x00011060
    Push(c, 0x546A0u);  // 000546C1 push 0x546A0
    c.eax = c.esp + 0x4u;  // 000546C6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000546CA push eax
    c.ecx = 0x902AD4u;  // 000546CB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x000546D5);  // 000546D0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 000546D5 add esp, 0x20
    return Ret(c);  // 000546D8 ret
}

// Shader_GetName_000546E0 (000546E0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_000546E0(X86Context& c) {
    Push(c, c.esi);  // 000546E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000546E1 mov esi, [esp+0x08]
    Push(c, 0x7B776Cu);  // 000546E5 push 0x7B776C
    c.ecx = c.esi;  // 000546EA mov ecx, esi
    CallAt(c, 0x00011060, 0x000546F1);  // 000546EC call 0x00011060
    c.eax = c.esi;  // 000546F1 mov eax, esi
    c.esi = Pop(c);  // 000546F3 pop esi
    return Ret(c, 0x4);  // 000546F4 ret 0x04
}

// cd_Register2_00054A20 (00054A20)
void cd_Register2_00054A20(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00054A20 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00054A25 sub esp, 0x20
    Push(c, c.esi);  // 00054A28 push esi
    c.esi = c.ecx;  // 00054A29 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00054A2B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00054A2E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00054A34 inc edx
    c.eax = c.esp + 0x4u;  // 00054A35 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00054A39 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00054A3F mov edx, [esi]
    Push(c, c.eax);  // 00054A41 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00054A45);  // 00054A42 call [edx+0x04]
    c.edx = R32(c.esi);  // 00054A45 mov edx, [esi]
    Push(c, c.esi);  // 00054A47 push esi
    c.eax = c.esp + 0x8u;  // 00054A48 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00054A4C push eax
    c.ecx = c.esi;  // 00054A4D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00054A52);  // 00054A4F call [edx+0x04]
    Push(c, c.eax);  // 00054A52 push eax
    c.ecx = 0x902AC0u;  // 00054A53 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00054A5D);  // 00054A58 call 0x00093C70
    c.ecx = R32(0x8A0AE4u);  // 00054A5D mov ecx, [0x008A0AE4]
    Push(c, c.ecx);  // 00054A63 push ecx
    Push(c, 0x8994F0u);  // 00054A64 push 0x8994F0
    Push(c, 0x90225Cu);  // 00054A69 push 0x90225C
    CallAt(c, 0x000761F0, 0x00054A73);  // 00054A6E call 0x000761F0
    c.edx = R32(0x8A0BD8u);  // 00054A73 mov edx, [0x008A0BD8]
    Push(c, c.edx);  // 00054A79 push edx
    Push(c, 0x902264u);  // 00054A7A push 0x902264
    CallAt(c, 0x00076210, 0x00054A84);  // 00054A7F call 0x00076210
    c.esp = c.esp + 0x14u;  // 00054A84 add esp, 0x14
    c.esi = Pop(c);  // 00054A87 pop esi
    c.esp = c.esp + 0x20u;  // 00054A88 add esp, 0x20
    return Ret(c);  // 00054A8B ret
}

// cd_Init_00054A90 (00054A90)
// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init_00054A90(X86Context& c) {
    Push(c, 0xCu);  // 00054A90 push 0x0C
    CallAt(c, 0x00042C10, 0x00054A97);  // 00054A92 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00054A97 add esp, 0x04
    if (c.eax != 0) {  // 00054A9C jz 0x00054AC5
        W32(c.eax, 0x7B3EC0u);  // 00054A9E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00054AA4 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 00054AAA mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 00054AAD mov [0x00909904], eax
        W32(c.eax, 0x7B7A20u);  // 00054AB2 mov dword ptr [eax], 0x7B7A20
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0xEFu));  // 00054AB8 and byte ptr [0x00901E8E], 0xEF
        W32(0x901F80u, c.eax);  // 00054ABF mov [0x00901F80], eax
        return Ret(c);  // 00054AC4 ret
    }
    W32(0x901F80u, 0x0u);  // 00054AC5 mov dword ptr [0x00901F80], 0x00
    return Ret(c);  // 00054ACF ret
}

// cd_Construct_000552D0 (000552D0)
// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct_000552D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000552D0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 000552D6 jz 0x000552DE
        W32(c.eax, 0x7B7A58u);  // 000552D8 mov dword ptr [eax], 0x7B7A58
    }
    return Ret(c);  // 000552DE ret
}

// cd_RegisterName_000552E0 (000552E0)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_000552E0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000552E0 sub esp, 0x20
    Push(c, 0x7B7A48u);  // 000552E3 push 0x7B7A48
    c.ecx = c.esp + 0x4u;  // 000552E8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x000552F1);  // 000552EC call 0x00011060
    Push(c, 0x552D0u);  // 000552F1 push 0x552D0
    c.eax = c.esp + 0x4u;  // 000552F6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000552FA push eax
    c.ecx = 0x902AD4u;  // 000552FB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x00055305);  // 00055300 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 00055305 add esp, 0x20
    return Ret(c);  // 00055308 ret
}

// Shader_GetName_00055310 (00055310)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_00055310(X86Context& c) {
    Push(c, c.esi);  // 00055310 push esi
    c.esi = R32(c.esp + 0x8u);  // 00055311 mov esi, [esp+0x08]
    Push(c, 0x7B7A48u);  // 00055315 push 0x7B7A48
    c.ecx = c.esi;  // 0005531A mov ecx, esi
    CallAt(c, 0x00011060, 0x00055321);  // 0005531C call 0x00011060
    c.eax = c.esi;  // 00055321 mov eax, esi
    c.esi = Pop(c);  // 00055323 pop esi
    return Ret(c, 0x4);  // 00055324 ret 0x04
}

// cdSky_AddToList (00055330)
// the sky: on the translucent list, its layers in order (the key 1 minus the material's layer, +0x30)
void cdSky_AddToList(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Eu)) & 0x10u) != 0) goto loc_000553AA;  // 00055337 jnz 0x000553AA
    c.eax = R32(0x9025A8u);  // 00055339 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0005533E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00055341 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 00055344 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 00055347 mov [0x009025A8], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0005534D mov ecx, [esp+0x0C]
    if (ua != 0) {  // 00055351 jz 0x0005536C
        c.edx = R32(c.esp + 0x4u);  // 00055353 mov edx, [esp+0x04]
        W32(c.eax + 0xCu, c.edx);  // 00055357 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x8u);  // 0005535A mov edx, [esp+0x08]
        W32(c.eax + 0x10u, c.edx);  // 0005535E mov [eax+0x10], edx
        W32(c.eax, 0x7B7A50u);  // 00055361 mov dword ptr [eax], 0x7B7A50
        W32(c.eax + 0x14u, c.ecx);  // 00055367 mov [eax+0x14], ecx
        goto loc_0005536E;  // 0005536A jmp 0x0005536E
    }
    c.eax = 0u;  // 0005536C xor eax, eax
loc_0005536E:
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x30u)));  // 0005536E cvtsi2ss xmm0, [ecx+0x30]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 00055373 movss xmm1, dword ptr [0x0083EB9C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0005537B subss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0005537F movss [eax+0x08], xmm1
    c.ecx = R32(0x90259Cu);  // 00055384 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x308u);  // 0005538A mov edx, [ecx+0x308]
    W32(c.eax + 0x4u, c.edx);  // 00055390 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 00055393 mov ecx, [0x0090259C]
    W32(c.ecx + 0x308u, c.eax);  // 00055399 mov [ecx+0x308], eax
    c.eax = R32(0x90259Cu);  // 0005539F mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 000553A4 inc [eax+0x310]
loc_000553AA:
    return Ret(c, 0xC);  // 000553AA ret 0x0C
}

// cd_Register2_0007B600 (0007B600)
void cd_Register2_0007B600(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0007B600 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0007B605 sub esp, 0x20
    Push(c, c.esi);  // 0007B608 push esi
    c.esi = c.ecx;  // 0007B609 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0007B60B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0007B60E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0007B614 inc edx
    c.eax = c.esp + 0x4u;  // 0007B615 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0007B619 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0007B61F mov edx, [esi]
    Push(c, c.eax);  // 0007B621 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0007B625);  // 0007B622 call [edx+0x04]
    c.edx = R32(c.esi);  // 0007B625 mov edx, [esi]
    Push(c, c.esi);  // 0007B627 push esi
    c.eax = c.esp + 0x8u;  // 0007B628 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0007B62C push eax
    c.ecx = c.esi;  // 0007B62D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0007B632);  // 0007B62F call [edx+0x04]
    Push(c, c.eax);  // 0007B632 push eax
    c.ecx = 0x902AC0u;  // 0007B633 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0007B63D);  // 0007B638 call 0x00093C70
    c.ecx = R32(0x8BAEB4u);  // 0007B63D mov ecx, [0x008BAEB4]
    Push(c, c.ecx);  // 0007B643 push ecx
    Push(c, 0x8BAFE0u);  // 0007B644 push 0x8BAFE0
    Push(c, 0x903D68u);  // 0007B649 push 0x903D68
    CallAt(c, 0x000761F0, 0x0007B653);  // 0007B64E call 0x000761F0
    c.edx = R32(0x8BAFA8u);  // 0007B653 mov edx, [0x008BAFA8]
    Push(c, c.edx);  // 0007B659 push edx
    Push(c, 0x903D64u);  // 0007B65A push 0x903D64
    CallAt(c, 0x00076210, 0x0007B664);  // 0007B65F call 0x00076210
    c.esp = c.esp + 0x14u;  // 0007B664 add esp, 0x14
    c.esi = Pop(c);  // 0007B667 pop esi
    c.esp = c.esp + 0x20u;  // 0007B668 add esp, 0x20
    return Ret(c);  // 0007B66B ret
}

// Shader_GetName_0007B780 (0007B780)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_0007B780(X86Context& c) {
    Push(c, c.esi);  // 0007B780 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007B781 mov esi, [esp+0x08]
    Push(c, 0x7C19E4u);  // 0007B785 push 0x7C19E4
    c.ecx = c.esi;  // 0007B78A mov ecx, esi
    CallAt(c, 0x00011060, 0x0007B791);  // 0007B78C call 0x00011060
    c.eax = c.esi;  // 0007B791 mov eax, esi
    c.esi = Pop(c);  // 0007B793 pop esi
    return Ret(c, 0x4);  // 0007B794 ret 0x04
}

// cd_RegisterName_0007B920 (0007B920)
// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName_0007B920(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0007B920 sub esp, 0x20
    Push(c, 0x7C19E4u);  // 0007B923 push 0x7C19E4
    c.ecx = c.esp + 0x4u;  // 0007B928 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0007B931);  // 0007B92C call 0x00011060
    Push(c, 0x7B910u);  // 0007B931 push 0x7B910
    c.eax = c.esp + 0x4u;  // 0007B936 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0007B93A push eax
    c.ecx = 0x902AD4u;  // 0007B93B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0007B945);  // 0007B940 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0007B945 add esp, 0x20
    return Ret(c);  // 0007B948 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00044BC0) { decomp::exact::Movss(ctx); }
DECOMP_FUNC(00044BE0) { decomp::exact::Movss_00044BE0(ctx); }
DECOMP_FUNC(00044C10) { decomp::exact::OceanPair(ctx); }
DECOMP_FUNC(00044CA0) { decomp::exact::OceanPair_00044CA0(ctx); }
DECOMP_FUNC(00044D30) { decomp::exact::OceanPair_00044D30(ctx); }
DECOMP_FUNC(00044DF0) { decomp::exact::OceanWave(ctx); }
DECOMP_FUNC(00044E10) { decomp::exact::OceanWave_00044E10(ctx); }
DECOMP_FUNC(00044E30) { decomp::exact::OceanWave_00044E30(ctx); }
DECOMP_FUNC(00044E50) { decomp::exact::OceanWave_00044E50(ctx); }
DECOMP_FUNC(00044E70) { decomp::exact::OceanWave_00044E70(ctx); }
DECOMP_FUNC(00044E90) { decomp::exact::OceanWave_00044E90(ctx); }
DECOMP_FUNC(00044EB0) { decomp::exact::cdOcean_ResetWaveSets(ctx); }
DECOMP_FUNC(00044EE0) { decomp::exact::Water_GetHeight(ctx); }
DECOMP_FUNC(00045620) { decomp::exact::R_GetDebugViewMode(ctx); }
DECOMP_FUNC(000462F0) { decomp::exact::Func_000462F0(ctx); }
DECOMP_FUNC(000463C0) { decomp::exact::cdSimpleInstance_AddInstance(ctx); }
DECOMP_FUNC(00046870) { decomp::exact::cdDebug_InitMaterial(ctx); }
DECOMP_FUNC(00046900) { decomp::exact::cd_Register2(ctx); }
DECOMP_FUNC(00046DD0) { decomp::exact::Shader_GetName(ctx); }
DECOMP_FUNC(00047200) { decomp::exact::ShaderPCUV_InitMaterial(ctx); }
DECOMP_FUNC(00047230) { decomp::exact::cd_Register2_00047230(ctx); }
DECOMP_FUNC(000474E0) { decomp::exact::ShaderPCUV_AddToList(ctx); }
DECOMP_FUNC(00047650) { decomp::exact::Shader_GetName_00047650(ctx); }
DECOMP_FUNC(000476B0) { decomp::exact::nglSetTextureAnimFrame(ctx); }
DECOMP_FUNC(000479B0) { decomp::exact::Shader_AddOpaqueByClass(ctx); }
DECOMP_FUNC(00047A50) { decomp::exact::cd_Register3(ctx); }
DECOMP_FUNC(00047AD0) { decomp::exact::cd_Init(ctx); }
DECOMP_FUNC(00047D70) { decomp::exact::cd_Construct(ctx); }
DECOMP_FUNC(00047D80) { decomp::exact::cd_RegisterName(ctx); }
DECOMP_FUNC(00052E50) { decomp::exact::cd_RegisterName_00052E50(ctx); }
DECOMP_FUNC(00052E80) { decomp::exact::Shader_GetName_00052E80(ctx); }
DECOMP_FUNC(00053240) { decomp::exact::cd_Init_00053240(ctx); }
DECOMP_FUNC(000532A0) { decomp::exact::cdWorld_AddToList(ctx); }
DECOMP_FUNC(00053400) { decomp::exact::cd_Construct_00053400(ctx); }
DECOMP_FUNC(00053410) { decomp::exact::cd_RegisterName_00053410(ctx); }
DECOMP_FUNC(00053F20) { decomp::exact::Shader_InitVertexShaders(ctx); }
DECOMP_FUNC(00053FA0) { decomp::exact::Shader_InitPixelShaders(ctx); }
DECOMP_FUNC(00053FD0) { decomp::exact::Shader_InitPixelShaders_00053FD0(ctx); }
DECOMP_FUNC(00054000) { decomp::exact::Shader_GetName_00054000(ctx); }
DECOMP_FUNC(00054360) { decomp::exact::Shader_AddOpaqueByClass_00054360(ctx); }
DECOMP_FUNC(000543E0) { decomp::exact::cd_Register3_000543E0(ctx); }
DECOMP_FUNC(00054460) { decomp::exact::cd_Init_00054460(ctx); }
DECOMP_FUNC(000546B0) { decomp::exact::cd_RegisterName_000546B0(ctx); }
DECOMP_FUNC(000546E0) { decomp::exact::Shader_GetName_000546E0(ctx); }
DECOMP_FUNC(00054A20) { decomp::exact::cd_Register2_00054A20(ctx); }
DECOMP_FUNC(00054A90) { decomp::exact::cd_Init_00054A90(ctx); }
DECOMP_FUNC(000552D0) { decomp::exact::cd_Construct_000552D0(ctx); }
DECOMP_FUNC(000552E0) { decomp::exact::cd_RegisterName_000552E0(ctx); }
DECOMP_FUNC(00055310) { decomp::exact::Shader_GetName_00055310(ctx); }
DECOMP_FUNC(00055330) { decomp::exact::cdSky_AddToList(ctx); }
DECOMP_FUNC(0007B600) { decomp::exact::cd_Register2_0007B600(ctx); }
DECOMP_FUNC(0007B780) { decomp::exact::Shader_GetName_0007B780(ctx); }
DECOMP_FUNC(0007B920) { decomp::exact::cd_RegisterName_0007B920(ctx); }
