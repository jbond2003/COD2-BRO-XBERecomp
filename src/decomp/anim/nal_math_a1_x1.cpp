// anim/nal_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Mat44_InverseRigid (00086AE0)
// Mat44_InverseRigid: the inverse of a rigid matrix (ecx: rotation rows, translation at +0x30) into out: the
// rotation transposed and the translation turned back and negated, the last column (0, 0, 0, 1); xmm0..xmm6 as
// the game leaves them
void Mat44_InverseRigid(X86Context& c) {
    Push(c, c.ebp);  // 00086AE0 push ebp
    c.ebp = c.esp;  // 00086AE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00086AE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 00086AE6 sub esp, 0x40
    LoadSS(c, 0, R32(c.ecx));  // 00086AE9 movss xmm0, dword ptr [ecx]
    LoadSS(c, 5, R32(c.ecx + 0x4u));  // 00086AED movss xmm5, dword ptr [ecx+0x04]
    LoadSS(c, 6, R32(c.ecx + 0x8u));  // 00086AF2 movss xmm6, dword ptr [ecx+0x08]
    LoadSS(c, 4, R32(c.ecx));  // 00086AF7 movss xmm4, dword ptr [ecx]
    LoadSS(c, 3, R32(c.ecx + 0x34u));  // 00086AFB movss xmm3, dword ptr [ecx+0x34]
    LoadSS(c, 2, R32(c.ecx + 0x30u));  // 00086B00 movss xmm2, dword ptr [ecx+0x30]
    LoadSS(c, 1, R32(0x83EB20u));  // 00086B05 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 00086B0D movss [esp], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 00086B12 movss xmm0, dword ptr [ecx+0x10]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00086B17 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 00086B1D movss xmm0, dword ptr [ecx+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 00086B22 mov eax, [ebp+0x08]
    c.edx = R32(c.esp);  // 00086B25 mov edx, [esp]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00086B28 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00086B2E movss xmm0, dword ptr [ecx+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00086B33 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00086B39 movss xmm0, dword ptr [ecx+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00086B3E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00086B44 movss xmm0, dword ptr [ecx+0x24]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00086B49 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00086B4F movss xmm1, dword ptr [ecx+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00086B54 mulss xmm1, xmm6
    LoadSS(c, 6, R32(c.ecx + 0x18u));  // 00086B58 movss xmm6, dword ptr [ecx+0x18]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00086B5D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00086B63 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00086B68 mulss xmm2, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 00086B6C movss xmm4, dword ptr [ecx+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00086B71 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 00086B77 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 00086B7C mulss xmm3, xmm5
    LoadSS(c, 5, R32(c.ecx + 0x14u));  // 00086B80 movss xmm5, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00086B85 addss xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x34u));  // 00086B89 movss xmm3, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00086B8E addss xmm1, xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00086B92 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 00086B98 movss xmm0, dword ptr [ecx+0x28]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00086B9D movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 00086BA3 xorps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 00086BA6 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00086BA9 subss xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00086BAD movss xmm1, dword ptr [ecx+0x38]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00086BB2 movss [esp+0x30], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x30u));  // 00086BB8 movss xmm2, dword ptr [ecx+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00086BBD mulss xmm1, xmm6
    LoadSS(c, 6, R32(c.ecx + 0x28u));  // 00086BC1 movss xmm6, dword ptr [ecx+0x28]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00086BC6 mulss xmm2, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x20u));  // 00086BCA movss xmm4, dword ptr [ecx+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 00086BCF mulss xmm3, xmm5
    LoadSS(c, 5, R32(c.ecx + 0x24u));  // 00086BD3 movss xmm5, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00086BD8 addss xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x34u));  // 00086BDC movss xmm3, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00086BE1 addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00086BE5 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00086BE8 subss xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00086BEC movss xmm1, dword ptr [ecx+0x38]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00086BF1 movss [esp+0x34], xmm2
    LoadSS(c, 2, R32(c.ecx + 0x30u));  // 00086BF7 movss xmm2, dword ptr [ecx+0x30]
    c.ecx = c.eax;  // 00086BFC mov ecx, eax
    W32(c.ecx, c.edx);  // 00086BFE mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 00086C00 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00086C04 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00086C07 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00086C0B mov [ecx+0x08], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00086C0E movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00086C14 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 00086C18 mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x10u);  // 00086C1B mov edx, [esp+0x10]
    c.ecx = c.eax + 0x10u;  // 00086C1F lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00086C22 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 00086C24 mov edx, [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00086C28 mulss xmm1, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 00086C2C mulss xmm3, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00086C30 addss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00086C34 mulss xmm2, xmm4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00086C38 movss [esp+0x1C], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00086C3E movss [esp+0x2C], xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00086C44 addss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00086C48 subss xmm0, xmm1
    W32(c.ecx + 0x4u, c.edx);  // 00086C4C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 00086C4F mov edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00086C53 movss [esp+0x38], xmm0
    W32(c.ecx + 0x8u, c.edx);  // 00086C59 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00086C5C mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 00086C60 mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x20u);  // 00086C63 mov edx, [esp+0x20]
    c.ecx = c.eax + 0x20u;  // 00086C67 lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 00086C6A mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00086C6C mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 00086C70 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 00086C73 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 00086C77 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00086C7A mov edx, [esp+0x2C]
    W32(c.ecx + 0xCu, c.edx);  // 00086C7E mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x30u);  // 00086C81 mov edx, [esp+0x30]
    c.ecx = c.eax + 0x30u;  // 00086C85 lea ecx, [eax+0x30]
    W32(c.ecx, c.edx);  // 00086C88 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00086C8A mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 00086C8E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00086C91 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 00086C95 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00086C98 mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 00086C9C mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 00086C9F mov esp, ebp
    c.ebp = Pop(c);  // 00086CA1 pop ebp
    return Ret(c, 0x4);  // 00086CA2 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00086AE0) { decomp::exact::Mat44_InverseRigid(ctx); }
