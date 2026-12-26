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

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// CM_Mesh_IntersectRay (000ADF20)
// CM_Mesh_IntersectRay (thiscall, CM_Mesh's vtable slot 5): the nearest triangle the segment start -> end crosses.
// A start outside the mesh's bounding sphere (+0x10 centre, +0x1c radius) needs the segment to head towards the centre
// and to pass within the radius (else 0). Then the box-tree walk over the segment's bounds (kept in the game's frame,
// which the walk reads): triangles whose plane faces the segment (delta . normal below the sign bound) with the ends on
// opposite sides, whose vertex box meets the bounds, nearer than the best so far (from 1) and with the crossing point
// inside the three edges set out (+0 the point, +0x10 the plane) and *triangle. Returns 1 in al on a hit, eax's upper
// bytes as the walk leaves them; ecx and edx as the walk (or the early return) leaves them.
void CM_Mesh_IntersectRay(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000ADF20 push ebp
    c.ebp = c.esp;  // 000ADF21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000ADF23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 000ADF26 sub esp, 0xE4
    c.eax = R32(c.ebp + 0x8u);  // 000ADF2C mov eax, [ebp+0x08]
    c.xmm[5] = M128(c.eax);  // 000ADF2F movaps xmm5, [eax]
    c.edx = R32(0x7CC504u);  // 000ADF32 mov edx, [0x007CC504]
    c.eax = R32(0x7CC508u);  // 000ADF38 mov eax, [0x007CC508]
    Push(c, c.ebx);  // 000ADF3D push ebx
    Push(c, c.esi);  // 000ADF3E push esi
    c.esi = c.ecx;  // 000ADF3F mov esi, ecx
    c.xmm[4] = M128(c.esi + 0x10u);  // 000ADF41 movaps xmm4, [esi+0x10]
    LoadSS(c, 2, R32(c.esi + 0x1Cu));  // 000ADF45 movss xmm2, dword ptr [esi+0x1C]
    c.ecx = R32(0x7CC500u);  // 000ADF4A mov ecx, [0x007CC500]
    SubPs(c.xmm[4], c.xmm[5]);  // 000ADF50 subps xmm4, xmm5
    c.xmm[0] = c.xmm[4];  // 000ADF53 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[4]);  // 000ADF56 mulps xmm0, xmm4
    c.xmm[3] = c.xmm[0];  // 000ADF59 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000ADF5C shufps xmm3, xmm0, 0xAA
    c.xmm[6] = c.xmm[3];  // 000ADF60 movaps xmm6, xmm3
    c.xmm[3] = c.xmm[0];  // 000ADF63 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000ADF66 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000ADF6A addss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 000ADF6E movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000ADF71 shufps xmm2, xmm2, 0x00
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 000ADF75 mulss xmm2, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 000ADF79 addss xmm3, xmm6
    c.xmm[0] = c.xmm[3];  // 000ADF7D movaps xmm0, xmm3
    M128(c.esp + 0xCu) = c.xmm[2];  // 000ADF80 movaps [esp+0x0C], xmm2
    { c.xmm[0].u[0] = sse_cmp(c.xmm[0].f[0], c.xmm[2].f[0], 2); }  // 000ADF85 cmpss xmm0, xmm2, 0x02
    W32(c.esp + 0x30u, c.edx);  // 000ADF8A mov [esp+0x30], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000ADF8E movss [esp+0x0C], xmm0
    c.xmm[0] = M128(c.esp + 0xCu);  // 000ADF94 movaps xmm0, [esp+0x0C]
    Push(c, c.edi);  // 000ADF99 push edi
    c.edi = R32(c.ebp + 0xCu);  // 000ADF9A mov edi, [ebp+0x0C]
    c.xmm[1] = M128(c.edi);  // 000ADF9D movaps xmm1, [edi]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000ADFA0 movmskps edx, xmm0
    W32(c.esp + 0x30u, c.ecx);  // 000ADFA3 mov [esp+0x30], ecx
    c.ecx = R32(0x7CC50Cu);  // 000ADFA7 mov ecx, [0x007CC50C]
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000ADFAD xor dl, 0xFF
    ua = (c.edx & 0xFF); ub = 0x1u;
    SubPs(c.xmm[1], c.xmm[5]);  // 000ADFB3 subps xmm1, xmm5
    M128(c.esp + 0xD0u) = c.xmm[1];  // 000ADFB6 movaps [esp+0xD0], xmm1
    W32(c.esp + 0x38u, c.eax);  // 000ADFBE mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 000ADFC2 mov [esp+0x3C], ecx
    if ((ua & ub) == 0) goto loc_000AE080;  // 000ADFC6 jz 0x000AE080
    c.xmm[0] = c.xmm[4];  // 000ADFCC movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[1]);  // 000ADFCF mulps xmm0, xmm1
    c.xmm[6] = c.xmm[0];  // 000ADFD2 movaps xmm6, xmm0
    ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000ADFD5 shufps xmm6, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 000ADFD9 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000ADFDC shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000ADFE0 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000ADFE4 addss xmm0, xmm6
    c.xmm[6] = M128(0x7CC4F0u);  // 000ADFE8 movaps xmm6, [0x007CC4F0]
    M128(c.esp + 0x10u) = c.xmm[0];  // 000ADFEF movaps [esp+0x10], xmm0
    { c.xmm[6].u[0] = sse_cmp(c.xmm[6].f[0], c.xmm[0].f[0], 2); }  // 000ADFF4 cmpss xmm6, xmm0, 0x02
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 000ADFF9 movss [esp+0x10], xmm6
    c.xmm[0] = M128(c.esp + 0x10u);  // 000ADFFF movaps xmm0, [esp+0x10]
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE004 movmskps eax, xmm0
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 000AE007 xor al, 0xFF
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 000AE00B jnz 0x000AE075
        c.xmm[0] = c.xmm[1];  // 000AE00D movaps xmm0, xmm1
        MulPs(c.xmm[0], c.xmm[1]);  // 000AE010 mulps xmm0, xmm1
        MulPs(c.xmm[1], c.xmm[4]);  // 000AE013 mulps xmm1, xmm4
        c.xmm[6] = c.xmm[0];  // 000AE016 movaps xmm6, xmm0
        ShufPs(c.xmm[6], c.xmm[0], 0xAAu);  // 000AE019 shufps xmm6, xmm0, 0xAA
        c.xmm[7] = c.xmm[0];  // 000AE01D movaps xmm7, xmm0
        ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 000AE020 shufps xmm7, xmm0, 0x55
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000AE024 addss xmm0, xmm7
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000AE028 addss xmm0, xmm6
        c.xmm[4] = c.xmm[1];  // 000AE02C movaps xmm4, xmm1
        ShufPs(c.xmm[4], c.xmm[1], 0xAAu);  // 000AE02F shufps xmm4, xmm1, 0xAA
        c.xmm[6] = c.xmm[1];  // 000AE033 movaps xmm6, xmm1
        ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 000AE036 shufps xmm6, xmm1, 0x55
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 000AE03A addss xmm1, xmm6
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000AE03E addss xmm1, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000AE042 mulss xmm3, xmm0
        c.xmm[4] = c.xmm[1];  // 000AE046 movaps xmm4, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000AE049 mulss xmm2, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000AE04D mulss xmm4, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000AE051 subss xmm3, xmm4
        M128(c.esp + 0x10u) = c.xmm[2];  // 000AE055 movaps [esp+0x10], xmm2
        { c.xmm[3].u[0] = sse_cmp(c.xmm[3].f[0], c.xmm[2].f[0], 2); }  // 000AE05A cmpss xmm3, xmm2, 0x02
        W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 000AE05F movss [esp+0x10], xmm3
        c.xmm[0] = M128(c.esp + 0x10u);  // 000AE065 movaps xmm0, [esp+0x10]
        { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE06A movmskps ecx, xmm0
        SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 000AE06D xor cl, 0xFF
        if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_000AE080;  // 000AE073 jz 0x000AE080
    }
    SetLow8(c.eax, 0u);  // 000AE075 xor al, al
    c.edi = Pop(c);  // 000AE077 pop edi
    c.esi = Pop(c);  // 000AE078 pop esi
    c.ebx = Pop(c);  // 000AE079 pop ebx
    c.esp = c.ebp;  // 000AE07A mov esp, ebp
    c.ebp = Pop(c);  // 000AE07C pop ebp
    return Ret(c, 0x14);  // 000AE07D ret 0x14
loc_000AE080:
    c.xmm[1] = M128(c.edi);  // 000AE080 movaps xmm1, [edi]
    c.ecx = 0u;  // 000AE083 xor ecx, ecx
    W16(0x90A620u, uint16_t((c.ecx & 0xFFFF)));  // 000AE085 mov word ptr [0x0090A620], cx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 000AE08C mov ax, word ptr [esi+0x40]
    c.edx = c.esp + 0xC0u;  // 000AE090 lea edx, [esp+0xC0]
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 000AE097 mov word ptr [0x0090A022], ax
    c.xmm[0] = c.xmm[5];  // 000AE09D movaps xmm0, xmm5
    Push(c, c.edx);  // 000AE0A0 push edx
    c.eax = c.esp + 0x14u;  // 000AE0A1 lea eax, [esp+0x14]
    W8(c.esp + 0x13u, uint8_t((c.ecx & 0xFF)));  // 000AE0A5 mov byte ptr [esp+0x13], cl
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 000AE0A9 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 000AE0B0 mov word ptr [0x0090A024], cx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 000AE0B7 minps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = sse_max(a, b); } }  // 000AE0BA maxps xmm5, xmm1
    Push(c, c.eax);  // 000AE0BD push eax
    c.ecx = c.esi;  // 000AE0BE mov ecx, esi
    M128(c.esp + 0x18u) = c.xmm[0];  // 000AE0C0 movaps [esp+0x18], xmm0
    M128(c.esp + 0xC8u) = c.xmm[5];  // 000AE0C5 movaps [esp+0xC8], xmm5
    W16(0x90A620u, uint16_t(0x3u));  // 000AE0CD mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x000AE0DB);  // 000AE0D6 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_000AE4E8;  // 000AE0DF jz 0x000AE4E8
    goto loc_000AE0F0;  // 000AE0E5 jmp 0x000AE0F0
loc_000AE0E7:
    c.edi = R32(c.ebp + 0xCu);  // 000AE0E7 mov edi, [ebp+0x0C]
    // 000AE0EA lea ebx, [ebx] (filler)
loc_000AE0F0:
    c.ecx = (c.eax & 0xFFFF);  // 000AE0F0 movzx ecx, ax
    c.eax = R32(c.esi + 0x44u);  // 000AE0F3 mov eax, [esi+0x44]
    c.xmm[0] = M128(c.esp + 0xD0u);  // 000AE0F6 movaps xmm0, [esp+0xD0]
    c.edx = c.ecx;  // 000AE0FE mov edx, ecx
    c.edx = c.edx << 4u;  // 000AE100 shl edx, 0x04
    c.eax = c.eax + c.edx;  // 000AE103 add eax, edx
    c.xmm[3] = M128(0x7CC4F0u);  // 000AE105 movaps xmm3, [0x007CC4F0]
    c.edx = c.eax;  // 000AE10C mov edx, eax
    c.ebx = R32(c.edx);  // 000AE10E mov ebx, [edx]
    W32(c.esp + 0x90u, c.ebx);  // 000AE110 mov [esp+0x90], ebx
    c.ebx = R32(c.edx + 0x4u);  // 000AE117 mov ebx, [edx+0x04]
    W32(c.esp + 0x94u, c.ebx);  // 000AE11A mov [esp+0x94], ebx
    c.ebx = R32(c.edx + 0x8u);  // 000AE121 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AE124 mov edx, [edx+0x0C]
    W32(c.esp + 0x9Cu, c.edx);  // 000AE127 mov [esp+0x9C], edx
    c.edx = R32(c.eax);  // 000AE12E mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 000AE130 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 000AE134 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000AE137 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 000AE13B mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AE13E mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000AE141 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 000AE145 mov [esp+0x2C], eax
    c.xmm[5] = M128(c.esp + 0x20u);  // 000AE149 movaps xmm5, [esp+0x20]
    MulPs(c.xmm[0], c.xmm[5]);  // 000AE14E mulps xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 000AE151 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AE154 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000AE158 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000AE15B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AE15F addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AE163 addss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 000AE167 movaps xmm1, xmm3
    M128(c.esp + 0x40u) = c.xmm[0];  // 000AE16A movaps [esp+0x40], xmm0
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 000AE16F cmpss xmm1, xmm0, 0x02
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000AE174 movss [esp+0x40], xmm1
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AE17A movaps xmm0, [esp+0x40]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE17F movmskps edx, xmm0
    ua = (c.edx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x98u, c.ebx);  // 000AE185 mov [esp+0x98], ebx
    if ((ua & ub) != 0) goto loc_000AE4CA;  // 000AE18C jnz 0x000AE4CA
    c.eax = R32(c.ebp + 0x8u);  // 000AE192 mov eax, [ebp+0x08]
    c.xmm[1] = M128(c.eax);  // 000AE195 movaps xmm1, [eax]
    c.xmm[4] = M128(c.edi);  // 000AE198 movaps xmm4, [edi]
    c.xmm[0] = c.xmm[5];  // 000AE19B movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 000AE19E mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000AE1A1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000AE1A4 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000AE1A7 shufps xmm2, xmm0, 0x55
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AE1AB shufps xmm1, xmm0, 0xAA
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AE1AF addss xmm0, xmm2
    c.xmm[2] = M128(c.esp + 0x90u);  // 000AE1B3 movaps xmm2, [esp+0x90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AE1BB addss xmm0, xmm1
    ShufPs(c.xmm[2], c.xmm[2], 0xFFu);  // 000AE1BF shufps xmm2, xmm2, 0xFF
    AddPs(c.xmm[0], c.xmm[2]);  // 000AE1C3 addps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000AE1C6 movaps xmm1, xmm0
    c.xmm[0] = c.xmm[5];  // 000AE1C9 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[4]);  // 000AE1CC mulps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000AE1CF movaps xmm4, xmm0
    c.xmm[6] = c.xmm[0];  // 000AE1D2 movaps xmm6, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000AE1D5 shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 000AE1D9 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 000AE1DD addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AE1E1 addss xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[2]);  // 000AE1E5 addps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 000AE1E8 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000AE1EB mulss xmm2, xmm0
    M128(c.esp + 0x40u) = c.xmm[2];  // 000AE1EF movaps [esp+0x40], xmm2
    { c.xmm[3].u[0] = sse_cmp(c.xmm[3].f[0], c.xmm[2].f[0], 2); }  // 000AE1F4 cmpss xmm3, xmm2, 0x02
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 000AE1F9 movss [esp+0x40], xmm3
    M128(c.esp + 0xE0u) = c.xmm[0];  // 000AE1FF movaps [esp+0xE0], xmm0
    c.xmm[0] = M128(c.esp + 0x40u);  // 000AE207 movaps xmm0, [esp+0x40]
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE20C movmskps edx, xmm0
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_000AE4CA;  // 000AE212 jnz 0x000AE4CA
    c.eax = R32(c.esi + 0x3Cu);  // 000AE218 mov eax, [esi+0x3C]
    c.eax = R32(c.eax + c.ecx * 4);  // 000AE21B mov eax, [eax+ecx*4]
    c.edx = R32(c.esi + 0x34u);  // 000AE21E mov edx, [esi+0x34]
    c.edi = c.eax;  // 000AE221 mov edi, eax
    c.edi = c.edi & 0x3Fu;  // 000AE223 and edi, 0x3F
    c.edi = c.edi << 4u;  // 000AE226 shl edi, 0x04
    c.edi = c.edi + c.edx;  // 000AE229 add edi, edx
    c.ebx = R32(c.edi);  // 000AE22B mov ebx, [edi]
    W32(c.esp + 0x50u, c.ebx);  // 000AE22D mov [esp+0x50], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000AE231 mov ebx, [edi+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 000AE234 mov [esp+0x54], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000AE238 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000AE23B mov edi, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edi);  // 000AE23E mov [esp+0x5C], edi
    c.xmm[0] = M128(c.esp + 0x10u);  // 000AE242 movaps xmm0, [esp+0x10]
    c.edi = c.eax;  // 000AE247 mov edi, eax
    c.edi = c.edi >> 6u;  // 000AE249 shr edi, 0x06
    c.eax = c.eax >> 12u;  // 000AE24C shr eax, 0x0C
    c.edi = c.edi & 0x3Fu;  // 000AE24F and edi, 0x3F
    c.eax = c.eax & 0x3Fu;  // 000AE252 and eax, 0x3F
    c.edi = c.edi << 4u;  // 000AE255 shl edi, 0x04
    c.edi = c.edi + c.edx;  // 000AE258 add edi, edx
    c.eax = c.eax << 4u;  // 000AE25A shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000AE25D add eax, edx
    c.edx = R32(c.eax);  // 000AE25F mov edx, [eax]
    W32(c.esp + 0x58u, c.ebx);  // 000AE261 mov [esp+0x58], ebx
    c.ebx = R32(c.edi);  // 000AE265 mov ebx, [edi]
    c.xmm[7] = M128(c.esp + 0x50u);  // 000AE267 movaps xmm7, [esp+0x50]
    W32(c.esp + 0x80u, c.edx);  // 000AE26C mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x4u);  // 000AE273 mov edx, [eax+0x04]
    W32(c.esp + 0xB0u, c.ebx);  // 000AE276 mov [esp+0xB0], ebx
    c.ebx = R32(c.edi + 0x4u);  // 000AE27D mov ebx, [edi+0x04]
    W32(c.esp + 0x84u, c.edx);  // 000AE280 mov [esp+0x84], edx
    c.edx = R32(c.eax + 0x8u);  // 000AE287 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000AE28A mov eax, [eax+0x0C]
    W32(c.esp + 0xB4u, c.ebx);  // 000AE28D mov [esp+0xB4], ebx
    c.ebx = R32(c.edi + 0x8u);  // 000AE294 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 000AE297 mov edi, [edi+0x0C]
    W32(c.esp + 0x88u, c.edx);  // 000AE29A mov [esp+0x88], edx
    W32(c.esp + 0xB8u, c.ebx);  // 000AE2A1 mov [esp+0xB8], ebx
    W32(c.esp + 0xBCu, c.edi);  // 000AE2A8 mov [esp+0xBC], edi
    c.xmm[3] = M128(c.esp + 0xB0u);  // 000AE2AF movaps xmm3, [esp+0xB0]
    W32(c.esp + 0x8Cu, c.eax);  // 000AE2B7 mov [esp+0x8C], eax
    c.xmm[4] = M128(c.esp + 0x80u);  // 000AE2BE movaps xmm4, [esp+0x80]
    c.xmm[2] = c.xmm[7];  // 000AE2C6 movaps xmm2, xmm7
    c.xmm[6] = c.xmm[7];  // 000AE2C9 movaps xmm6, xmm7
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_min(a, b); } }  // 000AE2CC minps xmm6, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_min(a, b); } }  // 000AE2CF minps xmm6, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a - b; } }  // 000AE2D2 subps xmm6, [esp+0xC0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000AE2DA maxps xmm2, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000AE2DD maxps xmm2, xmm4
    SubPs(c.xmm[0], c.xmm[2]);  // 000AE2E0 subps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_max(a, b); } }  // 000AE2E3 maxps xmm6, xmm0
    { uint32_t ea = (uint32_t)(0x7CC4D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[6].u[i] = sse_cmp(c.xmm[6].f[i], v.f[i], 1); }  // 000AE2E6 cmpps xmm6, [0x007CC4D0], 0x01
    { c.edx = (uint32_t)((c.xmm[6].u[0] >> 31) | (c.xmm[6].u[1] >> 31) << 1 | (c.xmm[6].u[2] >> 31) << 2 | (c.xmm[6].u[3] >> 31) << 3); }  // 000AE2EE movmskps edx, xmm6
    c.edx = c.edx & 0x7u;  // 000AE2F1 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_000AE4CA;  // 000AE2F7 jnz 0x000AE4CA
    c.xmm[0] = c.xmm[1];  // 000AE2FD movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xE0u);  // 000AE300 subss xmm0, [esp+0xE0]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000AE309 divss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000AE30D movaps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 000AE310 movaps xmm1, [esp+0x30]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000AE315 movaps [esp+0x40], xmm0
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 000AE31A cmpss xmm1, xmm0, 0x02
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000AE31F movss [esp+0x40], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 000AE325 movaps xmm1, [esp+0x40]
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 000AE32A movmskps eax, xmm1
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 000AE32D xor al, 0xFF
    ua = (c.eax & 0xFF); ub = 0x1u;
    M128(c.esp + 0xA0u) = c.xmm[0];  // 000AE331 movaps [esp+0xA0], xmm0
    if ((ua & ub) == 0) goto loc_000AE4CA;  // 000AE339 jz 0x000AE4CA
    c.edx = R32(c.ebp + 0x8u);  // 000AE33F mov edx, [ebp+0x08]
    c.eax = R32(c.edx);  // 000AE342 mov eax, [edx]
    c.xmm[1] = c.xmm[0];  // 000AE344 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000AE347 shufps xmm1, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 000AE34B movaps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0xD0u);  // 000AE34E movaps xmm1, [esp+0xD0]
    MulPs(c.xmm[1], c.xmm[0]);  // 000AE356 mulps xmm1, xmm0
    W32(c.esp + 0x60u, c.eax);  // 000AE359 mov [esp+0x60], eax
    c.eax = R32(c.edx + 0x4u);  // 000AE35D mov eax, [edx+0x04]
    W32(c.esp + 0x64u, c.eax);  // 000AE360 mov [esp+0x64], eax
    c.eax = R32(c.edx + 0x8u);  // 000AE364 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000AE367 mov edx, [edx+0x0C]
    W32(c.esp + 0x68u, c.eax);  // 000AE36A mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.edx);  // 000AE36E mov [esp+0x6C], edx
    c.xmm[0] = M128(c.esp + 0x60u);  // 000AE372 movaps xmm0, [esp+0x60]
    AddPs(c.xmm[0], c.xmm[1]);  // 000AE377 addps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000AE37A movaps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[3]);  // 000AE37D subps xmm2, xmm3
    c.xmm[1] = c.xmm[7];  // 000AE380 movaps xmm1, xmm7
    SubPs(c.xmm[1], c.xmm[3]);  // 000AE383 subps xmm1, xmm3
    c.xmm[7] = c.xmm[2];  // 000AE386 movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0xC9u);  // 000AE389 shufps xmm7, xmm2, 0xC9
    c.xmm[6] = c.xmm[1];  // 000AE38D movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0xC9u);  // 000AE390 shufps xmm6, xmm1, 0xC9
    MulPs(c.xmm[6], c.xmm[2]);  // 000AE394 mulps xmm6, xmm2
    MulPs(c.xmm[1], c.xmm[7]);  // 000AE397 mulps xmm1, xmm7
    SubPs(c.xmm[1], c.xmm[6]);  // 000AE39A subps xmm1, xmm6
    SubPs(c.xmm[3], c.xmm[4]);  // 000AE39D subps xmm3, xmm4
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000AE3A0 shufps xmm1, xmm1, 0xC9
    MulPs(c.xmm[1], c.xmm[5]);  // 000AE3A4 mulps xmm1, xmm5
    c.xmm[2] = c.xmm[1];  // 000AE3A7 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000AE3AA shufps xmm2, xmm1, 0xAA
    c.xmm[6] = c.xmm[1];  // 000AE3AE movaps xmm6, xmm1
    ShufPs(c.xmm[6], c.xmm[1], 0x55u);  // 000AE3B1 shufps xmm6, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 000AE3B5 addss xmm1, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000AE3B9 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000AE3BD movaps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[4]);  // 000AE3C0 subps xmm2, xmm4
    c.xmm[6] = c.xmm[3];  // 000AE3C3 movaps xmm6, xmm3
    ShufPs(c.xmm[6], c.xmm[3], 0xC9u);  // 000AE3C6 shufps xmm6, xmm3, 0xC9
    MulPs(c.xmm[6], c.xmm[2]);  // 000AE3CA mulps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 000AE3CD movaps xmm7, xmm2
    ShufPs(c.xmm[7], c.xmm[2], 0xC9u);  // 000AE3D0 shufps xmm7, xmm2, 0xC9
    MulPs(c.xmm[3], c.xmm[7]);  // 000AE3D4 mulps xmm3, xmm7
    c.xmm[2] = c.xmm[3];  // 000AE3D7 movaps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[6]);  // 000AE3DA subps xmm2, xmm6
    M128(c.esp + 0x70u) = c.xmm[0];  // 000AE3DD movaps [esp+0x70], xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 000AE3E2 shufps xmm2, xmm2, 0xC9
    MulPs(c.xmm[2], c.xmm[5]);  // 000AE3E6 mulps xmm2, xmm5
    c.xmm[3] = c.xmm[2];  // 000AE3E9 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xAAu);  // 000AE3EC shufps xmm3, xmm2, 0xAA
    c.xmm[6] = c.xmm[2];  // 000AE3F0 movaps xmm6, xmm2
    ShufPs(c.xmm[6], c.xmm[2], 0x55u);  // 000AE3F3 shufps xmm6, xmm2, 0x55
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 000AE3F7 addss xmm2, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000AE3FB addss xmm2, xmm3
    c.xmm[3] = M128(c.esp + 0x50u);  // 000AE3FF movaps xmm3, [esp+0x50]
    SubPs(c.xmm[0], c.xmm[3]);  // 000AE404 subps xmm0, xmm3
    c.xmm[6] = c.xmm[0];  // 000AE407 movaps xmm6, xmm0
    SubPs(c.xmm[4], c.xmm[3]);  // 000AE40A subps xmm4, xmm3
    ShufPs(c.xmm[6], c.xmm[0], 0xC9u);  // 000AE40D shufps xmm6, xmm0, 0xC9
    c.xmm[3] = c.xmm[4];  // 000AE411 movaps xmm3, xmm4
    ShufPs(c.xmm[4], c.xmm[3], 0xC9u);  // 000AE414 shufps xmm4, xmm3, 0xC9
    MulPs(c.xmm[4], c.xmm[0]);  // 000AE418 mulps xmm4, xmm0
    MulPs(c.xmm[3], c.xmm[6]);  // 000AE41B mulps xmm3, xmm6
    c.xmm[0] = c.xmm[3];  // 000AE41E movaps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[4]);  // 000AE421 subps xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0xC9u);  // 000AE424 shufps xmm0, xmm0, 0xC9
    MulPs(c.xmm[0], c.xmm[5]);  // 000AE428 mulps xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 000AE42B movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 000AE42E movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 000AE431 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 000AE435 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000AE439 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000AE43D addss xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 000AE441 shufps xmm0, xmm2, 0x00
    ShufPs(c.xmm[0], c.xmm[1], 0x08u);  // 000AE445 shufps xmm0, xmm1, 0x08
    { uint32_t ea = (uint32_t)(0x7CC4D0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 000AE449 cmpps xmm0, [0x007CC4D0], 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 000AE451 movmskps eax, xmm0
    if (((c.eax & 0xFF) & 0x7u) != 0) goto loc_000AE4CA;  // 000AE456 jnz 0x000AE4CA
    c.eax = R32(c.esp + 0xA4u);  // 000AE458 mov eax, [esp+0xA4]
    c.edx = R32(c.esp + 0xA0u);  // 000AE45F mov edx, [esp+0xA0]
    c.edi = R32(c.esp + 0x20u);  // 000AE466 mov edi, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 000AE46A mov [esp+0x30], edx
    c.edx = R32(c.esp + 0xA8u);  // 000AE46E mov edx, [esp+0xA8]
    W32(c.esp + 0x34u, c.eax);  // 000AE475 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0xACu);  // 000AE479 mov eax, [esp+0xAC]
    W32(c.esp + 0x38u, c.edx);  // 000AE480 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 000AE484 mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x10u);  // 000AE488 mov eax, [ebp+0x10]
    c.edx = c.eax + 0x10u;  // 000AE48B lea edx, [eax+0x10]
    W32(c.edx, c.edi);  // 000AE48E mov [edx], edi
    c.edi = R32(c.esp + 0x24u);  // 000AE490 mov edi, [esp+0x24]
    W32(c.edx + 0x4u, c.edi);  // 000AE494 mov [edx+0x04], edi
    c.edi = R32(c.esp + 0x28u);  // 000AE497 mov edi, [esp+0x28]
    W32(c.edx + 0x8u, c.edi);  // 000AE49B mov [edx+0x08], edi
    c.edi = R32(c.esp + 0x2Cu);  // 000AE49E mov edi, [esp+0x2C]
    W32(c.edx + 0xCu, c.edi);  // 000AE4A2 mov [edx+0x0C], edi
    c.edx = R32(c.esp + 0x70u);  // 000AE4A5 mov edx, [esp+0x70]
    W32(c.eax, c.edx);  // 000AE4A9 mov [eax], edx
    c.edx = R32(c.esp + 0x74u);  // 000AE4AB mov edx, [esp+0x74]
    W32(c.eax + 0x4u, c.edx);  // 000AE4AF mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x78u);  // 000AE4B2 mov edx, [esp+0x78]
    W32(c.eax + 0x8u, c.edx);  // 000AE4B6 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x7Cu);  // 000AE4B9 mov edx, [esp+0x7C]
    W32(c.eax + 0xCu, c.edx);  // 000AE4BD mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x14u);  // 000AE4C0 mov eax, [ebp+0x14]
    W32(c.eax, c.ecx);  // 000AE4C3 mov [eax], ecx
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 000AE4C5 mov byte ptr [esp+0x0F], 0x01
loc_000AE4CA:
    c.ecx = c.esp + 0xC0u;  // 000AE4CA lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 000AE4D1 push ecx
    c.edx = c.esp + 0x14u;  // 000AE4D2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 000AE4D6 push edx
    c.ecx = c.esi;  // 000AE4D7 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x000AE4DE);  // 000AE4D9 call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_000AE0E7;  // 000AE4E2 jnz 0x000AE0E7
loc_000AE4E8:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 000AE4E8 mov al, byte ptr [esp+0x0F]
    c.edi = Pop(c);  // 000AE4EC pop edi
    c.esi = Pop(c);  // 000AE4ED pop esi
    c.ebx = Pop(c);  // 000AE4EE pop ebx
    c.esp = c.ebp;  // 000AE4EF mov esp, ebp
    c.ebp = Pop(c);  // 000AE4F1 pop ebp
    return Ret(c, 0x14);  // 000AE4F2 ret 0x14
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000ADF20) { decomp::exact::CM_Mesh_IntersectRay(ctx); }
