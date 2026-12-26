// collision / phys, agent 3 round 18: small functions (0x229600, 0x231820).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r18(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r18(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r18(c, 0));
    x87_pop(c);
}

// Phys_UpdateBodyTransforms (00229600): (esi, ebx) a body's parts' transforms updated
void Phys_UpdateBodyTransforms(X86Context& c) {
    uint32_t ua = 0, ub = 0;
loc_00229600:
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x130u)));  // 00229600 mov cl, byte ptr [esi+eax*1+0x130]
    if ((c.ecx & 0xFF) != 0) {  // 00229609 jz 0x002298E9
        c.edx = c.ebx - 0x90u;  // 0022960F lea edx, [ebx-0x90]
        c.eax = R32(c.edx);  // 00229615 mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 00229617 mov ecx, [edx+0x04]
        W32(c.esp + 0x60u, c.eax);  // 0022961A mov [esp+0x60], eax
        c.eax = R32(c.edx + 0x8u);  // 0022961E mov eax, [edx+0x08]
        W32(c.esp + 0x64u, c.ecx);  // 00229621 mov [esp+0x64], ecx
        c.ecx = R32(c.edx + 0xCu);  // 00229625 mov ecx, [edx+0x0C]
        W32(c.esp + 0x68u, c.eax);  // 00229628 mov [esp+0x68], eax
        c.eax = R32(c.esi + 0x34u);  // 0022962C mov eax, [esi+0x34]
        W32(c.esp + 0x6Cu, c.ecx);  // 0022962F mov [esp+0x6C], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229633 movaps xmm0, [esp+0x60]
        c.edx = c.eax;  // 00229638 mov edx, eax
        c.ecx = R32(c.edx);  // 0022963A mov ecx, [edx]
        W32(c.esp + 0x40u, c.ecx);  // 0022963C mov [esp+0x40], ecx
        c.ecx = R32(c.edx + 0x4u);  // 00229640 mov ecx, [edx+0x04]
        W32(c.esp + 0x44u, c.ecx);  // 00229643 mov [esp+0x44], ecx
        c.ecx = R32(c.edx + 0x8u);  // 00229647 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0022964A mov edx, [edx+0x0C]
        W32(c.esp + 0x48u, c.ecx);  // 0022964D mov [esp+0x48], ecx
        c.ecx = c.eax + 0x10u;  // 00229651 lea ecx, [eax+0x10]
        W32(c.esp + 0x4Cu, c.edx);  // 00229654 mov [esp+0x4C], edx
        c.edx = R32(c.ecx);  // 00229658 mov edx, [ecx]
        W32(c.esp + 0x20u, c.edx);  // 0022965A mov [esp+0x20], edx
        c.edx = R32(c.ecx + 0x4u);  // 0022965E mov edx, [ecx+0x04]
        W32(c.esp + 0x24u, c.edx);  // 00229661 mov [esp+0x24], edx
        c.edx = R32(c.ecx + 0x8u);  // 00229665 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 00229668 mov ecx, [ecx+0x0C]
        c.eax = c.eax + 0x20u;  // 0022966B add eax, 0x20
        W32(c.esp + 0x28u, c.edx);  // 0022966E mov [esp+0x28], edx
        c.edx = R32(c.eax);  // 00229672 mov edx, [eax]
        c.xmm[1] = c.xmm[0];  // 00229674 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00229677 shufps xmm1, xmm0, 0x00
        c.xmm[2] = c.xmm[1];  // 0022967B movaps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022967E movaps xmm1, [esp+0x40]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00229683 mulps xmm1, xmm2
        W32(c.esp + 0x2Cu, c.ecx);  // 00229686 mov [esp+0x2C], ecx
        c.ecx = R32(c.eax + 0x4u);  // 0022968A mov ecx, [eax+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022968D movaps xmm3, [esp+0x20]
        W32(c.esp + 0x30u, c.edx);  // 00229692 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 00229696 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 00229699 mov eax, [eax+0x0C]
        c.xmm[2] = c.xmm[0];  // 0022969C movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022969F shufps xmm2, xmm0, 0x55
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002296A3 mulps xmm3, xmm2
        c.xmm[2] = c.xmm[0];  // 002296A6 movaps xmm2, xmm0
        W32(c.esp + 0x34u, c.ecx);  // 002296A9 mov [esp+0x34], ecx
        c.ecx = R32(c.ebp + 0x10u);  // 002296AD mov ecx, [ebp+0x10]
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002296B0 shufps xmm2, xmm0, 0xAA
        W32(c.esp + 0x38u, c.edx);  // 002296B4 mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 002296B8 mov [esp+0x3C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002296BC movaps xmm0, [esp+0x30]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002296C1 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002296C4 mulps xmm0, xmm2
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002296C7 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002296CA movaps [esp+0x70], xmm1
        CallAt(c, 0x0002ADE0, 0x002296D4);  // 002296CF call 0x0002ADE0
        c.ecx = R32(0x82E110u);  // 002296D4 mov ecx, [0x0082E110]
        c.edx = R32(0x82E114u);  // 002296DA mov edx, [0x0082E114]
        { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002296E0 movaps xmm0, [ebx]
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002296E3 movaps xmm1, [0x0082E0B0]
        W32(c.esp + 0xB0u, c.ecx);  // 002296EA mov [esp+0xB0], ecx
        c.ecx = R32(0x82E11Cu);  // 002296F1 mov ecx, [0x0082E11C]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 002296F7 xorps xmm1, xmm0
        LoadSS(c, 0, R32(c.esi + 0x120u));  // 002296FA movss xmm0, dword ptr [esi+0x120]
        W32(c.esp + 0xBCu, c.ecx);  // 00229702 mov [esp+0xBC], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00229709 mov ecx, [esp+0x14]
        c.edi = c.eax;  // 0022970D mov edi, eax
        c.eax = R32(0x82E118u);  // 0022970F mov eax, [0x0082E118]
        W32(c.esp + 0xB4u, c.edx);  // 00229714 mov [esp+0xB4], edx
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022971B movaps [esp+0xE0], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00229723 movaps xmm1, [esp+0x70]
        c.edx = c.esp + 0xB0u;  // 00229728 lea edx, [esp+0xB0]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022972F shufps xmm0, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00229733 mulps xmm0, [esp+0xA0]
        Push(c, c.edx);  // 0022973B push edx
        c.ecx = c.ecx + 0xFFFFFFE0u;  // 0022973C add ecx, 0xFFFFFFE0
        W32(c.esp + 0xBCu, c.eax);  // 0022973F mov [esp+0xBC], eax
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00229746 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x104u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229749 movaps [esp+0x104], xmm1
        c.eax = c.ebx - 0x40u;  // 00229751 lea eax, [ebx-0x40]
        Push(c, c.ecx);  // 00229754 push ecx
        c.edx = c.esp + 0xE8u;  // 00229755 lea edx, [esp+0xE8]
        Push(c, c.edx);  // 0022975C push edx
        c.edx = R32(c.esi + 0x34u);  // 0022975D mov edx, [esi+0x34]
        Push(c, c.eax);  // 00229760 push eax
        c.eax = R32(c.esp + 0x68u);  // 00229761 mov eax, [esp+0x68]
        Push(c, c.eax);  // 00229765 push eax
        c.ecx = c.esp + 0x114u;  // 00229766 lea ecx, [esp+0x114]
        Push(c, c.ecx);  // 0022976D push ecx
        Push(c, c.edx);  // 0022976E push edx
        c.ecx = c.edi;  // 0022976F mov ecx, edi
        CallAt(c, 0x000BDDD0, 0x00229776);  // 00229771 call 0x000BDDD0
        LoadSS(c, 0, R32(0x83EB74u));  // 00229776 movss xmm0, dword ptr [0x0083EB74]
        LoadSS(c, 1, R32(c.ebp + 0x14u));  // 0022977E movss xmm1, dword ptr [ebp+0x14]
        W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 00229783 movss [edi+0x60], xmm0
        c.xmm[0] = X86Xmm{};  // 00229788 xorps xmm0, xmm0
        W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 0022978B movss [edi+0x64], xmm0
        LoadSS(c, 0, R32(c.esi + 0x128u));  // 00229790 movss xmm0, dword ptr [esi+0x128]
        LoadSS(c, 2, R32(c.esi + 0x12Cu));  // 00229798 movss xmm2, dword ptr [esi+0x12C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002297A0 mulss xmm0, xmm1
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 002297A4 movss [esp+0x9C], xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002297AD mulss xmm0, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002297B1 mulss xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 002297B5 addss xmm2, xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002297B9 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002297C1 divss xmm0, xmm2
        c.ecx = c.edi;  // 002297C5 mov ecx, edi
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002297C7 movss [esp+0x5C], xmm0
        CallAt(c, 0x000BC510, 0x002297D2);  // 002297CD call 0x000BC510
        x87_push(c, double(F(c.esp + 0x9Cu)));  // 002297D2 fld [esp+0x9C]
        { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, (d * s)); }  // 002297D9 fmul [esp+0x5C]
        c.xmm[0] = X86Xmm{};  // 002297DD xorps xmm0, xmm0
        c.ecx = R32(c.ebp + 0x10u);  // 002297E0 mov ecx, [ebp+0x10]
        W32(c.edi + 0x7Cu, c.xmm[0].u[0]);  // 002297E3 movss [edi+0x7C], xmm0
        { uint32_t ea = (uint32_t)(c.ebp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, (d * s)); }  // 002297E8 fmul [ebp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002297EB movss xmm0, dword ptr [esp+0x5C]
        W32(c.edi + 0x80u, c.xmm[0].u[0]);  // 002297F1 movss [edi+0x80], xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x84u);  // 002297F9 addss xmm0, [edi+0x84]
        { double s = ST_a3_r18(c, 0); double d = ST_a3_r18(c, 1); ST_a3_r18(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }  // 00229801 fmulp st1, st0
        W32(c.edi + 0x84u, c.xmm[0].u[0]);  // 00229803 movss [edi+0x84], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, (d * s)); }  // 0022980B fmul [esp+0x18]
        FstpF_a3_r18(c, c.edi + 0x78u);  // 0022980F fstp [edi+0x78]
        CallAt(c, 0x0002ADE0, 0x00229817);  // 00229812 call 0x0002ADE0
        c.ecx = R32(0x82E114u);  // 00229817 mov ecx, [0x0082E114]
        c.edx = R32(0x82E118u);  // 0022981D mov edx, [0x0082E118]
        { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00229823 movaps xmm0, [ebx]
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00229826 movaps xmm1, [0x0082E0B0]
        c.edi = c.eax;  // 0022982D mov edi, eax
        c.eax = R32(0x82E110u);  // 0022982F mov eax, [0x0082E110]
        W32(c.esp + 0x80u, c.eax);  // 00229834 mov [esp+0x80], eax
        c.eax = R32(0x82E11Cu);  // 0022983B mov eax, [0x0082E11C]
        W32(c.esp + 0x84u, c.ecx);  // 00229840 mov [esp+0x84], ecx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00229847 xorps xmm1, xmm0
        LoadSS(c, 0, R32(c.esi + 0x120u));  // 0022984A movss xmm0, dword ptr [esi+0x120]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x124u);  // 00229852 subss xmm0, [esi+0x124]
        W32(c.esp + 0x88u, c.edx);  // 0022985A mov [esp+0x88], edx
        c.edx = R32(c.esp + 0x14u);  // 00229861 mov edx, [esp+0x14]
        c.ecx = c.esp + 0x80u;  // 00229865 lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 0022986C push ecx
        c.ecx = R32(c.esp + 0x5Cu);  // 0022986D mov ecx, [esp+0x5C]
        Push(c, c.edx);  // 00229871 push edx
        W32(c.esp + 0x94u, c.eax);  // 00229872 mov [esp+0x94], eax
        c.eax = c.esp + 0xF8u;  // 00229879 lea eax, [esp+0xF8]
        Push(c, c.eax);  // 00229880 push eax
        c.eax = c.ebx - 0x40u;  // 00229881 lea eax, [ebx-0x40]
        Push(c, c.eax);  // 00229884 push eax
        c.eax = R32(c.esi + 0x34u);  // 00229885 mov eax, [esi+0x34]
        Push(c, c.ecx);  // 00229888 push ecx
        c.edx = c.esp + 0x124u;  // 00229889 lea edx, [esp+0x124]
        { uint32_t ea = (uint32_t)(c.esp + 0x104u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00229890 movaps [esp+0x104], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x84u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00229898 movaps xmm1, [esp+0x84]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002298A0 shufps xmm0, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xB4u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002298A4 mulps xmm0, [esp+0xB4]
        Push(c, c.edx);  // 002298AC push edx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002298AD addps xmm1, xmm0
        Push(c, c.eax);  // 002298B0 push eax
        c.ecx = c.edi;  // 002298B1 mov ecx, edi
        { uint32_t ea = (uint32_t)(c.esp + 0x12Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002298B3 movaps [esp+0x12C], xmm1
        CallAt(c, 0x000BDDD0, 0x002298C0);  // 002298BB call 0x000BDDD0
        LoadSS(c, 0, R32(0x83EB74u));  // 002298C0 movss xmm0, dword ptr [0x0083EB74]
        W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 002298C8 movss [edi+0x60], xmm0
        c.ecx = R32(c.ebp + 0x14u);  // 002298CD mov ecx, [ebp+0x14]
        c.xmm[0] = X86Xmm{};  // 002298D0 xorps xmm0, xmm0
        Push(c, 0x40A00000u);  // 002298D3 push 0x40A00000
        Push(c, c.ecx);  // 002298D8 push ecx
        c.ecx = c.edi;  // 002298D9 mov ecx, edi
        W32(c.edi + 0x64u, c.xmm[0].u[0]);  // 002298DB movss [edi+0x64], xmm0
        CallAt(c, 0x0002AD30, 0x002298E5);  // 002298E0 call 0x0002AD30
        c.eax = R32(c.esp + 0x1Cu);  // 002298E5 mov eax, [esp+0x1C]
    }
    c.edi = R32(c.esp + 0x14u);  // 002298E9 mov edi, [esp+0x14]
    c.eax = c.eax + 1u;  // 002298ED inc eax
    c.edi = c.edi + 0x8u;  // 002298EE add edi, 0x08
    c.ebx = c.ebx + 0x10u;  // 002298F1 add ebx, 0x10
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x1Cu, c.eax);  // 002298F7 mov [esp+0x1C], eax
    W32(c.esp + 0x14u, c.edi);  // 002298FB mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00229600;  // 002298FF jl 0x00229600
    c.edi = Pop(c);  // 00229905 pop edi
    c.esi = Pop(c);  // 00229906 pop esi
    c.ebx = Pop(c);  // 00229907 pop ebx
    c.esp = c.ebp;  // 00229908 mov esp, ebp
    c.ebp = Pop(c);  // 0022990A pop ebp
    return Ret(c, 0x10);  // 0022990B ret 0x10
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00229600) { decomp::Phys_UpdateBodyTransforms(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Phys_ForEachBodyPart (00231820): (ebx the body; the argument; ret 4) 0x22DD40 run on one or every part
static void Phys_ForEachBodyPart(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_00231834;  // 00231822 jl 0x00231834
    if (int32_t(c.eax) > int32_t(0xAu)) goto loc_00231834;  // 00231827 jnle 0x00231834
    c.edx = R32(c.ebx + 0x58u);  // 00231829 mov edx, [ebx+0x58]
    c.ecx = R32(c.edx + c.eax * 4);  // 0023182C mov ecx, [edx+eax*4]
    return Jump(c, 0x0022DD40);  // 0023182F jmp 0x0022DD40
loc_00231834:
    Push(c, c.esi);  // 00231834 push esi
    Push(c, c.edi);  // 00231835 push edi
    c.edi = R32(c.esp + 0xCu);  // 00231836 mov edi, [esp+0x0C]
    c.esi = 0u;  // 0023183A xor esi, esi
    c.esp = c.esp;  // 0023183C lea esp, [esp]
loc_00231840:
    c.eax = R32(c.ebx + 0x58u);  // 00231840 mov eax, [ebx+0x58]
    c.ecx = R32(c.eax + c.esi * 1);  // 00231843 mov ecx, [eax+esi*1]
    Push(c, c.edi);  // 00231846 push edi
    CallAt(c, 0x0022DD40, 0x0023184C);  // 00231847 call 0x0022DD40
    c.esi = c.esi + 0x4u;  // 0023184C add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_00231840;  // 00231852 jl 0x00231840
    c.edi = Pop(c);  // 00231854 pop edi
    c.esi = Pop(c);  // 00231855 pop esi
    return Ret(c, 0x4);  // 00231856 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00231820) { decomp::exact::Phys_ForEachBodyPart(ctx); }
