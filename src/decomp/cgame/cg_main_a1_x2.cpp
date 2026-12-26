// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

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

// CG_GetViewOrigin (00276F40): the view origin (0x972BB0) copied to eax (in: EAX)
void CG_GetViewOrigin(X86Context& c) {
    LoadSS(c, 0, R32(0x972BB0u));  // 00276F40 movss xmm0, dword ptr [0x00972BB0]
    W32(c.eax, c.xmm[0].u[0]);  // 00276F48 movss [eax], xmm0
    LoadSS(c, 0, R32(0x972BB4u));  // 00276F4C movss xmm0, dword ptr [0x00972BB4]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00276F54 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(0x972BB8u));  // 00276F59 movss xmm0, dword ptr [0x00972BB8]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00276F61 movss [eax+0x08], xmm0
    return Ret(c);  // 00276F66 ret
}

// CG_ResetBlur (002770C0): the blur scale (0x973A58) 1.0 and the two blur values cleared
void CG_ResetBlur(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));  // 002770C0 movss xmm0, dword ptr [0x0083EB20]
    W32(0x973A58u, c.xmm[0].u[0]);  // 002770C8 movss [0x00973A58], xmm0
    c.xmm[0] = X86Xmm{};  // 002770D0 xorps xmm0, xmm0
    W32(0x961778u, c.xmm[0].u[0]);  // 002770D3 movss [0x00961778], xmm0
    W32(0x96177Cu, c.xmm[0].u[0]);  // 002770DB movss [0x0096177C], xmm0
    return Ret(c);  // 002770E3 ret
}

// CG_InitServerCommandHashes (002774A0)
// the hashes of the server commands' names (0x94c500, 21 of them)
void CG_InitServerCommandHashes(X86Context& c) {
    Push(c, c.edi);  // 002774A0 push edi
    c.eax = 0u;  // 002774A1 xor eax, eax
    c.ecx = 0x15u;  // 002774A3 mov ecx, 0x15
    c.edi = 0x94C500u;  // 002774A8 mov edi, 0x94C500
    c.edx = 0x838C58u;  // 002774AD mov edx, 0x838C58
    x86_rep_stos(c, kernel::g_base, 4);  // 002774B2 rep stosd
    CallAt(c, 0x00292FE0, 0x002774B9);  // 002774B4 call 0x00292FE0
    c.edx = 0x838C50u;  // 002774B9 mov edx, 0x838C50
    W32(0x94C500u, c.eax);  // 002774BE mov [0x0094C500], eax
    CallAt(c, 0x00292FE0, 0x002774C8);  // 002774C3 call 0x00292FE0
    c.edx = 0x838C4Cu;  // 002774C8 mov edx, 0x838C4C
    W32(0x94C504u, c.eax);  // 002774CD mov [0x0094C504], eax
    CallAt(c, 0x00292FE0, 0x002774D7);  // 002774D2 call 0x00292FE0
    c.edx = 0x8352E8u;  // 002774D7 mov edx, 0x8352E8
    W32(0x94C508u, c.eax);  // 002774DC mov [0x0094C508], eax
    CallAt(c, 0x00292FE0, 0x002774E6);  // 002774E1 call 0x00292FE0
    c.edx = 0x838C44u;  // 002774E6 mov edx, 0x838C44
    W32(0x94C50Cu, c.eax);  // 002774EB mov [0x0094C50C], eax
    CallAt(c, 0x00292FE0, 0x002774F5);  // 002774F0 call 0x00292FE0
    c.edx = 0x8325C0u;  // 002774F5 mov edx, 0x8325C0
    W32(0x94C510u, c.eax);  // 002774FA mov [0x0094C510], eax
    CallAt(c, 0x00292FE0, 0x00277504);  // 002774FF call 0x00292FE0
    c.edx = 0x8325BCu;  // 00277504 mov edx, 0x8325BC
    W32(0x94C514u, c.eax);  // 00277509 mov [0x0094C514], eax
    CallAt(c, 0x00292FE0, 0x00277513);  // 0027750E call 0x00292FE0
    c.edx = 0x838C34u;  // 00277513 mov edx, 0x838C34
    W32(0x94C518u, c.eax);  // 00277518 mov [0x0094C518], eax
    CallAt(c, 0x00292FE0, 0x00277522);  // 0027751D call 0x00292FE0
    c.edx = 0x838C24u;  // 00277522 mov edx, 0x838C24
    W32(0x94C51Cu, c.eax);  // 00277527 mov [0x0094C51C], eax
    CallAt(c, 0x00292FE0, 0x00277531);  // 0027752C call 0x00292FE0
    c.edx = 0x838C14u;  // 00277531 mov edx, 0x838C14
    W32(0x94C520u, c.eax);  // 00277536 mov [0x0094C520], eax
    CallAt(c, 0x00292FE0, 0x00277540);  // 0027753B call 0x00292FE0
    c.edx = 0x838C00u;  // 00277540 mov edx, 0x838C00
    W32(0x94C524u, c.eax);  // 00277545 mov [0x0094C524], eax
    CallAt(c, 0x00292FE0, 0x0027754F);  // 0027754A call 0x00292FE0
    c.edx = 0x8352D8u;  // 0027754F mov edx, 0x8352D8
    W32(0x94C528u, c.eax);  // 00277554 mov [0x0094C528], eax
    CallAt(c, 0x00292FE0, 0x0027755E);  // 00277559 call 0x00292FE0
    c.edx = 0x838BF4u;  // 0027755E mov edx, 0x838BF4
    W32(0x94C52Cu, c.eax);  // 00277563 mov [0x0094C52C], eax
    CallAt(c, 0x00292FE0, 0x0027756D);  // 00277568 call 0x00292FE0
    c.edx = 0x838BECu;  // 0027756D mov edx, 0x838BEC
    W32(0x94C530u, c.eax);  // 00277572 mov [0x0094C530], eax
    CallAt(c, 0x00292FE0, 0x0027757C);  // 00277577 call 0x00292FE0
    c.edx = 0x838BE4u;  // 0027757C mov edx, 0x838BE4
    W32(0x94C534u, c.eax);  // 00277581 mov [0x0094C534], eax
    CallAt(c, 0x00292FE0, 0x0027758B);  // 00277586 call 0x00292FE0
    c.edx = 0x838BD8u;  // 0027758B mov edx, 0x838BD8
    W32(0x94C538u, c.eax);  // 00277590 mov [0x0094C538], eax
    CallAt(c, 0x00292FE0, 0x0027759A);  // 00277595 call 0x00292FE0
    c.edx = 0x838BCCu;  // 0027759A mov edx, 0x838BCC
    W32(0x94C53Cu, c.eax);  // 0027759F mov [0x0094C53C], eax
    CallAt(c, 0x00292FE0, 0x002775A9);  // 002775A4 call 0x00292FE0
    c.edx = 0x838BC8u;  // 002775A9 mov edx, 0x838BC8
    W32(0x94C540u, c.eax);  // 002775AE mov [0x0094C540], eax
    CallAt(c, 0x00292FE0, 0x002775B8);  // 002775B3 call 0x00292FE0
    c.edx = 0x838BC4u;  // 002775B8 mov edx, 0x838BC4
    W32(0x94C544u, c.eax);  // 002775BD mov [0x0094C544], eax
    CallAt(c, 0x00292FE0, 0x002775C7);  // 002775C2 call 0x00292FE0
    c.edx = 0x838BB8u;  // 002775C7 mov edx, 0x838BB8
    W32(0x94C548u, c.eax);  // 002775CC mov [0x0094C548], eax
    CallAt(c, 0x00292FE0, 0x002775D6);  // 002775D1 call 0x00292FE0
    c.edx = 0x831D88u;  // 002775D6 mov edx, 0x831D88
    W32(0x94C54Cu, c.eax);  // 002775DB mov [0x0094C54C], eax
    CallAt(c, 0x00292FE0, 0x002775E5);  // 002775E0 call 0x00292FE0
    W32(0x94C550u, c.eax);  // 002775E5 mov [0x0094C550], eax
    c.edi = Pop(c);  // 002775EA pop edi
    return Ret(c);  // 002775EB ret
}

// CG_SetObjectiveMessage (002775F0)
// the objective message (the ScriptString 0x00975810) shown for 3 s ([0x0083ec9c], timer 0x0095f65c); the same text
// while it still shows does not start it again
void CG_SetObjectiveMessage(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002775F0 xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] >= F(0x95F65Cu))) {  // 002775FA jnb 0x0027760E
        Push(c, c.esi);  // 002775FC push esi
        Push(c, 0x975810u);  // 002775FD push 0x975810
        CallAt(c, 0x0011D7C0, 0x00277607);  // 00277602 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00277607 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_00277629;  // 0027760C jnz 0x00277629
    }
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0027760E movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.esi);  // 00277616 push esi
    c.ecx = 0x975810u;  // 00277617 mov ecx, 0x975810
    W32(0x95F65Cu, c.xmm[0].u[0]);  // 0027761C movss [0x0095F65C], xmm0
    CallAt(c, 0x0011DD20, 0x00277629);  // 00277624 call 0x0011DD20
loc_00277629:
    return Ret(c);  // 00277629 ret
}

// CG_Error (00277630): Com_Error (ERR_DROP) with the formatted text.
void CG_Error(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00277630 mov ecx, [esp+0x04]
    c.esp = c.esp - 0x400u;  // 00277634 sub esp, 0x400
    c.eax = c.esp + 0x408u;  // 0027763A lea eax, [esp+0x408]
    Push(c, c.eax);  // 00277641 push eax
    Push(c, c.ecx);  // 00277642 push ecx
    c.edx = c.esp + 0x8u;  // 00277643 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00277647 push edx
    CallAt(c, 0x001EEA95, 0x0027764D);  // 00277648 call 0x001EEA95
    c.eax = c.esp + 0xCu;  // 0027764D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00277651 push eax
    Push(c, 0x1u);  // 00277652 push 0x01
    CallAt(c, 0x002938F0, 0x00277659);  // 00277654 call 0x002938F0
    c.esp = c.esp + 0x414u;  // 00277659 add esp, 0x414
    return Ret(c);  // 0027765F ret
}

// CG_FreeLocalEntity_cg_small5 (00277690): the local entity (esi) unlinked from the active list and put on the free list
// (0x94C9D8); an error when not active (in: ESI)
void CG_FreeLocalEntity_cg_small5(X86Context& c) {
    if (R32(c.esi) == 0x0u) {  // 00277693 jnz 0x002776A2
        Push(c, 0x839910u);  // 00277695 push 0x839910
        CallAt(c, 0x00277630, 0x0027769F);  // 0027769A call 0x00277630
        c.esp = c.esp + 0x4u;  // 0027769F add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x4u);  // 002776A2 mov ecx, [esi+0x04]
    c.eax = R32(c.esi);  // 002776A5 mov eax, [esi]
    W32(c.eax + 0x4u, c.ecx);  // 002776A7 mov [eax+0x04], ecx
    c.edx = R32(c.esi + 0x4u);  // 002776AA mov edx, [esi+0x04]
    c.eax = R32(c.esi);  // 002776AD mov eax, [esi]
    c.ecx = R32(0x94C9D8u);  // 002776AF mov ecx, [0x0094C9D8]
    W32(c.edx, c.eax);  // 002776B5 mov [edx], eax
    W32(c.esi + 0x4u, c.ecx);  // 002776B7 mov [esi+0x04], ecx
    W32(0x94C9D8u, c.esi);  // 002776BA mov [0x0094C9D8], esi
    return Ret(c);  // 002776C0 ret
}

// CG_DrawHudElemAlignedText (00277700)
// CG_DrawHudElemAlignedText: a hud element's text drawn (the renderer's text draw 0x928578) unless paused (0x95f919):
// the layout (eax: +0 x, +4 the left edge, +0xc the width, +0x20 font, +0x24 scale, +0x28 y base, +0x2c its last
// argument, +0x30 the colour) placed by the element's alignment (+0x18: 0 left, 1 centred, 2 right) from its +0x28
void CG_DrawHudElemAlignedText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.ecx, uint32_t(R8(0x95F919u)));  // 00277700 mov cl, byte ptr [0x0095F919]
    if ((c.ecx & 0xFF) != 0) goto loc_00277787;  // 00277708 jnz 0x00277787
    c.ecx = R32(c.esp + 0x8u);  // 0027770A mov ecx, [esp+0x08]
    c.ecx = R32(c.ecx + 0x18u);  // 0027770E mov ecx, [ecx+0x18]
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 00277711 sub ecx, 0x00
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 00277714 movss xmm1, dword ptr [eax+0x28]
    if (ua != ub) {  // 00277719 jz 0x0027774E
        c.ecx = c.ecx - 1u;  // 0027771B dec ecx
        if (c.ecx != 0) {  // 0027771C jz 0x00277736
            c.ecx = c.ecx - 1u;  // 0027771E dec ecx
            if (c.ecx != 0) {  // 0027771F jz 0x00277726
                c.xmm[0] = X86Xmm{};  // 00277721 xorps xmm0, xmm0
                goto loc_00277753;  // 00277724 jmp 0x00277753
            }
            LoadSS(c, 0, R32(c.eax + 0xCu));  // 00277726 movss xmm0, dword ptr [eax+0x0C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 0027772B addss xmm0, [eax+0x04]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00277730 subss xmm0, xmm1
            goto loc_00277753;  // 00277734 jmp 0x00277753
        }
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 00277736 movss xmm0, dword ptr [eax+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027773B subss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0027773F mulss xmm0, [0x0083EB24]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00277747 addss xmm0, [eax+0x04]
        goto loc_00277753;  // 0027774C jmp 0x00277753
    }
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0027774E movss xmm0, dword ptr [eax+0x04]
loc_00277753:
    c.edx = R32(c.eax + 0x2Cu);  // 00277753 mov edx, [eax+0x2C]
    c.ecx = R32(c.esp + 0x4u);  // 00277756 mov ecx, [esp+0x04]
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 0027775A movss xmm1, dword ptr [eax+0x28]
    Push(c, 0x3u);  // 0027775F push 0x03
    Push(c, 0x0u);  // 00277761 push 0x00
    Push(c, c.edx);  // 00277763 push edx
    Push(c, c.ecx);  // 00277764 push ecx
    c.ecx = R32(c.eax + 0x24u);  // 00277765 mov ecx, [eax+0x24]
    c.edx = c.eax + 0x30u;  // 00277768 lea edx, [eax+0x30]
    Push(c, c.edx);  // 0027776B push edx
    c.edx = R32(c.eax + 0x20u);  // 0027776C mov edx, [eax+0x20]
    c.eax = R32(c.eax);  // 0027776F mov eax, [eax]
    Push(c, c.ecx);  // 00277771 push ecx
    Push(c, c.edx);  // 00277772 push edx
    Push(c, c.ecx);  // 00277773 push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00277774 addss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00277778 movss [esp], xmm1
    Push(c, c.eax);  // 0027777D push eax
    CallAt(c, R32(0x928578u), 0x00277784);  // 0027777E call [0x00928578]
    c.esp = c.esp + 0x24u;  // 00277784 add esp, 0x24
loc_00277787:
    return Ret(c);  // 00277787 ret
}

// CG_HudLerpHeight (00277790): the element's height (+0x34, the default +0x28 for 0) lerped from +0x40 over its
// scale time (+0x44, +0x48) (in: EAX, ESI)
void CG_HudLerpHeight(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x34u);  // 00277790 mov ecx, [eax+0x34]
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00277795 cvtsi2ss xmm1, ecx
    if (ua == 0) {  // 00277799 jnz 0x002777A0
        LoadSS(c, 1, R32(c.esi + 0x28u));  // 0027779B movss xmm1, dword ptr [esi+0x28]
    }
    c.edx = R32(c.eax + 0x48u);  // 002777A0 mov edx, [eax+0x48]
    if (int32_t(c.edx) <= 0) goto loc_002777E9;  // 002777A5 jle 0x002777E9
    c.ecx = R32(0x97253Cu);  // 002777A7 mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x44u);  // 002777AD sub ecx, [eax+0x44]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002777E9;  // 002777B2 jnl 0x002777E9
    c.eax = R32(c.eax + 0x40u);  // 002777B4 mov eax, [eax+0x40]
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 002777B9 cvtsi2ss xmm2, eax
    if (ua == 0) {  // 002777BD jnz 0x002777C4
        LoadSS(c, 2, R32(c.esi + 0x28u));  // 002777BF movss xmm2, dword ptr [esi+0x28]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002777C4 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002777CC cvtsi2ss xmm3, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002777D0 divss xmm0, xmm3
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002777D4 cvtsi2ss xmm3, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002777D8 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002777DC subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002777E0 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002777E4 addss xmm0, xmm2
    return Ret(c);  // 002777E8 ret
loc_002777E9:
    c.xmm[0] = c.xmm[1];  // 002777E9 movaps xmm0, xmm1
    return Ret(c);  // 002777EC ret
}

// CG_HudLerpWidth (002777F0): the element's width (+0x30, the default +0x28 for 0) lerped from +0x3C over its scale
// time (in: EAX, ESI)
void CG_HudLerpWidth(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x30u);  // 002777F0 mov ecx, [eax+0x30]
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002777F5 cvtsi2ss xmm1, ecx
    if (ua == 0) {  // 002777F9 jnz 0x00277800
        LoadSS(c, 1, R32(c.esi + 0x28u));  // 002777FB movss xmm1, dword ptr [esi+0x28]
    }
    c.edx = R32(c.eax + 0x48u);  // 00277800 mov edx, [eax+0x48]
    if (int32_t(c.edx) <= 0) goto loc_00277849;  // 00277805 jle 0x00277849
    c.ecx = R32(0x97253Cu);  // 00277807 mov ecx, [0x0097253C]
    c.ecx = c.ecx - R32(c.eax + 0x44u);  // 0027780D sub ecx, [eax+0x44]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00277849;  // 00277812 jnl 0x00277849
    c.eax = R32(c.eax + 0x3Cu);  // 00277814 mov eax, [eax+0x3C]
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00277819 cvtsi2ss xmm2, eax
    if (ua == 0) {  // 0027781D jnz 0x00277824
        LoadSS(c, 2, R32(c.esi + 0x28u));  // 0027781F movss xmm2, dword ptr [esi+0x28]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00277824 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0027782C cvtsi2ss xmm3, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 00277830 divss xmm0, xmm3
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00277834 cvtsi2ss xmm3, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00277838 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027783C subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00277840 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00277844 addss xmm0, xmm2
    return Ret(c);  // 00277848 ret
loc_00277849:
    c.xmm[0] = c.xmm[1];  // 00277849 movaps xmm0, xmm1
    return Ret(c);  // 0027784C ret
}

// CG_EmptyUnused_277960 (00277960)
void CG_EmptyUnused_277960(X86Context& c) {
    return Ret(c);  // 00277960 ret
}

// CG_DrawPic (002779E0)
// CG_DrawPic (the material in eax; x, y, w, h): the rectangle scaled to the screen (0x9758b8 x, 0x9758bc y), texture
// coordinates 0..1
void CG_DrawPic(X86Context& c) {
    LoadSS(c, 0, R32(0x9758BCu));  // 002779E0 movss xmm0, dword ptr [0x009758BC]
    Push(c, c.eax);  // 002779E8 push eax
    Push(c, 0x3F800000u);  // 002779E9 push 0x3F800000
    Push(c, 0x3F800000u);  // 002779EE push 0x3F800000
    Push(c, 0x0u);  // 002779F3 push 0x00
    Push(c, 0x0u);  // 002779F5 push 0x00
    c.esp = c.esp - 0x10u;  // 002779F7 sub esp, 0x10
    c.xmm[1] = c.xmm[0];  // 002779FA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 002779FD mulss xmm1, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00277A03 mulss xmm0, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00277A09 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x9758B8u));  // 00277A0F movss xmm1, dword ptr [0x009758B8]
    c.xmm[2] = c.xmm[1];  // 00277A17 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 00277A1A mulss xmm2, [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00277A20 mulss xmm1, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00277A26 movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00277A2C movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00277A32 movss [esp], xmm1
    CallAt(c, R32(0x928530u), 0x00277A3D);  // 00277A37 call [0x00928530]
    c.esp = c.esp + 0x24u;  // 00277A3D add esp, 0x24
    return Ret(c);  // 00277A40 ret
}

// CG_FillRect (00277BD0)
// a rectangle of one colour in 640x480 HUD units, scaled to the screen by 0x009758b8 / 0x009758bc
void CG_FillRect(X86Context& c) {
    Push(c, c.eax);  // 00277BD0 push eax
    CallAt(c, R32(0x92852Cu), 0x00277BD7);  // 00277BD1 call [0x0092852C]
    c.ecx = R32(0x975C3Cu);  // 00277BD7 mov ecx, [0x00975C3C]
    LoadSS(c, 0, R32(0x9758BCu));  // 00277BDD movss xmm0, dword ptr [0x009758BC]
    c.esp = c.esp + 0x4u;  // 00277BE5 add esp, 0x04
    Push(c, c.ecx);  // 00277BE8 push ecx
    Push(c, 0x3F800000u);  // 00277BE9 push 0x3F800000
    Push(c, 0x0u);  // 00277BEE push 0x00
    Push(c, 0x0u);  // 00277BF0 push 0x00
    Push(c, 0x0u);  // 00277BF2 push 0x00
    c.esp = c.esp - 0x10u;  // 00277BF4 sub esp, 0x10
    c.xmm[1] = c.xmm[0];  // 00277BF7 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 00277BFA mulss xmm1, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00277C00 mulss xmm0, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00277C06 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x9758B8u));  // 00277C0C movss xmm1, dword ptr [0x009758B8]
    c.xmm[2] = c.xmm[1];  // 00277C14 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 00277C17 mulss xmm2, [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 00277C1D mulss xmm1, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00277C23 movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00277C29 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00277C2F movss [esp], xmm1
    CallAt(c, R32(0x928530u), 0x00277C3A);  // 00277C34 call [0x00928530]
    Push(c, 0x0u);  // 00277C3A push 0x00
    CallAt(c, R32(0x92852Cu), 0x00277C42);  // 00277C3C call [0x0092852C]
    c.esp = c.esp + 0x28u;  // 00277C42 add esp, 0x28
    return Ret(c);  // 00277C45 ret
}

// CG_DrawShellShockBlur (00277C50)
// CG_DrawShellShockBlur: while shell shock (0x973a4c start, 0x973a50 length) is on and the blur cvar (0x949354) set,
// the renderer's blur (import 0x928550) and 0x973a64 = 1; else 0x973a64 = 0 (left alone when the cvar is off). eax as
// the game leaves it
void CG_DrawShellShockBlur(X86Context& c) {
    c.eax = R32(0x949354u);  // 00277C50 mov eax, [0x00949354]
    c.edx = 0u;  // 00277C55 xor edx, edx
    if (c.eax == c.edx) goto loc_00277C91;  // 00277C59 jz 0x00277C91
    c.eax = R32(0x973A4Cu);  // 00277C5B mov eax, [0x00973A4C]
    if (c.eax == c.edx) goto loc_00277C8B;  // 00277C62 jz 0x00277C8B
    c.ecx = R32(0x973A50u);  // 00277C64 mov ecx, [0x00973A50]
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_00277C8B;  // 00277C6C jle 0x00277C8B
    c.eax = c.eax - R32(0x97253Cu);  // 00277C6E sub eax, [0x0097253C]
    c.eax = c.eax + c.ecx;  // 00277C74 add eax, ecx
    if (int32_t(c.eax) <= 0) goto loc_00277C8B;  // 00277C78 jle 0x00277C8B
    CallAt(c, R32(0x928550u), 0x00277C80);  // 00277C7A call [0x00928550]
    W32(0x973A64u, 0x1u);  // 00277C80 mov dword ptr [0x00973A64], 0x01
    return Ret(c);  // 00277C8A ret
loc_00277C8B:
    W32(0x973A64u, c.edx);  // 00277C8B mov [0x00973A64], edx
loc_00277C91:
    return Ret(c);  // 00277C91 ret
}

// CG_DrawFrontBufferBlend (00277CA0): the front-buffer blend: the last frame drawn as a full-screen quad (offsets
// 0x8FEFCC/0x8FEFC8, blend mode 0x8FEFC4) in the colour 0x8FEFD0, its alpha (0x95F648, at most 0x8FEFE0) falling by
// the frame time each frame; blend modes 5 and 6 scale the colour by it too (in: EBX)
void CG_DrawFrontBufferBlend(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x95F648u));  // 00277CA0 movss xmm0, dword ptr [0x0095F648]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);  // 00277CA8 subss xmm0, [0x008DDAA0]
    c.xmm[2] = X86Xmm{};  // 00277CB0 xorps xmm2, xmm2
    c.esp = c.esp - 0x6Cu;  // 00277CB3 sub esp, 0x6C
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(0x95F648u, c.xmm[0].u[0]);  // 00277CB9 movss [0x0095F648], xmm0
    if (fa > fb) {  // 00277CC1 jbe 0x00277CCF
        W32(0x95F648u, c.xmm[2].u[0]);  // 00277CC3 movss [0x0095F648], xmm2
        c.esp = c.esp + 0x6Cu;  // 00277CCB add esp, 0x6C
        return Ret(c);  // 00277CCE ret
    }
    LoadSS(c, 1, R32(0x8FEFE0u));  // 00277CCF movss xmm1, dword ptr [0x008FEFE0]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00277CDA jbe 0x00277CE7
        c.xmm[0] = c.xmm[1];  // 00277CDC movaps xmm0, xmm1
        W32(0x95F648u, c.xmm[0].u[0]);  // 00277CDF movss [0x0095F648], xmm0
    }
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_00277E63;  // 00277CEA jnb 0x00277E63
    x87_push(c, double(F(0x8FEFD8u)));  // 00277CF0 fld [0x008FEFD8]
    Push(c, c.ebx);  // 00277CF6 push ebx
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277CF7 fmul [0x0083EB8C]
    Push(c, c.esi);  // 00277CFD push esi
    CallAt(c, 0x001F0BF4, 0x00277D03);  // 00277CFE call 0x001F0BF4
    x87_push(c, double(F(0x8FEFD4u)));  // 00277D03 fld [0x008FEFD4]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D09 fmul [0x0083EB8C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00277D0F mov bl, al
    CallAt(c, 0x001F0BF4, 0x00277D16);  // 00277D11 call 0x001F0BF4
    x87_push(c, double(F(0x8FEFD0u)));  // 00277D16 fld [0x008FEFD0]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D1C fmul [0x0083EB8C]
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 00277D22 mov byte ptr [esp+0x09], al
    CallAt(c, 0x001F0BF4, 0x00277D2B);  // 00277D26 call 0x001F0BF4
    x87_push(c, double(F(0x8FEFDCu)));  // 00277D2B fld [0x008FEFDC]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D31 fmul [0x0083EB8C]
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00277D37 mov byte ptr [esp+0x0A], al
    CallAt(c, 0x001F0BF4, 0x00277D40);  // 00277D3B call 0x001F0BF4
    c.eax = (c.eax & 0xFF);  // 00277D40 movzx eax, al
    W32(c.esp + 0xCu, c.eax);  // 00277D43 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00277D47 fild [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D4B fmul [0x0095F648]
    CallAt(c, 0x001F0BF4, 0x00277D56);  // 00277D51 call 0x001F0BF4
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00277D56 mov byte ptr [esp+0x0B], al
    c.eax = R32(0x8D5124u);  // 00277D5A mov eax, [0x008D5124]
    if (c.eax != 0x5u) {  // 00277D62 jz 0x00277D69
        if (c.eax != 0x6u) goto loc_00277DB9;  // 00277D67 jnz 0x00277DB9
    }
    c.ecx = (c.ebx & 0xFF);  // 00277D69 movzx ecx, bl
    W32(c.esp + 0xCu, c.ecx);  // 00277D6C mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00277D70 fild [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D74 fmul [0x0095F648]
    CallAt(c, 0x001F0BF4, 0x00277D7F);  // 00277D7A call 0x001F0BF4
    c.edx = uint32_t(R8(c.esp + 0x9u));  // 00277D7F movzx edx, byte ptr [esp+0x09]
    W32(c.esp + 0xCu, c.edx);  // 00277D84 mov [esp+0x0C], edx
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00277D88 mov bl, al
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00277D8A fild [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277D8E fmul [0x0095F648]
    CallAt(c, 0x001F0BF4, 0x00277D99);  // 00277D94 call 0x001F0BF4
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 00277D99 mov byte ptr [esp+0x09], al
    c.eax = uint32_t(R8(c.esp + 0xAu));  // 00277D9D movzx eax, byte ptr [esp+0x0A]
    W32(c.esp + 0xCu, c.eax);  // 00277DA2 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00277DA6 fild [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x95F648u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277DAA fmul [0x0095F648]
    CallAt(c, 0x001F0BF4, 0x00277DB5);  // 00277DB0 call 0x001F0BF4
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00277DB5 mov byte ptr [esp+0x0A], al
loc_00277DB9:
    c.ecx = c.esp + 0x10u;  // 00277DB9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00277DBD push ecx
    CallAt(c, 0x0005DDB0, 0x00277DC3);  // 00277DBE call 0x0005DDB0
    c.eax = uint32_t(R8(c.esp + 0xDu));  // 00277DC3 movzx eax, byte ptr [esp+0x0D]
    c.ecx = uint32_t(R8(c.esp + 0xEu));  // 00277DC8 movzx ecx, byte ptr [esp+0x0E]
    c.edx = 0u;  // 00277DCD xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esp + 0xFu)));  // 00277DCF mov dh, byte ptr [esp+0x0F]
    SetLow8(c.edx, (c.ebx & 0xFF));  // 00277DD3 mov dl, bl
    c.edx = c.edx << 8u;  // 00277DD5 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 00277DD8 or edx, eax
    c.edx = c.edx << 8u;  // 00277DDA shl edx, 0x08
    c.esi = c.edx;  // 00277DDD mov esi, edx
    c.esi = c.esi | c.ecx;  // 00277DDF or esi, ecx
    c.edx = c.esp + 0x14u;  // 00277DE1 lea edx, [esp+0x14]
    Push(c, c.esi);  // 00277DE5 push esi
    Push(c, c.edx);  // 00277DE6 push edx
    CallAt(c, 0x0005DEB0, 0x00277DEC);  // 00277DE7 call 0x0005DEB0
    c.eax = R32(0x8FEFC4u);  // 00277DEC mov eax, [0x008FEFC4]
    Push(c, c.esi);  // 00277DF1 push esi
    Push(c, c.eax);  // 00277DF2 push eax
    c.ecx = c.esp + 0x24u;  // 00277DF3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00277DF7 push ecx
    CallAt(c, 0x0005DE40, 0x00277DFD);  // 00277DF8 call 0x0005DE40
    CallAt(c, 0x00064650, 0x00277E02);  // 00277DFD call 0x00064650
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00277E02 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x8FEFC8u));  // 00277E06 addss xmm0, [0x008FEFC8]
    c.esp = c.esp + 0x14u;  // 00277E0E add esp, 0x14
    W32(c.esp, c.xmm[0].u[0]);  // 00277E11 movss [esp], xmm0
    CallAt(c, 0x00064640, 0x00277E1B);  // 00277E16 call 0x00064640
    c.edx = R32(0x8FEFC8u);  // 00277E1B mov edx, [0x008FEFC8]
    Push(c, c.ecx);  // 00277E21 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00277E22 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x8FEFCCu));  // 00277E26 addss xmm0, [0x008FEFCC]
    c.eax = R32(0x8FEFCCu);  // 00277E2E mov eax, [0x008FEFCC]
    W32(c.esp, c.xmm[0].u[0]);  // 00277E33 movss [esp], xmm0
    Push(c, c.edx);  // 00277E38 push edx
    Push(c, c.eax);  // 00277E39 push eax
    c.ecx = c.esp + 0x20u;  // 00277E3A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00277E3E push ecx
    CallAt(c, 0x0005DED0, 0x00277E44);  // 00277E3F call 0x0005DED0
    CallAt(c, 0x0006AAB0, 0x00277E49);  // 00277E44 call 0x0006AAB0
    Push(c, c.eax);  // 00277E49 push eax
    c.edx = c.esp + 0x28u;  // 00277E4A lea edx, [esp+0x28]
    Push(c, c.edx);  // 00277E4E push edx
    CallAt(c, 0x0005DE20, 0x00277E54);  // 00277E4F call 0x0005DE20
    c.eax = c.esp + 0x2Cu;  // 00277E54 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00277E58 push eax
    CallAt(c, 0x0005E270, 0x00277E5E);  // 00277E59 call 0x0005E270
    c.esp = c.esp + 0x20u;  // 00277E5E add esp, 0x20
    c.esi = Pop(c);  // 00277E61 pop esi
    c.ebx = Pop(c);  // 00277E62 pop ebx
loc_00277E63:
    c.esp = c.esp + 0x6Cu;  // 00277E63 add esp, 0x6C
    return Ret(c);  // 00277E66 ret
}

// CG_ScreenFade (00277ED0)
// the script's screen fade: from the colour 0x00972e8c to the colour 0x00972e9c, at rate 0x00972e88 per millisecond
// left until 0x00972e84 (cg.time 0x0097253c); at the end the fade colour stays, or the fade stops if it is clear
void CG_ScreenFade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00277ED0 sub esp, 0x10
    CallAt(c, 0x00277E70, 0x00277ED8);  // 00277ED3 call 0x00277E70
    LoadSS(c, 1, R32(0x972E88u));  // 00277ED8 movss xmm1, dword ptr [0x00972E88]
    c.xmm[3] = X86Xmm{};  // 00277EE0 xorps xmm3, xmm3
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 00277EE6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00278092;  // 00277EEA jnp 0x00278092
    c.eax = R32(0x972E84u);  // 00277EF0 mov eax, [0x00972E84]
    c.eax = c.eax - R32(0x97253Cu);  // 00277EF5 sub eax, [0x0097253C]
    if (int32_t(c.eax) <= 0) {  // 00277EFD jnle 0x00277F73
        LoadSS(c, 0, R32(0x972E9Cu));  // 00277EFF movss xmm0, dword ptr [0x00972E9C]
        W32(0x972E8Cu, c.xmm[0].u[0]);  // 00277F07 movss [0x00972E8C], xmm0
        LoadSS(c, 0, R32(0x972EA0u));  // 00277F0F movss xmm0, dword ptr [0x00972EA0]
        W32(0x972E90u, c.xmm[0].u[0]);  // 00277F17 movss [0x00972E90], xmm0
        LoadSS(c, 0, R32(0x972EA4u));  // 00277F1F movss xmm0, dword ptr [0x00972EA4]
        W32(0x972E94u, c.xmm[0].u[0]);  // 00277F27 movss [0x00972E94], xmm0
        LoadSS(c, 0, R32(0x972EA8u));  // 00277F2F movss xmm0, dword ptr [0x00972EA8]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00277F3A lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x972E98u, c.xmm[0].u[0]);  // 00277F3E movss [0x00972E98], xmm0
        if (!EvenParity(ua & ub)) {  // 00277F46 jp 0x00277F54
            W32(0x972E88u, c.xmm[3].u[0]);  // 00277F48 movss [0x00972E88], xmm3
            c.esp = c.esp + 0x10u;  // 00277F50 add esp, 0x10
            return Ret(c);  // 00277F53 ret
        }
        Push(c, 0x43F00000u);  // 00277F54 push 0x43F00000
        Push(c, 0x44200000u);  // 00277F59 push 0x44200000
        Push(c, 0x0u);  // 00277F5E push 0x00
        Push(c, 0x0u);  // 00277F60 push 0x00
        c.eax = 0x972E8Cu;  // 00277F62 mov eax, 0x972E8C
        CallAt(c, 0x00277BD0, 0x00277F6C);  // 00277F67 call 0x00277BD0
        c.esp = c.esp + 0x10u;  // 00277F6C add esp, 0x10
        c.esp = c.esp + 0x10u;  // 00277F6F add esp, 0x10
        return Ret(c);  // 00277F72 ret
    }
    LoadSS(c, 2, R32(0x972E9Cu));  // 00277F73 movss xmm2, dword ptr [0x00972E9C]
    LoadSS(c, 4, R32(0x972E8Cu));  // 00277F7B movss xmm4, dword ptr [0x00972E8C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00277F83 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00277F87 mulss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00277F8B movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00277F93 subss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00277F97 mulss xmm2, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00277F9B mulss xmm4, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00277F9F addss xmm2, xmm4
    LoadSS(c, 4, R32(0x972E90u));  // 00277FA3 movss xmm4, dword ptr [0x00972E90]
    W32(c.esp, c.xmm[2].u[0]);  // 00277FAB movss [esp], xmm2
    LoadSS(c, 2, R32(0x972EA0u));  // 00277FB0 movss xmm2, dword ptr [0x00972EA0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00277FB8 mulss xmm2, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00277FBC mulss xmm4, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00277FC0 addss xmm2, xmm4
    LoadSS(c, 4, R32(0x972E94u));  // 00277FC4 movss xmm4, dword ptr [0x00972E94]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00277FCC movss [esp+0x04], xmm2
    LoadSS(c, 2, R32(0x972EA4u));  // 00277FD2 movss xmm2, dword ptr [0x00972EA4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00277FDA mulss xmm2, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00277FDE mulss xmm4, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00277FE2 addss xmm2, xmm4
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00277FE6 movss [esp+0x08], xmm2
    LoadSS(c, 2, R32(0x972EA8u));  // 00277FEC movss xmm2, dword ptr [0x00972EA8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00277FF4 mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x972E98u));  // 00277FF8 movss xmm1, dword ptr [0x00972E98]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00278000 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00278004 addss xmm2, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 0027800B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0027800F movss [esp+0x0C], xmm2
    if (!EvenParity(ua & ub)) goto loc_00278092;  // 00278015 jnp 0x00278092
    c.eax = c.esp;  // 00278017 lea eax, [esp]
    Push(c, c.eax);  // 0027801A push eax
    CallAt(c, R32(0x92852Cu), 0x00278021);  // 0027801B call [0x0092852C]
    c.ecx = R32(0x975C3Cu);  // 00278021 mov ecx, [0x00975C3C]
    LoadSS(c, 0, R32(0x9758BCu));  // 00278027 movss xmm0, dword ptr [0x009758BC]
    c.esp = c.esp + 0x4u;  // 0027802F add esp, 0x04
    Push(c, c.ecx);  // 00278032 push ecx
    Push(c, 0x3F800000u);  // 00278033 push 0x3F800000
    Push(c, 0x0u);  // 00278038 push 0x00
    Push(c, 0x0u);  // 0027803A push 0x00
    Push(c, 0x0u);  // 0027803C push 0x00
    c.esp = c.esp - 0x10u;  // 0027803E sub esp, 0x10
    c.xmm[1] = c.xmm[0];  // 00278041 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC08u));  // 00278044 mulss xmm1, [0x0083EC08]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027804C movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x9758B8u));  // 00278052 movss xmm1, dword ptr [0x009758B8]
    c.xmm[2] = c.xmm[1];  // 0027805A movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EC0Cu));  // 0027805D mulss xmm2, [0x0083EC0C]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00278065 movss [esp+0x08], xmm2
    c.xmm[2] = X86Xmm{};  // 0027806B xorps xmm2, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027806E mulss xmm0, xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00278072 movss [esp+0x04], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00278078 mulss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0027807C movss [esp], xmm1
    CallAt(c, R32(0x928530u), 0x00278087);  // 00278081 call [0x00928530]
    Push(c, 0x0u);  // 00278087 push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027808F);  // 00278089 call [0x0092852C]
    c.esp = c.esp + 0x28u;  // 0027808F add esp, 0x28
loc_00278092:
    c.esp = c.esp + 0x10u;  // 00278092 add esp, 0x10
    return Ret(c);  // 00278095 ret
}

// CG_DrawDamageBlend (002780A0)
// CG_DrawDamageBlend: while damage shows (0x971aa8 set, 0x972f7c ahead of the time), the red blend (colour 0x83eca0,
// 0, 0, alpha) over -10, -10, 650 x 490 through 0x277bd0: alpha = min(0x83ece8, |ms left x 0x83ec1c x 0x972f80|) (x87,
// a NaN kept) x 0x83eca0 x 0x83ed28. eax as the game leaves it
void CG_DrawDamageBlend(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(0x971AA8u);  // 002780A0 mov eax, [0x00971AA8]
    c.esp = c.esp - 0x14u;  // 002780A5 sub esp, 0x14
    if (c.eax == 0) goto loc_00278147;  // 002780AA jz 0x00278147
    c.eax = R32(0x972F7Cu);  // 002780B0 mov eax, [0x00972F7C]
    c.ecx = R32(0x97253Cu);  // 002780B5 mov ecx, [0x0097253C]
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00278147;  // 002780BD jle 0x00278147
    LoadSS(c, 0, R32(0x83ECE8u));  // 002780C3 movss xmm0, dword ptr [0x0083ECE8]
    c.eax = c.eax - c.ecx;  // 002780CB sub eax, ecx
    W32(c.esp, c.eax);  // 002780CD mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002780D0 fild [esp]
    { uint32_t ea = (uint32_t)(0x83EC1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002780D3 fmul [0x0083EC1C]
    { uint32_t ea = (uint32_t)(0x972F80u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002780D9 fmul [0x00972F80]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002780DF fabs
    FstpF(c, c.esp);  // 002780E1 fstp [esp]
    x87_push(c, double(F(0x83ECE8u)));  // 002780E4 fld [0x0083ECE8]
    x87_push(c, double(F(c.esp)));  // 002780EA fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002780ED fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002780EF fstp st0
    if (!(da > db)) {  // 002780F1 jnbe 0x002780F8
        LoadSS(c, 0, R32(c.esp));  // 002780F3 movss xmm0, dword ptr [esp]
    }
    LoadSS(c, 1, R32(0x83ECA0u));  // 002780F8 movss xmm1, dword ptr [0x0083ECA0]
    c.xmm[2] = X86Xmm{};  // 00278100 xorps xmm2, xmm2
    Push(c, 0x43F50000u);  // 00278103 push 0x43F50000
    Push(c, 0x44228000u);  // 00278108 push 0x44228000
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027810D mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED28u));  // 00278111 mulss xmm0, [0x0083ED28]
    Push(c, 0xC1200000u);  // 00278119 push 0xC1200000
    Push(c, 0xC1200000u);  // 0027811E push 0xC1200000
    c.eax = c.esp + 0x14u;  // 00278123 lea eax, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00278127 movss [esp+0x14], xmm1
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0027812D movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00278133 movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00278139 movss [esp+0x20], xmm0
    CallAt(c, 0x00277BD0, 0x00278144);  // 0027813F call 0x00277BD0
    c.esp = c.esp + 0x10u;  // 00278144 add esp, 0x10
loc_00278147:
    c.esp = c.esp + 0x14u;  // 00278147 add esp, 0x14
    return Ret(c);  // 0027814A ret
}

// CG_DrawFlashFade (00278150)
// CG_DrawFlashFade: the screen fade (0x9730bc toward 0x9730b8 at (now - last frame 0x98ad54) / duration 0x9730c4 per
// frame, frames over 500 ms apart skipped; jumped to the target once the fade 0x9730c0 + 0x9730c4 is over), then, when
// above 0x83ed20, a black full-screen quad of that alpha (0x975c3c, 0x83ec0c x 0x83ec08 virtual units). eax as the game
// leaves it
void CG_DrawFlashFade(X86Context& c) {
    bool fj = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.edx = R32(0x98AD54u);  // 00278150 mov edx, [0x0098AD54]
    c.ecx = R32(0x97253Cu);  // 00278156 mov ecx, [0x0097253C]
    c.esp = c.esp - 0x10u;  // 0027815C sub esp, 0x10
    if (int32_t(c.edx) > int32_t(c.ecx)) {  // 00278161 jle 0x0027816B
        c.edx = 0u;  // 00278163 xor edx, edx
        W32(0x98AD54u, c.edx);  // 00278165 mov [0x0098AD54], edx
    }
    c.eax = R32(0x9730C0u);  // 0027816B mov eax, [0x009730C0]
    Push(c, c.esi);  // 00278170 push esi
    c.esi = R32(0x9730C4u);  // 00278171 mov esi, [0x009730C4]
    c.eax = c.eax + c.esi;  // 00278177 add eax, esi
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 0027817B jnl 0x00278187
        LoadSS(c, 0, R32(0x9730B8u));  // 0027817D movss xmm0, dword ptr [0x009730B8]
        goto loc_002781E6;  // 00278185 jmp 0x002781E6
    }
    LoadSS(c, 0, R32(0x9730BCu));  // 00278187 movss xmm0, dword ptr [0x009730BC]
    LoadSS(c, 1, R32(0x9730B8u));  // 0027818F movss xmm1, dword ptr [0x009730B8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0027819A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002781EE;  // 0027819E jnp 0x002781EE
    c.eax = c.ecx;  // 002781A0 mov eax, ecx
    c.eax = c.eax - c.edx;  // 002781A2 sub eax, edx
    ua = c.eax; ub = 0x1F4u;
    W32(0x98AD54u, c.ecx);  // 002781A9 mov [0x0098AD54], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002781EE;  // 002781AF jnl 0x002781EE
    if (int32_t(c.eax) <= 0) goto loc_002781EE;  // 002781B3 jle 0x002781EE
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.xmm[3].f[0] = float(int32_t(c.esi));  // 002781B8 cvtsi2ss xmm3, esi
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 002781BC cvtsi2ss xmm2, eax
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002781C0 divss xmm2, xmm3
    if (fa > fb) {  // 002781C4 jbe 0x002781CF
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002781C6 subss xmm0, xmm2
        fj = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 002781CA comiss xmm1, xmm0
        goto loc_002781D9;  // 002781CD jmp 0x002781D9
    }
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002781CF addss xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002781D3 movaps xmm0, xmm2
    fj = !(c.xmm[0].f[0] > c.xmm[1].f[0]);  // 002781D6 comiss xmm0, xmm1
loc_002781D9:
    W32(0x9730BCu, c.xmm[0].u[0]);  // 002781D9 movss [0x009730BC], xmm0
    if (fj) goto loc_002781EE;  // 002781E1 jbe 0x002781EE
    c.xmm[0] = c.xmm[1];  // 002781E3 movaps xmm0, xmm1
loc_002781E6:
    W32(0x9730BCu, c.xmm[0].u[0]);  // 002781E6 movss [0x009730BC], xmm0
loc_002781EE:
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002781EE fld [0x0083ED20]
    c.esi = Pop(c);  // 002781F4 pop esi
    x87_push(c, double(F(0x9730BCu)));  // 002781F5 fld [0x009730BC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002781FB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002781FD fstp st0
    if (da > db) {  // 002781FF jbe 0x0027829B
        c.xmm[1] = X86Xmm{};  // 00278205 xorps xmm1, xmm1
        c.ecx = c.esp;  // 00278208 lea ecx, [esp]
        Push(c, c.ecx);  // 0027820B push ecx
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027820C movss [esp+0x0C], xmm1
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00278212 movss [esp+0x08], xmm1
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00278218 movss [esp+0x04], xmm1
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027821E movss [esp+0x10], xmm0
        CallAt(c, R32(0x92852Cu), 0x0027822A);  // 00278224 call [0x0092852C]
        c.edx = R32(0x975C3Cu);  // 0027822A mov edx, [0x00975C3C]
        LoadSS(c, 0, R32(0x9758BCu));  // 00278230 movss xmm0, dword ptr [0x009758BC]
        c.esp = c.esp + 0x4u;  // 00278238 add esp, 0x04
        Push(c, c.edx);  // 0027823B push edx
        Push(c, 0x3F800000u);  // 0027823C push 0x3F800000
        Push(c, 0x0u);  // 00278241 push 0x00
        Push(c, 0x0u);  // 00278243 push 0x00
        Push(c, 0x0u);  // 00278245 push 0x00
        c.esp = c.esp - 0x10u;  // 00278247 sub esp, 0x10
        c.xmm[1] = c.xmm[0];  // 0027824A movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC08u));  // 0027824D mulss xmm1, [0x0083EC08]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00278255 movss [esp+0x0C], xmm1
        LoadSS(c, 1, R32(0x9758B8u));  // 0027825B movss xmm1, dword ptr [0x009758B8]
        c.xmm[2] = c.xmm[1];  // 00278263 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EC0Cu));  // 00278266 mulss xmm2, [0x0083EC0C]
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0027826E movss [esp+0x08], xmm2
        c.xmm[2] = X86Xmm{};  // 00278274 xorps xmm2, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00278277 mulss xmm0, xmm2
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027827B movss [esp+0x04], xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00278281 mulss xmm1, xmm2
        W32(c.esp, c.xmm[1].u[0]);  // 00278285 movss [esp], xmm1
        CallAt(c, R32(0x928530u), 0x00278290);  // 0027828A call [0x00928530]
        Push(c, 0x0u);  // 00278290 push 0x00
        CallAt(c, R32(0x92852Cu), 0x00278298);  // 00278292 call [0x0092852C]
        c.esp = c.esp + 0x28u;  // 00278298 add esp, 0x28
    }
    c.esp = c.esp + 0x10u;  // 0027829B add esp, 0x10
    return Ret(c);  // 0027829E ret
}

// CG_ApplyBobOffset (00278AB0): the bob offsets (0x972C24, 0x972C28) taken from y and added to z of the vector at
// eax (in: EAX)
void CG_ApplyBobOffset(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00278AB0 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972C24u);  // 00278AB5 subss xmm0, [0x00972C24]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00278ABD movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(0x972C28u));  // 00278AC2 movss xmm0, dword ptr [0x00972C28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00278ACA addss xmm0, [eax+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00278ACF movss [eax+0x08], xmm0
    return Ret(c);  // 00278AD4 ret
}

// CG_CalcWeaponBob (00278AE0)
// the gun's bob angles (0x00972fcc, fd0, fd4) at this point of the bob cycle: the lateral bob negated, the pitch the
// cycle's sine times the stance's bob amplitude, negated, the roll only on the cycle's downward half; all damped
// toward the player's 0x644 by 0x009725d8 when that is set
void CG_CalcWeaponBob(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 00278AE0 sub esp, 0x08
    x87_push(c, double(F(0x94BC98u)));  // 00278AE3 fld [0x0094BC98]
    LoadSS(c, 6, R32(0x94BA58u));  // 00278AE9 movss xmm6, dword ptr [0x0094BA58]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278AF1 fmul [0x0083ED00]
    c.xmm[1] = c.xmm[6];  // 00278AF7 movaps xmm1, xmm6
    { uint32_t ea = (uint32_t)(0x973A80u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278AFA fadd [0x00973A80]
    { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278B00 fadd [0x0083EDAC]
    FstpF(c, c.esp);  // 00278B06 fstp [esp]
    x87_push(c, double(F(0x94B308u)));  // 00278B09 fld [0x0094B308]
    c.ecx = R32(c.esp);  // 00278B0F mov ecx, [esp]
    { uint32_t ea = (uint32_t)(0x973A84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278B12 fmul [0x00973A84]
    FstpF(c, c.esp + 0x4u);  // 00278B18 fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 00278B1C mov eax, [esp+0x04]
    Push(c, c.eax);  // 00278B20 push eax
    Push(c, c.ecx);  // 00278B21 push ecx
    CallAt(c, 0x00276D50, 0x00278B27);  // 00278B22 call 0x00276D50
    { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278B27 fmul [0x0083EB34]
    c.eax = R32(0x9725F8u);  // 00278B2D mov eax, [0x009725F8]
    c.ecx = R32(0x972970u);  // 00278B32 mov ecx, [0x00972970]
    LoadSS(c, 3, R32(0x94AA90u));  // 00278B38 movss xmm3, dword ptr [0x0094AA90]
    FstpF(c, 0x972FCCu);  // 00278B40 fstp [0x00972FCC]
    LoadSS(c, 4, R32(0x94A6A0u));  // 00278B46 movss xmm4, dword ptr [0x0094A6A0]
    c.edx = R32(0x972974u);  // 00278B4E mov edx, [0x00972974]
    LoadSS(c, 5, R32(0x947E80u));  // 00278B54 movss xmm5, dword ptr [0x00947E80]
    c.esp = c.esp + 0x8u;  // 00278B5C add esp, 0x08
    if (c.eax == c.ecx) {  // 00278B61 jnz 0x00278B68
        c.xmm[0] = c.xmm[3];  // 00278B63 movaps xmm0, xmm3
        goto loc_00278B72;  // 00278B66 jmp 0x00278B72
    }
    ua = c.eax; ub = c.edx;
    c.xmm[0] = c.xmm[5];  // 00278B6A movaps xmm0, xmm5
    if (ua == ub) goto loc_00278B72;  // 00278B6D jz 0x00278B72
    c.xmm[0] = c.xmm[4];  // 00278B6F movaps xmm0, xmm4
loc_00278B72:
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 00278B72 movss xmm2, dword ptr [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00278B78 mulss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = c.xmm[6].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00278B7F movss [esp+0x04], xmm0
    if (fa > fb) {  // 00278B85 jbe 0x00278B8D
        W32(c.esp + 0x4u, c.xmm[6].u[0]);  // 00278B87 movss [esp+0x04], xmm6
    }
    ua = c.eax; ub = c.ecx;
    x87_push(c, double(F(c.esp)));  // 00278B8F fld [esp]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00278B92 fsin
    LoadSS(c, 0, R32(c.esp));  // 00278B94 movss xmm0, dword ptr [esp]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE4Cu);  // 00278B99 subss xmm0, [0x0083EE4C]
    LoadSS(c, 1, R32(0x94A450u));  // 00278BA1 movss xmm1, dword ptr [0x0094A450]
    W32(c.esp, c.xmm[0].u[0]);  // 00278BA9 movss [esp], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00278BAE mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278BB2 fmul [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278BB6 fmul [0x0083EB34]
    FstpF(c, 0x972FD0u);  // 00278BBC fstp [0x00972FD0]
    if (ua == ub) {  // 00278BC2 jnz 0x00278BC9
        c.xmm[0] = c.xmm[3];  // 00278BC4 movaps xmm0, xmm3
        goto loc_00278BD3;  // 00278BC7 jmp 0x00278BD3
    }
    ua = c.eax; ub = c.edx;
    c.xmm[0] = c.xmm[5];  // 00278BCB movaps xmm0, xmm5
    if (ua == ub) goto loc_00278BD3;  // 00278BCE jz 0x00278BD3
    c.xmm[0] = c.xmm[4];  // 00278BD0 movaps xmm0, xmm4
loc_00278BD3:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00278BD3 mulss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[6].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00278BDA movss [esp+0x04], xmm0
    if (fa > fb) {  // 00278BE0 jbe 0x00278BE8
        W32(c.esp + 0x4u, c.xmm[6].u[0]);  // 00278BE2 movss [esp+0x04], xmm6
    }
    x87_push(c, double(F(c.esp)));  // 00278BE8 fld [esp]
    c.xmm[7] = X86Xmm{};  // 00278BEB xorps xmm7, xmm7
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00278BEE fsin
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00278BF0 fst [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278BF3 fmul [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 00278BF7 fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00278BFD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00278BFF fstp st0
    if (!(da > db)) goto loc_00278C37;  // 00278C01 jbe 0x00278C37
    if (c.eax == c.ecx) {  // 00278C05 jnz 0x00278C10
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00278C07 mulss xmm3, xmm1
        c.xmm[1] = c.xmm[3];  // 00278C0B movaps xmm1, xmm3
        goto loc_00278C24;  // 00278C0E jmp 0x00278C24
    }
    if (c.eax == c.edx) {  // 00278C12 jnz 0x00278C1D
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00278C14 mulss xmm5, xmm1
        c.xmm[1] = c.xmm[5];  // 00278C18 movaps xmm1, xmm5
        goto loc_00278C24;  // 00278C1B jmp 0x00278C24
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00278C1D mulss xmm4, xmm1
    c.xmm[1] = c.xmm[4];  // 00278C21 movaps xmm1, xmm4
loc_00278C24:
    if (c.xmm[1].f[0] > c.xmm[6].f[0]) {  // 00278C27 jbe 0x00278C2C
        c.xmm[1] = c.xmm[6];  // 00278C29 movaps xmm1, xmm6
    }
    LoadSS(c, 0, R32(c.esp));  // 00278C2C movss xmm0, dword ptr [esp]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00278C31 mulss xmm0, xmm1
    goto loc_00278C3A;  // 00278C35 jmp 0x00278C3A
loc_00278C37:
    c.xmm[0] = c.xmm[7];  // 00278C37 movaps xmm0, xmm7
loc_00278C3A:
    LoadSS(c, 2, R32(0x9725D8u));  // 00278C3A movss xmm2, dword ptr [0x009725D8]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[7].f[0]));  // 00278C45 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x972FD4u, c.xmm[0].u[0]);  // 00278C49 movss [0x00972FD4], xmm0
    if (EvenParity(ua & ub)) {  // 00278C51 jnp 0x00278CA8
        LoadSS(c, 1, R32(0x83EB20u));  // 00278C53 movss xmm1, dword ptr [0x0083EB20]
        c.edx = R32(0x972ACCu);  // 00278C5B mov edx, [0x00972ACC]
        c.xmm[3] = c.xmm[1];  // 00278C61 movaps xmm3, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edx + 0x644u);  // 00278C64 subss xmm3, [edx+0x644]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00278C6C mulss xmm3, xmm2
        LoadSS(c, 2, R32(0x972FCCu));  // 00278C70 movss xmm2, dword ptr [0x00972FCC]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00278C78 subss xmm1, xmm3
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00278C7C mulss xmm2, xmm1
        W32(0x972FCCu, c.xmm[2].u[0]);  // 00278C80 movss [0x00972FCC], xmm2
        LoadSS(c, 2, R32(0x972FD0u));  // 00278C88 movss xmm2, dword ptr [0x00972FD0]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00278C90 mulss xmm2, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00278C94 mulss xmm0, xmm1
        W32(0x972FD0u, c.xmm[2].u[0]);  // 00278C98 movss [0x00972FD0], xmm2
        W32(0x972FD4u, c.xmm[0].u[0]);  // 00278CA0 movss [0x00972FD4], xmm0
    }
    c.esp = c.esp + 0x8u;  // 00278CA8 add esp, 0x08
    return Ret(c);  // 00278CAB ret
}

// CG_ShareWeaponTagBModels (00278D80)
// CG_ShareWeaponTagBModels: a weapon model's (esi) tags (+0x10 the count, +0x14 12-byte entries, the name first) and
// their brush models (+0x28 the count, +0x2c the models): the model of the last tag named "tag_b" (_stricmp) is given
// to every tag whose name starts with "tag_b" (_strnicmp, 5) and has none. An index past either count reads entry 0.
// eax the tag count
void CG_ShareWeaponTagBModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x10u);  // 00278D80 mov eax, [esi+0x10]
    Push(c, c.ebx);  // 00278D83 push ebx
    Push(c, c.edi);  // 00278D84 push edi
    c.ebx = 0u;  // 00278D85 xor ebx, ebx
    c.edi = 0u;  // 00278D87 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00278E25;  // 00278D8B jle 0x00278E25
loc_00278D91:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 00278D94 mov eax, edi
    if (ua >= ub) {  // 00278D96 jb 0x00278D9A
        c.eax = 0u;  // 00278D98 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 00278D9A mov ecx, [esi+0x14]
    c.eax = c.eax + c.eax * 2;  // 00278D9D lea eax, [eax+eax*2]
    c.eax = R32(c.ecx + c.eax * 4);  // 00278DA0 mov eax, [ecx+eax*4]
    Push(c, 0x83898Cu);  // 00278DA3 push 0x83898C
    Push(c, c.eax);  // 00278DA8 push eax
    CallAt(c, 0x001F1443, 0x00278DAE);  // 00278DA9 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 00278DAE add esp, 0x08
    if (c.eax == 0) {  // 00278DB3 jnz 0x00278DC4
        ua = c.edi; ub = R32(c.esi + 0x28u);
        c.eax = c.edi;  // 00278DB8 mov eax, edi
        if (ua >= ub) {  // 00278DBA jb 0x00278DBE
            c.eax = 0u;  // 00278DBC xor eax, eax
        }
        c.edx = R32(c.esi + 0x2Cu);  // 00278DBE mov edx, [esi+0x2C]
        c.ebx = R32(c.edx + c.eax * 4);  // 00278DC1 mov ebx, [edx+eax*4]
    }
    c.eax = R32(c.esi + 0x10u);  // 00278DC4 mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 00278DC7 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00278D91;  // 00278DCA jl 0x00278D91
    if (c.ebx == 0) goto loc_00278E25;  // 00278DCE jz 0x00278E25
    c.edi = 0u;  // 00278DD0 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00278E25;  // 00278DD4 jle 0x00278E25
loc_00278DD6:
    ua = c.edi; ub = R32(c.esi + 0x10u);
    c.eax = c.edi;  // 00278DD9 mov eax, edi
    if (ua >= ub) {  // 00278DDB jb 0x00278DDF
        c.eax = 0u;  // 00278DDD xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 00278DDF mov ecx, [esi+0x14]
    c.eax = c.eax + c.eax * 2;  // 00278DE2 lea eax, [eax+eax*2]
    c.eax = R32(c.ecx + c.eax * 4);  // 00278DE5 mov eax, [ecx+eax*4]
    Push(c, 0x5u);  // 00278DE8 push 0x05
    Push(c, 0x83898Cu);  // 00278DEA push 0x83898C
    Push(c, c.eax);  // 00278DEF push eax
    CallAt(c, 0x001F1486, 0x00278DF5);  // 00278DF0 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 00278DF5 add esp, 0x0C
    if (c.eax != 0) goto loc_00278E1D;  // 00278DFA jnz 0x00278E1D
    ua = c.edi; ub = R32(c.esi + 0x28u);
    c.eax = c.edi;  // 00278DFF mov eax, edi
    if (ua >= ub) {  // 00278E01 jb 0x00278E05
        c.eax = 0u;  // 00278E03 xor eax, eax
    }
    c.edx = R32(c.esi + 0x2Cu);  // 00278E05 mov edx, [esi+0x2C]
    if (R32(c.edx + c.eax * 4) != 0x0u) goto loc_00278E1D;  // 00278E0C jnz 0x00278E1D
    ua = c.edi; ub = R32(c.esi + 0x28u);
    c.eax = c.edi;  // 00278E11 mov eax, edi
    if (ua >= ub) {  // 00278E13 jb 0x00278E17
        c.eax = 0u;  // 00278E15 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 00278E17 mov ecx, [esi+0x2C]
    W32(c.ecx + c.eax * 4, c.ebx);  // 00278E1A mov [ecx+eax*4], ebx
loc_00278E1D:
    c.eax = R32(c.esi + 0x10u);  // 00278E1D mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 00278E20 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00278DD6;  // 00278E23 jl 0x00278DD6
loc_00278E25:
    c.edi = Pop(c);  // 00278E25 pop edi
    c.ebx = Pop(c);  // 00278E26 pop ebx
    return Ret(c);  // 00278E27 ret
}

// CG_CheckAmmo (002793F0)
// CG_CheckAmmo: the low ammo warning state (0x972eb4) from the player state (0x971aa8): the reserve ammo (+0x120 by
// each owned weapon's def +0x598; the weapons +0x400) of weapons 1 to the count (0x95f4d4) summed, 1000 each: 0 at 5000
// or more, 1 for some, 2 for none. The game skips it all when no weapon is owned, +0x404 is 0 and two words of its
// stack (a local never written and its return address) are 0, so in practice never: stack is the entry esp
void CG_CheckAmmo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x971AA8u);  // 002793F0 mov edx, [0x00971AA8]
    c.eax = R32(c.edx + 0x404u);  // 002793F6 mov eax, [edx+0x404]
    c.esp = c.esp - 0xCu;  // 002793FC sub esp, 0x0C
    Push(c, c.edi);  // 002793FF push edi
    c.edi = R32(c.edx + 0x400u);  // 00279400 mov edi, [edx+0x400]
    if (c.edi != 0) goto loc_00279422;  // 00279408 jnz 0x00279422
    if (c.eax != 0) goto loc_00279422;  // 0027940C jnz 0x00279422
    c.eax = R32(c.esp + 0xCu);  // 0027940E mov eax, [esp+0x0C]
    if (c.eax != 0) goto loc_00279422;  // 00279414 jnz 0x00279422
    c.eax = R32(c.esp + 0x10u);  // 00279416 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_002794A4;  // 0027941C jz 0x002794A4
loc_00279422:
    Push(c, c.ebx);  // 00279422 push ebx
    c.ebx = R32(0x95F4D4u);  // 00279423 mov ebx, [0x0095F4D4]
    c.ecx = 0x1u;  // 00279429 mov ecx, 0x01
    Push(c, c.ebp);  // 0027942E push ebp
    c.eax = 0u;  // 0027942F xor eax, eax
    ua = c.ebx; ub = c.ecx;
    Push(c, c.esi);  // 00279433 push esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_00279473;  // 00279434 jle 0x00279473
    c.esi = R32(0x95F4D8u);  // 00279436 mov esi, [0x0095F4D8]
    // 0027943C lea esp, [esp] (filler)
loc_00279440:
    c.ebp = 0x1u;  // 00279440 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00279445 shl ebp, cl
    if ((c.edi & c.ebp) != 0) {  // 00279449 jz 0x0027946A
        c.ebp = R32(c.esi + c.ecx * 4);  // 0027944B mov ebp, [esi+ecx*4]
        c.ebp = R32(c.ebp + 0x598u);  // 0027944E mov ebp, [ebp+0x598]
        c.ebp = R32(c.edx + c.ebp * 4 + 0x120u);  // 00279454 mov ebp, [edx+ebp*4+0x120]
        c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(0x3E8u));  // 0027945B imul ebp, ebp, 0x3E8
        c.eax = c.eax + c.ebp;  // 00279461 add eax, ebp
        if (int32_t(c.eax) >= int32_t(0x1388u)) goto loc_00279485;  // 00279468 jnl 0x00279485
    }
    c.ecx = c.ecx + 1u;  // 0027946A inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_00279440;  // 0027946D jl 0x00279440
    if (c.eax != 0) goto loc_00279497;  // 00279471 jnz 0x00279497
loc_00279473:
    c.esi = Pop(c);  // 00279473 pop esi
    c.ebp = Pop(c);  // 00279474 pop ebp
    c.ebx = Pop(c);  // 00279475 pop ebx
    W32(0x972EB4u, 0x2u);  // 00279476 mov dword ptr [0x00972EB4], 0x02
    c.edi = Pop(c);  // 00279480 pop edi
    c.esp = c.esp + 0xCu;  // 00279481 add esp, 0x0C
    return Ret(c);  // 00279484 ret
loc_00279485:
    c.esi = Pop(c);  // 00279485 pop esi
    c.ebp = Pop(c);  // 00279486 pop ebp
    c.ebx = Pop(c);  // 00279487 pop ebx
    W32(0x972EB4u, 0x0u);  // 00279488 mov dword ptr [0x00972EB4], 0x00
    c.edi = Pop(c);  // 00279492 pop edi
    c.esp = c.esp + 0xCu;  // 00279493 add esp, 0x0C
    return Ret(c);  // 00279496 ret
loc_00279497:
    c.esi = Pop(c);  // 00279497 pop esi
    c.ebp = Pop(c);  // 00279498 pop ebp
    W32(0x972EB4u, 0x1u);  // 00279499 mov dword ptr [0x00972EB4], 0x01
    c.ebx = Pop(c);  // 002794A3 pop ebx
loc_002794A4:
    c.edi = Pop(c);  // 002794A4 pop edi
    c.esp = c.esp + 0xCu;  // 002794A5 add esp, 0x0C
    return Ret(c);  // 002794A8 ret
}

// CG_Argv (002794B0)
// CG_Argv: the n-th word of the command line (or "") copied into 0x98b958 (255 bytes, terminated)
void CG_Argv(X86Context& c) {
    if (c.eax >= R32(0x934248u)) {  // 002794B6 jb 0x002794BF
        c.eax = 0x82DFEBu;  // 002794B8 mov eax, 0x82DFEB
        goto loc_002794C6;  // 002794BD jmp 0x002794C6
    }
    c.eax = R32(c.eax * 4 + 0x92DF90u);  // 002794BF mov eax, [eax*4+0x92DF90]
loc_002794C6:
    Push(c, 0xFFu);  // 002794C6 push 0xFF
    Push(c, c.eax);  // 002794CB push eax
    Push(c, 0x98B958u);  // 002794CC push 0x98B958
    CallAt(c, 0x001EED80, 0x002794D6);  // 002794D1 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002794D6 add esp, 0x0C
    W8(0x98BA57u, uint8_t(0x0u));  // 002794D9 mov byte ptr [0x0098BA57], 0x00
    c.eax = 0x98B958u;  // 002794E0 mov eax, 0x98B958
    return Ret(c);  // 002794E5 ret
}

// CG_ClearFirstWord_2794F0 (002794F0): the word at eax cleared (in: EAX)
void CG_ClearFirstWord_2794F0(X86Context& c) {
    W32(c.eax, 0x0u);  // 002794F0 mov dword ptr [eax], 0x00
    return Ret(c);  // 002794F6 ret
}

// CG_UpdateCvars (00279500)
// Cvar_Update for every vmCvar of cgameCvarTable (0x8d9d60, 0x89 entries of 16 bytes)
void CG_UpdateCvars(X86Context& c) {
    Push(c, c.ebx);  // 00279500 push ebx
    Push(c, c.esi);  // 00279501 push esi
    Push(c, c.edi);  // 00279502 push edi
    c.esi = 0x8D9D60u;  // 00279503 mov esi, 0x8D9D60
    c.edi = 0x89u;  // 00279508 mov edi, 0x89
    // 0027950D lea ecx, [ecx] (filler)
loc_00279510:
    if (c.esi == 0) goto loc_0027951F;  // 00279512 jz 0x0027951F
    c.ebx = R32(c.esi);  // 00279514 mov ebx, [esi]
    if (c.ebx == 0) goto loc_0027951F;  // 00279518 jz 0x0027951F
    CallAt(c, 0x00296EC0, 0x0027951F);  // 0027951A call 0x00296EC0
loc_0027951F:
    c.esi = c.esi + 0x10u;  // 0027951F add esi, 0x10
    c.edi = c.edi - 1u;  // 00279522 dec edi
    if (c.edi != 0) goto loc_00279510;  // 00279523 jnz 0x00279510
    c.edi = Pop(c);  // 00279525 pop edi
    c.esi = Pop(c);  // 00279526 pop esi
    c.ebx = Pop(c);  // 00279527 pop ebx
    return Ret(c);  // 00279528 ret
}

// CG_AddRefEntity (002795B0): the entity's refEntity (+0x3C) added to the scene (in: EAX)
void CG_AddRefEntity(X86Context& c) {
    Push(c, c.esi);  // 002795B0 push esi
    c.esi = c.eax;  // 002795B1 mov esi, eax
    Push(c, 0xFFFFFFFFu);  // 002795B3 push 0xFFFFFFFF
    c.esi = c.esi + 0x3Cu;  // 002795B5 add esi, 0x3C
    CallAt(c, 0x00238820, 0x002795BD);  // 002795B8 call 0x00238820
    c.esp = c.esp + 0x4u;  // 002795BD add esp, 0x04
    c.esi = Pop(c);  // 002795C0 pop esi
    return Ret(c);  // 002795C1 ret
}

// CG_AllocLocalEntity (002795D0)
// a zeroed local entity linked in at the active list's tail (0x95f74c); with none free, the one at the list's head
// (the oldest) is freed for it
void CG_AllocLocalEntity(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x94C9D8u);  // 002795D0 mov edx, [0x0094C9D8]
    ua = c.edx;
    Push(c, c.esi);  // 002795D8 push esi
    Push(c, c.edi);  // 002795D9 push edi
    if (ua == 0) {  // 002795DA jnz 0x0027960E
        c.esi = R32(0x95F748u);  // 002795DC mov esi, [0x0095F748]
        if (R32(c.esi) == 0x0u) {  // 002795E5 jnz 0x002795FA
            Push(c, 0x839910u);  // 002795E7 push 0x839910
            CallAt(c, 0x00277630, 0x002795F1);  // 002795EC call 0x00277630
            c.edx = R32(0x94C9D8u);  // 002795F1 mov edx, [0x0094C9D8]
            c.esp = c.esp + 0x4u;  // 002795F7 add esp, 0x04
        }
        c.ecx = R32(c.esi + 0x4u);  // 002795FA mov ecx, [esi+0x04]
        c.eax = R32(c.esi);  // 002795FD mov eax, [esi]
        W32(c.eax + 0x4u, c.ecx);  // 002795FF mov [eax+0x04], ecx
        c.eax = R32(c.esi + 0x4u);  // 00279602 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 00279605 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 00279607 mov [eax], ecx
        W32(c.esi + 0x4u, c.edx);  // 00279609 mov [esi+0x04], edx
        c.edx = c.esi;  // 0027960C mov edx, esi
    }
    c.eax = R32(c.edx + 0x4u);  // 0027960E mov eax, [edx+0x04]
    c.esi = c.edx + 0x4u;  // 00279611 lea esi, [edx+0x04]
    W32(0x94C9D8u, c.eax);  // 00279614 mov [0x0094C9D8], eax
    c.eax = 0u;  // 00279619 xor eax, eax
    c.ecx = 0x27u;  // 0027961B mov ecx, 0x27
    c.edi = c.edx;  // 00279620 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 00279622 rep stosd
    c.ecx = R32(0x95F74Cu);  // 00279624 mov ecx, [0x0095F74C]
    W32(c.esi, c.ecx);  // 0027962A mov [esi], ecx
    W32(c.edx, 0x95F748u);  // 0027962C mov dword ptr [edx], 0x95F748
    c.eax = R32(0x95F74Cu);  // 00279632 mov eax, [0x0095F74C]
    W32(c.eax, c.edx);  // 00279637 mov [eax], edx
    c.edi = Pop(c);  // 00279639 pop edi
    W32(0x95F74Cu, c.edx);  // 0027963A mov [0x0095F74C], edx
    c.eax = c.edx;  // 00279640 mov eax, edx
    c.esi = Pop(c);  // 00279642 pop esi
    return Ret(c);  // 00279643 ret
}

// CG_LerpEntityAngles (00279800): an entity's (eax) angles from +0x44 to +0x50 taken the short way round and
// interpolated by the frame fraction (0x972530) into +0x70 (in: EAX)
void CG_LerpEntityAngles(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax + 0x50u));  // 00279800 movss xmm0, dword ptr [eax+0x50]
    LoadSS(c, 1, R32(c.eax + 0x44u));  // 00279805 movss xmm1, dword ptr [eax+0x44]
    LoadSS(c, 3, R32(0x83EB60u));  // 0027980A movss xmm3, dword ptr [0x0083EB60]
    LoadSS(c, 2, R32(0x972530u));  // 00279812 movss xmm2, dword ptr [0x00972530]
    c.xmm[4] = c.xmm[0];  // 0027981A movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0027981D subss xmm4, xmm1
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 4, R32(0x83EBCCu));  // 00279824 movss xmm4, dword ptr [0x0083EBCC]
    if (fa > fb) {  // 0027982C jbe 0x00279832
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0027982E subss xmm0, xmm4
    }
    LoadSS(c, 5, R32(0x83EBD0u));  // 00279832 movss xmm5, dword ptr [0x0083EBD0]
    c.xmm[6] = c.xmm[0];  // 0027983A movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 0027983D subss xmm6, xmm1
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 00279844 jbe 0x0027984A
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00279846 addss xmm0, xmm4
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0027984A subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027984E mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00279852 addss xmm0, xmm1
    W32(c.eax + 0x70u, c.xmm[0].u[0]);  // 00279856 movss [eax+0x70], xmm0
    LoadSS(c, 0, R32(c.eax + 0x54u));  // 0027985B movss xmm0, dword ptr [eax+0x54]
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 00279860 movss xmm1, dword ptr [eax+0x48]
    c.xmm[6] = c.xmm[0];  // 00279865 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 00279868 subss xmm6, xmm1
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {  // 0027986F jbe 0x00279875
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00279871 subss xmm0, xmm4
    }
    c.xmm[6] = c.xmm[0];  // 00279875 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 00279878 subss xmm6, xmm1
    if (c.xmm[5].f[0] > c.xmm[6].f[0]) {  // 0027987F jbe 0x00279885
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00279881 addss xmm0, xmm4
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00279885 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00279889 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027988D addss xmm0, xmm1
    W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 00279891 movss [eax+0x74], xmm0
    LoadSS(c, 0, R32(c.eax + 0x58u));  // 00279896 movss xmm0, dword ptr [eax+0x58]
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 0027989B movss xmm1, dword ptr [eax+0x4C]
    c.xmm[6] = c.xmm[0];  // 002798A0 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002798A3 subss xmm6, xmm1
    if (c.xmm[6].f[0] > c.xmm[3].f[0]) {  // 002798AA jbe 0x002798B0
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002798AC subss xmm0, xmm4
    }
    c.xmm[3] = c.xmm[0];  // 002798B0 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002798B3 subss xmm3, xmm1
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) {  // 002798BA jbe 0x002798C0
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002798BC addss xmm0, xmm4
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002798C0 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002798C4 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002798C8 addss xmm0, xmm1
    W32(c.eax + 0x78u, c.xmm[0].u[0]);  // 002798CC movss [eax+0x78], xmm0
    return Ret(c);  // 002798D1 ret
}

// CG_CopyLerpOrigin (002798E0): the origin (+0x140) copied to +0x60 (in: EAX)
void CG_CopyLerpOrigin(X86Context& c) {
    c.ecx = R32(c.eax + 0x140u);  // 002798E0 mov ecx, [eax+0x140]
    W32(c.eax + 0x60u, c.ecx);  // 002798E6 mov [eax+0x60], ecx
    c.edx = R32(c.eax + 0x144u);  // 002798E9 mov edx, [eax+0x144]
    W32(c.eax + 0x64u, c.edx);  // 002798EF mov [eax+0x64], edx
    c.ecx = R32(c.eax + 0x148u);  // 002798F2 mov ecx, [eax+0x148]
    W32(c.eax + 0x68u, c.ecx);  // 002798F8 mov [eax+0x68], ecx
    return Ret(c);  // 002798FB ret
}

// CG_ConsoleCommand (00279DD0)
// CG_ConsoleCommand: the command word (or "") into the argument buffer and the table's function of that name run;
// whether there was one
void CG_ConsoleCommand(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x934248u);  // 00279DD0 mov eax, [0x00934248]
    ua = c.eax;
    c.eax = 0x82DFEBu;  // 00279DD7 mov eax, 0x82DFEB
    if (int32_t(ua) != 0) {  // 00279DDC jbe 0x00279DE3
        c.eax = R32(0x92DF90u);  // 00279DDE mov eax, [0x0092DF90]
    }
    Push(c, c.esi);  // 00279DE3 push esi
    Push(c, c.edi);  // 00279DE4 push edi
    Push(c, 0xFFu);  // 00279DE5 push 0xFF
    Push(c, c.eax);  // 00279DEA push eax
    Push(c, 0x98B958u);  // 00279DEB push 0x98B958
    CallAt(c, 0x001EED80, 0x00279DF5);  // 00279DF0 call 0x001EED80
    c.eax = R32(0x82F420u);  // 00279DF5 mov eax, [0x0082F420]
    c.esp = c.esp + 0xCu;  // 00279DFA add esp, 0x0C
    c.edi = 0u;  // 00279DFD xor edi, edi
    ua = c.eax;
    W8(0x98BA57u, uint8_t(0x0u));  // 00279E01 mov byte ptr [0x0098BA57], 0x00
    if (ua == 0) goto loc_00279E3B;  // 00279E08 jz 0x00279E3B
    c.eax = 0x82F420u;  // 00279E0A mov eax, 0x82F420
    c.esi = c.eax;  // 00279E0F mov esi, eax
loc_00279E11:
    c.eax = R32(c.eax);  // 00279E11 mov eax, [eax]
    if (c.eax != 0) {  // 00279E15 jz 0x00279E2E
        Push(c, 0x1869Fu);  // 00279E17 push 0x1869F
        Push(c, c.eax);  // 00279E1C push eax
        Push(c, 0x98B958u);  // 00279E1D push 0x98B958
        CallAt(c, 0x000441C0, 0x00279E27);  // 00279E22 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 00279E27 add esp, 0x0C
        if (c.eax == 0) goto loc_00279E40;  // 00279E2C jz 0x00279E40
    }
    c.ecx = R32(c.esi + 0x8u);  // 00279E2E mov ecx, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 00279E31 add esi, 0x08
    c.edi = c.edi + 1u;  // 00279E34 inc edi
    ua = c.ecx;
    c.eax = c.esi;  // 00279E37 mov eax, esi
    if (ua != 0) goto loc_00279E11;  // 00279E39 jnz 0x00279E11
loc_00279E3B:
    c.edi = Pop(c);  // 00279E3B pop edi
    c.eax = 0u;  // 00279E3C xor eax, eax
    c.esi = Pop(c);  // 00279E3E pop esi
    return Ret(c);  // 00279E3F ret
loc_00279E40:
    CallAt(c, R32(c.edi * 8 + 0x82F424u), 0x00279E47);  // 00279E40 call [edi*8+0x82F424]
    c.edi = Pop(c);  // 00279E47 pop edi
    c.eax = 0x1u;  // 00279E48 mov eax, 0x01
    c.esi = Pop(c);  // 00279E4D pop esi
    return Ret(c);  // 00279E4E ret
}

// CG_Fade_f (00279E50)
// "fade r g b a seconds": a screen fade (target 0x9730b8, start 0x9730c0, duration 0x9730c4) to alpha a / 255
// (0x83eb30) over the seconds; with no duration the current alpha (0x9730bc) is set at once. The colour is read and
// dropped.
void CG_Fade_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 00279E50 mov eax, [0x00934248]
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_00279FAD;  // 00279E58 jl 0x00279FAD
    ua = c.eax; ub = 0x1u;
    c.eax = 0x82DFEBu;  // 00279E61 mov eax, 0x82DFEB
    if (ua > ub) {  // 00279E66 jbe 0x00279E6D
        c.eax = R32(0x92DF94u);  // 00279E68 mov eax, [0x0092DF94]
    }
    Push(c, c.ebx);  // 00279E6D push ebx
    Push(c, c.esi);  // 00279E6E push esi
    Push(c, 0xFFu);  // 00279E6F push 0xFF
    Push(c, c.eax);  // 00279E74 push eax
    Push(c, 0x98B958u);  // 00279E75 push 0x98B958
    CallAt(c, 0x001EED80, 0x00279E7F);  // 00279E7A call 0x001EED80
    SetLow8(c.ebx, 0u);  // 00279E7F xor bl, bl
    Push(c, 0x98B958u);  // 00279E81 push 0x98B958
    W8(0x98BA57u, uint8_t((c.ebx & 0xFF)));  // 00279E86 mov byte ptr [0x0098BA57], bl
    CallAt(c, 0x001EEB81, 0x00279E91);  // 00279E8C call 0x001EEB81
    c.eax = R32(0x934248u);  // 00279E91 mov eax, [0x00934248]
    c.esp = c.esp + 0x10u;  // 00279E96 add esp, 0x10
    ua = c.eax; ub = 0x2u;
    c.eax = 0x82DFEBu;  // 00279E9C mov eax, 0x82DFEB
    if (ua > ub) {  // 00279EA1 jbe 0x00279EA8
        c.eax = R32(0x92DF98u);  // 00279EA3 mov eax, [0x0092DF98]
    }
    Push(c, 0xFFu);  // 00279EA8 push 0xFF
    Push(c, c.eax);  // 00279EAD push eax
    Push(c, 0x98B958u);  // 00279EAE push 0x98B958
    CallAt(c, 0x001EED80, 0x00279EB8);  // 00279EB3 call 0x001EED80
    Push(c, 0x98B958u);  // 00279EB8 push 0x98B958
    W8(0x98BA57u, uint8_t((c.ebx & 0xFF)));  // 00279EBD mov byte ptr [0x0098BA57], bl
    CallAt(c, 0x001EEB81, 0x00279EC8);  // 00279EC3 call 0x001EEB81
    c.eax = R32(0x934248u);  // 00279EC8 mov eax, [0x00934248]
    c.esp = c.esp + 0x10u;  // 00279ECD add esp, 0x10
    ua = c.eax; ub = 0x3u;
    c.eax = 0x82DFEBu;  // 00279ED3 mov eax, 0x82DFEB
    if (ua > ub) {  // 00279ED8 jbe 0x00279EDF
        c.eax = R32(0x92DF9Cu);  // 00279EDA mov eax, [0x0092DF9C]
    }
    Push(c, 0xFFu);  // 00279EDF push 0xFF
    Push(c, c.eax);  // 00279EE4 push eax
    Push(c, 0x98B958u);  // 00279EE5 push 0x98B958
    CallAt(c, 0x001EED80, 0x00279EEF);  // 00279EEA call 0x001EED80
    Push(c, 0x98B958u);  // 00279EEF push 0x98B958
    W8(0x98BA57u, uint8_t((c.ebx & 0xFF)));  // 00279EF4 mov byte ptr [0x0098BA57], bl
    CallAt(c, 0x001EEB81, 0x00279EFF);  // 00279EFA call 0x001EEB81
    c.eax = R32(0x934248u);  // 00279EFF mov eax, [0x00934248]
    c.esp = c.esp + 0x10u;  // 00279F04 add esp, 0x10
    ua = c.eax; ub = 0x4u;
    c.eax = 0x82DFEBu;  // 00279F0A mov eax, 0x82DFEB
    if (ua > ub) {  // 00279F0F jbe 0x00279F16
        c.eax = R32(0x92DFA0u);  // 00279F11 mov eax, [0x0092DFA0]
    }
    Push(c, 0xFFu);  // 00279F16 push 0xFF
    Push(c, c.eax);  // 00279F1B push eax
    Push(c, 0x98B958u);  // 00279F1C push 0x98B958
    CallAt(c, 0x001EED80, 0x00279F26);  // 00279F21 call 0x001EED80
    Push(c, 0x98B958u);  // 00279F26 push 0x98B958
    W8(0x98BA57u, uint8_t((c.ebx & 0xFF)));  // 00279F2B mov byte ptr [0x0098BA57], bl
    CallAt(c, 0x001EEB81, 0x00279F36);  // 00279F31 call 0x001EEB81
    c.esi = c.eax;  // 00279F36 mov esi, eax
    c.eax = R32(0x934248u);  // 00279F38 mov eax, [0x00934248]
    c.esp = c.esp + 0x10u;  // 00279F3D add esp, 0x10
    ua = c.eax; ub = 0x5u;
    c.eax = 0x82DFEBu;  // 00279F43 mov eax, 0x82DFEB
    if (ua > ub) {  // 00279F48 jbe 0x00279F4F
        c.eax = R32(0x92DFA4u);  // 00279F4A mov eax, [0x0092DFA4]
    }
    Push(c, 0xFFu);  // 00279F4F push 0xFF
    Push(c, c.eax);  // 00279F54 push eax
    Push(c, 0x98B958u);  // 00279F55 push 0x98B958
    CallAt(c, 0x001EED80, 0x00279F5F);  // 00279F5A call 0x001EED80
    Push(c, 0x98B958u);  // 00279F5F push 0x98B958
    W8(0x98BA57u, uint8_t((c.ebx & 0xFF)));  // 00279F64 mov byte ptr [0x0098BA57], bl
    CallAt(c, 0x001EEB81, 0x00279F6F);  // 00279F6A call 0x001EEB81
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00279F6F imul eax, eax, 0x3E8
    c.ecx = R32(0x97253Cu);  // 00279F75 mov ecx, [0x0097253C]
    c.esp = c.esp + 0x10u;  // 00279F7B add esp, 0x10
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00279F7E cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB30u));  // 00279F82 mulss xmm0, [0x0083EB30]
    W32(0x9730C4u, c.eax);  // 00279F8A mov [0x009730C4], eax
    c.eax = c.eax + c.ecx;  // 00279F8F add eax, ecx
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 00279F93 pop esi
    W32(0x9730B8u, c.xmm[0].u[0]);  // 00279F94 movss [0x009730B8], xmm0
    W32(0x9730C0u, c.ecx);  // 00279F9C mov [0x009730C0], ecx
    c.ebx = Pop(c);  // 00279FA2 pop ebx
    if (int32_t(ua) > int32_t(ub)) goto loc_00279FAD;  // 00279FA3 jnle 0x00279FAD
    W32(0x9730BCu, c.xmm[0].u[0]);  // 00279FA5 movss [0x009730BC], xmm0
loc_00279FAD:
    return Ret(c);  // 00279FAD ret
}

// CG_EmptyUnused_279FF0 (00279FF0)
void CG_EmptyUnused_279FF0(X86Context& c) {
    return Ret(c);  // 00279FF0 ret
}

// CG_GetGrenadeAmmoCount (0027A240)
// the grenades the player carries: clip (0x009727d0 by def +0x5a0) and stock (0x00972660 by def +0x598) of each
// weapon he has whose class (def +0x98) is 5
void CG_GetGrenadeAmmoCount(X86Context& c) {
    Push(c, c.edi);  // 0027A240 push edi
    c.edi = R32(0x95F4D4u);  // 0027A241 mov edi, [0x0095F4D4]
    c.edx = 0x1u;  // 0027A247 mov edx, 0x01
    c.eax = 0u;  // 0027A24C xor eax, eax
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_0027A2A9;  // 0027A250 jl 0x0027A2A9
    Push(c, c.ebp);  // 0027A252 push ebp
    Push(c, c.esi);  // 0027A253 push esi
    c.esi = R32(0x95F4D8u);  // 0027A254 mov esi, [0x0095F4D8]
    // 0027A25A lea ebx, [ebx] (filler)
loc_0027A260:
    c.ecx = c.edx;  // 0027A260 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0027A262 and ecx, 0x1F
    c.ebp = 0x1u;  // 0027A265 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0027A26A shl ebp, cl
    c.ecx = c.edx;  // 0027A26C mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0027A26E sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.ebp) == 0) goto loc_0027A2A2;  // 0027A278 jz 0x0027A2A2
    c.ecx = R32(c.esi + c.edx * 4);  // 0027A27A mov ecx, [esi+edx*4]
    if (R32(c.ecx + 0x98u) != 0x5u) goto loc_0027A2A2;  // 0027A284 jnz 0x0027A2A2
    c.ebp = R32(c.ecx + 0x5A0u);  // 0027A286 mov ebp, [ecx+0x5A0]
    c.ecx = R32(c.ecx + 0x598u);  // 0027A28C mov ecx, [ecx+0x598]
    c.ebp = R32(c.ebp * 4 + 0x9727D0u);  // 0027A292 mov ebp, [ebp*4+0x9727D0]
    c.ebp = c.ebp + R32(c.ecx * 4 + 0x972660u);  // 0027A299 add ebp, [ecx*4+0x972660]
    c.eax = c.eax + c.ebp;  // 0027A2A0 add eax, ebp
loc_0027A2A2:
    c.edx = c.edx + 1u;  // 0027A2A2 inc edx
    if (int32_t(c.edx) <= int32_t(c.edi)) goto loc_0027A260;  // 0027A2A5 jle 0x0027A260
    c.esi = Pop(c);  // 0027A2A7 pop esi
    c.ebp = Pop(c);  // 0027A2A8 pop ebp
loc_0027A2A9:
    c.edi = Pop(c);  // 0027A2A9 pop edi
    return Ret(c);  // 0027A2AA ret
}

// CG_InitConsoleCommands (0027ACB0)
// the client game's console commands (the table at 0x82f420: name, function) and five more names with no function
// registered (Cmd_AddCommand)
void CG_InitConsoleCommands(X86Context& c) {
    c.eax = R32(0x82F420u);  // 0027ACB0 mov eax, [0x0082F420]
    if (c.eax == 0) goto loc_0027ACD6;  // 0027ACB7 jz 0x0027ACD6
    Push(c, c.esi);  // 0027ACB9 push esi
    c.esi = 0x82F420u;  // 0027ACBA mov esi, 0x82F420
loc_0027ACC0:
    Push(c, 0x0u);  // 0027ACC0 push 0x00
    Push(c, c.eax);  // 0027ACC2 push eax
    CallAt(c, 0x002BA5C0, 0x0027ACC8);  // 0027ACC3 call 0x002BA5C0
    c.eax = R32(c.esi + 0x8u);  // 0027ACC8 mov eax, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 0027ACCB add esi, 0x08
    c.esp = c.esp + 0x8u;  // 0027ACCE add esp, 0x08
    if (c.eax != 0) goto loc_0027ACC0;  // 0027ACD3 jnz 0x0027ACC0
    c.esi = Pop(c);  // 0027ACD5 pop esi
loc_0027ACD6:
    Push(c, 0x0u);  // 0027ACD6 push 0x00
    Push(c, 0x839AF4u);  // 0027ACD8 push 0x839AF4
    CallAt(c, 0x002BA5C0, 0x0027ACE2);  // 0027ACDD call 0x002BA5C0
    Push(c, 0x0u);  // 0027ACE2 push 0x00
    Push(c, 0x839AE8u);  // 0027ACE4 push 0x839AE8
    CallAt(c, 0x002BA5C0, 0x0027ACEE);  // 0027ACE9 call 0x002BA5C0
    Push(c, 0x0u);  // 0027ACEE push 0x00
    Push(c, 0x839AD8u);  // 0027ACF0 push 0x839AD8
    CallAt(c, 0x002BA5C0, 0x0027ACFA);  // 0027ACF5 call 0x002BA5C0
    Push(c, 0x0u);  // 0027ACFA push 0x00
    Push(c, 0x839ACCu);  // 0027ACFC push 0x839ACC
    CallAt(c, 0x002BA5C0, 0x0027AD06);  // 0027AD01 call 0x002BA5C0
    Push(c, 0x0u);  // 0027AD06 push 0x00
    Push(c, 0x839AC4u);  // 0027AD08 push 0x839AC4
    CallAt(c, 0x002BA5C0, 0x0027AD12);  // 0027AD0D call 0x002BA5C0
    c.esp = c.esp + 0x28u;  // 0027AD12 add esp, 0x28
    return Ret(c);  // 0027AD15 ret
}

// CG_ParseObjective (0027ADE0)
// objective configstring index into the objective record 0x00972748 + index * 0x98: "state" (+0; turning 4 stamps
// +0x10 with cg.time), "str" (+0x18, up to 0x7f characters), "org" (+4, three floats) and "ring" (+0x14; a change
// stamps +0x10); an empty string or state 0 clears the record (+0x10 = -1)
void CG_ParseObjective(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0027ADE0 push ebx
    Push(c, c.ebp);  // 0027ADE1 push ebp
    Push(c, c.esi);  // 0027ADE2 push esi
    c.esi = c.eax;  // 0027ADE3 mov esi, eax
    ua = c.esi;
    Push(c, c.edi);  // 0027ADE7 push edi
    if (int32_t(ua) < 0) goto loc_0027AE02;  // 0027ADE8 jl 0x0027AE02
    if (int32_t(c.esi) >= int32_t(0x400u)) goto loc_0027AE02;  // 0027ADF0 jnl 0x0027AE02
    c.eax = R32(c.esi * 4 + 0x9606B8u);  // 0027ADF2 mov eax, [esi*4+0x9606B8]
    if (c.eax == 0) goto loc_0027AE02;  // 0027ADFB jz 0x0027AE02
    c.ebp = c.eax + 0x6u;  // 0027ADFD lea ebp, [eax+0x06]
    goto loc_0027AE04;  // 0027AE00 jmp 0x0027AE04
loc_0027AE02:
    c.ebp = 0u;  // 0027AE02 xor ebp, ebp
loc_0027AE04:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 0027AE04 mov al, byte ptr [ebp]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x98u));  // 0027AE07 imul esi, esi, 0x98
    c.esi = c.esi + 0x972748u;  // 0027AE0D add esi, 0x972748
    if ((c.eax & 0xFF) == 0) {  // 0027AE15 jnz 0x0027AE1F
        W32(c.esi, 0x0u);  // 0027AE17 mov dword ptr [esi], 0x00
        goto loc_0027AE5C;  // 0027AE1D jmp 0x0027AE5C
    }
    c.ebx = R32(c.esi);  // 0027AE1F mov ebx, [esi]
    c.edi = 0x831B30u;  // 0027AE21 mov edi, 0x831B30
    c.ecx = c.ebp;  // 0027AE26 mov ecx, ebp
    CallAt(c, 0x002B8F50, 0x0027AE2D);  // 0027AE28 call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0027AE30 jnz 0x0027AE3A
        W32(c.esi, 0x0u);  // 0027AE32 mov dword ptr [esi], 0x00
        goto loc_0027AE45;  // 0027AE38 jmp 0x0027AE45
    }
    Push(c, c.eax);  // 0027AE3A push eax
    CallAt(c, 0x001EEB81, 0x0027AE40);  // 0027AE3B call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 0027AE40 add esp, 0x04
    W32(c.esi, c.eax);  // 0027AE43 mov [esi], eax
loc_0027AE45:
    if (c.ebx == 0x4u) goto loc_0027AE57;  // 0027AE48 jz 0x0027AE57
    if (R32(c.esi) != 0x4u) goto loc_0027AE57;  // 0027AE4D jnz 0x0027AE57
    c.eax = R32(0x97253Cu);  // 0027AE4F mov eax, [0x0097253C]
    W32(c.esi + 0x10u, c.eax);  // 0027AE54 mov [esi+0x10], eax
loc_0027AE57:
    if (R32(c.esi) != 0x0u) goto loc_0027AE85;  // 0027AE5A jnz 0x0027AE85
loc_0027AE5C:
    c.xmm[0] = X86Xmm{};  // 0027AE5C xorps xmm0, xmm0
    c.edi = Pop(c);  // 0027AE5F pop edi
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0027AE60 movss [esi+0x0C], xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0027AE65 movss [esi+0x08], xmm0
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0027AE6A movss [esi+0x04], xmm0
    W8(c.esi + 0x18u, uint8_t(0x0u));  // 0027AE6F mov byte ptr [esi+0x18], 0x00
    W32(c.esi + 0x10u, 0xFFFFFFFFu);  // 0027AE73 mov dword ptr [esi+0x10], 0xFFFFFFFF
    W32(c.esi + 0x14u, 0x0u);  // 0027AE7A mov dword ptr [esi+0x14], 0x00
    c.esi = Pop(c);  // 0027AE81 pop esi
    c.ebp = Pop(c);  // 0027AE82 pop ebp
    c.ebx = Pop(c);  // 0027AE83 pop ebx
    return Ret(c);  // 0027AE84 ret
loc_0027AE85:
    c.edi = 0x831A78u;  // 0027AE85 mov edi, 0x831A78
    c.ecx = c.ebp;  // 0027AE8A mov ecx, ebp
    CallAt(c, 0x002B8F50, 0x0027AE91);  // 0027AE8C call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0027AE94 jnz 0x0027AE9C
        W8(c.esi + 0x18u, uint8_t(0x0u));  // 0027AE96 mov byte ptr [esi+0x18], 0x00
        goto loc_0027AEAF;  // 0027AE9A jmp 0x0027AEAF
    }
    Push(c, 0x7Fu);  // 0027AE9C push 0x7F
    Push(c, c.eax);  // 0027AE9E push eax
    c.edi = c.esi + 0x18u;  // 0027AE9F lea edi, [esi+0x18]
    Push(c, c.edi);  // 0027AEA2 push edi
    CallAt(c, 0x001EED80, 0x0027AEA8);  // 0027AEA3 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0027AEA8 add esp, 0x0C
    W8(c.edi + 0x7Fu, uint8_t(0x0u));  // 0027AEAB mov byte ptr [edi+0x7F], 0x00
loc_0027AEAF:
    c.edi = 0x831A2Cu;  // 0027AEAF mov edi, 0x831A2C
    c.ecx = c.ebp;  // 0027AEB4 mov ecx, ebp
    CallAt(c, 0x002B8F50, 0x0027AEBB);  // 0027AEB6 call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0027AEBE jnz 0x0027AED4
        c.xmm[0] = X86Xmm{};  // 0027AEC0 xorps xmm0, xmm0
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0027AEC3 movss [esi+0x0C], xmm0
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0027AEC8 movss [esi+0x08], xmm0
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0027AECD movss [esi+0x04], xmm0
        goto loc_0027AEEE;  // 0027AED2 jmp 0x0027AEEE
    }
    c.ecx = c.esi + 0xCu;  // 0027AED4 lea ecx, [esi+0x0C]
    Push(c, c.ecx);  // 0027AED7 push ecx
    c.edx = c.esi + 0x8u;  // 0027AED8 lea edx, [esi+0x08]
    Push(c, c.edx);  // 0027AEDB push edx
    c.ecx = c.esi + 0x4u;  // 0027AEDC lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 0027AEDF push ecx
    Push(c, 0x838C70u);  // 0027AEE0 push 0x838C70
    Push(c, c.eax);  // 0027AEE5 push eax
    CallAt(c, 0x001F07E1, 0x0027AEEB);  // 0027AEE6 call 0x001F07E1
    c.esp = c.esp + 0x14u;  // 0027AEEB add esp, 0x14
loc_0027AEEE:
    c.ebx = R32(c.esi + 0x14u);  // 0027AEEE mov ebx, [esi+0x14]
    c.edi = 0x831A24u;  // 0027AEF1 mov edi, 0x831A24
    c.ecx = c.ebp;  // 0027AEF6 mov ecx, ebp
    CallAt(c, 0x002B8F50, 0x0027AEFD);  // 0027AEF8 call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0027AF00 jnz 0x0027AF06
        c.eax = 0u;  // 0027AF02 xor eax, eax
        goto loc_0027AF0F;  // 0027AF04 jmp 0x0027AF0F
    }
    Push(c, c.eax);  // 0027AF06 push eax
    CallAt(c, 0x001EEB81, 0x0027AF0C);  // 0027AF07 call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 0027AF0C add esp, 0x04
loc_0027AF0F:
    ua = c.ebx; ub = c.eax;
    W32(c.esi + 0x14u, c.eax);  // 0027AF11 mov [esi+0x14], eax
    if (ua != ub) {  // 0027AF14 jz 0x0027AF1F
        c.edx = R32(0x97253Cu);  // 0027AF16 mov edx, [0x0097253C]
        W32(c.esi + 0x10u, c.edx);  // 0027AF1C mov [esi+0x10], edx
    }
    c.edi = Pop(c);  // 0027AF1F pop edi
    c.esi = Pop(c);  // 0027AF20 pop esi
    c.ebp = Pop(c);  // 0027AF21 pop ebp
    c.ebx = Pop(c);  // 0027AF22 pop ebx
    return Ret(c);  // 0027AF23 ret
}

// CG_PrecacheConfigStringAssets (0027B9A0)
// the assets of config strings 0x2d4..0x3d3 precached
void CG_PrecacheConfigStringAssets(X86Context& c) {
    Push(c, c.esi);  // 0027B9A0 push esi
    c.esi = 0x961208u;  // 0027B9A1 mov esi, 0x961208
loc_0027B9A6:
    if (int32_t(c.esi) < int32_t(0x9606B8u)) goto loc_0027B9C1;  // 0027B9AC jl 0x0027B9C1
    if (int32_t(c.esi) >= int32_t(0x9616B8u)) goto loc_0027B9C1;  // 0027B9B4 jnl 0x0027B9C1
    c.eax = R32(c.esi);  // 0027B9B6 mov eax, [esi]
    if (c.eax == 0) goto loc_0027B9C1;  // 0027B9BA jz 0x0027B9C1
    c.eax = c.eax + 0x6u;  // 0027B9BC add eax, 0x06
    goto loc_0027B9C3;  // 0027B9BF jmp 0x0027B9C3
loc_0027B9C1:
    c.eax = 0u;  // 0027B9C1 xor eax, eax
loc_0027B9C3:
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0027B9C6 jz 0x0027B9D4
        Push(c, 0x5u);  // 0027B9C8 push 0x05
        Push(c, c.eax);  // 0027B9CA push eax
        CallAt(c, R32(0x9284F8u), 0x0027B9D1);  // 0027B9CB call [0x009284F8]
        c.esp = c.esp + 0x8u;  // 0027B9D1 add esp, 0x08
    }
    c.esi = c.esi + 0x4u;  // 0027B9D4 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x961604u)) goto loc_0027B9A6;  // 0027B9DD jl 0x0027B9A6
    c.esi = Pop(c);  // 0027B9DF pop esi
    return Ret(c);  // 0027B9E0 ret
}

// CG_TranslateString (0027B9F0)
// a localized string: the string table's text for a reference (the localization cvar 0x929b4c on, two characters or
// more); a reference with none is copied into 0x98bd20 between the missing-text markers (0x833404.., 0x8333fc..) when
// 0x949984 is set, with a warning naming it when 0x9491a4 is set, or as it is
void CG_TranslateString(X86Context& c) {
    Push(c, c.esi);  // 0027B9F0 push esi
    c.esi = c.eax;  // 0027B9F1 mov esi, eax
    c.eax = R32(0x929B4Cu);  // 0027B9F3 mov eax, [0x00929B4C]
    if (c.eax == 0) goto loc_0027BA16;  // 0027B9FA jz 0x0027BA16
    c.ecx = R32(c.eax + 0x20u);  // 0027B9FC mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_0027BA16;  // 0027BA01 jz 0x0027BA16
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0027BA16;  // 0027BA06 jz 0x0027BA16
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 0027BA08 mov al, byte ptr [esi+0x01]
    if ((c.eax & 0xFF) == 0) goto loc_0027BA16;  // 0027BA0D jz 0x0027BA16
    CallAt(c, 0x0029D5F0, 0x0027BA14);  // 0027BA0F call 0x0029D5F0
    goto loc_0027BA18;  // 0027BA14 jmp 0x0027BA18
loc_0027BA16:
    c.eax = c.esi;  // 0027BA16 mov eax, esi
loc_0027BA18:
    if (c.eax != 0) goto loc_0027BAFF;  // 0027BA1A jnz 0x0027BAFF
    c.eax = R32(0x949984u);  // 0027BA20 mov eax, [0x00949984]
    if (c.eax == 0) goto loc_0027BAE2;  // 0027BA27 jz 0x0027BAE2
    c.eax = R32(0x9491A4u);  // 0027BA2D mov eax, [0x009491A4]
    if (c.eax != 0) {  // 0027BA34 jz 0x0027BA4B
        c.eax = R32(c.esp + 0x8u);  // 0027BA36 mov eax, [esp+0x08]
        Push(c, c.esi);  // 0027BA3A push esi
        Push(c, c.eax);  // 0027BA3B push eax
        Push(c, 0x838D04u);  // 0027BA3C push 0x838D04
        Push(c, 0x7u);  // 0027BA41 push 0x07
        CallAt(c, 0x002938F0, 0x0027BA48);  // 0027BA43 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 0027BA48 add esp, 0x10
    }
    c.edx = R32(0x833408u);  // 0027BA4B mov edx, [0x00833408]
    c.ecx = R32(0x833404u);  // 0027BA51 mov ecx, [0x00833404]
    c.eax = R32(0x83340Cu);  // 0027BA57 mov eax, [0x0083340C]
    W32(0x98BD24u, c.edx);  // 0027BA5C mov [0x0098BD24], edx
    SetLow8(c.edx, uint32_t(R8(0x833414u)));  // 0027BA62 mov dl, byte ptr [0x00833414]
    W32(0x98BD20u, c.ecx);  // 0027BA68 mov [0x0098BD20], ecx
    c.ecx = R32(0x833410u);  // 0027BA6E mov ecx, [0x00833410]
    W32(0x98BD28u, c.eax);  // 0027BA74 mov [0x0098BD28], eax
    c.eax = c.esi;  // 0027BA79 mov eax, esi
    W8(0x98BD30u, uint8_t((c.edx & 0xFF)));  // 0027BA7B mov byte ptr [0x0098BD30], dl
    W32(0x98BD2Cu, c.ecx);  // 0027BA81 mov [0x0098BD2C], ecx
    c.edx = c.eax;  // 0027BA87 mov edx, eax
    // 0027BA89 lea esp, [esp] (filler)
loc_0027BA90:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027BA90 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0027BA92 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0027BA90;  // 0027BA95 jnz 0x0027BA90
    Push(c, c.edi);  // 0027BA97 push edi
    c.edi = 0x98BD20u;  // 0027BA98 mov edi, 0x98BD20
    c.eax = c.eax - c.edx;  // 0027BA9D sub eax, edx
    c.edi = c.edi - 1u;  // 0027BA9F dec edi
loc_0027BAA0:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0027BAA0 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0027BAA3 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0027BAA0;  // 0027BAA6 jnz 0x0027BAA0
    c.ecx = c.eax;  // 0027BAA8 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0027BAAA shr ecx, 0x02
    c.esi = c.edx;  // 0027BAAD mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0027BAAF rep movsd
    c.ecx = c.eax;  // 0027BAB1 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0027BAB3 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0027BAB6 rep movsb
    c.edi = 0x98BD20u;  // 0027BAB8 mov edi, 0x98BD20
    c.edi = c.edi - 1u;  // 0027BABD dec edi
    // 0027BABE mov edi, edi (filler)
loc_0027BAC0:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0027BAC0 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0027BAC3 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0027BAC0;  // 0027BAC6 jnz 0x0027BAC0
    c.eax = R32(0x8333FCu);  // 0027BAC8 mov eax, [0x008333FC]
    SetLow16(c.ecx, uint32_t(R16(0x833400u)));  // 0027BACD mov cx, word ptr [0x00833400]
    W32(c.edi, c.eax);  // 0027BAD4 mov [edi], eax
    W16(c.edi + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0027BAD6 mov word ptr [edi+0x04], cx
    c.edi = Pop(c);  // 0027BADA pop edi
    c.eax = 0x98BD20u;  // 0027BADB mov eax, 0x98BD20
    c.esi = Pop(c);  // 0027BAE0 pop esi
    return Ret(c);  // 0027BAE1 ret
loc_0027BAE2:
    c.edx = 0x98BD20u;  // 0027BAE2 mov edx, 0x98BD20
    c.eax = c.esi;  // 0027BAE7 mov eax, esi
    c.edx = c.edx - c.esi;  // 0027BAE9 sub edx, esi
    goto loc_0027BAF0;  // 0027BAEB jmp 0x0027BAF0
loc_0027BAF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027BAF0 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 0027BAF2 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 0027BAF5 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0027BAF0;  // 0027BAF8 jnz 0x0027BAF0
    c.eax = 0x98BD20u;  // 0027BAFA mov eax, 0x98BD20
loc_0027BAFF:
    c.esi = Pop(c);  // 0027BAFF pop esi
    return Ret(c);  // 0027BB00 ret
}

// CG_DrawCheckpointReached (0027BD90)
// HUD notices: the timed message configstring (0x00975810, green, fading with its timer 0x0095f65c / 3) unless
// letterboxed, "Quad Speed" while 0x0095bd54 > 190, and "INGAME_CHECKPOINT_REACHED" (localized) while the checkpoint
// timer (+0x34c of 0x0095f4e0) runs; the timers count down by the frame time 0x008ddaa0.
void CG_DrawCheckpointReached(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 0027BD90 sub esp, 0x30
    Push(c, 0x0u);  // 0027BD93 push 0x00
    Push(c, 0x82E098u);  // 0027BD95 push 0x82E098
    Push(c, 0x835390u);  // 0027BD9A push 0x835390
    CallAt(c, 0x0029C2D0, 0x0027BDA4);  // 0027BD9F call 0x0029C2D0
    LoadSS(c, 0, R32(0x95F65Cu));  // 0027BDA4 movss xmm0, dword ptr [0x0095F65C]
    c.xmm[1] = X86Xmm{};  // 0027BDAC xorps xmm1, xmm1
    c.esp = c.esp + 0xCu;  // 0027BDAF add esp, 0x0C
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0027BE34;  // 0027BDB5 jbe 0x0027BE34
    c.ecx = R32(c.eax + 0x20u);  // 0027BDB7 mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_0027BE34;  // 0027BDBC jnz 0x0027BE34
    c.eax = R32(0x975810u);  // 0027BDBE mov eax, [0x00975810]
    ua = c.eax;
    LoadSS(c, 2, R32(0x83EB20u));  // 0027BDC5 movss xmm2, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[1].u[0]);  // 0027BDCD movss [esp], xmm1
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027BDD2 movss [esp+0x08], xmm1
    c.xmm[1] = c.xmm[0];  // 0027BDD8 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EC9Cu);  // 0027BDDB divss xmm1, [0x0083EC9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);  // 0027BDE3 subss xmm0, [0x008DDAA0]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 0027BDEB movss [esp+0x04], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027BDF1 movss [esp+0x0C], xmm1
    W32(0x95F65Cu, c.xmm[0].u[0]);  // 0027BDF7 movss [0x0095F65C], xmm0
    if (ua != 0) {  // 0027BDFF jz 0x0027BE06
        c.eax = c.eax + 0x6u;  // 0027BE01 add eax, 0x06
        goto loc_0027BE08;  // 0027BE04 jmp 0x0027BE08
    }
    c.eax = 0u;  // 0027BE06 xor eax, eax
loc_0027BE08:
    Push(c, 0x3u);  // 0027BE08 push 0x03
    Push(c, 0x0u);  // 0027BE0A push 0x00
    Push(c, 0x41800000u);  // 0027BE0C push 0x41800000
    Push(c, c.eax);  // 0027BE11 push eax
    c.eax = c.esp + 0x10u;  // 0027BE12 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0027BE16 push eax
    Push(c, 0x3EAAAAABu);  // 0027BE17 push 0x3EAAAAAB
    Push(c, 0x4u);  // 0027BE1C push 0x04
    Push(c, 0x439D0000u);  // 0027BE1E push 0x439D0000
    Push(c, 0x41F00000u);  // 0027BE23 push 0x41F00000
    CallAt(c, R32(0x928578u), 0x0027BE2E);  // 0027BE28 call [0x00928578]
    c.xmm[1] = X86Xmm{};  // 0027BE2E xorps xmm1, xmm1
    c.esp = c.esp + 0x24u;  // 0027BE31 add esp, 0x24
loc_0027BE34:
    if (int32_t(R32(0x95BD54u)) > int32_t(0xBEu)) {  // 0027BE3E jle 0x0027BE90
        LoadSS(c, 0, R32(0x83EB20u));  // 0027BE40 movss xmm0, dword ptr [0x0083EB20]
        Push(c, 0x3u);  // 0027BE48 push 0x03
        Push(c, 0x0u);  // 0027BE4A push 0x00
        Push(c, 0x41800000u);  // 0027BE4C push 0x41800000
        Push(c, 0x839AB8u);  // 0027BE51 push 0x839AB8
        c.ecx = c.esp + 0x20u;  // 0027BE56 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0027BE5A push ecx
        Push(c, 0x3EAAAAABu);  // 0027BE5B push 0x3EAAAAAB
        Push(c, 0x4u);  // 0027BE60 push 0x04
        Push(c, 0x42800000u);  // 0027BE62 push 0x42800000
        Push(c, 0x43FA0000u);  // 0027BE67 push 0x43FA0000
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0027BE6C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0027BE72 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0027BE78 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0027BE7E movss [esp+0x40], xmm0
        CallAt(c, R32(0x928578u), 0x0027BE8A);  // 0027BE84 call [0x00928578]
        c.xmm[1] = X86Xmm{};  // 0027BE8A xorps xmm1, xmm1
        c.esp = c.esp + 0x24u;  // 0027BE8D add esp, 0x24
    }
    c.eax = R32(0x95F4E0u);  // 0027BE90 mov eax, [0x0095F4E0]
    LoadSS(c, 0, R32(c.eax + 0x34Cu));  // 0027BE95 movss xmm0, dword ptr [eax+0x34C]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0027BF45;  // 0027BEA0 jbe 0x0027BF45
    LoadSS(c, 0, R32(0x83EB20u));  // 0027BEA6 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027BEAE movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027BEB4 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x34Cu));  // 0027BEBA movss xmm0, dword ptr [eax+0x34C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ECE8u);  // 0027BEC2 divss xmm0, [0x0083ECE8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027BECA movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x34Cu));  // 0027BED0 movss xmm0, dword ptr [eax+0x34C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);  // 0027BED8 subss xmm0, [0x008DDAA0]
    Push(c, c.esi);  // 0027BEE0 push esi
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);  // 0027BEE1 movss [eax+0x34C], xmm0
    c.esi = 0x839A9Cu;  // 0027BEE9 mov esi, 0x839A9C
    Push(c, c.edi);  // 0027BEEE push edi
    c.edi = R32(0x95F5D8u);  // 0027BEEF mov edi, [0x0095F5D8]
    c.eax = c.esi;  // 0027BEF5 mov eax, esi
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0027BEF7 movss [esp+0x30], xmm1
    CallAt(c, 0x00024440, 0x0027BF02);  // 0027BEFD call 0x00024440
    Push(c, c.eax);  // 0027BF02 push eax
    c.eax = c.edi;  // 0027BF03 mov eax, edi
    CallAt(c, 0x002984F0, 0x0027BF0A);  // 0027BF05 call 0x002984F0
    if (c.eax == 0) goto loc_0027BF1A;  // 0027BF0C jz 0x0027BF1A
    c.esi = R32(c.eax + 0x8u);  // 0027BF0E mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0027BF1A;  // 0027BF13 jnz 0x0027BF1A
    c.esi = 0x8379B4u;  // 0027BF15 mov esi, 0x8379B4
loc_0027BF1A:
    Push(c, 0x3u);  // 0027BF1A push 0x03
    Push(c, 0x0u);  // 0027BF1C push 0x00
    Push(c, 0x41800000u);  // 0027BF1E push 0x41800000
    Push(c, c.esi);  // 0027BF23 push esi
    c.edx = c.esp + 0x38u;  // 0027BF24 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0027BF28 push edx
    Push(c, 0x3EAAAAABu);  // 0027BF29 push 0x3EAAAAAB
    Push(c, 0x4u);  // 0027BF2E push 0x04
    Push(c, 0x42800000u);  // 0027BF30 push 0x42800000
    Push(c, 0x42480000u);  // 0027BF35 push 0x42480000
    CallAt(c, R32(0x928578u), 0x0027BF40);  // 0027BF3A call [0x00928578]
    c.esp = c.esp + 0x24u;  // 0027BF40 add esp, 0x24
    c.edi = Pop(c);  // 0027BF43 pop edi
    c.esi = Pop(c);  // 0027BF44 pop esi
loc_0027BF45:
    c.esp = c.esp + 0x30u;  // 0027BF45 add esp, 0x30
    return Ret(c);  // 0027BF48 ret
}

// CG_SelectWeaponSlot (0027C0F0): when allowed (0x971AA8, no blocking flags, the switch delay past), the time set in
// a cvar and the weapon of slot esi (1..6) selected when the player has it (CG_HasWeapon, CG_SelectWeapon) (in: EAX)
void CG_SelectWeaponSlot(X86Context& c) {
    Push(c, c.esi);  // 0027C0F0 push esi
    c.esi = c.eax;  // 0027C0F1 mov esi, eax
    c.eax = R32(0x971AA8u);  // 0027C0F3 mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0027C16C;  // 0027C0FA jz 0x0027C16C
    c.eax = R32(0x97257Cu);  // 0027C0FC mov eax, [0x0097257C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_0027C16C;  // 0027C104 jnz 0x0027C16C
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_0027C16C;  // 0027C110 jnz 0x0027C16C
    c.eax = R32(0x97253Cu);  // 0027C112 mov eax, [0x0097253C]
    c.edx = R32(0x94C23Cu);  // 0027C117 mov edx, [0x0094C23C]
    c.ecx = c.eax;  // 0027C11D mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 0027C11F sub ecx, edx
    if (int32_t(c.ecx) < int32_t(R32(0x94ABB4u))) goto loc_0027C16C;  // 0027C127 jl 0x0027C16C
    Push(c, c.eax);  // 0027C129 push eax
    Push(c, 0x82DED4u);  // 0027C12A push 0x82DED4
    CallAt(c, 0x002A93D0, 0x0027C134);  // 0027C12F call 0x002A93D0
    Push(c, 0x94C230u);  // 0027C134 push 0x94C230
    CallAt(c, 0x0029FE40, 0x0027C13E);  // 0027C139 call 0x0029FE40
    c.esp = c.esp + 0xCu;  // 0027C13E add esp, 0x0C
    if (int32_t(c.esi) <= 0) goto loc_0027C16C;  // 0027C143 jle 0x0027C16C
    if (int32_t(c.esi) >= int32_t(0x7u)) goto loc_0027C16C;  // 0027C148 jnl 0x0027C16C
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x972948u)))));  // 0027C14A movsx esi, byte ptr [esi+0x972948]
    if (c.esi == 0) goto loc_0027C16C;  // 0027C153 jz 0x0027C16C
    c.edx = c.esi;  // 0027C155 mov edx, esi
    CallAt(c, 0x00276900, 0x0027C15C);  // 0027C157 call 0x00276900
    if (c.eax == 0) goto loc_0027C16C;  // 0027C15E jz 0x0027C16C
    CallAt(c, 0x002CDE20, 0x0027C165);  // 0027C160 call 0x002CDE20
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0027C167 setnz al
    c.esi = Pop(c);  // 0027C16A pop esi
    return Ret(c);  // 0027C16B ret
loc_0027C16C:
    SetLow8(c.eax, 0u);  // 0027C16C xor al, al
    c.esi = Pop(c);  // 0027C16E pop esi
    return Ret(c);  // 0027C16F ret
}

// CG_CalcVrect (0027C3F0)
// Q3's CG_CalcVrect: cg_viewsize kept in 30..100 (the cvar set back and its copy updated), the refdef that percentage
// of the screen (0x0097589c x 0x009758a0), centred; its height times 0.85 ([0x0083f008]) while letterboxed
// (0x0094ad64); even sizes.
void CG_CalcVrect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0027C3F0 push ebx
    Push(c, c.esi);  // 0027C3F1 push esi
    c.esi = R32(0x94C1ACu);  // 0027C3F2 mov esi, [0x0094C1AC]
    ua = c.esi; ub = 0x1Eu;
    Push(c, c.edi);  // 0027C3FB push edi
    if (int32_t(ua) < int32_t(ub)) {  // 0027C3FC jnl 0x0027C42F
        c.eax = R32(0x94C1A0u);  // 0027C3FE mov eax, [0x0094C1A0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 0027C403 imul eax, eax, 0x2C
        c.ecx = R32(c.eax + 0x940A10u);  // 0027C406 mov ecx, [eax+0x940A10]
        Push(c, 0x1u);  // 0027C40C push 0x01
        Push(c, 0x838A60u);  // 0027C40E push 0x838A60
        Push(c, c.ecx);  // 0027C413 push ecx
        CallAt(c, 0x0029C030, 0x0027C419);  // 0027C414 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0027C419 add esp, 0x0C
        c.ebx = 0x94C1A0u;  // 0027C41C mov ebx, 0x94C1A0
        CallAt(c, 0x00296EC0, 0x0027C426);  // 0027C421 call 0x00296EC0
        c.esi = 0x1Eu;  // 0027C426 mov esi, 0x1E
        c.eax = c.esi;  // 0027C42B mov eax, esi
        goto loc_0027C468;  // 0027C42D jmp 0x0027C468
    }
    if (int32_t(c.esi) > int32_t(0x64u)) {  // 0027C432 jle 0x0027C466
        c.edx = R32(0x94C1A0u);  // 0027C434 mov edx, [0x0094C1A0]
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 0027C43A imul edx, edx, 0x2C
        c.eax = R32(c.edx + 0x940A10u);  // 0027C43D mov eax, [edx+0x940A10]
        Push(c, 0x1u);  // 0027C443 push 0x01
        Push(c, 0x834298u);  // 0027C445 push 0x834298
        Push(c, c.eax);  // 0027C44A push eax
        CallAt(c, 0x0029C030, 0x0027C450);  // 0027C44B call 0x0029C030
        c.esp = c.esp + 0xCu;  // 0027C450 add esp, 0x0C
        c.ebx = 0x94C1A0u;  // 0027C453 mov ebx, 0x94C1A0
        CallAt(c, 0x00296EC0, 0x0027C45D);  // 0027C458 call 0x00296EC0
        c.esi = 0x64u;  // 0027C45D mov esi, 0x64
        c.eax = c.esi;  // 0027C462 mov eax, esi
        goto loc_0027C468;  // 0027C464 jmp 0x0027C468
    }
    c.eax = c.esi;  // 0027C466 mov eax, esi
loc_0027C468:
    c.ecx = R32(0x94AD64u);  // 0027C468 mov ecx, [0x0094AD64]
    ua = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0027C470 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F008u));  // 0027C474 mulss xmm0, [0x0083F008]
    if (ua != 0) {  // 0027C47C jz 0x0027C482
        c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027C47E cvttss2si esi, xmm0
    }
    c.edi = R32(0x97589Cu);  // 0027C482 mov edi, [0x0097589C]
    c.ebx = R32(0x9758A0u);  // 0027C488 mov ebx, [0x009758A0]
    c.ecx = c.edi;  // 0027C48E mov ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 0027C490 imul ecx, eax
    c.eax = 0x51EB851Fu;  // 0027C493 mov eax, 0x51EB851F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027C498 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0027C49A sar edx, 0x05
    c.ecx = c.edx;  // 0027C49D mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 0027C49F shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 0027C4A2 add ecx, edx
    c.edx = c.ebx;  // 0027C4A4 mov edx, ebx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.esi));  // 0027C4A6 imul edx, esi
    c.eax = 0x51EB851Fu;  // 0027C4A9 mov eax, 0x51EB851F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027C4AE imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0027C4B0 sar edx, 0x05
    c.eax = c.edx;  // 0027C4B3 mov eax, edx
    c.eax = c.eax >> 31u;  // 0027C4B5 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0027C4B8 add eax, edx
    c.esi = c.eax;  // 0027C4BA mov esi, eax
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0027C4BC and ecx, 0xFFFFFFFE
    c.eax = c.edi;  // 0027C4BF mov eax, edi
    c.eax = c.eax - c.ecx;  // 0027C4C1 sub eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027C4C3 cdq
    c.eax = c.eax - c.edx;  // 0027C4C4 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0027C4C6 sar eax, 0x01
    W32(0x972B90u, c.eax);  // 0027C4C8 mov [0x00972B90], eax
    c.esi = c.esi & 0xFFFFFFFEu;  // 0027C4CD and esi, 0xFFFFFFFE
    c.eax = c.ebx;  // 0027C4D0 mov eax, ebx
    c.eax = c.eax - c.esi;  // 0027C4D2 sub eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0027C4D4 cdq
    c.edi = Pop(c);  // 0027C4D5 pop edi
    c.eax = c.eax - c.edx;  // 0027C4D6 sub eax, edx
    W32(0x972B9Cu, c.esi);  // 0027C4D8 mov [0x00972B9C], esi
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0027C4DE sar eax, 0x01
    c.esi = Pop(c);  // 0027C4E0 pop esi
    W32(0x972B98u, c.ecx);  // 0027C4E1 mov [0x00972B98], ecx
    W32(0x972B94u, c.eax);  // 0027C4E7 mov [0x00972B94], eax
    c.ebx = Pop(c);  // 0027C4EC pop ebx
    return Ret(c);  // 0027C4ED ret
}

// CG_ResetShellShock (0027C890): the shell shock sound stopped, the blur reset, the scene callback cleared and
// 0x961770 zeroed
void CG_ResetShellShock(X86Context& c) {
    CallAt(c, 0x0027B860, 0x0027C895);  // 0027C890 call 0x0027B860
    LoadSS(c, 0, R32(0x83EB20u));  // 0027C895 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0027C89D push 0x00
    W32(0x973A58u, c.xmm[0].u[0]);  // 0027C89F movss [0x00973A58], xmm0
    c.xmm[0] = X86Xmm{};  // 0027C8A7 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0027C8AA push 0x00
    Push(c, 0x2u);  // 0027C8AC push 0x02
    W32(0x961778u, c.xmm[0].u[0]);  // 0027C8AE movss [0x00961778], xmm0
    W32(0x96177Cu, c.xmm[0].u[0]);  // 0027C8B6 movss [0x0096177C], xmm0
    CallAt(c, 0x0005E5C0, 0x0027C8C3);  // 0027C8BE call 0x0005E5C0
    c.xmm[0] = X86Xmm{};  // 0027C8C3 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0027C8C6 add esp, 0x0C
    W32(0x973A5Cu, c.xmm[0].u[0]);  // 0027C8C9 movss [0x00973A5C], xmm0
    W32(0x973A60u, c.xmm[0].u[0]);  // 0027C8D1 movss [0x00973A60], xmm0
    W32(0x961770u, 0x0u);  // 0027C8D9 mov dword ptr [0x00961770], 0x00
    return Ret(c);  // 0027C8E3 ret
}

// CG_ShellShock_SaveParams (0027C990): the shell shock cvars written to scripts/<name>.shock (cdecl name)
void CG_ShellShock_SaveParams(X86Context& c) {
    c.eax = 0x10004u;  // 0027C990 mov eax, 0x10004
    CallAt(c, 0x001F0FB0, 0x0027C99A);  // 0027C995 call 0x001F0FB0
    Push(c, 0x10000u);  // 0027C99A push 0x10000
    c.eax = c.esp + 0x8u;  // 0027C99F lea eax, [esp+0x08]
    Push(c, c.eax);  // 0027C9A3 push eax
    Push(c, 0x1Cu);  // 0027C9A4 push 0x1C
    Push(c, 0x8DA5F0u);  // 0027C9A6 push 0x8DA5F0
    CallAt(c, 0x0029C4F0, 0x0027C9B0);  // 0027C9AB call 0x0029C4F0
    c.esp = c.esp + 0x10u;  // 0027C9B0 add esp, 0x10
    if (c.eax != 0) {  // 0027C9B5 jz 0x0027C9DD
        c.ecx = R32(c.esp + 0x10008u);  // 0027C9B7 mov ecx, [esp+0x10008]
        Push(c, c.ecx);  // 0027C9BE push ecx
        Push(c, 0x838B30u);  // 0027C9BF push 0x838B30
        CallAt(c, 0x002A93D0, 0x0027C9C9);  // 0027C9C4 call 0x002A93D0
        Push(c, 0x1u);  // 0027C9C9 push 0x01
        c.edx = c.esp + 0xCu;  // 0027C9CB lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0027C9CF push edx
        Push(c, c.eax);  // 0027C9D0 push eax
        CallAt(c, 0x002A1B30, 0x0027C9D6);  // 0027C9D1 call 0x002A1B30
        c.esp = c.esp + 0x14u;  // 0027C9D6 add esp, 0x14
        if (int32_t(c.eax) >= 0) goto loc_0027C9E6;  // 0027C9DB jnl 0x0027C9E6
    }
    c.eax = 0u;  // 0027C9DD xor eax, eax
    c.esp = c.esp + 0x10004u;  // 0027C9DF add esp, 0x10004
    return Ret(c);  // 0027C9E5 ret
loc_0027C9E6:
    c.eax = c.esp + 0x4u;  // 0027C9E6 lea eax, [esp+0x04]
    c.edx = c.eax + 0x1u;  // 0027C9EA lea edx, [eax+0x01]
    // 0027C9ED lea ecx, [ecx] (filler)
loc_0027C9F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027C9F0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0027C9F2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0027C9F0;  // 0027C9F5 jnz 0x0027C9F0
    Push(c, c.esi);  // 0027C9F7 push esi
    c.esi = R32(c.esp + 0x4u);  // 0027C9F8 mov esi, [esp+0x04]
    c.eax = c.eax - c.edx;  // 0027C9FC sub eax, edx
    Push(c, c.esi);  // 0027C9FE push esi
    Push(c, c.eax);  // 0027C9FF push eax
    c.eax = c.esp + 0x10u;  // 0027CA00 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0027CA04 push eax
    CallAt(c, 0x00297A60, 0x0027CA0A);  // 0027CA05 call 0x00297A60
    Push(c, c.esi);  // 0027CA0A push esi
    CallAt(c, 0x00297D70, 0x0027CA10);  // 0027CA0B call 0x00297D70
    c.esp = c.esp + 0x10u;  // 0027CA10 add esp, 0x10
    c.eax = 0x1u;  // 0027CA13 mov eax, 0x01
    c.esi = Pop(c);  // 0027CA18 pop esi
    c.esp = c.esp + 0x10004u;  // 0027CA19 add esp, 0x10004
    return Ret(c);  // 0027CA1F ret
}

// CG_ClearState (0027CAD0)
// the client game's state cleared for a new level (flag in eax: a full restart, with 0x95f5a0's 2 cleared and
// 0x2cdf00 run): cg (0x971a80, 0x2010 bytes) zeroed, the local entities and the config strings 0x10..0x1f set up,
// config strings 9 and 11 parsed, a handle (0x9600f4) checked, the cvar 0x948388 set to "" and updated, and the
// pending entity numbers (0x972aec, 0x972af4) reset
void CG_ClearState(X86Context& c) {
    Push(c, c.ecx);  // 0027CAD0 push ecx
    Push(c, c.ebx);  // 0027CAD1 push ebx
    Push(c, c.esi);  // 0027CAD2 push esi
    Push(c, c.edi);  // 0027CAD3 push edi
    c.esi = c.eax;  // 0027CAD4 mov esi, eax
    CallAt(c, 0x002774A0, 0x0027CADB);  // 0027CAD6 call 0x002774A0
    if (c.esi != 0) {  // 0027CADD jz 0x0027CAF7
        if (R32(0x95F5A0u) == 0x2u) {  // 0027CAE6 jnz 0x0027CAF2
            W32(0x95F5A0u, 0x0u);  // 0027CAE8 mov dword ptr [0x0095F5A0], 0x00
        }
        CallAt(c, 0x002CDF00, 0x0027CAF7);  // 0027CAF2 call 0x002CDF00
    }
    c.eax = 0u;  // 0027CAF7 xor eax, eax
    c.ecx = 0x804u;  // 0027CAF9 mov ecx, 0x804
    c.edi = 0x971A80u;  // 0027CAFE mov edi, 0x971A80
    x86_rep_stos(c, kernel::g_base, 4);  // 0027CB03 rep stosd
    W32(0x971AA4u, c.esi);  // 0027CB05 mov [0x00971AA4], esi
    W32(0x973A68u, c.eax);  // 0027CB0B mov [0x00973A68], eax
    W32(0x973A6Cu, c.eax);  // 0027CB10 mov [0x00973A6C], eax
    CallAt(c, 0x00275A30, 0x0027CB1A);  // 0027CB15 call 0x00275A30
    c.esi = 0x10u;  // 0027CB1A mov esi, 0x10
loc_0027CB20:
    c.eax = c.esi;  // 0027CB20 mov eax, esi
    CallAt(c, 0x0027ADE0, 0x0027CB27);  // 0027CB22 call 0x0027ADE0
    c.esi = c.esi + 1u;  // 0027CB27 inc esi
    if (int32_t(c.esi) < int32_t(0x20u)) goto loc_0027CB20;  // 0027CB2B jl 0x0027CB20
    c.eax = R32(0x9606DCu);  // 0027CB2D mov eax, [0x009606DC]
    if (c.eax != 0) {  // 0027CB34 jz 0x0027CB3B
        c.eax = c.eax + 0x6u;  // 0027CB36 add eax, 0x06
        goto loc_0027CB3D;  // 0027CB39 jmp 0x0027CB3D
    }
    c.eax = 0u;  // 0027CB3B xor eax, eax
loc_0027CB3D:
    Push(c, c.eax);  // 0027CB3D push eax
    CallAt(c, 0x001EF056, 0x0027CB43);  // 0027CB3E call 0x001EF056
    FstpF(c, c.esp + 0x10u);  // 0027CB43 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 0027CB47 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0027CB4B push eax
    CallAt(c, R32(0x928520u), 0x0027CB52);  // 0027CB4C call [0x00928520]
    c.eax = R32(0x9606E4u);  // 0027CB52 mov eax, [0x009606E4]
    c.esp = c.esp + 0x8u;  // 0027CB57 add esp, 0x08
    if (c.eax != 0) {  // 0027CB5C jz 0x0027CB63
        c.eax = c.eax + 0x6u;  // 0027CB5E add eax, 0x06
        goto loc_0027CB65;  // 0027CB61 jmp 0x0027CB65
    }
    c.eax = 0u;  // 0027CB63 xor eax, eax
loc_0027CB65:
    Push(c, c.eax);  // 0027CB65 push eax
    CallAt(c, 0x001EF056, 0x0027CB6B);  // 0027CB66 call 0x001EF056
    FstpF(c, 0x9730A4u);  // 0027CB6B fstp [0x009730A4]
    c.ecx = R32(0x9600F4u);  // 0027CB71 mov ecx, [0x009600F4]
    c.eax = c.ecx;  // 0027CB77 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027CB79 and eax, 0xFFF
    c.esp = c.esp + 0x4u;  // 0027CB7E add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0027CBA1;  // 0027CB86 jnl 0x0027CBA1
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027CB88 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027CB8F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027CBA1;  // 0027CB94 jnz 0x0027CBA1
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 0027CB96 mov ecx, [eax*8+0x962860]
    if (c.ecx != 0) goto loc_0027CBB8;  // 0027CB9F jnz 0x0027CBB8
loc_0027CBA1:
    c.ebx = R32(0x95F4C4u);  // 0027CBA1 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0027CBAC);  // 0027CBA7 call 0x002C8D60
    c.ecx = R32(0x95F4C4u);  // 0027CBAC mov ecx, [0x0095F4C4]
    Push(c, c.ecx);  // 0027CBB2 push ecx
    CallAt(c, 0x002C8C20, 0x0027CBB8);  // 0027CBB3 call 0x002C8C20
loc_0027CBB8:
    c.eax = R32(0x9606C4u);  // 0027CBB8 mov eax, [0x009606C4]
    if (c.eax != 0) {  // 0027CBBF jz 0x0027CBC6
        c.esi = c.eax + 0x6u;  // 0027CBC1 lea esi, [eax+0x06]
        goto loc_0027CBC8;  // 0027CBC4 jmp 0x0027CBC8
    }
    c.esi = 0u;  // 0027CBC6 xor esi, esi
loc_0027CBC8:
    c.edi = 0x838D2Cu;  // 0027CBC8 mov edi, 0x838D2C
    c.ecx = c.esi;  // 0027CBCD mov ecx, esi
    CallAt(c, 0x002B8F50, 0x0027CBD4);  // 0027CBCF call 0x002B8F50
    c.edi = 0x838D28u;  // 0027CBD4 mov edi, 0x838D28
    c.ecx = c.esi;  // 0027CBD9 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x0027CBE0);  // 0027CBDB call 0x002B8F50
    Push(c, c.eax);  // 0027CBE0 push eax
    CallAt(c, 0x001EEB81, 0x0027CBE6);  // 0027CBE1 call 0x001EEB81
    c.edx = R32(0x948388u);  // 0027CBE6 mov edx, [0x00948388]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 0027CBEC imul edx, edx, 0x2C
    c.eax = R32(c.edx + 0x940A10u);  // 0027CBEF mov eax, [edx+0x940A10]
    Push(c, 0x1u);  // 0027CBF5 push 0x01
    Push(c, 0x82E098u);  // 0027CBF7 push 0x82E098
    Push(c, c.eax);  // 0027CBFC push eax
    CallAt(c, 0x0029C030, 0x0027CC02);  // 0027CBFD call 0x0029C030
    c.esp = c.esp + 0x10u;  // 0027CC02 add esp, 0x10
    c.ebx = 0x948388u;  // 0027CC05 mov ebx, 0x948388
    CallAt(c, 0x00296EC0, 0x0027CC0F);  // 0027CC0A call 0x00296EC0
    c.edi = Pop(c);  // 0027CC0F pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0027CC10 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0027CC13 pop esi
    W32(0x972AF4u, c.eax);  // 0027CC14 mov [0x00972AF4], eax
    W32(0x972AECu, c.eax);  // 0027CC19 mov [0x00972AEC], eax
    W32(0x972C40u, 0x1u);  // 0027CC1E mov dword ptr [0x00972C40], 0x01
    c.ebx = Pop(c);  // 0027CC28 pop ebx
    c.ecx = Pop(c);  // 0027CC29 pop ecx
    return Ret(c);  // 0027CC2A ret
}

// CG_GetHudElemText (0027CC80)
// a HUD element's text: "" for index 0, else its config string (0x293 on, the text past its 6-byte header; address 0
// when out of range or unset) translated (0x27b9f0, eax the text, with the context 0x838cfc)
void CG_GetHudElemText(X86Context& c) {
    if (c.eax == 0) {  // 0027CC82 jnz 0x0027CC8A
        c.eax = 0x82DFEBu;  // 0027CC84 mov eax, 0x82DFEB
        return Ret(c);  // 0027CC89 ret
    }
    c.eax = c.eax + 0x293u;  // 0027CC8A add eax, 0x293
    if (int32_t(c.eax) < 0) goto loc_0027CCB4;  // 0027CC8F js 0x0027CCB4
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_0027CCB4;  // 0027CC96 jnl 0x0027CCB4
    c.eax = R32(c.eax * 4 + 0x9606B8u);  // 0027CC98 mov eax, [eax*4+0x9606B8]
    if (c.eax == 0) goto loc_0027CCB4;  // 0027CCA1 jz 0x0027CCB4
    c.eax = c.eax + 0x6u;  // 0027CCA3 add eax, 0x06
    Push(c, 0x838CFCu);  // 0027CCA6 push 0x838CFC
    CallAt(c, 0x0027B9F0, 0x0027CCB0);  // 0027CCAB call 0x0027B9F0
    c.esp = c.esp + 0x4u;  // 0027CCB0 add esp, 0x04
    return Ret(c);  // 0027CCB3 ret
loc_0027CCB4:
    c.eax = 0u;  // 0027CCB4 xor eax, eax
    Push(c, 0x838CFCu);  // 0027CCB6 push 0x838CFC
    CallAt(c, 0x0027B9F0, 0x0027CCC0);  // 0027CCBB call 0x0027B9F0
    c.esp = c.esp + 0x4u;  // 0027CCC0 add esp, 0x04
    return Ret(c);  // 0027CCC3 ret
}

// Rumble_IsActive (00298C50)
// whether the rumble with that id plays on either motor: the two lists of the rumble system (rumble +8 + 16 * motor,
// the end sentinel 4 past the head; each node +0 next, +8 id). eax with the answer in its low byte, ecx and edx as
// the game's code leaves them
void Rumble_IsActive(X86Context& c) {
    Push(c, c.ebx);  // 00298C50 push ebx
    Push(c, c.esi);  // 00298C51 push esi
    Push(c, c.edi);  // 00298C52 push edi
    c.edi = R32(c.esp + 0x10u);  // 00298C53 mov edi, [esp+0x10]
    c.esi = 0u;  // 00298C57 xor esi, esi
    c.edx = c.edx + 0x8u;  // 00298C59 add edx, 0x08
    // 00298C5C lea esp, [esp] (filler)
loc_00298C60:
    c.ecx = R32(c.edx);  // 00298C60 mov ecx, [edx]
    if (c.ecx != 0) {  // 00298C64 jz 0x00298C6A
        c.eax = R32(c.ecx);  // 00298C66 mov eax, [ecx]
        goto loc_00298C6C;  // 00298C68 jmp 0x00298C6C
    }
    c.eax = 0u;  // 00298C6A xor eax, eax
loc_00298C6C:
    c.ebx = c.edx + 0x4u;  // 00298C6C lea ebx, [edx+0x04]
    if (c.ecx == c.ebx) goto loc_00298C84;  // 00298C71 jz 0x00298C84
    if (c.eax == 0) goto loc_00298C84;  // 00298C75 jz 0x00298C84
loc_00298C77:
    if (R32(c.ecx + 0x8u) == c.edi) goto loc_00298C95;  // 00298C7A jz 0x00298C95
    c.ecx = c.eax;  // 00298C7C mov ecx, eax
    c.eax = R32(c.eax);  // 00298C7E mov eax, [eax]
    if (c.eax != 0) goto loc_00298C77;  // 00298C82 jnz 0x00298C77
loc_00298C84:
    c.esi = c.esi + 1u;  // 00298C84 inc esi
    c.edx = c.edx + 0x10u;  // 00298C85 add edx, 0x10
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_00298C60;  // 00298C8B jl 0x00298C60
    c.edi = Pop(c);  // 00298C8D pop edi
    c.esi = Pop(c);  // 00298C8E pop esi
    SetLow8(c.eax, 0u);  // 00298C8F xor al, al
    c.ebx = Pop(c);  // 00298C91 pop ebx
    return Ret(c, 0x4);  // 00298C92 ret 0x04
loc_00298C95:
    c.edi = Pop(c);  // 00298C95 pop edi
    c.esi = Pop(c);  // 00298C96 pop esi
    SetLow8(c.eax, 0x1u);  // 00298C97 mov al, 0x01
    c.ebx = Pop(c);  // 00298C99 pop ebx
    return Ret(c, 0x4);  // 00298C9A ret 0x04
}

// Rumble_Stop (00298CA0)
// Rumble_Stop: in each of the rumble's two lists (+8 and +0x18: the first node, the list's own end node at +4, the
// count before), the first node of that id (+8) unlinked and counted out, its alias (+0x28) released (0x11D640) and
// the node freed to the pool 0x95F5C8 (0x44910); a node whose next is 0 is the end and is not looked at
void Rumble_Stop(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00298CA0 push ecx
    Push(c, c.ebp);  // 00298CA1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00298CA2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00298CA6 push esi
    Push(c, c.edi);  // 00298CA7 push edi
    c.edi = c.eax;  // 00298CA8 mov edi, eax
    c.edi = c.edi + 0x8u;  // 00298CAA add edi, 0x08
    W32(c.esp + 0xCu, 0x2u);  // 00298CAD mov dword ptr [esp+0x0C], 0x02
loc_00298CB5:
    c.esi = R32(c.edi);  // 00298CB5 mov esi, [edi]
    if (c.esi != 0) {  // 00298CB9 jz 0x00298CBF
        c.eax = R32(c.esi);  // 00298CBB mov eax, [esi]
        goto loc_00298CC1;  // 00298CBD jmp 0x00298CC1
    }
    c.eax = 0u;  // 00298CBF xor eax, eax
loc_00298CC1:
    c.ecx = c.edi + 0x4u;  // 00298CC1 lea ecx, [edi+0x04]
    if (c.esi == c.ecx) goto loc_00298D16;  // 00298CC6 jz 0x00298D16
    if (c.eax == 0) goto loc_00298D16;  // 00298CCA jz 0x00298D16
    // 00298CCC lea esp, [esp] (filler)
loc_00298CD0:
    if (R32(c.esi + 0x8u) != c.ebp) {  // 00298CD3 jz 0x00298CE3
        if (c.eax == 0) goto loc_00298D16;  // 00298CD7 jz 0x00298D16
        c.esi = c.eax;  // 00298CD9 mov esi, eax
        c.eax = R32(c.eax);  // 00298CDB mov eax, [eax]
        if (c.eax != 0) goto loc_00298CD0;  // 00298CDF jnz 0x00298CD0
        goto loc_00298D16;  // 00298CE1 jmp 0x00298D16
    }
    c.edx = R32(c.esi);  // 00298CE3 mov edx, [esi]
    c.eax = R32(c.esi + 0x4u);  // 00298CE5 mov eax, [esi+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00298CE8 mov [edx+0x04], eax
    c.ecx = R32(c.esi + 0x4u);  // 00298CEB mov ecx, [esi+0x04]
    c.edx = R32(c.esi);  // 00298CEE mov edx, [esi]
    W32(c.ecx, c.edx);  // 00298CF0 mov [ecx], edx
    W32(c.esi, 0x0u);  // 00298CF2 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 00298CF8 mov dword ptr [esi+0x04], 0x00
    W32(c.edi - 0x4u, R32(c.edi - 0x4u) - 1u);  // 00298CFF dec [edi-0x04]
    c.ecx = c.esi + 0x28u;  // 00298D02 lea ecx, [esi+0x28]
    CallAt(c, 0x0011D640, 0x00298D0A);  // 00298D05 call 0x0011D640
    c.ecx = R32(0x95F5C8u);  // 00298D0A mov ecx, [0x0095F5C8]
    Push(c, c.esi);  // 00298D10 push esi
    CallAt(c, 0x00044910, 0x00298D16);  // 00298D11 call 0x00044910
loc_00298D16:
    c.eax = R32(c.esp + 0xCu);  // 00298D16 mov eax, [esp+0x0C]
    c.edi = c.edi + 0x10u;  // 00298D1A add edi, 0x10
    c.eax = c.eax - 1u;  // 00298D1D dec eax
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 00298D1E mov [esp+0x0C], eax
    if (ua != 0) goto loc_00298CB5;  // 00298D22 jnz 0x00298CB5
    c.edi = Pop(c);  // 00298D24 pop edi
    c.esi = Pop(c);  // 00298D25 pop esi
    c.ebp = Pop(c);  // 00298D26 pop ebp
    c.ecx = Pop(c);  // 00298D27 pop ecx
    return Ret(c, 0x4);  // 00298D28 ret 0x04
}

// CG_VMCallIfActive (002A8730): when the client game is active (0x964CD4 2) its VM called (VM_Call, 0x0C); else 0
void CG_VMCallIfActive(X86Context& c) {
    if (R32(0x964CD4u) != 0x2u) {  // 002A8737 jz 0x002A873C
        c.eax = 0u;  // 002A8739 xor eax, eax
        return Ret(c);  // 002A873B ret
    }
    c.edx = R32(0x95F50Cu);  // 002A873C mov edx, [0x0095F50C]
    Push(c, 0xCu);  // 002A8742 push 0x0C
    CallAt(c, 0x002A84E0, 0x002A8749);  // 002A8744 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002A8749 add esp, 0x04
    return Ret(c);  // 002A874C ret
}

// CG_ReturnZero_2A8770 (002A8770): returns 0
void CG_ReturnZero_2A8770(X86Context& c) {
    c.eax = 0u;  // 002A8770 xor eax, eax
    return Ret(c);  // 002A8772 ret
}

// CG_ReturnZero_2A8780 (002A8780): returns 0
void CG_ReturnZero_2A8780(X86Context& c) {
    c.eax = 0u;  // 002A8780 xor eax, eax
    return Ret(c);  // 002A8782 ret
}

// CG_ReturnOne_2A87E0 (002A87E0): returns 1
void CG_ReturnOne_2A87E0(X86Context& c) {
    c.eax = 0x1u;  // 002A87E0 mov eax, 0x01
    return Ret(c);  // 002A87E5 ret
}

// CG_ReturnOne_2A87F0 (002A87F0): returns 1
void CG_ReturnOne_2A87F0(X86Context& c) {
    c.eax = 0x1u;  // 002A87F0 mov eax, 0x01
    return Ret(c);  // 002A87F5 ret
}

// CG_GetWeaponSlotName (002ACB30): the name of weapon slot eax (0x8D23A8) (in: EAX)
void CG_GetWeaponSlotName(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D23A8u);  // 002ACB30 mov eax, [eax*4+0x8D23A8]
    return Ret(c);  // 002ACB37 ret
}

// Table_GetWord4D8 (002ACC00): entry ecx of the table at 0x95F4D8 (in: ECX)
void Table_GetWord4D8(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002ACC00 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.ecx * 4);  // 002ACC05 mov eax, [eax+ecx*4]
    return Ret(c);  // 002ACC08 ret
}

// CG_EmptyUnused_2AD870 (002AD870)
void CG_EmptyUnused_2AD870(X86Context& c) {
    return Ret(c);  // 002AD870 ret
}

// CG_EmptyUnused_2AD880 (002AD880)
void CG_EmptyUnused_2AD880(X86Context& c) {
    return Ret(c);  // 002AD880 ret
}

// CG_EmptyUnused_2AD890 (002AD890)
void CG_EmptyUnused_2AD890(X86Context& c) {
    return Ret(c);  // 002AD890 ret
}

// CG_VMConsoleCommand (002B8670): when the client game is active, the command tokenized (Cmd_TokenizeString) and its
// VM called (VM_Call 5) with the client's number
void CG_VMConsoleCommand(X86Context& c) {
    if (R32(0x964CD4u) == 0x2u) {  // 002B8677 jnz 0x002B86A8
        c.eax = R32(c.esp + 0x8u);  // 002B8679 mov eax, [esp+0x08]
        Push(c, 0x0u);  // 002B867D push 0x00
        CallAt(c, 0x002AA8B0, 0x002B8684);  // 002B867F call 0x002AA8B0
        c.eax = R32(c.esp + 0x8u);  // 002B8684 mov eax, [esp+0x08]
        c.ecx = R32(c.eax + 0x164u);  // 002B8688 mov ecx, [eax+0x164]
        c.edx = R32(0x95F50Cu);  // 002B868E mov edx, [0x0095F50C]
        c.esp = c.esp + 0x4u;  // 002B8694 add esp, 0x04
        W32(c.esp + 0x8u, c.ecx);  // 002B8697 mov [esp+0x08], ecx
        W32(c.esp + 0x4u, 0x5u);  // 002B869B mov dword ptr [esp+0x04], 0x05
        return Jump(c, 0x002A84E0);  // 002B86A3 jmp 0x002A84E0
    }
    return Ret(c);  // 002B86A8 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00276F40) { decomp::exact::CG_GetViewOrigin(ctx); }
DECOMP_FUNC(002770C0) { decomp::exact::CG_ResetBlur(ctx); }
DECOMP_FUNC(002774A0) { decomp::exact::CG_InitServerCommandHashes(ctx); }
DECOMP_FUNC(002775F0) { decomp::exact::CG_SetObjectiveMessage(ctx); }
DECOMP_FUNC(00277630) { decomp::exact::CG_Error(ctx); }
DECOMP_FUNC(00277690) { decomp::exact::CG_FreeLocalEntity_cg_small5(ctx); }
DECOMP_FUNC(00277700) { decomp::exact::CG_DrawHudElemAlignedText(ctx); }
DECOMP_FUNC(00277790) { decomp::exact::CG_HudLerpHeight(ctx); }
DECOMP_FUNC(002777F0) { decomp::exact::CG_HudLerpWidth(ctx); }
DECOMP_FUNC(00277960) { decomp::exact::CG_EmptyUnused_277960(ctx); }
DECOMP_FUNC(002779E0) { decomp::exact::CG_DrawPic(ctx); }
DECOMP_FUNC(00277BD0) { decomp::exact::CG_FillRect(ctx); }
DECOMP_FUNC(00277C50) { decomp::exact::CG_DrawShellShockBlur(ctx); }
DECOMP_FUNC(00277CA0) { decomp::exact::CG_DrawFrontBufferBlend(ctx); }
DECOMP_FUNC(00277ED0) { decomp::exact::CG_ScreenFade(ctx); }
DECOMP_FUNC(002780A0) { decomp::exact::CG_DrawDamageBlend(ctx); }
DECOMP_FUNC(00278150) { decomp::exact::CG_DrawFlashFade(ctx); }
DECOMP_FUNC(00278AB0) { decomp::exact::CG_ApplyBobOffset(ctx); }
DECOMP_FUNC(00278AE0) { decomp::exact::CG_CalcWeaponBob(ctx); }
DECOMP_FUNC(00278D80) { decomp::exact::CG_ShareWeaponTagBModels(ctx); }
DECOMP_FUNC(002793F0) { decomp::exact::CG_CheckAmmo(ctx); }
DECOMP_FUNC(002794B0) { decomp::exact::CG_Argv(ctx); }
DECOMP_FUNC(002794F0) { decomp::exact::CG_ClearFirstWord_2794F0(ctx); }
DECOMP_FUNC(00279500) { decomp::exact::CG_UpdateCvars(ctx); }
DECOMP_FUNC(002795B0) { decomp::exact::CG_AddRefEntity(ctx); }
DECOMP_FUNC(002795D0) { decomp::exact::CG_AllocLocalEntity(ctx); }
DECOMP_FUNC(00279800) { decomp::exact::CG_LerpEntityAngles(ctx); }
DECOMP_FUNC(002798E0) { decomp::exact::CG_CopyLerpOrigin(ctx); }
DECOMP_FUNC(00279DD0) { decomp::exact::CG_ConsoleCommand(ctx); }
DECOMP_FUNC(00279E50) { decomp::exact::CG_Fade_f(ctx); }
DECOMP_FUNC(00279FF0) { decomp::exact::CG_EmptyUnused_279FF0(ctx); }
DECOMP_FUNC(0027A240) { decomp::exact::CG_GetGrenadeAmmoCount(ctx); }
DECOMP_FUNC(0027ACB0) { decomp::exact::CG_InitConsoleCommands(ctx); }
DECOMP_FUNC(0027ADE0) { decomp::exact::CG_ParseObjective(ctx); }
DECOMP_FUNC(0027B9A0) { decomp::exact::CG_PrecacheConfigStringAssets(ctx); }
DECOMP_FUNC(0027B9F0) { decomp::exact::CG_TranslateString(ctx); }
DECOMP_FUNC(0027BD90) { decomp::exact::CG_DrawCheckpointReached(ctx); }
DECOMP_FUNC(0027C0F0) { decomp::exact::CG_SelectWeaponSlot(ctx); }
DECOMP_FUNC(0027C3F0) { decomp::exact::CG_CalcVrect(ctx); }
DECOMP_FUNC(0027C890) { decomp::exact::CG_ResetShellShock(ctx); }
DECOMP_FUNC(0027C990) { decomp::exact::CG_ShellShock_SaveParams(ctx); }
DECOMP_FUNC(0027CAD0) { decomp::exact::CG_ClearState(ctx); }
DECOMP_FUNC(0027CC80) { decomp::exact::CG_GetHudElemText(ctx); }
DECOMP_FUNC(00298C50) { decomp::exact::Rumble_IsActive(ctx); }
DECOMP_FUNC(00298CA0) { decomp::exact::Rumble_Stop(ctx); }
DECOMP_FUNC(002A8730) { decomp::exact::CG_VMCallIfActive(ctx); }
DECOMP_FUNC(002A8770) { decomp::exact::CG_ReturnZero_2A8770(ctx); }
DECOMP_FUNC(002A8780) { decomp::exact::CG_ReturnZero_2A8780(ctx); }
DECOMP_FUNC(002A87E0) { decomp::exact::CG_ReturnOne_2A87E0(ctx); }
DECOMP_FUNC(002A87F0) { decomp::exact::CG_ReturnOne_2A87F0(ctx); }
DECOMP_FUNC(002ACB30) { decomp::exact::CG_GetWeaponSlotName(ctx); }
DECOMP_FUNC(002ACC00) { decomp::exact::Table_GetWord4D8(ctx); }
DECOMP_FUNC(002AD870) { decomp::exact::CG_EmptyUnused_2AD870(ctx); }
DECOMP_FUNC(002AD880) { decomp::exact::CG_EmptyUnused_2AD880(ctx); }
DECOMP_FUNC(002AD890) { decomp::exact::CG_EmptyUnused_2AD890(ctx); }
DECOMP_FUNC(002B8670) { decomp::exact::CG_VMConsoleCommand(ctx); }
