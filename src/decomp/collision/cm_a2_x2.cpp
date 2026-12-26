// collision/cm: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_RayHitsWorldMeshes (002D27C0)
// CM_RayHitsWorldMeshes: the nearest mesh triangle the segment start -> start + delta crosses facing it. The fraction
// starts at 1 (0x0083eb20); each world tree whose bounds meet the segment's bounds has only the cell at the segment's
// middle (CM_QuadTreeLeaf) searched: its objects other than brushes (type 9) whose box (center +0x10, half size +0x20)
// meets the segment's bounds have their box tree walked (root +0x40, the walk stack at 0x0090a020; 0x0001bf40) and
// each triangle (corners from the packed indexes +0x3c into +0x34, plane +0x44) whose plane . delta is not at or
// above 0x0083eafc goes to CM_RayHitsTriangle with the fraction as the limit; a hit copies the plane out. al: any hit
// (over the tree count, or the start's address when there are no trees). The vectors in the game's own aligned frame
void CM_RayHitsWorldMeshes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D27C0 push ebp
    c.ebp = c.esp;  // 002D27C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D27C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 002D27C6 sub esp, 0xD4
    Push(c, c.ebx);  // 002D27CC push ebx
    Push(c, c.esi);  // 002D27CD push esi
    Push(c, c.edi);  // 002D27CE push edi
    c.eax = R32(c.ebp + 0xCu);  // 002D27CF mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax);  // 002D27D2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D27D4 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 002D27D7 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D27DB mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 002D27DE mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 002D27E2 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 002D27E5 mov eax, [ebp+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 002D27E8 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 002D27EC mov [esp+0x4C], edx
    c.xmm[1] = M128(c.esp + 0x40u);  // 002D27F0 movaps xmm1, [esp+0x40]
    c.ecx = c.eax;  // 002D27F5 mov ecx, eax
    c.edx = R32(c.ecx);  // 002D27F7 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002D27F9 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D27FD mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002D2800 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D2804 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D2807 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 002D280A mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002D280E mov [esp+0x2C], ecx
    c.xmm[0] = M128(c.esp + 0x20u);  // 002D2812 movaps xmm0, [esp+0x20]
    AddPs(c.xmm[0], c.xmm[1]);  // 002D2817 addps xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 002D281A movaps xmm1, [eax]
    c.edx = R32(c.eax);  // 002D281D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 002D281F mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 002D2822 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 002D2826 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D2829 mov eax, [eax+0x0C]
    c.xmm[2] = c.xmm[1];  // 002D282C movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D282F maxps xmm1, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D2832 minps xmm2, xmm0
    W32(c.esp + 0x24u, c.ecx);  // 002D2835 mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002D2839 mov ecx, [ebp+0x14]
    M128(c.esp + 0xC0u) = c.xmm[0];  // 002D283C movaps [esp+0xC0], xmm0
    M128(c.esp + 0x60u) = c.xmm[1];  // 002D2844 movaps [esp+0x60], xmm1
    W32(c.esp + 0x28u, c.edx);  // 002D2849 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 002D284D mov [esp+0x2C], eax
    c.xmm[1] = M128(c.esp + 0x20u);  // 002D2851 movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[0]);  // 002D2856 addps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002D2859 movss xmm0, dword ptr [0x0083EB24]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D2861 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002D2865 mulps xmm0, xmm1
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002D2868 movaps [esp+0xA0], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002D2870 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx, c.xmm[0].u[0]);  // 002D2878 movss [ecx], xmm0
    c.ecx = R32(0x95F4FCu);  // 002D287C mov ecx, [0x0095F4FC]
    c.edx = R32(c.ecx + 0xCu);  // 002D2882 mov edx, [ecx+0x0C]
    SetLow8(c.eax, 0u);  // 002D2885 xor al, al
    ua = c.edx;
    M128(c.esp + 0x80u) = c.xmm[2];  // 002D2889 movaps [esp+0x80], xmm2
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 002D2891 mov byte ptr [esp+0x1B], al
    W32(c.esp + 0x3Cu, 0x0u);  // 002D2895 mov dword ptr [esp+0x3C], 0x00
    if (int32_t(ua) <= 0) goto loc_002D2B43;  // 002D289D jle 0x002D2B43
    W32(c.esp + 0x1Cu, 0x10u);  // 002D28A3 mov dword ptr [esp+0x1C], 0x10
    goto loc_002D28B5;  // 002D28AB jmp 0x002D28B5
loc_002D28AD:
    c.xmm[2] = M128(c.esp + 0x80u);  // 002D28AD movaps xmm2, [esp+0x80]
loc_002D28B5:
    c.edx = R32(c.esp + 0x1Cu);  // 002D28B5 mov edx, [esp+0x1C]
    c.esi = R32(c.edx + c.ecx * 1);  // 002D28B9 mov esi, [edx+ecx*1]
    c.xmm[0] = M128(c.esi + 0x50u);  // 002D28BC movaps xmm0, [esi+0x50]
    SubPs(c.xmm[2], c.xmm[0]);  // 002D28C0 subps xmm2, xmm0
    c.xmm[0] = M128(c.esi + 0x40u);  // 002D28C3 movaps xmm0, [esi+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D28C7 subps xmm0, [esp+0x60]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D28CC maxps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D28CF cmpps xmm0, [0x0082E3C0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D28D7 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002D28DA and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0x54u, c.esi);  // 002D28DF mov [esp+0x54], esi
    if (ua != ub) goto loc_002D2B1A;  // 002D28E3 jnz 0x002D2B1A
    c.ecx = c.esp + 0x5Cu;  // 002D28E9 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 002D28ED push ecx
    c.edx = c.esp + 0xD4u;  // 002D28EE lea edx, [esp+0xD4]
    Push(c, c.edx);  // 002D28F5 push edx
    c.eax = c.esp + 0xA8u;  // 002D28F6 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 002D28FD push eax
    c.ecx = c.esi;  // 002D28FE mov ecx, esi
    CallAt(c, 0x000B15C0, 0x002D2905);  // 002D2900 call 0x000B15C0
    c.ecx = R32(c.eax);  // 002D2905 mov ecx, [eax]
    c.ebx = 0u;  // 002D2907 xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x58u, c.eax);  // 002D290B mov [esp+0x58], eax
    W32(c.esp + 0x50u, c.ecx);  // 002D290F mov [esp+0x50], ecx
    W32(c.esp + 0x38u, c.ebx);  // 002D2913 mov [esp+0x38], ebx
    if (int32_t(ua) <= 0) goto loc_002D2B1A;  // 002D2917 jle 0x002D2B1A
    goto loc_002D2923;  // 002D291D jmp 0x002D2923
loc_002D291F:
    c.eax = R32(c.esp + 0x58u);  // 002D291F mov eax, [esp+0x58]
loc_002D2923:
    c.ecx = R32(c.eax + 0x4u);  // 002D2923 mov ecx, [eax+0x04]
    c.edi = uint32_t(R16(c.ecx + c.ebx * 2));  // 002D2926 movzx edi, word ptr [ecx+ebx*2]
    c.eax = R32(c.esi + 0x30u);  // 002D292A mov eax, [esi+0x30]
    if (int32_t(c.edi) < int32_t(c.eax)) {  // 002D292F jnl 0x002D293C
        c.eax = R32(c.esi + 0x34u);  // 002D2931 mov eax, [esi+0x34]
        c.edi = c.edi + c.edi * 4;  // 002D2934 lea edi, [edi+edi*4]
        c.edi = c.edi << 4u;  // 002D2937 shl edi, 0x04
        goto loc_002D2944;  // 002D293A jmp 0x002D2944
    }
    c.edi = c.edi - c.eax;  // 002D293C sub edi, eax
    c.eax = R32(c.esi + 0x3Cu);  // 002D293E mov eax, [esi+0x3C]
    c.edi = c.edi << 6u;  // 002D2941 shl edi, 0x06
loc_002D2944:
    c.edx = R32(c.edi + c.eax * 1);  // 002D2944 mov edx, [edi+eax*1]
    c.edi = c.edi + c.eax;  // 002D2947 add edi, eax
    c.ecx = c.edi;  // 002D2949 mov ecx, edi
    CallAt(c, R32(c.edx + 0x20u), 0x002D294E);  // 002D294B call [edx+0x20]
    if (c.eax == 0x9u) goto loc_002D2B09;  // 002D2951 jz 0x002D2B09
    c.eax = R32(c.edi + 0x20u);  // 002D2957 mov eax, [edi+0x20]
    c.ecx = R32(c.edi + 0x24u);  // 002D295A mov ecx, [edi+0x24]
    c.edx = R32(c.edi + 0x28u);  // 002D295D mov edx, [edi+0x28]
    c.xmm[1] = M128(c.edi + 0x20u);  // 002D2960 movaps xmm1, [edi+0x20]
    c.xmm[0] = M128(c.edi + 0x10u);  // 002D2964 movaps xmm0, [edi+0x10]
    W32(c.esp + 0x20u, c.eax);  // 002D2968 mov [esp+0x20], eax
    c.eax = R32(c.edi + 0x2Cu);  // 002D296C mov eax, [edi+0x2C]
    W32(c.esp + 0x24u, c.ecx);  // 002D296F mov [esp+0x24], ecx
    c.ecx = R32(c.edi + 0x10u);  // 002D2973 mov ecx, [edi+0x10]
    W32(c.esp + 0x28u, c.edx);  // 002D2976 mov [esp+0x28], edx
    c.edx = R32(c.edi + 0x14u);  // 002D297A mov edx, [edi+0x14]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D297D subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D2980 subps xmm0, [esp+0x60]
    W32(c.esp + 0x2Cu, c.eax);  // 002D2985 mov [esp+0x2C], eax
    c.eax = R32(c.edi + 0x18u);  // 002D2989 mov eax, [edi+0x18]
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D298C movaps xmm2, [esp+0x20]
    W32(c.esp + 0x40u, c.ecx);  // 002D2991 mov [esp+0x40], ecx
    c.ecx = R32(c.edi + 0x1Cu);  // 002D2995 mov ecx, [edi+0x1C]
    W32(c.esp + 0x44u, c.edx);  // 002D2998 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 002D299C mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 002D29A0 mov [esp+0x4C], ecx
    c.xmm[1] = M128(c.esp + 0x40u);  // 002D29A4 movaps xmm1, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[2]);  // 002D29A9 addps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x80u);  // 002D29AC movaps xmm2, [esp+0x80]
    SubPs(c.xmm[2], c.xmm[1]);  // 002D29B4 subps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D29B7 maxps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D29BA cmpps xmm0, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D29C2 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002D29C5 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_002D2B09;  // 002D29CB jnz 0x002D2B09
    c.eax = R32(c.ebp + 0x8u);  // 002D29D1 mov eax, [ebp+0x08]
    c.xmm[0] = M128(c.eax);  // 002D29D4 movaps xmm0, [eax]
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x40u)));  // 002D29D7 mov ax, word ptr [edi+0x40]
    c.xmm[1] = M128(c.esp + 0xC0u);  // 002D29DB movaps xmm1, [esp+0xC0]
    c.ecx = 0u;  // 002D29E3 xor ecx, ecx
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002D29E5 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002D29EC mov word ptr [0x0090A024], cx
    c.ecx = c.esp + 0x70u;  // 002D29F3 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 002D29F7 push ecx
    c.xmm[2] = c.xmm[0];  // 002D29F8 movaps xmm2, xmm0
    c.edx = c.esp + 0x94u;  // 002D29FB lea edx, [esp+0x94]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002D2A02 minps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D2A05 maxps xmm0, xmm1
    Push(c, c.edx);  // 002D2A08 push edx
    c.ecx = c.edi;  // 002D2A09 mov ecx, edi
    M128(c.esp + 0x98u) = c.xmm[2];  // 002D2A0B movaps [esp+0x98], xmm2
    M128(c.esp + 0x78u) = c.xmm[0];  // 002D2A13 movaps [esp+0x78], xmm0
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002D2A18 mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 002D2A1E mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002D2A2C);  // 002D2A27 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002D2B09;  // 002D2A30 jz 0x002D2B09
loc_002D2A36:
    c.ebx = R32(c.edi + 0x34u);  // 002D2A36 mov ebx, [edi+0x34]
    c.esi = (c.eax & 0xFFFF);  // 002D2A39 movzx esi, ax
    c.eax = R32(c.edi + 0x3Cu);  // 002D2A3C mov eax, [edi+0x3C]
    c.edx = R32(c.eax + c.esi * 4);  // 002D2A3F mov edx, [eax+esi*4]
    c.ecx = c.edx;  // 002D2A42 mov ecx, edx
    c.eax = c.edx;  // 002D2A44 mov eax, edx
    c.ecx = c.ecx >> 6u;  // 002D2A46 shr ecx, 0x06
    c.edx = c.edx >> 12u;  // 002D2A49 shr edx, 0x0C
    c.eax = c.eax & 0x3Fu;  // 002D2A4C and eax, 0x3F
    c.ecx = c.ecx & 0x3Fu;  // 002D2A4F and ecx, 0x3F
    c.edx = c.edx & 0x3Fu;  // 002D2A52 and edx, 0x3F
    c.eax = c.eax << 4u;  // 002D2A55 shl eax, 0x04
    c.ecx = c.ecx << 4u;  // 002D2A58 shl ecx, 0x04
    c.edx = c.edx << 4u;  // 002D2A5B shl edx, 0x04
    c.eax = c.eax + c.ebx;  // 002D2A5E add eax, ebx
    c.ecx = c.ecx + c.ebx;  // 002D2A60 add ecx, ebx
    c.edx = c.edx + c.ebx;  // 002D2A62 add edx, ebx
    c.ebx = R32(c.edi + 0x44u);  // 002D2A64 mov ebx, [edi+0x44]
    c.esi = c.esi << 4u;  // 002D2A67 shl esi, 0x04
    c.xmm[0] = M128(c.esi + c.ebx);  // 002D2A6A movaps xmm0, [esi+ebx*1]
    c.esi = c.esi + c.ebx;  // 002D2A6E add esi, ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002D2A70 mov ebx, [ebp+0x0C]
    c.xmm[1] = M128(c.ebx);  // 002D2A73 movaps xmm1, [ebx]
    MulPs(c.xmm[0], c.xmm[1]);  // 002D2A76 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002D2A79 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D2A7C movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D2A7F shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D2A83 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D2A87 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D2A8B addss xmm0, xmm1
    M128(c.esp + 0xB0u) = c.xmm[0];  // 002D2A8F movaps [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002D2A97 movss xmm0, dword ptr [esp+0xB0]
    if (c.xmm[0].f[0] >= F(0x83EAFCu)) goto loc_002D2AE3;  // 002D2AA7 jnb 0x002D2AE3
    c.ebx = R32(c.ebp + 0x14u);  // 002D2AA9 mov ebx, [ebp+0x14]
    Push(c, c.ebx);  // 002D2AAC push ebx
    c.ebx = R32(c.ebx);  // 002D2AAD mov ebx, [ebx]
    Push(c, c.ebx);  // 002D2AAF push ebx
    Push(c, c.edx);  // 002D2AB0 push edx
    c.edx = R32(c.ebp + 0xCu);  // 002D2AB1 mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 002D2AB4 push edx
    c.edx = R32(c.ebp + 0x8u);  // 002D2AB5 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 002D2AB8 push edx
    CallAt(c, 0x002CAF70, 0x002D2ABE);  // 002D2AB9 call 0x002CAF70
    c.esp = c.esp + 0x14u;  // 002D2ABE add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_002D2AE3;  // 002D2AC3 jz 0x002D2AE3
    c.ecx = R32(c.esi);  // 002D2AC5 mov ecx, [esi]
    c.eax = R32(c.ebp + 0x10u);  // 002D2AC7 mov eax, [ebp+0x10]
    W32(c.eax, c.ecx);  // 002D2ACA mov [eax], ecx
    c.edx = R32(c.esi + 0x4u);  // 002D2ACC mov edx, [esi+0x04]
    W32(c.eax + 0x4u, c.edx);  // 002D2ACF mov [eax+0x04], edx
    c.ecx = R32(c.esi + 0x8u);  // 002D2AD2 mov ecx, [esi+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 002D2AD5 mov [eax+0x08], ecx
    c.edx = R32(c.esi + 0xCu);  // 002D2AD8 mov edx, [esi+0x0C]
    W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 002D2ADB mov byte ptr [esp+0x1B], 0x01
    W32(c.eax + 0xCu, c.edx);  // 002D2AE0 mov [eax+0x0C], edx
loc_002D2AE3:
    c.eax = c.esp + 0x70u;  // 002D2AE3 lea eax, [esp+0x70]
    Push(c, c.eax);  // 002D2AE7 push eax
    c.ecx = c.esp + 0x94u;  // 002D2AE8 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 002D2AEF push ecx
    c.ecx = c.edi;  // 002D2AF0 mov ecx, edi
    CallAt(c, 0x0001BF40, 0x002D2AF7);  // 002D2AF2 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002D2A36;  // 002D2AFB jnz 0x002D2A36
    c.esi = R32(c.esp + 0x54u);  // 002D2B01 mov esi, [esp+0x54]
    c.ebx = R32(c.esp + 0x38u);  // 002D2B05 mov ebx, [esp+0x38]
loc_002D2B09:
    c.eax = R32(c.esp + 0x50u);  // 002D2B09 mov eax, [esp+0x50]
    c.ebx = c.ebx + 1u;  // 002D2B0D inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x38u, c.ebx);  // 002D2B10 mov [esp+0x38], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D291F;  // 002D2B14 jl 0x002D291F
loc_002D2B1A:
    c.eax = R32(c.esp + 0x3Cu);  // 002D2B1A mov eax, [esp+0x3C]
    c.esi = R32(c.esp + 0x1Cu);  // 002D2B1E mov esi, [esp+0x1C]
    c.ecx = R32(0x95F4FCu);  // 002D2B22 mov ecx, [0x0095F4FC]
    c.edx = R32(c.ecx + 0xCu);  // 002D2B28 mov edx, [ecx+0x0C]
    c.eax = c.eax + 1u;  // 002D2B2B inc eax
    c.esi = c.esi + 0x4u;  // 002D2B2C add esi, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x3Cu, c.eax);  // 002D2B31 mov [esp+0x3C], eax
    W32(c.esp + 0x1Cu, c.esi);  // 002D2B35 mov [esp+0x1C], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D28AD;  // 002D2B39 jl 0x002D28AD
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 002D2B3F mov al, byte ptr [esp+0x1B]
loc_002D2B43:
    c.edi = Pop(c);  // 002D2B43 pop edi
    c.esi = Pop(c);  // 002D2B44 pop esi
    c.ebx = Pop(c);  // 002D2B45 pop ebx
    c.esp = c.ebp;  // 002D2B46 mov esp, ebp
    c.ebp = Pop(c);  // 002D2B48 pop ebp
    return Ret(c);  // 002D2B49 ret
}

// CM_RayHitCandidates (002D3360)
// CM_RayHitCandidates: the hit test behind CM_RayTraceCandidates: a segment (a2 start, a3 end) not shorter than
// 0x0082e6a0 squared, first through the listed brushes (a1 +0x800, count +0x804) by 0x002cbca0 with the trace work
// (ecx): a hit writes the point at the work's fraction, its plane (+0x110), and the brush's surface flags and
// contents (+4, +8) to a4..a6; then the listed mesh triangles (a0 +0x1000: mesh and triangle pairs, count +0x1004):
// one whose plane the start is in front of (above 0x0083ed50) and the end not (at most 0x0082e6a0), its crossing
// nearer than the end and inside its three edges (as in CM_SegmentHitsMeshTriangle) writes its point, plane and
// the mesh's flags and contents. al 1 after any hit (the rest of eax the triangle count)
void CM_RayHitCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D3360 push ebp
    c.ebp = c.esp;  // 002D3361 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D3363 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 002D3366 sub esp, 0xB4
    c.eax = R32(c.ebp + 0x14u);  // 002D336C mov eax, [ebp+0x14]
    c.xmm[0] = M128(c.eax);  // 002D336F movaps xmm0, [eax]
    Push(c, c.ebx);  // 002D3372 push ebx
    Push(c, c.esi);  // 002D3373 push esi
    Push(c, c.edi);  // 002D3374 push edi
    c.edi = R32(c.ebp + 0x10u);  // 002D3375 mov edi, [ebp+0x10]
    c.xmm[1] = M128(c.edi);  // 002D3378 movaps xmm1, [edi]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D337B subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D337E mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D3381 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D3384 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 002D3388 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D338B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D338F addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D3393 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E6A0u);  // 002D3397 movaps xmm1, [0x0082E6A0]
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D339E movaps [esp+0x40], xmm0
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002D33A3 cmpss xmm1, xmm0, 0x02
    c.ebx = c.ecx;  // 002D33A8 mov ebx, ecx
    M128(c.esp + 0x90u) = c.xmm[0];  // 002D33AA movaps [esp+0x90], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002D33B2 movss [esp+0x40], xmm1
    c.xmm[0] = M128(c.esp + 0x40u);  // 002D33B8 movaps xmm0, [esp+0x40]
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D33BD movmskps ecx, xmm0
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 002D33C0 xor cl, 0xFF
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002D33C6 jz 0x002D33D1
        SetLow8(c.eax, 0u);  // 002D33C8 xor al, al
        c.edi = Pop(c);  // 002D33CA pop edi
        c.esi = Pop(c);  // 002D33CB pop esi
        c.ebx = Pop(c);  // 002D33CC pop ebx
        c.esp = c.ebp;  // 002D33CD mov esp, ebp
        c.ebp = Pop(c);  // 002D33CF pop ebp
        return Ret(c);  // 002D33D0 ret
    }
    c.edx = R32(c.ebp + 0xCu);  // 002D33D1 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx + 0x804u);  // 002D33D4 mov eax, [edx+0x804]
    ua = c.eax;
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 002D33DC mov byte ptr [esp+0x17], 0x00
    W32(c.esp + 0x1Cu, c.eax);  // 002D33E1 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, 0x0u);  // 002D33E5 mov dword ptr [esp+0x18], 0x00
    if (int32_t(ua) <= 0) goto loc_002D34A4;  // 002D33ED jle 0x002D34A4
loc_002D33F3:
    c.eax = R32(c.ebp + 0xCu);  // 002D33F3 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + 0x800u);  // 002D33F6 mov ecx, [eax+0x800]
    c.edx = R32(c.esp + 0x18u);  // 002D33FC mov edx, [esp+0x18]
    c.esi = R32(c.ecx + c.edx * 4);  // 002D3400 mov esi, [ecx+edx*4]
    Push(c, c.esi);  // 002D3403 push esi
    c.eax = c.ebx;  // 002D3404 mov eax, ebx
    CallAt(c, 0x002CBCA0, 0x002D340B);  // 002D3406 call 0x002CBCA0
    c.esp = c.esp + 0x4u;  // 002D340B add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 002D3410 jz 0x002D348F
        c.ecx = R32(c.ebp + 0x18u);  // 002D3412 mov ecx, [ebp+0x18]
        c.ecx = c.ecx + 0x10u;  // 002D3415 add ecx, 0x10
        c.eax = c.ebx + 0x110u;  // 002D3418 lea eax, [ebx+0x110]
        c.edx = R32(c.eax);  // 002D341E mov edx, [eax]
        W32(c.ecx, c.edx);  // 002D3420 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 002D3422 mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002D3425 mov [ecx+0x04], edx
        c.edx = R32(c.eax + 0x8u);  // 002D3428 mov edx, [eax+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 002D342B mov [ecx+0x08], edx
        c.eax = R32(c.eax + 0xCu);  // 002D342E mov eax, [eax+0x0C]
        W32(c.ecx + 0xCu, c.eax);  // 002D3431 mov [ecx+0x0C], eax
        c.ecx = R32(c.ebp + 0x14u);  // 002D3434 mov ecx, [ebp+0x14]
        c.xmm[1] = M128(c.ecx);  // 002D3437 movaps xmm1, [ecx]
        c.xmm[0] = M128(c.edi);  // 002D343A movaps xmm0, [edi]
        c.edx = c.edi;  // 002D343D mov edx, edi
        c.eax = R32(c.edx);  // 002D343F mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 002D3441 mov ecx, [edx+0x04]
        W32(c.esp + 0x20u, c.eax);  // 002D3444 mov [esp+0x20], eax
        c.eax = R32(c.edx + 0x8u);  // 002D3448 mov eax, [edx+0x08]
        SubPs(c.xmm[1], c.xmm[0]);  // 002D344B subps xmm1, xmm0
        LoadSS(c, 0, R32(c.ebx + 0x120u));  // 002D344E movss xmm0, dword ptr [ebx+0x120]
        W32(c.esp + 0x24u, c.ecx);  // 002D3456 mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0xCu);  // 002D345A mov ecx, [edx+0x0C]
        c.edx = R32(c.ebp + 0x18u);  // 002D345D mov edx, [ebp+0x18]
        W32(c.esp + 0x28u, c.eax);  // 002D3460 mov [esp+0x28], eax
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D3464 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[0], c.xmm[1]);  // 002D3468 mulps xmm0, xmm1
        W32(c.esp + 0x2Cu, c.ecx);  // 002D346B mov [esp+0x2C], ecx
        c.xmm[1] = M128(c.esp + 0x20u);  // 002D346F movaps xmm1, [esp+0x20]
        c.ecx = R32(c.ebp + 0x1Cu);  // 002D3474 mov ecx, [ebp+0x1C]
        AddPs(c.xmm[1], c.xmm[0]);  // 002D3477 addps xmm1, xmm0
        M128(c.edx) = c.xmm[1];  // 002D347A movups [edx], xmm1
        c.eax = R32(c.esi + 0x4u);  // 002D347D mov eax, [esi+0x04]
        W32(c.ecx, c.eax);  // 002D3480 mov [ecx], eax
        c.edx = R32(c.esi + 0x8u);  // 002D3482 mov edx, [esi+0x08]
        c.eax = R32(c.ebp + 0x20u);  // 002D3485 mov eax, [ebp+0x20]
        W32(c.eax, c.edx);  // 002D3488 mov [eax], edx
        W8(c.esp + 0x17u, uint8_t(0x1u));  // 002D348A mov byte ptr [esp+0x17], 0x01
    }
    c.eax = R32(c.esp + 0x18u);  // 002D348F mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 002D3493 mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 002D3497 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 002D349A mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002D33F3;  // 002D349E jl 0x002D33F3
loc_002D34A4:
    c.ecx = R32(c.ebp + 0x8u);  // 002D34A4 mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x1004u);  // 002D34A7 mov eax, [ecx+0x1004]
    c.ecx = 0u;  // 002D34AD xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 002D34B1 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.ecx);  // 002D34B5 mov [esp+0x18], ecx
    if (int32_t(ua) <= 0) goto loc_002D37DF;  // 002D34B9 jle 0x002D37DF
loc_002D34C0:
    c.edx = R32(c.ebp + 0x8u);  // 002D34C0 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x1000u);  // 002D34C3 mov eax, [edx+0x1000]
    c.esi = R32(c.eax + c.ecx * 8);  // 002D34C9 mov esi, [eax+ecx*8]
    c.edx = c.eax + c.ecx * 8;  // 002D34CC lea edx, [eax+ecx*8]
    c.eax = R32(c.edx + 0x4u);  // 002D34CF mov eax, [edx+0x04]
    c.ecx = R32(c.esi + 0x44u);  // 002D34D2 mov ecx, [esi+0x44]
    c.xmm[1] = M128(c.edi);  // 002D34D5 movaps xmm1, [edi]
    W32(c.esp + 0x3Cu, c.eax);  // 002D34D8 mov [esp+0x3C], eax
    c.eax = c.eax << 4u;  // 002D34DC shl eax, 0x04
    c.ecx = c.ecx + c.eax;  // 002D34DF add ecx, eax
    c.eax = c.ecx;  // 002D34E1 mov eax, ecx
    c.ebx = R32(c.eax);  // 002D34E3 mov ebx, [eax]
    W32(c.esp + 0x70u, c.ebx);  // 002D34E5 mov [esp+0x70], ebx
    c.ebx = R32(c.eax + 0x4u);  // 002D34E9 mov ebx, [eax+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 002D34EC mov [esp+0x74], ebx
    c.ebx = R32(c.eax + 0x8u);  // 002D34F0 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D34F3 mov eax, [eax+0x0C]
    W32(c.esp + 0x7Cu, c.eax);  // 002D34F6 mov [esp+0x7C], eax
    c.eax = R32(c.ebp + 0x14u);  // 002D34FA mov eax, [ebp+0x14]
    W32(c.esp + 0x78u, c.ebx);  // 002D34FD mov [esp+0x78], ebx
    c.xmm[5] = M128(c.esp + 0x70u);  // 002D3501 movaps xmm5, [esp+0x70]
    c.xmm[0] = c.xmm[5];  // 002D3506 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 002D3509 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002D350C movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D350F movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D3512 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D3516 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D351A addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D351E addss xmm0, xmm3
    c.xmm[3] = M128(c.eax);  // 002D3522 movaps xmm3, [eax]
    c.xmm[2] = c.xmm[5];  // 002D3525 movaps xmm2, xmm5
    ShufPs(c.xmm[2], c.xmm[5], 0xFFu);  // 002D3528 shufps xmm2, xmm5, 0xFF
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D352C addss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002D3530 movaps xmm4, xmm0
    c.xmm[0] = c.xmm[5];  // 002D3533 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[3]);  // 002D3536 mulps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 002D3539 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[0];  // 002D353C movaps xmm7, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 002D353F shufps xmm6, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002D3543 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002D3547 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002D354B addss xmm0, xmm6
    M128(c.esp + 0xA0u) = c.xmm[4];  // 002D354F movaps [esp+0xA0], xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D3557 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0xA0u));  // 002D355B movss xmm2, dword ptr [esp+0xA0]
    if (!(c.xmm[2].f[0] > F(0x83ED50u))) goto loc_002D37CA;  // 002D356B jbe 0x002D37CA
    c.xmm[2] = M128(0x82E6A0u);  // 002D3571 movaps xmm2, [0x0082E6A0]
    c.xmm[6] = c.xmm[0];  // 002D3578 movaps xmm6, xmm0
    M128(c.esp + 0x80u) = c.xmm[2];  // 002D357B movaps [esp+0x80], xmm2
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[2].f[0], 2); }  // 002D3583 cmpss xmm6, xmm2, 0x02
    W32(c.esp + 0x80u, c.xmm[6].u[0]);  // 002D3588 movss [esp+0x80], xmm6
    c.xmm[2] = M128(c.esp + 0x80u);  // 002D3591 movaps xmm2, [esp+0x80]
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D3599 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_002D37CA;  // 002D359E jz 0x002D37CA
    c.xmm[2] = c.xmm[0];  // 002D35A4 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002D35A7 subss xmm2, xmm4
    c.xmm[6] = c.xmm[4];  // 002D35AB movaps xmm6, xmm4
    ShufPs(c.xmm[6], c.xmm[4], 0x00u);  // 002D35AE shufps xmm6, xmm4, 0x00
    c.xmm[4] = c.xmm[0];  // 002D35B2 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 002D35B5 shufps xmm4, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 002D35B9 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[4]);  // 002D35BC mulps xmm0, xmm4
    MulPs(c.xmm[3], c.xmm[6]);  // 002D35BF mulps xmm3, xmm6
    SubPs(c.xmm[0], c.xmm[3]);  // 002D35C2 subps xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 002D35C5 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x00u);  // 002D35C8 shufps xmm3, xmm2, 0x00
    DivPs(c.xmm[0], c.xmm[3]);  // 002D35CC divps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002D35CF movaps xmm3, xmm0
    SubPs(c.xmm[1], c.xmm[3]);  // 002D35D2 subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002D35D5 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002D35D8 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D35DB movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D35DE movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D35E1 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D35E5 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D35E9 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D35ED addss xmm0, xmm1
    M128(c.esp + 0xB0u) = c.xmm[0];  // 002D35F1 movaps [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 002D35F9 movss xmm0, dword ptr [esp+0x90]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xB0u);
    M128(c.esp + 0x40u) = c.xmm[3];  // 002D360A movaps [esp+0x40], xmm3
    if (!(fa > fb)) goto loc_002D37CA;  // 002D360F jbe 0x002D37CA
    c.eax = R32(c.esi + 0x3Cu);  // 002D3615 mov eax, [esi+0x3C]
    c.edi = R32(c.esp + 0x3Cu);  // 002D3618 mov edi, [esp+0x3C]
    c.eax = R32(c.eax + c.edi * 4);  // 002D361C mov eax, [eax+edi*4]
    c.esi = R32(c.esi + 0x34u);  // 002D361F mov esi, [esi+0x34]
    c.edi = c.eax;  // 002D3622 mov edi, eax
    c.edi = c.edi & 0x3Fu;  // 002D3624 and edi, 0x3F
    c.edi = c.edi << 4u;  // 002D3627 shl edi, 0x04
    c.edi = c.edi + c.esi;  // 002D362A add edi, esi
    c.ebx = R32(c.edi);  // 002D362C mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 002D362E mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002D3632 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002D3635 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002D3639 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002D363C mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 002D363F mov [esp+0x2C], edi
    c.edi = c.eax;  // 002D3643 mov edi, eax
    c.edi = c.edi >> 6u;  // 002D3645 shr edi, 0x06
    c.edi = c.edi & 0x3Fu;  // 002D3648 and edi, 0x3F
    c.edi = c.edi << 4u;  // 002D364B shl edi, 0x04
    c.edi = c.edi + c.esi;  // 002D364E add edi, esi
    W32(c.esp + 0x28u, c.ebx);  // 002D3650 mov [esp+0x28], ebx
    c.ebx = R32(c.edi);  // 002D3654 mov ebx, [edi]
    c.xmm[0] = M128(c.esp + 0x20u);  // 002D3656 movaps xmm0, [esp+0x20]
    c.eax = c.eax >> 12u;  // 002D365B shr eax, 0x0C
    W32(c.esp + 0x50u, c.ebx);  // 002D365E mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002D3662 mov ebx, [edi+0x04]
    c.eax = c.eax & 0x3Fu;  // 002D3665 and eax, 0x3F
    W32(c.esp + 0x54u, c.ebx);  // 002D3668 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002D366C mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002D366F mov edi, [edi+0x0C]
    c.eax = c.eax << 4u;  // 002D3672 shl eax, 0x04
    c.eax = c.eax + c.esi;  // 002D3675 add eax, esi
    c.esi = R32(c.eax);  // 002D3677 mov esi, [eax]
    W32(c.esp + 0x58u, c.ebx);  // 002D3679 mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.edi);  // 002D367D mov [esp+0x5C], edi
    c.xmm[2] = M128(c.esp + 0x50u);  // 002D3681 movaps xmm2, [esp+0x50]
    SubPs(c.xmm[0], c.xmm[2]);  // 002D3686 subps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002D3689 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xC9u);  // 002D368C shufps xmm4, xmm0, 0xC9
    c.xmm[1] = c.xmm[3];  // 002D3690 movaps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[2]);  // 002D3693 subps xmm1, xmm2
    MulPs(c.xmm[4], c.xmm[1]);  // 002D3696 mulps xmm4, xmm1
    c.xmm[6] = c.xmm[1];  // 002D3699 movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xC9u);  // 002D369C shufps xmm6, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[6]);  // 002D36A0 mulps xmm0, xmm6
    SubPs(c.xmm[0], c.xmm[4]);  // 002D36A3 subps xmm0, xmm4
    W32(c.esp + 0x60u, c.esi);  // 002D36A6 mov [esp+0x60], esi
    c.esi = R32(c.eax + 0x4u);  // 002D36AA mov esi, [eax+0x04]
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 002D36AD shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[5]);  // 002D36B1 mulps xmm0, xmm5
    W32(c.esp + 0x64u, c.esi);  // 002D36B4 mov [esp+0x64], esi
    c.esi = R32(c.eax + 0x8u);  // 002D36B8 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002D36BB mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 002D36BE movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D36C1 shufps xmm1, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D36C5 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D36C8 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D36CC addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D36D0 addss xmm0, xmm1
    W32(c.esp + 0x68u, c.esi);  // 002D36D4 mov [esp+0x68], esi
    W32(c.esp + 0x6Cu, c.eax);  // 002D36D8 mov [esp+0x6C], eax
    c.xmm[4] = M128(c.esp + 0x60u);  // 002D36DC movaps xmm4, [esp+0x60]
    SubPs(c.xmm[2], c.xmm[4]);  // 002D36E1 subps xmm2, xmm4
    c.xmm[6] = c.xmm[2];  // 002D36E4 movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0xC9u);  // 002D36E7 shufps xmm6, xmm2, 0xC9
    c.xmm[1] = c.xmm[3];  // 002D36EB movaps xmm1, xmm3
    SubPs(c.xmm[1], c.xmm[4]);  // 002D36EE subps xmm1, xmm4
    c.xmm[7] = c.xmm[1];  // 002D36F1 movaps xmm7, xmm1
    MulPs(c.xmm[6], c.xmm[1]);  // 002D36F4 mulps xmm6, xmm1
    ShufPs(c.xmm[7], c.xmm[1], 0xC9u);  // 002D36F7 shufps xmm7, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[7]);  // 002D36FB mulps xmm2, xmm7
    c.xmm[1] = c.xmm[2];  // 002D36FE movaps xmm1, xmm2
    SubPs(c.xmm[1], c.xmm[6]);  // 002D3701 subps xmm1, xmm6
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 002D3704 shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[5]);  // 002D3708 mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 002D370B movaps xmm2, xmm1
    c.xmm[6] = c.xmm[1];  // 002D370E movaps xmm6, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 002D3711 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 002D3715 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002D3719 addss xmm1, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D371D addss xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D3721 movaps xmm2, [esp+0x20]
    SubPs(c.xmm[3], c.xmm[2]);  // 002D3726 subps xmm3, xmm2
    SubPs(c.xmm[4], c.xmm[2]);  // 002D3729 subps xmm4, xmm2
    c.xmm[2] = c.xmm[4];  // 002D372C movaps xmm2, xmm4
    ShufPs(c.xmm[4], c.xmm[2], 0xC9u);  // 002D372F shufps xmm4, xmm2, 0xC9
    MulPs(c.xmm[4], c.xmm[3]);  // 002D3733 mulps xmm4, xmm3
    c.xmm[6] = c.xmm[3];  // 002D3736 movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0xC9u);  // 002D3739 shufps xmm6, xmm3, 0xC9
    MulPs(c.xmm[2], c.xmm[6]);  // 002D373D mulps xmm2, xmm6
    SubPs(c.xmm[2], c.xmm[4]);  // 002D3740 subps xmm2, xmm4
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 002D3743 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[5]);  // 002D3747 mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 002D374A movaps xmm3, xmm2
    c.xmm[4] = c.xmm[2];  // 002D374D movaps xmm4, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 002D3750 shufps xmm3, xmm2, 0xAA
    ShufPs(c.xmm[4], c.xmm[2], 0x55u);  // 002D3754 shufps xmm4, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002D3758 addss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D375C addss xmm2, xmm3
    ShufPs(c.xmm[2], c.xmm[1], 0x00u);  // 002D3760 shufps xmm2, xmm1, 0x00
    ShufPs(c.xmm[2], c.xmm[0], 0x08u);  // 002D3764 shufps xmm2, xmm0, 0x08
    { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002D3768 cmpps xmm2, [0x0082E680], 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002D3770 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x7u) == 0) {  // 002D3775 jnz 0x002D37C7
        c.edi = R32(c.ecx);  // 002D3777 mov edi, [ecx]
        c.eax = R32(c.ebp + 0x18u);  // 002D3779 mov eax, [ebp+0x18]
        c.esi = c.eax + 0x10u;  // 002D377C lea esi, [eax+0x10]
        W32(c.esi, c.edi);  // 002D377F mov [esi], edi
        c.edi = R32(c.ecx + 0x4u);  // 002D3781 mov edi, [ecx+0x04]
        W32(c.esi + 0x4u, c.edi);  // 002D3784 mov [esi+0x04], edi
        c.edi = R32(c.ecx + 0x8u);  // 002D3787 mov edi, [ecx+0x08]
        W32(c.esi + 0x8u, c.edi);  // 002D378A mov [esi+0x08], edi
        c.ecx = R32(c.ecx + 0xCu);  // 002D378D mov ecx, [ecx+0x0C]
        W32(c.esi + 0xCu, c.ecx);  // 002D3790 mov [esi+0x0C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 002D3793 mov ecx, [esp+0x40]
        W32(c.eax, c.ecx);  // 002D3797 mov [eax], ecx
        c.ecx = R32(c.esp + 0x44u);  // 002D3799 mov ecx, [esp+0x44]
        W32(c.eax + 0x4u, c.ecx);  // 002D379D mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x48u);  // 002D37A0 mov ecx, [esp+0x48]
        W32(c.eax + 0x8u, c.ecx);  // 002D37A4 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 002D37A7 mov ecx, [esp+0x4C]
        W32(c.eax + 0xCu, c.ecx);  // 002D37AB mov [eax+0x0C], ecx
        c.eax = R32(c.edx);  // 002D37AE mov eax, [edx]
        c.ecx = R32(c.eax + 0x4u);  // 002D37B0 mov ecx, [eax+0x04]
        c.eax = R32(c.ebp + 0x1Cu);  // 002D37B3 mov eax, [ebp+0x1C]
        W32(c.eax, c.ecx);  // 002D37B6 mov [eax], ecx
        c.ecx = R32(c.edx);  // 002D37B8 mov ecx, [edx]
        c.edx = R32(c.ecx + 0x8u);  // 002D37BA mov edx, [ecx+0x08]
        c.eax = R32(c.ebp + 0x20u);  // 002D37BD mov eax, [ebp+0x20]
        W32(c.eax, c.edx);  // 002D37C0 mov [eax], edx
        W8(c.esp + 0x17u, uint8_t(0x1u));  // 002D37C2 mov byte ptr [esp+0x17], 0x01
    }
    c.edi = R32(c.ebp + 0x10u);  // 002D37C7 mov edi, [ebp+0x10]
loc_002D37CA:
    c.ecx = R32(c.esp + 0x18u);  // 002D37CA mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 002D37CE mov eax, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 002D37D2 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x18u, c.ecx);  // 002D37D5 mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D34C0;  // 002D37D9 jl 0x002D34C0
loc_002D37DF:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 002D37DF mov al, byte ptr [esp+0x17]
    c.edi = Pop(c);  // 002D37E3 pop edi
    c.esi = Pop(c);  // 002D37E4 pop esi
    c.ebx = Pop(c);  // 002D37E5 pop ebx
    c.esp = c.ebp;  // 002D37E6 mov esp, ebp
    c.ebp = Pop(c);  // 002D37E8 pop ebp
    return Ret(c);  // 002D37E9 ret
}

// CM_TestCapsuleInTempBox (002D4250)
// the start test of a capsule trace against the temporary box model: the setup, then CM_TestBoxInBrush with the box
// model's arguments still on the stack
void CM_TestCapsuleInTempBox(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D4250 push ebp
    c.ebp = c.esp;  // 002D4251 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D4253 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 002D4256 sub esp, 0x3C
    LoadSS(c, 1, R32(0x83EB24u));  // 002D4259 movss xmm1, dword ptr [0x0083EB24]
    Push(c, c.edi);  // 002D4261 push edi
    c.edi = R32(0x95F504u);  // 002D4262 mov edi, [0x0095F504]
    c.eax = c.edi + 0x20u;  // 002D4268 lea eax, [edi+0x20]
    c.ecx = c.eax;  // 002D426B mov ecx, eax
    c.edx = R32(c.ecx);  // 002D426D mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002D426F mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002D4273 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002D4276 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002D427A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002D427D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002D4280 mov [esp+0x18], edx
    c.edx = R32(c.edi + 0x10u);  // 002D4284 mov edx, [edi+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002D4287 mov [esp+0x1C], ecx
    c.ecx = R32(c.edi + 0x14u);  // 002D428B mov ecx, [edi+0x14]
    c.xmm[0] = M128(c.esp + 0x10u);  // 002D428E movaps xmm0, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 002D4293 mov [esp+0x20], edx
    c.edx = R32(c.edi + 0x18u);  // 002D4297 mov edx, [edi+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 002D429A mov [esp+0x24], ecx
    c.ecx = R32(c.edi + 0x1Cu);  // 002D429E mov ecx, [edi+0x1C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D42A1 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x28u, c.edx);  // 002D42A5 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 002D42A9 mov [esp+0x2C], ecx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D42AD movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002D42B2 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002D42B5 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002D42B8 mulps xmm0, xmm1
    c.xmm[1] = M128(c.eax);  // 002D42BB movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D42BE subps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 002D42C1 movaps [esp+0x30], xmm1
    c.xmm[1] = M128(c.esi);  // 002D42C6 movaps xmm1, [esi]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D42C9 subps xmm1, xmm0
    M128(c.esi) = c.xmm[1];  // 002D42CC movaps [esi], xmm1
    c.xmm[1] = M128(c.esi + 0x10u);  // 002D42CF movaps xmm1, [esi+0x10]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D42D3 subps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002D42D6 movss xmm0, dword ptr [esp+0x38]
    M128(c.esi + 0x10u) = c.xmm[1];  // 002D42DC movaps [esi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002D42E0 movss xmm1, dword ptr [esp+0x30]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x160u, 0x1u);  // 002D42E9 mov dword ptr [esi+0x160], 0x01
    if (fa > fb) {  // 002D42F3 jbe 0x002D42F8
        c.xmm[1] = c.xmm[0];  // 002D42F5 movaps xmm1, xmm0
    }
    W32(c.esi + 0x164u, c.xmm[1].u[0]);  // 002D42F8 movss [esi+0x164], xmm1
    c.xmm[1] = X86Xmm{};  // 002D4300 xorps xmm1, xmm1
    W32(c.esi + 0x168u, c.xmm[0].u[0]);  // 002D4303 movss [esi+0x168], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 002D430B movss [esi+0x140], xmm1
    W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 002D4313 movss [esi+0x144], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x164u);  // 002D431B subss xmm0, [esi+0x164]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 002D4323 movss [esi+0x148], xmm0
    c.edx = R32(c.edi + 0x4u);  // 002D432B mov edx, [edi+0x04]
    c.eax = R32(c.edx + 0x8u);  // 002D432E mov eax, [edx+0x08]
    Push(c, c.eax);  // 002D4331 push eax
    c.ecx = c.esi + 0x40u;  // 002D4332 lea ecx, [esi+0x40]
    c.eax = c.esi + 0x50u;  // 002D4335 lea eax, [esi+0x50]
    Push(c, c.ecx);  // 002D4338 push ecx
    c.edx = 0u;  // 002D4339 xor edx, edx
    CallAt(c, 0x002CCC50, 0x002D4340);  // 002D433B call 0x002CCC50
    c.edx = R32(c.edi + 0x4u);  // 002D4340 mov edx, [edi+0x04]
    Push(c, c.edx);  // 002D4343 push edx
    c.ecx = c.esi;  // 002D4344 mov ecx, esi
    CallAt(c, 0x002CB1A0, 0x002D434B);  // 002D4346 call 0x002CB1A0
    c.esp = c.esp + 0xCu;  // 002D434B add esp, 0x0C
    c.edi = Pop(c);  // 002D434E pop edi
    c.esp = c.ebp;  // 002D434F mov esp, ebp
    c.ebp = Pop(c);  // 002D4351 pop ebp
    return Ret(c);  // 002D4352 ret
}

// CM_RayTraceCandidates (002D4A60)
// CM_RayTraceCandidates: a ray (start on the stack, end in eax) through gathered triangles and brushes: the
// 0x170-byte trace work in the game's frame (cleared, extents from 0x0082e290, the clip mask, the box around both
// ends widened by 0x0082e290), the nearest hit from 0x002d37f0's caller 0x002d3360 (point, plane, surface flags and
// contents in the frame), and when the hit's distance over the ray's length (each by rsqrtss and one Newton step, a
// zero or NaN square kept as is) is below the fraction, the fraction from the start's and end's distances to the
// plane less the epsilon 0x0083ec68. The 0x40-byte result (end position, plane, fraction, flags) copied out. eax is
// what the game leaves: the start's third word
void CM_RayTraceCandidates(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D4A60 push ebp
    c.ebp = c.esp;  // 002D4A61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D4A63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1E4u;  // 002D4A66 sub esp, 0x1E4
    Push(c, c.ebx);  // 002D4A6C push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 002D4A6D mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 002D4A70 push esi
    Push(c, c.edi);  // 002D4A71 push edi
    c.esi = c.eax;  // 002D4A72 mov esi, eax
    c.eax = 0u;  // 002D4A74 xor eax, eax
    Push(c, 0x170u);  // 002D4A76 push 0x170
    Push(c, c.eax);  // 002D4A7B push eax
    W32(c.esp + 0x1B8u, c.eax);  // 002D4A7C mov [esp+0x1B8], eax
    W32(c.esp + 0x1BCu, c.eax);  // 002D4A83 mov [esp+0x1BC], eax
    c.eax = c.esp + 0x88u;  // 002D4A8A lea eax, [esp+0x88]
    Push(c, c.eax);  // 002D4A91 push eax
    CallAt(c, 0x002971A0, 0x002D4A97);  // 002D4A92 call 0x002971A0
    LoadSS(c, 0, R32(0x83EB20u));  // 002D4A97 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = R32(c.ebp + 0x10u);  // 002D4A9F mov ecx, [ebp+0x10]
    c.edx = R32(c.ebp + 0x18u);  // 002D4AA2 mov edx, [ebp+0x18]
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 002D4AA5 movss [ecx+0x20], xmm0
    c.eax = R32(0x82E290u);  // 002D4AAA mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002D4AAF mov ecx, [0x0082E294]
    W32(c.esp + 0xCCu, c.eax);  // 002D4AB5 mov [esp+0xCC], eax
    W32(c.esp + 0xDCu, c.eax);  // 002D4ABC mov [esp+0xDC], eax
    W32(c.esp + 0x184u, c.edx);  // 002D4AC3 mov [esp+0x184], edx
    c.edx = R32(0x82E298u);  // 002D4ACA mov edx, [0x0082E298]
    W32(c.esp + 0xD0u, c.ecx);  // 002D4AD0 mov [esp+0xD0], ecx
    W32(c.esp + 0xE0u, c.ecx);  // 002D4AD7 mov [esp+0xE0], ecx
    W32(c.esp + 0xE4u, c.edx);  // 002D4ADE mov [esp+0xE4], edx
    W32(c.esp + 0xD4u, c.edx);  // 002D4AE5 mov [esp+0xD4], edx
    c.eax = c.ebx;  // 002D4AEC mov eax, ebx
    c.ecx = R32(c.eax);  // 002D4AEE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D4AF0 mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.ecx);  // 002D4AF3 mov [esp+0x8C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D4AFA mov ecx, [eax+0x08]
    c.edi = R32(0x82E29Cu);  // 002D4AFD mov edi, [0x0082E29C]
    W32(c.esp + 0x90u, c.edx);  // 002D4B03 mov [esp+0x90], edx
    c.edx = R32(c.eax + 0xCu);  // 002D4B0A mov edx, [eax+0x0C]
    W32(c.esp + 0x94u, c.ecx);  // 002D4B0D mov [esp+0x94], ecx
    c.eax = c.esi;  // 002D4B14 mov eax, esi
    c.ecx = R32(c.eax);  // 002D4B16 mov ecx, [eax]
    W32(c.esp + 0x1ACu, c.xmm[0].u[0]);  // 002D4B18 movss [esp+0x1AC], xmm0
    W32(c.esp + 0x98u, c.edx);  // 002D4B21 mov [esp+0x98], edx
    c.edx = R32(c.eax + 0x4u);  // 002D4B28 mov edx, [eax+0x04]
    c.xmm[1] = M128(c.esp + 0x8Cu);  // 002D4B2B movaps xmm1, [esp+0x8C]
    W32(c.esp + 0x9Cu, c.ecx);  // 002D4B33 mov [esp+0x9C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D4B3A mov ecx, [eax+0x08]
    W32(c.esp + 0xA0u, c.edx);  // 002D4B3D mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0xCu);  // 002D4B44 mov edx, [eax+0x0C]
    W32(c.esp + 0xA4u, c.ecx);  // 002D4B47 mov [esp+0xA4], ecx
    W32(c.esp + 0xA8u, c.edx);  // 002D4B4E mov [esp+0xA8], edx
    c.xmm[2] = M128(c.esp + 0x9Cu);  // 002D4B55 movaps xmm2, [esp+0x9C]
    c.xmm[0] = c.xmm[2];  // 002D4B5D movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 002D4B60 subps xmm0, xmm1
    M128(c.esp + 0x16Cu) = c.xmm[0];  // 002D4B63 movaps [esp+0x16C], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002D4B6B mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002D4B6E movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002D4B71 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002D4B74 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D4B78 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D4B7C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D4B80 addss xmm0, xmm3
    c.xmm[3] = M128(0x82E290u);  // 002D4B84 movaps xmm3, [0x0082E290]
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 002D4B8B movaps [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002D4B90 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 002D4B96 movss [esp+0x17C], xmm0
    c.xmm[0] = X86Xmm{};  // 002D4B9F xorps xmm0, xmm0
    W32(c.esp + 0x1F0u, c.xmm[0].u[0]);  // 002D4BA2 movss [esp+0x1F0], xmm0
    W32(c.esp + 0x1F4u, c.xmm[0].u[0]);  // 002D4BAB movss [esp+0x1F4], xmm0
    W32(c.esp + 0x1CCu, c.xmm[0].u[0]);  // 002D4BB4 movss [esp+0x1CC], xmm0
    W32(c.esp + 0x1D0u, c.xmm[0].u[0]);  // 002D4BBD movss [esp+0x1D0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xE4u));  // 002D4BC6 movss xmm0, dword ptr [esp+0xE4]
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 002D4BCF movss [esp+0x1D4], xmm0
    c.xmm[0] = c.xmm[1];  // 002D4BD8 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002D4BDB minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002D4BDE maxps xmm1, xmm2
    AddPs(c.xmm[0], c.xmm[3]);  // 002D4BE1 addps xmm0, xmm3
    AddPs(c.xmm[1], c.xmm[3]);  // 002D4BE4 addps xmm1, xmm3
    c.esp = c.esp + 0xCu;  // 002D4BE7 add esp, 0x0C
    W32(c.esp + 0xCCu, c.edi);  // 002D4BEA mov [esp+0xCC], edi
    W32(c.esp + 0xDCu, c.edi);  // 002D4BF1 mov [esp+0xDC], edi
    W32(c.esp + 0x1E0u, 0x0u);  // 002D4BF8 mov dword ptr [esp+0x1E0], 0x00
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002D4C03 movaps [esp+0xA0], xmm0
    M128(c.esp + 0xB0u) = c.xmm[1];  // 002D4C0B movaps [esp+0xB0], xmm1
    c.eax = c.ebx;  // 002D4C13 mov eax, ebx
    c.ecx = R32(c.eax);  // 002D4C15 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D4C17 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002D4C1A mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D4C1E mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002D4C21 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002D4C25 mov edx, [eax+0x0C]
    c.eax = R32(c.esi);  // 002D4C28 mov eax, [esi]
    W32(c.esp + 0x28u, c.ecx);  // 002D4C2A mov [esp+0x28], ecx
    c.ecx = R32(c.esi + 0x4u);  // 002D4C2E mov ecx, [esi+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 002D4C31 mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x8u);  // 002D4C35 mov edx, [esi+0x08]
    W32(c.esp + 0x50u, c.eax);  // 002D4C38 mov [esp+0x50], eax
    c.eax = R32(c.esi + 0xCu);  // 002D4C3C mov eax, [esi+0x0C]
    W32(c.esp + 0x54u, c.ecx);  // 002D4C3F mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 002D4C43 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 002D4C47 mov [esp+0x5C], eax
    c.xmm[0] = M128(c.esp + 0x50u);  // 002D4C4B movaps xmm0, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D4C50 subps xmm0, [esp+0x20]
    MulPs(c.xmm[0], c.xmm[0]);  // 002D4C55 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002D4C58 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002D4C5B movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D4C5E shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002D4C62 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D4C66 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4C6A addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(0x82E680u);
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D4C75 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 002D4C7A jnz 0x002D4C9E
        c.ecx = R32(c.esp + 0x10u);  // 002D4C7C mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 002D4C80 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x18u);  // 002D4C84 mov eax, [esp+0x18]
        W32(c.esp + 0x40u, c.ecx);  // 002D4C88 mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002D4C8C mov ecx, [esp+0x1C]
        W32(c.esp + 0x44u, c.edx);  // 002D4C90 mov [esp+0x44], edx
        W32(c.esp + 0x48u, c.eax);  // 002D4C94 mov [esp+0x48], eax
        W32(c.esp + 0x4Cu, c.ecx);  // 002D4C98 mov [esp+0x4C], ecx
        goto loc_002D4CD9;  // 002D4C9C jmp 0x002D4CD9
    }
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D4C9E movaps [esp+0x10], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002D4CA3 rsqrtss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002D4CA7 movss [esp+0x10], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D4CAD movaps xmm1, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4CB2 mulss xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002D4CB6 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D4CB9 mulss xmm2, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002D4CBD movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002D4CC4 subss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D4CC8 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x82E670u));  // 002D4CCC mulss xmm1, [0x0082E670]
    M128(c.esp + 0x40u) = c.xmm[1];  // 002D4CD4 movaps [esp+0x40], xmm1
loc_002D4CD9:
    c.edx = c.esp + 0x3Cu;  // 002D4CD9 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 002D4CDD push edx
    c.eax = c.esp + 0x3Cu;  // 002D4CDE lea eax, [esp+0x3C]
    Push(c, c.eax);  // 002D4CE2 push eax
    c.ecx = c.esp + 0x68u;  // 002D4CE3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 002D4CE7 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002D4CE8 mov ecx, [ebp+0x0C]
    c.edx = c.esp + 0x5Cu;  // 002D4CEB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 002D4CEF push edx
    c.edx = R32(c.ebp + 0x8u);  // 002D4CF0 mov edx, [ebp+0x08]
    c.eax = c.esp + 0x30u;  // 002D4CF3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 002D4CF7 push eax
    Push(c, c.ecx);  // 002D4CF8 push ecx
    Push(c, c.edx);  // 002D4CF9 push edx
    c.ecx = c.esp + 0x9Cu;  // 002D4CFA lea ecx, [esp+0x9C]
    CallAt(c, 0x002D3360, 0x002D4D06);  // 002D4D01 call 0x002D3360
    c.esp = c.esp + 0x1Cu;  // 002D4D06 add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_002D4EAB;  // 002D4D0B jz 0x002D4EAB
    c.xmm[0] = M128(c.esp + 0x60u);  // 002D4D11 movaps xmm0, [esp+0x60]
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D4D16 movaps xmm2, [esp+0x20]
    c.eax = R32(c.esp + 0x38u);  // 002D4D1B mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 002D4D1F mov ecx, [esp+0x3C]
    c.xmm[1] = c.xmm[0];  // 002D4D23 movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[2]);  // 002D4D26 subps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[1]);  // 002D4D29 mulps xmm1, xmm1
    c.xmm[3] = c.xmm[1];  // 002D4D2C movaps xmm3, xmm1
    c.xmm[4] = c.xmm[1];  // 002D4D2F movaps xmm4, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 002D4D32 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 002D4D36 shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002D4D3A addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D4D3E addss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = F(0x82E680u);
    W32(c.esp + 0x1A4u, c.eax);  // 002D4D49 mov [esp+0x1A4], eax
    W32(c.esp + 0x1A8u, c.ecx);  // 002D4D50 mov [esp+0x1A8], ecx
    M128(c.esp + 0x10u) = c.xmm[1];  // 002D4D57 movaps [esp+0x10], xmm1
    if (!((fa < fb || fa > fb))) {  // 002D4D5C jnz 0x002D4D80
        c.edx = R32(c.esp + 0x10u);  // 002D4D5E mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0x14u);  // 002D4D62 mov eax, [esp+0x14]
        c.ecx = R32(c.esp + 0x18u);  // 002D4D66 mov ecx, [esp+0x18]
        W32(c.esp + 0x20u, c.edx);  // 002D4D6A mov [esp+0x20], edx
        c.edx = R32(c.esp + 0x1Cu);  // 002D4D6E mov edx, [esp+0x1C]
        W32(c.esp + 0x24u, c.eax);  // 002D4D72 mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ecx);  // 002D4D76 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 002D4D7A mov [esp+0x2C], edx
        goto loc_002D4DBB;  // 002D4D7E jmp 0x002D4DBB
    }
    M128(c.esp + 0x10u) = c.xmm[1];  // 002D4D80 movaps [esp+0x10], xmm1
    { float a = c.xmm[3].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 002D4D85 rsqrtss xmm3, xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 002D4D89 movss [esp+0x10], xmm3
    c.xmm[3] = M128(c.esp + 0x10u);  // 002D4D8F movaps xmm3, [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D4D94 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002D4D98 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002D4D9B mulss xmm4, xmm3
    c.xmm[3] = M128(0x82E660u);  // 002D4D9F movaps xmm3, [0x0082E660]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002D4DA6 subss xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002D4DAA mulss xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x82E670u));  // 002D4DAE mulss xmm3, [0x0082E670]
    M128(c.esp + 0x20u) = c.xmm[3];  // 002D4DB6 movaps [esp+0x20], xmm3
loc_002D4DBB:
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002D4DBB movss xmm3, dword ptr [esp+0x20]
    c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.esp + 0x40u);  // 002D4DC1 divss xmm3, [esp+0x40]
    LoadSS(c, 1, R32(c.esp + 0x1A0u));  // 002D4DC7 movss xmm1, dword ptr [esp+0x1A0]
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_002D4EB4;  // 002D4DD3 jbe 0x002D4EB4
    c.xmm[3] = M128(c.esp + 0x70u);  // 002D4DD9 movaps xmm3, [esp+0x70]
    MulPs(c.xmm[0], c.xmm[3]);  // 002D4DDE mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 002D4DE1 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002D4DE4 shufps xmm1, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D4DE8 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D4DEB shufps xmm4, xmm0, 0x55
    c.eax = R32(c.esp + 0x70u);  // 002D4DEF mov eax, [esp+0x70]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D4DF3 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4DF7 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E620u);  // 002D4DFB movaps xmm1, [0x0082E620]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 002D4E02 xorps xmm1, xmm0
    c.ecx = R32(c.esp + 0x74u);  // 002D4E05 mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x78u);  // 002D4E09 mov edx, [esp+0x78]
    MulPs(c.xmm[2], c.xmm[3]);  // 002D4E0D mulps xmm2, xmm3
    c.xmm[0] = c.xmm[2];  // 002D4E10 movaps xmm0, xmm2
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D4E13 shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002D4E17 movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002D4E1A shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002D4E1E addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D4E22 addss xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 002D4E26 movaps [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002D4E2B movss xmm1, dword ptr [esp+0x10]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D4E31 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4E35 addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 002D4E39 movaps [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x50u);  // 002D4E3E movaps xmm0, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[3]);  // 002D4E43 mulps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 002D4E46 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002D4E49 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002D4E4C shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002D4E50 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002D4E54 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D4E58 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D4E5C addss xmm0, xmm1
    M128(c.esp + 0x40u) = c.xmm[0];  // 002D4E60 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002D4E65 movss xmm0, dword ptr [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 002D4E6B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EC68u);  // 002D4E6E subss xmm1, [0x0083EC68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 002D4E76 subss xmm0, [esp+0x40]
    W32(c.esp + 0x190u, c.eax);  // 002D4E7C mov [esp+0x190], eax
    c.eax = R32(c.esp + 0x7Cu);  // 002D4E83 mov eax, [esp+0x7C]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002D4E87 divss xmm1, xmm0
    W32(c.esp + 0x1A0u, c.xmm[1].u[0]);  // 002D4E8B movss [esp+0x1A0], xmm1
    W32(c.esp + 0x194u, c.ecx);  // 002D4E94 mov [esp+0x194], ecx
    W32(c.esp + 0x198u, c.edx);  // 002D4E9B mov [esp+0x198], edx
    W32(c.esp + 0x19Cu, c.eax);  // 002D4EA2 mov [esp+0x19C], eax
    goto loc_002D4EB4;  // 002D4EA9 jmp 0x002D4EB4
loc_002D4EAB:
    LoadSS(c, 1, R32(c.esp + 0x1A0u));  // 002D4EAB movss xmm1, dword ptr [esp+0x1A0]
loc_002D4EB4:
    c.ecx = R32(c.ebx);  // 002D4EB4 mov ecx, [ebx]
    c.edx = R32(c.ebx + 0x4u);  // 002D4EB6 mov edx, [ebx+0x04]
    c.eax = R32(c.ebx + 0x8u);  // 002D4EB9 mov eax, [ebx+0x08]
    c.xmm[0] = M128(c.esp + 0x160u);  // 002D4EBC movaps xmm0, [esp+0x160]
    c.edi = R32(c.ebp + 0x10u);  // 002D4EC4 mov edi, [ebp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 002D4EC7 mov [esp+0x10], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 002D4ECB mov ecx, [ebx+0x0C]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002D4ECE movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002D4ED2 shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x1Cu, c.ecx);  // 002D4ED6 mov [esp+0x1C], ecx
    MulPs(c.xmm[0], c.xmm[1]);  // 002D4EDA mulps xmm0, xmm1
    W32(c.esp + 0x14u, c.edx);  // 002D4EDD mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 002D4EE1 mov [esp+0x18], eax
    c.xmm[1] = M128(c.esp + 0x10u);  // 002D4EE5 movaps xmm1, [esp+0x10]
    AddPs(c.xmm[1], c.xmm[0]);  // 002D4EEA addps xmm1, xmm0
    c.ecx = 0x10u;  // 002D4EED mov ecx, 0x10
    c.esi = c.esp + 0x180u;  // 002D4EF2 lea esi, [esp+0x180]
    M128(c.esp + 0x180u) = c.xmm[1];  // 002D4EF9 movaps [esp+0x180], xmm1
    x86_rep_movs(c, kernel::g_base, 4);  // 002D4F01 rep movsd
    c.edi = Pop(c);  // 002D4F03 pop edi
    c.esi = Pop(c);  // 002D4F04 pop esi
    c.ebx = Pop(c);  // 002D4F05 pop ebx
    c.esp = c.ebp;  // 002D4F06 mov esp, ebp
    c.ebp = Pop(c);  // 002D4F08 pop ebp
    return Ret(c);  // 002D4F09 ret
}

// CM_SphereWorldMeshContacts (002D9DB0)
// CM_SphereWorldMeshContacts (no caller in the game): a sphere's contacts with the world's mesh triangles. The count
// starts at 0; each world tree whose bounds meet the sphere's box has only the cell at the center searched
// (CM_QuadTreeLeaf): its objects other than brushes (type 9) whose box (center +0x10, half size +0x20) meets the
// sphere's box have their box tree walked (root +0x40, the walk stack at 0x0090a020; 0x0001bf40) and each triangle
// (corners from the packed indexes +0x3c into +0x34, plane +0x44) goes to CM_SphereTriangleContact (0x0001d340) with
// the next point and normal slots (16 bytes each, no bound); a contact counts. Returns the trees record the game
// leaves in eax. The box in the game's own aligned frame
void CM_SphereWorldMeshContacts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002D9DB0 push ebp
    c.ebp = c.esp;  // 002D9DB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D9DB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 002D9DB6 sub esp, 0x74
    Push(c, c.ebx);  // 002D9DB9 push ebx
    Push(c, c.esi);  // 002D9DBA push esi
    Push(c, c.edi);  // 002D9DBB push edi
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 002D9DBC movss xmm0, dword ptr [ebp+0x0C]
    c.ebx = R32(c.ebp + 0x8u);  // 002D9DC1 mov ebx, [ebp+0x08]
    c.xmm[1] = M128(c.ebx);  // 002D9DC4 movaps xmm1, [ebx]
    c.eax = c.ebx;  // 002D9DC7 mov eax, ebx
    c.ecx = R32(c.eax);  // 002D9DC9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002D9DCB mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002D9DCE movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002D9DD4 movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002D9DDA movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002D9DE0 movss [esp+0x30], xmm0
    c.xmm[0] = M128(c.esp + 0x30u);  // 002D9DE6 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x30u, c.ecx);  // 002D9DEB mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002D9DEF mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 002D9DF2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 002D9DF6 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x18u);  // 002D9DF9 mov eax, [ebp+0x18]
    W32(c.eax, 0x0u);  // 002D9DFC mov dword ptr [eax], 0x00
    c.eax = R32(0x95F4FCu);  // 002D9E02 mov eax, [0x0095F4FC]
    W32(c.esp + 0x38u, c.ecx);  // 002D9E07 mov [esp+0x38], ecx
    c.ecx = R32(c.eax + 0xCu);  // 002D9E0B mov ecx, [eax+0x0C]
    ua = c.ecx;
    W32(c.esp + 0x3Cu, c.edx);  // 002D9E10 mov [esp+0x3C], edx
    c.xmm[2] = M128(c.esp + 0x30u);  // 002D9E14 movaps xmm2, [esp+0x30]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D9E19 subps xmm1, xmm0
    AddPs(c.xmm[2], c.xmm[0]);  // 002D9E1C addps xmm2, xmm0
    M128(c.esp + 0x60u) = c.xmm[1];  // 002D9E1F movaps [esp+0x60], xmm1
    M128(c.esp + 0x50u) = c.xmm[2];  // 002D9E24 movaps [esp+0x50], xmm2
    W32(c.esp + 0x14u, 0x0u);  // 002D9E29 mov dword ptr [esp+0x14], 0x00
    if (int32_t(ua) <= 0) goto loc_002DA06D;  // 002D9E31 jle 0x002DA06D
    W32(c.esp + 0xCu, 0x10u);  // 002D9E37 mov dword ptr [esp+0x0C], 0x10
    goto loc_002D9E50;  // 002D9E3F jmp 0x002D9E50
loc_002D9E41:
    c.xmm[1] = M128(c.esp + 0x60u);  // 002D9E41 movaps xmm1, [esp+0x60]
    c.xmm[2] = M128(c.esp + 0x50u);  // 002D9E46 movaps xmm2, [esp+0x50]
    goto loc_002D9E50;  // 002D9E4B jmp 0x002D9E50
loc_002D9E50:
    c.ecx = R32(c.esp + 0xCu);  // 002D9E50 mov ecx, [esp+0x0C]
    c.esi = R32(c.ecx + c.eax * 1);  // 002D9E54 mov esi, [ecx+eax*1]
    c.xmm[0] = M128(c.esi + 0x50u);  // 002D9E57 movaps xmm0, [esi+0x50]
    SubPs(c.xmm[1], c.xmm[0]);  // 002D9E5B subps xmm1, xmm0
    c.xmm[0] = M128(c.esi + 0x40u);  // 002D9E5E movaps xmm0, [esi+0x40]
    SubPs(c.xmm[0], c.xmm[2]);  // 002D9E62 subps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D9E65 maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D9E68 cmpps xmm0, [0x0082E3C0], 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D9E70 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002D9E73 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    W32(c.esp + 0x24u, c.esi);  // 002D9E79 mov [esp+0x24], esi
    if (ua != ub) goto loc_002DA049;  // 002D9E7D jnz 0x002DA049
    c.eax = c.esp + 0x2Cu;  // 002D9E83 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 002D9E87 push eax
    c.ecx = c.esp + 0x74u;  // 002D9E88 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 002D9E8C push ecx
    Push(c, c.ebx);  // 002D9E8D push ebx
    c.ecx = c.esi;  // 002D9E8E mov ecx, esi
    CallAt(c, 0x000B15C0, 0x002D9E95);  // 002D9E90 call 0x000B15C0
    c.ecx = R32(c.eax);  // 002D9E95 mov ecx, [eax]
    c.edi = 0u;  // 002D9E97 xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 002D9E9B mov [esp+0x18], eax
    W32(c.esp + 0x28u, c.ecx);  // 002D9E9F mov [esp+0x28], ecx
    W32(c.esp + 0x10u, c.edi);  // 002D9EA3 mov [esp+0x10], edi
    if (int32_t(ua) <= 0) goto loc_002DA049;  // 002D9EA7 jle 0x002DA049
    goto loc_002D9EB3;  // 002D9EAD jmp 0x002D9EB3
loc_002D9EAF:
    c.eax = R32(c.esp + 0x18u);  // 002D9EAF mov eax, [esp+0x18]
loc_002D9EB3:
    c.edx = R32(c.eax + 0x4u);  // 002D9EB3 mov edx, [eax+0x04]
    c.ebx = uint32_t(R16(c.edx + c.edi * 2));  // 002D9EB6 movzx ebx, word ptr [edx+edi*2]
    c.eax = R32(c.esi + 0x30u);  // 002D9EBA mov eax, [esi+0x30]
    if (int32_t(c.ebx) < int32_t(c.eax)) {  // 002D9EBF jnl 0x002D9ECC
        c.eax = R32(c.esi + 0x34u);  // 002D9EC1 mov eax, [esi+0x34]
        c.ebx = c.ebx + c.ebx * 4;  // 002D9EC4 lea ebx, [ebx+ebx*4]
        c.ebx = c.ebx << 4u;  // 002D9EC7 shl ebx, 0x04
        goto loc_002D9ED4;  // 002D9ECA jmp 0x002D9ED4
    }
    c.ebx = c.ebx - c.eax;  // 002D9ECC sub ebx, eax
    c.eax = R32(c.esi + 0x3Cu);  // 002D9ECE mov eax, [esi+0x3C]
    c.ebx = c.ebx << 6u;  // 002D9ED1 shl ebx, 0x06
loc_002D9ED4:
    c.ebx = c.ebx + c.eax;  // 002D9ED4 add ebx, eax
    c.eax = R32(c.ebx);  // 002D9ED6 mov eax, [ebx]
    c.ecx = c.ebx;  // 002D9ED8 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x20u), 0x002D9EDD);  // 002D9EDA call [eax+0x20]
    if (c.eax == 0x9u) goto loc_002DA035;  // 002D9EE0 jz 0x002DA035
    c.ecx = R32(c.ebx + 0x20u);  // 002D9EE6 mov ecx, [ebx+0x20]
    c.edx = R32(c.ebx + 0x24u);  // 002D9EE9 mov edx, [ebx+0x24]
    c.eax = R32(c.ebx + 0x28u);  // 002D9EEC mov eax, [ebx+0x28]
    c.xmm[1] = M128(c.ebx + 0x20u);  // 002D9EEF movaps xmm1, [ebx+0x20]
    c.xmm[0] = M128(c.ebx + 0x10u);  // 002D9EF3 movaps xmm0, [ebx+0x10]
    W32(c.esp + 0x30u, c.ecx);  // 002D9EF7 mov [esp+0x30], ecx
    c.ecx = R32(c.ebx + 0x2Cu);  // 002D9EFB mov ecx, [ebx+0x2C]
    W32(c.esp + 0x34u, c.edx);  // 002D9EFE mov [esp+0x34], edx
    c.edx = R32(c.ebx + 0x10u);  // 002D9F02 mov edx, [ebx+0x10]
    W32(c.esp + 0x38u, c.eax);  // 002D9F05 mov [esp+0x38], eax
    c.eax = R32(c.ebx + 0x14u);  // 002D9F09 mov eax, [ebx+0x14]
    SubPs(c.xmm[0], c.xmm[1]);  // 002D9F0C subps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002D9F0F subps xmm0, [esp+0x50]
    W32(c.esp + 0x3Cu, c.ecx);  // 002D9F14 mov [esp+0x3C], ecx
    c.ecx = R32(c.ebx + 0x18u);  // 002D9F18 mov ecx, [ebx+0x18]
    c.xmm[2] = M128(c.esp + 0x30u);  // 002D9F1B movaps xmm2, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 002D9F20 mov [esp+0x40], edx
    c.edx = R32(c.ebx + 0x1Cu);  // 002D9F24 mov edx, [ebx+0x1C]
    W32(c.esp + 0x44u, c.eax);  // 002D9F27 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 002D9F2B mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 002D9F2F mov [esp+0x4C], edx
    c.xmm[1] = M128(c.esp + 0x40u);  // 002D9F33 movaps xmm1, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[2]);  // 002D9F38 addps xmm1, xmm2
    c.xmm[2] = M128(c.esp + 0x60u);  // 002D9F3B movaps xmm2, [esp+0x60]
    SubPs(c.xmm[2], c.xmm[1]);  // 002D9F40 subps xmm2, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002D9F43 maxps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002D9F46 cmpps xmm0, [0x0082E3C0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002D9F4E movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002D9F51 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002DA035;  // 002D9F56 jnz 0x002DA035
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x40u)));  // 002D9F5C mov ax, word ptr [ebx+0x40]
    c.ecx = 0u;  // 002D9F60 xor ecx, ecx
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002D9F62 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002D9F69 mov word ptr [0x0090A024], cx
    c.ecx = c.esp + 0x50u;  // 002D9F70 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002D9F74 push ecx
    c.edx = c.esp + 0x64u;  // 002D9F75 lea edx, [esp+0x64]
    Push(c, c.edx);  // 002D9F79 push edx
    c.ecx = c.ebx;  // 002D9F7A mov ecx, ebx
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002D9F7C mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 002D9F82 mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002D9F90);  // 002D9F8B call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002DA035;  // 002D9F94 jz 0x002DA035
    // 002D9F9A lea ebx, [ebx] (filler)
loc_002D9FA0:
    c.esi = R32(c.ebx + 0x34u);  // 002D9FA0 mov esi, [ebx+0x34]
    c.ecx = (c.eax & 0xFFFF);  // 002D9FA3 movzx ecx, ax
    c.eax = R32(c.ebx + 0x3Cu);  // 002D9FA6 mov eax, [ebx+0x3C]
    c.eax = R32(c.eax + c.ecx * 4);  // 002D9FA9 mov eax, [eax+ecx*4]
    c.edi = c.eax;  // 002D9FAC mov edi, eax
    c.edx = c.eax;  // 002D9FAE mov edx, eax
    c.eax = c.eax >> 12u;  // 002D9FB0 shr eax, 0x0C
    c.edx = c.edx & 0x3Fu;  // 002D9FB3 and edx, 0x3F
    c.edi = c.edi >> 6u;  // 002D9FB6 shr edi, 0x06
    c.eax = c.eax & 0x3Fu;  // 002D9FB9 and eax, 0x3F
    c.edx = c.edx << 4u;  // 002D9FBC shl edx, 0x04
    c.edx = c.edx + c.esi;  // 002D9FBF add edx, esi
    c.edi = c.edi & 0x3Fu;  // 002D9FC1 and edi, 0x3F
    c.eax = c.eax << 4u;  // 002D9FC4 shl eax, 0x04
    c.eax = c.eax + c.esi;  // 002D9FC7 add eax, esi
    c.ecx = c.ecx << 4u;  // 002D9FC9 shl ecx, 0x04
    c.edi = c.edi << 4u;  // 002D9FCC shl edi, 0x04
    c.edi = c.edi + c.esi;  // 002D9FCF add edi, esi
    c.ecx = c.ecx + R32(c.ebx + 0x44u);  // 002D9FD1 add ecx, [ebx+0x44]
    W32(c.esp + 0x20u, c.ecx);  // 002D9FD4 mov [esp+0x20], ecx
    c.ecx = R32(c.ebp + 0x18u);  // 002D9FD8 mov ecx, [ebp+0x18]
    c.esi = R32(c.ecx);  // 002D9FDB mov esi, [ecx]
    c.ecx = R32(c.ebp + 0x10u);  // 002D9FDD mov ecx, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 002D9FE0 mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x14u);  // 002D9FE4 mov eax, [ebp+0x14]
    c.esi = c.esi << 4u;  // 002D9FE7 shl esi, 0x04
    c.eax = c.eax + c.esi;  // 002D9FEA add eax, esi
    c.esi = c.esi + c.ecx;  // 002D9FEC add esi, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002D9FEE mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002D9FF2 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002D9FF3 mov ecx, [ebp+0x08]
    Push(c, c.edi);  // 002D9FF6 push edi
    Push(c, c.edx);  // 002D9FF7 push edx
    c.edx = R32(c.ebp + 0xCu);  // 002D9FF8 mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 002D9FFB push edx
    c.edx = R32(c.esp + 0x30u);  // 002D9FFC mov edx, [esp+0x30]
    Push(c, c.ecx);  // 002DA000 push ecx
    CallAt(c, 0x0001D340, 0x002DA006);  // 002DA001 call 0x0001D340
    c.esp = c.esp + 0x14u;  // 002DA006 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 002DA00B jz 0x002DA012
        c.eax = R32(c.ebp + 0x18u);  // 002DA00D mov eax, [ebp+0x18]
        W32(c.eax, R32(c.eax) + 1u);  // 002DA010 inc [eax]
    }
    c.edx = c.esp + 0x50u;  // 002DA012 lea edx, [esp+0x50]
    Push(c, c.edx);  // 002DA016 push edx
    c.eax = c.esp + 0x64u;  // 002DA017 lea eax, [esp+0x64]
    Push(c, c.eax);  // 002DA01B push eax
    c.ecx = c.ebx;  // 002DA01C mov ecx, ebx
    CallAt(c, 0x0001BF40, 0x002DA023);  // 002DA01E call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002D9FA0;  // 002DA027 jnz 0x002D9FA0
    c.edi = R32(c.esp + 0x10u);  // 002DA02D mov edi, [esp+0x10]
    c.esi = R32(c.esp + 0x24u);  // 002DA031 mov esi, [esp+0x24]
loc_002DA035:
    c.eax = R32(c.esp + 0x28u);  // 002DA035 mov eax, [esp+0x28]
    c.edi = c.edi + 1u;  // 002DA039 inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 002DA03C mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D9EAF;  // 002DA040 jl 0x002D9EAF
    c.ebx = R32(c.ebp + 0x8u);  // 002DA046 mov ebx, [ebp+0x08]
loc_002DA049:
    c.ecx = R32(c.esp + 0x14u);  // 002DA049 mov ecx, [esp+0x14]
    c.esi = R32(c.esp + 0xCu);  // 002DA04D mov esi, [esp+0x0C]
    c.eax = R32(0x95F4FCu);  // 002DA051 mov eax, [0x0095F4FC]
    c.edx = R32(c.eax + 0xCu);  // 002DA056 mov edx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002DA059 inc ecx
    c.esi = c.esi + 0x4u;  // 002DA05A add esi, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);  // 002DA05F mov [esp+0x14], ecx
    W32(c.esp + 0xCu, c.esi);  // 002DA063 mov [esp+0x0C], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D9E41;  // 002DA067 jl 0x002D9E41
loc_002DA06D:
    c.edi = Pop(c);  // 002DA06D pop edi
    c.esi = Pop(c);  // 002DA06E pop esi
    c.ebx = Pop(c);  // 002DA06F pop ebx
    c.esp = c.ebp;  // 002DA070 mov esp, ebp
    c.ebp = Pop(c);  // 002DA072 pop ebp
    return Ret(c);  // 002DA073 ret
}

// CM_SightTraceThroughWorld (002E4940)
// CM_SightTraceThroughWorld: the checkcount (+0x60) bumped, then a ray work (+0xfc set) goes through the ray walk
// (0x2d2f90, with start and end), any other through the capsule walk (0x2e1740, work in edi); its answer in eax. The
// calls are made at the game's own stack depth (its aligned frame)
void CM_SightTraceThroughWorld(X86Context& c) {
    Push(c, c.ebp);  // 002E4940 push ebp
    c.ebp = c.esp;  // 002E4941 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E4943 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xCu;  // 002E4946 sub esp, 0x0C
    Push(c, c.edi);  // 002E4949 push edi
    c.edi = c.eax;  // 002E494A mov edi, eax
    c.eax = R32(0x95F6B8u);  // 002E494C mov eax, [0x0095F6B8]
    W32(c.eax + 0x60u, R32(c.eax + 0x60u) + 1u);  // 002E4951 inc [eax+0x60]
    c.eax = R32(c.edi + 0xFCu);  // 002E4954 mov eax, [edi+0xFC]
    if (c.eax != 0) {  // 002E495C jz 0x002E4974
        c.eax = R32(c.ebp + 0xCu);  // 002E495E mov eax, [ebp+0x0C]
        c.ecx = R32(c.ebp + 0x8u);  // 002E4961 mov ecx, [ebp+0x08]
        Push(c, c.eax);  // 002E4964 push eax
        Push(c, c.ecx);  // 002E4965 push ecx
        Push(c, c.edi);  // 002E4966 push edi
        CallAt(c, 0x002D2F90, 0x002E496C);  // 002E4967 call 0x002D2F90
        c.esp = c.esp + 0xCu;  // 002E496C add esp, 0x0C
        c.edi = Pop(c);  // 002E496F pop edi
        c.esp = c.ebp;  // 002E4970 mov esp, ebp
        c.ebp = Pop(c);  // 002E4972 pop ebp
        return Ret(c);  // 002E4973 ret
    }
    CallAt(c, 0x002E1740, 0x002E4979);  // 002E4974 call 0x002E1740
    c.edi = Pop(c);  // 002E4979 pop edi
    c.esp = c.ebp;  // 002E497A mov esp, ebp
    c.ebp = Pop(c);  // 002E497C pop ebp
    return Ret(c);  // 002E497D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D27C0) { decomp::exact::CM_RayHitsWorldMeshes(ctx); }
DECOMP_FUNC(002D3360) { decomp::exact::CM_RayHitCandidates(ctx); }
DECOMP_FUNC(002D4250) { decomp::exact::CM_TestCapsuleInTempBox(ctx); }
DECOMP_FUNC(002D4A60) { decomp::exact::CM_RayTraceCandidates(ctx); }
DECOMP_FUNC(002D9DB0) { decomp::exact::CM_SphereWorldMeshContacts(ctx); }
DECOMP_FUNC(002E4940) { decomp::exact::CM_SightTraceThroughWorld(ctx); }
