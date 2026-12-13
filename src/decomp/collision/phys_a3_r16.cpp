// collision / phys, agent 3 round 16: small functions (0x2252E0, 0x225320, 0x225380, 0x226080).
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

// Phys_FindModelOwner (002252E0): (eax a key) the +0x50 word of the entry whose +0x54 matches in the table at 0x8DFDD0
// (count 0x8DFDD4), else of the first
void Phys_FindModelOwner(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x8DFDD4u);  // 002252E0 mov edx, [0x008DFDD4]
    c.eax = 0u;  // 002252E6 xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 002252EA push edi
    c.edi = R32(0x8DFDD0u);  // 002252EB mov edi, [0x008DFDD0]
    if (int32_t(ua) <= 0) goto loc_00225302;  // 002252F1 jle 0x00225302
    c.ecx = c.edi + 0x54u;  // 002252F3 lea ecx, [edi+0x54]
loc_002252F6:
    if (R32(c.ecx) == c.esi) goto loc_00225307;  // 002252F8 jz 0x00225307
    c.eax = c.eax + 1u;  // 002252FA inc eax
    c.ecx = c.ecx + 0x60u;  // 002252FB add ecx, 0x60
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002252F6;  // 00225300 jl 0x002252F6
loc_00225302:
    c.eax = R32(c.edi + 0x50u);  // 00225302 mov eax, [edi+0x50]
    c.edi = Pop(c);  // 00225305 pop edi
    return Ret(c);  // 00225306 ret
loc_00225307:
    c.eax = c.eax + c.eax * 2;  // 00225307 lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 0022530A shl eax, 0x05
    c.eax = R32(c.eax + c.edi * 1 + 0x50u);  // 0022530D mov eax, [eax+edi*1+0x50]
    c.edi = Pop(c);  // 00225311 pop edi
    return Ret(c);  // 00225312 ret
}

// Phys_FindModelIndex (00225320): (eax a key) +0x54 or +0x58 of the entry whose +0x50 matches, else -1
void Phys_FindModelIndex(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x8DFDD4u);  // 00225320 mov edx, [0x008DFDD4]
    c.eax = 0u;  // 00225326 xor eax, eax
    ua = c.edx;
    Push(c, c.esi);  // 0022532A push esi
    if (int32_t(ua) <= 0) goto loc_00225342;  // 0022532B jle 0x00225342
    c.esi = R32(0x8DFDD0u);  // 0022532D mov esi, [0x008DFDD0]
    c.ecx = c.esi + 0x50u;  // 00225333 lea ecx, [esi+0x50]
loc_00225336:
    if (R32(c.ecx) == c.edi) goto loc_00225347;  // 00225338 jz 0x00225347
    c.eax = c.eax + 1u;  // 0022533A inc eax
    c.ecx = c.ecx + 0x60u;  // 0022533B add ecx, 0x60
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00225336;  // 00225340 jl 0x00225336
loc_00225342:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00225342 or eax, 0xFFFFFFFF
loc_00225345:
    c.esi = Pop(c);  // 00225345 pop esi
    return Ret(c);  // 00225346 ret
loc_00225347:
    c.eax = c.eax + c.eax * 2;  // 00225347 lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 0022534A shl eax, 0x05
    c.ecx = c.eax + c.esi * 1;  // 0022534D lea ecx, [eax+esi*1]
    c.eax = R32(c.ecx + 0x54u);  // 00225350 mov eax, [ecx+0x54]
    if (c.eax != 0xFFFFFFFFu) goto loc_00225345;  // 00225356 jnz 0x00225345
    c.eax = R32(c.ecx + 0x58u);  // 00225358 mov eax, [ecx+0x58]
    c.esi = Pop(c);  // 0022535B pop esi
    return Ret(c);  // 0022535C ret
}

// Phys_FindBodyData (00225380): (eax a key) the +8 word of the body in the list at 0x8FCCF0 (count 0x8FCDE4) that
// matches, else 0
void Phys_FindBodyData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8FCDE4u);  // 00225380 mov ecx, [0x008FCDE4]
    c.eax = 0x8FCCF0u;  // 00225386 mov eax, 0x8FCCF0
    c.ecx = c.ecx * 4 + 0x8FCCF0u;  // 0022538B lea ecx, [ecx*4+0x8FCCF0]
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 00225394 push esi
    if (ua == ub) goto loc_002253A5;  // 00225395 jz 0x002253A5
loc_00225397:
    c.esi = R32(c.eax);  // 00225397 mov esi, [eax]
    if (R32(c.esi + 0x4u) == c.edx) goto loc_002253A9;  // 0022539C jz 0x002253A9
    c.eax = c.eax + 0x4u;  // 0022539E add eax, 0x04
    if (c.ecx != c.eax) goto loc_00225397;  // 002253A3 jnz 0x00225397
loc_002253A5:
    c.eax = 0u;  // 002253A5 xor eax, eax
    c.esi = Pop(c);  // 002253A7 pop esi
    return Ret(c);  // 002253A8 ret
loc_002253A9:
    c.eax = R32(c.eax);  // 002253A9 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 002253AB mov eax, [eax+0x08]
    c.esi = Pop(c);  // 002253AE pop esi
    return Ret(c);  // 002253AF ret
}

// Phys_AllBodiesAsleep (00226080): true when no body in the list at 0x8FCCF0 is awake
void Phys_AllBodiesAsleep(X86Context& c) {
    c.edx = R32(0x8FCDE4u);  // 00226080 mov edx, [0x008FCDE4]
    c.eax = 0x8FCCF0u;  // 00226086 mov eax, 0x8FCCF0
    c.edx = c.edx * 4 + 0x8FCCF0u;  // 0022608B lea edx, [edx*4+0x8FCCF0]
    if (c.edx == c.eax) goto loc_002260B0;  // 00226094 jz 0x002260B0
loc_00226096:
    c.ecx = R32(c.eax);  // 00226096 mov ecx, [eax]
    if (R32(c.ecx + 0x4u) == c.esi) {  // 0022609B jnz 0x002260A9
        c.ecx = R32(c.ecx + 0x8u);  // 0022609D mov ecx, [ecx+0x08]
        if ((uint32_t(R8(c.ecx + 0x144u)) & 0x4u) == 0) goto loc_002260B3;  // 002260A7 jz 0x002260B3
    }
    c.eax = c.eax + 0x4u;  // 002260A9 add eax, 0x04
    if (c.edx != c.eax) goto loc_00226096;  // 002260AE jnz 0x00226096
loc_002260B0:
    SetLow8(c.eax, 0x1u);  // 002260B0 mov al, 0x01
    return Ret(c);  // 002260B2 ret
loc_002260B3:
    SetLow8(c.eax, 0u);  // 002260B3 xor al, al
    return Ret(c);  // 002260B5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002252E0) { decomp::Phys_FindModelOwner(ctx); }
DECOMP_FUNC(00225320) { decomp::Phys_FindModelIndex(ctx); }
DECOMP_FUNC(00225380) { decomp::Phys_FindBodyData(ctx); }
DECOMP_FUNC(00226080) { decomp::Phys_AllBodiesAsleep(ctx); }
