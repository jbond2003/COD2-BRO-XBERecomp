// game/actor: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Sentient_ClaimNodeIndefinitely (002BA360)
// a node claimed for good by the sentient (+4, +8 = 0x7fffffff); the linked nodes' claim counts (+0x26) grow, their
// claims cleared to no one for good
void Sentient_ClaimNodeIndefinitely(X86Context& c) {
    uint32_t ua = 0;
    W32(c.ecx + 0x4u, c.eax);  // 002BA360 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, 0x7FFFFFFFu);  // 002BA363 mov dword ptr [ecx+0x08], 0x7FFFFFFF
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x58u)));  // 002BA36A mov ax, word ptr [ecx+0x58]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA432;  // 002BA371 jz 0x002BA432
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA432;  // 002BA37B jz 0x002BA432
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 002BA384 push esi
    c.esi = R32(0x95F4F4u);  // 002BA385 mov esi, [0x0095F4F4]
    if (ua != 0) {  // 002BA38B jz 0x002BA393
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA397;  // 002BA391 jnz 0x002BA397
    }
    c.eax = 0u;  // 002BA393 xor eax, eax
    goto loc_002BA3BF;  // 002BA395 jmp 0x002BA3BF
loc_002BA397:
    c.edx = 0u;  // 002BA397 xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 002BA399 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002BA39C shr dx, 0x09
    c.edx = c.edx - 1u;  // 002BA3A0 dec edx
    c.edx = (c.edx & 0xFFFF);  // 002BA3A1 movzx edx, dx
    c.edx = R32(c.esi + c.edx * 4 + 0x8u);  // 002BA3A4 mov edx, [esi+edx*4+0x08]
    if (c.edx == 0) {  // 002BA3AA jnz 0x002BA3B0
        c.eax = 0u;  // 002BA3AC xor eax, eax
        goto loc_002BA3BF;  // 002BA3AE jmp 0x002BA3BF
    }
    c.eax = c.eax & 0x1FFu;  // 002BA3B0 and eax, 0x1FF
    Push(c, c.ebp);  // 002BA3B5 push ebp
    c.ebp = R32(c.edx + 0x10u);  // 002BA3B6 mov ebp, [edx+0x10]
    c.eax = c.eax << 7u;  // 002BA3B9 shl eax, 0x07
    c.eax = c.eax + c.ebp;  // 002BA3BC add eax, ebp
    c.ebp = Pop(c);  // 002BA3BE pop ebp
loc_002BA3BF:
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) + 1u));  // 002BA3BF inc word ptr [eax+0x26]
    W32(c.eax + 0x4u, 0x0u);  // 002BA3C3 mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0x8u, 0x7FFFFFFFu);  // 002BA3CA mov dword ptr [eax+0x08], 0x7FFFFFFF
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x5Au)));  // 002BA3D1 mov ax, word ptr [ecx+0x5A]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA431;  // 002BA3D8 jz 0x002BA431
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA431;  // 002BA3DE jz 0x002BA431
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA400;  // 002BA3E3 jz 0x002BA400
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA400;  // 002BA3E9 jz 0x002BA400
    c.ecx = 0u;  // 002BA3EB xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002BA3ED mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002BA3F0 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002BA3F4 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002BA3F5 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002BA3F8 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx != 0) goto loc_002BA412;  // 002BA3FE jnz 0x002BA412
loc_002BA400:
    c.eax = 0u;  // 002BA400 xor eax, eax
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) + 1u));  // 002BA402 inc word ptr [eax+0x26]
    W32(c.eax + 0x4u, c.eax);  // 002BA406 mov [eax+0x04], eax
    W32(c.eax + 0x8u, 0x7FFFFFFFu);  // 002BA409 mov dword ptr [eax+0x08], 0x7FFFFFFF
    c.esi = Pop(c);  // 002BA410 pop esi
    return Ret(c);  // 002BA411 ret
loc_002BA412:
    c.edx = R32(c.ecx + 0x10u);  // 002BA412 mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002BA415 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002BA41A shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002BA41D add eax, edx
    W16(c.eax + 0x26u, uint16_t(uint32_t(R16(c.eax + 0x26u)) + 1u));  // 002BA41F inc word ptr [eax+0x26]
    W32(c.eax + 0x4u, 0x0u);  // 002BA423 mov dword ptr [eax+0x04], 0x00
    W32(c.eax + 0x8u, 0x7FFFFFFFu);  // 002BA42A mov dword ptr [eax+0x08], 0x7FFFFFFF
loc_002BA431:
    c.esi = Pop(c);  // 002BA431 pop esi
loc_002BA432:
    return Ret(c);  // 002BA432 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BA360) { decomp::exact::Sentient_ClaimNodeIndefinitely(ctx); }
