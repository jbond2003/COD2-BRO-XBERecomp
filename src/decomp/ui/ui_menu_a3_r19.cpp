// ui / ui_menu, agent 3 round 19: small functions (0x30EC40, 0x30F3C0, 0x311010, 0x311040, 0x311050, 0x313320,
// 0x3135D0, 0x313AB0, 0x313B10, 0x313C40).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// UI_CallItemMethod84 (0030EC40): (ret 8) the item at index +0xC given both arguments through method 0x84 when it
// exists
void UI_CallItemMethod84(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0030EC40 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0030EC67;  // 0030EC45 jl 0x0030EC67
    c.edx = R32(c.ecx + 0x4u);  // 0030EC47 mov edx, [ecx+0x04]
    if (R32(c.edx + c.eax * 4) == 0x0u) goto loc_0030EC67;  // 0030EC4E jz 0x0030EC67
    c.ecx = c.edx;  // 0030EC50 mov ecx, edx
    c.ecx = R32(c.ecx + c.eax * 4);  // 0030EC52 mov ecx, [ecx+eax*4]
    c.eax = R32(c.esp + 0x4u);  // 0030EC55 mov eax, [esp+0x04]
    c.edx = R32(c.ecx);  // 0030EC59 mov edx, [ecx]
    Push(c, c.eax);  // 0030EC5B push eax
    c.eax = R32(c.esp + 0xCu);  // 0030EC5C mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0030EC60 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030EC67);  // 0030EC61 call [edx+0x84]
loc_0030EC67:
    return Ret(c, 0x8);  // 0030EC67 ret 0x08
}

// UI_FreeSlotAsset (0030F3C0): (eax the table, ecx the index) the slot's asset freed with 0x659F0 when set
void UI_FreeSlotAsset(X86Context& c) {
    c.eax = R32(c.eax + c.ecx * 4 + 0x4u);  // 0030F3C0 mov eax, [eax+ecx*4+0x04]
    if (c.eax != 0) {  // 0030F3C6 jz 0x0030F3CF
        Push(c, c.eax);  // 0030F3C8 push eax
        CallAt(c, 0x000659F0, 0x0030F3CE);  // 0030F3C9 call 0x000659F0
        c.ecx = Pop(c);  // 0030F3CE pop ecx
    }
    return Ret(c);  // 0030F3CF ret
}

// UI_BroadcastToSix (00311010): (eax the menu, ebx the argument) method 0x34 of the six items at +0x6C called when +8
// is set
void UI_BroadcastToSix(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 00311010 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_00311031;  // 00311015 jz 0x00311031
    Push(c, c.esi);  // 00311017 push esi
    Push(c, c.edi);  // 00311018 push edi
    c.esi = c.eax + 0x6Cu;  // 00311019 lea esi, [eax+0x6C]
    c.edi = 0x6u;  // 0031101C mov edi, 0x06
loc_00311021:
    c.ecx = R32(c.esi);  // 00311021 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00311023 mov eax, [ecx]
    Push(c, c.ebx);  // 00311025 push ebx
    CallAt(c, R32(c.eax + 0x34u), 0x00311029);  // 00311026 call [eax+0x34]
    c.esi = c.esi + 0x4u;  // 00311029 add esi, 0x04
    c.edi = c.edi - 1u;  // 0031102C dec edi
    if (c.edi != 0) goto loc_00311021;  // 0031102D jnz 0x00311021
    c.edi = Pop(c);  // 0031102F pop edi
    c.esi = Pop(c);  // 00311030 pop esi
loc_00311031:
    return Ret(c);  // 00311031 ret
}

// UI_ClearQueues (00311040): (eax the menu) +0xE4 and +0xE8 cleared
void UI_ClearQueues(X86Context& c) {
    c.ecx = 0u;  // 00311040 xor ecx, ecx
    W32(c.eax + 0xE4u, c.ecx);  // 00311042 mov [eax+0xE4], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 00311048 mov [eax+0xE8], ecx
    return Ret(c);  // 0031104E ret
}

// UI_SetFocusA (00313320): (esi the screen, al the state) +0x38 set, 0x313240 run, method 0x60 called when 0x93FCD0 is
// set and +0xA8 given its text
void UI_SetFocusA(X86Context& c) {
    W8(c.esi + 0x38u, uint8_t((c.eax & 0xFF)));  // 00313320 mov byte ptr [esi+0x38], al
    Push(c, 0x40000000u);  // 00313323 push 0x40000000
    c.eax = c.esi;  // 00313328 mov eax, esi
    CallAt(c, 0x00313240, 0x0031332F);  // 0031332A call 0x00313240
    SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0031332F mov al, byte ptr [0x0093FCD0]
    if ((c.eax & 0xFF) != 0) {  // 00313336 jz 0x00313341
        c.edx = R32(c.esi);  // 00313338 mov edx, [esi]
        Push(c, 0x0u);  // 0031333A push 0x00
        c.ecx = c.esi;  // 0031333C mov ecx, esi
        CallAt(c, R32(c.edx + 0x60u), 0x00313341);  // 0031333E call [edx+0x60]
    }
    c.ecx = R32(c.esi + 0xA8u);  // 00313341 mov ecx, [esi+0xA8]
    c.eax = R32(c.ecx);  // 00313347 mov eax, [ecx]
    Push(c, 0x82BCD4u);  // 00313349 push 0x82BCD4
    CallAt(c, R32(c.eax + 0x6Cu), 0x00313351);  // 0031334E call [eax+0x6C]
    return Ret(c);  // 00313351 ret
}

// UI_SetFocusB (003135D0): (esi the screen, al the state) +0x38 set, 0x3134E0 run, method 0x60 called when 0x93FCD0 is
// set and +0x124 given its text
void UI_SetFocusB(X86Context& c) {
    W8(c.esi + 0x38u, uint8_t((c.eax & 0xFF)));  // 003135D0 mov byte ptr [esi+0x38], al
    Push(c, 0x40000000u);  // 003135D3 push 0x40000000
    c.eax = c.esi;  // 003135D8 mov eax, esi
    CallAt(c, 0x003134E0, 0x003135DF);  // 003135DA call 0x003134E0
    SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 003135DF mov al, byte ptr [0x0093FCD0]
    if ((c.eax & 0xFF) != 0) {  // 003135E6 jz 0x003135F1
        c.edx = R32(c.esi);  // 003135E8 mov edx, [esi]
        Push(c, 0x0u);  // 003135EA push 0x00
        c.ecx = c.esi;  // 003135EC mov ecx, esi
        CallAt(c, R32(c.edx + 0x60u), 0x003135F1);  // 003135EE call [edx+0x60]
    }
    c.ecx = R32(c.esi + 0x124u);  // 003135F1 mov ecx, [esi+0x124]
    c.eax = R32(c.ecx);  // 003135F7 mov eax, [ecx]
    Push(c, 0x82BCD4u);  // 003135F9 push 0x82BCD4
    CallAt(c, R32(c.eax + 0x6Cu), 0x00313601);  // 003135FE call [eax+0x6C]
    return Ret(c);  // 00313601 ret
}

// UI_StartSignIn (00313AB0): (ecx the screen) the current menu's +0x94, +0x5C and +0x4C set and the owner sent a
// message
void UI_StartSignIn(X86Context& c) {
    c.edx = R32(c.ecx + 0x38u);  // 00313AB0 mov edx, [ecx+0x38]
    c.eax = 0u;  // 00313AB3 xor eax, eax
    if (c.edx == c.eax) goto loc_00313B01;  // 00313AB7 jz 0x00313B01
    if (uint32_t(R8(c.ecx + 0x44u)) != (c.eax & 0xFF)) goto loc_00313B01;  // 00313ABC jnz 0x00313B01
    c.edx = R32(0x95F8F8u);  // 00313ABE mov edx, [0x0095F8F8]
    c.edx = R32(c.edx + 0x4u);  // 00313AC4 mov edx, [edx+0x04]
    c.edx = R32(c.edx + 0x3Cu);  // 00313AC7 mov edx, [edx+0x3C]
    W8(c.edx + 0x94u, uint8_t((c.eax & 0xFF)));  // 00313ACA mov byte ptr [edx+0x94], al
    c.edx = R32(0x95F8F8u);  // 00313AD0 mov edx, [0x0095F8F8]
    c.edx = R32(c.edx + 0x4u);  // 00313AD6 mov edx, [edx+0x04]
    c.edx = R32(c.edx + 0x3Cu);  // 00313AD9 mov edx, [edx+0x3C]
    W32(c.edx + 0x5Cu, c.eax);  // 00313ADC mov [edx+0x5C], eax
    c.eax = R32(0x95F8F8u);  // 00313ADF mov eax, [0x0095F8F8]
    c.edx = R32(c.eax + 0x4u);  // 00313AE4 mov edx, [eax+0x04]
    c.eax = R32(c.edx + 0x3Cu);  // 00313AE7 mov eax, [edx+0x3C]
    W32(c.eax + 0x4Cu, 0x1u);  // 00313AEA mov dword ptr [eax+0x4C], 0x01
    c.ecx = R32(c.ecx + 0x8u);  // 00313AF1 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00313AF4 mov edx, [ecx]
    W32(c.esp + 0x4u, 0xFu);  // 00313AF6 mov dword ptr [esp+0x04], 0x0F
    return Jump(c, R32(c.edx + 0xCu));  // 00313AFE jmp [edx+0x0C]
loc_00313B01:
    return Ret(c, 0x4);  // 00313B01 ret 0x04
}

// UI_HandleSignInChoice (00313B10): (ret 4) the choice stored at +0x3C and the owner sent a message by a jump table
void UI_HandleSignInChoice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x38u);  // 00313B10 mov eax, [ecx+0x38]
    c.edx = 0u;  // 00313B13 xor edx, edx
    if (c.eax == c.edx) goto loc_00313B4B;  // 00313B17 jz 0x00313B4B
    if (uint32_t(R8(c.ecx + 0x44u)) != (c.edx & 0xFF)) goto loc_00313B4B;  // 00313B1C jnz 0x00313B4B
    c.eax = R32(c.esp + 0x4u);  // 00313B1E mov eax, [esp+0x04]
    ua = c.eax; ub = 0x4u;
    W32(c.ecx + 0x3Cu, c.eax);  // 00313B25 mov [ecx+0x3C], eax
    if (ua > ub) goto loc_00313B4B;  // 00313B28 jnbe 0x00313B4B
    switch (R32(c.eax * 4 + 0x313BA8u)) {  // 00313B2A jmp [eax*4+0x313BA8]
    case 0x313B31u: goto loc_00313B31;
    case 0x313B41u: goto loc_00313B41;
    case 0x313B4Eu: goto loc_00313B4E;
    case 0x313B5Eu: goto loc_00313B5E;
    case 0x313B7Fu: goto loc_00313B7F;
    default: return Jump(c, R32(c.eax * 4 + 0x313BA8u));
    }
loc_00313B31:
    c.ecx = R32(c.ecx + 0x8u);  // 00313B31 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 00313B34 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x2u);  // 00313B36 mov dword ptr [esp+0x04], 0x02
    return Jump(c, R32(c.eax + 0xCu));  // 00313B3E jmp [eax+0x0C]
loc_00313B41:
    c.eax = 0x82C51Cu;  // 00313B41 mov eax, 0x82C51C
    CallAt(c, 0x002B1EB0, 0x00313B4B);  // 00313B46 call 0x002B1EB0
loc_00313B4B:
    return Ret(c, 0x4);  // 00313B4B ret 0x04
loc_00313B4E:
    c.ecx = R32(c.ecx + 0x8u);  // 00313B4E mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00313B51 mov edx, [ecx]
    W32(c.esp + 0x4u, 0x3u);  // 00313B53 mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.edx + 0xCu));  // 00313B5B jmp [edx+0x0C]
loc_00313B5E:
    c.eax = R32(0x95F8F8u);  // 00313B5E mov eax, [0x0095F8F8]
    c.eax = R32(c.eax + 0x4u);  // 00313B63 mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x20u);  // 00313B66 mov eax, [eax+0x20]
    W32(c.eax + 0x80u, c.edx);  // 00313B69 mov [eax+0x80], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00313B6F mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00313B72 mov edx, [ecx]
    W32(c.esp + 0x4u, 0x8u);  // 00313B74 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.edx + 0xCu));  // 00313B7C jmp [edx+0x0C]
loc_00313B7F:
    if (uint32_t(R8(0x95E7F8u)) == (c.edx & 0xFF)) goto loc_00313B4B;  // 00313B85 jz 0x00313B4B
    c.eax = R32(0x95F8F8u);  // 00313B87 mov eax, [0x0095F8F8]
    c.eax = R32(c.eax + 0x4u);  // 00313B8C mov eax, [eax+0x04]
    c.eax = R32(c.eax + 0x48u);  // 00313B8F mov eax, [eax+0x48]
    W32(c.eax + 0x40u, c.edx);  // 00313B92 mov [eax+0x40], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00313B95 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00313B98 mov edx, [ecx]
    W32(c.esp + 0x4u, 0x12u);  // 00313B9A mov dword ptr [esp+0x04], 0x12
    return Jump(c, R32(c.edx + 0xCu));  // 00313BA2 jmp [edx+0x0C]
}

// UI_HandleScroll (00313C40): (ecx the item) method 0x5C or 0x58 called by the input bytes and the +0x22 index
void UI_HandleScroll(X86Context& c) {
    c.eax = 0u;  // 00313C40 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00313C42 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00313C45 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00313C7C;  // 00313C4A jz 0x00313C7C
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x22u)));  // 00313C4C mov ax, word ptr [ecx+0x22]
    if ((c.eax & 0xFFFF) == 0x2u) goto loc_00313C62;  // 00313C54 jz 0x00313C62
    if ((c.eax & 0xFFFF) == 0x3u) goto loc_00313C62;  // 00313C5A jz 0x00313C62
    if ((c.eax & 0xFFFF) != 0x6u) goto loc_00313C7C;  // 00313C60 jnz 0x00313C7C
loc_00313C62:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 00313C62 mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x20u) {  // 00313C67 jnz 0x00313C71
        c.edx = R32(c.ecx);  // 00313C69 mov edx, [ecx]
        Push(c, 0x0u);  // 00313C6B push 0x00
        CallAt(c, R32(c.edx + 0x5Cu), 0x00313C70);  // 00313C6D call [edx+0x5C]
        return Ret(c);  // 00313C70 ret
    }
    if ((c.eax & 0xFF) != 0x10u) goto loc_00313C7C;  // 00313C73 jnz 0x00313C7C
    c.eax = R32(c.ecx);  // 00313C75 mov eax, [ecx]
    Push(c, 0x0u);  // 00313C77 push 0x00
    CallAt(c, R32(c.eax + 0x58u), 0x00313C7C);  // 00313C79 call [eax+0x58]
loc_00313C7C:
    return Ret(c);  // 00313C7C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030EC40) { decomp::UI_CallItemMethod84(ctx); }
DECOMP_FUNC(0030F3C0) { decomp::UI_FreeSlotAsset(ctx); }
DECOMP_FUNC(00311010) { decomp::UI_BroadcastToSix(ctx); }
DECOMP_FUNC(00311040) { decomp::UI_ClearQueues(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// UI_QueuePush (00311050): (eax the menu, edx the value) pushed on one of two queues by the flags
static void UI_QueuePush(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.edx == 0) goto loc_00311073;  // 00311052 jz 0x00311073
    if (c.edx == 0x1u) goto loc_00311073;  // 00311057 jz 0x00311073
    c.ecx = R32(c.eax + 0xE8u);  // 00311059 mov ecx, [eax+0xE8]
    c.ecx = c.ecx + 1u;  // 0031105F inc ecx
    ua = c.ecx; ub = 0xCu;
    W32(c.eax + 0xE8u, c.ecx);  // 00311063 mov [eax+0xE8], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_0031108C;  // 00311069 jnle 0x0031108C
    W32(c.eax + c.ecx * 4 + 0xACu, c.edx);  // 0031106B mov [eax+ecx*4+0xAC], edx
    return Ret(c);  // 00311072 ret
loc_00311073:
    c.ecx = R32(c.eax + 0xE4u);  // 00311073 mov ecx, [eax+0xE4]
    c.ecx = c.ecx + 1u;  // 00311079 inc ecx
    ua = c.ecx; ub = 0x3u;
    W32(c.eax + 0xE4u, c.ecx);  // 0031107D mov [eax+0xE4], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_0031108C;  // 00311083 jnle 0x0031108C
    W32(c.eax + c.ecx * 4 + 0xA0u, c.edx);  // 00311085 mov [eax+ecx*4+0xA0], edx
loc_0031108C:
    return Ret(c);  // 0031108C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00311050) { decomp::exact::UI_QueuePush(ctx); }
DECOMP_FUNC(00313320) { decomp::UI_SetFocusA(ctx); }
DECOMP_FUNC(003135D0) { decomp::UI_SetFocusB(ctx); }
DECOMP_FUNC(00313AB0) { decomp::UI_StartSignIn(ctx); }
DECOMP_FUNC(00313B10) { decomp::UI_HandleSignInChoice(ctx); }
DECOMP_FUNC(00313C40) { decomp::UI_HandleScroll(ctx); }
