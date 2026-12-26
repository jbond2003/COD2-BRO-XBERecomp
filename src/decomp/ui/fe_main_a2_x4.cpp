// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusItemSetText (0031BE80)
// a bonus screen's item texts (esi the menu; the item is its +0x22): its title "%d"-style text (the item number and
// name, the names at names) into the text +0x3c, its description into the text +0x44 (its +0x140 method: width 300,
// no limit), and its count line into the text +0x40: the name and the item's number read from the bonus stats
// (0x312e30 of 0x95f924 into the frame), picked by the game's jump table (cases up to max; 0 past it). The text is
// printed into the game's 0x68-byte frame, at its esp (sprintf)
void BonusItemSetText(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BE80 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + c.eax * 4 + 0x70u);  // 0031BE84 mov ecx, [esi+eax*4+0x70]
    c.esp = c.esp - 0x68u;  // 0031BE88 sub esp, 0x68
    Push(c, c.ecx);  // 0031BE8B push ecx
    c.eax = c.eax + 1u;  // 0031BE8C inc eax
    Push(c, c.eax);  // 0031BE8D push eax
    c.edx = c.esp + 0x8u;  // 0031BE8E lea edx, [esp+0x08]
    Push(c, 0x82B3E0u);  // 0031BE92 push 0x82B3E0
    Push(c, c.edx);  // 0031BE97 push edx
    CallAt(c, 0x001EE901, 0x0031BE9D);  // 0031BE98 call 0x001EE901
    c.ecx = R32(c.esi + 0x3Cu);  // 0031BE9D mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 0031BEA0 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031BEA2 add esp, 0x10
    c.edx = c.esp;  // 0031BEA5 lea edx, [esp]
    Push(c, c.edx);  // 0031BEA8 push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031BEAC);  // 0031BEA9 call [eax+0x6C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BEAC movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + c.eax * 4 + 0x70u);  // 0031BEB0 mov ecx, [esi+eax*4+0x70]
    Push(c, c.ecx);  // 0031BEB4 push ecx
    c.eax = c.eax + 1u;  // 0031BEB5 inc eax
    Push(c, c.eax);  // 0031BEB6 push eax
    c.edx = c.esp + 0x8u;  // 0031BEB7 lea edx, [esp+0x08]
    Push(c, 0x82B3C8u);  // 0031BEBB push 0x82B3C8
    Push(c, c.edx);  // 0031BEC0 push edx
    CallAt(c, 0x001EE901, 0x0031BEC6);  // 0031BEC1 call 0x001EE901
    c.ecx = R32(c.esi + 0x44u);  // 0031BEC6 mov ecx, [esi+0x44]
    c.eax = R32(c.ecx);  // 0031BEC9 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031BECB add esp, 0x10
    Push(c, 0xBF800000u);  // 0031BECE push 0xBF800000
    Push(c, 0x12Cu);  // 0031BED3 push 0x12C
    c.edx = c.esp + 0x8u;  // 0031BED8 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0031BEDC push edx
    CallAt(c, R32(c.eax + 0x140u), 0x0031BEE3);  // 0031BEDD call [eax+0x140]
    c.eax = c.esp + 0x20u;  // 0031BEE3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0031BEE7 push eax
    Push(c, 0x95F924u);  // 0031BEE8 push 0x95F924
    CallAt(c, 0x00312E30, 0x0031BEF2);  // 0031BEED call 0x00312E30
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BEF2 movsx eax, word ptr [esi+0x22]
    if (c.eax > 0x5u) goto loc_0031BF26;  // 0031BEF9 jnbe 0x0031BF26
    switch (R32(c.eax * 4 + 0x31BF50u)) {  // 0031BEFB jmp [eax*4+0x31BF50]
    case 0x31BF02u: goto loc_0031BF02;
    case 0x31BF08u: goto loc_0031BF08;
    case 0x31BF1Au: goto loc_0031BF1A;
    case 0x31BF14u: goto loc_0031BF14;
    case 0x31BF0Eu: goto loc_0031BF0E;
    case 0x31BF20u: goto loc_0031BF20;
    default: return Jump(c, R32(c.eax * 4 + 0x31BF50u));
    }
loc_0031BF02:
    c.ecx = R32(c.esp + 0x48u);  // 0031BF02 mov ecx, [esp+0x48]
    goto loc_0031BF28;  // 0031BF06 jmp 0x0031BF28
loc_0031BF08:
    c.ecx = R32(c.esp + 0x4Cu);  // 0031BF08 mov ecx, [esp+0x4C]
    goto loc_0031BF28;  // 0031BF0C jmp 0x0031BF28
loc_0031BF0E:
    c.ecx = R32(c.esp + 0x58u);  // 0031BF0E mov ecx, [esp+0x58]
    goto loc_0031BF28;  // 0031BF12 jmp 0x0031BF28
loc_0031BF14:
    c.ecx = R32(c.esp + 0x54u);  // 0031BF14 mov ecx, [esp+0x54]
    goto loc_0031BF28;  // 0031BF18 jmp 0x0031BF28
loc_0031BF1A:
    c.ecx = R32(c.esp + 0x50u);  // 0031BF1A mov ecx, [esp+0x50]
    goto loc_0031BF28;  // 0031BF1E jmp 0x0031BF28
loc_0031BF20:
    c.ecx = R32(c.esp + 0x5Cu);  // 0031BF20 mov ecx, [esp+0x5C]
    goto loc_0031BF28;  // 0031BF24 jmp 0x0031BF28
loc_0031BF26:
    c.ecx = 0u;  // 0031BF26 xor ecx, ecx
loc_0031BF28:
    Push(c, c.ecx);  // 0031BF28 push ecx
    c.ecx = R32(c.esi + c.eax * 4 + 0x70u);  // 0031BF29 mov ecx, [esi+eax*4+0x70]
    Push(c, c.ecx);  // 0031BF2D push ecx
    c.edx = c.esp + 0x8u;  // 0031BF2E lea edx, [esp+0x08]
    Push(c, 0x82BB5Cu);  // 0031BF32 push 0x82BB5C
    Push(c, c.edx);  // 0031BF37 push edx
    CallAt(c, 0x001EE901, 0x0031BF3D);  // 0031BF38 call 0x001EE901
    c.ecx = R32(c.esi + 0x40u);  // 0031BF3D mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 0031BF40 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031BF42 add esp, 0x10
    c.edx = c.esp;  // 0031BF45 lea edx, [esp]
    Push(c, c.edx);  // 0031BF48 push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031BF4C);  // 0031BF49 call [eax+0x6C]
    c.esp = c.esp + 0x68u;  // 0031BF4C add esp, 0x68
    return Ret(c);  // 0031BF4F ret
}

// BonusItemSetText_0031CC30 (0031CC30)
// a bonus screen's item texts (esi the menu; the item is its +0x22): its title "%d"-style text (the item number and
// name, the names at names) into the text +0x3c, its description into the text +0x44 (its +0x140 method: width 300,
// no limit), and its count line into the text +0x40: the name and the item's number read from the bonus stats
// (0x312e30 of 0x95f924 into the frame), picked by the game's jump table (cases up to max; 0 past it). The text is
// printed into the game's 0x68-byte frame, at its esp (sprintf)
void BonusItemSetText_0031CC30(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031CC30 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + c.eax * 4 + 0x84u);  // 0031CC34 mov ecx, [esi+eax*4+0x84]
    c.esp = c.esp - 0x68u;  // 0031CC3B sub esp, 0x68
    Push(c, c.ecx);  // 0031CC3E push ecx
    c.eax = c.eax + 1u;  // 0031CC3F inc eax
    Push(c, c.eax);  // 0031CC40 push eax
    c.edx = c.esp + 0x8u;  // 0031CC41 lea edx, [esp+0x08]
    Push(c, 0x82B564u);  // 0031CC45 push 0x82B564
    Push(c, c.edx);  // 0031CC4A push edx
    CallAt(c, 0x001EE901, 0x0031CC50);  // 0031CC4B call 0x001EE901
    c.ecx = R32(c.esi + 0x3Cu);  // 0031CC50 mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 0031CC53 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031CC55 add esp, 0x10
    c.edx = c.esp;  // 0031CC58 lea edx, [esp]
    Push(c, c.edx);  // 0031CC5B push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031CC5F);  // 0031CC5C call [eax+0x6C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031CC5F movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + c.eax * 4 + 0x84u);  // 0031CC63 mov ecx, [esi+eax*4+0x84]
    Push(c, c.ecx);  // 0031CC6A push ecx
    c.eax = c.eax + 1u;  // 0031CC6B inc eax
    Push(c, c.eax);  // 0031CC6C push eax
    c.edx = c.esp + 0x8u;  // 0031CC6D lea edx, [esp+0x08]
    Push(c, 0x82B54Cu);  // 0031CC71 push 0x82B54C
    Push(c, c.edx);  // 0031CC76 push edx
    CallAt(c, 0x001EE901, 0x0031CC7C);  // 0031CC77 call 0x001EE901
    c.ecx = R32(c.esi + 0x44u);  // 0031CC7C mov ecx, [esi+0x44]
    c.eax = R32(c.ecx);  // 0031CC7F mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031CC81 add esp, 0x10
    Push(c, 0xBF800000u);  // 0031CC84 push 0xBF800000
    Push(c, 0x12Cu);  // 0031CC89 push 0x12C
    c.edx = c.esp + 0x8u;  // 0031CC8E lea edx, [esp+0x08]
    Push(c, c.edx);  // 0031CC92 push edx
    CallAt(c, R32(c.eax + 0x140u), 0x0031CC99);  // 0031CC93 call [eax+0x140]
    c.eax = c.esp + 0x20u;  // 0031CC99 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0031CC9D push eax
    Push(c, 0x95F924u);  // 0031CC9E push 0x95F924
    CallAt(c, 0x00312E30, 0x0031CCA8);  // 0031CCA3 call 0x00312E30
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031CCA8 movsx ecx, word ptr [esi+0x22]
    if (c.ecx > 0x9u) goto loc_0031CCF4;  // 0031CCAF jnbe 0x0031CCF4
    switch (R32(c.ecx * 4 + 0x31CD24u)) {  // 0031CCB1 jmp [ecx*4+0x31CD24]
    case 0x31CCB8u: goto loc_0031CCB8;
    case 0x31CCBEu: goto loc_0031CCBE;
    case 0x31CCC4u: goto loc_0031CCC4;
    case 0x31CCCAu: goto loc_0031CCCA;
    case 0x31CCD0u: goto loc_0031CCD0;
    case 0x31CCD6u: goto loc_0031CCD6;
    case 0x31CCDCu: goto loc_0031CCDC;
    case 0x31CCE2u: goto loc_0031CCE2;
    case 0x31CCE8u: goto loc_0031CCE8;
    case 0x31CCEEu: goto loc_0031CCEE;
    default: return Jump(c, R32(c.ecx * 4 + 0x31CD24u));
    }
loc_0031CCB8:
    c.eax = R32(c.esp + 0x20u);  // 0031CCB8 mov eax, [esp+0x20]
    goto loc_0031CCF6;  // 0031CCBC jmp 0x0031CCF6
loc_0031CCBE:
    c.eax = R32(c.esp + 0x24u);  // 0031CCBE mov eax, [esp+0x24]
    goto loc_0031CCF6;  // 0031CCC2 jmp 0x0031CCF6
loc_0031CCC4:
    c.eax = R32(c.esp + 0x28u);  // 0031CCC4 mov eax, [esp+0x28]
    goto loc_0031CCF6;  // 0031CCC8 jmp 0x0031CCF6
loc_0031CCCA:
    c.eax = R32(c.esp + 0x2Cu);  // 0031CCCA mov eax, [esp+0x2C]
    goto loc_0031CCF6;  // 0031CCCE jmp 0x0031CCF6
loc_0031CCD0:
    c.eax = R32(c.esp + 0x30u);  // 0031CCD0 mov eax, [esp+0x30]
    goto loc_0031CCF6;  // 0031CCD4 jmp 0x0031CCF6
loc_0031CCD6:
    c.eax = R32(c.esp + 0x34u);  // 0031CCD6 mov eax, [esp+0x34]
    goto loc_0031CCF6;  // 0031CCDA jmp 0x0031CCF6
loc_0031CCDC:
    c.eax = R32(c.esp + 0x38u);  // 0031CCDC mov eax, [esp+0x38]
    goto loc_0031CCF6;  // 0031CCE0 jmp 0x0031CCF6
loc_0031CCE2:
    c.eax = R32(c.esp + 0x3Cu);  // 0031CCE2 mov eax, [esp+0x3C]
    goto loc_0031CCF6;  // 0031CCE6 jmp 0x0031CCF6
loc_0031CCE8:
    c.eax = R32(c.esp + 0x40u);  // 0031CCE8 mov eax, [esp+0x40]
    goto loc_0031CCF6;  // 0031CCEC jmp 0x0031CCF6
loc_0031CCEE:
    c.eax = R32(c.esp + 0x44u);  // 0031CCEE mov eax, [esp+0x44]
    goto loc_0031CCF6;  // 0031CCF2 jmp 0x0031CCF6
loc_0031CCF4:
    c.eax = 0u;  // 0031CCF4 xor eax, eax
loc_0031CCF6:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x84u);  // 0031CCF6 mov ecx, [esi+ecx*4+0x84]
    Push(c, c.eax);  // 0031CCFD push eax
    Push(c, c.ecx);  // 0031CCFE push ecx
    c.edx = c.esp + 0x8u;  // 0031CCFF lea edx, [esp+0x08]
    Push(c, 0x82BB5Cu);  // 0031CD03 push 0x82BB5C
    Push(c, c.edx);  // 0031CD08 push edx
    CallAt(c, 0x001EE901, 0x0031CD0E);  // 0031CD09 call 0x001EE901
    c.ecx = R32(c.esi + 0x40u);  // 0031CD0E mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 0031CD11 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 0031CD13 add esp, 0x10
    c.edx = c.esp;  // 0031CD16 lea edx, [esp]
    Push(c, c.edx);  // 0031CD19 push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031CD1D);  // 0031CD1A call [eax+0x6C]
    c.esp = c.esp + 0x68u;  // 0031CD1D add esp, 0x68
    return Ret(c);  // 0031CD20 ret
}

// FE_BonusCharacterLabel (0031D880)
// the bonus characters' labels: the profile's mission totals summed (Profile_SumMissionStats into the frame), the
// seven characters enabled up to the number seen (+0x40 of the totals), their names set, a locked text on each one
// that refuses selection, the locks noted (0x31d6b0, edi the menu); the help offset (+0x3c) and flag (+0x40) reset
void FE_BonusCharacterLabel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 0031D880 sub esp, 0x48
    Push(c, c.ebx);  // 0031D883 push ebx
    Push(c, c.esi);  // 0031D884 push esi
    Push(c, c.edi);  // 0031D885 push edi
    c.edi = c.eax;  // 0031D886 mov edi, eax
    c.eax = c.esp + 0xCu;  // 0031D888 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0031D88C push eax
    Push(c, 0x95F924u);  // 0031D88D push 0x95F924
    CallAt(c, 0x00312E30, 0x0031D897);  // 0031D892 call 0x00312E30
    c.ebx = R32(c.esp + 0x4Cu);  // 0031D897 mov ebx, [esp+0x4C]
    c.eax = 0u;  // 0031D89B xor eax, eax
    // 0031D89D lea ecx, [ecx] (filler)
loc_0031D8A0:
    c.ecx = R32(c.edi + 0x4u);  // 0031D8A0 mov ecx, [edi+0x04]
    c.esi = c.eax + 0x1u;  // 0031D8A3 lea esi, [eax+0x01]
    ua = c.ebx; ub = c.esi;
    c.eax = R32(c.ecx + c.eax * 4);  // 0031D8A8 mov eax, [ecx+eax*4]
    c.edx = R32(c.eax);  // 0031D8AB mov edx, [eax]
    c.ecx = c.eax;  // 0031D8AD mov ecx, eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0031D8AF jl 0x0031D8B5
        Push(c, 0x0u);  // 0031D8B1 push 0x00
        goto loc_0031D8B7;  // 0031D8B3 jmp 0x0031D8B7
    }
    Push(c, 0x1u);  // 0031D8B5 push 0x01
loc_0031D8B7:
    CallAt(c, R32(c.edx + 0x20u), 0x0031D8BA);  // 0031D8B7 call [edx+0x20]
    c.eax = c.esi;  // 0031D8BA mov eax, esi
    if (int32_t(c.eax) < int32_t(0x7u)) goto loc_0031D8A0;  // 0031D8BF jl 0x0031D8A0
    c.eax = R32(c.edi + 0x4u);  // 0031D8C1 mov eax, [edi+0x04]
    c.ecx = R32(c.eax);  // 0031D8C4 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0031D8C6 mov edx, [ecx]
    Push(c, 0x82B9A8u);  // 0031D8C8 push 0x82B9A8
    CallAt(c, R32(c.edx + 0x30u), 0x0031D8D0);  // 0031D8CD call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D8D0 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031D8D3 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031D8D6 mov edx, [ecx]
    Push(c, 0x82B994u);  // 0031D8D8 push 0x82B994
    CallAt(c, R32(c.edx + 0x30u), 0x0031D8E0);  // 0031D8DD call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D8E0 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0031D8E3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0031D8E6 mov edx, [ecx]
    Push(c, 0x82B980u);  // 0031D8E8 push 0x82B980
    CallAt(c, R32(c.edx + 0x30u), 0x0031D8F0);  // 0031D8ED call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D8F0 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0031D8F3 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0031D8F6 mov edx, [ecx]
    Push(c, 0x82B96Cu);  // 0031D8F8 push 0x82B96C
    CallAt(c, R32(c.edx + 0x30u), 0x0031D900);  // 0031D8FD call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D900 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0031D903 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0031D906 mov edx, [ecx]
    Push(c, 0x82B958u);  // 0031D908 push 0x82B958
    CallAt(c, R32(c.edx + 0x30u), 0x0031D910);  // 0031D90D call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D910 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0031D913 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0031D916 mov edx, [ecx]
    Push(c, 0x82B944u);  // 0031D918 push 0x82B944
    CallAt(c, R32(c.edx + 0x30u), 0x0031D920);  // 0031D91D call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D920 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 0031D923 mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 0031D926 mov edx, [ecx]
    Push(c, 0x82B930u);  // 0031D928 push 0x82B930
    CallAt(c, R32(c.edx + 0x30u), 0x0031D930);  // 0031D92D call [edx+0x30]
    c.esi = 0u;  // 0031D930 xor esi, esi
loc_0031D932:
    c.eax = R32(c.edi + 0x4u);  // 0031D932 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031D935 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031D938 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031D93D);  // 0031D93A call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 0031D93F jnz 0x0031D951
        c.eax = R32(c.edi + 0x4u);  // 0031D941 mov eax, [edi+0x04]
        c.ecx = R32(c.esi + c.eax * 1);  // 0031D944 mov ecx, [esi+eax*1]
        c.edx = R32(c.ecx);  // 0031D947 mov edx, [ecx]
        Push(c, 0x82BB8Cu);  // 0031D949 push 0x82BB8C
        CallAt(c, R32(c.edx + 0x30u), 0x0031D951);  // 0031D94E call [edx+0x30]
    }
    c.esi = c.esi + 0x4u;  // 0031D951 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x1Cu)) goto loc_0031D932;  // 0031D957 jl 0x0031D932
    CallAt(c, 0x0031D6B0, 0x0031D95E);  // 0031D959 call 0x0031D6B0
    LoadSS(c, 0, R32(0x83EB20u));  // 0031D95E movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi + 0x3Cu, c.xmm[0].u[0]);  // 0031D966 movss [edi+0x3C], xmm0
    W8(c.edi + 0x40u, uint8_t(0x0u));  // 0031D96B mov byte ptr [edi+0x40], 0x00
    c.edi = Pop(c);  // 0031D96F pop edi
    c.esi = Pop(c);  // 0031D970 pop esi
    c.ebx = Pop(c);  // 0031D971 pop ebx
    c.esp = c.esp + 0x48u;  // 0031D972 add esp, 0x48
    return Ret(c);  // 0031D975 ret
}

// UIText_Dtor (00320790)
// UIText's destructor (the text in esi): its lines (+0x80) deleted as an array, then UITextBase's
void UIText_Dtor(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x80u);  // 00320790 mov eax, [esi+0x80]
    ua = c.eax;
    W32(c.esi, 0x82A450u);  // 00320798 mov dword ptr [esi], 0x82A450
    if (ua != 0) {  // 0032079E jz 0x003207B1
        Push(c, 0x3u);  // 003207A0 push 0x03
        CallAt(c, 0x00012480, 0x003207A7);  // 003207A2 call 0x00012480
        W32(c.esi + 0x80u, 0x0u);  // 003207A7 mov dword ptr [esi+0x80], 0x00
    }
    c.eax = R32(c.esi + 0x14u);  // 003207B1 mov eax, [esi+0x14]
    ua = c.eax;
    W32(c.esi, 0x8298B8u);  // 003207B6 mov dword ptr [esi], 0x8298B8
    if (ua != 0) {  // 003207BC jz 0x003207CE
        Push(c, c.eax);  // 003207BE push eax
        CallAt(c, 0x000428D0, 0x003207C4);  // 003207BF call 0x000428D0
        c.esp = c.esp + 0x4u;  // 003207C4 add esp, 0x04
        W32(c.esi + 0x14u, 0x0u);  // 003207C7 mov dword ptr [esi+0x14], 0x00
    }
    c.ecx = c.esi + 0x54u;  // 003207CE lea ecx, [esi+0x54]
    CallAt(c, 0x0011D640, 0x003207D6);  // 003207D1 call 0x0011D640
    c.ecx = c.esi + 0x1Cu;  // 003207D6 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011D640, 0x003207DE);  // 003207D9 call 0x0011D640
    W32(c.esi, 0x829244u);  // 003207DE mov dword ptr [esi], 0x829244
    return Ret(c);  // 003207E4 ret
}

// UIWorldPicture_Construct (00321830)
// a world picture made (the picture in ecx, its name in eax): a picture (UIPicture_Init), then its vtable 0x828df8
// and its world position (+0x40) the constant at 0x922eb8 and then (0, 0, 0). Returns the picture
void UIWorldPicture_Construct(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00321830 sub esp, 0x0C
    Push(c, c.esi);  // 00321833 push esi
    c.esi = c.ecx;  // 00321834 mov esi, ecx
    Push(c, c.eax);  // 00321836 push eax
    CallAt(c, 0x00317050, 0x0032183C);  // 00321837 call 0x00317050
    LoadSS(c, 0, R32(0x922EB8u));  // 0032183C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi, 0x828DF8u);  // 00321844 mov dword ptr [esi], 0x828DF8
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0032184A movss [esi+0x40], xmm0
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 0032184F movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 00321854 movss [esi+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 00321859 xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0032185C movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 00321862 mov ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00321866 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0032186C mov edx, [esp+0x08]
    W32(c.esi + 0x40u, c.ecx);  // 00321870 mov [esi+0x40], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00321873 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 00321879 mov eax, [esp+0x0C]
    W32(c.esi + 0x44u, c.edx);  // 0032187D mov [esi+0x44], edx
    W32(c.esi + 0x48u, c.eax);  // 00321880 mov [esi+0x48], eax
    c.eax = c.esi;  // 00321883 mov eax, esi
    c.esi = Pop(c);  // 00321885 pop esi
    c.esp = c.esp + 0xCu;  // 00321886 add esp, 0x0C
    return Ret(c);  // 00321889 ret
}

// UIPicture_SetColorRGB (00321940)
// every vertex of every quad of a picture given a colour's red, green and blue (the colour on the stack) with the
// vertex's own alpha; the green byte is left in the colour's own argument slot, as the game's code does. eax the
// quad count, or 0
void UIPicture_SetColorRGB(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00321940 sub esp, 0x08
    Push(c, c.ebx);  // 00321943 push ebx
    Push(c, c.ebp);  // 00321944 push ebp
    c.ebp = c.ecx;  // 00321945 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 00321947 mov eax, [ebp+0x28]
    c.ebx = 0u;  // 0032194A xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_003219C8;  // 0032194E jbe 0x003219C8
    c.eax = R32(c.esp + 0x14u);  // 00321950 mov eax, [esp+0x14]
    c.eax = c.eax >> 16u;  // 00321954 shr eax, 0x10
    c.eax = (c.eax & 0xFF);  // 00321957 movzx eax, al
    W32(c.esp + 0x8u, c.eax);  // 0032195A mov [esp+0x08], eax
    c.eax = R32(c.esp + 0x14u);  // 0032195E mov eax, [esp+0x14]
    c.ecx = ((c.eax >> 8) & 0xFF);  // 00321962 movzx ecx, ah
    c.edx = (c.eax & 0xFF);  // 00321965 movzx edx, al
    Push(c, c.esi);  // 00321968 push esi
    W32(c.esp + 0x18u, c.ecx);  // 00321969 mov [esp+0x18], ecx
    W32(c.esp + 0x10u, c.edx);  // 0032196D mov [esp+0x10], edx
    Push(c, c.edi);  // 00321971 push edi
loc_00321972:
    c.edi = 0u;  // 00321972 xor edi, edi
    c.esi = 0x50u;  // 00321974 mov esi, 0x50
    // 00321979 lea esp, [esp] (filler)
loc_00321980:
    c.eax = R32(c.ebp + 0x20u);  // 00321980 mov eax, [ebp+0x20]
    c.eax = R32(c.eax + c.ebx * 4);  // 00321983 mov eax, [eax+ebx*4]
    c.edx = R32(c.esp + 0x10u);  // 00321986 mov edx, [esp+0x10]
    c.ecx = 0u;  // 0032198A xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 0032198C mov ch, byte ptr [esi+eax*1+0x03]
    c.eax = c.eax + 0x40u;  // 00321990 add eax, 0x40
    c.ecx = c.ecx | c.edx;  // 00321993 or ecx, edx
    c.edx = R32(c.esp + 0x1Cu);  // 00321995 mov edx, [esp+0x1C]
    c.ecx = c.ecx << 8u;  // 00321999 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0032199C or ecx, edx
    c.edx = R32(c.esp + 0x14u);  // 0032199E mov edx, [esp+0x14]
    c.ecx = c.ecx << 8u;  // 003219A2 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 003219A5 or ecx, edx
    Push(c, c.ecx);  // 003219A7 push ecx
    Push(c, c.edi);  // 003219A8 push edi
    Push(c, c.eax);  // 003219A9 push eax
    CallAt(c, 0x0005DF90, 0x003219AF);  // 003219AA call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 003219AF add esp, 0x0C
    c.esi = c.esi + 0x14u;  // 003219B2 add esi, 0x14
    c.edi = c.edi + 1u;  // 003219B5 inc edi
    if (int32_t(c.esi) < int32_t(0xA0u)) goto loc_00321980;  // 003219BC jl 0x00321980
    c.eax = R32(c.ebp + 0x28u);  // 003219BE mov eax, [ebp+0x28]
    c.ebx = c.ebx + 1u;  // 003219C1 inc ebx
    if (c.ebx < c.eax) goto loc_00321972;  // 003219C4 jb 0x00321972
    c.edi = Pop(c);  // 003219C6 pop edi
    c.esi = Pop(c);  // 003219C7 pop esi
loc_003219C8:
    c.ebp = Pop(c);  // 003219C8 pop ebp
    c.ebx = Pop(c);  // 003219C9 pop ebx
    c.esp = c.esp + 0x8u;  // 003219CA add esp, 0x08
    return Ret(c, 0x4);  // 003219CD ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031BE80) { decomp::exact::BonusItemSetText(ctx); }
DECOMP_FUNC(0031CC30) { decomp::exact::BonusItemSetText_0031CC30(ctx); }
DECOMP_FUNC(0031D880) { decomp::exact::FE_BonusCharacterLabel(ctx); }
DECOMP_FUNC(00320790) { decomp::exact::UIText_Dtor(ctx); }
DECOMP_FUNC(00321830) { decomp::exact::UIWorldPicture_Construct(ctx); }
DECOMP_FUNC(00321940) { decomp::exact::UIPicture_SetColorRGB(ctx); }
