// ui / fe_options, agent 3 round 19: small functions (0x30E360, 0x30E3D0, 0x30E410, 0x30E430, 0x30E5B0, 0x30E650,
// 0x30E6B0, 0x313890, 0x3138D0, 0x3139B0).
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

// FE_SetToggleText (0030E360): the option at index eax given its on or off string by its +0x7C byte and 0x95F5DC
void FE_SetToggleText(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x95F5DCu);  // 0030E360 mov edx, [0x0095F5DC]
    if (c.edx != 0) {  // 0030E368 jz 0x0030E36E
        if (c.eax == 0) goto loc_0030E38A;  // 0030E36C jz 0x0030E38A
    }
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1 + 0x7Cu)));  // 0030E36E mov dl, byte ptr [eax+ecx*1+0x7C]
    ua = (c.edx & 0xFF);
    c.edx = 0x82C550u;  // 0030E374 mov edx, 0x82C550
    if (ua == 0) {  // 0030E379 jnz 0x0030E380
        c.edx = 0x82C540u;  // 0030E37B mov edx, 0x82C540
    }
    c.ecx = R32(c.ecx + c.eax * 4 + 0x3Cu);  // 0030E380 mov ecx, [ecx+eax*4+0x3C]
    c.eax = R32(c.ecx);  // 0030E384 mov eax, [ecx]
    Push(c, c.edx);  // 0030E386 push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x0030E38A);  // 0030E387 call [eax+0x6C]
loc_0030E38A:
    return Ret(c);  // 0030E38A ret
}

// FE_OptionsSend3 (0030E3D0): the menu manager (0x95F8F8) method 0xC called with 3; returns 1
void FE_OptionsSend3(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030E3D0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030E3D6 mov eax, [ecx]
    Push(c, 0x3u);  // 0030E3D8 push 0x03
    CallAt(c, R32(c.eax + 0xCu), 0x0030E3DD);  // 0030E3DA call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030E3DD mov al, 0x01
    return Ret(c);  // 0030E3DF ret
}

// FE_OptionsPop (0030E410): (eax the screen) +0x3C cleared and its owner's method 0xC called with 1
void FE_OptionsPop(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 0030E410 mov ecx, [eax+0x08]
    W32(c.eax + 0x3Cu, 0x0u);  // 0030E413 mov dword ptr [eax+0x3C], 0x00
    c.eax = R32(c.ecx);  // 0030E41A mov eax, [ecx]
    Push(c, 0x1u);  // 0030E41C push 0x01
    CallAt(c, R32(c.eax + 0xCu), 0x0030E421);  // 0030E41E call [eax+0x0C]
    return Ret(c);  // 0030E421 ret
}

// FE_OptionsSelect (0030E430): (ecx the screen, eax the choice) stored at +0x3C; choices 0, 1, 2 send the owner 4, 5, 7
void FE_OptionsSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(c.ecx + 0x3Cu, c.eax);  // 0030E430 mov [ecx+0x3C], eax
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0030E433 sub eax, 0x00
    if (ua != ub) {  // 0030E436 jz 0x0030E454
        c.eax = c.eax - 1u;  // 0030E438 dec eax
        if (c.eax != 0) {  // 0030E439 jz 0x0030E449
            c.eax = c.eax - 1u;  // 0030E43B dec eax
            if (c.eax != 0) goto loc_0030E45E;  // 0030E43C jnz 0x0030E45E
            c.ecx = R32(c.ecx + 0x8u);  // 0030E43E mov ecx, [ecx+0x08]
            c.eax = R32(c.ecx);  // 0030E441 mov eax, [ecx]
            Push(c, 0x7u);  // 0030E443 push 0x07
            CallAt(c, R32(c.eax + 0xCu), 0x0030E448);  // 0030E445 call [eax+0x0C]
            return Ret(c);  // 0030E448 ret
        }
        c.ecx = R32(c.ecx + 0x8u);  // 0030E449 mov ecx, [ecx+0x08]
        c.edx = R32(c.ecx);  // 0030E44C mov edx, [ecx]
        Push(c, 0x5u);  // 0030E44E push 0x05
        CallAt(c, R32(c.edx + 0xCu), 0x0030E453);  // 0030E450 call [edx+0x0C]
        return Ret(c);  // 0030E453 ret
    }
    c.ecx = R32(c.ecx + 0x8u);  // 0030E454 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 0030E457 mov eax, [ecx]
    Push(c, 0x4u);  // 0030E459 push 0x04
    CallAt(c, R32(c.eax + 0xCu), 0x0030E45E);  // 0030E45B call [eax+0x0C]
loc_0030E45E:
    return Ret(c);  // 0030E45E ret
}

// FE_OptionsStep11 (0030E5B0): (esi the screen) by the input, method 0x88 called with 11 or 0 and method 0x10 tail-
// called
void FE_OptionsStep11(X86Context& c) {
    if ((c.ecx & 0xFF) != 0) {  // 0030E5B2 jz 0x0030E5CD
        if (c.eax != 0) goto loc_0030E5E7;  // 0030E5B6 jnz 0x0030E5E7
        c.eax = R32(c.esi);  // 0030E5B8 mov eax, [esi]
        Push(c, 0x1u);  // 0030E5BA push 0x01
        Push(c, 0xBu);  // 0030E5BC push 0x0B
        c.ecx = c.esi;  // 0030E5BE mov ecx, esi
        CallAt(c, R32(c.eax + 0x88u), 0x0030E5C6);  // 0030E5C0 call [eax+0x88]
        c.edx = R32(c.esi);  // 0030E5C6 mov edx, [esi]
        c.ecx = c.esi;  // 0030E5C8 mov ecx, esi
        return Jump(c, R32(c.edx + 0x10u));  // 0030E5CA jmp [edx+0x10]
    }
    if (c.eax != 0xBu) goto loc_0030E5E7;  // 0030E5D0 jnz 0x0030E5E7
    c.eax = R32(c.esi);  // 0030E5D2 mov eax, [esi]
    Push(c, 0x1u);  // 0030E5D4 push 0x01
    Push(c, 0x0u);  // 0030E5D6 push 0x00
    c.ecx = c.esi;  // 0030E5D8 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0030E5E0);  // 0030E5DA call [eax+0x88]
    c.edx = R32(c.esi);  // 0030E5E0 mov edx, [esi]
    c.ecx = c.esi;  // 0030E5E2 mov ecx, esi
    return Jump(c, R32(c.edx + 0x10u));  // 0030E5E4 jmp [edx+0x10]
loc_0030E5E7:
    return Ret(c);  // 0030E5E7 ret
}

// FE_OptionsStep4 (0030E650): (esi the screen) by the input, method 0x88 called with 4 or 0 and method 0x10 tail-called
void FE_OptionsStep4(X86Context& c) {
    if ((c.ecx & 0xFF) != 0) {  // 0030E652 jz 0x0030E66D
        if (c.eax != 0) goto loc_0030E687;  // 0030E656 jnz 0x0030E687
        c.eax = R32(c.esi);  // 0030E658 mov eax, [esi]
        Push(c, 0x1u);  // 0030E65A push 0x01
        Push(c, 0x4u);  // 0030E65C push 0x04
        c.ecx = c.esi;  // 0030E65E mov ecx, esi
        CallAt(c, R32(c.eax + 0x88u), 0x0030E666);  // 0030E660 call [eax+0x88]
        c.edx = R32(c.esi);  // 0030E666 mov edx, [esi]
        c.ecx = c.esi;  // 0030E668 mov ecx, esi
        return Jump(c, R32(c.edx + 0x10u));  // 0030E66A jmp [edx+0x10]
    }
    if (c.eax != 0x4u) goto loc_0030E687;  // 0030E670 jnz 0x0030E687
    c.eax = R32(c.esi);  // 0030E672 mov eax, [esi]
    Push(c, 0x1u);  // 0030E674 push 0x01
    Push(c, 0x0u);  // 0030E676 push 0x00
    c.ecx = c.esi;  // 0030E678 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0030E680);  // 0030E67A call [eax+0x88]
    c.edx = R32(c.esi);  // 0030E680 mov edx, [esi]
    c.ecx = c.esi;  // 0030E682 mov ecx, esi
    return Jump(c, R32(c.edx + 0x10u));  // 0030E684 jmp [edx+0x10]
loc_0030E687:
    return Ret(c);  // 0030E687 ret
}

// FE_AddListValue (0030E6B0): (esi the list; ret 8) the current item given the value (method 0x30), it stored at +0x38
// and the next item started
void FE_AddListValue(X86Context& c) {
    c.eax = R32(c.esi + 0x34u);  // 0030E6B0 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0030E6B3 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0030E6B6 mov ecx, [ecx+eax*4]
    c.eax = R32(c.esp + 0x4u);  // 0030E6B9 mov eax, [esp+0x04]
    c.edx = R32(c.ecx);  // 0030E6BD mov edx, [ecx]
    Push(c, c.eax);  // 0030E6BF push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030E6C3);  // 0030E6C0 call [edx+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 0030E6C3 mov ecx, [esi+0x34]
    c.edx = R32(c.esp + 0x8u);  // 0030E6C6 mov edx, [esp+0x08]
    W32(c.esi + c.ecx * 4 + 0x38u, c.edx);  // 0030E6CA mov [esi+ecx*4+0x38], edx
    c.eax = R32(c.esi + 0x34u);  // 0030E6CE mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0030E6D1 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0030E6D4 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 0030E6D7 mov edx, [ecx]
    Push(c, 0x0u);  // 0030E6D9 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0030E6DE);  // 0030E6DB call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0030E6DE inc [esi+0x34]
    return Ret(c, 0x8);  // 0030E6E1 ret 0x08
}

// FE_OptionsSetFocus (00313890): (esi the screen, al the state) +0x38 set, 0x313790 run, method 0x60 called when
// 0x93FCD0 is set and +0x10C given its text
void FE_OptionsSetFocus(X86Context& c) {
    W8(c.esi + 0x38u, uint8_t((c.eax & 0xFF)));  // 00313890 mov byte ptr [esi+0x38], al
    Push(c, 0x40000000u);  // 00313893 push 0x40000000
    c.eax = c.esi;  // 00313898 mov eax, esi
    CallAt(c, 0x00313790, 0x0031389F);  // 0031389A call 0x00313790
    SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0031389F mov al, byte ptr [0x0093FCD0]
    if ((c.eax & 0xFF) != 0) {  // 003138A6 jz 0x003138B1
        c.edx = R32(c.esi);  // 003138A8 mov edx, [esi]
        Push(c, 0x0u);  // 003138AA push 0x00
        c.ecx = c.esi;  // 003138AC mov ecx, esi
        CallAt(c, R32(c.edx + 0x60u), 0x003138B1);  // 003138AE call [edx+0x60]
    }
    c.ecx = R32(c.esi + 0x10Cu);  // 003138B1 mov ecx, [esi+0x10C]
    c.eax = R32(c.ecx);  // 003138B7 mov eax, [ecx]
    Push(c, 0x82BCD4u);  // 003138B9 push 0x82BCD4
    CallAt(c, R32(c.eax + 0x6Cu), 0x003138C1);  // 003138BE call [eax+0x6C]
    return Ret(c);  // 003138C1 ret
}

// FE_OptionsScroll (003138D0): (ecx the item) method 0x5C or 0x58 called by the input bytes and a third flag
void FE_OptionsScroll(X86Context& c) {
    c.eax = 0u;  // 003138D0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 003138D2 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 003138D5 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_003138FD;  // 003138DA jz 0x003138FD
    if (uint32_t(R16(c.ecx + 0x22u)) != 0x0u) goto loc_003138FD;  // 003138E1 jnz 0x003138FD
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 003138E3 mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x20u) {  // 003138E8 jnz 0x003138F2
        c.edx = R32(c.ecx);  // 003138EA mov edx, [ecx]
        Push(c, 0x0u);  // 003138EC push 0x00
        CallAt(c, R32(c.edx + 0x5Cu), 0x003138F1);  // 003138EE call [edx+0x5C]
        return Ret(c);  // 003138F1 ret
    }
    if ((c.eax & 0xFF) != 0x10u) goto loc_003138FD;  // 003138F4 jnz 0x003138FD
    c.eax = R32(c.ecx);  // 003138F6 mov eax, [ecx]
    Push(c, 0x0u);  // 003138F8 push 0x00
    CallAt(c, R32(c.eax + 0x58u), 0x003138FD);  // 003138FA call [eax+0x58]
loc_003138FD:
    return Ret(c);  // 003138FD ret
}

// FE_OptionsScroll2 (003139B0): (ecx the item) method 0x5C or 0x58 called by the input bytes and the +0x22 index
void FE_OptionsScroll2(X86Context& c) {
    c.eax = 0u;  // 003139B0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 003139B2 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 003139B5 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_003139E6;  // 003139BA jz 0x003139E6
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x22u)));  // 003139BC mov ax, word ptr [ecx+0x22]
    if ((c.eax & 0xFFFF) != 0x2u) {  // 003139C4 jz 0x003139CC
        if ((c.eax & 0xFFFF) != 0x3u) goto loc_003139E6;  // 003139CA jnz 0x003139E6
    }
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 003139CC mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x20u) {  // 003139D1 jnz 0x003139DB
        c.edx = R32(c.ecx);  // 003139D3 mov edx, [ecx]
        Push(c, 0x0u);  // 003139D5 push 0x00
        CallAt(c, R32(c.edx + 0x5Cu), 0x003139DA);  // 003139D7 call [edx+0x5C]
        return Ret(c);  // 003139DA ret
    }
    if ((c.eax & 0xFF) != 0x10u) goto loc_003139E6;  // 003139DD jnz 0x003139E6
    c.eax = R32(c.ecx);  // 003139DF mov eax, [ecx]
    Push(c, 0x0u);  // 003139E1 push 0x00
    CallAt(c, R32(c.eax + 0x58u), 0x003139E6);  // 003139E3 call [eax+0x58]
loc_003139E6:
    return Ret(c);  // 003139E6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030E360) { decomp::FE_SetToggleText(ctx); }
DECOMP_FUNC(0030E3D0) { decomp::FE_OptionsSend3(ctx); }
DECOMP_FUNC(0030E410) { decomp::FE_OptionsPop(ctx); }
DECOMP_FUNC(0030E430) { decomp::FE_OptionsSelect(ctx); }
DECOMP_FUNC(0030E5B0) { decomp::FE_OptionsStep11(ctx); }
DECOMP_FUNC(0030E650) { decomp::FE_OptionsStep4(ctx); }
DECOMP_FUNC(0030E6B0) { decomp::FE_AddListValue(ctx); }
DECOMP_FUNC(00313890) { decomp::FE_OptionsSetFocus(ctx); }
DECOMP_FUNC(003138D0) { decomp::FE_OptionsScroll(ctx); }
DECOMP_FUNC(003139B0) { decomp::FE_OptionsScroll2(ctx); }
