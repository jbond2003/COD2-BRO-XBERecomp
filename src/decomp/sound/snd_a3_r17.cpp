// sound / snd, agent 3 round 17: small functions (0x2ADC50, 0x2ADF90).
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

// SND_FindChannel (002ADC50): (esi the channels) the 0x30-byte channel that matches, else 0
void SND_FindChannel(X86Context& c) {
    c.eax = 0u;  // 002ADC50 xor eax, eax
    c.ecx = c.esi;  // 002ADC52 mov ecx, esi
loc_002ADC54:
    if (R32(c.ecx) != c.edx) {  // 002ADC56 jz 0x002ADC66
        c.eax = c.eax + 1u;  // 002ADC58 inc eax
        c.ecx = c.ecx + 0x30u;  // 002ADC59 add ecx, 0x30
        if (c.eax < 0x200u) goto loc_002ADC54;  // 002ADC61 jb 0x002ADC54
        c.eax = 0u;  // 002ADC63 xor eax, eax
        return Ret(c);  // 002ADC65 ret
    }
    c.eax = c.eax + c.eax * 2;  // 002ADC66 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002ADC69 shl eax, 0x04
    c.eax = c.eax + c.esi;  // 002ADC6C add eax, esi
    return Ret(c);  // 002ADC6E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002ADC50) { decomp::SND_FindChannel(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SND_GetChannelName (002ADF90): (eax the channel kind) its name string
static void SND_GetChannelName(X86Context& c) {
    if (c.eax > 0x5u) goto loc_002ADFC0;  // 002ADF93 jnbe 0x002ADFC0
    switch (R32(c.eax * 4 + 0x2ADFC8u)) {  // 002ADF95 jmp [eax*4+0x2ADFC8]
    case 0x2ADF9Cu: goto loc_002ADF9C;
    case 0x2ADFA2u: goto loc_002ADFA2;
    case 0x2ADFA8u: goto loc_002ADFA8;
    case 0x2ADFAEu: goto loc_002ADFAE;
    case 0x2ADFB4u: goto loc_002ADFB4;
    case 0x2ADFBAu: goto loc_002ADFBA;
    default: return Jump(c, R32(c.eax * 4 + 0x2ADFC8u));
    }
loc_002ADF9C:
    c.eax = 0x8375C4u;  // 002ADF9C mov eax, 0x8375C4
    return Ret(c);  // 002ADFA1 ret
loc_002ADFA2:
    c.eax = 0x8375BCu;  // 002ADFA2 mov eax, 0x8375BC
    return Ret(c);  // 002ADFA7 ret
loc_002ADFA8:
    c.eax = 0x8375B4u;  // 002ADFA8 mov eax, 0x8375B4
    return Ret(c);  // 002ADFAD ret
loc_002ADFAE:
    c.eax = 0x8375ACu;  // 002ADFAE mov eax, 0x8375AC
    return Ret(c);  // 002ADFB3 ret
loc_002ADFB4:
    c.eax = 0x8375A4u;  // 002ADFB4 mov eax, 0x8375A4
    return Ret(c);  // 002ADFB9 ret
loc_002ADFBA:
    c.eax = 0x837594u;  // 002ADFBA mov eax, 0x837594
    return Ret(c);  // 002ADFBF ret
loc_002ADFC0:
    c.eax = 0x83757Cu;  // 002ADFC0 mov eax, 0x83757C
    return Ret(c);  // 002ADFC5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002ADF90) { decomp::exact::SND_GetChannelName(ctx); }
