// script / g_script, agent 3 round 17: small functions (0x30D290, 0x30E780, 0x30E790, 0x30E7B0, 0x30E800, 0x30E810,
// 0x30E820, 0x30E830, 0x30E870, 0x30E890, 0x30E8E0, 0x30E8F0, 0x30E930, 0x30E980, 0x30E990, 0x30E9B0, 0x30E9C0,
// 0x30F130).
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

// UI_SetListButtonPressed (0030D290): (eax the button, ecx the list) select (+0x95, +0x61 set) or back (+0x96 set,
// +0x61 clear)
void UI_SetListButtonPressed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0030D290 sub eax, 0x00
    if (ua != ub) {  // 0030D293 jz 0x0030D2A4
        c.eax = c.eax - 1u;  // 0030D295 dec eax
        if (c.eax != 0) goto loc_0030D2AF;  // 0030D296 jnz 0x0030D2AF
        SetLow8(c.eax, 0x1u);  // 0030D298 mov al, 0x01
        W8(c.ecx + 0x95u, uint8_t((c.eax & 0xFF)));  // 0030D29A mov byte ptr [ecx+0x95], al
        W8(c.ecx + 0x61u, uint8_t((c.eax & 0xFF)));  // 0030D2A0 mov byte ptr [ecx+0x61], al
        return Ret(c);  // 0030D2A3 ret
    }
    W8(c.ecx + 0x96u, uint8_t(0x1u));  // 0030D2A4 mov byte ptr [ecx+0x96], 0x01
    W8(c.ecx + 0x61u, uint8_t(0x0u));  // 0030D2AB mov byte ptr [ecx+0x61], 0x00
loc_0030D2AF:
    return Ret(c);  // 0030D2AF ret
}

// Scr_NoOp_30E780 (0030E780): an empty function (ret)
void Scr_NoOp_30E780(X86Context& c) {
    return Ret(c);  // 0030E780 ret
}

// UI_PickByZero (0030E790): (the pair; ret 4) the pair's first or second word as its +4 is zero
void UI_PickByZero(X86Context& c) {
    uint32_t ua = 0;
    c.eax = 0u;  // 0030E790 xor eax, eax
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.esp + 0x4u);  // 0030E794 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 0030E798 mov edx, [ecx+0x04]
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 0030E79B setz al
    c.eax = R32(c.edx + c.eax * 4);  // 0030E79E mov eax, [edx+eax*4]
    return Ret(c, 0x4);  // 0030E7A1 ret 0x04
}

// UI_GetActiveMenu1C (0030E7B0): the word +0x1C of the menu at 0x95F900
void UI_GetActiveMenu1C(X86Context& c) {
    c.eax = R32(0x95F900u);  // 0030E7B0 mov eax, [0x0095F900]
    c.eax = R32(c.eax + 0x1Cu);  // 0030E7B5 mov eax, [eax+0x1C]
    return Ret(c);  // 0030E7B8 ret
}

// UI_SetFlag45 (0030E800): (eax the item, cl the value) +0x45 set
void UI_SetFlag45(X86Context& c) {
    W8(c.eax + 0x45u, uint8_t((c.ecx & 0xFF)));  // 0030E800 mov byte ptr [eax+0x45], cl
    return Ret(c);  // 0030E803 ret
}

// Scr_NoOp_30E810 (0030E810): an empty function (ret)
void Scr_NoOp_30E810(X86Context& c) {
    return Ret(c);  // 0030E810 ret
}

// UI_ClearRect16 (0030E820): (eax) 16 bytes cleared
void UI_ClearRect16(X86Context& c) {
    c.ecx = 0u;  // 0030E820 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0030E822 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0030E824 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0030E827 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0030E82A mov [eax+0x0C], ecx
    return Ret(c);  // 0030E82D ret
}

// Scr_NoOp_30E830 (0030E830): an empty function (ret)
void Scr_NoOp_30E830(X86Context& c) {
    return Ret(c);  // 0030E830 ret
}

// UI_IsFadeDone (0030E870): (eax the item) 1 when its fade (+0x40) is past the bound, else 0
void UI_IsFadeDone(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x40u));  // 0030E870 movss xmm0, dword ptr [eax+0x40]
    if (c.xmm[0].f[0] >= F(0x83EAFCu)) {  // 0030E87C jb 0x0030E884
        c.eax = 0x1u;  // 0030E87E mov eax, 0x01
        return Ret(c);  // 0030E883 ret
    }
    c.eax = 0u;  // 0030E884 xor eax, eax
    return Ret(c);  // 0030E886 ret
}

// Scr_NoOp_30E890 (0030E890): an empty function (ret)
void Scr_NoOp_30E890(X86Context& c) {
    return Ret(c);  // 0030E890 ret
}

// UI_ResetFade (0030E8E0): (eax the item) +0x45 and +0x40 cleared
void UI_ResetFade(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 0030E8E0 xorps xmm0, xmm0
    W8(c.eax + 0x45u, uint8_t(0x0u));  // 0030E8E3 mov byte ptr [eax+0x45], 0x00
    W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 0030E8E7 movss [eax+0x40], xmm0
    return Ret(c);  // 0030E8EC ret
}

// UI_ResetItem (0030E8F0): (eax the item) its fields cleared
void UI_ResetItem(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 0030E8F0 xorps xmm0, xmm0
    c.ecx = 0u;  // 0030E8F3 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0030E8F5 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0030E8F7 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0030E8FA mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0030E8FD mov [eax+0x0C], ecx
    W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 0030E900 movss [eax+0x3C], xmm0
    W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 0030E905 movss [eax+0x40], xmm0
    W8(c.eax + 0x44u, uint8_t((c.ecx & 0xFF)));  // 0030E90A mov byte ptr [eax+0x44], cl
    W32(c.eax + 0x30u, c.ecx);  // 0030E90D mov [eax+0x30], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0030E910 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0030E913 mov [eax+0x14], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0030E916 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 0030E919 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 0030E91C mov [eax+0x2C], ecx
    W8(c.eax + 0x45u, uint8_t((c.ecx & 0xFF)));  // 0030E91F mov byte ptr [eax+0x45], cl
    W32(c.eax + 0x1Cu, c.ecx);  // 0030E922 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 0030E925 mov [eax+0x20], ecx
    return Ret(c);  // 0030E928 ret
}

// UI_ClearFocus (0030E930): 0x95F478 and 0x95F47C cleared
void UI_ClearFocus(X86Context& c) {
    c.eax = 0u;  // 0030E930 xor eax, eax
    W32(0x95F47Cu, c.eax);  // 0030E932 mov [0x0095F47C], eax
    W32(0x95F478u, c.eax);  // 0030E937 mov [0x0095F478], eax
    return Ret(c);  // 0030E93C ret
}

// UI_GetPage00 (0030E980): the current page table's first word
void UI_GetPage00(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E980 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E985 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx);  // 0030E988 mov eax, [ecx]
    return Ret(c);  // 0030E98A ret
}

// Scr_NoOp_30E990 (0030E990): an empty function (ret)
void Scr_NoOp_30E990(X86Context& c) {
    return Ret(c);  // 0030E990 ret
}

// UI_SetItemValue (0030E9B0): (eax the item, ecx the index, xmm0 the value) +0x24 + index*4 set
void UI_SetItemValue(X86Context& c) {
    W32(c.eax + c.ecx * 4 + 0x24u, c.xmm[0].u[0]);  // 0030E9B0 movss [eax+ecx*4+0x24], xmm0
    return Ret(c);  // 0030E9B6 ret
}

// UI_GetItemSlot (0030E9C0): (eax the item, ecx the index) the address +0x10 + index*4
void UI_GetItemSlot(X86Context& c) {
    c.eax = c.eax + c.ecx * 4 + 0x10u;  // 0030E9C0 lea eax, [eax+ecx*4+0x10]
    return Ret(c);  // 0030E9C4 ret
}

// UI_GetListEntry (0030F130): (ecx the list, eax the index) the entry when in range, else 0
void UI_GetListEntry(X86Context& c) {
    if (c.eax == 0x7u) goto loc_0030F13F;  // 0030F133 jz 0x0030F13F
    if (c.eax == 0x8u) goto loc_0030F13F;  // 0030F138 jz 0x0030F13F
    c.eax = R32(c.ecx + c.eax * 4 + 0x4u);  // 0030F13A mov eax, [ecx+eax*4+0x04]
    return Ret(c);  // 0030F13E ret
loc_0030F13F:
    c.eax = 0u;  // 0030F13F xor eax, eax
    return Ret(c);  // 0030F141 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030D290) { decomp::UI_SetListButtonPressed(ctx); }
DECOMP_FUNC(0030E780) { decomp::Scr_NoOp_30E780(ctx); }
DECOMP_FUNC(0030E790) { decomp::UI_PickByZero(ctx); }
DECOMP_FUNC(0030E7B0) { decomp::UI_GetActiveMenu1C(ctx); }
DECOMP_FUNC(0030E800) { decomp::UI_SetFlag45(ctx); }
DECOMP_FUNC(0030E810) { decomp::Scr_NoOp_30E810(ctx); }
DECOMP_FUNC(0030E820) { decomp::UI_ClearRect16(ctx); }
DECOMP_FUNC(0030E830) { decomp::Scr_NoOp_30E830(ctx); }
DECOMP_FUNC(0030E870) { decomp::UI_IsFadeDone(ctx); }
DECOMP_FUNC(0030E890) { decomp::Scr_NoOp_30E890(ctx); }
DECOMP_FUNC(0030E8E0) { decomp::UI_ResetFade(ctx); }
DECOMP_FUNC(0030E8F0) { decomp::UI_ResetItem(ctx); }
DECOMP_FUNC(0030E930) { decomp::UI_ClearFocus(ctx); }
DECOMP_FUNC(0030E980) { decomp::UI_GetPage00(ctx); }
DECOMP_FUNC(0030E990) { decomp::Scr_NoOp_30E990(ctx); }
DECOMP_FUNC(0030E9B0) { decomp::UI_SetItemValue(ctx); }
DECOMP_FUNC(0030E9C0) { decomp::UI_GetItemSlot(ctx); }
DECOMP_FUNC(0030F130) { decomp::UI_GetListEntry(ctx); }
