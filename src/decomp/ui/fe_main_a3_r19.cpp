// ui / fe_main, agent 3 round 19: small functions (0x30C0D0, 0x30C110, 0x30CEB0, 0x30CEF0, 0x30CF20, 0x30CF50,
// 0x30D2F0, 0x30D350, 0x30D380, 0x30D3A0, 0x30DC50, 0x30DC90, 0x30DD10, 0x30DDB0, 0x30DDE0, 0x30E010, 0x30E050,
// 0x30F6B0, 0x310180, 0x3101B0, 0x310730, 0x3107F0, 0x310AC0, 0x310B00, 0x310B20, 0x312600, 0x312610, 0x312790,
// 0x312800, 0x312840, 0x312960, 0x3129A0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r19(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r19(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FE_FreeScreenAssets (0030C0D0): (esi the screen) 0x64660 called and the +0x64, +0x5C and +0x60 assets freed; +0x60
// cleared
void FE_FreeScreenAssets(X86Context& c) {
    CallAt(c, 0x00064660, 0x0030C0D5);  // 0030C0D0 call 0x00064660
    c.eax = R32(c.esi + 0x64u);  // 0030C0D5 mov eax, [esi+0x64]
    if (c.eax != 0) {  // 0030C0DA jz 0x0030C0E5
        Push(c, c.eax);  // 0030C0DC push eax
        CallAt(c, 0x00063630, 0x0030C0E2);  // 0030C0DD call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030C0E2 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x5Cu);  // 0030C0E5 mov eax, [esi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0030C106;  // 0030C0EB jz 0x0030C106
    Push(c, c.eax);  // 0030C0ED push eax
    CallAt(c, 0x000CAC90, 0x0030C0F3);  // 0030C0EE call 0x000CAC90
    c.eax = R32(c.esi + 0x60u);  // 0030C0F3 mov eax, [esi+0x60]
    c.esp = c.esp + 0x4u;  // 0030C0F6 add esp, 0x04
    if (c.eax == 0) goto loc_0030C106;  // 0030C0FB jz 0x0030C106
    Push(c, c.eax);  // 0030C0FD push eax
    CallAt(c, 0x000939B0, 0x0030C103);  // 0030C0FE call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030C103 add esp, 0x04
loc_0030C106:
    W32(c.esi + 0x60u, 0x0u);  // 0030C106 mov dword ptr [esi+0x60], 0x00
    return Ret(c);  // 0030C10D ret
}

// FE_PopScreen1 (0030C110): (eax the screen) its owner's (+8) method 0xC called with 1
void FE_PopScreen1(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 0030C110 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0030C113 mov edx, [ecx]
    Push(c, 0x1u);  // 0030C115 push 0x01
    CallAt(c, R32(c.edx + 0xCu), 0x0030C11A);  // 0030C117 call [edx+0x0C]
    return Ret(c);  // 0030C11A ret
}

// FE_ResumeCurrentMenu (0030CEB0): the active screen's (0x95F8FC) menu +0x44 cleared and its method 0x40 called;
// returns 0
void FE_ResumeCurrentMenu(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030CEB0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CEB5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 0030CEB8 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x0u);  // 0030CEBB mov dword ptr [edx+0x44], 0x00
    c.eax = R32(0x95F8FCu);  // 0030CEC2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CEC7 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 0030CECA mov ecx, [ecx+0x1C]
    c.edx = R32(c.ecx);  // 0030CECD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x40u), 0x0030CED2);  // 0030CECF call [edx+0x40]
    SetLow8(c.eax, 0u);  // 0030CED2 xor al, al
    return Ret(c);  // 0030CED4 ret
}

// FE_ResumeCurrentMenu2 (0030CEF0): the second copy: the active screen's (0x95F8FC) menu +0x44 cleared and its method
// 0x40 called; returns 0
void FE_ResumeCurrentMenu2(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030CEF0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CEF5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 0030CEF8 mov edx, [ecx+0x1C]
    W32(c.edx + 0x44u, 0x0u);  // 0030CEFB mov dword ptr [edx+0x44], 0x00
    c.eax = R32(0x95F8FCu);  // 0030CF02 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CF07 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 0030CF0A mov ecx, [ecx+0x1C]
    c.edx = R32(c.ecx);  // 0030CF0D mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x40u), 0x0030CF12);  // 0030CF0F call [edx+0x40]
    SetLow8(c.eax, 0u);  // 0030CF12 xor al, al
    return Ret(c);  // 0030CF14 ret
}

// FE_IsControllerReady (0030CF20): 1 when 0xD1B40 reports the controller absent or not ready, 0 otherwise
void FE_IsControllerReady(X86Context& c) {
    c.eax = c.esp - 0x20u;  // 0030CF20 lea eax, [esp-0x20]
    c.esp = c.esp - 0x20u;  // 0030CF24 sub esp, 0x20
    Push(c, c.eax);  // 0030CF27 push eax
    CallAt(c, 0x000D1B40, 0x0030CF2D);  // 0030CF28 call 0x000D1B40
    c.esp = c.esp + 0x4u;  // 0030CF2D add esp, 0x04
    if (c.eax == 0xFFFFFFFEu) goto loc_0030CF47;  // 0030CF33 jz 0x0030CF47
    if (c.eax == 0) {  // 0030CF37 jnz 0x0030CF41
        c.eax = R32(c.esp + 0x18u);  // 0030CF39 mov eax, [esp+0x18]
        if (c.eax == 0) goto loc_0030CF47;  // 0030CF3F jz 0x0030CF47
    }
    c.eax = 0u;  // 0030CF41 xor eax, eax
    c.esp = c.esp + 0x20u;  // 0030CF43 add esp, 0x20
    return Ret(c);  // 0030CF46 ret
loc_0030CF47:
    c.eax = 0x1u;  // 0030CF47 mov eax, 0x01
    c.esp = c.esp + 0x20u;  // 0030CF4C add esp, 0x20
    return Ret(c);  // 0030CF4F ret
}

// FE_ClearScreenFlag52 (0030CF50): (ret 4) 0xD0C90 called with 8 and the screen's +0x52 byte cleared; returns 1
void FE_ClearScreenFlag52(X86Context& c) {
    Push(c, 0x8u);  // 0030CF50 push 0x08
    CallAt(c, 0x000D0C90, 0x0030CF57);  // 0030CF52 call 0x000D0C90
    c.eax = R32(c.esp + 0x8u);  // 0030CF57 mov eax, [esp+0x08]
    W8(c.eax + 0x52u, uint8_t(0x0u));  // 0030CF5B mov byte ptr [eax+0x52], 0x00
    c.esp = c.esp + 0x4u;  // 0030CF5F add esp, 0x04
    SetLow8(c.eax, 0x1u);  // 0030CF62 mov al, 0x01
    return Ret(c, 0x4);  // 0030CF64 ret 0x04
}

// FE_MenuConfirm (0030D2F0): the menu manager sent 0, 1 or 2 by the current menu's +0x4C and +0x5C state; returns 1
void FE_MenuConfirm(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030D2F0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0030D2F6 mov eax, [ecx+0x04]
    c.edx = R32(c.eax + 0x3Cu);  // 0030D2F9 mov edx, [eax+0x3C]
    c.eax = R32(c.edx + 0x4Cu);  // 0030D2FC mov eax, [edx+0x4C]
    if (c.eax == 0x1u) goto loc_0030D331;  // 0030D302 jz 0x0030D331
    if (c.eax == 0x3u) goto loc_0030D331;  // 0030D307 jz 0x0030D331
    W8(0x95F91Au, uint8_t(0x0u));  // 0030D309 mov byte ptr [0x0095F91A], 0x00
    c.eax = R32(c.ecx + 0x4u);  // 0030D310 mov eax, [ecx+0x04]
    c.edx = R32(c.eax + 0x3Cu);  // 0030D313 mov edx, [eax+0x3C]
    c.eax = R32(c.edx + 0x5Cu);  // 0030D316 mov eax, [edx+0x5C]
    if (c.eax != 0) {  // 0030D31B jz 0x0030D327
        c.eax = R32(c.ecx);  // 0030D31D mov eax, [ecx]
        Push(c, 0x1u);  // 0030D31F push 0x01
        CallAt(c, R32(c.eax + 0xCu), 0x0030D324);  // 0030D321 call [eax+0x0C]
        SetLow8(c.eax, 0x1u);  // 0030D324 mov al, 0x01
        return Ret(c);  // 0030D326 ret
    }
    c.edx = R32(c.ecx);  // 0030D327 mov edx, [ecx]
    Push(c, 0x2u);  // 0030D329 push 0x02
    CallAt(c, R32(c.edx + 0xCu), 0x0030D32E);  // 0030D32B call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D32E mov al, 0x01
    return Ret(c);  // 0030D330 ret
loc_0030D331:
    W8(0x95F91Au, uint8_t(0x0u));  // 0030D331 mov byte ptr [0x0095F91A], 0x00
    c.eax = R32(c.ecx);  // 0030D338 mov eax, [ecx]
    Push(c, 0x0u);  // 0030D33A push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x0030D33F);  // 0030D33C call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D33F mov al, 0x01
    return Ret(c);  // 0030D341 ret
}

// FE_IsControllerReady2 (0030D350): the second copy: 1 when 0xD1B40 reports the controller absent or not ready, 0
// otherwise
void FE_IsControllerReady2(X86Context& c) {
    c.eax = c.esp - 0x20u;  // 0030D350 lea eax, [esp-0x20]
    c.esp = c.esp - 0x20u;  // 0030D354 sub esp, 0x20
    Push(c, c.eax);  // 0030D357 push eax
    CallAt(c, 0x000D1B40, 0x0030D35D);  // 0030D358 call 0x000D1B40
    c.esp = c.esp + 0x4u;  // 0030D35D add esp, 0x04
    if (c.eax == 0xFFFFFFFEu) goto loc_0030D377;  // 0030D363 jz 0x0030D377
    if (c.eax == 0) {  // 0030D367 jnz 0x0030D371
        c.eax = R32(c.esp + 0x18u);  // 0030D369 mov eax, [esp+0x18]
        if (c.eax == 0) goto loc_0030D377;  // 0030D36F jz 0x0030D377
    }
    c.eax = 0u;  // 0030D371 xor eax, eax
    c.esp = c.esp + 0x20u;  // 0030D373 add esp, 0x20
    return Ret(c);  // 0030D376 ret
loc_0030D377:
    c.eax = 0x1u;  // 0030D377 mov eax, 0x01
    c.esp = c.esp + 0x20u;  // 0030D37C add esp, 0x20
    return Ret(c);  // 0030D37F ret
}

// FE_ClearScreenFlag61 (0030D380): (ret 4) 0xD0C90 called with 8 and the screen's +0x61 byte cleared; returns 1
void FE_ClearScreenFlag61(X86Context& c) {
    Push(c, 0x8u);  // 0030D380 push 0x08
    CallAt(c, 0x000D0C90, 0x0030D387);  // 0030D382 call 0x000D0C90
    c.eax = R32(c.esp + 0x8u);  // 0030D387 mov eax, [esp+0x08]
    W8(c.eax + 0x61u, uint8_t(0x0u));  // 0030D38B mov byte ptr [eax+0x61], 0x00
    c.esp = c.esp + 0x4u;  // 0030D38F add esp, 0x04
    SetLow8(c.eax, 0x1u);  // 0030D392 mov al, 0x01
    return Ret(c, 0x4);  // 0030D394 ret 0x04
}

// FE_SetPromptText (0030D3A0): (eax the screen) its +0x40 text item given one of two strings by +0x4C and the +0x22
// index
void FE_SetPromptText(X86Context& c) {
    c.ecx = R32(c.eax + 0x4Cu);  // 0030D3A0 mov ecx, [eax+0x4C]
    if (c.ecx == 0) {  // 0030D3A5 jnz 0x0030D3B7
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x22u)))));  // 0030D3A7 movsx ecx, word ptr [eax+0x22]
        c.ecx = c.ecx + 0x9u;  // 0030D3AB add ecx, 0x09
        c.ecx = c.ecx + c.ecx * 2;  // 0030D3AE lea ecx, [ecx+ecx*2]
        if (uint32_t(R8(c.eax + c.ecx * 4)) != 0x1u) goto loc_0030D3C7;  // 0030D3B5 jnz 0x0030D3C7
    }
    c.eax = R32(c.eax + 0x40u);  // 0030D3B7 mov eax, [eax+0x40]
    c.edx = R32(c.eax);  // 0030D3BA mov edx, [eax]
    Push(c, 0x82C37Cu);  // 0030D3BC push 0x82C37C
    c.ecx = c.eax;  // 0030D3C1 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030D3C6);  // 0030D3C3 call [edx+0x6C]
    return Ret(c);  // 0030D3C6 ret
loc_0030D3C7:
    c.eax = R32(c.eax + 0x40u);  // 0030D3C7 mov eax, [eax+0x40]
    c.edx = R32(c.eax);  // 0030D3CA mov edx, [eax]
    Push(c, 0x82B10Cu);  // 0030D3CC push 0x82B10C
    c.ecx = c.eax;  // 0030D3D1 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030D3D6);  // 0030D3D3 call [edx+0x6C]
    return Ret(c);  // 0030D3D6 ret
}

// FE_FreeScreenAssets2 (0030DC50): (esi the screen) 0x64660 called and the +0x7C, +0x74 and +0x78 assets freed; +0x78
// cleared
void FE_FreeScreenAssets2(X86Context& c) {
    CallAt(c, 0x00064660, 0x0030DC55);  // 0030DC50 call 0x00064660
    c.eax = R32(c.esi + 0x7Cu);  // 0030DC55 mov eax, [esi+0x7C]
    if (c.eax != 0) {  // 0030DC5A jz 0x0030DC65
        Push(c, c.eax);  // 0030DC5C push eax
        CallAt(c, 0x00063630, 0x0030DC62);  // 0030DC5D call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030DC62 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x74u);  // 0030DC65 mov eax, [esi+0x74]
    if (c.eax == 0xFFFFFFFFu) goto loc_0030DC86;  // 0030DC6B jz 0x0030DC86
    Push(c, c.eax);  // 0030DC6D push eax
    CallAt(c, 0x000CAC90, 0x0030DC73);  // 0030DC6E call 0x000CAC90
    c.eax = R32(c.esi + 0x78u);  // 0030DC73 mov eax, [esi+0x78]
    c.esp = c.esp + 0x4u;  // 0030DC76 add esp, 0x04
    if (c.eax == 0) goto loc_0030DC86;  // 0030DC7B jz 0x0030DC86
    Push(c, c.eax);  // 0030DC7D push eax
    CallAt(c, 0x000939B0, 0x0030DC83);  // 0030DC7E call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030DC83 add esp, 0x04
loc_0030DC86:
    W32(c.esi + 0x78u, 0x0u);  // 0030DC86 mov dword ptr [esi+0x78], 0x00
    return Ret(c);  // 0030DC8D ret
}

// FE_PopScreen8 (0030DC90): (eax the screen) its owner's (+8) method 0xC called with 8
void FE_PopScreen8(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 0030DC90 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0030DC93 mov edx, [ecx]
    Push(c, 0x8u);  // 0030DC95 push 0x08
    CallAt(c, R32(c.edx + 0xCu), 0x0030DC9A);  // 0030DC97 call [edx+0x0C]
    return Ret(c);  // 0030DC9A ret
}

// FE_PopScreen1b (0030DD10): (eax the screen) its owner's (+8) method 0xC called with 1
void FE_PopScreen1b(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 0030DD10 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0030DD13 mov edx, [ecx]
    Push(c, 0x1u);  // 0030DD15 push 0x01
    CallAt(c, R32(c.edx + 0xCu), 0x0030DD1A);  // 0030DD17 call [edx+0x0C]
    return Ret(c);  // 0030DD1A ret
}

// FE_ResetItemAlphas (0030DDB0): (esi the screen) its +0x44 item set to alpha 1 and +0x48, +0x4C to 0; +0x3C cleared
void FE_ResetItemAlphas(X86Context& c) {
    c.ecx = R32(c.esi + 0x44u);  // 0030DDB0 mov ecx, [esi+0x44]
    c.eax = R32(c.ecx);  // 0030DDB3 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0030DDB5 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030DDBD);  // 0030DDBA call [eax+0x7C]
    c.ecx = R32(c.esi + 0x48u);  // 0030DDBD mov ecx, [esi+0x48]
    c.edx = R32(c.ecx);  // 0030DDC0 mov edx, [ecx]
    Push(c, 0x0u);  // 0030DDC2 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030DDC7);  // 0030DDC4 call [edx+0x7C]
    c.ecx = R32(c.esi + 0x4Cu);  // 0030DDC7 mov ecx, [esi+0x4C]
    c.eax = R32(c.ecx);  // 0030DDCA mov eax, [ecx]
    Push(c, 0x0u);  // 0030DDCC push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030DDD1);  // 0030DDCE call [eax+0x7C]
    W32(c.esi + 0x3Cu, 0x0u);  // 0030DDD1 mov dword ptr [esi+0x3C], 0x00
    return Ret(c);  // 0030DDD8 ret
}

// FE_SetFocusState (0030DDE0): (esi the screen, al the state) +0x38 set, method 0x60 called when 0x93FCD0 is set, and
// the +0x58 item given its text
void FE_SetFocusState(X86Context& c) {
    W8(c.esi + 0x38u, uint8_t((c.eax & 0xFF)));  // 0030DDE0 mov byte ptr [esi+0x38], al
    SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0030DDE3 mov al, byte ptr [0x0093FCD0]
    if ((c.eax & 0xFF) != 0) {  // 0030DDEA jz 0x0030DDF5
        c.edx = R32(c.esi);  // 0030DDEC mov edx, [esi]
        Push(c, 0x0u);  // 0030DDEE push 0x00
        c.ecx = c.esi;  // 0030DDF0 mov ecx, esi
        CallAt(c, R32(c.edx + 0x60u), 0x0030DDF5);  // 0030DDF2 call [edx+0x60]
    }
    c.ecx = R32(c.esi + 0x58u);  // 0030DDF5 mov ecx, [esi+0x58]
    c.eax = R32(c.ecx);  // 0030DDF8 mov eax, [ecx]
    Push(c, 0x82BCD4u);  // 0030DDFA push 0x82BCD4
    CallAt(c, R32(c.eax + 0x6Cu), 0x0030DE02);  // 0030DDFF call [eax+0x6C]
    return Ret(c);  // 0030DE02 ret
}

// FE_MenuSend3b (0030E010): the second copy: the menu manager (0x95F8F8) method 0xC called with 3; returns 1
void FE_MenuSend3b(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030E010 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030E016 mov eax, [ecx]
    Push(c, 0x3u);  // 0030E018 push 0x03
    CallAt(c, R32(c.eax + 0xCu), 0x0030E01D);  // 0030E01A call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030E01D mov al, 0x01
    return Ret(c);  // 0030E01F ret
}

// FE_HandleChoice (0030E050): (ret 4) choice 0 sends the owner 3; another choice is stored at +0x50 and 0x30DFD0 run
void FE_HandleChoice(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030E050 mov eax, [esp+0x04]
    if (c.eax == 0x2u) {  // 0030E057 jnz 0x0030E069
        c.ecx = R32(c.ecx + 0x8u);  // 0030E059 mov ecx, [ecx+0x08]
        c.eax = R32(c.ecx);  // 0030E05C mov eax, [ecx]
        W32(c.esp + 0x4u, 0x3u);  // 0030E05E mov dword ptr [esp+0x04], 0x03
        return Jump(c, R32(c.eax + 0xCu));  // 0030E066 jmp [eax+0x0C]
    }
    if (c.eax == 0x1u) {  // 0030E06C jnz 0x0030E07A
        Push(c, c.esi);  // 0030E06E push esi
        c.esi = c.ecx;  // 0030E06F mov esi, ecx
        W8(c.ecx + 0x50u, uint8_t((c.eax & 0xFF)));  // 0030E071 mov byte ptr [ecx+0x50], al
        CallAt(c, 0x0030DFD0, 0x0030E079);  // 0030E074 call 0x0030DFD0
        c.esi = Pop(c);  // 0030E079 pop esi
    }
    return Ret(c, 0x4);  // 0030E07A ret 0x04
}

// FE_StartFade (0030F6B0): (ret 8) the fade target and mode stored, +0x90 and +0x88 set from the time and method 0x7C
// called with the alpha
void FE_StartFade(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 0030F6B0 mov al, byte ptr [esp+0x08]
    ua = (c.eax & 0xFF);
    c.edx = R32(c.esp + 0x4u);  // 0030F6B6 mov edx, [esp+0x04]
    W8(c.ecx + 0x94u, uint8_t(0x1u));  // 0030F6BA mov byte ptr [ecx+0x94], 0x01
    W8(c.ecx + 0x95u, uint8_t((c.eax & 0xFF)));  // 0030F6C1 mov byte ptr [ecx+0x95], al
    W32(c.ecx + 0x84u, c.edx);  // 0030F6C7 mov [ecx+0x84], edx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0030F6CD cvtsi2ss xmm0, edx
    if (ua == 0) {  // 0030F6D1 jnz 0x0030F6D6
        c.xmm[0] = X86Xmm{};  // 0030F6D3 xorps xmm0, xmm0
    }
    ua = (c.eax & 0xFF);
    W32(c.ecx + 0x90u, c.xmm[0].u[0]);  // 0030F6D8 movss [ecx+0x90], xmm0
    W32(c.ecx + 0x88u, 0x0u);  // 0030F6E0 mov dword ptr [ecx+0x88], 0x00
    if (ua != 0) {  // 0030F6EA jz 0x0030F6F0
        c.eax = 0u;  // 0030F6EC xor eax, eax
        goto loc_0030F705;  // 0030F6EE jmp 0x0030F705
    }
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0030F6F0 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.ecx + 0x6Cu);  // 0030F6F4 divss xmm1, [ecx+0x6C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB20u));  // 0030F6F9 addss xmm1, [0x0083EB20]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0030F701 cvttss2si eax, xmm1
loc_0030F705:
    LoadSS(c, 1, R32(c.ecx + 0x30u));  // 0030F705 movss xmm1, dword ptr [ecx+0x30]
    c.edx = R32(c.ecx + 0x2Cu);  // 0030F70A mov edx, [ecx+0x2C]
    Push(c, c.ecx);  // 0030F70D push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0030F70E addss xmm1, xmm0
    W32(c.ecx + 0x8Cu, c.eax);  // 0030F712 mov [ecx+0x8C], eax
    c.eax = R32(c.ecx);  // 0030F718 mov eax, [ecx]
    W32(c.esp, c.xmm[1].u[0]);  // 0030F71A movss [esp], xmm1
    Push(c, c.edx);  // 0030F71F push edx
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030F723);  // 0030F720 call [eax+0x7C]
    return Ret(c, 0x8);  // 0030F723 ret 0x08
}

// FE_RoundUpScaled (00310180): xmm0 scaled and rounded up to an int when the fraction is above the threshold
void FE_RoundUpScaled(X86Context& c) {
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC70u));  // 00310180 mulss xmm0, [0x0083EC70]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00310188 cvttss2si eax, xmm0
    c.ecx = c.eax + 0x1u;  // 0031018C lea ecx, [eax+0x01]
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0031018F cvtsi2ss xmm1, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00310193 subss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00310197 movss xmm0, dword ptr [0x0083EB4C]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_003101AF;  // 003101A2 jbe 0x003101AF
    if (!(c.xmm[1].f[0] > F(0x83EC6Cu))) goto loc_003101AF;  // 003101AB jbe 0x003101AF
    c.eax = c.ecx;  // 003101AD mov eax, ecx
loc_003101AF:
    return Ret(c);  // 003101AF ret
}

// FE_IsDivisible (003101B0): 1 when xmm0 divided by the argument is a whole number
void FE_IsDivisible(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 003101B0 divss xmm0, [esp+0x04]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003101B6 cvttss2si eax, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 003101BA cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a3_r19(c.xmm[1].f[0], c.xmm[0].f[0]));  // 003101C1 lahf
    if (!EvenParity_a3_r19(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003101C5 jp 0x003101CD
        c.eax = 0x1u;  // 003101C7 mov eax, 0x01
        return Ret(c);  // 003101CC ret
    }
    c.eax = 0u;  // 003101CD xor eax, eax
    return Ret(c);  // 003101CF ret
}

// FE_LerpRect (00310730): (eax the panel) the four corners' x and y lerped toward the targets
void FE_LerpRect(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x40u));  // 00310730 movss xmm1, dword ptr [eax+0x40]
    LoadSS(c, 4, R32(c.eax + 0x44u));  // 00310735 movss xmm4, dword ptr [eax+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0031073A subss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0031073E mulss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00310742 addss xmm1, xmm0
    W32(c.eax + 0x40u, c.xmm[1].u[0]);  // 00310746 movss [eax+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0031074B movss xmm1, dword ptr [esp+0x04]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00310751 subss xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00310755 mulss xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00310759 addss xmm4, xmm1
    W32(c.eax + 0x44u, c.xmm[4].u[0]);  // 0031075D movss [eax+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00310762 movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00310767 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0031076B mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0031076F addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00310773 movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x58u));  // 00310778 movss xmm4, dword ptr [eax+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0031077D subss xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00310781 mulss xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00310785 addss xmm4, xmm1
    W32(c.eax + 0x58u, c.xmm[4].u[0]);  // 00310789 movss [eax+0x58], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 0031078E movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00310793 subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00310797 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0031079B addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 0031079F movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x6Cu));  // 003107A4 movss xmm4, dword ptr [eax+0x6C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 003107A9 subss xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 003107AD mulss xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 003107B1 addss xmm4, xmm1
    W32(c.eax + 0x6Cu, c.xmm[4].u[0]);  // 003107B5 movss [eax+0x6C], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003107BA movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003107BF subss xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 003107C3 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 003107C7 addss xmm4, xmm0
    LoadSS(c, 0, R32(c.eax + 0x80u));  // 003107CB movss xmm0, dword ptr [eax+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 003107D3 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003107D7 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 003107DB addss xmm0, xmm1
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003107DF movss [eax+0x7C], xmm4
    W32(c.eax + 0x80u, c.xmm[0].u[0]);  // 003107E4 movss [eax+0x80], xmm0
    return Ret(c, 0x4);  // 003107EC ret 0x04
}

// FE_DrawPanelQuad (003107F0): (ret 0x10) 0x5DFB0 called with the panel's +0x40 corners and three arguments
void FE_DrawPanelQuad(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 003107F0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 003107F4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 003107F8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 003107FC push eax
    c.eax = R32(c.esp + 0x8u);  // 003107FD mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00310801 push ecx
    Push(c, c.edx);  // 00310802 push edx
    c.eax = c.eax + 0x40u;  // 00310803 add eax, 0x40
    Push(c, c.eax);  // 00310806 push eax
    CallAt(c, 0x0005DFB0, 0x0031080C);  // 00310807 call 0x0005DFB0
    c.esp = c.esp + 0x10u;  // 0031080C add esp, 0x10
    return Ret(c, 0x10);  // 0031080F ret 0x10
}

// FE_CommitCorners (00310AC0): (eax the panel) the +0x40.. target corners copied to the current ones
void FE_CommitCorners(X86Context& c) {
    c.ecx = R32(c.eax + 0x40u);  // 00310AC0 mov ecx, [eax+0x40]
    c.edx = R32(c.eax + 0x44u);  // 00310AC3 mov edx, [eax+0x44]
    W32(c.eax, c.ecx);  // 00310AC6 mov [eax], ecx
    c.ecx = R32(c.eax + 0x54u);  // 00310AC8 mov ecx, [eax+0x54]
    W32(c.eax + 0x4u, c.edx);  // 00310ACB mov [eax+0x04], edx
    c.edx = R32(c.eax + 0x58u);  // 00310ACE mov edx, [eax+0x58]
    W32(c.eax + 0xCu, c.ecx);  // 00310AD1 mov [eax+0x0C], ecx
    c.ecx = R32(c.eax + 0x68u);  // 00310AD4 mov ecx, [eax+0x68]
    W32(c.eax + 0x10u, c.edx);  // 00310AD7 mov [eax+0x10], edx
    c.edx = R32(c.eax + 0x6Cu);  // 00310ADA mov edx, [eax+0x6C]
    W32(c.eax + 0x18u, c.ecx);  // 00310ADD mov [eax+0x18], ecx
    c.ecx = R32(c.eax + 0x7Cu);  // 00310AE0 mov ecx, [eax+0x7C]
    W32(c.eax + 0x1Cu, c.edx);  // 00310AE3 mov [eax+0x1C], edx
    c.edx = R32(c.eax + 0x80u);  // 00310AE6 mov edx, [eax+0x80]
    W32(c.eax + 0x24u, c.ecx);  // 00310AEC mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.edx);  // 00310AEF mov [eax+0x28], edx
    return Ret(c);  // 00310AF2 ret
}

// FE_SetCornerAlpha (00310B00): (eax the panel) xmm0 stored at +0x30..+0x3C
void FE_SetCornerAlpha(X86Context& c) {
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 00310B00 movss [eax+0x30], xmm0
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 00310B05 movss [eax+0x34], xmm0
    W32(c.eax + 0x38u, c.xmm[0].u[0]);  // 00310B0A movss [eax+0x38], xmm0
    W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 00310B0F movss [eax+0x3C], xmm0
    return Ret(c);  // 00310B14 ret
}

// FE_CopyQuad (00310B20): (eax the source, ecx the destination) four 12-byte corners copied
void FE_CopyQuad(X86Context& c) {
    Push(c, c.esi);  // 00310B20 push esi
    Push(c, c.edi);  // 00310B21 push edi
    c.edx = c.eax;  // 00310B22 mov edx, eax
    c.edi = R32(c.edx);  // 00310B24 mov edi, [edx]
    c.esi = c.ecx;  // 00310B26 mov esi, ecx
    W32(c.esi, c.edi);  // 00310B28 mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 00310B2A mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 00310B2D mov [esi+0x04], edi
    c.edx = R32(c.edx + 0x8u);  // 00310B30 mov edx, [edx+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00310B33 mov [esi+0x08], edx
    c.edx = c.eax + 0xCu;  // 00310B36 lea edx, [eax+0x0C]
    c.edi = R32(c.edx);  // 00310B39 mov edi, [edx]
    c.esi = c.ecx + 0xCu;  // 00310B3B lea esi, [ecx+0x0C]
    W32(c.esi, c.edi);  // 00310B3E mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 00310B40 mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 00310B43 mov [esi+0x04], edi
    c.edx = R32(c.edx + 0x8u);  // 00310B46 mov edx, [edx+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00310B49 mov [esi+0x08], edx
    c.edx = c.eax + 0x18u;  // 00310B4C lea edx, [eax+0x18]
    c.edi = R32(c.edx);  // 00310B4F mov edi, [edx]
    c.esi = c.ecx + 0x18u;  // 00310B51 lea esi, [ecx+0x18]
    W32(c.esi, c.edi);  // 00310B54 mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 00310B56 mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 00310B59 mov [esi+0x04], edi
    c.edx = R32(c.edx + 0x8u);  // 00310B5C mov edx, [edx+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00310B5F mov [esi+0x08], edx
    c.eax = c.eax + 0x24u;  // 00310B62 add eax, 0x24
    c.edx = R32(c.eax);  // 00310B65 mov edx, [eax]
    c.ecx = c.ecx + 0x24u;  // 00310B67 add ecx, 0x24
    W32(c.ecx, c.edx);  // 00310B6A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00310B6C mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00310B6F mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00310B72 mov eax, [eax+0x08]
    c.edi = Pop(c);  // 00310B75 pop edi
    W32(c.ecx + 0x8u, c.eax);  // 00310B76 mov [ecx+0x08], eax
    c.esi = Pop(c);  // 00310B79 pop esi
    return Ret(c);  // 00310B7A ret
}

// FE_JumpTo30C300 (00312600): a jump to 0x30C300
void FE_JumpTo30C300(X86Context& c) {
    return Jump(c, 0x0030C300);  // 00312600 jmp 0x0030C300
}

// FE_MenuSend0c (00312610): the menu manager (0x95F8F8) method 0xC called with 0; returns 1
void FE_MenuSend0c(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 00312610 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 00312616 mov eax, [ecx]
    Push(c, 0x0u);  // 00312618 push 0x00
    CallAt(c, R32(c.eax + 0xCu), 0x0031261D);  // 0031261A call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0031261D mov al, 0x01
    return Ret(c);  // 0031261F ret
}

// FE_ProfileSelect (00312790): (ret 4) the owner sent 1 or the selection handled by the 0x95F900 count and the +0x4C
// state
void FE_ProfileSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F900u);  // 00312790 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00312795 push esi
    c.esi = R32(c.eax + 0xCu);  // 00312796 mov esi, [eax+0x0C]
    c.edx = 0u;  // 00312799 xor edx, edx
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0031279D pop esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003127FB;  // 0031279E jnl 0x003127FB
    W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 003127A0 mov byte ptr [0x0095F91A], dl
    if (uint32_t(R8(c.ecx + 0x94u)) != (c.edx & 0xFF)) {  // 003127AC jz 0x003127BE
        c.ecx = R32(c.ecx + 0x8u);  // 003127AE mov ecx, [ecx+0x08]
        c.edx = R32(c.ecx);  // 003127B1 mov edx, [ecx]
        W32(c.esp + 0x4u, 0x1u);  // 003127B3 mov dword ptr [esp+0x04], 0x01
        return Jump(c, R32(c.edx + 0xCu));  // 003127BB jmp [edx+0x0C]
    }
    c.eax = R32(c.ecx + 0x4Cu);  // 003127BE mov eax, [ecx+0x4C]
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0x44u, c.edx);  // 003127C3 mov [ecx+0x44], edx
    if (ua == ub) goto loc_003127D9;  // 003127C6 jz 0x003127D9
    if (c.eax == 0x2u) goto loc_003127D9;  // 003127CB jz 0x003127D9
    c.ecx = R32(c.ecx + 0x8u);  // 003127CD mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 003127D0 mov eax, [ecx]
    W32(c.esp + 0x4u, c.edx);  // 003127D2 mov [esp+0x04], edx
    return Jump(c, R32(c.eax + 0xCu));  // 003127D6 jmp [eax+0x0C]
loc_003127D9:
    ua = R32(c.ecx + 0x5Cu); ub = c.edx;
    c.ecx = R32(c.ecx + 0x8u);  // 003127DC mov ecx, [ecx+0x08]
    if (ua != ub) {  // 003127DF jz 0x003127EE
        c.edx = R32(c.ecx);  // 003127E1 mov edx, [ecx]
        W32(c.esp + 0x4u, 0x1u);  // 003127E3 mov dword ptr [esp+0x04], 0x01
        return Jump(c, R32(c.edx + 0xCu));  // 003127EB jmp [edx+0x0C]
    }
    c.eax = R32(c.ecx);  // 003127EE mov eax, [ecx]
    W32(c.esp + 0x4u, 0x2u);  // 003127F0 mov dword ptr [esp+0x04], 0x02
    return Jump(c, R32(c.eax + 0xCu));  // 003127F8 jmp [eax+0x0C]
loc_003127FB:
    return Ret(c, 0x4);  // 003127FB ret 0x04
}

// FE_ResumeAfterProfile (00312800): 0x312690 run, the current menu's +0x48 cleared and its method 0x40 called; returns
// 0
void FE_ResumeAfterProfile(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 00312800 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00312805 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 00312808 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 00312809 mov esi, [ecx+0x3C]
    CallAt(c, 0x00312690, 0x00312811);  // 0031280C call 0x00312690
    c.edx = R32(0x95F8F8u);  // 00312811 mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 00312817 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0031281A mov ecx, [eax+0x3C]
    W32(c.ecx + 0x48u, 0x0u);  // 0031281D mov dword ptr [ecx+0x48], 0x00
    c.edx = R32(0x95F8F8u);  // 00312824 mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0031282A mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0031282D mov ecx, [eax+0x3C]
    c.edx = R32(c.ecx);  // 00312830 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x40u), 0x00312835);  // 00312832 call [edx+0x40]
    SetLow8(c.eax, 0u);  // 00312835 xor al, al
    c.esi = Pop(c);  // 00312837 pop esi
    return Ret(c);  // 00312838 ret
}

// FE_JumpTo30C300b (00312840): a second jump to 0x30C300
void FE_JumpTo30C300b(X86Context& c) {
    return Jump(c, 0x0030C300);  // 00312840 jmp 0x0030C300
}

// FE_HandleScroll4 (00312960): (ecx the item) method 0x5C, 0x58, 0x50 or 0x54 called by the input bytes
void FE_HandleScroll4(X86Context& c) {
    c.eax = 0u;  // 00312960 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00312962 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00312965 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0031299E;  // 0031296A jz 0x0031299E
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 0031296C mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x20u) {  // 00312971 jnz 0x0031297B
        c.edx = R32(c.ecx);  // 00312973 mov edx, [ecx]
        Push(c, 0x0u);  // 00312975 push 0x00
        CallAt(c, R32(c.edx + 0x5Cu), 0x0031297A);  // 00312977 call [edx+0x5C]
        return Ret(c);  // 0031297A ret
    }
    if ((c.eax & 0xFF) == 0x10u) {  // 0031297D jnz 0x00312987
        c.eax = R32(c.ecx);  // 0031297F mov eax, [ecx]
        Push(c, 0x0u);  // 00312981 push 0x00
        CallAt(c, R32(c.eax + 0x58u), 0x00312986);  // 00312983 call [eax+0x58]
        return Ret(c);  // 00312986 ret
    }
    if ((c.eax & 0xFF) == 0x4u) {  // 00312989 jnz 0x00312993
        c.edx = R32(c.ecx);  // 0031298B mov edx, [ecx]
        Push(c, 0x0u);  // 0031298D push 0x00
        CallAt(c, R32(c.edx + 0x50u), 0x00312992);  // 0031298F call [edx+0x50]
        return Ret(c);  // 00312992 ret
    }
    if ((c.eax & 0xFF) != 0x8u) goto loc_0031299E;  // 00312995 jnz 0x0031299E
    c.eax = R32(c.ecx);  // 00312997 mov eax, [ecx]
    Push(c, 0x0u);  // 00312999 push 0x00
    CallAt(c, R32(c.eax + 0x54u), 0x0031299E);  // 0031299B call [eax+0x54]
loc_0031299E:
    return Ret(c);  // 0031299E ret
}

// FE_SubmitOrBack (003129A0): (eax the screen) the owner sent 2, or the +0x48 value saved in the menu and the owner
// sent 0x11
void FE_SubmitOrBack(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x4Cu)));  // 003129A0 mov cl, byte ptr [eax+0x4C]
    if ((c.ecx & 0xFF) != 0) {  // 003129A5 jz 0x003129B4
        c.eax = R32(c.eax + 0x8u);  // 003129A7 mov eax, [eax+0x08]
        c.edx = R32(c.eax);  // 003129AA mov edx, [eax]
        Push(c, 0x2u);  // 003129AC push 0x02
        c.ecx = c.eax;  // 003129AE mov ecx, eax
        CallAt(c, R32(c.edx + 0xCu), 0x003129B3);  // 003129B0 call [edx+0x0C]
        return Ret(c);  // 003129B3 ret
    }
    c.ecx = R32(0x95F8F8u);  // 003129B4 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 003129BA mov edx, [ecx+0x04]
    c.ecx = R32(c.edx + 0x44u);  // 003129BD mov ecx, [edx+0x44]
    c.edx = R32(c.eax + 0x48u);  // 003129C0 mov edx, [eax+0x48]
    W32(c.ecx + 0x1ACu, c.edx);  // 003129C3 mov [ecx+0x1AC], edx
    c.eax = R32(c.eax + 0x8u);  // 003129C9 mov eax, [eax+0x08]
    c.edx = R32(c.eax);  // 003129CC mov edx, [eax]
    Push(c, 0x11u);  // 003129CE push 0x11
    c.ecx = c.eax;  // 003129D0 mov ecx, eax
    CallAt(c, R32(c.edx + 0xCu), 0x003129D5);  // 003129D2 call [edx+0x0C]
    return Ret(c);  // 003129D5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030C0D0) { decomp::FE_FreeScreenAssets(ctx); }
DECOMP_FUNC(0030C110) { decomp::FE_PopScreen1(ctx); }
DECOMP_FUNC(0030CEB0) { decomp::FE_ResumeCurrentMenu(ctx); }
DECOMP_FUNC(0030CEF0) { decomp::FE_ResumeCurrentMenu2(ctx); }
DECOMP_FUNC(0030CF20) { decomp::FE_IsControllerReady(ctx); }
DECOMP_FUNC(0030CF50) { decomp::FE_ClearScreenFlag52(ctx); }
DECOMP_FUNC(0030D2F0) { decomp::FE_MenuConfirm(ctx); }
DECOMP_FUNC(0030D350) { decomp::FE_IsControllerReady2(ctx); }
DECOMP_FUNC(0030D380) { decomp::FE_ClearScreenFlag61(ctx); }
DECOMP_FUNC(0030D3A0) { decomp::FE_SetPromptText(ctx); }
DECOMP_FUNC(0030DC50) { decomp::FE_FreeScreenAssets2(ctx); }
DECOMP_FUNC(0030DC90) { decomp::FE_PopScreen8(ctx); }
DECOMP_FUNC(0030DD10) { decomp::FE_PopScreen1b(ctx); }
DECOMP_FUNC(0030DDB0) { decomp::FE_ResetItemAlphas(ctx); }
DECOMP_FUNC(0030DDE0) { decomp::FE_SetFocusState(ctx); }
DECOMP_FUNC(0030E010) { decomp::FE_MenuSend3b(ctx); }
DECOMP_FUNC(0030E050) { decomp::FE_HandleChoice(ctx); }
DECOMP_FUNC(0030F6B0) { decomp::FE_StartFade(ctx); }
DECOMP_FUNC(00310180) { decomp::FE_RoundUpScaled(ctx); }
DECOMP_FUNC(003101B0) { decomp::FE_IsDivisible(ctx); }
DECOMP_FUNC(00310730) { decomp::FE_LerpRect(ctx); }
DECOMP_FUNC(003107F0) { decomp::FE_DrawPanelQuad(ctx); }
DECOMP_FUNC(00310AC0) { decomp::FE_CommitCorners(ctx); }
DECOMP_FUNC(00310B00) { decomp::FE_SetCornerAlpha(ctx); }
DECOMP_FUNC(00310B20) { decomp::FE_CopyQuad(ctx); }
DECOMP_FUNC(00312600) { decomp::FE_JumpTo30C300(ctx); }
DECOMP_FUNC(00312610) { decomp::FE_MenuSend0c(ctx); }
DECOMP_FUNC(00312790) { decomp::FE_ProfileSelect(ctx); }
DECOMP_FUNC(00312800) { decomp::FE_ResumeAfterProfile(ctx); }
DECOMP_FUNC(00312840) { decomp::FE_JumpTo30C300b(ctx); }
DECOMP_FUNC(00312960) { decomp::FE_HandleScroll4(ctx); }
DECOMP_FUNC(003129A0) { decomp::FE_SubmitOrBack(ctx); }
