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
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void FXCmd_InitPlacement(X86Context& c) {
    c.edx = R32(0x82E290u);  // 00023A70 mov edx, [0x0082E290]
    c.ecx = c.eax;  // 00023A76 mov ecx, eax
    W32(c.ecx, c.edx);  // 00023A78 mov [ecx], edx
    c.edx = R32(0x82E294u);  // 00023A7A mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00023A80 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00023A83 mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 00023A89 mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00023A8C mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00023A92 mov [ecx+0x0C], edx
    c.edx = R32(0x82E290u);  // 00023A95 mov edx, [0x0082E290]
    c.ecx = c.eax + 0x10u;  // 00023A9B lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00023A9E mov [ecx], edx
    c.edx = R32(0x82E294u);  // 00023AA0 mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00023AA6 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00023AA9 mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 00023AAF mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00023AB2 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00023AB8 mov [ecx+0x0C], edx
    W32(c.eax + 0x20u, 0xFFFFFFFFu);  // 00023ABB mov dword ptr [eax+0x20], 0xFFFFFFFF
    return Ret(c);  // 00023AC2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00023A70) { decomp::exact::FXCmd_InitPlacement(ctx); }

// the record in ecx; the record in eax
DECOMP_FUNC(00023CF0) {
    ctx.eax = decomp::FXCmd_RecordCtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the queue in esi; the queue in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// an effect command queue (esi) constructed: its counts cleared, its 64 records (from +0x920, 0x210 bytes each)
// constructed (0x23cf0) and its 32 pairs (from +0x8d2c) cleared
static void FXCmdQueue_Ctor(X86Context& c) {
    Push(c, c.ebx);  // 0029FBD0 push ebx
    Push(c, c.ebp);  // 0029FBD1 push ebp
    c.ebp = 0u;  // 0029FBD2 xor ebp, ebp
    W32(c.esi, c.ebp);  // 0029FBD4 mov [esi], ebp
    Push(c, c.edi);  // 0029FBD6 push edi
    W32(c.esi + 0x804u, c.ebp);  // 0029FBD7 mov [esi+0x804], ebp
    W32(c.esi + 0x910u, c.ebp);  // 0029FBDD mov [esi+0x910], ebp
    c.edi = c.esi + 0x920u;  // 0029FBE3 lea edi, [esi+0x920]
    c.ebx = 0x40u;  // 0029FBE9 mov ebx, 0x40
    c.edi = c.edi;  // 0029FBEE mov edi, edi
loc_0029FBF0:
    c.ecx = c.edi;  // 0029FBF0 mov ecx, edi
    CallAt(c, 0x00023CF0, 0x0029FBF7);  // 0029FBF2 call 0x00023CF0
    c.edi = c.edi + 0x210u;  // 0029FBF7 add edi, 0x210
    c.ebx = c.ebx - 1u;  // 0029FBFD dec ebx
    if (c.ebx != 0) goto loc_0029FBF0;  // 0029FBFE jnz 0x0029FBF0
    W32(c.esi + 0x8D20u, c.ebp);  // 0029FC00 mov [esi+0x8D20], ebp
    W32(c.esi + 0x8D28u, c.ebp);  // 0029FC06 mov [esi+0x8D28], ebp
    c.eax = c.esi + 0x8D2Cu;  // 0029FC0C lea eax, [esi+0x8D2C]
    c.ecx = 0x20u;  // 0029FC12 mov ecx, 0x20
loc_0029FC17:
    W32(c.eax, c.ebp);  // 0029FC17 mov [eax], ebp
    W32(c.eax + 0x4u, c.ebp);  // 0029FC19 mov [eax+0x04], ebp
    c.eax = c.eax + 0x8u;  // 0029FC1C add eax, 0x08
    c.ecx = c.ecx - 1u;  // 0029FC1F dec ecx
    if (c.ecx != 0) goto loc_0029FC17;  // 0029FC20 jnz 0x0029FC17
    c.edi = Pop(c);  // 0029FC22 pop edi
    W32(c.esi + 0x8D24u, c.ebp);  // 0029FC23 mov [esi+0x8D24], ebp
    c.ebp = Pop(c);  // 0029FC29 pop ebp
    c.eax = c.esi;  // 0029FC2A mov eax, esi
    c.ebx = Pop(c);  // 0029FC2C pop ebx
    return Ret(c);  // 0029FC2D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029FBD0) { decomp::exact::FXCmdQueue_Ctor(ctx); }

// the command in ebx, the one copied on the stack (ret 4); the command in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a spawn command (ebx) copied from another: its body and placement word for word, its name (+0x1fc) through the
// script string copy (0x11d600), then its ids
static void FxSpawnCmd_Copy(X86Context& c) {
    Push(c, c.ebp);  // 00024520 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00024521 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00024525 push esi
    Push(c, c.edi);  // 00024526 push edi
    c.ecx = 0x6Fu;  // 00024527 mov ecx, 0x6F
    c.esi = c.ebp;  // 0002452C mov esi, ebp
    c.edi = c.ebx;  // 0002452E mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00024530 rep movsd
    c.esi = c.ebp + 0x1C0u;  // 00024532 lea esi, [ebp+0x1C0]
    c.edi = c.ebx + 0x1C0u;  // 00024538 lea edi, [ebx+0x1C0]
    c.ecx = 0xCu;  // 0002453E mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 00024543 rep movsd
    c.eax = R32(c.ebp + 0x1F0u);  // 00024545 mov eax, [ebp+0x1F0]
    W32(c.ebx + 0x1F0u, c.eax);  // 0002454B mov [ebx+0x1F0], eax
    c.ecx = R32(c.ebp + 0x1F4u);  // 00024551 mov ecx, [ebp+0x1F4]
    W32(c.ebx + 0x1F4u, c.ecx);  // 00024557 mov [ebx+0x1F4], ecx
    c.edx = R32(c.ebp + 0x1F8u);  // 0002455D mov edx, [ebp+0x1F8]
    c.eax = c.ebp + 0x1FCu;  // 00024563 lea eax, [ebp+0x1FC]
    Push(c, c.eax);  // 00024569 push eax
    c.ecx = c.ebx + 0x1FCu;  // 0002456A lea ecx, [ebx+0x1FC]
    W32(c.ebx + 0x1F8u, c.edx);  // 00024570 mov [ebx+0x1F8], edx
    CallAt(c, 0x0011D600, 0x0002457B);  // 00024576 call 0x0011D600
    c.ecx = R32(c.ebp + 0x200u);  // 0002457B mov ecx, [ebp+0x200]
    W32(c.ebx + 0x200u, c.ecx);  // 00024581 mov [ebx+0x200], ecx
    c.edx = R32(c.ebp + 0x204u);  // 00024587 mov edx, [ebp+0x204]
    W32(c.ebx + 0x204u, c.edx);  // 0002458D mov [ebx+0x204], edx
    c.eax = R32(c.ebp + 0x208u);  // 00024593 mov eax, [ebp+0x208]
    W32(c.ebx + 0x208u, c.eax);  // 00024599 mov [ebx+0x208], eax
    SetLow16(c.ecx, uint32_t(R16(c.ebp + 0x20Cu)));  // 0002459F mov cx, word ptr [ebp+0x20C]
    c.edi = Pop(c);  // 000245A6 pop edi
    W16(c.ebx + 0x20Cu, uint16_t((c.ecx & 0xFFFF)));  // 000245A7 mov word ptr [ebx+0x20C], cx
    SetLow16(c.edx, uint32_t(R16(c.ebp + 0x20Eu)));  // 000245AE mov dx, word ptr [ebp+0x20E]
    c.esi = Pop(c);  // 000245B5 pop esi
    W16(c.ebx + 0x20Eu, uint16_t((c.edx & 0xFFFF)));  // 000245B6 mov word ptr [ebx+0x20E], dx
    c.eax = c.ebx;  // 000245BD mov eax, ebx
    c.ebp = Pop(c);  // 000245BF pop ebp
    return Ret(c, 0x4);  // 000245C0 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00024520) { decomp::exact::FxSpawnCmd_Copy(ctx); }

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
