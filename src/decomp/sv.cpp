// The server (Q3's sv_*.c): the end of a game frame, the skill settings and the clip handles of entities. The game
// module is a VM record at 0x0095f50c (gvm), called through VM_Call (0x002a84e0, the record in edx); 0x00927e8c is
// the server static.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

constexpr uint32_t kGvm = 0x0095F50C;          // the game module's VM record
constexpr uint32_t kServerStatic = 0x00927E8C;
constexpr uint32_t kVmCall = 0x002A84E0;       // VM_Call(edx vm; command, arguments...)
constexpr uint32_t kCvarSet = 0x0029C030;      // Cvar_Set2(name, value, force)
constexpr uint32_t kVa = 0x002A93D0;           // va(format, ...)

// SV_EndGameFrame: with a server static, VM_Call(gvm, 0x15), SV_SendClientMessages (0x002e4750, the static in
// ebx), 0x0092f548 = 0. eax as the game leaves it
uint32_t SV_EndGameFrame() {
    if (!title_global<uint32_t>(kServerStatic)) return 0;
    // the game saves ebx first: VM_Call sees it above its command, and SV_SendClientMessages runs below it
    struct EspGuard {
        uint32_t entry = t_ctx->esp;
        ~EspGuard() { t_ctx->esp = entry; }
    } keep;
    t_ctx->esp -= 4;
    at<uint32_t>(t_ctx->esp, 0) = t_ctx->ebx;
    CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x15});
    const uint32_t r = CallReg(&X86Context::ebx, title_global<uint32_t>(kServerStatic), 0x002E4750, {});
    title_global<uint32_t>(0x0092F548) = 0;
    return r;
}

// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
static uint32_t SetSkill(uint32_t health, uint32_t skill) {
    Call(kCvarSet, {0x00832FF8, health, 1});
    uint32_t r = Call(kCvarSet, {0x00832FEC, Call(kVa, {0x008325B8, skill}), 1});
    r = title_global<uint32_t>(0x0093F800);
    if (at<uint32_t>(r, 0x20)) r = Call(kCvarSet, {0x0082C89C, Call(kVa, {0x008325B8, 2}), 1});
    return r;
}

// SV_ClipHandleForEntity: the entity's clip model (+0xdc), else the temporary box model of its bounds (+0xe0
// mins, +0xf0 maxs, contents +0x134; a capsule when +0xd4 has 0x200)
uint32_t SV_ClipHandleForEntity(uint32_t ent) {
    const uint32_t model = at<uint32_t>(ent, 0xDC);
    if (model) return model;
    const uint32_t capsule = (at<uint32_t>(ent, 0xD4) & 0x200) ? 1u : 0u;
    return CallRegs(0x002CCC50, {{&X86Context::eax, ent + 0xF0}, {&X86Context::edx, capsule}},
                    {ent + 0xE0, at<uint32_t>(ent, 0x134)});
}

}  // namespace decomp

DECOMP_FUNC(002E6D80) {
    ctx.eax = decomp::SV_EndGameFrame();
    decomp::ReturnCdecl(ctx);
}

// easy, medium, hard
DECOMP_FUNC(002C5140) {
    ctx.eax = decomp::SetSkill(0x00832FE0, 2);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C51A0) {
    ctx.eax = decomp::SetSkill(0x00832FE4, 1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C5200) {
    ctx.eax = decomp::SetSkill(0x0083300C, 0);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(002CF830) {
    ctx.eax = decomp::SV_ClipHandleForEntity(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
