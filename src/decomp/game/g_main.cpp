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
