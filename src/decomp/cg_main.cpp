// The client game's setup and commands: config strings and server info, cvars, console commands and the scores
// toggle.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kTime = 0x0097253C;        // cg.time
constexpr uint32_t kPrintf = 0x00277660;      // CG_Printf(format, ...)
constexpr uint32_t kCvarUpdate = 0x00296EC0;  // Cvar_Update(ebx vmCvar)

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

}  // namespace

// "+scores" released: the scores (0x973a78) hidden, the time noted (0x973a7c)
void CG_ScoresUp_f() {
    if (title_global<uint32_t>(0x00973A78) == 0) return;
    title_global<uint32_t>(0x00973A78) = 0;
    title_global<uint32_t>(0x00973A7C) = title_global<uint32_t>(kTime);
}

// "+scores" pressed: the scores shown, with the time, when the cvar 0x835390 is 0 or 0x93fcd8's +0x20 is set
void CG_ScoresDown_f() {
    const uint32_t cvar = Call(0x0029C2D0, {0x00835390, 0x0082E098, 0});  // Cvar_Get
    if (!(at<float>(cvar, 0x1C) == g(0x0083EAFC)) && at<uint32_t>(title_global<uint32_t>(0x0093FCD8), 0x20) == 0)
        return;
    if (title_global<uint32_t>(0x00973A78) != 0) return;
    title_global<uint32_t>(0x00973A78) = 1;
    title_global<uint32_t>(0x00973A7C) = title_global<uint32_t>(kTime);
}

// "viewpos": the view origin (0x972bb0) and yaw (0x972bf4) printed as whole numbers
void CG_Viewpos_f() {
    Call(kPrintf, {0x00839C0C, uint32_t(sse_cvtt(g(0x00972BB0))), uint32_t(sse_cvtt(g(0x00972BB4))),
                   uint32_t(sse_cvtt(g(0x00972BB8))), uint32_t(sse_cvtt(g(0x00972BF4)))});
}

// CG_Argv: the n-th word of the command line (or "") copied into 0x98b958 (255 bytes, terminated)
uint32_t CG_Argv(uint32_t n) {
    const uint32_t word =
        n >= title_global<uint32_t>(0x00934248) ? 0x0082DFEB : title_global<uint32_t>(0x0092DF90 + n * 4);
    Call(0x001EED80, {0x0098B958, word, 0xFF});  // strncpy
    title_global<uint8_t>(0x0098BA57) = 0;
    return 0x0098B958;
}

// Cvar_Update for every vmCvar of cgameCvarTable (0x8d9d60, 0x89 entries of 16 bytes)
void CG_UpdateCvars() {
    StackDepth pushes(12);
    for (uint32_t i = 0; i < 0x89; i++) {
        const uint32_t vm_cvar = title_global<uint32_t>(0x008D9D60 + i * 0x10);
        if (vm_cvar != 0) CallReg(&X86Context::ebx, vm_cvar, kCvarUpdate, {});
    }
}

}  // namespace decomp

DECOMP_FUNC(002766A0) {
    decomp::CG_ScoresUp_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027AF70) {
    decomp::CG_ScoresDown_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279FB0) {
    decomp::CG_Viewpos_f();
    decomp::ReturnCdecl(ctx);
}

// n in eax; the word in eax
DECOMP_FUNC(002794B0) {
    ctx.eax = decomp::CG_Argv(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279500) {
    decomp::CG_UpdateCvars();
    decomp::ReturnCdecl(ctx);
}
