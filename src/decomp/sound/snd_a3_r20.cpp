// sound / snd, agent 3 round 20: small functions (0x31E5E0).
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

// SND_StepVolumeSetting (0031E5E0): (esi the screen) the +0x40 value stepped by the input and clamped, then 0x31E3B0
// tail-called
void SND_StepVolumeSetting(X86Context& c) {
    uint32_t ua = 0;
    if (uint32_t(R16(c.esi + 0x22u)) == 0x0u) {  // 0031E5E5 jnz 0x0031E62D
        c.ecx = R32(c.esi + 0x40u);  // 0031E5E7 mov ecx, [esi+0x40]
        c.eax = 0u;  // 0031E5EA xor eax, eax
        SetLow8(c.eax, ((c.edx & 0xFF) != 0) ? 1u : 0u);  // 0031E5EE setnz al
        c.eax = c.eax + c.eax * 1 - 0x1u;  // 0031E5F1 lea eax, [eax+eax*1-0x01]
        c.ecx = c.ecx + c.eax;  // 0031E5F5 add ecx, eax
        ua = c.ecx;
        W32(c.esi + 0x40u, c.ecx);  // 0031E5F7 mov [esi+0x40], ecx
        c.eax = c.ecx;  // 0031E5FA mov eax, ecx
        if (int32_t(ua) < 0) {  // 0031E5FC jns 0x0031E60C
            W32(c.esi + 0x40u, 0x0u);  // 0031E5FE mov dword ptr [esi+0x40], 0x00
            c.eax = c.esi;  // 0031E605 mov eax, esi
            return Jump(c, 0x0031E3B0);  // 0031E607 jmp 0x0031E3B0
        }
        if (int32_t(c.eax) > int32_t(0x32u)) {  // 0031E60F jle 0x0031E61F
            W32(c.esi + 0x40u, 0x32u);  // 0031E611 mov dword ptr [esi+0x40], 0x32
            c.eax = c.esi;  // 0031E618 mov eax, esi
            return Jump(c, 0x0031E3B0);  // 0031E61A jmp 0x0031E3B0
        }
        c.edx = R32(c.esi);  // 0031E61F mov edx, [esi]
        c.ecx = c.esi;  // 0031E621 mov ecx, esi
        CallAt(c, R32(c.edx + 0x14u), 0x0031E626);  // 0031E623 call [edx+0x14]
        c.eax = c.esi;  // 0031E626 mov eax, esi
        return Jump(c, 0x0031E3B0);  // 0031E628 jmp 0x0031E3B0
    }
    return Ret(c);  // 0031E62D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0031E5E0) { decomp::SND_StepVolumeSetting(ctx); }
