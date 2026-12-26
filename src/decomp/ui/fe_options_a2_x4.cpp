// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// OptionsScreen_Draw (0031E790)
// the options screens: the panel, the help bar +0x38 (back above the given row, else the options help) drawn (when
// there is one, for the gameplay menu), the items, then the background movie's frame
void OptionsScreen_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031E790 push esi
    Push(c, c.edi);  // 0031E791 push edi
    c.edi = c.ecx;  // 0031E792 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 0031E794 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031E799 jz 0x0031E7A0
        CallAt(c, 0x00310010, 0x0031E7A0);  // 0031E79B call 0x00310010
    }
    ua = uint32_t(R16(c.edi + 0x22u)); ub = 0x1u;
    c.ecx = R32(c.edi + 0x38u);  // 0031E7A5 mov ecx, [edi+0x38]
    if (int16_t(ua) < int16_t(ub)) {  // 0031E7A8 jnl 0x0031E7B6
        c.eax = R32(c.ecx);  // 0031E7AA mov eax, [ecx]
        Push(c, 0x82C560u);  // 0031E7AC push 0x82C560
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031E7B4);  // 0031E7B1 call [eax+0x6C]
        goto loc_0031E7C0;  // 0031E7B4 jmp 0x0031E7C0
    }
    c.edx = R32(c.ecx);  // 0031E7B6 mov edx, [ecx]
    Push(c, 0x82C37Cu);  // 0031E7B8 push 0x82C37C
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031E7C0);  // 0031E7BD call [edx+0x6C]
loc_0031E7C0:
    c.ecx = R32(c.edi + 0x38u);  // 0031E7C0 mov ecx, [edi+0x38]
    c.eax = R32(c.ecx);  // 0031E7C3 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031E7C8);  // 0031E7C5 call [eax+0x3C]
    c.ecx = c.edi;  // 0031E7C8 mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031E7CF);  // 0031E7CA call 0x00314C30
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031E7CF mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031E7D6 pop edi
    c.esi = Pop(c);  // 0031E7D7 pop esi
    if (ua != 0) goto loc_0031E809;  // 0031E7D8 jnz 0x0031E809
    c.ecx = R32(0x95F454u);  // 0031E7DA mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031E809;  // 0031E7E2 jz 0x0031E809
    c.edx = R32(c.ecx);  // 0031E7E4 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031E7E9);  // 0031E7E6 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031E7EE);  // 0031E7E9 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031E7EE mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031E7F9);  // 0031E7F4 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031E7F9 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031E7FF push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031E800 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031E808);  // 0031E803 call 0x0005E270
    c.ecx = Pop(c);  // 0031E808 pop ecx
loc_0031E809:
    return Ret(c);  // 0031E809 ret
}

// OptionsScreen_Draw_0031EB90 (0031EB90)
// the options screens: the panel, the help bar +0x38 (back above the given row, else the options help) drawn (when
// there is one, for the gameplay menu), the items, then the background movie's frame
void OptionsScreen_Draw_0031EB90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031EB90 push esi
    Push(c, c.edi);  // 0031EB91 push edi
    c.edi = c.ecx;  // 0031EB92 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 0031EB94 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031EB99 jz 0x0031EBA0
        CallAt(c, 0x00310010, 0x0031EBA0);  // 0031EB9B call 0x00310010
    }
    ua = uint32_t(R16(c.edi + 0x22u)); ub = 0x5u;
    c.ecx = R32(c.edi + 0x38u);  // 0031EBA5 mov ecx, [edi+0x38]
    if (int16_t(ua) < int16_t(ub)) {  // 0031EBA8 jnl 0x0031EBB6
        c.eax = R32(c.ecx);  // 0031EBAA mov eax, [ecx]
        Push(c, 0x82C560u);  // 0031EBAC push 0x82C560
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031EBB4);  // 0031EBB1 call [eax+0x6C]
        goto loc_0031EBC0;  // 0031EBB4 jmp 0x0031EBC0
    }
    c.edx = R32(c.ecx);  // 0031EBB6 mov edx, [ecx]
    Push(c, 0x82C37Cu);  // 0031EBB8 push 0x82C37C
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031EBC0);  // 0031EBBD call [edx+0x6C]
loc_0031EBC0:
    c.ecx = R32(c.edi + 0x38u);  // 0031EBC0 mov ecx, [edi+0x38]
    c.eax = R32(c.ecx);  // 0031EBC3 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031EBC8);  // 0031EBC5 call [eax+0x3C]
    c.ecx = c.edi;  // 0031EBC8 mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031EBCF);  // 0031EBCA call 0x00314C30
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031EBCF mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031EBD6 pop edi
    c.esi = Pop(c);  // 0031EBD7 pop esi
    if (ua != 0) goto loc_0031EC09;  // 0031EBD8 jnz 0x0031EC09
    c.ecx = R32(0x95F454u);  // 0031EBDA mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031EC09;  // 0031EBE2 jz 0x0031EC09
    c.edx = R32(c.ecx);  // 0031EBE4 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031EBE9);  // 0031EBE6 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031EBEE);  // 0031EBE9 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031EBEE mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031EBF9);  // 0031EBF4 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031EBF9 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031EBFF push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031EC00 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031EC08);  // 0031EC03 call 0x0005E270
    c.ecx = Pop(c);  // 0031EC08 pop ecx
loc_0031EC09:
    return Ret(c);  // 0031EC09 ret
}

// OptionsScreen_Draw_0031EC10 (0031EC10)
// the options screens: the panel, the help bar +0x38 (back above the given row, else the options help) drawn (when
// there is one, for the gameplay menu), the items, then the background movie's frame
void OptionsScreen_Draw_0031EC10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031EC10 push esi
    Push(c, c.edi);  // 0031EC11 push edi
    c.edi = c.ecx;  // 0031EC12 mov edi, ecx
    c.esi = R32(c.edi + 0x34u);  // 0031EC14 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031EC19 jz 0x0031EC20
        CallAt(c, 0x00310010, 0x0031EC20);  // 0031EC1B call 0x00310010
    }
    ua = uint32_t(R16(c.edi + 0x22u)); ub = 0x5u;
    c.ecx = R32(c.edi + 0x38u);  // 0031EC25 mov ecx, [edi+0x38]
    if (int16_t(ua) < int16_t(ub)) {  // 0031EC28 jnl 0x0031EC36
        c.eax = R32(c.ecx);  // 0031EC2A mov eax, [ecx]
        Push(c, 0x82C560u);  // 0031EC2C push 0x82C560
        CallAt(c, R32(c.eax + 0x6Cu), 0x0031EC34);  // 0031EC31 call [eax+0x6C]
        goto loc_0031EC40;  // 0031EC34 jmp 0x0031EC40
    }
    c.edx = R32(c.ecx);  // 0031EC36 mov edx, [ecx]
    Push(c, 0x82C37Cu);  // 0031EC38 push 0x82C37C
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031EC40);  // 0031EC3D call [edx+0x6C]
loc_0031EC40:
    c.eax = R32(c.edi + 0x38u);  // 0031EC40 mov eax, [edi+0x38]
    if (c.eax != 0) {  // 0031EC45 jz 0x0031EC4E
        c.ecx = c.eax;  // 0031EC47 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031EC49 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031EC4E);  // 0031EC4B call [eax+0x3C]
    }
    c.ecx = c.edi;  // 0031EC4E mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031EC55);  // 0031EC50 call 0x00314C30
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031EC55 mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031EC5C pop edi
    c.esi = Pop(c);  // 0031EC5D pop esi
    if (ua != 0) goto loc_0031EC8F;  // 0031EC5E jnz 0x0031EC8F
    c.ecx = R32(0x95F454u);  // 0031EC60 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031EC8F;  // 0031EC68 jz 0x0031EC8F
    c.edx = R32(c.ecx);  // 0031EC6A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031EC6F);  // 0031EC6C call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031EC74);  // 0031EC6F call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031EC74 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031EC7F);  // 0031EC7A call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031EC7F mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031EC85 push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031EC86 mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031EC8E);  // 0031EC89 call 0x0005E270
    c.ecx = Pop(c);  // 0031EC8E pop ecx
loc_0031EC8F:
    return Ret(c);  // 0031EC8F ret
}

// AdvancedOptionsMenu_Draw (0031F3E0)
// the advanced options: the texts +0x98, +0x9c (from row 10 on) and +0xa0, the panel, the items
void AdvancedOptionsMenu_Draw(X86Context& c) {
    Push(c, c.esi);  // 0031F3E0 push esi
    Push(c, c.edi);  // 0031F3E1 push edi
    c.edi = c.ecx;  // 0031F3E2 mov edi, ecx
    c.eax = R32(c.edi + 0x98u);  // 0031F3E4 mov eax, [edi+0x98]
    if (c.eax != 0) {  // 0031F3EC jz 0x0031F3F5
        c.ecx = c.eax;  // 0031F3EE mov ecx, eax
        c.eax = R32(c.ecx);  // 0031F3F0 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031F3F5);  // 0031F3F2 call [eax+0x3C]
    }
    if (int16_t(uint32_t(R16(c.edi + 0x22u))) < int16_t(0xAu)) goto loc_0031F40D;  // 0031F3FA jl 0x0031F40D
    c.eax = R32(c.edi + 0x9Cu);  // 0031F3FC mov eax, [edi+0x9C]
    if (c.eax == 0) goto loc_0031F40D;  // 0031F404 jz 0x0031F40D
    c.ecx = c.eax;  // 0031F406 mov ecx, eax
    c.edx = R32(c.ecx);  // 0031F408 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031F40D);  // 0031F40A call [edx+0x3C]
loc_0031F40D:
    c.eax = R32(c.edi + 0xA0u);  // 0031F40D mov eax, [edi+0xA0]
    if (c.eax != 0) {  // 0031F415 jz 0x0031F41E
        c.ecx = c.eax;  // 0031F417 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031F419 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031F41E);  // 0031F41B call [eax+0x3C]
    }
    c.esi = R32(c.edi + 0x34u);  // 0031F41E mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031F423 jz 0x0031F42A
        CallAt(c, 0x00310010, 0x0031F42A);  // 0031F425 call 0x00310010
    }
    c.ecx = c.edi;  // 0031F42A mov ecx, edi
    c.edi = Pop(c);  // 0031F42C pop edi
    c.esi = Pop(c);  // 0031F42D pop esi
    return Jump(c, 0x00314C30);  // 0031F42E jmp 0x00314C30
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031E790) { decomp::exact::OptionsScreen_Draw(ctx); }
DECOMP_FUNC(0031EB90) { decomp::exact::OptionsScreen_Draw_0031EB90(ctx); }
DECOMP_FUNC(0031EC10) { decomp::exact::OptionsScreen_Draw_0031EC10(ctx); }
DECOMP_FUNC(0031F3E0) { decomp::exact::AdvancedOptionsMenu_Draw(ctx); }
