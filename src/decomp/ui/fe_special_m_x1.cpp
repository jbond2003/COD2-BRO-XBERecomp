// ui/fe_special: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SpecialConceptMenu_OnA_13630 (00013630): as FE_HANDLER(00013630, SpecialConceptMenu_OnA(ctx.ecx)) was
void SpecialConceptMenu_OnA_13630(X86Context& c) {
    Push(c, c.esi);  // 00013630 push esi
    c.esi = c.ecx;  // 00013631 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 00013633 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00013636 mov eax, [ecx]
    Push(c, 0x82B854u);  // 00013638 push 0x82B854
    CallAt(c, R32(c.eax + 0x6Cu), 0x00013640);  // 0001363D call [eax+0x6C]
    c.eax = c.esi;  // 00013640 mov eax, esi
    W8(c.esi + 0x40u, uint8_t(0x1u));  // 00013642 mov byte ptr [esi+0x40], 0x01
    CallAt(c, 0x0031A490, 0x0001364B);  // 00013646 call 0x0031A490
    c.esi = Pop(c);  // 0001364B pop esi
    return Ret(c, 0x4);  // 0001364C ret 0x04
}

// LiveMenu_Construct_223ED0 (00223ED0): as MENU_CTOR(00223ED0, decomp::LiveMenu_Construct(self, owner, 0x0083C7E0, 5, true)) was
void LiveMenu_Construct_223ED0(X86Context& c) {
    Push(c, c.ebx);  // 00223ED0 push ebx
    Push(c, c.esi);  // 00223ED1 push esi
    Push(c, c.edi);  // 00223ED2 push edi
    c.ebx = 0u;  // 00223ED3 xor ebx, ebx
    Push(c, c.ebx);  // 00223ED5 push ebx
    Push(c, 0x8u);  // 00223ED6 push 0x08
    Push(c, 0xF0u);  // 00223ED8 push 0xF0
    Push(c, 0x140u);  // 00223EDD push 0x140
    c.esi = c.ecx;  // 00223EE2 mov esi, ecx
    Push(c, c.eax);  // 00223EE4 push eax
    c.edi = 0x3u;  // 00223EE5 mov edi, 0x03
    CallAt(c, 0x00315210, 0x00223EEF);  // 00223EEA call 0x00315210
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x80u));  // 00223EEF or byte ptr [esi+0x2A], 0x80
    c.edi = Pop(c);  // 00223EF3 pop edi
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00223EF4 mov byte ptr [esi+0x40], bl
    W32(c.esi + 0x44u, c.ebx);  // 00223EF7 mov [esi+0x44], ebx
    W8(c.esi + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00223EFA mov byte ptr [esi+0x48], bl
    W8(c.esi + 0x49u, uint8_t((c.ebx & 0xFF)));  // 00223EFD mov byte ptr [esi+0x49], bl
    W32(c.esi + 0x34u, c.ebx);  // 00223F00 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00223F03 mov [esi+0x38], ebx
    W32(c.esi, 0x83C7E0u);  // 00223F06 mov dword ptr [esi], 0x83C7E0
    W32(c.esi + 0x3Cu, 0xFFFFFFFFu);  // 00223F0C mov dword ptr [esi+0x3C], 0xFFFFFFFF
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00223F13 mov byte ptr [esi+0x33], 0x05
    c.eax = c.esi;  // 00223F17 mov eax, esi
    c.esi = Pop(c);  // 00223F19 pop esi
    c.ebx = Pop(c);  // 00223F1A pop ebx
    return Ret(c);  // 00223F1B ret
}

// SpecialConceptMenu_OnLeave_3122E0 (003122E0): as FE_HANDLER(003122E0, SpecialConceptMenu_OnLeave(ctx.ecx)) was
void SpecialConceptMenu_OnLeave_3122E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 003122E0 push esi
    c.esi = c.ecx;  // 003122E1 mov esi, ecx
    CallAt(c, 0x00064660, 0x003122E8);  // 003122E3 call 0x00064660
    c.eax = R32(c.esi + 0x4Cu);  // 003122E8 mov eax, [esi+0x4C]
    if (c.eax != 0) {  // 003122ED jz 0x003122F8
        Push(c, c.eax);  // 003122EF push eax
        CallAt(c, 0x00063630, 0x003122F5);  // 003122F0 call 0x00063630
        c.esp = c.esp + 0x4u;  // 003122F5 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x44u);  // 003122F8 mov eax, [esi+0x44]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x4Cu, 0x0u);  // 003122FE mov dword ptr [esi+0x4C], 0x00
    if (ua == ub) goto loc_00312320;  // 00312305 jz 0x00312320
    Push(c, c.eax);  // 00312307 push eax
    CallAt(c, 0x000CAC90, 0x0031230D);  // 00312308 call 0x000CAC90
    c.eax = R32(c.esi + 0x48u);  // 0031230D mov eax, [esi+0x48]
    c.esp = c.esp + 0x4u;  // 00312310 add esp, 0x04
    if (c.eax == 0) goto loc_00312320;  // 00312315 jz 0x00312320
    Push(c, c.eax);  // 00312317 push eax
    CallAt(c, 0x000939B0, 0x0031231D);  // 00312318 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031231D add esp, 0x04
loc_00312320:
    c.eax = R32(c.esi);  // 00312320 mov eax, [esi]
    Push(c, 0x1u);  // 00312322 push 0x01
    Push(c, 0x0u);  // 00312324 push 0x00
    c.ecx = c.esi;  // 00312326 mov ecx, esi
    W32(c.esi + 0x48u, 0x0u);  // 00312328 mov dword ptr [esi+0x48], 0x00
    CallAt(c, R32(c.eax + 0x88u), 0x00312335);  // 0031232F call [eax+0x88]
    c.esi = Pop(c);  // 00312335 pop esi
    return Ret(c, 0x4);  // 00312336 ret 0x04
}

// SpecialMaterialsMenu_OnLeave_312340 (00312340): as FE_HANDLER(00312340, SpecialMaterialsMenu_OnLeave(ctx.ecx)) was
void SpecialMaterialsMenu_OnLeave_312340(X86Context& c) {
    Push(c, c.esi);  // 00312340 push esi
    c.esi = c.ecx;  // 00312341 mov esi, ecx
    CallAt(c, 0x00064660, 0x00312348);  // 00312343 call 0x00064660
    c.eax = R32(c.esi + 0x64u);  // 00312348 mov eax, [esi+0x64]
    if (c.eax != 0) {  // 0031234D jz 0x00312358
        Push(c, c.eax);  // 0031234F push eax
        CallAt(c, 0x00063630, 0x00312355);  // 00312350 call 0x00063630
        c.esp = c.esp + 0x4u;  // 00312355 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x5Cu);  // 00312358 mov eax, [esi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_00312379;  // 0031235E jz 0x00312379
    Push(c, c.eax);  // 00312360 push eax
    CallAt(c, 0x000CAC90, 0x00312366);  // 00312361 call 0x000CAC90
    c.eax = R32(c.esi + 0x60u);  // 00312366 mov eax, [esi+0x60]
    c.esp = c.esp + 0x4u;  // 00312369 add esp, 0x04
    if (c.eax == 0) goto loc_00312379;  // 0031236E jz 0x00312379
    Push(c, c.eax);  // 00312370 push eax
    CallAt(c, 0x000939B0, 0x00312376);  // 00312371 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00312376 add esp, 0x04
loc_00312379:
    W32(c.esi + 0x60u, 0x0u);  // 00312379 mov dword ptr [esi+0x60], 0x00
    c.esi = Pop(c);  // 00312380 pop esi
    return Ret(c, 0x4);  // 00312381 ret 0x04
}

// SpecialConceptMenu_OnRight_31A750 (0031A750): as FE_HANDLER(0031A750, SpecialConceptMenu_OnRight(ctx.ecx, ctx.eax)) was
void SpecialConceptMenu_OnRight_31A750(X86Context& c) {
    Push(c, c.esi);  // 0031A750 push esi
    c.esi = c.ecx;  // 0031A751 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A753 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) == 0) {  // 0031A758 jnz 0x0031A76B
        c.eax = 0x1u;  // 0031A75A mov eax, 0x01
        CallAt(c, 0x0031A390, 0x0031A764);  // 0031A75F call 0x0031A390
        c.eax = c.esi;  // 0031A764 mov eax, esi
        CallAt(c, 0x0031A490, 0x0031A76B);  // 0031A766 call 0x0031A490
    }
    c.esi = Pop(c);  // 0031A76B pop esi
    return Ret(c, 0x4);  // 0031A76C ret 0x04
}

// SpecialConceptMenu_OnLeft_31A770 (0031A770): as FE_HANDLER(0031A770, SpecialConceptMenu_OnLeft(ctx.ecx, ctx.eax)) was
void SpecialConceptMenu_OnLeft_31A770(X86Context& c) {
    Push(c, c.esi);  // 0031A770 push esi
    c.esi = c.ecx;  // 0031A771 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A773 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) == 0) {  // 0031A778 jnz 0x0031A7A3
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A77A movsx eax, word ptr [esi+0x22]
        if (int32_t(R32(c.esi + c.eax * 4 + 0x130u)) > int32_t(0x1u)) {  // 0031A786 jle 0x0031A79C
            c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A788 movsx ecx, word ptr [esi+0x22]
            c.eax = c.esi + c.ecx * 4 + 0x130u;  // 0031A78C lea eax, [esi+ecx*4+0x130]
            W32(c.eax, R32(c.eax) - 1u);  // 0031A793 dec [eax]
            c.edx = R32(c.esi);  // 0031A795 mov edx, [esi]
            c.ecx = c.esi;  // 0031A797 mov ecx, esi
            CallAt(c, R32(c.edx + 0x10u), 0x0031A79C);  // 0031A799 call [edx+0x10]
        }
        c.eax = c.esi;  // 0031A79C mov eax, esi
        CallAt(c, 0x0031A490, 0x0031A7A3);  // 0031A79E call 0x0031A490
    }
    c.esi = Pop(c);  // 0031A7A3 pop esi
    return Ret(c, 0x4);  // 0031A7A4 ret 0x04
}

// SpecialConceptMenu_OnDown_31A7B0 (0031A7B0): as FE_HANDLER(0031A7B0, SpecialConceptMenu_OnDown(ctx.ecx, ctx.eax)) was
void SpecialConceptMenu_OnDown_31A7B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031A7B0 push esi
    c.esi = c.ecx;  // 0031A7B1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A7B3 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_0031A7ED;  // 0031A7B8 jnz 0x0031A7ED
    c.eax = R32(c.esi);  // 0031A7BA mov eax, [esi]
    Push(c, c.edi);  // 0031A7BC push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A7BD movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031A7C7);  // 0031A7C1 call [eax+0xB4]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A7C7 movsx eax, word ptr [esi+0x22]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0031A7CD pop edi
    if (ua == ub) goto loc_0031A7ED;  // 0031A7CE jz 0x0031A7ED
    c.ecx = R32(c.esi + c.eax * 4 + 0x130u);  // 0031A7D0 mov ecx, [esi+eax*4+0x130]
    if (c.ecx == 0) {  // 0031A7D9 jnz 0x0031A7E6
        W32(c.esi + c.eax * 4 + 0x130u, 0x1u);  // 0031A7DB mov dword ptr [esi+eax*4+0x130], 0x01
    }
    c.eax = c.esi;  // 0031A7E6 mov eax, esi
    CallAt(c, 0x0031A490, 0x0031A7ED);  // 0031A7E8 call 0x0031A490
loc_0031A7ED:
    c.esi = Pop(c);  // 0031A7ED pop esi
    return Ret(c, 0x4);  // 0031A7EE ret 0x04
}

// SpecialConceptMenu_OnUp_31A800 (0031A800): as FE_HANDLER(0031A800, SpecialConceptMenu_OnUp(ctx.ecx, ctx.eax)) was
void SpecialConceptMenu_OnUp_31A800(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031A800 push esi
    c.esi = c.ecx;  // 0031A801 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A803 mov al, byte ptr [esi+0x40]
    if ((c.eax & 0xFF) != 0) goto loc_0031A83D;  // 0031A808 jnz 0x0031A83D
    c.eax = R32(c.esi);  // 0031A80A mov eax, [esi]
    Push(c, c.edi);  // 0031A80C push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A80D movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031A817);  // 0031A811 call [eax+0xB0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031A817 movsx eax, word ptr [esi+0x22]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0031A81D pop edi
    if (ua == ub) goto loc_0031A83D;  // 0031A81E jz 0x0031A83D
    c.ecx = R32(c.esi + c.eax * 4 + 0x130u);  // 0031A820 mov ecx, [esi+eax*4+0x130]
    if (c.ecx == 0) {  // 0031A829 jnz 0x0031A836
        W32(c.esi + c.eax * 4 + 0x130u, 0x1u);  // 0031A82B mov dword ptr [esi+eax*4+0x130], 0x01
    }
    c.eax = c.esi;  // 0031A836 mov eax, esi
    CallAt(c, 0x0031A490, 0x0031A83D);  // 0031A838 call 0x0031A490
loc_0031A83D:
    c.esi = Pop(c);  // 0031A83D pop esi
    return Ret(c, 0x4);  // 0031A83E ret 0x04
}

// SpecialMaterialsMenu_OnRight_31AA20 (0031AA20): as FE_HANDLER(0031AA20, SpecialMaterialsMenu_OnRight(ctx.ecx, ctx.eax)) was
void SpecialMaterialsMenu_OnRight_31AA20(X86Context& c) {
    Push(c, c.esi);  // 0031AA20 push esi
    c.esi = c.ecx;  // 0031AA21 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) != 0x2u) goto loc_0031AA44;  // 0031AA28 jnz 0x0031AA44
    c.eax = R32(c.esi + 0x48u);  // 0031AA2A mov eax, [esi+0x48]
    if (int32_t(c.eax) >= int32_t(0x2u)) goto loc_0031AA44;  // 0031AA30 jnl 0x0031AA44
    c.eax = c.eax + 1u;  // 0031AA32 inc eax
    W32(c.esi + 0x48u, c.eax);  // 0031AA33 mov [esi+0x48], eax
    c.eax = c.esi;  // 0031AA36 mov eax, esi
    CallAt(c, 0x0031A900, 0x0031AA3D);  // 0031AA38 call 0x0031A900
    c.eax = R32(c.esi);  // 0031AA3D mov eax, [esi]
    c.ecx = c.esi;  // 0031AA3F mov ecx, esi
    CallAt(c, R32(c.eax + 0x10u), 0x0031AA44);  // 0031AA41 call [eax+0x10]
loc_0031AA44:
    c.esi = Pop(c);  // 0031AA44 pop esi
    return Ret(c, 0x4);  // 0031AA45 ret 0x04
}

// SpecialMaterialsMenu_OnLeft_31AA50 (0031AA50): as FE_HANDLER(0031AA50, SpecialMaterialsMenu_OnLeft(ctx.ecx, ctx.eax)) was
void SpecialMaterialsMenu_OnLeft_31AA50(X86Context& c) {
    Push(c, c.esi);  // 0031AA50 push esi
    c.esi = c.ecx;  // 0031AA51 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) != 0x2u) goto loc_0031AA73;  // 0031AA58 jnz 0x0031AA73
    c.eax = R32(c.esi + 0x48u);  // 0031AA5A mov eax, [esi+0x48]
    if (int32_t(c.eax) <= 0) goto loc_0031AA73;  // 0031AA5F jle 0x0031AA73
    c.eax = c.eax - 1u;  // 0031AA61 dec eax
    W32(c.esi + 0x48u, c.eax);  // 0031AA62 mov [esi+0x48], eax
    c.eax = c.esi;  // 0031AA65 mov eax, esi
    CallAt(c, 0x0031A900, 0x0031AA6C);  // 0031AA67 call 0x0031A900
    c.eax = R32(c.esi);  // 0031AA6C mov eax, [esi]
    c.ecx = c.esi;  // 0031AA6E mov ecx, esi
    CallAt(c, R32(c.eax + 0x10u), 0x0031AA73);  // 0031AA70 call [eax+0x10]
loc_0031AA73:
    c.esi = Pop(c);  // 0031AA73 pop esi
    return Ret(c, 0x4);  // 0031AA74 ret 0x04
}

// SpecialMaterialsMenu_OnDown_31AA80 (0031AA80): as FE_HANDLER(0031AA80, SpecialMaterialsMenu_OnDown(ctx.ecx)) was
void SpecialMaterialsMenu_OnDown_31AA80(X86Context& c) {
    Push(c, c.esi);  // 0031AA80 push esi
    c.esi = c.ecx;  // 0031AA81 mov esi, ecx
    c.eax = R32(c.esi);  // 0031AA83 mov eax, [esi]
    Push(c, c.edi);  // 0031AA85 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AA86 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x0031AA90);  // 0031AA8A call [eax+0xB4]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AA90 movsx ecx, word ptr [esi+0x22]
    if (c.ecx != c.edi) {  // 0031AA96 jz 0x0031AA9F
        c.eax = c.esi;  // 0031AA98 mov eax, esi
        CallAt(c, 0x0031A900, 0x0031AA9F);  // 0031AA9A call 0x0031A900
    }
    c.edi = Pop(c);  // 0031AA9F pop edi
    c.esi = Pop(c);  // 0031AAA0 pop esi
    return Ret(c, 0x4);  // 0031AAA1 ret 0x04
}

// SpecialMaterialsMenu_OnUp_31AAB0 (0031AAB0): as FE_HANDLER(0031AAB0, SpecialMaterialsMenu_OnUp(ctx.ecx)) was
void SpecialMaterialsMenu_OnUp_31AAB0(X86Context& c) {
    Push(c, c.esi);  // 0031AAB0 push esi
    c.esi = c.ecx;  // 0031AAB1 mov esi, ecx
    c.eax = R32(c.esi);  // 0031AAB3 mov eax, [esi]
    Push(c, c.edi);  // 0031AAB5 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AAB6 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x0031AAC0);  // 0031AABA call [eax+0xB0]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031AAC0 movsx ecx, word ptr [esi+0x22]
    if (c.ecx != c.edi) {  // 0031AAC6 jz 0x0031AACF
        c.eax = c.esi;  // 0031AAC8 mov eax, esi
        CallAt(c, 0x0031A900, 0x0031AACF);  // 0031AACA call 0x0031A900
    }
    c.edi = Pop(c);  // 0031AACF pop edi
    c.esi = Pop(c);  // 0031AAD0 pop esi
    return Ret(c, 0x4);  // 0031AAD1 ret 0x04
}

// SpecialConceptMenu_Construct_330560 (00330560): as MENU_CTOR(00330560, decomp::SpecialConceptMenu_Construct(self, owner)) was
void SpecialConceptMenu_Construct_330560(X86Context& c) {
    Push(c, c.ebx);  // 00330560 push ebx
    Push(c, c.esi);  // 00330561 push esi
    Push(c, c.edi);  // 00330562 push edi
    c.ebx = 0u;  // 00330563 xor ebx, ebx
    Push(c, c.ebx);  // 00330565 push ebx
    Push(c, 0x8u);  // 00330566 push 0x08
    Push(c, 0xF0u);  // 00330568 push 0xF0
    Push(c, 0x140u);  // 0033056D push 0x140
    c.esi = c.ecx;  // 00330572 mov esi, ecx
    Push(c, c.eax);  // 00330574 push eax
    c.edi = 0x6u;  // 00330575 mov edi, 0x06
    CallAt(c, 0x00315210, 0x0033057F);  // 0033057A call 0x00315210
    W32(c.esi + 0x34u, c.ebx);  // 0033057F mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330582 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00330585 mov [esi+0x3C], ebx
    W32(c.esi + 0x128u, c.ebx);  // 00330588 mov [esi+0x128], ebx
    W32(c.esi + 0x12Cu, c.ebx);  // 0033058E mov [esi+0x12C], ebx
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00330594 mov byte ptr [esi+0x40], bl
    W32(c.esi + 0x48u, c.ebx);  // 00330597 mov [esi+0x48], ebx
    W32(c.esi + 0x4Cu, c.ebx);  // 0033059A mov [esi+0x4C], ebx
    W32(c.esi, 0x829ED8u);  // 0033059D mov dword ptr [esi], 0x829ED8
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 003305A3 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 003305A7 mov dword ptr [esi+0x44], 0xFFFFFFFF
    c.edi = Pop(c);  // 003305AE pop edi
    W32(c.esi + 0x130u, c.ebx);  // 003305AF mov [esi+0x130], ebx
    W32(c.esi + 0x134u, c.ebx);  // 003305B5 mov [esi+0x134], ebx
    W32(c.esi + 0x138u, c.ebx);  // 003305BB mov [esi+0x138], ebx
    W32(c.esi + 0x13Cu, c.ebx);  // 003305C1 mov [esi+0x13C], ebx
    W32(c.esi + 0x140u, c.ebx);  // 003305C7 mov [esi+0x140], ebx
    W32(c.esi + 0x144u, c.ebx);  // 003305CD mov [esi+0x144], ebx
    c.eax = c.esi;  // 003305D3 mov eax, esi
    c.esi = Pop(c);  // 003305D5 pop esi
    c.ebx = Pop(c);  // 003305D6 pop ebx
    return Ret(c);  // 003305D7 ret
}

// SpecialMaterialsMenu_Construct_3305E0 (003305E0): as MENU_CTOR(003305E0, decomp::SpecialMaterialsMenu_Construct(self, owner)) was
void SpecialMaterialsMenu_Construct_3305E0(X86Context& c) {
    Push(c, c.ebx);  // 003305E0 push ebx
    Push(c, c.esi);  // 003305E1 push esi
    Push(c, c.edi);  // 003305E2 push edi
    c.ebx = 0u;  // 003305E3 xor ebx, ebx
    Push(c, c.ebx);  // 003305E5 push ebx
    Push(c, 0x8u);  // 003305E6 push 0x08
    Push(c, 0xF0u);  // 003305E8 push 0xF0
    Push(c, 0x140u);  // 003305ED push 0x140
    c.esi = c.ecx;  // 003305F2 mov esi, ecx
    Push(c, c.eax);  // 003305F4 push eax
    c.edi = 0x5u;  // 003305F5 mov edi, 0x05
    CallAt(c, 0x00315210, 0x003305FF);  // 003305FA call 0x00315210
    c.edi = Pop(c);  // 003305FF pop edi
    W32(c.esi + 0x34u, c.ebx);  // 00330600 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00330603 mov [esi+0x38], ebx
    W32(c.esi + 0x4Cu, c.ebx);  // 00330606 mov [esi+0x4C], ebx
    W32(c.esi + 0x50u, c.ebx);  // 00330609 mov [esi+0x50], ebx
    W32(c.esi + 0x54u, c.ebx);  // 0033060C mov [esi+0x54], ebx
    W32(c.esi + 0x58u, c.ebx);  // 0033060F mov [esi+0x58], ebx
    W32(c.esi + 0x40u, c.ebx);  // 00330612 mov [esi+0x40], ebx
    W32(c.esi + 0x44u, c.ebx);  // 00330615 mov [esi+0x44], ebx
    W32(c.esi + 0x48u, c.ebx);  // 00330618 mov [esi+0x48], ebx
    W32(c.esi + 0x60u, c.ebx);  // 0033061B mov [esi+0x60], ebx
    W32(c.esi + 0x64u, c.ebx);  // 0033061E mov [esi+0x64], ebx
    W32(c.esi, 0x828AC0u);  // 00330621 mov dword ptr [esi], 0x828AC0
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330627 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x5Cu, 0xFFFFFFFFu);  // 0033062B mov dword ptr [esi+0x5C], 0xFFFFFFFF
    c.eax = c.esi;  // 00330632 mov eax, esi
    c.esi = Pop(c);  // 00330634 pop esi
    c.ebx = Pop(c);  // 00330635 pop ebx
    return Ret(c);  // 00330636 ret
}

// MainMenu_Construct_331210 (00331210): as MENU_CTOR(00331210, decomp::MainMenu_Construct(self, owner, 0x00829410)) was
void MainMenu_Construct_331210(X86Context& c) {
    Push(c, c.ebx);  // 00331210 push ebx
    Push(c, c.esi);  // 00331211 push esi
    Push(c, c.edi);  // 00331212 push edi
    c.ebx = 0u;  // 00331213 xor ebx, ebx
    Push(c, c.ebx);  // 00331215 push ebx
    Push(c, 0x8u);  // 00331216 push 0x08
    Push(c, 0xF0u);  // 00331218 push 0xF0
    Push(c, 0x140u);  // 0033121D push 0x140
    c.esi = c.ecx;  // 00331222 mov esi, ecx
    Push(c, c.eax);  // 00331224 push eax
    c.edi = 0x5u;  // 00331225 mov edi, 0x05
    CallAt(c, 0x00315210, 0x0033122F);  // 0033122A call 0x00315210
    c.xmm[0] = X86Xmm{};  // 0033122F xorps xmm0, xmm0
    c.edi = Pop(c);  // 00331232 pop edi
    W32(c.esi + 0x34u, c.ebx);  // 00331233 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00331236 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00331239 mov [esi+0x3C], ebx
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0033123C mov byte ptr [esi+0x44], bl
    W32(c.esi + 0x48u, c.ebx);  // 0033123F mov [esi+0x48], ebx
    W32(c.esi, 0x829410u);  // 00331242 mov dword ptr [esi], 0x829410
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00331248 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0033124C movss [esi+0x40], xmm0
    c.eax = c.esi;  // 00331251 mov eax, esi
    c.esi = Pop(c);  // 00331253 pop esi
    c.ebx = Pop(c);  // 00331254 pop ebx
    return Ret(c);  // 00331255 ret
}

// ChapterMenu_Construct_333380 (00333380): as MENU_CTOR(00333380, decomp::ChapterMenu_Construct(self, owner)) was
void ChapterMenu_Construct_333380(X86Context& c) {
    Push(c, c.ebx);  // 00333380 push ebx
    Push(c, c.esi);  // 00333381 push esi
    Push(c, c.edi);  // 00333382 push edi
    c.ebx = 0u;  // 00333383 xor ebx, ebx
    Push(c, c.ebx);  // 00333385 push ebx
    c.esi = c.ecx;  // 00333386 mov esi, ecx
    Push(c, c.eax);  // 00333388 push eax
    c.edi = 0xEu;  // 00333389 mov edi, 0x0E
    CallAt(c, 0x00331DC0, 0x00333393);  // 0033338E call 0x00331DC0
    LoadSS(c, 0, R32(0x83066Cu));  // 00333393 movss xmm0, dword ptr [0x0083066C]
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x80u));  // 0033339B or byte ptr [esi+0x2A], 0x80
    W32(c.esi + 0x19Cu, c.xmm[0].u[0]);  // 0033339F movss [esi+0x19C], xmm0
    LoadSS(c, 0, R32(0x83EC64u));  // 003333A7 movss xmm0, dword ptr [0x0083EC64]
    W32(c.esi + 0x1A0u, c.xmm[0].u[0]);  // 003333AF movss [esi+0x1A0], xmm0
    LoadSS(c, 0, R32(0x830F60u));  // 003333B7 movss xmm0, dword ptr [0x00830F60]
    c.edi = Pop(c);  // 003333BF pop edi
    W32(c.esi + 0x38u, c.ebx);  // 003333C0 mov [esi+0x38], ebx
    W32(c.esi + 0x34u, c.ebx);  // 003333C3 mov [esi+0x34], ebx
    W32(c.esi + 0x18Cu, c.ebx);  // 003333C6 mov [esi+0x18C], ebx
    W32(c.esi + 0x190u, c.ebx);  // 003333CC mov [esi+0x190], ebx
    W32(c.esi + 0x194u, c.ebx);  // 003333D2 mov [esi+0x194], ebx
    W8(c.esi + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 003333D8 mov byte ptr [esi+0x1A8], bl
    W32(c.esi + 0x1ACu, c.ebx);  // 003333DE mov [esi+0x1AC], ebx
    W8(c.esi + 0x1B0u, uint8_t((c.ebx & 0xFF)));  // 003333E4 mov byte ptr [esi+0x1B0], bl
    W32(c.esi + 0x1B4u, c.ebx);  // 003333EA mov [esi+0x1B4], ebx
    W32(c.esi, 0x8299F0u);  // 003333F0 mov dword ptr [esi], 0x8299F0
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 003333F6 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x1A4u, c.xmm[0].u[0]);  // 003333FA movss [esi+0x1A4], xmm0
    c.eax = c.esi;  // 00333402 mov eax, esi
    c.esi = Pop(c);  // 00333404 pop esi
    c.ebx = Pop(c);  // 00333405 pop ebx
    return Ret(c);  // 00333406 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013630) { decomp::exact::SpecialConceptMenu_OnA_13630(ctx); }
DECOMP_FUNC(00223ED0) { decomp::exact::LiveMenu_Construct_223ED0(ctx); }
DECOMP_FUNC(003122E0) { decomp::exact::SpecialConceptMenu_OnLeave_3122E0(ctx); }
DECOMP_FUNC(00312340) { decomp::exact::SpecialMaterialsMenu_OnLeave_312340(ctx); }
DECOMP_FUNC(0031A750) { decomp::exact::SpecialConceptMenu_OnRight_31A750(ctx); }
DECOMP_FUNC(0031A770) { decomp::exact::SpecialConceptMenu_OnLeft_31A770(ctx); }
DECOMP_FUNC(0031A7B0) { decomp::exact::SpecialConceptMenu_OnDown_31A7B0(ctx); }
DECOMP_FUNC(0031A800) { decomp::exact::SpecialConceptMenu_OnUp_31A800(ctx); }
DECOMP_FUNC(0031AA20) { decomp::exact::SpecialMaterialsMenu_OnRight_31AA20(ctx); }
DECOMP_FUNC(0031AA50) { decomp::exact::SpecialMaterialsMenu_OnLeft_31AA50(ctx); }
DECOMP_FUNC(0031AA80) { decomp::exact::SpecialMaterialsMenu_OnDown_31AA80(ctx); }
DECOMP_FUNC(0031AAB0) { decomp::exact::SpecialMaterialsMenu_OnUp_31AAB0(ctx); }
DECOMP_FUNC(00330560) { decomp::exact::SpecialConceptMenu_Construct_330560(ctx); }
DECOMP_FUNC(003305E0) { decomp::exact::SpecialMaterialsMenu_Construct_3305E0(ctx); }
DECOMP_FUNC(00331210) { decomp::exact::MainMenu_Construct_331210(ctx); }
DECOMP_FUNC(00333380) { decomp::exact::ChapterMenu_Construct_333380(ctx); }
