// renderer / ngl, agent 1 round 94: the filter taps and the fog pass
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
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

// nglDrawFilterTaps (00071570): (the target, the source texture, the taps, their count and more on the stack) a texture drawn to a target as a sum of weighted, shifted copies, four textures a pass: the render states set, each tap's weight (a negative one subtracted) as a combiner colour (nglVec4ToColor) and its shift as texture coordinates of a full quad
void nglDrawFilterTaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x130u;  // 00071570 sub esp, 0x130
    c.eax = R32(0x90259Cu);  // 00071576 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x2F8u);  // 0007157B mov ecx, [eax+0x2F8]
    c.edx = R32(c.eax + 0x2FCu);  // 00071581 mov edx, [eax+0x2FC]
    c.eax = R32(c.esp + 0x138u);  // 00071587 mov eax, [esp+0x138]
    Push(c, c.ebx);  // 0007158E push ebx
    Push(c, c.ebp);  // 0007158F push ebp
    Push(c, c.esi);  // 00071590 push esi
    Push(c, 0x6u);  // 00071591 push 0x06
    c.ebp = 0u;  // 00071593 xor ebp, ebp
    Push(c, c.ebp);  // 00071595 push ebp
    Push(c, c.ebp);  // 00071596 push ebp
    Push(c, c.eax);  // 00071597 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 00071598 mov [esp+0x3C], ecx
    W32(c.esp + 0x38u, c.edx);  // 0007159C mov [esp+0x38], edx
    CallAt(c, 0x00078810, 0x000715A5);  // 000715A0 call 0x00078810
    c.ebx = R32(c.esp + 0x150u);  // 000715A5 mov ebx, [esp+0x150]
    c.edx = R32(c.ebx + 0x30u);  // 000715AC mov edx, [ebx+0x30]
    c.esp = c.esp + 0x10u;  // 000715AF add esp, 0x10
    c.ecx = c.esp + 0x120u;  // 000715B2 lea ecx, [esp+0x120]
    Push(c, c.ecx);  // 000715B9 push ecx
    Push(c, c.ebp);  // 000715BA push ebp
    Push(c, c.edx);  // 000715BB push edx
    CallAt(c, 0x003EBCD0, 0x000715C1);  // 000715BC call 0x003EBCD0
    c.eax = R32(0x902FB0u);  // 000715C1 mov eax, [0x00902FB0]
    c.esi = 0x1B02u;  // 000715C6 mov esi, 0x1B02
    if (c.eax != c.esi) {  // 000715CD jz 0x000715DB
        Push(c, c.esi);  // 000715CF push esi
        CallAt(c, 0x003E88A0, 0x000715D5);  // 000715D0 call 0x003E88A0
        W32(0x902FB0u, c.esi);  // 000715D5 mov [0x00902FB0], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 000715DB mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 000715E2 jz 0x000715FD
        c.edx = 0u;  // 000715E4 xor edx, edx
        c.ecx = 0x40300u;  // 000715E6 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x000715F0);  // 000715EB call 0x003E89F0
        W32(0x3F8418u, c.ebp);  // 000715F0 mov [0x003F8418], ebp
        W8(0x902F58u, uint8_t(0x0u));  // 000715F6 mov byte ptr [0x00902F58], 0x00
    }
    if (R32(0x902F80u) != c.ebp) {  // 00071603 jz 0x00071611
        Push(c, c.ebp);  // 00071605 push ebp
        CallAt(c, 0x003E8210, 0x0007160B);  // 00071606 call 0x003E8210
        W32(0x902F80u, c.ebp);  // 0007160B mov [0x00902F80], ebp
    }
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 00071611 mov al, byte ptr [0x00902F7C]
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00071618 mov byte ptr [esp+0x17], al
    if (ua != 0) {  // 0007161C jz 0x00071637
        c.edx = 0u;  // 0007161E xor edx, edx
        c.ecx = 0x4035Cu;  // 00071620 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x0007162A);  // 00071625 call 0x003E89F0
        W32(0x3F8428u, c.ebp);  // 0007162A mov [0x003F8428], ebp
        W8(0x902F7Cu, uint8_t(0x0u));  // 00071630 mov byte ptr [0x00902F7C], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F08u)));  // 00071637 mov al, byte ptr [0x00902F08]
    if ((c.eax & 0xFF) != 0) {  // 0007163E jz 0x0007164D
        Push(c, c.ebp);  // 00071640 push ebp
        CallAt(c, 0x003E82B0, 0x00071646);  // 00071641 call 0x003E82B0
        W8(0x902F08u, uint8_t(0x0u));  // 00071646 mov byte ptr [0x00902F08], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0007164D mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00071654 jz 0x0007166F
        c.edx = 0u;  // 00071656 xor edx, edx
        c.ecx = 0x40304u;  // 00071658 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00071662);  // 0007165D call 0x003E89F0
        W32(0x3F8414u, c.ebp);  // 00071662 mov [0x003F8414], ebp
        W8(0x902F64u, uint8_t(0x0u));  // 00071668 mov byte ptr [0x00902F64], 0x00
    }
    c.eax = R32(0x902F78u);  // 0007166F mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 00071674 mov esi, 0x8006
    if (c.eax != c.esi) {  // 0007167B jz 0x00071695
        c.edx = c.esi;  // 0007167D mov edx, esi
        c.ecx = 0x40350u;  // 0007167F mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00071689);  // 00071684 call 0x003E89F0
        W32(0x3F8450u, c.esi);  // 00071689 mov [0x003F8450], esi
        W32(0x902F78u, c.esi);  // 0007168F mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 00071695 mov eax, [0x00902F68]
    c.esi = 0x1u;  // 0007169A mov esi, 0x01
    if (c.eax != c.esi) {  // 000716A1 jz 0x000716BB
        c.edx = c.esi;  // 000716A3 mov edx, esi
        c.ecx = 0x40344u;  // 000716A5 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x000716AF);  // 000716AA call 0x003E89F0
        W32(0x3F8420u, c.esi);  // 000716AF mov [0x003F8420], esi
        W32(0x902F68u, c.esi);  // 000716B5 mov [0x00902F68], esi
    }
    if (R32(0x902F6Cu) != c.esi) {  // 000716C1 jz 0x000716DB
        c.edx = c.esi;  // 000716C3 mov edx, esi
        c.ecx = 0x40348u;  // 000716C5 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x000716CF);  // 000716CA call 0x003E89F0
        W32(0x3F8424u, c.esi);  // 000716CF mov [0x003F8424], esi
        W32(0x902F6Cu, c.esi);  // 000716D5 mov [0x00902F6C], esi
    }
    if (R32(0x902FACu) != c.ebp) {  // 000716E1 jz 0x000716EF
        Push(c, c.ebp);  // 000716E3 push ebp
        CallAt(c, 0x003E80F0, 0x000716E9);  // 000716E4 call 0x003E80F0
        W32(0x902FACu, c.ebp);  // 000716E9 mov [0x00902FAC], ebp
    }
    Push(c, c.edi);  // 000716EF push edi
    c.edi = 0u;  // 000716F0 xor edi, edi
    c.esi = 0x3F5C6Cu;  // 000716F2 mov esi, 0x3F5C6C
loc_000716F7:
    Push(c, 0x3u);  // 000716F7 push 0x03
    Push(c, 0x1u);  // 000716F9 push 0x01
    Push(c, c.ebx);  // 000716FB push ebx
    Push(c, c.edi);  // 000716FC push edi
    CallAt(c, 0x0006A760, 0x00071702);  // 000716FD call 0x0006A760
    c.ecx = c.edi;  // 00071702 mov ecx, edi
    W32(c.esi - 0x4u, 0x3u);  // 00071704 mov dword ptr [esi-0x04], 0x03
    c.eax = 0x1u;  // 0007170B mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00071710 shl eax, cl
    c.ecx = R32(0x3F8320u);  // 00071712 mov ecx, [0x003F8320]
    W32(c.esi, 0x3u);  // 00071718 mov dword ptr [esi], 0x03
    W32(c.esi + 0x18u, c.ebp);  // 0007171E mov [esi+0x18], ebp
    c.ecx = c.ecx | c.eax;  // 00071721 or ecx, eax
    c.esp = c.esp + 0x10u;  // 00071723 add esp, 0x10
    W32(c.esi + 0x24u, c.ebp);  // 00071726 mov [esi+0x24], ebp
    W32(c.esi + 0x20u, c.ebp);  // 00071729 mov [esi+0x20], ebp
    c.edi = c.edi + 1u;  // 0007172C inc edi
    c.esi = c.esi + 0x80u;  // 0007172D add esi, 0x80
    ua = c.edi; ub = 0x4u;
    W32(0x3F8320u, c.ecx);  // 00071736 mov [0x003F8320], ecx
    if (ua < ub) goto loc_000716F7;  // 0007173C jb 0x000716F7
    Push(c, 0x903CBCu);  // 0007173E push 0x903CBC
    CallAt(c, 0x000760C0, 0x00071748);  // 00071743 call 0x000760C0
    Push(c, 0x903CB0u);  // 00071748 push 0x903CB0
    CallAt(c, 0x000760A0, 0x00071752);  // 0007174D call 0x000760A0
    c.eax = R32(c.esp + 0x150u);  // 00071752 mov eax, [esp+0x150]
    c.ecx = R32(c.eax + 0x10u);  // 00071759 mov ecx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007175C fild [eax+0x10]
    c.esp = c.esp + 0x8u;  // 0007175F add esp, 0x08
    if (int32_t(c.ecx) < 0) {  // 00071764 jnl 0x0007176C
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071766 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 0007176C mov edx, [eax+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0007176F fst [esp+0x10]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071775 fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 00071778 jnl 0x00071780
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007177A fadd [0x0083EB2C]
    }
    c.eax = 0u;  // 00071780 xor eax, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00071782 fst [esp+0x14]
    W32(c.esp + 0x80u, c.eax);  // 00071786 mov [esp+0x80], eax
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0007178D fxch st1
    c.xmm[0] = X86Xmm{};  // 0007178F xorps xmm0, xmm0
    FstpF(c, c.esp + 0xA0u);  // 00071792 fstp [esp+0xA0]
    W32(c.esp + 0x84u, c.eax);  // 00071799 mov [esp+0x84], eax
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 000717A0 movss xmm1, dword ptr [esp+0x10]
    FstpF(c, c.esp + 0xD0u);  // 000717A6 fstp [esp+0xD0]
    W32(c.esp + 0x88u, c.eax);  // 000717AD mov [esp+0x88], eax
    W32(c.esp + 0x8Cu, c.eax);  // 000717B4 mov [esp+0x8C], eax
    W32(c.esp + 0x90u, c.eax);  // 000717BB mov [esp+0x90], eax
    c.ecx = 0u;  // 000717C2 xor ecx, ecx
    W32(c.esp + 0x94u, c.eax);  // 000717C4 mov [esp+0x94], eax
    W32(c.esp + 0x98u, c.eax);  // 000717CB mov [esp+0x98], eax
    W32(c.esp + 0xACu, c.ecx);  // 000717D2 mov [esp+0xAC], ecx
    c.edx = 0u;  // 000717D9 xor edx, edx
    W32(c.esp + 0x9Cu, c.eax);  // 000717DB mov [esp+0x9C], eax
    W32(c.esp + 0xB0u, c.ecx);  // 000717E2 mov [esp+0xB0], ecx
    W32(c.esp + 0xD8u, c.edx);  // 000717E9 mov [esp+0xD8], edx
    W32(c.esp + 0x104u, c.eax);  // 000717F0 mov [esp+0x104], eax
    W32(c.esp + 0xB4u, c.ecx);  // 000717F7 mov [esp+0xB4], ecx
    W32(c.esp + 0xDCu, c.edx);  // 000717FE mov [esp+0xDC], edx
    W32(c.esp + 0x108u, c.eax);  // 00071805 mov [esp+0x108], eax
    W32(c.esp + 0xB8u, c.ecx);  // 0007180C mov [esp+0xB8], ecx
    W32(c.esp + 0xE0u, c.edx);  // 00071813 mov [esp+0xE0], edx
    W32(c.esp + 0x10Cu, c.eax);  // 0007181A mov [esp+0x10C], eax
    W32(c.esp + 0xBCu, c.ecx);  // 00071821 mov [esp+0xBC], ecx
    W32(c.esp + 0xE4u, c.edx);  // 00071828 mov [esp+0xE4], edx
    W32(c.esp + 0x110u, c.eax);  // 0007182F mov [esp+0x110], eax
    W32(c.esp + 0xC0u, c.ecx);  // 00071836 mov [esp+0xC0], ecx
    W32(c.esp + 0xC4u, c.ecx);  // 0007183D mov [esp+0xC4], ecx
    W32(c.esp + 0xE8u, c.edx);  // 00071844 mov [esp+0xE8], edx
    W32(c.esp + 0x114u, c.eax);  // 0007184B mov [esp+0x114], eax
    W32(c.esp + 0xC8u, c.ecx);  // 00071852 mov [esp+0xC8], ecx
    c.ecx = R32(c.esp + 0x124u);  // 00071859 mov ecx, [esp+0x124]
    W32(c.esp + 0xECu, c.edx);  // 00071860 mov [esp+0xEC], edx
    W32(c.esp + 0x118u, c.eax);  // 00071867 mov [esp+0x118], eax
    W32(c.esp + 0xF0u, c.edx);  // 0007186E mov [esp+0xF0], edx
    W32(c.esp + 0xF8u, c.xmm[1].u[0]);  // 00071875 movss [esp+0xF8], xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0007187E movss xmm1, dword ptr [esp+0x14]
    W32(c.esp + 0x11Cu, c.eax);  // 00071884 mov [esp+0x11C], eax
    Push(c, c.ecx);  // 0007188B push ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0007188C movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00071892 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00071898 movss [esp+0x80], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 000718A1 movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 000718AA movss [esp+0xAC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 000718B3 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 000718BC movss [esp+0xD8], xmm0
    W32(c.esp + 0xF8u, c.edx);  // 000718C5 mov [esp+0xF8], edx
    W32(c.esp + 0x100u, c.xmm[1].u[0]);  // 000718CC movss [esp+0x100], xmm1
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 000718D5 movss [esp+0x104], xmm0
    W32(c.esp + 0x124u, c.eax);  // 000718DE mov [esp+0x124], eax
    c.ebx = 0u;  // 000718E5 xor ebx, ebx
    CallAt(c, 0x003FA143, 0x000718EC);  // 000718E7 call 0x003FA143
    if (c.eax != 0) {  // 000718EE jz 0x000719AD
        c.edx = R32(c.esp + 0x138u);  // 000718F4 mov edx, [esp+0x138]
        { uint32_t ea = (uint32_t)(c.esp + 0x138u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000718FB fild [esp+0x138]
        if (int32_t(c.edx) < 0) {  // 00071904 jnl 0x0007190C
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071906 fadd [0x0083EB2C]
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 0007190C movss xmm0, dword ptr [0x0083EB20]
        FstpF(c, c.esp + 0x10u);  // 00071914 fstp [esp+0x10]
        c.eax = R32(c.esp + 0x13Cu);  // 00071918 mov eax, [esp+0x13C]
        { uint32_t ea = (uint32_t)(c.esp + 0x13Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007191F fild [esp+0x13C]
        ua = c.eax;
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 00071928 movss xmm1, dword ptr [esp+0x10]
        c.xmm[2] = c.xmm[0];  // 0007192E movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 00071931 divss xmm2, xmm1
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00071935 movss [esp+0x14], xmm2
        if (int32_t(ua) < 0) {  // 0007193B jnl 0x00071943
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007193D fadd [0x0083EB2C]
        }
        c.ecx = R32(c.esp + 0x154u);  // 00071943 mov ecx, [esp+0x154]
        FstpF(c, c.esp + 0x10u);  // 0007194A fstp [esp+0x10]
        ua = c.ecx;
        { uint32_t ea = (uint32_t)(c.esp + 0x154u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071950 fild [esp+0x154]
        LoadSS(c, 3, R32(c.esp + 0x10u));  // 00071957 movss xmm3, dword ptr [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 0007195D divss xmm0, xmm3
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00071961 movss [esp+0x10], xmm0
        if (int32_t(ua) < 0) {  // 00071967 jnl 0x0007196F
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071969 fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007196F fmul [esp+0x14]
        c.edx = R32(c.esp + 0x158u);  // 00071973 mov edx, [esp+0x158]
        ua = c.edx;
        FstpF(c, c.esp + 0x24u);  // 0007197C fstp [esp+0x24]
        { uint32_t ea = (uint32_t)(c.esp + 0x158u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071980 fild [esp+0x158]
        if (int32_t(ua) < 0) {  // 00071987 jnl 0x0007198F
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071989 fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0007198F fmul [esp+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00071993 mulss xmm1, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00071997 mulss xmm3, xmm0
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0007199B movss [esp+0x20], xmm1
        FstpF(c, c.esp + 0x28u);  // 000719A1 fstp [esp+0x28]
        W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 000719A5 movss [esp+0x1C], xmm3
        goto loc_00071A1D;  // 000719AB jmp 0x00071A1D
    }
    c.eax = R32(c.esp + 0x154u);  // 000719AD mov eax, [esp+0x154]
    { uint32_t ea = (uint32_t)(c.esp + 0x154u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000719B4 fild [esp+0x154]
    if (int32_t(c.eax) < 0) {  // 000719BD jnl 0x000719C5
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000719BF fadd [0x0083EB2C]
    }
    c.ecx = R32(c.esp + 0x158u);  // 000719C5 mov ecx, [esp+0x158]
    FstpF(c, c.esp + 0x24u);  // 000719CC fstp [esp+0x24]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.esp + 0x158u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000719D2 fild [esp+0x158]
    if (int32_t(ua) < 0) {  // 000719D9 jnl 0x000719E1
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000719DB fadd [0x0083EB2C]
    }
    c.edx = R32(c.esp + 0x138u);  // 000719E1 mov edx, [esp+0x138]
    FstpF(c, c.esp + 0x28u);  // 000719E8 fstp [esp+0x28]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.esp + 0x138u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000719EE fild [esp+0x138]
    if (int32_t(ua) < 0) {  // 000719F5 jnl 0x000719FD
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000719F7 fadd [0x0083EB2C]
    }
    c.eax = R32(c.esp + 0x13Cu);  // 000719FD mov eax, [esp+0x13C]
    FstpF(c, c.esp + 0x20u);  // 00071A04 fstp [esp+0x20]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x13Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071A0A fild [esp+0x13C]
    if (int32_t(ua) < 0) {  // 00071A11 jnl 0x00071A19
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071A13 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x1Cu);  // 00071A19 fstp [esp+0x1C]
loc_00071A1D:
    c.eax = R32(c.esp + 0x14Cu);  // 00071A1D mov eax, [esp+0x14C]
    c.edi = 0u;  // 00071A24 xor edi, edi
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.edi);  // 00071A28 mov [esp+0x14], edi
    if (ua <= ub) goto loc_00071CC4;  // 00071A2C jbe 0x00071CC4
    c.esi = R32(c.esp + 0x150u);  // 00071A32 mov esi, [esp+0x150]
    c.esi = c.esi + 0x8u;  // 00071A39 add esi, 0x08
    W32(c.esp + 0x10u, c.esi);  // 00071A3C mov [esp+0x10], esi
loc_00071A40:
    LoadSS(c, 1, R32(c.esi - 0x8u));  // 00071A40 movss xmm1, dword ptr [esi-0x08]
    c.xmm[0] = X86Xmm{};  // 00071A45 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00071A4B jbe 0x00071A8A
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00071A4D subss xmm0, xmm1
        c.ecx = c.esp + 0x54u;  // 00071A51 lea ecx, [esp+0x54]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00071A55 movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00071A5B movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00071A61 movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00071A67 movss [esp+0x60], xmm0
        CallAt(c, 0x00073750, 0x00071A72);  // 00071A6D call 0x00073750
        ua = (c.ebx & 0xFF); ub = 0x1u;
        c.ecx = 0x0u;  // 00071A75 mov ecx, 0x00
        SetLow8(c.ecx, ((ua & ub) != 0) ? 1u : 0u);  // 00071A7A setnz cl
        c.ecx = c.ecx + 1u;  // 00071A7D inc ecx
        c.ecx = c.ecx | 0xE0u;  // 00071A7E or ecx, 0xE0
        W32(c.esp + c.ebx * 4 + 0x44u, c.ecx);  // 00071A84 mov [esp+ebx*4+0x44], ecx
        goto loc_00071AC1;  // 00071A88 jmp 0x00071AC1
    }
    c.ecx = c.esp + 0x64u;  // 00071A8A lea ecx, [esp+0x64]
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00071A8E movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00071A94 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00071A9A movss [esp+0x6C], xmm1
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 00071AA0 movss [esp+0x70], xmm1
    CallAt(c, 0x00073750, 0x00071AAB);  // 00071AA6 call 0x00073750
    ua = (c.ebx & 0xFF); ub = 0x1u;
    c.edx = 0x0u;  // 00071AAE mov edx, 0x00
    SetLow8(c.edx, ((ua & ub) != 0) ? 1u : 0u);  // 00071AB3 setnz dl
    c.edx = c.edx + 1u;  // 00071AB6 inc edx
    c.edx = c.edx | 0xC0u;  // 00071AB7 or edx, 0xC0
    W32(c.esp + c.ebx * 4 + 0x44u, c.edx);  // 00071ABD mov [esp+ebx*4+0x44], edx
loc_00071AC1:
    LoadSS(c, 0, R32(c.esi - 0x4u));  // 00071AC1 movss xmm0, dword ptr [esi-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00071AC6 mulss xmm0, [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00071ACC movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi));  // 00071AD2 mulss xmm1, [esi]
    c.xmm[2] = c.xmm[0];  // 00071AD6 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00071AD9 addss xmm0, [esp+0x20]
    W32(c.esp + c.ebx * 8 + 0x84u, c.xmm[1].u[0]);  // 00071ADF movss [esp+ebx*8+0x84], xmm1
    W32(c.esp + c.ebx * 8 + 0xB0u, c.xmm[1].u[0]);  // 00071AE8 movss [esp+ebx*8+0xB0], xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 00071AF1 addss xmm1, [esp+0x1C]
    W32(c.esp + c.ebx * 4 + 0x34u, c.eax);  // 00071AF7 mov [esp+ebx*4+0x34], eax
    W32(c.esp + c.ebx * 8 + 0x80u, c.xmm[2].u[0]);  // 00071AFB movss [esp+ebx*8+0x80], xmm2
    W32(c.esp + c.ebx * 8 + 0xACu, c.xmm[0].u[0]);  // 00071B04 movss [esp+ebx*8+0xAC], xmm0
    W32(c.esp + c.ebx * 8 + 0xD8u, c.xmm[2].u[0]);  // 00071B0D movss [esp+ebx*8+0xD8], xmm2
    W32(c.esp + c.ebx * 8 + 0xDCu, c.xmm[1].u[0]);  // 00071B16 movss [esp+ebx*8+0xDC], xmm1
    W32(c.esp + c.ebx * 8 + 0x104u, c.xmm[0].u[0]);  // 00071B1F movss [esp+ebx*8+0x104], xmm0
    W32(c.esp + c.ebx * 8 + 0x108u, c.xmm[1].u[0]);  // 00071B28 movss [esp+ebx*8+0x108], xmm1
    c.ebx = c.ebx + 1u;  // 00071B31 inc ebx
    if (c.ebx == 0x4u) goto loc_00071B70;  // 00071B35 jz 0x00071B70
    c.eax = R32(c.esp + 0x14Cu);  // 00071B37 mov eax, [esp+0x14C]
    c.eax = c.eax - 1u;  // 00071B3E dec eax
    if (c.edi != c.eax) goto loc_00071CA9;  // 00071B41 jnz 0x00071CA9
    if (c.ebx >= 0x4u) goto loc_00071B70;  // 00071B4A jnb 0x00071B70
    c.edx = 0x4u;  // 00071B4C mov edx, 0x04
    c.edx = c.edx - c.ebx;  // 00071B51 sub edx, ebx
    c.edx = c.edx << 2u;  // 00071B53 shl edx, 0x02
    c.ecx = c.edx;  // 00071B56 mov ecx, edx
    c.ecx = c.ecx >> 2u;  // 00071B58 shr ecx, 0x02
    c.eax = 0u;  // 00071B5B xor eax, eax
    c.edi = c.esp + c.ebx * 4 + 0x44u;  // 00071B5D lea edi, [esp+ebx*4+0x44]
    x86_rep_stos(c, kernel::g_base, 4);  // 00071B61 rep stosd
    c.esi = c.esp + c.ebx * 4 + 0x34u;  // 00071B63 lea esi, [esp+ebx*4+0x34]
    c.ecx = c.edx;  // 00071B67 mov ecx, edx
    c.ecx = c.ecx >> 2u;  // 00071B69 shr ecx, 0x02
    c.edi = c.esi;  // 00071B6C mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 00071B6E rep stosd
loc_00071B70:
    c.esi = R32(c.esp + 0x34u);  // 00071B70 mov esi, [esp+0x34]
    c.edx = c.esi;  // 00071B74 mov edx, esi
    c.ecx = 0x40A60u;  // 00071B76 mov ecx, 0x40A60
    CallAt(c, 0x003E89F0, 0x00071B80);  // 00071B7B call 0x003E89F0
    W32(0x3F8350u, c.esi);  // 00071B80 mov [0x003F8350], esi
    c.esi = R32(c.esp + 0x38u);  // 00071B86 mov esi, [esp+0x38]
    c.edx = c.esi;  // 00071B8A mov edx, esi
    c.ecx = 0x40A80u;  // 00071B8C mov ecx, 0x40A80
    CallAt(c, 0x003E89F0, 0x00071B96);  // 00071B91 call 0x003E89F0
    W32(0x3F8370u, c.esi);  // 00071B96 mov [0x003F8370], esi
    c.esi = R32(c.esp + 0x3Cu);  // 00071B9C mov esi, [esp+0x3C]
    c.edx = c.esi;  // 00071BA0 mov edx, esi
    c.ecx = 0x40A64u;  // 00071BA2 mov ecx, 0x40A64
    CallAt(c, 0x003E89F0, 0x00071BAC);  // 00071BA7 call 0x003E89F0
    W32(0x3F8354u, c.esi);  // 00071BAC mov [0x003F8354], esi
    c.esi = R32(c.esp + 0x40u);  // 00071BB2 mov esi, [esp+0x40]
    c.edx = c.esi;  // 00071BB6 mov edx, esi
    c.ecx = 0x40A84u;  // 00071BB8 mov ecx, 0x40A84
    CallAt(c, 0x003E89F0, 0x00071BC2);  // 00071BBD call 0x003E89F0
    c.ecx = R32(c.esp + 0x48u);  // 00071BC2 mov ecx, [esp+0x48]
    W32(0x3F8374u, c.esi);  // 00071BC6 mov [0x003F8374], esi
    c.esi = R32(c.esp + 0x44u);  // 00071BCC mov esi, [esp+0x44]
    c.esi = c.esi << 16u;  // 00071BD0 shl esi, 0x10
    c.esi = c.esi | c.ecx;  // 00071BD3 or esi, ecx
    c.esi = c.esi << 8u;  // 00071BD5 shl esi, 0x08
    c.edi = c.esi;  // 00071BD8 mov edi, esi
    c.edi = c.edi | 0xC800C9u;  // 00071BDA or edi, 0xC800C9
    c.edx = c.edi;  // 00071BE0 mov edx, edi
    c.ecx = 0x40AC0u;  // 00071BE2 mov ecx, 0x40AC0
    CallAt(c, 0x003E89F0, 0x00071BEC);  // 00071BE7 call 0x003E89F0
    c.esi = c.esi | 0x10D810D9u;  // 00071BEC or esi, 0x10D810D9
    c.edx = c.esi;  // 00071BF2 mov edx, esi
    c.ecx = 0x40260u;  // 00071BF4 mov ecx, 0x40260
    W32(0x3F83B0u, c.edi);  // 00071BF9 mov [0x003F83B0], edi
    CallAt(c, 0x003E89F0, 0x00071C04);  // 00071BFF call 0x003E89F0
    c.ecx = R32(c.esp + 0x50u);  // 00071C04 mov ecx, [esp+0x50]
    W32(0x3F8328u, c.esi);  // 00071C08 mov [0x003F8328], esi
    c.esi = R32(c.esp + 0x4Cu);  // 00071C0E mov esi, [esp+0x4C]
    c.esi = c.esi << 16u;  // 00071C12 shl esi, 0x10
    c.esi = c.esi | c.ecx;  // 00071C15 or esi, ecx
    c.esi = c.esi << 8u;  // 00071C17 shl esi, 0x08
    c.edi = c.esi;  // 00071C1A mov edi, esi
    c.edi = c.edi | 0xCA00CBu;  // 00071C1C or edi, 0xCA00CB
    c.edx = c.edi;  // 00071C22 mov edx, edi
    c.ecx = 0x40AC4u;  // 00071C24 mov ecx, 0x40AC4
    CallAt(c, 0x003E89F0, 0x00071C2E);  // 00071C29 call 0x003E89F0
    c.esi = c.esi | 0x10DA10DBu;  // 00071C2E or esi, 0x10DA10DB
    c.edx = c.esi;  // 00071C34 mov edx, esi
    c.ecx = 0x40264u;  // 00071C36 mov ecx, 0x40264
    W32(0x3F83B4u, c.edi);  // 00071C3B mov [0x003F83B4], edi
    CallAt(c, 0x003E89F0, 0x00071C46);  // 00071C41 call 0x003E89F0
    Push(c, c.ebp);  // 00071C46 push ebp
    Push(c, c.ebp);  // 00071C47 push ebp
    Push(c, c.ebp);  // 00071C48 push ebp
    W32(0x3F832Cu, c.esi);  // 00071C49 mov [0x003F832C], esi
    W32(0x903C88u, c.ebp);  // 00071C4F mov [0x00903C88], ebp
    W32(0x903C8Cu, c.ebp);  // 00071C55 mov [0x00903C8C], ebp
    W32(0x903C90u, c.ebp);  // 00071C5B mov [0x00903C90], ebp
    CallAt(c, 0x003E75E0, 0x00071C66);  // 00071C61 call 0x003E75E0
    Push(c, 0x2Cu);  // 00071C66 push 0x2C
    c.ecx = c.esp + 0x78u;  // 00071C68 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00071C6C push ecx
    Push(c, 0x4u);  // 00071C6D push 0x04
    Push(c, 0x6u);  // 00071C6F push 0x06
    CallAt(c, 0x003E9710, 0x00071C76);  // 00071C71 call 0x003E9710
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00071C7D jz 0x00071C9F
        c.edx = 0x1u;  // 00071C7F mov edx, 0x01
        c.ecx = 0x40304u;  // 00071C84 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00071C8E);  // 00071C89 call 0x003E89F0
        W32(0x3F8414u, 0x1u);  // 00071C8E mov dword ptr [0x003F8414], 0x01
        W8(0x902F64u, uint8_t(0x1u));  // 00071C98 mov byte ptr [0x00902F64], 0x01
    }
    c.esi = R32(c.esp + 0x10u);  // 00071C9F mov esi, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 00071CA3 mov edi, [esp+0x14]
    c.ebx = 0u;  // 00071CA7 xor ebx, ebx
loc_00071CA9:
    c.eax = R32(c.esp + 0x14Cu);  // 00071CA9 mov eax, [esp+0x14C]
    c.edi = c.edi + 1u;  // 00071CB0 inc edi
    c.esi = c.esi + 0xCu;  // 00071CB1 add esi, 0x0C
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 00071CB6 mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.esi);  // 00071CBA mov [esp+0x10], esi
    if (ua < ub) goto loc_00071A40;  // 00071CBE jb 0x00071A40
loc_00071CC4:
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Bu)));  // 00071CC4 mov bl, byte ptr [esp+0x1B]
    c.eax = c.eax | 0xFFFFFFFFu;  // 00071CC8 or eax, 0xFFFFFFFF
    W32(0x902FF4u, c.eax);  // 00071CCB mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00071CD0 mov [0x00902FF8], eax
    ua = uint32_t(R8(0x902F7Cu)); ub = (c.ebx & 0xFF);
    W32(0x902FF0u, 0x9u);  // 00071CDB mov dword ptr [0x00902FF0], 0x09
    c.edi = Pop(c);  // 00071CE5 pop edi
    if (ua != ub) {  // 00071CE6 jz 0x00071D03
        c.esi = (c.ebx & 0xFF);  // 00071CE8 movzx esi, bl
        c.edx = c.esi;  // 00071CEB mov edx, esi
        c.ecx = 0x4035Cu;  // 00071CED mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00071CF7);  // 00071CF2 call 0x003E89F0
        W32(0x3F8428u, c.esi);  // 00071CF7 mov [0x003F8428], esi
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 00071CFD mov byte ptr [0x00902F7C], bl
    }
    c.eax = R32(0x902F80u);  // 00071D03 mov eax, [0x00902F80]
    c.esi = 0x1u;  // 00071D08 mov esi, 0x01
    if (c.eax != c.esi) {  // 00071D0F jz 0x00071D1D
        Push(c, c.esi);  // 00071D11 push esi
        CallAt(c, 0x003E8210, 0x00071D17);  // 00071D12 call 0x003E8210
        W32(0x902F80u, c.esi);  // 00071D17 mov [0x00902F80], esi
    }
    c.edx = R32(c.esp + 0x28u);  // 00071D1D mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00071D21 mov eax, [esp+0x2C]
    Push(c, 0x6u);  // 00071D25 push 0x06
    Push(c, c.ebp);  // 00071D27 push ebp
    Push(c, c.edx);  // 00071D28 push edx
    Push(c, c.eax);  // 00071D29 push eax
    CallAt(c, 0x00078810, 0x00071D2F);  // 00071D2A call 0x00078810
    c.esp = c.esp + 0x10u;  // 00071D2F add esp, 0x10
    c.esi = Pop(c);  // 00071D32 pop esi
    c.ebp = Pop(c);  // 00071D33 pop ebp
    c.ebx = Pop(c);  // 00071D34 pop ebx
    c.esp = c.esp + 0x130u;  // 00071D35 add esp, 0x130
    return Ret(c);  // 00071D3B ret
}

// nglRenderFogPass (00071D40): (the source and the target) the fog pass: the render states and four textures set, the depth copied into the fog texture [0x902E64] by a quad pushed straight into the push buffer, then the fog drawn over the target from it
void nglRenderFogPass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xF0u;  // 00071D40 sub esp, 0xF0
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 00071D46 mov al, byte ptr [0x00902F7C]
    Push(c, c.ebx);  // 00071D4B push ebx
    Push(c, c.esi);  // 00071D4C push esi
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00071D4D mov byte ptr [esp+0x0B], al
    c.eax = R32(0x902FB0u);  // 00071D51 mov eax, [0x00902FB0]
    c.esi = 0x1B02u;  // 00071D56 mov esi, 0x1B02
    if (c.eax != c.esi) {  // 00071D5D jz 0x00071D6B
        Push(c, c.esi);  // 00071D5F push esi
        CallAt(c, 0x003E88A0, 0x00071D65);  // 00071D60 call 0x003E88A0
        W32(0x902FB0u, c.esi);  // 00071D65 mov [0x00902FB0], esi
    }
    c.eax = R32(0x902FACu);  // 00071D6B mov eax, [0x00902FAC]
    c.ebx = 0u;  // 00071D70 xor ebx, ebx
    if (c.eax != c.ebx) {  // 00071D74 jz 0x00071D82
        Push(c, c.ebx);  // 00071D76 push ebx
        CallAt(c, 0x003E80F0, 0x00071D7C);  // 00071D77 call 0x003E80F0
        W32(0x902FACu, c.ebx);  // 00071D7C mov [0x00902FAC], ebx
    }
    if (R32(0x902F80u) != c.ebx) {  // 00071D88 jz 0x00071D96
        Push(c, c.ebx);  // 00071D8A push ebx
        CallAt(c, 0x003E8210, 0x00071D90);  // 00071D8B call 0x003E8210
        W32(0x902F80u, c.ebx);  // 00071D90 mov [0x00902F80], ebx
    }
    if (uint32_t(R8(0x902F7Cu)) != (c.ebx & 0xFF)) {  // 00071D9C jz 0x00071DB6
        c.edx = 0u;  // 00071D9E xor edx, edx
        c.ecx = 0x4035Cu;  // 00071DA0 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00071DAA);  // 00071DA5 call 0x003E89F0
        W32(0x3F8428u, c.ebx);  // 00071DAA mov [0x003F8428], ebx
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 00071DB0 mov byte ptr [0x00902F7C], bl
    }
    Push(c, c.ebp);  // 00071DB6 push ebp
    Push(c, c.edi);  // 00071DB7 push edi
    Push(c, c.ebx);  // 00071DB8 push ebx
    Push(c, c.ebx);  // 00071DB9 push ebx
    Push(c, c.ebx);  // 00071DBA push ebx
    c.ecx = 0x902F08u;  // 00071DBB mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x00071DC5);  // 00071DC0 call 0x00075AC0
    c.ebp = R32(0x3F8320u);  // 00071DC5 mov ebp, [0x003F8320]
    c.edi = 0x3u;  // 00071DCB mov edi, 0x03
    c.ebp = c.ebp | 0xFu;  // 00071DD0 or ebp, 0x0F
    Push(c, 0x903CA8u);  // 00071DD3 push 0x903CA8
    W32(0x3F5C68u, c.edi);  // 00071DD8 mov [0x003F5C68], edi
    W32(0x3F5C6Cu, c.edi);  // 00071DDE mov [0x003F5C6C], edi
    W32(0x3F5CE8u, c.edi);  // 00071DE4 mov [0x003F5CE8], edi
    W32(0x3F5CECu, c.edi);  // 00071DEA mov [0x003F5CEC], edi
    W32(0x3F5D68u, c.edi);  // 00071DF0 mov [0x003F5D68], edi
    W32(0x3F5D6Cu, c.edi);  // 00071DF6 mov [0x003F5D6C], edi
    W32(0x3F5DE8u, c.edi);  // 00071DFC mov [0x003F5DE8], edi
    W32(0x3F8320u, c.ebp);  // 00071E02 mov [0x003F8320], ebp
    W32(0x3F5DECu, c.edi);  // 00071E08 mov [0x003F5DEC], edi
    CallAt(c, 0x000760C0, 0x00071E13);  // 00071E0E call 0x000760C0
    Push(c, 0x903D08u);  // 00071E13 push 0x903D08
    CallAt(c, 0x000760A0, 0x00071E1D);  // 00071E18 call 0x000760A0
    c.ebp = R32(c.esp + 0x10Cu);  // 00071E1D mov ebp, [esp+0x10C]
    Push(c, c.edi);  // 00071E24 push edi
    Push(c, 0x2u);  // 00071E25 push 0x02
    Push(c, c.ebp);  // 00071E27 push ebp
    Push(c, c.ebx);  // 00071E28 push ebx
    CallAt(c, 0x0006A760, 0x00071E2E);  // 00071E29 call 0x0006A760
    c.ecx = R32(0x902E64u);  // 00071E2E mov ecx, [0x00902E64]
    Push(c, 0x6u);  // 00071E34 push 0x06
    Push(c, c.ebx);  // 00071E36 push ebx
    Push(c, c.ebx);  // 00071E37 push ebx
    Push(c, c.ecx);  // 00071E38 push ecx
    CallAt(c, 0x00078810, 0x00071E3E);  // 00071E39 call 0x00078810
    c.eax = R32(0x902E64u);  // 00071E3E mov eax, [0x00902E64]
    c.edx = R32(c.eax + 0x10u);  // 00071E43 mov edx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071E46 fild [eax+0x10]
    c.esp = c.esp + 0x28u;  // 00071E49 add esp, 0x28
    if (int32_t(c.edx) < 0) {  // 00071E4E jnl 0x00071E56
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071E50 fadd [0x0083EB2C]
    }
    c.eax = R32(c.eax + 0x14u);  // 00071E56 mov eax, [eax+0x14]
    FstpF(c, c.esp + 0x1Cu);  // 00071E59 fstp [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00071E5F mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071E63 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 00071E67 jnl 0x00071E6F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071E69 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ebp + 0x10u);  // 00071E6F mov ecx, [ebp+0x10]
    FstpF(c, c.esp + 0x18u);  // 00071E72 fstp [esp+0x18]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.ebp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071E78 fild [ebp+0x10]
    if (int32_t(ua) < 0) {  // 00071E7B jnl 0x00071E83
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071E7D fadd [0x0083EB2C]
    }
    c.edx = R32(c.ebp + 0x14u);  // 00071E83 mov edx, [ebp+0x14]
    FstpF(c, c.esp + 0x20u);  // 00071E86 fstp [esp+0x20]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.ebp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00071E8C fild [ebp+0x14]
    if (int32_t(ua) < 0) {  // 00071E8F jnl 0x00071E97
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00071E91 fadd [0x0083EB2C]
    }
    Push(c, c.ebx);  // 00071E97 push ebx
    FstpF(c, c.esp + 0x28u);  // 00071E98 fstp [esp+0x28]
    Push(c, c.ebx);  // 00071E9C push ebx
    Push(c, c.ebx);  // 00071E9D push ebx
    W32(0x903C88u, c.ebx);  // 00071E9E mov [0x00903C88], ebx
    W32(0x903C8Cu, c.ebx);  // 00071EA4 mov [0x00903C8C], ebx
    W32(0x903C90u, c.ebx);  // 00071EAA mov [0x00903C90], ebx
    CallAt(c, 0x003E75E0, 0x00071EB5);  // 00071EB0 call 0x003E75E0
    Push(c, 0x19u);  // 00071EB5 push 0x19
    CallAt(c, 0x003EBA40, 0x00071EBC);  // 00071EB7 call 0x003EBA40
    W32(0x903C98u, c.eax);  // 00071EBC mov [0x00903C98], eax
    W32(c.eax, 0x417FCu);  // 00071EC1 mov dword ptr [eax], 0x417FC
    c.eax = R32(0x903C98u);  // 00071EC7 mov eax, [0x00903C98]
    W32(c.eax + 0x4u, 0x8u);  // 00071ECC mov dword ptr [eax+0x04], 0x08
    c.ecx = R32(0x903C98u);  // 00071ED3 mov ecx, [0x00903C98]
    c.xmm[0] = X86Xmm{};  // 00071ED9 xorps xmm0, xmm0
    W32(c.ecx + 0x8u, 0x40501818u);  // 00071EDC mov dword ptr [ecx+0x08], 0x40501818
    c.eax = R32(0x903C98u);  // 00071EE3 mov eax, [0x00903C98]
    c.eax = c.eax + 0xCu;  // 00071EE8 add eax, 0x0C
    W32(0x903C98u, c.eax);  // 00071EEB mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071EF0 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071EF4 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071EF9 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071EFC mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F01 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F05 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071F0A add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F0D mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F12 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F16 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071F1B add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F1E mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F23 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F27 mov eax, [0x00903C98]
    c.edx = R32(c.esp + 0x1Cu);  // 00071F2C mov edx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00071F30 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F33 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F38 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F3C mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071F41 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F44 mov [0x00903C98], eax
    W32(c.eax, c.edx);  // 00071F49 mov [eax], edx
    c.eax = R32(0x903C98u);  // 00071F4B mov eax, [0x00903C98]
    c.ecx = R32(c.esp + 0x20u);  // 00071F50 mov ecx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 00071F54 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F57 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F5C movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F60 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071F65 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F68 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F6D movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F71 mov eax, [0x00903C98]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00071F76 movss xmm1, dword ptr [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 00071F7C add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F7F mov [0x00903C98], eax
    W32(c.eax, c.ecx);  // 00071F84 mov [eax], ecx
    c.eax = R32(0x903C98u);  // 00071F86 mov eax, [0x00903C98]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00071F8B movss xmm2, dword ptr [esp+0x18]
    c.eax = c.eax + 0x4u;  // 00071F91 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071F94 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071F99 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071F9D mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071FA2 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071FA5 mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 00071FAA movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00071FAE mov eax, [0x00903C98]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00071FB3 movss xmm1, dword ptr [esp+0x20]
    c.eax = c.eax + 0x4u;  // 00071FB9 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071FBC mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 00071FC1 movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 00071FC5 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071FCA add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071FCD mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00071FD2 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00071FD6 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071FDB add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071FDE mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 00071FE3 movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00071FE7 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00071FEC add eax, 0x04
    W32(0x903C98u, c.eax);  // 00071FEF mov [0x00903C98], eax
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00071FF4 movss xmm1, dword ptr [esp+0x24]
    W32(c.eax, c.xmm[1].u[0]);  // 00071FFA movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00071FFE mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072003 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072006 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 0007200B movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 0007200F mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072014 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072017 mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 0007201C movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 00072020 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072025 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072028 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 0007202D movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072031 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072036 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072039 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 0007203E movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072042 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072047 add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007204A mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 0007204F movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00072053 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072058 add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007205B mov [0x00903C98], eax
    W32(c.eax, 0x417FCu);  // 00072060 mov dword ptr [eax], 0x417FC
    c.edx = R32(0x903C98u);  // 00072066 mov edx, [0x00903C98]
    W32(c.edx + 0x4u, c.ebx);  // 0007206C mov [edx+0x04], ebx
    c.eax = R32(0x903C98u);  // 0007206F mov eax, [0x00903C98]
    c.eax = c.eax + 0x8u;  // 00072074 add eax, 0x08
    Push(c, c.eax);  // 00072077 push eax
    W32(0x903C98u, c.eax);  // 00072078 mov [0x00903C98], eax
    CallAt(c, 0x003EBAA0, 0x00072082);  // 0007207D call 0x003EBAA0
    c.eax = R32(0x902E64u);  // 00072082 mov eax, [0x00902E64]
    c.ecx = R32(c.eax + 0x10u);  // 00072087 mov ecx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007208A fild [eax+0x10]
    if (int32_t(c.ecx) < 0) {  // 0007208F jnl 0x00072097
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00072091 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 00072097 mov edx, [eax+0x14]
    FstpF(c, c.esp + 0x1Cu);  // 0007209A fstp [esp+0x1C]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000720A0 fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 000720A3 jnl 0x000720AB
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000720A5 fadd [0x0083EB2C]
    }
    Push(c, 0x903CBCu);  // 000720AB push 0x903CBC
    FstpF(c, c.esp + 0x1Cu);  // 000720B0 fstp [esp+0x1C]
    CallAt(c, 0x000760C0, 0x000720B9);  // 000720B4 call 0x000760C0
    Push(c, 0x903CB0u);  // 000720B9 push 0x903CB0
    CallAt(c, 0x000760A0, 0x000720C3);  // 000720BE call 0x000760A0
    c.eax = 0u;  // 000720C3 xor eax, eax
    W32(c.esp + 0x64u, c.eax);  // 000720C5 mov [esp+0x64], eax
    c.xmm[0] = X86Xmm{};  // 000720C9 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.eax);  // 000720CC mov [esp+0x68], eax
    LoadSS(c, 2, R32(0x8A30F4u));  // 000720D0 movss xmm2, dword ptr [0x008A30F4]
    W32(c.esp + 0x6Cu, c.eax);  // 000720D8 mov [esp+0x6C], eax
    W32(c.esp + 0x70u, c.eax);  // 000720DC mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.eax);  // 000720E0 mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.eax);  // 000720E4 mov [esp+0x78], eax
    W32(c.esp + 0x7Cu, c.eax);  // 000720E8 mov [esp+0x7C], eax
    W32(c.esp + 0x80u, c.eax);  // 000720EC mov [esp+0x80], eax
    W32(c.esp + 0xE8u, c.eax);  // 000720F3 mov [esp+0xE8], eax
    c.ecx = 0u;  // 000720FA xor ecx, ecx
    c.edx = 0u;  // 000720FC xor edx, edx
    W32(c.esp + 0xECu, c.eax);  // 000720FE mov [esp+0xEC], eax
    W32(c.esp + 0x90u, c.ecx);  // 00072105 mov [esp+0x90], ecx
    W32(c.esp + 0xBCu, c.edx);  // 0007210C mov [esp+0xBC], edx
    W32(c.esp + 0xF0u, c.eax);  // 00072113 mov [esp+0xF0], eax
    W32(c.esp + 0x94u, c.ecx);  // 0007211A mov [esp+0x94], ecx
    W32(c.esp + 0xC0u, c.edx);  // 00072121 mov [esp+0xC0], edx
    W32(c.esp + 0xF4u, c.eax);  // 00072128 mov [esp+0xF4], eax
    W32(c.esp + 0x98u, c.ecx);  // 0007212F mov [esp+0x98], ecx
    W32(c.esp + 0xC4u, c.edx);  // 00072136 mov [esp+0xC4], edx
    W32(c.esp + 0xF8u, c.eax);  // 0007213D mov [esp+0xF8], eax
    W32(c.esp + 0x9Cu, c.ecx);  // 00072144 mov [esp+0x9C], ecx
    W32(c.esp + 0xC8u, c.edx);  // 0007214B mov [esp+0xC8], edx
    W32(c.esp + 0xFCu, c.eax);  // 00072152 mov [esp+0xFC], eax
    W32(c.esp + 0xA0u, c.ecx);  // 00072159 mov [esp+0xA0], ecx
    W32(c.esp + 0xCCu, c.edx);  // 00072160 mov [esp+0xCC], edx
    W32(c.esp + 0x100u, c.eax);  // 00072167 mov [esp+0x100], eax
    c.xmm[1] = c.xmm[0];  // 0007216E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00072171 subss xmm1, xmm2
    W32(c.esp + 0xA4u, c.ecx);  // 00072175 mov [esp+0xA4], ecx
    W32(c.esp + 0xD0u, c.edx);  // 0007217C mov [esp+0xD0], edx
    W32(c.esp + 0x104u, c.eax);  // 00072183 mov [esp+0x104], eax
    c.eax = R32(0x8A30F0u);  // 0007218A mov eax, [0x008A30F0]
    c.esp = c.esp + 0x8u;  // 0007218F add esp, 0x08
    c.esi = 0u;  // 00072192 xor esi, esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00072196 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0007219C movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 000721A2 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 000721A8 movss [esp+0x4C], xmm2
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 000721AE movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 000721B4 movss [esp+0x34], xmm2
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 000721BA movss xmm2, dword ptr [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000721C0 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 000721C6 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000721CC movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0xA0u, c.ecx);  // 000721D2 mov [esp+0xA0], ecx
    W32(c.esp + 0xCCu, c.edx);  // 000721D9 mov [esp+0xCC], edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 000721E0 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 000721E6 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 000721EC movss [esp+0x58], xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 000721F2 movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 000721F8 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00072201 movss [esp+0x84], xmm0
    W32(c.esp + 0xA4u, c.ecx);  // 0007220A mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00072211 movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[2].u[0]);  // 0007221A movss [esp+0xAC], xmm2
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00072223 movss [esp+0xB0], xmm0
    W32(c.esp + 0xD0u, c.edx);  // 0007222C mov [esp+0xD0], edx
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 00072233 movss [esp+0xD4], xmm1
    W32(c.esp + 0xD8u, c.xmm[2].u[0]);  // 0007223C movss [esp+0xD8], xmm2
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00072245 movss [esp+0xDC], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 0007224E mov [esp+0x18], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_000723A4;  // 00072252 jle 0x000723A4
loc_00072258:
    c.ecx = R32(c.esp + 0x18u);  // 00072258 mov ecx, [esp+0x18]
    Push(c, 0x6u);  // 0007225C push 0x06
    c.ecx = c.ecx - 1u;  // 0007225E dec ecx
    c.ecx = c.ecx & 0x1u;  // 0007225F and ecx, 0x01
    c.eax = R32(c.ecx * 4 + 0x902E64u);  // 00072262 mov eax, [ecx*4+0x902E64]
    Push(c, c.ebx);  // 00072269 push ebx
    Push(c, c.ebx);  // 0007226A push ebx
    Push(c, c.eax);  // 0007226B push eax
    W32(c.esp + 0x24u, c.eax);  // 0007226C mov [esp+0x24], eax
    CallAt(c, 0x00078810, 0x00072275);  // 00072270 call 0x00078810
    c.edx = R32(c.esp + 0x28u);  // 00072275 mov edx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00072279 add esp, 0x10
    c.esi = 0u;  // 0007227C xor esi, esi
    c.edx = c.edx & 0x1u;  // 0007227E and edx, 0x01
    c.eax = c.edx * 4 + 0x902E64u;  // 00072281 lea eax, [edx*4+0x902E64]
    W32(c.esp + 0x1Cu, c.eax);  // 00072288 mov [esp+0x1C], eax
    // 0007228C lea esp, [esp] (filler)
loc_00072290:
    c.ecx = R32(c.esp + 0x1Cu);  // 00072290 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 00072294 mov edx, [ecx]
    Push(c, c.edi);  // 00072296 push edi
    Push(c, 0x2u);  // 00072297 push 0x02
    Push(c, c.edx);  // 00072299 push edx
    Push(c, c.esi);  // 0007229A push esi
    CallAt(c, 0x0006A760, 0x000722A0);  // 0007229B call 0x0006A760
    c.eax = R32(0x902E64u);  // 000722A0 mov eax, [0x00902E64]
    c.ecx = R32(c.eax + 0x10u);  // 000722A5 mov ecx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000722A8 fild [eax+0x10]
    c.esp = c.esp + 0x10u;  // 000722AB add esp, 0x10
    if (int32_t(c.ecx) < 0) {  // 000722B0 jnl 0x000722B8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000722B2 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 000722B8 mov edx, [eax+0x14]
    FstpF(c, c.esp + 0x2Cu);  // 000722BB fstp [esp+0x2C]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000722C1 fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 000722C4 jnl 0x000722CC
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000722C6 fadd [0x0083EB2C]
    }
    LoadSS(c, 1, R32(c.esp + c.esi * 4 + 0x40u));  // 000722CC movss xmm1, dword ptr [esp+esi*4+0x40]
    FstpF(c, c.esp + 0x28u);  // 000722D2 fstp [esp+0x28]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 000722D6 movss xmm3, dword ptr [esp+0x2C]
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 000722DC movss xmm4, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(c.esp + c.esi * 4 + 0x40u));  // 000722E2 movss xmm0, dword ptr [esp+esi*4+0x40]
    LoadSS(c, 5, R32(0x83EB20u));  // 000722E8 movss xmm5, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000722F0 mulss xmm1, xmm3
    W32(c.esp + c.esi * 8 + 0x5Cu, c.xmm[1].u[0]);  // 000722F4 movss [esp+esi*8+0x5C], xmm1
    W32(c.esp + c.esi * 8 + 0xB4u, c.xmm[1].u[0]);  // 000722FA movss [esp+esi*8+0xB4], xmm1
    LoadSS(c, 1, R32(c.esp + c.esi * 4 + 0x30u));  // 00072303 movss xmm1, dword ptr [esp+esi*4+0x30]
    c.xmm[2] = c.xmm[4];  // 00072309 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + c.esi * 4 + 0x30u));  // 0007230C mulss xmm2, [esp+esi*4+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00072312 addss xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00072316 mulss xmm0, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0007231A addss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0007231E mulss xmm1, xmm4
    W32(c.esp + c.esi * 8 + 0x60u, c.xmm[2].u[0]);  // 00072322 movss [esp+esi*8+0x60], xmm2
    W32(c.esp + c.esi * 8 + 0x88u, c.xmm[0].u[0]);  // 00072328 movss [esp+esi*8+0x88], xmm0
    W32(c.esp + c.esi * 8 + 0x8Cu, c.xmm[2].u[0]);  // 00072331 movss [esp+esi*8+0x8C], xmm2
    W32(c.esp + c.esi * 8 + 0xB8u, c.xmm[1].u[0]);  // 0007233A movss [esp+esi*8+0xB8], xmm1
    W32(c.esp + c.esi * 8 + 0xE0u, c.xmm[0].u[0]);  // 00072343 movss [esp+esi*8+0xE0], xmm0
    W32(c.esp + c.esi * 8 + 0xE4u, c.xmm[1].u[0]);  // 0007234C movss [esp+esi*8+0xE4], xmm1
    c.esi = c.esi + 1u;  // 00072355 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00072290;  // 00072359 jl 0x00072290
    Push(c, c.ebx);  // 0007235F push ebx
    Push(c, c.ebx);  // 00072360 push ebx
    Push(c, c.ebx);  // 00072361 push ebx
    W32(0x903C88u, c.ebx);  // 00072362 mov [0x00903C88], ebx
    W32(0x903C8Cu, c.ebx);  // 00072368 mov [0x00903C8C], ebx
    W32(0x903C90u, c.ebx);  // 0007236E mov [0x00903C90], ebx
    CallAt(c, 0x003E75E0, 0x00072379);  // 00072374 call 0x003E75E0
    Push(c, 0x2Cu);  // 00072379 push 0x2C
    c.eax = c.esp + 0x54u;  // 0007237B lea eax, [esp+0x54]
    Push(c, c.eax);  // 0007237F push eax
    Push(c, 0x4u);  // 00072380 push 0x04
    Push(c, 0x6u);  // 00072382 push 0x06
    CallAt(c, 0x003E9710, 0x00072389);  // 00072384 call 0x003E9710
    c.eax = R32(c.esp + 0x18u);  // 00072389 mov eax, [esp+0x18]
    c.ecx = R32(0x8A30F0u);  // 0007238D mov ecx, [0x008A30F0]
    c.eax = c.eax + 1u;  // 00072393 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 00072396 mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00072258;  // 0007239A jl 0x00072258
    c.esi = R32(c.esp + 0x14u);  // 000723A0 mov esi, [esp+0x14]
loc_000723A4:
    Push(c, 0x903CA8u);  // 000723A4 push 0x903CA8
    CallAt(c, 0x000760C0, 0x000723AE);  // 000723A9 call 0x000760C0
    Push(c, 0x903D08u);  // 000723AE push 0x903D08
    CallAt(c, 0x000760A0, 0x000723B8);  // 000723B3 call 0x000760A0
    Push(c, c.edi);  // 000723B8 push edi
    Push(c, 0x2u);  // 000723B9 push 0x02
    Push(c, c.esi);  // 000723BB push esi
    Push(c, c.ebx);  // 000723BC push ebx
    CallAt(c, 0x0006A760, 0x000723C2);  // 000723BD call 0x0006A760
    c.esi = R32(c.esp + 0x120u);  // 000723C2 mov esi, [esp+0x120]
    Push(c, 0x6u);  // 000723C9 push 0x06
    Push(c, c.ebx);  // 000723CB push ebx
    Push(c, c.ebx);  // 000723CC push ebx
    Push(c, c.esi);  // 000723CD push esi
    CallAt(c, 0x00078810, 0x000723D3);  // 000723CE call 0x00078810
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000723D3 fild [esi+0x10]
    c.ecx = R32(c.esi + 0x10u);  // 000723D6 mov ecx, [esi+0x10]
    c.esp = c.esp + 0x28u;  // 000723D9 add esp, 0x28
    if (int32_t(c.ecx) < 0) {  // 000723DE jnl 0x000723E6
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000723E0 fadd [0x0083EB2C]
    }
    c.edx = R32(c.esi + 0x14u);  // 000723E6 mov edx, [esi+0x14]
    FstpF(c, c.esp + 0x1Cu);  // 000723E9 fstp [esp+0x1C]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.esi + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000723EF fild [esi+0x14]
    if (int32_t(ua) < 0) {  // 000723F2 jnl 0x000723FA
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000723F4 fadd [0x0083EB2C]
    }
    c.eax = R32(c.ebp + 0x4u);  // 000723FA mov eax, [ebp+0x04]
    FstpF(c, c.esp + 0x18u);  // 000723FD fstp [esp+0x18]
    if ((((c.eax >> 8) & 0xFF) & 0x2u) == 0) goto loc_00072462;  // 00072404 jz 0x00072462
    c.eax = R32(0x902E64u);  // 00072406 mov eax, [0x00902E64]
    c.ecx = R32(c.eax + 0x10u);  // 0007240B mov ecx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007240E fild [eax+0x10]
    if (int32_t(c.ecx) < 0) {  // 00072413 jnl 0x0007241B
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00072415 fadd [0x0083EB2C]
    }
    c.edx = R32(c.eax + 0x14u);  // 0007241B mov edx, [eax+0x14]
    FstpF(c, c.esp + 0x20u);  // 0007241E fstp [esp+0x20]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00072424 fild [eax+0x14]
    if (int32_t(ua) < 0) {  // 00072427 jnl 0x0007242F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00072429 fadd [0x0083EB2C]
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x28u)));  // 0007242F mov al, byte ptr [ebp+0x28]
    FstpF(c, c.esp + 0x24u);  // 00072432 fstp [esp+0x24]
    if (((c.eax & 0xFF) & 0x4u) == 0) goto loc_00072462;  // 00072438 jz 0x00072462
    LoadSS(c, 0, R32(0x8A3510u));  // 0007243A movss xmm0, dword ptr [0x008A3510]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00072442 mulss xmm0, [esp+0x20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00072448 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x8A3514u));  // 0007244E movss xmm0, dword ptr [0x008A3514]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00072456 mulss xmm0, [esp+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0007245C movss [esp+0x24], xmm0
loc_00072462:
    Push(c, c.ebx);  // 00072462 push ebx
    Push(c, c.ebx);  // 00072463 push ebx
    Push(c, c.ebx);  // 00072464 push ebx
    W32(0x903C88u, c.ebx);  // 00072465 mov [0x00903C88], ebx
    W32(0x903C8Cu, c.ebx);  // 0007246B mov [0x00903C8C], ebx
    W32(0x903C90u, c.ebx);  // 00072471 mov [0x00903C90], ebx
    CallAt(c, 0x003E75E0, 0x0007247C);  // 00072477 call 0x003E75E0
    Push(c, 0x19u);  // 0007247C push 0x19
    CallAt(c, 0x003EBA40, 0x00072483);  // 0007247E call 0x003EBA40
    W32(0x903C98u, c.eax);  // 00072483 mov [0x00903C98], eax
    W32(c.eax, 0x417FCu);  // 00072488 mov dword ptr [eax], 0x417FC
    c.eax = R32(0x903C98u);  // 0007248E mov eax, [0x00903C98]
    W32(c.eax + 0x4u, 0x8u);  // 00072493 mov dword ptr [eax+0x04], 0x08
    c.ecx = R32(0x903C98u);  // 0007249A mov ecx, [0x00903C98]
    c.xmm[0] = X86Xmm{};  // 000724A0 xorps xmm0, xmm0
    W32(c.ecx + 0x8u, 0x40501818u);  // 000724A3 mov dword ptr [ecx+0x08], 0x40501818
    c.eax = R32(0x903C98u);  // 000724AA mov eax, [0x00903C98]
    c.eax = c.eax + 0xCu;  // 000724AF add eax, 0x0C
    W32(0x903C98u, c.eax);  // 000724B2 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000724B7 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000724BB mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000724C0 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000724C3 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000724C8 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000724CC mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000724D1 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000724D4 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000724D9 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000724DD mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000724E2 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000724E5 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000724EA movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000724EE mov eax, [0x00903C98]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 000724F3 movss xmm1, dword ptr [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 000724F9 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000724FC mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00072501 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072505 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 0007250A add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007250D mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 00072512 movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00072516 mov eax, [0x00903C98]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0007251B movss xmm2, dword ptr [esp+0x20]
    c.eax = c.eax + 0x4u;  // 00072521 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072524 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00072529 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 0007252D mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072532 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072535 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 0007253A movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 0007253E mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072543 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072546 mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 0007254B movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 0007254F mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072554 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072557 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 0007255C movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072560 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 00072565 add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072568 mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 0007256D movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00072571 mov eax, [0x00903C98]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00072576 movss xmm1, dword ptr [esp+0x18]
    c.eax = c.eax + 0x4u;  // 0007257C add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007257F mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 00072584 movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 00072588 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 0007258D add eax, 0x04
    W32(0x903C98u, c.eax);  // 00072590 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00072595 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072599 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 0007259E add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725A1 mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 000725A6 movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 000725AA mov eax, [0x00903C98]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 000725AF movss xmm2, dword ptr [esp+0x24]
    c.eax = c.eax + 0x4u;  // 000725B5 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725B8 mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 000725BD movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 000725C1 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000725C6 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725C9 mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000725CE movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000725D2 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000725D7 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725DA mov [0x00903C98], eax
    W32(c.eax, c.xmm[1].u[0]);  // 000725DF movss [eax], xmm1
    c.eax = R32(0x903C98u);  // 000725E3 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000725E8 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725EB mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 000725F0 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 000725F4 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 000725F9 add eax, 0x04
    W32(0x903C98u, c.eax);  // 000725FC mov [0x00903C98], eax
    W32(c.eax, c.xmm[0].u[0]);  // 00072601 movss [eax], xmm0
    c.eax = R32(0x903C98u);  // 00072605 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 0007260A add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007260D mov [0x00903C98], eax
    W32(c.eax, c.xmm[2].u[0]);  // 00072612 movss [eax], xmm2
    c.eax = R32(0x903C98u);  // 00072616 mov eax, [0x00903C98]
    c.eax = c.eax + 0x4u;  // 0007261B add eax, 0x04
    W32(0x903C98u, c.eax);  // 0007261E mov [0x00903C98], eax
    W32(c.eax, 0x417FCu);  // 00072623 mov dword ptr [eax], 0x417FC
    c.edx = R32(0x903C98u);  // 00072629 mov edx, [0x00903C98]
    W32(c.edx + 0x4u, c.ebx);  // 0007262F mov [edx+0x04], ebx
    c.eax = R32(0x903C98u);  // 00072632 mov eax, [0x00903C98]
    c.eax = c.eax + 0x8u;  // 00072637 add eax, 0x08
    Push(c, c.eax);  // 0007263A push eax
    W32(0x903C98u, c.eax);  // 0007263B mov [0x00903C98], eax
    CallAt(c, 0x003EBAA0, 0x00072645);  // 00072640 call 0x003EBAA0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00072645 mov al, byte ptr [esp+0x13]
    ua = uint32_t(R8(0x902F7Cu)); ub = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0007264F pop edi
    c.ebp = Pop(c);  // 00072650 pop ebp
    if (ua != ub) {  // 00072651 jz 0x00072671
        c.esi = (c.eax & 0xFF);  // 00072653 movzx esi, al
        c.edx = c.esi;  // 00072656 mov edx, esi
        c.ecx = 0x4035Cu;  // 00072658 mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00072662);  // 0007265D call 0x003E89F0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 00072662 mov al, byte ptr [esp+0x0B]
        W32(0x3F8428u, c.esi);  // 00072666 mov [0x003F8428], esi
        W8(0x902F7Cu, uint8_t((c.eax & 0xFF)));  // 0007266C mov byte ptr [0x00902F7C], al
    }
    c.eax = R32(0x902F80u);  // 00072671 mov eax, [0x00902F80]
    c.esi = 0x1u;  // 00072676 mov esi, 0x01
    if (c.eax != c.esi) {  // 0007267D jz 0x0007268B
        Push(c, c.esi);  // 0007267F push esi
        CallAt(c, 0x003E8210, 0x00072685);  // 00072680 call 0x003E8210
        W32(0x902F80u, c.esi);  // 00072685 mov [0x00902F80], esi
    }
    c.eax = R32(0x90259Cu);  // 0007268B mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x2FCu);  // 00072690 mov ecx, [eax+0x2FC]
    c.edx = R32(c.eax + 0x2F8u);  // 00072696 mov edx, [eax+0x2F8]
    Push(c, 0x6u);  // 0007269C push 0x06
    Push(c, c.ebx);  // 0007269E push ebx
    Push(c, c.ecx);  // 0007269F push ecx
    Push(c, c.edx);  // 000726A0 push edx
    CallAt(c, 0x00078810, 0x000726A6);  // 000726A1 call 0x00078810
    c.esp = c.esp + 0x10u;  // 000726A6 add esp, 0x10
    c.esi = Pop(c);  // 000726A9 pop esi
    c.ebx = Pop(c);  // 000726AA pop ebx
    c.esp = c.esp + 0xF0u;  // 000726AB add esp, 0xF0
    return Ret(c);  // 000726B1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00071570) { decomp::nglDrawFilterTaps(ctx); }
DECOMP_FUNC(00071D40) { decomp::nglRenderFogPass(ctx); }
