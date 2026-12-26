// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CG_CheckEntityPreEvents (0028A9E0)
// the same before the snapshot is taken in, through CG_EntityPreEvent (ebx: the caller's, its low byte the saved
// parm in the loop)
void CG_CheckEntityPreEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0028A9E0 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) > 0x11u) {  // 0028A9E4 jbe 0x0028AA0B
        c.ecx = R32(c.esi + 0x424u);  // 0028A9E6 mov ecx, [esi+0x424]
        if (c.ecx != 0) goto loc_0028AA9E;  // 0028A9EE jnz 0x0028AA9E
        c.eax = (c.eax & 0xFF);  // 0028A9F4 movzx eax, al
        W32(c.esi + 0x424u, 0x1u);  // 0028A9F7 mov dword ptr [esi+0x424], 0x01
        c.eax = c.eax - 0x11u;  // 0028AA01 sub eax, 0x11
        c.ecx = c.esi;  // 0028AA04 mov ecx, esi
        return Jump(c, 0x0028A5E0);  // 0028AA06 jmp 0x0028A5E0
    }
    c.eax = R32(c.esi + 0xB0u);  // 0028AA0B mov eax, [esi+0xB0]
    c.ecx = 0u;  // 0028AA11 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0028AA15 jnz 0x0028AA1E
        W32(c.esi + 0x424u, c.ecx);  // 0028AA17 mov [esi+0x424], ecx
        return Ret(c);  // 0028AA1D ret
    }
    Push(c, c.edi);  // 0028AA1E push edi
    c.edi = R32(c.esi + 0x424u);  // 0028AA1F mov edi, [esi+0x424]
    c.edx = c.eax;  // 0028AA25 mov edx, eax
    ua = c.edx; ub = c.edi;
    c.edx = c.edx - c.edi;  // 0028AA27 sub edx, edi
    if (int32_t(ua - ub) < 0) {  // 0028AA29 jns 0x0028AA31
        W32(c.esi + 0x424u, c.ecx);  // 0028AA2B mov [esi+0x424], ecx
    }
    c.edi = R32(c.esi + 0x424u);  // 0028AA31 mov edi, [esi+0x424]
    c.ecx = c.eax;  // 0028AA37 mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0028AA39 sub ecx, edi
    if (int32_t(c.ecx) > int32_t(0x4u)) {  // 0028AA3E jle 0x0028AA49
        c.edx = c.eax - 0x4u;  // 0028AA40 lea edx, [eax-0x04]
        W32(c.esi + 0x424u, c.edx);  // 0028AA43 mov [esi+0x424], edx
    }
    c.edi = R32(c.esi + 0x424u);  // 0028AA49 mov edi, [esi+0x424]
    if (int32_t(c.edi) >= int32_t(c.eax)) {  // 0028AA51 jl 0x0028AA5B
        W32(c.esi + 0x424u, c.eax);  // 0028AA53 mov [esi+0x424], eax
        c.edi = Pop(c);  // 0028AA59 pop edi
        return Ret(c);  // 0028AA5A ret
    }
    ua = c.edi; ub = c.eax;
    Push(c, c.ebx);  // 0028AA5D push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x4u)));  // 0028AA5E mov bl, byte ptr [esi+0x04]
    if (ua == ub) goto loc_0028AA8D;  // 0028AA61 jz 0x0028AA8D
loc_0028AA63:
    c.eax = c.edi;  // 0028AA63 mov eax, edi
    c.eax = c.eax & 0x3u;  // 0028AA65 and eax, 0x03
    c.ecx = c.eax + c.esi * 1;  // 0028AA68 lea ecx, [eax+esi*1]
    c.eax = uint32_t(R8(c.ecx + 0xB4u));  // 0028AA6B movzx eax, byte ptr [ecx+0xB4]
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0xB8u)));  // 0028AA72 mov cl, byte ptr [ecx+0xB8]
    W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0028AA78 mov byte ptr [esi+0x04], cl
    c.ecx = c.esi;  // 0028AA7B mov ecx, esi
    CallAt(c, 0x0028A5E0, 0x0028AA82);  // 0028AA7D call 0x0028A5E0
    c.eax = R32(c.esi + 0xB0u);  // 0028AA82 mov eax, [esi+0xB0]
    c.edi = c.edi + 1u;  // 0028AA88 inc edi
    if (c.edi != c.eax) goto loc_0028AA63;  // 0028AA8B jnz 0x0028AA63
loc_0028AA8D:
    c.edx = R32(c.esi + 0xB0u);  // 0028AA8D mov edx, [esi+0xB0]
    W8(c.esi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0028AA93 mov byte ptr [esi+0x04], bl
    c.ebx = Pop(c);  // 0028AA96 pop ebx
    W32(c.esi + 0x424u, c.edx);  // 0028AA97 mov [esi+0x424], edx
    c.edi = Pop(c);  // 0028AA9D pop edi
loc_0028AA9E:
    return Ret(c);  // 0028AA9E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0028A9E0) { decomp::exact::CG_CheckEntityPreEvents(ctx); }
