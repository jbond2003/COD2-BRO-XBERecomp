// ui / fe_main, agent 3 round 17: small functions (0x30C060, 0x30C120, 0x30C190, 0x30C200, 0x30C210, 0x30CE80,
// 0x30CE90, 0x30D1D0, 0x30DAF0, 0x30DB50, 0x30DBB0, 0x30DCA0, 0x30DCB0, 0x30DD20, 0x30DD30, 0x30DD60, 0x30DDA0,
// 0x30DE10, 0x30E020, 0x30E030, 0x30FC90, 0x30FDF0).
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

// UI_GetPage4C (0030C060): the front end's current page table (0x95F8F8 +4) word +0x4C
void UI_GetPage4C(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030C060 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030C065 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x4Cu);  // 0030C068 mov eax, [ecx+0x4C]
    return Ret(c);  // 0030C06B ret
}

// UI_GetPage48 (0030C120): the current page table's word +0x48
void UI_GetPage48(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030C120 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030C125 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x48u);  // 0030C128 mov eax, [ecx+0x48]
    return Ret(c);  // 0030C12B ret
}

// UI_NoOp_30C190 (0030C190): an empty function (ret)
void UI_NoOp_30C190(X86Context& c) {
    return Ret(c);  // 0030C190 ret
}

// UI_NoOp_30C200 (0030C200): an empty function (ret)
void UI_NoOp_30C200(X86Context& c) {
    return Ret(c);  // 0030C200 ret
}

// UI_NoOp_30C210 (0030C210): an empty function (ret)
void UI_NoOp_30C210(X86Context& c) {
    return Ret(c);  // 0030C210 ret
}

// UI_GetMenu1C (0030CE80): the menu table (0x95F8FC +4) word +0x1C
void UI_GetMenu1C(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030CE80 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CE85 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x1Cu);  // 0030CE88 mov eax, [ecx+0x1C]
    return Ret(c);  // 0030CE8B ret
}

// UI_SetButtonPressed (0030CE90): (eax the button, ecx the menu) select (+0x84, +0x52 set) or back (+0x85 set, +0x52
// clear)
void UI_SetButtonPressed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0030CE90 sub eax, 0x00
    if (ua != ub) {  // 0030CE93 jz 0x0030CEA4
        c.eax = c.eax - 1u;  // 0030CE95 dec eax
        if (c.eax != 0) goto loc_0030CEAF;  // 0030CE96 jnz 0x0030CEAF
        SetLow8(c.eax, 0x1u);  // 0030CE98 mov al, 0x01
        W8(c.ecx + 0x84u, uint8_t((c.eax & 0xFF)));  // 0030CE9A mov byte ptr [ecx+0x84], al
        W8(c.ecx + 0x52u, uint8_t((c.eax & 0xFF)));  // 0030CEA0 mov byte ptr [ecx+0x52], al
        return Ret(c);  // 0030CEA3 ret
    }
    W8(c.ecx + 0x85u, uint8_t(0x1u));  // 0030CEA4 mov byte ptr [ecx+0x85], 0x01
    W8(c.ecx + 0x52u, uint8_t(0x0u));  // 0030CEAB mov byte ptr [ecx+0x52], 0x00
loc_0030CEAF:
    return Ret(c);  // 0030CEAF ret
}

// UI_GetPage3C (0030D1D0): the current page table's word +0x3C
void UI_GetPage3C(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030D1D0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030D1D5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0030D1D8 mov eax, [ecx+0x3C]
    return Ret(c);  // 0030D1DB ret
}

// UI_GetPage30 (0030DAF0): the current page table's word +0x30
void UI_GetPage30(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DAF0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DAF5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x30u);  // 0030DAF8 mov eax, [ecx+0x30]
    return Ret(c);  // 0030DAFB ret
}

// UI_GetPage2C (0030DB50): the current page table's word +0x2C
void UI_GetPage2C(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DB50 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DB55 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x2Cu);  // 0030DB58 mov eax, [ecx+0x2C]
    return Ret(c);  // 0030DB5B ret
}

// UI_GetPage28 (0030DBB0): the current page table's word +0x28
void UI_GetPage28(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DBB0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DBB5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x28u);  // 0030DBB8 mov eax, [ecx+0x28]
    return Ret(c);  // 0030DBBB ret
}

// UI_GetPage24 (0030DCA0): the current page table's word +0x24
void UI_GetPage24(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DCA0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DCA5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x24u);  // 0030DCA8 mov eax, [ecx+0x24]
    return Ret(c);  // 0030DCAB ret
}

// UI_NoOp_30DCB0 (0030DCB0): an empty function (ret)
void UI_NoOp_30DCB0(X86Context& c) {
    return Ret(c);  // 0030DCB0 ret
}

// UI_GetPage20 (0030DD20): the current page table's word +0x20
void UI_GetPage20(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DD20 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DD25 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x20u);  // 0030DD28 mov eax, [ecx+0x20]
    return Ret(c);  // 0030DD2B ret
}

// UI_GetMissionPage (0030DD30): (ecx the table, eax the index) the 0x48-byte entry's +0x44 by the mission flag 0x8DCE54
void UI_GetMissionPage(X86Context& c) {
    SetLow8(c.edx, uint32_t(R8(0x8DCE54u)));  // 0030DD30 mov dl, byte ptr [0x008DCE54]
    if ((c.edx & 0xFF) != 0) {  // 0030DD38 jz 0x0030DD42
        c.eax = c.eax + c.eax * 8;  // 0030DD3A lea eax, [eax+eax*8]
        c.eax = R32(c.ecx + c.eax * 8 + 0x44u);  // 0030DD3D mov eax, [ecx+eax*8+0x44]
        return Ret(c);  // 0030DD41 ret
    }
    if (int32_t(R32(0x8DCE44u)) <= int32_t(c.eax)) {  // 0030DD48 jnle 0x0030DD4D
        c.eax = 0u;  // 0030DD4A xor eax, eax
        return Ret(c);  // 0030DD4C ret
    }
    c.edx = c.eax + c.eax * 8;  // 0030DD4D lea edx, [eax+eax*8]
    c.eax = R32(c.ecx + c.edx * 8 + 0x44u);  // 0030DD50 mov eax, [ecx+edx*8+0x44]
    return Ret(c);  // 0030DD54 ret
}

// UI_ClearRect (0030DD60): (ecx the record) its words cleared
void UI_ClearRect(X86Context& c) {
    c.eax = c.ecx;  // 0030DD60 mov eax, ecx
    c.ecx = 0u;  // 0030DD62 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0030DD64 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 0030DD66 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0030DD69 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0030DD6C mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0030DD6F mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0030DD72 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 0030DD75 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 0030DD78 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 0030DD7B mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0030DD7E mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 0030DD81 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 0030DD84 mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 0030DD87 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 0030DD8A mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 0030DD8D mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 0030DD90 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 0030DD93 mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 0030DD96 mov [eax+0x44], ecx
    return Ret(c);  // 0030DD99 ret
}

// UI_GetMenu14 (0030DDA0): the menu table's word +0x14
void UI_GetMenu14(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030DDA0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030DDA5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x14u);  // 0030DDA8 mov eax, [ecx+0x14]
    return Ret(c);  // 0030DDAB ret
}

// UI_GetMenu10 (0030DE10): the menu table's word +0x10
void UI_GetMenu10(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030DE10 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030DE15 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x10u);  // 0030DE18 mov eax, [ecx+0x10]
    return Ret(c);  // 0030DE1B ret
}

// UI_GetPage18 (0030E020): the current page table's word +0x18
void UI_GetPage18(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E020 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E025 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x18u);  // 0030E028 mov eax, [ecx+0x18]
    return Ret(c);  // 0030E02B ret
}

// UI_PageSignal3 (0030E030): the page (0x95F8F8)'s +0xC called with 3
void UI_PageSignal3(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030E030 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030E036 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x3u);  // 0030E038 mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.eax + 0xCu));  // 0030E040 jmp [eax+0x0C]
}

// UI_ColorForSet (0030FC90): (eax a flag) 0 when set, else 0xE0FFFF00
void UI_ColorForSet(X86Context& c) {
    c.eax = 0u;  // 0030FC90 xor eax, eax
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 0030FC94 setnz al
    c.eax = c.eax - 1u;  // 0030FC97 dec eax
    c.eax = c.eax & 0xE0FFFF00u;  // 0030FC98 and eax, 0xE0FFFF00
    return Ret(c);  // 0030FC9D ret
}

// UI_IsMenuOpen (0030FDF0): whether 0x95F916 is set
void UI_IsMenuOpen(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0030FDF0 mov al, byte ptr [0x0095F916]
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 0030FDF7 setnz al
    return Ret(c);  // 0030FDFA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030C060) { decomp::UI_GetPage4C(ctx); }
DECOMP_FUNC(0030C120) { decomp::UI_GetPage48(ctx); }
DECOMP_FUNC(0030C190) { decomp::UI_NoOp_30C190(ctx); }
DECOMP_FUNC(0030C200) { decomp::UI_NoOp_30C200(ctx); }
DECOMP_FUNC(0030C210) { decomp::UI_NoOp_30C210(ctx); }
DECOMP_FUNC(0030CE80) { decomp::UI_GetMenu1C(ctx); }
DECOMP_FUNC(0030CE90) { decomp::UI_SetButtonPressed(ctx); }
DECOMP_FUNC(0030D1D0) { decomp::UI_GetPage3C(ctx); }
DECOMP_FUNC(0030DAF0) { decomp::UI_GetPage30(ctx); }
DECOMP_FUNC(0030DB50) { decomp::UI_GetPage2C(ctx); }
DECOMP_FUNC(0030DBB0) { decomp::UI_GetPage28(ctx); }
DECOMP_FUNC(0030DCA0) { decomp::UI_GetPage24(ctx); }
DECOMP_FUNC(0030DCB0) { decomp::UI_NoOp_30DCB0(ctx); }
DECOMP_FUNC(0030DD20) { decomp::UI_GetPage20(ctx); }
DECOMP_FUNC(0030DD30) { decomp::UI_GetMissionPage(ctx); }
DECOMP_FUNC(0030DD60) { decomp::UI_ClearRect(ctx); }
DECOMP_FUNC(0030DDA0) { decomp::UI_GetMenu14(ctx); }
DECOMP_FUNC(0030DE10) { decomp::UI_GetMenu10(ctx); }
DECOMP_FUNC(0030E020) { decomp::UI_GetPage18(ctx); }
DECOMP_FUNC(0030E030) { decomp::UI_PageSignal3(ctx); }
DECOMP_FUNC(0030FC90) { decomp::UI_ColorForSet(ctx); }
DECOMP_FUNC(0030FDF0) { decomp::UI_IsMenuOpen(ctx); }
