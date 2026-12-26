// game / bg_pmove, agent 3 round 15: the prone check (0x2DC6F0).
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

// st(i) of the x87 stack
inline double& ST_a3_r15(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r15(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r15(c, 0));
    x87_pop(c);
}

// BG_CheckProneValid (002DC6F0): checks a prone body fits (eax: a dead body's mask instead of the player's; arguments:
// the client, the origin, the radius, the yaw, three optional outs, the trace function, the length and two flags):
// traces at the feet and the head along the yaw (0x2A2AF0) with the caller's trace, the debug lines (0x2B2F20) when
// 0x950BCC is set, the pitch of the body (0x2A11F0) and its roll checked; returns 1 with the height difference and the
// two angles in the outs
void BG_CheckProneValid(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002DC6F0 push ebp
    c.ebp = c.esp;  // 002DC6F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DC6F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 002DC6F6 sub esp, 0xD4
    c.xmm[1] = X86Xmm{};  // 002DC6FC xorps xmm1, xmm1
    c.ecx = 0u;  // 002DC6FF xor ecx, ecx
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 002DC701 neg eax; 002DC703 sbb eax, eax (cf: eax was not 0)
    c.eax = c.eax & 0xFF010000u;  // 002DC705 and eax, 0xFF010000
    c.eax = c.eax + 0x1810011u;  // 002DC70A add eax, 0x1810011
    Push(c, c.ebx);  // 002DC70F push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002DC710 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 002DC713 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x18u);  // 002DC717 mov eax, [ebp+0x18]
    ua = c.eax; ub = c.ecx;
    Push(c, c.esi);  // 002DC71C push esi
    Push(c, c.edi);  // 002DC71D push edi
    W32(c.esp + 0xD0u, c.ecx);  // 002DC71E mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.ecx);  // 002DC725 mov [esp+0xD4], ecx
    if (ua != ub) {  // 002DC72C jz 0x002DC732
        W32(c.eax, c.xmm[1].u[0]);  // 002DC72E movss [eax], xmm1
    }
    c.eax = R32(c.ebp + 0x1Cu);  // 002DC732 mov eax, [ebp+0x1C]
    if (c.eax != c.ecx) {  // 002DC737 jz 0x002DC73D
        W32(c.eax, c.xmm[1].u[0]);  // 002DC739 movss [eax], xmm1
    }
    c.eax = R32(c.ebp + 0x20u);  // 002DC73D mov eax, [ebp+0x20]
    if (c.eax != c.ecx) {  // 002DC742 jz 0x002DC748
        W32(c.eax, c.xmm[1].u[0]);  // 002DC744 movss [eax], xmm1
    }
    LoadSS(c, 0, R32(0x83F0ACu));  // 002DC748 movss xmm0, dword ptr [0x0083F0AC]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002DC750 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002DC759 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002DC762 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 002DC76B movss xmm0, dword ptr [0x0083ECD0]
    c.eax = c.esp + 0x24u;  // 002DC773 lea eax, [esp+0x24]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002DC777 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DC77D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002DC783 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002DC789 movss xmm0, dword ptr [ebp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB60u);  // 002DC78E subss xmm0, [0x0083EB60]
    Push(c, c.eax);  // 002DC796 push eax
    c.ecx = c.esp + 0x34u;  // 002DC797 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 002DC79B push ecx
    c.esi = c.esp + 0x9Cu;  // 002DC79C lea esi, [esp+0x9C]
    c.edi = c.esp + 0x5Cu;  // 002DC7A3 lea edi, [esp+0x5C]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002DC7A7 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DC7AD movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002DC7B3 movss [esp+0x40], xmm1
    CallAt(c, 0x002A2AF0, 0x002DC7BE);  // 002DC7B9 call 0x002A2AF0
    c.edi = R32(c.esp + 0x28u);  // 002DC7BE mov edi, [esp+0x28]
    c.edx = R32(c.ebp + 0x8u);  // 002DC7C2 mov edx, [ebp+0x08]
    LoadSS(c, 3, R32(0x83EF04u));  // 002DC7C5 movss xmm3, dword ptr [0x0083EF04]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002DC7CD movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 002DC7D3 movss xmm2, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002DC7D9 movss xmm0, dword ptr [esp+0x34]
    c.esi = R32(c.ebp + 0x24u);  // 002DC7DF mov esi, [ebp+0x24]
    Push(c, c.edi);  // 002DC7E2 push edi
    Push(c, c.edx);  // 002DC7E3 push edx
    c.eax = c.esp + 0x40u;  // 002DC7E4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 002DC7E8 push eax
    c.ecx = c.esp + 0x84u;  // 002DC7E9 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 002DC7F0 push ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002DC7F1 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx));  // 002DC7F5 addss xmm1, [ebx]
    c.edx = c.esp + 0x98u;  // 002DC7F9 lea edx, [esp+0x98]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002DC800 mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebx + 0x4u));  // 002DC804 addss xmm2, [ebx+0x04]
    Push(c, c.edx);  // 002DC809 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002DC80A mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 002DC80E addss xmm0, [ebx+0x08]
    c.eax = c.esp + 0x7Cu;  // 002DC813 lea eax, [esp+0x7C]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 002DC817 movss [esp+0x7C], xmm1
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002DC81D movss [esp+0x4C], xmm1
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002DC823 movss [esp+0x80], xmm2
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 002DC82C movss [esp+0x50], xmm2
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002DC832 movss xmm2, dword ptr [ebp+0x10]
    c.xmm[1] = c.xmm[0];  // 002DC837 movaps xmm1, xmm0
    Push(c, c.eax);  // 002DC83A push eax
    c.ecx = c.esp + 0xC0u;  // 002DC83B lea ecx, [esp+0xC0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002DC842 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002DC846 subss xmm1, xmm2
    Push(c, c.ecx);  // 002DC84A push ecx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002DC84B movss [esp+0x8C], xmm0
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 002DC854 movss [esp+0x5C], xmm1
    CallAt(c, c.esi, 0x002DC85C);  // 002DC85A call esi
    LoadSS(c, 0, R32(0x83EB20u));  // 002DC85C movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x24u;  // 002DC864 add esp, 0x24
    if (c.xmm[0].f[0] > F(c.esp + 0xC0u)) {  // 002DC86F jbe 0x002DC89A
        LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DC871 movss xmm0, dword ptr [esp+0xA0]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DC87A movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA4u));  // 002DC880 movss xmm0, dword ptr [esp+0xA4]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DC889 movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA8u));  // 002DC88F movss xmm0, dword ptr [esp+0xA8]
        goto loc_002DC8B8;  // 002DC898 jmp 0x002DC8B8
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002DC89A movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002DC8A0 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002DC8A6 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DC8AC movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DC8B2 movss xmm0, dword ptr [esp+0x38]
loc_002DC8B8:
    c.eax = R32(c.esp + 0xDCu);  // 002DC8B8 mov eax, [esp+0xDC]
    ua = ((c.eax >> 8) & 0xFF);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);  // 002DC8C1 subss xmm0, [0x0083ECD0]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DC8C9 movss [esp+0x50], xmm0
    if (ua == 0) {  // 002DC8CF jnz 0x002DC8D5
        if ((c.eax & 0xFF) == 0) goto loc_002DC8E0;  // 002DC8D3 jz 0x002DC8E0
    }
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DC8D5 movss xmm0, dword ptr [ebx+0x08]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DC8DA movss [esp+0x50], xmm0
loc_002DC8E0:
    c.eax = R32(0x950BCCu);  // 002DC8E0 mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002DC8E7 jz 0x002DC90C
        c.edx = R32(0x9509A4u);  // 002DC8E9 mov edx, [0x009509A4]
        Push(c, 0x0u);  // 002DC8EF push 0x00
        Push(c, 0x1u);  // 002DC8F1 push 0x01
        Push(c, 0x1u);  // 002DC8F3 push 0x01
        Push(c, c.edx);  // 002DC8F5 push edx
        c.eax = c.esp + 0x70u;  // 002DC8F6 lea eax, [esp+0x70]
        Push(c, 0x82EADCu);  // 002DC8FA push 0x82EADC
        Push(c, c.eax);  // 002DC8FF push eax
        c.eax = c.esp + 0x48u;  // 002DC900 lea eax, [esp+0x48]
        CallAt(c, 0x002B2F20, 0x002DC909);  // 002DC904 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DC909 add esp, 0x18
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002DC90C mov ecx, [ebp+0x08]
    LoadSS(c, 0, R32(c.ebp + 0x28u));  // 002DC90F movss xmm0, dword ptr [ebp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);  // 002DC914 subss xmm0, [0x0083ECD0]
    Push(c, c.edi);  // 002DC91C push edi
    Push(c, c.ecx);  // 002DC91D push ecx
    c.xmm[1] = c.xmm[0];  // 002DC91E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 002DC921 mulss xmm1, [esp+0x2C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx));  // 002DC927 addss xmm1, [ebx]
    c.xmm[2] = c.xmm[0];  // 002DC92B movaps xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 002DC92E mulss xmm0, [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 002DC934 addss xmm0, [ebx+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 002DC939 mulss xmm2, [esp+0x30]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebx + 0x4u));  // 002DC93F addss xmm2, [ebx+0x04]
    c.edx = c.esp + 0x38u;  // 002DC944 lea edx, [esp+0x38]
    Push(c, c.edx);  // 002DC948 push edx
    c.eax = c.esp + 0x7Cu;  // 002DC949 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 002DC94D push eax
    c.ecx = c.esp + 0x90u;  // 002DC94E lea ecx, [esp+0x90]
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 002DC955 movss [esp+0x70], xmm1
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002DC95B movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002DC961 movss xmm1, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002DC966 addss xmm0, xmm1
    Push(c, c.ecx);  // 002DC96A push ecx
    c.edx = c.esp + 0x74u;  // 002DC96B lea edx, [esp+0x74]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 002DC96F movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002DC975 movss xmm0, dword ptr [esp+0x64]
    Push(c, c.edx);  // 002DC97B push edx
    c.eax = c.esp + 0xB8u;  // 002DC97C lea eax, [esp+0xB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DC983 subss xmm0, xmm1
    Push(c, c.eax);  // 002DC987 push eax
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002DC988 movss [esp+0x80], xmm2
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 002DC991 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DC997 movss [esp+0x54], xmm0
    CallAt(c, c.esi, 0x002DC99F);  // 002DC99D call esi
    LoadSS(c, 0, R32(0x83EB20u));  // 002DC99F movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x1Cu;  // 002DC9A7 add esp, 0x1C
    if (c.xmm[0].f[0] > F(c.esp + 0xC0u)) {  // 002DC9B2 jbe 0x002DC9DD
        LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002DC9B4 movss xmm0, dword ptr [esp+0xA0]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DC9BD movss [esp+0x54], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA4u));  // 002DC9C3 movss xmm0, dword ptr [esp+0xA4]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002DC9CC movss [esp+0x58], xmm0
        LoadSS(c, 0, R32(c.esp + 0xA8u));  // 002DC9D2 movss xmm0, dword ptr [esp+0xA8]
        goto loc_002DC9FB;  // 002DC9DB jmp 0x002DC9FB
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002DC9DD movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DC9E3 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002DC9E9 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002DC9EF movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DC9F5 movss xmm0, dword ptr [esp+0x38]
loc_002DC9FB:
    c.eax = R32(c.esp + 0xDCu);  // 002DC9FB mov eax, [esp+0xDC]
    ua = ((c.eax >> 8) & 0xFF);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);  // 002DCA04 subss xmm0, [0x0083ECD0]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002DCA0C movss [esp+0x5C], xmm0
    if (ua == 0) {  // 002DCA12 jnz 0x002DCA18
        if ((c.eax & 0xFF) == 0) goto loc_002DCA23;  // 002DCA16 jz 0x002DCA23
    }
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DCA18 movss xmm0, dword ptr [ebx+0x08]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002DCA1D movss [esp+0x5C], xmm0
loc_002DCA23:
    c.eax = R32(0x950BCCu);  // 002DCA23 mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002DCA2A jz 0x002DCA4F
        c.ecx = R32(0x9509A4u);  // 002DCA2C mov ecx, [0x009509A4]
        Push(c, 0x0u);  // 002DCA32 push 0x00
        Push(c, 0x1u);  // 002DCA34 push 0x01
        Push(c, 0x1u);  // 002DCA36 push 0x01
        Push(c, c.ecx);  // 002DCA38 push ecx
        c.edx = c.esp + 0x70u;  // 002DCA39 lea edx, [esp+0x70]
        Push(c, 0x82EADCu);  // 002DCA3D push 0x82EADC
        Push(c, c.edx);  // 002DCA42 push edx
        c.eax = c.esp + 0x48u;  // 002DCA43 lea eax, [esp+0x48]
        CallAt(c, 0x002B2F20, 0x002DCA4C);  // 002DCA47 call 0x002B2F20
        c.esp = c.esp + 0x18u;  // 002DCA4C add esp, 0x18
    }
    LoadSS(c, 2, R32(c.ebx + 0x8u));  // 002DCA4F movss xmm2, dword ptr [ebx+0x08]
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 002DCA54 movss xmm1, dword ptr [ebx+0x04]
    LoadSS(c, 0, R32(c.ebx));  // 002DCA59 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 002DCA5D subss xmm0, [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4Cu);  // 002DCA63 subss xmm1, [esp+0x4C]
    W32(c.esp + 0x9Cu, c.xmm[2].u[0]);  // 002DCA69 movss [esp+0x9C], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x50u);  // 002DCA72 subss xmm2, [esp+0x50]
    c.esi = c.esp + 0x24u;  // 002DCA78 lea esi, [esp+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DCA7C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002DCA82 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002DCA88 movss [esp+0x2C], xmm2
    CallAt(c, 0x002A11F0, 0x002DCA93);  // 002DCA8E call 0x002A11F0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002DCA93 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002DCA9B cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 002DCA9F and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002DCAA4 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002DCAA8 mulss xmm0, [0x0083EBD4]
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DCAB7 movss [esp+0x1C], xmm0
    if (fa > fb) {  // 002DCABD jbe 0x002DCACD
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002DCABF subss xmm0, [0x0083EBCC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DCAC7 movss [esp+0x1C], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 002DCACD movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 002DCAD3 subss xmm0, [esp+0x54]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DCAD9 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002DCADF movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 002DCAE5 subss xmm0, [esp+0x58]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DCAEB movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002DCAF1 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 002DCAF7 subss xmm0, [esp+0x5C]
    c.esi = c.esp + 0x24u;  // 002DCAFD lea esi, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DCB01 movss [esp+0x2C], xmm0
    CallAt(c, 0x002A11F0, 0x002DCB0C);  // 002DCB07 call 0x002A11F0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002DCB0C mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002DCB14 cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002DCB18 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002DCB1E cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002DCB22 mulss xmm0, [0x0083EBD4]
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002DCB31 movss [esp+0x18], xmm0
    if (fa > fb) {  // 002DCB37 jbe 0x002DCB47
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002DCB39 subss xmm0, [0x0083EBCC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002DCB41 movss [esp+0x18], xmm0
    }
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002DCB47 fld [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002DCB4B movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002DCB51 fsub [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 002DCB55 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x002DCB60);  // 002DCB5B call 0x0033ACDA
    FstpF_a3_r15(c, c.esp + 0x18u);  // 002DCB60 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002DCB64 fld [esp+0x18]
    LoadSS(c, 2, R32(0x83EBCCu));  // 002DCB68 movss xmm2, dword ptr [0x0083EBCC]
    FstpF_a3_r15(c, c.esp + 0x18u);  // 002DCB70 fstp [esp+0x18]
    x87_push(c, double(F(0x83EB60u)));  // 002DCB74 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002DCB7A movss xmm0, dword ptr [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002DCB80 fld [esp+0x18]
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 002DCB84 fcomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 002DCB86 fstp st0
    if (da > db) {  // 002DCB88 jbe 0x002DCB8E
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002DCB8A subss xmm0, xmm2
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 002DCB8E movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DCB99 jbe 0x002DCB9F
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002DCB9B addss xmm0, xmm2
    }
    LoadSS(c, 1, R32(0x83F0A8u));  // 002DCB9F movss xmm1, dword ptr [0x0083F0A8]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002DCBAA jbe 0x002DCBCE
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002DCBAC movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DCBB2 subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002DCBB6 mulss xmm0, [0x0083EBD8]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002DCBBE cvttss2si edx, xmm0
        c.edx = c.edx & 0xFFFFu;  // 002DCBC2 and edx, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 002DCBC8 cvtsi2ss xmm0, edx
        goto loc_002DCBFA;  // 002DCBCC jmp 0x002DCBFA
    }
    LoadSS(c, 1, R32(0x83EDA0u));  // 002DCBCE movss xmm1, dword ptr [0x0083EDA0]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002DCC15;  // 002DCBD9 jbe 0x002DCC15
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002DCBDB movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DCBE1 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002DCBE5 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002DCBED cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 002DCBF1 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002DCBF6 cvtsi2ss xmm0, eax
loc_002DCBFA:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002DCBFA mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 002DCC09 jbe 0x002DCC0F
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002DCC0B subss xmm0, xmm2
    }
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002DCC0F movss [esp+0x20], xmm0
loc_002DCC15:
    c.eax = R32(c.ebp + 0x18u);  // 002DCC15 mov eax, [ebp+0x18]
    if (c.eax != 0) {  // 002DCC1A jz 0x002DCC2E
        LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 002DCC1C movss xmm0, dword ptr [esp+0x9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 002DCC25 subss xmm0, [ebx+0x08]
        W32(c.eax, c.xmm[0].u[0]);  // 002DCC2A movss [eax], xmm0
    }
    c.eax = R32(c.ebp + 0x1Cu);  // 002DCC2E mov eax, [ebp+0x1C]
    if (c.eax != 0) {  // 002DCC33 jz 0x002DCC3F
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002DCC35 movss xmm0, dword ptr [esp+0x1C]
        W32(c.eax, c.xmm[0].u[0]);  // 002DCC3B movss [eax], xmm0
    }
    c.eax = R32(c.ebp + 0x20u);  // 002DCC3F mov eax, [ebp+0x20]
    if (c.eax != 0) {  // 002DCC44 jz 0x002DCC50
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 002DCC46 movss xmm0, dword ptr [esp+0x20]
        W32(c.eax, c.xmm[0].u[0]);  // 002DCC4C movss [eax], xmm0
    }
    c.edi = Pop(c);  // 002DCC50 pop edi
    c.esi = Pop(c);  // 002DCC51 pop esi
    c.eax = 0x1u;  // 002DCC52 mov eax, 0x01
    c.ebx = Pop(c);  // 002DCC57 pop ebx
    c.esp = c.ebp;  // 002DCC58 mov esp, ebp
    c.ebp = Pop(c);  // 002DCC5A pop ebp
    return Ret(c);  // 002DCC5B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002DC6F0) { decomp::BG_CheckProneValid(ctx); }
