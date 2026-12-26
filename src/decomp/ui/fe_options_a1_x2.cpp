// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// LoadMenu_ShowMissions_00313610 (00313610)
// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
void LoadMenu_ShowMissions_00313610(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(0x98B830u)));  // 00313610 mov dl, byte ptr [0x0098B830]
    c.ecx = 0x1u;  // 00313616 mov ecx, 0x01
    if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 0031361D jnz 0x00313648
        c.edx = R32(0x98B830u);  // 0031361F mov edx, [0x0098B830]
        c.edx = c.edx | c.ecx;  // 00313625 or edx, ecx
        SetLow8(c.ecx, 0x40u);  // 00313627 mov cl, 0x40
        W32(0x98B830u, c.edx);  // 00313629 mov [0x0098B830], edx
        W8(0x98B82Cu, uint8_t((c.ecx & 0xFF)));  // 0031362F mov byte ptr [0x0098B82C], cl
        W8(0x98B82Du, uint8_t((c.ecx & 0xFF)));  // 00313635 mov byte ptr [0x0098B82D], cl
        W8(0x98B82Eu, uint8_t((c.ecx & 0xFF)));  // 0031363B mov byte ptr [0x0098B82E], cl
        W8(0x98B82Fu, uint8_t(0xFFu));  // 00313641 mov byte ptr [0x0098B82F], 0xFF
    }
    ua = c.eax;
    Push(c, c.ebp);  // 0031364A push ebp
    Push(c, c.esi);  // 0031364B push esi
    if (int32_t(ua) < 0) goto loc_00313677;  // 0031364C jl 0x00313677
    c.esi = c.edi + 0x48u;  // 0031364E lea esi, [edi+0x48]
    c.ebp = c.eax + 0x1u;  // 00313651 lea ebp, [eax+0x01]
loc_00313654:
    c.ecx = R32(c.esi);  // 00313654 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00313656 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 00313658 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x00313660);  // 0031365D call [eax+0x7C]
    if ((c.ebx & 0xFF) != 0) {  // 00313662 jz 0x00313671
        c.ecx = R32(c.esi);  // 00313664 mov ecx, [esi]
        c.eax = R32(0x98B82Cu);  // 00313666 mov eax, [0x0098B82C]
        c.edx = R32(c.ecx);  // 0031366B mov edx, [ecx]
        Push(c, c.eax);  // 0031366D push eax
        CallAt(c, R32(c.edx + 0x70u), 0x00313671);  // 0031366E call [edx+0x70]
    }
    c.esi = c.esi + 0x4u;  // 00313671 add esi, 0x04
    c.ebp = c.ebp - 1u;  // 00313674 dec ebp
    if (c.ebp != 0) goto loc_00313654;  // 00313675 jnz 0x00313654
loc_00313677:
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0x9u)) {  // 0031367E jl 0x00313690
        c.ecx = R32(c.edi + 0xF4u);  // 00313680 mov ecx, [edi+0xF4]
        c.edx = R32(c.ecx);  // 00313686 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00313688 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x00313690);  // 0031368D call [edx+0x7C]
    }
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0xAu)) {  // 00313697 jl 0x003136A9
        c.ecx = R32(c.edi + 0xF8u);  // 00313699 mov ecx, [edi+0xF8]
        c.eax = R32(c.ecx);  // 0031369F mov eax, [ecx]
        Push(c, 0x3F800000u);  // 003136A1 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x003136A9);  // 003136A6 call [eax+0x7C]
    }
    if (int32_t(R32(0x8DCE48u)) >= int32_t(0xBu)) {  // 003136B0 jl 0x003136C2
        c.ecx = R32(c.edi + 0xFCu);  // 003136B2 mov ecx, [edi+0xFC]
        c.edx = R32(c.ecx);  // 003136B8 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003136BA push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x003136C2);  // 003136BF call [edx+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 003136C2 mov eax, [0x008DCE48]
    c.ebp = 0xCu;  // 003136C7 mov ebp, 0x0C
    if (int32_t(c.eax) >= int32_t(c.ebp)) {  // 003136CE jl 0x003136E0
        c.ecx = R32(c.edi + 0x100u);  // 003136D0 mov ecx, [edi+0x100]
        c.eax = R32(c.ecx);  // 003136D6 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 003136D8 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x003136E0);  // 003136DD call [eax+0x7C]
    }
    c.eax = R32(0x8DCE48u);  // 003136E0 mov eax, [0x008DCE48]
    c.esi = 0xDu;  // 003136E5 mov esi, 0x0D
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 003136EC jl 0x003136FE
        c.ecx = R32(c.edi + 0x104u);  // 003136EE mov ecx, [edi+0x104]
        c.edx = R32(c.ecx);  // 003136F4 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003136F6 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x003136FE);  // 003136FB call [edx+0x7C]
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0031378B;  // 00313700 jz 0x0031378B
    if (int32_t(R32(0x8DCE48u)) > int32_t(0xAu)) {  // 0031370D jle 0x00313721
        c.ecx = R32(c.edi + 0xF4u);  // 0031370F mov ecx, [edi+0xF4]
        c.edx = R32(0x98B82Cu);  // 00313715 mov edx, [0x0098B82C]
        c.eax = R32(c.ecx);  // 0031371B mov eax, [ecx]
        Push(c, c.edx);  // 0031371D push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313721);  // 0031371E call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(0xBu)) {  // 00313728 jle 0x0031373C
        c.ecx = R32(c.edi + 0xF8u);  // 0031372A mov ecx, [edi+0xF8]
        c.edx = R32(0x98B82Cu);  // 00313730 mov edx, [0x0098B82C]
        c.eax = R32(c.ecx);  // 00313736 mov eax, [ecx]
        Push(c, c.edx);  // 00313738 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x0031373C);  // 00313739 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.ebp)) {  // 00313742 jle 0x00313756
        c.ecx = R32(c.edi + 0xFCu);  // 00313744 mov ecx, [edi+0xFC]
        c.edx = R32(0x98B82Cu);  // 0031374A mov edx, [0x0098B82C]
        c.eax = R32(c.ecx);  // 00313750 mov eax, [ecx]
        Push(c, c.edx);  // 00313752 push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313756);  // 00313753 call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) > int32_t(c.esi)) {  // 0031375C jle 0x00313770
        c.ecx = R32(c.edi + 0x100u);  // 0031375E mov ecx, [edi+0x100]
        c.edx = R32(0x98B82Cu);  // 00313764 mov edx, [0x0098B82C]
        c.eax = R32(c.ecx);  // 0031376A mov eax, [ecx]
        Push(c, c.edx);  // 0031376C push edx
        CallAt(c, R32(c.eax + 0x70u), 0x00313770);  // 0031376D call [eax+0x70]
    }
    if (int32_t(R32(0x8DCE48u)) <= int32_t(0xEu)) goto loc_0031378B;  // 00313777 jle 0x0031378B
    c.ecx = R32(c.edi + 0x104u);  // 00313779 mov ecx, [edi+0x104]
    c.edx = R32(0x98B82Cu);  // 0031377F mov edx, [0x0098B82C]
    c.eax = R32(c.ecx);  // 00313785 mov eax, [ecx]
    Push(c, c.edx);  // 00313787 push edx
    CallAt(c, R32(c.eax + 0x70u), 0x0031378B);  // 00313788 call [eax+0x70]
loc_0031378B:
    c.esi = Pop(c);  // 0031378B pop esi
    c.ebp = Pop(c);  // 0031378C pop ebp
    return Ret(c);  // 0031378D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00313610) { decomp::exact::LoadMenu_ShowMissions_00313610(ctx); }
