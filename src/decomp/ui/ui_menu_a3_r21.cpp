// ui / ui_menu, agent 3 round 21: small functions (0x30C5C0, 0x31FEC0, 0x32D1C0).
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

// UI_IsTimestampLater (0030C5C0): (eax the stored time; ret 0xC) its six 16-bit fields compared in order with the
// argument's; 1 when it is later
void UI_IsTimestampLater(X86Context& c) {
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 0030C5C0 mov cx, word ptr [eax]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x4u)));  // 0030C5C3 mov dx, word ptr [esp+0x04]
    if (int16_t((c.ecx & 0xFFFF)) < int16_t((c.edx & 0xFFFF))) goto loc_0030C623;  // 0030C5CB jl 0x0030C623
    if (int16_t((c.ecx & 0xFFFF)) > int16_t((c.edx & 0xFFFF))) goto loc_0030C610;  // 0030C5CD jnle 0x0030C610
    c.edx = R32(c.esp + 0x4u);  // 0030C5CF mov edx, [esp+0x04]
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x2u)));  // 0030C5D3 mov cx, word ptr [eax+0x02]
    c.edx = c.edx >> 16u;  // 0030C5D7 shr edx, 0x10
    if (int16_t((c.ecx & 0xFFFF)) < int16_t((c.edx & 0xFFFF))) goto loc_0030C623;  // 0030C5DD jl 0x0030C623
    if (int16_t((c.ecx & 0xFFFF)) > int16_t((c.edx & 0xFFFF))) goto loc_0030C610;  // 0030C5DF jnle 0x0030C610
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x4u)));  // 0030C5E1 mov cx, word ptr [eax+0x04]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x8u)));  // 0030C5E5 mov dx, word ptr [esp+0x08]
    if (int16_t((c.ecx & 0xFFFF)) < int16_t((c.edx & 0xFFFF))) goto loc_0030C623;  // 0030C5ED jl 0x0030C623
    if (int16_t((c.ecx & 0xFFFF)) > int16_t((c.edx & 0xFFFF))) goto loc_0030C610;  // 0030C5EF jnle 0x0030C610
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x6u)));  // 0030C5F1 mov cx, word ptr [eax+0x06]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0xAu)));  // 0030C5F5 mov dx, word ptr [esp+0x0A]
    if (int16_t((c.ecx & 0xFFFF)) < int16_t((c.edx & 0xFFFF))) goto loc_0030C623;  // 0030C5FD jl 0x0030C623
    if (int16_t((c.ecx & 0xFFFF)) > int16_t((c.edx & 0xFFFF))) goto loc_0030C610;  // 0030C5FF jnle 0x0030C610
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x8u)));  // 0030C601 mov cx, word ptr [eax+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0030C605 mov edx, [esp+0x0C]
    if (int16_t((c.ecx & 0xFFFF)) < int16_t((c.edx & 0xFFFF))) goto loc_0030C623;  // 0030C60C jl 0x0030C623
    if (int16_t((c.ecx & 0xFFFF)) <= int16_t((c.edx & 0xFFFF))) goto loc_0030C615;  // 0030C60E jle 0x0030C615
loc_0030C610:
    SetLow8(c.eax, 0x1u);  // 0030C610 mov al, 0x01
    return Ret(c, 0xC);  // 0030C612 ret 0x0C
loc_0030C615:
    SetLow16(c.eax, uint32_t(R16(c.eax + 0xAu)));  // 0030C615 mov ax, word ptr [eax+0x0A]
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0xEu)));  // 0030C619 mov cx, word ptr [esp+0x0E]
    if (int16_t((c.eax & 0xFFFF)) >= int16_t((c.ecx & 0xFFFF))) goto loc_0030C628;  // 0030C621 jnl 0x0030C628
loc_0030C623:
    SetLow8(c.eax, 0u);  // 0030C623 xor al, al
    return Ret(c, 0xC);  // 0030C625 ret 0x0C
loc_0030C628:
    SetLow8(c.eax, int16_t(c.eax & 0xFFFF) > int16_t(c.ecx & 0xFFFF) ? 1u : 0u);  // 0030C628 setnle al (flags of cmp ax, cx)
    return Ret(c, 0xC);  // 0030C62B ret 0x0C
}

// UI_IsDefaultName (0031FEC0): (eax the name; ret 4) the name compared with the 10-byte string at 0x82CC0C and handled
// when it matches
void UI_IsDefaultName(X86Context& c) {
    uint32_t ua = 0;
    bool cf_a3 = false;
    Push(c, c.esi);  // 0031FEC0 push esi
    Push(c, c.edi);  // 0031FEC1 push edi
    c.esi = c.eax;  // 0031FEC2 mov esi, eax
    c.edi = 0x82CC0Cu;  // 0031FEC4 mov edi, 0x82CC0C
    c.ecx = 0xAu;  // 0031FEC9 mov ecx, 0x0A
    c.eax = 0u;  // 0031FECE xor eax, eax
    ua = c.eax;
    {  // repe cmpsb: bytes at esi and edi compared while ecx runs and they match (zf and cf of the last pair)
        bool z = true;
        cf_a3 = false;
        while (c.ecx != 0) {
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            z = x == y, cf_a3 = x < y;
            if (!z) break;
        }
        ua = z ? 0u : 1u;
    }
    c.edi = Pop(c);  // 0031FED2 pop edi
    c.esi = Pop(c);  // 0031FED3 pop esi
    if (ua == 0) {  // 0031FED4 jnz 0x0031FF1E
        c.ecx = R32(c.esp + 0x4u);  // 0031FED6 mov ecx, [esp+0x04]
        c.eax = R32(c.ecx + 0x20u);  // 0031FEDA mov eax, [ecx+0x20]
        c.edx = R32(c.eax + 0x24u);  // 0031FEDD mov edx, [eax+0x24]
        c.ecx = 0u;  // 0031FEE0 xor ecx, ecx
        W32(c.edx + 0x8u, c.ecx);  // 0031FEE2 mov [edx+0x08], ecx
        c.edx = R32(c.eax + 0x20u);  // 0031FEE5 mov edx, [eax+0x20]
        W32(c.edx + 0x8u, c.ecx);  // 0031FEE8 mov [edx+0x08], ecx
        W32(c.edx + 0xCu, c.ecx);  // 0031FEEB mov [edx+0x0C], ecx
        c.eax = R32(c.eax + 0x1Cu);  // 0031FEEE mov eax, [eax+0x1C]
        W32(c.eax + 0x8u, c.ecx);  // 0031FEF1 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0031FEF4 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 0031FEF7 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ecx);  // 0031FEFA mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ecx);  // 0031FEFD mov [eax+0x18], ecx
        W32(c.eax + 0x1Cu, c.ecx);  // 0031FF00 mov [eax+0x1C], ecx
        W32(c.eax + 0x20u, c.ecx);  // 0031FF03 mov [eax+0x20], ecx
        W32(c.eax + 0x24u, c.ecx);  // 0031FF06 mov [eax+0x24], ecx
        W32(c.eax + 0x28u, c.ecx);  // 0031FF09 mov [eax+0x28], ecx
        W32(c.eax + 0x2Cu, c.ecx);  // 0031FF0C mov [eax+0x2C], ecx
        W32(c.eax + 0x30u, c.ecx);  // 0031FF0F mov [eax+0x30], ecx
        W32(c.eax + 0x34u, c.ecx);  // 0031FF12 mov [eax+0x34], ecx
        W32(c.eax + 0x38u, c.ecx);  // 0031FF15 mov [eax+0x38], ecx
        W32(c.eax + 0x3Cu, c.ecx);  // 0031FF18 mov [eax+0x3C], ecx
        W32(c.eax + 0x40u, c.ecx);  // 0031FF1B mov [eax+0x40], ecx
    }
    return Ret(c, 0x4);  // 0031FF1E ret 0x04
}

// FE_ProfileSaveWrite (0032D1C0): (eax the save) when the profiles folder exists, ProfileSave_PrepareRequest and the
// write started; 1 when it succeeded
void FE_ProfileSaveWrite(X86Context& c) {
    Push(c, c.esi);  // 0032D1C0 push esi
    c.esi = c.eax;  // 0032D1C1 mov esi, eax
    CallAt(c, 0x0030C300, 0x0032D1C8);  // 0032D1C3 call 0x0030C300
    if ((c.eax & 0xFF) == 0) {  // 0032D1CA jnz 0x0032D1CE
        c.esi = Pop(c);  // 0032D1CC pop esi
        return Ret(c);  // 0032D1CD ret
    }
    c.eax = c.esi;  // 0032D1CE mov eax, esi
    W8(0x8D50DDu, uint8_t(0x0u));  // 0032D1D0 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x0032D1DC);  // 0032D1D7 call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 0032D1DC add esi, 0x04
    Push(c, c.esi);  // 0032D1DF push esi
    CallAt(c, 0x000D0FD0, 0x0032D1E5);  // 0032D1E0 call 0x000D0FD0
    c.esp = c.esp + 0x4u;  // 0032D1E5 add esp, 0x04
    c.eax = 0u - c.eax;  // 0032D1E8 neg eax
    SetLow8(c.eax, c.eax != 0 ? 0xFFu : 0u);  // sbb al, al (the carry of the neg)
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 0032D1EC inc al
    c.esi = Pop(c);  // 0032D1EE pop esi
    return Ret(c);  // 0032D1EF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030C5C0) { decomp::UI_IsTimestampLater(ctx); }
DECOMP_FUNC(0031FEC0) { decomp::UI_IsDefaultName(ctx); }
DECOMP_FUNC(0032D1C0) { decomp::FE_ProfileSaveWrite(ctx); }
