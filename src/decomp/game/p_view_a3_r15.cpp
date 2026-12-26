// game / p_view, agent 3 round 15: the player's damage feedback (0x253B30).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n15.h) and autotest.py.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// P_DamageFeedback (00253B30): the player's damage feedback (argument: the entity; its client at +0x23C): for a client
// under move type 4 with damage taken (+0x5D4) and health (+0x580), the blend (+0x4F0) raised by count*100/health (at
// most 0x7F, capped at 0x83EB8C), the damage's pitch and yaw (+0xF0, +0xF4) from its direction (+0x5D8, 0x2A0850) or
// 0xFF with no direction (+0x5E4); a rumble (0x2A80B0, 0xC0 and the health percent) at most once every 700 ms (+0x634)
// unless god mode; then the damage event count (+0xEC) bumped and the damage fields cleared
void P_DamageFeedback(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 00253B30 sub esp, 0x0C
    Push(c, c.ebx);  // 00253B33 push ebx
    Push(c, c.esi);  // 00253B34 push esi
    c.esi = R32(c.esp + 0x18u);  // 00253B35 mov esi, [esp+0x18]
    c.ebx = R32(c.esi + 0x23Cu);  // 00253B39 mov ebx, [esi+0x23C]
    if (int32_t(R32(c.ebx + 0x24u)) >= int32_t(0x4u)) goto loc_00253C9B;  // 00253B43 jnl 0x00253C9B
    c.eax = R32(c.ebx + 0x5D4u);  // 00253B49 mov eax, [ebx+0x5D4]
    if (int32_t(c.eax) <= 0) goto loc_00253C9B;  // 00253B51 jle 0x00253C9B
    c.ecx = R32(c.ebx + 0x580u);  // 00253B57 mov ecx, [ebx+0x580]
    if (int32_t(c.ecx) <= 0) goto loc_00253C9B;  // 00253B5F jle 0x00253C9B
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x64u));  // 00253B65 imul eax, eax, 0x64
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00253B68 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x253B69, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x253B69, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x253B69, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00253B69 idiv ecx
    Push(c, c.ebp);  // 00253B6B push ebp
    c.ebp = c.eax;  // 00253B6C mov ebp, eax
    if (int32_t(c.ebp) > int32_t(0x7Fu)) {  // 00253B71 jle 0x00253B78
        c.ebp = 0x7Fu;  // 00253B73 mov ebp, 0x7F
    }
    LoadSS(c, 1, R32(0x83EB8Cu));  // 00253B78 movss xmm1, dword ptr [0x0083EB8C]
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00253B80 cvtsi2ss xmm0, ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x4F0u));  // 00253B84 addss xmm0, [ebx+0x4F0]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.ebx + 0x4F0u, c.xmm[0].u[0]);  // 00253B8F movss [ebx+0x4F0], xmm0
    if (fa > fb) {  // 00253B97 jbe 0x00253BA1
        W32(c.ebx + 0x4F0u, c.xmm[1].u[0]);  // 00253B99 movss [ebx+0x4F0], xmm1
    }
    c.eax = R32(c.ebx + 0x5E4u);  // 00253BA1 mov eax, [ebx+0x5E4]
    if (c.eax != 0) {  // 00253BA9 jz 0x00253BC2
        c.eax = 0xFFu;  // 00253BAB mov eax, 0xFF
        W32(c.ebx + 0xF0u, c.eax);  // 00253BB0 mov [ebx+0xF0], eax
        W32(c.ebx + 0x5E4u, 0x0u);  // 00253BB6 mov dword ptr [ebx+0x5E4], 0x00
        goto loc_00253C01;  // 00253BC0 jmp 0x00253C01
    }
    Push(c, c.edi);  // 00253BC2 push edi
    c.esi = c.ebx + 0x5D8u;  // 00253BC3 lea esi, [ebx+0x5D8]
    c.edi = c.esp + 0x10u;  // 00253BC9 lea edi, [esp+0x10]
    CallAt(c, 0x002A0850, 0x00253BD2);  // 00253BCD call 0x002A0850
    LoadSS(c, 0, R32(0x83EFF0u));  // 00253BD2 movss xmm0, dword ptr [0x0083EFF0]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00253BDA movss xmm1, dword ptr [esp+0x10]
    c.esi = R32(c.esp + 0x20u);  // 00253BE0 mov esi, [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00253BE4 mulss xmm1, xmm0
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00253BE8 cvttss2si eax, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00253BEC movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00253BF2 mulss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00253BF6 cvttss2si ecx, xmm1
    W32(c.ebx + 0xF0u, c.ecx);  // 00253BFA mov [ebx+0xF0], ecx
    c.edi = Pop(c);  // 00253C00 pop edi
loc_00253C01:
    W32(c.ebx + 0xF4u, c.eax);  // 00253C01 mov [ebx+0xF4], eax
    c.edx = R32(c.esi + 0x23Cu);  // 00253C07 mov edx, [esi+0x23C]
    c.eax = R32(0x98540Cu);  // 00253C0D mov eax, [0x0098540C]
    if (int32_t(c.eax) <= int32_t(R32(c.edx + 0x634u))) goto loc_00253C7D;  // 00253C18 jle 0x00253C7D
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x1u) != 0) goto loc_00253C7D;  // 00253C21 jnz 0x00253C7D
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx + 0x100u)));  // 00253C23 cvtsi2ss xmm0, [ebx+0x100]
    c.xmm[1].f[0] = float(int32_t(R32(c.ebx + 0x108u)));  // 00253C2B cvtsi2ss xmm1, [ebx+0x108]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00253C33 divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB90u));  // 00253C37 mulss xmm0, [0x0083EB90]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00253C3F cvttss2si eax, xmm0
    if (int32_t(c.eax) < 0) {  // 00253C45 jnl 0x00253C4B
        c.eax = 0u;  // 00253C47 xor eax, eax
        goto loc_00253C55;  // 00253C49 jmp 0x00253C55
    }
    if (int32_t(c.eax) <= int32_t(0x64u)) goto loc_00253C55;  // 00253C4E jle 0x00253C55
    c.eax = 0x64u;  // 00253C50 mov eax, 0x64
loc_00253C55:
    Push(c, c.eax);  // 00253C55 push eax
    Push(c, 0xC0u);  // 00253C56 push 0xC0
    c.eax = c.esi;  // 00253C5B mov eax, esi
    CallAt(c, 0x002A80B0, 0x00253C62);  // 00253C5D call 0x002A80B0
    c.ecx = R32(0x98540Cu);  // 00253C62 mov ecx, [0x0098540C]
    c.edx = R32(c.esi + 0x23Cu);  // 00253C68 mov edx, [esi+0x23C]
    c.esp = c.esp + 0x8u;  // 00253C6E add esp, 0x08
    c.ecx = c.ecx + 0x2BCu;  // 00253C71 add ecx, 0x2BC
    W32(c.edx + 0x634u, c.ecx);  // 00253C77 mov [edx+0x634], ecx
loc_00253C7D:
    c.eax = R32(c.ebx + 0xECu);  // 00253C7D mov eax, [ebx+0xEC]
    c.eax = c.eax + 1u;  // 00253C83 inc eax
    W32(c.ebx + 0xF8u, c.ebp);  // 00253C84 mov [ebx+0xF8], ebp
    W32(c.ebx + 0xECu, c.eax);  // 00253C8A mov [ebx+0xEC], eax
    W32(c.ebx + 0x5D4u, 0x0u);  // 00253C90 mov dword ptr [ebx+0x5D4], 0x00
    c.ebp = Pop(c);  // 00253C9A pop ebp
loc_00253C9B:
    c.esi = Pop(c);  // 00253C9B pop esi
    c.ebx = Pop(c);  // 00253C9C pop ebx
    c.esp = c.esp + 0xCu;  // 00253C9D add esp, 0x0C
    return Ret(c);  // 00253CA0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00253B30) { decomp::P_DamageFeedback(ctx); }
