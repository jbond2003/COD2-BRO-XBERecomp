// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// HudElem_SetWord (00015C50)
// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015C50 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015C54 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015C57 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015C6A;  // 00015C5C jz 0x00015C6A
    if (R32(c.eax) == 0x0u) goto loc_00015C6A;  // 00015C61 jz 0x00015C6A
    c.ecx = R32(c.esp + 0x8u);  // 00015C63 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 00015C67 mov [eax+0x04], ecx
loc_00015C6A:
    return Ret(c);  // 00015C6A ret
}

// HudElem_SetWord_00015C90 (00015C90)
// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord_00015C90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015C90 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015C94 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015C97 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015CAA;  // 00015C9C jz 0x00015CAA
    if (R32(c.eax) == 0x0u) goto loc_00015CAA;  // 00015CA1 jz 0x00015CAA
    c.ecx = R32(c.esp + 0x8u);  // 00015CA3 mov ecx, [esp+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 00015CA7 mov [eax+0x08], ecx
loc_00015CAA:
    return Ret(c);  // 00015CAA ret
}

// HudElem_SetWord_00015CD0 (00015CD0)
// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord_00015CD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015CD0 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015CD4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015CD7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015CEA;  // 00015CDC jz 0x00015CEA
    if (R32(c.eax) == 0x0u) goto loc_00015CEA;  // 00015CE1 jz 0x00015CEA
    c.ecx = R32(c.esp + 0x8u);  // 00015CE3 mov ecx, [esp+0x08]
    W32(c.eax + 0x14u, c.ecx);  // 00015CE7 mov [eax+0x14], ecx
loc_00015CEA:
    return Ret(c);  // 00015CEA ret
}

// HudElem_SetWord_00015D10 (00015D10)
// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord_00015D10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015D10 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015D14 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015D17 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015D2A;  // 00015D1C jz 0x00015D2A
    if (R32(c.eax) == 0x0u) goto loc_00015D2A;  // 00015D21 jz 0x00015D2A
    c.ecx = R32(c.esp + 0x8u);  // 00015D23 mov ecx, [esp+0x08]
    W32(c.eax + 0x18u, c.ecx);  // 00015D27 mov [eax+0x18], ecx
loc_00015D2A:
    return Ret(c);  // 00015D2A ret
}

// HudElem_SetFloat (00015D50)
// HudElem_SetFloat (index, value): the float at off set, through xmm0
void HudElem_SetFloat(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015D50 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015D54 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015D57 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015D6E;  // 00015D5C jz 0x00015D6E
    if (R32(c.eax) == 0x0u) goto loc_00015D6E;  // 00015D61 jz 0x00015D6E
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00015D63 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);  // 00015D69 movss [eax+0x6C], xmm0
loc_00015D6E:
    return Ret(c);  // 00015D6E ret
}

// HudElem_SetFloat_00015D90 (00015D90)
// HudElem_SetFloat (index, value): the float at off set, through xmm0
void HudElem_SetFloat_00015D90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015D90 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015D94 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015D97 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015DAE;  // 00015D9C jz 0x00015DAE
    if (R32(c.eax) == 0x0u) goto loc_00015DAE;  // 00015DA1 jz 0x00015DAE
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00015DA3 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00015DA9 movss [eax+0x0C], xmm0
loc_00015DAE:
    return Ret(c);  // 00015DAE ret
}

// HudElem_SetByte (00015DD0)
// HudElem_SetByte (index, value): the byte at off set, through cl
void HudElem_SetByte(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015DD0 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x7Cu));  // 00015DD4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015DD7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015DEA;  // 00015DDC jz 0x00015DEA
    if (R32(c.eax) == 0x0u) goto loc_00015DEA;  // 00015DE1 jz 0x00015DEA
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00015DE3 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x1Fu, uint8_t((c.ecx & 0xFF)));  // 00015DE7 mov byte ptr [eax+0x1F], cl
loc_00015DEA:
    return Ret(c);  // 00015DEA ret
}

// G_StartEntityAnimBlend (00204EC0): the anim blend of an entity's object (esi, its entity at +0): the entity's anim
// tree made when missing (0x2C4A00 over the anims at 0x987A90), the goal weights of the two anims (+0x214, +0x218,
// from the arguments) cleared, the first anim (+0x210) set to full weight (0x2CF090), the blend values (+0x220,
// +0x224) cleared, the start time (+0x21C) set and the blend marked running (+0x204) (in: ESI)
void G_StartEntityAnimBlend(X86Context& c) {
    c.eax = R32(c.esi);  // 00204EC0 mov eax, [esi]
    c.ecx = R32(c.eax + 0x254u);  // 00204EC2 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 00204ECA jnz 0x00204EE4
        c.ecx = R32(0x987A90u);  // 00204ECC mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00204ED2 push ecx
        Push(c, c.eax);  // 00204ED3 push eax
        CallAt(c, 0x002C4A00, 0x00204ED9);  // 00204ED4 call 0x002C4A00
        c.edx = R32(c.esi);  // 00204ED9 mov edx, [esi]
        c.esp = c.esp + 0x8u;  // 00204EDB add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00204EDE mov [edx+0x254], eax
    }
    c.eax = R32(c.esi);  // 00204EE4 mov eax, [esi]
    c.ecx = R32(c.esp + 0x4u);  // 00204EE6 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0xCu);  // 00204EEA mov edx, [esp+0x0C]
    Push(c, c.edi);  // 00204EEE push edi
    c.edi = R32(c.eax + 0x254u);  // 00204EEF mov edi, [eax+0x254]
    c.eax = R32(c.esp + 0xCu);  // 00204EF5 mov eax, [esp+0x0C]
    W32(c.esi + 0x214u, c.eax);  // 00204EF9 mov [esi+0x214], eax
    c.eax = (c.eax & 0xFFFF);  // 00204EFF movzx eax, ax
    Push(c, 0x0u);  // 00204F02 push 0x00
    Push(c, c.eax);  // 00204F04 push eax
    Push(c, c.edi);  // 00204F05 push edi
    W32(c.esi + 0x210u, c.ecx);  // 00204F06 mov [esi+0x210], ecx
    W32(c.esi + 0x218u, c.edx);  // 00204F0C mov [esi+0x218], edx
    CallAt(c, 0x002C3E60, 0x00204F17);  // 00204F12 call 0x002C3E60
    c.eax = R32(c.esi + 0x218u);  // 00204F17 mov eax, [esi+0x218]
    c.ecx = (c.eax & 0xFFFF);  // 00204F1D movzx ecx, ax
    Push(c, 0x0u);  // 00204F20 push 0x00
    Push(c, c.ecx);  // 00204F22 push ecx
    Push(c, c.edi);  // 00204F23 push edi
    CallAt(c, 0x002C3E60, 0x00204F29);  // 00204F24 call 0x002C3E60
    c.eax = uint32_t(R16(c.esi + 0x210u));  // 00204F29 movzx eax, word ptr [esi+0x210]
    Push(c, 0x0u);  // 00204F30 push 0x00
    Push(c, 0x0u);  // 00204F32 push 0x00
    Push(c, 0x0u);  // 00204F34 push 0x00
    Push(c, 0x3F800000u);  // 00204F36 push 0x3F800000
    Push(c, 0x0u);  // 00204F3B push 0x00
    Push(c, 0x3F800000u);  // 00204F3D push 0x3F800000
    Push(c, c.edi);  // 00204F42 push edi
    CallAt(c, 0x002CF090, 0x00204F48);  // 00204F43 call 0x002CF090
    c.xmm[0] = X86Xmm{};  // 00204F48 xorps xmm0, xmm0
    W32(c.esi + 0x220u, c.xmm[0].u[0]);  // 00204F4B movss [esi+0x220], xmm0
    W32(c.esi + 0x224u, c.xmm[0].u[0]);  // 00204F53 movss [esi+0x224], xmm0
    c.edx = R32(0x98540Cu);  // 00204F5B mov edx, [0x0098540C]
    c.esp = c.esp + 0x34u;  // 00204F61 add esp, 0x34
    W32(c.esi + 0x21Cu, c.edx);  // 00204F64 mov [esi+0x21C], edx
    W32(c.esi + 0x204u, 0x1u);  // 00204F6A mov dword ptr [esi+0x204], 0x01
    c.edi = Pop(c);  // 00204F74 pop edi
    return Ret(c);  // 00204F75 ret
}

// G_DPrintfDiscard (00248AC0): the arguments formatted into a 1 KB stack buffer (0x1EEA95) and dropped
void G_DPrintfDiscard(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00248AC0 mov ecx, [esp+0x04]
    c.esp = c.esp - 0x400u;  // 00248AC4 sub esp, 0x400
    c.eax = c.esp + 0x408u;  // 00248ACA lea eax, [esp+0x408]
    Push(c, c.eax);  // 00248AD1 push eax
    Push(c, c.ecx);  // 00248AD2 push ecx
    c.edx = c.esp + 0x8u;  // 00248AD3 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00248AD7 push edx
    CallAt(c, 0x001EEA95, 0x00248ADD);  // 00248AD8 call 0x001EEA95
    c.esp = c.esp + 0x40Cu;  // 00248ADD add esp, 0x40C
    return Ret(c);  // 00248AE3 ret
}

// G_EmptyUnused_248B20 (00248B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B20(X86Context& c) {
    return Ret(c);  // 00248B20 ret
}

// G_EmptyUnused_248B30 (00248B30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B30(X86Context& c) {
    return Ret(c);  // 00248B30 ret
}

// G_GetFrameStamp (00248B40): the frame stamp (0x985414)
void G_GetFrameStamp(X86Context& c) {
    c.eax = R32(0x985414u);  // 00248B40 mov eax, [0x00985414]
    return Ret(c);  // 00248B45 ret
}

// G_ClearTrajectory (00248B90): the trajectory words +0x30..+0x48 and +0x5C..+0x68 of eax set to zero (in: EAX)
void G_ClearTrajectory(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00248B90 xorps xmm0, xmm0
    c.ecx = 0u;  // 00248B93 xor ecx, ecx
    W32(c.eax + 0x30u, c.ecx);  // 00248B95 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 00248B98 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00248B9B mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00248B9E mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 00248BA1 mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 00248BA4 mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 00248BA7 mov [eax+0x48], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 00248BAA mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 00248BAD mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 00248BB0 movss [eax+0x64], xmm0
    W32(c.eax + 0x68u, c.ecx);  // 00248BB5 mov [eax+0x68], ecx
    return Ret(c);  // 00248BB8 ret
}

// G_EmptyUnused_248BC0 (00248BC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BC0(X86Context& c) {
    return Ret(c);  // 00248BC0 ret
}

// G_EmptyUnused_248BD0 (00248BD0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BD0(X86Context& c) {
    return Ret(c);  // 00248BD0 ret
}

// G_EmptyUnused_248BE0 (00248BE0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BE0(X86Context& c) {
    return Ret(c);  // 00248BE0 ret
}

// G_EmptyUnused_248BF0 (00248BF0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BF0(X86Context& c) {
    return Ret(c);  // 00248BF0 ret
}

// G_EmptyUnused_248C00 (00248C00): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248C00(X86Context& c) {
    return Ret(c);  // 00248C00 ret
}

// G_SetDamageState5 (00248E50): state +0x32C set to 5 and its time +0x328 to level time plus 200 (in: EAX)
void G_SetDamageState5(X86Context& c) {
    c.ecx = R32(0x98540Cu);  // 00248E50 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0xC8u;  // 00248E56 add ecx, 0xC8
    W32(c.eax + 0x328u, c.ecx);  // 00248E5C mov [eax+0x328], ecx
    W32(c.eax + 0x32Cu, 0x5u);  // 00248E62 mov dword ptr [eax+0x32C], 0x05
    return Ret(c);  // 00248E6C ret
}

// G_EmptyUnused_248E70 (00248E70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E70(X86Context& c) {
    return Ret(c);  // 00248E70 ret
}

// G_EmptyUnused_248E80 (00248E80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E80(X86Context& c) {
    return Ret(c);  // 00248E80 ret
}

// G_EmptyUnused_248E90 (00248E90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E90(X86Context& c) {
    return Ret(c);  // 00248E90 ret
}

// G_ClearVec6 (00248EA0): the six words at ecx+0x198 set to zero (in: ECX)
void G_ClearVec6(X86Context& c) {
    c.eax = 0u;  // 00248EA0 xor eax, eax
    c.ecx = c.ecx + 0x198u;  // 00248EA2 add ecx, 0x198
    W32(c.ecx, c.eax);  // 00248EA8 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00248EAA mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00248EAD mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 00248EB0 mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, c.eax);  // 00248EB3 mov [ecx+0x10], eax
    W32(c.ecx + 0x14u, c.eax);  // 00248EB6 mov [ecx+0x14], eax
    return Ret(c);  // 00248EB9 ret
}

// G_GetTouchTypeFlag (00248EE0)
// G_GetTouchTypeFlag: the contents flag an entity touches as: 8 for a vehicle, 0x400000 with no +0x244 record,
// 0x40000000 for a client, else by the record's type (+4) 1, 2, 3: 0x40000, 0x80000, 0x100000, other 0; edx as the
// game leaves it
void G_GetTouchTypeFlag(X86Context& c) {
    c.eax = R32(c.ecx + 0x248u);  // 00248EE0 mov eax, [ecx+0x248]
    if (c.eax != 0) {  // 00248EE8 jz 0x00248EF0
        c.eax = 0x8u;  // 00248EEA mov eax, 0x08
        return Ret(c);  // 00248EEF ret
    }
    c.eax = R32(c.ecx + 0x244u);  // 00248EF0 mov eax, [ecx+0x244]
    if (c.eax == 0) {  // 00248EF8 jnz 0x00248F00
        c.eax = 0x400000u;  // 00248EFA mov eax, 0x400000
        return Ret(c);  // 00248EFF ret
    }
    c.edx = R32(c.ecx + 0x23Cu);  // 00248F00 mov edx, [ecx+0x23C]
    if (c.edx != 0) {  // 00248F08 jz 0x00248F10
        c.eax = 0x40000000u;  // 00248F0A mov eax, 0x40000000
        return Ret(c);  // 00248F0F ret
    }
    c.eax = R32(c.eax + 0x4u);  // 00248F10 mov eax, [eax+0x04]
    if (c.eax == 0x1u) {  // 00248F16 jnz 0x00248F1E
        c.eax = 0x40000u;  // 00248F18 mov eax, 0x40000
        return Ret(c);  // 00248F1D ret
    }
    if (c.eax == 0x2u) {  // 00248F21 jnz 0x00248F29
        c.eax = 0x80000u;  // 00248F23 mov eax, 0x80000
        return Ret(c);  // 00248F28 ret
    }
    if (c.eax == 0x3u) {  // 00248F2C jnz 0x00248F34
        c.eax = 0x100000u;  // 00248F2E mov eax, 0x100000
        return Ret(c);  // 00248F33 ret
    }
    c.eax = 0u;  // 00248F34 xor eax, eax
    return Ret(c);  // 00248F36 ret
}

// G_ParseSpawnVarsField (00249160): a spawn var parsed into an entity field by its type (in: ECX, EDI)
void G_ParseSpawnVarsField(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00249160 xorps xmm0, xmm0
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 00249163 movsx eax, cx
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00249166 mov eax, [eax*4+0x95C228]
    W16(c.edi, uint16_t((c.ecx & 0xFFFF)));  // 0024916D mov word ptr [edi], cx
    W16(c.edi + 0x2u, uint16_t(0x0u));  // 00249170 mov word ptr [edi+0x02], 0x00
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00249176 movss [edi+0x04], xmm0
    c.ecx = R32(c.eax + 0x8u);  // 0024917B mov ecx, [eax+0x08]
    W32(c.edi + 0x8u, c.ecx);  // 0024917E mov [edi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 00249181 mov edx, [eax+0x0C]
    W32(c.edi + 0xCu, c.edx);  // 00249184 mov [edi+0x0C], edx
    if ((R32(c.eax + 0x3Cu) & 0x30000000u) != 0) {  // 0024918E jz 0x00249198
        LoadSS(c, 0, R32(0x83EB20u));  // 00249190 movss xmm0, dword ptr [0x0083EB20]
    }
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 00249198 movss [edi+0x10], xmm0
    c.ecx = R32(c.eax + 0x14u);  // 0024919D mov ecx, [eax+0x14]
    W32(c.edi + 0x14u, c.ecx);  // 002491A0 mov [edi+0x14], ecx
    c.edx = R32(c.eax + 0x18u);  // 002491A3 mov edx, [eax+0x18]
    W32(c.edi + 0x18u, c.edx);  // 002491A6 mov [edi+0x18], edx
    c.ecx = R32(c.eax + 0x1Cu);  // 002491A9 mov ecx, [eax+0x1C]
    W32(c.edi + 0x1Cu, c.ecx);  // 002491AC mov [edi+0x1C], ecx
    c.edx = R32(c.eax + 0x2Cu);  // 002491AF mov edx, [eax+0x2C]
    W32(c.edi + 0x20u, c.edx);  // 002491B2 mov [edi+0x20], edx
    c.ecx = R32(c.eax + 0x30u);  // 002491B5 mov ecx, [eax+0x30]
    W32(c.edi + 0x24u, c.ecx);  // 002491B8 mov [edi+0x24], ecx
    c.edx = R32(c.eax + 0x34u);  // 002491BB mov edx, [eax+0x34]
    W32(c.edi + 0x28u, c.edx);  // 002491BE mov [edi+0x28], edx
    c.ecx = R32(c.eax + 0x14u);  // 002491C1 mov ecx, [eax+0x14]
    W32(c.edi + 0x2Cu, c.ecx);  // 002491C4 mov [edi+0x2C], ecx
    c.edx = R32(c.eax + 0x18u);  // 002491C7 mov edx, [eax+0x18]
    Push(c, c.esi);  // 002491CA push esi
    W32(c.edi + 0x30u, c.edx);  // 002491CB mov [edi+0x30], edx
    c.eax = R32(c.eax + 0x1Cu);  // 002491CE mov eax, [eax+0x1C]
    c.esi = c.edi + 0x38u;  // 002491D1 lea esi, [edi+0x38]
    c.ecx = c.esi;  // 002491D4 mov ecx, esi
    W32(c.edi + 0x34u, c.eax);  // 002491D6 mov [edi+0x34], eax
    CallAt(c, 0x0011D660, 0x002491DE);  // 002491D9 call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 002491DE lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x002491E6);  // 002491E1 call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 002491E6 mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 002491E9 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002491F1 movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002491F6 movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002491FB xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 002491FE and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 00249204 mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00249207 movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 0024920C movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00249211 movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 00249216 movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0024921B movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00249220 movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 00249225 movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 0024922D movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 00249232 movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 0024923A mov eax, edx
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 0024923C movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 00249241 movss xmm1, dword ptr [0x008DB09C]
    c.eax = c.eax | 0xFFFFFFFu;  // 00249249 or eax, 0xFFFFFFF
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 0024924E movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00249253 movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.eax);  // 00249258 mov [esi+0x3C], eax
    c.esi = c.edi + 0x78u;  // 0024925B lea esi, [edi+0x78]
    c.ecx = c.esi;  // 0024925E mov ecx, esi
    CallAt(c, 0x0011D660, 0x00249265);  // 00249260 call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 00249265 lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x0024926D);  // 00249268 call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 0024926D mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 00249270 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00249278 movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0024927D movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00249282 xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 00249285 and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 0024928B mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 0024928E movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 00249293 movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00249298 movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0024929D movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002492A2 movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002492A7 movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 002492AC movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 002492B4 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 002492B9 movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 002492C1 mov eax, edx
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 002492C3 movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 002492C8 movss xmm1, dword ptr [0x008DB09C]
    c.eax = c.eax | 0xFFFFFFFu;  // 002492D0 or eax, 0xFFFFFFF
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 002492D5 movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 002492DA movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.eax);  // 002492DF mov [esi+0x3C], eax
    c.esi = Pop(c);  // 002492E2 pop esi
    return Ret(c);  // 002492E3 ret
}

// G_GetSoundParam14 (00249B30): the +0x14 float (0x965D14) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam14(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 00249B30 movzx eax, word ptr [esp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 00249B35 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00249B3D jz 0x00249B51
        c.eax = (c.eax & 0xFFFF);  // 00249B3F movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 00249B42 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00249B45 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 00249B48 movss xmm0, dword ptr [edx+0x965D14]
        return Ret(c);  // 00249B50 ret
    }
    c.xmm[0] = X86Xmm{};  // 00249B51 xorps xmm0, xmm0
    return Ret(c);  // 00249B54 ret
}

// G_GetSoundParam00 (00249B60): the first float (0x965D00) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam00(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 00249B60 movzx eax, word ptr [esp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 00249B65 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00249B6D jz 0x00249B81
        c.eax = (c.eax & 0xFFFF);  // 00249B6F movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 00249B72 lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00249B75 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D00u));  // 00249B78 movss xmm0, dword ptr [edx+0x965D00]
        return Ret(c);  // 00249B80 ret
    }
    c.xmm[0] = X86Xmm{};  // 00249B81 xorps xmm0, xmm0
    return Ret(c);  // 00249B84 ret
}

// G_SetSpawnVarsFromList (00249B90): the spawn vars set from a key and value list (in: ECX)
void G_SetSpawnVarsFromList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(0x985420u, 0x0u);  // 00249B90 mov dword ptr [0x00985420], 0x00
    W32(0x985624u, 0x0u);  // 00249B9A mov dword ptr [0x00985624], 0x00
    c.edx = R32(c.ecx);  // 00249BA4 mov edx, [ecx]
    c.eax = 0u;  // 00249BA6 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_00249BF5;  // 00249BAA jbe 0x00249BF5
    Push(c, c.esi);  // 00249BAC push esi
    // 00249BAD lea ecx, [ecx] (filler)
loc_00249BB0:
    ua = c.eax; ub = c.edx;
    c.esi = c.eax;  // 00249BB2 mov esi, eax
    if (ua >= ub) {  // 00249BB4 jb 0x00249BB8
        c.esi = 0u;  // 00249BB6 xor esi, esi
    }
    c.edx = R32(c.ecx + 0x4u);  // 00249BB8 mov edx, [ecx+0x04]
    c.edx = R32(c.edx + c.esi * 8);  // 00249BBB mov edx, [edx+esi*8]
    c.esi = R32(0x985420u);  // 00249BBE mov esi, [0x00985420]
    W32(c.esi * 8 + 0x985424u, c.edx);  // 00249BC4 mov [esi*8+0x985424], edx
    ua = c.eax; ub = R32(c.ecx);
    c.edx = c.eax;  // 00249BCD mov edx, eax
    if (ua >= ub) {  // 00249BCF jb 0x00249BD3
        c.edx = 0u;  // 00249BD1 xor edx, edx
    }
    c.esi = R32(c.ecx + 0x4u);  // 00249BD3 mov esi, [ecx+0x04]
    c.edx = R32(c.esi + c.edx * 8 + 0x4u);  // 00249BD6 mov edx, [esi+edx*8+0x04]
    c.esi = R32(0x985420u);  // 00249BDA mov esi, [0x00985420]
    W32(c.esi * 8 + 0x985428u, c.edx);  // 00249BE0 mov [esi*8+0x985428], edx
    W32(0x985420u, R32(0x985420u) + 1u);  // 00249BE7 inc [0x00985420]
    c.edx = R32(c.ecx);  // 00249BED mov edx, [ecx]
    c.eax = c.eax + 1u;  // 00249BEF inc eax
    if (c.eax < c.edx) goto loc_00249BB0;  // 00249BF2 jb 0x00249BB0
    c.esi = Pop(c);  // 00249BF4 pop esi
loc_00249BF5:
    return Ret(c);  // 00249BF5 ret
}

// G_SpawnVector (00249CD0): a spawn var read as a vector (three floats), or the default (in: ECX, EAX)
void G_SpawnVector(X86Context& c) {
    Push(c, c.ecx);  // 00249CD0 push ecx
    c.edx = R32(0x985420u);  // 00249CD1 mov edx, [0x00985420]
    Push(c, c.esi);  // 00249CD7 push esi
    c.esi = c.eax;  // 00249CD8 mov esi, eax
    c.eax = 0u;  // 00249CDA xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_00249CEE;  // 00249CDE jle 0x00249CEE
loc_00249CE0:
    if (c.esi == R32(c.eax * 8 + 0x985424u)) goto loc_00249D17;  // 00249CE7 jz 0x00249D17
    c.eax = c.eax + 1u;  // 00249CE9 inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00249CE0;  // 00249CEC jl 0x00249CE0
loc_00249CEE:
    c.eax = R32(c.esp + 0x4u);  // 00249CEE mov eax, [esp+0x04]
    SetLow8(c.edx, 0u);  // 00249CF2 xor dl, dl
loc_00249CF4:
    c.esi = (c.edx & 0xFF);  // 00249CF4 movzx esi, dl
    if (c.esi == 0) goto loc_00249D22;  // 00249CF9 jz 0x00249D22
    c.edx = c.ecx + 0x8u;  // 00249CFB lea edx, [ecx+0x08]
    Push(c, c.edx);  // 00249CFE push edx
    c.edx = c.ecx + 0x4u;  // 00249CFF lea edx, [ecx+0x04]
    Push(c, c.edx);  // 00249D02 push edx
    Push(c, c.ecx);  // 00249D03 push ecx
    Push(c, 0x838C70u);  // 00249D04 push 0x838C70
    Push(c, c.eax);  // 00249D09 push eax
    CallAt(c, 0x001F07E1, 0x00249D0F);  // 00249D0A call 0x001F07E1
    c.esp = c.esp + 0x14u;  // 00249D0F add esp, 0x14
    c.eax = c.esi;  // 00249D12 mov eax, esi
    c.esi = Pop(c);  // 00249D14 pop esi
    c.ecx = Pop(c);  // 00249D15 pop ecx
    return Ret(c);  // 00249D16 ret
loc_00249D17:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 00249D17 mov eax, [eax*8+0x985428]
    SetLow8(c.edx, 0x1u);  // 00249D1E mov dl, 0x01
    goto loc_00249CF4;  // 00249D20 jmp 0x00249CF4
loc_00249D22:
    c.eax = R32(c.edi);  // 00249D22 mov eax, [edi]
    W32(c.ecx, c.eax);  // 00249D24 mov [ecx], eax
    c.edx = R32(c.edi + 0x4u);  // 00249D26 mov edx, [edi+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00249D29 mov [ecx+0x04], edx
    c.eax = R32(c.edi + 0x8u);  // 00249D2C mov eax, [edi+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 00249D2F mov [ecx+0x08], eax
    c.eax = c.esi;  // 00249D32 mov eax, esi
    c.esi = Pop(c);  // 00249D34 pop esi
    c.ecx = Pop(c);  // 00249D35 pop ecx
    return Ret(c);  // 00249D36 ret
}

// G_SpawnInt (00249D40)
// the spawn var key as an int (atol of its text) into out, else fallback; whether it was there
void G_SpawnInt(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00249D40 push ecx
    c.ecx = R32(0x985420u);  // 00249D41 mov ecx, [0x00985420]
    c.eax = 0u;  // 00249D47 xor eax, eax
    ua = c.ecx;
    Push(c, c.esi);  // 00249D4B push esi
    if (int32_t(ua) <= 0) goto loc_00249D5E;  // 00249D4C jle 0x00249D5E
    // 00249D4E mov edi, edi (filler)
loc_00249D50:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_00249D7B;  // 00249D57 jz 0x00249D7B
    c.eax = c.eax + 1u;  // 00249D59 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00249D50;  // 00249D5C jl 0x00249D50
loc_00249D5E:
    c.eax = R32(c.esp + 0x4u);  // 00249D5E mov eax, [esp+0x04]
    SetLow8(c.ecx, 0u);  // 00249D62 xor cl, cl
loc_00249D64:
    c.esi = (c.ecx & 0xFF);  // 00249D64 movzx esi, cl
    if (c.esi == 0) goto loc_00249D86;  // 00249D69 jz 0x00249D86
    Push(c, c.eax);  // 00249D6B push eax
    CallAt(c, 0x001EEB81, 0x00249D71);  // 00249D6C call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 00249D71 add esp, 0x04
    W32(c.edi, c.eax);  // 00249D74 mov [edi], eax
    c.eax = c.esi;  // 00249D76 mov eax, esi
    c.esi = Pop(c);  // 00249D78 pop esi
    c.ecx = Pop(c);  // 00249D79 pop ecx
    return Ret(c);  // 00249D7A ret
loc_00249D7B:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 00249D7B mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 00249D82 mov cl, 0x01
    goto loc_00249D64;  // 00249D84 jmp 0x00249D64
loc_00249D86:
    c.eax = R32(c.esp + 0xCu);  // 00249D86 mov eax, [esp+0x0C]
    W32(c.edi, c.eax);  // 00249D8A mov [edi], eax
    c.eax = c.esi;  // 00249D8C mov eax, esi
    c.esi = Pop(c);  // 00249D8E pop esi
    c.ecx = Pop(c);  // 00249D8F pop ecx
    return Ret(c);  // 00249D90 ret
}

// G_SpawnFloat (00249DA0)
// the spawn var key as a float (atof of its text, rounded to a float) into out, else fallback; whether it was there.
// value is what the game leaves in xmm0.
void G_SpawnFloat(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00249DA0 push ecx
    c.ecx = R32(0x985420u);  // 00249DA1 mov ecx, [0x00985420]
    c.eax = 0u;  // 00249DA7 xor eax, eax
    ua = c.ecx;
    Push(c, c.esi);  // 00249DAB push esi
    if (int32_t(ua) <= 0) goto loc_00249DBE;  // 00249DAC jle 0x00249DBE
    // 00249DAE mov edi, edi (filler)
loc_00249DB0:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_00249DEB;  // 00249DB7 jz 0x00249DEB
    c.eax = c.eax + 1u;  // 00249DB9 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00249DB0;  // 00249DBC jl 0x00249DB0
loc_00249DBE:
    c.eax = R32(c.esp + 0x10u);  // 00249DBE mov eax, [esp+0x10]
    SetLow8(c.ecx, 0u);  // 00249DC2 xor cl, cl
loc_00249DC4:
    c.esi = (c.ecx & 0xFF);  // 00249DC4 movzx esi, cl
    if (c.esi == 0) goto loc_00249DF6;  // 00249DC9 jz 0x00249DF6
    Push(c, c.eax);  // 00249DCB push eax
    CallAt(c, 0x001EF056, 0x00249DD1);  // 00249DCC call 0x001EF056
    FstpF(c, c.esp + 0x8u);  // 00249DD1 fstp [esp+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00249DD5 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00249DD9 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp + 0x4u;  // 00249DDF add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 00249DE2 movss [eax], xmm0
    c.eax = c.esi;  // 00249DE6 mov eax, esi
    c.esi = Pop(c);  // 00249DE8 pop esi
    c.ecx = Pop(c);  // 00249DE9 pop ecx
    return Ret(c);  // 00249DEA ret
loc_00249DEB:
    c.eax = R32(c.eax * 8 + 0x985428u);  // 00249DEB mov eax, [eax*8+0x985428]
    SetLow8(c.ecx, 0x1u);  // 00249DF2 mov cl, 0x01
    goto loc_00249DC4;  // 00249DF4 jmp 0x00249DC4
loc_00249DF6:
    c.eax = R32(c.esp + 0x10u);  // 00249DF6 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00249DFA movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 00249E00 movss [eax], xmm0
    c.eax = c.esi;  // 00249E04 mov eax, esi
    c.esi = Pop(c);  // 00249E06 pop esi
    c.ecx = Pop(c);  // 00249E07 pop ecx
    return Ret(c);  // 00249E08 ret
}

// G_ParseTeamField (00249FD0): (stack: name, out, size): a team name matched against the six team names; an error for
// a wrong size or an unknown name
void G_ParseTeamField(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00249FD0 mov eax, [esp+0x0C]
    if (c.eax != 0x8u) {  // 00249FD7 jz 0x00249FEC
        Push(c, c.eax);  // 00249FD9 push eax
        Push(c, 0x83A178u);  // 00249FDA push 0x83A178
        Push(c, 0x1u);  // 00249FDF push 0x01
        CallAt(c, 0x002938F0, 0x00249FE6);  // 00249FE1 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 00249FE6 add esp, 0x0C
        c.eax = 0u;  // 00249FE9 xor eax, eax
        return Ret(c);  // 00249FEB ret
    }
    Push(c, c.esi);  // 00249FEC push esi
    Push(c, c.edi);  // 00249FED push edi
    c.edi = R32(c.esp + 0x10u);  // 00249FEE mov edi, [esp+0x10]
    c.esi = 0u;  // 00249FF2 xor esi, esi
loc_00249FF4:
    c.eax = R32(c.esi * 4 + 0x8DAE88u);  // 00249FF4 mov eax, [esi*4+0x8DAE88]
    Push(c, c.eax);  // 00249FFB push eax
    Push(c, c.edi);  // 00249FFC push edi
    CallAt(c, 0x001F1443, 0x0024A002);  // 00249FFD call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0024A002 add esp, 0x08
    if (c.eax != 0) {  // 0024A007 jz 0x0024A011
        c.esi = c.esi + 1u;  // 0024A009 inc esi
        if (int32_t(c.esi) < int32_t(0x6u)) goto loc_00249FF4;  // 0024A00D jl 0x00249FF4
        goto loc_0024A019;  // 0024A00F jmp 0x0024A019
    }
    c.ecx = R32(c.esp + 0xCu);  // 0024A011 mov ecx, [esp+0x0C]
    W16(c.ecx + 0x20u, uint16_t((c.esi & 0xFFFF)));  // 0024A015 mov word ptr [ecx+0x20], si
loc_0024A019:
    if (c.esi == 0x6u) {  // 0024A01C jnz 0x0024A02E
        Push(c, c.edi);  // 0024A01E push edi
        Push(c, 0x83A194u);  // 0024A01F push 0x83A194
        Push(c, 0x1u);  // 0024A024 push 0x01
        CallAt(c, 0x002938F0, 0x0024A02B);  // 0024A026 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 0024A02B add esp, 0x0C
    }
    c.edi = Pop(c);  // 0024A02E pop edi
    c.eax = 0x1u;  // 0024A02F mov eax, 0x01
    c.esi = Pop(c);  // 0024A034 pop esi
    return Ret(c);  // 0024A035 ret
}

// G_EmptyUnused_24A040 (0024A040): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_24A040(X86Context& c) {
    return Ret(c);  // 0024A040 ret
}

// G_SetEntityAnimState (00258BD0): the two state bytes (+4, +5) from the arguments and +0xBC from xmm0, then the
// entity linked (in: ECX, EAX, XMM0)
void G_SetEntityAnimState(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00258BD0 mov cl, byte ptr [esp+0x08]
    Push(c, c.edi);  // 00258BD4 push edi
    c.edi = c.eax;  // 00258BD5 mov edi, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00258BD7 mov al, byte ptr [esp+0x08]
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00258BDB mov byte ptr [edi+0x04], al
    W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 00258BDE mov byte ptr [edi+0x05], cl
    W32(c.edi + 0xBCu, c.xmm[0].u[0]);  // 00258BE1 movss [edi+0xBC], xmm0
    CallAt(c, 0x002D7FE0, 0x00258BEE);  // 00258BE9 call 0x002D7FE0
    c.edi = Pop(c);  // 00258BEE pop edi
    return Ret(c);  // 00258BEF ret
}

// G_TeleportAndLink (00258CC0): TeleportPlayer, then 0x24EBF0 with the argument and the entity, then the entity
// linked (in: EAX)
void G_TeleportAndLink(X86Context& c) {
    Push(c, c.edi);  // 00258CC0 push edi
    c.edi = c.eax;  // 00258CC1 mov edi, eax
    CallAt(c, 0x0024EEC0, 0x00258CC8);  // 00258CC3 call 0x0024EEC0
    c.eax = R32(c.esp + 0x8u);  // 00258CC8 mov eax, [esp+0x08]
    c.edx = c.edi;  // 00258CCC mov edx, edi
    CallAt(c, 0x0024EBF0, 0x00258CD3);  // 00258CCE call 0x0024EBF0
    CallAt(c, 0x002D7FE0, 0x00258CD8);  // 00258CD3 call 0x002D7FE0
    c.edi = Pop(c);  // 00258CD8 pop edi
    return Ret(c);  // 00258CD9 ret
}

// G_PlayerLeanOffset (00258FD0): PM_LeanOffset of the client's lean (+0x4C) with its view height (+0xA0), 16 and 20
// (in: EAX)
void G_PlayerLeanOffset(X86Context& c) {
    c.eax = R32(c.eax + 0x23Cu);  // 00258FD0 mov eax, [eax+0x23C]
    c.ecx = R32(c.eax + 0xA0u);  // 00258FD6 mov ecx, [eax+0xA0]
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 00258FDC movss xmm1, dword ptr [eax+0x4C]
    Push(c, 0x41A00000u);  // 00258FE1 push 0x41A00000
    Push(c, 0x41800000u);  // 00258FE6 push 0x41800000
    Push(c, c.ecx);  // 00258FEB push ecx
    CallAt(c, 0x002D9CC0, 0x00258FF1);  // 00258FEC call 0x002D9CC0
    c.esp = c.esp + 0xCu;  // 00258FF1 add esp, 0x0C
    return Ret(c);  // 00258FF4 ret
}

// G_VehicleGetScriptTagOrigin (0025A810): the origin of a vehicle's script tag (the index argument, name hash
// 0x9886F8): the bone of the entity's model (DObj_GetBoneIndex), "Script vehicle [%s] needs [%s]" when missing; the
// tag's position copied out, scaled for a type-2 vehicle (in: EBX)
void G_VehicleGetScriptTagOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0025A810 push ebp
    c.ebp = c.esp;  // 0025A811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025A813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0025A816 sub esp, 0x18
    c.eax = R32(c.ebx + 0x248u);  // 0025A819 mov eax, [ebx+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0025A81F movsx ecx, word ptr [eax+0x178]
    c.eax = R32(c.ebx + 0x22Cu);  // 0025A826 mov eax, [ebx+0x22C]
    c.edx = R32(c.ecx * 4 + 0x950A28u);  // 0025A82C mov edx, [ecx*4+0x950A28]
    Push(c, c.esi);  // 0025A833 push esi
    Push(c, c.edi);  // 0025A834 push edi
    c.edi = 0u;  // 0025A835 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0xCu, c.edx);  // 0025A839 mov [esp+0x0C], edx
    if (ua != 0) {  // 0025A83D jz 0x0025A86C
        c.ecx = R32(c.ebp + 0x8u);  // 0025A83F mov ecx, [ebp+0x08]
        c.esi = R32(c.ecx * 4 + 0x9886F8u);  // 0025A842 mov esi, [ecx*4+0x9886F8]
        CallAt(c, 0x0023AEA0, 0x0025A84E);  // 0025A849 call 0x0023AEA0
        c.esi = c.eax;  // 0025A84E mov esi, eax
        if (int32_t(c.esi) < 0) goto loc_0025A885;  // 0025A852 jl 0x0025A885
        c.edi = c.ebx;  // 0025A854 mov edi, ebx
        CallAt(c, 0x002D7210, 0x0025A85B);  // 0025A856 call 0x002D7210
        c.eax = R32(c.ebx + 0x22Cu);  // 0025A85B mov eax, [ebx+0x22C]
        c.ecx = R32(c.eax + 0x20u);  // 0025A861 mov ecx, [eax+0x20]
        if (c.ecx != 0) goto loc_0025A871;  // 0025A866 jnz 0x0025A871
        c.eax = 0u;  // 0025A868 xor eax, eax
        goto loc_0025A87C;  // 0025A86A jmp 0x0025A87C
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 0025A86C or esi, 0xFFFFFFFF
    goto loc_0025A885;  // 0025A86F jmp 0x0025A885
loc_0025A871:
    c.edx = uint32_t(R8(c.eax + 0x60u));  // 0025A871 movzx edx, byte ptr [eax+0x60]
    c.edx = c.edx << 6u;  // 0025A875 shl edx, 0x06
    c.eax = c.edx + c.ecx * 1 + 0x30u;  // 0025A878 lea eax, [edx+ecx*1+0x30]
loc_0025A87C:
    c.edi = c.esi;  // 0025A87C mov edi, esi
    c.edi = c.edi << 6u;  // 0025A87E shl edi, 0x06
    c.edi = c.edi + c.eax;  // 0025A881 add edi, eax
    if (c.edi != 0) goto loc_0025A8B1;  // 0025A883 jnz 0x0025A8B1
loc_0025A885:
    c.eax = R32(c.ebx + 0x264u);  // 0025A885 mov eax, [ebx+0x264]
    if (c.eax != 0) {  // 0025A88D jz 0x0025A894
        c.eax = c.eax + 0x6u;  // 0025A88F add eax, 0x06
        goto loc_0025A896;  // 0025A892 jmp 0x0025A896
    }
    c.eax = 0u;  // 0025A894 xor eax, eax
loc_0025A896:
    c.ecx = R32(c.ebp + 0x8u);  // 0025A896 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx * 4 + 0x8DAEA0u);  // 0025A899 mov edx, [ecx*4+0x8DAEA0]
    Push(c, c.edx);  // 0025A8A0 push edx
    Push(c, c.eax);  // 0025A8A1 push eax
    Push(c, 0x83A0ECu);  // 0025A8A2 push 0x83A0EC
    Push(c, 0x1u);  // 0025A8A7 push 0x01
    CallAt(c, 0x002938F0, 0x0025A8AE);  // 0025A8A9 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 0025A8AE add esp, 0x10
loc_0025A8B1:
    c.ecx = R32(c.edi + 0x30u);  // 0025A8B1 mov ecx, [edi+0x30]
    c.eax = R32(c.ebp + 0xCu);  // 0025A8B4 mov eax, [ebp+0x0C]
    W32(c.eax, c.ecx);  // 0025A8B7 mov [eax], ecx
    c.edx = R32(c.edi + 0x34u);  // 0025A8B9 mov edx, [edi+0x34]
    W32(c.eax + 0x4u, c.edx);  // 0025A8BC mov [eax+0x04], edx
    c.ecx = R32(c.edi + 0x38u);  // 0025A8BF mov ecx, [edi+0x38]
    W32(c.eax + 0x8u, c.ecx);  // 0025A8C2 mov [eax+0x08], ecx
    if (uint32_t(R8(c.ebx + 0x297u)) != 0x2u) goto loc_0025A94B;  // 0025A8CC jnz 0x0025A94B
    c.xmm[0] = M128(c.eax);  // 0025A8CE movaps xmm0, [eax]
    c.ecx = R32(c.esp + 0xCu);  // 0025A8D1 mov ecx, [esp+0x0C]
    MulPs(c.xmm[0], c.xmm[0]);  // 0025A8D5 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0025A8D8 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0025A8DB shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 0025A8DF movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0025A8E2 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0025A8E6 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025A8EA addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 0025A8EE movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1B0u));  // 0025A8F3 movss xmm0, dword ptr [ecx+0x1B0]
    c.xmm[1] = c.xmm[0];  // 0025A8FB movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0025A8FE mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025A902 movss xmm0, dword ptr [esp+0x10]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0025A94B;  // 0025A90B jbe 0x0025A94B
    x87_push(c, double(F(c.esp + 0x10u)));  // 0025A90D fld [esp+0x10]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0025A911 fsqrt
    FstpF(c, c.esp + 0xCu);  // 0025A913 fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0025A917 movss xmm0, dword ptr [esp+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0025A91D shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 0025A921 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0025A924 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.eax);  // 0025A928 movaps xmm0, [eax]
    DivPs(c.xmm[0], c.xmm[1]);  // 0025A92B divps xmm0, xmm1
    M128(c.eax) = c.xmm[0];  // 0025A92E movaps [eax], xmm0
    LoadSS(c, 1, R32(c.ecx + 0x1B0u));  // 0025A931 movss xmm1, dword ptr [ecx+0x1B0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBA8u);  // 0025A939 subss xmm1, [0x0083EBA8]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0025A941 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 0025A945 mulps xmm0, xmm1
    M128(c.eax) = c.xmm[0];  // 0025A948 movaps [eax], xmm0
loc_0025A94B:
    c.edi = Pop(c);  // 0025A94B pop edi
    c.eax = c.esi;  // 0025A94C mov eax, esi
    c.esi = Pop(c);  // 0025A94E pop esi
    c.esp = c.ebp;  // 0025A94F mov esp, ebp
    c.ebp = Pop(c);  // 0025A951 pop ebp
    return Ret(c);  // 0025A952 ret
}

// G_DObjAdvanceAnimsUntilDone (0025B4D0): the entity's anims advanced until done (in: EDI, ECX)
void G_DObjAdvanceAnimsUntilDone(X86Context& c) {
    Push(c, c.esi);  // 0025B4D0 push esi
loc_0025B4D1:
    if (c.edi == 0) goto loc_0025B512;  // 0025B4D3 jz 0x0025B512
    if ((R32(c.edi + 0x2A4u) & 0x10000u) != 0) goto loc_0025B512;  // 0025B4DF jnz 0x0025B512
    c.eax = R32(c.edi + 0x22Cu);  // 0025B4E1 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025B512;  // 0025B4E9 jz 0x0025B512
    c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 0025B4EB cvtsi2ss xmm0, [0x008DDA9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0025B4F3 mulss xmm0, [0x0083EB4C]
    Push(c, 0x1u);  // 0025B4FB push 0x01
    Push(c, c.ecx);  // 0025B4FD push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0025B4FE movss [esp], xmm0
    Push(c, c.eax);  // 0025B503 push eax
    c.esi = 0u;  // 0025B504 xor esi, esi
    CallAt(c, 0x002D7F20, 0x0025B50B);  // 0025B506 call 0x002D7F20
    c.esp = c.esp + 0xCu;  // 0025B50B add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0025B4D1;  // 0025B510 jnz 0x0025B4D1
loc_0025B512:
    c.esi = Pop(c);  // 0025B512 pop esi
    return Ret(c);  // 0025B513 ret
}

// G_UpdatePlayerHeadEnt (0025B530): the player's head entity spawned when needed and moved to the eye position with
// lean (in: EAX)
void G_UpdatePlayerHeadEnt(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0025B530 sub esp, 0x0C
    Push(c, c.ebx);  // 0025B533 push ebx
    Push(c, c.esi);  // 0025B534 push esi
    c.ebx = c.eax;  // 0025B535 mov ebx, eax
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 0025B537 movss xmm0, dword ptr [ebx+0x140]
    c.eax = R32(c.ebx + 0x23Cu);  // 0025B53F mov eax, [ebx+0x23C]
    c.ecx = R32(c.eax + 0xA0u);  // 0025B545 mov ecx, [eax+0xA0]
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 0025B54B movss xmm1, dword ptr [eax+0x4C]
    Push(c, c.edi);  // 0025B550 push edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025B551 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 0025B557 movss xmm0, dword ptr [ebx+0x144]
    Push(c, 0x41A00000u);  // 0025B55F push 0x41A00000
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025B564 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0xACu));  // 0025B56A movss xmm0, dword ptr [eax+0xAC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x148u));  // 0025B572 addss xmm0, [ebx+0x148]
    Push(c, 0x41800000u);  // 0025B57A push 0x41800000
    Push(c, c.ecx);  // 0025B57F push ecx
    c.esi = c.esp + 0x18u;  // 0025B580 lea esi, [esp+0x18]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025B584 movss [esp+0x20], xmm0
    CallAt(c, 0x002D9CC0, 0x0025B58F);  // 0025B58A call 0x002D9CC0
    c.edx = R32(c.ebx + 0x23Cu);  // 0025B58F mov edx, [ebx+0x23C]
    c.edi = R32(c.edx + 0x5F0u);  // 0025B595 mov edi, [edx+0x5F0]
    c.esi = 0u;  // 0025B59B xor esi, esi
    c.esp = c.esp + 0xCu;  // 0025B59D add esp, 0x0C
    if (c.edi == c.esi) {  // 0025B5A2 jnz 0x0025B643
        c.eax = c.eax | 0xFFFFFFFFu;  // 0025B5A8 or eax, 0xFFFFFFFF
        CallAt(c, 0x002D7030, 0x0025B5B0);  // 0025B5AB call 0x002D7030
        c.ecx = R32(c.ebx + 0x23Cu);  // 0025B5B0 mov ecx, [ebx+0x23C]
        LoadSS(c, 0, R32(0x3F48ACu));  // 0025B5B6 movss xmm0, dword ptr [0x003F48AC]
        W32(c.ecx + 0x5F0u, c.eax);  // 0025B5BE mov [ecx+0x5F0], eax
        c.edx = R32(c.ebx + 0x23Cu);  // 0025B5C4 mov edx, [ebx+0x23C]
        c.edi = R32(c.edx + 0x5F0u);  // 0025B5CA mov edi, [edx+0x5F0]
        W32(c.edi + 0xE0u, c.xmm[0].u[0]);  // 0025B5D0 movss [edi+0xE0], xmm0
        W32(c.edi + 0xE4u, c.xmm[0].u[0]);  // 0025B5D8 movss [edi+0xE4], xmm0
        W32(c.edi + 0xE8u, c.xmm[0].u[0]);  // 0025B5E0 movss [edi+0xE8], xmm0
        LoadSS(c, 0, R32(0x83ED78u));  // 0025B5E8 movss xmm0, dword ptr [0x0083ED78]
        W32(c.edi + 0xF0u, c.xmm[0].u[0]);  // 0025B5F0 movss [edi+0xF0], xmm0
        W32(c.edi + 0xF4u, c.xmm[0].u[0]);  // 0025B5F8 movss [edi+0xF4], xmm0
        W32(c.edi + 0xF8u, c.xmm[0].u[0]);  // 0025B600 movss [edi+0xF8], xmm0
        W32(c.edi + 0x134u, 0x2080u);  // 0025B608 mov dword ptr [edi+0x134], 0x2080
        c.ebx = R32(c.ebx + 0x224u);  // 0025B612 mov ebx, [ebx+0x224]
        c.eax = 0x2u;  // 0025B618 mov eax, 0x02
        W32(c.edi + 0x1A0u, c.ebx);  // 0025B61D mov [edi+0x1A0], ebx
        W32(c.edi + 0x340u, c.eax);  // 0025B623 mov [edi+0x340], eax
        W32(c.edi + 0x344u, c.eax);  // 0025B629 mov [edi+0x344], eax
        W32(c.edi + 0x350u, 0x1869Fu);  // 0025B62F mov dword ptr [edi+0x350], 0x1869F
        W32(c.edi + 0x29Cu, 0x1u);  // 0025B639 mov dword ptr [edi+0x29C], 0x01
    }
    c.xmm[0] = X86Xmm{};  // 0025B643 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0025B646 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0025B64C movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0025B652 movss xmm3, dword ptr [esp+0x14]
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 0025B658 movss [edi+0x20], xmm1
    W32(c.edi + 0x24u, c.xmm[2].u[0]);  // 0025B65D movss [edi+0x24], xmm2
    W32(c.edi + 0x28u, c.xmm[3].u[0]);  // 0025B662 movss [edi+0x28], xmm3
    W32(c.edi + 0x14u, c.esi);  // 0025B667 mov [edi+0x14], esi
    W32(c.edi + 0x18u, c.esi);  // 0025B66A mov [edi+0x18], esi
    W32(c.edi + 0x1Cu, c.esi);  // 0025B66D mov [edi+0x1C], esi
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 0025B670 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0025B675 movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 0025B67A movss [edi+0x2C], xmm0
    W32(c.edi + 0x140u, c.xmm[1].u[0]);  // 0025B67F movss [edi+0x140], xmm1
    W32(c.edi + 0x144u, c.xmm[2].u[0]);  // 0025B687 movss [edi+0x144], xmm2
    W32(c.edi + 0x148u, c.xmm[3].u[0]);  // 0025B68F movss [edi+0x148], xmm3
    CallAt(c, 0x002D7FE0, 0x0025B69C);  // 0025B697 call 0x002D7FE0
    c.edi = Pop(c);  // 0025B69C pop edi
    c.esi = Pop(c);  // 0025B69D pop esi
    c.ebx = Pop(c);  // 0025B69E pop ebx
    c.esp = c.esp + 0xCu;  // 0025B69F add esp, 0x0C
    return Ret(c);  // 0025B6A2 ret
}

// G_VehiclePopOut (0025BA30): the player (argument) popped out of the vehicle it uses ("G_VehiclePopOut: Popout
// disabled" unless flag 0x100000): unlinked, moved to the vehicle's tag_player or tag_popout (by flag 0x400000), and
// linked to it; an error when the tag is missing or the link fails
void G_VehiclePopOut(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 0025BA30 sub esp, 0x40
    Push(c, c.ebp);  // 0025BA33 push ebp
    c.ebp = R32(c.esp + 0x48u);  // 0025BA34 mov ebp, [esp+0x48]
    Push(c, c.edi);  // 0025BA38 push edi
    c.edi = R32(c.ebp + 0x23Cu);  // 0025BA39 mov edi, [ebp+0x23C]
    Push(c, 0x839FB0u);  // 0025BA3F push 0x839FB0
    Push(c, 0x1u);  // 0025BA44 push 0x01
    CallAt(c, 0x002938F0, 0x0025BA4B);  // 0025BA46 call 0x002938F0
    c.eax = R32(c.edi + 0xC0u);  // 0025BA4B mov eax, [edi+0xC0]
    c.esp = c.esp + 0x8u;  // 0025BA51 add esp, 0x08
    if ((c.eax & 0x100000u) == 0) goto loc_0025BB56;  // 0025BA59 jz 0x0025BB56
    c.edx = R32(c.ebp + 0x1A0u);  // 0025BA5F mov edx, [ebp+0x1A0]
    if (c.edx == 0) goto loc_0025BB56;  // 0025BA67 jz 0x0025BB56
    Push(c, c.ebx);  // 0025BA6D push ebx
    c.ecx = c.edx;  // 0025BA6E mov ecx, edx
    Push(c, c.esi);  // 0025BA70 push esi
    c.ecx = c.ecx & 0xFFFu;  // 0025BA71 and ecx, 0xFFF
    c.esi = 0u;  // 0025BA77 xor esi, esi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0025BA96;  // 0025BA7F jnl 0x0025BA96
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);  // 0025BA81 mov ebx, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0025BA88 shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_0025BA96;  // 0025BA8D jnz 0x0025BA96
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 0025BA8F mov esi, [ecx*8+0x97A968]
loc_0025BA96:
    c.ecx = R32(c.esi + 0x1A0u);  // 0025BA96 mov ecx, [esi+0x1A0]
    if (c.ecx == 0) goto loc_0025BB54;  // 0025BA9E jz 0x0025BB54
    if ((R32(c.esi + 0x134u) & 0x200000u) != 0) goto loc_0025BB54;  // 0025BAAE jnz 0x0025BB54
    if ((c.eax & 0x400000u) != 0) {  // 0025BAB9 jz 0x0025BAD9
        c.eax = c.eax & 0xFFBFFFFFu;  // 0025BABB and eax, 0xFFBFFFFF
        W32(c.edi + 0xC0u, c.eax);  // 0025BAC0 mov [edi+0xC0], eax
        c.eax = R32(c.esi + 0x248u);  // 0025BAC6 mov eax, [esi+0x248]
        c.ebx = R32(c.eax + 0x2B0u);  // 0025BACC mov ebx, [eax+0x2B0]
        c.edi = 0x838A54u;  // 0025BAD2 mov edi, 0x838A54
        goto loc_0025BAF5;  // 0025BAD7 jmp 0x0025BAF5
    }
    c.eax = c.eax | 0x400000u;  // 0025BAD9 or eax, 0x400000
    W32(c.edi + 0xC0u, c.eax);  // 0025BADE mov [edi+0xC0], eax
    c.ecx = R32(c.esi + 0x248u);  // 0025BAE4 mov ecx, [esi+0x248]
    c.ebx = R32(c.ecx + 0x2B8u);  // 0025BAEA mov ebx, [ecx+0x2B8]
    c.edi = 0x839FD4u;  // 0025BAF0 mov edi, 0x839FD4
loc_0025BAF5:
    if (int32_t(c.ebx) < 0) {  // 0025BAF7 jnl 0x0025BB09
        Push(c, c.edi);  // 0025BAF9 push edi
        Push(c, 0x839F70u);  // 0025BAFA push 0x839F70
        Push(c, 0x1u);  // 0025BAFF push 0x01
        CallAt(c, 0x002938F0, 0x0025BB06);  // 0025BB01 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 0025BB06 add esp, 0x0C
    }
    c.eax = c.ebp;  // 0025BB09 mov eax, ebp
    CallAt(c, 0x002B7900, 0x0025BB10);  // 0025BB0B call 0x002B7900
    c.edx = c.esp + 0x10u;  // 0025BB10 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0025BB14 push edx
    Push(c, c.ebx);  // 0025BB15 push ebx
    Push(c, c.esi);  // 0025BB16 push esi
    CallAt(c, 0x002E3780, 0x0025BB1C);  // 0025BB17 call 0x002E3780
    c.ecx = c.esp + 0x4Cu;  // 0025BB1C lea ecx, [esp+0x4C]
    c.eax = c.ebp;  // 0025BB20 mov eax, ebp
    CallAt(c, 0x0024EEC0, 0x0025BB27);  // 0025BB22 call 0x0024EEC0
    Push(c, 0x82EEC0u);  // 0025BB27 push 0x82EEC0
    Push(c, 0x82EEC0u);  // 0025BB2C push 0x82EEC0
    Push(c, c.esi);  // 0025BB31 push esi
    SetLow8(c.eax, 0u);  // 0025BB32 xor al, al
    c.ecx = c.edi;  // 0025BB34 mov ecx, edi
    c.edx = c.ebp;  // 0025BB36 mov edx, ebp
    CallAt(c, 0x002E44B0, 0x0025BB3D);  // 0025BB38 call 0x002E44B0
    c.esp = c.esp + 0x18u;  // 0025BB3D add esp, 0x18
    if (c.eax != 0) goto loc_0025BB54;  // 0025BB42 jnz 0x0025BB54
    Push(c, c.edi);  // 0025BB44 push edi
    Push(c, 0x839F3Cu);  // 0025BB45 push 0x839F3C
    Push(c, 0x1u);  // 0025BB4A push 0x01
    CallAt(c, 0x002938F0, 0x0025BB51);  // 0025BB4C call 0x002938F0
    c.esp = c.esp + 0xCu;  // 0025BB51 add esp, 0x0C
loc_0025BB54:
    c.esi = Pop(c);  // 0025BB54 pop esi
    c.ebx = Pop(c);  // 0025BB55 pop ebx
loc_0025BB56:
    c.edi = Pop(c);  // 0025BB56 pop edi
    c.ebp = Pop(c);  // 0025BB57 pop ebp
    c.esp = c.esp + 0x40u;  // 0025BB58 add esp, 0x40
    return Ret(c);  // 0025BB5B ret
}

// G_GetAnimRootDelta (0025C850): AnimTree_GetRootDelta of the animation record (low word of the argument) in the
// tree (high word) of 0x95F524
void G_GetAnimRootDelta(X86Context& c) {
    c.eax = R32(0x95F524u);  // 0025C850 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 0025C855 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 0025C858 mov ecx, [esp+0x04]
    c.eax = R32(c.edx);  // 0025C85C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 0025C85E shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 0025C863 jb 0x0025C867
        c.ecx = 0u;  // 0025C865 xor ecx, ecx
    }
    c.eax = R32(c.esp + 0x8u);  // 0025C867 mov eax, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 0025C86B mov edx, [edx+0x04]
    Push(c, c.eax);  // 0025C86E push eax
    c.eax = uint32_t(R16(c.esp + 0x8u));  // 0025C86F movzx eax, word ptr [esp+0x08]
    c.ecx = c.ecx + c.ecx * 2;  // 0025C874 lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4;  // 0025C877 lea ecx, [edx+ecx*4]
    CallAt(c, 0x002E6650, 0x0025C87F);  // 0025C87A call 0x002E6650
    c.ecx = Pop(c);  // 0025C87F pop ecx
    return Ret(c);  // 0025C880 ret
}

// G_GetAnimRootDeltaBetween (0025C890): AnimTree_GetRootDeltaBetween of the animation record and two times
void G_GetAnimRootDeltaBetween(X86Context& c) {
    c.eax = R32(0x95F524u);  // 0025C890 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 0025C895 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 0025C898 mov ecx, [esp+0x04]
    c.eax = R32(c.edx);  // 0025C89C mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 0025C89E shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 0025C8A3 jb 0x0025C8A7
        c.ecx = 0u;  // 0025C8A5 xor ecx, ecx
    }
    c.eax = R32(c.esp + 0xCu);  // 0025C8A7 mov eax, [esp+0x0C]
    c.edx = R32(c.edx + 0x4u);  // 0025C8AB mov edx, [edx+0x04]
    Push(c, c.eax);  // 0025C8AE push eax
    c.eax = R32(c.esp + 0xCu);  // 0025C8AF mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0025C8B3 push eax
    c.eax = uint32_t(R16(c.esp + 0xCu));  // 0025C8B4 movzx eax, word ptr [esp+0x0C]
    c.ecx = c.ecx + c.ecx * 2;  // 0025C8B9 lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4;  // 0025C8BC lea ecx, [edx+ecx*4]
    CallAt(c, 0x002E6710, 0x0025C8C4);  // 0025C8BF call 0x002E6710
    c.esp = c.esp + 0x8u;  // 0025C8C4 add esp, 0x08
    return Ret(c);  // 0025C8C7 ret
}

// G_GetFlashTagMatrix (0025CED0): the world matrix of an entity's flash tag, or of its origin and angles when it has
// none (in: EAX, ECX)
void G_GetFlashTagMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;  // 0025CED0 sub esp, 0x4C
    Push(c, c.ebx);  // 0025CED3 push ebx
    c.ebx = R32(c.esp + 0x54u);  // 0025CED4 mov ebx, [esp+0x54]
    Push(c, c.esi);  // 0025CED8 push esi
    c.esi = c.eax;  // 0025CED9 mov esi, eax
    ua = c.esi; ub = 0x2u;
    Push(c, c.edi);  // 0025CEDE push edi
    c.edi = c.ecx;  // 0025CEDF mov edi, ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025CFF0;  // 0025CEE1 jnl 0x0025CFF0
    if ((uint32_t(R8(0x98EBD0u)) & 0x1u) == 0) {  // 0025CEEE jnz 0x0025CF1B
        c.eax = R32(0x98EBD0u);  // 0025CEF0 mov eax, [0x0098EBD0]
        c.eax = c.eax | 0x1u;  // 0025CEF5 or eax, 0x01
        c.edx = 0x8389C0u;  // 0025CEF8 mov edx, 0x8389C0
        W32(0x98EBD0u, c.eax);  // 0025CEFD mov [0x0098EBD0], eax
        CallAt(c, 0x00292FE0, 0x0025CF07);  // 0025CF02 call 0x00292FE0
        c.edx = 0x8389A4u;  // 0025CF07 mov edx, 0x8389A4
        W32(0x98AD5Cu, c.eax);  // 0025CF0C mov [0x0098AD5C], eax
        CallAt(c, 0x00292FE0, 0x0025CF16);  // 0025CF11 call 0x00292FE0
        W32(0x98AD60u, c.eax);  // 0025CF16 mov [0x0098AD60], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 0025CF1B mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025CFF0;  // 0025CF23 jz 0x0025CFF0
    c.esi = R32(c.esi * 4 + 0x98AD5Cu);  // 0025CF29 mov esi, [esi*4+0x98AD5C]
    CallAt(c, 0x0023AEA0, 0x0025CF35);  // 0025CF30 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025CFF0;  // 0025CF37 jl 0x0025CFF0
    c.ecx = c.esp + 0x18u;  // 0025CF3D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0025CF41 push ecx
    Push(c, c.eax);  // 0025CF42 push eax
    Push(c, c.edi);  // 0025CF43 push edi
    CallAt(c, 0x002E3780, 0x0025CF49);  // 0025CF44 call 0x002E3780
    LoadSS(c, 0, R32(c.edi + 0x154u));  // 0025CF49 movss xmm0, dword ptr [edi+0x154]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x94u));  // 0025CF51 addss xmm0, [edi+0x94]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025CF59 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x158u));  // 0025CF5F movss xmm0, dword ptr [edi+0x158]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025CF67 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.edi + 0x150u));  // 0025CF6D movss xmm0, dword ptr [edi+0x150]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x98u));  // 0025CF75 addss xmm0, [edi+0x98]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x90u));  // 0025CF7D addss xmm0, [edi+0x90]
    c.esp = c.esp + 0xCu;  // 0025CF85 add esp, 0x0C
    c.edx = c.esp + 0xCu;  // 0025CF88 lea edx, [esp+0x0C]
    Push(c, c.ebx);  // 0025CF8C push ebx
    c.esi = c.ebx + 0x18u;  // 0025CF8D lea esi, [ebx+0x18]
    c.edi = c.ebx + 0xCu;  // 0025CF90 lea edi, [ebx+0x0C]
    Push(c, c.edx);  // 0025CF93 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025CF94 movss [esp+0x14], xmm0
    CallAt(c, 0x002A2AF0, 0x0025CF9F);  // 0025CF9A call 0x002A2AF0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0025CF9F movss xmm0, dword ptr [esp+0x20]
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);  // 0025CFA5 movss [ebx+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0025CFAA movss xmm0, dword ptr [esp+0x24]
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);  // 0025CFB0 movss [ebx+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0025CFB5 movss xmm0, dword ptr [esp+0x28]
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);  // 0025CFBB movss [ebx+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0025CFC0 movss xmm0, dword ptr [esp+0x50]
    c.esp = c.esp + 0x8u;  // 0025CFC6 add esp, 0x08
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);  // 0025CFC9 movss [ebx+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0025CFCE movss xmm0, dword ptr [esp+0x4C]
    c.edi = Pop(c);  // 0025CFD4 pop edi
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);  // 0025CFD5 movss [ebx+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0025CFDA movss xmm0, dword ptr [esp+0x4C]
    c.esi = Pop(c);  // 0025CFE0 pop esi
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 0025CFE1 movss [ebx+0x2C], xmm0
    c.eax = 0x1u;  // 0025CFE6 mov eax, 0x01
    c.ebx = Pop(c);  // 0025CFEB pop ebx
    c.esp = c.esp + 0x4Cu;  // 0025CFEC add esp, 0x4C
    return Ret(c);  // 0025CFEF ret
loc_0025CFF0:
    c.edi = Pop(c);  // 0025CFF0 pop edi
    c.esi = Pop(c);  // 0025CFF1 pop esi
    c.eax = 0u;  // 0025CFF2 xor eax, eax
    c.ebx = Pop(c);  // 0025CFF4 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0025CFF5 add esp, 0x4C
    return Ret(c);  // 0025CFF8 ret
}

// G_ClipToEntity1 (0025D010): SV_ClipToEntity with ecx, eax and 1
void G_ClipToEntity1(X86Context& c) {
    Push(c, 0x1u);  // 0025D010 push 0x01
    Push(c, c.eax);  // 0025D012 push eax
    Push(c, c.ecx);  // 0025D013 push ecx
    CallAt(c, 0x002E8270, 0x0025D019);  // 0025D014 call 0x002E8270
    c.esp = c.esp + 0xCu;  // 0025D019 add esp, 0x0C
    return Ret(c);  // 0025D01C ret
}

// G_ClipToEntity0 (0025D020): SV_ClipToEntity with ecx, eax and 0
void G_ClipToEntity0(X86Context& c) {
    Push(c, 0x0u);  // 0025D020 push 0x00
    Push(c, c.eax);  // 0025D022 push eax
    Push(c, c.ecx);  // 0025D023 push ecx
    CallAt(c, 0x002E8270, 0x0025D029);  // 0025D024 call 0x002E8270
    c.esp = c.esp + 0xCu;  // 0025D029 add esp, 0x0C
    return Ret(c);  // 0025D02C ret
}

// G_EntitySightTrace (0025D030): SV_EntitySightTrace with the arguments, edx, eax and 1
void G_EntitySightTrace(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 0025D030 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 0025D034 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0025D035 mov ebx, [esp+0x0C]
    Push(c, 0x1u);  // 0025D039 push 0x01
    Push(c, c.eax);  // 0025D03B push eax
    c.eax = R32(c.esp + 0x10u);  // 0025D03C mov eax, [esp+0x10]
    Push(c, c.ecx);  // 0025D040 push ecx
    Push(c, c.edx);  // 0025D041 push edx
    Push(c, c.eax);  // 0025D042 push eax
    CallAt(c, 0x002E75D0, 0x0025D048);  // 0025D043 call 0x002E75D0
    c.esp = c.esp + 0x14u;  // 0025D048 add esp, 0x14
    c.ebx = Pop(c);  // 0025D04B pop ebx
    return Ret(c);  // 0025D04C ret
}

// G_AddEvent (002A80B0)
// queues an event and its parameter (their low bytes): on the client's player state (+0x23c; 4 entries at +0xc8
// and +0xd8 by the sequence +0xc4) or on the entity itself (bytes at +0xb4 and +0xb8 by the sequence +0xb0); the
// event's time (+0x1a8) is the level time
void G_AddEvent(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x23Cu);  // 002A80B0 mov ecx, [eax+0x23C]
    ua = c.ecx;
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 002A80B8 mov dl, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 002A80BC push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 002A80BD mov bl, byte ptr [esp+0x08]
    if (ua != 0) {  // 002A80C1 jz 0x002A8114
        Push(c, c.esi);  // 002A80C3 push esi
        Push(c, c.edi);  // 002A80C4 push edi
        c.edi = R32(c.ecx + 0xC4u);  // 002A80C5 mov edi, [ecx+0xC4]
        c.esi = (c.ebx & 0xFF);  // 002A80CB movzx esi, bl
        c.edi = c.edi & 0x3u;  // 002A80CE and edi, 0x03
        W32(c.ecx + c.edi * 4 + 0xC8u, c.esi);  // 002A80D1 mov [ecx+edi*4+0xC8], esi
        c.ecx = R32(c.eax + 0x23Cu);  // 002A80D8 mov ecx, [eax+0x23C]
        c.esi = R32(c.ecx + 0xC4u);  // 002A80DE mov esi, [ecx+0xC4]
        c.edx = (c.edx & 0xFF);  // 002A80E4 movzx edx, dl
        c.esi = c.esi & 0x3u;  // 002A80E7 and esi, 0x03
        W32(c.ecx + c.esi * 4 + 0xD8u, c.edx);  // 002A80EA mov [ecx+esi*4+0xD8], edx
        c.ecx = R32(c.eax + 0x23Cu);  // 002A80F1 mov ecx, [eax+0x23C]
        c.edx = R32(c.ecx + 0xC4u);  // 002A80F7 mov edx, [ecx+0xC4]
        c.edx = c.edx + 1u;  // 002A80FD inc edx
        c.edi = Pop(c);  // 002A80FE pop edi
        W32(c.ecx + 0xC4u, c.edx);  // 002A80FF mov [ecx+0xC4], edx
        c.ecx = R32(0x98540Cu);  // 002A8105 mov ecx, [0x0098540C]
        c.esi = Pop(c);  // 002A810B pop esi
        W32(c.eax + 0x1A8u, c.ecx);  // 002A810C mov [eax+0x1A8], ecx
        c.ebx = Pop(c);  // 002A8112 pop ebx
        return Ret(c);  // 002A8113 ret
    }
    c.ecx = R32(c.eax + 0xB0u);  // 002A8114 mov ecx, [eax+0xB0]
    c.ecx = c.ecx & 0x3u;  // 002A811A and ecx, 0x03
    W8(c.ecx + c.eax * 1 + 0xB4u, uint8_t((c.ebx & 0xFF)));  // 002A811D mov byte ptr [ecx+eax*1+0xB4], bl
    c.ecx = R32(c.eax + 0xB0u);  // 002A8124 mov ecx, [eax+0xB0]
    c.ecx = c.ecx & 0x3u;  // 002A812A and ecx, 0x03
    W8(c.ecx + c.eax * 1 + 0xB8u, uint8_t((c.edx & 0xFF)));  // 002A812D mov byte ptr [ecx+eax*1+0xB8], dl
    W32(c.eax + 0xB0u, R32(c.eax + 0xB0u) + 1u);  // 002A8134 inc [eax+0xB0]
    c.edx = R32(0x98540Cu);  // 002A813A mov edx, [0x0098540C]
    W32(c.eax + 0x1A8u, c.edx);  // 002A8140 mov [eax+0x1A8], edx
    c.ebx = Pop(c);  // 002A8146 pop ebx
    return Ret(c);  // 002A8147 ret
}

// G_IsLinkedTo (002A8150): 1 when the entity's link (+0x3CC) points at the argument, else 0 (in: EAX)
void G_IsLinkedTo(X86Context& c) {
    c.eax = R32(c.eax + 0x3CCu);  // 002A8150 mov eax, [eax+0x3CC]
    if (c.eax == 0) goto loc_002A8168;  // 002A8158 jz 0x002A8168
    c.ecx = R32(c.eax);  // 002A815A mov ecx, [eax]
    if (c.ecx != R32(c.esp + 0x4u)) goto loc_002A8168;  // 002A8160 jnz 0x002A8168
    c.eax = 0x1u;  // 002A8162 mov eax, 0x01
    return Ret(c);  // 002A8167 ret
loc_002A8168:
    c.eax = 0u;  // 002A8168 xor eax, eax
    return Ret(c);  // 002A816A ret
}

// Res_ClearBody (002A8170): the 0x63 words at eax+4 cleared (in: EAX)
void Res_ClearBody(X86Context& c) {
    Push(c, c.edi);  // 002A8170 push edi
    c.edi = c.eax;  // 002A8171 mov edi, eax
    c.edi = c.edi + 0x4u;  // 002A8173 add edi, 0x04
    c.ecx = 0x63u;  // 002A8176 mov ecx, 0x63
    c.eax = 0u;  // 002A817B xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 002A817D rep stosd
    c.edi = Pop(c);  // 002A817F pop edi
    return Ret(c);  // 002A8180 ret
}

// G_CopySoundParams (002A8200): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A copied from ecx to eax
// (in: ECX, EAX)
void G_CopySoundParams(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 002A8200 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 002A8203 mov [eax+0x10], edx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x18u)));  // 002A8206 mov dx, word ptr [ecx+0x18]
    W16(c.eax + 0x18u, uint16_t((c.edx & 0xFFFF)));  // 002A820A mov word ptr [eax+0x18], dx
    c.edx = R32(c.ecx + 0x14u);  // 002A820E mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 002A8211 mov [eax+0x14], edx
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x1Au)));  // 002A8214 mov cx, word ptr [ecx+0x1A]
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));  // 002A8218 mov word ptr [eax+0x1A], cx
    return Ret(c);  // 002A821C ret
}

// G_SetSoundParam18ForSlot (002A8220): the +0x18 float of slot ecx in the current table (0x928588) set from xmm0
// (in: ECX, XMM0)
void G_SetSoundParam18ForSlot(X86Context& c) {
    c.eax = R32(0x928588u);  // 002A8220 mov eax, [0x00928588]
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));  // 002A8225 movzx eax, word ptr [eax+ecx*2+0x18]
    c.edx = c.eax + c.eax * 2;  // 002A822A lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002A822D shl edx, 0x04
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);  // 002A8230 movss [edx+0x965D18], xmm0
    return Ret(c);  // 002A8238 ret
}

// G_ClearSoundParams (002A8240): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A of eax cleared (in: EAX)
void G_ClearSoundParams(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002A8240 xorps xmm0, xmm0
    c.ecx = 0u;  // 002A8243 xor ecx, ecx
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002A8245 movss [eax+0x10], xmm0
    W16(c.eax + 0x18u, uint16_t((c.ecx & 0xFFFF)));  // 002A824A mov word ptr [eax+0x18], cx
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002A824E movss [eax+0x14], xmm0
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));  // 002A8253 mov word ptr [eax+0x1A], cx
    return Ret(c);  // 002A8257 ret
}

// G_EmptyUnused_2A8280 (002A8280): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8280(X86Context& c) {
    return Ret(c);  // 002A8280 ret
}

// G_GetSoundParam14Reg (002A82E0): the +0x14 float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam14Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 002A82E0 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002A82E8 jz 0x002A82FC
        c.eax = (c.eax & 0xFFFF);  // 002A82EA movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 002A82ED lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 002A82F0 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 002A82F3 movss xmm0, dword ptr [edx+0x965D14]
        return Ret(c);  // 002A82FB ret
    }
    c.xmm[0] = X86Xmm{};  // 002A82FC xorps xmm0, xmm0
    return Ret(c);  // 002A82FF ret
}

// G_GetSoundParam00Reg (002A8300): the first float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam00Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 002A8300 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002A8308 jz 0x002A831C
        c.eax = (c.eax & 0xFFFF);  // 002A830A movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 002A830D lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 002A8310 shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D00u));  // 002A8313 movss xmm0, dword ptr [edx+0x965D00]
        return Ret(c);  // 002A831B ret
    }
    c.xmm[0] = X86Xmm{};  // 002A831C xorps xmm0, xmm0
    return Ret(c);  // 002A831F ret
}

// G_SetEntityInList (002B7500)
// puts the entity's number (+0x224) in the list of 0x00960074 (on: once, marked by flag 0x200000 at +0x2a4; not
// added past 32 though marked) or takes it out (off: the last number moves into its place; the mark stays)
void G_SetEntityInList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if ((c.edx & 0xFF) == 0) goto loc_002B753A;  // 002B7502 jz 0x002B753A
    c.eax = R32(c.ecx + 0x2A4u);  // 002B7504 mov eax, [ecx+0x2A4]
    if ((c.eax & 0x200000u) != 0) goto loc_002B753A;  // 002B750F jnz 0x002B753A
    c.eax = c.eax | 0x200000u;  // 002B7511 or eax, 0x200000
    W32(c.ecx + 0x2A4u, c.eax);  // 002B7516 mov [ecx+0x2A4], eax
    c.eax = R32(0x960070u);  // 002B751C mov eax, [0x00960070]
    ua = c.eax; ub = 0x20u;
    c.ecx = R32(c.ecx + 0x224u);  // 002B7524 mov ecx, [ecx+0x224]
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B758E;  // 002B752A jnl 0x002B758E
    W32(c.eax * 4 + 0x960074u, c.ecx);  // 002B752C mov [eax*4+0x960074], ecx
    W32(0x960070u, R32(0x960070u) + 1u);  // 002B7533 inc [0x00960070]
    return Ret(c);  // 002B7539 ret
loc_002B753A:
    if ((R32(c.ecx + 0x2A4u) & 0x200000u) == 0) goto loc_002B758E;  // 002B7544 jz 0x002B758E
    if ((c.edx & 0xFF) != 0) goto loc_002B758E;  // 002B7548 jnz 0x002B758E
    Push(c, c.esi);  // 002B754A push esi
    c.esi = R32(c.ecx + 0x224u);  // 002B754B mov esi, [ecx+0x224]
    c.ecx = R32(0x960070u);  // 002B7551 mov ecx, [0x00960070]
    c.eax = 0u;  // 002B7557 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_002B758D;  // 002B755B jle 0x002B758D
    // 002B755D lea ecx, [ecx] (filler)
loc_002B7560:
    if (R32(c.eax * 4 + 0x960074u) == c.esi) {  // 002B7567 jnz 0x002B757F
        if (c.ecx != 0) {  // 002B756B jz 0x002B7574
            c.ecx = c.ecx - 1u;  // 002B756D dec ecx
            W32(0x960070u, c.ecx);  // 002B756E mov [0x00960070], ecx
        }
        ua = c.eax; ub = c.ecx;
        c.edx = R32(c.ecx * 4 + 0x960074u);  // 002B7576 mov edx, [ecx*4+0x960074]
        if (ua != ub) goto loc_002B7586;  // 002B757D jnz 0x002B7586
    }
    c.eax = c.eax + 1u;  // 002B757F inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002B7560;  // 002B7582 jl 0x002B7560
    c.esi = Pop(c);  // 002B7584 pop esi
    return Ret(c);  // 002B7585 ret
loc_002B7586:
    W32(c.eax * 4 + 0x960074u, c.edx);  // 002B7586 mov [eax*4+0x960074], edx
loc_002B758D:
    c.esi = Pop(c);  // 002B758D pop esi
loc_002B758E:
    return Ret(c);  // 002B758E ret
}

// G_GetBoneParent (002B7590): DObj_GetBoneParent of the entity's DObj and bone eax (in: ECX)
void G_GetBoneParent(X86Context& c) {
    c.edx = R32(c.ecx + 0x22Cu);  // 002B7590 mov edx, [ecx+0x22C]
    Push(c, c.eax);  // 002B7596 push eax
    Push(c, c.edx);  // 002B7597 push edx
    CallAt(c, 0x0023A2A0, 0x002B759D);  // 002B7598 call 0x0023A2A0
    return Ret(c);  // 002B759D ret
}

// G_RunNotifyCallbacks (002B75A0): the entity's notify callbacks run when it has any (+0x234) (ret 4) (in: EAX)
void G_RunNotifyCallbacks(X86Context& c) {
    c.ecx = R32(c.eax + 0x234u);  // 002B75A0 mov ecx, [eax+0x234]
    if (c.ecx != 0) {  // 002B75A8 jz 0x002B75B6
        Push(c, c.edx);  // 002B75AA push edx
        c.edx = R32(c.esp + 0x8u);  // 002B75AB mov edx, [esp+0x08]
        Push(c, c.edx);  // 002B75AF push edx
        Push(c, c.eax);  // 002B75B0 push eax
        CallAt(c, 0x002B6DE0, 0x002B75B6);  // 002B75B1 call 0x002B6DE0
    }
    return Ret(c, 0x4);  // 002B75B6 ret 0x04
}

// G_SetAngle (002B7640)
// the entity's angles the same way: angle trajectory (+0x44) and current angles (+0x150)
void G_SetAngle(X86Context& c) {
    c.edx = R32(c.ecx);  // 002B7640 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002B7642 xorps xmm0, xmm0
    W32(c.eax + 0x44u, c.edx);  // 002B7645 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7648 mov edx, [ecx+0x04]
    W32(c.eax + 0x48u, c.edx);  // 002B764B mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x8u);  // 002B764E mov edx, [ecx+0x08]
    W32(c.eax + 0x4Cu, c.edx);  // 002B7651 mov [eax+0x4C], edx
    c.edx = 0u;  // 002B7654 xor edx, edx
    W32(c.eax + 0x38u, c.edx);  // 002B7656 mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002B7659 mov [eax+0x3C], edx
    W32(c.eax + 0x40u, c.edx);  // 002B765C mov [eax+0x40], edx
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002B765F movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002B7664 movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002B7669 movss [eax+0x50], xmm0
    c.edx = R32(c.ecx);  // 002B766E mov edx, [ecx]
    W32(c.eax + 0x150u, c.edx);  // 002B7670 mov [eax+0x150], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7676 mov edx, [ecx+0x04]
    W32(c.eax + 0x154u, c.edx);  // 002B7679 mov [eax+0x154], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002B767F mov ecx, [ecx+0x08]
    W32(c.eax + 0x158u, c.ecx);  // 002B7682 mov [eax+0x158], ecx
    return Ret(c);  // 002B7688 ret
}

// G_SetAngle_002B7690 (002B7690)
// the entity's angles the same way: angle trajectory (+0x44) and current angles (+0x150)
void G_SetAngle_002B7690(X86Context& c) {
    c.edx = R32(c.ecx);  // 002B7690 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002B7692 xorps xmm0, xmm0
    W32(c.eax + 0x44u, c.edx);  // 002B7695 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7698 mov edx, [ecx+0x04]
    W32(c.eax + 0x48u, c.edx);  // 002B769B mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x8u);  // 002B769E mov edx, [ecx+0x08]
    W32(c.eax + 0x4Cu, c.edx);  // 002B76A1 mov [eax+0x4C], edx
    c.edx = 0u;  // 002B76A4 xor edx, edx
    W32(c.eax + 0x38u, c.edx);  // 002B76A6 mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002B76A9 mov [eax+0x3C], edx
    W32(c.eax + 0x40u, c.edx);  // 002B76AC mov [eax+0x40], edx
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002B76AF movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002B76B4 movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002B76B9 movss [eax+0x50], xmm0
    c.edx = R32(c.ecx);  // 002B76BE mov edx, [ecx]
    W32(c.eax + 0x150u, c.edx);  // 002B76C0 mov [eax+0x150], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B76C6 mov edx, [ecx+0x04]
    W32(c.eax + 0x154u, c.edx);  // 002B76C9 mov [eax+0x154], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002B76CF mov ecx, [ecx+0x08]
    W32(c.eax + 0x158u, c.ecx);  // 002B76D2 mov [eax+0x158], ecx
    return Ret(c);  // 002B76D8 ret
}

// G_SetOrigin (002B76E0)
// the entity's origin: its position trajectory (+0x20) stopped there, and its current origin (+0x140). Two copies of
// the same function exist in the game.
void G_SetOrigin(X86Context& c) {
    c.edx = R32(c.ecx);  // 002B76E0 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002B76E2 xorps xmm0, xmm0
    W32(c.eax + 0x20u, c.edx);  // 002B76E5 mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B76E8 mov edx, [ecx+0x04]
    W32(c.eax + 0x24u, c.edx);  // 002B76EB mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002B76EE mov edx, [ecx+0x08]
    W32(c.eax + 0x28u, c.edx);  // 002B76F1 mov [eax+0x28], edx
    c.edx = 0u;  // 002B76F4 xor edx, edx
    W32(c.eax + 0x14u, c.edx);  // 002B76F6 mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.edx);  // 002B76F9 mov [eax+0x18], edx
    W32(c.eax + 0x1Cu, c.edx);  // 002B76FC mov [eax+0x1C], edx
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002B76FF movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002B7704 movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002B7709 movss [eax+0x2C], xmm0
    c.edx = R32(c.ecx);  // 002B770E mov edx, [ecx]
    W32(c.eax + 0x140u, c.edx);  // 002B7710 mov [eax+0x140], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7716 mov edx, [ecx+0x04]
    W32(c.eax + 0x144u, c.edx);  // 002B7719 mov [eax+0x144], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002B771F mov ecx, [ecx+0x08]
    W32(c.eax + 0x148u, c.ecx);  // 002B7722 mov [eax+0x148], ecx
    return Ret(c);  // 002B7728 ret
}

// G_SetOrigin_002B7730 (002B7730)
// the entity's origin: its position trajectory (+0x20) stopped there, and its current origin (+0x140). Two copies of
// the same function exist in the game.
void G_SetOrigin_002B7730(X86Context& c) {
    c.edx = R32(c.ecx);  // 002B7730 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002B7732 xorps xmm0, xmm0
    W32(c.eax + 0x20u, c.edx);  // 002B7735 mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7738 mov edx, [ecx+0x04]
    W32(c.eax + 0x24u, c.edx);  // 002B773B mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002B773E mov edx, [ecx+0x08]
    W32(c.eax + 0x28u, c.edx);  // 002B7741 mov [eax+0x28], edx
    c.edx = 0u;  // 002B7744 xor edx, edx
    W32(c.eax + 0x14u, c.edx);  // 002B7746 mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.edx);  // 002B7749 mov [eax+0x18], edx
    W32(c.eax + 0x1Cu, c.edx);  // 002B774C mov [eax+0x1C], edx
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002B774F movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002B7754 movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002B7759 movss [eax+0x2C], xmm0
    c.edx = R32(c.ecx);  // 002B775E mov edx, [ecx]
    W32(c.eax + 0x140u, c.edx);  // 002B7760 mov [eax+0x140], edx
    c.edx = R32(c.ecx + 0x4u);  // 002B7766 mov edx, [ecx+0x04]
    W32(c.eax + 0x144u, c.edx);  // 002B7769 mov [eax+0x144], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002B776F mov ecx, [ecx+0x08]
    W32(c.eax + 0x148u, c.ecx);  // 002B7772 mov [eax+0x148], ecx
    return Ret(c);  // 002B7778 ret
}

// G_EntUnlink (002B7900): an entity unlinked from the one it is linked to and its link freed (in: EAX)
void G_EntUnlink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002B7900 push esi
    c.esi = R32(c.eax + 0x3CCu);  // 002B7901 mov esi, [eax+0x3CC]
    c.edx = 0u;  // 002B7907 xor edx, edx
    if (c.esi == c.edx) goto loc_002B7A26;  // 002B790B jz 0x002B7A26
    c.ecx = R32(c.eax + 0x140u);  // 002B7911 mov ecx, [eax+0x140]
    c.xmm[0] = X86Xmm{};  // 002B7917 xorps xmm0, xmm0
    W32(c.eax + 0x20u, c.ecx);  // 002B791A mov [eax+0x20], ecx
    c.ecx = R32(c.eax + 0x144u);  // 002B791D mov ecx, [eax+0x144]
    W32(c.eax + 0x24u, c.ecx);  // 002B7923 mov [eax+0x24], ecx
    c.ecx = R32(c.eax + 0x148u);  // 002B7926 mov ecx, [eax+0x148]
    W32(c.eax + 0x28u, c.ecx);  // 002B792C mov [eax+0x28], ecx
    W32(c.eax + 0x14u, c.edx);  // 002B792F mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.edx);  // 002B7932 mov [eax+0x18], edx
    W32(c.eax + 0x1Cu, c.edx);  // 002B7935 mov [eax+0x1C], edx
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002B7938 movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002B793D movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002B7942 movss [eax+0x2C], xmm0
    c.ecx = R32(c.eax + 0x140u);  // 002B7947 mov ecx, [eax+0x140]
    W32(c.eax + 0x140u, c.ecx);  // 002B794D mov [eax+0x140], ecx
    c.ecx = R32(c.eax + 0x144u);  // 002B7953 mov ecx, [eax+0x144]
    W32(c.eax + 0x144u, c.ecx);  // 002B7959 mov [eax+0x144], ecx
    c.ecx = R32(c.eax + 0x148u);  // 002B795F mov ecx, [eax+0x148]
    W32(c.eax + 0x148u, c.ecx);  // 002B7965 mov [eax+0x148], ecx
    c.ecx = R32(c.eax + 0x150u);  // 002B796B mov ecx, [eax+0x150]
    W32(c.eax + 0x44u, c.ecx);  // 002B7971 mov [eax+0x44], ecx
    c.ecx = R32(c.eax + 0x154u);  // 002B7974 mov ecx, [eax+0x154]
    W32(c.eax + 0x48u, c.ecx);  // 002B797A mov [eax+0x48], ecx
    c.ecx = R32(c.eax + 0x158u);  // 002B797D mov ecx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.ecx);  // 002B7983 mov [eax+0x4C], ecx
    W32(c.eax + 0x38u, c.edx);  // 002B7986 mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002B7989 mov [eax+0x3C], edx
    W32(c.eax + 0x40u, c.edx);  // 002B798C mov [eax+0x40], edx
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002B798F movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002B7994 movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002B7999 movss [eax+0x50], xmm0
    c.ecx = R32(c.eax + 0x150u);  // 002B799E mov ecx, [eax+0x150]
    W32(c.eax + 0x150u, c.ecx);  // 002B79A4 mov [eax+0x150], ecx
    c.ecx = R32(c.eax + 0x154u);  // 002B79AA mov ecx, [eax+0x154]
    W32(c.eax + 0x154u, c.ecx);  // 002B79B0 mov [eax+0x154], ecx
    c.ecx = R32(c.eax + 0x158u);  // 002B79B6 mov ecx, [eax+0x158]
    Push(c, c.ebx);  // 002B79BC push ebx
    W32(c.eax + 0x158u, c.ecx);  // 002B79BD mov [eax+0x158], ecx
    c.ebx = R32(c.esi);  // 002B79C3 mov ebx, [esi]
    c.ecx = R32(c.ebx + 0x3D0u);  // 002B79C5 mov ecx, [ebx+0x3D0]
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);  // 002B79CD push edi
    if (ua == ub) goto loc_002B79F1;  // 002B79CE jz 0x002B79F1
loc_002B79D0:
    c.edi = c.ecx;  // 002B79D0 mov edi, ecx
    c.ecx = R32(c.ecx + 0x3CCu);  // 002B79D2 mov ecx, [ecx+0x3CC]
    c.ecx = R32(c.ecx + 0x4u);  // 002B79D8 mov ecx, [ecx+0x04]
    if (c.ecx != c.eax) goto loc_002B79D0;  // 002B79DD jnz 0x002B79D0
    if (c.edi == c.edx) goto loc_002B79F1;  // 002B79E1 jz 0x002B79F1
    c.ecx = R32(c.edi + 0x3CCu);  // 002B79E3 mov ecx, [edi+0x3CC]
    c.edi = R32(c.esi + 0x4u);  // 002B79E9 mov edi, [esi+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 002B79EC mov [ecx+0x04], edi
    goto loc_002B79FA;  // 002B79EF jmp 0x002B79FA
loc_002B79F1:
    c.ecx = R32(c.esi + 0x4u);  // 002B79F1 mov ecx, [esi+0x04]
    W32(c.ebx + 0x3D0u, c.ecx);  // 002B79F4 mov [ebx+0x3D0], ecx
loc_002B79FA:
    if (R32(c.eax + 0x23Cu) == c.edx) goto loc_002B7A12;  // 002B7A00 jz 0x002B7A12
    c.ebx = R32(c.ebx + 0x248u);  // 002B7A02 mov ebx, [ebx+0x248]
    if (c.ebx == c.edx) goto loc_002B7A12;  // 002B7A0A jz 0x002B7A12
    W8(c.ebx + 0x238u, uint8_t((c.edx & 0xFF)));  // 002B7A0C mov byte ptr [ebx+0x238], dl
loc_002B7A12:
    c.ecx = R32(0x95F598u);  // 002B7A12 mov ecx, [0x0095F598]
    Push(c, c.esi);  // 002B7A18 push esi
    W32(c.eax + 0x3CCu, c.edx);  // 002B7A19 mov [eax+0x3CC], edx
    CallAt(c, 0x00044910, 0x002B7A24);  // 002B7A1F call 0x00044910
    c.edi = Pop(c);  // 002B7A24 pop edi
    c.ebx = Pop(c);  // 002B7A25 pop ebx
loc_002B7A26:
    c.esi = Pop(c);  // 002B7A26 pop esi
    return Ret(c);  // 002B7A27 ret
}

// G_EntGetTagIndex (002B8420): (EAX entity, ESI tag name): DObj_GetTagIndex on the entity's DObj (+0x22c), -1
// without one.
void G_EntGetTagIndex(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);  // 002B8420 mov eax, [eax+0x22C]
    if (c.eax != 0) {  // 002B8428 jz 0x002B842F
        return Jump(c, 0x0023AEA0);  // 002B842A jmp 0x0023AEA0
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B842F or eax, 0xFFFFFFFF
    return Ret(c);  // 002B8432 ret
}

// G_GetEntAnimTree (002C9780)
// an entity's anim tree (+0x254); an actor's (type 0xb) is its actor's entity's (+0x240 -> +0), made the first time.
// Two copies of the same function exist in the game.
void G_GetEntAnimTree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = uint32_t(R8(c.eax));  // 002C9780 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 002C9783 sub ecx, 0x0B
    if (ua == ub) {  // 002C9786 jnz 0x002C97B6
        Push(c, c.esi);  // 002C9788 push esi
        c.esi = R32(c.eax + 0x240u);  // 002C9789 mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 002C978F mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 002C9791 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 002C9799 jnz 0x002C97B3
            c.ecx = R32(0x987A90u);  // 002C979B mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 002C97A1 push ecx
            Push(c, c.eax);  // 002C97A2 push eax
            CallAt(c, 0x002C4A00, 0x002C97A8);  // 002C97A3 call 0x002C4A00
            c.edx = R32(c.esi);  // 002C97A8 mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 002C97AA add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 002C97AD mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 002C97B3 mov eax, [esi]
        c.esi = Pop(c);  // 002C97B5 pop esi
    }
    c.eax = R32(c.eax + 0x254u);  // 002C97B6 mov eax, [eax+0x254]
    return Ret(c);  // 002C97BC ret
}

// G_ModelIndex (002C97C0): the configstring index of the name eax in the model range (G_FindConfigstringIndex 0xA0,
// 0x40)
void G_ModelIndex(X86Context& c) {
    Push(c, c.ebx);  // 002C97C0 push ebx
    Push(c, 0x0u);  // 002C97C1 push 0x00
    Push(c, 0x1u);  // 002C97C3 push 0x01
    Push(c, 0xA0u);  // 002C97C5 push 0xA0
    Push(c, c.eax);  // 002C97CA push eax
    c.ebx = 0x40u;  // 002C97CB mov ebx, 0x40
    CallAt(c, 0x002C39A0, 0x002C97D5);  // 002C97D0 call 0x002C39A0
    c.esp = c.esp + 0x10u;  // 002C97D5 add esp, 0x10
    c.ebx = Pop(c);  // 002C97D8 pop ebx
    return Ret(c);  // 002C97D9 ret
}

// G_SoundIndex (002C97E0): the configstring index of the name eax in the sound range (G_FindConfigstringIndex 0x230,
// 2)
void G_SoundIndex(X86Context& c) {
    Push(c, c.ebx);  // 002C97E0 push ebx
    Push(c, 0x0u);  // 002C97E1 push 0x00
    Push(c, 0x1u);  // 002C97E3 push 0x01
    Push(c, 0x230u);  // 002C97E5 push 0x230
    Push(c, c.eax);  // 002C97EA push eax
    c.ebx = 0x2u;  // 002C97EB mov ebx, 0x02
    CallAt(c, 0x002C39A0, 0x002C97F5);  // 002C97F0 call 0x002C39A0
    c.esp = c.esp + 0x10u;  // 002C97F5 add esp, 0x10
    c.ebx = Pop(c);  // 002C97F8 pop ebx
    return Ret(c);  // 002C97F9 ret
}

// G_ShaderIndex (002C9800): the configstring index of the name ecx in the shader range (G_FindConfigstringIndex
// 0xE0, 0x50)
void G_ShaderIndex(X86Context& c) {
    c.eax = R32(0x986018u);  // 002C9800 mov eax, [0x00986018]
    Push(c, c.ebx);  // 002C9805 push ebx
    Push(c, 0x832878u);  // 002C9806 push 0x832878
    Push(c, c.eax);  // 002C980B push eax
    Push(c, 0xE0u);  // 002C980C push 0xE0
    Push(c, c.ecx);  // 002C9811 push ecx
    c.ebx = 0x50u;  // 002C9812 mov ebx, 0x50
    CallAt(c, 0x002C39A0, 0x002C981C);  // 002C9817 call 0x002C39A0
    c.esp = c.esp + 0x10u;  // 002C981C add esp, 0x10
    c.ebx = Pop(c);  // 002C981F pop ebx
    return Ret(c);  // 002C9820 ret
}

// G_EffectIndex (002C9830): the configstring index of the name ecx in the effect range (G_FindConfigstringIndex
// 0x2D3, 0x100)
void G_EffectIndex(X86Context& c) {
    c.eax = R32(0x986018u);  // 002C9830 mov eax, [0x00986018]
    Push(c, c.ebx);  // 002C9835 push ebx
    Push(c, 0x832880u);  // 002C9836 push 0x832880
    Push(c, c.eax);  // 002C983B push eax
    Push(c, 0x2D3u);  // 002C983C push 0x2D3
    Push(c, c.ecx);  // 002C9841 push ecx
    c.ebx = 0x100u;  // 002C9842 mov ebx, 0x100
    CallAt(c, 0x002C39A0, 0x002C984C);  // 002C9847 call 0x002C39A0
    c.esp = c.esp + 0x10u;  // 002C984C add esp, 0x10
    c.ebx = Pop(c);  // 002C984F pop ebx
    return Ret(c);  // 002C9850 ret
}

// G_LocStringIndex (002C9860): the configstring index of the name eax in the localized string range
// (G_FindConfigstringIndex 0x293, 0x40), 0 for an empty name (in: EAX)
void G_LocStringIndex(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 002C9863 jnz 0x002C9868
        c.eax = 0u;  // 002C9865 xor eax, eax
        return Ret(c);  // 002C9867 ret
    }
    Push(c, c.ebx);  // 002C9868 push ebx
    Push(c, 0x832888u);  // 002C9869 push 0x832888
    Push(c, 0x1u);  // 002C986E push 0x01
    Push(c, 0x293u);  // 002C9870 push 0x293
    Push(c, c.eax);  // 002C9875 push eax
    c.ebx = 0x40u;  // 002C9876 mov ebx, 0x40
    CallAt(c, 0x002C39A0, 0x002C9880);  // 002C987B call 0x002C39A0
    c.esp = c.esp + 0x10u;  // 002C9880 add esp, 0x10
    c.ebx = Pop(c);  // 002C9883 pop ebx
    return Ret(c);  // 002C9884 ret
}

// G_ClearCheckpoint (002CDBC0): the checkpoint data cleared: script strings, cvars, lists and vectors (in: ECX, EDI)
void G_ClearCheckpoint(X86Context& c) {
    Push(c, c.ecx);  // 002CDBC0 push ecx
    c.xmm[0] = X86Xmm{};  // 002CDBC1 xorps xmm0, xmm0
    Push(c, c.ebx);  // 002CDBC4 push ebx
    c.ebx = 0u;  // 002CDBC5 xor ebx, ebx
    Push(c, c.ebp);  // 002CDBC7 push ebp
    Push(c, c.esi);  // 002CDBC8 push esi
    c.ecx = c.edi + 0x558u;  // 002CDBC9 lea ecx, [edi+0x558]
    W8(c.edi + 0x390u, uint8_t((c.ebx & 0xFF)));  // 002CDBCF mov byte ptr [edi+0x390], bl
    W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 002CDBD5 mov byte ptr [edi], bl
    W32(c.edi + 0x554u, c.ebx);  // 002CDBD7 mov [edi+0x554], ebx
    W32(c.edi + 0x34Cu, c.xmm[0].u[0]);  // 002CDBDD movss [edi+0x34C], xmm0
    W32(c.edi + 0x594u, c.ebx);  // 002CDBE5 mov [edi+0x594], ebx
    CallAt(c, 0x0011D660, 0x002CDBF0);  // 002CDBEB call 0x0011D660
    c.ebp = 0x1u;  // 002CDBF0 mov ebp, 0x01
    Push(c, c.ebp);  // 002CDBF5 push ebp
    Push(c, 0x82E098u);  // 002CDBF6 push 0x82E098
    Push(c, 0x8353B8u);  // 002CDBFB push 0x8353B8
    CallAt(c, 0x0029C030, 0x002CDC05);  // 002CDC00 call 0x0029C030
    W32(c.edi + 0x4u, c.ebx);  // 002CDC05 mov [edi+0x04], ebx
    c.eax = 0u;  // 002CDC08 xor eax, eax
    c.ecx = c.edi + 0x20u;  // 002CDC0A lea ecx, [edi+0x20]
    W32(c.ecx, c.eax);  // 002CDC0D mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 002CDC0F mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 002CDC12 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 002CDC15 mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, c.eax);  // 002CDC18 mov [ecx+0x10], eax
    W32(c.ecx + 0x14u, c.eax);  // 002CDC1B mov [ecx+0x14], eax
    c.edx = 0u;  // 002CDC1E xor edx, edx
    c.eax = c.edi + 0x38u;  // 002CDC20 lea eax, [edi+0x38]
    W32(c.eax, c.edx);  // 002CDC23 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 002CDC25 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 002CDC28 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 002CDC2B mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edx);  // 002CDC2E mov [eax+0x10], edx
    c.esp = c.esp + 0xCu;  // 002CDC31 add esp, 0x0C
    c.esi = c.edi + 0x570u;  // 002CDC34 lea esi, [edi+0x570]
    W32(c.eax + 0x14u, c.edx);  // 002CDC3A mov [eax+0x14], edx
    CallAt(c, 0x00015810, 0x002CDC42);  // 002CDC3D call 0x00015810
    c.ecx = R32(c.edi + 0x574u);  // 002CDC42 mov ecx, [edi+0x574]
    Push(c, 0x9u);  // 002CDC48 push 0x09
    c.edx = c.edi + 0x57Cu;  // 002CDC4A lea edx, [edi+0x57C]
    c.eax = c.esp + 0x10u;  // 002CDC50 lea eax, [esp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 002CDC54 mov [esp+0x10], ecx
    CallAt(c, 0x000209C0, 0x002CDC5D);  // 002CDC58 call 0x000209C0
    c.esi = c.edi + 0x354u;  // 002CDC5D lea esi, [edi+0x354]
    W32(c.edi + 0x58Cu, c.ebp);  // 002CDC63 mov [edi+0x58C], ebp
    W32(c.edi + 0x590u, c.ebp);  // 002CDC69 mov [edi+0x590], ebp
    CallAt(c, 0x00015810, 0x002CDC74);  // 002CDC6F call 0x00015810
    c.edx = R32(c.edi + 0x358u);  // 002CDC74 mov edx, [edi+0x358]
    W32(c.esp + 0xCu, c.edx);  // 002CDC7A mov [esp+0x0C], edx
    Push(c, 0x9u);  // 002CDC7E push 0x09
    c.edx = c.edi + 0x360u;  // 002CDC80 lea edx, [edi+0x360]
    c.eax = c.esp + 0x10u;  // 002CDC86 lea eax, [esp+0x10]
    CallAt(c, 0x000209C0, 0x002CDC8F);  // 002CDC8A call 0x000209C0
    c.esi = Pop(c);  // 002CDC8F pop esi
    W32(c.edi + 0x370u, c.ebp);  // 002CDC90 mov [edi+0x370], ebp
    W32(c.edi + 0x374u, c.ebp);  // 002CDC96 mov [edi+0x374], ebp
    c.ebp = Pop(c);  // 002CDC9C pop ebp
    c.ebx = Pop(c);  // 002CDC9D pop ebx
    c.ecx = Pop(c);  // 002CDC9E pop ecx
    return Ret(c);  // 002CDC9F ret
}

// G_SpawnEntitiesFromString (002EE4D0): the level's entities spawned: worldspawn, vehicle nodes and the rest
void G_SpawnEntitiesFromString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002EE4D0 push ebx
    Push(c, c.ebp);  // 002EE4D1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002EE4D2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002EE4D6 push esi
    c.eax = c.ebp + 0x4u;  // 002EE4D7 lea eax, [ebp+0x04]
    Push(c, c.edi);  // 002EE4DA push edi
    c.ebx = 0u;  // 002EE4DB xor ebx, ebx
    W32(c.esp + 0x14u, c.eax);  // 002EE4DD mov [esp+0x14], eax
loc_002EE4E1:
    c.ecx = R32(c.esp + 0x14u);  // 002EE4E1 mov ecx, [esp+0x14]
    c.esi = R32(c.ecx);  // 002EE4E5 mov esi, [ecx]
    if (c.esi == 0) goto loc_002EE533;  // 002EE4E9 jz 0x002EE533
    c.eax = R32(c.esi + 0xCu);  // 002EE4EB mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 002EE4F0 jz 0x002EE4F7
        CallAt(c, 0x002C5E30, 0x002EE4F7);  // 002EE4F2 call 0x002C5E30
    }
    c.eax = R32(c.esi + 0x10u);  // 002EE4F7 mov eax, [esi+0x10]
    c.edi = 0u;  // 002EE4FA xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EE512;  // 002EE4FE jbe 0x002EE512
loc_002EE500:
    Push(c, c.ebx);  // 002EE500 push ebx
    c.ecx = c.edi;  // 002EE501 mov ecx, edi
    c.edx = c.ebp;  // 002EE503 mov edx, ebp
    CallAt(c, 0x002EDF30, 0x002EE50A);  // 002EE505 call 0x002EDF30
    c.eax = R32(c.esi + 0x10u);  // 002EE50A mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 002EE50D inc edi
    if (c.edi < c.eax) goto loc_002EE500;  // 002EE510 jb 0x002EE500
loc_002EE512:
    c.eax = R32(c.esi + 0x28u);  // 002EE512 mov eax, [esi+0x28]
    c.edi = 0u;  // 002EE515 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EE533;  // 002EE519 jbe 0x002EE533
    goto loc_002EE520;  // 002EE51B jmp 0x002EE520
loc_002EE520:
    c.edx = c.edi;  // 002EE520 mov edx, edi
    c.ecx = c.ebx;  // 002EE522 mov ecx, ebx
    c.eax = c.ebp;  // 002EE524 mov eax, ebp
    CallAt(c, 0x002B89F0, 0x002EE52B);  // 002EE526 call 0x002B89F0
    c.eax = R32(c.esi + 0x28u);  // 002EE52B mov eax, [esi+0x28]
    c.edi = c.edi + 1u;  // 002EE52E inc edi
    if (c.edi < c.eax) goto loc_002EE520;  // 002EE531 jb 0x002EE520
loc_002EE533:
    c.ecx = R32(c.esp + 0x14u);  // 002EE533 mov ecx, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002EE537 inc ebx
    c.ecx = c.ecx + 0x4u;  // 002EE538 add ecx, 0x04
    ua = c.ebx; ub = 0x63u;
    W32(c.esp + 0x14u, c.ecx);  // 002EE53E mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002EE4E1;  // 002EE542 jl 0x002EE4E1
    c.edi = Pop(c);  // 002EE544 pop edi
    c.esi = Pop(c);  // 002EE545 pop esi
    c.ebp = Pop(c);  // 002EE546 pop ebp
    c.ebx = Pop(c);  // 002EE547 pop ebx
    return Ret(c, 0x4);  // 002EE548 ret 0x04
}

// BroFuncs_Clear (002F4FF0)
// BroFuncs_Clear: the BRO script function table (0x927170, 0x34 {hash, function} pairs) zeroed and its count
// (0x92716c) too. eax and ecx 0, as the game's rep stosd leaves them
void BroFuncs_Clear(X86Context& c) {
    Push(c, c.edi);  // 002F4FF0 push edi
    c.ecx = 0x68u;  // 002F4FF1 mov ecx, 0x68
    c.eax = 0u;  // 002F4FF6 xor eax, eax
    c.edi = 0x927170u;  // 002F4FF8 mov edi, 0x927170
    x86_rep_stos(c, kernel::g_base, 4);  // 002F4FFD rep stosd
    W32(0x92716Cu, 0x0u);  // 002F4FFF mov dword ptr [0x0092716C], 0x00
    c.edi = Pop(c);  // 002F5009 pop edi
    return Ret(c);  // 002F500A ret
}

// Ent_SetRefEntityByte (002FD490)
// Ent_SetRefEntityByte (handle, value): the byte at +0xee of the entity's render entity (CG_GetEntityRefEntity,
// entity in esi) set
void Ent_SetRefEntityByte(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FD490 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD494 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD496 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FD4CE;  // 002FD4A0 jnl 0x002FD4CE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD4A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FD4A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD4CE;  // 002FD4AE jnz 0x002FD4CE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD4B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD4CE;  // 002FD4B9 jz 0x002FD4CE
    Push(c, c.esi);  // 002FD4BB push esi
    c.esi = c.eax;  // 002FD4BC mov esi, eax
    CallAt(c, 0x002BE200, 0x002FD4C3);  // 002FD4BE call 0x002BE200
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 002FD4C3 mov cl, byte ptr [esp+0x0C]
    W8(c.eax + 0xEEu, uint8_t((c.ecx & 0xFF)));  // 002FD4C7 mov byte ptr [eax+0xEE], cl
    c.esi = Pop(c);  // 002FD4CD pop esi
loc_002FD4CE:
    return Ret(c);  // 002FD4CE ret
}

// G_EntityCallPathObject (002FDB70)
// G_EntityCallPathObject (handle, a, b): the entity's object at +0x234, made on first use (0x3c bytes from the small
// heap at 0x95f568, built by 0x2adfe0), called by 0x2b6ea0 with a and b; al 0 for a stale handle
void G_EntityCallPathObject(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FDB70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FDB74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FDB76 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FDB80 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FDBDF;  // 002FDB81 jnl 0x002FDBDF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FDB83 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FDB8A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FDBDF;  // 002FDB8F jnz 0x002FDBDF
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FDB91 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FDBDF;  // 002FDB9A jz 0x002FDBDF
    c.eax = R32(c.esi + 0x234u);  // 002FDB9C mov eax, [esi+0x234]
    if (c.eax != 0) goto loc_002FDBC8;  // 002FDBA4 jnz 0x002FDBC8
    c.ecx = R32(0x95F568u);  // 002FDBA6 mov ecx, [0x0095F568]
    Push(c, 0x0u);  // 002FDBAC push 0x00
    Push(c, 0x3Cu);  // 002FDBAE push 0x3C
    CallAt(c, 0x00044850, 0x002FDBB5);  // 002FDBB0 call 0x00044850
    if (c.eax != 0) {  // 002FDBB7 jz 0x002FDBC0
        CallAt(c, 0x002ADFE0, 0x002FDBBE);  // 002FDBB9 call 0x002ADFE0
        goto loc_002FDBC2;  // 002FDBBE jmp 0x002FDBC2
    }
    c.eax = 0u;  // 002FDBC0 xor eax, eax
loc_002FDBC2:
    W32(c.esi + 0x234u, c.eax);  // 002FDBC2 mov [esi+0x234], eax
loc_002FDBC8:
    c.eax = R32(c.esp + 0x10u);  // 002FDBC8 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 002FDBCC mov ecx, [esp+0x0C]
    Push(c, c.eax);  // 002FDBD0 push eax
    c.eax = R32(c.esi + 0x234u);  // 002FDBD1 mov eax, [esi+0x234]
    Push(c, c.ecx);  // 002FDBD7 push ecx
    CallAt(c, 0x002B6EA0, 0x002FDBDD);  // 002FDBD8 call 0x002B6EA0
    c.esi = Pop(c);  // 002FDBDD pop esi
    return Ret(c);  // 002FDBDE ret
loc_002FDBDF:
    SetLow8(c.eax, 0u);  // 002FDBDF xor al, al
    c.esi = Pop(c);  // 002FDBE1 pop esi
    return Ret(c);  // 002FDBE2 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00015C50) { decomp::exact::HudElem_SetWord(ctx); }
DECOMP_FUNC(00015C90) { decomp::exact::HudElem_SetWord_00015C90(ctx); }
DECOMP_FUNC(00015CD0) { decomp::exact::HudElem_SetWord_00015CD0(ctx); }
DECOMP_FUNC(00015D10) { decomp::exact::HudElem_SetWord_00015D10(ctx); }
DECOMP_FUNC(00015D50) { decomp::exact::HudElem_SetFloat(ctx); }
DECOMP_FUNC(00015D90) { decomp::exact::HudElem_SetFloat_00015D90(ctx); }
DECOMP_FUNC(00015DD0) { decomp::exact::HudElem_SetByte(ctx); }
DECOMP_FUNC(00204EC0) { decomp::exact::G_StartEntityAnimBlend(ctx); }
DECOMP_FUNC(00248AC0) { decomp::exact::G_DPrintfDiscard(ctx); }
DECOMP_FUNC(00248B20) { decomp::exact::G_EmptyUnused_248B20(ctx); }
DECOMP_FUNC(00248B30) { decomp::exact::G_EmptyUnused_248B30(ctx); }
DECOMP_FUNC(00248B40) { decomp::exact::G_GetFrameStamp(ctx); }
DECOMP_FUNC(00248B90) { decomp::exact::G_ClearTrajectory(ctx); }
DECOMP_FUNC(00248BC0) { decomp::exact::G_EmptyUnused_248BC0(ctx); }
DECOMP_FUNC(00248BD0) { decomp::exact::G_EmptyUnused_248BD0(ctx); }
DECOMP_FUNC(00248BE0) { decomp::exact::G_EmptyUnused_248BE0(ctx); }
DECOMP_FUNC(00248BF0) { decomp::exact::G_EmptyUnused_248BF0(ctx); }
DECOMP_FUNC(00248C00) { decomp::exact::G_EmptyUnused_248C00(ctx); }
DECOMP_FUNC(00248E50) { decomp::exact::G_SetDamageState5(ctx); }
DECOMP_FUNC(00248E70) { decomp::exact::G_EmptyUnused_248E70(ctx); }
DECOMP_FUNC(00248E80) { decomp::exact::G_EmptyUnused_248E80(ctx); }
DECOMP_FUNC(00248E90) { decomp::exact::G_EmptyUnused_248E90(ctx); }
DECOMP_FUNC(00248EA0) { decomp::exact::G_ClearVec6(ctx); }
DECOMP_FUNC(00248EE0) { decomp::exact::G_GetTouchTypeFlag(ctx); }
DECOMP_FUNC(00249160) { decomp::exact::G_ParseSpawnVarsField(ctx); }
DECOMP_FUNC(00249B30) { decomp::exact::G_GetSoundParam14(ctx); }
DECOMP_FUNC(00249B60) { decomp::exact::G_GetSoundParam00(ctx); }
DECOMP_FUNC(00249B90) { decomp::exact::G_SetSpawnVarsFromList(ctx); }
DECOMP_FUNC(00249CD0) { decomp::exact::G_SpawnVector(ctx); }
DECOMP_FUNC(00249D40) { decomp::exact::G_SpawnInt(ctx); }
DECOMP_FUNC(00249DA0) { decomp::exact::G_SpawnFloat(ctx); }
DECOMP_FUNC(00249FD0) { decomp::exact::G_ParseTeamField(ctx); }
DECOMP_FUNC(0024A040) { decomp::exact::G_EmptyUnused_24A040(ctx); }
DECOMP_FUNC(00258BD0) { decomp::exact::G_SetEntityAnimState(ctx); }
DECOMP_FUNC(00258CC0) { decomp::exact::G_TeleportAndLink(ctx); }
DECOMP_FUNC(00258FD0) { decomp::exact::G_PlayerLeanOffset(ctx); }
DECOMP_FUNC(0025A810) { decomp::exact::G_VehicleGetScriptTagOrigin(ctx); }
DECOMP_FUNC(0025B4D0) { decomp::exact::G_DObjAdvanceAnimsUntilDone(ctx); }
DECOMP_FUNC(0025B530) { decomp::exact::G_UpdatePlayerHeadEnt(ctx); }
DECOMP_FUNC(0025BA30) { decomp::exact::G_VehiclePopOut(ctx); }
DECOMP_FUNC(0025C850) { decomp::exact::G_GetAnimRootDelta(ctx); }
DECOMP_FUNC(0025C890) { decomp::exact::G_GetAnimRootDeltaBetween(ctx); }
DECOMP_FUNC(0025CED0) { decomp::exact::G_GetFlashTagMatrix(ctx); }
DECOMP_FUNC(0025D010) { decomp::exact::G_ClipToEntity1(ctx); }
DECOMP_FUNC(0025D020) { decomp::exact::G_ClipToEntity0(ctx); }
DECOMP_FUNC(0025D030) { decomp::exact::G_EntitySightTrace(ctx); }
DECOMP_FUNC(002A80B0) { decomp::exact::G_AddEvent(ctx); }
DECOMP_FUNC(002A8150) { decomp::exact::G_IsLinkedTo(ctx); }
DECOMP_FUNC(002A8170) { decomp::exact::Res_ClearBody(ctx); }
DECOMP_FUNC(002A8200) { decomp::exact::G_CopySoundParams(ctx); }
DECOMP_FUNC(002A8220) { decomp::exact::G_SetSoundParam18ForSlot(ctx); }
DECOMP_FUNC(002A8240) { decomp::exact::G_ClearSoundParams(ctx); }
DECOMP_FUNC(002A8280) { decomp::exact::G_EmptyUnused_2A8280(ctx); }
DECOMP_FUNC(002A82E0) { decomp::exact::G_GetSoundParam14Reg(ctx); }
DECOMP_FUNC(002A8300) { decomp::exact::G_GetSoundParam00Reg(ctx); }
DECOMP_FUNC(002B7500) { decomp::exact::G_SetEntityInList(ctx); }
DECOMP_FUNC(002B7590) { decomp::exact::G_GetBoneParent(ctx); }
DECOMP_FUNC(002B75A0) { decomp::exact::G_RunNotifyCallbacks(ctx); }
DECOMP_FUNC(002B7640) { decomp::exact::G_SetAngle(ctx); }
DECOMP_FUNC(002B7690) { decomp::exact::G_SetAngle_002B7690(ctx); }
DECOMP_FUNC(002B76E0) { decomp::exact::G_SetOrigin(ctx); }
DECOMP_FUNC(002B7730) { decomp::exact::G_SetOrigin_002B7730(ctx); }
DECOMP_FUNC(002B7900) { decomp::exact::G_EntUnlink(ctx); }
DECOMP_FUNC(002B8420) { decomp::exact::G_EntGetTagIndex(ctx); }
DECOMP_FUNC(002C9780) { decomp::exact::G_GetEntAnimTree(ctx); }
DECOMP_FUNC(002C97C0) { decomp::exact::G_ModelIndex(ctx); }
DECOMP_FUNC(002C97E0) { decomp::exact::G_SoundIndex(ctx); }
DECOMP_FUNC(002C9800) { decomp::exact::G_ShaderIndex(ctx); }
DECOMP_FUNC(002C9830) { decomp::exact::G_EffectIndex(ctx); }
DECOMP_FUNC(002C9860) { decomp::exact::G_LocStringIndex(ctx); }
DECOMP_FUNC(002CDBC0) { decomp::exact::G_ClearCheckpoint(ctx); }
DECOMP_FUNC(002EE4D0) { decomp::exact::G_SpawnEntitiesFromString(ctx); }
DECOMP_FUNC(002F4FF0) { decomp::exact::BroFuncs_Clear(ctx); }
DECOMP_FUNC(002FD490) { decomp::exact::Ent_SetRefEntityByte(ctx); }
DECOMP_FUNC(002FDB70) { decomp::exact::G_EntityCallPathObject(ctx); }
