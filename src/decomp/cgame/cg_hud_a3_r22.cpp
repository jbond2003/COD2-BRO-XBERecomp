// cgame / cg_hud, agent 3 round 22: small functions (0x317C10).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// HUD_MeterUpdate (00317C10): (ecx the meter; ret 8) each of its 0x84 slots faded toward shown or hidden and method
// 0x60 called
void HUD_MeterUpdate(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00317C10 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 00317C16 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 00317C1E movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 00317C26 push ebx
    Push(c, c.ebp);  // 00317C27 push ebp
    Push(c, c.esi);  // 00317C28 push esi
    c.ebp = c.ecx;  // 00317C29 mov ebp, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x10u)));  // 00317C2B mov cl, byte ptr [esp+0x10]
    Push(c, c.edi);  // 00317C2F push edi
    c.edi = c.ebp + 0x8u;  // 00317C30 lea edi, [ebp+0x08]
    c.ebx = 0x84u;  // 00317C33 mov ebx, 0x84
    goto loc_00317C40;  // 00317C38 jmp 0x00317C40
loc_00317C40:
    c.edx = R32(c.edi);  // 00317C40 mov edx, [edi]
    if (c.edx == 0) goto loc_00317CDC;  // 00317C44 jz 0x00317CDC
    ua = (c.ecx & 0xFF);
    c.xmm[1] = c.xmm[2];  // 00317C4C movaps xmm1, xmm2
    if (ua == 0) {  // 00317C4F jnz 0x00317C54
        c.xmm[1] = c.xmm[3];  // 00317C51 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00317C54 mov eax, [edx+0x28]
    c.esi = 0u;  // 00317C57 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00317CC6;  // 00317C5B jbe 0x00317CC6
    c.ecx = c.ecx;  // 00317C5D lea ecx, [ecx]
loc_00317C60:
    c.eax = R32(c.edx + 0x20u);  // 00317C60 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317C63 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00317C66 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317C6B subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00317C6F mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00317C73 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00317C77 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00317C7C movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317C81 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00317C85 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00317C89 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00317C8D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317C92 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317C97 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00317C9B mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00317C9F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317CA3 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00317CA8 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317CAD subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00317CB1 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00317CB5 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00317CB9 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 00317CBE mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317CC1 inc esi
    if (c.esi < c.eax) goto loc_00317C60;  // 00317CC4 jb 0x00317C60
loc_00317CC6:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00317CC6 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317CCB subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00317CCF mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00317CD3 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00317CD7 movss [edx+0x14], xmm4
loc_00317CDC:
    c.edi = c.edi + 0x4u;  // 00317CDC add edi, 0x04
    c.ebx = c.ebx - 1u;  // 00317CDF dec ebx
    if (c.ebx != 0) goto loc_00317C40;  // 00317CE0 jnz 0x00317C40
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.ebp + 0x218u);  // 00317CE8 mov ecx, [ebp+0x218]
    if (ua != 0) {  // 00317CEE jz 0x00317D09
        c.edx = R32(c.ecx);  // 00317CF0 mov edx, [ecx]
        c.edi = Pop(c);  // 00317CF2 pop edi
        c.esi = Pop(c);  // 00317CF3 pop esi
        c.ebp = Pop(c);  // 00317CF4 pop ebp
        c.ebx = Pop(c);  // 00317CF5 pop ebx
        W32(c.esp + 0x8u, 0x3F333333u);  // 00317CF6 mov dword ptr [esp+0x08], 0x3F333333
        W32(c.esp + 0x4u, 0x3F066666u);  // 00317CFE mov dword ptr [esp+0x04], 0x3F066666
        return Jump(c, R32(c.edx + 0x5Cu));  // 00317D06 jmp [edx+0x5C]
    }
    c.eax = R32(c.ecx);  // 00317D09 mov eax, [ecx]
    Push(c, 0x3F333333u);  // 00317D0B push 0x3F333333
    CallAt(c, R32(c.eax + 0x60u), 0x00317D13);  // 00317D10 call [eax+0x60]
    c.edi = Pop(c);  // 00317D13 pop edi
    c.esi = Pop(c);  // 00317D14 pop esi
    c.ebp = Pop(c);  // 00317D15 pop ebp
    c.ebx = Pop(c);  // 00317D16 pop ebx
    return Ret(c, 0x8);  // 00317D17 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00317C10) { decomp::HUD_MeterUpdate(ctx); }
