// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusWeaponsMenu_OnBack_130D0 (000130D0): as FE_HANDLER(000130D0, BonusWeaponsMenu_OnBack(ctx.ecx, ctx.eax)) was
void BonusWeaponsMenu_OnBack_130D0(X86Context& c) {
    Push(c, c.esi);  // 000130D0 push esi
    c.esi = c.ecx;  // 000130D1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 000130D3 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) != 0) {  // 000130DB jz 0x00013101
        c.ecx = R32(c.esi + 0x38u);  // 000130DD mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 000130E0 mov eax, [ecx]
        Push(c, 0x82B618u);  // 000130E2 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x000130EA);  // 000130E7 call [eax+0x6C]
        W8(c.esi + 0xACu, uint8_t(0x0u));  // 000130EA mov byte ptr [esi+0xAC], 0x00
        CallAt(c, 0x0030DB60, 0x000130F6);  // 000130F1 call 0x0030DB60
        c.eax = c.esi;  // 000130F6 mov eax, esi
        CallAt(c, 0x0031CD50, 0x000130FD);  // 000130F8 call 0x0031CD50
        c.esi = Pop(c);  // 000130FD pop esi
        return Ret(c, 0x4);  // 000130FE ret 0x04
    }
    c.ecx = R32(c.esi + 0x8u);  // 00013101 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00013104 mov edx, [ecx]
    c.esi = Pop(c);  // 00013106 pop esi
    W32(c.esp + 0x4u, 0x8u);  // 00013107 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.edx + 0xCu));  // 0001310F jmp [edx+0x0C]
}

// BonusWeaponsMenu_OnA_13120 (00013120): as FE_HANDLER(00013120, BonusWeaponsMenu_OnA(ctx.ecx)) was
void BonusWeaponsMenu_OnA_13120(X86Context& c) {
    Push(c, c.esi);  // 00013120 push esi
    c.esi = c.ecx;  // 00013121 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 00013123 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00013126 mov eax, [ecx]
    Push(c, 0x82B854u);  // 00013128 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x00013130);  // 0001312D call [eax+0x6C]
    c.eax = c.esi;  // 00013130 mov eax, esi
    W8(c.esi + 0xACu, uint8_t(0x1u));  // 00013132 mov byte ptr [esi+0xAC], 0x01
    CallAt(c, 0x0031CD50, 0x0001313E);  // 00013139 call 0x0031CD50
    c.esi = Pop(c);  // 0001313E pop esi
    return Ret(c, 0x4);  // 0001313F ret 0x04
}

// BonusVehiclesMenu_OnBack_13170 (00013170): as FE_HANDLER(00013170, BonusVehiclesMenu_OnBack(ctx.ecx, ctx.eax)) was
void BonusVehiclesMenu_OnBack_13170(X86Context& c) {
    Push(c, c.esi);  // 00013170 push esi
    c.esi = c.ecx;  // 00013171 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 00013173 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) != 0) {  // 0001317B jz 0x000131AD
        c.ecx = R32(c.esi + 0x38u);  // 0001317D mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 00013180 mov eax, [ecx]
        Push(c, 0x82B618u);  // 00013182 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x0001318A);  // 00013187 call [eax+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0001318A mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0001318D mov edx, [ecx]
        Push(c, 0x0u);  // 0001318F push 0x00
        Push(c, 0x0u);  // 00013191 push 0x00
        CallAt(c, R32(c.edx + 0x70u), 0x00013196);  // 00013193 call [edx+0x70]
        W8(c.esi + 0x88u, uint8_t(0x0u));  // 00013196 mov byte ptr [esi+0x88], 0x00
        CallAt(c, 0x0030DB00, 0x000131A2);  // 0001319D call 0x0030DB00
        c.eax = c.esi;  // 000131A2 mov eax, esi
        CallAt(c, 0x0031BF70, 0x000131A9);  // 000131A4 call 0x0031BF70
        c.esi = Pop(c);  // 000131A9 pop esi
        return Ret(c, 0x4);  // 000131AA ret 0x04
    }
    c.ecx = R32(c.esi + 0x8u);  // 000131AD mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 000131B0 mov eax, [ecx]
    c.esi = Pop(c);  // 000131B2 pop esi
    W32(c.esp + 0x4u, 0x8u);  // 000131B3 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.eax + 0xCu));  // 000131BB jmp [eax+0x0C]
}

// BonusVehiclesMenu_OnA_131C0 (000131C0): as FE_HANDLER(000131C0, BonusVehiclesMenu_OnA(ctx.ecx)) was
void BonusVehiclesMenu_OnA_131C0(X86Context& c) {
    Push(c, c.esi);  // 000131C0 push esi
    c.esi = c.ecx;  // 000131C1 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 000131C3 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 000131C6 mov eax, [ecx]
    Push(c, 0x82B854u);  // 000131C8 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x000131D0);  // 000131CD call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 000131D0 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 000131D3 mov edx, [ecx]
    Push(c, 0x0u);  // 000131D5 push 0x00
    Push(c, 0x43480000u);  // 000131D7 push 0x43480000
    CallAt(c, R32(c.edx + 0x70u), 0x000131DF);  // 000131DC call [edx+0x70]
    c.eax = c.esi;  // 000131DF mov eax, esi
    W8(c.esi + 0x88u, uint8_t(0x1u));  // 000131E1 mov byte ptr [esi+0x88], 0x01
    CallAt(c, 0x0031BF70, 0x000131ED);  // 000131E8 call 0x0031BF70
    c.esi = Pop(c);  // 000131ED pop esi
    return Ret(c, 0x4);  // 000131EE ret 0x04
}

// BonusConceptsMenu_OnBack_13200 (00013200): as FE_HANDLER(00013200, BonusConceptsMenu_OnBack(ctx.ecx, ctx.eax)) was
void BonusConceptsMenu_OnBack_13200(X86Context& c) {
    Push(c, c.esi);  // 00013200 push esi
    c.esi = c.ecx;  // 00013201 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 00013203 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) {  // 0001320B jz 0x0001323D
        c.ecx = R32(c.esi + 0x38u);  // 0001320D mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 00013210 mov eax, [ecx]
        Push(c, 0x82B618u);  // 00013212 push 0x82B618
        CallAt(c, R32(c.eax + 0x6Cu), 0x0001321A);  // 00013217 call [eax+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0001321A mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0001321D mov edx, [ecx]
        Push(c, 0x0u);  // 0001321F push 0x00
        Push(c, 0x0u);  // 00013221 push 0x00
        CallAt(c, R32(c.edx + 0x70u), 0x00013226);  // 00013223 call [edx+0x70]
        W8(c.esi + 0xC0u, uint8_t(0x0u));  // 00013226 mov byte ptr [esi+0xC0], 0x00
        CallAt(c, 0x0030DAA0, 0x00013232);  // 0001322D call 0x0030DAA0
        c.eax = c.esi;  // 00013232 mov eax, esi
        CallAt(c, 0x0031B730, 0x00013239);  // 00013234 call 0x0031B730
        c.esi = Pop(c);  // 00013239 pop esi
        return Ret(c, 0x4);  // 0001323A ret 0x04
    }
    c.ecx = R32(c.esi + 0x8u);  // 0001323D mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00013240 mov eax, [ecx]
    c.esi = Pop(c);  // 00013242 pop esi
    W32(c.esp + 0x4u, 0x8u);  // 00013243 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.eax + 0xCu));  // 0001324B jmp [eax+0x0C]
}

// BonusConceptsMenu_OnA_13250 (00013250): as FE_HANDLER(00013250, BonusConceptsMenu_OnA(ctx.ecx)) was
void BonusConceptsMenu_OnA_13250(X86Context& c) {
    Push(c, c.esi);  // 00013250 push esi
    c.esi = c.ecx;  // 00013251 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 00013253 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00013256 mov eax, [ecx]
    Push(c, 0x82B854u);  // 00013258 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x00013260);  // 0001325D call [eax+0x6C]
    c.ecx = R32(c.esi + 0x38u);  // 00013260 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00013263 mov edx, [ecx]
    Push(c, 0x0u);  // 00013265 push 0x00
    Push(c, 0x43480000u);  // 00013267 push 0x43480000
    CallAt(c, R32(c.edx + 0x70u), 0x0001326F);  // 0001326C call [edx+0x70]
    c.eax = c.esi;  // 0001326F mov eax, esi
    W8(c.esi + 0xC0u, uint8_t(0x1u));  // 00013271 mov byte ptr [esi+0xC0], 0x01
    CallAt(c, 0x0031B730, 0x0001327D);  // 00013278 call 0x0031B730
    c.esi = Pop(c);  // 0001327D pop esi
    return Ret(c, 0x4);  // 0001327E ret 0x04
}

// BonusCharactersMenu_OnLeave_312CF0 (00312CF0): as FE_HANDLER(00312CF0, BonusCharactersMenu_OnLeave(ctx.ecx)) was
void BonusCharactersMenu_OnLeave_312CF0(X86Context& c) {
    Push(c, c.esi);  // 00312CF0 push esi
    c.esi = c.ecx;  // 00312CF1 mov esi, ecx
    CallAt(c, 0x00064660, 0x00312CF8);  // 00312CF3 call 0x00064660
    c.eax = R32(c.esi + 0x7Cu);  // 00312CF8 mov eax, [esi+0x7C]
    if (c.eax != 0) {  // 00312CFD jz 0x00312D08
        Push(c, c.eax);  // 00312CFF push eax
        CallAt(c, 0x00063630, 0x00312D05);  // 00312D00 call 0x00063630
        c.esp = c.esp + 0x4u;  // 00312D05 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x74u);  // 00312D08 mov eax, [esi+0x74]
    if (c.eax == 0xFFFFFFFFu) goto loc_00312D29;  // 00312D0E jz 0x00312D29
    Push(c, c.eax);  // 00312D10 push eax
    CallAt(c, 0x000CAC90, 0x00312D16);  // 00312D11 call 0x000CAC90
    c.eax = R32(c.esi + 0x78u);  // 00312D16 mov eax, [esi+0x78]
    c.esp = c.esp + 0x4u;  // 00312D19 add esp, 0x04
    if (c.eax == 0) goto loc_00312D29;  // 00312D1E jz 0x00312D29
    Push(c, c.eax);  // 00312D20 push eax
    CallAt(c, 0x000939B0, 0x00312D26);  // 00312D21 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00312D26 add esp, 0x04
loc_00312D29:
    c.eax = R32(c.esi);  // 00312D29 mov eax, [esi]
    Push(c, 0x1u);  // 00312D2B push 0x01
    Push(c, 0x0u);  // 00312D2D push 0x00
    c.ecx = c.esi;  // 00312D2F mov ecx, esi
    W32(c.esi + 0x78u, 0x0u);  // 00312D31 mov dword ptr [esi+0x78], 0x00
    CallAt(c, R32(c.eax + 0x88u), 0x00312D3E);  // 00312D38 call [eax+0x88]
    c.esi = Pop(c);  // 00312D3E pop esi
    return Ret(c, 0x4);  // 00312D3F ret 0x04
}

// BonusMaterialsMenu_OnLeave_312D50 (00312D50): as FE_HANDLER(00312D50, BonusMaterialsMenu_OnLeave(ctx.ecx)) was
void BonusMaterialsMenu_OnLeave_312D50(X86Context& c) {
    Push(c, c.esi);  // 00312D50 push esi
    c.esi = c.ecx;  // 00312D51 mov esi, ecx
    CallAt(c, 0x0030DCC0, 0x00312D58);  // 00312D53 call 0x0030DCC0
    c.esi = Pop(c);  // 00312D58 pop esi
    return Ret(c, 0x4);  // 00312D59 ret 0x04
}

// BonusConceptsMenu_OnRight_31B930 (0031B930): as FE_HANDLER(0031B930, BonusConceptsMenu_OnRight(ctx.ecx, ctx.eax)) was
void BonusConceptsMenu_OnRight_31B930(X86Context& c) {
    Push(c, c.esi);  // 0031B930 push esi
    c.esi = c.ecx;  // 0031B931 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B933 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) == 0) {  // 0031B93B jnz 0x0031B955
        Push(c, c.esi);  // 0031B93D push esi
        c.eax = 0x1u;  // 0031B93E mov eax, 0x01
        CallAt(c, 0x003129E0, 0x0031B948);  // 0031B943 call 0x003129E0
        Push(c, c.esi);  // 0031B948 push esi
        CallAt(c, 0x00312B40, 0x0031B94E);  // 0031B949 call 0x00312B40
        c.eax = c.esi;  // 0031B94E mov eax, esi
        CallAt(c, 0x0031B730, 0x0031B955);  // 0031B950 call 0x0031B730
    }
    c.esi = Pop(c);  // 0031B955 pop esi
    return Ret(c, 0x4);  // 0031B956 ret 0x04
}

// BonusConceptsMenu_OnLeft_31B960 (0031B960): as FE_HANDLER(0031B960, BonusConceptsMenu_OnLeft(ctx.ecx, ctx.eax)) was
void BonusConceptsMenu_OnLeft_31B960(X86Context& c) {
    Push(c, c.esi);  // 0031B960 push esi
    c.esi = c.ecx;  // 0031B961 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B963 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) goto loc_0031B99D;  // 0031B96B jnz 0x0031B99D
    c.ecx = 0u;  // 0031B96D xor ecx, ecx
    c.eax = c.esi + 0x8Cu;  // 0031B96F lea eax, [esi+0x8C]
loc_0031B975:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B975 movsx edx, word ptr [esi+0x22]
    if (c.ecx != c.edx) goto loc_0031B987;  // 0031B97B jnz 0x0031B987
    c.edx = R32(c.eax);  // 0031B97D mov edx, [eax]
    if (int32_t(c.edx) <= int32_t(0x1u)) goto loc_0031B987;  // 0031B982 jle 0x0031B987
    c.edx = c.edx - 1u;  // 0031B984 dec edx
    W32(c.eax, c.edx);  // 0031B985 mov [eax], edx
loc_0031B987:
    c.ecx = c.ecx + 1u;  // 0031B987 inc ecx
    c.eax = c.eax + 0x4u;  // 0031B988 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0xDu)) goto loc_0031B975;  // 0031B98E jl 0x0031B975
    Push(c, c.esi);  // 0031B990 push esi
    CallAt(c, 0x00312B40, 0x0031B996);  // 0031B991 call 0x00312B40
    c.eax = c.esi;  // 0031B996 mov eax, esi
    CallAt(c, 0x0031B730, 0x0031B99D);  // 0031B998 call 0x0031B730
loc_0031B99D:
    c.esi = Pop(c);  // 0031B99D pop esi
    return Ret(c, 0x4);  // 0031B99E ret 0x04
}

// BonusConceptsMenu_Move_31B9B0 (0031B9B0): as FE_HANDLER(0031B9B0, BonusConceptsMenu_Move(ctx.ecx, 0xB4, ctx.eax)) was
void BonusConceptsMenu_Move_31B9B0(X86Context& c) {
    Push(c, c.esi);  // 0031B9B0 push esi
    c.esi = c.ecx;  // 0031B9B1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B9B3 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) goto loc_0031BA16;  // 0031B9BB jnz 0x0031BA16
    c.eax = R32(c.esi);  // 0031B9BD mov eax, [esi]
    Push(c, c.edi);  // 0031B9BF push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B9C0 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031B9CA);  // 0031B9C4 call [eax+0xB4]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B9CA movsx eax, word ptr [esi+0x22]
    if (c.eax == c.edi) goto loc_0031BA15;  // 0031B9D0 jz 0x0031BA15
    c.ecx = R32(c.esi + c.eax * 4 + 0x8Cu);  // 0031B9D2 mov ecx, [esi+eax*4+0x8C]
    if (c.ecx == 0) {  // 0031B9DB jnz 0x0031B9E8
        W32(c.esi + c.eax * 4 + 0x8Cu, 0x1u);  // 0031B9DD mov dword ptr [esi+eax*4+0x8C], 0x01
    }
    c.eax = 0x8DCED8u;  // 0031B9E8 mov eax, 0x8DCED8
    c.edx = c.esi + 0x8Cu;  // 0031B9ED lea edx, [esi+0x8C]
loc_0031B9F3:
    c.ecx = R32(c.edx);  // 0031B9F3 mov ecx, [edx]
    if (int32_t(R32(c.eax)) < int32_t(c.ecx)) {  // 0031B9F7 jnl 0x0031B9FB
        W32(c.eax, c.ecx);  // 0031B9F9 mov [eax], ecx
    }
    c.eax = c.eax + 0x4u;  // 0031B9FB add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0031B9FE add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8DCF0Cu)) goto loc_0031B9F3;  // 0031BA06 jl 0x0031B9F3
    Push(c, c.esi);  // 0031BA08 push esi
    CallAt(c, 0x00312B40, 0x0031BA0E);  // 0031BA09 call 0x00312B40
    c.eax = c.esi;  // 0031BA0E mov eax, esi
    CallAt(c, 0x0031B730, 0x0031BA15);  // 0031BA10 call 0x0031B730
loc_0031BA15:
    c.edi = Pop(c);  // 0031BA15 pop edi
loc_0031BA16:
    c.esi = Pop(c);  // 0031BA16 pop esi
    return Ret(c, 0x4);  // 0031BA17 ret 0x04
}

// BonusConceptsMenu_Move_31BA20 (0031BA20): as FE_HANDLER(0031BA20, BonusConceptsMenu_Move(ctx.ecx, 0xB0, ctx.eax)) was
void BonusConceptsMenu_Move_31BA20(X86Context& c) {
    Push(c, c.esi);  // 0031BA20 push esi
    c.esi = c.ecx;  // 0031BA21 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031BA23 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) goto loc_0031BA86;  // 0031BA2B jnz 0x0031BA86
    c.eax = R32(c.esi);  // 0031BA2D mov eax, [esi]
    Push(c, c.edi);  // 0031BA2F push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BA30 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031BA3A);  // 0031BA34 call [eax+0xB0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BA3A movsx eax, word ptr [esi+0x22]
    if (c.eax == c.edi) goto loc_0031BA85;  // 0031BA40 jz 0x0031BA85
    c.ecx = R32(c.esi + c.eax * 4 + 0x8Cu);  // 0031BA42 mov ecx, [esi+eax*4+0x8C]
    if (c.ecx == 0) {  // 0031BA4B jnz 0x0031BA58
        W32(c.esi + c.eax * 4 + 0x8Cu, 0x1u);  // 0031BA4D mov dword ptr [esi+eax*4+0x8C], 0x01
    }
    c.eax = 0x8DCED8u;  // 0031BA58 mov eax, 0x8DCED8
    c.edx = c.esi + 0x8Cu;  // 0031BA5D lea edx, [esi+0x8C]
loc_0031BA63:
    c.ecx = R32(c.edx);  // 0031BA63 mov ecx, [edx]
    if (int32_t(R32(c.eax)) < int32_t(c.ecx)) {  // 0031BA67 jnl 0x0031BA6B
        W32(c.eax, c.ecx);  // 0031BA69 mov [eax], ecx
    }
    c.eax = c.eax + 0x4u;  // 0031BA6B add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0031BA6E add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8DCF0Cu)) goto loc_0031BA63;  // 0031BA76 jl 0x0031BA63
    Push(c, c.esi);  // 0031BA78 push esi
    CallAt(c, 0x00312B40, 0x0031BA7E);  // 0031BA79 call 0x00312B40
    c.eax = c.esi;  // 0031BA7E mov eax, esi
    CallAt(c, 0x0031B730, 0x0031BA85);  // 0031BA80 call 0x0031B730
loc_0031BA85:
    c.edi = Pop(c);  // 0031BA85 pop edi
loc_0031BA86:
    c.esi = Pop(c);  // 0031BA86 pop esi
    return Ret(c, 0x4);  // 0031BA87 ret 0x04
}

// BonusConceptsMenu_OnLeave_31BBC0 (0031BBC0): as FE_HANDLER(0031BBC0, BonusConceptsMenu_OnLeave(ctx.ecx)) was
void BonusConceptsMenu_OnLeave_31BBC0(X86Context& c) {
    Push(c, c.esi);  // 0031BBC0 push esi
    c.esi = c.ecx;  // 0031BBC1 mov esi, ecx
    CallAt(c, 0x0030DAA0, 0x0031BBC8);  // 0031BBC3 call 0x0030DAA0
    c.eax = R32(c.esi);  // 0031BBC8 mov eax, [esi]
    Push(c, 0x1u);  // 0031BBCA push 0x01
    Push(c, 0x0u);  // 0031BBCC push 0x00
    c.ecx = c.esi;  // 0031BBCE mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031BBD6);  // 0031BBD0 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031BBD6 mov al, byte ptr [esi+0xC0]
    if ((c.eax & 0xFF) != 0) {  // 0031BBDE jz 0x0031BC0C
        c.ecx = R32(c.esi + 0x38u);  // 0031BBE0 mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0031BBE3 mov edx, [ecx]
        Push(c, 0x82B618u);  // 0031BBE5 push 0x82B618
        CallAt(c, R32(c.edx + 0x6Cu), 0x0031BBED);  // 0031BBEA call [edx+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0031BBED mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 0031BBF0 mov eax, [ecx]
        Push(c, 0x0u);  // 0031BBF2 push 0x00
        Push(c, 0x0u);  // 0031BBF4 push 0x00
        CallAt(c, R32(c.eax + 0x70u), 0x0031BBF9);  // 0031BBF6 call [eax+0x70]
        W8(c.esi + 0xC0u, uint8_t(0x0u));  // 0031BBF9 mov byte ptr [esi+0xC0], 0x00
        CallAt(c, 0x0030DAA0, 0x0031BC05);  // 0031BC00 call 0x0030DAA0
        c.eax = c.esi;  // 0031BC05 mov eax, esi
        CallAt(c, 0x0031B730, 0x0031BC0C);  // 0031BC07 call 0x0031B730
    }
    c.esi = Pop(c);  // 0031BC0C pop esi
    return Ret(c, 0x4);  // 0031BC0D ret 0x04
}

// BonusVehiclesMenu_OnRight_31C260 (0031C260): as FE_HANDLER(0031C260, BonusVehiclesMenu_OnRight(ctx.ecx, ctx.eax)) was
void BonusVehiclesMenu_OnRight_31C260(X86Context& c) {
    Push(c, c.esi);  // 0031C260 push esi
    c.esi = c.ecx;  // 0031C261 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C263 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) == 0) {  // 0031C26B jnz 0x0031C288
        Push(c, c.edi);  // 0031C26D push edi
        c.edi = 0x1u;  // 0031C26E mov edi, 0x01
        c.eax = c.esi;  // 0031C273 mov eax, esi
        CallAt(c, 0x0031BC50, 0x0031C27A);  // 0031C275 call 0x0031BC50
        Push(c, c.esi);  // 0031C27A push esi
        CallAt(c, 0x0031C0E0, 0x0031C280);  // 0031C27B call 0x0031C0E0
        c.eax = c.esi;  // 0031C280 mov eax, esi
        CallAt(c, 0x0031BF70, 0x0031C287);  // 0031C282 call 0x0031BF70
        c.edi = Pop(c);  // 0031C287 pop edi
    }
    c.esi = Pop(c);  // 0031C288 pop esi
    return Ret(c, 0x4);  // 0031C289 ret 0x04
}

// BonusVehiclesMenu_OnLeft_31C290 (0031C290): as FE_HANDLER(0031C290, BonusVehiclesMenu_OnLeft(ctx.ecx, ctx.eax)) was
void BonusVehiclesMenu_OnLeft_31C290(X86Context& c) {
    Push(c, c.esi);  // 0031C290 push esi
    c.esi = c.ecx;  // 0031C291 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C293 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) == 0) {  // 0031C29B jnz 0x0031C2B8
        Push(c, c.edi);  // 0031C29D push edi
        c.edi = 0x2u;  // 0031C29E mov edi, 0x02
        c.eax = c.esi;  // 0031C2A3 mov eax, esi
        CallAt(c, 0x0031BC50, 0x0031C2AA);  // 0031C2A5 call 0x0031BC50
        Push(c, c.esi);  // 0031C2AA push esi
        CallAt(c, 0x0031C0E0, 0x0031C2B0);  // 0031C2AB call 0x0031C0E0
        c.eax = c.esi;  // 0031C2B0 mov eax, esi
        CallAt(c, 0x0031BF70, 0x0031C2B7);  // 0031C2B2 call 0x0031BF70
        c.edi = Pop(c);  // 0031C2B7 pop edi
    }
    c.esi = Pop(c);  // 0031C2B8 pop esi
    return Ret(c, 0x4);  // 0031C2B9 ret 0x04
}

// BonusVehiclesMenu_Move_31C2C0 (0031C2C0): as FE_HANDLER(0031C2C0, BonusVehiclesMenu_Move(ctx.ecx, 0xB4, ctx.eax)) was
void BonusVehiclesMenu_Move_31C2C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031C2C0 push esi
    c.esi = c.ecx;  // 0031C2C1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C2C3 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) != 0) goto loc_0031C36E;  // 0031C2CB jnz 0x0031C36E
    c.eax = R32(c.esi);  // 0031C2D1 mov eax, [esi]
    Push(c, c.edi);  // 0031C2D3 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031C2D4 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031C2DE);  // 0031C2D8 call [eax+0xB4]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031C2DE movsx eax, word ptr [esi+0x22]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0031C2E4 pop edi
    if (ua == ub) goto loc_0031C36E;  // 0031C2E5 jz 0x0031C36E
    c.ecx = R32(c.esi + c.eax * 4 + 0x70u);  // 0031C2EB mov ecx, [esi+eax*4+0x70]
    if (c.ecx == 0) {  // 0031C2F1 jnz 0x0031C2FB
        W32(c.esi + c.eax * 4 + 0x70u, 0x1u);  // 0031C2F3 mov dword ptr [esi+eax*4+0x70], 0x01
    }
    c.eax = R32(c.esi + 0x70u);  // 0031C2FB mov eax, [esi+0x70]
    if (int32_t(R32(0x8DCEB8u)) < int32_t(c.eax)) {  // 0031C304 jnl 0x0031C30B
        W32(0x8DCEB8u, c.eax);  // 0031C306 mov [0x008DCEB8], eax
    }
    c.eax = R32(c.esi + 0x74u);  // 0031C30B mov eax, [esi+0x74]
    if (int32_t(R32(0x8DCEBCu)) < int32_t(c.eax)) {  // 0031C314 jnl 0x0031C31B
        W32(0x8DCEBCu, c.eax);  // 0031C316 mov [0x008DCEBC], eax
    }
    c.eax = R32(c.esi + 0x80u);  // 0031C31B mov eax, [esi+0x80]
    if (int32_t(R32(0x8DCEC0u)) < int32_t(c.eax)) {  // 0031C327 jnl 0x0031C32E
        W32(0x8DCEC0u, c.eax);  // 0031C329 mov [0x008DCEC0], eax
    }
    c.eax = R32(c.esi + 0x7Cu);  // 0031C32E mov eax, [esi+0x7C]
    if (int32_t(R32(0x8DCEC4u)) < int32_t(c.eax)) {  // 0031C337 jnl 0x0031C33E
        W32(0x8DCEC4u, c.eax);  // 0031C339 mov [0x008DCEC4], eax
    }
    c.eax = R32(c.esi + 0x78u);  // 0031C33E mov eax, [esi+0x78]
    if (int32_t(R32(0x8DCEC8u)) < int32_t(c.eax)) {  // 0031C347 jnl 0x0031C34E
        W32(0x8DCEC8u, c.eax);  // 0031C349 mov [0x008DCEC8], eax
    }
    c.eax = R32(c.esi + 0x84u);  // 0031C34E mov eax, [esi+0x84]
    if (int32_t(R32(0x8DCECCu)) < int32_t(c.eax)) {  // 0031C35A jnl 0x0031C361
        W32(0x8DCECCu, c.eax);  // 0031C35C mov [0x008DCECC], eax
    }
    Push(c, c.esi);  // 0031C361 push esi
    CallAt(c, 0x0031C0E0, 0x0031C367);  // 0031C362 call 0x0031C0E0
    c.eax = c.esi;  // 0031C367 mov eax, esi
    CallAt(c, 0x0031BF70, 0x0031C36E);  // 0031C369 call 0x0031BF70
loc_0031C36E:
    c.esi = Pop(c);  // 0031C36E pop esi
    return Ret(c, 0x4);  // 0031C36F ret 0x04
}

// BonusVehiclesMenu_Move_31C380 (0031C380): as FE_HANDLER(0031C380, BonusVehiclesMenu_Move(ctx.ecx, 0xB0, ctx.eax)) was
void BonusVehiclesMenu_Move_31C380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031C380 push esi
    c.esi = c.ecx;  // 0031C381 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C383 mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) != 0) goto loc_0031C42E;  // 0031C38B jnz 0x0031C42E
    c.eax = R32(c.esi);  // 0031C391 mov eax, [esi]
    Push(c, c.edi);  // 0031C393 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031C394 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031C39E);  // 0031C398 call [eax+0xB0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031C39E movsx eax, word ptr [esi+0x22]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0031C3A4 pop edi
    if (ua == ub) goto loc_0031C42E;  // 0031C3A5 jz 0x0031C42E
    c.ecx = R32(c.esi + c.eax * 4 + 0x70u);  // 0031C3AB mov ecx, [esi+eax*4+0x70]
    if (c.ecx == 0) {  // 0031C3B1 jnz 0x0031C3BB
        W32(c.esi + c.eax * 4 + 0x70u, 0x1u);  // 0031C3B3 mov dword ptr [esi+eax*4+0x70], 0x01
    }
    c.eax = R32(c.esi + 0x70u);  // 0031C3BB mov eax, [esi+0x70]
    if (int32_t(R32(0x8DCEB8u)) < int32_t(c.eax)) {  // 0031C3C4 jnl 0x0031C3CB
        W32(0x8DCEB8u, c.eax);  // 0031C3C6 mov [0x008DCEB8], eax
    }
    c.eax = R32(c.esi + 0x74u);  // 0031C3CB mov eax, [esi+0x74]
    if (int32_t(R32(0x8DCEBCu)) < int32_t(c.eax)) {  // 0031C3D4 jnl 0x0031C3DB
        W32(0x8DCEBCu, c.eax);  // 0031C3D6 mov [0x008DCEBC], eax
    }
    c.eax = R32(c.esi + 0x80u);  // 0031C3DB mov eax, [esi+0x80]
    if (int32_t(R32(0x8DCEC0u)) < int32_t(c.eax)) {  // 0031C3E7 jnl 0x0031C3EE
        W32(0x8DCEC0u, c.eax);  // 0031C3E9 mov [0x008DCEC0], eax
    }
    c.eax = R32(c.esi + 0x7Cu);  // 0031C3EE mov eax, [esi+0x7C]
    if (int32_t(R32(0x8DCEC4u)) < int32_t(c.eax)) {  // 0031C3F7 jnl 0x0031C3FE
        W32(0x8DCEC4u, c.eax);  // 0031C3F9 mov [0x008DCEC4], eax
    }
    c.eax = R32(c.esi + 0x78u);  // 0031C3FE mov eax, [esi+0x78]
    if (int32_t(R32(0x8DCEC8u)) < int32_t(c.eax)) {  // 0031C407 jnl 0x0031C40E
        W32(0x8DCEC8u, c.eax);  // 0031C409 mov [0x008DCEC8], eax
    }
    c.eax = R32(c.esi + 0x84u);  // 0031C40E mov eax, [esi+0x84]
    if (int32_t(R32(0x8DCECCu)) < int32_t(c.eax)) {  // 0031C41A jnl 0x0031C421
        W32(0x8DCECCu, c.eax);  // 0031C41C mov [0x008DCECC], eax
    }
    Push(c, c.esi);  // 0031C421 push esi
    CallAt(c, 0x0031C0E0, 0x0031C427);  // 0031C422 call 0x0031C0E0
    c.eax = c.esi;  // 0031C427 mov eax, esi
    CallAt(c, 0x0031BF70, 0x0031C42E);  // 0031C429 call 0x0031BF70
loc_0031C42E:
    c.esi = Pop(c);  // 0031C42E pop esi
    return Ret(c, 0x4);  // 0031C42F ret 0x04
}

// BonusVehiclesMenu_OnLeave_31C7B0 (0031C7B0): as FE_HANDLER(0031C7B0, BonusVehiclesMenu_OnLeave(ctx.ecx)) was
void BonusVehiclesMenu_OnLeave_31C7B0(X86Context& c) {
    Push(c, c.esi);  // 0031C7B0 push esi
    c.esi = c.ecx;  // 0031C7B1 mov esi, ecx
    c.ecx = R32(0x95F478u);  // 0031C7B3 mov ecx, [0x0095F478]
    c.eax = R32(c.ecx);  // 0031C7B9 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0031C7BB push 0x3F800000
    CallAt(c, R32(c.eax + 0x88u), 0x0031C7C6);  // 0031C7C0 call [eax+0x88]
    c.ecx = R32(0x95F8F8u);  // 0031C7C6 mov ecx, [0x0095F8F8]
    c.ecx = R32(c.ecx + 0x1Cu);  // 0031C7CC mov ecx, [ecx+0x1C]
    c.edx = R32(c.ecx);  // 0031C7CF mov edx, [ecx]
    Push(c, 0x82CAA4u);  // 0031C7D1 push 0x82CAA4
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031C7D9);  // 0031C7D6 call [edx+0x6C]
    CallAt(c, 0x0030DB00, 0x0031C7DE);  // 0031C7D9 call 0x0030DB00
    c.eax = R32(c.esi);  // 0031C7DE mov eax, [esi]
    Push(c, 0x1u);  // 0031C7E0 push 0x01
    Push(c, 0x0u);  // 0031C7E2 push 0x00
    c.ecx = c.esi;  // 0031C7E4 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031C7EC);  // 0031C7E6 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C7EC mov al, byte ptr [esi+0x88]
    if ((c.eax & 0xFF) != 0) {  // 0031C7F4 jz 0x0031C822
        c.ecx = R32(c.esi + 0x38u);  // 0031C7F6 mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0031C7F9 mov edx, [ecx]
        Push(c, 0x82B618u);  // 0031C7FB push 0x82B618
        CallAt(c, R32(c.edx + 0x6Cu), 0x0031C803);  // 0031C800 call [edx+0x6C]
        c.ecx = R32(c.esi + 0x38u);  // 0031C803 mov ecx, [esi+0x38]
        c.eax = R32(c.ecx);  // 0031C806 mov eax, [ecx]
        Push(c, 0x0u);  // 0031C808 push 0x00
        Push(c, 0x0u);  // 0031C80A push 0x00
        CallAt(c, R32(c.eax + 0x70u), 0x0031C80F);  // 0031C80C call [eax+0x70]
        W8(c.esi + 0x88u, uint8_t(0x0u));  // 0031C80F mov byte ptr [esi+0x88], 0x00
        CallAt(c, 0x0030DB00, 0x0031C81B);  // 0031C816 call 0x0030DB00
        c.eax = c.esi;  // 0031C81B mov eax, esi
        CallAt(c, 0x0031BF70, 0x0031C822);  // 0031C81D call 0x0031BF70
    }
    c.esi = Pop(c);  // 0031C822 pop esi
    return Ret(c, 0x4);  // 0031C823 ret 0x04
}

// BonusWeaponsMenu_OnRight_31D030 (0031D030): as FE_HANDLER(0031D030, BonusWeaponsMenu_OnRight(ctx.ecx, ctx.eax)) was
void BonusWeaponsMenu_OnRight_31D030(X86Context& c) {
    Push(c, c.esi);  // 0031D030 push esi
    c.esi = c.ecx;  // 0031D031 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031D033 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0031D03B jnz 0x0031D059
        Push(c, c.edi);  // 0031D03D push edi
        c.edi = 0x1u;  // 0031D03E mov edi, 0x01
        c.eax = c.esi;  // 0031D043 mov eax, esi
        CallAt(c, 0x0031C870, 0x0031D04A);  // 0031D045 call 0x0031C870
        c.edi = c.esi;  // 0031D04A mov edi, esi
        CallAt(c, 0x0031CEB0, 0x0031D051);  // 0031D04C call 0x0031CEB0
        c.eax = c.esi;  // 0031D051 mov eax, esi
        CallAt(c, 0x0031CD50, 0x0031D058);  // 0031D053 call 0x0031CD50
        c.edi = Pop(c);  // 0031D058 pop edi
    }
    c.esi = Pop(c);  // 0031D059 pop esi
    return Ret(c, 0x4);  // 0031D05A ret 0x04
}

// BonusWeaponsMenu_OnLeft_31D060 (0031D060): as FE_HANDLER(0031D060, BonusWeaponsMenu_OnLeft(ctx.ecx, ctx.eax)) was
void BonusWeaponsMenu_OnLeft_31D060(X86Context& c) {
    Push(c, c.esi);  // 0031D060 push esi
    c.esi = c.ecx;  // 0031D061 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031D063 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0031D06B jnz 0x0031D089
        Push(c, c.edi);  // 0031D06D push edi
        c.edi = 0x2u;  // 0031D06E mov edi, 0x02
        c.eax = c.esi;  // 0031D073 mov eax, esi
        CallAt(c, 0x0031C870, 0x0031D07A);  // 0031D075 call 0x0031C870
        c.edi = c.esi;  // 0031D07A mov edi, esi
        CallAt(c, 0x0031CEB0, 0x0031D081);  // 0031D07C call 0x0031CEB0
        c.eax = c.esi;  // 0031D081 mov eax, esi
        CallAt(c, 0x0031CD50, 0x0031D088);  // 0031D083 call 0x0031CD50
        c.edi = Pop(c);  // 0031D088 pop edi
    }
    c.esi = Pop(c);  // 0031D089 pop esi
    return Ret(c, 0x4);  // 0031D08A ret 0x04
}

// BonusWeaponsMenu_OnDown_31D090 (0031D090): as FE_HANDLER(0031D090, BonusWeaponsMenu_OnDown(ctx.ecx, ctx.eax)) was
void BonusWeaponsMenu_OnDown_31D090(X86Context& c) {
    Push(c, c.esi);  // 0031D090 push esi
    c.esi = c.ecx;  // 0031D091 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031D093 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0031D09B jnz 0x0031D0CA
        c.eax = R32(c.esi);  // 0031D09D mov eax, [esi]
        Push(c, c.edi);  // 0031D09F push edi
        c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D0A0 movsx edi, word ptr [esi+0x22]
        CallAt(c, R32(c.eax + 0xB4u), 0x0031D0AA);  // 0031D0A4 call [eax+0xB4]
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D0AA movsx ecx, word ptr [esi+0x22]
        if (c.ecx != c.edi) {  // 0031D0B0 jz 0x0031D0C9
            c.edi = 0u;  // 0031D0B2 xor edi, edi
            c.eax = c.esi;  // 0031D0B4 mov eax, esi
            CallAt(c, 0x0031C870, 0x0031D0BB);  // 0031D0B6 call 0x0031C870
            c.edi = c.esi;  // 0031D0BB mov edi, esi
            CallAt(c, 0x0031CEB0, 0x0031D0C2);  // 0031D0BD call 0x0031CEB0
            c.eax = c.esi;  // 0031D0C2 mov eax, esi
            CallAt(c, 0x0031CD50, 0x0031D0C9);  // 0031D0C4 call 0x0031CD50
        }
        c.edi = Pop(c);  // 0031D0C9 pop edi
    }
    c.esi = Pop(c);  // 0031D0CA pop esi
    return Ret(c, 0x4);  // 0031D0CB ret 0x04
}

// BonusWeaponsMenu_OnUp_31D0D0 (0031D0D0): as FE_HANDLER(0031D0D0, BonusWeaponsMenu_OnUp(ctx.ecx, ctx.eax)) was
void BonusWeaponsMenu_OnUp_31D0D0(X86Context& c) {
    Push(c, c.esi);  // 0031D0D0 push esi
    c.esi = c.ecx;  // 0031D0D1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031D0D3 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) == 0) {  // 0031D0DB jnz 0x0031D10A
        c.eax = R32(c.esi);  // 0031D0DD mov eax, [esi]
        Push(c, c.edi);  // 0031D0DF push edi
        c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D0E0 movsx edi, word ptr [esi+0x22]
        CallAt(c, R32(c.eax + 0xB0u), 0x0031D0EA);  // 0031D0E4 call [eax+0xB0]
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D0EA movsx ecx, word ptr [esi+0x22]
        if (c.ecx != c.edi) {  // 0031D0F0 jz 0x0031D109
            c.edi = 0u;  // 0031D0F2 xor edi, edi
            c.eax = c.esi;  // 0031D0F4 mov eax, esi
            CallAt(c, 0x0031C870, 0x0031D0FB);  // 0031D0F6 call 0x0031C870
            c.edi = c.esi;  // 0031D0FB mov edi, esi
            CallAt(c, 0x0031CEB0, 0x0031D102);  // 0031D0FD call 0x0031CEB0
            c.eax = c.esi;  // 0031D102 mov eax, esi
            CallAt(c, 0x0031CD50, 0x0031D109);  // 0031D104 call 0x0031CD50
        }
        c.edi = Pop(c);  // 0031D109 pop edi
    }
    c.esi = Pop(c);  // 0031D10A pop esi
    return Ret(c, 0x4);  // 0031D10B ret 0x04
}

// BonusWeaponsMenu_OnLeave_31D520 (0031D520): as FE_HANDLER(0031D520, BonusWeaponsMenu_OnLeave(ctx.ecx)) was
void BonusWeaponsMenu_OnLeave_31D520(X86Context& c) {
    Push(c, c.esi);  // 0031D520 push esi
    c.esi = c.ecx;  // 0031D521 mov esi, ecx
    CallAt(c, 0x0030DB60, 0x0031D528);  // 0031D523 call 0x0030DB60
    c.eax = R32(c.esi);  // 0031D528 mov eax, [esi]
    Push(c, 0x1u);  // 0031D52A push 0x01
    Push(c, 0x0u);  // 0031D52C push 0x00
    c.ecx = c.esi;  // 0031D52E mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031D536);  // 0031D530 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031D536 mov al, byte ptr [esi+0xAC]
    if ((c.eax & 0xFF) != 0) {  // 0031D53E jz 0x0031D560
        c.ecx = R32(c.esi + 0x38u);  // 0031D540 mov ecx, [esi+0x38]
        c.edx = R32(c.ecx);  // 0031D543 mov edx, [ecx]
        Push(c, 0x82B618u);  // 0031D545 push 0x82B618
        CallAt(c, R32(c.edx + 0x6Cu), 0x0031D54D);  // 0031D54A call [edx+0x6C]
        W8(c.esi + 0xACu, uint8_t(0x0u));  // 0031D54D mov byte ptr [esi+0xAC], 0x00
        CallAt(c, 0x0030DB60, 0x0031D559);  // 0031D554 call 0x0030DB60
        c.eax = c.esi;  // 0031D559 mov eax, esi
        CallAt(c, 0x0031CD50, 0x0031D560);  // 0031D55B call 0x0031CD50
    }
    c.esi = Pop(c);  // 0031D560 pop esi
    return Ret(c, 0x4);  // 0031D561 ret 0x04
}

// BonusCharactersMenu_OnDown_31D6F0 (0031D6F0): as FE_HANDLER(0031D6F0, BonusCharactersMenu_OnDown(ctx.ecx)) was
void BonusCharactersMenu_OnDown_31D6F0(X86Context& c) {
    Push(c, c.esi);  // 0031D6F0 push esi
    Push(c, c.edi);  // 0031D6F1 push edi
    c.edi = c.ecx;  // 0031D6F2 mov edi, ecx
    c.eax = R32(c.edi);  // 0031D6F4 mov eax, [edi]
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 0031D6F6 movsx esi, word ptr [edi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031D700);  // 0031D6FA call [eax+0xB4]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 0031D700 movsx eax, word ptr [edi+0x22]
    if (c.eax != c.esi) {  // 0031D706 jz 0x0031D724
        c.ecx = R32(0x8DCED0u);  // 0031D708 mov ecx, [0x008DCED0]
        c.eax = c.eax + 1u;  // 0031D70E inc eax
        if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031D711 jnl 0x0031D718
            W32(0x8DCED0u, c.eax);  // 0031D713 mov [0x008DCED0], eax
        }
        CallAt(c, 0x0031D6B0, 0x0031D71D);  // 0031D718 call 0x0031D6B0
        c.eax = c.edi;  // 0031D71D mov eax, edi
        CallAt(c, 0x0031D5B0, 0x0031D724);  // 0031D71F call 0x0031D5B0
    }
    c.edi = Pop(c);  // 0031D724 pop edi
    c.esi = Pop(c);  // 0031D725 pop esi
    return Ret(c, 0x4);  // 0031D726 ret 0x04
}

// BonusCharactersMenu_OnUp_31D730 (0031D730): as FE_HANDLER(0031D730, BonusCharactersMenu_OnUp(ctx.ecx)) was
void BonusCharactersMenu_OnUp_31D730(X86Context& c) {
    Push(c, c.esi);  // 0031D730 push esi
    c.esi = c.ecx;  // 0031D731 mov esi, ecx
    c.eax = R32(c.esi);  // 0031D733 mov eax, [esi]
    Push(c, c.edi);  // 0031D735 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D736 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031D740);  // 0031D73A call [eax+0xB0]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D740 movsx ecx, word ptr [esi+0x22]
    if (c.ecx != c.edi) {  // 0031D746 jz 0x0031D74F
        c.eax = c.esi;  // 0031D748 mov eax, esi
        CallAt(c, 0x0031D5B0, 0x0031D74F);  // 0031D74A call 0x0031D5B0
    }
    c.edi = Pop(c);  // 0031D74F pop edi
    c.esi = Pop(c);  // 0031D750 pop esi
    return Ret(c, 0x4);  // 0031D751 ret 0x04
}

// BonusMaterialsMenu_OnDown_31DCB0 (0031DCB0): as FE_HANDLER(0031DCB0, BonusMaterialsMenu_OnDown(ctx.ecx)) was
void BonusMaterialsMenu_OnDown_31DCB0(X86Context& c) {
    Push(c, c.esi);  // 0031DCB0 push esi
    c.esi = c.ecx;  // 0031DCB1 mov esi, ecx
    c.eax = R32(c.esi);  // 0031DCB3 mov eax, [esi]
    Push(c, c.edi);  // 0031DCB5 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031DCB6 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031DCC0);  // 0031DCBA call [eax+0xB4]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031DCC0 movsx ecx, word ptr [esi+0x22]
    if (c.ecx != c.edi) {  // 0031DCC6 jz 0x0031DCCF
        c.eax = c.esi;  // 0031DCC8 mov eax, esi
        CallAt(c, 0x0031D9D0, 0x0031DCCF);  // 0031DCCA call 0x0031D9D0
    }
    c.edi = Pop(c);  // 0031DCCF pop edi
    c.esi = Pop(c);  // 0031DCD0 pop esi
    return Ret(c, 0x4);  // 0031DCD1 ret 0x04
}

// BonusMaterialsMenu_OnUp_31DCE0 (0031DCE0): as FE_HANDLER(0031DCE0, BonusMaterialsMenu_OnUp(ctx.ecx)) was
void BonusMaterialsMenu_OnUp_31DCE0(X86Context& c) {
    Push(c, c.esi);  // 0031DCE0 push esi
    c.esi = c.ecx;  // 0031DCE1 mov esi, ecx
    c.eax = R32(c.esi);  // 0031DCE3 mov eax, [esi]
    Push(c, c.edi);  // 0031DCE5 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031DCE6 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031DCF0);  // 0031DCEA call [eax+0xB0]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031DCF0 movsx ecx, word ptr [esi+0x22]
    if (c.ecx != c.edi) {  // 0031DCF6 jz 0x0031DCFF
        c.eax = c.esi;  // 0031DCF8 mov eax, esi
        CallAt(c, 0x0031D9D0, 0x0031DCFF);  // 0031DCFA call 0x0031D9D0
    }
    c.edi = Pop(c);  // 0031DCFF pop edi
    c.esi = Pop(c);  // 0031DD00 pop esi
    return Ret(c, 0x4);  // 0031DD01 ret 0x04
}

// BonusMaterialsMenu_OnRight_31DD10 (0031DD10): as FE_HANDLER(0031DD10, BonusMaterialsMenu_OnRight(ctx.ecx, ctx.eax)) was
void BonusMaterialsMenu_OnRight_31DD10(X86Context& c) {
    Push(c, c.esi);  // 0031DD10 push esi
    c.esi = c.ecx;  // 0031DD11 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) != 0x1u) goto loc_0031DD58;  // 0031DD18 jnz 0x0031DD58
    c.eax = R32(c.esi + 0x7Cu);  // 0031DD1A mov eax, [esi+0x7C]
    c.ecx = R32(c.esi + 0x78u);  // 0031DD1D mov ecx, [esi+0x78]
    c.eax = c.eax + 1u;  // 0031DD20 inc eax
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0031DD58;  // 0031DD23 jnl 0x0031DD58
    W32(c.esi + 0x7Cu, c.eax);  // 0031DD25 mov [esi+0x7C], eax
    c.eax = R32(c.esi);  // 0031DD28 mov eax, [esi]
    c.ecx = c.esi;  // 0031DD2A mov ecx, esi
    CallAt(c, R32(c.eax + 0x10u), 0x0031DD2F);  // 0031DD2C call [eax+0x10]
    c.eax = c.esi;  // 0031DD2F mov eax, esi
    CallAt(c, 0x0031D9D0, 0x0031DD36);  // 0031DD31 call 0x0031D9D0
    c.ecx = R32(0x8DCF0Cu);  // 0031DD36 mov ecx, [0x008DCF0C]
    c.eax = R32(c.esi + 0x7Cu);  // 0031DD3C mov eax, [esi+0x7C]
    c.edx = c.ecx - 0x1u;  // 0031DD3F lea edx, [ecx-0x01]
    if (int32_t(c.edx) < int32_t(c.eax)) {  // 0031DD44 jnl 0x0031DD4F
        c.ecx = c.eax + 0x1u;  // 0031DD46 lea ecx, [eax+0x01]
        W32(0x8DCF0Cu, c.ecx);  // 0031DD49 mov [0x008DCF0C], ecx
    }
    SetLow8(c.eax, (c.ecx != R32(c.esi + 0x78u)) ? 1u : 0u);  // 0031DD52 setnz al
    W8(c.esi + 0x61u, uint8_t((c.eax & 0xFF)));  // 0031DD55 mov byte ptr [esi+0x61], al
loc_0031DD58:
    c.esi = Pop(c);  // 0031DD58 pop esi
    return Ret(c, 0x4);  // 0031DD59 ret 0x04
}

// BonusMaterialsMenu_OnLeft_31DD60 (0031DD60): as FE_HANDLER(0031DD60, BonusMaterialsMenu_OnLeft(ctx.ecx, ctx.eax)) was
void BonusMaterialsMenu_OnLeft_31DD60(X86Context& c) {
    Push(c, c.esi);  // 0031DD60 push esi
    c.esi = c.ecx;  // 0031DD61 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) != 0x1u) goto loc_0031DD81;  // 0031DD68 jnz 0x0031DD81
    c.eax = R32(c.esi + 0x7Cu);  // 0031DD6A mov eax, [esi+0x7C]
    if (int32_t(c.eax) <= 0) goto loc_0031DD81;  // 0031DD6F jle 0x0031DD81
    c.eax = c.eax - 1u;  // 0031DD71 dec eax
    W32(c.esi + 0x7Cu, c.eax);  // 0031DD72 mov [esi+0x7C], eax
    c.eax = R32(c.esi);  // 0031DD75 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x10u), 0x0031DD7A);  // 0031DD77 call [eax+0x10]
    c.eax = c.esi;  // 0031DD7A mov eax, esi
    CallAt(c, 0x0031D9D0, 0x0031DD81);  // 0031DD7C call 0x0031D9D0
loc_0031DD81:
    c.esi = Pop(c);  // 0031DD81 pop esi
    return Ret(c, 0x4);  // 0031DD82 ret 0x04
}

// BonusMenu_Construct_330AB0 (00330AB0): as MENU_CTOR(00330AB0, decomp::BonusMenu_Construct(self, owner, kBonusConcepts)) was
void BonusMenu_Construct_330AB0(X86Context& c) {
    Push(c, c.ebx);  // 00330AB0 push ebx
    Push(c, c.esi);  // 00330AB1 push esi
    Push(c, c.edi);  // 00330AB2 push edi
    c.ebx = 0u;  // 00330AB3 xor ebx, ebx
    Push(c, c.ebx);  // 00330AB5 push ebx
    Push(c, 0x8u);  // 00330AB6 push 0x08
    Push(c, 0xF0u);  // 00330AB8 push 0xF0
    Push(c, 0x140u);  // 00330ABD push 0x140
    c.esi = c.ecx;  // 00330AC2 mov esi, ecx
    Push(c, c.eax);  // 00330AC4 push eax
    c.edi = 0xDu;  // 00330AC5 mov edi, 0x0D
    CallAt(c, 0x00315210, 0x00330ACF);  // 00330ACA call 0x00315210
    LoadSS(c, 0, R32(0x83EB20u));  // 00330ACF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, 0x828F98u);  // 00330AD7 mov dword ptr [esi], 0x828F98
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330ADD mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, c.ebx);  // 00330AE1 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330AE4 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00330AE7 mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 00330AEA movss [esi+0x40], xmm0
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00330AEF mov byte ptr [esi+0x44], bl
    W8(c.esi + 0xC0u, uint8_t((c.ebx & 0xFF)));  // 00330AF2 mov byte ptr [esi+0xC0], bl
    W32(c.esi + 0xC4u, 0xFFFFFFFFu);  // 00330AF8 mov dword ptr [esi+0xC4], 0xFFFFFFFF
    W32(c.esi + 0xC8u, c.ebx);  // 00330B02 mov [esi+0xC8], ebx
    W32(c.esi + 0xCCu, c.ebx);  // 00330B08 mov [esi+0xCC], ebx
    c.eax = 0u;  // 00330B0E xor eax, eax
    c.ecx = c.esi + 0x8Cu;  // 00330B10 lea ecx, [esi+0x8C]
loc_00330B16:
    W32(c.ecx - 0x44u, c.ebx);  // 00330B16 mov [ecx-0x44], ebx
    W8(c.esi + c.eax * 1 + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00330B19 mov byte ptr [esi+eax*1+0x7C], bl
    W32(c.ecx, c.ebx);  // 00330B1D mov [ecx], ebx
    c.eax = c.eax + 1u;  // 00330B1F inc eax
    c.ecx = c.ecx + 0x4u;  // 00330B20 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0xDu)) goto loc_00330B16;  // 00330B26 jl 0x00330B16
    c.edi = Pop(c);  // 00330B28 pop edi
    c.eax = c.esi;  // 00330B29 mov eax, esi
    c.esi = Pop(c);  // 00330B2B pop esi
    c.ebx = Pop(c);  // 00330B2C pop ebx
    return Ret(c);  // 00330B2D ret
}

// BonusMenu_Construct_330BB0 (00330BB0): as MENU_CTOR(00330BB0, decomp::BonusMenu_Construct(self, owner, kBonusVehicles)) was
void BonusMenu_Construct_330BB0(X86Context& c) {
    Push(c, c.ebx);  // 00330BB0 push ebx
    Push(c, c.esi);  // 00330BB1 push esi
    Push(c, c.edi);  // 00330BB2 push edi
    c.ebx = 0u;  // 00330BB3 xor ebx, ebx
    Push(c, c.ebx);  // 00330BB5 push ebx
    Push(c, 0x8u);  // 00330BB6 push 0x08
    Push(c, 0xF0u);  // 00330BB8 push 0xF0
    Push(c, 0x140u);  // 00330BBD push 0x140
    c.esi = c.ecx;  // 00330BC2 mov esi, ecx
    Push(c, c.eax);  // 00330BC4 push eax
    c.edi = 0x6u;  // 00330BC5 mov edi, 0x06
    CallAt(c, 0x00315210, 0x00330BCF);  // 00330BCA call 0x00315210
    LoadSS(c, 0, R32(0x83EB20u));  // 00330BCF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, 0x829AB8u);  // 00330BD7 mov dword ptr [esi], 0x829AB8
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330BDD mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, c.ebx);  // 00330BE1 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330BE4 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00330BE7 mov [esi+0x3C], ebx
    W32(c.esi + 0x44u, c.ebx);  // 00330BEA mov [esi+0x44], ebx
    W32(c.esi + 0x40u, c.ebx);  // 00330BED mov [esi+0x40], ebx
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 00330BF0 movss [esi+0x48], xmm0
    W8(c.esi + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00330BF5 mov byte ptr [esi+0x4C], bl
    W8(c.esi + 0x88u, uint8_t((c.ebx & 0xFF)));  // 00330BF8 mov byte ptr [esi+0x88], bl
    W32(c.esi + 0x8Cu, 0xFFFFFFFFu);  // 00330BFE mov dword ptr [esi+0x8C], 0xFFFFFFFF
    W32(c.esi + 0x90u, c.ebx);  // 00330C08 mov [esi+0x90], ebx
    W32(c.esi + 0x94u, c.ebx);  // 00330C0E mov [esi+0x94], ebx
    c.eax = 0u;  // 00330C14 xor eax, eax
    c.ecx = c.esi + 0x70u;  // 00330C16 lea ecx, [esi+0x70]
    // 00330C19 lea esp, [esp] (filler)
loc_00330C20:
    W32(c.ecx - 0x20u, c.ebx);  // 00330C20 mov [ecx-0x20], ebx
    W8(c.esi + c.eax * 1 + 0x68u, uint8_t((c.ebx & 0xFF)));  // 00330C23 mov byte ptr [esi+eax*1+0x68], bl
    W32(c.ecx, c.ebx);  // 00330C27 mov [ecx], ebx
    c.eax = c.eax + 1u;  // 00330C29 inc eax
    c.ecx = c.ecx + 0x4u;  // 00330C2A add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_00330C20;  // 00330C30 jl 0x00330C20
    c.edi = Pop(c);  // 00330C32 pop edi
    c.eax = c.esi;  // 00330C33 mov eax, esi
    c.esi = Pop(c);  // 00330C35 pop esi
    c.ebx = Pop(c);  // 00330C36 pop ebx
    return Ret(c);  // 00330C37 ret
}

// BonusMenu_Construct_330C40 (00330C40): as MENU_CTOR(00330C40, decomp::BonusMenu_Construct(self, owner, kBonusWeapons)) was
void BonusMenu_Construct_330C40(X86Context& c) {
    Push(c, c.ebx);  // 00330C40 push ebx
    Push(c, c.esi);  // 00330C41 push esi
    Push(c, c.edi);  // 00330C42 push edi
    c.ebx = 0u;  // 00330C43 xor ebx, ebx
    Push(c, c.ebx);  // 00330C45 push ebx
    Push(c, 0x8u);  // 00330C46 push 0x08
    Push(c, 0xF0u);  // 00330C48 push 0xF0
    Push(c, 0x140u);  // 00330C4D push 0x140
    c.esi = c.ecx;  // 00330C52 mov esi, ecx
    Push(c, c.eax);  // 00330C54 push eax
    c.edi = 0xAu;  // 00330C55 mov edi, 0x0A
    CallAt(c, 0x00315210, 0x00330C5F);  // 00330C5A call 0x00315210
    LoadSS(c, 0, R32(0x83EB20u));  // 00330C5F movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, 0x828868u);  // 00330C67 mov dword ptr [esi], 0x828868
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330C6D mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, c.ebx);  // 00330C71 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330C74 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00330C77 mov [esi+0x3C], ebx
    W32(c.esi + 0x44u, c.ebx);  // 00330C7A mov [esi+0x44], ebx
    W32(c.esi + 0x40u, c.ebx);  // 00330C7D mov [esi+0x40], ebx
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 00330C80 movss [esi+0x48], xmm0
    W8(c.esi + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00330C85 mov byte ptr [esi+0x4C], bl
    W8(c.esi + 0xACu, uint8_t((c.ebx & 0xFF)));  // 00330C88 mov byte ptr [esi+0xAC], bl
    W32(c.esi + 0xB0u, 0xFFFFFFFFu);  // 00330C8E mov dword ptr [esi+0xB0], 0xFFFFFFFF
    W32(c.esi + 0xB4u, c.ebx);  // 00330C98 mov [esi+0xB4], ebx
    W32(c.esi + 0xB8u, c.ebx);  // 00330C9E mov [esi+0xB8], ebx
    c.eax = 0u;  // 00330CA4 xor eax, eax
    c.ecx = c.esi + 0x84u;  // 00330CA6 lea ecx, [esi+0x84]
    // 00330CAC lea esp, [esp] (filler)
loc_00330CB0:
    W32(c.ecx - 0x34u, c.ebx);  // 00330CB0 mov [ecx-0x34], ebx
    W8(c.esi + c.eax * 1 + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00330CB3 mov byte ptr [esi+eax*1+0x78], bl
    W32(c.ecx, c.ebx);  // 00330CB7 mov [ecx], ebx
    c.eax = c.eax + 1u;  // 00330CB9 inc eax
    c.ecx = c.ecx + 0x4u;  // 00330CBA add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_00330CB0;  // 00330CC0 jl 0x00330CB0
    c.edi = Pop(c);  // 00330CC2 pop edi
    c.eax = c.esi;  // 00330CC3 mov eax, esi
    c.esi = Pop(c);  // 00330CC5 pop esi
    c.ebx = Pop(c);  // 00330CC6 pop ebx
    return Ret(c);  // 00330CC7 ret
}

// BonusMenu_Construct_330D60 (00330D60): as MENU_CTOR(00330D60, decomp::BonusMenu_Construct(self, owner, kBonusCharacters)) was
void BonusMenu_Construct_330D60(X86Context& c) {
    Push(c, c.ebx);  // 00330D60 push ebx
    Push(c, c.esi);  // 00330D61 push esi
    Push(c, c.edi);  // 00330D62 push edi
    c.ebx = 0u;  // 00330D63 xor ebx, ebx
    Push(c, c.ebx);  // 00330D65 push ebx
    Push(c, 0x8u);  // 00330D66 push 0x08
    Push(c, 0xF0u);  // 00330D68 push 0xF0
    Push(c, 0x140u);  // 00330D6D push 0x140
    c.esi = c.ecx;  // 00330D72 mov esi, ecx
    Push(c, c.eax);  // 00330D74 push eax
    c.edi = 0x7u;  // 00330D75 mov edi, 0x07
    CallAt(c, 0x00315210, 0x00330D7F);  // 00330D7A call 0x00315210
    LoadSS(c, 0, R32(0x83EB20u));  // 00330D7F movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, 0x829728u);  // 00330D87 mov dword ptr [esi], 0x829728
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330D8D mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, c.ebx);  // 00330D91 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330D94 mov [esi+0x38], ebx
    W32(c.esi + 0x70u, c.ebx);  // 00330D97 mov [esi+0x70], ebx
    W32(c.esi + 0x6Cu, c.ebx);  // 00330D9A mov [esi+0x6C], ebx
    W32(c.esi + 0x68u, c.ebx);  // 00330D9D mov [esi+0x68], ebx
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 00330DA0 movss [esi+0x3C], xmm0
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00330DA5 mov byte ptr [esi+0x40], bl
    W32(c.esi + 0x74u, 0xFFFFFFFFu);  // 00330DA8 mov dword ptr [esi+0x74], 0xFFFFFFFF
    W32(c.esi + 0x78u, c.ebx);  // 00330DAF mov [esi+0x78], ebx
    W32(c.esi + 0x7Cu, c.ebx);  // 00330DB2 mov [esi+0x7C], ebx
    c.eax = 0u;  // 00330DB5 xor eax, eax
    c.ecx = c.esi + 0x44u;  // 00330DB7 lea ecx, [esi+0x44]
    // 00330DBA lea ebx, [ebx] (filler)
loc_00330DC0:
    W32(c.ecx, c.ebx);  // 00330DC0 mov [ecx], ebx
    W8(c.esi + c.eax * 1 + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00330DC2 mov byte ptr [esi+eax*1+0x60], bl
    c.eax = c.eax + 1u;  // 00330DC6 inc eax
    c.ecx = c.ecx + 0x4u;  // 00330DC7 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x7u)) goto loc_00330DC0;  // 00330DCD jl 0x00330DC0
    c.edi = Pop(c);  // 00330DCF pop edi
    c.eax = c.esi;  // 00330DD0 mov eax, esi
    c.esi = Pop(c);  // 00330DD2 pop esi
    c.ebx = Pop(c);  // 00330DD3 pop ebx
    return Ret(c);  // 00330DD4 ret
}

// BonusMenu_Construct_330DE0 (00330DE0): as MENU_CTOR(00330DE0, decomp::BonusMenu_Construct(self, owner, kBonusMaterials)) was
void BonusMenu_Construct_330DE0(X86Context& c) {
    Push(c, c.ebx);  // 00330DE0 push ebx
    Push(c, c.esi);  // 00330DE1 push esi
    Push(c, c.edi);  // 00330DE2 push edi
    c.ebx = 0u;  // 00330DE3 xor ebx, ebx
    Push(c, c.ebx);  // 00330DE5 push ebx
    Push(c, 0x8u);  // 00330DE6 push 0x08
    Push(c, 0xF0u);  // 00330DE8 push 0xF0
    Push(c, 0x140u);  // 00330DED push 0x140
    c.esi = c.ecx;  // 00330DF2 mov esi, ecx
    Push(c, c.eax);  // 00330DF4 push eax
    c.edi = 0x6u;  // 00330DF5 mov edi, 0x06
    CallAt(c, 0x00315210, 0x00330DFF);  // 00330DFA call 0x00315210
    LoadSS(c, 0, R32(0x83EB20u));  // 00330DFF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi, 0x82A708u);  // 00330E07 mov dword ptr [esi], 0x82A708
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330E0D mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, c.ebx);  // 00330E11 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330E14 mov [esi+0x38], ebx
    W32(c.esi + 0x68u, c.ebx);  // 00330E17 mov [esi+0x68], ebx
    W32(c.esi + 0x6Cu, c.ebx);  // 00330E1A mov [esi+0x6C], ebx
    W32(c.esi + 0x70u, c.ebx);  // 00330E1D mov [esi+0x70], ebx
    W32(c.esi + 0x74u, c.ebx);  // 00330E20 mov [esi+0x74], ebx
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 00330E23 movss [esi+0x40], xmm0
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00330E28 mov byte ptr [esi+0x3C], bl
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00330E2B mov byte ptr [esi+0x44], bl
    W32(c.esi + 0x80u, c.ebx);  // 00330E2E mov [esi+0x80], ebx
    W32(c.esi + 0x84u, c.ebx);  // 00330E34 mov [esi+0x84], ebx
    W32(c.esi + 0x78u, c.ebx);  // 00330E3A mov [esi+0x78], ebx
    W32(c.esi + 0x7Cu, c.ebx);  // 00330E3D mov [esi+0x7C], ebx
    W32(c.esi + 0x88u, 0xFFFFFFFFu);  // 00330E40 mov dword ptr [esi+0x88], 0xFFFFFFFF
    W32(c.esi + 0x8Cu, c.ebx);  // 00330E4A mov [esi+0x8C], ebx
    W32(c.esi + 0x90u, c.ebx);  // 00330E50 mov [esi+0x90], ebx
    c.eax = 0u;  // 00330E56 xor eax, eax
    c.ecx = c.esi + 0x48u;  // 00330E58 lea ecx, [esi+0x48]
    goto loc_00330E60;  // 00330E5B jmp 0x00330E60
loc_00330E60:
    W32(c.ecx, c.ebx);  // 00330E60 mov [ecx], ebx
    W8(c.esi + c.eax * 1 + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00330E62 mov byte ptr [esi+eax*1+0x60], bl
    c.eax = c.eax + 1u;  // 00330E66 inc eax
    c.ecx = c.ecx + 0x4u;  // 00330E67 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x6u)) goto loc_00330E60;  // 00330E6D jl 0x00330E60
    c.edi = Pop(c);  // 00330E6F pop edi
    c.eax = c.esi;  // 00330E70 mov eax, esi
    c.esi = Pop(c);  // 00330E72 pop esi
    c.ebx = Pop(c);  // 00330E73 pop ebx
    return Ret(c);  // 00330E74 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000130D0) { decomp::exact::BonusWeaponsMenu_OnBack_130D0(ctx); }
DECOMP_FUNC(00013120) { decomp::exact::BonusWeaponsMenu_OnA_13120(ctx); }
DECOMP_FUNC(00013170) { decomp::exact::BonusVehiclesMenu_OnBack_13170(ctx); }
DECOMP_FUNC(000131C0) { decomp::exact::BonusVehiclesMenu_OnA_131C0(ctx); }
DECOMP_FUNC(00013200) { decomp::exact::BonusConceptsMenu_OnBack_13200(ctx); }
DECOMP_FUNC(00013250) { decomp::exact::BonusConceptsMenu_OnA_13250(ctx); }
DECOMP_FUNC(00312CF0) { decomp::exact::BonusCharactersMenu_OnLeave_312CF0(ctx); }
DECOMP_FUNC(00312D50) { decomp::exact::BonusMaterialsMenu_OnLeave_312D50(ctx); }
DECOMP_FUNC(0031B930) { decomp::exact::BonusConceptsMenu_OnRight_31B930(ctx); }
DECOMP_FUNC(0031B960) { decomp::exact::BonusConceptsMenu_OnLeft_31B960(ctx); }
DECOMP_FUNC(0031B9B0) { decomp::exact::BonusConceptsMenu_Move_31B9B0(ctx); }
DECOMP_FUNC(0031BA20) { decomp::exact::BonusConceptsMenu_Move_31BA20(ctx); }
DECOMP_FUNC(0031BBC0) { decomp::exact::BonusConceptsMenu_OnLeave_31BBC0(ctx); }
DECOMP_FUNC(0031C260) { decomp::exact::BonusVehiclesMenu_OnRight_31C260(ctx); }
DECOMP_FUNC(0031C290) { decomp::exact::BonusVehiclesMenu_OnLeft_31C290(ctx); }
DECOMP_FUNC(0031C2C0) { decomp::exact::BonusVehiclesMenu_Move_31C2C0(ctx); }
DECOMP_FUNC(0031C380) { decomp::exact::BonusVehiclesMenu_Move_31C380(ctx); }
DECOMP_FUNC(0031C7B0) { decomp::exact::BonusVehiclesMenu_OnLeave_31C7B0(ctx); }
DECOMP_FUNC(0031D030) { decomp::exact::BonusWeaponsMenu_OnRight_31D030(ctx); }
DECOMP_FUNC(0031D060) { decomp::exact::BonusWeaponsMenu_OnLeft_31D060(ctx); }
DECOMP_FUNC(0031D090) { decomp::exact::BonusWeaponsMenu_OnDown_31D090(ctx); }
DECOMP_FUNC(0031D0D0) { decomp::exact::BonusWeaponsMenu_OnUp_31D0D0(ctx); }
DECOMP_FUNC(0031D520) { decomp::exact::BonusWeaponsMenu_OnLeave_31D520(ctx); }
DECOMP_FUNC(0031D6F0) { decomp::exact::BonusCharactersMenu_OnDown_31D6F0(ctx); }
DECOMP_FUNC(0031D730) { decomp::exact::BonusCharactersMenu_OnUp_31D730(ctx); }
DECOMP_FUNC(0031DCB0) { decomp::exact::BonusMaterialsMenu_OnDown_31DCB0(ctx); }
DECOMP_FUNC(0031DCE0) { decomp::exact::BonusMaterialsMenu_OnUp_31DCE0(ctx); }
DECOMP_FUNC(0031DD10) { decomp::exact::BonusMaterialsMenu_OnRight_31DD10(ctx); }
DECOMP_FUNC(0031DD60) { decomp::exact::BonusMaterialsMenu_OnLeft_31DD60(ctx); }
DECOMP_FUNC(00330AB0) { decomp::exact::BonusMenu_Construct_330AB0(ctx); }
DECOMP_FUNC(00330BB0) { decomp::exact::BonusMenu_Construct_330BB0(ctx); }
DECOMP_FUNC(00330C40) { decomp::exact::BonusMenu_Construct_330C40(ctx); }
DECOMP_FUNC(00330D60) { decomp::exact::BonusMenu_Construct_330D60(ctx); }
DECOMP_FUNC(00330DE0) { decomp::exact::BonusMenu_Construct_330DE0(ctx); }
