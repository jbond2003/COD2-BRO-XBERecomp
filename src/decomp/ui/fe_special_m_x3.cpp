// ui/fe_special: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00331260 (00331260): not in the symbol list
void Func_00331260(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00331260;
loc_0030FE50:
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0030FE50 mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_0030FE88;  // 0030FE57 jnz 0x0030FE88
    c.ecx = R32(0x95F454u);  // 0030FE59 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0030FE88;  // 0030FE61 jz 0x0030FE88
    c.eax = R32(c.ecx);  // 0030FE63 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x8u), 0x0030FE68);  // 0030FE65 call [eax+0x08]
    CallAt(c, 0x0030FCA0, 0x0030FE6D);  // 0030FE68 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0030FE6D mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0030FE78);  // 0030FE73 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0030FE78 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0030FE7E push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0030FE7F mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0030FE87);  // 0030FE82 call 0x0005E270
    c.ecx = Pop(c);  // 0030FE87 pop ecx
loc_0030FE88:
    return Ret(c);  // 0030FE88 ret
loc_00331260:
    SetLow8(c.eax, uint32_t(R8(0x8DCE55u)));  // 00331260 mov al, byte ptr [0x008DCE55]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 00331267 push edi
    c.edi = c.ecx;  // 00331268 mov edi, ecx
    if (ua != 0) goto loc_003312E2;  // 0033126A jnz 0x003312E2
    c.eax = R32(0x95F4CCu);  // 0033126C mov eax, [0x0095F4CC]
    c.edx = R32(c.eax);  // 00331271 mov edx, [eax]
    c.ecx = c.edx;  // 00331273 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00331275 and ecx, 0xFFF
    ua = c.ecx; ub = 0x200u;
    Push(c, c.esi);  // 00331281 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0033129D;  // 00331282 jnl 0x0033129D
    c.esi = R32(c.ecx * 8 + 0x962864u);  // 00331284 mov esi, [ecx*8+0x962864]
    c.edx = c.edx >> 12u;  // 0033128B shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0033129D;  // 00331290 jnz 0x0033129D
    c.edx = R32(c.ecx * 8 + 0x962860u);  // 00331292 mov edx, [ecx*8+0x962860]
    if (c.edx != 0) goto loc_003312A7;  // 0033129B jnz 0x003312A7
loc_0033129D:
    Push(c, 0x82CBE0u);  // 0033129D push 0x82CBE0
    CallAt(c, 0x002CE520, 0x003312A7);  // 003312A2 call 0x002CE520
loc_003312A7:
    c.esi = R32(c.edi + 0x38u);  // 003312A7 mov esi, [edi+0x38]
    if (c.esi == 0) goto loc_003312E1;  // 003312AC jz 0x003312E1
    SetLow8(c.eax, uint32_t(R8(0x95F46Cu)));  // 003312AE mov al, byte ptr [0x0095F46C]
    if ((c.eax & 0xFF) == 0) goto loc_003312DA;  // 003312B5 jz 0x003312DA
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003312B7 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) != 0) goto loc_003312DA;  // 003312BE jnz 0x003312DA
    CallAt(c, 0x00310010, 0x003312C5);  // 003312C0 call 0x00310010
    c.ecx = c.edi;  // 003312C5 mov ecx, edi
    CallAt(c, 0x00314C30, 0x003312CC);  // 003312C7 call 0x00314C30
    c.eax = R32(c.edi + 0x34u);  // 003312CC mov eax, [edi+0x34]
    if (c.eax == 0) goto loc_003312DA;  // 003312D1 jz 0x003312DA
    c.ecx = c.eax;  // 003312D3 mov ecx, eax
    c.eax = R32(c.ecx);  // 003312D5 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x003312DA);  // 003312D7 call [eax+0x3C]
loc_003312DA:
    c.esi = Pop(c);  // 003312DA pop esi
    c.edi = Pop(c);  // 003312DB pop edi
    goto loc_0030FE50;  // 003312DC jmp 0x0030FE50
loc_003312E1:
    c.esi = Pop(c);  // 003312E1 pop esi
loc_003312E2:
    c.edi = Pop(c);  // 003312E2 pop edi
    return Ret(c);  // 003312E3 ret
}

// Func_00333410 (00333410): not in the symbol list
void Func_00333410(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00333410 mov eax, [0x0095F900]
    Push(c, c.edi);  // 00333415 push edi
    Push(c, 0x1u);  // 00333416 push 0x01
    Push(c, 0x82DFEBu);  // 00333418 push 0x82DFEB
    Push(c, 0x0u);  // 0033341D push 0x00
    Push(c, 0x0u);  // 0033341F push 0x00
    Push(c, c.eax);  // 00333421 push eax
    c.eax = 0x82B01Cu;  // 00333422 mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x0033342C);  // 00333427 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033342C mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333431 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333434 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333438 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033343B setnz cl
    SetLow8(c.eax, 0x1u);  // 0033343E mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333440 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333448);  // 00333443 call 0x0031F4B0
    c.edi = Pop(c);  // 00333448 pop edi
    return Jump(c, 0x000D13F0);  // 00333449 jmp 0x000D13F0
}

// Func_00333450 (00333450): not in the symbol list
void Func_00333450(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F480u);  // 00333450 mov eax, [0x0095F480]
    Push(c, c.esi);  // 00333455 push esi
    c.esi = c.eax;  // 00333456 mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00333458 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00333464);  // 0033345F call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00333464 add esi, 0x04
    Push(c, c.esi);  // 00333467 push esi
    CallAt(c, 0x000D26F0, 0x0033346D);  // 00333468 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 0033346D add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00333472 pop esi
    if (ua == 0) {  // 00333473 jnz 0x003334AC
        Push(c, c.edi);  // 00333475 push edi
        Push(c, 0x1u);  // 00333476 push 0x01
        Push(c, 0x82DFEBu);  // 00333478 push 0x82DFEB
        Push(c, c.eax);  // 0033347D push eax
        Push(c, c.eax);  // 0033347E push eax
        c.eax = R32(0x95F900u);  // 0033347F mov eax, [0x0095F900]
        Push(c, c.eax);  // 00333484 push eax
        c.eax = 0x82ADF4u;  // 00333485 mov eax, 0x82ADF4
        CallAt(c, 0x003319E0, 0x0033348F);  // 0033348A call 0x003319E0
        c.eax = R32(0x95F900u);  // 0033348F mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 00333494 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 00333497 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 0033349B mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033349E setnz cl
        SetLow8(c.eax, 0x1u);  // 003334A1 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 003334A3 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x003334AB);  // 003334A6 call 0x0031F4B0
        c.edi = Pop(c);  // 003334AB pop edi
    }
    return Ret(c);  // 003334AC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00331260) { decomp::exact::Func_00331260(ctx); }
DECOMP_FUNC(00333410) { decomp::exact::Func_00333410(ctx); }
DECOMP_FUNC(00333450) { decomp::exact::Func_00333450(ctx); }
