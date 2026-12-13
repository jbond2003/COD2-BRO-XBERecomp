// effects / fx, agent 1 round 18: the particle component's small methods, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// FxComponent_BaseDeletingDtor (00023DE0): (ecx the component; flags, ret 4) the vtable set back to FxComponent's (0x83760C) and, with bit 0 of flags, the component freed (Z_Free); returns it
void FxComponent_BaseDeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00023DE5 push esi
    c.esi = c.ecx;  // 00023DE6 mov esi, ecx
    W32(c.esi, 0x83760Cu);  // 00023DE8 mov dword ptr [esi], 0x83760C
    if ((ua & ub) != 0) {  // 00023DEE jz 0x00023DF9
        Push(c, c.esi);  // 00023DF0 push esi
        CallAt(c, 0x000428D0, 0x00023DF6);  // 00023DF1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00023DF6 add esp, 0x04
    }
    c.eax = c.esi;  // 00023DF9 mov eax, esi
    c.esi = Pop(c);  // 00023DFB pop esi
    return Ret(c, 0x4);  // 00023DFC ret 0x04
}

// FxParticleComponent_Prewarm (00024230): (ecx the component; time, ret 4) its system (+0x2C, +4) run ahead (FxSystem_Prewarm, esi the system) when there is one
void FxParticleComponent_Prewarm(X86Context& c) {
    c.eax = R32(c.ecx + 0x2Cu);  // 00024230 mov eax, [ecx+0x2C]
    Push(c, c.esi);  // 00024233 push esi
    c.esi = R32(c.eax + 0x4u);  // 00024234 mov esi, [eax+0x04]
    if (c.esi != 0) {  // 00024239 jz 0x00024245
        c.ecx = R32(c.esp + 0x8u);  // 0002423B mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0002423F push ecx
        CallAt(c, 0x000240B0, 0x00024245);  // 00024240 call 0x000240B0
    }
    c.esi = Pop(c);  // 00024245 pop esi
    return Ret(c, 0x4);  // 00024246 ret 0x04
}

// FxParticleComponent_ClearFlag2 (00024250): (ecx the component) bit 1 of its emitter state's (+0x2C) flag byte +0x16 cleared; returns the flag byte's address
void FxParticleComponent_ClearFlag2(X86Context& c) {
    c.eax = R32(c.ecx + 0x2Cu);  // 00024250 mov eax, [ecx+0x2C]
    W8(c.eax + 0x16u, uint8_t(uint32_t(R8(c.eax + 0x16u)) & 0xFDu));  // 00024253 and byte ptr [eax+0x16], 0xFD
    c.eax = c.eax + 0x16u;  // 00024257 add eax, 0x16
    return Ret(c);  // 0002425A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00023DE0) { decomp::FxComponent_BaseDeletingDtor(ctx); }
DECOMP_FUNC(00024230) { decomp::FxParticleComponent_Prewarm(ctx); }
DECOMP_FUNC(00024250) { decomp::FxParticleComponent_ClearFlag2(ctx); }
