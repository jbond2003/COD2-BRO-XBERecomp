// effects / fx_cmd: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

// ---- from fx.cpp ----
// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};
}  // namespace

// an effect instance (eax) set up for an owner (ecx), with the next serial number (0x95f5b8, never 0 in it)
void FxInstance_Init(uint32_t instance, uint32_t owner) {
    at<uint32_t>(instance, 0x44) = owner;
    const uint32_t serial = title_global<uint32_t>(0x0095F5B8) + 1;
    at<uint32_t>(instance, 0x4C) = serial;
    title_global<uint32_t>(0x0095F5B8) = serial;
    at<uint32_t>(instance, 0) = 0;
    at<uint32_t>(instance, 0x48) = 0;
    at<uint32_t>(instance, 0x50) = 0;
    at<uint32_t>(instance, 0x50) = 2;
    if (at<uint32_t>(instance, 0x4C) == 0) at<uint32_t>(instance, 0x4C) = 1;
}

// a command's placement (eax) set to the identity quaternion (0x82e290) twice and no owner (-1)
void FXCmd_InitPlacement(uint32_t placement) {
    for (uint32_t i = 0; i < 16; i += 4) {
        at<uint32_t>(placement, i) = title_global<uint32_t>(0x0082E290 + i);
        at<uint32_t>(placement, 0x10 + i) = title_global<uint32_t>(0x0082E290 + i);
    }
    at<uint32_t>(placement, 0x20) = 0xFFFFFFFF;
    t_ctx->ecx = placement + 0x10;
    t_ctx->edx = title_global<uint32_t>(0x0082E29C);
}

// an effect command record (ecx) constructed: counts and flags cleared, its placement (+0x1c0) set up, its name
// (+0x1fc, 0x11d5d0) emptied, its ids (+0x204, +0x208, +0x20e) none
uint32_t FXCmd_RecordCtor(uint32_t record) {
    StackDepth pushes(8);  // ebx, esi
    at<uint32_t>(record, 8) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 0x14) = 0;
    at<uint32_t>(record, 0x10) = 0;
    at<uint32_t>(record, 0xC) = 0;
    at<uint8_t>(record, 0x18) = 0;
    at<uint8_t>(record, 0xA8) = 0;
    at<uint8_t>(record, 0x134) = 0;
    FXCmd_InitPlacement(record + 0x1C0);
    at<uint32_t>(record, 0x1F0) = 0;
    CallRegs(0x0011D5D0, {{&X86Context::eax, record + 0x1C0}, {&X86Context::ecx, record + 0x1FC},
                          {&X86Context::ebx, 0}, {&X86Context::esi, record}},
             {0});
    at<uint16_t>(record, 0x20C) = 0;
    at<uint32_t>(record, 8) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 0x14) = 0;
    at<uint32_t>(record, 0x10) = 0;
    at<uint32_t>(record, 0xC) = 0;
    at<uint32_t>(record, 0x1F0) = 0;
    at<uint32_t>(record, 0x204) = 0xFFFFFFFF;
    at<uint16_t>(record, 0x20E) = 0xFFFF;
    at<uint32_t>(record, 0x208) = 0xFFFFFFFF;
    at<uint32_t>(record, 0x1F8) = 0;
    at<uint16_t>(record, 0x20C) = 0;
    at<uint32_t>(record, 0x200) = 0;
    return record;
}

// an effect command queue (esi) constructed: its counts cleared, its 64 records (from +0x920, 0x210 bytes each)
// constructed (0x23cf0) and its 32 pairs (from +0x8d2c) cleared
uint32_t FXCmdQueue_Ctor(uint32_t queue) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, ebp, edi
    at<uint32_t>(queue, 0) = 0;
    at<uint32_t>(queue, 0x804) = 0;
    at<uint32_t>(queue, 0x910) = 0;
    for (uint32_t i = 0; i < 0x40; i++) {
        const uint32_t record = queue + 0x920 + i * 0x210;
        CallRegs(0x00023CF0, {{&X86Context::ecx, record}, {&X86Context::edi, record}, {&X86Context::ebx, 0x40 - i},
                              {&X86Context::ebp, 0}},
                 {});
    }
    at<uint32_t>(queue, 0x8D20) = 0;
    at<uint32_t>(queue, 0x8D28) = 0;
    for (uint32_t i = 0; i < 0x20; i++) {
        at<uint32_t>(queue, 0x8D2C + i * 8) = 0;
        at<uint32_t>(queue, 0x8D30 + i * 8) = 0;
    }
    at<uint32_t>(queue, 0x8D24) = 0;
    ctx.ecx = 0;
    return queue;
}

// a spawn command (ebx) copied from another: its body and placement word for word, its name (+0x1fc) through the
// script string copy (0x11d600), then its ids
uint32_t FxSpawnCmd_Copy(uint32_t to, uint32_t from) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebp, esi, edi
    for (uint32_t i = 0; i < 0x6F * 4; i += 4) at<uint32_t>(to, i) = at<uint32_t>(from, i);
    for (uint32_t i = 0; i < 0xC * 4; i += 4) at<uint32_t>(to, 0x1C0 + i) = at<uint32_t>(from, 0x1C0 + i);
    at<uint32_t>(to, 0x1F0) = at<uint32_t>(from, 0x1F0);
    at<uint32_t>(to, 0x1F4) = at<uint32_t>(from, 0x1F4);
    at<uint32_t>(to, 0x1F8) = at<uint32_t>(from, 0x1F8);
    CallRegs(0x0011D600, {{&X86Context::eax, from + 0x1FC}, {&X86Context::ecx, to + 0x1FC},
                          {&X86Context::edx, at<uint32_t>(from, 0x1F8)}, {&X86Context::esi, from + 0x1F0},
                          {&X86Context::edi, to + 0x1F0}, {&X86Context::ebp, from}},
             {from + 0x1FC});
    at<uint32_t>(to, 0x200) = at<uint32_t>(from, 0x200);
    at<uint32_t>(to, 0x204) = at<uint32_t>(from, 0x204);
    at<uint32_t>(to, 0x208) = at<uint32_t>(from, 0x208);
    at<uint16_t>(to, 0x20C) = at<uint16_t>(from, 0x20C);
    at<uint16_t>(to, 0x20E) = at<uint16_t>(from, 0x20E);
    ctx.ecx = (at<uint32_t>(from, 0x200) & 0xFFFF0000u) | at<uint16_t>(from, 0x20C);
    ctx.edx = (at<uint32_t>(from, 0x204) & 0xFFFF0000u) | at<uint16_t>(from, 0x20E);
    return to;
}
uint32_t FX_CallComponentsById(uint32_t list, uint32_t id, uint32_t slot, uint32_t a, uint32_t b, bool two);
}  // namespace

// the instance in eax, the owner in ecx
DECOMP_FUNC(00296D80) {
    decomp::FxInstance_Init(ctx.eax, ctx.ecx);
    ctx.ecx = 2;
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the placement in eax
DECOMP_FUNC(00023A70) {
    decomp::FXCmd_InitPlacement(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the record in ecx; the record in eax
DECOMP_FUNC(00023CF0) {
    ctx.eax = decomp::FXCmd_RecordCtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the queue in esi; the queue in eax
DECOMP_FUNC(0029FBD0) {
    ctx.eax = decomp::FXCmdQueue_Ctor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the command in ebx, the one copied on the stack (ret 4); the command in eax
DECOMP_FUNC(00024520) {
    ctx.eax = decomp::FxSpawnCmd_Copy(ctx.ebx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list, the id and two values on the stack (ret 0x10): each matching effect's components' +8
DECOMP_FUNC(00296B80) {
    ctx.eax = decomp::FX_CallComponentsById(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 8, decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3), true);
    ctx.esp += 4 + 0x10;
}

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Res_Destruct_296DE0 (00296DE0): the vtable set to 0x837728, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296DE0(X86Context& c) {
    W32(c.ecx, 0x837728u);
    return Jump(c, 0x0028D7D0);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00296DE0) { decomp::Res_Destruct_296DE0(ctx); }
