// The client game's setup and commands: config strings and server info, cvars, console commands and the scores
// toggle.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kTime = 0x0097253C;             // cg.time
constexpr uint32_t kConfigStrings = 0x009606B8;     // cgs.gameState: a pointer per config string, its text 6 bytes in
constexpr uint32_t kPrintf = 0x00277660;            // CG_Printf(format, ...)
constexpr uint32_t kCvarUpdate = 0x00296EC0;        // Cvar_Update(ebx vmCvar)
constexpr uint32_t kInfoValueForKey = 0x002B8F50;   // Info_ValueForKey(ecx info, edi key)
constexpr uint32_t kAtof = 0x001EF056;              // atof(text): the result on the x87 stack

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a config string's text, 0 (the guest's address 0) when it is out of range or unset
uint32_t ConfigStringAt(uint32_t slot) {
    if (slot < kConfigStrings || slot >= kConfigStrings + 0x1000) return 0;
    const uint32_t p = title_global<uint32_t>(slot);
    return p != 0 ? p + 6 : 0;
}

// atof of a text, the x87 result taken off and kept as a float
float Atof(uint32_t text) {
    X86Context& ctx = *t_ctx;
    Call(kAtof, {text});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
}

// a config string's asset (a non-empty text) precached through the import at 0x9284f8 (text, 5)
void PrecacheAsset(uint32_t text) {
    if (at<uint8_t>(text, 0) != 0) Call(title_global<uint32_t>(0x009284F8), {text, 5});
}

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

// config string 11 as a number into 0x9730a4
void CG_ParseConfigStringFloat11() { title_global<float>(0x009730A4) = Atof(ConfigStringAt(kConfigStrings + 11 * 4)); }

// config string 9 as a number, handed to the import at 0x928520
void CG_ParseConfigStringFloat9() {
    const uint32_t entry = t_ctx->esp;
    StackDepth local(4);
    const float v = Atof(ConfigStringAt(kConfigStrings + 9 * 4));
    title_global<float>(entry - 4) = v;
    StackDepth atof_argument(4);  // left pushed: the import's call sits under it
    Call(title_global<uint32_t>(0x00928520), {Bits(v)});
}

// one config string's asset precached (index in eax, 0..0x3ff)
void CG_PrecacheConfigStringAsset(int32_t index) {
    PrecacheAsset(index >= 0 && index < 0x400 ? ConfigStringAt(kConfigStrings + uint32_t(index) * 4) : 0);
}

// the assets of config strings 0x2d4..0x3d3 precached
void CG_PrecacheConfigStringAssets() {
    StackDepth push_esi(4);
    for (uint32_t slot = 0x00961208; slot < 0x00961604; slot += 4) PrecacheAsset(ConfigStringAt(slot));
}

// Cvar_Update for every vmCvar of cgameCvarTable (0x8d9d60, 0x89 entries of 16 bytes)
void CG_UpdateCvars() {
    StackDepth pushes(12);
    for (uint32_t i = 0; i < 0x89; i++) {
        const uint32_t vm_cvar = title_global<uint32_t>(0x008D9D60 + i * 0x10);
        if (vm_cvar != 0) CallReg(&X86Context::ebx, vm_cvar, kCvarUpdate, {});
    }
}

// the server info (config string 0): its map name ("mapname", 0x835230) into cgs.mapname (0x9758c4, "maps/%s.d3dbsp")
void CG_ParseServerinfo() {
    const uint32_t info = ConfigStringAt(kConfigStrings);
    StackDepth pushes(8);
    const uint32_t name = CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00835230}}, {});
    CallRegs(0x002A9460,  // Com_sprintf(edi buffer, esi size; format, ...)
             {{&X86Context::esi, 0x80}, {&X86Context::edi, 0x009758C4}}, {0x00835224, name});
}

// config string 3's value of key 0x838d28 as a number (key 0x838d2c is looked up first and dropped)
int32_t CG_ParseInfoValueT() {
    const uint32_t info = ConfigStringAt(kConfigStrings + 3 * 4);
    StackDepth pushes(8);
    CallRegs(kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D2C}, {&X86Context::esi, info}},
             {});
    const uint32_t text = CallRegs(
        kInfoValueForKey, {{&X86Context::ecx, info}, {&X86Context::edi, 0x00838D28}, {&X86Context::esi, info}}, {});
    return int32_t(CallRegs(0x001EEB81, {{&X86Context::esi, info}, {&X86Context::edi, 0x00838D28}}, {text}));  // atoi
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

DECOMP_FUNC(0027ABB0) {
    decomp::CG_ParseConfigStringFloat11();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027AD70) {
    decomp::CG_ParseConfigStringFloat9();
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(0027AD40) {
    decomp::CG_PrecacheConfigStringAsset(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027B9A0) {
    decomp::CG_PrecacheConfigStringAssets();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00279500) {
    decomp::CG_UpdateCvars();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027ADA0) {
    decomp::CG_ParseServerinfo();
    decomp::ReturnCdecl(ctx);
}

// the number in eax
DECOMP_FUNC(0027AF30) {
    ctx.eax = uint32_t(decomp::CG_ParseInfoValueT());
    decomp::ReturnCdecl(ctx);
}
