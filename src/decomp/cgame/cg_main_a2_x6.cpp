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

// CG_DrawHudElem (002820F0)
// one script HUD element on screen: its layout (CG_DrawHudElemText), then the label and the value text, its material
// or its clock; an element at sort -777 ([0x0083ebb4]) also turns the loading icon while the game is not paused
void CG_DrawHudElem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = 0x2040u;  // 002820F0 mov eax, 0x2040
    CallAt(c, 0x001F0FB0, 0x002820FA);  // 002820F5 call 0x001F0FB0
    Push(c, c.ebx);  // 002820FA push ebx
    Push(c, c.esi);  // 002820FB push esi
    c.eax = c.esp + 0x48u;  // 002820FC lea eax, [esp+0x48]
    c.esi = c.ecx;  // 00282100 mov esi, ecx
    Push(c, 0x2000u);  // 00282102 push 0x2000
    Push(c, c.eax);  // 00282107 push eax
    c.eax = c.esp + 0x10u;  // 00282108 lea eax, [esp+0x10]
    c.ebx = c.esi;  // 0028210C mov ebx, esi
    CallAt(c, 0x0027F460, 0x00282113);  // 0028210E call 0x0027F460
    c.eax = R32(c.esp + 0x20u);  // 00282113 mov eax, [esp+0x20]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00282117 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00282119 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0028211E jz 0x00282140
        Push(c, c.esi);  // 00282120 push esi
        Push(c, c.eax);  // 00282121 push eax
        c.eax = c.esp + 0x10u;  // 00282122 lea eax, [esp+0x10]
        CallAt(c, 0x00277700, 0x0028212B);  // 00282126 call 0x00277700
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 0028212B movss xmm0, dword ptr [esp+0x10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00282131 addss xmm0, [esp+0x24]
        c.esp = c.esp + 0x8u;  // 00282137 add esp, 0x08
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0028213A movss [esp+0x08], xmm0
    }
    c.eax = R32(c.esi);  // 00282140 mov eax, [esi]
    c.eax = c.eax - 1u;  // 00282142 dec eax
    if (c.eax > 0x8u) goto loc_00282185;  // 00282146 jnbe 0x00282185
    c.ecx = uint32_t(R8(c.eax + 0x2821D4u));  // 00282148 movzx ecx, byte ptr [eax+0x2821D4]
    switch (R32(c.ecx * 4 + 0x2821C8u)) {  // 0028214F jmp [ecx*4+0x2821C8]
    case 0x282156u: goto loc_00282156;
    case 0x28217Cu: goto loc_0028217C;
    case 0x28216Fu: goto loc_0028216F;
    default: return Jump(c, R32(c.ecx * 4 + 0x2821C8u));
    }
loc_00282156:
    c.eax = R32(c.esp + 0x20u);  // 00282156 mov eax, [esp+0x20]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00282185;  // 0028215D jz 0x00282185
    Push(c, c.esi);  // 0028215F push esi
    Push(c, c.eax);  // 00282160 push eax
    c.eax = c.esp + 0x10u;  // 00282161 lea eax, [esp+0x10]
    CallAt(c, 0x00277700, 0x0028216A);  // 00282165 call 0x00277700
    c.esp = c.esp + 0x8u;  // 0028216A add esp, 0x08
    goto loc_00282185;  // 0028216D jmp 0x00282185
loc_0028216F:
    c.ebx = c.esp + 0x8u;  // 0028216F lea ebx, [esp+0x08]
    c.eax = c.esi;  // 00282173 mov eax, esi
    CallAt(c, 0x0027F1F0, 0x0028217A);  // 00282175 call 0x0027F1F0
    goto loc_00282185;  // 0028217A jmp 0x00282185
loc_0028217C:
    c.ebx = c.esp + 0x8u;  // 0028217C lea ebx, [esp+0x08]
    CallAt(c, 0x0027F040, 0x00282185);  // 00282180 call 0x0027F040
loc_00282185:
    Push(c, 0x0u);  // 00282185 push 0x00
    Push(c, 0x82E098u);  // 00282187 push 0x82E098
    Push(c, 0x82CA00u);  // 0028218C push 0x82CA00
    CallAt(c, 0x0029C2D0, 0x00282196);  // 00282191 call 0x0029C2D0
    LoadSS(c, 0, R32(c.esi + 0x6Cu));  // 00282196 movss xmm0, dword ptr [esi+0x6C]
    c.esp = c.esp + 0xCu;  // 0028219B add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = F(0x83EBB4u);
    c.ecx = c.eax;  // 002821A5 mov ecx, eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002821A7 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = Pop(c);  // 002821AB pop esi
    c.ebx = Pop(c);  // 002821AC pop ebx
    if (EvenParity(ua & ub)) goto loc_002821C0;  // 002821AD jp 0x002821C0
    c.eax = R32(c.ecx + 0x20u);  // 002821AF mov eax, [ecx+0x20]
    if (c.eax != 0) goto loc_002821C0;  // 002821B4 jnz 0x002821C0
    Push(c, 0x0u);  // 002821B6 push 0x00
    CallAt(c, 0x002960A0, 0x002821BD);  // 002821B8 call 0x002960A0
    c.esp = c.esp + 0x4u;  // 002821BD add esp, 0x04
loc_002821C0:
    c.esp = c.esp + 0x2040u;  // 002821C0 add esp, 0x2040
    return Ret(c);  // 002821C6 ret
}

// CG_DrawViewDirIcon (002824F0)
// CG_DrawViewDirIcon: while the HUD flags (0x97257C) have 0x1000000 and not 0x2000000, the view direction icon
// (shader 0x975C48) drawn at the view direction's screen position (CG_ProjectViewDirToScreen 0x27FF20) scaled by
// 0x9725D8 and the icon's size (0x9758B8 by 0x9758BC, times 0x83EC84), placed from the screen's centre (0x972B98,
// 0x972B9C less the size, by 0x83EB24) and its corner (0x972B90, 0x972B94)
void CG_DrawViewDirIcon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002824F0 sub esp, 0x10
    c.eax = R32(0x97257Cu);  // 002824F3 mov eax, [0x0097257C]
    ua = c.eax; ub = 0x1000000u;
    LoadSS(c, 0, R32(0x9725D8u));  // 002824FD movss xmm0, dword ptr [0x009725D8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00282505 movss [esp+0x0C], xmm0
    if ((ua & ub) == 0) goto loc_00282617;  // 0028250B jz 0x00282617
    if ((c.eax & 0x2000000u) != 0) goto loc_00282617;  // 00282516 jnz 0x00282617
    Push(c, c.esi);  // 0028251C push esi
    Push(c, c.edi);  // 0028251D push edi
    c.esi = c.esp + 0x8u;  // 0028251E lea esi, [esp+0x08]
    c.edi = c.esp + 0xCu;  // 00282522 lea edi, [esp+0x0C]
    CallAt(c, 0x0027FF20, 0x0028252B);  // 00282526 call 0x0027FF20
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0028252B movss xmm3, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00282531 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 0, R32(0x9758B8u));  // 00282537 movss xmm0, dword ptr [0x009758B8]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 0028253F movss xmm2, dword ptr [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00282545 mulss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00282549 mulss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0028254D movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x9758BCu));  // 00282553 movss xmm1, dword ptr [0x009758BC]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0028255B mulss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0028255F mulss xmm2, xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00282563 movss [esp+0x08], xmm2
    LoadSS(c, 2, R32(0x83EC84u));  // 00282569 movss xmm2, dword ptr [0x0083EC84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00282571 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00282575 mulss xmm1, xmm2
    Push(c, 0x0u);  // 00282579 push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0028257B movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00282581 movss [esp+0x14], xmm1
    CallAt(c, R32(0x92852Cu), 0x0028258D);  // 00282587 call [0x0092852C]
    c.eax = R32(0x975C48u);  // 0028258D mov eax, [0x00975C48]
    c.ecx = R32(c.esp + 0x14u);  // 00282592 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00282596 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EB24u));  // 0028259A movss xmm0, dword ptr [0x0083EB24]
    c.xmm[1].f[0] = float(int32_t(R32(0x972B9Cu)));  // 002825A2 cvtsi2ss xmm1, [0x00972B9C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 002825AA subss xmm1, [esp+0x14]
    c.xmm[2].f[0] = float(int32_t(R32(0x972B94u)));  // 002825B0 cvtsi2ss xmm2, [0x00972B94]
    c.esp = c.esp + 0x4u;  // 002825B8 add esp, 0x04
    Push(c, c.eax);  // 002825BB push eax
    Push(c, 0x3F800000u);  // 002825BC push 0x3F800000
    Push(c, 0x3F800000u);  // 002825C1 push 0x3F800000
    Push(c, 0x0u);  // 002825C6 push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002825C8 mulss xmm1, xmm0
    Push(c, 0x0u);  // 002825CC push 0x00
    Push(c, c.ecx);  // 002825CE push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002825CF addss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 002825D3 addss xmm1, [esp+0x20]
    Push(c, c.edx);  // 002825D9 push edx
    c.esp = c.esp - 0x8u;  // 002825DA sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002825DD movss [esp+0x04], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(0x972B98u)));  // 002825E3 cvtsi2ss xmm1, [0x00972B98]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 002825EB subss xmm1, [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002825F1 mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x972B90u)));  // 002825F5 cvtsi2ss xmm0, [0x00972B90]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002825FD addss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 00282601 addss xmm1, [esp+0x30]
    W32(c.esp, c.xmm[1].u[0]);  // 00282607 movss [esp], xmm1
    CallAt(c, R32(0x928530u), 0x00282612);  // 0028260C call [0x00928530]
    c.esp = c.esp + 0x24u;  // 00282612 add esp, 0x24
    c.edi = Pop(c);  // 00282615 pop edi
    c.esi = Pop(c);  // 00282616 pop esi
loc_00282617:
    c.esp = c.esp + 0x10u;  // 00282617 add esp, 0x10
    return Ret(c);  // 0028261A ret
}

// CG_DrawHudElems (00284B90)
// the client HUD elements in use, sorted (qsort by 0x00275ab0, on the stack as the game's) and drawn in that order.
// eax: as the last call left it (each draw gets the one before's)
void CG_DrawHudElems(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 00284B90 sub esp, 0x40
    Push(c, c.esi);  // 00284B93 push esi
    c.esi = 0u;  // 00284B94 xor esi, esi
    c.eax = 0x94CC88u;  // 00284B96 mov eax, 0x94CC88
    goto loc_00284BA0;  // 00284B9B jmp 0x00284BA0
loc_00284BA0:
    if (R32(c.eax) != 0x0u) {  // 00284BA3 jz 0x00284BAA
        W32(c.esp + c.esi * 4 + 0x4u, c.eax);  // 00284BA5 mov [esp+esi*4+0x04], eax
        c.esi = c.esi + 1u;  // 00284BA9 inc esi
    }
    c.eax = c.eax + 0x7Cu;  // 00284BAA add eax, 0x7C
    if (int32_t(c.eax) < int32_t(0x94D448u)) goto loc_00284BA0;  // 00284BB2 jl 0x00284BA0
    Push(c, 0x275AB0u);  // 00284BB4 push 0x275AB0
    Push(c, 0x4u);  // 00284BB9 push 0x04
    c.eax = c.esp + 0xCu;  // 00284BBB lea eax, [esp+0x0C]
    Push(c, c.esi);  // 00284BBF push esi
    Push(c, c.eax);  // 00284BC0 push eax
    CallAt(c, 0x001EF880, 0x00284BC6);  // 00284BC1 call 0x001EF880
    c.esp = c.esp + 0x10u;  // 00284BC6 add esp, 0x10
    if (c.esi == 0) goto loc_00284BE3;  // 00284BCB jz 0x00284BE3
    Push(c, c.edi);  // 00284BCD push edi
    c.edi = 0u;  // 00284BCE xor edi, edi
    if (int32_t(c.esi) <= 0) goto loc_00284BE2;  // 00284BD2 jle 0x00284BE2
loc_00284BD4:
    c.ecx = R32(c.esp + c.edi * 4 + 0x8u);  // 00284BD4 mov ecx, [esp+edi*4+0x08]
    CallAt(c, 0x002820F0, 0x00284BDD);  // 00284BD8 call 0x002820F0
    c.edi = c.edi + 1u;  // 00284BDD inc edi
    if (int32_t(c.edi) < int32_t(c.esi)) goto loc_00284BD4;  // 00284BE0 jl 0x00284BD4
loc_00284BE2:
    c.edi = Pop(c);  // 00284BE2 pop edi
loc_00284BE3:
    c.esi = Pop(c);  // 00284BE3 pop esi
    c.esp = c.esp + 0x40u;  // 00284BE4 add esp, 0x40
    return Ret(c);  // 00284BE7 ret
}

// CG_RegisterItemVisuals (00285D50)
// an item's models (cg_items 0x949a98, 8 bytes each: registered, world model) registered once; a weapon's (type +0x24
// 1) weapon too
void CG_RegisterItemVisuals(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00285D50 mov eax, [esp+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax * 8 + 0x949A98u)));  // 00285D54 mov cl, byte ptr [eax*8+0x949A98]
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00285D5D push esi
    c.esi = c.eax * 8 + 0x949A98u;  // 00285D5E lea esi, [eax*8+0x949A98]
    if (ua == 0) {  // 00285D65 jnz 0x00285D99
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 00285D67 imul eax, eax, 0x34
        c.eax = c.eax + 0x96BD10u;  // 00285D6A add eax, 0x96BD10
        Push(c, c.edi);  // 00285D6F push edi
        c.edi = c.eax;  // 00285D70 mov edi, eax
        c.edx = R32(c.edi + 0x14u);  // 00285D72 mov edx, [edi+0x14]
        W32(c.esi, 0x0u);  // 00285D75 mov dword ptr [esi], 0x00
        CallAt(c, 0x0023EC30, 0x00285D80);  // 00285D7B call 0x0023EC30
        W32(c.esi + 0x4u, c.eax);  // 00285D80 mov [esi+0x04], eax
        if (R32(c.edi + 0x24u) == 0x1u) {  // 00285D87 jnz 0x00285D95
            c.eax = R32(c.edi + 0x28u);  // 00285D89 mov eax, [edi+0x28]
            Push(c, c.eax);  // 00285D8C push eax
            CallAt(c, 0x002832B0, 0x00285D92);  // 00285D8D call 0x002832B0
            c.esp = c.esp + 0x4u;  // 00285D92 add esp, 0x04
        }
        W8(c.esi, uint8_t(0x1u));  // 00285D95 mov byte ptr [esi], 0x01
        c.edi = Pop(c);  // 00285D98 pop edi
    }
    c.esi = Pop(c);  // 00285D99 pop esi
    return Ret(c);  // 00285D9A ret
}

// CG_RegisterItems (00286290)
// the items named in config string 8 (a hex digit per four items, item 1 first) registered once each: the world model
// (cg_items 0x949a98) and, for a weapon, the weapon. The string is copied to the game's local first.
void CG_RegisterItems(X86Context& c) {
    c.ecx = R32(0x9606D8u);  // 00286290 mov ecx, [0x009606D8]
    c.esp = c.esp - 0x104u;  // 00286296 sub esp, 0x104
    if (c.ecx != 0) {  // 0028629E jz 0x002862A5
        c.ecx = c.ecx + 0x6u;  // 002862A0 add ecx, 0x06
        goto loc_002862A7;  // 002862A3 jmp 0x002862A7
    }
    c.ecx = 0u;  // 002862A5 xor ecx, ecx
loc_002862A7:
    c.edx = c.esp;  // 002862A7 lea edx, [esp]
    // 002862AA lea ebx, [ebx] (filler)
loc_002862B0:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002862B0 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002862B2 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002862B3 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002862B5 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002862B0;  // 002862B8 jnz 0x002862B0
    Push(c, c.ebx);  // 002862BA push ebx
    Push(c, c.esi);  // 002862BB push esi
    Push(c, c.edi);  // 002862BC push edi
    c.ebx = 0x1u;  // 002862BD mov ebx, 0x01
    c.edi = 0x949AA0u;  // 002862C2 mov edi, 0x949AA0
    c.esi = 0x96BD68u;  // 002862C7 mov esi, 0x96BD68
    // 002862CC lea esp, [esp] (filler)
loc_002862D0:
    c.eax = c.ebx;  // 002862D0 mov eax, ebx
    c.eax = c.eax >> 2u;  // 002862D2 shr eax, 0x02
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esp + c.eax * 1 + 0xCu)))));  // 002862D5 movsx eax, byte ptr [esp+eax*1+0x0C]
    if (int32_t(c.eax) <= int32_t(0x39u)) {  // 002862DD jnle 0x002862E4
        c.eax = c.eax - 0x30u;  // 002862DF sub eax, 0x30
        goto loc_002862E7;  // 002862E2 jmp 0x002862E7
    }
    c.eax = c.eax - 0x57u;  // 002862E4 sub eax, 0x57
loc_002862E7:
    c.ecx = c.ebx;  // 002862E7 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002862E9 and ecx, 0x03
    c.edx = 0x1u;  // 002862EC mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002862F1 shl edx, cl
    if ((c.eax & c.edx) == 0) goto loc_00286321;  // 002862F5 jz 0x00286321
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_00286321;  // 002862FA jnz 0x00286321
    c.edx = R32(c.esi - 0x10u);  // 002862FC mov edx, [esi-0x10]
    W32(c.edi, 0x0u);  // 002862FF mov dword ptr [edi], 0x00
    CallAt(c, 0x0023EC30, 0x0028630A);  // 00286305 call 0x0023EC30
    W32(c.edi + 0x4u, c.eax);  // 0028630A mov [edi+0x04], eax
    if (R32(c.esi) == 0x1u) {  // 00286310 jnz 0x0028631E
        c.eax = R32(c.esi + 0x4u);  // 00286312 mov eax, [esi+0x04]
        Push(c, c.eax);  // 00286315 push eax
        CallAt(c, 0x002832B0, 0x0028631B);  // 00286316 call 0x002832B0
        c.esp = c.esp + 0x4u;  // 0028631B add esp, 0x04
    }
    W8(c.edi, uint8_t(0x1u));  // 0028631E mov byte ptr [edi], 0x01
loc_00286321:
    c.esi = c.esi + 0x34u;  // 00286321 add esi, 0x34
    c.ebx = c.ebx + 1u;  // 00286324 inc ebx
    c.edi = c.edi + 0x8u;  // 00286325 add edi, 0x08
    if (int32_t(c.esi) < int32_t(0x96D8D4u)) goto loc_002862D0;  // 0028632E jl 0x002862D0
    c.edi = Pop(c);  // 00286330 pop edi
    c.esi = Pop(c);  // 00286331 pop esi
    c.ebx = Pop(c);  // 00286332 pop ebx
    c.esp = c.esp + 0x104u;  // 00286333 add esp, 0x104
    return Ret(c);  // 00286339 ret
}

// CG_ConfigStringModified (002867A0)
// a config string changed (index in eax): the parts of the client game that read it updated
void CG_ConfigStringModified(X86Context& c) {
    c.esp = c.esp - 0x90u;  // 002867A0 sub esp, 0x90
    Push(c, c.esi);  // 002867A6 push esi
    c.esi = c.eax;  // 002867A7 mov esi, eax
    if (int32_t(c.esi) < 0) goto loc_002867C5;  // 002867AB jl 0x002867C5
    if (int32_t(c.esi) >= int32_t(0x400u)) goto loc_002867C5;  // 002867B3 jnl 0x002867C5
    c.eax = R32(c.esi * 4 + 0x9606B8u);  // 002867B5 mov eax, [esi*4+0x9606B8]
    if (c.eax == 0) goto loc_002867C5;  // 002867BE jz 0x002867C5
    c.eax = c.eax + 0x6u;  // 002867C0 add eax, 0x06
    goto loc_002867C7;  // 002867C3 jmp 0x002867C7
loc_002867C5:
    c.eax = 0u;  // 002867C5 xor eax, eax
loc_002867C7:
    if (c.esi == 0x8u) {  // 002867CA jnz 0x002867D9
        CallAt(c, 0x00286290, 0x002867D1);  // 002867CC call 0x00286290
        c.esi = Pop(c);  // 002867D1 pop esi
        c.esp = c.esp + 0x90u;  // 002867D2 add esp, 0x90
        return Ret(c);  // 002867D8 ret
    }
    if (c.esi == 0x3u) {  // 002867DC jnz 0x002867EB
        CallAt(c, 0x0027AF30, 0x002867E3);  // 002867DE call 0x0027AF30
        c.esi = Pop(c);  // 002867E3 pop esi
        c.esp = c.esp + 0x90u;  // 002867E4 add esp, 0x90
        return Ret(c);  // 002867EA ret
    }
    if (c.esi == 0) {  // 002867ED jnz 0x002867FC
        CallAt(c, 0x0027ADA0, 0x002867F4);  // 002867EF call 0x0027ADA0
        c.esi = Pop(c);  // 002867F4 pop esi
        c.esp = c.esp + 0x90u;  // 002867F5 add esp, 0x90
        return Ret(c);  // 002867FB ret
    }
    if (c.esi == 0x9u) {  // 002867FF jnz 0x0028680E
        CallAt(c, 0x0027AD70, 0x00286806);  // 00286801 call 0x0027AD70
        c.esi = Pop(c);  // 00286806 pop esi
        c.esp = c.esp + 0x90u;  // 00286807 add esp, 0x90
        return Ret(c);  // 0028680D ret
    }
    if (int32_t(c.esi) < int32_t(0x20u)) goto loc_00286846;  // 00286811 jl 0x00286846
    if (int32_t(c.esi) >= int32_t(0xA0u)) goto loc_00286846;  // 00286819 jnl 0x00286846
    c.ecx = R32(0x95F638u);  // 0028681B mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + 0x34u);  // 00286821 mov ecx, [ecx+0x34]
    Push(c, 0x7u);  // 00286824 push 0x07
    Push(c, c.ecx);  // 00286826 push ecx
    Push(c, c.eax);  // 00286827 push eax
    c.edx = c.esp + 0x10u;  // 00286828 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0028682C push edx
    CallAt(c, 0x00243FB0, 0x00286832);  // 0028682D call 0x00243FB0
    c.eax = R32(c.eax);  // 00286832 mov eax, [eax]
    c.esp = c.esp + 0x10u;  // 00286834 add esp, 0x10
    W32(c.esi * 4 + 0x9758C4u, c.eax);  // 00286837 mov [esi*4+0x9758C4], eax
    c.esi = Pop(c);  // 0028683E pop esi
    c.esp = c.esp + 0x90u;  // 0028683F add esp, 0x90
    return Ret(c);  // 00286845 ret
loc_00286846:
    if (int32_t(c.esi) >= int32_t(0xE0u)) {  // 0028684C jl 0x0028685A
        if (int32_t(c.esi) < int32_t(0x130u)) goto loc_00286940;  // 00286854 jl 0x00286940
    }
    if (int32_t(c.esi) < int32_t(0x230u)) goto loc_0028689C;  // 00286860 jl 0x0028689C
    if (int32_t(c.esi) >= int32_t(0x232u)) goto loc_0028689C;  // 00286868 jnl 0x0028689C
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00286940;  // 0028686D jz 0x00286940
    CallAt(c, 0x0027C8F0, 0x00286878);  // 00286873 call 0x0027C8F0
    if (c.eax == 0) goto loc_00286940;  // 0028687A jz 0x00286940
    c.esi = c.esi + 0xFFFFFDD0u;  // 00286880 add esi, 0xFFFFFDD0
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7Cu));  // 00286886 imul esi, esi, 0x7C
    c.esi = c.esi + 0x975B44u;  // 00286889 add esi, 0x975B44
    CallAt(c, 0x002770F0, 0x00286894);  // 0028688F call 0x002770F0
    c.esi = Pop(c);  // 00286894 pop esi
    c.esp = c.esp + 0x90u;  // 00286895 add esp, 0x90
    return Ret(c);  // 0028689B ret
loc_0028689C:
    if (int32_t(c.esi) < int32_t(0x10u)) goto loc_002868B5;  // 0028689F jl 0x002868B5
    if (int32_t(c.esi) >= int32_t(0x20u)) goto loc_002868B5;  // 002868A4 jnl 0x002868B5
    c.eax = c.esi;  // 002868A6 mov eax, esi
    CallAt(c, 0x0027ADE0, 0x002868AD);  // 002868A8 call 0x0027ADE0
    c.esi = Pop(c);  // 002868AD pop esi
    c.esp = c.esp + 0x90u;  // 002868AE add esp, 0x90
    return Ret(c);  // 002868B4 ret
loc_002868B5:
    if (int32_t(c.esi) >= int32_t(0x272u)) {  // 002868BB jl 0x002868C5
        if (int32_t(c.esi) < int32_t(0x273u)) goto loc_00286940;  // 002868C3 jl 0x00286940
    }
    if (int32_t(c.esi) < int32_t(0x2D3u)) goto loc_002868E4;  // 002868CB jl 0x002868E4
    if (int32_t(c.esi) >= int32_t(0x3D3u)) goto loc_002868E4;  // 002868D3 jnl 0x002868E4
    c.eax = c.esi;  // 002868D5 mov eax, esi
    CallAt(c, 0x0027AD40, 0x002868DC);  // 002868D7 call 0x0027AD40
    c.esi = Pop(c);  // 002868DC pop esi
    c.esp = c.esp + 0x90u;  // 002868DD add esp, 0x90
    return Ret(c);  // 002868E3 ret
loc_002868E4:
    if (c.esi == 0xBu) {  // 002868E7 jnz 0x002868F6
        CallAt(c, 0x0027ABB0, 0x002868EE);  // 002868E9 call 0x0027ABB0
        c.esi = Pop(c);  // 002868EE pop esi
        c.esp = c.esp + 0x90u;  // 002868EF add esp, 0x90
        return Ret(c);  // 002868F5 ret
    }
    if (c.esi != 0xCu) goto loc_00286940;  // 002868F9 jnz 0x00286940
    c.eax = R32(0x9606E8u);  // 002868FB mov eax, [0x009606E8]
    if (c.eax != 0) {  // 00286902 jz 0x00286909
        c.ecx = c.eax + 0x6u;  // 00286904 lea ecx, [eax+0x06]
        goto loc_0028690B;  // 00286907 jmp 0x0028690B
    }
    c.ecx = 0u;  // 00286909 xor ecx, ecx
loc_0028690B:
    c.edx = c.esp + 0x14u;  // 0028690B lea edx, [esp+0x14]
loc_00286910:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 00286910 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 00286912 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 00286913 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 00286915 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_00286910;  // 00286918 jnz 0x00286910
    c.ecx = c.esp + 0x4u;  // 0028691A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0028691E push ecx
    c.edx = c.esp + 0x14u;  // 0028691F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00286923 push edx
    c.eax = c.esp + 0x14u;  // 00286924 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00286928 push eax
    c.ecx = c.esp + 0x14u;  // 00286929 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0028692D push ecx
    c.edx = c.esp + 0x24u;  // 0028692E lea edx, [esp+0x24]
    Push(c, 0x838C64u);  // 00286932 push 0x838C64
    Push(c, c.edx);  // 00286937 push edx
    CallAt(c, 0x001F07E1, 0x0028693D);  // 00286938 call 0x001F07E1
    c.esp = c.esp + 0x18u;  // 0028693D add esp, 0x18
loc_00286940:
    c.esi = Pop(c);  // 00286940 pop esi
    c.esp = c.esp + 0x90u;  // 00286941 add esp, 0x90
    return Ret(c);  // 00286947 ret
}

// CG_ClipMoveToEntities (00286950)
// Q3's CG_ClipMoveToEntities: the trace tr clipped against every solid entity but skip: brush models (0xffffff) by
// their clip model at their lerped origin and angles, the others as boxes made from their packed size (+0xac:
// half-width, depth + 1, height + 32) that collide with the mask by type (1 0x2000000, 11 0x4000, 13 0x4000000, others
// 1; flag 0x10 a capsule); a nearer or all-solid hit takes the entity's trace (with its number at +0x30), a start
// inside one marks +0x3d; it stops once tr is all solid. The local trace and boxes live in the game's own frame, since
// the box trace leaves some of the local trace as it was.
void CG_ClipMoveToEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00286950 push ebp
    c.ebp = c.esp;  // 00286951 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00286953 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00286956 sub esp, 0x94
    c.eax = R32(0x94AF98u);  // 0028695C mov eax, [0x0094AF98]
    c.edx = 0u;  // 00286961 xor edx, edx
    ua = c.eax; ub = c.edx;
    Push(c, c.ebx);  // 00286965 push ebx
    Push(c, c.esi);  // 00286966 push esi
    Push(c, c.edi);  // 00286967 push edi
    W32(c.esp + 0x90u, c.edx);  // 00286968 mov [esp+0x90], edx
    W32(c.esp + 0x94u, c.edx);  // 0028696F mov [esp+0x94], edx
    W32(c.esp + 0x18u, c.edx);  // 00286976 mov [esp+0x18], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_00286BB1;  // 0028697A jle 0x00286BB1
loc_00286980:
    c.ecx = R32(c.edx * 4 + 0x974810u);  // 00286980 mov ecx, [edx*4+0x974810]
    c.eax = c.ecx;  // 00286987 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00286989 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00286B9F;  // 00286993 jnl 0x00286B9F
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00286999 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002869A0 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00286B9F;  // 002869A5 jnz 0x00286B9F
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002869AB mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_00286B9F;  // 002869B4 jz 0x00286B9F
    c.eax = R32(c.ebp + 0x18u);  // 002869BA mov eax, [ebp+0x18]
    if (R32(c.ebx + 0x224u) == c.eax) goto loc_00286B9F;  // 002869C3 jz 0x00286B9F
    if (R32(c.ebx + 0xACu) == 0xFFFFFFu) {  // 002869D3 jnz 0x00286A05
        c.eax = R32(0x972544u);  // 002869D5 mov eax, [0x00972544]
        c.esi = R32(c.ebx + 0xDCu);  // 002869DA mov esi, [ebx+0xDC]
        c.edi = c.ebx + 0x38u;  // 002869E0 lea edi, [ebx+0x38]
        c.ecx = c.esp + 0x30u;  // 002869E3 lea ecx, [esp+0x30]
        CallAt(c, 0x002D62C0, 0x002869EC);  // 002869E7 call 0x002D62C0
        c.eax = R32(0x972544u);  // 002869EC mov eax, [0x00972544]
        c.edi = c.ebx + 0x14u;  // 002869F1 lea edi, [ebx+0x14]
        c.ecx = c.esp + 0x20u;  // 002869F4 lea ecx, [esp+0x20]
        CallAt(c, 0x002D62C0, 0x002869FD);  // 002869F8 call 0x002D62C0
        c.edi = R32(c.ebp + 0x1Cu);  // 002869FD mov edi, [ebp+0x1C]
        goto loc_00286AF6;  // 00286A00 jmp 0x00286AF6
    }
    c.ecx = R32(c.ebx + 0xACu);  // 00286A05 mov ecx, [ebx+0xAC]
    c.xmm[4] = X86Xmm{};  // 00286A0B xorps xmm4, xmm4
    c.eax = c.ecx;  // 00286A0E mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 00286A10 and eax, 0xFF
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00286A15 cvtsi2ss xmm1, eax
    W32(c.esp + 0x1Cu, c.ecx);  // 00286A19 mov [esp+0x1C], ecx
    c.eax = c.ecx;  // 00286A1D mov eax, ecx
    c.eax = c.eax >> 16u;  // 00286A1F shr eax, 0x10
    c.ecx = ((c.ecx >> 8) & 0xFF);  // 00286A22 movzx ecx, ch
    c.eax = (c.eax & 0xFF);  // 00286A25 movzx eax, al
    c.xmm[0] = c.xmm[4];  // 00286A28 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00286A2B subss xmm0, xmm1
    c.ecx = c.ecx - 1u;  // 00286A2F dec ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00286A30 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00286A36 movss [esp+0x40], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00286A3C movss [esp+0x54], xmm1
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00286A42 movss [esp+0x50], xmm1
    c.eax = c.eax - 0x20u;  // 00286A48 sub eax, 0x20
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00286A4B cvtsi2ss xmm0, ecx
    c.xmm[1] = c.xmm[4];  // 00286A4F movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00286A52 subss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00286A56 cvtsi2ss xmm0, eax
    c.eax = uint32_t(R8(c.ebx));  // 00286A5A movzx eax, byte ptr [ebx]
    c.eax = c.eax - 1u;  // 00286A5D dec eax
    ua = c.eax;
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00286A5E movss [esp+0x48], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00286A64 movss [esp+0x58], xmm0
    if (ua != 0) {  // 00286A6A jz 0x00286A8B
        ua = c.eax; ub = 0xAu;
        c.eax = c.eax - 0xAu;  // 00286A6C sub eax, 0x0A
        if (ua != ub) {  // 00286A6F jz 0x00286A84
            ua = c.eax; ub = 0x2u;
            c.eax = c.eax - 0x2u;  // 00286A71 sub eax, 0x02
            if (ua != ub) {  // 00286A74 jz 0x00286A7D
                c.eax = 0x1u;  // 00286A76 mov eax, 0x01
                goto loc_00286A90;  // 00286A7B jmp 0x00286A90
            }
            c.eax = 0x4000000u;  // 00286A7D mov eax, 0x4000000
            goto loc_00286A90;  // 00286A82 jmp 0x00286A90
        }
        c.eax = 0x4000u;  // 00286A84 mov eax, 0x4000
        goto loc_00286A90;  // 00286A89 jmp 0x00286A90
    }
    c.eax = 0x2000000u;  // 00286A8B mov eax, 0x2000000
loc_00286A90:
    c.edi = R32(c.ebp + 0x1Cu);  // 00286A90 mov edi, [ebp+0x1C]
    if ((c.edi & c.eax) == 0) goto loc_00286B9F;  // 00286A95 jz 0x00286B9F
    ua = uint32_t(R8(c.ebx + 0x10u)); ub = 0x10u;
    Push(c, c.eax);  // 00286A9F push eax
    c.eax = c.esp + 0x54u;  // 00286AA0 lea eax, [esp+0x54]
    if ((ua & ub) != 0) {  // 00286AA4 jz 0x00286AB2
        c.ecx = c.esp + 0x44u;  // 00286AA6 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00286AAA push ecx
        c.edx = 0x1u;  // 00286AAB mov edx, 0x01
        goto loc_00286AB9;  // 00286AB0 jmp 0x00286AB9
    }
    c.edx = c.esp + 0x44u;  // 00286AB2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00286AB6 push edx
    c.edx = 0u;  // 00286AB7 xor edx, edx
loc_00286AB9:
    CallAt(c, 0x002CCC50, 0x00286ABE);  // 00286AB9 call 0x002CCC50
    LoadSS(c, 0, R32(c.ebx + 0x60u));  // 00286ABE movss xmm0, dword ptr [ebx+0x60]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00286AC3 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x64u));  // 00286AC9 movss xmm0, dword ptr [ebx+0x64]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00286ACE movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x68u));  // 00286AD4 movss xmm0, dword ptr [ebx+0x68]
    c.esp = c.esp + 0x8u;  // 00286AD9 add esp, 0x08
    c.esi = c.eax;  // 00286ADC mov esi, eax
    W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 00286ADE movss [esp+0x30], xmm4
    W32(c.esp + 0x34u, c.xmm[4].u[0]);  // 00286AE4 movss [esp+0x34], xmm4
    W32(c.esp + 0x38u, c.xmm[4].u[0]);  // 00286AEA movss [esp+0x38], xmm4
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00286AF0 movss [esp+0x28], xmm0
loc_00286AF6:
    c.eax = R32(c.ebp + 0x20u);  // 00286AF6 mov eax, [ebp+0x20]
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EB20u));  // 00286AFB movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00286B03 movss [esp+0x80], xmm0
    if (ua != 0) {  // 00286B0C jz 0x00286B2A
        c.ecx = R32(c.ebp + 0xCu);  // 00286B0E mov ecx, [ebp+0x0C]
        c.edx = R32(c.ebp + 0x14u);  // 00286B11 mov edx, [ebp+0x14]
        Push(c, 0x1u);  // 00286B14 push 0x01
        c.eax = c.esp + 0x34u;  // 00286B16 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00286B1A push eax
        c.eax = R32(c.ebp + 0x8u);  // 00286B1B mov eax, [ebp+0x08]
        Push(c, c.edi);  // 00286B1E push edi
        Push(c, c.esi);  // 00286B1F push esi
        Push(c, c.ecx);  // 00286B20 push ecx
        Push(c, c.edx);  // 00286B21 push edx
        Push(c, c.eax);  // 00286B22 push eax
        c.ecx = c.esp + 0x7Cu;  // 00286B23 lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 00286B27 push ecx
        goto loc_00286B44;  // 00286B28 jmp 0x00286B44
    }
    c.eax = R32(c.ebp + 0xCu);  // 00286B2A mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x14u);  // 00286B2D mov ecx, [ebp+0x14]
    Push(c, 0x0u);  // 00286B30 push 0x00
    c.edx = c.esp + 0x34u;  // 00286B32 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00286B36 push edx
    c.edx = R32(c.ebp + 0x8u);  // 00286B37 mov edx, [ebp+0x08]
    Push(c, c.edi);  // 00286B3A push edi
    Push(c, c.esi);  // 00286B3B push esi
    Push(c, c.eax);  // 00286B3C push eax
    Push(c, c.ecx);  // 00286B3D push ecx
    Push(c, c.edx);  // 00286B3E push edx
    c.eax = c.esp + 0x7Cu;  // 00286B3F lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00286B43 push eax
loc_00286B44:
    c.ecx = R32(c.ebp + 0x10u);  // 00286B44 mov ecx, [ebp+0x10]
    c.eax = c.esp + 0x40u;  // 00286B47 lea eax, [esp+0x40]
    CallAt(c, 0x002E70C0, 0x00286B50);  // 00286B4B call 0x002E70C0
    c.ecx = R32(c.esp + 0xBCu);  // 00286B50 mov ecx, [esp+0xBC]
    c.eax = R32(c.ebp + 0x24u);  // 00286B57 mov eax, [ebp+0x24]
    c.esp = c.esp + 0x20u;  // 00286B5A add esp, 0x20
    if ((c.ecx & 0xFF) != 0) goto loc_00286B7A;  // 00286B5F jnz 0x00286B7A
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 00286B61 movss xmm0, dword ptr [eax+0x20]
    if (c.xmm[0].f[0] > F(c.esp + 0x80u)) goto loc_00286B7A;  // 00286B6E jnbe 0x00286B7A
    if (((c.ecx >> 8) & 0xFF) == 0) goto loc_00286B94;  // 00286B72 jz 0x00286B94
    W8(c.eax + 0x3Du, uint8_t(0x1u));  // 00286B74 mov byte ptr [eax+0x3D], 0x01
    goto loc_00286B94;  // 00286B78 jmp 0x00286B94
loc_00286B7A:
    c.ecx = R32(c.ebx + 0x224u);  // 00286B7A mov ecx, [ebx+0x224]
    W32(c.esp + 0x90u, c.ecx);  // 00286B80 mov [esp+0x90], ecx
    c.ecx = 0x10u;  // 00286B87 mov ecx, 0x10
    c.esi = c.esp + 0x60u;  // 00286B8C lea esi, [esp+0x60]
    c.edi = c.eax;  // 00286B90 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00286B92 rep movsd
loc_00286B94:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3Cu)));  // 00286B94 mov cl, byte ptr [eax+0x3C]
    if ((c.ecx & 0xFF) != 0) goto loc_00286BB1;  // 00286B99 jnz 0x00286BB1
    c.edx = R32(c.esp + 0x18u);  // 00286B9B mov edx, [esp+0x18]
loc_00286B9F:
    c.eax = R32(0x94AF98u);  // 00286B9F mov eax, [0x0094AF98]
    c.edx = c.edx + 1u;  // 00286BA4 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x18u, c.edx);  // 00286BA7 mov [esp+0x18], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00286980;  // 00286BAB jl 0x00286980
loc_00286BB1:
    c.edi = Pop(c);  // 00286BB1 pop edi
    c.esi = Pop(c);  // 00286BB2 pop esi
    c.ebx = Pop(c);  // 00286BB3 pop ebx
    c.esp = c.ebp;  // 00286BB4 mov esp, ebp
    c.ebp = Pop(c);  // 00286BB6 pop ebp
    return Ret(c);  // 00286BB7 ret
}

// CG_TracePoint (00286D00)
// CG_Trace with the entity boxes square (the mask and end come in registers)
void CG_TracePoint(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00286D00 push ebp
    c.ebp = c.esp;  // 00286D01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00286D03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00286D06 sub esp, 0x44
    Push(c, c.ebx);  // 00286D09 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 00286D0A mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 00286D0D push esi
    Push(c, c.edi);  // 00286D0E push edi
    c.esi = c.eax;  // 00286D0F mov esi, eax
    c.eax = 0u;  // 00286D11 xor eax, eax
    Push(c, c.eax);  // 00286D13 push eax
    Push(c, c.esi);  // 00286D14 push esi
    Push(c, c.eax);  // 00286D15 push eax
    W32(c.esp + 0x4Cu, c.eax);  // 00286D16 mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.eax);  // 00286D1A mov [esp+0x50], eax
    c.eax = R32(c.ebp + 0x10u);  // 00286D1E mov eax, [ebp+0x10]
    Push(c, c.eax);  // 00286D21 push eax
    c.edi = c.ecx;  // 00286D22 mov edi, ecx
    c.ecx = R32(c.ebp + 0xCu);  // 00286D24 mov ecx, [ebp+0x0C]
    Push(c, c.edi);  // 00286D27 push edi
    Push(c, c.ecx);  // 00286D28 push ecx
    c.edx = c.esp + 0x28u;  // 00286D29 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00286D2D push edx
    c.eax = 0u;  // 00286D2E xor eax, eax
    c.ecx = c.ebx;  // 00286D30 mov ecx, ebx
    CallAt(c, 0x002E5030, 0x00286D37);  // 00286D32 call 0x002E5030
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00286D37 fld [esp+0x4C]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00286D3B fld [0x0083EB10]
    c.esp = c.esp + 0x1Cu;  // 00286D41 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00286D44 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00286D46 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00286D48 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00286D4C jnp 0x00286D5E
        c.eax = R32(0x95F534u);  // 00286D4E mov eax, [0x0095F534]
        c.ecx = R32(c.eax + 0x8u);  // 00286D53 mov ecx, [eax+0x08]
        c.eax = R32(c.ecx + 0x224u);  // 00286D56 mov eax, [ecx+0x224]
        goto loc_00286D60;  // 00286D5C jmp 0x00286D60
    }
    c.eax = 0u;  // 00286D5E xor eax, eax
loc_00286D60:
    c.ecx = R32(c.ebp + 0x10u);  // 00286D60 mov ecx, [ebp+0x10]
    c.edx = c.esp + 0x10u;  // 00286D63 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00286D67 push edx
    c.edx = R32(c.ebp + 0xCu);  // 00286D68 mov edx, [ebp+0x0C]
    Push(c, 0x0u);  // 00286D6B push 0x00
    Push(c, c.esi);  // 00286D6D push esi
    W32(c.esp + 0x4Cu, c.eax);  // 00286D6E mov [esp+0x4C], eax
    c.eax = R32(c.ebp + 0x18u);  // 00286D72 mov eax, [ebp+0x18]
    Push(c, c.eax);  // 00286D75 push eax
    Push(c, c.edi);  // 00286D76 push edi
    Push(c, c.ebx);  // 00286D77 push ebx
    Push(c, c.ecx);  // 00286D78 push ecx
    Push(c, c.edx);  // 00286D79 push edx
    CallAt(c, 0x00286950, 0x00286D7F);  // 00286D7A call 0x00286950
    c.edi = R32(c.ebp + 0x8u);  // 00286D7F mov edi, [ebp+0x08]
    c.esp = c.esp + 0x20u;  // 00286D82 add esp, 0x20
    c.ecx = 0x10u;  // 00286D85 mov ecx, 0x10
    c.esi = c.esp + 0x10u;  // 00286D8A lea esi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 00286D8E rep movsd
    c.edi = Pop(c);  // 00286D90 pop edi
    c.esi = Pop(c);  // 00286D91 pop esi
    c.ebx = Pop(c);  // 00286D92 pop ebx
    c.esp = c.ebp;  // 00286D93 mov esp, ebp
    c.ebp = Pop(c);  // 00286D95 pop ebp
    return Ret(c);  // 00286D96 ret
}

// CG_ServerCommand (00287AB0)
// a server command (its words in the command buffer): "cs" a config string changed, game and bold game messages,
// "print", "snd_fade", "scr_fade", "cp", "object_update"/"object_complete", the dead and victory screens,
// "clientLevelShot", "saveshot", "mu_play"/"mu_stop"; others but "ls" and the popups reported as unknown. Its result
// is the eax of a function it jumps to in place of returning, else none
void CG_ServerCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00287AB0;
loc_00286C20:
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 00286C27 mov eax, 0x82DFEB
    if (ua > ub) {  // 00286C2C jbe 0x00286C33
        c.eax = R32(0x92DF94u);  // 00286C2E mov eax, [0x0092DF94]
    }
    Push(c, 0xFFu);  // 00286C33 push 0xFF
    Push(c, c.eax);  // 00286C38 push eax
    Push(c, 0x98B958u);  // 00286C39 push 0x98B958
    CallAt(c, 0x001EED80, 0x00286C43);  // 00286C3E call 0x001EED80
    Push(c, 0x98B958u);  // 00286C43 push 0x98B958
    W8(0x98BA57u, uint8_t(0x0u));  // 00286C48 mov byte ptr [0x0098BA57], 0x00
    CallAt(c, 0x001EEB81, 0x00286C54);  // 00286C4F call 0x001EEB81
    c.esp = c.esp + 0x10u;  // 00286C54 add esp, 0x10
    return Jump(c, 0x002867A0);  // 00286C57 jmp 0x002867A0
loc_00287AB0:
    Push(c, c.ecx);  // 00287AB0 push ecx
    c.eax = R32(0x934248u);  // 00287AB1 mov eax, [0x00934248]
    ua = c.eax;
    c.eax = 0x82DFEBu;  // 00287AB8 mov eax, 0x82DFEB
    if (int32_t(ua) != 0) {  // 00287ABD jbe 0x00287AC4
        c.eax = R32(0x92DF90u);  // 00287ABF mov eax, [0x0092DF90]
    }
    Push(c, 0xFFu);  // 00287AC4 push 0xFF
    Push(c, c.eax);  // 00287AC9 push eax
    Push(c, 0x98B958u);  // 00287ACA push 0x98B958
    CallAt(c, 0x001EED80, 0x00287AD4);  // 00287ACF call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(0x98B958u)));  // 00287AD4 mov al, byte ptr [0x0098B958]
    c.esp = c.esp + 0xCu;  // 00287AD9 add esp, 0x0C
    ua = (c.eax & 0xFF);
    W8(0x98BA57u, uint8_t(0x0u));  // 00287ADE mov byte ptr [0x0098BA57], 0x00
    if (ua == 0) goto loc_00287D59;  // 00287AE5 jz 0x00287D59
    Push(c, c.edi);  // 00287AEB push edi
    c.edx = 0x98B958u;  // 00287AEC mov edx, 0x98B958
    CallAt(c, 0x00292FE0, 0x00287AF6);  // 00287AF1 call 0x00292FE0
    c.edi = c.eax;  // 00287AF6 mov edi, eax
    if (c.edi == R32(0x94C50Cu)) {  // 00287AFE jnz 0x00287B09
        c.edi = Pop(c);  // 00287B00 pop edi
        c.esp = c.esp + 0x4u;  // 00287B01 add esp, 0x04
        goto loc_00286C20;  // 00287B04 jmp 0x00286C20
    }
    if (c.edi == R32(0x94C518u)) {  // 00287B0F jnz 0x00287B2E
        c.eax = 0x1u;  // 00287B11 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287B1B);  // 00287B16 call 0x002794B0
        Push(c, 0x0u);  // 00287B1B push 0x00
        Push(c, 0x838BA4u);  // 00287B1D push 0x838BA4
        Push(c, c.eax);  // 00287B22 push eax
        CallAt(c, 0x002D03C0, 0x00287B28);  // 00287B23 call 0x002D03C0
        c.esp = c.esp + 0xCu;  // 00287B28 add esp, 0x0C
        c.edi = Pop(c);  // 00287B2B pop edi
        c.ecx = Pop(c);  // 00287B2C pop ecx
        return Ret(c);  // 00287B2D ret
    }
    if (c.edi == R32(0x94C510u)) {  // 00287B34 jnz 0x00287B5E
        c.eax = 0x1u;  // 00287B36 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287B40);  // 00287B3B call 0x002794B0
        Push(c, 0x0u);  // 00287B40 push 0x00
        Push(c, 0x838B94u);  // 00287B42 push 0x838B94
        Push(c, c.eax);  // 00287B47 push eax
        CallAt(c, 0x002D03C0, 0x00287B4D);  // 00287B48 call 0x002D03C0
        Push(c, c.eax);  // 00287B4D push eax
        Push(c, 0x8325CCu);  // 00287B4E push 0x8325CC
        CallAt(c, 0x00277660, 0x00287B58);  // 00287B53 call 0x00277660
        c.esp = c.esp + 0x14u;  // 00287B58 add esp, 0x14
        c.edi = Pop(c);  // 00287B5B pop edi
        c.ecx = Pop(c);  // 00287B5C pop ecx
        return Ret(c);  // 00287B5D ret
    }
    if (c.edi == R32(0x94C53Cu)) {  // 00287B64 jnz 0x00287B8A
        c.eax = 0x1u;  // 00287B66 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287B70);  // 00287B6B call 0x002794B0
        Push(c, c.eax);  // 00287B70 push eax
        CallAt(c, 0x001EF056, 0x00287B76);  // 00287B71 call 0x001EF056
        FstpF(c, c.esp + 0x8u);  // 00287B76 fstp [esp+0x08]
        c.eax = R32(c.esp + 0x8u);  // 00287B7A mov eax, [esp+0x08]
        Push(c, c.eax);  // 00287B7E push eax
        CallAt(c, 0x000C5390, 0x00287B84);  // 00287B7F call 0x000C5390
        c.esp = c.esp + 0x8u;  // 00287B84 add esp, 0x08
        c.edi = Pop(c);  // 00287B87 pop edi
        c.ecx = Pop(c);  // 00287B88 pop ecx
        return Ret(c);  // 00287B89 ret
    }
    ua = c.edi; ub = R32(0x94C540u);
    Push(c, c.esi);  // 00287B90 push esi
    if (ua == ub) {  // 00287B91 jnz 0x00287BE3
        c.eax = 0x3u;  // 00287B93 mov eax, 0x03
        CallAt(c, 0x002794B0, 0x00287B9D);  // 00287B98 call 0x002794B0
        Push(c, c.eax);  // 00287B9D push eax
        CallAt(c, 0x001EEB81, 0x00287BA3);  // 00287B9E call 0x001EEB81
        c.esi = c.eax;  // 00287BA3 mov esi, eax
        c.eax = 0x2u;  // 00287BA5 mov eax, 0x02
        CallAt(c, 0x002794B0, 0x00287BAF);  // 00287BAA call 0x002794B0
        Push(c, c.eax);  // 00287BAF push eax
        CallAt(c, 0x001EEB81, 0x00287BB5);  // 00287BB0 call 0x001EEB81
        c.edi = c.eax;  // 00287BB5 mov edi, eax
        c.eax = 0x1u;  // 00287BB7 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287BC1);  // 00287BBC call 0x002794B0
        Push(c, c.eax);  // 00287BC1 push eax
        CallAt(c, 0x001EF056, 0x00287BC7);  // 00287BC2 call 0x001EF056
        { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00287BC7 fmul [0x0083EB8C]
        CallAt(c, 0x001F0BF4, 0x00287BD2);  // 00287BCD call 0x001F0BF4
        Push(c, c.eax);  // 00287BD2 push eax
        c.eax = c.esi;  // 00287BD3 mov eax, esi
        c.ecx = c.edi;  // 00287BD5 mov ecx, edi
        CallAt(c, 0x002765B0, 0x00287BDC);  // 00287BD7 call 0x002765B0
        c.esp = c.esp + 0x10u;  // 00287BDC add esp, 0x10
        c.esi = Pop(c);  // 00287BDF pop esi
        c.edi = Pop(c);  // 00287BE0 pop edi
        c.ecx = Pop(c);  // 00287BE1 pop ecx
        return Ret(c);  // 00287BE2 ret
    }
    if (c.edi == R32(0x94C508u)) {  // 00287BE9 jnz 0x00287C0B
        c.eax = 0x1u;  // 00287BEB mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287BF5);  // 00287BF0 call 0x002794B0
        Push(c, 0x8u);  // 00287BF5 push 0x08
        Push(c, 0x43B40000u);  // 00287BF7 push 0x43B40000
        Push(c, c.eax);  // 00287BFC push eax
        c.eax = 0u;  // 00287BFD xor eax, eax
        CallAt(c, 0x002800A0, 0x00287C04);  // 00287BFF call 0x002800A0
        c.esp = c.esp + 0xCu;  // 00287C04 add esp, 0x0C
        c.esi = Pop(c);  // 00287C07 pop esi
        c.edi = Pop(c);  // 00287C08 pop edi
        c.ecx = Pop(c);  // 00287C09 pop ecx
        return Ret(c);  // 00287C0A ret
    }
    if (c.edi == R32(0x94C514u)) {  // 00287C11 jnz 0x00287C31
        c.eax = 0x1u;  // 00287C13 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287C1D);  // 00287C18 call 0x002794B0
        Push(c, 0x0u);  // 00287C1D push 0x00
        Push(c, 0x838B84u);  // 00287C1F push 0x838B84
        Push(c, c.eax);  // 00287C24 push eax
        CallAt(c, 0x002D03C0, 0x00287C2A);  // 00287C25 call 0x002D03C0
        c.esp = c.esp + 0xCu;  // 00287C2A add esp, 0x0C
        c.esi = Pop(c);  // 00287C2D pop esi
        c.edi = Pop(c);  // 00287C2E pop edi
        c.ecx = Pop(c);  // 00287C2F pop ecx
        return Ret(c);  // 00287C30 ret
    }
    if (c.edi != R32(0x94C51Cu)) goto loc_00287C5E;  // 00287C37 jnz 0x00287C5E
loc_00287C39:
    c.eax = 0x1u;  // 00287C39 mov eax, 0x01
    CallAt(c, 0x002794B0, 0x00287C43);  // 00287C3E call 0x002794B0
    Push(c, 0x0u);  // 00287C43 push 0x00
    Push(c, 0x838B84u);  // 00287C45 push 0x838B84
    Push(c, c.eax);  // 00287C4A push eax
    CallAt(c, 0x002D03C0, 0x00287C50);  // 00287C4B call 0x002D03C0
    c.esp = c.esp + 0xCu;  // 00287C50 add esp, 0x0C
    c.esi = c.eax;  // 00287C53 mov esi, eax
    CallAt(c, 0x002775F0, 0x00287C5A);  // 00287C55 call 0x002775F0
    c.esi = Pop(c);  // 00287C5A pop esi
    c.edi = Pop(c);  // 00287C5B pop edi
    c.ecx = Pop(c);  // 00287C5C pop ecx
    return Ret(c);  // 00287C5D ret
loc_00287C5E:
    if (c.edi == R32(0x94C520u)) goto loc_00287C39;  // 00287C64 jz 0x00287C39
    if (c.edi == R32(0x94C524u)) {  // 00287C6C jnz 0x00287C78
        c.esi = Pop(c);  // 00287C6E pop esi
        c.edi = Pop(c);  // 00287C6F pop edi
        c.esp = c.esp + 0x4u;  // 00287C70 add esp, 0x04
        return Jump(c, 0x000C53B0);  // 00287C73 jmp 0x000C53B0
    }
    if (c.edi == R32(0x94C528u)) {  // 00287C7E jnz 0x00287C8A
        c.esi = Pop(c);  // 00287C80 pop esi
        c.edi = Pop(c);  // 00287C81 pop edi
        c.esp = c.esp + 0x4u;  // 00287C82 add esp, 0x04
        return Jump(c, 0x000C53B0);  // 00287C85 jmp 0x000C53B0
    }
    if (c.edi == R32(0x94C52Cu)) {  // 00287C90 jnz 0x00287CA0
        c.esi = Pop(c);  // 00287C92 pop esi
        W32(0x971A88u, 0x1u);  // 00287C93 mov dword ptr [0x00971A88], 0x01
        c.edi = Pop(c);  // 00287C9D pop edi
        c.ecx = Pop(c);  // 00287C9E pop ecx
        return Ret(c);  // 00287C9F ret
    }
    if (c.edi != R32(0x94C530u)) goto loc_00287CF6;  // 00287CA6 jnz 0x00287CF6
    c.eax = 0x1u;  // 00287CA8 mov eax, 0x01
    CallAt(c, 0x002794B0, 0x00287CB2);  // 00287CAD call 0x002794B0
    Push(c, c.eax);  // 00287CB2 push eax
    Push(c, 0x838B68u);  // 00287CB3 push 0x838B68
    CallAt(c, 0x002A93D0, 0x00287CBD);  // 00287CB8 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00287CBD add esp, 0x08
    if (c.eax == 0) goto loc_00287CEC;  // 00287CC2 jz 0x00287CEC
    c.ecx = c.eax;  // 00287CC4 mov ecx, eax
    c.esi = c.ecx + 0x1u;  // 00287CC6 lea esi, [ecx+0x01]
    // 00287CC9 lea esp, [esp] (filler)
loc_00287CD0:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00287CD0 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 00287CD2 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_00287CD0;  // 00287CD5 jnz 0x00287CD0
    ua = c.ecx; ub = c.esi;
    c.ecx = c.ecx - c.esi;  // 00287CD7 sub ecx, esi
    W32(c.esp + 0x8u, c.ecx);  // 00287CD9 mov [esp+0x08], ecx
    if (ua == ub) goto loc_00287CEC;  // 00287CDD jz 0x00287CEC
    Push(c, c.ebx);  // 00287CDF push ebx
    c.ebx = c.eax;  // 00287CE0 mov ebx, eax
    CallAt(c, 0x002C6140, 0x00287CE7);  // 00287CE2 call 0x002C6140
    c.ebx = Pop(c);  // 00287CE7 pop ebx
    c.esi = Pop(c);  // 00287CE8 pop esi
    c.edi = Pop(c);  // 00287CE9 pop edi
    c.ecx = Pop(c);  // 00287CEA pop ecx
    return Ret(c);  // 00287CEB ret
loc_00287CEC:
    c.esi = Pop(c);  // 00287CEC pop esi
    c.edi = Pop(c);  // 00287CED pop edi
    c.esp = c.esp + 0x4u;  // 00287CEE add esp, 0x04
    return Jump(c, 0x002C62B0);  // 00287CF1 jmp 0x002C62B0
loc_00287CF6:
    if (c.edi == R32(0x94C534u)) {  // 00287CFC jnz 0x00287D1A
        c.esi = R32(0x95F4CCu);  // 00287CFE mov esi, [0x0095F4CC]
        c.eax = 0x1u;  // 00287D04 mov eax, 0x01
        CallAt(c, 0x002794B0, 0x00287D0E);  // 00287D09 call 0x002794B0
        Push(c, c.eax);  // 00287D0E push eax
        c.eax = c.esi;  // 00287D0F mov eax, esi
        CallAt(c, 0x002CE520, 0x00287D16);  // 00287D11 call 0x002CE520
        c.esi = Pop(c);  // 00287D16 pop esi
        c.edi = Pop(c);  // 00287D17 pop edi
        c.ecx = Pop(c);  // 00287D18 pop ecx
        return Ret(c);  // 00287D19 ret
    }
    if (c.edi == R32(0x94C538u)) {  // 00287D20 jnz 0x00287D2D
        c.esi = R32(0x95F4CCu);  // 00287D22 mov esi, [0x0095F4CC]
        CallAt(c, 0x002C8BC0, 0x00287D2D);  // 00287D28 call 0x002C8BC0
    }
    if (c.edi == R32(0x94C548u)) goto loc_00287D57;  // 00287D33 jz 0x00287D57
    if (c.edi == R32(0x94C54Cu)) goto loc_00287D57;  // 00287D3B jz 0x00287D57
    if (c.edi == R32(0x94C550u)) goto loc_00287D57;  // 00287D43 jz 0x00287D57
    Push(c, 0x98B958u);  // 00287D45 push 0x98B958
    Push(c, 0x838B44u);  // 00287D4A push 0x838B44
    CallAt(c, 0x00277660, 0x00287D54);  // 00287D4F call 0x00277660
    c.esp = c.esp + 0x8u;  // 00287D54 add esp, 0x08
loc_00287D57:
    c.esi = Pop(c);  // 00287D57 pop esi
    c.edi = Pop(c);  // 00287D58 pop edi
loc_00287D59:
    c.ecx = Pop(c);  // 00287D59 pop ecx
    return Ret(c);  // 00287D5A ret
}

// CG_GetCurrentWeaponDef (002BC750)
// the weapon def of what the player holds: in a vehicle or turret (weapon state 0x6000) the def of the entity
// (handle 0x009729b8 into the entity table 0x0097a968, 0x540 of them) and its weapon byte +3; on a turret
// (0x100000) the turret's entity (0x0095f534 +4 +0x1a0, a handle); else the weapon 0x009725d0. 0 without an entity
void CG_GetCurrentWeaponDef(X86Context& c) {
    c.eax = R32(0x972610u);  // 002BC750 mov eax, [0x00972610]
    Push(c, c.esi);  // 002BC755 push esi
    c.esi = 0u;  // 002BC756 xor esi, esi
    if ((((c.eax >> 8) & 0xFF) & 0x60u) == 0) goto loc_002BC799;  // 002BC75B jz 0x002BC799
    c.ecx = R32(0x9729B8u);  // 002BC75D mov ecx, [0x009729B8]
    c.eax = c.ecx;  // 002BC763 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BC765 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002BC7C9;  // 002BC76F jnl 0x002BC7C9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002BC771 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002BC778 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002BC7C9;  // 002BC77D jnz 0x002BC7C9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002BC77F mov eax, [eax*8+0x97A968]
loc_002BC786:
    if (c.eax == 0) goto loc_002BC7C9;  // 002BC788 jz 0x002BC7C9
    c.eax = uint32_t(R8(c.eax + 0x3u));  // 002BC78A movzx eax, byte ptr [eax+0x03]
    c.ecx = R32(0x95F4D8u);  // 002BC78E mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002BC794 mov eax, [ecx+eax*4]
    c.esi = Pop(c);  // 002BC797 pop esi
    return Ret(c);  // 002BC798 ret
loc_002BC799:
    if ((c.eax & 0x100000u) != 0) {  // 002BC79E jz 0x002BC7B9
        c.edx = R32(0x95F534u);  // 002BC7A0 mov edx, [0x0095F534]
        c.eax = R32(c.edx + 0x4u);  // 002BC7A6 mov eax, [edx+0x04]
        if (c.eax == 0) goto loc_002BC7C9;  // 002BC7AB jz 0x002BC7C9
        c.eax = c.eax + 0x1A0u;  // 002BC7AD add eax, 0x1A0
        CallAt(c, 0x00013860, 0x002BC7B7);  // 002BC7B2 call 0x00013860
        goto loc_002BC786;  // 002BC7B7 jmp 0x002BC786
    }
    c.edx = R32(0x9725D0u);  // 002BC7B9 mov edx, [0x009725D0]
    c.eax = R32(0x95F4D8u);  // 002BC7BF mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002BC7C4 mov eax, [eax+edx*4]
    c.esi = Pop(c);  // 002BC7C7 pop esi
    return Ret(c);  // 002BC7C8 ret
loc_002BC7C9:
    c.eax = c.esi;  // 002BC7C9 mov eax, esi
    c.esi = Pop(c);  // 002BC7CB pop esi
    return Ret(c);  // 002BC7CC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002820F0) { decomp::exact::CG_DrawHudElem(ctx); }
DECOMP_FUNC(002824F0) { decomp::exact::CG_DrawViewDirIcon(ctx); }
DECOMP_FUNC(00284B90) { decomp::exact::CG_DrawHudElems(ctx); }
DECOMP_FUNC(00285D50) { decomp::exact::CG_RegisterItemVisuals(ctx); }
DECOMP_FUNC(00286290) { decomp::exact::CG_RegisterItems(ctx); }
DECOMP_FUNC(002867A0) { decomp::exact::CG_ConfigStringModified(ctx); }
DECOMP_FUNC(00286950) { decomp::exact::CG_ClipMoveToEntities(ctx); }
DECOMP_FUNC(00286D00) { decomp::exact::CG_TracePoint(ctx); }
DECOMP_FUNC(00287AB0) { decomp::exact::CG_ServerCommand(ctx); }
DECOMP_FUNC(002BC750) { decomp::exact::CG_GetCurrentWeaponDef(ctx); }
