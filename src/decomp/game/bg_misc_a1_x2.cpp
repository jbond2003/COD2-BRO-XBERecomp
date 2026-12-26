// game/bg_misc: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BG_FindWeaponIndexForHash (002ACB00)
// the index of the weapon whose hash (+4) is hash, among bg_weaponDefs[0..last]; when none is, the loop counter
// with its low byte cleared (the game's al = 0)
void BG_FindWeaponIndexForHash(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002ACB00 mov ecx, [0x0095F4D4]
    c.eax = 0u;  // 002ACB06 xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002ACB0A push edi
    if (int32_t(ua) < 0) goto loc_002ACB20;  // 002ACB0B jl 0x002ACB20
    c.edx = R32(0x95F4D8u);  // 002ACB0D mov edx, [0x0095F4D8]
loc_002ACB13:
    c.edi = R32(c.edx + c.eax * 4);  // 002ACB13 mov edi, [edx+eax*4]
    if (c.esi == R32(c.edi + 0x4u)) goto loc_002ACB22;  // 002ACB19 jz 0x002ACB22
    c.eax = c.eax + 1u;  // 002ACB1B inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002ACB13;  // 002ACB1E jle 0x002ACB13
loc_002ACB20:
    SetLow8(c.eax, 0u);  // 002ACB20 xor al, al
loc_002ACB22:
    c.edi = Pop(c);  // 002ACB22 pop edi
    return Ret(c);  // 002ACB23 ret
}

// PM_DropTimers (002AD5A0)
// counts the pm_time (+0x30) down by pml.msec; when it runs out, clears it and the time flags of pm_flags (+0x2c)
void PM_DropTimers(X86Context& c) {
    c.edx = R32(0x92EFF4u);  // 002AD5A0 mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002AD5A6 mov eax, [edx]
    c.ecx = R32(c.eax + 0x30u);  // 002AD5A8 mov ecx, [eax+0x30]
    if (c.ecx != 0) {  // 002AD5AD jz 0x002AD5D0
        Push(c, c.esi);  // 002AD5AF push esi
        c.esi = R32(0x95FFA8u);  // 002AD5B0 mov esi, [0x0095FFA8]
        if (int32_t(c.esi) >= int32_t(c.ecx)) {  // 002AD5B8 jl 0x002AD5CC
            W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFBDCFFu);  // 002AD5BA and dword ptr [eax+0x2C], 0xFFFBDCFF
            c.eax = R32(c.edx);  // 002AD5C1 mov eax, [edx]
            W32(c.eax + 0x30u, 0x0u);  // 002AD5C3 mov dword ptr [eax+0x30], 0x00
            c.esi = Pop(c);  // 002AD5CA pop esi
            return Ret(c);  // 002AD5CB ret
        }
        W32(c.eax + 0x30u, R32(c.eax + 0x30u) - c.esi);  // 002AD5CC sub [eax+0x30], esi
        c.esi = Pop(c);  // 002AD5CF pop esi
    }
    return Ret(c);  // 002AD5D0 ret
}

// BG_AddPredictableEventToPlayerstate (002AD700)
// queues a predictable event and its parameter (low bytes) in the player state's ring of 4 (+0xc8 events, +0xd8
// parameters, +0xc4 the sequence); event 0 does nothing
void BG_AddPredictableEventToPlayerstate(X86Context& c) {
    if (c.ecx != 0) {  // 002AD702 jz 0x002AD732
        c.edx = R32(c.eax + 0xC4u);  // 002AD704 mov edx, [eax+0xC4]
        c.ecx = (c.ecx & 0xFF);  // 002AD70A movzx ecx, cl
        c.edx = c.edx & 0x3u;  // 002AD70D and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xC8u, c.ecx);  // 002AD710 mov [eax+edx*4+0xC8], ecx
        c.edx = R32(c.eax + 0xC4u);  // 002AD717 mov edx, [eax+0xC4]
        c.ecx = uint32_t(R8(c.esp + 0x4u));  // 002AD71D movzx ecx, byte ptr [esp+0x04]
        c.edx = c.edx & 0x3u;  // 002AD722 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, c.ecx);  // 002AD725 mov [eax+edx*4+0xD8], ecx
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002AD72C inc [eax+0xC4]
    }
    return Ret(c);  // 002AD732 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002ACB00) { decomp::exact::BG_FindWeaponIndexForHash(ctx); }
DECOMP_FUNC(002AD5A0) { decomp::exact::PM_DropTimers(ctx); }
DECOMP_FUNC(002AD700) { decomp::exact::BG_AddPredictableEventToPlayerstate(ctx); }
