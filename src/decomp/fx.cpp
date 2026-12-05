// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// a system (ecx) told to stop: flag 1 of +0x4c
void FxSystem_Stop(uint32_t system) { at<uint32_t>(system, 0x4C) |= 1; }

// the effects' random number index (0x90993c) back to 0, or to the saved one (0x909f04)
void FxRandom_Reset() { title_global<uint32_t>(0x0090993C) = 0; }
void FxRandom_Restore() { title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04); }

// a parameter block (ecx): value index of its array (+4) set
void FxParamBlock_Set(uint32_t block, uint32_t index, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0) = value_bits;
}

// an effect definition (ecx): the value (+8) of element `element` of its elements (+0x50, 0x3c bytes each)
void FxEffectDef_SetElementValue(uint32_t definition, uint32_t element, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(definition, 0x50), element * 0x3C + 8) = value_bits;
}

// whether emitter `index` of a system definition (ecx) is visible: bit 0 of its byte +0xc
uint32_t FxSystemDef_IsEmitterVisible(uint32_t definition, uint32_t index) {
    return at<uint8_t>(at<uint32_t>(definition, 0x50), index * 0x3C + 0xC) & 1;
}

// the global aps memory manager's (0x909f08) allocation and pool registration (thiscall, two arguments)
uint32_t apsAlloc(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BBA0, {a, b});
}
uint32_t apsAddPool(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BF50, {a, b});
}

// whether a component (eax) is delayed and its delay (+0x1c) is under 0x83eb4c (flag 1 of +0x2a); xmm0 left with
// the constant when the flag is set
uint32_t FxComponent_DelayDone(uint32_t component) {
    if ((at<uint8_t>(component, 0x2A) & 1) == 0) return 0;
    X86Xmm& x = t_ctx->xmm[0];
    x.f[0] = g(0x0083EB4C);
    x.u[1] = x.u[2] = x.u[3] = 0;
    return x.f[0] > at<float>(component, 0x1C) ? 1 : 0;
}

// whether the particle pool (0x909f64) has room for `count` more: its capacity (+8) less its use (+0xc)
uint32_t apsPool_HasRoom(int32_t count) {
    const uint32_t pool = title_global<uint32_t>(0x00909F64);
    return Wrap(at<uint32_t>(pool, 8) - at<uint32_t>(pool, 0xC)) >= count ? 1 : 0;
}

}  // namespace decomp

// the system in ecx
DECOMP_FUNC(00094800) {
    decomp::FxSystem_Stop(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B9C0) {
    decomp::FxRandom_Reset();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009BEC0) {
    ctx.eax = decomp::title_global<uint32_t>(0x00909F04);
    decomp::FxRandom_Restore();
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, the index and the value on the stack (ret 8); eax the array, ecx the index, xmm0 the value
DECOMP_FUNC(0009C330) {
    const uint32_t index = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t array = decomp::at<uint32_t>(ctx.ecx, 4);
    decomp::FxParamBlock_Set(ctx.ecx, index, value);
    ctx.eax = array;
    ctx.ecx = index;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 8;
}

// the definition in ecx, the element and the value on the stack (ret 8)
DECOMP_FUNC(00096460) {
    const uint32_t element = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t elements = decomp::at<uint32_t>(ctx.ecx, 0x50);
    decomp::FxEffectDef_SetElementValue(ctx.ecx, element, value);
    ctx.eax = element * 0x3C;
    ctx.ecx = elements;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 8;
}

// the definition in ecx, the index on the stack (ret 4); the answer in eax
DECOMP_FUNC(000965A0) {
    const uint32_t index = decomp::Arg(ctx, 0);
    const uint32_t elements = decomp::at<uint32_t>(ctx.ecx, 0x50);
    ctx.eax = decomp::FxSystemDef_IsEmitterVisible(ctx.ecx, index);
    ctx.ecx = elements;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009BE80) {
    ctx.eax = decomp::apsAlloc(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009C050) {
    ctx.eax = decomp::apsAddPool(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the component in eax; the answer in eax
DECOMP_FUNC(00024200) {
    ctx.eax = decomp::FxComponent_DelayDone(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the count on the stack (ret 4); the answer in eax
DECOMP_FUNC(0009F220) {
    const uint32_t pool = decomp::title_global<uint32_t>(0x00909F64);
    ctx.eax = decomp::apsPool_HasRoom(int32_t(decomp::Arg(ctx, 0)));
    ctx.ecx = decomp::at<uint32_t>(pool, 8) - decomp::at<uint32_t>(pool, 0xC);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 4;
}
