// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// R_AddFogPass (00045EF0)
// the fog pass queued: a scene pushed (nglPushScene 0x62fc0) with no clearing (0x5e430, 0x5e4b0, 0x5e490 each 0), the
// fog's draw R_DrawFogPass (0x45850) put on it as a custom node with the sort key (1, 0.0) kept in the game's frame,
// and the scene popped (0x5e730). Returns its eax
void R_AddFogPass(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00045EF0 sub esp, 0x08
    c.xmm[0] = X86Xmm{};  // 00045EF3 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00045EF6 push 0x00
    W32(c.esp + 0x4u, 0x1u);  // 00045EF8 mov dword ptr [esp+0x04], 0x01
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00045F00 movss [esp+0x08], xmm0
    CallAt(c, 0x00062FC0, 0x00045F0B);  // 00045F06 call 0x00062FC0
    Push(c, 0x0u);  // 00045F0B push 0x00
    CallAt(c, 0x0005E430, 0x00045F12);  // 00045F0D call 0x0005E430
    Push(c, 0x0u);  // 00045F12 push 0x00
    CallAt(c, 0x0005E4B0, 0x00045F19);  // 00045F14 call 0x0005E4B0
    Push(c, 0x0u);  // 00045F19 push 0x00
    CallAt(c, 0x0005E490, 0x00045F20);  // 00045F1B call 0x0005E490
    c.eax = c.esp + 0x10u;  // 00045F20 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00045F24 push eax
    Push(c, 0x0u);  // 00045F25 push 0x00
    Push(c, 0x45850u);  // 00045F27 push 0x45850
    CallAt(c, 0x00062A10, 0x00045F31);  // 00045F2C call 0x00062A10
    CallAt(c, 0x0005E730, 0x00045F36);  // 00045F31 call 0x0005E730
    c.esp = c.esp + 0x24u;  // 00045F36 add esp, 0x24
    return Ret(c);  // 00045F39 ret
}

// R_EmptyUnused_2363D0 (002363D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2363D0(X86Context& c) {
    return Ret(c);  // 002363D0 ret
}

// R_NoMoreSurfaces_GetName (002363E0): returns the name "NoMoreSurfaces" (0x83C570)
void R_NoMoreSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C570u;  // 002363E0 mov eax, 0x83C570
    return Ret(c);  // 002363E5 ret
}

// R_ReturnZero_2363F0 (002363F0): returns 0
void R_ReturnZero_2363F0(X86Context& c) {
    c.eax = 0u;  // 002363F0 xor eax, eax
    return Ret(c);  // 002363F2 ret
}

// R_ReturnZero_236400 (00236400): returns 0
void R_ReturnZero_236400(X86Context& c) {
    c.eax = 0u;  // 00236400 xor eax, eax
    return Ret(c);  // 00236402 ret
}

// R_ReturnOne_236450 (00236450): returns 1
void R_ReturnOne_236450(X86Context& c) {
    c.eax = 0x1u;  // 00236450 mov eax, 0x01
    return Ret(c);  // 00236455 ret
}

// R_GetSlot38 (00236460): the word in slot ecx (+0x38) of the table at edx, stored at eax (in: ECX, EDX, EAX)
void R_GetSlot38(X86Context& c) {
    c.ecx = R32(c.edx + c.ecx * 4 + 0x38u);  // 00236460 mov ecx, [edx+ecx*4+0x38]
    W32(c.eax, c.ecx);  // 00236464 mov [eax], ecx
    return Ret(c);  // 00236466 ret
}

// R_GetByte2E (00236470): the byte at eax+0x2E (in: EAX)
void R_GetByte2E(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Eu));  // 00236470 movzx eax, byte ptr [eax+0x2E]
    return Ret(c);  // 00236474 ret
}

// R_HasList20 (00236480): 1 when +0x20 of ecx is set, else 0 (in: ECX)
void R_HasList20(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);  // 00236480 mov edx, [ecx+0x20]
    c.eax = 0u;  // 00236483 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 00236487 setnz al
    return Ret(c);  // 0023648A ret
}

// R_HasList20B (00236490): 1 when +0x20 of ecx is set, else 0 (a second copy) (in: ECX)
void R_HasList20B(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);  // 00236490 mov edx, [ecx+0x20]
    c.eax = 0u;  // 00236493 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 00236497 setnz al
    return Ret(c);  // 0023649A ret
}

// R_GetRecordOffset (002364A0): the byte at +0x2F times 64, plus 0x30 (in: EAX)
void R_GetRecordOffset(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));  // 002364A0 movzx eax, byte ptr [eax+0x2F]
    c.eax = c.eax << 6u;  // 002364A4 shl eax, 0x06
    c.eax = c.eax + 0x30u;  // 002364A7 add eax, 0x30
    return Ret(c);  // 002364AA ret
}

// R_GetMappedRecord (002364B0): the 64-byte record of mapped index edx (byte +0x60) in the list at +0x20; 0 when
// there is no list (in: ECX, EDX)
void R_GetMappedRecord(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 002364B0 mov eax, [ecx+0x20]
    if (c.eax == 0) {  // 002364B5 jnz 0x002364B8
        return Ret(c);  // 002364B7 ret
    }
    c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x60u));  // 002364B8 movzx ecx, byte ptr [ecx+edx*1+0x60]
    c.ecx = c.ecx << 6u;  // 002364BD shl ecx, 0x06
    c.eax = c.ecx + c.eax * 1 + 0x30u;  // 002364C0 lea eax, [ecx+eax*1+0x30]
    return Ret(c);  // 002364C4 ret
}

// R_EmptyUnused_2364D0 (002364D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364D0(X86Context& c) {
    return Ret(c);  // 002364D0 ret
}

// R_EmptyUnused_2364E0 (002364E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364E0(X86Context& c) {
    return Ret(c);  // 002364E0 ret
}

// R_EmptyUnused_2364F0 (002364F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364F0(X86Context& c) {
    return Ret(c);  // 002364F0 ret
}

// R_EmptyUnused_236520 (00236520): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236520(X86Context& c) {
    return Ret(c);  // 00236520 ret
}

// R_EmptyUnused_236530 (00236530): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236530(X86Context& c) {
    return Ret(c);  // 00236530 ret
}

// R_EmptyUnused_236540 (00236540): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236540(X86Context& c) {
    return Ret(c);  // 00236540 ret
}

// RE_EmptyStub_236550 (00236550): an empty renderer function (ret 4)
void RE_EmptyStub_236550(X86Context& c) {
    return Ret(c, 0x4);  // 00236550 ret 0x04
}

// R_GetShort06 (002365A0): the signed short at eax+6 (in: EAX)
void R_GetShort06(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x6u)))));  // 002365A0 movsx eax, word ptr [eax+0x06]
    return Ret(c);  // 002365A4 ret
}

// R_GetField18 (002365B0): the word at eax+0x18 (in: EAX)
void R_GetField18(X86Context& c) {
    c.eax = R32(c.eax + 0x18u);  // 002365B0 mov eax, [eax+0x18]
    return Ret(c);  // 002365B3 ret
}

// R_GetField24 (002365C0): the word at eax+0x24 (in: EAX)
void R_GetField24(X86Context& c) {
    c.eax = R32(c.eax + 0x24u);  // 002365C0 mov eax, [eax+0x24]
    return Ret(c);  // 002365C3 ret
}

// R_GetField20 (002365D0): the word at eax+0x20 (in: EAX)
void R_GetField20(X86Context& c) {
    c.eax = R32(c.eax + 0x20u);  // 002365D0 mov eax, [eax+0x20]
    return Ret(c);  // 002365D3 ret
}

// R_GetByte00 (00236650): the byte at eax (in: EAX)
void R_GetByte00(X86Context& c) {
    c.eax = uint32_t(R8(c.eax));  // 00236650 movzx eax, byte ptr [eax]
    return Ret(c);  // 00236653 ret
}

// R_GetShort04 (00236660): the signed short at eax+4 (in: EAX)
void R_GetShort04(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));  // 00236660 movsx eax, word ptr [eax+0x04]
    return Ret(c);  // 00236664 ret
}

// R_GetShort02 (00236670): the signed short at eax+2 (in: EAX)
void R_GetShort02(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));  // 00236670 movsx eax, word ptr [eax+0x02]
    return Ret(c);  // 00236674 ret
}

// R_NoSurfaces_GetName (00236680): returns the name "NoSurfaces" (0x83C5CC)
void R_NoSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C5CCu;  // 00236680 mov eax, 0x83C5CC
    return Ret(c);  // 00236685 ret
}

// R_ReturnZero_2366A0 (002366A0): returns 0
void R_ReturnZero_2366A0(X86Context& c) {
    c.eax = 0u;  // 002366A0 xor eax, eax
    return Ret(c);  // 002366A2 ret
}

// R_SetGlobal95F6A8 (002366B0): eax stored at 0x95F6A8 (in: EAX)
void R_SetGlobal95F6A8(X86Context& c) {
    W32(0x95F6A8u, c.eax);  // 002366B0 mov [0x0095F6A8], eax
    return Ret(c);  // 002366B5 ret
}

// R_SetXModelCheckCvar (002366C0): the cl_xmodelcheck cvar pointer (0x8DB11C) set from eax (in: EAX)
void R_SetXModelCheckCvar(X86Context& c) {
    W32(0x8DB11Cu, c.eax);  // 002366C0 mov [0x008DB11C], eax
    return Ret(c);  // 002366C5 ret
}

// R_EmptyUnused_2366D0 (002366D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366D0(X86Context& c) {
    return Ret(c);  // 002366D0 ret
}

// R_EmptyUnused_2366E0 (002366E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366E0(X86Context& c) {
    return Ret(c);  // 002366E0 ret
}

// R_EmptyUnused_2366F0 (002366F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366F0(X86Context& c) {
    return Ret(c);  // 002366F0 ret
}

// R_EmptyUnused_236700 (00236700): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236700(X86Context& c) {
    return Ret(c);  // 00236700 ret
}

// R_EmptyUnused_236710 (00236710): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236710(X86Context& c) {
    return Ret(c);  // 00236710 ret
}

// R_EmptyUnused_236720 (00236720): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236720(X86Context& c) {
    return Ret(c);  // 00236720 ret
}

// R_EmptyUnused_236730 (00236730): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236730(X86Context& c) {
    return Ret(c);  // 00236730 ret
}

// R_EmptyUnused_236740 (00236740): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236740(X86Context& c) {
    return Ret(c);  // 00236740 ret
}

// R_EmptyUnused_236750 (00236750): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236750(X86Context& c) {
    return Ret(c);  // 00236750 ret
}

// R_EmptyUnused_236760 (00236760): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236760(X86Context& c) {
    return Ret(c);  // 00236760 ret
}

// R_EmptyUnused_236770 (00236770): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236770(X86Context& c) {
    return Ret(c);  // 00236770 ret
}

// R_EmptyUnused_236780 (00236780): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236780(X86Context& c) {
    return Ret(c);  // 00236780 ret
}

// R_EmptyUnused_236790 (00236790): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236790(X86Context& c) {
    return Ret(c);  // 00236790 ret
}

// R_EmptyUnused_2367A0 (002367A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367A0(X86Context& c) {
    return Ret(c);  // 002367A0 ret
}

// R_EmptyUnused_2367B0 (002367B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367B0(X86Context& c) {
    return Ret(c);  // 002367B0 ret
}

// R_EmptyUnused_2367C0 (002367C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367C0(X86Context& c) {
    return Ret(c);  // 002367C0 ret
}

// R_AddToList32 (002367F0): edx added to the list of up to 32 words at +0x14 (count +0x10) unless it is full (in:
// EAX, EDX)
void R_AddToList32(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002367F0 mov ecx, [eax+0x10]
    if (int32_t(c.ecx) < int32_t(0x20u)) {  // 002367F6 jnl 0x002367FF
        W32(c.eax + c.ecx * 4 + 0x14u, c.edx);  // 002367F8 mov [eax+ecx*4+0x14], edx
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) + 1u);  // 002367FC inc [eax+0x10]
    }
    return Ret(c);  // 002367FF ret
}

// R_EmptyUnused_236820 (00236820): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236820(X86Context& c) {
    return Ret(c);  // 00236820 ret
}

// R_EmptyUnused_236830 (00236830): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236830(X86Context& c) {
    return Ret(c);  // 00236830 ret
}

// R_EmptyUnused_236840 (00236840): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236840(X86Context& c) {
    return Ret(c);  // 00236840 ret
}

// R_EmptyUnused_236850 (00236850): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236850(X86Context& c) {
    return Ret(c);  // 00236850 ret
}

// R_SetAmbientBlue (00236860): the ambient colour set to 0, 0, 1.0
void R_SetAmbientBlue(X86Context& c) {
    Push(c, 0x3F800000u);  // 00236860 push 0x3F800000
    Push(c, 0x0u);  // 00236865 push 0x00
    Push(c, 0x0u);  // 00236867 push 0x00
    CallAt(c, 0x0006F8D0, 0x0023686E);  // 00236869 call 0x0006F8D0
    c.esp = c.esp + 0xCu;  // 0023686E add esp, 0x0C
    return Ret(c);  // 00236871 ret
}

// R_GetLightSet (00236880): slot eax (+4) of the table at ecx; 0 for -1; when the slot is empty the ambient colour
// is set to 0, 0, 1.0 (and 0 returned) (in: EAX, ECX)
void R_GetLightSet(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {  // 00236883 jnz 0x00236888
        c.eax = 0u;  // 00236885 xor eax, eax
        return Ret(c);  // 00236887 ret
    }
    Push(c, c.esi);  // 00236888 push esi
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);  // 00236889 mov esi, [ecx+eax*4+0x04]
    if (c.esi == 0) {  // 0023688F jnz 0x002368A0
        Push(c, 0x3F800000u);  // 00236891 push 0x3F800000
        Push(c, c.esi);  // 00236896 push esi
        Push(c, c.esi);  // 00236897 push esi
        CallAt(c, 0x0006F8D0, 0x0023689D);  // 00236898 call 0x0006F8D0
        c.esp = c.esp + 0xCu;  // 0023689D add esp, 0x0C
    }
    c.eax = c.esi;  // 002368A0 mov eax, esi
    c.esi = Pop(c);  // 002368A2 pop esi
    return Ret(c);  // 002368A3 ret
}

// Func_002368B0 (002368B0)
// ResourceManager_ClearSlot (ecx manager, slot; ret 4): the slot's entry (+4) cleared
void Func_002368B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002368B0 mov eax, [esp+0x04]
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);  // 002368B4 mov dword ptr [ecx+eax*4+0x04], 0x00
    return Ret(c, 0x4);  // 002368BC ret 0x04
}

// R_RelocateLightSet (002368C0): the four offsets (+0, +8, +0x10, +0x18) of the block at eax made pointers, and the
// block stored in slot (second argument) of the table (first argument) (ret 8) (in: EAX)
void R_RelocateLightSet(X86Context& c) {
    c.edx = R32(c.eax);  // 002368C0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x8u);  // 002368C2 mov ecx, [eax+0x08]
    c.edx = c.edx + c.eax;  // 002368C5 add edx, eax
    c.ecx = c.ecx + c.eax;  // 002368C7 add ecx, eax
    W32(c.eax, c.edx);  // 002368C9 mov [eax], edx
    c.edx = R32(c.eax + 0x10u);  // 002368CB mov edx, [eax+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 002368CE mov [eax+0x08], ecx
    c.ecx = R32(c.eax + 0x18u);  // 002368D1 mov ecx, [eax+0x18]
    c.edx = c.edx + c.eax;  // 002368D4 add edx, eax
    c.ecx = c.ecx + c.eax;  // 002368D6 add ecx, eax
    W32(c.eax + 0x10u, c.edx);  // 002368D8 mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x8u);  // 002368DB mov edx, [esp+0x08]
    W32(c.eax + 0x18u, c.ecx);  // 002368DF mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x4u);  // 002368E2 mov ecx, [esp+0x04]
    W32(c.ecx + c.edx * 4 + 0x4u, c.eax);  // 002368E6 mov [ecx+edx*4+0x04], eax
    return Ret(c, 0x8);  // 002368EA ret 0x08
}

// R_GetFogStart (002368F0): the fog start (0x95F69C) and its scale (0x8DB108) into eax and ecx (in: EAX, ECX)
void R_GetFogStart(X86Context& c) {
    LoadSS(c, 0, R32(0x95F69Cu));  // 002368F0 movss xmm0, dword ptr [0x0095F69C]
    W32(c.eax, c.xmm[0].u[0]);  // 002368F8 movss [eax], xmm0
    LoadSS(c, 0, R32(0x8DB108u));  // 002368FC movss xmm0, dword ptr [0x008DB108]
    W32(c.ecx, c.xmm[0].u[0]);  // 00236904 movss [ecx], xmm0
    return Ret(c);  // 00236908 ret
}

// R_GetFogEnd (00236910): the fog end (0x95F698) and the far value (0x8DB104) into eax and ecx (in: EAX, ECX)
void R_GetFogEnd(X86Context& c) {
    LoadSS(c, 0, R32(0x95F698u));  // 00236910 movss xmm0, dword ptr [0x0095F698]
    W32(c.eax, c.xmm[0].u[0]);  // 00236918 movss [eax], xmm0
    LoadSS(c, 0, R32(0x8DB104u));  // 0023691C movss xmm0, dword ptr [0x008DB104]
    W32(c.ecx, c.xmm[0].u[0]);  // 00236924 movss [ecx], xmm0
    return Ret(c);  // 00236928 ret
}

// R_GetFogColorBytes (00236930): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) times 255, truncated, into ecx and
// the two pointer arguments (in: ECX)
void R_GetFogColorBytes(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00236930 movss xmm0, dword ptr [0x0083EB8C]
    LoadSS(c, 1, R32(0x8DB10Cu));  // 00236938 movss xmm1, dword ptr [0x008DB10C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00236940 mulss xmm1, xmm0
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00236944 cvttss2si eax, xmm1
    LoadSS(c, 1, R32(0x8DB110u));  // 00236948 movss xmm1, dword ptr [0x008DB110]
    W32(c.ecx, c.eax);  // 00236950 mov [ecx], eax
    c.eax = R32(c.esp + 0x4u);  // 00236952 mov eax, [esp+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00236956 mulss xmm1, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0023695A cvttss2si edx, xmm1
    LoadSS(c, 1, R32(0x8DB114u));  // 0023695E movss xmm1, dword ptr [0x008DB114]
    W32(c.eax, c.edx);  // 00236966 mov [eax], edx
    c.edx = R32(c.esp + 0x8u);  // 00236968 mov edx, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023696C mulss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00236970 cvttss2si ecx, xmm1
    W32(c.edx, c.ecx);  // 00236974 mov [edx], ecx
    return Ret(c);  // 00236976 ret
}

// R_GetFogColor (00236980): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) into eax, ecx and edx (in: EAX, ECX, EDX)
void R_GetFogColor(X86Context& c) {
    LoadSS(c, 0, R32(0x8DB10Cu));  // 00236980 movss xmm0, dword ptr [0x008DB10C]
    W32(c.eax, c.xmm[0].u[0]);  // 00236988 movss [eax], xmm0
    LoadSS(c, 0, R32(0x8DB110u));  // 0023698C movss xmm0, dword ptr [0x008DB110]
    W32(c.ecx, c.xmm[0].u[0]);  // 00236994 movss [ecx], xmm0
    LoadSS(c, 0, R32(0x8DB114u));  // 00236998 movss xmm0, dword ptr [0x008DB114]
    W32(c.edx, c.xmm[0].u[0]);  // 002369A0 movss [edx], xmm0
    return Ret(c);  // 002369A4 ret
}

// R_ClearFirstWord_248B80 (00248B80): the word at eax cleared (in: EAX)
void R_ClearFirstWord_248B80(X86Context& c) {
    W32(c.eax, 0x0u);  // 00248B80 mov dword ptr [eax], 0x00
    return Ret(c);  // 00248B86 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00045EF0) { decomp::exact::R_AddFogPass(ctx); }
DECOMP_FUNC(002363D0) { decomp::exact::R_EmptyUnused_2363D0(ctx); }
DECOMP_FUNC(002363E0) { decomp::exact::R_NoMoreSurfaces_GetName(ctx); }
DECOMP_FUNC(002363F0) { decomp::exact::R_ReturnZero_2363F0(ctx); }
DECOMP_FUNC(00236400) { decomp::exact::R_ReturnZero_236400(ctx); }
DECOMP_FUNC(00236450) { decomp::exact::R_ReturnOne_236450(ctx); }
DECOMP_FUNC(00236460) { decomp::exact::R_GetSlot38(ctx); }
DECOMP_FUNC(00236470) { decomp::exact::R_GetByte2E(ctx); }
DECOMP_FUNC(00236480) { decomp::exact::R_HasList20(ctx); }
DECOMP_FUNC(00236490) { decomp::exact::R_HasList20B(ctx); }
DECOMP_FUNC(002364A0) { decomp::exact::R_GetRecordOffset(ctx); }
DECOMP_FUNC(002364B0) { decomp::exact::R_GetMappedRecord(ctx); }
DECOMP_FUNC(002364D0) { decomp::exact::R_EmptyUnused_2364D0(ctx); }
DECOMP_FUNC(002364E0) { decomp::exact::R_EmptyUnused_2364E0(ctx); }
DECOMP_FUNC(002364F0) { decomp::exact::R_EmptyUnused_2364F0(ctx); }
DECOMP_FUNC(00236520) { decomp::exact::R_EmptyUnused_236520(ctx); }
DECOMP_FUNC(00236530) { decomp::exact::R_EmptyUnused_236530(ctx); }
DECOMP_FUNC(00236540) { decomp::exact::R_EmptyUnused_236540(ctx); }
DECOMP_FUNC(00236550) { decomp::exact::RE_EmptyStub_236550(ctx); }
DECOMP_FUNC(002365A0) { decomp::exact::R_GetShort06(ctx); }
DECOMP_FUNC(002365B0) { decomp::exact::R_GetField18(ctx); }
DECOMP_FUNC(002365C0) { decomp::exact::R_GetField24(ctx); }
DECOMP_FUNC(002365D0) { decomp::exact::R_GetField20(ctx); }
DECOMP_FUNC(00236650) { decomp::exact::R_GetByte00(ctx); }
DECOMP_FUNC(00236660) { decomp::exact::R_GetShort04(ctx); }
DECOMP_FUNC(00236670) { decomp::exact::R_GetShort02(ctx); }
DECOMP_FUNC(00236680) { decomp::exact::R_NoSurfaces_GetName(ctx); }
DECOMP_FUNC(002366A0) { decomp::exact::R_ReturnZero_2366A0(ctx); }
DECOMP_FUNC(002366B0) { decomp::exact::R_SetGlobal95F6A8(ctx); }
DECOMP_FUNC(002366C0) { decomp::exact::R_SetXModelCheckCvar(ctx); }
DECOMP_FUNC(002366D0) { decomp::exact::R_EmptyUnused_2366D0(ctx); }
DECOMP_FUNC(002366E0) { decomp::exact::R_EmptyUnused_2366E0(ctx); }
DECOMP_FUNC(002366F0) { decomp::exact::R_EmptyUnused_2366F0(ctx); }
DECOMP_FUNC(00236700) { decomp::exact::R_EmptyUnused_236700(ctx); }
DECOMP_FUNC(00236710) { decomp::exact::R_EmptyUnused_236710(ctx); }
DECOMP_FUNC(00236720) { decomp::exact::R_EmptyUnused_236720(ctx); }
DECOMP_FUNC(00236730) { decomp::exact::R_EmptyUnused_236730(ctx); }
DECOMP_FUNC(00236740) { decomp::exact::R_EmptyUnused_236740(ctx); }
DECOMP_FUNC(00236750) { decomp::exact::R_EmptyUnused_236750(ctx); }
DECOMP_FUNC(00236760) { decomp::exact::R_EmptyUnused_236760(ctx); }
DECOMP_FUNC(00236770) { decomp::exact::R_EmptyUnused_236770(ctx); }
DECOMP_FUNC(00236780) { decomp::exact::R_EmptyUnused_236780(ctx); }
DECOMP_FUNC(00236790) { decomp::exact::R_EmptyUnused_236790(ctx); }
DECOMP_FUNC(002367A0) { decomp::exact::R_EmptyUnused_2367A0(ctx); }
DECOMP_FUNC(002367B0) { decomp::exact::R_EmptyUnused_2367B0(ctx); }
DECOMP_FUNC(002367C0) { decomp::exact::R_EmptyUnused_2367C0(ctx); }
DECOMP_FUNC(002367F0) { decomp::exact::R_AddToList32(ctx); }
DECOMP_FUNC(00236820) { decomp::exact::R_EmptyUnused_236820(ctx); }
DECOMP_FUNC(00236830) { decomp::exact::R_EmptyUnused_236830(ctx); }
DECOMP_FUNC(00236840) { decomp::exact::R_EmptyUnused_236840(ctx); }
DECOMP_FUNC(00236850) { decomp::exact::R_EmptyUnused_236850(ctx); }
DECOMP_FUNC(00236860) { decomp::exact::R_SetAmbientBlue(ctx); }
DECOMP_FUNC(00236880) { decomp::exact::R_GetLightSet(ctx); }
DECOMP_FUNC(002368B0) { decomp::exact::Func_002368B0(ctx); }
DECOMP_FUNC(002368C0) { decomp::exact::R_RelocateLightSet(ctx); }
DECOMP_FUNC(002368F0) { decomp::exact::R_GetFogStart(ctx); }
DECOMP_FUNC(00236910) { decomp::exact::R_GetFogEnd(ctx); }
DECOMP_FUNC(00236930) { decomp::exact::R_GetFogColorBytes(ctx); }
DECOMP_FUNC(00236980) { decomp::exact::R_GetFogColor(ctx); }
DECOMP_FUNC(00248B80) { decomp::exact::R_ClearFirstWord_248B80(ctx); }
