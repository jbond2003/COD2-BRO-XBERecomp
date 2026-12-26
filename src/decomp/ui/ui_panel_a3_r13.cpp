// ui / ui_panel, agent 3 round 13: a UI model's rotation matrix from its angles (0x32F9F0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n13.h) and autotest.py.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cmath>

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r13(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r13(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r13(c, 0));
    x87_pop(c);
}

// UI_AnglesToMatrix44 (0032F9F0): the angles at eax (radians, x87 fsin and fcos of each) turned into a 4x4 rotation
// matrix with a zero translation row, stored (unaligned) at edx
void UI_AnglesToMatrix44(X86Context& c) {
    Push(c, c.ebp);  // 0032F9F0 push ebp
    c.ebp = c.esp;  // 0032F9F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032F9F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA8u;  // 0032F9F6 sub esp, 0xA8
    x87_push(c, double(F(c.eax)));  // 0032F9FC fld [eax]
    Push(c, c.esi);  // 0032F9FE push esi
    { ST_a3_r13(c, 0) = std::sin(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032F9FF fsin
    Push(c, c.edi);  // 0032FA01 push edi
    c.ecx = 0x9u;  // 0032FA02 mov ecx, 0x09
    c.esi = c.esp + 0x48u;  // 0032FA07 lea esi, [esp+0x48]
    c.edi = c.esp + 0x8Cu;  // 0032FA0B lea edi, [esp+0x8C]
    FstpF_a3_r13(c, c.esp + 0x18u);  // 0032FA12 fstp [esp+0x18]
    x87_push(c, double(F(c.eax)));  // 0032FA16 fld [eax]
    LoadSS(c, 6, R32(c.esp + 0x18u));  // 0032FA18 movss xmm6, dword ptr [esp+0x18]
    { ST_a3_r13(c, 0) = std::cos(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032FA1E fcos
    FstpF_a3_r13(c, c.esp + 0xCu);  // 0032FA20 fstp [esp+0x0C]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0032FA24 fld [eax+0x04]
    { ST_a3_r13(c, 0) = std::sin(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032FA27 fsin
    FstpF_a3_r13(c, c.esp + 0x20u);  // 0032FA29 fstp [esp+0x20]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0032FA2D fld [eax+0x04]
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0032FA30 movss xmm3, dword ptr [esp+0x20]
    { ST_a3_r13(c, 0) = std::cos(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032FA36 fcos
    FstpF_a3_r13(c, c.esp + 0x1Cu);  // 0032FA38 fstp [esp+0x1C]
    x87_push(c, double(F(c.eax + 0x8u)));  // 0032FA3C fld [eax+0x08]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 0032FA3F movss xmm5, dword ptr [esp+0x1C]
    { ST_a3_r13(c, 0) = std::sin(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032FA45 fsin
    FstpF_a3_r13(c, c.esp + 0x10u);  // 0032FA47 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x8u)));  // 0032FA4B fld [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0032FA4E movss xmm1, dword ptr [esp+0x10]
    { ST_a3_r13(c, 0) = std::cos(ST_a3_r13(c, 0)); c.fsw &= ~0x400; }  // 0032FA54 fcos
    c.xmm[4] = c.xmm[1];  // 0032FA56 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0032FA59 mulss xmm4, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0032FA5D mulss xmm1, xmm5
    c.xmm[7] = c.xmm[4];  // 0032FA61 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 0032FA64 mulss xmm7, xmm6
    FstpF_a3_r13(c, c.esp + 0x14u);  // 0032FA68 fstp [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0032FA6C movss xmm2, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0032FA72 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032FA76 fmul [esp+0x0C]
    c.xmm[0] = c.xmm[2];  // 0032FA7A movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0032FA7D mulss xmm0, xmm5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0032FA81 addss xmm7, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0032FA85 mulss xmm2, xmm3
    FstpF_a3_r13(c, c.esp + 0x4Cu);  // 0032FA89 fstp [esp+0x4C]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0032FA8D fld [esp+0x14]
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 0032FA91 movss [esp+0x48], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032FA97 fmul [esp+0x0C]
    c.xmm[7] = c.xmm[1];  // 0032FA9B movaps xmm7, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0032FA9E mulss xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0032FAA2 subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0032FAA6 mulss xmm0, xmm6
    FstpF_a3_r13(c, c.esp + 0x5Cu);  // 0032FAAA fstp [esp+0x5C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0032FAAE mulss xmm2, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0032FAB2 addss xmm0, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 0032FAB6 subss xmm2, xmm7
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0032FABA movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0032FAC0 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0032FAC6 movss [esp+0x50], xmm1
    c.xmm[1] = X86Xmm{};  // 0032FACC xorps xmm1, xmm1
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0032FACF movss [esp+0x58], xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0032FAD5 mulss xmm3, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0032FAD9 mulss xmm5, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0032FADD movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[1];  // 0032FAE5 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032FAE8 subss xmm2, xmm6
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0032FAEC movss [esp+0x54], xmm1
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0032FAF2 movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[3].u[0]);  // 0032FAF8 movss [esp+0x68], xmm3
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0032FAFE movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[5].u[0]);  // 0032FB04 movss [esp+0x70], xmm5
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0032FB0A movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0032FB10 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0032FB16 movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0032FB1C movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0032FB25 movss [esp+0x84], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 0032FB2E rep movsd
    c.eax = R32(c.esp + 0x8Cu);  // 0032FB30 mov eax, [esp+0x8C]
    c.ecx = R32(c.esp + 0x90u);  // 0032FB37 mov ecx, [esp+0x90]
    W32(c.esp + 0x3Cu, c.eax);  // 0032FB3E mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x94u);  // 0032FB42 mov eax, [esp+0x94]
    W32(c.esp + 0x40u, c.ecx);  // 0032FB49 mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x98u);  // 0032FB4D mov ecx, [esp+0x98]
    W32(c.esp + 0x44u, c.eax);  // 0032FB54 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x9Cu);  // 0032FB58 mov eax, [esp+0x9C]
    W32(c.esp + 0x24u, c.ecx);  // 0032FB5F mov [esp+0x24], ecx
    c.ecx = R32(c.esp + 0xA0u);  // 0032FB63 mov ecx, [esp+0xA0]
    W32(c.esp + 0x28u, c.eax);  // 0032FB6A mov [esp+0x28], eax
    c.eax = R32(c.esp + 0xA4u);  // 0032FB6E mov eax, [esp+0xA4]
    W32(c.esp + 0x2Cu, c.ecx);  // 0032FB75 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0xA8u);  // 0032FB79 mov ecx, [esp+0xA8]
    W32(c.esp + 0x30u, c.eax);  // 0032FB80 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0xACu);  // 0032FB84 mov eax, [esp+0xAC]
    W32(c.esp + 0x34u, c.ecx);  // 0032FB8B mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.eax);  // 0032FB8F mov [esp+0x38], eax
    c.ecx = c.esp + 0x3Cu;  // 0032FB93 lea ecx, [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032FB97 movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032FB9A movups [edx], xmm0
    c.eax = c.esp + 0x24u;  // 0032FB9D lea eax, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032FBA1 movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.edx + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032FBA4 movups [edx+0x10], xmm0
    c.ecx = c.esp + 0x30u;  // 0032FBA8 lea ecx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032FBAC movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.edx + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032FBAF movups [edx+0x20], xmm0
    c.eax = c.esp + 0x6Cu;  // 0032FBB3 lea eax, [esp+0x6C]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032FBB7 movups xmm0, [eax]
    c.edi = Pop(c);  // 0032FBBA pop edi
    { uint32_t ea = (uint32_t)(c.edx + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032FBBB movups [edx+0x30], xmm0
    c.esi = Pop(c);  // 0032FBBF pop esi
    c.esp = c.ebp;  // 0032FBC0 mov esp, ebp
    c.ebp = Pop(c);  // 0032FBC2 pop ebp
    return Ret(c);  // 0032FBC3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032F9F0) { decomp::UI_AnglesToMatrix44(ctx); }
