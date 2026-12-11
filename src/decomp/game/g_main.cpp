// game / g_main: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <vector>
#include <cstdio>
#include "kernel/memory.h"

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

// Pickup_ClipsForAllWeapons (0024E740): (entity in ESI): two clips for each of the client's four weapon slots;
// returns -1.
void Pickup_ClipsForAllWeapons(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x23Cu);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3F9u)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E759);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FAu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E76B);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FBu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E77D);
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FCu)))));
    Push(c, c.esi);
    c.ecx = 0x2u;
    CallAt(c, 0x0024CE90, 0x0024E78F);
    c.esp = c.esp + 0x10u;
    c.eax = c.eax | 0xFFFFFFFFu;
    c.edi = Pop(c);
    return Ret(c);
}

// TeleportPlayer (0024EEC0): (entity in EAX, origin in ECX): Q3's TeleportPlayer - origin (+1 z), toggles
// EF_TELEPORT_BIT, entity state from the player state, current origin.
void TeleportPlayer(X86Context& c) {
    c.edx = R32(c.eax + 0x23Cu);
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    c.edx = R32(c.eax + 0x23Cu);
    W32(c.edx + 0x4u, c.esi);
    c.ecx = R32(c.ecx + 0x8u);
    c.edx = R32(c.eax + 0x23Cu);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.eax + 0x23Cu);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB20u);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x23Cu);
    W32(c.ecx + 0xC0u, R32(c.ecx + 0xC0u) ^ 0x8u);
    c.ecx = R32(c.eax + 0x23Cu);
    CallAt(c, 0x002BCF90, 0x0024EF13);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx);
    W32(c.eax + 0x140u, c.ecx);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx + 0x4u);
    W32(c.eax + 0x144u, c.ecx);
    c.edx = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.edx + 0x8u);
    W32(c.eax + 0x148u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EntityList_Add (0024F060): (entity in ESI, list in EDI): gives the entity a handle (+0x224) if it has none and
// appends it to the list (count +0x2aac, entries +0x2ab0, max 0x1000; index in +0x228).
void G_EntityList_Add(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esi + 0x224u);
    if (c.eax == 0) {
        Push(c, c.ebx);
        c.ebx = c.esp + 0x4u;
        c.eax = 0x97A8C0u;
        CallAt(c, 0x00027F30, 0x0024F07A);
        c.eax = R32(c.eax);
        W32(c.esi + 0x224u, c.eax);
        c.eax = c.eax & 0xFFFu;
        ua = c.eax; ub = 0x540u;
        c.ebx = Pop(c);
        if (int32_t(ua) < int32_t(ub)) {
            W32(c.eax * 8 + 0x97A968u, c.esi);
        }
        c.eax = R32(c.edi + 0x2AACu);
        if (int32_t(c.eax) < int32_t(0x1000u)) {
            W32(c.edi + c.eax * 4 + 0x2AB0u, c.esi);
            W32(c.edi + 0x2AACu, R32(c.edi + 0x2AACu) + 1u);
        }
        c.ecx = R32(c.edi + 0x2AACu);
        c.ecx = c.ecx - 1u;
        W32(c.esi + 0x228u, c.ecx);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// LookAtKiller (00253440): (attacker in EAX, inflictor in ECX, self in ESI): Q3's LookAtKiller (+0x104 of the
// client).
void LookAtKiller(X86Context& c) {
    c.esp = c.esp - 0xCu;
    if (c.eax == 0) goto loc_00253480;
    if (c.eax == c.esi) goto loc_00253480;
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    goto loc_002534BB;
loc_00253480:
    if (c.ecx == 0) goto loc_002534E5;
    if (c.ecx == c.esi) goto loc_002534E5;
    LoadSS(c, 0, R32(c.ecx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x148u));
loc_002534BB:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);
    c.ecx = c.esp;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    CallAt(c, 0x002A1830, 0x002534D1);
    c.ecx = R32(c.esi + 0x23Cu);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.ecx + 0x104u, c.eax);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002534E5:
    c.eax = R32(c.esi + 0x23Cu);
    c.edx = uint32_t(sse_cvtt(F(c.esi + 0x154u)));
    W32(c.eax + 0x104u, c.edx);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Die_trigger_damage (00253E30): trigger_damage's die callback: Activate_trigger_damage, health reset to 32000
// without a total.
void Die_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x18u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002522A0, 0x00253E49);
    c.eax = R32(c.esi + 0x370u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        W32(c.esi + 0x350u, 0x7D00u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Pain_trigger_damage (00253E70): trigger_damage's pain callback, as Die_trigger_damage.
void Pain_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x14u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002522A0, 0x00253E89);
    c.eax = R32(c.esi + 0x370u);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        W32(c.esi + 0x350u, 0x7D00u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Use_trigger_damage (00253EB0): trigger_damage's use callback: activates with the full damage total.
void Use_trigger_damage(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x370u);
    Push(c, 0xFFFFFFFFu);
    c.edi = c.edi + 1u;
    Push(c, c.eax);
    CallAt(c, 0x002522A0, 0x00253EC9);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_script_origin (00255580): spawn for script_origin.
void SP_script_origin(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    CallAt(c, 0x0024C3B0, 0x0025558B);
    c.edi = c.esi;
    W32(c.esi + 0x134u, 0x0u);
    CallAt(c, 0x002D7FE0, 0x0025559C);
    c.eax = R32(c.esi + 0xA8u);
    if (c.eax != 0) {
        c.eax = R32(c.esi + 0x10u);
        c.eax = c.eax | 0x80u;
        c.edi = Pop(c);
        W32(c.esi + 0x10u, c.eax);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0xD4u);
    c.eax = c.eax | 0x1u;
    c.edi = Pop(c);
    W32(c.esi + 0xD4u, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_script_brushmodel (002555D0): spawn for script_brushmodel.
void SP_script_brushmodel(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002555DD);
    CallAt(c, 0x0024C3B0, 0x002555E2);
    c.edi = c.esi;
    W32(c.esi + 0x134u, 0x1u);
    CallAt(c, 0x002D7FE0, 0x002555F3);
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x1u) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x3000u);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SetEntityAnimTree (0025DF60): (anims in EAX, entity in EDI): a new anim tree (+0x254) for other anims (none:
// cleared), the DObj updated, the old tree queued for freeing.
void G_SetEntityAnimTree(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x254u);
    if (ua != 0) {
        if (c.esi != 0) {
            if (R32(c.esi + 0x8u) == c.eax) goto loc_0025DFB9;
        }
        Push(c, c.eax);
        Push(c, c.edi);
        CallAt(c, 0x002C4A00, 0x0025DF7B);
        c.esp = c.esp + 0x8u;
        W32(c.edi + 0x254u, c.eax);
        goto loc_0025DF94;
    }
    if (c.esi == 0) goto loc_0025DFB9;
    W32(c.edi + 0x254u, 0x0u);
loc_0025DF94:
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x0025DF9A);
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) goto loc_0025DFB9;
    c.eax = R32(0x987070u);
    W32(c.eax * 4 + 0x987074u, c.esi);
    W32(0x987070u, R32(0x987070u) + 1u);
    c.esi = Pop(c);
    return Jump(c, 0x002CED30);
loc_0025DFB9:
    c.esi = Pop(c);
    return Ret(c);
}

// G_ReloadLevel (00263B80): (EBX passed on, cdecl full): a level reload ("g_reloading" set around it); returns the
// last Cvar_Set2 result.
void G_ReloadLevel(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x00263B92);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) {
        CallAt(c, 0x0025F650, 0x00263BA2);
        CallAt(c, 0x0024AD30, 0x00263BA7);
        CallAt(c, 0x001FB470, 0x00263BAC);
        SetLow8(c.ebx, 0x1u);
        CallAt(c, 0x002E8BB0, 0x00263BB3);
        CallAt(c, 0x002CED30, 0x00263BB8);
    }
    Push(c, c.ecx);
    c.ecx = c.esp;
    c.eax = 0x83B2F0u;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00263BCB);
    c.ecx = c.esp;
    c.eax = 0x83B2E0u;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00263BDD);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x00263BEE);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024E740) { decomp::Pickup_ClipsForAllWeapons(ctx); }
DECOMP_FUNC(0024EEC0) { decomp::TeleportPlayer(ctx); }
DECOMP_FUNC(0024F060) { decomp::G_EntityList_Add(ctx); }
DECOMP_FUNC(00253440) { decomp::LookAtKiller(ctx); }
DECOMP_FUNC(00253E30) { decomp::Die_trigger_damage(ctx); }
DECOMP_FUNC(00253E70) { decomp::Pain_trigger_damage(ctx); }
DECOMP_FUNC(00253EB0) { decomp::Use_trigger_damage(ctx); }
DECOMP_FUNC(00255580) { decomp::SP_script_origin(ctx); }
DECOMP_FUNC(002555D0) { decomp::SP_script_brushmodel(ctx); }
DECOMP_FUNC(0025DF60) { decomp::G_SetEntityAnimTree(ctx); }
DECOMP_FUNC(00263B80) { decomp::G_ReloadLevel(ctx); }

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
}  // namespace

// releases an anim object (edi) with its slot index (esi): 0x0023cea0, then back to its pool (0x0028bfc0, the pool
// of slot esi below 0x63 at 0x0095f638 +0x38) or, when that refuses or there is no slot, freed; eax as the last
// call leaves it
uint32_t AnimObject_Release(uint32_t object, uint32_t slot, uint32_t eax) {
    if (object == 0) return eax;
    eax = CallRegs(0x0023CEA0, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
    if (slot != 0xFFFFFFFFu) {
        const uint32_t pool = (int32_t(slot) >= 0 && int32_t(slot) < 0x63) ? at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x38 + slot * 4) : 0;
        eax = CallRegs(0x0028BFC0, {{&X86Context::ecx, pool}, {&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
        if (eax & 0xFF) return eax;
    }
    return CallRegs(kFree, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
}
}  // namespace

// the object in edi, its slot in esi
DECOMP_FUNC(000231B0) {
    ctx.eax = decomp::AnimObject_Release(ctx.edi, ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from bg_pmove.cpp ----
// Player movement (Pmove), shared by the game and the client's prediction: pm at 0x0092eff4 (+0 the player state,
// +4 the user command: +8 its buttons, +0xa its weapon), pml at 0x0095ff80 (the move's locals: +0x2c/+0x30 the
// ground flags, +0x40 the ground trace, whose +0x24 holds the surface flags), the current weapon def at 0x00960020.
// The view height and stance, the surface events of steps, jumps and landings, the weapon state's legs animations,
// the jump and the move flags set each frame.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
void PM_LeanOffset(uint32_t point, float lean, float yaw, float roll, float dist);
}  // namespace

// the point in esi, the lean in xmm1; the yaw, the roll and the distance on the stack
DECOMP_FUNC(002D9CC0) {
    decomp::PM_LeanOffset(ctx.esi, ctx.xmm[1].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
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

// G_SpawnFinished (00272760): Q3's G_SpawnFinished-like end of level spawning.
void G_SpawnFinished(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    W32(0x986018u, 0x1u);
    CallAt(c, 0x0021DFC0, 0x00272770);
    CallAt(c, 0x002E9120, 0x00272775);
    c.eax = R32(0x95F534u);
    W32(0x985FE0u, 0x0u);
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x23Cu);
    c.eax = R32(c.edx + 0x98u);
    if (c.eax == 0) {
        c.eax = R32(0x95F638u);
        c.ecx = R32(c.eax + 0x34u);
        c.eax = R32(0x95F6ACu);
        Push(c, c.ecx);
        c.edx = c.esp + 0x4u;
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = 0x83B300u;
        CallAt(c, 0x00241F40, 0x002727B5);
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x4u);
        c.eax = R32(c.edx + 0x23Cu);
        c.ecx = R32(c.esp);
        W32(c.eax + 0x98u, c.ecx);
    }
    c.eax = R32(0x986004u);
    ua = c.eax;
    c.edx = R32(0x98540Cu);
    W32(0x986018u, 0x0u);
    W32(0x985414u, c.edx);
    if (ua != 0) {
        CallAt(c, 0x00250010, 0x002727F1);
    }
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00272760) { decomp::G_SpawnFinished(ctx); }

// ---- from cg_small5.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small5.h, autotest.py) and in play.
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

// G_PushOrBlock (00271070): for an entity with no +0x38, +0x14, +0x297 or +0x3B4: its pusher (+0x380), when it is
// another entity not blocked (0x11200 on +0x2F8), marked and moved (0x270990) with ebx, else the entity itself (in:
// ESI)
void G_PushOrBlock(X86Context& c) {
    c.eax = R32(c.esi + 0x38u);
    if (c.eax != 0) goto loc_002710DD;
    c.eax = R32(c.esi + 0x14u);
    if (c.eax != 0) goto loc_002710DD;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x297u)));
    if ((c.eax & 0xFF) != 0) goto loc_002710DD;
    c.eax = R32(c.esi + 0x3B4u);
    if (c.eax != 0) goto loc_002710DD;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x380u);
    if (c.edi == 0) goto loc_002710CA;
    c.ecx = c.esi + 0x2F8u;
    CallAt(c, 0x00011200, 0x002710A8);
    if ((c.eax & 0xFF) != 0) goto loc_002710CA;
    if (c.esi == c.edi) goto loc_002710CA;
    Push(c, c.ebx);
    W8(c.edi + 0x297u, uint8_t(0x1u));
    c.eax = R32(c.esi + 0x380u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x00270990, 0x002710C5);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    return Ret(c);
loc_002710CA:
    Push(c, c.ebx);
    Push(c, c.ebx);
    Push(c, c.esi);
    W8(c.esi + 0x297u, uint8_t(0x1u));
    CallAt(c, 0x00270990, 0x002710D9);
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
loc_002710DD:
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00271070) { decomp::G_PushOrBlock(ctx); }

// ---- from eng_mid.cpp ----
// Middle-sized engine functions: anim scripts, vector inserts, texture freeing, effect systems and their random
// ranges, physics constants and the collision world's layout.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Actor_ResetMoveState: an actor's movement state (esi) reset: its blocks and slots cleared and its vectors set from the constants 0x82e290 and 0x82e110
void Actor_ResetMoveState(X86Context& c) {
    Push(c, c.esi);  // 00026750 push esi
    Push(c, c.edi);  // 00026751 push edi
    c.edx = R32(0x82E290u);  // 00026752 mov edx, [0x0082E290]
    c.xmm[0] = X86Xmm{};  // 00026758 xorps xmm0, xmm0
    c.ecx = c.eax;  // 0002675B mov ecx, eax
    W32(c.ecx, c.edx);  // 0002675D mov [ecx], edx
    c.edx = R32(0x82E294u);  // 0002675F mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00026765 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00026768 mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 0002676E mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00026771 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00026777 mov [ecx+0x0C], edx
    c.edx = R32(0x82E110u);  // 0002677A mov edx, [0x0082E110]
    c.ecx = c.eax + 0x10u;  // 00026780 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00026783 mov [ecx], edx
    c.edx = R32(0x82E114u);  // 00026785 mov edx, [0x0082E114]
    W32(c.ecx + 0x4u, c.edx);  // 0002678B mov [ecx+0x04], edx
    c.edx = R32(0x82E118u);  // 0002678E mov edx, [0x0082E118]
    W32(c.ecx + 0x8u, c.edx);  // 00026794 mov [ecx+0x08], edx
    c.edx = R32(0x82E11Cu);  // 00026797 mov edx, [0x0082E11C]
    W32(c.ecx + 0xCu, c.edx);  // 0002679D mov [ecx+0x0C], edx
    c.ecx = 0u;  // 000267A0 xor ecx, ecx
    W32(c.eax + 0x20u, c.ecx);  // 000267A2 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 000267A5 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 000267A8 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 000267AB mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 000267AE mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 000267B1 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 000267B4 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 000267B7 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 000267BA mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 000267BD mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 000267C0 mov [eax+0x48], ecx
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 000267C3 movss [eax+0x4C], xmm0
    W32(c.eax + 0x50u, c.ecx);  // 000267C8 mov [eax+0x50], ecx
    W32(c.eax + 0x54u, c.ecx);  // 000267CB mov [eax+0x54], ecx
    W32(c.eax + 0x58u, c.ecx);  // 000267CE mov [eax+0x58], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 000267D1 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 000267D4 mov [eax+0x60], ecx
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);  // 000267D7 movss [eax+0x6C], xmm0
    W32(c.eax + 0x68u, c.xmm[0].u[0]);  // 000267DC movss [eax+0x68], xmm0
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000267E1 movss [eax+0x64], xmm0
    W32(c.eax + 0x70u, c.ecx);  // 000267E6 mov [eax+0x70], ecx
    W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 000267E9 movss [eax+0x74], xmm0
    W32(c.eax + 0x78u, c.ecx);  // 000267EE mov [eax+0x78], ecx
    W32(c.eax + 0x7Cu, c.ecx);  // 000267F1 mov [eax+0x7C], ecx
    W32(c.eax + 0x80u, c.ecx);  // 000267F4 mov [eax+0x80], ecx
    W32(c.eax + 0x84u, c.ecx);  // 000267FA mov [eax+0x84], ecx
    W32(c.eax + 0x88u, c.xmm[0].u[0]);  // 00026800 movss [eax+0x88], xmm0
    W8(c.eax + 0x8Cu, uint8_t((c.ecx & 0xFF)));  // 00026808 mov byte ptr [eax+0x8C], cl
    W32(c.eax + 0x90u, c.ecx);  // 0002680E mov [eax+0x90], ecx
    W32(c.eax + 0x94u, c.ecx);  // 00026814 mov [eax+0x94], ecx
    W32(c.eax + 0x98u, c.ecx);  // 0002681A mov [eax+0x98], ecx
    W32(c.eax + 0xA4u, c.xmm[0].u[0]);  // 00026820 movss [eax+0xA4], xmm0
    W32(c.eax + 0xA0u, c.xmm[0].u[0]);  // 00026828 movss [eax+0xA0], xmm0
    W32(c.eax + 0x9Cu, c.xmm[0].u[0]);  // 00026830 movss [eax+0x9C], xmm0
    W32(c.eax + 0xA8u, c.ecx);  // 00026838 mov [eax+0xA8], ecx
    W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 0002683E movss [eax+0xAC], xmm0
    W32(c.eax + 0xB0u, c.ecx);  // 00026846 mov [eax+0xB0], ecx
    W32(c.eax + 0xB4u, c.ecx);  // 0002684C mov [eax+0xB4], ecx
    W32(c.eax + 0xB8u, c.ecx);  // 00026852 mov [eax+0xB8], ecx
    W32(c.eax + 0xBCu, c.xmm[0].u[0]);  // 00026858 movss [eax+0xBC], xmm0
    W32(c.eax + 0xC0u, c.ecx);  // 00026860 mov [eax+0xC0], ecx
    W32(c.eax + 0xC4u, c.ecx);  // 00026866 mov [eax+0xC4], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 0002686C mov [eax+0xE8], ecx
    W32(c.eax + 0xECu, c.ecx);  // 00026872 mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.ecx);  // 00026878 mov [eax+0xF0], ecx
    W32(c.eax + 0xF4u, c.ecx);  // 0002687E mov [eax+0xF4], ecx
    W32(c.eax + 0xF8u, c.ecx);  // 00026884 mov [eax+0xF8], ecx
    W32(c.eax + 0xFCu, c.ecx);  // 0002688A mov [eax+0xFC], ecx
    W32(c.eax + 0xC8u, c.ecx);  // 00026890 mov [eax+0xC8], ecx
    W32(c.eax + 0xD8u, c.ecx);  // 00026896 mov [eax+0xD8], ecx
    W32(c.eax + 0xCCu, c.ecx);  // 0002689C mov [eax+0xCC], ecx
    W32(c.eax + 0xDCu, c.ecx);  // 000268A2 mov [eax+0xDC], ecx
    W32(c.eax + 0xD0u, c.ecx);  // 000268A8 mov [eax+0xD0], ecx
    W32(c.eax + 0xE0u, c.ecx);  // 000268AE mov [eax+0xE0], ecx
    W32(c.eax + 0xD4u, c.ecx);  // 000268B4 mov [eax+0xD4], ecx
    W32(c.eax + 0xE4u, c.ecx);  // 000268BA mov [eax+0xE4], ecx
    W32(c.eax + 0x100u, c.ecx);  // 000268C0 mov [eax+0x100], ecx
    W32(c.eax + 0x104u, c.ecx);  // 000268C6 mov [eax+0x104], ecx
    W32(c.eax + 0x108u, c.ecx);  // 000268CC mov [eax+0x108], ecx
    W32(c.eax + 0x10Cu, c.ecx);  // 000268D2 mov [eax+0x10C], ecx
    c.edx = c.eax + 0x280u;  // 000268D8 lea edx, [eax+0x280]
    c.esi = 0x5Cu;  // 000268DE mov esi, 0x5C
loc_000268E3:
    W32(c.edx - 0x170u, c.ecx);  // 000268E3 mov [edx-0x170], ecx
    W32(c.edx, c.ecx);  // 000268E9 mov [edx], ecx
    c.edx = c.edx + 0x4u;  // 000268EB add edx, 0x04
    c.esi = c.esi - 1u;  // 000268EE dec esi
    if (c.esi != 0) goto loc_000268E3;  // 000268EF jnz 0x000268E3
    W32(c.eax + 0x3F0u, c.ecx);  // 000268F1 mov [eax+0x3F0], ecx
    W32(c.eax + 0x400u, c.ecx);  // 000268F7 mov [eax+0x400], ecx
    W32(c.eax + 0x3F4u, c.ecx);  // 000268FD mov [eax+0x3F4], ecx
    W32(c.eax + 0x404u, c.ecx);  // 00026903 mov [eax+0x404], ecx
    W32(c.eax + 0x400u, c.ecx);  // 00026909 mov [eax+0x400], ecx
    W32(c.eax + 0x404u, c.ecx);  // 0002690F mov [eax+0x404], ecx
    W32(c.eax + 0x408u, c.ecx);  // 00026915 mov [eax+0x408], ecx
    W32(c.eax + 0x40Cu, c.ecx);  // 0002691B mov [eax+0x40C], ecx
    W32(c.eax + 0x410u, c.ecx);  // 00026921 mov [eax+0x410], ecx
    W32(c.eax + 0x414u, c.ecx);  // 00026927 mov [eax+0x414], ecx
    W32(c.eax + 0x418u, c.ecx);  // 0002692D mov [eax+0x418], ecx
    W32(c.eax + 0x41Cu, c.ecx);  // 00026933 mov [eax+0x41C], ecx
    W32(c.eax + 0x410u, c.xmm[0].u[0]);  // 00026939 movss [eax+0x410], xmm0
    W32(c.eax + 0x40Cu, c.xmm[0].u[0]);  // 00026941 movss [eax+0x40C], xmm0
    W32(c.eax + 0x408u, c.xmm[0].u[0]);  // 00026949 movss [eax+0x408], xmm0
    W32(c.eax + 0x41Cu, c.xmm[0].u[0]);  // 00026951 movss [eax+0x41C], xmm0
    W32(c.eax + 0x418u, c.xmm[0].u[0]);  // 00026959 movss [eax+0x418], xmm0
    W32(c.eax + 0x414u, c.xmm[0].u[0]);  // 00026961 movss [eax+0x414], xmm0
    W32(c.eax + 0x420u, c.ecx);  // 00026969 mov [eax+0x420], ecx
    W32(c.eax + 0x424u, c.ecx);  // 0002696F mov [eax+0x424], ecx
    W32(c.eax + 0x42Cu, c.ecx);  // 00026975 mov [eax+0x42C], ecx
    W32(c.eax + 0x430u, c.xmm[0].u[0]);  // 0002697B movss [eax+0x430], xmm0
    W32(c.eax + 0x434u, c.xmm[0].u[0]);  // 00026983 movss [eax+0x434], xmm0
    W32(c.eax + 0x438u, c.xmm[0].u[0]);  // 0002698B movss [eax+0x438], xmm0
    W32(c.eax + 0x43Cu, c.xmm[0].u[0]);  // 00026993 movss [eax+0x43C], xmm0
    W32(c.eax + 0x440u, c.xmm[0].u[0]);  // 0002699B movss [eax+0x440], xmm0
    W32(c.eax + 0x444u, c.xmm[0].u[0]);  // 000269A3 movss [eax+0x444], xmm0
    W32(c.eax + 0x448u, c.xmm[0].u[0]);  // 000269AB movss [eax+0x448], xmm0
    W32(c.eax + 0x44Cu, c.xmm[0].u[0]);  // 000269B3 movss [eax+0x44C], xmm0
    W32(c.eax + 0x450u, c.xmm[0].u[0]);  // 000269BB movss [eax+0x450], xmm0
    W32(c.eax + 0x454u, c.xmm[0].u[0]);  // 000269C3 movss [eax+0x454], xmm0
    W32(c.eax + 0x458u, c.xmm[0].u[0]);  // 000269CB movss [eax+0x458], xmm0
    W32(c.eax + 0x45Cu, c.xmm[0].u[0]);  // 000269D3 movss [eax+0x45C], xmm0
    W32(c.eax + 0x460u, c.ecx);  // 000269DB mov [eax+0x460], ecx
    W32(c.eax + 0x464u, c.ecx);  // 000269E1 mov [eax+0x464], ecx
    W32(c.eax + 0x468u, c.ecx);  // 000269E7 mov [eax+0x468], ecx
    W32(c.eax + 0x474u, c.xmm[0].u[0]);  // 000269ED movss [eax+0x474], xmm0
    W32(c.eax + 0x470u, c.xmm[0].u[0]);  // 000269F5 movss [eax+0x470], xmm0
    W32(c.eax + 0x46Cu, c.xmm[0].u[0]);  // 000269FD movss [eax+0x46C], xmm0
    W32(c.eax + 0x478u, c.xmm[0].u[0]);  // 00026A05 movss [eax+0x478], xmm0
    W32(c.eax + 0x47Cu, c.ecx);  // 00026A0D mov [eax+0x47C], ecx
    W32(c.eax + 0x480u, c.ecx);  // 00026A13 mov [eax+0x480], ecx
    W32(c.eax + 0x484u, c.ecx);  // 00026A19 mov [eax+0x484], ecx
    c.edi = R32(0x82E290u);  // 00026A1F mov edi, [0x0082E290]
    c.edx = c.eax + 0x490u;  // 00026A25 lea edx, [eax+0x490]
    c.esi = c.edx;  // 00026A2B mov esi, edx
    W32(c.esi, c.edi);  // 00026A2D mov [esi], edi
    c.edi = R32(0x82E294u);  // 00026A2F mov edi, [0x0082E294]
    W32(c.esi + 0x4u, c.edi);  // 00026A35 mov [esi+0x04], edi
    c.edi = R32(0x82E298u);  // 00026A38 mov edi, [0x0082E298]
    W32(c.esi + 0x8u, c.edi);  // 00026A3E mov [esi+0x08], edi
    c.edi = R32(0x82E29Cu);  // 00026A41 mov edi, [0x0082E29C]
    W32(c.esi + 0xCu, c.edi);  // 00026A47 mov [esi+0x0C], edi
    c.edi = R32(0x82E110u);  // 00026A4A mov edi, [0x0082E110]
    c.esi = c.edx + 0x10u;  // 00026A50 lea esi, [edx+0x10]
    W32(c.esi, c.edi);  // 00026A53 mov [esi], edi
    c.edi = R32(0x82E114u);  // 00026A55 mov edi, [0x0082E114]
    W32(c.esi + 0x4u, c.edi);  // 00026A5B mov [esi+0x04], edi
    c.edi = R32(0x82E118u);  // 00026A5E mov edi, [0x0082E118]
    W32(c.esi + 0x8u, c.edi);  // 00026A64 mov [esi+0x08], edi
    c.edi = R32(0x82E11Cu);  // 00026A67 mov edi, [0x0082E11C]
    W32(c.esi + 0xCu, c.edi);  // 00026A6D mov [esi+0x0C], edi
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 00026A70 movss [edx+0x20], xmm0
    W32(c.edx + 0x24u, c.ecx);  // 00026A75 mov [edx+0x24], ecx
    W32(c.edx + 0x28u, c.ecx);  // 00026A78 mov [edx+0x28], ecx
    W32(c.edx + 0x2Cu, c.ecx);  // 00026A7B mov [edx+0x2C], ecx
    W32(c.edx + 0x30u, c.ecx);  // 00026A7E mov [edx+0x30], ecx
    W32(c.edx + 0x34u, c.ecx);  // 00026A81 mov [edx+0x34], ecx
    W32(c.edx + 0x38u, c.ecx);  // 00026A84 mov [edx+0x38], ecx
    W8(c.edx + 0x3Cu, uint8_t((c.ecx & 0xFF)));  // 00026A87 mov byte ptr [edx+0x3C], cl
    W8(c.edx + 0x3Du, uint8_t((c.ecx & 0xFF)));  // 00026A8A mov byte ptr [edx+0x3D], cl
    W32(c.eax + 0x4D0u, c.ecx);  // 00026A8D mov [eax+0x4D0], ecx
    W32(c.eax + 0x4D4u, c.ecx);  // 00026A93 mov [eax+0x4D4], ecx
    W32(c.eax + 0x4D8u, c.xmm[0].u[0]);  // 00026A99 movss [eax+0x4D8], xmm0
    W32(c.eax + 0x4DCu, c.xmm[0].u[0]);  // 00026AA1 movss [eax+0x4DC], xmm0
    W32(c.eax + 0x4E0u, c.xmm[0].u[0]);  // 00026AA9 movss [eax+0x4E0], xmm0
    W32(c.eax + 0x4E4u, c.ecx);  // 00026AB1 mov [eax+0x4E4], ecx
    W32(c.eax + 0x4E8u, c.ecx);  // 00026AB7 mov [eax+0x4E8], ecx
    W32(c.eax + 0x4ECu, c.ecx);  // 00026ABD mov [eax+0x4EC], ecx
    W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 00026AC3 movss [eax+0x4F0], xmm0
    W32(c.eax + 0x4F4u, c.ecx);  // 00026ACB mov [eax+0x4F4], ecx
    c.edi = Pop(c);  // 00026AD1 pop edi
    W32(c.eax + 0x4F8u, c.ecx);  // 00026AD2 mov [eax+0x4F8], ecx
    W32(c.eax + 0x4FCu, c.ecx);  // 00026AD8 mov [eax+0x4FC], ecx
    c.esi = Pop(c);  // 00026ADE pop esi
    return Ret(c);  // 00026ADF ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00026750) { Actor_ResetMoveState(ctx); }

// ---- from eng_small.cpp ----
// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Scr_NotifyWithEntityParam: a notify of an entity (first argument) with an entity parameter (vtable 0x839c20, its index and number) queued on the notify list 0x8dd200 and sent (0x2b6de0) when the entity has a script object (ret 0x10)
void Scr_NotifyWithEntityParam(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.ecx = R32(0x95F56Cu);  // 00026670 mov ecx, [0x0095F56C]
    flags_a = c.esp; c.esp = c.esp - 0x10u;  // 00026676 sub esp, 0x10
    Push(c, c.ebx);  // 00026679 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0002667A mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 0002667E push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0002667F mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00026683 push esi
    Push(c, c.edi);  // 00026684 push edi
    c.edi = 0u;  // 00026685 xor edi, edi
    Push(c, c.edi);  // 00026687 push edi
    Push(c, 0x14u);  // 00026688 push 0x14
    CallAt(c, 0x00044850, 0x0002668F);  // 0002668A call 0x00044850
    c.esi = c.eax;  // 0002668F mov esi, eax
    // cmp esi, edi
    if (c.esi != c.edi) {  // 00026693 jz 0x000266E0
        c.ecx = R32(0x95F574u);  // 00026695 mov ecx, [0x0095F574]
        Push(c, c.edi);  // 0002669B push edi
        Push(c, 0x14u);  // 0002669C push 0x14
        CallAt(c, 0x00044850, 0x000266A3);  // 0002669E call 0x00044850
        // cmp eax, edi
        if (c.eax != c.edi) {  // 000266A5 jz 0x000266C4
            c.ecx = R32(c.esp + 0x2Cu);  // 000266A7 mov ecx, [esp+0x2C]
            W32(c.eax + 0x4u, c.edi);  // 000266AB mov [eax+0x04], edi
            W32(c.eax + 0x8u, c.edi);  // 000266AE mov [eax+0x08], edi
            W32(c.eax, 0x839C20u);  // 000266B1 mov dword ptr [eax], 0x839C20
            c.edx = R32(c.ecx);  // 000266B7 mov edx, [ecx]
            W32(c.eax + 0xCu, c.edx);  // 000266B9 mov [eax+0x0C], edx
            c.ecx = R32(c.ebp);  // 000266BC mov ecx, [ebp]
            W32(c.eax + 0x10u, c.ecx);  // 000266BF mov [eax+0x10], ecx
        } else {
            c.eax = 0u;  // 000266C4 xor eax, eax
        }
        c.ecx = R32(c.ebx + 0x224u);  // 000266C6 mov ecx, [ebx+0x224]
        c.edx = R32(c.esp + 0x28u);  // 000266CC mov edx, [esp+0x28]
        W32(c.esi, c.edi);  // 000266D0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 000266D2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edx);  // 000266D5 mov [esi+0x08], edx
        W32(c.esi + 0xCu, c.ecx);  // 000266D8 mov [esi+0x0C], ecx
        W32(c.esi + 0x10u, c.eax);  // 000266DB mov [esi+0x10], eax
    } else {
        c.esi = 0u;  // 000266E0 xor esi, esi
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 000266E2 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi, 0x8DD200u);  // 000266EA mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 000266F0 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 000266F5 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 000266F8 mov [eax], esi
    W32(0x8DD1F8u, R32(0x8DD1F8u) + 1u);  // 000266FA inc [0x008DD1F8]
    c.ecx = R32(c.esp + 0x2Cu);  // 00026700 mov ecx, [esp+0x2C]
    W32(0x8DD204u, c.esi);  // 00026704 mov [0x008DD204], esi
    c.eax = R32(c.ebp);  // 0002670A mov eax, [ebp]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0002670D movss [esp+0x1C], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx)));  // 00026713 cvtsi2ss xmm0, [ecx]
    c.ecx = R32(c.ebx + 0x234u);  // 00026717 mov ecx, [ebx+0x234]
    flags_a = c.ecx; flags_b = c.edi;  // 0002671D cmp ecx, edi
    W32(c.esp + 0x14u, c.edi);  // 0002671F mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.eax);  // 00026723 mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00026727 movss [esp+0x18], xmm0
    if (flags_a != flags_b) {  // 0002672D jz 0x0002673F
        c.eax = R32(c.esp + 0x28u);  // 0002672F mov eax, [esp+0x28]
        c.edx = c.esp + 0x10u;  // 00026733 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00026737 push edx
        Push(c, c.eax);  // 00026738 push eax
        Push(c, c.ebx);  // 00026739 push ebx
        CallAt(c, 0x002B6DE0, 0x0002673F);  // 0002673A call 0x002B6DE0
    }
    c.edi = Pop(c);  // 0002673F pop edi
    c.esi = Pop(c);  // 00026740 pop esi
    c.ebp = Pop(c);  // 00026741 pop ebp
    c.ebx = Pop(c);  // 00026742 pop ebx
    c.esp = c.esp + 0x10u;  // 00026743 add esp, 0x10
    return Ret(c, 0x10);  // 00026746 ret 0x10
}

// AnimSlotPair_Clear: the two 0x30-byte slots at eax cleared (words, flags and floats zero)
void AnimSlotPair_Clear(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00026AE0 xorps xmm0, xmm0
    c.ecx = 0u;  // 00026AE3 xor ecx, ecx
    W32(c.eax, c.ecx);  // 00026AE5 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 00026AE7 mov [eax+0x04], ecx
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00026AEA mov [eax+0x08], cl
    W8(c.eax + 0x9u, uint8_t((c.ecx & 0xFF)));  // 00026AED mov [eax+0x09], cl
    W8(c.eax + 0xAu, uint8_t((c.ecx & 0xFF)));  // 00026AF0 mov [eax+0x0A], cl
    W32(c.eax + 0xCu, c.ecx);  // 00026AF3 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00026AF6 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00026AF9 mov [eax+0x14], ecx
    W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 00026AFC mov [eax+0x18], cl
    W8(c.eax + 0x19u, uint8_t((c.ecx & 0xFF)));  // 00026AFF mov [eax+0x19], cl
    W8(c.eax + 0x1Au, uint8_t((c.ecx & 0xFF)));  // 00026B02 mov [eax+0x1A], cl
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 00026B05 movss [eax+0x1C], xmm0
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 00026B0A movss [eax+0x20], xmm0
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 00026B0F movss [eax+0x24], xmm0
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 00026B14 movss [eax+0x28], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 00026B19 movss [eax+0x2C], xmm0
    W32(c.eax + 0x30u, c.ecx);  // 00026B1E mov [eax+0x30], ecx
    W8(c.eax + 0x34u, uint8_t((c.ecx & 0xFF)));  // 00026B21 mov [eax+0x34], cl
    W8(c.eax + 0x35u, uint8_t((c.ecx & 0xFF)));  // 00026B24 mov [eax+0x35], cl
    W8(c.eax + 0x36u, uint8_t((c.ecx & 0xFF)));  // 00026B27 mov [eax+0x36], cl
    W32(c.eax + 0x38u, c.ecx);  // 00026B2A mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00026B2D mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 00026B30 mov [eax+0x40], ecx
    W8(c.eax + 0x44u, uint8_t((c.ecx & 0xFF)));  // 00026B33 mov [eax+0x44], cl
    W8(c.eax + 0x45u, uint8_t((c.ecx & 0xFF)));  // 00026B36 mov [eax+0x45], cl
    W8(c.eax + 0x46u, uint8_t((c.ecx & 0xFF)));  // 00026B39 mov [eax+0x46], cl
    W32(c.eax + 0x48u, c.xmm[0].u[0]);  // 00026B3C movss [eax+0x48], xmm0
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 00026B41 movss [eax+0x4C], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 00026B46 movss [eax+0x50], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 00026B4B movss [eax+0x54], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 00026B50 movss [eax+0x58], xmm0
    W32(c.eax + 0x5Cu, c.ecx);  // 00026B55 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 00026B58 mov [eax+0x60], ecx
    return Ret(c);  // 00026B5B ret
}

// Actor_InitState: an actor's state (esi) reset: 0x26750, the slot pair at +0x520 cleared, the fields +0x584..+0x634 zeroed and +0x5b0 set from 0x82e290
void Actor_InitState(X86Context& c) {
    c.eax = c.esi;  // 00026B60 mov eax, esi
    CallAt(c, 0x00026750, 0x00026B67);  // 00026B62 call 0x00026750
    c.eax = c.esi + 0x520u;  // 00026B67 lea eax, [esi+0x520]
    CallAt(c, 0x00026AE0, 0x00026B72);  // 00026B6D call 0x00026AE0
    c.xmm[0] = X86Xmm{};  // 00026B72 xorps xmm0, xmm0
    c.eax = 0u;  // 00026B75 xor eax, eax
    W32(c.esi + 0x584u, c.eax);  // 00026B77 mov [esi+0x584], eax
    W32(c.esi + 0x588u, c.eax);  // 00026B7D mov [esi+0x588], eax
    W32(c.esi + 0x58Cu, c.eax);  // 00026B83 mov [esi+0x58C], eax
    W32(c.esi + 0x590u, c.eax);  // 00026B89 mov [esi+0x590], eax
    W32(c.esi + 0x594u, c.eax);  // 00026B8F mov [esi+0x594], eax
    W32(c.esi + 0x598u, c.eax);  // 00026B95 mov [esi+0x598], eax
    W32(c.esi + 0x59Cu, c.eax);  // 00026B9B mov [esi+0x59C], eax
    W32(c.esi + 0x5A0u, c.eax);  // 00026BA1 mov [esi+0x5A0], eax
    W32(c.esi + 0x5A4u, c.eax);  // 00026BA7 mov [esi+0x5A4], eax
    W32(c.esi + 0x5A8u, c.eax);  // 00026BAD mov [esi+0x5A8], eax
    c.edx = R32(0x82E290u);  // 00026BB3 mov edx, [0x0082E290]
    c.ecx = c.esi + 0x5B0u;  // 00026BB9 lea ecx, [esi+0x5B0]
    W32(c.ecx, c.edx);  // 00026BBF mov [ecx], edx
    c.edx = R32(0x82E294u);  // 00026BC1 mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00026BC7 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00026BCA mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 00026BD0 mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00026BD3 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00026BD9 mov [ecx+0x0C], edx
    W32(c.esi + 0x5C0u, c.xmm[0].u[0]);  // 00026BDC movss [esi+0x5C0], xmm0
    W32(c.esi + 0x5C4u, c.xmm[0].u[0]);  // 00026BE4 movss [esi+0x5C4], xmm0
    W32(c.esi + 0x5C8u, c.xmm[0].u[0]);  // 00026BEC movss [esi+0x5C8], xmm0
    W32(c.esi + 0x5CCu, c.xmm[0].u[0]);  // 00026BF4 movss [esi+0x5CC], xmm0
    W32(c.esi + 0x5D0u, c.xmm[0].u[0]);  // 00026BFC movss [esi+0x5D0], xmm0
    W32(c.esi + 0x5D4u, c.eax);  // 00026C04 mov [esi+0x5D4], eax
    W32(c.esi + 0x5E0u, c.xmm[0].u[0]);  // 00026C0A movss [esi+0x5E0], xmm0
    W32(c.esi + 0x5DCu, c.xmm[0].u[0]);  // 00026C12 movss [esi+0x5DC], xmm0
    W32(c.esi + 0x5D8u, c.xmm[0].u[0]);  // 00026C1A movss [esi+0x5D8], xmm0
    W32(c.esi + 0x5E4u, c.eax);  // 00026C22 mov [esi+0x5E4], eax
    W32(c.esi + 0x5E8u, c.eax);  // 00026C28 mov [esi+0x5E8], eax
    W32(c.esi + 0x5ECu, c.xmm[0].u[0]);  // 00026C2E movss [esi+0x5EC], xmm0
    W32(c.esi + 0x5F0u, c.eax);  // 00026C36 mov [esi+0x5F0], eax
    W32(c.esi + 0x5F4u, c.eax);  // 00026C3C mov [esi+0x5F4], eax
    W32(c.esi + 0x5F8u, c.eax);  // 00026C42 mov [esi+0x5F8], eax
    W32(c.esi + 0x5FCu, c.xmm[0].u[0]);  // 00026C48 movss [esi+0x5FC], xmm0
    W32(c.esi + 0x600u, c.eax);  // 00026C50 mov [esi+0x600], eax
    W32(c.esi + 0x604u, c.eax);  // 00026C56 mov [esi+0x604], eax
    W32(c.esi + 0x610u, c.xmm[0].u[0]);  // 00026C5C movss [esi+0x610], xmm0
    W32(c.esi + 0x60Cu, c.xmm[0].u[0]);  // 00026C64 movss [esi+0x60C], xmm0
    W32(c.esi + 0x608u, c.xmm[0].u[0]);  // 00026C6C movss [esi+0x608], xmm0
    W32(c.esi + 0x61Cu, c.xmm[0].u[0]);  // 00026C74 movss [esi+0x61C], xmm0
    W32(c.esi + 0x618u, c.xmm[0].u[0]);  // 00026C7C movss [esi+0x618], xmm0
    W32(c.esi + 0x614u, c.xmm[0].u[0]);  // 00026C84 movss [esi+0x614], xmm0
    W32(c.esi + 0x620u, c.eax);  // 00026C8C mov [esi+0x620], eax
    W32(c.esi + 0x624u, c.eax);  // 00026C92 mov [esi+0x624], eax
    W32(c.esi + 0x628u, c.eax);  // 00026C98 mov [esi+0x628], eax
    W32(c.esi + 0x62Cu, c.eax);  // 00026C9E mov [esi+0x62C], eax
    W32(c.esi + 0x630u, c.eax);  // 00026CA4 mov [esi+0x630], eax
    W32(c.esi + 0x634u, c.eax);  // 00026CAA mov [esi+0x634], eax
    return Ret(c);  // 00026CB0 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00026670) { Scr_NotifyWithEntityParam(ctx); }
DECOMP_FUNC(00026AE0) { AnimSlotPair_Clear(ctx); }
DECOMP_FUNC(00026B60) { Actor_InitState(ctx); }

// ---- from eng_small2.cpp ----
// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// PathNodes_LinkEntities: for each of 0x540 node slots (eax+0x29fc, 8 bytes each, backwards), the live entity its handle names gets the slot's second word at +0x134
void PathNodes_LinkEntities(X86Context& c) {
    Push(c, c.ebx);  // 0002BF00 push ebx
    Push(c, c.esi);  // 0002BF01 push esi
    c.esi = c.eax;  // 0002BF02 mov esi, eax
    Push(c, c.edi);  // 0002BF04 push edi
    c.esi = c.esi + 0x2A04u;  // 0002BF05 add esi, 0x2A04
    c.edi = 0x540u;  // 0002BF0B mov edi, 0x540
loc_0002BF10:
    c.ecx = R32(c.esi - 0x8u);  // 0002BF10 mov ecx, [esi-0x08]
    c.esi = c.esi - 0x8u;  // 0002BF13 sub esi, 0x08
    if (c.ecx == 0) goto loc_0002BF48;  // 0002BF18 jz 0x0002BF48
    c.eax = c.ecx;  // 0002BF1A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0002BF1C and eax, 0xFFF
    c.edx = 0u;  // 0002BF21 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0002BF3F;  // 0002BF28 jnl 0x0002BF3F
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0002BF2A mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0002BF31 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0002BF3F;  // 0002BF36 jnz 0x0002BF3F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0002BF38 mov edx, [eax*8+0x97A968]
loc_0002BF3F:
    c.eax = R32(c.esi + 0x4u);  // 0002BF3F mov eax, [esi+0x04]
    W32(c.edx + 0x134u, c.eax);  // 0002BF42 mov [edx+0x134], eax
loc_0002BF48:
    c.edi = c.edi - 1u;  // 0002BF48 dec edi
    if (c.edi != 0) goto loc_0002BF10;  // 0002BF49 jnz 0x0002BF10
    c.edi = Pop(c);  // 0002BF4B pop edi
    c.esi = Pop(c);  // 0002BF4C pop esi
    c.ebx = Pop(c);  // 0002BF4D pop ebx
    return Ret(c);  // 0002BF4E ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0002BF00) { PathNodes_LinkEntities(ctx); }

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

// G_EntUpdateLinkTag (002BE510): (EBX entity, ECX tag name): the tag index of the entity it is linked to looked up
// again; unlinked when the tag is gone (in: EBX, ECX)
void G_EntUpdateLinkTag(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x3CCu);
    c.eax = R32(c.edi + 0x8u);
    if (c.eax == 0) goto loc_002BE582;
    if (c.ecx == 0) goto loc_002BE576;
    Push(c, c.esi);
    W32(c.esp + 0x8u, c.eax);
    c.ecx = c.esp + 0x8u;
    c.eax = c.esp + 0xCu;
    c.esi = 0x95FE00u;
    CallAt(c, 0x00014E40, 0x002BE53C);
    c.eax = R32(c.esp + 0xCu);
    if (c.eax != R32(0x95FE08u)) {
        c.edx = c.eax + 0xCu;
        goto loc_002BE54F;
    }
    c.edx = 0u;
loc_002BE54F:
    CallAt(c, 0x00292FE0, 0x002BE554);
    c.esi = c.eax;
    c.eax = R32(c.edi);
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002BE567);
        goto loc_002BE56C;
    }
    c.eax = c.eax | 0xFFFFFFFFu;
loc_002BE56C:
    ua = (c.eax & 0xFFFF);
    W16(c.edi + 0xCu, uint16_t((c.eax & 0xFFFF)));
    c.esi = Pop(c);
    if (int16_t(ua) >= 0) goto loc_002BE588;
loc_002BE576:
    c.eax = c.ebx;
    CallAt(c, 0x002B7900, 0x002BE57D);
    c.edi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002BE582:
    W16(c.edi + 0xCu, uint16_t(0xFFFFu));
loc_002BE588:
    c.edi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_ClearCheckpoint (002CDBC0): the checkpoint data cleared: script strings, cvars, lists and vectors (in: ECX, EDI)
void G_ClearCheckpoint(X86Context& c) {
    Push(c, c.ecx);
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    c.ebx = 0u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ecx = c.edi + 0x558u;
    W8(c.edi + 0x390u, uint8_t((c.ebx & 0xFF)));
    W8(c.edi, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x554u, c.ebx);
    W32(c.edi + 0x34Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x594u, c.ebx);
    CallAt(c, 0x0011D660, 0x002CDBF0);
    c.ebp = 0x1u;
    Push(c, c.ebp);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    CallAt(c, 0x0029C030, 0x002CDC05);
    W32(c.edi + 0x4u, c.ebx);
    c.eax = 0u;
    c.ecx = c.edi + 0x20u;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    c.edx = 0u;
    c.eax = c.edi + 0x38u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    c.esp = c.esp + 0xCu;
    c.esi = c.edi + 0x570u;
    W32(c.eax + 0x14u, c.edx);
    CallAt(c, 0x00015810, 0x002CDC42);
    c.ecx = R32(c.edi + 0x574u);
    Push(c, 0x9u);
    c.edx = c.edi + 0x57Cu;
    c.eax = c.esp + 0x10u;
    W32(c.esp + 0x10u, c.ecx);
    CallAt(c, 0x000209C0, 0x002CDC5D);
    c.esi = c.edi + 0x354u;
    W32(c.edi + 0x58Cu, c.ebp);
    W32(c.edi + 0x590u, c.ebp);
    CallAt(c, 0x00015810, 0x002CDC74);
    c.edx = R32(c.edi + 0x358u);
    W32(c.esp + 0xCu, c.edx);
    Push(c, 0x9u);
    c.edx = c.edi + 0x360u;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x000209C0, 0x002CDC8F);
    c.esi = Pop(c);
    W32(c.edi + 0x370u, c.ebp);
    W32(c.edi + 0x374u, c.ebp);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_DObjCreateForEnt (002E3670): an entity's DObj allocated, built and created; the entity queued for removal when
// there is no memory (in: EDI)
void G_DObjCreateForEnt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) goto loc_002E36E9;
    c.eax = R32(c.edi + 0x220u);
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    if (ua == ub) goto loc_002E36AF;
    if (int32_t(c.eax) < 0) goto loc_002E369B;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002E369B;
    c.ecx = R32(0x95F638u);
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_002E369D;
loc_002E369B:
    c.eax = 0u;
loc_002E369D:
    Push(c, 0xA0u);
    Push(c, 0x10u);
    c.ecx = c.eax;
    CallAt(c, 0x0028C0F0, 0x002E36AB);
    if (c.eax != 0) goto loc_002E36BE;
loc_002E36AF:
    Push(c, 0xA0u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x002E36BB);
    c.esp = c.esp + 0x8u;
loc_002E36BE:
    c.esi = c.eax;
    if (c.esi != 0) {
        c.eax = R32(c.edi + 0x220u);
        CallAt(c, 0x0023AFF0, 0x002E36CF);
        goto loc_002E36D3;
    }
    c.eax = 0u;
loc_002E36D3:
    W32(c.edi + 0x22Cu, c.eax);
    c.eax = R32(c.edi + 0x224u);
    Push(c, c.eax);
    CallAt(c, 0x0024CB10, 0x002E36E5);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
loc_002E36E9:
    c.edx = R32(c.edi + 0x22Cu);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    CallAt(c, 0x00245FF0, 0x002E3706);
    c.ecx = R32(c.edi + 0x22Cu);
    c.esp = c.esp + 0x8u;
    W32(c.ecx + 0x88u, c.edi);
    return Ret(c, 0x10);
}

// G_EntLinkToWithOffset (002E44B0): an entity linked to another's tag, with an origin and angle offset turned into an
// axis (in: EAX, EDX, ECX)
void G_EntLinkToWithOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x18u);
    c.esi = c.edx;
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x002DF740, 0x002E44C2);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    c.edx = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esi + 0x3CCu);
    Push(c, c.edi);
    c.ebx = c.ebp + 0x10u;
    Push(c, c.ebx);
    c.esi = c.ebx + 0x18u;
    Push(c, c.edx);
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x002A2AF0, 0x002E44EC);
    c.xmm[0] = X86Xmm{};
    c.eax = R32(c.esp + 0x2Cu);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax);
    W32(c.ebp + 0x34u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    c.esp = c.esp + 0x8u;
    W32(c.ebp + 0x38u, c.edx);
    c.eax = R32(c.eax + 0x8u);
    c.edi = Pop(c);
    W32(c.ebp + 0x3Cu, c.eax);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002BE510) { decomp::G_EntUpdateLinkTag(ctx); }
DECOMP_FUNC(002CDBC0) { decomp::G_ClearCheckpoint(ctx); }
DECOMP_FUNC(002E3670) { decomp::G_DObjCreateForEnt(ctx); }
DECOMP_FUNC(002E44B0) { decomp::G_EntLinkToWithOffset(ctx); }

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

// G_EntityDrawnThisFrame (002A8010): 1 when the entity's model (+0x250) was stamped this frame (+0xFC against
// 0x985414), else 0 (in: EAX)
void G_EntityDrawnThisFrame(X86Context& c) {
    c.eax = R32(c.eax + 0x250u);
    if (c.eax != 0) {
        c.edx = R32(c.eax + 0xFCu);
        c.eax = R32(0x985414u);
        c.ecx = 0u;
        SetLow8(c.ecx, (c.edx == c.eax) ? 1u : 0u);
        SetLow8(c.eax, (c.ecx & 0xFF));
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// G_TeamsDiffer (002A8040): 1 when neither sentient's team (+0x244, its +4) is 3 and the two differ, else 0 (in:
// EAX, EDX)
void G_TeamsDiffer(X86Context& c) {
    c.ecx = R32(c.eax + 0x244u);
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0x3u) goto loc_002A8066;
    c.ecx = R32(c.edx + 0x244u);
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx == 0x3u) goto loc_002A8066;
    c.edx = 0u;
    SetLow8(c.edx, (c.eax != c.ecx) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_002A8066:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// G_EntityTypeName (002A8070): the name of the entity's type (first byte, below 0x11) from 0x8D5090, else a warning
// text (in: EAX)
void G_EntityTypeName(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax)));
    if ((c.eax & 0xFF) < 0x11u) {
        c.ecx = (c.eax & 0xFF);
        c.eax = R32(c.ecx * 4 + 0x8D5090u);
        return Ret(c);
    }
    c.eax = 0x832838u;
    return Ret(c);
}

// G_IsLinkedTo (002A8150): 1 when the entity's link (+0x3CC) points at the argument, else 0 (in: EAX)
void G_IsLinkedTo(X86Context& c) {
    c.eax = R32(c.eax + 0x3CCu);
    if (c.eax == 0) goto loc_002A8168;
    c.ecx = R32(c.eax);
    if (c.ecx != R32(c.esp + 0x4u)) goto loc_002A8168;
    c.eax = 0x1u;
    return Ret(c);
loc_002A8168:
    c.eax = 0u;
    return Ret(c);
}

// G_CopySoundParams (002A8200): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A copied from ecx to eax
// (in: ECX, EAX)
void G_CopySoundParams(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);
    W32(c.eax + 0x10u, c.edx);
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x18u)));
    W16(c.eax + 0x18u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x14u);
    W32(c.eax + 0x14u, c.edx);
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x1Au)));
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c);
}

// G_SetSoundParam18ForSlot (002A8220): the +0x18 float of slot ecx in the current table (0x928588) set from xmm0
// (in: ECX, XMM0)
void G_SetSoundParam18ForSlot(X86Context& c) {
    c.eax = R32(0x928588u);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_ClearSoundParams (002A8240): the sound fields +0x10, +0x14 and the shorts +0x18, +0x1A of eax cleared (in: EAX)
void G_ClearSoundParams(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.ecx = 0u;
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W16(c.eax + 0x18u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    W16(c.eax + 0x1Au, uint16_t((c.ecx & 0xFFFF)));
    return Ret(c);
}

// G_GetSoundParam14Reg (002A82E0): the +0x14 float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam14Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D14u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// G_GetSoundParam00Reg (002A8300): the first float of slot eax in ecx's table, 0.0 for none (in: EAX, ECX)
void G_GetSoundParam00Reg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D00u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// ToggleByte1A4 (002A8DD0): the flag byte +0x1A4 of eax toggled (in: ECX, EAX)
void ToggleByte1A4(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1A4u)));
    SetLow8(c.ecx, ((c.ecx & 0xFF) == 0) ? 1u : 0u);
    W8(c.eax + 0x1A4u, uint8_t((c.ecx & 0xFF)));
    return Ret(c);
}

// AxisMultiplyVec (002A8EE0): the vector at eax through the axis rows at ecx+0xC, +0x18, +0x24, into edx (in: ECX,
// EAX, EDX)
void AxisMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisInvTransformPoint (002A8F60): the point at edx less the origin at eax through the axis rows at eax+0xC, into
// ecx (in: EDX, EAX, ECX)
void AxisInvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    LoadSS(c, 4, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x18u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x2Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x28u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// G_ClearField34C (002AC700): +0x34C of eax set to 0.0 and 1 returned in al (in: EAX)
void G_ClearField34C(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// G_IsBelowRank (002AC710): 1 when the rank byte of eax's +0xC8 (0 when out of range) in ecx's table (+0x44, +0x40)
// is below the argument's +0x594, else 0 (ret 4) (in: EAX, ECX)
void G_IsBelowRank(X86Context& c) {
    c.eax = R32(c.eax + 0xC8u);
    if (c.eax >= R32(c.ecx + 0x40u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x44u);
    c.edx = uint32_t(R8(c.ecx + c.eax * 1));
    c.eax = R32(c.esp + 0x4u);
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(R32(c.eax + 0x594u))) ? 1u : 0u);
    return Ret(c, 0x4);
}

// G_AddEventToClient (002AE9D0): for a client (+0x23C) and a set ecx: the event byte cl and the argument byte into
// the ring of four (+0xC8, +0xD8; counter +0xC4) (in: EAX, ECX)
void G_AddEventToClient(X86Context& c) {
    c.eax = R32(c.eax + 0x23Cu);
    if (c.eax == 0) goto loc_002AEA0C;
    if (c.ecx == 0) goto loc_002AEA0C;
    c.edx = R32(c.eax + 0xC4u);
    c.ecx = (c.ecx & 0xFF);
    c.edx = c.edx & 0x3u;
    W32(c.eax + c.edx * 4 + 0xC8u, c.ecx);
    c.edx = R32(c.eax + 0xC4u);
    c.ecx = uint32_t(R8(c.esp + 0x4u));
    c.edx = c.edx & 0x3u;
    W32(c.eax + c.edx * 4 + 0xD8u, c.ecx);
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);
loc_002AEA0C:
    return Ret(c);
}

// G_SetSoundParam18Reg (002AEBD0): the current table (0x928588) set to eax and the +0x18 float of slot ecx from xmm0
// (in: EAX, ECX, XMM0)
void G_SetSoundParam18Reg(X86Context& c) {
    W32(0x928588u, c.eax);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_ResetSoundParamsReg (002AEC80): the record of slot eax in ecx's table, when set: its two floats from xmm0 and
// its two shorts cleared (in: EAX, ECX, XMM0)
void G_ResetSoundParamsReg(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    c.ecx = 0u;
    if ((c.eax & 0xFFFF) != (c.ecx & 0xFFFF)) {
        c.eax = (c.eax & 0xFFFF);
        c.eax = c.eax + c.eax * 2;
        c.eax = c.eax << 4u;
        c.eax = c.eax + 0x965D00u;
        W32(c.eax, c.xmm[0].u[0]);
        W16(c.eax + 0x8u, uint16_t((c.ecx & 0xFFFF)));
        W32(c.eax + 0x4u, c.xmm[0].u[0]);
        W16(c.eax + 0xAu, uint16_t((c.ecx & 0xFFFF)));
    }
    return Ret(c);
}

// G_GetDObjFirst (002AF620): the first word of the entity's DObj (+0x22C) (in: EAX)
void G_GetDObjFirst(X86Context& c) {
    c.ecx = R32(c.eax + 0x22Cu);
    c.eax = R32(c.ecx);
    return Ret(c);
}

// G_GetDObjMappedRecord (002AF630): the record of the DObj's first mapped index (+0x60) in its list (+0x20), 0 with
// no list (in: EAX)
void G_GetDObjMappedRecord(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
    return Ret(c);
}

// G_GetDObjNumModels (002AF650): the byte +0x2F of the entity's DObj (in: EAX)
void G_GetDObjNumModels(X86Context& c) {
    c.ecx = R32(c.eax + 0x22Cu);
    c.eax = uint32_t(R8(c.ecx + 0x2Fu));
    return Ret(c);
}

// G_UpdateDObjSkeleton (002AF670): DObj_UpdateSkeletons of the entity's DObj when it has one (in: EAX)
void G_UpdateDObjSkeleton(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x002DF880, 0x002AF680);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// G_UpdateTimeOfDay (002AF780): the level time of day (hours, minutes, seconds, ms at 0x8DCE58) advanced by the
// frame time (0x8DDAA8 less 0x95FD14), capped at 86400, and split back (0x2A8890)
void G_UpdateTimeOfDay(X86Context& c) {
    c.eax = R32(0x8DCE64u);
    c.ecx = R32(0x8DCE60u);
    LoadSS(c, 1, R32(0x8DDAA8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x95FD14u);
    c.eax = c.eax + c.eax * 2;
    c.edx = c.ecx + c.eax * 8;
    c.ecx = R32(0x8DCE5Cu);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x3Cu));
    c.eax = R32(0x8DCE58u);
    c.edx = c.edx + c.ecx;
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x3Cu));
    c.edx = c.edx + c.eax;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83ED5Cu));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
    }
    Push(c, 0x8DCE64u);
    Push(c, 0x8DCE60u);
    Push(c, 0x8DCE5Cu);
    Push(c, 0x8DCE58u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    CallAt(c, 0x002A8890, 0x002AF7EB);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_GetBoneParent (002B7590): DObj_GetBoneParent of the entity's DObj and bone eax (in: ECX)
void G_GetBoneParent(X86Context& c) {
    c.edx = R32(c.ecx + 0x22Cu);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x0023A2A0, 0x002B759D);
    return Ret(c);
}

// G_RunNotifyCallbacks (002B75A0): the entity's notify callbacks run when it has any (+0x234) (ret 4) (in: EAX)
void G_RunNotifyCallbacks(X86Context& c) {
    c.ecx = R32(c.eax + 0x234u);
    if (c.ecx != 0) {
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x002B6DE0, 0x002B75B6);
    }
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8010) { decomp::G_EntityDrawnThisFrame(ctx); }
DECOMP_FUNC(002A8040) { decomp::G_TeamsDiffer(ctx); }
DECOMP_FUNC(002A8070) { decomp::G_EntityTypeName(ctx); }
DECOMP_FUNC(002A8150) { decomp::G_IsLinkedTo(ctx); }
DECOMP_FUNC(002A8200) { decomp::G_CopySoundParams(ctx); }
DECOMP_FUNC(002A8220) { decomp::G_SetSoundParam18ForSlot(ctx); }
DECOMP_FUNC(002A8240) { decomp::G_ClearSoundParams(ctx); }
DECOMP_FUNC(002A82E0) { decomp::G_GetSoundParam14Reg(ctx); }
DECOMP_FUNC(002A8300) { decomp::G_GetSoundParam00Reg(ctx); }
DECOMP_FUNC(002A8DD0) { decomp::ToggleByte1A4(ctx); }
DECOMP_FUNC(002A8EE0) { decomp::AxisMultiplyVec(ctx); }
DECOMP_FUNC(002A8F60) { decomp::AxisInvTransformPoint(ctx); }
DECOMP_FUNC(002AC700) { decomp::G_ClearField34C(ctx); }
DECOMP_FUNC(002AC710) { decomp::G_IsBelowRank(ctx); }
DECOMP_FUNC(002AE9D0) { decomp::G_AddEventToClient(ctx); }
DECOMP_FUNC(002AEBD0) { decomp::G_SetSoundParam18Reg(ctx); }
DECOMP_FUNC(002AEC80) { decomp::G_ResetSoundParamsReg(ctx); }
DECOMP_FUNC(002AF620) { decomp::G_GetDObjFirst(ctx); }
DECOMP_FUNC(002AF630) { decomp::G_GetDObjMappedRecord(ctx); }
DECOMP_FUNC(002AF650) { decomp::G_GetDObjNumModels(ctx); }
DECOMP_FUNC(002AF670) { decomp::G_UpdateDObjSkeleton(ctx); }
DECOMP_FUNC(002AF780) { decomp::G_UpdateTimeOfDay(ctx); }
DECOMP_FUNC(002B7590) { decomp::G_GetBoneParent(ctx); }
DECOMP_FUNC(002B75A0) { decomp::G_RunNotifyCallbacks(ctx); }

// ---- from fe_small.cpp ----
// Small methods of the front end's and the HUD's C++ objects (elements, texts, menu items, menus, dialogs, HUD
// components): getters and setters of single fields, the forwarding of a call to an owned object's vtable, alignment
// and focus setters, and a few wrappers that pass their arguments on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: every register the game's code sets is set the same way, pushes land where the
// game's do, calls are made at the game's stack depth with its return addresses, and tail jumps stay tail jumps (the
// callee returns straight to the caller). The objects are thiscall (ecx); a few of the game's helpers take the object
// in esi, eax or edi.
namespace decomp {
namespace {

uint32_t R32_fe_small(uint32_t a) { return kernel::R32(a); }

// XModel_GetLodParts (eax the model): +0x220, or when it is -1 the default model's (+0x34 of 0x95f638)
void XModel_GetLodParts(X86Context& c) {
    c.eax = R32_fe_small(c.eax + 0x220);
    if (c.eax == 0xFFFFFFFFu) {
        c.ecx = R32_fe_small(0x0095F638);
        c.eax = R32_fe_small(c.ecx + 0x34);
    }
    c.esp += 4;
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000142A0) { XModel_GetLodParts(ctx); }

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

constexpr uint32_t kLevelTime = 0x0098540C;  // level.time

// G_AnimTreeAlloc (size): the hunk allocation (0x42c20) under the anim tree's names and tag 0x304
void G_AnimTreeAlloc(X86Context& c) {
    c.eax = R32(c.esp + 4);
    Push(c, 0x304);
    Push(c, 0x0083A484);
    Push(c, 0x0083534C);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x0024A069);
    c.esp += 0x10;
    Ret(c);
}

// G_ActorClampLethalDamage (eax damage, ecx entity): with damage, 0x1fd7f0 on the entity's actor (+0x240 in edi), 0
// without one
void G_ActorClampLethalDamage(X86Context& c) {
    if (c.eax == 0) return Ret(c);
    Push(c, c.edi);
    c.edi = R32(c.ecx + 0x240);
    if (c.edi != 0) {
        CallAt(c, 0x001FD7F0, 0x0024ADE5);
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = 0;
    c.edi = Pop(c);
    Ret(c);
}

// Use_Multi (self, other, activator): multi_trigger (0x249a40: esi self, eax activator)
void Use_Multi(X86Context& c) {
    c.eax = R32(c.esp + 0x0C);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    CallAt(c, 0x00249A40, 0x0024B61E);
    c.esi = Pop(c);
    Ret(c);
}

// G_FreeStringTable (keep): when the table is up (0x95f5a0 = 1), its memory (0x95f59c) freed (0x428d0) unless
// kept, and the table marked down
void G_FreeStringTable(X86Context& c) {
    if (R32(0x0095F5A0) == 1) {
        c.eax = R32(c.esp + 4);
        if (c.eax == 0) {
            c.eax = R32(0x0095F59C);
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x0024B63C);
            c.esp += 4;
            W32(0x0095F59C, 0);
        }
        W32(0x0095F5A0, 0);
    }
    Ret(c);
}

// AnimTree_RootHandle (eax tree): a word pair, 0 below and above the tree's index in the anim list ((+8 minus the
// list's base) / 12)
void AnimTree_RootHandle(X86Context& c) {
    Push(c, c.ecx);
    c.eax = R32(c.eax + 8);
    c.ecx = R32(0x0095F524);
    c.ecx = R32(c.ecx + 4);
    c.eax -= R32(c.ecx + 4);
    c.ecx = c.eax;
    const int64_t p = int64_t(int32_t(0x2AAAAAAB)) * int64_t(int32_t(c.ecx));
    c.eax = uint32_t(uint64_t(p));
    c.edx = uint32_t(uint64_t(p) >> 32);
    c.edx = uint32_t(int32_t(c.edx) >> 1);
    c.eax = c.edx >> 31;
    c.eax += c.edx;
    W16(c.esp, 0);
    W16(c.esp + 2, uint16_t(c.eax));
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    Ret(c);
}

// Artillery_Drop (entity): thinks again in 30 s with event 8, its origin raised (0x83eb9c) and copied to the
// trajectory base (+0x20), trajectory type 2 from 50 ms ago
void Artillery_Drop(X86Context& c) {
    c.eax = R32(kLevelTime);
    c.ecx = c.eax + 0x7530;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    W32(c.eax + 0x32C, 8);
    LoadSS(c, 0, R32(c.eax + 0x148));
    LoadSS(c, 1, R32(c.eax + 0x140));
    LoadSS(c, 2, R32(c.eax + 0x144));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x0083EB9C);
    W32(c.eax + 0x20, c.xmm[1].u[0]);
    W32(c.eax + 0x24, c.xmm[2].u[0]);
    W32(c.eax + 0x28, c.xmm[0].u[0]);
    W32(c.eax + 0x140, c.xmm[1].u[0]);
    W32(c.eax + 0x144, c.xmm[2].u[0]);
    W32(c.eax + 0x148, c.xmm[0].u[0]);
    W32(c.eax + 0x14, 2);
    c.edx = R32(kLevelTime);
    c.edx += 0xFFFFFFCEu;
    W32(c.eax + 0x18, c.edx);
    Ret(c);
}

// G_PlayerCanUseTurret (ecx turret, edx player): 1 when the turret is free (its +0x23c part without flag 0x100000
// in +0xc0, no user at +0x1a0), the player holds nothing (+0x1a0), is not above 0x83eb20 at +0x2fc, has health
// (+0x350) and flag bit 21 of +0x134
void G_PlayerCanUseTurret(X86Context& c) {
    c.eax = R32(c.ecx + 0x23C);
    if (c.eax != 0 && (R32(c.eax + 0xC0) & 0x100000) == 0) {
        c.eax = R32(c.ecx + 0x1A0);
        if (c.eax == 0) {
            c.eax = R32(c.edx + 0x1A0);
            if (c.eax == 0) {
                LoadSS(c, 0, R32(c.edx + 0x2FC));
                if (!(c.xmm[0].f[0] > F(0x0083EB20))) {
                    c.eax = R32(c.edx + 0x350);
                    if (int32_t(c.eax) > 0) {
                        c.eax = R32(c.edx + 0x134);
                        c.eax >>= 0x15;
                        c.eax &= 1;
                        return Ret(c);
                    }
                }
            }
        }
    }
    c.eax = 0;
    Ret(c);
}

// hurt_think (entity): thinks next frame; on into 0x2be420 once the level time is past its +0x384
void hurt_think(X86Context& c) {
    c.eax = R32(kLevelTime);
    c.ecx = c.eax + 1;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    c.xmm[0].f[0] = float(int32_t(R32(kLevelTime)));
    if (c.xmm[0].f[0] > F(c.eax + 0x384)) {
        W32(c.esp + 4, c.eax);
        return Jump(c, 0x002BE420);
    }
    Ret(c);
}

// G_SyncRegisteredItems: 0x985414 the level time; on into 0x250010 when 0x986004 is set
void G_SyncRegisteredItems(X86Context& c) {
    c.eax = R32(kLevelTime);
    W32(0x00985414, c.eax);
    c.eax = R32(0x00986004);
    if (c.eax != 0) return Jump(c, 0x00250010);
    Ret(c);
}

// Die_ForwardToOwner (self, inflictor, attacker, damage, mod, weapon, dir, hitloc, ...): Pain_ForwardToOwner
// (0x250b70) with the self, attacker, inflictor, the self's origin (+0x140), the damage and two later arguments
void Die_ForwardToOwner(X86Context& c) {
    c.eax = R32(c.esp + 0x24);
    c.ecx = R32(c.esp + 0x20);
    c.edx = R32(c.esp + 0x14);
    Push(c, c.eax);
    c.eax = R32(c.esp + 8);
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1C);
    c.ecx = c.eax + 0x140;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1C);
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x00250B70, 0x0025172A);
    c.esp += 0x1C;
    Ret(c);
}

// Touch_TriggerNotify (self, other): 0x250cf0 (eax self) with the other
void Touch_TriggerNotify(X86Context& c) {
    c.eax = R32(c.esp + 8);
    Push(c, c.eax);
    c.eax = R32(c.esp + 8);
    CallAt(c, 0x00250CF0, 0x0025229E);
    c.ecx = Pop(c);
    Ret(c);
}

// Touch_FriendlyChain (self, other): 0x2c0480 (ecx the other's sentient +0x244) with the path nodes (0x95f4f4) and
// the self's +0x26c, then the trigger notify (0x250cf0)
void Touch_FriendlyChain(X86Context& c) {
    c.ecx = R32(0x0095F4F4);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10);
    c.eax = c.esi + 0x26C;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x244);
    CallAt(c, 0x002C0480, 0x002524B3);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x002524BB);
    c.esp += 4;
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

// Touch_Multi (self, other): the trigger notify (0x250cf0), then multi_trigger (0x249a40: esi self, eax other)
void Touch_Multi(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10);
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x002524E2);
    c.esp += 4;
    c.eax = c.edi;
    CallAt(c, 0x00249A40, 0x002524EC);
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024A050) { decomp::G_AnimTreeAlloc(ctx); }
DECOMP_FUNC(0024ADD0) { decomp::G_ActorClampLethalDamage(ctx); }
DECOMP_FUNC(0024B610) { decomp::Use_Multi(ctx); }
DECOMP_FUNC(0024B620) { decomp::G_FreeStringTable(ctx); }
DECOMP_FUNC(0024B860) { decomp::AnimTree_RootHandle(ctx); }
DECOMP_FUNC(0024C800) { decomp::Artillery_Drop(ctx); }
DECOMP_FUNC(0024DC10) { decomp::G_PlayerCanUseTurret(ctx); }
DECOMP_FUNC(0024F520) { decomp::hurt_think(ctx); }
DECOMP_FUNC(002512B0) { decomp::G_SyncRegisteredItems(ctx); }
DECOMP_FUNC(00251700) { decomp::Die_ForwardToOwner(ctx); }
DECOMP_FUNC(00252290) { decomp::Touch_TriggerNotify(ctx); }
DECOMP_FUNC(00252490) { decomp::Touch_FriendlyChain(ctx); }
DECOMP_FUNC(002524D0) { decomp::Touch_Multi(ctx); }

// ---- from g_freeent.cpp ----
// G_FreeEntityContents (0x2EDA30): everything an entity holds released before its slot is freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// G_FreeEntityContents (ecx the entity, thiscall): what the entity holds released in turn: its script object (flag
// 0x1000 of +0x2A4, 0x2c5ef0), its place in the actor block lists (0x1fb7f0), its memory block (+0x3D4, Z_Free) and
// those of the entities linked to it (+0x3D0, each unlinked by 0x2b7900), its physics (0x231670); with a model
// (+0x22C) its DObj (0x240ce0), ragdoll (+0x238, 0x2348e0) and anim object (0x231b0) and its place in the entity
// list (0x24cab0); unlinked from the world (+0xD0 cleared, SV_UnlinkEntity); its anim tree (+0x254) queued for
// clearing (0x987070 list, 0x2ced30); 0x206360 for +0x240; as a sentient (+0x244) removed from the sentients and its
// field strings freed, its +0x5C set from the decremented count at 0x95F420; otherwise every reference to it
// cleared (G_ClearEntityReferences), every actor's turret (+0x136C, Actor_LeaveTurret) and +0x1310 that point to it
// let go, and the first team's sentient list (0x985378, 33 of 0x60) cleared of it; a corpse (type 13) clears its
// g_actorCorpses slot (0x9881C8, 16 of 0x1C; slot 0 when it has none); a turret user (+0x24C, 0x25cc60) and a
// vehicle (+0x248, 0x26a230) released; +0x428 handed to the hook at [0x95F49C]+0x808; with flag 0x200000 its handle
// taken out of the list at 0x960070; its handle freed (0x97A968 table: serial bumped, free bit set) and its number's
// slot at 0x97D370 cleared; its +0xC4 counter bumped; its models (+0x22C, +0x450, +0x454, +0x250) freed to the
// memory context of its level (+0x220, -1 the current one: 0x95F638) or with Z_Free; its +0x230 and +0x234 objects
// to the small heaps at 0x95F570 and 0x95F568; and its 15 script strings (+0x25C to +0x40C) released, the last by a
// jump into ScriptString_Release
void G_FreeEntityContents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002EDA30 push ebp
    c.ebp = c.ecx;  // 002EDA31 mov ebp, ecx
    c.eax = R32(c.ebp + 0x2A4u);  // 002EDA33 mov eax, [ebp+0x2A4]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x10u;
    Push(c, c.esi);  // 002EDA3C push esi
    Push(c, c.edi);  // 002EDA3D push edi
    if ((ua & ub) != 0) {  // 002EDA3E jz 0x002EDA4D
        c.esi = R32(0x95F4F4u);  // 002EDA40 mov esi, [0x0095F4F4]
        c.eax = c.ebp;  // 002EDA46 mov eax, ebp
        CallAt(c, 0x002C5EF0, 0x002EDA4D);  // 002EDA48 call 0x002C5EF0
    }
    Push(c, c.ebx);  // 002EDA4D push ebx
    c.ebx = c.ebp;  // 002EDA4E mov ebx, ebp
    c.esi = 0x98AA90u;  // 002EDA50 mov esi, 0x98AA90
    CallAt(c, 0x001FB7F0, 0x002EDA5A);  // 002EDA55 call 0x001FB7F0
    c.eax = R32(c.ebp + 0x3D4u);  // 002EDA5A mov eax, [ebp+0x3D4]
    c.ebx = 0u;  // 002EDA60 xor ebx, ebx
    if (c.eax != c.ebx) {  // 002EDA64 jz 0x002EDA75
        Push(c, c.eax);  // 002EDA66 push eax
        CallAt(c, 0x000428D0, 0x002EDA6C);  // 002EDA67 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002EDA6C add esp, 0x04
        W32(c.ebp + 0x3D4u, c.ebx);  // 002EDA6F mov [ebp+0x3D4], ebx
    }
    c.eax = c.ebp;  // 002EDA75 mov eax, ebp
    CallAt(c, 0x002B7900, 0x002EDA7C);  // 002EDA77 call 0x002B7900
    if (R32(c.ebp + 0x3D0u) == c.ebx) goto loc_002EDABE;  // 002EDA82 jz 0x002EDABE
    // 002EDA84 jmp 0x002EDA90 (to the next instruction)
loc_002EDA90:
    c.esi = R32(c.ebp + 0x3D0u);  // 002EDA90 mov esi, [ebp+0x3D0]
    c.eax = R32(c.esi + 0x3D4u);  // 002EDA96 mov eax, [esi+0x3D4]
    if (c.eax != c.ebx) {  // 002EDA9E jz 0x002EDAAF
        Push(c, c.eax);  // 002EDAA0 push eax
        CallAt(c, 0x000428D0, 0x002EDAA6);  // 002EDAA1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002EDAA6 add esp, 0x04
        W32(c.esi + 0x3D4u, c.ebx);  // 002EDAA9 mov [esi+0x3D4], ebx
    }
    c.eax = c.esi;  // 002EDAAF mov eax, esi
    CallAt(c, 0x002B7900, 0x002EDAB6);  // 002EDAB1 call 0x002B7900
    if (R32(c.ebp + 0x3D0u) != c.ebx) goto loc_002EDA90;  // 002EDABC jnz 0x002EDA90
loc_002EDABE:
    c.eax = c.ebp;  // 002EDABE mov eax, ebp
    CallAt(c, 0x00231670, 0x002EDAC5);  // 002EDAC0 call 0x00231670
    c.edi = R32(c.ebp + 0x22Cu);  // 002EDAC5 mov edi, [ebp+0x22C]
    if (c.edi != c.ebx) {  // 002EDACD jz 0x002EDB17
        c.ebx = 0u;  // 002EDACF xor ebx, ebx
        Push(c, c.ebx);  // 002EDAD1 push ebx
        CallAt(c, 0x00240CE0, 0x002EDAD7);  // 002EDAD2 call 0x00240CE0
        c.esi = R32(c.ebp + 0x238u);  // 002EDAD7 mov esi, [ebp+0x238]
        c.esp = c.esp + 0x4u;  // 002EDADD add esp, 0x04
        if (c.esi != c.ebx) {  // 002EDAE2 jz 0x002EDAEF
            CallAt(c, 0x002348E0, 0x002EDAE9);  // 002EDAE4 call 0x002348E0
            W32(c.ebp + 0x238u, c.ebx);  // 002EDAE9 mov [ebp+0x238], ebx
        }
        c.edi = R32(c.ebp + 0x22Cu);  // 002EDAEF mov edi, [ebp+0x22C]
        c.esi = R32(c.ebp + 0x220u);  // 002EDAF5 mov esi, [ebp+0x220]
        CallAt(c, 0x000231B0, 0x002EDB00);  // 002EDAFB call 0x000231B0
        c.eax = R32(c.ebp + 0x224u);  // 002EDB00 mov eax, [ebp+0x224]
        Push(c, c.eax);  // 002EDB06 push eax
        W32(c.ebp + 0x22Cu, c.ebx);  // 002EDB07 mov [ebp+0x22C], ebx
        CallAt(c, 0x0024CAB0, 0x002EDB12);  // 002EDB0D call 0x0024CAB0
        c.esp = c.esp + 0x4u;  // 002EDB12 add esp, 0x04
        c.ebx = 0u;  // 002EDB15 xor ebx, ebx
    }
    c.eax = c.ebp + 0xD0u;  // 002EDB17 lea eax, [ebp+0xD0]
    W32(c.eax, c.ebx);  // 002EDB1D mov [eax], ebx
    CallAt(c, 0x002AACB0, 0x002EDB24);  // 002EDB1F call 0x002AACB0
    c.eax = R32(c.ebp + 0x254u);  // 002EDB24 mov eax, [ebp+0x254]
    if (c.eax != c.ebx) {  // 002EDB2C jz 0x002EDB4C
        c.ecx = R32(0x987070u);  // 002EDB2E mov ecx, [0x00987070]
        W32(c.ecx * 4 + 0x987074u, c.eax);  // 002EDB34 mov [ecx*4+0x987074], eax
        W32(0x987070u, R32(0x987070u) + 1u);  // 002EDB3B inc [0x00987070]
        CallAt(c, 0x002CED30, 0x002EDB46);  // 002EDB41 call 0x002CED30
        W32(c.ebp + 0x254u, c.ebx);  // 002EDB46 mov [ebp+0x254], ebx
    }
    c.eax = R32(c.ebp + 0x240u);  // 002EDB4C mov eax, [ebp+0x240]
    if (c.eax != c.ebx) {  // 002EDB54 jz 0x002EDB5B
        CallAt(c, 0x00206360, 0x002EDB5B);  // 002EDB56 call 0x00206360
    }
    c.esi = R32(c.ebp + 0x244u);  // 002EDB5B mov esi, [ebp+0x244]
    if (c.esi != c.ebx) {  // 002EDB63 jz 0x002EDB9C
        c.edx = R32(c.esi);  // 002EDB65 mov edx, [esi]
        CallAt(c, 0x002B7780, 0x002EDB6C);  // 002EDB67 call 0x002B7780
        Push(c, c.esi);  // 002EDB6C push esi
        CallAt(c, 0x00200B50, 0x002EDB72);  // 002EDB6D call 0x00200B50
        c.edx = R32(c.esi);  // 002EDB72 mov edx, [esi]
        W32(c.edx + 0x244u, c.ebx);  // 002EDB74 mov [edx+0x244], ebx
        c.esp = c.esp + 0x4u;  // 002EDB7A add esp, 0x04
        c.ebx = c.esi;  // 002EDB7D mov ebx, esi
        c.eax = 0x82FDC0u;  // 002EDB7F mov eax, 0x82FDC0
        CallAt(c, 0x0024C5A0, 0x002EDB89);  // 002EDB84 call 0x0024C5A0
        c.eax = R32(0x95F420u);  // 002EDB89 mov eax, [0x0095F420]
        c.eax = c.eax - 1u;  // 002EDB8E dec eax
        W32(0x95F420u, c.eax);  // 002EDB8F mov [0x0095F420], eax
        W32(c.esi + 0x5Cu, c.eax);  // 002EDB94 mov [esi+0x5C], eax
        goto loc_002EDC38;  // 002EDB97 jmp 0x002EDC38
    }
    c.edx = c.ebp;  // 002EDB9C mov edx, ebp
    CallAt(c, 0x002B7780, 0x002EDBA3);  // 002EDB9E call 0x002B7780
    c.esi = c.esi | 0xFFFFFFFFu;  // 002EDBA3 or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC0C0, 0x002EDBAB);  // 002EDBA6 call 0x001FC0C0
    c.edi = c.eax;  // 002EDBAB mov edi, eax
    if (c.edi == c.ebx) goto loc_002EDBDE;  // 002EDBAF jz 0x002EDBDE
loc_002EDBB1:
    if (R32(c.edi + 0x136Cu) == c.ebp) {  // 002EDBB7 jnz 0x002EDBC0
        c.esi = c.edi;  // 002EDBB9 mov esi, edi
        CallAt(c, 0x00205EF0, 0x002EDBC0);  // 002EDBBB call 0x00205EF0
    }
    if (R32(c.edi + 0x1310u) == c.ebp) {  // 002EDBC6 jnz 0x002EDBCE
        W32(c.edi + 0x1310u, c.ebx);  // 002EDBC8 mov [edi+0x1310], ebx
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 002EDBCE or esi, 0xFFFFFFFF
    c.eax = c.edi;  // 002EDBD1 mov eax, edi
    CallAt(c, 0x001FC060, 0x002EDBD8);  // 002EDBD3 call 0x001FC060
    c.edi = c.eax;  // 002EDBD8 mov edi, eax
    if (c.edi != c.ebx) goto loc_002EDBB1;  // 002EDBDC jnz 0x002EDBB1
loc_002EDBDE:
    c.esi = R32(0x985378u);  // 002EDBDE mov esi, [0x00985378]
    c.eax = 0u;  // 002EDBE4 xor eax, eax
    c.edx = c.esi + 0x4u;  // 002EDBE6 lea edx, [esi+0x04]
loc_002EDBF0:
    if (int32_t(R32(c.edx + 0x58u)) >= int32_t(c.ebx)) {  // 002EDBF3 jl 0x002EDC02
        c.ecx = R32(c.edx);  // 002EDBF5 mov ecx, [edx]
        c.edi = 0x1u;  // 002EDBF7 mov edi, 0x01
        c.edi = c.edi << (c.ecx & 31);  // 002EDBFC shl edi, cl
        if (c.edi != 0) goto loc_002EDC0D;  // 002EDC00 jnz 0x002EDC0D
    }
    c.eax = c.eax + 1u;  // 002EDC02 inc eax
    c.edx = c.edx + 0x60u;  // 002EDC03 add edx, 0x60
    if (int32_t(c.eax) < int32_t(0x21u)) goto loc_002EDBF0;  // 002EDC09 jl 0x002EDBF0
    goto loc_002EDC38;  // 002EDC0B jmp 0x002EDC38
loc_002EDC0D:
    c.eax = c.eax + c.eax * 2;  // 002EDC0D lea eax, [eax+eax*2]
    c.eax = c.eax << 5u;  // 002EDC10 shl eax, 0x05
    c.eax = c.eax + c.esi;  // 002EDC13 add eax, esi
    if (c.eax == c.ebx) goto loc_002EDC38;  // 002EDC17 jz 0x002EDC38
loc_002EDC20:
    if (R32(c.eax + 0x8u) == c.ebp) {  // 002EDC23 jnz 0x002EDC2C
        W32(c.eax + 0x8u, 0x0u);  // 002EDC25 mov dword ptr [eax+0x08], 0x00
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 002EDC2C or edi, 0xFFFFFFFF
    CallAt(c, 0x001FA510, 0x002EDC34);  // 002EDC2F call 0x001FA510
    if (c.eax != 0) goto loc_002EDC20;  // 002EDC36 jnz 0x002EDC20
loc_002EDC38:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 002EDC38 mov al, byte ptr [ebp]
    c.ebx = 0u;  // 002EDC3B xor ebx, ebx
    if ((c.eax & 0xFF) != 0xDu) goto loc_002EDC6A;  // 002EDC3F jnz 0x002EDC6A
    c.edx = R32(c.ebp + 0x224u);  // 002EDC41 mov edx, [ebp+0x224]
    c.ecx = 0u;  // 002EDC47 xor ecx, ecx
    c.eax = 0x9881C8u;  // 002EDC49 mov eax, 0x9881C8
loc_002EDC50:
    if (R32(c.eax) != c.edx) {  // 002EDC52 jz 0x002EDC61
        c.eax = c.eax + 0x1Cu;  // 002EDC54 add eax, 0x1C
        c.ecx = c.ecx + 1u;  // 002EDC57 inc ecx
        if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_002EDC50;  // 002EDC5D jl 0x002EDC50
        c.ecx = 0u;  // 002EDC5F xor ecx, ecx
    }
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));  // 002EDC61 imul ecx, ecx, 0x1C
    W32(c.ecx + 0x9881C8u, c.ebx);  // 002EDC64 mov [ecx+0x9881C8], ebx
loc_002EDC6A:
    if (R32(c.ebp + 0x24Cu) != c.ebx) {  // 002EDC70 jz 0x002EDC79
        c.edi = c.ebp;  // 002EDC72 mov edi, ebp
        CallAt(c, 0x0025CC60, 0x002EDC79);  // 002EDC74 call 0x0025CC60
    }
    if (R32(c.ebp + 0x248u) != c.ebx) {  // 002EDC7F jz 0x002EDC88
        c.esi = c.ebp;  // 002EDC81 mov esi, ebp
        CallAt(c, 0x0026A230, 0x002EDC88);  // 002EDC83 call 0x0026A230
    }
    c.eax = R32(c.ebp + 0x428u);  // 002EDC88 mov eax, [ebp+0x428]
    if (c.eax == c.ebx) goto loc_002EDCA8;  // 002EDC90 jz 0x002EDCA8
    c.ecx = R32(0x95F49Cu);  // 002EDC92 mov ecx, [0x0095F49C]
    c.ecx = R32(c.ecx + 0x808u);  // 002EDC98 mov ecx, [ecx+0x808]
    if (c.ecx == c.ebx) goto loc_002EDCA8;  // 002EDCA0 jz 0x002EDCA8
    Push(c, c.eax);  // 002EDCA2 push eax
    CallAt(c, c.ecx, 0x002EDCA5);  // 002EDCA3 call ecx
    c.esp = c.esp + 0x4u;  // 002EDCA5 add esp, 0x04
loc_002EDCA8:
    ua = R32(c.ebp + 0x2A4u); ub = 0x200000u;
    W32(c.ebp + 0x428u, c.ebx);  // 002EDCB2 mov [ebp+0x428], ebx
    if ((ua & ub) == 0) goto loc_002EDCFD;  // 002EDCB8 jz 0x002EDCFD
    c.ecx = R32(0x960070u);  // 002EDCBA mov ecx, [0x00960070]
    c.esi = R32(c.ebp + 0x224u);  // 002EDCC0 mov esi, [ebp+0x224]
    c.eax = 0u;  // 002EDCC6 xor eax, eax
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_002EDCFD;  // 002EDCCA jle 0x002EDCFD
loc_002EDCD0:
    if (R32(c.eax * 4 + 0x960074u) == c.esi) {  // 002EDCD7 jnz 0x002EDCEF
        if (c.ecx != c.ebx) {  // 002EDCDB jz 0x002EDCE4
            c.ecx = c.ecx - 1u;  // 002EDCDD dec ecx
            W32(0x960070u, c.ecx);  // 002EDCDE mov [0x00960070], ecx
        }
        ua = c.eax; ub = c.ecx;
        c.edx = R32(c.ecx * 4 + 0x960074u);  // 002EDCE6 mov edx, [ecx*4+0x960074]
        if (ua != ub) goto loc_002EDCF6;  // 002EDCED jnz 0x002EDCF6
    }
    c.eax = c.eax + 1u;  // 002EDCEF inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002EDCD0;  // 002EDCF2 jl 0x002EDCD0
    goto loc_002EDCFD;  // 002EDCF4 jmp 0x002EDCFD
loc_002EDCF6:
    W32(c.eax * 4 + 0x960074u, c.edx);  // 002EDCF6 mov [eax*4+0x960074], edx
loc_002EDCFD:
    c.eax = R32(c.ebp + 0x224u);  // 002EDCFD mov eax, [ebp+0x224]
    ua = c.eax; ub = c.ebx;
    c.esi = R32(c.ebp + 0xC4u);  // 002EDD05 mov esi, [ebp+0xC4]
    if (ua == ub) goto loc_002EDD5E;  // 002EDD0B jz 0x002EDD5E
    c.edx = c.eax;  // 002EDD0D mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 002EDD0F and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_002EDD51;  // 002EDD1B jnl 0x002EDD51
    c.ecx = R32(c.edx * 8 + 0x97A96Cu);  // 002EDD1D mov ecx, [edx*8+0x97A96C]
    c.eax = c.eax >> 12u;  // 002EDD24 shr eax, 0x0C
    if (c.ecx != c.eax) goto loc_002EDD51;  // 002EDD29 jnz 0x002EDD51
    c.ecx = c.edx;  // 002EDD2B mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002EDD2D and ecx, 0x1F
    c.edi = 0x1u;  // 002EDD30 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002EDD35 shl edi, cl
    c.eax = c.edx;  // 002EDD37 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002EDD39 sar eax, 0x05
    W32(c.eax * 4 + 0x97A8C0u, R32(c.eax * 4 + 0x97A8C0u) | c.edi);  // 002EDD3C or [eax*4+0x97A8C0], edi
    W32(c.edx * 8 + 0x97A96Cu, R32(c.edx * 8 + 0x97A96Cu) + 1u);  // 002EDD43 inc [edx*8+0x97A96C]
    W32(c.edx * 8 + 0x97A968u, c.ebx);  // 002EDD4A mov [edx*8+0x97A968], ebx
loc_002EDD51:
    c.edx = R32(c.ebp + 0x228u);  // 002EDD51 mov edx, [ebp+0x228]
    W32(c.edx * 4 + 0x97D370u, c.ebx);  // 002EDD57 mov [edx*4+0x97D370], ebx
loc_002EDD5E:
    c.esi = c.esi + 1u;  // 002EDD5E inc esi
    W32(c.ebp + 0xC4u, c.esi);  // 002EDD5F mov [ebp+0xC4], esi
    c.esi = R32(c.ebp + 0x220u);  // 002EDD65 mov esi, [ebp+0x220]
    if (c.esi == 0xFFFFFFFFu) {  // 002EDD6E jnz 0x002EDD78
        c.eax = R32(0x95F638u);  // 002EDD70 mov eax, [0x0095F638]
        c.esi = R32(c.eax + 0x34u);  // 002EDD75 mov esi, [eax+0x34]
    }
    c.edi = R32(c.ebp + 0x22Cu);  // 002EDD78 mov edi, [ebp+0x22C]
    if (c.edi == c.ebx) goto loc_002EDDB7;  // 002EDD80 jz 0x002EDDB7
    Push(c, c.edi);  // 002EDD82 push edi
    CallAt(c, 0x0023CEA0, 0x002EDD88);  // 002EDD83 call 0x0023CEA0
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDDAE;  // 002EDD8B jz 0x002EDDAE
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDDA2;  // 002EDD8F jl 0x002EDDA2
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDDA2;  // 002EDD94 jnl 0x002EDDA2
    c.ecx = R32(0x95F638u);  // 002EDD96 mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.esi * 4 + 0x38u);  // 002EDD9C mov ecx, [ecx+esi*4+0x38]
    goto loc_002EDDA4;  // 002EDDA0 jmp 0x002EDDA4
loc_002EDDA2:
    c.ecx = 0u;  // 002EDDA2 xor ecx, ecx
loc_002EDDA4:
    Push(c, c.edi);  // 002EDDA4 push edi
    CallAt(c, 0x0028BFC0, 0x002EDDAA);  // 002EDDA5 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDDB7;  // 002EDDAC jnz 0x002EDDB7
loc_002EDDAE:
    Push(c, c.edi);  // 002EDDAE push edi
    CallAt(c, 0x000428D0, 0x002EDDB4);  // 002EDDAF call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDDB4 add esp, 0x04
loc_002EDDB7:
    c.edi = R32(c.ebp + 0x230u);  // 002EDDB7 mov edi, [ebp+0x230]
    if (c.edi != c.ebx) {  // 002EDDBF jz 0x002EDDD4
        c.eax = c.edi;  // 002EDDC1 mov eax, edi
        CallAt(c, 0x0029D500, 0x002EDDC8);  // 002EDDC3 call 0x0029D500
        c.ecx = R32(0x95F570u);  // 002EDDC8 mov ecx, [0x0095F570]
        Push(c, c.edi);  // 002EDDCE push edi
        CallAt(c, 0x00044910, 0x002EDDD4);  // 002EDDCF call 0x00044910
    }
    c.edi = R32(c.ebp + 0x234u);  // 002EDDD4 mov edi, [ebp+0x234]
    if (c.edi != c.ebx) {  // 002EDDDC jz 0x002EDDF8
        c.ecx = R32(c.edi + 0x38u);  // 002EDDDE mov ecx, [edi+0x38]
        if (c.ecx != c.ebx) {  // 002EDDE3 jz 0x002EDDEC
            Push(c, 0x1u);  // 002EDDE5 push 0x01
            CallAt(c, 0x0001EC10, 0x002EDDEC);  // 002EDDE7 call 0x0001EC10
        }
        c.ecx = R32(0x95F568u);  // 002EDDEC mov ecx, [0x0095F568]
        Push(c, c.edi);  // 002EDDF2 push edi
        CallAt(c, 0x00044910, 0x002EDDF8);  // 002EDDF3 call 0x00044910
    }
    c.edi = R32(c.ebp + 0x450u);  // 002EDDF8 mov edi, [ebp+0x450]
    ua = c.edi; ub = c.ebx;
    W32(c.ebp + 0x22Cu, c.ebx);  // 002EDE00 mov [ebp+0x22C], ebx
    W32(c.ebp + 0x230u, c.ebx);  // 002EDE06 mov [ebp+0x230], ebx
    W32(c.ebp + 0x234u, c.ebx);  // 002EDE0C mov [ebp+0x234], ebx
    if (ua == ub) goto loc_002EDE43;  // 002EDE12 jz 0x002EDE43
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDE3A;  // 002EDE17 jz 0x002EDE3A
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE2E;  // 002EDE1B jl 0x002EDE2E
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE2E;  // 002EDE20 jnl 0x002EDE2E
    c.edx = R32(0x95F638u);  // 002EDE22 mov edx, [0x0095F638]
    c.ecx = R32(c.edx + c.esi * 4 + 0x38u);  // 002EDE28 mov ecx, [edx+esi*4+0x38]
    goto loc_002EDE30;  // 002EDE2C jmp 0x002EDE30
loc_002EDE2E:
    c.ecx = 0u;  // 002EDE2E xor ecx, ecx
loc_002EDE30:
    Push(c, c.edi);  // 002EDE30 push edi
    CallAt(c, 0x0028BFC0, 0x002EDE36);  // 002EDE31 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDE43;  // 002EDE38 jnz 0x002EDE43
loc_002EDE3A:
    Push(c, c.edi);  // 002EDE3A push edi
    CallAt(c, 0x000428D0, 0x002EDE40);  // 002EDE3B call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDE40 add esp, 0x04
loc_002EDE43:
    c.edi = R32(c.ebp + 0x454u);  // 002EDE43 mov edi, [ebp+0x454]
    if (c.edi == c.ebx) goto loc_002EDE7B;  // 002EDE4B jz 0x002EDE7B
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDE72;  // 002EDE50 jz 0x002EDE72
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE66;  // 002EDE54 jl 0x002EDE66
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE66;  // 002EDE59 jnl 0x002EDE66
    c.eax = R32(0x95F638u);  // 002EDE5B mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 002EDE60 mov ecx, [eax+esi*4+0x38]
    goto loc_002EDE68;  // 002EDE64 jmp 0x002EDE68
loc_002EDE66:
    c.ecx = 0u;  // 002EDE66 xor ecx, ecx
loc_002EDE68:
    Push(c, c.edi);  // 002EDE68 push edi
    CallAt(c, 0x0028BFC0, 0x002EDE6E);  // 002EDE69 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDE7B;  // 002EDE70 jnz 0x002EDE7B
loc_002EDE72:
    Push(c, c.edi);  // 002EDE72 push edi
    CallAt(c, 0x000428D0, 0x002EDE78);  // 002EDE73 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDE78 add esp, 0x04
loc_002EDE7B:
    c.edi = R32(c.ebp + 0x250u);  // 002EDE7B mov edi, [ebp+0x250]
    if (c.edi == c.ebx) goto loc_002EDEB4;  // 002EDE83 jz 0x002EDEB4
    if (c.esi == 0xFFFFFFFFu) goto loc_002EDEAB;  // 002EDE88 jz 0x002EDEAB
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EDE9F;  // 002EDE8C jl 0x002EDE9F
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EDE9F;  // 002EDE91 jnl 0x002EDE9F
    c.ecx = R32(0x95F638u);  // 002EDE93 mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.esi * 4 + 0x38u);  // 002EDE99 mov ecx, [ecx+esi*4+0x38]
    goto loc_002EDEA1;  // 002EDE9D jmp 0x002EDEA1
loc_002EDE9F:
    c.ecx = 0u;  // 002EDE9F xor ecx, ecx
loc_002EDEA1:
    Push(c, c.edi);  // 002EDEA1 push edi
    CallAt(c, 0x0028BFC0, 0x002EDEA7);  // 002EDEA2 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002EDEB4;  // 002EDEA9 jnz 0x002EDEB4
loc_002EDEAB:
    Push(c, c.edi);  // 002EDEAB push edi
    CallAt(c, 0x000428D0, 0x002EDEB1);  // 002EDEAC call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002EDEB1 add esp, 0x04
loc_002EDEB4:
    c.esi = c.ebp + 0x414u;  // 002EDEB4 lea esi, [ebp+0x414]
    c.edi = 0x7u;  // 002EDEBA mov edi, 0x07
    c.ebx = Pop(c);  // 002EDEBF pop ebx
loc_002EDEC0:
    ua = c.esi;
    c.esi = c.esi - 0x8u;  // 002EDEC0 sub esi, 0x08
    c.ecx = c.esi;  // 002EDEC3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002EDECA);  // 002EDEC5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002EDECA dec edi
    if (c.edi != 0) goto loc_002EDEC0;  // 002EDECB jnz 0x002EDEC0
    c.ecx = c.ebp + 0x3B8u;  // 002EDECD lea ecx, [ebp+0x3B8]
    CallAt(c, 0x0011D640, 0x002EDED8);  // 002EDED3 call 0x0011D640
    c.ecx = c.ebp + 0x2F8u;  // 002EDED8 lea ecx, [ebp+0x2F8]
    CallAt(c, 0x0011D640, 0x002EDEE3);  // 002EDEDE call 0x0011D640
    c.ecx = c.ebp + 0x284u;  // 002EDEE3 lea ecx, [ebp+0x284]
    CallAt(c, 0x0011D640, 0x002EDEEE);  // 002EDEE9 call 0x0011D640
    c.ecx = c.ebp + 0x27Cu;  // 002EDEEE lea ecx, [ebp+0x27C]
    CallAt(c, 0x0011D640, 0x002EDEF9);  // 002EDEF4 call 0x0011D640
    c.ecx = c.ebp + 0x274u;  // 002EDEF9 lea ecx, [ebp+0x274]
    CallAt(c, 0x0011D640, 0x002EDF04);  // 002EDEFF call 0x0011D640
    c.ecx = c.ebp + 0x26Cu;  // 002EDF04 lea ecx, [ebp+0x26C]
    CallAt(c, 0x0011D640, 0x002EDF0F);  // 002EDF0A call 0x0011D640
    c.ecx = c.ebp + 0x264u;  // 002EDF0F lea ecx, [ebp+0x264]
    CallAt(c, 0x0011D640, 0x002EDF1A);  // 002EDF15 call 0x0011D640
    c.edi = Pop(c);  // 002EDF1A pop edi
    c.esi = Pop(c);  // 002EDF1B pop esi
    c.ecx = c.ebp + 0x25Cu;  // 002EDF1C lea ecx, [ebp+0x25C]
    c.ebp = Pop(c);  // 002EDF22 pop ebp
    // the tail jump hands on the flags of the last sub esi and dec edi (edi 0)
    c.cf = ua < 0x8u;
    c.zf = 1;
    c.sf = 0;
    c.of = 0;
    c.pf = 1;
    return Jump(c, 0x0011D640);  // 002EDF23 jmp 0x0011D640
}
}  // namespace
}  // namespace

DECOMP_FUNC(002EDA30) { decomp::G_FreeEntityContents(ctx); }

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

// G_GrenadeLandedNotifyActors (002207F0): a grenade's landing spot updated and every actor of the teams told to
// update its reaction (in: EAX)
void G_GrenadeLandedNotifyActors(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    if (ua != 0) {
        if ((R32(c.eax + 0x134u) & 0x200C000u) == 0) goto loc_00220861;
    }
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    W32(c.ebx + 0x2C8u, c.xmm[0].u[0]);
    W32(c.ebx + 0x2C4u, c.xmm[0].u[0]);
    Push(c, c.edi);
    c.esi = c.ebx;
    W32(c.ebx + 0x2C0u, c.xmm[0].u[0]);
    CallAt(c, 0x002128A0, 0x00220829);
    c.esi = c.esi | 0xFFFFFFFFu;
    CallAt(c, 0x001FC0C0, 0x00220831);
    c.edi = c.eax;
    if (c.edi == 0) goto loc_0022085F;
loc_00220837:
    if (R32(c.edi + 0x1310u) != c.ebx) goto loc_0022084F;
    if (R32(c.edi + 0xA4u) != 0x6u) goto loc_0022084F;
    c.esi = c.edi;
    CallAt(c, 0x0021F6D0, 0x0022084F);
loc_0022084F:
    c.esi = c.esi | 0xFFFFFFFFu;
    c.eax = c.edi;
    CallAt(c, 0x001FC060, 0x00220859);
    c.edi = c.eax;
    if (c.edi != 0) goto loc_00220837;
loc_0022085F:
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00220861:
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// SpawnVarBlocks_Free (00249010): the spawn var blocks' script strings released and the blocks freed
void SpawnVarBlocks_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = 0u;
    ua = uint32_t(R16(c.ebp + 0x2u)); ub = (c.eax & 0xFFFF);
    W32(c.esp + 0x8u, c.eax);
    if (int16_t(ua) <= int16_t(ub)) goto loc_00249078;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.ebx = c.ebp + 0x8u;
    goto loc_00249030;
loc_00249030:
    c.esi = R32(c.ebx);
    c.edi = 0x80u;
loc_00249037:
    c.ecx = c.esi + 0x10u;
    CallAt(c, 0x0011D640, 0x0024903F);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D640, 0x00249047);
    c.ecx = c.esi;
    CallAt(c, 0x0011D640, 0x0024904E);
    c.esi = c.esi + 0x40u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_00249037;
    c.eax = R32(c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x0024905C);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x2u)))));
    c.esp = c.esp + 0x4u;
    c.eax = c.eax + 1u;
    c.ebx = c.ebx + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_00249030;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
loc_00249078:
    W16(c.ebp, uint16_t((c.eax & 0xFFFF)));
    W16(c.ebp + 0x2u, uint16_t((c.eax & 0xFFFF)));
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.ebp + 0x8u;
    c.edx = 0u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x20u, c.edx);
    W32(c.eax + 0x24u, c.edx);
    W32(c.eax + 0x28u, c.edx);
    W32(c.eax + 0x2Cu, c.edx);
    W32(c.eax + 0x30u, c.edx);
    W32(c.eax + 0x34u, c.edx);
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0x3Cu, c.edx);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// G_SetSpawnVarsFromList (00249B90): the spawn vars set from a key and value list (in: ECX)
void G_SetSpawnVarsFromList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(0x985420u, 0x0u);
    W32(0x985624u, 0x0u);
    c.edx = R32(c.ecx);
    c.eax = 0u;
    if (int32_t(c.edx) == 0) goto loc_00249BF5;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_00249BB0:
    ua = c.eax; ub = c.edx;
    c.esi = c.eax;
    if (ua >= ub) {
        c.esi = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.edx = R32(c.edx + c.esi * 8);
    c.esi = R32(0x985420u);
    W32(c.esi * 8 + 0x985424u, c.edx);
    ua = c.eax; ub = R32(c.ecx);
    c.edx = c.eax;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.esi = R32(c.ecx + 0x4u);
    c.edx = R32(c.esi + c.edx * 8 + 0x4u);
    c.esi = R32(0x985420u);
    W32(c.esi * 8 + 0x985428u, c.edx);
    W32(0x985420u, R32(0x985420u) + 1u);
    c.edx = R32(c.ecx);
    c.eax = c.eax + 1u;
    if (c.eax < c.edx) goto loc_00249BB0;
    c.esi = Pop(c);
loc_00249BF5:
    return Ret(c);
}

// G_SpawnVector (00249CD0): a spawn var read as a vector (three floats), or the default (in: ECX, EAX)
void G_SpawnVector(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x985420u);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_00249CEE;
loc_00249CE0:
    if (c.esi == R32(c.eax * 8 + 0x985424u)) goto loc_00249D17;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00249CE0;
loc_00249CEE:
    c.eax = R32(c.esp + 0x4u);
    SetLow8(c.edx, 0u);
loc_00249CF4:
    c.esi = (c.edx & 0xFF);
    if (c.esi == 0) goto loc_00249D22;
    c.edx = c.ecx + 0x8u;
    Push(c, c.edx);
    c.edx = c.ecx + 0x4u;
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, 0x838C70u);
    Push(c, c.eax);
    CallAt(c, 0x001F07E1, 0x00249D0F);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_00249D17:
    c.eax = R32(c.eax * 8 + 0x985428u);
    SetLow8(c.edx, 0x1u);
    goto loc_00249CF4;
loc_00249D22:
    c.eax = R32(c.edi);
    W32(c.ecx, c.eax);
    c.edx = R32(c.edi + 0x4u);
    W32(c.ecx + 0x4u, c.edx);
    c.eax = R32(c.edi + 0x8u);
    W32(c.ecx + 0x8u, c.eax);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_ParseTeamField (00249FD0): (stack: name, out, size): a team name matched against the six team names; an error for
// a wrong size or an unknown name
void G_ParseTeamField(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);
    if (c.eax != 0x8u) {
        Push(c, c.eax);
        Push(c, 0x83A178u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x00249FE6);
        c.esp = c.esp + 0xCu;
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10u);
    c.esi = 0u;
loc_00249FF4:
    c.eax = R32(c.esi * 4 + 0x8DAE88u);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x001F1443, 0x0024A002);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        c.esi = c.esi + 1u;
        if (int32_t(c.esi) < int32_t(0x6u)) goto loc_00249FF4;
        goto loc_0024A019;
    }
    c.ecx = R32(c.esp + 0xCu);
    W16(c.ecx + 0x20u, uint16_t((c.esi & 0xFFFF)));
loc_0024A019:
    if (c.esi == 0x6u) {
        Push(c, c.edi);
        Push(c, 0x83A194u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0024A02B);
        c.esp = c.esp + 0xCu;
    }
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_FlushEntityListChanges (0024C9F0): the entity list's queued adds and removes applied
void G_FlushEntityListChanges(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x987A80u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = 0u;
    ua = c.eax;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_0024CA64;
    c.edx = R32(0x984CECu);
    Push(c, c.ebx);
    c.ebx = R32(0x984CF4u);
    goto loc_0024CA10;
loc_0024CA10:
    c.ecx = c.ebx;
    c.eax = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_0024CA59;
    c.edi = 0x1u;
    c.ecx = c.ecx;
loc_0024CA20:
    c.esi = R32(0x987A78u);
    c.esi = R32(c.esi + c.ebp * 4);
    if (R32(c.edx + c.eax * 4) != c.esi) goto loc_0024CA53;
    if (int32_t(c.edi) < int32_t(c.ecx)) {
        c.esi = R32(c.edx + c.ecx * 4 - 0x4u);
        W32(c.edx + c.eax * 4, c.esi);
        c.ebx = R32(0x984CF4u);
        c.edx = R32(0x984CECu);
        c.eax = c.eax - 1u;
        c.edi = c.edi - 1u;
    }
    c.ecx = c.ecx - 1u;
    if (c.ebx == 0) goto loc_0024CA53;
    c.ebx = c.ebx - 1u;
    W32(0x984CF4u, c.ebx);
loc_0024CA53:
    c.eax = c.eax + 1u;
    c.edi = c.edi + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0024CA20;
loc_0024CA59:
    c.eax = R32(0x987A80u);
    c.ebp = c.ebp + 1u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0024CA10;
    c.ebx = Pop(c);
loc_0024CA64:
    c.eax = R32(0x97A648u);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_0024CA8D;
loc_0024CA70:
    c.eax = R32(0x97A640u);
    c.ecx = c.eax + c.edi * 4;
    Push(c, c.ecx);
    c.esi = 0x984CECu;
    CallAt(c, 0x000280F0, 0x0024CA83);
    c.eax = R32(0x97A648u);
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0024CA70;
loc_0024CA8D:
    Push(c, 0x0u);
    c.edi = 0x97A640u;
    CallAt(c, 0x00028470, 0x0024CA99);
    Push(c, 0x0u);
    c.edi = 0x987A78u;
    CallAt(c, 0x00028470, 0x0024CAA5);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_QueueEntityRemove (0024CB10): an entity queued for removal from the list
void G_QueueEntityRemove(X86Context& c) {
    c.edx = R32(0x987A80u);
    Push(c, c.esi);
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_0024CB31;
    c.esi = R32(c.esp + 0x8u);
    c.ecx = R32(0x987A78u);
loc_0024CB27:
    if (R32(c.ecx + c.eax * 4) == c.esi) goto loc_0024CB42;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0024CB27;
loc_0024CB31:
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.esi = 0x97A640u;
    CallAt(c, 0x000280F0, 0x0024CB40);
loc_0024CB40:
    c.esi = Pop(c);
    return Ret(c);
loc_0024CB42:
    c.esi = c.eax + 0x1u;
    if (int32_t(c.esi) < int32_t(c.edx)) {
        c.edx = R32(c.ecx + c.edx * 4 - 0x4u);
        W32(c.ecx + c.eax * 4, c.edx);
        c.edx = R32(0x987A80u);
    }
    if (c.edx == 0) goto loc_0024CB40;
    c.edx = c.edx - 1u;
    W32(0x987A80u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ParseSkillFields (0024E980): the skill field table's names hashed (no case) and the fields parsed from a string
// (an error when it fails) (in: ECX)
void G_ParseSkillFields(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(0x83EB20u));
    c.esp = c.esp - 0xE4u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.ebx = 0x8FEC40u;
    c.edi = c.esp + 0x14u;
    c.ecx = c.ecx;
loc_0024E9A0:
    c.eax = R32(c.ebx);
    c.ecx = 0u;
    ua = c.eax;
    W32(c.esi + 0x94CC38u, c.xmm[0].u[0]);
    W32(c.edi - 0x4u, c.eax);
    W32(c.edi, c.esi);
    W32(c.edi + 0x4u, 0x6u);
    if (ua == 0) goto loc_0024E9E7;
    c.edx = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.eax)));
    if ((c.eax & 0xFF) == 0) goto loc_0024E9E7;
loc_0024E9C4:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0024E9CE;
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0024E9CE;
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);
loc_0024E9CE:
    c.ebp = c.ecx;
    c.ebp = c.ebp >> 27u;
    c.ecx = c.ecx << 5u;
    c.ebp = c.ebp | c.ecx;
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    c.ebp = c.ebp ^ c.eax;
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));
    c.edx = c.edx + 1u;
    ua = (c.eax & 0xFF);
    c.ecx = c.ebp;
    if (ua != 0) goto loc_0024E9C4;
loc_0024E9E7:
    W32(c.esi + 0x95C0B0u, c.ecx);
    c.ebx = c.ebx + 0x10u;
    c.edi = c.edi + 0xCu;
    c.esi = c.esi + 0x4u;
    if (int32_t(c.ebx) < int32_t(0x8FED70u)) goto loc_0024E9A0;
    c.ecx = R32(c.esp + 0xFCu);
    c.xmm[0] = X86Xmm{};
    Push(c, 0x248C40u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, 0x13u);
    Push(c, 0x94CC38u);
    c.edx = c.esp + 0x28u;
    W32(0x94CC80u, c.xmm[0].u[0]);
    CallAt(c, 0x002B8DC0, 0x0024EA2A);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) {
        c.edx = R32(c.esp + 0xE8u);
        Push(c, c.edx);
        Push(c, 0x83B9B8u);
        CallAt(c, 0x00248AF0, 0x0024EA47);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xE4u;
    return Ret(c);
}

// G_FreeAnimTrees (0024FE10): the anim trees' notetracks and memory freed
void G_FreeAnimTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x927098u);
    Push(c, c.esi);
    c.esi = 0x1u;
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0024FE31;
loc_0024FE20:
    c.eax = c.esi;
    CallAt(c, 0x002F6840, 0x0024FE27);
    c.eax = R32(0x927098u);
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024FE20;
loc_0024FE31:
    ua = R32(0x95F5A0u); ub = 0x1u;
    c.esi = Pop(c);
    if (ua == ub) {
        c.eax = R32(0x95F59Cu);
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0024FE46);
        c.esp = c.esp + 0x4u;
        c.eax = 0u;
        W32(0x95F59Cu, c.eax);
        W32(0x95F5A0u, c.eax);
    }
    return Ret(c);
}

// G_FindSpawnFunc (00251140): a spawn function found by class name in the hash map, built on first use
void G_FindSpawnFunc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x14u;
    c.eax = R32(0x9885E0u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0u;
    ua = c.eax;
    Push(c, c.edi);
    c.edi = 0x9885E0u;
    if (ua == 0) goto loc_002511AC;
    c.esp = c.esp;
loc_00251160:
    c.ecx = c.edi;
    c.eax = c.esp + 0xCu;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00251170);
    c.eax = R32(c.esp + 0xCu);
    if (c.eax == R32(0x983E24u)) {
        c.eax = R32(c.edi);
        c.ecx = c.esp + 0x10u;
        Push(c, c.ecx);
        c.edx = c.esp + 0x1Cu;
        Push(c, c.edx);
        W32(c.esp + 0x18u, c.eax);
        W32(c.esp + 0x1Cu, 0x0u);
        CallAt(c, 0x00028780, 0x00251199);
        c.eax = R32(c.eax);
        W32(c.esp + 0xCu, c.eax);
    }
    c.edi = c.edi + 0x8u;
    W32(c.eax + 0xCu, c.ebx);
    c.eax = R32(c.edi);
    c.ebx = c.ebx + 1u;
    if (c.eax != 0) goto loc_00251160;
loc_002511AC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_InitAnimTrees (00251240): the anim trees set up and the anim scripts initialised
void G_InitAnimTrees(X86Context& c) {
    c.eax = R32(0x95F49Cu);
    Push(c, c.esi);
    CallAt(c, R32(c.eax + 0x868u), 0x0025124C);
    c.ecx = R32(0x95F524u);
    c.edx = R32(c.ecx + 0x4u);
    c.eax = R32(c.edx);
    W32(0x927098u, c.eax);
    CallAt(c, 0x0024A070, 0x00251261);
    CallAt(c, 0x0024ABB0, 0x00251266);
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, 0x24A050u);
    CallAt(c, 0x002FE200, 0x00251275);
    Push(c, 0x83A894u);
    CallAt(c, 0x002F5790, 0x0025127F);
    c.esi = c.eax;
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) {
        Push(c, 0x83A894u);
        Push(c, 0x83A8A4u);
        CallAt(c, 0x00248AF0, 0x00251297);
        c.esp = c.esp + 0x8u;
    }
    W32(0x987A90u, c.esi);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ShutdownGame (002513C0): the game shut down: entities, anim trees, vehicle defs and memory freed
void G_ShutdownGame(X86Context& c) {
    c.eax = R32(0x95F534u);
    Push(c, c.eax);
    CallAt(c, 0x002C3870, 0x002513CB);
    c.eax = R32(0x95F694u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002513DA);
        c.esp = c.esp + 0x4u;
        W32(0x95F694u, 0x0u);
        W16(0x986000u, uint16_t(0x0u));
    }
    c.eax = R32(0x95F690u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002513FF);
        c.esp = c.esp + 0x4u;
        W32(0x95F690u, 0x0u);
    }
    CallAt(c, 0x00249E70, 0x00251411);
    c.eax = R32(c.esp + 0x4u);
    if (c.eax != 0) goto loc_00251435;
    c.eax = 0x9881C8u;
    c.edi = c.edi;
loc_00251420:
    W32(c.eax, 0x0u);
    c.eax = c.eax + 0x1Cu;
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_00251420;
    return Jump(c, 0x0024FE10);
loc_00251435:
    return Ret(c);
}

// G_DObjAdvanceAnimsUntilDone (0025B4D0): the entity's anims advanced until done (in: EDI, ECX)
void G_DObjAdvanceAnimsUntilDone(X86Context& c) {
    Push(c, c.esi);
loc_0025B4D1:
    if (c.edi == 0) goto loc_0025B512;
    if ((R32(c.edi + 0x2A4u) & 0x10000u) != 0) goto loc_0025B512;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025B512;
    c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    Push(c, 0x1u);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    Push(c, c.eax);
    c.esi = 0u;
    CallAt(c, 0x002D7F20, 0x0025B50B);
    c.esp = c.esp + 0xCu;
    if ((c.eax & 0xFF) != 0) goto loc_0025B4D1;
loc_0025B512:
    c.esi = Pop(c);
    return Ret(c);
}

// Door_StartRotate (00262040): a door starts rotating: trajectory, area portal, paths and link (in: EBX)
void Door_StartRotate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(c.ebx + 0x2F4u));
    W32(c.ebx + 0x32Cu, 0x15u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x154u);
    W32(c.ebx + 0x154u, c.xmm[0].u[0]);
    c.eax = R32(0x98540Cu);
    W8(c.ebx + 0x298u, uint8_t(0x8u));
    W32(c.ebx + 0x18u, c.eax);
    W32(c.ebx + 0x3Cu, c.eax);
    c.eax = R32(c.ebx + 0x150u);
    W32(c.ebx + 0x44u, c.eax);
    c.ecx = R32(c.ebx + 0x154u);
    W32(c.ebx + 0x48u, c.ecx);
    c.edx = R32(c.ebx + 0x158u);
    Push(c, c.edi);
    W32(c.ebx + 0x4Cu, c.edx);
    W32(c.ebx + 0x38u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.ecx = c.ebx + 0x140u;
    c.edi = c.ebx + 0x14u;
    CallAt(c, 0x002D62C0, 0x002620AA);
    if ((uint32_t(R8(c.ebx + 0xD4u)) & 0x1u) != 0) {
        c.eax = R32(c.ebx + 0x134u);
        if (c.eax == 0) goto loc_002620C4;
    }
    c.edi = c.ebx;
    CallAt(c, 0x002D7FE0, 0x002620C4);
loc_002620C4:
    c.eax = R32(c.ebx + 0x2A4u);
    if ((((c.eax >> 8) & 0xFF) & 0x10u) == 0) goto loc_002620EA;
    c.eax = uint32_t(R8(c.ebx + 0x298u));
    ua = c.eax; ub = 0x7u;
    c.eax = c.eax - 0x7u;
    if (ua == ub) goto loc_00262115;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0026211F;
loc_002620DE:
    c.eax = R32(0x95F4F4u);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x002620EA);
loc_002620EA:
    c.eax = R32(c.ebx + 0x380u);
    if (c.eax != c.ebx) {
        if (c.eax != 0) goto loc_00262113;
    }
    c.edi = R32(c.ebx + 0x200u);
    if (c.edi == 0xFFFFFFFFu) goto loc_00262113;
    c.edx = R32(c.ebx + 0x1FCu);
    Push(c, 0x1u);
    CallAt(c, 0x002BAB30, 0x00262110);
    c.esp = c.esp + 0x4u;
loc_00262113:
    c.edi = Pop(c);
    return Ret(c);
loc_00262115:
    c.eax = R32(c.ebx + 0x3B4u);
    if (c.eax != 0) goto loc_002620DE;
loc_0026211F:
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    c.eax = c.ebx;
    CallAt(c, 0x002C5EF0, 0x0026212D);
    c.esi = Pop(c);
    goto loc_002620EA;
}

// Mover_ReverseTeam (00262B40): each mover of a team set to its reversed state (in: EDI, EBX)
void Mover_ReverseTeam(X86Context& c) {
    uint32_t ua = 0;
    ua = c.edi;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = c.edi;
    if (ua == 0) goto loc_00262B92;
    c.esp = c.esp;
loc_00262B50:
    LoadSS(c, 0, R32(c.esi + 0x2F4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);
    W32(c.esi + 0x2F4u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = 0x100u;
    if ((c.eax & c.ecx) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | c.eax);
    }
    c.eax = c.ebx;
    c.edx = c.ebp;
    c.ecx = c.esi;
    CallAt(c, 0x0025E000, 0x00262B88);
    c.esi = R32(c.esi + 0x37Cu);
    if (c.esi != 0) goto loc_00262B50;
loc_00262B92:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// MatchTeam (00262BA0): each mover of a team set to the leader's state (in: EDI)
void MatchTeam(X86Context& c) {
    uint32_t ua = 0;
    ua = c.edi;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.edi;
    if (ua == 0) goto loc_00262BDB;
loc_00262BB1:
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = 0x100u;
    if ((c.eax & c.ecx) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | c.eax);
    }
    c.eax = c.ebx;
    c.edx = c.ebp;
    c.ecx = c.esi;
    CallAt(c, 0x0025E000, 0x00262BD1);
    c.esi = R32(c.esi + 0x37Cu);
    if (c.esi != 0) goto loc_00262BB1;
loc_00262BDB:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_turret (00262D70): spawn of a turret: its info parsed by name
void SP_turret(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x98F128u)) & 0x1u) == 0) {
        c.eax = R32(0x98F128u);
        c.eax = c.eax | 0x1u;
        c.edx = 0x83B278u;
        W32(0x98F128u, c.eax);
        CallAt(c, 0x00292FE0, 0x00262D90);
        W32(0x98F124u, c.eax);
        goto loc_00262D9C;
    }
    c.eax = R32(0x98F124u);
loc_00262D9C:
    c.edx = R32(0x985420u);
    c.ecx = 0u;
    ua = c.edx;
    Push(c, c.esi);
    if (int32_t(ua) <= 0) goto loc_00262DBE;
    c.esp = c.esp;
loc_00262DB0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00262DE1;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00262DB0;
loc_00262DBE:
    Push(c, 0x83B164u);
    Push(c, 0x1u);
    c.ecx = 0x82DFEBu;
    CallAt(c, 0x002938F0, 0x00262DCF);
    c.esi = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x0025E9B0, 0x00262DDC);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_00262DE1:
    c.ecx = R32(c.ecx * 8 + 0x985428u);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x0025E9B0, 0x00262DF2);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
}

// G_CallSpawnByClassname (00269CB0): an entity spawned by its class name: item, actor or spawn function
void G_CallSpawnByClassname(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x983E28u);
    c.esp = c.esp - 0x8u;
    if (c.eax == 0) {
        CallAt(c, 0x00251140, 0x00269CC1);
    }
    c.eax = R32(c.edi + 0x260u);
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.eax);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00269CDE);
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != R32(0x983E24u)) {
        c.ecx = R32(c.eax + 0xCu);
        Push(c, c.edi);
        CallAt(c, R32(c.ecx * 8 + 0x9885E4u), 0x00269CF5);
        c.esp = c.esp + 0x4u;
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00269CFF);
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x25Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_00269D15;
    }
    c.eax = 0u;
loc_00269D15:
    Push(c, 0x6u);
    Push(c, 0x839DC8u);
    Push(c, c.eax);
    CallAt(c, 0x001EEAF0, 0x00269D22);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.eax = c.edi;
        CallAt(c, 0x002106F0, 0x00269D30);
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00269D37);
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(0x96BD48u);
    ua = c.eax;
    c.esi = 0x96BD44u;
    if (ua == 0) goto loc_00269D71;
    c.eax = R32(c.edi + 0x260u);
loc_00269D50:
    if (R32(c.esi) != c.eax) {
        c.ecx = R32(c.esi + 0x38u);
        c.esi = c.esi + 0x34u;
        if (c.ecx != 0) goto loc_00269D50;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = c.edi;
    CallAt(c, 0x0025F7C0, 0x00269D6A);
    c.esi = c.edi;
    CallAt(c, 0x002FB310, 0x00269D71);
loc_00269D71:
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// MemContext_FreeSlot (0028BB50): (ECX context, stack slot): the slot unlinked from the context's list, its count
// lowered and its object freed through the vtable (ret 4) (in: ECX, EBX)
void MemContext_FreeSlot(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.esi = c.ecx;
    c.eax = R32(c.esi + c.edi * 4 + 0x4u);
    if (c.eax == 0) goto loc_0028BBBD;
    c.eax = R32(c.esi + 0x1CCu);
    if (c.eax == c.edi) goto loc_0028BB82;
    c.ebx = c.ebx;
loc_0028BB70:
    c.ecx = c.eax;
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax != c.edi) goto loc_0028BB70;
    if (c.ecx != 0xFFFFFFFFu) goto loc_0028BB91;
loc_0028BB82:
    c.ecx = R32(c.esi + c.eax * 4 + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    W32(c.esi + 0x1CCu, c.edx);
    goto loc_0028BB9F;
loc_0028BB91:
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x3Cu);
    W32(c.ecx + 0x3Cu, c.edx);
loc_0028BB9F:
    W32(c.esi + 0x1D0u, R32(c.esi + 0x1D0u) - 1u);
    c.eax = R32(c.esi + c.edi * 4 + 0x4u);
    if (c.eax == 0) goto loc_0028BBBD;
    c.edx = R32(c.esi);
    Push(c, c.eax);
    c.ecx = c.esi;
    CallAt(c, R32(c.edx + 0x8u), 0x0028BBB5);
    W32(c.esi + c.edi * 4 + 0x4u, 0x0u);
loc_0028BBBD:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// MemContext_FindOwner (0028C380): (stack context, EBX owner): the first object of the context's list owned by EBX,
// else 0 (ret 4) (in: EBX)
void MemContext_FindOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(c.eax + 0x1CCu);
    ua = c.edx; ub = 0xFFFFFFFFu;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == ub) goto loc_0028C3C9;
loc_0028C392:
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.ecx + c.edx * 4 + 0x4u);
    c.esi = R32(c.edx + 0x10u);
    c.ecx = 0u;
    if (int32_t(c.esi) == 0) goto loc_0028C3C1;
    c.edi = c.esi;
loc_0028C3A5:
    ua = c.ecx; ub = c.edi;
    c.eax = c.ecx;
    if (ua >= ub) {
        c.eax = 0u;
    }
    c.ebp = R32(c.edx + 0x14u);
    c.eax = R32(c.ebp + c.eax * 4);
    c.ebp = R32(c.eax + 0x24u);
    if (R32(c.ebp + 0x28u) == c.ebx) goto loc_0028C3CB;
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.esi) goto loc_0028C3A5;
loc_0028C3C1:
    c.edx = R32(c.edx + 0x3Cu);
    if (c.edx != 0xFFFFFFFFu) goto loc_0028C392;
loc_0028C3C9:
    c.eax = 0u;
loc_0028C3CB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Ent_HasBlockingPart (002AFC00): (ESI entity): whether any of its parts is set, when the level asks for it (in: ESI,
// EDX)
void Ent_HasBlockingPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x194u);
    if (c.eax == 0) goto loc_002AFC7D;
    c.ecx = R32(0x95F4E0u);
    ua = uint32_t(R8(c.ecx)); ub = 0x0u;
    Push(c, c.edi);
    if (ua == ub) goto loc_002AFC57;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x390u)));
    if ((c.edx & 0xFF) == 0) goto loc_002AFC57;
    c.edx = R32(c.eax);
    c.ecx = 0u;
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;
loc_002AFC28:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.edi = R32(c.eax + 0x4u);
    if (uint32_t(R8(c.edx + c.edi * 1)) == 0x1u) {
        ua = c.ecx; ub = R32(c.eax);
        c.edx = c.ecx;
        if (ua >= ub) {
            c.edx = 0u;
        }
        c.eax = R32(c.eax + 0x4u);
        W8(c.edx + c.eax * 1, uint8_t(0x0u));
    }
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.edx) goto loc_002AFC28;
    c.edi = Pop(c);
    return Ret(c);
loc_002AFC57:
    c.edx = R32(c.eax);
    c.ecx = 0u;
    if (int32_t(c.edx) == 0) goto loc_002AFC7C;
loc_002AFC60:
    ua = c.ecx; ub = R32(c.eax);
    c.edx = c.ecx;
    if (ua >= ub) {
        c.edx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    W8(c.edx + c.eax * 1, uint8_t(0x0u));
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax);
    c.ecx = c.ecx + 1u;
    if (c.ecx < c.edx) goto loc_002AFC60;
loc_002AFC7C:
    c.edi = Pop(c);
loc_002AFC7D:
    return Ret(c);
}

// G_EntUnlink (002B7900): an entity unlinked from the one it is linked to and its link freed (in: EAX)
void G_EntUnlink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x3CCu);
    c.edx = 0u;
    if (c.esi == c.edx) goto loc_002B7A26;
    c.ecx = R32(c.eax + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x20u, c.ecx);
    c.ecx = R32(c.eax + 0x144u);
    W32(c.eax + 0x24u, c.ecx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x140u);
    W32(c.eax + 0x140u, c.ecx);
    c.ecx = R32(c.eax + 0x144u);
    W32(c.eax + 0x144u, c.ecx);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.eax + 0x148u, c.ecx);
    c.ecx = R32(c.eax + 0x150u);
    W32(c.eax + 0x44u, c.ecx);
    c.ecx = R32(c.eax + 0x154u);
    W32(c.eax + 0x48u, c.ecx);
    c.ecx = R32(c.eax + 0x158u);
    W32(c.eax + 0x4Cu, c.ecx);
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0x3Cu, c.edx);
    W32(c.eax + 0x40u, c.edx);
    W32(c.eax + 0x58u, c.xmm[0].u[0]);
    W32(c.eax + 0x54u, c.xmm[0].u[0]);
    W32(c.eax + 0x50u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x150u);
    W32(c.eax + 0x150u, c.ecx);
    c.ecx = R32(c.eax + 0x154u);
    W32(c.eax + 0x154u, c.ecx);
    c.ecx = R32(c.eax + 0x158u);
    Push(c, c.ebx);
    W32(c.eax + 0x158u, c.ecx);
    c.ebx = R32(c.esi);
    c.ecx = R32(c.ebx + 0x3D0u);
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);
    if (ua == ub) goto loc_002B79F1;
loc_002B79D0:
    c.edi = c.ecx;
    c.ecx = R32(c.ecx + 0x3CCu);
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx != c.eax) goto loc_002B79D0;
    if (c.edi == c.edx) goto loc_002B79F1;
    c.ecx = R32(c.edi + 0x3CCu);
    c.edi = R32(c.esi + 0x4u);
    W32(c.ecx + 0x4u, c.edi);
    goto loc_002B79FA;
loc_002B79F1:
    c.ecx = R32(c.esi + 0x4u);
    W32(c.ebx + 0x3D0u, c.ecx);
loc_002B79FA:
    if (R32(c.eax + 0x23Cu) == c.edx) goto loc_002B7A12;
    c.ebx = R32(c.ebx + 0x248u);
    if (c.ebx == c.edx) goto loc_002B7A12;
    W8(c.ebx + 0x238u, uint8_t((c.edx & 0xFF)));
loc_002B7A12:
    c.ecx = R32(0x95F598u);
    Push(c, c.esi);
    W32(c.eax + 0x3CCu, c.edx);
    CallAt(c, 0x00044910, 0x002B7A24);
    c.edi = Pop(c);
    c.ebx = Pop(c);
loc_002B7A26:
    c.esi = Pop(c);
    return Ret(c);
}

// G_FreeAllEntities (002C3870): every entity freed
void G_FreeAllEntities(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    c.ebx = 0u;
    if (c.edi == c.esi) goto loc_002C38AD;
loc_002C3890:
    c.eax = R32(c.esi);
    if (c.eax != c.ebx) {
        Push(c, c.ebx);
        Push(c, c.eax);
        W8(0x8D50D4u, uint8_t((c.ebx & 0xFF)));
        CallAt(c, 0x002BE420, 0x002C38A3);
        c.esp = c.esp + 0x8u;
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002C3890;
loc_002C38AD:
    c.edi = Pop(c);
    W32(c.ebp + 0x4u, c.ebx);
    c.esi = Pop(c);
    W32(c.ebp + 0x8u, c.ebx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// G_FreeZoneEntities (002C38C0): (stack: zone): every entity of that zone freed (in: ECX)
void G_FreeZoneEntities(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002C3918;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    c.ecx = c.ecx;
loc_002C38E0:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002C3910;
    c.ecx = R32(c.eax + 0x220u);
    if (c.ecx == 0xFFFFFFFFu) {
        c.ecx = R32(0x95F638u);
        c.ecx = R32(c.ecx + 0x34u);
    }
    if (c.ecx != c.ebp) goto loc_002C3910;
    Push(c, 0x0u);
    Push(c, c.eax);
    W8(0x8D50D4u, uint8_t(0x0u));
    CallAt(c, 0x002BE420, 0x002C390D);
    c.esp = c.esp + 0x8u;
loc_002C3910:
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002C38E0;
    c.ebp = Pop(c);
loc_002C3918:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// G_RelinkLinkedEntities (002C3960): (EAX entity): its vehicle tags cached and the tags of the entities linked to it
// looked up again (in: EAX)
void G_RelinkLinkedEntities(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x248u);
    if (c.eax != 0) {
        Push(c, c.esi);
        CallAt(c, 0x0024DC70, 0x002C3974);
        c.esp = c.esp + 0x4u;
    }
    c.ebx = R32(c.esi + 0x3D0u);
    if (c.ebx == 0) goto loc_002C3997;
loc_002C3981:
    c.eax = R32(c.ebx + 0x3CCu);
    c.esi = R32(c.eax + 0x4u);
    c.ecx = c.edi;
    CallAt(c, 0x002BE510, 0x002C3991);
    ua = c.esi;
    c.ebx = c.esi;
    if (ua != 0) goto loc_002C3981;
loc_002C3997:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_FreeAllDObjs (002E8BB0): every entity's DObj freed (in: EBX)
void G_FreeAllDObjs(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002E8BDC;
loc_002E8BC8:
    c.eax = R32(c.esi);
    if (c.eax != 0) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002E8B40, 0x002E8BD5);
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002E8BC8;
loc_002E8BDC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EntDetachAll (002E91F0): every model attached to an entity detached
void G_EntDetachAll(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.ebp + 0x3DCu;
    c.edi = 0x7u;
loc_002E9202:
    c.ecx = c.esi;
    W32(c.esi - 0x4u, 0x0u);
    CallAt(c, 0x0011D660, 0x002E9210);
    c.esi = c.esi + 0x8u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_002E9202;
    Push(c, c.ebp);
    W8(c.ebp + 0x299u, uint8_t(0x0u));
    CallAt(c, 0x002E8BE0, 0x002E9223);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_EntDetach (002E9370): a model detached from an entity by name and tag (in: ECX, EDI)
void G_EntDetach(X86Context& c) {
    c.esp = c.esp - 0x24u;
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;
    c.ecx = R32(c.edi + 0x220u);
    if (c.ecx != 0xFFFFFFFFu) goto loc_002E938B;
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
loc_002E938B:
    Push(c, c.esi);
    c.esi = 0u;
    c.eax = c.edi + 0x3D8u;
loc_002E9394:
    if (R32(c.eax) != 0x0u) {
        c.esi = c.esi + 1u;
        c.eax = c.eax + 0x8u;
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9394;
        c.eax = 0u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x24u;
        return Ret(c);
    }
    c.edx = R32(0x95F6ACu);
    c.eax = R32(c.esp + 0x2Cu);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00241F40, 0x002E93BF);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, 0x1Fu);
    c.edx = c.esp + 0xCu;
    W32(c.edi + c.esi * 8 + 0x3D8u, c.eax);
    Push(c, c.edx);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    CallAt(c, 0x000442E0, 0x002E93E0);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    W8(c.esp + 0x3Bu, uint8_t((c.ecx & 0xFF)));
    CallAt(c, 0x001FA3B2, 0x002E93F2);
    c.esp = c.esp + 0x14u;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ecx = c.edi + c.esi * 8 + 0x3DCu;
    CallAt(c, 0x0011DD20, 0x002E9406);
    c.eax = R32(c.esp + 0x34u);
    if (c.eax != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x299u)));
        SetLow8(c.edx, 0x1u);
        c.ecx = c.esi;
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
        SetLow8(c.eax, (c.eax & 0xFF) | (c.edx & 0xFF));
        W8(c.edi + 0x299u, uint8_t((c.eax & 0xFF)));
    }
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x002E9428);
    c.esp = c.esp + 0x4u;
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// G_SpawnEntitiesFromString (002EE4D0): the level's entities spawned: worldspawn, vehicle nodes and the rest
void G_SpawnEntitiesFromString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.eax = c.ebp + 0x4u;
    Push(c, c.edi);
    c.ebx = 0u;
    W32(c.esp + 0x14u, c.eax);
loc_002EE4E1:
    c.ecx = R32(c.esp + 0x14u);
    c.esi = R32(c.ecx);
    if (c.esi == 0) goto loc_002EE533;
    c.eax = R32(c.esi + 0xCu);
    if (c.eax != 0) {
        CallAt(c, 0x002C5E30, 0x002EE4F7);
    }
    c.eax = R32(c.esi + 0x10u);
    c.edi = 0u;
    if (int32_t(c.eax) == 0) goto loc_002EE512;
loc_002EE500:
    Push(c, c.ebx);
    c.ecx = c.edi;
    c.edx = c.ebp;
    CallAt(c, 0x002EDF30, 0x002EE50A);
    c.eax = R32(c.esi + 0x10u);
    c.edi = c.edi + 1u;
    if (c.edi < c.eax) goto loc_002EE500;
loc_002EE512:
    c.eax = R32(c.esi + 0x28u);
    c.edi = 0u;
    if (int32_t(c.eax) == 0) goto loc_002EE533;
    goto loc_002EE520;
loc_002EE520:
    c.edx = c.edi;
    c.ecx = c.ebx;
    c.eax = c.ebp;
    CallAt(c, 0x002B89F0, 0x002EE52B);
    c.eax = R32(c.esi + 0x28u);
    c.edi = c.edi + 1u;
    if (c.edi < c.eax) goto loc_002EE520;
loc_002EE533:
    c.ecx = R32(c.esp + 0x14u);
    c.ebx = c.ebx + 1u;
    c.ecx = c.ecx + 0x4u;
    ua = c.ebx; ub = 0x63u;
    W32(c.esp + 0x14u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_002EE4E1;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002207F0) { decomp::G_GrenadeLandedNotifyActors(ctx); }
DECOMP_FUNC(00249010) { decomp::SpawnVarBlocks_Free(ctx); }
DECOMP_FUNC(00249B90) { decomp::G_SetSpawnVarsFromList(ctx); }
DECOMP_FUNC(00249CD0) { decomp::G_SpawnVector(ctx); }
DECOMP_FUNC(00249FD0) { decomp::G_ParseTeamField(ctx); }
DECOMP_FUNC(0024C9F0) { decomp::G_FlushEntityListChanges(ctx); }
DECOMP_FUNC(0024CB10) { decomp::G_QueueEntityRemove(ctx); }
DECOMP_FUNC(0024E980) { decomp::G_ParseSkillFields(ctx); }
DECOMP_FUNC(0024FE10) { decomp::G_FreeAnimTrees(ctx); }
DECOMP_FUNC(00251140) { decomp::G_FindSpawnFunc(ctx); }
DECOMP_FUNC(00251240) { decomp::G_InitAnimTrees(ctx); }
DECOMP_FUNC(002513C0) { decomp::G_ShutdownGame(ctx); }
DECOMP_FUNC(0025B4D0) { decomp::G_DObjAdvanceAnimsUntilDone(ctx); }
DECOMP_FUNC(00262040) { decomp::Door_StartRotate(ctx); }
DECOMP_FUNC(00262B40) { decomp::Mover_ReverseTeam(ctx); }
DECOMP_FUNC(00262BA0) { decomp::MatchTeam(ctx); }
DECOMP_FUNC(00262D70) { decomp::SP_turret(ctx); }
DECOMP_FUNC(00269CB0) { decomp::G_CallSpawnByClassname(ctx); }
DECOMP_FUNC(0028BB50) { decomp::MemContext_FreeSlot(ctx); }
DECOMP_FUNC(0028C380) { decomp::MemContext_FindOwner(ctx); }
DECOMP_FUNC(002AFC00) { decomp::Ent_HasBlockingPart(ctx); }
DECOMP_FUNC(002B7900) { decomp::G_EntUnlink(ctx); }
DECOMP_FUNC(002C3870) { decomp::G_FreeAllEntities(ctx); }
DECOMP_FUNC(002C38C0) { decomp::G_FreeZoneEntities(ctx); }
DECOMP_FUNC(002C3960) { decomp::G_RelinkLinkedEntities(ctx); }
DECOMP_FUNC(002E8BB0) { decomp::G_FreeAllDObjs(ctx); }
DECOMP_FUNC(002E91F0) { decomp::G_EntDetachAll(ctx); }
DECOMP_FUNC(002E9370) { decomp::G_EntDetach(ctx); }
DECOMP_FUNC(002EE4D0) { decomp::G_SpawnEntitiesFromString(ctx); }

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

// G_DropActorsToFloorAtInit (0020E9A0): every actor dropped to the floor when the level starts
void G_DropActorsToFloorAtInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x2ABCu;
    CallAt(c, 0x001F0FB0, 0x0020E9AA);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0x1Cu;
    c.edx = 0x97A8C0u;
    CallAt(c, 0x00014CA0, 0x0020E9BB);
    c.ebx = 0u;
    W32(c.esp + 0xC4u, c.ebx);
    c.eax = c.esp + 0xC8u;
    c.ecx = 0x540u;
loc_0020E9D0:
    W32(c.eax, c.ebx);
    W32(c.eax + 0x4u, c.ebx);
    c.eax = c.eax + 0x8u;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0020E9D0;
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = c.esp + 0x1Cu;
    c.edi = c.edi | 0xFFFFFFFFu;
    c.edx = c.esp + 0xCu;
    c.esi = c.esp + 0xC8u;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x10u, c.ecx);
    W32(c.esp + 0x14u, c.ebx);
    W32(c.esp + 0x18u, c.edi);
    CallAt(c, 0x00014BD0, 0x0020EA06);
loc_0020EA06:
    c.eax = R32(c.esp + 0x18u);
    if (c.eax == c.edi) {
        if (R32(c.esp + 0x14u) == c.edi) goto loc_0020EA71;
    }
    c.edx = R32(c.eax * 8 + 0x97A968u);
    c.ecx = R32(c.edx + 0x224u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    ua = c.eax; ub = 0x540u;
    W32(c.esi, c.ecx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020EA46;
    c.ecx = c.ecx >> 12u;
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020EA46;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0020EA46:
    c.eax = R32(c.edi + 0x134u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.edx + 0x2A4u);
    c.esi = c.esi + 0x8u;
    if ((((c.eax >> 8) & 0xFF) & 0x10u) != 0) {
        W32(c.edx + 0x134u, c.ebx);
    }
    c.edx = c.esp + 0xCu;
    CallAt(c, 0x00014BD0, 0x0020EA6C);
    c.edi = c.edi | 0xFFFFFFFFu;
    goto loc_0020EA06;
loc_0020EA71:
    c.edx = R32(c.esp + 0x1Cu);
    c.ecx = c.esp + 0x1Cu;
    W32(c.esp + 0x10u, c.edx);
    c.edx = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x14u, c.ebx);
    W32(c.esp + 0x18u, c.edi);
    CallAt(c, 0x00014BD0, 0x0020EA92);
    c.edi = 0xFFFFFFFEu;
loc_0020EA97:
    c.eax = R32(c.esp + 0x18u);
    if (c.eax == 0xFFFFFFFFu) {
        if (R32(c.esp + 0x14u) == c.eax) goto loc_0020EACC;
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);
    if (uint32_t(R8(c.esi)) != 0xCu) goto loc_0020EAC1;
    CallAt(c, 0x0020E5A0, 0x0020EAB7);
    if (c.eax == 0) goto loc_0020EAC1;
    W32(c.esi + 0xD4u, R32(c.esi + 0xD4u) & c.edi);
loc_0020EAC1:
    c.edx = c.esp + 0xCu;
    CallAt(c, 0x00014BD0, 0x0020EACA);
    goto loc_0020EA97;
loc_0020EACC:
    c.eax = c.esp + 0xC4u;
    CallAt(c, 0x0002BF00, 0x0020EAD8);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x2ABCu;
    return Ret(c);
}

// VehNode_FillUnsetValue0c (00247E60): each vehicle node without its value (+0xC) given the next set one's (in: EDI)
void VehNode_FillUnsetValue0c(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.ecx = R32(c.edi * 4 + 0x95C228u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
        return Ret(c);
    }
    c.eax = R32(c.ecx + 0x3Cu);
    LoadSS(c, 2, R32(0x83EB34u));
    c.eax = c.eax << 4u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(0x94D4D8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4] = c.xmm[2];
    if (int32_t(ua) < 0) goto loc_00247EEE;
    c.eax = R32(c.eax * 4 + 0x95C228u);
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247EEE;
    Push(c, c.ebx);
    c.edi = c.edi;
loc_00247EB0:
    LoadSS(c, 5, R32(c.eax + 0x38u));
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[5];
    LoadSS(c, 5, R32(c.eax + 0xCu));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = c.eax << 4u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247EED;
        if (c.eax == c.edi) goto loc_00247EED;
        c.eax = R32(c.eax * 4 + 0x95C228u);
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247EB0;
        goto loc_00247EED;
    }
    LoadSS(c, 4, R32(c.eax + 0xCu));
loc_00247EED:
    c.ebx = Pop(c);
loc_00247EEE:
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247F31;
loc_00247EF4:
    LoadSS(c, 5, R32(c.ecx + 0xCu));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) {
        c.eax = R32(c.ecx + 0x3Cu);
        c.eax = c.eax << 18u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247F31;
        if (c.eax == c.edi) goto loc_00247F31;
        LoadSS(c, 5, R32(c.ecx + 0x38u));
        c.ecx = R32(c.eax * 4 + 0x95C228u);
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];
        c.xmm[3] = c.xmm[5];
        if (int32_t(ua) < int32_t(ub)) goto loc_00247EF4;
        goto loc_00247F31;
    }
    LoadSS(c, 2, R32(c.ecx + 0xCu));
loc_00247F31:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00247F65;
        c.xmm[0] = c.xmm[2];
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[4];
        return Ret(c);
    }
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00247F65;
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
loc_00247F65:
    return Ret(c);
}

// VehNode_FillUnsetValue08 (00247F70): each vehicle node without its value (+0x8) given the next set one's (in: EDI)
void VehNode_FillUnsetValue08(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};
    c.edi = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.ecx = R32(c.edi * 4 + 0x95C228u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
        return Ret(c);
    }
    c.eax = R32(c.ecx + 0x3Cu);
    LoadSS(c, 2, R32(0x83EB34u));
    c.eax = c.eax << 4u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    ua = c.eax;
    Push(c, c.esi);
    c.esi = R32(0x94D4D8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4] = c.xmm[2];
    if (int32_t(ua) < 0) goto loc_00247FFE;
    c.eax = R32(c.eax * 4 + 0x95C228u);
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00247FFE;
    Push(c, c.ebx);
    c.edi = c.edi;
loc_00247FC0:
    LoadSS(c, 5, R32(c.eax + 0x38u));
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[5];
    LoadSS(c, 5, R32(c.eax + 0x8u));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = c.eax << 4u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00247FFD;
        if (c.eax == c.edi) goto loc_00247FFD;
        c.eax = R32(c.eax * 4 + 0x95C228u);
        c.ebx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_00247FC0;
        goto loc_00247FFD;
    }
    LoadSS(c, 4, R32(c.eax + 0x8u));
loc_00247FFD:
    c.ebx = Pop(c);
loc_00247FFE:
    c.edx = 0u;
    if (int32_t(c.esi) <= 0) goto loc_00248041;
loc_00248004:
    LoadSS(c, 5, R32(c.ecx + 0x8u));
    c.edx = c.edx + 1u;
    if (!(c.xmm[5].f[0] >= c.xmm[0].f[0])) {
        c.eax = R32(c.ecx + 0x3Cu);
        c.eax = c.eax << 18u;
        c.eax = uint32_t(int32_t(c.eax) >> 18u);
        if (int32_t(c.eax) < 0) goto loc_00248041;
        if (c.eax == c.edi) goto loc_00248041;
        LoadSS(c, 5, R32(c.ecx + 0x38u));
        c.ecx = R32(c.eax * 4 + 0x95C228u);
        c.eax = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
        ua = c.eax; ub = c.esi;
        c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];
        c.xmm[3] = c.xmm[5];
        if (int32_t(ua) < int32_t(ub)) goto loc_00248004;
        goto loc_00248041;
    }
    LoadSS(c, 2, R32(c.ecx + 0x8u));
loc_00248041:
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_00248075;
        c.xmm[0] = c.xmm[2];
        return Ret(c);
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0] = c.xmm[4];
        return Ret(c);
    }
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_00248075;
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];
loc_00248075:
    return Ret(c);
}

// G_ParseSpawnVarsField (00249160): a spawn var parsed into an entity field by its type (in: ECX, EDI)
void G_ParseSpawnVarsField(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    c.eax = R32(c.eax * 4 + 0x95C228u);
    W16(c.edi, uint16_t((c.ecx & 0xFFFF)));
    W16(c.edi + 0x2u, uint16_t(0x0u));
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.edi + 0x8u, c.ecx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.edi + 0xCu, c.edx);
    if ((R32(c.eax + 0x3Cu) & 0x30000000u) != 0) {
        LoadSS(c, 0, R32(0x83EB20u));
    }
    W32(c.edi + 0x10u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax + 0x14u);
    W32(c.edi + 0x14u, c.ecx);
    c.edx = R32(c.eax + 0x18u);
    W32(c.edi + 0x18u, c.edx);
    c.ecx = R32(c.eax + 0x1Cu);
    W32(c.edi + 0x1Cu, c.ecx);
    c.edx = R32(c.eax + 0x2Cu);
    W32(c.edi + 0x20u, c.edx);
    c.ecx = R32(c.eax + 0x30u);
    W32(c.edi + 0x24u, c.ecx);
    c.edx = R32(c.eax + 0x34u);
    W32(c.edi + 0x28u, c.edx);
    c.ecx = R32(c.eax + 0x14u);
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(c.eax + 0x18u);
    Push(c, c.esi);
    W32(c.edi + 0x30u, c.edx);
    c.eax = R32(c.eax + 0x1Cu);
    c.esi = c.edi + 0x38u;
    c.ecx = c.esi;
    W32(c.edi + 0x34u, c.eax);
    CallAt(c, 0x0011D660, 0x002491DE);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x002491E6);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    c.esi = c.edi + 0x78u;
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x00249265);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024926D);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SpawnStructField (0024B1A0): a spawn var parsed into a struct field by its type (in: ECX, EAX)
void G_SpawnStructField(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    c.esi = c.ebp + 0x38u;
    Push(c, c.edi);
    c.ecx = c.esi;
    SetLow16(c.edi, (c.eax & 0xFFFF));
    CallAt(c, 0x0011D660, 0x0024B1B6);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024B1BE);
    c.eax = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.eax = c.eax & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.eax);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    c.ebx = c.ebp + 0x78u;
    c.ecx = c.ebx;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    CallAt(c, 0x0011D660, 0x0024B23A);
    c.ecx = c.ebx + 0x4u;
    CallAt(c, 0x0011D660, 0x0024B242);
    c.edx = R32(c.ebx + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.ebx + 0x3Cu, c.edx);
    W32(c.ebx + 0x1Cu, c.xmm[0].u[0]);
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);
    W32(c.ebx + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.ebx + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    c.eax = c.eax | 0xFFFFFFFu;
    ua = (c.edi & 0xFFFF);
    W32(c.ebx + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    W32(c.ebx + 0x34u, c.xmm[1].u[0]);
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);
    W32(c.ebx + 0x3Cu, c.eax);
    if (int16_t(ua) < 0) goto loc_0024B346;
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x1Cu)));
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024B346;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.edx = R32(c.eax * 4 + 0x95C228u);
    c.ecx = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));
    c.edi = R32(c.ecx * 4 + 0x95C228u);
    W32(c.esp + 0x18u, c.eax);
    W32(c.esp + 0x10u, c.edx);
    CallAt(c, 0x00248080, 0x0024B2EB);
    c.esi = c.ebx;
    CallAt(c, 0x00248080, 0x0024B2F2);
    c.eax = R32(c.ebp + 0x74u);
    c.esi = R32(c.esp + 0x18u);
    c.ecx = R32(c.ebp + 0x74u);
    c.eax = c.eax ^ c.esi;
    c.eax = c.eax & 0x3FFFu;
    c.ecx = c.ecx ^ c.eax;
    c.eax = R32(c.esp + 0x10u);
    W32(c.ebp + 0x74u, c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x14u);
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x18u);
    c.esi = c.ebp + 0x58u;
    W32(c.ebp + 0x5Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x1Cu);
    W32(c.ebp + 0x60u, c.xmm[0].u[0]);
    CallAt(c, 0x00297770, 0x0024B341);
    W32(c.ebp + 0x70u, c.xmm[0].u[0]);
loc_0024B346:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// VehPath_GetNodeAngles (0024B350): the angles along a vehicle path at a node (in: ECX)
void VehPath_GetNodeAngles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x20u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp)))));
    c.eax = R32(c.eax * 4 + 0x95C228u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    c.edx = c.edi;
    c.edx = c.edx << 18u;
    if (int32_t(c.edx) < 0) {
        if ((c.edi & 0x30000000u) == 0) goto loc_0024B51B;
        c.edx = R32(c.eax + 0x2Cu);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x30u);
        W32(c.ecx + 0x4u, c.edx);
        c.eax = R32(c.eax + 0x34u);
        c.edi = Pop(c);
        W32(c.ecx + 0x8u, c.eax);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x3Cu);
    c.edx = c.esi;
    c.edx = c.edx << 18u;
    c.edx = uint32_t(int32_t(c.edx) >> 18u);
    ua = c.esi; ub = 0x30000000u;
    c.edx = R32(c.edx * 4 + 0x95C228u);
    if ((ua & ub) == 0) {
        if ((R32(c.edx + 0x3Cu) & 0x30000000u) == 0) goto loc_0024B51A;
    }
    c.esi = c.edi * 4;
    c.esi = uint32_t(int32_t(c.esi) >> 30u);
    if (c.esi != 0) {
        if ((R32(c.edx + 0x3Cu) & 0x30000000u) != 0) {
            LoadSS(c, 0, R32(c.eax + 0x2Cu));
            W32(c.esp + 0xCu, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.eax + 0x30u));
            W32(c.esp + 0x10u, c.xmm[0].u[0]);
            LoadSS(c, 0, R32(c.eax + 0x34u));
            goto loc_0024B416;
        }
        if (c.esi != 0) goto loc_0024B439;
    }
    if ((R32(c.edx + 0x3Cu) & 0x30000000u) == 0) goto loc_0024B439;
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
loc_0024B416:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x2Cu));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x30u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x34u));
    goto loc_0024B474;
loc_0024B439:
    LoadSS(c, 0, R32(c.eax + 0x2Cu));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x30u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x34u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
loc_0024B474:
    LoadSS(c, 2, R32(0x83EB60u));
    LoadSS(c, 5, R32(0x83EBCCu));
    LoadSS(c, 6, R32(0x83EBD0u));
    LoadSS(c, 3, R32(0x83EBD8u));
    LoadSS(c, 4, R32(0x83EBD4u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    c.eax = 0u;
    goto loc_0024B4B0;
loc_0024B4B0:
    LoadSS(c, 0, R32(c.esp + c.eax * 1 + 0x18u));
    LoadSS(c, 1, R32(c.esp + c.eax * 1 + 0xCu));
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];
    if (c.xmm[7].f[0] > c.xmm[2].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    }
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[1].f[0];
    if (c.xmm[6].f[0] > c.xmm[7].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.eax + c.ecx * 1, c.xmm[0].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.edx = c.edx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    }
    W32(c.eax + c.ecx * 1, c.xmm[0].u[0]);
    c.eax = c.eax + 0x4u;
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0024B4B0;
loc_0024B51A:
    c.esi = Pop(c);
loc_0024B51B:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// InitScriptMover (0024C3B0): a script mover set up: its trajectory and think
void InitScriptMover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(0x98B84Cu);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83B07Cu;
        W32(0x98B84Cu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024C3D3);
        W32(0x98B848u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B074u;
        W32(0x98B84Cu, c.ebx);
        CallAt(c, 0x00292FE0, 0x0024C3F0);
        W32(0x98B844u, c.eax);
    }
    c.edx = R32(0x98B848u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x42C80000u);
    CallAt(c, 0x00249DA0, 0x0024C40A);
    LoadSS(c, 0, R32(0x83EB20u));
    c.ebx = c.eax;
    c.eax = R32(0x98B844u);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp + 0x18u;
    c.edi = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00249CD0, 0x0024C43B);
    if (c.ebx == 0) {
        if (c.eax == 0) goto loc_0024C4D3;
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));
    LoadSS(c, 0, R32(0x83EB8Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edi = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edi) > int32_t(0xFFu)) {
        c.edi = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edx) > int32_t(0xFFu)) {
        c.edx = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.ecx) > int32_t(0xFFu)) {
        c.ecx = 0xFFu;
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    if (int32_t(c.eax) > int32_t(0xFFu)) {
        c.eax = 0xFFu;
    }
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.ecx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edi;
    W32(c.esi + 0xA8u, c.eax);
loc_0024C4D3:
    W32(c.esi + 0x330u, 0x2u);
    W32(c.esi + 0xD4u, 0x80u);
    W8(c.esi, uint8_t(0x7u));
    c.ecx = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.eax);
    W32(c.esi + 0x14u, 0x0u);
    c.ecx = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.ecx);
    c.edx = R32(c.esi + 0x154u);
    W32(c.esi + 0x48u, c.edx);
    c.eax = R32(c.esi + 0x158u);
    W32(c.esi + 0x4Cu, c.eax);
    c.eax = R32(c.esi + 0x2A4u);
    c.eax = c.eax | 0x8000u;
    c.edi = Pop(c);
    W32(c.esi + 0x38u, 0x0u);
    W32(c.esi + 0x2A4u, c.eax);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_FindTeams (0024CBD0): the movers of each team linked together under a leader
void G_FindTeams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC8u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0x30u;
    c.edx = 0x97A8C0u;
    CallAt(c, 0x00014CA0, 0x0024CBE8);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.esp + 0x30u;
    c.edx = c.esp + 0x10u;
    W32(c.esp + 0x10u, c.eax);
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, 0x0u);
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);
    CallAt(c, 0x00014BD0, 0x0024CC11);
    c.ebx = 0x10u;
    goto loc_0024CC20;
loc_0024CC20:
    c.ecx = R32(c.esp + 0x1Cu);
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.edx = R32(c.esp + 0x18u);
    if (ua == ub) {
        if (c.edx == 0xFFFFFFFFu) goto loc_0024CD57;
    }
    c.edi = R32(c.ecx * 8 + 0x97A968u);
    c.eax = R32(c.edi + 0x2F8u);
    ua = c.eax;
    c.ebp = c.edi + 0x2F8u;
    if (ua == 0) goto loc_0024CD49;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024CD49;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024CD49;
    if ((uint32_t(R8(c.edi + 0x2A4u)) & (c.ebx & 0xFF)) != 0) goto loc_0024CD49;
    c.eax = R32(c.edi + 0x260u);
    if (c.eax == R32(0x97A6E8u)) {
        if ((uint32_t(R8(c.edi + 0x2A0u)) & 0x8u) == 0) goto loc_0024CD49;
    }
    c.eax = R32(c.esp + 0x10u);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.edi + 0x380u, c.edi);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x28u, c.edx);
    W32(c.esp + 0x2Cu, c.ecx);
loc_0024CCA8:
    c.edx = c.esp + 0x20u;
    CallAt(c, 0x00014BD0, 0x0024CCB1);
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0xFFFFFFFFu) {
        if (R32(c.esp + 0x28u) == c.eax) goto loc_0024CD49;
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);
    c.eax = R32(c.esi + 0x2F8u);
    ua = c.eax;
    c.ecx = c.esi + 0x2F8u;
    if (ua == 0) goto loc_0024CCA8;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024CCA8;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024CCA8;
    if ((uint32_t(R8(c.esi + 0x2A4u)) & (c.ebx & 0xFF)) != 0) goto loc_0024CCA8;
    Push(c, c.ecx);
    Push(c, c.ebp);
    CallAt(c, 0x0011D820, 0x0024CCF4);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0024CCA8;
    c.ecx = R32(c.edi + 0x37Cu);
    W32(c.esi + 0x37Cu, c.ecx);
    W32(c.edi + 0x37Cu, c.esi);
    c.ecx = R32(c.esi + 0x2A4u);
    c.edx = R32(c.esi + 0x260u);
    c.ecx = c.ecx | c.ebx;
    W32(c.esi + 0x380u, c.edi);
    W32(c.esi + 0x2A4u, c.ecx);
    if (c.edx != R32(0x97A6E8u)) goto loc_0024CCA8;
    c.eax = c.esi + 0xD0u;
    W32(c.eax, 0x0u);
    CallAt(c, 0x002AACB0, 0x0024CD44);
    goto loc_0024CCA8;
loc_0024CD49:
    c.edx = c.esp + 0x10u;
    CallAt(c, 0x00014BD0, 0x0024CD52);
    goto loc_0024CC20;
loc_0024CD57:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xC8u;
    return Ret(c);
}

// Add_Ammo (0024E7A0): ammo added to a player's weapon, up to its maximum (in: EAX)
void Add_Ammo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x18u);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.ecx + c.ebx * 4);
    c.edx = R32(c.eax + 0x5A0u);
    c.ebp = R32(c.eax + 0x598u);
    c.eax = R32(c.edi + 0x23Cu);
    c.esi = R32(c.eax + c.ebp * 4 + 0x110u);
    W32(c.esp + 0x10u, c.edx);
    c.edx = R32(c.eax + c.edx * 4 + 0x280u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(c.esp + 0x28u);
    W32(c.esp + 0x1Cu, c.esi);
    c.esi = c.esi + c.edx;
    W32(c.eax + c.ebp * 4 + 0x110u, c.esi);
    c.eax = R32(c.ecx + c.ebx * 4);
    c.ecx = R32(c.eax + 0x6ECu);
    ua = c.ecx;
    W32(c.esp + 0x14u, 0x0u);
    if (ua != 0) {
        c.esi = R32(c.edi + 0x23Cu);
        c.eax = c.ebx;
        CallAt(c, 0x002B5690, 0x0024E811);
        W32(c.esp + 0x14u, 0x1u);
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x14u);
        if (c.eax == 0) goto loc_0024E836;
    }
    c.esi = R32(c.edi + 0x23Cu);
    c.ecx = c.ebx;
    CallAt(c, 0x0024CF70, 0x0024E836);
loc_0024E836:
    c.eax = R32(c.edi + 0x240u);
    if (c.eax != 0) goto loc_0024E85B;
    c.eax = R32(c.esp + 0x14u);
    if (c.eax == 0) goto loc_0024E85B;
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + c.ebp * 4 + 0x110u, 0x0u);
    goto loc_0024E875;
loc_0024E85B:
    c.edx = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.ebp * 4 + 0x929818u);
    c.eax = c.edx + c.ebp * 4 + 0x110u;
    if (int32_t(R32(c.eax)) <= int32_t(c.ecx)) goto loc_0024E875;
    W32(c.eax, c.ecx);
loc_0024E875:
    c.ecx = R32(c.esp + 0x10u);
    c.eax = R32(c.edi + 0x23Cu);
    c.edx = R32(c.eax + c.ecx * 4 + 0x280u);
    c.eax = c.eax + c.ecx * 4 + 0x280u;
    c.ecx = R32(c.ecx * 4 + 0x935338u);
    if (int32_t(c.edx) > int32_t(c.ecx)) {
        W32(c.eax, c.ecx);
    }
    c.ecx = R32(0x95F4D8u);
    c.esi = R32(c.ecx + c.ebx * 4);
    c.eax = R32(c.esi + 0x5B0u);
    if (int32_t(c.eax) < 0) goto loc_0024E943;
    c.eax = c.ebx;
    c.ebx = R32(c.edi + 0x23Cu);
    CallAt(c, 0x002B5120, 0x0024E8BE);
    c.ebx = 0u;
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_0024E943;
    ua = R32(c.esi + 0x6ECu); ub = c.ebx;
    c.ecx = R32(c.edi + 0x23Cu);
    if (ua != ub) {
        c.edx = R32(c.esp + 0x10u);
        c.esi = R32(c.ecx + c.edx * 4 + 0x280u);
        c.ecx = c.ecx + c.edx * 4 + 0x280u;
        c.esi = c.esi + c.eax;
        W32(c.ecx, c.esi);
        c.eax = R32(c.edi + 0x23Cu);
        if (int32_t(R32(c.eax + c.edx * 4 + 0x280u)) > int32_t(c.ebx)) goto loc_0024E943;
        c.ecx = c.eax;
        c.eax = R32(c.esp + 0x24u);
        W32(c.ecx + c.edx * 4 + 0x280u, c.ebx);
        c.ecx = R32(c.edi + 0x23Cu);
        CallAt(c, 0x002B5530, 0x0024E90F);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.eax = 0u;
        c.ebx = Pop(c);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    c.edx = R32(c.ecx + c.ebp * 4 + 0x110u);
    c.ecx = c.ecx + c.ebp * 4 + 0x110u;
    c.edx = c.edx + c.eax;
    W32(c.ecx, c.edx);
    c.edx = R32(c.edi + 0x23Cu);
    if (int32_t(R32(c.edx + c.ebp * 4 + 0x110u)) >= int32_t(c.ebx)) goto loc_0024E943;
    c.eax = c.edx;
    W32(c.eax + c.ebp * 4 + 0x110u, c.ebx);
loc_0024E943:
    c.edi = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.esp + 0x10u);
    c.esi = R32(c.edi + c.ebp * 4 + 0x110u);
    c.eax = R32(c.edi + c.ecx * 4 + 0x280u);
    c.edx = R32(c.esp + 0x18u);
    c.ecx = R32(c.esp + 0x1Cu);
    c.edi = Pop(c);
    c.eax = c.eax + c.esi;
    c.esi = Pop(c);
    c.eax = c.eax - c.edx;
    c.ebp = Pop(c);
    c.eax = c.eax - c.ecx;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_ApplyDamage (00250170): damage applied to an entity through its damage callback (in: EAX, ECX, EBX)
void G_ApplyDamage(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    LoadSS(c, 0, R32(c.eax));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x24u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.esi = R32(c.edi + 0x23Cu);
    ua = c.esi;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    W32(c.esp + 0x10u, c.ebx);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    if (ua != 0) {
        W32(c.esi + 0x5D4u, R32(c.esi + 0x5D4u) + c.ebx);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.esi + 0x5D8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.esi + 0x5DCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        W32(c.esi + 0x5E0u, c.xmm[0].u[0]);
        W32(c.esi + 0x5E4u, 0x0u);
    }
    if (c.ebx == 0) goto loc_00250331;
    c.ecx = R32(c.edi + 0x350u);
    c.eax = R32(c.esp + 0x28u);
    c.ecx = c.ecx - c.ebx;
    W32(c.edi + 0x350u, c.ecx);
    c.ecx = R32(c.eax + 0x224u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.eax = c.esp + 0x14u;
    W32(c.esp + 0x10u, c.ecx);
    c.ecx = R32(0x97A67Cu);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x00026670, 0x0025021F);
    c.eax = R32(c.edi + 0x350u);
    if (int32_t(c.eax) <= 0) {
        if (c.esi != 0) {
            W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x20u);
        }
        if (int32_t(c.eax) < int32_t(0xFFFFFC19u)) {
            W32(c.edi + 0x350u, 0xFFFFFC19u);
        }
        ua = c.esi;
        c.esi = R32(c.esp + 0x28u);
        if (ua == 0) {
            c.ecx = R32(0x97A684u);
            c.edx = R32(c.esi + 0x224u);
            c.eax = c.esp + 0x10u;
            Push(c, c.eax);
            Push(c, c.ecx);
            W32(c.esp + 0x18u, c.edx);
            CallAt(c, 0x000265A0, 0x00250268);
        }
        c.eax = R32(c.edi + 0x344u);
        ua = c.eax;
        W32(c.edi + 0x374u, c.esi);
        if (ua == 0) goto loc_0025031B;
        c.edx = R32(c.esp + 0x38u);
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x38u);
        c.ecx = c.esp + 0x18u;
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x38u);
        Push(c, c.ebp);
        Push(c, c.edx);
        c.edx = R32(c.esp + 0x34u);
        Push(c, c.ecx);
        Push(c, c.ebx);
        Push(c, c.esi);
        Push(c, c.edx);
        Push(c, c.edi);
        CallAt(c, R32(c.eax * 4 + 0x8DA88Cu), 0x002502A0);
        c.esp = c.esp + 0x24u;
        goto loc_0025031B;
    }
    c.eax = R32(c.edi + 0x340u);
    if (c.eax == 0) goto loc_0025031B;
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.edi + 0x390u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.edi + 0x394u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.edi + 0x398u, c.xmm[0].u[0]);
    c.eax = R32(c.ebp);
    W32(c.edi + 0x2E0u, c.eax);
    c.ecx = R32(c.ebp + 0x4u);
    W32(c.edi + 0x2E4u, c.ecx);
    c.edx = R32(c.ebp + 0x8u);
    c.ecx = R32(c.esp + 0x38u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x34u);
    W32(c.edi + 0x2E8u, c.edx);
    c.eax = R32(c.edi + 0x340u);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x30u);
    Push(c, c.ecx);
    Push(c, c.ebp);
    Push(c, c.ebx);
    Push(c, c.edx);
    Push(c, c.edi);
    CallAt(c, R32(c.eax * 4 + 0x8DA874u), 0x00250318);
    c.esp = c.esp + 0x1Cu;
loc_0025031B:
    c.eax = R32(c.edi + 0x23Cu);
    if (c.eax == 0) goto loc_00250331;
    c.ecx = R32(c.edi + 0x350u);
    W32(c.eax + 0x100u, c.ecx);
loc_00250331:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// G_ProcessCheckpointTriggers (00251F90): the checkpoint triggers the player touches processed (in: EDI)
void G_ProcessCheckpointTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    c.eax = R32(0x98706Cu);
    c.edx = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp, c.edx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002520E1;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0x98606Cu;
    c.edi = c.edi;
loc_00251FB0:
    c.ecx = R32(c.esi);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    ua = c.eax; ub = 0x540u;
    c.ebp = c.esi;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025208C;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edi) goto loc_0025208C;
    c.edi = R32(c.eax * 8 + 0x97A968u);
    if (c.edi == 0) goto loc_0025208C;
    c.eax = R32(c.edi + 0xC4u);
    if (c.eax != R32(c.esi + 0x8u)) goto loc_0025208C;
    c.ecx = R32(c.esi + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025208C;
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.ebx) goto loc_0025208C;
    c.ebx = R32(c.eax * 8 + 0x97A968u);
    ua = c.ebx;
    W32(c.esp + 0x14u, c.ebx);
    if (ua == 0) goto loc_0025208C;
    c.ecx = R32(c.ebx + 0xC4u);
    if (c.ecx != R32(c.esi + 0xCu)) goto loc_0025208C;
    c.edx = c.edi + 0x264u;
    Push(c, 0x8353B8u);
    Push(c, c.edx);
    CallAt(c, 0x0011D7C0, 0x00252044);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0025206D;
    c.eax = R32(c.edi + 0x26Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_0025205C;
    }
    c.eax = 0u;
loc_0025205C:
    c.ebx = R32(0x95F4E0u);
    Push(c, 0x0u);
    CallAt(c, 0x002CD750, 0x00252069);
    c.ebx = R32(c.esp + 0x14u);
loc_0025206D:
    c.edx = R32(0x97A818u);
    c.eax = R32(c.ebx + 0x224u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edx);
    W32(c.esp + 0x1Cu, c.eax);
    CallAt(c, 0x000265A0, 0x00252088);
    c.edx = R32(c.esp + 0x10u);
loc_0025208C:
    c.eax = R32(0x98706Cu);
    c.eax = c.eax - 1u;
    W32(0x98706Cu, c.eax);
    c.eax = c.eax << 4u;
    c.eax = c.eax + 0x98606Cu;
    c.ecx = R32(c.eax);
    W32(c.ebp, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.ebp + 0x4u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.ebp + 0x8u, c.ecx);
    c.eax = R32(c.eax + 0xCu);
    c.edx = c.edx - 1u;
    c.esi = c.esi - 0x10u;
    W32(c.ebp + 0xCu, c.eax);
    c.eax = R32(0x98706Cu);
    c.edx = c.edx + 1u;
    c.esi = c.esi + 0x10u;
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) < int32_t(ub)) goto loc_00251FB0;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    W32(0x98706Cu, 0x0u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002520E1:
    W32(0x98706Cu, c.edx);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_RegisterCvars (002530A0): the game's cvars registered from the table
void G_RegisterCvars(X86Context& c) {
    c.eax = R32(0x8DAE40u);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_0025310E;
    Push(c, c.esi);
    c.esi = 0x8DA8F0u;
loc_002530B3:
    c.eax = R32(c.esi + 0x4u);
    c.ecx = R32(c.esi);
    c.edx = R32(c.esi - 0x4u);
    c.ebx = R32(c.esi - 0x8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029C2D0, 0x002530C6);
    c.esp = c.esp + 0xCu;
    if (c.ebx != 0) {
        c.eax = c.eax - 0x940A10u;
        c.ecx = c.eax;
        c.eax = 0x2E8BA2E9u;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = uint32_t(int32_t(c.edx) >> 3u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
        W32(c.ebx, c.eax);
        W32(c.ebx + 0x4u, 0xFFFFFFFFu);
        CallAt(c, 0x00296EC0, 0x002530F3);
    }
    c.eax = R32(c.esi - 0x8u);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x4u);
        W32(c.esi + 0x8u, c.ecx);
    }
    c.eax = R32(0x8DAE40u);
    c.edi = c.edi + 1u;
    c.esi = c.esi + 0x18u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002530B3;
    c.esi = Pop(c);
loc_0025310E:
    c.edx = R32(0x948898u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0025312A);
    c.ebx = 0x948898u;
    CallAt(c, 0x00296EC0, 0x00253134);
    c.ecx = R32(0x9482F8u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00253150);
    c.ebx = 0x9482F8u;
    CallAt(c, 0x00296EC0, 0x0025315A);
    c.eax = R32(0x94B780u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x2Cu));
    c.ecx = R32(c.eax + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x00253175);
    c.ebx = 0x94B780u;
    CallAt(c, 0x00296EC0, 0x0025317F);
    c.edx = R32(0x948538u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82DFEBu);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0025319B);
    c.esp = c.esp + 0x30u;
    c.ebx = 0x948538u;
    CallAt(c, 0x00296EC0, 0x002531A8);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_UpdateMoverLink (002545E0): a mover's linked entities moved with it (in: ECX, EAX)
void G_UpdateMoverLink(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.xmm[2] = X86Xmm{};
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x8u);
    c.esi = R32(c.edi);
    if (c.esi == 0x9u) {
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {
            c.edx = R32(0x98540Cu);
            LoadSS(c, 0, R32(0x83EB9Cu));
            W32(c.edi + 0x4u, c.edx);
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
            c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
            W32(c.edi + 0x8u, c.edx);
            c.esi = R32(c.ecx);
            W32(c.edi + 0xCu, c.esi);
            c.esi = R32(c.ecx + 0x4u);
            W32(c.edi + 0x10u, c.esi);
            c.esi = R32(c.ecx + 0x8u);
            W32(c.edi + 0x14u, c.esi);
            LoadSS(c, 1, R32(c.eax));
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
            LoadSS(c, 2, R32(c.eax + 0x4u));
            LoadSS(c, 3, R32(c.eax + 0x8u));
            c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
            c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);
            c.xmm[4].f[0] = float(int32_t(c.edx));
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
            c.xmm[4] = c.xmm[0];
            c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
            c.xmm[1] = c.xmm[0];
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
            W32(c.edi + 0x18u, c.xmm[4].u[0]);
            W32(c.edi + 0x20u, c.xmm[0].u[0]);
            W32(c.edi, 0x3u);
            W32(c.edi + 0x1Cu, c.xmm[1].u[0]);
            c.eax = 0u;
            c.edi = Pop(c);
            c.esi = Pop(c);
            c.esp = c.ebp;
            c.ebp = Pop(c);
            return Ret(c);
        }
        if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_00254693;
    }
    if (c.esi != 0x3u) goto loc_00254741;
loc_00254693:
    LoadSS(c, 0, R32(c.ebp + 0x10u));
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00254741;
    c.ecx = R32(0x98540Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
    W32(c.edi + 0x4u, c.ecx);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.edi + 0x8u, c.ecx);
    c.ecx = R32(c.eax);
    W32(c.edi + 0xCu, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.edi + 0x10u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.edi + 0x14u, c.ecx);
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);
    c.esi = c.esp + 0x10u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    CallAt(c, 0x00297770, 0x00254701);
    LoadSS(c, 3, R32(c.ebp + 0xCu));
    LoadSS(c, 0, R32(c.esp + 0x10u));
    LoadSS(c, 1, R32(c.esp + 0x14u));
    LoadSS(c, 2, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    W32(c.edi + 0x18u, c.xmm[0].u[0]);
    W32(c.edi + 0x20u, c.xmm[2].u[0]);
    W32(c.edi, 0xAu);
    W32(c.edi + 0x1Cu, c.xmm[1].u[0]);
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00254741:
    if (c.esi == 0x5u) {
        LoadSS(c, 0, R32(c.edi + 0xCu));
        c.eax = R32(0x98540Cu);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.edi + 0x10u));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.edi + 0x14u));
        c.ecx = c.esp + 0x10u;
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        CallAt(c, 0x002D62C0, 0x00254775);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        W32(c.edi + 0xCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.edi + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.edi + 0x14u, c.xmm[0].u[0]);
        goto loc_002547A9;
    }
    c.eax = R32(c.edx);
    W32(c.edi + 0xCu, c.eax);
    c.ecx = R32(c.edx + 0x4u);
    W32(c.edi + 0x10u, c.ecx);
    c.edx = R32(c.edx + 0x8u);
    W32(c.edi + 0x14u, c.edx);
loc_002547A9:
    c.eax = R32(0x98540Cu);
    W32(c.edi + 0x4u, c.eax);
    W32(c.edi, 0x0u);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Reached_ScriptMover (00255610): a script mover has reached its end: stopped and notified
void Reached_ScriptMover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x10u);
    c.eax = R32(c.esi + 0x14u);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = c.esi + 0x14u;
    if (ua == 0) goto loc_00255697;
    c.eax = R32(c.esi + 0x1Cu);
    c.edx = R32(c.esi + 0x18u);
    c.ecx = R32(0x98540Cu);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) > int32_t(c.ecx)) goto loc_00255697;
    c.ebp = R32(c.esi + 0x38Cu);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    LoadSS(c, 1, R32(c.esi + 0x384u));
    c.ecx = c.esi + 0x2C0u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.edx = c.esi + 0x2E0u;
    c.eax = c.esi + 0x2D0u;
    Push(c, c.edi);
    c.ebx = c.esi + 0x140u;
    CallAt(c, 0x002545E0, 0x0025566F);
    c.ebp = c.eax;
    c.eax = R32(0x98540Cu);
    c.esp = c.esp + 0xCu;
    c.ecx = c.ebx;
    CallAt(c, 0x002D62C0, 0x00255680);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x00255687);
    if (c.ebp == 0) goto loc_00255697;
    c.ecx = R32(0x97A72Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x00255697);
loc_00255697:
    c.eax = R32(c.esi + 0x38u);
    ua = c.eax;
    c.edi = c.esi + 0x38u;
    if (ua == 0) goto loc_002557BB;
    c.edx = R32(c.esi + 0x40u);
    c.ecx = R32(c.esi + 0x3Cu);
    c.eax = R32(0x98540Cu);
    c.edx = c.edx + c.ecx;
    if (int32_t(c.edx) > int32_t(c.eax)) goto loc_002557BB;
    c.ebp = R32(c.esi + 0x388u);
    LoadSS(c, 0, R32(c.esi + 0x300u));
    LoadSS(c, 1, R32(c.esi + 0x2F4u));
    c.ecx = c.esi + 0x310u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.edx = c.esi + 0x3A0u;
    c.eax = c.esi + 0x390u;
    Push(c, c.edi);
    c.ebx = c.esi + 0x150u;
    CallAt(c, 0x002545E0, 0x002556F5);
    c.ebp = c.eax;
    c.eax = R32(0x98540Cu);
    c.esp = c.esp + 0xCu;
    c.ecx = c.ebx;
    CallAt(c, 0x002D62C0, 0x00255706);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025570D);
    if (c.ebp == 0) goto loc_002557BB;
    LoadSS(c, 0, R32(c.ebx));
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 2, R32(0x83EBD4u));
    LoadSS(c, 3, R32(0x83EB60u));
    LoadSS(c, 4, R32(0x83EBCCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.eax & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    W32(c.ebx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    W32(c.esi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x158u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.edx = c.edx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    }
    W32(c.esi + 0x158u, c.xmm[0].u[0]);
    c.eax = R32(0x97A77Cu);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x002557BB);
loc_002557BB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_FreeLevelEntities (0025F650): the level's entities freed
void G_FreeLevelEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x8u);
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua != ub) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002BE420, 0x0025F66B);
        c.esp = c.esp + 0x8u;
    }
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_0025F69B;
loc_0025F684:
    c.eax = R32(c.esi);
    if (c.eax != c.ebx) {
        Push(c, c.ebx);
        Push(c, c.eax);
        CallAt(c, 0x002BE420, 0x0025F691);
        c.esp = c.esp + 0x8u;
    }
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_0025F684;
loc_0025F69B:
    CallAt(c, 0x00042460, 0x0025F6A0);
    c.ecx = R32(0x97D36Cu);
    c.eax = 0x97D370u;
    c.ecx = c.ecx * 4 + 0x97D370u;
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x10u, c.ecx);
    if (ua == ub) goto loc_0025F7A7;
    Push(c, c.ebp);
loc_0025F6C3:
    c.ebp = R32(c.eax);
    if (c.ebp == c.ebx) goto loc_0025F797;
    c.edi = R32(c.ebp + 0x22Cu);
    if (c.edi == c.ebx) goto loc_0025F797;
    Push(c, c.ebx);
    CallAt(c, 0x00240CE0, 0x0025F6E1);
    c.esi = R32(c.ebp + 0x238u);
    c.esp = c.esp + 0x4u;
    if (c.esi != c.ebx) {
        c.ecx = R32(c.esi + 0x568u);
        if (c.ecx != c.ebx) {
            c.edi = R32(c.esi);
            CallAt(c, 0x000B3690, 0x0025F6FF);
            Push(c, c.edi);
            CallAt(c, 0x0022C0F0, 0x0025F705);
            c.eax = R32(c.esi + 0x568u);
            c.ecx = 0x8F0470u;
            CallAt(c, 0x0002B0A0, 0x0025F715);
            c.ecx = R32(c.esi);
            W32(c.esi + 0x568u, c.ebx);
            W8(c.ecx + 0x294u, uint8_t((c.ebx & 0xFF)));
        }
        c.eax = c.esi;
        c.ecx = 0x8DFDE0u;
        CallAt(c, 0x0002AFB0, 0x0025F72F);
        W32(c.ebp + 0x238u, c.ebx);
    }
    c.edi = R32(c.ebp + 0x22Cu);
    ua = c.edi; ub = c.ebx;
    c.esi = R32(c.ebp + 0x220u);
    if (ua == ub) goto loc_0025F77A;
    Push(c, c.edi);
    CallAt(c, 0x0023CEA0, 0x0025F74B);
    if (c.esi == 0xFFFFFFFFu) goto loc_0025F771;
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0025F765;
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_0025F765;
    c.edx = R32(0x95F638u);
    c.ecx = R32(c.edx + c.esi * 4 + 0x38u);
    goto loc_0025F767;
loc_0025F765:
    c.ecx = 0u;
loc_0025F767:
    Push(c, c.edi);
    CallAt(c, 0x0028BFC0, 0x0025F76D);
    if ((c.eax & 0xFF) != 0) goto loc_0025F77A;
loc_0025F771:
    Push(c, c.edi);
    CallAt(c, 0x000428D0, 0x0025F777);
    c.esp = c.esp + 0x4u;
loc_0025F77A:
    W32(c.ebp + 0x22Cu, c.ebx);
    c.ebp = R32(c.ebp + 0x224u);
    Push(c, c.ebp);
    CallAt(c, 0x0024CAB0, 0x0025F78C);
    c.ecx = R32(c.esp + 0x18u);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
loc_0025F797:
    c.eax = c.eax + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);
    if (ua != ub) goto loc_0025F6C3;
    c.ebp = Pop(c);
loc_0025F7A7:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Jump(c, 0x002CED30);
}

// LaunchItem (0025FB20): an item entity spawned and thrown with a velocity (in: EAX)
void LaunchItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x95F638u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x34u);
    if (c.edi == 0xFFFFFFFFu) goto loc_0025FB59;
    if (int32_t(c.edi) < 0) goto loc_0025FB45;
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_0025FB45;
    c.eax = R32(c.eax + c.edi * 4 + 0x38u);
    goto loc_0025FB47;
loc_0025FB45:
    c.eax = 0u;
loc_0025FB47:
    Push(c, 0x460u);
    Push(c, 0x10u);
    c.ecx = c.eax;
    CallAt(c, 0x0028C0F0, 0x0025FB55);
    if (c.eax != 0) goto loc_0025FB6C;
loc_0025FB59:
    Push(c, 0x460u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x0025FB65);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_0025FB76;
loc_0025FB6C:
    Push(c, c.edi);
    CallAt(c, 0x002D6BA0, 0x0025FB72);
    c.edi = c.eax;
    goto loc_0025FB78;
loc_0025FB76:
    c.edi = 0u;
loc_0025FB78:
    W32(0x985374u, R32(0x985374u) + 1u);
    c.eax = R32(c.esp + 0x1Cu);
    c.ecx = c.esi;
    CallAt(c, 0x002532F0, 0x0025FB89);
    c.ecx = R32(c.edi + 0x224u);
    c.esi = c.esi << 5u;
    c.esi = c.esi + c.eax;
    W32(c.esi * 4 + 0x985E30u, c.ecx);
    c.ecx = c.ebp;
    c.ecx = c.ecx - 0x96BD10u;
    c.eax = 0x4EC4EC4Fu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    W8(c.edi, uint8_t(0x2u));
    W16(c.edi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.ebp + 0x4u);
    c.esi = c.edi + 0x25Cu;
    Push(c, c.ecx);
    c.ecx = c.esi;
    CallAt(c, 0x0011DD20, 0x0025FBCC);
    c.esi = R32(c.esi);
    if (c.esi != 0) {
        c.edx = c.esi + 0x6u;
        goto loc_0025FBD9;
    }
    c.edx = 0u;
loc_0025FBD9:
    CallAt(c, 0x00292FE0, 0x0025FBDE);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.edi + 0x260u, c.eax);
    W32(c.edi + 0x3B0u, c.ebp);
    ua = R32(c.ebp + 0x24u); ub = 0x1u;
    W32(c.edi + 0xE0u, c.xmm[0].u[0]);
    W32(c.edi + 0xE4u, c.xmm[0].u[0]);
    if (ua == ub) {
        W32(c.edi + 0xE8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(0x83EB20u));
        W32(c.edi + 0xF0u, c.xmm[0].u[0]);
        W32(c.edi + 0xF4u, c.xmm[0].u[0]);
        goto loc_0025FC55;
    }
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0xE8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.edi + 0xF0u, c.xmm[0].u[0]);
    W32(c.edi + 0xF4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EBA8u));
loc_0025FC55:
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x10u);
    c.esi = R32(c.edi + 0xD4u);
    c.edx = c.edx | 0x10u;
    W32(c.edi + 0x10u, c.edx);
    c.edx = R32(0x95F534u);
    W32(c.edi + 0x134u, 0x407C0108u);
    c.esi = c.esi | 0x200u;
    W32(c.edi + 0xD4u, c.esi);
    c.eax = R32(c.edx + 0x4u);
    c.eax = R32(c.eax + 0x224u);
    W32(c.edi + 0x1A0u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.ebp + 0xCu);
    c.edx = c.edi;
    CallAt(c, 0x002D7C60, 0x0025FCA5);
    Push(c, c.edi);
    CallAt(c, 0x002E8BE0, 0x0025FCAB);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x338u, 0x7u);
    c.ecx = R32(c.ebx);
    W32(c.edi + 0x20u, c.ecx);
    c.edx = R32(c.ebx + 0x4u);
    W32(c.edi + 0x24u, c.edx);
    c.eax = R32(c.ebx + 0x8u);
    W32(c.edi + 0x28u, c.eax);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x18u, c.eax);
    W32(c.edi + 0x1Cu, c.eax);
    c.ecx = R32(c.ebx);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.ebx + 0x4u);
    W32(c.edi + 0x144u, c.edx);
    c.eax = R32(c.ebx + 0x8u);
    W32(c.edi + 0x148u, c.eax);
    c.eax = R32(c.esp + 0x1Cu);
    W32(c.edi + 0x14u, 0x5u);
    c.ecx = R32(0x98540Cu);
    W32(c.edi + 0x18u, c.ecx);
    c.edx = R32(c.eax);
    W32(c.edi + 0x2Cu, c.edx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.edi + 0x30u, c.ecx);
    c.edx = R32(c.eax + 0x8u);
    c.esp = c.esp + 0x4u;
    W32(c.edi + 0x34u, c.edx);
    W32(c.edi + 0x2A4u, 0x40u);
    CallAt(c, 0x002D7FE0, 0x0025FD34);
    c.eax = c.edi;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_CallSpawn (00260220): an entity's spawn function called by its class name (in: EDI)
void G_CallSpawn(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x25Cu);
    c.esp = c.esp - 0x8u;
    if (c.eax == 0) goto loc_0026031D;
    if (c.eax == 0) goto loc_0026031D;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0026031D;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0026031D;
    c.eax = R32(0x983E28u);
    if (c.eax == 0) {
        CallAt(c, 0x00251140, 0x00260259);
    }
    c.eax = R32(c.edi + 0x260u);
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.eax);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    c.esi = 0x983E1Cu;
    CallAt(c, 0x000289C0, 0x00260276);
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != R32(0x983E24u)) {
        c.ecx = R32(c.eax + 0xCu);
        Push(c, c.edi);
        CallAt(c, R32(c.ecx * 8 + 0x9885E4u), 0x0026028D);
        c.esp = c.esp + 0x4u;
        c.esi = c.edi;
        CallAt(c, 0x002FB310, 0x00260297);
        c.eax = 0x1u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x25Cu);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_002602B2;
    }
    c.eax = 0u;
loc_002602B2:
    Push(c, 0x6u);
    Push(c, 0x839DC8u);
    Push(c, c.eax);
    CallAt(c, 0x001EEAF0, 0x002602BF);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) goto loc_002602DA;
    Push(c, 0x839D98u);
    CallAt(c, 0x00248AF0, 0x002602D0);
    c.esp = c.esp + 0x4u;
loc_002602D3:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002602DA:
    c.eax = R32(0x96BD48u);
    ua = c.eax;
    c.esi = 0x96BD44u;
    if (ua == 0) goto loc_002602D3;
    c.eax = R32(c.edi + 0x260u);
    c.edi = c.edi;
loc_002602F0:
    if (R32(c.esi) != c.eax) {
        c.ecx = R32(c.esi + 0x38u);
        c.esi = c.esi + 0x34u;
        if (c.ecx != 0) goto loc_002602F0;
        c.eax = 0u;
        c.esi = Pop(c);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    c.eax = c.edi;
    CallAt(c, 0x0025F7C0, 0x0026030C);
    c.esi = c.edi;
    CallAt(c, 0x002FB310, 0x00260313);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_0026031D:
    c.eax = 0u;
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_FindUnstuckPosition (00261DF0): a position near the entity where it is not stuck (in: ESI)
void G_FindUnstuckPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x88u;
    Push(c, c.ebx);
    Push(c, c.edi);
    W32(c.esp + 0x14u, 0x1u);
    c.edi = c.esi + 0xF0u;
    c.esp = c.esp;
loc_00261E10:
    c.xmm[3].f[0] = float(int32_t(R32(c.esp + 0x14u)));
    c.eax = 0u;
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);
    W32(c.esp + 0x10u, c.eax);
    goto loc_00261E30;
loc_00261E24:
    LoadSS(c, 3, R32(c.esp + 0x1Cu));
    c.eax = R32(c.esp + 0x10u);
    c.edi = c.edi;
loc_00261E30:
    LoadSS(c, 0, R32(c.eax + 0x82FE08u));
    LoadSS(c, 1, R32(c.eax + 0x82FE00u));
    LoadSS(c, 2, R32(c.eax + 0x82FE04u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x148u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esi + 0x140u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esi + 0x144u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBB8u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);
    W32(c.esp + 0x24u, c.xmm[2].u[0]);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[2].u[0]);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    W32(c.esp + 0x18u, 0x0u);
    goto loc_00261EB0;
loc_00261EB0:
    c.ecx = R32(c.esi + 0x2A8u);
    c.eax = R32(c.esi + 0x224u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esp + 0x4Cu;
    Push(c, c.edx);
    Push(c, c.edi);
    c.eax = c.esi + 0xE0u;
    Push(c, c.eax);
    c.eax = c.esp + 0x78u;
    Push(c, c.eax);
    c.ebx = c.esp + 0x4Cu;
    CallAt(c, 0x002E9AF0, 0x00261EE3);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) != 0) {
        LoadSS(c, 1, R32(c.esp + 0x28u));
        LoadSS(c, 0, R32(0x83EBB8u));
        c.eax = R32(c.esp + 0x18u);
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esp + 0x28u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esp + 0x38u));
        c.eax = c.eax + 0x10u;
        ua = c.eax; ub = 0x40u;
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esp + 0x38u, c.xmm[1].u[0]);
        W32(c.esp + 0x18u, c.eax);
        if (int32_t(ua) <= int32_t(ub)) goto loc_00261EB0;
        goto loc_00261F98;
    }
    c.ecx = R32(c.esi + 0x2A8u);
    c.eax = R32(c.esi + 0x224u);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esp + 0x5Cu;
    Push(c, c.edx);
    W32(c.esp + 0x60u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    Push(c, c.edi);
    c.eax = c.esi + 0xE0u;
    Push(c, c.eax);
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x830C1Cu);
    c.eax = c.esp + 0x78u;
    Push(c, c.eax);
    c.ebx = c.esp + 0x4Cu;
    W32(c.esp + 0x74u, c.xmm[0].u[0]);
    CallAt(c, 0x002E9AF0, 0x00261F8A);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) == 0) goto loc_00261FCC;
loc_00261F98:
    c.eax = R32(c.esp + 0x10u);
    c.eax = c.eax + 0xCu;
    ua = c.eax; ub = 0x138u;
    W32(c.esp + 0x10u, c.eax);
    if (ua < ub) goto loc_00261E24;
    c.eax = R32(c.esp + 0x14u);
    c.eax = c.eax + 0x20u;
    ua = c.eax; ub = 0xA0u;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) <= int32_t(ub)) goto loc_00261E10;
    c.eax = 0u;
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00261FCC:
    LoadSS(c, 0, R32(c.esp + 0x50u));
    LoadSS(c, 1, R32(c.esp + 0x54u));
    LoadSS(c, 2, R32(c.esp + 0x58u));
    W32(c.esi + 0x140u, c.xmm[0].u[0]);
    W32(c.esi + 0x144u, c.xmm[1].u[0]);
    W32(c.esi + 0x148u, c.xmm[2].u[0]);
    c.eax = R32(c.esi + 0x23Cu);
    ua = c.eax;
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[1].u[0]);
    W32(c.esi + 0x28u, c.xmm[2].u[0]);
    if (ua != 0) {
        W32(c.eax, c.xmm[0].u[0]);
        c.ecx = R32(c.esi + 0x23Cu);
        W32(c.ecx + 0x4u, c.xmm[1].u[0]);
        c.edx = R32(c.esi + 0x23Cu);
        W32(c.edx + 0x8u, c.xmm[2].u[0]);
    }
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_UpdatePlayerNodeClaim (00269570): the player's claim on the path node near it updated
void G_UpdatePlayerNodeClaim(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x244u);
    Push(c, 0x0u);
    Push(c, 0x42000000u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x002095C0, 0x00269591);
    c.ecx = R32(c.ebx + 0x244u);
    c.esi = c.eax;
    ua = c.esi;
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    if (ua == 0) goto loc_002695D6;
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x48u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[2].f[0] > F(0x83EFF8u))) goto loc_002695D6;
    c.esi = 0u;
loc_002695D6:
    c.eax = c.ecx + 0x48u;
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    if ((c.ecx & 0xFFFF) != 0) {
        if ((c.ecx & 0xFFFF) != 0xFFFFu) goto loc_002695EC;
    }
    c.ecx = 0u;
    goto loc_00269619;
loc_002695EC:
    c.edi = R32(0x95F4F4u);
    c.edx = 0u;
    SetLow16(c.edx, (c.ecx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.edx = (c.edx & 0xFFFF);
    c.edx = R32(c.edi + c.edx * 4 + 0x8u);
    if (c.edx == 0) {
        c.ecx = 0u;
        goto loc_00269619;
    }
    c.edi = R32(c.edx + 0x10u);
    c.ecx = c.ecx & 0x1FFu;
    c.ecx = c.ecx << 7u;
    c.ecx = c.ecx + c.edi;
loc_00269619:
    if (c.esi == c.ecx) goto loc_002696F4;
    CallAt(c, 0x00014480, 0x00269626);
    if ((c.eax & 0xFF) == 0) goto loc_0026968E;
    c.eax = R32(c.ebx + 0x23Cu);
    c.eax = R32(c.eax + 0x5F4u);
    if (c.eax == 0) goto loc_0026966D;
    c.ecx = R32(c.eax + 0x240u);
    if (c.ecx == 0) goto loc_0026966D;
    c.eax = R32(c.eax + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x00014480, 0x00269652);
    if ((c.eax & 0xFF) != 0) goto loc_0026966D;
    c.eax = R32(c.ebx + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x002BA010, 0x00269664);
    c.edx = c.eax;
    CallAt(c, 0x002BA1C0, 0x0026966B);
    goto loc_00269682;
loc_0026966D:
    c.eax = R32(c.ebx + 0x244u);
    c.eax = c.eax + 0x48u;
    CallAt(c, 0x002BA010, 0x0026967B);
    c.edx = c.eax;
    CallAt(c, 0x002BA2A0, 0x00269682);
loc_00269682:
    c.ecx = R32(c.ebx + 0x244u);
    W16(c.ecx + 0x48u, uint16_t(0x0u));
loc_0026968E:
    if (c.esi == 0) goto loc_002696F4;
    c.eax = R32(c.esi + 0x4u);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        LoadSS(c, 1, R32(c.eax + 0x140u));
        LoadSS(c, 0, R32(c.esi + 0x44u));
        LoadSS(c, 2, R32(c.eax + 0x144u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
        LoadSS(c, 1, R32(c.esi + 0x48u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        LoadSS(c, 0, R32(0x83EFF8u));
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002696F4;
    }
    c.eax = R32(c.ebx + 0x244u);
    CallAt(c, 0x002CABF0, 0x002696E7);
    c.edx = R32(c.ebx + 0x244u);
    SetLow16(c.eax, uint32_t(R16(c.esi)));
    W16(c.edx + 0x48u, uint16_t((c.eax & 0xFFFF)));
loc_002696F4:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_RunMover (0026F6D0): a mover's frame: moved along its trajectory and its team pushed (in: EAX)
void G_RunMover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x3D4u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);
    if (ua == ub) goto loc_0026F7FE;
    c.edi = c.esi;
    CallAt(c, 0x00255050, 0x0026F6F1);
    c.eax = R32(c.esi + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x14u, c.ebx);
    W32(c.esi + 0x18u, c.ebx);
    W32(c.esi + 0x1Cu, c.ebx);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x140u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x144u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x148u, c.edx);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x48u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    W32(c.esi + 0x4Cu, c.edx);
    W32(c.esi + 0x38u, c.ebx);
    W32(c.esi + 0x3Cu, c.ebx);
    W32(c.esi + 0x40u, c.ebx);
    W32(c.esi + 0x58u, c.xmm[0].u[0]);
    W32(c.esi + 0x54u, c.xmm[0].u[0]);
    W32(c.esi + 0x50u, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x150u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x154u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    W32(c.esi + 0x158u, c.edx);
    CallAt(c, 0x002D7FE0, 0x0026F7A7);
    if (R32(c.esi + 0x3D4u) == c.ebx) goto loc_0026F7FE;
    c.eax = 0x1u;
    W32(c.esi + 0x14u, c.eax);
    W32(c.esi + 0x38u, c.eax);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x2Cu, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x30u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x34u, c.edx);
    c.eax = R32(c.esi + 0x150u);
    W32(c.esi + 0x50u, c.eax);
    c.ecx = R32(c.esi + 0x154u);
    W32(c.esi + 0x54u, c.ecx);
    c.edx = R32(c.esi + 0x158u);
    Push(c, c.ebp);
    W32(c.esi + 0x58u, c.edx);
    CallAt(c, 0x0024AC50, 0x0026F7F6);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0026F7FE:
    if (R32(c.esi + 0x3CCu) != c.ebx) {
        c.eax = c.esi;
        CallAt(c, 0x002E6490, 0x0026F80D);
        goto loc_0026F862;
    }
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) {
        c.ecx = R32(c.esi + 0xD0u);
        ua = c.ecx; ub = c.ebx;
        c.eax = c.esi + 0xD0u;
        if (ua == ub) goto loc_0026F87C;
        c.edx = R32(c.esi + 0x260u);
        if (c.edx != R32(0x97A6E8u)) {
            if (c.ecx == c.ebx) goto loc_0026F87C;
            c.ecx = c.edx;
            if (c.ecx != R32(0x97A6E4u)) goto loc_0026F87C;
        }
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        W32(c.eax, c.ebx);
        c.ebx = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    if (R32(c.esi + 0x14u) == c.ebx) {
        if (R32(c.esi + 0x38u) == c.ebx) goto loc_0026F862;
    }
    Push(c, c.esi);
    CallAt(c, 0x0026E450, 0x0026F85F);
    c.esp = c.esp + 0x4u;
loc_0026F862:
    if ((R32(c.esi + 0x2A4u) & 0x20000000u) != 0) {
        CallAt(c, 0x0024E690, 0x0026F873);
    }
    Push(c, c.ebp);
    CallAt(c, 0x0024AC50, 0x0026F879);
    c.esp = c.esp + 0x4u;
loc_0026F87C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_RunEntity (002744E0): an entity's frame: think, physics and events by its type (in: EAX, EDI)
void G_RunEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(0x985408u);
    if (R32(c.esi + 0x2ACu) == c.eax) goto loc_00274655;
    W32(c.esi + 0x2ACu, c.eax);
    c.eax = R32(c.esi + 0x23Cu);
    if (c.eax != 0) goto loc_00274521;
    c.eax = R32(c.esi + 0x2A4u);
    ua = ((c.eax >> 8) & 0xFF); ub = 0x4u;
    c.eax = R32(c.esi + 0x10u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x80u;
        goto loc_0027451E;
    }
    c.eax = c.eax & 0xFFFFFF7Fu;
loc_0027451E:
    W32(c.esi + 0x10u, c.eax);
loc_00274521:
    c.ecx = R32(c.esi + 0x10u);
    ua = (c.ecx & 0xFF); ub = 0x10u;
    c.eax = R32(c.esi + 0xD4u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x200u;
        goto loc_0027453B;
    }
    c.eax = c.eax & 0xFFFFFDFFu;
loc_0027453B:
    W32(c.esi + 0xD4u, c.eax);
    c.eax = R32(c.esi + 0x244u);
    if (c.eax == 0) goto loc_0027455A;
    if (R32(c.eax + 0x4u) != 0x1u) goto loc_0027455A;
    c.ecx = c.ecx | 0x100u;
    W32(c.esi + 0x10u, c.ecx);
loc_0027455A:
    c.eax = R32(c.esi + 0x1A8u);
    if (c.eax == 0) goto loc_002745B2;
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx - c.eax;
    if (int32_t(c.ecx) <= int32_t(0xC8u)) goto loc_002745B2;
    c.eax = R32(c.esi + 0x1A4u);
    if (((c.eax & 0xFF) & 0x1u) != 0) {
        Push(c, c.edi);
        Push(c, c.esi);
        CallAt(c, 0x002BE420, 0x00274585);
        c.esp = c.esp + 0x8u;
        c.esi = Pop(c);
        return Ret(c);
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
        W32(c.esi + 0x1A4u, c.eax);
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        CallAt(c, 0x002AACB0, 0x002745A8);
    }
    W32(c.esi + 0x1A8u, 0x0u);
loc_002745B2:
    c.eax = R32(c.esi + 0x3CCu);
    if (c.eax != 0) {
        c.eax = c.esi;
        CallAt(c, 0x002E6490, 0x002745C3);
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));
    if ((c.eax & 0xFF) == 0x3u) {
        Push(c, c.ebx);
        Push(c, c.edi);
        c.ebx = c.esi;
        CallAt(c, 0x00273EF0, 0x002745D2);
        c.esp = c.esp + 0x4u;
        c.ebx = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    if ((c.eax & 0xFF) == 0x2u) {
        c.eax = R32(c.esi + 0x3CCu);
        ua = c.eax;
        Push(c, c.edi);
        if (ua == 0) goto loc_002745FC;
        CallAt(c, 0x0024AC50, 0x002745EC);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x294u)));
    if ((c.ecx & 0xFF) == 0) goto loc_00274608;
    Push(c, c.edi);
loc_002745FC:
    c.eax = c.esi;
    CallAt(c, 0x0026FB00, 0x00274603);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_00274608:
    if ((c.eax & 0xFF) == 0x4u) goto loc_0027464A;
    if ((c.eax & 0xFF) == 0x7u) goto loc_0027464A;
    if ((c.eax & 0xFF) == 0xBu) {
        if ((R32(c.esi + 0x2A4u) & 0x4000000u) != 0) goto loc_0027464A;
    }
    if ((c.eax & 0xFF) != 0) goto loc_00274635;
    if ((R32(c.esi + 0x2A4u) & 0x20000000u) == 0) goto loc_00274635;
    CallAt(c, 0x0024E690, 0x00274635);
loc_00274635:
    c.eax = R32(c.esi + 0x23Cu);
    if (c.eax != 0) goto loc_00274655;
    Push(c, c.edi);
    CallAt(c, 0x0024AC50, 0x00274645);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    return Ret(c);
loc_0027464A:
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x0026F6D0, 0x00274652);
    c.esp = c.esp + 0x4u;
loc_00274655:
    c.esi = Pop(c);
    return Ret(c);
}

// G_FriendlyChainNode (002C0480): the friendly chain node of a trigger (in: ECX)
void G_FriendlyChainNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9550F4u);
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002C05D6;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.ebx = c.ebx + 0x4Au;
    c.eax = c.ebx;
    CallAt(c, 0x00014480, 0x002C049F);
    if ((c.eax & 0xFF) != 0) {
        Push(c, c.ebp);
        c.eax = c.ebx;
        CallAt(c, 0x002B9F90, 0x002C04AB);
        c.eax = c.eax + 0x30u;
        Push(c, c.eax);
        CallAt(c, 0x0011D820, 0x002C04B4);
        c.esp = c.esp + 0x8u;
        if ((c.eax & 0xFF) != 0) goto loc_002C05D5;
    }
    c.edx = R32(c.esp + 0xCu);
    c.eax = R32(c.edx + 0x194u);
    c.ecx = R32(c.eax + 0x8u);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.ecx;
    Push(c, c.edi);
    if (ua == 0) goto loc_002C0522;
loc_002C04D4:
    c.eax = R32(c.eax + 0x14u);
    SetLow16(c.eax, uint32_t(R16(c.eax + c.esi * 2)));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) {
        c.edx = R32(c.ecx + 0x10u);
        c.eax = c.eax & 0x1FFu;
        c.eax = c.eax << 7u;
        c.eax = c.eax + c.edx;
        c.edi = c.eax;
        c.edx = c.edi + 0x30u;
        Push(c, c.ebp);
        Push(c, c.edx);
        CallAt(c, 0x0011D820, 0x002C0509);
        c.esp = c.esp + 0x8u;
        if ((c.eax & 0xFF) != 0) goto loc_002C0574;
        c.edx = R32(c.esp + 0x14u);
    }
    c.eax = R32(c.edx + 0x194u);
    c.ecx = R32(c.eax + 0x8u);
    c.esi = c.esi + 1u;
    if (c.esi != c.ecx) goto loc_002C04D4;
loc_002C0522:
    c.ecx = R32(c.edx + 0x194u);
    c.eax = R32(c.ecx + 0xCu);
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002C05B7;
    c.ebx = c.edx + 0x8u;
    c.edi = c.edi;
loc_002C0540:
    c.eax = R32(c.ebx);
    if (c.eax == 0) goto loc_002C059E;
    c.eax = R32(c.eax + 0x4u);
    if (int32_t(c.eax) <= 0) goto loc_002C059E;
    c.esi = 0u;
    c.edi = c.eax;
loc_002C0551:
    c.edx = R32(c.ebx);
    c.eax = R32(c.edx + 0x10u);
    c.ecx = c.eax + c.esi * 1 + 0x30u;
    Push(c, c.ebp);
    Push(c, c.ecx);
    CallAt(c, 0x0011D820, 0x002C0561);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_002C0591;
    c.eax = R32(c.ebp);
    if (c.eax == 0) goto loc_002C0581;
    c.eax = c.eax + 0x6u;
    goto loc_002C0583;
loc_002C0574:
    SetLow16(c.eax, uint32_t(R16(c.edi)));
    c.edi = Pop(c);
    c.esi = Pop(c);
    W16(c.ebx, uint16_t((c.eax & 0xFFFF)));
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
loc_002C0581:
    c.eax = 0u;
loc_002C0583:
    Push(c, c.eax);
    Push(c, 0x833980u);
    CallAt(c, 0x00248AF0, 0x002C058E);
    c.esp = c.esp + 0x8u;
loc_002C0591:
    c.esi = c.esi + 0x80u;
    c.edi = c.edi - 1u;
    if (c.edi != 0) goto loc_002C0551;
    c.edx = R32(c.esp + 0x14u);
loc_002C059E:
    c.eax = R32(c.esp + 0x18u);
    c.ecx = R32(c.edx + 0x194u);
    c.esi = R32(c.ecx + 0xCu);
    c.eax = c.eax + 1u;
    c.ebx = c.ebx + 0x4u;
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002C0540;
loc_002C05B7:
    c.eax = R32(c.ebp);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_002C05C5;
    }
    c.eax = 0u;
loc_002C05C5:
    Push(c, c.eax);
    Push(c, 0x833954u);
    CallAt(c, 0x00248AF0, 0x002C05D0);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C05D5:
    c.ebx = Pop(c);
loc_002C05D6:
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// G_SetPoseFromPhysics (002DDF80): an entity's pose set from its physics body (in: EAX)
void G_SetPoseFromPhysics(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = 0u;
    Push(c, c.edi);
    c.edi = c.eax;
    ua = R32(c.edi + 0x23Cu); ub = c.esi;
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x58u, c.xmm[0].u[0]);
    W32(c.edi + 0x54u, c.xmm[0].u[0]);
    W32(c.edi + 0x50u, c.xmm[0].u[0]);
    W32(c.edi + 0x18u, c.esi);
    W32(c.edi + 0x1Cu, c.esi);
    W32(c.edi + 0x3Cu, c.esi);
    W32(c.edi + 0x40u, c.esi);
    if (ua != ub) {
        c.eax = R32(c.edi + 0x150u);
        W32(c.edi + 0x44u, c.eax);
        c.ecx = R32(c.edi + 0x154u);
        W32(c.edi + 0x48u, c.ecx);
        c.edx = R32(c.edi + 0x158u);
        W32(c.edi + 0x4Cu, c.edx);
    }
    LoadSS(c, 0, R32(c.edi + 0x150u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    Push(c, c.ebx);
    c.ecx = c.edi + 0x160u;
    c.eax = c.esp + 0xCu;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x002A26A0, 0x002DE013);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.edi + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.edi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.edi + 0x158u, c.xmm[0].u[0]);
    c.ecx = c.edi + 0x140u;
    c.eax = c.edi + 0x190u;
    c.ebx = R32(c.eax);
    c.edx = c.ecx;
    W32(c.edx, c.ebx);
    c.ebx = R32(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.ebx);
    c.ebx = R32(c.eax + 0x8u);
    c.eax = R32(c.eax + 0xCu);
    W32(c.edx + 0x8u, c.ebx);
    W32(c.edx + 0xCu, c.eax);
    c.edx = R32(c.ecx);
    W32(c.edi + 0x20u, c.edx);
    c.eax = R32(c.edi + 0x144u);
    W32(c.edi + 0x24u, c.eax);
    c.edx = R32(c.edi + 0x148u);
    c.eax = R32(c.edi + 0x23Cu);
    ua = c.eax; ub = c.esi;
    W32(c.edi + 0x28u, c.edx);
    c.edx = R32(c.edi + 0x150u);
    c.ebx = Pop(c);
    if (ua != ub) {
        W32(c.edi + 0x50u, c.edx);
        c.edx = R32(c.edi + 0x154u);
        W32(c.edi + 0x54u, c.edx);
        c.edx = R32(c.edi + 0x158u);
        W32(c.edi + 0x58u, c.edx);
        goto loc_002DE0B5;
    }
    W32(c.edi + 0x44u, c.edx);
    c.edx = R32(c.edi + 0x154u);
    W32(c.edi + 0x48u, c.edx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x4Cu, c.edx);
loc_002DE0B5:
    ua = c.eax; ub = c.esi;
    W32(c.edi + 0x14u, c.esi);
    W32(c.edi + 0x38u, c.esi);
    if (ua != ub) {
        c.edx = R32(c.eax);
        W32(c.eax + 0x5B0u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.edx = R32(c.eax + 0x4u);
        W32(c.eax + 0x5B4u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.edx = R32(c.eax + 0x8u);
        W32(c.eax + 0x5B8u, c.edx);
        c.eax = R32(c.edi + 0x23Cu);
        c.ecx = R32(c.ecx);
        W32(c.eax, c.ecx);
        c.edx = R32(c.edi + 0x23Cu);
        c.eax = R32(c.edi + 0x144u);
        W32(c.edx + 0x4u, c.eax);
        c.ecx = R32(c.edi + 0x23Cu);
        c.edx = R32(c.edi + 0x148u);
        W32(c.ecx + 0x8u, c.edx);
    }
    CallAt(c, 0x002D7FE0, 0x002DE112);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GeneralLink (002E6490): an entity linked into the world by its bounds (in: EAX)
void G_GeneralLink(X86Context& c) {
    c.esp = c.esp - 0x6Cu;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x40u;
    Push(c, c.eax);
    c.eax = c.edi;
    CallAt(c, 0x002DF3E0, 0x002E64A2);
    c.eax = R32(c.edi + 0x3CCu);
    c.eax = c.eax + 0x10u;
    Push(c, c.eax);
    c.edx = c.esp + 0x18u;
    c.eax = c.esp + 0x48u;
    CallAt(c, 0x002954A0, 0x002E64B9);
    LoadSS(c, 0, R32(c.esp + 0x3Cu));
    W32(c.edi + 0x140u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x40u));
    W32(c.edi + 0x144u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.edi + 0x148u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x150u));
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    c.esp = c.esp + 0x8u;
    c.eax = c.esp + 0x4u;
    c.ecx = c.edx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    CallAt(c, 0x002A27F0, 0x002E651B);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.edi + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.edi + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.edi + 0x158u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x140u);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x20u, c.ecx);
    c.edx = R32(c.edi + 0x144u);
    W32(c.edi + 0x24u, c.edx);
    c.eax = R32(c.edi + 0x148u);
    W32(c.edi + 0x28u, c.eax);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x18u, c.eax);
    W32(c.edi + 0x1Cu, c.eax);
    c.ecx = R32(c.edi + 0x140u);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.edi + 0x144u);
    W32(c.edi + 0x144u, c.edx);
    c.ecx = R32(c.edi + 0x148u);
    W32(c.edi + 0x148u, c.ecx);
    c.edx = R32(c.edi + 0x150u);
    W32(c.edi + 0x44u, c.edx);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x48u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x50u, c.xmm[0].u[0]);
    W32(c.edi + 0x4Cu, c.edx);
    W32(c.edi + 0x38u, c.eax);
    W32(c.edi + 0x3Cu, c.eax);
    W32(c.edi + 0x40u, c.eax);
    W32(c.edi + 0x58u, c.xmm[0].u[0]);
    W32(c.edi + 0x54u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x150u);
    W32(c.edi + 0x150u, c.eax);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x154u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    W32(c.edi + 0x158u, c.edx);
    c.eax = R32(c.edi + 0x140u);
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(c.edi + 0x144u);
    W32(c.edi + 0x30u, c.ecx);
    c.edx = R32(c.edi + 0x148u);
    W32(c.edi + 0x34u, c.edx);
    c.eax = R32(c.edi + 0x150u);
    W32(c.edi + 0x50u, c.eax);
    c.ecx = R32(c.edi + 0x154u);
    W32(c.edi + 0x54u, c.ecx);
    c.edx = R32(c.edi + 0x158u);
    c.eax = 0x1u;
    W32(c.edi + 0x58u, c.edx);
    W32(c.edi + 0x14u, c.eax);
    W32(c.edi + 0x38u, c.eax);
    CallAt(c, 0x002D7FE0, 0x002E663E);
    c.edi = Pop(c);
    c.esp = c.esp + 0x6Cu;
    return Ret(c);
}

// G_EntAttach (002E9230): a model attached to an entity at a tag
void G_EntAttach(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002E9364;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E9364;
    Push(c, 0x7u);
    Push(c, 0x832870u);
    Push(c, c.ebx);
    CallAt(c, 0x001F1486, 0x002E925C);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.ebx = c.ebx + 0x7u;
    }
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.edi = c.ebp + 0x3DCu;
loc_002E9270:
    c.eax = R32(c.edi);
    if (c.eax == 0) goto loc_002E92AD;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_002E92AD;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002E92AD;
    c.ecx = R32(c.edi - 0x4u);
    if (c.ecx == 0) goto loc_002E92AD;
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    Push(c, c.eax);
    CallAt(c, 0x001F1443, 0x002E9292);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) goto loc_002E92AD;
    c.eax = R32(c.edi - 0x4u);
    c.edx = R32(c.eax + 0x48u);
    Push(c, c.ebx);
    Push(c, c.edx);
    CallAt(c, 0x001F1443, 0x002E92A6);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_002E92BD;
loc_002E92AD:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x8u;
    if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002E9270;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002E92BD:
    c.edi = c.ebp + c.esi * 8 + 0x3D8u;
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;
    W32(c.edi, 0x0u);
    CallAt(c, 0x0011D660, 0x002E92D6);
    if (int32_t(c.esi) >= int32_t(0x6u)) goto loc_002E9324;
    c.ebx = c.esi + 0x1u;
    c.edi = c.edi;
loc_002E92E0:
    c.eax = R32(c.edi + 0x8u);
    c.ecx = c.edi + 0xCu;
    Push(c, c.ecx);
    c.ecx = c.edi + 0x4u;
    W32(c.edi, c.eax);
    CallAt(c, 0x0011D600, 0x002E92F1);
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x299u)));
    c.ecx = c.ebx;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = c.esi;
    ua = (c.eax & 0xFF); ub = (c.edx & 0xFF);
    SetLow8(c.edx, 0x1u);
    if ((ua & ub) != 0) {
        SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
        SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));
        goto loc_002E9314;
    }
    SetLow8(c.edx, (c.edx & 0xFF) << (c.ecx & 31));
    SetLow8(c.edx, ~(c.edx & 0xFF));
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));
loc_002E9314:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x8u;
    c.ebx = c.ebx + 1u;
    ua = c.ebx; ub = 0x7u;
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));
    if (int32_t(ua) < int32_t(ub)) goto loc_002E92E0;
loc_002E9324:
    c.ecx = c.ebp + c.esi * 8 + 0x3DCu;
    W32(c.ebp + c.esi * 8 + 0x3D8u, 0x0u);
    CallAt(c, 0x0011D660, 0x002E933B);
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x299u)));
    SetLow8(c.eax, 0x1u);
    c.ecx = c.esi;
    SetLow8(c.eax, (c.eax & 0xFF) << (c.ecx & 31));
    Push(c, c.ebp);
    SetLow8(c.eax, ~(c.eax & 0xFF));
    SetLow8(c.edx, (c.edx & 0xFF) & (c.eax & 0xFF));
    W8(c.ebp + 0x299u, uint8_t((c.edx & 0xFF)));
    CallAt(c, 0x002E8BE0, 0x002E9357);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002E9364:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0020E9A0) { decomp::G_DropActorsToFloorAtInit(ctx); }
DECOMP_FUNC(00247E60) { decomp::VehNode_FillUnsetValue0c(ctx); }
DECOMP_FUNC(00247F70) { decomp::VehNode_FillUnsetValue08(ctx); }
DECOMP_FUNC(00249160) { decomp::G_ParseSpawnVarsField(ctx); }
DECOMP_FUNC(0024B1A0) { decomp::G_SpawnStructField(ctx); }
DECOMP_FUNC(0024B350) { decomp::VehPath_GetNodeAngles(ctx); }
DECOMP_FUNC(0024C3B0) { decomp::InitScriptMover(ctx); }
DECOMP_FUNC(0024CBD0) { decomp::G_FindTeams(ctx); }
DECOMP_FUNC(0024E7A0) { decomp::Add_Ammo(ctx); }
DECOMP_FUNC(00250170) { decomp::G_ApplyDamage(ctx); }
DECOMP_FUNC(00251F90) { decomp::G_ProcessCheckpointTriggers(ctx); }
DECOMP_FUNC(002530A0) { decomp::G_RegisterCvars(ctx); }
DECOMP_FUNC(002545E0) { decomp::G_UpdateMoverLink(ctx); }
DECOMP_FUNC(00255610) { decomp::Reached_ScriptMover(ctx); }
DECOMP_FUNC(0025F650) { decomp::G_FreeLevelEntities(ctx); }
DECOMP_FUNC(0025FB20) { decomp::LaunchItem(ctx); }
DECOMP_FUNC(00260220) { decomp::G_CallSpawn(ctx); }
DECOMP_FUNC(00261DF0) { decomp::G_FindUnstuckPosition(ctx); }
DECOMP_FUNC(00269570) { decomp::G_UpdatePlayerNodeClaim(ctx); }
DECOMP_FUNC(0026F6D0) { decomp::G_RunMover(ctx); }
DECOMP_FUNC(002744E0) { decomp::G_RunEntity(ctx); }
DECOMP_FUNC(002C0480) { decomp::G_FriendlyChainNode(ctx); }
DECOMP_FUNC(002DDF80) { decomp::G_SetPoseFromPhysics(ctx); }
DECOMP_FUNC(002E6490) { decomp::G_GeneralLink(ctx); }
DECOMP_FUNC(002E9230) { decomp::G_EntAttach(ctx); }

// ---- from g_misc_lists.cpp ----
// Small game-side helpers: a node list purged of its finished nodes, an entity's physics body let go, the player's
// view state copied out, a value taken out of an entity list, the corpse queue resized to its cvar, an object
// registered and cleared, a box query that keeps the items of one list that overlap a box.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx (and the SSE registers) as the game leaves
// them, and calls are made at the game's stack depth.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike). `ret` is the return address pushed:
// the game's own where the port's code reads it (calls return through the host stack either way)
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret = 0xFFFFFFF0u) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

uint32_t R32_g_misc_lists(uint32_t a) { return kernel::R32(a); }
void W32_g_misc_lists(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// Entity_ReleasePhysics (eax the entity): a body in the physics world (+0x244) is let go by 0x22fb30 (esi its +0x238)
// when it has one; otherwise a vehicle (+0x248) whose type is 1 has its body (+0x300) let go by 0x225520 (esi the
// body) and cleared; anything else goes through 0x225ae0
void Entity_ReleasePhysics(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 8;
    c.edi = c.eax;
    c.eax = R32_g_misc_lists(c.edi + 0x244);
    if (c.eax != 0) {
        c.esi = R32_g_misc_lists(c.edi + 0x238);
        if (c.esi != 0) Raw(0x0022FB30, {});
    } else {
        c.eax = R32_g_misc_lists(c.edi + 0x248);
        bool other = c.eax == 0;
        if (!other) {
            c.ecx = uint32_t(int32_t(kernel::G<int16_t>(c.eax + 0x178)));
            c.edx = R32_g_misc_lists(c.ecx * 4 + 0x00950A28);
            other = kernel::G<uint16_t>(c.edx + 0x20) != 1;
        }
        if (other) {
            Raw(0x00225AE0, {});
        } else {
            c.eax = R32_g_misc_lists(c.eax + 0x300);
            if (c.eax != 0) {
                c.esi = c.eax;
                Raw(0x00225520, {});
                c.eax = R32_g_misc_lists(c.edi + 0x248);
                W32_g_misc_lists(c.eax + 0x300, 0);
            }
        }
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// EntityList_Remove (value): the value taken out of the list at 0x987a78 (its count at 0x987a80; the last value moved
// into its place) with 0x97a648 counted down when it is not 0 (the list's count itself left as it is); a value not in
// the list goes through 0x280f0 (esi the list, its address on the stack)
void EntityList_Remove(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.edx = R32_g_misc_lists(0x00987A80);
    c.eax = 0;
    c.esp = esp0 - 4;
    bool found = false;
    if (int32_t(c.edx) > 0) {
        c.esi = R32_g_misc_lists(esp0 + 4);
        c.ecx = R32_g_misc_lists(0x00987A78);
        do {
            if (R32_g_misc_lists(c.ecx + c.eax * 4) == c.esi) {
                found = true;
                break;
            }
            c.eax++;
        } while (int32_t(c.eax) < int32_t(c.edx));
    }
    if (!found) {
        c.eax = esp0 + 4;
        c.esi = 0x00987A78;
        Raw(0x000280F0, {c.eax});  // (ret 4)
    } else {
        c.esi = c.eax + 1;
        if (int32_t(c.esi) < int32_t(c.edx)) {
            c.edx = R32_g_misc_lists(c.ecx + c.edx * 4 - 4);
            W32_g_misc_lists(c.ecx + c.eax * 4, c.edx);
        }
        c.eax = R32_g_misc_lists(0x0097A648);
        if (c.eax != 0) {
            c.eax--;
            W32_g_misc_lists(0x0097A648, c.eax);
        }
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}

// G_ResizeCorpseQueue: the corpse count cvar (0x950c5c) clamped to 1..16; when it is smaller than the queue's
// size (0x985418), each slot from it to the old size (0x1c bytes from 0x9881c8) that holds an entity has it freed by
// 0x2be420 (the entity from its handle, 0 for a stale one) and is cleared; the size set
void G_ResizeCorpseQueue(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebx = R32_g_misc_lists(0x00950C5C);
    if (int32_t(c.ebx) < 1) c.ebx = 1;
    else if (int32_t(c.ebx) > 0x10) c.ebx = 0x10;
    c.eax = R32_g_misc_lists(0x00985418);
    if (c.ebx != c.eax) {
        c.edi = c.ebx;
        if (int32_t(c.ebx) < int32_t(c.eax)) {
            c.esp = esp0 - 0x10;
            c.esi = c.ebx * 0x1C + 0x009881C8;
            do {
                c.ecx = R32_g_misc_lists(c.esi);
                if (c.ecx != 0) {
                    c.eax = c.ecx & 0xFFF;
                    c.edx = 0;
                    if (int32_t(c.eax) < 0x540) {
                        c.ebp = R32_g_misc_lists(c.eax * 8 + 0x0097A96C);
                        c.ecx >>= 12;
                        if (c.ecx == c.ebp) c.edx = R32_g_misc_lists(c.eax * 8 + 0x0097A968);
                    }
                    // G_FreeEntity, with the game's return address: the port's Bodies Stay log names the caller
                    Raw(0x002BE420, {c.edx, 0}, 0x0024FECB);
                    c.eax = R32_g_misc_lists(0x00985418);
                    W32_g_misc_lists(c.esi, 0);
                }
                c.edi++;
                c.esi += 0x1C;
            } while (int32_t(c.edi) < int32_t(c.eax));
        }
        W32_g_misc_lists(0x00985418, c.ebx);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// RegisteredObject_Construct (edx the object, 0x198 bytes): registered in the list at 0x9719fc (up to 20), given its
// vtable (0x832780) and cleared from +4; the flags at 0x986014..16 set to 1, 0, 0. Returns the object
void RegisteredObject_Construct(X86Context& c) {
    W32_g_misc_lists(c.edx, 0x00838220);
    c.eax = R32_g_misc_lists(0x009719F8);
    if (int32_t(c.eax) < 0x14) {
        W32_g_misc_lists(c.eax * 4 + 0x009719FC, c.edx);
        W32_g_misc_lists(0x009719F8, R32_g_misc_lists(0x009719F8) + 1);
    }
    c.eax = 0;
    W32_g_misc_lists(c.edx, 0x00832780);
    W32_g_misc_lists(c.edx + 4, c.eax);
    W32_g_misc_lists(c.edx + 0x194, c.eax);
    kernel::G<uint8_t>(0x00986015) = 0;
    kernel::G<uint8_t>(0x00986016) = 0;
    kernel::G<uint8_t>(0x00986014) = 1;
    for (uint32_t i = 0; i < 0x63; i++) W32_g_misc_lists(c.edx + 8 + i * 4, 0);
    c.ecx = 0;
    c.eax = c.edx;
    c.esp += 4;
}
}  // namespace
// eax the entity
DECOMP_FUNC(00231670) { decomp::Entity_ReleasePhysics(ctx); }
// the value on the stack (cdecl)
DECOMP_FUNC(0024CAB0) { decomp::EntityList_Remove(ctx); }
DECOMP_FUNC(0024FE60) { decomp::G_ResizeCorpseQueue(ctx); }
// edx the object
DECOMP_FUNC(002B1190) { decomp::RegisteredObject_Construct(ctx); }

// ---- from g_scr_runtime.cpp ----
// The game's side of the script runtime: name hashes through the script interface, the script threads' handles,
// script memory (the small-block heap 0x0095f4a4 and the large heap 0x0095f4a0), the queued notifies without a
// handler and the team names.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kHeapAlloc = 0x00044850;      // small-block heap Alloc(ecx heap, size, 0)
constexpr uint32_t kNotifyPool = 0x0095F56C;     // the heap of the queued notifies (0x14 bytes each)
constexpr uint32_t kValuePool = 0x0095F574;      // the heap of their values (0x10 bytes each)
constexpr uint32_t kNotifyList = 0x008DD200;     // the queued notifies' list head; its last at 0x008dd204
constexpr uint32_t kNotifyCount = 0x008DD1F8;

// a word pushed on the guest stack (the game's push), kept until the scope ends
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

// a method of a game heap object (thiscall)
uint32_t Method(uint32_t fn, uint32_t self, std::initializer_list<uint32_t> args) {
    return CallReg(&X86Context::ecx, self, fn, args);
}

// a record at the end of the queued notifies (a 0 record is linked as the game does); returns the new count
uint32_t LinkNotify(uint32_t record) {
    at<uint32_t>(record, 0) = kNotifyList;
    const uint32_t last = title_global<uint32_t>(kNotifyList + 4);
    at<uint32_t>(record, 4) = last;
    at<uint32_t>(last, 0) = record;
    const uint32_t count = title_global<uint32_t>(kNotifyCount) + 1;
    title_global<uint32_t>(kNotifyList + 4) = record;
    title_global<uint32_t>(kNotifyCount) = count;
    return count;
}

// the handlers of the entity's script object (+0x234) for the notify, when it has one (0x002b6de0, ecx the object);
// returns its result, or `none` without one
uint32_t RunHandlers(uint32_t ent, uint32_t notify, uint32_t value, uint32_t none = 0) {
    const uint32_t object = at<uint32_t>(ent, 0x234);
    if (object != 0) return Method(0x002B6DE0, object, {ent, notify, value});
    return none;
}
}  // namespace

// the same with an entity argument: the value {0x007f964c, 0, 0, *number}, and the handlers get the 16-byte argument
// {*number, 0, f, f} (f the script's 0x00922eb8) in the game's own frame
void G_NotifyWithEntity(uint32_t ent, uint32_t notify, uint32_t number) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x10;
    const uint32_t arg = ctx.esp;
    uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        uint32_t value = Method(kHeapAlloc, title_global<uint32_t>(kValuePool), {0x10, 0});
        if (value != 0) {
            at<uint32_t>(value, 4) = 0;
            at<uint32_t>(value, 8) = 0;
            at<uint32_t>(value, 0) = 0x007F964C;
            at<uint32_t>(value, 0x0C) = at<uint32_t>(number, 0);
        }
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = notify;
        at<uint32_t>(record, 0x0C) = at<uint32_t>(ent, 0x224);
        at<uint32_t>(record, 0x10) = value;
    }
    LinkNotify(record);
    const uint32_t f = title_global<uint32_t>(0x00922EB8);
    title_global<uint32_t>(arg + 8) = f;
    title_global<uint32_t>(arg + 0x0C) = f;
    title_global<uint32_t>(arg + 4) = 0;
    title_global<uint32_t>(arg) = at<uint32_t>(number, 0);
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = f, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;  // the game's movss of f
    RunHandlers(ent, notify, arg);
    ctx.esp = entry;
}

// G_NotifyWithEntity on other's entity (edi) with ent's own number (+0x224) as the argument, in the game's frame
void G_NotifyWithOwnHandle(uint32_t ent, uint32_t notify) {
    X86Context& ctx = *t_ctx;
    Pushed number(at<uint32_t>(ent, 0x224));
    Call(0x000265A0, {notify, ctx.esp});
}

// G_EntityRunNotifyCallbacks: each of the block's six {notify, handler} pairs (+8) for the notify runs its handler
// (0x002f5d60: the value in eax, the handler in esi, the entity in ecx), then the parent block's (+0x38) with no
// value; whether any ran in al (the rest of eax as the game leaves it)
uint32_t G_EntityRunNotifyCallbacks(uint32_t block, uint32_t ent, uint32_t notify, uint32_t value) {
    uint8_t ran = 0;
    for (uint32_t i = 0; i < 6; i++) {
        const uint32_t pair = block + 0x0C + i * 8;
        if (at<uint32_t>(pair, uint32_t(-4)) != notify) continue;
        CallRegs(0x002F5D60, {{&X86Context::eax, value}, {&X86Context::ecx, ent}, {&X86Context::esi, at<uint32_t>(pair, 0)},
                              {&X86Context::edi, pair}, {&X86Context::ebp, ent}}, {});
        ran = 1;
    }
    const uint32_t parent = at<uint32_t>(block, 0x38);
    if (parent == 0) return ran;
    const uint32_t eax = CallRegs(0x002B6DE0, {{&X86Context::ecx, parent}, {&X86Context::ebp, ent}}, {ent, notify, 0});
    return (eax & ~0xFFu) | uint8_t(ran | uint8_t(eax));
}
}  // namespace

// the entity in edi, the notify and a pointer to the other entity's number on the stack (the function pops them)
DECOMP_FUNC(000265A0) {
    decomp::G_NotifyWithEntity(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the entity in eax, the notified entity in edi, the notify on the stack
DECOMP_FUNC(0024F570) {
    decomp::G_NotifyWithOwnHandle(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, then the entity, the notify and the value on the stack (ret 0xc)
DECOMP_FUNC(002B6DE0) {
    ctx.eax = decomp::G_EntityRunNotifyCallbacks(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// ---- from g_script.cpp ----
// The server game's script entity helpers: an entity's script object, the spawn functions that only free the entity,
// an entity's think and outright kill, the trigger pairs of a frame, the script-string fields' hashes, clearing an
// entity's references, the level script modules, the move direction of angles and an entity's matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Q3's G_RunThink: unless +0x2a4 has 0x4000000, a think time (+0x328) that is due (above 0, not past level.time) is
// cleared and the think (+0x32c, table 0x008da788; G_Error when there is none) runs with the entity and word
void G_RunThink(uint32_t ent, uint32_t word) {
    if (at<uint32_t>(ent, 0x2A4) & 0x4000000) return;
    const int32_t time = at<int32_t>(ent, 0x328);
    if (time <= 0) return;
    if (time > title_global<int32_t>(kLevelTime)) return;
    const uint32_t think = at<uint32_t>(ent, 0x32C);
    at<uint32_t>(ent, 0x328) = 0;
    if (think == 0) Call(0x00248AF0, {0x0083B31C});
    const uint32_t index = at<uint32_t>(ent, 0x32C);
    CallRegs(title_global<uint32_t>(0x008DA788 + index * 4), {{&X86Context::eax, index}, {&X86Context::ecx, word}}, {ent, word});
}
}  // namespace

// the entity in esi, the word it passes on on the stack
DECOMP_FUNC(0024AC50) {
    decomp::G_RunThink(ctx.esi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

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

// G_DObjGetTagLocalOrigin (0022D580): a tag's local origin: its index in the entity's DObj and the skeleton built to
// read it (in: EAX, ECX)
void G_DObjGetTagLocalOrigin(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        c.esi = R32(c.ecx * 4 + 0x98A490u);
        CallAt(c, 0x0023AEA0, 0x0022D5A3);
        c.esi = c.eax;
        goto loc_0022D5AA;
    }
    c.esi = c.esi | 0xFFFFFFFFu;
loc_0022D5AA:
    CallAt(c, 0x002D7210, 0x0022D5AF);
    c.eax = R32(c.edi + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_0022D5CB;
    }
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
loc_0022D5CB:
    c.esi = c.esi << 6u;
    c.esi = c.esi + c.eax;
    c.eax = c.esi;
    LoadSS(c, 0, R32(c.eax + 0x30u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x34u));
    c.ecx = R32(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x38u));
    c.edx = R32(c.esp + 0x14u);
    c.eax = c.ebx;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.eax + 0x8u, c.ecx);
    c.edi = Pop(c);
    W32(c.eax + 0xCu, c.edx);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// SpawnVars_Copy (00248080): (ESI to, EDI from): two script strings assigned, the fields copied and the bit fields of
// the word at +0x3C merged (in: EDI, ESI)
void SpawnVars_Copy(X86Context& c) {
    Push(c, c.edi);
    c.ecx = c.esi;
    CallAt(c, 0x0011D600, 0x00248088);
    c.eax = c.edi + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D600, 0x00248094);
    c.ecx = R32(c.edi + 0x3Cu);
    c.edx = R32(c.esi + 0x3Cu);
    c.ecx = c.ecx << 2u;
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);
    c.ecx = c.ecx ^ c.edx;
    c.ecx = c.ecx & 0x30000000u;
    c.edx = c.edx ^ c.ecx;
    W32(c.esi + 0x3Cu, c.edx);
    c.edx = R32(c.edi + 0x8u);
    W32(c.esi + 0x8u, c.edx);
    c.eax = R32(c.edi + 0xCu);
    W32(c.esi + 0xCu, c.eax);
    c.ecx = R32(c.edi + 0x14u);
    W32(c.esi + 0x14u, c.ecx);
    c.edx = R32(c.edi + 0x18u);
    W32(c.esi + 0x18u, c.edx);
    c.eax = R32(c.edi + 0x1Cu);
    W32(c.esi + 0x1Cu, c.eax);
    c.ecx = R32(c.edi + 0x20u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.edi + 0x24u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.edi + 0x28u);
    W32(c.esi + 0x28u, c.eax);
    c.ecx = R32(c.edi + 0x2Cu);
    W32(c.esi + 0x2Cu, c.ecx);
    c.edx = R32(c.edi + 0x30u);
    W32(c.esi + 0x30u, c.edx);
    c.eax = R32(c.edi + 0x34u);
    W32(c.esi + 0x34u, c.eax);
    c.ecx = R32(c.edi + 0x38u);
    c.eax = R32(c.esi + 0x3Cu);
    W32(c.esi + 0x38u, c.ecx);
    c.edx = R32(c.edi + 0x3Cu);
    c.edx = c.edx << 18u;
    c.edx = uint32_t(int32_t(c.edx) >> 18u);
    c.edx = c.edx ^ c.eax;
    c.edx = c.edx & 0x3FFFu;
    c.eax = c.eax ^ c.edx;
    W32(c.esi + 0x3Cu, c.eax);
    c.ecx = R32(c.edi + 0x3Cu);
    c.ecx = c.ecx << 4u;
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);
    c.ecx = c.ecx ^ c.eax;
    c.ecx = c.ecx & 0xFFFC000u;
    c.ecx = c.ecx ^ c.eax;
    W32(c.esi + 0x3Cu, c.ecx);
    return Ret(c);
}

// G_EmptyStub_248410 (00248410): does nothing
void G_EmptyStub_248410(X86Context& c) {
    return Ret(c);
}

// Ent_Callback348Stub2 (00248A30): an empty entity callback
void Ent_Callback348Stub2(X86Context& c) {
    return Ret(c);
}

// G_SetFog (00250A70): (ESI fog string): the fog cleared with a server command, then seven fog values parsed from the
// string and the fog globals (0x985FCC, 0x985FD0) set from them (in: ESI)
void G_SetFog(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.esi);
    Push(c, 0x83BD50u);
    CallAt(c, 0x002A93D0, 0x00250A7E);
    c.esp = c.esp + 0x4u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00250A8E);
    LoadSS(c, 0, R32(0x82EED0u));
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    c.eax = c.esp + 0x24u;
    Push(c, c.eax);
    Push(c, 0x83BD38u);
    Push(c, c.esi);
    W32(0x985FCCu, c.xmm[0].u[0]);
    W32(0x985FD0u, c.xmm[0].u[0]);
    CallAt(c, 0x001F07E1, 0x00250AD4);
    c.esp = c.esp + 0x28u;
    if (c.eax != 0x7u) goto loc_00250B1D;
    LoadSS(c, 0, R32(c.esp));
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_00250B1D;
    LoadSS(c, 1, R32(c.esp + 0x8u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EF80u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x985FCCu, c.xmm[0].u[0]);
    W32(0x985FD0u, c.xmm[1].u[0]);
loc_00250B1D:
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_AnimHasFlag1 (00250E00): (stack: anim handle) whether the anim's flags (+0x34) have bit 0, its data loaded first
// when needed
void G_AnimHasFlag1(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0u;
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        c.edi = Pop(c);
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x00250E54);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
        c.eax = (c.eax & 0xFF);
        c.edi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    c.edi = Pop(c);
    return Ret(c);
}

// G_StartMissionEndFade (002512D0): the mission end fade: server commands to the client and the cvars set
void G_StartMissionEndFade(X86Context& c) {
    c.eax = R32(0x97A75Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.edi = 0x260u;
    c.esi = 0x97A8C0u;
    CallAt(c, 0x0024D700, 0x002512E7);
    c.ecx = R32(c.eax + 0x350u);
    if (int32_t(c.ecx) <= 0) goto loc_002513B4;
    c.eax = R32(0x95BF9Cu);
    if (c.eax != 0) goto loc_002513B4;
    c.ecx = R32(0x985EC8u);
    c.edx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x2EEu;
    Push(c, c.ecx);
    c.edx = c.edx + 0xFAu;
    Push(c, c.edx);
    Push(c, 0x83B37Cu);
    CallAt(c, 0x002A93D0, 0x00251326);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x00251336);
    c.eax = R32(0x985EC8u);
    c.eax = c.eax + 0x3E8u;
    Push(c, c.eax);
    Push(c, 0x83BDB4u);
    CallAt(c, 0x002A93D0, 0x0025134B);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp;
    W32(c.ecx, 0x0u);
    CallAt(c, 0x002BFFD0, 0x0025135B);
    c.ecx = R32(0x985EC8u);
    c.edx = R32(0x98540Cu);
    c.eax = c.edx + c.ecx * 1 + 0x3E8u;
    Push(c, 0x4u);
    Push(c, 0x8325B8u);
    W32(0x985E28u, c.eax);
    CallAt(c, 0x002A93D0, 0x0025137F);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x0025138C);
    c.eax = R32(0x985EB4u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) goto loc_002513B4;
    Push(c, 0x10u);
    Push(c, 0x8325B8u);
    CallAt(c, 0x002A93D0, 0x002513A4);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x82C89Cu);
    CallAt(c, 0x0029C030, 0x002513B1);
    c.esp = c.esp + 0x14u;
loc_002513B4:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_StopAllSounds (00251440): all sounds stopped (EBX the level's sound state)
void G_StopAllSounds(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(0x95F4C4u);
    CallAt(c, 0x002C8D60, 0x0025144C);
    c.ebx = Pop(c);
    return Ret(c);
}

// Activate_trigger_damage (002522A0): a damage trigger hit: the means of death checked, the trigger fired, a random
// delay (in: ESI, EDI)
void Activate_trigger_damage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x328u);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua != 0) {
        if (R32(c.esi + 0x32Cu) != 0x1Cu) goto loc_002523C6;
    }
    c.eax = R32(c.esi + 0x3B4u);
    if (int32_t(c.eax) > 0) {
        if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002523C6;
    }
    c.eax = c.ebx;
    c.ecx = c.esi;
    CallAt(c, 0x002481D0, 0x002522DC);
    if (c.eax == 0) goto loc_002523C6;
    c.eax = R32(c.esi + 0x350u);
    c.eax = c.eax - c.edi;
    W32(c.esi + 0x350u, c.eax);
    c.ecx = c.eax;
    c.eax = R32(c.esi + 0x370u);
    if (c.eax != 0) {
        c.edx = 0x7D00u;
        c.edx = c.edx - c.ecx;
        if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002523C6;
    }
    ua = c.ebx; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x378u, c.ebp);
    if (ua != ub) {
        Push(c, c.ebp);
        c.eax = c.esi;
        CallAt(c, 0x00250CF0, 0x00252320);
        c.esp = c.esp + 0x4u;
    }
    if (R32(c.esi + 0x32Cu) != 0x1Cu) {
        LoadSS(c, 0, R32(c.esi + 0x384u));
        if (c.xmm[0].f[0] > F(0x83EAFCu)) {
            W32(c.esi + 0x32Cu, 0x12u);
            CallAt(c, 0x001EFCC0, 0x00252350);
            c.ecx = R32(0x98540Cu);
            c.xmm[0].f[0] = float(int32_t(c.eax));
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x388u);
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);
            c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
            c.ecx = c.ecx - c.eax;
            c.ebp = Pop(c);
            W32(c.esi + 0x328u, c.ecx);
            W32(c.esi + 0x350u, 0x7D00u);
            c.ebx = Pop(c);
            return Ret(c);
        }
        W32(c.esi + 0x338u, 0x0u);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.esi + 0x328u, c.edx);
        W32(c.esi + 0x32Cu, 0xCu);
    }
    W32(c.esi + 0x350u, 0x7D00u);
loc_002523C6:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// hurt_touch (002523D0): a hurt trigger touched: triggered and the damage dealt
void hurt_touch(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x29Cu);
    if (c.eax == 0) goto loc_00252480;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x2u) != 0) {
        c.eax = R32(c.edi + 0x240u);
        if (c.eax != 0) goto loc_0025247F;
    }
    c.eax = R32(c.esi + 0x2F0u);
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_0025247F;
    Push(c, c.edi);
    c.eax = c.esi;
    CallAt(c, 0x00250CF0, 0x00252415);
    c.eax = R32(c.esi + 0x2A0u);
    c.esp = c.esp + 0x4u;
    if (((c.eax & 0xFF) & 0x10u) != 0) {
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x3E8u;
        W32(c.esi + 0x2F0u, c.ecx);
        goto loc_00252445;
    }
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x64u;
    W32(c.esi + 0x2F0u, c.edx);
loc_00252445:
    Push(c, 0xFFFFFFFFu);
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    Push(c, 0x0u);
    c.eax = c.eax & 0x8u;
    Push(c, 0x16u);
    c.eax = c.eax << 2u;
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x358u);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.esi);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = 0u;
    CallAt(c, 0x00250340, 0x00252468);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));
    c.esp = c.esp + 0x24u;
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_0025247F;
    W32(c.esi + 0x338u, 0x0u);
loc_0025247F:
    c.esi = Pop(c);
loc_00252480:
    c.edi = Pop(c);
    return Ret(c);
}

// G_InitSkillCvars (00254E70): the skill cvars registered and set from the difficulty
void G_InitSkillCvars(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0u;
    c.edi = 0u;
    if (c.ebx != 0) {
        c.esi = R32(0x950B3Cu);
        Push(c, c.edi);
        Push(c, 0x82E058u);
        Push(c, 0x832FF8u);
        CallAt(c, 0x0029C2D0, 0x00254E95);
        c.edi = R32(c.eax + 0x20u);
        c.esp = c.esp + 0xCu;
    }
    CallAt(c, 0x002530A0, 0x00254EA0);
    if (c.ebx != 0) {
        Push(c, c.ecx);
        c.xmm[0].f[0] = float(int32_t(c.esi));
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, 0x832FECu);
        CallAt(c, 0x0029FDD0, 0x00254EB8);
        c.xmm[0].f[0] = float(int32_t(c.edi));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 0x18u);
        Push(c, c.eax);
        Push(c, 0x832FF8u);
        W32(0x950B3Cu, c.esi);
        CallAt(c, 0x0029FDD0, 0x00254ED7);
        LoadSS(c, 0, R32(c.esp + 0x20u));
        c.esp = c.esp + 0x10u;
        W32(0x950CECu, c.edi);
        W32(0x950CE8u, c.xmm[0].u[0]);
    }
    Push(c, 0x0u);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x00254EFA);
    c.ecx = R32(0x947F98u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00254F12);
    c.ebx = 0x947F98u;
    CallAt(c, 0x00296EC0, 0x00254F1C);
    c.eax = R32(0x94C230u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x2Cu));
    c.ecx = R32(c.eax + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x00254F37);
    c.ebx = 0x94C230u;
    CallAt(c, 0x00296EC0, 0x00254F41);
    c.edx = R32(0x948778u);
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x2Cu));
    c.eax = R32(c.edx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x00254F5D);
    c.ebx = 0x948778u;
    CallAt(c, 0x00296EC0, 0x00254F67);
    c.ecx = R32(0x94A3B8u);
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x2Cu));
    c.edx = R32(c.ecx + 0x940A10u);
    Push(c, 0x1u);
    Push(c, 0x82E058u);
    Push(c, c.edx);
    CallAt(c, 0x0029C030, 0x00254F83);
    c.esp = c.esp + 0x38u;
    c.ebx = 0x94A3B8u;
    CallAt(c, 0x00296EC0, 0x00254F90);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_UpdateScriptedAnimEnd (00255050): a scripted anim's end: its anim tree made, the end checked and the goal weights
// set, the tree freed (in: EDI)
void G_UpdateScriptedAnimEnd(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x3D4u);
    if (c.esi == 0) goto loc_00255140;
    c.eax = uint32_t(R8(c.edi));
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;
    Push(c, c.ebx);
    if (ua != ub) {
        c.ebx = R32(c.edi + 0x254u);
        goto loc_002550A2;
    }
    c.ebx = R32(c.edi + 0x240u);
    c.eax = R32(c.ebx);
    c.ecx = R32(c.eax + 0x254u);
    if (c.ecx == 0) {
        c.ecx = R32(0x987A90u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x002C4A00, 0x0025508F);
        c.edx = R32(c.ebx);
        c.esp = c.esp + 0x8u;
        W32(c.edx + 0x254u, c.eax);
    }
    c.eax = R32(c.ebx);
    c.ebx = R32(c.eax + 0x254u);
loc_002550A2:
    if (c.ebx == 0) goto loc_0025512C;
    if (uint32_t(R16(c.esi + 0x40u)) == 0x0u) goto loc_0025512C;
    c.eax = R32(c.esi + 0x48u);
    if (c.eax == 0) {
        c.ebx = Pop(c);
        W32(c.esi + 0x48u, 0x1u);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x40u);
    Push(c, c.ecx);
    c.ecx = c.ebx;
    CallAt(c, 0x00249AE0, 0x002550CD);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0025513F;
    c.eax = R32(c.edi + 0x2A4u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    c.eax = c.eax & 0xFEFFFFFFu;
    Push(c, 0x0u);
    W32(c.edi + 0x2A4u, c.eax);
    c.eax = uint32_t(R16(c.esi + 0x40u));
    Push(c, 0x3F800000u);
    Push(c, c.ebx);
    CallAt(c, 0x002CF090, 0x00255101);
    c.eax = uint32_t(R16(c.esi + 0x40u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ebx);
    CallAt(c, 0x002CF090, 0x0025511A);
    c.esp = c.esp + 0x38u;
    c.ebx = Pop(c);
    W16(c.esi + 0x40u, uint16_t(0x0u));
    W16(c.esi + 0x42u, uint16_t(0x0u));
    c.esi = Pop(c);
    return Ret(c);
loc_0025512C:
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x00255132);
    c.esp = c.esp + 0x4u;
    W32(c.edi + 0x3D4u, 0x0u);
loc_0025513F:
    c.ebx = Pop(c);
loc_00255140:
    c.esi = Pop(c);
    return Ret(c);
}

// G_UpdatePlayerHeadEnt (0025B530): the player's head entity spawned when needed and moved to the eye position with
// lean (in: EAX)
void G_UpdatePlayerHeadEnt(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = c.eax;
    LoadSS(c, 0, R32(c.ebx + 0x140u));
    c.eax = R32(c.ebx + 0x23Cu);
    c.ecx = R32(c.eax + 0xA0u);
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    Push(c, c.edi);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ebx + 0x144u));
    Push(c, 0x41A00000u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xACu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x148u);
    Push(c, 0x41800000u);
    Push(c, c.ecx);
    c.esi = c.esp + 0x18u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x002D9CC0, 0x0025B58F);
    c.edx = R32(c.ebx + 0x23Cu);
    c.edi = R32(c.edx + 0x5F0u);
    c.esi = 0u;
    c.esp = c.esp + 0xCu;
    if (c.edi == c.esi) {
        c.eax = c.eax | 0xFFFFFFFFu;
        CallAt(c, 0x002D7030, 0x0025B5B0);
        c.ecx = R32(c.ebx + 0x23Cu);
        LoadSS(c, 0, R32(0x3F48ACu));
        W32(c.ecx + 0x5F0u, c.eax);
        c.edx = R32(c.ebx + 0x23Cu);
        c.edi = R32(c.edx + 0x5F0u);
        W32(c.edi + 0xE0u, c.xmm[0].u[0]);
        W32(c.edi + 0xE4u, c.xmm[0].u[0]);
        W32(c.edi + 0xE8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(0x83ED78u));
        W32(c.edi + 0xF0u, c.xmm[0].u[0]);
        W32(c.edi + 0xF4u, c.xmm[0].u[0]);
        W32(c.edi + 0xF8u, c.xmm[0].u[0]);
        W32(c.edi + 0x134u, 0x2080u);
        c.ebx = R32(c.ebx + 0x224u);
        c.eax = 0x2u;
        W32(c.edi + 0x1A0u, c.ebx);
        W32(c.edi + 0x340u, c.eax);
        W32(c.edi + 0x344u, c.eax);
        W32(c.edi + 0x350u, 0x1869Fu);
        W32(c.edi + 0x29Cu, 0x1u);
    }
    c.xmm[0] = X86Xmm{};
    LoadSS(c, 1, R32(c.esp + 0xCu));
    LoadSS(c, 2, R32(c.esp + 0x10u));
    LoadSS(c, 3, R32(c.esp + 0x14u));
    W32(c.edi + 0x20u, c.xmm[1].u[0]);
    W32(c.edi + 0x24u, c.xmm[2].u[0]);
    W32(c.edi + 0x28u, c.xmm[3].u[0]);
    W32(c.edi + 0x14u, c.esi);
    W32(c.edi + 0x18u, c.esi);
    W32(c.edi + 0x1Cu, c.esi);
    W32(c.edi + 0x34u, c.xmm[0].u[0]);
    W32(c.edi + 0x30u, c.xmm[0].u[0]);
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x140u, c.xmm[1].u[0]);
    W32(c.edi + 0x144u, c.xmm[2].u[0]);
    W32(c.edi + 0x148u, c.xmm[3].u[0]);
    CallAt(c, 0x002D7FE0, 0x0025B69C);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GetFlashTagMatrix (0025CED0): the world matrix of an entity's flash tag, or of its origin and angles when it has
// none (in: EAX, ECX)
void G_GetFlashTagMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x54u);
    Push(c, c.esi);
    c.esi = c.eax;
    ua = c.esi; ub = 0x2u;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025CFF0;
    if ((uint32_t(R8(0x98EBD0u)) & 0x1u) == 0) {
        c.eax = R32(0x98EBD0u);
        c.eax = c.eax | 0x1u;
        c.edx = 0x8389C0u;
        W32(0x98EBD0u, c.eax);
        CallAt(c, 0x00292FE0, 0x0025CF07);
        c.edx = 0x8389A4u;
        W32(0x98AD5Cu, c.eax);
        CallAt(c, 0x00292FE0, 0x0025CF16);
        W32(0x98AD60u, c.eax);
    }
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CFF0;
    c.esi = R32(c.esi * 4 + 0x98AD5Cu);
    CallAt(c, 0x0023AEA0, 0x0025CF35);
    if (int32_t(c.eax) < 0) goto loc_0025CFF0;
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002E3780, 0x0025CF49);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x94u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x158u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x150u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x98u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x90u);
    c.esp = c.esp + 0xCu;
    c.edx = c.esp + 0xCu;
    Push(c, c.ebx);
    c.esi = c.ebx + 0x18u;
    c.edi = c.ebx + 0xCu;
    Push(c, c.edx);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x002A2AF0, 0x0025CF9F);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x28u));
    W32(c.ebx + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    c.esp = c.esp + 0x8u;
    W32(c.ebx + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    c.edi = Pop(c);
    W32(c.ebx + 0x28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    c.esi = Pop(c);
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
loc_0025CFF0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
}

// G_PlayerMelee (00269700): the player's melee: view axis and origin, then the melee trace (in: EBX, ECX)
void G_PlayerMelee(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x58u;
    c.eax = R32(c.ebx + 0x23Cu);
    ua = R32(c.eax + 0xC0u); ub = 0x106000u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) != 0) {
        SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x297u)));
        if ((c.ecx & 0xFF) != 0) goto loc_002697B3;
    }
    c.ecx = uint32_t(R8(c.ebx + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.ecx = R32(c.edx + c.ecx * 4);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.eax + 0x9Cu;
    Push(c, c.eax);
    c.esi = c.esp + 0x40u;
    c.edi = c.esp + 0x34u;
    W32(c.esp + 0x64u, c.ecx);
    CallAt(c, 0x002A2AF0, 0x00269754);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x50u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x54u));
    Push(c, c.ebx);
    c.edi = c.esp + 0x1Cu;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    CallAt(c, 0x00259090, 0x00269782);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.esp + 0x50u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.esp + 0x54u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    Push(c, c.ebx);
    c.eax = c.esp + 0x30u;
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);
    CallAt(c, 0x00265C10, 0x002697B0);
    c.esp = c.esp + 0x10u;
loc_002697B3:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0022D580) { decomp::G_DObjGetTagLocalOrigin(ctx); }
DECOMP_FUNC(00248080) { decomp::SpawnVars_Copy(ctx); }
DECOMP_FUNC(00248410) { decomp::G_EmptyStub_248410(ctx); }
DECOMP_FUNC(00248A30) { decomp::Ent_Callback348Stub2(ctx); }
DECOMP_FUNC(00250A70) { decomp::G_SetFog(ctx); }
DECOMP_FUNC(00250E00) { decomp::G_AnimHasFlag1(ctx); }
DECOMP_FUNC(002512D0) { decomp::G_StartMissionEndFade(ctx); }
DECOMP_FUNC(00251440) { decomp::G_StopAllSounds(ctx); }
DECOMP_FUNC(002522A0) { decomp::Activate_trigger_damage(ctx); }
DECOMP_FUNC(002523D0) { decomp::hurt_touch(ctx); }
DECOMP_FUNC(00254E70) { decomp::G_InitSkillCvars(ctx); }
DECOMP_FUNC(00255050) { decomp::G_UpdateScriptedAnimEnd(ctx); }
DECOMP_FUNC(0025B530) { decomp::G_UpdatePlayerHeadEnt(ctx); }
DECOMP_FUNC(0025CED0) { decomp::G_GetFlashTagMatrix(ctx); }
DECOMP_FUNC(00269700) { decomp::G_PlayerMelee(ctx); }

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

// G_ClearSpawnRecord (00247BC0): the three shorts at eax and the sixteen words from +8 set to zero (in: EAX)
void G_ClearSpawnRecord(X86Context& c) {
    c.ecx = 0u;
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));
    W16(c.eax + 0x2u, uint16_t((c.ecx & 0xFFFF)));
    W16(c.eax + 0x4u, uint16_t((c.ecx & 0xFFFF)));
    c.eax = c.eax + 0x8u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0xCu, c.ecx);
    W32(c.eax + 0x10u, c.ecx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x18u, c.ecx);
    W32(c.eax + 0x1Cu, c.ecx);
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    return Ret(c);
}

// G_FreeEntityStrings (00247C00): the four script strings at +0x38, +0x3C, +0x78 and +0x7C of esi released
// (0x11D660) (in: ESI)
void G_FreeEntityStrings(X86Context& c) {
    c.ecx = c.esi + 0x38u;
    CallAt(c, 0x0011D660, 0x00247C08);
    c.ecx = c.esi + 0x3Cu;
    CallAt(c, 0x0011D660, 0x00247C10);
    c.ecx = c.esi + 0x78u;
    CallAt(c, 0x0011D660, 0x00247C18);
    c.ecx = c.esi + 0x7Cu;
    return Jump(c, 0x0011D660);
}

// G_EntityLerpField0C (00247DE0): the entity's +0xC field, or when it has a linked entity (+0x3C, low 14 bits
// signed) the field lerped toward the linked one's by the fraction at edx+4 (in: EDX)
void G_EntityLerpField0C(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));
    c.ecx = R32(c.eax * 4 + 0x95C228u);
    c.eax = R32(c.ecx + 0x3Cu);
    c.eax = c.eax << 18u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    if (int32_t(c.eax) < 0) {
        LoadSS(c, 0, R32(c.ecx + 0xCu));
        return Ret(c);
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xCu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0xCu);
    return Ret(c);
}

// G_EntityLerpField08 (00247E20): as G_EntityLerpField0C for the +8 field (in: EDX)
void G_EntityLerpField08(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));
    c.ecx = R32(c.eax * 4 + 0x95C228u);
    c.eax = R32(c.ecx + 0x3Cu);
    c.eax = c.eax << 18u;
    c.eax = uint32_t(int32_t(c.eax) >> 18u);
    if (int32_t(c.eax) < 0) {
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        return Ret(c);
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
    return Ret(c);
}

// G_ResetMover (00248130): the mover (esi): its two script strings released, its two speeds -1, its vectors cleared,
// its angles limits pi, and its link bits reset (in: ESI)
void G_ResetMover(X86Context& c) {
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x00248137);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x0024813F);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    W32(c.esi + 0x3Cu, c.eax);
    return Ret(c);
}

// FloatBits (00248390): xmm0's bits returned in eax (in: XMM0)
void FloatBits(X86Context& c) {
    Push(c, c.ecx);
    W32(c.esp, c.xmm[0].u[0]);
    c.eax = R32(c.esp);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_GetVehicleOwnerEnt (002486B0): the entity of the vehicle's (+0x248) owner number (+0x178) in the entity table
// 0x950A28, 0 when there is no vehicle (in: EAX)
void G_GetVehicleOwnerEnt(X86Context& c) {
    c.eax = R32(c.eax + 0x248u);
    if (c.eax != 0) {
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
        c.eax = R32(c.ecx * 4 + 0x950A28u);
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// G_EntityByNum (002486D0): the entity of the signed short ax in the entity table 0x950A28 (in: EAX)
void G_EntityByNum(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.eax = R32(c.eax * 4 + 0x950A28u);
    return Ret(c);
}

// G_SetDamageState8 (00248960): when ecx is not eax: +0x29C cleared, state +0x32C set to 8 and its time +0x328 to
// level time plus 10 (in: ECX, EAX)
void G_SetDamageState8(X86Context& c) {
    if (c.ecx != c.eax) {
        W32(c.eax + 0x29Cu, 0x0u);
        W32(c.eax + 0x32Cu, 0x8u);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0xAu;
        W32(c.eax + 0x328u, c.ecx);
    }
    return Ret(c);
}

// G_SetEntityMoveState (00248990): the mover state (+0x24C) given ecx (+0xC) when it changed, with flag 8 of +2
// cleared and its time +0x1C now (in: EAX, ECX)
void G_SetEntityMoveState(X86Context& c) {
    c.eax = R32(c.eax + 0x24Cu);
    if (R32(c.eax + 0xCu) != c.ecx) {
        W32(c.eax + 0xCu, c.ecx);
        c.ecx = R32(0x98540Cu);
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xF7u));
        W32(c.eax + 0x1Cu, c.ecx);
    }
    return Ret(c);
}

// IsNonZero (002489B0): 1 when ecx is set, else 0 (in: ECX)
void IsNonZero(X86Context& c) {
    c.eax = 0u;
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
    return Ret(c);
}

// G_AdvanceLevelTime (00248A80): the frame counter (0x985408) raised, the previous time (0x985410) kept and the
// level time (0x98540C) advanced by ecx (in: ECX)
void G_AdvanceLevelTime(X86Context& c) {
    W32(0x985408u, R32(0x985408u) + 1u);
    c.eax = R32(0x98540Cu);
    W32(0x985410u, c.eax);
    c.eax = c.eax + c.ecx;
    W32(0x98540Cu, c.eax);
    return Ret(c);
}

// G_DPrintfDiscard (00248AC0): the arguments formatted into a 1 KB stack buffer (0x1EEA95) and dropped
void G_DPrintfDiscard(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.esp = c.esp - 0x400u;
    c.eax = c.esp + 0x408u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x00248ADD);
    c.esp = c.esp + 0x40Cu;
    return Ret(c);
}

// G_ClearTrajectory (00248B90): the trajectory words +0x30..+0x48 and +0x5C..+0x68 of eax set to zero (in: EAX)
void G_ClearTrajectory(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.ecx = 0u;
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    W32(c.eax + 0x40u, c.ecx);
    W32(c.eax + 0x44u, c.ecx);
    W32(c.eax + 0x48u, c.ecx);
    W32(c.eax + 0x5Cu, c.ecx);
    W32(c.eax + 0x60u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// G_SetDamageState5 (00248E50): state +0x32C set to 5 and its time +0x328 to level time plus 200 (in: EAX)
void G_SetDamageState5(X86Context& c) {
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0xC8u;
    W32(c.eax + 0x328u, c.ecx);
    W32(c.eax + 0x32Cu, 0x5u);
    return Ret(c);
}

// G_ClearVec6 (00248EA0): the six words at ecx+0x198 set to zero (in: ECX)
void G_ClearVec6(X86Context& c) {
    c.eax = 0u;
    c.ecx = c.ecx + 0x198u;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    return Ret(c);
}

// G_GetSoundParam14 (00249B30): the +0x14 float (0x965D14) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam14(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D14u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// G_GetSoundParam00 (00249B60): the first float (0x965D00) of the record of slot (argument) in ecx's table (+0x18),
// 0.0 for none (in: ECX)
void G_GetSoundParam00(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) != 0) {
        c.eax = (c.eax & 0xFFFF);
        c.edx = c.eax + c.eax * 2;
        c.edx = c.edx << 4u;
        LoadSS(c, 0, R32(c.edx + 0x965D00u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// G_MoverIsActive (0024AC30): 1 when byte +1 of the mover state (+0x24C) is set, else 0 (in: EAX, EDX)
void G_MoverIsActive(X86Context& c) {
    c.ecx = R32(c.eax + 0x24Cu);
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));
    c.eax = 0u;
    SetLow8(c.eax, ((c.edx & 0xFF) != 0) ? 1u : 0u);
    return Ret(c);
}

// G_InitTrajectory (0024AD60): a trajectory record set to its defaults: type 1, scale 1.0, index -1, the rest zero
// (in: EAX)
void G_InitTrajectory(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax, 0x1u);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.ecx);
    W32(c.eax + 0x10u, c.ecx);
    W32(c.eax + 0x14u, c.ecx);
    W32(c.eax + 0x18u, c.ecx);
    W32(c.eax + 0x1Cu, 0xFFFFFFFFu);
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x30u, c.ecx);
    W32(c.eax + 0x34u, c.ecx);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x3Cu, c.ecx);
    W32(c.eax + 0x40u, c.ecx);
    W32(c.eax + 0x44u, c.ecx);
    W32(c.eax + 0x48u, c.ecx);
    W32(c.eax + 0x5Cu, c.ecx);
    W32(c.eax + 0x60u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x68u, c.ecx);
    return Ret(c);
}

// G_Call296FF0With1 (0024B660): 0x296FF0 with 1
void G_Call296FF0With1(X86Context& c) {
    Push(c, 0x1u);
    CallAt(c, 0x00296FF0, 0x0024B667);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// G_GetAnimNoteOffset (0024B670): the short +0x36 of the animation record (low word of the argument) in the tree
// (high word) of 0x95F524, plus the second argument (each index 0 when out of range)
void G_GetAnimNoteOffset(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    SetLow16(c.edx, uint32_t(R16(c.eax + c.ecx * 1 + 0x36u)));
    SetLow16(c.edx, (c.edx & 0xFFFF) + uint32_t(R16(c.esp + 0x8u)));
    W16(c.esp + 0x4u, uint16_t((c.edx & 0xFFFF)));
    c.eax = R32(c.esp + 0x4u);
    return Ret(c);
}

// G_GetAnimNumFrames (0024B6C0): the short +0x20 of the animation record (low word of the argument) in the tree
// (high word) of 0x95F524
void G_GetAnimNumFrames(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x20u));
    return Ret(c);
}

// G_AnimIsEmpty (0024B770): 1 when the short +0x20 of the animation record is 0, else 0
void G_AnimIsEmpty(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.edx = 0u;
    SetLow8(c.edx, (uint32_t(R16(c.eax + c.ecx * 1 + 0x20u)) == (c.edx & 0xFFFF)) ? 1u : 0u);
    c.eax = c.edx;
    return Ret(c);
}

// G_AnimIsLoopingOrEmpty (0024B7B0): 1 when the animation record has no frames (+0x20) or bit 0 or 1 of +0x34 set,
// else 0
void G_AnimIsLoopingOrEmpty(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    if (uint32_t(R16(c.eax + 0x20u)) == 0x0u) goto loc_0024B7F4;
    if ((uint32_t(R8(c.eax + 0x34u)) & 0x3u) != 0) goto loc_0024B7F4;
    c.eax = 0u;
    return Ret(c);
loc_0024B7F4:
    c.eax = 0x1u;
    return Ret(c);
}

// G_ResetSoundParams (0024B800): the record of slot (argument) in ecx's table (+0x18), when set: its two floats from
// xmm0 and its two shorts cleared (in: ECX, XMM0)
void G_ResetSoundParams(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    c.ecx = 0u;
    if ((c.eax & 0xFFFF) != (c.ecx & 0xFFFF)) {
        c.eax = (c.eax & 0xFFFF);
        c.eax = c.eax + c.eax * 2;
        c.eax = c.eax << 4u;
        c.eax = c.eax + 0x965D00u;
        W32(c.eax, c.xmm[0].u[0]);
        W16(c.eax + 0x8u, uint16_t((c.ecx & 0xFFFF)));
        W32(c.eax + 0x4u, c.xmm[0].u[0]);
        W16(c.eax + 0xAu, uint16_t((c.ecx & 0xFFFF)));
    }
    return Ret(c);
}

// G_SetSoundParam18 (0024B840): the current table (0x928588) set to eax and the +0x18 float of slot (argument) from
// xmm0 (in: EAX, XMM0)
void G_SetSoundParam18(X86Context& c) {
    c.ecx = uint32_t(R16(c.esp + 0x4u));
    W32(0x928588u, c.eax);
    c.eax = uint32_t(R16(c.eax + c.ecx * 2 + 0x18u));
    c.edx = c.eax + c.eax * 2;
    c.edx = c.edx << 4u;
    W32(c.edx + 0x965D18u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_DebugLine (0024B8A0): DebugDraw_AddLine with the arguments and depth test 1
void G_DebugLine(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B2F20, 0x0024B8B8);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// G_DebugString (0024B8C0): DebugDraw_AddString with the argument, eax, edx and 1
void G_DebugString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002B30D0, 0x0024B8CE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_UnlinkAndClearOwner (0024B8E0): +0xD0 of eax cleared and the entity unlinked (SV_UnlinkEntity) (in: EAX)
void G_UnlinkAndClearOwner(X86Context& c) {
    c.eax = c.eax + 0xD0u;
    W32(c.eax, 0x0u);
    return Jump(c, 0x002AACB0);
}

// G_GetAnimTree (0024C570): the animation tree named edi; "Could not find animation tree" error when missing and the
// argument is set
void G_GetAnimTree(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x002F5790, 0x0024C577);
    c.esi = c.eax;
    c.esp = c.esp + 0x4u;
    if (c.esi != 0) goto loc_0024C596;
    c.eax = R32(c.esp + 0x8u);
    if (c.eax == 0) goto loc_0024C596;
    Push(c, c.edi);
    Push(c, 0x83A8A4u);
    CallAt(c, 0x00248AF0, 0x0024C593);
    c.esp = c.esp + 0x8u;
loc_0024C596:
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// G_DebugLineNoDepth (0024D0E0): DebugDraw_AddLine with the arguments, 1 and 0
void G_DebugLineNoDepth(X86Context& c) {
    c.edx = R32(c.esp + 0xCu);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20u);
    CallAt(c, 0x002B2F20, 0x0024D0F9);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// G_SetGravityBounds (0024D370): the half extents of 0x950638 (plus and minus) and the value 0x950880 into the
// bounds 0x984D00 and 0x97A8A0
void G_SetGravityBounds(X86Context& c) {
    LoadSS(c, 0, R32(0x950638u));
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB28u);
    W32(0x984D04u, c.xmm[0].u[0]);
    W32(0x984D00u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x950880u));
    W32(0x97A8A4u, c.xmm[1].u[0]);
    W32(0x97A8A0u, c.xmm[1].u[0]);
    W32(0x984D08u, c.xmm[0].u[0]);
    return Ret(c);
}

// G_GetEntitySentient (0024D530): the sentient (+0x198 of the actor at +0x240) of entity handle (argument: number in
// the low 12 bits, serial above), 0 when stale or none
void G_GetEntitySentient(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024D56B;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0024D56B;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0024D56B;
    c.eax = R32(c.eax + 0x240u);
    if (c.eax == 0) goto loc_0024D56B;
    c.eax = c.eax + 0x198u;
    return Ret(c);
loc_0024D56B:
    c.eax = 0u;
    return Ret(c);
}

// G_GetEntitySentientOrPlayer (0024D570): as G_GetEntitySentient, the player slot record (0x9881CC) for a player
// entity (type 0xD) with no actor
void G_GetEntitySentientOrPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    c.ecx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024D59B;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_0024D59B;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
loc_0024D59B:
    c.eax = R32(c.ecx + 0x240u);
    if (c.eax == 0) {
        if (uint32_t(R8(c.ecx)) == 0xDu) {
            CallAt(c, 0x00200300, 0x0024D5AF);
            c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1Cu));
            c.eax = c.eax + 0x9881CCu;
            return Ret(c);
        }
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = c.eax + 0x198u;
    return Ret(c);
}

// G_CopyTargetSpawnVars (0024D830): when esi's name (+0x38, text from +6) names an entity, its spawn vars copied
// into edi (in: EAX)
void G_CopyTargetSpawnVars(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x38u);
    ua = c.ecx;
    c.eax = c.esi + 0x38u;
    if (ua == 0) goto loc_0024D86A;
    c.ecx = c.ecx + 0x6u;
    if (c.ecx == 0) goto loc_0024D86A;
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0024D86A;
    Push(c, 0x0u);
    CallAt(c, 0x0024B530, 0x0024D84E);
    c.esp = c.esp + 0x4u;
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024D86A;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    Push(c, c.edi);
    c.edi = c.esi + 0x78u;
    c.esi = R32(c.eax * 4 + 0x95C228u);
    CallAt(c, 0x00248080, 0x0024D869);
    c.edi = Pop(c);
loc_0024D86A:
    c.esi = Pop(c);
    return Ret(c);
}

// G_CopyTargetSpawnVarsToEsi (0024D870): when edi's name (+0x38, text from +6) names an entity, its spawn vars
// copied into esi (in: EAX)
void G_CopyTargetSpawnVarsToEsi(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x38u);
    c.edi = c.edi + 0x38u;
    if (c.eax == 0) goto loc_0024D8A9;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0024D8A9;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024D8A9;
    Push(c, 0x0u);
    c.eax = c.edi;
    CallAt(c, 0x0024B530, 0x0024D890);
    c.esp = c.esp + 0x4u;
    if (int16_t((c.eax & 0xFFFF)) < 0) goto loc_0024D8A9;
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    Push(c, c.esi);
    c.esi = R32(c.eax * 4 + 0x95C228u);
    CallAt(c, 0x00248080, 0x0024D8A8);
    c.esi = Pop(c);
loc_0024D8A9:
    c.edi = Pop(c);
    return Ret(c);
}

// G_ScrNotify (0024D930): Scr_Notify with the argument
void G_ScrNotify(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0024D93A);
    return Ret(c);
}

// G_InitGenericHumanTree (0024E180): the "generic_human" animation tree found (an error when missing) and kept at
// 0x987A90
void G_InitGenericHumanTree(X86Context& c) {
    Push(c, c.esi);
    Push(c, 0x83A894u);
    CallAt(c, 0x002F5790, 0x0024E18B);
    c.esi = c.eax;
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) {
        Push(c, 0x83A894u);
        Push(c, 0x83A8A4u);
        CallAt(c, 0x00248AF0, 0x0024E1A3);
        c.esp = c.esp + 0x8u;
    }
    W32(0x987A90u, c.esi);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ClearAnimGoalWeight (0024F550): AnimTree_ClearGoalWeight with the argument's low word in ebx
void G_ClearAnimGoalWeight(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = uint32_t(R16(c.esp + 0xCu));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    CallAt(c, 0x002BE720, 0x0024F564);
    c.esp = c.esp + 0x4u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_GetAnimName (00250D90): the name of the animation record (low word of the argument) in the tree (high word):
// "<non-leaf anim>" with children, the loaded data's name (+0xC), else "<unknown>"
void G_GetAnimName(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.edx = R32(c.edx + 0x4u);
    c.eax = uint32_t(R16(c.esp + 0x4u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4 + 0x4u;
    if (c.eax >= R32(c.ecx)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x4u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0x832A60u;
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x00250DE1);
    }
    c.edi = R32(c.edi + 0x24u);
    ua = c.edi;
    c.eax = c.edi + 0xCu;
    if (ua == 0) {
        c.eax = 0x832AECu;
    }
    c.edi = Pop(c);
    return Ret(c);
}

// G_ClearChildGoalWeights (002524F0): AnimTree_ClearChildGoalWeights with the argument's low word in eax and ecx in
// its slot (in: ECX)
void G_ClearChildGoalWeights(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));
    W32(c.esp + 0x4u, c.ecx);
    return Jump(c, 0x002C9A90);
}

// G_ClearGoalWeightBlend (00252500): AnimTree_ClearGoalWeight_r with the blend time xmm0 (0 under 0.001), the
// argument's low word and edx (in: XMM0)
void G_ClearGoalWeightBlend(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);
    LoadSS(c, 1, R32(0x83EB4Cu));
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);
    if (fa > fb) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esp);
    c.ecx = uint32_t(R16(c.esp + 0x8u));
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002C3E60, 0x0025252B);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// G_LinkOrVtos (002589B0): with no +0x3B8: on into vtos of the origin +0x140; else state +0x33C set to 2 and the
// entity linked (in: EAX)
void G_LinkOrVtos(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x3B8u);
    if (c.eax == 0) {
        c.eax = c.edi + 0x140u;
        c.edi = Pop(c);
        return Jump(c, 0x002B78B0);
    }
    W32(c.edi + 0x33Cu, 0x2u);
    CallAt(c, 0x002D7FE0, 0x002589D8);
    c.edi = Pop(c);
    return Ret(c);
}

// G_SetEntityAnimState (00258BD0): the two state bytes (+4, +5) from the arguments and +0xBC from xmm0, then the
// entity linked (in: ECX, EAX, XMM0)
void G_SetEntityAnimState(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));
    Push(c, c.edi);
    c.edi = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));
    W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));
    W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));
    W32(c.edi + 0xBCu, c.xmm[0].u[0]);
    CallAt(c, 0x002D7FE0, 0x00258BEE);
    c.edi = Pop(c);
    return Ret(c);
}

// G_TeleportAndLink (00258CC0): TeleportPlayer, then 0x24EBF0 with the argument and the entity, then the entity
// linked (in: EAX)
void G_TeleportAndLink(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0024EEC0, 0x00258CC8);
    c.eax = R32(c.esp + 0x8u);
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258CD3);
    CallAt(c, 0x002D7FE0, 0x00258CD8);
    c.edi = Pop(c);
    return Ret(c);
}

// G_PlayerLeanOffset (00258FD0): PM_LeanOffset of the client's lean (+0x4C) with its view height (+0xA0), 16 and 20
// (in: EAX)
void G_PlayerLeanOffset(X86Context& c) {
    c.eax = R32(c.eax + 0x23Cu);
    c.ecx = R32(c.eax + 0xA0u);
    LoadSS(c, 1, R32(c.eax + 0x4Cu));
    Push(c, 0x41A00000u);
    Push(c, 0x41800000u);
    Push(c, c.ecx);
    CallAt(c, 0x002D9CC0, 0x00258FF1);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_GetAnimRootDelta (0025C850): AnimTree_GetRootDelta of the animation record (low word of the argument) in the
// tree (high word) of 0x95F524
void G_GetAnimRootDelta(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.eax = R32(c.esp + 0x8u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.eax);
    c.eax = uint32_t(R16(c.esp + 0x8u));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4;
    CallAt(c, 0x002E6650, 0x0025C87F);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_GetAnimRootDeltaBetween (0025C890): AnimTree_GetRootDeltaBetween of the animation record and two times
void G_GetAnimRootDeltaBetween(X86Context& c) {
    c.eax = R32(0x95F524u);
    c.edx = R32(c.eax + 0x4u);
    c.ecx = R32(c.esp + 0x4u);
    c.eax = R32(c.edx);
    c.ecx = c.ecx >> 16u;
    if (c.ecx >= c.eax) {
        c.ecx = 0u;
    }
    c.eax = R32(c.esp + 0xCu);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.eax = uint32_t(R16(c.esp + 0xCu));
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.edx + c.ecx * 4;
    CallAt(c, 0x002E6710, 0x0025C8C4);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// G_ClipToEntity1 (0025D010): SV_ClipToEntity with ecx, eax and 1
void G_ClipToEntity1(X86Context& c) {
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002E8270, 0x0025D019);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_ClipToEntity0 (0025D020): SV_ClipToEntity with ecx, eax and 0
void G_ClipToEntity0(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002E8270, 0x0025D029);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_EntitySightTrace (0025D030): SV_EntitySightTrace with the arguments, edx, eax and 1
void G_EntitySightTrace(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x002E75D0, 0x0025D048);
    c.esp = c.esp + 0x14u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_CapsuleTrace1 (00260140): 0x2E9840 with the arguments, eax and 1
void G_CapsuleTrace1(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    CallAt(c, 0x002E9840, 0x00260165);
    c.esp = c.esp + 0x18u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_CapsuleTrace0 (00260170): 0x2E9840 with the arguments, eax and 0
void G_CapsuleTrace0(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);
    c.edx = R32(c.esp + 0x14u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x10u);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    CallAt(c, 0x002E9840, 0x00260195);
    c.esp = c.esp + 0x18u;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00247BC0) { decomp::G_ClearSpawnRecord(ctx); }
DECOMP_FUNC(00247C00) { decomp::G_FreeEntityStrings(ctx); }
DECOMP_FUNC(00247DE0) { decomp::G_EntityLerpField0C(ctx); }
DECOMP_FUNC(00247E20) { decomp::G_EntityLerpField08(ctx); }
DECOMP_FUNC(00248130) { decomp::G_ResetMover(ctx); }
DECOMP_FUNC(00248390) { decomp::FloatBits(ctx); }
DECOMP_FUNC(002486B0) { decomp::G_GetVehicleOwnerEnt(ctx); }
DECOMP_FUNC(002486D0) { decomp::G_EntityByNum(ctx); }
DECOMP_FUNC(00248960) { decomp::G_SetDamageState8(ctx); }
DECOMP_FUNC(00248990) { decomp::G_SetEntityMoveState(ctx); }
DECOMP_FUNC(002489B0) { decomp::IsNonZero(ctx); }
DECOMP_FUNC(00248A80) { decomp::G_AdvanceLevelTime(ctx); }
DECOMP_FUNC(00248AC0) { decomp::G_DPrintfDiscard(ctx); }
DECOMP_FUNC(00248B90) { decomp::G_ClearTrajectory(ctx); }
DECOMP_FUNC(00248E50) { decomp::G_SetDamageState5(ctx); }
DECOMP_FUNC(00248EA0) { decomp::G_ClearVec6(ctx); }
DECOMP_FUNC(00249B30) { decomp::G_GetSoundParam14(ctx); }
DECOMP_FUNC(00249B60) { decomp::G_GetSoundParam00(ctx); }
DECOMP_FUNC(0024AC30) { decomp::G_MoverIsActive(ctx); }
DECOMP_FUNC(0024AD60) { decomp::G_InitTrajectory(ctx); }
DECOMP_FUNC(0024B660) { decomp::G_Call296FF0With1(ctx); }
DECOMP_FUNC(0024B670) { decomp::G_GetAnimNoteOffset(ctx); }
DECOMP_FUNC(0024B6C0) { decomp::G_GetAnimNumFrames(ctx); }
DECOMP_FUNC(0024B770) { decomp::G_AnimIsEmpty(ctx); }
DECOMP_FUNC(0024B7B0) { decomp::G_AnimIsLoopingOrEmpty(ctx); }
DECOMP_FUNC(0024B800) { decomp::G_ResetSoundParams(ctx); }
DECOMP_FUNC(0024B840) { decomp::G_SetSoundParam18(ctx); }
DECOMP_FUNC(0024B8A0) { decomp::G_DebugLine(ctx); }
DECOMP_FUNC(0024B8C0) { decomp::G_DebugString(ctx); }
DECOMP_FUNC(0024B8E0) { decomp::G_UnlinkAndClearOwner(ctx); }
DECOMP_FUNC(0024C570) { decomp::G_GetAnimTree(ctx); }
DECOMP_FUNC(0024D0E0) { decomp::G_DebugLineNoDepth(ctx); }
DECOMP_FUNC(0024D370) { decomp::G_SetGravityBounds(ctx); }
DECOMP_FUNC(0024D530) { decomp::G_GetEntitySentient(ctx); }
DECOMP_FUNC(0024D570) { decomp::G_GetEntitySentientOrPlayer(ctx); }
DECOMP_FUNC(0024D830) { decomp::G_CopyTargetSpawnVars(ctx); }
DECOMP_FUNC(0024D870) { decomp::G_CopyTargetSpawnVarsToEsi(ctx); }
DECOMP_FUNC(0024D930) { decomp::G_ScrNotify(ctx); }
DECOMP_FUNC(0024E180) { decomp::G_InitGenericHumanTree(ctx); }
DECOMP_FUNC(0024F550) { decomp::G_ClearAnimGoalWeight(ctx); }
DECOMP_FUNC(00250D90) { decomp::G_GetAnimName(ctx); }
DECOMP_FUNC(002524F0) { decomp::G_ClearChildGoalWeights(ctx); }
DECOMP_FUNC(00252500) { decomp::G_ClearGoalWeightBlend(ctx); }
DECOMP_FUNC(002589B0) { decomp::G_LinkOrVtos(ctx); }
DECOMP_FUNC(00258BD0) { decomp::G_SetEntityAnimState(ctx); }
DECOMP_FUNC(00258CC0) { decomp::G_TeleportAndLink(ctx); }
DECOMP_FUNC(00258FD0) { decomp::G_PlayerLeanOffset(ctx); }
DECOMP_FUNC(0025C850) { decomp::G_GetAnimRootDelta(ctx); }
DECOMP_FUNC(0025C890) { decomp::G_GetAnimRootDeltaBetween(ctx); }
DECOMP_FUNC(0025D010) { decomp::G_ClipToEntity1(ctx); }
DECOMP_FUNC(0025D020) { decomp::G_ClipToEntity0(ctx); }
DECOMP_FUNC(0025D030) { decomp::G_EntitySightTrace(ctx); }
DECOMP_FUNC(00260140) { decomp::G_CapsuleTrace1(ctx); }
DECOMP_FUNC(00260170) { decomp::G_CapsuleTrace0(ctx); }

// ---- from g_utils.cpp ----
// The server game's entity helpers: entity handles, setting an entity's origin and angles, trigger contents and the
// triggers' use and think functions, finding entities in lists, the entity's events, the client list of 0x00960074,
// traces, spawn vars, a few spawn functions, anim trees, weapon registration and the vehicles' references.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kSinCos = 0x000110F0;      // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kHandleSlots = 0x0097A968;  // {entity, generation} for each of the 0x540 handle slots
constexpr uint32_t kListCount = 0x00960070;    // the entity number list of G_SetEntityInList (32 at most)
constexpr uint32_t kList = 0x00960074;
constexpr uint32_t kInListFlag = 0x200000;     // in +0x2a4: the entity was put in that list
constexpr uint32_t kSvTrace = 0x002E9AF0;      // SV_Trace(results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0), ebx start
constexpr uint32_t kAnimTreeCreate = 0x002C4A00; // AnimTree_Create(entity, tree)
constexpr uint32_t kAtol = 0x001EEB81;         // the C library's atol
constexpr uint32_t kAtof = 0x001EF056;         // atof (its double on the x87 stack)
constexpr uint32_t kStricmp = 0x001F1443;      // _stricmp
constexpr uint32_t kWeaponDefs = 0x0095F4D8;   // bg_weaponDefs: a pointer to the weapon defs' pointers
constexpr uint32_t kSpawnVarCount = 0x00985420;  // level.numSpawnVars, then {key, value} pairs
constexpr uint32_t kSpawnVars = 0x00985424;
constexpr uint32_t kEntities = 0x0097D370;     // the entity pointers (count at 0x0097d36c)
constexpr uint32_t kVehicleCount = 0x00986000;  // a word: the vehicle slots
constexpr uint32_t kVehicles = 0x0095F694;     // a pointer to the vehicle slots, 0x340 bytes each

// a vector (3 words, copied as they are) into a trajectory: base and current value, the trajectory's delta and the
// three words before the base cleared
void SetTrajectory(uint32_t ent, uint32_t v, uint32_t base, uint32_t current) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, base + i) = at<uint32_t>(v, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, base - 12 + i) = 0;
    at<float>(ent, base + 0x14) = 0.0f;
    at<float>(ent, base + 0x10) = 0.0f;
    at<float>(ent, base + 0x0C) = 0.0f;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, current + i) = at<uint32_t>(v, i);
}

// the enabled word of the entity's keyed list (+0x190: {count, entries of 12 bytes: +4 key, +8 enabled}) for key;
// returns what the game leaves in eax
uint32_t SetKeyEnabled(uint32_t ent, uint32_t key, uint32_t enabled) {
    const uint32_t list = at<uint32_t>(ent, 0x190);
    if (list == 0) return ent;
    const uint32_t count = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        if (at<uint32_t>(at<uint32_t>(list, 4), i * 12 + 4) != key) continue;
        const uint32_t index = i < at<uint32_t>(list, 0) ? i : 0;
        at<uint32_t>(at<uint32_t>(list, 4), index * 12 + 8) = enabled;
        return index * 3;
    }
    return count;
}

// the spawn var whose key (a script string) is key: its value text, or 0
uint32_t SpawnVar(uint32_t key) {
    const int32_t count = title_global<int32_t>(kSpawnVarCount);
    for (int32_t i = 0; i < count; i++) {
        if (title_global<uint32_t>(kSpawnVars + uint32_t(i) * 8) == key)
            return title_global<uint32_t>(kSpawnVars + 4 + uint32_t(i) * 8);
    }
    return 0;
}

// an entity that stays where it is: its position trajectory stopped at its current origin (+0x140)
void StayInPlace(uint32_t ent) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, 0x20 + i) = at<uint32_t>(ent, 0x140 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, 0x14 + i) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
}

// SV_Trace from start to end with the bounds, as G_Trace and G_TraceCapsule call it: their saved ebx below the
// caller's frame, then the eleven arguments
// (the trace runs with maxs in eax, mins in ecx and results in edx, as the game calls it; its eax is returned)
uint32_t Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
               uint32_t mask, uint32_t capsule) {
    X86Context& ctx = *t_ctx;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebx;
    const uint32_t eax = CallRegs(kSvTrace,
                                  {{&X86Context::eax, maxs}, {&X86Context::ecx, mins}, {&X86Context::edx, results},
                                   {&X86Context::ebx, start}},
                                  {results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0});
    ctx.esp += 4;
    return eax;
}

// the game's aligned frame (push ebp; mov ebp, esp; and esp, -16; sub esp, size; push ebx; push esi), built where the
// game builds it so the stack the game's callees see is the same: base() is the aligned base, the locals below it
class AlignedFrame {
public:
    explicit AlignedFrame(uint32_t size) {
        X86Context& ctx = *t_ctx;
        entry_esp_ = ctx.esp;
        entry_ebp_ = ctx.ebp;
        ctx.esp -= 4;
        title_global<uint32_t>(ctx.esp) = ctx.ebp;
        ctx.ebp = ctx.esp;
        base_ = ctx.esp & ~15u;
        ctx.esp = base_ - size - 8;
        title_global<uint32_t>(ctx.esp + 4) = ctx.ebx;
        title_global<uint32_t>(ctx.esp) = ctx.esi;
    }
    ~AlignedFrame() {
        t_ctx->esp = entry_esp_;
        t_ctx->ebp = entry_ebp_;
    }
    AlignedFrame(const AlignedFrame&) = delete;
    AlignedFrame& operator=(const AlignedFrame&) = delete;
    uint32_t base() const { return base_; }

private:
    uint32_t entry_esp_ = 0, entry_ebp_ = 0, base_ = 0;
};

// the entity a handle (a value, not its address) names, or 0
uint32_t HandleEnt(uint32_t value) {
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
}

// a tangent through the game's C library (__CItan), as the game's x87 code takes it
double CrtTan(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(0x0033AF10, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}
}  // namespace

// the entity a handle names: its slot in the low 12 bits (below 0x540) and that slot's generation above; 0 when the
// slot is out of range or the entity there is a newer one
uint32_t G_EntHandleToEnt(uint32_t handle) {
    const uint32_t value = at<uint32_t>(handle, 0);
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
}

// the entity's origin: its position trajectory (+0x20) stopped there, and its current origin (+0x140). Two copies of
// the same function exist in the game.
void G_SetOrigin(uint32_t ent, uint32_t origin) { SetTrajectory(ent, origin, 0x20, 0x140); }

// the entity's angles the same way: angle trajectory (+0x44) and current angles (+0x150)
void G_SetAngle(uint32_t ent, uint32_t angles) { SetTrajectory(ent, angles, 0x44, 0x150); }

// a trigger's contents (+0x134) from its spawnflags (+0x2a0): 0x40000000 unless flag 8, and the flags 1, 2, 4 and 0x10
// add their contents; returns the spawnflags (the game's ecx)
uint32_t G_TriggerContentsFromSpawnflags(uint32_t ent) {
    const uint32_t flags = at<uint32_t>(ent, 0x2A0);
    at<uint32_t>(ent, 0x134) = 0;
    if (!(flags & 0x08)) at<uint32_t>(ent, 0x134) = 0x40000000;
    if (flags & 0x01) at<uint32_t>(ent, 0x134) |= 0x40000;
    if (flags & 0x02) at<uint32_t>(ent, 0x134) |= 0x80000;
    if (flags & 0x04) at<uint32_t>(ent, 0x134) |= 0x100000;
    if (flags & 0x10) at<uint32_t>(ent, 0x134) |= 0x08;
    return flags;
}

// the first entity of a list (+0x2aac count, +0x2ab0 entity pointers, null ones skipped) whose int field at offset
// is value (a field of 0 never matches); 0 when none is
uint32_t G_FindEntityByIntField(uint32_t list, uint32_t offset, uint32_t value) {
    const uint32_t count = at<uint32_t>(list, 0x2AAC);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = at<uint32_t>(list, 0x2AB0 + i * 4);
        if (ent == 0) continue;
        const uint32_t field = at<uint32_t>(ent, offset);
        if (field != 0 && field == value) return ent;
    }
    return 0;
}

// puts the entity's number (+0x224) in the list of 0x00960074 (on: once, marked by flag 0x200000 at +0x2a4; not
// added past 32 though marked) or takes it out (off: the last number moves into its place; the mark stays)
void G_SetEntityInList(uint32_t ent, bool on) {
    const uint32_t flags = at<uint32_t>(ent, 0x2A4);
    if (on && !(flags & kInListFlag)) {
        at<uint32_t>(ent, 0x2A4) = flags | kInListFlag;
        const int32_t count = title_global<int32_t>(kListCount);
        if (count < 0x20) {
            title_global<uint32_t>(kList + uint32_t(count) * 4) = at<uint32_t>(ent, 0x224);
            title_global<int32_t>(kListCount) = count + 1;
        }
        return;
    }
    if (!(at<uint32_t>(ent, 0x2A4) & kInListFlag) || on) return;
    const uint32_t number = at<uint32_t>(ent, 0x224);
    int32_t count = title_global<int32_t>(kListCount);
    for (int32_t i = 0; i < count; i++) {
        if (title_global<uint32_t>(kList + uint32_t(i) * 4) != number) continue;
        if (count != 0) {
            count--;
            title_global<int32_t>(kListCount) = count;
        }
        const uint32_t last = title_global<uint32_t>(kList + uint32_t(count) * 4);
        if (i != count) {
            title_global<uint32_t>(kList + uint32_t(i) * 4) = last;
            return;
        }
    }
}

// the enabled word of the entity's keyed list entry for key: cleared or set
uint32_t G_EntList190_Disable(uint32_t ent, uint32_t key) { return SetKeyEnabled(ent, key, 0); }
uint32_t G_EntList190_Enable(uint32_t ent, uint32_t key) { return SetKeyEnabled(ent, key, 1); }

// queues an event and its parameter (their low bytes): on the client's player state (+0x23c; 4 entries at +0xc8
// and +0xd8 by the sequence +0xc4) or on the entity itself (bytes at +0xb4 and +0xb8 by the sequence +0xb0); the
// event's time (+0x1a8) is the level time
void G_AddEvent(uint32_t ent, uint32_t event, uint32_t parm) {
    const uint8_t e = uint8_t(event), p = uint8_t(parm);
    if (at<uint32_t>(ent, 0x23C) != 0) {
        uint32_t ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = e;
        ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = p;
        ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
    } else {
        at<uint8_t>(ent, 0xB4 + (at<uint32_t>(ent, 0xB0) & 3)) = e;
        at<uint8_t>(ent, 0xB8 + (at<uint32_t>(ent, 0xB0) & 3)) = p;
        at<uint32_t>(ent, 0xB0) = at<uint32_t>(ent, 0xB0) + 1;
    }
    at<uint32_t>(ent, 0x1A8) = title_global<uint32_t>(kLevelTime);
}

// the flat forward vector of an entity's yaw (+0x154, degrees): out = (cos yaw, sin yaw, 0), nothing when out is 0
void Entity_YawToForward(uint32_t entity, uint32_t out) {
    const float radians = at<float>(at<uint32_t>(entity, 0), 0x154) * g(0x0083EDD8);
    GuestArray<float, 2> sc({});  // cos, sin
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr() + 4}, {&X86Context::ecx, sc.addr()}}, {Bits(radians)});
    if (out == 0) return;
    at<float>(out, 0) = g(sc.addr());
    at<float>(out, 4) = g(sc.addr() + 4);
    at<float>(out, 8) = 0.0f;
}

// a trigger's think: its wait is over (+0x328 cleared)
void multi_wait(uint32_t ent) { at<uint32_t>(ent, 0x328) = 0; }

// a trace of a box (mins, maxs) from start to end, skipping pass, through the contents of mask; and the same with
// the box as a capsule
uint32_t G_Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                 uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 0);
}
uint32_t G_TraceCapsule(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                        uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 1);
}

// the entities whose int field at offset is value: their numbers (+0x224) into out, and how many; with no out, the
// first one's number (its client, +0x248, marked at +0x200 first), or 0
uint32_t G_FindEntsByField(uint32_t out, uint32_t offset, uint32_t value) {
    const uint32_t count = title_global<uint32_t>(kEntities - 4);
    uint32_t found = 0;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = title_global<uint32_t>(kEntities + i * 4);
        if (ent == 0 || at<uint32_t>(ent, offset) != value) continue;
        if (out == 0) {
            const uint32_t client = at<uint32_t>(ent, 0x248);
            if (client != 0) at<uint32_t>(client, 0x200) = 1;
            return at<uint32_t>(ent, 0x224);
        }
        at<uint32_t>(out, found * 4) = at<uint32_t>(ent, 0x224);
        found++;
    }
    return found;
}

// marks a weapon registered (0x00950230), once: and for a weapon whose record (0x0096bd34, 0x34 bytes) says 1, its
// alternate weapons (+0x718 chain) too; 0x0098601c is set, and 0x00986004 with precache. Returns the game's eax.
uint32_t G_RegisterWeapon(uint32_t weapon, uint32_t precache) {
    if (title_global<uint32_t>(0x00950230 + weapon * 4) != 0) return title_global<uint32_t>(0x00950230 + weapon * 4);
    const uint32_t chained = title_global<uint32_t>(0x0096BD34 + weapon * 0x34);
    title_global<uint32_t>(0x0098601C) = 1;
    title_global<uint32_t>(0x00950230 + weapon * 4) = 1;
    if (chained == 1) {
        const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
        uint32_t w = weapon;
        do {
            title_global<uint32_t>(0x00950230 + w * 4) = 1;
            w = at<uint32_t>(at<uint32_t>(defs, w * 4), 0x718);
        } while (w != 0 && w != weapon);
    }
    if (precache != 0) title_global<uint32_t>(0x00986004) = 1;
    return precache;
}

// info_notnull and info_notnull_big: the entity stays where it is
void SP_info_notnull(uint32_t ent) { StayInPlace(ent); }

// sound_blend: type 8, no contents, stationary trajectories, flag 0x20 at +0xd4
void SP_sound_blend(uint32_t ent) {
    at<uint32_t>(ent, 0x134) = 0;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x38) = 0;
    at<uint8_t>(ent, 0x04) = 0;
    at<uint8_t>(ent, 0x05) = 0;
    const uint32_t flags = at<uint32_t>(ent, 0xD4);
    at<uint8_t>(ent, 0x00) = 8;
    at<float>(ent, 0xBC) = 0.0f;
    at<uint32_t>(ent, 0xD4) = flags | 0x20;
}

// script_vehicle_collmap: no contents, type 0x10
void SP_script_vehicle_collmap(uint32_t ent) {
    at<uint32_t>(ent, 0x134) = 0;
    at<uint8_t>(ent, 0x00) = 0x10;
}

// the spawn var key as an int (atol of its text) into out, else fallback; whether it was there
bool G_SpawnInt(uint32_t key, uint32_t out, uint32_t fallback) {
    const uint32_t text = SpawnVar(key);
    if (text == 0) {
        at<uint32_t>(out, 0) = fallback;
        return false;
    }
    at<uint32_t>(out, 0) = Call(kAtol, {text});
    return true;
}

// the spawn var key as a float (atof of its text, rounded to a float) into out, else fallback; whether it was there.
// value is what the game leaves in xmm0.
bool G_SpawnFloat(uint32_t key, float fallback, uint32_t out, float& value) {
    const uint32_t text = SpawnVar(key);
    if (text == 0) {
        value = fallback;
        at<float>(out, 0) = value;
        return false;
    }
    X86Context& ctx = *t_ctx;
    Call(kAtof, {text});
    value = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(out, 0) = value;
    return true;
}

// an entity's anim tree (+0x254); an actor's (type 0xb) is its actor's entity's (+0x240 -> +0), made the first time.
// Two copies of the same function exist in the game.
uint32_t G_GetEntAnimTree(uint32_t ent) {
    if (at<uint8_t>(ent, 0) != 0x0B) return at<uint32_t>(ent, 0x254);
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    const uint32_t owner = at<uint32_t>(actor, 0);
    if (at<uint32_t>(owner, 0x254) == 0) {
        const uint32_t tree = Call(kAnimTreeCreate, {owner, title_global<uint32_t>(0x00987A90)});
        at<uint32_t>(at<uint32_t>(actor, 0), 0x254) = tree;
    }
    return at<uint32_t>(at<uint32_t>(actor, 0), 0x254);
}

// clears every live vehicle slot's references to the entity's number (+0x204, +0x208, +0x1cc; live: +0x170 set)
void Vehicle_ClearEntityRefs(uint32_t ent) {
    uint32_t vehicle = title_global<uint32_t>(kVehicles);
    for (uint32_t i = 0; i < title_global<uint16_t>(kVehicleCount); i++, vehicle += 0x340) {
        if (at<uint32_t>(vehicle, 0x170) == 0) continue;
        if (at<uint32_t>(vehicle, 0x204) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x204) = 0;
        if (at<uint32_t>(vehicle, 0x208) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x208) = 0;
        if (at<uint32_t>(vehicle, 0x1CC) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x1CC) = 0;
    }
}

// fills the empty places of an entity pointer list (+0x2aac count, +0x2ab0 pointers) with its last entries, each
// moved entity told its new index (+0x228)
void G_EntityList_Compact(uint32_t list) {
    if (at<int32_t>(list, 0x2AAC) <= 0) return;
    int32_t i = 0;
    do {
        if (at<uint32_t>(list, 0x2AB0 + uint32_t(i) * 4) == 0) {
            const uint32_t count = at<uint32_t>(list, 0x2AAC);
            if (count != 0) at<uint32_t>(list, 0x2AAC) = count - 1;
            const uint32_t last = at<uint32_t>(list, 0x2AB0 + at<uint32_t>(list, 0x2AAC) * 4);
            if (last != 0) {
                at<int32_t>(last, 0x228) = i;
                at<uint32_t>(list, 0x2AB0 + uint32_t(i) * 4) = last;
            } else {
                i--;  // the same place again, with the list one shorter
            }
        }
        i++;
    } while (i < at<int32_t>(list, 0x2AAC));
}

// the physics body (+8) of the record (list 0x008fccf0, count 0x008fcde4) whose entity (+4) is entity, or 0
uint32_t Phys_FindBodyForEntity(uint32_t entity) {
    const uint32_t count = title_global<uint32_t>(0x008FCDE4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t record = title_global<uint32_t>(0x008FCCF0 + i * 4);
        if (at<uint32_t>(record, 4) == entity) return at<uint32_t>(record, 8);
    }
    return 0;
}

// trigger_hurt's use: turns the hurt on (3) or off (0) (+0x338); with a wait (+0x38c), the next think 50 ms on
// (+0x328, think 0xe at +0x32c) and the next use wait seconds from now (+0x384)
void hurt_use(uint32_t self) {
    const float wait = at<float>(self, 0x38C);
    at<uint32_t>(self, 0x338) = at<uint32_t>(self, 0x338) != 0 ? 0 : 3;
    if (wait == g(0x0083EAFC)) return;
    const int32_t time = title_global<int32_t>(kLevelTime);
    const float ms = wait * g(0x0083EB9C);
    at<uint32_t>(self, 0x328) = uint32_t(time) + 0x32;
    at<uint32_t>(self, 0x32C) = 0x0E;
    at<float>(self, 0x384) = ms + float(title_global<int32_t>(kLevelTime));
}

// trigger_use's use: once the level time passes +0x384, the next use wait (+0x38c) ms on, and unless other is a
// player (+0x23c), the spawnflags' bit 0 flipped
void Use_trigger_use(uint32_t self, uint32_t other) {
    const float now = float(title_global<int32_t>(kLevelTime));
    if (!(now > at<float>(self, 0x384))) return;
    at<float>(self, 0x384) = at<float>(self, 0x38C) + now;
    if (at<uint32_t>(other, 0x23C) != 0) return;
    at<uint32_t>(self, 0x2A0) ^= 1;
}

// the anim tree record (12 bytes, its name first) whose name is name (case ignored), in the table at 0x0095f524 -> +4
// ({count, records}; record 0 skipped); 0 when none is or name is 0
uint32_t G_FindAnimTreeByName(uint32_t name) {
    if (name == 0) return 0;
    const uint32_t table = at<uint32_t>(title_global<uint32_t>(0x0095F524), 4);
    for (uint32_t i = 1; i < at<uint32_t>(table, 0); i++) {
        const uint32_t index = i < at<uint32_t>(table, 0) ? i : 0;
        const uint32_t record = at<uint32_t>(table, 4) + index * 12;
        if (Call(kStricmp, {at<uint32_t>(record, 0), name}) == 0) return record;
    }
    return 0;
}

// a point trace (bounds {0, 0, 0, 1}, kept 16-byte aligned on the game's stack) from start to end through SV_Trace,
// with the two arguments a5 and a6 that tell it how to treat hit locations
uint32_t G_LocationalTrace(uint32_t results, uint32_t start, uint32_t end, uint32_t pass, uint32_t mask, uint32_t a5,
                           uint32_t a6) {
    AlignedFrame frame(0x28);
    const uint32_t a = frame.base();
    for (uint32_t i = 0; i < 16; i += 4) {
        title_global<uint32_t>(a - 0x20 + i) = title_global<uint32_t>(0x0082E290 + i);
        title_global<uint32_t>(a - 0x10 + i) = title_global<uint32_t>(0x0082E290 + i);
    }
    // the game's registers at the trace; its eax is returned
    return CallRegs(kSvTrace,
                    {{&X86Context::eax, a - 0x10}, {&X86Context::ecx, results}, {&X86Context::edx, a - 0x20},
                     {&X86Context::ebx, start}, {&X86Context::esi, title_global<uint32_t>(0x0082E29C)}},
                    {results, a - 0x10, a - 0x20, end, pass, mask, 0, 1, a5, 1, a6});
}

// the entity that blocks ent at origin: a trace of its box from origin to 16 above (as a capsule for type 1, past
// its owner +0x1a0 for type 3, else past itself) through its clip mask (+0x2a8, 0x11 when none), the entity hit
// when it starts solid; 0 when nothing does or the entity's contents are 0x4000000
uint32_t G_TestEntityPosition(uint32_t ent, uint32_t origin) {
    AlignedFrame frame(0x58);
    const uint32_t a = frame.base();
    const uint32_t results = a - 0x40, end = a - 0x50;
    title_global<uint32_t>(results + 0x30) = 0;
    uint32_t mask = at<uint32_t>(ent, 0x2A8);
    if (mask != 0) {
        if (at<uint32_t>(ent, 0x134) == 0x4000000) return 0;
    } else {
        mask = 0x11;
    }
    title_global<float>(end) = at<float>(origin, 0);
    title_global<float>(end + 4) = at<float>(origin, 4);
    title_global<float>(end + 8) = at<float>(origin, 8) + g(0x0083EBB8);
    const uint8_t type = at<uint8_t>(ent, 0);
    const uint32_t pass = type == 3 ? at<uint32_t>(ent, 0x1A0) : at<uint32_t>(ent, 0x224);
    const uint32_t capsule = type == 1 ? 1 : 0;
    CallReg(&X86Context::ebx, origin, kSvTrace, {results, ent + 0xE0, ent + 0xF0, end, pass, mask, capsule, 0, 0, 0, 0});
    if (title_global<uint8_t>(results + 0x3D) == 0) return 0;
    return HandleEnt(title_global<uint32_t>(results + 0x30));
}

// a missile's trace (G_LocationalTrace); when it starts solid: inside a surface with flag 0x800 it counts as no hit
// (fraction 1), otherwise fraction 0 and the 4 floats at +0x10 = start - end
void G_MissileTrace(uint32_t results, uint32_t start, uint32_t pass, uint32_t end, uint32_t mask, uint32_t a5) {
    {
        AlignedFrame frame(0x18);
        Call(0x002600C0, {results, start, end, pass, mask, a5, 0});
    }
    if (at<uint8_t>(results, 0x3D) == 0) return;
    if (at<uint32_t>(results, 0x28) & 0x800) {
        at<uint8_t>(results, 0x3D) = 0;
        at<float>(results, 0x20) = g(0x0083EB20);
        return;
    }
    at<float>(results, 0x20) = 0.0f;
    float d[4];
    for (uint32_t i = 0; i < 4; i++) d[i] = at<float>(start, i * 4) - at<float>(end, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<float>(results, 0x10 + i * 4) = d[i];
}

// a bullet's end point with random spread: out = start (+0x24) + forward * range + right * x + up * y, where (x, y)
// lies at a random angle and a random fraction of range * tan(spread degrees) from the centre (range 0x0083ee50 for
// weapon class 5, else 0x00830bd8). The game keeps the tangent, then the angle, then its cosine in spread's argument
// slot.
void Bullet_RandomSpread(uint32_t fire, uint32_t out, float spread, uint32_t slot) {
    const uint32_t weapon = at<uint32_t>(fire, 0x3C);
    const float range = at<uint32_t>(weapon, 0xA8) == 5 ? g(0x0083EE50) : g(0x00830BD8);
    double v = X87(double(spread) * double(g(0x0083ED00)));
    v = X87(v / double(g(0x0083EB60)));
    title_global<float>(slot) = float(CrtTan(v));
    const float radius = float(X87(double(g(slot)) * double(range)));
    float angle = float(int32_t(Call(0x001EFCC0, {}))) / g(0x0083EBC8);
    angle = angle * g(0x0083EBCC);
    title_global<float>(slot) = angle;
    const float frac = float(int32_t(Call(0x001EFCC0, {}))) / g(0x0083EBC8);
    float radians = angle * g(0x0083ED00);
    radians = radians / g(0x0083EB60);
    GuestArray<float, 1> sine({});
    CallRegs(kSinCos, {{&X86Context::eax, sine.addr()}, {&X86Context::ecx, slot}}, {Bits(radians)});
    float x = g(slot) * frac;
    float y = g(sine.addr()) * frac;
    x = x * radius;
    y = y * radius;
    for (uint32_t i = 0; i < 12; i += 4) {
        const float f = at<float>(fire, i) * range;
        at<float>(out, i) = f + at<float>(fire, 0x24 + i);
    }
    for (uint32_t i = 0; i < 12; i += 4) {
        const float r = at<float>(fire, 0x0C + i) * x;
        at<float>(out, i) = r + at<float>(out, i);
    }
    for (uint32_t i = 0; i < 12; i += 4) {
        const float u = at<float>(fire, 0x18 + i) * y;
        at<float>(out, i) = u + at<float>(out, i);
    }
}

// frees a vehicle entity's effects: 4 or 6 ids at +0x21c of its vehicle (+0x248; 4 when its def, by +0x178, has
// +0x20 = 1) and the one at +0x234, each set to -1
void Vehicle_StopEffects(uint32_t ent) {
    const uint32_t vehicle = at<uint32_t>(ent, 0x248);
    const uint32_t def = title_global<uint32_t>(0x00950A28 + uint32_t(int32_t(at<int16_t>(vehicle, 0x178))) * 4);
    const uint32_t count = at<uint16_t>(def, 0x20) != 1 ? 6 : 4;
    const auto stop = [](uint32_t slot) {
        const uint32_t id = title_global<uint32_t>(slot);
        if (id == 0xFFFFFFFFu) return;
        CallReg(&X86Context::esi, title_global<uint32_t>(0x0095F5B4), 0x0029B620, {id});
        title_global<uint32_t>(slot) = 0xFFFFFFFFu;
    };
    for (uint32_t i = 0; i < count; i++) stop(vehicle + 0x21C + i * 4);
    stop(vehicle + 0x234);
}

// each turret weapon's (class 7) anim script record (0x00987bf8, 16 bytes) cleared, and its function (+8) from the
// table of 0x34 {hash, function} at 0x00927170 by the hash of the weapon's script name (+0x864), 0 when not there
void G_InitTurretAnimScripts() {
    const int32_t last = title_global<int32_t>(0x0095F4D4);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (int32_t i = 0; i <= last; i++) {
        const uint32_t def = at<uint32_t>(defs, uint32_t(i) * 4);
        if (at<uint32_t>(def, 0x98) != 7) continue;
        const uint32_t record = 0x00987BF8 + uint32_t(i) * 0x10;
        for (uint32_t j = 0; j < 16; j += 4) title_global<uint32_t>(record + j) = 0;
        const uint32_t name = at<uint32_t>(def, 0x864);
        if (at<uint8_t>(name, 0) == 0) continue;
        const uint32_t hash = CallRegs(0x00292FE0, {{&X86Context::eax, def}, {&X86Context::ecx, 0}, {&X86Context::edx, name}}, {});
        uint32_t function = 0;
        for (uint32_t j = 0; j < 0x34; j++) {
            if (title_global<uint32_t>(0x00927170 + j * 8) == hash) {
                function = title_global<uint32_t>(0x00927174 + j * 8);
                break;
            }
        }
        title_global<uint32_t>(record + 8) = function;
    }
}

// clears every vehicle slot's physics body (PhysBody_Clear) and in-use word (+0x170); 0x0098537c = the slots
void Vehicle_ResetPool() {
    if (title_global<uint16_t>(kVehicleCount) == 0) {
        title_global<uint32_t>(0x0098537C) = title_global<uint32_t>(kVehicles);
        return;
    }
    int16_t i = 0;
    do {
        const uint32_t offset = uint32_t(int32_t(i)) * 0x340;
        CallReg(&X86Context::edi, title_global<uint32_t>(kVehicles) + offset, 0x002492F0, {});
        at<uint32_t>(title_global<uint32_t>(kVehicles), offset + 0x170) = 0;
        i = int16_t(i + 1);
    } while (int32_t(i) < int32_t(title_global<uint16_t>(kVehicleCount)));
    title_global<uint32_t>(0x0098537C) = title_global<uint32_t>(kVehicles);
}

// the script_vehicle_collmap entity (classname +0x260 = 0x0097a798) whose targetname (+0x264, its text at +6) is name,
// case ignored; 0 when none is
uint32_t Vehicle_FindCollmap(uint32_t name) {
    const uint32_t count = title_global<uint32_t>(kEntities - 4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = title_global<uint32_t>(kEntities + i * 4);
        if (ent == 0 || at<uint32_t>(ent, 0x260) != title_global<uint32_t>(0x0097A798)) continue;
        const uint32_t target = at<uint32_t>(ent, 0x264);
        if (Call(kStricmp, {target != 0 ? target + 6 : 0, name}) == 0) return ent;
    }
    return 0;
}

// the script_vehicle entity a handle names (0 when none); the error texts are only formatted (va), as in the game
uint32_t Vehicle_FromEntityHandle(uint32_t handle) {
    const uint32_t ent = HandleEnt(handle);
    if (ent == 0) {
        Call(0x002A93D0, {0x0083A110});
        return 0;
    }
    if (at<uint32_t>(ent, 0x260) != title_global<uint32_t>(0x0097A790)) Call(0x002A93D0, {0x0083A158});
    if (at<uint32_t>(ent, 0x248) == 0) Call(0x002A93D0, {0x0083A130});
    return ent;
}

// the file name in path[0..size) after the last '/' or '\\' into dest (*length its length, at most 0xfffe); with
// strip set and a '.' after the first character, the part up to the last '.' through 0x000443e0 instead
void Path_BaseName(uint32_t dest, uint32_t length, uint32_t path, int32_t size, uint8_t strip) {
    int32_t slash = -1, dot = size;
    for (int32_t i = 0; i < size; i++) {
        const char c = at<char>(path, uint32_t(i));
        if (c == '\\' || c == '/') slash = i;
        else if (c == '.') dot = i;
    }
    if (strip != 0 && dot != 0) {
        Call(0x000443E0, {dest, length, path, uint32_t(slash + 1), uint32_t(dot - slash - 1), 0xFFFF});
        return;
    }
    const int32_t start = slash + 1;
    if (start >= 0xFFFF) return;
    int32_t end = size;
    if (end > 0xFFFE) end = 0xFFFE;
    int32_t n = 0;
    for (int32_t i = start; i < end; i++) {
        const char c = at<char>(path, uint32_t(i));
        if (c == 0) break;
        at<char>(dest, uint32_t(n)) = c;
        n++;
    }
    at<int32_t>(length, 0) = n;
    at<char>(dest, uint32_t(n)) = 0;
}

// G_InitGentity: a new entity (0x460 bytes, its memory as the allocator left it) set up for the pool id: the entity
// state cleared (0x002be2e0, eax the entity) and the block at +0xd0 (0x002ceb50), the id at +0x220, no number yet
// (+0x224 0, +0x228 -1), the fields cleared, the script strings (+0x25c ... +0x284 each with its hash after it,
// +0x2f8, +0x3b8 and the seven {word, string} pairs at +0x3d8) made empty (0x0011d5d0), the vector at +0x430 all
// [0x0082eed0] and the same xor 0x0082e0b0 at +0x440; then the string hashes (0x002fb310), the classname the one at
// 0x00984ba4 (0x0011d600) with its hash into +0x260 (0x00292fe0), +0x1a0 ... +0x2b0 and +0x12c cleared, +0x27c and
// +0x264 emptied (0x0011d660), +0x2fc [0x0083eb34], the hashes again and the entity given its number (0x0024f060, edi
// the entity list 0x0097a8c0). Returns the entity; xmm0 and xmm1 as the game leaves them
uint32_t G_InitGentity(uint32_t ent, uint32_t id) {
    X86Context& c = *t_ctx;
    CallRegs(0x002BE2E0, {{&X86Context::eax, ent}, {&X86Context::esi, ent}}, {});
    CallRegs(0x002CEB50, {{&X86Context::eax, ent + 0xD0}, {&X86Context::esi, ent}}, {});
    auto clear = [&](uint32_t from, uint32_t to) {  // the words from..to, both included
        for (uint32_t off = from; off <= to; off += 4) at<uint32_t>(ent, off) = 0;
    };
    auto empty = [&](uint32_t off) {  // a script string with no rep
        CallRegs(0x0011D5D0, {{&X86Context::ecx, ent + off}, {&X86Context::esi, ent}}, {0});
    };
    at<uint32_t>(ent, 0x220) = id;
    at<uint32_t>(ent, 0x224) = 0;
    at<uint32_t>(ent, 0x228) = 0xFFFFFFFF;
    clear(0x22C, 0x258);
    empty(0x25C);
    at<uint32_t>(ent, 0x260) = 0;
    empty(0x264);
    at<uint32_t>(ent, 0x268) = 0;
    empty(0x26C);
    at<uint32_t>(ent, 0x270) = 0;
    empty(0x274);
    at<uint32_t>(ent, 0x278) = 0;
    empty(0x27C);
    empty(0x284);
    at<uint32_t>(ent, 0x28C) = 0;
    at<uint32_t>(ent, 0x290) = 0xFFFFFFFF;
    at<uint8_t>(ent, 0x294) = 0;
    at<uint8_t>(ent, 0x295) = 0;
    at<uint8_t>(ent, 0x297) = 0;
    at<uint8_t>(ent, 0x298) = 0;
    at<uint8_t>(ent, 0x299) = 0;
    clear(0x29C, 0x2B0);
    at<uint32_t>(ent, 0x2F0) = 0;
    at<float>(ent, 0x2F4) = 0.0f;
    empty(0x2F8);
    at<float>(ent, 0x2FC) = 0.0f;
    at<float>(ent, 0x300) = 0.0f;
    clear(0x320, 0x380);
    at<float>(ent, 0x384) = 0.0f;
    at<float>(ent, 0x388) = 0.0f;
    at<float>(ent, 0x38C) = 0.0f;
    at<uint32_t>(ent, 0x3B0) = 0;
    at<uint32_t>(ent, 0x3B4) = 0;
    empty(0x3B8);
    clear(0x3BC, 0x3D4);
    for (uint32_t off = 0x3D8; off < 0x410; off += 8) {
        at<uint32_t>(ent, off) = 0;
        empty(off + 4);
    }
    at<uint16_t>(ent, 0x410) = 0;
    clear(0x414, 0x428);
    at<uint32_t>(ent, 0x450) = 0;
    at<uint32_t>(ent, 0x454) = 0;
    at<uint32_t>(ent, 0x458) = 0xFFFFFFFF;
    at<uint32_t>(ent, 0x260) = 0;
    at<uint32_t>(ent, 0x3C4) = 0;
    at<uint32_t>(ent, 0x3C8) = 0;
    const uint32_t one = title_global<uint32_t>(0x0082EED0);
    uint32_t negated[4];
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(ent, 0x430 + i * 4) = one;
    for (uint32_t i = 0; i < 4; i++) {
        negated[i] = at<uint32_t>(ent, 0x430 + i * 4) ^ title_global<uint32_t>(0x0082E0B0 + i * 4);
        at<uint32_t>(ent, 0x440 + i * 4) = negated[i];
    }
    for (uint32_t off : {0x2C0u, 0x2C4u, 0x2C8u, 0x2D0u, 0x2D4u, 0x2D8u, 0x2E0u, 0x2E4u, 0x2E8u,
                         0x310u, 0x314u, 0x318u, 0x390u, 0x394u, 0x398u, 0x3A0u, 0x3A4u, 0x3A8u})
        at<float>(ent, off) = 0.0f;
    CallReg(&X86Context::esi, ent, 0x002FB310, {});
    CallRegs(0x0011D600, {{&X86Context::ecx, ent + 0x25C}, {&X86Context::esi, ent}}, {0x00984BA4});
    const uint32_t name = at<uint32_t>(ent, 0x25C);
    at<uint32_t>(ent, 0x260) = CallRegs(0x00292FE0, {{&X86Context::edx, name ? name + 6 : 0}, {&X86Context::esi, ent},
                                                     {&X86Context::edi, name}}, {});
    at<uint32_t>(ent, 0x1A0) = 0;
    at<uint32_t>(ent, 0x2B0) = 0;
    at<uint32_t>(ent, 0x1A4) = 0;
    at<uint32_t>(ent, 0x1A8) = 0;
    at<uint32_t>(ent, 0x2A0) = 0;
    at<float>(ent, 0x12C) = 0.0f;
    CallRegs(0x0011D660, {{&X86Context::ecx, ent + 0x27C}, {&X86Context::esi, ent}}, {});
    CallRegs(0x0011D660, {{&X86Context::ecx, ent + 0x264}, {&X86Context::esi, ent}}, {});
    const float value = g(0x0083EB34);
    at<uint32_t>(ent, 0x424) = 0;
    at<uint32_t>(ent, 0x420) = 0;
    at<float>(ent, 0x2FC) = value;
    CallReg(&X86Context::esi, ent, 0x002FB310, {});
    CallRegs(0x0024F060, {{&X86Context::esi, ent}, {&X86Context::edi, 0x0097A8C0}}, {});
    c.xmm[0].u[0] = Bits(value);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) c.xmm[1].u[i] = negated[i];
    return ent;
}

// the entity pool allocation shared by G_Spawn and G_TempEntity: the pool's alloc (0x0028c0f0, the pool in ecx)
// for the pool id (0..0x62 from the pool table at 0x0095f638 +0x38, else none), the global allocator (0x00042c50)
// when the id is -1 or that fails; then G_InitGentity (0x002d6ba0, the entity in eax, the id on the stack). 0 when
// neither gives memory. The spawn count (0x00985374) is left to the callers
uint32_t AllocGentity(uint32_t id, bool try_pool) {
    if (try_pool) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const uint32_t pool = (Wrap(id) >= 0 && Wrap(id) < 0x63) ? at<uint32_t>(pools, 0x38 + id * 4) : 0;
        const uint32_t ent = CallRegs(0x0028C0F0, {{&X86Context::ecx, pool}, {&X86Context::esi, id}}, {0x10, 0x460});
        if (ent) return CallRegs(0x002D6BA0, {{&X86Context::eax, ent}, {&X86Context::esi, id}}, {id});
    }
    const uint32_t ent = CallRegs(0x00042C50, {{&X86Context::esi, id}}, {0x10, 0x460});
    if (!ent) return 0;
    return CallRegs(0x002D6BA0, {{&X86Context::eax, ent}, {&X86Context::esi, id}}, {id});
}

// G_Spawn: a new entity from the pool id in eax (-1: the pool table's default at +0x34, the global allocator when
// that is -1 too), the spawn count bumped; 0 when out of memory
uint32_t G_Spawn(uint32_t id) {
    bool try_pool = true;
    if (id == 0xFFFFFFFF) {
        id = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
        if (id == 0xFFFFFFFF) try_pool = false;
    }
    const uint32_t ent = AllocGentity(id, try_pool);
    title_global<uint32_t>(0x00985374) += 1;
    return ent;
}

// G_TempEntity: an event entity (type 0x11 + event) at an origin from the default pool: the classname
// "tempEntity" (script string 0x00984c50 into +0x25c through 0x0011d600, its configstring index through
// 0x00292fe0 into +0x260), freed after the event (+0x1a4 1, +0x1a8 level.time), the trajectory base and current
// origin at the origin with no delta, then linked (0x002d7fe0, edi) and 0x002fb310. eax is the entity; xmm0-xmm2
// the origin, xmm3 0, as the game leaves them
uint32_t G_TempEntity(uint32_t origin, uint8_t event) {
    X86Context& c = *t_ctx;
    const uint32_t id = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    const uint32_t ent = AllocGentity(id, id != 0xFFFFFFFF);
    title_global<uint32_t>(0x00985374) += 1;
    const uint8_t type = uint8_t(event + 0x11);
    const uint32_t ebx = (c.ebx & ~0xFFu) | type;
    at<uint8_t>(ent, 0) = type;
    CallRegs(0x0011D600, {{&X86Context::ecx, ent + 0x25C}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent}}, {0x00984C50});
    const uint32_t name = at<uint32_t>(ent, 0x25C);
    const uint32_t index = CallRegs(0x00292FE0, {{&X86Context::edx, name ? name + 6 : 0}, {&X86Context::ebx, ebx},
                                                  {&X86Context::esi, ent}, {&X86Context::edi, name}}, {});
    at<uint32_t>(ent, 0x260) = index;
    at<uint32_t>(ent, 0x1A4) = 1;
    at<uint32_t>(ent, 0x1A8) = title_global<uint32_t>(kLevelTime);
    const float x = at<float>(origin, 0), y = at<float>(origin, 4), z = at<float>(origin, 8);
    at<float>(ent, 0x20) = x;
    at<float>(ent, 0x24) = y;
    at<float>(ent, 0x28) = z;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x18) = 0;
    at<uint32_t>(ent, 0x1C) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
    at<float>(ent, 0x140) = x;
    at<float>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    const float xs[4] = {x, y, z, 0.0f};
    for (uint32_t i = 0; i < 4; i++) {
        c.xmm[i] = X86Xmm{};
        c.xmm[i].f[0] = xs[i];
    }
    const uint32_t eax = CallRegs(0x002D7FE0, {{&X86Context::eax, origin}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent},
                                                {&X86Context::edi, ent}}, {});
    CallRegs(0x002FB310, {{&X86Context::eax, eax}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent}, {&X86Context::edi, ent}}, {});
    return ent;
}

// G_FindConfigstringIndex: the index (from 1) of a name among the configstrings from start + 1 (0x00964ce0, script
// strings, their text at +6), compared without case, up to max (ebx); when it is missing and create is set, the
// first empty slot is given the name (0x002bfd80) and 0x0098601c set for the model and the 0xe0 ranges. 0 for no
// name, when it is missing and not created (the error text built through va and dropped), or when there is no room
uint32_t G_FindConfigstringIndex(uint32_t name, uint32_t start, int32_t max, uint32_t create, uint32_t error) {
    if (!name || !at<uint8_t>(name, 0)) return 0;
    int32_t i = 1;
    for (; i < max; i++) {
        const uint32_t cs = title_global<uint32_t>(0x00964CE0 + (start + uint32_t(i)) * 4);
        const uint32_t text = cs ? cs + 6 : 0;
        if (!at<uint8_t>(text, 0)) break;
        if (!Call(kStricmp, {text, name})) return uint32_t(i);
    }
    if (!create) {
        if (error) Call(0x002A93D0, {0x0083289C, error, name});
        return 0;
    }
    if (i == max) return 0;
    Call(0x002BFD80, {start + uint32_t(i), name});
    if (start == 0x20 || start == 0xE0) title_global<uint32_t>(0x0098601C) = 1;
    return uint32_t(i);
}

// G_EntHandleToEnt as the game calls it (0x00013860, the handle's address in eax): the entity, with ecx and edx left
// as that function leaves them (ecx the slot, edx the handle's generation when the slot is in range)
uint32_t HandleToEntRegs(uint32_t handle) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(handle, 0);
    c.ecx = c.edx & 0xFFF;
    const uint32_t ent = G_EntHandleToEnt(handle);
    if (int32_t(c.ecx) < 0x540) c.edx >>= 12;
    return ent;
}

// the vehicle def of a vehicle record (+0x178, a short index into the defs at 0x00950a28)
uint32_t VehicleDef(uint32_t rec) {
    return title_global<uint32_t>(0x00950A28 + uint32_t(int32_t(at<int16_t>(rec, 0x178))) * 4);
}
uint32_t RidingVehicle(uint32_t ent);

// G_ClientInOpenVehicle: 1 when the player rides a vehicle whose def has an open seat (+0x3c set); ecx (the def) and
// edx (its +0x3c) as the game leaves them
uint32_t G_ClientInOpenVehicle(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (!RidingVehicle(ent)) return 0;
    if (!HandleToEntRegs(ent + 0x1A0)) return 0;
    const uint32_t rec = at<uint32_t>(HandleToEntRegs(ent + 0x1A0), 0x248);
    if (!rec) return 0;
    c.ecx = VehicleDef(rec);
    c.edx = at<uint32_t>(c.ecx, 0x3C);
    return c.edx != 0 ? 1 : 0;
}

// G_VehicleCountRider: the vehicle record's rider count (+0x2fc of +0x248) up or down by one, unless the entity's
// rider handle (+0x1a0) names the player (0x0095f534 +4); returns the new count, or that pointer when skipped.
// ecx and edx as the game leaves them (the handle's generation, the entity it names)
uint32_t G_VehicleCountRider(uint32_t ent, uint32_t add) {
    X86Context& c = *t_ctx;
    c.ecx = at<uint32_t>(ent, 0x1A0);
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    const uint32_t slot = c.ecx & 0xFFF;
    c.edx = 0;
    if (int32_t(slot) < 0x540) {
        const uint32_t gen = title_global<uint32_t>(kHandleSlots + 4 + slot * 8);
        c.ecx >>= 12;
        if (c.ecx == gen) c.edx = title_global<uint32_t>(kHandleSlots + slot * 8);
    }
    const uint32_t player = title_global<uint32_t>(0x0095F534);
    if (c.edx == at<uint32_t>(player, 4)) return player;
    uint32_t count = at<uint32_t>(rec, 0x2FC);
    count = add ? count + 1 : count - 1;
    at<uint32_t>(rec, 0x2FC) = count;
    return count;
}

// G_GetTouchTypeFlag: the contents flag an entity touches as: 8 for a vehicle, 0x400000 with no +0x244 record,
// 0x40000000 for a client, else by the record's type (+4) 1, 2, 3: 0x40000, 0x80000, 0x100000, other 0; edx as the
// game leaves it
uint32_t G_GetTouchTypeFlag(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (at<uint32_t>(ent, 0x248)) return 8;
    const uint32_t rec = at<uint32_t>(ent, 0x244);
    if (!rec) return 0x400000;
    c.edx = at<uint32_t>(ent, 0x23C);
    if (c.edx) return 0x40000000;
    switch (at<uint32_t>(rec, 4)) {
    case 1: return 0x40000;
    case 2: return 0x80000;
    case 3: return 0x100000;
    default: return 0;
    }
}

// Vehicle_GetTankEntityNum: into out the entity number (+0x224) of the tank a vehicle slot (0x340 bytes each from
// 0x0098537c) holds: a def of type 2 with a crew (+0x190), its entity a live vehicle (+0x248, health +0x350 above 0)
// without a rider (+0x1a0 0); else 0. Returns out, ecx and edx as the game leaves them
uint32_t Vehicle_GetTankEntityNum(uint32_t index, uint32_t out) {
    X86Context& c = *t_ctx;
    const uint32_t slot = Wrap(index * 0x340 + title_global<uint32_t>(0x0098537C));
    const uint32_t ent = [&]() -> uint32_t {
        c.edx = at<uint32_t>(slot, 0x170);
        c.ecx = slot + 0x170;
        if (!c.edx) return 0;
        c.edx = VehicleDef(slot);
        if (at<uint16_t>(c.edx, 0x20) != 2) return 0;
        c.edx = at<uint32_t>(slot, 0x190);
        if (!c.edx) return 0;
        const uint32_t e = HandleToEntRegs(slot + 0x170);
        c.ecx = at<uint32_t>(e, 0x248);
        if (!c.ecx) return 0;
        c.ecx = at<uint32_t>(e, 0x350);
        if (int32_t(c.ecx) <= 0) return 0;
        c.ecx = at<uint32_t>(e, 0x1A0);
        if (c.ecx) return 0;
        return e;
    }();
    at<uint32_t>(out, 0) = ent ? at<uint32_t>(ent, 0x224) : 0;
    return out;
}

// G_DObjGetTagMatrixPtr: the address of an entity's bone matrix for a tag name (its index through 0x0023aea0, esi
// the name), after the skeleton is brought up to date (0x002d7210, edi the entity): 64 bytes a bone from +0x30 of the
// skeleton (+0x20 of the dobj +0x22c), past the dobj's root bones (+0x60), or the bone's offset alone without a
// skeleton; 0 with no dobj or no such tag. ecx as the game leaves it
uint32_t G_DObjGetTagMatrixPtr(uint32_t ent, uint32_t tag) {
    X86Context& c = *t_ctx;
    const uint32_t dobj = at<uint32_t>(ent, 0x22C);
    if (!dobj) return 0;
    const int32_t bone = int32_t(CallRegs(0x0023AEA0, {{&X86Context::eax, dobj}, {&X86Context::esi, tag}, {&X86Context::edi, ent}}, {}));
    if (bone < 0) return 0;
    CallRegs(0x002D7210, {{&X86Context::esi, uint32_t(bone)}, {&X86Context::edi, ent}}, {});
    const uint32_t d = at<uint32_t>(ent, 0x22C);
    c.ecx = at<uint32_t>(d, 0x20);
    const uint32_t base = c.ecx ? (uint32_t(at<uint8_t>(d, 0x60)) << 6) + c.ecx + 0x30 : 0;
    return (uint32_t(bone) << 6) + base;
}

// G_EntityArray_FindByStringField: the first entity pointer from begin to end (0 entries skipped) whose script
// string field (at offset ebx) is set, not empty and equal to name (0x0011d820); its place goes to out and out is
// returned. The game keeps the field's copy in out's own argument slot and releases it, then name (passed by value)
uint32_t G_EntityArray_FindByStringField(uint32_t field) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;  // the return address
    const uint32_t out = at<uint32_t>(e, 4);
    const uint32_t temp = e + 4, name = e + 8;
    const uint32_t end = at<uint32_t>(e, 0x10);
    c.esp = e - 0xC;  // ebp, esi and edi pushed
    CallReg(&X86Context::ecx, temp, 0x0011D5D0, {0});
    uint32_t p = at<uint32_t>(e, 0xC);
    for (; p != end; p += 4) {
        const uint32_t ent = at<uint32_t>(p, 0);
        if (!ent) continue;
        CallReg(&X86Context::ecx, temp, 0x0011D600, {ent + field});
        const uint32_t s = at<uint32_t>(temp, 0);
        if (!s || s + 6 == 0 || !at<uint8_t>(s, 6)) continue;
        if (Call(0x0011D820, {temp, name}) & 0xFF) break;
    }
    CallReg(&X86Context::ecx, temp, 0x0011D640, {});
    at<uint32_t>(out, 0) = p;
    CallReg(&X86Context::ecx, name, 0x0011D640, {});
    c.esp = e;
    return out;
}

// G_FindEntityByStringField: the entity of the list (esi: its count at +0x2aac, the pointers from +0x2ab0) whose
// script string field at offset (on the stack) equals the script string at name (edx), or 0. The game keeps the
// found place in its argument slot. ecx and edx end as the count and the list's end
uint32_t G_FindEntityByStringField(uint32_t list, uint32_t name, uint32_t field) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;
    const uint32_t begin = list + 0x2AB0;
    // the game's pushes: ebx, end, begin, then the name's copy (0x0011d5e0) in the next word
    at<uint32_t>(e - 4, 0) = c.ebx;
    at<uint32_t>(e - 8, 0) = Wrap(list + at<uint32_t>(list, 0x2AAC) * 4 + 0x2AB0);
    at<uint32_t>(e - 0xC, 0) = begin;
    at<uint32_t>(e - 0x10, 0) = begin;
    c.esp = e - 0x10;
    CallReg(&X86Context::ecx, e - 0x10, 0x0011D5E0, {name});
    // G_EntityArray_FindByStringField(out = the argument slot, name, begin, end), ebx the field
    c.esp = e - 0x14;
    at<uint32_t>(c.esp, 0) = e + 4;
    c.esp -= 4;
    const uint32_t saved_ebx = c.ebx;
    c.ebx = field;
    G_EntityArray_FindByStringField(field);
    c.ebx = saved_ebx;
    c.esp = e;
    c.ecx = at<uint32_t>(list, 0x2AAC);
    c.edx = Wrap(list + c.ecx * 4 + 0x2AB0);
    const uint32_t found = at<uint32_t>(e, 4);
    return found == c.edx ? 0 : at<uint32_t>(found, 0);
}

// G_AllocWorldEntity and G_AllocPlayerEntity: a new entity as G_Spawn makes it for the default pool, kept in the
// level's slot (edi +8 or +4); the player's only when that slot is empty. ecx is the spawn count when out of memory
uint32_t G_AllocLevelEntity(uint32_t slot) {
    X86Context& c = *t_ctx;
    const uint32_t ent = G_Spawn(0xFFFFFFFF);
    if (!ent) c.ecx = title_global<uint32_t>(0x00985374);
    at<uint32_t>(slot, 0) = ent;
    return ent;
}

// G_EntityRemoveNotifyCallback: clears the entry {+8 key, +0xc value} matching key and value in a chain of blocks
// (six entries each, the next block at +0x38); al 1 when found (eax's upper bytes the entry's address, ecx its index,
// edx its block), else eax 0
uint32_t G_EntityRemoveNotifyCallback(uint32_t block, uint32_t key, uint32_t value) {
    X86Context& c = *t_ctx;
    for (;;) {
        for (uint32_t i = 0; i < 6; i++) {
            if (at<uint32_t>(block, 8 + i * 8) == key && at<uint32_t>(block, 0xC + i * 8) == value) {
                at<uint32_t>(block, 0xC + i * 8) = 0;
                at<uint32_t>(block, 8 + i * 8) = 0;
                c.ecx = i, c.edx = block;
                return ((block + 0xC + i * 8) & ~0xFFu) | 1;
            }
        }
        c.ecx = 6, c.edx = block;
        block = at<uint32_t>(block, 0x38);
        if (!block) return 0;
    }
}

// G_EntityAddNotifyCallback: puts {key, value} in the first entry with no value of a chain of blocks (six entries
// each, the next at +0x38), adding a zeroed block of 0x3c bytes from the allocator at 0x0095f568 (0x00044850) when all
// are full; al 1 (ecx key, edx value), or 0 when the allocation fails
uint32_t G_EntityAddNotifyCallback(uint32_t block, uint32_t key, uint32_t value) {
    X86Context& c = *t_ctx;
    for (;;) {
        for (uint32_t i = 0; i < 6; i++) {
            if (at<uint32_t>(block, 0xC + i * 8) == 0) {
                c.ecx = key, c.edx = value;
                at<uint32_t>(block, 8 + i * 8) = key;
                at<uint32_t>(block, 0xC + i * 8) = value;
                return 1;
            }
        }
        if (!at<uint32_t>(block, 0x38)) {
            const uint32_t next = CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F568), 0x00044850, {0x3C, 0});
            if (next) {
                for (uint32_t o = 0; o < 0x3C; o += 4) at<uint32_t>(next, o) = 0;
                c.ecx = next + 0x3C, c.edx = 0;
            }
            at<uint32_t>(block, 0x38) = next;
            if (!next) return 0;
        }
        block = at<uint32_t>(block, 0x38);
    }
}

// G_EntityCallNotifyCallback: the script's notify call (0x0095f49c +0x880) for an entity (its number +0x224) with
// the callback record's words (+0, +0, +8, +0xc), or with 0, 0 and the empty value 0x00922eb8 twice when there is
// no record; esi is passed first, as the game has it
uint32_t G_EntityCallNotifyCallback(uint32_t rec, uint32_t ent, uint32_t esi) {
    const uint32_t fn = at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x880);
    const uint32_t num = at<uint32_t>(ent, 0x224);
    if (rec) {
        const uint32_t r0 = at<uint32_t>(rec, 0);
        return Call(fn, {esi, num, r0, r0, at<uint32_t>(rec, 8), at<uint32_t>(rec, 0xC)});
    }
    const uint32_t empty = title_global<uint32_t>(0x00922EB8);
    return Call(fn, {esi, num, 0, 0, empty, empty});
}

// G_FloatOnWater: an entity (esi) put on the water's surface: the height of the water at its x, y (0x00044ee0, on
// the x87 stack) plus its record's float offset (+0x250 +0xf8, a short), the trajectory base and current origin
// there with no delta. xmm0 0, xmm1 and xmm2 x and y, as the game leaves them; eax the water call's
uint32_t G_FloatOnWater(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t x = at<uint32_t>(ent, 0x140), y = at<uint32_t>(ent, 0x144);
    const uint32_t rec = at<uint32_t>(ent, 0x250);
    const float offset = rec ? float(int32_t(at<int16_t>(rec, 0xF8))) : 0.0f;
    // the game's frame: the offset, x and y in its locals, then three arguments
    const uint32_t e = c.esp;
    c.esp = e - 0x10;
    at<float>(c.esp, 0) = offset;
    at<uint32_t>(c.esp, 4) = x;
    at<uint32_t>(c.esp, 8) = y;
    const uint32_t eax = Call(0x00044EE0, {0, x, y});
    c.esp = e;
    const float z = float(X87(c.st[c.top & 7] + double(offset)));
    x87_pop(c);
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = X86Xmm{};
    c.xmm[2] = X86Xmm{};
    c.xmm[1].u[0] = x;
    c.xmm[2].u[0] = y;
    at<float>(ent, 0x28) = z;
    at<uint32_t>(ent, 0x20) = x;
    at<uint32_t>(ent, 0x24) = y;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x18) = 0;
    at<uint32_t>(ent, 0x1C) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
    at<uint32_t>(ent, 0x140) = x;
    at<uint32_t>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    return eax;
}

// G_EntityList_Init: an entity list (eax) cleared: its 0x2a words of bits all set for the 0x540 entities after
// clearing, each of the 0x540 {entity, generation} slots from +0xa8 to {0, 1}, the count at +0x2aa8 0. ecx and edx
// end as the game leaves them
void G_EntityList_Init(uint32_t list) {
    X86Context& c = *t_ctx;
    for (int32_t i = 0x28; i >= 0; i--) at<uint32_t>(list, 4 + uint32_t(i) * 4) = 0;
    for (uint32_t i = 0; i < 0x540; i++) {
        at<uint32_t>(list, 0xA8 + i * 8) = 0;
        at<uint32_t>(list, 0xAC + i * 8) = 1;
    }
    at<uint32_t>(list, 0x2AA8) = 0;
    for (uint32_t i = 0; i < 0x540; i++) {
        c.edx = i >> 5;
        c.ecx = at<uint32_t>(list, c.edx * 4) | (1u << (i & 31));
        at<uint32_t>(list, c.edx * 4) = c.ecx;
    }
}

// G_GetPlayerTurret: the turret a player uses: the entity its handle +0x1a0 names when the client has the vehicle
// flag (0x100000 in +0xc0) and that entity is a turret (0x200000 in +0x134), else 0; ecx the entity, edx as the
// handle call leaves it
uint32_t G_GetPlayerTurret(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client || !(at<uint32_t>(client, 0xC0) & 0x100000) || !at<uint32_t>(ent, 0x1A0)) return 0;
    c.ecx = HandleToEntRegs(ent + 0x1A0);
    return (at<uint32_t>(c.ecx, 0x134) & 0x200000) ? c.ecx : 0;
}

// G_ClientFreeHeldEntity: the entity a player holds (client +0x5f0) let go: its owner (+0x29c), flags (+0x134) and
// handle (+0x1a0) cleared, its next think the next level time with think 0x0c, the client's slot cleared. Returns it;
// ecx 0, edx the client when there was one
uint32_t G_ClientFreeHeldEntity(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t held = at<uint32_t>(at<uint32_t>(ent, 0x23C), 0x5F0);
    c.ecx = 0;
    if (!held) return 0;
    at<uint32_t>(held, 0x29C) = 0;
    at<uint32_t>(held, 0x134) = 0;
    at<uint32_t>(held, 0x1A0) = 0;
    at<uint32_t>(held, 0x328) = title_global<uint32_t>(kLevelTime) + 1;
    at<uint32_t>(held, 0x32C) = 0x0C;
    c.edx = at<uint32_t>(ent, 0x23C);
    at<uint32_t>(c.edx, 0x5F0) = 0;
    return held;
}

// Fill_Clip: a weapon's clip (the def's clip index +0x5a0 into the player state's clips at +0x280, the clip size from
// 0x00935338) filled from its ammo (the def's ammo index +0x598, the ammo at +0x110), as much as there is; nothing
// for a weapon index outside 1..the weapon count (0x0095f4d4). eax, ecx, edx as the game leaves them
void Fill_Clip(uint32_t ps, uint32_t weapon) {
    X86Context& c = *t_ctx;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    c.eax = def;
    c.ecx = weapon;
    c.edx = at<uint32_t>(def, 0x5A0);
    const uint32_t ammo = at<uint32_t>(def, 0x598);
    if (int32_t(weapon) <= 0 || int32_t(weapon) > title_global<int32_t>(0x0095F4D4)) return;
    const uint32_t clip = ps + 0x280 + c.edx * 4, store = ps + 0x110 + ammo * 4;
    c.eax = title_global<uint32_t>(0x00935338 + c.edx * 4) - at<uint32_t>(clip, 0);
    c.ecx = at<uint32_t>(store, 0);
    if (int32_t(c.eax) > int32_t(c.ecx)) c.eax = c.ecx;
    if (!c.eax) return;
    c.ecx -= c.eax;
    at<uint32_t>(store, 0) = c.ecx;
    at<uint32_t>(clip, 0) += c.eax;
}

// BodySink: a corpse's think: after 6500 ms from its time +0x2f0 it is unlinked (its link +0xd0 cleared, 0x002aacb0)
// and +0x294 cleared; until then it sinks one unit a frame (+0x28 less 1) and thinks again next level time. eax and
// ecx as the game leaves them on that path
void BodySink(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t time = title_global<uint32_t>(kLevelTime);
    c.edx = at<uint32_t>(ent, 0x2F0);
    c.ecx = time - c.edx;
    if (int32_t(c.ecx) > 0x1964) {
        at<uint32_t>(ent, 0xD0) = 0;
        c.eax = CallRegs(0x002AACB0, {{&X86Context::eax, ent + 0xD0}, {&X86Context::esi, ent}}, {});
        at<uint8_t>(ent, 0x294) = 0;
        return;
    }
    const float z = at<float>(ent, 0x28) - g(0x0083EB20);
    c.eax = time + 1;
    at<uint32_t>(ent, 0x328) = c.eax;
    at<float>(ent, 0x28) = z;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = z;
}

// a call into recompiled code with no stack arguments and the registers as they are, leaving eax, ecx and edx as the
// callee leaves them (ebx, esi, edi and ebp kept)
void CallScratch(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
}

// G_FreeFieldStrings: each string field (type 0x10) of a field table ({offset, type} pairs, ending at type 0) of the
// structure at base released (ScriptStringRep_Release 0x0011d5b0, the string in ecx) and cleared. eax ends 0, ecx
// and edx as the game leaves them
void G_FreeFieldStrings(uint32_t fields, uint32_t base) {
    X86Context& c = *t_ctx;
    for (uint32_t f = fields; at<uint32_t>(f, 4) != 0; f += 8) {
        if (at<uint32_t>(f, 4) != 0x10) continue;
        const uint32_t slot = at<uint32_t>(f, 0) + base;
        c.ecx = at<uint32_t>(slot, 0);
        if (c.ecx == 0) continue;
        CallScratch(0x0011D5B0);  // the string in ecx
        at<uint32_t>(slot, 0) = 0;
    }
}

constexpr uint32_t kSpawnVarCharCount = 0x00985624;  // level.numSpawnVarChars, then the characters (0x800)
constexpr uint32_t kSpawnVarChars = 0x00985628;

// G_AddSpawnVarToken: a spawn var's text copied after the others in level.spawnVarChars (G_Error 0x00248af0 when it
// does not fit); its copy is returned, ecx the old count and edx the new one
uint32_t G_AddSpawnVarToken(uint32_t text) {
    X86Context& c = *t_ctx;
    const uint32_t length = uint32_t(std::strlen(static_cast<const char*>(kernel::HostPtr(text))));
    if (int32_t(title_global<uint32_t>(kSpawnVarCharCount) + length + 1) > 0x800) Call(0x00248AF0, {0x00839D74});
    const uint32_t copy = title_global<uint32_t>(kSpawnVarCharCount) + kSpawnVarChars;
    for (uint32_t i = 0; i <= length; i++) at<uint8_t>(copy, i) = at<uint8_t>(text, i);
    c.ecx = title_global<uint32_t>(kSpawnVarCharCount);
    c.edx = c.ecx + length + 1;
    title_global<uint32_t>(kSpawnVarCharCount) = c.edx;
    return copy;
}

// G_SetModel: an entity's model by name (0x00241f40, the name in eax: from the model list 0x0095f6ac at the index,
// else the entity's +0x220, else the level's default +0x34 of 0x0095f638) kept at +0x258. When the model's first
// part names its type (a virtual call of the part's object) as the string at 0x0098c394 (made the first time from
// 0x008329a0) and its info +0x1c is of kind 0xf, the entity's actor record (0x002be200, the entity in esi) gets a
// random variant 1..count-1 (+0x4c) at +0xee. The game's frame is built where the game builds it (locals at entry
// esp - 0x24); eax as the game leaves it
uint32_t G_SetModel(uint32_t ent, uint32_t name, uint32_t index) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    struct Restore {
        X86Context& c;
        uint32_t esp;
        ~Restore() { c.esp = esp; }
    } restore{c, entry};
    c.esp = entry - 0x30;
    const uint32_t out = c.esp + 0x0C, type = c.esp + 0x10;
    uint32_t eax = 1;
    if (!(title_global<uint8_t>(0x0098C3B4) & 1)) {
        title_global<uint32_t>(0x0098C3B4) |= 1;
        eax = CallReg(&X86Context::ecx, 0x0098C394, 0x00011060, {0x008329A0});
    }
    if (name == 0) return eax;
    if (index == 0xFFFFFFFFu) {
        index = at<uint32_t>(ent, 0x220);
        if (index == 0xFFFFFFFFu) index = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    }
    CallEax(0x00241F40, name, {title_global<uint32_t>(0x0095F6AC), out, index});
    const uint32_t model = title_global<uint32_t>(out);
    if (model == 0) return 0;
    at<uint32_t>(ent, 0x258) = model;
    const uint32_t part = at<uint32_t>(at<uint32_t>(at<uint32_t>(model, 0x20), 0x2C), 0);
    if (part == 0) return 0;
    const uint32_t info = at<uint32_t>(at<uint32_t>(at<uint32_t>(part, 0x0C), 4), 4);
    const uint32_t obj = at<uint32_t>(info, 4);
    const uint32_t got = CallReg(&X86Context::ecx, obj, at<uint32_t>(at<uint32_t>(obj, 0), 4), {type});
    eax = CallReg(&X86Context::ecx, 0x0098C394, 0x0001B8F0, {got});
    if (uint8_t(eax) == 0) return eax;
    const uint32_t kind = at<uint32_t>(info, 0x1C);
    if (at<uint32_t>(kind, 4) != 0x0F) return eax;
    const uint32_t r = uint32_t(int32_t(Call(0x001EFCC0, {})) >> 2);
    const uint8_t variant = uint8_t(uint8_t(r % (at<uint32_t>(kind, 0x4C) - 1)) + 1);
    const uint32_t actor = CallReg(&X86Context::esi, ent, 0x002BE200, {});
    at<uint8_t>(actor, 0xEE) = variant;
    return actor;
}
}  // namespace

// the handle's address in eax; the entity in eax
DECOMP_FUNC(00013860) {
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0);
    ctx.ecx = ctx.edx & 0xFFF;
    ctx.eax = decomp::G_EntHandleToEnt(ctx.eax);
    if (int32_t(ctx.ecx) < 0x540) ctx.edx >>= 12;
    decomp::ReturnCdecl(ctx);
}
namespace {
void SetVectorRegs(X86Context& ctx, uint32_t v) {
    ctx.edx = decomp::at<uint32_t>(v, 4);
    ctx.ecx = decomp::at<uint32_t>(v, 8);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}
}  // namespace

DECOMP_FUNC(002B76E0) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetOrigin(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7730) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetOrigin(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7640) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetAngle(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7690) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetAngle(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax (kept)
DECOMP_FUNC(002482F0) {
    ctx.ecx = decomp::G_TriggerContentsFromSpawnflags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the field's offset in edi, the value on the stack (the function pops it); the entity in eax
DECOMP_FUNC(0024D700) {
    ctx.eax = decomp::G_FindEntityByIntField(ctx.esi, ctx.edi, decomp::Arg(ctx, 0));
    ctx.ecx = decomp::at<uint32_t>(ctx.esi, 0x2AAC);
    ctx.edx = ctx.esi + ctx.ecx * 4 + 0x2AB0;
    ctx.esp += 8;
}

// on in dl, the entity in ecx
DECOMP_FUNC(002B7500) {
    decomp::G_SetEntityInList(ctx.ecx, (ctx.edx & 0xFF) != 0);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the key in ebx
DECOMP_FUNC(002A8E40) {
    ctx.eax = decomp::G_EntList190_Disable(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A8E90) {
    ctx.eax = decomp::G_EntList190_Enable(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax (kept), the event and its parameter on the stack
DECOMP_FUNC(002A80B0) {
    decomp::G_AddEvent(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the entity pointer's address in eax, out in esi
DECOMP_FUNC(00204DB0) {
    decomp::Entity_YawToForward(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack; returned in eax
DECOMP_FUNC(002482E0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::multi_wait(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the eleven arguments of G_Trace and G_TraceCapsule on the stack
DECOMP_FUNC(002601E0) {
    using decomp::Arg;
    ctx.eax = decomp::G_Trace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                              Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002601A0) {
    using decomp::Arg;
    ctx.eax = decomp::G_TraceCapsule(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                                     Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// out in edi, the offset and value on the stack; the answer in eax
DECOMP_FUNC(002F5CB0) {
    ctx.eax = decomp::G_FindEntsByField(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the weapon in ecx, precache on the stack
DECOMP_FUNC(0024ACC0) {
    ctx.eax = decomp::G_RegisterWeapon(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
namespace {
void InfoNotnull(X86Context& ctx) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_info_notnull(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x144);
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0x148);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}
}  // namespace

DECOMP_FUNC(0024E620) {
    InfoNotnull(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024E5B0) {
    InfoNotnull(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002489F0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_sound_blend(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0xD4);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002485F0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_script_vehicle_collmap(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the key in edx, out in edi, the fallback on the stack; whether it was there in eax
DECOMP_FUNC(00249D40) {
    ctx.eax = decomp::G_SpawnInt(ctx.edx, ctx.edi, decomp::Arg(ctx, 0)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the key in edx, the fallback and out on the stack; whether it was there in eax, the value in xmm0
DECOMP_FUNC(00249DA0) {
    float value;
    ctx.eax = decomp::G_SpawnFloat(ctx.edx, decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), value) ? 1 : 0;
    ctx.xmm[0].f[0] = value;
    decomp::ReturnCdecl(ctx);
}

// the entity in eax; the tree in eax
DECOMP_FUNC(00252BD0) {
    ctx.eax = decomp::G_GetEntAnimTree(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C9780) {
    ctx.eax = decomp::G_GetEntAnimTree(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(0024BC00) {
    decomp::Vehicle_ClearEntityRefs(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax (kept)
DECOMP_FUNC(0024B140) {
    decomp::G_EntityList_Compact(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx; the body in eax
DECOMP_FUNC(002253B0) {
    ctx.eax = decomp::Phys_FindBodyForEntity(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// self on the stack
DECOMP_FUNC(00248270) {
    decomp::hurt_use(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// self and other on the stack
DECOMP_FUNC(002488D0) {
    decomp::Use_trigger_use(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; the record in eax
DECOMP_FUNC(002F5790) {
    ctx.eax = decomp::G_FindAnimTreeByName(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the seven arguments on the stack
DECOMP_FUNC(002600C0) {
    using decomp::Arg;
    ctx.eax = decomp::G_LocationalTrace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                                        Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the origin on the stack; the blocking entity in eax
DECOMP_FUNC(00262BE0) {
    ctx.eax = decomp::G_TestEntityPosition(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// results, start and pass on the stack, the end in edi, the mask in ecx, G_LocationalTrace's sixth argument in eax
DECOMP_FUNC(00262CE0) {
    using decomp::Arg;
    decomp::G_MissileTrace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.edi, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the fire record in edi, the end point in esi, the spread on the stack
DECOMP_FUNC(00253CB0) {
    decomp::Bullet_RandomSpread(ctx.edi, ctx.esi, decomp::ArgF(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002511C0) {
    decomp::Vehicle_StopEffects(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024ABB0) {
    decomp::G_InitTurretAnimScripts();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024BC70) {
    decomp::Vehicle_ResetPool();
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; the entity in eax
DECOMP_FUNC(0024C2C0) {
    ctx.eax = decomp::Vehicle_FindCollmap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack; the entity in eax
DECOMP_FUNC(0024C330) {
    ctx.eax = decomp::Vehicle_FromEntityHandle(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// dest, length, path, size and strip on the stack
DECOMP_FUNC(00044500) {
    using decomp::Arg;
    decomp::Path_BaseName(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), int32_t(Arg(ctx, 3)), uint8_t(Arg(ctx, 4)));
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the pool id on the stack (ret 4)
DECOMP_FUNC(002D6BA0) {
    ctx.eax = decomp::G_InitGentity(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool id in eax
DECOMP_FUNC(002D7030) {
    ctx.eax = decomp::G_Spawn(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the origin and the event on the stack
DECOMP_FUNC(002DE2D0) {
    ctx.eax = decomp::G_TempEntity(decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}
// the name, the start, create and the error text on the stack, the count in ebx
DECOMP_FUNC(002C39A0) {
    using decomp::Arg;
    ctx.eax = decomp::G_FindConfigstringIndex(Arg(ctx, 0), Arg(ctx, 1), int32_t(ctx.ebx), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024BA60) {
    ctx.eax = decomp::G_ClientInOpenVehicle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, add on the stack
DECOMP_FUNC(0024BCE0) {
    ctx.eax = decomp::G_VehicleCountRider(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(00248EE0) {
    ctx.eax = decomp::G_GetTouchTypeFlag(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the slot index in eax, out in esi
DECOMP_FUNC(0024DAD0) {
    ctx.eax = decomp::Vehicle_GetTankEntityNum(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the tag name in ecx
DECOMP_FUNC(002E3720) {
    ctx.eax = decomp::G_DObjGetTagMatrixPtr(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// out, name, begin and end on the stack (the function pops them), the field's offset in ebx
DECOMP_FUNC(0024D630) {
    ctx.eax = decomp::G_EntityArray_FindByStringField(ctx.ebx);
    ctx.esp += 4 + 0x10;
}

// the list in esi, the name in edx, the field's offset on the stack (the function pops it)
DECOMP_FUNC(0024D6B0) {
    ctx.eax = decomp::G_FindEntityByStringField(ctx.esi, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the slot's base in edi
DECOMP_FUNC(002DDEA0) {
    ctx.eax = decomp::G_AllocLevelEntity(ctx.edi + 8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002DDF10) {
    if (decomp::at<uint32_t>(ctx.edi, 4)) {
        ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    } else {
        ctx.eax = decomp::G_AllocLevelEntity(ctx.edi + 4);
    }
    decomp::ReturnCdecl(ctx);
}

// the block in edx, the key and the value on the stack (the function pops them)
DECOMP_FUNC(002B6E50) {
    ctx.eax = decomp::G_EntityRemoveNotifyCallback(ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the block in eax, the key and the value on the stack (the function pops them)
DECOMP_FUNC(002B6EA0) {
    ctx.eax = decomp::G_EntityAddNotifyCallback(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the record in eax, the entity in ecx, esi passed on
DECOMP_FUNC(002F5D60) {
    ctx.eax = decomp::G_EntityCallNotifyCallback(ctx.eax, ctx.ecx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in esi
DECOMP_FUNC(0024E690) {
    ctx.eax = decomp::G_FloatOnWater(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in eax (kept)
DECOMP_FUNC(00028040) {
    decomp::G_EntityList_Init(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(0024BB30) {
    ctx.eax = decomp::G_GetPlayerTurret(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(0024D320) {
    ctx.eax = decomp::G_ClientFreeHeldEntity(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the player state in esi, the weapon in ecx
DECOMP_FUNC(0024CF70) {
    decomp::Fill_Clip(ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack
DECOMP_FUNC(0024D4D0) {
    decomp::BodySink(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the field table in eax, the structure in ebx
DECOMP_FUNC(0024C5A0) {
    decomp::G_FreeFieldStrings(ctx.eax, ctx.ebx);
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

// the text in eax
DECOMP_FUNC(00249C00) {
    ctx.eax = decomp::G_AddSpawnVarToken(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
// the index in eax (-1 for the entity's own), the name in ecx, the entity in edx
DECOMP_FUNC(002D7C60) {
    ctx.eax = decomp::G_SetModel(ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_vehicle.cpp ----
// The server game's vehicles: the vehicle slots (0x0095f694, 0x340 bytes each, g_vehicleSlotCount a word at
// 0x00986000), the vehicle defs (0x00950a28, their count a word at 0x0095e228), the physics vehicles' frame, the
// vehicle turrets and the use callback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// G_DObjGetWorldTagMatrix: a bone's world matrix into out: the skeleton brought up to date (0x002d7210, edi the
// entity), the entity's axis from its angles (+0x150; forward, then the right negated, then up) and its origin
// (+0x140) as a matrix in the game's locals, times the bone's matrix (64 bytes a bone from +0x30 of the skeleton,
// past the dobj's root bones) through 0x00295060 (eax the local matrix, ecx the bone's, edx out). eax as it returns
uint32_t G_DObjGetWorldTagMatrix(uint32_t ent, uint32_t bone, uint32_t out) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;
    // sub esp, 0x3c, then ebx, ebp, esi and edi pushed
    at<uint32_t>(e - 0x40, 0) = c.ebx;
    at<uint32_t>(e - 0x44, 0) = c.ebp;
    at<uint32_t>(e - 0x48, 0) = c.esi;
    at<uint32_t>(e - 0x4C, 0) = c.edi;
    c.esp = e - 0x4C;
    CallReg(&X86Context::edi, ent, 0x002D7210, {});
    const uint32_t dobj = at<uint32_t>(ent, 0x22C);
    const uint32_t skel = at<uint32_t>(dobj, 0x20);
    const uint32_t base = skel ? (uint32_t(at<uint8_t>(dobj, 0x60)) << 6) + skel + 0x30 : 0;
    // the axis: forward at e-0x30, right at e-0x3c, up at e-0x18
    const uint32_t m = e - 0x30, right = e - 0x3C;
    CallRegs(0x002A2AF0, {{&X86Context::esi, e - 0x18}, {&X86Context::edi, right}, {&X86Context::ecx, m}},
             {ent + 0x150, m});
    at<float>(m, 0xC) = 0.0f - at<float>(right, 0);
    at<float>(m, 0x14) = 0.0f - at<float>(right, 8);
    const float ry = 0.0f - at<float>(right, 4);
    at<uint32_t>(m, 0x24) = at<uint32_t>(ent, 0x140);
    at<uint32_t>(m, 0x28) = at<uint32_t>(ent, 0x144);
    at<float>(m, 0x10) = ry;
    at<uint32_t>(m, 0x2C) = at<uint32_t>(ent, 0x148);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(ent, 0x148);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].f[0] = ry;
    const uint32_t eax = CallRegs(0x00295060, {{&X86Context::eax, m}, {&X86Context::ecx, (bone << 6) + base},
                                               {&X86Context::edx, out}}, {});
    c.esp = e;
    return eax;
}
}  // namespace

// the entity, the bone and out on the stack
DECOMP_FUNC(002E3780) {
    using decomp::Arg;
    ctx.eax = decomp::G_DObjGetWorldTagMatrix(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from game_mid.cpp ----
// Middle-sized game and front-end functions: weapons, dialogue, waits, spawns and orientation of entities, the
// entity method table, HUD layout and scaling, text lines and wrapping, pictures and panels.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Scr_RegisterEntityMethods2: the entity method table at 0x95f49c (+0x540..+0x684) filled with the method functions
void Scr_RegisterEntityMethods2(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 00309030 mov eax, [0x0095F49C]
    W32(c.eax + 0x540u, 0x2FFFA0u);  // 00309035 mov dword ptr [eax+0x540], 0x2FFFA0
    c.ecx = R32(0x95F49Cu);  // 0030903F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x544u, 0x2FFF10u);  // 00309045 mov dword ptr [ecx+0x544], 0x2FFF10
    c.edx = R32(0x95F49Cu);  // 0030904F mov edx, [0x0095F49C]
    W32(c.edx + 0x548u, 0x2FFE40u);  // 00309055 mov dword ptr [edx+0x548], 0x2FFE40
    c.eax = R32(0x95F49Cu);  // 0030905F mov eax, [0x0095F49C]
    W32(c.eax + 0x54Cu, 0x307C10u);  // 00309064 mov dword ptr [eax+0x54C], 0x307C10
    c.ecx = R32(0x95F49Cu);  // 0030906E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x550u, 0x2F9080u);  // 00309074 mov dword ptr [ecx+0x550], 0x2F9080
    c.edx = R32(0x95F49Cu);  // 0030907E mov edx, [0x0095F49C]
    W32(c.edx + 0x554u, 0x307CC0u);  // 00309084 mov dword ptr [edx+0x554], 0x307CC0
    c.eax = R32(0x95F49Cu);  // 0030908E mov eax, [0x0095F49C]
    W32(c.eax + 0x558u, 0x308A90u);  // 00309093 mov dword ptr [eax+0x558], 0x308A90
    c.ecx = R32(0x95F49Cu);  // 0030909D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x55Cu, 0x308A30u);  // 003090A3 mov dword ptr [ecx+0x55C], 0x308A30
    c.edx = R32(0x95F49Cu);  // 003090AD mov edx, [0x0095F49C]
    W32(c.edx + 0x560u, 0x307300u);  // 003090B3 mov dword ptr [edx+0x560], 0x307300
    c.eax = R32(0x95F49Cu);  // 003090BD mov eax, [0x0095F49C]
    W32(c.eax + 0x564u, 0x2F9020u);  // 003090C2 mov dword ptr [eax+0x564], 0x2F9020
    c.ecx = R32(0x95F49Cu);  // 003090CC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x568u, 0x2F8FA0u);  // 003090D2 mov dword ptr [ecx+0x568], 0x2F8FA0
    c.edx = R32(0x95F49Cu);  // 003090DC mov edx, [0x0095F49C]
    W32(c.edx + 0x56Cu, 0x304880u);  // 003090E2 mov dword ptr [edx+0x56C], 0x304880
    c.eax = R32(0x95F49Cu);  // 003090EC mov eax, [0x0095F49C]
    W32(c.eax + 0x570u, 0x3055B0u);  // 003090F1 mov dword ptr [eax+0x570], 0x3055B0
    c.ecx = R32(0x95F49Cu);  // 003090FB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x574u, 0x2F8F50u);  // 00309101 mov dword ptr [ecx+0x574], 0x2F8F50
    c.edx = R32(0x95F49Cu);  // 0030910B mov edx, [0x0095F49C]
    W32(c.edx + 0x578u, 0x2F8ED0u);  // 00309111 mov dword ptr [edx+0x578], 0x2F8ED0
    c.eax = R32(0x95F49Cu);  // 0030911B mov eax, [0x0095F49C]
    W32(c.eax + 0x57Cu, 0x306E90u);  // 00309120 mov dword ptr [eax+0x57C], 0x306E90
    c.ecx = R32(0x95F49Cu);  // 0030912A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x580u, 0x300E20u);  // 00309130 mov dword ptr [ecx+0x580], 0x300E20
    c.edx = R32(0x95F49Cu);  // 0030913A mov edx, [0x0095F49C]
    W32(c.edx + 0x590u, 0x306DB0u);  // 00309140 mov dword ptr [edx+0x590], 0x306DB0
    c.eax = R32(0x95F49Cu);  // 0030914A mov eax, [0x0095F49C]
    W32(c.eax + 0x594u, 0x3072D0u);  // 0030914F mov dword ptr [eax+0x594], 0x3072D0
    c.ecx = R32(0x95F49Cu);  // 00309159 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x598u, 0x307ED0u);  // 0030915F mov dword ptr [ecx+0x598], 0x307ED0
    c.edx = R32(0x95F49Cu);  // 00309169 mov edx, [0x0095F49C]
    W32(c.edx + 0x59Cu, 0x3080E0u);  // 0030916F mov dword ptr [edx+0x59C], 0x3080E0
    c.eax = R32(0x95F49Cu);  // 00309179 mov eax, [0x0095F49C]
    W32(c.eax + 0x5A0u, 0x308070u);  // 0030917E mov dword ptr [eax+0x5A0], 0x308070
    c.ecx = R32(0x95F49Cu);  // 00309188 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5A4u, 0x308010u);  // 0030918E mov dword ptr [ecx+0x5A4], 0x308010
    c.edx = R32(0x95F49Cu);  // 00309198 mov edx, [0x0095F49C]
    W32(c.edx + 0x5A8u, 0x308C50u);  // 0030919E mov dword ptr [edx+0x5A8], 0x308C50
    c.eax = R32(0x95F49Cu);  // 003091A8 mov eax, [0x0095F49C]
    W32(c.eax + 0x5ACu, 0x306D50u);  // 003091AD mov dword ptr [eax+0x5AC], 0x306D50
    c.ecx = R32(0x95F49Cu);  // 003091B7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5B0u, 0x306B60u);  // 003091BD mov dword ptr [ecx+0x5B0], 0x306B60
    c.edx = R32(0x95F49Cu);  // 003091C7 mov edx, [0x0095F49C]
    W32(c.edx + 0x5B4u, 0x306740u);  // 003091CD mov dword ptr [edx+0x5B4], 0x306740
    c.eax = R32(0x95F49Cu);  // 003091D7 mov eax, [0x0095F49C]
    W32(c.eax + 0x5B8u, 0x3063C0u);  // 003091DC mov dword ptr [eax+0x5B8], 0x3063C0
    c.ecx = R32(0x95F49Cu);  // 003091E6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5BCu, 0x2FD100u);  // 003091EC mov dword ptr [ecx+0x5BC], 0x2FD100
    c.edx = R32(0x95F49Cu);  // 003091F6 mov edx, [0x0095F49C]
    W32(c.edx + 0x5C0u, 0x2F8E70u);  // 003091FC mov dword ptr [edx+0x5C0], 0x2F8E70
    c.eax = R32(0x95F49Cu);  // 00309206 mov eax, [0x0095F49C]
    W32(c.eax + 0x5C4u, 0x2F8E00u);  // 0030920B mov dword ptr [eax+0x5C4], 0x2F8E00
    c.ecx = R32(0x95F49Cu);  // 00309215 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5C8u, 0x2F8DA0u);  // 0030921B mov dword ptr [ecx+0x5C8], 0x2F8DA0
    c.edx = R32(0x95F49Cu);  // 00309225 mov edx, [0x0095F49C]
    W32(c.edx + 0x5CCu, 0x2F8D50u);  // 0030922B mov dword ptr [edx+0x5CC], 0x2F8D50
    c.eax = R32(0x95F49Cu);  // 00309235 mov eax, [0x0095F49C]
    W32(c.eax + 0x5D0u, 0x2F8C20u);  // 0030923A mov dword ptr [eax+0x5D0], 0x2F8C20
    c.ecx = R32(0x95F49Cu);  // 00309244 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5D4u, 0x2FCF80u);  // 0030924A mov dword ptr [ecx+0x5D4], 0x2FCF80
    c.edx = R32(0x95F49Cu);  // 00309254 mov edx, [0x0095F49C]
    W32(c.edx + 0x5D8u, 0x2FCF20u);  // 0030925A mov dword ptr [edx+0x5D8], 0x2FCF20
    c.eax = R32(0x95F49Cu);  // 00309264 mov eax, [0x0095F49C]
    W32(c.eax + 0x5DCu, 0x2F8BC0u);  // 00309269 mov dword ptr [eax+0x5DC], 0x2F8BC0
    c.ecx = R32(0x95F49Cu);  // 00309273 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5E0u, 0x307950u);  // 00309279 mov dword ptr [ecx+0x5E0], 0x307950
    c.edx = R32(0x95F49Cu);  // 00309283 mov edx, [0x0095F49C]
    W32(c.edx + 0x5E4u, 0x307720u);  // 00309289 mov dword ptr [edx+0x5E4], 0x307720
    c.eax = R32(0x95F49Cu);  // 00309293 mov eax, [0x0095F49C]
    W32(c.eax + 0x5E8u, 0x305560u);  // 00309298 mov dword ptr [eax+0x5E8], 0x305560
    c.ecx = R32(0x95F49Cu);  // 003092A2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5ECu, 0x307690u);  // 003092A8 mov dword ptr [ecx+0x5EC], 0x307690
    c.edx = R32(0x95F49Cu);  // 003092B2 mov edx, [0x0095F49C]
    W32(c.edx + 0x5F0u, 0x303B70u);  // 003092B8 mov dword ptr [edx+0x5F0], 0x303B70
    c.eax = R32(0x95F49Cu);  // 003092C2 mov eax, [0x0095F49C]
    W32(c.eax + 0x5F4u, 0x307250u);  // 003092C7 mov dword ptr [eax+0x5F4], 0x307250
    c.ecx = R32(0x95F49Cu);  // 003092D1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5F8u, 0x2F8B20u);  // 003092D7 mov dword ptr [ecx+0x5F8], 0x2F8B20
    c.edx = R32(0x95F49Cu);  // 003092E1 mov edx, [0x0095F49C]
    W32(c.edx + 0x5FCu, 0x2F8A40u);  // 003092E7 mov dword ptr [edx+0x5FC], 0x2F8A40
    c.eax = R32(0x95F49Cu);  // 003092F1 mov eax, [0x0095F49C]
    W32(c.eax + 0x600u, 0x300BF0u);  // 003092F6 mov dword ptr [eax+0x600], 0x300BF0
    c.ecx = R32(0x95F49Cu);  // 00309300 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x604u, 0x2FFD40u);  // 00309306 mov dword ptr [ecx+0x604], 0x2FFD40
    c.edx = R32(0x95F49Cu);  // 00309310 mov edx, [0x0095F49C]
    W32(c.edx + 0x608u, 0x2F8A00u);  // 00309316 mov dword ptr [edx+0x608], 0x2F8A00
    c.eax = R32(0x95F49Cu);  // 00309320 mov eax, [0x0095F49C]
    W32(c.eax + 0x60Cu, 0x2F89A0u);  // 00309325 mov dword ptr [eax+0x60C], 0x2F89A0
    c.ecx = R32(0x95F49Cu);  // 0030932F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x610u, 0x2F4BC0u);  // 00309335 mov dword ptr [ecx+0x610], 0x2F4BC0
    c.edx = R32(0x95F49Cu);  // 0030933F mov edx, [0x0095F49C]
    W32(c.edx + 0x614u, 0x2F4BB0u);  // 00309345 mov dword ptr [edx+0x614], 0x2F4BB0
    c.eax = R32(0x95F49Cu);  // 0030934F mov eax, [0x0095F49C]
    W32(c.eax + 0x618u, 0x2F87F0u);  // 00309354 mov dword ptr [eax+0x618], 0x2F87F0
    c.ecx = R32(0x95F49Cu);  // 0030935E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x61Cu, 0x308F20u);  // 00309364 mov dword ptr [ecx+0x61C], 0x308F20
    c.edx = R32(0x95F49Cu);  // 0030936E mov edx, [0x0095F49C]
    W32(c.edx + 0x620u, 0x302BE0u);  // 00309374 mov dword ptr [edx+0x620], 0x302BE0
    c.eax = R32(0x95F49Cu);  // 0030937E mov eax, [0x0095F49C]
    W32(c.eax + 0x624u, 0x2FCED0u);  // 00309383 mov dword ptr [eax+0x624], 0x2FCED0
    c.ecx = R32(0x95F49Cu);  // 0030938D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x628u, 0x2FFCB0u);  // 00309393 mov dword ptr [ecx+0x628], 0x2FFCB0
    c.edx = R32(0x95F49Cu);  // 0030939D mov edx, [0x0095F49C]
    W32(c.edx + 0x62Cu, 0x2FCE80u);  // 003093A3 mov dword ptr [edx+0x62C], 0x2FCE80
    c.eax = R32(0x95F49Cu);  // 003093AD mov eax, [0x0095F49C]
    W32(c.eax + 0x630u, 0x2F87B0u);  // 003093B2 mov dword ptr [eax+0x630], 0x2F87B0
    c.ecx = R32(0x95F49Cu);  // 003093BC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x634u, 0x2F4BA0u);  // 003093C2 mov dword ptr [ecx+0x634], 0x2F4BA0
    c.edx = R32(0x95F49Cu);  // 003093CC mov edx, [0x0095F49C]
    W32(c.edx + 0x638u, 0x2F87A0u);  // 003093D2 mov dword ptr [edx+0x638], 0x2F87A0
    c.eax = R32(0x95F49Cu);  // 003093DC mov eax, [0x0095F49C]
    W32(c.eax + 0x63Cu, 0x2F4B90u);  // 003093E1 mov dword ptr [eax+0x63C], 0x2F4B90
    c.ecx = R32(0x95F49Cu);  // 003093EB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x640u, 0x306310u);  // 003093F1 mov dword ptr [ecx+0x640], 0x306310
    c.edx = R32(0x95F49Cu);  // 003093FB mov edx, [0x0095F49C]
    W32(c.edx + 0x644u, 0x3062A0u);  // 00309401 mov dword ptr [edx+0x644], 0x3062A0
    c.eax = R32(0x95F49Cu);  // 0030940B mov eax, [0x0095F49C]
    W32(c.eax + 0x648u, 0x2F8480u);  // 00309410 mov dword ptr [eax+0x648], 0x2F8480
    c.ecx = R32(0x95F49Cu);  // 0030941A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x64Cu, 0x305470u);  // 00309420 mov dword ptr [ecx+0x64C], 0x305470
    c.edx = R32(0x95F49Cu);  // 0030942A mov edx, [0x0095F49C]
    W32(c.edx + 0x650u, 0x2F8420u);  // 00309430 mov dword ptr [edx+0x650], 0x2F8420
    c.eax = R32(0x95F49Cu);  // 0030943A mov eax, [0x0095F49C]
    W32(c.eax + 0x584u, 0x2F8710u);  // 0030943F mov dword ptr [eax+0x584], 0x2F8710
    c.ecx = R32(0x95F49Cu);  // 00309449 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x588u, 0x2F8540u);  // 0030944F mov dword ptr [ecx+0x588], 0x2F8540
    c.edx = R32(0x95F49Cu);  // 00309459 mov edx, [0x0095F49C]
    W32(c.edx + 0x58Cu, 0x2F86B0u);  // 0030945F mov dword ptr [edx+0x58C], 0x2F86B0
    c.eax = R32(0x95F49Cu);  // 00309469 mov eax, [0x0095F49C]
    W32(c.eax + 0x8BCu, 0x2F4B80u);  // 0030946E mov dword ptr [eax+0x8BC], 0x2F4B80
    c.ecx = R32(0x95F49Cu);  // 00309478 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8C0u, 0x2F4B70u);  // 0030947E mov dword ptr [ecx+0x8C0], 0x2F4B70
    c.edx = R32(0x95F49Cu);  // 00309488 mov edx, [0x0095F49C]
    W32(c.edx + 0x8C4u, 0x2F4B60u);  // 0030948E mov dword ptr [edx+0x8C4], 0x2F4B60
    return Ret(c);  // 00309498 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00309030) { Scr_RegisterEntityMethods2(ctx); }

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

// GScr_SetEntityMethods: the entity method table of the level (0x95f49c): about thirty handlers set
void GScr_SetEntityMethods(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 003088B0 mov eax, [0x0095F49C]
    W32(c.eax + 0x73Cu, 0x307090u);  // 003088B5 mov dword ptr [eax+0x73C], 0x307090
    c.ecx = R32(0x95F49Cu);  // 003088BF mov ecx, [0x0095F49C]
    W32(c.ecx + 0x740u, 0x2F71A0u);  // 003088C5 mov dword ptr [ecx+0x740], 0x2F71A0
    c.edx = R32(0x95F49Cu);  // 003088CF mov edx, [0x0095F49C]
    W32(c.edx + 0x744u, 0x2F7120u);  // 003088D5 mov dword ptr [edx+0x744], 0x2F7120
    c.eax = R32(0x95F49Cu);  // 003088DF mov eax, [0x0095F49C]
    W32(c.eax + 0x748u, 0x2F70B0u);  // 003088E4 mov dword ptr [eax+0x748], 0x2F70B0
    c.ecx = R32(0x95F49Cu);  // 003088EE mov ecx, [0x0095F49C]
    W32(c.ecx + 0x74Cu, 0x2F7040u);  // 003088F4 mov dword ptr [ecx+0x74C], 0x2F7040
    c.edx = R32(0x95F49Cu);  // 003088FE mov edx, [0x0095F49C]
    W32(c.edx + 0x750u, 0x2F6FB0u);  // 00308904 mov dword ptr [edx+0x750], 0x2F6FB0
    c.eax = R32(0x95F49Cu);  // 0030890E mov eax, [0x0095F49C]
    W32(c.eax + 0x754u, 0x2F6F40u);  // 00308913 mov dword ptr [eax+0x754], 0x2F6F40
    c.ecx = R32(0x95F49Cu);  // 0030891D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x758u, 0x302A80u);  // 00308923 mov dword ptr [ecx+0x758], 0x302A80
    c.edx = R32(0x95F49Cu);  // 0030892D mov edx, [0x0095F49C]
    W32(c.edx + 0x75Cu, 0x307010u);  // 00308933 mov dword ptr [edx+0x75C], 0x307010
    c.eax = R32(0x95F49Cu);  // 0030893D mov eax, [0x0095F49C]
    W32(c.eax + 0x760u, 0x2F6E20u);  // 00308942 mov dword ptr [eax+0x760], 0x2F6E20
    c.ecx = R32(0x95F49Cu);  // 0030894C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x764u, 0x2F6DE0u);  // 00308952 mov dword ptr [ecx+0x764], 0x2F6DE0
    c.edx = R32(0x95F49Cu);  // 0030895C mov edx, [0x0095F49C]
    W32(c.edx + 0x768u, 0x2F6D70u);  // 00308962 mov dword ptr [edx+0x768], 0x2F6D70
    c.eax = R32(0x95F49Cu);  // 0030896C mov eax, [0x0095F49C]
    W32(c.eax + 0x76Cu, 0x2F6D30u);  // 00308971 mov dword ptr [eax+0x76C], 0x2F6D30
    c.ecx = R32(0x95F49Cu);  // 0030897B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x770u, 0x2F6CF0u);  // 00308981 mov dword ptr [ecx+0x770], 0x2F6CF0
    c.edx = R32(0x95F49Cu);  // 0030898B mov edx, [0x0095F49C]
    W32(c.edx + 0x774u, 0x2F6CA0u);  // 00308991 mov dword ptr [edx+0x774], 0x2F6CA0
    c.eax = R32(0x95F49Cu);  // 0030899B mov eax, [0x0095F49C]
    W32(c.eax + 0x778u, 0x2F6C10u);  // 003089A0 mov dword ptr [eax+0x778], 0x2F6C10
    c.ecx = R32(0x95F49Cu);  // 003089AA mov ecx, [0x0095F49C]
    W32(c.ecx + 0x77Cu, 0x3053C0u);  // 003089B0 mov dword ptr [ecx+0x77C], 0x3053C0
    c.edx = R32(0x95F49Cu);  // 003089BA mov edx, [0x0095F49C]
    W32(c.edx + 0x780u, 0x2F6BC0u);  // 003089C0 mov dword ptr [edx+0x780], 0x2F6BC0
    c.eax = R32(0x95F49Cu);  // 003089CA mov eax, [0x0095F49C]
    W32(c.eax + 0x784u, 0x2F6B80u);  // 003089CF mov dword ptr [eax+0x784], 0x2F6B80
    c.ecx = R32(0x95F49Cu);  // 003089D9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x788u, 0x2F6AC0u);  // 003089DF mov dword ptr [ecx+0x788], 0x2F6AC0
    c.edx = R32(0x95F49Cu);  // 003089E9 mov edx, [0x0095F49C]
    W32(c.edx + 0x78Cu, 0x2F69D0u);  // 003089EF mov dword ptr [edx+0x78C], 0x2F69D0
    c.eax = R32(0x95F49Cu);  // 003089F9 mov eax, [0x0095F49C]
    W32(c.eax + 0x790u, 0x2F6950u);  // 003089FE mov dword ptr [eax+0x790], 0x2F6950
    c.ecx = R32(0x95F49Cu);  // 00308A08 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x794u, 0x308150u);  // 00308A0E mov dword ptr [ecx+0x794], 0x308150
    c.edx = R32(0x95F49Cu);  // 00308A18 mov edx, [0x0095F49C]
    W32(c.edx + 0x798u, 0x2F68F0u);  // 00308A1E mov dword ptr [edx+0x798], 0x2F68F0
    return Ret(c);  // 00308A28 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(003088B0) { GScr_SetEntityMethods(ctx); }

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

// G_CheckGameModeChange: whether the level may change now: the mode name compared with the names at 0x984ac4.. (0x11d820); a server command (0x2bffd0) for a level that cannot, the next check time set 100 ms ahead (0x985e2c)
void G_CheckGameModeChange(X86Context& c) {
    c.eax = R32(0x985E2Cu);  // 002FC920 mov eax, [0x00985E2C]
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_002FC983;  // 002FC92B jnle 0x002FC983
    Push(c, c.esi);  // 002FC92D push esi
    Push(c, 0x984AC4u);  // 002FC92E push 0x984AC4
    CallAt(c, 0x0011D820, 0x002FC938);  // 002FC933 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC938 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002FC986;  // 002FC93D jz 0x002FC986
    Push(c, c.esi);  // 002FC93F push esi
    Push(c, 0x984AE0u);  // 002FC940 push 0x984AE0
    CallAt(c, 0x0011D820, 0x002FC94A);  // 002FC945 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC94A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002FC986;  // 002FC94F jz 0x002FC986
    Push(c, c.esi);  // 002FC951 push esi
    Push(c, 0x984B04u);  // 002FC952 push 0x984B04
    CallAt(c, 0x0011D820, 0x002FC95C);  // 002FC957 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC95C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 002FC961 jnz 0x002FC96A
        Push(c, 0x831C0Cu);  // 002FC963 push 0x831C0C
        goto loc_002FC9AA;  // 002FC968 jmp 0x002FC9AA
    }
    Push(c, c.esi);  // 002FC96A push esi
    Push(c, 0x984B48u);  // 002FC96B push 0x984B48
    CallAt(c, 0x0011D820, 0x002FC975);  // 002FC970 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC975 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002FC983;  // 002FC97A jnz 0x002FC983
    Push(c, 0x831BE4u);  // 002FC97C push 0x831BE4
    goto loc_002FC9AA;  // 002FC981 jmp 0x002FC9AA
loc_002FC983:
    SetLow8(c.eax, 0u);  // 002FC983 xor al, al
    return Ret(c);  // 002FC985 ret
loc_002FC986:
    c.ecx = R32(0x95F8F0u);  // 002FC986 mov ecx, [0x0095F8F0]
    c.eax = R32(c.ecx + 0x4u);  // 002FC98C mov eax, [ecx+0x04]
    c.ecx = R32(c.eax + 0x13D4u);  // 002FC98F mov ecx, [eax+0x13D4]
    if (c.ecx != 0) {  // 002FC997 jz 0x002FC9A5
        c.edx = R32(c.eax + 0x13D8u);  // 002FC999 mov edx, [eax+0x13D8]
        if (c.edx == R32(c.esp + 0x4u)) goto loc_002FC9BF;  // 002FC9A3 jz 0x002FC9BF
    }
    Push(c, 0x831C38u);  // 002FC9A5 push 0x831C38
loc_002FC9AA:
    CallAt(c, 0x002A93D0, 0x002FC9AF);  // 002FC9AA call 0x002A93D0
    c.ecx = c.esp;  // 002FC9AF mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FC9B1 mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FC9BC);  // 002FC9B7 call 0x002BFFD0
    c.esp = c.esp + 0x4u;  // 002FC9BC add esp, 0x04
loc_002FC9BF:
    c.eax = R32(0x98540Cu);  // 002FC9BF mov eax, [0x0098540C]
    c.eax = c.eax + 0x64u;  // 002FC9C4 add eax, 0x64
    W32(0x985E2Cu, c.eax);  // 002FC9C7 mov [0x00985E2C], eax
    SetLow8(c.eax, 0x1u);  // 002FC9CC mov al, 0x01
    return Ret(c);  // 002FC9CE ret
}

// Scr_RegisterEntityMethods: the entity method table at 0x95f49c (+0x684..+0x738) filled with the method functions
void Scr_RegisterEntityMethods(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 00302360 mov eax, [0x0095F49C]
    W32(c.eax + 0x684u, 0x2FCDA0u);  // 00302365 mov dword ptr [eax+0x684], 0x2FCDA0
    c.ecx = R32(0x95F49Cu);  // 0030236F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x688u, 0x2FCCE0u);  // 00302375 mov dword ptr [ecx+0x688], 0x2FCCE0
    c.edx = R32(0x95F49Cu);  // 0030237F mov edx, [0x0095F49C]
    W32(c.edx + 0x68Cu, 0x2F8360u);  // 00302385 mov dword ptr [edx+0x68C], 0x2F8360
    c.eax = R32(0x95F49Cu);  // 0030238F mov eax, [0x0095F49C]
    W32(c.eax + 0x690u, 0x2F82A0u);  // 00302394 mov dword ptr [eax+0x690], 0x2F82A0
    c.ecx = R32(0x95F49Cu);  // 0030239E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x694u, 0x2F8230u);  // 003023A4 mov dword ptr [ecx+0x694], 0x2F8230
    c.edx = R32(0x95F49Cu);  // 003023AE mov edx, [0x0095F49C]
    W32(c.edx + 0x698u, 0x2F80D0u);  // 003023B4 mov dword ptr [edx+0x698], 0x2F80D0
    c.eax = R32(0x95F49Cu);  // 003023BE mov eax, [0x0095F49C]
    W32(c.eax + 0x69Cu, 0x2F8160u);  // 003023C3 mov dword ptr [eax+0x69C], 0x2F8160
    c.ecx = R32(0x95F49Cu);  // 003023CD mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6A0u, 0x2FFC00u);  // 003023D3 mov dword ptr [ecx+0x6A0], 0x2FFC00
    c.edx = R32(0x95F49Cu);  // 003023DD mov edx, [0x0095F49C]
    W32(c.edx + 0x6A4u, 0x2FCC20u);  // 003023E3 mov dword ptr [edx+0x6A4], 0x2FCC20
    c.eax = R32(0x95F49Cu);  // 003023ED mov eax, [0x0095F49C]
    W32(c.eax + 0x6A8u, 0x2FCB60u);  // 003023F2 mov dword ptr [eax+0x6A8], 0x2FCB60
    c.ecx = R32(0x95F49Cu);  // 003023FC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6ACu, 0x2F8000u);  // 00302402 mov dword ptr [ecx+0x6AC], 0x2F8000
    c.edx = R32(0x95F49Cu);  // 0030240C mov edx, [0x0095F49C]
    W32(c.edx + 0x6B0u, 0x2F7EF0u);  // 00302412 mov dword ptr [edx+0x6B0], 0x2F7EF0
    c.eax = R32(0x95F49Cu);  // 0030241C mov eax, [0x0095F49C]
    W32(c.eax + 0x6B4u, 0x2FCB20u);  // 00302421 mov dword ptr [eax+0x6B4], 0x2FCB20
    c.ecx = R32(0x95F49Cu);  // 0030242B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6B8u, 0x2F7E90u);  // 00302431 mov dword ptr [ecx+0x6B8], 0x2F7E90
    c.edx = R32(0x95F49Cu);  // 0030243B mov edx, [0x0095F49C]
    W32(c.edx + 0x6BCu, 0x2FCAE0u);  // 00302441 mov dword ptr [edx+0x6BC], 0x2FCAE0
    c.eax = R32(0x95F49Cu);  // 0030244B mov eax, [0x0095F49C]
    W32(c.eax + 0x6C0u, 0x2F7E20u);  // 00302450 mov dword ptr [eax+0x6C0], 0x2F7E20
    c.ecx = R32(0x95F49Cu);  // 0030245A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6C4u, 0x2F7DD0u);  // 00302460 mov dword ptr [ecx+0x6C4], 0x2F7DD0
    c.edx = R32(0x95F49Cu);  // 0030246A mov edx, [0x0095F49C]
    W32(c.edx + 0x6C8u, 0x2F7D80u);  // 00302470 mov dword ptr [edx+0x6C8], 0x2F7D80
    c.eax = R32(0x95F49Cu);  // 0030247A mov eax, [0x0095F49C]
    W32(c.eax + 0x6CCu, 0x2F7D30u);  // 0030247F mov dword ptr [eax+0x6CC], 0x2F7D30
    c.ecx = R32(0x95F49Cu);  // 00302489 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6D0u, 0x2F7CE0u);  // 0030248F mov dword ptr [ecx+0x6D0], 0x2F7CE0
    c.edx = R32(0x95F49Cu);  // 00302499 mov edx, [0x0095F49C]
    W32(c.edx + 0x6D4u, 0x2FCA90u);  // 0030249F mov dword ptr [edx+0x6D4], 0x2FCA90
    c.eax = R32(0x95F49Cu);  // 003024A9 mov eax, [0x0095F49C]
    W32(c.eax + 0x6D8u, 0x301EE0u);  // 003024AE mov dword ptr [eax+0x6D8], 0x301EE0
    c.ecx = R32(0x95F49Cu);  // 003024B8 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6DCu, 0x2F7C80u);  // 003024BE mov dword ptr [ecx+0x6DC], 0x2F7C80
    c.edx = R32(0x95F49Cu);  // 003024C8 mov edx, [0x0095F49C]
    W32(c.edx + 0x6E0u, 0x2F7C20u);  // 003024CE mov dword ptr [edx+0x6E0], 0x2F7C20
    c.eax = R32(0x95F49Cu);  // 003024D8 mov eax, [0x0095F49C]
    W32(c.eax + 0x6E4u, 0x2F7BC0u);  // 003024DD mov dword ptr [eax+0x6E4], 0x2F7BC0
    c.ecx = R32(0x95F49Cu);  // 003024E7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6E8u, 0x2F7B60u);  // 003024ED mov dword ptr [ecx+0x6E8], 0x2F7B60
    c.edx = R32(0x95F49Cu);  // 003024F7 mov edx, [0x0095F49C]
    W32(c.edx + 0x6ECu, 0x2F7B00u);  // 003024FD mov dword ptr [edx+0x6EC], 0x2F7B00
    c.eax = R32(0x95F49Cu);  // 00302507 mov eax, [0x0095F49C]
    W32(c.eax + 0x6F0u, 0x2F7AA0u);  // 0030250C mov dword ptr [eax+0x6F0], 0x2F7AA0
    c.ecx = R32(0x95F49Cu);  // 00302516 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6F4u, 0x2F4B30u);  // 0030251C mov dword ptr [ecx+0x6F4], 0x2F4B30
    c.edx = R32(0x95F49Cu);  // 00302526 mov edx, [0x0095F49C]
    W32(c.edx + 0x6F8u, 0x2F4B20u);  // 0030252C mov dword ptr [edx+0x6F8], 0x2F4B20
    c.eax = R32(0x95F49Cu);  // 00302536 mov eax, [0x0095F49C]
    W32(c.eax + 0x6FCu, 0x2FCA80u);  // 0030253B mov dword ptr [eax+0x6FC], 0x2FCA80
    c.ecx = R32(0x95F49Cu);  // 00302545 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x700u, 0x2F4B10u);  // 0030254B mov dword ptr [ecx+0x700], 0x2F4B10
    c.edx = R32(0x95F49Cu);  // 00302555 mov edx, [0x0095F49C]
    W32(c.edx + 0x704u, 0x2F7A50u);  // 0030255B mov dword ptr [edx+0x704], 0x2F7A50
    c.eax = R32(0x95F49Cu);  // 00302565 mov eax, [0x0095F49C]
    W32(c.eax + 0x708u, 0x2F4B00u);  // 0030256A mov dword ptr [eax+0x708], 0x2F4B00
    c.ecx = R32(0x95F49Cu);  // 00302574 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x70Cu, 0x2FCA10u);  // 0030257A mov dword ptr [ecx+0x70C], 0x2FCA10
    c.edx = R32(0x95F49Cu);  // 00302584 mov edx, [0x0095F49C]
    W32(c.edx + 0x710u, 0x2FC9D0u);  // 0030258A mov dword ptr [edx+0x710], 0x2FC9D0
    c.eax = R32(0x95F49Cu);  // 00302594 mov eax, [0x0095F49C]
    W32(c.eax + 0x714u, 0x2F79D0u);  // 00302599 mov dword ptr [eax+0x714], 0x2F79D0
    c.ecx = R32(0x95F49Cu);  // 003025A3 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x718u, 0x2FFB90u);  // 003025A9 mov dword ptr [ecx+0x718], 0x2FFB90
    c.edx = R32(0x95F49Cu);  // 003025B3 mov edx, [0x0095F49C]
    W32(c.edx + 0x71Cu, 0x2F7980u);  // 003025B9 mov dword ptr [edx+0x71C], 0x2F7980
    c.eax = R32(0x95F49Cu);  // 003025C3 mov eax, [0x0095F49C]
    W32(c.eax + 0x720u, 0x2F78A0u);  // 003025C8 mov dword ptr [eax+0x720], 0x2F78A0
    c.ecx = R32(0x95F49Cu);  // 003025D2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x724u, 0x2F76C0u);  // 003025D8 mov dword ptr [ecx+0x724], 0x2F76C0
    c.edx = R32(0x95F49Cu);  // 003025E2 mov edx, [0x0095F49C]
    W32(c.edx + 0x728u, 0x2F75E0u);  // 003025E8 mov dword ptr [edx+0x728], 0x2F75E0
    c.eax = R32(0x95F49Cu);  // 003025F2 mov eax, [0x0095F49C]
    W32(c.eax + 0x72Cu, 0x2F74A0u);  // 003025F7 mov dword ptr [eax+0x72C], 0x2F74A0
    c.ecx = R32(0x95F49Cu);  // 00302601 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x730u, 0x2F73C0u);  // 00302607 mov dword ptr [ecx+0x730], 0x2F73C0
    c.edx = R32(0x95F49Cu);  // 00302611 mov edx, [0x0095F49C]
    W32(c.edx + 0x734u, 0x2F72D0u);  // 00302617 mov dword ptr [edx+0x734], 0x2F72D0
    c.eax = R32(0x95F49Cu);  // 00302621 mov eax, [0x0095F49C]
    W32(c.eax + 0x738u, 0x2F7210u);  // 00302626 mov dword ptr [eax+0x738], 0x2F7210
    return Ret(c);  // 00302630 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002FC920) { G_CheckGameModeChange(ctx); }
DECOMP_FUNC(00302360) { Scr_RegisterEntityMethods(ctx); }

// ---- from hud_elem_fields.cpp ----
// The client HUD elements' field setters (the 16 elements at 0x94cc88, 0x7c bytes each, +0 in use): one small
// function per field, each setting it on an element in use and doing nothing otherwise.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: eax the element's address (or what the game left there), ecx the word or byte
// stored, xmm0 the float stored (its upper lanes cleared), as the game leaves them.
namespace decomp {
namespace {

constexpr uint32_t kHudElems = 0x0094CC88;  // the 16 client HUD elements, 0x7c bytes each

// the element of an index (its address; the game skips a 0 result), when it is in use
bool ElemInUse(X86Context& c) {
    c.eax = kernel::R32(c.esp + 4) * 0x7Cu + kHudElems;
    return c.eax != 0 && kernel::R32(c.eax) != 0;
}
}  // namespace

// HudElem_SetWord (index, value): the word at off set
void HudElem_SetWord(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    c.ecx = kernel::R32(c.esp + 8);
    kernel::W32(c.eax + off, c.ecx);
}

// HudElem_SetFloat (index, value): the float at off set, through xmm0
void HudElem_SetFloat(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    c.xmm[0].u[0] = kernel::R32(c.esp + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    kernel::W32(c.eax + off, c.xmm[0].u[0]);
}

// HudElem_SetByte (index, value): the byte at off set, through cl
void HudElem_SetByte(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    const uint8_t v = kernel::G<uint8_t>(c.esp + 8);
    c.ecx = (c.ecx & 0xFFFFFF00u) | v;
    kernel::G<uint8_t>(c.eax + off) = v;
}
}  // namespace

// the words at +4, +8, +0x14 and +0x18
DECOMP_FUNC(00015C50) {
    decomp::HudElem_SetWord(ctx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015C90) {
    decomp::HudElem_SetWord(ctx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015CD0) {
    decomp::HudElem_SetWord(ctx, 0x14);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015D10) {
    decomp::HudElem_SetWord(ctx, 0x18);
    decomp::ReturnCdecl(ctx);
}
// +0x6c and the colour (+0xc)
DECOMP_FUNC(00015D50) {
    decomp::HudElem_SetFloat(ctx, 0x6C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00015D90) {
    decomp::HudElem_SetFloat(ctx, 0x0C);
    decomp::ReturnCdecl(ctx);
}
// the byte at +0x1f
DECOMP_FUNC(00015DD0) {
    decomp::HudElem_SetByte(ctx, 0x1F);
    decomp::ReturnCdecl(ctx);
}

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

// G_GetEntityOrigin (0029AFC0): the origin (+0x140) of the entity of handle +0xC of ecx (the null entity when stale)
// copied to eax (in: ECX, EAX)
void G_GetEntityOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0xCu);
    c.ecx = c.edx;
    Push(c, c.esi);
    c.ecx = c.ecx & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0029AFED;
    Push(c, c.edi);
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);
    if (ua != ub) goto loc_0029AFED;
    c.esi = R32(c.ecx * 8 + 0x97A968u);
loc_0029AFED:
    c.esi = c.esi + 0x140u;
    c.ecx = R32(c.esi);
    c.edx = c.eax;
    W32(c.edx, c.ecx);
    c.ecx = R32(c.esi + 0x4u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esi + 0x8u);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.esi + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// G_EndScriptWait (0029B820): when the entity's wait (+0x3C4) is set and its id (+0x3C8) is the argument: the notify
// sent and both cleared (ret 4) (in: EAX)
void G_EndScriptWait(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (c.esi == 0) goto loc_0029B857;
    c.eax = R32(c.esi + 0x3C4u);
    if (c.eax == 0) goto loc_0029B857;
    c.ecx = R32(c.esi + 0x3C8u);
    if (c.ecx != R32(c.esp + 0x8u)) goto loc_0029B857;
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0029B843);
    W32(c.esi + 0x3C4u, 0x0u);
    W32(c.esi + 0x3C8u, 0x0u);
loc_0029B857:
    c.esi = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0029AFC0) { decomp::G_GetEntityOrigin(ctx); }
DECOMP_FUNC(0029B820) { decomp::G_EndScriptWait(ctx); }

// ---- from scr_builtins.cpp ----
// Small script-side functions: the field setters and getters the script's builtins call (a value clamped into a
// structure, an entity's flags through its handle), the waits that count down, a script object's text kept in a
// chain of 0xfc-byte blocks, and the script variable bookkeeping around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_scr_builtins(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_builtins(uint32_t a) { return kernel::R32(a); }
void W32_scr_builtins(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float RF(uint32_t a) { return kernel::G<float>(a); }
}  // namespace

// ScrField_GetEntityNumber (object, -, out): the entity number (+0x224) of the entity the object's +0x3c points at,
// when the object is in use (+0) and has one
void ScrField_GetEntityNumber(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_builtins(esp0 + 4);
    c.eax = R32_scr_builtins(c.ecx + 0x3C);
    if (R32_scr_builtins(c.ecx) == 0 || c.eax == 0) return;
    c.eax = R32_scr_builtins(c.eax);
    if (c.eax == 0) return;
    c.eax = R32_scr_builtins(c.eax + 0x224);
    c.ecx = R32_scr_builtins(esp0 + 0x0C);
    W32_scr_builtins(c.ecx, c.eax);
}

// ScrField_SetMilliseconds (object, offset, the seconds' address): the integer seconds times 0x83eb9c (1000) plus
// 0x83eb24 (0.5), truncated, at object+offset
void ScrField_SetMilliseconds(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_builtins(esp0 + 0x0C);
    c.xmm[0].f[0] = float(int32_t(R32_scr_builtins(c.eax)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * RF(0x0083EB9C);
    c.xmm[0].f[0] = c.xmm[0].f[0] + RF(0x0083EB24);
    c.edx = R32_scr_builtins(esp0 + 8);
    c.eax = R32_scr_builtins(esp0 + 4);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32_scr_builtins(c.eax + c.edx, c.ecx);
}

// the two mover set ups (eax the entity; arguments a0..a3): 0x301240 with the entity's fields for this kind of
// move (ebx a0, esi and eax two of the entity's vectors), then the entity linked again (SV_LinkEntity)
void MoverSetup(X86Context& c, std::initializer_list<uint32_t> offs, uint32_t esi_off, uint32_t eax_off,
                uint32_t ret1, uint32_t ret2) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    W32_scr_builtins(esp0 - 4, c.ebx);
    W32_scr_builtins(esp0 - 8, c.esi);
    c.ebx = R32_scr_builtins(esp0 + 4);
    W32_scr_builtins(esp0 - 12, c.edi);
    c.esp = esp0 - 12;
    c.edi = c.eax;
    const uint32_t* o = offs.begin();  // the six fields, last pushed first
    const uint32_t a1 = R32_scr_builtins(esp0 + 8), a2 = R32_scr_builtins(esp0 + 0x0C), a3 = R32_scr_builtins(esp0 + 0x10);
    c.ecx = a2;
    c.edx = a1;
    c.esi = c.edi + esi_off;
    c.eax = c.edi + eax_off;
    Raw_scr_builtins(0x00301240, {a1, a2, a3, c.edi + o[0], c.edi + o[1], c.edi + o[2], c.edi + o[3], c.edi + o[4], c.edi + o[5]},
        ret1);
    Raw_scr_builtins(0x002D7FE0, {}, ret2);
    c.edi = edi0, c.esi = esi0, c.ebx = ebx0;
    c.esp = esp0;
}

// Mover_SetupRotate (eax the entity; a0..a3)
void Mover_SetupRotate(X86Context& c) {
    MoverSetup(c, {0x300, 0x2F4, 0x388, 0x310, 0x390, 0x3A0}, 0x150, 0x38, 0x003027F0, 0x003027F8);
}

// Mover_SetupMove (eax the entity; a0..a3)
void Mover_SetupMove(X86Context& c) {
    MoverSetup(c, {0x2FC, 0x384, 0x38C, 0x2C0, 0x2D0, 0x2E0}, 0x140, 0x14, 0x003028C0, 0x003028C8);
}
}  // namespace
DECOMP_FUNC(002F5B10) {
    decomp::ScrField_GetEntityNumber(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5C10) {
    decomp::ScrField_SetMilliseconds(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003027A0) {
    decomp::Mover_SetupRotate(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302870) {
    decomp::Mover_SetupMove(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_ent_api.cpp ----
// Game script interface functions for entities by handle (agent 1, round 23), part 2: script entities, turrets
// (+0x24c: arcs, speeds, range, target, flags), flags of entities (+0x10, +0x2a4), launches, view kicks, stances,
// health fractions, centers, attachments, targetnames and the link-to switch, from the table the game's script
// interface fills at 0x302xxx-0x30bxxx.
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

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// Ent_IsScriptEntity (002F9220): eax an entity: true when its classname (+0x260) is one of the three script entity names (0x97a784, 0x97a788, 0x97a78c); else a va message and false
void Ent_IsScriptEntity(X86Context& c) {
    c.eax = R32(c.eax + 0x260u);  // 002F9220 mov eax, [eax+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_002F924E;  // 002F922C jz 0x002F924E
    if (c.eax == R32(0x97A788u)) goto loc_002F924E;  // 002F9234 jz 0x002F924E
    if (c.eax == R32(0x97A78Cu)) goto loc_002F924E;  // 002F923C jz 0x002F924E
    Push(c, 0x831E60u);  // 002F923E push 0x831E60
    CallAt(c, 0x002A93D0, 0x002F9248);  // 002F9243 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002F9248 add esp, 0x04
    SetLow8(c.eax, 0u);  // 002F924B xor al, al
    return Ret(c);  // 002F924D ret
loc_002F924E:
    SetLow8(c.eax, 0x1u);  // 002F924E mov al, 0x01
    return Ret(c);  // 002F9250 ret
}

// Ent_SetF4 (002F9260): an entity handle: its +0x250 record's +0xf4 set to the float argument
void Ent_SetF4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F92A3;  // 002F9270 jnl 0x002F92A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9272 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9279 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F92A3;  // 002F927E jnz 0x002F92A3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9280 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F92A3;  // 002F9289 jz 0x002F92A3
    c.eax = R32(c.eax + 0x250u);  // 002F928B mov eax, [eax+0x250]
    if (c.eax == 0) goto loc_002F92A3;  // 002F9293 jz 0x002F92A3
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9295 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xF4u, c.xmm[0].u[0]);  // 002F929B movss [eax+0xF4], xmm0
loc_002F92A3:
    return Ret(c);  // 002F92A3 ret
}

// Ent_SetFlag20000000 (002F92B0): an entity handle: its +0x2a4 bit 0x20000000 set for a nonzero argument, cleared for zero, and its +0x250 record's word +0xf8 set to the third argument
void Ent_SetFlag20000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F92B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F92B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F92B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9313;  // 002F92C0 jnl 0x002F9313
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F92C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F92C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9313;  // 002F92CE jnz 0x002F9313
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F92D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9313;  // 002F92D9 jz 0x002F9313
    c.ecx = R32(c.esp + 0x8u);  // 002F92DB mov ecx, [esp+0x08]
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x2A4u);  // 002F92E1 mov ecx, [eax+0x2A4]
    if (ua != 0) {  // 002F92E7 jz 0x002F92F1
        c.ecx = c.ecx | 0x20000000u;  // 002F92E9 or ecx, 0x20000000
        goto loc_002F92F7;  // 002F92EF jmp 0x002F92F7
    }
    c.ecx = c.ecx & 0xDFFFFFFFu;  // 002F92F1 and ecx, 0xDFFFFFFF
loc_002F92F7:
    W32(c.eax + 0x2A4u, c.ecx);  // 002F92F7 mov [eax+0x2A4], ecx
    c.eax = R32(c.eax + 0x250u);  // 002F92FD mov eax, [eax+0x250]
    if (c.eax == 0) goto loc_002F9313;  // 002F9305 jz 0x002F9313
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0xCu)));  // 002F9307 mov cx, word ptr [esp+0x0C]
    W16(c.eax + 0xF8u, uint16_t((c.ecx & 0xFFFF)));  // 002F930C mov word ptr [eax+0xF8], cx
loc_002F9313:
    return Ret(c);  // 002F9313 ret
}

// Obj_SetHandleField (002F9660): the object (stack 1): its +0x12a0 set to the +0x244 of the entity whose handle is at stack 3, 0 without one; nothing for no object
void Obj_SetHandleField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 002F9660 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 002F9664 mov ecx, [eax]
    c.eax = c.ecx;  // 002F9666 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9668 and eax, 0xFFF
    c.edx = 0u;  // 002F966D xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F968D;  // 002F9674 jnl 0x002F968D
    Push(c, c.esi);  // 002F9676 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002F9677 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F967E shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 002F9683 pop esi
    if (ua != ub) goto loc_002F968D;  // 002F9684 jnz 0x002F968D
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002F9686 mov edx, [eax*8+0x97A968]
loc_002F968D:
    c.eax = R32(c.esp + 0x4u);  // 002F968D mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002F9693 jz 0x002F96B0
        if (c.edx != 0) {  // 002F9697 jz 0x002F96A6
            c.ecx = R32(c.edx + 0x244u);  // 002F9699 mov ecx, [edx+0x244]
            W32(c.eax + 0x12A0u, c.ecx);  // 002F969F mov [eax+0x12A0], ecx
            return Ret(c);  // 002F96A5 ret
        }
        W32(c.eax + 0x12A0u, 0x0u);  // 002F96A6 mov dword ptr [eax+0x12A0], 0x00
    }
    return Ret(c);  // 002F96B0 ret
}

// GameApi_SetWeaponIndexField (002F96C0): the weapon index of a name (stack 3, Com_HashKeyNoCase, BG_FindWeaponIndexForHash; 0 for no name) stored at stack 1 + stack 2
void GameApi_SetWeaponIndexField(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F96C0 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F96C4 mov eax, [eax]
    if (c.eax == 0) goto loc_002F96F3;  // 002F96C8 jz 0x002F96F3
    c.edx = c.eax + 0x6u;  // 002F96CA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F96F3;  // 002F96CF jz 0x002F96F3
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F96F3;  // 002F96D4 jz 0x002F96F3
    Push(c, c.esi);  // 002F96D6 push esi
    CallAt(c, 0x00292FE0, 0x002F96DC);  // 002F96D7 call 0x00292FE0
    c.esi = c.eax;  // 002F96DC mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F96E3);  // 002F96DE call 0x002ACB00
    c.edx = R32(c.esp + 0xCu);  // 002F96E3 mov edx, [esp+0x0C]
    c.ecx = (c.eax & 0xFF);  // 002F96E7 movzx ecx, al
    c.eax = R32(c.esp + 0x8u);  // 002F96EA mov eax, [esp+0x08]
    c.esi = Pop(c);  // 002F96EE pop esi
    W32(c.eax + c.edx * 1, c.ecx);  // 002F96EF mov [eax+edx*1], ecx
    return Ret(c);  // 002F96F2 ret
loc_002F96F3:
    c.edx = R32(c.esp + 0x8u);  // 002F96F3 mov edx, [esp+0x08]
    SetLow8(c.eax, 0u);  // 002F96F7 xor al, al
    c.ecx = (c.eax & 0xFF);  // 002F96F9 movzx ecx, al
    c.eax = R32(c.esp + 0x4u);  // 002F96FC mov eax, [esp+0x04]
    W32(c.eax + c.edx * 1, c.ecx);  // 002F9700 mov [eax+edx*1], ecx
    return Ret(c);  // 002F9703 ret
}

// Ent_SetFlag80000 (002F99D0): an entity handle: its +0x2a4 bit 0x80000 set
void Ent_SetFlag80000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F99D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F99D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F99D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A05;  // 002F99E0 jnl 0x002F9A05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F99E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F99E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A05;  // 002F99EE jnz 0x002F9A05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F99F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A05;  // 002F99F9 jz 0x002F9A05
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x80000u);  // 002F99FB or dword ptr [eax+0x2A4], 0x80000
loc_002F9A05:
    return Ret(c);  // 002F9A05 ret
}

// Ent_ClearFlag80000 (002F9A10): an entity handle: its +0x2a4 bit 0x80000 cleared
void Ent_ClearFlag80000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A45;  // 002F9A20 jnl 0x002F9A45
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9A22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9A29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A45;  // 002F9A2E jnz 0x002F9A45
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9A30 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A45;  // 002F9A39 jz 0x002F9A45
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFF7FFFFu);  // 002F9A3B and dword ptr [eax+0x2A4], 0xFFF7FFFF
loc_002F9A45:
    return Ret(c);  // 002F9A45 ret
}

// Ent_ClearFlag40000 (002F9A50): an entity handle: its +0x2a4 bit 0x40000 cleared
void Ent_ClearFlag40000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A85;  // 002F9A60 jnl 0x002F9A85
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9A62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9A69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A85;  // 002F9A6E jnz 0x002F9A85
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9A70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A85;  // 002F9A79 jz 0x002F9A85
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFBFFFFu);  // 002F9A7B and dword ptr [eax+0x2A4], 0xFFFBFFFF
loc_002F9A85:
    return Ret(c);  // 002F9A85 ret
}

// Ent_SetFlag40000 (002F9A90): an entity handle: its +0x2a4 bit 0x40000 set
void Ent_SetFlag40000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9AC5;  // 002F9AA0 jnl 0x002F9AC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9AA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9AA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9AC5;  // 002F9AAE jnz 0x002F9AC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9AB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9AC5;  // 002F9AB9 jz 0x002F9AC5
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x40000u);  // 002F9ABB or dword ptr [eax+0x2A4], 0x40000
loc_002F9AC5:
    return Ret(c);  // 002F9AC5 ret
}

// Ent_Launch (002F9B10): an entity handle: its trajectory made type 5 (+0x14) from level time (+0x18) with the vector argument as its delta (+0x2c..+0x34), +0x294 set
void Ent_Launch(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9B10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9B14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9B16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9B67;  // 002F9B20 jnl 0x002F9B67
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9B22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9B29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9B67;  // 002F9B2E jnz 0x002F9B67
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9B30 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9B67;  // 002F9B39 jz 0x002F9B67
    W32(c.eax + 0x14u, 0x5u);  // 002F9B3B mov dword ptr [eax+0x14], 0x05
    c.ecx = R32(0x98540Cu);  // 002F9B42 mov ecx, [0x0098540C]
    W32(c.eax + 0x18u, c.ecx);  // 002F9B48 mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F9B4B mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 002F9B4F mov edx, [ecx]
    W32(c.eax + 0x2Cu, c.edx);  // 002F9B51 mov [eax+0x2C], edx
    c.edx = R32(c.ecx + 0x4u);  // 002F9B54 mov edx, [ecx+0x04]
    W32(c.eax + 0x30u, c.edx);  // 002F9B57 mov [eax+0x30], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002F9B5A mov ecx, [ecx+0x08]
    W32(c.eax + 0x34u, c.ecx);  // 002F9B5D mov [eax+0x34], ecx
    W8(c.eax + 0x294u, uint8_t(0x1u));  // 002F9B60 mov byte ptr [eax+0x294], 0x01
loc_002F9B67:
    return Ret(c);  // 002F9B67 ret
}

// Ent_ClearFlag8000 (002F9B70): an entity handle: its +0x10 bit 0x8000 cleared
void Ent_ClearFlag8000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9B70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9B74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9B76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9BA2;  // 002F9B80 jnl 0x002F9BA2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9B82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9B89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9BA2;  // 002F9B8E jnz 0x002F9BA2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9B90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9BA2;  // 002F9B99 jz 0x002F9BA2
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) & 0xFFFF7FFFu);  // 002F9B9B and dword ptr [eax+0x10], 0xFFFF7FFF
loc_002F9BA2:
    return Ret(c);  // 002F9BA2 ret
}

// Ent_SetFlag8000 (002F9BB0): an entity handle: its +0x10 bit 0x8000 set
void Ent_SetFlag8000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9BB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9BB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9BB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9BE2;  // 002F9BC0 jnl 0x002F9BE2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9BC2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9BC9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9BE2;  // 002F9BCE jnz 0x002F9BE2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9BD0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9BE2;  // 002F9BD9 jz 0x002F9BE2
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x8000u);  // 002F9BDB or dword ptr [eax+0x10], 0x8000
loc_002F9BE2:
    return Ret(c);  // 002F9BE2 ret
}

// Ent_SetTargetEnt (002F9E20): an entity handle: its +0x28c set to the argument; a turret's (classname 0x97a81c) byte +5 set to 0xff, else its actor's +0x1380 word to 0xffff
void Ent_SetTargetEnt(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9E77;  // 002F9E30 jnl 0x002F9E77
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9E32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9E39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9E77;  // 002F9E3E jnz 0x002F9E77
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9E40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9E77;  // 002F9E49 jz 0x002F9E77
    c.ecx = R32(c.esp + 0x8u);  // 002F9E4B mov ecx, [esp+0x08]
    c.edx = R32(c.eax + 0x260u);  // 002F9E4F mov edx, [eax+0x260]
    W32(c.eax + 0x28Cu, c.ecx);  // 002F9E55 mov [eax+0x28C], ecx
    if (c.edx == R32(0x97A81Cu)) {  // 002F9E61 jnz 0x002F9E68
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 002F9E63 mov byte ptr [eax+0x05], 0xFF
        return Ret(c);  // 002F9E67 ret
    }
    c.eax = R32(c.eax + 0x240u);  // 002F9E68 mov eax, [eax+0x240]
    W16(c.eax + 0x1380u, uint16_t(0xFFFFu));  // 002F9E6E mov word ptr [eax+0x1380], 0xFFFF
loc_002F9E77:
    return Ret(c);  // 002F9E77 ret
}

// Ent_ClearTargetIf (002F9E80): an entity handle and a word pointer: when the word is set, a turret's byte +5 set to 0xff, else its actor's +0x1380 word to 0xffff (nothing for a non-turret without an actor)
void Ent_ClearTargetIf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9E80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9E84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9E86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9EE9;  // 002F9E90 jnl 0x002F9EE9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9E92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9E99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9EE9;  // 002F9E9E jnz 0x002F9EE9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9EA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9EE9;  // 002F9EA9 jz 0x002F9EE9
    c.ecx = R32(c.eax + 0x260u);  // 002F9EAB mov ecx, [eax+0x260]
    c.edx = R32(0x97A81Cu);  // 002F9EB1 mov edx, [0x0097A81C]
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 002F9EB9 push esi
    if (ua != ub) {  // 002F9EBA jz 0x002F9EC6
        c.esi = R32(c.eax + 0x240u);  // 002F9EBC mov esi, [eax+0x240]
        if (c.esi == 0) goto loc_002F9EE8;  // 002F9EC4 jz 0x002F9EE8
    }
    c.esi = R32(c.esp + 0xCu);  // 002F9EC6 mov esi, [esp+0x0C]
    if (R32(c.esi) == 0x0u) goto loc_002F9EE8;  // 002F9ECD jz 0x002F9EE8
    if (c.ecx == c.edx) {  // 002F9ED1 jnz 0x002F9ED9
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 002F9ED3 mov byte ptr [eax+0x05], 0xFF
        c.esi = Pop(c);  // 002F9ED7 pop esi
        return Ret(c);  // 002F9ED8 ret
    }
    c.eax = R32(c.eax + 0x240u);  // 002F9ED9 mov eax, [eax+0x240]
    W16(c.eax + 0x1380u, uint16_t(0xFFFFu));  // 002F9EDF mov word ptr [eax+0x1380], 0xFFFF
loc_002F9EE8:
    c.esi = Pop(c);  // 002F9EE8 pop esi
loc_002F9EE9:
    return Ret(c);  // 002F9EE9 ret
}

// Ent_GetOwnerHandle (002FA4C0): an entity handle: its owner handle +0x1a0, 0 without the entity
void Ent_GetOwnerHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA4C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA4C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA4C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4EB;  // 002FA4D0 jnl 0x002FA4EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA4D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA4D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA4EB;  // 002FA4DE jnz 0x002FA4EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA4E0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FA4EE;  // 002FA4E9 jnz 0x002FA4EE
loc_002FA4EB:
    c.eax = 0u;  // 002FA4EB xor eax, eax
    return Ret(c);  // 002FA4ED ret
loc_002FA4EE:
    c.eax = R32(c.eax + 0x1A0u);  // 002FA4EE mov eax, [eax+0x1A0]
    return Ret(c);  // 002FA4F4 ret
}

// Ent_ClearFlag400 (002FA770): an entity handle: its +0x2a4 bit 0x400 cleared
void Ent_ClearFlag400(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA770 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA774 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA776 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA7A5;  // 002FA780 jnl 0x002FA7A5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA782 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA789 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA7A5;  // 002FA78E jnz 0x002FA7A5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA790 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA7A5;  // 002FA799 jz 0x002FA7A5
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFBFFu);  // 002FA79B and dword ptr [eax+0x2A4], 0xFFFFFBFF
loc_002FA7A5:
    return Ret(c);  // 002FA7A5 ret
}

// Ent_SetInList (002FA7B0): an entity handle and a word: G_SetEntityInList960070 (0x2b7500, jumped to) with ecx the entity and dl the word != 0
void Ent_SetInList(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA7B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA7B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA7B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA7EB;  // 002FA7C0 jnl 0x002FA7EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA7C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA7C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA7EB;  // 002FA7CE jnz 0x002FA7EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA7D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA7EB;  // 002FA7D9 jz 0x002FA7EB
    c.ecx = R32(c.esp + 0x8u);  // 002FA7DB mov ecx, [esp+0x08]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 002FA7E1 setnz dl
    c.ecx = c.eax;  // 002FA7E4 mov ecx, eax
    return Jump(c, 0x002B7500);  // 002FA7E6 jmp 0x002B7500
loc_002FA7EB:
    return Ret(c);  // 002FA7EB ret
}

// Ent_Set29C (002FA7F0): an entity handle: its +0x29c set to the byte argument
void Ent_Set29C(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA7F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA7F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA7F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA826;  // 002FA800 jnl 0x002FA826
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA802 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA809 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA826;  // 002FA80E jnz 0x002FA826
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA810 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA826;  // 002FA819 jz 0x002FA826
    c.ecx = uint32_t(R8(c.esp + 0x8u));  // 002FA81B movzx ecx, byte ptr [esp+0x08]
    W32(c.eax + 0x29Cu, c.ecx);  // 002FA820 mov [eax+0x29C], ecx
loc_002FA826:
    return Ret(c);  // 002FA826 ret
}

// Ent_GetHealthFraction (002FA960): an entity handle: on the x87 stack a player's +0x350 over its client's +0x580 when both set, and the health +0x350 over +0x354 when set; 0 without the entity
void Ent_GetHealthFraction(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FA960 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA964 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA966 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA9C7;  // 002FA970 jnl 0x002FA9C7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA972 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA979 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA9C7;  // 002FA97E jnz 0x002FA9C7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA980 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA9C7;  // 002FA989 jz 0x002FA9C7
    c.edx = R32(c.eax + 0x23Cu);  // 002FA98B mov edx, [eax+0x23C]
    if (c.edx == 0) goto loc_002FA9AE;  // 002FA993 jz 0x002FA9AE
    c.ecx = R32(c.eax + 0x350u);  // 002FA995 mov ecx, [eax+0x350]
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 002FA99D mov [esp+0x04], ecx
    if (ua == 0) goto loc_002FA9AE;  // 002FA9A1 jz 0x002FA9AE
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FA9A3 fild [esp+0x04]
    { uint32_t ea = (uint32_t)(c.edx + 0x580u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002FA9A7 fidiv [edx+0x580]
    return Ret(c);  // 002FA9AD ret
loc_002FA9AE:
    c.ecx = R32(c.eax + 0x354u);  // 002FA9AE mov ecx, [eax+0x354]
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 002FA9B6 mov [esp+0x04], ecx
    if (ua == 0) goto loc_002FA9C7;  // 002FA9BA jz 0x002FA9C7
    { uint32_t ea = (uint32_t)(c.eax + 0x350u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FA9BC fild [eax+0x350]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002FA9C2 fidiv [esp+0x04]
    return Ret(c);  // 002FA9C6 ret
loc_002FA9C7:
    x87_push(c, double(F(0x83EAFCu)));  // 002FA9C7 fld [0x0083EAFC]
    return Ret(c);  // 002FA9CD ret
}

// Ent_IsActiveSpawner (002FA9D0): an entity handle: true when its classname is one of two (0x97a6e0, 0x97a6dc) and its +0x3b4 is set
void Ent_IsActiveSpawner(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA9D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA9D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA9D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAA1E;  // 002FA9E0 jnl 0x002FAA1E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA9E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA9E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAA1E;  // 002FA9EE jnz 0x002FAA1E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA9F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAA1E;  // 002FA9F9 jz 0x002FAA1E
    c.ecx = R32(c.eax + 0x260u);  // 002FA9FB mov ecx, [eax+0x260]
    if (c.ecx != R32(0x97A6E0u)) {  // 002FAA07 jz 0x002FAA11
        if (c.ecx != R32(0x97A6DCu)) goto loc_002FAA1E;  // 002FAA0F jnz 0x002FAA1E
    }
    c.ecx = R32(c.eax + 0x3B4u);  // 002FAA11 mov ecx, [eax+0x3B4]
    if (c.ecx == 0) goto loc_002FAA1E;  // 002FAA19 jz 0x002FAA1E
    SetLow8(c.eax, 0x1u);  // 002FAA1B mov al, 0x01
    return Ret(c);  // 002FAA1D ret
loc_002FAA1E:
    SetLow8(c.eax, 0u);  // 002FAA1E xor al, al
    return Ret(c);  // 002FAA20 ret
}

// Ent_GetCenter (002FAA30): an entity handle: into the out vector its brush model's (+0xdc) center, (mins + maxs) * 0.5, or its origin (+0x140)
void Ent_GetCenter(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAA30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAA34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAA36 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 002FAA3B sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAB0B;  // 002FAA43 jnl 0x002FAB0B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAA49 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAA50 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAB0B;  // 002FAA55 jnz 0x002FAB0B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAA5B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAB0B;  // 002FAA64 jz 0x002FAB0B
    c.ecx = R32(c.eax + 0xDCu);  // 002FAA6A mov ecx, [eax+0xDC]
    if (c.ecx != 0) {  // 002FAA72 jz 0x002FAACB
        LoadSS(c, 3, R32(0x83EB24u));  // 002FAA74 movss xmm3, dword ptr [0x0083EB24]
        LoadSS(c, 0, R32(c.eax + 0x110u));  // 002FAA7C movss xmm0, dword ptr [eax+0x110]
        LoadSS(c, 1, R32(c.eax + 0x114u));  // 002FAA84 movss xmm1, dword ptr [eax+0x114]
        LoadSS(c, 2, R32(c.eax + 0x118u));  // 002FAA8C movss xmm2, dword ptr [eax+0x118]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x100u);  // 002FAA94 addss xmm0, [eax+0x100]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x104u);  // 002FAA9C addss xmm1, [eax+0x104]
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x108u);  // 002FAAA4 addss xmm2, [eax+0x108]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002FAAAC mulss xmm0, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002FAAB0 mulss xmm1, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002FAAB4 mulss xmm2, xmm3
        W32(c.esp, c.xmm[0].u[0]);  // 002FAAB8 movss [esp], xmm0
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FAABD movss [esp+0x04], xmm1
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002FAAC3 movss [esp+0x08], xmm2
        goto loc_002FAAF4;  // 002FAAC9 jmp 0x002FAAF4
    }
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002FAACB movss xmm0, dword ptr [eax+0x140]
    W32(c.esp, c.xmm[0].u[0]);  // 002FAAD3 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 002FAAD8 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FAAE0 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 002FAAE6 movss xmm0, dword ptr [eax+0x148]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FAAEE movss [esp+0x08], xmm0
loc_002FAAF4:
    c.ecx = R32(c.esp);  // 002FAAF4 mov ecx, [esp]
    c.eax = R32(c.esp + 0x14u);  // 002FAAF7 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x4u);  // 002FAAFB mov edx, [esp+0x04]
    W32(c.eax, c.ecx);  // 002FAAFF mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002FAB01 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 002FAB05 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 002FAB08 mov [eax+0x08], ecx
loc_002FAB0B:
    c.esp = c.esp + 0xCu;  // 002FAB0B add esp, 0x0C
    return Ret(c);  // 002FAB0E ret
}

// Ent_EnableLinkTo (002FAB10): an entity handle: link-to enabled (+0x2a4 bit 0x8000, +0x328 level time, +0x32c 0x1c); for a type 0 entity not yet linked whose classname is not trigger_multiple, a message formatted into a local buffer first
void Ent_EnableLinkTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAB10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAB14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAB16 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 002FAB1B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FABE6;  // 002FAB26 jnl 0x002FABE6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAB2C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAB33 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FABE6;  // 002FAB38 jnz 0x002FABE6
    Push(c, c.esi);  // 002FAB3E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FAB3F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FABE5;  // 002FAB48 jz 0x002FABE5
    if (uint32_t(R8(c.esi)) != 0x0u) goto loc_002FAB94;  // 002FAB51 jnz 0x002FAB94
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x294u)));  // 002FAB53 mov al, byte ptr [esi+0x294]
    if ((c.eax & 0xFF) != 0) goto loc_002FAB94;  // 002FAB5B jnz 0x002FAB94
    c.eax = R32(c.esi + 0x328u);  // 002FAB5D mov eax, [esi+0x328]
    if (c.eax == 0) {  // 002FAB65 jnz 0x002FAB71
        c.eax = R32(c.esi + 0x32Cu);  // 002FAB67 mov eax, [esi+0x32C]
        if (c.eax == 0) goto loc_002FABBE;  // 002FAB6F jz 0x002FABBE
    }
    c.eax = R32(c.esi + 0x25Cu);  // 002FAB71 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 002FAB79 jz 0x002FAB80
        c.eax = c.eax + 0x6u;  // 002FAB7B add eax, 0x06
        goto loc_002FAB82;  // 002FAB7E jmp 0x002FAB82
    }
    c.eax = 0u;  // 002FAB80 xor eax, eax
loc_002FAB82:
    Push(c, 0x832270u);  // 002FAB82 push 0x832270
    Push(c, c.eax);  // 002FAB87 push eax
    CallAt(c, 0x001F1443, 0x002FAB8D);  // 002FAB88 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FAB8D add esp, 0x08
    if (c.eax == 0) goto loc_002FABBE;  // 002FAB92 jz 0x002FABBE
loc_002FAB94:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002FAB94 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 002FAB98 jnb 0x002FABA6
        c.eax = (c.eax & 0xFF);  // 002FAB9A movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 002FAB9D mov eax, [eax*4+0x8D5090]
        goto loc_002FABAB;  // 002FABA4 jmp 0x002FABAB
    }
    c.eax = 0x832838u;  // 002FABA6 mov eax, 0x832838
loc_002FABAB:
    Push(c, c.eax);  // 002FABAB push eax
    c.ecx = c.esp + 0x8u;  // 002FABAC lea ecx, [esp+0x08]
    Push(c, 0x832248u);  // 002FABB0 push 0x832248
    Push(c, c.ecx);  // 002FABB5 push ecx
    CallAt(c, 0x001EE901, 0x002FABBB);  // 002FABB6 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002FABBB add esp, 0x0C
loc_002FABBE:
    c.eax = R32(c.esi + 0x2A4u);  // 002FABBE mov eax, [esi+0x2A4]
    c.edx = R32(0x98540Cu);  // 002FABC4 mov edx, [0x0098540C]
    c.eax = c.eax | 0x8000u;  // 002FABCA or eax, 0x8000
    W32(c.esi + 0x328u, c.edx);  // 002FABCF mov [esi+0x328], edx
    W32(c.esi + 0x32Cu, 0x1Cu);  // 002FABD5 mov dword ptr [esi+0x32C], 0x1C
    W32(c.esi + 0x2A4u, c.eax);  // 002FABDF mov [esi+0x2A4], eax
loc_002FABE5:
    c.esi = Pop(c);  // 002FABE5 pop esi
loc_002FABE6:
    c.esp = c.esp + 0x100u;  // 002FABE6 add esp, 0x100
    return Ret(c);  // 002FABEC ret
}

// Ent_GetAttachTag (002FAC80): an entity handle and an index: the attachment's tag (+0x3dc + index * 8) into the out string (0x11d600)
void Ent_GetAttachTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAC80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAC84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAC86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FACC0;  // 002FAC90 jnl 0x002FACC0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAC92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAC99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FACC0;  // 002FAC9E jnz 0x002FACC0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FACA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FACC0;  // 002FACA9 jz 0x002FACC0
    c.ecx = R32(c.esp + 0xCu);  // 002FACAB mov ecx, [esp+0x0C]
    c.edx = c.eax + c.ecx * 8 + 0x3DCu;  // 002FACAF lea edx, [eax+ecx*8+0x3DC]
    c.ecx = R32(c.esp + 0x8u);  // 002FACB6 mov ecx, [esp+0x08]
    Push(c, c.edx);  // 002FACBA push edx
    CallAt(c, 0x0011D600, 0x002FACC0);  // 002FACBB call 0x0011D600
loc_002FACC0:
    return Ret(c);  // 002FACC0 ret
}

// Ent_GetAttachModel (002FACD0): an entity handle and an index: the name (+0x48) of the attachment's model (+0x3d8 + index * 8) into the out string
void Ent_GetAttachModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FACD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FACD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FACD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAD13;  // 002FACE0 jnl 0x002FAD13
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FACE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FACE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAD13;  // 002FACEE jnz 0x002FAD13
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FACF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAD13;  // 002FACF9 jz 0x002FAD13
    c.ecx = R32(c.esp + 0xCu);  // 002FACFB mov ecx, [esp+0x0C]
    c.edx = R32(c.eax + c.ecx * 8 + 0x3D8u);  // 002FACFF mov edx, [eax+ecx*8+0x3D8]
    c.eax = R32(c.edx + 0x48u);  // 002FAD06 mov eax, [edx+0x48]
    c.ecx = R32(c.esp + 0x8u);  // 002FAD09 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FAD0D push eax
    CallAt(c, 0x0011DD20, 0x002FAD13);  // 002FAD0E call 0x0011DD20
loc_002FAD13:
    return Ret(c);  // 002FAD13 ret
}

// Ent_IsPlayer (002FADF0): an entity handle: 1 when it has a client (+0x23c), else 0
void Ent_IsPlayer(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FADF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FADF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FADF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAE2B;  // 002FAE00 jnl 0x002FAE2B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAE02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAE09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAE2B;  // 002FAE0E jnz 0x002FAE2B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAE10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAE2B;  // 002FAE19 jz 0x002FAE2B
    c.ecx = R32(c.eax + 0x23Cu);  // 002FAE1B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002FAE2B;  // 002FAE23 jz 0x002FAE2B
    c.eax = 0x1u;  // 002FAE25 mov eax, 0x01
    return Ret(c);  // 002FAE2A ret
loc_002FAE2B:
    c.eax = 0u;  // 002FAE2B xor eax, eax
    return Ret(c);  // 002FAE2D ret
}

// Ent_HandleOfNumber (002FAFB0): an entity number (below 0x540, read as a handle of serial 0): its handle (+0x224), 0 for a number out of range, a slot whose serial is not 0 or a free slot
void Ent_HandleOfNumber(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAFB0 mov ecx, [esp+0x04]
    if (c.ecx >= 0x540u) goto loc_002FAFE3;  // 002FAFBA jnb 0x002FAFE3
    c.eax = c.ecx;  // 002FAFBC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAFBE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAFE3;  // 002FAFC8 jnl 0x002FAFE3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAFCA mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAFD1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAFE3;  // 002FAFD6 jnz 0x002FAFE3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAFD8 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FAFE6;  // 002FAFE1 jnz 0x002FAFE6
loc_002FAFE3:
    c.eax = 0u;  // 002FAFE3 xor eax, eax
    return Ret(c);  // 002FAFE5 ret
loc_002FAFE6:
    c.eax = R32(c.eax + 0x224u);  // 002FAFE6 mov eax, [eax+0x224]
    return Ret(c);  // 002FAFEC ret
}

// Ent_SetTargetname (002FB0A0): an entity and a script string: its targetname +0x26c set (0x11d600) and its hash +0x270 (Com_HashKeyNoCase; of an empty name without one)
void Ent_SetTargetname(X86Context& c) {
    Push(c, c.esi);  // 002FB0A0 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB0A1 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB0A5 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB0A6 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB0AA push esi
    c.ecx = c.edi + 0x26Cu;  // 002FB0AB lea ecx, [edi+0x26C]
    CallAt(c, 0x0011D600, 0x002FB0B6);  // 002FB0B1 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB0B6 mov eax, [esi]
    if (c.eax != 0) {  // 002FB0BA jz 0x002FB0CD
        c.edx = c.eax + 0x6u;  // 002FB0BC lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB0C4);  // 002FB0BF call 0x00292FE0
        W32(c.edi + 0x270u, c.eax);  // 002FB0C4 mov [edi+0x270], eax
        c.edi = Pop(c);  // 002FB0CA pop edi
        c.esi = Pop(c);  // 002FB0CB pop esi
        return Ret(c);  // 002FB0CC ret
    }
    c.edx = 0u;  // 002FB0CD xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB0D4);  // 002FB0CF call 0x00292FE0
    W32(c.edi + 0x270u, c.eax);  // 002FB0D4 mov [edi+0x270], eax
    c.edi = Pop(c);  // 002FB0DA pop edi
    c.esi = Pop(c);  // 002FB0DB pop esi
    return Ret(c);  // 002FB0DC ret
}

// Ent_GetTeamString (002FB2B0): an entity handle; ecx the out string: for no handle the string 0x984cb0 (0x11d600); else one of two strings (0x984cb4, 0x984cb8) by the entity's +0x2a4 bit 0x4000
void Ent_GetTeamString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002FB2B0 mov edx, [esp+0x04]
    if (c.edx == 0) {  // 002FB2B6 jnz 0x002FB2C3
        Push(c, 0x984CB0u);  // 002FB2B8 push 0x984CB0
        CallAt(c, 0x0011D600, 0x002FB2C2);  // 002FB2BD call 0x0011D600
        return Ret(c);  // 002FB2C2 ret
    }
    c.eax = c.edx;  // 002FB2C3 mov eax, edx
    Push(c, c.esi);  // 002FB2C5 push esi
    c.eax = c.eax & 0xFFFu;  // 002FB2C6 and eax, 0xFFF
    c.esi = 0u;  // 002FB2CB xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FB2EB;  // 002FB2D2 jnl 0x002FB2EB
    Push(c, c.edi);  // 002FB2D4 push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002FB2D5 mov edi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002FB2DC shr edx, 0x0C
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 002FB2E1 pop edi
    if (ua != ub) goto loc_002FB2EB;  // 002FB2E2 jnz 0x002FB2EB
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FB2E4 mov esi, [eax*8+0x97A968]
loc_002FB2EB:
    c.eax = R32(c.esi + 0x2A4u);  // 002FB2EB mov eax, [esi+0x2A4]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x40u;
    c.esi = Pop(c);  // 002FB2F4 pop esi
    c.eax = 0x984CB4u;  // 002FB2F5 mov eax, 0x984CB4
    if ((ua & ub) == 0) {  // 002FB2FA jnz 0x002FB301
        c.eax = 0x984CB8u;  // 002FB2FC mov eax, 0x984CB8
    }
    Push(c, c.eax);  // 002FB301 push eax
    CallAt(c, 0x0011D600, 0x002FB307);  // 002FB302 call 0x0011D600
    return Ret(c);  // 002FB307 ret
}
}  // namespace

DECOMP_FUNC(002F9220) { decomp::Ent_IsScriptEntity(ctx); }
DECOMP_FUNC(002F9260) { decomp::Ent_SetF4(ctx); }
DECOMP_FUNC(002F92B0) { decomp::Ent_SetFlag20000000(ctx); }
DECOMP_FUNC(002F9660) { decomp::Obj_SetHandleField(ctx); }
DECOMP_FUNC(002F96C0) { decomp::GameApi_SetWeaponIndexField(ctx); }
DECOMP_FUNC(002F99D0) { decomp::Ent_SetFlag80000(ctx); }
DECOMP_FUNC(002F9A10) { decomp::Ent_ClearFlag80000(ctx); }
DECOMP_FUNC(002F9A50) { decomp::Ent_ClearFlag40000(ctx); }
DECOMP_FUNC(002F9A90) { decomp::Ent_SetFlag40000(ctx); }
DECOMP_FUNC(002F9B10) { decomp::Ent_Launch(ctx); }
DECOMP_FUNC(002F9B70) { decomp::Ent_ClearFlag8000(ctx); }
DECOMP_FUNC(002F9BB0) { decomp::Ent_SetFlag8000(ctx); }
DECOMP_FUNC(002F9E20) { decomp::Ent_SetTargetEnt(ctx); }
DECOMP_FUNC(002F9E80) { decomp::Ent_ClearTargetIf(ctx); }
DECOMP_FUNC(002FA4C0) { decomp::Ent_GetOwnerHandle(ctx); }
DECOMP_FUNC(002FA770) { decomp::Ent_ClearFlag400(ctx); }
DECOMP_FUNC(002FA7B0) { decomp::Ent_SetInList(ctx); }
DECOMP_FUNC(002FA7F0) { decomp::Ent_Set29C(ctx); }
DECOMP_FUNC(002FA960) { decomp::Ent_GetHealthFraction(ctx); }
DECOMP_FUNC(002FA9D0) { decomp::Ent_IsActiveSpawner(ctx); }
DECOMP_FUNC(002FAA30) { decomp::Ent_GetCenter(ctx); }
DECOMP_FUNC(002FAB10) { decomp::Ent_EnableLinkTo(ctx); }
DECOMP_FUNC(002FAC80) { decomp::Ent_GetAttachTag(ctx); }
DECOMP_FUNC(002FACD0) { decomp::Ent_GetAttachModel(ctx); }
DECOMP_FUNC(002FADF0) { decomp::Ent_IsPlayer(ctx); }
DECOMP_FUNC(002FAFB0) { decomp::Ent_HandleOfNumber(ctx); }
DECOMP_FUNC(002FB0A0) { decomp::Ent_SetTargetname(ctx); }
DECOMP_FUNC(002FB2B0) { decomp::Ent_GetTeamString(ctx); }

// ---- from scr_entity.cpp ----
// Script helpers around entities and their names: an entity's hashed name set, an entity's lazily made objects (by
// its handle), the level's "loaded_" notify, a weapon's model name hash, a name looked up in the level's name map,
// a cvar's text read into a script string.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, calls are made at
// the game's stack depth, and argument slots the game reuses are written as the game writes them.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike)
uint32_t Raw_scr_entity(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_entity(uint32_t a) { return kernel::R32(a); }
void W32_scr_entity(uint32_t a, uint32_t v) { kernel::W32(a, v); }

constexpr uint32_t kHashKeyNoCase = 0x00292FE0;  // Com_HashKeyNoCase (edx the text)
constexpr uint32_t kEntityGen = 0x0097A96C;      // the entity handles' generations (8 bytes apart)
constexpr uint32_t kEntityPtr = 0x0097A968;      // the entities (8 bytes apart)
constexpr uint32_t kGameImport = 0x0095F49C;     // the game's import table

// an entity handle (generation << 12 | index) resolved the game's way: ecx and edx as it leaves them, eax the index;
// the entity, or 0
uint32_t Resolve(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32_scr_entity(c.eax * 8 + kEntityGen);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    return R32_scr_entity(c.eax * 8 + kEntityPtr);
}
}  // namespace

// G_SetEntityHashedName (entity, unused, name string): the entity's name string (+0x284) assigned and its case-folded
// hash kept (+0x288)
void G_SetEntityHashedName(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esi = R32_scr_entity(esp0 + 0xC);
    c.edi = R32_scr_entity(esp0 + 4);
    c.esp = esp0 - 8;
    c.ecx = c.edi + 0x284;
    Raw_scr_entity(0x0011D600, {c.esi});  // ScriptString_Assign (ecx the string; ret 4)
    c.eax = R32_scr_entity(c.esi);
    c.edx = c.eax != 0 ? c.eax + 6 : 0;
    Raw_scr_entity(kHashKeyNoCase, {});
    W32_scr_entity(c.edi + 0x288, c.eax);
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// G_EntityGetScriptObject (handle): the entity's object at +0x428, made on first use by the game import's +0x804
// (with two zeros) when there is one; 0 for a stale handle
void G_EntityGetScriptObject(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.esp = esp0 - 4;
    c.esi = Resolve(c, R32_scr_entity(esp0 + 4));
    if (c.esi == 0) {
        c.eax = 0;
    } else {
        c.eax = R32_scr_entity(c.esi + 0x428);
        if (c.eax == 0) {
            c.eax = R32_scr_entity(R32_scr_entity(kGameImport) + 0x804);
            if (c.eax != 0) {
                Raw_scr_entity(c.eax, {0, 0});
                W32_scr_entity(c.esi + 0x428, c.eax);
            }
        }
        c.eax = R32_scr_entity(c.esi + 0x428);
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}

// G_EntityCallPathObject (handle, a, b): the entity's object at +0x234, made on first use (0x3c bytes from the small
// heap at 0x95f568, built by 0x2adfe0), called by 0x2b6ea0 with a and b; al 0 for a stale handle
void G_EntityCallPathObject(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.esp = esp0 - 4;
    c.esi = Resolve(c, R32_scr_entity(esp0 + 4));
    if (c.esi == 0) {
        c.eax &= 0xFFFFFF00u;
    } else {
        c.eax = R32_scr_entity(c.esi + 0x234);
        if (c.eax == 0) {
            c.ecx = R32_scr_entity(0x0095F568);
            Raw_scr_entity(0x00044850, {0x3C, 0});  // SmallHeap_Alloc (ecx the heap; ret 8)
            if (c.eax != 0) Raw_scr_entity(0x002ADFE0, {});  // its constructor (eax the object)
            else c.eax = 0;
            W32_scr_entity(c.esi + 0x234, c.eax);
        }
        c.eax = R32_scr_entity(esp0 + 0xC);
        c.ecx = R32_scr_entity(esp0 + 8);
        const uint32_t b = c.eax;
        c.eax = R32_scr_entity(c.esi + 0x234);
        Raw_scr_entity(0x002B6EA0, {c.ecx, b});  // (eax the object; a, b; ret 8)
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}
}  // namespace

// entity, unused, name string on the stack (cdecl)
DECOMP_FUNC(002FB020) { decomp::G_SetEntityHashedName(ctx); }
// the handle on the stack (cdecl)
DECOMP_FUNC(002FB230) { decomp::G_EntityGetScriptObject(ctx); }
// the handle and two values on the stack (cdecl)
DECOMP_FUNC(002FDB70) { decomp::G_EntityCallPathObject(ctx); }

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
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// HudElem_ClearTimers (002F5160): eax the hud element: its timing fields +0x30..+0x48, +0x5c, +0x60, +0x64 (0.0), +0x68 zeroed
void HudElem_ClearTimers(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002F5160 xorps xmm0, xmm0
    c.ecx = 0u;  // 002F5163 xor ecx, ecx
    W32(c.eax + 0x30u, c.ecx);  // 002F5165 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 002F5168 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 002F516B mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 002F516E mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 002F5171 mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 002F5174 mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 002F5177 mov [eax+0x48], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 002F517A mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 002F517D mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 002F5180 movss [eax+0x64], xmm0
    W32(c.eax + 0x68u, c.ecx);  // 002F5185 mov [eax+0x68], ecx
    return Ret(c);  // 002F5188 ret
}

// AnimTreeList_IndexOf (002F5810): eax an entry: its index in the array at [[0x95f524]+4]+4 (0x18-byte entries)
void AnimTreeList_IndexOf(X86Context& c) {
    c.ecx = R32(0x95F524u);  // 002F5810 mov ecx, [0x0095F524]
    c.ecx = R32(c.ecx + 0x4u);  // 002F5816 mov ecx, [ecx+0x04]
    c.eax = c.eax - R32(c.ecx + 0x4u);  // 002F5819 sub eax, [ecx+0x04]
    c.ecx = c.eax;  // 002F581C mov ecx, eax
    c.eax = 0x2AAAAAABu;  // 002F581E mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F5823 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 002F5825 sar edx, 0x01
    c.eax = c.edx;  // 002F5827 mov eax, edx
    c.eax = c.eax >> 31u;  // 002F5829 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002F582C add eax, edx
    return Ret(c);  // 002F582E ret
}

// Obj_SetAngleLimit (002F5AD0): an object's +0x24 set to |angle| (stack 3), at most 180 (0x83eb60)
void Obj_SetAngleLimit(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0xCu);  // 002F5AD0 mov eax, [esp+0x0C]
    x87_push(c, double(F(c.eax)));  // 002F5AD4 fld [eax]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F5AD6 fabs
    FstpF(c, c.esp + 0xCu);  // 002F5AD8 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB60u)));  // 002F5ADC fld [0x0083EB60]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5AE2 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002F5AE6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002F5AE8 fstp st0
    if (da > db) {  // 002F5AEA jbe 0x002F5AFE
        c.ecx = R32(c.esp + 0x4u);  // 002F5AEC mov ecx, [esp+0x04]
        LoadSS(c, 0, R32(0x83EB60u));  // 002F5AF0 movss xmm0, dword ptr [0x0083EB60]
        W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 002F5AF8 movss [ecx+0x24], xmm0
        return Ret(c);  // 002F5AFD ret
    }
    c.edx = R32(c.esp + 0x4u);  // 002F5AFE mov edx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F5B02 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 002F5B08 movss [edx+0x24], xmm0
    return Ret(c);  // 002F5B0D ret
}

// GameApi_GetOwnerHandle (002F5B80): the handle (+0x224) of the entity behind an object's +4 into an out word (stack 3); 0 without one; nothing for no object
void GameApi_GetOwnerHandle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5B80 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002F5B86 jz 0x002F5BA8
        c.eax = R32(c.eax + 0x4u);  // 002F5B88 mov eax, [eax+0x04]
        if (c.eax != 0) {  // 002F5B8D jz 0x002F5B9E
            c.eax = R32(c.eax);  // 002F5B8F mov eax, [eax]
            c.ecx = R32(c.eax + 0x224u);  // 002F5B91 mov ecx, [eax+0x224]
            c.edx = R32(c.esp + 0xCu);  // 002F5B97 mov edx, [esp+0x0C]
            W32(c.edx, c.ecx);  // 002F5B9B mov [edx], ecx
            return Ret(c);  // 002F5B9D ret
        }
        c.eax = R32(c.esp + 0xCu);  // 002F5B9E mov eax, [esp+0x0C]
        W32(c.eax, 0x0u);  // 002F5BA2 mov dword ptr [eax], 0x00
    }
    return Ret(c);  // 002F5BA8 ret
}

// HudElem_MoveOverTime (002F5E60): a hud element (index at arg0) moved over a time (stack 2, seconds; va messages when <= 0 or > 60): its x, y (+4, +8) kept at +0x4c, +0x50, level time at +0x54, the time in ms at +0x58
void HudElem_MoveOverTime(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5E60 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5E64 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5E67 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5E6D push esi
    c.esi = R32(c.eax);  // 002F5E6E mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5E70 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5E73 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5E7C jb 0x002F5E8F
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5E7E fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5E82 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5E85 fstp [esp]
        Push(c, 0x832370u);  // 002F5E88 push 0x832370
        goto loc_002F5EA7;  // 002F5E8D jmp 0x002F5EA7
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5EB5;  // 002F5E96 jbe 0x002F5EB5
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5E98 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5E9C sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5E9F fstp [esp]
    Push(c, 0x83235Cu);  // 002F5EA2 push 0x83235C
loc_002F5EA7:
    CallAt(c, 0x002A93D0, 0x002F5EAC);  // 002F5EA7 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5EAC movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5EB2 add esp, 0x0C
loc_002F5EB5:
    c.ecx = R32(0x98540Cu);  // 002F5EB5 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5EBB mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.esi + 0x4u);  // 002F5EC3 mov eax, [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5EC6 addss xmm0, [0x0083EB24]
    W32(c.esi + 0x54u, c.ecx);  // 002F5ECE mov [esi+0x54], ecx
    c.ecx = R32(c.esi + 0x8u);  // 002F5ED1 mov ecx, [esi+0x08]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5ED4 cvttss2si edx, xmm0
    W32(c.esi + 0x58u, c.edx);  // 002F5ED8 mov [esi+0x58], edx
    W32(c.esi + 0x4Cu, c.eax);  // 002F5EDB mov [esi+0x4C], eax
    W32(c.esi + 0x50u, c.ecx);  // 002F5EDE mov [esi+0x50], ecx
    c.esi = Pop(c);  // 002F5EE1 pop esi
    return Ret(c);  // 002F5EE2 ret
}

// HudElem_ScaleOverTime (002F5EF0): a hud element scaled over a time: its width, height (+0x30, +0x34) kept at +0x3c, +0x40, level time at +0x44, the time in ms at +0x48, the new size (stack 3, 4) set
void HudElem_ScaleOverTime(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5EF0 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5EF4 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5EF7 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5EFD push esi
    c.esi = R32(c.eax);  // 002F5EFE mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5F00 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5F03 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5F0C jb 0x002F5F1F
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5F0E fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5F12 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5F15 fstp [esp]
        Push(c, 0x832398u);  // 002F5F18 push 0x832398
        goto loc_002F5F37;  // 002F5F1D jmp 0x002F5F37
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5F45;  // 002F5F26 jbe 0x002F5F45
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5F28 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5F2C sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5F2F fstp [esp]
    Push(c, 0x832384u);  // 002F5F32 push 0x832384
loc_002F5F37:
    CallAt(c, 0x002A93D0, 0x002F5F3C);  // 002F5F37 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5F3C movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5F42 add esp, 0x0C
loc_002F5F45:
    c.eax = R32(c.esi + 0x30u);  // 002F5F45 mov eax, [esi+0x30]
    c.ecx = R32(0x98540Cu);  // 002F5F48 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5F4E mulss xmm0, [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5F56 addss xmm0, [0x0083EB24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5F5E cvttss2si edx, xmm0
    W32(c.esi + 0x44u, c.ecx);  // 002F5F62 mov [esi+0x44], ecx
    c.ecx = R32(c.esi + 0x34u);  // 002F5F65 mov ecx, [esi+0x34]
    W32(c.esi + 0x48u, c.edx);  // 002F5F68 mov [esi+0x48], edx
    c.edx = R32(c.esp + 0x10u);  // 002F5F6B mov edx, [esp+0x10]
    W32(c.esi + 0x3Cu, c.eax);  // 002F5F6F mov [esi+0x3C], eax
    c.eax = R32(c.esp + 0x14u);  // 002F5F72 mov eax, [esp+0x14]
    W32(c.esi + 0x40u, c.ecx);  // 002F5F76 mov [esi+0x40], ecx
    W32(c.esi + 0x30u, c.edx);  // 002F5F79 mov [esi+0x30], edx
    W32(c.esi + 0x34u, c.eax);  // 002F5F7C mov [esi+0x34], eax
    c.esi = Pop(c);  // 002F5F7F pop esi
    return Ret(c);  // 002F5F80 ret
}

// HudElem_SetValue (002F6010): a hud element (index at arg0) made a value element (kind 2) showing the float (stack 2), its timing fields zeroed
void HudElem_SetValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F6010 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002F6014 mov eax, [eax]
    c.xmm[0] = X86Xmm{};  // 002F6016 xorps xmm0, xmm0
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 002F6019 imul eax, eax, 0x7C
    c.ecx = 0u;  // 002F601C xor ecx, ecx
    W32(c.eax + 0x94CCECu, c.xmm[0].u[0]);  // 002F601E movss [eax+0x94CCEC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F6026 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x94CCB8u, c.ecx);  // 002F602C mov [eax+0x94CCB8], ecx
    W32(c.eax + 0x94CCBCu, c.ecx);  // 002F6032 mov [eax+0x94CCBC], ecx
    W32(c.eax + 0x94CCC0u, c.ecx);  // 002F6038 mov [eax+0x94CCC0], ecx
    W32(c.eax + 0x94CCC4u, c.ecx);  // 002F603E mov [eax+0x94CCC4], ecx
    W32(c.eax + 0x94CCC8u, c.ecx);  // 002F6044 mov [eax+0x94CCC8], ecx
    W32(c.eax + 0x94CCCCu, c.ecx);  // 002F604A mov [eax+0x94CCCC], ecx
    W32(c.eax + 0x94CCD0u, c.ecx);  // 002F6050 mov [eax+0x94CCD0], ecx
    W32(c.eax + 0x94CCE4u, c.ecx);  // 002F6056 mov [eax+0x94CCE4], ecx
    W32(c.eax + 0x94CCE8u, c.ecx);  // 002F605C mov [eax+0x94CCE8], ecx
    W32(c.eax + 0x94CCF0u, c.ecx);  // 002F6062 mov [eax+0x94CCF0], ecx
    W32(c.eax + 0x94CC88u, 0x2u);  // 002F6068 mov dword ptr [eax+0x94CC88], 0x02
    W32(c.eax + 0x94CCECu, c.xmm[0].u[0]);  // 002F6072 movss [eax+0x94CCEC], xmm0
    return Ret(c);  // 002F607A ret
}

// Ent_SetFlag100000 (002F7C80): an entity handle with a client: the entity's +0x2a4 bit 0x100000 cleared for a true byte argument, set for false
void Ent_SetFlag100000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7C80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7C84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7C86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7CDC;  // 002F7C90 jnl 0x002F7CDC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7C92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7C99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7CDC;  // 002F7C9E jnz 0x002F7CDC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7CA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7CDC;  // 002F7CA9 jz 0x002F7CDC
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7CAB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7CDC;  // 002F7CB3 jz 0x002F7CDC
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7CB5 mov cl, byte ptr [esp+0x08]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 002F7CBB mov ecx, [eax+0x2A4]
    if (ua != 0) {  // 002F7CC1 jz 0x002F7CD0
        c.ecx = c.ecx & 0xFFEFFFFFu;  // 002F7CC3 and ecx, 0xFFEFFFFF
        W32(c.eax + 0x2A4u, c.ecx);  // 002F7CC9 mov [eax+0x2A4], ecx
        return Ret(c);  // 002F7CCF ret
    }
    c.ecx = c.ecx | 0x100000u;  // 002F7CD0 or ecx, 0x100000
    W32(c.eax + 0x2A4u, c.ecx);  // 002F7CD6 mov [eax+0x2A4], ecx
loc_002F7CDC:
    return Ret(c);  // 002F7CDC ret
}
}  // namespace
DECOMP_FUNC(002F5160) { decomp::HudElem_ClearTimers(ctx); }
DECOMP_FUNC(002F5810) { decomp::AnimTreeList_IndexOf(ctx); }
DECOMP_FUNC(002F5AD0) { decomp::Obj_SetAngleLimit(ctx); }
DECOMP_FUNC(002F5B80) { decomp::GameApi_GetOwnerHandle(ctx); }
DECOMP_FUNC(002F5E60) { decomp::HudElem_MoveOverTime(ctx); }
DECOMP_FUNC(002F5EF0) { decomp::HudElem_ScaleOverTime(ctx); }
DECOMP_FUNC(002F6010) { decomp::HudElem_SetValue(ctx); }
DECOMP_FUNC(002F7C80) { decomp::Ent_SetFlag100000(ctx); }

// ---- from scr_handles.cpp ----
// Script builtins and helpers that work on an entity by its handle (the low 12 bits index the handle table 0x97a968,
// {entity, serial} for 0x540 entities, the bits above must match the serial): an actor part check, a byte of the
// entity's render entity, the angles and origin of a tag, the actor's script flags and anim slot, and a few script
// side helpers around them (a string argument passed on as an empty script string, the music call, the anim tree
// update of every BRO function, two entity searches by field, the BRO import slots).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kImports = 0x0095F49C;  // the BRO game import table (pointer)
constexpr uint32_t kWarn = 0x002A93D0;     // the script warning print (format, ...)

uint32_t R32_scr_handles(uint32_t a) { return kernel::R32(a); }
void W32_scr_handles(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was before the pushes
uint32_t Raw_scr_handles(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_handles(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_handles(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// the game's jmp to a function in place of its own ret: the function returns to the caller (esp at the return
// address); esp left there for the wrapper's return
void TailJump(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// the entity of a handle: eax the entity (true), or the game's registers where it gave up (false). ecx the handle's
// serial bits and edx the table's serial once the index is in range
bool Lookup(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    c.edx = R32_scr_handles(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return false;
    c.eax = R32_scr_handles(kHandles + c.eax * 8);
    return c.eax != 0;
}

// a script string's text (the rep's +6), or 0 for none
uint32_t Text(uint32_t rep) { return rep != 0 ? rep + 6 : 0; }
}  // namespace

// Ent_IsActor (handle): 1 when the handle's entity has an actor (+0x240), else 0
void Ent_IsActor(X86Context& c) {
    if (!Lookup(c, R32_scr_handles(c.esp + 4))) {
        c.eax = 0;
        return;
    }
    c.ecx = R32_scr_handles(c.eax + 0x240);
    c.eax = c.ecx != 0 ? 1 : 0;
}

// Ent_SetRefEntityByte (handle, value): the byte at +0xee of the entity's render entity (CG_GetEntityRefEntity,
// entity in esi) set
void Ent_SetRefEntityByte(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    W32_scr_handles(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.eax;
    Raw_scr_handles(0x002BE200, {}, 0x002FD4C3);
    c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(esp0 + 8);
    kernel::G<uint8_t>(c.eax + 0xEE) = uint8_t(c.ecx);
    c.esi = R32_scr_handles(esp0 - 4);
    c.esp = esp0;
}

// Ent_GetTagAngles (handle, out, tag): the tag's matrix (0x303aa0 on the entity's +0x224 model) turned into angles in
// out (MatrixToAngles, out in eax and the matrix in ecx; the game's tail jump); nothing for a missing tag
void Ent_GetTagAngles(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    c.ecx = R32_scr_handles(esp0 + 0x0C);
    c.eax = R32_scr_handles(c.eax + 0x224);
    Raw_scr_handles(0x00303AA0, {c.eax, c.ecx}, 0x00303CAC);
    c.ecx = c.eax;
    if (c.ecx == 0) return;
    c.eax = R32_scr_handles(esp0 + 8);
    TailJump(0x002A26A0);
}

// Ent_GetTagOrigin (handle, out, tag): the tag's origin (its matrix's +0x30) copied to out; nothing for a missing tag
void Ent_GetTagOrigin(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    c.ecx = R32_scr_handles(esp0 + 0x0C);
    c.eax = R32_scr_handles(c.eax + 0x224);
    Raw_scr_handles(0x00303AA0, {c.eax, c.ecx}, 0x00303CFC);
    if (c.eax == 0) return;
    c.edx = R32_scr_handles(esp0 + 8);
    c.eax += 0x30;
    c.ecx = R32_scr_handles(c.eax);
    W32_scr_handles(c.edx, c.ecx);
    c.ecx = R32_scr_handles(c.eax + 4);
    W32_scr_handles(c.edx + 4, c.ecx);
    c.eax = R32_scr_handles(c.eax + 8);
    W32_scr_handles(c.edx + 8, c.eax);
}

// BroFuncs_UpdateAnimTrees (unused, arg): each BRO function's anim tree entry from 1 up (0x2fc670, the entry in ebx;
// the count re-read each time), the count stored in 0x92716c, then the import table's +0x85c and +0x864 (the game's
// tail jump)
void BroFuncs_UpdateAnimTrees(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_handles(0x00927098);
    W32_scr_handles(esp0 - 4, c.ebx);
    c.ebx = 1;
    const bool skip = int32_t(c.eax) <= int32_t(c.ebx);
    W32_scr_handles(esp0 - 8, c.esi);
    c.esp = esp0 - 8;
    c.esi = R32_scr_handles(esp0 + 8);
    if (!skip) {
        do {
            Raw_scr_handles(0x002FC670, {c.esi}, 0x002FE21A);
            c.eax = R32_scr_handles(0x00927098);
            c.ebx++;
        } while (int32_t(c.ebx) < int32_t(c.eax));
    }
    W32_scr_handles(0x0092716C, c.eax);
    c.eax = R32_scr_handles(kImports);
    Raw_scr_handles(R32_scr_handles(c.eax + 0x85C), {}, 0x002FE237);
    c.ecx = R32_scr_handles(kImports);
    c.esi = R32_scr_handles(esp0 - 8);
    c.ebx = R32_scr_handles(esp0 - 4);
    c.esp = esp0;
    TailJump(R32_scr_handles(c.ecx + 0x864));
}

// G_FindEntsByFieldScr (value, field): the entities whose field (0x278 or 0x260) matches (G_FindEntsByField), in the
// game's 16-aligned ebp frame with a local script value list made (0x2d6ba0, eax the list, -1) and released (0x2eda30)
// around it; eax the count
void G_FindEntsByFieldScr(X86Context& c, uint32_t field, uint32_t ret_make, uint32_t ret_find, uint32_t ret_free) {
    const uint32_t esp0 = c.esp;
    W32_scr_handles(esp0 - 4, c.ebp);
    c.ebp = esp0 - 4;
    const uint32_t s = ((esp0 - 4) & 0xFFFFFFF0u) - 0x46C - 4;  // after the push of esi
    W32_scr_handles(s, c.esi);
    c.esp = s;
    c.eax = s + 0x10;
    Raw_scr_handles(0x002D6BA0, {0xFFFFFFFFu}, ret_make);
    c.esp = s;
    c.eax = R32_scr_handles(c.ebp + 8);
    Raw_scr_handles(0x002F5CB0, {field, c.eax}, ret_find);
    c.ecx = s + 0x10;
    c.esi = c.eax;
    Raw_scr_handles(0x002EDA30, {}, ret_free);
    c.eax = c.esi;
    c.esi = R32_scr_handles(s);
    c.esp = c.ebp;
    c.ebp = R32_scr_handles(c.esp);
    c.esp = esp0;
}

// Ent_IsAiActive (handle): al the actor AI's (+0x24c) byte +1 being set; 0 with a warning (the entity's +0x25c name)
// when the entity has no AI, 0 for a handle without an entity
void Ent_IsAiActive(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (Lookup(c, R32_scr_handles(esp0 + 4))) {
        c.ecx = R32_scr_handles(c.eax + 0x24C);
        if (c.ecx != 0) {
            c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.ecx + 1);
            c.eax = (c.eax & 0xFFFFFF00u) | ((c.eax & 0xFF) != 0 ? 1u : 0u);
            return;
        }
        c.eax = Text(R32_scr_handles(c.eax + 0x25C));
        Raw_scr_handles(kWarn, {0x00832094, c.eax}, 0x002F9D81);
    }
    c.eax &= 0xFFFFFF00u;
}

// Ent_ClearAiFlag10 (handle): bit 0x10 of the actor AI's (+0x24c) byte +3 cleared; a warning (the entity's +0x25c
// name) when the entity has no AI
void Ent_ClearAiFlag10(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    c.ecx = R32_scr_handles(c.eax + 0x24C);
    if (c.ecx == 0) {
        c.eax = R32_scr_handles(c.eax + 0x25C);
        if (c.eax != 0) {
            c.eax += 6;
            Raw_scr_handles(kWarn, {0x00832094, c.eax}, 0x002FA22D);
        } else {
            c.eax = 0;
            Raw_scr_handles(kWarn, {0x00832094, c.eax}, 0x002FA23E);
        }
        return;
    }
    c.eax = R32_scr_handles(c.eax + 0x24C);
    kernel::G<uint8_t>(c.eax + 3) &= 0xEF;
}

// Ent_CallWithNames (handle, &a, &b): 0x2e9230 (entity, a's text, b's text) (texts 0 for none) through the game's
// tail jump, its arguments written over this call's
void Ent_CallWithNames(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    c.ecx = R32_scr_handles(R32_scr_handles(esp0 + 0x0C));
    c.edx = Text(c.ecx);
    c.ecx = R32_scr_handles(R32_scr_handles(esp0 + 8));
    c.ecx = Text(c.ecx);
    W32_scr_handles(esp0 + 0x0C, c.edx);
    W32_scr_handles(esp0 + 8, c.ecx);
    W32_scr_handles(esp0 + 4, c.eax);
    TailJump(0x002E9230);
}
}  // namespace

// the arguments on the stack
DECOMP_FUNC(002FADB0) {
    decomp::Ent_IsActor(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD490) {
    decomp::Ent_SetRefEntityByte(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303C70) {
    decomp::Ent_GetTagAngles(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303CC0) {
    decomp::Ent_GetTagOrigin(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FE200) {
    decomp::BroFuncs_UpdateAnimTrees(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00307550) {
    decomp::G_FindEntsByFieldScr(ctx, 0x278, 0x00307563, 0x00307576, 0x00307584);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003075D0) {
    decomp::G_FindEntsByFieldScr(ctx, 0x260, 0x003075E3, 0x003075F6, 0x00307604);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9D30) {
    decomp::Ent_IsAiActive(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FA1E0) {
    decomp::Ent_ClearAiFlag10(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00305150) {
    decomp::Ent_CallWithNames(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_regs.cpp ----
// Script-side helpers written register for register: field getters that hand a team's, a class's or a state's name
// to a script string, a free name slot filled with a name's hash, the script entity pool's allocation, a signed
// name hash, an anim tree lookup by name, the scripted entities' handle tests (an entity's script object, its
// sentient, its vehicle), the notify waits' checks and their list walks, a script string's field index, the game type
// and weapon name getters, small calls with a global in a register, a level sound alias, a string table lookup, a
// wait's constructor, the script threads' creation and the scripted anim calls.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_scr_regs(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_regs(uint32_t a) { return kernel::R32(a); }
void W32_scr_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// G_FindAnimTree (name, out1, out2, out3): the name's index (0x292fe0) looked up in the anim trees (0x2ae080 with the
// tree list 0x95f564) into three words, copied out, or all three cleared when not found
void G_FindAnimTree(X86Context& c) {
    const uint32_t esp0 = c.esp, r = esp0 - 0x0C;
    c.edx = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 0x10, c.ebx);
    c.esp = esp0 - 0x10;
    Raw_scr_regs(0x00292FE0, {}, 0x002F5A6D);
    c.edx = R32_scr_regs(0x0095F564);
    c.ebx = r;
    Raw_scr_regs(0x002AE080, {c.eax}, 0x002F5A7D);
    c.eax = R32_scr_regs(r);
    c.ebx = R32_scr_regs(esp0 - 0x10);
    if (c.eax == 0) {
        c.eax = R32_scr_regs(esp0 + 8);
        c.ecx = R32_scr_regs(esp0 + 0x0C);
        c.edx = R32_scr_regs(esp0 + 0x10);
        W32_scr_regs(c.eax, 0);
        W32_scr_regs(c.ecx, 0);
        W32_scr_regs(c.edx, 0);
    } else {
        c.ecx = R32_scr_regs(esp0 + 8);
        c.edx = R32_scr_regs(esp0 + 0x0C);
        W32_scr_regs(c.ecx, c.eax);
        c.eax = R32_scr_regs(r + 4);
        c.ecx = R32_scr_regs(esp0 + 0x10);
        W32_scr_regs(c.edx, c.eax);
        c.edx = R32_scr_regs(r + 8);
        W32_scr_regs(c.ecx, c.edx);
    }
    c.esp = esp0;
}

// ScrField_SetTarget (entity, _, value holder): the entity's target (+0x184) set from the holder: a null holder
// clears it; the "none" value (0x97a764) only when the entity is free to take it (+0x19c set, +0x198 clear, +0x1a0 not
// negative), any other only when it is not
void ScrField_SetTarget(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(esp0 + 4);
    c.ecx = R32_scr_regs(c.eax + 0x19C);
    c.edx = 0;
    if (c.ecx != 0) {
        c.ecx = R32_scr_regs(c.eax + 0x198);
        if (c.ecx == 0) {
            c.ecx = R32_scr_regs(c.eax + 0x1A0);
            if (int32_t(c.ecx) >= 0) c.edx = 1;
        }
    }
    c.ecx = R32_scr_regs(esp0 + 0x0C);
    if (c.ecx == 0) {
        W32_scr_regs(c.eax + 0x184, c.ecx);
        return;
    }
    c.ecx = R32_scr_regs(c.ecx);
    if (c.ecx == R32_scr_regs(0x0097A764)) {
        if (c.edx != 0) W32_scr_regs(c.eax + 0x184, c.ecx);
        return;
    }
    if (c.edx == 0) W32_scr_regs(c.eax + 0x184, c.ecx);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002F5A60) {
    decomp::G_FindAnimTree(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5BB0) {
    decomp::ScrField_SetTarget(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_small.cpp ----
// Small script side helpers: the BRO script function table cleared, the game import slots the script code fills, an
// object's zone check, flags and a word of an entity's +0x23c part set by handle, a script camera shake, and two
// calls passed on with their arguments rearranged.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t R32_scr_small(uint32_t a) { return kernel::R32(a); }
void W32_scr_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }

uint32_t Raw_scr_small(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_small(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_small(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}
}  // namespace

// BroFuncs_Clear: the BRO script function table (0x927170, 0x34 {hash, function} pairs) zeroed and its count
// (0x92716c) too. eax and ecx 0, as the game's rep stosd leaves them
void BroFuncs_Clear(X86Context& c) {
    W32_scr_small(c.esp - 4, c.edi);
    for (uint32_t i = 0; i < 0x68; i++) W32_scr_small(0x00927170 + i * 4, 0);
    c.eax = 0;
    c.ecx = 0;
    W32_scr_small(0x0092716C, 0);
}

// Vec_UpFromHeight (object, unused, out): out = (0, the object's +0x50, 0); eax out, xmm0 the height, xmm1 zero
void Vec_UpFromHeight(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_small(esp0 + 4);
    c.xmm[0].u[0] = R32_scr_small(c.eax + 0x50);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.eax = R32_scr_small(esp0 + 0x0C);
    c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    W32_scr_small(c.eax, c.xmm[1].u[0]);
    W32_scr_small(c.eax + 4, c.xmm[0].u[0]);
    W32_scr_small(c.eax + 8, c.xmm[1].u[0]);
}

// Ent_SetPartByte58C (handle, value): the word at +0x58c of the entity's +0x23c part set to the value's low byte
void Ent_SetPartByte58C(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_small(esp0 + 4))) return;
    c.eax = R32_scr_small(c.eax + 0x23C);
    if (c.eax == 0) return;
    c.ecx = kernel::G<uint8_t>(esp0 + 8);
    W32_scr_small(c.eax + 0x58C, c.ecx);
}

// Ent_SetPartFlag (handle, off): the bit of the +0x23c part's flags (+0x2c) cleared when off is not 0, set when it is
void Ent_SetPartFlag(X86Context& c, uint32_t bit) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_small(esp0 + 4))) return;
    c.ecx = R32_scr_small(c.eax + 0x23C);
    if (c.ecx == 0) return;
    const uint8_t off = kernel::G<uint8_t>(esp0 + 8);
    c.ecx = (c.ecx & 0xFFFFFF00u) | off;
    c.eax = R32_scr_small(c.eax + 0x23C);
    c.ecx = R32_scr_small(c.eax + 0x2C);
    c.ecx = off != 0 ? (c.ecx & ~bit) : (c.ecx | bit);
    W32_scr_small(c.eax + 0x2C, c.ecx);
}

// Ent_ByHandleThen (handle, ...): with the handle's entity in the handle's slot, the game jumps into 0x2e91f0 (which
// returns to the caller); nothing without an entity. Returns whether the jump was made
bool Ent_ByHandleThen(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_small(esp0 + 4))) return false;
    W32_scr_small(esp0 + 4, c.eax);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, 0x002E91F0);
    }
    c.esp = esp0;
    return true;
}

// Ent_CallWithZero (a, b, c, d): 0x3051c0 with (a, b, c, 0, d)
void Ent_CallWithZero(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_small(esp0 + 0x10);
    c.ecx = R32_scr_small(esp0 + 0x0C);
    c.edx = R32_scr_small(esp0 + 8);
    const uint32_t d = c.eax;
    c.eax = R32_scr_small(esp0 + 4);
    Raw_scr_small(0x003051C0, {c.eax, c.edx, c.ecx, 0, d}, 0x003056BB);
}
}  // namespace

DECOMP_FUNC(002F4FF0) {
    decomp::BroFuncs_Clear(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5B60) {
    decomp::Vec_UpFromHeight(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7A50) {
    decomp::Ent_SetPartByte58C(ctx);
    decomp::ReturnCdecl(ctx);
}
// the part's flags 0x200000, 0x100000 and 0x80000
DECOMP_FUNC(002F7B60) {
    decomp::Ent_SetPartFlag(ctx, 0x200000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7BC0) {
    decomp::Ent_SetPartFlag(ctx, 0x100000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F7C20) {
    decomp::Ent_SetPartFlag(ctx, 0x80000);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00305110) {
    decomp::Ent_ByHandleThen(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003056A0) {
    decomp::Ent_CallWithZero(ctx);
    decomp::ReturnCdecl(ctx);
}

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

// G_EntHasLiveDObj (002A7FF0): (entity in EAX): whether its DObj (+0x22c) is live (+0x9c bit 0 clear).
void G_EntHasLiveDObj(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax == 0) goto loc_002A8009;
    if ((uint32_t(R8(c.eax + 0x9Cu)) & 0x1u) != 0) goto loc_002A8009;
    SetLow8(c.eax, 0x1u);
    c.eax = (c.eax & 0xFF);
    return Ret(c);
loc_002A8009:
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    return Ret(c);
}

// G_EntityInValidCell (002AE8F0): (stdcall entity): whether the entity's cell is valid (always without cell data).
void G_EntityInValidCell(X86Context& c) {
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) {
        SetLow8(c.eax, 0x1u);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x458u);
    if (int32_t(c.eax) >= 0) {
        c.ecx = R32(0x95F6B8u);
        if (c.eax >= R32(c.ecx + 0x18u)) {
            c.eax = 0u;
        }
        c.edx = c.eax + c.eax * 4;
        c.eax = R32(c.ecx + 0x1Cu);
        c.edx = c.edx << 4u;
        c.ecx = R32(c.edx + c.eax * 1 + 0x3Cu);
        SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);
        return Ret(c, 0x4);
    }
    SetLow8(c.eax, 0u);
    return Ret(c, 0x4);
}

// G_EntGetTagIndex (002B8420): (EAX entity, ESI tag name): DObj_GetTagIndex on the entity's DObj (+0x22c), -1
// without one.
void G_EntGetTagIndex(X86Context& c) {
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        return Jump(c, 0x0023AEA0);
    }
    c.eax = c.eax | 0xFFFFFFFFu;
    return Ret(c);
}

// G_AnimNote_CreateScript (002BEB20): (gap function, 11-11): the anim notes' script factory (kind, name, blend
// pair): a new 0xd4-byte AnimScript_Construct, or null.
void G_AnimNote_CreateScript(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0xD4u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x002BEB2D);
    c.ebx = c.eax;
    c.esp = c.esp + 0x8u;
    if (c.ebx != 0) {
        c.eax = R32(c.esp + 0x10u);
        c.ecx = R32(c.eax + 0x4u);
        LoadSS(c, 0, R32(c.eax));
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x10u);
        CallAt(c, 0x0001DC10, 0x002BEB4F);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_DObjGetSkeletonBoneMatrixPtr (002DE3E0): TODO.
void G_DObjGetSkeletonBoneMatrixPtr(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002D7210, 0x002DE3E8);
    c.eax = R32(c.edi + 0x22Cu);
    c.ecx = R32(c.eax + 0x20u);
    ua = c.ecx;
    c.edi = Pop(c);
    if (ua == 0) {
        c.eax = R32(c.esp + 0x4u);
        c.eax = c.eax << 6u;
        c.eax = c.eax + c.ecx;
        return Ret(c);
    }
    c.eax = uint32_t(R8(c.eax + 0x60u));
    c.eax = c.eax << 6u;
    c.ecx = c.eax + c.ecx * 1 + 0x30u;
    c.eax = R32(c.esp + 0x4u);
    c.eax = c.eax << 6u;
    c.eax = c.eax + c.ecx;
    return Ret(c);
}

// G_DObjTryGetTagMatrix (002E6420): (entity in EDI, tag name hash in ESI; out on the stack): the tag's world
// matrix when the DObj has it.
void G_DObjTryGetTagMatrix(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002E642F);
        if (int32_t(c.eax) >= 0) goto loc_002E6436;
    }
    c.eax = 0u;
    return Ret(c);
loc_002E6436:
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002E3780, 0x002E6442);
    c.esp = c.esp + 0xCu;
    c.eax = 0x1u;
    return Ret(c);
}

// G_FreeEntityDObj (002E8B40): DObj_Free of the entity's DObj; with free_model (low byte) also the ragdoll, the
// model memory (G_FreeXModel) and the entity-list slot.
void G_FreeEntityDObj(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x22Cu);
    if (c.edi == 0) goto loc_002E8BA7;
    Push(c, 0x0u);
    CallAt(c, 0x00240CE0, 0x002E8B57);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));
    c.esp = c.esp + 0x4u;
    if ((c.eax & 0xFF) == 0) goto loc_002E8BA7;
    Push(c, c.esi);
    c.esi = R32(c.ebp + 0x238u);
    if (c.esi != 0) {
        CallAt(c, 0x002348E0, 0x002E8B72);
        W32(c.ebp + 0x238u, 0x0u);
    }
    c.edi = R32(c.ebp + 0x22Cu);
    c.esi = R32(c.ebp + 0x220u);
    CallAt(c, 0x000231B0, 0x002E8B8D);
    W32(c.ebp + 0x22Cu, 0x0u);
    c.ebp = R32(c.ebp + 0x224u);
    Push(c, c.ebp);
    CallAt(c, 0x0024CAB0, 0x002E8BA3);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
loc_002E8BA7:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A7FF0) { decomp::G_EntHasLiveDObj(ctx); }
DECOMP_FUNC(002AE8F0) { decomp::G_EntityInValidCell(ctx); }
DECOMP_FUNC(002B8420) { decomp::G_EntGetTagIndex(ctx); }
DECOMP_FUNC(002BEB20) { decomp::G_AnimNote_CreateScript(ctx); }
DECOMP_FUNC(002DE3E0) { decomp::G_DObjGetSkeletonBoneMatrixPtr(ctx); }
DECOMP_FUNC(002E6420) { decomp::G_DObjTryGetTagMatrix(ctx); }
DECOMP_FUNC(002E8B40) { decomp::G_FreeEntityDObj(ctx); }

// ---- from a1_r25.cpp ----
// Agent 1, round 25: more of the game's script interface functions (the table filled at 0x309xxx, after those of
// scr_misc_api.cpp): entity links to tags, bad places, box and item spawns, rotations and moves along one axis,
// cached tag matrices, anim deltas and start origins, actor grenades, turrets, prone, melee, visibility and cover,
// doors' paths, sounds, radius damage, magic bullets and actor spawners.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Ent_AttachToTagWithOffset (00303260): two entity handles, a tag name and an offset: the offset stored in the first's +0x23c (+0x614..+0x61c), the first linked to the second's tag (0x2df740) and then 0x2e3f10 when that worked
void Ent_AttachToTagWithOffset(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00303260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303322;  // 00303270 jnl 0x00303322
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303276 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030327D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303322;  // 00303282 jnz 0x00303322
    Push(c, c.esi);  // 00303288 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00303289 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00303321;  // 00303292 jz 0x00303321
    c.ecx = R32(c.esp + 0xCu);  // 00303298 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 0030329C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030329E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303321;  // 003032A8 jnl 0x00303321
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003032AA mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003032B1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303321;  // 003032B6 jnz 0x00303321
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003032B8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303321;  // 003032C1 jz 0x00303321
    c.ecx = R32(c.esp + 0x14u);  // 003032C3 mov ecx, [esp+0x14]
    c.edx = R32(c.esi + 0x23Cu);  // 003032C7 mov edx, [esi+0x23C]
    Push(c, c.edi);  // 003032CD push edi
    c.edi = R32(c.ecx);  // 003032CE mov edi, [ecx]
    W32(c.edx + 0x614u, c.edi);  // 003032D0 mov [edx+0x614], edi
    c.edi = R32(c.ecx + 0x4u);  // 003032D6 mov edi, [ecx+0x04]
    c.edx = R32(c.esi + 0x23Cu);  // 003032D9 mov edx, [esi+0x23C]
    W32(c.edx + 0x618u, c.edi);  // 003032DF mov [edx+0x618], edi
    c.edx = R32(c.esi + 0x23Cu);  // 003032E5 mov edx, [esi+0x23C]
    c.ecx = R32(c.ecx + 0x8u);  // 003032EB mov ecx, [ecx+0x08]
    W32(c.edx + 0x61Cu, c.ecx);  // 003032EE mov [edx+0x61C], ecx
    c.edx = R32(c.esp + 0x14u);  // 003032F4 mov edx, [esp+0x14]
    c.ecx = R32(c.edx);  // 003032F8 mov ecx, [edx]
    ua = c.ecx;
    c.edi = Pop(c);  // 003032FC pop edi
    if (ua != 0) {  // 003032FD jz 0x00303304
        c.ecx = c.ecx + 0x6u;  // 003032FF add ecx, 0x06
        goto loc_00303306;  // 00303302 jmp 0x00303306
    }
    c.ecx = 0u;  // 00303304 xor ecx, ecx
loc_00303306:
    Push(c, 0x0u);  // 00303306 push 0x00
    Push(c, c.ecx);  // 00303308 push ecx
    Push(c, c.esi);  // 00303309 push esi
    CallAt(c, 0x002DF740, 0x0030330F);  // 0030330A call 0x002DF740
    c.esp = c.esp + 0xCu;  // 0030330F add esp, 0x0C
    if (c.eax == 0) goto loc_00303321;  // 00303314 jz 0x00303321
    Push(c, 0x0u);  // 00303316 push 0x00
    Push(c, c.esi);  // 00303318 push esi
    CallAt(c, 0x002E3F10, 0x0030331E);  // 00303319 call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 0030331E add esp, 0x08
loc_00303321:
    c.esi = Pop(c);  // 00303321 pop esi
loc_00303322:
    return Ret(c);  // 00303322 ret
}

// Ent_AttachToTagChecked (00303400): two entity handles and a tag name: the first linked to the second's tag (0x2df740, 0x2e3f10), the "does not support linkTo" text printed to a local buffer (and dropped) for an entity without flag 0x8000 of +0x2a4
void Ent_AttachToTagChecked(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303400 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303404 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303406 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 0030340B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003034D8;  // 00303416 jnl 0x003034D8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030341C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303423 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003034D8;  // 00303428 jnz 0x003034D8
    Push(c, c.esi);  // 0030342E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030342F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003034D7;  // 00303438 jz 0x003034D7
    c.ecx = R32(c.esp + 0x10Cu);  // 0030343E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303445 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303447 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003034D7;  // 00303451 jnl 0x003034D7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303457 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030345E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003034D7;  // 00303463 jnz 0x003034D7
    Push(c, c.edi);  // 00303465 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00303466 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003034D6;  // 0030346F jz 0x003034D6
    c.eax = R32(c.esi + 0x2A4u);  // 00303471 mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_003034A5;  // 00303479 js 0x003034A5
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0030347B mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 0030347F jnb 0x0030348D
        c.eax = (c.eax & 0xFF);  // 00303481 movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 00303484 mov eax, [eax*4+0x8D5090]
        goto loc_00303492;  // 0030348B jmp 0x00303492
    }
    c.eax = 0x832838u;  // 0030348D mov eax, 0x832838
loc_00303492:
    Push(c, c.eax);  // 00303492 push eax
    c.ecx = c.esp + 0xCu;  // 00303493 lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 00303497 push 0x832284
    Push(c, c.ecx);  // 0030349C push ecx
    CallAt(c, 0x001EE901, 0x003034A2);  // 0030349D call 0x001EE901
    c.esp = c.esp + 0xCu;  // 003034A2 add esp, 0x0C
loc_003034A5:
    c.edx = R32(c.esp + 0x114u);  // 003034A5 mov edx, [esp+0x114]
    c.eax = R32(c.edx);  // 003034AC mov eax, [edx]
    if (c.eax != 0) {  // 003034B0 jz 0x003034B7
        c.eax = c.eax + 0x6u;  // 003034B2 add eax, 0x06
        goto loc_003034B9;  // 003034B5 jmp 0x003034B9
    }
    c.eax = 0u;  // 003034B7 xor eax, eax
loc_003034B9:
    Push(c, 0x0u);  // 003034B9 push 0x00
    Push(c, c.eax);  // 003034BB push eax
    Push(c, c.esi);  // 003034BC push esi
    c.eax = c.edi;  // 003034BD mov eax, edi
    CallAt(c, 0x002DF740, 0x003034C4);  // 003034BF call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003034C4 add esp, 0x0C
    if (c.eax == 0) goto loc_003034D6;  // 003034C9 jz 0x003034D6
    Push(c, 0x0u);  // 003034CB push 0x00
    Push(c, c.esi);  // 003034CD push esi
    CallAt(c, 0x002E3F10, 0x003034D3);  // 003034CE call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003034D3 add esp, 0x08
loc_003034D6:
    c.edi = Pop(c);  // 003034D6 pop edi
loc_003034D7:
    c.esi = Pop(c);  // 003034D7 pop esi
loc_003034D8:
    c.esp = c.esp + 0x100u;  // 003034D8 add esp, 0x100
    return Ret(c);  // 003034DE ret
}

// Ent_RotateRoll (00303980): an entity handle, an angle, a time and accel/decel times: Ent_RotateAxis on axis 2
void Ent_RotateRoll(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303980 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303984 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303988 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0030398C push eax
    c.eax = R32(c.esp + 0xCu);  // 0030398D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303991 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303992 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303996 push edx
    Push(c, c.eax);  // 00303997 push eax
    Push(c, 0x2u);  // 00303998 push 0x02
    CallAt(c, 0x00302FB0, 0x0030399F);  // 0030399A call 0x00302FB0
    c.esp = c.esp + 0x14u;  // 0030399F add esp, 0x14
    return Ret(c);  // 003039A2 ret
}

// Ent_RotateYaw (003039B0): the same on axis 1
void Ent_RotateYaw(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 003039B0 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 003039B4 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 003039B8 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 003039BC push eax
    c.eax = R32(c.esp + 0xCu);  // 003039BD mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 003039C1 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 003039C2 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 003039C6 push edx
    Push(c, c.eax);  // 003039C7 push eax
    Push(c, 0x1u);  // 003039C8 push 0x01
    CallAt(c, 0x00302FB0, 0x003039CF);  // 003039CA call 0x00302FB0
    c.esp = c.esp + 0x14u;  // 003039CF add esp, 0x14
    return Ret(c);  // 003039D2 ret
}

// Ent_MoveZ (00303A10): an entity handle, a distance, a time and accel/decel times: ScriptEnt_MoveAxis on axis 2
void Ent_MoveZ(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A10 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A14 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A18 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A1C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A1D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A21 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A22 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A26 push edx
    Push(c, c.eax);  // 00303A27 push eax
    Push(c, 0x2u);  // 00303A28 push 0x02
    CallAt(c, 0x00303080, 0x00303A2F);  // 00303A2A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A2F add esp, 0x14
    return Ret(c);  // 00303A32 ret
}

// Ent_MoveY (00303A40): the same on axis 1
void Ent_MoveY(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A40 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A44 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A48 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A4C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A4D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A51 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A52 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A56 push edx
    Push(c, c.eax);  // 00303A57 push eax
    Push(c, 0x1u);  // 00303A58 push 0x01
    CallAt(c, 0x00303080, 0x00303A5F);  // 00303A5A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A5F add esp, 0x14
    return Ret(c);  // 00303A62 ret
}

// Ent_MoveX (00303A70): the same on axis 0
void Ent_MoveX(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00303A70 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 00303A74 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00303A78 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00303A7C push eax
    c.eax = R32(c.esp + 0xCu);  // 00303A7D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00303A81 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00303A82 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00303A86 push edx
    Push(c, c.eax);  // 00303A87 push eax
    Push(c, 0x0u);  // 00303A88 push 0x00
    CallAt(c, 0x00303080, 0x00303A8F);  // 00303A8A call 0x00303080
    c.esp = c.esp + 0x14u;  // 00303A8F add esp, 0x14
    return Ret(c);  // 00303A92 ret
}

// Ent_GetTagMatrixCached (00303AA0): an entity handle and a tag name: the tag's world matrix (G_DObjGetWorldTagMatrix into 0x98602c), cached for the same entity, frame time and tag name (0x986024, 0x986020, 0x986028); eax 0x98602c, 0 for no model or tag
void Ent_GetTagMatrixCached(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x986024u);  // 00303AA0 mov eax, [0x00986024]
    Push(c, c.ebx);  // 00303AA5 push ebx
    Push(c, c.ebp);  // 00303AA6 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00303AA7 mov ebp, [esp+0x0C]
    ua = c.ebp; ub = c.eax;
    Push(c, c.edi);  // 00303AAD push edi
    if (ua != ub) goto loc_00303AD7;  // 00303AAE jnz 0x00303AD7
    c.eax = R32(0x98540Cu);  // 00303AB0 mov eax, [0x0098540C]
    if (c.eax != R32(0x986020u)) goto loc_00303AD7;  // 00303ABB jnz 0x00303AD7
    c.ecx = R32(c.esp + 0x14u);  // 00303ABD mov ecx, [esp+0x14]
    Push(c, 0x986028u);  // 00303AC1 push 0x986028
    Push(c, c.ecx);  // 00303AC6 push ecx
    CallAt(c, 0x0011D820, 0x00303ACC);  // 00303AC7 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00303ACC add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00303B5D;  // 00303AD1 jnz 0x00303B5D
loc_00303AD7:
    c.eax = c.ebp;  // 00303AD7 mov eax, ebp
    c.eax = c.eax & 0xFFFu;  // 00303AD9 and eax, 0xFFF
    c.ebx = 0u;  // 00303ADE xor ebx, ebx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303AFE;  // 00303AE5 jnl 0x00303AFE
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);  // 00303AE7 mov ecx, [eax*8+0x97A96C]
    c.edx = c.ebp;  // 00303AEE mov edx, ebp
    c.edx = c.edx >> 12u;  // 00303AF0 shr edx, 0x0C
    if (c.edx != c.ecx) goto loc_00303AFE;  // 00303AF5 jnz 0x00303AFE
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00303AF7 mov ebx, [eax*8+0x97A968]
loc_00303AFE:
    c.edi = R32(c.ebx + 0x22Cu);  // 00303AFE mov edi, [ebx+0x22C]
    if (c.edi == 0) goto loc_00303B66;  // 00303B06 jz 0x00303B66
    c.eax = R32(c.esp + 0x14u);  // 00303B08 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 00303B0C mov eax, [eax]
    if (c.eax != 0) {  // 00303B10 jz 0x00303B17
        c.edx = c.eax + 0x6u;  // 00303B12 lea edx, [eax+0x06]
        goto loc_00303B19;  // 00303B15 jmp 0x00303B19
    }
    c.edx = 0u;  // 00303B17 xor edx, edx
loc_00303B19:
    Push(c, c.esi);  // 00303B19 push esi
    CallAt(c, 0x00292FE0, 0x00303B1F);  // 00303B1A call 0x00292FE0
    c.esi = c.eax;  // 00303B1F mov esi, eax
    c.eax = c.edi;  // 00303B21 mov eax, edi
    CallAt(c, 0x0023AEA0, 0x00303B28);  // 00303B23 call 0x0023AEA0
    ua = c.eax;
    c.esi = Pop(c);  // 00303B2A pop esi
    if (int32_t(ua) < 0) goto loc_00303B66;  // 00303B2B jl 0x00303B66
    Push(c, 0x98602Cu);  // 00303B2D push 0x98602C
    Push(c, c.eax);  // 00303B32 push eax
    Push(c, c.ebx);  // 00303B33 push ebx
    CallAt(c, 0x002E3780, 0x00303B39);  // 00303B34 call 0x002E3780
    c.ecx = R32(0x98540Cu);  // 00303B39 mov ecx, [0x0098540C]
    c.edx = R32(c.esp + 0x20u);  // 00303B3F mov edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00303B43 add esp, 0x0C
    W32(0x986020u, c.ecx);  // 00303B46 mov [0x00986020], ecx
    Push(c, c.edx);  // 00303B4C push edx
    c.ecx = 0x986028u;  // 00303B4D mov ecx, 0x986028
    W32(0x986024u, c.ebp);  // 00303B52 mov [0x00986024], ebp
    CallAt(c, 0x0011D600, 0x00303B5D);  // 00303B58 call 0x0011D600
loc_00303B5D:
    c.edi = Pop(c);  // 00303B5D pop edi
    c.ebp = Pop(c);  // 00303B5E pop ebp
    c.eax = 0x98602Cu;  // 00303B5F mov eax, 0x98602C
    c.ebx = Pop(c);  // 00303B64 pop ebx
    return Ret(c);  // 00303B65 ret
loc_00303B66:
    c.edi = Pop(c);  // 00303B66 pop edi
    c.ebp = Pop(c);  // 00303B67 pop ebp
    c.eax = 0u;  // 00303B68 xor eax, eax
    c.ebx = Pop(c);  // 00303B6A pop ebx
    return Ret(c);  // 00303B6B ret
}

// Ent_ClearAnimTree (00304E60): an entity handle: an actor's anim tree made when missing (AnimTree_Create), the "cannot change the animtree" text formatted when it differs, then the entity's tree (+0x254) cleared (0x2e8be0) and queued on the clear list 0x987074 (AnimTree_FlushClearLists, jumped to)
void Ent_ClearAnimTree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00304E60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304E64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304E66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304F43;  // 00304E70 jnl 0x00304F43
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304E76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304E7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00304F43;  // 00304E82 jnz 0x00304F43
    Push(c, c.esi);  // 00304E88 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00304E89 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00304F42;  // 00304E92 jz 0x00304F42
    c.eax = uint32_t(R8(c.esi));  // 00304E98 movzx eax, byte ptr [esi]
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;  // 00304E9B sub eax, 0x0B
    Push(c, c.edi);  // 00304E9E push edi
    if (ua != ub) {  // 00304E9F jz 0x00304EAC
        c.eax = c.eax - 0x2u;  // 00304EA1 sub eax, 0x02
        c.eax = R32(c.esi + 0x254u);  // 00304EA4 mov eax, [esi+0x254]
        goto loc_00304EDE;  // 00304EAA jmp 0x00304EDE
    }
    c.edi = R32(c.esi + 0x240u);  // 00304EAC mov edi, [esi+0x240]
    c.eax = R32(c.edi);  // 00304EB2 mov eax, [edi]
    c.ecx = R32(c.eax + 0x254u);  // 00304EB4 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 00304EBC jnz 0x00304ED6
        c.ecx = R32(0x987A90u);  // 00304EBE mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00304EC4 push ecx
        Push(c, c.eax);  // 00304EC5 push eax
        CallAt(c, 0x002C4A00, 0x00304ECB);  // 00304EC6 call 0x002C4A00
        c.edx = R32(c.edi);  // 00304ECB mov edx, [edi]
        c.esp = c.esp + 0x8u;  // 00304ECD add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00304ED0 mov [edx+0x254], eax
    }
    c.eax = R32(c.edi);  // 00304ED6 mov eax, [edi]
    c.eax = R32(c.eax + 0x254u);  // 00304ED8 mov eax, [eax+0x254]
loc_00304EDE:
    if (c.eax == R32(c.esi + 0x254u)) goto loc_00304F05;  // 00304EE4 jz 0x00304F05
    c.eax = R32(c.esi + 0x25Cu);  // 00304EE6 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 00304EEE jz 0x00304EF5
        c.eax = c.eax + 0x6u;  // 00304EF0 add eax, 0x06
        goto loc_00304EF7;  // 00304EF3 jmp 0x00304EF7
    }
    c.eax = 0u;  // 00304EF5 xor eax, eax
loc_00304EF7:
    Push(c, c.eax);  // 00304EF7 push eax
    Push(c, 0x831F78u);  // 00304EF8 push 0x831F78
    CallAt(c, 0x002A93D0, 0x00304F02);  // 00304EFD call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00304F02 add esp, 0x08
loc_00304F05:
    c.edi = R32(c.esi + 0x254u);  // 00304F05 mov edi, [esi+0x254]
    if (c.edi != 0) {  // 00304F0D jz 0x00304F41
        Push(c, c.esi);  // 00304F0F push esi
        W32(c.esi + 0x254u, 0x0u);  // 00304F10 mov dword ptr [esi+0x254], 0x00
        CallAt(c, 0x002E8BE0, 0x00304F1F);  // 00304F1A call 0x002E8BE0
        c.ecx = R32(0x987070u);  // 00304F1F mov ecx, [0x00987070]
        W32(c.ecx * 4 + 0x987074u, c.edi);  // 00304F25 mov [ecx*4+0x987074], edi
        c.eax = R32(0x987070u);  // 00304F2C mov eax, [0x00987070]
        c.esp = c.esp + 0x4u;  // 00304F31 add esp, 0x04
        c.eax = c.eax + 1u;  // 00304F34 inc eax
        c.edi = Pop(c);  // 00304F35 pop edi
        W32(0x987070u, c.eax);  // 00304F36 mov [0x00987070], eax
        c.esi = Pop(c);  // 00304F3B pop esi
        return Jump(c, 0x002CED30);  // 00304F3C jmp 0x002CED30
    }
    c.edi = Pop(c);  // 00304F41 pop edi
loc_00304F42:
    c.esi = Pop(c);  // 00304F42 pop esi
loc_00304F43:
    return Ret(c);  // 00304F43 ret
}

// Ent_CallWithNamesEmpty (00305630): an entity and a name: Ent_CallWithNames with an empty script string as the third name
void Ent_CallWithNamesEmpty(X86Context& c) {
    Push(c, c.ecx);  // 00305630 push ecx
    Push(c, 0x82DFEBu);  // 00305631 push 0x82DFEB
    c.ecx = c.esp + 0x4u;  // 00305636 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0030563F);  // 0030563A call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 0030563F mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00305643 mov edx, [esp+0x08]
    c.eax = c.esp;  // 00305647 lea eax, [esp]
    Push(c, c.eax);  // 0030564A push eax
    Push(c, c.ecx);  // 0030564B push ecx
    Push(c, c.edx);  // 0030564C push edx
    CallAt(c, 0x00305150, 0x00305652);  // 0030564D call 0x00305150
    c.esp = c.esp + 0xCu;  // 00305652 add esp, 0x0C
    c.ecx = c.esp;  // 00305655 lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x0030565D);  // 00305658 call 0x0011D640
    c.ecx = Pop(c);  // 0030565D pop ecx
    return Ret(c);  // 0030565E ret
}

// Ent_SetAnimRateEmpty (00305660): an entity and a value: Ent_SetAnimRate with an empty script string and two zeros
void Ent_SetAnimRateEmpty(X86Context& c) {
    Push(c, c.ecx);  // 00305660 push ecx
    Push(c, 0x82DFEBu);  // 00305661 push 0x82DFEB
    c.ecx = c.esp + 0x4u;  // 00305666 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0030566F);  // 0030566A call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 0030566F mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00305673 mov edx, [esp+0x08]
    Push(c, 0x0u);  // 00305677 push 0x00
    Push(c, 0x0u);  // 00305679 push 0x00
    c.eax = c.esp + 0x8u;  // 0030567B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0030567F push eax
    Push(c, c.ecx);  // 00305680 push ecx
    Push(c, c.edx);  // 00305681 push edx
    CallAt(c, 0x003051C0, 0x00305687);  // 00305682 call 0x003051C0
    c.esp = c.esp + 0x14u;  // 00305687 add esp, 0x14
    c.ecx = c.esp;  // 0030568A lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x00305692);  // 0030568D call 0x0011D640
    c.ecx = Pop(c);  // 00305692 pop ecx
    return Ret(c);  // 00305693 ret
}

// Ent_PlaySoundAlias (00305D80): an entity handle, a sound alias and a value: FXCmd_PlaySoundAliasMode7 on the entity; eax its result, -1 for an empty alias or bad handle
void Ent_PlaySoundAlias(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 00305D80 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 00305D84 mov eax, [eax]
    if (c.eax == 0) goto loc_00305D96;  // 00305D88 jz 0x00305D96
    c.edx = c.eax + 0x6u;  // 00305D8A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_00305D96;  // 00305D8F jz 0x00305D96
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_00305D9C;  // 00305D94 jnz 0x00305D9C
loc_00305D96:
    c.eax = 0xFFFFFFFFu;  // 00305D96 mov eax, 0xFFFFFFFF
    return Ret(c);  // 00305D9B ret
loc_00305D9C:
    c.ecx = R32(c.esp + 0x4u);  // 00305D9C mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305DA0 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305DA2 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305DD9;  // 00305DAC jnl 0x00305DD9
    Push(c, c.esi);  // 00305DAE push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00305DAF mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305DB6 shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00305DBB pop esi
    if (ua != ub) goto loc_00305DD9;  // 00305DBC jnz 0x00305DD9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305DBE mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305DD9;  // 00305DC7 jz 0x00305DD9
    c.ecx = R32(c.esp + 0xCu);  // 00305DC9 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00305DCD push ecx
    Push(c, c.edx);  // 00305DCE push edx
    Push(c, c.eax);  // 00305DCF push eax
    CallAt(c, 0x002A6880, 0x00305DD5);  // 00305DD0 call 0x002A6880
    c.esp = c.esp + 0xCu;  // 00305DD5 add esp, 0x0C
    return Ret(c);  // 00305DD8 ret
loc_00305DD9:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305DD9 or eax, 0xFFFFFFFF
    return Ret(c);  // 00305DDC ret
}

// Ent_PlaySoundWithNotify (00305E70): an entity handle, a sound alias, a value and a notify flag: on an entity without +0x3c4, G_SetSoundDoneNotify when asked and FXCmd_PlaySoundAliasAtPoint; eax its result, -1 otherwise
void Ent_PlaySoundWithNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305E70 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305E71 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305E75 mov eax, [edi]
    if (c.eax == 0) goto loc_00305E85;  // 00305E79 jz 0x00305E85
    c.eax = c.eax + 0x6u;  // 00305E7B add eax, 0x06
    if (c.eax == 0) goto loc_00305E85;  // 00305E7E jz 0x00305E85
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305E8A;  // 00305E83 jnz 0x00305E8A
loc_00305E85:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305E85 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305E88 pop edi
    return Ret(c);  // 00305E89 ret
loc_00305E8A:
    c.ecx = R32(c.esp + 0x8u);  // 00305E8A mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305E8E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305E90 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305E9A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305EF2;  // 00305E9B jnl 0x00305EF2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305E9D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305EA4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305EF2;  // 00305EA9 jnz 0x00305EF2
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305EAB mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305EF2;  // 00305EB4 jz 0x00305EF2
    c.eax = R32(c.esi + 0x3C4u);  // 00305EB6 mov eax, [esi+0x3C4]
    if (c.eax != 0) goto loc_00305EF2;  // 00305EBE jnz 0x00305EF2
    Push(c, c.ebx);  // 00305EC0 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00305EC1 mov ebx, [esp+0x1C]
    if (c.ebx != 0) {  // 00305EC7 jz 0x00305ED0
        c.eax = c.esi;  // 00305EC9 mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305ED0);  // 00305ECB call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305ED0 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305ED4 pop ebx
    if (ua != 0) {  // 00305ED5 jz 0x00305EDC
        c.eax = c.eax + 0x6u;  // 00305ED7 add eax, 0x06
        goto loc_00305EDE;  // 00305EDA jmp 0x00305EDE
    }
    c.eax = 0u;  // 00305EDC xor eax, eax
loc_00305EDE:
    c.ecx = R32(c.esp + 0x14u);  // 00305EDE mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00305EE2 push 0x00
    Push(c, c.ecx);  // 00305EE4 push ecx
    Push(c, c.eax);  // 00305EE5 push eax
    Push(c, c.esi);  // 00305EE6 push esi
    CallAt(c, 0x002A6740, 0x00305EEC);  // 00305EE7 call 0x002A6740
    c.esp = c.esp + 0x10u;  // 00305EEC add esp, 0x10
    c.esi = Pop(c);  // 00305EEF pop esi
    c.edi = Pop(c);  // 00305EF0 pop edi
    return Ret(c);  // 00305EF1 ret
loc_00305EF2:
    c.esi = Pop(c);  // 00305EF2 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305EF3 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305EF6 pop edi
    return Ret(c);  // 00305EF7 ret
}

// G_FindEntsByField280 (00307590): a value: G_FindEntsByField on field +0x280 (the caller's edi as out) around a scratch entity (G_InitGentity, G_FreeEntityContents); eax its result
void G_FindEntsByField280(X86Context& c) {
    Push(c, c.ebp);  // 00307590 push ebp
    c.ebp = c.esp;  // 00307591 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307593 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307596 sub esp, 0x46C
    Push(c, c.esi);  // 0030759C push esi
    Push(c, 0xFFFFFFFFu);  // 0030759D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030759F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x003075A8);  // 003075A3 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 003075A8 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 003075AB push eax
    Push(c, 0x280u);  // 003075AC push 0x280
    CallAt(c, 0x002F5CB0, 0x003075B6);  // 003075B1 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 003075B6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 003075B9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 003075BD mov esi, eax
    CallAt(c, 0x002EDA30, 0x003075C4);  // 003075BF call 0x002EDA30
    c.eax = c.esi;  // 003075C4 mov eax, esi
    c.esi = Pop(c);  // 003075C6 pop esi
    c.esp = c.ebp;  // 003075C7 mov esp, ebp
    c.ebp = Pop(c);  // 003075C9 pop ebp
    return Ret(c);  // 003075CA ret
}

// G_FindEntsByTargetname (00307610): the same on field +0x268 (the targetname's hash)
void G_FindEntsByTargetname(X86Context& c) {
    Push(c, c.ebp);  // 00307610 push ebp
    c.ebp = c.esp;  // 00307611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307616 sub esp, 0x46C
    Push(c, c.esi);  // 0030761C push esi
    Push(c, 0xFFFFFFFFu);  // 0030761D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030761F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x00307628);  // 00307623 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 00307628 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0030762B push eax
    Push(c, 0x268u);  // 0030762C push 0x268
    CallAt(c, 0x002F5CB0, 0x00307636);  // 00307631 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 00307636 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00307639 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0030763D mov esi, eax
    CallAt(c, 0x002EDA30, 0x00307644);  // 0030763F call 0x002EDA30
    c.eax = c.esi;  // 00307644 mov eax, esi
    c.esi = Pop(c);  // 00307646 pop esi
    c.esp = c.ebp;  // 00307647 mov esp, ebp
    c.ebp = Pop(c);  // 00307649 pop ebp
    return Ret(c);  // 0030764A ret
}

// G_FindEntsByField270 (00307650): the same on field +0x270
void G_FindEntsByField270(X86Context& c) {
    Push(c, c.ebp);  // 00307650 push ebp
    c.ebp = c.esp;  // 00307651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x46Cu;  // 00307656 sub esp, 0x46C
    Push(c, c.esi);  // 0030765C push esi
    Push(c, 0xFFFFFFFFu);  // 0030765D push 0xFFFFFFFF
    c.eax = c.esp + 0x14u;  // 0030765F lea eax, [esp+0x14]
    CallAt(c, 0x002D6BA0, 0x00307668);  // 00307663 call 0x002D6BA0
    c.eax = R32(c.ebp + 0x8u);  // 00307668 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0030766B push eax
    Push(c, 0x270u);  // 0030766C push 0x270
    CallAt(c, 0x002F5CB0, 0x00307676);  // 00307671 call 0x002F5CB0
    c.esp = c.esp + 0x8u;  // 00307676 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00307679 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0030767D mov esi, eax
    CallAt(c, 0x002EDA30, 0x00307684);  // 0030767F call 0x002EDA30
    c.eax = c.esi;  // 00307684 mov eax, esi
    c.esi = Pop(c);  // 00307686 pop esi
    c.esp = c.ebp;  // 00307687 mov esp, ebp
    c.ebp = Pop(c);  // 00307689 pop ebp
    return Ret(c);  // 0030768A ret
}

// Ent_PlayAnimNotifyNoFlag (00307CC0): seven arguments passed on to GScr_EntityPlayAnimNotify with a zero eighth
void Ent_PlayAnimNotifyNoFlag(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 00307CC0 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 00307CC4 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 00307CC8 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00307CCC push 0x00
    Push(c, c.eax);  // 00307CCE push eax
    c.eax = R32(c.esp + 0x18u);  // 00307CCF mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00307CD3 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00307CD4 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 00307CD8 push edx
    c.edx = R32(c.esp + 0x18u);  // 00307CD9 mov edx, [esp+0x18]
    Push(c, c.eax);  // 00307CDD push eax
    c.eax = R32(c.esp + 0x18u);  // 00307CDE mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00307CE2 push ecx
    Push(c, c.edx);  // 00307CE3 push edx
    Push(c, c.eax);  // 00307CE4 push eax
    CallAt(c, 0x00307460, 0x00307CEA);  // 00307CE5 call 0x00307460
    c.esp = c.esp + 0x20u;  // 00307CEA add esp, 0x20
    return Ret(c);  // 00307CED ret
}

// Ent_SetSightFlags (00308AF0): an entity handle and three bools: flags 0x10000000 and 0x8000000 of +0x2a4 set or cleared; with the third, the sentient's (+0x244) claimed node (+0x3c) released and an actor's +0x34 put off to 500 ms ahead
void Ent_SetSightFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308AF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308AF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308AF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308BAE;  // 00308B00 jnl 0x00308BAE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308B06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308B0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308BAE;  // 00308B12 jnz 0x00308BAE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308B18 mov eax, [eax*8+0x97A968]
    c.edx = 0u;  // 00308B1F xor edx, edx
    if (c.eax == c.edx) goto loc_00308BAE;  // 00308B23 jz 0x00308BAE
    ua = uint32_t(R8(c.esp + 0x8u)); ub = (c.edx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 00308B2D mov ecx, [eax+0x2A4]
    if (ua != ub) {  // 00308B33 jz 0x00308B3D
        c.ecx = c.ecx | 0x10000000u;  // 00308B35 or ecx, 0x10000000
        goto loc_00308B43;  // 00308B3B jmp 0x00308B43
    }
    c.ecx = c.ecx & 0xEFFFFFFFu;  // 00308B3D and ecx, 0xEFFFFFFF
loc_00308B43:
    W32(c.eax + 0x2A4u, c.ecx);  // 00308B43 mov [eax+0x2A4], ecx
    ua = uint32_t(R8(c.esp + 0xCu)); ub = (c.edx & 0xFF);
    c.ecx = R32(c.eax + 0x2A4u);  // 00308B4D mov ecx, [eax+0x2A4]
    if (ua != ub) {  // 00308B53 jz 0x00308B5D
        c.ecx = c.ecx | 0x8000000u;  // 00308B55 or ecx, 0x8000000
        goto loc_00308B63;  // 00308B5B jmp 0x00308B63
    }
    c.ecx = c.ecx & 0xF7FFFFFFu;  // 00308B5D and ecx, 0xF7FFFFFF
loc_00308B63:
    W32(c.eax + 0x2A4u, c.ecx);  // 00308B63 mov [eax+0x2A4], ecx
    if (uint32_t(R8(c.esp + 0x10u)) == (c.edx & 0xFF)) goto loc_00308BAE;  // 00308B6D jz 0x00308BAE
    c.eax = R32(c.eax + 0x244u);  // 00308B6F mov eax, [eax+0x244]
    c.ecx = R32(c.eax + 0x3Cu);  // 00308B75 mov ecx, [eax+0x3C]
    if (c.ecx == c.edx) goto loc_00308BAE;  // 00308B7A jz 0x00308BAE
    W16(c.ecx + 0x44u, uint16_t(uint32_t(R16(c.ecx + 0x44u)) - 1u));  // 00308B7C dec word ptr [ecx+0x44]
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    W32(c.eax + 0x40u, c.edx);  // 00308B84 mov [eax+0x40], edx
    W32(c.eax + 0x3Cu, c.edx);  // 00308B87 mov [eax+0x3C], edx
    if (ua != ub) goto loc_00308BAE;  // 00308B8A jnz 0x00308BAE
    c.eax = R32(c.eax);  // 00308B8C mov eax, [eax]
    c.eax = R32(c.eax + 0x240u);  // 00308B8E mov eax, [eax+0x240]
    if (c.eax == c.edx) goto loc_00308BAE;  // 00308B96 jz 0x00308BAE
    c.ecx = R32(0x98540Cu);  // 00308B98 mov ecx, [0x0098540C]
    c.edx = R32(c.eax + 0x34u);  // 00308B9E mov edx, [eax+0x34]
    c.ecx = c.ecx + 0x1F4u;  // 00308BA1 add ecx, 0x1F4
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_00308BAE;  // 00308BA9 jnl 0x00308BAE
    W32(c.eax + 0x34u, c.ecx);  // 00308BAB mov [eax+0x34], ecx
loc_00308BAE:
    return Ret(c);  // 00308BAE ret
}
}  // namespace

DECOMP_FUNC(00303260) { decomp::Ent_AttachToTagWithOffset(ctx); }
DECOMP_FUNC(00303400) { decomp::Ent_AttachToTagChecked(ctx); }
DECOMP_FUNC(00303980) { decomp::Ent_RotateRoll(ctx); }
DECOMP_FUNC(003039B0) { decomp::Ent_RotateYaw(ctx); }
DECOMP_FUNC(00303A10) { decomp::Ent_MoveZ(ctx); }
DECOMP_FUNC(00303A40) { decomp::Ent_MoveY(ctx); }
DECOMP_FUNC(00303A70) { decomp::Ent_MoveX(ctx); }
DECOMP_FUNC(00303AA0) { decomp::Ent_GetTagMatrixCached(ctx); }
DECOMP_FUNC(00304E60) { decomp::Ent_ClearAnimTree(ctx); }
DECOMP_FUNC(00305630) { decomp::Ent_CallWithNamesEmpty(ctx); }
DECOMP_FUNC(00305660) { decomp::Ent_SetAnimRateEmpty(ctx); }
DECOMP_FUNC(00305D80) { decomp::Ent_PlaySoundAlias(ctx); }
DECOMP_FUNC(00305E70) { decomp::Ent_PlaySoundWithNotify(ctx); }
DECOMP_FUNC(00307590) { decomp::G_FindEntsByField280(ctx); }
DECOMP_FUNC(00307610) { decomp::G_FindEntsByTargetname(ctx); }
DECOMP_FUNC(00307650) { decomp::G_FindEntsByField270(ctx); }
DECOMP_FUNC(00307CC0) { decomp::Ent_PlayAnimNotifyNoFlag(ctx); }
DECOMP_FUNC(00308AF0) { decomp::Ent_SetSightFlags(ctx); }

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

// Nop_002F5640 (002F5640): an empty function (ret)
void Nop_002F5640(X86Context& c) {
    return Ret(c);  // 002F5640 ret
}

// GameApi_ClearPair (002F5650): clears the two words at eax
void GameApi_ClearPair(X86Context& c) {
    W32(c.eax, 0x0u);  // 002F5650 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 002F5656 mov dword ptr [eax+0x04], 0x00
    return Ret(c);  // 002F565D ret
}

// ScrWait_SetDoneFlags (002F56E0): sets flags 0x08, 0x40 and 0x04 of the wait's +0x10
void ScrWait_SetDoneFlags(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002F56E0 mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x8u;  // 002F56E3 or ecx, 0x08
    W32(c.eax + 0x10u, c.ecx);  // 002F56E6 mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x40u;  // 002F56E9 or ecx, 0x40
    W32(c.eax + 0x10u, c.ecx);  // 002F56EC mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x4u;  // 002F56EF or ecx, 0x04
    W32(c.eax + 0x10u, c.ecx);  // 002F56F2 mov [eax+0x10], ecx
    return Ret(c);  // 002F56F5 ret
}

// ScrWait_SetEndedFlags (002F5700): sets flags 0x40 and 0x08 of the wait's +0x10
void ScrWait_SetEndedFlags(X86Context& c) {
    c.ecx = R32(c.eax + 0x10u);  // 002F5700 mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x40u;  // 002F5703 or ecx, 0x40
    W32(c.eax + 0x10u, c.ecx);  // 002F5706 mov [eax+0x10], ecx
    c.ecx = c.ecx | 0x8u;  // 002F5709 or ecx, 0x08
    W32(c.eax + 0x10u, c.ecx);  // 002F570C mov [eax+0x10], ecx
    return Ret(c);  // 002F570F ret
}

// Nop_002F5710 (002F5710): an empty function (ret)
void Nop_002F5710(X86Context& c) {
    return Ret(c);  // 002F5710 ret
}

// Nop_002F5720 (002F5720): an empty function (ret)
void Nop_002F5720(X86Context& c) {
    return Ret(c);  // 002F5720 ret
}

// Nop_002F5730 (002F5730): an empty function (ret)
void Nop_002F5730(X86Context& c) {
    return Ret(c);  // 002F5730 ret
}

// Nop_002F5740 (002F5740): an empty function (ret)
void Nop_002F5740(X86Context& c) {
    return Ret(c);  // 002F5740 ret
}

// Nop_002F5760 (002F5760): an empty function (ret)
void Nop_002F5760(X86Context& c) {
    return Ret(c);  // 002F5760 ret
}

// Nop_002F5770 (002F5770): an empty function (ret)
void Nop_002F5770(X86Context& c) {
    return Ret(c);  // 002F5770 ret
}

// Nop_002F5780 (002F5780): an empty function (ret)
void Nop_002F5780(X86Context& c) {
    return Ret(c);  // 002F5780 ret
}

// GameApi_GetTableEntry12 (002F57F0): the 12-byte entry eax of the table at [0x95f524]+4 (the first when out of range)
void GameApi_GetTableEntry12(X86Context& c) {
    c.ecx = R32(0x95F524u);  // 002F57F0 mov ecx, [0x0095F524]
    c.ecx = R32(c.ecx + 0x4u);  // 002F57F6 mov ecx, [ecx+0x04]
    if (c.eax >= R32(c.ecx)) {  // 002F57FB jb 0x002F57FF
        c.eax = 0u;  // 002F57FD xor eax, eax
    }
    c.edx = c.eax + c.eax * 2;  // 002F57FF lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x4u);  // 002F5802 mov eax, [ecx+0x04]
    c.eax = c.eax + c.edx * 4;  // 002F5805 lea eax, [eax+edx*4]
    return Ret(c);  // 002F5808 ret
}

// ScrField_GetEntityNumber2 (002F5B40): script field getter: the entity number (+0x224) of the entity the field holds, when it holds one
void ScrField_GetEntityNumber2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5B40 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002F5B44 mov eax, [eax]
    if (c.eax != 0) {  // 002F5B48 jz 0x002F5B56
        c.ecx = R32(c.eax + 0x224u);  // 002F5B4A mov ecx, [eax+0x224]
        c.edx = R32(c.esp + 0xCu);  // 002F5B50 mov edx, [esp+0x0C]
        W32(c.edx, c.ecx);  // 002F5B54 mov [edx], ecx
    }
    return Ret(c);  // 002F5B56 ret
}

// GameApi_NotifyEntityHashed (002F5D20): hashes a name and notifies the entity (+0x224) through the import table (+0x880)
void GameApi_NotifyEntityHashed(X86Context& c) {
    CallAt(c, 0x00292FE0, 0x002F5D25);  // 002F5D20 call 0x00292FE0
    c.ecx = R32(0x922EB8u);  // 002F5D25 mov ecx, [0x00922EB8]
    Push(c, c.ecx);  // 002F5D2B push ecx
    Push(c, c.ecx);  // 002F5D2C push ecx
    Push(c, c.ecx);  // 002F5D2D push ecx
    c.ecx = c.esp;  // 002F5D2E mov ecx, esp
    W32(c.ecx, 0x0u);  // 002F5D30 mov dword ptr [ecx], 0x00
    Push(c, c.ecx);  // 002F5D36 push ecx
    c.ecx = c.esp;  // 002F5D37 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002F5D39 mov dword ptr [ecx], 0x00
    c.ecx = R32(c.esp + 0x14u);  // 002F5D3F mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx + 0x224u);  // 002F5D43 mov ecx, [ecx+0x224]
    Push(c, c.ecx);  // 002F5D49 push ecx
    c.edx = c.esp;  // 002F5D4A mov edx, esp
    W32(c.edx, c.ecx);  // 002F5D4C mov [edx], ecx
    c.edx = R32(0x95F49Cu);  // 002F5D4E mov edx, [0x0095F49C]
    Push(c, c.eax);  // 002F5D54 push eax
    CallAt(c, R32(c.edx + 0x880u), 0x002F5D5B);  // 002F5D55 call [edx+0x880]
    c.esp = c.esp + 0x18u;  // 002F5D5B add esp, 0x18
    return Ret(c);  // 002F5D5E ret
}

// Ent_HasFlagBit299 (002FAC30): 1 when bit n of the entity's +0x299 is set, else 0
void Ent_HasFlagBit299(X86Context& c) {
    bool cf = false;  // the carry neg leaves for sbb
    c.ecx = R32(c.esp + 0x4u);  // 002FAC30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAC34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAC36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAC5B;  // 002FAC40 jnl 0x002FAC5B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAC42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAC49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAC5B;  // 002FAC4E jnz 0x002FAC5B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAC50 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FAC5E;  // 002FAC59 jnz 0x002FAC5E
loc_002FAC5B:
    SetLow8(c.eax, 0u);  // 002FAC5B xor al, al
    return Ret(c);  // 002FAC5D ret
loc_002FAC5E:
    c.ecx = R32(c.esp + 0x8u);  // 002FAC5E mov ecx, [esp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x299u)));  // 002FAC62 mov al, byte ptr [eax+0x299]
    c.edx = 0x1u;  // 002FAC68 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002FAC6D shl edx, cl
    SetLow8(c.eax, (c.eax & 0xFF) & (c.edx & 0xFF));  // 002FAC6F and al, dl
    cf = (c.eax & 0xFF) != 0;
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 002FAC71 neg al
    c.eax = cf ? 0xFFFFFFFFu : 0u;  // 002FAC73 sbb eax, eax
    c.eax = 0u - c.eax;  // 002FAC75 neg eax
    return Ret(c);  // 002FAC77 ret
}

// Ent_CountAttachedModels (002FAD20): the number of an entity's attached models (up to 7)
void Ent_CountAttachedModels(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAD20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAD24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAD26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAD4B;  // 002FAD30 jnl 0x002FAD4B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAD32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAD39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAD4B;  // 002FAD3E jnz 0x002FAD4B
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002FAD40 mov ecx, [eax*8+0x97A968]
    if (c.ecx != 0) goto loc_002FAD4E;  // 002FAD49 jnz 0x002FAD4E
loc_002FAD4B:
    c.eax = 0u;  // 002FAD4B xor eax, eax
    return Ret(c);  // 002FAD4D ret
loc_002FAD4E:
    c.eax = 0u;  // 002FAD4E xor eax, eax
    c.ecx = c.ecx + 0x3D8u;  // 002FAD50 add ecx, 0x3D8
loc_002FAD56:
    if (R32(c.ecx) != 0x0u) {  // 002FAD59 jz 0x002FAD64
        c.eax = c.eax + 1u;  // 002FAD5B inc eax
        c.ecx = c.ecx + 0x8u;  // 002FAD5C add ecx, 0x08
        if (int32_t(c.eax) < int32_t(0x7u)) goto loc_002FAD56;  // 002FAD62 jl 0x002FAD56
    }
    return Ret(c);  // 002FAD64 ret
}
}  // namespace
DECOMP_FUNC(002F5640) { decomp::Nop_002F5640(ctx); }
DECOMP_FUNC(002F5650) { decomp::GameApi_ClearPair(ctx); }
DECOMP_FUNC(002F56E0) { decomp::ScrWait_SetDoneFlags(ctx); }
DECOMP_FUNC(002F5700) { decomp::ScrWait_SetEndedFlags(ctx); }
DECOMP_FUNC(002F5710) { decomp::Nop_002F5710(ctx); }
DECOMP_FUNC(002F5720) { decomp::Nop_002F5720(ctx); }
DECOMP_FUNC(002F5730) { decomp::Nop_002F5730(ctx); }
DECOMP_FUNC(002F5740) { decomp::Nop_002F5740(ctx); }
DECOMP_FUNC(002F5760) { decomp::Nop_002F5760(ctx); }
DECOMP_FUNC(002F5770) { decomp::Nop_002F5770(ctx); }
DECOMP_FUNC(002F5780) { decomp::Nop_002F5780(ctx); }
DECOMP_FUNC(002F57F0) { decomp::GameApi_GetTableEntry12(ctx); }
DECOMP_FUNC(002F5B40) { decomp::ScrField_GetEntityNumber2(ctx); }
DECOMP_FUNC(002F5D20) { decomp::GameApi_NotifyEntityHashed(ctx); }
DECOMP_FUNC(002FAC30) { decomp::Ent_HasFlagBit299(ctx); }
DECOMP_FUNC(002FAD20) { decomp::Ent_CountAttachedModels(ctx); }

// ---- from a1_r29.cpp ----
// Agent 1, round 29: small functions from 0x120000 to 0x12A670, the mission script code of the first missions:
// empty script callbacks, unwind funclets that release script strings, script field defaults and tests (keys added
// to an entity's script table with an undefined value when missing), turret and flak helpers (fire while alive,
// wait for "turret_fire"), waits for "trigger" and other names (0x11E750), small vector builders and the getters
// and setters of the tank tuning globals at 0x8CD3F8..0x8CD4DC.
// Names follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where it names
// them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Script strings hold a pointer to their rep,
// whose text starts at +6. Calls through the script interface (the function pointers at 0x922150..0x922F00) are
// indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r29(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r29(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r29(c, 0));
    x87_pop(c);
}
}  // namespace

// Ent_SetModelAndMove (001201F0): sets model key 0xF9ED2681 on the entity (0x922188) then moves it to the given vector (0x922794, zero speeds)
void Ent_SetModelAndMove(X86Context& c) {
    Push(c, c.esi);  // 001201F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001201F1 mov esi, [esp+0x08]
    Push(c, 0xF9ED2681u);  // 001201F5 push 0xF9ED2681
    Push(c, c.esi);  // 001201FA push esi
    CallAt(c, R32(0x922188u), 0x00120201);  // 001201FB call [0x00922188]
    c.eax = R32(c.esp + 0x20u);  // 00120201 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 00120205 push 0x00
    Push(c, 0x0u);  // 00120207 push 0x00
    Push(c, c.eax);  // 00120209 push eax
    c.ecx = c.esp + 0x20u;  // 0012020A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0012020E push ecx
    Push(c, c.esi);  // 0012020F push esi
    CallAt(c, R32(0x922794u), 0x00120216);  // 00120210 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00120216 add esp, 0x1C
    c.esi = Pop(c);  // 00120219 pop esi
    return Ret(c);  // 0012021A ret
}

// Ent_ShowOrHide (00120580): calls 0x9228B4 (flag set) or 0x9228B8 (clear) on the entity
void Ent_ShowOrHide(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00120580 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) != 0) {  // 00120586 jz 0x00120597
        c.eax = R32(c.esp + 0x4u);  // 00120588 mov eax, [esp+0x04]
        Push(c, c.eax);  // 0012058C push eax
        CallAt(c, R32(0x9228B4u), 0x00120593);  // 0012058D call [0x009228B4]
        c.esp = c.esp + 0x4u;  // 00120593 add esp, 0x04
        return Ret(c);  // 00120596 ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 00120597 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0012059B push ecx
    CallAt(c, R32(0x9228B8u), 0x001205A2);  // 0012059C call [0x009228B8]
    c.ecx = Pop(c);  // 001205A2 pop ecx
    return Ret(c);  // 001205A3 ret
}

// Ent_DeleteOnSkill3 (00120B00): deletes the entity (0x922540) when g_gameskill equals "3"
void Ent_DeleteOnSkill3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00120B00 push 0xFFFFFFFF
    Push(c, 0x36B1ECu);  // 00120B02 push 0x36B1EC
    c.eax = R32(c.fs_base);  // 00120B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00120B0D push eax
    W32(c.fs_base, c.esp);  // 00120B0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00120B15 push ecx
    Push(c, c.ebx);  // 00120B16 push ebx
    c.eax = c.esp + 0x4u;  // 00120B17 lea eax, [esp+0x04]
    Push(c, 0x832FECu);  // 00120B1B push 0x832FEC
    Push(c, c.eax);  // 00120B20 push eax
    CallAt(c, 0x0011A6B0, 0x00120B26);  // 00120B21 call 0x0011A6B0
    Push(c, 0x8398E0u);  // 00120B26 push 0x8398E0
    Push(c, c.eax);  // 00120B2B push eax
    W32(c.esp + 0x20u, 0x0u);  // 00120B2C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x00120B39);  // 00120B34 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120B39 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00120B3C lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120B40 mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00120B42 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00120B4F);  // 00120B4A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00120B51 pop ebx
    if (ua != 0) {  // 00120B52 jz 0x00120B62
        c.ecx = R32(c.esp + 0x14u);  // 00120B54 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00120B58 push ecx
        CallAt(c, R32(0x922540u), 0x00120B5F);  // 00120B59 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00120B5F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 00120B62 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00120B66 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00120B6D add esp, 0x10
    return Ret(c);  // 00120B70 ret
}

// Trigger_WaitThenRun (00120FB0): waits for "trigger" (0x11E750) then runs 0x1A7A00 on the script value from 0x192B20
void Trigger_WaitThenRun(X86Context& c) {
    Push(c, c.ecx);  // 00120FB0 push ecx
    Push(c, c.esi);  // 00120FB1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00120FB2 mov esi, [esp+0x0C]
    Push(c, 0x83AA58u);  // 00120FB6 push 0x83AA58
    Push(c, c.ecx);  // 00120FBB push ecx
    c.eax = c.esp;  // 00120FBC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00120FBE mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00120FC2 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00120FC9);  // 00120FC4 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 00120FC9 add esp, 0x04
    c.eax = c.esp;  // 00120FCC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00120FCE mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00120FD2 mov [eax], esi
    CallAt(c, 0x00192B20, 0x00120FD9);  // 00120FD4 call 0x00192B20
    c.ecx = c.esp;  // 00120FD9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00120FDB mov [esp+0x10], esp
    Push(c, c.eax);  // 00120FDF push eax
    CallAt(c, 0x0011D5E0, 0x00120FE5);  // 00120FE0 call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x00120FEA);  // 00120FE5 call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 00120FEA add esp, 0x04
    c.esi = Pop(c);  // 00120FED pop esi
    c.ecx = Pop(c);  // 00120FEE pop ecx
    return Ret(c);  // 00120FEF ret
}

// Trigger_Wait (00120FF0): waits for "trigger" (0x11E750) on the entity
void Trigger_Wait(X86Context& c) {
    Push(c, 0x83AA58u);  // 00120FF0 push 0x83AA58
    Push(c, c.ecx);  // 00120FF5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00120FF6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00120FFA mov eax, esp
    W32(c.eax, c.ecx);  // 00120FFC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00121003);  // 00120FFE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00121003 add esp, 0x08
    return Ret(c);  // 00121006 ret
}

// Ent_NotifyExplode (00122440): sends "explode" to the entity (0x9221A4)
void Ent_NotifyExplode(X86Context& c) {
    Push(c, c.ecx);  // 00122440 push ecx
    c.eax = c.esp;  // 00122441 lea eax, [esp]
    Push(c, 0x824310u);  // 00122444 push 0x824310
    Push(c, c.eax);  // 00122449 push eax
    CallAt(c, 0x0011D890, 0x0012244F);  // 0012244A call 0x0011D890
    c.ecx = R32(c.eax);  // 0012244F mov ecx, [eax]
    c.edx = R32(c.esp + 0x10u);  // 00122451 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 00122455 push ecx
    Push(c, c.edx);  // 00122456 push edx
    CallAt(c, R32(0x9221A4u), 0x0012245D);  // 00122457 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0012245D add esp, 0x14
    return Ret(c);  // 00122460 ret
}

// Ent_EndSequence (001225B0): sets health 1 (0x922B94), waits for 0x831F60 (0x11E750) and sends "end_sequence"
void Ent_EndSequence(X86Context& c) {
    Push(c, c.esi);  // 001225B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001225B1 mov esi, [esp+0x0C]
    Push(c, 0x1u);  // 001225B5 push 0x01
    Push(c, c.esi);  // 001225B7 push esi
    CallAt(c, R32(0x922B94u), 0x001225BE);  // 001225B8 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 001225BE add esp, 0x08
    Push(c, 0x831F60u);  // 001225C1 push 0x831F60
    Push(c, c.ecx);  // 001225C6 push ecx
    c.eax = c.esp;  // 001225C7 mov eax, esp
    W32(c.eax, c.esi);  // 001225C9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001225D0);  // 001225CB call 0x0011E750
    c.eax = c.esp + 0x14u;  // 001225D0 lea eax, [esp+0x14]
    Push(c, 0x824364u);  // 001225D4 push 0x824364
    Push(c, c.eax);  // 001225D9 push eax
    CallAt(c, 0x0011D890, 0x001225DF);  // 001225DA call 0x0011D890
    c.ecx = R32(c.eax);  // 001225DF mov ecx, [eax]
    c.edx = R32(c.esp + 0x18u);  // 001225E1 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 001225E5 push ecx
    Push(c, c.edx);  // 001225E6 push edx
    CallAt(c, R32(0x9221A4u), 0x001225ED);  // 001225E7 call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 001225ED add esp, 0x18
    c.esi = Pop(c);  // 001225F0 pop esi
    return Ret(c);  // 001225F1 ret
}

// Ent_RestoreHealthOnDamage (00122A60): while health (0x922B90) is above 0: wait for "damage" and restore the saved health (0x922B94)
void Ent_RestoreHealthOnDamage(X86Context& c) {
    Push(c, c.esi);  // 00122A60 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122A61 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00122A65 push edi
    Push(c, c.esi);  // 00122A66 push esi
    CallAt(c, R32(0x922B90u), 0x00122A6D);  // 00122A67 call [0x00922B90]
    Push(c, c.esi);  // 00122A6D push esi
    c.edi = c.eax;  // 00122A6E mov edi, eax
    CallAt(c, R32(0x922B90u), 0x00122A76);  // 00122A70 call [0x00922B90]
    c.ecx = 0u;  // 00122A76 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00122A78 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00122A7D setnle cl
    c.eax = c.ecx;  // 00122A80 mov eax, ecx
    if (c.eax == 0) goto loc_00122ABC;  // 00122A84 jz 0x00122ABC
loc_00122A86:
    Push(c, 0x836254u);  // 00122A86 push 0x836254
    Push(c, c.ecx);  // 00122A8B push ecx
    c.eax = c.esp;  // 00122A8C mov eax, esp
    W32(c.eax, c.esi);  // 00122A8E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00122A95);  // 00122A90 call 0x0011E750
    Push(c, c.esi);  // 00122A95 push esi
    CallAt(c, R32(0x922B90u), 0x00122A9C);  // 00122A96 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00122A9C add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00122AA1 jle 0x00122AAE
        Push(c, c.edi);  // 00122AA3 push edi
        Push(c, c.esi);  // 00122AA4 push esi
        CallAt(c, R32(0x922B94u), 0x00122AAB);  // 00122AA5 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 00122AAB add esp, 0x08
    }
    Push(c, c.esi);  // 00122AAE push esi
    CallAt(c, R32(0x922B90u), 0x00122AB5);  // 00122AAF call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122AB5 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00122A86;  // 00122ABA jnle 0x00122A86
loc_00122ABC:
    c.edi = Pop(c);  // 00122ABC pop edi
    c.esi = Pop(c);  // 00122ABD pop esi
    return Ret(c);  // 00122ABE ret
}

// Ent_Delete_122CF0 (00122CF0): a tail jump to the entity delete (0x922540)
void Ent_Delete_122CF0(X86Context& c) {
    return Jump(c, R32(0x922540u));  // 00122CF0 jmp [0x00922540]
}

// Ent_MoveAndRandomRotate (00123F00): moves the entity (0x922794) and rotates it (0x9227B0) one way or the other by a random roll
void Ent_MoveAndRandomRotate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00123F00 push 0xFFFFFFFF
    Push(c, 0x36B4A6u);  // 00123F02 push 0x36B4A6
    c.eax = R32(c.fs_base);  // 00123F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00123F0D push eax
    W32(c.fs_base, c.esp);  // 00123F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00123F15 push ecx
    Push(c, c.esi);  // 00123F16 push esi
    Push(c, c.ecx);  // 00123F17 push ecx
    c.eax = c.esp + 0x2Cu;  // 00123F18 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00123F1C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00123F1E mov [esp+0x08], esp
    Push(c, c.eax);  // 00123F22 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00123F23 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00123F30);  // 00123F2B call 0x0011D5E0
    c.esi = R32(c.esp + 0x1Cu);  // 00123F30 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00123F34 push esi
    CallAt(c, R32(0x922B54u), 0x00123F3B);  // 00123F35 call [0x00922B54]
    Push(c, 0x0u);  // 00123F3B push 0x00
    Push(c, 0x3E4CCCCDu);  // 00123F3D push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00123F42 push 0x3E4CCCCD
    c.ecx = c.esp + 0x30u;  // 00123F47 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00123F4B push ecx
    Push(c, c.esi);  // 00123F4C push esi
    CallAt(c, R32(0x922794u), 0x00123F53);  // 00123F4D call [0x00922794]
    Push(c, 0x41F00000u);  // 00123F53 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x00123F5E);  // 00123F58 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r29(c, 0); ST_a1_r29(c, 0) = x87_prec(c, (d - s)); }  // 00123F5E fsub [0x0083EF10]
    Push(c, 0xAu);  // 00123F64 push 0x0A
    FstpF_a1_r29(c, c.esp + 0x28u);  // 00123F66 fstp [esp+0x28]
    CallAt(c, R32(0x92222Cu), 0x00123F70);  // 00123F6A call [0x0092222C]
    c.esp = c.esp + 0x24u;  // 00123F70 add esp, 0x24
    ua = c.eax; ub = 0x5u;
    Push(c, 0x0u);  // 00123F76 push 0x00
    Push(c, 0x3E4CCCCDu);  // 00123F78 push 0x3E4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00123F7D push 0x3E4CCCCD
    if (int32_t(ua) < int32_t(ub)) {  // 00123F82 jnl 0x00123F8B
        c.edx = R32(c.esp + 0x10u);  // 00123F84 mov edx, [esp+0x10]
        Push(c, c.edx);  // 00123F88 push edx
        goto loc_00123F90;  // 00123F89 jmp 0x00123F90
    }
    c.eax = R32(c.esp + 0x10u);  // 00123F8B mov eax, [esp+0x10]
    Push(c, c.eax);  // 00123F8F push eax
loc_00123F90:
    Push(c, c.esi);  // 00123F90 push esi
    CallAt(c, R32(0x9227B0u), 0x00123F97);  // 00123F91 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 00123F97 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00123F9A lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00123F9E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00123FAB);  // 00123FA6 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00123FAB mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00123FAF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00123FB6 pop esi
    c.esp = c.esp + 0x10u;  // 00123FB7 add esp, 0x10
    return Ret(c);  // 00123FBA ret
}

// Ent_SpawnTimed (00124CF0): calls 0x1A0940 with model 0x6279A34 and the given time (10000 when none)
void Ent_SpawnTimed(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 00124CF0 mov ecx, [esp+0x0C]
    if (c.ecx == R32(0x922EC0u)) {  // 00124CFA jnz 0x00124D01
        c.ecx = 0x2710u;  // 00124CFC mov ecx, 0x2710
    }
    c.edx = R32(c.esp + 0x4u);  // 00124D01 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00124D05 push ecx
    c.eax = c.esp;  // 00124D06 mov eax, esp
    W32(c.eax, 0x0u);  // 00124D08 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 00124D0E push ecx
    c.eax = c.esp;  // 00124D0F mov eax, esp
    W32(c.eax, 0x0u);  // 00124D11 mov dword ptr [eax], 0x00
    c.eax = 0x6279A34u;  // 00124D17 mov eax, 0x6279A34
    Push(c, c.eax);  // 00124D1C push eax
    Push(c, c.ecx);  // 00124D1D push ecx
    c.eax = c.esp;  // 00124D1E mov eax, esp
    Push(c, c.ecx);  // 00124D20 push ecx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00124D21 cvtsi2ss xmm0, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00124D25 mov ecx, [esp+0x1C]
    W32(c.eax, c.xmm[0].u[0]);  // 00124D29 movss [eax], xmm0
    c.eax = c.esp;  // 00124D2D mov eax, esp
    W32(c.eax, c.ecx);  // 00124D2F mov [eax], ecx
    Push(c, c.ecx);  // 00124D31 push ecx
    c.eax = c.esp;  // 00124D32 mov eax, esp
    W32(c.eax, c.edx);  // 00124D34 mov [eax], edx
    CallAt(c, 0x001A0940, 0x00124D3B);  // 00124D36 call 0x001A0940
    c.esp = c.esp + 0x18u;  // 00124D3B add esp, 0x18
    return Ret(c);  // 00124D3E ret
}

// Ent_DeleteAndCount (00125060): deletes the entity when 0x922214 says so and decrements the level count at +0x508
void Ent_DeleteAndCount(X86Context& c) {
    Push(c, c.esi);  // 00125060 push esi
    c.esi = R32(c.esp + 0x8u);  // 00125061 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00125065 push esi
    CallAt(c, R32(0x922214u), 0x0012506C);  // 00125066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012506C add esp, 0x04
    if (c.eax != 0) {  // 00125071 jz 0x0012508F
        Push(c, c.esi);  // 00125073 push esi
        CallAt(c, R32(0x922540u), 0x0012507A);  // 00125074 call [0x00922540]
        c.eax = R32(0x922EE0u);  // 0012507A mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x508u);  // 0012507F mov ecx, [eax+0x508]
        c.esp = c.esp + 0x4u;  // 00125085 add esp, 0x04
        c.ecx = c.ecx - 1u;  // 00125088 dec ecx
        W32(c.eax + 0x508u, c.ecx);  // 00125089 mov [eax+0x508], ecx
    }
    c.esi = Pop(c);  // 0012508F pop esi
    return Ret(c);  // 00125090 ret
}

// Ent_SetModelAndAdjustOrigin (00128360): sets model key 0x6730AE8, gets the origin (0x922B20), adjusts it (0x121420) and sets it back (0x922B24)
void Ent_SetModelAndAdjustOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00128360 sub esp, 0x18
    Push(c, c.esi);  // 00128363 push esi
    c.esi = R32(c.esp + 0x20u);  // 00128364 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 00128368 push 0x6730AE8
    Push(c, c.esi);  // 0012836D push esi
    CallAt(c, R32(0x922188u), 0x00128374);  // 0012836E call [0x00922188]
    c.eax = c.esp + 0x18u;  // 00128374 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00128378 push esi
    Push(c, c.eax);  // 00128379 push eax
    CallAt(c, R32(0x922B20u), 0x00128380);  // 0012837A call [0x00922B20]
    c.edx = R32(c.eax);  // 00128380 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00128382 add esp, 0x04
    c.ecx = c.esp;  // 00128385 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128387 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00128389 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0012838C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0012838F mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00128392 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00128393 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00128396 mov eax, esp
    c.ecx = c.esp + 0x14u;  // 00128398 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0012839C push ecx
    W32(c.eax, c.esi);  // 0012839D mov [eax], esi
    CallAt(c, 0x00121420, 0x001283A4);  // 0012839F call 0x00121420
    c.eax = R32(c.esp + 0x18u);  // 001283A4 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001283A8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001283AC add esp, 0x08
    c.edx = c.esp;  // 001283AF mov edx, esp
    W32(c.edx, c.eax);  // 001283B1 mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 001283B3 mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 001283B7 mov [edx+0x04], ecx
    Push(c, c.esi);  // 001283BA push esi
    W32(c.edx + 0x8u, c.eax);  // 001283BB mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001283C4);  // 001283BE call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 001283C4 add esp, 0x10
    c.esi = Pop(c);  // 001283C7 pop esi
    c.esp = c.esp + 0x18u;  // 001283C8 add esp, 0x18
    return Ret(c);  // 001283CB ret
}

// Ent_GetPosAndRun (00128640): reads a vector from the entity (0x92261C) and passes it on to 0x121CC0
void Ent_GetPosAndRun(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00128640 push 0xFFFFFFFF
    Push(c, 0x36B759u);  // 00128642 push 0x36B759
    c.eax = R32(c.fs_base);  // 00128647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012864D push eax
    W32(c.fs_base, c.esp);  // 0012864E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00128655 sub esp, 0x0C
    Push(c, c.esi);  // 00128658 push esi
    LoadSS(c, 0, R32(0x922EB8u));  // 00128659 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x20u);  // 00128661 mov esi, [esp+0x20]
    c.eax = c.esp + 0x2Cu;  // 00128665 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00128669 push eax
    c.ecx = c.esp + 0x8u;  // 0012866A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012866E push ecx
    Push(c, c.esi);  // 0012866F push esi
    W32(c.esp + 0x24u, 0x0u);  // 00128670 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00128678 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012867E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00128684 movss [esp+0x18], xmm0
    CallAt(c, R32(0x92261Cu), 0x00128690);  // 0012868A call [0x0092261C]
    c.eax = R32(c.esp + 0x10u);  // 00128690 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00128694 mov ecx, [esp+0x14]
    c.edx = c.esp;  // 00128698 mov edx, esp
    W32(c.edx, c.eax);  // 0012869A mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 0012869C mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 001286A0 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 001286A3 mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 001286A7 push ecx
    Push(c, c.ecx);  // 001286A8 push ecx
    W32(c.edx + 0x8u, c.eax);  // 001286A9 mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x38u);  // 001286AC mov edx, [esp+0x38]
    c.eax = c.esp;  // 001286B0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001286B2 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001286B6 push ecx
    W32(c.eax, c.edx);  // 001286B7 mov [eax], edx
    c.eax = c.esp;  // 001286B9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001286BB mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001286BF mov [eax], esi
    CallAt(c, 0x00121CC0, 0x001286C6);  // 001286C1 call 0x00121CC0
    c.esp = c.esp + 0x18u;  // 001286C6 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 001286C9 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001286CD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001286DA);  // 001286D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 001286DA mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 001286DE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001286E5 pop esi
    c.esp = c.esp + 0x18u;  // 001286E6 add esp, 0x18
    return Ret(c);  // 001286E9 ret
}

// Ent_SetHealthDefault600 (001286F0): sets health (0x922B94) to the given value, 600 when zero
void Ent_SetHealthDefault600(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001286F0 mov eax, [esp+0x08]
    if (c.eax == R32(0x922EC0u)) {  // 001286FA jnz 0x0012870A
        W32(c.esp + 0x8u, 0x258u);  // 001286FC mov dword ptr [esp+0x08], 0x258
        return Jump(c, R32(0x922B94u));  // 00128704 jmp [0x00922B94]
    }
    W32(c.esp + 0x8u, c.eax);  // 0012870A mov [esp+0x08], eax
    return Jump(c, R32(0x922B94u));  // 0012870E jmp [0x00922B94]
}

// Ent_Call123670 (00128EB0): forwards its arguments to 0x123670 with the flag 1
void Ent_Call123670(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00128EB0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00128EB4 push ecx
    c.eax = c.esp;  // 00128EB5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00128EB7 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00128EBA mov eax, [esp+0x18]
    Push(c, c.eax);  // 00128EBE push eax
    c.eax = R32(c.esp + 0x14u);  // 00128EBF mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 00128EC3 sub esp, 0x0C
    c.ecx = c.esp;  // 00128EC6 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128EC8 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00128ECA mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 00128ECE mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00128ED1 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00128ED2 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 00128ED5 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00128ED9 mov eax, esp
    W32(c.eax, c.ecx);  // 00128EDB mov [eax], ecx
    CallAt(c, 0x00123670, 0x00128EE2);  // 00128EDD call 0x00123670
    c.esp = c.esp + 0x18u;  // 00128EE2 add esp, 0x18
    return Ret(c);  // 00128EE5 ret
}

// Ent_Call123900 (00128EF0): forwards its arguments to 0x123900 with the flag 1
void Ent_Call123900(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00128EF0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00128EF4 push ecx
    c.eax = c.esp;  // 00128EF5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00128EF7 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00128EFA mov eax, [esp+0x18]
    Push(c, c.eax);  // 00128EFE push eax
    c.eax = R32(c.esp + 0x14u);  // 00128EFF mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 00128F03 sub esp, 0x0C
    c.ecx = c.esp;  // 00128F06 mov ecx, esp
    W32(c.ecx, c.edx);  // 00128F08 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 00128F0A mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 00128F0E mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00128F11 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00128F12 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 00128F15 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00128F19 mov eax, esp
    W32(c.eax, c.ecx);  // 00128F1B mov [eax], ecx
    CallAt(c, 0x00123900, 0x00128F22);  // 00128F1D call 0x00123900
    c.esp = c.esp + 0x18u;  // 00128F22 add esp, 0x18
    return Ret(c);  // 00128F25 ret
}
}  // namespace
DECOMP_FUNC(001201F0) { decomp::Ent_SetModelAndMove(ctx); }
DECOMP_FUNC(00120580) { decomp::Ent_ShowOrHide(ctx); }
DECOMP_FUNC(00120B00) { decomp::Ent_DeleteOnSkill3(ctx); }
DECOMP_FUNC(00120FB0) { decomp::Trigger_WaitThenRun(ctx); }
DECOMP_FUNC(00120FF0) { decomp::Trigger_Wait(ctx); }
DECOMP_FUNC(00122440) { decomp::Ent_NotifyExplode(ctx); }
DECOMP_FUNC(001225B0) { decomp::Ent_EndSequence(ctx); }
DECOMP_FUNC(00122A60) { decomp::Ent_RestoreHealthOnDamage(ctx); }
DECOMP_FUNC(00122CF0) { decomp::Ent_Delete_122CF0(ctx); }
DECOMP_FUNC(00123F00) { decomp::Ent_MoveAndRandomRotate(ctx); }
DECOMP_FUNC(00124CF0) { decomp::Ent_SpawnTimed(ctx); }
DECOMP_FUNC(00125060) { decomp::Ent_DeleteAndCount(ctx); }
DECOMP_FUNC(00128360) { decomp::Ent_SetModelAndAdjustOrigin(ctx); }
DECOMP_FUNC(00128640) { decomp::Ent_GetPosAndRun(ctx); }
DECOMP_FUNC(001286F0) { decomp::Ent_SetHealthDefault600(ctx); }
DECOMP_FUNC(00128EB0) { decomp::Ent_Call123670(ctx); }
DECOMP_FUNC(00128EF0) { decomp::Ent_Call123900(ctx); }

// ---- from a1_r32.cpp ----
// Agent 1, round 32: small functions from 0x140090 to 0x15FEF0, more of the first missions' script code: script
// field slot getters and setters, vehicle set ups (the class name, health by skill, functor threads), script thread
// starts, and small callbacks that find an entity by name or forward undefined values to a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Ent_SetHealth300StartLoop13A830 (00142FF0): sets health 300 (0x922B94) and starts 0x13A830 as a script thread on the entity (0x11A910)
void Ent_SetHealth300StartLoop13A830(X86Context& c) {
    Push(c, c.esi);  // 00142FF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00142FF1 mov esi, [esp+0x08]
    Push(c, 0x12Cu);  // 00142FF5 push 0x12C
    Push(c, c.esi);  // 00142FFA push esi
    CallAt(c, R32(0x922B94u), 0x00143001);  // 00142FFB call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00143001 add esp, 0x04
    c.eax = c.esp;  // 00143004 mov eax, esp
    Push(c, 0x13A830u);  // 00143006 push 0x13A830
    Push(c, 0x0u);  // 0014300B push 0x00
    Push(c, 0x0u);  // 0014300D push 0x00
    Push(c, 0x0u);  // 0014300F push 0x00
    Push(c, 0x0u);  // 00143011 push 0x00
    W32(c.eax, c.esi);  // 00143013 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014301A);  // 00143015 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014301A add esp, 0x18
    c.esi = Pop(c);  // 0014301D pop esi
    return Ret(c);  // 0014301E ret
}

// Ent_SetHealth300StartLoop13AAA0 (00143430): sets health 300 (0x922B94) and starts 0x13AAA0 as a script thread on the entity (0x11A910)
void Ent_SetHealth300StartLoop13AAA0(X86Context& c) {
    Push(c, c.esi);  // 00143430 push esi
    c.esi = R32(c.esp + 0x8u);  // 00143431 mov esi, [esp+0x08]
    Push(c, 0x12Cu);  // 00143435 push 0x12C
    Push(c, c.esi);  // 0014343A push esi
    CallAt(c, R32(0x922B94u), 0x00143441);  // 0014343B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00143441 add esp, 0x04
    c.eax = c.esp;  // 00143444 mov eax, esp
    Push(c, 0x13AAA0u);  // 00143446 push 0x13AAA0
    Push(c, 0x0u);  // 0014344B push 0x00
    Push(c, 0x0u);  // 0014344D push 0x00
    Push(c, 0x0u);  // 0014344F push 0x00
    Push(c, 0x0u);  // 00143451 push 0x00
    W32(c.eax, c.esi);  // 00143453 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014345A);  // 00143455 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014345A add esp, 0x18
    c.esi = Pop(c);  // 0014345D pop esi
    return Ret(c);  // 0014345E ret
}

// Ent_SetHealthRandStart14D0A0 (0014EFC0): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0(X86Context& c) {
    Push(c, c.esi);  // 0014EFC0 push esi
    Push(c, 0x3E8u);  // 0014EFC1 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0014EFCC);  // 0014EFC6 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0014EFCC mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 0014EFD0 add eax, 0x1F4
    Push(c, c.eax);  // 0014EFD5 push eax
    Push(c, c.esi);  // 0014EFD6 push esi
    CallAt(c, R32(0x922B94u), 0x0014EFDD);  // 0014EFD7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0014EFDD add esp, 0x08
    c.eax = c.esp;  // 0014EFE0 mov eax, esp
    Push(c, 0x14D0A0u);  // 0014EFE2 push 0x14D0A0
    Push(c, 0x0u);  // 0014EFE7 push 0x00
    Push(c, 0x0u);  // 0014EFE9 push 0x00
    Push(c, 0x0u);  // 0014EFEB push 0x00
    Push(c, 0x0u);  // 0014EFED push 0x00
    W32(c.eax, c.esi);  // 0014EFEF mov [eax], esi
    CallAt(c, 0x0011A910, 0x0014EFF6);  // 0014EFF1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0014EFF6 add esp, 0x18
    c.esi = Pop(c);  // 0014EFF9 pop esi
    return Ret(c);  // 0014EFFA ret
}

// Ent_SetHealthRandIfUndefStart14D0A0 (001506D0): when health (0x922B90) is undefined, sets it to 500 to 1499, then starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandIfUndefStart14D0A0(X86Context& c) {
    Push(c, c.esi);  // 001506D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001506D1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001506D5 push esi
    CallAt(c, R32(0x922B90u), 0x001506DC);  // 001506D6 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 001506DC mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 001506E2 add esp, 0x04
    if (c.eax == c.ecx) {  // 001506E7 jnz 0x00150704
        Push(c, 0x3E8u);  // 001506E9 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x001506F4);  // 001506EE call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 001506F4 add eax, 0x1F4
        Push(c, c.eax);  // 001506F9 push eax
        Push(c, c.esi);  // 001506FA push esi
        CallAt(c, R32(0x922B94u), 0x00150701);  // 001506FB call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 00150701 add esp, 0x0C
    }
    Push(c, c.ecx);  // 00150704 push ecx
    c.eax = c.esp;  // 00150705 mov eax, esp
    Push(c, 0x14D0A0u);  // 00150707 push 0x14D0A0
    Push(c, 0x0u);  // 0015070C push 0x00
    Push(c, 0x0u);  // 0015070E push 0x00
    Push(c, 0x0u);  // 00150710 push 0x00
    Push(c, 0x0u);  // 00150712 push 0x00
    W32(c.eax, c.esi);  // 00150714 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015071B);  // 00150716 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015071B add esp, 0x18
    c.esi = Pop(c);  // 0015071E pop esi
    return Ret(c);  // 0015071F ret
}

// Ent_SetHealthRandStart14D0A0_2 (00150890): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0_2(X86Context& c) {
    Push(c, c.esi);  // 00150890 push esi
    Push(c, 0x3E8u);  // 00150891 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0015089C);  // 00150896 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0015089C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 001508A0 add eax, 0x1F4
    Push(c, c.eax);  // 001508A5 push eax
    Push(c, c.esi);  // 001508A6 push esi
    CallAt(c, R32(0x922B94u), 0x001508AD);  // 001508A7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 001508AD add esp, 0x08
    c.eax = c.esp;  // 001508B0 mov eax, esp
    Push(c, 0x14D0A0u);  // 001508B2 push 0x14D0A0
    Push(c, 0x0u);  // 001508B7 push 0x00
    Push(c, 0x0u);  // 001508B9 push 0x00
    Push(c, 0x0u);  // 001508BB push 0x00
    Push(c, 0x0u);  // 001508BD push 0x00
    W32(c.eax, c.esi);  // 001508BF mov [eax], esi
    CallAt(c, 0x0011A910, 0x001508C6);  // 001508C1 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001508C6 add esp, 0x18
    c.esi = Pop(c);  // 001508C9 pop esi
    return Ret(c);  // 001508CA ret
}

// Ent_SetHealth2500Start14D0A0 (00151200): sets health 2500 (0x922B94) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealth2500Start14D0A0(X86Context& c) {
    Push(c, c.esi);  // 00151200 push esi
    c.esi = R32(c.esp + 0x8u);  // 00151201 mov esi, [esp+0x08]
    Push(c, 0x9C4u);  // 00151205 push 0x9C4
    Push(c, c.esi);  // 0015120A push esi
    CallAt(c, R32(0x922B94u), 0x00151211);  // 0015120B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00151211 add esp, 0x04
    c.eax = c.esp;  // 00151214 mov eax, esp
    Push(c, 0x14D0A0u);  // 00151216 push 0x14D0A0
    Push(c, 0x0u);  // 0015121B push 0x00
    Push(c, 0x0u);  // 0015121D push 0x00
    Push(c, 0x0u);  // 0015121F push 0x00
    Push(c, 0x0u);  // 00151221 push 0x00
    W32(c.eax, c.esi);  // 00151223 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015122A);  // 00151225 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015122A add esp, 0x18
    c.esi = Pop(c);  // 0015122D pop esi
    return Ret(c);  // 0015122E ret
}

// Ent_SetHealthRandStart14D0A0_3 (00151230): sets health 500 to 1499 (0x92222C) and starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandStart14D0A0_3(X86Context& c) {
    Push(c, c.esi);  // 00151230 push esi
    Push(c, 0x3E8u);  // 00151231 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0015123C);  // 00151236 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0015123C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 00151240 add eax, 0x1F4
    Push(c, c.eax);  // 00151245 push eax
    Push(c, c.esi);  // 00151246 push esi
    CallAt(c, R32(0x922B94u), 0x0015124D);  // 00151247 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0015124D add esp, 0x08
    c.eax = c.esp;  // 00151250 mov eax, esp
    Push(c, 0x14D0A0u);  // 00151252 push 0x14D0A0
    Push(c, 0x0u);  // 00151257 push 0x00
    Push(c, 0x0u);  // 00151259 push 0x00
    Push(c, 0x0u);  // 0015125B push 0x00
    Push(c, 0x0u);  // 0015125D push 0x00
    W32(c.eax, c.esi);  // 0015125F mov [eax], esi
    CallAt(c, 0x0011A910, 0x00151266);  // 00151261 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00151266 add esp, 0x18
    c.esi = Pop(c);  // 00151269 pop esi
    return Ret(c);  // 0015126A ret
}

// Ent_SetHealthRandIfUndefStart14D0A0_2 (00152970): when health (0x922B90) is undefined, sets it to 500 to 1499, then starts 0x14D0A0 as a script thread on the entity
void Ent_SetHealthRandIfUndefStart14D0A0_2(X86Context& c) {
    Push(c, c.esi);  // 00152970 push esi
    c.esi = R32(c.esp + 0x8u);  // 00152971 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00152975 push esi
    CallAt(c, R32(0x922B90u), 0x0015297C);  // 00152976 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 0015297C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00152982 add esp, 0x04
    if (c.eax == c.ecx) {  // 00152987 jnz 0x001529A4
        Push(c, 0x3E8u);  // 00152989 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x00152994);  // 0015298E call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 00152994 add eax, 0x1F4
        Push(c, c.eax);  // 00152999 push eax
        Push(c, c.esi);  // 0015299A push esi
        CallAt(c, R32(0x922B94u), 0x001529A1);  // 0015299B call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 001529A1 add esp, 0x0C
    }
    Push(c, c.ecx);  // 001529A4 push ecx
    c.eax = c.esp;  // 001529A5 mov eax, esp
    Push(c, 0x14D0A0u);  // 001529A7 push 0x14D0A0
    Push(c, 0x0u);  // 001529AC push 0x00
    Push(c, 0x0u);  // 001529AE push 0x00
    Push(c, 0x0u);  // 001529B0 push 0x00
    Push(c, 0x0u);  // 001529B2 push 0x00
    W32(c.eax, c.esi);  // 001529B4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x001529BB);  // 001529B6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001529BB add esp, 0x18
    c.esi = Pop(c);  // 001529BE pop esi
    return Ret(c);  // 001529BF ret
}
}  // namespace
DECOMP_FUNC(00142FF0) { decomp::Ent_SetHealth300StartLoop13A830(ctx); }
DECOMP_FUNC(00143430) { decomp::Ent_SetHealth300StartLoop13AAA0(ctx); }
DECOMP_FUNC(0014EFC0) { decomp::Ent_SetHealthRandStart14D0A0(ctx); }
DECOMP_FUNC(001506D0) { decomp::Ent_SetHealthRandIfUndefStart14D0A0(ctx); }
DECOMP_FUNC(00150890) { decomp::Ent_SetHealthRandStart14D0A0_2(ctx); }
DECOMP_FUNC(00151200) { decomp::Ent_SetHealth2500Start14D0A0(ctx); }
DECOMP_FUNC(00151230) { decomp::Ent_SetHealthRandStart14D0A0_3(ctx); }
DECOMP_FUNC(00152970) { decomp::Ent_SetHealthRandIfUndefStart14D0A0_2(ctx); }

// ---- from a1_r33.cpp ----
// Agent 1, round 33: small functions from 0x160010 to 0x17A440, more of the first missions' script code: calls
// that fill a callee's missing arguments with the undefined values (0x922EA4..0x922EC0) or the level's values,
// effect origins ("script_origin" named "_fx_creation"), vehicle set ups, level checks and thread starts, and the
// script functor's constructor and run.
// Named from what the code does; a wrapper is named after the callee it fills in for.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Ent_PlaceAndRun171450 (001714E0): sets the entity's origin (0x922B24), runs Ent_SetModelAndAdjustOrigin (0x128360) and then 0x171450
void Ent_PlaceAndRun171450(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 001714E0 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 001714E4 mov edx, [esp+0x10]
    Push(c, c.esi);  // 001714E8 push esi
    c.esi = R32(c.esp + 0x8u);  // 001714E9 mov esi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 001714ED sub esp, 0x0C
    c.eax = c.esp;  // 001714F0 mov eax, esp
    W32(c.eax, c.ecx);  // 001714F2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x24u);  // 001714F4 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 001714F8 mov [eax+0x04], edx
    Push(c, c.esi);  // 001714FB push esi
    W32(c.eax + 0x8u, c.ecx);  // 001714FC mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00171505);  // 001714FF call [0x00922B24]
    c.esp = c.esp + 0xCu;  // 00171505 add esp, 0x0C
    c.eax = c.esp;  // 00171508 mov eax, esp
    W32(c.eax, c.esi);  // 0017150A mov [eax], esi
    CallAt(c, 0x00128360, 0x00171511);  // 0017150C call 0x00128360
    c.edx = R32(c.esp + 0x10u);  // 00171511 mov edx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00171515 add esp, 0x04
    Push(c, c.edx);  // 00171518 push edx
    Push(c, c.ecx);  // 00171519 push ecx
    c.eax = c.esp;  // 0017151A mov eax, esp
    W32(c.eax, c.esi);  // 0017151C mov [eax], esi
    CallAt(c, 0x00171450, 0x00171523);  // 0017151E call 0x00171450
    c.esp = c.esp + 0x8u;  // 00171523 add esp, 0x08
    c.esi = Pop(c);  // 00171526 pop esi
    return Ret(c);  // 00171527 ret
}
}  // namespace
DECOMP_FUNC(001714E0) { decomp::Ent_PlaceAndRun171450(ctx); }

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

// G_EmptyUnused_2481C0 (002481C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2481C0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248420 (00248420): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248420(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248430 (00248430): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248430(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248440 (00248440): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248440(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248B20 (00248B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B20(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248B30 (00248B30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B30(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BC0 (00248BC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BC0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BD0 (00248BD0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BD0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BE0 (00248BE0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BE0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BF0 (00248BF0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BF0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248C00 (00248C00): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248C00(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E70 (00248E70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E70(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E80 (00248E80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E80(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E90 (00248E90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E90(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_24A040 (0024A040): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_24A040(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_24B8F0 (0024B8F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_24B8F0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A8090 (002A8090): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8090(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A80A0 (002A80A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A80A0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A8280 (002A8280): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8280(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2AF660 (002AF660): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2AF660(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2AF690 (002AF690): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2AF690(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2C0033 (002C0033): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2C0033(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002481C0) { decomp::G_EmptyUnused_2481C0(ctx); }
DECOMP_FUNC(00248420) { decomp::G_EmptyUnused_248420(ctx); }
DECOMP_FUNC(00248430) { decomp::G_EmptyUnused_248430(ctx); }
DECOMP_FUNC(00248440) { decomp::G_EmptyUnused_248440(ctx); }
DECOMP_FUNC(00248B20) { decomp::G_EmptyUnused_248B20(ctx); }
DECOMP_FUNC(00248B30) { decomp::G_EmptyUnused_248B30(ctx); }
DECOMP_FUNC(00248BC0) { decomp::G_EmptyUnused_248BC0(ctx); }
DECOMP_FUNC(00248BD0) { decomp::G_EmptyUnused_248BD0(ctx); }
DECOMP_FUNC(00248BE0) { decomp::G_EmptyUnused_248BE0(ctx); }
DECOMP_FUNC(00248BF0) { decomp::G_EmptyUnused_248BF0(ctx); }
DECOMP_FUNC(00248C00) { decomp::G_EmptyUnused_248C00(ctx); }
DECOMP_FUNC(00248E70) { decomp::G_EmptyUnused_248E70(ctx); }
DECOMP_FUNC(00248E80) { decomp::G_EmptyUnused_248E80(ctx); }
DECOMP_FUNC(00248E90) { decomp::G_EmptyUnused_248E90(ctx); }
DECOMP_FUNC(0024A040) { decomp::G_EmptyUnused_24A040(ctx); }
DECOMP_FUNC(0024B8F0) { decomp::G_EmptyUnused_24B8F0(ctx); }
DECOMP_FUNC(002A8090) { decomp::G_EmptyUnused_2A8090(ctx); }
DECOMP_FUNC(002A80A0) { decomp::G_EmptyUnused_2A80A0(ctx); }
DECOMP_FUNC(002A8280) { decomp::G_EmptyUnused_2A8280(ctx); }
DECOMP_FUNC(002AF660) { decomp::G_EmptyUnused_2AF660(ctx); }
DECOMP_FUNC(002AF690) { decomp::G_EmptyUnused_2AF690(ctx); }
DECOMP_FUNC(002C0033) { decomp::G_EmptyUnused_2C0033(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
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
inline double& ST_a3_r13(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r13(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r13(c, 0));
    x87_pop(c);
}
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

// G_SpawnLightColor (00258220): the light (default 100) and color (default 1 1 1) spawn keys packed into a colour
// word (each channel times 255, the light times 0.25, at most 255) for the entity (in: ESI)
void G_SpawnLightColor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(0x98E440u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83B07Cu;
        W32(0x98E440u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00258243);
        W32(0x98E43Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B074u;
        W32(0x98E440u, c.ebx);
        CallAt(c, 0x00292FE0, 0x00258260);
        W32(0x98E438u, c.eax);
    }
    c.edx = R32(0x98E43Cu);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x42C80000u);
    CallAt(c, 0x00249DA0, 0x0025827A);
    LoadSS(c, 0, R32(0x83EB20u));
    c.ebx = c.eax;
    c.eax = R32(0x98E438u);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp + 0x18u;
    c.edi = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00249CD0, 0x002582AB);
    if (c.ebx == 0) {
        if (c.eax == 0) goto loc_00258343;
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));
    LoadSS(c, 0, R32(0x83EB8Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edi = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edi) > int32_t(0xFFu)) {
        c.edi = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.edx) > int32_t(0xFFu)) {
        c.edx = 0xFFu;
    }
    LoadSS(c, 1, R32(c.esp + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    if (int32_t(c.ecx) > int32_t(0xFFu)) {
        c.ecx = 0xFFu;
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    if (int32_t(c.eax) > int32_t(0xFFu)) {
        c.eax = 0xFFu;
    }
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.ecx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edx;
    c.eax = c.eax << 8u;
    c.eax = c.eax | c.edi;
    W32(c.esi + 0xA8u, c.eax);
loc_00258343:
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x40u;
    W32(c.esi + 0x33Cu, 0x5u);
    if ((ua & ub) == 0) {
        W32(c.esi + 0x330u, 0x1u);
    }
    c.edi = c.esi;
    W8(c.esi + 0x298u, uint8_t(0x7u));
    W32(c.esi + 0xD4u, 0x80u);
    W8(c.esi, uint8_t(0x4u));
    CallAt(c, 0x002D7FE0, 0x0025837B);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esi + 0x14u, 0x0u);
    c.ecx = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.ecx);
    c.edx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.edx);
    c.eax = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.eax);
    SetHigh8(c.eax, LahfOf(fa, fb));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = Pop(c);
    c.ebx = Pop(c);
    if (!EvenParity(ua & ub)) {
        LoadSS(c, 0, R32(0x83EB90u));
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);
    }
    c.eax = uint32_t(sse_cvtt(F(c.esi + 0x2FCu)));
    ua = c.eax;
    W32(c.esi + 0x40u, c.eax);
    if (int32_t(ua) <= 0) {
        W32(c.esi + 0x40u, 0x1u);
    }
    c.eax = R32(c.esi + 0x40u);
    W32(c.esi + 0x324u, c.eax);
    W32(c.esi + 0x320u, c.eax);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// G_VehicleGetScriptTagOrigin (0025A810): the origin of a vehicle's script tag (the index argument, name hash
// 0x9886F8): the bone of the entity's model (DObj_GetBoneIndex), "Script vehicle [%s] needs [%s]" when missing; the
// tag's position copied out, scaled for a type-2 vehicle (in: EBX)
void G_VehicleGetScriptTagOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x18u;
    c.eax = R32(c.ebx + 0x248u);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
    c.eax = R32(c.ebx + 0x22Cu);
    c.edx = R32(c.ecx * 4 + 0x950A28u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.edx);
    if (ua != 0) {
        c.ecx = R32(c.ebp + 0x8u);
        c.esi = R32(c.ecx * 4 + 0x9886F8u);
        CallAt(c, 0x0023AEA0, 0x0025A84E);
        c.esi = c.eax;
        if (int32_t(c.esi) < 0) goto loc_0025A885;
        c.edi = c.ebx;
        CallAt(c, 0x002D7210, 0x0025A85B);
        c.eax = R32(c.ebx + 0x22Cu);
        c.ecx = R32(c.eax + 0x20u);
        if (c.ecx != 0) goto loc_0025A871;
        c.eax = 0u;
        goto loc_0025A87C;
    }
    c.esi = c.esi | 0xFFFFFFFFu;
    goto loc_0025A885;
loc_0025A871:
    c.edx = uint32_t(R8(c.eax + 0x60u));
    c.edx = c.edx << 6u;
    c.eax = c.edx + c.ecx * 1 + 0x30u;
loc_0025A87C:
    c.edi = c.esi;
    c.edi = c.edi << 6u;
    c.edi = c.edi + c.eax;
    if (c.edi != 0) goto loc_0025A8B1;
loc_0025A885:
    c.eax = R32(c.ebx + 0x264u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        goto loc_0025A896;
    }
    c.eax = 0u;
loc_0025A896:
    c.ecx = R32(c.ebp + 0x8u);
    c.edx = R32(c.ecx * 4 + 0x8DAEA0u);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, 0x83A0ECu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025A8AE);
    c.esp = c.esp + 0x10u;
loc_0025A8B1:
    c.ecx = R32(c.edi + 0x30u);
    c.eax = R32(c.ebp + 0xCu);
    W32(c.eax, c.ecx);
    c.edx = R32(c.edi + 0x34u);
    W32(c.eax + 0x4u, c.edx);
    c.ecx = R32(c.edi + 0x38u);
    W32(c.eax + 0x8u, c.ecx);
    if (uint32_t(R8(c.ebx + 0x297u)) != 0x2u) goto loc_0025A94B;
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.ecx = R32(c.esp + 0xCu);
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
    c.xmm[1] = c.xmm[0];
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }
    c.xmm[2] = c.xmm[0];
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.ecx + 0x1B0u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x10u));
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0025A94B;
    x87_push(c, double(F(c.esp + 0x10u)));
    { ST_a3_r13(c, 0) = x87_prec(c, std::sqrt(ST_a3_r13(c, 0))); }
    FstpF_a3_r13(c, c.esp + 0xCu);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }
    c.xmm[1] = c.xmm[0];
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 1, R32(c.ecx + 0x1B0u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBA8u);
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
loc_0025A94B:
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_VehiclePopOut (0025BA30): the player (argument) popped out of the vehicle it uses ("G_VehiclePopOut: Popout
// disabled" unless flag 0x100000): unlinked, moved to the vehicle's tag_player or tag_popout (by flag 0x400000), and
// linked to it; an error when the tag is missing or the link fails
void G_VehiclePopOut(X86Context& c) {
    c.esp = c.esp - 0x40u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x48u);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x23Cu);
    Push(c, 0x839FB0u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025BA4B);
    c.eax = R32(c.edi + 0xC0u);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0x100000u) == 0) goto loc_0025BB56;
    c.edx = R32(c.ebp + 0x1A0u);
    if (c.edx == 0) goto loc_0025BB56;
    Push(c, c.ebx);
    c.ecx = c.edx;
    Push(c, c.esi);
    c.ecx = c.ecx & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0025BA96;
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.ebx) goto loc_0025BA96;
    c.esi = R32(c.ecx * 8 + 0x97A968u);
loc_0025BA96:
    c.ecx = R32(c.esi + 0x1A0u);
    if (c.ecx == 0) goto loc_0025BB54;
    if ((R32(c.esi + 0x134u) & 0x200000u) != 0) goto loc_0025BB54;
    if ((c.eax & 0x400000u) != 0) {
        c.eax = c.eax & 0xFFBFFFFFu;
        W32(c.edi + 0xC0u, c.eax);
        c.eax = R32(c.esi + 0x248u);
        c.ebx = R32(c.eax + 0x2B0u);
        c.edi = 0x838A54u;
        goto loc_0025BAF5;
    }
    c.eax = c.eax | 0x400000u;
    W32(c.edi + 0xC0u, c.eax);
    c.ecx = R32(c.esi + 0x248u);
    c.ebx = R32(c.ecx + 0x2B8u);
    c.edi = 0x839FD4u;
loc_0025BAF5:
    if (int32_t(c.ebx) < 0) {
        Push(c, c.edi);
        Push(c, 0x839F70u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0025BB06);
        c.esp = c.esp + 0xCu;
    }
    c.eax = c.ebp;
    CallAt(c, 0x002B7900, 0x0025BB10);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    Push(c, c.ebx);
    Push(c, c.esi);
    CallAt(c, 0x002E3780, 0x0025BB1C);
    c.ecx = c.esp + 0x4Cu;
    c.eax = c.ebp;
    CallAt(c, 0x0024EEC0, 0x0025BB27);
    Push(c, 0x82EEC0u);
    Push(c, 0x82EEC0u);
    Push(c, c.esi);
    SetLow8(c.eax, 0u);
    c.ecx = c.edi;
    c.edx = c.ebp;
    CallAt(c, 0x002E44B0, 0x0025BB3D);
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) goto loc_0025BB54;
    Push(c, c.edi);
    Push(c, 0x839F3Cu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0025BB51);
    c.esp = c.esp + 0xCu;
loc_0025BB54:
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0025BB56:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00258220) { decomp::G_SpawnLightColor(ctx); }
DECOMP_FUNC(0025A810) { decomp::G_VehicleGetScriptTagOrigin(ctx); }
DECOMP_FUNC(0025BA30) { decomp::G_VehiclePopOut(ctx); }

// ---- from a3_r15.cpp ----
// File system, cvar, command buffer, game spawn and asset loading functions with loops (batch r15),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r15.h, autotest.py) and in play where reached.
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

// G_LoadVehicleFiles (0024F590): the vehicle count (0x95E228) cleared and every VEHICLEFILE asset of the current
// zone run through the vehicle file parser (0x24DF70) by the asset walker (0x24820) (in: ECX)
void G_LoadVehicleFiles(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    c.edx = 0x83A00Cu;
    c.eax = c.edx;
    Push(c, c.edi);
    W16(0x95E228u, uint16_t(0x0u));
    W8(c.esp + 0x8u, uint8_t(0x0u));
    c.esi = 0x24DF70u;
    c.edi = c.eax + 0x1u;
loc_0024F5B0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0024F5B0;
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.esp = c.esp - 0xCu;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.eax = c.eax - c.edi;
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(0x95F5D4u);
    c.edx = c.esp + 0x18u;
    W32(c.ecx + 0x8u, c.esi);
    c.ecx = R32(0x95F638u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    CallAt(c, 0x00024820, 0x0024F5E4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_LoadLocDmgTables (00250780): every LOCDMGTABLE asset of the current zone run through the location damage table
// parser (0x24E980) by the asset walker (0x24820) (in: ECX)
void G_LoadLocDmgTables(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    c.edx = 0x83B9ACu;
    c.eax = c.edx;
    Push(c, c.edi);
    W8(c.esp + 0x8u, uint8_t(0x0u));
    c.esi = 0x24E980u;
    c.edi = c.eax + 0x1u;
loc_00250797:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_00250797;
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.esp = c.esp - 0xCu;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.eax = c.eax - c.edi;
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(0x95F5D4u);
    c.edx = c.esp + 0x18u;
    W32(c.ecx + 0x8u, c.esi);
    c.ecx = R32(0x95F638u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    CallAt(c, 0x00024820, 0x002507CB);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024F590) { decomp::G_LoadVehicleFiles(ctx); }
DECOMP_FUNC(00250780) { decomp::G_LoadLocDmgTables(ctx); }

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

// G_VehicleSpawnRecord (00260330): best name from what it does (the vehicle spawn's record set up, called from
// SP_script_vehicle): the entity's vehicle record (+0x248), else the first free one of the pool (0x95F694, 0x340
// bytes each, count 0x986000; "Hit max vehicles: Tell MikeA" when none) cleared and set up (vehicle def by name
// 0x2487D0, 0x25DAF0, Vehicle_InitRecord); unless the argument is set its collision map's model (0x24C2C0) taken and
// SV_SetBrushModel run, contents 0x800000 (0xA00000 with spawn flag 1); a vehicle whose def is type 3 flagged
// 0x200000 once and listed (0x960070, at most 32) (in: EAX)
void G_VehicleSpawnRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebx = R32(c.esi + 0x248u);
    ua = c.ebx;
    Push(c, c.edi);
    if (ua != 0) goto loc_00260386;
    c.edx = uint32_t(R16(0x986000u));
    c.ecx = 0u;
    if (int32_t(c.edx) <= 0) goto loc_00260370;
    c.edi = R32(0x95F694u);
    c.eax = 0u;
loc_00260354:
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x340u));
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    c.eax = R32(c.ebx + 0x170u);
    if (c.eax == 0) goto loc_00260370;
    c.ecx = c.ecx + 1u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00260354;
loc_00260370:
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    if (c.eax != c.edx) goto loc_00260386;
    Push(c, 0x839FECu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x00260383);
    c.esp = c.esp + 0x8u;
loc_00260386:
    c.eax = 0u;
    c.ecx = 0xD0u;
    c.edi = c.ebx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = R32(c.esp + 0x10u);
    W32(c.ebx + 0x1CCu, c.eax);
    W32(c.ebx + 0x204u, c.eax);
    W32(c.ebx + 0x208u, c.eax);
    W32(c.ebx + 0x200u, 0x1u);
    CallAt(c, 0x002487D0, 0x002603B6);
    c.ecx = c.esi;
    c.edi = c.eax;
    CallAt(c, 0x0025DAF0, 0x002603BF);
    Push(c, c.edi);
    c.eax = c.ebx;
    c.ecx = c.esi;
    CallAt(c, 0x0025A600, 0x002603C9);
    c.eax = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_0026041B;
    c.ecx = R32(c.esi + 0x258u);
    c.eax = R32(c.ecx + 0x48u);
    Push(c, c.eax);
    CallAt(c, 0x0024C2C0, 0x002603E3);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0026041B;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0026041B;
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002603FE);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);
    if ((ua & ub) == 0) goto loc_0026041B;
    W32(c.esi + 0x134u, 0xA00000u);
loc_0026041B:
    c.eax = R32(c.esi + 0x248u);
    if (c.eax == 0) goto loc_00260473;
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
    c.eax = R32(c.edx * 4 + 0x950A28u);
    if (c.eax == 0) goto loc_00260473;
    if (uint32_t(R16(c.eax + 0x20u)) != 0x3u) goto loc_00260473;
    c.eax = R32(c.esi + 0x2A4u);
    if ((c.eax & 0x200000u) != 0) goto loc_00260473;
    c.eax = c.eax | 0x200000u;
    W32(c.esi + 0x2A4u, c.eax);
    c.eax = R32(0x960070u);
    ua = c.eax; ub = 0x20u;
    c.esi = R32(c.esi + 0x224u);
    if (int32_t(ua) >= int32_t(ub)) goto loc_00260473;
    W32(c.eax * 4 + 0x960074u, c.esi);
    W32(0x960070u, R32(0x960070u) + 1u);
loc_00260473:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00260330) { decomp::G_VehicleSpawnRecord(ctx); }

// ---- from a3_r7.cpp ----
// Small actor, game and online helpers in 0x200000-0x22FFFF (batch r7),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r7.h, autotest.py) and in play where reached.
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

// G_StartEntityAnimBlend (00204EC0): the anim blend of an entity's object (esi, its entity at +0): the entity's anim
// tree made when missing (0x2C4A00 over the anims at 0x987A90), the goal weights of the two anims (+0x214, +0x218,
// from the arguments) cleared, the first anim (+0x210) set to full weight (0x2CF090), the blend values (+0x220,
// +0x224) cleared, the start time (+0x21C) set and the blend marked running (+0x204) (in: ESI)
void G_StartEntityAnimBlend(X86Context& c) {
    c.eax = R32(c.esi);
    c.ecx = R32(c.eax + 0x254u);
    if (c.ecx == 0) {
        c.ecx = R32(0x987A90u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x002C4A00, 0x00204ED9);
        c.edx = R32(c.esi);
        c.esp = c.esp + 0x8u;
        W32(c.edx + 0x254u, c.eax);
    }
    c.eax = R32(c.esi);
    c.ecx = R32(c.esp + 0x4u);
    c.edx = R32(c.esp + 0xCu);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x254u);
    c.eax = R32(c.esp + 0xCu);
    W32(c.esi + 0x214u, c.eax);
    c.eax = (c.eax & 0xFFFF);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.edi);
    W32(c.esi + 0x210u, c.ecx);
    W32(c.esi + 0x218u, c.edx);
    CallAt(c, 0x002C3E60, 0x00204F17);
    c.eax = R32(c.esi + 0x218u);
    c.ecx = (c.eax & 0xFFFF);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x002C3E60, 0x00204F29);
    c.eax = uint32_t(R16(c.esi + 0x210u));
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, 0x0u);
    Push(c, 0x3F800000u);
    Push(c, c.edi);
    CallAt(c, 0x002CF090, 0x00204F48);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x220u, c.xmm[0].u[0]);
    W32(c.esi + 0x224u, c.xmm[0].u[0]);
    c.edx = R32(0x98540Cu);
    c.esp = c.esp + 0x34u;
    W32(c.esi + 0x21Cu, c.edx);
    W32(c.esi + 0x204u, 0x1u);
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00204EC0) { decomp::G_StartEntityAnimBlend(ctx); }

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

// G_ThinkRandomInterval (0024C5E0): an entity's (the argument) time stamp (+0x384) moved to the level time once that
// passes it plus +0x38C, 500 and a random 0..999 ms; with bit 2 of +0x2A0 set its origin is put through +0x2E0 and
// back
void G_ThinkRandomInterval(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x4u;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    if ((ua & ub) != 0) {
        CallAt(c, 0x001EFCC0, 0x0024C605);
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
        c.ecx = 0x3E8u;
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24C60B, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24C60B, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24C60B, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
        LoadSS(c, 1, R32(c.esp + 0x8u));
        c.xmm[0].f[0] = float(int32_t(c.edx));
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x38Cu);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBECu);
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024C6E2;
        c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
        W32(c.esi + 0x384u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x140u));
        LoadSS(c, 1, R32(c.esi + 0x144u));
        LoadSS(c, 2, R32(c.esi + 0x148u));
        c.edx = R32(c.esi + 0x2E0u);
        W32(c.esi + 0x140u, c.edx);
        c.eax = R32(c.esi + 0x2E4u);
        W32(c.esi + 0x144u, c.eax);
        c.ecx = R32(c.esi + 0x2E8u);
        W32(c.esi + 0x148u, c.ecx);
        W32(c.esi + 0x140u, c.xmm[0].u[0]);
        W32(c.esi + 0x144u, c.xmm[1].u[0]);
        W32(c.esi + 0x148u, c.xmm[2].u[0]);
        c.esi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x001EFCC0, 0x0024C6A3);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.ecx = 0x3E8u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24C6A9, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24C6A9, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24C6A9, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    LoadSS(c, 1, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x38Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBECu);
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024C6E2;
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));
    W32(c.esi + 0x384u, c.xmm[0].u[0]);
loc_0024C6E2:
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024C5E0) { decomp::G_ThinkRandomInterval(ctx); }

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

// Res_ClearBody (002A8170): the 0x63 words at eax+4 cleared (in: EAX)
void Res_ClearBody(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.edi = c.edi + 0x4u;
    c.ecx = 0x63u;
    c.eax = 0u;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// G_AddNotifyByName (002B6F60): a name (edx) hashed (Com_HashKeyNoCase) and a notify callback added for it
// (G_EntityAddNotifyCallback) with the arguments (ret 8)
void G_AddNotifyByName(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.ecx);
    c.esi = c.esp;
    CallAt(c, 0x00292FE0, 0x002B6F69);
    W32(c.esi, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    CallAt(c, 0x002B6EA0, 0x002B6F79);
    c.esi = Pop(c);
    return Ret(c, 0x8);
}

// G_GetWeaponAmmoSum (002BC720): the sum of a client's ammo in the two slots of its weapon (edx's entry at 0x95F4D8:
// +0x5A0 and +0x598 into ecx's +0x280 and +0x110 tables) (in: EDX, ECX)
void G_GetWeaponAmmoSum(X86Context& c) {
    c.eax = R32(0x95F4D8u);
    c.eax = R32(c.eax + c.edx * 4);
    c.edx = R32(c.eax + 0x5A0u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x598u);
    c.eax = R32(c.ecx + c.edx * 4 + 0x280u);
    c.eax = c.eax + R32(c.ecx + c.esi * 4 + 0x110u);
    c.esi = Pop(c);
    return Ret(c);
}

// G_FreeEntityExtra (002BE4D0): the entity's (esi) +0x3D4 block freed and cleared, then on to G_EntUnlink (in: ESI)
void G_FreeEntityExtra(X86Context& c) {
    c.eax = R32(c.esi + 0x3D4u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x002BE4E0);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x3D4u, 0x0u);
    }
    c.eax = c.esi;
    return Jump(c, 0x002B7900);
}

// G_UpdateEntityLODThunk (002BE500): a jump to G_UpdateEntityLOD
void G_UpdateEntityLODThunk(X86Context& c) {
    return Jump(c, 0x002B8450);
}

// G_GetEntityBounds (002BFF30): the entity's model bounds (+0x22C, +0x38: six floats) stored at edx, or the defaults
// from the frame when it has none (the run-on part follows) (in: EDX, ECX)
void G_GetEntityBounds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x22Cu);
    c.eax = R32(c.eax + 0x38u);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0) {
        LoadSS(c, 5, R32(c.eax));
        LoadSS(c, 4, R32(c.eax + 0x4u));
        LoadSS(c, 3, R32(c.eax + 0x8u));
        LoadSS(c, 2, R32(c.eax + 0x10u));
        LoadSS(c, 1, R32(c.eax + 0x14u));
        LoadSS(c, 0, R32(c.eax + 0x18u));
        goto loc_002BFF85;
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    LoadSS(c, 1, R32(c.esp + 0x4u));
    LoadSS(c, 2, R32(c.esp));
    LoadSS(c, 3, R32(c.esp + 0x8u));
    LoadSS(c, 4, R32(c.esp + 0x4u));
    LoadSS(c, 5, R32(c.esp));
loc_002BFF85:
    W32(c.edx, c.xmm[5].u[0]);
    W32(c.edx + 0x4u, c.xmm[4].u[0]);
    W32(c.edx + 0x8u, c.xmm[3].u[0]);
    W32(c.ecx, c.xmm[2].u[0]);
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// G_ModelIndex (002C97C0): the configstring index of the name eax in the model range (G_FindConfigstringIndex 0xA0,
// 0x40)
void G_ModelIndex(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0xA0u);
    Push(c, c.eax);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x002C97D5);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_SoundIndex (002C97E0): the configstring index of the name eax in the sound range (G_FindConfigstringIndex 0x230,
// 2)
void G_SoundIndex(X86Context& c) {
    Push(c, c.ebx);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0x230u);
    Push(c, c.eax);
    c.ebx = 0x2u;
    CallAt(c, 0x002C39A0, 0x002C97F5);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_ShaderIndex (002C9800): the configstring index of the name ecx in the shader range (G_FindConfigstringIndex
// 0xE0, 0x50)
void G_ShaderIndex(X86Context& c) {
    c.eax = R32(0x986018u);
    Push(c, c.ebx);
    Push(c, 0x832878u);
    Push(c, c.eax);
    Push(c, 0xE0u);
    Push(c, c.ecx);
    c.ebx = 0x50u;
    CallAt(c, 0x002C39A0, 0x002C981C);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_EffectIndex (002C9830): the configstring index of the name ecx in the effect range (G_FindConfigstringIndex
// 0x2D3, 0x100)
void G_EffectIndex(X86Context& c) {
    c.eax = R32(0x986018u);
    Push(c, c.ebx);
    Push(c, 0x832880u);
    Push(c, c.eax);
    Push(c, 0x2D3u);
    Push(c, c.ecx);
    c.ebx = 0x100u;
    CallAt(c, 0x002C39A0, 0x002C984C);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_LocStringIndex (002C9860): the configstring index of the name eax in the localized string range
// (G_FindConfigstringIndex 0x293, 0x40), 0 for an empty name (in: EAX)
void G_LocStringIndex(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x0u) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, 0x832888u);
    Push(c, 0x1u);
    Push(c, 0x293u);
    Push(c, c.eax);
    c.ebx = 0x40u;
    CallAt(c, 0x002C39A0, 0x002C9880);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// G_GetTagMatrix (002D67A0): a tag's 4x4 matrix (16 words of the skeleton, ecx) copied to the argument, or the
// identity (Matrix_Identity) without a model (ret 4) (in: EAX)
void G_GetTagMatrix(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    c.eax = R32(c.eax + 0x22Cu);
    ua = c.eax;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) {
        c.ecx = c.esp + 0x10u;
        Push(c, c.ecx);
        CallAt(c, 0x0001C140, 0x002D67C3);
        c.esi = c.esp + 0x14u;
        c.edi = c.ebx;
        c.ecx = 0x10u;
        c.esp = c.esp + 0x4u;
        x86_rep_movs(c, kernel::g_base, 4);
        c.eax = c.ebx;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c, 0x4);
    }
    c.edx = R32(c.eax + 0x20u);
    c.ecx = c.ecx << 6u;
    c.esi = c.edx + c.ecx * 1 + 0x30u;
    c.edi = c.ebx;
    c.ecx = 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// G_SetBoneRotationByTag (002E3840): when the entity (edi) has a model and the tag eax exists (DObj_GetTagIndex),
// its rotation set (G_DObjSetBoneRotation) to the argument; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002E384F);
        if (int32_t(c.eax) >= 0) goto loc_002E3856;
    }
    c.eax = 0u;
    return Ret(c);
loc_002E3856:
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x002E3869);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SetBoneRotationThunk (002E3880): G_DObjSetBoneRotation with eax, ecx, edx and two arguments; returns 1
void G_SetBoneRotationThunk(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE420, 0x002E3892);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SpawnAndLink (002E4540): 0x2DF740 of esi with eax and the argument; when that works 0x2E3F10 of esi and 1
void G_SpawnAndLink(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.esi);
    CallAt(c, 0x002DF740, 0x002E454D);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        return Ret(c);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002E3F10, 0x002E455D);
    c.esp = c.esp + 0x8u;
    c.eax = 0x1u;
    return Ret(c);
}

// G_SetBoneRotationByTag2 (002E6450): when the entity (edi) has a model and the tag eax exists, its rotation set
// (G_DObjSetBoneRotation) from two arguments; 1, else 0 (in: EDI)
void G_SetBoneRotationByTag2(X86Context& c) {
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_002E6482;
    CallAt(c, 0x0023AEA0, 0x002E645F);
    if (int32_t(c.eax) < 0) goto loc_002E6482;
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x002E6479);
    c.esp = c.esp + 0x14u;
    c.eax = 0x1u;
    return Ret(c);
loc_002E6482:
    c.eax = 0u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8170) { decomp::Res_ClearBody(ctx); }
DECOMP_FUNC(002B6F60) { decomp::G_AddNotifyByName(ctx); }
DECOMP_FUNC(002BC720) { decomp::G_GetWeaponAmmoSum(ctx); }
DECOMP_FUNC(002BE4D0) { decomp::G_FreeEntityExtra(ctx); }
DECOMP_FUNC(002BE500) { decomp::G_UpdateEntityLODThunk(ctx); }
DECOMP_FUNC(002BFF30) { decomp::G_GetEntityBounds(ctx); }
DECOMP_FUNC(002C97C0) { decomp::G_ModelIndex(ctx); }
DECOMP_FUNC(002C97E0) { decomp::G_SoundIndex(ctx); }
DECOMP_FUNC(002C9800) { decomp::G_ShaderIndex(ctx); }
DECOMP_FUNC(002C9830) { decomp::G_EffectIndex(ctx); }
DECOMP_FUNC(002C9860) { decomp::G_LocStringIndex(ctx); }
DECOMP_FUNC(002D67A0) { decomp::G_GetTagMatrix(ctx); }
DECOMP_FUNC(002E3840) { decomp::G_SetBoneRotationByTag(ctx); }
DECOMP_FUNC(002E3880) { decomp::G_SetBoneRotationThunk(ctx); }
DECOMP_FUNC(002E4540) { decomp::G_SpawnAndLink(ctx); }
DECOMP_FUNC(002E6450) { decomp::G_SetBoneRotationByTag2(ctx); }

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
inline uint32_t LahfOf_g_small6(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_g_small6(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Zlib_Uncompress (00248350): uncompress(eax, the argument, edx, ecx)
void Zlib_Uncompress(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00057CF0, 0x0024835D);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Zlib_Compress (00248370): compress2 with level 1 of eax, ecx, edx and the argument
void Zlib_Compress(X86Context& c) {
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00057D90, 0x0024837F);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// G_GetFrameStamp (00248B40): the frame stamp (0x985414)
void G_GetFrameStamp(X86Context& c) {
    c.eax = R32(0x985414u);
    return Ret(c);
}

// G_ClearEntityLists (0024C9C0): three entity lists cleared (0x280A0): 0x984CEC of 0x40, 0x987A78 and 0x97A640 of
// 0x20
void G_ClearEntityLists(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = 0x40u;
    c.esi = 0x984CECu;
    CallAt(c, 0x000280A0, 0x0024C9D1);
    c.ebx = 0x20u;
    c.esi = 0x987A78u;
    CallAt(c, 0x000280A0, 0x0024C9E0);
    c.esi = 0x97A640u;
    CallAt(c, 0x000280A0, 0x0024C9EA);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// G_ReleaseClientEntity (0024D760): when the client (edi) has an entity (+0x224) it is released (0x27FA0) and its
// slot in esi's table (+0x2AB0) cleared (in: EAX, EDI)
void G_ReleaseClientEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.edi + 0x224u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x00027FA0, 0x0024D773);
        c.eax = R32(c.edi + 0x228u);
        W32(c.esi + c.eax * 4 + 0x2AB0u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// G_FreeFieldStrings_82FB70 (0024E1B0): G_FreeFieldStrings of the field table 0x82FB70
void G_FreeFieldStrings_82FB70(X86Context& c) {
    c.eax = 0x82FB70u;
    return Jump(c, 0x0024C5A0);
}

// G_FreeFieldStrings_82FDC0 (0024E1C0): G_FreeFieldStrings of the field table 0x82FDC0
void G_FreeFieldStrings_82FDC0(X86Context& c) {
    c.eax = 0x82FDC0u;
    return Jump(c, 0x0024C5A0);
}

// G_RegisterStatusbarCvar (00250CD0): the statusbar cvar made (Cvar_Get, default 0x82E098, flags 0x100) and kept at
// 0x95F674
void G_RegisterStatusbarCvar(X86Context& c) {
    Push(c, 0x100u);
    Push(c, 0x82E098u);
    Push(c, 0x83BE30u);
    CallAt(c, 0x0029C2D0, 0x00250CE4);
    c.esp = c.esp + 0xCu;
    W32(0x95F674u, c.eax);
    return Ret(c);
}

// G_SetPlayerHealth (00251810): the health (eax, at least 10) set in the cvar 0x832FF8 and the player's health
// fields (+0x580, +0x108, +0x100 and the client's +0x350) set from the cvar value + 0.5 (in: EAX)
void G_SetPlayerHealth(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0xAu)) {
        c.eax = 0xAu;
    }
    c.ecx = R32(0x95F534u);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x0025182F);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x832FF8u);
    CallAt(c, 0x0029C030, 0x0025183C);
    LoadSS(c, 0, R32(0x950CE8u));
    c.eax = R32(c.esi + 0x23Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.eax + 0x580u, c.edx);
    c.eax = R32(c.esi + 0x23Cu);
    c.ecx = R32(c.eax + 0x580u);
    W32(c.eax + 0x108u, c.ecx);
    c.eax = R32(c.esi + 0x23Cu);
    c.edx = R32(c.eax + 0x108u);
    W32(c.eax + 0x100u, c.edx);
    c.eax = R32(c.esi + 0x23Cu);
    c.ecx = R32(c.eax + 0x100u);
    c.esp = c.esp + 0x14u;
    W32(c.esi + 0x350u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// G_InitMover (00255150): the mover (ebx) given its move direction from its angles when they are not zero
// (G_SetMovedir), its brush model set and its flags, contents (0x405C0008) and +0xD4 set (in: EBX)
void G_InitMover(X86Context& c) {
    LoadSS(c, 1, R32(c.ebx + 0x150u));
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    c.esi = c.ebx + 0x150u;
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;
    LoadSS(c, 1, R32(c.ebx + 0x154u));
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025518D;
    LoadSS(c, 1, R32(c.ebx + 0x158u));
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (!EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025519A;
loc_0025518D:
    Push(c, c.edi);
    c.edi = c.ebx + 0x310u;
    CallAt(c, 0x002D70A0, 0x00255199);
    c.edi = Pop(c);
loc_0025519A:
    c.eax = c.ebx;
    CallAt(c, 0x002D87A0, 0x002551A1);
    c.eax = R32(c.ebx + 0x10u);
    c.eax = c.eax | 0x2u;
    W32(c.ebx + 0x134u, 0x405C0008u);
    W32(c.ebx + 0xD4u, 0x1u);
    W32(c.ebx + 0x10u, c.eax);
    c.esi = Pop(c);
    return Ret(c);
}

// G_PlayFxAtTag (00266CD0): an effect command (FXCmd_Type8AtTag, kind 0x21) at the entity's model tag with the
// vector argument and a default color; -1 when that fails (in: EAX, XMM0)
void G_PlayFxAtTag(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x30u;
    c.ecx = R32(c.eax + 0x248u);
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));
    c.ecx = R32(c.edx * 4 + 0x950A28u);
    c.edx = R32(c.ebp + 0x8u);
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    c.edx = R32(0x82E290u);
    W32(c.esp + 0x10u, c.edx);
    c.edx = R32(0x82E294u);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(0x82E298u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(0x82E29Cu);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = R32(c.ebp + 0xCu);
    W32(c.esp + 0x20u, c.edx);
    c.edx = c.esp;
    Push(c, c.edx);
    Push(c, 0x21u);
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x10u);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002A5C40, 0x00266D36);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.eax = c.eax | 0xFFFFFFFFu;
    }
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// G_TouchIfNear (00267A50): when the other entity is set and the squared distance between the two is below 0x83EB40,
// 1; else 0x262E00 with the argument (in: ECX)
void G_TouchIfNear(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x10u;
    c.eax = R32(c.ecx + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax != 0) {
        c.edx = R32(c.ecx);
        c.eax = R32(c.eax);
        { uint32_t ea = (uint32_t)(c.edx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.eax + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }
        c.xmm[1] = c.xmm[0];
        c.xmm[2] = c.xmm[0];
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        LoadSS(c, 0, R32(c.esp));
        if (!(c.xmm[0].f[0] >= F(0x83EB40u))) goto loc_00267AAC;
    }
    c.eax = 0x1u;
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_00267AAC:
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x00262E00, 0x00267AB6);
    c.esp = c.esp + 0x8u;
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00248350) { decomp::Zlib_Uncompress(ctx); }
DECOMP_FUNC(00248370) { decomp::Zlib_Compress(ctx); }
DECOMP_FUNC(00248B40) { decomp::G_GetFrameStamp(ctx); }
DECOMP_FUNC(0024C9C0) { decomp::G_ClearEntityLists(ctx); }
DECOMP_FUNC(0024D760) { decomp::G_ReleaseClientEntity(ctx); }
DECOMP_FUNC(0024E1B0) { decomp::G_FreeFieldStrings_82FB70(ctx); }
DECOMP_FUNC(0024E1C0) { decomp::G_FreeFieldStrings_82FDC0(ctx); }
DECOMP_FUNC(00250CD0) { decomp::G_RegisterStatusbarCvar(ctx); }
DECOMP_FUNC(00251810) { decomp::G_SetPlayerHealth(ctx); }
DECOMP_FUNC(00255150) { decomp::G_InitMover(ctx); }
DECOMP_FUNC(00266CD0) { decomp::G_PlayFxAtTag(ctx); }
DECOMP_FUNC(00267A50) { decomp::G_TouchIfNear(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_scr_misc_api(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
}  // namespace

// HudElem_ClearByRef (002FB4E0): a hud element reference (the element's index): the element (index * 0x7c + 0x94cc88) set to its defaults (0x2f6080, jumped to)
void HudElem_ClearByRef(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB4E0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB4E4 mov eax, [eax]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 002FB4E6 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 002FB4E9 add eax, 0x94CC88
    return Jump(c, 0x002F6080);  // 002FB4EE jmp 0x002F6080
}

// Ent_GetMemContext (002FB5A0): an entity handle: the memory context (0x28e550) of the entity's context id (+0x220), or of the default one ([0x95f638] +0x34) for id -1 or no entity
void Ent_GetMemContext(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FB5A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FB5A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FB5A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FB5CB;  // 002FB5B0 jnl 0x002FB5CB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FB5B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FB5B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FB5CB;  // 002FB5BE jnz 0x002FB5CB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FB5C0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FB5DB;  // 002FB5C9 jnz 0x002FB5DB
loc_002FB5CB:
    c.ecx = R32(0x95F638u);  // 002FB5CB mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x34u);  // 002FB5D1 mov eax, [ecx+0x34]
    Push(c, c.eax);  // 002FB5D4 push eax
    CallAt(c, 0x0028E550, 0x002FB5DA);  // 002FB5D5 call 0x0028E550
    return Ret(c);  // 002FB5DA ret
loc_002FB5DB:
    c.eax = R32(c.eax + 0x220u);  // 002FB5DB mov eax, [eax+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 002FB5E4 mov ecx, [0x0095F638]
    if (ua == ub) {  // 002FB5EA jnz 0x002FB5EF
        c.eax = R32(c.ecx + 0x34u);  // 002FB5EC mov eax, [ecx+0x34]
    }
    Push(c, c.eax);  // 002FB5EF push eax
    CallAt(c, 0x0028E550, 0x002FB5F5);  // 002FB5F0 call 0x0028E550
    return Ret(c);  // 002FB5F5 ret
}

// Hud_SetComponentColor (002FD3A0): a HUD component's colour (HudManager_SetComponentColor of the HUD [0x95f8f0] +0x1c)
void Hud_SetComponentColor(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002FD3A0 mov eax, [0x0095F8F0]
    c.edx = R32(c.esp + 0x4u);  // 002FD3A5 mov edx, [esp+0x04]
    Push(c, c.esi);  // 002FD3A9 push esi
    c.esi = R32(c.eax + 0x1Cu);  // 002FD3AA mov esi, [eax+0x1C]
    Push(c, c.edi);  // 002FD3AD push edi
    c.edi = R32(c.esp + 0x10u);  // 002FD3AE mov edi, [esp+0x10]
    CallAt(c, 0x00317AC0, 0x002FD3B7);  // 002FD3B2 call 0x00317AC0
    c.edi = Pop(c);  // 002FD3B7 pop edi
    c.esi = Pop(c);  // 002FD3B8 pop esi
    return Ret(c);  // 002FD3B9 ret
}

// Ent_SetRefFlagEF (002FD4D0): an entity handle and a flag: the entity's render record (CG_GetEntityRefEntity) +0xef set to whether the flag is not 0
void Ent_SetRefFlagEF(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD4D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD4D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD4D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FD515;  // 002FD4E0 jnl 0x002FD515
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD4E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FD4E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD515;  // 002FD4EE jnz 0x002FD515
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD4F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD515;  // 002FD4F9 jz 0x002FD515
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002FD4FB mov cl, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 002FD4FF push ebx
    Push(c, c.esi);  // 002FD500 push esi
    ua = (c.ecx & 0xFF);
    c.esi = c.eax;  // 002FD503 mov esi, eax
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 002FD505 setnz bl
    CallAt(c, 0x002BE200, 0x002FD50D);  // 002FD508 call 0x002BE200
    c.esi = Pop(c);  // 002FD50D pop esi
    W8(c.eax + 0xEFu, uint8_t((c.ebx & 0xFF)));  // 002FD50E mov byte ptr [eax+0xEF], bl
    c.ebx = Pop(c);  // 002FD514 pop ebx
loc_002FD515:
    return Ret(c);  // 002FD515 ret
}

// Ent_SetField428FromString (002FD680): esi an entity, edi a script string pair: +0x428 the game interface's +0x804 of the strings (0 without the interface or name) and the string hashes updated (0x2fb310)
void Ent_SetField428FromString(X86Context& c) {
    Push(c, c.esi);  // 002FD680 push esi
    c.esi = c.eax;  // 002FD681 mov esi, eax
    c.eax = R32(0x95F49Cu);  // 002FD683 mov eax, [0x0095F49C]
    if (c.eax == 0) goto loc_002FD6C9;  // 002FD68A jz 0x002FD6C9
    c.edx = R32(c.eax + 0x804u);  // 002FD68C mov edx, [eax+0x804]
    if (c.edx == 0) goto loc_002FD6C9;  // 002FD694 jz 0x002FD6C9
    c.ecx = R32(c.edi);  // 002FD696 mov ecx, [edi]
    if (c.ecx != 0) {  // 002FD69A jz 0x002FD6B3
        c.eax = R32(c.edi + 0x4u);  // 002FD69C mov eax, [edi+0x04]
        Push(c, c.ecx);  // 002FD69F push ecx
        Push(c, c.eax);  // 002FD6A0 push eax
        CallAt(c, c.edx, 0x002FD6A3);  // 002FD6A1 call edx
        c.esp = c.esp + 0x8u;  // 002FD6A3 add esp, 0x08
        W32(c.esi + 0x428u, c.eax);  // 002FD6A6 mov [esi+0x428], eax
        CallAt(c, 0x002FB310, 0x002FD6B1);  // 002FD6AC call 0x002FB310
        c.esi = Pop(c);  // 002FD6B1 pop esi
        return Ret(c);  // 002FD6B2 ret
    }
    c.eax = 0u;  // 002FD6B3 xor eax, eax
    Push(c, c.ecx);  // 002FD6B5 push ecx
    Push(c, c.eax);  // 002FD6B6 push eax
    CallAt(c, c.edx, 0x002FD6B9);  // 002FD6B7 call edx
    c.esp = c.esp + 0x8u;  // 002FD6B9 add esp, 0x08
    W32(c.esi + 0x428u, c.eax);  // 002FD6BC mov [esi+0x428], eax
    CallAt(c, 0x002FB310, 0x002FD6C7);  // 002FD6C2 call 0x002FB310
    c.esi = Pop(c);  // 002FD6C7 pop esi
    return Ret(c);  // 002FD6C8 ret
loc_002FD6C9:
    W32(c.esi + 0x428u, 0x0u);  // 002FD6C9 mov dword ptr [esi+0x428], 0x00
    CallAt(c, 0x002FB310, 0x002FD6D8);  // 002FD6D3 call 0x002FB310
    c.esi = Pop(c);  // 002FD6D8 pop esi
    return Ret(c);  // 002FD6D9 ret
}

// HudElem_SetTimer7 (002FD770): a hud element reference and seconds: HudElem_SetTimerKind with kind 7
void HudElem_SetTimer7(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD770 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD774 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD778 push eax
    c.eax = R32(c.ecx);  // 002FD779 mov eax, [ecx]
    Push(c, 0x7u);  // 002FD77B push 0x07
    CallAt(c, 0x002FB500, 0x002FD782);  // 002FD77D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD782 add esp, 0x08
    return Ret(c);  // 002FD785 ret
}

// HudElem_SetTimer6 (002FD790): a hud element reference and seconds: HudElem_SetTimerKind with kind 6
void HudElem_SetTimer6(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD790 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD794 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD798 push eax
    c.eax = R32(c.ecx);  // 002FD799 mov eax, [ecx]
    Push(c, 0x6u);  // 002FD79B push 0x06
    CallAt(c, 0x002FB500, 0x002FD7A2);  // 002FD79D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD7A2 add esp, 0x08
    return Ret(c);  // 002FD7A5 ret
}

// HudElem_SetTimer5 (002FD7B0): a hud element reference and seconds: the element made kind 5 with its end time the level time (0x98540c) plus the seconds in milliseconds rounded (0x1ef3fd, _ftol2), its other timer fields cleared
void HudElem_SetTimer5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FD7B0 mov eax, [esp+0x04]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FD7B4 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST_scr_misc_api(c, 0); ST_scr_misc_api(c, 0) = x87_prec(c, (d * s)); }  // 002FD7B8 fmul [0x0083EB9C]
    Push(c, c.esi);  // 002FD7BE push esi
    c.esi = R32(c.eax);  // 002FD7BF mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002FD7C1 imul esi, esi, 0x7C
    c.esp = c.esp - 0x8u;  // 002FD7C4 sub esp, 0x08
    c.esi = c.esi + 0x94CC88u;  // 002FD7C7 add esi, 0x94CC88
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_scr_misc_api(c, 0); x87_pop(c); }  // 002FD7CD fstp [esp]
    CallAt(c, 0x001EF3FD, 0x002FD7D5);  // 002FD7D0 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 002FD7D5 add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x002FD7DD);  // 002FD7D8 call 0x001F0BF4
    c.xmm[0] = X86Xmm{};  // 002FD7DD xorps xmm0, xmm0
    c.ecx = 0u;  // 002FD7E0 xor ecx, ecx
    W32(c.esi + 0x30u, c.ecx);  // 002FD7E2 mov [esi+0x30], ecx
    W32(c.esi + 0x34u, c.ecx);  // 002FD7E5 mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.ecx);  // 002FD7E8 mov [esi+0x38], ecx
    W32(c.esi + 0x3Cu, c.ecx);  // 002FD7EB mov [esi+0x3C], ecx
    W32(c.esi + 0x40u, c.ecx);  // 002FD7EE mov [esi+0x40], ecx
    W32(c.esi + 0x44u, c.ecx);  // 002FD7F1 mov [esi+0x44], ecx
    W32(c.esi + 0x48u, c.ecx);  // 002FD7F4 mov [esi+0x48], ecx
    W32(c.esi + 0x60u, c.ecx);  // 002FD7F7 mov [esi+0x60], ecx
    W32(c.esi + 0x68u, c.ecx);  // 002FD7FA mov [esi+0x68], ecx
    c.ecx = R32(0x98540Cu);  // 002FD7FD mov ecx, [0x0098540C]
    c.ecx = c.ecx + c.eax;  // 002FD803 add ecx, eax
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 002FD805 movss [esi+0x64], xmm0
    W32(c.esi, 0x5u);  // 002FD80A mov dword ptr [esi], 0x05
    W32(c.esi + 0x5Cu, c.ecx);  // 002FD810 mov [esi+0x5C], ecx
    c.esi = Pop(c);  // 002FD813 pop esi
    return Ret(c);  // 002FD814 ret
}

// HudElem_SetTimer4 (002FD820): a hud element reference and seconds: HudElem_SetTimerKind with kind 4
void HudElem_SetTimer4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD820 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD824 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD828 push eax
    c.eax = R32(c.ecx);  // 002FD829 mov eax, [ecx]
    Push(c, 0x4u);  // 002FD82B push 0x04
    CallAt(c, 0x002FB500, 0x002FD832);  // 002FD82D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD832 add esp, 0x08
    return Ret(c);  // 002FD835 ret
}

// Thunk_24D940 (002FD890): a jump to 0x24d940
void Thunk_24D940(X86Context& c) {
    return Jump(c, 0x0024D940);  // 002FD890 jmp 0x0024D940
}

// Ent_SetHintString (002FF060): an entity handle and a hint string: its hint index (0x24f860) set on a trigger entity (+0x5) or an actor's +0x1380; a message when there are too many hint strings
void Ent_SetHintString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FF060 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF064 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF066 and eax, 0xFFF
    c.esp = c.esp - 0x104u;  // 002FF06B sub esp, 0x104
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FF10F;  // 002FF076 jnl 0x002FF10F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF07C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF083 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF10F;  // 002FF088 jnz 0x002FF10F
    Push(c, c.esi);  // 002FF08E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF08F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FF10E;  // 002FF098 jz 0x002FF10E
    c.eax = R32(c.esi + 0x260u);  // 002FF09A mov eax, [esi+0x260]
    if (c.eax != R32(0x97A81Cu)) {  // 002FF0A6 jz 0x002FF0B2
        c.eax = R32(c.esi + 0x240u);  // 002FF0A8 mov eax, [esi+0x240]
        if (c.eax == 0) goto loc_002FF10E;  // 002FF0B0 jz 0x002FF10E
    }
    c.ecx = c.esp + 0x8u;  // 002FF0B2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FF0B6 push ecx
    c.edx = c.esp + 0x8u;  // 002FF0B7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FF0BB push edx
    CallAt(c, 0x0024F860, 0x002FF0C1);  // 002FF0BC call 0x0024F860
    c.esp = c.esp + 0x8u;  // 002FF0C1 add esp, 0x08
    if (c.eax == 0) {  // 002FF0C6 jnz 0x002FF0DF
        Push(c, 0x20u);  // 002FF0C8 push 0x20
        Push(c, 0x831FA8u);  // 002FF0CA push 0x831FA8
        CallAt(c, 0x002A93D0, 0x002FF0D4);  // 002FF0CF call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FF0D4 add esp, 0x08
        c.esi = Pop(c);  // 002FF0D7 pop esi
        c.esp = c.esp + 0x104u;  // 002FF0D8 add esp, 0x104
        return Ret(c);  // 002FF0DE ret
    }
    c.eax = R32(c.esi + 0x260u);  // 002FF0DF mov eax, [esi+0x260]
    if (c.eax == R32(0x97A81Cu)) {  // 002FF0EB jnz 0x002FF0FC
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 002FF0ED mov cl, byte ptr [esp+0x04]
        W8(c.esi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002FF0F1 mov byte ptr [esi+0x05], cl
        c.esi = Pop(c);  // 002FF0F4 pop esi
        c.esp = c.esp + 0x104u;  // 002FF0F5 add esp, 0x104
        return Ret(c);  // 002FF0FB ret
    }
    c.edx = R32(c.esi + 0x240u);  // 002FF0FC mov edx, [esi+0x240]
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x4u)));  // 002FF102 mov ax, word ptr [esp+0x04]
    W16(c.edx + 0x1380u, uint16_t((c.eax & 0xFFFF)));  // 002FF107 mov word ptr [edx+0x1380], ax
loc_002FF10E:
    c.esi = Pop(c);  // 002FF10E pop esi
loc_002FF10F:
    c.esp = c.esp + 0x104u;  // 002FF10F add esp, 0x104
    return Ret(c);  // 002FF115 ret
}

// Ent_UseBy (002FF320): two entity handles: the first notified with the second (G_NotifyWithEntity of [0x97a818]) and the function of the table 0x8da840 at its +0x33c called; eax the second entity's number, 0 for a bad handle
void Ent_UseBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FF320 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF324 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF326 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002FF330 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FF34C;  // 002FF331 jnl 0x002FF34C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF333 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF33A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF34C;  // 002FF33F jnz 0x002FF34C
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002FF341 mov edi, [eax*8+0x97A968]
    if (c.edi != 0) goto loc_002FF350;  // 002FF34A jnz 0x002FF350
loc_002FF34C:
    c.eax = 0u;  // 002FF34C xor eax, eax
    c.edi = Pop(c);  // 002FF34E pop edi
    return Ret(c);  // 002FF34F ret
loc_002FF350:
    c.ecx = R32(c.esp + 0xCu);  // 002FF350 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 002FF354 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF356 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FF360 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FF37C;  // 002FF361 jnl 0x002FF37C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF363 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF36A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF37C;  // 002FF36F jnz 0x002FF37C
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF371 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) goto loc_002FF381;  // 002FF37A jnz 0x002FF381
loc_002FF37C:
    c.esi = Pop(c);  // 002FF37C pop esi
    c.eax = 0u;  // 002FF37D xor eax, eax
    c.edi = Pop(c);  // 002FF37F pop edi
    return Ret(c);  // 002FF380 ret
loc_002FF381:
    c.edx = R32(0x97A818u);  // 002FF381 mov edx, [0x0097A818]
    c.eax = R32(c.esi + 0x224u);  // 002FF387 mov eax, [esi+0x224]
    c.ecx = c.esp + 0xCu;  // 002FF38D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002FF391 push ecx
    Push(c, c.edx);  // 002FF392 push edx
    W32(c.esp + 0x14u, c.eax);  // 002FF393 mov [esp+0x14], eax
    CallAt(c, 0x000265A0, 0x002FF39C);  // 002FF397 call 0x000265A0
    c.eax = R32(c.edi + 0x33Cu);  // 002FF39C mov eax, [edi+0x33C]
    if (c.eax != 0) {  // 002FF3A4 jz 0x002FF3B3
        Push(c, c.esi);  // 002FF3A6 push esi
        Push(c, c.esi);  // 002FF3A7 push esi
        Push(c, c.edi);  // 002FF3A8 push edi
        CallAt(c, R32(c.eax * 4 + 0x8DA840u), 0x002FF3B0);  // 002FF3A9 call [eax*4+0x8DA840]
        c.esp = c.esp + 0xCu;  // 002FF3B0 add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x224u);  // 002FF3B3 mov eax, [esi+0x224]
    c.esi = Pop(c);  // 002FF3B9 pop esi
    c.edi = Pop(c);  // 002FF3BA pop edi
    return Ret(c);  // 002FF3BB ret
}

// Ent_DebugDrawAnimTrees (00300320): an entity handle: its object's (+0x22c) anim trees printed (DObj_DebugDrawAnimTrees)
void Ent_DebugDrawAnimTrees(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00300320 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300324 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300326 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030035E;  // 00300330 jnl 0x0030035E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300332 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300339 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030035E;  // 0030033E jnz 0x0030035E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300340 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030035E;  // 00300349 jz 0x0030035E
    c.eax = R32(c.eax + 0x22Cu);  // 0030034B mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_0030035E;  // 00300353 jz 0x0030035E
    Push(c, c.edi);  // 00300355 push edi
    c.edi = c.eax;  // 00300356 mov edi, eax
    CallAt(c, 0x002C9B30, 0x0030035D);  // 00300358 call 0x002C9B30
    c.edi = Pop(c);  // 0030035D pop edi
loc_0030035E:
    return Ret(c);  // 0030035E ret
}

// Ent_AddAnimRef (00300530): an entity handle and an anim name: a new anim reference (Z_Malloc 0x20, AnimRef_Init) linked into the list 0x8feba8 (count 0x8feba0)
void Ent_AddAnimRef(X86Context& c) {
    Push(c, c.esi);  // 00300530 push esi
    c.esi = R32(c.esp + 0x8u);  // 00300531 mov esi, [esp+0x08]
    c.eax = c.esi;  // 00300535 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 00300537 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030059C;  // 00300541 jnl 0x0030059C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300543 mov edx, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 0030054A mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 0030054C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030059C;  // 00300551 jnz 0x0030059C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300553 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030059C;  // 0030055C jz 0x0030059C
    Push(c, 0x20u);  // 0030055E push 0x20
    CallAt(c, 0x00042C10, 0x00300565);  // 00300560 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00300565 add esp, 0x04
    if (c.eax != 0) {  // 0030056A jz 0x0030057C
        c.ecx = R32(c.esp + 0xCu);  // 0030056C mov ecx, [esp+0x0C]
        Push(c, c.edi);  // 00300570 push edi
        Push(c, c.esi);  // 00300571 push esi
        c.edi = c.eax;  // 00300572 mov edi, eax
        CallAt(c, 0x002028A0, 0x00300579);  // 00300574 call 0x002028A0
        c.edi = Pop(c);  // 00300579 pop edi
        goto loc_0030057E;  // 0030057A jmp 0x0030057E
    }
    c.eax = 0u;  // 0030057C xor eax, eax
loc_0030057E:
    W32(c.eax, 0x8FEBA8u);  // 0030057E mov dword ptr [eax], 0x8FEBA8
    c.edx = R32(0x8FEBACu);  // 00300584 mov edx, [0x008FEBAC]
    W32(c.eax + 0x4u, c.edx);  // 0030058A mov [eax+0x04], edx
    c.ecx = c.edx;  // 0030058D mov ecx, edx
    W32(c.ecx, c.eax);  // 0030058F mov [ecx], eax
    W32(0x8FEBACu, c.eax);  // 00300591 mov [0x008FEBAC], eax
    W32(0x8FEBA0u, R32(0x8FEBA0u) + 1u);  // 00300596 inc [0x008FEBA0]
loc_0030059C:
    c.esi = Pop(c);  // 0030059C pop esi
    return Ret(c);  // 0030059D ret
}

// Ent_SetAnimGoalWeight (00301650): an entity handle and an anim with weight and time: its anim tree (made for an actor when missing) given the goal weight (AnimTree_SetGoalWeight)
void Ent_SetAnimGoalWeight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003016EA;  // 00301660 jnl 0x003016EA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301666 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030166D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003016EA;  // 00301672 jnz 0x003016EA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301674 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003016EA;  // 0030167D jz 0x003016EA
    c.ecx = uint32_t(R8(c.eax));  // 0030167F movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301682 sub ecx, 0x0B
    if (ua != ub) {  // 00301685 jz 0x0030168C
        c.ecx = c.ecx - 0x2u;  // 00301687 sub ecx, 0x02
        goto loc_003016BA;  // 0030168A jmp 0x003016BA
    }
    Push(c, c.esi);  // 0030168C push esi
    c.esi = R32(c.eax + 0x240u);  // 0030168D mov esi, [eax+0x240]
    c.eax = R32(c.esi);  // 00301693 mov eax, [esi]
    c.ecx = R32(c.eax + 0x254u);  // 00301695 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 0030169D jnz 0x003016B7
        c.ecx = R32(0x987A90u);  // 0030169F mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 003016A5 push ecx
        Push(c, c.eax);  // 003016A6 push eax
        CallAt(c, 0x002C4A00, 0x003016AC);  // 003016A7 call 0x002C4A00
        c.edx = R32(c.esi);  // 003016AC mov edx, [esi]
        c.esp = c.esp + 0x8u;  // 003016AE add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 003016B1 mov [edx+0x254], eax
    }
    c.eax = R32(c.esi);  // 003016B7 mov eax, [esi]
    c.esi = Pop(c);  // 003016B9 pop esi
loc_003016BA:
    c.edx = uint32_t(R8(c.esp + 0x1Cu));  // 003016BA movzx edx, byte ptr [esp+0x1C]
    c.ecx = R32(c.eax + 0x254u);  // 003016BF mov ecx, [eax+0x254]
    c.eax = R32(c.esp + 0x8u);  // 003016C5 mov eax, [esp+0x08]
    Push(c, c.edx);  // 003016C9 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 003016CA mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 003016CE push 0x00
    Push(c, c.eax);  // 003016D0 push eax
    c.eax = R32(c.esp + 0x20u);  // 003016D1 mov eax, [esp+0x20]
    Push(c, c.edx);  // 003016D5 push edx
    c.edx = R32(c.esp + 0x20u);  // 003016D6 mov edx, [esp+0x20]
    Push(c, c.eax);  // 003016DA push eax
    c.eax = uint32_t(R16(c.esp + 0x20u));  // 003016DB movzx eax, word ptr [esp+0x20]
    Push(c, c.edx);  // 003016E0 push edx
    Push(c, c.ecx);  // 003016E1 push ecx
    CallAt(c, 0x002CF090, 0x003016E7);  // 003016E2 call 0x002CF090
    c.esp = c.esp + 0x1Cu;  // 003016E7 add esp, 0x1C
loc_003016EA:
    return Ret(c);  // 003016EA ret
}

// Ent_SetAnimKnob (00301790): an entity handle and an anim with weight and time: for an actor its siblings' weights cleared and the anim's goal weight set
void Ent_SetAnimKnob(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301790 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301794 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301796 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030185D;  // 003017A0 jnl 0x0030185D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003017A6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003017AD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030185D;  // 003017B2 jnz 0x0030185D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003017B8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030185D;  // 003017C1 jz 0x0030185D
    c.ecx = uint32_t(R8(c.eax));  // 003017C7 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 003017CA sub ecx, 0x0B
    Push(c, c.ebx);  // 003017CD push ebx
    Push(c, c.esi);  // 003017CE push esi
    Push(c, c.edi);  // 003017CF push edi
    if (ua == ub) {  // 003017D0 jnz 0x003017FE
        c.esi = R32(c.eax + 0x240u);  // 003017D2 mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 003017D8 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 003017DA mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 003017E2 jnz 0x003017FC
            c.ecx = R32(0x987A90u);  // 003017E4 mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 003017EA push ecx
            Push(c, c.eax);  // 003017EB push eax
            CallAt(c, 0x002C4A00, 0x003017F1);  // 003017EC call 0x002C4A00
            c.edx = R32(c.esi);  // 003017F1 mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 003017F3 add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 003017F6 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 003017FC mov eax, [esi]
    }
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 003017FE movss xmm2, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00301804 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.esi = R32(c.eax + 0x254u);  // 0030180F mov esi, [eax+0x254]
    c.edi = uint32_t(R16(c.esp + 0x18u));  // 00301815 movzx edi, word ptr [esp+0x18]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0030181A movss [esp+0x10], xmm2
    if (fa > fb) {  // 00301820 jbe 0x0030182B
        c.xmm[2] = X86Xmm{};  // 00301822 xorps xmm2, xmm2
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301825 movss [esp+0x10], xmm2
    }
    c.ebx = R32(c.esp + 0x20u);  // 0030182B mov ebx, [esp+0x20]
    Push(c, c.ebx);  // 0030182F push ebx
    Push(c, c.edi);  // 00301830 push edi
    Push(c, c.esi);  // 00301831 push esi
    CallAt(c, 0x002C3BD0, 0x00301837);  // 00301832 call 0x002C3BD0
    c.ecx = uint32_t(R8(c.esp + 0x34u));  // 00301837 movzx ecx, byte ptr [esp+0x34]
    c.edx = R32(c.esp + 0x20u);  // 0030183C mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x30u);  // 00301840 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00301844 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00301845 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 00301849 push 0x00
    Push(c, c.edx);  // 0030184B push edx
    Push(c, c.eax);  // 0030184C push eax
    Push(c, c.ebx);  // 0030184D push ebx
    Push(c, c.ecx);  // 0030184E push ecx
    Push(c, c.esi);  // 0030184F push esi
    c.eax = c.edi;  // 00301850 mov eax, edi
    CallAt(c, 0x002CF090, 0x00301857);  // 00301852 call 0x002CF090
    c.esp = c.esp + 0x28u;  // 00301857 add esp, 0x28
    c.edi = Pop(c);  // 0030185A pop edi
    c.esi = Pop(c);  // 0030185B pop esi
    c.ebx = Pop(c);  // 0030185C pop ebx
loc_0030185D:
    return Ret(c);  // 0030185D ret
}

// Ent_StopScriptedAnim (00301BA0): an entity handle: the actor's state popped when scripted, the scripted anim (+0x3d4) weights cleared and the record freed
void Ent_StopScriptedAnim(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00301BA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301BA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301BA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301C73;  // 00301BB0 jnl 0x00301C73
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301BB6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301BBD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301C73;  // 00301BC2 jnz 0x00301C73
    Push(c, c.esi);  // 00301BC8 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301BC9 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00301C72;  // 00301BD2 jz 0x00301C72
    c.eax = R32(c.esi + 0x240u);  // 00301BD8 mov eax, [esi+0x240]
    if (c.eax == 0) goto loc_00301BF7;  // 00301BE0 jz 0x00301BF7
    c.ecx = R32(c.eax + 0xBCu);  // 00301BE2 mov ecx, [eax+0xBC]
    if (R32(c.eax + c.ecx * 4 + 0xA4u) != 0xAu) goto loc_00301BF7;  // 00301BF0 jnz 0x00301BF7
    CallAt(c, 0x002000E0, 0x00301BF7);  // 00301BF2 call 0x002000E0
loc_00301BF7:
    Push(c, c.edi);  // 00301BF7 push edi
    c.edi = R32(c.esi + 0x3D4u);  // 00301BF8 mov edi, [esi+0x3D4]
    if (c.edi != 0) {  // 00301C00 jz 0x00301C71
        if (uint32_t(R16(c.edi + 0x40u)) != 0x0u) {  // 00301C07 jz 0x00301C5E
            Push(c, c.ebx);  // 00301C09 push ebx
            c.eax = c.esi;  // 00301C0A mov eax, esi
            CallAt(c, 0x00252BD0, 0x00301C11);  // 00301C0C call 0x00252BD0
            c.edx = R32(c.esi + 0x2A4u);  // 00301C11 mov edx, [esi+0x2A4]
            Push(c, 0x0u);  // 00301C17 push 0x00
            Push(c, 0x0u);  // 00301C19 push 0x00
            Push(c, 0x0u);  // 00301C1B push 0x00
            Push(c, 0x3F800000u);  // 00301C1D push 0x3F800000
            c.edx = c.edx & 0xFEFFFFFFu;  // 00301C22 and edx, 0xFEFFFFFF
            c.ebx = c.eax;  // 00301C28 mov ebx, eax
            Push(c, 0x0u);  // 00301C2A push 0x00
            W32(c.esi + 0x2A4u, c.edx);  // 00301C2C mov [esi+0x2A4], edx
            c.eax = uint32_t(R16(c.edi + 0x40u));  // 00301C32 movzx eax, word ptr [edi+0x40]
            Push(c, 0x3F800000u);  // 00301C36 push 0x3F800000
            Push(c, c.ebx);  // 00301C3B push ebx
            CallAt(c, 0x002CF090, 0x00301C41);  // 00301C3C call 0x002CF090
            c.eax = uint32_t(R16(c.edi + 0x40u));  // 00301C41 movzx eax, word ptr [edi+0x40]
            Push(c, 0x0u);  // 00301C45 push 0x00
            Push(c, 0x0u);  // 00301C47 push 0x00
            Push(c, 0x0u);  // 00301C49 push 0x00
            Push(c, 0x3F800000u);  // 00301C4B push 0x3F800000
            Push(c, 0x0u);  // 00301C50 push 0x00
            Push(c, 0x0u);  // 00301C52 push 0x00
            Push(c, c.ebx);  // 00301C54 push ebx
            CallAt(c, 0x002CF090, 0x00301C5A);  // 00301C55 call 0x002CF090
            c.esp = c.esp + 0x38u;  // 00301C5A add esp, 0x38
            c.ebx = Pop(c);  // 00301C5D pop ebx
        }
        Push(c, c.edi);  // 00301C5E push edi
        CallAt(c, 0x000428D0, 0x00301C64);  // 00301C5F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00301C64 add esp, 0x04
        W32(c.esi + 0x3D4u, 0x0u);  // 00301C67 mov dword ptr [esi+0x3D4], 0x00
    }
    c.edi = Pop(c);  // 00301C71 pop edi
loc_00301C72:
    c.esi = Pop(c);  // 00301C72 pop esi
loc_00301C73:
    return Ret(c);  // 00301C73 ret
}

// Ent_SwapModels (00301F60): two entity handles: their models (+0xdc) swapped when both are in the default memory context, bounds and +0x12c reset and both relinked (0x2d7fe0)
void Ent_SwapModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301F60 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00301F64 push esi
    c.eax = c.ecx;  // 00301F65 mov eax, ecx
    Push(c, c.edi);  // 00301F67 push edi
    c.eax = c.eax & 0xFFFu;  // 00301F68 and eax, 0xFFF
    c.edi = 0u;  // 00301F6D xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301F8B;  // 00301F74 jnl 0x00301F8B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301F76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301F7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301F8B;  // 00301F82 jnz 0x00301F8B
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00301F84 mov edi, [eax*8+0x97A968]
loc_00301F8B:
    c.ecx = R32(c.esp + 0x10u);  // 00301F8B mov ecx, [esp+0x10]
    c.eax = c.ecx;  // 00301F8F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301F91 and eax, 0xFFF
    c.esi = 0u;  // 00301F96 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301FB4;  // 00301F9D jnl 0x00301FB4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301F9F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301FA6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301FB4;  // 00301FAB jnz 0x00301FB4
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301FAD mov esi, [eax*8+0x97A968]
loc_00301FB4:
    if (c.edi == 0) goto loc_0030204F;  // 00301FB6 jz 0x0030204F
    if (c.esi == 0) goto loc_0030204F;  // 00301FBE jz 0x0030204F
    c.eax = R32(c.edi + 0x220u);  // 00301FC4 mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.edx = R32(0x95F638u);  // 00301FCD mov edx, [0x0095F638]
    if (ua == ub) {  // 00301FD3 jnz 0x00301FD8
        c.eax = R32(c.edx + 0x34u);  // 00301FD5 mov eax, [edx+0x34]
    }
    c.ecx = R32(c.esi + 0x220u);  // 00301FD8 mov ecx, [esi+0x220]
    if (c.ecx == 0xFFFFFFFFu) {  // 00301FE1 jnz 0x00301FE6
        c.ecx = R32(c.edx + 0x34u);  // 00301FE3 mov ecx, [edx+0x34]
    }
    if (c.eax != c.ecx) goto loc_0030204F;  // 00301FE8 jnz 0x0030204F
    c.ecx = R32(c.esi + 0xDCu);  // 00301FEA mov ecx, [esi+0xDC]
    c.eax = R32(c.edi + 0xDCu);  // 00301FF0 mov eax, [edi+0xDC]
    W32(c.edi + 0xDCu, c.ecx);  // 00301FF6 mov [edi+0xDC], ecx
    W32(c.esi + 0xDCu, c.eax);  // 00301FFC mov [esi+0xDC], eax
    c.edx = R32(c.edi + 0xDCu);  // 00302002 mov edx, [edi+0xDC]
    c.eax = c.edi + 0xF0u;  // 00302008 lea eax, [edi+0xF0]
    c.ecx = c.edi + 0xE0u;  // 0030200E lea ecx, [edi+0xE0]
    CallAt(c, 0x002B2790, 0x00302019);  // 00302014 call 0x002B2790
    c.edx = R32(c.esi + 0xDCu);  // 00302019 mov edx, [esi+0xDC]
    c.eax = c.esi + 0xF0u;  // 0030201F lea eax, [esi+0xF0]
    c.ecx = c.esi + 0xE0u;  // 00302025 lea ecx, [esi+0xE0]
    CallAt(c, 0x002B2790, 0x00302030);  // 0030202B call 0x002B2790
    c.xmm[0] = X86Xmm{};  // 00302030 xorps xmm0, xmm0
    W32(c.edi + 0x12Cu, c.xmm[0].u[0]);  // 00302033 movss [edi+0x12C], xmm0
    W32(c.esi + 0x12Cu, c.xmm[0].u[0]);  // 0030203B movss [esi+0x12C], xmm0
    CallAt(c, 0x002D7FE0, 0x00302048);  // 00302043 call 0x002D7FE0
    c.edi = c.esi;  // 00302048 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0030204F);  // 0030204A call 0x002D7FE0
loc_0030204F:
    c.edi = Pop(c);  // 0030204F pop edi
    c.esi = Pop(c);  // 00302050 pop esi
    return Ret(c);  // 00302051 ret
}

// Ent_LocalToWorld (00302060): an entity handle, a local offset and an out point: the offset turned by the entity's angles (AnglesToAxis) and added to its origin
void Ent_LocalToWorld(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00302060 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00302064 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302066 and eax, 0xFFF
    c.esp = c.esp - 0x30u;  // 0030206B sub esp, 0x30
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302187;  // 00302073 jnl 0x00302187
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302079 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302080 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302187;  // 00302085 jnz 0x00302187
    Push(c, c.ebx);  // 0030208B push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030208C mov ebx, [eax*8+0x97A968]
    if (c.ebx != 0) {  // 00302095 jz 0x00302186
        Push(c, c.esi);  // 0030209B push esi
        Push(c, c.edi);  // 0030209C push edi
        c.eax = c.esp + 0x18u;  // 0030209D lea eax, [esp+0x18]
        Push(c, c.eax);  // 003020A1 push eax
        c.ecx = c.ebx + 0x150u;  // 003020A2 lea ecx, [ebx+0x150]
        Push(c, c.ecx);  // 003020A8 push ecx
        c.esi = c.esp + 0x38u;  // 003020A9 lea esi, [esp+0x38]
        c.edi = c.esp + 0x14u;  // 003020AD lea edi, [esp+0x14]
        CallAt(c, 0x002A2AF0, 0x003020B6);  // 003020B1 call 0x002A2AF0
        c.eax = R32(c.esp + 0x4Cu);  // 003020B6 mov eax, [esp+0x4C]
        LoadSS(c, 3, R32(c.eax));  // 003020BA movss xmm3, dword ptr [eax]
        c.ecx = R32(c.esp + 0x50u);  // 003020BE mov ecx, [esp+0x50]
        c.xmm[2] = X86Xmm{};  // 003020C2 xorps xmm2, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x20u);  // 003020C5 mulss xmm3, [esp+0x20]
        LoadSS(c, 4, R32(c.esp + 0x38u));  // 003020CB movss xmm4, dword ptr [esp+0x38]
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.eax + 0x8u);  // 003020D1 mulss xmm4, [eax+0x08]
        c.xmm[0] = c.xmm[2];  // 003020D6 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 003020D9 subss xmm0, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);  // 003020DF mulss xmm0, [eax+0x04]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 003020E4 addss xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 003020E8 addss xmm3, xmm0
        W32(c.ecx, c.xmm[3].u[0]);  // 003020EC movss [ecx], xmm3
        LoadSS(c, 0, R32(c.eax));  // 003020F0 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x24u);  // 003020F4 mulss xmm0, [esp+0x24]
        LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 003020FA movss xmm3, dword ptr [esp+0x3C]
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x8u);  // 00302100 mulss xmm3, [eax+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00302105 addss xmm0, xmm3
        c.xmm[1] = c.xmm[2];  // 00302109 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 0030210C subss xmm1, [esp+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 00302112 mulss xmm1, [eax+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 00302117 subss xmm2, [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0030211D addss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x40u));  // 00302121 movss xmm1, dword ptr [esp+0x40]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00302127 movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(c.eax));  // 0030212C movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 00302130 mulss xmm0, [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);  // 00302136 mulss xmm1, [eax+0x08]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);  // 0030213B mulss xmm2, [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00302140 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00302144 addss xmm0, xmm2
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00302148 movss [ecx+0x08], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x140u));  // 0030214D movss xmm0, dword ptr [ebx+0x140]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);  // 00302155 addss xmm0, [ecx]
        W32(c.ecx, c.xmm[0].u[0]);  // 00302159 movss [ecx], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x144u));  // 0030215D movss xmm0, dword ptr [ebx+0x144]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);  // 00302165 addss xmm0, [ecx+0x04]
        c.esp = c.esp + 0x8u;  // 0030216A add esp, 0x08
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0030216D movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x148u));  // 00302172 movss xmm0, dword ptr [ebx+0x148]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);  // 0030217A addss xmm0, [ecx+0x08]
        c.edi = Pop(c);  // 0030217F pop edi
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00302180 movss [ecx+0x08], xmm0
        c.esi = Pop(c);  // 00302185 pop esi
    }
    c.ebx = Pop(c);  // 00302186 pop ebx
loc_00302187:
    c.esp = c.esp + 0x30u;  // 00302187 add esp, 0x30
    return Ret(c);  // 0030218A ret
}

// HudElem_SetShaderTimer9 (00302190): HudElem_SetShaderTimer with kind 9
void HudElem_SetShaderTimer9(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00302190 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 00302194 mov eax, [eax]
    if (c.eax != 0) {  // 00302198 jz 0x0030219F
        c.eax = c.eax + 0x6u;  // 0030219A add eax, 0x06
        goto loc_003021A1;  // 0030219D jmp 0x003021A1
    }
    c.eax = 0u;  // 0030219F xor eax, eax
loc_003021A1:
    c.ecx = R32(c.esp + 0x18u);  // 003021A1 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 003021A5 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 003021A9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 003021AA mov ecx, [esp+0x10]
    Push(c, c.edx);  // 003021AE push edx
    c.edx = R32(c.esp + 0x10u);  // 003021AF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 003021B3 push ecx
    Push(c, c.edx);  // 003021B4 push edx
    Push(c, c.eax);  // 003021B5 push eax
    c.eax = R32(c.esp + 0x18u);  // 003021B6 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 003021BA mov eax, [eax]
    Push(c, 0x9u);  // 003021BC push 0x09
    CallAt(c, 0x00301D30, 0x003021C3);  // 003021BE call 0x00301D30
    c.esp = c.esp + 0x18u;  // 003021C3 add esp, 0x18
    return Ret(c);  // 003021C6 ret
}

// HudElem_SetShaderTimer8 (003021D0): HudElem_SetShaderTimer with kind 8
void HudElem_SetShaderTimer8(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 003021D0 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 003021D4 mov eax, [eax]
    if (c.eax != 0) {  // 003021D8 jz 0x003021DF
        c.eax = c.eax + 0x6u;  // 003021DA add eax, 0x06
        goto loc_003021E1;  // 003021DD jmp 0x003021E1
    }
    c.eax = 0u;  // 003021DF xor eax, eax
loc_003021E1:
    c.ecx = R32(c.esp + 0x18u);  // 003021E1 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 003021E5 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 003021E9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 003021EA mov ecx, [esp+0x10]
    Push(c, c.edx);  // 003021EE push edx
    c.edx = R32(c.esp + 0x10u);  // 003021EF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 003021F3 push ecx
    Push(c, c.edx);  // 003021F4 push edx
    Push(c, c.eax);  // 003021F5 push eax
    c.eax = R32(c.esp + 0x18u);  // 003021F6 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 003021FA mov eax, [eax]
    Push(c, 0x8u);  // 003021FC push 0x08
    CallAt(c, 0x00301D30, 0x00302203);  // 003021FE call 0x00301D30
    c.esp = c.esp + 0x18u;  // 00302203 add esp, 0x18
    return Ret(c);  // 00302206 ret
}

// Ent_SetDefaultBounds (003028D0): an entity handle: an entity passing its checks given the default bounds (0x98a550, 0x98a560), flag 0x10, contents 0x8000 and relinked
void Ent_SetDefaultBounds(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003028D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003028D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003028D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003029A9;  // 003028E0 jnl 0x003029A9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003028E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003028ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003029A9;  // 003028F2 jnz 0x003029A9
    Push(c, c.edi);  // 003028F8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003028F9 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003029A8;  // 00302902 jz 0x003029A8
    if (uint32_t(R8(c.edi)) != 0x7u) goto loc_003029A8;  // 0030290B jnz 0x003029A8
    if ((R32(c.edi + 0x2A4u) & 0x20000u) == 0) goto loc_003029A8;  // 0030291B jz 0x003029A8
    c.edx = R32(c.edi + 0xD4u);  // 00302921 mov edx, [edi+0xD4]
    c.ecx = R32(c.edi + 0x10u);  // 00302927 mov ecx, [edi+0x10]
    c.edx = c.edx & 0xFFFFFFE7u;  // 0030292A and edx, 0xFFFFFFE7
    W32(c.edi + 0xD4u, c.edx);  // 0030292D mov [edi+0xD4], edx
    c.ecx = c.ecx | 0x10u;  // 00302933 or ecx, 0x10
    W32(c.edi + 0x10u, c.ecx);  // 00302936 mov [edi+0x10], ecx
    LoadSS(c, 0, R32(0x98A560u));  // 00302939 movss xmm0, dword ptr [0x0098A560]
    W32(c.edi + 0xE0u, c.xmm[0].u[0]);  // 00302941 movss [edi+0xE0], xmm0
    LoadSS(c, 0, R32(0x98A564u));  // 00302949 movss xmm0, dword ptr [0x0098A564]
    W32(c.edi + 0xE4u, c.xmm[0].u[0]);  // 00302951 movss [edi+0xE4], xmm0
    LoadSS(c, 0, R32(0x98A568u));  // 00302959 movss xmm0, dword ptr [0x0098A568]
    W32(c.edi + 0xE8u, c.xmm[0].u[0]);  // 00302961 movss [edi+0xE8], xmm0
    LoadSS(c, 0, R32(0x98A550u));  // 00302969 movss xmm0, dword ptr [0x0098A550]
    W32(c.edi + 0xF0u, c.xmm[0].u[0]);  // 00302971 movss [edi+0xF0], xmm0
    LoadSS(c, 0, R32(0x98A554u));  // 00302979 movss xmm0, dword ptr [0x0098A554]
    W32(c.edi + 0xF4u, c.xmm[0].u[0]);  // 00302981 movss [edi+0xF4], xmm0
    LoadSS(c, 0, R32(0x98A558u));  // 00302989 movss xmm0, dword ptr [0x0098A558]
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);  // 00302991 movss [edi+0xF8], xmm0
    W32(c.edi + 0x134u, R32(c.edi + 0x134u) | 0x8000u);  // 00302999 or dword ptr [edi+0x134], 0x8000
    CallAt(c, 0x002D7FE0, 0x003029A8);  // 003029A3 call 0x002D7FE0
loc_003029A8:
    c.edi = Pop(c);  // 003029A8 pop edi
loc_003029A9:
    return Ret(c);  // 003029A9 ret
}

// Ent_SetContents (003029B0): an entity handle and contents: +0x134 set and the entity relinked; eax the old contents, 0 for a bad handle
void Ent_SetContents(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003029B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003029B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003029B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003029DB;  // 003029C0 jnl 0x003029DB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003029C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003029C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003029DB;  // 003029CE jnz 0x003029DB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003029D0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_003029DE;  // 003029D9 jnz 0x003029DE
loc_003029DB:
    c.eax = 0u;  // 003029DB xor eax, eax
    return Ret(c);  // 003029DD ret
loc_003029DE:
    c.ecx = R32(c.esp + 0x8u);  // 003029DE mov ecx, [esp+0x08]
    Push(c, c.esi);  // 003029E2 push esi
    c.esi = R32(c.eax + 0x134u);  // 003029E3 mov esi, [eax+0x134]
    Push(c, c.edi);  // 003029E9 push edi
    c.edi = c.eax;  // 003029EA mov edi, eax
    W32(c.eax + 0x134u, c.ecx);  // 003029EC mov [eax+0x134], ecx
    CallAt(c, 0x002D7FE0, 0x003029F7);  // 003029F2 call 0x002D7FE0
    c.edi = Pop(c);  // 003029F7 pop edi
    c.eax = c.esi;  // 003029F8 mov eax, esi
    c.esi = Pop(c);  // 003029FA pop esi
    return Ret(c);  // 003029FB ret
}

// Ent_AttachTo (00303150): two entity handles: the first attached to the second (0x2df740, no tag) and then 0x2e3f10
void Ent_AttachTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303150 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303154 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303156 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003031C7;  // 00303160 jnl 0x003031C7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303162 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303169 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003031C7;  // 0030316E jnz 0x003031C7
    Push(c, c.esi);  // 00303170 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00303171 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003031C6;  // 0030317A jz 0x003031C6
    c.ecx = R32(c.esp + 0xCu);  // 0030317C mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00303180 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303182 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003031C6;  // 0030318C jnl 0x003031C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030318E mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303195 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003031C6;  // 0030319A jnz 0x003031C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030319C mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003031C6;  // 003031A5 jz 0x003031C6
    Push(c, 0x0u);  // 003031A7 push 0x00
    Push(c, 0x82DFEBu);  // 003031A9 push 0x82DFEB
    Push(c, c.esi);  // 003031AE push esi
    CallAt(c, 0x002DF740, 0x003031B4);  // 003031AF call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003031B4 add esp, 0x0C
    if (c.eax == 0) goto loc_003031C6;  // 003031B9 jz 0x003031C6
    Push(c, 0x0u);  // 003031BB push 0x00
    Push(c, c.esi);  // 003031BD push esi
    CallAt(c, 0x002E3F10, 0x003031C3);  // 003031BE call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003031C3 add esp, 0x08
loc_003031C6:
    c.esi = Pop(c);  // 003031C6 pop esi
loc_003031C7:
    return Ret(c);  // 003031C7 ret
}

// Ent_AttachToTag (003031D0): two entity handles and a tag name: the same with the tag
void Ent_AttachToTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003031D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003031D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003031D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303254;  // 003031E0 jnl 0x00303254
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003031E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003031E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303254;  // 003031EE jnz 0x00303254
    Push(c, c.esi);  // 003031F0 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 003031F1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00303253;  // 003031FA jz 0x00303253
    c.ecx = R32(c.esp + 0xCu);  // 003031FC mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00303200 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303202 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303253;  // 0030320C jnl 0x00303253
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030320E mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303215 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303253;  // 0030321A jnz 0x00303253
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030321C mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303253;  // 00303225 jz 0x00303253
    c.ecx = R32(c.esp + 0x10u);  // 00303227 mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx);  // 0030322B mov ecx, [ecx]
    if (c.ecx != 0) {  // 0030322F jz 0x00303236
        c.ecx = c.ecx + 0x6u;  // 00303231 add ecx, 0x06
        goto loc_00303238;  // 00303234 jmp 0x00303238
    }
    c.ecx = 0u;  // 00303236 xor ecx, ecx
loc_00303238:
    Push(c, 0x0u);  // 00303238 push 0x00
    Push(c, c.ecx);  // 0030323A push ecx
    Push(c, c.esi);  // 0030323B push esi
    CallAt(c, 0x002DF740, 0x00303241);  // 0030323C call 0x002DF740
    c.esp = c.esp + 0xCu;  // 00303241 add esp, 0x0C
    if (c.eax == 0) goto loc_00303253;  // 00303246 jz 0x00303253
    Push(c, 0x0u);  // 00303248 push 0x00
    Push(c, c.esi);  // 0030324A push esi
    CallAt(c, 0x002E3F10, 0x00303250);  // 0030324B call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 00303250 add esp, 0x08
loc_00303253:
    c.esi = Pop(c);  // 00303253 pop esi
loc_00303254:
    return Ret(c);  // 00303254 ret
}
}  // namespace

DECOMP_FUNC(002FB4E0) { decomp::HudElem_ClearByRef(ctx); }
DECOMP_FUNC(002FB5A0) { decomp::Ent_GetMemContext(ctx); }
DECOMP_FUNC(002FD3A0) { decomp::Hud_SetComponentColor(ctx); }
DECOMP_FUNC(002FD4D0) { decomp::Ent_SetRefFlagEF(ctx); }
DECOMP_FUNC(002FD680) { decomp::Ent_SetField428FromString(ctx); }
DECOMP_FUNC(002FD770) { decomp::HudElem_SetTimer7(ctx); }
DECOMP_FUNC(002FD790) { decomp::HudElem_SetTimer6(ctx); }
DECOMP_FUNC(002FD7B0) { decomp::HudElem_SetTimer5(ctx); }
DECOMP_FUNC(002FD820) { decomp::HudElem_SetTimer4(ctx); }
DECOMP_FUNC(002FD890) { decomp::Thunk_24D940(ctx); }
DECOMP_FUNC(002FF060) { decomp::Ent_SetHintString(ctx); }
DECOMP_FUNC(002FF320) { decomp::Ent_UseBy(ctx); }
DECOMP_FUNC(00300320) { decomp::Ent_DebugDrawAnimTrees(ctx); }
DECOMP_FUNC(00300530) { decomp::Ent_AddAnimRef(ctx); }
DECOMP_FUNC(00301650) { decomp::Ent_SetAnimGoalWeight(ctx); }
DECOMP_FUNC(00301790) { decomp::Ent_SetAnimKnob(ctx); }
DECOMP_FUNC(00301BA0) { decomp::Ent_StopScriptedAnim(ctx); }
DECOMP_FUNC(00301F60) { decomp::Ent_SwapModels(ctx); }
DECOMP_FUNC(00302060) { decomp::Ent_LocalToWorld(ctx); }
DECOMP_FUNC(00302190) { decomp::HudElem_SetShaderTimer9(ctx); }
DECOMP_FUNC(003021D0) { decomp::HudElem_SetShaderTimer8(ctx); }
DECOMP_FUNC(003028D0) { decomp::Ent_SetDefaultBounds(ctx); }
DECOMP_FUNC(003029B0) { decomp::Ent_SetContents(ctx); }
DECOMP_FUNC(00303150) { decomp::Ent_AttachTo(ctx); }
DECOMP_FUNC(003031D0) { decomp::Ent_AttachToTag(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the entity list's static init and the at-exit frees of its buffers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_G_EntityList (00376E00): static init: the entity list at 0x97A8C0 (G_EntityList_Init) and its count 0x97D36C cleared
void StaticInit_G_EntityList(X86Context& c) {
    c.eax = 0x97A8C0u;  // 00376E00 mov eax, 0x97A8C0
    CallAt(c, 0x00028040, 0x00376E0A);  // 00376E05 call 0x00028040
    W32(0x97D36Cu, 0x0u);  // 00376E0A mov dword ptr [0x0097D36C], 0x00
    return Ret(c);  // 00376E14 ret
}

// AtExit_FreeAligned_984cec (00379B50): at exit: the entity list change buffer 0x984CEC freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_984cec(X86Context& c) {
    c.eax = R32(0x984CECu);  // 00379B50 mov eax, [0x00984CEC]
    if (c.eax != 0) {  // 00379B57 jz 0x00379B6C
        Push(c, c.eax);  // 00379B59 push eax
        CallAt(c, 0x000939B0, 0x00379B5F);  // 00379B5A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379B5F add esp, 0x04
        W32(0x984CECu, 0x0u);  // 00379B62 mov dword ptr [0x00984CEC], 0x00
    }
    return Ret(c);  // 00379B6C ret
}

// AtExit_g_entityRemoveQueue (00379B70): at exit: the entity remove queue buffer 0x987A78 freed (Mem_AlignedFree) and cleared
void AtExit_g_entityRemoveQueue(X86Context& c) {
    c.eax = R32(0x987A78u);  // 00379B70 mov eax, [0x00987A78]
    if (c.eax != 0) {  // 00379B77 jz 0x00379B8C
        Push(c, c.eax);  // 00379B79 push eax
        CallAt(c, 0x000939B0, 0x00379B7F);  // 00379B7A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379B7F add esp, 0x04
        W32(0x987A78u, 0x0u);  // 00379B82 mov dword ptr [0x00987A78], 0x00
    }
    return Ret(c);  // 00379B8C ret
}

// AtExit_FreeAligned_97a640 (00379B90): at exit: the entity remove list 0x97A640 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_97a640(X86Context& c) {
    c.eax = R32(0x97A640u);  // 00379B90 mov eax, [0x0097A640]
    if (c.eax != 0) {  // 00379B97 jz 0x00379BAC
        Push(c, c.eax);  // 00379B99 push eax
        CallAt(c, 0x000939B0, 0x00379B9F);  // 00379B9A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379B9F add esp, 0x04
        W32(0x97A640u, 0x0u);  // 00379BA2 mov dword ptr [0x0097A640], 0x00
    }
    return Ret(c);  // 00379BAC ret
}
}  // namespace decomp

DECOMP_FUNC(00376E00) { decomp::StaticInit_G_EntityList(ctx); }
DECOMP_FUNC(00379B50) { decomp::AtExit_FreeAligned_984cec(ctx); }
DECOMP_FUNC(00379B70) { decomp::AtExit_g_entityRemoveQueue(ctx); }
DECOMP_FUNC(00379B90) { decomp::AtExit_FreeAligned_97a640(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// GScr_PhysicsStop (00014590): the entity of a handle (its slot's serial matching, the entity set) has its physics released (Entity_ReleasePhysics)
void GScr_PhysicsStop(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00014590 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00014594 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00014596 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000145C0;  // 000145A0 jnl 0x000145C0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000145A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000145A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000145C0;  // 000145AE jnz 0x000145C0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000145B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000145C0;  // 000145B9 jz 0x000145C0
    return Jump(c, 0x00231670);  // 000145BB jmp 0x00231670
loc_000145C0:
    return Ret(c);  // 000145C0 ret
}

// ScrHudElem_Get_04 (00015C70): a script HUD element's (0x94CC88, 0x7C each) word at +4 when in use, else 0
void ScrHudElem_Get_04(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015C70 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015C74 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015C77 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015C87;  // 00015C7C jz 0x00015C87
    if (R32(c.eax) == 0x0u) goto loc_00015C87;  // 00015C81 jz 0x00015C87
    c.eax = R32(c.eax + 0x4u);  // 00015C83 mov eax, [eax+0x04]
    return Ret(c);  // 00015C86 ret
loc_00015C87:
    c.eax = 0u;  // 00015C87 xor eax, eax
    return Ret(c);  // 00015C89 ret
}

// ScrHudElem_Get_08 (00015CB0): a script HUD element's word at +8 when in use, else 0
void ScrHudElem_Get_08(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015CB0 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015CB4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015CB7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015CC7;  // 00015CBC jz 0x00015CC7
    if (R32(c.eax) == 0x0u) goto loc_00015CC7;  // 00015CC1 jz 0x00015CC7
    c.eax = R32(c.eax + 0x8u);  // 00015CC3 mov eax, [eax+0x08]
    return Ret(c);  // 00015CC6 ret
loc_00015CC7:
    c.eax = 0u;  // 00015CC7 xor eax, eax
    return Ret(c);  // 00015CC9 ret
}

// ScrHudElem_Get_14 (00015CF0): a script HUD element's word at +0x14 when in use, else 0
void ScrHudElem_Get_14(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015CF0 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015CF4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015CF7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015D07;  // 00015CFC jz 0x00015D07
    if (R32(c.eax) == 0x0u) goto loc_00015D07;  // 00015D01 jz 0x00015D07
    c.eax = R32(c.eax + 0x14u);  // 00015D03 mov eax, [eax+0x14]
    return Ret(c);  // 00015D06 ret
loc_00015D07:
    c.eax = 0u;  // 00015D07 xor eax, eax
    return Ret(c);  // 00015D09 ret
}

// ScrHudElem_Get_18 (00015D30): a script HUD element's word at +0x18 when in use, else 0
void ScrHudElem_Get_18(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015D30 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015D34 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015D37 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015D47;  // 00015D3C jz 0x00015D47
    if (R32(c.eax) == 0x0u) goto loc_00015D47;  // 00015D41 jz 0x00015D47
    c.eax = R32(c.eax + 0x18u);  // 00015D43 mov eax, [eax+0x18]
    return Ret(c);  // 00015D46 ret
loc_00015D47:
    c.eax = 0u;  // 00015D47 xor eax, eax
    return Ret(c);  // 00015D49 ret
}

// ScrHudElem_GetFloat_6c (00015D70): a script HUD element's float at +0x6C on the x87 stack when in use, else the constant 0x83EAFC
void ScrHudElem_GetFloat_6c(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015D70 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015D74 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015D77 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015D87;  // 00015D7C jz 0x00015D87
    if (R32(c.eax) == 0x0u) goto loc_00015D87;  // 00015D81 jz 0x00015D87
    x87_push(c, double(F(c.eax + 0x6Cu)));  // 00015D83 fld [eax+0x6C]
    return Ret(c);  // 00015D86 ret
loc_00015D87:
    x87_push(c, double(F(0x83EAFCu)));  // 00015D87 fld [0x0083EAFC]
    return Ret(c);  // 00015D8D ret
}

// ScrHudElem_GetFloat_0c (00015DB0): a script HUD element's float at +0xC on the x87 stack when in use, else the constant 0x83EAFC
void ScrHudElem_GetFloat_0c(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015DB0 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015DB4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015DB7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015DC7;  // 00015DBC jz 0x00015DC7
    if (R32(c.eax) == 0x0u) goto loc_00015DC7;  // 00015DC1 jz 0x00015DC7
    x87_push(c, double(F(c.eax + 0xCu)));  // 00015DC3 fld [eax+0x0C]
    return Ret(c);  // 00015DC6 ret
loc_00015DC7:
    x87_push(c, double(F(0x83EAFCu)));  // 00015DC7 fld [0x0083EAFC]
    return Ret(c);  // 00015DCD ret
}

// ScrHudElem_GetAlpha (00015DF0): a script HUD element's alpha byte (+0x1F) in al when in use, else 0
void ScrHudElem_GetAlpha(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015DF0 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015DF4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015DF7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015E07;  // 00015DFC jz 0x00015E07
    if (R32(c.eax) == 0x0u) goto loc_00015E07;  // 00015E01 jz 0x00015E07
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x1Fu)));  // 00015E03 mov al, byte ptr [eax+0x1F]
    return Ret(c);  // 00015E06 ret
loc_00015E07:
    SetLow8(c.eax, 0u);  // 00015E07 xor al, al
    return Ret(c);  // 00015E09 ret
}

// ScrHudElem_SetColorByte0 (00015E10): a script HUD element's colour byte +0x1C set when in use
void ScrHudElem_SetColorByte0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015E10 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015E14 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015E17 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015E2A;  // 00015E1C jz 0x00015E2A
    if (R32(c.eax) == 0x0u) goto loc_00015E2A;  // 00015E21 jz 0x00015E2A
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00015E23 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 00015E27 mov byte ptr [eax+0x1C], cl
loc_00015E2A:
    return Ret(c);  // 00015E2A ret
}

// ScrHudElem_GetColorByte0 (00015E30): a script HUD element's colour byte +0x1C in al when in use, else 0
void ScrHudElem_GetColorByte0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015E30 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015E34 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015E37 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015E47;  // 00015E3C jz 0x00015E47
    if (R32(c.eax) == 0x0u) goto loc_00015E47;  // 00015E41 jz 0x00015E47
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x1Cu)));  // 00015E43 mov al, byte ptr [eax+0x1C]
    return Ret(c);  // 00015E46 ret
loc_00015E47:
    SetLow8(c.eax, 0u);  // 00015E47 xor al, al
    return Ret(c);  // 00015E49 ret
}

// ScrHudElem_SetColorByte1 (00015E50): a script HUD element's colour byte +0x1D set when in use
void ScrHudElem_SetColorByte1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015E50 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015E54 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015E57 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015E6A;  // 00015E5C jz 0x00015E6A
    if (R32(c.eax) == 0x0u) goto loc_00015E6A;  // 00015E61 jz 0x00015E6A
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00015E63 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x1Du, uint8_t((c.ecx & 0xFF)));  // 00015E67 mov byte ptr [eax+0x1D], cl
loc_00015E6A:
    return Ret(c);  // 00015E6A ret
}

// ScrHudElem_GetColorByte1 (00015E70): a script HUD element's colour byte +0x1D in al when in use, else 0
void ScrHudElem_GetColorByte1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015E70 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015E74 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015E77 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015E87;  // 00015E7C jz 0x00015E87
    if (R32(c.eax) == 0x0u) goto loc_00015E87;  // 00015E81 jz 0x00015E87
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x1Du)));  // 00015E83 mov al, byte ptr [eax+0x1D]
    return Ret(c);  // 00015E86 ret
loc_00015E87:
    SetLow8(c.eax, 0u);  // 00015E87 xor al, al
    return Ret(c);  // 00015E89 ret
}

// ScrHudElem_SetColorByte2 (00015E90): a script HUD element's colour byte +0x1E set when in use
void ScrHudElem_SetColorByte2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015E90 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015E94 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015E97 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015EAA;  // 00015E9C jz 0x00015EAA
    if (R32(c.eax) == 0x0u) goto loc_00015EAA;  // 00015EA1 jz 0x00015EAA
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 00015EA3 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x1Eu, uint8_t((c.ecx & 0xFF)));  // 00015EA7 mov byte ptr [eax+0x1E], cl
loc_00015EAA:
    return Ret(c);  // 00015EAA ret
}

// ScrHudElem_GetColorByte2 (00015EB0): a script HUD element's colour byte +0x1E in al when in use, else 0
void ScrHudElem_GetColorByte2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00015EB0 mov eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 00015EB4 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 00015EB7 add eax, 0x94CC88
    if (c.eax == 0) goto loc_00015EC7;  // 00015EBC jz 0x00015EC7
    if (R32(c.eax) == 0x0u) goto loc_00015EC7;  // 00015EC1 jz 0x00015EC7
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x1Eu)));  // 00015EC3 mov al, byte ptr [eax+0x1E]
    return Ret(c);  // 00015EC6 ret
loc_00015EC7:
    SetLow8(c.eax, 0u);  // 00015EC7 xor al, al
    return Ret(c);  // 00015EC9 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00014590) { decomp::GScr_PhysicsStop(ctx); }
DECOMP_FUNC(00015C70) { decomp::ScrHudElem_Get_04(ctx); }
DECOMP_FUNC(00015CB0) { decomp::ScrHudElem_Get_08(ctx); }
DECOMP_FUNC(00015CF0) { decomp::ScrHudElem_Get_14(ctx); }
DECOMP_FUNC(00015D30) { decomp::ScrHudElem_Get_18(ctx); }
DECOMP_FUNC(00015D70) { decomp::ScrHudElem_GetFloat_6c(ctx); }
DECOMP_FUNC(00015DB0) { decomp::ScrHudElem_GetFloat_0c(ctx); }
DECOMP_FUNC(00015DF0) { decomp::ScrHudElem_GetAlpha(ctx); }
DECOMP_FUNC(00015E10) { decomp::ScrHudElem_SetColorByte0(ctx); }
DECOMP_FUNC(00015E30) { decomp::ScrHudElem_GetColorByte0(ctx); }
DECOMP_FUNC(00015E50) { decomp::ScrHudElem_SetColorByte1(ctx); }
DECOMP_FUNC(00015E70) { decomp::ScrHudElem_GetColorByte1(ctx); }
DECOMP_FUNC(00015E90) { decomp::ScrHudElem_SetColorByte2(ctx); }
DECOMP_FUNC(00015EB0) { decomp::ScrHudElem_GetColorByte2(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: cod notes, a debug entity count and the spawn function list static init.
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

// G_StartCodNote (002A8260): starts a cod note: its two parameters (+0x10, +0x14) set, the started flag (+0x19) set, and a jump to its handler's start (vtable +8 of +0xC)
void G_StartCodNote(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002A8260 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 002A8264 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002A8268 mov edx, [esp+0x0C]
    W32(c.eax + 0x10u, c.ecx);  // 002A826C mov [eax+0x10], ecx
    W8(c.eax + 0x19u, uint8_t(0x1u));  // 002A826F mov byte ptr [eax+0x19], 0x01
    W32(c.eax + 0x14u, c.edx);  // 002A8273 mov [eax+0x14], edx
    c.eax = R32(c.eax + 0xCu);  // 002A8276 mov eax, [eax+0x0C]
    c.edx = R32(c.eax);  // 002A8279 mov edx, [eax]
    c.ecx = c.eax;  // 002A827B mov ecx, eax
    return Jump(c, R32(c.edx + 0x8u));  // 002A827D jmp [edx+0x08]
}

// G_CountEntityTypes (002AE950): counts the entities of the list 0x97D370 (count 0x97D36C) by type (their first byte) into a local table that is then dropped (a debug count with no effect)
void G_CountEntityTypes(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 002AE950 sub esp, 0x44
    c.eax = 0u;  // 002AE953 xor eax, eax
    W32(c.esp, c.eax);  // 002AE955 mov [esp], eax
    W32(c.esp + 0x4u, c.eax);  // 002AE958 mov [esp+0x04], eax
    W32(c.esp + 0x8u, c.eax);  // 002AE95C mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.eax);  // 002AE960 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 002AE964 mov [esp+0x10], eax
    c.edx = R32(0x97D36Cu);  // 002AE968 mov edx, [0x0097D36C]
    W32(c.esp + 0x14u, c.eax);  // 002AE96E mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 002AE972 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 002AE976 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 002AE97A mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 002AE97E mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 002AE982 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 002AE986 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 002AE98A mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.eax);  // 002AE98E mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.eax);  // 002AE992 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.eax);  // 002AE996 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.eax);  // 002AE99A mov [esp+0x40], eax
    c.eax = 0x97D370u;  // 002AE99E mov eax, 0x97D370
    c.edx = c.edx * 4 + 0x97D370u;  // 002AE9A3 lea edx, [edx*4+0x97D370]
    if (c.edx == c.eax) goto loc_002AE9CC;  // 002AE9AC jz 0x002AE9CC
    Push(c, c.esi);  // 002AE9AE push esi
loc_002AE9B0:
    c.ecx = R32(c.eax);  // 002AE9B0 mov ecx, [eax]
    if (c.ecx != 0) {  // 002AE9B4 jz 0x002AE9C4
        c.ecx = uint32_t(R8(c.ecx));  // 002AE9B6 movzx ecx, byte ptr [ecx]
        c.esi = R32(c.esp + c.ecx * 4 + 0x4u);  // 002AE9B9 mov esi, [esp+ecx*4+0x04]
        c.ecx = c.esp + c.ecx * 4 + 0x4u;  // 002AE9BD lea ecx, [esp+ecx*4+0x04]
        c.esi = c.esi + 1u;  // 002AE9C1 inc esi
        W32(c.ecx, c.esi);  // 002AE9C2 mov [ecx], esi
    }
    c.eax = c.eax + 0x4u;  // 002AE9C4 add eax, 0x04
    if (c.eax != c.edx) goto loc_002AE9B0;  // 002AE9C9 jnz 0x002AE9B0
    c.esi = Pop(c);  // 002AE9CB pop esi
loc_002AE9CC:
    c.esp = c.esp + 0x44u;  // 002AE9CC add esp, 0x44
    return Ret(c);  // 002AE9CF ret
}

// G_FreeAllCodNotes (002C4070): frees every cod note: takes each off the list 0x8DDA50 (count 0x8DDA4C) and CodNote_Free until the list is empty
void G_FreeAllCodNotes(X86Context& c) {
    if (R32(0x8DDA50u) == 0x8DDA54u) goto loc_002C40B8;  // 002C407A jz 0x002C40B8
    c.esp = c.esp;  // 002C407C lea esp, [esp]
loc_002C4080:
    c.eax = R32(0x8DDA58u);  // 002C4080 mov eax, [0x008DDA58]
    if (c.eax == 0x8DDA50u) {  // 002C408A jnz 0x002C4090
        c.eax = 0u;  // 002C408C xor eax, eax
        goto loc_002C40A3;  // 002C408E jmp 0x002C40A3
    }
    c.ecx = R32(c.eax + 0x4u);  // 002C4090 mov ecx, [eax+0x04]
    W32(0x8DDA58u, c.ecx);  // 002C4093 mov [0x008DDA58], ecx
    c.edx = R32(c.eax);  // 002C4099 mov edx, [eax]
    W32(c.ecx, c.edx);  // 002C409B mov [ecx], edx
    W32(0x8DDA4Cu, R32(0x8DDA4Cu) - 1u);  // 002C409D dec [0x008DDA4C]
loc_002C40A3:
    Push(c, c.eax);  // 002C40A3 push eax
    CallAt(c, 0x002BE860, 0x002C40A9);  // 002C40A4 call 0x002BE860
    c.eax = R32(0x8DDA50u);  // 002C40A9 mov eax, [0x008DDA50]
    c.esp = c.esp + 0x4u;  // 002C40AE add esp, 0x04
    if (c.eax != 0x8DDA54u) goto loc_002C4080;  // 002C40B6 jnz 0x002C4080
loc_002C40B8:
    return Ret(c);  // 002C40B8 ret
}

// G_FreeCodNote (002C40C0): frees one cod note: unlinks it from the list 0x8DDA50 when it is in it (count 0x8DDA4C) and jumps to CodNote_Free; a note not in the list jumps to Sys_DebugBreak
void G_FreeCodNote(X86Context& c) {
    c.edx = R32(0x8DDA50u);  // 002C40C0 mov edx, [0x008DDA50]
    c.eax = R32(c.edx);  // 002C40C6 mov eax, [edx]
    if (c.eax == 0) goto loc_002C40DC;  // 002C40CA jz 0x002C40DC
    c.ecx = R32(c.esp + 0x4u);  // 002C40CC mov ecx, [esp+0x04]
loc_002C40D0:
    if (c.edx == c.ecx) goto loc_002C40E1;  // 002C40D2 jz 0x002C40E1
    c.edx = c.eax;  // 002C40D4 mov edx, eax
    c.eax = R32(c.eax);  // 002C40D6 mov eax, [eax]
    if (c.eax != 0) goto loc_002C40D0;  // 002C40DA jnz 0x002C40D0
loc_002C40DC:
    return Jump(c, 0x00042460);  // 002C40DC jmp 0x00042460
loc_002C40E1:
    c.eax = R32(c.ecx);  // 002C40E1 mov eax, [ecx]
    if (c.eax == 0) goto loc_002C40DC;  // 002C40E5 jz 0x002C40DC
    c.edx = R32(c.ecx + 0x4u);  // 002C40E7 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 002C40EA mov [eax+0x04], edx
    c.eax = R32(c.ecx + 0x4u);  // 002C40ED mov eax, [ecx+0x04]
    c.edx = R32(c.ecx);  // 002C40F0 mov edx, [ecx]
    W32(c.eax, c.edx);  // 002C40F2 mov [eax], edx
    W32(c.ecx, 0x0u);  // 002C40F4 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 002C40FA mov dword ptr [ecx+0x04], 0x00
    W32(0x8DDA4Cu, R32(0x8DDA4Cu) - 1u);  // 002C4101 dec [0x008DDA4C]
    W32(c.esp + 0x4u, c.ecx);  // 002C4107 mov [esp+0x04], ecx
    return Jump(c, 0x002BE860);  // 002C410B jmp 0x002BE860
}

// StaticInit_SpawnFuncList (00377660): static init: the spawn function list 0x983E1C (its head node and a 9-entry table built, two 1 words) and its at-exit (0x379C10) registered
void StaticInit_SpawnFuncList(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00377660 sub esp, 0x08
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3u)));  // 00377663 mov al, byte ptr [esp+0x03]
    W8(0x983E1Cu, uint8_t((c.eax & 0xFF)));  // 00377667 mov byte ptr [0x00983E1C], al
    CallAt(c, 0x000215E0, 0x00377671);  // 0037766C call 0x000215E0
    c.ecx = c.esp + 0x4u;  // 00377671 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00377675 push ecx
    Push(c, 0x983E2Cu);  // 00377676 push 0x983E2C
    c.ecx = 0x9u;  // 0037767B mov ecx, 0x09
    W32(0x983E24u, c.eax);  // 00377680 mov [0x00983E24], eax
    W32(0x983E28u, 0x0u);  // 00377685 mov dword ptr [0x00983E28], 0x00
    W32(c.esp + 0xCu, c.eax);  // 0037768F mov [esp+0x0C], eax
    CallAt(c, 0x00028BD0, 0x00377698);  // 00377693 call 0x00028BD0
    c.eax = 0x1u;  // 00377698 mov eax, 0x01
    Push(c, 0x379C10u);  // 0037769D push 0x379C10
    W32(0x983E3Cu, c.eax);  // 003776A2 mov [0x00983E3C], eax
    W32(0x983E40u, c.eax);  // 003776A7 mov [0x00983E40], eax
    CallAt(c, 0x001EED36, 0x003776B1);  // 003776AC call 0x001EED36
    c.esp = c.esp + 0xCu;  // 003776B1 add esp, 0x0C
    return Ret(c);  // 003776B4 ret
}
}  // namespace decomp

DECOMP_FUNC(002A8260) { decomp::G_StartCodNote(ctx); }
DECOMP_FUNC(002AE950) { decomp::G_CountEntityTypes(ctx); }
DECOMP_FUNC(002C4070) { decomp::G_FreeAllCodNotes(ctx); }
DECOMP_FUNC(002C40C0) { decomp::G_FreeCodNote(ctx); }
DECOMP_FUNC(00377660) { decomp::StaticInit_SpawnFuncList(ctx); }
// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// G_GatherEntsByIntField (00028F60): the entities of the list 0x97D370 (count 0x97D36C) whose int at the given offset equals the value appended to the list at esi (at most 0x1000)
void G_GatherEntsByIntField(X86Context& c) {
    Push(c, c.ebp);  // 00028F60 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00028F61 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 00028F65 push edi
    c.edi = R32(0x97D36Cu);  // 00028F66 mov edi, [0x0097D36C]
    c.edx = 0x97D370u;  // 00028F6C mov edx, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 00028F71 lea edi, [edi*4+0x97D370]
    if (c.edi == c.edx) goto loc_00028FA4;  // 00028F7A jz 0x00028FA4
    Push(c, c.ebx);  // 00028F7C push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00028F7D mov ebx, [esp+0x14]
loc_00028F81:
    c.eax = R32(c.edx);  // 00028F81 mov eax, [edx]
    if (c.eax == 0) goto loc_00028F9C;  // 00028F85 jz 0x00028F9C
    if (R32(c.eax + c.ebp * 1) != c.ebx) goto loc_00028F9C;  // 00028F8A jnz 0x00028F9C
    c.ecx = R32(c.esi);  // 00028F8C mov ecx, [esi]
    if (int32_t(c.ecx) >= int32_t(0x1000u)) goto loc_00028F9C;  // 00028F94 jnl 0x00028F9C
    W32(c.esi + c.ecx * 4 + 0x4u, c.eax);  // 00028F96 mov [esi+ecx*4+0x04], eax
    W32(c.esi, R32(c.esi) + 1u);  // 00028F9A inc [esi]
loc_00028F9C:
    c.edx = c.edx + 0x4u;  // 00028F9C add edx, 0x04
    if (c.edx != c.edi) goto loc_00028F81;  // 00028FA1 jnz 0x00028F81
    c.ebx = Pop(c);  // 00028FA3 pop ebx
loc_00028FA4:
    c.edi = Pop(c);  // 00028FA4 pop edi
    c.ebp = Pop(c);  // 00028FA5 pop ebp
    return Ret(c);  // 00028FA6 ret
}

// G_GatherEntsByShortField (00028FB0): the entities of the list 0x97D370 whose short at the given offset equals bx appended to the list at esi (at most 0x1000)
void G_GatherEntsByShortField(X86Context& c) {
    Push(c, c.ebp);  // 00028FB0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00028FB1 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 00028FB5 push edi
    c.edi = R32(0x97D36Cu);  // 00028FB6 mov edi, [0x0097D36C]
    c.edx = 0x97D370u;  // 00028FBC mov edx, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 00028FC1 lea edi, [edi*4+0x97D370]
    if (c.edi == c.edx) goto loc_00028FF3;  // 00028FCA jz 0x00028FF3
    c.esp = c.esp;  // 00028FCC lea esp, [esp]
loc_00028FD0:
    c.eax = R32(c.edx);  // 00028FD0 mov eax, [edx]
    if (c.eax == 0) goto loc_00028FEC;  // 00028FD4 jz 0x00028FEC
    if (uint32_t(R16(c.eax + c.ebp * 1)) != (c.ebx & 0xFFFF)) goto loc_00028FEC;  // 00028FDA jnz 0x00028FEC
    c.ecx = R32(c.esi);  // 00028FDC mov ecx, [esi]
    if (int32_t(c.ecx) >= int32_t(0x1000u)) goto loc_00028FEC;  // 00028FE4 jnl 0x00028FEC
    W32(c.esi + c.ecx * 4 + 0x4u, c.eax);  // 00028FE6 mov [esi+ecx*4+0x04], eax
    W32(c.esi, R32(c.esi) + 1u);  // 00028FEA inc [esi]
loc_00028FEC:
    c.edx = c.edx + 0x4u;  // 00028FEC add edx, 0x04
    if (c.edx != c.edi) goto loc_00028FD0;  // 00028FF1 jnz 0x00028FD0
loc_00028FF3:
    c.edi = Pop(c);  // 00028FF3 pop edi
    c.ebp = Pop(c);  // 00028FF4 pop ebp
    return Ret(c);  // 00028FF5 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00028F60) { decomp::G_GatherEntsByIntField(ctx); }
DECOMP_FUNC(00028FB0) { decomp::G_GatherEntsByShortField(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: spawn points, dropped items, boosts, damage feedback, doors and cod notes.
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

// G_FreeDroppedItems (0024CD70): frees the dropped items that have timed out (0x98540C)
void G_FreeDroppedItems(X86Context& c) {
    Push(c, c.ebx);  // 0024CD70 push ebx
    Push(c, c.esi);  // 0024CD71 push esi
    Push(c, c.edi);  // 0024CD72 push edi
    c.edx = 0x985E34u;  // 0024CD73 mov edx, 0x985E34
    c.edi = 0x8u;  // 0024CD78 mov edi, 0x08
    c.esi = 0xCu;  // 0024CD7D mov esi, 0x0C
loc_0024CD82:
    c.ecx = R32(c.edx - 0x4u);  // 0024CD82 mov ecx, [edx-0x04]
    c.eax = c.ecx;  // 0024CD85 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024CD87 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024CDBF;  // 0024CD91 jnl 0x0024CDBF
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0024CD93 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024CD9A shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0024CDBF;  // 0024CD9F jnz 0x0024CDBF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0024CDA1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0024CDBF;  // 0024CDAA jz 0x0024CDBF
    W32(c.eax + 0x32Cu, c.esi);  // 0024CDAC mov [eax+0x32C], esi
    c.ecx = R32(0x98540Cu);  // 0024CDB2 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0024CDB8 inc ecx
    W32(c.eax + 0x328u, c.ecx);  // 0024CDB9 mov [eax+0x328], ecx
loc_0024CDBF:
    c.ecx = R32(c.edx);  // 0024CDBF mov ecx, [edx]
    c.eax = c.ecx;  // 0024CDC1 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024CDC3 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024CDFB;  // 0024CDCD jnl 0x0024CDFB
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0024CDCF mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024CDD6 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0024CDFB;  // 0024CDDB jnz 0x0024CDFB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0024CDDD mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0024CDFB;  // 0024CDE6 jz 0x0024CDFB
    W32(c.eax + 0x32Cu, c.esi);  // 0024CDE8 mov [eax+0x32C], esi
    c.ecx = R32(0x98540Cu);  // 0024CDEE mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0024CDF4 inc ecx
    W32(c.eax + 0x328u, c.ecx);  // 0024CDF5 mov [eax+0x328], ecx
loc_0024CDFB:
    c.ecx = R32(c.edx + 0x4u);  // 0024CDFB mov ecx, [edx+0x04]
    c.eax = c.ecx;  // 0024CDFE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024CE00 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024CE38;  // 0024CE0A jnl 0x0024CE38
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0024CE0C mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024CE13 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0024CE38;  // 0024CE18 jnz 0x0024CE38
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0024CE1A mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0024CE38;  // 0024CE23 jz 0x0024CE38
    W32(c.eax + 0x32Cu, c.esi);  // 0024CE25 mov [eax+0x32C], esi
    c.ecx = R32(0x98540Cu);  // 0024CE2B mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0024CE31 inc ecx
    W32(c.eax + 0x328u, c.ecx);  // 0024CE32 mov [eax+0x328], ecx
loc_0024CE38:
    c.ecx = R32(c.edx + 0x8u);  // 0024CE38 mov ecx, [edx+0x08]
    c.eax = c.ecx;  // 0024CE3B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024CE3D and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024CE75;  // 0024CE47 jnl 0x0024CE75
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0024CE49 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024CE50 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0024CE75;  // 0024CE55 jnz 0x0024CE75
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0024CE57 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0024CE75;  // 0024CE60 jz 0x0024CE75
    W32(c.eax + 0x32Cu, c.esi);  // 0024CE62 mov [eax+0x32C], esi
    c.ecx = R32(0x98540Cu);  // 0024CE68 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0024CE6E inc ecx
    W32(c.eax + 0x328u, c.ecx);  // 0024CE6F mov [eax+0x328], ecx
loc_0024CE75:
    c.edx = c.edx + 0x10u;  // 0024CE75 add edx, 0x10
    c.edi = c.edi - 1u;  // 0024CE78 dec edi
    if (c.edi != 0) goto loc_0024CD82;  // 0024CE79 jnz 0x0024CD82
    c.edi = Pop(c);  // 0024CE7F pop edi
    c.esi = Pop(c);  // 0024CE80 pop esi
    c.ebx = Pop(c);  // 0024CE81 pop ebx
    return Ret(c);  // 0024CE82 ret
}

// ConcatArgs (0024D250): the command arguments from the given one on, joined by spaces into a buffer (0x934248)
void ConcatArgs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 0024D250 mov eax, [0x00934248]
    c.esp = c.esp - 0x100u;  // 0024D255 sub esp, 0x100
    Push(c, c.ebx);  // 0024D25B push ebx
    Push(c, c.ebp);  // 0024D25C push ebp
    Push(c, c.edi);  // 0024D25D push edi
    c.edi = 0u;  // 0024D25E xor edi, edi
    ua = c.ecx; ub = c.eax;
    c.ebx = c.eax;  // 0024D262 mov ebx, eax
    c.ebp = c.ecx;  // 0024D264 mov ebp, ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0024D2FF;  // 0024D266 jnl 0x0024D2FF
    Push(c, c.esi);  // 0024D26C push esi
    goto loc_0024D274;  // 0024D26D jmp 0x0024D274
loc_0024D26F:
    c.eax = R32(0x934248u);  // 0024D26F mov eax, [0x00934248]
loc_0024D274:
    ua = c.ebp; ub = c.eax;
    c.eax = 0x82DFEBu;  // 0024D276 mov eax, 0x82DFEB
    if (ua < ub) {  // 0024D27B jnb 0x0024D284
        c.eax = R32(c.ebp * 4 + 0x92DF90u);  // 0024D27D mov eax, [ebp*4+0x92DF90]
    }
    Push(c, 0xFFu);  // 0024D284 push 0xFF
    Push(c, c.eax);  // 0024D289 push eax
    c.eax = c.esp + 0x18u;  // 0024D28A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0024D28E push eax
    CallAt(c, 0x001EED80, 0x0024D294);  // 0024D28F call 0x001EED80
    c.eax = c.esp + 0x1Cu;  // 0024D294 lea eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0024D298 add esp, 0x0C
    W8(c.esp + 0x10Fu, uint8_t(0x0u));  // 0024D29B mov byte ptr [esp+0x10F], 0x00
    c.edx = c.eax + 0x1u;  // 0024D2A3 lea edx, [eax+0x01]
loc_0024D2A6:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0024D2A6 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0024D2A8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0024D2A6;  // 0024D2AB jnz 0x0024D2A6
    c.eax = c.eax - c.edx;  // 0024D2AD sub eax, edx
    c.edx = c.eax + c.edi * 1;  // 0024D2AF lea edx, [eax+edi*1]
    if (int32_t(c.edx) < int32_t(0xFFu)) {  // 0024D2B8 jnl 0x0024D2E8
        c.ecx = c.eax;  // 0024D2BA mov ecx, eax
        c.ecx = c.ecx >> 2u;  // 0024D2BC shr ecx, 0x02
        c.edi = c.edi + 0x98B858u;  // 0024D2BF lea edi, [edi+0x98B858]
        c.esi = c.esp + 0x10u;  // 0024D2C5 lea esi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 0024D2C9 rep movsd
        c.ecx = c.eax;  // 0024D2CB mov ecx, eax
        c.ecx = c.ecx & 0x3u;  // 0024D2CD and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 0024D2D0 rep movsb
        c.ecx = c.ebx - 0x1u;  // 0024D2D2 lea ecx, [ebx-0x01]
        ua = c.ebp; ub = c.ecx;
        c.edi = c.edx;  // 0024D2D7 mov edi, edx
        if (ua != ub) {  // 0024D2D9 jz 0x0024D2E3
            W8(c.edi + 0x98B858u, uint8_t(0x20u));  // 0024D2DB mov byte ptr [edi+0x98B858], 0x20
            c.edi = c.edi + 1u;  // 0024D2E2 inc edi
        }
        c.ebp = c.ebp + 1u;  // 0024D2E3 inc ebp
        if (int32_t(c.ebp) < int32_t(c.ebx)) goto loc_0024D26F;  // 0024D2E6 jl 0x0024D26F
    }
    c.esi = Pop(c);  // 0024D2E8 pop esi
    W8(c.edi + 0x98B858u, uint8_t(0x0u));  // 0024D2E9 mov byte ptr [edi+0x98B858], 0x00
    c.edi = Pop(c);  // 0024D2F0 pop edi
    c.ebp = Pop(c);  // 0024D2F1 pop ebp
    c.eax = 0x98B858u;  // 0024D2F2 mov eax, 0x98B858
    c.ebx = Pop(c);  // 0024D2F7 pop ebx
    c.esp = c.esp + 0x100u;  // 0024D2F8 add esp, 0x100
    return Ret(c);  // 0024D2FE ret
loc_0024D2FF:
    W8(c.edi + 0x98B858u, uint8_t(0x0u));  // 0024D2FF mov byte ptr [edi+0x98B858], 0x00
    c.edi = Pop(c);  // 0024D306 pop edi
    c.ebp = Pop(c);  // 0024D307 pop ebp
    c.eax = 0x98B858u;  // 0024D308 mov eax, 0x98B858
    c.ebx = Pop(c);  // 0024D30D pop ebx
    c.esp = c.esp + 0x100u;  // 0024D30E add esp, 0x100
    return Ret(c);  // 0024D314 ret
}

// Think_BoostNearbyPlayer (0024E1D0): the boost think: pushes a player within its range along its direction
void Think_BoostNearbyPlayer(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.xmm[0].f[0] = float(int32_t(R32(0x98540Cu)));  // 0024E1D0 cvtsi2ss xmm0, [0x0098540C]
    Push(c, c.ebx);  // 0024E1D8 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0024E1D9 mov ebx, [esp+0x08]
    if (c.xmm[0].f[0] > F(c.ebx + 0x38Cu)) {  // 0024E1E4 jbe 0x0024E1F0
        W32(c.ebx + 0x32Cu, 0xCu);  // 0024E1E6 mov dword ptr [ebx+0x32C], 0x0C
    }
    c.eax = R32(0x98540Cu);  // 0024E1F0 mov eax, [0x0098540C]
    Push(c, c.esi);  // 0024E1F5 push esi
    c.eax = c.eax + 0x64u;  // 0024E1F6 add eax, 0x64
    Push(c, c.edi);  // 0024E1F9 push edi
    W32(c.ebx + 0x328u, c.eax);  // 0024E1FA mov [ebx+0x328], eax
    c.ecx = R32(0x97A75Cu);  // 0024E200 mov ecx, [0x0097A75C]
    Push(c, c.ecx);  // 0024E206 push ecx
    c.edi = 0x260u;  // 0024E207 mov edi, 0x260
    c.esi = 0x97A8C0u;  // 0024E20C mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x0024E216);  // 0024E211 call 0x0024D700
    ua = c.eax;
    c.edi = Pop(c);  // 0024E218 pop edi
    c.esi = Pop(c);  // 0024E219 pop esi
    if (ua == 0) goto loc_0024E2BD;  // 0024E21A jz 0x0024E2BD
    x87_push(c, double(F(c.eax + 0x140u)));  // 0024E220 fld [eax+0x140]
    { uint32_t ea = (uint32_t)(c.ebx + 0x140u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024E226 fsub [ebx+0x140]
    x87_push(c, double(F(c.eax + 0x144u)));  // 0024E22C fld [eax+0x144]
    { uint32_t ea = (uint32_t)(c.ebx + 0x144u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024E232 fsub [ebx+0x144]
    x87_push(c, double(F(c.eax + 0x148u)));  // 0024E238 fld [eax+0x148]
    { uint32_t ea = (uint32_t)(c.ebx + 0x148u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024E23E fsub [ebx+0x148]
    { double v = ST(c, 0); x87_push(c, v); }  // 0024E244 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024E246 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 0024E248 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024E24A fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0024E24C faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0024E24E fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024E250 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0024E252 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0024E254 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 0024E256 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E258 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E25A fstp st0
    x87_push(c, double(F(0x83EBF4u)));  // 0024E25C fld [0x0083EBF4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0024E262 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024E264 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E266 fstp st0
    if (da > db) goto loc_0024E2BD;  // 0024E268 jnbe 0x0024E2BD
    c.ecx = R32(c.eax + 0x23Cu);  // 0024E26A mov ecx, [eax+0x23C]
    c.edx = R32(c.ecx + 0x10u);  // 0024E270 mov edx, [ecx+0x10]
    W32(c.ecx + 0x10u, c.edx);  // 0024E273 mov [ecx+0x10], edx
    c.ecx = R32(c.eax + 0x23Cu);  // 0024E276 mov ecx, [eax+0x23C]
    c.edx = R32(c.ecx + 0x14u);  // 0024E27C mov edx, [ecx+0x14]
    W32(c.ecx + 0x14u, c.edx);  // 0024E27F mov [ecx+0x14], edx
    c.ecx = R32(c.eax + 0x23Cu);  // 0024E282 mov ecx, [eax+0x23C]
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 0024E288 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EF04u);  // 0024E28D addss xmm0, [0x0083EF04]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 0024E295 movss [ecx+0x18], xmm0
    c.ecx = R32(c.eax + 0x23Cu);  // 0024E29A mov ecx, [eax+0x23C]
    c.edx = R32(c.ecx + 0x30u);  // 0024E2A0 mov edx, [ecx+0x30]
    if (c.edx != 0) goto loc_0024E2BD;  // 0024E2A5 jnz 0x0024E2BD
    c.edx = c.ecx;  // 0024E2A7 mov edx, ecx
    W32(c.edx + 0x30u, 0x32u);  // 0024E2A9 mov dword ptr [edx+0x30], 0x32
    c.eax = R32(c.eax + 0x23Cu);  // 0024E2B0 mov eax, [eax+0x23C]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x200u);  // 0024E2B6 or dword ptr [eax+0x2C], 0x200
loc_0024E2BD:
    c.ebx = Pop(c);  // 0024E2BD pop ebx
    return Ret(c);  // 0024E2BE ret
}

// SelectNearestDeathmatchSpawnPoint (0024EF50): the deathmatch spawn point nearest to a point
void SelectNearestDeathmatchSpawnPoint(X86Context& c) {
    double da = 0, db = 0;
    LoadSS(c, 0, R32(0x83EF20u));  // 0024EF50 movss xmm0, dword ptr [0x0083EF20]
    c.esp = c.esp - 0x8u;  // 0024EF58 sub esp, 0x08
    Push(c, c.ebx);  // 0024EF5B push ebx
    c.ebx = R32(0x97A700u);  // 0024EF5C mov ebx, [0x0097A700]
    Push(c, c.esi);  // 0024EF62 push esi
    c.esi = R32(0x97D36Cu);  // 0024EF63 mov esi, [0x0097D36C]
    c.eax = 0u;  // 0024EF69 xor eax, eax
    c.esi = c.esi * 4 + 0x97D370u;  // 0024EF6B lea esi, [esi*4+0x97D370]
    c.ecx = 0x97D370u;  // 0024EF72 mov ecx, 0x97D370
loc_0024EF77:
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0024EF77 movss [esp+0x0C], xmm0
    c.ecx = c.ecx;  // 0024EF7D lea ecx, [ecx]
loc_0024EF80:
    if (c.ecx == c.esi) goto loc_0024EF9F;  // 0024EF82 jz 0x0024EF9F
loc_0024EF84:
    c.edx = R32(c.ecx);  // 0024EF84 mov edx, [ecx]
    if (c.edx == 0) goto loc_0024EF98;  // 0024EF88 jz 0x0024EF98
    c.edx = R32(c.edx + 0x260u);  // 0024EF8A mov edx, [edx+0x260]
    if (c.edx == 0) goto loc_0024EF98;  // 0024EF92 jz 0x0024EF98
    if (c.edx == c.ebx) goto loc_0024EFA5;  // 0024EF96 jz 0x0024EFA5
loc_0024EF98:
    c.ecx = c.ecx + 0x4u;  // 0024EF98 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_0024EF84;  // 0024EF9D jnz 0x0024EF84
loc_0024EF9F:
    c.esi = Pop(c);  // 0024EF9F pop esi
    c.ebx = Pop(c);  // 0024EFA0 pop ebx
    c.esp = c.esp + 0x8u;  // 0024EFA1 add esp, 0x08
    return Ret(c);  // 0024EFA4 ret
loc_0024EFA5:
    if (c.ecx == c.esi) goto loc_0024EF9F;  // 0024EFA7 jz 0x0024EF9F
    c.edx = R32(c.ecx);  // 0024EFA9 mov edx, [ecx]
    x87_push(c, double(F(c.edx + 0x140u)));  // 0024EFAB fld [edx+0x140]
    c.ecx = c.ecx + 0x4u;  // 0024EFB1 add ecx, 0x04
    { uint32_t ea = (uint32_t)(c.edi); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024EFB4 fsub [edi]
    x87_push(c, double(F(c.edx + 0x144u)));  // 0024EFB6 fld [edx+0x144]
    { uint32_t ea = (uint32_t)(c.edi + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024EFBC fsub [edi+0x04]
    x87_push(c, double(F(c.edx + 0x148u)));  // 0024EFBF fld [edx+0x148]
    { uint32_t ea = (uint32_t)(c.edi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024EFC5 fsub [edi+0x08]
    { double v = ST(c, 0); x87_push(c, v); }  // 0024EFC8 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024EFCA fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 0024EFCC fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024EFCE fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0024EFD0 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0024EFD2 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024EFD4 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0024EFD6 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0024EFD8 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 0024EFDA fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024EFDC fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024EFDE fstp st0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0024EFE0 fst [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0024EFE4 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024EFE8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024EFEA fstp st0
    if (!(da > db)) goto loc_0024EF80;  // 0024EFEC jbe 0x0024EF80
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0024EFEE movss xmm0, dword ptr [esp+0x08]
    c.eax = c.edx;  // 0024EFF4 mov eax, edx
    goto loc_0024EF77;  // 0024EFF6 jmp 0x0024EF77
}

// Sentient_ClaimTargetNodeIfNear (002531B0): when an entity's owner's sentient has a target with a node, in time and within the range (0x95BE70): sets its next claim time, claims the node and notifies
void Sentient_ClaimTargetNodeIfNear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = R32(c.eax + 0x7Cu);  // 002531B0 mov ecx, [eax+0x7C]
    c.eax = c.ecx;  // 002531B3 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002531B5 and eax, 0xFFF
    Push(c, c.ebx);  // 002531BA push ebx
    c.edx = 0u;  // 002531BB xor edx, edx
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002531C2 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002531DC;  // 002531C3 jnl 0x002531DC
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 002531C5 mov ebx, [eax*8+0x97A96C]
    c.esi = c.ecx;  // 002531CC mov esi, ecx
    c.esi = c.esi >> 12u;  // 002531CE shr esi, 0x0C
    if (c.esi != c.ebx) goto loc_002531DC;  // 002531D3 jnz 0x002531DC
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002531D5 mov edx, [eax*8+0x97A968]
loc_002531DC:
    c.eax = R32(c.edx + 0x23Cu);  // 002531DC mov eax, [edx+0x23C]
    if (c.eax == 0) goto loc_002532E3;  // 002531E4 jz 0x002532E3
    c.eax = c.ecx;  // 002531EA mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002531EC and eax, 0xFFF
    c.esi = 0u;  // 002531F1 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025320F;  // 002531F8 jnl 0x0025320F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002531FA mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00253201 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025320F;  // 00253206 jnz 0x0025320F
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00253208 mov esi, [eax*8+0x97A968]
loc_0025320F:
    c.ecx = R32(c.esi + 0x23Cu);  // 0025320F mov ecx, [esi+0x23C]
    c.eax = R32(c.ecx + 0x5F4u);  // 00253215 mov eax, [ecx+0x5F4]
    if (c.eax == 0) goto loc_002532E3;  // 0025321D jz 0x002532E3
    c.edx = R32(c.eax + 0x240u);  // 00253223 mov edx, [eax+0x240]
    if (c.edx == 0) goto loc_002532E3;  // 0025322B jz 0x002532E3
    c.edx = R32(c.eax + 0x350u);  // 00253231 mov edx, [eax+0x350]
    if (int32_t(c.edx) <= 0) goto loc_002532E3;  // 00253239 jle 0x002532E3
    c.edx = R32(0x98540Cu);  // 0025323F mov edx, [0x0098540C]
    if (int32_t(R32(c.ecx + 0x5F8u)) > int32_t(c.edx)) goto loc_002532E3;  // 0025324B jnle 0x002532E3
    c.eax = R32(c.ecx + 0x5F4u);  // 00253251 mov eax, [ecx+0x5F4]
    x87_push(c, double(F(c.eax + 0x140u)));  // 00253257 fld [eax+0x140]
    { uint32_t ea = (uint32_t)(c.esi + 0x140u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0025325D fsub [esi+0x140]
    x87_push(c, double(F(c.eax + 0x144u)));  // 00253263 fld [eax+0x144]
    { uint32_t ea = (uint32_t)(c.esi + 0x144u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00253269 fsub [esi+0x144]
    x87_push(c, double(F(c.eax + 0x148u)));  // 0025326F fld [eax+0x148]
    { uint32_t ea = (uint32_t)(c.esi + 0x148u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00253275 fsub [esi+0x148]
    { double v = ST(c, 0); x87_push(c, v); }  // 0025327B fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0025327D fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 0025327F fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00253281 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00253283 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 00253285 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00253287 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00253289 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0025328B fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 0025328D fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025328F fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00253291 fstp st0
    x87_push(c, double(F(0x95BE70u)));  // 00253293 fld [0x0095BE70]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00253299 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025329B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025329D fstp st0
    if (da > db) goto loc_002532E3;  // 0025329F jnbe 0x002532E3
    c.eax = R32(0x94D614u);  // 002532A1 mov eax, [0x0094D614]
    c.eax = c.eax + c.edx;  // 002532A6 add eax, edx
    W32(c.ecx + 0x5F8u, c.eax);  // 002532A8 mov [ecx+0x5F8], eax
    c.edx = R32(c.esi + 0x23Cu);  // 002532AE mov edx, [esi+0x23C]
    c.eax = R32(c.edx + 0x5F4u);  // 002532B4 mov eax, [edx+0x5F4]
    c.eax = R32(c.eax + 0x244u);  // 002532BA mov eax, [eax+0x244]
    c.ebx = R32(c.esi + 0x244u);  // 002532C0 mov ebx, [esi+0x244]
    CallAt(c, 0x002048C0, 0x002532CB);  // 002532C6 call 0x002048C0
    c.ecx = R32(0x97A818u);  // 002532CB mov ecx, [0x0097A818]
    c.edx = R32(c.esi + 0x23Cu);  // 002532D1 mov edx, [esi+0x23C]
    c.esi = R32(c.edx + 0x5F4u);  // 002532D7 mov esi, [edx+0x5F4]
    Push(c, c.ecx);  // 002532DD push ecx
    CallAt(c, 0x002B75C0, 0x002532E3);  // 002532DE call 0x002B75C0
loc_002532E3:
    c.esi = Pop(c);  // 002532E3 pop esi
    c.ebx = Pop(c);  // 002532E4 pop ebx
    return Ret(c);  // 002532E5 ret
}

// G_PickNearestSlotEntity (002532F0): the slot entity of a client nearest to it (any slot below the index), else the given slot's entity: marked used (+0x32C 12, +0x328 the next frame)
void G_PickNearestSlotEntity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002532F0 push ebp
    c.ebp = c.esp;  // 002532F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002532F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 002532F6 sub esp, 0x14
    ua = c.eax;
    Push(c, c.ebx);  // 002532FB push ebx
    Push(c, c.esi);  // 002532FC push esi
    Push(c, c.edi);  // 002532FD push edi
    c.esi = c.ecx;  // 002532FE mov esi, ecx
    if (int32_t(ua) >= 0) goto loc_002533AD;  // 00253300 jnl 0x002533AD
    LoadSS(c, 1, R32(0x83EB34u));  // 00253306 movss xmm1, dword ptr [0x0083EB34]
    c.edi = c.esi;  // 0025330E mov edi, esi
    c.edi = c.edi << 7u;  // 00253310 shl edi, 0x07
    c.ebx = 0u;  // 00253313 xor ebx, ebx
    c.eax = 0u;  // 00253315 xor eax, eax
    c.edi = c.edi + 0x985E30u;  // 00253317 add edi, 0x985E30
    c.ecx = c.ecx;  // 0025331D lea ecx, [ecx]
loc_00253320:
    c.edx = R32(c.edi);  // 00253320 mov edx, [edi]
    c.ecx = c.edx;  // 00253322 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00253324 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00253431;  // 00253330 jnl 0x00253431
    c.edx = c.edx >> 12u;  // 00253336 shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_00253431;  // 00253340 jnz 0x00253431
    c.ecx = R32(c.ecx * 8 + 0x97A968u);  // 00253346 mov ecx, [ecx*8+0x97A968]
    if (c.ecx == 0) goto loc_00253431;  // 0025334F jz 0x00253431
    { uint32_t ea = (uint32_t)(c.ecx + 0x140u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00253355 movaps xmm2, [ecx+0x140]
    c.ecx = R32(0x95F534u);  // 0025335C mov ecx, [0x0095F534]
    c.edx = R32(c.ecx + c.esi * 4 + 0x4u);  // 00253362 mov edx, [ecx+esi*4+0x04]
    { uint32_t ea = (uint32_t)(c.edx + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00253366 movaps xmm0, [edx+0x140]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0025336D subps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00253370 mulps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 00253373 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 00253376 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 00253379 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0025337D shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00253381 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00253385 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00253389 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025338E movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00253397 jbe 0x0025339E
        c.xmm[1] = c.xmm[0];  // 00253399 movaps xmm1, xmm0
        c.ebx = c.eax;  // 0025339C mov ebx, eax
    }
    c.eax = c.eax + 1u;  // 0025339E inc eax
    c.edi = c.edi + 0x4u;  // 0025339F add edi, 0x04
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_00253320;  // 002533A5 jl 0x00253320
    goto loc_002533E6;  // 002533AB jmp 0x002533E6
loc_002533AD:
    c.ecx = c.esi;  // 002533AD mov ecx, esi
    c.ecx = c.ecx << 5u;  // 002533AF shl ecx, 0x05
    c.ecx = c.ecx + c.eax;  // 002533B2 add ecx, eax
    c.edx = R32(c.ecx * 4 + 0x985E30u);  // 002533B4 mov edx, [ecx*4+0x985E30]
    c.ecx = c.edx;  // 002533BB mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002533BD and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00253431;  // 002533C9 jnl 0x00253431
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 002533CB mov edi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002533D2 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_00253431;  // 002533D7 jnz 0x00253431
    c.edx = R32(c.ecx * 8 + 0x97A968u);  // 002533D9 mov edx, [ecx*8+0x97A968]
    if (c.edx == 0) goto loc_00253431;  // 002533E2 jz 0x00253431
    c.ebx = c.eax;  // 002533E4 mov ebx, eax
loc_002533E6:
    c.esi = c.esi << 5u;  // 002533E6 shl esi, 0x05
    c.esi = c.esi + c.ebx;  // 002533E9 add esi, ebx
    c.esi = R32(c.esi * 4 + 0x985E30u);  // 002533EB mov esi, [esi*4+0x985E30]
    c.ecx = c.esi;  // 002533F2 mov ecx, esi
    c.ecx = c.ecx & 0xFFFu;  // 002533F4 and ecx, 0xFFF
    c.edx = 0u;  // 002533FA xor edx, edx
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00253419;  // 00253402 jnl 0x00253419
    c.eax = R32(c.ecx * 8 + 0x97A96Cu);  // 00253404 mov eax, [ecx*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 0025340B shr esi, 0x0C
    if (c.esi != c.eax) goto loc_00253419;  // 00253410 jnz 0x00253419
    c.edx = R32(c.ecx * 8 + 0x97A968u);  // 00253412 mov edx, [ecx*8+0x97A968]
loc_00253419:
    W32(c.edx + 0x32Cu, 0xCu);  // 00253419 mov dword ptr [edx+0x32C], 0x0C
    c.eax = R32(0x98540Cu);  // 00253423 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 00253428 inc eax
    W32(c.edx + 0x328u, c.eax);  // 00253429 mov [edx+0x328], eax
    c.eax = c.ebx;  // 0025342F mov eax, ebx
loc_00253431:
    c.edi = Pop(c);  // 00253431 pop edi
    c.esi = Pop(c);  // 00253432 pop esi
    c.ebx = Pop(c);  // 00253433 pop ebx
    c.esp = c.ebp;  // 00253434 mov esp, ebp
    c.ebp = Pop(c);  // 00253436 pop ebp
    return Ret(c);  // 00253437 ret
}

// Door_ChooseRotateDirection (00254800): which way a rotating door opens: away from the entity that opens it
void Door_ChooseRotateDirection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.ebx + 0x260u);  // 00254800 mov eax, [ebx+0x260]
    c.ecx = R32(0x97A6E0u);  // 00254806 mov ecx, [0x0097A6E0]
    c.esp = c.esp - 0x24u;  // 0025480C sub esp, 0x24
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebp);  // 00254811 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 00254812 mov ebp, [esp+0x2C]
    if (ua != ub) goto loc_002549C1;  // 00254816 jnz 0x002549C1
    if ((uint32_t(R8(c.ebx + 0x2A0u)) & 0x20u) != 0) goto loc_002549C1;  // 00254823 jnz 0x002549C1
    LoadSS(c, 3, R32(0x83EB24u));  // 00254829 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 0, R32(c.ebx + 0x110u));  // 00254831 movss xmm0, dword ptr [ebx+0x110]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x100u);  // 00254839 addss xmm0, [ebx+0x100]
    LoadSS(c, 1, R32(c.ebx + 0x114u));  // 00254841 movss xmm1, dword ptr [ebx+0x114]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x104u);  // 00254849 addss xmm1, [ebx+0x104]
    LoadSS(c, 2, R32(c.ebx + 0x118u));  // 00254851 movss xmm2, dword ptr [ebx+0x118]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ebx + 0x108u);  // 00254859 addss xmm2, [ebx+0x108]
    Push(c, c.esi);  // 00254861 push esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00254862 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00254866 mulss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0025486A mulss xmm2, xmm3
    Push(c, c.edi);  // 0025486E push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025486F movss [esp+0x18], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);  // 00254875 subss xmm0, [ebx+0x140]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0025487D movss [esp+0x1C], xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);  // 00254883 subss xmm1, [ebx+0x144]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0025488B movss [esp+0x20], xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);  // 00254891 subss xmm2, [ebx+0x148]
    c.edi = c.esp + 0xCu;  // 00254899 lea edi, [esp+0x0C]
    c.esi = c.esp + 0x24u;  // 0025489D lea esi, [esp+0x24]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002548A1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002548A7 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002548AD movss [esp+0x2C], xmm2
    CallAt(c, 0x002A0850, 0x002548B8);  // 002548B3 call 0x002A0850
    LoadSS(c, 1, R32(c.ebx + 0x394u));  // 002548B8 movss xmm1, dword ptr [ebx+0x394]
    c.xmm[0] = X86Xmm{};  // 002548C0 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002548C6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002548CA jnp 0x002548E2
        LoadSS(c, 0, R32(c.ebx + 0x2F4u));  // 002548CC movss xmm0, dword ptr [ebx+0x2F4]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 002548D4 addss xmm0, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002548DA movss [esp+0x10], xmm0
        goto loc_0025492E;  // 002548E0 jmp 0x0025492E
    }
    LoadSS(c, 1, R32(c.ebx + 0x390u));  // 002548E2 movss xmm1, dword ptr [ebx+0x390]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002548ED lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002548F1 jnp 0x00254909
        LoadSS(c, 0, R32(c.ebx + 0x2F4u));  // 002548F3 movss xmm0, dword ptr [ebx+0x2F4]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xCu);  // 002548FB addss xmm0, [esp+0x0C]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00254901 movss [esp+0x0C], xmm0
        goto loc_0025492E;  // 00254907 jmp 0x0025492E
    }
    LoadSS(c, 1, R32(c.ebx + 0x398u));  // 00254909 movss xmm1, dword ptr [ebx+0x398]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00254914 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025492E;  // 00254918 jnp 0x0025492E
    LoadSS(c, 0, R32(c.ebx + 0x2F4u));  // 0025491A movss xmm0, dword ptr [ebx+0x2F4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x14u);  // 00254922 addss xmm0, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00254928 movss [esp+0x14], xmm0
loc_0025492E:
    c.esi = c.esp + 0x24u;  // 0025492E lea esi, [esp+0x24]
    c.edi = c.esp + 0xCu;  // 00254932 lea edi, [esp+0x0C]
    CallAt(c, 0x00013C60, 0x0025493B);  // 00254936 call 0x00013C60
    LoadSS(c, 0, R32(c.ebp + 0x140u));  // 0025493B movss xmm0, dword ptr [ebp+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 00254943 subss xmm0, [esp+0x18]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00254949 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x144u));  // 0025494F movss xmm0, dword ptr [ebp+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 00254957 subss xmm0, [esp+0x1C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025495D movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x148u));  // 00254963 movss xmm0, dword ptr [ebp+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0025496B subss xmm0, [esp+0x20]
    c.esi = c.esp + 0xCu;  // 00254971 lea esi, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00254975 movss [esp+0x14], xmm0
    CallAt(c, 0x00297770, 0x00254980);  // 0025497B call 0x00297770
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00254980 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 00254986 mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0025498C movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00254992 mulss xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00254998 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0025499C movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0xCu);  // 002549A2 mulss xmm1, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002549A8 addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.edi = Pop(c);  // 002549B3 pop edi
    c.esi = Pop(c);  // 002549B4 pop esi
    if (!(fa >= fb)) goto loc_002549C1;  // 002549B5 jb 0x002549C1
    c.eax = 0x1u;  // 002549B7 mov eax, 0x01
    c.ebp = Pop(c);  // 002549BC pop ebp
    c.esp = c.esp + 0x24u;  // 002549BD add esp, 0x24
    return Ret(c);  // 002549C0 ret
loc_002549C1:
    c.eax = 0u;  // 002549C1 xor eax, eax
    c.ebp = Pop(c);  // 002549C3 pop ebp
    c.esp = c.esp + 0x24u;  // 002549C4 add esp, 0x24
    return Ret(c);  // 002549C7 ret
}

// SelectRandomDeathmatchSpawnPoint (00254FA0): a random deathmatch spawn point that would not telefrag, else the first
void SelectRandomDeathmatchSpawnPoint(X86Context& c) {
    uint32_t ua = 0;
    c.eax = 0x4208u;  // 00254FA0 mov eax, 0x4208
    CallAt(c, 0x001F0FB0, 0x00254FAA);  // 00254FA5 call 0x001F0FB0
    c.eax = R32(0x97A700u);  // 00254FAA mov eax, [0x0097A700]
    Push(c, c.ebp);  // 00254FAF push ebp
    Push(c, c.esi);  // 00254FB0 push esi
    Push(c, c.edi);  // 00254FB1 push edi
    Push(c, c.eax);  // 00254FB2 push eax
    c.edi = 0u;  // 00254FB3 xor edi, edi
    Push(c, 0x260u);  // 00254FB5 push 0x260
    c.esi = c.esp + 0x218u;  // 00254FBA lea esi, [esp+0x218]
    W32(c.esp + 0x14u, c.edi);  // 00254FC1 mov [esp+0x14], edi
    W32(c.esp + 0x218u, c.edi);  // 00254FC5 mov [esp+0x218], edi
    CallAt(c, 0x00028F60, 0x00254FD1);  // 00254FCC call 0x00028F60
    c.ebp = R32(c.esp + 0x218u);  // 00254FD1 mov ebp, [esp+0x218]
    c.esi = c.esp + 0x21Cu;  // 00254FD8 lea esi, [esp+0x21C]
    c.ebp = c.esp + c.ebp * 4 + 0x21Cu;  // 00254FDF lea ebp, [esp+ebp*4+0x21C]
    c.ecx = c.esi;  // 00254FE6 mov ecx, esi
    c.esp = c.esp + 0x8u;  // 00254FE8 add esp, 0x08
    if (c.ecx == c.ebp) goto loc_00255022;  // 00254FED jz 0x00255022
    Push(c, c.ebx);  // 00254FEF push ebx
loc_00254FF0:
    c.ebx = R32(c.esi);  // 00254FF0 mov ebx, [esi]
    c.edx = c.ebx + 0x140u;  // 00254FF2 lea edx, [ebx+0x140]
    CallAt(c, 0x00253A10, 0x00254FFD);  // 00254FF8 call 0x00253A10
    if ((c.eax & 0xFF) != 0) goto loc_00255016;  // 00254FFF jnz 0x00255016
    if (int32_t(c.edi) >= int32_t(0x80u)) goto loc_00255016;  // 00255007 jnl 0x00255016
    W32(c.esp + c.edi * 4 + 0x14u, c.ebx);  // 00255009 mov [esp+edi*4+0x14], ebx
    c.edi = R32(c.esp + 0x10u);  // 0025500D mov edi, [esp+0x10]
    c.edi = c.edi + 1u;  // 00255011 inc edi
    W32(c.esp + 0x10u, c.edi);  // 00255012 mov [esp+0x10], edi
loc_00255016:
    c.esi = c.esi + 0x4u;  // 00255016 add esi, 0x04
    if (c.esi != c.ebp) goto loc_00254FF0;  // 0025501B jnz 0x00254FF0
    ua = c.edi;
    c.ebx = Pop(c);  // 0025501F pop ebx
    if (ua != 0) goto loc_00255033;  // 00255020 jnz 0x00255033
loc_00255022:
    c.eax = R32(c.esp + 0x214u);  // 00255022 mov eax, [esp+0x214]
    c.edi = Pop(c);  // 00255029 pop edi
    c.esi = Pop(c);  // 0025502A pop esi
    c.ebp = Pop(c);  // 0025502B pop ebp
    c.esp = c.esp + 0x4208u;  // 0025502C add esp, 0x4208
    return Ret(c);  // 00255032 ret
loc_00255033:
    CallAt(c, 0x001EFCC0, 0x00255038);  // 00255033 call 0x001EFCC0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00255038 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x255039, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x255039, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x255039, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00255039 idiv edi
    c.edi = Pop(c);  // 0025503B pop edi
    c.esi = Pop(c);  // 0025503C pop esi
    c.ebp = Pop(c);  // 0025503D pop ebp
    c.eax = R32(c.esp + c.edx * 4 + 0x4u);  // 0025503E mov eax, [esp+edx*4+0x04]
    c.esp = c.esp + 0x4208u;  // 00255042 add esp, 0x4208
    return Ret(c);  // 00255048 ret
}

// CodNote_Free (002BE860): frees a cod note: its stream (vtable), its file and the note, in the note memory context
void CodNote_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002BE860 sub esp, 0x08
    Push(c, c.ebx);  // 002BE863 push ebx
    Push(c, c.ebp);  // 002BE864 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002BE865 mov ebp, [esp+0x14]
    Push(c, c.edi);  // 002BE869 push edi
    c.edi = R32(c.ebp + 0x24u);  // 002BE86A mov edi, [ebp+0x24]
    if (c.edi != 0xFFFFFFFFu) {  // 002BE870 jz 0x002BE896
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002BE872 mov al, byte ptr [0x0095F5D0]
        Push(c, c.esi);  // 002BE877 push esi
        c.esi = R32(0x95F638u);  // 002BE878 mov esi, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BE87E mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 002BE885 mov byte ptr [0x0095F5D0], 0x01
        SetLow8(c.ebx, (c.eax & 0xFF));  // 002BE88C mov bl, al
        CallAt(c, 0x0028F6C0, 0x002BE893);  // 002BE88E call 0x0028F6C0
        c.esi = Pop(c);  // 002BE893 pop esi
        goto loc_002BE89A;  // 002BE894 jmp 0x002BE89A
    }
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 002BE896 mov bl, byte ptr [esp+0x10]
loc_002BE89A:
    c.ecx = R32(c.ebp + 0xCu);  // 002BE89A mov ecx, [ebp+0x0C]
    if (c.ecx != 0) {  // 002BE89F jz 0x002BE8A7
        c.eax = R32(c.ecx);  // 002BE8A1 mov eax, [ecx]
        Push(c, 0x1u);  // 002BE8A3 push 0x01
        CallAt(c, R32(c.eax), 0x002BE8A7);  // 002BE8A5 call [eax]
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002BE8A7 mov ecx, [ebp+0x08]
    Push(c, c.ecx);  // 002BE8AA push ecx
    CallAt(c, 0x000CAC90, 0x002BE8B0);  // 002BE8AB call 0x000CAC90
    c.ecx = R32(0x95F520u);  // 002BE8B0 mov ecx, [0x0095F520]
    c.esp = c.esp + 0x4u;  // 002BE8B6 add esp, 0x04
    Push(c, c.ebp);  // 002BE8B9 push ebp
    CallAt(c, 0x00044910, 0x002BE8BF);  // 002BE8BA call 0x00044910
    ua = c.edi; ub = 0xFFFFFFFFu;
    c.edi = Pop(c);  // 002BE8C2 pop edi
    c.ebp = Pop(c);  // 002BE8C3 pop ebp
    if (ua != ub) {  // 002BE8C4 jz 0x002BE8E2
        c.edx = R32(0x95F638u);  // 002BE8C6 mov edx, [0x0095F638]
        W8(0x95F5D0u, uint8_t((c.ebx & 0xFF)));  // 002BE8CC mov byte ptr [0x0095F5D0], bl
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BE8D2 mov byte ptr [0x0095F5D1], 0x00
        c.ebx = Pop(c);  // 002BE8D9 pop ebx
        c.esp = c.esp + 0x8u;  // 002BE8DA add esp, 0x08
        return Jump(c, 0x0028C690);  // 002BE8DD jmp 0x0028C690
    }
    c.ebx = Pop(c);  // 002BE8E2 pop ebx
    c.esp = c.esp + 0x8u;  // 002BE8E3 add esp, 0x08
    return Ret(c);  // 002BE8E6 ret
}
}  // namespace decomp

DECOMP_FUNC(0024CD70) { decomp::G_FreeDroppedItems(ctx); }
DECOMP_FUNC(0024D250) { decomp::ConcatArgs(ctx); }
DECOMP_FUNC(0024E1D0) { decomp::Think_BoostNearbyPlayer(ctx); }
DECOMP_FUNC(0024EF50) { decomp::SelectNearestDeathmatchSpawnPoint(ctx); }
DECOMP_FUNC(002531B0) { decomp::Sentient_ClaimTargetNodeIfNear(ctx); }
DECOMP_FUNC(002532F0) { decomp::G_PickNearestSlotEntity(ctx); }
DECOMP_FUNC(00254800) { decomp::Door_ChooseRotateDirection(ctx); }
DECOMP_FUNC(00254FA0) { decomp::SelectRandomDeathmatchSpawnPoint(ctx); }
DECOMP_FUNC(002BE860) { decomp::CodNote_Free(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: turrets, projectiles, grenade bounces, mount triggers, linked entity matrices and path links.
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

// G_SetupVehiclePool (0024D940): allocates the vehicle pool for the level's vehicle count, freeing the old one, and resets it
void G_SetupVehiclePool(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x95F694u);  // 0024D940 mov edx, [0x0095F694]
    Push(c, c.ebx);  // 0024D946 push ebx
    Push(c, c.ebp);  // 0024D947 push ebp
    Push(c, c.esi);  // 0024D948 push esi
    Push(c, c.edi);  // 0024D949 push edi
    c.esi = 0u;  // 0024D94A xor esi, esi
    c.ebp = 0u;  // 0024D94C xor ebp, ebp
    c.ebx = 0u;  // 0024D94E xor ebx, ebx
    c.edi = 0u;  // 0024D950 xor edi, edi
    if (c.edx == c.esi) goto loc_0024D9D9;  // 0024D954 jz 0x0024D9D9
    c.eax = uint32_t(R16(0x986000u));  // 0024D95A movzx eax, word ptr [0x00986000]
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0024D9BD;  // 0024D963 jle 0x0024D9BD
    c.ecx = c.edx + 0x170u;  // 0024D965 lea ecx, [edx+0x170]
    c.esi = c.eax;  // 0024D96B mov esi, eax
    c.ecx = c.ecx;  // 0024D96D lea ecx, [ecx]
loc_0024D970:
    if (R32(c.ecx) != 0x0u) {  // 0024D973 jz 0x0024D976
        c.edi = c.edi + 1u;  // 0024D975 inc edi
    }
    c.ecx = c.ecx + 0x340u;  // 0024D976 add ecx, 0x340
    c.esi = c.esi - 1u;  // 0024D97C dec esi
    if (c.esi != 0) goto loc_0024D970;  // 0024D97D jnz 0x0024D970
    if (c.edi == 0) goto loc_0024D9BD;  // 0024D981 jz 0x0024D9BD
    c.ebx = c.eax;  // 0024D983 mov ebx, eax
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x340u));  // 0024D985 imul eax, eax, 0x340
    Push(c, c.eax);  // 0024D98B push eax
    Push(c, 0x10u);  // 0024D98C push 0x10
    CallAt(c, 0x00042C50, 0x0024D993);  // 0024D98E call 0x00042C50
    c.ecx = uint32_t(R16(0x986000u));  // 0024D993 movzx ecx, word ptr [0x00986000]
    c.edx = R32(0x95F694u);  // 0024D99A mov edx, [0x0095F694]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x340u));  // 0024D9A0 imul ecx, ecx, 0x340
    c.ebp = c.eax;  // 0024D9A6 mov ebp, eax
    c.eax = c.ecx;  // 0024D9A8 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 0024D9AA shr ecx, 0x02
    c.esi = c.edx;  // 0024D9AD mov esi, edx
    c.edi = c.ebp;  // 0024D9AF mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 0024D9B1 rep movsd
    c.ecx = c.eax;  // 0024D9B3 mov ecx, eax
    c.esp = c.esp + 0x8u;  // 0024D9B5 add esp, 0x08
    c.ecx = c.ecx & 0x3u;  // 0024D9B8 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0024D9BB rep movsb
loc_0024D9BD:
    c.esi = 0u;  // 0024D9BD xor esi, esi
    if (c.edx == c.esi) goto loc_0024D9D9;  // 0024D9C1 jz 0x0024D9D9
    Push(c, c.edx);  // 0024D9C3 push edx
    CallAt(c, 0x000428D0, 0x0024D9C9);  // 0024D9C4 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0024D9C9 add esp, 0x04
    W32(0x95F694u, c.esi);  // 0024D9CC mov [0x0095F694], esi
    W16(0x986000u, uint16_t((c.esi & 0xFFFF)));  // 0024D9D2 mov word ptr [0x00986000], si
loc_0024D9D9:
    c.eax = R32(0x95F690u);  // 0024D9D9 mov eax, [0x0095F690]
    if (c.eax != c.esi) {  // 0024D9E0 jz 0x0024D9F1
        Push(c, c.eax);  // 0024D9E2 push eax
        CallAt(c, 0x000428D0, 0x0024D9E8);  // 0024D9E3 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0024D9E8 add esp, 0x04
        W32(0x95F690u, c.esi);  // 0024D9EB mov [0x0095F690], esi
    }
    c.eax = R32(c.esp + 0x14u);  // 0024D9F1 mov eax, [esp+0x14]
    ua = (c.eax & 0xFFFF); ub = (c.esi & 0xFFFF);
    W16(0x986000u, uint16_t((c.eax & 0xFFFF)));  // 0024D9F8 mov word ptr [0x00986000], ax
    if (ua != ub) {  // 0024D9FE jz 0x0024DA73
        c.ecx = (c.eax & 0xFFFF);  // 0024DA00 movzx ecx, ax
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x340u));  // 0024DA03 imul ecx, ecx, 0x340
        Push(c, c.ecx);  // 0024DA09 push ecx
        Push(c, 0x10u);  // 0024DA0A push 0x10
        CallAt(c, 0x00042C50, 0x0024DA11);  // 0024DA0C call 0x00042C50
        c.ecx = uint32_t(R16(0x986000u));  // 0024DA11 movzx ecx, word ptr [0x00986000]
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x340u));  // 0024DA18 imul ecx, ecx, 0x340
        c.edx = c.ecx;  // 0024DA1E mov edx, ecx
        c.edi = c.eax;  // 0024DA20 mov edi, eax
        c.ecx = c.ecx >> 2u;  // 0024DA22 shr ecx, 0x02
        c.eax = 0u;  // 0024DA25 xor eax, eax
        W32(0x95F694u, c.edi);  // 0024DA27 mov [0x0095F694], edi
        x86_rep_stos(c, kernel::g_base, 4);  // 0024DA2D rep stosd
        c.ecx = c.edx;  // 0024DA2F mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 0024DA31 and ecx, 0x03
        x86_rep_stos(c, kernel::g_base, 1);  // 0024DA34 rep stosb
        c.eax = uint32_t(R16(0x986000u));  // 0024DA36 movzx eax, word ptr [0x00986000]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0xE0u));  // 0024DA3D imul eax, eax, 0xE0
        Push(c, c.eax);  // 0024DA43 push eax
        Push(c, 0x10u);  // 0024DA44 push 0x10
        CallAt(c, 0x00042C50, 0x0024DA4B);  // 0024DA46 call 0x00042C50
        c.ecx = uint32_t(R16(0x986000u));  // 0024DA4B movzx ecx, word ptr [0x00986000]
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0xE0u));  // 0024DA52 imul ecx, ecx, 0xE0
        c.edx = c.ecx;  // 0024DA58 mov edx, ecx
        c.edi = c.eax;  // 0024DA5A mov edi, eax
        c.ecx = c.ecx >> 2u;  // 0024DA5C shr ecx, 0x02
        c.eax = 0u;  // 0024DA5F xor eax, eax
        W32(0x95F690u, c.edi);  // 0024DA61 mov [0x0095F690], edi
        x86_rep_stos(c, kernel::g_base, 4);  // 0024DA67 rep stosd
        c.ecx = c.edx;  // 0024DA69 mov ecx, edx
        c.esp = c.esp + 0x10u;  // 0024DA6B add esp, 0x10
        c.ecx = c.ecx & 0x3u;  // 0024DA6E and ecx, 0x03
        x86_rep_stos(c, kernel::g_base, 1);  // 0024DA71 rep stosb
    }
    CallAt(c, 0x0024BC70, 0x0024DA78);  // 0024DA73 call 0x0024BC70
    if (c.ebp == c.esi) goto loc_0024DABC;  // 0024DA7A jz 0x0024DABC
    ua = c.ebx; ub = c.esi;
    c.edx = R32(0x95F694u);  // 0024DA7E mov edx, [0x0095F694]
    c.eax = c.ebp;  // 0024DA84 mov eax, ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_0024DAB3;  // 0024DA86 jle 0x0024DAB3
    goto loc_0024DA90;  // 0024DA88 jmp 0x0024DA90
loc_0024DA90:
    c.ecx = R32(c.eax + 0x170u);  // 0024DA90 mov ecx, [eax+0x170]
    if (c.ecx != 0) {  // 0024DA98 jz 0x0024DAAB
        c.edi = c.edx;  // 0024DA9A mov edi, edx
        c.ecx = 0xD0u;  // 0024DA9C mov ecx, 0xD0
        c.esi = c.eax;  // 0024DAA1 mov esi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 0024DAA3 rep movsd
        c.edx = c.edx + 0x340u;  // 0024DAA5 add edx, 0x340
    }
    c.eax = c.eax + 0x340u;  // 0024DAAB add eax, 0x340
    c.ebx = c.ebx - 1u;  // 0024DAB0 dec ebx
    if (c.ebx != 0) goto loc_0024DA90;  // 0024DAB1 jnz 0x0024DA90
loc_0024DAB3:
    Push(c, c.ebp);  // 0024DAB3 push ebp
    CallAt(c, 0x000428D0, 0x0024DAB9);  // 0024DAB4 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0024DAB9 add esp, 0x04
loc_0024DABC:
    c.edi = Pop(c);  // 0024DABC pop edi
    c.esi = Pop(c);  // 0024DABD pop esi
    c.ebp = Pop(c);  // 0024DABE pop ebp
    c.ebx = Pop(c);  // 0024DABF pop ebx
    return Ret(c);  // 0024DAC0 ret
}

// Vehicle_GatherCollisionCandidates (002529C0): the collision candidates and entities of a vehicle's move box, the box cached (0x98BF40)
void Vehicle_GatherCollisionCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002529C0 push ebp
    c.ebp = c.esp;  // 002529C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002529C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 002529C6 sub esp, 0x44
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002529C9 movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002529CC movaps xmm2, [eax]
    Push(c, c.ebx);  // 002529CF push ebx
    c.ebx = R32(c.ebp + 0x1Cu);  // 002529D0 mov ebx, [ebp+0x1C]
    Push(c, c.esi);  // 002529D3 push esi
    c.esi = R32(c.ebp + 0x8u);  // 002529D4 mov esi, [ebp+0x08]
    ua = c.esi;
    c.xmm[0] = c.xmm[1];  // 002529D9 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002529DC minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002529DF maxps xmm1, xmm2
    Push(c, c.edi);  // 002529E2 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002529E3 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002529E8 movaps [esp+0x30], xmm1
    if (ua == 0) goto loc_00252B3D;  // 002529ED jz 0x00252B3D
    c.eax = R32(c.esi + 0x450u);  // 002529F3 mov eax, [esi+0x450]
    if (c.eax == 0) goto loc_00252B3D;  // 002529FB jz 0x00252B3D
    c.eax = R32(c.esi + 0x454u);  // 00252A01 mov eax, [esi+0x454]
    if (c.eax == 0) goto loc_00252B3D;  // 00252A09 jz 0x00252B3D
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 00252A0F movss xmm7, dword ptr [ebp+0x0C]
    c.xmm[2] = X86Xmm{};  // 00252A14 xorps xmm2, xmm2
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00252A17 movaps xmm3, [esi+0x440]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00252A1E movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[7].u[0]);  // 00252A24 movss [esp+0x1C], xmm7
    W32(c.esp + 0x14u, c.xmm[7].u[0]);  // 00252A2A movss [esp+0x14], xmm7
    W32(c.esp + 0x10u, c.xmm[7].u[0]);  // 00252A30 movss [esp+0x10], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00252A36 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00252A3B subps xmm0, xmm2
    c.xmm[2] = c.xmm[7];  // 00252A3E movaps xmm2, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 00252A41 mulss xmm2, [0x0083EBA8]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00252A49 movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[7].u[0]);  // 00252A4F movss [esp+0x1C], xmm7
    W32(c.esp + 0x14u, c.xmm[7].u[0]);  // 00252A55 movss [esp+0x14], xmm7
    W32(c.esp + 0x10u, c.xmm[7].u[0]);  // 00252A5B movss [esp+0x10], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00252A61 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00252A66 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00252A69 movaps xmm2, [0x0082E3C0]
    c.edi = c.esi + 0x440u;  // 00252A70 lea edi, [esi+0x440]
    c.eax = c.esi + 0x430u;  // 00252A76 lea eax, [esi+0x430]
    c.xmm[4] = c.xmm[1];  // 00252A7C movaps xmm4, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 00252A7F subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00252A82 movaps xmm3, [eax]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 00252A85 subps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 00252A88 maxps xmm3, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 00252A8B cmpps xmm3, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 00252A8F movmskps edx, xmm3
    c.edx = c.edx & 0x7u;  // 00252A92 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00252A98 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00252A9D movaps [esp+0x10], xmm1
    if (ua != ub) {  // 00252AA2 jz 0x00252B07
        SetLow8(c.edx, uint32_t(R8(0x98BF50u)));  // 00252AA4 mov dl, byte ptr [0x0098BF50]
        c.ecx = 0x1u;  // 00252AAA mov ecx, 0x01
        if (((c.ecx & 0xFF) & (c.edx & 0xFF)) == 0) {  // 00252AB1 jnz 0x00252AD4
            c.edx = R32(0x98BF50u);  // 00252AB3 mov edx, [0x0098BF50]
            LoadSS(c, 2, R32(0x83EC30u));  // 00252AB9 movss xmm2, dword ptr [0x0083EC30]
            c.edx = c.edx | c.ecx;  // 00252AC1 or edx, ecx
            { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00252AC3 shufps xmm2, xmm2, 0x00
            W32(0x98BF50u, c.edx);  // 00252AC7 mov [0x0098BF50], edx
            { uint32_t ea = (uint32_t)(0x98BF40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00252ACD movaps [0x0098BF40], xmm2
        }
        c.ecx = R32(c.esi + 0x454u);  // 00252AD4 mov ecx, [esi+0x454]
        { uint32_t ea = (uint32_t)(0x98BF40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00252ADA subps xmm0, [0x0098BF40]
        c.edx = R32(c.esi + 0x450u);  // 00252AE1 mov edx, [esi+0x450]
        Push(c, c.ecx);  // 00252AE7 push ecx
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00252AE8 movups [eax], xmm0
        { uint32_t ea = (uint32_t)(0x98BF40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00252AEB movaps xmm0, [0x0098BF40]
        Push(c, c.edx);  // 00252AF2 push edx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00252AF3 addps xmm1, xmm0
        Push(c, c.eax);  // 00252AF6 push eax
        { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00252AF7 movups [edi], xmm1
        CallAt(c, 0x002CB0F0, 0x00252AFF);  // 00252AFA call 0x002CB0F0
        LoadSS(c, 7, R32(c.ebp + 0xCu));  // 00252AFF movss xmm7, dword ptr [ebp+0x0C]
        c.esp = c.esp + 0xCu;  // 00252B04 add esp, 0x0C
    }
    c.eax = R32(c.ebp + 0x14u);  // 00252B07 mov eax, [ebp+0x14]
    c.ecx = R32(c.esi + 0x450u);  // 00252B0A mov ecx, [esi+0x450]
    c.edx = R32(c.ebp + 0x10u);  // 00252B10 mov edx, [ebp+0x10]
    Push(c, c.eax);  // 00252B13 push eax
    Push(c, c.ecx);  // 00252B14 push ecx
    Push(c, c.edx);  // 00252B15 push edx
    c.eax = c.esp + 0x1Cu;  // 00252B16 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00252B1A push eax
    c.eax = R32(c.ebp + 0x18u);  // 00252B1B mov eax, [ebp+0x18]
    c.ecx = c.esp + 0x30u;  // 00252B1E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00252B22 push ecx
    c.ecx = R32(c.esi + 0x454u);  // 00252B23 mov ecx, [esi+0x454]
    CallAt(c, 0x002C6630, 0x00252B2E);  // 00252B29 call 0x002C6630
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00252B2E movaps xmm1, [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00252B33 movaps xmm0, [esp+0x54]
    c.esp = c.esp + 0x14u;  // 00252B38 add esp, 0x14
    goto loc_00252B42;  // 00252B3B jmp 0x00252B42
loc_00252B3D:
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 00252B3D movss xmm7, dword ptr [ebp+0x0C]
loc_00252B42:
    W32(c.esp + 0x1Cu, c.xmm[7].u[0]);  // 00252B42 movss [esp+0x1C], xmm7
    W32(c.esp + 0x18u, c.xmm[7].u[0]);  // 00252B48 movss [esp+0x18], xmm7
    W32(c.esp + 0x14u, c.xmm[7].u[0]);  // 00252B4E movss [esp+0x14], xmm7
    W32(c.esp + 0x10u, c.xmm[7].u[0]);  // 00252B54 movss [esp+0x10], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00252B5A movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00252B5F subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00252B62 movaps [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 00252B67 mov eax, [esp+0x10]
    c.ecx = c.ebx + 0x10u;  // 00252B6B lea ecx, [ebx+0x10]
    c.edx = c.ecx;  // 00252B6E mov edx, ecx
    W32(c.edx, c.eax);  // 00252B70 mov [edx], eax
    c.eax = R32(c.esp + 0x14u);  // 00252B72 mov eax, [esp+0x14]
    W32(c.edx + 0x4u, c.eax);  // 00252B76 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 00252B79 mov eax, [esp+0x18]
    W32(c.edx + 0x8u, c.eax);  // 00252B7D mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00252B80 mov eax, [esp+0x1C]
    W32(c.edx + 0xCu, c.eax);  // 00252B84 mov [edx+0x0C], eax
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00252B87 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00252B8A movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 00252B8F mov esi, [esp+0x10]
    c.eax = c.ebx + 0x20u;  // 00252B93 lea eax, [ebx+0x20]
    c.edx = c.eax;  // 00252B96 mov edx, eax
    W32(c.edx, c.esi);  // 00252B98 mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 00252B9A mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 00252B9E mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 00252BA1 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 00252BA5 mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 00252BA8 mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 00252BAC mov [edx+0x0C], esi
    c.edx = R32(c.ebp + 0x10u);  // 00252BAF mov edx, [ebp+0x10]
    Push(c, c.edx);  // 00252BB2 push edx
    c.edx = c.ebx + 0x30u;  // 00252BB3 lea edx, [ebx+0x30]
    Push(c, 0x80u);  // 00252BB6 push 0x80
    Push(c, c.edx);  // 00252BBB push edx
    CallAt(c, 0x002CC400, 0x00252BC1);  // 00252BBC call 0x002CC400
    c.esp = c.esp + 0xCu;  // 00252BC1 add esp, 0x0C
    c.edi = Pop(c);  // 00252BC4 pop edi
    c.esi = Pop(c);  // 00252BC5 pop esi
    W32(c.ebx, c.eax);  // 00252BC6 mov [ebx], eax
    c.ebx = Pop(c);  // 00252BC8 pop ebx
    c.esp = c.ebp;  // 00252BC9 mov esp, ebp
    c.ebp = Pop(c);  // 00252BCB pop ebp
    return Ret(c);  // 00252BCC ret
}

// G_SimulateGrenadeBounce (00254A10): steps a grenade's trajectory to find where it bounces
void G_SimulateGrenadeBounce(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00254A10 push ebp
    c.ebp = c.esp;  // 00254A11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00254A13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00254A16 sub esp, 0x28
    Push(c, c.ebx);  // 00254A19 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 00254A1A mov ebx, [ebp+0x0C]
    Push(c, c.edi);  // 00254A1D push edi
    c.edi = c.eax;  // 00254A1E mov edi, eax
    c.ecx = c.esp + 0x20u;  // 00254A20 lea ecx, [esp+0x20]
    c.eax = c.ebx;  // 00254A24 mov eax, ebx
    CallAt(c, 0x002D62C0, 0x00254A2B);  // 00254A26 call 0x002D62C0
    Push(c, c.edi);  // 00254A2B push edi
    c.ecx = c.esp + 0x18u;  // 00254A2C lea ecx, [esp+0x18]
    c.edx = c.ebx;  // 00254A30 mov edx, ebx
    CallAt(c, 0x002B6710, 0x00254A37);  // 00254A32 call 0x002B6710
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 00254A37 movss xmm0, dword ptr [esi+0x10]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00254A3C movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00254A42 movss xmm2, dword ptr [esp+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 00254A48 mov eax, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00254A4B mulss xmm0, xmm1
    c.xmm[3] = c.xmm[2];  // 00254A4F movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esi + 0x18u);  // 00254A52 mulss xmm3, [esi+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00254A57 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00254A5B movss xmm3, dword ptr [esp+0x1C]
    c.xmm[4] = c.xmm[3];  // 00254A61 movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esi + 0x14u);  // 00254A64 mulss xmm4, [esi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00254A69 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC5Cu);  // 00254A6D mulss xmm0, [0x0083EC5C]
    c.xmm[4] = c.xmm[0];  // 00254A75 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esi + 0x10u);  // 00254A78 mulss xmm4, [esi+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00254A7D addss xmm4, xmm1
    W32(c.edi + 0x18u, c.xmm[4].u[0]);  // 00254A81 movss [edi+0x18], xmm4
    c.xmm[1] = c.xmm[0];  // 00254A86 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x14u);  // 00254A89 mulss xmm1, [esi+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 00254A8E addss xmm1, xmm3
    W32(c.edi + 0x1Cu, c.xmm[1].u[0]);  // 00254A92 movss [edi+0x1C], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x18u);  // 00254A97 mulss xmm0, [esi+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00254A9C addss xmm0, xmm2
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 00254AA0 movss [edi+0x20], xmm0
    c.eax = R32(c.eax + 0x10u);  // 00254AA5 mov eax, [eax+0x10]
    c.esp = c.esp + 0x4u;  // 00254AA8 add esp, 0x04
    if ((c.eax & 0x2000000u) == 0) goto loc_00254B63;  // 00254AB0 jz 0x00254B63
    LoadSS(c, 1, R32(0x83EB24u));  // 00254AB6 movss xmm1, dword ptr [0x0083EB24]
    c.xmm[0] = c.xmm[4];  // 00254ABE movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00254AC1 mulss xmm0, xmm1
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 00254AC5 movss [edi+0x18], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00254ACA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 00254AD0 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00254AD5 mulss xmm0, xmm1
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 00254AD9 movss [edi+0x1C], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00254ADE movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 00254AE4 movss xmm0, dword ptr [edi+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00254AE9 mulss xmm0, xmm1
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 00254AED movss [edi+0x20], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00254AF2 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 00254AF8 movss xmm0, dword ptr [esi+0x18]
    if (!(c.xmm[0].f[0] > F(0x83ED28u))) goto loc_00254B63;  // 00254B04 jbe 0x00254B63
    x87_push(c, double(F(c.esp + 0x8u)));  // 00254B06 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254B0A fmul [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00254B0E fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254B12 fmul [esp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00254B16 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 00254B18 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254B1C fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00254B20 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00254B22 fsqrt
    x87_push(c, double(F(0x83EB5Cu)));  // 00254B24 fld [0x0083EB5C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254B2A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254B2C fstp st0
    if (!(da > db)) goto loc_00254B63;  // 00254B2E jbe 0x00254B63
    c.ecx = R32(c.esi);  // 00254B30 mov ecx, [esi]
    c.xmm[0] = X86Xmm{};  // 00254B32 xorps xmm0, xmm0
    W32(c.edi + 0xCu, c.ecx);  // 00254B35 mov [edi+0x0C], ecx
    c.edx = R32(c.esi + 0x4u);  // 00254B38 mov edx, [esi+0x04]
    W32(c.edi + 0x10u, c.edx);  // 00254B3B mov [edi+0x10], edx
    c.eax = R32(c.esi + 0x8u);  // 00254B3E mov eax, [esi+0x08]
    W32(c.edi + 0x14u, c.eax);  // 00254B41 mov [edi+0x14], eax
    c.eax = 0u;  // 00254B44 xor eax, eax
    W32(c.edi, c.eax);  // 00254B46 mov [edi], eax
    W32(c.edi + 0x4u, c.eax);  // 00254B48 mov [edi+0x04], eax
    W32(c.edi + 0x8u, c.eax);  // 00254B4B mov [edi+0x08], eax
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 00254B4E movss [edi+0x20], xmm0
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 00254B53 movss [edi+0x1C], xmm0
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 00254B58 movss [edi+0x18], xmm0
    c.edi = Pop(c);  // 00254B5D pop edi
    c.ebx = Pop(c);  // 00254B5E pop ebx
    c.esp = c.ebp;  // 00254B5F mov esp, ebp
    c.ebp = Pop(c);  // 00254B61 pop ebp
    return Ret(c);  // 00254B62 ret
loc_00254B63:
    LoadSS(c, 3, R32(0x83EBF8u));  // 00254B63 movss xmm3, dword ptr [0x0083EBF8]
    LoadSS(c, 1, R32(c.esi + 0x10u));  // 00254B6B movss xmm1, dword ptr [esi+0x10]
    LoadSS(c, 2, R32(c.esi + 0x14u));  // 00254B70 movss xmm2, dword ptr [esi+0x14]
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 00254B75 movss xmm0, dword ptr [esi+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00254B7A mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00254B7E mulss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00254B82 mulss xmm2, xmm3
    c.xmm[3] = X86Xmm{};  // 00254B86 xorps xmm3, xmm3
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 00254B8C jbe 0x00254B91
        c.xmm[0] = c.xmm[3];  // 00254B8E movaps xmm0, xmm3
    }
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 00254B91 movss xmm3, dword ptr [esp+0x20]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00254B97 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00254B9B movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00254BA1 addss xmm1, xmm2
    W32(c.edi + 0x10u, c.xmm[1].u[0]);  // 00254BA5 movss [edi+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00254BAA movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00254BB0 addss xmm1, xmm0
    W32(c.edi + 0x4u, c.ebx);  // 00254BB4 mov [edi+0x04], ebx
    W32(c.edi + 0xCu, c.xmm[3].u[0]);  // 00254BB7 movss [edi+0x0C], xmm3
    W32(c.edi + 0x14u, c.xmm[1].u[0]);  // 00254BBC movss [edi+0x14], xmm1
    c.edi = Pop(c);  // 00254BC1 pop edi
    c.ebx = Pop(c);  // 00254BC2 pop ebx
    c.esp = c.ebp;  // 00254BC3 mov esp, ebp
    c.ebp = Pop(c);  // 00254BC5 pop ebp
    return Ret(c);  // 00254BC6 ret
}

// Turret_IsPlayerWithinArc (00254BD0): whether a player is within a turret's arc: the yaw and pitch to them against its limits
void Turret_IsPlayerWithinArc(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x2Cu;  // 00254BD0 sub esp, 0x2C
    c.eax = R32(c.esi + 0x24Cu);  // 00254BD3 mov eax, [esi+0x24C]
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 00254BD9 movss xmm0, dword ptr [eax+0x30]
    LoadSS(c, 1, R32(c.esi + 0x154u));  // 00254BDE movss xmm1, dword ptr [esi+0x154]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x30u);  // 00254BE6 addss xmm1, [eax+0x30]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00254BEB movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x38u));  // 00254BF1 movss xmm0, dword ptr [eax+0x38]
    c.ecx = R32(c.esp + 0x8u);  // 00254BF6 mov ecx, [esp+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00254BFA movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00254C00 mov edx, [esp+0x08]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00254C04 and edx, 0x7FFFFFFF
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 00254C0A and ecx, 0x7FFFFFFF
    W32(c.esp + 0x8u, c.edx);  // 00254C10 mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00254C14 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x4u, c.ecx);  // 00254C1A mov [esp+0x04], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4u);  // 00254C1E addss xmm0, [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00254C24 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00254C2C movss [esp+0x10], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00254C32 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 00254C36 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00254C3E cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 00254C42 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00254C47 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 00254C4B mulss xmm0, [0x0083EBD4]
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    W32(c.esp, c.xmm[0].u[0]);  // 00254C5A movss [esp], xmm0
    if (fa > fb) {  // 00254C5F jbe 0x00254C6E
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00254C61 subss xmm0, [0x0083EBCC]
        W32(c.esp, c.xmm[0].u[0]);  // 00254C69 movss [esp], xmm0
    }
    x87_push(c, double(F(c.esp)));  // 00254C6E fld [esp]
    c.eax = c.esp + 0x8u;  // 00254C71 lea eax, [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254C75 fmul [0x0083EDD8]
    FstpF(c, c.esp + 0x8u);  // 00254C7B fstp [esp+0x08]
    c.ecx = R32(c.esp + 0x8u);  // 00254C7F mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00254C83 push ecx
    c.ecx = c.esp + 0x8u;  // 00254C84 lea ecx, [esp+0x08]
    CallAt(c, 0x000110F0, 0x00254C8D);  // 00254C88 call 0x000110F0
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00254C8D movss xmm2, dword ptr [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00254C93 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 00254C99 xorps xmm0, xmm0
    c.xmm[3] = c.xmm[2];  // 00254C9C movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00254C9F mulss xmm3, xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00254CA3 movss [esp+0x28], xmm2
    c.xmm[2] = c.xmm[1];  // 00254CA9 movaps xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00254CAC movss [esp+0x2C], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00254CB2 mulss xmm0, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00254CB6 mulss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00254CBA addss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 00254CBE addss xmm3, xmm0
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 00254CC2 movss [esp+0x04], xmm3
    x87_push(c, double(F(c.esp + 0x4u)));  // 00254CC8 fld [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00254CCC add esp, 0x04
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00254CCF movss [esp+0x20], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00254CD5 movss [esp+0x0C], xmm0
    CallAt(c, 0x0033ACF4, 0x00254CE0);  // 00254CDB call 0x0033ACF4
    FstpF(c, c.esp);  // 00254CE0 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00254CE3 fld [esp]
    FstpF(c, c.esp);  // 00254CE6 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00254CE9 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00254CEF fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254CF2 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254CF4 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00254CF6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00254CFA jnp 0x00254D35
        LoadSS(c, 0, R32(0x83EB20u));  // 00254CFC movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 00254D04 divss xmm0, [esp]
        c.xmm[1] = c.xmm[0];  // 00254D09 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4u);  // 00254D0C mulss xmm1, [esp+0x04]
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00254D12 movss [esp+0x20], xmm1
        c.xmm[1] = c.xmm[0];  // 00254D18 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);  // 00254D1B mulss xmm1, [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EAFCu);  // 00254D21 mulss xmm0, [0x0083EAFC]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00254D29 movss [esp+0x24], xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00254D2F movss [esp+0x28], xmm0
    }
    c.xmm[2] = X86Xmm{};  // 00254D35 xorps xmm2, xmm2
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 00254D38 movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x144u);  // 00254D40 subss xmm1, [edi+0x144]
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00254D48 movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x140u);  // 00254D50 subss xmm0, [edi+0x140]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00254D58 movss [esp+0x1C], xmm2
    c.xmm[2] = c.xmm[1];  // 00254D5E movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00254D61 mulss xmm2, xmm1
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00254D65 movss [esp+0x18], xmm1
    c.xmm[1] = c.xmm[0];  // 00254D6B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00254D6E mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 00254D72 addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0xCu);  // 00254D76 addss xmm2, [esp+0x0C]
    W32(c.esp, c.xmm[2].u[0]);  // 00254D7C movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 00254D81 fld [esp]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00254D84 movss [esp+0x14], xmm0
    CallAt(c, 0x0033ACF4, 0x00254D8F);  // 00254D8A call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00254D8F fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00254D93 fld [esp+0x0C]
    FstpF(c, c.esp);  // 00254D97 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00254D9A fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00254DA0 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254DA3 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254DA5 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00254DA7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00254DAB jnp 0x00254DE6
        LoadSS(c, 0, R32(0x83EB20u));  // 00254DAD movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 00254DB5 divss xmm0, [esp]
        c.xmm[1] = c.xmm[0];  // 00254DBA movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 00254DBD mulss xmm1, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00254DC3 movss [esp+0x14], xmm1
        c.xmm[1] = c.xmm[0];  // 00254DC9 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x18u);  // 00254DCC mulss xmm1, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EAFCu);  // 00254DD2 mulss xmm0, [0x0083EAFC]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00254DDA movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00254DE0 movss [esp+0x1C], xmm0
    }
    x87_push(c, double(F(c.esp + 0x28u)));  // 00254DE6 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254DEA fmul [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00254DEE fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254DF2 fmul [esp+0x18]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00254DF6 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x20u)));  // 00254DF8 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00254DFC fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00254E00 faddp st1, st0
    FstpF(c, c.esp + 0xCu);  // 00254E02 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00254E06 fld [esp+0x0C]
    CallAt(c, 0x001F0FF4, 0x00254E0F);  // 00254E0A call 0x001F0FF4
    FstpF(c, c.esp + 0xCu);  // 00254E0F fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00254E13 fld [esp+0x0C]
    LoadSS(c, 1, R32(0x83ED00u));  // 00254E17 movss xmm1, dword ptr [0x0083ED00]
    FstpF(c, c.esp + 0x8u);  // 00254E1F fstp [esp+0x08]
    x87_push(c, double(F(0x83ED00u)));  // 00254E23 fld [0x0083ED00]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00254E29 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00254E2D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00254E2F fstp st0
    if (!(da > db)) {  // 00254E31 jnbe 0x00254E46
        LoadSS(c, 2, R32(0x83ED48u));  // 00254E33 movss xmm2, dword ptr [0x0083ED48]
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00254E3B movss xmm0, dword ptr [esp+0x08]
        if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00254E49;  // 00254E44 jbe 0x00254E49
    }
    c.xmm[0] = c.xmm[1];  // 00254E46 movaps xmm0, xmm1
loc_00254E49:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB60u);  // 00254E49 mulss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00254E51 divss xmm0, xmm1
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00254E5A jbe 0x00254E62
        c.eax = 0u;  // 00254E5C xor eax, eax
        c.esp = c.esp + 0x2Cu;  // 00254E5E add esp, 0x2C
        return Ret(c);  // 00254E61 ret
    }
    c.eax = 0x1u;  // 00254E62 mov eax, 0x01
    c.esp = c.esp + 0x2Cu;  // 00254E67 add esp, 0x2C
    return Ret(c);  // 00254E6A ret
}

// Turret_CanTargetPoint (0025CCD0): whether a turret can aim at a point: the angles from its tag within its arcs
void Turret_CanTargetPoint(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x64u;  // 0025CCD0 sub esp, 0x64
    Push(c, c.ebx);  // 0025CCD3 push ebx
    c.ebx = R32(c.esp + 0x6Cu);  // 0025CCD4 mov ebx, [esp+0x6C]
    c.eax = R32(c.ebx + 0x24Cu);  // 0025CCD8 mov eax, [ebx+0x24C]
    Push(c, c.ebp);  // 0025CCDE push ebp
    c.ebp = R32(c.esp + 0x78u);  // 0025CCDF mov ebp, [esp+0x78]
    Push(c, c.esi);  // 0025CCE3 push esi
    Push(c, c.edi);  // 0025CCE4 push edi
    c.edi = R32(c.ebx + 0x22Cu);  // 0025CCE5 mov edi, [ebx+0x22C]
    ua = c.edi;
    W32(c.esp + 0x78u, c.eax);  // 0025CCED mov [esp+0x78], eax
    if (ua == 0) goto loc_0025CDA3;  // 0025CCF1 jz 0x0025CDA3
    if ((uint32_t(R8(c.edi + 0x9Cu)) & 0x1u) != 0) goto loc_0025CDA3;  // 0025CCFE jnz 0x0025CDA3
    if ((uint32_t(R8(0x98EBCCu)) & 0x1u) == 0) {  // 0025CD0B jnz 0x0025CD29
        c.eax = R32(0x98EBCCu);  // 0025CD0D mov eax, [0x0098EBCC]
        c.eax = c.eax | 0x1u;  // 0025CD12 or eax, 0x01
        c.edx = 0x8389C0u;  // 0025CD15 mov edx, 0x8389C0
        W32(0x98EBCCu, c.eax);  // 0025CD1A mov [0x0098EBCC], eax
        CallAt(c, 0x00292FE0, 0x0025CD24);  // 0025CD1F call 0x00292FE0
        W32(0x98EBC8u, c.eax);  // 0025CD24 mov [0x0098EBC8], eax
    }
    c.esi = R32(0x98EBC8u);  // 0025CD29 mov esi, [0x0098EBC8]
    c.eax = c.edi;  // 0025CD2F mov eax, edi
    CallAt(c, 0x0023AEA0, 0x0025CD36);  // 0025CD31 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025CEC3;  // 0025CD38 jl 0x0025CEC3
    c.ecx = c.esp + 0x34u;  // 0025CD3E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0025CD42 push ecx
    Push(c, c.eax);  // 0025CD43 push eax
    Push(c, c.ebx);  // 0025CD44 push ebx
    CallAt(c, 0x002E3780, 0x0025CD4A);  // 0025CD45 call 0x002E3780
    c.eax = R32(c.esp + 0x88u);  // 0025CD4A mov eax, [esp+0x88]
    LoadSS(c, 1, R32(c.eax));  // 0025CD51 movss xmm1, dword ptr [eax]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0025CD55 movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0025CD5B movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 0025CD60 movss xmm3, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025CD65 subss xmm1, xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0025CD69 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 0025CD6F movss xmm1, dword ptr [esp+0x74]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0025CD75 subss xmm2, xmm1
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0025CD79 movss [esp+0x2C], xmm2
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 0025CD7F movss xmm2, dword ptr [esp+0x78]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0025CD85 subss xmm3, xmm2
    c.esp = c.esp + 0xCu;  // 0025CD89 add esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0025CD8C movss [esp+0x24], xmm3
    W32(c.ebp, c.xmm[0].u[0]);  // 0025CD92 movss [ebp], xmm0
    W32(c.ebp + 0x4u, c.xmm[1].u[0]);  // 0025CD97 movss [ebp+0x04], xmm1
    W32(c.ebp + 0x8u, c.xmm[2].u[0]);  // 0025CD9C movss [ebp+0x08], xmm2
    goto loc_0025CDFA;  // 0025CDA1 jmp 0x0025CDFA
loc_0025CDA3:
    c.eax = R32(c.esp + 0x7Cu);  // 0025CDA3 mov eax, [esp+0x7C]
    LoadSS(c, 0, R32(c.eax));  // 0025CDA7 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);  // 0025CDAB subss xmm0, [ebx+0x140]
    c.edx = R32(c.ebx + 0x140u);  // 0025CDB3 mov edx, [ebx+0x140]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025CDB9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0025CDBF movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x144u);  // 0025CDC4 subss xmm0, [ebx+0x144]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025CDCC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0025CDD2 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x148u);  // 0025CDD7 subss xmm0, [ebx+0x148]
    W32(c.ebp, c.edx);  // 0025CDDF mov [ebp], edx
    c.eax = R32(c.ebx + 0x144u);  // 0025CDE2 mov eax, [ebx+0x144]
    W32(c.ebp + 0x4u, c.eax);  // 0025CDE8 mov [ebp+0x04], eax
    c.ecx = R32(c.ebx + 0x148u);  // 0025CDEB mov ecx, [ebx+0x148]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025CDF1 movss [esp+0x24], xmm0
    W32(c.ebp + 0x8u, c.ecx);  // 0025CDF7 mov [ebp+0x08], ecx
loc_0025CDFA:
    c.edi = c.esp + 0x28u;  // 0025CDFA lea edi, [esp+0x28]
    c.esi = c.esp + 0x1Cu;  // 0025CDFE lea esi, [esp+0x1C]
    CallAt(c, 0x002A0210, 0x0025CE07);  // 0025CE02 call 0x002A0210
    c.ebp = R32(c.esp + 0x78u);  // 0025CE07 mov ebp, [esp+0x78]
    c.esi = R32(c.esp + 0x84u);  // 0025CE0B mov esi, [esp+0x84]
    c.eax = c.esp + 0x28u;  // 0025CE12 lea eax, [esp+0x28]
    c.edi = 0u;  // 0025CE16 xor edi, edi
    c.ebp = c.ebp + 0x2Cu;  // 0025CE18 add ebp, 0x2C
    c.ebx = c.ebx + 0x150u;  // 0025CE1B add ebx, 0x150
    c.eax = c.eax - c.esi;  // 0025CE21 sub eax, esi
    W32(c.esp + 0x10u, c.eax);  // 0025CE23 mov [esp+0x10], eax
    goto loc_0025CE30;  // 0025CE27 jmp 0x0025CE30
loc_0025CE29:
    c.eax = R32(c.esp + 0x10u);  // 0025CE29 mov eax, [esp+0x10]
    c.ecx = c.ecx;  // 0025CE2D lea ecx, [ecx]
loc_0025CE30:
    c.eax = R32(c.eax + c.esi * 1);  // 0025CE30 mov eax, [eax+esi*1]
    c.edx = R32(c.ebx);  // 0025CE33 mov edx, [ebx]
    W32(c.esp + 0x14u, c.eax);  // 0025CE35 mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 0025CE39 fld [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 0025CE3D mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0025CE41 fsub [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0025CE45 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0025CE50);  // 0025CE4B call 0x0033ACDA
    FstpF(c, c.esp + 0x78u);  // 0025CE50 fstp [esp+0x78]
    x87_push(c, double(F(c.esp + 0x78u)));  // 0025CE54 fld [esp+0x78]
    FstpF(c, c.esp + 0x78u);  // 0025CE58 fstp [esp+0x78]
    x87_push(c, double(F(0x83EB60u)));  // 0025CE5C fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0025CE62 movss xmm0, dword ptr [esp+0x78]
    x87_push(c, double(F(c.esp + 0x78u)));  // 0025CE68 fld [esp+0x78]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025CE6C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025CE6E fstp st0
    if (da > db) {  // 0025CE70 jbe 0x0025CE7A
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0025CE72 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0025CE7A movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0025CE85 jbe 0x0025CE8F
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0025CE87 addss xmm0, [0x0083EBCC]
    }
    W32(c.esi, c.xmm[0].u[0]);  // 0025CE8F movss [esi], xmm0
    if (c.xmm[0].f[0] > F(c.ebp + 0x8u)) goto loc_0025CEC3;  // 0025CE97 jnbe 0x0025CEC3
    LoadSS(c, 1, R32(c.ebp));  // 0025CE99 movss xmm1, dword ptr [ebp]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0025CEC3;  // 0025CEA1 jnbe 0x0025CEC3
    c.edi = c.edi + 1u;  // 0025CEA3 inc edi
    c.ebx = c.ebx + 0x4u;  // 0025CEA4 add ebx, 0x04
    c.esi = c.esi + 0x4u;  // 0025CEA7 add esi, 0x04
    c.ebp = c.ebp + 0x4u;  // 0025CEAA add ebp, 0x04
    if (int32_t(c.edi) < int32_t(0x2u)) goto loc_0025CE29;  // 0025CEB0 jl 0x0025CE29
    c.edi = Pop(c);  // 0025CEB6 pop edi
    c.esi = Pop(c);  // 0025CEB7 pop esi
    c.ebp = Pop(c);  // 0025CEB8 pop ebp
    c.eax = 0x1u;  // 0025CEB9 mov eax, 0x01
    c.ebx = Pop(c);  // 0025CEBE pop ebx
    c.esp = c.esp + 0x64u;  // 0025CEBF add esp, 0x64
    return Ret(c);  // 0025CEC2 ret
loc_0025CEC3:
    c.edi = Pop(c);  // 0025CEC3 pop edi
    c.esi = Pop(c);  // 0025CEC4 pop esi
    c.ebp = Pop(c);  // 0025CEC5 pop ebp
    c.eax = 0u;  // 0025CEC6 xor eax, eax
    c.ebx = Pop(c);  // 0025CEC8 pop ebx
    c.esp = c.esp + 0x64u;  // 0025CEC9 add esp, 0x64
    return Ret(c);  // 0025CECC ret
}

// Turret_PickSentientTarget (00267AC0): the first sentient of the enemy teams a turret can target
void Turret_PickSentientTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00267AC0 push ebp
    c.ebp = c.esp;  // 00267AC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00267AC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 00267AC6 sub esp, 0x34
    c.ecx = R32(c.ebp + 0x8u);  // 00267AC9 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 00267ACC push ebx
    c.ebx = R32(c.ecx + 0x24Cu);  // 00267ACD mov ebx, [ecx+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2u)));  // 00267AD3 mov al, byte ptr [ebx+0x02]
    Push(c, c.esi);  // 00267AD6 push esi
    Push(c, c.edi);  // 00267AD7 push edi
    c.edi = 0u;  // 00267AD8 xor edi, edi
    ua = (c.eax & 0xFF); ub = 0x40u;
    W32(c.esp + 0x18u, c.edi);  // 00267ADC mov [esp+0x18], edi
    if ((ua & ub) == 0) goto loc_00267B2C;  // 00267AE0 jz 0x00267B2C
    c.eax = R32(c.ebx + 0xCu);  // 00267AE2 mov eax, [ebx+0x0C]
    if (c.eax == c.edi) goto loc_00267B2C;  // 00267AE7 jz 0x00267B2C
    c.eax = R32(c.eax + 0x244u);  // 00267AE9 mov eax, [eax+0x244]
    if (c.eax == c.edi) goto loc_00267B2C;  // 00267AF1 jz 0x00267B2C
    c.edx = R32(c.ebx + 0x1Cu);  // 00267AF3 mov edx, [ebx+0x1C]
    c.esi = R32(0x98540Cu);  // 00267AF6 mov esi, [0x0098540C]
    c.edx = c.edx + 0xFA0u;  // 00267AFC add edx, 0xFA0
    if (int32_t(c.esi) <= int32_t(c.edx)) goto loc_00267C1C;  // 00267B04 jle 0x00267C1C
    ua = R32(c.eax + 0x30u); ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00267B0D mov [esp+0x18], eax
    if (ua == ub) {  // 00267B11 jnz 0x00267B28
        c.eax = R32(c.eax);  // 00267B13 mov eax, [eax]
        c.edx = c.esp + 0x1Cu;  // 00267B15 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00267B19 push edx
        Push(c, c.eax);  // 00267B1A push eax
        Push(c, c.ecx);  // 00267B1B push ecx
        CallAt(c, 0x002635C0, 0x00267B21);  // 00267B1C call 0x002635C0
        c.esp = c.esp + 0xCu;  // 00267B21 add esp, 0x0C
        if (c.eax != 0) goto loc_00267B2C;  // 00267B26 jnz 0x00267B2C
    }
    W32(c.esp + 0x18u, c.edi);  // 00267B28 mov [esp+0x18], edi
loc_00267B2C:
    c.ecx = R32(c.ebx + 0x64u);  // 00267B2C mov ecx, [ebx+0x64]
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x52u)));  // 00267B2F mov ax, word ptr [ebx+0x52]
    c.esi = 0x1u;  // 00267B33 mov esi, 0x01
    W32(c.esp + 0x28u, c.esi);  // 00267B38 mov [esp+0x28], esi
    W32(c.esp + 0x20u, c.edi);  // 00267B3C mov [esp+0x20], edi
    W32(c.esp + 0x24u, 0x2u);  // 00267B40 mov dword ptr [esp+0x24], 0x02
    W32(c.esp + 0x2Cu, c.edi);  // 00267B48 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00267B4C mov [esp+0x30], edi
    c.ecx = R32(c.esp + c.ecx * 4 + 0x20u);  // 00267B50 mov ecx, [esp+ecx*4+0x20]
    c.esi = c.esi << (c.ecx & 31);  // 00267B54 shl esi, cl
    if (int16_t((c.eax & 0xFFFF)) > int16_t(0xFFFFu)) {  // 00267B5A jle 0x00267B78
        c.ecx = R32(0x985378u);  // 00267B5C mov ecx, [0x00985378]
        c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00267B62 movsx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00267B65 lea eax, [eax+eax*2]
        c.eax = c.eax << 5u;  // 00267B68 shl eax, 0x05
        c.eax = c.eax + c.ecx;  // 00267B6B add eax, ecx
        c.edi = c.esi;  // 00267B6D mov edi, esi
        CallAt(c, 0x001FA510, 0x00267B74);  // 00267B6F call 0x001FA510
        c.edi = 0u;  // 00267B74 xor edi, edi
        goto loc_00267B7D;  // 00267B76 jmp 0x00267B7D
    }
    CallAt(c, 0x001FA570, 0x00267B7D);  // 00267B78 call 0x001FA570
loc_00267B7D:
    c.esi = c.eax;  // 00267B7D mov esi, eax
    if (c.esi != c.edi) {  // 00267B81 jz 0x00267C12
        c.edx = R32(0x985378u);  // 00267B87 mov edx, [0x00985378]
        c.ecx = c.esi;  // 00267B8D mov ecx, esi
        c.ecx = c.ecx - c.edx;  // 00267B8F sub ecx, edx
        c.eax = 0x2AAAAAABu;  // 00267B91 mov eax, 0x2AAAAAAB
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00267B96 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 00267B98 sar edx, 0x04
        c.eax = c.edx;  // 00267B9B mov eax, edx
        c.eax = c.eax >> 31u;  // 00267B9D shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 00267BA0 add eax, edx
        W16(c.ebx + 0x52u, uint16_t((c.eax & 0xFFFF)));  // 00267BA2 mov word ptr [ebx+0x52], ax
        if (R32(c.esi + 0x30u) != c.edi) goto loc_00267C18;  // 00267BA9 jnz 0x00267C18
        c.edx = R32(c.esi);  // 00267BAB mov edx, [esi]
        c.ebx = R32(c.ebp + 0x8u);  // 00267BAD mov ebx, [ebp+0x08]
        c.ecx = c.esp + 0x1Cu;  // 00267BB0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00267BB4 push ecx
        Push(c, c.edx);  // 00267BB5 push edx
        Push(c, c.ebx);  // 00267BB6 push ebx
        CallAt(c, 0x002635C0, 0x00267BBC);  // 00267BB7 call 0x002635C0
        c.esp = c.esp + 0xCu;  // 00267BBC add esp, 0x0C
        ua = c.eax;
        c.eax = R32(c.esp + 0x18u);  // 00267BC1 mov eax, [esp+0x18]
        if (ua == 0) goto loc_00267C1C;  // 00267BC5 jz 0x00267C1C
        if (c.eax != c.edi) {  // 00267BC9 jz 0x00267C09
            c.ecx = R32(c.eax);  // 00267BCB mov ecx, [eax]
            { uint32_t ea = (uint32_t)(c.ecx + 0x140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00267BCD movaps xmm1, [ecx+0x140]
            { uint32_t ea = (uint32_t)(c.ebx + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00267BD4 movaps xmm0, [ebx+0x140]
            { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00267BDB subps xmm0, xmm1
            { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00267BDE mulps xmm0, xmm0
            c.xmm[1] = c.xmm[0];  // 00267BE1 movaps xmm1, xmm0
            c.xmm[2] = c.xmm[0];  // 00267BE4 movaps xmm2, xmm0
            { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00267BE7 shufps xmm1, xmm0, 0xAA
            { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00267BEB shufps xmm2, xmm0, 0x55
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00267BEF addss xmm0, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00267BF3 addss xmm0, xmm1
            { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00267BF7 movaps [esp+0x20], xmm0
            LoadSS(c, 0, R32(c.esp + 0x20u));  // 00267BFC movss xmm0, dword ptr [esp+0x20]
            if (!(c.xmm[0].f[0] > F(c.esp + 0x1Cu))) goto loc_00267C1C;  // 00267C07 jbe 0x00267C1C
        }
        c.eax = c.esi;  // 00267C09 mov eax, esi
        c.edi = Pop(c);  // 00267C0B pop edi
        c.esi = Pop(c);  // 00267C0C pop esi
        c.ebx = Pop(c);  // 00267C0D pop ebx
        c.esp = c.ebp;  // 00267C0E mov esp, ebp
        c.ebp = Pop(c);  // 00267C10 pop ebp
        return Ret(c);  // 00267C11 ret
    }
    W16(c.ebx + 0x52u, uint16_t(0xFFFFu));  // 00267C12 mov word ptr [ebx+0x52], 0xFFFF
loc_00267C18:
    c.eax = R32(c.esp + 0x18u);  // 00267C18 mov eax, [esp+0x18]
loc_00267C1C:
    c.edi = Pop(c);  // 00267C1C pop edi
    c.esi = Pop(c);  // 00267C1D pop esi
    c.ebx = Pop(c);  // 00267C1E pop ebx
    c.esp = c.ebp;  // 00267C1F mov esp, ebp
    c.ebp = Pop(c);  // 00267C21 pop ebp
    return Ret(c);  // 00267C22 ret
}

// Turret_AimAtTarget (00267C30): aims a turret at its target: the aim point, the target angles from its tag
void Turret_AimAtTarget(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 00267C30 sub esp, 0x58
    Push(c, c.ebx);  // 00267C33 push ebx
    c.ebx = R32(c.esp + 0x60u);  // 00267C34 mov ebx, [esp+0x60]
    c.eax = c.esp + 0x4u;  // 00267C38 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00267C3C push eax
    Push(c, c.ecx);  // 00267C3D push ecx
    Push(c, c.edx);  // 00267C3E push edx
    Push(c, c.ebx);  // 00267C3F push ebx
    Push(c, c.edi);  // 00267C40 push edi
    CallAt(c, 0x002638B0, 0x00267C46);  // 00267C41 call 0x002638B0
    c.esp = c.esp + 0x14u;  // 00267C46 add esp, 0x14
    if (c.eax == 0) {  // 00267C4B jnz 0x00267C52
        c.ebx = Pop(c);  // 00267C4D pop ebx
        c.esp = c.esp + 0x58u;  // 00267C4E add esp, 0x58
        return Ret(c);  // 00267C51 ret
    }
    c.eax = c.esp + 0x4u;  // 00267C52 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00267C56 push eax
    Push(c, c.edi);  // 00267C57 push edi
    c.edx = 0x1u;  // 00267C58 mov edx, 0x01
    CallAt(c, 0x0024E300, 0x00267C62);  // 00267C5D call 0x0024E300
    LoadSS(c, 0, R32(c.edi + 0x98u));  // 00267C62 movss xmm0, dword ptr [edi+0x98]
    c.esp = c.esp + 0x8u;  // 00267C6A add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00267C74 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00267C78 jp 0x00267C84
        c.eax = 0x1u;  // 00267C7A mov eax, 0x01
        c.ebx = Pop(c);  // 00267C7F pop ebx
        c.esp = c.esp + 0x58u;  // 00267C80 add esp, 0x58
        return Ret(c);  // 00267C83 ret
    }
    c.ecx = c.esp + 0x4u;  // 00267C84 lea ecx, [esp+0x04]
    c.eax = c.ebx;  // 00267C88 mov eax, ebx
    CallAt(c, 0x002066E0, 0x00267C8F);  // 00267C8A call 0x002066E0
    if ((uint32_t(R8(0x98F1B8u)) & 0x1u) == 0) {  // 00267C96 jnz 0x00267CB4
        c.eax = R32(0x98F1B8u);  // 00267C98 mov eax, [0x0098F1B8]
        c.eax = c.eax | 0x1u;  // 00267C9D or eax, 0x01
        c.edx = 0x8389C0u;  // 00267CA0 mov edx, 0x8389C0
        W32(0x98F1B8u, c.eax);  // 00267CA5 mov [0x0098F1B8], eax
        CallAt(c, 0x00292FE0, 0x00267CAF);  // 00267CAA call 0x00292FE0
        W32(0x98F1B4u, c.eax);  // 00267CAF mov [0x0098F1B4], eax
    }
    c.eax = R32(c.edi + 0x22Cu);  // 00267CB4 mov eax, [edi+0x22C]
    ua = c.eax;
    Push(c, c.esi);  // 00267CBC push esi
    if (ua == 0) goto loc_00267DB7;  // 00267CBD jz 0x00267DB7
    c.esi = R32(0x98F1B4u);  // 00267CC3 mov esi, [0x0098F1B4]
    CallAt(c, 0x0023AEA0, 0x00267CCE);  // 00267CC9 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_00267DB7;  // 00267CD0 jl 0x00267DB7
    c.ecx = c.esp + 0x20u;  // 00267CD6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00267CDA push ecx
    Push(c, c.eax);  // 00267CDB push eax
    Push(c, c.edi);  // 00267CDC push edi
    CallAt(c, 0x002E3780, 0x00267CE2);  // 00267CDD call 0x002E3780
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00267CE2 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 00267CE8 subss xmm0, [esp+0x5C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00267CEE movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00267CF4 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 00267CFA subss xmm0, [esp+0x60]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00267D00 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00267D06 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x64u);  // 00267D0C subss xmm0, [esp+0x64]
    c.esp = c.esp + 0xCu;  // 00267D12 add esp, 0x0C
    c.esi = c.esp + 0x14u;  // 00267D15 lea esi, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00267D19 movss [esp+0x1C], xmm0
    CallAt(c, 0x002A0EA0, 0x00267D24);  // 00267D1F call 0x002A0EA0
    c.eax = R32(c.ebx);  // 00267D24 mov eax, [ebx]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00267D26 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00267D2C movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 00267D34 subss xmm0, [esp+0x50]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00267D3A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00267D40 movss xmm0, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 00267D48 subss xmm0, [esp+0x54]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00267D4E movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00267D54 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 00267D5C subss xmm0, [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBA8u);  // 00267D62 addss xmm0, [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00267D6A movss [esp+0x1C], xmm0
    CallAt(c, 0x002A0EA0, 0x00267D75);  // 00267D70 call 0x002A0EA0
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00267D75 movss xmm1, dword ptr [esp+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00267D7E jbe 0x00267D8F
        c.xmm[2] = c.xmm[0];  // 00267D80 movaps xmm2, xmm0
        c.xmm[0] = c.xmm[1];  // 00267D83 movaps xmm0, xmm1
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00267D86 movss [esp+0x08], xmm2
        c.xmm[1] = c.xmm[2];  // 00267D8C movaps xmm1, xmm2
    }
    LoadSS(c, 2, R32(c.edi + 0x90u));  // 00267D8F movss xmm2, dword ptr [edi+0x90]
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_00267DE3;  // 00267D9A jb 0x00267DE3
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_00267DBF;  // 00267D9F jb 0x00267DBF
    c.xmm[0] = X86Xmm{};  // 00267DA1 xorps xmm0, xmm0
    c.esi = Pop(c);  // 00267DA4 pop esi
    W32(c.edi + 0x98u, c.xmm[0].u[0]);  // 00267DA5 movss [edi+0x98], xmm0
    c.eax = 0x1u;  // 00267DAD mov eax, 0x01
    c.ebx = Pop(c);  // 00267DB2 pop ebx
    c.esp = c.esp + 0x58u;  // 00267DB3 add esp, 0x58
    return Ret(c);  // 00267DB6 ret
loc_00267DB7:
    c.esi = Pop(c);  // 00267DB7 pop esi
    c.eax = 0u;  // 00267DB8 xor eax, eax
    c.ebx = Pop(c);  // 00267DBA pop ebx
    c.esp = c.esp + 0x58u;  // 00267DBB add esp, 0x58
    return Ret(c);  // 00267DBE ret
loc_00267DBF:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x90u);  // 00267DBF subss xmm0, [edi+0x90]
    if (!(c.xmm[0].f[0] > F(c.edi + 0x98u))) goto loc_00267E00;  // 00267DCE jbe 0x00267E00
    c.esi = Pop(c);  // 00267DD0 pop esi
    W32(c.edi + 0x98u, c.xmm[0].u[0]);  // 00267DD1 movss [edi+0x98], xmm0
    c.eax = 0x1u;  // 00267DD9 mov eax, 0x01
    c.ebx = Pop(c);  // 00267DDE pop ebx
    c.esp = c.esp + 0x58u;  // 00267DDF add esp, 0x58
    return Ret(c);  // 00267DE2 ret
loc_00267DE3:
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x90u);  // 00267DE3 subss xmm1, [edi+0x90]
    LoadSS(c, 0, R32(c.edi + 0x98u));  // 00267DEB movss xmm0, dword ptr [edi+0x98]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00267E00;  // 00267DF6 jbe 0x00267E00
    W32(c.edi + 0x98u, c.xmm[1].u[0]);  // 00267DF8 movss [edi+0x98], xmm1
loc_00267E00:
    c.esi = Pop(c);  // 00267E00 pop esi
    c.eax = 0x1u;  // 00267E01 mov eax, 0x01
    c.ebx = Pop(c);  // 00267E06 pop ebx
    c.esp = c.esp + 0x58u;  // 00267E07 add esp, 0x58
    return Ret(c);  // 00267E0A ret
}

// G_CalcLinkedEntityMatrix (002E4280): the matrix of a linked entity: its parent's tag matrix times its offset
void G_CalcLinkedEntityMatrix(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 002E4280 sub esp, 0x30
    Push(c, c.esi);  // 002E4283 push esi
    c.esi = R32(c.eax + 0x3CCu);  // 002E4284 mov esi, [eax+0x3CC]
    c.ecx = c.esp + 0x4u;  // 002E428A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002E428E push ecx
    CallAt(c, 0x002DF3E0, 0x002E4294);  // 002E428F call 0x002DF3E0
    LoadSS(c, 3, R32(c.esi + 0x40u));  // 002E4294 movss xmm3, dword ptr [esi+0x40]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002E4299 movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002E429F movss xmm0, dword ptr [esp+0x14]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002E42A5 mulss xmm3, xmm2
    c.xmm[1] = c.xmm[0];  // 002E42A9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x44u);  // 002E42AC mulss xmm1, [esi+0x44]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002E42B1 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002E42B5 movss xmm1, dword ptr [esp+0x20]
    c.xmm[4] = c.xmm[1];  // 002E42BB movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esi + 0x48u);  // 002E42BE mulss xmm4, [esi+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 002E42C3 addss xmm3, xmm4
    W32(c.edi, c.xmm[3].u[0]);  // 002E42C7 movss [edi], xmm3
    LoadSS(c, 3, R32(c.esi + 0x4Cu));  // 002E42CB movss xmm3, dword ptr [esi+0x4C]
    LoadSS(c, 4, R32(c.esi + 0x50u));  // 002E42D0 movss xmm4, dword ptr [esi+0x50]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002E42D5 mulss xmm3, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002E42D9 mulss xmm4, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 002E42DD addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0x54u));  // 002E42E1 movss xmm4, dword ptr [esi+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 002E42E6 mulss xmm4, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 002E42EA addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 002E42EE movss xmm4, dword ptr [esp+0x0C]
    W32(c.edi + 0xCu, c.xmm[3].u[0]);  // 002E42F4 movss [edi+0x0C], xmm3
    LoadSS(c, 3, R32(c.esi + 0x58u));  // 002E42F9 movss xmm3, dword ptr [esi+0x58]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002E42FE mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi + 0x5Cu));  // 002E4302 movss xmm2, dword ptr [esi+0x5C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002E4307 mulss xmm2, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002E430B addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi + 0x60u));  // 002E430F movss xmm2, dword ptr [esi+0x60]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002E4314 mulss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002E4318 addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002E431C movss xmm2, dword ptr [esp+0x18]
    W32(c.edi + 0x18u, c.xmm[3].u[0]);  // 002E4322 movss [edi+0x18], xmm3
    LoadSS(c, 5, R32(c.esi + 0x40u));  // 002E4327 movss xmm5, dword ptr [esi+0x40]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 002E432C mulss xmm5, xmm4
    c.xmm[3] = c.xmm[2];  // 002E4330 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esi + 0x44u);  // 002E4333 mulss xmm3, [esi+0x44]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[3].f[0];  // 002E4338 addss xmm5, xmm3
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 002E433C movss xmm3, dword ptr [esp+0x24]
    c.xmm[6] = c.xmm[3];  // 002E4342 movaps xmm6, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esi + 0x48u);  // 002E4345 mulss xmm6, [esi+0x48]
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002E434A addss xmm5, xmm6
    W32(c.edi + 0x4u, c.xmm[5].u[0]);  // 002E434E movss [edi+0x04], xmm5
    LoadSS(c, 5, R32(c.esi + 0x4Cu));  // 002E4353 movss xmm5, dword ptr [esi+0x4C]
    LoadSS(c, 6, R32(c.esi + 0x50u));  // 002E4358 movss xmm6, dword ptr [esi+0x50]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 002E435D mulss xmm5, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 002E4361 mulss xmm6, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002E4365 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esi + 0x54u));  // 002E4369 movss xmm6, dword ptr [esi+0x54]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 002E436E mulss xmm6, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 002E4372 addss xmm5, xmm6
    W32(c.edi + 0x10u, c.xmm[5].u[0]);  // 002E4376 movss [edi+0x10], xmm5
    LoadSS(c, 5, R32(c.esi + 0x58u));  // 002E437B movss xmm5, dword ptr [esi+0x58]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 002E4380 mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.esi + 0x5Cu));  // 002E4384 movss xmm4, dword ptr [esi+0x5C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002E4389 mulss xmm4, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 002E438D addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esi + 0x60u));  // 002E4391 movss xmm4, dword ptr [esi+0x60]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002E4396 mulss xmm4, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[4].f[0];  // 002E439A addss xmm5, xmm4
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 002E439E movss xmm4, dword ptr [esp+0x1C]
    W32(c.edi + 0x1Cu, c.xmm[5].u[0]);  // 002E43A4 movss [edi+0x1C], xmm5
    LoadSS(c, 6, R32(c.esi + 0x40u));  // 002E43A9 movss xmm6, dword ptr [esi+0x40]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x10u);  // 002E43AE mulss xmm6, [esp+0x10]
    c.xmm[5] = c.xmm[4];  // 002E43B4 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esi + 0x44u);  // 002E43B7 mulss xmm5, [esi+0x44]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[5].f[0];  // 002E43BC addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 002E43C0 movss xmm5, dword ptr [esp+0x28]
    c.xmm[7] = c.xmm[5];  // 002E43C6 movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] * F(c.esi + 0x48u);  // 002E43C9 mulss xmm7, [esi+0x48]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002E43CE addss xmm6, xmm7
    W32(c.edi + 0x8u, c.xmm[6].u[0]);  // 002E43D2 movss [edi+0x08], xmm6
    LoadSS(c, 6, R32(c.esi + 0x4Cu));  // 002E43D7 movss xmm6, dword ptr [esi+0x4C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x10u);  // 002E43DC mulss xmm6, [esp+0x10]
    LoadSS(c, 7, R32(c.esi + 0x50u));  // 002E43E2 movss xmm7, dword ptr [esi+0x50]
    c.esp = c.esp + 0x4u;  // 002E43E7 add esp, 0x04
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 002E43EA mulss xmm7, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002E43EE addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0x54u));  // 002E43F2 movss xmm7, dword ptr [esi+0x54]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002E43F7 mulss xmm7, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002E43FB addss xmm6, xmm7
    W32(c.edi + 0x14u, c.xmm[6].u[0]);  // 002E43FF movss [edi+0x14], xmm6
    LoadSS(c, 6, R32(c.esi + 0x58u));  // 002E4404 movss xmm6, dword ptr [esi+0x58]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0xCu);  // 002E4409 mulss xmm6, [esp+0x0C]
    LoadSS(c, 7, R32(c.esi + 0x5Cu));  // 002E440F movss xmm7, dword ptr [esi+0x5C]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 002E4414 mulss xmm7, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002E4418 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esi + 0x60u));  // 002E441C movss xmm7, dword ptr [esi+0x60]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 002E4421 mulss xmm7, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[7].f[0];  // 002E4425 addss xmm6, xmm7
    W32(c.edi + 0x20u, c.xmm[6].u[0]);  // 002E4429 movss [edi+0x20], xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x68u);  // 002E442E mulss xmm0, [esi+0x68]
    LoadSS(c, 6, R32(c.esi + 0x64u));  // 002E4433 movss xmm6, dword ptr [esi+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x6Cu);  // 002E4438 mulss xmm1, [esi+0x6C]
    c.xmm[6].f[0] = c.xmm[6].f[0] * F(c.esp + 0x4u);  // 002E443D mulss xmm6, [esp+0x04]
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[0].f[0];  // 002E4443 addss xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] + c.xmm[1].f[0];  // 002E4447 addss xmm6, xmm1
    c.xmm[6].f[0] = c.xmm[6].f[0] + F(c.esp + 0x28u);  // 002E444B addss xmm6, [esp+0x28]
    W32(c.edi + 0x24u, c.xmm[6].u[0]);  // 002E4451 movss [edi+0x24], xmm6
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 002E4456 movss xmm0, dword ptr [esi+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);  // 002E445B mulss xmm0, [esp+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x68u);  // 002E4461 mulss xmm2, [esi+0x68]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esi + 0x6Cu);  // 002E4466 mulss xmm3, [esi+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E446B addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002E446F addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x2Cu);  // 002E4473 addss xmm0, [esp+0x2C]
    W32(c.edi + 0x28u, c.xmm[0].u[0]);  // 002E4479 movss [edi+0x28], xmm0
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 002E447E movss xmm0, dword ptr [esi+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 002E4483 mulss xmm0, [esp+0x0C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esi + 0x68u);  // 002E4489 mulss xmm4, [esi+0x68]
    c.xmm[5].f[0] = c.xmm[5].f[0] * F(c.esi + 0x6Cu);  // 002E448E mulss xmm5, [esi+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002E4493 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002E4497 addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x30u);  // 002E449B addss xmm0, [esp+0x30]
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 002E44A1 movss [edi+0x2C], xmm0
    c.esi = Pop(c);  // 002E44A6 pop esi
    c.esp = c.esp + 0x30u;  // 002E44A7 add esp, 0x30
    return Ret(c);  // 002E44AA ret
}

// Path_DisconnectPathsForEntity (002E8EF0): disconnects the path links an entity blocks (nodes in its cylinder that cannot see each other), recording them
void Path_DisconnectPathsForEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E8EF0 push ebp
    c.ebp = c.esp;  // 002E8EF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E8EF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x464u;  // 002E8EF6 sub esp, 0x464
    Push(c, c.ebx);  // 002E8EFC push ebx
    Push(c, c.esi);  // 002E8EFD push esi
    c.esi = R32(c.ebp + 0x8u);  // 002E8EFE mov esi, [ebp+0x08]
    c.eax = R32(c.esi + 0x194u);  // 002E8F01 mov eax, [esi+0x194]
    ua = c.eax;
    Push(c, c.edi);  // 002E8F09 push edi
    if (ua == 0) goto loc_002E9110;  // 002E8F0A jz 0x002E9110
    c.ebx = R32(c.ebp + 0xCu);  // 002E8F10 mov ebx, [ebp+0x0C]
    c.eax = c.ebx;  // 002E8F13 mov eax, ebx
    CallAt(c, 0x002C5EF0, 0x002E8F1A);  // 002E8F15 call 0x002C5EF0
    W32(c.ebx + 0x2A4u, R32(c.ebx + 0x2A4u) & 0xFFFFBFFFu);  // 002E8F1A and dword ptr [ebx+0x2A4], 0xFFFFBFFF
    c.eax = R32(0x98540Cu);  // 002E8F24 mov eax, [0x0098540C]
    c.edi = R32(0x95F4F4u);  // 002E8F29 mov edi, [0x0095F4F4]
    W32(c.ebx + 0x414u, c.eax);  // 002E8F2F mov [ebx+0x414], eax
    c.ecx = c.ebx + 0x110u;  // 002E8F35 lea ecx, [ebx+0x110]
    c.edx = R32(c.ecx);  // 002E8F3B mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E8F3D mov eax, [ecx+0x04]
    W32(c.esp + 0x30u, c.edx);  // 002E8F40 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E8F44 mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 002E8F47 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E8F4B mov eax, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002E8F4E mov [esp+0x38], edx
    c.ecx = c.ebx + 0x100u;  // 002E8F52 lea ecx, [ebx+0x100]
    c.edx = R32(c.ecx);  // 002E8F58 mov edx, [ecx]
    W32(c.esp + 0x3Cu, c.eax);  // 002E8F5A mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x4u);  // 002E8F5E mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E8F61 movaps xmm1, [esp+0x30]
    W32(c.esp + 0x10u, c.edx);  // 002E8F66 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E8F6A mov edx, [ecx+0x08]
    Push(c, 0xFFFFFFFFu);  // 002E8F6D push 0xFFFFFFFF
    W32(c.esp + 0x18u, c.eax);  // 002E8F6F mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E8F73 mov eax, [ecx+0x0C]
    Push(c, 0x80u);  // 002E8F76 push 0x80
    W32(c.esp + 0x20u, c.edx);  // 002E8F7B mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 002E8F7F mov [esp+0x24], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E8F83 movaps xmm0, [esp+0x18]
    c.ecx = c.esp + 0x78u;  // 002E8F88 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 002E8F8C push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E8F8D addps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 002E8F90 movss xmm1, dword ptr [0x0083EB24]
    Push(c, 0x43800000u);  // 002E8F98 push 0x43800000
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002E8F9D shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002E8FA1 mulps xmm0, xmm1
    Push(c, 0x43990000u);  // 002E8FA4 push 0x43990000
    c.ecx = c.esp + 0x24u;  // 002E8FA9 lea ecx, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E8FAD movaps [esp+0x24], xmm0
    CallAt(c, 0x002B1060, 0x002E8FB7);  // 002E8FB2 call 0x002B1060
    c.edx = c.eax;  // 002E8FB7 mov edx, eax
    c.ecx = 0u;  // 002E8FB9 xor ecx, ecx
    ua = c.edx;
    W32(c.esp + 0x48u, c.edx);  // 002E8FBD mov [esp+0x48], edx
    W32(c.esp + 0xCu, c.ecx);  // 002E8FC1 mov [esp+0x0C], ecx
    if (int32_t(ua) <= 0) goto loc_002E9110;  // 002E8FC5 jle 0x002E9110
    goto loc_002E8FD0;  // 002E8FCB jmp 0x002E8FD0
loc_002E8FD0:
    c.esi = R32(c.esp + c.ecx * 8 + 0x70u);  // 002E8FD0 mov esi, [esp+ecx*8+0x70]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x62u)))));  // 002E8FD4 movsx eax, word ptr [esi+0x62]
    c.eax = c.eax - 1u;  // 002E8FD8 dec eax
    if (int32_t(c.eax) < 0) goto loc_002E9103;  // 002E8FD9 js 0x002E9103
    c.ecx = c.eax + c.eax * 2;  // 002E8FDF lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 2u;  // 002E8FE2 shl ecx, 0x02
    c.eax = c.eax + 1u;  // 002E8FE5 inc eax
    W32(c.esp + 0x28u, c.ecx);  // 002E8FE6 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 002E8FEA mov [esp+0x2C], eax
    c.edi = c.edi;  // 002E8FEE mov edi, edi
loc_002E8FF0:
    c.eax = R32(c.esi + 0x64u);  // 002E8FF0 mov eax, [esi+0x64]
    c.eax = c.eax + c.ecx;  // 002E8FF3 add eax, ecx
    W32(c.esp + 0x4Cu, c.eax);  // 002E8FF5 mov [esp+0x4C], eax
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002E8FF9 mov ax, word ptr [eax]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E90E1;  // 002E8FFF jz 0x002E90E1
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002E90E1;  // 002E9009 jz 0x002E90E1
    c.edx = 0u;  // 002E900F xor edx, edx
    SetLow16(c.edx, (c.eax & 0xFFFF));  // 002E9011 mov dx, ax
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);  // 002E9014 shr dx, 0x09
    c.edx = c.edx - 1u;  // 002E9018 dec edx
    c.ecx = (c.edx & 0xFFFF);  // 002E9019 movzx ecx, dx
    c.edx = R32(c.ebp + 0x8u);  // 002E901C mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002E901F mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_002E90E1;  // 002E9025 jz 0x002E90E1
    c.edx = R32(c.ecx + 0x10u);  // 002E902B mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002E902E and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002E9033 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002E9036 add eax, edx
    if (c.eax == 0) goto loc_002E90E1;  // 002E9038 jz 0x002E90E1
    LoadSS(c, 1, R32(c.eax + 0x4Cu));  // 002E903E movss xmm1, dword ptr [eax+0x4C]
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 002E9043 movss xmm0, dword ptr [eax+0x44]
    c.ecx = R32(c.ebx + 0x224u);  // 002E9048 mov ecx, [ebx+0x224]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002E904E movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 002E9054 movss xmm1, dword ptr [eax+0x48]
    Push(c, 0x1u);  // 002E9059 push 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002E905B movss [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002E9061 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4Cu));  // 002E9067 movss xmm1, dword ptr [esi+0x4C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E906C movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E9072 movaps xmm0, [esp+0x14]
    Push(c, 0x2820011u);  // 002E9077 push 0x2820011
    Push(c, c.ecx);  // 002E907C push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E907D movaps [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002E9082 movss xmm0, dword ptr [esi+0x44]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002E9087 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002E908D movss xmm1, dword ptr [esi+0x48]
    c.eax = c.esp + 0x5Cu;  // 002E9092 lea eax, [esp+0x5C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002E9096 movss [esp+0x48], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002E909C movss [esp+0x40], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002E90A2 movss [esp+0x3C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E90A8 movaps xmm0, [esp+0x3C]
    Push(c, 0x960060u);  // 002E90AD push 0x960060
    Push(c, c.eax);  // 002E90B2 push eax
    c.edi = c.esp + 0x74u;  // 002E90B3 lea edi, [esp+0x74]
    c.ebx = 0x95FE60u;  // 002E90B7 mov ebx, 0x95FE60
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E90BC movaps [esp+0x64], xmm0
    CallAt(c, 0x002E75D0, 0x002E90C6);  // 002E90C1 call 0x002E75D0
    c.esp = c.esp + 0x14u;  // 002E90C6 add esp, 0x14
    if (c.eax != 0) {  // 002E90CB jz 0x002E90DE
        c.ecx = R32(c.ebp + 0xCu);  // 002E90CD mov ecx, [ebp+0x0C]
        c.eax = R32(c.ebp + 0x8u);  // 002E90D0 mov eax, [ebp+0x08]
        Push(c, c.esi);  // 002E90D3 push esi
        Push(c, c.ecx);  // 002E90D4 push ecx
        c.ecx = R32(c.esp + 0x54u);  // 002E90D5 mov ecx, [esp+0x54]
        CallAt(c, 0x002B9740, 0x002E90DE);  // 002E90D9 call 0x002B9740
    }
    c.ebx = R32(c.ebp + 0xCu);  // 002E90DE mov ebx, [ebp+0x0C]
loc_002E90E1:
    c.ecx = R32(c.esp + 0x28u);  // 002E90E1 mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 002E90E5 mov eax, [esp+0x2C]
    c.ecx = c.ecx - 0xCu;  // 002E90E9 sub ecx, 0x0C
    c.eax = c.eax - 1u;  // 002E90EC dec eax
    ua = c.eax;
    W32(c.esp + 0x28u, c.ecx);  // 002E90ED mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 002E90F1 mov [esp+0x2C], eax
    if (ua != 0) goto loc_002E8FF0;  // 002E90F5 jnz 0x002E8FF0
    c.edx = R32(c.esp + 0x48u);  // 002E90FB mov edx, [esp+0x48]
    c.ecx = R32(c.esp + 0xCu);  // 002E90FF mov ecx, [esp+0x0C]
loc_002E9103:
    c.ecx = c.ecx + 1u;  // 002E9103 inc ecx
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0xCu, c.ecx);  // 002E9106 mov [esp+0x0C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E8FD0;  // 002E910A jl 0x002E8FD0
loc_002E9110:
    c.edi = Pop(c);  // 002E9110 pop edi
    c.esi = Pop(c);  // 002E9111 pop esi
    c.ebx = Pop(c);  // 002E9112 pop ebx
    c.esp = c.ebp;  // 002E9113 mov esp, ebp
    c.ebp = Pop(c);  // 002E9115 pop ebp
    return Ret(c, 0x8);  // 002E9116 ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(0024D940) { decomp::G_SetupVehiclePool(ctx); }
DECOMP_FUNC(002529C0) { decomp::Vehicle_GatherCollisionCandidates(ctx); }
DECOMP_FUNC(00254A10) { decomp::G_SimulateGrenadeBounce(ctx); }
DECOMP_FUNC(00254BD0) { decomp::Turret_IsPlayerWithinArc(ctx); }
DECOMP_FUNC(0025CCD0) { decomp::Turret_CanTargetPoint(ctx); }
DECOMP_FUNC(00267AC0) { decomp::Turret_PickSentientTarget(ctx); }
DECOMP_FUNC(00267C30) { decomp::Turret_AimAtTarget(ctx); }
DECOMP_FUNC(002E4280) { decomp::G_CalcLinkedEntityMatrix(ctx); }
DECOMP_FUNC(002E8EF0) { decomp::Path_DisconnectPathsForEntity(ctx); }
// ---- a1 round 3 ----
// Agent 1, round 3: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// GScr_PhysicsLaunch (000144D0): the entity (handle in ecx, checked against the entity table at 0x97A968) launched with the two vectors (G_PhysicsLaunch)
void GScr_PhysicsLaunch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000144D0 push ebp
    c.ebp = c.esp;  // 000144D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000144D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000144D6 sub esp, 0x20
    c.eax = R32(c.ebp + 0xCu);  // 000144D9 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000144DC movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 000144E1 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.ebp + 0x8u);  // 000144E5 mov ecx, [ebp+0x08]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000144E8 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 000144EE movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(c.ebp + 0x10u);  // 000144F3 mov eax, [ebp+0x10]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000144F6 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000144FC movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00014501 movss [esp+0x0C], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00014507 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0001450C movaps xmm0, [esp]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00014510 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00014516 movss xmm1, dword ptr [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0001451B movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax));  // 00014520 movss xmm0, dword ptr [eax]
    c.eax = c.ecx;  // 00014524 mov eax, ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00014526 movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0001452C movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 00014532 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00014537 movaps xmm0, [esp]
    c.eax = c.eax & 0xFFFu;  // 0001453B and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00014545 movaps [esp], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_00014580;  // 00014549 jnl 0x00014580
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001454B mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00014552 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00014580;  // 00014557 jnz 0x00014580
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00014559 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00014580;  // 00014562 jz 0x00014580
    c.ecx = R32(c.ebp + 0x18u);  // 00014564 mov ecx, [ebp+0x18]
    c.edx = R32(c.ebp + 0x14u);  // 00014567 mov edx, [ebp+0x14]
    Push(c, 0x4u);  // 0001456A push 0x04
    Push(c, c.ecx);  // 0001456C push ecx
    Push(c, c.edx);  // 0001456D push edx
    c.ecx = c.esp + 0xCu;  // 0001456E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00014572 push ecx
    c.edx = c.esp + 0x20u;  // 00014573 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00014577 push edx
    CallAt(c, 0x002345A0, 0x0001457D);  // 00014578 call 0x002345A0
    c.esp = c.esp + 0x14u;  // 0001457D add esp, 0x14
loc_00014580:
    c.esp = c.ebp;  // 00014580 mov esp, ebp
    c.ebp = Pop(c);  // 00014582 pop ebp
    return Ret(c);  // 00014583 ret
}

// G_NotifyWithEntity_2 (000264D0): a notify with an entity argument: a 0x14-byte record (0x44850) with an entity payload (vtable 0x8317D8) queued on the list at 0x8DD200, then sent (0x2B6DE0) when the entity has a script object
void G_NotifyWithEntity_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F56Cu);  // 000264D0 mov ecx, [0x0095F56C]
    c.esp = c.esp - 0x10u;  // 000264D6 sub esp, 0x10
    Push(c, c.ebx);  // 000264D9 push ebx
    Push(c, c.ebp);  // 000264DA push ebp
    c.ebp = R32(c.esp + 0x20u);  // 000264DB mov ebp, [esp+0x20]
    Push(c, c.esi);  // 000264DF push esi
    c.ebx = 0u;  // 000264E0 xor ebx, ebx
    Push(c, c.ebx);  // 000264E2 push ebx
    Push(c, 0x14u);  // 000264E3 push 0x14
    CallAt(c, 0x00044850, 0x000264EA);  // 000264E5 call 0x00044850
    c.esi = c.eax;  // 000264EA mov esi, eax
    if (c.esi == c.ebx) goto loc_00026532;  // 000264EE jz 0x00026532
    c.ecx = R32(0x95F574u);  // 000264F0 mov ecx, [0x0095F574]
    Push(c, c.ebx);  // 000264F6 push ebx
    Push(c, 0x10u);  // 000264F7 push 0x10
    CallAt(c, 0x00044850, 0x000264FE);  // 000264F9 call 0x00044850
    if (c.eax != c.ebx) {  // 00026500 jz 0x00026516
        W32(c.eax + 0x4u, c.ebx);  // 00026502 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 00026505 mov [eax+0x08], ebx
        W32(c.eax, 0x8317D8u);  // 00026508 mov dword ptr [eax], 0x8317D8
        c.ecx = R32(c.ebp);  // 0002650E mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00026511 mov [eax+0x0C], ecx
        goto loc_00026518;  // 00026514 jmp 0x00026518
    }
    c.eax = 0u;  // 00026516 xor eax, eax
loc_00026518:
    c.ecx = R32(c.edi + 0x224u);  // 00026518 mov ecx, [edi+0x224]
    c.edx = R32(c.esp + 0x20u);  // 0002651E mov edx, [esp+0x20]
    W32(c.esi, c.ebx);  // 00026522 mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 00026524 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.edx);  // 00026527 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 0002652A mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 0002652D mov [esi+0x10], eax
    goto loc_00026534;  // 00026530 jmp 0x00026534
loc_00026532:
    c.esi = 0u;  // 00026532 xor esi, esi
loc_00026534:
    LoadSS(c, 0, R32(0x922EB8u));  // 00026534 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi, 0x8DD200u);  // 0002653C mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 00026542 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 00026547 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 0002654A mov [eax], esi
    c.ecx = R32(0x8DD1F8u);  // 0002654C mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 00026552 inc ecx
    W32(0x8DD204u, c.esi);  // 00026553 mov [0x008DD204], esi
    W32(0x8DD1F8u, c.ecx);  // 00026559 mov [0x008DD1F8], ecx
    c.eax = R32(c.ebp);  // 0002655F mov eax, [ebp]
    c.ecx = R32(c.edi + 0x234u);  // 00026562 mov ecx, [edi+0x234]
    c.esi = Pop(c);  // 00026568 pop esi
    c.ebp = Pop(c);  // 00026569 pop ebp
    W32(c.esp + 0x8u, c.ebx);  // 0002656A mov [esp+0x08], ebx
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00026570 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00026576 movss [esp+0x10], xmm0
    W32(c.esp + 0x4u, c.eax);  // 0002657C mov [esp+0x04], eax
    c.ebx = Pop(c);  // 00026580 pop ebx
    if (ua != ub) {  // 00026581 jz 0x00026592
        c.eax = R32(c.esp + 0x14u);  // 00026583 mov eax, [esp+0x14]
        c.edx = c.esp;  // 00026587 lea edx, [esp]
        Push(c, c.edx);  // 0002658A push edx
        Push(c, c.eax);  // 0002658B push eax
        Push(c, c.edi);  // 0002658C push edi
        CallAt(c, 0x002B6DE0, 0x00026592);  // 0002658D call 0x002B6DE0
    }
    c.esp = c.esp + 0x10u;  // 00026592 add esp, 0x10
    return Ret(c, 0x8);  // 00026595 ret 0x08
}

// G_NotifyWithTwoStrings (00029000): a notify with two string arguments: a 0x14-byte record (0x44850) carrying a two-string payload (vtable 0x839C2C) queued on the list at 0x8DD200, then sent to the entity (0x2B6DE0) when it has a script object
void G_NotifyWithTwoStrings(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F56Cu);  // 00029000 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 00029006 push esi
    Push(c, 0x0u);  // 00029007 push 0x00
    Push(c, 0x14u);  // 00029009 push 0x14
    CallAt(c, 0x00044850, 0x00029010);  // 0002900B call 0x00044850
    c.esi = c.eax;  // 00029010 mov esi, eax
    if (c.esi == 0) goto loc_00029081;  // 00029014 jz 0x00029081
    c.ecx = R32(0x95F574u);  // 00029016 mov ecx, [0x0095F574]
    Push(c, c.edi);  // 0002901C push edi
    Push(c, 0x0u);  // 0002901D push 0x00
    Push(c, 0x14u);  // 0002901F push 0x14
    CallAt(c, 0x00044850, 0x00029026);  // 00029021 call 0x00044850
    c.edi = c.eax;  // 00029026 mov edi, eax
    if (c.edi != 0) {  // 0002902A jz 0x0002905C
        c.eax = R32(c.esp + 0x10u);  // 0002902C mov eax, [esp+0x10]
        W32(c.edi + 0x4u, 0x0u);  // 00029030 mov dword ptr [edi+0x04], 0x00
        W32(c.edi + 0x8u, 0x0u);  // 00029037 mov dword ptr [edi+0x08], 0x00
        Push(c, c.eax);  // 0002903E push eax
        c.ecx = c.edi + 0xCu;  // 0002903F lea ecx, [edi+0x0C]
        W32(c.edi, 0x839C2Cu);  // 00029042 mov dword ptr [edi], 0x839C2C
        CallAt(c, 0x0011D5E0, 0x0002904D);  // 00029048 call 0x0011D5E0
        c.ecx = R32(c.esp + 0x14u);  // 0002904D mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00029051 push ecx
        c.ecx = c.edi + 0x10u;  // 00029052 lea ecx, [edi+0x10]
        CallAt(c, 0x0011D5E0, 0x0002905A);  // 00029055 call 0x0011D5E0
        goto loc_0002905E;  // 0002905A jmp 0x0002905E
    }
    c.edi = 0u;  // 0002905C xor edi, edi
loc_0002905E:
    c.eax = R32(c.ebx + 0x224u);  // 0002905E mov eax, [ebx+0x224]
    c.edx = R32(c.esp + 0xCu);  // 00029064 mov edx, [esp+0x0C]
    W32(c.esi + 0x10u, c.edi);  // 00029068 mov [esi+0x10], edi
    W32(c.esi, 0x0u);  // 0002906B mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 00029071 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edx);  // 00029078 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.eax);  // 0002907B mov [esi+0x0C], eax
    c.edi = Pop(c);  // 0002907E pop edi
    goto loc_00029083;  // 0002907F jmp 0x00029083
loc_00029081:
    c.esi = 0u;  // 00029081 xor esi, esi
loc_00029083:
    W32(c.esi, 0x8DD200u);  // 00029083 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 00029089 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 0002908E mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 00029091 mov [eax], esi
    c.ecx = R32(0x8DD1F8u);  // 00029093 mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 00029099 inc ecx
    W32(0x8DD204u, c.esi);  // 0002909A mov [0x008DD204], esi
    W32(0x8DD1F8u, c.ecx);  // 000290A0 mov [0x008DD1F8], ecx
    c.ecx = R32(c.ebx + 0x234u);  // 000290A6 mov ecx, [ebx+0x234]
    ua = c.ecx;
    c.esi = Pop(c);  // 000290AE pop esi
    if (ua != 0) {  // 000290AF jz 0x000290CA
        c.eax = R32(c.esp + 0x4u);  // 000290B1 mov eax, [esp+0x04]
        W32(c.esp + 0xCu, 0x0u);  // 000290B5 mov dword ptr [esp+0x0C], 0x00
        W32(c.esp + 0x8u, c.eax);  // 000290BD mov [esp+0x08], eax
        W32(c.esp + 0x4u, c.ebx);  // 000290C1 mov [esp+0x04], ebx
        return Jump(c, 0x002B6DE0);  // 000290C5 jmp 0x002B6DE0
    }
    return Ret(c, 0xC);  // 000290CA ret 0x0C
}

}  // namespace
}  // namespace
DECOMP_FUNC(000144D0) { decomp::GScr_PhysicsLaunch(ctx); }
DECOMP_FUNC(000264D0) { decomp::G_NotifyWithEntity_2(ctx); }
DECOMP_FUNC(00029000) { decomp::G_NotifyWithTwoStrings(ctx); }
