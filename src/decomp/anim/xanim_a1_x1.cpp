// anim/xanim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// XAnim_HasNotetrack (0024B700)
// XAnim_HasNotetrack (cdecl: tree handle, &name): AL 1 when the node's notetrack list (+0x28, 12-byte entries from
// +4 while set) has the name, else 0 (eax the name with AL 1 on a match)
void XAnim_HasNotetrack(X86Context& c) {
    c.eax = R32(0x95F524u);  // 0024B700 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 0024B705 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 0024B708 mov ecx, [esp+0x04]
    c.eax = R32(c.edx);  // 0024B70C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 0024B70E shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 0024B713 jb 0x0024B717
        c.ecx = 0u;  // 0024B715 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 0024B717 mov edx, [edx+0x04]
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 0024B71A movzx eax, word ptr [esp+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 0024B71F lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 0024B722 lea ecx, [edx+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 0024B728 jb 0x0024B72C
        c.eax = 0u;  // 0024B72A xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 0024B72C mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 0024B72F imul eax, eax, 0x38
    c.eax = R32(c.eax + c.ecx * 1 + 0x28u);  // 0024B732 mov eax, [eax+ecx*1+0x28]
    if (c.eax == 0) goto loc_0024B75E;  // 0024B738 jz 0x0024B75E
    c.ecx = c.eax + 0x4u;  // 0024B73A lea ecx, [eax+0x04]
    c.eax = R32(c.ecx);  // 0024B73D mov eax, [ecx]
    if (c.eax == 0) goto loc_0024B75E;  // 0024B741 jz 0x0024B75E
    c.edx = R32(c.esp + 0x8u);  // 0024B743 mov edx, [esp+0x08]
    c.edx = R32(c.edx);  // 0024B747 mov edx, [edx]
    // 0024B749 lea esp, [esp] (filler)
loc_0024B750:
    if (c.eax == c.edx) goto loc_0024B761;  // 0024B752 jz 0x0024B761
    c.eax = R32(c.ecx + 0xCu);  // 0024B754 mov eax, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 0024B757 add ecx, 0x0C
    if (c.eax != 0) goto loc_0024B750;  // 0024B75C jnz 0x0024B750
loc_0024B75E:
    SetLow8(c.eax, 0u);  // 0024B75E xor al, al
    return Ret(c);  // 0024B760 ret
loc_0024B761:
    SetLow8(c.eax, 0x1u);  // 0024B761 mov al, 0x01
    return Ret(c);  // 0024B763 ret
}

// AnimTree_EnsureAnimLoaded (00250E70)
// AnimTree_EnsureAnimLoaded (cdecl: tree handle): the node's anim data loaded; xmm0 its length (+0x38), or 1 without
void AnimTree_EnsureAnimLoaded(X86Context& c) {
    c.eax = R32(0x95F524u);  // 00250E70 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 00250E75 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 00250E78 mov ecx, [esp+0x04]
    c.eax = R32(c.edx);  // 00250E7C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 00250E7E shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 00250E83 jb 0x00250E87
        c.ecx = 0u;  // 00250E85 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 00250E87 mov edx, [edx+0x04]
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 00250E8A movzx eax, word ptr [esp+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 00250E8F lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 00250E92 lea ecx, [edx+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 00250E98 jb 0x00250E9C
        c.eax = 0u;  // 00250E9A xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 00250E9C mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 00250E9F imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 00250EA2 add eax, edx
    Push(c, c.edi);  // 00250EA4 push edi
    c.edi = c.eax;  // 00250EA5 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 00250EA7 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 00250EAC jnz 0x00250EB3
        CallAt(c, 0x002BFB90, 0x00250EB3);  // 00250EAE call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 00250EB3 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 00250EB8 jz 0x00250EC1
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 00250EBA movss xmm0, dword ptr [edi+0x38]
        c.edi = Pop(c);  // 00250EBF pop edi
        return Ret(c);  // 00250EC0 ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00250EC1 movss xmm0, dword ptr [0x0083EB20]
    c.edi = Pop(c);  // 00250EC9 pop edi
    return Ret(c);  // 00250ECA ret
}

// AnimTree_FreeInfo (002BFAD0)
// AnimTree_FreeInfo (tree info in ebx; cdecl: anim index): the anim's object (+0x2c of the 0x965cf0 entry) released in
// the tree's memory context (+0x10 when not -1), the anim back on the free list (head word 0x965cfc, links +0xa/+0xc)
// and the tree's anim count (+0x14) one down, returned
void AnimTree_FreeInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002BFAD0 sub esp, 0x08
    Push(c, c.ebp);  // 002BFAD3 push ebp
    Push(c, c.esi);  // 002BFAD4 push esi
    SetLow16(c.esi, uint32_t(R16(c.esp + 0x14u)));  // 002BFAD5 mov si, word ptr [esp+0x14]
    c.eax = (c.esi & 0xFFFF);  // 002BFADA movzx eax, si
    c.ebp = c.eax + c.eax * 2;  // 002BFADD lea ebp, [eax+eax*2]
    c.ebp = c.ebp << 4u;  // 002BFAE0 shl ebp, 0x04
    c.ebp = c.ebp + 0x965CF0u;  // 002BFAE3 add ebp, 0x965CF0
    c.eax = R32(c.ebp + 0x2Cu);  // 002BFAE9 mov eax, [ebp+0x2C]
    if (c.eax == 0) goto loc_002BFB56;  // 002BFAEE jz 0x002BFB56
    Push(c, c.edi);  // 002BFAF0 push edi
    c.edi = R32(c.ebx + 0x10u);  // 002BFAF1 mov edi, [ebx+0x10]
    if (c.edi != 0xFFFFFFFFu) {  // 002BFAF7 jz 0x002BFB20
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002BFAF9 mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 002BFAFE mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BFB04 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 002BFB0B mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 002BFB12 mov byte ptr [esp+0x10], al
        CallAt(c, 0x0028F6C0, 0x002BFB1B);  // 002BFB16 call 0x0028F6C0
        SetLow16(c.esi, uint32_t(R16(c.esp + 0x18u)));  // 002BFB1B mov si, word ptr [esp+0x18]
    }
    c.ecx = R32(c.ebp + 0x2Cu);  // 002BFB20 mov ecx, [ebp+0x2C]
    if (c.ecx != 0) {  // 002BFB25 jz 0x002BFB2D
        c.eax = R32(c.ecx);  // 002BFB27 mov eax, [ecx]
        Push(c, 0x1u);  // 002BFB29 push 0x01
        CallAt(c, R32(c.eax), 0x002BFB2D);  // 002BFB2B call [eax]
    }
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.ebp + 0x2Cu, 0x0u);  // 002BFB30 mov dword ptr [ebp+0x2C], 0x00
    c.edi = Pop(c);  // 002BFB37 pop edi
    if (ua == ub) goto loc_002BFB56;  // 002BFB38 jz 0x002BFB56
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 002BFB3A mov cl, byte ptr [esp+0x0C]
    c.edx = R32(0x95F638u);  // 002BFB3E mov edx, [0x0095F638]
    W8(0x95F5D1u, uint8_t(0x0u));  // 002BFB44 mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));  // 002BFB4B mov byte ptr [0x0095F5D0], cl
    CallAt(c, 0x0028C690, 0x002BFB56);  // 002BFB51 call 0x0028C690
loc_002BFB56:
    W16(c.ebp + 0xAu, uint16_t(0x0u));  // 002BFB56 mov word ptr [ebp+0x0A], 0x00
    SetLow16(c.edx, uint32_t(R16(0x965CFCu)));  // 002BFB5C mov dx, word ptr [0x00965CFC]
    W16(c.ebp + 0xCu, uint16_t((c.edx & 0xFFFF)));  // 002BFB63 mov word ptr [ebp+0x0C], dx
    c.eax = uint32_t(R16(0x965CFCu));  // 002BFB67 movzx eax, word ptr [0x00965CFC]
    c.eax = c.eax + c.eax * 2;  // 002BFB6E lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BFB71 shl eax, 0x04
    W16(c.eax + 0x965CFAu, uint16_t((c.esi & 0xFFFF)));  // 002BFB74 mov word ptr [eax+0x965CFA], si
    W16(0x965CFCu, uint16_t((c.esi & 0xFFFF)));  // 002BFB7B mov word ptr [0x00965CFC], si
    c.eax = R32(c.ebx + 0x14u);  // 002BFB82 mov eax, [ebx+0x14]
    c.eax = c.eax - 1u;  // 002BFB85 dec eax
    c.esi = Pop(c);  // 002BFB86 pop esi
    W32(c.ebx + 0x14u, c.eax);  // 002BFB87 mov [ebx+0x14], eax
    c.ebp = Pop(c);  // 002BFB8A pop ebp
    c.esp = c.esp + 0x8u;  // 002BFB8B add esp, 0x08
    return Ret(c);  // 002BFB8E ret
}

// AnimTree_DebugDraw_r (002C4310)
// AnimTree_DebugDraw_r (cdecl: tree info, node, depth, &line): for a node whose anim (0x965d00 entries) has a weight
// (+0x14), one debug text line (0x23bf30, white, at x 0x10 + 12 * depth, y (line + 2) * 16; line counted up) made
// by va (0x2a93d0) from the weights (+0x14, +0x10), the times (+4, +0) and, for a leaf, the anim's name (its data's
// +0xc, 0x832aec without data) and its time in seconds ((+0 - +4, plus 1 when negative) times its data's length
// +0x38); for a parent the node's name (0x95f49c +0x870 with the tree handle, else its index), then its children
// with depth + 1. esp the function's entry esp; eax as the game leaves it
void AnimTree_DebugDraw_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C4310 push ebp
    c.ebp = c.esp;  // 002C4311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002C4313 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x1Cu;  // 002C4316 sub esp, 0x1C
    c.edx = R32(c.ebp + 0x8u);  // 002C4319 mov edx, [ebp+0x08]
    Push(c, c.ebx);  // 002C431C push ebx
    Push(c, c.esi);  // 002C431D push esi
    Push(c, c.edi);  // 002C431E push edi
    c.edi = R32(c.ebp + 0xCu);  // 002C431F mov edi, [ebp+0x0C]
    SetLow16(c.esi, uint32_t(R16(c.edx + c.edi * 2 + 0x18u)));  // 002C4322 mov si, word ptr [edx+edi*2+0x18]
    if ((c.esi & 0xFFFF) == 0) goto loc_002C45E2;  // 002C432A jz 0x002C45E2
    c.ecx = R32(c.edx + 0x8u);  // 002C4330 mov ecx, [edx+0x08]
    c.ebx = R32(c.ecx + 0x4u);  // 002C4333 mov ebx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C4336 add ecx, 0x04
    ua = c.edi; ub = c.ebx;
    c.eax = c.edi;  // 002C433B mov eax, edi
    if (ua >= ub) {  // 002C433D jb 0x002C4341
        c.eax = 0u;  // 002C433F xor eax, eax
    }
    c.ebx = R32(c.ecx + 0x4u);  // 002C4341 mov ebx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C4344 imul eax, eax, 0x38
    c.xmm[1] = X86Xmm{};  // 002C4347 xorps xmm1, xmm1
    c.esi = (c.esi & 0xFFFF);  // 002C434A movzx esi, si
    c.esi = c.esi + c.esi * 2;  // 002C434D lea esi, [esi+esi*2]
    c.esi = c.esi << 4u;  // 002C4350 shl esi, 0x04
    c.eax = c.eax + c.ebx;  // 002C4353 add eax, ebx
    c.esi = c.esi + 0x965D00u;  // 002C4355 add esi, 0x965D00
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002C435B movss xmm0, dword ptr [esi+0x14]
    c.ebx = c.eax;  // 002C4360 mov ebx, eax
    c.ecx = uint32_t(R16(c.ebx + 0x20u));  // 002C4362 movzx ecx, word ptr [ebx+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002C4369 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.ebx);  // 002C436D mov [esp+0x14], ebx
    W32(c.esp + 0x10u, c.ecx);  // 002C4371 mov [esp+0x10], ecx
    if (!EvenParity(ua & ub)) goto loc_002C45E2;  // 002C4375 jnp 0x002C45E2
    if (c.ecx != 0) goto loc_002C4485;  // 002C437D jnz 0x002C4485
    LoadSS(c, 0, R32(c.esi));  // 002C4383 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);  // 002C4387 subss xmm0, [esi+0x04]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C438F movss [esp+0x10], xmm0
    if (fa > fb) {  // 002C4395 jbe 0x002C43A5
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 002C4397 addss xmm0, [0x0083EB20]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C439F movss [esp+0x10], xmm0
    }
    c.eax = R32(c.ebx + 0x24u);  // 002C43A5 mov eax, [ebx+0x24]
    if (c.eax == 0) {  // 002C43AA jnz 0x002C43BC
        c.edi = c.ebx;  // 002C43AC mov edi, ebx
        CallAt(c, 0x002BFB90, 0x002C43B3);  // 002C43AE call 0x002BFB90
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C43B3 movss xmm0, dword ptr [esp+0x10]
        c.xmm[1] = X86Xmm{};  // 002C43B9 xorps xmm1, xmm1
    }
    c.ebx = R32(c.ebx + 0x24u);  // 002C43BC mov ebx, [ebx+0x24]
    if (c.ebx != 0) {  // 002C43C1 jz 0x002C43E9
        LoadSS(c, 2, R32(c.ebx + 0x38u));  // 002C43C3 movss xmm2, dword ptr [ebx+0x38]
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 002C43CB lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C43CF jnp 0x002C43DD
            LoadSS(c, 1, R32(0x83EB20u));  // 002C43D1 movss xmm1, dword ptr [0x0083EB20]
            c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002C43D9 divss xmm1, xmm2
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002C43DD divss xmm0, xmm1
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C43E1 movss [esp+0x10], xmm0
        goto loc_002C43EF;  // 002C43E7 jmp 0x002C43EF
    }
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002C43E9 movss [esp+0x10], xmm1
loc_002C43EF:
    ua = c.ebx;
    c.eax = c.ebx + 0xCu;  // 002C43F1 lea eax, [ebx+0x0C]
    if (ua == 0) {  // 002C43F4 jnz 0x002C43FB
        c.eax = 0x832AECu;  // 002C43F6 mov eax, 0x832AEC
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 002C43FB fld [esp+0x10]
    c.esp = c.esp - 0x28u;  // 002C43FF sub esp, 0x28
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C4402 fstp [esp+0x20]
    x87_push(c, double(F(c.esi)));  // 002C4406 fld [esi]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C4408 fstp [esp+0x18]
    x87_push(c, double(F(c.esi + 0x4u)));  // 002C440C fld [esi+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C440F fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x10u)));  // 002C4413 fld [esi+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C4416 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x14u)));  // 002C441A fld [esi+0x14]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C441D fstp [esp]
    Push(c, c.eax);  // 002C4420 push eax
    Push(c, 0x832AC8u);  // 002C4421 push 0x832AC8
    CallAt(c, 0x002A93D0, 0x002C442B);  // 002C4426 call 0x002A93D0
    c.esi = R32(c.ebp + 0x14u);  // 002C442B mov esi, [ebp+0x14]
    c.ecx = R32(c.esi);  // 002C442E mov ecx, [esi]
    LoadSS(c, 0, R32(0x83EB20u));  // 002C4430 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x3F800000u);  // 002C4438 push 0x3F800000
    c.ecx = c.ecx + 0x2u;  // 002C443D add ecx, 0x02
    c.ecx = c.ecx << 4u;  // 002C4440 shl ecx, 0x04
    Push(c, 0x0u);  // 002C4443 push 0x00
    Push(c, c.ecx);  // 002C4445 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 002C4446 mov ecx, [ebp+0x10]
    c.edx = c.ecx + c.ecx * 2;  // 002C4449 lea edx, [ecx+ecx*2]
    c.ecx = c.edx * 4 + 0x10u;  // 002C444C lea ecx, [edx*4+0x10]
    Push(c, c.ecx);  // 002C4453 push ecx
    Push(c, c.eax);  // 002C4454 push eax
    c.eax = c.esp + 0x5Cu;  // 002C4455 lea eax, [esp+0x5C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002C4459 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002C445F movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 002C4465 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 002C446B movss [esp+0x68], xmm0
    CallAt(c, 0x0023BF30, 0x002C4476);  // 002C4471 call 0x0023BF30
    c.eax = R32(c.esi);  // 002C4476 mov eax, [esi]
    c.esp = c.esp + 0x44u;  // 002C4478 add esp, 0x44
    c.eax = c.eax + 1u;  // 002C447B inc eax
    W32(c.esi, c.eax);  // 002C447C mov [esi], eax
    c.edi = Pop(c);  // 002C447E pop edi
    c.esi = Pop(c);  // 002C447F pop esi
    c.ebx = Pop(c);  // 002C4480 pop ebx
    c.esp = c.ebp;  // 002C4481 mov esp, ebp
    c.ebp = Pop(c);  // 002C4483 pop ebp
    return Ret(c);  // 002C4484 ret
loc_002C4485:
    c.ecx = R32(c.edx + 0x8u);  // 002C4485 mov ecx, [edx+0x08]
    c.eax = R32(0x95F524u);  // 002C4488 mov eax, [0x0095F524]
    c.eax = R32(c.eax + 0x4u);  // 002C448D mov eax, [eax+0x04]
    c.ebx = R32(c.eax + 0x4u);  // 002C4490 mov ebx, [eax+0x04]
    c.edx = c.ecx;  // 002C4493 mov edx, ecx
    c.edx = c.edx - c.ebx;  // 002C4495 sub edx, ebx
    c.eax = 0x2AAAAAABu;  // 002C4497 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002C449C imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 002C449E sar edx, 0x01
    c.eax = c.edx;  // 002C44A0 mov eax, edx
    c.eax = c.eax >> 31u;  // 002C44A2 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002C44A5 add eax, edx
    c.ebx = c.eax;  // 002C44A7 mov ebx, eax
    c.ebx = c.ebx << 16u;  // 002C44A9 shl ebx, 0x10
    c.eax = c.edi;  // 002C44AC mov eax, edi
    c.ebx = c.ebx + c.edi;  // 002C44AE add ebx, edi
    CallAt(c, 0x002AECD0, 0x002C44B5);  // 002C44B0 call 0x002AECD0
    ua = c.eax;
    Push(c, c.ebx);  // 002C44B7 push ebx
    if (ua == 0) goto loc_002C4523;  // 002C44B8 jz 0x002C4523
    c.ecx = R32(0x95F49Cu);  // 002C44BA mov ecx, [0x0095F49C]
    CallAt(c, R32(c.ecx + 0x870u), 0x002C44C6);  // 002C44C0 call [ecx+0x870]
    x87_push(c, double(F(c.esi)));  // 002C44C6 fld [esi]
    c.esp = c.esp + 0x4u;  // 002C44C8 add esp, 0x04
    c.esp = c.esp - 0x20u;  // 002C44CB sub esp, 0x20
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C44D0 fstp [esp+0x18]
    x87_push(c, double(F(c.esi + 0x4u)));  // 002C44D4 fld [esi+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C44D7 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x10u)));  // 002C44DB fld [esi+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C44DE fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x14u)));  // 002C44E2 fld [esi+0x14]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C44E5 fstp [esp]
    if (ua != 0) {  // 002C44E8 jz 0x002C44F2
        Push(c, c.eax);  // 002C44EA push eax
        Push(c, 0x832AACu);  // 002C44EB push 0x832AAC
        goto loc_002C44F8;  // 002C44F0 jmp 0x002C44F8
    }
    Push(c, c.edi);  // 002C44F2 push edi
    Push(c, 0x832A90u);  // 002C44F3 push 0x832A90
loc_002C44F8:
    CallAt(c, 0x002A93D0, 0x002C44FD);  // 002C44F8 call 0x002A93D0
    c.ebx = R32(c.ebp + 0x14u);  // 002C44FD mov ebx, [ebp+0x14]
    c.edx = R32(c.ebx);  // 002C4500 mov edx, [ebx]
    c.edi = R32(c.ebp + 0x10u);  // 002C4502 mov edi, [ebp+0x10]
    c.esp = c.esp + 0x28u;  // 002C4505 add esp, 0x28
    Push(c, 0x3F800000u);  // 002C4508 push 0x3F800000
    c.edx = c.edx + 0x2u;  // 002C450D add edx, 0x02
    Push(c, 0x0u);  // 002C4510 push 0x00
    c.edx = c.edx << 4u;  // 002C4512 shl edx, 0x04
    Push(c, c.edx);  // 002C4515 push edx
    c.ecx = c.edi + c.edi * 2;  // 002C4516 lea ecx, [edi+edi*2]
    c.edx = c.ecx * 4 + 0x10u;  // 002C4519 lea edx, [ecx*4+0x10]
    Push(c, c.edx);  // 002C4520 push edx
    goto loc_002C457C;  // 002C4521 jmp 0x002C457C
loc_002C4523:
    c.eax = R32(0x95F49Cu);  // 002C4523 mov eax, [0x0095F49C]
    CallAt(c, R32(c.eax + 0x870u), 0x002C452E);  // 002C4528 call [eax+0x870]
    x87_push(c, double(F(c.esi + 0x10u)));  // 002C452E fld [esi+0x10]
    c.esp = c.esp + 0x4u;  // 002C4531 add esp, 0x04
    c.esp = c.esp - 0x10u;  // 002C4534 sub esp, 0x10
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C4539 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x14u)));  // 002C453D fld [esi+0x14]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002C4540 fstp [esp]
    if (ua != 0) {  // 002C4543 jz 0x002C454D
        Push(c, c.eax);  // 002C4545 push eax
        Push(c, 0x832A80u);  // 002C4546 push 0x832A80
        goto loc_002C4553;  // 002C454B jmp 0x002C4553
    }
    Push(c, c.edi);  // 002C454D push edi
    Push(c, 0x832A70u);  // 002C454E push 0x832A70
loc_002C4553:
    CallAt(c, 0x002A93D0, 0x002C4558);  // 002C4553 call 0x002A93D0
    c.ebx = R32(c.ebp + 0x14u);  // 002C4558 mov ebx, [ebp+0x14]
    c.ecx = R32(c.ebx);  // 002C455B mov ecx, [ebx]
    c.edi = R32(c.ebp + 0x10u);  // 002C455D mov edi, [ebp+0x10]
    c.esp = c.esp + 0x18u;  // 002C4560 add esp, 0x18
    Push(c, 0x3F800000u);  // 002C4563 push 0x3F800000
    c.ecx = c.ecx + 0x2u;  // 002C4568 add ecx, 0x02
    Push(c, 0x0u);  // 002C456B push 0x00
    c.ecx = c.ecx << 4u;  // 002C456D shl ecx, 0x04
    Push(c, c.ecx);  // 002C4570 push ecx
    c.edx = c.edi + c.edi * 2;  // 002C4571 lea edx, [edi+edi*2]
    c.ecx = c.edx * 4 + 0x10u;  // 002C4574 lea ecx, [edx*4+0x10]
    Push(c, c.ecx);  // 002C457B push ecx
loc_002C457C:
    LoadSS(c, 0, R32(0x83EB20u));  // 002C457C movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.eax);  // 002C4584 push eax
    c.eax = c.esp + 0x2Cu;  // 002C4585 lea eax, [esp+0x2C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002C4589 movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002C458F movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002C4595 movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002C459B movss [esp+0x2C], xmm0
    CallAt(c, 0x0023BF30, 0x002C45A6);  // 002C45A1 call 0x0023BF30
    c.ecx = R32(c.ebx);  // 002C45A6 mov ecx, [ebx]
    c.eax = R32(c.esp + 0x24u);  // 002C45A8 mov eax, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 002C45AC add esp, 0x14
    c.ecx = c.ecx + 1u;  // 002C45AF inc ecx
    c.esi = 0u;  // 002C45B0 xor esi, esi
    ua = c.eax;
    W32(c.ebx, c.ecx);  // 002C45B4 mov [ebx], ecx
    if (int32_t(ua) <= 0) goto loc_002C45E2;  // 002C45B6 jle 0x002C45E2
    c.edi = c.edi + 1u;  // 002C45B8 inc edi
    // 002C45B9 lea esp, [esp] (filler)
loc_002C45C0:
    c.edx = R32(c.esp + 0x14u);  // 002C45C0 mov edx, [esp+0x14]
    c.eax = uint32_t(R16(c.edx + 0x36u));  // 002C45C4 movzx eax, word ptr [edx+0x36]
    c.ecx = R32(c.ebp + 0x8u);  // 002C45C8 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 002C45CB push ebx
    Push(c, c.edi);  // 002C45CC push edi
    c.eax = c.eax + c.esi;  // 002C45CD add eax, esi
    Push(c, c.eax);  // 002C45CF push eax
    Push(c, c.ecx);  // 002C45D0 push ecx
    CallAt(c, 0x002C4310, 0x002C45D6);  // 002C45D1 call 0x002C4310
    c.eax = R32(c.esp + 0x20u);  // 002C45D6 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 002C45DA add esp, 0x10
    c.esi = c.esi + 1u;  // 002C45DD inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002C45C0;  // 002C45E0 jl 0x002C45C0
loc_002C45E2:
    c.edi = Pop(c);  // 002C45E2 pop edi
    c.esi = Pop(c);  // 002C45E3 pop esi
    c.ebx = Pop(c);  // 002C45E4 pop ebx
    c.esp = c.ebp;  // 002C45E5 mov esp, ebp
    c.ebp = Pop(c);  // 002C45E7 pop ebp
    return Ret(c);  // 002C45E8 ret
}

// AnimTree_FreeInactive_r (002C48C0)
// AnimTree_FreeInactive_r (cdecl: node; the tree info at 0x928588): the anim's weight (+0x10 of the 0x965d00 entry)
// to its last weight (+0x14), +0xc cleared; frees (AnimTree_FreeInfo) the anims of a subtree whose weights are all 0.
// AL 1 when something stays; eax as the game's lahf and calls leave it
void AnimTree_FreeInactive_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002C48C0 sub esp, 0x0C
    c.edx = R32(c.esp + 0x10u);  // 002C48C3 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 002C48C7 push ebx
    c.ebx = R32(0x928588u);  // 002C48C8 mov ebx, [0x00928588]
    Push(c, c.edi);  // 002C48CE push edi
    c.edi = 0u;  // 002C48CF xor edi, edi
    SetLow16(c.edi, uint32_t(R16(c.ebx + c.edx * 2 + 0x18u)));  // 002C48D1 mov di, word ptr [ebx+edx*2+0x18]
    ua = (c.edi & 0xFFFF);
    W32(c.esp + 0x10u, c.edi);  // 002C48D9 mov [esp+0x10], edi
    if (ua == 0) {  // 002C48DD jnz 0x002C48E7
        c.edi = Pop(c);  // 002C48DF pop edi
        SetLow8(c.eax, 0u);  // 002C48E0 xor al, al
        c.ebx = Pop(c);  // 002C48E2 pop ebx
        c.esp = c.esp + 0xCu;  // 002C48E3 add esp, 0x0C
        return Ret(c);  // 002C48E6 ret
    }
    c.xmm[0] = X86Xmm{};  // 002C48E7 xorps xmm0, xmm0
    c.eax = (c.edi & 0xFFFF);  // 002C48EA movzx eax, di
    Push(c, c.ebp);  // 002C48ED push ebp
    Push(c, c.esi);  // 002C48EE push esi
    c.esi = c.eax + c.eax * 2;  // 002C48EF lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002C48F2 shl esi, 0x04
    c.esi = c.esi + 0x965D00u;  // 002C48F5 add esi, 0x965D00
    LoadSS(c, 1, R32(c.esi + 0x10u));  // 002C48FB movss xmm1, dword ptr [esi+0x10]
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 002C4900 movss [esi+0x14], xmm1
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002C4905 movss [esi+0x0C], xmm0
    c.ecx = R32(c.ebx + 0x8u);  // 002C490A mov ecx, [ebx+0x08]
    c.ebp = R32(c.ecx + 0x4u);  // 002C490D mov ebp, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C4910 add ecx, 0x04
    ua = c.edx; ub = c.ebp;
    c.eax = c.edx;  // 002C4915 mov eax, edx
    if (ua >= ub) {  // 002C4917 jb 0x002C491B
        c.eax = 0u;  // 002C4919 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002C491B mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C491E imul eax, eax, 0x38
    c.ebp = uint32_t(R16(c.eax + c.edx * 1 + 0x20u));  // 002C4921 movzx ebp, word ptr [eax+edx*1+0x20]
    c.eax = c.eax + c.edx;  // 002C4926 add eax, edx
    ua = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 002C492A mov [esp+0x14], eax
    if (ua == 0) {  // 002C492E jnz 0x002C4970
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C4933 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C49F3;  // 002C4937 jp 0x002C49F3
        LoadSS(c, 1, R32(c.esi + 0x10u));  // 002C493D movss xmm1, dword ptr [esi+0x10]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C4945 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C49F3;  // 002C4949 jp 0x002C49F3
        Push(c, c.edi);  // 002C494F push edi
        CallAt(c, 0x002BFAD0, 0x002C4955);  // 002C4950 call 0x002BFAD0
        c.eax = R32(0x928588u);  // 002C4955 mov eax, [0x00928588]
        c.ecx = R32(c.esp + 0x24u);  // 002C495A mov ecx, [esp+0x24]
        c.esp = c.esp + 0x4u;  // 002C495E add esp, 0x04
        c.esi = Pop(c);  // 002C4961 pop esi
        W16(c.eax + c.ecx * 2 + 0x18u, uint16_t((c.ebp & 0xFFFF)));  // 002C4962 mov word ptr [eax+ecx*2+0x18], bp
        c.ebp = Pop(c);  // 002C4967 pop ebp
        c.edi = Pop(c);  // 002C4968 pop edi
        SetLow8(c.eax, 0u);  // 002C4969 xor al, al
        c.ebx = Pop(c);  // 002C496B pop ebx
        c.esp = c.esp + 0xCu;  // 002C496C add esp, 0x0C
        return Ret(c);  // 002C496F ret
    }
    c.edi = 0u;  // 002C4970 xor edi, edi
    ua = c.ebp;
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002C4974 mov byte ptr [esp+0x13], 0x00
    if (int32_t(ua) <= 0) goto loc_002C49AF;  // 002C4979 jle 0x002C49AF
    goto loc_002C4981;  // 002C497B jmp 0x002C4981
loc_002C497D:
    c.eax = R32(c.esp + 0x14u);  // 002C497D mov eax, [esp+0x14]
loc_002C4981:
    c.edx = uint32_t(R16(c.eax + 0x36u));  // 002C4981 movzx edx, word ptr [eax+0x36]
    c.edx = c.edx + c.edi;  // 002C4985 add edx, edi
    Push(c, c.edx);  // 002C4987 push edx
    CallAt(c, 0x002C48C0, 0x002C498D);  // 002C4988 call 0x002C48C0
    c.esp = c.esp + 0x4u;  // 002C498D add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 002C4992 jz 0x002C4999
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 002C4994 mov byte ptr [esp+0x13], 0x01
    }
    c.edi = c.edi + 1u;  // 002C4999 inc edi
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_002C497D;  // 002C499C jl 0x002C497D
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002C499E mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) goto loc_002C49F3;  // 002C49A4 jnz 0x002C49F3
    c.ebx = R32(0x928588u);  // 002C49A6 mov ebx, [0x00928588]
    c.xmm[0] = X86Xmm{};  // 002C49AC xorps xmm0, xmm0
loc_002C49AF:
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002C49AF movss xmm1, dword ptr [esi+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C49B7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C49F3;  // 002C49BB jp 0x002C49F3
    LoadSS(c, 1, R32(c.esi + 0x10u));  // 002C49BD movss xmm1, dword ptr [esi+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C49C5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C49F3;  // 002C49C9 jp 0x002C49F3
    c.eax = R32(c.esp + 0x18u);  // 002C49CB mov eax, [esp+0x18]
    Push(c, c.eax);  // 002C49CF push eax
    CallAt(c, 0x002BFAD0, 0x002C49D5);  // 002C49D0 call 0x002BFAD0
    c.ecx = R32(0x928588u);  // 002C49D5 mov ecx, [0x00928588]
    c.edx = R32(c.esp + 0x24u);  // 002C49DB mov edx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 002C49DF add esp, 0x04
    c.esi = Pop(c);  // 002C49E2 pop esi
    c.ebp = Pop(c);  // 002C49E3 pop ebp
    c.edi = Pop(c);  // 002C49E4 pop edi
    W16(c.ecx + c.edx * 2 + 0x18u, uint16_t(0x0u));  // 002C49E5 mov word ptr [ecx+edx*2+0x18], 0x00
    SetLow8(c.eax, 0u);  // 002C49EC xor al, al
    c.ebx = Pop(c);  // 002C49EE pop ebx
    c.esp = c.esp + 0xCu;  // 002C49EF add esp, 0x0C
    return Ret(c);  // 002C49F2 ret
loc_002C49F3:
    c.esi = Pop(c);  // 002C49F3 pop esi
    c.ebp = Pop(c);  // 002C49F4 pop ebp
    c.edi = Pop(c);  // 002C49F5 pop edi
    SetLow8(c.eax, 0x1u);  // 002C49F6 mov al, 0x01
    c.ebx = Pop(c);  // 002C49F8 pop ebx
    c.esp = c.esp + 0xCu;  // 002C49F9 add esp, 0x0C
    return Ret(c);  // 002C49FC ret
}

// AnimTree_CopyInfos (002C9890)
// AnimTree_CopyInfos (source info in eax, destination info in ecx): each node's anim copied (0x30 bytes of the
// 0x965cf0 entries), the destination's allocated (0x2c3ed0) where missing and freed where the source has none. eax the
// node count (the source without nodes)
void AnimTree_CopyInfos(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002C9890 sub esp, 0x0C
    Push(c, c.ebx);  // 002C9893 push ebx
    c.ebx = c.ecx;  // 002C9894 mov ebx, ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C9896 mov ecx, [eax+0x08]
    c.ecx = R32(c.ecx + 0x4u);  // 002C9899 mov ecx, [ecx+0x04]
    Push(c, c.edi);  // 002C989C push edi
    c.edi = 0u;  // 002C989D xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 002C98A1 mov [esp+0x10], ecx
    W32(c.esp + 0x8u, c.edi);  // 002C98A5 mov [esp+0x08], edi
    if (int32_t(ua) <= 0) goto loc_002C9935;  // 002C98A9 jle 0x002C9935
    Push(c, c.ebp);  // 002C98AF push ebp
    c.eax = c.eax - c.ebx;  // 002C98B0 sub eax, ebx
    Push(c, c.esi);  // 002C98B2 push esi
    c.ebp = c.ebx + 0x18u;  // 002C98B3 lea ebp, [ebx+0x18]
    W32(c.esp + 0x14u, c.eax);  // 002C98B6 mov [esp+0x14], eax
    goto loc_002C98C0;  // 002C98BA jmp 0x002C98C0
loc_002C98BC:
    c.eax = R32(c.esp + 0x14u);  // 002C98BC mov eax, [esp+0x14]
loc_002C98C0:
    SetLow16(c.esi, uint32_t(R16(c.eax + c.ebp * 1)));  // 002C98C0 mov si, word ptr [eax+ebp*1]
    if ((c.esi & 0xFFFF) == 0) {  // 002C98C7 jnz 0x002C98E3
        c.eax = 0u;  // 002C98C9 xor eax, eax
        SetLow16(c.eax, uint32_t(R16(c.ebp)));  // 002C98CB mov ax, word ptr [ebp]
        if ((c.eax & 0xFFFF) == 0) goto loc_002C9923;  // 002C98D2 jz 0x002C9923
        Push(c, c.eax);  // 002C98D4 push eax
        CallAt(c, 0x002BFAD0, 0x002C98DA);  // 002C98D5 call 0x002BFAD0
        c.esp = c.esp + 0x4u;  // 002C98DA add esp, 0x04
        W16(c.ebp, uint16_t((c.esi & 0xFFFF)));  // 002C98DD mov word ptr [ebp], si
        goto loc_002C9923;  // 002C98E1 jmp 0x002C9923
    }
    SetLow16(c.eax, uint32_t(R16(c.ebp)));  // 002C98E3 mov ax, word ptr [ebp]
    if ((c.eax & 0xFFFF) == 0) {  // 002C98EA jnz 0x002C98F9
        Push(c, c.ebx);  // 002C98EC push ebx
        c.eax = c.edi;  // 002C98ED mov eax, edi
        CallAt(c, 0x002C3ED0, 0x002C98F4);  // 002C98EF call 0x002C3ED0
        c.esp = c.esp + 0x4u;  // 002C98F4 add esp, 0x04
        goto loc_002C9907;  // 002C98F7 jmp 0x002C9907
    }
    c.eax = (c.eax & 0xFFFF);  // 002C98F9 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002C98FC lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002C98FF shl eax, 0x04
    c.eax = c.eax + 0x965CF0u;  // 002C9902 add eax, 0x965CF0
loc_002C9907:
    c.ecx = (c.esi & 0xFFFF);  // 002C9907 movzx ecx, si
    c.esi = c.ecx + c.ecx * 2;  // 002C990A lea esi, [ecx+ecx*2]
    c.esi = c.esi << 4u;  // 002C990D shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002C9910 add esi, 0x965CF0
    c.ecx = 0xCu;  // 002C9916 mov ecx, 0x0C
    c.edi = c.eax;  // 002C991B mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002C991D rep movsd
    c.edi = R32(c.esp + 0x10u);  // 002C991F mov edi, [esp+0x10]
loc_002C9923:
    c.eax = R32(c.esp + 0x18u);  // 002C9923 mov eax, [esp+0x18]
    c.edi = c.edi + 1u;  // 002C9927 inc edi
    c.ebp = c.ebp + 0x2u;  // 002C9928 add ebp, 0x02
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 002C992D mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002C98BC;  // 002C9931 jl 0x002C98BC
    c.esi = Pop(c);  // 002C9933 pop esi
    c.ebp = Pop(c);  // 002C9934 pop ebp
loc_002C9935:
    c.edi = Pop(c);  // 002C9935 pop edi
    c.ebx = Pop(c);  // 002C9936 pop ebx
    c.esp = c.esp + 0xCu;  // 002C9937 add esp, 0x0C
    return Ret(c);  // 002C993A ret
}

// AnimTree_Setup (002FC670)
// AnimTree_Setup (ebx the tree's index into the tree table 0x95f524 +4, an index past the end taken as 0; the keep
// flag): the tree's name handle made in the game's frame (0x11060), each of its animations (+8, 0x38 bytes each)
// registered through the game import table (0x95f49c +0x858: the handle, the tree, the animation's name and its
// index) and its times (+0x24, +0x2c) cleared, reset (0x2b7e40) unless kept; the tree reset too (0x2b7ad0) unless kept.
// eax as the game's code leaves it
void AnimTree_Setup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F524u);  // 002FC670 mov eax, [0x0095F524]
    c.ecx = R32(c.eax + 0x4u);  // 002FC675 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 002FC678 mov edx, [ecx]
    c.esp = c.esp - 0x20u;  // 002FC67A sub esp, 0x20
    ua = c.ebx; ub = c.edx;
    c.eax = c.ebx;  // 002FC67F mov eax, ebx
    if (ua >= ub) {  // 002FC681 jb 0x002FC685
        c.eax = 0u;  // 002FC683 xor eax, eax
    }
    Push(c, c.ebp);  // 002FC685 push ebp
    c.edx = c.eax + c.eax * 2;  // 002FC686 lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x4u);  // 002FC689 mov eax, [ecx+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 002FC68C mov ecx, [eax+edx*4]
    Push(c, c.edi);  // 002FC68F push edi
    c.edi = c.eax + c.edx * 4;  // 002FC690 lea edi, [eax+edx*4]
    Push(c, c.ecx);  // 002FC693 push ecx
    c.ecx = c.esp + 0xCu;  // 002FC694 lea ecx, [esp+0x0C]
    CallAt(c, 0x00011060, 0x002FC69D);  // 002FC698 call 0x00011060
    c.eax = R32(c.edi + 0x4u);  // 002FC69D mov eax, [edi+0x04]
    c.ebp = 0u;  // 002FC6A0 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_002FC6F5;  // 002FC6A4 jbe 0x002FC6F5
    Push(c, c.esi);  // 002FC6A6 push esi
loc_002FC6A7:
    ua = c.ebp; ub = R32(c.edi + 0x4u);
    c.eax = c.ebp;  // 002FC6AA mov eax, ebp
    if (ua >= ub) {  // 002FC6AC jb 0x002FC6B0
        c.eax = 0u;  // 002FC6AE xor eax, eax
    }
    c.esi = R32(c.edi + 0x8u);  // 002FC6B0 mov esi, [edi+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002FC6B3 imul eax, eax, 0x38
    c.ecx = R32(0x95F49Cu);  // 002FC6B6 mov ecx, [0x0095F49C]
    c.eax = c.eax + c.esi;  // 002FC6BC add eax, esi
    c.esi = c.eax;  // 002FC6BE mov esi, eax
    c.edx = R32(c.esi);  // 002FC6C0 mov edx, [esi]
    c.eax = R32(c.esp + 0xCu);  // 002FC6C2 mov eax, [esp+0x0C]
    Push(c, c.ebp);  // 002FC6C6 push ebp
    Push(c, c.edx);  // 002FC6C7 push edx
    Push(c, c.ebx);  // 002FC6C8 push ebx
    Push(c, c.eax);  // 002FC6C9 push eax
    CallAt(c, R32(c.ecx + 0x858u), 0x002FC6D0);  // 002FC6CA call [ecx+0x858]
    c.eax = 0u;  // 002FC6D0 xor eax, eax
    W32(c.esi + 0x2Cu, c.eax);  // 002FC6D2 mov [esi+0x2C], eax
    W32(c.esi + 0x24u, c.eax);  // 002FC6D5 mov [esi+0x24], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x40u)));  // 002FC6D8 mov al, byte ptr [esp+0x40]
    c.esp = c.esp + 0x10u;  // 002FC6DC add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 002FC6E1 jnz 0x002FC6EC
        Push(c, c.esi);  // 002FC6E3 push esi
        CallAt(c, 0x002B7E40, 0x002FC6E9);  // 002FC6E4 call 0x002B7E40
        c.esp = c.esp + 0x4u;  // 002FC6E9 add esp, 0x04
    }
    c.eax = R32(c.edi + 0x4u);  // 002FC6EC mov eax, [edi+0x04]
    c.ebp = c.ebp + 1u;  // 002FC6EF inc ebp
    if (c.ebp < c.eax) goto loc_002FC6A7;  // 002FC6F2 jb 0x002FC6A7
    c.esi = Pop(c);  // 002FC6F4 pop esi
loc_002FC6F5:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 002FC6F5 mov al, byte ptr [esp+0x2C]
    if ((c.eax & 0xFF) == 0) {  // 002FC6FB jnz 0x002FC708
        Push(c, 0x0u);  // 002FC6FD push 0x00
        Push(c, c.edi);  // 002FC6FF push edi
        CallAt(c, 0x002B7AD0, 0x002FC705);  // 002FC700 call 0x002B7AD0
        c.esp = c.esp + 0x8u;  // 002FC705 add esp, 0x08
    }
    c.edi = Pop(c);  // 002FC708 pop edi
    c.ebp = Pop(c);  // 002FC709 pop ebp
    c.esp = c.esp + 0x20u;  // 002FC70A add esp, 0x20
    return Ret(c);  // 002FC70D ret
}

// Func_00379A10 (00379A10)
// atexit: the 1024 script strings below 0x965ce0 released, last first
void Func_00379A10(X86Context& c) {
    Push(c, c.esi);  // 00379A10 push esi
    Push(c, c.edi);  // 00379A11 push edi
    c.esi = 0x965CE0u;  // 00379A12 mov esi, 0x965CE0
    c.edi = 0x400u;  // 00379A17 mov edi, 0x400
    // 00379A1C lea esp, [esp] (filler)
loc_00379A20:
    c.esi = c.esi - 0x4u;  // 00379A20 sub esi, 0x04
    c.ecx = c.esi;  // 00379A23 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00379A2A);  // 00379A25 call 0x0011D640
    c.edi = c.edi - 1u;  // 00379A2A dec edi
    if (c.edi != 0) goto loc_00379A20;  // 00379A2B jnz 0x00379A20
    c.edi = Pop(c);  // 00379A2D pop edi
    c.esi = Pop(c);  // 00379A2E pop esi
    return Ret(c);  // 00379A2F ret
}

// Func_00379A30 (00379A30)
// atexit: the script string at 0x965ce8 released (a tail jump)
void Func_00379A30(X86Context& c) {
    c.ecx = 0x965CE8u;  // 00379A30 mov ecx, 0x965CE8
    return Jump(c, 0x0011D640);  // 00379A35 jmp 0x0011D640
}

// Func_00379DD0 (00379DD0)
// atexit: the hash map at 0x903ff4 cleared (a tail jump)
void Func_00379DD0(X86Context& c) {
    c.ecx = 0x903FF4u;  // 00379DD0 mov ecx, 0x903FF4
    return Jump(c, 0x00094010);  // 00379DD5 jmp 0x00094010
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024B700) { decomp::exact::XAnim_HasNotetrack(ctx); }
DECOMP_FUNC(00250E70) { decomp::exact::AnimTree_EnsureAnimLoaded(ctx); }
DECOMP_FUNC(002BFAD0) { decomp::exact::AnimTree_FreeInfo(ctx); }
DECOMP_FUNC(002C4310) { decomp::exact::AnimTree_DebugDraw_r(ctx); }
DECOMP_FUNC(002C48C0) { decomp::exact::AnimTree_FreeInactive_r(ctx); }
DECOMP_FUNC(002C9890) { decomp::exact::AnimTree_CopyInfos(ctx); }
DECOMP_FUNC(002FC670) { decomp::exact::AnimTree_Setup(ctx); }
DECOMP_FUNC(00379A10) { decomp::exact::Func_00379A10(ctx); }
DECOMP_FUNC(00379A30) { decomp::exact::Func_00379A30(ctx); }
DECOMP_FUNC(00379DD0) { decomp::exact::Func_00379DD0(ctx); }
