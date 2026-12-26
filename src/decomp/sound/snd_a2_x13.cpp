// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SndBankList_IsLoaded (002BDBD0)
// whether the wave bank set named by `key` (8 words) of a manager (eax: count +8, 0x84-byte sets from +0xc, the key
// first, six states from +0x24) is loaded: al 0 when its states hold a 1 or 3, else 1 (also for no such set); the
// other bytes of eax as the code leaves them. stdcall
void SndBankList_IsLoaded(X86Context& c) {
    Push(c, c.ebx);  // 002BDBD0 push ebx
    c.ebx = R32(c.eax + 0x8u);  // 002BDBD1 mov ebx, [eax+0x08]
    Push(c, c.ebp);  // 002BDBD4 push ebp
    Push(c, c.esi);  // 002BDBD5 push esi
    Push(c, c.edi);  // 002BDBD6 push edi
    c.edi = 0u;  // 002BDBD7 xor edi, edi
    if (int32_t(c.ebx) <= 0) goto loc_002BDC6E;  // 002BDBDB jle 0x002BDC6E
    c.esi = R32(c.esp + 0x14u);  // 002BDBE1 mov esi, [esp+0x14]
    c.edx = c.eax + 0xCu;  // 002BDBE5 lea edx, [eax+0x0C]
    c.eax = c.eax - c.esi;  // 002BDBE8 sub eax, esi
    c.eax = c.eax + 0xCu;  // 002BDBEA add eax, 0x0C
    c.esi = c.eax;  // 002BDBED mov esi, eax
loc_002BDBF0:
    c.eax = R32(c.esp + 0x14u);  // 002BDBF0 mov eax, [esp+0x14]
    c.ecx = 0u;  // 002BDBF4 xor ecx, ecx
loc_002BDBF6:
    c.ebp = R32(c.esi + c.eax * 1);  // 002BDBF6 mov ebp, [esi+eax*1]
    if (c.ebp != R32(c.eax)) goto loc_002BDC5D;  // 002BDBFB jnz 0x002BDC5D
    c.ecx = c.ecx + 1u;  // 002BDBFD inc ecx
    c.eax = c.eax + 0x4u;  // 002BDBFE add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_002BDBF6;  // 002BDC04 jl 0x002BDBF6
    c.eax = R32(c.edx + 0x24u);  // 002BDC06 mov eax, [edx+0x24]
    if (c.eax == 0x1u) goto loc_002BDC54;  // 002BDC0C jz 0x002BDC54
    if (c.eax == 0x3u) goto loc_002BDC54;  // 002BDC11 jz 0x002BDC54
    c.eax = R32(c.edx + 0x28u);  // 002BDC13 mov eax, [edx+0x28]
    if (c.eax == 0x1u) goto loc_002BDC54;  // 002BDC19 jz 0x002BDC54
    if (c.eax == 0x3u) goto loc_002BDC54;  // 002BDC1E jz 0x002BDC54
    c.eax = R32(c.edx + 0x2Cu);  // 002BDC20 mov eax, [edx+0x2C]
    if (c.eax == 0x1u) goto loc_002BDC54;  // 002BDC26 jz 0x002BDC54
    if (c.eax == 0x3u) goto loc_002BDC54;  // 002BDC2B jz 0x002BDC54
    c.eax = R32(c.edx + 0x30u);  // 002BDC2D mov eax, [edx+0x30]
    if (c.eax == 0x1u) goto loc_002BDC54;  // 002BDC33 jz 0x002BDC54
    if (c.eax == 0x3u) goto loc_002BDC54;  // 002BDC38 jz 0x002BDC54
    c.eax = R32(c.edx + 0x34u);  // 002BDC3A mov eax, [edx+0x34]
    if (c.eax == 0x1u) goto loc_002BDC54;  // 002BDC40 jz 0x002BDC54
    if (c.eax == 0x3u) goto loc_002BDC54;  // 002BDC45 jz 0x002BDC54
    c.edx = R32(c.edx + 0x38u);  // 002BDC47 mov edx, [edx+0x38]
    if (c.edx == 0x1u) goto loc_002BDC54;  // 002BDC4D jz 0x002BDC54
    if (c.edx != 0x3u) goto loc_002BDC6E;  // 002BDC52 jnz 0x002BDC6E
loc_002BDC54:
    c.edi = Pop(c);  // 002BDC54 pop edi
    c.esi = Pop(c);  // 002BDC55 pop esi
    c.ebp = Pop(c);  // 002BDC56 pop ebp
    SetLow8(c.eax, 0u);  // 002BDC57 xor al, al
    c.ebx = Pop(c);  // 002BDC59 pop ebx
    return Ret(c, 0x4);  // 002BDC5A ret 0x04
loc_002BDC5D:
    c.edi = c.edi + 1u;  // 002BDC5D inc edi
    c.edx = c.edx + 0x84u;  // 002BDC5E add edx, 0x84
    c.esi = c.esi + 0x84u;  // 002BDC64 add esi, 0x84
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002BDBF0;  // 002BDC6C jl 0x002BDBF0
loc_002BDC6E:
    c.edi = Pop(c);  // 002BDC6E pop edi
    c.esi = Pop(c);  // 002BDC6F pop esi
    c.ebp = Pop(c);  // 002BDC70 pop ebp
    SetLow8(c.eax, 0x1u);  // 002BDC71 mov al, 0x01
    c.ebx = Pop(c);  // 002BDC73 pop ebx
    return Ret(c, 0x4);  // 002BDC74 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BDBD0) { decomp::exact::SndBankList_IsLoaded(ctx); }
