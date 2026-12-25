// server / sv, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// SV_LinkEntity (002D7FE0): an entity put in the world's sectors: its bounds packed in solid, the box in world space (a turned one by its radius), the map cells it touches found, and the link made in each kind of list its contents ask for
void SV_LinkEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D7FE0 push ebp
    c.ebp = c.esp;  // 002D7FE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D7FE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x268u;  // 002D7FE6 sub esp, 0x268
    c.eax = R32(c.edi + 0x224u);  // 002D7FEC mov eax, [edi+0x224]
    ua = c.eax;
    Push(c, c.ebx);  // 002D7FF4 push ebx
    Push(c, c.esi);  // 002D7FF5 push esi
    if (ua == 0) goto loc_002D86A0;  // 002D7FF6 jz 0x002D86A0
    c.esi = R32(c.edi + 0xDCu);  // 002D7FFC mov esi, [edi+0xDC]
    if (c.esi != 0) {  // 002D8004 jz 0x002D8015
        W32(c.edi + 0xACu, 0xFFFFFFu);  // 002D8006 mov dword ptr [edi+0xAC], 0xFFFFFF
        goto loc_002D80BE;  // 002D8010 jmp 0x002D80BE
    }
    if ((R32(c.edi + 0x134u) & 0x200C001u) == 0) goto loc_002D80B4;  // 002D801F jz 0x002D80B4
    c.edx = uint32_t(sse_cvtt(F(c.edi + 0xF0u)));  // 002D8025 cvttss2si edx, [edi+0xF0]
    if (int32_t(c.edx) < int32_t(0x1u)) {  // 002D8030 jnl 0x002D8039
        c.edx = 0x1u;  // 002D8032 mov edx, 0x01
        goto loc_002D8046;  // 002D8037 jmp 0x002D8046
    }
    if (int32_t(c.edx) <= int32_t(0xFFu)) goto loc_002D8046;  // 002D803F jle 0x002D8046
    c.edx = 0xFFu;  // 002D8041 mov edx, 0xFF
loc_002D8046:
    LoadSS(c, 0, R32(0x83EB20u));  // 002D8046 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 002D804E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0xE8u);  // 002D8051 subss xmm1, [edi+0xE8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002D8059 cvttss2si ecx, xmm1
    if (int32_t(c.ecx) < int32_t(0x1u)) {  // 002D8060 jnl 0x002D8069
        c.ecx = 0x1u;  // 002D8062 mov ecx, 0x01
        goto loc_002D8076;  // 002D8067 jmp 0x002D8076
    }
    if (int32_t(c.ecx) <= int32_t(0xFFu)) goto loc_002D8076;  // 002D806F jle 0x002D8076
    c.ecx = 0xFFu;  // 002D8071 mov ecx, 0xFF
loc_002D8076:
    LoadSS(c, 1, R32(c.edi + 0xF8u));  // 002D8076 movss xmm1, dword ptr [edi+0xF8]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EEACu);  // 002D807E addss xmm1, [0x0083EEAC]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002D8086 cvttss2si eax, xmm1
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002D808D jnl 0x002D8096
        c.eax = 0x1u;  // 002D808F mov eax, 0x01
        goto loc_002D80A2;  // 002D8094 jmp 0x002D80A2
    }
    if (int32_t(c.eax) <= int32_t(0xFFu)) goto loc_002D80A2;  // 002D809B jle 0x002D80A2
    c.eax = 0xFFu;  // 002D809D mov eax, 0xFF
loc_002D80A2:
    c.eax = c.eax << 8u;  // 002D80A2 shl eax, 0x08
    c.eax = c.eax | c.ecx;  // 002D80A5 or eax, ecx
    c.eax = c.eax << 8u;  // 002D80A7 shl eax, 0x08
    c.eax = c.eax | c.edx;  // 002D80AA or eax, edx
    W32(c.edi + 0xACu, c.eax);  // 002D80AC mov [edi+0xAC], eax
    goto loc_002D80C6;  // 002D80B2 jmp 0x002D80C6
loc_002D80B4:
    W32(c.edi + 0xACu, 0x0u);  // 002D80B4 mov dword ptr [edi+0xAC], 0x00
loc_002D80BE:
    LoadSS(c, 0, R32(0x83EB20u));  // 002D80BE movss xmm0, dword ptr [0x0083EB20]
loc_002D80C6:
    ua = c.esi;
    c.ebx = c.edi + 0x140u;  // 002D80C8 lea ebx, [edi+0x140]
    if (ua == 0) goto loc_002D8172;  // 002D80CE jz 0x002D8172
    LoadSS(c, 2, R32(c.edi + 0x150u));  // 002D80D4 movss xmm2, dword ptr [edi+0x150]
    c.xmm[1] = X86Xmm{};  // 002D80DC xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002D80E2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D810A;  // 002D80E6 jp 0x002D810A
    LoadSS(c, 2, R32(c.edi + 0x154u));  // 002D80E8 movss xmm2, dword ptr [edi+0x154]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002D80F3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D810A;  // 002D80F7 jp 0x002D810A
    LoadSS(c, 2, R32(c.edi + 0x158u));  // 002D80F9 movss xmm2, dword ptr [edi+0x158]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002D8104 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D8172;  // 002D8108 jnp 0x002D8172
loc_002D810A:
    c.eax = c.edi + 0xF0u;  // 002D810A lea eax, [edi+0xF0]
    c.ecx = c.edi + 0xE0u;  // 002D8110 lea ecx, [edi+0xE0]
    CallAt(c, 0x00299F00, 0x002D811B);  // 002D8116 call 0x00299F00
    x87_push(c, double(F(c.ebx)));  // 002D811B fld [ebx]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002D811D fsub st0, st1
    c.ecx = c.edi + 0x100u;  // 002D811F lea ecx, [edi+0x100]
    c.eax = c.edi + 0x110u;  // 002D8125 lea eax, [edi+0x110]
    LoadSS(c, 0, R32(0x83EB20u));  // 002D812B movss xmm0, dword ptr [0x0083EB20]
    FstpF(c, c.ecx);  // 002D8133 fstp [ecx]
    W32(c.esp + 0x3Cu, c.ecx);  // 002D8135 mov [esp+0x3C], ecx
    W32(c.esp + 0x38u, c.eax);  // 002D8139 mov [esp+0x38], eax
    { double v = ST(c, 0); x87_push(c, v); }  // 002D813D fld st0
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D813F fadd [ebx]
    FstpF(c, c.eax);  // 002D8141 fstp [eax]
    x87_push(c, double(F(c.ebx + 0x4u)));  // 002D8143 fld [ebx+0x04]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002D8146 fsub st0, st1
    FstpF(c, c.edi + 0x104u);  // 002D8148 fstp [edi+0x104]
    { double v = ST(c, 0); x87_push(c, v); }  // 002D814E fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D8150 fadd [ebx+0x04]
    FstpF(c, c.edi + 0x114u);  // 002D8153 fstp [edi+0x114]
    x87_push(c, double(F(c.ebx + 0x8u)));  // 002D8159 fld [ebx+0x08]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002D815C fsub st0, st1
    FstpF(c, c.edi + 0x108u);  // 002D815E fstp [edi+0x108]
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D8164 fadd [ebx+0x08]
    FstpF(c, c.edi + 0x118u);  // 002D8167 fstp [edi+0x118]
    goto loc_002D8260;  // 002D816D jmp 0x002D8260
loc_002D8172:
    c.eax = c.edi + 0xE0u;  // 002D8172 lea eax, [edi+0xE0]
    c.ecx = R32(c.eax);  // 002D8178 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D817A mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 002D817D mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D8181 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002D8184 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002D8188 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002D818B mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002D818F mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D8193 movaps xmm1, [esp+0x10]
    c.eax = c.ebx;  // 002D8198 mov eax, ebx
    c.ecx = R32(c.eax);  // 002D819A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D819C mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002D819F mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D81A3 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002D81A6 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D81AA mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002D81AD mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002D81B1 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D81B5 movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D81BA addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D81BD movaps [esp+0x10], xmm2
    c.ecx = R32(c.esp + 0x10u);  // 002D81C2 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002D81C6 mov edx, [esp+0x14]
    c.eax = c.edi + 0x100u;  // 002D81CA lea eax, [edi+0x100]
    W32(c.esp + 0x3Cu, c.eax);  // 002D81D0 mov [esp+0x3C], eax
    W32(c.eax, c.ecx);  // 002D81D4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002D81D6 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 002D81DA mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002D81DD mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 002D81E1 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002D81E4 mov [eax+0x0C], edx
    c.eax = c.edi + 0xF0u;  // 002D81E7 lea eax, [edi+0xF0]
    c.ecx = R32(c.eax);  // 002D81ED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D81EF mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 002D81F2 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D81F6 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002D81F9 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002D81FD mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002D8200 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002D8204 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D8208 movaps xmm1, [esp+0x10]
    c.eax = c.ebx;  // 002D820D mov eax, ebx
    c.ecx = R32(c.eax);  // 002D820F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D8211 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002D8214 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D8218 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002D821B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D821F mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002D8222 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002D8226 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D822A movaps xmm2, [esp+0x20]
    c.eax = c.edi + 0x110u;  // 002D822F lea eax, [edi+0x110]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D8235 addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D8238 movaps [esp+0x10], xmm2
    c.ecx = R32(c.esp + 0x10u);  // 002D823D mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002D8241 mov edx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 002D8245 mov [esp+0x38], eax
    W32(c.eax, c.ecx);  // 002D8249 mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002D824B mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 002D824F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002D8252 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 002D8256 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002D8259 mov ecx, [esp+0x3C]
    W32(c.eax + 0xCu, c.edx);  // 002D825D mov [eax+0x0C], edx
loc_002D8260:
    LoadSS(c, 1, R32(c.ecx));  // 002D8260 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D8264 subss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 002D8268 movss [ecx], xmm1
    LoadSS(c, 1, R32(c.edi + 0x104u));  // 002D826C movss xmm1, dword ptr [edi+0x104]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D8274 subss xmm1, xmm0
    W32(c.edi + 0x104u, c.xmm[1].u[0]);  // 002D8278 movss [edi+0x104], xmm1
    LoadSS(c, 1, R32(c.edi + 0x108u));  // 002D8280 movss xmm1, dword ptr [edi+0x108]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002D8288 subss xmm1, xmm0
    W32(c.edi + 0x108u, c.xmm[1].u[0]);  // 002D828C movss [edi+0x108], xmm1
    LoadSS(c, 1, R32(c.eax));  // 002D8294 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002D8298 addss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 002D829C movss [eax], xmm1
    LoadSS(c, 1, R32(c.edi + 0x114u));  // 002D82A0 movss xmm1, dword ptr [edi+0x114]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002D82A8 addss xmm1, xmm0
    W32(c.edi + 0x114u, c.xmm[1].u[0]);  // 002D82AC movss [edi+0x114], xmm1
    LoadSS(c, 1, R32(c.edi + 0x118u));  // 002D82B4 movss xmm1, dword ptr [edi+0x118]
    c.edx = 0u;  // 002D82BC xor edx, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002D82BE addss xmm1, xmm0
    W32(c.edi + 0x118u, c.xmm[1].u[0]);  // 002D82C2 movss [edi+0x118], xmm1
    W32(c.edi + 0x1B4u, c.edx);  // 002D82CA mov [edi+0x1B4], edx
    W32(c.edi + 0x1F8u, c.edx);  // 002D82D0 mov [edi+0x1F8], edx
    c.edx = c.edx | 0xFFFFFFFFu;  // 002D82D6 or edx, 0xFFFFFFFF
    W32(c.edi + 0x1FCu, c.edx);  // 002D82D9 mov [edi+0x1FC], edx
    W32(c.edi + 0x200u, c.edx);  // 002D82DF mov [edi+0x200], edx
    c.edx = c.esp + 0x5Cu;  // 002D82E5 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 002D82E9 push edx
    c.edx = c.esp + 0x74u;  // 002D82EA lea edx, [esp+0x74]
    Push(c, 0x80u);  // 002D82EE push 0x80
    Push(c, c.edx);  // 002D82F3 push edx
    c.esi = c.edi;  // 002D82F4 mov esi, edi
    CallAt(c, 0x002D5320, 0x002D82FB);  // 002D82F6 call 0x002D5320
    c.ecx = c.eax;  // 002D82FB mov ecx, eax
    c.esp = c.esp + 0xCu;  // 002D82FD add esp, 0x0C
    ua = c.ecx;
    W32(c.esp + 0x34u, c.ecx);  // 002D8302 mov [esp+0x34], ecx
    if (ua == 0) {  // 002D8306 jnz 0x002D8319
        c.eax = c.edi + 0xD0u;  // 002D8308 lea eax, [edi+0xD0]
        CallAt(c, 0x002AACB0, 0x002D8313);  // 002D830E call 0x002AACB0
        c.esi = Pop(c);  // 002D8313 pop esi
        c.ebx = Pop(c);  // 002D8314 pop ebx
        c.esp = c.ebp;  // 002D8315 mov esp, ebp
        c.ebp = Pop(c);  // 002D8317 pop ebp
        return Ret(c);  // 002D8318 ret
    }
    c.esi = R32(0x95F6B8u);  // 002D8319 mov esi, [0x0095F6B8]
    c.eax = 0u;  // 002D831F xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002D8366;  // 002D8323 jle 0x002D8366
loc_002D8325:
    c.ecx = R32(c.esp + c.eax * 4 + 0x70u);  // 002D8325 mov ecx, [esp+eax*4+0x70]
    if (c.ecx >= R32(c.esi + 0x8u)) {  // 002D832C jb 0x002D8330
        c.ecx = 0u;  // 002D832E xor ecx, ecx
    }
    c.edx = R32(c.esi + 0xCu);  // 002D8330 mov edx, [esi+0x0C]
    c.ecx = c.ecx << 4u;  // 002D8333 shl ecx, 0x04
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.edx * 1 + 0x8u)))));  // 002D8336 movsx ecx, word ptr [ecx+edx*1+0x08]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002D835D;  // 002D833E jz 0x002D835D
    c.edx = R32(c.edi + 0x1FCu);  // 002D8340 mov edx, [edi+0x1FC]
    if (c.edx == 0xFFFFFFFFu) goto loc_002D8357;  // 002D8349 jz 0x002D8357
    if (c.edx == c.ecx) goto loc_002D8357;  // 002D834D jz 0x002D8357
    W32(c.edi + 0x200u, c.ecx);  // 002D834F mov [edi+0x200], ecx
    goto loc_002D835D;  // 002D8355 jmp 0x002D835D
loc_002D8357:
    W32(c.edi + 0x1FCu, c.ecx);  // 002D8357 mov [edi+0x1FC], ecx
loc_002D835D:
    c.ecx = R32(c.esp + 0x34u);  // 002D835D mov ecx, [esp+0x34]
    c.eax = c.eax + 1u;  // 002D8361 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002D8325;  // 002D8364 jl 0x002D8325
loc_002D8366:
    c.edx = 0u;  // 002D8366 xor edx, edx
    ua = c.ecx;
    W32(c.edi + 0x1B4u, c.edx);  // 002D836A mov [edi+0x1B4], edx
    if (int32_t(ua) <= 0) goto loc_002D83BA;  // 002D8370 jle 0x002D83BA
loc_002D8372:
    c.ecx = R32(c.esp + c.edx * 4 + 0x70u);  // 002D8372 mov ecx, [esp+edx*4+0x70]
    if (c.ecx >= R32(c.esi + 0x8u)) {  // 002D8379 jb 0x002D837D
        c.ecx = 0u;  // 002D837B xor ecx, ecx
    }
    c.eax = R32(c.esi + 0xCu);  // 002D837D mov eax, [esi+0x0C]
    c.ecx = c.ecx << 4u;  // 002D8380 shl ecx, 0x04
    c.ecx = R32(c.eax + c.ecx * 1 + 0x4u);  // 002D8383 mov ecx, [eax+ecx*1+0x04]
    if (c.ecx != 0xFFFFFFFFu) {  // 002D838A jz 0x002D83AD
        c.eax = R32(c.edi + 0x1B4u);  // 002D838C mov eax, [edi+0x1B4]
        W32(c.edi + c.eax * 4 + 0x1B8u, c.ecx);  // 002D8392 mov [edi+eax*4+0x1B8], ecx
        c.ecx = R32(c.edi + 0x1B4u);  // 002D8399 mov ecx, [edi+0x1B4]
        c.ecx = c.ecx + 1u;  // 002D839F inc ecx
        c.eax = c.ecx;  // 002D83A0 mov eax, ecx
        ua = c.eax; ub = 0x10u;
        W32(c.edi + 0x1B4u, c.ecx);  // 002D83A5 mov [edi+0x1B4], ecx
        if (ua == ub) goto loc_002D83B6;  // 002D83AB jz 0x002D83B6
    }
    c.eax = R32(c.esp + 0x34u);  // 002D83AD mov eax, [esp+0x34]
    c.edx = c.edx + 1u;  // 002D83B1 inc edx
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002D8372;  // 002D83B4 jl 0x002D8372
loc_002D83B6:
    c.ecx = R32(c.esp + 0x34u);  // 002D83B6 mov ecx, [esp+0x34]
loc_002D83BA:
    if (c.edx != c.ecx) {  // 002D83BC jz 0x002D83D9
        c.eax = R32(c.esp + 0x5Cu);  // 002D83BE mov eax, [esp+0x5C]
        if (c.eax >= R32(c.esi + 0x8u)) {  // 002D83C5 jb 0x002D83C9
            c.eax = 0u;  // 002D83C7 xor eax, eax
        }
        c.ecx = R32(c.esi + 0xCu);  // 002D83C9 mov ecx, [esi+0x0C]
        c.eax = c.eax << 4u;  // 002D83CC shl eax, 0x04
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 002D83CF mov edx, [eax+ecx*1+0x04]
        W32(c.edi + 0x1F8u, c.edx);  // 002D83D3 mov [edi+0x1F8], edx
    }
    c.eax = c.ebx;  // 002D83D9 mov eax, ebx
    c.ecx = R32(c.eax);  // 002D83DB mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 002D83DD mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002D83E1 mov ecx, [eax+0x04]
    c.edx = c.edi + 0xD0u;  // 002D83E4 lea edx, [edi+0xD0]
    W32(c.esp + 0x14u, c.ecx);  // 002D83EA mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D83EE mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D83F1 mov eax, [eax+0x0C]
    W32(c.edx, 0x1u);  // 002D83F4 mov dword ptr [edx], 0x01
    LoadSS(c, 1, R32(c.edi + 0x12Cu));  // 002D83FA movss xmm1, dword ptr [edi+0x12C]
    fa = c.xmm[1].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x34u, c.edx);  // 002D8409 mov [esp+0x34], edx
    W32(c.esp + 0x18u, c.ecx);  // 002D840D mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002D8411 mov [esp+0x1C], eax
    if (!(fa > fb)) goto loc_002D8489;  // 002D8415 jbe 0x002D8489
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D8417 movaps xmm2, [ebx]
    c.ecx = c.edi + 0x120u;  // 002D841A lea ecx, [edi+0x120]
    c.eax = R32(c.ecx);  // 002D8420 mov eax, [ecx]
    W32(c.esp + 0x20u, c.eax);  // 002D8422 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x4u);  // 002D8426 mov eax, [ecx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 002D8429 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8u);  // 002D842D mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D8430 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 002D8433 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 002D8437 mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D843B movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D8440 subps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002D8443 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002D8446 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002D8449 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002D844C shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002D8450 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002D8454 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002D8458 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D845C movaps [esp+0x40], xmm0
    c.xmm[0] = c.xmm[1];  // 002D8461 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002D8464 mulss xmm0, xmm1
    if (!(c.xmm[0].f[0] > F(c.esp + 0x40u))) goto loc_002D8489;  // 002D846D jbe 0x002D8489
    c.eax = R32(c.edi + 0x130u);  // 002D846F mov eax, [edi+0x130]
    if (c.eax >= R32(c.esi + 0x8u)) {  // 002D8478 jb 0x002D847C
        c.eax = 0u;  // 002D847A xor eax, eax
    }
    c.ecx = R32(c.esi + 0xCu);  // 002D847C mov ecx, [esi+0x0C]
    c.eax = c.eax << 4u;  // 002D847F shl eax, 0x04
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.ecx * 1 + 0x2u)))));  // 002D8482 movsx eax, word ptr [eax+ecx*1+0x02]
    goto loc_002D8496;  // 002D8487 jmp 0x002D8496
loc_002D8489:
    c.edx = c.esp + 0x10u;  // 002D8489 lea edx, [esp+0x10]
    CallAt(c, 0x0023CC80, 0x002D8492);  // 002D848D call 0x0023CC80
    c.edx = R32(c.esp + 0x34u);  // 002D8492 mov edx, [esp+0x34]
loc_002D8496:
    ua = c.eax;
    W32(c.edi + 0x458u, c.eax);  // 002D8498 mov [edi+0x458], eax
    if (int32_t(ua) < 0) {  // 002D849E jnl 0x002D84E1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D84A0 movaps xmm1, [esp+0x10]
        c.xmm[0] = c.xmm[1];  // 002D84A5 movaps xmm0, xmm1
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002D84A8 shufps xmm0, xmm1, 0xAA
        c.xmm[2] = c.xmm[0];  // 002D84AC movaps xmm2, xmm0
        LoadSS(c, 0, R32(0x83EB5Cu));  // 002D84AF movss xmm0, dword ptr [0x0083EB5C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002D84B7 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002D84BB addps xmm0, xmm2
        c.xmm[2] = c.xmm[1];  // 002D84BE movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[0]; }  // 002D84C1 shufps xmm2, xmm1, 0x10
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002D84C5 shufps xmm2, xmm0, 0x08
        c.edx = c.esp + 0x40u;  // 002D84C9 lea edx, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D84CD movaps [esp+0x40], xmm2
        CallAt(c, 0x0023CC80, 0x002D84D7);  // 002D84D2 call 0x0023CC80
        c.edx = R32(c.esp + 0x34u);  // 002D84D7 mov edx, [esp+0x34]
        W32(c.edi + 0x458u, c.eax);  // 002D84DB mov [edi+0x458], eax
    }
    c.eax = R32(c.edi + 0x134u);  // 002D84E1 mov eax, [edi+0x134]
    if (c.eax == 0) {  // 002D84E9 jnz 0x002D84F8
        c.eax = c.edx;  // 002D84EB mov eax, edx
        CallAt(c, 0x002AACB0, 0x002D84F2);  // 002D84ED call 0x002AACB0
        c.esi = Pop(c);  // 002D84F2 pop esi
        c.ebx = Pop(c);  // 002D84F3 pop ebx
        c.esp = c.ebp;  // 002D84F4 mov esp, ebp
        c.ebp = Pop(c);  // 002D84F6 pop ebp
        return Ret(c);  // 002D84F7 ret
    }
    c.eax = R32(c.edi + 0x22Cu);  // 002D84F8 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_002D868C;  // 002D8500 jz 0x002D868C
    c.ecx = R32(c.edi + 0xD4u);  // 002D8506 mov ecx, [edi+0xD4]
    if (((c.ecx & 0xFF) & 0x18u) == 0) goto loc_002D868C;  // 002D850F jz 0x002D868C
    if (((c.ecx & 0xFF) & 0x8u) != 0) {  // 002D8518 jz 0x002D8594
        { uint32_t ea = (uint32_t)(0x960110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D851A movaps xmm0, [0x00960110]
        c.ecx = c.ebx;  // 002D8521 mov ecx, ebx
        c.eax = R32(c.ecx);  // 002D8523 mov eax, [ecx]
        W32(c.esp + 0x10u, c.eax);  // 002D8525 mov [esp+0x10], eax
        c.eax = R32(c.ecx + 0x4u);  // 002D8529 mov eax, [ecx+0x04]
        W32(c.esp + 0x14u, c.eax);  // 002D852C mov [esp+0x14], eax
        c.eax = R32(c.ecx + 0x8u);  // 002D8530 mov eax, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002D8533 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 002D8536 mov [esp+0x1C], ecx
        c.ecx = R32(c.ebx + 0x4u);  // 002D853A mov ecx, [ebx+0x04]
        W32(c.esp + 0x18u, c.eax);  // 002D853D mov [esp+0x18], eax
        c.eax = R32(c.ebx);  // 002D8541 mov eax, [ebx]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D8543 movaps xmm1, [esp+0x10]
        W32(c.esp + 0x24u, c.ecx);  // 002D8548 mov [esp+0x24], ecx
        c.ecx = R32(c.ebx + 0xCu);  // 002D854C mov ecx, [ebx+0x0C]
        W32(c.esp + 0x20u, c.eax);  // 002D854F mov [esp+0x20], eax
        c.eax = R32(c.ebx + 0x8u);  // 002D8553 mov eax, [ebx+0x08]
        W32(c.esp + 0x2Cu, c.ecx);  // 002D8556 mov [esp+0x2C], ecx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D855A addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(0x95FF70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D855D movaps xmm0, [0x0095FF70]
        W32(c.esp + 0x28u, c.eax);  // 002D8564 mov [esp+0x28], eax
        c.ecx = c.esp + 0x20u;  // 002D8568 lea ecx, [esp+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D856C movaps [esp+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D8571 movaps xmm1, [esp+0x20]
        c.eax = c.esp + 0x10u;  // 002D8576 lea eax, [esp+0x10]
        Push(c, c.ecx);  // 002D857A push ecx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002D857B addps xmm1, xmm0
        c.esi = c.edx;  // 002D857E mov esi, edx
        Push(c, c.eax);  // 002D8580 push eax
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D8581 movaps [esp+0x28], xmm1
        CallAt(c, 0x002BA9D0, 0x002D858B);  // 002D8586 call 0x002BA9D0
        c.esp = c.esp + 0x8u;  // 002D858B add esp, 0x08
        c.esi = Pop(c);  // 002D858E pop esi
        c.ebx = Pop(c);  // 002D858F pop ebx
        c.esp = c.ebp;  // 002D8590 mov esp, ebp
        c.ebp = Pop(c);  // 002D8592 pop ebp
        return Ret(c);  // 002D8593 ret
    }
    c.eax = R32(c.eax + 0x38u);  // 002D8594 mov eax, [eax+0x38]
    if (c.eax != 0) {  // 002D8599 jz 0x002D85BA
        LoadSS(c, 2, R32(c.eax));  // 002D859B movss xmm2, dword ptr [eax]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 002D859F movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 002D85A4 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 5, R32(c.eax + 0x10u));  // 002D85A9 movss xmm5, dword ptr [eax+0x10]
        LoadSS(c, 4, R32(c.eax + 0x14u));  // 002D85AE movss xmm4, dword ptr [eax+0x14]
        LoadSS(c, 3, R32(c.eax + 0x18u));  // 002D85B3 movss xmm3, dword ptr [eax+0x18]
        goto loc_002D85DE;  // 002D85B8 jmp 0x002D85DE
    }
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002D85BA movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002D85C0 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 002D85C6 movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 002D85CC movss xmm3, dword ptr [esp+0x28]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 002D85D2 movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 002D85D8 movss xmm5, dword ptr [esp+0x20]
loc_002D85DE:
    c.eax = c.ebx;  // 002D85DE mov eax, ebx
    c.ecx = R32(c.eax);  // 002D85E0 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 002D85E2 mov [esp+0x60], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002D85E6 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 002D85E9 mov [esp+0x64], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D85ED mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D85F0 mov eax, [eax+0x0C]
    W32(c.esp + 0x68u, c.ecx);  // 002D85F3 mov [esp+0x68], ecx
    c.ecx = R32(c.ebx);  // 002D85F7 mov ecx, [ebx]
    W32(c.esp + 0x6Cu, c.eax);  // 002D85F9 mov [esp+0x6C], eax
    c.eax = R32(c.ebx + 0x4u);  // 002D85FD mov eax, [ebx+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 002D8600 mov [esp+0x40], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 002D8604 mov ecx, [ebx+0x08]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002D8607 movss [esp+0x10], xmm2
    W32(c.esp + 0x44u, c.eax);  // 002D860D mov [esp+0x44], eax
    c.eax = R32(c.ebx + 0xCu);  // 002D8611 mov eax, [ebx+0x0C]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002D8614 movss [esp+0x14], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D861A movaps xmm1, [esp+0x60]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002D861F movss [esp+0x18], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D8625 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x48u, c.ecx);  // 002D862A mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002D862E mov ecx, [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D8632 movaps xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D8635 addps xmm2, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 002D8638 mov [esp+0x4C], eax
    c.eax = R32(c.esp + 0x38u);  // 002D863C mov eax, [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D8640 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D8645 minps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D8648 movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D864B movaps [esp+0x10], xmm2
    W32(c.esp + 0x20u, c.xmm[5].u[0]);  // 002D8650 movss [esp+0x20], xmm5
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 002D8656 movss [esp+0x24], xmm4
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002D865C movss [esp+0x28], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002D8662 movaps xmm2, [esp+0x20]
    c.ecx = c.esp + 0x20u;  // 002D8667 lea ecx, [esp+0x20]
    c.eax = c.esp + 0x10u;  // 002D866B lea eax, [esp+0x10]
    Push(c, c.ecx);  // 002D866F push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002D8670 addps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002D8673 maxps xmm2, xmm0
    c.esi = c.edx;  // 002D8676 mov esi, edx
    Push(c, c.eax);  // 002D8678 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002D8679 movaps [esp+0x28], xmm2
    CallAt(c, 0x002BA9D0, 0x002D8683);  // 002D867E call 0x002BA9D0
    c.esp = c.esp + 0x8u;  // 002D8683 add esp, 0x08
    c.esi = Pop(c);  // 002D8686 pop esi
    c.ebx = Pop(c);  // 002D8687 pop ebx
    c.esp = c.ebp;  // 002D8688 mov esp, ebp
    c.ebp = Pop(c);  // 002D868A pop ebp
    return Ret(c);  // 002D868B ret
loc_002D868C:
    c.ecx = R32(c.esp + 0x38u);  // 002D868C mov ecx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 002D8690 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 002D8694 push ecx
    c.esi = c.edx;  // 002D8695 mov esi, edx
    Push(c, c.eax);  // 002D8697 push eax
    CallAt(c, 0x002BA9D0, 0x002D869D);  // 002D8698 call 0x002BA9D0
    c.esp = c.esp + 0x8u;  // 002D869D add esp, 0x08
loc_002D86A0:
    c.esi = Pop(c);  // 002D86A0 pop esi
    c.ebx = Pop(c);  // 002D86A1 pop ebx
    c.esp = c.ebp;  // 002D86A2 mov esp, ebp
    c.ebp = Pop(c);  // 002D86A4 pop ebp
    return Ret(c);  // 002D86A5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002D7FE0) { decomp::SV_LinkEntity(ctx); }
