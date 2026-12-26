// effects / param_set: decompiled functions of this engine module, gathered from the batches they were done in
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


}  // namespace

// the set in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a parameter set (ecx) destroyed: its table 0x8376b8, +0x45c and +0x258 cleared, its list (+8) emptied, given
// back its own table (0x8376c0) and emptied again; eax the list
static void ParamSet_Destruct(X86Context& c) {
    Push(c, c.esi);  // 00023870 push esi
    c.esi = c.ecx;  // 00023871 mov esi, ecx
    Push(c, c.edi);  // 00023873 push edi
    c.edi = c.esi + 0x8u;  // 00023874 lea edi, [esi+0x08]
    c.eax = c.edi;  // 00023877 mov eax, edi
    W32(c.esi, 0x8376B8u);  // 00023879 mov dword ptr [esi], 0x8376B8
    W32(c.esi + 0x45Cu, 0x0u);  // 0002387F mov dword ptr [esi+0x45C], 0x00
    CallAt(c, 0x000237B0, 0x0002388E);  // 00023889 call 0x000237B0
    W8(c.esi + 0x258u, uint8_t(0x0u));  // 0002388E mov byte ptr [esi+0x258], 0x00
    W32(c.edi, 0x8376C0u);  // 00023895 mov dword ptr [edi], 0x8376C0
    c.eax = c.edi;  // 0002389B mov eax, edi
    c.edi = Pop(c);  // 0002389D pop edi
    c.esi = Pop(c);  // 0002389E pop esi
    return Jump(c, 0x000237B0);  // 0002389F jmp 0x000237B0
}
}  // namespace decomp::exact
DECOMP_FUNC(00023870) { decomp::exact::ParamSet_Destruct(ctx); }

// ---- from param_set.cpp ----
// The effects' parameter sets: a list of up to 64 parameter nodes (count +4, the nodes from +8, a byte per parameter
// id at +0x108 with the node's place, and bit fields by id at +0x208, +0x228 and +0x230), and a set (a list at +8
// with the nodes' own storage from +0x259, its fill +0x45c and a full flag +0x258) filled from a definition (+4).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kListClear = 0x000237B0;  // ParamList_Clear (the list in eax)
constexpr uint32_t kListAdd = 0x00023710;    // ParamList_Add (the list in eax, the node in esi, the flag in cl)
constexpr uint32_t kZFree = 0x000428D0;      // Z_Free (cdecl)

}  // namespace

namespace {
// a parameter's node in a set's list (eax: the place by id +0x110, the nodes +0x10)
uint32_t NodeOf(uint32_t list, uint32_t id) {
    return at<uint32_t>(list + uint32_t(at<uint8_t>(list + id, 0x110)) * 4, 0x10);
}

// the game's inline strcmp (two bytes a step): 0 equal, else -1 or 1 by the first differing byte (unsigned) as the
// code's sbb pair gives it
int32_t InlineStrcmp(uint32_t a, uint32_t b) {
    for (;;) {
        const uint8_t x = at<uint8_t>(a, 0), y = at<uint8_t>(b, 0);
        if (x != y) return x < y ? -1 : 1;
        if (x == 0) return 0;
        a++, b++;
    }
}

// xmm0 as movss leaves it
void SetXmm0(float f) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].f[0] = f;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// ah as lahf leaves it after a ucomiss of a against b
uint32_t LahfUcomiss(float a, float b) {
    if (a != a || b != b) return 0x47;
    if (a < b) return 0x03;
    if (a == b) return 0x42;
    return 0x02;
}
}  // namespace

namespace {
}  // namespace

}  // namespace

// thiscall: the list in ecx, the flags (ret 4)
namespace decomp::exact {
// a parameter list (ecx) destroyed (its table 0x8376c0, emptied) and freed when the flag's bit 0 is set; returns it
static void ParamList_Delete(X86Context& c) {
    Push(c, c.esi);  // 00023840 push esi
    c.esi = c.ecx;  // 00023841 mov esi, ecx
    c.eax = c.esi;  // 00023843 mov eax, esi
    W32(c.esi, 0x8376C0u);  // 00023845 mov dword ptr [esi], 0x8376C0
    CallAt(c, 0x000237B0, 0x00023850);  // 0002384B call 0x000237B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00023855 jz 0x00023860
        Push(c, c.esi);  // 00023857 push esi
        CallAt(c, 0x000428D0, 0x0002385D);  // 00023858 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002385D add esp, 0x04
    }
    c.eax = c.esi;  // 00023860 mov eax, esi
    c.esi = Pop(c);  // 00023862 pop esi
    return Ret(c, 0x4);  // 00023863 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00023840) { decomp::exact::ParamList_Delete(ctx); }

// thiscall: the set in ecx, the flags (ret 4)
namespace decomp::exact {
// a parameter set (ecx) destroyed as ParamSet_Destruct does and freed when the flag's bit 0 is set; returns it
static void ParamSet_Delete(X86Context& c) {
    Push(c, c.esi);  // 000238B0 push esi
    c.esi = c.ecx;  // 000238B1 mov esi, ecx
    Push(c, c.edi);  // 000238B3 push edi
    c.edi = c.esi + 0x8u;  // 000238B4 lea edi, [esi+0x08]
    c.eax = c.edi;  // 000238B7 mov eax, edi
    W32(c.esi, 0x8376B8u);  // 000238B9 mov dword ptr [esi], 0x8376B8
    W32(c.esi + 0x45Cu, 0x0u);  // 000238BF mov dword ptr [esi+0x45C], 0x00
    CallAt(c, 0x000237B0, 0x000238CE);  // 000238C9 call 0x000237B0
    W8(c.esi + 0x258u, uint8_t(0x0u));  // 000238CE mov byte ptr [esi+0x258], 0x00
    c.eax = c.edi;  // 000238D5 mov eax, edi
    W32(c.edi, 0x8376C0u);  // 000238D7 mov dword ptr [edi], 0x8376C0
    CallAt(c, 0x000237B0, 0x000238E2);  // 000238DD call 0x000237B0
    if ((uint32_t(R8(c.esp + 0xCu)) & 0x1u) != 0) {  // 000238E7 jz 0x000238F2
        Push(c, c.esi);  // 000238E9 push esi
        CallAt(c, 0x000428D0, 0x000238EF);  // 000238EA call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000238EF add esp, 0x04
    }
    c.edi = Pop(c);  // 000238F2 pop edi
    c.eax = c.esi;  // 000238F3 mov eax, esi
    c.esi = Pop(c);  // 000238F5 pop esi
    return Ret(c, 0x4);  // 000238F6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000238B0) { decomp::exact::ParamSet_Delete(ctx); }


// ---- from qcommon_core.cpp ----
// The common engine's memory: the zone heaps (aligned allocations, frees, the current heap, its fallbacks and the level
// heaps), the handle pools (fixed arrays of items handed out by handle), and the open files' and file requests'
// records looked up by handle (a file's record, driver data, size and device bit, a request's status), the file
// devices by bit, a string appended within a bound and the forward vector of angles; also the std library's fill,
// copy and erase of words, a 256-handle table's free, a name map's node, the string-keyed maps' lower and upper
// bounds, a block's tail cleared and a vector turned by a physics body; a heap set up (also over zone memory) and its
// region detached, the small heaps' setup, free and destroy, the aligned allocator's hooks, a colour scaled,
// clamped and packed, and the current heap's summary.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the heaps: 8 of 0x494 bytes from 0x008ff638 (the first is the default heap), the current one's address at
// 0x00901ae8; a heap's region is [+0x474, +0x478), its break +0x47c, bytes in use +0x488, their peak +0x48c and the
// heap to try next +0x490
constexpr uint32_t kHeaps = 0x008FF638;
constexpr uint32_t kHeapSize = 0x494;
constexpr uint32_t kCurrentHeap = 0x00901AE8;
constexpr uint32_t kDefaultInUse = 0x008FFABC;  // the default heap's +0x484: 0 before it is set up
constexpr uint32_t kLevelHeapCount = 0x008FF5A8;
constexpr uint32_t kLevelHeaps = 0x008FF4A8;    // the level heaps' addresses
constexpr uint32_t kBreakOnFail = 0x00901AEC;   // a byte: an int3 when an allocation fails or a free is bad
constexpr uint32_t kHeapFreeBlock = 0x00043260;

}  // namespace
uint32_t Heap_Free(uint32_t block, uint32_t tail_esp = 0);
uint32_t Heap_FreeFromOwner(uint32_t heap, uint32_t block, uint32_t entry);

}  // namespace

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

}  // namespace
}  // namespace
