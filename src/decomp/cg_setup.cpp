// The client game's leftovers, decompiled: the ammo HUD set up from its panel, the bomber map drawn, the effects
// restarted, and the client game shut down.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// the game's stack depth for the life of the scope with its registers pushed, as the function's own pushes do
struct Frame {
    uint32_t saved;
    Frame(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (const uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Frame() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// HudCompAmmo_Setup (thiscall; the HUD panel on the stack, ret 4): the "hudammo" picture of the panel's pictures
// (0x321650, the panel in eax) kept at +8; the "clipammo" and "totalammo" texts (0x3215c0, the name in ebx) at +0xc
// and +0x10, each coloured 0xffb8b89b (+0x90) and scaled 0.6 (+0x60). The colour and the scale are built in the
// argument's own slot, as the game's code does; eax the last call's
uint32_t HudCompAmmo_Setup(uint32_t comp, uint32_t panel) {
    X86Context& c = *t_ctx;
    const uint32_t slot = c.esp + 4;
    Frame frame({c.ebx, c.esi, c.edi});
    at<uint32_t>(comp, 8) = CallRegs(0x00321650, {{&X86Context::eax, panel}}, {0x0082DEF4});  // "hudammo"
    const uint32_t clip = CallReg(&X86Context::ebx, 0x0082DEE8, 0x003215C0, {panel});    // "clipammo"
    kernel::W32(slot, 0xFFB8B89B);
    at<uint32_t>(comp, 0xC) = clip;
    VCall(clip, 0x90, {0xFFB8B89B});
    VCall(at<uint32_t>(comp, 0xC), 0x60, {0x3F19999A});
    const uint32_t total = CallReg(&X86Context::ebx, 0x0082DEDC, 0x003215C0, {panel});  // "totalammo"
    kernel::W32(slot, 0xFFB8B89B);
    at<uint32_t>(comp, 0x10) = total;
    VCall(total, 0x90, {0xFFB8B89B});
    kernel::W32(slot, 0x3F19999A);
    return VCall(at<uint32_t>(comp, 0x10), 0x60, {0x3F19999A});
}

// the draw state reset for a pass of 2D pictures: 0x62fc0, 0x5e430, 0x5e4b0 and 0x5e490, each with 0
void ResetDrawState() {
    Call(0x00062FC0, {0});
    Call(0x0005E430, {0});
    Call(0x0005E4B0, {0});
    Call(0x0005E490, {0});
}

// HudCompBomberMap_Draw (thiscall): while shown (+4) and with its map (+0x30): the map, then its ten markers (+8..)
// drawn (+0x44), the draw state popped (0x5e730); then its three overlay pictures (+0x34, +0x38, +0x3c) the same
// way. eax the last call's, else as the tests leave it
uint32_t HudCompBomberMap_Draw(uint32_t comp, uint32_t eax) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi});
    if (at<uint8_t>(comp, 4) == 0) return (eax & ~0xFFu);
    if (at<uint32_t>(comp, 0x30) == 0) return 0;
    Frame regs({c.ebx, c.edi});
    ResetDrawState();
    VCall(at<uint32_t>(comp, 0x30), 0x44);
    for (uint32_t i = 0; i < 10; i++) VCall(at<uint32_t>(comp, 8 + i * 4), 0x44);
    Call(0x0005E730, {});
    ResetDrawState();
    VCall(at<uint32_t>(comp, 0x34), 0x44);
    VCall(at<uint32_t>(comp, 0x38), 0x44);
    VCall(at<uint32_t>(comp, 0x3C), 0x44);
    return Call(0x0005E730, {});
}

// CG_FxRestart_f: the effect pool set up again, the effects cleared, the particle system reset and the effects'
// lights freed; eax the last call's
uint32_t CG_FxRestart_f() {
    Call(0x0023B800, {});  // FX_InitEffectPool
    Call(0x0023B6D0, {});  // FX_ClearEffects
    Call(0x00094170, {});  // FX_ResetParticleSystem
    return Call(0x00236AA0, {});  // FX_FreeAllEffectLights
}

// CG_Shutdown: the sound's world volume (0xc5390) set to 0, the weapon models freed, the loaded map's buffer
// (0x95f59c, while its state 0x95f5a0 is 2) freed and both cleared, then the client game's effect system shut
// (0x95300 on 0x9099a8); eax that call's
uint32_t CG_Shutdown() {
    Call(0x000C5390, {0});
    Call(0x0027C290, {});  // CG_FreeWeaponModels
    if (title_global<uint32_t>(0x0095F5A0) == 2) {
        Call(0x000428D0, {title_global<uint32_t>(0x0095F59C)});  // Z_Free
        title_global<uint32_t>(0x0095F59C) = 0;
        title_global<uint32_t>(0x0095F5A0) = 0;
    }
    return CallReg(&X86Context::ecx, 0x009099A8, 0x00095300, {});
}

}  // namespace
}  // namespace decomp

// the component in ecx; the panel on the stack (ret 4)
DECOMP_FUNC(003244C0) {
    ctx.eax = decomp::HudCompAmmo_Setup(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx
DECOMP_FUNC(00310D60) {
    ctx.eax = decomp::HudCompBomberMap_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027AD20) {
    ctx.eax = decomp::CG_FxRestart_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027CC30) {
    ctx.eax = decomp::CG_Shutdown();
    decomp::ReturnCdecl(ctx);
}
