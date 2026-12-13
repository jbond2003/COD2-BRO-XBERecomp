// sound / snd, agent 3 round 21: small functions (0x2ADD60, 0x2ADF30).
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

// SND_IsVoiceState2 (002ADD60): (eax the voice) 0 for an empty voice, else 1 when SndVoice_GetState returns 2
void SND_IsVoiceState2(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADD60 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADD65 jnz 0x002ADD6A
        SetLow8(c.eax, 0u);  // 002ADD67 xor al, al
        return Ret(c);  // 002ADD69 ret
    }
    Push(c, c.eax);  // 002ADD6A push eax
    CallAt(c, 0x000C4400, 0x002ADD70);  // 002ADD6B call 0x000C4400
    c.eax = c.eax - 0x2u;  // 002ADD70 sub eax, 0x02
    c.esp = c.esp + 0x4u;  // 002ADD73 add esp, 0x04
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 002ADD76 neg eax; sbb eax, eax
    c.eax = c.eax + 1u;  // 002ADD7A inc eax
    return Ret(c);  // 002ADD7B ret
}

// SND_LoadBankBlocking (002ADF30): (eax the name) File_OpenRead and SndBank_LoadFromFile, then the file system pumped
// until the bank is loaded; -1 on failure
void SND_LoadBankBlocking(X86Context& c) {
    c.ecx = R32(0x95F6F4u);  // 002ADF30 mov ecx, [0x0095F6F4]
    Push(c, c.esi);  // 002ADF36 push esi
    Push(c, c.eax);  // 002ADF37 push eax
    Push(c, c.ecx);  // 002ADF38 push ecx
    CallAt(c, 0x000C9D40, 0x002ADF3E);  // 002ADF39 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 002ADF3E add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_002ADF84;  // 002ADF44 jz 0x002ADF84
    Push(c, 0x0u);  // 002ADF46 push 0x00
    Push(c, c.eax);  // 002ADF48 push eax
    Push(c, 0x0u);  // 002ADF49 push 0x00
    CallAt(c, 0x000C6180, 0x002ADF50);  // 002ADF4B call 0x000C6180
    c.esi = c.eax;  // 002ADF50 mov esi, eax
    c.esp = c.esp + 0xCu;  // 002ADF52 add esp, 0x0C
    if (c.esi == 0xFFFFFFFFu) goto loc_002ADF84;  // 002ADF58 jz 0x002ADF84
    Push(c, c.esi);  // 002ADF5A push esi
    CallAt(c, 0x000C5C20, 0x002ADF60);  // 002ADF5B call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002ADF60 add esp, 0x04
    if (c.eax == 0) goto loc_002ADF80;  // 002ADF65 jz 0x002ADF80
loc_002ADF67:
    if (int32_t(c.eax) < 0) goto loc_002ADF84;  // 002ADF67 jl 0x002ADF84 (flags of test eax, eax)
    CallAt(c, 0x000CA690, 0x002ADF6E);  // 002ADF69 call 0x000CA690
    CallAt(c, 0x000C3700, 0x002ADF73);  // 002ADF6E call 0x000C3700
    Push(c, c.esi);  // 002ADF73 push esi
    CallAt(c, 0x000C5C20, 0x002ADF79);  // 002ADF74 call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002ADF79 add esp, 0x04
    if (c.eax != 0) goto loc_002ADF67;  // 002ADF7E jnz 0x002ADF67
loc_002ADF80:
    c.eax = c.esi;  // 002ADF80 mov eax, esi
    c.esi = Pop(c);  // 002ADF82 pop esi
    return Ret(c);  // 002ADF83 ret
loc_002ADF84:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002ADF84 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 002ADF87 pop esi
    return Ret(c);  // 002ADF88 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002ADD60) { decomp::SND_IsVoiceState2(ctx); }
DECOMP_FUNC(002ADF30) { decomp::SND_LoadBankBlocking(ctx); }
