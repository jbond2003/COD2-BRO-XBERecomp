// renderer / tr_main: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <utility>

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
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

// R_InitDebugMeshes (0023B360): (out in ESI): out[3] = a new cdDebug material (Z_Malloc), out[0..2] = the meshes
// "dbgsphr", "dbgcyl", "dbghemi".
void R_InitDebugMeshes(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, 0x18u);
    CallAt(c, 0x00042C10, 0x0023B36A);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        c.ecx = c.eax;
        CallAt(c, 0x00046870, 0x0023B378);
        goto loc_0023B37C;
    }
    c.eax = 0u;
loc_0023B37C:
    Push(c, 0x1u);
    Push(c, 0x83C5E8u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi + 0xCu, c.eax);
    CallAt(c, 0x00011060, 0x0023B38F);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B395);
    c.esp = c.esp + 0x8u;
    Push(c, 0x1u);
    Push(c, 0x83C5E0u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi, c.eax);
    CallAt(c, 0x00011060, 0x0023B3AA);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B3B0);
    c.esp = c.esp + 0x8u;
    Push(c, 0x1u);
    Push(c, 0x83C5D8u);
    c.ecx = c.esp + 0x8u;
    W32(c.esi + 0x4u, c.eax);
    CallAt(c, 0x00011060, 0x0023B3C6);
    Push(c, c.eax);
    CallAt(c, 0x00067450, 0x0023B3CC);
    W32(c.esi + 0x8u, c.eax);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0023B360) { decomp::R_InitDebugMeshes(ctx); }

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

// R_GetWorldField58 (002AB320): +0x58 of 0x95F6B8
void R_GetWorldField58(X86Context& c) {
    c.eax = R32(0x95F6B8u);
    c.eax = R32(c.eax + 0x58u);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB320) { decomp::R_GetWorldField58(ctx); }

// ---- from g_ents_small.cpp ----
// Small game entity and renderer command helpers: trigger touch and use callbacks passed on, damage forwarded to an
// owner, artillery and hurt thinks, turret idle and use checks, anim tree handles, string table and screenshot
// commands, fog values set by script, and a few renderer entry points passed on.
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

// RE_RegisterModel (out, name, flags): 0x241f40 (eax the name) with the model list (0x95f6ac), out and flags; eax
// out
void RE_RegisterModel(X86Context& c) {
    c.eax = R32(c.esp + 0x0C);
    c.ecx = R32(0x0095F6AC);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10);
    Push(c, c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00241F40, 0x00243FCB);
    c.eax = c.esi;
    c.esi = Pop(c);
    Ret(c);
}
}  // namespace
}  // namespace
// RE_EndFrame: nglEndFrame (0x64ec0), then on into 0x234cf0
DECOMP_FUNC(00235FE0) {
    decomp::CallAt(ctx, 0x00064EC0, 0x00235FE5);
    decomp::Jump(ctx, 0x00234CF0);
}
// ResourceManager_ClearSlot (ecx manager, slot; ret 4): the slot's entry (+4) cleared
DECOMP_FUNC(002368B0) {
    ctx.eax = decomp::R32(ctx.esp + 4);
    decomp::W32(ctx.ecx + ctx.eax * 4 + 4, 0);
    decomp::Ret(ctx, 4);
}
DECOMP_FUNC(00243FB0) { decomp::RE_RegisterModel(ctx); }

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

// R_UnlinkEntityFromCells (00236D30): an entity's cell links unlinked and freed
void R_UnlinkEntityFromCells(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F6B8u);
    if (c.ecx == 0) goto loc_00236DB2;
    c.eax = R32(c.ecx + 0x18u);
    Push(c, c.ebp);
    c.ebp = 0u;
    if (int32_t(c.eax) == 0) goto loc_00236DB1;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
loc_00236D47:
    ua = c.ebp; ub = R32(c.ecx + 0x18u);
    c.eax = c.ebp;
    if (ua >= ub) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x1Cu);
    c.edi = c.eax + c.eax * 4;
    c.edi = c.edi << 4u;
    c.esi = R32(c.edi + c.edx * 1 + 0x34u);
    c.edi = c.edi + c.edx;
    c.ebx = 0u;
    if (c.esi == 0) goto loc_00236DA6;
loc_00236D65:
    c.ecx = R32(c.esi);
    c.edx = R32(c.esp + 0x14u);
    c.eax = 0u;
    if (R32(c.ecx + 0xE0u) == c.edx) {
        ua = c.ebx;
        c.eax = c.esi;
        if (ua != 0) {
            c.ecx = R32(c.esi + 0x4u);
            W32(c.ebx + 0x4u, c.ecx);
            goto loc_00236D8D;
        }
        c.edx = R32(c.esi + 0x4u);
        W32(c.edi + 0x34u, c.edx);
        goto loc_00236D8D;
    }
    c.ebx = c.esi;
loc_00236D8D:
    c.ecx = R32(0x95F6D4u);
    c.esi = R32(c.esi + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00044910, 0x00236D9C);
    if (c.esi != 0) goto loc_00236D65;
    c.ecx = R32(0x95F6B8u);
loc_00236DA6:
    c.eax = R32(c.ecx + 0x18u);
    c.ebp = c.ebp + 1u;
    if (c.ebp < c.eax) goto loc_00236D47;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_00236DB1:
    c.ebp = Pop(c);
loc_00236DB2:
    return Ret(c);
}

// R_VisitCell_r (00245930): a cell visited: its models and surfaces added, its portals culled and the cells through
// them visited (in: ECX)
void R_VisitCell_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x18u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x14u);
    Push(c, c.edi);
    Push(c, c.ebx);
    Push(c, c.ebp);
    CallAt(c, 0x0023FEE0, 0x00245948);
    c.esp = c.esp + 0x8u;
    c.eax = c.esi;
    CallAt(c, 0x00243FD0, 0x00245952);
    c.edi = R32(c.esi + 0x20u);
    c.esi = R32(c.esi + 0x24u);
    if (c.esi == 0) goto loc_00245A0C;
    W32(c.esp + 0x18u, c.esi);
loc_00245964:
    c.eax = R32(c.edi + 0x20u);
    if (c.eax != 0) goto loc_002459FA;
    LoadSS(c, 0, R32(c.edi + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E248u);
    LoadSS(c, 1, R32(c.edi + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E244u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.edi));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E240u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.edi + 0xCu)) goto loc_002459FA;
    c.ecx = c.ebx;
    c.edx = c.ebp;
    c.eax = c.edi;
    CallAt(c, 0x00235E30, 0x002459AE);
    if (c.eax != 0) goto loc_002459FA;
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = c.esp + 0x18u;
    c.ecx = c.ebp;
    c.edx = c.edi;
    CallAt(c, 0x0023CB30, 0x002459C5);
    c.esi = c.eax;
    c.eax = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_002459FA;
    c.ecx = R32(c.esp + 0x28u);
    c.edx = R32(c.edi + 0x14u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.edx);
    W32(c.edi + 0x20u, 0x1u);
    CallAt(c, 0x00245930, 0x002459EA);
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x002459F0);
    c.esp = c.esp + 0x18u;
    W32(c.edi + 0x20u, 0x0u);
loc_002459FA:
    c.eax = R32(c.esp + 0x18u);
    c.edi = c.edi + 0x24u;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);
    if (ua != 0) goto loc_00245964;
loc_00245A0C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00236D30) { decomp::R_UnlinkEntityFromCells(ctx); }
DECOMP_FUNC(00245930) { decomp::R_VisitCell_r(ctx); }

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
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

// RE_EmptyStub_236550 (00236550): an empty renderer function (ret 4)
void RE_EmptyStub_236550(X86Context& c) {
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00236550) { decomp::RE_EmptyStub_236550(ctx); }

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

// R_CreateDefaultLightSet (00234980): a light set created with the ambient colour 0.4, 0.4, 0.4
void R_CreateDefaultLightSet(X86Context& c) {
    Push(c, c.esi);
    CallAt(c, 0x0006F7C0, 0x00234986);
    Push(c, 0x3ECCCCCDu);
    Push(c, 0x3ECCCCCDu);
    Push(c, 0x3ECCCCCDu);
    c.esi = c.eax;
    CallAt(c, 0x0006F8D0, 0x0023499C);
    c.esp = c.esp + 0xCu;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// R_IsNotLoadingFrame (002349B0): 0 when both 0x95F6E4 and 0x988810 are set, else 1 (in al)
void R_IsNotLoadingFrame(X86Context& c) {
    c.eax = R32(0x95F6E4u);
    if (c.eax == 0) goto loc_002349C5;
    c.eax = R32(0x988810u);
    if (c.eax == 0) goto loc_002349C5;
    SetLow8(c.eax, 0u);
    return Ret(c);
loc_002349C5:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// R_FreeLoadingTexture (00234D70): the texture at 0x95F6C8 freed (nglFreeTexture) and the slot cleared
void R_FreeLoadingTexture(X86Context& c) {
    c.eax = R32(0x95F6C8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x0006ECE0, 0x00234D7F);
        c.esp = c.esp + 0x4u;
        W32(0x95F6C8u, 0x0u);
    }
    return Ret(c);
}

// R_TransformPoint (00235730): the point at eax through the 3x4 matrix at 0x95E568, into ecx (in: EAX, ECX)
void R_TransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E568u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E56Cu);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E570u);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_RotateVector (002357F0): the vector at eax through the 3x3 part of the matrix at 0x95E568, into ecx (in: EAX,
// ECX)
void R_RotateVector(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_IsCurrentFrame (00235A70): 1 when the object's frame stamp (+0xFC) is the current frame (0x985414), else 0 (in:
// ECX)
void R_IsCurrentFrame(X86Context& c) {
    c.edx = R32(c.ecx + 0xFCu);
    c.ecx = R32(0x985414u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx == c.ecx) ? 1u : 0u);
    return Ret(c);
}

// R_StampCurrentFrame (00235A90): the object's frame stamp (+0xFC) set to the current frame (0x985414) (in: ECX)
void R_StampCurrentFrame(X86Context& c) {
    c.eax = R32(0x985414u);
    W32(c.ecx + 0xFCu, c.eax);
    return Ret(c);
}

// R_GetLightRecord (00236270): the 64-byte record eax in the list at +0x20 (past its 0x30-byte header) (in: ECX,
// EAX)
void R_GetLightRecord(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.eax << 6u;
    c.eax = c.eax + c.edx * 1 + 0x30u;
    return Ret(c);
}

// R_InverseTransformPoint (00236280): the point at edx less the matrix origin (eax+0x30) through the transposed 3x3
// matrix at eax, into ecx (in: EDX, EAX, ECX)
void R_InverseTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x34u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x38u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x30u);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    LoadSS(c, 4, R32(c.eax + 0x14u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x28u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x24u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// R_TransformPointByMatrix (00236320): the point at ecx through the 4x3 matrix at eax (rows +0, +0x10, +0x20, origin
// +0x30), into edx (in: EAX, ECX, EDX)
void R_TransformPointByMatrix(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x30u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x34u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x38u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetSlot38 (00236460): the word in slot ecx (+0x38) of the table at edx, stored at eax (in: ECX, EDX, EAX)
void R_GetSlot38(X86Context& c) {
    c.ecx = R32(c.edx + c.ecx * 4 + 0x38u);
    W32(c.eax, c.ecx);
    return Ret(c);
}

// R_HasList20 (00236480): 1 when +0x20 of ecx is set, else 0 (in: ECX)
void R_HasList20(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
    return Ret(c);
}

// R_HasList20B (00236490): 1 when +0x20 of ecx is set, else 0 (a second copy) (in: ECX)
void R_HasList20B(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);
    c.eax = 0u;
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
    return Ret(c);
}

// R_GetRecordOffset (002364A0): the byte at +0x2F times 64, plus 0x30 (in: EAX)
void R_GetRecordOffset(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));
    c.eax = c.eax << 6u;
    c.eax = c.eax + 0x30u;
    return Ret(c);
}

// R_GetMappedRecord (002364B0): the 64-byte record of mapped index edx (byte +0x60) in the list at +0x20; 0 when
// there is no list (in: ECX, EDX)
void R_GetMappedRecord(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);
    if (c.eax == 0) {
        return Ret(c);
    }
    c.ecx = uint32_t(R8(c.ecx + c.edx * 1 + 0x60u));
    c.ecx = c.ecx << 6u;
    c.eax = c.ecx + c.eax * 1 + 0x30u;
    return Ret(c);
}

// R_AddToList32 (002367F0): edx added to the list of up to 32 words at +0x14 (count +0x10) unless it is full (in:
// EAX, EDX)
void R_AddToList32(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);
    if (int32_t(c.ecx) < int32_t(0x20u)) {
        W32(c.eax + c.ecx * 4 + 0x14u, c.edx);
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) + 1u);
    }
    return Ret(c);
}

// R_SetAmbientBlue (00236860): the ambient colour set to 0, 0, 1.0
void R_SetAmbientBlue(X86Context& c) {
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x0006F8D0, 0x0023686E);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// R_GetLightSet (00236880): slot eax (+4) of the table at ecx; 0 for -1; when the slot is empty the ambient colour
// is set to 0, 0, 1.0 (and 0 returned) (in: EAX, ECX)
void R_GetLightSet(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    if (c.esi == 0) {
        Push(c, 0x3F800000u);
        Push(c, c.esi);
        Push(c, c.esi);
        CallAt(c, 0x0006F8D0, 0x0023689D);
        c.esp = c.esp + 0xCu;
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// R_RelocateLightSet (002368C0): the four offsets (+0, +8, +0x10, +0x18) of the block at eax made pointers, and the
// block stored in slot (second argument) of the table (first argument) (ret 8) (in: EAX)
void R_RelocateLightSet(X86Context& c) {
    c.edx = R32(c.eax);
    c.ecx = R32(c.eax + 0x8u);
    c.edx = c.edx + c.eax;
    c.ecx = c.ecx + c.eax;
    W32(c.eax, c.edx);
    c.edx = R32(c.eax + 0x10u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.eax + 0x18u);
    c.edx = c.edx + c.eax;
    c.ecx = c.ecx + c.eax;
    W32(c.eax + 0x10u, c.edx);
    c.edx = R32(c.esp + 0x8u);
    W32(c.eax + 0x18u, c.ecx);
    c.ecx = R32(c.esp + 0x4u);
    W32(c.ecx + c.edx * 4 + 0x4u, c.eax);
    return Ret(c, 0x8);
}

// R_GetFogStart (002368F0): the fog start (0x95F69C) and its scale (0x8DB108) into eax and ecx (in: EAX, ECX)
void R_GetFogStart(X86Context& c) {
    LoadSS(c, 0, R32(0x95F69Cu));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB108u));
    W32(c.ecx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogEnd (00236910): the fog end (0x95F698) and the far value (0x8DB104) into eax and ecx (in: EAX, ECX)
void R_GetFogEnd(X86Context& c) {
    LoadSS(c, 0, R32(0x95F698u));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB104u));
    W32(c.ecx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogColorBytes (00236930): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) times 255, truncated, into ecx and
// the two pointer arguments (in: ECX)
void R_GetFogColorBytes(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB8Cu));
    LoadSS(c, 1, R32(0x8DB10Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x8DB110u));
    W32(c.ecx, c.eax);
    c.eax = R32(c.esp + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x8DB114u));
    W32(c.eax, c.edx);
    c.edx = R32(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    W32(c.edx, c.ecx);
    return Ret(c);
}

// R_GetFogColor (00236980): the fog colour (0x8DB10C, 0x8DB110, 0x8DB114) into eax, ecx and edx (in: EAX, ECX, EDX)
void R_GetFogColor(X86Context& c) {
    LoadSS(c, 0, R32(0x8DB10Cu));
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB110u));
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x8DB114u));
    W32(c.edx, c.xmm[0].u[0]);
    return Ret(c);
}

// R_GetFogMode (002369B0): the word at 0x8DB100 stored at ecx (in: ECX)
void R_GetFogMode(X86Context& c) {
    c.eax = R32(0x8DB100u);
    W32(c.ecx, c.eax);
    return Ret(c);
}

// R_SetFogStart (00236A50): the fog start (0x95F69C) from xmm0 and its scale (0x8DB108) from the argument (in: XMM0)
void R_SetFogStart(X86Context& c) {
    W32(0x95F69Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x8DB108u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_LinkFreeNode (00236E10): the node (eax less 0x80) cleared and appended to the second list (+0x18) of the list
// head 0x8DB128, its count +0x10 raised (in: EAX)
void R_LinkFreeNode(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    c.ecx = 0u;
    W8(c.eax + 0xECu, uint8_t((c.ecx & 0xFF)));
    W32(c.eax + 0xF0u, c.ecx);
    c.ecx = R32(0x8DB128u);
    c.edx = c.ecx + 0x18u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0x1Cu);
    W32(c.eax + 0x4u, c.edx);
    W32(c.edx, c.eax);
    W32(c.ecx + 0x1Cu, c.eax);
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + 1u);
    return Ret(c);
}

// R_LinkUsedNode (00236E40): the node (eax less 0x80) given ecx and appended to the first list (+8) of the list head
// 0x8DB128, its count +0 raised (in: EAX, ECX)
void R_LinkUsedNode(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    W32(c.eax + 0xF0u, c.ecx);
    c.ecx = R32(0x8DB128u);
    W8(c.eax + 0xECu, uint8_t(0x0u));
    c.edx = c.ecx + 0x8u;
    W32(c.eax, c.edx);
    c.edx = R32(c.ecx + 0xCu);
    W32(c.eax + 0x4u, c.edx);
    W32(c.edx, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx, R32(c.ecx) + 1u);
    return Ret(c);
}

// R_ScreenshotNameJpg (00237420): "screenshots/shot%04i.jpg" for 0 to 9999, else shot9999, into the buffer at edi
// (128 bytes) (in: EAX, ECX)
void R_ScreenshotNameJpg(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_00237445;
    if (int32_t(c.eax) > int32_t(0x270Fu)) goto loc_00237445;
    Push(c, c.eax);
    Push(c, 0x83C3E0u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x0023743F);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00237445:
    Push(c, 0x83C3FCu);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x00237454);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_ScreenshotNameTga (00237460): "screenshots/shot%04i.tga" for 0 to 9999, else shot9999, into the buffer at edi
// (128 bytes) (in: EAX, ECX)
void R_ScreenshotNameTga(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_00237485;
    if (int32_t(c.eax) > int32_t(0x270Fu)) goto loc_00237485;
    Push(c, c.eax);
    Push(c, 0x83C418u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x0023747F);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_00237485:
    Push(c, 0x83C434u);
    c.esi = 0x80u;
    CallAt(c, 0x002A9460, 0x00237494);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_FadeAndSetIndexes (00237B80): +0xC lowered by 0.005 and the three index bytes +0x10..+0x12 set to 0, 4 and 8 or
// 0x0C, 0x10 and 0x14 by the signs of the three words (in: EAX)
void R_FadeAndSetIndexes(X86Context& c) {
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax + 0x4u);
    SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);
    SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB88u);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.ecx = c.ecx & 0xCu;
    SetLow8(c.edx, (int32_t(c.edx) <= 0) ? 1u : 0u);
    SetLow8(c.edx, (c.edx & 0xFF) - 1u);
    W8(c.eax + 0x10u, uint8_t((c.ecx & 0xFF)));
    c.ecx = R32(c.eax + 0x8u);
    SetLow8(c.edx, (c.edx & 0xFF) & 0xCu);
    SetLow8(c.edx, (c.edx & 0xFF) + 0x4u);
    SetLow8(c.ecx, (int32_t(c.ecx) <= 0) ? 1u : 0u);
    SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0xCu);
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x8u);
    W8(c.eax + 0x11u, uint8_t((c.edx & 0xFF)));
    W8(c.eax + 0x12u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// R_ClearPendingFlag (0023B790): the word at 0x95F6E8 cleared when set
void R_ClearPendingFlag(X86Context& c) {
    c.eax = R32(0x95F6E8u);
    if (c.eax != 0) {
        W32(0x95F6E8u, 0x0u);
    }
    return Ret(c);
}

// R_AddSceneSurfaces (00247320): the projection set up, the world's surfaces added when the world (0x95E608) has
// nodes (+0x100), then on into R_AddEntitySurfaces when there are entities (0x8DB148)
void R_AddSceneSurfaces(X86Context& c) {
    CallAt(c, 0x00236FB0, 0x00247325);
    c.eax = R32(0x95E608u);
    if (c.eax == 0) goto loc_0024733D;
    c.ecx = R32(c.eax + 0x100u);
    if (c.ecx == 0) goto loc_0024733D;
    CallAt(c, 0x00246FA0, 0x0024733D);
loc_0024733D:
    c.eax = R32(0x8DB148u);
    if (c.eax != 0) {
        return Jump(c, 0x00246D60);
    }
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234980) { decomp::R_CreateDefaultLightSet(ctx); }
DECOMP_FUNC(002349B0) { decomp::R_IsNotLoadingFrame(ctx); }
DECOMP_FUNC(00234D70) { decomp::R_FreeLoadingTexture(ctx); }
DECOMP_FUNC(00235730) { decomp::R_TransformPoint(ctx); }
DECOMP_FUNC(002357F0) { decomp::R_RotateVector(ctx); }
DECOMP_FUNC(00235A70) { decomp::R_IsCurrentFrame(ctx); }
DECOMP_FUNC(00235A90) { decomp::R_StampCurrentFrame(ctx); }
DECOMP_FUNC(00236270) { decomp::R_GetLightRecord(ctx); }
DECOMP_FUNC(00236280) { decomp::R_InverseTransformPoint(ctx); }
DECOMP_FUNC(00236320) { decomp::R_TransformPointByMatrix(ctx); }
DECOMP_FUNC(00236460) { decomp::R_GetSlot38(ctx); }
DECOMP_FUNC(00236480) { decomp::R_HasList20(ctx); }
DECOMP_FUNC(00236490) { decomp::R_HasList20B(ctx); }
DECOMP_FUNC(002364A0) { decomp::R_GetRecordOffset(ctx); }
DECOMP_FUNC(002364B0) { decomp::R_GetMappedRecord(ctx); }
DECOMP_FUNC(002367F0) { decomp::R_AddToList32(ctx); }
DECOMP_FUNC(00236860) { decomp::R_SetAmbientBlue(ctx); }
DECOMP_FUNC(00236880) { decomp::R_GetLightSet(ctx); }
DECOMP_FUNC(002368C0) { decomp::R_RelocateLightSet(ctx); }
DECOMP_FUNC(002368F0) { decomp::R_GetFogStart(ctx); }
DECOMP_FUNC(00236910) { decomp::R_GetFogEnd(ctx); }
DECOMP_FUNC(00236930) { decomp::R_GetFogColorBytes(ctx); }
DECOMP_FUNC(00236980) { decomp::R_GetFogColor(ctx); }
DECOMP_FUNC(002369B0) { decomp::R_GetFogMode(ctx); }
DECOMP_FUNC(00236A50) { decomp::R_SetFogStart(ctx); }
DECOMP_FUNC(00236E10) { decomp::R_LinkFreeNode(ctx); }
DECOMP_FUNC(00236E40) { decomp::R_LinkUsedNode(ctx); }
DECOMP_FUNC(00237420) { decomp::R_ScreenshotNameJpg(ctx); }
DECOMP_FUNC(00237460) { decomp::R_ScreenshotNameTga(ctx); }
DECOMP_FUNC(00237B80) { decomp::R_FadeAndSetIndexes(ctx); }
DECOMP_FUNC(0023B790) { decomp::R_ClearPendingFlag(ctx); }
DECOMP_FUNC(00247320) { decomp::R_AddSceneSurfaces(ctx); }

// ---- from qcommon_math.cpp ----
// The common engine's maths helpers: two bounding spheres merged, a 3x4 rotation matrix from an axis and the sine
// and cosine of its angle, from a rotation vector and between two vectors, a quaternion from a rotation vector, a
// quaternion to a 4x4 matrix and back, a rigid 4x4 matrix inverted, a fast arc cosine, a ray's fraction to a plane,
// angle differences wrapped into [-180, 180] (one angle, two angles against the view's, three against another set),
// 2D and 3D distances, the pitch of a plane along a yaw, a rotation matrix's angles, a general 4x4 matrix inverted,
// a vector's angles (vectoangles, and its copy without the wrap to [0, 360)), the noise tables made, and a
// vector's yaw (two ways) and pitch.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kOne = 0x0083EB20;      // 1.0f

// one cofactor of a 4x4 inverse: (p1 + p2 + p3) - (q1 + q2 + q3), each sum left to right
float Cofactor(float p1, float p2, float p3, float q1, float q2, float q3) {
    float p = p1 + p2;
    p = p + p3;
    float q = q1 + q2;
    q = q + q3;
    return p - q;
}
}  // namespace

// MatrixInverse4x4: the inverse of a general 4x4 matrix (rows of four floats) by cofactors (Intel's SSE sample):
// products of pairs from the last two columns of the lower rows give the first two output rows, products from the
// first two columns of the upper rows the last two; each is the transposed cofactor. The determinant is the first input
// column against the first output row, and every output word is scaled by 1.0 (0x0083eb20) over it. All of in is read
// before out is written, so out may be in. eax out + 0x48, ecx 0, xmm0 the last output word, xmm1 the scale
void MatrixInverse4x4(X86Context& c, uint32_t in, uint32_t out) {
    float m[16];
    for (uint32_t i = 0; i < 16; i++) m[i] = at<float>(in, i * 4);
    // pairs from rows 1 to 3, columns 2 and 3
    const float p0 = m[15] * m[10], p1 = m[11] * m[14], p2 = m[6] * m[15], p3 = m[7] * m[14];
    const float p4 = m[6] * m[11], p5 = m[7] * m[10], p6 = m[2] * m[15], p7 = m[3] * m[14];
    const float p8 = m[2] * m[11], p9 = m[3] * m[10], p10 = m[2] * m[7], p11 = m[3] * m[6];
    float r[16];
    r[0] = Cofactor(m[13] * p4, m[9] * p3, m[5] * p0, m[13] * p5, m[9] * p2, m[5] * p1);
    r[1] = Cofactor(m[13] * p9, m[9] * p6, m[1] * p1, m[13] * p8, m[9] * p7, m[1] * p0);
    r[2] = Cofactor(m[13] * p10, m[5] * p7, m[1] * p2, m[13] * p11, m[5] * p6, m[1] * p3);
    r[3] = Cofactor(m[9] * p11, m[5] * p8, m[1] * p5, m[9] * p10, m[5] * p9, m[1] * p4);
    r[4] = Cofactor(m[12] * p5, m[8] * p2, m[4] * p1, m[12] * p4, m[8] * p3, m[4] * p0);
    r[5] = Cofactor(m[12] * p8, m[0] * p0, m[8] * p7, m[12] * p9, m[0] * p1, m[8] * p6);
    r[6] = Cofactor(m[12] * p11, m[0] * p3, m[4] * p6, m[12] * p10, m[0] * p2, m[4] * p7);
    r[7] = Cofactor(m[0] * p4, m[8] * p10, m[4] * p9, m[0] * p5, m[8] * p11, m[4] * p8);
    // pairs from rows 0 to 3, columns 0 and 1
    const float q0 = m[8] * m[13], q1 = m[12] * m[9], q2 = m[4] * m[13], q3 = m[12] * m[5];
    const float q4 = m[4] * m[9], q5 = m[8] * m[5], q6 = m[0] * m[13], q7 = m[12] * m[1];
    const float q8 = m[0] * m[9], q9 = m[8] * m[1], q10 = m[0] * m[5], q11 = m[4] * m[1];
    r[8] = Cofactor(q3 * m[11], m[7] * q0, q4 * m[15], m[7] * q1, q2 * m[11], q5 * m[15]);
    r[9] = Cofactor(m[3] * q1, q6 * m[11], q9 * m[15], q7 * m[11], m[3] * q0, q8 * m[15]);
    r[10] = Cofactor(q7 * m[7], m[3] * q2, q10 * m[15], m[3] * q3, q6 * m[7], q11 * m[15]);
    r[11] = Cofactor(m[3] * q5, q8 * m[7], q11 * m[11], m[3] * q4, q9 * m[7], q10 * m[11]);
    r[12] = Cofactor(q5 * m[14], m[6] * q1, q2 * m[10], q4 * m[14], m[6] * q0, q3 * m[10]);
    r[13] = Cofactor(q8 * m[14], m[2] * q0, q7 * m[10], q9 * m[14], m[2] * q1, q6 * m[10]);
    r[14] = Cofactor(m[2] * q3, q6 * m[6], q11 * m[14], q7 * m[6], m[2] * q2, q10 * m[14]);
    r[15] = Cofactor(m[2] * q4, q9 * m[6], q10 * m[10], m[2] * q5, q8 * m[6], q11 * m[10]);
    for (uint32_t i = 0; i < 16; i++) at<float>(out, i * 4) = r[i];
    // the determinant, from the output as written (out may be in)
    const float d2 = at<float>(out, 8) * m[8];
    const float d3 = at<float>(out, 12) * m[12];
    const float d0 = m[0] * at<float>(out, 0);
    const float d1 = at<float>(out, 4) * m[4];
    float det = d2 + d3;
    det = det + d0;
    det = det + d1;
    const float scale = g(kOne) / det;
    float last = 0.0f;
    for (uint32_t i = 0; i < 16; i++) {
        float& v = at<float>(out, i * 4);
        last = (i & 3) == 3 ? scale * v : v * scale;  // the fourth word of each row as scale times it
        v = last;
    }
    c.eax = out + 0x48;
    c.ecx = 0;
    c.xmm[0].u[0] = Bits(last), c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[1].u[0] = Bits(scale), c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
}
}  // namespace

using decomp::Arg;

// MatrixInverse4x4: in in eax, out in ecx
DECOMP_FUNC(00294610) {
    decomp::MatrixInverse4x4(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from r_portal_clip.cpp ----
// The planes that bound what can be seen through a portal (R_ClipPortalWinding): one plane through the view origin
// and each edge of the portal's winding, and, when the portal bevel cvar is above 0, four bevel planes through the
// corners of the portal's screen bounds (each dropped when an edge plane faces too much the same way). The planes go
// to a block from Z_MallocDebug, returned in eax; their count to the int the first argument points to. Written in
// the game's own frame (every slot as the game writes it) and with the xmm registers as the game leaves them: the
// game's loops are unrolled four times and each unrolled copy sums in its own order, so each copy is its own case.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A plane: 0x14 bytes, the normal, the distance, then three bytes the box tests use (0 or 0xC by the sign of each
// normal component, + 0, 4, 8); its last byte is left alone.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kZMallocDebug = 0x00042C20;  // (size, name, file, line)
constexpr uint32_t kBevelCvar = 0x0095E6E0;     // its value, a float at +0x1C
constexpr uint32_t kOrigin = 0x0095E240;        // the view origin
constexpr uint32_t kRowX = 0x0095E2D8;          // the view-projection matrix's rows x, y and w
constexpr uint32_t kRowY = 0x0095E2E8;
constexpr uint32_t kRowW = 0x0095E308;
constexpr uint32_t kInverse = 0x0095E318;       // its inverse, column by column
constexpr uint32_t kZero = 0x0083EAFC;
constexpr uint32_t kMinusOne = 0x0083EB34;
constexpr uint32_t kHalf = 0x0083EB24;
constexpr uint32_t kThreeHalves = 0x0083EAF4;
constexpr uint32_t kPlaneEpsilon = 0x0083EB88;  // taken off every distance

// The frame, from S = entry esp - 0x370 (once ebx, ebp, esi and edi are pushed).
constexpr uint32_t kMaxX = 0x10;     // also the bevels' rsqrt guess
constexpr uint32_t kMaxY = 0x14;
constexpr uint32_t kScratch = 0x18;  // the edge normals' rsqrt guess, then the bevel counter
constexpr uint32_t kMinY = 0x1C;
constexpr uint32_t kLenBits = 0x20;  // the squared length, read back as an int
constexpr uint32_t kPlanes = 0x24;
constexpr uint32_t kCorners = 0x28;  // 4 points: the screen bounds' corners back in the world
constexpr uint32_t kRel = 0x64;      // each point minus the view origin (12 bytes each, the first again at the end)
constexpr uint32_t kNormals = 0x1F0; // each edge's unit normal
constexpr uint32_t kCountArg = 0x374;
constexpr uint32_t kPointsArg = 0x378;
constexpr uint32_t kMagic = 0x5F3759DFu;

void WF(uint32_t a, float v) { W32(a, Bits(v)); }

// mulss / addss with the game's operand order: when both are NaN the first one's comes out, so the host compiler
// must not swap them (it treats * and + as commutable)
inline float Mul(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Add(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}

void SetXmm(X86Context& ctx, int i, float v) {
    ctx.xmm[i].u[0] = Bits(v);
    ctx.xmm[i].u[1] = ctx.xmm[i].u[2] = ctx.xmm[i].u[3] = 0;
}

// 1 / sqrt(len) by the bit trick and one Newton step, through the frame as the game does it: the length's bits at
// kLenBits, the guess at `guess`. Leaves the guess in y and (y * y) * (len * half) in t.
float Rsqrt(uint32_t S, uint32_t guess, float len, float half, float three_halves, float& y, float& t) {
    WF(S + kLenBits, len);
    const int32_t bits = int32_t(R32(S + kLenBits)) >> 1;
    W32(S + guess, kMagic - uint32_t(bits));
    y = F(S + guess);
    const float h = Mul(len, half);
    t = Mul(y, y);
    t = Mul(t, h);
    float r = three_halves - t;
    r = Mul(r, y);
    return r;
}

// the box-test bytes of the plane at p, from the int bits of its normal
void PlaneBytes(uint32_t p) {
    W8(p + 0x10, int32_t(R32(p)) <= 0 ? 0 : 0xC);
    W8(p + 0x11, (int32_t(R32(p + 4)) <= 0 ? 0 : 0xC) + 4);
    W8(p + 0x12, (int32_t(R32(p + 8)) <= 0 ? 0 : 0xC) + 8);
}

// A point through the view projection to the screen (x, y); false when it is in front of the w = 0 plane (w > 0
// there, the game's test). The unrolled loop's four copies (0-3) and its remainder (4) each sum in their own order.
bool Project(uint32_t p, int copy, float one, float& y2, float y3, float& sx, float& sy) {
    const float x = F(p), y = F(p + 4), z = F(p + 8);
    float w, t;
    switch (copy) {
    case 0:
        w = Mul(z, F(kRowW + 8)), t = Mul(y, F(kRowW + 4)), w = Add(w, t), t = Mul(F(kRowW), x), w = Add(w, t);
        break;
    case 3:
        w = Mul(x, F(kRowW)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(y, F(kRowW + 4)), w = Add(w, t);
        break;
    case 4:
        w = Mul(y, F(kRowW + 4)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(F(kRowW), x), w = Add(w, t);
        break;
    default:
        w = Mul(x, F(kRowW)), t = Mul(z, F(kRowW + 8)), w = Add(w, t), t = Mul(F(kRowW + 4), y), w = Add(w, t);
        break;
    }
    w = Add(w, F(kRowW + 0xC));
    if (w > g(kZero)) return false;
    const float inv = one / w;
    switch (copy) {
    case 0:
        sx = Mul(z, F(kRowX + 8)), t = Mul(y, F(kRowX + 4)), sx = Add(sx, t), t = Mul(F(kRowX), x), sx = Add(sx, t);
        sy = Mul(z, y2), t = Mul(y, F(kRowY + 4)), sy = Add(sy, t), t = Mul(F(kRowY), x), sy = Add(sy, t);
        y2 = F(kRowY + 8);
        break;
    case 3:
        sx = Mul(x, F(kRowX)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(y, F(kRowX + 4)), sx = Add(sx, t);
        sy = Mul(x, F(kRowY)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(y, F(kRowY + 4)), sy = Add(sy, t);
        y2 = F(kRowY + 8);
        break;
    case 4:
        sx = Mul(y, F(kRowX + 4)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(F(kRowX), x), sx = Add(sx, t);
        sy = Mul(y, F(kRowY + 4)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(F(kRowY), x), sy = Add(sy, t);
        break;
    default:
        sx = Mul(x, F(kRowX)), t = Mul(z, F(kRowX + 8)), sx = Add(sx, t), t = Mul(F(kRowX + 4), y), sx = Add(sx, t);
        sy = Mul(x, F(kRowY)), t = Mul(z, y2), sy = Add(sy, t), t = Mul(F(kRowY + 4), y), sy = Add(sy, t);
        break;
    }
    sx = Add(sx, F(kRowX + 0xC));
    sx = Mul(sx, inv);
    sy = Add(sy, y3);
    sy = Mul(sy, inv);
    return true;
}

// The normal of the edge from rel[k] (a) to rel[k + 1] (b), b x a made unit length, into normals[k]; each unrolled
// copy (0-3) and the remainder (4) multiply and sum in their own order.
void EdgeNormal(uint32_t S, int k, int copy, float half, float three_halves) {
    const uint32_t a = S + kRel + 12 * k, b = a + 12, n = S + kNormals + 12 * k;
    float p, q, len, y, t;
    switch (copy) {
    case 0:
        p = Mul(F(b + 4), F(a + 8)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(a + 8), F(b)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        len = Mul(p, p), q = Mul(F(n + 4), F(n + 4)), len = Add(len, q), q = Mul(F(n), F(n)), len = Add(len, q);
        break;
    case 1:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(a + 8), F(b)), WF(n + 4, p - q);
        p = Mul(F(a + 4), F(b)), q = Mul(F(b + 4), F(a)), p = p - q, WF(n + 8, p);
        break;
    case 2:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(b + 8), F(a)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(b + 4), F(a)), p = p - q, WF(n + 8, p);
        break;
    case 3:
        p = Mul(F(a + 8), F(b + 4)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(a), F(b + 8)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        break;
    default:
        p = Mul(F(b + 4), F(a + 8)), q = Mul(F(b + 8), F(a + 4)), WF(n, p - q);
        p = Mul(F(a), F(b + 8)), q = Mul(F(b), F(a + 8)), WF(n + 4, p - q);
        p = Mul(F(b), F(a + 4)), q = Mul(F(a), F(b + 4)), p = p - q, WF(n + 8, p);
        break;
    }
    if (copy != 0) {  // (x * x + z * z) + y * y
        const float z2 = Mul(p, p);
        len = Mul(F(n), F(n)), len = Add(len, z2), q = Mul(F(n + 4), F(n + 4)), len = Add(len, q);
    }
    const float r = Rsqrt(S, kScratch, len, half, three_halves, y, t);
    switch (copy) {
    case 0:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(F(n + 4), r)), WF(n + 8, Mul(F(n + 8), r));
        break;
    case 1:
    case 3:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(r, F(n + 4))), WF(n + 8, Mul(F(n + 8), r));
        break;
    case 2:
        WF(n, Mul(r, F(n))), WF(n + 4, Mul(r, F(n + 4))), WF(n + 8, Mul(F(n + 8), r));
        break;
    default:
        WF(n, Mul(F(n), r)), WF(n + 4, Mul(F(n + 4), r)), WF(n + 8, Mul(r, F(n + 8)));
        break;
    }
}
}  // namespace

// eax the point count, then cdecl (int *count, points); the points 16 bytes apart. The registers the game leaves:
// eax the planes, ecx and edx by exit, xmm0-7 (lanes 1-3 zero) as its last loop leaves them.
void R_ClipPortalWinding(X86Context& ctx) {
    const uint32_t E = ctx.esp;  // the return address
    const uint32_t S = E - 0x370;
    const int32_t n = int32_t(ctx.eax);
    W32(S + 0xC, ctx.ebx);  // push ebx, ebp, esi, edi
    W32(S + 8, ctx.ebp);
    W32(S + 4, ctx.esi);
    W32(S, ctx.edi);
    const uint32_t points = R32(S + kPointsArg);
    float x0, x1, x2, x3, x4 = 0, x5, x6, x7;
    bool wrote4 = false;
    uint32_t ecx, edx;

    // the block for the planes: n edge planes, and 4 bevels when they are on
    const uint32_t cvar = R32(kBevelCvar);
    LoadSS(ctx, 0, R32(cvar + 0x1C));
    const bool bevels = F(cvar + 0x1C) > g(kZero);
    ctx.eax = cvar, ctx.ebx = uint32_t(n), ctx.ebp = points;
    ctx.esp = S;
    if (bevels) {
        ctx.ecx = (uint32_t(n) * 5 + 0x14) << 2;
        Push(ctx, 0x17F), Push(ctx, 0x0083C504), Push(ctx, 0x0083C4F8), Push(ctx, ctx.ecx);
        CallAt(ctx, kZMallocDebug, 0x00238C96);
    } else {
        ctx.ecx = (uint32_t(n) * 5) << 2;
        Push(ctx, 0x1B4), Push(ctx, 0x0083C504), Push(ctx, 0x0083534C), Push(ctx, ctx.ecx);
        CallAt(ctx, kZMallocDebug, 0x002392CF);
    }
    ctx.esp += 0x10;
    const uint32_t planes = ctx.eax;
    ecx = ctx.ecx;
    W32(S + kPlanes, planes);

    if (bevels) {
        // the screen bounds of the points in front: x in xmm7 and kMaxX, y in kMinY and kMaxY
        x6 = g(kOne);
        const float minus_one = g(kMinusOne);
        x3 = F(kRowY + 0xC);
        x4 = F(kRowY + 8), wrote4 = true;
        x7 = x6;
        WF(S + kMinY, x6);
        WF(S + kMaxX, minus_one);
        WF(S + kMaxY, minus_one);
        const int32_t full = n & ~3;
        for (int32_t k = 0; k < n; k++) {
            float sx, sy;
            if (!Project(points + 16 * k, k < full ? (k & 3) : 4, x6, x4, x3, sx, sy)) continue;
            if (x7 > sx) x7 = sx;
            if (sx > F(S + kMaxX)) WF(S + kMaxX, sx);
            if (F(S + kMinY) > sy) WF(S + kMinY, sy);
            if (sy > F(S + kMaxY)) WF(S + kMaxY, sy);
        }
        // its corners (min x, max y), (min x, min y), (max x, min y), (max x, max y) back through the inverse
        for (uint32_t c = 0; c < 4; c++) {
            x5 = c < 2 ? x7 : F(S + kMaxX);
            x4 = (c == 1 || c == 2) ? F(S + kMinY) : F(S + kMaxY);
            const uint32_t m = kInverse;
            x0 = Mul(F(m + 0x10), x4), x1 = Mul(F(m), x5), x0 = Add(x0, x1), x0 = Add(x0, F(m + 0x30));
            x1 = Mul(F(m + 0x14), x4), x2 = Mul(F(m + 4), x5), x1 = Add(x1, x2), x1 = Add(x1, F(m + 0x34));
            x2 = Mul(F(m + 0x18), x4), x3 = Mul(F(m + 8), x5), x2 = Add(x2, x3), x2 = Add(x2, F(m + 0x38));
            x3 = Mul(F(m + 0x1C), x4), x4 = Mul(F(m + 0xC), x5), x3 = Add(x3, x4), x3 = Add(x3, F(m + 0x3C));
            x4 = x6 / x3;
            x0 = Mul(x0, x4), x1 = Mul(x1, x4), x2 = Mul(x2, x4);
            const uint32_t corner = S + kCorners + 12 * c;
            WF(corner, x0), WF(corner + 4, x1), WF(corner + 8, x2);
        }
        ecx = S + kCorners + 4 + 48;
    }

    // the points relative to the view origin, the first again after the last
    x5 = F(kOrigin + 8);
    x7 = F(kOrigin);
    uint32_t edi = 0;
    for (int32_t k = 0; k < n; k++) {
        const uint32_t p = points + 16 * k, r = S + kRel + 12 * k;
        WF(r, F(p) - x7);
        WF(r + 4, F(p + 4) - F(kOrigin + 4));
        WF(r + 8, F(p + 8) - x5);
    }
    {
        const uint32_t last = S + kRel + 12 * uint32_t(n > 0 ? n : 0);
        x0 = F(S + kRel), WF(last, x0);
        x0 = F(S + kRel + 4), WF(last + 4, x0);
        x0 = F(S + kRel + 8), WF(last + 8, x0);
    }
    x1 = g(kHalf);
    x2 = g(kThreeHalves);
    const int32_t full = n & ~3;
    for (int32_t k = 0; k < n; k++) EdgeNormal(S, k, k < full ? (k & 3) : 4, x1, x2);

    // the bevels: a plane through the origin and each pair of corners, dropped when an edge plane's normal is nearer
    // its own than the cvar allows (its normal is written to the next plane's slot all the same)
    const uint32_t cvar2 = R32(kBevelCvar);
    x0 = F(cvar2 + 0x1C);
    x3 = 0.0f;
    x6 = g(kPlaneEpsilon);
    if (x0 > x3) {
        x6 = F(S + 0x34) - x7, WF(S + 0x70, x6);
        x6 = F(S + 0x38) - F(kOrigin + 4), WF(S + 0x74, x6);
        x6 = F(S + 0x3C);
        x0 = F(S + 0x28);
        x3 = F(S + 0x2C) - F(kOrigin + 4);
        x4 = F(S + 0x30), wrote4 = true;
        x6 = x6 - x5, WF(S + 0x78, x6);
        x6 = F(S + 0x40) - F(kOrigin), WF(S + 0x7C, x6);
        x6 = F(S + 0x44) - F(kOrigin + 4), WF(S + 0x80, x6);
        x6 = F(S + 0x48) - x5, WF(S + 0x84, x6);
        x6 = F(S + 0x4C) - F(kOrigin), WF(S + 0x88, x6);
        x6 = F(S + 0x50) - F(kOrigin + 4), WF(S + 0x8C, x6);
        x6 = F(S + 0x54) - x5;
        x0 = x0 - x7;
        x4 = x4 - x5;
        WF(S + 0x90, x6);
        x6 = g(kPlaneEpsilon);
        WF(S + 0x64, x0), WF(S + 0x68, x3), WF(S + 0x6C, x4);
        WF(S + 0x94, x0), WF(S + 0x98, x3), WF(S + 0x9C, x4);
        uint32_t plane = planes + 4;  // the plane's normal y
        ecx = S + 0x6C;               // the corner's z, the next corner after it
        W32(S + kScratch, 4);
        do {
            x0 = Mul(F(ecx + 8), F(ecx)), x3 = Mul(F(ecx + 0xC), F(ecx - 4)), x0 = x0 - x3;
            x3 = Mul(F(ecx + 4), F(ecx));
            WF(plane - 4, x0);
            x0 = Mul(F(ecx + 0xC), F(ecx - 8)), x0 = x0 - x3;
            x3 = Mul(F(ecx + 8), F(ecx - 8));
            WF(plane, x0);
            x0 = Mul(F(ecx - 4), F(ecx + 4)), x0 = x0 - x3;
            WF(plane + 4, x0);
            // (y * y + x * x) + z * z
            x4 = F(plane - 4);
            x3 = x0;
            x0 = F(plane), x0 = Mul(x0, x0);
            x5 = Mul(x4, x4), x0 = Add(x0, x5);
            x4 = Mul(x3, x3), x0 = Add(x0, x4);
            x0 = Rsqrt(S, kMaxX, x0, x1, x2, x4, x5);
            x3 = Mul(x0, F(plane - 4)), WF(plane - 4, x3);
            x3 = Mul(x0, F(plane));
            x0 = Mul(x0, F(plane + 4));
            WF(plane, x3), WF(plane + 4, x0);
            bool dropped = false;
            for (int32_t i = 0; i < n; i++) {
                const uint32_t e = S + kNormals + 12 * i;
                x0 = Mul(F(e), F(plane - 4)), x3 = Mul(F(e + 8), F(plane + 4)), x0 = Add(x0, x3);
                x3 = Mul(F(e + 4), F(plane)), x0 = Add(x0, x3);
                if (x0 > F(cvar2 + 0x1C)) {
                    dropped = true;
                    break;
                }
            }
            if (!dropped) {
                x0 = Mul(F(kOrigin + 8), F(plane + 4)), x3 = Mul(F(kOrigin + 4), F(plane)), x0 = Add(x0, x3);
                x3 = Mul(F(kOrigin), F(plane - 4)), x0 = Add(x0, x3);
                WF(plane + 8, x0);
                PlaneBytes(plane - 4);
                x0 = F(plane + 8) - x6, WF(plane + 8, x0);
                edi++;
                plane += 0x14;
            }
            ecx += 0xC;
            edx = R32(S + kScratch) - 1;
            W32(S + kScratch, edx);
        } while (edx != 0);
        x3 = 0.0f;
    }

    // a plane through the origin and each edge, unless its normal came out zero
    for (int32_t k = 0; k < n; k++) {
        const uint32_t e = S + kNormals + 12 * k;
        const uint32_t plane = planes + 20 * edi;
        const int copy = k < full ? ((k & 3) == 0 ? 0 : 1) : 2;
        if (copy == 0) {  // (z * z + x * x) + y * y
            x0 = F(e + 8), x2 = F(e), x1 = F(e + 4);
            x4 = Mul(x0, x0), x0 = Mul(x2, x2), x4 = Add(x4, x0), x0 = Mul(x1, x1), x4 = Add(x4, x0);
        } else if (copy == 1) {  // (z * z + y * y) + x * x
            x1 = F(e + 8), x0 = F(e + 4), x2 = F(e);
            x4 = Mul(x1, x1), x1 = Mul(x0, x0), x0 = x2, x4 = Add(x4, x1), x0 = Mul(x0, x2), x4 = Add(x4, x0);
        } else {  // (z * z + y * y) + x * x
            x0 = F(e + 8), x1 = F(e + 4), x2 = F(e);
            x4 = Mul(x0, x0), x0 = Mul(x1, x1), x4 = Add(x4, x0), x0 = Mul(x2, x2), x4 = Add(x4, x0);
        }
        wrote4 = true;
        if (x4 == x3) continue;  // NaN is kept
        x0 = F(e + 8);
        if (copy == 2) {
            WF(plane + 8, x0), WF(plane, x2), WF(plane + 4, x1);
            x0 = Mul(x0, F(kOrigin + 8));
            x4 = F(kOrigin);
            x1 = Mul(x1, F(kOrigin + 4));
            x4 = Mul(x4, x2);
            x0 = Add(x0, x4), x0 = Add(x0, x1);
        } else {
            WF(plane + 8, x0);
            x1 = x2;
            x2 = F(e + 4);
            WF(plane, x1), WF(plane + 4, x2);
            if (copy == 0) {
                x0 = Mul(x0, F(kOrigin + 8)), x1 = Mul(x1, F(kOrigin)), x0 = Add(x0, x1);
                x1 = F(kOrigin + 4), x1 = Mul(x1, x2), x0 = Add(x0, x1);
            } else {
                x0 = Mul(x0, F(kOrigin + 8)), x2 = Mul(x2, F(kOrigin + 4)), x1 = Mul(x1, F(kOrigin));
                x0 = Add(x0, x2), x0 = Add(x0, x1);
            }
        }
        WF(plane + 0xC, x0);
        PlaneBytes(plane);
        x0 = F(plane + 0xC) - x6, WF(plane + 0xC, x0);
        edi++;
    }

    // the count; ecx and edx by the game's exit (its remainder loop ran or not)
    const uint32_t count = R32(S + kCountArg);
    ctx.eax = R32(S + kPlanes);
    if (n > 0 && (n & 3) != 0) {
        ecx = count;
        edx = S + kNormals + 4 + 12 * uint32_t(n);
    } else {
        if (n >= 4) ecx = planes + 20 * edi;
        edx = count;
    }
    W32(count, edi);
    ctx.ecx = ecx, ctx.edx = edx;
    ctx.edi = R32(S), ctx.esi = R32(S + 4), ctx.ebp = R32(S + 8), ctx.ebx = R32(S + 0xC);
    ctx.esp = E;
    SetXmm(ctx, 0, x0);
    SetXmm(ctx, 1, x1);
    SetXmm(ctx, 2, x2);
    SetXmm(ctx, 3, x3);
    if (wrote4) SetXmm(ctx, 4, x4);
    SetXmm(ctx, 5, x5);
    SetXmm(ctx, 6, x6);
    SetXmm(ctx, 7, x7);
}
}  // namespace

// eax the point count; cdecl (count, points)
DECOMP_FUNC(00238C50) {
    decomp::R_ClipPortalWinding(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from tr_main.cpp ----
// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view and portals, levels of detail, the world's cells, fog, 2D pictures and text, and
// the cached and default lighting, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
namespace decomp {
namespace {

constexpr uint32_t kBackEnd = 0x008DB128;  // the frame's back end data
constexpr uint32_t kFarCull = 0x0095E2CC;  // the far cull distance set by the client (float)

// the game's stack depth for the life of the scope (its pushes before a call)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a node put last on a list (its head at `head`, the count at `count`), its flag cleared and its cell set.
// Returns the old last node
uint32_t LinkEntity(uint32_t node, uint32_t cell, uint32_t head, uint32_t count) {
    at<uint8_t>(node, 0xEC) = 0;
    at<uint32_t>(node, 0xF0) = cell;
    at<uint32_t>(node, 0) = head + 4;
    const uint32_t last = at<uint32_t>(head, 8);
    at<uint32_t>(node, 4) = last;
    at<uint32_t>(last, 0) = node;
    at<uint32_t>(head, 8) = node;
    at<uint32_t>(count, 0) += 1;
    return last;
}

// an xmm register's four lanes as the game's code leaves them
void SetXmm_tr_main(X86Context& ctx, int reg, uint32_t l0, uint32_t l1 = 0, uint32_t l2 = 0, uint32_t l3 = 0) {
    ctx.xmm[reg].u[0] = l0, ctx.xmm[reg].u[1] = l1, ctx.xmm[reg].u[2] = l2, ctx.xmm[reg].u[3] = l3;
}

constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // the C library's __CIsqrt: its argument and result on the x87 stack
}  // namespace

// the scene cleared for a new view: the counts of entities, lights and polygons put back to where this frame's
// earlier scenes ended
void RE_ClearScene() {
    title_global<uint32_t>(0x0095E6BC) = title_global<uint32_t>(0x0095E628);
    title_global<uint32_t>(0x0095E710) = title_global<uint32_t>(0x0095E60C);
    title_global<uint32_t>(0x0095E6F4) = title_global<uint32_t>(0x0095E738);
}

// the frame's lists emptied (each head pointing at itself) and every scene count cleared
void R_ClearFrameLists() {
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    at<uint32_t>(be, 4) = be + 8;
    at<uint32_t>(be, 0xC) = be + 4;
    at<uint32_t>(be, 8) = 0;
    at<uint32_t>(be, 0) = 0;
    at<uint32_t>(be, 0x14) = be + 0x18;
    at<uint32_t>(be, 0x1C) = be + 0x14;
    title_global<uint32_t>(0x0095E708) = 0;
    title_global<uint32_t>(0x0095E628) = 0;
    title_global<uint32_t>(0x0095E6BC) = 0;
    title_global<uint32_t>(0x0095E60C) = 0;
    title_global<uint32_t>(0x0095E710) = 0;
    at<uint32_t>(be, 0x10) = 0;
    at<uint32_t>(be, 0x18) = 0;
    title_global<uint32_t>(0x0095E738) = 0;
    title_global<uint32_t>(0x0095E6F4) = 0;
    title_global<uint32_t>(0x0095E6E8) = 0;
}

// the far cull distance: none (0) unless above 0
void RE_SetFarCullDist(float dist) {
    title_global<float>(kFarCull) = 0.0f >= dist ? 0.0f : dist;
}

// the far cull distance in use: the client's when it is beyond the view's own (+0x1c of the view at 0x0095e378)
float RE_GetFarCullDist() {
    const float view = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    const float far = title_global<float>(kFarCull);
    return far > view ? far : view;
}

// the world map: the world data block (0x00988bd8) made current, given the map's load handle
void RE_LoadWorldMap() {
    title_global<uint32_t>(0x0095E608) = 0x00988BD8;
    title_global<uint32_t>(0x00988CD8) = title_global<uint32_t>(0x0095F6B8);
}

// the view model's entity put last on the frame's view model list, in no cell, while the renderer is up
// (0x0095e390). Returns the node, 0 when the renderer is down; `last` the old last node
uint32_t R_AddViewModelRefEntity(uint32_t ent, uint32_t& last) {
    if (!title_global<uint32_t>(0x0095E390)) return 0;
    const uint32_t node = ent - 0x80;
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    last = LinkEntity(node, 0, be + 0x14, be + 0x10);
    return node;
}

// an entity put last on the frame's scene list in a cell, while the renderer is up; its type (+0) must be below 16
// (ri.Error at 0x0095e634 otherwise). Returns the node, 0 when the renderer is down; `last` the old last node
uint32_t R_AddRefEntityToScene(uint32_t ent, uint32_t cell, uint32_t& last) {
    if (!title_global<uint32_t>(0x0095E390)) return 0;
    const int32_t type = at<int32_t>(ent, 0);
    if (type < 0 || type >= 0x10) Call(title_global<uint32_t>(0x0095E634), {1, 0x0083BEF8, uint32_t(type)});
    const uint32_t node = ent - 0x80;
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    last = LinkEntity(node, cell, be + 4, be);
    return node;
}

// an entity's orientation: the model types 0, 1 and 2 (+0x80) get it worked out by R_RotateForEntity (0x237120:
// eax the entity, esi the out, edi the view); any other has the view's own (0x7c bytes at +0x7c) copied. Returns
// the eax R_RotateForEntity leaves, the entity after a copy
uint32_t R_SetupEntityOrientation(uint32_t ent, uint32_t view, uint32_t out) {
    const uint32_t type = at<uint32_t>(ent, 0x80);
    if (type == 1 || type == 2 || type == 0) {
        StackDepth push_esi_edi(8);
        return CallRegs(0x00237120, {{&X86Context::eax, ent}, {&X86Context::esi, out}, {&X86Context::edi, view}}, {});
    }
    for (uint32_t i = 0; i < 0x7C; i += 4) at<uint32_t>(out, i) = at<uint32_t>(view, 0x7C + i);
    return ent;
}

// a string's printed length: a color code (^ and a digit) is not counted, nor is the character after it (the game's
// loop steps past it). `end` the byte the count stopped at (past a terminator that ends a color code)
uint32_t Q_PrintStrlen(uint32_t str, uint32_t& end) {
    uint32_t p = str;
    uint32_t count = 0;
    if (at<uint8_t>(p, 0)) {
        uint8_t c;
        do {
            bool code = false;
            if (at<uint8_t>(p, 0) == '^') {
                const int8_t next = at<int8_t>(p, 1);
                if (next && next != '^' && next >= '0' && next <= '9') code = true;
            }
            if (code) {
                p += 2;
            } else {
                count++;
            }
            c = at<uint8_t>(p, 1);
            p++;
        } while (c);
    }
    end = p;
    return count;
}

// a point and radius against the view's four side planes (0x0095e518, 0x14 bytes each: the normal and its distance
// at +0xc), unless culling is off (+0x20 of the cvar at 0x0095e6c8): 2 wholly behind one plane, 1 crossing one, 0 in
// view (1 when culling is off)
struct CullResult {
    uint32_t result;
    uint32_t clipped;  // edx
    bool tested;       // a plane was tested: xmm0 the last distance, xmm1 minus the radius, xmm3 the last product
    float dist, neg_radius, product;
};
CullResult R_CullPointAndRadius(uint32_t point, float radius) {
    CullResult r{};
    if (at<uint32_t>(title_global<uint32_t>(0x0095E6C8), 0x20)) {
        r.result = 1;
        return r;
    }
    r.tested = true;
    r.neg_radius = 0.0f - radius;
    for (uint32_t plane = 0x0095E518; plane < 0x0095E568; plane += 0x14) {
        float d = at<float>(plane, 0) * at<float>(point, 0);
        float t = at<float>(plane, 8) * at<float>(point, 8);
        d = d + t;
        t = at<float>(point, 4) * at<float>(plane, 4);
        d = d + t;
        d = d - at<float>(plane, 0xC);
        r.dist = d, r.product = t;
        if (r.neg_radius > d) {
            r.result = 2;
            return r;
        }
        if (radius >= d) r.clipped = 1;
    }
    r.result = r.clipped != 0;
    return r;
}

// an entity's level of detail distance: its distance from the view origin (0x0095e3a0) scaled by the LOD scale and
// bias (0x0095e4d0, 0x0095e4cc), divided by the entity's own scale (+0x38) unless that is 0; x87 at the game's
// precision, the distance through the C library's square root. `flags` the ah lahf leaves from the scale's compare,
// `eax` the square root's
float R_EntityLodDistance(uint32_t ent, uint8_t& flags, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    const float dx = float(X87(double(g(0x0095E3A0)) - double(at<float>(ent, 0x3C))));
    const float dy = float(X87(double(g(0x0095E3A4)) - double(at<float>(ent, 0x40))));
    const float dz = float(X87(double(g(0x0095E3A8)) - double(at<float>(ent, 0x44))));
    double sum = X87(double(dz) * double(dz));
    sum = X87(sum + X87(double(dy) * double(dy)));
    sum = X87(sum + X87(double(dx) * double(dx)));
    float dist;
    {
        StackDepth locals(0x10);
        x87_push(ctx, sum);
        eax = Call(kCrtSqrt, {});
        dist = float(X87_ST(0));
        x87_pop(ctx);
    }
    const float scale = at<float>(ent, 0x38), zero = g(0x0083EAFC);
    flags = scale != scale || zero != zero ? 0x47 : scale < zero ? 0x03 : scale == zero ? 0x42 : 0x02;
    float lod = float(X87(X87(double(g(0x0095E4D0)) * double(dist)) + double(g(0x0095E4CC))));
    if (!(scale == zero)) lod = lod / scale;
    return lod;
}

// a model's level of detail distance for a radius: the distance from the view origin to the model's center (+0x30,
// the square root by the game's rsqrtss and one Newton step, constants 0x0082e660 and 0x0082e670; none at 0),
// scaled by the LOD scale and bias and divided by the radius
struct LodRegs {
    bool zero;                // the squared distance was 0 (or not a number): eax, ecx, edx its lanes 1 to 3
    float sq[4];              // the squared differences (lane 0 their sum)
    float length, xr, scaled;  // the Newton step's result, x*r and x
};
float R_LodDistanceForRadius(uint32_t model, float radius, LodRegs& r) {
    for (uint32_t i = 0; i < 4; i++) {
        const float d = at<float>(model, 0x30 + i * 4) - g(0x0095E3A0 + i * 4);
        r.sq[i] = d * d;
    }
    float s = r.sq[0] + r.sq[1];
    s = s + r.sq[2];
    r.sq[0] = s;
    const float zero = g(0x0082E680);
    r.zero = s == zero || s != s || zero != zero;
    if (r.zero) {
        r.length = s;
    } else {
        const float inv = 1.0f / std::sqrt(s);
        const float x = s * inv;
        r.scaled = x;
        r.xr = x * inv;
        float y = g(0x0082E660) - r.xr;
        y = y * x;
        y = y * g(0x0082E670);
        r.length = y;
    }
    float result = g(0x0095E4D0) * r.length;
    result = result + g(0x0095E4CC);
    return result / radius;
}

// the cell of the world holding a point (16-aligned, four floats): down the world's cell tree (+0xc of the world at
// 0x0095f6b8; a node: +0 0xffff for a split, +2 its cell, negative for a split, +4 its plane, +8 and +0xc the
// children in front and behind). Returns the cell (-1 for none)
struct CellWalk {
    bool split;    // the root was a split: xmm2 0
    bool tested;   // a plane was tested: ecx the side, xmm0 the distance, xmm1 the plane's distance, xmm3 lane 1
    uint32_t side;
    float dist, plane_dist, product1;
};
int32_t CM_CellForPoint(uint32_t point, CellWalk& w) {
    w = CellWalk{};
    uint32_t node = at<uint32_t>(title_global<uint32_t>(0x0095F6B8), 0xC);
    if (at<uint16_t>(node, 0) == 0xFFFF) {
        w.split = true;
        while (at<int16_t>(node, 2) < 0) {
            const uint32_t plane = at<uint32_t>(node, 4);
            const float m0 = at<float>(point, 0) * at<float>(plane, 0);
            const float m1 = at<float>(point, 4) * at<float>(plane, 4);
            const float m2 = at<float>(point, 8) * at<float>(plane, 8);
            float d = m0 + m1;
            d = d + m2;
            d = d - at<float>(plane, 0xC);
            w.tested = true;
            w.dist = d, w.plane_dist = at<float>(plane, 0xC), w.product1 = m1;
            w.side = d > 0.0f ? 0 : 1;
            node = at<uint32_t>(node, 8 + w.side * 4);
            if (at<uint16_t>(node, 0) != 0xFFFF) break;
        }
    }
    return at<int16_t>(node, 2);
}

// the fog of the frame's view (when on, 0x008db100) handed to the current scene: its start (0x0095f698), end
// (0x008db104), 0x0095f69c and half its density (0x008db108), then its color (0x008db10c..0x008db114). Returns the
// eax the game's code leaves: the fog switch when off, else the last call's
uint32_t R_SetupFog() {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x008DB100)) return 0;
    const float half = g(0x008DB108) * g(0x0083EB24);
    ctx.eax = title_global<uint32_t>(0x0095F69C);
    ctx.edx = title_global<uint32_t>(0x0095F698);
    ctx.ecx = title_global<uint32_t>(0x008DB104);
    SetXmm_tr_main(ctx, 0, Bits(half));
    Call(0x0005E4D0, {ctx.edx, ctx.ecx, ctx.eax, Bits(half)});
    {
        StackDepth pushed(0x10);
        ctx.eax = title_global<uint32_t>(0x008DB114);
        ctx.ecx = title_global<uint32_t>(0x008DB110);
        ctx.edx = title_global<uint32_t>(0x008DB10C);
        return Call(0x0005EB60, {ctx.edx, ctx.ecx, ctx.eax});
    }
}

// a font's text height at a scale: the font (by the call at 0x0095e6b4, given the font and the scale times the
// screen scale 0x008db12c) measured on "M"-like text 0x0083c4d4 by nglGetTextSizef (0x66310). The game's code keeps
// the scaled size in the scale's own argument slot (`scale_slot`). Returns the height's bits
uint32_t RE_TextHeight(uint32_t font, uint32_t scale_slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const float scaled = g(0x008DB12C) * at<float>(scale_slot, 0);
    uint32_t handle;
    {
        StackDepth locals(8);
        ctx.eax = font;
        SetXmm_tr_main(ctx, 0, Bits(scaled));
        handle = Call(title_global<uint32_t>(0x0095E6B4), {font, Bits(scaled)});
    }
    at<float>(scale_slot, 0) = float(X87(double(g(0x008DB12C)) * double(at<float>(scale_slot, 0))));
    const uint32_t size = at<uint32_t>(scale_slot, 0);
    {
        StackDepth locals(0x10);
        ctx.eax = handle, ctx.ecx = entry - 8, ctx.edx = entry - 4;
        Call(0x00066310, {handle, entry - 4, entry - 8, size, size, 0x0083C4D4});
    }
    return at<uint32_t>(entry - 8, 0);
}

// a 2D picture added to the current scene (when there is one, 0x0090259c) as a quad of the frame: (x, y) to
// (x + w, y + h), texture coordinates (s0, t0) to (s1, t1), the color RE_SetColor kept (0x0095e6d0) and the shader as
// its texture; the quad is built in the game's frame (0x64 bytes) by the NGL quad calls and copied by
// nglListAddQuad. Returns the eax the game's code leaves: 0 with no scene, else nglListAddQuad's
uint32_t RE_StretchPic(const uint32_t a[9]) {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x0090259C)) return 0;
    const uint32_t quad = ctx.esp - 0x64;
    StackDepth frame(0x64);
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    const float x1 = std::bit_cast<float>(a[0]) + std::bit_cast<float>(a[2]);
    const float y1 = std::bit_cast<float>(a[1]) + std::bit_cast<float>(a[3]);
    ctx.eax = quad, ctx.ecx = a[1], ctx.edx = a[0];
    SetXmm_tr_main(ctx, 0, Bits(x1));
    Call(0x0005DED0, {quad, a[0], a[1], Bits(x1), Bits(y1)});  // nglSetQuadRect
    StackDepth rect_args(0x14);
    ctx.eax = a[5], ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DE60, {quad, a[4], a[5], a[6], a[7]});  // the texture coordinates
    StackDepth uv_args(0x14);
    ctx.eax = title_global<uint32_t>(0x0095E6D0), ctx.ecx = quad, ctx.edx = quad;
    Call(0x0005DEB0, {quad, ctx.eax});  // nglSetQuadColor
    StackDepth color_args(8);
    at<uint32_t>(quad, 0x60) = a[8];
    ctx.eax = quad, ctx.ecx = quad, ctx.edx = a[8];
    return Call(0x0005E270, {quad});  // nglListAddQuad
}

// a picture at (x, y, w, h) with its shader: the rectangle put in screen space by the call at 0x0095e6b0 (on the
// arguments in place), then drawn whole by RE_StretchPic (0x2360f0). Returns its eax
uint32_t R_DrawPic(uint32_t args) {
    X86Context& ctx = *t_ctx;
    ctx.eax = args, ctx.ecx = args + 8, ctx.edx = args + 4;
    Call(title_global<uint32_t>(0x0095E6B0), {args, args + 4, args + 8, args + 0xC});
    StackDepth pushed(0x10);
    const uint32_t x = at<uint32_t>(args, 0), y = at<uint32_t>(args, 4), w = at<uint32_t>(args, 8);
    const uint32_t h = at<uint32_t>(args, 0xC), shader = at<uint32_t>(args, 0x10);
    ctx.eax = w, ctx.ecx = y, ctx.edx = x;
    return Call(0x002360F0, {x, y, w, h, 0, 0, 0x3F800000, 0x3F800000, shader});
}

// the color for the pictures that follow (0x0095e6d0, A8R8G8B8 from four floats times 255 at 0x0083eb8c, through
// the C library's _ftol), white (-1) for none. Returns the last _ftol's eax (the caller's with none)
uint32_t RE_SetColor(uint32_t rgba, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    if (!rgba) {
        title_global<uint32_t>(0x0095E6D0) = 0xFFFFFFFF;
        return eax;
    }
    uint32_t color = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) color <<= 8;
        x87_push(ctx, X87(double(at<float>(rgba, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::esi, rgba}, {&X86Context::edi, color}}, {});  // _ftol
        color |= eax;
    }
    title_global<uint32_t>(0x0095E6D0) = color;
    return eax;
}

// a cell's static models (its list at +0x34: +0 the model, +4 the next) each added once a frame: a model whose
// frame stamp (+0xe4) is not this frame (0x0095e39c) gets it and goes to R_AddStaticModel (0x2438b0, eax the model),
// counted at 0x0095c190. Returns the eax the game's code leaves (lahf's ah from the last compare)
uint32_t R_AddCellModels(uint32_t cell, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    for (uint32_t link = at<uint32_t>(cell, 0x34); link; link = at<uint32_t>(link, 4)) {
        const uint32_t model = at<uint32_t>(link, 0);
        const float frame = float(title_global<int32_t>(0x0095E39C));
        const float stamp = at<float>(model, 0xE4);
        ctx.xmm[0].f[0] = frame;
        SetXmm_tr_main(ctx, 1, Bits(stamp));
        const uint8_t flags = stamp != stamp ? 0x47 : stamp < frame ? 0x03 : stamp == frame ? 0x42 : 0x02;
        eax = (eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
        if (stamp == frame) continue;
        at<float>(model, 0xE4) = frame;
        eax = CallEax(0x002438B0, model, {});
        title_global<uint32_t>(0x0095C190) += 1;
    }
    return eax;
}

// an instance's color (four floats, or none) put in the frame's scratch memory (0x009025a8, 16-aligned) and its slot
// (0x00902908) marked in the instance's state (+0: a mask at +0, the slots' pointers from +8). Returns the copy (0
// when the scratch pointer was 0); `state` the state as read again for the slot's store
uint32_t R_SetInstanceColor(uint32_t color, uint32_t inst, uint32_t& state) {
    const uint32_t copy = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = copy + 0x10;
    if (copy) {
        // through xmm0, which keeps it
        for (uint32_t i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = at<uint32_t>(color, i * 4);
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(copy, i) = t_ctx->xmm[0].u[i / 4];
    }
    const uint32_t mask = at<uint32_t>(inst, 0);
    const uint32_t slot = title_global<uint32_t>(0x00902908);
    const uint32_t bits = at<uint32_t>(mask, 0) | (1u << (slot & 31));
    const uint32_t second = at<uint32_t>(mask, 4);
    at<uint32_t>(mask, 0) = bits;
    at<uint32_t>(mask, 4) = second;
    state = at<uint32_t>(inst, 0);
    at<uint32_t>(state, 8 + slot * 4) = copy;
    return copy;
}

// the lighting a model cached (+0 its ambient color, +0x60 its count of directional lights: their colors from +0xc,
// 16 bytes each, their directions from +0x3c, 12 bytes each) handed to NGL: the ambient color (nglSetAmbientColor
// 0x6f8d0), then each light (nglAddDirectionalLight 0x6f960, light set -1) from 16-byte copies in the game's frame.
// Returns the light count (eax)
uint32_t R_ApplyCachedLighting(uint32_t lighting) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((ctx.esp - 4) & ~15u);
    const uint32_t dir = frame - 0x10, color = frame - 0x20;
    {
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = at<uint32_t>(lighting, 8), ctx.ecx = at<uint32_t>(lighting, 4), ctx.edx = at<uint32_t>(lighting, 0);
        Call(0x0006F8D0, {ctx.edx, ctx.ecx, ctx.eax});
        ctx.esp = saved;
    }
    const int32_t count = at<int32_t>(lighting, 0x60);
    at<uint32_t>(frame - 0x24, 0) = 0;
    if (count <= 0) return uint32_t(count);
    int32_t i = 0;
    do {
        for (uint32_t k = 0; k < 0x10; k += 4) {
            at<uint32_t>(dir, k) = at<uint32_t>(lighting, 0x3C + i * 0xC + k);
            at<uint32_t>(color, k) = at<uint32_t>(lighting, 0xC + i * 0x10 + k);
        }
        for (uint32_t k = 0; k < 4; k++) ctx.xmm[0].u[k] = at<uint32_t>(color, k * 4);
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = color, ctx.ecx = dir;
        Call(0x0006F960, {0xFFFFFFFF, dir, color});
        ctx.esp = saved;
        i++;
        at<int32_t>(frame - 0x24, 0) = i;
    } while (i < at<int32_t>(lighting, 0x60));
    return uint32_t(i);
}

// the renderer's default configuration (glConfig at 0x0095e740): its strings, 640 x 480, 60 Hz, the rest cleared
void GLimp_Init() {
    title_global<uint32_t>(0x0095E760) = 0x18;
    title_global<uint32_t>(0x0095E764) = 0x18;
    title_global<uint32_t>(0x0095E774) = title_global<uint32_t>(0x0083EB20);
    title_global<uint32_t>(0x0095E740) = 0x0083C0E8;
    title_global<uint32_t>(0x0095E744) = 0x0083C0D8;
    title_global<uint32_t>(0x0095E748) = 0x0083C0CC;
    title_global<uint32_t>(0x0095E74C) = 0x0083C0A8;
    title_global<uint32_t>(0x0095E750) = 0x0083C0A0;
    title_global<uint32_t>(0x0095E754) = 0x200;
    title_global<uint32_t>(0x0095E758) = 2;
    title_global<uint32_t>(0x0095E75C) = 8;
    title_global<uint32_t>(0x0095E768) = 8;
    title_global<uint32_t>(0x0095E76C) = 0;
    title_global<uint32_t>(0x0095E770) = 0;
    for (uint32_t a = 0x0095E778; a <= 0x0095E7C0; a += 4) title_global<uint32_t>(a) = 0;
    title_global<uint32_t>(0x0095E7C4) = 0x280;
    title_global<uint32_t>(0x0095E7C8) = 0x1E0;
    title_global<uint32_t>(0x0095E7CC) = title_global<uint32_t>(0x0083EB80);
    title_global<uint32_t>(0x0095E7D0) = 0x3C;
    title_global<uint32_t>(0x0095E7D4) = 0;
    title_global<uint32_t>(0x0095E7D8) = 0;
    title_global<uint32_t>(0x0095E7DC) = 0;
}

// the fog pass queued: a scene pushed (nglPushScene 0x62fc0) with no clearing (0x5e430, 0x5e4b0, 0x5e490 each 0), the
// fog's draw R_DrawFogPass (0x45850) put on it as a custom node with the sort key (1, 0.0) kept in the game's frame,
// and the scene popped (0x5e730). Returns its eax
uint32_t R_AddFogPass() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t key = entry - 8;
    at<uint32_t>(key, 0) = 1;
    at<float>(key, 4) = 0.0f;
    SetXmm_tr_main(ctx, 0, 0);
    ctx.esp = key;
    Call(0x00062FC0, {0});
    ctx.esp -= 4;
    Call(0x0005E430, {0});
    ctx.esp -= 4;
    Call(0x0005E4B0, {0});
    ctx.esp -= 4;
    Call(0x0005E490, {0});
    ctx.esp -= 4;
    ctx.eax = key;
    Call(0x00062A10, {0x00045850, 0, key});
    ctx.esp -= 0xC;
    const uint32_t eax = Call(0x0005E730, {});
    ctx.esp = entry;
    return eax;
}

// a portal's winding (+0x18 its points, 16 bytes each, +0x1c their count) against `count` planes (0x14 bytes each:
// the normal and its distance at +0xc): culled (1) when every point lies on or behind one plane, else 0
struct PortalCull {
    uint32_t result;
    uint32_t points_left, plane;  // ecx and edx as the game's code leaves them; eax's point when culled
    bool tested;                  // a point was tested: xmm0 its dot product, xmm1 its last product
    float dot, product;
};
PortalCull R_CullPortal(uint32_t portal, uint32_t count, uint32_t planes) {
    PortalCull r{};
    r.plane = planes;
    if (!count) return r;
    const uint32_t points = at<uint32_t>(portal, 0x18);
    const uint32_t n = at<uint32_t>(portal, 0x1C);
    for (uint32_t left = count; left; left--, r.plane += 0x14) {
        uint32_t p = points, k = n;
        for (; k; k--, p += 0x10) {
            float d = at<float>(p, 8) * at<float>(r.plane, 8);
            float t = at<float>(p, 4) * at<float>(r.plane, 4);
            d = d + t;
            t = at<float>(p, 0) * at<float>(r.plane, 0);
            d = d + t;
            r.tested = true, r.dot = d, r.product = t;
            if (d > at<float>(r.plane, 0xC)) break;
        }
        r.points_left = k;
        if (!k) {
            r.result = 1;
            return r;
        }
    }
    return r;
}

// a filled rectangle drawn with a shader: a quad built in the game's frame (nglInitQuad, its texture the shader,
// corners (x0, y0) and (x1, y1), the color A8R8G8B8 from the four floats at `color` times 255 through _ftol) added to
// the current scene (nglListAddQuad). Returns its eax
uint32_t R_DrawFilledRect(uint32_t color, const uint32_t a[5]) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t quad = entry - 0x64;
    ctx.esp = entry - 0x68;
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    ctx.esp = entry - 0x6C;
    ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DF20, {quad, a[4]});  // nglSetQuadTexture
    ctx.esp = entry - 0x74;
    ctx.eax = a[0], ctx.ecx = quad, ctx.edx = a[1];
    Call(0x0005DED0, {quad, a[0], a[1], a[2], a[3]});  // nglSetQuadRect
    ctx.esp = entry - 0x88;
    uint32_t packed = 0, eax = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) packed <<= 8;
        x87_push(ctx, X87(double(at<float>(color, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::edi, packed}}, {});  // _ftol
        packed |= eax;
    }
    const uint32_t saved_edi = ctx.edi;
    ctx.edi = packed;
    ctx.eax = eax, ctx.edx = quad;
    Call(0x0005DEB0, {quad, packed});  // nglSetQuadColor
    ctx.esp = entry - 0x90;
    ctx.eax = quad;
    const uint32_t r = Call(0x0005E270, {quad});  // nglListAddQuad
    ctx.edi = saved_edi;
    ctx.esp = entry;
    return r;
}

// the default lighting: a directional light down the direction kept at 0x0098bc70 (0, c, c, 0 with c at 0x0083ef70,
// set once) in the default color (0x0098bc60: 0x0083ef64..0x0083ef6c and 0, set once; flags at 0x0098bc80) times the
// constant at 0x0083ef60, and the ambient color the default color times the scale at 0x008db118. Returns the eax
// nglSetAmbientColor leaves
uint32_t R_SetDefaultLighting() {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    uint32_t flags = title_global<uint32_t>(0x0098BC80);
    if (!(flags & 1)) {
        flags |= 1;
        const uint32_t c = title_global<uint32_t>(0x0083EF70);
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t dir[4] = {0, c, c, 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC70 + i * 4) = dir[i];
    }
    if (!(flags & 2)) {
        flags |= 2;
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t col[4] = {title_global<uint32_t>(0x0083EF64), title_global<uint32_t>(0x0083EF68),
                                 title_global<uint32_t>(0x0083EF6C), 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC60 + i * 4) = col[i];
    }
    const uint32_t local = frame - 0x30;
    const float scale = g(0x0083EF60);
    X86Xmm color;
    for (uint32_t i = 0; i < 4; i++) color.f[i] = g(0x0098BC60 + i * 4) * scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local, i * 4) = color.u[i];
    ctx.esp = local;
    ctx.eax = local;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    ctx.xmm[1] = color;
    Call(0x0006F960, {0xFFFFFFFF, 0x0098BC70, local});  // nglAddDirectionalLight
    const float ambient_scale = g(0x008DB118);
    X86Xmm ambient;
    for (uint32_t i = 0; i < 4; i++) ambient.f[i] = g(0x0098BC60 + i * 4) * ambient_scale;
    for (uint32_t slot : {local, frame - 0x20, frame - 0x10})
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(slot, i * 4) = ambient.u[i];
    ctx.esp = frame - 0x3C;
    ctx.eax = ambient.u[0], ctx.ecx = ambient.u[2], ctx.edx = ambient.u[1];
    ctx.xmm[0] = ambient;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = ambient_scale;
    const uint32_t eax = Call(0x0006F8D0, {ambient.u[0], ambient.u[1], ambient.u[2]});  // nglSetAmbientColor
    return eax;
}
}  // namespace

// the stubs this build leaves empty: the cube map shots, the debug lines and strings, slot 26, end of registration
DECOMP_FUNC(00235C50) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235C60) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235F60) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235F70) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00235FD0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0023BA80) { decomp::ReturnCdecl(ctx); }

// RE_ClearScene: eax, ecx and edx the three counts
DECOMP_FUNC(00234CC0) {
    decomp::RE_ClearScene();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E628);
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E60C);
    ctx.edx = decomp::title_global<uint32_t>(0x0095E738);
    decomp::ReturnCdecl(ctx);
}

// R_ClearFrameLists: eax the back end data, ecx 0, edx its view model list's first node field
DECOMP_FUNC(00234CF0) {
    decomp::R_ClearFrameLists();
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBackEnd);
    ctx.ecx = 0;
    ctx.edx = ctx.eax + 0x18;
    decomp::ReturnCdecl(ctx);
}

// RE_SetFarCullDist (dist; cdecl): xmm0 0, xmm1 the distance
DECOMP_FUNC(00235DC0) {
    const float dist = decomp::ArgF(ctx, 0);
    decomp::RE_SetFarCullDist(dist);
    ctx.xmm[0].u[0] = 0, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::Bits(dist), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// RE_GetFarCullDist: the result on the x87 stack; eax the view, xmm0 and xmm1 the view's and the client's distances
DECOMP_FUNC(00235E90) {
    const float result = decomp::RE_GetFarCullDist();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E378);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0x1C), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(decomp::kFarCull), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    x87_push(ctx, result);
    decomp::ReturnCdecl(ctx);
}

// RE_LoadWorldMap: eax the load handle
DECOMP_FUNC(00236230) {
    decomp::RE_LoadWorldMap();
    ctx.eax = decomp::title_global<uint32_t>(0x0095F6B8);
    decomp::ReturnCdecl(ctx);
}

// R_AddViewModelRefEntity (ent; cdecl): eax the node (0 and ecx 0 when the renderer is down), ecx the back end
// data, edx the old last node
DECOMP_FUNC(002387E0) {
    uint32_t last = 0;
    const uint32_t node = decomp::R_AddViewModelRefEntity(decomp::Arg(ctx, 0), last);
    if (!node) {
        ctx.eax = 0, ctx.ecx = 0;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(decomp::kBackEnd), ctx.edx = last;
    }
    decomp::ReturnCdecl(ctx);
}

// R_AddRefEntityToScene (esi the entity, the cell on the stack; cdecl): eax the node, ecx the back end data, edx
// the old last node; eax 0 when the renderer is down
DECOMP_FUNC(00238820) {
    uint32_t last = 0;
    const uint32_t node = decomp::R_AddRefEntityToScene(ctx.esi, decomp::Arg(ctx, 0), last);
    if (!node) {
        ctx.eax = 0;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(decomp::kBackEnd), ctx.edx = last;
    }
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityOrientation (eax the entity, ecx the view, edx the out): ecx 0 after a copy, eax as R_RotateForEntity
// leaves it
DECOMP_FUNC(00238880) {
    const uint32_t type = decomp::at<uint32_t>(ctx.eax, 0x80);
    ctx.eax = decomp::R_SetupEntityOrientation(ctx.eax, ctx.ecx, ctx.edx);
    if (!(type == 1 || type == 2 || type == 0)) ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// Q_PrintStrlen (edx the string): eax the count, edx where it stopped, cl 0
DECOMP_FUNC(00235CC0) {
    uint32_t end = 0;
    ctx.eax = decomp::Q_PrintStrlen(ctx.edx, end);
    ctx.edx = end;
    ctx.ecx &= ~0xFFu;
    decomp::ReturnCdecl(ctx);
}
namespace {
// R_CullPointAndRadius's registers: eax the result, edx whether a plane crossed; xmm0, xmm1 and xmm3 the last
// plane's distance, minus the radius and the last product
void SetCullRegs(X86Context& ctx, const decomp::CullResult& r) {
    ctx.eax = r.result;
    ctx.edx = r.clipped;
    if (r.tested) {
        decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(r.dist));
        decomp::SetXmm_tr_main(ctx, 1, decomp::Bits(r.neg_radius));
        decomp::SetXmm_tr_main(ctx, 3, decomp::Bits(r.product));
    }
}
}  // namespace

// R_CullPointAndRadius (ecx the point, xmm2 the radius)
DECOMP_FUNC(00235890) {
    SetCullRegs(ctx, decomp::R_CullPointAndRadius(ctx.ecx, ctx.xmm[2].f[0]));
    decomp::ReturnCdecl(ctx);
}

// R_CullLocalPointAndRadius (eax the point, xmm2 the radius): the world point on the game's stack, ecx its address
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a point in the entity's space (the matrix at 0x0095e568: its origin, then three axes) put in the world, then culled
// as R_CullPointAndRadius. `local` the world point's three floats (the game's stack); xmm0 and xmm1 as the last
// sums leave them when no plane is tested
static void R_CullLocalPointAndRadius(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00235910 sub esp, 0x0C
    LoadSS(c, 0, R32(c.eax));  // 00235913 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);  // 00235917 mulss xmm0, [0x0095E574]
    LoadSS(c, 1, R32(0x95E58Cu));  // 0023591F movss xmm1, dword ptr [0x0095E58C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);  // 00235927 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0023592C addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E580u));  // 00235930 movss xmm1, dword ptr [0x0095E580]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 00235938 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0023593D addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E568u);  // 00235941 addss xmm0, [0x0095E568]
    LoadSS(c, 1, R32(0x95E590u));  // 00235949 movss xmm1, dword ptr [0x0095E590]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);  // 00235951 mulss xmm1, [eax+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 00235956 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0023595B movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);  // 0023595F mulss xmm0, [0x0095E578]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00235967 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E584u));  // 0023596B movss xmm1, dword ptr [0x0095E584]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 00235973 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00235978 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E56Cu);  // 0023597C addss xmm0, [0x0095E56C]
    LoadSS(c, 1, R32(0x95E594u));  // 00235984 movss xmm1, dword ptr [0x0095E594]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);  // 0023598C mulss xmm1, [eax+0x08]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00235991 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00235997 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);  // 0023599B mulss xmm0, [0x0095E57C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002359A3 addss xmm0, xmm1
    LoadSS(c, 1, R32(0x95E588u));  // 002359A7 movss xmm1, dword ptr [0x0095E588]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 002359AF mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002359B4 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E570u);  // 002359B8 addss xmm0, [0x0095E570]
    c.ecx = c.esp;  // 002359C0 lea ecx, [esp]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002359C3 movss [esp+0x08], xmm0
    CallAt(c, 0x00235890, 0x002359CE);  // 002359C9 call 0x00235890
    c.esp = c.esp + 0xCu;  // 002359CE add esp, 0x0C
    return Ret(c);  // 002359D1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00235910) { decomp::exact::R_CullLocalPointAndRadius(ctx); }

// R_EntityLodDistance (esi the entity): xmm0 the distance, ah the flags of the scale's compare
DECOMP_FUNC(00238750) {
    uint8_t flags = 0;
    uint32_t eax = 0;
    const float lod = decomp::R_EntityLodDistance(ctx.esi, flags, eax);
    ctx.eax = eax;
    ctx.eax = (ctx.eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
    decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(lod));
    decomp::ReturnCdecl(ctx);
}

// R_LodDistanceForRadius (ecx the model, the radius on the stack; cdecl): xmm0 the distance; eax the view origin, or
// eax, ecx and edx the squared differences' lanes 1 to 3 at 0; xmm1 to xmm3 as the game's code leaves them
DECOMP_FUNC(0023EDA0) {
    decomp::LodRegs r{};
    const float lod = decomp::R_LodDistanceForRadius(ctx.ecx, decomp::ArgF(ctx, 0), r);
    using decomp::Bits;
    if (r.zero) {
        ctx.eax = Bits(r.sq[1]), ctx.ecx = Bits(r.sq[2]), ctx.edx = Bits(r.sq[3]);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E680 + i * 4);
        decomp::SetXmm_tr_main(ctx, 2, Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]));
    } else {
        ctx.eax = 0x0095E3A0;
        ctx.xmm[1].f[0] = r.length;
        for (uint32_t i = 1; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E660 + i * 4);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = decomp::title_global<uint32_t>(0x0082E670 + i * 4);
        decomp::SetXmm_tr_main(ctx, 3, Bits(r.xr), Bits(r.sq[1]), Bits(r.sq[2]), Bits(r.sq[3]));
    }
    decomp::SetXmm_tr_main(ctx, 0, Bits(lod));
    decomp::ReturnCdecl(ctx);
}
namespace {
// CM_CellForPoint's registers: eax the cell; ecx the side, xmm0 to xmm3 as the game's code leaves them
void SetCellRegs(X86Context& ctx, int32_t cell, const decomp::CellWalk& w) {
    using decomp::Bits;
    ctx.eax = uint32_t(cell);
    if (w.split) decomp::SetXmm_tr_main(ctx, 2, 0);
    if (w.tested) {
        ctx.ecx = w.side;
        decomp::SetXmm_tr_main(ctx, 0, Bits(w.dist));
        decomp::SetXmm_tr_main(ctx, 1, Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist));
        decomp::SetXmm_tr_main(ctx, 3, Bits(w.product1), Bits(w.product1), Bits(w.product1), Bits(w.product1));
    }
}
}  // namespace

// CM_CellForPoint (edx the point, 16-aligned)
DECOMP_FUNC(0023CC80) {
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(ctx.edx, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_CellForViewOrigin: the view origin (0x0095e240, its x again in lane 3) in a 16-aligned slot of the game's frame,
// edx its address; the world must be loaded (0x0095e608, ri.Error otherwise)
DECOMP_FUNC(0023CD30) {
    using decomp::title_global;
    const uint32_t point = ((ctx.esp - 4) & ~15u) - 0x10;
    const uint32_t x = title_global<uint32_t>(0x0095E240);
    decomp::at<uint32_t>(point, 0) = x;
    decomp::at<uint32_t>(point, 4) = title_global<uint32_t>(0x0095E244);
    decomp::at<uint32_t>(point, 8) = title_global<uint32_t>(0x0095E248);
    decomp::at<uint32_t>(point, 0xC) = x;
    decomp::SetXmm_tr_main(ctx, 1, title_global<uint32_t>(0x0095E244));
    decomp::SetXmm_tr_main(ctx, 0, x, decomp::at<uint32_t>(point, 4), decomp::at<uint32_t>(point, 8), x);
    ctx.eax = title_global<uint32_t>(0x0095E608);
    if (!ctx.eax) {
        const uint32_t saved = ctx.esp;
        ctx.esp = point;
        decomp::Call(title_global<uint32_t>(0x0095E634), {1, 0x0083C4DC});
        ctx.esp = saved;
    }
    ctx.edx = point;
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(point, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFog: eax as the game's code leaves it
DECOMP_FUNC(002369C0) {
    ctx.eax = decomp::R_SetupFog();
    decomp::ReturnCdecl(ctx);
}

// RE_DrawText (font, x, y, text, color, scale, a6, a7, a8; cdecl): RE_DrawTextExt (0x23f570) with -1 and 0 put
// before the last three; eax as it leaves it
DECOMP_FUNC(0023FC30) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = a[2], ctx.ecx = a[1], ctx.edx = a[0];
    ctx.eax = decomp::Call(0x0023F570, {a[0], a[1], a[2], a[3], a[4], a[5], 0xFFFFFFFF, 0, a[6], a[7], a[8]});
    decomp::ReturnCdecl(ctx);
}

// RE_TextHeight (font, scale; cdecl): eax the height's bits
DECOMP_FUNC(00237770) {
    ctx.eax = decomp::RE_TextHeight(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// RE_StretchPic (x, y, w, h, s0, t0, s1, t1, shader; cdecl)
DECOMP_FUNC(002360F0) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::RE_StretchPic(a);
    decomp::ReturnCdecl(ctx);
}

// R_DrawPic (x, y, w, h, shader; cdecl): eax as RE_StretchPic leaves it
DECOMP_FUNC(00237590) {
    ctx.eax = decomp::R_DrawPic(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_SetColor (rgba; cdecl)
DECOMP_FUNC(002361A0) {
    ctx.eax = decomp::RE_SetColor(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_AddCellModels (eax the cell)
DECOMP_FUNC(00243FD0) {
    ctx.eax = decomp::R_AddCellModels(ctx.eax, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_SetInstanceColor (ecx the color, esi the instance): eax the copy, ecx the slot, edx the state
DECOMP_FUNC(0023B2E0) {
    uint32_t state = 0;
    ctx.eax = decomp::R_SetInstanceColor(ctx.ecx, ctx.esi, state);
    ctx.ecx = decomp::title_global<uint32_t>(0x00902908);
    ctx.edx = state;
    decomp::ReturnCdecl(ctx);
}

// R_ApplyCachedLighting (esi the cached lighting): eax the light count
DECOMP_FUNC(0023C380) {
    ctx.eax = decomp::R_ApplyCachedLighting(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// GLimp_Init: eax 0, ecx 8, xmm0 the constant at 0x0083eb80
DECOMP_FUNC(00235AD0) {
    decomp::GLimp_Init();
    ctx.eax = 0, ctx.ecx = 8;
    decomp::SetXmm_tr_main(ctx, 0, decomp::title_global<uint32_t>(0x0083EB80));
    decomp::ReturnCdecl(ctx);
}

// R_AddFogPass: eax as nglPopScene leaves it
DECOMP_FUNC(00045EF0) {
    ctx.eax = decomp::R_AddFogPass();
    decomp::ReturnCdecl(ctx);
}

// R_CullPortal (eax the portal, ecx the plane count, edx the planes): eax 1 when culled, else 0; ecx and edx as the
// loops leave them; xmm0 and xmm1 the last point's dot product and last product
DECOMP_FUNC(00235E30) {
    const decomp::PortalCull r = decomp::R_CullPortal(ctx.eax, ctx.ecx, ctx.edx);
    if (ctx.ecx) {
        if (r.result) ctx.ecx = 0;
        else ctx.ecx = r.points_left;
        ctx.edx = r.plane;
    }
    if (r.tested) {
        decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(r.dot));
        decomp::SetXmm_tr_main(ctx, 1, decomp::Bits(r.product));
    }
    ctx.eax = r.result;
    decomp::ReturnCdecl(ctx);
}

// R_DrawFilledRect (esi the color; x0, y0, x1, y1, shader; cdecl): eax as nglListAddQuad leaves it
DECOMP_FUNC(0023B230) {
    uint32_t a[5];
    for (uint32_t i = 0; i < 5; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::R_DrawFilledRect(ctx.esi, a);
    decomp::ReturnCdecl(ctx);
}

// R_SetDefaultLighting: eax as nglSetAmbientColor leaves it
DECOMP_FUNC(0023CDA0) {
    const uint32_t entry = ctx.esp;
    ctx.eax = decomp::R_SetDefaultLighting();
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// out = a * b (row-major 4x4 floats, row by row, each element summed in the game's order; out may be a or b, read
// as the game's code reads them). Returns the last element and the last product
void myGLMultMatrix(uint32_t a, uint32_t b, uint32_t out, float& last, float& last_product) {
    auto B = [&](uint32_t i) { return at<float>(b, i * 4); };
    for (uint32_t row = 0; row < 4; row++) {
        const uint32_t A = a + row * 16, O = out + row * 16;
        auto R = [&](uint32_t i) { return at<float>(A, i * 4); };
        float t, p;
        t = R(2) * B(8);
        p = B(12) * R(3);
        t = t + p;
        p = B(4) * R(1);
        t = t + p;
        p = R(0) * B(0);
        t = t + p;
        at<float>(O, 0) = t;
        t = R(3) * B(13);
        p = R(1) * B(5);
        t = t + p;
        p = B(9) * R(2);
        t = t + p;
        p = R(0) * B(1);
        t = t + p;
        at<float>(O, 4) = t;
        t = R(3) * B(14);
        p = R(1) * B(6);
        t = t + p;
        p = R(0) * B(2);
        t = t + p;
        p = B(10) * R(2);
        t = t + p;
        at<float>(O, 8) = t;
        p = R(3) * B(15);
        t = B(11) * R(2);
        t = t + p;
        p = R(1) * B(7);
        t = t + p;
        p = B(3) * R(0);
        t = t + p;
        at<float>(O, 0xC) = t;
        last = t, last_product = p;
    }
}
}  // namespace

// myGLMultMatrix (eax a, ecx b, edx out): eax and edx past their last rows (+0x48), xmm0 the last element, xmm1 the
// last product
DECOMP_FUNC(002352C0) {
    float last = 0.0f, product = 0.0f;
    decomp::myGLMultMatrix(ctx.eax, ctx.ecx, ctx.edx, last, product);
    ctx.eax += 0x48, ctx.edx += 0x48;
    ctx.xmm[0].f[0] = last, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = product, ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

}  // namespace

// RE_DrawQuadPic (positions, texture coordinates, shader; cdecl)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// RE_DrawQuadPic: a 2D quad with four free corners added to the current scene (when there is one): the quad built in
// a frame (nglInitQuad 0x5ddb0, the colour 0x0095e6d0 by nglSetQuadColor 0x5deb0), corners 0, 1, 3, 2 from the eight
// position floats and the eight texture coordinates in that order, the shader as its texture, then nglListAddQuad
static void RE_DrawQuadPic(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 00235FF0 mov eax, [0x0090259C]
    c.esp = c.esp - 0x64u;  // 00235FF5 sub esp, 0x64
    if (c.eax != 0) {  // 00235FFA jz 0x002360E5
        c.eax = c.esp;  // 00236000 lea eax, [esp]
        Push(c, c.eax);  // 00236003 push eax
        CallAt(c, 0x0005DDB0, 0x00236009);  // 00236004 call 0x0005DDB0
        c.ecx = R32(0x95E6D0u);  // 00236009 mov ecx, [0x0095E6D0]
        Push(c, c.ecx);  // 0023600F push ecx
        c.edx = c.esp + 0x8u;  // 00236010 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00236014 push edx
        CallAt(c, 0x0005DEB0, 0x0023601A);  // 00236015 call 0x0005DEB0
        c.eax = R32(c.esp + 0x74u);  // 0023601A mov eax, [esp+0x74]
        LoadSS(c, 0, R32(c.eax));  // 0023601E movss xmm0, dword ptr [eax]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00236022 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 00236028 movss xmm0, dword ptr [eax+0x04]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023602D movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 00236033 movss xmm0, dword ptr [eax+0x08]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00236038 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 0023603E movss xmm0, dword ptr [eax+0x0C]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00236043 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 00236049 movss xmm0, dword ptr [eax+0x10]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0023604E movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 00236054 movss xmm0, dword ptr [eax+0x14]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00236059 movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 0023605F movss xmm0, dword ptr [eax+0x18]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00236064 movss [esp+0x34], xmm0
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0023606A movss xmm0, dword ptr [eax+0x1C]
        c.eax = R32(c.esp + 0x78u);  // 0023606F mov eax, [esp+0x78]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00236073 movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(c.eax));  // 00236079 movss xmm0, dword ptr [eax]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023607D movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 00236083 movss xmm0, dword ptr [eax+0x04]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00236088 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023608E movss xmm0, dword ptr [eax+0x08]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00236093 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 00236099 movss xmm0, dword ptr [eax+0x0C]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0023609E movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 002360A4 movss xmm0, dword ptr [eax+0x10]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002360A9 movss [esp+0x50], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002360AF movss xmm0, dword ptr [eax+0x14]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002360B4 movss [esp+0x54], xmm0
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 002360BA movss xmm0, dword ptr [eax+0x18]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002360BF movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002360C5 movss xmm0, dword ptr [eax+0x1C]
        c.eax = R32(c.esp + 0x7Cu);  // 002360CA mov eax, [esp+0x7C]
        c.ecx = c.esp + 0xCu;  // 002360CE lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002360D2 push ecx
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002360D3 movss [esp+0x44], xmm0
        W32(c.esp + 0x70u, c.eax);  // 002360D9 mov [esp+0x70], eax
        CallAt(c, 0x0005E270, 0x002360E2);  // 002360DD call 0x0005E270
        c.esp = c.esp + 0x10u;  // 002360E2 add esp, 0x10
    }
    c.esp = c.esp + 0x64u;  // 002360E5 add esp, 0x64
    return Ret(c);  // 002360E8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00235FF0) { decomp::exact::RE_DrawQuadPic(ctx); }
namespace decomp {

// RE_StretchPicRotate: a 2D picture rotated about its centre added to the current scene (when there is one): the
// angle in degrees to radians (0x0083ed00, 0x0083ecfc) through the game's sine and cosine (0x110f0: eax and ecx the
// two results, the angle on the stack), the quad built in the game's frame (nglInitQuad 0x5ddb0, its texture
// coordinates by nglSetQuadUV 0x5de60, the colour 0x0095e6d0 by nglSetQuadColor 0x5deb0), its four corners the
// half sizes rotated about the centre, the shader as its texture, then nglListAddQuad. `e` is the game's stack
// pointer at entry: the frame is the game's own (e - 0x7c) and each call is made at the game's depth, its arguments
// left on the stack as the game leaves them, so the quad's address (eax at nglListAddQuad, which the game returns)
// is the game's. Returns eax and leaves xmm0 as the game does (0 without a scene)
uint32_t RE_StretchPicRotate(uint32_t args, uint32_t e) {
    if (!title_global<uint32_t>(0x0090259C)) return 0;
    const auto arg = [args](uint32_t i) { return at<uint32_t>(args, i * 4); };
    const auto argf = [args](uint32_t i) { return at<float>(args, i * 4); };
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    // the game's frame: +0 the centre's y, +4 its x, +8 half the width, +0xc and +0x10 the cosine and sine, +0x14
    // half the height, +0x18 the quad
    const uint32_t f = e - 0x7C, quad = f + 0x18;
    float radians = argf(8) * g(0x0083ED00);
    radians = radians * g(0x0083ECFC);
    c.esp = f;
    CallRegs(0x000110F0, {{&X86Context::eax, f + 0x10}, {&X86Context::ecx, f + 0xC}}, {Bits(radians)});
    const float half = g(0x0083EB24);
    const float hw = argf(2) * half;
    const float hh = argf(3) * half;
    const float cx = hw + argf(0);
    const float cy = hh + argf(1);
    at<float>(f, 8) = hw, at<float>(f, 0x14) = hh, at<float>(f, 4) = cx, at<float>(f, 0) = cy;
    c.esp = f - 4;
    Call(0x0005DDB0, {quad});
    c.esp = f - 8;
    Call(0x0005DE60, {quad, arg(4), arg(5), arg(6), arg(7)});
    c.esp = f - 0x1C;
    Call(0x0005DEB0, {quad, title_global<uint32_t>(0x0095E6D0)});
    const float co = at<float>(f, 0xC), si = at<float>(f, 0x10);
    const float hw_c = at<float>(f, 8) * co;
    const float hw_s = at<float>(f, 8) * si;
    const float hh_c = at<float>(f, 0x14) * co;
    const float hh_s = at<float>(f, 0x14) * si;
    const float a = 0.0f - hh_s;
    const float x0 = at<float>(f, 4) - hw_c;
    const float y0 = at<float>(f, 0) - hw_s;
    at<float>(quad, 0) = x0 - a;
    at<float>(quad, 4) = y0 - hh_c;
    float v = hw_c + at<float>(f, 4);
    at<float>(quad, 0x14) = v - a;
    v = hw_s + at<float>(f, 0);
    at<float>(quad, 0x18) = v - hh_c;
    v = a + hw_c;
    const float x3 = v + at<float>(f, 4);
    v = hh_c + hw_s;
    at<uint32_t>(quad, 0x60) = arg(9);
    at<float>(quad, 0x3C) = x3;
    const float y3 = v + at<float>(f, 0);
    at<float>(quad, 0x28) = x0 + a;
    at<float>(quad, 0x2C) = y0 + hh_c;
    at<float>(quad, 0x40) = y3;
    // eax holds the quad and xmm0 `a` at the call; nglListAddQuad may change both
    c.esp = f - 0x24;
    c.eax = quad;
    c.xmm[0].u[0] = Bits(a), c.xmm[0].u[1] = 0, c.xmm[0].u[2] = 0, c.xmm[0].u[3] = 0;
    const uint32_t r = Call(0x0005E270, {quad});
    c.esp = saved;
    return r;
}
}  // namespace

// RE_StretchPicRotate (x, y, w, h, s0, t0, s1, t1, angle, shader; cdecl): eax and xmm0 as the game leaves them
DECOMP_FUNC(00240590) {
    ctx.eax = decomp::RE_StretchPicRotate(ctx.esp + 4, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// R_FindEffectByName: an effect looked up by name in the stream system's effects (Stream_FindEffect 0x290150 on
// 0x0095f630 and the zone manager's (0x0095f638) +0x34, register ebx the name's key), the key built from the name by
// 0x11060 in the game's frame (`e` the stack pointer at entry: the key at e - 0x20, a flag byte at e - 0x24 cleared
// and passed as the word it is part of). Returns the effect
uint32_t R_FindEffectByName(uint32_t name, uint32_t e) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    const uint32_t key = e - 0x20, flag = e - 0x24;
    c.esp = e - 0x28;
    CallRegs(0x00011060, {{&X86Context::eax, name}, {&X86Context::ecx, key}}, {name});
    at<uint8_t>(flag, 0) = 0;
    const uint32_t word = at<uint32_t>(flag, 0);
    const uint32_t effects = title_global<uint32_t>(0x0095F630);
    const uint32_t zones = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    const uint32_t r = CallRegs(0x00290150, {{&X86Context::eax, effects}, {&X86Context::ecx, title_global<uint32_t>(0x0095F638)},
                                             {&X86Context::edx, word}, {&X86Context::ebx, key}},
                                {effects, zones, 0, word});
    c.esp = saved;
    return r;
}
}  // namespace

// R_FindEffectByName: the name in eax; eax the effect
DECOMP_FUNC(0023E680) {
    ctx.eax = decomp::R_FindEffectByName(ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from tr_text.cpp ----
// The renderer's text helpers: fonts found by name, text drawn with a shadow, button tokens in a string, the text
// cursor's tokens, a font file's integer keys and the formatted list text, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A font name is held as the game's short string: 31 characters and its length in the last byte (+0x1f).
namespace decomp {
namespace {

constexpr uint32_t kFtol = 0x001F0BF4;         // _ftol (the x87 top popped into eax)
constexpr uint32_t kStrncpy = 0x001EED80;      // strncpy
constexpr uint32_t kStrchr = 0x001EF5E0;       // strchr
constexpr uint32_t kStricmp = 0x001F1443;      // stricmp
constexpr uint32_t kListAddText = 0x000661C0;  // nglListAddText
constexpr uint32_t kFonts = 0x0095F7E8;        // the renderer's eight fonts (0x20 bytes each, the name first)
constexpr uint32_t kFontHandles = 0x0095F8D4;  // their ngl fonts

// x times 255 (0x83eb8c) at the x87's precision, truncated by _ftol
uint32_t Byte255(float x) {
    x87_push(*t_ctx, X87(double(x) * double(g(0x0083EB8C))));
    return Call(kFtol, {});
}
}  // namespace

// R_FindFont: the index of the font with this name (eax), 8 when none has it. With strip set the name is cut at its
// first '.' (the short string's substring 0x443e0, whose length goes through the strip argument's own slot)
uint32_t R_FindFont(uint32_t name, uint32_t strip_slot) {
    GuestArray<uint32_t, 0x14> frame({});
    const uint32_t len_slot = frame.addr(), buf = frame.addr() + 4, sub = frame.addr() + 0x24;
    Call(0x000442E0, {buf, len_slot, 0x1F, name});  // the short string from the name
    at<uint8_t>(buf, 0x1F) = at<uint8_t>(len_slot, 0);
    if (at<uint8_t>(strip_slot, 0)) {
        const uint32_t len = at<uint8_t>(buf, 0x1F);
        uint32_t dot = 0;
        while (dot < len && at<uint8_t>(buf, dot) != '.') dot++;
        if (dot < len && dot != 0xFFFFFFFF) {
            at<uint8_t>(sub, 0x1F) = 0;
            at<uint8_t>(sub, 0) = 0;
            Call(0x000443E0, {sub, strip_slot, buf, 0, dot, 0x1F});
            at<uint8_t>(sub, 0x1F) = at<uint8_t>(strip_slot, 0);
            for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(buf, i) = at<uint32_t>(sub, i);
        }
    }
    for (uint32_t i = 0; i < 8; i++)
        if (Call(kStricmp, {buf, kFonts + i * 0x20}) == 0) return i;
    return 8;
}

// R_DrawTextWithShadow: text at (x, y) in the default font (0x82d248; none for fonts 7 and 8), first black with the
// colour's alpha, then in the colour (eax, r g b a floats), each byte the colour times 255 through _ftol. The x
// position as a float goes through the y argument's slot, as the game's code leaves it there
uint32_t R_DrawTextWithShadow(uint32_t color, uint32_t args) {
    GuestArray<uint32_t, 1> no_strip({0});
    const uint32_t font_index = R_FindFont(0x0082D248, no_strip.addr());
    const uint32_t font = (font_index == 7 || font_index == 8) ? 0 : title_global<uint32_t>(kFontHandles + font_index * 4);
    const uint32_t text = at<uint32_t>(args, 0), size = at<uint32_t>(args, 0x10), style = at<uint32_t>(args, 0xC);
    const uint32_t fy = Bits(float(int32_t(at<uint32_t>(args, 8))));
    const uint32_t fx = Bits(float(int32_t(at<uint32_t>(args, 4))));
    at<uint32_t>(args, 8) = fx;
    const float r = at<float>(color, 0), gr = at<float>(color, 4), b = at<float>(color, 8), a = at<float>(color, 0xC);
    const uint32_t shadow = Byte255(a) << 24;
    Call(kListAddText, {font, text, fx, fy, style, shadow, size, size});
    uint32_t c = Byte255(a) << 8;
    c = (c | Byte255(r)) << 8;
    c = (c | Byte255(gr)) << 8;
    c |= Byte255(b);
    return Call(kListAddText, {font, text, fx, fy, style, c, size, size});
}

// RE_ParseButtonToken: a "{name}" token in text: the name (out, ebx) looked up as a button (Key_TranslateButtonName
// 0x292ee0, its text written to the first argument's buffer) into *button, the text before the token copied to out
// and *next set past it; true when found. Otherwise out empty, *next the text and *button 0. The end of the token
// goes through the text argument's slot
uint32_t RE_ParseButtonToken(uint32_t eax, uint32_t out, uint32_t args) {
    const uint32_t text = at<uint32_t>(args, 4), next = at<uint32_t>(args, 8), button = at<uint32_t>(args, 0xC);
    auto fail = [&](uint32_t e) {
        at<uint8_t>(out, 0) = 0;
        at<uint32_t>(next, 0) = text;
        at<uint32_t>(button, 0) = 0;
        return e & ~0xFFu;
    };
    if (!text) return fail(eax);
    const uint32_t open = Call(kStrchr, {text, '{'});
    if (!open) return fail(0);
    const uint32_t close = Call(kStrchr, {open, '}'});
    at<uint32_t>(args, 4) = close;
    if (!close) return fail(0);
    uint32_t n = close - open;
    if (n <= 1) return fail(close);
    n--;
    Call(kStrncpy, {out, open + 1, n});
    at<uint8_t>(out + n, 0) = 0;
    const uint32_t found = CallRegs(0x00292EE0, {{&X86Context::eax, out}, {&X86Context::ecx, at<uint32_t>(args, 0)}}, {});
    at<uint32_t>(button, 0) = found;
    if (!found) return fail(0);
    const uint32_t before = open - text;
    Call(kStrncpy, {out, text, before});
    at<uint8_t>(out + before, 0) = 0;
    at<uint32_t>(next, 0) = at<uint32_t>(args, 4) + 1;
    return (next & ~0xFFu) | 1;
}

// R_LayoutTextWithIcons: a run of 16-bit characters (high byte the colour code, low byte the character) laid out
// as text in the shared buffer 0x98b5d8 (*out set to it), at most 255 characters (*count clamped): a new colour code
// as "^" and code + '0'; codes 10, 11 and 12 set the colour (rgb, ebx when given) to the low byte times 0x83eb30;
// codes 13, 16, 17 and 18 (an icon) stop it with *next at that character. The text ends after the last character, or
// at a run of spaces it ends in. *count less the characters used; *next 0 when all were. eax whether it stopped; the
// count argument's slot holds the same
uint32_t R_LayoutTextWithIcons(uint32_t out, uint32_t rgb, uint32_t args, X86Context& ctx) {
    constexpr uint32_t kBuf = 0x0098B5D8;
    const uint32_t text = at<uint32_t>(args, 0), count = at<uint32_t>(args, 4), next = at<uint32_t>(args, 8);
    at<uint32_t>(out, 0) = kBuf;
    if (Wrap(at<uint32_t>(count, 0)) > 0xFF) at<uint32_t>(count, 0) = 0xFF;
    title_global<uint8_t>(kBuf) = 0;
    uint32_t pos = 0, space = 0xFFFFFFFF, i = 0, code_now = 7;
    at<uint32_t>(args, 4) = 0;
    if (Wrap(at<uint32_t>(count, 0)) > 0) {
        const float k = g(0x0083EB30);
        ctx.xmm[0].f[0] = k, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        do {
            const uint16_t ch = at<uint16_t>(text, i * 2);
            const uint32_t code = ch >> 8;
            if (code != code_now) {
                if (code == 0xD || code == 0x10 || code == 0x11 || code == 0x12) {
                    at<uint32_t>(next, 0) = text + i * 2;
                    space = 0xFFFFFFFF;
                    at<uint32_t>(args, 4) = 1;
                    break;
                }
                if (code == 0xA || code == 0xB || code == 0xC) {
                    if (rgb) {
                        const float v = float(int32_t(ch & 0xFF)) * k;
                        at<float>(rgb, (code - 0xA) * 4) = v;
                    }
                    i++;
                    continue;
                }
                title_global<uint8_t>(kBuf + pos) = '^';
                code_now = code;
                pos++;
                title_global<uint8_t>(kBuf + pos) = uint8_t(code + 0x30);
                pos++;
            }
            const uint8_t c = at<uint8_t>(text, i * 2);
            title_global<uint8_t>(kBuf + pos) = c;
            if (c == ' ') {
                if (space == 0xFFFFFFFF) space = pos;
            } else {
                space = 0xFFFFFFFF;
            }
            pos++;
            i++;
        } while (Wrap(i) < Wrap(at<uint32_t>(count, 0)));
    }
    title_global<uint8_t>(kBuf + pos) = 0;
    if (Wrap(space) >= 0) title_global<uint8_t>(kBuf + space) = 0;
    if (i == at<uint32_t>(count, 0)) {
        at<uint32_t>(next, 0) = 0;
    } else {
        at<uint32_t>(next, 0) = text + i * 2;
    }
    at<uint32_t>(count, 0) -= i;
    return at<uint32_t>(args, 4);
}
uint32_t nglGetTextExtent(uint32_t a, uint32_t eax_in);
namespace {

// a call made the way the game's code makes it: the arguments pushed below `esp` (the game's stack depth before its
// pushes), the game's own return address under them (nglListAddText's override looks for 0x23f75f), the registers
// given set for the call only
uint32_t CallFrom(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<RegArg> regs,
                  std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[8] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    const uint32_t result = c.eax;
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3];
    c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6], c.esp = saved[7];
    return result;
}

// the arguments of a call to a function of this file put on the guest stack as the game's code pushes them (below
// `esp`, its return address under them); ctx.esp at that return address for the call's scope. addr() the arguments
class GameCall {
public:
    GameCall(uint32_t esp, uint32_t ret, std::initializer_list<uint32_t> args) : saved_(t_ctx->esp) {
        uint32_t p = esp - uint32_t(args.size()) * 4;
        addr_ = p;
        for (uint32_t v : args) kernel::W32(p, v), p += 4;
        t_ctx->esp = addr_ - 4;
        kernel::W32(t_ctx->esp, ret);
    }
    ~GameCall() { t_ctx->esp = saved_; }
    GameCall(const GameCall&) = delete;
    GameCall& operator=(const GameCall&) = delete;
    uint32_t addr() const { return addr_; }

private:
    uint32_t saved_, addr_ = 0;
};

// an integer the game reads as unsigned: fild, and 2^32 (0x83eb2c) added when negative, stored as a float
float Unsigned(uint32_t v) {
    double d = double(Wrap(v));
    if (Wrap(v) < 0) d = X87(d + double(g(0x0083EB2C)));
    return float(d);
}

void SetXmm0(X86Context& ctx, int r, float v) {
    ctx.xmm[r].f[0] = v, ctx.xmm[r].u[1] = 0, ctx.xmm[r].u[2] = 0, ctx.xmm[r].u[3] = 0;
}
}  // namespace

// RE_DrawTextExt: text (6th argument) at (x, y) in the font found for it at this size (0x95e6b4, given the font and
// the scale times the screen scale 0x8db12c), coloured by the rgba floats (5th argument) as an ARGB word, each times
// 255 through _ftol. Text that begins with a colour code ^1 to ^9 is copied to the frame's buffer and drawn from after
// the code in that colour (the table of 11 colours put in the frame; a ^7 that ends it dropped). Each line is drawn
// at its top: y less its measured height (nglGetTextExtent, unsigned). Text holding a "{...}" token is drawn a piece
// at a time (RE_ParseButtonToken, the buttons' text 0x95f5e0): the text before each token, then the button's picture
// (0x23ec30) drawn as R_DrawPic scaled to the height last measured, or its name as text when it has none, x moved
// past each; the rest after the last token. x goes through its own argument slot. Locals in the game's own frame
// (`entry` the return address), since the calls take their addresses. eax: nglListAddText's, 0 when no font, the
// last token search's when nothing follows the last token, as the game's code leaves it otherwise
uint32_t RE_DrawTextExt(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    constexpr uint32_t kGetIcon = 0x0023EC30, kDrawPic = 0x00237590;
    const uint32_t E = entry;
    const uint32_t x_slot = E + 4, y_slot = E + 8;
    const uint32_t buf = E - 0x400, width = E - 0x43C, height = E - 0x440, next = E - 0x430, button = E - 0x434;
    uint32_t text = at<uint32_t>(E, 0x18);
    if (!text) return ctx.eax;
    at<uint32_t>(E - 0x44C, 0) = ctx.ebx;
    at<uint32_t>(E - 0x450, 0) = ctx.esi;
    uint32_t color = 0;
    const int32_t code = int32_t(int8_t(at<uint8_t>(text, 1))) - 0x30;
    if (at<uint8_t>(text, 0) == '^' && code < 10 && code > 0) {
        uint32_t i = 0;
        uint8_t c;
        do {
            c = at<uint8_t>(text, i);
            at<uint8_t>(buf, i) = c;
            i++;
        } while (c);
        static constexpr uint32_t kColors[11] = {0x0082EACC, 0x0082EADC, 0x0082EAEC, 0x0082EB1C, 0x0082EB0C, 0x0082EB5C,
                                                 0x0082EB4C, 0x0082EB9C, 0x0082EBDC, 0x0082EAFC, 0x0082EBEC};
        for (uint32_t k = 0; k < 11; k++) at<uint32_t>(E - 0x42C + k * 4, 0) = kColors[k];
        color = at<uint32_t>(E - 0x42C + uint32_t(code) * 4, 0);
        text = buf + 2;
        uint32_t len = 0;
        while (at<uint8_t>(buf, len)) len++;
        const uint32_t end = buf + len - 2;
        if (at<uint8_t>(end, 0) == '^' && at<uint8_t>(end, 1) == '7') at<uint8_t>(end, 0) = 0;
    } else {
        color = at<uint32_t>(E, 0x14);
    }
    at<uint32_t>(E - 0x454, 0) = ctx.edi;
    uint32_t argb;
    {
        // the four _ftol calls at the game's depth (ebx, esi, edi pushed)
        const uint32_t saved = ctx.esp;
        ctx.esp = E - 0x454;
        argb = Byte255(at<float>(color, 0xC));
        argb = (argb << 8) | Byte255(at<float>(color, 0));
        argb = (argb << 8) | Byte255(at<float>(color, 4));
        argb = (argb << 8) | Byte255(at<float>(color, 8));
        ctx.esp = saved;
    }
    const float scaled = g(0x008DB12C) * at<float>(E, 0x10);
    SetXmm0(ctx, 0, scaled);
    const uint32_t font_arg = at<uint32_t>(E, 0xC);
    const uint32_t font = CallFrom(E - 0x454, 0x0023F6B7, title_global<uint32_t>(0x0095E6B4),
                                   {{&X86Context::eax, font_arg}}, {font_arg, Bits(scaled)});
    if (!font) return 0;
    // the size again through the x87, kept in the frame (0x10 deeper once ebp is pushed)
    auto size = [&]() {
        const float s = float(X87(double(g(0x008DB12C)) * double(at<float>(E, 0x10))));
        at<float>(E - 0x448, 0) = s;
        return Bits(s);
    };
    // nglGetTextExtent into the frame's width and height; eax at the call the size itself when eax_in is 0
    auto measure = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t eax_in) {
        const uint32_t s = size();
        GameCall call(esp, ret, {font, str, width, height, s, s});
        nglGetTextExtent(call.addr(), eax_in ? eax_in : s);
    };
    // nglListAddText at the line's top: y less the measured height (kept at hf_slot)
    auto draw = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t hf_slot) {
        const uint32_t s = size();
        const float hf = Unsigned(at<uint32_t>(height, 0));
        at<float>(hf_slot, 0) = hf;
        const float top = float(X87(double(at<float>(y_slot, 0)) - double(hf)));
        return CallFrom(esp, ret, kListAddText, {},
                        {font, str, at<uint32_t>(x_slot, 0), Bits(top), 0, argb, s, s});
    };
    // x moved past a measured width
    auto advance = [&]() {
        const float wf = Unsigned(at<uint32_t>(width, 0));
        at<float>(E - 0x444, 0) = wf;
        at<float>(x_slot, 0) = float(X87(double(wf) + double(at<float>(x_slot, 0))));
    };
    auto parse = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t eax_in) {
        const uint32_t buttons = title_global<uint32_t>(0x0095F5E0);
        GameCall call(esp, ret, {buttons, str, next, button});
        return RE_ParseButtonToken(eax_in, buf, call.addr());
    };
    const uint32_t open = CallFrom(E - 0x454, 0x0023F6CC, kStrchr, {}, {text, '{'});
    if (!open || !CallFrom(E - 0x454, 0x0023F6DB, kStrchr, {}, {open, '}'})) {
        measure(E - 0x454, 0x0023F70E, text, 0);
        return draw(E - 0x454, 0x0023F75F, text, E - 0x434);
    }
    measure(E - 0x454, 0x0023F798, 0x0082D6E4, width);
    at<uint32_t>(next, 0) = text;
    uint32_t found = parse(E - 0x454, 0x0023F7B9, text, title_global<uint32_t>(0x0095F5E0));
    if (found & 0xFF) {
        at<uint32_t>(E - 0x458, 0) = ctx.ebp;
        do {
            if (at<uint8_t>(buf, 0)) {
                measure(E - 0x458, 0x0023F7FA, buf, buf);
                draw(E - 0x458, 0x0023F84F, buf, E - 0x444);
                advance();
            }
            const uint32_t name = at<uint32_t>(button, 0);
            if (name) {
                const uint32_t icon = CallFrom(E - 0x458, 0x0023F88D, kGetIcon, {{&X86Context::edx, name}}, {});
                if (icon) {
                    const float ih = Unsigned(at<uint32_t>(icon, 0x14));
                    at<float>(E - 0x444, 0) = ih;
                    at<float>(E - 0x448, 0) = Unsigned(at<uint32_t>(height, 0));
                    SetXmm0(ctx, 0, ih);
                    const float ratio = float(X87(double(at<float>(E - 0x448, 0)) / double(ih)));
                    at<uint32_t>(E - 0x45C, 0) = icon;
                    at<float>(E - 0x448, 0) = ratio;
                    const float h = ih * ratio;
                    SetXmm0(ctx, 0, h);
                    at<float>(E - 0x438, 0) = h;
                    const float iw = Unsigned(at<uint32_t>(icon, 0x10));
                    at<float>(E - 0x444, 0) = iw;
                    const float w = float(X87(double(iw) * double(at<float>(E - 0x448, 0))));
                    const float top = at<float>(y_slot, 0) - h;
                    SetXmm0(ctx, 1, top);
                    CallFrom(E - 0x458, 0x0023F927, kDrawPic, {},
                             {at<uint32_t>(x_slot, 0), Bits(top), Bits(w), Bits(h), icon});
                    const float iw2 = Unsigned(at<uint32_t>(icon, 0x10));
                    at<float>(E - 0x444, 0) = iw2;
                    const double t = X87(double(iw2) * double(at<float>(E - 0x448, 0)));
                    at<float>(x_slot, 0) = float(X87(t + double(at<float>(x_slot, 0))));
                } else {
                    measure(E - 0x458, 0x0023F973, name, width);
                    draw(E - 0x458, 0x0023F9C4, name, E - 0x444);
                    advance();
                }
            }
            found = parse(E - 0x458, 0x0023FA0E, at<uint32_t>(next, 0), at<uint32_t>(next, 0));
        } while (found & 0xFF);
    }
    const uint32_t rest = at<uint32_t>(next, 0);
    if (!rest) return found;
    measure(E - 0x454, 0x0023FA47, rest, width);
    return draw(E - 0x454, 0x0023FA98, rest, E - 0x438);
}
}  // namespace

// R_FindFont (eax the name, strip; ret 4): eax the index
DECOMP_FUNC(0030F2B0) {
    ctx.eax = decomp::R_FindFont(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// R_DrawTextWithShadow (eax the colour; text, x, y, style, size; cdecl): eax as nglListAddText leaves it
DECOMP_FUNC(0023BF30) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the same, a second copy of it
DECOMP_FUNC(0028F740) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_ParseButtonToken (ebx out; button text, text, next, button; ret 0x10): al true when found
DECOMP_FUNC(00296350) {
    ctx.eax = decomp::RE_ParseButtonToken(ctx.eax, ctx.ebx, ctx.esp + 4);
    ctx.esp += 4 + 0x10;
}

// R_LayoutTextWithIcons (eax out, ebx the colour or 0; text, count, next; cdecl): eax whether an icon stopped it
DECOMP_FUNC(002375E0) {
    ctx.eax = decomp::R_LayoutTextWithIcons(ctx.eax, ctx.ebx, ctx.esp + 4, ctx);
    decomp::ReturnCdecl(ctx);
}

// RE_DrawTextExt (x, y, font, scale, colour, text, and five more it does not read; cdecl): eax as the game's code
// leaves it
DECOMP_FUNC(0023F570) {
    ctx.eax = decomp::RE_DrawTextExt(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from tr_view.cpp ----
// The renderer's view setup (tr_main): the projection matrix, the view frustum's planes, the cull planes and portal
// bevels, the model-view orientations of the viewer and of an entity, and a polygon clipped to a plane.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The view parameters (tr.viewParms) are at 0x0095e3a0: +0 the origin, +0xc, +0x18, +0x24 the axis, +0x7c the world
// orientation; +0x124 and +0x128 the fields of view (degrees), +0x134 the projection matrix, +0x178 the frustum
// (four planes of 0x14 bytes: the normal, the distance, the type and the sign bits). The current orientation (tr.or, 0x7c
// bytes: origin, axis, view origin, model matrix) is at 0x0095e568.
namespace decomp {
namespace {
constexpr uint32_t kSinCos = 0x000110F0;     // SinCos (angle; eax the sine, ecx the cosine out)
constexpr uint32_t kMultMatrix = 0x002352C0;  // myGLMultMatrix (eax a, ecx b, edx out)

// an angle of the x87 code: a field of view divided by 0x0083eb60 and times 0x0083ed0c (degrees to radians, halved)
float HalfFovRadians(uint32_t fov) {
    const double d = X87(double(title_global<float>(fov)) / double(g(0x0083EB60)));
    return float(X87(d * double(g(0x0083ED0C))));
}

// tan of a field of view as the x87 code takes it (fptan of the angle times 0x0083ecf0)
float FovTan(uint32_t fov) {
    const double a = X87(double(title_global<float>(fov)) * double(g(0x0083ECF0)));
    return float(std::tan(a));
}

// a * b, then + c, rounded at each step (two statements: no fused multiply-add)
float Mad(float a, float b, float c) {
    const float p = a * b;
    return p + c;
}
}  // namespace

// R_SetupProjection: the projection matrix (0x0095e4d4..0x0095e510) from the fields of view (0x0095e5f8 x,
// 0x0095e5f4 y); the far plane at 0x0095e514 (0x0083eb7c with bit 0 of 0x0095e600 set, else the far-plane cvar
// 0x0095e378's value, 0x0083eb78 for 0), the near value the cvar 0x0095e7e0 times 0x0083ec5c. Returns the near cvar
uint32_t R_SetupProjection(uint32_t& ecx) {
    float zfar;
    if (title_global<uint8_t>(0x0095E600) & 1) {
        zfar = g(0x0083EB7C);
    } else {
        ecx = title_global<uint32_t>(0x0095E378);
        zfar = at<float>(ecx, 0x1C);
        if (zfar == 0.0f) zfar = g(0x0083EB78);
    }
    const uint32_t near_cvar = title_global<uint32_t>(0x0095E7E0);
    const float tx = FovTan(0x0095E5F8);
    title_global<float>(0x0095E514) = zfar;
    const float zn = at<float>(near_cvar, 0x1C) * g(0x0083EC5C);
    for (uint32_t a : {0x0095E4E4u, 0x0095E504u, 0x0095E4D8u, 0x0095E508u, 0x0095E4DCu, 0x0095E4ECu})
        title_global<float>(a) = 0.0f;
    title_global<float>(0x0095E50C) = zn;
    for (uint32_t a : {0x0095E4E0u, 0x0095E4F0u, 0x0095E510u}) title_global<float>(a) = 0.0f;
    float xmin = 0.0f - tx;
    const float width = tx - xmin;
    xmin = xmin + tx;
    const float ty = FovTan(0x0095E5F4);
    float ymin = 0.0f - ty;
    const float height = ty - ymin;
    ymin = ymin + ty;
    const float ih = g(kOne) / height;
    const float two = g(0x0083EBA8);
    title_global<float>(0x0095E4F4) = ymin * ih;
    const float iw = g(kOne) / width;
    title_global<float>(0x0095E4F8) = xmin * iw;
    title_global<float>(0x0095E4D4) = ih * two;
    title_global<float>(0x0095E4E8) = iw * two;
    title_global<float>(0x0095E4FC) = g(0x0083EB34);
    title_global<float>(0x0095E500) = g(0x0083EB34);
    return near_cvar;
}

// R_SetupFrustum: the four side planes of the view frustum (0x0095e518, each 0x14 bytes): each normal the view's
// forward axis times the sine of half the field of view plus a side axis times its cosine (left and right from the
// x field of view and the left axis, then bottom and top from y and the up axis), the distance the normal dot the view
// origin, the type 3 and the sign bits. eax the end of the planes, cl and dl as the game leaves them
void R_SetupFrustum(uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    GuestArray<float, 2> sc({});
    const uint32_t slot = sc.addr();
    const uint32_t vp = 0x0095E3A0;
    auto f = [](uint32_t a) { return title_global<float>(a); };
    auto set = [](uint32_t a, float v) { title_global<float>(a) = v; };
    // sine at slot, cosine at slot + 4
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(HalfFovRadians(vp + 0x124))});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float x0 = f(vp + 0xC) * s, x2 = f(vp + 0x14) * s, x1 = f(vp + 0x10) * s;
        set(0x0095E518, Mad(f(vp + 0x18), c, x0));
        set(0x0095E51C, Mad(f(vp + 0x1C), c, x1));
        set(0x0095E520, Mad(f(vp + 0x20), c, x2));
        const float nc = 0.0f - c;
        set(0x0095E52C, Mad(nc, f(vp + 0x18), x0));
        set(0x0095E530, Mad(nc, f(vp + 0x1C), x1));
        set(0x0095E534, Mad(nc, f(vp + 0x20), x2));
    }
    const float ya = HalfFovRadians(vp + 0x128);
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(ya)});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float y1 = f(vp + 0x10) * s, y0 = f(vp + 0xC) * s, y2 = f(vp + 0x14) * s;
        set(0x0095E540, Mad(f(vp + 0x24), c, y0));
        set(0x0095E544, Mad(f(vp + 0x28), c, y1));
        set(0x0095E548, Mad(f(vp + 0x2C), c, y2));
        const float nc = 0.0f - c;
        set(0x0095E554, Mad(nc, f(vp + 0x24), y0));
        set(0x0095E558, Mad(nc, f(vp + 0x28), y1));
        set(0x0095E55C, Mad(nc, f(vp + 0x2C), y2));
    }
    uint8_t bits = 0;
    for (uint32_t p = 0x0095E518; p < 0x0095E568; p += 0x14) {
        at<uint8_t>(p, 0x10) = 3;
        float d = at<float>(p, 8) * f(vp + 8);
        const float b = at<float>(p, 4) * f(vp + 4);
        d = d + b;
        const float a = f(vp) * at<float>(p, 0);
        d = d + a;
        at<float>(p, 0xC) = d;
        bits = 0;
        if (0.0f > at<float>(p, 0)) bits = 1;
        if (0.0f > at<float>(p, 4)) bits |= 2;
        if (0.0f > at<float>(p, 8)) bits |= 4;
        at<uint8_t>(p, 0x11) = bits;
    }
    eax = 0x0095E570;
    ecx = (ecx & ~0xFFu) | bits;
    edx = (edx & ~0xFFu) | 3;
}

// R_RotateForEntity: an entity's (eax) orientation (esi): its origin (+0xbc) and axis (+0x94), the model matrix
// (+0x3c) its matrix times the view's (edi, its world orientation's matrix at +0xb8), and the view origin (+0x30) the
// view's origin (edi +0) in the entity's axis
void R_RotateForEntity(uint32_t ent, uint32_t orient, uint32_t view) {
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(orient, i * 4) = at<uint32_t>(ent, 0xBC + i * 4);
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(orient, 0xC + i * 4) = at<uint32_t>(ent, 0x94 + i * 4);
    {
        GuestArray<float, 16> m({});
        const uint32_t gm = m.addr();
        for (uint32_t col = 0; col < 3; col++) {
            at<float>(gm, col * 16 + 0) = at<float>(orient, 0xC + col * 12);
            at<float>(gm, col * 16 + 4) = at<float>(orient, 0x10 + col * 12);
            at<float>(gm, col * 16 + 8) = at<float>(orient, 0x14 + col * 12);
            at<float>(gm, col * 16 + 12) = 0.0f;
        }
        for (uint32_t i = 0; i < 3; i++) at<float>(gm, 0x30 + i * 4) = at<float>(orient, i * 4);
        at<float>(gm, 0x3C) = g(kOne);
        CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, view + 0xB8}, {&X86Context::edx, orient + 0x3C}}, {});
    }
    auto o = [&](uint32_t off) { return at<float>(orient, off); };
    const float d0 = at<float>(view, 0) - o(0);
    const float d2 = at<float>(view, 8) - o(8);
    const float d1 = at<float>(view, 4) - o(4);
    float v = o(0xC) * d0;
    float t = o(0x14) * d2;
    v = v + t;
    t = d1 * o(0x10);
    at<float>(orient, 0x30) = v + t;
    v = o(0x1C) * d1;
    t = o(0x18) * d0;
    v = v + t;
    t = d2 * o(0x20);
    at<float>(orient, 0x34) = v + t;
    v = o(0x2C) * d2;
    t = o(0x28) * d1;
    v = v + t;
    t = o(0x24) * d0;
    at<float>(orient, 0x38) = v + t;
}

// R_RotateForViewer: the current orientation (0x0095e568) reset to the identity at the view origin, its model matrix
// the view's transform (the view axis through the camera shake 0x2c9270, thiscall on 0x00964b80, then the origin
// moved into it) times the flip matrix 0x008db150, then copied to the view's world orientation (0x0095e41c)
void R_RotateForViewer() {
    const uint32_t vp = 0x0095E3A0, orient = 0x0095E568;
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(orient + i * 4) = 0;
    const float one = g(kOne);
    title_global<float>(orient + 0xC) = one;
    title_global<float>(orient + 0x1C) = one;
    title_global<float>(orient + 0x2C) = one;
    const float o0 = title_global<float>(vp), o1 = title_global<float>(vp + 4), o2 = title_global<float>(vp + 8);
    title_global<float>(orient + 0x30) = o0;
    title_global<float>(orient + 0x34) = o1;
    title_global<float>(orient + 0x38) = o2;
    GuestArray<float, 12> axis({});
    const uint32_t a = axis.addr();
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(a, r * 16 + i * 4) = title_global<uint32_t>(vp + 0xC + r * 12 + i * 4);
    CallReg(&X86Context::ecx, 0x00964B80, 0x002C9270, {a});
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t r = 0; r < 3; r++) {
        const float x = at<float>(a, r * 16), y = at<float>(a, r * 16 + 4), z = at<float>(a, r * 16 + 8);
        at<float>(gm, r * 4) = x;
        at<float>(gm, 16 + r * 4) = y;
        at<float>(gm, 32 + r * 4) = z;
        float d = z * o2;
        const float b = y * o1;
        d = d + b;
        const float c = x * o0;
        d = d + c;
        at<float>(gm, 48 + r * 4) = 0.0f - d;
    }
    at<float>(gm, 12) = 0.0f;
    at<float>(gm, 28) = 0.0f;
    at<float>(gm, 44) = 0.0f;
    at<float>(gm, 60) = one;
    CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x008DB150}, {&X86Context::edx, orient + 0x3C}}, {});
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(0x0095E41C + i * 4) = title_global<uint32_t>(orient + i * 4);
}

// R_SetupPortalBevels: the view's model-view-projection (the world orientation's model matrix 0x0095e458 times the
// projection 0x0095e4d4), inverted into 0x0095e318 by 0x294610 (eax the matrix, ecx the out), and stored transposed
// at 0x0095e2d8
void R_SetupPortalBevels() {
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t col = 0; col < 4; col++) {
        for (uint32_t row = 0; row < 4; row++) {
            const uint32_t w = 0x0095E458 + row * 16, p = 0x0095E4D4 + col * 4;
            float v = at<float>(w, 0xC) * title_global<float>(p + 0x30);
            float t = at<float>(w, 0) * title_global<float>(p);
            v = v + t;
            t = at<float>(w, 4) * title_global<float>(p + 0x10);
            v = v + t;
            t = title_global<float>(p + 0x20) * at<float>(w, 8);
            at<float>(gm, row * 16 + col * 4) = v + t;
        }
    }
    CallRegs(0x00294610, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x0095E318}}, {});
    for (uint32_t col = 0; col < 4; col++)
        for (uint32_t row = 0; row < 4; row++)
            title_global<uint32_t>(0x0095E2D8 + col * 16 + row * 4) = at<uint32_t>(gm, row * 16 + col * 4);
}
namespace {
// a cull plane's type byte: 0 for a component that is +0 or reads negative as an integer, else 0xc; plus `add`
uint8_t PlaneType(float v, uint8_t add) { return uint8_t((int32_t(Bits(v)) > 0 ? 0xC : 0) + add); }
}  // namespace

// R_SetupCullPlanes: the cull planes when the cull cvar (0x0095e6cc, +0x20) is off or a reset is pending
// (0x008ff018): the view's planes set up again (0x237940), the near plane at 0x0095e29c (the forward axis, its
// distance the axis dot the origin less 0x0083ebf8 and 0x0083eb88; the origin kept at 0x0095e240), the far plane at
// 0x0095e2b0 (the negated axis, at the larger of the far cvar and 0x0095e2cc; none at or below 0x0083eafc), the
// near plane's pointer 0x0095e2c4 (0x0095e4b0 with 0x0095e4a8 set). With the portal cvar (0x0095e6e0) above
// 0x0083eafc, the portal bevels
void R_SetupCullPlanes() {
    if (title_global<uint32_t>(0x008FF018) == 0 && at<uint32_t>(title_global<uint32_t>(0x0095E6CC), 0x20) != 0) return;
    title_global<uint32_t>(0x008FF018) = 0;
    Call(0x00237940, {});
    auto f = [](uint32_t a) { return title_global<float>(a); };
    const float f0 = f(0x0095E3AC), f1 = f(0x0095E3B0), f2 = f(0x0095E3B4);
    title_global<float>(0x0095E29C) = f0;
    title_global<uint8_t>(0x0095E2AC) = PlaneType(f0, 0);
    title_global<float>(0x0095E2A0) = f1;
    title_global<float>(0x0095E244) = f(0x0095E3A4);
    title_global<uint8_t>(0x0095E2AD) = PlaneType(f1, 4);
    title_global<float>(0x0095E2A4) = f2;
    float d = f2 * f(0x0095E3A8);
    float t = f1 * f(0x0095E3A4);
    d = d + t;
    t = f0 * f(0x0095E3A0);
    d = d + t;
    d = d - g(0x0083EBF8);
    d = d - g(0x0083EB88);
    title_global<uint8_t>(0x0095E2AE) = PlaneType(f2, 8);
    title_global<float>(0x0095E248) = f(0x0095E3A8);
    title_global<float>(0x0095E240) = f(0x0095E3A0);
    title_global<float>(0x0095E2A8) = d;
    title_global<uint32_t>(0x0095E2C4) = title_global<uint32_t>(0x0095E4A8) ? 0x0095E4B0 : 0x0095E29C;
    float zfar = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    if (f(0x0095E2CC) > zfar) zfar = f(0x0095E2CC);
    if (zfar > g(0x0083EAFC)) {
        const float m1 = g(0x0083EB34);
        const float b0 = f0 * m1, b1 = f1 * m1, b2 = f2 * m1;
        title_global<float>(0x0095E2B0) = b0;
        title_global<float>(0x0095E2B4) = b1;
        title_global<float>(0x0095E2B8) = b2;
        float e = b2 * f(0x0095E3A8);
        float u = b1 * f(0x0095E3A4);
        e = e + u;
        u = b0 * f(0x0095E3A0);
        e = e + u;
        e = e - zfar;
        e = e - g(0x0083EB88);
        title_global<uint8_t>(0x0095E2C0) = PlaneType(b0, 0);
        title_global<uint8_t>(0x0095E2C1) = PlaneType(b1, 4);
        title_global<uint8_t>(0x0095E2C2) = PlaneType(b2, 8);
        title_global<float>(0x0095E2BC) = e;
        title_global<uint32_t>(0x0095E2C8) = 0x0095E2B0;
    } else {
        title_global<uint32_t>(0x0095E2C8) = 0;
    }
    if (at<float>(title_global<uint32_t>(0x0095E6E0), 0x1C) > g(0x0083EAFC)) R_SetupPortalBevels();
}

}  // namespace

// R_SetupProjection (no arguments): eax the near cvar, ecx the far cvar when it was read
DECOMP_FUNC(00236FB0) {
    ctx.eax = decomp::R_SetupProjection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFrustum (no arguments)
DECOMP_FUNC(0023F130) {
    decomp::R_SetupFrustum(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForEntity (eax the entity, esi the orientation, edi the view)
DECOMP_FUNC(00237120) {
    decomp::R_RotateForEntity(ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForViewer (no arguments): ecx 0 after the copy
DECOMP_FUNC(0023F380) {
    decomp::R_RotateForViewer();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetupPortalBevels and R_SetupCullPlanes (no arguments)
DECOMP_FUNC(002377D0) {
    decomp::R_SetupPortalBevels();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002388C0) {
    decomp::R_SetupCullPlanes();
    decomp::ReturnCdecl(ctx);
}

// R_ClipPolygonToPlane (eax the plane; points, count, out; cdecl): eax the points kept
namespace decomp::exact {
// R_ClipPolygonToPlane: a polygon (`points`, 16 bytes each, `count` points at the pointer) clipped to a plane's front
// (`plane`: the normal and the distance): each point's distance, its side (1 below 0x0083eef4, 0 above
// 0x0083eb88, 2 between). None in front: the count 0, returns 0; none behind: returns the points as they are. Else
// the points kept (in front or on the plane) and the crossings of edges that change side (at most 32) go to `out`;
// the count set to them. Returns out
static void R_ClipPolygonToPlane(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0023BB70 push ebp
    c.ebp = c.esp;  // 0023BB71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023BB73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 0023BB76 sub esp, 0x124
    Push(c, c.ebx);  // 0023BB7C push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0023BB7D mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebx);  // 0023BB80 mov ecx, [ebx]
    Push(c, c.esi);  // 0023BB82 push esi
    Push(c, c.edi);  // 0023BB83 push edi
    c.edi = c.eax;  // 0023BB84 mov edi, eax
    c.eax = 0u;  // 0023BB86 xor eax, eax
    c.edx = 0u;  // 0023BB88 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 0023BB8C mov [esp+0x0C], eax
    if (int32_t(ua) <= 0) goto loc_0023BC1E;  // 0023BB90 jle 0x0023BC1E
    c.esi = R32(c.ebp + 0x8u);  // 0023BB96 mov esi, [ebp+0x08]
    LoadSS(c, 1, R32(0x83EEF4u));  // 0023BB99 movss xmm1, dword ptr [0x0083EEF4]
    LoadSS(c, 2, R32(0x83EB88u));  // 0023BBA1 movss xmm2, dword ptr [0x0083EB88]
    c.esi = c.esi + 0x4u;  // 0023BBA9 add esi, 0x04
    c.esp = c.esp;  // 0023BBAC lea esp, [esp]
loc_0023BBB0:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0023BBB0 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + 0x8u);  // 0023BBB5 mulss xmm0, [edi+0x08]
    LoadSS(c, 3, R32(c.esi - 0x4u));  // 0023BBBA movss xmm3, dword ptr [esi-0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.edi);  // 0023BBBF mulss xmm3, [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0023BBC3 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esi));  // 0023BBC7 movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.edi + 0x4u);  // 0023BBCB mulss xmm3, [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0023BBD0 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xCu);  // 0023BBD4 subss xmm0, [edi+0x0C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + c.edx * 4 + 0xA8u, c.xmm[0].u[0]);  // 0023BBDC movss [esp+edx*4+0xA8], xmm0
    W32(c.esp + c.edx * 4 + 0x20u, 0x2u);  // 0023BBE5 mov dword ptr [esp+edx*4+0x20], 0x02
    if (fa > fb) {  // 0023BBED jbe 0x0023BC02
        c.ecx = R32(c.esp + 0xCu);  // 0023BBEF mov ecx, [esp+0x0C]
        c.ecx = c.ecx + 1u;  // 0023BBF3 inc ecx
        W32(c.esp + c.edx * 4 + 0x20u, 0x1u);  // 0023BBF4 mov dword ptr [esp+edx*4+0x20], 0x01
        W32(c.esp + 0xCu, c.ecx);  // 0023BBFC mov [esp+0x0C], ecx
        goto loc_0023BC10;  // 0023BC00 jmp 0x0023BC10
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0023BC10;  // 0023BC05 jbe 0x0023BC10
    W32(c.esp + c.edx * 4 + 0x20u, 0x0u);  // 0023BC07 mov dword ptr [esp+edx*4+0x20], 0x00
    c.eax = c.eax + 1u;  // 0023BC0F inc eax
loc_0023BC10:
    c.ecx = R32(c.ebx);  // 0023BC10 mov ecx, [ebx]
    c.edx = c.edx + 1u;  // 0023BC12 inc edx
    c.esi = c.esi + 0x10u;  // 0023BC13 add esi, 0x10
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0023BBB0;  // 0023BC18 jl 0x0023BBB0
    if (c.eax != 0) goto loc_0023BC2D;  // 0023BC1C jnz 0x0023BC2D
loc_0023BC1E:
    W32(c.ebx, 0x0u);  // 0023BC1E mov dword ptr [ebx], 0x00
    c.eax = 0u;  // 0023BC24 xor eax, eax
    c.edi = Pop(c);  // 0023BC26 pop edi
    c.esi = Pop(c);  // 0023BC27 pop esi
    c.ebx = Pop(c);  // 0023BC28 pop ebx
    c.esp = c.ebp;  // 0023BC29 mov esp, ebp
    c.ebp = Pop(c);  // 0023BC2B pop ebp
    return Ret(c);  // 0023BC2C ret
loc_0023BC2D:
    c.eax = R32(c.esp + 0xCu);  // 0023BC2D mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0023BC33 jnz 0x0023BC3F
        c.eax = R32(c.ebp + 0x8u);  // 0023BC35 mov eax, [ebp+0x08]
        c.edi = Pop(c);  // 0023BC38 pop edi
        c.esi = Pop(c);  // 0023BC39 pop esi
        c.ebx = Pop(c);  // 0023BC3A pop ebx
        c.esp = c.ebp;  // 0023BC3B mov esp, ebp
        c.ebp = Pop(c);  // 0023BC3D pop ebp
        return Ret(c);  // 0023BC3E ret
    }
    c.eax = R32(c.esp + 0x20u);  // 0023BC3F mov eax, [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0023BC43 movss xmm0, dword ptr [esp+0xA8]
    c.ecx = R32(c.ebp + 0x8u);  // 0023BC4C mov ecx, [ebp+0x08]
    c.esi = R32(c.ebp + 0x10u);  // 0023BC4F mov esi, [ebp+0x10]
    W32(c.esp + c.edx * 4 + 0x20u, c.eax);  // 0023BC52 mov [esp+edx*4+0x20], eax
    W32(c.esp + c.edx * 4 + 0xA8u, c.xmm[0].u[0]);  // 0023BC56 movss [esp+edx*4+0xA8], xmm0
    c.edx = 0u;  // 0023BC5F xor edx, edx
    c.edi = 0u;  // 0023BC61 xor edi, edi
    W32(c.esp + 0xCu, c.edx);  // 0023BC63 mov [esp+0x0C], edx
    c.ecx = c.ecx + 0x8u;  // 0023BC67 add ecx, 0x08
    c.ebx = c.ebx;  // 0023BC6A lea ebx, [ebx]
loc_0023BC70:
    c.eax = R32(c.esp + c.edi * 4 + 0x20u);  // 0023BC70 mov eax, [esp+edi*4+0x20]
    if (c.eax == 0x2u) {  // 0023BC77 jnz 0x0023BC96
        c.eax = R32(c.ecx - 0x8u);  // 0023BC79 mov eax, [ecx-0x08]
        W32(c.esi, c.eax);  // 0023BC7C mov [esi], eax
        c.eax = R32(c.ecx - 0x4u);  // 0023BC7E mov eax, [ecx-0x04]
        W32(c.esi + 0x4u, c.eax);  // 0023BC81 mov [esi+0x04], eax
        c.eax = R32(c.ecx);  // 0023BC84 mov eax, [ecx]
        c.edx = c.edx + 1u;  // 0023BC86 inc edx
        W32(c.esi + 0x8u, c.eax);  // 0023BC87 mov [esi+0x08], eax
        W32(c.esp + 0xCu, c.edx);  // 0023BC8A mov [esp+0x0C], edx
        c.esi = c.esi + 0x10u;  // 0023BC8E add esi, 0x10
        goto loc_0023BD71;  // 0023BC91 jmp 0x0023BD71
    }
    if (c.eax == 0) {  // 0023BC98 jnz 0x0023BCB2
        c.ebx = R32(c.ecx - 0x8u);  // 0023BC9A mov ebx, [ecx-0x08]
        W32(c.esi, c.ebx);  // 0023BC9D mov [esi], ebx
        c.ebx = R32(c.ecx - 0x4u);  // 0023BC9F mov ebx, [ecx-0x04]
        W32(c.esi + 0x4u, c.ebx);  // 0023BCA2 mov [esi+0x04], ebx
        c.ebx = R32(c.ecx);  // 0023BCA5 mov ebx, [ecx]
        c.edx = c.edx + 1u;  // 0023BCA7 inc edx
        W32(c.esi + 0x8u, c.ebx);  // 0023BCA8 mov [esi+0x08], ebx
        W32(c.esp + 0xCu, c.edx);  // 0023BCAB mov [esp+0x0C], edx
        c.esi = c.esi + 0x10u;  // 0023BCAF add esi, 0x10
    }
    c.ebx = R32(c.esp + c.edi * 4 + 0x24u);  // 0023BCB2 mov ebx, [esp+edi*4+0x24]
    if (c.ebx != 0x2u) {  // 0023BCB9 jz 0x0023BD6E
        ua = c.ebx; ub = c.eax;
        c.ebx = R32(c.ebp + 0xCu);  // 0023BCC1 mov ebx, [ebp+0x0C]
        if (ua == ub) goto loc_0023BD71;  // 0023BCC4 jz 0x0023BD71
        c.eax = c.edi + 0x1u;  // 0023BCCA lea eax, [edi+0x01]
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0023BCCD cdq
        { uint32_t ea = (uint32_t)(c.ebx); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x23BCCE, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x23BCCE, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x23BCCE, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0023BCCE idiv [ebx]
        c.eax = R32(c.ebp + 0x8u);  // 0023BCD0 mov eax, [ebp+0x08]
        LoadSS(c, 1, R32(c.esp + c.edi * 4 + 0xA8u));  // 0023BCD3 movss xmm1, dword ptr [esp+edi*4+0xA8]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.edi * 4 + 0xACu);  // 0023BCDC subss xmm1, [esp+edi*4+0xAC]
        LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0xA8u));  // 0023BCE5 movss xmm0, dword ptr [esp+edi*4+0xA8]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0023BCEE divss xmm0, xmm1
        c.esi = c.esi + 0x10u;  // 0023BCF2 add esi, 0x10
        c.edx = c.edx << 4u;  // 0023BCF5 shl edx, 0x04
        c.edx = c.edx + c.eax;  // 0023BCF8 add edx, eax
        c.eax = R32(c.edx);  // 0023BCFA mov eax, [edx]
        W32(c.esp + 0x10u, c.eax);  // 0023BCFC mov [esp+0x10], eax
        c.eax = R32(c.edx + 0x4u);  // 0023BD00 mov eax, [edx+0x04]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0023BD03 movss xmm1, dword ptr [esp+0x10]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx - 0x8u);  // 0023BD09 subss xmm1, [ecx-0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0023BD0E mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx - 0x8u);  // 0023BD12 addss xmm1, [ecx-0x08]
        W32(c.esp + 0x14u, c.eax);  // 0023BD17 mov [esp+0x14], eax
        c.eax = R32(c.edx + 0x8u);  // 0023BD1B mov eax, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0023BD1E mov edx, [edx+0x0C]
        W32(c.esi - 0x10u, c.xmm[1].u[0]);  // 0023BD21 movss [esi-0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 0023BD26 movss xmm1, dword ptr [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx - 0x4u);  // 0023BD2C subss xmm1, [ecx-0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0023BD31 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx - 0x4u);  // 0023BD35 addss xmm1, [ecx-0x04]
        W32(c.esi - 0xCu, c.xmm[1].u[0]);  // 0023BD3A movss [esi-0x0C], xmm1
        W32(c.esp + 0x18u, c.eax);  // 0023BD3F mov [esp+0x18], eax
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 0023BD43 movss xmm1, dword ptr [esp+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 0023BD49 subss xmm1, [ecx]
        W32(c.esp + 0x1Cu, c.edx);  // 0023BD4D mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0xCu);  // 0023BD51 mov edx, [esp+0x0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0023BD55 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx);  // 0023BD59 addss xmm1, [ecx]
        c.edx = c.edx + 1u;  // 0023BD5D inc edx
        ua = c.edx; ub = 0x20u;
        W32(c.esi - 0x8u, c.xmm[1].u[0]);  // 0023BD61 movss [esi-0x08], xmm1
        W32(c.esp + 0xCu, c.edx);  // 0023BD66 mov [esp+0x0C], edx
        if (ua == ub) goto loc_0023BD7F;  // 0023BD6A jz 0x0023BD7F
        goto loc_0023BD71;  // 0023BD6C jmp 0x0023BD71
    }
    c.ebx = R32(c.ebp + 0xCu);  // 0023BD6E mov ebx, [ebp+0x0C]
loc_0023BD71:
    c.eax = R32(c.ebx);  // 0023BD71 mov eax, [ebx]
    c.edi = c.edi + 1u;  // 0023BD73 inc edi
    c.ecx = c.ecx + 0x10u;  // 0023BD74 add ecx, 0x10
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0023BC70;  // 0023BD79 jl 0x0023BC70
loc_0023BD7F:
    c.eax = R32(c.ebp + 0x10u);  // 0023BD7F mov eax, [ebp+0x10]
    c.edi = Pop(c);  // 0023BD82 pop edi
    c.esi = Pop(c);  // 0023BD83 pop esi
    W32(c.ebx, c.edx);  // 0023BD84 mov [ebx], edx
    c.ebx = Pop(c);  // 0023BD86 pop ebx
    c.esp = c.ebp;  // 0023BD87 mov esp, ebp
    c.ebp = Pop(c);  // 0023BD89 pop ebp
    return Ret(c);  // 0023BD8A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023BB70) { decomp::exact::R_ClipPolygonToPlane(ctx); }

// ---- from tr_world.cpp ----
// The renderer's world cells and entities (tr_main): an entity linked into the cells its bounds touch, down the world's
// node tree, the per-frame list of entities each visible cell holds with their bounds, and a point's cell lighting;
// a visible cell's meshes and entities put on the frame's lists, the frame's entities put in the cells they touch, an
// entity's lighting cached or sampled, an entity's and a static model's lighting sampled from the light grid, a
// model's bounds from its meshes' boxes through their bones, a model's bone matrices from their parents, and a cell's
// static model put on the frame's lists; and six small world helpers no code of this build calls (a word read from
// the world file, a plane's sign bits, a box against a plane, a point compare, a cluster bit).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A node of the world's tree: +2 a word, 0xfffe for a node with a plane (else the leaf's cell index, negative for
// none), +4 the plane (a normal and its distance at +0xc, 16-aligned), +8 and +0xc the children. The cells are 0x50
// bytes each: the world (0x0095e608's +0x100) holds their count at +0x18 and the array at +0x1c; a cell's +0x34 the
// list of entities linked to it, +0x38 this frame's entity links.
namespace decomp {
namespace {

// which sides of a node's plane a box (mins, maxs) is on: bit 0 the front (the box's farthest corner along the normal
// at or past the distance), bit 1 the back. The corners chosen lane by lane against the constant 0x0082e680, as the
// game's cmpps (less or equal) does
uint32_t BoxOnPlaneSides(uint32_t plane, uint32_t mins, uint32_t maxs) {
    float n[4], lo[4], hi[4], c[4];
    for (int i = 0; i < 4; i++) {
        n[i] = at<float>(plane, i * 4);
        lo[i] = at<float>(mins, i * 4);
        hi[i] = at<float>(maxs, i * 4);
        c[i] = title_global<float>(0x0082E680 + i * 4);
    }
    float a[3], b[3];
    for (int i = 0; i < 3; i++) {
        const float far = c[i] <= n[i] ? hi[i] : lo[i];
        a[i] = far * n[i];
        const float near = n[i] <= c[i] ? hi[i] : lo[i];
        b[i] = near * n[i];
    }
    float d1 = a[0] + a[1];
    d1 = d1 + a[2];
    float d2 = b[0] + b[1];
    d2 = d2 + b[2];
    const float dist = at<float>(plane, 0xC);
    uint32_t sides = d1 >= dist ? 1 : 0;
    if (dist > d2) sides |= 2;
    return sides;
}

// the cell of an index (0 for one out of range)
uint32_t Cell(int32_t index) {
    const uint32_t world = at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100);
    const uint32_t i = uint32_t(index) < at<uint32_t>(world, 0x18) ? uint32_t(index) : 0;
    return at<uint32_t>(world, 0x1C) + i * 0x50;
}
}  // namespace

// R_LinkEntityToCell: an entity (`ent`, its key `key`) put on a cell's entity list (+0x34; an 8-byte node from the
// pool 0x0095f6d4 by 0x44850: the key, the next) unless it is already first there
void R_LinkEntityToCell(uint32_t ent, uint32_t index, uint32_t key) {
    const uint32_t world = at<uint32_t>(ent, 0x100);
    if (index >= at<uint32_t>(world, 0x18)) index = 0;
    const uint32_t cell = at<uint32_t>(world, 0x1C) + index * 0x50;
    const uint32_t head = at<uint32_t>(cell, 0x34);
    if (head && at<uint32_t>(head, 0) == key) return;
    const uint32_t node = CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F6D4), 0x00044850, {8, 0});
    at<uint32_t>(node, 0) = key;
    at<uint32_t>(node, 4) = at<uint32_t>(cell, 0x34);
    at<uint32_t>(cell, 0x34) = node;
}

// R_LinkEntityToCells_r: an entity linked into every cell its box touches, from `node` down (both sides of a plane
// the box straddles: the front by recursion, then the back)
void R_LinkEntityToCells_r(uint32_t ent, uint32_t node, uint32_t key, uint32_t mins, uint32_t maxs) {
    while (at<uint16_t>(node, 2) == 0xFFFE) {
        const uint32_t sides = BoxOnPlaneSides(at<uint32_t>(node, 4), mins, maxs);
        if (sides == 3) {
            R_LinkEntityToCells_r(ent, at<uint32_t>(node, 8), key, mins, maxs);
            node = at<uint32_t>(node, 0xC);
        } else {
            node = at<uint32_t>(node, 4 + sides * 4);
        }
    }
    const int16_t index = at<int16_t>(node, 2);
    if (index >= 0) CallRegs(0x00236DC0, {{&X86Context::eax, ent}, {&X86Context::ecx, uint32_t(int32_t(index))}, {&X86Context::edi, key}}, {});
}

// R_AddCellEntityLink: an entity added to a cell's (edi) links for this frame (+0x38; 32-byte links from 0x0095e2d0,
// at most 0x100, their count 0x0095e2d4: the entity, mins, maxs, the next), or its link's bounds grown to take in
// mins (ecx) and maxs (edx). Past the limit, the assert 0x42460. Returns the link (eax)
uint32_t R_AddCellEntityLink(uint32_t cell, uint32_t mins, uint32_t maxs, uint32_t ent) {
    int32_t count = title_global<int32_t>(0x0095E2D4);
    if (count >= 0x100) return CallRegs(0x00042460, {{&X86Context::ecx, mins}, {&X86Context::edx, maxs}, {&X86Context::edi, cell}}, {ent});
    for (uint32_t l = at<uint32_t>(cell, 0x38); l; l = at<uint32_t>(l, 0x1C)) {
        if (at<uint32_t>(l, 0) != ent) continue;
        for (uint32_t i = 0; i < 3; i++) {
            if (at<float>(l, 4 + i * 4) > at<float>(mins, i * 4)) at<uint32_t>(l, 4 + i * 4) = at<uint32_t>(mins, i * 4);
            if (at<float>(maxs, i * 4) > at<float>(l, 0x10 + i * 4)) at<uint32_t>(l, 0x10 + i * 4) = at<uint32_t>(maxs, i * 4);
        }
        return l;
    }
    const uint32_t link = title_global<uint32_t>(0x0095E2D0) + uint32_t(count) * 32;
    title_global<int32_t>(0x0095E2D4) = count + 1;
    at<uint32_t>(link, 0) = ent;
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(link, 4 + i * 4) = at<uint32_t>(mins, i * 4);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(link, 0x10 + i * 4) = at<uint32_t>(maxs, i * 4);
    at<uint32_t>(link, 0x1C) = at<uint32_t>(cell, 0x38);
    at<uint32_t>(cell, 0x38) = link;
    return link;
}

// R_AddEntityToCells_r: an entity added to this frame's links of every cell its box touches, from `node` down
void R_AddEntityToCells_r(uint32_t node, uint32_t ent, uint32_t mins, uint32_t maxs) {
    while (at<uint16_t>(node, 2) == 0xFFFE) {
        const uint32_t sides = BoxOnPlaneSides(at<uint32_t>(node, 4), mins, maxs);
        if (sides == 3) {
            R_AddEntityToCells_r(at<uint32_t>(node, 8), ent, mins, maxs);
            node = at<uint32_t>(node, 0xC);
        } else {
            node = at<uint32_t>(node, 4 + sides * 4);
        }
    }
    const int16_t index = at<int16_t>(node, 2);
    if (index >= 0) R_AddCellEntityLink(Cell(index), mins, maxs, ent);
}

// R_GetCellLighting: the light set of the cell a point (eax, 16-aligned) is in: the cell (CM_CellForPoint 0x23cc80,
// edx the point) of the point raised by 0x0083eb94, else raised again by 0x0083ec30; stored at `out` (ecx, or the
// game's own slot without one). The cell's lighting index (its +0x2c's +0x24's +0x28; -1 for none) picks a light set
// from 0x0095f6a0 (+4 on); with none there yet, the ambient colour is set (0x6f8d0: 0, 0, 1.0) and 0 returned
uint32_t R_GetCellLighting(uint32_t point, uint32_t out) {
    GuestArray<float, 8> local({});
    const uint32_t p = local.addr();
    if (!out) out = p + 0x10;
    float v[4];
    for (uint32_t i = 0; i < 4; i++) v[i] = at<float>(point, i * 4);
    const float lift[4] = {0.0f, 0.0f, g(0x0083EB94), 0.0f};
    for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + lift[i];
    for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
    uint32_t cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
    at<uint32_t>(out, 0) = cell;
    if (cell == 0xFFFFFFFFu) {
        const float again[4] = {0.0f, 0.0f, g(0x0083EC30), 0.0f};
        for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + again[i];
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
        cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
        at<uint32_t>(out, 0) = cell;
    }
    cell = at<uint32_t>(out, 0);
    if (cell == 0xFFFFFFFFu) return 0;
    const uint32_t world = title_global<uint32_t>(0x0095F640);
    const uint32_t list = at<uint32_t>(world, 4 + at<uint32_t>(world, 0x1CC) * 4);
    if (cell >= at<uint32_t>(list, 0x1C)) cell = 0;
    const uint32_t c = at<uint32_t>(at<uint32_t>(list, 0x20), cell * 4);
    const uint32_t index = at<uint32_t>(at<uint32_t>(at<uint32_t>(c, 0x2C), 0x24), 0x28);
    if (index == 0xFFFFFFFFu) return 0;
    const uint32_t set = at<uint32_t>(title_global<uint32_t>(0x0095F6A0), 4 + index * 4);
    if (!set) Call(0x0006F8D0, {0, 0, 0x3F800000});
    return set;
}

// R_AddCellEntities: each entity this frame links to the cell (+0x38, linked through +0x1c; +4 the link's bounds)
// still waiting (its +0xec set) that is inside the portal planes (count given) and the view's two planes
// (0x95e2c4, and 0x95e2c8 when there is one) is taken: its flag cleared and its cell index set (+0xf0). A plane is
// 0x14 bytes: the normal, the distance, three bytes choosing each corner's bound
void R_AddCellEntities(uint32_t cell, uint32_t planes, int32_t count) {
    auto inside_xyz = [](uint32_t link, uint32_t p) {
        float d = at<float>(link + at<uint8_t>(p, 0x10), 4) * at<float>(p, 0);
        const float y = at<float>(link + at<uint8_t>(p, 0x11), 4) * at<float>(p, 4);
        d = d + y;
        const float z = at<float>(link + at<uint8_t>(p, 0x12), 4) * at<float>(p, 8);
        d = d + z;
        return !(at<float>(p, 0xC) > d);
    };
    auto inside_zyx = [](uint32_t link, uint32_t p) {
        float d = at<float>(link + at<uint8_t>(p, 0x12), 4) * at<float>(p, 8);
        const float y = at<float>(link + at<uint8_t>(p, 0x11), 4) * at<float>(p, 4);
        d = d + y;
        const float x = at<float>(link + at<uint8_t>(p, 0x10), 4) * at<float>(p, 0);
        d = d + x;
        return !(at<float>(p, 0xC) > d);
    };
    for (uint32_t link = at<uint32_t>(cell, 0x38); link; link = at<uint32_t>(link, 0x1C)) {
        const uint32_t ent = at<uint32_t>(link, 0);
        if (!at<uint8_t>(ent, 0xEC)) continue;
        bool in = true;
        for (int32_t i = 0; i < count && in; i++) in = inside_xyz(link, planes + uint32_t(i) * 0x14);
        if (!in) continue;
        if (!inside_zyx(link, title_global<uint32_t>(0x0095E2C4))) continue;
        const uint32_t far = title_global<uint32_t>(0x0095E2C8);
        if (far && !inside_zyx(link, far)) continue;
        at<uint8_t>(ent, 0xEC) = 0;
        const uint32_t cells = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0x1C);
        at<uint32_t>(at<uint32_t>(link, 0), 0xF0) = uint32_t(Wrap(cell - cells) / 80);
    }
}

// R_AddCellSurfaces: a cell (esi) seen for the first time this frame (+0x30 against 0x95e39c): each of its meshes
// (+0x40 the count, +0x44 the list) put on the frame's lists (nglListAddMesh 0x68850) with the world's matrix (rows
// 0x82e160.. times the scale 0x82e140, the last row 0x82e290), then its entities when entities are drawn
void R_AddCellSurfaces(uint32_t cell, uint32_t planes, uint32_t count) {
    const uint32_t frame = title_global<uint32_t>(0x0095E39C);
    if (at<uint32_t>(cell, 0x30) == frame) return;
    at<uint32_t>(cell, 0x30) = frame;
    GuestArray<uint32_t, 16> m({});
    const float s = g(0x0082E140);
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<float>(m.addr(), r * 0x10 + i * 4) = g(0x0082E160 + r * 0x10 + i * 4) * s;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(m.addr(), 0x30 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
    for (uint32_t i = 0; i < at<uint32_t>(cell, 0x40); i++) {
        const uint32_t k = i < at<uint32_t>(cell, 0x40) ? i : 0;
        Call(0x00068850, {at<uint32_t>(at<uint32_t>(cell, 0x44), k * 4), m.addr(), 0, 0});
    }
    if (at<uint32_t>(title_global<uint32_t>(0x0095E36C), 0x20)) R_AddCellEntities(cell, planes, Wrap(count));
}

// R_AddEntitiesToCells: this frame's entity links cleared (each cell's +0x38, the count 0x95e2d4), then each entity of
// the list 0x8db128 (+4 the first, linked through +0; none when the first is the list's own +8, and the last one, whose
// next is 0, never visited) has its waiting flag (+0xec) cleared. A model entity (+0x80 1), when entities are drawn
// (0x95e234's +0x20, kept on the stack), gets its box: the model's (+0xd4; its +0x38 the bounds, mins at +0, maxs at
// +0x10) times its scale (the x87's sqrt of the largest squared length of its three axis rows, +0x94) plus its origin
// (+0xbc). The box and the model's bounds are the game's stack locals (the slot below the return address aligned down
// to 16, less 0xf0; the box at +0x10, the bounds at +0x30, the flag at +0x48), so with no model, or no bounds, the last
// ones there are used. Outside a portal plane (`count` of them) or the view's two (0x95e2c4, and 0x95e2c8 when there is
// one; as in R_AddCellEntities) the flag is set to 2. Otherwise a box wider than 0x83eb84 on two axes is linked
// nowhere. When the point at +0x120 of its +0xd8 is within that one's radius (+0x12c, less 0x83ece8, past 0x83eafc) of
// its point at +0x140, the entity goes to the cell of that one's leaf (+0x130 in the tree 0x95f6b8; none for a negative
// one) with mins and maxs (x, y, z, x), unless the leaf is a node (0xfffe); otherwise, and for a node, into every cell
// its box touches from the world's top node (+0xc). The flag is then cleared
void R_AddEntitiesToCells(uint32_t frame, uint32_t planes, int32_t count) {
    const uint32_t box = frame + 0x10, bounds = frame + 0x30;
    at<uint32_t>(frame, 0x48) = at<uint32_t>(title_global<uint32_t>(0x0095E234), 0x20);
    for (uint32_t i = 0; i < at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0x18); i++)
        at<uint32_t>(Cell(int32_t(i)), 0x38) = 0;
    title_global<uint32_t>(0x0095E2D4) = 0;
    const uint32_t list = title_global<uint32_t>(0x008DB128);
    uint32_t ent = at<uint32_t>(list, 4);
    uint32_t next = ent ? at<uint32_t>(ent, 0) : 0;
    at<uint32_t>(frame, 0x2C) = next;
    if (ent == list + 8 || !next) return;
    // a plane's distance to the box's corner its bytes choose (+0x10..+0x12), z first or x first; true when outside
    auto outside = [&](uint32_t p, bool zyx) {
        const float x = at<float>(box + at<uint8_t>(p, 0x10), 0) * at<float>(p, 0);
        const float y = at<float>(box + at<uint8_t>(p, 0x11), 0) * at<float>(p, 4);
        const float z = at<float>(box + at<uint8_t>(p, 0x12), 0) * at<float>(p, 8);
        float d;
        if (zyx) {
            d = z + y;
            d = d + x;
        } else {
            d = x + y;
            d = d + z;
        }
        return at<float>(p, 0xC) > d;
    };
    for (;;) {
        at<uint8_t>(ent, 0xEC) = 0;
        if (at<uint32_t>(ent, 0x80) == 1 && at<uint32_t>(frame, 0x48)) {
            float len[3];
            for (uint32_t r = 0; r < 3; r++) {
                float s = at<float>(ent, 0x94 + r * 0xC) * at<float>(ent, 0x94 + r * 0xC);
                const float b = at<float>(ent, 0x98 + r * 0xC) * at<float>(ent, 0x98 + r * 0xC);
                s = s + b;
                const float c = at<float>(ent, 0x9C + r * 0xC) * at<float>(ent, 0x9C + r * 0xC);
                s = s + c;
                len[r] = s;
            }
            float longest = len[0];
            if (len[1] > longest) longest = len[1];
            if (len[2] > longest) longest = len[2];
            const float scale = float(X87(std::sqrt(double(longest))));
            at<float>(frame, 0xC) = scale;
            const uint32_t model = at<uint32_t>(ent, 0xD4);
            if (model) {
                const uint32_t mb = at<uint32_t>(model, 0x38);
                if (mb) {
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, i * 4) = at<uint32_t>(mb, i * 4);
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, 0xC + i * 4) = at<uint32_t>(mb, 0x10 + i * 4);
                }
                for (uint32_t i = 0; i < 6; i++) {
                    float v = at<float>(bounds, i * 4) * scale;
                    v = v + at<float>(ent, 0xBC + (i % 3) * 4);
                    at<float>(box, i * 4) = v;
                }
            }
            float mn[3], mx[3];
            for (uint32_t i = 0; i < 3; i++) mn[i] = at<float>(box, i * 4), mx[i] = at<float>(box, 0xC + i * 4);
            bool out = false;
            for (int32_t i = 0; i < count && !out; i++) out = outside(planes + uint32_t(i) * 0x14, false);
            if (!out) out = outside(title_global<uint32_t>(0x0095E2C4), true);
            if (!out) {
                const uint32_t far = title_global<uint32_t>(0x0095E2C8);
                if (far) out = outside(far, true);
            }
            if (out) {
                at<uint8_t>(ent, 0xEC) = 2;
            } else {
                const float eps = g(0x0083EB84);
                const float dx = mx[0] - mn[0], dy = mx[1] - mn[1];
                bool wide;
                if (dx > eps) {
                    wide = dy > eps || mx[2] - mn[2] > eps;
                } else {
                    wide = dy > eps && mx[2] - mn[2] > eps;
                }
                if (!wide) {
                    const uint32_t light = at<uint32_t>(ent, 0xD8);
                    const float radius = at<float>(light, 0x12C) - g(0x0083ECE8);
                    at<float>(frame, 0x4C) = radius;
                    bool linked = false;
                    if (radius > g(0x0083EAFC)) {
                        float d[4];
                        for (uint32_t i = 0; i < 4; i++) {
                            at<uint32_t>(frame, 0x90 + i * 4) = at<uint32_t>(light, 0x120 + i * 4);
                            const float v = at<float>(light, 0x120 + i * 4) - at<float>(light, 0x140 + i * 4);
                            d[i] = v * v;
                        }
                        float dist = d[0] + d[1];
                        dist = dist + d[2];
                        at<float>(frame, 0xE0) = dist;
                        for (uint32_t i = 1; i < 4; i++) at<float>(frame, 0xE0 + i * 4) = d[i];
                        const float r2 = radius * radius;
                        if (r2 > dist) {
                            const uint32_t tree = title_global<uint32_t>(0x0095F6B8);
                            uint32_t index = at<uint32_t>(light, 0x130);
                            if (index >= at<uint32_t>(tree, 8)) index = 0;
                            const int16_t leaf = at<int16_t>(at<uint32_t>(tree, 0xC) + index * 16, 2);
                            if (uint16_t(leaf) != 0xFFFE) {
                                if (leaf >= 0) {
                                    const uint32_t cell = Cell(leaf);
                                    const uint32_t lo = frame + 0xD0, hi = frame + 0xA0;
                                    const uint32_t lo2 = frame + 0x50, hi2 = frame + 0x80;  // the same, built here first
                                    for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                                    for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                                    R_AddCellEntityLink(cell, lo, hi, ent);
                                }
                                linked = true;
                            }
                        }
                    }
                    if (!linked) {
                        const uint32_t lo = frame + 0xC0, hi = frame + 0xB0;
                        const uint32_t lo2 = frame + 0x70, hi2 = frame + 0x60;  // the same, built here first
                        for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                        for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                        const uint32_t top = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0xC);
                        R_AddEntityToCells_r(top, ent, lo, hi);
                    }
                }
                at<uint8_t>(ent, 0xEC) = 0;
            }
        }
        ent = next;
        if (!ent) return;
        next = at<uint32_t>(ent, 0);
        at<uint32_t>(frame, 0x2C) = next;
        if (!next) return;
    }
}

// R_SetupEntityLighting: an entity's cached lighting (eax: +0 valid, +4 its time left, +8 the origin it was
// sampled at, +0x14 the lights) for an origin (edi): its time less the frame time (0x8ddaa0); still valid and either
// time left or the same origin, the cached lights applied (R_ApplyCachedLighting 0x23c380). Otherwise the origin's
// light grid cell found (0x23e510) and sampled (R_SampleLightGrid 0x242e90), the origin kept and a new time drawn from
// the game's random seed (0x8d5a70) at the x87's precision; the default lighting when no cell. eax as the call left it
uint32_t R_SetupEntityLighting(uint32_t cache, uint32_t origin) {
    GuestArray<uint32_t, 8> frame({});
    const uint32_t cell_out = frame.addr() + 0xC, copy = frame.addr() + 0x10;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(copy, i * 4) = at<uint32_t>(origin, i * 4);
    const float left = at<float>(cache, 4) - g(0x008DDAA0);
    at<float>(cache, 4) = left;
    if (at<uint32_t>(cache, 0)) {
        bool cached = left > g(0x0083EAFC);
        if (!cached)
            cached = at<float>(cache, 8) == at<float>(origin, 0) && at<float>(cache, 0xC) == at<float>(origin, 4) &&
                     at<float>(cache, 0x10) == at<float>(origin, 8);
        if (cached) return CallReg(&X86Context::esi, cache + 0x14, 0x0023C380, {});
    }
    const uint32_t grid = CallRegs(0x0023E510, {{&X86Context::eax, copy}, {&X86Context::ecx, cell_out}}, {});
    if (!grid || Wrap(at<uint32_t>(cell_out, 0)) < 0) return Call(0x0023CDA0, {});
    CallEax(0x00242E90, at<uint32_t>(cell_out, 0), {grid, copy, cache + 0x14});
    uint32_t seed = title_global<uint32_t>(0x008D5A70) * 0x343FD;
    at<uint32_t>(cache, 0) = 1;
    at<uint32_t>(cache, 8) = at<uint32_t>(origin, 0);
    seed += 0x269EC3;
    at<uint32_t>(cache, 0xC) = at<uint32_t>(origin, 4);
    title_global<uint32_t>(0x008D5A70) = seed;
    const uint32_t r = seed >> 17;
    at<uint32_t>(cache, 0x10) = at<uint32_t>(origin, 8);
    const float fr = float(int32_t(r));
    double v = X87(double(fr) * double(g(0x0083F0D4)));
    v = X87(v / double(g(0x0083EBC8)));
    v = X87(v + double(g(0x0083F0D0)));
    at<float>(cache, 4) = float(v);
    return r;
}

// a light grid sample's 5-bit colour channel over 31 (0x83f040), as the game's fild / fmul / fstp at the x87's precision
float GridChannel(uint32_t v) { return float(X87(double(int32_t(v & 0x1F)) * double(g(0x0083F040)))); }

// R_SampleLightGridStatic: a static model's lighting at a point, from the light grid area (0x20 bytes each: +0 the
// origin, +0xc the cell size x and y, +0x14 the width and height in samples, +0x18 the first sample, +0x1c the cell)
// of the cell `cell` in `grid` (+0 the lights, 0x1c bytes each: +0 the origin or direction, +0xc nonzero for a point
// light, +0x10 the colour; +8 the samples; +0x10 the light references, word pairs {light, weight}; +0x18 the areas,
// +0x1c their count); nothing at all without an area. The point's place in the area clamped to its samples; the four
// samples around it (5-bit r, g, b at bits 0, 5, 10) blended bilinearly into the ambient, (r, g, b, 1) at colors +
// 0x30. Each sample's references (count at bits 15-16, the first at bits 17 and up) merged by light, their weights
// times the corner's weight added at the x87's precision and truncated (_ftol). The three strongest, in turn, go to
// directions and colors (16 bytes each): a directional light's 16 bytes as they are, a point light's direction from
// it to the point, normalized (RSQRTSS and a Newton step; 0x82e6a0 for a zero length), w 0; its colour times its
// weight / 65535 (0x83f03c), w 1. The slots left over are zeroed (0x82e680). eax as the game leaves it
uint32_t R_SampleLightGridStatic(uint32_t cell, uint32_t grid, uint32_t point, uint32_t directions, uint32_t colors) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    int32_t found = 0;
    while (found < area_count && at<uint32_t>(at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20, 0x1C) != cell) found++;
    if (found >= area_count) return uint32_t(area_count);
    const uint32_t area = at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20;
    if (!area) return uint32_t(area_count);

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) y = 0, fy = 0.0f;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    corners[1] = corners[0] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    for (int i = 0; i < 3; i++) at<float>(colors, 0x30 + i * 4) = ambient[i];
    at<uint32_t>(colors, 0x3C) = title_global<uint32_t>(0x0082ECB0);

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn
    int32_t n = 0;
    for (; n < (count < 3 ? count : 3); n++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        weight[best] = 0;
        const uint32_t dir = directions + uint32_t(n) * 16;
        if (at<float>(l, 0xC) == 0.0f) {
            uint32_t v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = at<uint32_t>(l, i * 4);
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            const float lo[3] = {at<float>(l, 0), at<float>(l, 4), at<float>(l, 8)};
            float d[3];
            for (int i = 0; i < 3; i++) d[i] = at<float>(point, i * 4) - lo[i];
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 3; i++) at<float>(dir, i * 4) = d[i] * scale;
            at<uint32_t>(dir, 0xC) = title_global<uint32_t>(0x0082ECA0);
        }
        const float w = float(strongest) * g(0x0083F03C);
        float col[3];
        for (int i = 0; i < 3; i++) col[i] = at<float>(l, 0x10 + i * 4) * w;
        const uint32_t out = colors + uint32_t(n) * 16;
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = col[i];
        at<uint32_t>(out, 0xC) = title_global<uint32_t>(0x0082ECB0);
    }
    if (n >= 3) return uint32_t(count);
    for (; n < 3; n++) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(directions + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(colors + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
    }
    return colors + 0x30;
}

// R_SampleLightGrid: an entity's lighting at a point, from the light grid area of the cell `cell` in `grid` (laid out
// as for R_SampleLightGridStatic) into `out` (+0 the ambient, +0xc three lights' colours, 16 bytes each, +0x3c their
// directions, 12 bytes each, +0x60 their count), or into a buffer of its own when `out` is 0 (its address left in
// that argument's stack slot, `out_slot`). Without an area: the ambient (0, 0, 1) set (nglSetAmbientColor 0x6f8d0)
// and given. Otherwise the ambient and the merged light references as in the static sampling; the three strongest,
// in turn, each colour times its weight / 65535 (0x83f03c) with that in w, its direction (a directional light's
// (x, y, z, x) as it is, a point light's from it to the point, normalized as there), both handed to
// nglAddDirectionalLight (0x6f960), and the colour times 0x8db118 added to the ambient; the ambient then set.
// eax as the last call leaves it, or `out` without an area
uint32_t R_SampleLightGrid(uint32_t cell, uint32_t grid, uint32_t point, uint32_t out, uint32_t out_slot) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    uint32_t area = 0;
    for (int32_t i = 0; i < area_count; i++) {
        const uint32_t a = at<uint32_t>(grid, 0x18) + uint32_t(i) * 0x20;
        if (at<uint32_t>(a, 0x1C) == cell) {
            area = a;
            break;
        }
    }
    if (!area) {
        Call(0x0006F8D0, {0, 0, 0x3F800000});  // nglSetAmbientColor
        if (!out) return 0;
        at<uint32_t>(out, 0) = 0;
        at<uint32_t>(out, 4) = 0;
        at<uint32_t>(out, 0x60) = 0;
        at<uint32_t>(out, 8) = title_global<uint32_t>(0x0083EB20);
        return out;
    }

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) fy = 0.0f, y = 0;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[1] = corners[0] + 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    GuestArray<uint32_t, 0x20> own({});
    if (!out) {
        // the game's own buffer, 0x68 below its 16-aligned frame
        at<uint32_t>(out_slot, 0) = ((out_slot - 0x10) & ~15u) - 0x68;
        out = own.addr();
    }
    at<float>(out, 0) = ambient[0];
    at<float>(out, 4) = ambient[1];
    at<uint32_t>(out, 0x60) = 0;
    at<float>(out, 8) = ambient[2];

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn and added to the scene
    for (int32_t k = 0; k < (count < 3 ? count : 3); k++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        weight[best] = 0;
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        const uint32_t n = at<uint32_t>(out, 0x60);
        const uint32_t col = out + n * 16 + 0xC;
        const float w = float(strongest) * g(0x0083F03C);
        for (int i = 0; i < 3; i++) at<float>(col, i * 4) = at<float>(l, 0x10 + i * 4) * w;
        at<float>(col, 0xC) = w;
        const uint32_t dir_out = out + (n * 3 + 0xF) * 4;
        GuestArray<uint32_t, 8> args({});
        const uint32_t dir = args.addr(), color = args.addr() + 0x10;
        const uint32_t v[4] = {at<uint32_t>(l, 0), at<uint32_t>(l, 4), at<uint32_t>(l, 8), at<uint32_t>(l, 0)};
        if (at<float>(l, 0xC) == 0.0f) {
            for (int i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            float d[4];
            for (int i = 0; i < 4; i++) d[i] = at<float>(point, i * 4) - std::bit_cast<float>(v[i]);
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 4; i++) at<float>(dir, i * 4) = d[i] * scale;
        }
        for (int i = 0; i < 4; i++) at<uint32_t>(color, i * 4) = at<uint32_t>(col, i * 4);
        Call(0x0006F960, {0xFFFFFFFF, dir, color});  // nglAddDirectionalLight
        for (int i = 0; i < 3; i++) at<uint32_t>(dir_out, i * 4) = at<uint32_t>(dir, i * 4);
        const float s = g(0x008DB118);
        const float c0 = at<float>(col, 0) * s;
        const float c2 = at<float>(col, 8) * s;
        const float c1 = s * at<float>(col, 4);
        const float sum[3] = {at<float>(out, 0) + c0, at<float>(out, 4) + c1, at<float>(out, 8) + c2};
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = sum[i];
        at<uint32_t>(out, 0x60) = at<uint32_t>(out, 0x60) + 1;
    }
    return Call(0x0006F8D0, {at<uint32_t>(out, 0), at<uint32_t>(out, 4), at<uint32_t>(out, 8)});  // nglSetAmbientColor
}

// R_ModelBoxBounds: a model's bounds (mins, maxs; 0 when it has no meshes, else 1) from each mesh's box (+0x38 the
// count, +0x3c the list; a mesh's +0 maxs, +0x10 mins, +0x28 its bone): all eight corners through the bone's matrix
// (0x40 bytes each in the bone list) and then the axis (ecx, three rows of three), in the game's SSE order
uint32_t R_ModelBoxBounds(uint32_t axis, uint32_t model, uint32_t mins, uint32_t maxs, uint32_t bones) {
    if (!at<uint32_t>(model, 0x38)) return 0;
    for (uint32_t i = 0; i < 3; i++) at<float>(mins, i * 4) = g(0x0082EED0);
    for (uint32_t i = 0; i < 3; i++) at<float>(maxs, i * 4) = g(0x0083EF2C);
    for (uint32_t k = 0; k < at<uint32_t>(model, 0x38); k++) {
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(model, 0x3C), (k < at<uint32_t>(model, 0x38) ? k : 0) * 4);
        const uint32_t bone = (at<uint32_t>(mesh, 0x28) << 6) + bones;
        for (uint32_t c = 0; c < 8; c++) {
            const float x = at<float>(mesh, (c & 1) ? 0 : 0x10);
            const float y = at<float>(mesh, (c & 2) ? 4 : 0x14);
            const float z = at<float>(mesh, (c & 4) ? 8 : 0x18);
            float v[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float a = at<float>(bone, i * 4) * x;
                float t = at<float>(bone, 0x30 + i * 4) + a;
                const float b = at<float>(bone, 0x10 + i * 4) * y;
                t = t + b;
                const float d = at<float>(bone, 0x20 + i * 4) * z;
                t = t + d;
                v[i] = t;
            }
            float o[3];
            for (uint32_t i = 0; i < 3; i++) {
                float t = at<float>(axis, i * 4) * v[0];
                const float b = at<float>(axis, 0x18 + i * 4) * v[2];
                t = t + b;
                const float d = at<float>(axis, 0xC + i * 4) * v[1];
                t = t + d;
                o[i] = t;
            }
            for (uint32_t i = 0; i < 3; i++) {
                if (at<float>(mins, i * 4) > o[i]) at<float>(mins, i * 4) = o[i];
                if (o[i] > at<float>(maxs, i * 4)) at<float>(maxs, i * 4) = o[i];
            }
        }
    }
    return 1;
}

// R_ModelBoneMatrices: a model's bone matrices (four rows of four floats, 0x40 bytes each), worked out in place from
// its first level of detail (the first non-zero pointer from +0x24; its +8 the bone info: +0 the count of local
// transforms, +4 those transforms, 0x30 bytes each, +0x10 the bone count, +0x14 a 12-byte entry per bone with the
// parent's slot at +8). A bone with no parent (negative) gets the rows at 0x0082e160 scaled by 0x0082e140 and the
// origin at 0x0082e290; any other bone its local 3x4 transform times its parent's matrix, rows written before the
// origin is summed (so a bone that is its own parent reads its new rows), sums in the game's SSE order
uint32_t R_ModelBoneMatrices(uint32_t model, uint32_t matrices) {
    uint32_t lod = 0;
    while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
    const uint32_t info = at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    const int32_t count = Wrap(at<uint32_t>(info, 0x10));
    uint32_t i = 0;
    for (; Wrap(i) < count; i++) {
        const uint32_t out = matrices + (i << 6);
        const uint32_t slot = i < at<uint32_t>(info, 0x10) ? i : 0;
        const int32_t parent = Wrap(at<uint32_t>(at<uint32_t>(info, 0x14) + slot * 12, 8));
        if (parent < 0) {
            for (uint32_t r = 0; r < 3; r++) {
                const float s = g(0x0082E140);
                float row[4];
                for (uint32_t j = 0; j < 4; j++) row[j] = g(0x0082E160 + r * 0x10 + j * 4) * s;
                for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = row[j];
            }
            for (uint32_t j = 0; j < 4; j++) at<uint32_t>(out, 0x30 + j * 4) = title_global<uint32_t>(0x0082E290 + j * 4);
            continue;
        }
        const uint32_t bone = i < at<uint32_t>(info, 0) ? i : 0;
        const uint32_t local = bone * 0x30 + at<uint32_t>(info, 4);
        const uint32_t m = (uint32_t(parent) << 6) + matrices;
        float q[9], p[3][4];
        for (uint32_t k = 0; k < 9; k++) q[k] = at<float>(local, k * 4);
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) p[r][j] = at<float>(m, r * 0x10 + j * 4);
        float rows[3][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float a = p[0][j] * q[r * 3];
                const float b = p[1][j] * q[r * 3 + 1];
                const float c = p[2][j] * q[r * 3 + 2];
                float t = a + b;
                t = t + c;
                rows[r][j] = t;
            }
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = rows[r][j];
        // the origin: read after the rows are written, the parent's rows and the last three floats again
        const float q9 = at<float>(local, 0x24), q10 = at<float>(local, 0x28), q11 = at<float>(local, 0x2C);
        float org[4];
        for (uint32_t j = 0; j < 4; j++) {
            const float c = at<float>(m, 0x20 + j * 4) * q11;
            const float b = at<float>(m, 0x10 + j * 4) * q10;
            const float a = at<float>(m, j * 4) * q9;
            float t = at<float>(m, 0x30 + j * 4) + a;
            t = t + b;
            t = t + c;
            org[j] = t;
        }
        for (uint32_t j = 0; j < 4; j++) at<float>(out, 0x30 + j * 4) = org[j];
    }
    return i;
}

// R_AddStaticModel: a cell's static model (eax; +0x68 its model data, whose first level of detail is the first non-zero
// pointer from +0x24, its +8 the bone info with the bone count at +0x10, +0x28 the mesh count and +0x2c the meshes) put
// on the frame's lists. A model of more than 32 bones is left out (eax that level of detail, or its slot's address when
// the first slot is empty). Otherwise its bone matrices worked out into the game's 32 (0x98dc20, built once, guarded by
// bit 0 of 0x98e420) and the lights made ready (0x6f7c0). The lighting state (+0x64): 0 the first time, when the cell
// of its origin (+0x90, the point (x, y, z, x)) is looked for, the origin moved by 0x83f0d8 (-24) and then by 0x83ef04
// (24) when not found; a cell found with a light set gives the light grid's sample into +0 (R_SampleLightGrid, state
// 2); none gives the default ambient (1, 0, 0) at +0, the state 1 when a light set was found for no cell, else 0. State
// 2 applies the cached lighting (R_ApplyCachedLighting 0x23c380). A model whose alpha (+0x9c) is not 1 gets its colour
// (0x98dbe0: 2 and four of the alpha). The frame's scratch memory (0x9025a8, 8-aligned) gets a light state: two words
// cleared, room for 0x902904 slots, the bit of slot 0x902914 set and the lights put in that slot. Then each bone's mesh
// (by bone index, the first for one past the mesh count) that is there goes to nglListAddMesh (0x68850) with its bone
// matrix times the model's (rows +0x6c, +0x78, +0x84 and the origin +0x90; sums in the game's SSE order), the colour
// (or 0) and the light state. eax the bone count (0 when no bone info)
uint32_t R_AddStaticModel(uint32_t inst) {
    const uint32_t model = at<uint32_t>(inst, 0x68);
    auto lod_info = [&]() {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        return at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    };
    {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        const uint32_t first = at<uint32_t>(model, 0x24 + lod * 4);
        const uint32_t info = at<uint32_t>(first, 8);
        // eax: the level of detail, or the address of its slot when the first slot is empty (the game's search
        // leaves its pointer there)
        const uint32_t eax = lod ? model + 0x24 + lod * 4 : first;
        if (info && Wrap(at<uint32_t>(info, 0x10)) > 0x20) return eax;
    }
    if (!(title_global<uint8_t>(0x0098E420) & 1)) {
        title_global<uint32_t>(0x0098E420) |= 1;
        Call(0x00011240, {0x0098DC20, 0x40, 0x20, 0x0001B920});
    }
    // locals the callees read: +0 the origin, +0x10 a raised origin, +0x20 the cell, +0x24 the light state's
    // address, +0x28 the sample's spare slot, +0x40 a mesh's matrix
    GuestArray<uint32_t, 32> frame({});
    const uint32_t point = frame.addr(), raised = point + 0x10, cell = point + 0x20, state = point + 0x24;
    const uint32_t spare = point + 0x28, matrix = point + 0x40;
    R_ModelBoneMatrices(model, 0x0098DC20);
    // the model's matrix: three rows with w 0, the origin with w 1
    uint32_t mrow[4][4];
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t j = 0; j < 3; j++) mrow[r][j] = at<uint32_t>(inst, 0x6C + r * 0xC + j * 4);
        mrow[r][3] = r == 3 ? title_global<uint32_t>(0x0083EB20) : 0;
    }
    const uint32_t lights = Call(0x0006F7C0, {});
    for (uint32_t j = 0; j < 3; j++) at<uint32_t>(point, j * 4) = at<uint32_t>(inst, 0x90 + j * 4);
    at<uint32_t>(point, 0xC) = at<uint32_t>(inst, 0x90);
    const uint32_t lit = at<uint32_t>(inst, 0x64);
    if (!lit) {
        at<uint32_t>(inst, 0x64) = 1;
        uint32_t grid = R_GetCellLighting(point, cell);
        for (uint32_t k = 0; !grid && k < 2; k++) {
            const float lift[4] = {0.0f, 0.0f, g(k ? 0x0083EF04 : 0x0083F0D8), 0.0f};
            for (uint32_t j = 0; j < 4; j++) at<float>(raised, j * 4) = at<float>(point, j * 4) + lift[j];
            grid = R_GetCellLighting(raised, cell);
        }
        if (!grid) at<uint32_t>(inst, 0x64) = 0;
        if (!grid || Wrap(at<uint32_t>(cell, 0)) < 0) {
            at<uint32_t>(inst, 0) = title_global<uint32_t>(0x0083EB20);
            at<uint32_t>(inst, 4) = 0;
            at<uint32_t>(inst, 8) = 0;
        } else {
            R_SampleLightGrid(at<uint32_t>(cell, 0), grid, point, inst, spare);
            at<uint32_t>(inst, 0x64) = 2;
        }
    } else if (lit == 2) {
        CallReg(&X86Context::esi, inst, 0x0023C380, {});
    }
    uint32_t color = 0;
    if (!(at<float>(inst, 0x9C) == g(0x0083EB20))) {
        if (!(title_global<uint8_t>(0x0098E420) & 2)) {
            title_global<uint32_t>(0x0098E420) |= 2;
            title_global<uint32_t>(0x0098DBE0) = 2;
        }
        const uint32_t a = at<uint32_t>(inst, 0x9C);
        for (uint32_t j = 0; j < 4; j++) title_global<uint32_t>(0x0098DBF0 + j * 4) = a;
        color = 0x0098DBE0;
    }
    // the light state in the frame's scratch memory
    const uint32_t s = (title_global<uint32_t>(0x009025A8) + 7) & ~7u;
    at<uint32_t>(state, 0) = s;
    const uint32_t slots = title_global<uint32_t>(0x00902904);
    at<uint32_t>(s, 0) = 0;
    at<uint32_t>(s, 4) = 0;
    const uint32_t mask = at<uint32_t>(s, 0);
    title_global<uint32_t>(0x009025A8) = s + slots * 4 + 8;
    const uint32_t slot = title_global<uint32_t>(0x00902914);
    at<uint32_t>(s, 0) = mask | (1u << (slot & 31));
    at<uint32_t>(s, 4) = at<uint32_t>(s, 4) | 0;
    at<uint32_t>(s, 8 + slot * 4) = lights;
    float m[4][4];
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t j = 0; j < 4; j++) m[r][j] = std::bit_cast<float>(mrow[r][j]);
    for (uint32_t i = 0;; i++) {
        const uint32_t info = lod_info();
        const int32_t count = info ? Wrap(at<uint32_t>(info, 0x10)) : 0;
        if (Wrap(i) >= count) return uint32_t(count);
        const uint32_t k = i < at<uint32_t>(info, 0x28) ? i : 0;
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(info, 0x2C), k * 4);
        if (!mesh) continue;
        const uint32_t bone = 0x0098DC20 + i * 0x40;
        float b[4][4];
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) b[r][j] = at<float>(bone, r * 0x10 + j * 4);
        float out[4][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float z = m[2][j] * b[r][2];
                const float y = m[1][j] * b[r][1];
                const float x = m[0][j] * b[r][0];
                float t = x + y;
                t = t + z;
                out[r][j] = t;
            }
        for (uint32_t j = 0; j < 4; j++) {
            const float z = m[2][j] * b[3][2];
            const float y = m[1][j] * b[3][1];
            const float x = m[0][j] * b[3][0];
            float t = m[3][j] + x;
            t = t + y;
            t = t + z;
            out[3][j] = t;
        }
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(matrix, r * 0x10 + j * 4) = out[r][j];
        Call(0x00068850, {mesh, matrix, color, state});
    }
}

// R_LoadFloat / R_LoadInt (unused): the next four bytes of the world file being read (0x95e6f0 its data, 0x95e7e4
// the read offset, moved past them), as a float or a little-endian int
uint32_t R_LoadWord() {
    const uint32_t off = title_global<uint32_t>(0x0095E7E4), p = title_global<uint32_t>(0x0095E6F0) + off;
    const uint32_t v = uint32_t(at<uint8_t>(p, 0)) | uint32_t(at<uint8_t>(p, 1)) << 8 | uint32_t(at<uint8_t>(p, 2)) << 16 |
                       uint32_t(at<uint8_t>(p, 3)) << 24;
    title_global<uint32_t>(0x0095E7E4) = off + 4;
    return v;
}

// R_PointsDiffer (unused): whether a - b (eax, ecx) is past the epsilon 0x83eb84 on enough axes, in the game's
// order: x and y past it, or z past it with x or y past it
uint32_t R_PointsDiffer(uint32_t a, uint32_t b) {
    const float e = g(0x0083EB84);
    const float dx = at<float>(a, 0) - at<float>(b, 0), dy = at<float>(a, 4) - at<float>(b, 4);
    const float dz = at<float>(a, 8) - at<float>(b, 8);
    if (dx > e) return (dy > e || dz > e) ? 1 : 0;
    return (dy > e && dz > e) ? 1 : 0;
}

// R_SetPlaneSignbits (unused): a plane's distance (+0xc) less 0x83eb88 and its three corner choices (+0x10..+0x12:
// for each axis 0, 4, 8 when its normal's word is 0 or negative as an int, else 12 more)
void R_SetPlaneSignbits(uint32_t plane) {
    const float d = at<float>(plane, 0xC) - g(0x0083EB88);
    at<float>(plane, 0xC) = d;
    for (uint32_t i = 0; i < 3; i++) at<uint8_t>(plane, 0x10 + i) = uint8_t((at<int32_t>(plane, i * 4) <= 0 ? 0 : 12) + i * 4);
}

// R_MarkCluster (unused): a cluster's bit (eax) set in the view's two marks (+0x20 of the given view: +0 and +0x10)
// unless it is negative or already in its mask at +0x20; 1 when set
uint32_t R_MarkCluster(uint32_t cluster, uint32_t view) {
    if (Wrap(cluster) < 0) return 0;
    const uint8_t bit = uint8_t(1u << (cluster & 7));
    const uint32_t vis = at<uint32_t>(view, 0x20), byte = uint32_t(Wrap(cluster) >> 3);
    if (int32_t(at<int8_t>(vis + byte, 0x20)) & bit) return 0;
    at<uint8_t>(vis + byte, 0x10) |= bit;
    at<uint8_t>(vis + byte, 0) |= bit;
    return 1;
}
}  // namespace

// R_LinkEntityToCell (eax the entity, ecx the cell index, edi the key)
DECOMP_FUNC(00236DC0) {
    decomp::R_LinkEntityToCell(ctx.eax, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_LinkEntityToCells_r (entity, node, key, mins, maxs; cdecl)
DECOMP_FUNC(0023D690) {
    using decomp::Arg;
    decomp::R_LinkEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellEntityLink (edi the cell, ecx mins, edx maxs, the entity; cdecl): eax the link
DECOMP_FUNC(0023BA90) {
    ctx.eax = decomp::R_AddCellEntityLink(ctx.edi, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntityToCells_r (node, entity, mins, maxs; cdecl)
DECOMP_FUNC(0023D8F0) {
    using decomp::Arg;
    decomp::R_AddEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_GetCellLighting (eax the point, ecx the cell out or 0): eax the light set
DECOMP_FUNC(0023E510) {
    ctx.eax = decomp::R_GetCellLighting(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_AddCellEntities (cell, planes, count; cdecl)
DECOMP_FUNC(00238AE0) {
    decomp::R_AddCellEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Wrap(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellSurfaces (esi the cell; planes, count; cdecl)
DECOMP_FUNC(0023FEE0) {
    decomp::R_AddCellSurfaces(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntitiesToCells (planes, count; cdecl): its locals in the game's own frame, below the return address
DECOMP_FUNC(0023FFB0) {
    const uint32_t ret = ctx.esp;
    const uint32_t frame = ((ret - 4) & ~15u) - 0xF0;
    const uint32_t planes = decomp::Arg(ctx, 0), count = decomp::Arg(ctx, 1);
    decomp::at<uint32_t>(ret - 4, 0) = ctx.ebp;  // the registers it saves, where the game saves them
    decomp::at<uint32_t>(frame, 8) = ctx.ebx, decomp::at<uint32_t>(frame, 4) = ctx.esi, decomp::at<uint32_t>(frame, 0) = ctx.edi;
    ctx.esp = frame;
    decomp::R_AddEntitiesToCells(frame, planes, decomp::Wrap(count));
    ctx.esp = ret;
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityLighting (eax the cache, edi the origin; cdecl): eax as the last call left it
DECOMP_FUNC(00243770) {
    ctx.eax = decomp::R_SetupEntityLighting(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_SampleLightGrid (eax the cell; grid, point, out; stdcall): eax as the game leaves it
DECOMP_FUNC(00242E90) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGrid(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 0xC);
    ctx.esp += 4 + 0xC;
}

// R_SampleLightGridStatic (eax the cell; grid, point, directions, colors; stdcall): eax as the game leaves it
DECOMP_FUNC(00242730) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGridStatic(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// R_ModelBoxBounds (ecx the axis; model, mins, maxs, bones; cdecl): eax 1, or 0 when no meshes
DECOMP_FUNC(00240F70) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoxBounds(ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_ModelBoneMatrices (model, matrices; cdecl): eax the bone count (0 when none)
DECOMP_FUNC(00241FF0) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoneMatrices(Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddStaticModel (eax the static model): eax the bone count, or as above for one with too many bones
DECOMP_FUNC(002438B0) {
    ctx.eax = decomp::R_AddStaticModel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_LoadFloat: xmm0 the float, eax the new offset, cl and dl the last two bytes
DECOMP_FUNC(00235D40) {
    const uint32_t v = decomp::R_LoadWord();
    ctx.xmm[0].u[0] = v, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.eax = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.ecx = (decomp::title_global<uint32_t>(0x0095E6F0) & ~0xFFu) | (v >> 24);
    ctx.edx = (ctx.edx & ~0xFFu) | ((v >> 16) & 0xFF);
    decomp::ReturnCdecl(ctx);
}

// R_LoadInt: eax the int, ecx the new offset, edx the first byte
DECOMP_FUNC(00235D80) {
    ctx.eax = decomp::R_LoadWord();
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.edx = ctx.eax & 0xFF;
    decomp::ReturnCdecl(ctx);
}

// R_PointsDiffer (eax a, ecx b): eax the answer, xmm0 the epsilon
DECOMP_FUNC(00235DE0) {
    ctx.eax = decomp::R_PointsDiffer(ctx.eax, ctx.ecx);
    ctx.xmm[0].f[0] = decomp::g(0x0083EB84), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetPlaneSignbits (eax the plane): xmm0 the new distance
DECOMP_FUNC(00235EC0) {
    decomp::R_SetPlaneSignbits(ctx.eax);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0xC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 8) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x12);
    ctx.edx = (decomp::at<uint32_t>(ctx.eax, 4) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x11);
    decomp::ReturnCdecl(ctx);
}

// R_BoxBehindPlane (eax the plane, ecx the box): eax the answer
namespace decomp::exact {
// R_BoxBehindPlane (unused): whether a box's (ecx) corner the plane (eax) chooses is behind it (z + y, then x, in
// the game's order)
static void R_BoxBehindPlane(X86Context& c) {
    c.edx = uint32_t(R8(c.eax + 0x12u));  // 00235F10 movzx edx, byte ptr [eax+0x12]
    LoadSS(c, 0, R32(c.edx + c.ecx * 1));  // 00235F14 movss xmm0, dword ptr [edx+ecx*1]
    c.edx = uint32_t(R8(c.eax + 0x11u));  // 00235F19 movzx edx, byte ptr [eax+0x11]
    LoadSS(c, 1, R32(c.edx + c.ecx * 1));  // 00235F1D movss xmm1, dword ptr [edx+ecx*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 00235F22 mulss xmm1, [eax+0x04]
    c.edx = uint32_t(R8(c.eax + 0x10u));  // 00235F27 movzx edx, byte ptr [eax+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);  // 00235F2B mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00235F30 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + c.ecx * 1));  // 00235F34 movss xmm1, dword ptr [edx+ecx*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);  // 00235F39 mulss xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00235F3D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00235F41 movss xmm1, dword ptr [eax+0x0C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00235F49 jbe 0x00235F51
        c.eax = 0x1u;  // 00235F4B mov eax, 0x01
        return Ret(c);  // 00235F50 ret
    }
    c.eax = 0u;  // 00235F51 xor eax, eax
    return Ret(c);  // 00235F53 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00235F10) { decomp::exact::R_BoxBehindPlane(ctx); }

// R_MarkCluster (eax the cluster; view; cdecl): eax 1 when marked
DECOMP_FUNC(00236410) {
    const uint32_t cluster = ctx.eax;
    ctx.eax = decomp::R_MarkCluster(cluster, decomp::Arg(ctx, 0));
    ctx.edx = 1u << (cluster & 7);
    ctx.ecx = decomp::Wrap(cluster) < 0 ? (cluster & 7) : decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x20);
    decomp::ReturnCdecl(ctx);
}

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

// R_EmptyUnused_2349D0 (002349D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349E0 (002349E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349F0 (002349F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_234CA0 (00234CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_234CB0 (00234CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A30 (00235A30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A30(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A40 (00235A40): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A40(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A50 (00235A50): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A50(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A60 (00235A60): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A60(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235AC0 (00235AC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235AC0(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235BF0 (00235BF0)
void GLimp_EmptyUnused_235BF0(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235C00 (00235C00)
void GLimp_EmptyUnused_235C00(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235C10 (00235C10)
void GLimp_EmptyUnused_235C10(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C70 (00235C70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C70(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C80 (00235C80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C80(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C90 (00235C90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C90(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235CA0 (00235CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235CB0 (00235CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235D20 (00235D20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D20(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235D30 (00235D30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D30(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235F80 (00235F80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F80(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235F90 (00235F90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F90(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FA0 (00235FA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FB0 (00235FB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FC0 (00235FC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FC0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236210 (00236210): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236210(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236220 (00236220): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236220(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236260 (00236260): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236260(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2363D0 (002363D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2363D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364D0 (002364D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364E0 (002364E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364F0 (002364F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236520 (00236520): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236520(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236530 (00236530): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236530(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236540 (00236540): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236540(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366D0 (002366D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366E0 (002366E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366F0 (002366F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236700 (00236700): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236700(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236710 (00236710): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236710(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236720 (00236720): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236720(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236730 (00236730): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236730(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236740 (00236740): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236740(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236750 (00236750): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236750(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236760 (00236760): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236760(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236770 (00236770): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236770(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236780 (00236780): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236780(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236790 (00236790): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236790(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367A0 (002367A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367A0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367B0 (002367B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367B0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367C0 (002367C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236820 (00236820): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236820(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236830 (00236830): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236830(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236840 (00236840): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236840(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236850 (00236850): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236850(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_237CC0 (00237CC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_237CC0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_23A1A0 (0023A1A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_23A1A0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_247B10 (00247B10): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B10(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_247B20 (00247B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B20(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483B0 (002483B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483B0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483C0 (002483C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483D0 (002483D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483E0 (002483E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483F0 (002483F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_248400 (00248400): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248400(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_248560 (00248560): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248560(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002349D0) { decomp::R_EmptyUnused_2349D0(ctx); }
DECOMP_FUNC(002349E0) { decomp::R_EmptyUnused_2349E0(ctx); }
DECOMP_FUNC(002349F0) { decomp::R_EmptyUnused_2349F0(ctx); }
DECOMP_FUNC(00234CA0) { decomp::R_EmptyUnused_234CA0(ctx); }
DECOMP_FUNC(00234CB0) { decomp::R_EmptyUnused_234CB0(ctx); }
DECOMP_FUNC(00235A30) { decomp::R_EmptyUnused_235A30(ctx); }
DECOMP_FUNC(00235A40) { decomp::R_EmptyUnused_235A40(ctx); }
DECOMP_FUNC(00235A50) { decomp::R_EmptyUnused_235A50(ctx); }
DECOMP_FUNC(00235A60) { decomp::R_EmptyUnused_235A60(ctx); }
DECOMP_FUNC(00235AC0) { decomp::R_EmptyUnused_235AC0(ctx); }
DECOMP_FUNC(00235BF0) { decomp::GLimp_EmptyUnused_235BF0(ctx); }
DECOMP_FUNC(00235C00) { decomp::GLimp_EmptyUnused_235C00(ctx); }
DECOMP_FUNC(00235C10) { decomp::GLimp_EmptyUnused_235C10(ctx); }
DECOMP_FUNC(00235C70) { decomp::R_EmptyUnused_235C70(ctx); }
DECOMP_FUNC(00235C80) { decomp::R_EmptyUnused_235C80(ctx); }
DECOMP_FUNC(00235C90) { decomp::R_EmptyUnused_235C90(ctx); }
DECOMP_FUNC(00235CA0) { decomp::R_EmptyUnused_235CA0(ctx); }
DECOMP_FUNC(00235CB0) { decomp::R_EmptyUnused_235CB0(ctx); }
DECOMP_FUNC(00235D20) { decomp::R_EmptyUnused_235D20(ctx); }
DECOMP_FUNC(00235D30) { decomp::R_EmptyUnused_235D30(ctx); }
DECOMP_FUNC(00235F80) { decomp::R_EmptyUnused_235F80(ctx); }
DECOMP_FUNC(00235F90) { decomp::R_EmptyUnused_235F90(ctx); }
DECOMP_FUNC(00235FA0) { decomp::R_EmptyUnused_235FA0(ctx); }
DECOMP_FUNC(00235FB0) { decomp::R_EmptyUnused_235FB0(ctx); }
DECOMP_FUNC(00235FC0) { decomp::R_EmptyUnused_235FC0(ctx); }
DECOMP_FUNC(00236210) { decomp::R_EmptyUnused_236210(ctx); }
DECOMP_FUNC(00236220) { decomp::R_EmptyUnused_236220(ctx); }
DECOMP_FUNC(00236260) { decomp::R_EmptyUnused_236260(ctx); }
DECOMP_FUNC(002363D0) { decomp::R_EmptyUnused_2363D0(ctx); }
DECOMP_FUNC(002364D0) { decomp::R_EmptyUnused_2364D0(ctx); }
DECOMP_FUNC(002364E0) { decomp::R_EmptyUnused_2364E0(ctx); }
DECOMP_FUNC(002364F0) { decomp::R_EmptyUnused_2364F0(ctx); }
DECOMP_FUNC(00236520) { decomp::R_EmptyUnused_236520(ctx); }
DECOMP_FUNC(00236530) { decomp::R_EmptyUnused_236530(ctx); }
DECOMP_FUNC(00236540) { decomp::R_EmptyUnused_236540(ctx); }
DECOMP_FUNC(002366D0) { decomp::R_EmptyUnused_2366D0(ctx); }
DECOMP_FUNC(002366E0) { decomp::R_EmptyUnused_2366E0(ctx); }
DECOMP_FUNC(002366F0) { decomp::R_EmptyUnused_2366F0(ctx); }
DECOMP_FUNC(00236700) { decomp::R_EmptyUnused_236700(ctx); }
DECOMP_FUNC(00236710) { decomp::R_EmptyUnused_236710(ctx); }
DECOMP_FUNC(00236720) { decomp::R_EmptyUnused_236720(ctx); }
DECOMP_FUNC(00236730) { decomp::R_EmptyUnused_236730(ctx); }
DECOMP_FUNC(00236740) { decomp::R_EmptyUnused_236740(ctx); }
DECOMP_FUNC(00236750) { decomp::R_EmptyUnused_236750(ctx); }
DECOMP_FUNC(00236760) { decomp::R_EmptyUnused_236760(ctx); }
DECOMP_FUNC(00236770) { decomp::R_EmptyUnused_236770(ctx); }
DECOMP_FUNC(00236780) { decomp::R_EmptyUnused_236780(ctx); }
DECOMP_FUNC(00236790) { decomp::R_EmptyUnused_236790(ctx); }
DECOMP_FUNC(002367A0) { decomp::R_EmptyUnused_2367A0(ctx); }
DECOMP_FUNC(002367B0) { decomp::R_EmptyUnused_2367B0(ctx); }
DECOMP_FUNC(002367C0) { decomp::R_EmptyUnused_2367C0(ctx); }
DECOMP_FUNC(00236820) { decomp::R_EmptyUnused_236820(ctx); }
DECOMP_FUNC(00236830) { decomp::R_EmptyUnused_236830(ctx); }
DECOMP_FUNC(00236840) { decomp::R_EmptyUnused_236840(ctx); }
DECOMP_FUNC(00236850) { decomp::R_EmptyUnused_236850(ctx); }
DECOMP_FUNC(00237CC0) { decomp::R_EmptyUnused_237CC0(ctx); }
DECOMP_FUNC(0023A1A0) { decomp::R_EmptyUnused_23A1A0(ctx); }
DECOMP_FUNC(00247B10) { decomp::R_EmptyUnused_247B10(ctx); }
DECOMP_FUNC(00247B20) { decomp::R_EmptyUnused_247B20(ctx); }
DECOMP_FUNC(002483B0) { decomp::R_EmptyUnused_2483B0(ctx); }
DECOMP_FUNC(002483C0) { decomp::R_EmptyUnused_2483C0(ctx); }
DECOMP_FUNC(002483D0) { decomp::R_EmptyUnused_2483D0(ctx); }
DECOMP_FUNC(002483E0) { decomp::R_EmptyUnused_2483E0(ctx); }
DECOMP_FUNC(002483F0) { decomp::R_EmptyUnused_2483F0(ctx); }
DECOMP_FUNC(00248400) { decomp::R_EmptyUnused_248400(ctx); }
DECOMP_FUNC(00248560) { decomp::R_EmptyUnused_248560(ctx); }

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

// R_CallClearScene (00234BE0): a jump to the renderer's ClearScene through its export table (0x928514, slot 0xB)
void R_CallClearScene(X86Context& c) {
    return Jump(c, R32(0x928514u));
}

// R_ClearAlpha (00234D90): two full-screen quads that write only alpha: 0, then 0x80 where the depth test passes at
// 0.9 of the far plane, then the custom scene (0x45EF0); off when bit 7 of the shader disable mask (0x901E8C) is set
// (in: EAX)
void R_ClearAlpha(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));
    c.esp = c.esp - 0xC8u;
    if (int8_t((c.eax & 0xFF)) >= 0) {
        Push(c, 0x1u);
        CallAt(c, 0x00062FC0, 0x00234DAA);
        Push(c, 0x0u);
        CallAt(c, 0x0005E430, 0x00234DB1);
        Push(c, 0x1000000u);
        CallAt(c, 0x0005E470, 0x00234DBB);
        Push(c, 0x0u);
        CallAt(c, 0x0005E490, 0x00234DC2);
        Push(c, 0x0u);
        CallAt(c, 0x0005E4B0, 0x00234DC9);
        c.eax = c.esp + 0x78u;
        Push(c, c.eax);
        CallAt(c, 0x0005DDB0, 0x00234DD3);
        CallAt(c, 0x00064650, 0x00234DD8);
        c.esp = c.esp + 0x14u;
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x00234DE9);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        c.ecx = c.esp + 0x70u;
        Push(c, 0x0u);
        Push(c, c.ecx);
        CallAt(c, 0x0005DED0, 0x00234E01);
        c.edx = c.esp + 0x78u;
        Push(c, 0x0u);
        Push(c, c.edx);
        CallAt(c, 0x0005DEB0, 0x00234E0D);
        Push(c, 0x0u);
        c.eax = c.esp + 0x84u;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DE40, 0x00234E1E);
        c.ecx = c.esp + 0x8Cu;
        Push(c, c.ecx);
        CallAt(c, 0x0005E270, 0x00234E2B);
        CallAt(c, 0x0005E730, 0x00234E30);
        Push(c, 0x1u);
        CallAt(c, 0x00062FC0, 0x00234E37);
        Push(c, 0x0u);
        CallAt(c, 0x0005E430, 0x00234E3E);
        Push(c, 0x1000000u);
        CallAt(c, 0x0005E470, 0x00234E48);
        Push(c, 0x0u);
        CallAt(c, 0x0005E490, 0x00234E4F);
        Push(c, 0x1u);
        CallAt(c, 0x0005E4B0, 0x00234E56);
        c.edx = c.esp + 0x40u;
        c.esp = c.esp + 0x40u;
        Push(c, c.edx);
        CallAt(c, 0x0005DDB0, 0x00234E63);
        CallAt(c, 0x00064650, 0x00234E68);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x00234E76);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        c.eax = c.esp + 0xCu;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DED0, 0x00234E8E);
        LoadSS(c, 0, R32(0x8DB194u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E514u);
        c.esp = c.esp + 0x10u;
        c.ecx = c.esp + 0x4u;
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.ecx);
        CallAt(c, 0x0005DF20, 0x00234EB0);
        c.edx = c.esp + 0x8u;
        Push(c, 0x80000000u);
        Push(c, c.edx);
        CallAt(c, 0x0005DEB0, 0x00234EBF);
        Push(c, 0x0u);
        c.eax = c.esp + 0x14u;
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x0005DE40, 0x00234ECD);
        c.ecx = c.esp + 0x1Cu;
        Push(c, c.ecx);
        CallAt(c, 0x0005E270, 0x00234ED7);
        c.esp = c.esp + 0x20u;
        CallAt(c, 0x0005E730, 0x00234EDF);
        CallAt(c, 0x00045EF0, 0x00234EE4);
    }
    c.esp = c.esp + 0xC8u;
    return Ret(c);
}

// R_DrawBackBufferOverlay (00234EF0): two full-screen quads in scenes of their own (no clears, colour write mask
// 0x10101): a plain one, then the back buffer texture over it with blend mode 8; nothing calls it
void R_DrawBackBufferOverlay(X86Context& c) {
    c.esp = c.esp - 0x64u;
    Push(c, 0x1u);
    CallAt(c, 0x00062FC0, 0x00234EFA);
    Push(c, 0x0u);
    CallAt(c, 0x0005E430, 0x00234F01);
    Push(c, 0x10101u);
    CallAt(c, 0x0005E470, 0x00234F0B);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    CallAt(c, 0x0005DDB0, 0x00234F15);
    CallAt(c, 0x00064650, 0x00234F1A);
    c.esp = c.esp + 0xCu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00234F2B);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, 0x0u);
    c.ecx = c.esp + 0xCu;
    Push(c, 0x0u);
    Push(c, c.ecx);
    CallAt(c, 0x0005DED0, 0x00234F43);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    CallAt(c, 0x0005E270, 0x00234F4D);
    CallAt(c, 0x0005E730, 0x00234F52);
    Push(c, 0x1u);
    CallAt(c, 0x00062FC0, 0x00234F59);
    Push(c, 0x0u);
    CallAt(c, 0x0005E430, 0x00234F60);
    Push(c, 0x10101u);
    CallAt(c, 0x0005E470, 0x00234F6A);
    c.eax = c.esp + 0x24u;
    Push(c, c.eax);
    CallAt(c, 0x0005DDB0, 0x00234F74);
    CallAt(c, 0x0006AAE0, 0x00234F79);
    Push(c, c.eax);
    c.ecx = c.esp + 0x2Cu;
    Push(c, c.ecx);
    CallAt(c, 0x0005DE20, 0x00234F84);
    CallAt(c, 0x00064650, 0x00234F89);
    c.esp = c.esp + 0x2Cu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x00064640, 0x00234F9A);
    Push(c, c.ecx);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, 0x0u);
    c.edx = c.esp + 0xCu;
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x0005DED0, 0x00234FB2);
    Push(c, 0x0u);
    c.eax = c.esp + 0x18u;
    Push(c, 0x8u);
    Push(c, c.eax);
    CallAt(c, 0x0005DE40, 0x00234FC0);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x0005E270, 0x00234FCA);
    CallAt(c, 0x0005E730, 0x00234FCF);
    c.esp = c.esp + 0x88u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234BE0) { decomp::R_CallClearScene(ctx); }
DECOMP_FUNC(00234D90) { decomp::R_ClearAlpha(ctx); }
DECOMP_FUNC(00234EF0) { decomp::R_DrawBackBufferOverlay(ctx); }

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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// R_CheckCvarRange (002374A0): a renderer cvar (esi) checked: warned about and reset to its integer when it must be
// integral (eax) and is not, or to the nearer bound when outside [minimum, maximum] (the float arguments) (in: EAX,
// ESI)
void R_CheckCvarRange(X86Context& c) {
    if (c.eax == 0) goto loc_002374E4;
    c.ecx = R32(c.esi + 0x20u);
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x1Cu)));
    if (c.eax == c.ecx) goto loc_002374E4;
    x87_push(c, double(F(c.esi + 0x1Cu)));
    c.ecx = R32(c.esi);
    c.esp = c.esp - 0x8u;
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, c.ecx);
    Push(c, 0x83C4A8u);
    Push(c, 0x2u);
    CallAt(c, R32(0x95E630u), 0x002374C9);
    c.edx = R32(c.esi + 0x20u);
    Push(c, c.edx);
    Push(c, 0x8325B8u);
    CallAt(c, 0x002A93D0, 0x002374D7);
    Push(c, c.eax);
    c.eax = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, R32(0x95E658u), 0x002374E1);
    c.esp = c.esp + 0x24u;
loc_002374E4:
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[0].f[0] > F(c.esi + 0x1Cu)) {
        x87_push(c, double(F(c.esp + 0x4u)));
        c.ecx = R32(c.esi);
        c.esp = c.esp - 0x10u;
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        x87_push(c, double(F(c.esi + 0x1Cu)));
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, c.ecx);
        Push(c, 0x83C47Cu);
        Push(c, 0x2u);
        CallAt(c, R32(0x95E630u), 0x00237511);
        x87_push(c, double(F(c.esp + 0x20u)));
        c.esp = c.esp + 0x14u;
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, 0x8325B4u);
        CallAt(c, 0x002A93D0, 0x00237525);
        c.edx = R32(c.esi);
        c.esp = c.esp + 0xCu;
        W32(c.esp + 0x8u, c.eax);
        W32(c.esp + 0x4u, c.edx);
        return Jump(c, R32(0x95E658u));
    }
    LoadSS(c, 0, R32(c.esi + 0x1Cu));
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {
        x87_push(c, double(F(c.esp + 0x8u)));
        c.eax = R32(c.esi);
        c.esp = c.esp - 0x10u;
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        x87_push(c, double(F(c.esi + 0x1Cu)));
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, c.eax);
        Push(c, 0x83C450u);
        Push(c, 0x2u);
        CallAt(c, R32(0x95E630u), 0x00237565);
        x87_push(c, double(F(c.esp + 0x24u)));
        c.esp = c.esp + 0x14u;
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
        Push(c, 0x8325B4u);
        CallAt(c, 0x002A93D0, 0x00237579);
        c.ecx = R32(c.esi);
        c.esp = c.esp + 0xCu;
        W32(c.esp + 0x8u, c.eax);
        W32(c.esp + 0x4u, c.ecx);
        return Jump(c, R32(0x95E658u));
    }
    return Ret(c);
}

// R_ClipFrustumToPortal (0023CB30): the frustum through a portal (edx): its winding clipped by the clip plane, the
// near plane (0x95E2C8) and the current frustum's planes (ecx), the planes Z_Malloc'd; null with *count (eax) 0 when
// nothing is left, a copy of the frustum when the view is within 1 of the portal (in: EAX, EDX, ECX)
void R_ClipFrustumToPortal(X86Context& c) {
    c.esp = c.esp - 0x400u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x410u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.ebx = c.edx;
    c.eax = R32(c.ebx + 0x1Cu);
    c.esi = c.ecx;
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    W32(c.edi, c.eax);
    c.eax = R32(c.ebx + 0x18u);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x420u);
    CallAt(c, 0x0023BB70, 0x0023CB62);
    c.ecx = R32(c.edi);
    c.esp = c.esp + 0xCu;
    if (c.ecx == 0) goto loc_0023CC6A;
    LoadSS(c, 0, R32(c.ebx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E248u);
    LoadSS(c, 1, R32(c.ebx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E244u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ebx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95E240u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ebx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        Push(c, 0x32Eu);
        W32(c.edi, c.ebp);
        Push(c, 0x83C504u);
        c.edi = c.ebp + c.ebp * 4;
        c.edi = c.edi << 2u;
        Push(c, 0x83534Cu);
        Push(c, c.edi);
        CallAt(c, 0x00042C20, 0x0023CBD1);
        c.ecx = c.edi;
        c.edx = c.ecx;
        c.ecx = c.ecx >> 2u;
        c.edi = c.eax;
        x86_rep_movs(c, kernel::g_base, 4);
        c.esp = c.esp + 0x10u;
        c.ecx = c.edx;
        c.ecx = c.ecx & 0x3u;
        x86_rep_movs(c, kernel::g_base, 1);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x400u;
        return Ret(c);
    }
    c.ecx = R32(0x95E2C8u);
    if (c.ecx != 0) {
        c.edx = c.esp + 0x10u;
        c.ebx = 0u;
        SetLow8(c.ebx, (c.eax == c.edx) ? 1u : 0u);
        c.ebx = c.ebx << 9u;
        c.edx = c.esp + c.ebx * 1 + 0x10u;
        Push(c, c.edx);
        Push(c, c.edi);
        Push(c, c.eax);
        c.eax = c.ecx;
        CallAt(c, 0x0023BB70, 0x0023CC17);
        c.ecx = R32(c.edi);
        c.esp = c.esp + 0xCu;
        if (c.ecx == 0) goto loc_0023CC6A;
    }
    c.ebx = 0u;
    if (int32_t(c.ebp) <= 0) goto loc_0023CC53;
loc_0023CC26:
    c.edx = 0u;
    c.ecx = c.esp + 0x10u;
    SetLow8(c.edx, (c.eax == c.ecx) ? 1u : 0u);
    c.edx = c.edx << 9u;
    c.ecx = c.esp + c.edx * 1 + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x0023BB70, 0x0023CC42);
    c.ecx = R32(c.edi);
    c.esp = c.esp + 0xCu;
    if (c.ecx == 0) goto loc_0023CC6A;
    c.ebx = c.ebx + 1u;
    c.esi = c.esi + 0x14u;
    if (int32_t(c.ebx) < int32_t(c.ebp)) goto loc_0023CC26;
loc_0023CC53:
    Push(c, c.eax);
    c.eax = R32(c.edi);
    Push(c, c.edi);
    CallAt(c, 0x00238C50, 0x0023CC5C);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_0023CC6A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002374A0) { decomp::R_CheckCvarRange(ctx); }
DECOMP_FUNC(0023CB30) { decomp::R_ClipFrustumToPortal(ctx); }

// ---- from a3_r8.cpp ----
// Small renderer, physics, game and client game helpers in 0x220000-0x29FFFF (batch r8),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r8.h, autotest.py) and in play where reached.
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

// R_ResetRenderStates (00224970): the device's vertex and pixel shaders unset, the cached shader constants
// (0x903C08.., 0x903C88..) cleared, the textures reset (0x6A6C0); when signed in and online the session's presence
// sent (0xD35A4); the screen size constant (0x903C70, 0x903C74) set in shader constant 0, the constant mode set to
// 0x11, the render states set up again (nglInitRenderStates) and 0x76470 run
void R_ResetRenderStates(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = 0u;
    Push(c, c.ebx);
    CallAt(c, 0x003E72B0, 0x00224982);
    Push(c, c.ebx);
    CallAt(c, 0x003E7820, 0x00224988);
    Push(c, c.ebx);
    Push(c, c.ebx);
    Push(c, c.ebx);
    W32(0x903C08u, c.ebx);
    W32(0x903C0Cu, c.ebx);
    W32(0x903C10u, c.ebx);
    W32(0x903C88u, c.ebx);
    W32(0x903C8Cu, c.ebx);
    W32(0x903C90u, c.ebx);
    CallAt(c, 0x003E7620, 0x002249B4);
    CallAt(c, 0x0006A6C0, 0x002249B9);
    c.eax = R32(0x95F6FCu);
    if (c.eax == c.ebx) goto loc_002249E8;
    if (uint32_t(R8(0x95F538u)) != (c.ebx & 0xFF)) goto loc_002249E8;
    if ((uint32_t(R8(c.eax + 0x442Cu)) & 0x1u) == 0) goto loc_002249E8;
    if (uint32_t(R8(c.eax + 0x44CBu)) == (c.ebx & 0xFF)) goto loc_002249E8;
    c.ecx = R32(c.eax + 0x28u);
    c.edx = R32(c.eax + 0x14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x000D35A4, 0x002249E8);
loc_002249E8:
    LoadSS(c, 0, R32(0x903C74u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x903C70u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x10u;
    c.ecx = 0u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x003E7440, 0x00224A28);
    Push(c, 0x11u);
    CallAt(c, 0x003E7050, 0x00224A2F);
    c.ecx = 0x902F08u;
    CallAt(c, 0x00075ED0, 0x00224A39);
    Push(c, c.ebx);
    CallAt(c, 0x00076470, 0x00224A3F);
    c.esp = c.esp + 0x4u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// RE_BeginFrame (0023BD90): once the renderer is registered (0x95E390): the frame count (0x95E398) raised, a new
// frame begun (0x64690), the shader clock advanced (0x45640 by 0x8DDAA0), the fog colour read and the screen cleared
// to it (nglSetClearColor), and the viewport set to the whole 640x480 screen (0x61B70)
void RE_BeginFrame(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x20u;
    c.eax = R32(0x95E390u);
    if (c.eax != 0) {
        LoadSS(c, 1, R32(0x95E424u));
        c.edx = R32(0x95E398u);
        LoadSS(c, 0, R32(0x95E41Cu));
        W32(c.esp + 0x8u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(0x95E420u));
        c.edx = c.edx + 1u;
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        W32(c.esp + 0x4u, c.xmm[1].u[0]);
        W32(c.esp, c.xmm[0].u[0]);
        { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        W32(0x95E398u, c.edx);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        CallAt(c, 0x00064690, 0x0023BDF0);
        c.eax = R32(0x8DDAA0u);
        Push(c, c.eax);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        CallAt(c, 0x00045640, 0x0023BE00);
        Push(c, 0x3u);
        CallAt(c, 0x0005E430, 0x0023BE07);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        CallAt(c, 0x000456F0, 0x0023BE11);
        c.eax = R32(c.esp + 0x18u);
        c.ecx = R32(c.esp + 0x14u);
        c.edx = R32(c.esp + 0x10u);
        Push(c, 0x0u);
        Push(c, c.eax);
        Push(c, c.ecx);
        Push(c, c.edx);
        CallAt(c, 0x0005EAA0, 0x0023BE27);
        Push(c, 0x3F800000u);
        CallAt(c, 0x0005E450, 0x0023BE31);
        CallAt(c, 0x00064650, 0x0023BE36);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        c.esp = c.esp + 0x20u;
        W32(c.esp, c.xmm[0].u[0]);
        CallAt(c, 0x00064640, 0x0023BE4F);
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x0u);
        Push(c, 0x0u);
        CallAt(c, 0x00061B70, 0x0023BE6A);
        c.esp = c.esp + 0x10u;
    }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00224970) { decomp::R_ResetRenderStates(ctx); }
DECOMP_FUNC(0023BD90) { decomp::RE_BeginFrame(ctx); }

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

// R_RegisterModelFromZone (002D8780): a model registered (R_RegisterModel) from the argument with the zone (0x95F638
// +0x34) and 0x95F6AC into esi; returned (in: ESI)
void R_RegisterModelFromZone(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
    c.edx = R32(0x95F6ACu);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    CallAt(c, 0x00241F40, 0x002D879A);
    c.eax = c.esi;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002D8780) { decomp::R_RegisterModelFromZone(ctx); }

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

// R_SetGlobal8DB1A8 (00234C80): eax stored at 0x8DB1A8 (in: EAX)
void R_SetGlobal8DB1A8(X86Context& c) {
    W32(0x8DB1A8u, c.eax);
    return Ret(c);
}

// R_ReturnZero_234C90 (00234C90): returns 0
void R_ReturnZero_234C90(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_SetFogScale (00235270): 0x95E514 set: 0x83EB7C when bit 0 of 0x95E600 is set, else the scene's +0x1C, or
// 0x83EB78 when that is 0
void R_SetFogScale(X86Context& c) {
    if ((uint32_t(R8(0x95E600u)) & 0x1u) != 0) {
        LoadSS(c, 0, R32(0x83EB7Cu));
        W32(0x95E514u, c.xmm[0].u[0]);
        return Ret(c);
    }
    c.ecx = R32(0x95E378u);
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(0x95E514u, c.xmm[0].u[0]);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB78u));
    W32(0x95E514u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_SubtractHeader (00235AA0): eax - 0x80 (in: EAX)
void R_SubtractHeader(X86Context& c) {
    c.eax = c.eax + 0xFFFFFF80u;
    return Ret(c);
}

// R_ClearRecord18 (00235AB0): 0x18 words at edx cleared; edx returned (in: EDX)
void R_ClearRecord18(X86Context& c) {
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x18u;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// R_ClearField108 (00236250): the word at eax+0x108 cleared (in: EAX)
void R_ClearField108(X86Context& c) {
    W32(c.eax + 0x108u, 0x0u);
    return Ret(c);
}

// R_GetByte2F (002363B0): the byte at eax+0x2F (in: EAX)
void R_GetByte2F(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Fu));
    return Ret(c);
}

// R_GetFirstWord_2363C0 (002363C0): the word at eax (in: EAX)
void R_GetFirstWord_2363C0(X86Context& c) {
    c.eax = R32(c.eax);
    return Ret(c);
}

// R_NoMoreSurfaces_GetName (002363E0): returns the name "NoMoreSurfaces" (0x83C570)
void R_NoMoreSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C570u;
    return Ret(c);
}

// R_ReturnZero_2363F0 (002363F0): returns 0
void R_ReturnZero_2363F0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnZero_236400 (00236400): returns 0
void R_ReturnZero_236400(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnOne_236450 (00236450): returns 1
void R_ReturnOne_236450(X86Context& c) {
    c.eax = 0x1u;
    return Ret(c);
}

// R_GetByte2E (00236470): the byte at eax+0x2E (in: EAX)
void R_GetByte2E(X86Context& c) {
    c.eax = uint32_t(R8(c.eax + 0x2Eu));
    return Ret(c);
}

// R_GetShort06 (002365A0): the signed short at eax+6 (in: EAX)
void R_GetShort06(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x6u)))));
    return Ret(c);
}

// R_GetField18 (002365B0): the word at eax+0x18 (in: EAX)
void R_GetField18(X86Context& c) {
    c.eax = R32(c.eax + 0x18u);
    return Ret(c);
}

// R_GetField24 (002365C0): the word at eax+0x24 (in: EAX)
void R_GetField24(X86Context& c) {
    c.eax = R32(c.eax + 0x24u);
    return Ret(c);
}

// R_GetField20 (002365D0): the word at eax+0x20 (in: EAX)
void R_GetField20(X86Context& c) {
    c.eax = R32(c.eax + 0x20u);
    return Ret(c);
}

// R_GetByte00 (00236650): the byte at eax (in: EAX)
void R_GetByte00(X86Context& c) {
    c.eax = uint32_t(R8(c.eax));
    return Ret(c);
}

// R_GetShort04 (00236660): the signed short at eax+4 (in: EAX)
void R_GetShort04(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));
    return Ret(c);
}

// R_GetShort02 (00236670): the signed short at eax+2 (in: EAX)
void R_GetShort02(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));
    return Ret(c);
}

// R_NoSurfaces_GetName (00236680): returns the name "NoSurfaces" (0x83C5CC)
void R_NoSurfaces_GetName(X86Context& c) {
    c.eax = 0x83C5CCu;
    return Ret(c);
}

// R_ReturnZero_2366A0 (002366A0): returns 0
void R_ReturnZero_2366A0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_SetGlobal95F6A8 (002366B0): eax stored at 0x95F6A8 (in: EAX)
void R_SetGlobal95F6A8(X86Context& c) {
    W32(0x95F6A8u, c.eax);
    return Ret(c);
}

// R_SetXModelCheckCvar (002366C0): the cl_xmodelcheck cvar pointer (0x8DB11C) set from eax (in: EAX)
void R_SetXModelCheckCvar(X86Context& c) {
    W32(0x8DB11Cu, c.eax);
    return Ret(c);
}

// R_SetWorldFogEnabled (00236A90): the world fog switch (0x8DB100) set from eax (in: EAX)
void R_SetWorldFogEnabled(X86Context& c) {
    W32(0x8DB100u, c.eax);
    return Ret(c);
}

// RE_BeginRegistration (0023F0C0): the renderer set up (R_Init), the 0x28-word config copied to the argument, three
// settings kept and a stretch pic drawn (RE_StretchPic)
void RE_BeginRegistration(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x0023D8A0, 0x0023F0C7);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(0x95E628u);
    c.edx = R32(0x95E738u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = 0x28u;
    c.esi = 0x95E740u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = R32(0x95E60Cu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    W32(0x95E6BCu, c.eax);
    W32(0x95E710u, c.ecx);
    W32(0x95E6F4u, c.edx);
    W32(0x95E390u, 0x1u);
    CallAt(c, 0x002360F0, 0x0023F120);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// R_ClearGlobal94D4D8 (00247C70): the word at 0x94D4D8 cleared
void R_ClearGlobal94D4D8(X86Context& c) {
    W32(0x94D4D8u, 0x0u);
    return Ret(c);
}

// R_SetGlobal8DB08C (002483A0): eax stored at 0x8DB08C (in: EAX)
void R_SetGlobal8DB08C(X86Context& c) {
    W32(0x8DB08Cu, c.eax);
    return Ret(c);
}

// R_ReturnZeroShort (00248450): returns 0 in ax
void R_ReturnZeroShort(X86Context& c) {
    SetLow16(c.eax, 0u);
    return Ret(c);
}

// R_ReturnZero_248610 (00248610): returns 0
void R_ReturnZero_248610(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ReturnZero_2488C0 (002488C0): returns 0
void R_ReturnZero_2488C0(X86Context& c) {
    c.eax = 0u;
    return Ret(c);
}

// R_ClearFirstWord_248B80 (00248B80): the word at eax cleared (in: EAX)
void R_ClearFirstWord_248B80(X86Context& c) {
    W32(c.eax, 0x0u);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234C80) { decomp::R_SetGlobal8DB1A8(ctx); }
DECOMP_FUNC(00234C90) { decomp::R_ReturnZero_234C90(ctx); }
DECOMP_FUNC(00235270) { decomp::R_SetFogScale(ctx); }
DECOMP_FUNC(00235AA0) { decomp::R_SubtractHeader(ctx); }
DECOMP_FUNC(00235AB0) { decomp::R_ClearRecord18(ctx); }
DECOMP_FUNC(00236250) { decomp::R_ClearField108(ctx); }
DECOMP_FUNC(002363B0) { decomp::R_GetByte2F(ctx); }
DECOMP_FUNC(002363C0) { decomp::R_GetFirstWord_2363C0(ctx); }
DECOMP_FUNC(002363E0) { decomp::R_NoMoreSurfaces_GetName(ctx); }
DECOMP_FUNC(002363F0) { decomp::R_ReturnZero_2363F0(ctx); }
DECOMP_FUNC(00236400) { decomp::R_ReturnZero_236400(ctx); }
DECOMP_FUNC(00236450) { decomp::R_ReturnOne_236450(ctx); }
DECOMP_FUNC(00236470) { decomp::R_GetByte2E(ctx); }
DECOMP_FUNC(002365A0) { decomp::R_GetShort06(ctx); }
DECOMP_FUNC(002365B0) { decomp::R_GetField18(ctx); }
DECOMP_FUNC(002365C0) { decomp::R_GetField24(ctx); }
DECOMP_FUNC(002365D0) { decomp::R_GetField20(ctx); }
DECOMP_FUNC(00236650) { decomp::R_GetByte00(ctx); }
DECOMP_FUNC(00236660) { decomp::R_GetShort04(ctx); }
DECOMP_FUNC(00236670) { decomp::R_GetShort02(ctx); }
DECOMP_FUNC(00236680) { decomp::R_NoSurfaces_GetName(ctx); }
DECOMP_FUNC(002366A0) { decomp::R_ReturnZero_2366A0(ctx); }
DECOMP_FUNC(002366B0) { decomp::R_SetGlobal95F6A8(ctx); }
DECOMP_FUNC(002366C0) { decomp::R_SetXModelCheckCvar(ctx); }
DECOMP_FUNC(00236A90) { decomp::R_SetWorldFogEnabled(ctx); }
DECOMP_FUNC(0023F0C0) { decomp::RE_BeginRegistration(ctx); }
DECOMP_FUNC(00247C70) { decomp::R_ClearGlobal94D4D8(ctx); }
DECOMP_FUNC(002483A0) { decomp::R_SetGlobal8DB08C(ctx); }
DECOMP_FUNC(00248450) { decomp::R_ReturnZeroShort(ctx); }
DECOMP_FUNC(00248610) { decomp::R_ReturnZero_248610(ctx); }
DECOMP_FUNC(002488C0) { decomp::R_ReturnZero_2488C0(ctx); }
DECOMP_FUNC(00248B80) { decomp::R_ClearFirstWord_248B80(ctx); }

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

// Res_Destruct_296650 (00296650): the vtable set to 0x83765C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296650(X86Context& c) {
    W32(c.ecx, 0x83765Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_296660 (00296660): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837668; returned (in: EDX)
void Res_Construct_296660(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x837668u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00296650) { decomp::Res_Destruct_296650(ctx); }
DECOMP_FUNC(00296660) { decomp::Res_Construct_296660(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: the simple instances added to the scene.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// R_AddSimpleInstancesToScene (002A8D30): adds the simple instances of 99 cells (from the argument + 4): for each bucket of each cell (+0x20 count, +0x24 16-byte buckets) every instance in its chain (+0x14 next) goes to the scene (cdSimpleInstance_AddListToScene) (ret 4)
void R_AddSimpleInstancesToScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002A8D30 push ebx
    Push(c, c.ebp);  // 002A8D31 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002A8D32 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002A8D36 push esi
    Push(c, c.edi);  // 002A8D37 push edi
    c.ebp = c.ebp + 0x4u;  // 002A8D38 add ebp, 0x04
    W32(c.esp + 0x14u, 0x63u);  // 002A8D3B mov dword ptr [esp+0x14], 0x63
loc_002A8D43:
    c.edi = R32(c.ebp);  // 002A8D43 mov edi, [ebp]
    if (c.edi == 0) goto loc_002A8D86;  // 002A8D48 jz 0x002A8D86
    c.eax = R32(c.edi + 0x20u);  // 002A8D4A mov eax, [edi+0x20]
    c.ebx = 0u;  // 002A8D4D xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002A8D86;  // 002A8D51 jbe 0x002A8D86
loc_002A8D53:
    ua = c.ebx; ub = R32(c.edi + 0x20u);
    c.eax = c.ebx;  // 002A8D56 mov eax, ebx
    if (ua >= ub) {  // 002A8D58 jb 0x002A8D5C
        c.eax = 0u;  // 002A8D5A xor eax, eax
    }
    c.ecx = R32(c.edi + 0x24u);  // 002A8D5C mov ecx, [edi+0x24]
    c.eax = c.eax << 4u;  // 002A8D5F shl eax, 0x04
    c.esi = R32(c.eax + c.ecx * 1 + 0x4u);  // 002A8D62 mov esi, [eax+ecx*1+0x04]
    if (c.esi == 0) goto loc_002A8D7E;  // 002A8D68 jz 0x002A8D7E
    c.ebx = c.ebx;  // 002A8D6A lea ebx, [ebx]
loc_002A8D70:
    c.ecx = c.esi;  // 002A8D70 mov ecx, esi
    CallAt(c, 0x00046560, 0x002A8D77);  // 002A8D72 call 0x00046560
    c.esi = R32(c.esi + 0x14u);  // 002A8D77 mov esi, [esi+0x14]
    if (c.esi != 0) goto loc_002A8D70;  // 002A8D7C jnz 0x002A8D70
loc_002A8D7E:
    c.eax = R32(c.edi + 0x20u);  // 002A8D7E mov eax, [edi+0x20]
    c.ebx = c.ebx + 1u;  // 002A8D81 inc ebx
    if (c.ebx < c.eax) goto loc_002A8D53;  // 002A8D84 jb 0x002A8D53
loc_002A8D86:
    c.eax = R32(c.esp + 0x14u);  // 002A8D86 mov eax, [esp+0x14]
    c.ebp = c.ebp + 0x4u;  // 002A8D8A add ebp, 0x04
    c.eax = c.eax - 1u;  // 002A8D8D dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 002A8D8E mov [esp+0x14], eax
    if (ua != 0) goto loc_002A8D43;  // 002A8D92 jnz 0x002A8D43
    c.edi = Pop(c);  // 002A8D94 pop edi
    c.esi = Pop(c);  // 002A8D95 pop esi
    c.ebp = Pop(c);  // 002A8D96 pop ebp
    c.ebx = Pop(c);  // 002A8D97 pop ebx
    return Ret(c, 0x4);  // 002A8D98 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(002A8D30) { decomp::R_AddSimpleInstancesToScene(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: text width with icons and model registration.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// RE_TextWidthWithIcons (00241A30): the width of a text with inline icons: the text widths plus each icon's width
void RE_TextWidthWithIcons(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;  // 00241A30 sub esp, 0x14
    c.eax = R32(c.esp + 0x18u);  // 00241A33 mov eax, [esp+0x18]
    ua = c.eax;
    c.xmm[2] = X86Xmm{};  // 00241A39 xorps xmm2, xmm2
    W32(c.esp, c.xmm[2].u[0]);  // 00241A3C movss [esp], xmm2
    W32(c.esp + 0x18u, c.eax);  // 00241A41 mov [esp+0x18], eax
    if (ua == 0) goto loc_00241B35;  // 00241A45 jz 0x00241B35
    Push(c, c.ebx);  // 00241A4B push ebx
    Push(c, c.ebp);  // 00241A4C push ebp
    c.ebp = R32(c.esp + 0x28u);  // 00241A4D mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00241A51 push esi
    Push(c, c.edi);  // 00241A52 push edi
    c.edi = R32(c.esp + 0x34u);  // 00241A53 mov edi, [esp+0x34]
    goto loc_00241A60;  // 00241A57 jmp 0x00241A60
loc_00241A59:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00241A59 movss xmm2, dword ptr [esp+0x10]
loc_00241A60:
    c.ecx = c.esp + 0x28u;  // 00241A60 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00241A64 push ecx
    c.edx = c.esp + 0x3Cu;  // 00241A65 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00241A69 push edx
    Push(c, c.eax);  // 00241A6A push eax
    c.ebx = 0u;  // 00241A6B xor ebx, ebx
    c.eax = c.esp + 0x20u;  // 00241A6D lea eax, [esp+0x20]
    CallAt(c, 0x002375E0, 0x00241A76);  // 00241A71 call 0x002375E0
    c.edx = R32(c.esp + 0x20u);  // 00241A76 mov edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00241A7A add esp, 0x0C
    ua = c.edx;
    c.esi = c.eax;  // 00241A7F mov esi, eax
    if (ua == 0) goto loc_00241AD9;  // 00241A81 jz 0x00241AD9
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_00241AD9;  // 00241A86 jz 0x00241AD9
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00241A88 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00241A95 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00241A99 jnp 0x00241AB4
        CallAt(c, 0x00235CC0, 0x00241AA0);  // 00241A9B call 0x00235CC0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 00241AA0 cvtsi2ss xmm1, eax
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00241AA4 mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00241AA8 addss xmm1, xmm2
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00241AAC movss [esp+0x10], xmm1
        goto loc_00241AD9;  // 00241AB2 jmp 0x00241AD9
    }
    c.eax = R32(c.esp + 0x38u);  // 00241AB4 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x2Cu);  // 00241AB8 mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 00241ABC push eax
    Push(c, c.edi);  // 00241ABD push edi
    Push(c, c.ebp);  // 00241ABE push ebp
    Push(c, c.ecx);  // 00241ABF push ecx
    Push(c, c.edx);  // 00241AC0 push edx
    CallAt(c, 0x0023FC70, 0x00241AC6);  // 00241AC1 call 0x0023FC70
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00241AC6 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x24u);  // 00241ACA addss xmm0, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00241AD0 add esp, 0x14
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00241AD3 movss [esp+0x10], xmm0
loc_00241AD9:
    if (c.esi != 0) {  // 00241ADB jz 0x00241B1B
        c.ebx = R32(c.esp + 0x28u);  // 00241ADD mov ebx, [esp+0x28]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 00241AE1 movss xmm0, dword ptr [esp+0x30]
        Push(c, 0x0u);  // 00241AE7 push 0x00
        c.edx = c.esp + 0x20u;  // 00241AE9 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00241AED push edx
        c.eax = c.esp + 0x28u;  // 00241AEE lea eax, [esp+0x28]
        Push(c, c.eax);  // 00241AF2 push eax
        c.ecx = c.esp + 0x24u;  // 00241AF3 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00241AF7 push ecx
        c.edx = c.esp + 0x48u;  // 00241AF8 lea edx, [esp+0x48]
        Push(c, c.edx);  // 00241AFC push edx
        c.edx = c.esp + 0x3Cu;  // 00241AFD lea edx, [esp+0x3C]
        CallAt(c, 0x0023FAB0, 0x00241B06);  // 00241B01 call 0x0023FAB0
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00241B06 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x24u);  // 00241B0C addss xmm0, [esp+0x24]
        c.esp = c.esp + 0x14u;  // 00241B12 add esp, 0x14
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00241B15 movss [esp+0x10], xmm0
    }
    c.eax = R32(c.esp + 0x28u);  // 00241B1B mov eax, [esp+0x28]
    if (c.eax != 0) goto loc_00241A59;  // 00241B21 jnz 0x00241A59
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x10u)));  // 00241B27 cvttss2si eax, [esp+0x10]
    c.edi = Pop(c);  // 00241B2D pop edi
    c.esi = Pop(c);  // 00241B2E pop esi
    c.ebp = Pop(c);  // 00241B2F pop ebp
    c.ebx = Pop(c);  // 00241B30 pop ebx
    c.esp = c.esp + 0x14u;  // 00241B31 add esp, 0x14
    return Ret(c);  // 00241B34 ret
loc_00241B35:
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00241B35 cvttss2si eax, xmm2
    c.esp = c.esp + 0x14u;  // 00241B39 add esp, 0x14
    return Ret(c);  // 00241B3C ret
}

// R_RegisterModel (00241F40): registers a model by name: its base name looked up in the zone's map and its bone names resolved
void R_RegisterModel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00241F40 push ebp
    c.ebp = c.esp;  // 00241F41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00241F43 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x104u;  // 00241F46 sub esp, 0x104
    Push(c, c.ebx);  // 00241F4C push ebx
    Push(c, c.esi);  // 00241F4D push esi
    Push(c, c.edi);  // 00241F4E push edi
    Push(c, c.eax);  // 00241F4F push eax
    Push(c, 0x7Fu);  // 00241F50 push 0x7F
    c.ecx = c.esp + 0x14u;  // 00241F52 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00241F56 push ecx
    c.edx = c.esp + 0x1Cu;  // 00241F57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00241F5B push edx
    CallAt(c, 0x000442E0, 0x00241F61);  // 00241F5C call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00241F61 mov al, byte ptr [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 00241F65 add esp, 0x10
    W8(c.esp + 0x8Fu, uint8_t((c.eax & 0xFF)));  // 00241F68 mov byte ptr [esp+0x8F], al
    Push(c, 0x1u);  // 00241F6F push 0x01
    c.esi = c.esp + 0x94u;  // 00241F71 lea esi, [esp+0x94]
    c.eax = c.esp + 0x14u;  // 00241F78 lea eax, [esp+0x14]
    CallAt(c, 0x0001F040, 0x00241F81);  // 00241F7C call 0x0001F040
    c.esi = c.eax;  // 00241F81 mov esi, eax
    Push(c, 0x0u);  // 00241F83 push 0x00
    c.ecx = 0x20u;  // 00241F85 mov ecx, 0x20
    c.edi = c.esp + 0x14u;  // 00241F8A lea edi, [esp+0x14]
    x86_rep_movs(c, kernel::g_base, 4);  // 00241F8E rep movsd
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00241F90 mov byte ptr [esp+0x10], 0x00
    c.ecx = R32(c.esp + 0x10u);  // 00241F95 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00241F99 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 00241F9A mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x18u;  // 00241F9D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00241FA1 push edx
    c.edx = R32(c.ebp + 0x10u);  // 00241FA2 mov edx, [ebp+0x10]
    c.eax = c.esp + 0x18u;  // 00241FA5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00241FA9 push eax
    Push(c, c.ecx);  // 00241FAA push ecx
    CallAt(c, 0x0002BF80, 0x00241FB0);  // 00241FAB call 0x0002BF80
    c.ebx = R32(c.esp + 0xCu);  // 00241FB0 mov ebx, [esp+0x0C]
    if (c.ebx == 0) goto loc_00241FDF;  // 00241FB6 jz 0x00241FDF
    c.edi = c.ebx + 0x24u;  // 00241FB8 lea edi, [ebx+0x24]
    W32(c.esp + 0xCu, 0x5u);  // 00241FBB mov dword ptr [esp+0x0C], 0x05
loc_00241FC3:
    c.eax = R32(c.edi);  // 00241FC3 mov eax, [edi]
    if (c.eax != 0) {  // 00241FC7 jz 0x00241FD1
        c.esi = R32(c.eax + 0x8u);  // 00241FC9 mov esi, [eax+0x08]
        CallAt(c, 0x00241EA0, 0x00241FD1);  // 00241FCC call 0x00241EA0
    }
    c.eax = R32(c.esp + 0xCu);  // 00241FD1 mov eax, [esp+0x0C]
    c.edi = c.edi + 0x4u;  // 00241FD5 add edi, 0x04
    c.eax = c.eax - 1u;  // 00241FD8 dec eax
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 00241FD9 mov [esp+0x0C], eax
    if (ua != 0) goto loc_00241FC3;  // 00241FDD jnz 0x00241FC3
loc_00241FDF:
    c.eax = R32(c.ebp + 0xCu);  // 00241FDF mov eax, [ebp+0x0C]
    c.edi = Pop(c);  // 00241FE2 pop edi
    c.esi = Pop(c);  // 00241FE3 pop esi
    W32(c.eax, c.ebx);  // 00241FE4 mov [eax], ebx
    c.ebx = Pop(c);  // 00241FE6 pop ebx
    c.esp = c.ebp;  // 00241FE7 mov esp, ebp
    c.ebp = Pop(c);  // 00241FE9 pop ebp
    return Ret(c, 0xC);  // 00241FEA ret 0x0C
}
}  // namespace decomp

DECOMP_FUNC(00241A30) { decomp::RE_TextWidthWithIcons(ctx); }
DECOMP_FUNC(00241F40) { decomp::R_RegisterModel(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: shaders, text with icons and the skeleton debug draw.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// RE_RegisterShader (0023EC30): registers a shader by name: its texture found in the stream or the string map
void RE_RegisterShader(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0023EC30 mov al, byte ptr [edx]
    c.esp = c.esp - 0x64u;  // 0023EC32 sub esp, 0x64
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0023EC37 push ebx
    Push(c, c.ebp);  // 0023EC38 push ebp
    Push(c, c.esi);  // 0023EC39 push esi
    Push(c, c.edi);  // 0023EC3A push edi
    c.ecx = c.esp + 0x34u;  // 0023EC3B lea ecx, [esp+0x34]
    if (ua == 0) goto loc_0023EC54;  // 0023EC3F jz 0x0023EC54
    c.esi = c.ecx;  // 0023EC41 mov esi, ecx
    c.edx = c.edx - c.esi;  // 0023EC43 sub edx, esi
loc_0023EC45:
    if ((c.eax & 0xFF) == 0x2Eu) goto loc_0023EC54;  // 0023EC47 jz 0x0023EC54
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 0023EC49 mov byte ptr [ecx], al
    SetLow8(c.eax, uint32_t(R8(c.edx + c.ecx * 1 + 0x1u)));  // 0023EC4B mov al, byte ptr [edx+ecx*1+0x01]
    c.ecx = c.ecx + 1u;  // 0023EC4F inc ecx
    if ((c.eax & 0xFF) != 0) goto loc_0023EC45;  // 0023EC52 jnz 0x0023EC45
loc_0023EC54:
    c.eax = R32(0x95F638u);  // 0023EC54 mov eax, [0x0095F638]
    c.esi = R32(c.eax + 0x18u);  // 0023EC59 mov esi, [eax+0x18]
    ua = c.esi;
    W8(c.ecx, uint8_t(0x0u));  // 0023EC5E mov byte ptr [ecx], 0x00
    if (ua != 0) goto loc_0023ED5A;  // 0023EC61 jnz 0x0023ED5A
    c.ebx = 0u;  // 0023EC67 xor ebx, ebx
loc_0023EC69:
    c.eax = R32(0x95F638u);  // 0023EC69 mov eax, [0x0095F638]
    c.ebp = R32(c.eax + 0x2Cu);  // 0023EC6E mov ebp, [eax+0x2C]
loc_0023EC71:
    c.edi = c.esp + 0x34u;  // 0023EC71 lea edi, [esp+0x34]
    c.eax = c.edi;  // 0023EC75 mov eax, edi
    c.edx = 0u;  // 0023EC77 xor edx, edx
    c.esi = c.eax + 0x1u;  // 0023EC79 lea esi, [eax+0x01]
    c.esp = c.esp;  // 0023EC7C lea esp, [esp]
loc_0023EC80:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0023EC80 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0023EC82 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023EC80;  // 0023EC85 jnz 0x0023EC80
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0023EC87 sub eax, esi
    W32(c.esp + 0x10u, c.eax);  // 0023EC89 mov [esp+0x10], eax
    if (ua == ub) goto loc_0023ECB5;  // 0023EC8D jz 0x0023ECB5
loc_0023EC90:
    SetLow8(c.eax, uint32_t(R8(c.esp + c.edx * 1 + 0x34u)));  // 0023EC90 mov al, byte ptr [esp+edx*1+0x34]
    if ((c.eax & 0xFF) != 0x40u) {  // 0023EC96 jz 0x0023EC9C
        if ((c.eax & 0xFF) != 0x24u) goto loc_0023ECA0;  // 0023EC9A jnz 0x0023ECA0
    }
    c.edi = c.esp + c.edx * 1 + 0x35u;  // 0023EC9C lea edi, [esp+edx*1+0x35]
loc_0023ECA0:
    c.eax = c.esp + 0x34u;  // 0023ECA0 lea eax, [esp+0x34]
    c.edx = c.edx + 1u;  // 0023ECA4 inc edx
    c.esi = c.eax + 0x1u;  // 0023ECA5 lea esi, [eax+0x01]
loc_0023ECA8:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0023ECA8 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0023ECAA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023ECA8;  // 0023ECAD jnz 0x0023ECA8
    c.eax = c.eax - c.esi;  // 0023ECAF sub eax, esi
    if (c.edx < c.eax) goto loc_0023EC90;  // 0023ECB3 jb 0x0023EC90
loc_0023ECB5:
    if (c.ebx == 0) goto loc_0023ECFE;  // 0023ECB7 jz 0x0023ECFE
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 0023ECB9 mov cl, byte ptr [edi]
    ua = (c.ecx & 0xFF);
    c.eax = c.edi;  // 0023ECBD mov eax, edi
    c.edx = c.edi;  // 0023ECBF mov edx, edi
    if (ua == 0) goto loc_0023ECD3;  // 0023ECC1 jz 0x0023ECD3
loc_0023ECC3:
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 0023ECC6 jnz 0x0023ECCB
        c.edx = c.eax + 0x1u;  // 0023ECC8 lea edx, [eax+0x01]
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0023ECCB mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0023ECCE inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023ECC3;  // 0023ECD1 jnz 0x0023ECC3
loc_0023ECD3:
    Push(c, c.edx);  // 0023ECD3 push edx
    c.ecx = c.esp + 0x18u;  // 0023ECD4 lea ecx, [esp+0x18]
    CallAt(c, 0x00011060, 0x0023ECDD);  // 0023ECD8 call 0x00011060
    c.eax = R32(0x95F630u);  // 0023ECDD mov eax, [0x0095F630]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0023ECE2 mov byte ptr [esp+0x10], 0x00
    c.ecx = R32(c.esp + 0x10u);  // 0023ECE7 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0023ECEB push ecx
    Push(c, 0x0u);  // 0023ECEC push 0x00
    c.edx = c.esp + 0x1Cu;  // 0023ECEE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0023ECF2 push edx
    Push(c, c.ebp);  // 0023ECF3 push ebp
    Push(c, c.eax);  // 0023ECF4 push eax
    CallAt(c, 0x00290620, 0x0023ECFA);  // 0023ECF5 call 0x00290620
    if (c.eax != 0) goto loc_0023ED52;  // 0023ECFC jnz 0x0023ED52
loc_0023ECFE:
    SetLow8(c.ecx, uint32_t(R8(c.edi)));  // 0023ECFE mov cl, byte ptr [edi]
    ua = (c.ecx & 0xFF);
    c.eax = c.edi;  // 0023ED02 mov eax, edi
    c.edx = c.edi;  // 0023ED04 mov edx, edi
    if (ua == 0) goto loc_0023ED18;  // 0023ED06 jz 0x0023ED18
loc_0023ED08:
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 0023ED0B jnz 0x0023ED10
        c.edx = c.eax + 0x1u;  // 0023ED0D lea edx, [eax+0x01]
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0023ED10 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0023ED13 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023ED08;  // 0023ED16 jnz 0x0023ED08
loc_0023ED18:
    Push(c, c.edx);  // 0023ED18 push edx
    c.ecx = c.esp + 0x18u;  // 0023ED19 lea ecx, [esp+0x18]
    CallAt(c, 0x00011060, 0x0023ED22);  // 0023ED1D call 0x00011060
    c.ecx = R32(0x95F638u);  // 0023ED22 mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x34u);  // 0023ED28 mov eax, [ecx+0x34]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0023ED2B mov byte ptr [esp+0x10], 0x00
    c.edx = R32(c.esp + 0x10u);  // 0023ED30 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0023ED34 push edx
    c.edx = R32(0x95F630u);  // 0023ED35 mov edx, [0x0095F630]
    Push(c, 0x0u);  // 0023ED3B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0023ED3D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0023ED41 push ecx
    Push(c, c.eax);  // 0023ED42 push eax
    Push(c, c.edx);  // 0023ED43 push edx
    CallAt(c, 0x00290620, 0x0023ED49);  // 0023ED44 call 0x00290620
    if (c.eax != 0) goto loc_0023ED52;  // 0023ED4B jnz 0x0023ED52
    c.eax = R32(0x902700u);  // 0023ED4D mov eax, [0x00902700]
loc_0023ED52:
    c.edi = Pop(c);  // 0023ED52 pop edi
    c.esi = Pop(c);  // 0023ED53 pop esi
    c.ebp = Pop(c);  // 0023ED54 pop ebp
    c.ebx = Pop(c);  // 0023ED55 pop ebx
    c.esp = c.esp + 0x64u;  // 0023ED56 add esp, 0x64
    return Ret(c);  // 0023ED59 ret
loc_0023ED5A:
    c.ecx = c.esp + 0x10u;  // 0023ED5A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0023ED5E push ecx
    c.ebx = c.esi + 0x8u;  // 0023ED5F lea ebx, [esi+0x08]
    W32(c.esp + 0x14u, 0x833F7Cu);  // 0023ED62 mov dword ptr [esp+0x14], 0x833F7C
    CallAt(c, 0x000249A0, 0x0023ED6F);  // 0023ED6A call 0x000249A0
    if (c.eax != 0) {  // 0023ED71 jz 0x0023ED82
        c.eax = R32(c.eax);  // 0023ED73 mov eax, [eax]
        if (c.eax >= R32(c.esi + 0x10u)) {  // 0023ED78 jb 0x0023ED7C
            c.eax = 0u;  // 0023ED7A xor eax, eax
        }
        c.edx = R32(c.esi + 0x14u);  // 0023ED7C mov edx, [esi+0x14]
        c.eax = R32(c.edx + c.eax * 4);  // 0023ED7F mov eax, [edx+eax*4]
    }
    ua = c.eax;
    c.ebx = c.eax;  // 0023ED84 mov ebx, eax
    if (ua == 0) goto loc_0023EC69;  // 0023ED86 jz 0x0023EC69
    c.eax = R32(c.eax + 0x28u);  // 0023ED8C mov eax, [eax+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_0023EC69;  // 0023ED92 jz 0x0023EC69
    c.ebp = c.eax;  // 0023ED98 mov ebp, eax
    goto loc_0023EC71;  // 0023ED9A jmp 0x0023EC71
}

// RE_DrawTextWithIcons (00241860): draws a text with inline icons: each text run and each icon as a picture
void RE_DrawTextWithIcons(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 00241860 sub esp, 0x30
    c.eax = R32(c.esp + 0x44u);  // 00241863 mov eax, [esp+0x44]
    LoadSS(c, 0, R32(c.eax));  // 00241867 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0024186B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00241871 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00241876 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0024187C movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00241881 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00241887 movss xmm0, dword ptr [eax+0x0C]
    c.eax = R32(c.esp + 0x48u);  // 0024188C mov eax, [esp+0x48]
    ua = c.eax;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00241892 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 00241898 xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0024189B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.eax);  // 002418A1 mov [esp+0x48], eax
    if (ua == 0) goto loc_00241A27;  // 002418A5 jz 0x00241A27
    Push(c, c.ebx);  // 002418AB push ebx
    Push(c, c.ebp);  // 002418AC push ebp
    c.ebp = R32(c.esp + 0x54u);  // 002418AD mov ebp, [esp+0x54]
    Push(c, c.esi);  // 002418B1 push esi
    Push(c, c.edi);  // 002418B2 push edi
loc_002418B3:
    c.ecx = c.esp + 0x58u;  // 002418B3 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 002418B7 push ecx
    c.edx = c.esp + 0x64u;  // 002418B8 lea edx, [esp+0x64]
    Push(c, c.edx);  // 002418BC push edx
    Push(c, c.eax);  // 002418BD push eax
    c.ebx = c.esp + 0x3Cu;  // 002418BE lea ebx, [esp+0x3C]
    c.eax = c.esp + 0x34u;  // 002418C2 lea eax, [esp+0x34]
    CallAt(c, 0x002375E0, 0x002418CB);  // 002418C6 call 0x002375E0
    c.esi = R32(c.esp + 0x34u);  // 002418CB mov esi, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 002418CF add esp, 0x0C
    ua = c.esi;
    c.edi = c.eax;  // 002418D4 mov edi, eax
    if (ua == 0) goto loc_00241943;  // 002418D6 jz 0x00241943
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_00241943;  // 002418DB jz 0x00241943
    c.eax = R32(c.esp + 0x64u);  // 002418DD mov eax, [esp+0x64]
    c.edx = R32(c.esp + 0x4Cu);  // 002418E1 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002418E5 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x44u);  // 002418EB addss xmm0, [esp+0x44]
    Push(c, c.eax);  // 002418F1 push eax
    c.eax = R32(c.esp + 0x4Cu);  // 002418F2 mov eax, [esp+0x4C]
    Push(c, 0x0u);  // 002418F6 push 0x00
    Push(c, c.ebp);  // 002418F8 push ebp
    Push(c, 0x0u);  // 002418F9 push 0x00
    Push(c, 0xFFFFFFFFu);  // 002418FB push 0xFFFFFFFF
    Push(c, c.esi);  // 002418FD push esi
    c.ecx = c.ebx;  // 002418FE mov ecx, ebx
    c.ebx = R32(c.esp + 0x68u);  // 00241900 mov ebx, [esp+0x68]
    Push(c, c.ecx);  // 00241904 push ecx
    Push(c, c.ebx);  // 00241905 push ebx
    Push(c, c.edx);  // 00241906 push edx
    Push(c, c.eax);  // 00241907 push eax
    Push(c, c.ecx);  // 00241908 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00241909 movss [esp], xmm0
    CallAt(c, 0x0023F570, 0x00241913);  // 0024190E call 0x0023F570
    c.esp = c.esp + 0x2Cu;  // 00241913 add esp, 0x2C
    if (c.edi == 0) goto loc_00241A17;  // 00241918 jz 0x00241A17
    c.ecx = R32(c.esp + 0x60u);  // 0024191E mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x4Cu);  // 00241922 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 00241926 push ecx
    Push(c, c.ebp);  // 00241927 push ebp
    Push(c, c.ebx);  // 00241928 push ebx
    Push(c, c.edx);  // 00241929 push edx
    Push(c, c.esi);  // 0024192A push esi
    CallAt(c, 0x0023FC70, 0x00241930);  // 0024192B call 0x0023FC70
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00241930 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x68u);  // 00241934 addss xmm0, [esp+0x68]
    c.esp = c.esp + 0x14u;  // 0024193A add esp, 0x14
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0024193D movss [esp+0x54], xmm0
loc_00241943:
    if (c.edi == 0) goto loc_00241A17;  // 00241945 jz 0x00241A17
    c.ebx = R32(c.esp + 0x58u);  // 0024194B mov ebx, [esp+0x58]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0024194F movss xmm0, dword ptr [esp+0x50]
    c.eax = c.esp + 0x30u;  // 00241955 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00241959 push eax
    c.ecx = c.esp + 0x30u;  // 0024195A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0024195E push ecx
    c.edx = c.esp + 0x18u;  // 0024195F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00241963 push edx
    c.eax = c.esp + 0x30u;  // 00241964 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00241968 push eax
    c.ecx = c.esp + 0x70u;  // 00241969 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0024196D push ecx
    c.edx = c.esp + 0x6Cu;  // 0024196E lea edx, [esp+0x6C]
    CallAt(c, 0x0023FAB0, 0x00241977);  // 00241972 call 0x0023FAB0
    c.edx = c.esp + 0x44u;  // 00241977 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0024197B push edx
    CallAt(c, 0x002361A0, 0x00241981);  // 0024197C call 0x002361A0
    x87_push(c, double(F(c.esp + 0x68u)));  // 00241981 fld [esp+0x68]
    { uint32_t ea = (uint32_t)(0x83F038u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00241985 fmul [0x0083F038]
    c.eax = R32(c.esp + 0x28u);  // 0024198B mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x3Cu);  // 0024198F mov ecx, [esp+0x3C]
    c.edx = c.esp + 0x2Cu;  // 00241993 lea edx, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00241997 fadd [esp+0x28]
    Push(c, c.edx);  // 0024199B push edx
    W32(c.esp + 0x30u, c.eax);  // 0024199C mov [esp+0x30], eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002419A0 fmul [0x0083EB24]
    c.eax = c.esp + 0x34u;  // 002419A6 lea eax, [esp+0x34]
    W32(c.esp + 0x34u, c.ecx);  // 002419AA mov [esp+0x34], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 002419AE fsubr [esp+0x64]
    Push(c, c.eax);  // 002419B2 push eax
    c.ecx = c.esp + 0x3Cu;  // 002419B3 lea ecx, [esp+0x3C]
    FstpF(c, c.esp + 0x3Cu);  // 002419B7 fstp [esp+0x3C]
    Push(c, c.ecx);  // 002419BB push ecx
    x87_push(c, double(F(c.esp + 0x78u)));  // 002419BC fld [esp+0x78]
    c.edx = c.esp + 0x44u;  // 002419C0 lea edx, [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002419C4 fadd [esp+0x68]
    Push(c, c.edx);  // 002419C8 push edx
    FstpF(c, c.esp + 0x48u);  // 002419C9 fstp [esp+0x48]
    CallAt(c, R32(0x95E6B0u), 0x002419D3);  // 002419CD call [0x0095E6B0]
    c.eax = R32(c.esp + 0x54u);  // 002419D3 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x3Cu);  // 002419D7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 002419DB mov edx, [esp+0x40]
    Push(c, c.eax);  // 002419DF push eax
    c.eax = R32(c.esp + 0x48u);  // 002419E0 mov eax, [esp+0x48]
    Push(c, 0x3F800000u);  // 002419E4 push 0x3F800000
    Push(c, 0x3F800000u);  // 002419E9 push 0x3F800000
    Push(c, 0x0u);  // 002419EE push 0x00
    Push(c, 0x0u);  // 002419F0 push 0x00
    Push(c, c.ecx);  // 002419F2 push ecx
    c.ecx = R32(c.esp + 0x60u);  // 002419F3 mov ecx, [esp+0x60]
    Push(c, c.edx);  // 002419F7 push edx
    Push(c, c.eax);  // 002419F8 push eax
    Push(c, c.ecx);  // 002419F9 push ecx
    CallAt(c, 0x002360F0, 0x002419FF);  // 002419FA call 0x002360F0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002419FF movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xA0u);  // 00241A05 addss xmm0, [esp+0xA0]
    c.esp = c.esp + 0x4Cu;  // 00241A0E add esp, 0x4C
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00241A11 movss [esp+0x54], xmm0
loc_00241A17:
    c.eax = R32(c.esp + 0x58u);  // 00241A17 mov eax, [esp+0x58]
    if (c.eax != 0) goto loc_002418B3;  // 00241A1D jnz 0x002418B3
    c.edi = Pop(c);  // 00241A23 pop edi
    c.esi = Pop(c);  // 00241A24 pop esi
    c.ebp = Pop(c);  // 00241A25 pop ebp
    c.ebx = Pop(c);  // 00241A26 pop ebx
loc_00241A27:
    c.esp = c.esp + 0x30u;  // 00241A27 add esp, 0x30
    return Ret(c);  // 00241A2A ret
}

// R_DrawDObjSkeleton (00241B40): draws a model's skeleton (debug): its bones from the root
void R_DrawDObjSkeleton(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00241B40 push ebp
    c.ebp = c.esp;  // 00241B41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00241B43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00241B46 sub esp, 0x94
    LoadSS(c, 0, R32(0x83ECCCu));  // 00241B4C movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ebx);  // 00241B54 push ebx
    Push(c, c.esi);  // 00241B55 push esi
    c.esi = c.eax;  // 00241B56 mov esi, eax
    c.ecx = R32(c.eax);  // 00241B58 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00241B5A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00241B5D mov eax, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esi + 0x24u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00241B60 movups xmm1, [esi+0x24]
    W32(c.esp + 0xCu, c.ecx);  // 00241B64 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 00241B68 mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 00241B6C mov [esp+0x14], eax
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00241B70 shufps xmm0, xmm0, 0x00
    c.ecx = c.esp + 0xCu;  // 00241B74 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00241B78 movups xmm2, [ecx]
    c.xmm[3] = c.xmm[0];  // 00241B7B movaps xmm3, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00241B7E mulps xmm3, xmm2
    c.edx = c.esp + 0x18u;  // 00241B81 lea edx, [esp+0x18]
    c.xmm[2] = c.xmm[1];  // 00241B85 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00241B88 addps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00241B8B movups [edx], xmm2
    c.ecx = c.esi + 0xCu;  // 00241B8E lea ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00241B91 mov edx, [ecx]
    W32(c.esp + 0xCu, c.edx);  // 00241B93 mov [esp+0x0C], edx
    c.eax = c.esp + 0x18u;  // 00241B97 lea eax, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00241B9B movups [eax], xmm1
    c.eax = R32(c.ecx + 0x4u);  // 00241B9E mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00241BA1 mov ecx, [ecx+0x08]
    W32(c.esp + 0x10u, c.eax);  // 00241BA4 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 00241BA8 mov [esp+0x14], ecx
    c.edx = c.esp + 0xCu;  // 00241BAC lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00241BB0 movups xmm2, [edx]
    c.xmm[3] = c.xmm[0];  // 00241BB3 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00241BB6 mulps xmm3, xmm2
    c.eax = c.esp + 0x18u;  // 00241BB9 lea eax, [esp+0x18]
    c.xmm[2] = c.xmm[1];  // 00241BBD movaps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00241BC0 addps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00241BC3 movups [eax], xmm2
    c.edx = c.esi + 0x18u;  // 00241BC6 lea edx, [esi+0x18]
    c.eax = R32(c.edx);  // 00241BC9 mov eax, [edx]
    c.ecx = c.esp + 0x18u;  // 00241BCB lea ecx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00241BCF movups [ecx], xmm1
    c.ecx = R32(c.edx + 0x4u);  // 00241BD2 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00241BD5 mov edx, [edx+0x08]
    W32(c.esp + 0xCu, c.eax);  // 00241BD8 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.ecx);  // 00241BDC mov [esp+0x10], ecx
    c.eax = c.esp + 0xCu;  // 00241BE0 lea eax, [esp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00241BE4 mov [esp+0x14], edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00241BE8 movups xmm2, [eax]
    c.eax = R32(c.ebp + 0x8u);  // 00241BEB mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00241BEE mulps xmm0, xmm2
    c.ecx = c.esp + 0x18u;  // 00241BF1 lea ecx, [esp+0x18]
    c.xmm[2] = c.xmm[1];  // 00241BF5 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00241BF8 addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00241BFB movups [ecx], xmm2
    c.ecx = uint32_t(R8(c.eax + 0x2Eu));  // 00241BFE movzx ecx, byte ptr [eax+0x2E]
    c.edx = c.esp + 0x18u;  // 00241C02 lea edx, [esp+0x18]
    c.ebx = 0u;  // 00241C06 xor ebx, ebx
    ua = c.ecx;
    Push(c, c.edi);  // 00241C0A push edi
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00241C0B movups [edx], xmm1
    W32(c.esp + 0x2Cu, c.ecx);  // 00241C0E mov [esp+0x2C], ecx
    if (int32_t(ua) <= 0) goto loc_00241CF0;  // 00241C12 jle 0x00241CF0
    c.ecx = 0x9u;  // 00241C18 mov ecx, 0x09
    c.edi = c.esp + 0x3Cu;  // 00241C1D lea edi, [esp+0x3C]
    x86_rep_movs(c, kernel::g_base, 4);  // 00241C21 rep movsd
    c.edi = R32(c.eax + 0x20u);  // 00241C23 mov edi, [eax+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00241C26 movaps [esp+0x90], xmm1
    c.esi = c.eax + 0x38u;  // 00241C2E lea esi, [eax+0x38]
loc_00241C31:
    c.eax = R32(c.esp + 0x3Cu);  // 00241C31 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00241C35 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00241C39 mov edx, [esp+0x44]
    W32(c.esp + 0x10u, c.eax);  // 00241C3D mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x48u);  // 00241C41 mov eax, [esp+0x48]
    W32(c.esp + 0x14u, c.ecx);  // 00241C45 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00241C49 mov ecx, [esp+0x4C]
    W32(c.esp + 0x18u, c.edx);  // 00241C4D mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x50u);  // 00241C51 mov edx, [esp+0x50]
    W32(c.esp + 0x30u, c.eax);  // 00241C55 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x54u);  // 00241C59 mov eax, [esp+0x54]
    W32(c.esp + 0x34u, c.ecx);  // 00241C5D mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00241C61 mov ecx, [esp+0x58]
    W32(c.esp + 0x38u, c.edx);  // 00241C65 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x5Cu);  // 00241C69 mov edx, [esp+0x5C]
    W32(c.esp + 0x1Cu, c.eax);  // 00241C6D mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 00241C71 mov [esp+0x20], ecx
    c.eax = c.esp + 0x10u;  // 00241C75 lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00241C79 movups xmm0, [eax]
    c.eax = R32(c.esi);  // 00241C7C mov eax, [esi]
    W32(c.esp + 0x24u, c.edx);  // 00241C7E mov [esp+0x24], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00241C82 movaps [esp+0x60], xmm0
    c.ecx = c.esp + 0x30u;  // 00241C87 lea ecx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00241C8B movups xmm0, [ecx]
    c.edx = c.esp + 0x1Cu;  // 00241C8E lea edx, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00241C92 movaps [esp+0x70], xmm0
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00241C97 movups xmm0, [edx]
    c.ecx = 0u;  // 00241C9A xor ecx, ecx
    c.edx = c.eax + 0x24u;  // 00241C9C lea edx, [eax+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00241C9F movaps [esp+0x80], xmm0
    if (R32(c.edx) != c.ecx) goto loc_00241CB9;  // 00241CA9 jnz 0x00241CB9
    goto loc_00241CB0;  // 00241CAB jmp 0x00241CB0
loc_00241CB0:
    c.edx = c.edx + 0x4u;  // 00241CB0 add edx, 0x04
    c.ecx = c.ecx + 1u;  // 00241CB3 inc ecx
    if (R32(c.edx) == 0x0u) goto loc_00241CB0;  // 00241CB7 jz 0x00241CB0
loc_00241CB9:
    c.eax = R32(c.eax + c.ecx * 4 + 0x24u);  // 00241CB9 mov eax, [eax+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 00241CBD mov ecx, [eax+0x08]
    c.edx = c.esp + 0x60u;  // 00241CC0 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00241CC4 push edx
    c.edx = R32(c.ebp + 0x8u);  // 00241CC5 mov edx, [ebp+0x08]
    c.edx = uint32_t(R8(c.edx + c.ebx * 1 + 0x60u));  // 00241CC8 movzx edx, byte ptr [edx+ebx*1+0x60]
    c.edx = c.edx << 6u;  // 00241CCD shl edx, 0x06
    Push(c, 0x0u);  // 00241CD0 push 0x00
    c.edx = c.edx + c.edi * 1 + 0x30u;  // 00241CD2 lea edx, [edx+edi*1+0x30]
    Push(c, c.edx);  // 00241CD6 push edx
    Push(c, c.ecx);  // 00241CD7 push ecx
    CallAt(c, 0x00240930, 0x00241CDD);  // 00241CD8 call 0x00240930
    c.eax = R32(c.esp + 0x3Cu);  // 00241CDD mov eax, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 00241CE1 add esp, 0x10
    c.ebx = c.ebx + 1u;  // 00241CE4 inc ebx
    c.esi = c.esi + 0x4u;  // 00241CE5 add esi, 0x04
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00241C31;  // 00241CEA jl 0x00241C31
loc_00241CF0:
    c.edi = Pop(c);  // 00241CF0 pop edi
    c.esi = Pop(c);  // 00241CF1 pop esi
    c.ebx = Pop(c);  // 00241CF2 pop ebx
    c.esp = c.ebp;  // 00241CF3 mov esp, ebp
    c.ebp = Pop(c);  // 00241CF5 pop ebp
    return Ret(c);  // 00241CF6 ret
}
}  // namespace decomp

DECOMP_FUNC(0023EC30) { decomp::RE_RegisterShader(ctx); }
DECOMP_FUNC(00241860) { decomp::RE_DrawTextWithIcons(ctx); }
DECOMP_FUNC(00241B40) { decomp::R_DrawDObjSkeleton(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: text widths.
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

// RE_TextWidth (0023FC70): measures a text string's width with button icons
void RE_TextWidth(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x8DB12Cu));  // 0023FC70 movss xmm0, dword ptr [0x008DB12C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 0023FC78 mulss xmm0, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0023FC7E mov eax, [esp+0x08]
    c.esp = c.esp - 0x420u;  // 0023FC82 sub esp, 0x420
    Push(c, c.esi);  // 0023FC88 push esi
    Push(c, c.edi);  // 0023FC89 push edi
    Push(c, c.ecx);  // 0023FC8A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0023FC8B movss [esp], xmm0
    Push(c, c.eax);  // 0023FC90 push eax
    CallAt(c, R32(0x95E6B4u), 0x0023FC97);  // 0023FC91 call [0x0095E6B4]
    c.edi = R32(c.esp + 0x434u);  // 0023FC97 mov edi, [esp+0x434]
    Push(c, 0x7Bu);  // 0023FC9E push 0x7B
    Push(c, c.edi);  // 0023FCA0 push edi
    c.esi = c.eax;  // 0023FCA1 mov esi, eax
    CallAt(c, 0x001EF5E0, 0x0023FCA8);  // 0023FCA3 call 0x001EF5E0
    c.esp = c.esp + 0x10u;  // 0023FCA8 add esp, 0x10
    if (c.eax != 0) {  // 0023FCAD jz 0x0023FCBE
        Push(c, 0x7Du);  // 0023FCAF push 0x7D
        Push(c, c.eax);  // 0023FCB1 push eax
        CallAt(c, 0x001EF5E0, 0x0023FCB7);  // 0023FCB2 call 0x001EF5E0
        c.esp = c.esp + 0x8u;  // 0023FCB7 add esp, 0x08
        if (c.eax != 0) goto loc_0023FCF6;  // 0023FCBC jnz 0x0023FCF6
    }
    x87_push(c, double(F(0x8DB12Cu)));  // 0023FCBE fld [0x008DB12C]
    Push(c, c.edi);  // 0023FCC4 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x438u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FCC5 fmul [esp+0x438]
    c.ecx = c.esp + 0x28u;  // 0023FCCC lea ecx, [esp+0x28]
    c.edx = c.esp + 0x10u;  // 0023FCD0 lea edx, [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 0023FCD4 fstp [esp+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0023FCD8 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0023FCDC push eax
    Push(c, c.eax);  // 0023FCDD push eax
    Push(c, c.ecx);  // 0023FCDE push ecx
    Push(c, c.edx);  // 0023FCDF push edx
    Push(c, c.esi);  // 0023FCE0 push esi
    CallAt(c, 0x00066310, 0x0023FCE6);  // 0023FCE1 call 0x00066310
    c.esp = c.esp + 0x18u;  // 0023FCE6 add esp, 0x18
loc_0023FCE9:
    c.eax = R32(c.esp + 0xCu);  // 0023FCE9 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 0023FCED pop edi
    c.esi = Pop(c);  // 0023FCEE pop esi
    c.esp = c.esp + 0x420u;  // 0023FCEF add esp, 0x420
    return Ret(c);  // 0023FCF5 ret
loc_0023FCF6:
    x87_push(c, double(F(0x8DB12Cu)));  // 0023FCF6 fld [0x008DB12C]
    Push(c, c.ebx);  // 0023FCFC push ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x438u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FCFD fmul [esp+0x438]
    c.ecx = c.esp + 0x18u;  // 0023FD04 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 0023FD08 mov dword ptr [esp+0x10], 0x00
    FstpF(c, c.esp + 0xCu);  // 0023FD10 fstp [esp+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0023FD14 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0023FD18 push eax
    Push(c, c.eax);  // 0023FD19 push eax
    c.eax = c.esp + 0x24u;  // 0023FD1A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0023FD1E push eax
    Push(c, c.ecx);  // 0023FD1F push ecx
    Push(c, 0x82D6E4u);  // 0023FD20 push 0x82D6E4
    Push(c, c.esi);  // 0023FD25 push esi
    CallAt(c, 0x00065F00, 0x0023FD2B);  // 0023FD26 call 0x00065F00
    c.ecx = R32(0x95F5E0u);  // 0023FD2B mov ecx, [0x0095F5E0]
    c.esp = c.esp + 0x18u;  // 0023FD31 add esp, 0x18
    c.edx = c.esp + 0x24u;  // 0023FD34 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0023FD38 push edx
    c.eax = c.esp + 0x24u;  // 0023FD39 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0023FD3D push eax
    Push(c, c.edi);  // 0023FD3E push edi
    Push(c, c.ecx);  // 0023FD3F push ecx
    c.ebx = c.esp + 0x3Cu;  // 0023FD40 lea ebx, [esp+0x3C]
    W32(c.esp + 0x30u, c.edi);  // 0023FD44 mov [esp+0x30], edi
    CallAt(c, 0x00296350, 0x0023FD4D);  // 0023FD48 call 0x00296350
    if ((c.eax & 0xFF) == 0) goto loc_0023FE89;  // 0023FD4F jz 0x0023FE89
loc_0023FD55:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 0023FD55 mov al, byte ptr [esp+0x2C]
    if ((c.eax & 0xFF) != 0) {  // 0023FD5B jz 0x0023FD9A
        x87_push(c, double(F(0x8DB12Cu)));  // 0023FD5D fld [0x008DB12C]
        c.edx = c.esp + 0x1Cu;  // 0023FD63 lea edx, [esp+0x1C]
        { uint32_t ea = (uint32_t)(c.esp + 0x438u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FD67 fmul [esp+0x438]
        c.ecx = c.esp + 0x2Cu;  // 0023FD6E lea ecx, [esp+0x2C]
        FstpF(c, c.esp + 0xCu);  // 0023FD72 fstp [esp+0x0C]
        c.eax = R32(c.esp + 0xCu);  // 0023FD76 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 0023FD7A push eax
        Push(c, c.eax);  // 0023FD7B push eax
        Push(c, c.edx);  // 0023FD7C push edx
        c.eax = c.esp + 0x24u;  // 0023FD7D lea eax, [esp+0x24]
        Push(c, c.eax);  // 0023FD81 push eax
        Push(c, c.ecx);  // 0023FD82 push ecx
        Push(c, c.esi);  // 0023FD83 push esi
        CallAt(c, 0x00065F00, 0x0023FD89);  // 0023FD84 call 0x00065F00
        c.eax = R32(c.esp + 0x28u);  // 0023FD89 mov eax, [esp+0x28]
        c.edx = R32(c.esp + 0x30u);  // 0023FD8D mov edx, [esp+0x30]
        c.esp = c.esp + 0x18u;  // 0023FD91 add esp, 0x18
        c.eax = c.eax + c.edx;  // 0023FD94 add eax, edx
        W32(c.esp + 0x10u, c.eax);  // 0023FD96 mov [esp+0x10], eax
    }
    c.edi = R32(c.esp + 0x24u);  // 0023FD9A mov edi, [esp+0x24]
    if (c.edi == 0) goto loc_0023FE62;  // 0023FDA0 jz 0x0023FE62
    c.edx = c.edi;  // 0023FDA6 mov edx, edi
    CallAt(c, 0x0023EC30, 0x0023FDAD);  // 0023FDA8 call 0x0023EC30
    if (c.eax != 0) {  // 0023FDAF jz 0x0023FE29
        c.ecx = R32(c.esp + 0x1Cu);  // 0023FDB1 mov ecx, [esp+0x1C]
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023FDB5 fild [esp+0x1C]
        if (int32_t(c.ecx) < 0) {  // 0023FDBB jnl 0x0023FDC3
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0023FDBD fadd [0x0083EB2C]
        }
        c.edx = R32(c.eax + 0x14u);  // 0023FDC3 mov edx, [eax+0x14]
        FstpF(c, c.esp + 0xCu);  // 0023FDC6 fstp [esp+0x0C]
        ua = c.edx;
        { uint32_t ea = (uint32_t)(c.eax + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023FDCC fild [eax+0x14]
        if (int32_t(ua) < 0) {  // 0023FDCF jnl 0x0023FDD7
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0023FDD1 fadd [0x0083EB2C]
        }
        FstpF(c, c.esp + 0x14u);  // 0023FDD7 fstp [esp+0x14]
        c.eax = R32(c.eax + 0x10u);  // 0023FDDB mov eax, [eax+0x10]
        ua = c.eax;
        x87_push(c, double(F(c.esp + 0xCu)));  // 0023FDE0 fld [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 0023FDE4 fdiv [esp+0x14]
        W32(c.esp + 0x14u, c.eax);  // 0023FDE8 mov [esp+0x14], eax
        FstpF(c, c.esp + 0xCu);  // 0023FDEC fstp [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023FDF0 fild [esp+0x14]
        if (int32_t(ua) < 0) {  // 0023FDF4 jnl 0x0023FDFC
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0023FDF6 fadd [0x0083EB2C]
        }
        c.ecx = R32(c.esp + 0x10u);  // 0023FDFC mov ecx, [esp+0x10]
        FstpF(c, c.esp + 0x14u);  // 0023FE00 fstp [esp+0x14]
        ua = c.ecx;
        x87_push(c, double(F(c.esp + 0x14u)));  // 0023FE06 fld [esp+0x14]
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FE0A fmul [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0023FE0E fild [esp+0x10]
        if (int32_t(ua) < 0) {  // 0023FE12 jnl 0x0023FE1A
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0023FE14 fadd [0x0083EB2C]
        }
        FstpF(c, c.esp + 0x14u);  // 0023FE1A fstp [esp+0x14]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0023FE1E fadd [esp+0x14]
        CallAt(c, 0x001F0BF4, 0x0023FE27);  // 0023FE22 call 0x001F0BF4
        goto loc_0023FE5E;  // 0023FE27 jmp 0x0023FE5E
    }
    x87_push(c, double(F(0x8DB12Cu)));  // 0023FE29 fld [0x008DB12C]
    c.edx = c.esp + 0x1Cu;  // 0023FE2F lea edx, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x438u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FE33 fmul [esp+0x438]
    FstpF(c, c.esp + 0xCu);  // 0023FE3A fstp [esp+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 0023FE3E mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0023FE42 push eax
    Push(c, c.eax);  // 0023FE43 push eax
    Push(c, c.edx);  // 0023FE44 push edx
    c.eax = c.esp + 0x24u;  // 0023FE45 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0023FE49 push eax
    Push(c, c.edi);  // 0023FE4A push edi
    Push(c, c.esi);  // 0023FE4B push esi
    CallAt(c, 0x00065F00, 0x0023FE51);  // 0023FE4C call 0x00065F00
    c.ecx = R32(c.esp + 0x30u);  // 0023FE51 mov ecx, [esp+0x30]
    c.eax = R32(c.esp + 0x28u);  // 0023FE55 mov eax, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0023FE59 add esp, 0x18
    c.eax = c.eax + c.ecx;  // 0023FE5C add eax, ecx
loc_0023FE5E:
    W32(c.esp + 0x10u, c.eax);  // 0023FE5E mov [esp+0x10], eax
loc_0023FE62:
    c.ecx = R32(c.esp + 0x20u);  // 0023FE62 mov ecx, [esp+0x20]
    c.edx = c.esp + 0x24u;  // 0023FE66 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0023FE6A push edx
    c.edx = R32(0x95F5E0u);  // 0023FE6B mov edx, [0x0095F5E0]
    c.eax = c.esp + 0x24u;  // 0023FE71 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0023FE75 push eax
    Push(c, c.ecx);  // 0023FE76 push ecx
    Push(c, c.edx);  // 0023FE77 push edx
    c.ebx = c.esp + 0x3Cu;  // 0023FE78 lea ebx, [esp+0x3C]
    CallAt(c, 0x00296350, 0x0023FE81);  // 0023FE7C call 0x00296350
    if ((c.eax & 0xFF) != 0) goto loc_0023FD55;  // 0023FE83 jnz 0x0023FD55
loc_0023FE89:
    c.ecx = R32(c.esp + 0x20u);  // 0023FE89 mov ecx, [esp+0x20]
    ua = c.ecx;
    c.ebx = Pop(c);  // 0023FE8F pop ebx
    if (ua == 0) goto loc_0023FCE9;  // 0023FE90 jz 0x0023FCE9
    x87_push(c, double(F(0x8DB12Cu)));  // 0023FE96 fld [0x008DB12C]
    c.edx = c.esp + 0x14u;  // 0023FE9C lea edx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x434u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0023FEA0 fmul [esp+0x434]
    FstpF(c, c.esp + 0x8u);  // 0023FEA7 fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 0023FEAB mov eax, [esp+0x08]
    Push(c, c.eax);  // 0023FEAF push eax
    Push(c, c.eax);  // 0023FEB0 push eax
    c.eax = c.esp + 0x20u;  // 0023FEB1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0023FEB5 push eax
    Push(c, c.edx);  // 0023FEB6 push edx
    Push(c, c.ecx);  // 0023FEB7 push ecx
    Push(c, c.esi);  // 0023FEB8 push esi
    CallAt(c, 0x00065F00, 0x0023FEBE);  // 0023FEB9 call 0x00065F00
    c.eax = R32(c.esp + 0x24u);  // 0023FEBE mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x2Cu);  // 0023FEC2 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0023FEC6 add esp, 0x18
    c.edi = Pop(c);  // 0023FEC9 pop edi
    c.eax = c.eax + c.ecx;  // 0023FECA add eax, ecx
    c.esi = Pop(c);  // 0023FECC pop esi
    c.esp = c.esp + 0x420u;  // 0023FECD add esp, 0x420
    return Ret(c);  // 0023FED3 ret
}
}  // namespace decomp

DECOMP_FUNC(0023FC70) { decomp::RE_TextWidth(ctx); }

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

// RE_Shutdown (002372E0): the renderer shut down (the argument printed, Com_Printf): its 22 commands removed (Cmd_RemoveCommand [0x95e660]), its texture 0x95f6c8 freed (nglFreeTexture) and the renderer's started flag 0x95e390 cleared
void RE_Shutdown(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002372E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002372E4 push eax
    Push(c, 0x83C058u);  // 002372E5 push 0x83C058
    Push(c, 0x0u);  // 002372EA push 0x00
    CallAt(c, R32(0x95E630u), 0x002372F2);  // 002372EC call [0x0095E630]
    Push(c, 0x83C04Cu);  // 002372F2 push 0x83C04C
    CallAt(c, R32(0x95E660u), 0x002372FD);  // 002372F7 call [0x0095E660]
    Push(c, 0x83C108u);  // 002372FD push 0x83C108
    CallAt(c, R32(0x95E660u), 0x00237308);  // 00237302 call [0x0095E660]
    Push(c, 0x83C118u);  // 00237308 push 0x83C118
    CallAt(c, R32(0x95E660u), 0x00237313);  // 0023730D call [0x0095E660]
    Push(c, 0x83C040u);  // 00237313 push 0x83C040
    CallAt(c, R32(0x95E660u), 0x0023731E);  // 00237318 call [0x0095E660]
    Push(c, 0x83C034u);  // 0023731E push 0x83C034
    CallAt(c, R32(0x95E660u), 0x00237329);  // 00237323 call [0x0095E660]
    Push(c, 0x83C028u);  // 00237329 push 0x83C028
    CallAt(c, R32(0x95E660u), 0x00237334);  // 0023732E call [0x0095E660]
    Push(c, 0x83C020u);  // 00237334 push 0x83C020
    CallAt(c, R32(0x95E660u), 0x0023733F);  // 00237339 call [0x0095E660]
    Push(c, 0x83C014u);  // 0023733F push 0x83C014
    CallAt(c, R32(0x95E660u), 0x0023734A);  // 00237344 call [0x0095E660]
    Push(c, 0x83C008u);  // 0023734A push 0x83C008
    CallAt(c, R32(0x95E660u), 0x00237355);  // 0023734F call [0x0095E660]
    Push(c, 0x83C000u);  // 00237355 push 0x83C000
    CallAt(c, R32(0x95E660u), 0x00237360);  // 0023735A call [0x0095E660]
    Push(c, 0x83BFF4u);  // 00237360 push 0x83BFF4
    CallAt(c, R32(0x95E660u), 0x0023736B);  // 00237365 call [0x0095E660]
    Push(c, 0x83BFE8u);  // 0023736B push 0x83BFE8
    CallAt(c, R32(0x95E660u), 0x00237376);  // 00237370 call [0x0095E660]
    Push(c, 0x83BFDCu);  // 00237376 push 0x83BFDC
    CallAt(c, R32(0x95E660u), 0x00237381);  // 0023737B call [0x0095E660]
    c.esp = c.esp + 0x40u;  // 00237381 add esp, 0x40
    Push(c, 0x83BFD0u);  // 00237384 push 0x83BFD0
    CallAt(c, R32(0x95E660u), 0x0023738F);  // 00237389 call [0x0095E660]
    Push(c, 0x83BFC4u);  // 0023738F push 0x83BFC4
    CallAt(c, R32(0x95E660u), 0x0023739A);  // 00237394 call [0x0095E660]
    Push(c, 0x83BFB8u);  // 0023739A push 0x83BFB8
    CallAt(c, R32(0x95E660u), 0x002373A5);  // 0023739F call [0x0095E660]
    Push(c, 0x83BFACu);  // 002373A5 push 0x83BFAC
    CallAt(c, R32(0x95E660u), 0x002373B0);  // 002373AA call [0x0095E660]
    Push(c, 0x83BFA0u);  // 002373B0 push 0x83BFA0
    CallAt(c, R32(0x95E660u), 0x002373BB);  // 002373B5 call [0x0095E660]
    Push(c, 0x83BF90u);  // 002373BB push 0x83BF90
    CallAt(c, R32(0x95E660u), 0x002373C6);  // 002373C0 call [0x0095E660]
    c.eax = R32(0x95F6C8u);  // 002373C6 mov eax, [0x0095F6C8]
    c.esp = c.esp + 0x18u;  // 002373CB add esp, 0x18
    if (c.eax != 0) {  // 002373D0 jz 0x002373E5
        Push(c, c.eax);  // 002373D2 push eax
        CallAt(c, 0x0006ECE0, 0x002373D8);  // 002373D3 call 0x0006ECE0
        c.esp = c.esp + 0x4u;  // 002373D8 add esp, 0x04
        W32(0x95F6C8u, 0x0u);  // 002373DB mov dword ptr [0x0095F6C8], 0x00
    }
    W32(0x95E390u, 0x0u);  // 002373E5 mov dword ptr [0x0095E390], 0x00
    return Ret(c);  // 002373EF ret
}

// R_Init (0023D8A0): the renderer's init: the banner printed (Com_Printf [0x95e630]), the 0x9f dwords of 0x95e390 cleared, Swap_Init, R_Register, R_ClearFrameLists and GLimp_Init, 0x95f6a8 cleared and the finished banner printed
void R_Init(X86Context& c) {
    Push(c, c.edi);  // 0023D8A0 push edi
    Push(c, 0x83C08Cu);  // 0023D8A1 push 0x83C08C
    Push(c, 0x0u);  // 0023D8A6 push 0x00
    CallAt(c, R32(0x95E630u), 0x0023D8AE);  // 0023D8A8 call [0x0095E630]
    c.eax = 0u;  // 0023D8AE xor eax, eax
    c.ecx = 0x9Fu;  // 0023D8B0 mov ecx, 0x9F
    c.edi = 0x95E390u;  // 0023D8B5 mov edi, 0x95E390
    x86_rep_stos(c, kernel::g_base, 4);  // 0023D8BA rep stosd
    CallAt(c, 0x002B0140, 0x0023D8C1);  // 0023D8BC call 0x002B0140
    CallAt(c, 0x0023C4E0, 0x0023D8C6);  // 0023D8C1 call 0x0023C4E0
    CallAt(c, 0x00234CF0, 0x0023D8CB);  // 0023D8C6 call 0x00234CF0
    CallAt(c, 0x00235AD0, 0x0023D8D0);  // 0023D8CB call 0x00235AD0
    Push(c, 0x83C06Cu);  // 0023D8D0 push 0x83C06C
    Push(c, 0x0u);  // 0023D8D5 push 0x00
    W32(0x95F6A8u, 0x0u);  // 0023D8D7 mov dword ptr [0x0095F6A8], 0x00
    CallAt(c, R32(0x95E630u), 0x0023D8E7);  // 0023D8E1 call [0x0095E630]
    c.esp = c.esp + 0x10u;  // 0023D8E7 add esp, 0x10
    c.edi = Pop(c);  // 0023D8EA pop edi
    return Ret(c);  // 0023D8EB ret
}

// Actor_CopySpawnerFields (00248460): the spawn fields of the spawner edi copied to the new actor (the argument): each field of the table 0x82ff38 (16 bytes: offset, type) by its type (strings assigned with ScriptString_Assign, vectors three words, ints, shorts, bytes, floats), then the five script strings +0x260 .. +0x280
void Actor_CopySpawnerFields(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x82FF38u);  // 00248460 mov eax, [0x0082FF38]
    ua = c.eax;
    Push(c, c.ebx);  // 00248467 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00248468 mov ebx, [esp+0x08]
    if (ua == 0) goto loc_002484EB;  // 0024846C jz 0x002484EB
    Push(c, c.esi);  // 0024846E push esi
    c.esi = 0x82FF3Cu;  // 0024846F mov esi, 0x82FF3C
loc_00248474:
    c.eax = R32(c.esi + 0x4u);  // 00248474 mov eax, [esi+0x04]
    if (c.eax > 0xEu) goto loc_002484E0;  // 0024847A jnbe 0x002484E0
    c.eax = uint32_t(R8(c.eax + 0x248548u));  // 0024847C movzx eax, byte ptr [eax+0x248548]
    switch (R32(c.eax * 4 + 0x24852Cu)) {  // 00248483 jmp [eax*4+0x24852C]
    case 0x2484B8u: goto loc_002484B8;
    case 0x2484C2u: goto loc_002484C2;
    case 0x2484D8u: goto loc_002484D8;
    case 0x2484CEu: goto loc_002484CE;
    case 0x24849Au: goto loc_0024849A;
    case 0x24848Au: goto loc_0024848A;
    case 0x2484E0u: goto loc_002484E0;
    default: return Jump(c, R32(c.eax * 4 + 0x24852Cu));
    }
loc_0024848A:
    c.eax = R32(c.esi);  // 0024848A mov eax, [esi]
    c.ecx = c.eax + c.edi * 1;  // 0024848C lea ecx, [eax+edi*1]
    Push(c, c.ecx);  // 0024848F push ecx
    c.ecx = c.eax + c.ebx * 1;  // 00248490 lea ecx, [eax+ebx*1]
    CallAt(c, 0x0011D600, 0x00248498);  // 00248493 call 0x0011D600
    goto loc_002484E0;  // 00248498 jmp 0x002484E0
loc_0024849A:
    c.eax = R32(c.esi);  // 0024849A mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 1);  // 0024849C mov edx, [eax+edi*1]
    W32(c.eax + c.ebx * 1, c.edx);  // 0024849F mov [eax+ebx*1], edx
    c.eax = R32(c.esi);  // 002484A2 mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 1 + 0x4u);  // 002484A4 mov ecx, [eax+edi*1+0x04]
    W32(c.eax + c.ebx * 1 + 0x4u, c.ecx);  // 002484A8 mov [eax+ebx*1+0x04], ecx
    c.eax = R32(c.esi);  // 002484AC mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 1 + 0x8u);  // 002484AE mov edx, [eax+edi*1+0x08]
    W32(c.eax + c.ebx * 1 + 0x8u, c.edx);  // 002484B2 mov [eax+ebx*1+0x08], edx
    goto loc_002484E0;  // 002484B6 jmp 0x002484E0
loc_002484B8:
    c.eax = R32(c.esi);  // 002484B8 mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 1);  // 002484BA mov ecx, [eax+edi*1]
    W32(c.eax + c.ebx * 1, c.ecx);  // 002484BD mov [eax+ebx*1], ecx
    goto loc_002484E0;  // 002484C0 jmp 0x002484E0
loc_002484C2:
    c.eax = R32(c.esi);  // 002484C2 mov eax, [esi]
    SetLow16(c.edx, uint32_t(R16(c.eax + c.edi * 1)));  // 002484C4 mov dx, word ptr [eax+edi*1]
    W16(c.eax + c.ebx * 1, uint16_t((c.edx & 0xFFFF)));  // 002484C8 mov word ptr [eax+ebx*1], dx
    goto loc_002484E0;  // 002484CC jmp 0x002484E0
loc_002484CE:
    c.eax = R32(c.esi);  // 002484CE mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 1);  // 002484D0 mov edx, [eax+edi*1]
    W32(c.eax + c.ebx * 1, c.edx);  // 002484D3 mov [eax+ebx*1], edx
    goto loc_002484E0;  // 002484D6 jmp 0x002484E0
loc_002484D8:
    c.eax = R32(c.esi);  // 002484D8 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 002484DA mov cl, byte ptr [eax+edi*1]
    W8(c.eax + c.ebx * 1, uint8_t((c.ecx & 0xFF)));  // 002484DD mov byte ptr [eax+ebx*1], cl
loc_002484E0:
    c.eax = R32(c.esi + 0xCu);  // 002484E0 mov eax, [esi+0x0C]
    c.esi = c.esi + 0x10u;  // 002484E3 add esi, 0x10
    if (c.eax != 0) goto loc_00248474;  // 002484E8 jnz 0x00248474
    c.esi = Pop(c);  // 002484EA pop esi
loc_002484EB:
    c.edx = R32(c.edi + 0x260u);  // 002484EB mov edx, [edi+0x260]
    W32(c.ebx + 0x260u, c.edx);  // 002484F1 mov [ebx+0x260], edx
    c.eax = R32(c.edi + 0x270u);  // 002484F7 mov eax, [edi+0x270]
    W32(c.ebx + 0x270u, c.eax);  // 002484FD mov [ebx+0x270], eax
    c.ecx = R32(c.edi + 0x268u);  // 00248503 mov ecx, [edi+0x268]
    W32(c.ebx + 0x268u, c.ecx);  // 00248509 mov [ebx+0x268], ecx
    c.edx = R32(c.edi + 0x278u);  // 0024850F mov edx, [edi+0x278]
    W32(c.ebx + 0x278u, c.edx);  // 00248515 mov [ebx+0x278], edx
    c.eax = R32(c.edi + 0x280u);  // 0024851B mov eax, [edi+0x280]
    W32(c.ebx + 0x280u, c.eax);  // 00248521 mov [ebx+0x280], eax
    c.ebx = Pop(c);  // 00248527 pop ebx
    return Ret(c);  // 00248528 ret
}

// Loc_InitLanguageFromDashboard (0030F210): the game's language (0x95f5dc) from the dashboard's (XGetLanguage, by a jump table: English 0, German 1, French 2, Spanish 3, Italian 4); any other: 2 when the video standard (XGetVideoStandard) is 3, else 0
//@file renderer/tr_main.cpp
void Loc_InitLanguageFromDashboard(X86Context& c) {
    CallAt(c, 0x001E6F2A, 0x0030F215);  // 0030F210 call 0x001E6F2A
    c.eax = c.eax - 1u;  // 0030F215 dec eax
    if (c.eax > 0x5u) goto loc_0030F259;  // 0030F219 jnbe 0x0030F259
    switch (R32(c.eax * 4 + 0x30F274u)) {  // 0030F21B jmp [eax*4+0x30F274]
    case 0x30F24Eu: goto loc_0030F24E;
    case 0x30F259u: goto loc_0030F259;
    case 0x30F22Du: goto loc_0030F22D;
    case 0x30F243u: goto loc_0030F243;
    case 0x30F222u: goto loc_0030F222;
    case 0x30F238u: goto loc_0030F238;
    default: return Jump(c, R32(c.eax * 4 + 0x30F274u));
    }
loc_0030F222:
    W32(0x95F5DCu, 0x3u);  // 0030F222 mov dword ptr [0x0095F5DC], 0x03
    return Ret(c);  // 0030F22C ret
loc_0030F22D:
    W32(0x95F5DCu, 0x1u);  // 0030F22D mov dword ptr [0x0095F5DC], 0x01
    return Ret(c);  // 0030F237 ret
loc_0030F238:
    W32(0x95F5DCu, 0x4u);  // 0030F238 mov dword ptr [0x0095F5DC], 0x04
    return Ret(c);  // 0030F242 ret
loc_0030F243:
    W32(0x95F5DCu, 0x2u);  // 0030F243 mov dword ptr [0x0095F5DC], 0x02
    return Ret(c);  // 0030F24D ret
loc_0030F24E:
    W32(0x95F5DCu, 0x0u);  // 0030F24E mov dword ptr [0x0095F5DC], 0x00
    return Ret(c);  // 0030F258 ret
loc_0030F259:
    CallAt(c, 0x001E75DF, 0x0030F25E);  // 0030F259 call 0x001E75DF
    c.ecx = 0u;  // 0030F25E xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0x3u) ? 1u : 0u);  // 0030F263 setnz cl
    c.ecx = c.ecx - 1u;  // 0030F266 dec ecx
    c.ecx = c.ecx & 0x2u;  // 0030F267 and ecx, 0x02
    W32(0x95F5DCu, c.ecx);  // 0030F26A mov [0x0095F5DC], ecx
    return Ret(c);  // 0030F270 ret
}
}  // namespace decomp

DECOMP_FUNC(002372E0) { decomp::RE_Shutdown(ctx); }
DECOMP_FUNC(0023D8A0) { decomp::R_Init(ctx); }
DECOMP_FUNC(00248460) { decomp::Actor_CopySpawnerFields(ctx); }
DECOMP_FUNC(0030F210) { decomp::Loc_InitLanguageFromDashboard(ctx); }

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
inline double& ST_a3r8(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r8(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r8(c, 0));
    x87_pop(c);
}
}  // namespace

// SCR_DrawLoadingText (00296200): draws the loading screen text with the render state set up for 2D
void SCR_DrawLoadingText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F5DCu);  // 00296200 mov eax, [0x0095F5DC]
    c.esp = c.esp - 0x74u;  // 00296205 sub esp, 0x74
    c.eax = c.eax - 1u;  // 00296208 dec eax
    ua = c.eax; ub = 0x3u;
    Push(c, c.esi);  // 0029620C push esi
    c.esi = 0x837774u;  // 0029620D mov esi, 0x837774
    if (ua > ub) goto loc_00296235;  // 00296212 jnbe 0x00296235
    switch (R32(c.eax * 4 + 0x29633Cu)) {  // 00296214 jmp [eax*4+0x29633C]
    case 0x29621Bu: goto loc_0029621B;
    case 0x296229u: goto loc_00296229;
    case 0x296230u: goto loc_00296230;
    case 0x296222u: goto loc_00296222;
    default: return Jump(c, R32(c.eax * 4 + 0x29633Cu));
    }
loc_0029621B:
    c.esi = 0x837768u;  // 0029621B mov esi, 0x837768
    goto loc_00296235;  // 00296220 jmp 0x00296235
loc_00296222:
    c.esi = 0x837750u;  // 00296222 mov esi, 0x837750
    goto loc_00296235;  // 00296227 jmp 0x00296235
loc_00296229:
    c.esi = 0x83773Cu;  // 00296229 mov esi, 0x83773C
    goto loc_00296235;  // 0029622E jmp 0x00296235
loc_00296230:
    c.esi = 0x837730u;  // 00296230 mov esi, 0x837730
loc_00296235:
    c.eax = c.esp + 0x14u;  // 00296235 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00296239 push eax
    CallAt(c, 0x0005DDB0, 0x0029623F);  // 0029623A call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0029623F push 0x43F00000
    Push(c, 0x44200000u);  // 00296244 push 0x44200000
    Push(c, 0x0u);  // 00296249 push 0x00
    c.ecx = c.esp + 0x24u;  // 0029624B lea ecx, [esp+0x24]
    Push(c, 0x0u);  // 0029624F push 0x00
    Push(c, c.ecx);  // 00296251 push ecx
    CallAt(c, 0x0005DED0, 0x00296257);  // 00296252 call 0x0005DED0
    c.edx = c.esp + 0x2Cu;  // 00296257 lea edx, [esp+0x2C]
    Push(c, 0x96000000u);  // 0029625B push 0x96000000
    Push(c, c.edx);  // 00296260 push edx
    CallAt(c, 0x0005DEB0, 0x00296266);  // 00296261 call 0x0005DEB0
    c.eax = c.esp + 0x34u;  // 00296266 lea eax, [esp+0x34]
    Push(c, 0x43960000u);  // 0029626A push 0x43960000
    Push(c, c.eax);  // 0029626F push eax
    CallAt(c, 0x0005DF20, 0x00296275);  // 00296270 call 0x0005DF20
    Push(c, 0x0u);  // 00296275 push 0x00
    c.ecx = c.esp + 0x40u;  // 00296277 lea ecx, [esp+0x40]
    Push(c, 0x2u);  // 0029627B push 0x02
    Push(c, c.ecx);  // 0029627D push ecx
    CallAt(c, 0x0005DE40, 0x00296283);  // 0029627E call 0x0005DE40
    c.eax = R32(0x95F8D4u);  // 00296283 mov eax, [0x0095F8D4]
    c.esp = c.esp + 0x34u;  // 00296288 add esp, 0x34
    if (c.eax == 0) goto loc_00296336;  // 0029628D jz 0x00296336
    Push(c, c.edi);  // 00296293 push edi
    Push(c, c.esi);  // 00296294 push esi
    c.edx = c.esp + 0x18u;  // 00296295 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00296299 push edx
    c.ecx = c.esp + 0x10u;  // 0029629A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0029629E push ecx
    Push(c, c.eax);  // 0029629F push eax
    CallAt(c, 0x000662C0, 0x002962A5);  // 002962A0 call 0x000662C0
    c.eax = R32(c.esp + 0x18u);  // 002962A5 mov eax, [esp+0x18]
    c.edx = 0x280u;  // 002962A9 mov edx, 0x280
    c.edx = c.edx - c.eax;  // 002962AE sub edx, eax
    c.esp = c.esp + 0x10u;  // 002962B0 add esp, 0x10
    ua = c.edx;
    W32(c.esp + 0xCu, c.edx);  // 002962B5 mov [esp+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002962B9 fild [esp+0x0C]
    if (int32_t(ua) < 0) {  // 002962BD jnl 0x002962C5
        { uint32_t ea = (uint32_t)(0x83ECC0u); double s = kernel::G<double>(ea); double d = ST_a3r8(c, 0); ST_a3r8(c, 0) = x87_prec(c, (d + s)); }  // 002962BF fadd [0x0083ECC0]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST_a3r8(c, 0); x87_pop(c); }  // 002962C5 fstp [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, kernel::G<double>(ea)); }  // 002962C9 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST_a3r8(c, 0); ST_a3r8(c, 0) = x87_prec(c, (d * s)); }  // 002962CD fmul [0x0083ECB0]
    CallAt(c, 0x001F0BF4, 0x002962D8);  // 002962D3 call 0x001F0BF4
    W32(c.esp + 0x8u, c.eax);  // 002962D8 mov [esp+0x08], eax
    c.edi = 0x2u;  // 002962DC mov edi, 0x02
loc_002962E1:
    Push(c, 0x3u);  // 002962E1 push 0x03
    CallAt(c, 0x0005E430, 0x002962E8);  // 002962E3 call 0x0005E430
    c.eax = c.esp + 0x1Cu;  // 002962E8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002962EC push eax
    CallAt(c, 0x0005E270, 0x002962F2);  // 002962ED call 0x0005E270
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002962F2 fild [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 002962F6 mov ecx, [esp+0x10]
    ua = c.ecx;
    c.eax = R32(0x95F8D4u);  // 002962FC mov eax, [0x0095F8D4]
    Push(c, c.esi);  // 00296301 push esi
    Push(c, 0x3F800000u);  // 00296302 push 0x3F800000
    Push(c, 0x3F800000u);  // 00296307 push 0x3F800000
    Push(c, 0xE0FFFFFFu);  // 0029630C push 0xE0FFFFFF
    Push(c, 0x0u);  // 00296311 push 0x00
    Push(c, 0x435C0000u);  // 00296313 push 0x435C0000
    if (int32_t(ua) < 0) {  // 00296318 jnl 0x00296320
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r8(c, 0); ST_a3r8(c, 0) = x87_prec(c, (d + s)); }  // 0029631A fadd [0x0083EB2C]
    }
    FstpF_a3r8(c, c.esp + 0x2Cu);  // 00296320 fstp [esp+0x2C]
    c.edx = R32(c.esp + 0x2Cu);  // 00296324 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 00296328 push edx
    Push(c, c.eax);  // 00296329 push eax
    CallAt(c, 0x00066490, 0x0029632F);  // 0029632A call 0x00066490
    c.esp = c.esp + 0x28u;  // 0029632F add esp, 0x28
    c.edi = c.edi - 1u;  // 00296332 dec edi
    if (c.edi != 0) goto loc_002962E1;  // 00296333 jnz 0x002962E1
    c.edi = Pop(c);  // 00296335 pop edi
loc_00296336:
    c.esi = Pop(c);  // 00296336 pop esi
    c.esp = c.esp + 0x74u;  // 00296337 add esp, 0x74
    return Ret(c);  // 0029633A ret
}
}  // namespace decomp

DECOMP_FUNC(00296200) { decomp::SCR_DrawLoadingText(ctx); }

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

// Stream_LoadBtr (0023A1B0): loads the world map's BTR data, erroring on a second load
void Stream_LoadBtr(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 0023A1B0 mov eax, [esp+0x08]
    c.edx = R32(c.eax + 0x7Cu);  // 0023A1B4 mov edx, [eax+0x7C]
    c.edx = c.edx + c.eax;  // 0023A1B7 add edx, eax
    Push(c, c.eax);  // 0023A1B9 push eax
    c.ecx = c.edx;  // 0023A1BA mov ecx, edx
    W32(0x95F6B8u, c.eax);  // 0023A1BC mov [0x0095F6B8], eax
    W32(c.eax + 0x7Cu, c.edx);  // 0023A1C1 mov [eax+0x7C], edx
    CallAt(c, 0x00055B00, 0x0023A1C9);  // 0023A1C4 call 0x00055B00
    c.eax = R32(0x95F6B8u);  // 0023A1C9 mov eax, [0x0095F6B8]
    CallAt(c, 0x000292A0, 0x0023A1D3);  // 0023A1CE call 0x000292A0
    c.eax = R32(0x95E394u);  // 0023A1D3 mov eax, [0x0095E394]
    if (c.eax != 0) {  // 0023A1DA jz 0x0023A1EC
        Push(c, 0x83C524u);  // 0023A1DC push 0x83C524
        Push(c, 0x1u);  // 0023A1E1 push 0x01
        CallAt(c, R32(0x95E634u), 0x0023A1E9);  // 0023A1E3 call [0x0095E634]
        c.esp = c.esp + 0x8u;  // 0023A1E9 add esp, 0x08
    }
    Push(c, c.edi);  // 0023A1EC push edi
    c.eax = 0u;  // 0023A1ED xor eax, eax
    c.ecx = 0x43u;  // 0023A1EF mov ecx, 0x43
    c.edi = 0x988BD8u;  // 0023A1F4 mov edi, 0x988BD8
    x86_rep_stos(c, kernel::g_base, 4);  // 0023A1F9 rep stosd
    c.eax = R32(c.esp + 0x8u);  // 0023A1FB mov eax, [esp+0x08]
    Push(c, 0x7Fu);  // 0023A1FF push 0x7F
    Push(c, c.eax);  // 0023A201 push eax
    Push(c, 0x988BD8u);  // 0023A202 push 0x988BD8
    W32(0x95E394u, 0x1u);  // 0023A207 mov dword ptr [0x0095E394], 0x01
    W32(0x95E608u, 0x0u);  // 0023A211 mov dword ptr [0x0095E608], 0x00
    CallAt(c, 0x001EED80, 0x0023A220);  // 0023A21B call 0x001EED80
    SetLow8(c.ecx, uint32_t(R8(0x988BD8u)));  // 0023A220 mov cl, byte ptr [0x00988BD8]
    c.esp = c.esp + 0xCu;  // 0023A226 add esp, 0x0C
    ua = (c.ecx & 0xFF);
    c.eax = 0x988BD8u;  // 0023A22B mov eax, 0x988BD8
    W8(0x988C57u, uint8_t(0x0u));  // 0023A230 mov byte ptr [0x00988C57], 0x00
    c.edx = c.eax;  // 0023A237 mov edx, eax
    c.edi = Pop(c);  // 0023A239 pop edi
    if (ua == 0) goto loc_0023A250;  // 0023A23A jz 0x0023A250
    c.esp = c.esp;  // 0023A23C lea esp, [esp]
loc_0023A240:
    if ((c.ecx & 0xFF) == 0x2Fu) {  // 0023A243 jnz 0x0023A248
        c.edx = c.eax + 0x1u;  // 0023A245 lea edx, [eax+0x01]
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0023A248 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0023A24B inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023A240;  // 0023A24E jnz 0x0023A240
loc_0023A250:
    Push(c, 0x7Fu);  // 0023A250 push 0x7F
    Push(c, c.edx);  // 0023A252 push edx
    Push(c, 0x988C58u);  // 0023A253 push 0x988C58
    CallAt(c, 0x001EED80, 0x0023A25D);  // 0023A258 call 0x001EED80
    SetLow8(c.ecx, uint32_t(R8(0x988C58u)));  // 0023A25D mov cl, byte ptr [0x00988C58]
    c.esp = c.esp + 0xCu;  // 0023A263 add esp, 0x0C
    ua = (c.ecx & 0xFF);
    W8(0x988CD7u, uint8_t(0x0u));  // 0023A268 mov byte ptr [0x00988CD7], 0x00
    c.eax = 0x988C58u;  // 0023A26F mov eax, 0x988C58
    if (ua == 0) goto loc_0023A285;  // 0023A274 jz 0x0023A285
loc_0023A276:
    if ((c.ecx & 0xFF) == 0x2Eu) goto loc_0023A285;  // 0023A279 jz 0x0023A285
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0023A27B mov byte ptr [eax], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0023A27D mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0023A280 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0023A276;  // 0023A283 jnz 0x0023A276
loc_0023A285:
    W8(c.eax, uint8_t(0x0u));  // 0023A285 mov byte ptr [eax], 0x00
    W32(0x95E608u, 0x988BD8u);  // 0023A288 mov dword ptr [0x0095E608], 0x988BD8
    goto loc_002AAD90;  // 0023A292 jmp 0x002AAD90
loc_002AAD90:
    c.ecx = R32(0x95F6B8u);  // 002AAD90 mov ecx, [0x0095F6B8]
    W32(0x935688u, 0x9356B0u);  // 002AAD96 mov dword ptr [0x00935688], 0x9356B0
    c.eax = 0u;  // 002AADA0 xor eax, eax
    goto loc_002AADB0;  // 002AADA2 jmp 0x002AADB0
loc_002AADB0:
    c.edx = c.eax + 0x9356D4u;  // 002AADB0 lea edx, [eax+0x9356D4]
    W32(c.eax + 0x9356C8u, c.edx);  // 002AADB6 mov [eax+0x9356C8], edx
    c.eax = c.eax + 0x24u;  // 002AADBC add eax, 0x24
    if (c.eax < 0x8FDCu) goto loc_002AADB0;  // 002AADC4 jb 0x002AADB0
    W32(0x93E6A4u, 0x0u);  // 002AADC6 mov dword ptr [0x0093E6A4], 0x00
    LoadSS(c, 0, R32(c.ecx + 0x70u));  // 002AADD0 movss xmm0, dword ptr [ecx+0x70]
    LoadSS(c, 1, R32(c.ecx + 0x74u));  // 002AADD5 movss xmm1, dword ptr [ecx+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x64u);  // 002AADDA subss xmm0, [ecx+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x68u);  // 002AADDF subss xmm1, [ecx+0x68]
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002AADE7 jb 0x002AADF0
        c.eax = 0x1u;  // 002AADE9 mov eax, 0x01
        goto loc_002AADF2;  // 002AADEE jmp 0x002AADF2
    }
    c.eax = 0u;  // 002AADF0 xor eax, eax
loc_002AADF2:
    W32(0x935664u, c.eax);  // 002AADF2 mov [0x00935664], eax
    LoadSS(c, 0, R32(c.ecx + c.eax * 4 + 0x70u));  // 002AADF7 movss xmm0, dword ptr [ecx+eax*4+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + c.eax * 4 + 0x64u);  // 002AADFD addss xmm0, [ecx+eax*4+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 002AAE03 mulss xmm0, [0x0083EB24]
    c.eax = 0x93568Cu;  // 002AAE0B mov eax, 0x93568C
    W32(0x935670u, c.xmm[0].u[0]);  // 002AAE10 movss [0x00935670], xmm0
    W32(0x935680u, c.eax);  // 002AAE18 mov [0x00935680], eax
    W32(0x935684u, c.eax);  // 002AAE1D mov [0x00935684], eax
    c.eax = R32(c.ecx + 0x50u);  // 002AAE22 mov eax, [ecx+0x50]
    W32(0x935660u, c.eax);  // 002AAE25 mov [0x00935660], eax
    c.edx = R32(c.ecx + 0x54u);  // 002AAE2A mov edx, [ecx+0x54]
    W32(0x935658u, c.edx);  // 002AAE2D mov [0x00935658], edx
    c.eax = R32(c.ecx + 0x4Cu);  // 002AAE33 mov eax, [ecx+0x4C]
    W32(0x93565Cu, c.eax);  // 002AAE36 mov [0x0093565C], eax
    return Ret(c);  // 002AAE3B ret
}

// R_ParseTextIcon (0023FAB0): parses a text icon definition
void R_ParseTextIcon(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0023FAB0 mov eax, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECD8u);  // 0023FAB4 mulss xmm0, [0x0083ECD8]
    c.ecx = R32(c.esp + 0xCu);  // 0023FABC mov ecx, [esp+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 0023FAC0 movss [eax], xmm0
    c.eax = R32(c.esp + 0x10u);  // 0023FAC4 mov eax, [esp+0x10]
    c.esp = c.esp - 0x80u;  // 0023FAC8 sub esp, 0x80
    W32(c.ecx, c.xmm[0].u[0]);  // 0023FACE movss [ecx], xmm0
    Push(c, c.ebp);  // 0023FAD2 push ebp
    c.ebp = R32(c.esp + 0x98u);  // 0023FAD3 mov ebp, [esp+0x98]
    Push(c, c.edi);  // 0023FADA push edi
    W32(c.eax, 0x0u);  // 0023FADB mov dword ptr [eax], 0x00
    c.eax = 0u;  // 0023FAE1 xor eax, eax
    c.ecx = 0x20u;  // 0023FAE3 mov ecx, 0x20
    c.edi = c.esp + 0x8u;  // 0023FAE8 lea edi, [esp+0x08]
    x86_rep_stos(c, kernel::g_base, 4);  // 0023FAEC rep stosd
    c.ecx = R32(c.esp + 0x8Cu);  // 0023FAEE mov ecx, [esp+0x8C]
    c.eax = R32(c.ecx);  // 0023FAF5 mov eax, [ecx]
    c.edi = 0u;  // 0023FAF7 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0023FC0B;  // 0023FAFB jle 0x0023FC0B
    LoadSS(c, 0, R32(0x83EB30u));  // 0023FB01 movss xmm0, dword ptr [0x0083EB30]
    LoadSS(c, 1, R32(0x83F004u));  // 0023FB09 movss xmm1, dword ptr [0x0083F004]
    Push(c, c.esi);  // 0023FB11 push esi
loc_0023FB12:
    c.eax = 0u;  // 0023FB12 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edi * 2)));  // 0023FB14 mov ax, word ptr [ebx+edi*2]
    c.esi = (c.eax & 0xFFFF);  // 0023FB18 movzx esi, ax
    c.esi = c.esi >> 8u;  // 0023FB1B shr esi, 0x08
    c.eax = c.eax & 0xFFu;  // 0023FB1E and eax, 0xFF
    c.ecx = c.eax;  // 0023FB23 mov ecx, eax
    c.eax = c.esi - 0xDu;  // 0023FB25 lea eax, [esi-0x0D]
    if (c.eax > 0x5u) goto loc_0023FB90;  // 0023FB2B jnbe 0x0023FB90
    switch (R32(c.eax * 4 + 0x23FC14u)) {  // 0023FB2D jmp [eax*4+0x23FC14]
    case 0x23FB34u: goto loc_0023FB34;
    case 0x23FB47u: goto loc_0023FB47;
    case 0x23FB5Au: goto loc_0023FB5A;
    case 0x23FB6Du: goto loc_0023FB6D;
    case 0x23FB76u: goto loc_0023FB76;
    case 0x23FBACu: goto loc_0023FBAC;
    default: return Jump(c, R32(c.eax * 4 + 0x23FC14u));
    }
loc_0023FB34:
    if (c.ebp == 0) goto loc_0023FB8D;  // 0023FB36 jz 0x0023FB8D
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0023FB38 cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0023FB3C mulss xmm2, xmm0
    W32(c.ebp, c.xmm[2].u[0]);  // 0023FB40 movss [ebp], xmm2
    goto loc_0023FB8D;  // 0023FB45 jmp 0x0023FB8D
loc_0023FB47:
    if (c.ebp == 0) goto loc_0023FB8D;  // 0023FB49 jz 0x0023FB8D
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0023FB4B cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0023FB4F mulss xmm2, xmm0
    W32(c.ebp + 0x4u, c.xmm[2].u[0]);  // 0023FB53 movss [ebp+0x04], xmm2
    goto loc_0023FB8D;  // 0023FB58 jmp 0x0023FB8D
loc_0023FB5A:
    if (c.ebp == 0) goto loc_0023FB8D;  // 0023FB5C jz 0x0023FB8D
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0023FB5E cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0023FB62 mulss xmm2, xmm0
    W32(c.ebp + 0x8u, c.xmm[2].u[0]);  // 0023FB66 movss [ebp+0x08], xmm2
    goto loc_0023FB8D;  // 0023FB6B jmp 0x0023FB8D
loc_0023FB6D:
    c.eax = R32(c.esp + 0x94u);  // 0023FB6D mov eax, [esp+0x94]
    goto loc_0023FB7D;  // 0023FB74 jmp 0x0023FB7D
loc_0023FB76:
    c.eax = R32(c.esp + 0x98u);  // 0023FB76 mov eax, [esp+0x98]
loc_0023FB7D:
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0023FB7D cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0023FB81 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);  // 0023FB85 mulss xmm2, [eax]
    W32(c.eax, c.xmm[2].u[0]);  // 0023FB89 movss [eax], xmm2
loc_0023FB8D:
    W32(c.edx, R32(c.edx) + 0x2u);  // 0023FB8D add dword ptr [edx], 0x02
loc_0023FB90:
    c.eax = R32(c.esp + 0x90u);  // 0023FB90 mov eax, [esp+0x90]
    c.ecx = R32(c.eax);  // 0023FB97 mov ecx, [eax]
    c.edi = c.edi + 1u;  // 0023FB99 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0023FB12;  // 0023FB9C jl 0x0023FB12
    c.esi = Pop(c);  // 0023FBA2 pop esi
    c.edi = Pop(c);  // 0023FBA3 pop edi
    c.ebp = Pop(c);  // 0023FBA4 pop ebp
    c.esp = c.esp + 0x80u;  // 0023FBA5 add esp, 0x80
    return Ret(c);  // 0023FBAB ret
loc_0023FBAC:
    if (c.esi != 0x12u) goto loc_0023FBEE;  // 0023FBAF jnz 0x0023FBEE
    c.esi = c.esp + 0xCu;  // 0023FBB1 lea esi, [esp+0x0C]
loc_0023FBB5:
    if (c.ecx == 0) goto loc_0023FBEE;  // 0023FBB7 jz 0x0023FBEE
    c.ebp = R32(c.esp + 0x90u);  // 0023FBB9 mov ebp, [esp+0x90]
    c.eax = R32(c.ebp);  // 0023FBC0 mov eax, [ebp]
    c.eax = c.eax - 1u;  // 0023FBC3 dec eax
    if (int32_t(c.edi) >= int32_t(c.eax)) goto loc_0023FBF5;  // 0023FBC6 jnl 0x0023FBF5
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0023FBC8 mov byte ptr [esi], cl
    c.ecx = R32(c.edx);  // 0023FBCA mov ecx, [edx]
    c.ecx = c.ecx + 0x2u;  // 0023FBCC add ecx, 0x02
    c.esi = c.esi + 1u;  // 0023FBCF inc esi
    c.eax = 0u;  // 0023FBD0 xor eax, eax
    W32(c.edx, c.ecx);  // 0023FBD2 mov [edx], ecx
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edi * 2 + 0x2u)));  // 0023FBD4 mov ax, word ptr [ebx+edi*2+0x02]
    c.edi = c.edi + 1u;  // 0023FBD9 inc edi
    c.ecx = c.eax;  // 0023FBDA mov ecx, eax
    c.eax = c.eax & 0xFF00u;  // 0023FBDC and eax, 0xFF00
    c.ecx = c.ecx & 0xFFu;  // 0023FBE1 and ecx, 0xFF
    if (c.eax == 0x1200u) goto loc_0023FBB5;  // 0023FBEC jz 0x0023FBB5
loc_0023FBEE:
    c.ebp = R32(c.esp + 0x90u);  // 0023FBEE mov ebp, [esp+0x90]
loc_0023FBF5:
    c.edx = c.esp + 0xCu;  // 0023FBF5 lea edx, [esp+0x0C]
    CallAt(c, 0x0023EC30, 0x0023FBFE);  // 0023FBF9 call 0x0023EC30
    c.edx = R32(c.esp + 0x9Cu);  // 0023FBFE mov edx, [esp+0x9C]
    W32(c.edx, c.eax);  // 0023FC05 mov [edx], eax
    W32(c.ebp, R32(c.ebp) - c.edi);  // 0023FC07 sub [ebp], edi
    c.esi = Pop(c);  // 0023FC0A pop esi
loc_0023FC0B:
    c.edi = Pop(c);  // 0023FC0B pop edi
    c.ebp = Pop(c);  // 0023FC0C pop ebp
    c.esp = c.esp + 0x80u;  // 0023FC0D add esp, 0x80
    return Ret(c);  // 0023FC13 ret
}

// Stream_ResolveXmpbSkeletons (00241D00): resolves the skeletons of streamed XMPB models
void Stream_ResolveXmpbSkeletons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xA0u;  // 00241D00 sub esp, 0xA0
    Push(c, c.ebx);  // 00241D06 push ebx
    c.ebx = R32(c.esp + 0xA8u);  // 00241D07 mov ebx, [esp+0xA8]
    c.eax = R32(c.ebx + 0x10u);  // 00241D0E mov eax, [ebx+0x10]
    Push(c, c.esi);  // 00241D11 push esi
    c.esi = 0u;  // 00241D12 xor esi, esi
    ua = c.eax;
    W32(c.esp + 0x8u, c.esi);  // 00241D16 mov [esp+0x08], esi
    if (int32_t(ua) == 0) goto loc_00241E94;  // 00241D1A jbe 0x00241E94
    Push(c, c.ebp);  // 00241D20 push ebp
    Push(c, c.edi);  // 00241D21 push edi
loc_00241D22:
    ua = c.esi; ub = R32(c.ebx + 0x10u);
    c.eax = c.esi;  // 00241D25 mov eax, esi
    if (ua >= ub) {  // 00241D27 jb 0x00241D2B
        c.eax = 0u;  // 00241D29 xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x14u);  // 00241D2B mov ecx, [ebx+0x14]
    c.edi = R32(c.ecx + c.eax * 4);  // 00241D2E mov edi, [ecx+eax*4]
    c.eax = R32(c.edi + 0x34u);  // 00241D31 mov eax, [edi+0x34]
    if (c.eax != 0) {  // 00241D36 jz 0x00241D6A
        Push(c, c.eax);  // 00241D38 push eax
        c.ecx = c.esp + 0x74u;  // 00241D39 lea ecx, [esp+0x74]
        CallAt(c, 0x00011060, 0x00241D42);  // 00241D3D call 0x00011060
        c.ecx = R32(c.esp + 0xB8u);  // 00241D42 mov ecx, [esp+0xB8]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 00241D49 mov byte ptr [esp+0x20], 0x00
        c.edx = R32(c.esp + 0x20u);  // 00241D4E mov edx, [esp+0x20]
        Push(c, c.edx);  // 00241D52 push edx
        c.edx = R32(0x95F630u);  // 00241D53 mov edx, [0x0095F630]
        c.eax = c.esp + 0x74u;  // 00241D59 lea eax, [esp+0x74]
        Push(c, c.eax);  // 00241D5D push eax
        Push(c, c.ecx);  // 00241D5E push ecx
        Push(c, c.edx);  // 00241D5F push edx
        SetLow8(c.eax, 0u);  // 00241D60 xor al, al
        CallAt(c, 0x002901F0, 0x00241D67);  // 00241D62 call 0x002901F0
        W32(c.edi + 0x38u, c.eax);  // 00241D67 mov [edi+0x38], eax
    }
    c.eax = R32(c.edi + 0x10u);  // 00241D6A mov eax, [edi+0x10]
    c.ebp = 0u;  // 00241D6D xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00241E82;  // 00241D71 jbe 0x00241E82
loc_00241D77:
    ua = c.ebp; ub = R32(c.edi + 0x10u);
    c.eax = c.ebp;  // 00241D7A mov eax, ebp
    if (ua >= ub) {  // 00241D7C jb 0x00241D80
        c.eax = 0u;  // 00241D7E xor eax, eax
    }
    c.ecx = R32(c.edi + 0x14u);  // 00241D80 mov ecx, [edi+0x14]
    c.eax = c.eax + c.eax * 2;  // 00241D83 lea eax, [eax+eax*2]
    c.esi = R32(c.ecx + c.eax * 4);  // 00241D86 mov esi, [ecx+eax*4]
    if (c.esi != 0) {  // 00241D8B jz 0x00241DFA
        Push(c, c.esi);  // 00241D8D push esi
        CallAt(c, 0x002F5470, 0x00241D93);  // 00241D8E call 0x002F5470
        Push(c, c.esi);  // 00241D93 push esi
        Push(c, 0x1Fu);  // 00241D94 push 0x1F
        c.edx = c.esp + 0x28u;  // 00241D96 lea edx, [esp+0x28]
        c.ebx = c.eax;  // 00241D9A mov ebx, eax
        Push(c, c.edx);  // 00241D9C push edx
        c.eax = c.esp + 0x60u;  // 00241D9D lea eax, [esp+0x60]
        Push(c, c.eax);  // 00241DA1 push eax
        CallAt(c, 0x000442E0, 0x00241DA7);  // 00241DA2 call 0x000442E0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 00241DA7 mov al, byte ptr [esp+0x30]
        c.ecx = (c.eax & 0xFF);  // 00241DAB movzx ecx, al
        Push(c, c.ecx);  // 00241DAE push ecx
        c.edx = c.esp + 0x68u;  // 00241DAF lea edx, [esp+0x68]
        Push(c, c.edx);  // 00241DB3 push edx
        W8(c.esp + 0x8Bu, uint8_t((c.eax & 0xFF)));  // 00241DB4 mov byte ptr [esp+0x8B], al
        Push(c, 0x1Fu);  // 00241DBB push 0x1F
        c.eax = c.esp + 0x38u;  // 00241DBD lea eax, [esp+0x38]
        Push(c, c.eax);  // 00241DC1 push eax
        c.ecx = c.esp + 0x54u;  // 00241DC2 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00241DC6 push ecx
        W32(c.esp + 0x54u, c.ebx);  // 00241DC7 mov [esp+0x54], ebx
        CallAt(c, 0x00044370, 0x00241DD0);  // 00241DCB call 0x00044370
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x40u)));  // 00241DD0 mov dl, byte ptr [esp+0x40]
        c.esp = c.esp + 0x28u;  // 00241DD4 add esp, 0x28
        c.eax = c.esp + 0x2Cu;  // 00241DD7 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 00241DDB push eax
        c.ecx = c.esp + 0x28u;  // 00241DDC lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00241DE0 push ecx
        c.esi = 0x95FE00u;  // 00241DE1 mov esi, 0x95FE00
        W8(c.esp + 0x57u, uint8_t((c.edx & 0xFF)));  // 00241DE6 mov byte ptr [esp+0x57], dl
        CallAt(c, 0x000148B0, 0x00241DEF);  // 00241DEA call 0x000148B0
        c.ecx = c.ebx;  // 00241DEF mov ecx, ebx
        c.ebx = R32(c.esp + 0xB4u);  // 00241DF1 mov ebx, [esp+0xB4]
        goto loc_00241DFC;  // 00241DF8 jmp 0x00241DFC
    }
    c.ecx = 0u;  // 00241DFA xor ecx, ecx
loc_00241DFC:
    ua = c.ebp; ub = R32(c.edi + 0x10u);
    c.eax = c.ebp;  // 00241DFF mov eax, ebp
    if (ua >= ub) {  // 00241E01 jb 0x00241E05
        c.eax = 0u;  // 00241E03 xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 00241E05 lea edx, [eax+eax*2]
    c.eax = R32(c.edi + 0x14u);  // 00241E08 mov eax, [edi+0x14]
    W32(c.eax + c.edx * 4 + 0x4u, c.ecx);  // 00241E0B mov [eax+edx*4+0x04], ecx
    ua = c.ebp; ub = R32(c.edi + 0x20u);
    c.eax = c.ebp;  // 00241E12 mov eax, ebp
    if (ua >= ub) {  // 00241E14 jb 0x00241E18
        c.eax = 0u;  // 00241E16 xor eax, eax
    }
    c.ecx = R32(c.edi + 0x24u);  // 00241E18 mov ecx, [edi+0x24]
    if (R32(c.ecx + c.eax * 4) != 0x0u) {  // 00241E1F jz 0x00241E72
        ua = c.ebp; ub = R32(c.edi + 0x20u);
        c.eax = c.ebp;  // 00241E24 mov eax, ebp
        if (ua >= ub) {  // 00241E26 jb 0x00241E2A
            c.eax = 0u;  // 00241E28 xor eax, eax
        }
        c.edx = R32(c.edi + 0x24u);  // 00241E2A mov edx, [edi+0x24]
        c.eax = R32(c.edx + c.eax * 4);  // 00241E2D mov eax, [edx+eax*4]
        Push(c, c.eax);  // 00241E30 push eax
        c.ecx = c.esp + 0x94u;  // 00241E31 lea ecx, [esp+0x94]
        CallAt(c, 0x00011060, 0x00241E3D);  // 00241E38 call 0x00011060
        c.edx = R32(c.esp + 0xB8u);  // 00241E3D mov edx, [esp+0xB8]
        c.eax = R32(0x95F630u);  // 00241E44 mov eax, [0x0095F630]
        W8(c.esp + 0x14u, uint8_t(0x0u));  // 00241E49 mov byte ptr [esp+0x14], 0x00
        c.ecx = R32(c.esp + 0x14u);  // 00241E4E mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00241E52 push ecx
        Push(c, c.edx);  // 00241E53 push edx
        Push(c, c.eax);  // 00241E54 push eax
        SetLow8(c.eax, 0u);  // 00241E55 xor al, al
        c.ecx = c.esp + 0x9Cu;  // 00241E57 lea ecx, [esp+0x9C]
        CallAt(c, 0x002904B0, 0x00241E63);  // 00241E5E call 0x002904B0
        ua = c.ebp; ub = R32(c.edi + 0x28u);
        c.ecx = c.ebp;  // 00241E66 mov ecx, ebp
        if (ua >= ub) {  // 00241E68 jb 0x00241E6C
            c.ecx = 0u;  // 00241E6A xor ecx, ecx
        }
        c.edx = R32(c.edi + 0x2Cu);  // 00241E6C mov edx, [edi+0x2C]
        W32(c.edx + c.ecx * 4, c.eax);  // 00241E6F mov [edx+ecx*4], eax
    }
    c.eax = R32(c.edi + 0x10u);  // 00241E72 mov eax, [edi+0x10]
    c.ebp = c.ebp + 1u;  // 00241E75 inc ebp
    if (c.ebp < c.eax) goto loc_00241D77;  // 00241E78 jb 0x00241D77
    c.esi = R32(c.esp + 0x10u);  // 00241E7E mov esi, [esp+0x10]
loc_00241E82:
    c.eax = R32(c.ebx + 0x10u);  // 00241E82 mov eax, [ebx+0x10]
    c.esi = c.esi + 1u;  // 00241E85 inc esi
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);  // 00241E88 mov [esp+0x10], esi
    if (ua < ub) goto loc_00241D22;  // 00241E8C jb 0x00241D22
    c.edi = Pop(c);  // 00241E92 pop edi
    c.ebp = Pop(c);  // 00241E93 pop ebp
loc_00241E94:
    c.esi = Pop(c);  // 00241E94 pop esi
    c.ebx = Pop(c);  // 00241E95 pop ebx
    c.esp = c.esp + 0xA0u;  // 00241E96 add esp, 0xA0
    return Ret(c, 0x8);  // 00241E9C ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(0023A1B0) { decomp::Stream_LoadBtr(ctx); }
DECOMP_FUNC(0023FAB0) { decomp::R_ParseTextIcon(ctx); }
DECOMP_FUNC(00241D00) { decomp::Stream_ResolveXmpbSkeletons(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
}  // namespace

// RE_AddPolyToScene (0023EE60): adds a polygon to the scene
void RE_AddPolyToScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023EE60 push ebp
    c.ebp = c.esp;  // 0023EE61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023EE63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0023EE66 sub esp, 0x64
    ua = R32(c.ebp + 0xCu); ub = 0x4u;
    Push(c, c.ebx);  // 0023EE6D push ebx
    Push(c, c.esi);  // 0023EE6E push esi
    Push(c, c.edi);  // 0023EE6F push edi
    if (ua != ub) goto loc_0023F0B5;  // 0023EE70 jnz 0x0023F0B5
    c.ecx = R32(0x9025A8u);  // 0023EE76 mov ecx, [0x009025A8]
    c.ecx = c.ecx + 0xFu;  // 0023EE7C add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0023EE7F and ecx, 0xFFFFFFF0
    ua = c.ecx;
    c.eax = c.ecx + 0x28u;  // 0023EE82 lea eax, [ecx+0x28]
    W32(0x9025A8u, c.eax);  // 0023EE85 mov [0x009025A8], eax
    if (ua != 0) {  // 0023EE8A jz 0x0023EE9D
        c.edx = R32(c.ebp + 0x8u);  // 0023EE8C mov edx, [ebp+0x08]
        Push(c, 0x2u);  // 0023EE8F push 0x02
        Push(c, 0x3u);  // 0023EE91 push 0x03
        Push(c, c.edx);  // 0023EE93 push edx
        CallAt(c, 0x00047200, 0x0023EE99);  // 0023EE94 call 0x00047200
        c.esi = c.eax;  // 0023EE99 mov esi, eax
        goto loc_0023EE9F;  // 0023EE9B jmp 0x0023EE9F
    }
    c.esi = 0u;  // 0023EE9D xor esi, esi
loc_0023EE9F:
    Push(c, 0x0u);  // 0023EE9F push 0x00
    Push(c, 0x0u);  // 0023EEA1 push 0x00
    Push(c, 0x1u);  // 0023EEA3 push 0x01
    Push(c, 0x40000u);  // 0023EEA5 push 0x40000
    CallAt(c, 0x00066DA0, 0x0023EEAF);  // 0023EEAA call 0x00066DA0
    Push(c, 0x0u);  // 0023EEAF push 0x00
    Push(c, 0x4u);  // 0023EEB1 push 0x04
    Push(c, 0x8u);  // 0023EEB3 push 0x08
    CallAt(c, R32(0x902928u), 0x0023EEBB);  // 0023EEB5 call [0x00902928]
    c.edi = c.eax;  // 0023EEBB mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0023EEBD add esp, 0x1C
    if (c.edi != 0) {  // 0023EEC2 jz 0x0023EECA
        W32(c.edi, 0x83BE78u);  // 0023EEC4 mov dword ptr [edi], 0x83BE78
    }
    Push(c, 0x18u);  // 0023EECA push 0x18
    Push(c, 0x0u);  // 0023EECC push 0x00
    Push(c, 0x0u);  // 0023EECE push 0x00
    Push(c, 0x1u);  // 0023EED0 push 0x01
    Push(c, 0x4u);  // 0023EED2 push 0x04
    Push(c, c.esi);  // 0023EED4 push esi
    Push(c, c.edi);  // 0023EED5 push edi
    CallAt(c, 0x00066F40, 0x0023EEDB);  // 0023EED6 call 0x00066F40
    c.eax = R32(c.edi + 0x4u);  // 0023EEDB mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0023EEDE mov ecx, [eax+0x24]
    c.esp = c.esp + 0x1Cu;  // 0023EEE1 add esp, 0x1C
    if ((c.ecx & 0x40000u) == 0) {  // 0023EEEA jnz 0x0023EEFE
        Push(c, 0x0u);  // 0023EEEC push 0x00
        Push(c, 0x0u);  // 0023EEEE push 0x00
        c.ecx = c.eax + 0x44u;  // 0023EEF0 lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0023EEF8);  // 0023EEF3 call 0x00066940
        c.ecx = R32(c.edi + 0x4u);  // 0023EEF8 mov ecx, [edi+0x04]
        W32(c.ecx + 0x44u, c.eax);  // 0023EEFB mov [ecx+0x44], eax
    }
    Push(c, 0x18u);  // 0023EEFE push 0x18
    Push(c, 0x4u);  // 0023EF00 push 0x04
    W32(c.esp + 0x20u, c.edi);  // 0023EF02 mov [esp+0x20], edi
    W32(c.esp + 0x24u, 0x0u);  // 0023EF06 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x1Cu, 0x83BE3Cu);  // 0023EF0E mov dword ptr [esp+0x1C], 0x83BE3C
    CallAt(c, 0x0001D280, 0x0023EF1B);  // 0023EF16 call 0x0001D280
    c.esi = R32(c.ebp + 0x10u);  // 0023EF1B mov esi, [ebp+0x10]
    c.edx = uint32_t(R8(c.esi + 0x1Du));  // 0023EF1E movzx edx, byte ptr [esi+0x1D]
    c.eax = 0u;  // 0023EF22 xor eax, eax
    SetHigh8(c.eax, uint32_t(R8(c.esi + 0x1Fu)));  // 0023EF24 mov ah, byte ptr [esi+0x1F]
    c.ecx = uint32_t(R8(c.esi + 0x1Eu));  // 0023EF27 movzx ecx, byte ptr [esi+0x1E]
    c.ebx = 0u;  // 0023EF2B xor ebx, ebx
    SetHigh8(c.ebx, uint32_t(R8(c.esi + 0x3Fu)));  // 0023EF2D mov bh, byte ptr [esi+0x3F]
    LoadSS(c, 0, R32(c.esi));  // 0023EF30 movss xmm0, dword ptr [esi]
    c.esp = c.esp + 0x8u;  // 0023EF34 add esp, 0x08
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1Cu)));  // 0023EF37 mov al, byte ptr [esi+0x1C]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x3Cu)));  // 0023EF3A mov bl, byte ptr [esi+0x3C]
    c.eax = c.eax << 8u;  // 0023EF3D shl eax, 0x08
    c.eax = c.eax | c.edx;  // 0023EF40 or eax, edx
    c.edx = uint32_t(R8(c.esi + 0x3Du));  // 0023EF42 movzx edx, byte ptr [esi+0x3D]
    c.ebx = c.ebx << 8u;  // 0023EF46 shl ebx, 0x08
    c.ebx = c.ebx | c.edx;  // 0023EF49 or ebx, edx
    c.edx = 0u;  // 0023EF4B xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + 0x5Fu)));  // 0023EF4D mov dh, byte ptr [esi+0x5F]
    c.eax = c.eax << 8u;  // 0023EF50 shl eax, 0x08
    c.eax = c.eax | c.ecx;  // 0023EF53 or eax, ecx
    c.ecx = uint32_t(R8(c.esi + 0x3Eu));  // 0023EF55 movzx ecx, byte ptr [esi+0x3E]
    c.ebx = c.ebx << 8u;  // 0023EF59 shl ebx, 0x08
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x5Cu)));  // 0023EF5C mov dl, byte ptr [esi+0x5C]
    c.ebx = c.ebx | c.ecx;  // 0023EF5F or ebx, ecx
    c.ecx = uint32_t(R8(c.esi + 0x5Du));  // 0023EF61 movzx ecx, byte ptr [esi+0x5D]
    c.edx = c.edx << 8u;  // 0023EF65 shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0023EF68 or edx, ecx
    c.ecx = uint32_t(R8(c.esi + 0x5Eu));  // 0023EF6A movzx ecx, byte ptr [esi+0x5E]
    c.edx = c.edx << 8u;  // 0023EF6E shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0023EF71 or edx, ecx
    c.ecx = uint32_t(R8(c.esi + 0x7Du));  // 0023EF73 movzx ecx, byte ptr [esi+0x7D]
    W32(c.esp + 0x28u, c.edx);  // 0023EF77 mov [esp+0x28], edx
    c.edx = 0u;  // 0023EF7B xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + 0x7Fu)));  // 0023EF7D mov dh, byte ptr [esi+0x7F]
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x7Cu)));  // 0023EF80 mov dl, byte ptr [esi+0x7C]
    c.edx = c.edx << 8u;  // 0023EF83 shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0023EF86 or edx, ecx
    c.ecx = uint32_t(R8(c.esi + 0x7Eu));  // 0023EF88 movzx ecx, byte ptr [esi+0x7E]
    c.edx = c.edx << 8u;  // 0023EF8C shl edx, 0x08
    c.edx = c.edx | c.ecx;  // 0023EF8F or edx, ecx
    c.ecx = R32(c.esi + 0xCu);  // 0023EF91 mov ecx, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 0023EF94 mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x10u);  // 0023EF98 mov edx, [esi+0x10]
    Push(c, c.edx);  // 0023EF9B push edx
    c.edx = R32(c.esi + 0x8u);  // 0023EF9C mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0023EF9F push ecx
    Push(c, c.eax);  // 0023EFA0 push eax
    c.eax = R32(c.esi + 0x4u);  // 0023EFA1 mov eax, [esi+0x04]
    Push(c, c.edx);  // 0023EFA4 push edx
    Push(c, c.eax);  // 0023EFA5 push eax
    c.eax = c.esp + 0x28u;  // 0023EFA6 lea eax, [esp+0x28]
    CallAt(c, 0x000295D0, 0x0023EFAF);  // 0023EFAA call 0x000295D0
    c.ecx = R32(c.esi + 0x30u);  // 0023EFAF mov ecx, [esi+0x30]
    c.edx = R32(c.esi + 0x2Cu);  // 0023EFB2 mov edx, [esi+0x2C]
    c.eax = R32(c.esi + 0x28u);  // 0023EFB5 mov eax, [esi+0x28]
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 0023EFB8 movss xmm0, dword ptr [esi+0x20]
    Push(c, c.ecx);  // 0023EFBD push ecx
    c.ecx = R32(c.esi + 0x24u);  // 0023EFBE mov ecx, [esi+0x24]
    Push(c, c.edx);  // 0023EFC1 push edx
    Push(c, c.ebx);  // 0023EFC2 push ebx
    Push(c, c.eax);  // 0023EFC3 push eax
    Push(c, c.ecx);  // 0023EFC4 push ecx
    c.eax = c.esp + 0x28u;  // 0023EFC5 lea eax, [esp+0x28]
    W32(c.esp + 0x30u, 0x1u);  // 0023EFC9 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x000295D0, 0x0023EFD6);  // 0023EFD1 call 0x000295D0
    c.edx = R32(c.esi + 0x70u);  // 0023EFD6 mov edx, [esi+0x70]
    c.eax = R32(c.esi + 0x6Cu);  // 0023EFD9 mov eax, [esi+0x6C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0023EFDC mov ecx, [esp+0x2C]
    Push(c, c.edx);  // 0023EFE0 push edx
    c.edx = R32(c.esi + 0x68u);  // 0023EFE1 mov edx, [esi+0x68]
    Push(c, c.eax);  // 0023EFE4 push eax
    c.eax = R32(c.esi + 0x64u);  // 0023EFE5 mov eax, [esi+0x64]
    Push(c, c.ecx);  // 0023EFE8 push ecx
    W32(c.esp + 0x28u, 0x2u);  // 0023EFE9 mov dword ptr [esp+0x28], 0x02
    Push(c, c.edx);  // 0023EFF1 push edx
    LoadSS(c, 0, R32(c.esi + 0x60u));  // 0023EFF2 movss xmm0, dword ptr [esi+0x60]
    Push(c, c.eax);  // 0023EFF7 push eax
    c.eax = c.esp + 0x28u;  // 0023EFF8 lea eax, [esp+0x28]
    CallAt(c, 0x000295D0, 0x0023F001);  // 0023EFFC call 0x000295D0
    c.ecx = R32(c.esi + 0x50u);  // 0023F001 mov ecx, [esi+0x50]
    c.edx = R32(c.esi + 0x4Cu);  // 0023F004 mov edx, [esi+0x4C]
    c.eax = R32(c.esp + 0x28u);  // 0023F007 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 0023F00B movss xmm0, dword ptr [esi+0x40]
    Push(c, c.ecx);  // 0023F010 push ecx
    c.ecx = R32(c.esi + 0x48u);  // 0023F011 mov ecx, [esi+0x48]
    Push(c, c.edx);  // 0023F014 push edx
    c.edx = R32(c.esi + 0x44u);  // 0023F015 mov edx, [esi+0x44]
    Push(c, c.eax);  // 0023F018 push eax
    Push(c, c.ecx);  // 0023F019 push ecx
    Push(c, c.edx);  // 0023F01A push edx
    c.eax = c.esp + 0x28u;  // 0023F01B lea eax, [esp+0x28]
    W32(c.esp + 0x30u, 0x3u);  // 0023F01F mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x000295D0, 0x0023F02C);  // 0023F027 call 0x000295D0
    c.edi = R32(c.edi + 0x4u);  // 0023F02C mov edi, [edi+0x04]
    if ((R32(c.edi + 0x24u) & 0x40000u) == 0) {  // 0023F036 jnz 0x0023F040
        c.ecx = c.edi + 0x44u;  // 0023F038 lea ecx, [edi+0x44]
        CallAt(c, 0x00066960, 0x0023F040);  // 0023F03B call 0x00066960
    }
    { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023F040 movaps xmm0, [0x0082E140]
    { uint32_t ea = (uint32_t)(0x82E160u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023F047 movaps xmm1, [0x0082E160]
    c.ecx = R32(0x82E294u);  // 0023F04E mov ecx, [0x0082E294]
    c.eax = R32(0x82E290u);  // 0023F054 mov eax, [0x0082E290]
    c.edx = R32(0x82E298u);  // 0023F059 mov edx, [0x0082E298]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023F05F shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023F063 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0023F066 movaps [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(0x82E170u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023F06B movaps xmm1, [0x0082E170]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023F072 mulps xmm1, xmm0
    Push(c, 0x0u);  // 0023F075 push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0023F077 movaps [esp+0x44], xmm1
    { uint32_t ea = (uint32_t)(0x82E180u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023F07C movaps xmm1, [0x0082E180]
    W32(c.esp + 0x68u, c.ecx);  // 0023F083 mov [esp+0x68], ecx
    W32(c.esp + 0x64u, c.eax);  // 0023F087 mov [esp+0x64], eax
    c.eax = R32(0x82E29Cu);  // 0023F08B mov eax, [0x0082E29C]
    c.ecx = c.esp + 0x34u;  // 0023F090 lea ecx, [esp+0x34]
    Push(c, 0x0u);  // 0023F094 push 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023F096 mulps xmm1, xmm0
    Push(c, c.ecx);  // 0023F099 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0023F09A movaps [esp+0x5C], xmm1
    W32(c.esp + 0x74u, c.edx);  // 0023F09F mov [esp+0x74], edx
    W32(c.esp + 0x78u, c.eax);  // 0023F0A3 mov [esp+0x78], eax
    CallAt(c, 0x00067250, 0x0023F0AC);  // 0023F0A7 call 0x00067250
    Push(c, c.eax);  // 0023F0AC push eax
    CallAt(c, 0x00068850, 0x0023F0B2);  // 0023F0AD call 0x00068850
    c.esp = c.esp + 0x10u;  // 0023F0B2 add esp, 0x10
loc_0023F0B5:
    c.edi = Pop(c);  // 0023F0B5 pop edi
    c.esi = Pop(c);  // 0023F0B6 pop esi
    c.ebx = Pop(c);  // 0023F0B7 pop ebx
    c.esp = c.ebp;  // 0023F0B8 mov esp, ebp
    c.ebp = Pop(c);  // 0023F0BA pop ebp
    return Ret(c);  // 0023F0BB ret
}

// R_LoadCellMeshes (00240750): loads the meshes of a world cell, including its split parts
void R_LoadCellMeshes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F6B8u);  // 00240750 mov ecx, [0x0095F6B8]
    c.esp = c.esp - 0x1ACu;  // 00240756 sub esp, 0x1AC
    Push(c, c.ebx);  // 0024075C push ebx
    c.ebx = 0u;  // 0024075D xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    Push(c, c.ebp);  // 00240761 push ebp
    c.ebp = R32(c.esp + 0x1B8u);  // 00240762 mov ebp, [esp+0x1B8]
    if (ua == ub) goto loc_00240925;  // 00240769 jz 0x00240925
    c.edx = R32(c.ecx + 0x1Cu);  // 00240772 mov edx, [ecx+0x1C]
    Push(c, c.esi);  // 00240775 push esi
    c.eax = c.ebp;  // 00240776 mov eax, ebp
    if (c.ebp >= R32(c.ecx + 0x18u)) c.eax = c.ebx;  // 0024076F cmp ebp, [ecx+0x18]; 00240778 cmovnb eax, ebx
    c.esi = c.eax + c.eax * 4;  // 0024077B lea esi, [eax+eax*4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1C0u)));  // 0024077E mov al, byte ptr [esp+0x1C0]
    c.esi = c.esi << 4u;  // 00240785 shl esi, 0x04
    c.esi = c.esi + c.edx;  // 00240788 add esi, edx
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002407C0;  // 0024078C jz 0x002407C0
    c.ecx = R32(c.esi + 0x40u);  // 0024078E mov ecx, [esi+0x40]
    c.eax = 0u;  // 00240791 xor eax, eax
    ua = c.ecx; ub = c.ebx;
    W32(c.esi + 0x3Cu, c.ebx);  // 00240795 mov [esi+0x3C], ebx
    if (ua <= ub) goto loc_00240924;  // 00240798 jbe 0x00240924
    c.edi = c.edi;  // 0024079E mov edi, edi
loc_002407A0:
    c.edx = R32(c.esi + 0x44u);  // 002407A3 mov edx, [esi+0x44]
    c.ecx = c.eax;  // 002407A6 mov ecx, eax
    if (c.eax >= R32(c.esi + 0x40u)) c.ecx = c.ebx;  // 002407A0 cmp eax, [esi+0x40]; 002407A8 cmovnb ecx, ebx
    W32(c.edx + c.ecx * 4, c.ebx);  // 002407AB mov [edx+ecx*4], ebx
    c.ecx = R32(c.esi + 0x40u);  // 002407AE mov ecx, [esi+0x40]
    c.eax = c.eax + 1u;  // 002407B1 inc eax
    if (c.eax < c.ecx) goto loc_002407A0;  // 002407B4 jb 0x002407A0
    c.esi = Pop(c);  // 002407B6 pop esi
    c.ebp = Pop(c);  // 002407B7 pop ebp
    c.ebx = Pop(c);  // 002407B8 pop ebx
    c.esp = c.esp + 0x1ACu;  // 002407B9 add esp, 0x1AC
    return Ret(c);  // 002407BF ret
loc_002407C0:
    c.eax = R32(0x95F640u);  // 002407C0 mov eax, [0x0095F640]
    c.edx = R32(c.eax + 0x1CCu);  // 002407C5 mov edx, [eax+0x1CC]
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);  // 002407CB mov eax, [eax+edx*4+0x04]
    c.edx = R32(c.eax + 0x1Cu);  // 002407CF mov edx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 002407D2 add eax, 0x1C
    c.eax = R32(c.eax + 0x4u);  // 002407D5 mov eax, [eax+0x04]
    Push(c, c.edi);  // 002407D8 push edi
    Push(c, c.ebp);  // 002407DB push ebp
    c.ecx = c.ebp;  // 002407DC mov ecx, ebp
    if (c.ebp >= c.edx) c.ecx = c.ebx;  // 002407D9 cmp ebp, edx; 002407DE cmovnb ecx, ebx
    c.ecx = R32(c.eax + c.ecx * 4);  // 002407E1 mov ecx, [eax+ecx*4]
    c.edx = R32(c.ecx + 0x2Cu);  // 002407E4 mov edx, [ecx+0x2C]
    c.edi = R32(c.edx + 0x24u);  // 002407E7 mov edi, [edx+0x24]
    Push(c, 0x988C58u);  // 002407EA push 0x988C58
    c.eax = c.esp + 0xC4u;  // 002407EF lea eax, [esp+0xC4]
    Push(c, 0x83C568u);  // 002407F6 push 0x83C568
    Push(c, c.eax);  // 002407FB push eax
    W32(c.esp + 0x48u, c.ebx);  // 002407FC mov [esp+0x48], ebx
    CallAt(c, 0x001EE901, 0x00240805);  // 00240800 call 0x001EE901
    c.esp = c.esp + 0x10u;  // 00240805 add esp, 0x10
    c.ecx = c.esp + 0xBCu;  // 00240808 lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 0024080F push ecx
    c.ecx = c.esp + 0x1Cu;  // 00240810 lea ecx, [esp+0x1C]
    CallAt(c, 0x00011060, 0x00240819);  // 00240814 call 0x00011060
    c.eax = R32(c.edi + 0x28u);  // 00240819 mov eax, [edi+0x28]
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0024081C mov byte ptr [esp+0x10], bl
    c.edx = R32(c.esp + 0x10u);  // 00240820 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00240824 push edx
    Push(c, c.ebx);  // 00240825 push ebx
    Push(c, c.eax);  // 00240826 push eax
    c.eax = R32(0x95F630u);  // 00240827 mov eax, [0x0095F630]
    Push(c, c.eax);  // 0024082C push eax
    c.ebx = c.esp + 0x28u;  // 0024082D lea ebx, [esp+0x28]
    CallAt(c, 0x00290400, 0x00240836);  // 00240831 call 0x00290400
    ua = c.eax;
    W32(c.esi + 0x3Cu, c.eax);  // 00240838 mov [esi+0x3C], eax
    if (ua != 0) {  // 0024083B jz 0x0024084F
        c.ebp = 0x1u;  // 0024083D mov ebp, 0x01
        W32(c.esp + 0x3Cu, c.eax);  // 00240842 mov [esp+0x3C], eax
        W32(c.esp + 0x38u, c.ebp);  // 00240846 mov [esp+0x38], ebp
        goto loc_002408DF;  // 0024084A jmp 0x002408DF
    }
    W32(c.esp + 0x10u, 0x0u);  // 0024084F mov dword ptr [esp+0x10], 0x00
loc_00240857:
    c.ecx = R32(c.esp + 0x10u);  // 00240857 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0024085B push ecx
    Push(c, c.ebp);  // 0024085C push ebp
    Push(c, 0x988C58u);  // 0024085D push 0x988C58
    c.edx = c.esp + 0xC8u;  // 00240862 lea edx, [esp+0xC8]
    Push(c, 0x83C558u);  // 00240869 push 0x83C558
    Push(c, c.edx);  // 0024086E push edx
    CallAt(c, 0x001EE901, 0x00240874);  // 0024086F call 0x001EE901
    c.esp = c.esp + 0x14u;  // 00240874 add esp, 0x14
    c.eax = c.esp + 0xBCu;  // 00240877 lea eax, [esp+0xBC]
    Push(c, c.eax);  // 0024087E push eax
    c.ecx = c.esp + 0x1Cu;  // 0024087F lea ecx, [esp+0x1C]
    CallAt(c, 0x00011060, 0x00240888);  // 00240883 call 0x00011060
    c.eax = R32(c.edi + 0x28u);  // 00240888 mov eax, [edi+0x28]
    c.edx = R32(0x95F630u);  // 0024088B mov edx, [0x0095F630]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00240891 mov byte ptr [esp+0x14], 0x00
    c.ecx = R32(c.esp + 0x14u);  // 00240896 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0024089A push ecx
    Push(c, 0x0u);  // 0024089B push 0x00
    Push(c, c.eax);  // 0024089D push eax
    Push(c, c.edx);  // 0024089E push edx
    c.ebx = c.esp + 0x28u;  // 0024089F lea ebx, [esp+0x28]
    CallAt(c, 0x00290400, 0x002408A8);  // 002408A3 call 0x00290400
    ua = c.eax;
    W32(c.esi + 0x3Cu, c.eax);  // 002408AA mov [esi+0x3C], eax
    if (ua != 0) {  // 002408AD jz 0x002408CE
        c.ecx = R32(c.esp + 0x38u);  // 002408AF mov ecx, [esp+0x38]
        if (int32_t(c.ecx) < int32_t(0x20u)) {  // 002408B6 jnl 0x002408C0
            W32(c.esp + c.ecx * 4 + 0x3Cu, c.eax);  // 002408B8 mov [esp+ecx*4+0x3C], eax
            W32(c.esp + 0x38u, R32(c.esp + 0x38u) + 1u);  // 002408BC inc [esp+0x38]
        }
        c.eax = R32(c.esp + 0x10u);  // 002408C0 mov eax, [esp+0x10]
        c.eax = c.eax + 1u;  // 002408C4 inc eax
        ua = c.eax; ub = 0x20u;
        W32(c.esp + 0x10u, c.eax);  // 002408C8 mov [esp+0x10], eax
        if (int32_t(ua) < int32_t(ub)) goto loc_00240857;  // 002408CC jl 0x00240857
    }
    c.eax = R32(c.esp + 0x38u);  // 002408CE mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esi + 0x3Cu, 0x1u);  // 002408D4 mov dword ptr [esi+0x3C], 0x01
    if (ua == 0) goto loc_00240923;  // 002408DB jz 0x00240923
    c.ebp = c.eax;  // 002408DD mov ebp, eax
loc_002408DF:
    c.edi = 0u;  // 002408DF xor edi, edi
    c.ebx = 0u;  // 002408E1 xor ebx, ebx
    if (int32_t(c.ebp) <= 0) goto loc_00240923;  // 002408E5 jle 0x00240923
    goto loc_002408F0;  // 002408E7 jmp 0x002408F0
loc_002408F0:
    c.eax = R32(c.esp + c.ebx * 4 + 0x3Cu);  // 002408F0 mov eax, [esp+ebx*4+0x3C]
    Push(c, c.eax);  // 002408F4 push eax
    CallAt(c, 0x00067470, 0x002408FA);  // 002408F5 call 0x00067470
    c.esp = c.esp + 0x4u;  // 002408FA add esp, 0x04
    if (c.eax == 0) goto loc_0024091E;  // 002408FF jz 0x0024091E
loc_00240901:
    ua = c.edi; ub = R32(c.esi + 0x40u);
    c.ecx = c.edi;  // 00240904 mov ecx, edi
    if (ua >= ub) {  // 00240906 jb 0x0024090A
        c.ecx = 0u;  // 00240908 xor ecx, ecx
    }
    c.edx = R32(c.esi + 0x44u);  // 0024090A mov edx, [esi+0x44]
    Push(c, c.eax);  // 0024090D push eax
    W32(c.edx + c.ecx * 4, c.eax);  // 0024090E mov [edx+ecx*4], eax
    c.edi = c.edi + 1u;  // 00240911 inc edi
    CallAt(c, 0x000674B0, 0x00240917);  // 00240912 call 0x000674B0
    c.esp = c.esp + 0x4u;  // 00240917 add esp, 0x04
    if (c.eax != 0) goto loc_00240901;  // 0024091C jnz 0x00240901
loc_0024091E:
    c.ebx = c.ebx + 1u;  // 0024091E inc ebx
    if (int32_t(c.ebx) < int32_t(c.ebp)) goto loc_002408F0;  // 00240921 jl 0x002408F0
loc_00240923:
    c.edi = Pop(c);  // 00240923 pop edi
loc_00240924:
    c.esi = Pop(c);  // 00240924 pop esi
loc_00240925:
    c.ebp = Pop(c);  // 00240925 pop ebp
    c.ebx = Pop(c);  // 00240926 pop ebx
    c.esp = c.esp + 0x1ACu;  // 00240927 add esp, 0x1AC
    return Ret(c);  // 0024092D ret
}

// R_DrawSkeletonBones_r (00240930): draws a skeleton's bones, recursing into children
void R_DrawSkeletonBones_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00240930 push ebp
    c.ebp = c.esp;  // 00240931 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00240933 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 00240936 sub esp, 0xD4
    Push(c, c.ebx);  // 0024093C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0024093D mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x10u);  // 00240940 mov eax, [ebx+0x10]
    Push(c, c.esi);  // 00240943 push esi
    Push(c, c.edi);  // 00240944 push edi
    c.edi = 0u;  // 00240945 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.edi);  // 00240949 mov [esp+0x1C], edi
    if (int32_t(ua) == 0) goto loc_00240BF8;  // 0024094D jbe 0x00240BF8
    c.eax = R32(c.ebp + 0xCu);  // 00240953 mov eax, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x14u);  // 00240956 mov esi, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x10u);  // 00240959 mov ecx, [ebp+0x10]
    c.eax = c.eax + 0x38u;  // 0024095C add eax, 0x38
    W32(c.esp + 0x18u, c.eax);  // 0024095F mov [esp+0x18], eax
loc_00240963:
    ua = c.edi; ub = R32(c.ebx + 0x10u);
    c.eax = c.edi;  // 00240966 mov eax, edi
    if (ua >= ub) {  // 00240968 jb 0x0024096C
        c.eax = 0u;  // 0024096A xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 0024096C lea edx, [eax+eax*2]
    c.eax = R32(c.ebx + 0x14u);  // 0024096F mov eax, [ebx+0x14]
    if (R32(c.eax + c.edx * 4 + 0x8u) == c.ecx) {  // 00240976 jnz 0x00240BDD
        c.edx = R32(c.ebp + 0xCu);  // 0024097C mov edx, [ebp+0x0C]
        c.ecx = c.ecx << 6u;  // 0024097F shl ecx, 0x06
        LoadSS(c, 1, R32(c.ecx + c.edx * 1 + 0x38u));  // 00240982 movss xmm1, dword ptr [ecx+edx*1+0x38]
        LoadSS(c, 0, R32(c.ecx + c.edx * 1 + 0x30u));  // 00240988 movss xmm0, dword ptr [ecx+edx*1+0x30]
        c.eax = c.ecx + c.edx * 1;  // 0024098E lea eax, [ecx+edx*1]
        W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 00240991 movss [esp+0xA8], xmm1
        LoadSS(c, 1, R32(c.eax + 0x34u));  // 0024099A movss xmm1, dword ptr [eax+0x34]
        c.eax = c.esi;  // 0024099F mov eax, esi
        c.ecx = R32(c.eax);  // 002409A1 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002409A3 mov edx, [eax+0x04]
        W32(c.esp + 0x64u, c.edx);  // 002409A6 mov [esp+0x64], edx
        W32(c.esp + 0x60u, c.ecx);  // 002409AA mov [esp+0x60], ecx
        c.ecx = R32(c.eax + 0x8u);  // 002409AE mov ecx, [eax+0x08]
        c.edx = R32(c.eax + 0xCu);  // 002409B1 mov edx, [eax+0x0C]
        W32(c.esp + 0x6Cu, c.edx);  // 002409B4 mov [esp+0x6C], edx
        W32(c.esp + 0x68u, c.ecx);  // 002409B8 mov [esp+0x68], ecx
        c.eax = c.esi + 0x10u;  // 002409BC lea eax, [esi+0x10]
        c.ecx = c.eax;  // 002409BF mov ecx, eax
        c.edx = R32(c.ecx);  // 002409C1 mov edx, [ecx]
        W32(c.esp + 0x40u, c.edx);  // 002409C3 mov [esp+0x40], edx
        c.edx = R32(c.ecx + 0x4u);  // 002409C7 mov edx, [ecx+0x04]
        W32(c.esp + 0x44u, c.edx);  // 002409CA mov [esp+0x44], edx
        c.edx = R32(c.ecx + 0x8u);  // 002409CE mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002409D1 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x48u, c.edx);  // 002409D4 mov [esp+0x48], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002409D8 movaps xmm2, [esp+0x60]
        W32(c.esp + 0x4Cu, c.ecx);  // 002409DD mov [esp+0x4C], ecx
        c.ecx = c.esi + 0x20u;  // 002409E1 lea ecx, [esi+0x20]
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002409E4 movaps xmm3, [esp+0x40]
        c.edx = c.ecx;  // 002409E9 mov edx, ecx
        c.edi = R32(c.edx);  // 002409EB mov edi, [edx]
        W32(c.esp + 0x80u, c.edi);  // 002409ED mov [esp+0x80], edi
        c.edi = R32(c.edx + 0x4u);  // 002409F4 mov edi, [edx+0x04]
        W32(c.esp + 0x84u, c.edi);  // 002409F7 mov [esp+0x84], edi
        c.edi = R32(c.edx + 0x8u);  // 002409FE mov edi, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00240A01 mov edx, [edx+0x0C]
        W32(c.esp + 0x88u, c.edi);  // 00240A04 mov [esp+0x88], edi
        W32(c.esp + 0x8Cu, c.edx);  // 00240A0B mov [esp+0x8C], edx
        c.edx = c.esi + 0x30u;  // 00240A12 lea edx, [esi+0x30]
        W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00240A15 movss [esp+0xA4], xmm1
        c.edi = c.edx;  // 00240A1E mov edi, edx
        c.ebx = R32(c.edi);  // 00240A20 mov ebx, [edi]
        W32(c.esp + 0x20u, c.ebx);  // 00240A22 mov [esp+0x20], ebx
        c.ebx = R32(c.edi + 0x4u);  // 00240A26 mov ebx, [edi+0x04]
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00240A29 movss [esp+0xAC], xmm0
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00240A32 movss [esp+0xA0], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00240A3B movaps xmm0, [esp+0xA0]
        W32(c.esp + 0x24u, c.ebx);  // 00240A43 mov [esp+0x24], ebx
        c.ebx = R32(c.edi + 0x8u);  // 00240A47 mov ebx, [edi+0x08]
        c.edi = R32(c.edi + 0xCu);  // 00240A4A mov edi, [edi+0x0C]
        c.xmm[1] = c.xmm[0];  // 00240A4D movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00240A50 shufps xmm1, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00240A54 mulps xmm2, xmm1
        W32(c.esp + 0x2Cu, c.edi);  // 00240A57 mov [esp+0x2C], edi
        c.edi = R32(c.esp + 0x18u);  // 00240A5B mov edi, [esp+0x18]
        W32(c.esp + 0x28u, c.ebx);  // 00240A5F mov [esp+0x28], ebx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00240A63 movaps xmm1, [esp+0x20]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240A68 addps xmm1, xmm2
        c.xmm[2] = c.xmm[0];  // 00240A6B movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00240A6E shufps xmm2, xmm0, 0x55
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00240A72 mulps xmm3, xmm2
        c.xmm[2] = c.xmm[0];  // 00240A75 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00240A78 shufps xmm2, xmm0, 0xAA
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00240A7C movaps xmm0, [esp+0x80]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240A84 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00240A87 mulps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00240A8A movaps [esp+0x20], xmm1
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240A8F addps xmm1, xmm0
        LoadSS(c, 0, R32(c.edi - 0x8u));  // 00240A92 movss xmm0, dword ptr [edi-0x08]
        c.xmm[2] = c.xmm[1];  // 00240A97 movaps xmm2, xmm1
        LoadSS(c, 1, R32(c.edi));  // 00240A9A movss xmm1, dword ptr [edi]
        W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 00240A9E movss [esp+0xB8], xmm1
        LoadSS(c, 1, R32(c.edi - 0x4u));  // 00240AA7 movss xmm1, dword ptr [edi-0x04]
        c.edi = c.esi;  // 00240AAC mov edi, esi
        c.ebx = R32(c.edi);  // 00240AAE mov ebx, [edi]
        W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00240AB0 movss [esp+0xBC], xmm0
        W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 00240AB9 movss [esp+0xB4], xmm1
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00240AC2 movss [esp+0xB0], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00240ACB movaps xmm0, [esp+0xB0]
        W32(c.esp + 0x50u, c.ebx);  // 00240AD3 mov [esp+0x50], ebx
        c.ebx = R32(c.edi + 0x4u);  // 00240AD7 mov ebx, [edi+0x04]
        W32(c.esp + 0x54u, c.ebx);  // 00240ADA mov [esp+0x54], ebx
        c.ebx = R32(c.edi + 0x8u);  // 00240ADE mov ebx, [edi+0x08]
        c.edi = R32(c.edi + 0xCu);  // 00240AE1 mov edi, [edi+0x0C]
        W32(c.esp + 0x5Cu, c.edi);  // 00240AE4 mov [esp+0x5C], edi
        c.edi = R32(c.eax);  // 00240AE8 mov edi, [eax]
        W32(c.esp + 0x70u, c.edi);  // 00240AEA mov [esp+0x70], edi
        c.edi = R32(c.eax + 0x4u);  // 00240AEE mov edi, [eax+0x04]
        W32(c.esp + 0x74u, c.edi);  // 00240AF1 mov [esp+0x74], edi
        c.edi = R32(c.eax + 0x8u);  // 00240AF5 mov edi, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 00240AF8 mov eax, [eax+0x0C]
        W32(c.esp + 0x7Cu, c.eax);  // 00240AFB mov [esp+0x7C], eax
        c.eax = R32(c.ecx);  // 00240AFF mov eax, [ecx]
        W32(c.esp + 0x90u, c.eax);  // 00240B01 mov [esp+0x90], eax
        c.eax = R32(c.ecx + 0x4u);  // 00240B08 mov eax, [ecx+0x04]
        W32(c.esp + 0x94u, c.eax);  // 00240B0B mov [esp+0x94], eax
        c.eax = R32(c.ecx + 0x8u);  // 00240B12 mov eax, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 00240B15 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x98u, c.eax);  // 00240B18 mov [esp+0x98], eax
        c.eax = R32(c.edx);  // 00240B1F mov eax, [edx]
        W32(c.esp + 0x9Cu, c.ecx);  // 00240B21 mov [esp+0x9C], ecx
        c.ecx = R32(c.edx + 0x4u);  // 00240B28 mov ecx, [edx+0x04]
        W32(c.esp + 0x30u, c.eax);  // 00240B2B mov [esp+0x30], eax
        c.eax = R32(c.edx + 0x8u);  // 00240B2F mov eax, [edx+0x08]
        W32(c.esp + 0x34u, c.ecx);  // 00240B32 mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0xCu);  // 00240B36 mov ecx, [edx+0x0C]
        c.xmm[1] = c.xmm[0];  // 00240B39 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00240B3C shufps xmm1, xmm0, 0x00
        W32(c.esp + 0x58u, c.ebx);  // 00240B40 mov [esp+0x58], ebx
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00240B44 movaps xmm3, [esp+0x50]
        c.ebx = R32(c.ebp + 0x8u);  // 00240B49 mov ebx, [ebp+0x08]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00240B4C mulps xmm3, xmm1
        W32(c.esp + 0x38u, c.eax);  // 00240B4F mov [esp+0x38], eax
        W32(c.esp + 0x3Cu, c.ecx);  // 00240B53 mov [esp+0x3C], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00240B57 movaps xmm1, [esp+0x30]
        c.ecx = R32(c.ebp + 0xCu);  // 00240B5C mov ecx, [ebp+0x0C]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240B5F addps xmm1, xmm3
        c.xmm[3] = c.xmm[0];  // 00240B62 movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 00240B65 shufps xmm3, xmm0, 0x55
        W32(c.esp + 0x78u, c.edi);  // 00240B69 mov [esp+0x78], edi
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00240B6D movaps xmm4, [esp+0x70]
        c.edi = R32(c.esp + 0x1Cu);  // 00240B72 mov edi, [esp+0x1C]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00240B76 mulps xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 00240B79 movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00240B7C shufps xmm3, xmm0, 0xAA
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00240B80 movaps xmm0, [esp+0x90]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240B88 addps xmm1, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00240B8B mulps xmm0, xmm3
        Push(c, c.esi);  // 00240B8E push esi
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00240B8F movaps [esp+0x34], xmm1
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00240B94 addps xmm1, xmm0
        LoadSS(c, 0, R32(c.esp + 0xD0u));  // 00240B97 movss xmm0, dword ptr [esp+0xD0]
        c.edx = c.esp + 0xC4u;  // 00240BA0 lea edx, [esp+0xC4]
        Push(c, c.edi);  // 00240BA7 push edi
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00240BA8 movups [edx], xmm1
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00240BAB movss [esp+0xD4], xmm0
        LoadSS(c, 0, R32(c.esp + 0xE4u));  // 00240BB4 movss xmm0, dword ptr [esp+0xE4]
        c.eax = c.esp + 0xD8u;  // 00240BBD lea eax, [esp+0xD8]
        Push(c, c.ecx);  // 00240BC4 push ecx
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00240BC5 movups [eax], xmm2
        Push(c, c.ebx);  // 00240BC8 push ebx
        W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 00240BC9 movss [esp+0xEC], xmm0
        CallAt(c, 0x00240930, 0x00240BD7);  // 00240BD2 call 0x00240930
        c.ecx = R32(c.ebp + 0x10u);  // 00240BD7 mov ecx, [ebp+0x10]
        c.esp = c.esp + 0x10u;  // 00240BDA add esp, 0x10
    }
    c.edx = R32(c.esp + 0x18u);  // 00240BDD mov edx, [esp+0x18]
    c.eax = R32(c.ebx + 0x10u);  // 00240BE1 mov eax, [ebx+0x10]
    c.edi = c.edi + 1u;  // 00240BE4 inc edi
    c.edx = c.edx + 0x40u;  // 00240BE5 add edx, 0x40
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edi);  // 00240BEA mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.edx);  // 00240BEE mov [esp+0x18], edx
    if (ua < ub) goto loc_00240963;  // 00240BF2 jb 0x00240963
loc_00240BF8:
    c.edi = Pop(c);  // 00240BF8 pop edi
    c.esi = Pop(c);  // 00240BF9 pop esi
    c.ebx = Pop(c);  // 00240BFA pop ebx
    c.esp = c.ebp;  // 00240BFB mov esp, ebp
    c.ebp = Pop(c);  // 00240BFD pop ebp
    return Ret(c);  // 00240BFE ret
}

// RE_RenderScene (002476B0): renders a scene from a refdef
void RE_RenderScene(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002476B0 push ebp
    c.ebp = c.esp;  // 002476B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002476B3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x1CCu;  // 002476B6 sub esp, 0x1CC
    c.eax = R32(0x95E390u);  // 002476BC mov eax, [0x0095E390]
    ua = c.eax;
    Push(c, c.ebx);  // 002476C3 push ebx
    Push(c, c.esi);  // 002476C4 push esi
    Push(c, c.edi);  // 002476C5 push edi
    if (ua == 0) goto loc_0024796D;  // 002476C6 jz 0x0024796D
    c.eax = R32(0x95E238u);  // 002476CC mov eax, [0x0095E238]
    c.ecx = R32(c.eax + 0x20u);  // 002476D1 mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_0024796D;  // 002476D6 jnz 0x0024796D
    CallAt(c, R32(0x95E638u), 0x002476E2);  // 002476DC call [0x0095E638]
    c.eax = R32(0x95E608u);  // 002476E2 mov eax, [0x0095E608]
    ua = c.eax;
    c.esi = R32(c.ebp + 0x8u);  // 002476E9 mov esi, [ebp+0x08]
    c.ebx = 0x1u;  // 002476EC mov ebx, 0x01
    if (ua != 0) goto loc_00247707;  // 002476F1 jnz 0x00247707
    if ((uint32_t(R8(c.esi + 0x58u)) & (c.ebx & 0xFF)) != 0) goto loc_00247707;  // 002476F6 jnz 0x00247707
    Push(c, 0x83BED8u);  // 002476F8 push 0x83BED8
    Push(c, c.ebx);  // 002476FD push ebx
    CallAt(c, R32(0x95E634u), 0x00247704);  // 002476FE call [0x0095E634]
    c.esp = c.esp + 0x8u;  // 00247704 add esp, 0x08
loc_00247707:
    c.ecx = R32(c.esi);  // 00247707 mov ecx, [esi]
    W32(0x95E5E4u, c.ecx);  // 00247709 mov [0x0095E5E4], ecx
    c.edx = R32(c.esi + 0x4u);  // 0024770F mov edx, [esi+0x04]
    W32(0x95E5E8u, c.edx);  // 00247712 mov [0x0095E5E8], edx
    c.eax = R32(c.esi + 0x8u);  // 00247718 mov eax, [esi+0x08]
    W32(0x95E5ECu, c.eax);  // 0024771B mov [0x0095E5EC], eax
    c.ecx = R32(c.esi + 0xCu);  // 00247720 mov ecx, [esi+0x0C]
    W32(0x95E5F0u, c.ecx);  // 00247723 mov [0x0095E5F0], ecx
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 00247729 movss xmm0, dword ptr [esi+0x10]
    W32(0x95E5F4u, c.xmm[0].u[0]);  // 0024772E movss [0x0095E5F4], xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 00247736 movss xmm0, dword ptr [esi+0x14]
    W32(0x95E5F8u, c.xmm[0].u[0]);  // 0024773B movss [0x0095E5F8], xmm0
    c.edx = R32(c.esi + 0x54u);  // 00247743 mov edx, [esi+0x54]
    W32(0x95E5FCu, c.edx);  // 00247746 mov [0x0095E5FC], edx
    c.eax = R32(c.esi + 0x58u);  // 0024774C mov eax, [esi+0x58]
    W32(0x95E600u, c.eax);  // 0024774F mov [0x0095E600], eax
    if ((uint32_t(R8(c.esi + 0x58u)) & 0x8u) != 0) {  // 00247758 jz 0x00247760
        W32(0x95E7E8u, c.ebx);  // 0024775A mov [0x0095E7E8], ebx
    }
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x58u)))));  // 00247760 movsx ecx, byte ptr [esi+0x58]
    c.eax = R32(0x95E628u);  // 00247764 mov eax, [0x0095E628]
    c.edi = R32(0x95E6BCu);  // 00247769 mov edi, [0x0095E6BC]
    c.ecx = c.ecx & 0x10u;  // 0024776F and ecx, 0x10
    c.ecx = c.ecx >> 4u;  // 00247772 shr ecx, 0x04
    c.eax = c.eax - c.edi;  // 00247775 sub eax, edi
    W32(0x95E364u, c.ecx);  // 00247777 mov [0x0095E364], ecx
    c.ecx = R32(0x95E6ECu);  // 0024777D mov ecx, [0x0095E6EC]
    W16(0x95E604u, uint16_t((c.eax & 0xFFFF)));  // 00247783 mov word ptr [0x0095E604], ax
    W16(0x95E606u, uint16_t((c.eax & 0xFFFF)));  // 00247789 mov word ptr [0x0095E606], ax
    c.edx = R32(c.ecx + 0x20u);  // 0024778F mov edx, [ecx+0x20]
    if (c.edx == 0) {  // 00247794 jnz 0x0024779F
        W16(0x95E606u, uint16_t(0x0u));  // 00247796 mov word ptr [0x0095E606], 0x00
    }
    if (R32(c.ecx + 0x20u) != c.ebx) {  // 002477A2 jz 0x002477AD
        SetLow16(c.eax, 0u);  // 002477A4 xor ax, ax
        W16(0x95E604u, uint16_t((c.eax & 0xFFFF)));  // 002477A7 mov word ptr [0x0095E604], ax
    }
    if (R32(c.ecx + 0x20u) == 0x3u) {  // 002477B1 jnz 0x002477C7
        c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002477B3 movsx edx, ax
        Push(c, c.edx);  // 002477B6 push edx
        Push(c, 0x83BEBCu);  // 002477B7 push 0x83BEBC
        Push(c, 0x0u);  // 002477BC push 0x00
        CallAt(c, R32(0x95E630u), 0x002477C4);  // 002477BE call [0x0095E630]
        c.esp = c.esp + 0xCu;  // 002477C4 add esp, 0x0C
    }
    LoadSS(c, 2, R32(0x83100Cu));  // 002477C7 movss xmm2, dword ptr [0x0083100C]
    LoadSS(c, 0, R32(0x95E5F4u));  // 002477CF movss xmm0, dword ptr [0x0095E5F4]
    LoadSS(c, 1, R32(0x95E5F8u));  // 002477D7 movss xmm1, dword ptr [0x0095E5F8]
    c.eax = 0u;  // 002477DF xor eax, eax
    c.ecx = 0x72u;  // 002477E1 mov ecx, 0x72
    c.edi = c.esp + 0x10u;  // 002477E6 lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 002477EA rep stosd
    W32(c.esp + 0x114u, c.eax);  // 002477EC mov [esp+0x114], eax
    c.eax = R32(0x95E620u);  // 002477F3 mov eax, [0x0095E620]
    LoadSS(c, 3, R32(c.eax + 0x1Cu));  // 002477F8 movss xmm3, dword ptr [eax+0x1C]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 00247800 movss [esp+0x134], xmm0
    W32(c.esp + 0x138u, c.xmm[1].u[0]);  // 00247809 movss [esp+0x138], xmm1
    if (!(fa > fb)) {  // 00247812 jnbe 0x00247817
        c.xmm[2] = c.xmm[3];  // 00247814 movaps xmm2, xmm3
    }
    c.eax = R32(0x95E384u);  // 00247817 mov eax, [0x0095E384]
    LoadSS(c, 3, R32(c.eax + 0x1Cu));  // 0024781C movss xmm3, dword ptr [eax+0x1C]
    W32(c.esp + 0x140u, c.xmm[2].u[0]);  // 00247821 movss [esp+0x140], xmm2
    c.xmm[2] = X86Xmm{};  // 0024782A xorps xmm2, xmm2
    if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) {  // 00247830 jnbe 0x00247835
        c.xmm[2] = c.xmm[3];  // 00247832 movaps xmm2, xmm3
    }
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(0x95E378u);  // 00247838 mov eax, [0x0095E378]
    W32(c.esp + 0x13Cu, c.xmm[2].u[0]);  // 0024783D movss [esp+0x13C], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00247846 movss xmm2, dword ptr [eax+0x1C]
    W32(c.esp + 0x184u, c.xmm[2].u[0]);  // 0024784B movss [esp+0x184], xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00247854 movss [esp+0x0C], xmm0
    if (!(fa >= fb)) {  // 0024785A jnb 0x00247862
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0024785C movss [esp+0x0C], xmm1
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 00247862 fld [esp+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 00247866 movss xmm0, dword ptr [esi+0x20]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0024786B fmul [0x0083ECF0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00247871 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 00247877 movss xmm0, dword ptr [esi+0x24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0024787C movss [esp+0x14], xmm0
    { ST_a3r10(c, 0) = std::tan(ST_a3r10(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00247882 fptan
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 00247884 movss xmm0, dword ptr [esi+0x28]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00247889 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 0024788F movss xmm0, dword ptr [esi+0x30]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00247894 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x34u));  // 0024789A movss xmm0, dword ptr [esi+0x34]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0024789F movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 002478A5 movss xmm0, dword ptr [esi+0x38]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002478AA movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 002478B0 movss xmm0, dword ptr [esi+0x3C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002478B5 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 002478BB movss xmm0, dword ptr [esi+0x40]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002478C0 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002478C6 movss xmm0, dword ptr [esi+0x44]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002478CB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 002478D1 movss xmm0, dword ptr [esi+0x48]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002478D6 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4Cu));  // 002478DC movss xmm0, dword ptr [esi+0x4C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002478E1 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esi + 0x50u));  // 002478E7 movss xmm0, dword ptr [esi+0x50]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002478EC movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 002478F2 movss xmm0, dword ptr [esi+0x20]
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 002478F7 movss [esp+0x108], xmm0
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 00247900 movss xmm0, dword ptr [esi+0x24]
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 00247905 movss [esp+0x10C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 0024790E movss xmm0, dword ptr [esi+0x28]
    c.ebx = c.esp + 0x10u;  // 00247913 lea ebx, [esp+0x10]
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 00247917 movss [esp+0x110], xmm0
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 00247920 fstp st0
    { uint32_t ea = (uint32_t)(0x83F260u); x87_push(c, kernel::G<double>(ea)); }  // 00247922 fld [0x0083F260]
    { ST_a3r10(c, 0) = std::tan(ST_a3r10(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00247928 fptan
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 0024792A fstp st0
    { double t = ST_a3r10(c, 0); ST_a3r10(c, 0) = ST_a3r10(c, 1); ST_a3r10(c, 1) = t; }  // 0024792C fxch st1
    { double t = ST_a3r10(c, 0); ST_a3r10(c, 0) = ST_a3r10(c, 1); ST_a3r10(c, 1) = t; }  // 0024792E fxch st1
    { double s = ST_a3r10(c, 0); double d = ST_a3r10(c, 1); ST_a3r10(c, 1) = x87_prec(c, (d / s)); x87_pop(c); }  // 00247930 fdivp st1, st0
    x87_push(c, double(F(c.esp + 0x140u)));  // 00247932 fld [esp+0x140]
    { double s = ST_a3r10(c, 1); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 00247939 fmul st0, st1
    FstpF_a3r10(c, c.esp + 0x140u);  // 0024793B fstp [esp+0x140]
    { uint32_t ea = (uint32_t)(c.esp + 0x13Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 00247942 fmul [esp+0x13C]
    FstpF_a3r10(c, c.esp + 0x13Cu);  // 00247949 fstp [esp+0x13C]
    CallAt(c, 0x00247350, 0x00247955);  // 00247950 call 0x00247350
    c.ecx = R32(0x95E628u);  // 00247955 mov ecx, [0x0095E628]
    c.edx = R32(0x95E738u);  // 0024795B mov edx, [0x0095E738]
    W32(0x95E6BCu, c.ecx);  // 00247961 mov [0x0095E6BC], ecx
    W32(0x95E6F4u, c.edx);  // 00247967 mov [0x0095E6F4], edx
loc_0024796D:
    c.edi = Pop(c);  // 0024796D pop edi
    c.esi = Pop(c);  // 0024796E pop esi
    c.ebx = Pop(c);  // 0024796F pop ebx
    c.esp = c.ebp;  // 00247970 mov esp, ebp
    c.ebp = Pop(c);  // 00247972 pop ebp
    return Ret(c);  // 00247973 ret
}

// StringTable_Load (002963F0): loads a string table for the current language
void StringTable_Load(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 002963F0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x24u;  // 002963F4 sub esp, 0x24
    Push(c, c.ebx);  // 002963F7 push ebx
    Push(c, c.ebp);  // 002963F8 push ebp
    c.ebx = 0u;  // 002963F9 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 002963FD push esi
    Push(c, c.edi);  // 002963FE push edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00296416;  // 002963FF jl 0x00296416
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00296416;  // 00296404 jnl 0x00296416
    c.ecx = R32(0x95F638u);  // 00296406 mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0029640C mov edx, [ecx+eax*4+0x38]
    W32(c.esp + 0x10u, c.edx);  // 00296410 mov [esp+0x10], edx
    goto loc_0029641A;  // 00296414 jmp 0x0029641A
loc_00296416:
    W32(c.esp + 0x10u, c.ebx);  // 00296416 mov [esp+0x10], ebx
loc_0029641A:
    c.eax = R32(c.esp + 0x10u);  // 0029641A mov eax, [esp+0x10]
    c.edi = R32(c.eax + 0x7Cu);  // 0029641E mov edi, [eax+0x7C]
    c.eax = R32(c.edi + 0xCu);  // 00296421 mov eax, [edi+0x0C]
    c.ebp = 0u;  // 00296424 xor ebp, ebp
    if (c.eax <= c.ebx) goto loc_00296454;  // 00296428 jbe 0x00296454
    c.ebx = c.ebx;  // 0029642A lea ebx, [ebx]
loc_00296430:
    c.esi = R32(c.edi + 0x8u);  // 00296430 mov esi, [edi+0x08]
    Push(c, 0x6u);  // 00296433 push 0x06
    c.esi = c.esi + c.ebx;  // 00296435 add esi, ebx
    Push(c, 0x8379ACu);  // 00296437 push 0x8379AC
    Push(c, c.esi);  // 0029643C push esi
    CallAt(c, 0x001EEAF0, 0x00296442);  // 0029643D call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00296442 add esp, 0x0C
    if (c.eax == 0) goto loc_0029647C;  // 00296447 jz 0x0029647C
    c.eax = R32(c.edi + 0xCu);  // 00296449 mov eax, [edi+0x0C]
    c.ebp = c.ebp + 1u;  // 0029644C inc ebp
    c.ebx = c.ebx + 0x18u;  // 0029644D add ebx, 0x18
    if (c.ebp < c.eax) goto loc_00296430;  // 00296452 jb 0x00296430
loc_00296454:
    c.ebx = R32(c.esp + 0x3Cu);  // 00296454 mov ebx, [esp+0x3C]
loc_00296458:
    c.ecx = R32(c.ebx + 0x18u);  // 00296458 mov ecx, [ebx+0x18]
    c.ecx = c.ecx + c.ebx;  // 0029645B add ecx, ebx
    Push(c, c.ebx);  // 0029645D push ebx
    W32(c.ebx + 0x18u, c.ecx);  // 0029645E mov [ebx+0x18], ecx
    CallAt(c, 0x00055B00, 0x00296466);  // 00296461 call 0x00055B00
    c.edx = R32(c.esp + 0x38u);  // 00296466 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x40u);  // 0029646A mov eax, [esp+0x40]
    c.edi = Pop(c);  // 0029646E pop edi
    c.esi = Pop(c);  // 0029646F pop esi
    c.ebp = Pop(c);  // 00296470 pop ebp
    W32(c.edx + c.eax * 4 + 0x4u, c.ebx);  // 00296471 mov [edx+eax*4+0x04], ebx
    c.ebx = Pop(c);  // 00296475 pop ebx
    c.esp = c.esp + 0x24u;  // 00296476 add esp, 0x24
    return Ret(c, 0xC);  // 00296479 ret 0x0C
loc_0029647C:
    c.ebp = 0u;  // 0029647C xor ebp, ebp
    if (uint32_t(R16(c.esi + 0xEu)) <= (c.ebp & 0xFFFF)) goto loc_00296454;  // 00296482 jbe 0x00296454
    c.edi = 0u;  // 00296484 xor edi, edi
loc_00296486:
    c.ebx = R32(c.esi + 0x14u);  // 00296486 mov ebx, [esi+0x14]
    c.eax = R32(0x95F5DCu);  // 00296489 mov eax, [0x0095F5DC]
    c.ebx = c.ebx + c.edi;  // 0029648E add ebx, edi
    if (c.eax == 0) {  // 00296492 jnz 0x002964AC
        c.ecx = R32(c.ebx);  // 00296494 mov ecx, [ebx]
        Push(c, 0x8379A4u);  // 00296496 push 0x8379A4
        Push(c, c.ecx);  // 0029649B push ecx
        CallAt(c, 0x001EFB10, 0x002964A1);  // 0029649C call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 002964A1 add esp, 0x08
        if (c.eax != 0) goto loc_00296535;  // 002964A6 jnz 0x00296535
    }
    if (R32(0x95F5DCu) == 0x2u) {  // 002964B3 jnz 0x002964C9
        c.edx = R32(c.ebx);  // 002964B5 mov edx, [ebx]
        Push(c, 0x83799Cu);  // 002964B7 push 0x83799C
        Push(c, c.edx);  // 002964BC push edx
        CallAt(c, 0x001EFB10, 0x002964C2);  // 002964BD call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 002964C2 add esp, 0x08
        if (c.eax != 0) goto loc_00296535;  // 002964C7 jnz 0x00296535
    }
    if (R32(0x95F5DCu) == 0x1u) {  // 002964D0 jnz 0x002964E6
        c.eax = R32(c.ebx);  // 002964D2 mov eax, [ebx]
        Push(c, 0x837994u);  // 002964D4 push 0x837994
        Push(c, c.eax);  // 002964D9 push eax
        CallAt(c, 0x001EFB10, 0x002964DF);  // 002964DA call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 002964DF add esp, 0x08
        if (c.eax != 0) goto loc_00296535;  // 002964E4 jnz 0x00296535
    }
    if (R32(0x95F5DCu) == 0x3u) {  // 002964ED jnz 0x00296503
        c.ecx = R32(c.ebx);  // 002964EF mov ecx, [ebx]
        Push(c, 0x83798Cu);  // 002964F1 push 0x83798C
        Push(c, c.ecx);  // 002964F6 push ecx
        CallAt(c, 0x001EFB10, 0x002964FC);  // 002964F7 call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 002964FC add esp, 0x08
        if (c.eax != 0) goto loc_00296535;  // 00296501 jnz 0x00296535
    }
    if (R32(0x95F5DCu) == 0x4u) {  // 0029650A jnz 0x00296520
        c.edx = R32(c.ebx);  // 0029650C mov edx, [ebx]
        Push(c, 0x837984u);  // 0029650E push 0x837984
        Push(c, c.edx);  // 00296513 push edx
        CallAt(c, 0x001EFB10, 0x00296519);  // 00296514 call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 00296519 add esp, 0x08
        if (c.eax != 0) goto loc_00296535;  // 0029651E jnz 0x00296535
    }
    c.eax = uint32_t(R16(c.esi + 0xEu));  // 00296520 movzx eax, word ptr [esi+0x0E]
    c.ebp = c.ebp + 1u;  // 00296524 inc ebp
    c.edi = c.edi + 0x14u;  // 00296525 add edi, 0x14
    if (c.ebp < c.eax) goto loc_00296486;  // 0029652A jb 0x00296486
    goto loc_00296454;  // 00296530 jmp 0x00296454
loc_00296535:
    c.ecx = R32(c.ebx + 0xCu);  // 00296535 mov ecx, [ebx+0x0C]
    c.edx = R32(c.esi + 0x10u);  // 00296538 mov edx, [esi+0x10]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0029653B imul ecx, ecx, 0x1C
    c.esi = R32(c.ecx + c.edx * 1);  // 0029653E mov esi, [ecx+edx*1]
    LoadSS(c, 0, R32(0x83EB20u));  // 00296541 movss xmm0, dword ptr [0x0083EB20]
    c.ebp = R32(c.ebx + 0x10u);  // 00296549 mov ebp, [ebx+0x10]
    c.esp = c.esp - 0x10u;  // 0029654C sub esp, 0x10
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0029654F movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 00296555 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00296559 mov eax, esp
    W32(c.eax, c.ecx);  // 0029655B mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0029655D movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00296563 mov edx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00296567 mov [eax+0x04], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0029656A movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 00296570 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00296573 mov ecx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 00296577 mov [eax+0x08], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0029657A movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00296580 mov edx, [esp+0x30]
    W32(c.eax + 0xCu, c.edx);  // 00296584 mov [eax+0x0C], edx
    c.eax = c.esp + 0x34u;  // 00296587 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0029658B push eax
    c.eax = R32(0x95F62Cu);  // 0029658C mov eax, [0x0095F62C]
    c.esi = c.esi + c.ebp;  // 00296591 add esi, ebp
    CallAt(c, 0x0028D5E0, 0x00296598);  // 00296593 call 0x0028D5E0
    c.edx = R32(0x95F62Cu);  // 00296598 mov edx, [0x0095F62C]
    Push(c, 0x0u);  // 0029659E push 0x00
    c.ecx = c.esp + 0x18u;  // 002965A0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002965A4 push ecx
    Push(c, c.edx);  // 002965A5 push edx
    c.edi = c.esp + 0x30u;  // 002965A6 lea edi, [esp+0x30]
    CallAt(c, 0x0028D390, 0x002965AF);  // 002965AA call 0x0028D390
    c.eax = R32(c.ebx + 0x8u);  // 002965AF mov eax, [ebx+0x08]
    c.edi = R32(c.esp + 0x14u);  // 002965B2 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 002965B6 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + 0x50u);  // 002965BA mov edx, [ecx+0x50]
    c.eax = c.eax + 0x7FFFu;  // 002965BD add eax, 0x7FFF
    c.eax = c.eax & 0xFFFF8000u;  // 002965C2 and eax, 0xFFFF8000
    Push(c, c.eax);  // 002965C7 push eax
    Push(c, c.edi);  // 002965C8 push edi
    Push(c, c.esi);  // 002965C9 push esi
    Push(c, c.edx);  // 002965CA push edx
    CallAt(c, 0x000CAFF0, 0x002965D0);  // 002965CB call 0x000CAFF0
    c.ecx = R32(c.ebx + 0x8u);  // 002965D0 mov ecx, [ebx+0x08]
    c.ebx = R32(c.esp + 0x4Cu);  // 002965D3 mov ebx, [esp+0x4C]
    c.eax = c.ecx;  // 002965D7 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002965D9 shr ecx, 0x02
    c.esi = c.edi;  // 002965DC mov esi, edi
    c.edi = c.ebx;  // 002965DE mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 002965E0 rep movsd
    c.ecx = c.eax;  // 002965E2 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002965E4 and ecx, 0x03
    c.esp = c.esp + 0x10u;  // 002965E7 add esp, 0x10
    x86_rep_movs(c, kernel::g_base, 1);  // 002965EA rep movsb
    c.ecx = R32(0x95F62Cu);  // 002965EC mov ecx, [0x0095F62C]
    Push(c, 0xFFFFFFFFu);  // 002965F2 push 0xFFFFFFFF
    Push(c, c.ecx);  // 002965F4 push ecx
    c.edx = c.esp + 0x2Cu;  // 002965F5 lea edx, [esp+0x2C]
    CallAt(c, 0x0028D4C0, 0x002965FE);  // 002965F9 call 0x0028D4C0
    goto loc_00296458;  // 002965FE jmp 0x00296458
}
}  // namespace decomp

DECOMP_FUNC(0023EE60) { decomp::RE_AddPolyToScene(ctx); }
DECOMP_FUNC(00240750) { decomp::R_LoadCellMeshes(ctx); }
DECOMP_FUNC(00240930) { decomp::R_DrawSkeletonBones_r(ctx); }
DECOMP_FUNC(002476B0) { decomp::RE_RenderScene(ctx); }
DECOMP_FUNC(002963F0) { decomp::StringTable_Load(ctx); }
