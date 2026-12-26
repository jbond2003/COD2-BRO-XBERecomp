// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Cvar_Toggle_f (0029E4D0)
// Cvar_Toggle_f: "toggle <cvar>" sets it to 1 when its integer is 0, else 0 ("%i"); "toggle <cvar> <a> <b> ..." sets
// it to the value after the one it has, or to the first listed when it has none of them (the last listed has none
// after it: "", as the game reads past the arguments). Nothing with no cvar named. The game keeps the cvar's text in
// ecx's pushed slot, so ecx comes back as that text (or as it came in, with one or no arguments).
void Cvar_Toggle_f(X86Context& c) {
    bool below = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0029E4D0 push ecx
    c.eax = R32(0x934248u);  // 0029E4D1 mov eax, [0x00934248]
    ua = c.eax; ub = 0x2u;
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0029E5F5;  // 0029E4D9 jl 0x0029E5F5
    Push(c, c.esi);  // 0029E4DF push esi
    if (ua == ub) {  // 0029E4E0 jnz 0x0029E538
        c.eax = R32(0x92DF94u);  // 0029E4E2 mov eax, [0x0092DF94]
        Push(c, c.eax);  // 0029E4E7 push eax
        CallAt(c, 0x00299710, 0x0029E4ED);  // 0029E4E8 call 0x00299710
        c.xmm[0] = X86Xmm{};  // 0029E4ED xorps xmm0, xmm0
        c.esp = c.esp + 0x4u;  // 0029E4F0 add esp, 0x04
        if (c.eax != 0) {  // 0029E4F5 jz 0x0029E4FC
            LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0029E4F7 movss xmm0, dword ptr [eax+0x1C]
        }
        c.ecx = R32(0x934248u);  // 0029E4FC mov ecx, [0x00934248]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0029E502 cvttss2si eax, xmm0
        c.eax = 0u - c.eax;  // 0029E506 neg eax
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0029E508 sbb eax, eax
        c.eax = c.eax + 1u;  // 0029E50A inc eax
        ua = c.ecx; ub = 0x1u;
        c.esi = 0x82DFEBu;  // 0029E50E mov esi, 0x82DFEB
        if (ua > ub) {  // 0029E513 jbe 0x0029E51B
            c.esi = R32(0x92DF94u);  // 0029E515 mov esi, [0x0092DF94]
        }
        Push(c, 0x0u);  // 0029E51B push 0x00
        Push(c, c.eax);  // 0029E51D push eax
        Push(c, 0x82DED4u);  // 0029E51E push 0x82DED4
        CallAt(c, 0x002A93D0, 0x0029E528);  // 0029E523 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 0029E528 add esp, 0x08
        Push(c, c.eax);  // 0029E52B push eax
        Push(c, c.esi);  // 0029E52C push esi
        CallAt(c, 0x0029C030, 0x0029E532);  // 0029E52D call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0029E532 add esp, 0x0C
        c.esi = Pop(c);  // 0029E535 pop esi
        c.ecx = Pop(c);  // 0029E536 pop ecx
        return Ret(c);  // 0029E537 ret
    }
    ua = c.eax; ub = 0x1u;
    c.eax = 0x82DFEBu;  // 0029E53B mov eax, 0x82DFEB
    if (ua > ub) {  // 0029E540 jbe 0x0029E547
        c.eax = R32(0x92DF94u);  // 0029E542 mov eax, [0x0092DF94]
    }
    Push(c, c.eax);  // 0029E547 push eax
    CallAt(c, 0x00299710, 0x0029E54D);  // 0029E548 call 0x00299710
    c.esp = c.esp + 0x4u;  // 0029E54D add esp, 0x04
    if (c.eax == 0) {  // 0029E552 jnz 0x0029E55E
        W32(c.esp + 0x4u, 0x82DFEBu);  // 0029E554 mov dword ptr [esp+0x04], 0x82DFEB
        goto loc_0029E565;  // 0029E55C jmp 0x0029E565
    }
    c.ecx = R32(c.eax + 0x4u);  // 0029E55E mov ecx, [eax+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 0029E561 mov [esp+0x04], ecx
loc_0029E565:
    Push(c, c.ebx);  // 0029E565 push ebx
    Push(c, c.ebp);  // 0029E566 push ebp
    c.ebp = R32(0x934248u);  // 0029E567 mov ebp, [0x00934248]
    Push(c, c.edi);  // 0029E56D push edi
    c.edi = 0x2u;  // 0029E56E mov edi, 0x02
    c.edx = c.ebp - 0x1u;  // 0029E573 lea edx, [ebp-0x01]
    if (int32_t(c.edx) <= int32_t(c.edi)) goto loc_0029E5C6;  // 0029E578 jle 0x0029E5C6
    // 0029E57A lea ebx, [ebx] (filler)
loc_0029E580:
    ua = c.edi; ub = c.ebp;
    c.esi = 0x82DFEBu;  // 0029E582 mov esi, 0x82DFEB
    if (ua < ub) {  // 0029E587 jnb 0x0029E590
        c.esi = R32(c.edi * 4 + 0x92DF90u);  // 0029E589 mov esi, [edi*4+0x92DF90]
    }
    c.eax = R32(c.esp + 0x10u);  // 0029E590 mov eax, [esp+0x10]
loc_0029E594:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 0029E594 mov bl, byte ptr [eax]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 0029E596 mov cl, bl
    below = (c.ebx & 0xFF) < uint32_t(R8(c.esi));
    if ((c.ebx & 0xFF) != uint32_t(R8(c.esi))) goto loc_0029E5B8;  // 0029E59A jnz 0x0029E5B8
    if ((c.ecx & 0xFF) != 0) {  // 0029E59E jz 0x0029E5B4
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0029E5A0 mov bl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 0029E5A3 mov cl, bl
        below = (c.ebx & 0xFF) < uint32_t(R8(c.esi + 0x1u));
        if ((c.ebx & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_0029E5B8;  // 0029E5A8 jnz 0x0029E5B8
        c.eax = c.eax + 0x2u;  // 0029E5AA add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029E5AD add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_0029E594;  // 0029E5B2 jnz 0x0029E594
    }
    c.eax = 0u;  // 0029E5B4 xor eax, eax
    goto loc_0029E5BD;  // 0029E5B6 jmp 0x0029E5BD
loc_0029E5B8:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
loc_0029E5BD:
    if (c.eax == 0) goto loc_0029E5F7;  // 0029E5BF jz 0x0029E5F7
    c.edi = c.edi + 1u;  // 0029E5C1 inc edi
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_0029E580;  // 0029E5C4 jl 0x0029E580
loc_0029E5C6:
    ua = c.ebp; ub = 0x2u;
    c.ecx = 0x82DFEBu;  // 0029E5C9 mov ecx, 0x82DFEB
    if (ua > ub) {  // 0029E5CE jbe 0x0029E5D6
        c.ecx = R32(0x92DF98u);  // 0029E5D0 mov ecx, [0x0092DF98]
    }
    ua = c.ebp; ub = 0x1u;
    c.eax = 0x82DFEBu;  // 0029E5D9 mov eax, 0x82DFEB
    if (ua > ub) {  // 0029E5DE jbe 0x0029E5E5
        c.eax = R32(0x92DF94u);  // 0029E5E0 mov eax, [0x0092DF94]
    }
    Push(c, 0x0u);  // 0029E5E5 push 0x00
    Push(c, c.ecx);  // 0029E5E7 push ecx
    Push(c, c.eax);  // 0029E5E8 push eax
    CallAt(c, 0x0029C030, 0x0029E5EE);  // 0029E5E9 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E5EE add esp, 0x0C
    c.edi = Pop(c);  // 0029E5F1 pop edi
    c.ebp = Pop(c);  // 0029E5F2 pop ebp
    c.ebx = Pop(c);  // 0029E5F3 pop ebx
    c.esi = Pop(c);  // 0029E5F4 pop esi
loc_0029E5F5:
    c.ecx = Pop(c);  // 0029E5F5 pop ecx
    return Ret(c);  // 0029E5F6 ret
loc_0029E5F7:
    c.eax = c.edi + 0x1u;  // 0029E5F7 lea eax, [edi+0x01]
    if (c.eax >= c.ebp) {  // 0029E5FC jb 0x0029E605
        c.eax = 0x82DFEBu;  // 0029E5FE mov eax, 0x82DFEB
        goto loc_0029E60C;  // 0029E603 jmp 0x0029E60C
    }
    c.eax = R32(c.eax * 4 + 0x92DF90u);  // 0029E605 mov eax, [eax*4+0x92DF90]
loc_0029E60C:
    ua = c.ebp; ub = 0x1u;
    c.ecx = 0x82DFEBu;  // 0029E60F mov ecx, 0x82DFEB
    if (ua > ub) {  // 0029E614 jbe 0x0029E61C
        c.ecx = R32(0x92DF94u);  // 0029E616 mov ecx, [0x0092DF94]
    }
    Push(c, 0x0u);  // 0029E61C push 0x00
    Push(c, c.eax);  // 0029E61E push eax
    Push(c, c.ecx);  // 0029E61F push ecx
    CallAt(c, 0x0029C030, 0x0029E625);  // 0029E620 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0029E625 add esp, 0x0C
    c.edi = Pop(c);  // 0029E628 pop edi
    c.ebp = Pop(c);  // 0029E629 pop ebp
    c.ebx = Pop(c);  // 0029E62A pop ebx
    c.esi = Pop(c);  // 0029E62B pop esi
    c.ecx = Pop(c);  // 0029E62C pop ecx
    return Ret(c);  // 0029E62D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0029E4D0) { decomp::exact::Cvar_Toggle_f(ctx); }
