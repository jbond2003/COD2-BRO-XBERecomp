// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Func_00042C70 (00042C70): not in the symbol list
void Func_00042C70(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00042C70 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00042C74 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 00042C78 push eax
    Push(c, c.ecx);  // 00042C79 push ecx
    CallAt(c, 0x00042AF0, 0x00042C7F);  // 00042C7A call 0x00042AF0
    c.esp = c.esp + 0x8u;  // 00042C7F add esp, 0x08
    return Ret(c);  // 00042C82 ret
}

// Func_00042C90 (00042C90): not in the symbol list
void Func_00042C90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042C90 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00042C94 push eax
    Push(c, 0x20u);  // 00042C95 push 0x20
    CallAt(c, 0x00042AF0, 0x00042C9C);  // 00042C97 call 0x00042AF0
    c.esp = c.esp + 0x8u;  // 00042C9C add esp, 0x08
    return Ret(c);  // 00042C9F ret
}

// Func_000CB480 (000CB480): not in the symbol list
void Func_000CB480(X86Context& c) {
    Push(c, c.esi);  // 000CB480 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CB481 mov esi, [esp+0x0C]
    if (int32_t(c.esi) >= 0) goto loc_000CB496;  // 000CB487 jns 0x000CB496
loc_000CB489:
    c.eax = 0u;  // 000CB489 xor eax, eax
    c.edx = 0u;  // 000CB48B xor edx, edx
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 000CB48F setnz dl
    c.esi = Pop(c);  // 000CB492 pop esi
    c.eax = c.edx;  // 000CB493 mov eax, edx
    return Ret(c);  // 000CB495 ret
loc_000CB496:
    c.edx = R32(c.esp + 0x8u);  // 000CB496 mov edx, [esp+0x08]
    c.ecx = R32(c.edx + 0x24u);  // 000CB49A mov ecx, [edx+0x24]
    c.eax = R32(c.edx + 0x20u);  // 000CB49D mov eax, [edx+0x20]
    c.ecx = c.ecx & c.esi;  // 000CB4A0 and ecx, esi
    if (c.ecx >= c.eax) goto loc_000CB489;  // 000CB4A4 jnb 0x000CB489
    c.eax = R32(c.edx + 0x1Cu);  // 000CB4A6 mov eax, [edx+0x1C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CB4A9 imul eax, ecx
    c.ecx = R32(c.edx);  // 000CB4AC mov ecx, [edx]
    c.edx = R32(c.eax + c.ecx * 1 + 0x8u);  // 000CB4AE mov edx, [eax+ecx*1+0x08]
    c.eax = c.eax + c.ecx;  // 000CB4B2 add eax, ecx
    c.ecx = 0u;  // 000CB4B4 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != c.edx) ? 1u : 0u);  // 000CB4B8 setnz cl
    c.edx = 0u;  // 000CB4BB xor edx, edx
    c.esi = Pop(c);  // 000CB4BD pop esi
    c.ecx = c.ecx - 1u;  // 000CB4BE dec ecx
    c.eax = c.eax & c.ecx;  // 000CB4BF and eax, ecx
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 000CB4C3 setnz dl
    c.eax = c.edx;  // 000CB4C6 mov eax, edx
    return Ret(c);  // 000CB4C8 ret
}

// Func_000CB4D0 (000CB4D0): not in the symbol list
void Func_000CB4D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 000CB4D0 mov edx, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 000CB4D4 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx + 0x8u);  // 000CB4D8 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 000CB4DB push esi
    c.esi = R32(c.edx + 0x24u);  // 000CB4DC mov esi, [edx+0x24]
    c.eax = c.eax + c.esi * 1 + 0x1u;  // 000CB4DF lea eax, [eax+esi*1+0x01]
    c.eax = c.eax & 0x7FFFFFFFu;  // 000CB4E3 and eax, 0x7FFFFFFF
    W32(c.ecx + 0x8u, c.eax);  // 000CB4E8 mov [ecx+0x08], eax
    c.esi = R32(c.edx + 0x24u);  // 000CB4EB mov esi, [edx+0x24]
    c.esi = c.esi | 0x80000000u;  // 000CB4EE or esi, 0x80000000
    c.esi = ~c.esi;  // 000CB4F4 not esi
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);  // 000CB4F8 pop esi
    if ((ua & ub) == 0) {  // 000CB4F9 jnz 0x000CB505
        c.edx = R32(c.edx + 0x24u);  // 000CB4FB mov edx, [edx+0x24]
        c.eax = c.eax + c.edx * 1 + 0x1u;  // 000CB4FE lea eax, [eax+edx*1+0x01]
        W32(c.ecx + 0x8u, c.eax);  // 000CB502 mov [ecx+0x08], eax
    }
    c.eax = R32(c.ecx + 0x8u);  // 000CB505 mov eax, [ecx+0x08]
    return Ret(c);  // 000CB508 ret
}

// Func_000CB5F0 (000CB5F0): not in the symbol list
void Func_000CB5F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CB5F0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 000CB5F4 mov ecx, [eax+0x14]
    c.eax = R32(c.ecx + 0x8u);  // 000CB5F7 mov eax, [ecx+0x08]
    return Ret(c);  // 000CB5FA ret
}

// Func_000CB640 (000CB640): not in the symbol list
void Func_000CB640(X86Context& c) {
    Push(c, c.esi);  // 000CB640 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CB641 mov esi, [esp+0x0C]
    if (int32_t(c.esi) < 0) goto loc_000CB66E;  // 000CB647 js 0x000CB66E
    c.edx = R32(c.esp + 0x8u);  // 000CB649 mov edx, [esp+0x08]
    c.ecx = R32(c.edx + 0x24u);  // 000CB64D mov ecx, [edx+0x24]
    c.eax = R32(c.edx + 0x20u);  // 000CB650 mov eax, [edx+0x20]
    c.ecx = c.ecx & c.esi;  // 000CB653 and ecx, esi
    if (c.ecx >= c.eax) goto loc_000CB66E;  // 000CB657 jnb 0x000CB66E
    c.eax = R32(c.edx + 0x1Cu);  // 000CB659 mov eax, [edx+0x1C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CB65C imul eax, ecx
    c.eax = c.eax + R32(c.edx);  // 000CB65F add eax, [edx]
    if (c.esi != R32(c.eax + 0x8u)) goto loc_000CB66E;  // 000CB664 jnz 0x000CB66E
    c.eax = R32(c.eax + 0x4u);  // 000CB666 mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 000CB669 mov eax, [eax+0x08]
    c.esi = Pop(c);  // 000CB66C pop esi
    return Ret(c);  // 000CB66D ret
loc_000CB66E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB66E or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB671 pop esi
    return Ret(c);  // 000CB672 ret
}

// Func_000CB680 (000CB680): not in the symbol list
void Func_000CB680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CB680 push esi
    c.esi = R32(c.esp + 0xCu);  // 000CB681 mov esi, [esp+0x0C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 000CB685 movsx eax, byte ptr [esi]
    Push(c, c.eax);  // 000CB688 push eax
    CallAt(c, 0x001EEF49, 0x000CB68E);  // 000CB689 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 000CB68E add esp, 0x04
    if (c.eax == 0) goto loc_000CB6A4;  // 000CB693 jz 0x000CB6A4
    if (uint32_t(R8(c.esi + 0x1u)) != 0x3Au) goto loc_000CB6A4;  // 000CB699 jnz 0x000CB6A4
    c.edx = R32(c.esp + 0x10u);  // 000CB69B mov edx, [esp+0x10]
    W8(c.edx, uint8_t(0x0u));  // 000CB69F mov byte ptr [edx], 0x00
    goto loc_000CB70A;  // 000CB6A2 jmp 0x000CB70A
loc_000CB6A4:
    c.eax = R32(c.esp + 0x8u);  // 000CB6A4 mov eax, [esp+0x08]
    if (c.eax > 0x6u) goto loc_000CB754;  // 000CB6AB jnbe 0x000CB754
    switch (R32(c.eax * 4 + 0xCB75Cu)) {  // 000CB6B1 jmp [eax*4+0xCB75C]
    case 0xCB6B8u: goto loc_000CB6B8;
    case 0xCB6C4u: goto loc_000CB6C4;
    case 0xCB6D0u: goto loc_000CB6D0;
    case 0xCB6DCu: goto loc_000CB6DC;
    case 0xCB6E8u: goto loc_000CB6E8;
    case 0xCB6F4u: goto loc_000CB6F4;
    case 0xCB700u: goto loc_000CB700;
    default: return Jump(c, R32(c.eax * 4 + 0xCB75Cu));
    }
loc_000CB6B8:
    c.edx = R32(c.esp + 0x10u);  // 000CB6B8 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A44u);  // 000CB6BC mov dword ptr [edx], 0x5C3A44
    goto loc_000CB70A;  // 000CB6C2 jmp 0x000CB70A
loc_000CB6C4:
    c.edx = R32(c.esp + 0x10u);  // 000CB6C4 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A45u);  // 000CB6C8 mov dword ptr [edx], 0x5C3A45
    goto loc_000CB70A;  // 000CB6CE jmp 0x000CB70A
loc_000CB6D0:
    c.edx = R32(c.esp + 0x10u);  // 000CB6D0 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A53u);  // 000CB6D4 mov dword ptr [edx], 0x5C3A53
    goto loc_000CB70A;  // 000CB6DA jmp 0x000CB70A
loc_000CB6DC:
    c.edx = R32(c.esp + 0x10u);  // 000CB6DC mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A54u);  // 000CB6E0 mov dword ptr [edx], 0x5C3A54
    goto loc_000CB70A;  // 000CB6E6 jmp 0x000CB70A
loc_000CB6E8:
    c.edx = R32(c.esp + 0x10u);  // 000CB6E8 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A55u);  // 000CB6EC mov dword ptr [edx], 0x5C3A55
    goto loc_000CB70A;  // 000CB6F2 jmp 0x000CB70A
loc_000CB6F4:
    c.edx = R32(c.esp + 0x10u);  // 000CB6F4 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A56u);  // 000CB6F8 mov dword ptr [edx], 0x5C3A56
    goto loc_000CB70A;  // 000CB6FE jmp 0x000CB70A
loc_000CB700:
    c.edx = R32(c.esp + 0x10u);  // 000CB700 mov edx, [esp+0x10]
    W32(c.edx, 0x5C3A58u);  // 000CB704 mov dword ptr [edx], 0x5C3A58
loc_000CB70A:
    c.eax = c.esi;  // 000CB70A mov eax, esi
    // 000CB70C lea esp, [esp] (filler)
loc_000CB710:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000CB710 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000CB712 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000CB710;  // 000CB715 jnz 0x000CB710
    Push(c, c.edi);  // 000CB717 push edi
    c.edi = c.edx;  // 000CB718 mov edi, edx
    c.eax = c.eax - c.esi;  // 000CB71A sub eax, esi
    c.edi = c.edi - 1u;  // 000CB71C dec edi
    // 000CB71D lea ecx, [ecx] (filler)
loc_000CB720:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 000CB720 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000CB723 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_000CB720;  // 000CB726 jnz 0x000CB720
    c.ecx = c.eax;  // 000CB728 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 000CB72A shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000CB72D rep movsd
    c.ecx = c.eax;  // 000CB72F mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 000CB731 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000CB734 rep movsb
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    c.eax = c.edx;  // 000CB739 mov eax, edx
    c.edi = Pop(c);  // 000CB73B pop edi
    if (ua == ub) goto loc_000CB750;  // 000CB73C jz 0x000CB750
    // 000CB73E mov edi, edi (filler)
loc_000CB740:
    if (uint32_t(R8(c.eax)) == 0x2Fu) {  // 000CB743 jnz 0x000CB748
        W8(c.eax, uint8_t(0x5Cu));  // 000CB745 mov byte ptr [eax], 0x5C
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 000CB748 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 000CB74B inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000CB740;  // 000CB74E jnz 0x000CB740
loc_000CB750:
    c.eax = 0u;  // 000CB750 xor eax, eax
    c.esi = Pop(c);  // 000CB752 pop esi
    return Ret(c);  // 000CB753 ret
loc_000CB754:
    c.eax = 0x4u;  // 000CB754 mov eax, 0x04
    c.esi = Pop(c);  // 000CB759 pop esi
    return Ret(c);  // 000CB75A ret
}

// Func_00292F90 (00292F90): not in the symbol list
void Func_00292F90(X86Context& c) {
    Push(c, c.esi);  // 00292F90 push esi
    c.esi = 0u;  // 00292F91 xor esi, esi
loc_00292F93:
    c.eax = R32(c.esi * 8 + 0x8DDAACu);  // 00292F93 mov eax, [esi*8+0x8DDAAC]
    Push(c, c.eax);  // 00292F9A push eax
    Push(c, c.edi);  // 00292F9B push edi
    CallAt(c, 0x001EFB10, 0x00292FA1);  // 00292F9C call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00292FA1 add esp, 0x08
    if (c.eax == 0) {  // 00292FA6 jnz 0x00292FB0
        c.esi = c.esi + 1u;  // 00292FA8 inc esi
        if (c.esi < 0x6u) goto loc_00292F93;  // 00292FAC jb 0x00292F93
        c.esi = Pop(c);  // 00292FAE pop esi
        return Ret(c);  // 00292FAF ret
    }
    c.ecx = R32(c.esi * 8 + 0x8DDAB0u);  // 00292FB0 mov ecx, [esi*8+0x8DDAB0]
    W32(0x95F5DCu, c.ecx);  // 00292FB7 mov [0x0095F5DC], ecx
    c.esi = Pop(c);  // 00292FBD pop esi
    return Ret(c);  // 00292FBE ret
}

// Func_00293620 (00293620): not in the symbol list
void Func_00293620(X86Context& c) {
    if (c.esi != 0) goto loc_00293627;  // 00293622 jnz 0x00293627
loc_00293624:
    c.eax = 0u;  // 00293624 xor eax, eax
    return Ret(c);  // 00293626 ret
loc_00293627:
    Push(c, 0x5Cu);  // 00293627 push 0x5C
    Push(c, c.esi);  // 00293629 push esi
    CallAt(c, 0x001EF5E0, 0x0029362F);  // 0029362A call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029362F add esp, 0x08
    if (c.eax != 0) goto loc_00293624;  // 00293634 jnz 0x00293624
    Push(c, 0x22u);  // 00293636 push 0x22
    Push(c, c.esi);  // 00293638 push esi
    CallAt(c, 0x001EF5E0, 0x0029363E);  // 00293639 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029363E add esp, 0x08
    if (c.eax != 0) goto loc_00293624;  // 00293643 jnz 0x00293624
    Push(c, 0x3Bu);  // 00293645 push 0x3B
    Push(c, c.esi);  // 00293647 push esi
    CallAt(c, 0x001EF5E0, 0x0029364D);  // 00293648 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0029364D add esp, 0x08
    c.eax = 0u - c.eax;  // 00293650 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00293652 sbb eax, eax
    c.eax = c.eax + 1u;  // 00293654 inc eax
    return Ret(c);  // 00293655 ret
}

// Func_00293E70 (00293E70): not in the symbol list
void Func_00293E70(X86Context& c) {
    Push(c, c.ebx);  // 00293E70 push ebx
    if (R32(0x98AD98u) != 0x1u) {  // 00293E78 jz 0x00293ED4
        W32(0x98AD98u, 0x1u);  // 00293E7A mov dword ptr [0x0098AD98], 0x01
        W32(0x98AD78u, 0x293EF8u);  // 00293E84 mov dword ptr [0x0098AD78], 0x293EF8
        W32(0x98AD7Cu, 0x293F2Bu);  // 00293E8E mov dword ptr [0x0098AD7C], 0x293F2B
        W32(0x98AD80u, 0x293F5Eu);  // 00293E98 mov dword ptr [0x0098AD80], 0x293F5E
        W32(0x98AD84u, 0x293F91u);  // 00293EA2 mov dword ptr [0x0098AD84], 0x293F91
        W32(0x98AD88u, 0x293FC4u);  // 00293EAC mov dword ptr [0x0098AD88], 0x293FC4
        W32(0x98AD8Cu, 0x293FF7u);  // 00293EB6 mov dword ptr [0x0098AD8C], 0x293FF7
        W32(0x98AD90u, 0x294027u);  // 00293EC0 mov dword ptr [0x0098AD90], 0x294027
        W32(0x98AD94u, 0x294057u);  // 00293ECA mov dword ptr [0x0098AD94], 0x294057
    }
    c.edx = R32(c.esp + 0x10u);  // 00293ED4 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x8u);  // 00293ED8 mov ecx, [esp+0x08]
    c.eax = 0u;  // 00293EDC xor eax, eax
    c.ebx = R32(c.esp + 0xCu);  // 00293EDE mov ebx, [esp+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x11u)));  // 00293EE2 mov al, byte ptr [edx+0x11]
    if ((c.eax & 0xFF) < 0x8u) {  // 00293EE7 jnb 0x002940A6
        x87_push(c, double(F(c.edx)));  // 00293EED fld [edx]
        { double v = ST(c, 0); x87_push(c, v); }  // 00293EEF fld st0
        return Jump(c, R32(c.eax * 4 + 0x98AD78u));  // 00293EF1 jmp [eax*4+0x98AD78]
    }
    x86_trap(c, 0x2940A6, "int3");  // 002940A6 int3
}

// Func_00295E40 (00295E40): not in the symbol list
void Func_00295E40(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00295E40 mov cl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 00295E42 mov dl, byte ptr [esp+0x08]
    c.esp = c.esp - 0x100u;  // 00295E46 sub esp, 0x100
    Push(c, c.edi);  // 00295E4C push edi
    c.edi = 0u;  // 00295E4D xor edi, edi
    if ((c.ecx & 0xFF) == 0) goto loc_00295E6F;  // 00295E51 jz 0x00295E6F
    Push(c, c.esi);  // 00295E53 push esi
    c.esi = c.esp + 0x8u;  // 00295E54 lea esi, [esp+0x08]
    c.esi = c.esi - c.eax;  // 00295E58 sub esi, eax
    // 00295E5A lea ebx, [ebx] (filler)
loc_00295E60:
    SetLow8(c.ecx, (c.ecx & 0xFF) + (c.edx & 0xFF));  // 00295E60 add cl, dl
    W8(c.esi + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00295E62 mov byte ptr [esi+eax*1], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00295E65 mov cl, byte ptr [eax+0x01]
    c.edi = c.edi + 1u;  // 00295E68 inc edi
    c.eax = c.eax + 1u;  // 00295E69 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00295E60;  // 00295E6C jnz 0x00295E60
    c.esi = Pop(c);  // 00295E6E pop esi
loc_00295E6F:
    c.ecx = R32(c.esp + 0x108u);  // 00295E6F mov ecx, [esp+0x108]
    c.eax = c.esp + 0x4u;  // 00295E76 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00295E7A push eax
    Push(c, c.ecx);  // 00295E7B push ecx
    W8(c.esp + c.edi * 1 + 0xCu, uint8_t(0x0u));  // 00295E7C mov byte ptr [esp+edi*1+0x0C], 0x00
    CallAt(c, 0x001EFB10, 0x00295E86);  // 00295E81 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00295E86 add esp, 0x08
    c.edi = Pop(c);  // 00295E89 pop edi
    c.esp = c.esp + 0x100u;  // 00295E8A add esp, 0x100
    return Ret(c);  // 00295E90 ret
}

// Func_00296050 (00296050): not in the symbol list
void Func_00296050(X86Context& c) {
    c.ecx = R32(c.esi + 0x10u);  // 00296050 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 00296055 jz 0x0029605D
        c.eax = R32(c.ecx);  // 00296057 mov eax, [ecx]
        Push(c, 0x1u);  // 00296059 push 0x01
        CallAt(c, R32(c.eax), 0x0029605D);  // 0029605B call [eax]
    }
    W32(c.esi + 0x10u, 0x0u);  // 0029605D mov dword ptr [esi+0x10], 0x00
    return Ret(c);  // 00296064 ret
}

// Func_002A9110 (002A9110): not in the symbol list
void Func_002A9110(X86Context& c) {
    Push(c, 0x22u);  // 002A9110 push 0x22
    Push(c, c.esi);  // 002A9112 push esi
    CallAt(c, 0x001EF5E0, 0x002A9118);  // 002A9113 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002A9118 add esp, 0x08
    if (c.eax != 0) {  // 002A911D jz 0x002A9122
        c.eax = 0u;  // 002A911F xor eax, eax
        return Ret(c);  // 002A9121 ret
    }
    Push(c, 0x3Bu);  // 002A9122 push 0x3B
    Push(c, c.esi);  // 002A9124 push esi
    CallAt(c, 0x001EF5E0, 0x002A912A);  // 002A9125 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002A912A add esp, 0x08
    c.eax = 0u - c.eax;  // 002A912D neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002A912F sbb eax, eax
    c.eax = c.eax + 1u;  // 002A9131 inc eax
    return Ret(c);  // 002A9132 ret
}

// Func_002A9510 (002A9510): not in the symbol list
void Func_002A9510(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.edi)); ub = 0x0u;
    Push(c, c.esi);  // 002A9513 push esi
    c.esi = c.edi;  // 002A9514 mov esi, edi
    if (ua == ub) goto loc_002A9536;  // 002A9516 jz 0x002A9536
    goto loc_002A9520;  // 002A9518 jmp 0x002A9520
loc_002A9520:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002A9520 movsx eax, byte ptr [esi]
    Push(c, c.eax);  // 002A9523 push eax
    CallAt(c, 0x001EFD6D, 0x002A9529);  // 002A9524 call 0x001EFD6D
    c.esp = c.esp + 0x4u;  // 002A9529 add esp, 0x04
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 002A952C mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002A952E mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002A9531 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_002A9520;  // 002A9534 jnz 0x002A9520
loc_002A9536:
    c.eax = c.edi;  // 002A9536 mov eax, edi
    c.esi = Pop(c);  // 002A9538 pop esi
    return Ret(c);  // 002A9539 ret
}

// Func_002B0200 (002B0200): not in the symbol list
void Func_002B0200(X86Context& c) {
    uint32_t ua = 0;
    c.eax = c.edx;  // 002B0200 mov eax, edx
    Push(c, c.edi);  // 002B0202 push edi
    c.edi = c.eax + 0x1u;  // 002B0203 lea edi, [eax+0x01]
loc_002B0206:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B0206 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B0208 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B0206;  // 002B020B jnz 0x002B0206
    c.eax = c.eax - c.edi;  // 002B020D sub eax, edi
    c.edi = c.eax;  // 002B020F mov edi, eax
    c.eax = c.edi - 0x1u;  // 002B0211 lea eax, [edi-0x01]
    Push(c, c.eax);  // 002B0214 push eax
    Push(c, c.edx);  // 002B0215 push edx
    Push(c, c.esi);  // 002B0216 push esi
    CallAt(c, 0x001EED80, 0x002B021C);  // 002B0217 call 0x001EED80
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B021C mov byte ptr [edi+esi*1-0x01], 0x00
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 002B0221 mov cl, byte ptr [esi]
    c.esp = c.esp + 0xCu;  // 002B0223 add esp, 0x0C
    ua = (c.ecx & 0xFF);
    c.eax = c.esi;  // 002B0228 mov eax, esi
    c.edx = c.esi;  // 002B022A mov edx, esi
    c.edi = Pop(c);  // 002B022C pop edi
    if (ua == 0) goto loc_002B0240;  // 002B022D jz 0x002B0240
loc_002B0230:
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 002B0233 jnz 0x002B0238
        c.edx = c.eax + 0x1u;  // 002B0235 lea edx, [eax+0x01]
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B0238 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B023B inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B0230;  // 002B023E jnz 0x002B0230
loc_002B0240:
    W8(c.edx, uint8_t(0x0u));  // 002B0240 mov byte ptr [edx], 0x00
    return Ret(c);  // 002B0243 ret
}

// Func_002B9110 (002B9110): not in the symbol list
void Func_002B9110(X86Context& c) {
    Push(c, c.ecx);  // 002B9110 push ecx
    Push(c, c.ebp);  // 002B9111 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B9112 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002B9116 push esi
    c.eax = 0u;  // 002B9117 xor eax, eax
    Push(c, c.edi);  // 002B9119 push edi
    Push(c, c.ebp);  // 002B911A push ebp
    W32(c.esp + 0x10u, c.eax);  // 002B911B mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.eax);  // 002B911F mov [esp+0x18], eax
    CallAt(c, 0x002B0760, 0x002B9128);  // 002B9123 call 0x002B0760
    c.esi = c.eax;  // 002B9128 mov esi, eax
    if (c.esi == 0) goto loc_002B9183;  // 002B912C jz 0x002B9183
    // 002B912E mov edi, edi (filler)
loc_002B9130:
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x18u)));  // 002B9130 mov ax, word ptr [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 002B9135 mov ecx, [esp+0x14]
    if (uint32_t(R16(c.esi + c.ecx * 1)) != (c.eax & 0xFFFF)) goto loc_002B9174;  // 002B913D jnz 0x002B9174
    if (c.ebx == 0) goto loc_002B915B;  // 002B9141 jz 0x002B915B
    if (R32(c.esi + 0x4u) == c.ebx) goto loc_002B915B;  // 002B9146 jz 0x002B915B
    c.edx = R32(c.ebx + 0x4u);  // 002B9148 mov edx, [ebx+0x04]
    c.eax = R32(0x98540Cu);  // 002B914B mov eax, [0x0098540C]
    if (int32_t(c.eax) <= int32_t(R32(c.esi + c.edx * 4 + 0x8u))) goto loc_002B9174;  // 002B9154 jle 0x002B9174
    if (int32_t(c.eax) <= int32_t(R32(c.esi + 0x8u))) goto loc_002B9174;  // 002B9159 jle 0x002B9174
loc_002B915B:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 002B915B inc [esp+0x10]
    CallAt(c, 0x001EFCC0, 0x002B9164);  // 002B915F call 0x001EFCC0
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x10u)));  // 002B9164 imul eax, [esp+0x10]
    if (int32_t(c.eax) > int32_t(0x7FFFu)) goto loc_002B9174;  // 002B916E jnle 0x002B9174
    W32(c.esp + 0x8u, c.esi);  // 002B9170 mov [esp+0x08], esi
loc_002B9174:
    Push(c, c.edi);  // 002B9174 push edi
    Push(c, c.ebp);  // 002B9175 push ebp
    c.eax = c.esi;  // 002B9176 mov eax, esi
    CallAt(c, 0x002B0670, 0x002B917D);  // 002B9178 call 0x002B0670
    c.esi = c.eax;  // 002B917D mov esi, eax
    if (c.esi != 0) goto loc_002B9130;  // 002B9181 jnz 0x002B9130
loc_002B9183:
    c.eax = R32(c.esp + 0x8u);  // 002B9183 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 002B9187 pop esi
    c.ebp = Pop(c);  // 002B9188 pop ebp
    c.ecx = Pop(c);  // 002B9189 pop ecx
    return Ret(c, 0xC);  // 002B918A ret 0x0C
}

// Func_002CFCB0 (002CFCB0): not in the symbol list
void Func_002CFCB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9600FCu);  // 002CFCB0 mov eax, [0x009600FC]
    c.esp = c.esp - 0xA4u;  // 002CFCB5 sub esp, 0xA4
    Push(c, c.ebx);  // 002CFCBB push ebx
    c.ebx = 0u;  // 002CFCBC xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 002CFCC0 push esi
    Push(c, c.edi);  // 002CFCC1 push edi
    if (ua != ub) {  // 002CFCC2 jz 0x002CFCE3
        c.ecx = R32(c.esp + 0x1Cu);  // 002CFCC4 mov ecx, [esp+0x1C]
        c.edi = R32(0x960100u);  // 002CFCC8 mov edi, [0x00960100]
        Push(c, c.ecx);  // 002CFCCE push ecx
        CallAt(c, 0x00023510, 0x002CFCD4);  // 002CFCCF call 0x00023510
        c.edx = R32(0x9600FCu);  // 002CFCD4 mov edx, [0x009600FC]
        Push(c, c.edx);  // 002CFCDA push edx
        CallAt(c, 0x000428D0, 0x002CFCE0);  // 002CFCDB call 0x000428D0
        c.esp = c.esp + 0x8u;  // 002CFCE0 add esp, 0x08
    }
    Push(c, c.ebp);  // 002CFCE3 push ebp
    Push(c, c.ebx);  // 002CFCE4 push ebx
    c.ebp = 0xFu;  // 002CFCE5 mov ebp, 0x0F
    Push(c, 0x82DFEBu);  // 002CFCEA push 0x82DFEB
    c.ecx = c.esp + 0xA0u;  // 002CFCEF lea ecx, [esp+0xA0]
    W32(0x9600FCu, c.ebx);  // 002CFCF6 mov [0x009600FC], ebx
    W32(0x960100u, c.ebx);  // 002CFCFC mov [0x00960100], ebx
    W32(0x960104u, c.ebx);  // 002CFD02 mov [0x00960104], ebx
    W32(c.esp + 0xB8u, c.ebp);  // 002CFD08 mov [esp+0xB8], ebp
    W32(c.esp + 0xB4u, c.ebx);  // 002CFD0F mov [esp+0xB4], ebx
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 002CFD16 mov byte ptr [esp+0xA4], bl
    W32(0x929CD8u, c.ebx);  // 002CFD1D mov [0x00929CD8], ebx
    CallAt(c, 0x00015920, 0x002CFD28);  // 002CFD23 call 0x00015920
    c.eax = c.esp + 0x98u;  // 002CFD28 lea eax, [esp+0x98]
    Push(c, c.eax);  // 002CFD2F push eax
    Push(c, 0x833210u);  // 002CFD30 push 0x833210
    Push(c, 0x833200u);  // 002CFD35 push 0x833200
    CallAt(c, 0x002CA430, 0x002CFD3F);  // 002CFD3A call 0x002CA430
    c.esp = c.esp + 0xCu;  // 002CFD3F add esp, 0x0C
    CallAt(c, 0x00022460, 0x002CFD47);  // 002CFD42 call 0x00022460
    W32(c.esp + 0x18u, c.eax);  // 002CFD47 mov [esp+0x18], eax
    W8(c.eax + 0x29u, uint8_t(0x1u));  // 002CFD4B mov byte ptr [eax+0x29], 0x01
    c.eax = R32(c.esp + 0x18u);  // 002CFD4F mov eax, [esp+0x18]
    W32(c.eax + 0x4u, c.eax);  // 002CFD53 mov [eax+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 002CFD56 mov eax, [esp+0x18]
    W32(c.eax, c.eax);  // 002CFD5A mov [eax], eax
    c.eax = R32(c.esp + 0x18u);  // 002CFD5C mov eax, [esp+0x18]
    W32(c.eax + 0x8u, c.eax);  // 002CFD60 mov [eax+0x08], eax
    c.esi = c.esp + 0x98u;  // 002CFD63 lea esi, [esp+0x98]
    W32(c.esp + 0x1Cu, c.ebx);  // 002CFD6A mov [esp+0x1C], ebx
    CallAt(c, 0x002B86B0, 0x002CFD73);  // 002CFD6E call 0x002B86B0
    if (c.eax == c.ebx) goto loc_002CFFFA;  // 002CFD75 jz 0x002CFFFA
    goto loc_002CFD80;  // 002CFD7B jmp 0x002CFD80
loc_002CFD80:
    c.edx = 0x98B2A0u;  // 002CFD80 mov edx, 0x98B2A0
    c.edx = c.edx - c.eax;  // 002CFD85 sub edx, eax
loc_002CFD87:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFD87 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002CFD89 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002CFD8C inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFD87;  // 002CFD8F jnz 0x002CFD87
    Push(c, 0x5Cu);  // 002CFD91 push 0x5C
    Push(c, 0x98B2A0u);  // 002CFD93 push 0x98B2A0
    CallAt(c, 0x001EFD40, 0x002CFD9D);  // 002CFD98 call 0x001EFD40
    Push(c, 0x2Fu);  // 002CFD9D push 0x2F
    Push(c, 0x98B2A0u);  // 002CFD9F push 0x98B2A0
    c.esi = c.eax;  // 002CFDA4 mov esi, eax
    CallAt(c, 0x001EFD40, 0x002CFDAB);  // 002CFDA6 call 0x001EFD40
    c.esp = c.esp + 0x10u;  // 002CFDAB add esp, 0x10
    if (c.esi > c.eax) c.eax = c.esi;  // 002CFDB0 cmovnbe eax, esi
    if (c.eax != c.ebx) {  // 002CFDB5 jz 0x002CFDB9
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 002CFDB7 mov byte ptr [eax], bl
    }
    SetLow8(c.ecx, uint32_t(R8(0x98B2A0u)));  // 002CFDB9 mov cl, byte ptr [0x0098B2A0]
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.edx = 0x98B2A0u;  // 002CFDC1 mov edx, 0x98B2A0
    c.esi = c.edx;  // 002CFDC6 mov esi, edx
    if (ua == ub) goto loc_002CFDE5;  // 002CFDC8 jz 0x002CFDE5
    // 002CFDCA lea ebx, [ebx] (filler)
loc_002CFDD0:
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 002CFDD3 jz 0x002CFDDA
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002CFDDD;  // 002CFDD8 jnz 0x002CFDDD
    }
    c.esi = c.edx + 0x1u;  // 002CFDDA lea esi, [edx+0x01]
loc_002CFDDD:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002CFDDD mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002CFDE0 inc edx
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFDD0;  // 002CFDE3 jnz 0x002CFDD0
loc_002CFDE5:
    c.edx = 0x98B1A0u;  // 002CFDE5 mov edx, 0x98B1A0
    c.eax = c.esi;  // 002CFDEA mov eax, esi
    c.edx = c.edx - c.esi;  // 002CFDEC sub edx, esi
    // 002CFDEE mov edi, edi (filler)
loc_002CFDF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFDF0 mov cl, byte ptr [eax]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002CFDF2 mov byte ptr [eax+edx*1], cl
    c.eax = c.eax + 1u;  // 002CFDF5 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFDF0;  // 002CFDF8 jnz 0x002CFDF0
    c.eax = 0x98B1A0u;  // 002CFDFA mov eax, 0x98B1A0
    W32(c.esp + 0x40u, c.ebp);  // 002CFDFF mov [esp+0x40], ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 002CFE03 mov [esp+0x3C], ebx
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 002CFE07 mov byte ptr [esp+0x2C], bl
    c.edx = c.eax + 0x1u;  // 002CFE0B lea edx, [eax+0x01]
    // 002CFE0E mov edi, edi (filler)
loc_002CFE10:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFE10 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFE12 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFE10;  // 002CFE15 jnz 0x002CFE10
    c.eax = c.eax - c.edx;  // 002CFE17 sub eax, edx
    Push(c, c.eax);  // 002CFE19 push eax
    Push(c, 0x98B1A0u);  // 002CFE1A push 0x98B1A0
    c.ecx = c.esp + 0x30u;  // 002CFE1F lea ecx, [esp+0x30]
    CallAt(c, 0x00015920, 0x002CFE28);  // 002CFE23 call 0x00015920
    c.ecx = c.esp + 0x28u;  // 002CFE28 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002CFE2C push ecx
    c.eax = c.esp + 0x18u;  // 002CFE2D lea eax, [esp+0x18]
    CallAt(c, 0x000223B0, 0x002CFE36);  // 002CFE31 call 0x000223B0
    c.esi = c.eax;  // 002CFE36 mov esi, eax
    c.ecx = c.esp + 0x28u;  // 002CFE38 lea ecx, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 002CFE3C lea eax, [esp+0x14]
    CallAt(c, 0x00022300, 0x002CFE45);  // 002CFE40 call 0x00022300
    c.edi = 0u;  // 002CFE45 xor edi, edi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.eax);  // 002CFE49 mov [esp+0x20], eax
    if (ua == ub) goto loc_002CFE60;  // 002CFE4D jz 0x002CFE60
loc_002CFE50:
    c.edx = c.esp + 0x20u;  // 002CFE50 lea edx, [esp+0x20]
    c.edi = c.edi + 1u;  // 002CFE54 inc edi
    CallAt(c, 0x00022970, 0x002CFE5A);  // 002CFE55 call 0x00022970
    if (R32(c.esp + 0x20u) != c.esi) goto loc_002CFE50;  // 002CFE5E jnz 0x002CFE50
loc_002CFE60:
    c.eax = R32(c.esp + 0x40u);  // 002CFE60 mov eax, [esp+0x40]
    ua = c.edi; ub = c.ebx;
    c.esi = 0x10u;  // 002CFE66 mov esi, 0x10
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 002CFE6B setz byte ptr [esp+0x13]
    if (c.eax >= c.esi) {  // 002CFE72 jb 0x002CFE81
        c.edx = R32(c.esp + 0x2Cu);  // 002CFE74 mov edx, [esp+0x2C]
        Push(c, c.edx);  // 002CFE78 push edx
        CallAt(c, 0x000428D0, 0x002CFE7E);  // 002CFE79 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFE7E add esp, 0x04
    }
    ua = uint32_t(R8(c.esp + 0x13u)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x40u, c.ebp);  // 002CFE85 mov [esp+0x40], ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 002CFE89 mov [esp+0x3C], ebx
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 002CFE8D mov byte ptr [esp+0x2C], bl
    if (ua == ub) goto loc_002CFFE6;  // 002CFE91 jz 0x002CFFE6
    c.eax = 0x98B1A0u;  // 002CFE97 mov eax, 0x98B1A0
    W32(c.esp + 0x94u, c.ebp);  // 002CFE9C mov [esp+0x94], ebp
    W32(c.esp + 0x90u, c.ebx);  // 002CFEA3 mov [esp+0x90], ebx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 002CFEAA mov byte ptr [esp+0x80], bl
    c.edx = c.eax + 0x1u;  // 002CFEB1 lea edx, [eax+0x01]
loc_002CFEB4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFEB4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFEB6 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFEB4;  // 002CFEB9 jnz 0x002CFEB4
    c.eax = c.eax - c.edx;  // 002CFEBB sub eax, edx
    Push(c, c.eax);  // 002CFEBD push eax
    Push(c, 0x98B1A0u);  // 002CFEBE push 0x98B1A0
    c.ecx = c.esp + 0x84u;  // 002CFEC3 lea ecx, [esp+0x84]
    CallAt(c, 0x00015920, 0x002CFECF);  // 002CFECA call 0x00015920
    c.eax = c.esp + 0x7Cu;  // 002CFECF lea eax, [esp+0x7C]
    Push(c, c.eax);  // 002CFED3 push eax
    c.ecx = c.esp + 0x24u;  // 002CFED4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002CFED8 push ecx
    c.edx = c.esp + 0x1Cu;  // 002CFED9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002CFEDD push edx
    CallAt(c, 0x0001F560, 0x002CFEE3);  // 002CFEDE call 0x0001F560
    if (R32(c.esp + 0x94u) >= c.esi) {  // 002CFEEA jb 0x002CFEFC
        c.eax = R32(c.esp + 0x80u);  // 002CFEEC mov eax, [esp+0x80]
        Push(c, c.eax);  // 002CFEF3 push eax
        CallAt(c, 0x000428D0, 0x002CFEF9);  // 002CFEF4 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFEF9 add esp, 0x04
    }
    Push(c, 0x833518u);  // 002CFEFC push 0x833518
    Push(c, 0x98B1A0u);  // 002CFF01 push 0x98B1A0
    W32(c.esp + 0x9Cu, c.ebp);  // 002CFF06 mov [esp+0x9C], ebp
    W32(c.esp + 0x98u, c.ebx);  // 002CFF0D mov [esp+0x98], ebx
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 002CFF14 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x001F1443, 0x002CFF20);  // 002CFF1B call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002CFF20 add esp, 0x08
    ua = c.eax;
    c.eax = 0x98B1A0u;  // 002CFF25 mov eax, 0x98B1A0
    c.edx = c.eax + 0x1u;  // 002CFF2A lea edx, [eax+0x01]
    if (ua != 0) goto loc_002CFF95;  // 002CFF2D jnz 0x002CFF95
    W32(c.esp + 0x5Cu, c.ebp);  // 002CFF2F mov [esp+0x5C], ebp
    W32(c.esp + 0x58u, c.ebx);  // 002CFF33 mov [esp+0x58], ebx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 002CFF37 mov byte ptr [esp+0x48], bl
    goto loc_002CFF40;  // 002CFF3B jmp 0x002CFF40
loc_002CFF40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFF40 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFF42 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFF40;  // 002CFF45 jnz 0x002CFF40
    c.eax = c.eax - c.edx;  // 002CFF47 sub eax, edx
    Push(c, c.eax);  // 002CFF49 push eax
    Push(c, 0x98B1A0u);  // 002CFF4A push 0x98B1A0
    c.ecx = c.esp + 0x4Cu;  // 002CFF4F lea ecx, [esp+0x4C]
    CallAt(c, 0x00015920, 0x002CFF58);  // 002CFF53 call 0x00015920
    c.edx = R32(0x9600FCu);  // 002CFF58 mov edx, [0x009600FC]
    c.ecx = c.esp + 0x44u;  // 002CFF5E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 002CFF62 push ecx
    Push(c, c.edx);  // 002CFF63 push edx
    c.eax = c.esp + 0x28u;  // 002CFF64 lea eax, [esp+0x28]
    Push(c, c.eax);  // 002CFF68 push eax
    c.edi = 0x9600F8u;  // 002CFF69 mov edi, 0x9600F8
    CallAt(c, 0x0001F3F0, 0x002CFF73);  // 002CFF6E call 0x0001F3F0
    if (R32(c.esp + 0x5Cu) >= 0x10u) {  // 002CFF78 jb 0x002CFF87
        c.ecx = R32(c.esp + 0x48u);  // 002CFF7A mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 002CFF7E push ecx
        CallAt(c, 0x000428D0, 0x002CFF84);  // 002CFF7F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFF84 add esp, 0x04
    }
    W32(c.esp + 0x5Cu, c.ebp);  // 002CFF87 mov [esp+0x5C], ebp
    W32(c.esp + 0x58u, c.ebx);  // 002CFF8B mov [esp+0x58], ebx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 002CFF8F mov byte ptr [esp+0x48], bl
    goto loc_002CFFE6;  // 002CFF93 jmp 0x002CFFE6
loc_002CFF95:
    W32(c.esp + 0x78u, c.ebp);  // 002CFF95 mov [esp+0x78], ebp
    W32(c.esp + 0x74u, c.ebx);  // 002CFF99 mov [esp+0x74], ebx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 002CFF9D mov byte ptr [esp+0x64], bl
loc_002CFFA1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFFA1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFFA3 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFFA1;  // 002CFFA6 jnz 0x002CFFA1
    c.eax = c.eax - c.edx;  // 002CFFA8 sub eax, edx
    Push(c, c.eax);  // 002CFFAA push eax
    Push(c, 0x98B1A0u);  // 002CFFAB push 0x98B1A0
    c.ecx = c.esp + 0x68u;  // 002CFFB0 lea ecx, [esp+0x68]
    CallAt(c, 0x00015920, 0x002CFFB9);  // 002CFFB4 call 0x00015920
    c.ecx = c.esp + 0x60u;  // 002CFFB9 lea ecx, [esp+0x60]
    c.eax = 0x9600F8u;  // 002CFFBD mov eax, 0x9600F8
    CallAt(c, 0x0001F370, 0x002CFFC7);  // 002CFFC2 call 0x0001F370
    if (R32(c.esp + 0x78u) >= c.esi) {  // 002CFFCB jb 0x002CFFDA
        c.edx = R32(c.esp + 0x64u);  // 002CFFCD mov edx, [esp+0x64]
        Push(c, c.edx);  // 002CFFD1 push edx
        CallAt(c, 0x000428D0, 0x002CFFD7);  // 002CFFD2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFFD7 add esp, 0x04
    }
    W32(c.esp + 0x78u, c.ebp);  // 002CFFDA mov [esp+0x78], ebp
    W32(c.esp + 0x74u, c.ebx);  // 002CFFDE mov [esp+0x74], ebx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 002CFFE2 mov byte ptr [esp+0x64], bl
loc_002CFFE6:
    c.esi = c.esp + 0x98u;  // 002CFFE6 lea esi, [esp+0x98]
    CallAt(c, 0x002B86B0, 0x002CFFF2);  // 002CFFED call 0x002B86B0
    if (c.eax != c.ebx) goto loc_002CFD80;  // 002CFFF4 jnz 0x002CFD80
loc_002CFFFA:
    c.eax = R32(0x9600FCu);  // 002CFFFA mov eax, [0x009600FC]
    return Jump(c, 0x002D0001);  // 002CFFFF runs on into 002D0001
}

// Func_002D0001 (002D0001): not in the symbol list
void Func_002D0001(X86Context& c) {
    c.ebp = Pop(c);  // 002D0001 pop ebp
    return Jump(c, 0x002D0002);  // 002D0001 runs on into 002D0002
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00042C70) { decomp::exact::Func_00042C70(ctx); }
DECOMP_FUNC(00042C90) { decomp::exact::Func_00042C90(ctx); }
DECOMP_FUNC(000CB480) { decomp::exact::Func_000CB480(ctx); }
DECOMP_FUNC(000CB4D0) { decomp::exact::Func_000CB4D0(ctx); }
DECOMP_FUNC(000CB5F0) { decomp::exact::Func_000CB5F0(ctx); }
DECOMP_FUNC(000CB640) { decomp::exact::Func_000CB640(ctx); }
DECOMP_FUNC(000CB680) { decomp::exact::Func_000CB680(ctx); }
DECOMP_FUNC(00292F90) { decomp::exact::Func_00292F90(ctx); }
DECOMP_FUNC(00293620) { decomp::exact::Func_00293620(ctx); }
DECOMP_FUNC(00293E70) { decomp::exact::Func_00293E70(ctx); }
DECOMP_FUNC(00295E40) { decomp::exact::Func_00295E40(ctx); }
DECOMP_FUNC(00296050) { decomp::exact::Func_00296050(ctx); }
DECOMP_FUNC(002A9110) { decomp::exact::Func_002A9110(ctx); }
DECOMP_FUNC(002A9510) { decomp::exact::Func_002A9510(ctx); }
DECOMP_FUNC(002B0200) { decomp::exact::Func_002B0200(ctx); }
DECOMP_FUNC(002B9110) { decomp::exact::Func_002B9110(ctx); }
DECOMP_FUNC(002CFCB0) { decomp::exact::Func_002CFCB0(ctx); }
DECOMP_FUNC(002D0001) { decomp::exact::Func_002D0001(ctx); }
