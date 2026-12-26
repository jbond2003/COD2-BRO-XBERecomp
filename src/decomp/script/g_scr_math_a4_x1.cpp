// script/g_scr_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// PushX87 (002F62C0)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 002F62C0 fld [esp+0x04]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002F62C4 fsqrt
    return Ret(c);  // 002F62C6 ret
}

// PushX87_00013E70 (00013E70)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00013E70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00013E70 mov eax, [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00013E74 fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00013E77 fld [eax+0x04]
    x87_push(c, double(F(c.eax)));  // 00013E7A fld [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 00013E7C fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013E7E fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00013E80 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013E82 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013E84 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 00013E86 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013E88 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013E8A faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00013E8C fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00013E8E fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00013E90 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00013E92 fstp st0
    return Ret(c);  // 00013E94 ret
}

// PushX87_00013EA0 (00013EA0)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00013EA0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00013EA0 mov eax, [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00013EA4 fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00013EA7 fld [eax+0x04]
    x87_push(c, double(F(c.eax)));  // 00013EAA fld [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 00013EAC fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013EAE fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00013EB0 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013EB2 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013EB4 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 00013EB6 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00013EB8 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013EBA faddp st1, st0
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00013EBC fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00013EBE fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00013EC0 fstp st0
    return Ret(c);  // 00013EC2 ret
}

// PushX87_00013ED0 (00013ED0)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00013ED0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00013ED0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00013ED4 mov ecx, [esp+0x08]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00013ED8 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013EDB fmul [ecx+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00013EDE fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013EE1 fmul [ecx+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013EE4 faddp st1, st0
    x87_push(c, double(F(c.eax)));  // 00013EE6 fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013EE8 fmul [ecx]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013EEA faddp st1, st0
    return Ret(c);  // 00013EEC ret
}

// PushX87_00013EF0 (00013EF0)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00013EF0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00013EF0 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 00013EF3 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00013EF7 mov ecx, [esp+0x10]
    x87_push(c, double(F(c.eax)));  // 00013EFB fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013EFD fsub [ecx]
    FstpF(c, c.esp);  // 00013EFF fstp [esp]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00013F02 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F05 fsub [ecx+0x04]
    FstpF(c, c.esp + 0x4u);  // 00013F08 fstp [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00013F0C fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F0F fsub [ecx+0x08]
    FstpF(c, c.esp + 0x8u);  // 00013F12 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00013F16 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F1A fmul [esp+0x08]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00013F1E fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F22 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013F26 faddp st1, st0
    x87_push(c, double(F(c.esp)));  // 00013F28 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F2B fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013F2E faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x00013F35);  // 00013F30 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 00013F35 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00013F39 fld [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00013F3D add esp, 0x0C
    return Ret(c);  // 00013F40 ret
}

// PushX87_00013F50 (00013F50)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00013F50(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00013F50 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 00013F53 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00013F57 mov ecx, [esp+0x10]
    x87_push(c, double(F(c.eax)));  // 00013F5B fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F5D fsub [ecx]
    FstpF(c, c.esp);  // 00013F5F fstp [esp]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00013F62 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F65 fsub [ecx+0x04]
    FstpF(c, c.esp + 0x4u);  // 00013F68 fstp [esp+0x04]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00013F6C fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F6F fsub [ecx+0x08]
    FstpF(c, c.esp + 0x8u);  // 00013F72 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00013F76 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F7A fmul [esp+0x08]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00013F7E fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F82 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013F86 faddp st1, st0
    x87_push(c, double(F(c.esp)));  // 00013F88 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013F8B fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013F8E faddp st1, st0
    c.esp = c.esp + 0xCu;  // 00013F90 add esp, 0x0C
    return Ret(c);  // 00013F93 ret
}

// Scr_VectorNormalize (00014030)
// out = v / |v|: v copied to out first, its length on the x87 rounded to a float (kept in v's argument slot, slot),
// then each part times 1 / length in SSE
void Scr_VectorNormalize(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00014030 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00014034 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 00014038 push esi
    c.esi = R32(c.ecx);  // 00014039 mov esi, [ecx]
    c.edx = c.eax;  // 0001403B mov edx, eax
    W32(c.edx, c.esi);  // 0001403D mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0001403F mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00014042 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00014045 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00014048 mov [edx+0x08], ecx
    x87_push(c, double(F(c.eax + 0x8u)));  // 0001404B fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0001404E fld [eax+0x04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00014051 movss xmm0, dword ptr [0x0083EB20]
    x87_push(c, double(F(c.eax)));  // 00014059 fld [eax]
    LoadSS(c, 1, R32(c.eax));  // 0001405B movss xmm1, dword ptr [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 0001405F fld st0
    c.esi = Pop(c);  // 00014061 pop esi
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00014062 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00014064 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00014066 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00014068 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0001406A fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0001406C fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0001406E faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00014070 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00014072 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00014074 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00014076 fstp st0
    FstpF(c, c.esp + 0x8u);  // 00014078 fstp [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 0001407C divss xmm0, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00014082 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00014086 movss [eax], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0001408A movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0001408F mulss xmm1, xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 00014093 movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00014098 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0001409D mulss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 000140A1 movss [eax+0x08], xmm1
    return Ret(c);  // 000140A6 ret
}

// Scr_VectorToAngles (000140B0)
// the angles of the direction v
void Scr_VectorToAngles(X86Context& c) {
    Push(c, c.esi);  // 000140B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 000140B1 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 000140B5 push edi
    c.edi = R32(c.esp + 0xCu);  // 000140B6 mov edi, [esp+0x0C]
    CallAt(c, 0x002A0850, 0x000140BF);  // 000140BA call 0x002A0850
    c.edi = Pop(c);  // 000140BF pop edi
    c.esi = Pop(c);  // 000140C0 pop esi
    return Ret(c);  // 000140C1 ret
}

// SetXmm0 (000140D0)
// a float result the game stores and reloads: on the x87 stack, and in xmm0 where the game leaves it there
void SetXmm0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000140D0 sub esp, 0x0C
    Push(c, c.esi);  // 000140D3 push esi
    c.esi = R32(c.esp + 0x18u);  // 000140D4 mov esi, [esp+0x18]
    LoadSS(c, 0, R32(c.esi));  // 000140D8 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 000140DC mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 000140E4 push ecx
    c.ecx = c.esp + 0x10u;  // 000140E5 lea ecx, [esp+0x10]
    c.eax = c.esp + 0x8u;  // 000140E9 lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 000140ED movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x000140F7);  // 000140F2 call 0x000110F0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 000140F7 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 000140FC mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x1Cu;  // 00014104 lea ecx, [esp+0x1C]
    c.eax = c.esp + 0xCu;  // 00014108 lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 0001410C movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014116);  // 00014111 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00014116 movss xmm0, dword ptr [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0001411C mov eax, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 00014120 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00014123 mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00014129 mulss xmm0, [esp+0x10]
    W32(c.eax, c.xmm[1].u[0]);  // 0001412F movss [eax], xmm1
    c.xmm[1] = X86Xmm{};  // 00014133 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 00014136 subss xmm1, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 0001413C add esp, 0x04
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0001413F movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00014144 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 00014149 pop esi
    c.esp = c.esp + 0xCu;  // 0001414A add esp, 0x0C
    return Ret(c);  // 0001414D ret
}

// SetXmm0_00014150 (00014150)
// a float result the game stores and reloads: on the x87 stack, and in xmm0 where the game leaves it there
void SetXmm0_00014150(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00014150 sub esp, 0x0C
    Push(c, c.esi);  // 00014153 push esi
    c.esi = R32(c.esp + 0x18u);  // 00014154 mov esi, [esp+0x18]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00014158 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0001415D mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 00014165 push ecx
    c.ecx = c.esp + 0xCu;  // 00014166 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x8u;  // 0001416A lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 0001416E movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014178);  // 00014173 call 0x000110F0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00014178 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0001417D mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x1Cu;  // 00014185 lea ecx, [esp+0x1C]
    c.eax = c.esp + 0x10u;  // 00014189 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0001418D movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014197);  // 00014192 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00014197 movss xmm0, dword ptr [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0001419D mov eax, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 000141A1 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 000141A4 mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 000141AA mulss xmm0, [esp+0x0C]
    W32(c.eax, c.xmm[1].u[0]);  // 000141B0 movss [eax], xmm1
    c.xmm[1] = X86Xmm{};  // 000141B4 xorps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 000141B7 movaps xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10u);  // 000141BA subss xmm1, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 000141C0 add esp, 0x04
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000141C3 subss xmm2, xmm0
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 000141C7 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 000141CC movss [eax+0x08], xmm1
    c.esi = Pop(c);  // 000141D1 pop esi
    c.esp = c.esp + 0xCu;  // 000141D2 add esp, 0x0C
    return Ret(c);  // 000141D5 ret
}

// SetXmm0_000141E0 (000141E0)
// a float result the game stores and reloads: on the x87 stack, and in xmm0 where the game leaves it there
void SetXmm0_000141E0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000141E0 sub esp, 0x0C
    Push(c, c.esi);  // 000141E3 push esi
    c.esi = R32(c.esp + 0x18u);  // 000141E4 mov esi, [esp+0x18]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 000141E8 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 000141ED mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 000141F5 push ecx
    c.ecx = c.esp + 0x8u;  // 000141F6 lea ecx, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 000141FA lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 000141FE movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014208);  // 00014203 call 0x000110F0
    LoadSS(c, 0, R32(c.esi));  // 00014208 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0001420C mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x1Cu;  // 00014214 lea ecx, [esp+0x1C]
    c.eax = c.esp + 0x10u;  // 00014218 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0001421C movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014226);  // 00014221 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00014226 movss xmm0, dword ptr [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 0001422C mov eax, [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 00014230 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00014233 mulss xmm0, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 00014239 mulss xmm1, [esp+0x08]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0001423F movss [eax+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 00014244 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00014247 subss xmm0, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0001424D add esp, 0x04
    W32(c.eax, c.xmm[1].u[0]);  // 00014250 movss [eax], xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00014254 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 00014259 pop esi
    c.esp = c.esp + 0xCu;  // 0001425A add esp, 0x0C
    return Ret(c);  // 0001425D ret
}

// Scr_RandomInt (000142F0)
// a random int from 0 to n - 1: (r * n) >> 15
void Scr_RandomInt(X86Context& c) {
    c.eax = R32(0x8D5A70u);  // 000142F0 mov eax, [0x008D5A70]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 000142F5 imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 000142FB add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00014300 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00014305 shr eax, 0x11
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x4u)));  // 00014308 imul eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) >> 15u);  // 0001430D sar eax, 0x0F
    return Ret(c);  // 00014310 ret
}

// PushX87_00014320 (00014320)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00014320(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00014320 push ecx
    c.eax = R32(0x8D5A70u);  // 00014321 mov eax, [0x008D5A70]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00014326 imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 0001432C add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00014331 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00014336 shr eax, 0x11
    ua = c.eax;
    W32(c.esp, c.eax);  // 0001433B mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0001433E fild [esp]
    if (int32_t(ua) < 0) {  // 00014341 jnl 0x00014349
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014343 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp);  // 00014349 fstp [esp]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0001434C fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EAFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014350 fsub [0x0083EAFC]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014356 fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EBC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014359 fdiv [0x0083EBC8]
    { uint32_t ea = (uint32_t)(0x83EAFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0001435F fadd [0x0083EAFC]
    FstpF(c, c.esp);  // 00014365 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00014368 fld [esp]
    c.ecx = Pop(c);  // 0001436B pop ecx
    return Ret(c);  // 0001436C ret
}

// Scr_RandomIntRange (00014370)
// a random int from the smaller of a and b up to the larger (not reaching it)
void Scr_RandomIntRange(X86Context& c) {
    c.eax = R32(0x8D5A70u);  // 00014370 mov eax, [0x008D5A70]
    c.ecx = R32(c.esp + 0x8u);  // 00014375 mov ecx, [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00014379 imul eax, eax, 0x343FD
    c.edx = R32(c.esp + 0x4u);  // 0001437F mov edx, [esp+0x04]
    c.eax = c.eax + 0x269EC3u;  // 00014383 add eax, 0x269EC3
    return Jump(c, 0x00014388);  // 00014383 runs on into 00014388
}

// PushX87_000143B0 (000143B0)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_000143B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 000143B0 push ecx
    c.eax = R32(0x8D5A70u);  // 000143B1 mov eax, [0x008D5A70]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000143B6 movss xmm0, dword ptr [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 000143BC imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 000143C2 add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 000143C7 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 000143CC shr eax, 0x11
    if (c.xmm[0].f[0] >= F(c.esp + 0xCu)) {  // 000143D4 jb 0x00014406
        ua = c.eax;
        W32(c.esp, c.eax);  // 000143D8 mov [esp], eax
        { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000143DB fild [esp]
        if (int32_t(ua) < 0) {  // 000143DE jnl 0x000143E6
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000143E0 fadd [0x0083EB2C]
        }
        FstpF(c, c.esp);  // 000143E6 fstp [esp]
        x87_push(c, double(F(c.esp + 0x8u)));  // 000143E9 fld [esp+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000143ED fsub [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000143F1 fmul [esp]
        { uint32_t ea = (uint32_t)(0x83EBC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000143F4 fdiv [0x0083EBC8]
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000143FA fadd [esp+0x0C]
        FstpF(c, c.esp);  // 000143FE fstp [esp]
        x87_push(c, double(F(c.esp)));  // 00014401 fld [esp]
        c.ecx = Pop(c);  // 00014404 pop ecx
        return Ret(c);  // 00014405 ret
    }
    ua = c.eax;
    W32(c.esp, c.eax);  // 00014408 mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0001440B fild [esp]
    if (int32_t(ua) < 0) {  // 0001440E jnl 0x00014416
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014410 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp);  // 00014416 fstp [esp]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00014419 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0001441D fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014421 fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EBC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00014424 fdiv [0x0083EBC8]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0001442A fadd [esp+0x08]
    FstpF(c, c.esp);  // 0001442E fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00014431 fld [esp]
    c.ecx = Pop(c);  // 00014434 pop ecx
    return Ret(c);  // 00014435 ret
}

// Scr_SinCosDegrees (00014440)
// sin and cos of degrees (degrees * pi * 1/180 in SSE, then SinCos); returns the radians the game leaves in ecx
void Scr_SinCosDegrees(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00014440 movss xmm0, dword ptr [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00014446 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECFCu));  // 0001444E mulss xmm0, [0x0083ECFC]
    c.eax = R32(c.esp + 0x8u);  // 00014456 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0001445A push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0001445B mov ecx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 0001445F movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00014469);  // 00014464 call 0x000110F0
    c.ecx = Pop(c);  // 00014469 pop ecx
    return Ret(c);  // 0001446A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F62C0) { decomp::exact::PushX87(ctx); }
DECOMP_FUNC(00013E70) { decomp::exact::PushX87_00013E70(ctx); }
DECOMP_FUNC(00013EA0) { decomp::exact::PushX87_00013EA0(ctx); }
DECOMP_FUNC(00013ED0) { decomp::exact::PushX87_00013ED0(ctx); }
DECOMP_FUNC(00013EF0) { decomp::exact::PushX87_00013EF0(ctx); }
DECOMP_FUNC(00013F50) { decomp::exact::PushX87_00013F50(ctx); }
DECOMP_FUNC(00014030) { decomp::exact::Scr_VectorNormalize(ctx); }
DECOMP_FUNC(000140B0) { decomp::exact::Scr_VectorToAngles(ctx); }
DECOMP_FUNC(000140D0) { decomp::exact::SetXmm0(ctx); }
DECOMP_FUNC(00014150) { decomp::exact::SetXmm0_00014150(ctx); }
DECOMP_FUNC(000141E0) { decomp::exact::SetXmm0_000141E0(ctx); }
DECOMP_FUNC(000142F0) { decomp::exact::Scr_RandomInt(ctx); }
DECOMP_FUNC(00014320) { decomp::exact::PushX87_00014320(ctx); }
DECOMP_FUNC(00014370) { decomp::exact::Scr_RandomIntRange(ctx); }
DECOMP_FUNC(000143B0) { decomp::exact::PushX87_000143B0(ctx); }
DECOMP_FUNC(00014440) { decomp::exact::Scr_SinCosDegrees(ctx); }
