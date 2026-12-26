// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// UIText_SetScale (003205C0)
// a text's scale (+0x38) set to (x, y, 0), then its lines laid out; eax the layout's
void UIText_SetScale(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 003205C0 movss xmm0, dword ptr [ecx+0x38]
    c.xmm[2] = X86Xmm{};  // 003205C5 xorps xmm2, xmm2
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 003205C8 movss xmm1, dword ptr [esp+0x04]
    c.esp = c.esp - 0xCu;  // 003205CE sub esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 003205D4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003205D8 jp 0x003205E4
        LoadSS(c, 0, R32(0x83EB20u));  // 003205DA movss xmm0, dword ptr [0x0083EB20]
        goto loc_003205EC;  // 003205E2 jmp 0x003205EC
    }
    c.xmm[0] = c.xmm[1];  // 003205E4 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x38u);  // 003205E7 divss xmm0, [ecx+0x38]
loc_003205EC:
    W32(c.esp, c.xmm[1].u[0]);  // 003205EC movss [esp], xmm1
    c.eax = R32(c.esp);  // 003205F1 mov eax, [esp]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 003205F4 movss xmm1, dword ptr [esp+0x14]
    W32(c.ecx + 0x38u, c.eax);  // 003205FA mov [ecx+0x38], eax
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003205FD movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 00320603 mov edx, [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00320607 movss [esp+0x08], xmm2
    c.eax = R32(c.esp + 0x8u);  // 0032060D mov eax, [esp+0x08]
    W32(c.ecx + 0x3Cu, c.edx);  // 00320611 mov [ecx+0x3C], edx
    Push(c, c.ebx);  // 00320614 push ebx
    W32(c.ecx + 0x40u, c.eax);  // 00320615 mov [ecx+0x40], eax
    c.eax = R32(c.ecx + 0x78u);  // 00320618 mov eax, [ecx+0x78]
    c.ebx = 0u;  // 0032061B xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 0032061F push esi
    if (int32_t(ua) <= 0) goto loc_00320672;  // 00320620 jle 0x00320672
    Push(c, c.ebp);  // 00320622 push ebp
    c.esi = 0u;  // 00320623 xor esi, esi
    Push(c, c.edi);  // 00320625 push edi
    goto loc_00320630;  // 00320626 jmp 0x00320630
loc_00320630:
    c.eax = R32(c.ecx + 0x80u);  // 00320630 mov eax, [ecx+0x80]
    c.edi = R32(c.eax + c.esi * 1 + 0x1Cu);  // 00320636 mov edi, [eax+esi*1+0x1C]
    c.eax = c.eax + c.esi;  // 0032063A add eax, esi
    c.edx = 0u;  // 0032063C xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00320665;  // 00320640 jle 0x00320665
loc_00320642:
    c.edi = R32(c.eax + 0x18u);  // 00320642 mov edi, [eax+0x18]
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + c.edx * 4 + 0x2u)))));  // 00320645 movsx ebp, word ptr [edi+edx*4+0x02]
    c.edi = c.edi + c.edx * 4 + 0x2u;  // 0032064A lea edi, [edi+edx*4+0x02]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 0032064E cvtsi2ss xmm1, ebp
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00320652 mulss xmm1, xmm0
    c.ebp = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00320656 cvttss2si ebp, xmm1
    W16(c.edi, uint16_t((c.ebp & 0xFFFF)));  // 0032065A mov word ptr [edi], bp
    c.edi = R32(c.eax + 0x1Cu);  // 0032065D mov edi, [eax+0x1C]
    c.edx = c.edx + 1u;  // 00320660 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00320642;  // 00320663 jl 0x00320642
loc_00320665:
    c.eax = R32(c.ecx + 0x78u);  // 00320665 mov eax, [ecx+0x78]
    c.ebx = c.ebx + 1u;  // 00320668 inc ebx
    c.esi = c.esi + 0x20u;  // 00320669 add esi, 0x20
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00320630;  // 0032066E jl 0x00320630
    c.edi = Pop(c);  // 00320670 pop edi
    c.ebp = Pop(c);  // 00320671 pop ebp
loc_00320672:
    c.esi = c.ecx;  // 00320672 mov esi, ecx
    CallAt(c, 0x003202E0, 0x00320679);  // 00320674 call 0x003202E0
    c.esi = Pop(c);  // 00320679 pop esi
    c.ebx = Pop(c);  // 0032067A pop ebx
    c.esp = c.esp + 0xCu;  // 0032067B add esp, 0x0C
    return Ret(c, 0x8);  // 0032067E ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003205C0) { decomp::exact::UIText_SetScale(ctx); }
