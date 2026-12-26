// script / script_wait, agent 1 round 95: the waits of the mission scripts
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

// Scr_WaitExact (0011E4B0): (the seconds) the script's thread waits as long as the word says; ended meanwhile, it throws
void Scr_WaitExact(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0011E4B0 movss xmm0, dword ptr [esp+0x04]
    W32(0x922124u, c.xmm[0].u[0]);  // 0011E4B6 movss [0x00922124], xmm0
    CallAt(c, 0x0011D950, 0x0011E4C3);  // 0011E4BE call 0x0011D950
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E4C3 mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E4CA jz 0x0011E4E3
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0011E4CC mov al, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E4D0 push 0x88AC80
        c.ecx = c.esp + 0x8u;  // 0011E4D5 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0011E4D9 push ecx
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0011E4DA mov byte ptr [esp+0x0C], al
        CallAt(c, 0x001F2302, 0x0011E4E3);  // 0011E4DE call 0x001F2302
    }
    return Ret(c);  // 0011E4E3 ret
}

// Scr_Wait (0011E4F0): (the seconds) the same, the time first spread by the hook [0x922238]
void Scr_Wait(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0011E4F0 movss xmm0, dword ptr [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC90u));  // 0011E4F6 mulss xmm0, [0x0083EC90]
    c.eax = R32(c.esp + 0x4u);  // 0011E4FE mov eax, [esp+0x04]
    Push(c, c.ecx);  // 0011E502 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0011E503 movss [esp], xmm0
    Push(c, c.eax);  // 0011E508 push eax
    CallAt(c, R32(0x922238u), 0x0011E50F);  // 0011E509 call [0x00922238]
    c.esp = c.esp + 0x8u;  // 0011E50F add esp, 0x08
    FstpF(c, 0x922124u);  // 0011E512 fstp [0x00922124]
    CallAt(c, 0x0011D950, 0x0011E51D);  // 0011E518 call 0x0011D950
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E51D mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E524 jz 0x0011E53D
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0011E526 mov cl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E52A push 0x88AC80
        c.edx = c.esp + 0x8u;  // 0011E52F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011E533 push edx
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0011E534 mov byte ptr [esp+0x0C], cl
        CallAt(c, 0x001F2302, 0x0011E53D);  // 0011E538 call 0x001F2302
    }
    return Ret(c);  // 0011E53D ret
}

// Scr_WaitFrames (0011E540): (the frames) the script's thread waits a number of frames (0x11D990); ended meanwhile, it throws
void Scr_WaitFrames(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E540 mov eax, [esp+0x04]
    W32(0x922128u, c.eax);  // 0011E544 mov [0x00922128], eax
    CallAt(c, 0x0011D990, 0x0011E54E);  // 0011E549 call 0x0011D990
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E54E mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E555 jz 0x0011E56E
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0011E557 mov cl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E55B push 0x88AC80
        c.edx = c.esp + 0x8u;  // 0011E560 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011E564 push edx
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0011E565 mov byte ptr [esp+0x0C], cl
        CallAt(c, 0x001F2302, 0x0011E56E);  // 0011E569 call 0x001F2302
    }
    return Ret(c);  // 0011E56E ret
}

// Scr_WaitTill (0011E570): (the object, the key and one more word) the thread waits for one notify of an object without a timeout; at once back without an object
void Scr_WaitTill(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E570 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0011E574 push ebx
    c.ebx = 0u;  // 0011E575 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_0011E5D6;  // 0011E579 jz 0x0011E5D6
    c.xmm[0] = X86Xmm{};  // 0011E57B xorps xmm0, xmm0
    W32(0x922134u, c.eax);  // 0011E57E mov [0x00922134], eax
    c.eax = R32(c.esp + 0xCu);  // 0011E583 mov eax, [esp+0x0C]
    W32(0x922E6Cu, c.ebx);  // 0011E587 mov [0x00922E6C], ebx
    W32(0x922130u, c.eax);  // 0011E58D mov [0x00922130], eax
    W32(0x922120u, c.ebx);  // 0011E592 mov [0x00922120], ebx
    W32(0x92212Cu, c.ebx);  // 0011E598 mov [0x0092212C], ebx
    W32(0x922E60u, c.ebx);  // 0011E59E mov [0x00922E60], ebx
    W8(0x922E5Cu, uint8_t((c.ebx & 0xFF)));  // 0011E5A4 mov byte ptr [0x00922E5C], bl
    W32(0x922138u, c.xmm[0].u[0]);  // 0011E5AA movss [0x00922138], xmm0
    CallAt(c, 0x0011D9D0, 0x0011E5B7);  // 0011E5B2 call 0x0011D9D0
    if (uint32_t(R8(0x922164u)) == (c.ebx & 0xFF)) goto loc_0011E5D6;  // 0011E5BD jz 0x0011E5D6
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011E5BF mov cl, byte ptr [esp+0x08]
    Push(c, 0x88AC80u);  // 0011E5C3 push 0x88AC80
    c.edx = c.esp + 0xCu;  // 0011E5C8 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011E5CC push edx
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 0011E5CD mov byte ptr [esp+0x10], cl
    CallAt(c, 0x001F2302, 0x0011E5D6);  // 0011E5D1 call 0x001F2302
loc_0011E5D6:
    c.ebx = Pop(c);  // 0011E5D6 pop ebx
    return Ret(c);  // 0011E5D7 ret
}

// Scr_WaitTillTimeout (0011E5E0): (the object, the key, one more word and the seconds) the same with a timeout
void Scr_WaitTillTimeout(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E5E0 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0011E5E4 push ebx
    c.ebx = 0u;  // 0011E5E5 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_0011E649;  // 0011E5E9 jz 0x0011E649
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0011E5EB movss xmm0, dword ptr [esp+0x10]
    W32(0x922134u, c.eax);  // 0011E5F1 mov [0x00922134], eax
    c.eax = R32(c.esp + 0xCu);  // 0011E5F6 mov eax, [esp+0x0C]
    W32(0x922E6Cu, c.ebx);  // 0011E5FA mov [0x00922E6C], ebx
    W32(0x922130u, c.eax);  // 0011E600 mov [0x00922130], eax
    W32(0x922120u, c.ebx);  // 0011E605 mov [0x00922120], ebx
    W32(0x92212Cu, c.ebx);  // 0011E60B mov [0x0092212C], ebx
    W32(0x922E60u, c.ebx);  // 0011E611 mov [0x00922E60], ebx
    W8(0x922E5Cu, uint8_t((c.ebx & 0xFF)));  // 0011E617 mov byte ptr [0x00922E5C], bl
    W32(0x922138u, c.xmm[0].u[0]);  // 0011E61D movss [0x00922138], xmm0
    CallAt(c, 0x0011D9D0, 0x0011E62A);  // 0011E625 call 0x0011D9D0
    if (uint32_t(R8(0x922164u)) == (c.ebx & 0xFF)) goto loc_0011E649;  // 0011E630 jz 0x0011E649
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0011E632 mov cl, byte ptr [esp+0x08]
    Push(c, 0x88AC80u);  // 0011E636 push 0x88AC80
    c.edx = c.esp + 0xCu;  // 0011E63B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0011E63F push edx
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 0011E640 mov byte ptr [esp+0x10], cl
    CallAt(c, 0x001F2302, 0x0011E649);  // 0011E644 call 0x001F2302
loc_0011E649:
    c.ebx = Pop(c);  // 0011E649 pop ebx
    return Ret(c);  // 0011E64A ret
}

// Scr_WaitTillAnyOf (0011E650): (the object and four words) the thread waits for any of up to four notifies of an object (0x922E5C 1)
void Scr_WaitTillAnyOf(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E650 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0011E654 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0011E658 mov edx, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 0011E65C xorps xmm0, xmm0
    W32(0x922134u, c.eax);  // 0011E65F mov [0x00922134], eax
    c.eax = R32(c.esp + 0x10u);  // 0011E664 mov eax, [esp+0x10]
    W32(0x922130u, c.ecx);  // 0011E668 mov [0x00922130], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011E66E mov ecx, [esp+0x14]
    W32(0x922E6Cu, 0x0u);  // 0011E672 mov dword ptr [0x00922E6C], 0x00
    W32(0x922120u, c.edx);  // 0011E67C mov [0x00922120], edx
    W32(0x92212Cu, c.eax);  // 0011E682 mov [0x0092212C], eax
    W32(0x922E60u, c.ecx);  // 0011E687 mov [0x00922E60], ecx
    W8(0x922E5Cu, uint8_t(0x1u));  // 0011E68D mov byte ptr [0x00922E5C], 0x01
    W32(0x922138u, c.xmm[0].u[0]);  // 0011E694 movss [0x00922138], xmm0
    CallAt(c, 0x0011D9D0, 0x0011E6A1);  // 0011E69C call 0x0011D9D0
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E6A1 mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E6A8 jz 0x0011E6C1
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 0011E6AA mov dl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E6AE push 0x88AC80
        c.eax = c.esp + 0x8u;  // 0011E6B3 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0011E6B7 push eax
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 0011E6B8 mov byte ptr [esp+0x0C], dl
        CallAt(c, 0x001F2302, 0x0011E6C1);  // 0011E6BC call 0x001F2302
    }
    return Ret(c);  // 0011E6C1 ret
}

// Scr_WaitTillAllOf (0011E6D0): (the object and four words) the same with 0x922E5C 0
void Scr_WaitTillAllOf(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E6D0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0011E6D4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0011E6D8 mov edx, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 0011E6DC xorps xmm0, xmm0
    W32(0x922134u, c.eax);  // 0011E6DF mov [0x00922134], eax
    c.eax = R32(c.esp + 0x10u);  // 0011E6E4 mov eax, [esp+0x10]
    W32(0x922130u, c.ecx);  // 0011E6E8 mov [0x00922130], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0011E6EE mov ecx, [esp+0x14]
    W32(0x922E6Cu, 0x0u);  // 0011E6F2 mov dword ptr [0x00922E6C], 0x00
    W32(0x922120u, c.edx);  // 0011E6FC mov [0x00922120], edx
    W32(0x92212Cu, c.eax);  // 0011E702 mov [0x0092212C], eax
    W32(0x922E60u, c.ecx);  // 0011E707 mov [0x00922E60], ecx
    W8(0x922E5Cu, uint8_t(0x0u));  // 0011E70D mov byte ptr [0x00922E5C], 0x00
    W32(0x922138u, c.xmm[0].u[0]);  // 0011E714 movss [0x00922138], xmm0
    CallAt(c, 0x0011D9D0, 0x0011E721);  // 0011E71C call 0x0011D9D0
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E721 mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E728 jz 0x0011E741
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 0011E72A mov dl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E72E push 0x88AC80
        c.eax = c.esp + 0x8u;  // 0011E733 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0011E737 push eax
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 0011E738 mov byte ptr [esp+0x0C], dl
        CallAt(c, 0x001F2302, 0x0011E741);  // 0011E73C call 0x001F2302
    }
    return Ret(c);  // 0011E741 ret
}

// Scr_WaitOnHandle (0011E780): (the handle) the thread waits on a handle (0x922130 1)
void Scr_WaitOnHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E780 mov eax, [esp+0x04]
    W32(0x922E6Cu, c.eax);  // 0011E784 mov [0x00922E6C], eax
    W32(0x922130u, 0x1u);  // 0011E789 mov dword ptr [0x00922130], 0x01
    CallAt(c, 0x0011D9D0, 0x0011E798);  // 0011E793 call 0x0011D9D0
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E798 mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E79F jz 0x0011E7B8
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0011E7A1 mov cl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E7A5 push 0x88AC80
        c.edx = c.esp + 0x8u;  // 0011E7AA lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011E7AE push edx
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0011E7AF mov byte ptr [esp+0x0C], cl
        CallAt(c, 0x001F2302, 0x0011E7B8);  // 0011E7B3 call 0x001F2302
    }
    return Ret(c);  // 0011E7B8 ret
}

// Scr_WaitOnHandleOnce (0011E7C0): (the handle) the same with 0x922130 0
void Scr_WaitOnHandleOnce(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0011E7C0 mov eax, [esp+0x04]
    W32(0x922E6Cu, c.eax);  // 0011E7C4 mov [0x00922E6C], eax
    W32(0x922130u, 0x0u);  // 0011E7C9 mov dword ptr [0x00922130], 0x00
    CallAt(c, 0x0011D9D0, 0x0011E7D8);  // 0011E7D3 call 0x0011D9D0
    SetLow8(c.eax, uint32_t(R8(0x922164u)));  // 0011E7D8 mov al, byte ptr [0x00922164]
    if ((c.eax & 0xFF) != 0) {  // 0011E7DF jz 0x0011E7F8
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0011E7E1 mov cl, byte ptr [esp+0x04]
        Push(c, 0x88AC80u);  // 0011E7E5 push 0x88AC80
        c.edx = c.esp + 0x8u;  // 0011E7EA lea edx, [esp+0x08]
        Push(c, c.edx);  // 0011E7EE push edx
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0011E7EF mov byte ptr [esp+0x0C], cl
        CallAt(c, 0x001F2302, 0x0011E7F8);  // 0011E7F3 call 0x001F2302
    }
    return Ret(c);  // 0011E7F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0011E4B0) { decomp::Scr_WaitExact(ctx); }
DECOMP_FUNC(0011E4F0) { decomp::Scr_Wait(ctx); }
DECOMP_FUNC(0011E540) { decomp::Scr_WaitFrames(ctx); }
DECOMP_FUNC(0011E570) { decomp::Scr_WaitTill(ctx); }
DECOMP_FUNC(0011E5E0) { decomp::Scr_WaitTillTimeout(ctx); }
DECOMP_FUNC(0011E650) { decomp::Scr_WaitTillAnyOf(ctx); }
DECOMP_FUNC(0011E6D0) { decomp::Scr_WaitTillAllOf(ctx); }
DECOMP_FUNC(0011E780) { decomp::Scr_WaitOnHandle(ctx); }
DECOMP_FUNC(0011E7C0) { decomp::Scr_WaitOnHandleOnce(ctx); }
