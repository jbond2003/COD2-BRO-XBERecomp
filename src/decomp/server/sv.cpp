// server / sv: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

// ---- from cm.cpp ----
// The collision model (Q3's cm_*.c): the clip map's leafs, clusters and areas, the box and point queries through its
// node tree, and the brush and capsule tests of the traces against the temporary box model and the inline models.
// clipMap_t is at 0x0095f6b8: +8 numLeafs, +0xc the leafs and nodes (0x10 bytes each; a node has 0xffff in its first
// word, its plane at +4 and its children at +8/+0xc; a leaf has its cluster at +4 and its area as a word at +8), +0x38
// numAreas, +0x3c the areas {floodnum, floodvalid}, +0x40 / +0x44 the area portal counts, +0x58 numClusters, +0x5c
// floodvalid. Out of range leaf and area numbers read entry 0, as the game's code does. Also the static
// initializers of the constant vectors and matrices, an object's vtable and the C library's empty ones.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kCandidateCapsuleTrace = 0x002E20E0;  // (eax maxs, ecx mins, ebx start; lists, results, end, mask)

// t_ctx->esp put back on return, for functions that make their calls at the game's own stack depth
struct KeepEsp {
    uint32_t entry = t_ctx->esp;
    ~KeepEsp() { t_ctx->esp = entry; }
};
}  // namespace

}  // namespace

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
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
// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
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

// ClearState927C38 (002AF320): the 0x1A4 bytes at 0x927C38 cleared
void ClearState927C38(X86Context& c) {
    Push(c, 0x1A4u);
    Push(c, 0x0u);
    Push(c, 0x927C38u);
    CallAt(c, 0x002971A0, 0x002AF331);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SV_UnlinkAndClearOwner (002AF340): +0xD0 of eax cleared and the entity unlinked (SV_UnlinkEntity) (in: EAX)
void SV_UnlinkAndClearOwner(X86Context& c) {
    c.eax = c.eax + 0xD0u;
    W32(c.eax, 0x0u);
    return Jump(c, 0x002AACB0);
}

// SV_IsNotState9to11 (002AFA20): 0 when 0x93F7FC's +0x20 is 9..11, else 1
void SV_IsNotState9to11(X86Context& c) {
    c.eax = R32(0x93F7FCu);
    c.eax = R32(c.eax + 0x20u);
    if (int32_t(c.eax) < int32_t(0x9u)) goto loc_002AFA35;
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_002AFA35;
    c.eax = 0u;
    return Ret(c);
loc_002AFA35:
    c.eax = 0x1u;
    return Ret(c);
}

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SV_InitMessageBuffers (002AAC00): the two 8 KB message buffers (0x92BF90 at 0x935328, 0x929CE0 at 0x929C10) set up
// empty
static void SV_InitMessageBuffers(X86Context& c) {
    c.ecx = 0x2000u;  // 002AAC00 mov ecx, 0x2000
    c.eax = 0u;  // 002AAC05 xor eax, eax
    W32(0x935328u, 0x92BF90u);  // 002AAC07 mov dword ptr [0x00935328], 0x92BF90
    W32(0x93532Cu, c.ecx);  // 002AAC11 mov [0x0093532C], ecx
    W32(0x935330u, c.eax);  // 002AAC17 mov [0x00935330], eax
    W32(0x929C10u, 0x929CE0u);  // 002AAC1C mov dword ptr [0x00929C10], 0x929CE0
    W32(0x929C14u, c.ecx);  // 002AAC26 mov [0x00929C14], ecx
    W32(0x929C18u, c.eax);  // 002AAC2C mov [0x00929C18], eax
    return Ret(c);  // 002AAC31 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAC00) { decomp::exact::SV_InitMessageBuffers(ctx); }
namespace decomp::exact {
// SV_GetGameField08 (002AB2D0): +8 of the +4 of 0x95F504
static void SV_GetGameField08(X86Context& c) {
    c.eax = R32(0x95F504u);  // 002AB2D0 mov eax, [0x0095F504]
    c.ecx = R32(c.eax + 0x4u);  // 002AB2D5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 002AB2D8 mov eax, [ecx+0x08]
    return Ret(c);  // 002AB2DB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB2D0) { decomp::exact::SV_GetGameField08(ctx); }
DECOMP_FUNC(002AF320) { decomp::ClearState927C38(ctx); }
DECOMP_FUNC(002AF340) { decomp::SV_UnlinkAndClearOwner(ctx); }
DECOMP_FUNC(002AFA20) { decomp::SV_IsNotState9to11(ctx); }
// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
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
// ---- from g_mid_small4.cpp ----
// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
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
// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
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
namespace decomp::exact {
// SV_ClipToEntity_g_small5 (00241280): 0x2D03C0 with ecx, eax and 0
static void SV_ClipToEntity_g_small5(X86Context& c) {
    Push(c, 0x0u);  // 00241280 push 0x00
    Push(c, c.eax);  // 00241282 push eax
    Push(c, c.ecx);  // 00241283 push ecx
    CallAt(c, 0x002D03C0, 0x00241289);  // 00241284 call 0x002D03C0
    c.esp = c.esp + 0xCu;  // 00241289 add esp, 0x0C
    return Ret(c);  // 0024128C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00241280) { decomp::exact::SV_ClipToEntity_g_small5(ctx); }

// ---- from game_small.cpp ----
// Small game functions: server set-up, entity script methods (look targets, turning, sounds, spawning), HUD
// elements, rumble, and front-end menus, dialogs and movie streams.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// SV_AddOperatorCommands: the server's operator commands added once (0x2ba680 for each name and handler)
void SV_AddOperatorCommands(X86Context& c) {
    c.eax = R32(0x98F2CCu);  // 002F4770 mov eax, [0x0098F2CC]
    // test eax, eax
    if (c.eax == 0) {  // 002F4777 jnz 0x002F48AD
        Push(c, 0x2CFC20u);  // 002F477D push 0x2CFC20
        Push(c, 0x82ABDCu);  // 002F4782 push 0x82ABDC
        W32(0x98F2CCu, 0x1u);  // 002F4787 mov dword ptr [0x0098F2CC], 0x01
        CallAt(c, 0x002BA680, 0x002F4796);  // 002F4791 call 0x002BA680
        Push(c, 0x2CFBA0u);  // 002F4796 push 0x2CFBA0
        Push(c, 0x82C874u);  // 002F479B push 0x82C874
        CallAt(c, 0x002BA680, 0x002F47A5);  // 002F47A0 call 0x002BA680
        Push(c, 0x2C00B0u);  // 002F47A5 push 0x2C00B0
        Push(c, 0x82ABF4u);  // 002F47AA push 0x82ABF4
        CallAt(c, 0x002BA680, 0x002F47B4);  // 002F47AF call 0x002BA680
        Push(c, 0x2C0100u);  // 002F47B4 push 0x2C0100
        Push(c, 0x832F1Cu);  // 002F47B9 push 0x832F1C
        CallAt(c, 0x002BA680, 0x002F47C3);  // 002F47BE call 0x002BA680
        Push(c, 0x2A8870u);  // 002F47C3 push 0x2A8870
        Push(c, 0x832F10u);  // 002F47C8 push 0x832F10
        CallAt(c, 0x002BA680, 0x002F47D2);  // 002F47CD call 0x002BA680
        Push(c, 0x2A8840u);  // 002F47D2 push 0x2A8840
        Push(c, 0x832F08u);  // 002F47D7 push 0x832F08
        CallAt(c, 0x002BA680, 0x002F47E1);  // 002F47DC call 0x002BA680
        Push(c, 0x2CFA40u);  // 002F47E1 push 0x2CFA40
        Push(c, 0x82C894u);  // 002F47E6 push 0x82C894
        CallAt(c, 0x002BA680, 0x002F47F0);  // 002F47EB call 0x002BA680
        Push(c, 0x2CF920u);  // 002F47F0 push 0x2CF920
        Push(c, 0x82C51Cu);  // 002F47F5 push 0x82C51C
        CallAt(c, 0x002BA680, 0x002F47FF);  // 002F47FA call 0x002BA680
        c.esp = c.esp + 0x40u;  // 002F47FF add esp, 0x40
        Push(c, 0x2F3F40u);  // 002F4802 push 0x2F3F40
        Push(c, 0x832F00u);  // 002F4807 push 0x832F00
        CallAt(c, 0x002BA680, 0x002F4811);  // 002F480C call 0x002BA680
        Push(c, 0x2F3F40u);  // 002F4811 push 0x2F3F40
        Push(c, 0x832EFCu);  // 002F4816 push 0x832EFC
        CallAt(c, 0x002BA680, 0x002F4820);  // 002F481B call 0x002BA680
        Push(c, 0x2F3F40u);  // 002F4820 push 0x2F3F40
        Push(c, 0x832FA8u);  // 002F4825 push 0x832FA8
        CallAt(c, 0x002BA680, 0x002F482F);  // 002F482A call 0x002BA680
        Push(c, 0x2F4550u);  // 002F482F push 0x2F4550
        Push(c, 0x832EF0u);  // 002F4834 push 0x832EF0
        CallAt(c, 0x002BA680, 0x002F483E);  // 002F4839 call 0x002BA680
        Push(c, 0x2F4510u);  // 002F483E push 0x2F4510
        Push(c, 0x832EDCu);  // 002F4843 push 0x832EDC
        CallAt(c, 0x002BA680, 0x002F484D);  // 002F4848 call 0x002BA680
        Push(c, 0x2C5130u);  // 002F484D push 0x2C5130
        Push(c, 0x832EC8u);  // 002F4852 push 0x832EC8
        CallAt(c, 0x002BA680, 0x002F485C);  // 002F4857 call 0x002BA680
        Push(c, 0x2C5200u);  // 002F485C push 0x2C5200
        Push(c, 0x832EB8u);  // 002F4861 push 0x832EB8
        CallAt(c, 0x002BA680, 0x002F486B);  // 002F4866 call 0x002BA680
        Push(c, 0x2C51A0u);  // 002F486B push 0x2C51A0
        Push(c, 0x832EA4u);  // 002F4870 push 0x832EA4
        CallAt(c, 0x002BA680, 0x002F487A);  // 002F4875 call 0x002BA680
        c.esp = c.esp + 0x40u;  // 002F487A add esp, 0x40
        Push(c, 0x2C5140u);  // 002F487D push 0x2C5140
        Push(c, 0x832E94u);  // 002F4882 push 0x832E94
        CallAt(c, 0x002BA680, 0x002F488C);  // 002F4887 call 0x002BA680
        Push(c, 0x2A8880u);  // 002F488C push 0x2A8880
        Push(c, 0x832E88u);  // 002F4891 push 0x832E88
        CallAt(c, 0x002BA680, 0x002F489B);  // 002F4896 call 0x002BA680
        Push(c, 0x2AF760u);  // 002F489B push 0x2AF760
        Push(c, 0x832E7Cu);  // 002F48A0 push 0x832E7C
        CallAt(c, 0x002BA680, 0x002F48AA);  // 002F48A5 call 0x002BA680
        c.esp = c.esp + 0x18u;  // 002F48AA add esp, 0x18
    }
    return Ret(c);  // 002F48AD ret
}

// SV_Init: the server's commands added and its dvars registered, the handles kept
void SV_Init(X86Context& c) {
    CallAt(c, 0x002F4770, 0x002F48E5);  // 002F48E0 call 0x002F4770
    Push(c, 0x24u);  // 002F48E5 push 0x24
    Push(c, 0x82E058u);  // 002F48E7 push 0x82E058
    Push(c, 0x832FECu);  // 002F48EC push 0x832FEC
    CallAt(c, 0x0029C2D0, 0x002F48F6);  // 002F48F1 call 0x0029C2D0
    Push(c, 0x44u);  // 002F48F6 push 0x44
    Push(c, 0x832C10u);  // 002F48F8 push 0x832C10
    Push(c, 0x835230u);  // 002F48FD push 0x835230
    W32(0x929BF0u, c.eax);  // 002F4902 mov [0x00929BF0], eax
    CallAt(c, 0x0029C2D0, 0x002F490C);  // 002F4907 call 0x0029C2D0
    Push(c, 0x0u);  // 002F490C push 0x00
    Push(c, 0x82E098u);  // 002F490E push 0x82E098
    Push(c, 0x832C00u);  // 002F4913 push 0x832C00
    W32(0x929C08u, c.eax);  // 002F4918 mov [0x00929C08], eax
    CallAt(c, 0x0029C2D0, 0x002F4922);  // 002F491D call 0x0029C2D0
    Push(c, 0x48u);  // 002F4922 push 0x48
    Push(c, 0x82E098u);  // 002F4924 push 0x82E098
    Push(c, 0x8340D0u);  // 002F4929 push 0x8340D0
    W32(0x929CCCu, c.eax);  // 002F492E mov [0x00929CCC], eax
    CallAt(c, 0x0029C2D0, 0x002F4938);  // 002F4933 call 0x0029C2D0
    Push(c, 0x48u);  // 002F4938 push 0x48
    Push(c, 0x82E098u);  // 002F493A push 0x82E098
    Push(c, 0x8340DCu);  // 002F493F push 0x8340DC
    CallAt(c, 0x0029C2D0, 0x002F4949);  // 002F4944 call 0x0029C2D0
    Push(c, 0x48u);  // 002F4949 push 0x48
    Push(c, 0x82DFEBu);  // 002F494B push 0x82DFEB
    Push(c, 0x8340C8u);  // 002F4950 push 0x8340C8
    W32(0x93E6BCu, c.eax);  // 002F4955 mov [0x0093E6BC], eax
    CallAt(c, 0x0029C2D0, 0x002F495F);  // 002F495A call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F495F add esp, 0x48
    Push(c, 0x48u);  // 002F4962 push 0x48
    Push(c, 0x82DFEBu);  // 002F4964 push 0x82DFEB
    Push(c, 0x8340BCu);  // 002F4969 push 0x8340BC
    CallAt(c, 0x0029C2D0, 0x002F4973);  // 002F496E call 0x0029C2D0
    Push(c, 0x48u);  // 002F4973 push 0x48
    Push(c, 0x82DFEBu);  // 002F4975 push 0x82DFEB
    Push(c, 0x8340A8u);  // 002F497A push 0x8340A8
    CallAt(c, 0x0029C2D0, 0x002F4984);  // 002F497F call 0x0029C2D0
    Push(c, 0x48u);  // 002F4984 push 0x48
    Push(c, 0x82DFEBu);  // 002F4986 push 0x82DFEB
    Push(c, 0x834090u);  // 002F498B push 0x834090
    CallAt(c, 0x0029C2D0, 0x002F4995);  // 002F4990 call 0x0029C2D0
    Push(c, 0x100u);  // 002F4995 push 0x100
    Push(c, 0x82DFEBu);  // 002F499A push 0x82DFEB
    Push(c, 0x8344C8u);  // 002F499F push 0x8344C8
    CallAt(c, 0x0029C2D0, 0x002F49A9);  // 002F49A4 call 0x0029C2D0
    Push(c, 0x0u);  // 002F49A9 push 0x00
    Push(c, 0x82E098u);  // 002F49AB push 0x82E098
    Push(c, 0x832BF0u);  // 002F49B0 push 0x832BF0
    CallAt(c, 0x0029C2D0, 0x002F49BA);  // 002F49B5 call 0x0029C2D0
    Push(c, 0x40u);  // 002F49BA push 0x40
    Push(c, 0x82E098u);  // 002F49BC push 0x82E098
    Push(c, 0x82C89Cu);  // 002F49C1 push 0x82C89C
    W32(0x929B5Cu, c.eax);  // 002F49C6 mov [0x00929B5C], eax
    CallAt(c, 0x0029C2D0, 0x002F49D0);  // 002F49CB call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002F49D0 add esp, 0x48
    Push(c, 0x0u);  // 002F49D3 push 0x00
    Push(c, 0x82E058u);  // 002F49D5 push 0x82E058
    Push(c, 0x832BD8u);  // 002F49DA push 0x832BD8
    W32(0x93F800u, c.eax);  // 002F49DF mov [0x0093F800], eax
    CallAt(c, 0x0029C2D0, 0x002F49E9);  // 002F49E4 call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 002F49E9 add esp, 0x0C
    W32(0x933EE0u, c.eax);  // 002F49EC mov [0x00933EE0], eax
    return Ret(c);  // 002F49F1 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002F4770) { SV_AddOperatorCommands(ctx); }
DECOMP_FUNC(002F48E0) { SV_Init(ctx); }

// ---- from game_small2.cpp ----
// Small game functions, second batch: the server frame, weapons and inventory script methods, movers, links, models,
// sounds and anim trees of entities, script waits and threads, the script heaps.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// SV_Frame: the server frame: an error when the server is not running, the time limits checked (0x93fcf0, 0x93fcd8), frames run (0x2f3de0) and the game time advanced, a restart when the time would wrap (0x2aabb0)
void SV_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x929B5Cu);  // 002F4400 mov eax, [0x00929B5C]
    c.ecx = R32(c.eax + 0x20u);  // 002F4405 mov ecx, [eax+0x20]
    Push(c, c.edi);  // 002F4408 push edi
    c.edi = 0u;  // 002F4409 xor edi, edi
    if (c.ecx != c.edi) {  // 002F440D jz 0x002F442A
        CallAt(c, 0x002A6E00, 0x002F4414);  // 002F440F call 0x002A6E00
        Push(c, 0x1u);  // 002F4414 push 0x01
        Push(c, 0x82E098u);  // 002F4416 push 0x82E098
        Push(c, 0x832BF0u);  // 002F441B push 0x832BF0
        CallAt(c, 0x0029C030, 0x002F4425);  // 002F4420 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F4425 add esp, 0x0C
        c.edi = Pop(c);  // 002F4428 pop edi
        return Ret(c);  // 002F4429 ret
    }
    c.ecx = R32(0x93FCF0u);  // 002F442A mov ecx, [0x0093FCF0]
    if (R32(c.ecx + 0x20u) == c.edi) goto loc_002F44F9;  // 002F4433 jz 0x002F44F9
    c.edx = R32(0x93FCD8u);  // 002F4439 mov edx, [0x0093FCD8]
    if (R32(c.edx + 0x20u) != c.edi) goto loc_002F4461;  // 002F4442 jnz 0x002F4461
    if (R32(0x92BDF0u) == 0x2u) goto loc_002F4461;  // 002F444B jz 0x002F4461
    Push(c, 0x1u);  // 002F444D push 0x01
    Push(c, 0x82E058u);  // 002F444F push 0x82E058
    Push(c, 0x82CA00u);  // 002F4454 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002F445E);  // 002F4459 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F445E add esp, 0x0C
loc_002F4461:
    c.eax = R32(0x93FCD8u);  // 002F4461 mov eax, [0x0093FCD8]
    if (R32(c.eax + 0x20u) != c.edi) {  // 002F4469 jz 0x002F4477
        if (R32(0x92F548u) == c.edi) goto loc_002F44F9;  // 002F4471 jz 0x002F44F9
    }
    CallAt(c, 0x002F3DE0, 0x002F447C);  // 002F4477 call 0x002F3DE0
    if (c.eax != 0) {  // 002F447E jz 0x002F448E
        W32(0x92BE90u, c.edi);  // 002F4480 mov [0x0092BE90], edi
        W32(0x92BE94u, c.edi);  // 002F4486 mov [0x0092BE94], edi
        c.edi = Pop(c);  // 002F448C pop edi
        return Ret(c);  // 002F448D ret
    }
    if (R32(0x92F548u) == c.edi) {  // 002F4494 jnz 0x002F44A9
        Push(c, c.esi);  // 002F4496 push esi
        CallAt(c, 0x002C4E50, 0x002F449C);  // 002F4497 call 0x002C4E50
        c.esp = c.esp + 0x4u;  // 002F449C add esp, 0x04
        W32(0x92F548u, 0x1u);  // 002F449F mov dword ptr [0x0092F548], 0x01
    }
    c.edx = R32(0x95F50Cu);  // 002F44A9 mov edx, [0x0095F50C]
    Push(c, 0x13u);  // 002F44AF push 0x13
    CallAt(c, 0x002A84E0, 0x002F44B6);  // 002F44B1 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002F44B6 add esp, 0x04
    ua = c.eax; ub = 0x70000000u;
    W32(0x92F094u, c.eax);  // 002F44BE mov [0x0092F094], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 002F44C3 jnle 0x002F44DB
        c.edx = R32(0x927E90u);  // 002F44C5 mov edx, [0x00927E90]
        c.eax = R32(0x927E94u);  // 002F44CB mov eax, [0x00927E94]
        c.ecx = 0x7FFFFFFEu;  // 002F44D0 mov ecx, 0x7FFFFFFE
        c.ecx = c.ecx - c.edx;  // 002F44D5 sub ecx, edx
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002F44EB;  // 002F44D9 jl 0x002F44EB
    }
    CallAt(c, 0x002A6E00, 0x002F44E0);  // 002F44DB call 0x002A6E00
    c.eax = 0x832B88u;  // 002F44E0 mov eax, 0x832B88
    c.edi = Pop(c);  // 002F44E5 pop edi
    return Jump(c, 0x002AABB0);  // 002F44E6 jmp 0x002AABB0
loc_002F44EB:
    Push(c, c.esi);  // 002F44EB push esi
    CallAt(c, 0x002F2E40, 0x002F44F1);  // 002F44EC call 0x002F2E40
    c.esp = c.esp + 0x4u;  // 002F44F1 add esp, 0x04
    CallAt(c, 0x002E6D80, 0x002F44F9);  // 002F44F4 call 0x002E6D80
loc_002F44F9:
    W32(0x92BE94u, c.edi);  // 002F44F9 mov [0x0092BE94], edi
    W32(0x92BE90u, c.esi);  // 002F44FF mov [0x0092BE90], esi
    c.edi = Pop(c);  // 002F4505 pop edi
    return Ret(c);  // 002F4506 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(002F4400) { SV_Frame(ctx); }

// ---- from net_msg.cpp ----
// The common engine's messages and addresses (Q3's msg.c and net_chan.c): a string written into a message, a user
// command written and read against the one before it, a reliable command put into a client's command buffer, and an
// address turned into text, and an out of band text packet sent over the loopback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}
}  // namespace

}  // namespace

// ---- from qcom_small5.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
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

// AddPointToBounds2 (00299E90): the mins at eax lowered to ecx's and the maxs at edx raised to esi's (in: EAX, ECX,
// ESI, EDX)
void AddPointToBounds2(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax));
    fa = c.xmm[0].f[0]; fb = F(c.ecx);
    Push(c, c.edi);
    if (fa > fb) {
        c.edi = R32(c.ecx);
        W32(c.eax, c.edi);
    }
    LoadSS(c, 0, R32(c.esi));
    if (c.xmm[0].f[0] > F(c.edx)) {
        c.edi = R32(c.esi);
        W32(c.edx, c.edi);
    }
    LoadSS(c, 0, R32(c.eax + 0x4u));
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        c.edi = R32(c.ecx + 0x4u);
        W32(c.eax + 0x4u, c.edi);
    }
    LoadSS(c, 0, R32(c.esi + 0x4u));
    if (c.xmm[0].f[0] > F(c.edx + 0x4u)) {
        c.edi = R32(c.esi + 0x4u);
        W32(c.edx + 0x4u, c.edi);
    }
    LoadSS(c, 0, R32(c.eax + 0x8u));
    fa = c.xmm[0].f[0]; fb = F(c.ecx + 0x8u);
    c.edi = Pop(c);
    if (fa > fb) {
        c.ecx = R32(c.ecx + 0x8u);
        W32(c.eax + 0x8u, c.ecx);
    }
    LoadSS(c, 0, R32(c.esi + 0x8u));
    if (c.xmm[0].f[0] > F(c.edx + 0x8u)) {
        c.eax = R32(c.esi + 0x8u);
        W32(c.edx + 0x8u, c.eax);
    }
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00299E90) { decomp::AddPointToBounds2(ctx); }

// ---- from scr_game_api.cpp ----
// Game script interface functions (agent 1, round 23): the server's load commands, the functions the game's script
// interface table (filled at 0x302xxx-0x30bxxx) points to for entities by handle (vehicles +0x248, clients +0x23c,
// actors +0x240: flags, speeds, goals, weapons and buttons), hud elements' timed moves, values and timers, the game's
// alloc and free, persistent values, the pad stick and two small event constructors.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SV_LoadLastSave_f (002F4510): the load-last-save command: the autosave checked (0x2ca360); without a last save (0x93ef68 clear) an error (0x2938f0, EXE_ERR_NO_LAST_SAVE); the level loaded (0x2f3de0, jumped to) unless the server runs (0x93fcf0 +0x20)
void SV_LoadLastSave_f(X86Context& c) {
    c.eax = 0x93EF68u;  // 002F4510 mov eax, 0x93EF68
    CallAt(c, 0x002CA360, 0x002F451A);  // 002F4515 call 0x002CA360
    SetLow8(c.eax, uint32_t(R8(0x93EF68u)));  // 002F451A mov al, byte ptr [0x0093EF68]
    if ((c.eax & 0xFF) == 0) {  // 002F4521 jnz 0x002F4532
        Push(c, 0x832F30u);  // 002F4523 push 0x832F30
        Push(c, 0x1u);  // 002F4528 push 0x01
        CallAt(c, 0x002938F0, 0x002F452F);  // 002F452A call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F452F add esp, 0x08
    }
    c.eax = R32(0x93FCF0u);  // 002F4532 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F4537 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002F453C jnz 0x002F4543
        return Jump(c, 0x002F3DE0);  // 002F453E jmp 0x002F3DE0
    }
    return Ret(c);  // 002F4543 ret
}

// SV_LoadCmdA (002F4730): a server command: debug drawing flushed (DebugDraw_Flush 1) and shut down, 0x929c00 set, the level loaded (0x2f3de0, jumped to) unless the server runs
void SV_LoadCmdA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x1u);  // 002F4730 push 0x01
    CallAt(c, 0x002AB560, 0x002F4737);  // 002F4732 call 0x002AB560
    c.esp = c.esp + 0x4u;  // 002F4737 add esp, 0x04
    CallAt(c, 0x002B2E80, 0x002F473F);  // 002F473A call 0x002B2E80
    c.eax = R32(0x93FCF0u);  // 002F473F mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F4744 mov ecx, [eax+0x20]
    ua = c.ecx;
    W32(0x929C00u, 0x1u);  // 002F4749 mov dword ptr [0x00929C00], 0x01
    if (ua == 0) {  // 002F4753 jnz 0x002F475A
        return Jump(c, 0x002F3DE0);  // 002F4755 jmp 0x002F3DE0
    }
    return Ret(c);  // 002F475A ret
}

// SV_LoadCmdB (002F48B0): the same as SV_LoadCmdA for another command
void SV_LoadCmdB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0x1u);  // 002F48B0 push 0x01
    CallAt(c, 0x002AB560, 0x002F48B7);  // 002F48B2 call 0x002AB560
    c.esp = c.esp + 0x4u;  // 002F48B7 add esp, 0x04
    CallAt(c, 0x002B2E80, 0x002F48BF);  // 002F48BA call 0x002B2E80
    c.eax = R32(0x93FCF0u);  // 002F48BF mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F48C4 mov ecx, [eax+0x20]
    ua = c.ecx;
    W32(0x929C00u, 0x1u);  // 002F48C9 mov dword ptr [0x00929C00], 0x01
    if (ua == 0) {  // 002F48D3 jnz 0x002F48DA
        return Jump(c, 0x002F3DE0);  // 002F48D5 jmp 0x002F3DE0
    }
    return Ret(c);  // 002F48DA ret
}
}  // namespace

DECOMP_FUNC(002F4510) { decomp::SV_LoadLastSave_f(ctx); }
DECOMP_FUNC(002F4730) { decomp::SV_LoadCmdA(ctx); }
DECOMP_FUNC(002F48B0) { decomp::SV_LoadCmdB(ctx); }

// ---- from sv.cpp ----
// The server (Q3's sv_*.c): the game module's frames and shutdown, the skill settings, the clip handles of entities,
// the world sectors (made, split) and area queries, configstrings, and server commands to and from the client. The game
// module is a VM record at 0x0095f50c (gvm), called through VM_Call (0x002a84e0, the record in edx); 0x00927e8c is
// the server static. Also a segment tested against a box, and a client's snapshot frames allocated and freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

constexpr uint32_t kGvm = 0x0095F50C;          // the game module's VM record
constexpr uint32_t kServerStatic = 0x00927E8C;
constexpr uint32_t kVmCall = 0x002A84E0;       // VM_Call(edx vm; command, arguments...)
constexpr uint32_t kCvarSet = 0x0029C030;      // Cvar_Set2(name, value, force)
constexpr uint32_t kVa = 0x002A93D0;           // va(format, ...)
constexpr uint32_t kComError = 0x002938F0;     // Com_Error(level, format, ...)
constexpr uint32_t kStrncpy = 0x001EED80;      // the C library's strncpy
constexpr uint32_t kGameFrameSeq = 0x0093FC28; // counts the game module's frames (never 0)
constexpr uint32_t kInGameCall = 0x0095F510;   // 1 while the server runs a game module frame
constexpr uint32_t kSendServerCommand = 0x002BFD10;
constexpr uint32_t kConfigstrings = 0x00964CE0; // the 0x400 configstrings' records (the text at +6)
constexpr uint32_t kPercentS = 0x0082DDD4;      // "%s"
namespace {

// words the game pushes (its saved registers) before the calls in a scope, so those calls run at the game's esp
struct GuestPush {
    uint32_t entry;
    GuestPush(std::initializer_list<uint32_t> words) : entry(t_ctx->esp) {
        for (uint32_t w : words) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, w);
        }
    }
    ~GuestPush() { t_ctx->esp = entry; }
    GuestPush(const GuestPush&) = delete;
    GuestPush& operator=(const GuestPush&) = delete;
};

// the game module's frame count stepped (0 skipped) and the in-game-call flag set
void BeginGameCall() {
    uint32_t& seq = title_global<uint32_t>(kGameFrameSeq);
    if (++seq == 0) seq = 1;
    title_global<uint32_t>(kInGameCall) = 1;
}
}  // namespace

// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
static uint32_t SetSkill(uint32_t health, uint32_t skill) {
    Call(kCvarSet, {0x00832FF8, health, 1});
    uint32_t r = Call(kCvarSet, {0x00832FEC, Call(kVa, {0x008325B8, skill}), 1});
    r = title_global<uint32_t>(0x0093F800);
    if (at<uint32_t>(r, 0x20)) r = Call(kCvarSet, {0x0082C89C, Call(kVa, {0x008325B8, 2}), 1});
    return r;
}

// SV_RunGameFrame: the game module's frame (G_RunFrame 0x00274660) run for time with the in-game-call flag set; eax
// as G_RunFrame leaves it
uint32_t SV_RunGameFrame(uint32_t time) {
    BeginGameCall();
    const uint32_t r = CallScratch(0x00274660, {}, {time});
    title_global<uint32_t>(kInGameCall) = 0;
    return r;
}

// SV_GameRestartFrame: the game module told of a restart (VM_Call 8 with arg and 0x00964cd0) under the in-game-call
// flag, then asked for its restart state (VM_Call 0x13, kept at 0x0092f094 and returned). The game's second call
// finds the first call's arguments still on the stack after its own
uint32_t SV_GameRestartFrame(uint32_t arg) {
    BeginGameCall();
    const uint32_t vm = title_global<uint32_t>(kGvm);
    const uint32_t time = title_global<uint32_t>(0x00964CD0);
    CallReg(&X86Context::edx, vm, kVmCall, {8, arg, time});
    title_global<uint32_t>(kInGameCall) = 0;
    const uint32_t r = CallReg(&X86Context::edx, title_global<uint32_t>(kGvm), kVmCall, {0x13, 8, arg, time});
    title_global<uint32_t>(0x0092F094) = r;
    return r;
}


// SV_GameSendServerCommand: text sent ("%s") to every client for client number 0, else to the client the handle
// names (index the low 12 bits, below 0x540, in the table at 0x0097a968 of {client, serial}, serial the high bits)
// when that client's +0x23c is set; that send goes to the server static's client. eax as the game leaves it
uint32_t SV_GameSendServerCommand(uint32_t text, uint32_t handle) {
    X86Context& c = *t_ctx;
    GuestPush saved({c.esi});
    if (handle == 0) return CallScratch(kSendServerCommand, {{&X86Context::esi, 0}}, {kPercentS, text});
    const uint32_t index = handle & 0xFFF;
    uint32_t client = 0;
    if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
        client = title_global<uint32_t>(0x0097A968 + index * 8);
    const uint32_t active = at<uint32_t>(client, 0x23C);
    if (!active) return active;
    return CallScratch(kSendServerCommand, {{&X86Context::esi, title_global<uint32_t>(kServerStatic)}},
                       {kPercentS, text});
}


}  // namespace


namespace decomp::exact {
// SV_ShutdownGameProgs: with a game module, VM_Call(gvm, 1, 0), its record cleared (Com_Memset 0x8c bytes) and
// 0x0095f514 and gvm set to 0; eax as the game leaves it (the caller's eax when there is none)
static void SV_ShutdownGameProgs(X86Context& c) {
    c.edx = R32(0x95F50Cu);  // 002AF5E0 mov edx, [0x0095F50C]
    if (c.edx != 0) {  // 002AF5E8 jz 0x002AF61C
        Push(c, 0x0u);  // 002AF5EA push 0x00
        Push(c, 0x1u);  // 002AF5EC push 0x01
        CallAt(c, 0x002A84E0, 0x002AF5F3);  // 002AF5EE call 0x002A84E0
        c.eax = R32(0x95F50Cu);  // 002AF5F3 mov eax, [0x0095F50C]
        Push(c, 0x8Cu);  // 002AF5F8 push 0x8C
        Push(c, 0x0u);  // 002AF5FD push 0x00
        Push(c, c.eax);  // 002AF5FF push eax
        CallAt(c, 0x002971A0, 0x002AF605);  // 002AF600 call 0x002971A0
        c.esp = c.esp + 0x14u;  // 002AF605 add esp, 0x14
        W32(0x95F514u, 0x0u);  // 002AF608 mov dword ptr [0x0095F514], 0x00
        W32(0x95F50Cu, 0x0u);  // 002AF612 mov dword ptr [0x0095F50C], 0x00
    }
    return Ret(c);  // 002AF61C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AF5E0) { decomp::exact::SV_ShutdownGameProgs(ctx); }

// the client in esi, the format and its arguments on the stack
namespace decomp::exact {
// SV_SendServerCommand: the command printed (vsprintf 0x001eea95) into a 0x800-byte buffer on the stack and added to
// the client's reliable commands (SV_AddServerCommand 0x002af3d0, the client in eax, its sequence +0x18 stepped and
// taken modulo 0x40); a null client sends it to the server static's client when that is active (its +0 is 1).
// entry is the game's esp at the call (the format and its arguments above it). eax as the game leaves it
static void SV_SendServerCommand(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002BFD10 mov ecx, [esp+0x04]
    c.esp = c.esp - 0x800u;  // 002BFD14 sub esp, 0x800
    c.eax = c.esp + 0x808u;  // 002BFD1A lea eax, [esp+0x808]
    Push(c, c.eax);  // 002BFD21 push eax
    Push(c, c.ecx);  // 002BFD22 push ecx
    c.edx = c.esp + 0x8u;  // 002BFD23 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002BFD27 push edx
    CallAt(c, 0x001EEA95, 0x002BFD2D);  // 002BFD28 call 0x001EEA95
    c.esp = c.esp + 0xCu;  // 002BFD2D add esp, 0x0C
    if (c.esi != 0) {  // 002BFD32 jz 0x002BFD54
        c.eax = R32(c.esi + 0x18u);  // 002BFD34 mov eax, [esi+0x18]
        c.eax = c.eax + 1u;  // 002BFD37 inc eax
        W32(c.esi + 0x18u, c.eax);  // 002BFD38 mov [esi+0x18], eax
        c.ecx = c.esp;  // 002BFD3B lea ecx, [esp]
        Push(c, c.ecx);  // 002BFD3E push ecx
        c.eax = c.eax & 0x3Fu;  // 002BFD3F and eax, 0x3F
        Push(c, c.eax);  // 002BFD42 push eax
        c.eax = c.esi;  // 002BFD43 mov eax, esi
        CallAt(c, 0x002AF3D0, 0x002BFD4A);  // 002BFD45 call 0x002AF3D0
        c.esp = c.esp + 0x8u;  // 002BFD4A add esp, 0x08
        c.esp = c.esp + 0x800u;  // 002BFD4D add esp, 0x800
        return Ret(c);  // 002BFD53 ret
    }
    c.eax = R32(0x927E8Cu);  // 002BFD54 mov eax, [0x00927E8C]
    if (R32(c.eax) == 0x1u) {  // 002BFD5C jnz 0x002BFD75
        c.ecx = R32(c.eax + 0x18u);  // 002BFD5E mov ecx, [eax+0x18]
        c.ecx = c.ecx + 1u;  // 002BFD61 inc ecx
        c.edx = c.esp;  // 002BFD62 lea edx, [esp]
        W32(c.eax + 0x18u, c.ecx);  // 002BFD65 mov [eax+0x18], ecx
        Push(c, c.edx);  // 002BFD68 push edx
        c.ecx = c.ecx & 0x3Fu;  // 002BFD69 and ecx, 0x3F
        Push(c, c.ecx);  // 002BFD6C push ecx
        CallAt(c, 0x002AF3D0, 0x002BFD72);  // 002BFD6D call 0x002AF3D0
        c.esp = c.esp + 0x8u;  // 002BFD72 add esp, 0x08
    }
    c.esp = c.esp + 0x800u;  // 002BFD75 add esp, 0x800
    return Ret(c);  // 002BFD7B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFD10) { decomp::exact::SV_SendServerCommand(ctx); }

// the text in eax, the client handle on the stack
namespace decomp::exact {
static void SV_GameSendServerCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002BFFD0 mov ecx, [esp+0x04]
    ua = c.ecx;
    Push(c, c.esi);  // 002BFFD6 push esi
    c.esi = c.eax;  // 002BFFD7 mov esi, eax
    if (ua == 0) {  // 002BFFD9 jnz 0x002BFFED
        Push(c, c.esi);  // 002BFFDB push esi
        c.esi = 0u;  // 002BFFDC xor esi, esi
        Push(c, 0x82DDD4u);  // 002BFFDE push 0x82DDD4
        CallAt(c, 0x002BFD10, 0x002BFFE8);  // 002BFFE3 call 0x002BFD10
        c.esp = c.esp + 0x8u;  // 002BFFE8 add esp, 0x08
        c.esi = Pop(c);  // 002BFFEB pop esi
        return Ret(c);  // 002BFFEC ret
    }
    c.eax = c.ecx;  // 002BFFED mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BFFEF and eax, 0xFFF
    c.edx = 0u;  // 002BFFF4 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002C0014;  // 002BFFFB jnl 0x002C0014
    Push(c, c.edi);  // 002BFFFD push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002BFFFE mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002C0005 shr ecx, 0x0C
    ua = c.ecx; ub = c.edi;
    c.edi = Pop(c);  // 002C000A pop edi
    if (ua != ub) goto loc_002C0014;  // 002C000B jnz 0x002C0014
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002C000D mov edx, [eax*8+0x97A968]
loc_002C0014:
    c.eax = R32(c.edx + 0x23Cu);  // 002C0014 mov eax, [edx+0x23C]
    if (c.eax != 0) {  // 002C001C jz 0x002C0032
        Push(c, c.esi);  // 002C001E push esi
        c.esi = R32(0x927E8Cu);  // 002C001F mov esi, [0x00927E8C]
        Push(c, 0x82DDD4u);  // 002C0025 push 0x82DDD4
        CallAt(c, 0x002BFD10, 0x002C002F);  // 002C002A call 0x002BFD10
        c.esp = c.esp + 0x8u;  // 002C002F add esp, 0x08
    }
    c.esi = Pop(c);  // 002C0032 pop esi
    return Jump(c, 0x002C0033);  // 002C0032 runs on into 002C0033
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFFD0) { decomp::exact::SV_GameSendServerCommand(ctx); }

// the message in eax, the client in ecx
namespace decomp::exact {
// SV_ClientCommand: a client's command read from the message (its sequence, MSG_ReadLong, and its text,
// MSG_ReadString); when the sequence is newer than the client's last (+0x60), the game module runs it in single
// player (0x00964cd4 = 2: Cmd_TokenizeString 0x002aa8b0, then VM_Call(gvm, 5, client number +0x164)), and the
// sequence and text (+0x64, 0x100 bytes, Com_sprintf "%s") are kept. Returns 1
static void SV_ClientCommand(X86Context& c) {
    Push(c, c.ebx);  // 002C0040 push ebx
    Push(c, c.esi);  // 002C0041 push esi
    Push(c, c.edi);  // 002C0042 push edi
    c.edi = c.eax;  // 002C0043 mov edi, eax
    c.esi = c.ecx;  // 002C0045 mov esi, ecx
    CallAt(c, 0x002AA5B0, 0x002C004C);  // 002C0047 call 0x002AA5B0
    c.ebx = c.eax;  // 002C004C mov ebx, eax
    CallAt(c, 0x002AA4F0, 0x002C0053);  // 002C004E call 0x002AA4F0
    c.edi = c.eax;  // 002C0053 mov edi, eax
    if (int32_t(R32(c.esi + 0x60u)) < int32_t(c.ebx)) {  // 002C0058 jnl 0x002C009C
        if (R32(0x964CD4u) == 0x2u) {  // 002C0061 jnz 0x002C0083
            Push(c, 0x0u);  // 002C0063 push 0x00
            c.eax = c.edi;  // 002C0065 mov eax, edi
            CallAt(c, 0x002AA8B0, 0x002C006C);  // 002C0067 call 0x002AA8B0
            c.eax = R32(c.esi + 0x164u);  // 002C006C mov eax, [esi+0x164]
            c.edx = R32(0x95F50Cu);  // 002C0072 mov edx, [0x0095F50C]
            Push(c, c.eax);  // 002C0078 push eax
            Push(c, 0x5u);  // 002C0079 push 0x05
            CallAt(c, 0x002A84E0, 0x002C0080);  // 002C007B call 0x002A84E0
            c.esp = c.esp + 0xCu;  // 002C0080 add esp, 0x0C
        }
        Push(c, c.edi);  // 002C0083 push edi
        W32(c.esi + 0x60u, c.ebx);  // 002C0084 mov [esi+0x60], ebx
        c.edi = c.esi + 0x64u;  // 002C0087 lea edi, [esi+0x64]
        Push(c, 0x82DDD4u);  // 002C008A push 0x82DDD4
        c.esi = 0x100u;  // 002C008F mov esi, 0x100
        CallAt(c, 0x002A9460, 0x002C0099);  // 002C0094 call 0x002A9460
        c.esp = c.esp + 0x8u;  // 002C0099 add esp, 0x08
    }
    c.edi = Pop(c);  // 002C009C pop edi
    c.esi = Pop(c);  // 002C009D pop esi
    c.eax = 0x1u;  // 002C009E mov eax, 0x01
    c.ebx = Pop(c);  // 002C00A3 pop ebx
    return Ret(c);  // 002C00A4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0040) { decomp::exact::SV_ClientCommand(ctx); }

// the mins in esi, the maxs in edx
namespace decomp::exact {
// SV_AllocSector: a world sector taken from the free list (0x00935688, linked through +0x18) for the box mins to
// maxs: split on its longer axis (x unless y is at least as long; +0) at the box's middle (+0xc, the sum times 0.5),
// its entity lists (+0x1c, +0x20) set to the empty node 0x0093568c. None (0) when the list is empty or that side is
// not longer than 0x0083ebf4. ecx as the game leaves it
static void SV_AllocSector(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x935688u);  // 002AAE40 mov eax, [0x00935688]
    c.esp = c.esp - 0x8u;  // 002AAE45 sub esp, 0x08
    if (c.eax == 0) goto loc_002AAE85;  // 002AAE4A jz 0x002AAE85
    LoadSS(c, 0, R32(c.edx));  // 002AAE4C movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 002AAE50 subss xmm0, [esi]
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 002AAE54 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 002AAE59 subss xmm1, [esi+0x04]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 002AAE61 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002AAE66 movss [esp+0x04], xmm1
    if (fa >= fb) {  // 002AAE6C jb 0x002AAE75
        c.ecx = 0x1u;  // 002AAE6E mov ecx, 0x01
        goto loc_002AAE77;  // 002AAE73 jmp 0x002AAE77
    }
    c.ecx = 0u;  // 002AAE75 xor ecx, ecx
loc_002AAE77:
    LoadSS(c, 0, R32(0x83EBF4u));  // 002AAE77 movss xmm0, dword ptr [0x0083EBF4]
    if (!(c.xmm[0].f[0] >= F(c.esp + c.ecx * 4))) goto loc_002AAE8B;  // 002AAE83 jb 0x002AAE8B
loc_002AAE85:
    c.eax = 0u;  // 002AAE85 xor eax, eax
    c.esp = c.esp + 0x8u;  // 002AAE87 add esp, 0x08
    return Ret(c);  // 002AAE8A ret
loc_002AAE8B:
    Push(c, c.edi);  // 002AAE8B push edi
    c.edi = R32(c.eax + 0x18u);  // 002AAE8C mov edi, [eax+0x18]
    W32(0x935688u, c.edi);  // 002AAE8F mov [0x00935688], edi
    W32(c.eax, c.ecx);  // 002AAE95 mov [eax], ecx
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 002AAE97 movss xmm0, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edx + c.ecx * 4);  // 002AAE9C addss xmm0, [edx+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 002AAEA1 mulss xmm0, [0x0083EB24]
    c.ecx = 0x93568Cu;  // 002AAEA9 mov ecx, 0x93568C
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002AAEAE movss [eax+0x0C], xmm0
    W32(c.eax + 0x1Cu, c.ecx);  // 002AAEB3 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 002AAEB6 mov [eax+0x20], ecx
    c.edi = Pop(c);  // 002AAEB9 pop edi
    c.esp = c.esp + 0x8u;  // 002AAEBA add esp, 0x08
    return Ret(c);  // 002AAEBD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAE40) { decomp::exact::SV_AllocSector(ctx); }

// the entity in eax
namespace decomp::exact {
// SV_SetBrushModel: an entity's brush model by its index (+6, a word): none for 0, the world's (0x0095f504) for
// 0x1fe and 0x1ff, else the index looked up in the model handle +0x220 (or the level's, 0x0095f638 +0x34, for -1)
// by 0x002afb10 (the table 0x0095f500 in ebx); its bounds (CM_ModelBounds 0x002b2790) become the entity's mins
// +0xe0 and maxs +0xf0, the model +0xdc, the contents +0x134 -1, then SV_LinkEntity (0x002d7fe0, the entity in edi).
// The index is a word, so the game's error for a negative one never runs. eax as SV_LinkEntity leaves it
static void SV_SetBrushModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002D87A0 push esi
    Push(c, c.edi);  // 002D87A1 push edi
    c.edi = c.eax;  // 002D87A2 mov edi, eax
    c.ecx = R32(c.edi + 0x220u);  // 002D87A4 mov ecx, [edi+0x220]
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.eax = uint32_t(R16(c.edi + 0x6u));  // 002D87AD movzx eax, word ptr [edi+0x06]
    if (ua == ub) {  // 002D87B1 jnz 0x002D87BC
        c.ecx = R32(0x95F638u);  // 002D87B3 mov ecx, [0x0095F638]
        c.ecx = R32(c.ecx + 0x34u);  // 002D87B9 mov ecx, [ecx+0x34]
    }
    if (c.eax == 0) {  // 002D87BE jnz 0x002D87C4
        c.esi = 0u;  // 002D87C0 xor esi, esi
        goto loc_002D87FB;  // 002D87C2 jmp 0x002D87FB
    }
    if (int32_t(c.eax) >= 0) goto loc_002D87D6;  // 002D87C4 jnl 0x002D87D6
    Push(c, c.eax);  // 002D87C6 push eax
    Push(c, 0x833D18u);  // 002D87C7 push 0x833D18
    Push(c, 0x1u);  // 002D87CC push 0x01
    CallAt(c, 0x002938F0, 0x002D87D3);  // 002D87CE call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002D87D3 add esp, 0x0C
loc_002D87D6:
    if (c.eax == 0x1FFu) goto loc_002D87F5;  // 002D87DB jz 0x002D87F5
    if (c.eax == 0x1FEu) goto loc_002D87F5;  // 002D87E2 jz 0x002D87F5
    Push(c, c.ebx);  // 002D87E4 push ebx
    c.ebx = R32(0x95F500u);  // 002D87E5 mov ebx, [0x0095F500]
    CallAt(c, 0x002AFB10, 0x002D87F0);  // 002D87EB call 0x002AFB10
    c.esi = c.eax;  // 002D87F0 mov esi, eax
    c.ebx = Pop(c);  // 002D87F2 pop ebx
    goto loc_002D87FB;  // 002D87F3 jmp 0x002D87FB
loc_002D87F5:
    c.esi = R32(0x95F504u);  // 002D87F5 mov esi, [0x0095F504]
loc_002D87FB:
    c.eax = c.edi + 0xF0u;  // 002D87FB lea eax, [edi+0xF0]
    c.ecx = c.edi + 0xE0u;  // 002D8801 lea ecx, [edi+0xE0]
    c.edx = c.esi;  // 002D8807 mov edx, esi
    CallAt(c, 0x002B2790, 0x002D880E);  // 002D8809 call 0x002B2790
    W32(c.edi + 0xDCu, c.esi);  // 002D880E mov [edi+0xDC], esi
    W32(c.edi + 0x134u, 0xFFFFFFFFu);  // 002D8814 mov dword ptr [edi+0x134], 0xFFFFFFFF
    CallAt(c, 0x002D7FE0, 0x002D8823);  // 002D881E call 0x002D7FE0
    c.edi = Pop(c);  // 002D8823 pop edi
    c.esi = Pop(c);  // 002D8824 pop esi
    return Ret(c);  // 002D8825 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D87A0) { decomp::exact::SV_SetBrushModel(ctx); }

// the entity in eax
namespace decomp::exact {
// SV_UnlinkEntity: an entity taken out of its world sector's list (+0xdc the sector, +0xe0 the next entity; the
// sector's list +0x10). A sector left with no entities, no static models (+0x14) and two empty children (+0x1c, +0x20
// the empty node 0x0093568c) goes back on the free list (0x00935688, through +0x18) and its parent's link to it is
// made empty, up the tree while that holds; then the contents (+8) of every sector up from there are recomputed: its
// children's contents or'ed with its entities' (+0x64). eax 0 at the end, as the game leaves it
static void SV_UnlinkEntity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002AACB0 push esi
    c.esi = c.eax;  // 002AACB1 mov esi, eax
    c.eax = R32(c.esi + 0xDCu);  // 002AACB3 mov eax, [esi+0xDC]
    if (c.eax == 0) goto loc_002AAD89;  // 002AACBB jz 0x002AAD89
    W32(c.esi + 0xDCu, 0x0u);  // 002AACC1 mov dword ptr [esi+0xDC], 0x00
    c.ecx = R32(c.eax + 0x10u);  // 002AACCB mov ecx, [eax+0x10]
    if (c.ecx == c.esi) {  // 002AACD0 jnz 0x002AACDD
        c.ecx = R32(c.esi + 0xE0u);  // 002AACD2 mov ecx, [esi+0xE0]
        W32(c.eax + 0x10u, c.ecx);  // 002AACD8 mov [eax+0x10], ecx
        goto loc_002AACFF;  // 002AACDB jmp 0x002AACFF
    }
    if (c.ecx == 0) goto loc_002AACFF;  // 002AACDF jz 0x002AACFF
loc_002AACE1:
    c.edx = R32(c.ecx + 0xE0u);  // 002AACE1 mov edx, [ecx+0xE0]
    if (c.edx != c.esi) {  // 002AACE9 jz 0x002AACF3
        c.ecx = c.edx;  // 002AACEB mov ecx, edx
        if (c.ecx != 0) goto loc_002AACE1;  // 002AACEF jnz 0x002AACE1
        goto loc_002AACFF;  // 002AACF1 jmp 0x002AACFF
    }
    c.edx = R32(c.esi + 0xE0u);  // 002AACF3 mov edx, [esi+0xE0]
    W32(c.ecx + 0xE0u, c.edx);  // 002AACF9 mov [ecx+0xE0], edx
loc_002AACFF:
    c.ecx = R32(c.eax + 0x10u);  // 002AACFF mov ecx, [eax+0x10]
    if (c.ecx != 0) goto loc_002AAD53;  // 002AAD04 jnz 0x002AAD53
    c.edx = 0x93568Cu;  // 002AAD06 mov edx, 0x93568C
    goto loc_002AAD10;  // 002AAD0B jmp 0x002AAD10
loc_002AAD10:
    c.ecx = R32(c.eax + 0x14u);  // 002AAD10 mov ecx, [eax+0x14]
    if (c.ecx != 0) goto loc_002AAD53;  // 002AAD15 jnz 0x002AAD53
    if (R32(c.eax + 0x1Cu) != c.edx) goto loc_002AAD53;  // 002AAD1A jnz 0x002AAD53
    if (R32(c.eax + 0x20u) != c.edx) goto loc_002AAD53;  // 002AAD1F jnz 0x002AAD53
    c.ecx = R32(c.eax + 0x18u);  // 002AAD21 mov ecx, [eax+0x18]
    ua = c.ecx;
    W32(c.eax + 0x8u, 0x0u);  // 002AAD26 mov dword ptr [eax+0x08], 0x00
    if (ua == 0) goto loc_002AAD53;  // 002AAD2D jz 0x002AAD53
    c.esi = R32(0x935688u);  // 002AAD2F mov esi, [0x00935688]
    W32(c.eax + 0x18u, c.esi);  // 002AAD35 mov [eax+0x18], esi
    W32(0x935688u, c.eax);  // 002AAD38 mov [0x00935688], eax
    if (R32(c.ecx + 0x1Cu) == c.eax) {  // 002AAD40 jnz 0x002AAD47
        W32(c.ecx + 0x1Cu, c.edx);  // 002AAD42 mov [ecx+0x1C], edx
        goto loc_002AAD4A;  // 002AAD45 jmp 0x002AAD4A
    }
    W32(c.ecx + 0x20u, c.edx);  // 002AAD47 mov [ecx+0x20], edx
loc_002AAD4A:
    c.esi = R32(c.ecx + 0x10u);  // 002AAD4A mov esi, [ecx+0x10]
    ua = c.esi;
    c.eax = c.ecx;  // 002AAD4F mov eax, ecx
    if (ua == 0) goto loc_002AAD10;  // 002AAD51 jz 0x002AAD10
loc_002AAD53:
    c.ecx = R32(c.eax + 0x1Cu);  // 002AAD53 mov ecx, [eax+0x1C]
    c.edx = 0u;  // 002AAD56 xor edx, edx
    if (c.ecx != 0) {  // 002AAD5A jz 0x002AAD5F
        c.edx = R32(c.ecx + 0x8u);  // 002AAD5C mov edx, [ecx+0x08]
    }
    c.ecx = R32(c.eax + 0x20u);  // 002AAD5F mov ecx, [eax+0x20]
    if (c.ecx != 0) {  // 002AAD64 jz 0x002AAD69
        c.edx = c.edx | R32(c.ecx + 0x8u);  // 002AAD66 or edx, [ecx+0x08]
    }
    c.ecx = R32(c.eax + 0x10u);  // 002AAD69 mov ecx, [eax+0x10]
    if (c.ecx == 0) goto loc_002AAD7F;  // 002AAD6E jz 0x002AAD7F
loc_002AAD70:
    c.esi = R32(c.ecx + 0x64u);  // 002AAD70 mov esi, [ecx+0x64]
    c.ecx = R32(c.ecx + 0xE0u);  // 002AAD73 mov ecx, [ecx+0xE0]
    c.edx = c.edx | c.esi;  // 002AAD79 or edx, esi
    if (c.ecx != 0) goto loc_002AAD70;  // 002AAD7D jnz 0x002AAD70
loc_002AAD7F:
    W32(c.eax + 0x8u, c.edx);  // 002AAD7F mov [eax+0x08], edx
    c.eax = R32(c.eax + 0x18u);  // 002AAD82 mov eax, [eax+0x18]
    if (c.eax != 0) goto loc_002AAD53;  // 002AAD87 jnz 0x002AAD53
loc_002AAD89:
    c.esi = Pop(c);  // 002AAD89 pop esi
    return Ret(c);  // 002AAD8A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AACB0) { decomp::exact::SV_UnlinkEntity(ctx); }

// the client in edx
namespace decomp::exact {
// SV_BuildClientSnapshot: the client's entity (the handle +0x164: index the low 12 bits, below 0x540, in the table
// at 0x0097a968 of {entity, serial}) has its player state (+0x23c, 0x520 bytes) copied into the client (+0x170);
// an error (Com_Error) when that state has no +0x7c. Its eye (origin +0, +4, +8 plus the view height +0xac) goes
// through 0x002d9cc0 (the eye in esi, the lean +0x4c in xmm1, the z in xmm0, +0xa0, 16 and 20 on the stack), then the
// entities seen from it are gathered (0x002c1060, eax 0, the eye in edx) and sent (0x002c4c50) for the entity's
// +0x224. eax as the game leaves it (the index when there is no entity)
static void SV_BuildClientSnapshot(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.edx + 0x164u);  // 002E02C0 mov ecx, [edx+0x164]
    c.eax = c.ecx;  // 002E02C6 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E02C8 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 002E02CD sub esp, 0x0C
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002E02D5 jnl 0x002E0391
        Push(c, c.esi);  // 002E02DB push esi
        c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002E02DC mov esi, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 12u;  // 002E02E3 shr ecx, 0x0C
        if (c.ecx == c.esi) {  // 002E02E8 jnz 0x002E0390
            Push(c, c.ebx);  // 002E02EE push ebx
            c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002E02EF mov ebx, [eax*8+0x97A968]
            if (c.ebx != 0) {  // 002E02F8 jz 0x002E038F
                c.esi = R32(c.ebx + 0x23Cu);  // 002E02FE mov esi, [ebx+0x23C]
                Push(c, c.edi);  // 002E0304 push edi
                c.eax = c.edx + 0x170u;  // 002E0305 lea eax, [edx+0x170]
                c.ecx = 0x148u;  // 002E030B mov ecx, 0x148
                c.edi = c.eax;  // 002E0310 mov edi, eax
                x86_rep_movs(c, kernel::g_base, 4);  // 002E0312 rep movsd
                c.ecx = R32(c.eax + 0x7Cu);  // 002E0314 mov ecx, [eax+0x7C]
                ua = c.ecx;
                c.edi = Pop(c);  // 002E0319 pop edi
                if (ua == 0) {  // 002E031A jnz 0x002E032B
                    Push(c, 0x832B64u);  // 002E031C push 0x832B64
                    Push(c, 0x1u);  // 002E0321 push 0x01
                    CallAt(c, 0x002938F0, 0x002E0328);  // 002E0323 call 0x002938F0
                    c.esp = c.esp + 0x8u;  // 002E0328 add esp, 0x08
                }
                LoadSS(c, 0, R32(c.eax));  // 002E032B movss xmm0, dword ptr [eax]
                c.ecx = R32(c.eax + 0xA0u);  // 002E032F mov ecx, [eax+0xA0]
                LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 002E0335 movss xmm1, dword ptr [eax+0x4C]
                W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002E033A movss [esp+0x08], xmm0
                LoadSS(c, 0, R32(c.eax + 0x4u));  // 002E0340 movss xmm0, dword ptr [eax+0x04]
                Push(c, 0x41A00000u);  // 002E0345 push 0x41A00000
                W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E034A movss [esp+0x10], xmm0
                LoadSS(c, 0, R32(c.eax + 0xACu));  // 002E0350 movss xmm0, dword ptr [eax+0xAC]
                c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);  // 002E0358 addss xmm0, [eax+0x08]
                Push(c, 0x41800000u);  // 002E035D push 0x41800000
                Push(c, c.ecx);  // 002E0362 push ecx
                c.esi = c.esp + 0x14u;  // 002E0363 lea esi, [esp+0x14]
                W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002E0367 movss [esp+0x1C], xmm0
                CallAt(c, 0x002D9CC0, 0x002E0372);  // 002E036D call 0x002D9CC0
                c.ebx = R32(c.ebx + 0x224u);  // 002E0372 mov ebx, [ebx+0x224]
                c.esp = c.esp + 0xCu;  // 002E0378 add esp, 0x0C
                Push(c, c.ebx);  // 002E037B push ebx
                c.eax = 0u;  // 002E037C xor eax, eax
                c.edx = c.esi;  // 002E037E mov edx, esi
                CallAt(c, 0x002C1060, 0x002E0385);  // 002E0380 call 0x002C1060
                c.edx = c.eax;  // 002E0385 mov edx, eax
                CallAt(c, 0x002C4C50, 0x002E038C);  // 002E0387 call 0x002C4C50
                c.esp = c.esp + 0x4u;  // 002E038C add esp, 0x04
            }
            c.ebx = Pop(c);  // 002E038F pop ebx
        }
        c.esi = Pop(c);  // 002E0390 pop esi
    }
    c.esp = c.esp + 0xCu;  // 002E0391 add esp, 0x0C
    return Ret(c);  // 002E0394 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E02C0) { decomp::exact::SV_BuildClientSnapshot(ctx); }

// the point, passEntityNum and contentmask on the stack
namespace decomp::exact {
// SV_PointContents: the world's contents at a point (CM_PointContents 0x002cc480, the point in eax, model 0 in ecx)
// or'ed with those of every entity there but passEntityNum (SV_AreaEntities 0x002cc400 into a zeroed list of 0x540 on
// the stack; each entity's clip model or a temporary box, as in SV_ClipHandleForEntity, then
// CM_TransformedPointContents 0x002db500: origin +0x140 in eax, angles +0x150 in edx, the model in ebx, the point on
// the stack), masked by contentmask. The frame is the game's (8-aligned below the saved ebp, 0x150c bytes, then the
// saved ebx, esi, edi; the list at +0x18). ecx the mask, as the game leaves it
static void SV_PointContents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E01A0 push ebp
    c.ebp = c.esp;  // 002E01A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002E01A3 and esp, 0xFFFFFFF8
    c.eax = 0x150Cu;  // 002E01A6 mov eax, 0x150C
    CallAt(c, 0x001F0FB0, 0x002E01B0);  // 002E01AB call 0x001F0FB0
    Push(c, c.ebx);  // 002E01B0 push ebx
    Push(c, c.esi);  // 002E01B1 push esi
    Push(c, c.edi);  // 002E01B2 push edi
    c.eax = 0u;  // 002E01B3 xor eax, eax
    c.ecx = 0x540u;  // 002E01B5 mov ecx, 0x540
    c.edi = c.esp + 0x18u;  // 002E01BA lea edi, [esp+0x18]
    x86_rep_stos(c, kernel::g_base, 4);  // 002E01BE rep stosd
    c.edi = R32(c.ebp + 0x8u);  // 002E01C0 mov edi, [ebp+0x08]
    c.ecx = 0u;  // 002E01C3 xor ecx, ecx
    c.eax = c.edi;  // 002E01C5 mov eax, edi
    CallAt(c, 0x002CC480, 0x002E01CC);  // 002E01C7 call 0x002CC480
    W32(c.esp + 0xCu, c.eax);  // 002E01CC mov [esp+0x0C], eax
    c.eax = R32(c.ebp + 0x10u);  // 002E01D0 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 002E01D3 push eax
    c.ecx = c.esp + 0x1Cu;  // 002E01D4 lea ecx, [esp+0x1C]
    Push(c, 0x540u);  // 002E01D8 push 0x540
    Push(c, c.ecx);  // 002E01DD push ecx
    c.eax = c.edi;  // 002E01DE mov eax, edi
    c.ecx = c.edi;  // 002E01E0 mov ecx, edi
    CallAt(c, 0x002CC400, 0x002E01E7);  // 002E01E2 call 0x002CC400
    c.edx = 0u;  // 002E01E7 xor edx, edx
    c.esp = c.esp + 0xCu;  // 002E01E9 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 002E01EE mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.edx);  // 002E01F2 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_002E02A2;  // 002E01F6 jle 0x002E02A2
    c.esp = c.esp;  // 002E01FC lea esp, [esp]
loc_002E0200:
    c.ecx = R32(c.esp + c.edx * 4 + 0x18u);  // 002E0200 mov ecx, [esp+edx*4+0x18]
    if (c.ecx == R32(c.ebp + 0xCu)) goto loc_002E0295;  // 002E0207 jz 0x002E0295
    c.eax = c.ecx;  // 002E020D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E020F and eax, 0xFFF
    c.esi = 0u;  // 002E0214 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002E0232;  // 002E021B jnl 0x002E0232
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002E021D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E0224 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002E0232;  // 002E0229 jnz 0x002E0232
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002E022B mov esi, [eax*8+0x97A968]
loc_002E0232:
    c.ebx = R32(c.esi + 0xDCu);  // 002E0232 mov ebx, [esi+0xDC]
    if (c.ebx != 0) goto loc_002E026E;  // 002E023A jnz 0x002E026E
    c.eax = R32(c.esi + 0xD4u);  // 002E023C mov eax, [esi+0xD4]
    c.edx = R32(c.esi + 0x134u);  // 002E0242 mov edx, [esi+0x134]
    c.ecx = c.esi + 0xE0u;  // 002E0248 lea ecx, [esi+0xE0]
    Push(c, c.edx);  // 002E024E push edx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x2u;
    Push(c, c.ecx);  // 002E0252 push ecx
    c.eax = c.esi + 0xF0u;  // 002E0253 lea eax, [esi+0xF0]
    if ((ua & ub) != 0) {  // 002E0259 jz 0x002E0262
        c.edx = 0x1u;  // 002E025B mov edx, 0x01
        goto loc_002E0264;  // 002E0260 jmp 0x002E0264
    }
    c.edx = 0u;  // 002E0262 xor edx, edx
loc_002E0264:
    CallAt(c, 0x002CCC50, 0x002E0269);  // 002E0264 call 0x002CCC50
    c.esp = c.esp + 0x8u;  // 002E0269 add esp, 0x08
    c.ebx = c.eax;  // 002E026C mov ebx, eax
loc_002E026E:
    c.edx = c.esi + 0x150u;  // 002E026E lea edx, [esi+0x150]
    c.eax = c.esi + 0x140u;  // 002E0274 lea eax, [esi+0x140]
    Push(c, c.edi);  // 002E027A push edi
    CallAt(c, 0x002DB500, 0x002E0280);  // 002E027B call 0x002DB500
    c.ecx = R32(c.esp + 0x10u);  // 002E0280 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002E0284 mov edx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 002E0288 add esp, 0x04
    c.ecx = c.ecx | c.eax;  // 002E028B or ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 002E028D mov eax, [esp+0x14]
    W32(c.esp + 0xCu, c.ecx);  // 002E0291 mov [esp+0x0C], ecx
loc_002E0295:
    c.edx = c.edx + 1u;  // 002E0295 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002E0298 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E0200;  // 002E029C jl 0x002E0200
loc_002E02A2:
    c.eax = R32(c.esp + 0xCu);  // 002E02A2 mov eax, [esp+0x0C]
    c.ecx = R32(c.ebp + 0x10u);  // 002E02A6 mov ecx, [ebp+0x10]
    c.edi = Pop(c);  // 002E02A9 pop edi
    c.esi = Pop(c);  // 002E02AA pop esi
    c.eax = c.eax & c.ecx;  // 002E02AB and eax, ecx
    c.ebx = Pop(c);  // 002E02AD pop ebx
    c.esp = c.ebp;  // 002E02AE mov esp, ebp
    c.ebp = Pop(c);  // 002E02B0 pop ebp
    return Ret(c);  // 002E02B1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E01A0) { decomp::exact::SV_PointContents(ctx); }

// mins in eax, maxs in edi, start in esi, end on the stack; the exit fraction starts as xmm4
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// SegmentMissesBounds: whether the segment from start (esi) to end misses the box [mins (eax), maxs (edi)]: each
// axis clips the entry and exit fractions, first against mins with its distances times 0x0083eb34, then against maxs
// (times 1); true as soon as both ends lie outside one plane or the entry passes the exit. The exit fraction starts
// as the caller's xmm4. The bounds go through the aligned frame; ecx, edx and xmm0 to xmm7 as the game leaves them
static void SegmentMissesBounds(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C0F60 push ebp
    c.ebp = c.esp;  // 002C0F61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C0F63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002C0F66 sub esp, 0x10
    c.edx = R32(c.eax + 0x4u);  // 002C0F69 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 002C0F6C mov ecx, [eax]
    c.xmm[6] = X86Xmm{};  // 002C0F6E xorps xmm6, xmm6
    LoadSS(c, 5, R32(0x83EB34u));  // 002C0F71 movss xmm5, dword ptr [0x0083EB34]
    LoadSS(c, 7, R32(0x83EC68u));  // 002C0F79 movss xmm7, dword ptr [0x0083EC68]
    W32(c.esp + 0x4u, c.edx);  // 002C0F81 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 002C0F85 mov edx, [eax+0x0C]
    W32(c.esp + 0xCu, c.edx);  // 002C0F88 mov [esp+0x0C], edx
    c.edx = R32(c.ebp + 0x8u);  // 002C0F8C mov edx, [ebp+0x08]
    W32(c.esp, c.ecx);  // 002C0F8F mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C0F92 mov ecx, [eax+0x08]
    c.xmm[3] = c.xmm[6];  // 002C0F95 movaps xmm3, xmm6
    c.edx = c.edx - c.esi;  // 002C0F98 sub edx, esi
loc_002C0F9A:
    W32(c.esp + 0x8u, c.ecx);  // 002C0F9A mov [esp+0x08], ecx
    c.eax = 0u;  // 002C0F9E xor eax, eax
loc_002C0FA0:
    LoadSS(c, 1, R32(c.esi + c.eax * 4));  // 002C0FA0 movss xmm1, dword ptr [esi+eax*4]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.eax * 4);  // 002C0FA5 subss xmm1, [esp+eax*4]
    c.ecx = c.esi + c.eax * 4;  // 002C0FAA lea ecx, [esi+eax*4]
    LoadSS(c, 0, R32(c.ecx + c.edx * 1));  // 002C0FAD movss xmm0, dword ptr [ecx+edx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.eax * 4);  // 002C0FB2 subss xmm0, [esp+eax*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002C0FB7 mulss xmm0, xmm5
    fa = c.xmm[0].f[0]; fb = c.xmm[6].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 002C0FBE mulss xmm1, xmm5
    if (fa > fb) {  // 002C0FC2 jbe 0x002C0FE9
        if (c.xmm[1].f[0] > c.xmm[6].f[0]) goto loc_002C1044;  // 002C0FC7 jnbe 0x002C1044
        c.xmm[2] = c.xmm[0];  // 002C0FC9 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002C0FCC subss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 002C0FD0 movaps xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002C0FD3 subss xmm0, xmm7
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002C0FD7 mulss xmm1, xmm3
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002C100D;  // 002C0FDE jbe 0x002C100D
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002C0FE0 divss xmm0, xmm2
        c.xmm[3] = c.xmm[0];  // 002C0FE4 movaps xmm3, xmm0
        goto loc_002C1008;  // 002C0FE7 jmp 0x002C1008
    }
    if (!(c.xmm[1].f[0] > c.xmm[6].f[0])) goto loc_002C100D;  // 002C0FEC jbe 0x002C100D
    c.xmm[2] = c.xmm[0];  // 002C0FEE movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002C0FF1 subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 002C0FF5 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 002C0FF8 mulss xmm1, xmm4
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002C100D;  // 002C0FFF jbe 0x002C100D
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002C1001 divss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002C1005 movaps xmm4, xmm0
loc_002C1008:
    if (c.xmm[3].f[0] >= c.xmm[4].f[0]) goto loc_002C1044;  // 002C100B jnb 0x002C1044
loc_002C100D:
    c.eax = c.eax + 1u;  // 002C100D inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_002C0FA0;  // 002C1011 jl 0x002C0FA0
    LoadSS(c, 0, R32(0x83EB20u));  // 002C1013 movss xmm0, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[0].f[0]));  // 002C101E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C104D;  // 002C1022 jnp 0x002C104D
    c.eax = c.edi;  // 002C1024 mov eax, edi
    c.ecx = R32(c.eax);  // 002C1026 mov ecx, [eax]
    W32(c.esp, c.ecx);  // 002C1028 mov [esp], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002C102B mov ecx, [eax+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 002C102E mov [esp+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C1032 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002C1035 mov eax, [eax+0x0C]
    c.xmm[5] = c.xmm[0];  // 002C1038 movaps xmm5, xmm0
    W32(c.esp + 0xCu, c.eax);  // 002C103B mov [esp+0x0C], eax
    goto loc_002C0F9A;  // 002C103F jmp 0x002C0F9A
loc_002C1044:
    c.eax = 0x1u;  // 002C1044 mov eax, 0x01
    c.esp = c.ebp;  // 002C1049 mov esp, ebp
    c.ebp = Pop(c);  // 002C104B pop ebp
    return Ret(c);  // 002C104C ret
loc_002C104D:
    c.eax = 0u;  // 002C104D xor eax, eax
    c.esp = c.ebp;  // 002C104F mov esp, ebp
    c.ebp = Pop(c);  // 002C1051 pop ebp
    return Ret(c);  // 002C1052 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0F60) { decomp::exact::SegmentMissesBounds(ctx); }
namespace decomp {
namespace {

constexpr uint32_t kZMallocThunk = 0x00042C10;
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kComMemset = 0x002971A0;

}  // namespace
}  // namespace

// the frames in esi, the count in eax
namespace decomp::exact {
// SV_AllocClientFrames: a client's frame records (in esi): count (in eax) frames of 0x180 bytes (+8, the size +4,
// the current frame +0x14 at the first) and two arrays of count words (+0x10, +0xc), all cleared
static void SV_AllocClientFrames(X86Context& c) {
    Push(c, c.ebx);  // 002AF580 push ebx
    Push(c, c.ebp);  // 002AF581 push ebp
    Push(c, c.edi);  // 002AF582 push edi
    c.ebx = c.eax;  // 002AF583 mov ebx, eax
    c.edi = c.ebx + c.ebx * 2;  // 002AF585 lea edi, [ebx+ebx*2]
    c.edi = c.edi << 7u;  // 002AF588 shl edi, 0x07
    Push(c, c.edi);  // 002AF58B push edi
    W32(c.esi + 0x4u, c.edi);  // 002AF58C mov [esi+0x04], edi
    CallAt(c, 0x00042C10, 0x002AF594);  // 002AF58F call 0x00042C10
    Push(c, c.edi);  // 002AF594 push edi
    c.ebp = c.eax;  // 002AF595 mov ebp, eax
    Push(c, 0x0u);  // 002AF597 push 0x00
    Push(c, c.ebp);  // 002AF599 push ebp
    CallAt(c, 0x002971A0, 0x002AF59F);  // 002AF59A call 0x002971A0
    c.edi = c.ebx * 4;  // 002AF59F lea edi, [ebx*4]
    Push(c, c.edi);  // 002AF5A6 push edi
    W32(c.esi + 0x8u, c.ebp);  // 002AF5A7 mov [esi+0x08], ebp
    CallAt(c, 0x00042C10, 0x002AF5AF);  // 002AF5AA call 0x00042C10
    Push(c, c.edi);  // 002AF5AF push edi
    c.ebx = c.eax;  // 002AF5B0 mov ebx, eax
    Push(c, 0x0u);  // 002AF5B2 push 0x00
    Push(c, c.ebx);  // 002AF5B4 push ebx
    CallAt(c, 0x002971A0, 0x002AF5BA);  // 002AF5B5 call 0x002971A0
    Push(c, c.edi);  // 002AF5BA push edi
    W32(c.esi + 0x10u, c.ebx);  // 002AF5BB mov [esi+0x10], ebx
    CallAt(c, 0x00042C10, 0x002AF5C3);  // 002AF5BE call 0x00042C10
    Push(c, c.edi);  // 002AF5C3 push edi
    c.ebx = c.eax;  // 002AF5C4 mov ebx, eax
    Push(c, 0x0u);  // 002AF5C6 push 0x00
    Push(c, c.ebx);  // 002AF5C8 push ebx
    CallAt(c, 0x002971A0, 0x002AF5CE);  // 002AF5C9 call 0x002971A0
    c.eax = R32(c.esi + 0x8u);  // 002AF5CE mov eax, [esi+0x08]
    c.esp = c.esp + 0x30u;  // 002AF5D1 add esp, 0x30
    c.edi = Pop(c);  // 002AF5D4 pop edi
    c.ebp = Pop(c);  // 002AF5D5 pop ebp
    W32(c.esi + 0xCu, c.ebx);  // 002AF5D6 mov [esi+0x0C], ebx
    W32(c.esi + 0x14u, c.eax);  // 002AF5D9 mov [esi+0x14], eax
    c.ebx = Pop(c);  // 002AF5DC pop ebx
    return Ret(c);  // 002AF5DD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AF580) { decomp::exact::SV_AllocClientFrames(ctx); }

// the frames in esi
namespace decomp::exact {
// SV_FreeClientFrames: a client's frame records (in esi) freed when it has any, and its size (+4) cleared
static void SV_FreeClientFrames(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002AF4F0 push ebp
    c.ebp = c.esp;  // 002AF4F1 mov ebp, esp
    c.esp = c.esp - 0xCu;  // 002AF4F3 sub esp, 0x0C
    c.eax = R32(c.esi + 0x4u);  // 002AF4F6 mov eax, [esi+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 002AF4FB push edi
    c.edi = c.esi + 0x4u;  // 002AF4FC lea edi, [esi+0x04]
    if (ua != 0) {  // 002AF4FF jz 0x002AF56C
        c.eax = R32(c.esi + 0x8u);  // 002AF501 mov eax, [esi+0x08]
        Push(c, c.ebx);  // 002AF504 push ebx
        Push(c, c.eax);  // 002AF505 push eax
        CallAt(c, 0x000428D0, 0x002AF50B);  // 002AF506 call 0x000428D0
        c.ecx = R32(c.esi + 0x10u);  // 002AF50B mov ecx, [esi+0x10]
        Push(c, c.ecx);  // 002AF50E push ecx
        CallAt(c, 0x000428D0, 0x002AF514);  // 002AF50F call 0x000428D0
        c.edx = R32(c.esi + 0xCu);  // 002AF514 mov edx, [esi+0x0C]
        Push(c, c.edx);  // 002AF517 push edx
        CallAt(c, 0x000428D0, 0x002AF51D);  // 002AF518 call 0x000428D0
        c.esp = c.esp + 0xCu;  // 002AF51D add esp, 0x0C
        W32(c.ebp - 0x4u, 0x4u);  // 002AF520 mov dword ptr [ebp-0x04], 0x04
        W32(c.ebp - 0x8u, 0x0u);  // 002AF527 mov dword ptr [ebp-0x08], 0x00
        W32(c.ebp - 0xCu, c.edi);  // 002AF52E mov [ebp-0x0C], edi
        c.edx = R32(c.ebp - 0xCu);  // 002AF531 mov edx, [ebp-0x0C]
        c.eax = R32(c.ebp - 0x8u);  // 002AF534 mov eax, [ebp-0x08]
        SetHigh8(c.eax, (c.eax & 0xFF));  // 002AF537 mov ah, al
        c.ebx = c.eax;  // 002AF539 mov ebx, eax
        c.ebx = c.ebx & 0xFFFFu;  // 002AF53B and ebx, 0xFFFF
        c.eax = c.eax << 16u;  // 002AF541 shl eax, 0x10
        c.eax = c.eax + c.ebx;  // 002AF544 add eax, ebx
        c.ecx = R32(c.ebp - 0x4u);  // 002AF546 mov ecx, [ebp-0x04]
        if (int32_t(c.ecx) >= int32_t(0x4u)) {  // 002AF54C jl 0x002AF556
            W32(c.edx, c.eax);  // 002AF54E mov [edx], eax
            c.edx = c.edx + 0x4u;  // 002AF550 add edx, 0x04
            c.ecx = c.ecx - 0x4u;  // 002AF553 sub ecx, 0x04
        }
        if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 002AF559 jl 0x002AF564
            W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 002AF55B mov word ptr [edx], ax
            c.edx = c.edx + 0x2u;  // 002AF55E add edx, 0x02
            c.ecx = c.ecx - 0x2u;  // 002AF561 sub ecx, 0x02
        }
        if (c.ecx != 0x0u) {  // 002AF567 jz 0x002AF56B
            W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002AF569 mov byte ptr [edx], al
        }
        c.ebx = Pop(c);  // 002AF56B pop ebx
    }
    c.edi = Pop(c);  // 002AF56C pop edi
    c.esp = c.ebp;  // 002AF56D mov esp, ebp
    c.ebp = Pop(c);  // 002AF56F pop ebp
    return Ret(c);  // 002AF570 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AF4F0) { decomp::exact::SV_FreeClientFrames(ctx); }

// the sector in edi; the mins and maxs on the stack
namespace decomp::exact {
// SV_SplitSector: a world sector (edi: axis +0, split +0xc, entities +0x10 linked by +0xe0, static models +0x14
// linked by +0xdc, children +0x1c/+0x20, the empty node 0x0093568c for none) whose box is mins to maxs, split: each
// entity wholly above the split (its absmin +0x138 by axis) or below it (absmax +0x140) moved into that child (made
// from the free list as SV_AllocSector does it, the parent kept at the child's +0x18), the child's contents (+8)
// taking the entity's (+0x64); then the static models likewise (bounds +0xa0, +0xac; children made by SV_AllocSector;
// the child's +4 taking the model's contents, its record +0x68's +0x40). Stops when no child can be made. eax, ecx,
// edx and xmm0..xmm4 as the game leaves them
static void SV_SplitSector(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 002B1F70 sub esp, 0x18
    c.edx = R32(c.edi + 0x10u);  // 002B1F73 mov edx, [edi+0x10]
    ua = c.edx;
    c.eax = R32(c.edi);  // 002B1F78 mov eax, [edi]
    LoadSS(c, 2, R32(c.edi + 0xCu));  // 002B1F7A movss xmm2, dword ptr [edi+0x0C]
    Push(c, c.ebx);  // 002B1F7F push ebx
    Push(c, c.ebp);  // 002B1F80 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 002B1F81 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 002B1F85 push esi
    c.esi = R32(c.esp + 0x28u);  // 002B1F86 mov esi, [esp+0x28]
    W32(c.esp + 0x10u, c.eax);  // 002B1F8A mov [esp+0x10], eax
    W32(c.esp + 0xCu, 0x0u);  // 002B1F8E mov dword ptr [esp+0x0C], 0x00
    if (ua == 0) goto loc_002B2137;  // 002B1F96 jz 0x002B2137
    LoadSS(c, 3, R32(0x83EBF4u));  // 002B1F9C movss xmm3, dword ptr [0x0083EBF4]
    LoadSS(c, 4, R32(0x83EB24u));  // 002B1FA4 movss xmm4, dword ptr [0x0083EB24]
    c.esp = c.esp;  // 002B1FAC lea esp, [esp]
loc_002B1FB0:
    LoadSS(c, 0, R32(c.edx + c.eax * 4 + 0x138u));  // 002B1FB0 movss xmm0, dword ptr [edx+eax*4+0x138]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002B204E;  // 002B1FBC jbe 0x002B204E
    c.eax = R32(c.edi + 0x1Cu);  // 002B1FC2 mov eax, [edi+0x1C]
    if (c.eax != 0x93568Cu) goto loc_002B20E1;  // 002B1FCA jnz 0x002B20E1
    c.eax = R32(0x935688u);  // 002B1FD0 mov eax, [0x00935688]
    if (c.eax == 0) goto loc_002B21F4;  // 002B1FD7 jz 0x002B21F4
    LoadSS(c, 0, R32(c.ebp));  // 002B1FDD movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 002B1FE2 subss xmm0, [esi]
    LoadSS(c, 1, R32(c.ebp + 0x4u));  // 002B1FE6 movss xmm1, dword ptr [ebp+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 002B1FEB subss xmm1, [esi+0x04]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B1FF3 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002B1FF9 movss [esp+0x18], xmm1
    if (fa >= fb) {  // 002B1FFF jb 0x002B2008
        c.ecx = 0x1u;  // 002B2001 mov ecx, 0x01
        goto loc_002B200A;  // 002B2006 jmp 0x002B200A
    }
    c.ecx = 0u;  // 002B2008 xor ecx, ecx
loc_002B200A:
    if (c.xmm[3].f[0] >= F(c.esp + c.ecx * 4 + 0x14u)) goto loc_002B21F4;  // 002B200F jnb 0x002B21F4
    c.esi = R32(c.eax + 0x18u);  // 002B2015 mov esi, [eax+0x18]
    W32(0x935688u, c.esi);  // 002B2018 mov [0x00935688], esi
    c.esi = R32(c.esp + 0x28u);  // 002B201E mov esi, [esp+0x28]
    c.ebx = c.eax + 0x18u;  // 002B2022 lea ebx, [eax+0x18]
    W32(c.eax, c.ecx);  // 002B2025 mov [eax], ecx
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 002B2027 movss xmm0, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + c.ecx * 4);  // 002B202C addss xmm0, [ebp+ecx*4]
    c.ecx = 0x93568Cu;  // 002B2032 mov ecx, 0x93568C
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002B2037 mulss xmm0, xmm4
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002B203B movss [eax+0x0C], xmm0
    W32(c.eax + 0x1Cu, c.ecx);  // 002B2040 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 002B2043 mov [eax+0x20], ecx
    W32(c.edi + 0x1Cu, c.eax);  // 002B2046 mov [edi+0x1C], eax
    goto loc_002B20DF;  // 002B2049 jmp 0x002B20DF
loc_002B204E:
    if (!(c.xmm[2].f[0] > F(c.edx + c.eax * 4 + 0x140u))) goto loc_002B2125;  // 002B2056 jbe 0x002B2125
    c.eax = R32(c.edi + 0x20u);  // 002B205C mov eax, [edi+0x20]
    if (c.eax != 0x93568Cu) goto loc_002B20E1;  // 002B2064 jnz 0x002B20E1
    c.eax = R32(0x935688u);  // 002B2066 mov eax, [0x00935688]
    if (c.eax == 0) goto loc_002B21F4;  // 002B206D jz 0x002B21F4
    LoadSS(c, 0, R32(c.ebp));  // 002B2073 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 002B2078 subss xmm0, [esi]
    LoadSS(c, 1, R32(c.ebp + 0x4u));  // 002B207C movss xmm1, dword ptr [ebp+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 002B2081 subss xmm1, [esi+0x04]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B2089 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002B208F movss [esp+0x20], xmm1
    if (fa >= fb) {  // 002B2095 jb 0x002B209E
        c.ecx = 0x1u;  // 002B2097 mov ecx, 0x01
        goto loc_002B20A0;  // 002B209C jmp 0x002B20A0
    }
    c.ecx = 0u;  // 002B209E xor ecx, ecx
loc_002B20A0:
    if (c.xmm[3].f[0] >= F(c.esp + c.ecx * 4 + 0x1Cu)) goto loc_002B21F4;  // 002B20A5 jnb 0x002B21F4
    c.esi = R32(c.eax + 0x18u);  // 002B20AB mov esi, [eax+0x18]
    W32(0x935688u, c.esi);  // 002B20AE mov [0x00935688], esi
    c.esi = R32(c.esp + 0x28u);  // 002B20B4 mov esi, [esp+0x28]
    c.ebx = c.eax + 0x18u;  // 002B20B8 lea ebx, [eax+0x18]
    W32(c.eax, c.ecx);  // 002B20BB mov [eax], ecx
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 002B20BD movss xmm0, dword ptr [esi+ecx*4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + c.ecx * 4);  // 002B20C2 addss xmm0, [ebp+ecx*4]
    c.ecx = 0x93568Cu;  // 002B20C8 mov ecx, 0x93568C
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002B20CD mulss xmm0, xmm4
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002B20D1 movss [eax+0x0C], xmm0
    W32(c.eax + 0x1Cu, c.ecx);  // 002B20D6 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 002B20D9 mov [eax+0x20], ecx
    W32(c.edi + 0x20u, c.eax);  // 002B20DC mov [edi+0x20], eax
loc_002B20DF:
    W32(c.ebx, c.edi);  // 002B20DF mov [ebx], edi
loc_002B20E1:
    c.ecx = R32(c.edx + 0xE0u);  // 002B20E1 mov ecx, [edx+0xE0]
    W32(c.edx + 0xDCu, c.eax);  // 002B20E7 mov [edx+0xDC], eax
    c.ebx = R32(c.eax + 0x10u);  // 002B20ED mov ebx, [eax+0x10]
    W32(c.edx + 0xE0u, c.ebx);  // 002B20F0 mov [edx+0xE0], ebx
    c.ebx = R32(c.eax + 0x8u);  // 002B20F6 mov ebx, [eax+0x08]
    W32(c.eax + 0x10u, c.edx);  // 002B20F9 mov [eax+0x10], edx
    c.edx = R32(c.edx + 0x64u);  // 002B20FC mov edx, [edx+0x64]
    c.ebx = c.ebx | c.edx;  // 002B20FF or ebx, edx
    W32(c.eax + 0x8u, c.ebx);  // 002B2101 mov [eax+0x08], ebx
    c.eax = R32(c.esp + 0xCu);  // 002B2104 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 002B210A jnz 0x002B2117
        c.eax = R32(c.esp + 0x10u);  // 002B210C mov eax, [esp+0x10]
        W32(c.edi + 0x10u, c.ecx);  // 002B2110 mov [edi+0x10], ecx
        c.edx = c.ecx;  // 002B2113 mov edx, ecx
        goto loc_002B212F;  // 002B2115 jmp 0x002B212F
    }
    W32(c.eax + 0xE0u, c.ecx);  // 002B2117 mov [eax+0xE0], ecx
    c.eax = R32(c.esp + 0x10u);  // 002B211D mov eax, [esp+0x10]
    c.edx = c.ecx;  // 002B2121 mov edx, ecx
    goto loc_002B212F;  // 002B2123 jmp 0x002B212F
loc_002B2125:
    W32(c.esp + 0xCu, c.edx);  // 002B2125 mov [esp+0x0C], edx
    c.edx = R32(c.edx + 0xE0u);  // 002B2129 mov edx, [edx+0xE0]
loc_002B212F:
    if (c.edx != 0) goto loc_002B1FB0;  // 002B2131 jnz 0x002B1FB0
loc_002B2137:
    c.ebx = R32(c.edi + 0x14u);  // 002B2137 mov ebx, [edi+0x14]
    ua = c.ebx;
    W32(c.esp + 0xCu, 0x0u);  // 002B213C mov dword ptr [esp+0x0C], 0x00
    if (ua == 0) goto loc_002B21F4;  // 002B2144 jz 0x002B21F4
    c.ebx = c.ebx;  // 002B214A lea ebx, [ebx]
loc_002B2150:
    LoadSS(c, 0, R32(c.ebx + c.eax * 4 + 0xA0u));  // 002B2150 movss xmm0, dword ptr [ebx+eax*4+0xA0]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002B215C jbe 0x002B217C
        c.eax = R32(c.edi + 0x1Cu);  // 002B215E mov eax, [edi+0x1C]
        if (c.eax != 0x93568Cu) goto loc_002B21A1;  // 002B2166 jnz 0x002B21A1
        c.edx = c.ebp;  // 002B2168 mov edx, ebp
        CallAt(c, 0x002AAE40, 0x002B216F);  // 002B216A call 0x002AAE40
        if (c.eax == 0) goto loc_002B21F4;  // 002B2171 jz 0x002B21F4
        W32(c.edi + 0x1Cu, c.eax);  // 002B2177 mov [edi+0x1C], eax
        goto loc_002B219E;  // 002B217A jmp 0x002B219E
    }
    if (!(c.xmm[2].f[0] > F(c.ebx + c.eax * 4 + 0xACu))) goto loc_002B21E2;  // 002B2184 jbe 0x002B21E2
    c.eax = R32(c.edi + 0x20u);  // 002B2186 mov eax, [edi+0x20]
    if (c.eax != 0x93568Cu) goto loc_002B21A1;  // 002B218E jnz 0x002B21A1
    c.edx = c.ebp;  // 002B2190 mov edx, ebp
    CallAt(c, 0x002AAE40, 0x002B2197);  // 002B2192 call 0x002AAE40
    if (c.eax == 0) goto loc_002B21F4;  // 002B2199 jz 0x002B21F4
    W32(c.edi + 0x20u, c.eax);  // 002B219B mov [edi+0x20], eax
loc_002B219E:
    W32(c.eax + 0x18u, c.edi);  // 002B219E mov [eax+0x18], edi
loc_002B21A1:
    c.ecx = R32(c.ebx + 0xDCu);  // 002B21A1 mov ecx, [ebx+0xDC]
    c.edx = R32(c.eax + 0x14u);  // 002B21A7 mov edx, [eax+0x14]
    W32(c.ebx + 0xDCu, c.edx);  // 002B21AA mov [ebx+0xDC], edx
    W32(c.eax + 0x14u, c.ebx);  // 002B21B0 mov [eax+0x14], ebx
    c.edx = R32(c.ebx + 0x68u);  // 002B21B3 mov edx, [ebx+0x68]
    c.ebx = R32(c.eax + 0x4u);  // 002B21B6 mov ebx, [eax+0x04]
    c.edx = R32(c.edx + 0x40u);  // 002B21B9 mov edx, [edx+0x40]
    c.ebx = c.ebx | c.edx;  // 002B21BC or ebx, edx
    W32(c.eax + 0x4u, c.ebx);  // 002B21BE mov [eax+0x04], ebx
    c.eax = R32(c.esp + 0xCu);  // 002B21C1 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 002B21C7 jnz 0x002B21D4
        c.eax = R32(c.esp + 0x10u);  // 002B21C9 mov eax, [esp+0x10]
        W32(c.edi + 0x14u, c.ecx);  // 002B21CD mov [edi+0x14], ecx
        c.ebx = c.ecx;  // 002B21D0 mov ebx, ecx
        goto loc_002B21EC;  // 002B21D2 jmp 0x002B21EC
    }
    W32(c.eax + 0xDCu, c.ecx);  // 002B21D4 mov [eax+0xDC], ecx
    c.eax = R32(c.esp + 0x10u);  // 002B21DA mov eax, [esp+0x10]
    c.ebx = c.ecx;  // 002B21DE mov ebx, ecx
    goto loc_002B21EC;  // 002B21E0 jmp 0x002B21EC
loc_002B21E2:
    W32(c.esp + 0xCu, c.ebx);  // 002B21E2 mov [esp+0x0C], ebx
    c.ebx = R32(c.ebx + 0xDCu);  // 002B21E6 mov ebx, [ebx+0xDC]
loc_002B21EC:
    if (c.ebx != 0) goto loc_002B2150;  // 002B21EE jnz 0x002B2150
loc_002B21F4:
    c.esi = Pop(c);  // 002B21F4 pop esi
    c.ebp = Pop(c);  // 002B21F5 pop ebp
    c.ebx = Pop(c);  // 002B21F6 pop ebx
    c.esp = c.esp + 0x18u;  // 002B21F7 add esp, 0x18
    return Ret(c);  // 002B21FA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1F70) { decomp::exact::SV_SplitSector(ctx); }

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;


// SV_MapRestartInternal_f (002CFC20): "map_restart_internal": checkpoint "0" (forced), 0x0095f678/0x0095f679
// cleared, the game's checkpoint (0x0095f4e0) cleared (G_ClearCheckpoint), 0x002fc2a0(0x008dd1d8), restart flag
// 0x0095f508 = 1.
void SV_MapRestartInternal_f(X86Context& c) {
    Push(c, c.edi);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    W8(0x95F678u, uint8_t(0x0u));
    W8(0x95F679u, uint8_t(0x0u));
    CallAt(c, 0x0029C030, 0x002CFC40);
    c.edi = R32(0x95F4E0u);
    c.esp = c.esp + 0xCu;
    W8(c.edi, uint8_t(0x0u));
    CallAt(c, 0x002CDBC0, 0x002CFC51);
    Push(c, 0x8DD1D8u);
    CallAt(c, 0x002FC2A0, 0x002CFC5B);
    W8(0x95F508u, uint8_t(0x1u));
    c.edi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
namespace decomp::exact {
// SV_MapRestartComp_f (002C0100)
static void SV_MapRestartComp_f(X86Context& c) {
    Push(c, 0x8DD1D8u);  // 002C0100 push 0x8DD1D8
    CallAt(c, 0x002FC2A0, 0x002C010A);  // 002C0105 call 0x002FC2A0
    W8(0x95F508u, uint8_t(0x1u));  // 002C010A mov byte ptr [0x0095F508], 0x01
    return Ret(c);  // 002C0111 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0100) { decomp::exact::SV_MapRestartComp_f(ctx); }
DECOMP_FUNC(002CFC20) { decomp::SV_MapRestartInternal_f(ctx); }
// ---- from sv_configstring.cpp ----
// A server configstring set and sent to the client.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
namespace decomp {
namespace {
constexpr uint32_t kSvState = 0x00964CD4;        // sv.state (2: the game)
constexpr uint32_t kClient = 0x00927E8C;         // the client (its state +0: 1 connected)
uint8_t B(uint32_t a) { return kernel::G<uint8_t>(a); }

}  // namespace

}  // namespace

// index and text on the stack
namespace decomp::exact {
// SV_SetConfigstring (index, text): an index outside 0..1023 an error; a null text is "" (written back to the
// argument); unchanged when equal to the configstring (the compiler's inline strcmp through cl, bl and dl); else
// the configstring set, and while the game runs with the client connected it is sent: "cs %i \"%s\"" whole, or
// for 0xe8 characters and more in 0xe7-character pieces "bcs0"/"bcs1"/"bcs2" ("%s %i \"%s\"").
static void SV_SetConfigstring(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002BFD80 mov eax, [esp+0x04]
    c.esp = c.esp - 0x100u;  // 002BFD84 sub esp, 0x100
    if (int32_t(c.eax) >= 0) {  // 002BFD8C jl 0x002BFD95
        if (int32_t(c.eax) < int32_t(0x400u)) goto loc_002BFDA5;  // 002BFD93 jl 0x002BFDA5
    }
    Push(c, c.eax);  // 002BFD95 push eax
    Push(c, 0x832DB0u);  // 002BFD96 push 0x832DB0
    Push(c, 0x1u);  // 002BFD9B push 0x01
    CallAt(c, 0x002938F0, 0x002BFDA2);  // 002BFD9D call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002BFDA2 add esp, 0x0C
loc_002BFDA5:
    Push(c, c.ebx);  // 002BFDA5 push ebx
    Push(c, c.ebp);  // 002BFDA6 push ebp
    Push(c, c.esi);  // 002BFDA7 push esi
    Push(c, c.edi);  // 002BFDA8 push edi
    c.edi = R32(c.esp + 0x118u);  // 002BFDA9 mov edi, [esp+0x118]
    if (c.edi == 0) {  // 002BFDB2 jnz 0x002BFDC6
        W32(c.esp + 0x118u, 0x82DFEBu);  // 002BFDB4 mov dword ptr [esp+0x118], 0x82DFEB
        c.edi = R32(c.esp + 0x118u);  // 002BFDBF mov edi, [esp+0x118]
    }
    c.ebp = c.eax * 4 + 0x964CE0u;  // 002BFDC6 lea ebp, [eax*4+0x964CE0]
    c.eax = R32(c.ebp);  // 002BFDCD mov eax, [ebp]
    if (c.eax != 0) {  // 002BFDD2 jz 0x002BFDD9
        c.esi = c.eax + 0x6u;  // 002BFDD4 lea esi, [eax+0x06]
        goto loc_002BFDDB;  // 002BFDD7 jmp 0x002BFDDB
    }
    c.esi = 0u;  // 002BFDD9 xor esi, esi
loc_002BFDDB:
    c.eax = c.edi;  // 002BFDDB mov eax, edi
    c.ecx = c.ecx;  // 002BFDDD lea ecx, [ecx]
loc_002BFDE0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002BFDE0 mov cl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 002BFDE2 mov bl, byte ptr [esi]
    SetLow8(c.edx, (c.ecx & 0xFF));  // 002BFDE4 mov dl, cl
    ub = (c.ebx & 0xFF);
    if ((c.ecx & 0xFF) != ub) goto loc_002BFE08;  // 002BFDE8 jnz 0x002BFE08
    if ((c.edx & 0xFF) != 0) {  // 002BFDEC jz 0x002BFE04
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002BFDEE mov cl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 002BFDF1 mov bl, byte ptr [esi+0x01]
        SetLow8(c.edx, (c.ecx & 0xFF));  // 002BFDF4 mov dl, cl
        ub = (c.ebx & 0xFF);
        if ((c.ecx & 0xFF) != ub) goto loc_002BFE08;  // 002BFDF8 jnz 0x002BFE08
        c.eax = c.eax + 0x2u;  // 002BFDFA add eax, 0x02
        c.esi = c.esi + 0x2u;  // 002BFDFD add esi, 0x02
        if ((c.edx & 0xFF) != 0) goto loc_002BFDE0;  // 002BFE02 jnz 0x002BFDE0
    }
    c.eax = 0u;  // 002BFE04 xor eax, eax
    goto loc_002BFE0D;  // 002BFE06 jmp 0x002BFE0D
loc_002BFE08:
    c.eax = (c.ecx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF
loc_002BFE0D:
    if (c.eax == 0) goto loc_002BFEEF;  // 002BFE0F jz 0x002BFEEF
    Push(c, c.edi);  // 002BFE15 push edi
    c.ecx = c.ebp;  // 002BFE16 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x002BFE1D);  // 002BFE18 call 0x0011DD20
    if (R32(0x964CD4u) != 0x2u) goto loc_002BFEEF;  // 002BFE24 jnz 0x002BFEEF
    c.ebx = R32(0x927E8Cu);  // 002BFE2A mov ebx, [0x00927E8C]
    if (R32(c.ebx) != 0x1u) goto loc_002BFEEF;  // 002BFE33 jnz 0x002BFEEF
    c.eax = c.edi;  // 002BFE39 mov eax, edi
    c.edx = c.eax + 0x1u;  // 002BFE3B lea edx, [eax+0x01]
    c.edi = c.edi;  // 002BFE3E mov edi, edi
loc_002BFE40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002BFE40 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002BFE42 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002BFE40;  // 002BFE45 jnz 0x002BFE40
    c.eax = c.eax - c.edx;  // 002BFE47 sub eax, edx
    if (int32_t(c.eax) < int32_t(0xE8u)) goto loc_002BFED7;  // 002BFE4E jl 0x002BFED7
    c.edi = 0u;  // 002BFE54 xor edi, edi
    ua = c.eax;
    c.ebp = c.eax;  // 002BFE58 mov ebp, eax
    if (int32_t(ua) <= 0) goto loc_002BFEEF;  // 002BFE5A jle 0x002BFEEF
loc_002BFE60:
    if (c.edi == 0) {  // 002BFE62 jnz 0x002BFE6B
        c.esi = 0x832DA8u;  // 002BFE64 mov esi, 0x832DA8
        goto loc_002BFE7D;  // 002BFE69 jmp 0x002BFE7D
    }
    ua = c.ebp; ub = 0xE8u;
    c.esi = 0x832DA0u;  // 002BFE71 mov esi, 0x832DA0
    if (int32_t(ua) < int32_t(ub)) goto loc_002BFE7D;  // 002BFE76 jl 0x002BFE7D
    c.esi = 0x832D98u;  // 002BFE78 mov esi, 0x832D98
loc_002BFE7D:
    c.edx = R32(c.esp + 0x118u);  // 002BFE7D mov edx, [esp+0x118]
    Push(c, 0xE7u);  // 002BFE84 push 0xE7
    c.eax = c.edi + c.edx * 1;  // 002BFE89 lea eax, [edi+edx*1]
    Push(c, c.eax);  // 002BFE8C push eax
    c.ecx = c.esp + 0x18u;  // 002BFE8D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002BFE91 push ecx
    CallAt(c, 0x001EED80, 0x002BFE97);  // 002BFE92 call 0x001EED80
    c.eax = R32(c.esp + 0x120u);  // 002BFE97 mov eax, [esp+0x120]
    c.edx = c.esp + 0x1Cu;  // 002BFE9E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002BFEA2 push edx
    Push(c, c.eax);  // 002BFEA3 push eax
    Push(c, c.esi);  // 002BFEA4 push esi
    Push(c, 0x832D8Cu);  // 002BFEA5 push 0x832D8C
    c.esi = c.ebx;  // 002BFEAA mov esi, ebx
    W8(c.esp + 0x113u, uint8_t(0x0u));  // 002BFEAC mov byte ptr [esp+0x113], 0x00
    CallAt(c, 0x002BFD10, 0x002BFEB9);  // 002BFEB4 call 0x002BFD10
    c.ebp = c.ebp - 0xE7u;  // 002BFEB9 sub ebp, 0xE7
    c.esp = c.esp + 0x1Cu;  // 002BFEBF add esp, 0x1C
    c.edi = c.edi + 0xE7u;  // 002BFEC2 add edi, 0xE7
    if (int32_t(c.ebp) > 0) goto loc_002BFE60;  // 002BFECA jnle 0x002BFE60
    c.edi = Pop(c);  // 002BFECC pop edi
    c.esi = Pop(c);  // 002BFECD pop esi
    c.ebp = Pop(c);  // 002BFECE pop ebp
    c.ebx = Pop(c);  // 002BFECF pop ebx
    c.esp = c.esp + 0x100u;  // 002BFED0 add esp, 0x100
    return Ret(c);  // 002BFED6 ret
loc_002BFED7:
    c.ecx = R32(c.esp + 0x114u);  // 002BFED7 mov ecx, [esp+0x114]
    Push(c, c.edi);  // 002BFEDE push edi
    Push(c, c.ecx);  // 002BFEDF push ecx
    Push(c, 0x832D80u);  // 002BFEE0 push 0x832D80
    c.esi = c.ebx;  // 002BFEE5 mov esi, ebx
    CallAt(c, 0x002BFD10, 0x002BFEEC);  // 002BFEE7 call 0x002BFD10
    c.esp = c.esp + 0xCu;  // 002BFEEC add esp, 0x0C
loc_002BFEEF:
    c.edi = Pop(c);  // 002BFEEF pop edi
    c.esi = Pop(c);  // 002BFEF0 pop esi
    c.ebp = Pop(c);  // 002BFEF1 pop ebp
    c.ebx = Pop(c);  // 002BFEF2 pop ebx
    c.esp = c.esp + 0x100u;  // 002BFEF3 add esp, 0x100
    return Ret(c);  // 002BFEF9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFD80) { decomp::exact::SV_SetConfigstring(ctx); }

// ---- from sv_skel.cpp ----
// The server's skeleton for an entity's model: made when the model (entity +0x22c) has none, then the entity's
// skeleton callback (+0x34c, an index into the table at 0x8da8b0) run with a cleared or unset bone mask.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kHunkAlloc = 0x00042C20;      // (size, file, name, line)
constexpr uint32_t kDObjSetSkeleton = 0x00240C00;  // (model, block)
constexpr uint32_t kDObjResetSkeleton = 0x002DF880;  // (model)
constexpr uint32_t kSkeletonCallbacks = 0x008DA8B0;  // (entity, mask)

}  // namespace
}  // namespace

// SV_DObjCreateSkeleton: the entity in edi; a cleared mask
namespace decomp::exact {
// the model's skeleton (+0x20) made when it has none ((bone count +0x2f) * 64 + 0x30 bytes of hunk, tagged with the
// source line `line`), the model's skeleton reset, then the entity's callback, if it has one, given a 4-word mask of
// `fill`. eax: the skeleton when there was one, else the callback's result or 0
static void MakeSkeleton(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002D7210 sub esp, 0x10
    Push(c, c.ebx);  // 002D7213 push ebx
    Push(c, c.esi);  // 002D7214 push esi
    c.esi = R32(c.edi + 0x22Cu);  // 002D7215 mov esi, [edi+0x22C]
    c.eax = R32(c.esi + 0x20u);  // 002D721B mov eax, [esi+0x20]
    c.ebx = 0u;  // 002D721E xor ebx, ebx
    if (c.eax != c.ebx) goto loc_002D728A;  // 002D7222 jnz 0x002D728A
    c.eax = uint32_t(R8(c.esi + 0x2Fu));  // 002D7224 movzx eax, byte ptr [esi+0x2F]
    Push(c, 0x2ADu);  // 002D7228 push 0x2AD
    c.eax = c.eax << 6u;  // 002D722D shl eax, 0x06
    Push(c, 0x832E14u);  // 002D7230 push 0x832E14
    c.eax = c.eax + 0x30u;  // 002D7235 add eax, 0x30
    Push(c, 0x83534Cu);  // 002D7238 push 0x83534C
    Push(c, c.eax);  // 002D723D push eax
    CallAt(c, 0x00042C20, 0x002D7243);  // 002D723E call 0x00042C20
    Push(c, c.eax);  // 002D7243 push eax
    Push(c, c.esi);  // 002D7244 push esi
    CallAt(c, 0x00240C00, 0x002D724A);  // 002D7245 call 0x00240C00
    c.eax = R32(c.edi + 0x22Cu);  // 002D724A mov eax, [edi+0x22C]
    c.esp = c.esp + 0x18u;  // 002D7250 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x8u, c.ebx);  // 002D7255 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 002D7259 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 002D725D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 002D7261 mov [esp+0x14], ebx
    if (ua != ub) {  // 002D7265 jz 0x002D7270
        Push(c, c.eax);  // 002D7267 push eax
        CallAt(c, 0x002DF880, 0x002D726D);  // 002D7268 call 0x002DF880
        c.esp = c.esp + 0x4u;  // 002D726D add esp, 0x04
    }
    c.eax = R32(c.edi + 0x34Cu);  // 002D7270 mov eax, [edi+0x34C]
    if (c.eax == c.ebx) goto loc_002D728A;  // 002D7278 jz 0x002D728A
    c.ecx = c.esp + 0x8u;  // 002D727A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002D727E push ecx
    Push(c, c.edi);  // 002D727F push edi
    CallAt(c, R32(c.eax * 4 + 0x8DA8B0u), 0x002D7287);  // 002D7280 call [eax*4+0x8DA8B0]
    c.esp = c.esp + 0x8u;  // 002D7287 add esp, 0x08
loc_002D728A:
    c.esi = Pop(c);  // 002D728A pop esi
    c.ebx = Pop(c);  // 002D728B pop ebx
    c.esp = c.esp + 0x10u;  // 002D728C add esp, 0x10
    return Ret(c);  // 002D728F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7210) { decomp::exact::MakeSkeleton(ctx); }

// SV_DObjEnsureSkeleton: the entity in edi; a mask of every bone
namespace decomp::exact {
static void MakeSkeleton_002D7290(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002D7290 sub esp, 0x10
    Push(c, c.esi);  // 002D7293 push esi
    c.esi = R32(c.edi + 0x22Cu);  // 002D7294 mov esi, [edi+0x22C]
    c.eax = R32(c.esi + 0x20u);  // 002D729A mov eax, [esi+0x20]
    if (c.eax != 0) goto loc_002D730A;  // 002D729F jnz 0x002D730A
    c.eax = uint32_t(R8(c.esi + 0x2Fu));  // 002D72A1 movzx eax, byte ptr [esi+0x2F]
    Push(c, 0x2C7u);  // 002D72A5 push 0x2C7
    c.eax = c.eax << 6u;  // 002D72AA shl eax, 0x06
    Push(c, 0x832E14u);  // 002D72AD push 0x832E14
    c.eax = c.eax + 0x30u;  // 002D72B2 add eax, 0x30
    Push(c, 0x83534Cu);  // 002D72B5 push 0x83534C
    Push(c, c.eax);  // 002D72BA push eax
    CallAt(c, 0x00042C20, 0x002D72C0);  // 002D72BB call 0x00042C20
    Push(c, c.eax);  // 002D72C0 push eax
    Push(c, c.esi);  // 002D72C1 push esi
    CallAt(c, 0x00240C00, 0x002D72C7);  // 002D72C2 call 0x00240C00
    c.eax = c.eax | 0xFFFFFFFFu;  // 002D72C7 or eax, 0xFFFFFFFF
    W32(c.esp + 0x1Cu, c.eax);  // 002D72CA mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 002D72CE mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 002D72D2 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 002D72D6 mov [esp+0x28], eax
    c.eax = R32(c.edi + 0x22Cu);  // 002D72DA mov eax, [edi+0x22C]
    c.esp = c.esp + 0x18u;  // 002D72E0 add esp, 0x18
    if (c.eax != 0) {  // 002D72E5 jz 0x002D72F0
        Push(c, c.eax);  // 002D72E7 push eax
        CallAt(c, 0x002DF880, 0x002D72ED);  // 002D72E8 call 0x002DF880
        c.esp = c.esp + 0x4u;  // 002D72ED add esp, 0x04
    }
    c.eax = R32(c.edi + 0x34Cu);  // 002D72F0 mov eax, [edi+0x34C]
    if (c.eax == 0) goto loc_002D730A;  // 002D72F8 jz 0x002D730A
    c.ecx = c.esp + 0x4u;  // 002D72FA lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002D72FE push ecx
    Push(c, c.edi);  // 002D72FF push edi
    CallAt(c, R32(c.eax * 4 + 0x8DA8B0u), 0x002D7307);  // 002D7300 call [eax*4+0x8DA8B0]
    c.esp = c.esp + 0x8u;  // 002D7307 add esp, 0x08
loc_002D730A:
    c.esi = Pop(c);  // 002D730A pop esi
    c.esp = c.esp + 0x10u;  // 002D730B add esp, 0x10
    return Ret(c);  // 002D730E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7290) { decomp::exact::MakeSkeleton_002D7290(ctx); }

// ---- from sv_trace.cpp ----
// The server's traces: against the level's static models (the static model sector tree, its nodes split by an axis
// plane, each node's models tested by their bounds and then traced, and the wrapper that runs it from a start to an
// end and copies a closer hit back with its end position), and a box sight trace and a move through the entity sector
// tree, and a trace against a model object's models; and SV_Trace itself (the world, the static models, the entities).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's esp for the calls of a function with a frame of its own: its locals then sit where the game's do (the
// callees may read parts of the frame the game never wrote, which are then the same bytes)
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// an aligned frame's base as the game makes it (push ebp; and esp, -16) from the entry esp (the return address)
uint32_t AlignedFrame(uint32_t entry) { return (entry - 4) & ~15u; }

void SetXmmLow(int r, float v) {
    t_ctx->xmm[r].f[0] = v;
    t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0;
}

// comiss: "below" is less or unordered
bool Below(float a, float b) { return a < b || std::isnan(a) || std::isnan(b); }

constexpr uint32_t kModelBoundsCull = 0x002C0F60;  // a box (eax mins, edi maxs) against a trace (esi start), xmm4 frac
constexpr uint32_t kTraceStaticModel = 0x002CC880;
}  // namespace

// SV_TraceStaticModels_r: a trace (tw: fraction +0x20, contents mask +0x40, start +0x50, end +0x60) through the static
// model sector tree from node (axis +0, contents +4, the split +0xc, models +0x14, children +0x1c/+0x20) for the
// segment p1..p2 with fractions f1, f2. Nothing once f1 reaches the trace's fraction or the node's contents miss the
// mask. A segment on one side goes down that side; one that crosses is split there (the middle point packed, its
// fraction in single precision) and goes down the near side, then the far side. Then the node's models (linked by
// +0xdc, their contents in the record at +0x68): one whose bounds (+0xa0, +0xac) the trace can reach is traced
// (SV_TraceStaticModel). Its calls and the frames below them go where the game's do
void SV_TraceStaticModels_r(uint32_t tw, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x50;
    SetXmmLow(2, f1);
    if (!Below(f1, at<float>(tw, 0x20))) return;
    ctx.eax = at<uint32_t>(node, 4);
    if (!(at<uint32_t>(tw, 0x40) & ctx.eax)) return;
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    ctx.eax = axis, ctx.ecx = p1;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(1, d1);
    SetXmmLow(0, d2);
    for (int i = 0; i < 4; i++) ctx.xmm[3].u[i] = 0;
    // a call of this function as the game makes it: its arguments and return address written where the game pushes
    // them, the registers it is given set
    auto recurse = [&](uint32_t at_esp, uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {tw, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(at_esp + i * 4, args[i]);
        kernel::W32(at_esp - 4, ret);
        SV_TraceStaticModels_r(tw, child, a, b, q1, q2, at_esp - 4);
    };
    if (!Below(d1, 0.0f) && !Below(d2, 0.0f)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.eax, f1, f2, p1, p2, 0x002D519D);
    } else if (!Below(0.0f, d1) && !Below(0.0f, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.eax, f1, f2, p1, p2, 0x002D51C3);
    } else {
        const float diff = d1 - d2;
        const float frac = d1 / diff;
        float mid_f = f2 - f1;
        mid_f = mid_f * frac;
        mid_f = mid_f + f1;
        at<float>(S, 0x1C) = mid_f;
        const uint32_t mid = S + 0x20;
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(mid, i * 4) = at<uint32_t>(p1, i * 4);
        for (int i = 0; i < 4; i++) {
            const float delta = at<float>(p2, uint32_t(i) * 4) - at<float>(p1, uint32_t(i) * 4);
            const float step = frac * delta;
            const float m = at<float>(mid, uint32_t(i) * 4) + step;
            ctx.xmm[0].f[i] = step, ctx.xmm[2].f[i] = m, ctx.xmm[4].f[i] = at<float>(p1, uint32_t(i) * 4);
        }
        for (int i = 0; i < 4; i++) at<float>(mid, uint32_t(i) * 4) = ctx.xmm[2].f[i];
        const uint32_t side = (0.0f > d1) ? 1u : 0u;
        at<uint32_t>(S, 0x18) = side;
        ctx.eax = side, ctx.ecx = at<uint32_t>(node, 0x1C + side * 4), ctx.edx = Bits(f1);
        recurse(S - 0x18, ctx.ecx, f1, mid_f, p1, mid, 0x002D5261);
        ctx.edx = 8 - side;
        ctx.eax = at<uint32_t>(node, (8 - side) * 4), ctx.ecx = Bits(mid_f);
        recurse(S - 0x30, ctx.eax, mid_f, f2, mid, p2, 0x002D5285);
    }
    GameEsp game(S);
    for (uint32_t model = at<uint32_t>(node, 0x14); model; model = at<uint32_t>(model, 0xDC)) {
        at<uint32_t>(S, 0x18) = model;
        ctx.ecx = at<uint32_t>(model, 0x68);
        ctx.eax = at<uint32_t>(tw, 0x40);
        if (!(at<uint32_t>(ctx.ecx, 0x40) & ctx.eax)) continue;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x30, i) = at<uint32_t>(model, 0xAC + i);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x40, i) = at<uint32_t>(model, 0xA0 + i);
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(model, 0xA0 + uint32_t(i) * 4);
        SetXmmLow(4, at<float>(tw, 0x20));
        const uint32_t culled = CallScratch(kModelBoundsCull, {{&X86Context::eax, S + 0x40}, {&X86Context::ebx, tw}, {&X86Context::esi, tw + 0x60},
                                                               {&X86Context::edi, S + 0x30}}, {tw + 0x50});
        if (!culled) {
            ctx.eax = at<uint32_t>(tw, 0x40);
            CallScratch(kTraceStaticModel, {{&X86Context::eax, tw + 0x50}, {&X86Context::ecx, model}, {&X86Context::ebx, tw},
                                            {&X86Context::esi, tw + 0x60}, {&X86Context::edi, S + 0x30}},
                        {tw, tw + 0x60, ctx.eax});
        }
    }
    at<uint32_t>(S, 0x18) = 0;
}


constexpr uint32_t kBoxSightClipToEntity = 0x002E78B0;  // SV_BoxSightClipToEntity(eax clip, ecx entity record)


constexpr uint32_t kClipMoveToEntity = 0x002E80B0;  // SV_ClipMoveToEntity(eax clip, ecx entity record)

// SV_ClipMoveToEntities_r: a move (clip: its half sizes +0x20, the trace's fraction +0x70, the contents mask +0x98)
// through the sector tree from node, split as SV_SectorBoxSightTrace_r splits a box sight trace, but each side's
// result not looked at, and nothing once f1 reaches the trace's fraction; then each of the node's entities clipped
// (SV_ClipMoveToEntity). Its calls and the frames below them go where the game's do
void SV_ClipMoveToEntities_r(uint32_t clip, uint32_t node, float f1, float f2, uint32_t p1, uint32_t p2,
                             uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = AlignedFrame(entry) - 0x40;
    SetXmmLow(5, f1);
    if (!Below(f1, at<float>(clip, 0x70))) return;
    ctx.eax = at<uint32_t>(clip, 0x98);
    if (!(at<uint32_t>(node, 8) & ctx.eax)) return;
    auto recurse = [&](uint32_t child, float a, float b, uint32_t q1, uint32_t q2, uint32_t ret) {
        const uint32_t args[6] = {clip, child, Bits(a), Bits(b), q1, q2};
        for (uint32_t i = 0; i < 6; i++) kernel::W32(S - 0x18 + i * 4, args[i]);
        kernel::W32(S - 0x1C, ret);
        SV_ClipMoveToEntities_r(clip, child, a, b, q1, q2, S - 0x1C);
        SetXmmLow(5, f1);
    };
    const uint32_t axis = at<uint32_t>(node, 0) * 4;
    const float d1 = at<float>(p1 + axis, 0) - at<float>(node, 0xC);
    const float ext = at<float>(clip + axis, 0x20);
    const float d2 = at<float>(p2 + axis, 0) - at<float>(node, 0xC);
    SetXmmLow(0, d1);
    SetXmmLow(1, ext);
    SetXmmLow(2, d2);
    if (!Below(d1, ext) && !Below(d2, ext)) {
        ctx.eax = at<uint32_t>(node, 0x1C), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(ctx.eax, f1, f2, p1, p2, 0x002E8AAF);
    } else if (const float neg = 0.0f - ext; !Below(neg, d1) && !Below(neg, d2)) {
        ctx.eax = at<uint32_t>(node, 0x20), ctx.ecx = Bits(f2), ctx.edx = Bits(f1);
        recurse(ctx.eax, f1, f2, p1, p2, 0x002E8AAF);
    } else {
        float frac1, frac2;
        uint32_t side;
        bool clamp = true;
        if (d2 > d1) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float t = ext + d1;
            frac2 = t * idist;
            const float u = d1 - ext;
            frac1 = u * idist;
            side = 1;
        } else if (d1 > d2) {
            const float diff = d1 - d2;
            const float idist = g(0x0083EB20) / diff;
            const float u = d1 - ext;
            const float t = ext + d1;
            frac2 = u * idist;
            frac1 = t * idist;
            side = 0;
        } else {
            frac1 = g(0x0083EB20);
            frac2 = 0.0f;
            side = 0;
            clamp = false;
        }
        at<uint32_t>(S, 0x18) = side;
        at<float>(S, 0x14) = frac2;
        if (clamp && frac1 > g(0x0083EB20)) frac1 = g(0x0083EB20);
        const uint32_t mid = S + 0x30;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac1 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        const float span = f2 - f1;
        at<float>(S, 0x1C) = span;
        float mid_f = span * frac1;
        mid_f = mid_f + f1;
        ctx.eax = side, ctx.ecx = at<uint32_t>(node, 0x1C + side * 4), ctx.edx = Bits(f1);
        recurse(ctx.ecx, f1, mid_f, p1, mid, 0x002E8A22);
        frac2 = at<float>(S, 0x14);
        if (0.0f > frac2) {
            frac2 = 0.0f;
            at<float>(S, 0x14) = frac2;
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(S + 0x20, i) = at<uint32_t>(p1, i);
        for (uint32_t i = 0; i < 16; i += 4) {
            const float delta = at<float>(p2, i) - at<float>(p1, i);
            const float step = frac2 * delta;
            at<float>(mid, i) = at<float>(S + 0x20, i) + step;
        }
        float mid_f2 = at<float>(S, 0x1C) * frac2;
        mid_f2 = mid_f2 + f1;
        ctx.eax = side, ctx.ecx = 8 - side, ctx.edx = at<uint32_t>(node, (8 - side) * 4);
        recurse(ctx.edx, mid_f2, f2, mid, p2, 0x002E8AAF);
    }
    GameEsp game(S);
    for (uint32_t e = at<uint32_t>(node, 0x10); e; e = at<uint32_t>(e, 0xE0)) {
        CallScratch(kClipMoveToEntity, {{&X86Context::eax, clip}, {&X86Context::ecx, e}, {&X86Context::ebx, clip},
                                        {&X86Context::esi, p1}, {&X86Context::edi, e}}, {});
    }
}


}  // namespace

// the start in eax; the results, the end and the contents mask on the stack
namespace decomp::exact {
// SV_TraceStaticModels: a trace (results: fraction +0x20) from start to end against the static models: a trace record
// on the frame (cleared, the results' fraction, the contents mask +0x40, the start +0x50 and end +0x60 copied, their
// fourth words never written) run through the tree from its root (0x935664) over 0..its fraction; when it hit
// closer, its end position (start + (end - start) * fraction, single precision) set and its first 0x40 bytes copied
// into the results
static void SV_TraceStaticModels(X86Context& c) {
    Push(c, c.ebp);  // 002DB3E0 push ebp
    c.ebp = c.esp;  // 002DB3E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DB3E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 002DB3E6 sub esp, 0x74
    Push(c, c.ebx);  // 002DB3E9 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002DB3EA mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 002DB3ED push esi
    Push(c, c.edi);  // 002DB3EE push edi
    c.esi = c.eax;  // 002DB3EF mov esi, eax
    c.edx = 0u;  // 002DB3F1 xor edx, edx
    c.eax = 0u;  // 002DB3F3 xor eax, eax
    W32(c.esp + 0x40u, c.edx);  // 002DB3F5 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.edx);  // 002DB3F9 mov [esp+0x44], edx
    c.ecx = 0x10u;  // 002DB3FD mov ecx, 0x10
    c.edi = c.esp + 0x10u;  // 002DB402 lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 002DB406 rep stosd
    c.edi = R32(c.ebp + 0x8u);  // 002DB408 mov edi, [ebp+0x08]
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002DB40B movss xmm0, dword ptr [edi+0x20]
    c.eax = R32(c.ebp + 0x10u);  // 002DB410 mov eax, [ebp+0x10]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DB413 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esi));  // 002DB419 movss xmm0, dword ptr [esi]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002DB41D movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002DB423 movss xmm0, dword ptr [esi+0x04]
    c.ecx = c.esp + 0x70u;  // 002DB428 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 002DB42C push ecx
    c.ecx = R32(c.esp + 0x34u);  // 002DB42D mov ecx, [esp+0x34]
    W32(c.esp + 0x54u, c.eax);  // 002DB431 mov [esp+0x54], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 002DB435 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002DB43B movss xmm0, dword ptr [esi+0x08]
    c.eax = c.esp + 0x64u;  // 002DB440 lea eax, [esp+0x64]
    Push(c, c.eax);  // 002DB444 push eax
    Push(c, c.ecx);  // 002DB445 push ecx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002DB446 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 002DB44C movss xmm0, dword ptr [ebx]
    Push(c, c.edx);  // 002DB450 push edx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002DB451 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 002DB45A movss xmm0, dword ptr [ebx+0x04]
    c.edx = c.esp + 0x20u;  // 002DB45F lea edx, [esp+0x20]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002DB463 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002DB46C movss xmm0, dword ptr [ebx+0x08]
    Push(c, 0x935664u);  // 002DB471 push 0x935664
    Push(c, c.edx);  // 002DB476 push edx
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 002DB477 movss [esp+0x90], xmm0
    CallAt(c, 0x002D5130, 0x002DB485);  // 002DB480 call 0x002D5130
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002DB485 movss xmm0, dword ptr [edi+0x20]
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 002DB48A movss xmm3, dword ptr [esp+0x48]
    c.esp = c.esp + 0x18u;  // 002DB490 add esp, 0x18
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002DB496 jbe 0x002DB4EB
        LoadSS(c, 0, R32(c.ebx));  // 002DB498 movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 002DB49C subss xmm0, [esi]
        LoadSS(c, 1, R32(c.ebx + 0x4u));  // 002DB4A0 movss xmm1, dword ptr [ebx+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 002DB4A5 subss xmm1, [esi+0x04]
        LoadSS(c, 2, R32(c.ebx + 0x8u));  // 002DB4AA movss xmm2, dword ptr [ebx+0x08]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 002DB4AF subss xmm2, [esi+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002DB4B4 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 002DB4B8 addss xmm0, [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002DB4BC mulss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x4u);  // 002DB4C0 addss xmm1, [esi+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002DB4C5 mulss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esi + 0x8u);  // 002DB4C9 addss xmm2, [esi+0x08]
        c.ecx = 0x10u;  // 002DB4CE mov ecx, 0x10
        c.esi = c.esp + 0x10u;  // 002DB4D3 lea esi, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002DB4D7 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002DB4DD movss [esp+0x14], xmm1
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 002DB4E3 movss [esp+0x18], xmm2
        x86_rep_movs(c, kernel::g_base, 4);  // 002DB4E9 rep movsd
    }
    c.edi = Pop(c);  // 002DB4EB pop edi
    c.esi = Pop(c);  // 002DB4EC pop esi
    c.ebx = Pop(c);  // 002DB4ED pop ebx
    c.esp = c.ebp;  // 002DB4EE mov esp, ebp
    c.ebp = Pop(c);  // 002DB4F0 pop ebp
    return Ret(c);  // 002DB4F1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DB3E0) { decomp::exact::SV_TraceStaticModels(ctx); }

// the model object, three values for the traces and the results on the stack; the answer in eax
namespace decomp::exact {
// SV_TraceDObjModels: a trace against a model object's models (count the byte +0x2e, their records from +0x38): each
// model's first level of detail (the first non-zero of +0x24..) traced (0x23d070) into a trace record on the frame
// (its fraction from the results, the rest cleared as the game clears it, other words never written) with the bone
// matrices (+0x20, from the byte +0x60's set of 64-byte matrices, 0x30 on; each model's bone count +0x10 of its
// record moves them on); a hit bone (the answer, not below 0) gives its part's index (+0x14, 12-byte entries, the
// first when out of range) to the results +0x14. The results then get the record's fraction, hit word and normal;
// their +0x18 and two bytes +0x1c/+0x1d are cleared first. The answer the hit word (eax)
static void SV_TraceDObjModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023DA30 push ebp
    c.ebp = c.esp;  // 0023DA31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023DA33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0023DA36 sub esp, 0x54
    c.ecx = R32(c.ebp + 0x8u);  // 0023DA39 mov ecx, [ebp+0x08]
    c.eax = R32(c.ecx + 0x20u);  // 0023DA3C mov eax, [ecx+0x20]
    Push(c, c.ebx);  // 0023DA3F push ebx
    c.ebx = R32(c.ebp + 0x18u);  // 0023DA40 mov ebx, [ebp+0x18]
    Push(c, c.esi);  // 0023DA43 push esi
    c.esi = 0u;  // 0023DA44 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0023DA48 push edi
    W32(c.esp + 0x50u, c.esi);  // 0023DA49 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 0023DA4D mov [esp+0x54], esi
    if (ua == ub) {  // 0023DA51 jnz 0x0023DA57
        c.edi = 0u;  // 0023DA53 xor edi, edi
        goto loc_0023DA62;  // 0023DA55 jmp 0x0023DA62
    }
    c.edx = uint32_t(R8(c.ecx + 0x60u));  // 0023DA57 movzx edx, byte ptr [ecx+0x60]
    c.edx = c.edx << 6u;  // 0023DA5B shl edx, 0x06
    c.edi = c.edx + c.eax * 1 + 0x30u;  // 0023DA5E lea edi, [edx+eax*1+0x30]
loc_0023DA62:
    LoadSS(c, 0, R32(c.ebx));  // 0023DA62 movss xmm0, dword ptr [ebx]
    W32(c.ebx + 0x14u, c.esi);  // 0023DA66 mov [ebx+0x14], esi
    W32(c.ebx + 0x18u, c.esi);  // 0023DA69 mov [ebx+0x18], esi
    W8(c.ebx + 0x1Cu, uint8_t(0x0u));  // 0023DA6C mov byte ptr [ebx+0x1C], 0x00
    W8(c.ebx + 0x1Du, uint8_t(0x0u));  // 0023DA70 mov byte ptr [ebx+0x1D], 0x00
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Eu)));  // 0023DA74 mov al, byte ptr [ecx+0x2E]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0023DA79 movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 0023DA7F xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.esi);  // 0023DA82 mov [esp+0x44], esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0023DA86 movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0023DA8C movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0023DA92 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.esi);  // 0023DA98 mov [esp+0x1C], esi
    if (int8_t(ua) == 0) goto loc_0023DB23;  // 0023DA9C jbe 0x0023DB23
    c.ecx = c.ecx + 0x38u;  // 0023DAA2 add ecx, 0x38
    W32(c.esp + 0x18u, c.ecx);  // 0023DAA5 mov [esp+0x18], ecx
    goto loc_0023DAB0;  // 0023DAA9 jmp 0x0023DAB0
loc_0023DAAB:
    c.esi = 0u;  // 0023DAAB xor esi, esi
    c.ecx = c.ecx;  // 0023DAAD lea ecx, [ecx]
loc_0023DAB0:
    c.eax = R32(c.esp + 0x18u);  // 0023DAB0 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 0023DAB4 mov eax, [eax]
    c.edx = c.eax + 0x24u;  // 0023DAB6 lea edx, [eax+0x24]
    c.ecx = 0u;  // 0023DAB9 xor ecx, ecx
    if (R32(c.edx) != c.esi) goto loc_0023DAC8;  // 0023DABD jnz 0x0023DAC8
loc_0023DAC0:
    c.edx = c.edx + 0x4u;  // 0023DAC0 add edx, 0x04
    c.ecx = c.ecx + 1u;  // 0023DAC3 inc ecx
    if (R32(c.edx) == c.esi) goto loc_0023DAC0;  // 0023DAC6 jz 0x0023DAC0
loc_0023DAC8:
    c.ecx = R32(c.eax + c.ecx * 4 + 0x24u);  // 0023DAC8 mov ecx, [eax+ecx*4+0x24]
    c.esi = R32(c.ecx + 0x8u);  // 0023DACC mov esi, [ecx+0x08]
    c.edx = R32(c.ebp + 0x14u);  // 0023DACF mov edx, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x10u);  // 0023DAD2 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 0023DAD5 push edx
    c.edx = R32(c.ebp + 0xCu);  // 0023DAD6 mov edx, [ebp+0x0C]
    Push(c, c.ecx);  // 0023DAD9 push ecx
    Push(c, c.edx);  // 0023DADA push edx
    Push(c, c.edi);  // 0023DADB push edi
    c.ecx = c.esp + 0x30u;  // 0023DADC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0023DAE0 push ecx
    Push(c, c.eax);  // 0023DAE1 push eax
    CallAt(c, 0x0023D070, 0x0023DAE7);  // 0023DAE2 call 0x0023D070
    c.esp = c.esp + 0x18u;  // 0023DAE7 add esp, 0x18
    if (int32_t(c.eax) >= 0) {  // 0023DAEC jl 0x0023DB02
        if (c.eax >= R32(c.esi + 0x10u)) {  // 0023DAF1 jb 0x0023DAF5
            c.eax = 0u;  // 0023DAF3 xor eax, eax
        }
        c.edx = c.eax + c.eax * 2;  // 0023DAF5 lea edx, [eax+eax*2]
        c.eax = R32(c.esi + 0x14u);  // 0023DAF8 mov eax, [esi+0x14]
        c.ecx = R32(c.eax + c.edx * 4 + 0x4u);  // 0023DAFB mov ecx, [eax+edx*4+0x04]
        W32(c.ebx + 0x14u, c.ecx);  // 0023DAFF mov [ebx+0x14], ecx
    }
    c.edx = R32(c.esi + 0x10u);  // 0023DB02 mov edx, [esi+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 0023DB05 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0023DB08 mov eax, [esp+0x1C]
    c.edx = c.edx << 6u;  // 0023DB0C shl edx, 0x06
    c.edi = c.edi + c.edx;  // 0023DB0F add edi, edx
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) + 0x4u);  // 0023DB11 add dword ptr [esp+0x18], 0x04
    c.edx = uint32_t(R8(c.ecx + 0x2Eu));  // 0023DB16 movzx edx, byte ptr [ecx+0x2E]
    c.eax = c.eax + 1u;  // 0023DB1A inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x1Cu, c.eax);  // 0023DB1D mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0023DAAB;  // 0023DB21 jl 0x0023DAAB
loc_0023DB23:
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0023DB23 movss xmm0, dword ptr [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0023DB29 mov eax, [esp+0x44]
    W32(c.ebx, c.xmm[0].u[0]);  // 0023DB2D movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0023DB31 movss xmm0, dword ptr [esp+0x30]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0023DB37 movss [ebx+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0023DB3C movss xmm0, dword ptr [esp+0x34]
    c.edi = Pop(c);  // 0023DB42 pop edi
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);  // 0023DB43 movss [ebx+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0023DB48 movss xmm0, dword ptr [esp+0x34]
    c.esi = Pop(c);  // 0023DB4E pop esi
    W32(c.ebx + 0x4u, c.eax);  // 0023DB4F mov [ebx+0x04], eax
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 0023DB52 movss [ebx+0x10], xmm0
    c.ebx = Pop(c);  // 0023DB57 pop ebx
    c.esp = c.ebp;  // 0023DB58 mov esp, ebp
    c.ebp = Pop(c);  // 0023DB5A pop ebp
    return Ret(c);  // 0023DB5B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023DA30) { decomp::exact::SV_TraceDObjModels(ctx); }

namespace decomp {
namespace {

constexpr uint32_t kBoxTrace = 0x002E5030;               // CM_BoxTrace(eax model 0, ecx maxs; trace, start, ...)
constexpr uint32_t kEntHandleToEnt = 0x00013860;         // the entity of the handle at eax
constexpr uint32_t kPointTraceToEntities = 0x002E84D0;   // SV_PointTraceToEntities_r(clip, node, f1, f2, p1, p2)
constexpr uint32_t kClipMoveToEntities = 0x002E88D0;     // SV_ClipMoveToEntities_r(clip, node, f1, f2, p1, p2)
constexpr uint32_t kEntitySectors = 0x00935664;          // the root of the entity sector tree
}  // namespace

}  // namespace

// ---- from sv_world.cpp ----
// The server's world queries (Q3's sv_world.c): an entity's clip against a box trace, a sight trace or a box sight
// trace, a move clipped against one entity, the sector tree walked by a sight trace, an entity's sight trace and
// whether it can be seen from a point, the radius of a box, and the entities a point sees added to a snapshot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kClipHandleForEntity = 0x002CF830;  // SV_ClipHandleForEntity(ecx entity)
constexpr uint32_t kTransformedBoxTrace = 0x002E70C0;  // CM_TransformedBoxTrace(eax origin, ecx maxs; results, ...)
constexpr uint32_t kTransformedSightTrace = 0x002E6DC0;  // CM_TransformedSightTrace(eax origin, ecx end; ...)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kIdentityRow = 0x0082E290;  // the row (0, 0, 0, 1) the game copies for an entity without a model
constexpr uint32_t kAngleEpsilon = 0x008FEF08;  // below it (absolute) a flattened entity's pitch and roll read 0

}  // namespace


}  // namespace


// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SV_LoadGameName_f (002F4550): the load command: sets g_reloading when asked, copies the save name, puts it under save/ with the .svg extension and forward slashes, then loads it (0x2f3de0) when no server runs
void SV_LoadGameName_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x93F800u);  // 002F4550 mov eax, [0x0093F800]
    c.eax = R32(c.eax + 0x20u);  // 002F4555 mov eax, [eax+0x20]
    if (c.eax != 0) {  // 002F455A jz 0x002F4579
        if (c.eax != 0x20u) goto loc_002F4729;  // 002F455F jnz 0x002F4729
        Push(c, 0x1u);  // 002F4565 push 0x01
        Push(c, 0x82E098u);  // 002F4567 push 0x82E098
        Push(c, 0x82C89Cu);  // 002F456C push 0x82C89C
        CallAt(c, 0x0029C030, 0x002F4576);  // 002F4571 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F4576 add esp, 0x0C
    }
    ua = R32(0x934248u); ub = 0x1u;
    c.eax = 0x82DFEBu;  // 002F4580 mov eax, 0x82DFEB
    if (ua > ub) {  // 002F4585 jbe 0x002F458C
        c.eax = R32(0x92DF94u);  // 002F4587 mov eax, [0x0092DF94]
    }
    Push(c, 0x7Fu);  // 002F458C push 0x7F
    Push(c, c.eax);  // 002F458E push eax
    Push(c, 0x93EF68u);  // 002F458F push 0x93EF68
    CallAt(c, 0x001EED80, 0x002F4599);  // 002F4594 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(0x93EF68u)));  // 002F4599 mov al, byte ptr [0x0093EF68]
    c.esp = c.esp + 0xCu;  // 002F459E add esp, 0x0C
    ua = (c.eax & 0xFF);
    W8(0x93EFE7u, uint8_t(0x0u));  // 002F45A3 mov byte ptr [0x0093EFE7], 0x00
    if (ua == 0) goto loc_002F4729;  // 002F45AA jz 0x002F4729
    Push(c, c.ebp);  // 002F45B0 push ebp
    Push(c, c.esi);  // 002F45B1 push esi
    Push(c, c.edi);  // 002F45B2 push edi
    c.esi = 0x5u;  // 002F45B3 mov esi, 0x05
    c.edx = 0x832FD0u;  // 002F45B8 mov edx, 0x832FD0
    c.ecx = 0x93EF68u;  // 002F45BD mov ecx, 0x93EF68
loc_002F45C2:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 002F45C2 movsx eax, byte ptr [ecx]
    c.edi = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 002F45C5 movsx edi, byte ptr [edx]
    c.ecx = c.ecx + 1u;  // 002F45C8 inc ecx
    c.edx = c.edx + 1u;  // 002F45C9 inc edx
    c.ebp = c.esi;  // 002F45CA mov ebp, esi
    c.esi = c.esi - 1u;  // 002F45CC dec esi
    if (c.ebp == 0) goto loc_002F4655;  // 002F45CF jz 0x002F4655
    if (c.eax == c.edi) {  // 002F45D7 jnz 0x002F45DF
        if (c.eax != 0) goto loc_002F45C2;  // 002F45DB jnz 0x002F45C2
        goto loc_002F4655;  // 002F45DD jmp 0x002F4655
    }
    c.ecx = 0u;  // 002F45DF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(c.edi)) ? 1u : 0u);  // 002F45E3 setnl cl
    c.ecx = c.ecx + c.ecx * 1 - 0x1u;  // 002F45E6 lea ecx, [ecx+ecx*1-0x01]
    c.eax = c.ecx;  // 002F45EA mov eax, ecx
    if (c.eax == 0) goto loc_002F4655;  // 002F45EE jz 0x002F4655
    c.esi = 0x5u;  // 002F45F0 mov esi, 0x05
    c.eax = 0u;  // 002F45F5 xor eax, eax
    goto loc_002F4600;  // 002F45F7 jmp 0x002F4600
loc_002F4600:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x93EF68u)))));  // 002F4600 movsx ecx, byte ptr [eax+0x93EF68]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x832FC8u)))));  // 002F4607 movsx edx, byte ptr [eax+0x832FC8]
    c.eax = c.eax + 1u;  // 002F460E inc eax
    c.edi = c.esi;  // 002F460F mov edi, esi
    c.esi = c.esi - 1u;  // 002F4611 dec esi
    if (c.edi == 0) goto loc_002F4655;  // 002F4614 jz 0x002F4655
    if (c.ecx == c.edx) {  // 002F4618 jnz 0x002F4620
        if (c.ecx != 0) goto loc_002F4600;  // 002F461C jnz 0x002F4600
        goto loc_002F4655;  // 002F461E jmp 0x002F4655
    }
    c.eax = 0u;  // 002F4620 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) >= int32_t(c.edx)) ? 1u : 0u);  // 002F4624 setnl al
    c.eax = c.eax + c.eax * 1 - 0x1u;  // 002F4627 lea eax, [eax+eax*1-0x01]
    if (c.eax == 0) goto loc_002F4655;  // 002F462D jz 0x002F4655
    Push(c, 0x93EF68u);  // 002F462F push 0x93EF68
    Push(c, 0x832FC0u);  // 002F4634 push 0x832FC0
    CallAt(c, 0x002A93D0, 0x002F463E);  // 002F4639 call 0x002A93D0
    Push(c, 0x7Fu);  // 002F463E push 0x7F
    Push(c, c.eax);  // 002F4640 push eax
    Push(c, 0x93EF68u);  // 002F4641 push 0x93EF68
    CallAt(c, 0x001EED80, 0x002F464B);  // 002F4646 call 0x001EED80
    c.esp = c.esp + 0x14u;  // 002F464B add esp, 0x14
    W8(0x93EFE7u, uint8_t(0x0u));  // 002F464E mov byte ptr [0x0093EFE7], 0x00
loc_002F4655:
    Push(c, 0x82D700u);  // 002F4655 push 0x82D700
    Push(c, 0x93EF68u);  // 002F465A push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F4664);  // 002F465F call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002F4664 add esp, 0x08
    if (c.eax == 0) goto loc_002F46BA;  // 002F4669 jz 0x002F46BA
    Push(c, 0x82D700u);  // 002F466B push 0x82D700
    Push(c, 0x93EF68u);  // 002F4670 push 0x93EF68
    c.edi = 0x3u;  // 002F4675 mov edi, 0x03
    c.esi = 0x832F64u;  // 002F467A mov esi, 0x832F64
    CallAt(c, 0x001EFB10, 0x002F4684);  // 002F467F call 0x001EFB10
    c.edx = 0x1u;  // 002F4684 mov edx, 0x01
    c.edx = c.edx - c.esi;  // 002F4689 sub edx, esi
    c.esp = c.esp + 0x8u;  // 002F468B add esp, 0x08
    c.edx = c.edx + c.eax;  // 002F468E add edx, eax
loc_002F4690:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + c.esi * 1)))));  // 002F4690 movsx eax, byte ptr [edx+esi*1]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002F4694 movsx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 002F4697 inc esi
    c.ebp = c.edi;  // 002F4698 mov ebp, edi
    c.edi = c.edi - 1u;  // 002F469A dec edi
    if (c.ebp == 0) goto loc_002F46D1;  // 002F469D jz 0x002F46D1
    if (c.eax == c.ecx) {  // 002F46A1 jnz 0x002F46A9
        if (c.eax != 0) goto loc_002F4690;  // 002F46A5 jnz 0x002F4690
        goto loc_002F46D1;  // 002F46A7 jmp 0x002F46D1
    }
    c.edx = 0u;  // 002F46A9 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) >= int32_t(c.ecx)) ? 1u : 0u);  // 002F46AD setnl dl
    c.edx = c.edx + c.edx * 1 - 0x1u;  // 002F46B0 lea edx, [edx+edx*1-0x01]
    c.eax = c.edx;  // 002F46B4 mov eax, edx
    if (c.eax == 0) goto loc_002F46D1;  // 002F46B8 jz 0x002F46D1
loc_002F46BA:
    Push(c, 0x832FD8u);  // 002F46BA push 0x832FD8
    c.eax = 0x80u;  // 002F46BF mov eax, 0x80
    c.edx = 0x93EF68u;  // 002F46C4 mov edx, 0x93EF68
    CallAt(c, 0x002B00A0, 0x002F46CE);  // 002F46C9 call 0x002B00A0
    c.esp = c.esp + 0x4u;  // 002F46CE add esp, 0x04
loc_002F46D1:
    Push(c, 0x832F60u);  // 002F46D1 push 0x832F60
    Push(c, 0x93EF68u);  // 002F46D6 push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F46E0);  // 002F46DB call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002F46E0 add esp, 0x08
    ua = c.eax;
    c.edi = Pop(c);  // 002F46E5 pop edi
    c.esi = Pop(c);  // 002F46E6 pop esi
    c.ebp = Pop(c);  // 002F46E7 pop ebp
    if (ua == 0) goto loc_002F4718;  // 002F46E8 jz 0x002F4718
    c.ebx = c.ebx;  // 002F46EA lea ebx, [ebx]
loc_002F46F0:
    Push(c, 0x832F60u);  // 002F46F0 push 0x832F60
    Push(c, 0x93EF68u);  // 002F46F5 push 0x93EF68
    CallAt(c, 0x001EFB10, 0x002F46FF);  // 002F46FA call 0x001EFB10
    Push(c, 0x832F60u);  // 002F46FF push 0x832F60
    Push(c, 0x93EF68u);  // 002F4704 push 0x93EF68
    W8(c.eax, uint8_t(0x2Fu));  // 002F4709 mov byte ptr [eax], 0x2F
    CallAt(c, 0x001EFB10, 0x002F4711);  // 002F470C call 0x001EFB10
    c.esp = c.esp + 0x10u;  // 002F4711 add esp, 0x10
    if (c.eax != 0) goto loc_002F46F0;  // 002F4716 jnz 0x002F46F0
loc_002F4718:
    c.eax = R32(0x93FCF0u);  // 002F4718 mov eax, [0x0093FCF0]
    c.ecx = R32(c.eax + 0x20u);  // 002F471D mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_002F4729;  // 002F4722 jnz 0x002F4729
    return Jump(c, 0x002F3DE0);  // 002F4724 jmp 0x002F3DE0
loc_002F4729:
    return Ret(c);  // 002F4729 ret
}

// SV_MapAlias_f (002F4760): tail jump to SV_Map_f
void SV_MapAlias_f(X86Context& c) {
    return Jump(c, 0x002F3F40);  // 002F4760 jmp 0x002F3F40
}

// Nop_002F4A00 (002F4A00): an empty function (ret)
void Nop_002F4A00(X86Context& c) {
    return Ret(c);  // 002F4A00 ret
}

// Nop_002F4A10 (002F4A10): an empty function (ret)
void Nop_002F4A10(X86Context& c) {
    return Ret(c);  // 002F4A10 ret
}

// Nop_002F4A30 (002F4A30): an empty function (ret)
void Nop_002F4A30(X86Context& c) {
    return Ret(c);  // 002F4A30 ret
}

// GameApi_SetGlobal95F4B8 (002F4A40): stores eax into 0x95f4b8
void GameApi_SetGlobal95F4B8(X86Context& c) {
    W32(0x95F4B8u, c.eax);  // 002F4A40 mov [0x0095F4B8], eax
    return Ret(c);  // 002F4A45 ret
}

// GameApi_EntHasClient (002F4B40): true when the entity in eax is set and has a client (+0x23c)
void GameApi_EntHasClient(X86Context& c) {
    if (c.eax == 0) goto loc_002F4B51;  // 002F4B42 jz 0x002F4B51
    c.ecx = R32(c.eax + 0x23Cu);  // 002F4B44 mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F4B51;  // 002F4B4C jz 0x002F4B51
    SetLow8(c.eax, 0x1u);  // 002F4B4E mov al, 0x01
    return Ret(c);  // 002F4B50 ret
loc_002F4B51:
    SetLow8(c.eax, 0u);  // 002F4B51 xor al, al
    return Ret(c);  // 002F4B53 ret
}

// Nop_002F4BD0 (002F4BD0): an empty function (ret)
void Nop_002F4BD0(X86Context& c) {
    return Ret(c);  // 002F4BD0 ret
}

// Nop_002F4C10 (002F4C10): an empty function (ret)
void Nop_002F4C10(X86Context& c) {
    return Ret(c);  // 002F4C10 ret
}

// ScrField_Nop_2F4D70 (002F4D70): an empty script field accessor (ret)
void ScrField_Nop_2F4D70(X86Context& c) {
    return Ret(c);  // 002F4D70 ret
}

// ScrField_SetDword50 (002F4D80): script field setter: the value's +4 word into the object's +0x50
void ScrField_SetDword50(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F4D80 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x4u);  // 002F4D84 mov ecx, [eax+0x04]
    c.edx = R32(c.esp + 0x4u);  // 002F4D87 mov edx, [esp+0x04]
    W32(c.edx + 0x50u, c.ecx);  // 002F4D8B mov [edx+0x50], ecx
    return Ret(c);  // 002F4D8E ret
}
}  // namespace

DECOMP_FUNC(002F4550) { decomp::SV_LoadGameName_f(ctx); }
DECOMP_FUNC(002F4760) { decomp::SV_MapAlias_f(ctx); }
DECOMP_FUNC(002F4A00) { decomp::Nop_002F4A00(ctx); }
DECOMP_FUNC(002F4A10) { decomp::Nop_002F4A10(ctx); }
DECOMP_FUNC(002F4A30) { decomp::Nop_002F4A30(ctx); }
DECOMP_FUNC(002F4A40) { decomp::GameApi_SetGlobal95F4B8(ctx); }
DECOMP_FUNC(002F4B40) { decomp::GameApi_EntHasClient(ctx); }
DECOMP_FUNC(002F4BD0) { decomp::Nop_002F4BD0(ctx); }
DECOMP_FUNC(002F4C10) { decomp::Nop_002F4C10(ctx); }
DECOMP_FUNC(002F4D70) { decomp::ScrField_Nop_2F4D70(ctx); }
DECOMP_FUNC(002F4D80) { decomp::ScrField_SetDword50(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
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
// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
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
// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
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
// ---- from a3_r16.cpp ----
// agent 3, batch r16: vehicle spawn, stream, file system, sound, script and server reload functions,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r16.h, autotest.py) and in play where reached.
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
// ---- from a3_r9.cpp ----
// Small common, file system, shake and effects command helpers in 0x290000-0x2AFFFF (batch r9),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r9.h, autotest.py) and in play where reached.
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
// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// SV_SendPlayerHealthPart (002BB940): the run-on part of a server frame: the player's health as percentages (x87,
// _ftol) compared with the last sent and sent on change (in: EBX)
void SV_SendPlayerHealthPart(X86Context& c) {
    c.eax = R32(0x95F534u);
    c.esp = c.esp - 0xCu;
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x4u);
    if (c.edi == 0) goto loc_002BB9DB;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x23Cu);
    if (c.esi == 0) goto loc_002BB9DA;
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x390u)));
    if ((c.eax & 0xFF) == 0) goto loc_002BB9C8;
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_002BB9C8;
    { uint32_t ea = (uint32_t)(c.esi + 0x108u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    { uint32_t ea = (uint32_t)(0x83EE70u); x87_push(c, kernel::G<double>(ea)); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    CallAt(c, 0x001F0BF4, 0x002BB981);
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W32(c.esp + 0x8u, c.eax);
    CallAt(c, 0x001F0BF4, 0x002BB992);
    { uint32_t ea = (uint32_t)(0x83EE68u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    W32(c.esp + 0xCu, c.eax);
    CallAt(c, 0x001F0BF4, 0x002BB9A1);
    c.ecx = R32(0x950B3Cu);
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x8u);
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002BB9CE;
    W32(c.esi + 0x100u, c.ecx);
    c.esi = Pop(c);
    W32(c.edi + 0x350u, c.ecx);
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002BB9C8:
    c.eax = R32(c.esi + 0x108u);
loc_002BB9CE:
    W32(c.esi + 0x100u, c.eax);
    W32(c.edi + 0x350u, c.eax);
loc_002BB9DA:
    c.esi = Pop(c);
loc_002BB9DB:
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SV_ClearGlobals (002BC970): the server's (0x92EFF4) +0x60 and the words at 0x95FFB0 and 0x95FFAC cleared
void SV_ClearGlobals(X86Context& c) {
    c.eax = R32(0x92EFF4u);
    c.ecx = R32(c.eax);
    c.eax = 0u;
    W32(c.ecx + 0x60u, c.eax);
    W32(0x95FFB0u, c.eax);
    W32(0x95FFACu, c.eax);
    return Ret(c);
}


// AnimTree_BlendIfModel (002CF880): the model's (eax +0x22C) weights blended (AnimTree_BlendWeightsForModel) when it
// has one (in: EAX)
void AnimTree_BlendIfModel(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x22Cu);
    if (c.edi != 0) {
        CallAt(c, 0x002CF530, 0x002CF890);
    }
    c.edi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002BB940) { decomp::SV_SendPlayerHealthPart(ctx); }
DECOMP_FUNC(002BC970) { decomp::SV_ClearGlobals(ctx); }
namespace decomp::exact {
// Netchan_SendClientByte8Time (002BFCB0): the time (0x947B0C) kept at 0x93E6B8, the byte 8 appended to the message
// (eax) and sent on the client's channel (the argument +0x690) (in: EAX)
static void Netchan_SendClientByte8Time(X86Context& c) {
    c.ecx = R32(0x947B0Cu);  // 002BFCB0 mov ecx, [0x00947B0C]
    c.edx = R32(c.eax + 0x4u);  // 002BFCB6 mov edx, [eax+0x04]
    W32(0x93E6B8u, c.ecx);  // 002BFCB9 mov [0x0093E6B8], ecx
    c.ecx = R32(c.eax + 0xCu);  // 002BFCBF mov ecx, [eax+0x0C]
    W8(c.edx + c.ecx * 1, uint8_t(0x8u));  // 002BFCC2 mov byte ptr [edx+ecx*1], 0x08
    c.ecx = R32(c.eax + 0xCu);  // 002BFCC6 mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 002BFCC9 mov edx, [eax+0x04]
    c.ecx = c.ecx + 1u;  // 002BFCCC inc ecx
    W32(c.eax + 0xCu, c.ecx);  // 002BFCCD mov [eax+0x0C], ecx
    c.eax = R32(c.esp + 0x4u);  // 002BFCD0 mov eax, [esp+0x04]
    Push(c, c.edx);  // 002BFCD4 push edx
    Push(c, c.ecx);  // 002BFCD5 push ecx
    c.eax = c.eax + 0x690u;  // 002BFCD6 add eax, 0x690
    CallAt(c, 0x002B1480, 0x002BFCE0);  // 002BFCDB call 0x002B1480
    c.esp = c.esp + 0x8u;  // 002BFCE0 add esp, 0x08
    return Ret(c);  // 002BFCE3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFCB0) { decomp::exact::Netchan_SendClientByte8Time(ctx); }
DECOMP_FUNC(002CF880) { decomp::AnimTree_BlendIfModel(ctx); }
namespace decomp::exact {
// SV_ShutdownServer (002D86B0): when the server is up, its game shut down, the server cleared and freed, the cvar
// 0x832CB8 cleared and the client told (the run-on part follows)
static void SV_ShutdownServer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x93FCF0u);  // 002D86B0 mov eax, [0x0093FCF0]
    if (c.eax == 0) goto loc_002D8741;  // 002D86B7 jz 0x002D8741
    c.ecx = R32(c.eax + 0x20u);  // 002D86BD mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002D8741;  // 002D86C2 jz 0x002D8741
    CallAt(c, 0x002AF5E0, 0x002D86C9);  // 002D86C4 call 0x002AF5E0
    CallAt(c, 0x002B82D0, 0x002D86CE);  // 002D86C9 call 0x002B82D0
    c.eax = R32(0x927E8Cu);  // 002D86CE mov eax, [0x00927E8C]
    if (c.eax != 0) {  // 002D86D5 jz 0x002D86E0
        Push(c, c.eax);  // 002D86D7 push eax
        CallAt(c, 0x000428D0, 0x002D86DD);  // 002D86D8 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002D86DD add esp, 0x04
    }
    Push(c, c.edi);  // 002D86E0 push edi
    Push(c, 0x1u);  // 002D86E1 push 0x01
    c.eax = 0u;  // 002D86E3 xor eax, eax
    Push(c, 0x82E098u);  // 002D86E5 push 0x82E098
    c.ecx = 0xFu;  // 002D86EA mov ecx, 0x0F
    c.edi = 0x927E84u;  // 002D86EF mov edi, 0x927E84
    Push(c, 0x832CB8u);  // 002D86F4 push 0x832CB8
    x86_rep_stos(c, kernel::g_base, 4);  // 002D86F9 rep stosd
    CallAt(c, 0x0029C030, 0x002D8700);  // 002D86FB call 0x0029C030
    c.eax = R32(0x947704u);  // 002D8700 mov eax, [0x00947704]
    c.esp = c.esp + 0xCu;  // 002D8705 add esp, 0x0C
    ua = c.eax;
    W32(0x927E84u, 0x0u);  // 002D870A mov dword ptr [0x00927E84], 0x00
    c.edi = Pop(c);  // 002D8714 pop edi
    if (ua == 0) goto loc_002D8741;  // 002D8715 jz 0x002D8741
    c.ecx = R32(c.eax + 0x20u);  // 002D8717 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002D8741;  // 002D871C jz 0x002D8741
    Push(c, 0x1u);  // 002D871E push 0x01
    Push(c, 0x82E058u);  // 002D8720 push 0x82E058
    Push(c, 0x835238u);  // 002D8725 push 0x835238
    CallAt(c, 0x0029C030, 0x002D872F);  // 002D872A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002D872F add esp, 0x0C
    CallAt(c, 0x002CD020, 0x002D8737);  // 002D8732 call 0x002CD020
    W32(0x92BDF0u, 0x0u);  // 002D8737 mov dword ptr [0x0092BDF0], 0x00
loc_002D8741:
    return Ret(c);  // 002D8741 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D86B0) { decomp::exact::SV_ShutdownServer(ctx); }
namespace decomp::exact {
// AnimTree_AdvanceTimeIfModel (002D8750): when the entity has a model, its animation time advanced
// (AnimTree_AdvanceTimeForModel) by the argument; else false (in: EAX)
static void AnimTree_AdvanceTimeIfModel(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);  // 002D8750 mov eax, [eax+0x22C]
    if (c.eax == 0) {  // 002D8758 jnz 0x002D875D
        SetLow8(c.eax, 0u);  // 002D875A xor al, al
        return Ret(c);  // 002D875C ret
    }
    c.edx = R32(c.esp + 0x4u);  // 002D875D mov edx, [esp+0x04]
    Push(c, c.esi);  // 002D8761 push esi
    Push(c, c.ecx);  // 002D8762 push ecx
    Push(c, c.edx);  // 002D8763 push edx
    Push(c, c.eax);  // 002D8764 push eax
    c.esi = 0u;  // 002D8765 xor esi, esi
    CallAt(c, 0x002D7F20, 0x002D876C);  // 002D8767 call 0x002D7F20
    c.esp = c.esp + 0xCu;  // 002D876C add esp, 0x0C
    c.esi = Pop(c);  // 002D876F pop esi
    return Ret(c);  // 002D8770 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D8750) { decomp::exact::AnimTree_AdvanceTimeIfModel(ctx); }
namespace decomp::exact {
// SV_ConnectLocalClient (002E03A0): the local client's records cleared, its entity set, its channel set up from the
// five address words and its state set (the run-on part follows)
static void SV_ConnectLocalClient(X86Context& c) {
    Push(c, c.esi);  // 002E03A0 push esi
    c.esi = R32(0x927E8Cu);  // 002E03A1 mov esi, [0x00927E8C]
    Push(c, c.edi);  // 002E03A7 push edi
    c.eax = 0u;  // 002E03A8 xor eax, eax
    c.ecx = 0x3B0u;  // 002E03AA mov ecx, 0x3B0
    c.edi = c.esi;  // 002E03AF mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 002E03B1 rep stosd
    c.edi = R32(0x95F534u);  // 002E03B3 mov edi, [0x0095F534]
    CallAt(c, 0x002DDF10, 0x002E03BE);  // 002E03B9 call 0x002DDF10
    c.eax = R32(0x95F534u);  // 002E03BE mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 002E03C3 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x224u);  // 002E03C6 mov eax, [ecx+0x224]
    W32(c.esi + 0x164u, c.eax);  // 002E03CC mov [esi+0x164], eax
    c.edx = c.esi + 0x690u;  // 002E03D2 lea edx, [esi+0x690]
    c.eax = 0u;  // 002E03D8 xor eax, eax
    c.edi = c.edx;  // 002E03DA mov edi, edx
    c.ecx = 0x20Cu;  // 002E03DC mov ecx, 0x20C
    x86_rep_stos(c, kernel::g_base, 4);  // 002E03E1 rep stosd
    c.ecx = R32(c.esp + 0xCu);  // 002E03E3 mov ecx, [esp+0x0C]
    c.eax = c.edx + 0x8u;  // 002E03E7 lea eax, [edx+0x08]
    W32(c.eax, c.ecx);  // 002E03EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002E03EC mov ecx, [esp+0x10]
    W32(c.eax + 0x4u, c.ecx);  // 002E03F0 mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x14u);  // 002E03F3 mov ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 002E03F7 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002E03FA mov ecx, [esp+0x18]
    W32(c.eax + 0xCu, c.ecx);  // 002E03FE mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002E0401 mov ecx, [esp+0x1C]
    W32(c.eax + 0x10u, c.ecx);  // 002E0405 mov [eax+0x10], ecx
    c.eax = 0u;  // 002E0408 xor eax, eax
    W32(c.edx + 0x1Cu, c.eax);  // 002E040A mov [edx+0x1C], eax
    W32(c.edx + 0x20u, c.eax);  // 002E040D mov [edx+0x20], eax
    c.eax = 0x40u;  // 002E0410 mov eax, 0x40
    W32(c.edx, 0x1u);  // 002E0415 mov dword ptr [edx], 0x01
    W32(c.edx + 0x24u, 0x1u);  // 002E041B mov dword ptr [edx+0x24], 0x01
    CallAt(c, 0x002AF580, 0x002E0427);  // 002E0422 call 0x002AF580
    c.edi = Pop(c);  // 002E0427 pop edi
    W32(c.esi, 0x1u);  // 002E0428 mov dword ptr [esi], 0x01
    W32(c.esi + 0x2Cu, 0xFFFFFFFFu);  // 002E042E mov dword ptr [esi+0x2C], 0xFFFFFFFF
    c.esi = Pop(c);  // 002E0435 pop esi
    return Ret(c);  // 002E0436 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002E03A0) { decomp::exact::SV_ConnectLocalClient(ctx); }
// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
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
// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: user moves and the locational trace.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// SV_UserMove (002B8560): reads a client's user commands from a message (delta) and runs them in the game (VM_Call)
void SV_UserMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002B8560 mov edx, [esp+0x04]
    c.esp = c.esp - 0x5B0u;  // 002B8564 sub esp, 0x5B0
    ua = c.eax;
    Push(c, c.ebp);  // 002B856C push ebp
    Push(c, c.esi);  // 002B856D push esi
    Push(c, c.edi);  // 002B856E push edi
    c.esi = c.ecx;  // 002B856F mov esi, ecx
    if (ua != 0) {  // 002B8571 jz 0x002B857E
        c.eax = R32(c.edx + 0x24u);  // 002B8573 mov eax, [edx+0x24]
        W32(c.edx + 0x168u, c.eax);  // 002B8576 mov [edx+0x168], eax
        goto loc_002B858F;  // 002B857C jmp 0x002B858F
    }
    c.ecx = R32(c.esp + 0x5C0u);  // 002B857E mov ecx, [esp+0x5C0]
    W32(c.ecx + 0x168u, 0xFFFFFFFFu);  // 002B8585 mov dword ptr [ecx+0x168], 0xFFFFFFFF
loc_002B858F:
    c.eax = R32(c.esi + 0x10u);  // 002B858F mov eax, [esi+0x10]
    c.ecx = R32(c.esi + 0x4u);  // 002B8592 mov ecx, [esi+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002B8595 mov cl, byte ptr [eax+ecx*1]
    c.edi = R32(c.esi + 0xCu);  // 002B8598 mov edi, [esi+0x0C]
    c.eax = c.eax + 1u;  // 002B859B inc eax
    ua = c.eax; ub = c.edi;
    W32(c.esi + 0x10u, c.eax);  // 002B859E mov [esi+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002B85A1 jle 0x002B85A6
        SetLow8(c.ecx, (c.ecx & 0xFF) | 0xFFu);  // 002B85A3 or cl, 0xFF
    }
    c.ebp = (c.ecx & 0xFF);  // 002B85A6 movzx ebp, cl
    if (int32_t(c.ebp) < int32_t(0x1u)) goto loc_002B8659;  // 002B85AC jl 0x002B8659
    if (int32_t(c.ebp) > int32_t(0x20u)) goto loc_002B8659;  // 002B85B5 jnle 0x002B8659
    c.eax = 0u;  // 002B85BB xor eax, eax
    ua = c.ebp;
    c.ecx = 0xBu;  // 002B85BF mov ecx, 0x0B
    c.edi = c.esp + 0x10u;  // 002B85C4 lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B85C8 rep stosd
    Push(c, c.ebx);  // 002B85CA push ebx
    c.eax = c.esp + 0x14u;  // 002B85CB lea eax, [esp+0x14]
    if (int32_t(ua) <= 0) goto loc_002B85EB;  // 002B85CF jle 0x002B85EB
    c.edi = c.esp + 0x40u;  // 002B85D1 lea edi, [esp+0x40]
    c.ebx = c.ebp;  // 002B85D5 mov ebx, ebp
loc_002B85D7:
    CallAt(c, 0x002B1570, 0x002B85DC);  // 002B85D7 call 0x002B1570
    c.eax = c.edi;  // 002B85DC mov eax, edi
    c.edi = c.edi + 0x2Cu;  // 002B85DE add edi, 0x2C
    c.ebx = c.ebx - 1u;  // 002B85E1 dec ebx
    if (c.ebx != 0) goto loc_002B85D7;  // 002B85E2 jnz 0x002B85D7
    c.edx = R32(c.esp + 0x5C4u);  // 002B85E4 mov edx, [esp+0x5C4]
loc_002B85EB:
    if (R32(c.edx) != 0x1u) {  // 002B85EE jz 0x002B8605
        c.ebx = Pop(c);  // 002B85F0 pop ebx
        c.edi = Pop(c);  // 002B85F1 pop edi
        c.esi = Pop(c);  // 002B85F2 pop esi
        W32(c.edx + 0x168u, 0xFFFFFFFFu);  // 002B85F3 mov dword ptr [edx+0x168], 0xFFFFFFFF
        c.ebp = Pop(c);  // 002B85FD pop ebp
        c.esp = c.esp + 0x5B0u;  // 002B85FE add esp, 0x5B0
        return Ret(c);  // 002B8604 ret
    }
    if (int32_t(c.ebp) <= 0) goto loc_002B8658;  // 002B8607 jle 0x002B8658
    c.edx = c.ebp;  // 002B8609 mov edx, ebp
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 002B860B imul edx, edx, 0x2C
    c.eax = R32(c.esp + c.edx * 1 + 0x14u);  // 002B860E mov eax, [esp+edx*1+0x14]
    W32(c.esp + 0x10u, c.eax);  // 002B8612 mov [esp+0x10], eax
    c.ebx = c.esp + 0x40u;  // 002B8616 lea ebx, [esp+0x40]
    c.ebx = c.ebx;  // 002B861A lea ebx, [ebx]
loc_002B8620:
    c.ecx = R32(c.esp + 0x10u);  // 002B8620 mov ecx, [esp+0x10]
    if (int32_t(R32(c.ebx)) <= int32_t(c.ecx)) {  // 002B8626 jnle 0x002B8652
        c.eax = R32(c.esp + 0x5C4u);  // 002B8628 mov eax, [esp+0x5C4]
        c.edx = R32(c.eax + 0x164u);  // 002B862F mov edx, [eax+0x164]
        Push(c, c.edx);  // 002B8635 push edx
        c.edx = R32(0x95F50Cu);  // 002B8636 mov edx, [0x0095F50C]
        c.edi = c.eax + 0x30u;  // 002B863C lea edi, [eax+0x30]
        c.ecx = 0xBu;  // 002B863F mov ecx, 0x0B
        c.esi = c.ebx;  // 002B8644 mov esi, ebx
        Push(c, 0x6u);  // 002B8646 push 0x06
        x86_rep_movs(c, kernel::g_base, 4);  // 002B8648 rep movsd
        CallAt(c, 0x002A84E0, 0x002B864F);  // 002B864A call 0x002A84E0
        c.esp = c.esp + 0x8u;  // 002B864F add esp, 0x08
    }
    c.ebx = c.ebx + 0x2Cu;  // 002B8652 add ebx, 0x2C
    c.ebp = c.ebp - 1u;  // 002B8655 dec ebp
    if (c.ebp != 0) goto loc_002B8620;  // 002B8656 jnz 0x002B8620
loc_002B8658:
    c.ebx = Pop(c);  // 002B8658 pop ebx
loc_002B8659:
    c.edi = Pop(c);  // 002B8659 pop edi
    c.esi = Pop(c);  // 002B865A pop esi
    c.ebp = Pop(c);  // 002B865B pop ebp
    c.esp = c.esp + 0x5B0u;  // 002B865C add esp, 0x5B0
    return Ret(c);  // 002B8662 ret
}

// SV_LocationalTrace (002E9440): a trace against the world (CM_CandidateRayTrace) and then the entities (SV_PointTraceToEntities_r)
void SV_LocationalTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E9440 push ebp
    c.ebp = c.esp;  // 002E9441 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E9443 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 002E9446 sub esp, 0xC4
    Push(c, c.ebx);  // 002E944C push ebx
    c.ebx = R32(c.ebp + 0x18u);  // 002E944D mov ebx, [ebp+0x18]
    Push(c, c.esi);  // 002E9450 push esi
    Push(c, c.edi);  // 002E9451 push edi
    c.eax = 0u;  // 002E9452 xor eax, eax
    c.ecx = 0x10u;  // 002E9454 mov ecx, 0x10
    c.edi = c.esp + 0x90u;  // 002E9459 lea edi, [esp+0x90]
    x86_rep_stos(c, kernel::g_base, 4);  // 002E9460 rep stosd
    c.eax = R32(c.ebp + 0x20u);  // 002E9462 mov eax, [ebp+0x20]
    c.ecx = R32(c.ebp + 0x14u);  // 002E9465 mov ecx, [ebp+0x14]
    Push(c, c.eax);  // 002E9468 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002E9469 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 002E946C push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002E946D mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x98u;  // 002E9470 lea edx, [esp+0x98]
    Push(c, c.edx);  // 002E9477 push edx
    Push(c, c.eax);  // 002E9478 push eax
    Push(c, c.ecx);  // 002E9479 push ecx
    c.eax = c.ebx;  // 002E947A mov eax, ebx
    CallAt(c, 0x002D4A60, 0x002E9481);  // 002E947C call 0x002D4A60
    LoadSS(c, 1, R32(c.esp + 0xC4u));  // 002E9481 movss xmm1, dword ptr [esp+0xC4]
    c.esp = c.esp + 0x14u;  // 002E948A add esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 002E9494 lahf
    c.edx = 0u;  // 002E9495 xor edx, edx
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002E949A jnp 0x002E94AC
        c.eax = R32(0x95F534u);  // 002E949C mov eax, [0x0095F534]
        c.ecx = R32(c.eax + 0x8u);  // 002E94A1 mov ecx, [eax+0x08]
        c.eax = R32(c.ecx + 0x224u);  // 002E94A4 mov eax, [ecx+0x224]
        goto loc_002E94AE;  // 002E94AA jmp 0x002E94AE
    }
    c.eax = 0u;  // 002E94AC xor eax, eax
loc_002E94AE:
    c.xmm[0] = X86Xmm{};  // 002E94AE xorps xmm0, xmm0
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xC0u, c.eax);  // 002E94B4 mov [esp+0xC0], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002E94BB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = c.esp + 0x90u;  // 002E94BF lea esi, [esp+0x90]
    c.ecx = 0x10u;  // 002E94C6 mov ecx, 0x10
    if (!EvenParity(ua & ub)) goto loc_002E9596;  // 002E94CB jnp 0x002E9596
    c.eax = R32(c.ebp + 0x20u);  // 002E94D1 mov eax, [ebp+0x20]
    c.edi = c.esp + 0x30u;  // 002E94D4 lea edi, [esp+0x30]
    W32(c.esp + 0x74u, c.edx);  // 002E94D8 mov [esp+0x74], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002E94DC rep movsd
    W32(c.esp + 0x78u, c.eax);  // 002E94DE mov [esp+0x78], eax
    c.eax = R32(c.ebp + 0x14u);  // 002E94E2 mov eax, [ebp+0x14]
    c.ecx = R32(c.eax);  // 002E94E5 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 002E94E7 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E94EB mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002E94EE mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E94F2 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E94F5 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002E94F8 mov [esp+0x1C], eax
    c.eax = R32(c.ebx + 0x4u);  // 002E94FC mov eax, [ebx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 002E94FF mov [esp+0x24], eax
    c.eax = R32(c.ebx + 0xCu);  // 002E9503 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002E9506 mov [esp+0x18], ecx
    c.ecx = R32(c.ebx);  // 002E950A mov ecx, [ebx]
    W32(c.esp + 0x2Cu, c.eax);  // 002E950C mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0x1Cu);  // 002E9510 mov eax, [ebp+0x1C]
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x20u, c.ecx);  // 002E9515 mov [esp+0x20], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 002E9519 mov ecx, [ebx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 002E951C mov [esp+0x28], ecx
    W32(c.esp + 0x70u, c.eax);  // 002E9520 mov [esp+0x70], eax
    W32(c.esp + 0x7Cu, 0x1u);  // 002E9524 mov dword ptr [esp+0x7C], 0x01
    W32(c.esp + 0x84u, c.edx);  // 002E952C mov [esp+0x84], edx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002E9533 movss [esp+0x80], xmm0
    if (ua == ub) goto loc_002E956F;  // 002E953C jz 0x002E956F
    c.ecx = c.eax;  // 002E953E mov ecx, eax
    c.ecx = c.ecx & 0xFFFu;  // 002E9540 and ecx, 0xFFF
    c.esi = 0u;  // 002E9546 xor esi, esi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002E9565;  // 002E954E jnl 0x002E9565
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 002E9550 mov edi, [ecx*8+0x97A96C]
    c.eax = c.eax >> 12u;  // 002E9557 shr eax, 0x0C
    if (c.eax != c.edi) goto loc_002E9565;  // 002E955C jnz 0x002E9565
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 002E955E mov esi, [ecx*8+0x97A968]
loc_002E9565:
    c.ecx = R32(c.esi + 0x1A0u);  // 002E9565 mov ecx, [esi+0x1A0]
    W32(c.esp + 0x74u, c.ecx);  // 002E956B mov [esp+0x74], ecx
loc_002E956F:
    c.eax = c.esp + 0x20u;  // 002E956F lea eax, [esp+0x20]
    Push(c, c.eax);  // 002E9573 push eax
    c.eax = R32(c.esp + 0x54u);  // 002E9574 mov eax, [esp+0x54]
    c.ecx = c.esp + 0x14u;  // 002E9578 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002E957C push ecx
    Push(c, c.eax);  // 002E957D push eax
    Push(c, c.edx);  // 002E957E push edx
    Push(c, 0x935664u);  // 002E957F push 0x935664
    Push(c, c.ecx);  // 002E9584 push ecx
    CallAt(c, 0x002E84D0, 0x002E958A);  // 002E9585 call 0x002E84D0
    c.esp = c.esp + 0x18u;  // 002E958A add esp, 0x18
    c.ecx = 0x10u;  // 002E958D mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 002E9592 lea esi, [esp+0x30]
loc_002E9596:
    c.edi = R32(c.ebp + 0x10u);  // 002E9596 mov edi, [ebp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 002E9599 rep movsd
    c.edi = Pop(c);  // 002E959B pop edi
    c.esi = Pop(c);  // 002E959C pop esi
    c.ebx = Pop(c);  // 002E959D pop ebx
    c.esp = c.ebp;  // 002E959E mov esp, ebp
    c.ebp = Pop(c);  // 002E95A0 pop ebp
    return Ret(c);  // 002E95A1 ret
}
}  // namespace decomp

DECOMP_FUNC(002B8560) { decomp::SV_UserMove(ctx); }
DECOMP_FUNC(002E9440) { decomp::SV_LocationalTrace(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: point traces through entities.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SV_PointTraceToEntities_r (002E84D0): traces a point through the entities of an area node and its children
void SV_PointTraceToEntities_r(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E84D0 push ebp
    c.ebp = c.esp;  // 002E84D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E84D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002E84D6 sub esp, 0x24
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002E84D9 movss xmm2, dword ptr [ebp+0x10]
    Push(c, c.ebx);  // 002E84DE push ebx
    Push(c, c.esi);  // 002E84DF push esi
    Push(c, c.edi);  // 002E84E0 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002E84E1 mov edi, [ebp+0x08]
    if (c.xmm[2].f[0] >= F(c.edi + 0x40u)) goto loc_002E8645;  // 002E84E8 jnb 0x002E8645
    c.esi = R32(c.ebp + 0xCu);  // 002E84EE mov esi, [ebp+0x0C]
    c.eax = R32(c.edi + 0x68u);  // 002E84F1 mov eax, [edi+0x68]
    if ((R32(c.esi + 0x8u) & c.eax) == 0) goto loc_002E8645;  // 002E84F7 jz 0x002E8645
    c.eax = R32(c.esi);  // 002E84FD mov eax, [esi]
    c.ecx = R32(c.ebp + 0x18u);  // 002E84FF mov ecx, [ebp+0x18]
    c.ebx = R32(c.ebp + 0x1Cu);  // 002E8502 mov ebx, [ebp+0x1C]
    c.xmm[3] = X86Xmm{};  // 002E8505 xorps xmm3, xmm3
    c.eax = c.eax << 2u;  // 002E8508 shl eax, 0x02
    LoadSS(c, 1, R32(c.eax + c.ecx * 1));  // 002E850B movss xmm1, dword ptr [eax+ecx*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0xCu);  // 002E8510 subss xmm1, [esi+0x0C]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 0, R32(c.eax + c.ebx * 1));  // 002E8518 movss xmm0, dword ptr [eax+ebx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xCu);  // 002E851D subss xmm0, [esi+0x0C]
    if (!(fa >= fb)) goto loc_002E8545;  // 002E8522 jb 0x002E8545
    if (!(c.xmm[0].f[0] >= c.xmm[3].f[0])) goto loc_002E8545;  // 002E8527 jb 0x002E8545
    c.edx = R32(c.ebp + 0x10u);  // 002E8529 mov edx, [ebp+0x10]
    c.eax = R32(c.esi + 0x1Cu);  // 002E852C mov eax, [esi+0x1C]
    Push(c, c.ebx);  // 002E852F push ebx
    Push(c, c.ecx);  // 002E8530 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002E8531 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 002E8534 push ecx
    Push(c, c.edx);  // 002E8535 push edx
    Push(c, c.eax);  // 002E8536 push eax
    Push(c, c.edi);  // 002E8537 push edi
    CallAt(c, 0x002E84D0, 0x002E853D);  // 002E8538 call 0x002E84D0
    c.esp = c.esp + 0x18u;  // 002E853D add esp, 0x18
    goto loc_002E8628;  // 002E8540 jmp 0x002E8628
loc_002E8545:
    if (!(c.xmm[3].f[0] >= c.xmm[1].f[0])) goto loc_002E856B;  // 002E8548 jb 0x002E856B
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002E856B;  // 002E854D jb 0x002E856B
    c.edx = R32(c.ebp + 0x10u);  // 002E854F mov edx, [ebp+0x10]
    c.eax = R32(c.esi + 0x20u);  // 002E8552 mov eax, [esi+0x20]
    Push(c, c.ebx);  // 002E8555 push ebx
    Push(c, c.ecx);  // 002E8556 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002E8557 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 002E855A push ecx
    Push(c, c.edx);  // 002E855B push edx
    Push(c, c.eax);  // 002E855C push eax
    Push(c, c.edi);  // 002E855D push edi
    CallAt(c, 0x002E84D0, 0x002E8563);  // 002E855E call 0x002E84D0
    c.esp = c.esp + 0x18u;  // 002E8563 add esp, 0x18
    goto loc_002E8628;  // 002E8566 jmp 0x002E8628
loc_002E856B:
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.xmm[4] = c.xmm[1];  // 002E856E movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002E8571 subss xmm4, xmm0
    c.edx = c.ecx;  // 002E8575 mov edx, ecx
    c.eax = R32(c.edx);  // 002E8577 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 002E8579 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 002E857D mov eax, [edx+0x04]
    c.xmm[0] = c.xmm[1];  // 002E8580 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 002E8583 divss xmm0, xmm4
    LoadSS(c, 4, R32(c.ebp + 0x14u));  // 002E8587 movss xmm4, dword ptr [ebp+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002E858C subss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002E8590 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];  // 002E8594 addss xmm4, xmm2
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E8598 movaps xmm2, [ebx]
    W32(c.esp + 0x24u, c.eax);  // 002E859B mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 002E859F mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E85A2 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 002E85A5 movss [esp+0x1C], xmm4
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E85AB movaps xmm4, [ecx]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002E85AE subps xmm2, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002E85B1 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E85B5 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E85B9 mulps xmm0, xmm2
    W32(c.esp + 0x28u, c.eax);  // 002E85BC mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 002E85C0 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E85C4 movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002E85C9 addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E85CC movaps [esp+0x20], xmm2
    W32(c.esp + 0x18u, 0x1u);  // 002E85D1 mov dword ptr [esp+0x18], 0x01
    if (!(fa > fb)) {  // 002E85D9 jnbe 0x002E85E3
        W32(c.esp + 0x18u, 0x0u);  // 002E85DB mov dword ptr [esp+0x18], 0x00
    }
    c.edx = R32(c.ebp + 0x10u);  // 002E85E3 mov edx, [ebp+0x10]
    c.eax = c.esp + 0x20u;  // 002E85E6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002E85EA push eax
    c.eax = R32(c.esp + 0x1Cu);  // 002E85EB mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 002E85EF push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002E85F0 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 002E85F4 push ecx
    c.ecx = R32(c.esi + c.eax * 4 + 0x1Cu);  // 002E85F5 mov ecx, [esi+eax*4+0x1C]
    Push(c, c.edx);  // 002E85F9 push edx
    Push(c, c.ecx);  // 002E85FA push ecx
    Push(c, c.edi);  // 002E85FB push edi
    CallAt(c, 0x002E84D0, 0x002E8601);  // 002E85FC call 0x002E84D0
    c.eax = R32(c.ebp + 0x14u);  // 002E8601 mov eax, [ebp+0x14]
    c.ecx = R32(c.esp + 0x34u);  // 002E8604 mov ecx, [esp+0x34]
    Push(c, c.ebx);  // 002E8608 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 002E8609 mov ebx, [esp+0x34]
    c.edx = c.esp + 0x3Cu;  // 002E860D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 002E8611 push edx
    Push(c, c.eax);  // 002E8612 push eax
    c.edx = 0x8u;  // 002E8613 mov edx, 0x08
    c.edx = c.edx - c.ebx;  // 002E8618 sub edx, ebx
    c.eax = R32(c.esi + c.edx * 4);  // 002E861A mov eax, [esi+edx*4]
    Push(c, c.ecx);  // 002E861D push ecx
    Push(c, c.eax);  // 002E861E push eax
    Push(c, c.edi);  // 002E861F push edi
    CallAt(c, 0x002E84D0, 0x002E8625);  // 002E8620 call 0x002E84D0
    c.esp = c.esp + 0x30u;  // 002E8625 add esp, 0x30
loc_002E8628:
    c.esi = R32(c.esi + 0x10u);  // 002E8628 mov esi, [esi+0x10]
    if (c.esi == 0) goto loc_002E8645;  // 002E862D jz 0x002E8645
loc_002E8630:
    Push(c, c.edi);  // 002E8630 push edi
    c.eax = c.esi;  // 002E8631 mov eax, esi
    CallAt(c, 0x002E79C0, 0x002E8638);  // 002E8633 call 0x002E79C0
    c.esi = R32(c.esi + 0xE0u);  // 002E8638 mov esi, [esi+0xE0]
    c.esp = c.esp + 0x4u;  // 002E863E add esp, 0x04
    if (c.esi != 0) goto loc_002E8630;  // 002E8643 jnz 0x002E8630
loc_002E8645:
    c.edi = Pop(c);  // 002E8645 pop edi
    c.esi = Pop(c);  // 002E8646 pop esi
    c.ebx = Pop(c);  // 002E8647 pop ebx
    c.esp = c.ebp;  // 002E8648 mov esp, ebp
    c.ebp = Pop(c);  // 002E864A pop ebp
    return Ret(c);  // 002E864B ret
}
}  // namespace decomp

DECOMP_FUNC(002E84D0) { decomp::SV_PointTraceToEntities_r(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: sight traces and capsule clips.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// G_SightTrace (002E9840): sight trace through the world and entities
void G_SightTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E9840 push ebp
    c.ebp = c.esp;  // 002E9841 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E9843 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x9Cu;  // 002E9846 sub esp, 0x9C
    c.ecx = R32(c.ebp + 0x18u);  // 002E984C mov ecx, [ebp+0x18]
    c.edx = R32(c.ebp + 0xCu);  // 002E984F mov edx, [ebp+0x0C]
    Push(c, c.esi);  // 002E9852 push esi
    Push(c, 0x0u);  // 002E9853 push 0x00
    c.esi = c.eax;  // 002E9855 mov esi, eax
    c.eax = R32(c.ebp + 0x1Cu);  // 002E9857 mov eax, [ebp+0x1C]
    Push(c, c.eax);  // 002E985A push eax
    Push(c, c.ecx);  // 002E985B push ecx
    Push(c, 0x0u);  // 002E985C push 0x00
    Push(c, c.ebx);  // 002E985E push ebx
    Push(c, c.edx);  // 002E985F push edx
    c.eax = c.esi;  // 002E9860 mov eax, esi
    c.ecx = c.edi;  // 002E9862 mov ecx, edi
    CallAt(c, 0x002E4C00, 0x002E9869);  // 002E9864 call 0x002E4C00
    c.ecx = R32(c.ebp + 0x8u);  // 002E9869 mov ecx, [ebp+0x08]
    c.edx = 0u;  // 002E986C xor edx, edx
    c.esp = c.esp + 0x18u;  // 002E986E add esp, 0x18
    ua = c.eax; ub = c.edx;
    W32(c.ecx, c.eax);  // 002E9873 mov [ecx], eax
    if (ua == ub) {  // 002E9875 jnz 0x002E9ADF
        c.ecx = R32(c.ebp + 0xCu);  // 002E987B mov ecx, [ebp+0x0C]
        LoadSS(c, 0, R32(c.ebx));  // 002E987E movss xmm0, dword ptr [ebx]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 002E9882 subss xmm0, [ecx]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x4u);  // 002E9886 addss xmm0, [ebx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002E988B subss xmm0, [ecx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x8u);  // 002E9890 addss xmm0, [ebx+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 002E9895 subss xmm0, [ecx+0x08]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E98A1 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002E98A5 jp 0x002E9958
            c.eax = R32(c.ebp + 0x18u);  // 002E98AB mov eax, [ebp+0x18]
            c.ecx = R32(c.edi);  // 002E98AE mov ecx, [edi]
            W32(c.esp + 0x50u, c.eax);  // 002E98B0 mov [esp+0x50], eax
            c.eax = R32(c.edi + 0x4u);  // 002E98B4 mov eax, [edi+0x04]
            W32(c.esp + 0x24u, c.eax);  // 002E98B7 mov [esp+0x24], eax
            c.eax = R32(c.edi + 0xCu);  // 002E98BB mov eax, [edi+0x0C]
            W32(c.esp + 0x20u, c.ecx);  // 002E98BE mov [esp+0x20], ecx
            c.ecx = R32(c.edi + 0x8u);  // 002E98C2 mov ecx, [edi+0x08]
            W32(c.esp + 0x2Cu, c.eax);  // 002E98C5 mov [esp+0x2C], eax
            c.eax = R32(c.esi + 0x4u);  // 002E98C9 mov eax, [esi+0x04]
            W32(c.esp + 0x28u, c.ecx);  // 002E98CC mov [esp+0x28], ecx
            c.ecx = R32(c.esi);  // 002E98D0 mov ecx, [esi]
            W32(c.esp + 0x34u, c.eax);  // 002E98D2 mov [esp+0x34], eax
            c.eax = R32(c.esi + 0xCu);  // 002E98D6 mov eax, [esi+0x0C]
            W32(c.esp + 0x30u, c.ecx);  // 002E98D9 mov [esp+0x30], ecx
            c.ecx = R32(c.esi + 0x8u);  // 002E98DD mov ecx, [esi+0x08]
            c.esi = R32(c.ebp + 0x14u);  // 002E98E0 mov esi, [ebp+0x14]
            W32(c.esp + 0x3Cu, c.eax);  // 002E98E3 mov [esp+0x3C], eax
            c.eax = R32(c.ebp + 0x10u);  // 002E98E7 mov eax, [ebp+0x10]
            ua = c.eax; ub = c.edx;
            W32(c.esp + 0x48u, c.edx);  // 002E98EC mov [esp+0x48], edx
            W32(c.esp + 0x4Cu, c.edx);  // 002E98F0 mov [esp+0x4C], edx
            W32(c.esp + 0x38u, c.ecx);  // 002E98F4 mov [esp+0x38], ecx
            W32(c.esp + 0x40u, c.eax);  // 002E98F8 mov [esp+0x40], eax
            W32(c.esp + 0x44u, c.esi);  // 002E98FC mov [esp+0x44], esi
            if (ua != ub) {  // 002E9900 jz 0x002E9916
                c.eax = c.ebp + 0x10u;  // 002E9902 lea eax, [ebp+0x10]
                CallAt(c, 0x00013860, 0x002E990A);  // 002E9905 call 0x00013860
                c.ecx = R32(c.eax + 0x1A0u);  // 002E990A mov ecx, [eax+0x1A0]
                W32(c.esp + 0x48u, c.ecx);  // 002E9910 mov [esp+0x48], ecx
                c.edx = 0u;  // 002E9914 xor edx, edx
            }
            if (c.esi != c.edx) {  // 002E9918 jz 0x002E992E
                c.eax = c.ebp + 0x14u;  // 002E991A lea eax, [ebp+0x14]
                CallAt(c, 0x00013860, 0x002E9922);  // 002E991D call 0x00013860
                c.edx = R32(c.eax + 0x1A0u);  // 002E9922 mov edx, [eax+0x1A0]
                W32(c.esp + 0x4Cu, c.edx);  // 002E9928 mov [esp+0x4C], edx
                c.edx = 0u;  // 002E992C xor edx, edx
            }
            c.eax = c.esp + 0x30u;  // 002E992E lea eax, [esp+0x30]
            Push(c, c.eax);  // 002E9932 push eax
            c.ecx = c.esp + 0x24u;  // 002E9933 lea ecx, [esp+0x24]
            Push(c, c.ecx);  // 002E9937 push ecx
            Push(c, 0x3F800000u);  // 002E9938 push 0x3F800000
            Push(c, c.edx);  // 002E993D push edx
            c.edx = c.ecx;  // 002E993E mov edx, ecx
            Push(c, 0x935664u);  // 002E9940 push 0x935664
            Push(c, c.edx);  // 002E9945 push edx
            CallAt(c, 0x002E8350, 0x002E994B);  // 002E9946 call 0x002E8350
            c.ecx = R32(c.ebp + 0x8u);  // 002E994B mov ecx, [ebp+0x08]
            c.esp = c.esp + 0x18u;  // 002E994E add esp, 0x18
            W32(c.ecx, c.eax);  // 002E9951 mov [ecx], eax
            c.esi = Pop(c);  // 002E9953 pop esi
            c.esp = c.ebp;  // 002E9954 mov esp, ebp
            c.ebp = Pop(c);  // 002E9956 pop ebp
            return Ret(c);  // 002E9957 ret
        }
        c.eax = R32(c.ebp + 0x10u);  // 002E9958 mov eax, [ebp+0x10]
        ua = c.eax;
        W32(c.esp + 0x78u, c.edx);  // 002E995D mov [esp+0x78], edx
        W32(c.esp + 0x7Cu, c.edx);  // 002E9961 mov [esp+0x7C], edx
        c.edx = R32(c.ebp + 0x18u);  // 002E9965 mov edx, [ebp+0x18]
        W32(c.esp + 0x80u, c.edx);  // 002E9968 mov [esp+0x80], edx
        c.edx = R32(c.ebp + 0x14u);  // 002E996F mov edx, [ebp+0x14]
        W32(c.esp + 0x74u, c.edx);  // 002E9972 mov [esp+0x74], edx
        c.edx = R32(c.ebp + 0x1Cu);  // 002E9976 mov edx, [ebp+0x1C]
        W32(c.esp + 0x70u, c.eax);  // 002E9979 mov [esp+0x70], eax
        W32(c.esp + 0x84u, c.edx);  // 002E997D mov [esp+0x84], edx
        if (ua != 0) {  // 002E9984 jz 0x002E999B
            c.eax = c.ebp + 0x10u;  // 002E9986 lea eax, [ebp+0x10]
            CallAt(c, 0x00013860, 0x002E998E);  // 002E9989 call 0x00013860
            c.eax = R32(c.eax + 0x1A0u);  // 002E998E mov eax, [eax+0x1A0]
            c.ecx = R32(c.ebp + 0xCu);  // 002E9994 mov ecx, [ebp+0x0C]
            W32(c.esp + 0x78u, c.eax);  // 002E9997 mov [esp+0x78], eax
        }
        c.eax = R32(c.ebp + 0x14u);  // 002E999B mov eax, [ebp+0x14]
        if (c.eax != 0) {  // 002E99A0 jz 0x002E99B7
            c.eax = c.ebp + 0x14u;  // 002E99A2 lea eax, [ebp+0x14]
            CallAt(c, 0x00013860, 0x002E99AA);  // 002E99A5 call 0x00013860
            c.ecx = R32(c.eax + 0x1A0u);  // 002E99AA mov ecx, [eax+0x1A0]
            W32(c.esp + 0x7Cu, c.ecx);  // 002E99B0 mov [esp+0x7C], ecx
            c.ecx = R32(c.ebp + 0xCu);  // 002E99B4 mov ecx, [ebp+0x0C]
        }
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E99B7 movaps xmm1, [ecx]
        { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E99BA movaps xmm0, [ebx]
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E99BD movaps xmm2, [0x0082E0B0]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E99C4 subps xmm0, xmm1
        LoadSS(c, 1, R32(0x83EB24u));  // 002E99C7 movss xmm1, dword ptr [0x0083EB24]
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002E99CF shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E99D3 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E99D6 movaps [esp+0x40], xmm0
        c.edx = R32(c.esp + 0x40u);  // 002E99DB mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 002E99DF mov eax, [esp+0x44]
        W32(c.esp + 0x30u, c.edx);  // 002E99E3 mov [esp+0x30], edx
        c.edx = R32(c.esp + 0x48u);  // 002E99E7 mov edx, [esp+0x48]
        W32(c.esp + 0x34u, c.eax);  // 002E99EB mov [esp+0x34], eax
        c.eax = R32(c.esp + 0x4Cu);  // 002E99EF mov eax, [esp+0x4C]
        W32(c.esp + 0x38u, c.edx);  // 002E99F3 mov [esp+0x38], edx
        c.edx = R32(c.ecx);  // 002E99F7 mov edx, [ecx]
        W32(c.esp + 0x3Cu, c.eax);  // 002E99F9 mov [esp+0x3C], eax
        c.eax = R32(c.ecx + 0x4u);  // 002E99FD mov eax, [ecx+0x04]
        W32(c.esp + 0x90u, c.edx);  // 002E9A00 mov [esp+0x90], edx
        c.edx = R32(c.ecx + 0x8u);  // 002E9A07 mov edx, [ecx+0x08]
        W32(c.esp + 0x94u, c.eax);  // 002E9A0A mov [esp+0x94], eax
        c.eax = R32(c.ecx + 0xCu);  // 002E9A11 mov eax, [ecx+0x0C]
        c.ecx = R32(c.ebx);  // 002E9A14 mov ecx, [ebx]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 002E9A16 xorps xmm2, xmm0
        W32(c.esp + 0x10u, c.ecx);  // 002E9A19 mov [esp+0x10], ecx
        c.ecx = R32(c.ebx + 0xCu);  // 002E9A1D mov ecx, [ebx+0x0C]
        W32(c.esp + 0x98u, c.edx);  // 002E9A20 mov [esp+0x98], edx
        c.edx = R32(c.ebx + 0x4u);  // 002E9A27 mov edx, [ebx+0x04]
        W32(c.esp + 0x9Cu, c.eax);  // 002E9A2A mov [esp+0x9C], eax
        c.eax = R32(c.ebx + 0x8u);  // 002E9A31 mov eax, [ebx+0x08]
        W32(c.esp + 0x14u, c.edx);  // 002E9A34 mov [esp+0x14], edx
        c.edx = R32(c.edi);  // 002E9A38 mov edx, [edi]
        W32(c.esp + 0x18u, c.eax);  // 002E9A3A mov [esp+0x18], eax
        c.eax = R32(c.edi + 0x4u);  // 002E9A3E mov eax, [edi+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 002E9A41 mov [esp+0x1C], ecx
        c.ecx = R32(c.edi + 0x8u);  // 002E9A45 mov ecx, [edi+0x08]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E9A48 movaps [esp+0x20], xmm2
        { uint32_t ea = (uint32_t)(0x82E640u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E9A4D movaps xmm2, [0x0082E640]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E9A54 addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E9A57 movaps xmm2, [esp+0x90]
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E9A5F movaps [esp+0x40], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E9A64 movaps xmm0, [esp+0x10]
        W32(c.esp + 0x10u, c.edx);  // 002E9A69 mov [esp+0x10], edx
        c.edx = R32(c.edi + 0xCu);  // 002E9A6D mov edx, [edi+0x0C]
        W32(c.esp + 0x14u, c.eax);  // 002E9A70 mov [esp+0x14], eax
        c.eax = R32(c.esi);  // 002E9A74 mov eax, [esi]
        W32(c.esp + 0x18u, c.ecx);  // 002E9A76 mov [esp+0x18], ecx
        c.ecx = R32(c.esi + 0x4u);  // 002E9A7A mov ecx, [esi+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 002E9A7D mov [esp+0x1C], edx
        c.edx = R32(c.esi + 0x8u);  // 002E9A81 mov edx, [esi+0x08]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E9A84 addps xmm0, xmm2
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E9A87 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E9A8A movaps xmm1, [esp+0x10]
        W32(c.esp + 0x14u, c.ecx);  // 002E9A8F mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 002E9A93 mov [esp+0x18], edx
        c.ecx = c.esp + 0x60u;  // 002E9A97 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 002E9A9B push ecx
        c.edx = c.esp + 0x54u;  // 002E9A9C lea edx, [esp+0x54]
        Push(c, c.edx);  // 002E9AA0 push edx
        W32(c.esp + 0x18u, c.eax);  // 002E9AA1 mov [esp+0x18], eax
        c.eax = R32(c.esi + 0xCu);  // 002E9AA5 mov eax, [esi+0x0C]
        Push(c, 0x3F800000u);  // 002E9AA8 push 0x3F800000
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E9AAD addps xmm1, xmm0
        W32(c.esp + 0x28u, c.eax);  // 002E9AB0 mov [esp+0x28], eax
        Push(c, 0x0u);  // 002E9AB4 push 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E9AB6 movaps [esp+0x60], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E9ABB movaps xmm1, [esp+0x20]
        c.eax = c.esp + 0x30u;  // 002E9AC0 lea eax, [esp+0x30]
        Push(c, 0x935664u);  // 002E9AC4 push 0x935664
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E9AC9 addps xmm1, xmm0
        Push(c, c.eax);  // 002E9ACC push eax
        { uint32_t ea = (uint32_t)(c.esp + 0x78u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E9ACD movaps [esp+0x78], xmm1
        CallAt(c, 0x002E8650, 0x002E9AD7);  // 002E9AD2 call 0x002E8650
        c.ecx = R32(c.ebp + 0x8u);  // 002E9AD7 mov ecx, [ebp+0x08]
        c.esp = c.esp + 0x18u;  // 002E9ADA add esp, 0x18
        W32(c.ecx, c.eax);  // 002E9ADD mov [ecx], eax
    }
    c.esi = Pop(c);  // 002E9ADF pop esi
    c.esp = c.ebp;  // 002E9AE0 mov esp, ebp
    c.ebp = Pop(c);  // 002E9AE2 pop ebp
    return Ret(c);  // 002E9AE3 ret
}

// SV_ClipCapsuleToEntities (002E9EF0): clips a capsule trace to the entities in its box
void SV_ClipCapsuleToEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E9EF0 push ebp
    c.ebp = c.esp;  // 002E9EF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E9EF3 and esp, 0xFFFFFFF0
    c.eax = 0x1844u;  // 002E9EF6 mov eax, 0x1844
    CallAt(c, 0x001F0FB0, 0x002E9F00);  // 002E9EFB call 0x001F0FB0
    Push(c, c.ebx);  // 002E9F00 push ebx
    c.ebx = R32(c.ebp + 0x1Cu);  // 002E9F01 mov ebx, [ebp+0x1C]
    c.eax = c.ebx;  // 002E9F04 mov eax, ebx
    Push(c, c.esi);  // 002E9F06 push esi
    c.eax = c.eax & 0xFFFu;  // 002E9F07 and eax, 0xFFF
    c.ecx = 0u;  // 002E9F0C xor ecx, ecx
    c.esi = 0u;  // 002E9F0E xor esi, esi
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002E9F15 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E9F2F;  // 002E9F16 jnl 0x002E9F2F
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002E9F18 mov edi, [eax*8+0x97A96C]
    c.edx = c.ebx;  // 002E9F1F mov edx, ebx
    c.edx = c.edx >> 12u;  // 002E9F21 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002E9F2F;  // 002E9F26 jnz 0x002E9F2F
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002E9F28 mov esi, [eax*8+0x97A968]
loc_002E9F2F:
    ua = c.esi; ub = c.ecx;
    c.eax = c.esp + 0x840u;  // 002E9F31 lea eax, [esp+0x840]
    c.edx = c.esp + 0x30u;  // 002E9F38 lea edx, [esp+0x30]
    W32(c.esp + 0x1840u, c.eax);  // 002E9F3C mov [esp+0x1840], eax
    W32(c.esp + 0x1844u, c.ecx);  // 002E9F43 mov [esp+0x1844], ecx
    W32(c.esp + 0x830u, c.edx);  // 002E9F4A mov [esp+0x830], edx
    W32(c.esp + 0x834u, c.ecx);  // 002E9F51 mov [esp+0x834], ecx
    if (ua == ub) goto loc_002EA153;  // 002E9F58 jz 0x002EA153
    if (R32(c.esi + 0x450u) == c.ecx) goto loc_002EA153;  // 002E9F64 jz 0x002EA153
    if (R32(c.esi + 0x454u) == c.ecx) goto loc_002EA153;  // 002E9F70 jz 0x002EA153
    c.eax = R32(c.ebp + 0x18u);  // 002E9F76 mov eax, [ebp+0x18]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E9F79 movaps xmm2, [eax]
    c.eax = R32(c.ebp + 0x14u);  // 002E9F7C mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0xCu);  // 002E9F7F mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E9F82 movaps xmm0, [ecx]
    c.edx = c.eax;  // 002E9F85 mov edx, eax
    c.ecx = R32(c.edx);  // 002E9F87 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002E9F89 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E9F8D mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002E9F90 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E9F94 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E9F97 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002E9F9A mov [esp+0x28], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 002E9F9E mov ecx, [ebp+0x10]
    W32(c.esp + 0x2Cu, c.edx);  // 002E9FA1 mov [esp+0x2C], edx
    c.edx = R32(c.ecx);  // 002E9FA5 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002E9FA7 movaps xmm3, [esp+0x20]
    W32(c.esp + 0x10u, c.edx);  // 002E9FAC mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E9FB0 mov edx, [ecx+0x04]
    c.xmm[1] = c.xmm[0];  // 002E9FB3 movaps xmm1, xmm0
    W32(c.esp + 0x14u, c.edx);  // 002E9FB6 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E9FBA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E9FBD mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002E9FC0 maxps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 002E9FC3 minps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002E9FC6 movaps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002E9FC9 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x18u, c.edx);  // 002E9FD1 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002E9FD5 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002E9FD9 movaps xmm4, [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E9FDE shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002E9FE2 addps xmm4, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002E9FE5 mulps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E9FE8 movaps xmm0, [eax]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E9FEB subps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E9FEE movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E9FF3 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002E9FF9 movss xmm3, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002EA002 jbe 0x002EA007
        c.xmm[0] = c.xmm[3];  // 002EA004 movaps xmm0, xmm3
    }
    c.xmm[3] = X86Xmm{};  // 002EA007 xorps xmm3, xmm3
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EA00A movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EA010 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EA016 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EA01C movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA022 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002EA027 subps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 002EA02A movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83100Cu);  // 002EA02D mulss xmm3, [0x0083100C]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EA035 movss [esp+0x18], xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA03B movaps xmm3, [esi+0x440]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EA042 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EA048 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EA04E movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA054 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002EA059 addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA05C movaps xmm0, [0x0082E3C0]
    c.edi = c.esi + 0x440u;  // 002EA063 lea edi, [esi+0x440]
    c.eax = c.esi + 0x430u;  // 002EA069 lea eax, [esi+0x430]
    c.xmm[4] = c.xmm[2];  // 002EA06F movaps xmm4, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002EA072 subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA075 movaps xmm3, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002EA078 subps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002EA07B maxps xmm3, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 002EA07E cmpps xmm3, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 002EA082 movmskps edx, xmm3
    c.edx = c.edx & 0x7u;  // 002EA085 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002EA08B movaps [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002EA090 movaps [esp+0x10], xmm2
    if (ua != ub) {  // 002EA095 jz 0x002EA0F5
        SetLow8(c.edx, uint32_t(R8(0x98EEB0u)));  // 002EA097 mov dl, byte ptr [0x0098EEB0]
        c.ecx = 0x1u;  // 002EA09D mov ecx, 0x01
        if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 002EA0A4 jnz 0x002EA0C7
            c.edx = R32(0x98EEB0u);  // 002EA0A6 mov edx, [0x0098EEB0]
            LoadSS(c, 0, R32(0x83EC30u));  // 002EA0AC movss xmm0, dword ptr [0x0083EC30]
            c.edx = c.edx | c.ecx;  // 002EA0B4 or edx, ecx
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002EA0B6 shufps xmm0, xmm0, 0x00
            W32(0x98EEB0u, c.edx);  // 002EA0BA mov [0x0098EEB0], edx
            { uint32_t ea = (uint32_t)(0x98EEA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002EA0C0 movaps [0x0098EEA0], xmm0
        }
        c.ecx = R32(c.esi + 0x454u);  // 002EA0C7 mov ecx, [esi+0x454]
        { uint32_t ea = (uint32_t)(0x98EEA0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002EA0CD subps xmm1, [0x0098EEA0]
        c.edx = R32(c.esi + 0x450u);  // 002EA0D4 mov edx, [esi+0x450]
        Push(c, c.ecx);  // 002EA0DA push ecx
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002EA0DB movups [eax], xmm1
        { uint32_t ea = (uint32_t)(0x98EEA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA0DE movaps xmm0, [0x0098EEA0]
        Push(c, c.edx);  // 002EA0E5 push edx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002EA0E6 addps xmm2, xmm0
        Push(c, c.eax);  // 002EA0E9 push eax
        { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002EA0EA movups [edi], xmm2
        CallAt(c, 0x002CB0F0, 0x002EA0F2);  // 002EA0ED call 0x002CB0F0
        c.esp = c.esp + 0xCu;  // 002EA0F2 add esp, 0x0C
    }
    c.ecx = R32(c.esi + 0x450u);  // 002EA0F5 mov ecx, [esi+0x450]
    c.edi = R32(c.ebp + 0x20u);  // 002EA0FB mov edi, [ebp+0x20]
    c.eax = c.esp + 0x840u;  // 002EA0FE lea eax, [esp+0x840]
    Push(c, c.eax);  // 002EA105 push eax
    Push(c, c.ecx);  // 002EA106 push ecx
    c.ecx = R32(c.esi + 0x454u);  // 002EA107 mov ecx, [esi+0x454]
    Push(c, c.edi);  // 002EA10D push edi
    c.edx = c.esp + 0x1Cu;  // 002EA10E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002EA112 push edx
    c.eax = c.esp + 0x30u;  // 002EA113 lea eax, [esp+0x30]
    Push(c, c.eax);  // 002EA117 push eax
    c.eax = c.esp + 0x44u;  // 002EA118 lea eax, [esp+0x44]
    CallAt(c, 0x002C6630, 0x002EA121);  // 002EA11C call 0x002C6630
    c.ecx = R32(c.ebp + 0x18u);  // 002EA121 mov ecx, [ebp+0x18]
    c.edx = R32(c.ebp + 0x14u);  // 002EA124 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 002EA127 mov eax, [ebp+0x10]
    Push(c, c.edi);  // 002EA12A push edi
    Push(c, c.ebx);  // 002EA12B push ebx
    Push(c, c.ecx);  // 002EA12C push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002EA12D mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 002EA130 push edx
    c.edx = R32(c.ebp + 0x8u);  // 002EA131 mov edx, [ebp+0x08]
    Push(c, c.eax);  // 002EA134 push eax
    Push(c, c.ecx);  // 002EA135 push ecx
    Push(c, c.edx);  // 002EA136 push edx
    c.eax = c.esp + 0x60u;  // 002EA137 lea eax, [esp+0x60]
    Push(c, c.eax);  // 002EA13B push eax
    c.ecx = c.esp + 0x874u;  // 002EA13C lea ecx, [esp+0x874]
    Push(c, c.ecx);  // 002EA143 push ecx
    CallAt(c, 0x002E95B0, 0x002EA149);  // 002EA144 call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 002EA149 add esp, 0x38
    c.edi = Pop(c);  // 002EA14C pop edi
    c.esi = Pop(c);  // 002EA14D pop esi
    c.ebx = Pop(c);  // 002EA14E pop ebx
    c.esp = c.ebp;  // 002EA14F mov esp, ebp
    c.ebp = Pop(c);  // 002EA151 pop ebp
    return Ret(c);  // 002EA152 ret
loc_002EA153:
    c.edx = R32(c.ebp + 0x20u);  // 002EA153 mov edx, [ebp+0x20]
    c.eax = R32(c.ebp + 0x18u);  // 002EA156 mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 002EA159 mov ecx, [ebp+0x14]
    Push(c, c.edx);  // 002EA15C push edx
    c.edx = R32(c.ebp + 0x10u);  // 002EA15D mov edx, [ebp+0x10]
    Push(c, c.ebx);  // 002EA160 push ebx
    Push(c, c.eax);  // 002EA161 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002EA162 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 002EA165 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002EA166 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 002EA169 push edx
    c.edx = R32(0x92EFF4u);  // 002EA16A mov edx, [0x0092EFF4]
    Push(c, c.eax);  // 002EA170 push eax
    Push(c, c.ecx);  // 002EA171 push ecx
    CallAt(c, R32(c.edx + 0x130u), 0x002EA178);  // 002EA172 call [edx+0x130]
    c.esp = c.esp + 0x1Cu;  // 002EA178 add esp, 0x1C
    c.edi = Pop(c);  // 002EA17B pop edi
    c.esi = Pop(c);  // 002EA17C pop esi
    c.ebx = Pop(c);  // 002EA17D pop ebx
    c.esp = c.ebp;  // 002EA17E mov esp, ebp
    c.ebp = Pop(c);  // 002EA180 pop ebp
    return Ret(c);  // 002EA181 ret
}
}  // namespace decomp

DECOMP_FUNC(002E9840) { decomp::G_SightTrace(ctx); }
DECOMP_FUNC(002E9EF0) { decomp::SV_ClipCapsuleToEntities(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// CL_InitCGame (002F2DB0): the client game started: the map's bsp name (mapname of the server info 0x9606b8, maps/%s.bsp into 0x9616b8), the cgame VM created (VM_Create, CL_CgameSystemCalls) into 0x93f7f8 (an error if it fails), its init called (VM_Call 0), the renderer's end-registration hook [0x928510] called, and Sys_Milliseconds read again when the client state 0x934c68 is not yet active
void CL_InitCGame(X86Context& c) {
    uint32_t ua = 0;
    CallAt(c, 0x002B1CA0, 0x002F2DB5);  // 002F2DB0 call 0x002B1CA0
    c.eax = R32(0x9606B8u);  // 002F2DB5 mov eax, [0x009606B8]
    if (c.eax != 0) {  // 002F2DBC jz 0x002F2DC3
        c.ecx = c.eax + 0x6u;  // 002F2DBE lea ecx, [eax+0x06]
        goto loc_002F2DC5;  // 002F2DC1 jmp 0x002F2DC5
    }
    c.ecx = 0u;  // 002F2DC3 xor ecx, ecx
loc_002F2DC5:
    Push(c, c.esi);  // 002F2DC5 push esi
    Push(c, c.edi);  // 002F2DC6 push edi
    c.edi = 0x835230u;  // 002F2DC7 mov edi, 0x835230
    CallAt(c, 0x002B8F50, 0x002F2DD1);  // 002F2DCC call 0x002B8F50
    Push(c, c.eax);  // 002F2DD1 push eax
    Push(c, 0x835224u);  // 002F2DD2 push 0x835224
    c.esi = 0x80u;  // 002F2DD7 mov esi, 0x80
    c.edi = 0x9616B8u;  // 002F2DDC mov edi, 0x9616B8
    CallAt(c, 0x002A9460, 0x002F2DE6);  // 002F2DE1 call 0x002A9460
    Push(c, 0x2AC200u);  // 002F2DE6 push 0x2AC200
    Push(c, 0x83521Cu);  // 002F2DEB push 0x83521C
    CallAt(c, 0x002F2B80, 0x002F2DF5);  // 002F2DF0 call 0x002F2B80
    c.esp = c.esp + 0x10u;  // 002F2DF5 add esp, 0x10
    ua = c.eax;
    c.edi = Pop(c);  // 002F2DFA pop edi
    W32(0x93F7F8u, c.eax);  // 002F2DFB mov [0x0093F7F8], eax
    c.esi = Pop(c);  // 002F2E00 pop esi
    if (ua == 0) {  // 002F2E01 jnz 0x002F2E12
        Push(c, 0x835200u);  // 002F2E03 push 0x835200
        Push(c, 0x1u);  // 002F2E08 push 0x01
        CallAt(c, 0x002938F0, 0x002F2E0F);  // 002F2E0A call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F2E0F add esp, 0x08
    }
    Push(c, 0x0u);  // 002F2E12 push 0x00
    c.edx = c.eax;  // 002F2E14 mov edx, eax
    CallAt(c, 0x002A84E0, 0x002F2E1B);  // 002F2E16 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002F2E1B add esp, 0x04
    CallAt(c, 0x002B1CA0, 0x002F2E23);  // 002F2E1E call 0x002B1CA0
    CallAt(c, R32(0x928510u), 0x002F2E29);  // 002F2E23 call [0x00928510]
    c.eax = R32(0x934C68u);  // 002F2E29 mov eax, [0x00934C68]
    if (c.eax == 0) goto loc_002F2E3E;  // 002F2E30 jz 0x002F2E3E
    c.ecx = R32(c.eax + 0x20u);  // 002F2E32 mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_002F2E3E;  // 002F2E37 jnz 0x002F2E3E
    return Jump(c, 0x002B1CA0);  // 002F2E39 jmp 0x002B1CA0
loc_002F2E3E:
    return Ret(c);  // 002F2E3E ret
}
}  // namespace decomp

DECOMP_FUNC(002F2DB0) { decomp::CL_InitCGame(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SV_CheckAutosave (002CA360): whether the autosave of the map (the mapname cvar, a copy of 127 characters with / made -) exists: save/autosave/%s.svg read (FS_ReadFile, length only) into the buffer edi (128 bytes); the buffer emptied when the name has a character outside letters, digits, _ and - or the file is missing
void SV_CheckAutosave(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 002CA360 sub esp, 0x80
    Push(c, c.esi);  // 002CA366 push esi
    Push(c, c.edi);  // 002CA367 push edi
    Push(c, 0x835230u);  // 002CA368 push 0x835230
    c.edi = c.eax;  // 002CA36D mov edi, eax
    CallAt(c, 0x00299710, 0x002CA374);  // 002CA36F call 0x00299710
    c.esp = c.esp + 0x4u;  // 002CA374 add esp, 0x04
    if (c.eax == 0) {  // 002CA379 jnz 0x002CA381
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 002CA37B mov byte ptr [esp+0x08], al
        goto loc_002CA39C;  // 002CA37F jmp 0x002CA39C
    }
    c.eax = R32(c.eax + 0x4u);  // 002CA381 mov eax, [eax+0x04]
    Push(c, 0x7Fu);  // 002CA384 push 0x7F
    Push(c, c.eax);  // 002CA386 push eax
    c.ecx = c.esp + 0x10u;  // 002CA387 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002CA38B push ecx
    CallAt(c, 0x001EED80, 0x002CA391);  // 002CA38C call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002CA391 add esp, 0x0C
    W8(c.esp + 0x87u, uint8_t(0x0u));  // 002CA394 mov byte ptr [esp+0x87], 0x00
loc_002CA39C:
    c.eax = c.esp + 0x8u;  // 002CA39C lea eax, [esp+0x08]
    c.edx = c.eax + 0x1u;  // 002CA3A0 lea edx, [eax+0x01]
loc_002CA3A3:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA3A3 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CA3A5 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA3A3;  // 002CA3A8 jnz 0x002CA3A3
    c.eax = c.eax - c.edx;  // 002CA3AA sub eax, edx
    c.esi = c.eax;  // 002CA3AC mov esi, eax
    c.edx = 0u;  // 002CA3AE xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_002CA3FE;  // 002CA3B2 jle 0x002CA3FE
loc_002CA3B4:
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.edx * 1 + 0x8u)));  // 002CA3B4 mov cl, byte ptr [esp+edx*1+0x08]
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 002CA3BB jnz 0x002CA3C4
        W8(c.esp + c.edx * 1 + 0x8u, uint8_t(0x2Du));  // 002CA3BD mov byte ptr [esp+edx*1+0x08], 0x2D
        goto loc_002CA3F9;  // 002CA3C2 jmp 0x002CA3F9
    }
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002CA3C4 movsx eax, cl
    if (int32_t(c.eax) >= int32_t(0x61u)) {  // 002CA3CA jl 0x002CA3D1
        if (int32_t(c.eax) <= int32_t(0x7Au)) goto loc_002CA3EF;  // 002CA3CF jle 0x002CA3EF
    }
    if (int32_t(c.eax) >= int32_t(0x41u)) {  // 002CA3D4 jl 0x002CA3DB
        if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_002CA3EF;  // 002CA3D9 jle 0x002CA3EF
    }
    if (int32_t(c.eax) >= int32_t(0x30u)) {  // 002CA3DE jl 0x002CA3E5
        if (int32_t(c.eax) <= int32_t(0x39u)) goto loc_002CA3EF;  // 002CA3E3 jle 0x002CA3EF
    }
    if (c.eax == 0x5Fu) goto loc_002CA3EF;  // 002CA3E8 jz 0x002CA3EF
    if (c.eax != 0x2Du) goto loc_002CA3F4;  // 002CA3ED jnz 0x002CA3F4
loc_002CA3EF:
    if (c.eax != 0x20u) goto loc_002CA3F9;  // 002CA3F2 jnz 0x002CA3F9
loc_002CA3F4:
    if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002CA421;  // 002CA3F7 jnz 0x002CA421
loc_002CA3F9:
    c.edx = c.edx + 1u;  // 002CA3F9 inc edx
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_002CA3B4;  // 002CA3FC jl 0x002CA3B4
loc_002CA3FE:
    c.edx = c.esp + 0x8u;  // 002CA3FE lea edx, [esp+0x08]
    Push(c, c.edx);  // 002CA402 push edx
    Push(c, 0x832F48u);  // 002CA403 push 0x832F48
    c.esi = 0x80u;  // 002CA408 mov esi, 0x80
    CallAt(c, 0x002A9460, 0x002CA412);  // 002CA40D call 0x002A9460
    Push(c, 0x0u);  // 002CA412 push 0x00
    Push(c, c.edi);  // 002CA414 push edi
    CallAt(c, 0x002A1FD0, 0x002CA41A);  // 002CA415 call 0x002A1FD0
    c.esp = c.esp + 0x10u;  // 002CA41A add esp, 0x10
    if (int32_t(c.eax) >= 0) goto loc_002CA424;  // 002CA41F jnl 0x002CA424
loc_002CA421:
    W8(c.edi, uint8_t(0x0u));  // 002CA421 mov byte ptr [edi], 0x00
loc_002CA424:
    c.edi = Pop(c);  // 002CA424 pop edi
    c.esi = Pop(c);  // 002CA425 pop esi
    c.esp = c.esp + 0x80u;  // 002CA426 add esp, 0x80
    return Ret(c);  // 002CA42C ret
}
}  // namespace decomp

DECOMP_FUNC(002CA360) { decomp::SV_CheckAutosave(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Loc_LoadStringDir_r (002CA430): loads the localized string files of a directory, recursing
void Loc_LoadStringDir_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8Cu;  // 002CA430 sub esp, 0x8C
    Push(c, c.ebx);  // 002CA436 push ebx
    Push(c, c.ebp);  // 002CA437 push ebp
    c.ebp = R32(c.esp + 0x9Cu);  // 002CA438 mov ebp, [esp+0x9C]
    Push(c, c.esi);  // 002CA43F push esi
    Push(c, c.edi);  // 002CA440 push edi
    c.eax = c.esp + 0x10u;  // 002CA441 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002CA445 push eax
    Push(c, 0x0u);  // 002CA446 push 0x00
    Push(c, 0x82D70Cu);  // 002CA448 push 0x82D70C
    Push(c, c.ebp);  // 002CA44D push ebp
    CallAt(c, 0x0029EA80, 0x002CA453);  // 002CA44E call 0x0029EA80
    c.esi = R32(c.esp + 0xB8u);  // 002CA453 mov esi, [esp+0xB8]
    c.ebx = c.eax;  // 002CA45A mov ebx, eax
    c.eax = R32(c.esp + 0x20u);  // 002CA45C mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 002CA460 add esp, 0x10
    c.edi = 0u;  // 002CA463 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.ebx);  // 002CA467 mov [esp+0x18], ebx
    if (int32_t(ua) <= 0) goto loc_002CA4AE;  // 002CA46B jle 0x002CA4AE
    c.ecx = c.ecx;  // 002CA46D lea ecx, [ecx]
loc_002CA470:
    c.eax = R32(c.ebx + c.edi * 4);  // 002CA470 mov eax, [ebx+edi*4]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA473 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0) goto loc_002CA4A5;  // 002CA477 jz 0x002CA4A5
    if ((c.ecx & 0xFF) == 0x2Eu) goto loc_002CA4A5;  // 002CA47C jz 0x002CA4A5
    Push(c, c.eax);  // 002CA47E push eax
    Push(c, c.ebp);  // 002CA47F push ebp
    c.ecx = c.esp + 0x24u;  // 002CA480 lea ecx, [esp+0x24]
    Push(c, 0x833208u);  // 002CA484 push 0x833208
    Push(c, c.ecx);  // 002CA489 push ecx
    CallAt(c, 0x001EE901, 0x002CA48F);  // 002CA48A call 0x001EE901
    c.eax = R32(c.esp + 0xB0u);  // 002CA48F mov eax, [esp+0xB0]
    Push(c, c.esi);  // 002CA496 push esi
    c.edx = c.esp + 0x30u;  // 002CA497 lea edx, [esp+0x30]
    Push(c, c.edx);  // 002CA49B push edx
    Push(c, c.eax);  // 002CA49C push eax
    CallAt(c, 0x002CA430, 0x002CA4A2);  // 002CA49D call 0x002CA430
    c.esp = c.esp + 0x1Cu;  // 002CA4A2 add esp, 0x1C
loc_002CA4A5:
    c.eax = R32(c.esp + 0x10u);  // 002CA4A5 mov eax, [esp+0x10]
    c.edi = c.edi + 1u;  // 002CA4A9 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002CA470;  // 002CA4AC jl 0x002CA470
loc_002CA4AE:
    c.edx = R32(c.esp + 0xA0u);  // 002CA4AE mov edx, [esp+0xA0]
    c.ecx = c.esp + 0x14u;  // 002CA4B5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002CA4B9 push ecx
    Push(c, 0x0u);  // 002CA4BA push 0x00
    Push(c, c.edx);  // 002CA4BC push edx
    Push(c, c.ebp);  // 002CA4BD push ebp
    CallAt(c, 0x0029EA80, 0x002CA4C3);  // 002CA4BE call 0x0029EA80
    c.ebx = R32(c.esp + 0x24u);  // 002CA4C3 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 002CA4C7 add esp, 0x10
    c.ecx = c.eax;  // 002CA4CA mov ecx, eax
    c.edi = 0u;  // 002CA4CC xor edi, edi
    ua = c.ebx;
    W32(c.esp + 0x10u, c.ecx);  // 002CA4D0 mov [esp+0x10], ecx
    if (int32_t(ua) <= 0) goto loc_002CA52A;  // 002CA4D4 jle 0x002CA52A
loc_002CA4D6:
    c.eax = R32(c.ecx + c.edi * 4);  // 002CA4D6 mov eax, [ecx+edi*4]
    Push(c, c.eax);  // 002CA4D9 push eax
    Push(c, c.ebp);  // 002CA4DA push ebp
    c.ecx = c.esp + 0x24u;  // 002CA4DB lea ecx, [esp+0x24]
    Push(c, 0x833208u);  // 002CA4DF push 0x833208
    Push(c, c.ecx);  // 002CA4E4 push ecx
    CallAt(c, 0x001EE901, 0x002CA4EA);  // 002CA4E5 call 0x001EE901
    c.eax = c.esp + 0x2Cu;  // 002CA4EA lea eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 002CA4EE add esp, 0x10
    c.edx = c.eax + 0x1u;  // 002CA4F1 lea edx, [eax+0x01]
loc_002CA4F4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA4F4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CA4F6 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA4F4;  // 002CA4F9 jnz 0x002CA4F4
    c.eax = c.eax - c.edx;  // 002CA4FB sub eax, edx
    c.ecx = c.esp + 0x1Cu;  // 002CA4FD lea ecx, [esp+0x1C]
    c.edx = c.esi;  // 002CA501 mov edx, esi
    CallAt(c, 0x00020890, 0x002CA508);  // 002CA503 call 0x00020890
    Push(c, 0x3Bu);  // 002CA508 push 0x3B
    c.eax = 0x1u;  // 002CA50A mov eax, 0x01
    CallAt(c, 0x0001F880, 0x002CA514);  // 002CA50F call 0x0001F880
    c.edx = R32(0x929CD8u);  // 002CA514 mov edx, [0x00929CD8]
    c.ecx = R32(c.esp + 0x10u);  // 002CA51A mov ecx, [esp+0x10]
    c.edx = c.edx + 1u;  // 002CA51E inc edx
    c.edi = c.edi + 1u;  // 002CA51F inc edi
    ua = c.edi; ub = c.ebx;
    W32(0x929CD8u, c.edx);  // 002CA522 mov [0x00929CD8], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002CA4D6;  // 002CA528 jl 0x002CA4D6
loc_002CA52A:
    if (c.ecx == 0) goto loc_002CA556;  // 002CA52C jz 0x002CA556
    c.eax = R32(c.ecx);  // 002CA52E mov eax, [ecx]
    if (c.eax == 0) goto loc_002CA54D;  // 002CA532 jz 0x002CA54D
    c.esi = c.ecx;  // 002CA534 mov esi, ecx
loc_002CA536:
    Push(c, c.eax);  // 002CA536 push eax
    CallAt(c, 0x000428D0, 0x002CA53C);  // 002CA537 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 002CA53C mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 002CA53F add esi, 0x04
    c.esp = c.esp + 0x4u;  // 002CA542 add esp, 0x04
    if (c.eax != 0) goto loc_002CA536;  // 002CA547 jnz 0x002CA536
    c.ecx = R32(c.esp + 0x10u);  // 002CA549 mov ecx, [esp+0x10]
loc_002CA54D:
    Push(c, c.ecx);  // 002CA54D push ecx
    CallAt(c, 0x000428D0, 0x002CA553);  // 002CA54E call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002CA553 add esp, 0x04
loc_002CA556:
    c.edi = R32(c.esp + 0x18u);  // 002CA556 mov edi, [esp+0x18]
    if (c.edi == 0) goto loc_002CA582;  // 002CA55C jz 0x002CA582
    c.eax = R32(c.edi);  // 002CA55E mov eax, [edi]
    if (c.eax == 0) goto loc_002CA579;  // 002CA562 jz 0x002CA579
    c.esi = c.edi;  // 002CA564 mov esi, edi
loc_002CA566:
    Push(c, c.eax);  // 002CA566 push eax
    CallAt(c, 0x000428D0, 0x002CA56C);  // 002CA567 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 002CA56C mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 002CA56F add esi, 0x04
    c.esp = c.esp + 0x4u;  // 002CA572 add esp, 0x04
    if (c.eax != 0) goto loc_002CA566;  // 002CA577 jnz 0x002CA566
loc_002CA579:
    Push(c, c.edi);  // 002CA579 push edi
    CallAt(c, 0x000428D0, 0x002CA57F);  // 002CA57A call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002CA57F add esp, 0x04
loc_002CA582:
    c.edi = Pop(c);  // 002CA582 pop edi
    c.esi = Pop(c);  // 002CA583 pop esi
    c.ebp = Pop(c);  // 002CA584 pop ebp
    c.ebx = Pop(c);  // 002CA585 pop ebx
    c.esp = c.esp + 0x8Cu;  // 002CA586 add esp, 0x8C
    return Ret(c);  // 002CA58C ret
}

// Loc_LoadStrings (002E4800): loads all localizedstrings .str files
void Loc_LoadStrings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 002E4800 sub esp, 0x1C
    Push(c, c.ebx);  // 002E4803 push ebx
    Push(c, c.ebp);  // 002E4804 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 002E4805 mov ebp, [esp+0x28]
    c.ebx = 0u;  // 002E4809 xor ebx, ebx
    if (c.ebp == c.ebx) goto loc_002E4936;  // 002E480D jz 0x002E4936
    if (uint32_t(R8(c.ebp)) == 0x0u) goto loc_002E4936;  // 002E4817 jz 0x002E4936
    Push(c, c.esi);  // 002E481D push esi
    Push(c, c.edi);  // 002E481E push edi
    CallAt(c, 0x002CA5E0, 0x002E4824);  // 002E481F call 0x002CA5E0
    Push(c, c.ebx);  // 002E4824 push ebx
    Push(c, 0x82DFEBu);  // 002E4825 push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 002E482A lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0xFu);  // 002E482E mov dword ptr [esp+0x30], 0x0F
    W32(c.esp + 0x2Cu, c.ebx);  // 002E4836 mov [esp+0x2C], ebx
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 002E483A mov byte ptr [esp+0x1C], bl
    W32(0x929CD8u, c.ebx);  // 002E483E mov [0x00929CD8], ebx
    CallAt(c, 0x00015920, 0x002E4849);  // 002E4844 call 0x00015920
    c.eax = c.esp + 0x10u;  // 002E4849 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002E484D push eax
    Push(c, 0x833210u);  // 002E484E push 0x833210
    Push(c, 0x833200u);  // 002E4853 push 0x833200
    CallAt(c, 0x002CA430, 0x002E485D);  // 002E4858 call 0x002CA430
    c.esp = c.esp + 0xCu;  // 002E485D add esp, 0x0C
    c.esi = c.esp + 0x10u;  // 002E4860 lea esi, [esp+0x10]
    CallAt(c, 0x002B86B0, 0x002E4869);  // 002E4864 call 0x002B86B0
    c.edi = c.eax;  // 002E4869 mov edi, eax
    if (c.edi == 0) goto loc_002E4920;  // 002E486D jz 0x002E4920
loc_002E4873:
    if (c.ebx != 0) goto loc_002E4920;  // 002E4875 jnz 0x002E4920
    c.edx = 0x98B2A0u;  // 002E487B mov edx, 0x98B2A0
    c.eax = c.edi;  // 002E4880 mov eax, edi
    c.edx = c.edx - c.edi;  // 002E4882 sub edx, edi
loc_002E4884:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002E4884 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002E4886 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002E4889 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002E4884;  // 002E488C jnz 0x002E4884
    Push(c, 0x5Cu);  // 002E488E push 0x5C
    Push(c, 0x98B2A0u);  // 002E4890 push 0x98B2A0
    CallAt(c, 0x001EFD40, 0x002E489A);  // 002E4895 call 0x001EFD40
    Push(c, 0x2Fu);  // 002E489A push 0x2F
    Push(c, 0x98B2A0u);  // 002E489C push 0x98B2A0
    c.esi = c.eax;  // 002E48A1 mov esi, eax
    CallAt(c, 0x001EFD40, 0x002E48A8);  // 002E48A3 call 0x001EFD40
    c.esp = c.esp + 0x10u;  // 002E48A8 add esp, 0x10
    if (c.esi > c.eax) c.eax = c.esi;  // 002E48AB cmp esi, eax; 002E48AD cmovnbe eax, esi
    if (c.eax != 0) {  // 002E48B2 jz 0x002E48B7
        W8(c.eax, uint8_t(0x0u));  // 002E48B4 mov byte ptr [eax], 0x00
    }
    SetLow8(c.ecx, uint32_t(R8(0x98B2A0u)));  // 002E48B7 mov cl, byte ptr [0x0098B2A0]
    ua = (c.ecx & 0xFF);
    c.edx = 0x98B2A0u;  // 002E48BF mov edx, 0x98B2A0
    c.eax = c.edx;  // 002E48C4 mov eax, edx
    if (ua == 0) goto loc_002E48DD;  // 002E48C6 jz 0x002E48DD
loc_002E48C8:
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 002E48CB jz 0x002E48D2
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002E48D5;  // 002E48D0 jnz 0x002E48D5
    }
    c.eax = c.edx + 0x1u;  // 002E48D2 lea eax, [edx+0x01]
loc_002E48D5:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002E48D5 mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002E48D8 inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_002E48C8;  // 002E48DB jnz 0x002E48C8
loc_002E48DD:
    c.edx = 0x98B1A0u;  // 002E48DD mov edx, 0x98B1A0
    c.edx = c.edx - c.eax;  // 002E48E2 sub edx, eax
loc_002E48E4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002E48E4 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002E48E6 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002E48E9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002E48E4;  // 002E48EC jnz 0x002E48E4
    Push(c, 0x98B1A0u);  // 002E48EE push 0x98B1A0
    Push(c, c.ebp);  // 002E48F3 push ebp
    CallAt(c, 0x001F1443, 0x002E48F9);  // 002E48F4 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002E48F9 add esp, 0x08
    if (c.eax == 0) {  // 002E48FE jnz 0x002E490D
        c.ebx = R32(c.esp + 0x34u);  // 002E4900 mov ebx, [esp+0x34]
        c.eax = c.edi;  // 002E4904 mov eax, edi
        CallAt(c, 0x002E0440, 0x002E490B);  // 002E4906 call 0x002E0440
        c.ebx = c.eax;  // 002E490B mov ebx, eax
    }
    c.esi = c.esp + 0x10u;  // 002E490D lea esi, [esp+0x10]
    CallAt(c, 0x002B86B0, 0x002E4916);  // 002E4911 call 0x002B86B0
    c.edi = c.eax;  // 002E4916 mov edi, eax
    if (c.edi != 0) goto loc_002E4873;  // 002E491A jnz 0x002E4873
loc_002E4920:
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.edi = Pop(c);  // 002E4925 pop edi
    c.esi = Pop(c);  // 002E4926 pop esi
    if (ua < ub) goto loc_002E4936;  // 002E4927 jb 0x002E4936
    c.ecx = R32(c.esp + 0xCu);  // 002E4929 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002E492D push ecx
    CallAt(c, 0x000428D0, 0x002E4933);  // 002E492E call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002E4933 add esp, 0x04
loc_002E4936:
    c.ebp = Pop(c);  // 002E4936 pop ebp
    c.eax = c.ebx;  // 002E4937 mov eax, ebx
    c.ebx = Pop(c);  // 002E4939 pop ebx
    c.esp = c.esp + 0x1Cu;  // 002E493A add esp, 0x1C
    return Ret(c);  // 002E493D ret
}

// SV_MapRestart (002F2F50): restarts the current map
void SV_MapRestart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 002F2F50 sub esp, 0x14
    Push(c, c.ebx);  // 002F2F53 push ebx
    Push(c, c.ebp);  // 002F2F54 push ebp
    Push(c, c.esi);  // 002F2F55 push esi
    Push(c, c.edi);  // 002F2F56 push edi
    Push(c, 0x988520u);  // 002F2F57 push 0x988520
    CallAt(c, 0x00249010, 0x002F2F61);  // 002F2F5C call 0x00249010
    c.ecx = R32(0x947710u);  // 002F2F61 mov ecx, [0x00947710]
    c.edx = R32(0x964CD8u);  // 002F2F67 mov edx, [0x00964CD8]
    c.eax = 0u;  // 002F2F6D xor eax, eax
    ua = c.ecx; ub = c.edx;
    W8(0x93EF68u, uint8_t(0x0u));  // 002F2F71 mov byte ptr [0x0093EF68], 0x00
    W32(0x929C00u, c.eax);  // 002F2F78 mov [0x00929C00], eax
    if (ua == ub) goto loc_002F312B;  // 002F2F7D jz 0x002F312B
    c.edx = R32(0x93FCF0u);  // 002F2F83 mov edx, [0x0093FCF0]
    if (R32(c.edx + 0x20u) == c.eax) goto loc_002F312B;  // 002F2F8C jz 0x002F312B
    Push(c, 0x1u);  // 002F2F92 push 0x01
    Push(c, 0x82E058u);  // 002F2F94 push 0x82E058
    Push(c, 0x82CA00u);  // 002F2F99 push 0x82CA00
    W32(0x92F548u, c.eax);  // 002F2F9E mov [0x0092F548], eax
    W32(0x964CD4u, 0x1u);  // 002F2FA3 mov dword ptr [0x00964CD4], 0x01
    CallAt(c, 0x0029C030, 0x002F2FB2);  // 002F2FAD call 0x0029C030
    Push(c, 0x1u);  // 002F2FB2 push 0x01
    CallAt(c, 0x002C4F50, 0x002F2FB9);  // 002F2FB4 call 0x002C4F50
    c.esp = c.esp + 0x10u;  // 002F2FB9 add esp, 0x10
    if (c.eax != 0) {  // 002F2FBE jz 0x002F2FCA
        c.eax = 0u;  // 002F2FC0 xor eax, eax
        c.edi = Pop(c);  // 002F2FC2 pop edi
        c.esi = Pop(c);  // 002F2FC3 pop esi
        c.ebp = Pop(c);  // 002F2FC4 pop ebp
        c.ebx = Pop(c);  // 002F2FC5 pop ebx
        c.esp = c.esp + 0x14u;  // 002F2FC6 add esp, 0x14
        return Ret(c);  // 002F2FC9 ret
    }
    CallAt(c, 0x002CD020, 0x002F2FCF);  // 002F2FCA call 0x002CD020
    c.eax = R32(0x964CD8u);  // 002F2FCF mov eax, [0x00964CD8]
    W32(0x964CDCu, c.eax);  // 002F2FD4 mov [0x00964CDC], eax
    c.eax = R32(0x947710u);  // 002F2FD9 mov eax, [0x00947710]
    Push(c, c.eax);  // 002F2FDE push eax
    Push(c, 0x82DED4u);  // 002F2FDF push 0x82DED4
    W32(0x964CD8u, c.eax);  // 002F2FE4 mov [0x00964CD8], eax
    CallAt(c, 0x002A93D0, 0x002F2FEE);  // 002F2FE9 call 0x002A93D0
    Push(c, 0x1u);  // 002F2FEE push 0x01
    Push(c, c.eax);  // 002F2FF0 push eax
    Push(c, 0x8340DCu);  // 002F2FF1 push 0x8340DC
    CallAt(c, 0x0029C030, 0x002F2FFB);  // 002F2FF6 call 0x0029C030
    c.esi = R32(0x927E8Cu);  // 002F2FFB mov esi, [0x00927E8C]
    CallAt(c, 0x002AF4F0, 0x002F3006);  // 002F3001 call 0x002AF4F0
    CallAt(c, 0x002C0CE0, 0x002F300B);  // 002F3006 call 0x002C0CE0
    c.esi = 0u;  // 002F300B xor esi, esi
    c.ebx = 0x2u;  // 002F300D mov ebx, 0x02
    c.ecx = c.esp;  // 002F3012 mov ecx, esp
    W32(c.ecx, c.ebx);  // 002F3014 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.esi);  // 002F3016 mov [ecx+0x04], esi
    c.edi = c.esi;  // 002F3019 mov edi, esi
    W32(c.ecx + 0x8u, c.edi);  // 002F301B mov [ecx+0x08], edi
    c.ebp = c.esi;  // 002F301E mov ebp, esi
    W32(c.ecx + 0xCu, c.ebp);  // 002F3020 mov [ecx+0x0C], ebp
    W32(c.esp + 0x24u, c.esi);  // 002F3023 mov [esp+0x24], esi
    W32(c.ecx + 0x10u, c.esi);  // 002F3027 mov [ecx+0x10], esi
    CallAt(c, 0x002E03A0, 0x002F302F);  // 002F302A call 0x002E03A0
    c.edx = c.esp;  // 002F302F mov edx, esp
    W32(c.edx, c.ebx);  // 002F3031 mov [edx], ebx
    W32(c.edx + 0x4u, c.esi);  // 002F3033 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.edi);  // 002F3036 mov [edx+0x08], edi
    W32(c.edx + 0xCu, c.ebp);  // 002F3039 mov [edx+0x0C], ebp
    W32(c.edx + 0x10u, c.esi);  // 002F303C mov [edx+0x10], esi
    CallAt(c, 0x002C1B80, 0x002F3044);  // 002F303F call 0x002C1B80
    W32(0x92F094u, c.esi);  // 002F3044 mov [0x0092F094], esi
    c.esi = R32(c.esp + 0x3Cu);  // 002F304A mov esi, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 002F304E add esp, 0x14
    if (c.esi == 0) {  // 002F3053 jnz 0x002F3069
        Push(c, 0x1u);  // 002F3055 push 0x01
        Push(c, 0x82E058u);  // 002F3057 push 0x82E058
        Push(c, 0x82BC68u);  // 002F305C push 0x82BC68
        CallAt(c, 0x0029C030, 0x002F3066);  // 002F3061 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F3066 add esp, 0x0C
    }
    c.edi = R32(0x95F4F4u);  // 002F3069 mov edi, [0x0095F4F4]
    c.ebx = c.edi;  // 002F306F mov ebx, edi
    CallAt(c, 0x002B99F0, 0x002F3076);  // 002F3071 call 0x002B99F0
    CallAt(c, 0x002C5FF0, 0x002F307B);  // 002F3076 call 0x002C5FF0
    c.eax = R32(0x95BF0Cu);  // 002F307B mov eax, [0x0095BF0C]
    if (c.eax != 0) {  // 002F3082 jz 0x002F308B
        c.ecx = c.ebx;  // 002F3084 mov ecx, ebx
        CallAt(c, 0x002B9870, 0x002F308B);  // 002F3086 call 0x002B9870
    }
    c.edi = R32(0x927E8Cu);  // 002F308B mov edi, [0x00927E8C]
    Push(c, c.esi);  // 002F3091 push esi
    Push(c, 0x1u);  // 002F3092 push 0x01
    W8(0x986015u, uint8_t(0x1u));  // 002F3094 mov byte ptr [0x00986015], 0x01
    W8(0x986016u, uint8_t(0x1u));  // 002F309B mov byte ptr [0x00986016], 0x01
    CallAt(c, 0x002F2E70, 0x002F30A7);  // 002F30A2 call 0x002F2E70
    c.esp = c.esp + 0x8u;  // 002F30A7 add esp, 0x08
    CallAt(c, 0x002AC450, 0x002F30AF);  // 002F30AA call 0x002AC450
    c.ecx = c.esi;  // 002F30AF mov ecx, esi
    CallAt(c, 0x002A86E0, 0x002F30B6);  // 002F30B1 call 0x002A86E0
    c.eax = R32(0x927E8Cu);  // 002F30B6 mov eax, [0x00927E8C]
    if (c.eax != 0) {  // 002F30BD jz 0x002F30E4
        c.edx = R32(0x95F50Cu);  // 002F30BF mov edx, [0x0095F50C]
        Push(c, 0x15u);  // 002F30C5 push 0x15
        CallAt(c, 0x002A84E0, 0x002F30CC);  // 002F30C7 call 0x002A84E0
        c.ebx = R32(0x927E8Cu);  // 002F30CC mov ebx, [0x00927E8C]
        c.esp = c.esp + 0x4u;  // 002F30D2 add esp, 0x04
        CallAt(c, 0x002E4750, 0x002F30DA);  // 002F30D5 call 0x002E4750
        W32(0x92F548u, 0x0u);  // 002F30DA mov dword ptr [0x0092F548], 0x00
    }
    c.eax = R32(c.edi + 0x6B4u);  // 002F30E4 mov eax, [edi+0x6B4]
    Push(c, 0x964CE0u);  // 002F30EA push 0x964CE0
    W32(c.edi + 0x2Cu, c.eax);  // 002F30EF mov [edi+0x2C], eax
    CallAt(c, 0x002D55D0, 0x002F30F7);  // 002F30F2 call 0x002D55D0
    c.eax = R32(0x92F094u);  // 002F30F7 mov eax, [0x0092F094]
    Push(c, 0x1u);  // 002F30FC push 0x01
    Push(c, 0x82E098u);  // 002F30FE push 0x82E098
    c.esi = 0x2u;  // 002F3103 mov esi, 0x02
    Push(c, 0x82CA00u);  // 002F3108 push 0x82CA00
    W32(0x92BDF0u, c.esi);  // 002F310D mov [0x0092BDF0], esi
    W32(0x9606B0u, c.eax);  // 002F3113 mov [0x009606B0], eax
    W32(0x9606B4u, c.eax);  // 002F3118 mov [0x009606B4], eax
    CallAt(c, 0x0029C030, 0x002F3122);  // 002F311D call 0x0029C030
    c.esp = c.esp + 0x10u;  // 002F3122 add esp, 0x10
    W32(0x964CD4u, c.esi);  // 002F3125 mov [0x00964CD4], esi
loc_002F312B:
    c.edi = Pop(c);  // 002F312B pop edi
    c.esi = Pop(c);  // 002F312C pop esi
    c.ebp = Pop(c);  // 002F312D pop ebp
    c.eax = 0x1u;  // 002F312E mov eax, 0x01
    c.ebx = Pop(c);  // 002F3133 pop ebx
    c.esp = c.esp + 0x14u;  // 002F3134 add esp, 0x14
    return Ret(c);  // 002F3137 ret
}
}  // namespace decomp

DECOMP_FUNC(002CA430) { decomp::Loc_LoadStringDir_r(ctx); }
DECOMP_FUNC(002E4800) { decomp::Loc_LoadStrings(ctx); }
DECOMP_FUNC(002F2F50) { decomp::SV_MapRestart(ctx); }
