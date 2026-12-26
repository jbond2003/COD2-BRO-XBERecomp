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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// FE_SplitPlayTime (0030D140)
// FE_SplitPlayTime: seconds of play (at most 359999) split into days, hours, minutes and seconds written through
// the four pointers. eax the seconds' pointer, ecx the seconds, edx the minutes' pointer
void FE_SplitPlayTime(X86Context& c) {
    Push(c, c.esi);  // 0030D140 push esi
    c.esi = c.eax;  // 0030D141 mov esi, eax
    if (int32_t(c.esi) > int32_t(0x57E3Fu)) {  // 0030D149 jle 0x0030D150
        c.esi = 0x57E3Fu;  // 0030D14B mov esi, 0x57E3F
    }
    c.eax = c.esi;  // 0030D150 mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030D152 cdq
    c.ecx = 0x15180u;  // 0030D153 mov ecx, 0x15180
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x30D158, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30D158, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30D158, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030D158 idiv ecx
    c.eax = 0xC22E4507u;  // 0030D15A mov eax, 0xC22E4507
    c.ecx = c.edx;  // 0030D15F mov ecx, edx
    c.esi = c.esi - c.ecx;  // 0030D161 sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030D163 imul esi
    c.edx = c.edx + c.esi;  // 0030D165 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 16u);  // 0030D167 sar edx, 0x10
    c.eax = c.edx;  // 0030D16A mov eax, edx
    c.eax = c.eax >> 31u;  // 0030D16C shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030D16F add eax, edx
    c.edx = R32(c.esp + 0x14u);  // 0030D171 mov edx, [esp+0x14]
    W32(c.edx, c.eax);  // 0030D175 mov [edx], eax
    c.eax = c.ecx;  // 0030D177 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030D179 cdq
    c.esi = 0xE10u;  // 0030D17A mov esi, 0xE10
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x30D17F, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30D17F, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30D17F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030D17F idiv esi
    c.eax = 0x91A2B3C5u;  // 0030D181 mov eax, 0x91A2B3C5
    c.esi = c.edx;  // 0030D186 mov esi, edx
    c.ecx = c.ecx - c.esi;  // 0030D188 sub ecx, esi
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030D18A imul ecx
    c.edx = c.edx + c.ecx;  // 0030D18C add edx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0030D18E mov ecx, [esp+0x10]
    c.edx = uint32_t(int32_t(c.edx) >> 11u);  // 0030D192 sar edx, 0x0B
    c.eax = c.edx;  // 0030D195 mov eax, edx
    c.eax = c.eax >> 31u;  // 0030D197 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030D19A add eax, edx
    W32(c.ecx, c.eax);  // 0030D19C mov [ecx], eax
    c.eax = c.esi;  // 0030D19E mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030D1A0 cdq
    c.ecx = 0x3Cu;  // 0030D1A1 mov ecx, 0x3C
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x30D1A6, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30D1A6, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30D1A6, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030D1A6 idiv ecx
    c.eax = 0x88888889u;  // 0030D1A8 mov eax, 0x88888889
    c.ecx = c.edx;  // 0030D1AD mov ecx, edx
    c.esi = c.esi - c.ecx;  // 0030D1AF sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030D1B1 imul esi
    c.edx = c.edx + c.esi;  // 0030D1B3 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0030D1B5 sar edx, 0x05
    c.eax = c.edx;  // 0030D1B8 mov eax, edx
    c.eax = c.eax >> 31u;  // 0030D1BA shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030D1BD add eax, edx
    c.edx = R32(c.esp + 0xCu);  // 0030D1BF mov edx, [esp+0x0C]
    W32(c.edx, c.eax);  // 0030D1C3 mov [edx], eax
    c.eax = R32(c.esp + 0x8u);  // 0030D1C5 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 0030D1C9 mov [eax], ecx
    c.esi = Pop(c);  // 0030D1CB pop esi
    return Ret(c, 0x10);  // 0030D1CC ret 0x10
}

// FE_BonusConceptReleaseImage (0030DAA0)
// the bonus concepts' picture dropped (texture +0xcc cleared, file +0xc4, buffer +0xc8)
void FE_BonusConceptReleaseImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0030DAA0 push edi
    CallAt(c, 0x00064660, 0x0030DAA6);  // 0030DAA1 call 0x00064660
    c.eax = R32(c.esi + 0xCCu);  // 0030DAA6 mov eax, [esi+0xCC]
    c.edi = 0u;  // 0030DAAC xor edi, edi
    if (c.eax != c.edi) {  // 0030DAB0 jz 0x0030DABB
        Push(c, c.eax);  // 0030DAB2 push eax
        CallAt(c, 0x00063630, 0x0030DAB8);  // 0030DAB3 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030DAB8 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xC4u);  // 0030DABB mov eax, [esi+0xC4]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xCCu, c.edi);  // 0030DAC4 mov [esi+0xCC], edi
    if (ua == ub) goto loc_0030DAE8;  // 0030DACA jz 0x0030DAE8
    Push(c, c.eax);  // 0030DACC push eax
    CallAt(c, 0x000CAC90, 0x0030DAD2);  // 0030DACD call 0x000CAC90
    c.eax = R32(c.esi + 0xC8u);  // 0030DAD2 mov eax, [esi+0xC8]
    c.esp = c.esp + 0x4u;  // 0030DAD8 add esp, 0x04
    if (c.eax == c.edi) goto loc_0030DAE8;  // 0030DADD jz 0x0030DAE8
    Push(c, c.eax);  // 0030DADF push eax
    CallAt(c, 0x000939B0, 0x0030DAE5);  // 0030DAE0 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030DAE5 add esp, 0x04
loc_0030DAE8:
    W32(c.esi + 0xC8u, c.edi);  // 0030DAE8 mov [esi+0xC8], edi
    c.edi = Pop(c);  // 0030DAEE pop edi
    return Ret(c);  // 0030DAEF ret
}

// FE_BonusVehicleReleaseImage (0030DB00)
// the bonus vehicles' picture dropped (texture +0x94 cleared, file +0x8c, buffer +0x90)
void FE_BonusVehicleReleaseImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0030DB00 push edi
    CallAt(c, 0x00064660, 0x0030DB06);  // 0030DB01 call 0x00064660
    c.eax = R32(c.esi + 0x94u);  // 0030DB06 mov eax, [esi+0x94]
    c.edi = 0u;  // 0030DB0C xor edi, edi
    if (c.eax != c.edi) {  // 0030DB10 jz 0x0030DB1B
        Push(c, c.eax);  // 0030DB12 push eax
        CallAt(c, 0x00063630, 0x0030DB18);  // 0030DB13 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030DB18 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8Cu);  // 0030DB1B mov eax, [esi+0x8C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x94u, c.edi);  // 0030DB24 mov [esi+0x94], edi
    if (ua == ub) goto loc_0030DB48;  // 0030DB2A jz 0x0030DB48
    Push(c, c.eax);  // 0030DB2C push eax
    CallAt(c, 0x000CAC90, 0x0030DB32);  // 0030DB2D call 0x000CAC90
    c.eax = R32(c.esi + 0x90u);  // 0030DB32 mov eax, [esi+0x90]
    c.esp = c.esp + 0x4u;  // 0030DB38 add esp, 0x04
    if (c.eax == c.edi) goto loc_0030DB48;  // 0030DB3D jz 0x0030DB48
    Push(c, c.eax);  // 0030DB3F push eax
    CallAt(c, 0x000939B0, 0x0030DB45);  // 0030DB40 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030DB45 add esp, 0x04
loc_0030DB48:
    W32(c.esi + 0x90u, c.edi);  // 0030DB48 mov [esi+0x90], edi
    c.edi = Pop(c);  // 0030DB4E pop edi
    return Ret(c);  // 0030DB4F ret
}

// FE_BonusWeaponReleaseImage (0030DB60)
// the bonus weapons' picture dropped (texture +0xb8 cleared, file +0xb0, buffer +0xb4)
void FE_BonusWeaponReleaseImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0030DB60 push edi
    CallAt(c, 0x00064660, 0x0030DB66);  // 0030DB61 call 0x00064660
    c.eax = R32(c.esi + 0xB8u);  // 0030DB66 mov eax, [esi+0xB8]
    c.edi = 0u;  // 0030DB6C xor edi, edi
    if (c.eax != c.edi) {  // 0030DB70 jz 0x0030DB7B
        Push(c, c.eax);  // 0030DB72 push eax
        CallAt(c, 0x00063630, 0x0030DB78);  // 0030DB73 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030DB78 add esp, 0x04
    }
    c.eax = R32(c.esi + 0xB0u);  // 0030DB7B mov eax, [esi+0xB0]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xB8u, c.edi);  // 0030DB84 mov [esi+0xB8], edi
    if (ua == ub) goto loc_0030DBA8;  // 0030DB8A jz 0x0030DBA8
    Push(c, c.eax);  // 0030DB8C push eax
    CallAt(c, 0x000CAC90, 0x0030DB92);  // 0030DB8D call 0x000CAC90
    c.eax = R32(c.esi + 0xB4u);  // 0030DB92 mov eax, [esi+0xB4]
    c.esp = c.esp + 0x4u;  // 0030DB98 add esp, 0x04
    if (c.eax == c.edi) goto loc_0030DBA8;  // 0030DB9D jz 0x0030DBA8
    Push(c, c.eax);  // 0030DB9F push eax
    CallAt(c, 0x000939B0, 0x0030DBA5);  // 0030DBA0 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030DBA5 add esp, 0x04
loc_0030DBA8:
    W32(c.esi + 0xB4u, c.edi);  // 0030DBA8 mov [esi+0xB4], edi
    c.edi = Pop(c);  // 0030DBAE pop edi
    return Ret(c);  // 0030DBAF ret
}

// FE_BonusCharacterSetText (0030DBC0)
// FE_BonusCharacterSetText (esi the menu): the character's three texts, each the item number printed into the game's
// 0x20-byte frame: its name (0x82b7b4) into the text +0x68, its two descriptions (0x82b7a0, 0x82b78c) into the texts
// +0x6c and +0x70 by their +0x140 method (width 300, no limit)
void FE_BonusCharacterSetText(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030DBC0 movsx eax, word ptr [esi+0x22]
    c.esp = c.esp - 0x20u;  // 0030DBC4 sub esp, 0x20
    c.eax = c.eax + 1u;  // 0030DBC7 inc eax
    Push(c, c.eax);  // 0030DBC8 push eax
    c.ecx = c.esp + 0x4u;  // 0030DBC9 lea ecx, [esp+0x04]
    Push(c, 0x82B7B4u);  // 0030DBCD push 0x82B7B4
    Push(c, c.ecx);  // 0030DBD2 push ecx
    CallAt(c, 0x001EE901, 0x0030DBD8);  // 0030DBD3 call 0x001EE901
    c.ecx = R32(c.esi + 0x68u);  // 0030DBD8 mov ecx, [esi+0x68]
    c.edx = R32(c.ecx);  // 0030DBDB mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 0030DBDD add esp, 0x0C
    c.eax = c.esp;  // 0030DBE0 lea eax, [esp]
    Push(c, c.eax);  // 0030DBE3 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030DBE7);  // 0030DBE4 call [edx+0x6C]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030DBE7 movsx ecx, word ptr [esi+0x22]
    c.ecx = c.ecx + 1u;  // 0030DBEB inc ecx
    Push(c, c.ecx);  // 0030DBEC push ecx
    c.edx = c.esp + 0x4u;  // 0030DBED lea edx, [esp+0x04]
    Push(c, 0x82B7A0u);  // 0030DBF1 push 0x82B7A0
    Push(c, c.edx);  // 0030DBF6 push edx
    CallAt(c, 0x001EE901, 0x0030DBFC);  // 0030DBF7 call 0x001EE901
    c.ecx = R32(c.esi + 0x6Cu);  // 0030DBFC mov ecx, [esi+0x6C]
    c.eax = R32(c.ecx);  // 0030DBFF mov eax, [ecx]
    c.esp = c.esp + 0xCu;  // 0030DC01 add esp, 0x0C
    Push(c, 0xBF800000u);  // 0030DC04 push 0xBF800000
    Push(c, 0x12Cu);  // 0030DC09 push 0x12C
    c.edx = c.esp + 0x8u;  // 0030DC0E lea edx, [esp+0x08]
    Push(c, c.edx);  // 0030DC12 push edx
    CallAt(c, R32(c.eax + 0x140u), 0x0030DC19);  // 0030DC13 call [eax+0x140]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030DC19 movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 1u;  // 0030DC1D inc eax
    Push(c, c.eax);  // 0030DC1E push eax
    c.ecx = c.esp + 0x4u;  // 0030DC1F lea ecx, [esp+0x04]
    Push(c, 0x82B78Cu);  // 0030DC23 push 0x82B78C
    Push(c, c.ecx);  // 0030DC28 push ecx
    CallAt(c, 0x001EE901, 0x0030DC2E);  // 0030DC29 call 0x001EE901
    c.ecx = R32(c.esi + 0x70u);  // 0030DC2E mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 0030DC31 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 0030DC33 add esp, 0x0C
    Push(c, 0xBF800000u);  // 0030DC36 push 0xBF800000
    Push(c, 0x12Cu);  // 0030DC3B push 0x12C
    c.eax = c.esp + 0x8u;  // 0030DC40 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0030DC44 push eax
    CallAt(c, R32(c.edx + 0x140u), 0x0030DC4B);  // 0030DC45 call [edx+0x140]
    c.esp = c.esp + 0x20u;  // 0030DC4B add esp, 0x20
    return Ret(c);  // 0030DC4E ret
}

// FE_BonusMainReleaseImage (0030DCC0)
// the bonus materials' picture dropped (texture +0x90 left as it is, file +0x88, buffer +0x8c)
void FE_BonusMainReleaseImage(X86Context& c) {
    CallAt(c, 0x00064660, 0x0030DCC5);  // 0030DCC0 call 0x00064660
    c.eax = R32(c.esi + 0x90u);  // 0030DCC5 mov eax, [esi+0x90]
    if (c.eax != 0) {  // 0030DCCD jz 0x0030DCD8
        Push(c, c.eax);  // 0030DCCF push eax
        CallAt(c, 0x00063630, 0x0030DCD5);  // 0030DCD0 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030DCD5 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x88u);  // 0030DCD8 mov eax, [esi+0x88]
    if (c.eax == 0xFFFFFFFFu) goto loc_0030DCFF;  // 0030DCE1 jz 0x0030DCFF
    Push(c, c.eax);  // 0030DCE3 push eax
    CallAt(c, 0x000CAC90, 0x0030DCE9);  // 0030DCE4 call 0x000CAC90
    c.eax = R32(c.esi + 0x8Cu);  // 0030DCE9 mov eax, [esi+0x8C]
    c.esp = c.esp + 0x4u;  // 0030DCEF add esp, 0x04
    if (c.eax == 0) goto loc_0030DCFF;  // 0030DCF4 jz 0x0030DCFF
    Push(c, c.eax);  // 0030DCF6 push eax
    CallAt(c, 0x000939B0, 0x0030DCFC);  // 0030DCF7 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030DCFC add esp, 0x04
loc_0030DCFF:
    W32(c.esi + 0x8Cu, 0x0u);  // 0030DCFF mov dword ptr [esi+0x8C], 0x00
    return Ret(c);  // 0030DD09 ret
}

// UITextLine_Dtor (003158A0)
// a text line's destructor: its block (+0x18) freed, its text (+0x14) released; eax the release's
void UITextLine_Dtor(X86Context& c) {
    Push(c, c.esi);  // 003158A0 push esi
    c.esi = c.ecx;  // 003158A1 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 003158A3 mov eax, [esi+0x18]
    if (c.eax != 0) {  // 003158A8 jz 0x003158BA
        Push(c, c.eax);  // 003158AA push eax
        CallAt(c, 0x000428D0, 0x003158B0);  // 003158AB call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003158B0 add esp, 0x04
        W32(c.esi + 0x18u, 0x0u);  // 003158B3 mov dword ptr [esi+0x18], 0x00
    }
    c.ecx = c.esi + 0x14u;  // 003158BA lea ecx, [esi+0x14]
    c.esi = Pop(c);  // 003158BD pop esi
    return Jump(c, 0x0011D640);  // 003158BE jmp 0x0011D640
}

// UITextLine_Construct (003158D0)
// a text line's constructor (the line in ecx): its text (+0x14) made and set to "" (0x82dfeb), its position (+4) set
// to the constant at 0x922eb8 and then (0, 0, 0), +0 to 8, its block (+0x18) cleared; returns the line
void UITextLine_Construct(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 003158D0 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 003158D3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 003158DB push esi
    c.esi = c.ecx;  // 003158DC mov esi, ecx
    Push(c, c.edi);  // 003158DE push edi
    c.edi = c.esi + 0x14u;  // 003158DF lea edi, [esi+0x14]
    Push(c, 0x0u);  // 003158E2 push 0x00
    c.ecx = c.edi;  // 003158E4 mov ecx, edi
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 003158E6 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 003158EB movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 003158F0 movss [esi+0x0C], xmm0
    CallAt(c, 0x0011D5D0, 0x003158FA);  // 003158F5 call 0x0011D5D0
    Push(c, 0x82DFEBu);  // 003158FA push 0x82DFEB
    c.ecx = c.edi;  // 003158FF mov ecx, edi
    CallAt(c, 0x0011DD20, 0x00315906);  // 00315901 call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 00315906 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00315909 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0031590F mov eax, [esp+0x08]
    W32(c.esi + 0x4u, c.eax);  // 00315913 mov [esi+0x04], eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00315916 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 0031591C mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00315920 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00315926 mov edx, [esp+0x10]
    W32(c.esi + 0x8u, c.ecx);  // 0031592A mov [esi+0x08], ecx
    c.edi = Pop(c);  // 0031592D pop edi
    W32(c.esi + 0xCu, c.edx);  // 0031592E mov [esi+0x0C], edx
    W32(c.esi, 0x8u);  // 00315931 mov dword ptr [esi], 0x08
    W32(c.esi + 0x18u, 0x0u);  // 00315937 mov dword ptr [esi+0x18], 0x00
    c.eax = c.esi;  // 0031593E mov eax, esi
    c.esi = Pop(c);  // 00315940 pop esi
    c.esp = c.esp + 0xCu;  // 00315941 add esp, 0x0C
    return Ret(c);  // 00315944 ret
}

// UITextBase_CopyFrom (003159C0)
// UITextBase_CopyFrom (thiscall: the text; the source, ret 4): the element's fields (+4..+0x10) copied, the text's
// own block (+0x14, 16 bytes) freed and copied anew, the type (+0x18), the text (+0x1c, a script string assigned by
// 0x11d600), the position, scale and the vectors at +0x2c..+0x4c, +0x50, the name (+0x54), +0x58 and +0x5c copied
void UITextBase_CopyFrom(X86Context& c) {
    Push(c, c.ebx);  // 003159C0 push ebx
    Push(c, c.esi);  // 003159C1 push esi
    c.esi = c.ecx;  // 003159C2 mov esi, ecx
    Push(c, c.edi);  // 003159C4 push edi
    c.edi = R32(c.esp + 0x10u);  // 003159C5 mov edi, [esp+0x10]
    c.eax = R32(c.edi + 0x4u);  // 003159C9 mov eax, [edi+0x04]
    W32(c.esi + 0x4u, c.eax);  // 003159CC mov [esi+0x04], eax
    c.ecx = R32(c.edi + 0x8u);  // 003159CF mov ecx, [edi+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 003159D2 mov [esi+0x08], ecx
    c.edx = R32(c.edi + 0xCu);  // 003159D5 mov edx, [edi+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 003159D8 mov [esi+0x0C], edx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x10u)));  // 003159DB mov al, byte ptr [edi+0x10]
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 003159DE mov byte ptr [esi+0x10], al
    c.eax = R32(c.esi + 0x14u);  // 003159E1 mov eax, [esi+0x14]
    c.ebx = 0u;  // 003159E4 xor ebx, ebx
    if (c.eax != c.ebx) {  // 003159E8 jz 0x003159F6
        Push(c, c.eax);  // 003159EA push eax
        CallAt(c, 0x000428D0, 0x003159F0);  // 003159EB call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003159F0 add esp, 0x04
        W32(c.esi + 0x14u, c.ebx);  // 003159F3 mov [esi+0x14], ebx
    }
    if (R32(c.edi + 0x14u) != c.ebx) {  // 003159F9 jz 0x00315A30
        Push(c, 0x10u);  // 003159FB push 0x10
        CallAt(c, 0x00042C10, 0x00315A02);  // 003159FD call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00315A02 add esp, 0x04
        if (c.eax != c.ebx) {  // 00315A07 jz 0x00315A29
            c.ecx = R32(c.edi + 0x14u);  // 00315A09 mov ecx, [edi+0x14]
            c.ebx = R32(c.ecx);  // 00315A0C mov ebx, [ecx]
            c.edx = c.eax;  // 00315A0E mov edx, eax
            W32(c.edx, c.ebx);  // 00315A10 mov [edx], ebx
            c.ebx = R32(c.ecx + 0x4u);  // 00315A12 mov ebx, [ecx+0x04]
            W32(c.edx + 0x4u, c.ebx);  // 00315A15 mov [edx+0x04], ebx
            c.ebx = R32(c.ecx + 0x8u);  // 00315A18 mov ebx, [ecx+0x08]
            W32(c.edx + 0x8u, c.ebx);  // 00315A1B mov [edx+0x08], ebx
            c.ecx = R32(c.ecx + 0xCu);  // 00315A1E mov ecx, [ecx+0x0C]
            W32(c.edx + 0xCu, c.ecx);  // 00315A21 mov [edx+0x0C], ecx
            W32(c.esi + 0x14u, c.eax);  // 00315A24 mov [esi+0x14], eax
            goto loc_00315A33;  // 00315A27 jmp 0x00315A33
        }
        c.eax = 0u;  // 00315A29 xor eax, eax
        W32(c.esi + 0x14u, c.eax);  // 00315A2B mov [esi+0x14], eax
        goto loc_00315A33;  // 00315A2E jmp 0x00315A33
    }
    W32(c.esi + 0x14u, c.ebx);  // 00315A30 mov [esi+0x14], ebx
loc_00315A33:
    c.edx = R32(c.edi + 0x18u);  // 00315A33 mov edx, [edi+0x18]
    c.eax = c.edi + 0x1Cu;  // 00315A36 lea eax, [edi+0x1C]
    Push(c, c.eax);  // 00315A39 push eax
    c.ecx = c.esi + 0x1Cu;  // 00315A3A lea ecx, [esi+0x1C]
    W32(c.esi + 0x18u, c.edx);  // 00315A3D mov [esi+0x18], edx
    CallAt(c, 0x0011D600, 0x00315A45);  // 00315A40 call 0x0011D600
    c.ecx = c.edi + 0x20u;  // 00315A45 lea ecx, [edi+0x20]
    c.eax = R32(c.ecx);  // 00315A48 mov eax, [ecx]
    c.edx = c.esi + 0x20u;  // 00315A4A lea edx, [esi+0x20]
    W32(c.edx, c.eax);  // 00315A4D mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00315A4F mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00315A52 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00315A55 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00315A58 mov [edx+0x08], ecx
    c.edx = c.edi + 0x2Cu;  // 00315A5B lea edx, [edi+0x2C]
    c.ecx = R32(c.edx);  // 00315A5E mov ecx, [edx]
    c.eax = c.esi + 0x2Cu;  // 00315A60 lea eax, [esi+0x2C]
    W32(c.eax, c.ecx);  // 00315A63 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00315A65 mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00315A68 mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 00315A6B mov edx, [edx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00315A6E mov [eax+0x08], edx
    c.eax = c.edi + 0x38u;  // 00315A71 lea eax, [edi+0x38]
    c.edx = R32(c.eax);  // 00315A74 mov edx, [eax]
    c.ecx = c.esi + 0x38u;  // 00315A76 lea ecx, [esi+0x38]
    W32(c.ecx, c.edx);  // 00315A79 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00315A7B mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00315A7E mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00315A81 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 00315A84 mov [ecx+0x08], eax
    c.ecx = c.edi + 0x44u;  // 00315A87 lea ecx, [edi+0x44]
    c.eax = R32(c.ecx);  // 00315A8A mov eax, [ecx]
    c.edx = c.esi + 0x44u;  // 00315A8C lea edx, [esi+0x44]
    W32(c.edx, c.eax);  // 00315A8F mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00315A91 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00315A94 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00315A97 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00315A9A mov [edx+0x08], ecx
    c.edx = R32(c.edi + 0x50u);  // 00315A9D mov edx, [edi+0x50]
    c.eax = c.edi + 0x54u;  // 00315AA0 lea eax, [edi+0x54]
    Push(c, c.eax);  // 00315AA3 push eax
    c.ecx = c.esi + 0x54u;  // 00315AA4 lea ecx, [esi+0x54]
    W32(c.esi + 0x50u, c.edx);  // 00315AA7 mov [esi+0x50], edx
    CallAt(c, 0x0011D600, 0x00315AAF);  // 00315AAA call 0x0011D600
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x5Cu)));  // 00315AAF mov cl, byte ptr [edi+0x5C]
    W8(c.esi + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 00315AB2 mov byte ptr [esi+0x5C], cl
    c.edx = R32(c.edi + 0x58u);  // 00315AB5 mov edx, [edi+0x58]
    c.edi = Pop(c);  // 00315AB8 pop edi
    W32(c.esi + 0x58u, c.edx);  // 00315AB9 mov [esi+0x58], edx
    c.esi = Pop(c);  // 00315ABC pop esi
    c.ebx = Pop(c);  // 00315ABD pop ebx
    return Ret(c, 0x4);  // 00315ABE ret 0x04
}

// UIPicture_ScaleXForAspect (003166A0)
// a picture's x squeezed or stretched for the screen's aspect about a centre (xmm0): each quad's 4 vertex xs (+0x40,
// 0x14 a vertex) and the picture's x (+0x14) become (x - centre) * scale + centre, scale 0.75 (0x83eb58) when wide
// (al), else 4/3 (0x83eb80). eax the quad count, or the last quad's pointer
void UIPicture_ScaleXForAspect(X86Context& c) {
    uint32_t ua = 0;
    ua = (c.eax & 0xFF);
    LoadSS(c, 1, R32(0x83EB58u));  // 003166A2 movss xmm1, dword ptr [0x0083EB58]
    if (ua == 0) {  // 003166AA jnz 0x003166B4
        LoadSS(c, 1, R32(0x83EB80u));  // 003166AC movss xmm1, dword ptr [0x0083EB80]
    }
    c.eax = R32(c.edx + 0x28u);  // 003166B4 mov eax, [edx+0x28]
    c.ecx = 0u;  // 003166B7 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_00316726;  // 003166BB jbe 0x00316726
    // 003166BD lea ecx, [ecx] (filler)
loc_003166C0:
    c.eax = R32(c.edx + 0x20u);  // 003166C0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.ecx * 4);  // 003166C3 mov eax, [eax+ecx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 003166C6 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003166CB subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003166CF mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003166D3 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 003166D7 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 003166DC movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003166E1 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003166E5 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003166E9 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 003166ED movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 003166F2 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003166F7 subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 003166FB mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 003166FF addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00316703 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00316708 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031670D subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00316711 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00316715 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00316719 movss [eax+0x7C], xmm2
    c.eax = R32(c.edx + 0x28u);  // 0031671E mov eax, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00316721 inc ecx
    if (c.ecx < c.eax) goto loc_003166C0;  // 00316724 jb 0x003166C0
loc_00316726:
    LoadSS(c, 2, R32(c.edx + 0x14u));  // 00316726 movss xmm2, dword ptr [edx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0031672B subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0031672F mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00316733 addss xmm2, xmm0
    W32(c.edx + 0x14u, c.xmm[2].u[0]);  // 00316737 movss [edx+0x14], xmm2
    return Ret(c);  // 0031673C ret
}

// MissionSuccessFailMenu_ReloadCheckpoint (003307A0)
// MissionSuccessFailMenu_ReloadCheckpoint: in the reload mode (0x8dd1cf) the same as a retry, al 1; else the front
// end's screen 7 put in mode 4, the game paused (0x95f919, cl_paused 1) and screen 7 opened (+0xc); al 0
void MissionSuccessFailMenu_ReloadCheckpoint(X86Context& c) {
    if (uint32_t(R8(0x8DD1CFu)) == 0x1u) {  // 003307A7 jnz 0x003307D1
        Push(c, 0x1u);  // 003307A9 push 0x01
        Push(c, 0x82E058u);  // 003307AB push 0x82E058
        Push(c, 0x82C89Cu);  // 003307B0 push 0x82C89C
        W8(0x95EE08u, uint8_t(0x1u));  // 003307B5 mov byte ptr [0x0095EE08], 0x01
        CallAt(c, 0x0029C030, 0x003307C1);  // 003307BC call 0x0029C030
        c.esp = c.esp + 0xCu;  // 003307C1 add esp, 0x0C
        c.eax = 0x82C894u;  // 003307C4 mov eax, 0x82C894
        CallAt(c, 0x002B1EB0, 0x003307CE);  // 003307C9 call 0x002B1EB0
        SetLow8(c.eax, 0x1u);  // 003307CE mov al, 0x01
        return Ret(c);  // 003307D0 ret
    }
    c.eax = R32(0x95F8FCu);  // 003307D1 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003307D6 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003307D9 mov edx, [ecx+0x1C]
    Push(c, c.esi);  // 003307DC push esi
    Push(c, 0x1u);  // 003307DD push 0x01
    W32(c.edx + 0x48u, 0x4u);  // 003307DF mov dword ptr [edx+0x48], 0x04
    c.esi = R32(0x95F8FCu);  // 003307E6 mov esi, [0x0095F8FC]
    Push(c, 0x82E058u);  // 003307EC push 0x82E058
    Push(c, 0x82CA00u);  // 003307F1 push 0x82CA00
    W8(0x95F919u, uint8_t(0x1u));  // 003307F6 mov byte ptr [0x0095F919], 0x01
    CallAt(c, 0x0029C030, 0x00330802);  // 003307FD call 0x0029C030
    c.eax = R32(c.esi);  // 00330802 mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 00330804 add esp, 0x0C
    Push(c, 0x7u);  // 00330807 push 0x07
    c.ecx = c.esi;  // 00330809 mov ecx, esi
    CallAt(c, R32(c.eax + 0xCu), 0x0033080E);  // 0033080B call [eax+0x0C]
    SetLow8(c.eax, 0u);  // 0033080E xor al, al
    c.esi = Pop(c);  // 00330810 pop esi
    return Ret(c);  // 00330811 ret
}

// FE_CheckStartupStorage (003346E0)
// FE_CheckStartupStorage (the screen, ret 4): at start up the save device checked: the profile's devices read
// (0x31acf0), the device 8 selected (0xd0c90) and its free space read into the game's frame (0xd1b40, 8 words, the
// device flag the seventh); without a device (MemDlg_CheckSaveDevice) the dialog's screen manager refreshed
// (0x31f6e0) and the screens (0x95f8f8) told (+0xc with 0); then with room (MemDlg_CheckFreeSpace, the screen, al the
// flag) the profile's +0x11e4 cleared and the same refresh
void FE_CheckStartupStorage(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x40u;  // 003346E0 sub esp, 0x40
    c.eax = R32(0x95F480u);  // 003346E3 mov eax, [0x0095F480]
    Push(c, c.esi);  // 003346E8 push esi
    Push(c, c.edi);  // 003346E9 push edi
    W8(0x8D50DDu, uint8_t(0x0u));  // 003346EA mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x003346F6);  // 003346F1 call 0x0031ACF0
    c.eax = 0u;  // 003346F6 xor eax, eax
    W32(c.esp + 0x8u, c.eax);  // 003346F8 mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 003346FC mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 00334700 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.eax);  // 00334704 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 00334708 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 0033470C mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 00334710 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 00334714 mov [esp+0x24], eax
    c.ecx = 0x8u;  // 00334718 mov ecx, 0x08
    c.esi = c.esp + 0x8u;  // 0033471D lea esi, [esp+0x08]
    c.edi = c.esp + 0x28u;  // 00334721 lea edi, [esp+0x28]
    Push(c, 0x8u);  // 00334725 push 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 00334727 rep movsd
    CallAt(c, 0x000D0C90, 0x0033472E);  // 00334729 call 0x000D0C90
    c.ecx = c.esp + 0x2Cu;  // 0033472E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00334732 push ecx
    CallAt(c, 0x000D1B40, 0x00334738);  // 00334733 call 0x000D1B40
    c.edi = R32(c.esp + 0x48u);  // 00334738 mov edi, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0033473C add esp, 0x08
    SetLow8(c.edx, (c.edi != 0) ? 1u : 0u);  // 00334741 setnz dl
    Push(c, c.edx);  // 00334744 push edx
    CallAt(c, 0x003345D0, 0x0033474A);  // 00334745 call 0x003345D0
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0033474C pop edi
    c.esi = Pop(c);  // 0033474D pop esi
    if (ua == 0) {  // 0033474E jnz 0x00334767
        c.eax = R32(0x95F900u);  // 00334750 mov eax, [0x0095F900]
        CallAt(c, 0x0031F6E0, 0x0033475A);  // 00334755 call 0x0031F6E0
        c.ecx = R32(0x95F8F8u);  // 0033475A mov ecx, [0x0095F8F8]
        c.eax = R32(c.ecx);  // 00334760 mov eax, [ecx]
        Push(c, 0x0u);  // 00334762 push 0x00
        CallAt(c, R32(c.eax + 0xCu), 0x00334767);  // 00334764 call [eax+0x0C]
    }
    c.edx = R32(c.esp + 0x38u);  // 00334767 mov edx, [esp+0x38]
    c.ecx = R32(c.esp + 0x44u);  // 0033476B mov ecx, [esp+0x44]
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 00334771 setnz al
    CallAt(c, 0x003344E0, 0x00334779);  // 00334774 call 0x003344E0
    if ((c.eax & 0xFF) != 0) {  // 0033477B jz 0x003347A1
        c.ecx = R32(0x95F480u);  // 0033477D mov ecx, [0x0095F480]
        W8(c.ecx + 0x11E4u, uint8_t(0x0u));  // 00334783 mov byte ptr [ecx+0x11E4], 0x00
        c.eax = R32(0x95F900u);  // 0033478A mov eax, [0x0095F900]
        CallAt(c, 0x0031F6E0, 0x00334794);  // 0033478F call 0x0031F6E0
        c.ecx = R32(0x95F8F8u);  // 00334794 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx);  // 0033479A mov edx, [ecx]
        Push(c, 0x0u);  // 0033479C push 0x00
        CallAt(c, R32(c.edx + 0xCu), 0x003347A1);  // 0033479E call [edx+0x0C]
    }
    c.esp = c.esp + 0x40u;  // 003347A1 add esp, 0x40
    return Ret(c, 0x4);  // 003347A4 ret 0x04
}

// ScrWaitBase_DeletingDtor (00013D60)
// ScrWaitBase_DeletingDtor (ecx the object; flags, popped): its vtable back to the base's (0x8317e4) and, with bit 0,
// freed into the pool at 0x95f494
void ScrWaitBase_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00013D65 push esi
    c.esi = c.ecx;  // 00013D66 mov esi, ecx
    W32(c.esi, 0x8317E4u);  // 00013D68 mov dword ptr [esi], 0x8317E4
    if ((ua & ub) != 0) {  // 00013D6E jz 0x00013D7C
        c.ecx = R32(0x95F494u);  // 00013D70 mov ecx, [0x0095F494]
        Push(c, c.esi);  // 00013D76 push esi
        CallAt(c, 0x00044910, 0x00013D7C);  // 00013D77 call 0x00044910
    }
    c.eax = c.esi;  // 00013D7C mov eax, esi
    c.esi = Pop(c);  // 00013D7E pop esi
    return Ret(c, 0x4);  // 00013D7F ret 0x04
}

// ScrNotify_DeletingDtor (000142C0)
// ScrNotify_DeletingDtor (ecx the object; flags, popped): destroyed (0x2fc230) and, with bit 0, freed into the pool at
// 0x95f494
void ScrNotify_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000142C0 push esi
    c.esi = c.ecx;  // 000142C1 mov esi, ecx
    CallAt(c, 0x002FC230, 0x000142C8);  // 000142C3 call 0x002FC230
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000142CD jz 0x000142DB
        c.ecx = R32(0x95F494u);  // 000142CF mov ecx, [0x0095F494]
        Push(c, c.esi);  // 000142D5 push esi
        CallAt(c, 0x00044910, 0x000142DB);  // 000142D6 call 0x00044910
    }
    c.eax = c.esi;  // 000142DB mov eax, esi
    c.esi = Pop(c);  // 000142DD pop esi
    return Ret(c, 0x4);  // 000142DE ret 0x04
}

// ScrStringHolder_DeletingDtor (00014C50)
// ScrStringHolder_DeletingDtor (ecx the object; flags, popped): its string (+0x0c) released (0x11d640), its vtable
// back to the base's (0x7f48c4) and, with bit 0, freed into the pool at 0x95f574
void ScrStringHolder_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00014C50 push esi
    c.esi = c.ecx;  // 00014C51 mov esi, ecx
    c.ecx = c.esi + 0xCu;  // 00014C53 lea ecx, [esi+0x0C]
    CallAt(c, 0x0011D640, 0x00014C5B);  // 00014C56 call 0x0011D640
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x7F48C4u);  // 00014C60 mov dword ptr [esi], 0x7F48C4
    if ((ua & ub) != 0) {  // 00014C66 jz 0x00014C74
        c.ecx = R32(0x95F574u);  // 00014C68 mov ecx, [0x0095F574]
        Push(c, c.esi);  // 00014C6E push esi
        CallAt(c, 0x00044910, 0x00014C74);  // 00014C6F call 0x00044910
    }
    c.eax = c.esi;  // 00014C74 mov eax, esi
    c.esi = Pop(c);  // 00014C76 pop esi
    return Ret(c, 0x4);  // 00014C77 ret 0x04
}

// UI_VMGetString (002AB920): the UI VM (0x93F7F8) asked (VM_Call 0x0C) with eax, ecx and the argument; without it
// ecx and eax get the strings 0x8344D0 and empty, and 0
void UI_VMGetString(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AB920 mov edx, [0x0093F7F8]
    if (c.edx != 0) {  // 002AB928 jz 0x002AB93C
        Push(c, c.eax);  // 002AB92A push eax
        c.eax = R32(c.esp + 0x8u);  // 002AB92B mov eax, [esp+0x08]
        Push(c, c.ecx);  // 002AB92F push ecx
        Push(c, c.eax);  // 002AB930 push eax
        Push(c, 0xCu);  // 002AB931 push 0x0C
        CallAt(c, 0x002A84E0, 0x002AB938);  // 002AB933 call 0x002A84E0
        c.esp = c.esp + 0x10u;  // 002AB938 add esp, 0x10
        return Ret(c);  // 002AB93B ret
    }
    W32(c.ecx, 0x8344D0u);  // 002AB93C mov dword ptr [ecx], 0x8344D0
    W32(c.eax, 0x82DFEBu);  // 002AB942 mov dword ptr [eax], 0x82DFEB
    c.eax = 0u;  // 002AB948 xor eax, eax
    return Ret(c);  // 002AB94A ret
}

// UI_EmptyUnused_2AB950 (002AB950)
void UI_EmptyUnused_2AB950(X86Context& c) {
    return Ret(c);  // 002AB950 ret
}

// UI_VMCall13 (002AC120): the UI VM (0x93F7F8) called (VM_Call 0x13) with eax
void UI_VMCall13(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC120 mov edx, [0x0093F7F8]
    Push(c, c.eax);  // 002AC126 push eax
    Push(c, 0x13u);  // 002AC127 push 0x13
    CallAt(c, 0x002A84E0, 0x002AC12E);  // 002AC129 call 0x002A84E0
    c.esp = c.esp + 0x8u;  // 002AC12E add esp, 0x08
    return Ret(c);  // 002AC131 ret
}

// UI_VMCall10 (002AC140): the UI VM (0x93F7F8) called (VM_Call 0x10)
void UI_VMCall10(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC140 mov edx, [0x0093F7F8]
    Push(c, 0x10u);  // 002AC146 push 0x10
    CallAt(c, 0x002A84E0, 0x002AC14D);  // 002AC148 call 0x002A84E0
    c.ecx = Pop(c);  // 002AC14D pop ecx
    return Ret(c);  // 002AC14E ret
}

// UI_VMCall0F (002AC150): the UI VM (0x93F7F8) called (VM_Call 0x0F)
void UI_VMCall0F(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC150 mov edx, [0x0093F7F8]
    Push(c, 0xFu);  // 002AC156 push 0x0F
    CallAt(c, 0x002A84E0, 0x002AC15D);  // 002AC158 call 0x002A84E0
    c.ecx = Pop(c);  // 002AC15D pop ecx
    return Ret(c);  // 002AC15E ret
}

// UI_VMCall0E (002AC160): the UI VM (0x93F7F8) called (VM_Call 0x0E)
void UI_VMCall0E(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC160 mov edx, [0x0093F7F8]
    Push(c, 0xEu);  // 002AC166 push 0x0E
    CallAt(c, 0x002A84E0, 0x002AC16D);  // 002AC168 call 0x002A84E0
    c.ecx = Pop(c);  // 002AC16D pop ecx
    return Ret(c);  // 002AC16E ret
}

// UI_VMCall0D (002AC170): the UI VM (0x93F7F8) called (VM_Call 0x0D)
void UI_VMCall0D(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC170 mov edx, [0x0093F7F8]
    Push(c, 0xDu);  // 002AC176 push 0x0D
    CallAt(c, 0x002A84E0, 0x002AC17D);  // 002AC178 call 0x002A84E0
    c.ecx = Pop(c);  // 002AC17D pop ecx
    return Ret(c);  // 002AC17E ret
}

// UI_VMCall02IfLoaded (002AC1E0): when the UI VM (0x93F7F8) is loaded it is called (VM_Call 2); else 0
void UI_VMCall02IfLoaded(X86Context& c) {
    c.edx = R32(0x93F7F8u);  // 002AC1E0 mov edx, [0x0093F7F8]
    if (c.edx == 0) {  // 002AC1E8 jnz 0x002AC1ED
        c.eax = 0u;  // 002AC1EA xor eax, eax
        return Ret(c);  // 002AC1EC ret
    }
    Push(c, 0x2u);  // 002AC1ED push 0x02
    CallAt(c, 0x002A84E0, 0x002AC1F4);  // 002AC1EF call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002AC1F4 add esp, 0x04
    return Ret(c);  // 002AC1F7 ret
}

// UI_EmptyUnused_2AC400 (002AC400)
void UI_EmptyUnused_2AC400(X86Context& c) {
    return Ret(c);  // 002AC400 ret
}

// UI_EmptyUnused_2AC410 (002AC410)
void UI_EmptyUnused_2AC410(X86Context& c) {
    return Ret(c);  // 002AC410 ret
}

// String_OrEmpty (002B5E80)
// String_OrEmpty (out, text): out gets the text, or the shared empty string 0x95f4dd when it is ""
void String_OrEmpty(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002B5E80 mov eax, [esp+0x08]
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 002B5E87 jnz 0x002B5E94
        c.eax = R32(c.esp + 0x4u);  // 002B5E89 mov eax, [esp+0x04]
        W32(c.eax, 0x95F4DDu);  // 002B5E8D mov dword ptr [eax], 0x95F4DD
        return Ret(c);  // 002B5E93 ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 002B5E94 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 002B5E98 mov [ecx], eax
    return Ret(c);  // 002B5E9A ret
}

// FE_FormatPlayTime (0030D0B0)
// FE_FormatPlayTime: a save's play time as "h:mm:ss" (va): the hours are its days (+0x34) times 24 plus its hours
// (+0x30), at most 999 (the days and hours then set to 41 and 15); minutes (+0x2c) and seconds (+0x28) below 10 get
// a leading "0" (the hours too). eax the string, ecx and edx as va leaves them
void FE_FormatPlayTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x34u);  // 0030D0B0 mov ecx, [eax+0x34]
    c.edx = R32(c.eax + 0x30u);  // 0030D0B3 mov edx, [eax+0x30]
    c.ecx = c.ecx + c.ecx * 2;  // 0030D0B6 lea ecx, [ecx+ecx*2]
    c.edx = c.edx + c.ecx * 8;  // 0030D0B9 lea edx, [edx+ecx*8]
    if (int32_t(c.edx) > int32_t(0x3E7u)) {  // 0030D0C2 jle 0x0030D0D7
        c.edx = 0x3E7u;  // 0030D0C4 mov edx, 0x3E7
        W32(c.eax + 0x34u, 0x29u);  // 0030D0C9 mov dword ptr [eax+0x34], 0x29
        W32(c.eax + 0x30u, 0xFu);  // 0030D0D0 mov dword ptr [eax+0x30], 0x0F
    }
    Push(c, c.ebx);  // 0030D0D7 push ebx
    Push(c, c.esi);  // 0030D0D8 push esi
    c.esi = R32(c.eax + 0x28u);  // 0030D0D9 mov esi, [eax+0x28]
    ua = c.esi; ub = 0x9u;
    Push(c, c.edi);  // 0030D0DF push edi
    c.ebx = 0x82DFEBu;  // 0030D0E0 mov ebx, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030D0E5 jnle 0x0030D0EC
        c.ebx = 0x82E098u;  // 0030D0E7 mov ebx, 0x82E098
    }
    c.eax = R32(c.eax + 0x2Cu);  // 0030D0EC mov eax, [eax+0x2C]
    ua = c.eax; ub = 0x9u;
    c.edi = 0x82DFEBu;  // 0030D0F2 mov edi, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030D0F7 jnle 0x0030D0FE
        c.edi = 0x82E098u;  // 0030D0F9 mov edi, 0x82E098
    }
    ua = c.edx; ub = 0x9u;
    c.ecx = 0x82DFEBu;  // 0030D101 mov ecx, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030D106 jnle 0x0030D10D
        c.ecx = 0x82E098u;  // 0030D108 mov ecx, 0x82E098
    }
    Push(c, c.esi);  // 0030D10D push esi
    Push(c, c.ebx);  // 0030D10E push ebx
    Push(c, c.eax);  // 0030D10F push eax
    Push(c, c.edi);  // 0030D110 push edi
    Push(c, c.edx);  // 0030D111 push edx
    Push(c, c.ecx);  // 0030D112 push ecx
    Push(c, 0x82ADB4u);  // 0030D113 push 0x82ADB4
    CallAt(c, 0x002A93D0, 0x0030D11D);  // 0030D118 call 0x002A93D0
    c.esp = c.esp + 0x1Cu;  // 0030D11D add esp, 0x1C
    c.edi = Pop(c);  // 0030D120 pop edi
    c.esi = Pop(c);  // 0030D121 pop esi
    c.ebx = Pop(c);  // 0030D122 pop ebx
    return Ret(c);  // 0030D123 ret
}

// UIText_SetLineSpacing (0030F880)
// a text's line spacing (+0x68, copied to +0x6c): the given one, or with -1 the height of the string at 0x82d764 in
// the text's font (+0x18: none for 7 and 8, else the font table at 0x95f8d4) at its scale (+0x38, +0x3c), measured
// into the game's own frame (the width in its local, the height in the argument's slot) and stored unsigned as a
// float. eax the height or the spacing
void UIText_SetLineSpacing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0030F880 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0030F881 mov eax, [esp+0x08]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0030F888 push esi
    c.esi = c.ecx;  // 0030F889 mov esi, ecx
    if (ua != ub) goto loc_0030F8E5;  // 0030F88B jnz 0x0030F8E5
    c.eax = R32(c.esi + 0x18u);  // 0030F88D mov eax, [esi+0x18]
    if (c.eax == 0x7u) goto loc_0030F8A3;  // 0030F893 jz 0x0030F8A3
    if (c.eax == 0x8u) goto loc_0030F8A3;  // 0030F898 jz 0x0030F8A3
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 0030F89A mov eax, [eax*4+0x95F8D4]
    goto loc_0030F8A5;  // 0030F8A1 jmp 0x0030F8A5
loc_0030F8A3:
    c.eax = 0u;  // 0030F8A3 xor eax, eax
loc_0030F8A5:
    c.ecx = R32(c.esi + 0x3Cu);  // 0030F8A5 mov ecx, [esi+0x3C]
    c.edx = R32(c.esi + 0x38u);  // 0030F8A8 mov edx, [esi+0x38]
    Push(c, c.ecx);  // 0030F8AB push ecx
    Push(c, c.edx);  // 0030F8AC push edx
    c.ecx = c.esp + 0x14u;  // 0030F8AD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0030F8B1 push ecx
    c.edx = c.esp + 0x10u;  // 0030F8B2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0030F8B6 push edx
    Push(c, 0x82D764u);  // 0030F8B7 push 0x82D764
    Push(c, c.eax);  // 0030F8BC push eax
    CallAt(c, 0x00065F00, 0x0030F8C2);  // 0030F8BD call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030F8C2 fild [esp+0x24]
    c.eax = R32(c.esp + 0x24u);  // 0030F8C6 mov eax, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0030F8CA add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 0030F8CF jnl 0x0030F8D7
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0030F8D1 fadd [0x0083EB2C]
    }
    FstpF(c, c.esi + 0x68u);  // 0030F8D7 fstp [esi+0x68]
    c.ecx = R32(c.esi + 0x68u);  // 0030F8DA mov ecx, [esi+0x68]
    W32(c.esi + 0x6Cu, c.ecx);  // 0030F8DD mov [esi+0x6C], ecx
    c.esi = Pop(c);  // 0030F8E0 pop esi
    c.ecx = Pop(c);  // 0030F8E1 pop ecx
    return Ret(c, 0x4);  // 0030F8E2 ret 0x04
loc_0030F8E5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0030F8E5 cvtsi2ss xmm0, eax
    W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 0030F8E9 movss [esi+0x68], xmm0
    c.edx = R32(c.esi + 0x68u);  // 0030F8EE mov edx, [esi+0x68]
    W32(c.esi + 0x6Cu, c.edx);  // 0030F8F1 mov [esi+0x6C], edx
    c.esi = Pop(c);  // 0030F8F4 pop esi
    c.ecx = Pop(c);  // 0030F8F5 pop ecx
    return Ret(c, 0x4);  // 0030F8F6 ret 0x04
}

// UITextBase_ApplyAlignOffset (0030FA60)
// UITextBase_ApplyAlignOffset: a point (x and y pointers) moved by the text's size for its alignment: by the whole
// width (vtable +0xd0) when right aligned (flag 0x20, vtable +0xd8), by half of it (0x83eb24) unless left aligned
// (0x10); the same for y by the height (vtable +0xd4) with 0x80 and 0x40. The script string passed by value (its
// argument slot) released at the end. eax the release's
void UITextBase_ApplyAlignOffset(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0030FA60 sub esp, 0x08
    Push(c, c.esi);  // 0030FA63 push esi
    c.esi = c.ecx;  // 0030FA64 mov esi, ecx
    c.eax = R32(c.esi);  // 0030FA66 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xD4u), 0x0030FA6E);  // 0030FA68 call [eax+0xD4]
    FstpF(c, c.esp + 0x8u);  // 0030FA6E fstp [esp+0x08]
    c.edx = R32(c.esi);  // 0030FA72 mov edx, [esi]
    c.ecx = c.esi;  // 0030FA74 mov ecx, esi
    CallAt(c, R32(c.edx + 0xD0u), 0x0030FA7C);  // 0030FA76 call [edx+0xD0]
    FstpF(c, c.esp + 0x4u);  // 0030FA7C fstp [esp+0x04]
    c.eax = R32(c.esi);  // 0030FA80 mov eax, [esi]
    Push(c, 0x20u);  // 0030FA82 push 0x20
    c.ecx = c.esi;  // 0030FA84 mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x0030FA8C);  // 0030FA86 call [eax+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 0030FA8E jz 0x0030FAA4
        c.eax = R32(c.esp + 0x10u);  // 0030FA90 mov eax, [esp+0x10]
        LoadSS(c, 0, R32(c.eax));  // 0030FA94 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4u);  // 0030FA98 subss xmm0, [esp+0x04]
        W32(c.eax, c.xmm[0].u[0]);  // 0030FA9E movss [eax], xmm0
        goto loc_0030FAD2;  // 0030FAA2 jmp 0x0030FAD2
    }
    c.edx = R32(c.esi);  // 0030FAA4 mov edx, [esi]
    Push(c, 0x10u);  // 0030FAA6 push 0x10
    c.ecx = c.esi;  // 0030FAA8 mov ecx, esi
    CallAt(c, R32(c.edx + 0xD8u), 0x0030FAB0);  // 0030FAAA call [edx+0xD8]
    if ((c.eax & 0xFF) != 0) goto loc_0030FAD2;  // 0030FAB2 jnz 0x0030FAD2
    c.eax = R32(c.esp + 0x10u);  // 0030FAB4 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0030FAB8 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(c.eax));  // 0030FABE movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0030FAC2 mulss xmm0, [0x0083EB24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0030FACA subss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 0030FACE movss [eax], xmm1
loc_0030FAD2:
    c.eax = R32(c.esi);  // 0030FAD2 mov eax, [esi]
    Push(c, 0x80u);  // 0030FAD4 push 0x80
    c.ecx = c.esi;  // 0030FAD9 mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x0030FAE1);  // 0030FADB call [eax+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 0030FAE3 jz 0x0030FB07
        c.eax = R32(c.esp + 0x14u);  // 0030FAE5 mov eax, [esp+0x14]
        LoadSS(c, 0, R32(c.eax));  // 0030FAE9 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 0030FAED subss xmm0, [esp+0x08]
        c.ecx = c.esp + 0x18u;  // 0030FAF3 lea ecx, [esp+0x18]
        W32(c.eax, c.xmm[0].u[0]);  // 0030FAF7 movss [eax], xmm0
        CallAt(c, 0x0011D640, 0x0030FB00);  // 0030FAFB call 0x0011D640
        c.esi = Pop(c);  // 0030FB00 pop esi
        c.esp = c.esp + 0x8u;  // 0030FB01 add esp, 0x08
        return Ret(c, 0xC);  // 0030FB04 ret 0x0C
    }
    c.edx = R32(c.esi);  // 0030FB07 mov edx, [esi]
    Push(c, 0x40u);  // 0030FB09 push 0x40
    c.ecx = c.esi;  // 0030FB0B mov ecx, esi
    CallAt(c, R32(c.edx + 0xD8u), 0x0030FB13);  // 0030FB0D call [edx+0xD8]
    if ((c.eax & 0xFF) == 0) {  // 0030FB15 jnz 0x0030FB35
        c.eax = R32(c.esp + 0x14u);  // 0030FB17 mov eax, [esp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 0030FB1B movss xmm0, dword ptr [esp+0x08]
        LoadSS(c, 1, R32(c.eax));  // 0030FB21 movss xmm1, dword ptr [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0030FB25 mulss xmm0, [0x0083EB24]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0030FB2D subss xmm1, xmm0
        W32(c.eax, c.xmm[1].u[0]);  // 0030FB31 movss [eax], xmm1
    }
    c.ecx = c.esp + 0x18u;  // 0030FB35 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0030FB3E);  // 0030FB39 call 0x0011D640
    c.esi = Pop(c);  // 0030FB3E pop esi
    c.esp = c.esp + 0x8u;  // 0030FB3F add esp, 0x08
    return Ret(c, 0xC);  // 0030FB42 ret 0x0C
}

// UITextBase_SetFadeTime (0030FBD0)
// UITextBase_SetFadeTime (t, n): t clamped to [0, 0x83eb9c], then (n * 1000 + t) * 0x83ec68 to vtable +0x24 (ret 8)
void UITextBase_SetFadeTime(X86Context& c) {
    c.xmm[1] = X86Xmm{};  // 0030FBD0 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0030FBD3 movss xmm0, dword ptr [esp+0x04]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 0030FBDC jnbe 0x0030FBEB
        LoadSS(c, 1, R32(0x83EB9Cu));  // 0030FBDE movss xmm1, dword ptr [0x0083EB9C]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0030FBEE;  // 0030FBE9 jbe 0x0030FBEE
    }
    c.xmm[0] = c.xmm[1];  // 0030FBEB movaps xmm0, xmm1
loc_0030FBEE:
    c.edx = R32(c.esp + 0x8u);  // 0030FBEE mov edx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0030FBF2 mov eax, [ecx]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3E8u));  // 0030FBF4 imul edx, edx, 0x3E8
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0030FBFA cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030FBFE addss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC68u));  // 0030FC02 mulss xmm1, [0x0083EC68]
    Push(c, c.ecx);  // 0030FC0A push ecx
    W32(c.esp, c.xmm[1].u[0]);  // 0030FC0B movss [esp], xmm1
    CallAt(c, R32(c.eax + 0x24u), 0x0030FC13);  // 0030FC10 call [eax+0x24]
    return Ret(c, 0x8);  // 0030FC13 ret 0x08
}

// UIElement_SetAlign (0030FC20)
// an element's alignment flags (+0x10, bits 6 and 7): both cleared, then 0x40 for 0, 0x80 for 2 (a short); eax the
// caller's with its low byte the flags
void UIElement_SetAlign(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 0030FC20 mov al, byte ptr [ecx+0x10]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x4u)));  // 0030FC23 mov dx, word ptr [esp+0x04]
    SetLow8(c.eax, (c.eax & 0xFF) & 0x3Fu);  // 0030FC28 and al, 0x3F
    ua = (c.edx & 0xFFFF);
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0030FC2D mov byte ptr [ecx+0x10], al
    if (ua == 0) {  // 0030FC30 jnz 0x0030FC3A
        SetLow8(c.eax, (c.eax & 0xFF) | 0x40u);  // 0030FC32 or al, 0x40
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0030FC34 mov byte ptr [ecx+0x10], al
        return Ret(c, 0x4);  // 0030FC37 ret 0x04
    }
    if ((c.edx & 0xFFFF) == 0x2u) {  // 0030FC3E jnz 0x0030FC45
        SetLow8(c.eax, (c.eax & 0xFF) | 0x80u);  // 0030FC40 or al, 0x80
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0030FC42 mov byte ptr [ecx+0x10], al
    }
    return Ret(c, 0x4);  // 0030FC45 ret 0x04
}

// UIPicture_SetRect (00310110)
// a picture's rectangle (x0, y0, x1, y1): its corners' x (x0, x1, x0, x1) and y (y0, y0, y1, y1) passed to vtable +0x88,
// both in the game's own frame (0x10 and 0x20 below the return address), the call at the game's depth; eax its
void UIPicture_SetRect(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00310110 sub esp, 0x20
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00310113 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00310119 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0031011F movss xmm2, dword ptr [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 00310125 movss xmm3, dword ptr [esp+0x30]
    c.eax = R32(c.ecx);  // 0031012B mov eax, [ecx]
    c.edx = c.esp;  // 0031012D lea edx, [esp]
    Push(c, c.edx);  // 00310130 push edx
    c.edx = c.esp + 0x14u;  // 00310131 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00310135 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00310136 movss [esp+0x18], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0031013C movss [esp+0x08], xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00310142 movss [esp+0x24], xmm2
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 00310148 movss [esp+0x14], xmm3
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0031014E movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00310154 movss [esp+0x20], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0031015A movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 00310160 movss [esp+0x10], xmm3
    CallAt(c, R32(c.eax + 0x88u), 0x0031016C);  // 00310166 call [eax+0x88]
    c.esp = c.esp + 0x20u;  // 0031016C add esp, 0x20
    return Ret(c, 0x10);  // 0031016F ret 0x10
}

// UIQuad_PlaceScaled (00310560)
// UIQuad_PlaceScaled: a quad's four source corners (x, y at +0, +0xc, +0x18, +0x24 and +4, +0x10, +0x1c, +0x28)
// placed at (x, y) scaled by (sx, sy) about their center (the middle of their bounds, starting from 1000 and -1000):
// the corners at +0x40, +0x54, +0x68, +0x7c (x) and +0x44, +0x58, +0x6c, +0x80 (y). xmm0 to xmm7 as the game leaves
// them
void UIQuad_PlaceScaled(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 2, R32(0x83EB9Cu));  // 00310560 movss xmm2, dword ptr [0x0083EB9C]
    fa = c.xmm[2].f[0]; fb = F(c.eax);
    LoadSS(c, 1, R32(0x83EC74u));  // 0031056B movss xmm1, dword ptr [0x0083EC74]
    c.xmm[3] = c.xmm[2];  // 00310573 movaps xmm3, xmm2
    c.xmm[0] = c.xmm[1];  // 00310576 movaps xmm0, xmm1
    if (fa > fb) {  // 00310579 jbe 0x0031057F
        LoadSS(c, 3, R32(c.eax));  // 0031057B movss xmm3, dword ptr [eax]
    }
    LoadSS(c, 4, R32(c.eax));  // 0031057F movss xmm4, dword ptr [eax]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 00310586 jbe 0x0031058B
        c.xmm[0] = c.xmm[4];  // 00310588 movaps xmm0, xmm4
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x4u)) {  // 0031058F jbe 0x00310596
        LoadSS(c, 2, R32(c.eax + 0x4u));  // 00310591 movss xmm2, dword ptr [eax+0x04]
    }
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 00310596 movss xmm4, dword ptr [eax+0x04]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 0031059E jbe 0x003105A3
        c.xmm[1] = c.xmm[4];  // 003105A0 movaps xmm1, xmm4
    }
    if (c.xmm[3].f[0] > F(c.eax + 0xCu)) {  // 003105A7 jbe 0x003105AE
        LoadSS(c, 3, R32(c.eax + 0xCu));  // 003105A9 movss xmm3, dword ptr [eax+0x0C]
    }
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 003105AE movss xmm4, dword ptr [eax+0x0C]
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 003105B6 jbe 0x003105BB
        c.xmm[0] = c.xmm[4];  // 003105B8 movaps xmm0, xmm4
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x10u)) {  // 003105BF jbe 0x003105C6
        LoadSS(c, 2, R32(c.eax + 0x10u));  // 003105C1 movss xmm2, dword ptr [eax+0x10]
    }
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 003105C6 movss xmm4, dword ptr [eax+0x10]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 003105CE jbe 0x003105D3
        c.xmm[1] = c.xmm[4];  // 003105D0 movaps xmm1, xmm4
    }
    if (c.xmm[3].f[0] > F(c.eax + 0x18u)) {  // 003105D7 jbe 0x003105DE
        LoadSS(c, 3, R32(c.eax + 0x18u));  // 003105D9 movss xmm3, dword ptr [eax+0x18]
    }
    LoadSS(c, 4, R32(c.eax + 0x18u));  // 003105DE movss xmm4, dword ptr [eax+0x18]
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 003105E6 jbe 0x003105EB
        c.xmm[0] = c.xmm[4];  // 003105E8 movaps xmm0, xmm4
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x1Cu)) {  // 003105EF jbe 0x003105F6
        LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 003105F1 movss xmm2, dword ptr [eax+0x1C]
    }
    LoadSS(c, 4, R32(c.eax + 0x1Cu));  // 003105F6 movss xmm4, dword ptr [eax+0x1C]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 003105FE jbe 0x00310603
        c.xmm[1] = c.xmm[4];  // 00310600 movaps xmm1, xmm4
    }
    if (c.xmm[3].f[0] > F(c.eax + 0x24u)) {  // 00310607 jbe 0x0031060E
        LoadSS(c, 3, R32(c.eax + 0x24u));  // 00310609 movss xmm3, dword ptr [eax+0x24]
    }
    LoadSS(c, 4, R32(c.eax + 0x24u));  // 0031060E movss xmm4, dword ptr [eax+0x24]
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 00310616 jbe 0x0031061B
        c.xmm[0] = c.xmm[4];  // 00310618 movaps xmm0, xmm4
    }
    if (c.xmm[2].f[0] > F(c.eax + 0x28u)) {  // 0031061F jbe 0x00310626
        LoadSS(c, 2, R32(c.eax + 0x28u));  // 00310621 movss xmm2, dword ptr [eax+0x28]
    }
    LoadSS(c, 4, R32(c.eax + 0x28u));  // 00310626 movss xmm4, dword ptr [eax+0x28]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 0031062E jbe 0x00310633
        c.xmm[1] = c.xmm[4];  // 00310630 movaps xmm1, xmm4
    }
    LoadSS(c, 4, R32(0x83EB24u));  // 00310633 movss xmm4, dword ptr [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0031063B subss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031063F subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00310643 mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00310647 addss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0031064B mulss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 0031064F movss xmm4, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00310655 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 00310659 movss xmm2, dword ptr [esp+0x04]
    c.xmm[3] = c.xmm[0];  // 0031065F movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax);  // 00310662 subss xmm3, [eax]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00310666 mulss xmm3, xmm4
    c.xmm[5] = c.xmm[2];  // 0031066A movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0031066D subss xmm5, xmm3
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 00310671 movss xmm3, dword ptr [esp+0x08]
    c.xmm[6] = c.xmm[1];  // 00310677 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x4u);  // 0031067A subss xmm6, [eax+0x04]
    W32(c.eax + 0x40u, c.xmm[5].u[0]);  // 0031067F movss [eax+0x40], xmm5
    LoadSS(c, 5, R32(c.esp + 0x10u));  // 00310684 movss xmm5, dword ptr [esp+0x10]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0031068A mulss xmm6, xmm5
    c.xmm[7] = c.xmm[3];  // 0031068E movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 00310691 subss xmm7, xmm6
    W32(c.eax + 0x44u, c.xmm[7].u[0]);  // 00310695 movss [eax+0x44], xmm7
    c.xmm[6] = c.xmm[0];  // 0031069A movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0xCu);  // 0031069D subss xmm6, [eax+0x0C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 003106A2 mulss xmm6, xmm4
    c.xmm[7] = c.xmm[2];  // 003106A6 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 003106A9 subss xmm7, xmm6
    W32(c.eax + 0x54u, c.xmm[7].u[0]);  // 003106AD movss [eax+0x54], xmm7
    c.xmm[6] = c.xmm[1];  // 003106B2 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x10u);  // 003106B5 subss xmm6, [eax+0x10]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 003106BA mulss xmm6, xmm5
    c.xmm[7] = c.xmm[3];  // 003106BE movaps xmm7, xmm3
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 003106C1 subss xmm7, xmm6
    W32(c.eax + 0x58u, c.xmm[7].u[0]);  // 003106C5 movss [eax+0x58], xmm7
    c.xmm[6] = c.xmm[0];  // 003106CA movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x18u);  // 003106CD subss xmm6, [eax+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);  // 003106D2 subss xmm0, [eax+0x24]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 003106D7 mulss xmm6, xmm4
    c.xmm[7] = c.xmm[2];  // 003106DB movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 003106DE subss xmm7, xmm6
    c.xmm[6] = c.xmm[1];  // 003106E2 movaps xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x1Cu);  // 003106E5 subss xmm6, [eax+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);  // 003106EA subss xmm1, [eax+0x28]
    W32(c.eax + 0x68u, c.xmm[7].u[0]);  // 003106EF movss [eax+0x68], xmm7
    c.xmm[7] = c.xmm[3];  // 003106F4 movaps xmm7, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 003106F7 mulss xmm6, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 003106FB mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 003106FF mulss xmm1, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 00310703 subss xmm7, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00310707 subss xmm2, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0031070B subss xmm3, xmm1
    W32(c.eax + 0x6Cu, c.xmm[7].u[0]);  // 0031070F movss [eax+0x6C], xmm7
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00310714 movss [eax+0x7C], xmm2
    W32(c.eax + 0x80u, c.xmm[3].u[0]);  // 00310719 movss [eax+0x80], xmm3
    return Ret(c, 0x10);  // 00310721 ret 0x10
}

// UIText_AllocLines (0032B940)
// UIText_AllocLines (thiscall: the text; the line count, ret 4): the count kept (+0x7c), no lines used (+0x78); the
// old lines (+0x80, their count in the word before them) released from the last (each line's block +0x18 freed,
// its text +0x14 released) and freed; room for count lines allocated (16-aligned, the count first), each line made
// empty: type 8, its text "" (made by 0x11d5d0, set by 0x11dd20), its position 0 (after 0x922eb8 briefly), no block.
// The game keeps the new lines in its argument's slot
void UIText_AllocLines(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 0032B940 sub esp, 0x10
    c.eax = R32(c.esp + 0x14u);  // 0032B943 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 0032B947 push ebx
    c.ebx = c.ecx;  // 0032B948 mov ebx, ecx
    c.ecx = R32(c.ebx + 0x80u);  // 0032B94A mov ecx, [ebx+0x80]
    ua = c.ecx;
    Push(c, c.ebp);  // 0032B952 push ebp
    Push(c, c.esi);  // 0032B953 push esi
    Push(c, c.edi);  // 0032B954 push edi
    W32(c.esp + 0x10u, c.ebx);  // 0032B955 mov [esp+0x10], ebx
    W32(c.ebx + 0x7Cu, c.eax);  // 0032B959 mov [ebx+0x7C], eax
    W32(c.ebx + 0x78u, 0x0u);  // 0032B95C mov dword ptr [ebx+0x78], 0x00
    if (ua == 0) goto loc_0032B9AD;  // 0032B963 jz 0x0032B9AD
    c.eax = R32(c.ecx - 0x4u);  // 0032B965 mov eax, [ecx-0x04]
    c.ebp = c.ecx - 0x4u;  // 0032B968 lea ebp, [ecx-0x04]
    c.esi = c.eax;  // 0032B96B mov esi, eax
    c.esi = c.esi << 5u;  // 0032B96D shl esi, 0x05
    c.esi = c.esi + c.ecx;  // 0032B970 add esi, ecx
    c.eax = c.eax - 1u;  // 0032B972 dec eax
    if (int32_t(c.eax) < 0) goto loc_0032B9A4;  // 0032B973 js 0x0032B9A4
    c.esi = c.esi + 0x18u;  // 0032B975 add esi, 0x18
    c.edi = c.eax + 0x1u;  // 0032B978 lea edi, [eax+0x01]
    goto loc_0032B980;  // 0032B97B jmp 0x0032B980
loc_0032B980:
    c.eax = R32(c.esi - 0x20u);  // 0032B980 mov eax, [esi-0x20]
    c.esi = c.esi - 0x20u;  // 0032B983 sub esi, 0x20
    if (c.eax != 0) {  // 0032B988 jz 0x0032B999
        Push(c, c.eax);  // 0032B98A push eax
        CallAt(c, 0x000428D0, 0x0032B990);  // 0032B98B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0032B990 add esp, 0x04
        W32(c.esi, 0x0u);  // 0032B993 mov dword ptr [esi], 0x00
    }
    c.ecx = c.esi - 0x4u;  // 0032B999 lea ecx, [esi-0x04]
    CallAt(c, 0x0011D640, 0x0032B9A1);  // 0032B99C call 0x0011D640
    c.edi = c.edi - 1u;  // 0032B9A1 dec edi
    if (c.edi != 0) goto loc_0032B980;  // 0032B9A2 jnz 0x0032B980
loc_0032B9A4:
    Push(c, c.ebp);  // 0032B9A4 push ebp
    CallAt(c, 0x000428D0, 0x0032B9AA);  // 0032B9A5 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0032B9AA add esp, 0x04
loc_0032B9AD:
    c.esi = R32(c.ebx + 0x7Cu);  // 0032B9AD mov esi, [ebx+0x7C]
    c.ecx = c.esi;  // 0032B9B0 mov ecx, esi
    c.ecx = c.ecx << 5u;  // 0032B9B2 shl ecx, 0x05
    c.ecx = c.ecx + 0x4u;  // 0032B9B5 add ecx, 0x04
    Push(c, c.ecx);  // 0032B9B8 push ecx
    CallAt(c, 0x00042C30, 0x0032B9BE);  // 0032B9B9 call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0032B9BE add esp, 0x04
    if (c.eax == 0) goto loc_0032BA6B;  // 0032B9C3 jz 0x0032BA6B
    c.edi = c.eax + 0x4u;  // 0032B9C9 lea edi, [eax+0x04]
    W32(c.eax, c.esi);  // 0032B9CC mov [eax], esi
    c.eax = c.esi - 0x1u;  // 0032B9CE lea eax, [esi-0x01]
    ua = c.eax;
    W32(c.esp + 0x24u, c.edi);  // 0032B9D3 mov [esp+0x24], edi
    if (int32_t(ua) < 0) goto loc_0032BA5B;  // 0032B9D7 jl 0x0032BA5B
    c.xmm[0] = X86Xmm{};  // 0032B9DD xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B9E0 movss [esp+0x18], xmm0
    c.ebp = R32(c.esp + 0x18u);  // 0032B9E6 mov ebp, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032B9EA movss [esp+0x14], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032B9F0 movss [esp+0x1C], xmm0
    c.esi = c.edi + 0x14u;  // 0032B9F6 lea esi, [edi+0x14]
    c.ebx = c.eax + 0x1u;  // 0032B9F9 lea ebx, [eax+0x01]
    // 0032B9FC lea esp, [esp] (filler)
loc_0032BA00:
    LoadSS(c, 0, R32(0x922EB8u));  // 0032BA00 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 0032BA08 push 0x00
    c.ecx = c.esi;  // 0032BA0A mov ecx, esi
    W32(c.esi - 0x10u, c.xmm[0].u[0]);  // 0032BA0C movss [esi-0x10], xmm0
    W32(c.esi - 0xCu, c.xmm[0].u[0]);  // 0032BA11 movss [esi-0x0C], xmm0
    W32(c.esi - 0x8u, c.xmm[0].u[0]);  // 0032BA16 movss [esi-0x08], xmm0
    CallAt(c, 0x0011D5D0, 0x0032BA20);  // 0032BA1B call 0x0011D5D0
    Push(c, 0x82DFEBu);  // 0032BA20 push 0x82DFEB
    c.ecx = c.esi;  // 0032BA25 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0032BA2C);  // 0032BA27 call 0x0011DD20
    c.edx = R32(c.esp + 0x14u);  // 0032BA2C mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x1Cu);  // 0032BA30 mov eax, [esp+0x1C]
    W32(c.esi - 0x10u, c.edx);  // 0032BA34 mov [esi-0x10], edx
    W32(c.esi - 0xCu, c.ebp);  // 0032BA37 mov [esi-0x0C], ebp
    W32(c.esi - 0x8u, c.eax);  // 0032BA3A mov [esi-0x08], eax
    W32(c.edi, 0x8u);  // 0032BA3D mov dword ptr [edi], 0x08
    W32(c.esi + 0x4u, 0x0u);  // 0032BA43 mov dword ptr [esi+0x04], 0x00
    c.edi = c.edi + 0x20u;  // 0032BA4A add edi, 0x20
    c.esi = c.esi + 0x20u;  // 0032BA4D add esi, 0x20
    c.ebx = c.ebx - 1u;  // 0032BA50 dec ebx
    if (c.ebx != 0) goto loc_0032BA00;  // 0032BA51 jnz 0x0032BA00
    c.edi = R32(c.esp + 0x24u);  // 0032BA53 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x10u);  // 0032BA57 mov ebx, [esp+0x10]
loc_0032BA5B:
    W32(c.ebx + 0x80u, c.edi);  // 0032BA5B mov [ebx+0x80], edi
    c.edi = Pop(c);  // 0032BA61 pop edi
    c.esi = Pop(c);  // 0032BA62 pop esi
    c.ebp = Pop(c);  // 0032BA63 pop ebp
    c.ebx = Pop(c);  // 0032BA64 pop ebx
    c.esp = c.esp + 0x10u;  // 0032BA65 add esp, 0x10
    return Ret(c, 0x4);  // 0032BA68 ret 0x04
loc_0032BA6B:
    c.edi = Pop(c);  // 0032BA6B pop edi
    c.esi = Pop(c);  // 0032BA6C pop esi
    c.eax = 0u;  // 0032BA6D xor eax, eax
    c.ebp = Pop(c);  // 0032BA6F pop ebp
    W32(c.ebx + 0x80u, c.eax);  // 0032BA70 mov [ebx+0x80], eax
    c.ebx = Pop(c);  // 0032BA76 pop ebx
    c.esp = c.esp + 0x10u;  // 0032BA77 add esp, 0x10
    return Ret(c, 0x4);  // 0032BA7A ret 0x04
}

// UIText_DrawLines (0032BAB0)
// UIText_DrawLines (thiscall: the text; the first line and the end, ret 8): when the text is shown (its +0x30 method)
// the lines from first (at least 0) to end (at most the count +0x78) drawn, each but a hidden one (+0 type 8) or an
// empty one (its text +0x14 against "", 0x11d7c0) by UITextLine_Draw (0x320ce0, esi the line): the depth (the
// element's +0x28 method, on the x87 stack), the colour (+0x50, through 0x315cd0 when flag 8 of +0x5c is set; its
// alpha times the fade +4), the button colour +0x60, the scale +0x38, +0x3c, the button scale +0x64 and drop +0x70.
// The game keeps the line's offset (32 per line) and the lines left in its two argument slots, and the colours in its
// frame
void UIText_DrawLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 0032BAB0 sub esp, 0x0C
    Push(c, c.edi);  // 0032BAB3 push edi
    c.edi = c.ecx;  // 0032BAB4 mov edi, ecx
    c.eax = R32(c.edi);  // 0032BAB6 mov eax, [edi]
    CallAt(c, R32(c.eax + 0x30u), 0x0032BABB);  // 0032BAB8 call [eax+0x30]
    if ((c.eax & 0xFF) == 0) goto loc_0032BBEC;  // 0032BABD jz 0x0032BBEC
    c.eax = R32(c.esp + 0x14u);  // 0032BAC3 mov eax, [esp+0x14]
    if (int32_t(c.eax) < 0) {  // 0032BAC9 jnl 0x0032BAD3
        W32(c.esp + 0x14u, 0x0u);  // 0032BACB mov dword ptr [esp+0x14], 0x00
    }
    c.eax = R32(c.edi + 0x78u);  // 0032BAD3 mov eax, [edi+0x78]
    if (int32_t(R32(c.esp + 0x18u)) > int32_t(c.eax)) {  // 0032BADA jle 0x0032BAE0
        W32(c.esp + 0x18u, c.eax);  // 0032BADC mov [esp+0x18], eax
    }
    ua = uint32_t(R8(c.edi + 0x5Cu)); ub = 0x8u;
    c.ecx = R32(c.edi + 0x50u);  // 0032BAE4 mov ecx, [edi+0x50]
    Push(c, c.esi);  // 0032BAE7 push esi
    W32(c.esp + 0x8u, c.ecx);  // 0032BAE8 mov [esp+0x08], ecx
    if ((ua & ub) != 0) {  // 0032BAEC jz 0x0032BB03
        c.eax = R32(c.edi + 0x14u);  // 0032BAEE mov eax, [edi+0x14]
        c.edx = c.ecx;  // 0032BAF1 mov edx, ecx
        Push(c, c.edx);  // 0032BAF3 push edx
        c.esi = c.esp + 0x10u;  // 0032BAF4 lea esi, [esp+0x10]
        CallAt(c, 0x00315CD0, 0x0032BAFD);  // 0032BAF8 call 0x00315CD0
        c.eax = R32(c.eax);  // 0032BAFD mov eax, [eax]
        W32(c.esp + 0x8u, c.eax);  // 0032BAFF mov [esp+0x08], eax
    }
    c.ecx = R32(c.esp + 0x8u);  // 0032BB03 mov ecx, [esp+0x08]
    c.ecx = c.ecx >> 24u;  // 0032BB07 shr ecx, 0x18
    W32(c.esp + 0xCu, c.ecx);  // 0032BB0A mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032BB0E fild [esp+0x0C]
    Push(c, c.ebx);  // 0032BB12 push ebx
    Push(c, c.ebp);  // 0032BB13 push ebp
    { uint32_t ea = (uint32_t)(c.edi + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032BB14 fmul [edi+0x04]
    CallAt(c, 0x001F0BF4, 0x0032BB1C);  // 0032BB17 call 0x001F0BF4
    c.edx = uint32_t(R8(c.esp + 0x12u));  // 0032BB1C movzx edx, byte ptr [esp+0x12]
    c.ecx = uint32_t(R8(c.esp + 0x10u));  // 0032BB21 movzx ecx, byte ptr [esp+0x10]
    c.ebx = (c.eax & 0xFF);  // 0032BB26 movzx ebx, al
    c.eax = uint32_t(R8(c.esp + 0x11u));  // 0032BB29 movzx eax, byte ptr [esp+0x11]
    c.ebx = c.ebx << 8u;  // 0032BB2E shl ebx, 0x08
    c.ebx = c.ebx | c.edx;  // 0032BB31 or ebx, edx
    c.ebx = c.ebx << 8u;  // 0032BB33 shl ebx, 0x08
    c.ebx = c.ebx | c.eax;  // 0032BB36 or ebx, eax
    c.eax = R32(c.edi + 0x60u);  // 0032BB38 mov eax, [edi+0x60]
    c.ebx = c.ebx << 8u;  // 0032BB3B shl ebx, 0x08
    c.ebx = c.ebx | c.ecx;  // 0032BB3E or ebx, ecx
    c.ecx = c.eax;  // 0032BB40 mov ecx, eax
    c.ecx = c.ecx >> 16u;  // 0032BB42 shr ecx, 0x10
    c.ebp = ((c.ecx >> 8) & 0xFF);  // 0032BB45 movzx ebp, ch
    c.ebp = c.ebp << 8u;  // 0032BB48 shl ebp, 0x08
    c.edx = (c.ecx & 0xFF);  // 0032BB4B movzx edx, cl
    c.ebp = c.ebp | c.edx;  // 0032BB4E or ebp, edx
    c.ecx = ((c.eax >> 8) & 0xFF);  // 0032BB50 movzx ecx, ah
    c.ebp = c.ebp << 8u;  // 0032BB53 shl ebp, 0x08
    c.ebp = c.ebp | c.ecx;  // 0032BB56 or ebp, ecx
    c.ecx = R32(c.esp + 0x20u);  // 0032BB58 mov ecx, [esp+0x20]
    c.edx = (c.eax & 0xFF);  // 0032BB5C movzx edx, al
    c.ebp = c.ebp << 8u;  // 0032BB5F shl ebp, 0x08
    W32(c.esp + 0x14u, c.eax);  // 0032BB62 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 0032BB66 mov eax, [esp+0x24]
    c.ebp = c.ebp | c.edx;  // 0032BB6A or ebp, edx
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0032BBE9;  // 0032BB6E jnl 0x0032BBE9
    c.esi = c.ecx;  // 0032BB70 mov esi, ecx
    c.esi = c.esi << 5u;  // 0032BB72 shl esi, 0x05
    c.eax = c.eax - c.ecx;  // 0032BB75 sub eax, ecx
    W32(c.esp + 0x20u, c.esi);  // 0032BB77 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.eax);  // 0032BB7B mov [esp+0x24], eax
loc_0032BB80:
    c.eax = R32(c.edi + 0x80u);  // 0032BB80 mov eax, [edi+0x80]
    c.ecx = R32(c.eax + c.esi * 1);  // 0032BB86 mov ecx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 0032BB89 add eax, esi
    if (c.ecx == 0x8u) goto loc_0032BBD7;  // 0032BB8E jz 0x0032BBD7
    c.eax = c.eax + 0x14u;  // 0032BB90 add eax, 0x14
    Push(c, 0x82DFEBu);  // 0032BB93 push 0x82DFEB
    Push(c, c.eax);  // 0032BB98 push eax
    CallAt(c, 0x0011D7C0, 0x0032BB9E);  // 0032BB99 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0032BB9E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0032BBD7;  // 0032BBA3 jnz 0x0032BBD7
    c.ecx = R32(c.edi + 0x70u);  // 0032BBA5 mov ecx, [edi+0x70]
    c.edx = R32(c.edi + 0x64u);  // 0032BBA8 mov edx, [edi+0x64]
    c.eax = R32(c.edi + 0x3Cu);  // 0032BBAB mov eax, [edi+0x3C]
    Push(c, c.ecx);  // 0032BBAE push ecx
    c.ecx = R32(c.edi + 0x38u);  // 0032BBAF mov ecx, [edi+0x38]
    Push(c, c.edx);  // 0032BBB2 push edx
    c.edx = R32(c.edi);  // 0032BBB3 mov edx, [edi]
    Push(c, c.eax);  // 0032BBB5 push eax
    Push(c, c.ecx);  // 0032BBB6 push ecx
    Push(c, c.ebp);  // 0032BBB7 push ebp
    Push(c, c.ebx);  // 0032BBB8 push ebx
    c.ecx = c.edi;  // 0032BBB9 mov ecx, edi
    CallAt(c, R32(c.edx + 0x28u), 0x0032BBBE);  // 0032BBBB call [edx+0x28]
    c.esi = R32(c.edi + 0x80u);  // 0032BBBE mov esi, [edi+0x80]
    c.eax = R32(c.esp + 0x38u);  // 0032BBC4 mov eax, [esp+0x38]
    Push(c, c.ecx);  // 0032BBC8 push ecx
    c.esi = c.esi + c.eax;  // 0032BBC9 add esi, eax
    FstpF(c, c.esp);  // 0032BBCB fstp [esp]
    CallAt(c, 0x00320CE0, 0x0032BBD3);  // 0032BBCE call 0x00320CE0
    c.esi = R32(c.esp + 0x20u);  // 0032BBD3 mov esi, [esp+0x20]
loc_0032BBD7:
    c.eax = R32(c.esp + 0x24u);  // 0032BBD7 mov eax, [esp+0x24]
    c.esi = c.esi + 0x20u;  // 0032BBDB add esi, 0x20
    c.eax = c.eax - 1u;  // 0032BBDE dec eax
    ua = c.eax;
    W32(c.esp + 0x20u, c.esi);  // 0032BBDF mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.eax);  // 0032BBE3 mov [esp+0x24], eax
    if (ua != 0) goto loc_0032BB80;  // 0032BBE7 jnz 0x0032BB80
loc_0032BBE9:
    c.ebp = Pop(c);  // 0032BBE9 pop ebp
    c.ebx = Pop(c);  // 0032BBEA pop ebx
    c.esi = Pop(c);  // 0032BBEB pop esi
loc_0032BBEC:
    c.edi = Pop(c);  // 0032BBEC pop edi
    c.esp = c.esp + 0xCu;  // 0032BBED add esp, 0x0C
    return Ret(c, 0x8);  // 0032BBF0 ret 0x08
}

// UIPicture_GetBounds (0032C200)
// UIPicture_GetBounds (Min 0x32c200, Max 0x32c430): the picture's (eax: +0x20 its meshes, +0x28 their count) bounds
// corner in x and y over its meshes' four corners (+0x40/+0x44, +0x54/+0x58, +0x68/+0x6c, +0x7c/+0x80), z the
// global 0x922eb8, written to out. The game works through its frame; the result is the same. eax and ecx out, edx the
// y bits, xmm0 to xmm5 as the game leaves them
void UIPicture_GetBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x3Cu;  // 0032C200 sub esp, 0x3C
    LoadSS(c, 4, R32(0x922EB8u));  // 0032C203 movss xmm4, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0032C20B push esi
    c.esi = c.eax;  // 0032C20C mov esi, eax
    c.edx = R32(c.esi + 0x20u);  // 0032C20E mov edx, [esi+0x20]
    c.ecx = R32(c.edx);  // 0032C211 mov ecx, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C213 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C218 movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C220 movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C225 movss xmm3, dword ptr [ecx+0x40]
    Push(c, c.edi);  // 0032C22A push edi
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 0032C22B movss [esp+0x10], xmm4
    if (fa > fb) {  // 0032C231 jbe 0x0032C236
        c.xmm[0] = c.xmm[1];  // 0032C233 movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C239 jbe 0x0032C23E
        c.xmm[2] = c.xmm[3];  // 0032C23B movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0032C241 movss [esp+0x08], xmm2
    if (!(fa > fb)) {  // 0032C247 jnbe 0x0032C24F
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032C249 movss [esp+0x08], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C24F movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C257 movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C25F movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C264 movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C269 jbe 0x0032C26E
        c.xmm[0] = c.xmm[1];  // 0032C26B movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C271 jbe 0x0032C276
        c.xmm[2] = c.xmm[3];  // 0032C273 movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0032C279 movss [esp+0x0C], xmm2
    if (!(fa > fb)) {  // 0032C27F jnbe 0x0032C287
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032C281 movss [esp+0x0C], xmm0
    }
    c.ecx = R32(c.esp + 0xCu);  // 0032C287 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0032C28B mov eax, [esp+0x08]
    c.edi = R32(c.esp + 0x10u);  // 0032C28F mov edi, [esp+0x10]
    W32(c.esp + 0x24u, c.ecx);  // 0032C293 mov [esp+0x24], ecx
    c.ecx = R32(c.esi + 0x28u);  // 0032C297 mov ecx, [esi+0x28]
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x20u, c.eax);  // 0032C29D mov [esp+0x20], eax
    if (ua <= ub) goto loc_0032C408;  // 0032C2A1 jbe 0x0032C408
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 0032C2A7 movss xmm5, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 0032C2AD push ebx
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0032C2AE movss [esp+0x14], xmm4
    c.ebx = R32(c.esp + 0x14u);  // 0032C2B4 mov ebx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0032C2B8 movss [esp+0x20], xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 0032C2BE movss xmm4, dword ptr [esp+0x28]
    Push(c, c.ebp);  // 0032C2C4 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0032C2C5 mov ebp, [esp+0x24]
    c.edx = c.edx + 0x4u;  // 0032C2C9 add edx, 0x04
    c.esi = c.ecx - 0x1u;  // 0032C2CC lea esi, [ecx-0x01]
loc_0032C2D0:
    c.ecx = R32(c.edx);  // 0032C2D0 mov ecx, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C2D2 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C2D7 movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C2DF movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C2E4 movss xmm3, dword ptr [ecx+0x40]
    if (fa > fb) {  // 0032C2E9 jbe 0x0032C2EE
        c.xmm[0] = c.xmm[1];  // 0032C2EB movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C2F1 jbe 0x0032C2F6
        c.xmm[2] = c.xmm[3];  // 0032C2F3 movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0032C2F9 movss [esp+0x10], xmm2
    if (!(fa > fb)) {  // 0032C2FF jnbe 0x0032C307
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0032C301 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C307 movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C30F movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C317 movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C31C movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C321 jbe 0x0032C326
        c.xmm[0] = c.xmm[1];  // 0032C323 movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C329 jbe 0x0032C32E
        c.xmm[2] = c.xmm[3];  // 0032C32B movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0032C331 movss [esp+0x14], xmm2
    if (!(fa > fb)) {  // 0032C337 jnbe 0x0032C33F
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032C339 movss [esp+0x14], xmm0
    }
    c.eax = R32(c.esp + 0x10u);  // 0032C33F mov eax, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 0032C343 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x14u);  // 0032C347 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0032C34B movss xmm0, dword ptr [esp+0x34]
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, c.eax);  // 0032C354 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0032C358 mov [esp+0x3C], ebx
    if (fa > fb) {  // 0032C35C jbe 0x0032C367
        c.xmm[5] = c.xmm[0];  // 0032C35E movaps xmm5, xmm0
        W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0032C361 movss [esp+0x28], xmm5
    }
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C367 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C36C movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C374 movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C379 movss xmm3, dword ptr [ecx+0x40]
    if (fa > fb) {  // 0032C37E jbe 0x0032C383
        c.xmm[0] = c.xmm[1];  // 0032C380 movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C386 jbe 0x0032C38B
        c.xmm[2] = c.xmm[3];  // 0032C388 movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0032C38E movss [esp+0x1C], xmm2
    if (!(fa > fb)) {  // 0032C394 jnbe 0x0032C39C
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032C396 movss [esp+0x1C], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C39C movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C3A4 movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C3AC movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C3B1 movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C3B6 jbe 0x0032C3BB
        c.xmm[0] = c.xmm[1];  // 0032C3B8 movaps xmm0, xmm1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 0032C3BE jbe 0x0032C3C3
        c.xmm[2] = c.xmm[3];  // 0032C3C0 movaps xmm2, xmm3
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032C3C6 movss [esp+0x20], xmm2
    if (!(fa > fb)) {  // 0032C3CC jnbe 0x0032C3D4
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032C3CE movss [esp+0x20], xmm0
    }
    c.eax = R32(c.esp + 0x20u);  // 0032C3D4 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 0032C3D8 mov ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.eax);  // 0032C3DC mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0032C3E0 movss xmm0, dword ptr [esp+0x44]
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x40u, c.ecx);  // 0032C3E9 mov [esp+0x40], ecx
    W32(c.esp + 0x48u, c.ebp);  // 0032C3ED mov [esp+0x48], ebp
    if (fa > fb) {  // 0032C3F1 jbe 0x0032C3FC
        c.xmm[4] = c.xmm[0];  // 0032C3F3 movaps xmm4, xmm0
        W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 0032C3F6 movss [esp+0x2C], xmm4
    }
    c.edx = c.edx + 0x4u;  // 0032C3FC add edx, 0x04
    c.esi = c.esi - 1u;  // 0032C3FF dec esi
    if (c.esi != 0) goto loc_0032C2D0;  // 0032C400 jnz 0x0032C2D0
    c.ebp = Pop(c);  // 0032C406 pop ebp
    c.ebx = Pop(c);  // 0032C407 pop ebx
loc_0032C408:
    c.eax = R32(c.esp + 0x48u);  // 0032C408 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x20u);  // 0032C40C mov edx, [esp+0x20]
    c.ecx = c.eax;  // 0032C410 mov ecx, eax
    W32(c.ecx, c.edx);  // 0032C412 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0032C414 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 0032C418 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edi);  // 0032C41B mov [ecx+0x08], edi
    c.edi = Pop(c);  // 0032C41E pop edi
    c.esi = Pop(c);  // 0032C41F pop esi
    c.esp = c.esp + 0x3Cu;  // 0032C420 add esp, 0x3C
    return Ret(c, 0x4);  // 0032C423 ret 0x04
}

// UIPicture_GetBounds_0032C430 (0032C430)
// UIPicture_GetBounds (Min 0x32c200, Max 0x32c430): the picture's (eax: +0x20 its meshes, +0x28 their count) bounds
// corner in x and y over its meshes' four corners (+0x40/+0x44, +0x54/+0x58, +0x68/+0x6c, +0x7c/+0x80), z the
// global 0x922eb8, written to out. The game works through its frame; the result is the same. eax and ecx out, edx the
// y bits, xmm0 to xmm5 as the game leaves them
void UIPicture_GetBounds_0032C430(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x3Cu;  // 0032C430 sub esp, 0x3C
    LoadSS(c, 4, R32(0x922EB8u));  // 0032C433 movss xmm4, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0032C43B push esi
    c.esi = c.eax;  // 0032C43C mov esi, eax
    c.edx = R32(c.esi + 0x20u);  // 0032C43E mov edx, [esi+0x20]
    c.ecx = R32(c.edx);  // 0032C441 mov ecx, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C443 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C448 movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C450 movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C455 movss xmm3, dword ptr [ecx+0x40]
    Push(c, c.edi);  // 0032C45A push edi
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 0032C45B movss [esp+0x10], xmm4
    if (fa > fb) {  // 0032C461 jbe 0x0032C466
        c.xmm[0] = c.xmm[1];  // 0032C463 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C469 jbe 0x0032C46E
        c.xmm[2] = c.xmm[3];  // 0032C46B movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0032C471 movss [esp+0x08], xmm2
    if (!(fa > fb)) {  // 0032C477 jnbe 0x0032C47F
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032C479 movss [esp+0x08], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C47F movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C487 movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C48F movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C494 movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C499 jbe 0x0032C49E
        c.xmm[0] = c.xmm[1];  // 0032C49B movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C4A1 jbe 0x0032C4A6
        c.xmm[2] = c.xmm[3];  // 0032C4A3 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0032C4A9 movss [esp+0x0C], xmm2
    if (!(fa > fb)) {  // 0032C4AF jnbe 0x0032C4B7
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032C4B1 movss [esp+0x0C], xmm0
    }
    c.ecx = R32(c.esp + 0xCu);  // 0032C4B7 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0032C4BB mov eax, [esp+0x08]
    c.edi = R32(c.esp + 0x10u);  // 0032C4BF mov edi, [esp+0x10]
    W32(c.esp + 0x24u, c.ecx);  // 0032C4C3 mov [esp+0x24], ecx
    c.ecx = R32(c.esi + 0x28u);  // 0032C4C7 mov ecx, [esi+0x28]
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x20u, c.eax);  // 0032C4CD mov [esp+0x20], eax
    if (ua <= ub) goto loc_0032C638;  // 0032C4D1 jbe 0x0032C638
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 0032C4D7 movss xmm5, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 0032C4DD push ebx
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0032C4DE movss [esp+0x14], xmm4
    c.ebx = R32(c.esp + 0x14u);  // 0032C4E4 mov ebx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[4].u[0]);  // 0032C4E8 movss [esp+0x20], xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 0032C4EE movss xmm4, dword ptr [esp+0x28]
    Push(c, c.ebp);  // 0032C4F4 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0032C4F5 mov ebp, [esp+0x24]
    c.edx = c.edx + 0x4u;  // 0032C4F9 add edx, 0x04
    c.esi = c.ecx - 0x1u;  // 0032C4FC lea esi, [ecx-0x01]
loc_0032C500:
    c.ecx = R32(c.edx);  // 0032C500 mov ecx, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C502 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C507 movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C50F movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C514 movss xmm3, dword ptr [ecx+0x40]
    if (fa > fb) {  // 0032C519 jbe 0x0032C51E
        c.xmm[0] = c.xmm[1];  // 0032C51B movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C521 jbe 0x0032C526
        c.xmm[2] = c.xmm[3];  // 0032C523 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0032C529 movss [esp+0x10], xmm2
    if (!(fa > fb)) {  // 0032C52F jnbe 0x0032C537
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0032C531 movss [esp+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C537 movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C53F movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C547 movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C54C movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C551 jbe 0x0032C556
        c.xmm[0] = c.xmm[1];  // 0032C553 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C559 jbe 0x0032C55E
        c.xmm[2] = c.xmm[3];  // 0032C55B movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0032C561 movss [esp+0x14], xmm2
    if (!(fa > fb)) {  // 0032C567 jnbe 0x0032C56F
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032C569 movss [esp+0x14], xmm0
    }
    c.eax = R32(c.esp + 0x10u);  // 0032C56F mov eax, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 0032C573 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x14u);  // 0032C577 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0032C57B movss xmm0, dword ptr [esp+0x34]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x38u, c.eax);  // 0032C584 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0032C588 mov [esp+0x3C], ebx
    if (fa > fb) {  // 0032C58C jbe 0x0032C597
        c.xmm[5] = c.xmm[0];  // 0032C58E movaps xmm5, xmm0
        W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 0032C591 movss [esp+0x28], xmm5
    }
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 0032C597 movss xmm0, dword ptr [ecx+0x7C]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 0032C59C movss xmm1, dword ptr [ecx+0x68]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 0032C5A4 movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 0032C5A9 movss xmm3, dword ptr [ecx+0x40]
    if (fa > fb) {  // 0032C5AE jbe 0x0032C5B3
        c.xmm[0] = c.xmm[1];  // 0032C5B0 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C5B6 jbe 0x0032C5BB
        c.xmm[2] = c.xmm[3];  // 0032C5B8 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0032C5BE movss [esp+0x1C], xmm2
    if (!(fa > fb)) {  // 0032C5C4 jnbe 0x0032C5CC
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032C5C6 movss [esp+0x1C], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 0032C5CC movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 0032C5D4 movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 0032C5DC movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 0032C5E1 movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 0032C5E6 jbe 0x0032C5EB
        c.xmm[0] = c.xmm[1];  // 0032C5E8 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C5EE jbe 0x0032C5F3
        c.xmm[2] = c.xmm[3];  // 0032C5F0 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032C5F6 movss [esp+0x20], xmm2
    if (!(fa > fb)) {  // 0032C5FC jnbe 0x0032C604
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032C5FE movss [esp+0x20], xmm0
    }
    c.eax = R32(c.esp + 0x20u);  // 0032C604 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 0032C608 mov ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.eax);  // 0032C60C mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0032C610 movss xmm0, dword ptr [esp+0x44]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x40u, c.ecx);  // 0032C619 mov [esp+0x40], ecx
    W32(c.esp + 0x48u, c.ebp);  // 0032C61D mov [esp+0x48], ebp
    if (fa > fb) {  // 0032C621 jbe 0x0032C62C
        c.xmm[4] = c.xmm[0];  // 0032C623 movaps xmm4, xmm0
        W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 0032C626 movss [esp+0x2C], xmm4
    }
    c.edx = c.edx + 0x4u;  // 0032C62C add edx, 0x04
    c.esi = c.esi - 1u;  // 0032C62F dec esi
    if (c.esi != 0) goto loc_0032C500;  // 0032C630 jnz 0x0032C500
    c.ebp = Pop(c);  // 0032C636 pop ebp
    c.ebx = Pop(c);  // 0032C637 pop ebx
loc_0032C638:
    c.eax = R32(c.esp + 0x48u);  // 0032C638 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x20u);  // 0032C63C mov edx, [esp+0x20]
    c.ecx = c.eax;  // 0032C640 mov ecx, eax
    W32(c.ecx, c.edx);  // 0032C642 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0032C644 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 0032C648 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edi);  // 0032C64B mov [ecx+0x08], edi
    c.edi = Pop(c);  // 0032C64E pop edi
    c.esi = Pop(c);  // 0032C64F pop esi
    c.esp = c.esp + 0x3Cu;  // 0032C650 add esp, 0x3C
    return Ret(c, 0x4);  // 0032C653 ret 0x04
}

// UIPicture_ResetTransform (0032C660)
// UIPicture_ResetTransform: every quad's four vertices put back at their own positions (the quad's first 12 bytes per
// vertex: x, y), the centre (+0x14) set to the middle of the picture's bounds (UIPicture_GetBoundsMin and Max: min +
// (max - min) * 0.5, 0x83eb24), the scale (+0x34, +0x38) to 1 (0x83eb20) and the rotation (+0x30) to 0. eax the
// centre's address
void UIPicture_ResetTransform(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0032C660 sub esp, 0x1C
    Push(c, c.ebp);  // 0032C663 push ebp
    c.ebp = c.ecx;  // 0032C664 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 0032C666 mov eax, [ebp+0x28]
    ua = c.eax;
    W32(c.esp + 0x4u, 0x0u);  // 0032C66B mov dword ptr [esp+0x04], 0x00
    if (int32_t(ua) == 0) goto loc_0032C6BD;  // 0032C673 jbe 0x0032C6BD
    Push(c, c.ebx);  // 0032C675 push ebx
    Push(c, c.esi);  // 0032C676 push esi
    Push(c, c.edi);  // 0032C677 push edi
    goto loc_0032C680;  // 0032C678 jmp 0x0032C680
loc_0032C680:
    c.eax = R32(c.ebp + 0x20u);  // 0032C680 mov eax, [ebp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 0032C683 mov ecx, [esp+0x10]
    c.edi = R32(c.eax + c.ecx * 4);  // 0032C687 mov edi, [eax+ecx*4]
    c.esi = 0u;  // 0032C68A xor esi, esi
    c.ebx = c.edi + 0x40u;  // 0032C68C lea ebx, [edi+0x40]
loc_0032C690:
    c.edx = R32(c.edi + 0x4u);  // 0032C690 mov edx, [edi+0x04]
    c.eax = R32(c.edi);  // 0032C693 mov eax, [edi]
    Push(c, c.edx);  // 0032C695 push edx
    Push(c, c.eax);  // 0032C696 push eax
    Push(c, c.esi);  // 0032C697 push esi
    Push(c, c.ebx);  // 0032C698 push ebx
    CallAt(c, 0x0005DF30, 0x0032C69E);  // 0032C699 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0032C69E add esp, 0x10
    c.esi = c.esi + 1u;  // 0032C6A1 inc esi
    c.edi = c.edi + 0xCu;  // 0032C6A2 add edi, 0x0C
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0032C690;  // 0032C6A8 jl 0x0032C690
    c.eax = R32(c.esp + 0x10u);  // 0032C6AA mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x28u);  // 0032C6AE mov ecx, [ebp+0x28]
    c.eax = c.eax + 1u;  // 0032C6B1 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0032C6B4 mov [esp+0x10], eax
    if (ua < ub) goto loc_0032C680;  // 0032C6B8 jb 0x0032C680
    c.edi = Pop(c);  // 0032C6BA pop edi
    c.esi = Pop(c);  // 0032C6BB pop esi
    c.ebx = Pop(c);  // 0032C6BC pop ebx
loc_0032C6BD:
    c.ecx = c.esp + 0x8u;  // 0032C6BD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0032C6C1 push ecx
    c.eax = c.ebp;  // 0032C6C2 mov eax, ebp
    CallAt(c, 0x0032C200, 0x0032C6C9);  // 0032C6C4 call 0x0032C200
    c.edx = c.esp + 0x14u;  // 0032C6C9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0032C6CD push edx
    c.eax = c.ebp;  // 0032C6CE mov eax, ebp
    CallAt(c, 0x0032C430, 0x0032C6D5);  // 0032C6D0 call 0x0032C430
    LoadSS(c, 0, R32(c.eax));  // 0032C6D5 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0032C6D9 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0032C6DE movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0032C6E3 movss xmm4, dword ptr [esp+0x08]
    LoadSS(c, 3, R32(0x83EB24u));  // 0032C6E9 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 0032C6F1 movss xmm5, dword ptr [esp+0x0C]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0032C6F7 movss xmm6, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0032C6FD subss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0032C701 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0032C705 addss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 0032C709 subss xmm1, xmm5
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032C70D movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 0032C713 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(0x83EB20u));  // 0032C717 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.ebp + 0x14u;  // 0032C71F lea eax, [ebp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032C722 subss xmm2, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0032C726 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0032C72A addss xmm1, xmm5
    W32(c.eax, c.ecx);  // 0032C72E mov [eax], ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0032C730 mulss xmm2, xmm3
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0032C734 movss [esp+0x0C], xmm1
    c.edx = R32(c.esp + 0xCu);  // 0032C73A mov edx, [esp+0x0C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0032C73E addss xmm2, xmm6
    W32(c.ebp + 0x34u, c.xmm[0].u[0]);  // 0032C742 movss [ebp+0x34], xmm0
    W32(c.ebp + 0x38u, c.xmm[0].u[0]);  // 0032C747 movss [ebp+0x38], xmm0
    c.xmm[0] = X86Xmm{};  // 0032C74C xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0032C74F movss [esp+0x10], xmm2
    c.ecx = R32(c.esp + 0x10u);  // 0032C755 mov ecx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 0032C759 mov [eax+0x04], edx
    W32(c.ebp + 0x30u, c.xmm[0].u[0]);  // 0032C75C movss [ebp+0x30], xmm0
    W32(c.eax + 0x8u, c.ecx);  // 0032C761 mov [eax+0x08], ecx
    c.ebp = Pop(c);  // 0032C764 pop ebp
    c.esp = c.esp + 0x1Cu;  // 0032C765 add esp, 0x1C
    return Ret(c);  // 0032C768 ret
}

// UIPicture_SetVertexScaledAlpha (0032CAD0)
// UIPicture_SetVertexScaledAlpha: every vertex of every quad given the alpha scale times its own alpha (the quad's
// +0x30, one float per vertex) times 255 (0x83eb8c) at the x87's precision, truncated by _ftol, over its colour.
// The game's frame at its depth for the call (entry the esp at entry). eax the quad count reached, or 0
void UIPicture_SetVertexScaledAlpha(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0032CAD0 sub esp, 0x10
    c.eax = R32(c.ecx + 0x28u);  // 0032CAD3 mov eax, [ecx+0x28]
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 0032CAD8 mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, 0x0u);  // 0032CADC mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) == 0) goto loc_0032CB97;  // 0032CAE4 jbe 0x0032CB97
    Push(c, c.ebx);  // 0032CAEA push ebx
    Push(c, c.ebp);  // 0032CAEB push ebp
    Push(c, c.esi);  // 0032CAEC push esi
    Push(c, c.edi);  // 0032CAED push edi
    // 0032CAEE mov edi, edi (filler)
loc_0032CAF0:
    c.ebp = 0u;  // 0032CAF0 xor ebp, ebp
    W32(c.esp + 0x14u, 0x30u);  // 0032CAF2 mov dword ptr [esp+0x14], 0x30
    c.edi = 0x50u;  // 0032CAFA mov edi, 0x50
loc_0032CB00:
    c.eax = R32(c.esp + 0x1Cu);  // 0032CB00 mov eax, [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0032CB04 fld [esp+0x24]
    c.ecx = R32(c.eax + 0x20u);  // 0032CB08 mov ecx, [eax+0x20]
    c.edx = R32(c.esp + 0x18u);  // 0032CB0B mov edx, [esp+0x18]
    c.esi = R32(c.ecx + c.edx * 4);  // 0032CB0F mov esi, [ecx+edx*4]
    c.ebx = R32(c.edi + c.esi * 1);  // 0032CB12 mov ebx, [edi+esi*1]
    c.eax = c.ebx;  // 0032CB15 mov eax, ebx
    c.eax = c.eax >> 8u;  // 0032CB17 shr eax, 0x08
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 0032CB1A mov byte ptr [esp+0x11], al
    c.eax = c.ebx;  // 0032CB1E mov eax, ebx
    c.eax = c.eax >> 16u;  // 0032CB20 shr eax, 0x10
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 0032CB23 mov byte ptr [esp+0x12], al
    c.eax = R32(c.esp + 0x14u);  // 0032CB27 mov eax, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.eax + c.esi); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032CB2B fmul [eax+esi*1]
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032CB2E fmul [0x0083EB8C]
    CallAt(c, 0x001F0BF4, 0x0032CB39);  // 0032CB34 call 0x001F0BF4
    c.edx = uint32_t(R8(c.esp + 0x12u));  // 0032CB39 movzx edx, byte ptr [esp+0x12]
    c.ecx = 0u;  // 0032CB3E xor ecx, ecx
    SetHigh8(c.ecx, (c.eax & 0xFF));  // 0032CB40 mov ch, al
    c.eax = uint32_t(R8(c.esp + 0x11u));  // 0032CB42 movzx eax, byte ptr [esp+0x11]
    c.esi = c.esi + 0x40u;  // 0032CB47 add esi, 0x40
    c.ecx = c.ecx | c.edx;  // 0032CB4A or ecx, edx
    c.ecx = c.ecx << 8u;  // 0032CB4C shl ecx, 0x08
    c.ecx = c.ecx | c.eax;  // 0032CB4F or ecx, eax
    c.edx = (c.ebx & 0xFF);  // 0032CB51 movzx edx, bl
    c.ecx = c.ecx << 8u;  // 0032CB54 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032CB57 or ecx, edx
    Push(c, c.ecx);  // 0032CB59 push ecx
    Push(c, c.ebp);  // 0032CB5A push ebp
    Push(c, c.esi);  // 0032CB5B push esi
    CallAt(c, 0x0005DF90, 0x0032CB61);  // 0032CB5C call 0x0005DF90
    c.ecx = R32(c.esp + 0x20u);  // 0032CB61 mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0032CB65 add esp, 0x0C
    c.edi = c.edi + 0x14u;  // 0032CB68 add edi, 0x14
    c.ecx = c.ecx + 0x4u;  // 0032CB6B add ecx, 0x04
    c.ebp = c.ebp + 1u;  // 0032CB6E inc ebp
    ua = c.edi; ub = 0xA0u;
    W32(c.esp + 0x14u, c.ecx);  // 0032CB75 mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0032CB00;  // 0032CB79 jl 0x0032CB00
    c.eax = R32(c.esp + 0x18u);  // 0032CB7B mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0032CB7F mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + 0x28u);  // 0032CB83 mov edx, [ecx+0x28]
    c.eax = c.eax + 1u;  // 0032CB86 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x18u, c.eax);  // 0032CB89 mov [esp+0x18], eax
    if (ua < ub) goto loc_0032CAF0;  // 0032CB8D jb 0x0032CAF0
    c.edi = Pop(c);  // 0032CB93 pop edi
    c.esi = Pop(c);  // 0032CB94 pop esi
    c.ebp = Pop(c);  // 0032CB95 pop ebp
    c.ebx = Pop(c);  // 0032CB96 pop ebx
loc_0032CB97:
    c.esp = c.esp + 0x10u;  // 0032CB97 add esp, 0x10
    return Ret(c, 0x4);  // 0032CB9A ret 0x04
}

// UIMenu_FreeItems (0032EA00)
// a menu's items deleted and their array freed (+4, count +0x26), its select sound (+0x2c) stopped while it plays,
// then the three cleared; the menu in esi. eax: the stop's result, else the sound's slot
void UIMenu_FreeItems(X86Context& c) {
    Push(c, c.edi);  // 0032EA00 push edi
    c.edi = 0u;  // 0032EA01 xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.edi & 0xFFFF))) goto loc_0032EA33;  // 0032EA07 jle 0x0032EA33
    // 0032EA09 lea esp, [esp] (filler)
loc_0032EA10:
    c.eax = R32(c.esi + 0x4u);  // 0032EA10 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edi * 4);  // 0032EA13 mov ecx, [eax+edi*4]
    if (c.ecx != 0) {  // 0032EA18 jz 0x0032EA20
        c.edx = R32(c.ecx);  // 0032EA1A mov edx, [ecx]
        Push(c, 0x1u);  // 0032EA1C push 0x01
        CallAt(c, R32(c.edx), 0x0032EA20);  // 0032EA1E call [edx]
    }
    c.eax = R32(c.esi + 0x4u);  // 0032EA20 mov eax, [esi+0x04]
    W32(c.eax + c.edi * 4, 0x0u);  // 0032EA23 mov dword ptr [eax+edi*4], 0x00
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 0032EA2A movsx ecx, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 0032EA2E inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0032EA10;  // 0032EA31 jl 0x0032EA10
loc_0032EA33:
    c.edx = R32(c.esi + 0x4u);  // 0032EA33 mov edx, [esi+0x04]
    Push(c, c.edx);  // 0032EA36 push edx
    CallAt(c, 0x000428D0, 0x0032EA3C);  // 0032EA37 call 0x000428D0
    c.ecx = R32(c.esi + 0x2Cu);  // 0032EA3C mov ecx, [esi+0x2C]
    c.eax = c.ecx;  // 0032EA3F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032EA41 and eax, 0xFFF
    c.esp = c.esp + 0x4u;  // 0032EA46 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032EA95;  // 0032EA4E jnl 0x0032EA95
    c.edi = R32(c.eax * 8 + 0x962864u);  // 0032EA50 mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 0032EA57 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0032EA59 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0032EA95;  // 0032EA5E jnz 0x0032EA95
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0032EA60 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0032EA95;  // 0032EA69 jz 0x0032EA95
    c.eax = c.ecx;  // 0032EA6B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0032EA6D and eax, 0xFFF
    c.edi = 0u;  // 0032EA72 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0032EA90;  // 0032EA79 jnl 0x0032EA90
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0032EA7B mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0032EA82 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0032EA90;  // 0032EA87 jnz 0x0032EA90
    c.edi = R32(c.eax * 8 + 0x962860u);  // 0032EA89 mov edi, [eax*8+0x962860]
loc_0032EA90:
    CallAt(c, 0x002C3400, 0x0032EA95);  // 0032EA90 call 0x002C3400
loc_0032EA95:
    W32(c.esi + 0x2Cu, 0x0u);  // 0032EA95 mov dword ptr [esi+0x2C], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 0032EA9C mov dword ptr [esi+0x04], 0x00
    W16(c.esi + 0x26u, uint16_t(0x0u));  // 0032EAA3 mov word ptr [esi+0x26], 0x00
    c.edi = Pop(c);  // 0032EAA9 pop edi
    return Ret(c);  // 0032EAAA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030D140) { decomp::exact::FE_SplitPlayTime(ctx); }
DECOMP_FUNC(0030DAA0) { decomp::exact::FE_BonusConceptReleaseImage(ctx); }
DECOMP_FUNC(0030DB00) { decomp::exact::FE_BonusVehicleReleaseImage(ctx); }
DECOMP_FUNC(0030DB60) { decomp::exact::FE_BonusWeaponReleaseImage(ctx); }
DECOMP_FUNC(0030DBC0) { decomp::exact::FE_BonusCharacterSetText(ctx); }
DECOMP_FUNC(0030DCC0) { decomp::exact::FE_BonusMainReleaseImage(ctx); }
DECOMP_FUNC(003158A0) { decomp::exact::UITextLine_Dtor(ctx); }
DECOMP_FUNC(003158D0) { decomp::exact::UITextLine_Construct(ctx); }
DECOMP_FUNC(003159C0) { decomp::exact::UITextBase_CopyFrom(ctx); }
DECOMP_FUNC(003166A0) { decomp::exact::UIPicture_ScaleXForAspect(ctx); }
DECOMP_FUNC(003307A0) { decomp::exact::MissionSuccessFailMenu_ReloadCheckpoint(ctx); }
DECOMP_FUNC(003346E0) { decomp::exact::FE_CheckStartupStorage(ctx); }
DECOMP_FUNC(00013D60) { decomp::exact::ScrWaitBase_DeletingDtor(ctx); }
DECOMP_FUNC(000142C0) { decomp::exact::ScrNotify_DeletingDtor(ctx); }
DECOMP_FUNC(00014C50) { decomp::exact::ScrStringHolder_DeletingDtor(ctx); }
DECOMP_FUNC(002AB920) { decomp::exact::UI_VMGetString(ctx); }
DECOMP_FUNC(002AB950) { decomp::exact::UI_EmptyUnused_2AB950(ctx); }
DECOMP_FUNC(002AC120) { decomp::exact::UI_VMCall13(ctx); }
DECOMP_FUNC(002AC140) { decomp::exact::UI_VMCall10(ctx); }
DECOMP_FUNC(002AC150) { decomp::exact::UI_VMCall0F(ctx); }
DECOMP_FUNC(002AC160) { decomp::exact::UI_VMCall0E(ctx); }
DECOMP_FUNC(002AC170) { decomp::exact::UI_VMCall0D(ctx); }
DECOMP_FUNC(002AC1E0) { decomp::exact::UI_VMCall02IfLoaded(ctx); }
DECOMP_FUNC(002AC400) { decomp::exact::UI_EmptyUnused_2AC400(ctx); }
DECOMP_FUNC(002AC410) { decomp::exact::UI_EmptyUnused_2AC410(ctx); }
DECOMP_FUNC(002B5E80) { decomp::exact::String_OrEmpty(ctx); }
DECOMP_FUNC(0030D0B0) { decomp::exact::FE_FormatPlayTime(ctx); }
DECOMP_FUNC(0030F880) { decomp::exact::UIText_SetLineSpacing(ctx); }
DECOMP_FUNC(0030FA60) { decomp::exact::UITextBase_ApplyAlignOffset(ctx); }
DECOMP_FUNC(0030FBD0) { decomp::exact::UITextBase_SetFadeTime(ctx); }
DECOMP_FUNC(0030FC20) { decomp::exact::UIElement_SetAlign(ctx); }
DECOMP_FUNC(00310110) { decomp::exact::UIPicture_SetRect(ctx); }
DECOMP_FUNC(00310560) { decomp::exact::UIQuad_PlaceScaled(ctx); }
DECOMP_FUNC(0032B940) { decomp::exact::UIText_AllocLines(ctx); }
DECOMP_FUNC(0032BAB0) { decomp::exact::UIText_DrawLines(ctx); }
DECOMP_FUNC(0032C200) { decomp::exact::UIPicture_GetBounds(ctx); }
DECOMP_FUNC(0032C430) { decomp::exact::UIPicture_GetBounds_0032C430(ctx); }
DECOMP_FUNC(0032C660) { decomp::exact::UIPicture_ResetTransform(ctx); }
DECOMP_FUNC(0032CAD0) { decomp::exact::UIPicture_SetVertexScaledAlpha(ctx); }
DECOMP_FUNC(0032EA00) { decomp::exact::UIMenu_FreeItems(ctx); }
