// game / g_vehicle: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include "kernel/memory.h"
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

// Use_Func_Rotate (002581A0): func_rotate use callback: starts the rotation, linked.
void Use_Func_Rotate(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = R32(c.edi + 0x2A0u);
    if (((c.eax & 0xFF) & 0x4u) != 0) {
        c.ecx = R32(c.edi + 0x2FCu);
        W32(c.edi + 0x58u, c.ecx);
        goto loc_002581D2;
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {
        c.edx = R32(c.edi + 0x2FCu);
        W32(c.edi + 0x50u, c.edx);
        goto loc_002581D2;
    }
    c.ecx = R32(c.edi + 0x2FCu);
    W32(c.edi + 0x54u, c.ecx);
loc_002581D2:
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) & 0xFFFFFFEFu);
    }
    CallAt(c, 0x002D7FE0, 0x002581E2);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_Static (002581F0): use callback: toggles the link.
void Use_Static(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = R32(c.edi + 0xD0u);
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;
    if (ua != 0) {
        W32(c.eax, 0x0u);
        c.edi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    CallAt(c, 0x002D7FE0, 0x00258216);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_DropNamedItem (002589E0): use callback: think 0x11 next frame.
void Use_DropNamedItem(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    W32(c.edi + 0x32Cu, 0x11u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x328u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00258A00);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_ToggleLink (00258BA0): use callback: toggles the link (linking clears byte +0x297).
void Use_ToggleLink(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = R32(c.edi + 0xD0u);
    ua = c.ecx;
    c.eax = c.edi + 0xD0u;
    if (ua != 0) {
        W32(c.eax, 0x0u);
        c.edi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    W8(c.edi + 0x297u, uint8_t(0x0u));
    CallAt(c, 0x002D7FE0, 0x00258BCD);
    c.edi = Pop(c);
    return Ret(c);
}

// SelectSpawnPoint (00259000): (avoid point in EAX, angles out in EBX; cdecl origin out): Q3's SelectSpawnPoint.
void SelectSpawnPoint(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0024EF50, 0x0025900E);
    c.edi = c.eax;
    CallAt(c, 0x00254FA0, 0x00259015);
    c.esi = c.eax;
    if (c.esi != c.edi) goto loc_0025902D;
    CallAt(c, 0x00254FA0, 0x00259020);
    c.esi = c.eax;
    if (c.esi != c.edi) goto loc_0025902D;
    CallAt(c, 0x00254FA0, 0x0025902B);
    c.esi = c.eax;
loc_0025902D:
    if (c.esi == 0) {
        Push(c, 0x83BDD8u);
        CallAt(c, 0x00248AF0, 0x0025903B);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esi + 0x140u);
    W32(c.ebp, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.ebp + 0x4u, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEF8u);
    W32(c.ebp + 0x8u, c.xmm[0].u[0]);
    c.edx = R32(c.esi + 0x150u);
    W32(c.ebx, c.edx);
    c.eax = R32(c.esi + 0x154u);
    W32(c.ebx + 0x4u, c.eax);
    c.ecx = R32(c.esi + 0x158u);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    W32(c.ebx + 0x8u, c.ecx);
    c.ebp = Pop(c);
    return Ret(c);
}

// BoxEntity_SetSolidity (00259180): TODO.
void BoxEntity_SetSolidity(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.eax;
    c.edx = R32(c.edi + 0x10u);
    c.edx = c.edx | 0x2u;
    ua = c.ecx;
    c.eax = 0x1u;
    W32(c.edi + 0x338u, 0xAu);
    W32(c.edi + 0x134u, 0x401C0008u);
    W32(c.edi + 0xD4u, c.eax);
    W32(c.edi + 0x10u, c.edx);
    if (ua != 0) {
        W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) | c.eax);
        W32(c.edi + 0x134u, 0x405C0008u);
        CallAt(c, 0x002D7FE0, 0x002591C4);
        c.edi = Pop(c);
        return Ret(c);
    }
    W32(c.edi + 0x2A0u, R32(c.edi + 0x2A0u) & 0xFFFFFFFEu);
    W32(c.edi + 0x134u, 0x411C0008u);
    CallAt(c, 0x002D7FE0, 0x002591DC);
    c.edi = Pop(c);
    return Ret(c);
}

// Use_Item (0025B520): use callback: RespawnItem.
void Use_Item(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x00258CE0, 0x0025B52C);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Turret_TryAimAtTarget (0025D1E0): (turret in EAX, angles out in EDI; point, aiming on the stack): aims at the
// point when Turret_CanTargetPoint allows it (Turret_UpdateAimState), else clears info +2 bit 0x40.
void Turret_TryAimAtTarget(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x14u);
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.esi);
    CallAt(c, 0x0025CCD0, 0x0025D1F8);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.esi = R32(c.esi + 0x24Cu);
        W8(c.esi + 0x2u, uint8_t(uint32_t(R8(c.esi + 0x2u)) & 0xBFu));
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.edi);
    Push(c, c.ebx);
    c.ecx = c.esi;
    CallAt(c, 0x0024FB10, 0x0025D21C);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// ClientDisconnect (002655B0): (entity handle): Q3's ClientDisconnect.
void ClientDisconnect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    Push(c, c.esi);
    c.ecx = 0u;
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002655DD;
    c.edi = R32(c.eax * 8 + 0x97A96Cu);
    c.esi = c.edx;
    c.esi = c.esi >> 12u;
    if (c.esi != c.edi) goto loc_002655DD;
    c.ecx = R32(c.eax * 8 + 0x97A968u);
loc_002655DD:
    c.edi = R32(c.ecx + 0x23Cu);
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00265601;
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.ecx) goto loc_00265601;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_00265601:
    if (R32(c.edi + 0x520u) == 0x2u) {
        c.eax = c.esi;
        CallAt(c, 0x00265500, 0x00265611);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002BE420, 0x00265619);
    c.esp = c.esp + 0x8u;
    W32(c.edi + 0x520u, 0x0u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam (00266D50): MatchTeam with the entity's own state.
void Think_MatchTeam(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.ecx = uint32_t(R8(c.edi + 0x298u));
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00262BA0, 0x00266D68);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam2To3 (00266FC0): MatchTeam state 5.
void Think_MatchTeam2To3(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0x5u);
    CallAt(c, 0x00262BA0, 0x00266FD2);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Think_MatchTeam3To2 (00266FE0): MatchTeam state 6.
void Think_MatchTeam3To2(X86Context& c) {
    c.eax = R32(0x98540Cu);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, 0x6u);
    CallAt(c, 0x00262BA0, 0x00266FF2);
    c.esp = c.esp + 0x8u;
    c.edi = Pop(c);
    return Ret(c);
}

// Artillery_Incoming (00267980): the incoming-shell sound, think 9 in 1.1 s; returns the sound call's EAX.
void Artillery_Incoming(X86Context& c) {
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, 0x0u);
    Push(c, 0xFFFFFFFFu);
    c.eax = c.eax + 0x44Cu;
    Push(c, 0x0u);
    Push(c, 0x83B140u);
    W32(c.ecx + 0x328u, c.eax);
    W32(c.ecx + 0x32Cu, 0x9u);
    CallAt(c, 0x002A6990, 0x002679AE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Artillery_Fire (002679C0): think 0xb after the weapon's fire delay (+0x754) and the "MP_Artillery_Fire" sound.
void Artillery_Fire(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = uint32_t(R8(c.ecx + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.eax * 4);
    c.edx = R32(c.eax + 0x754u);
    c.eax = R32(0x98540Cu);
    Push(c, 0x0u);
    Push(c, 0xFFFFFFFFu);
    c.edx = c.edx + c.eax;
    Push(c, 0x0u);
    Push(c, 0x83B150u);
    W32(c.ecx + 0x328u, c.edx);
    W32(c.ecx + 0x32Cu, 0xBu);
    CallAt(c, 0x002A6990, 0x002679FE);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Think_DropNamedItem (00267A10): drops the item named by +0x3b8 in place (vtos of the origin when that fails).
void Think_DropNamedItem(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x3B8u);
    if (c.eax != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_00267A27;
    }
    c.esi = 0u;
loc_00267A27:
    CallAt(c, 0x002B6A70, 0x00267A2C);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = 0u;
    c.esi = c.edi;
    CallAt(c, 0x00264F60, 0x00267A38);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) {
        c.eax = c.edi + 0x140u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Jump(c, 0x002B78B0);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002581A0) { decomp::Use_Func_Rotate(ctx); }
DECOMP_FUNC(002581F0) { decomp::Use_Static(ctx); }
DECOMP_FUNC(002589E0) { decomp::Use_DropNamedItem(ctx); }
DECOMP_FUNC(00258BA0) { decomp::Use_ToggleLink(ctx); }
DECOMP_FUNC(00259000) { decomp::SelectSpawnPoint(ctx); }
DECOMP_FUNC(00259180) { decomp::BoxEntity_SetSolidity(ctx); }
DECOMP_FUNC(0025B520) { decomp::Use_Item(ctx); }
DECOMP_FUNC(0025D1E0) { decomp::Turret_TryAimAtTarget(ctx); }
DECOMP_FUNC(002655B0) { decomp::ClientDisconnect(ctx); }
DECOMP_FUNC(00266D50) { decomp::Think_MatchTeam(ctx); }
DECOMP_FUNC(00266FC0) { decomp::Think_MatchTeam2To3(ctx); }
DECOMP_FUNC(00266FE0) { decomp::Think_MatchTeam3To2(ctx); }
DECOMP_FUNC(00267980) { decomp::Artillery_Incoming(ctx); }
DECOMP_FUNC(002679C0) { decomp::Artillery_Fire(ctx); }
DECOMP_FUNC(00267A10) { decomp::Think_DropNamedItem(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Think_SpawnNewDoorTriggerRotate (0026B920): the trigger with contents 0x1c0000; doors spawned open (+0x2a0 bit
// 1) turn.
static void Think_SpawnNewDoorTriggerRotate(X86Context& c) {
    Push(c, c.ebx);  // 0026B920 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0026B921 mov ebx, [esp+0x08]
    CallAt(c, 0x00266D70, 0x0026B92A);  // 0026B925 call 0x00266D70
    W32(c.eax + 0x134u, 0x1C0000u);  // 0026B92A mov dword ptr [eax+0x134], 0x1C0000
    if ((uint32_t(R8(c.ebx + 0x2A0u)) & 0x1u) != 0) {  // 0026B93B jz 0x0026B942
        CallAt(c, 0x00262040, 0x0026B942);  // 0026B93D call 0x00262040
    }
    c.ebx = Pop(c);  // 0026B942 pop ebx
    return Ret(c);  // 0026B943 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026B920) { decomp::exact::Think_SpawnNewDoorTriggerRotate(ctx); }
namespace decomp::exact {
// Think_SpawnNewDoorTrigger_Entry (0026B950): think wrapper (EBX = the entity) of Think_SpawnNewDoorTrigger.
static void Think_SpawnNewDoorTrigger_Entry(X86Context& c) {
    Push(c, c.ebx);  // 0026B950 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0026B951 mov ebx, [esp+0x08]
    CallAt(c, 0x00266D70, 0x0026B95A);  // 0026B955 call 0x00266D70
    c.ebx = Pop(c);  // 0026B95A pop ebx
    return Ret(c);  // 0026B95B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026B950) { decomp::exact::Think_SpawnNewDoorTrigger_Entry(ctx); }
namespace decomp::exact {
// Touch_Item_Auto (0026D440): Touch_Item re-armed on every touch (not for clients with +0x630).
static void Touch_Item_Auto(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0xCu);  // 0026D440 mov edx, [esp+0x0C]
    ua = c.edx;
    c.ecx = R32(c.esp + 0x8u);  // 0026D446 mov ecx, [esp+0x08]
    if (ua == 0) goto loc_0026D462;  // 0026D44A jz 0x0026D462
    c.eax = R32(c.ecx + 0x23Cu);  // 0026D44C mov eax, [ecx+0x23C]
    if (c.eax == 0) goto loc_0026D462;  // 0026D454 jz 0x0026D462
    Push(c, c.esi);  // 0026D456 push esi
    c.esi = R32(c.eax + 0x630u);  // 0026D457 mov esi, [eax+0x630]
    ua = c.esi;
    c.esi = Pop(c);  // 0026D45F pop esi
    if (ua != 0) goto loc_0026D47E;  // 0026D460 jnz 0x0026D47E
loc_0026D462:
    c.eax = R32(c.esp + 0x4u);  // 0026D462 mov eax, [esp+0x04]
    W8(c.eax + 0x297u, uint8_t(0x1u));  // 0026D466 mov byte ptr [eax+0x297], 0x01
    W32(c.esp + 0xCu, c.edx);  // 0026D46D mov [esp+0x0C], edx
    W32(c.esp + 0x8u, c.ecx);  // 0026D471 mov [esp+0x08], ecx
    W32(c.esp + 0x4u, c.eax);  // 0026D475 mov [esp+0x04], eax
    return Jump(c, 0x0026D0D0);  // 0026D479 jmp 0x0026D0D0
loc_0026D47E:
    return Ret(c);  // 0026D47E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026D440) { decomp::exact::Touch_Item_Auto(ctx); }

// ---- from bg_pmove.cpp ----
// Player movement (Pmove), shared by the game and the client's prediction: pm at 0x0092eff4 (+0 the player state,
// +4 the user command: +8 its buttons, +0xa its weapon), pml at 0x0095ff80 (the move's locals: +0x2c/+0x30 the
// ground flags, +0x40 the ground trace, whose +0x24 holds the surface flags), the current weapon def at 0x00960020.
// The view height and stance, the surface events of steps, jumps and landings, the weapon state's legs animations,
// the jump and the move flags set each frame.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kPm = 0x0092EFF4;            // pm: +0 the player state, +8 the buttons, +0xa the weapon
constexpr uint32_t kWeaponDefs = 0x0095F4D8;    // bg_weaponDefs: the weapon defs' pointers

uint32_t Pm() { return title_global<uint32_t>(kPm); }
}  // namespace
uint32_t PM_ViewHeightLerpTime(uint32_t ps, int32_t height, uint32_t fast);

// the footstep scale's stance test, which comes out 1 whatever the stance (the game compares and drops the result)
uint32_t PM_FootstepStanceScale() { return 1; }

// how far the view is through its change of height (ps +0xb0 the start time, +0xb4 the height it heads for, +0xb8
// fast), by the command's time, 0 to 1 (by PM_ViewHeightLerpTime); 0 with no change under way, and for a and b (-1
// for any) that do not match the change as the branches below test it; whole: the answer fills all of xmm0
float PM_ViewHeightLerpFrac(int32_t a, int32_t b, bool* whole) {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const int32_t start = at<int32_t>(ps, 0xB0);
    *whole = true;
    if (start == 0) return 0.0f;
    if (a != -1 && b != -1) {
        if (b != at<int32_t>(ps, 0xB4)) return 0.0f;
        if (b == at<int32_t>(ps, 0x424)) {
            bool lerp = a == at<int32_t>(ps, 0x420) && at<uint32_t>(ps, 0xB8) == 0;
            if (!lerp) {
                if (a != at<int32_t>(ps, 0x428)) return 0.0f;
                if (at<uint32_t>(ps, 0xB8) == 0) return 0.0f;
            }
        }
    }
    const int32_t time = int32_t(PM_ViewHeightLerpTime(ps, at<int32_t>(ps, 0xB4), at<uint32_t>(ps, 0xB8)));
    const float frac = float(Wrap(at<uint32_t>(pm, 0x04) - uint32_t(start))) / float(time);
    if (0.0f > frac) return 0.0f;
    if (frac > g(0x0083EB20)) return g(0x0083EB20);
    *whole = false;
    return frac;
}
bool Owns(uint32_t ps, uint32_t weapon);

// a weapon taken from the player (BG_RemoveWeaponFromSlot): 0 when not owned; else its slot (BG_GetWeaponSlot) given
// the first owned weapon with no slot of its own when its def has +0xa0, else emptied; the weapon and its chain of
// alternates (+0x718) no longer owned; 1
uint32_t BG_RemoveWeaponFromSlot(uint32_t weapon, uint32_t ps) {
    const uint32_t bit = 1u << (weapon & 0x1F);
    const uint32_t word = uint32_t(int32_t(weapon) >> 5);
    if (!(at<uint32_t>(ps, 0x3F0 + word * 4) & bit)) return 0;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    const uint32_t slot = CallRegs(0x002B5400, {{&X86Context::edi, ps}}, {weapon, 1});
    if (slot) {
        uint32_t fill = 0;
        if (at<uint32_t>(def, 0xA0)) {
            for (int32_t w = 1; w <= title_global<int32_t>(0x0095F4D4); w++) {
                if (Owns(ps, uint32_t(w)) && CallRegs(0x002B5400, {{&X86Context::edi, ps}}, {uint32_t(w), 1}) == 0) {
                    fill = uint32_t(w);
                    break;
                }
            }
        }
        at<uint8_t>(ps, 0x3F8 + slot) = uint8_t(fill);
    }
    at<uint32_t>(ps, 0x3F0 + word * 4) = at<uint32_t>(ps, 0x3F0 + word * 4) & ~bit;
    uint32_t alt = at<uint32_t>(def, 0x718);
    while (alt) {
        const uint32_t a = ps + 0x3F0 + uint32_t(int32_t(alt) >> 5) * 4;
        const uint32_t abit = 1u << (alt & 0x1F);
        if (!(at<uint32_t>(a, 0) & abit)) break;
        at<uint32_t>(a, 0) = at<uint32_t>(a, 0) & ~abit;
        alt = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), alt * 4), 0x718);
    }
    return 1;
}
}  // namespace

DECOMP_FUNC(002B5EA0) {
    ctx.eax = decomp::PM_FootstepStanceScale();
    decomp::ReturnCdecl(ctx);
}

// a in eax, b in ecx; the fraction in xmm0
DECOMP_FUNC(002B5ED0) {
    bool whole = false;
    const float frac = decomp::PM_ViewHeightLerpFrac(int32_t(ctx.eax), int32_t(ctx.ecx), &whole);
    if (whole) ctx.xmm[0] = {};
    ctx.xmm[0].f[0] = frac;
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in ecx; 1 when it was owned
DECOMP_FUNC(002B5530) {
    ctx.eax = decomp::BG_RemoveWeaponFromSlot(ctx.eax, ctx.ecx);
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

}  // namespace
}  // namespace

namespace decomp::exact {
// Turret_FireForUser (002712A0): (turret in EAX, user in ESI): the turret fires for its user.
static void Turret_FireForUser(X86Context& c) {
    if (c.esi == 0) goto loc_002712D3;  // 002712A2 jz 0x002712D3
    c.ecx = R32(c.esi + 0x23Cu);  // 002712A4 mov ecx, [esi+0x23C]
    if (c.ecx == 0) goto loc_002712D3;  // 002712AC jz 0x002712D3
    c.ecx = R32(c.eax + 0x358u);  // 002712AE mov ecx, [eax+0x358]
    Push(c, 0x0u);  // 002712B4 push 0x00
    Push(c, c.ecx);  // 002712B6 push ecx
    Push(c, c.eax);  // 002712B7 push eax
    c.eax = c.esi;  // 002712B8 mov eax, esi
    CallAt(c, 0x00270C10, 0x002712BF);  // 002712BA call 0x00270C10
    c.edx = R32(c.esi + 0x23Cu);  // 002712BF mov edx, [esi+0x23C]
    W32(c.edx + 0x464u, 0x2u);  // 002712C5 mov dword ptr [edx+0x464], 0x02
    c.esp = c.esp + 0xCu;  // 002712CF add esp, 0x0C
    return Ret(c);  // 002712D2 ret
loc_002712D3:
    c.ecx = R32(c.eax + 0x24Cu);  // 002712D3 mov ecx, [eax+0x24C]
    c.edx = 0u;  // 002712D9 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2u)));  // 002712DB mov dl, byte ptr [ecx+0x02]
    c.ecx = R32(c.eax + 0x358u);  // 002712DE mov ecx, [eax+0x358]
    c.edx = c.edx >> 6u;  // 002712E4 shr edx, 0x06
    c.edx = c.edx & 0x1u;  // 002712E7 and edx, 0x01
    Push(c, c.edx);  // 002712EA push edx
    Push(c, c.ecx);  // 002712EB push ecx
    Push(c, c.eax);  // 002712EC push eax
    c.eax = c.esi;  // 002712ED mov eax, esi
    CallAt(c, 0x00270C10, 0x002712F4);  // 002712EF call 0x00270C10
    c.esp = c.esp + 0xCu;  // 002712F4 add esp, 0x0C
    return Ret(c);  // 002712F7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002712A0) { decomp::exact::Turret_FireForUser(ctx); }
namespace decomp::exact {
// Turret_FireForUserOrDriver (00271B20): (turret in EAX, user in ECX): Turret_FireForUser for the user, else the
// turret's driver.
static void Turret_FireForUserOrDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00271B20 push esi
    c.esi = c.ecx;  // 00271B21 mov esi, ecx
    if (c.esi != 0) goto loc_00271B54;  // 00271B25 jnz 0x00271B54
    c.edx = R32(c.eax + 0x1A0u);  // 00271B27 mov edx, [eax+0x1A0]
    c.ecx = c.edx;  // 00271B2D mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00271B2F and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00271B54;  // 00271B3B jnl 0x00271B54
    Push(c, c.edi);  // 00271B3D push edi
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);  // 00271B3E mov edi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 00271B45 shr edx, 0x0C
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 00271B4A pop edi
    if (ua != ub) goto loc_00271B54;  // 00271B4B jnz 0x00271B54
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 00271B4D mov esi, [ecx*8+0x97A968]
loc_00271B54:
    CallAt(c, 0x002712A0, 0x00271B59);  // 00271B54 call 0x002712A0
    c.esi = Pop(c);  // 00271B59 pop esi
    return Ret(c);  // 00271B5A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00271B20) { decomp::exact::Turret_FireForUserOrDriver(ctx); }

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

// AnimEntry_Copy: an entry copied from eax to ebx: header words and vectors, then its two 0x40-byte notetrack entries (0x27e60); ebx returned
void AnimEntry_Copy(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ecx);  // 00027DC0 push ecx
    Push(c, c.ebp);  // 00027DC1 push ebp
    Push(c, c.esi);  // 00027DC2 push esi
    Push(c, c.edi);  // 00027DC3 push edi
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 00027DC4 mov cx, [eax]
    W16(c.ebx, uint16_t((c.ecx & 0xFFFF)));  // 00027DC7 mov [ebx], cx
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 00027DCA mov dx, [eax+0x02]
    W16(c.ebx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 00027DCE mov [ebx+0x02], dx
    c.ecx = R32(c.eax + 0x4u);  // 00027DD2 mov ecx, [eax+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00027DD5 mov [ebx+0x04], ecx
    c.edx = R32(c.eax + 0x8u);  // 00027DD8 mov edx, [eax+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 00027DDB mov [ebx+0x08], edx
    c.ecx = R32(c.eax + 0xCu);  // 00027DDE mov ecx, [eax+0x0C]
    W32(c.ebx + 0xCu, c.ecx);  // 00027DE1 mov [ebx+0x0C], ecx
    c.edx = R32(c.eax + 0x10u);  // 00027DE4 mov edx, [eax+0x10]
    W32(c.ebx + 0x10u, c.edx);  // 00027DE7 mov [ebx+0x10], edx
    c.ecx = c.eax + 0x14u;  // 00027DEA lea ecx, [eax+0x14]
    c.esi = R32(c.ecx);  // 00027DED mov esi, [ecx]
    c.edx = c.ebx + 0x14u;  // 00027DEF lea edx, [ebx+0x14]
    W32(c.edx, c.esi);  // 00027DF2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00027DF4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00027DF7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00027DFA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00027DFD mov [edx+0x08], ecx
    c.edx = c.eax + 0x20u;  // 00027E00 lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 00027E03 mov esi, [edx]
    c.ecx = c.ebx + 0x20u;  // 00027E05 lea ecx, [ebx+0x20]
    W32(c.ecx, c.esi);  // 00027E08 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 00027E0A mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 00027E0D mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 00027E10 mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00027E13 mov [ecx+0x08], edx
    c.ecx = c.eax + 0x2Cu;  // 00027E16 lea ecx, [eax+0x2C]
    c.esi = R32(c.ecx);  // 00027E19 mov esi, [ecx]
    c.edx = c.ebx + 0x2Cu;  // 00027E1B lea edx, [ebx+0x2C]
    W32(c.edx, c.esi);  // 00027E1E mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00027E20 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00027E23 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00027E26 mov ecx, [ecx+0x08]
    c.esi = c.ebx + 0x38u;  // 00027E29 lea esi, [ebx+0x38]
    c.ebp = c.eax + 0x38u;  // 00027E2C lea ebp, [eax+0x38]
    W32(c.edx + 0x8u, c.ecx);  // 00027E2F mov [edx+0x08], ecx
    flags_a = c.ebp; c.ebp = c.ebp - c.esi;  // 00027E32 sub ebp, esi
    W32(c.esp + 0xCu, 0x2u);  // 00027E34 mov dword ptr [esp+0x0C], 0x02
    // lea esp, [esp]: no change
    do {
        c.edi = c.esi + c.ebp * 1;  // 00027E40 lea edi, [esi+ebp*1]
        CallAt(c, 0x00027E60, 0x00027E48);  // 00027E43 call 0x00027E60
        c.eax = R32(c.esp + 0xCu);  // 00027E48 mov eax, [esp+0x0C]
        c.esi = c.esi + 0x40u;  // 00027E4C add esi, 0x40
        c.eax = c.eax - 1u; flags_a = c.eax;  // 00027E4F dec eax
        W32(c.esp + 0xCu, c.eax);  // 00027E50 mov [esp+0x0C], eax
    } while (flags_a != 0);  // 00027E54 jnz 0x00027E40
    c.edi = Pop(c);  // 00027E56 pop edi
    c.esi = Pop(c);  // 00027E57 pop esi
    c.eax = c.ebx;  // 00027E58 mov eax, ebx
    c.ebp = Pop(c);  // 00027E5A pop ebp
    c.ecx = Pop(c);  // 00027E5B pop ecx
    return Ret(c);  // 00027E5C ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00027DC0) { AnimEntry_Copy(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Turret_SetIdle (eax turret entity): its turret info (+0x24c) flags 0x48 cleared and +0xc zeroed; when it had a
// user (+1), 0x2b75c0 with 0x97a860 and the user flag cleared
static void Turret_SetIdle(X86Context& c) {
    Push(c, c.esi);  // 0024FD90 push esi
    c.esi = c.eax;  // 0024FD91 mov esi, eax
    c.eax = R32(c.esi + 0x24Cu);  // 0024FD93 mov eax, [esi+0x24C]
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xB7u));  // 0024FD99 and byte ptr [eax+0x02], 0xB7
    W32(c.eax + 0xCu, 0x0u);  // 0024FD9D mov dword ptr [eax+0x0C], 0x00
    Push(c, c.edi);  // 0024FDA4 push edi
    c.edi = R32(c.esi + 0x24Cu);  // 0024FDA5 mov edi, [esi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0024FDAB mov al, byte ptr [edi+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0024FDB0 jz 0x0024FDBD
        c.eax = R32(0x97A860u);  // 0024FDB2 mov eax, [0x0097A860]
        Push(c, c.eax);  // 0024FDB7 push eax
        CallAt(c, 0x002B75C0, 0x0024FDBD);  // 0024FDB8 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t(0x0u));  // 0024FDBD mov byte ptr [edi+0x01], 0x00
    c.edi = Pop(c);  // 0024FDC1 pop edi
    c.esi = Pop(c);  // 0024FDC2 pop esi
    return Ret(c);  // 0024FDC3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024FD90) { decomp::exact::Turret_SetIdle(ctx); }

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

// SelectInitialSpawnPoint (0025B6B0): the first spawn point that would not telefrag, else any (in: EAX)
void SelectInitialSpawnPoint(X86Context& c) {
    c.edx = R32(0x97D36Cu);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97A700u);
    c.ebx = c.eax;
    c.esi = 0u;
    c.edx = c.edx * 4 + 0x97D370u;
    c.eax = 0x97D370u;
loc_0025B6D4:
    if (c.eax == c.edx) goto loc_0025B709;
loc_0025B6D8:
    c.ecx = R32(c.eax);
    if (c.ecx == 0) goto loc_0025B6EC;
    c.ecx = R32(c.ecx + 0x260u);
    if (c.ecx == 0) goto loc_0025B6EC;
    if (c.ecx == c.edi) goto loc_0025B6F5;
loc_0025B6EC:
    c.eax = c.eax + 0x4u;
    if (c.eax != c.edx) goto loc_0025B6D8;
    goto loc_0025B709;
loc_0025B6F5:
    if (c.eax == c.edx) goto loc_0025B709;
    c.esi = R32(c.eax);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));
    c.eax = c.eax + 0x4u;
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0025B6D4;
loc_0025B709:
    if (c.esi == 0) goto loc_0025B762;
    c.edi = c.esi + 0x140u;
    c.edx = c.edi;
    CallAt(c, 0x00253A10, 0x0025B71A);
    if ((c.eax & 0xFF) != 0) goto loc_0025B762;
    c.eax = R32(c.edi);
    W32(c.ebx, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.ebx + 0x4u, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEF8u);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    c.edx = R32(c.esi + 0x150u);
    W32(c.ebp, c.edx);
    c.eax = R32(c.esi + 0x154u);
    W32(c.ebp + 0x4u, c.eax);
    c.ecx = R32(c.esi + 0x158u);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    W32(c.ebp + 0x8u, c.ecx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0025B762:
    Push(c, c.ebx);
    c.ebx = c.ebp;
    c.eax = 0x82EEC0u;
    CallAt(c, 0x00259000, 0x0025B76F);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Vehicle_UpdateWheelBones (0025B8A0): the vehicle's wheel bones turned (in: ECX)
void Vehicle_UpdateWheelBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    c.xmm[0] = X86Xmm{};
    c.eax = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = uint32_t(R16(c.ecx + 0x20u)); ub = 0x1u;
    Push(c, c.ebp);
    c.ebp = R32(c.eax + 0x248u);
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);
    Push(c, c.esi);
    c.esi = 0u;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.ebx = c.ebx + c.ebx * 1 + 0x4u;
    if (int32_t(c.ebx) <= 0) goto loc_0025B93E;
    Push(c, c.edi);
    c.edi = c.ebp + 0x2DCu;
loc_0025B8E0:
    c.eax = R32(c.edi);
    if (int32_t(c.eax) <= 0) goto loc_0025B935;
    LoadSS(c, 1, R32(c.ebp + 0x270u));
    ua = c.esi; ub = R32(0x95F658u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ebp + 0x1C4u));
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    if (ua == ub) goto loc_0025B918;
    if (c.esi == R32(0x8D9D58u)) goto loc_0025B918;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
loc_0025B918:
    c.ecx = R32(c.esp + 0x2Cu);
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    c.eax = c.esp + 0x28u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002DE420, 0x0025B92F);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025B935:
    c.esi = c.esi + 1u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0025B8E0;
    c.edi = Pop(c);
loc_0025B93E:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Door_UpdatePaths (0025DFC0): the paths through a door connected or cut by its state (in: EAX)
void Door_UpdatePaths(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x2A4u);
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) goto loc_0025DFE6;
    c.ecx = uint32_t(R8(c.eax + 0x298u));
    ua = c.ecx; ub = 0x7u;
    c.ecx = c.ecx - 0x7u;
    if (ua == ub) goto loc_0025DFE7;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0025DFF1;
loc_0025DFDA:
    Push(c, c.eax);
    c.eax = R32(0x95F4F4u);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x0025DFE6);
loc_0025DFE6:
    return Ret(c);
loc_0025DFE7:
    c.ecx = R32(c.eax + 0x3B4u);
    if (c.ecx != 0) goto loc_0025DFDA;
loc_0025DFF1:
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    CallAt(c, 0x002C5EF0, 0x0025DFFD);
    c.esi = Pop(c);
    return Ret(c);
}

// Touch_DoorTrigger (00271210): a door trigger touched: the door team used
void Touch_DoorTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);
    c.ecx = R32(c.edx + 0x2B0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00271243;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00271243;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax != 0) goto loc_00271266;
loc_00271243:
    W32(c.edx + 0x338u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x64u;
    W32(c.edx + 0x328u, c.eax);
    W32(c.edx + 0x32Cu, 0xCu);
loc_00271265:
    return Ret(c);
loc_00271266:
    c.ecx = R32(c.eax + 0x3B4u);
    if (c.ecx != 0) goto loc_00271265;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x298u)));
    if ((c.ecx & 0xFF) == 0) goto loc_00271284;
    if ((c.ecx & 0xFF) == 0x7u) goto loc_00271284;
    if ((c.ecx & 0xFF) != 0xAu) goto loc_00271265;
loc_00271284:
    c.ecx = R32(c.esp + 0x8u);
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x8u, c.edx);
    W32(c.esp + 0x4u, c.eax);
    return Jump(c, 0x00270990);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0025B6B0) { decomp::SelectInitialSpawnPoint(ctx); }
DECOMP_FUNC(0025B8A0) { decomp::Vehicle_UpdateWheelBones(ctx); }
DECOMP_FUNC(0025DFC0) { decomp::Door_UpdatePaths(ctx); }
namespace decomp::exact {
// SP_script_vehicle (00269D80): spawn of script_vehicle: its def, physics state, origin and angles
static void SP_script_vehicle(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x98F208u)) & 0x1u) == 0) {  // 00269D87 jnz 0x00269DA7
        c.eax = R32(0x98F208u);  // 00269D89 mov eax, [0x0098F208]
        c.eax = c.eax | 0x1u;  // 00269D8E or eax, 0x01
        c.edx = 0x839F30u;  // 00269D91 mov edx, 0x839F30
        W32(0x98F208u, c.eax);  // 00269D96 mov [0x0098F208], eax
        CallAt(c, 0x00292FE0, 0x00269DA0);  // 00269D9B call 0x00292FE0
        W32(0x98F204u, c.eax);  // 00269DA0 mov [0x0098F204], eax
        goto loc_00269DAC;  // 00269DA5 jmp 0x00269DAC
    }
    c.eax = R32(0x98F204u);  // 00269DA7 mov eax, [0x0098F204]
loc_00269DAC:
    c.edx = R32(0x985420u);  // 00269DAC mov edx, [0x00985420]
    Push(c, c.esi);  // 00269DB2 push esi
    c.ecx = 0u;  // 00269DB3 xor ecx, ecx
    ua = c.edx;
    Push(c, c.edi);  // 00269DB7 push edi
    if (int32_t(ua) <= 0) goto loc_00269DCE;  // 00269DB8 jle 0x00269DCE
    c.ebx = c.ebx;  // 00269DBA lea ebx, [ebx]
loc_00269DC0:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_00269E27;  // 00269DC7 jz 0x00269E27
    c.ecx = c.ecx + 1u;  // 00269DC9 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00269DC0;  // 00269DCC jl 0x00269DC0
loc_00269DCE:
    c.ecx = 0u;  // 00269DCE xor ecx, ecx
loc_00269DD0:
    c.esi = R32(c.esp + 0xCu);  // 00269DD0 mov esi, [esp+0x0C]
    Push(c, 0x1u);  // 00269DD4 push 0x01
    Push(c, c.ecx);  // 00269DD6 push ecx
    c.eax = c.esi;  // 00269DD7 mov eax, esi
    CallAt(c, 0x00260330, 0x00269DDE);  // 00269DD9 call 0x00260330
    c.eax = R32(c.esi + 0x248u);  // 00269DDE mov eax, [esi+0x248]
    c.edi = c.eax + 0xC0u;  // 00269DE4 lea edi, [eax+0xC0]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 00269DEA movsx eax, word ptr [eax+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 00269DF1 mov ecx, [eax*4+0x950A28]
    c.esp = c.esp + 0x8u;  // 00269DF8 add esp, 0x08
    if (uint32_t(R16(c.ecx + 0x20u)) != 0x2u) goto loc_00269E24;  // 00269E00 jnz 0x00269E24
    c.ecx = c.esi;  // 00269E02 mov ecx, esi
    CallAt(c, 0x0024BEC0, 0x00269E09);  // 00269E04 call 0x0024BEC0
    if ((R32(c.esi + 0x2A4u) & 0x400000u) != 0) goto loc_00269E24;  // 00269E13 jnz 0x00269E24
    c.edx = c.edi + 0x20u;  // 00269E15 lea edx, [edi+0x20]
    Push(c, c.edx);  // 00269E18 push edx
    Push(c, c.edi);  // 00269E19 push edi
    c.eax = c.esi;  // 00269E1A mov eax, esi
    CallAt(c, 0x00255220, 0x00269E21);  // 00269E1C call 0x00255220
    c.esp = c.esp + 0x8u;  // 00269E21 add esp, 0x08
loc_00269E24:
    c.edi = Pop(c);  // 00269E24 pop edi
    c.esi = Pop(c);  // 00269E25 pop esi
    return Ret(c);  // 00269E26 ret
loc_00269E27:
    c.ecx = R32(c.ecx * 8 + 0x985428u);  // 00269E27 mov ecx, [ecx*8+0x985428]
    goto loc_00269DD0;  // 00269E2E jmp 0x00269DD0
}
}  // namespace decomp::exact
DECOMP_FUNC(00269D80) { decomp::exact::SP_script_vehicle(ctx); }
DECOMP_FUNC(00271210) { decomp::Touch_DoorTrigger(ctx); }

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

// Vehicle_InitRecord (0025A600): a vehicle's recorded path set up (in: ECX, EAX)
void Vehicle_InitRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = c.ecx;
    CallAt(c, 0x002492F0, 0x0025A613);
    c.ecx = c.esi;
    CallAt(c, 0x0024BFD0, 0x0025A61A);
    c.eax = R32(c.esi + 0x224u);
    LoadSS(c, 0, R32(0x83EB34u));
    LoadSS(c, 1, R32(0x83EF10u));
    c.ebx = 0u;
    W32(c.edi + 0x170u, c.eax);
    SetLow16(c.eax, uint32_t(R16(c.ebp + 0x8u)));
    W16(c.edi + 0x178u, uint16_t((c.eax & 0xFFFF)));
    c.eax = 0xFFFFFFFFu;
    W32(c.edi + 0x17Cu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W16(c.edi + 0x17Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x180u, c.ebx);
    W32(c.edi + 0x188u, c.ebx);
    W32(c.edi + 0x18Cu, c.ebx);
    W32(c.edi + 0x190u, c.ebx);
    W32(c.edi + 0x194u, c.ebx);
    W32(c.edi + 0x1A8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ACu, c.ebx);
    W32(c.edi + 0x1B0u, c.ebx);
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1C0u, c.xmm[1].u[0]);
    W32(c.edi + 0x1C8u, c.ebx);
    W32(c.edi + 0x1CCu, c.ebx);
    W32(c.edi + 0x1D0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1D4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1D8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1DCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1E0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1E4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1E8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ECu, c.xmm[0].u[0]);
    W32(c.edi + 0x1F0u, c.xmm[0].u[0]);
    W32(c.edi + 0x1F4u, c.xmm[0].u[0]);
    W32(c.edi + 0x1F8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1FCu, c.xmm[0].u[0]);
    W32(c.edi + 0x204u, c.ebx);
    W32(c.edi + 0x208u, c.ebx);
    c.ecx = c.esi + 0x150u;
    Push(c, c.ecx);
    c.edx = c.esi + 0x140u;
    W32(c.edi + 0x21Cu, c.eax);
    W32(c.edi + 0x220u, c.eax);
    W32(c.edi + 0x224u, c.eax);
    W32(c.edi + 0x228u, c.eax);
    W32(c.edi + 0x20Cu, c.eax);
    W32(c.edi + 0x210u, c.eax);
    W32(c.edi + 0x214u, c.eax);
    W32(c.edi + 0x218u, c.eax);
    W32(c.edi + 0x234u, c.eax);
    Push(c, c.edx);
    c.eax = c.esi;
    W32(c.edi + 0x23Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x240u, c.xmm[0].u[0]);
    W32(c.edi + 0x2F4u, c.ebx);
    W32(c.edi + 0x2FCu, c.ebx);
    W8(c.edi + 0x238u, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x300u, c.ebx);
    CallAt(c, 0x00255220, 0x0025A79F);
    c.esi = R32(c.esi + 0x22Cu);
    c.esp = c.esp + 0x8u;
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0xCu, c.esi);
    if (ua == ub) goto loc_0025A808;
    if (R32(c.esi + 0x20u) == c.ebx) goto loc_0025A808;
    SetLow8(c.ecx, uint32_t(R8(0x98E904u)));
    c.eax = 0x1u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E904u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83A444u;
        W32(0x98E904u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0025A7DC);
        W32(0x98E900u, c.eax);
    }
    c.esi = R32(0x98E900u);
    c.eax = R32(c.esp + 0xCu);
    CallAt(c, 0x0023AEA0, 0x0025A7F0);
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0025A808;
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.ecx + 0x20u);
    c.eax = c.eax << 6u;
    c.eax = R32(c.eax + c.edx * 1 + 0x68u);
    W32(c.edi + 0x1C0u, c.eax);
loc_0025A808:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// SP_func_bobbing (0025AD50): spawn of func_bobbing: its height, speed and phase (in: ECX)
void SP_func_bobbing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(0x98E934u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833A44u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AD72);
        W32(0x98E930u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B058u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AD8F);
        W32(0x98E92Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83B050u;
        W32(0x98E934u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025ADAC);
        W32(0x98E928u, c.eax);
    }
    c.esi = R32(c.esp + 0x14u);
    c.edx = R32(0x98E930u);
    c.ebx = c.esi + 0x2FCu;
    Push(c, c.ebx);
    Push(c, 0x40800000u);
    CallAt(c, 0x00249DA0, 0x0025ADCC);
    c.edx = R32(0x98E92Cu);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    Push(c, 0x42000000u);
    CallAt(c, 0x00249DA0, 0x0025ADE1);
    SetLow8(c.ecx, uint32_t(R8(0x98E934u)));
    c.eax = 0x8u;
    c.esp = c.esp + 0x10u;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98E934u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x83B060u;
        W32(0x98E934u, c.ecx);
        CallAt(c, 0x00292FE0, 0x0025AE0B);
        W32(0x98E924u, c.eax);
    }
    c.edx = R32(0x98E924u);
    c.edi = c.esi + 0x358u;
    Push(c, 0x2u);
    CallAt(c, 0x00249D40, 0x0025AE23);
    c.edx = R32(0x98E928u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x0025AE35);
    c.esp = c.esp + 0xCu;
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AE3F);
    CallAt(c, 0x002583F0, 0x0025AE44);
    c.edx = R32(c.esi + 0x140u);
    LoadSS(c, 0, R32(c.ebx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
    W32(c.esi + 0x20u, c.edx);
    c.eax = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.eax);
    c.ecx = R32(c.esi + 0x148u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    W32(c.esi + 0x1Cu, c.eax);
    c.eax = R32(c.esi + 0x2A0u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x28u, c.ecx);
    W32(c.esi + 0x18u, c.edx);
    W32(c.esi + 0x14u, 0x4u);
    if ((ua & ub) != 0) {
        c.edi = Pop(c);
        W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {
        c.edi = Pop(c);
        W32(c.esi + 0x30u, c.xmm[0].u[0]);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.edi = Pop(c);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vehicle_EnterPlayer (0025BB60): the player enters a vehicle (in: EDI, EAX)
void Vehicle_EnterPlayer(X86Context& c) {
    c.esp = c.esp - 0x90u;
    Push(c, c.ebx);
    c.ebx = R32(c.edi + 0x23Cu);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebp = R32(c.esi + 0x248u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x178u)))));
    c.ecx = R32(c.eax * 4 + 0x950A28u);
    c.eax = R32(c.ebp + 0x2B0u);
    c.edx = c.esp + 0x5Cu;
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    W32(c.esp + 0x18u, c.ecx);
    CallAt(c, 0x002E3780, 0x0025BB9B);
    c.edx = R32(c.ebp + 0x2C4u);
    c.ecx = c.esp + 0x28u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.esi);
    CallAt(c, 0x002E3780, 0x0025BBAD);
    c.eax = c.esp + 0x28u;
    c.ecx = c.esp + 0x34u;
    CallAt(c, 0x002A26A0, 0x0025BBBA);
    c.xmm[0] = X86Xmm{};
    c.ecx = c.esp + 0xA4u;
    c.eax = c.edi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    CallAt(c, 0x0024EEC0, 0x0025BBD1);
    c.eax = c.esp + 0x28u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x0025BBDC);
    Push(c, 0x82EEC0u);
    Push(c, 0x82EEC0u);
    Push(c, c.esi);
    SetLow8(c.eax, 0u);
    c.ecx = 0x838A54u;
    CallAt(c, 0x002E44B0, 0x0025BBF3);
    c.esp = c.esp + 0x24u;
    if (c.eax == 0) {
        Push(c, 0x83A064u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x0025BC06);
        c.esp = c.esp + 0x8u;
    }
    c.eax = R32(c.edi + 0x224u);
    c.ecx = R32(c.ebp + 0x1CCu);
    if (c.ecx == c.eax) {
        c.eax = 0u;
        W32(c.ebp + 0x1C8u, c.eax);
        W32(c.ebp + 0x1CCu, c.eax);
    }
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x3Cu);
    if (c.eax == 0) {
        W8(c.esi + 0x297u, uint8_t(0x2u));
        c.ecx = 0x1u;
        goto loc_0025BC50;
    }
    c.eax = R32(c.esi + 0x10u);
    c.eax = c.eax | 0x400u;
    c.ecx = 0x2u;
    W32(c.esi + 0x10u, c.eax);
loc_0025BC50:
    c.edx = R32(c.esi + 0x10u);
    c.eax = R32(c.esi + 0x224u);
    c.edx = c.edx | 0x100000u;
    W32(c.esi + 0x10u, c.edx);
    c.edx = R32(0x95F534u);
    W32(c.edi + 0x1A0u, c.eax);
    c.eax = R32(c.edi + 0x224u);
    W32(c.esi + 0x1A0u, c.eax);
    W32(c.ebx + 0x4E4u, c.ecx);
    c.ecx = R32(c.ebx + 0xC0u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x20u)))));
    c.ecx = c.ecx & 0xFFBFFFFFu;
    c.ecx = c.ecx | 0x300000u;
    W32(c.ebx + 0x4E8u, c.eax);
    W32(c.ebx + 0xC0u, c.ecx);
    if (c.edi == R32(c.edx + 0x4u)) {
        Push(c, 0x1u);
        Push(c, 0x82E058u);
        Push(c, 0x82C538u);
        W8(0x95F91Fu, uint8_t(0x0u));
        CallAt(c, 0x0029C030, 0x0025BCBF);
        c.esp = c.esp + 0xCu;
    }
    if (uint32_t(R16(c.ebp + 0x20u)) == 0x5u) {
        W32(c.ebx + 0x468u, 0x0u);
        goto loc_0025BCE1;
    }
    c.eax = R32(c.esi + 0x224u);
    W32(c.ebx + 0x468u, c.eax);
loc_0025BCE1:
    c.eax = R32(c.esi + 0x248u);
    W8(c.eax + 0x238u, uint8_t(0x1u));
    c.ecx = R32(0x97A83Cu);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x0025BCFA);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x90u;
    return Ret(c);
}

// turret_controller (0025C6A0): the turret aimed by its user's view
void turret_controller(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebx);
    c.ebx = R32(0x98EBA4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x28u);
    LoadSS(c, 0, R32(c.edi + 0x94u));
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x90u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x839A18u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C6ED);
        W32(0x98EBA0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x839A04u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C70A);
        W32(0x98EB9Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x8399F0u;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C727);
        W32(0x98EB98u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {
        c.ebx = c.ebx | 0x8u;
        c.edx = 0x8399DCu;
        W32(0x98EBA4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C744);
        W32(0x98EB94u, c.eax);
    }
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025C77B;
    c.esi = R32(0x98EBA0u);
    CallAt(c, 0x0023AEA0, 0x0025C75E);
    if (int32_t(c.eax) < 0) goto loc_0025C77B;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = c.esp + 0x20u;
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C775);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C77B:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025C7AD;
    c.esi = R32(0x98EB9Cu);
    CallAt(c, 0x0023AEA0, 0x0025C790);
    if (int32_t(c.eax) < 0) goto loc_0025C7AD;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C7A7);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C7AD:
    c.eax = R32(c.edi + 0x22Cu);
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x1Cu));
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (ua == 0) goto loc_0025C7F7;
    c.esi = R32(0x98EB98u);
    CallAt(c, 0x0023AEA0, 0x0025C7DA);
    if (int32_t(c.eax) < 0) goto loc_0025C7F7;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C7F1);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x14u;
loc_0025C7F7:
    c.eax = R32(c.edi + 0x22Cu);
    ua = c.eax;
    LoadSS(c, 1, R32(c.esp + 0x18u));
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (ua == 0) goto loc_0025C83E;
    c.esi = R32(0x98EB94u);
    CallAt(c, 0x0023AEA0, 0x0025C824);
    if (int32_t(c.eax) < 0) goto loc_0025C83E;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x82EEC0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C83B);
    c.esp = c.esp + 0x14u;
loc_0025C83E:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Vehicle_UpdateTurretBones (0025C8D0): the vehicle's turret bones turned to its aim (in: EDI)
void Vehicle_UpdateTurretBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x248u);
    c.esp = c.esp - 0x24u;
    Push(c, c.ebp);
    c.ebp = R32(c.edi + 0x22Cu);
    if (c.ebp == 0) goto loc_0025CA54;
    c.ecx = R32(c.ebp + 0x20u);
    if (c.ecx == 0) goto loc_0025CA54;
    ua = c.eax;
    c.xmm[0] = X86Xmm{};
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    if (ua != 0) {
        LoadSS(c, 0, R32(c.eax + 0x250u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x258u));
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x260u));
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x264u));
        c.ecx = c.esp + 0x4u;
        c.eax = c.edi;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        CallAt(c, 0x00249EB0, 0x0025C973);
    }
    Push(c, c.ebx);
    c.ebx = R32(0x98EBC4u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x83A0E0u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C993);
        W32(0x98EBC0u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x838A48u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C9B0);
        W32(0x98EBBCu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x838A28u;
        W32(0x98EBC4u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025C9CD);
        W32(0x98EBB8u, c.eax);
    }
    if (c.ebp == 0) goto loc_0025C9FA;
    c.esi = R32(0x98EBC0u);
    c.eax = c.ebp;
    CallAt(c, 0x0023AEA0, 0x0025C9E3);
    if (int32_t(c.eax) < 0) goto loc_0025C9FA;
    Push(c, 0x1u);
    Push(c, c.eax);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025C9F7);
    c.esp = c.esp + 0x14u;
loc_0025C9FA:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CA26;
    c.esi = R32(0x98EBBCu);
    CallAt(c, 0x0023AEA0, 0x0025CA0F);
    if (int32_t(c.eax) < 0) goto loc_0025CA26;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025CA23);
    c.esp = c.esp + 0x14u;
loc_0025CA26:
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax == 0) goto loc_0025CA52;
    c.esi = R32(0x98EBB8u);
    CallAt(c, 0x0023AEA0, 0x0025CA3B);
    if (int32_t(c.eax) < 0) goto loc_0025CA52;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    Push(c, 0x0u);
    Push(c, c.edi);
    CallAt(c, 0x002DE420, 0x0025CA4F);
    c.esp = c.esp + 0x14u;
loc_0025CA52:
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0025CA54:
    c.ebp = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// fire_grenadeCooked (0025E450): a cooked grenade thrown with its remaining fuse (in: ECX, EAX)
void fire_grenadeCooked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = uint32_t(R8(c.esi + 0x3u));
    c.ebx = R32(c.ecx + c.eax * 4);
    c.eax = R32(c.esi + 0x220u);
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    if (ua == ub) {
        c.edx = R32(0x95F638u);
        c.eax = R32(c.edx + 0x34u);
    }
    CallAt(c, 0x002D7030, 0x0025E49E);
    c.ebp = c.eax;
    c.ecx = c.ebp + 0x25Cu;
    Push(c, 0x984BE8u);
    CallAt(c, 0x0011D600, 0x0025E4B0);
    c.eax = R32(c.ebp + 0x25Cu);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        goto loc_0025E4C1;
    }
    c.edx = 0u;
loc_0025E4C1:
    CallAt(c, 0x00292FE0, 0x0025E4C6);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.ebp + 0x260u, c.eax);
    c.edx = R32(c.ebx + 0x754u);
    c.eax = R32(0x98540Cu);
    W32(c.ebp + 0x32Cu, 0x9u);
    W8(c.ebp, uint8_t(0x3u));
    W32(c.ebp + 0xD4u, 0xA0u);
    c.eax = c.eax - c.edx;
    c.edx = c.eax + c.ecx * 1 + 0xFAu;
    c.ecx = R32(c.ebp + 0x10u);
    W32(c.ebp + 0x328u, c.edx);
    c.xmm[3] = X86Xmm{};
    c.ecx = c.ecx | 0x8000u;
    W32(c.ebp + 0x10u, c.ecx);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3u)));
    W8(c.ebp + 0x3u, uint8_t((c.eax & 0xFF)));
    c.eax = R32(c.esi + 0x224u);
    W32(c.ebp + 0x1A0u, c.eax);
    c.esi = R32(c.esi + 0x224u);
    W32(c.ebp + 0x2B0u, c.esi);
    c.ecx = R32(c.ebx + 0x5B8u);
    W32(c.ebp + 0x358u, c.ecx);
    c.edx = R32(c.ebx + 0x728u);
    W32(c.ebp + 0x35Cu, c.edx);
    c.eax = R32(c.ebx + 0x72Cu);
    W32(c.ebp + 0x360u, c.eax);
    c.ecx = R32(c.ebx + 0x724u);
    W32(c.ebp + 0x364u, c.ecx);
    W32(c.ebp + 0x368u, 0x5u);
    W32(c.ebp + 0x36Cu, 0x6u);
    W32(c.ebp + 0x2A8u, 0x280E091u);
    W32(c.ebp + 0x14u, 0x0u);
    LoadSS(c, 0, R32(c.edi));
    LoadSS(c, 1, R32(c.edi + 0x4u));
    LoadSS(c, 2, R32(c.edi + 0x8u));
    W32(c.ebp + 0x20u, c.xmm[0].u[0]);
    W32(c.ebp + 0x24u, c.xmm[1].u[0]);
    W32(c.ebp + 0x28u, c.xmm[2].u[0]);
    c.xmm[4].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    W32(c.ebp + 0x2Cu, c.xmm[4].u[0]);
    c.xmm[4].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    W32(c.ebp + 0x30u, c.xmm[4].u[0]);
    c.xmm[3].f[0] = float(int32_t(R32(c.ebx + 0x730u)));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EB34u);
    W32(c.ebp + 0x34u, c.xmm[3].u[0]);
    W32(c.ebp + 0x140u, c.xmm[0].u[0]);
    W32(c.ebp + 0x144u, c.xmm[1].u[0]);
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    W32(c.ebp + 0x148u, c.xmm[2].u[0]);
    CallAt(c, 0x002A0850, 0x0025E5FD);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.ebp + 0x150u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.ebp + 0x154u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.ebp + 0x158u, c.xmm[0].u[0]);
    c.edx = R32(c.ebp + 0x150u);
    c.xmm[0] = X86Xmm{};
    W32(c.ebp + 0x44u, c.edx);
    c.eax = R32(c.ebp + 0x154u);
    W32(c.ebp + 0x48u, c.eax);
    c.ecx = R32(c.ebp + 0x158u);
    W32(c.ebp + 0x4Cu, c.ecx);
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);
    W32(c.ebp + 0x54u, c.xmm[0].u[0]);
    W32(c.ebp + 0x50u, c.xmm[0].u[0]);
    c.eax = 0u;
    W32(c.ebp + 0x38u, c.eax);
    W32(c.ebp + 0x3Cu, c.eax);
    W32(c.ebp + 0x40u, c.eax);
    c.edx = R32(c.ebp + 0x150u);
    W32(c.ebp + 0x150u, c.edx);
    c.eax = R32(c.ebp + 0x154u);
    W32(c.ebp + 0x154u, c.eax);
    c.ecx = R32(c.ebp + 0x158u);
    W32(c.ebp + 0x158u, c.ecx);
    c.ebx = R32(c.ebx + 0x738u);
    if (uint32_t(R8(c.ebx)) != 0x0u) {
        c.eax = R32(c.ebp + 0x220u);
        if (c.eax == 0xFFFFFFFFu) {
            c.edx = R32(0x95F638u);
            c.eax = R32(c.edx + 0x34u);
        }
        c.ecx = R32(0x95F6ACu);
        Push(c, c.eax);
        c.eax = c.esp + 0x30u;
        Push(c, c.eax);
        Push(c, c.ecx);
        c.eax = c.ebx;
        CallAt(c, 0x00241F40, 0x0025E6B6);
        c.edx = R32(c.eax);
        W32(c.ebp + 0x258u, c.edx);
    }
    Push(c, c.ebp);
    CallAt(c, 0x002E8BE0, 0x0025E6C4);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebp;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0025A600) { decomp::Vehicle_InitRecord(ctx); }
DECOMP_FUNC(0025AD50) { decomp::SP_func_bobbing(ctx); }
DECOMP_FUNC(0025BB60) { decomp::Vehicle_EnterPlayer(ctx); }
DECOMP_FUNC(0025C6A0) { decomp::turret_controller(ctx); }
DECOMP_FUNC(0025C8D0) { decomp::Vehicle_UpdateTurretBones(ctx); }
DECOMP_FUNC(0025E450) { decomp::fire_grenadeCooked(ctx); }
namespace decomp::exact {
// Vehicle_FreePhysics (0026A230): the vehicle's physics freed (in: ESI)
static void Vehicle_FreePhysics(X86Context& c) {
    c.eax = R32(c.esi + 0x248u);  // 0026A230 mov eax, [esi+0x248]
    Push(c, c.ebx);  // 0026A236 push ebx
    Push(c, c.edi);  // 0026A237 push edi
    c.edi = R32(c.eax + 0x300u);  // 0026A238 mov edi, [eax+0x300]
    c.ebx = 0u;  // 0026A23E xor ebx, ebx
    if (c.edi != c.ebx) {  // 0026A242 jz 0x0026A282
        c.eax = R32(c.edi + 0x34u);  // 0026A244 mov eax, [edi+0x34]
        if (c.eax != c.ebx) {  // 0026A249 jz 0x0026A257
            Push(c, c.eax);  // 0026A24B push eax
            CallAt(c, 0x000B56E0, 0x0026A251);  // 0026A24C call 0x000B56E0
            c.esp = c.esp + 0x4u;  // 0026A251 add esp, 0x04
            W32(c.edi + 0x34u, c.ebx);  // 0026A254 mov [edi+0x34], ebx
        }
        c.eax = R32(c.edi + 0x30u);  // 0026A257 mov eax, [edi+0x30]
        if (c.eax != c.ebx) {  // 0026A25C jz 0x0026A26A
            Push(c, c.eax);  // 0026A25E push eax
            CallAt(c, 0x000B5710, 0x0026A264);  // 0026A25F call 0x000B5710
            c.esp = c.esp + 0x4u;  // 0026A264 add esp, 0x04
            W32(c.edi + 0x30u, c.ebx);  // 0026A267 mov [edi+0x30], ebx
        }
        c.eax = c.edi;  // 0026A26A mov eax, edi
        c.ecx = 0x8FE0D0u;  // 0026A26C mov ecx, 0x8FE0D0
        CallAt(c, 0x0002B300, 0x0026A276);  // 0026A271 call 0x0002B300
        c.ecx = R32(c.esi + 0x248u);  // 0026A276 mov ecx, [esi+0x248]
        W32(c.ecx + 0x300u, c.ebx);  // 0026A27C mov [ecx+0x300], ebx
    }
    W32(c.esi + 0x350u, c.ebx);  // 0026A282 mov [esi+0x350], ebx
    c.eax = 0u;  // 0026A288 xor eax, eax
    c.ebx = c.esi;  // 0026A28A mov ebx, esi
    CallAt(c, 0x00266650, 0x0026A291);  // 0026A28C call 0x00266650
    c.edx = R32(c.esi + 0x248u);  // 0026A291 mov edx, [esi+0x248]
    c.ecx = R32(c.edx + 0x204u);  // 0026A297 mov ecx, [edx+0x204]
    c.ebx = 0u;  // 0026A29D xor ebx, ebx
    if (c.ecx == c.ebx) goto loc_0026A2D2;  // 0026A2A1 jz 0x0026A2D2
    c.eax = c.ecx;  // 0026A2A3 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026A2A5 and eax, 0xFFF
    c.edx = 0u;  // 0026A2AA xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026A2C8;  // 0026A2B1 jnl 0x0026A2C8
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0026A2B3 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026A2BA shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0026A2C8;  // 0026A2BF jnz 0x0026A2C8
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0026A2C1 mov edx, [eax*8+0x97A968]
loc_0026A2C8:
    Push(c, c.ebx);  // 0026A2C8 push ebx
    Push(c, c.edx);  // 0026A2C9 push edx
    CallAt(c, 0x002BE420, 0x0026A2CF);  // 0026A2CA call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0026A2CF add esp, 0x08
loc_0026A2D2:
    c.eax = R32(c.esi + 0x248u);  // 0026A2D2 mov eax, [esi+0x248]
    c.ecx = R32(c.eax + 0x208u);  // 0026A2D8 mov ecx, [eax+0x208]
    if (c.ecx == c.ebx) goto loc_0026A311;  // 0026A2E0 jz 0x0026A311
    c.eax = c.ecx;  // 0026A2E2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026A2E4 and eax, 0xFFF
    c.edx = 0u;  // 0026A2E9 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026A307;  // 0026A2F0 jnl 0x0026A307
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0026A2F2 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026A2F9 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0026A307;  // 0026A2FE jnz 0x0026A307
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0026A300 mov edx, [eax*8+0x97A968]
loc_0026A307:
    Push(c, c.ebx);  // 0026A307 push ebx
    Push(c, c.edx);  // 0026A308 push edx
    CallAt(c, 0x002BE420, 0x0026A30E);  // 0026A309 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0026A30E add esp, 0x08
loc_0026A311:
    c.ecx = R32(c.esi + 0x248u);  // 0026A311 mov ecx, [esi+0x248]
    c.xmm[0] = X86Xmm{};  // 0026A317 xorps xmm0, xmm0
    c.ecx = c.ecx + 0x38u;  // 0026A31A add ecx, 0x38
    W32(c.esi + 0x32Cu, c.ebx);  // 0026A31D mov [esi+0x32C], ebx
    W32(c.esi + 0x340u, c.ebx);  // 0026A323 mov [esi+0x340], ebx
    W32(c.esi + 0x344u, c.ebx);  // 0026A329 mov [esi+0x344], ebx
    W32(c.esi + 0x338u, c.ebx);  // 0026A32F mov [esi+0x338], ebx
    W32(c.esi + 0x33Cu, c.ebx);  // 0026A335 mov [esi+0x33C], ebx
    W32(c.esi + 0x34Cu, c.ebx);  // 0026A33B mov [esi+0x34C], ebx
    W32(c.esi + 0x348u, 0x2u);  // 0026A341 mov dword ptr [esi+0x348], 0x02
    W32(c.esi + 0x328u, c.ebx);  // 0026A34B mov [esi+0x328], ebx
    W32(c.esi + 0x29Cu, c.ebx);  // 0026A351 mov [esi+0x29C], ebx
    W32(c.esi + 0x2FCu, c.xmm[0].u[0]);  // 0026A357 movss [esi+0x2FC], xmm0
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));  // 0026A35F mov byte ptr [esi+0x297], bl
    W32(c.esi + 0x10u, c.ebx);  // 0026A365 mov [esi+0x10], ebx
    W32(c.esi + 0x14u, c.ebx);  // 0026A368 mov [esi+0x14], ebx
    W32(c.esi + 0x38u, c.ebx);  // 0026A36B mov [esi+0x38], ebx
    CallAt(c, 0x0011D660, 0x0026A373);  // 0026A36E call 0x0011D660
    c.ecx = R32(c.esi + 0x248u);  // 0026A373 mov ecx, [esi+0x248]
    c.ecx = c.ecx + 0x78u;  // 0026A379 add ecx, 0x78
    CallAt(c, 0x0011D660, 0x0026A381);  // 0026A37C call 0x0011D660
    c.ecx = R32(c.esi + 0x248u);  // 0026A381 mov ecx, [esi+0x248]
    c.ecx = c.ecx + 0x3Cu;  // 0026A387 add ecx, 0x3C
    CallAt(c, 0x0011D660, 0x0026A38F);  // 0026A38A call 0x0011D660
    c.ecx = R32(c.esi + 0x248u);  // 0026A38F mov ecx, [esi+0x248]
    c.ecx = c.ecx + 0x7Cu;  // 0026A395 add ecx, 0x7C
    CallAt(c, 0x0011D660, 0x0026A39D);  // 0026A398 call 0x0011D660
    c.ecx = R32(c.esi + 0x248u);  // 0026A39D mov ecx, [esi+0x248]
    W32(c.ecx + 0x170u, c.ebx);  // 0026A3A3 mov [ecx+0x170], ebx
    c.edi = Pop(c);  // 0026A3A9 pop edi
    W32(c.esi + 0x248u, c.ebx);  // 0026A3AA mov [esi+0x248], ebx
    c.ebx = Pop(c);  // 0026A3B0 pop ebx
    return Ret(c);  // 0026A3B1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026A230) { decomp::exact::Vehicle_FreePhysics(ctx); }
namespace decomp::exact {
// Turret_FireFromFlashTags (00270C10): the turret fires from each of its flash tags (in: EAX)
static void Turret_FireFromFlashTags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0xCu);  // 00270C10 mov ecx, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00270C14 xorps xmm0, xmm0
    c.esp = c.esp - 0x58u;  // 00270C17 sub esp, 0x58
    ua = c.ecx;
    Push(c, c.ebx);  // 00270C1C push ebx
    Push(c, c.ebp);  // 00270C1D push ebp
    c.ebp = R32(c.esp + 0x64u);  // 00270C1E mov ebp, [esp+0x64]
    Push(c, c.esi);  // 00270C22 push esi
    Push(c, c.edi);  // 00270C23 push edi
    if (ua == 0) {  // 00270C24 jnz 0x00270C2E
        LoadSS(c, 0, R32(0x83EB20u));  // 00270C26 movss xmm0, dword ptr [0x0083EB20]
    }
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00270C30 movss [esp+0x10], xmm0
    if (ua == 0) goto loc_00270C48;  // 00270C36 jz 0x00270C48
    c.ecx = R32(c.eax + 0x224u);  // 00270C38 mov ecx, [eax+0x224]
    if (c.ecx == 0) goto loc_00270C48;  // 00270C40 jz 0x00270C48
    W32(c.esp + 0x14u, c.eax);  // 00270C42 mov [esp+0x14], eax
    goto loc_00270C54;  // 00270C46 jmp 0x00270C54
loc_00270C48:
    c.eax = R32(0x95F534u);  // 00270C48 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x8u);  // 00270C4D mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00270C50 mov [esp+0x14], ecx
loc_00270C54:
    SetLow8(c.ebx, 0u);  // 00270C54 xor bl, bl
    c.eax = 0u;  // 00270C56 xor eax, eax
    W32(c.esp + 0x18u, c.eax);  // 00270C58 mov [esp+0x18], eax
    c.esp = c.esp;  // 00270C5C lea esp, [esp]
loc_00270C60:
    c.edx = c.esp + 0x28u;  // 00270C60 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00270C64 push edx
    c.ecx = c.ebp;  // 00270C65 mov ecx, ebp
    CallAt(c, 0x0025CED0, 0x00270C6C);  // 00270C67 call 0x0025CED0
    c.esp = c.esp + 0x4u;  // 00270C6C add esp, 0x04
    if (c.eax == 0) goto loc_00270DCC;  // 00270C71 jz 0x00270DCC
    c.eax = uint32_t(R8(c.ebp + 0x3u));  // 00270C77 movzx eax, byte ptr [ebp+0x03]
    c.ecx = R32(0x95F4D8u);  // 00270C7B mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 00270C81 mov edx, [ecx+eax*4]
    c.eax = R32(c.esp + 0x74u);  // 00270C84 mov eax, [esp+0x74]
    ua = c.eax;
    W32(c.esp + 0x64u, c.edx);  // 00270C8A mov [esp+0x64], edx
    if (ua == 0) goto loc_00270D73;  // 00270C8E jz 0x00270D73
    c.esi = R32(c.ebp + 0x24Cu);  // 00270C94 mov esi, [ebp+0x24C]
    LoadSS(c, 2, R32(c.esi + 0x18u));  // 00270C9A movss xmm2, dword ptr [esi+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x54u);  // 00270C9F subss xmm2, [esp+0x54]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 00270CA5 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 00270CAB movss xmm1, dword ptr [esi+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 00270CB0 subss xmm1, [esp+0x50]
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 00270CB6 movss xmm0, dword ptr [esi+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 00270CBB subss xmm0, [esp+0x4C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00270CC1 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00270CC5 movss xmm2, dword ptr [esp+0x2C]
    c.ebx = c.esi + 0x10u;  // 00270CCB lea ebx, [esi+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00270CCE mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00270CD2 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00270CD8 mulss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 00270CDC xorps xmm0, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00270CDF addss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00270CE3 addss xmm3, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.eax = c.esi;  // 00270CEA mov eax, esi
    if (fa >= fb) {  // 00270CEC jb 0x00270CF4
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) | 0x80u));  // 00270CEE or byte ptr [eax+0x02], 0x80
        goto loc_00270CF8;  // 00270CF2 jmp 0x00270CF8
    }
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0x7Fu));  // 00270CF4 and byte ptr [eax+0x02], 0x7F
loc_00270CF8:
    CallAt(c, 0x001EFCC0, 0x00270CFD);  // 00270CF8 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00270CFD cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBE0u);  // 00270D01 mulss xmm0, [0x0083EBE0]
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x54u);
    c.edi = c.esp + 0x1Cu;  // 00270D0D lea edi, [esp+0x1C]
    c.esi = c.esp + 0x28u;  // 00270D11 lea esi, [esp+0x28]
    if (fa >= fb) {  // 00270D15 jb 0x00270D1E
        CallAt(c, 0x001FF3A0, 0x00270D1C);  // 00270D17 call 0x001FF3A0
        goto loc_00270D23;  // 00270D1C jmp 0x00270D23
    }
    CallAt(c, 0x001FF730, 0x00270D23);  // 00270D1E call 0x001FF730
loc_00270D23:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00270D23 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00270D29 movss xmm1, dword ptr [esp+0x20]
    c.xmm[3] = c.xmm[0];  // 00270D2F movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x30u);  // 00270D32 mulss xmm3, [esp+0x30]
    c.xmm[2] = c.xmm[1];  // 00270D38 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x2Cu);  // 00270D3B mulss xmm2, [esp+0x2C]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00270D41 addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00270D45 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[4] = c.xmm[2];  // 00270D4B movaps xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x28u);  // 00270D4E mulss xmm4, [esp+0x28]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 00270D54 addss xmm3, xmm4
    if (!(c.xmm[3].f[0] > F(0x83EEF0u))) goto loc_00270D73;  // 00270D5F jbe 0x00270D73
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00270D61 movss [esp+0x28], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00270D67 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00270D6D movss [esp+0x30], xmm0
loc_00270D73:
    c.eax = R32(c.esp + 0x64u);  // 00270D73 mov eax, [esp+0x64]
    c.ecx = R32(c.eax + 0x94u);  // 00270D77 mov ecx, [eax+0x94]
    ua = c.ecx;
    Push(c, 0x0u);  // 00270D7F push 0x00
    if (ua == 0) {  // 00270D81 jnz 0x00270DA1
        c.ecx = R32(c.esp + 0x74u);  // 00270D83 mov ecx, [esp+0x74]
        c.edx = R32(c.esp + 0x14u);  // 00270D87 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x18u);  // 00270D8B mov eax, [esp+0x18]
        Push(c, c.ebp);  // 00270D8F push ebp
        Push(c, c.ecx);  // 00270D90 push ecx
        Push(c, c.edx);  // 00270D91 push edx
        Push(c, c.eax);  // 00270D92 push eax
        c.eax = c.esp + 0x3Cu;  // 00270D93 lea eax, [esp+0x3C]
        CallAt(c, 0x002704C0, 0x00270D9C);  // 00270D97 call 0x002704C0
        c.esp = c.esp + 0x14u;  // 00270D9C add esp, 0x14
        goto loc_00270DB6;  // 00270D9F jmp 0x00270DB6
    }
    Push(c, 0x40A00000u);  // 00270DA1 push 0x40A00000
    Push(c, 0x0u);  // 00270DA6 push 0x00
    c.esi = c.esp + 0x34u;  // 00270DA8 lea esi, [esp+0x34]
    c.eax = c.ebp;  // 00270DAC mov eax, ebp
    CallAt(c, 0x00269A30, 0x00270DB3);  // 00270DAE call 0x00269A30
    c.esp = c.esp + 0xCu;  // 00270DB3 add esp, 0x0C
loc_00270DB6:
    c.eax = R32(c.esp + 0x18u);  // 00270DB6 mov eax, [esp+0x18]
    c.eax = c.eax + 1u;  // 00270DBA inc eax
    ua = c.eax; ub = 0x2u;
    SetLow8(c.ebx, 0x1u);  // 00270DBE mov bl, 0x01
    W32(c.esp + 0x18u, c.eax);  // 00270DC0 mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00270C60;  // 00270DC4 jl 0x00270C60
    goto loc_00270DD0;  // 00270DCA jmp 0x00270DD0
loc_00270DCC:
    if ((c.ebx & 0xFF) == 0) goto loc_00270DE1;  // 00270DCE jz 0x00270DE1
loc_00270DD0:
    Push(c, 0x0u);  // 00270DD0 push 0x00
    Push(c, 0xADu);  // 00270DD2 push 0xAD
    c.eax = c.ebp;  // 00270DD7 mov eax, ebp
    CallAt(c, 0x002A80B0, 0x00270DDE);  // 00270DD9 call 0x002A80B0
    c.esp = c.esp + 0x8u;  // 00270DDE add esp, 0x08
loc_00270DE1:
    c.edi = Pop(c);  // 00270DE1 pop edi
    c.esi = Pop(c);  // 00270DE2 pop esi
    c.ebp = Pop(c);  // 00270DE3 pop ebp
    c.ebx = Pop(c);  // 00270DE4 pop ebx
    c.esp = c.esp + 0x58u;  // 00270DE5 add esp, 0x58
    return Ret(c);  // 00270DE8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00270C10) { decomp::exact::Turret_FireFromFlashTags(ctx); }
namespace decomp::exact {
// TryDoor (002710E0): whether a door opens for an entity touching it (in: EAX)
static void TryDoor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002710E0 sub esp, 0x08
    Push(c, c.ebp);  // 002710E3 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002710E4 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 002710E8 push esi
    Push(c, c.edi);  // 002710E9 push edi
    c.edi = c.eax;  // 002710EA mov edi, eax
    c.esi = R32(c.edi + 0x2A4u);  // 002710EC mov esi, [edi+0x2A4]
    c.eax = R32(c.edi + 0x38u);  // 002710F2 mov eax, [edi+0x38]
    c.esi = c.esi & 0x100u;  // 002710F5 and esi, 0x100
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 002710FD mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) goto loc_002711FD;  // 00271105 jnz 0x002711FD
    c.eax = R32(c.edi + 0x14u);  // 0027110B mov eax, [edi+0x14]
    if (c.eax != 0) goto loc_002711FD;  // 00271110 jnz 0x002711FD
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x297u)));  // 00271116 mov al, byte ptr [edi+0x297]
    if ((c.eax & 0xFF) != 0) goto loc_002711FD;  // 0027111E jnz 0x002711FD
    c.eax = R32(c.edi + 0x3B4u);  // 00271124 mov eax, [edi+0x3B4]
    if (c.eax != 0) goto loc_002711FD;  // 0027112C jnz 0x002711FD
    c.edx = R32(0x97A818u);  // 00271132 mov edx, [0x0097A818]
    c.eax = R32(c.ebp + 0x224u);  // 00271138 mov eax, [ebp+0x224]
    Push(c, c.ebx);  // 0027113E push ebx
    c.ecx = c.esp + 0x14u;  // 0027113F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00271143 push ecx
    Push(c, c.edx);  // 00271144 push edx
    W32(c.esp + 0x1Cu, c.eax);  // 00271145 mov [esp+0x1C], eax
    CallAt(c, 0x000265A0, 0x0027114E);  // 00271149 call 0x000265A0
    c.ebx = R32(c.edi + 0x380u);  // 0027114E mov ebx, [edi+0x380]
    if (c.ebx == 0) goto loc_002711AC;  // 00271156 jz 0x002711AC
    c.ecx = c.edi + 0x2F8u;  // 00271158 lea ecx, [edi+0x2F8]
    CallAt(c, 0x00011200, 0x00271163);  // 0027115E call 0x00011200
    if ((c.eax & 0xFF) != 0) goto loc_002711AC;  // 00271165 jnz 0x002711AC
    if (c.edi == c.ebx) goto loc_002711AC;  // 00271169 jz 0x002711AC
    ua = c.esi;
    c.eax = 0x1u;  // 0027116D mov eax, 0x01
    W8(c.ebx + 0x297u, uint8_t((c.eax & 0xFF)));  // 00271172 mov byte ptr [ebx+0x297], al
    if (ua != 0) {  // 00271178 jz 0x0027119D
        c.eax = R32(c.edi + 0x380u);  // 0027117A mov eax, [edi+0x380]
        c.ecx = R32(c.eax + 0x2A4u);  // 00271180 mov ecx, [eax+0x2A4]
        c.ecx = c.ecx | 0x100u;  // 00271186 or ecx, 0x100
        Push(c, c.ebp);  // 0027118C push ebp
        W32(c.eax + 0x2A4u, c.ecx);  // 0027118D mov [eax+0x2A4], ecx
        c.eax = R32(c.edi + 0x380u);  // 00271193 mov eax, [edi+0x380]
        Push(c, c.ebp);  // 00271199 push ebp
        Push(c, c.eax);  // 0027119A push eax
        goto loc_002711CE;  // 0027119B jmp 0x002711CE
    }
    Push(c, c.ebp);  // 0027119D push ebp
    W32(c.esp + 0x14u, c.eax);  // 0027119E mov [esp+0x14], eax
    c.eax = R32(c.edi + 0x380u);  // 002711A2 mov eax, [edi+0x380]
    Push(c, c.ebp);  // 002711A8 push ebp
    Push(c, c.eax);  // 002711A9 push eax
    goto loc_002711CE;  // 002711AA jmp 0x002711CE
loc_002711AC:
    ua = c.esi;
    c.eax = 0x1u;  // 002711AE mov eax, 0x01
    W8(c.edi + 0x297u, uint8_t((c.eax & 0xFF)));  // 002711B3 mov byte ptr [edi+0x297], al
    if (ua != 0) {  // 002711B9 jz 0x002711C7
        W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x100u);  // 002711BB or dword ptr [edi+0x2A4], 0x100
        goto loc_002711CB;  // 002711C5 jmp 0x002711CB
    }
    W32(c.esp + 0x10u, c.eax);  // 002711C7 mov [esp+0x10], eax
loc_002711CB:
    Push(c, c.ebp);  // 002711CB push ebp
    Push(c, c.ebp);  // 002711CC push ebp
    Push(c, c.edi);  // 002711CD push edi
loc_002711CE:
    CallAt(c, 0x00270990, 0x002711D3);  // 002711CE call 0x00270990
    c.eax = R32(c.edi + 0x2A4u);  // 002711D3 mov eax, [edi+0x2A4]
    c.esp = c.esp + 0xCu;  // 002711D9 add esp, 0x0C
    ua = ((c.eax >> 8) & 0xFF); ub = 0x8u;
    c.ebx = Pop(c);  // 002711DF pop ebx
    if ((ua & ub) == 0) {  // 002711E0 jnz 0x002711EA
        c.eax = R32(c.esp + 0xCu);  // 002711E2 mov eax, [esp+0x0C]
        if (c.eax == 0) goto loc_002711FD;  // 002711E8 jz 0x002711FD
    }
    Push(c, 0x0u);  // 002711EA push 0x00
    c.edi = c.edi + 0x140u;  // 002711EC add edi, 0x140
    Push(c, c.edi);  // 002711F2 push edi
    Push(c, 0xCu);  // 002711F3 push 0x0C
    Push(c, c.ebp);  // 002711F5 push ebp
    c.eax = 0u;  // 002711F6 xor eax, eax
    CallAt(c, 0x00214A90, 0x002711FD);  // 002711F8 call 0x00214A90
loc_002711FD:
    c.edi = Pop(c);  // 002711FD pop edi
    c.esi = Pop(c);  // 002711FE pop esi
    c.ebp = Pop(c);  // 002711FF pop ebp
    c.esp = c.esp + 0x8u;  // 00271200 add esp, 0x08
    return Ret(c);  // 00271203 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002710E0) { decomp::exact::TryDoor(ctx); }

// ---- from g_mover.cpp ----
// The server game's movers: G_TryPushingEntity, an entity pushed by a moving and turning pusher (a vehicle), tried at
// its moved and turned place, then in shells of 4 units around it, else left where it was.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kAngleVectors = 0x002A2AF0;         // the axes of angles (angles, forward; edi right, esi up)
constexpr uint32_t kTestEntityPosition = 0x00262BE0;  // the entity (eax) blocking ent at an origin, 0 when none
constexpr uint32_t kPushedP = 0x0095BEF8;             // pushed_p, the next free record of the pushed entities

// a call into recompiled code with the game's return address `ret` pushed and registers set for it, leaving eax, ecx
// and edx as the callee leaves them (the caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t ret, uint32_t fn, std::initializer_list<RegArg> regs,
                     std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the game's esp for the calls of a function with a frame of its own: its locals then sit where the game's do
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// G_TestEntityPosition(ent, origin) with the game's registers at its calls: ebx the entity, esi the pusher, edi 0,
// ebp the frame, ecx as given (edx as it is: the previous callee's, or the first call's own)
uint32_t TestPosition(uint32_t ret, uint32_t ent, uint32_t pusher, uint32_t ebp, uint32_t ecx, uint32_t origin) {
    return CallScratch(ret, kTestEntityPosition,
                       {{&X86Context::eax, ent}, {&X86Context::ecx, ecx}, {&X86Context::ebx, ent},
                        {&X86Context::esi, pusher}, {&X86Context::edi, 0}, {&X86Context::ebp, ebp}},
                       {origin});
}

void SetXmmLow(int r, float v) {
    t_ctx->xmm[r].f[0] = v;
    t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0;
}

// comiss: "below" is less or unordered
bool Below(float a, float b) { return a < b || std::isnan(a) || std::isnan(b); }

// the entity at its new place: ground entity (+0xc) cleared unless it is the pusher's, the origin set in the entity
// (+0x140) and its current origin (+0x20); a client (+0x23c) turns by the pusher's yaw (amove[1] as a short angle added
// to its +0x58) and takes the origin, else an actor (+0x240) turns its two yaws (+0x138, +0x14c) to the nearest short
// angle; then pushed_p moves on a record (0x14). `probe` is the shell's search, which leaves other registers than the
// first place's
uint32_t PushedTo(uint32_t ent, uint32_t pusher, uint32_t amove, uint32_t origin, bool probe) {
    X86Context& ctx = *t_ctx;
    const uint32_t ground = at<uint32_t>(ent, 0xC);
    if (probe) ctx.edx = ground;
    else ctx.ecx = ground;
    if (ground != at<uint32_t>(pusher, 0x224)) at<uint32_t>(ent, 0xC) = 0;
    const float x = at<float>(origin, 0), y = at<float>(origin, 4), z = at<float>(origin, 8);
    at<float>(ent, 0x140) = x;
    at<float>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    at<float>(ent, 0x20) = x;
    at<float>(ent, 0x24) = y;
    at<float>(ent, 0x28) = z;
    SetXmmLow(probe ? 1 : 0, x);
    SetXmmLow(probe ? 0 : 1, y);
    SetXmmLow(2, z);
    if (client != 0) {
        const float yaw = at<float>(amove, 4) * g(0x0083EBD8);
        SetXmmLow(3, yaw);
        const uint32_t turn = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
        at<uint32_t>(client, 0x58) = at<uint32_t>(client, 0x58) + turn;
        const uint32_t p0 = at<uint32_t>(ent, 0x23C);
        at<float>(p0, 0) = x;
        const uint32_t p1 = at<uint32_t>(ent, 0x23C);
        at<float>(p1, 4) = y;
        const uint32_t p2 = at<uint32_t>(ent, 0x23C);
        at<float>(p2, 8) = z;
        if (probe) ctx.ecx = p1, ctx.edx = p2;
        else ctx.ecx = p2, ctx.edx = p0;
    } else if (const uint32_t actor = at<uint32_t>(ent, 0x240); actor != 0) {
        ctx.ecx = amove;
        const float to_short = g(0x0083EBD8), to_angle = g(0x0083EBD4);
        float v = at<float>(amove, 4) + at<float>(actor, 0x138);
        v = v * to_short;
        const uint32_t s1 = uint32_t(sse_cvtt(v)) & 0xFFFF;
        ctx.edx = s1;
        at<float>(actor, 0x138) = float(int32_t(s1)) * to_angle;
        const uint32_t same = at<uint32_t>(ent, 0x240);
        float w = at<float>(same, 0x14C) + at<float>(amove, 4);
        w = w * to_short;
        const uint32_t s2 = uint32_t(sse_cvtt(w)) & 0xFFFF;
        const float yaw = float(int32_t(s2)) * to_angle;
        at<float>(same, 0x14C) = yaw;
        SetXmmLow(0, yaw);
        SetXmmLow(1, to_short);
        SetXmmLow(2, to_angle);
    }
    title_global<uint32_t>(kPushedP) = title_global<uint32_t>(kPushedP) + 0x14;
    return 1;
}
}  // namespace

// G_TryPushingEntity: ent moved by the pusher's move (eax) and turned about the pusher's origin by its amove (the
// transposed axes of amove, right negated). A pusher with contents flag 0x4000000 pushes only what stands on it. Where
// the entity is not blocked there it goes (PushedTo). Otherwise, while half its size (+0xf0, x87) is over 4 and over 0,
// it is tried at offsets in shells: z by -a..+a for a = 0, 4, 8, ..., x by -c..+c and y by -e..+e for c, e = 4, 8, ...
// below that half size, stepping by 2a, 2c and 2e (an offset of 0 in z tried once). No place free: 0 when the entity is
// blocked where it stands, else it loses its ground entity and stays (1, pushed_p left as it is). The frame, locals
// and calls sit where the game's do
uint32_t G_TryPushingEntity(uint32_t move, uint32_t ent, uint32_t pusher, uint32_t amove, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ebp = entry - 4;
    const uint32_t s = ((ebp & ~15u) - 0x94) - 12;  // esp after the three pushes
    kernel::W32(ebp, ctx.ebp);
    kernel::W32(s + 8, ctx.ebx);
    kernel::W32(s + 4, ctx.esi);
    kernel::W32(s, ctx.edi);
    if (at<uint32_t>(pusher, 0x10) & 0x4000000) {
        const uint32_t ground = at<uint32_t>(ent, 0xC);
        ctx.edx = ground;
        if (ground != at<uint32_t>(pusher, 0x224)) {
            ctx.ecx = pusher;
            return 0;
        }
    }
    const uint32_t org = s + 0x20, probe = s + 0x40;
    const uint32_t fwd = s + 0x58, right = s + 0x64, up = s + 0x70, t = s + 0x7C;
    at<float>(org, 0) = at<float>(move, 0) + at<float>(ent, 0x140);
    at<float>(org, 4) = at<float>(move, 4) + at<float>(ent, 0x144);
    at<float>(org, 8) = at<float>(move, 8) + at<float>(ent, 0x148);
    {
        GameEsp game(s);
        CallScratch(0x0026709B, kAngleVectors,
                    {{&X86Context::eax, fwd}, {&X86Context::ecx, amove}, {&X86Context::ebx, ent},
                     {&X86Context::esi, up}, {&X86Context::edi, right}, {&X86Context::ebp, ebp}},
                    {amove, fwd});
    }
    for (uint32_t i = 0; i < 3; i++) at<float>(right, i * 4) = 0.0f - at<float>(right, i * 4);
    for (uint32_t i = 0; i < 3; i++) {
        at<uint32_t>(t, i * 12) = at<uint32_t>(fwd, i * 4);
        at<uint32_t>(t, i * 12 + 4) = at<uint32_t>(right, i * 4);
        at<uint32_t>(t, i * 12 + 8) = at<uint32_t>(up, i * 4);
    }
    // the offset from the pusher turned by the transposed axes, the difference added to the origin
    {
        const float ox = at<float>(org, 0), oy = at<float>(org, 4), oz = at<float>(org, 8);
        const float z = oz - at<float>(pusher, 0x148);
        const float y = oy - at<float>(pusher, 0x144);
        const float x = ox - at<float>(pusher, 0x140);
        auto m = [&](uint32_t i) { return at<float>(t, i * 4); };
        float a = x * m(0);
        float p = m(2) * z;
        a = a + p;
        p = m(1) * y;
        a = a + p;
        float b = m(5) * z;
        p = m(4) * y;
        b = b + p;
        p = m(3) * x;
        b = b + p;
        a = a - x;
        const float nx = ox + a;
        float c = m(8) * z;
        p = m(7) * y;
        c = c + p;
        b = b - y;
        at<float>(org, 4) = oy + b;
        p = m(6) * x;
        c = c + p;
        c = c - z;
        at<float>(org, 0) = nx;
        at<float>(org, 8) = oz + c;
    }
    uint32_t blocked;
    {
        GameEsp game(s);
        ctx.edx = at<uint32_t>(up, 8);  // the transpose's last word, its pointer in ecx
        blocked = TestPosition(0x002671F8, ent, pusher, ebp, t + 0x28, org);
    }
    if (blocked == 0) return PushedTo(ent, pusher, amove, org, false);

    const double four = title_global<double>(0x0083F1E0);
    const float step = g(0x0083100C), two = g(0x0083EBA8);
    auto radius = [&]() { return X87(double(at<float>(ent, 0xF0)) / title_global<double>(0x0083ED38)); };
    auto add_step = [&](float v) { return float(X87(double(v) + double(step))); };
    const double r = radius();
    at<double>(s, 0x38) = r;
    if (r > four) {
        at<float>(s, 0x18) = 0.0f;
        if (r > title_global<double>(0x0083ED20)) {
            for (float a = 0.0f;;) {
                float b = 0.0f - a;
                at<float>(s, 0x38) = b;
                if (!Below(a, b)) {
                    for (;;) {
                        float c = step;
                        at<float>(s, 0x14) = c;
                        if (radius() > four) {
                            for (;;) {
                                float d = 0.0f - c;
                                at<float>(s, 0x30) = d;
                                if (!Below(c, d)) {
                                    for (;;) {
                                        float e = step;
                                        at<float>(s, 0x1C) = e;
                                        if (radius() > four) {
                                            for (;;) {
                                                float f = 0.0f - e;
                                                at<float>(s, 0x34) = f;
                                                if (!Below(e, f)) {
                                                    at<float>(probe, 0) = at<float>(org, 0) + d;
                                                    at<float>(probe, 8) = at<float>(org, 8) + b;
                                                    for (;;) {
                                                        at<float>(probe, 4) = at<float>(org, 4) + f;
                                                        uint32_t hit;
                                                        {
                                                            GameEsp game(s);
                                                            hit = TestPosition(0x002673FC, ent, pusher, ebp, probe, probe);
                                                        }
                                                        if (hit == 0) return PushedTo(ent, pusher, amove, probe, true);
                                                        f = e * two;
                                                        f = f + at<float>(s, 0x34);
                                                        at<float>(s, 0x34) = f;
                                                        if (Below(e, f)) break;
                                                    }
                                                }
                                                e = add_step(e);
                                                at<float>(s, 0x1C) = e;
                                                if (!(radius() > double(e))) break;
                                            }
                                        }
                                        d = c * two;
                                        d = d + at<float>(s, 0x30);
                                        at<float>(s, 0x30) = d;
                                        if (Below(c, d)) break;
                                    }
                                }
                                c = add_step(c);
                                at<float>(s, 0x14) = c;
                                if (!(radius() > double(c))) break;
                            }
                        }
                        if (b == 0.0f) break;
                        b = a * two;
                        b = b + at<float>(s, 0x38);
                        at<float>(s, 0x38) = b;
                        if (Below(a, b)) break;
                    }
                }
                a = add_step(a);
                at<float>(s, 0x18) = a;
                if (!(radius() > double(a))) break;
            }
        }
    }
    uint32_t stuck;
    {
        GameEsp game(s);
        stuck = TestPosition(0x0026750F, ent, pusher, ebp, ctx.ecx, ent + 0x140);
    }
    if (stuck != 0) return 0;
    at<uint32_t>(ent, 0xC) = 0;
    return 1;
}
}  // namespace

// the move in eax; the entity, the pusher and its amove on the stack
DECOMP_FUNC(00267020) {
    using decomp::Arg;
    ctx.eax = decomp::G_TryPushingEntity(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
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

// Vehicle_ResetMotionState (0024BFD0): the vehicle's motion fields reset (in: ECX)
void Vehicle_ResetMotionState(X86Context& c) {
    c.eax = R32(c.ecx + 0x248u);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.eax + 0xC0u, c.edx);
    c.edx = R32(c.ecx + 0x144u);
    c.eax = c.eax + 0xC0u;
    W32(c.eax + 0x4u, c.edx);
    c.edx = R32(c.ecx + 0x148u);
    W32(c.eax + 0x8u, c.edx);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.eax + 0x10u, c.edx);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.eax + 0x14u, c.edx);
    c.edx = R32(c.ecx + 0x148u);
    W32(c.eax + 0x18u, c.edx);
    c.edx = R32(c.ecx + 0x150u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x20u, c.edx);
    c.edx = R32(c.ecx + 0x154u);
    W32(c.eax + 0x24u, c.edx);
    c.edx = R32(c.ecx + 0x158u);
    W32(c.eax + 0x28u, c.edx);
    c.edx = R32(c.ecx + 0x150u);
    W32(c.eax + 0x30u, c.edx);
    c.edx = R32(c.ecx + 0x154u);
    W32(c.eax + 0x34u, c.edx);
    c.ecx = R32(c.ecx + 0x158u);
    W32(c.eax + 0x38u, c.ecx);
    W32(c.eax + 0x48u, c.xmm[0].u[0]);
    W32(c.eax + 0x44u, c.xmm[0].u[0]);
    W32(c.eax + 0x40u, c.xmm[0].u[0]);
    W32(c.eax + 0x58u, c.xmm[0].u[0]);
    W32(c.eax + 0x54u, c.xmm[0].u[0]);
    W32(c.eax + 0x50u, c.xmm[0].u[0]);
    c.ecx = 0u;
    W32(c.eax + 0x60u, c.xmm[0].u[0]);
    W32(c.eax + 0x78u, c.xmm[0].u[0]);
    W32(c.eax + 0x90u, c.ecx);
    W32(c.eax + 0x64u, c.xmm[0].u[0]);
    W32(c.eax + 0x7Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x94u, c.ecx);
    W32(c.eax + 0x68u, c.xmm[0].u[0]);
    W32(c.eax + 0x80u, c.xmm[0].u[0]);
    W32(c.eax + 0x98u, c.ecx);
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x84u, c.xmm[0].u[0]);
    W32(c.eax + 0x9Cu, c.ecx);
    W32(c.eax + 0x70u, c.xmm[0].u[0]);
    W32(c.eax + 0x88u, c.xmm[0].u[0]);
    W32(c.eax + 0xA0u, c.ecx);
    W32(c.eax + 0x74u, c.xmm[0].u[0]);
    W32(c.eax + 0x8Cu, c.xmm[0].u[0]);
    W32(c.eax + 0xA4u, c.ecx);
    return Ret(c);
}

// Turret_PlacePlayerBehind (00258A70): the player placed behind the turret from its yaw and linked again (in: ESI,
// ECX, EAX)
void Turret_PlacePlayerBehind(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    LoadSS(c, 0, R32(c.esi + 0x150u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x90u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x94u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.edi);
    Push(c, c.ecx);
    c.edi = c.eax;
    c.ecx = c.esp + 0xCu;
    c.eax = c.esp + 0x10u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00258AB7);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    c.ecx = c.esp + 0x8u;
    c.eax = c.esp + 0x14u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00258AD7);
    LoadSS(c, 1, R32(c.esp + 0x8u));
    LoadSS(c, 3, R32(0x830660u));
    LoadSS(c, 2, R32(c.esi + 0x140u));
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esi + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.eax = c.edi + 0xD0u;
    c.esp = c.esp + 0x4u;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.edi + 0x148u));
    W32(c.eax, 0x0u);
    CallAt(c, 0x002AACB0, 0x00258B30);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax, c.xmm[2].u[0]);
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x23Cu);
    W32(c.edx + 0x8u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x23Cu);
    c.eax = c.edi;
    CallAt(c, 0x002BCF90, 0x00258B5D);
    c.eax = R32(c.edi + 0x23Cu);
    c.ecx = R32(c.eax);
    W32(c.edi + 0x140u, c.ecx);
    c.edx = R32(c.edi + 0x23Cu);
    c.eax = R32(c.edx + 0x4u);
    W32(c.edi + 0x144u, c.eax);
    c.ecx = R32(c.edi + 0x23Cu);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.edi + 0x148u, c.edx);
    CallAt(c, 0x002D7FE0, 0x00258B8E);
    c.edi = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// SP_script_model (0025DEB0): spawn of script_model: DObj updated, made a script mover, brush model set, linked,
// paths cut
void SP_script_model(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.esi);
    CallAt(c, 0x002E8BE0, 0x0025DEBB);
    c.esp = c.esp + 0x4u;
    CallAt(c, 0x0024C3B0, 0x0025DEC3);
    c.ecx = R32(c.esi + 0xD4u);
    c.ecx = c.ecx | 0x10u;
    ua = uint32_t(R16(c.esi + 0x6u)); ub = 0x0u;
    W32(c.esi + 0xD4u, c.ecx);
    W32(c.esi + 0x134u, 0x2080u);
    if (ua > ub) {
        c.eax = c.esi;
        CallAt(c, 0x002D87A0, 0x0025DEEA);
        c.eax = R32(c.esi + 0x2A0u);
        c.eax = c.eax | 0x1u;
        W32(c.esi + 0x134u, 0x1u);
        W32(c.esi + 0x2A0u, c.eax);
    }
    Push(c, c.edi);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025DF0B);
    c.edx = R32(c.esi + 0x2A4u);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x2A0u)));
    c.edx = c.edx | 0x20000u;
    ua = (c.ecx & 0xFF); ub = 0x1u;
    W32(c.esi + 0x2A4u, c.edx);
    c.eax = c.edx;
    c.edi = Pop(c);
    if ((ua & ub) == 0) goto loc_0025DF4B;
    c.eax = c.eax | 0x3000u;
    W32(c.esi + 0x2A4u, c.eax);
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) goto loc_0025DF4B;
    c.eax = R32(0x95F4F4u);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x0025DF4B);
loc_0025DF4B:
    W32(c.esi + 0x348u, 0x2u);
    c.esi = Pop(c);
    return Ret(c);
}

// Turret_TrackTargetEnt (0025F290): the turret tracks its target entity when it can target its point (in: EAX, ECX)
void Turret_TrackTargetEnt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x24Cu);
    ua = R32(c.eax + 0xCu); ub = c.ecx;
    Push(c, c.edi);
    if (ua != ub) {
        W32(c.eax + 0xCu, c.ecx);
        c.edx = R32(0x98540Cu);
        W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xF7u));
        W32(c.eax + 0x1Cu, c.edx);
    }
    c.edi = c.ecx + 0x140u;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x0025CCD0, 0x0025F2C9);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) {
        c.esi = R32(c.esi + 0x24Cu);
        W8(c.esi + 0x2u, uint8_t(uint32_t(R8(c.esi + 0x2u)) & 0xBFu));
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.esp = c.esp + 0x14u;
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x20u);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    Push(c, c.edi);
    c.ecx = c.esi;
    CallAt(c, 0x0024FB10, 0x0025F2F1);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.esi);
    c.edx = 0x1u;
    CallAt(c, 0x0024E300, 0x0025F301);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Drop_Item (00264F60): an item dropped from an entity with a random throw direction and launched (in: ESI, EAX, ECX)
void Drop_Item(X86Context& c) {
    LoadSS(c, 0, R32(c.esi + 0x154u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x8u);
    c.esp = c.esp - 0x24u;
    if (c.eax != 0) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        goto loc_0026503D;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
    Push(c, c.ecx);
    c.ecx = c.esp + 0x4u;
    c.eax = c.esp + 0x8u;
    W32(c.esp, c.xmm[0].u[0]);
    CallAt(c, 0x000110F0, 0x00264FAA);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x34u;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x000110F0, 0x00264FB9);
    LoadSS(c, 1, R32(c.esp + 0x34u));
    c.xmm[2] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x10u);
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0xCu);
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(0x83EBF0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.esp = c.esp + 0x8u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    CallAt(c, 0x001EFCC0, 0x00265001);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBF0u);
    c.xmm[1].f[0] = float(int32_t(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ECF8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB20u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC30u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EF08u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
loc_0026503D:
    LoadSS(c, 0, R32(c.esi + 0x140u));
    c.eax = R32(0x95F638u);
    c.edx = R32(c.esp + 0x28u);
    c.eax = R32(c.eax + 0x34u);
    Push(c, c.ebx);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x144u));
    Push(c, 0xFFFFFFFFu);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0xF8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xE8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x148u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = 0u;
    c.ebx = c.esp + 0x2Cu;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x0025FB20, 0x002650A0);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x24u;
    return Ret(c);
}

// TossClientItems (00265500): the player's items dropped (in: EAX)
void TossClientItems(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.edx = R32(c.esi + 0x23Cu);
    ua = R32(c.edx + 0x84u); ub = 0x2u;
    c.eax = uint32_t(R8(c.esi + 0x3u));
    Push(c, c.edi);
    if (ua == ub) {
        c.eax = uint32_t(R8(c.edx + 0x52Au));
    }
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x1Fu;
    c.edi = 0x1u;
    c.edi = c.edi << (c.ecx & 31);
    c.ecx = c.eax;
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);
    if ((R32(c.edx + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_0026559E;
    if (int32_t(c.eax) <= 0) goto loc_0026559E;
    if (int32_t(c.eax) > int32_t(R32(0x95F4D4u))) goto loc_0026559E;
    c.ecx = R32(0x95F4D8u);
    c.ecx = R32(c.ecx + c.eax * 4);
    c.edi = R32(c.ecx + 0x598u);
    c.ebx = R32(c.edx + c.edi * 4 + 0x110u);
    if (c.ebx == 0) {
        c.ecx = R32(c.ecx + 0x5A0u);
        c.edi = R32(c.edx + c.ecx * 4 + 0x280u);
        if (c.edi == 0) goto loc_0026559E;
    }
    c.ecx = R32(c.edx + 0xC0u);
    if ((((c.ecx >> 8) & 0xFF) & 0x60u) != 0) goto loc_0026559E;
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));
    c.eax = c.eax + 0x96BD10u;
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = 0u;
    CallAt(c, 0x00264F60, 0x0026558D);
    c.esp = c.esp + 0x8u;
    if (c.eax == 0) goto loc_0026559E;
    W32(c.eax + 0x328u, 0x0u);
loc_0026559E:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0024BFD0) { decomp::Vehicle_ResetMotionState(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Veh_GetEntTankInfo (0024DB50): (stack: entity handle, ESI out, EDI out): whether the entity is a tank vehicle with
// a turret; its index and a flag written out (in: ESI, EDI)
static void Veh_GetEntTankInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x986008u);  // 0024DB50 mov eax, [0x00986008]
    if (c.eax == 0) {  // 0024DB57 jnz 0x0024DB5C
        SetLow8(c.eax, 0u);  // 0024DB59 xor al, al
        return Ret(c);  // 0024DB5B ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 0024DB5C mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0024DB60 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024DB62 and eax, 0xFFF
    c.edx = 0u;  // 0024DB67 xor edx, edx
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 0024DB6E push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0024DB86;  // 0024DB6F jnl 0x0024DB86
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0024DB71 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024DB78 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_0024DB86;  // 0024DB7D jnz 0x0024DB86
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0024DB7F mov edx, [eax*8+0x97A968]
loc_0024DB86:
    c.ecx = R32(c.edx + 0x248u);  // 0024DB86 mov ecx, [edx+0x248]
    if (c.ecx == 0) goto loc_0024DC0C;  // 0024DB8E jz 0x0024DC0C
    c.eax = R32(c.edx + 0x350u);  // 0024DB90 mov eax, [edx+0x350]
    if (int32_t(c.eax) <= 0) goto loc_0024DC0C;  // 0024DB98 jle 0x0024DC0C
    c.eax = R32(c.edx + 0x1A0u);  // 0024DB9A mov eax, [edx+0x1A0]
    if (c.eax != 0) goto loc_0024DC0C;  // 0024DBA2 jnz 0x0024DC0C
    c.eax = R32(c.ecx + 0x170u);  // 0024DBA4 mov eax, [ecx+0x170]
    if (c.eax == 0) goto loc_0024DC0C;  // 0024DBAC jz 0x0024DC0C
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x178u)))));  // 0024DBAE movsx eax, word ptr [ecx+0x178]
    c.eax = R32(c.eax * 4 + 0x950A28u);  // 0024DBB5 mov eax, [eax*4+0x950A28]
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x20u)));  // 0024DBBC mov ax, word ptr [eax+0x20]
    if ((c.eax & 0xFFFF) != 0x2u) {  // 0024DBC4 jz 0x0024DBCC
        if ((c.eax & 0xFFFF) != 0x1u) goto loc_0024DC0C;  // 0024DBCA jnz 0x0024DC0C
    }
    c.eax = R32(c.ecx + 0x190u);  // 0024DBCC mov eax, [ecx+0x190]
    if (c.eax == 0) goto loc_0024DC0C;  // 0024DBD4 jz 0x0024DC0C
    if (c.esi != 0) {  // 0024DBD8 jz 0x0024DBF7
        c.ebx = R32(0x98537Cu);  // 0024DBDA mov ebx, [0x0098537C]
        c.edx = c.ecx;  // 0024DBE0 mov edx, ecx
        c.edx = c.edx - c.ebx;  // 0024DBE2 sub edx, ebx
        c.eax = 0x4EC4EC4Fu;  // 0024DBE4 mov eax, 0x4EC4EC4F
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0024DBE9 imul edx
        c.edx = uint32_t(int32_t(c.edx) >> 8u);  // 0024DBEB sar edx, 0x08
        c.eax = c.edx;  // 0024DBEE mov eax, edx
        c.eax = c.eax >> 31u;  // 0024DBF0 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 0024DBF3 add eax, edx
        W32(c.esi, c.eax);  // 0024DBF5 mov [esi], eax
    }
    if (c.edi != 0) {  // 0024DBF9 jz 0x0024DC08
        c.eax = R32(c.ecx + 0x194u);  // 0024DBFB mov eax, [ecx+0x194]
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 0024DC03 setnz cl
        W8(c.edi, uint8_t((c.ecx & 0xFF)));  // 0024DC06 mov byte ptr [edi], cl
    }
    SetLow8(c.eax, 0x1u);  // 0024DC08 mov al, 0x01
    c.ebx = Pop(c);  // 0024DC0A pop ebx
    return Ret(c);  // 0024DC0B ret
loc_0024DC0C:
    SetLow8(c.eax, 0u);  // 0024DC0C xor al, al
    c.ebx = Pop(c);  // 0024DC0E pop ebx
    return Ret(c);  // 0024DC0F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024DB50) { decomp::exact::Veh_GetEntTankInfo(ctx); }
DECOMP_FUNC(00258A70) { decomp::Turret_PlacePlayerBehind(ctx); }
DECOMP_FUNC(0025DEB0) { decomp::SP_script_model(ctx); }
DECOMP_FUNC(0025F290) { decomp::Turret_TrackTargetEnt(ctx); }
DECOMP_FUNC(00264F60) { decomp::Drop_Item(ctx); }
DECOMP_FUNC(00265500) { decomp::TossClientItems(ctx); }
namespace decomp::exact {
// Turret_ThinkAutoTarget (0026CD70): an automatic turret picks a sentient target, aims at it or tracks its target
// entity (in: EAX)
static void Turret_ThinkAutoTarget(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0026CD70 sub esp, 0x08
    Push(c, c.ebx);  // 0026CD73 push ebx
    Push(c, c.ebp);  // 0026CD74 push ebp
    Push(c, c.esi);  // 0026CD75 push esi
    Push(c, c.edi);  // 0026CD76 push edi
    c.edi = c.eax;  // 0026CD77 mov edi, eax
    c.ebx = R32(c.edi + 0x24Cu);  // 0026CD79 mov ebx, [edi+0x24C]
    Push(c, c.edi);  // 0026CD7F push edi
    CallAt(c, 0x00267AC0, 0x0026CD85);  // 0026CD80 call 0x00267AC0
    c.ebp = R32(c.ebx + 0x8u);  // 0026CD85 mov ebp, [ebx+0x08]
    c.esi = c.eax;  // 0026CD88 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0026CD8A add esp, 0x04
    if (c.esi != 0) {  // 0026CD8F jz 0x0026CDAE
        c.ecx = R32(c.ebx + 0x44u);  // 0026CD91 mov ecx, [ebx+0x44]
        Push(c, c.esi);  // 0026CD94 push esi
        c.edx = 0x1u;  // 0026CD95 mov edx, 0x01
        CallAt(c, 0x00267C30, 0x0026CD9F);  // 0026CD9A call 0x00267C30
        c.esp = c.esp + 0x4u;  // 0026CD9F add esp, 0x04
        if (c.eax != 0) goto loc_0026CE3F;  // 0026CDA4 jnz 0x0026CE3F
        if (c.ebp == R32(c.esi)) goto loc_0026CDEE;  // 0026CDAC jz 0x0026CDEE
    }
    if (c.ebp == 0) goto loc_0026CDEE;  // 0026CDB0 jz 0x0026CDEE
    Push(c, 0x0u);  // 0026CDB2 push 0x00
    Push(c, c.ebp);  // 0026CDB4 push ebp
    Push(c, c.edi);  // 0026CDB5 push edi
    CallAt(c, 0x002635C0, 0x0026CDBB);  // 0026CDB6 call 0x002635C0
    c.esp = c.esp + 0xCu;  // 0026CDBB add esp, 0x0C
    if (c.eax == 0) goto loc_0026CDEE;  // 0026CDC0 jz 0x0026CDEE
    c.eax = R32(c.ebp + 0x244u);  // 0026CDC2 mov eax, [ebp+0x244]
    if (c.eax != 0) {  // 0026CDCA jz 0x0026CDDC
        c.ecx = R32(c.ebx + 0x44u);  // 0026CDCC mov ecx, [ebx+0x44]
        Push(c, c.eax);  // 0026CDCF push eax
        c.edx = 0x1u;  // 0026CDD0 mov edx, 0x01
        CallAt(c, 0x00267C30, 0x0026CDDA);  // 0026CDD5 call 0x00267C30
        goto loc_0026CDE7;  // 0026CDDA jmp 0x0026CDE7
    }
    Push(c, 0x1u);  // 0026CDDC push 0x01
    c.ecx = c.ebp;  // 0026CDDE mov ecx, ebp
    c.eax = c.edi;  // 0026CDE0 mov eax, edi
    CallAt(c, 0x0025F290, 0x0026CDE7);  // 0026CDE2 call 0x0025F290
loc_0026CDE7:
    c.esp = c.esp + 0x4u;  // 0026CDE7 add esp, 0x04
    if (c.eax != 0) goto loc_0026CE3F;  // 0026CDEC jnz 0x0026CE3F
loc_0026CDEE:
    c.eax = R32(c.edi + 0x24Cu);  // 0026CDEE mov eax, [edi+0x24C]
    W8(c.eax + 0x2u, uint8_t(uint32_t(R8(c.eax + 0x2u)) & 0xB7u));  // 0026CDF4 and byte ptr [eax+0x02], 0xB7
    W32(c.eax + 0xCu, 0x0u);  // 0026CDF8 mov dword ptr [eax+0x0C], 0x00
    c.ebx = R32(c.edi + 0x24Cu);  // 0026CDFF mov ebx, [edi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1u)));  // 0026CE05 mov al, byte ptr [ebx+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0026CE0A jz 0x0026CE19
        c.eax = R32(0x97A860u);  // 0026CE0C mov eax, [0x0097A860]
        Push(c, c.eax);  // 0026CE11 push eax
        c.esi = c.edi;  // 0026CE12 mov esi, edi
        CallAt(c, 0x002B75C0, 0x0026CE19);  // 0026CE14 call 0x002B75C0
    }
    c.xmm[0] = X86Xmm{};  // 0026CE19 xorps xmm0, xmm0
    c.ecx = c.esp + 0x10u;  // 0026CE1C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0026CE20 push ecx
    Push(c, c.edi);  // 0026CE21 push edi
    c.edx = 0x1u;  // 0026CE22 mov edx, 0x01
    W8(c.ebx + 0x1u, uint8_t(0x0u));  // 0026CE27 mov byte ptr [ebx+0x01], 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026CE2B movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0026CE31 movss [esp+0x1C], xmm0
    CallAt(c, 0x0024E300, 0x0026CE3C);  // 0026CE37 call 0x0024E300
    c.esp = c.esp + 0x8u;  // 0026CE3C add esp, 0x08
loc_0026CE3F:
    c.edi = Pop(c);  // 0026CE3F pop edi
    c.esi = Pop(c);  // 0026CE40 pop esi
    c.ebp = Pop(c);  // 0026CE41 pop ebp
    c.ebx = Pop(c);  // 0026CE42 pop ebx
    c.esp = c.esp + 0x8u;  // 0026CE43 add esp, 0x08
    return Ret(c);  // 0026CE46 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026CD70) { decomp::exact::Turret_ThinkAutoTarget(ctx); }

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

// Vehicle_FreePhysObjects (00224E70): the vehicle's two physics objects (+0x34 and +0x30) freed (0xB56E0, 0xB5710)
// and their slots cleared (in: ESI) (in: ESI)
void Vehicle_FreePhysObjects(X86Context& c) {
    c.eax = R32(c.esi + 0x34u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x00224E7D);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x34u, 0x0u);
    }
    c.eax = R32(c.esi + 0x30u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B5710, 0x00224E94);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x30u, 0x0u);
    }
    return Ret(c);
}

// Vehicle_SetDriveParams (00224EB0): a vehicle's drive settings (+0x4CC from xmm0, then +0x4D0, +0x4C4, +0x4C8,
// +0x4D4, +0x4D8, +0x4E0, +0x4E4, +0x500 from the stack), its 16-byte vector at +0x4F0 from ecx and its speeds
// cleared (ret 0x20) (in: EAX, XMM0, ECX)
void Vehicle_SetDriveParams(X86Context& c) {
    W32(c.eax + 0x4CCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.eax + 0x4D0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.eax + 0x4C4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.eax + 0x4C8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.eax + 0x4D4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.eax + 0x4D8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.eax + 0x4E0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.eax + 0x4E4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    Push(c, c.esi);
    c.esi = R32(c.ecx);
    c.edx = c.eax + 0x4F0u;
    W32(c.edx, c.esi);
    c.esi = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.esi);
    c.esi = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.esi);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0x500u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.edx + 0xCu, c.ecx);
    W32(c.eax + 0x430u, c.xmm[0].u[0]);
    W32(c.eax + 0x434u, c.xmm[0].u[0]);
    W32(c.eax + 0x4DCu, c.xmm[0].u[0]);
    W32(c.eax + 0x504u, 0x0u);
    c.esi = Pop(c);
    return Ret(c, 0x20);
}

// Vehicle_GetScaledSpeed (00224FA0): the vehicle settings' +4 times +0x43C times 0.02, in xmm0 (in: EAX)
void Vehicle_GetScaledSpeed(X86Context& c) {
    c.ecx = R32(c.eax + 0x420u);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x43Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);
    return Ret(c);
}

// Vehicle_ScaleSteerLimits (002257B0): +0x4E0 and +0x4E4 set to the settings' +8 and +0xC times xmm0 (in: EAX, XMM0)
void Vehicle_ScaleSteerLimits(X86Context& c) {
    c.ecx = R32(c.eax + 0x420u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4E0u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4E4u, c.xmm[1].u[0]);
    return Ret(c);
}

// Vehicle_GetBodyPose (002257E0): the address 0xD0 into the body (+8) of the vehicle's +0x444 object (in: EAX)
void Vehicle_GetBodyPose(X86Context& c) {
    c.ecx = R32(c.eax + 0x444u);
    c.eax = R32(c.ecx + 0x8u);
    c.eax = c.eax + 0xD0u;
    return Ret(c);
}

// Vehicle_MarkDirtyAndUpdate (00225940): when bit 0 of +0x450 is set: bit 1 set too and on into 0x231710 (in: ECX)
void Vehicle_MarkDirtyAndUpdate(X86Context& c) {
    if ((uint32_t(R8(c.ecx + 0x450u)) & 0x1u) != 0) {
        W32(c.ecx + 0x450u, R32(c.ecx + 0x450u) | 0x2u);
        return Jump(c, 0x00231710);
    }
    return Ret(c);
}

// Vehicle_InitPhysics (00226830): the vehicle (eax) given its settings (ecx) and entity (edx), its speeds cleared
// and scales 1.0, its model from the settings, then its wheel tags set up (in: EAX, ECX, EDX)
void Vehicle_InitPhysics(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x42Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x428u, c.xmm[0].u[0]);
    W32(c.eax + 0x424u, c.xmm[0].u[0]);
    W32(c.eax + 0x430u, c.xmm[0].u[0]);
    W32(c.eax + 0x434u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.eax + 0x420u, c.ecx);
    W32(c.eax + 0x440u, c.edx);
    W32(c.eax + 0x438u, c.xmm[0].u[0]);
    W32(c.eax + 0x43Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    W32(c.eax + 0x448u, c.ecx);
    CallAt(c, 0x00226720, 0x0022688E);
    return Ret(c);
}

// Vehicle_DecayTurnRate (00248730): the vehicle's +0x1F0 lowered by the argument's milliseconds and +0x1F4 raised by
// 450 times it (2.5 times more while +0x1F4 is 0..90 and +0x1F0 above 0.6), when +0x1F0 is positive (in: EAX)
void Vehicle_DecayTurnRate(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.eax + 0x248u);
    LoadSS(c, 0, R32(c.eax + 0x1F0u));
    c.xmm[2] = X86Xmm{};
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002487C0;
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4u)));
    LoadSS(c, 1, R32(c.eax + 0x1F0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
    LoadSS(c, 3, R32(c.eax + 0x1F4u));
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.eax + 0x1F0u, c.xmm[1].u[0]);
    if (!(fa >= fb)) goto loc_002487A8;
    LoadSS(c, 2, R32(0x83EB64u));
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_002487A8;
    if (!(c.xmm[1].f[0] > F(0x83EBA4u))) goto loc_002487A8;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EAF8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);
    return Ret(c);
loc_002487A8:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x1F4u);
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);
loc_002487C0:
    return Ret(c);
}

// Vehicle_SetCollmap (002551D0): the vehicle's collision map (by its +0x258 name +0x48) as the entity's brush model,
// contents 0x800000 (0xA00000 with bit 0 of +0x2A0) (in: ESI)
void Vehicle_SetCollmap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x258u);
    c.eax = R32(c.eax + 0x48u);
    Push(c, c.eax);
    CallAt(c, 0x0024C2C0, 0x002551DF);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00255217;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_00255217;
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002551FA);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);
    if ((ua & ub) == 0) goto loc_00255217;
    W32(c.esi + 0x134u, 0xA00000u);
loc_00255217:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00224E70) { decomp::Vehicle_FreePhysObjects(ctx); }
DECOMP_FUNC(00224EB0) { decomp::Vehicle_SetDriveParams(ctx); }
DECOMP_FUNC(00224FA0) { decomp::Vehicle_GetScaledSpeed(ctx); }
DECOMP_FUNC(002257B0) { decomp::Vehicle_ScaleSteerLimits(ctx); }
DECOMP_FUNC(002257E0) { decomp::Vehicle_GetBodyPose(ctx); }
DECOMP_FUNC(00225940) { decomp::Vehicle_MarkDirtyAndUpdate(ctx); }
DECOMP_FUNC(00226830) { decomp::Vehicle_InitPhysics(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Vehicle_ReleaseRagdollBody (00230310): the body at +0x568 released (0xB3690, 0x22C0F0, freed into the pool
// 0x8F0470), its slot and the entity's flag +0x294 cleared (in: ESI) (in: ESI)
static void Vehicle_ReleaseRagdollBody(X86Context& c) {
    c.ecx = R32(c.esi + 0x568u);  // 00230310 mov ecx, [esi+0x568]
    if (c.ecx != 0) {  // 00230318 jz 0x0023034C
        Push(c, c.edi);  // 0023031A push edi
        c.edi = R32(c.esi);  // 0023031B mov edi, [esi]
        CallAt(c, 0x000B3690, 0x00230322);  // 0023031D call 0x000B3690
        Push(c, c.edi);  // 00230322 push edi
        CallAt(c, 0x0022C0F0, 0x00230328);  // 00230323 call 0x0022C0F0
        c.eax = R32(c.esi + 0x568u);  // 00230328 mov eax, [esi+0x568]
        c.ecx = 0x8F0470u;  // 0023032E mov ecx, 0x8F0470
        CallAt(c, 0x0002B0A0, 0x00230338);  // 00230333 call 0x0002B0A0
        c.eax = R32(c.esi);  // 00230338 mov eax, [esi]
        W32(c.esi + 0x568u, 0x0u);  // 0023033A mov dword ptr [esi+0x568], 0x00
        W8(c.eax + 0x294u, uint8_t(0x0u));  // 00230344 mov byte ptr [eax+0x294], 0x00
        c.edi = Pop(c);  // 0023034B pop edi
    }
    return Ret(c);  // 0023034C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00230310) { decomp::exact::Vehicle_ReleaseRagdollBody(ctx); }
DECOMP_FUNC(00248730) { decomp::Vehicle_DecayTurnRate(ctx); }
namespace decomp::exact {
// Turret_ClearUser (0024E140): the turret entity (eax): its vehicle's +0x238, its +0x297 byte, flag 0x100000 of
// +0x10 and +0x1A0 cleared, then the turret's notify (0x97A840) (in: EAX)
static void Turret_ClearUser(X86Context& c) {
    Push(c, c.esi);  // 0024E140 push esi
    c.esi = c.eax;  // 0024E141 mov esi, eax
    c.ecx = R32(c.esi + 0x248u);  // 0024E143 mov ecx, [esi+0x248]
    c.eax = 0u;  // 0024E149 xor eax, eax
    W8(c.ecx + 0x238u, uint8_t((c.eax & 0xFF)));  // 0024E14B mov byte ptr [ecx+0x238], al
    c.ecx = R32(c.esi + 0x10u);  // 0024E151 mov ecx, [esi+0x10]
    c.ecx = c.ecx & 0xFFEFFFFFu;  // 0024E154 and ecx, 0xFFEFFFFF
    W8(c.esi + 0x297u, uint8_t((c.eax & 0xFF)));  // 0024E15A mov byte ptr [esi+0x297], al
    W32(c.esi + 0x10u, c.ecx);  // 0024E160 mov [esi+0x10], ecx
    W32(c.esi + 0x1A0u, c.eax);  // 0024E163 mov [esi+0x1A0], eax
    c.edx = R32(0x97A840u);  // 0024E169 mov edx, [0x0097A840]
    Push(c, c.edx);  // 0024E16F push edx
    CallAt(c, 0x002B75C0, 0x0024E175);  // 0024E170 call 0x002B75C0
    c.esi = Pop(c);  // 0024E175 pop esi
    return Ret(c);  // 0024E176 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024E140) { decomp::exact::Turret_ClearUser(ctx); }
namespace decomp::exact {
// Turret_SetFiring (0024E2C0): the mover state's firing byte (+1) set to bl, the fire notify (0x97A860) sent when it
// changes (in: EAX, ECX, EBX)
static void Turret_SetFiring(X86Context& c) {
    Push(c, c.esi);  // 0024E2C0 push esi
    c.esi = c.eax;  // 0024E2C1 mov esi, eax
    Push(c, c.edi);  // 0024E2C3 push edi
    c.edi = R32(c.esi + 0x24Cu);  // 0024E2C4 mov edi, [esi+0x24C]
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0024E2CA mov cl, byte ptr [edi+0x01]
    c.eax = 0u;  // 0024E2CD xor eax, eax
    SetLow8(c.eax, ((c.ecx & 0xFF) != 0) ? 1u : 0u);  // 0024E2D1 setnz al
    c.ecx = 0u;  // 0024E2D4 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx != 0) ? 1u : 0u);  // 0024E2D8 setnz cl
    if (c.eax != c.ecx) {  // 0024E2DD jz 0x0024E2EB
        c.edx = R32(0x97A860u);  // 0024E2DF mov edx, [0x0097A860]
        Push(c, c.edx);  // 0024E2E5 push edx
        CallAt(c, 0x002B75C0, 0x0024E2EB);  // 0024E2E6 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t((c.ebx & 0xFF)));  // 0024E2EB mov byte ptr [edi+0x01], bl
    c.edi = Pop(c);  // 0024E2EE pop edi
    c.esi = Pop(c);  // 0024E2EF pop esi
    return Ret(c);  // 0024E2F0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024E2C0) { decomp::exact::Turret_SetFiring(ctx); }
namespace decomp::exact {
// Turret_AimAtDefault (0024FD40): Turret_UpdateTargetAngles toward zero angles when edx is set, else toward the
// mover state's angles (+0x3C, +0x40) (in: ECX, EDX)
static void Turret_AimAtDefault(X86Context& c) {
    c.eax = R32(c.ecx + 0x24Cu);  // 0024FD40 mov eax, [ecx+0x24C]
    c.esp = c.esp - 0x8u;  // 0024FD46 sub esp, 0x08
    if (c.edx != 0) {  // 0024FD4B jz 0x0024FD6A
        c.xmm[0] = X86Xmm{};  // 0024FD4D xorps xmm0, xmm0
        c.eax = c.esp;  // 0024FD50 lea eax, [esp]
        Push(c, c.eax);  // 0024FD53 push eax
        Push(c, c.ecx);  // 0024FD54 push ecx
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0024FD55 movss [esp+0x08], xmm0
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0024FD5B movss [esp+0x0C], xmm0
        CallAt(c, 0x0024E300, 0x0024FD66);  // 0024FD61 call 0x0024E300
        c.esp = c.esp + 0x10u;  // 0024FD66 add esp, 0x10
        return Ret(c);  // 0024FD69 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x3Cu));  // 0024FD6A movss xmm0, dword ptr [eax+0x3C]
    W32(c.esp, c.xmm[0].u[0]);  // 0024FD6F movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x40u));  // 0024FD74 movss xmm0, dword ptr [eax+0x40]
    c.eax = c.esp;  // 0024FD79 lea eax, [esp]
    Push(c, c.eax);  // 0024FD7C push eax
    Push(c, c.ecx);  // 0024FD7D push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0024FD7E movss [esp+0x0C], xmm0
    CallAt(c, 0x0024E300, 0x0024FD89);  // 0024FD84 call 0x0024E300
    c.esp = c.esp + 0x10u;  // 0024FD89 add esp, 0x10
    return Ret(c);  // 0024FD8C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024FD40) { decomp::exact::Turret_AimAtDefault(ctx); }
DECOMP_FUNC(002551D0) { decomp::Vehicle_SetCollmap(ctx); }

// ---- from g_vehicle.cpp ----
// The server game's vehicles: the vehicle slots (0x0095f694, 0x340 bytes each, g_vehicleSlotCount a word at
// 0x00986000), the vehicle defs (0x00950a28, their count a word at 0x0095e228), the physics vehicles' frame, the
// vehicle turrets and the use callback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kHandleSlots = 0x0097A968;  // {entity, generation} for each of the 0x540 handle slots
constexpr uint32_t kVehicleCount = 0x00986000;  // a word: the vehicle slots
constexpr uint32_t kVehicles = 0x0095F694;     // a pointer to the vehicle slots
constexpr uint32_t kVehicleDefs = 0x00950A28;  // the vehicle defs' pointers
constexpr uint32_t kVehicleDefCount = 0x0095E228;  // a word
constexpr uint32_t kStricmp = 0x001F1443;      // _stricmp
constexpr uint32_t kRunThink = 0x0024AC50;     // G_RunThink(esi entity)
constexpr uint32_t kEmptyString = 0x0095F4DD;  // ""

// the entity a handle (a value) names, or 0
uint32_t HandleEnt(uint32_t value) {
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
}

// a word pushed on the guest stack for the life of the scope (the game's push before a call)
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

// the game's aligned frame (push ebp; mov ebp, esp; and esp, -16; sub esp, size), built where the game builds it so
// the stack its callees see is the same; Push then adds the registers the game saves below it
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
        ctx.esp = base_ - size;
    }
    ~AlignedFrame() {
        t_ctx->esp = entry_esp_;
        t_ctx->ebp = entry_ebp_;
    }
    AlignedFrame(const AlignedFrame&) = delete;
    AlignedFrame& operator=(const AlignedFrame&) = delete;
    void Push(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    uint32_t base() const { return base_; }

private:
    uint32_t entry_esp_ = 0, entry_ebp_ = 0, base_ = 0;
};

// whether an attacker's weapon (its byte +3 in bg_weaponDefs) is of class 1 or 2 (+0x94: bullets and grenades)
bool PushingWeapon(uint32_t attacker) {
    if (attacker == 0) return false;
    const uint8_t weapon = at<uint8_t>(attacker, 3);
    if (weapon == 0) return false;
    const uint32_t type = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(weapon) * 4), 0x94);
    return type == 2 || type == 1;
}

// Vehicle_ApplyPush(self, push, 1, 0, 0) with the push {x, y, z, x} 16-byte aligned at base - 0x10, as the pain and
// die callbacks build it
void PushFromDir(uint32_t self, uint32_t dir, uint32_t base) {
    const uint32_t x = at<uint32_t>(dir, 0), y = at<uint32_t>(dir, 4), z = at<uint32_t>(dir, 8);
    title_global<uint32_t>(base - 0x10) = x;
    title_global<uint32_t>(base - 0x0C) = y;
    title_global<uint32_t>(base - 0x08) = z;
    title_global<uint32_t>(base - 0x04) = x;
    Call(0x0025A400, {self, base - 0x10, 0x3F800000, 0, 0});
}


// an xmm register as a movss load (upper lanes zero) leaves it
void SetXmmScalar(uint32_t i, uint32_t bits) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = bits, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

}  // namespace

// how many vehicle slots are in use (+0x170)
uint32_t Vehicle_CountActive() {
    uint32_t used = 0;
    const uint32_t count = title_global<uint16_t>(kVehicleCount);
    uint32_t vehicle = title_global<uint32_t>(kVehicles);
    for (uint32_t i = 0; i < count; i++, vehicle += 0x340) {
        if (at<uint32_t>(vehicle, 0x170) != 0) used++;
    }
    return used;
}

// the index of the vehicle def named name (_stricmp) in ax, -1 when none (or no name); eax is what the game leaves
// there: its upper half from before (or the last _stricmp)
uint32_t Vehicle_FindDefIndex(uint32_t name, uint32_t eax) {
    if (name == 0 || at<uint8_t>(name, 0) == 0) return eax | 0xFFFF;
    for (int16_t i = 0; i < title_global<int16_t>(kVehicleDefCount); i = int16_t(i + 1)) {
        eax = Call(kStricmp, {name, title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(i)) * 4)});
        if (eax == 0) return uint16_t(i);
    }
    return eax | 0xFFFF;
}

// frees the vehicle defs (Z_Free) and clears their count
void Vehicle_FreeDefs() {
    for (int32_t i = 0; i < int32_t(title_global<int16_t>(kVehicleDefCount)); i++)
        Call(0x000428D0, {title_global<uint32_t>(kVehicleDefs + uint32_t(i) * 4)});
    title_global<uint16_t>(kVehicleDefCount) = 0;
}

// a new weapon def at index (0x870 bytes, zeroed) in bg_weaponDefs: its index (+0), name hash of 0x0082dfeb (+4) and
// name (+8) "", and each string field (fields of 12 bytes: +4 offset, +8 type 0) set to ""; returns it
uint32_t BG_AllocWeaponDef(uint32_t index, uint32_t fields, int32_t count) {
    uint32_t def = Call(0x00042C10, {0x870});
    if (def != 0) {
        at<uint32_t>(def, 0xAC) = 0;
        at<uint32_t>(def, 0x1B0) = 0;
        at<uint32_t>(def, 0x2B4) = 0;
        at<uint32_t>(def, 0x3B8) = 0;
    }
    for (uint32_t i = 0; i < 0x870; i += 4) at<uint32_t>(def, i) = 0;
    at<uint32_t>(title_global<uint32_t>(0x0095F4D8), index * 4) = def;
    at<uint32_t>(def, 0) = index;
    at<uint32_t>(def, 8) = kEmptyString;
    at<uint32_t>(def, 4) = CallReg(&X86Context::edx, 0x0082DFEB, 0x00292FE0, {});
    for (int32_t i = 0; i < count; i++) {
        const uint32_t field = fields + uint32_t(i) * 12;
        if (at<uint32_t>(field, 8) == 0) at<uint32_t>(def, at<uint32_t>(field, 4)) = kEmptyString;
    }
    return def;
}

// whether the player can use the turret: its def (+0x24c) allows it (flag 0x10 of byte +3), it is no vehicle
// (+0x297 0), it has a use target (+0x29c), the player is in its arc (0x00254bd0, esi turret, edi player) and the
// player's client is free (+0x3c 0) with +0x60 set
bool Turret_IsUsableBy(uint32_t player, uint32_t turret) {
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    if (!(at<uint8_t>(info, 3) & 0x10)) return false;
    if (at<uint8_t>(turret, 0x297) != 0) return false;
    if (info == 0) return false;
    const uint32_t target = at<uint32_t>(turret, 0x29C);
    if (target == 0) return false;
    if (CallRegs(0x00254BD0, {{&X86Context::esi, turret}, {&X86Context::edi, player}, {&X86Context::eax, target}}, {}) == 0)
        return false;
    const uint32_t client = at<uint32_t>(player, 0x23C);
    if (at<uint32_t>(client, 0x3C) != 0) return false;
    return at<uint32_t>(client, 0x60) != 0;
}

// a vehicle used by other: a client in a vehicle (+0xc0 flag 0x100000) gets out (0x00260480), else in (0x0025bb60);
// both called on the game's stack (edi pushed)
void Vehicle_Use(uint32_t self, uint32_t other) {
    const uint32_t client = at<uint32_t>(other, 0x23C);
    if (client == 0) return;
    Pushed saved(t_ctx->edi);
    if (at<uint32_t>(client, 0xC0) & 0x100000)
        CallRegs(0x00260480, {{&X86Context::eax, client}, {&X86Context::edi, other}}, {});
    else
        CallRegs(0x0025BB60, {{&X86Context::eax, self}, {&X86Context::edi, other}}, {});
}

// runs the think of every vehicle slot's entity (+0x170 handle) that is a vehicle (+0x297 2), with 0x0095f684 set
// meanwhile; G_RunThink gets the caller's ebx pushed as its stack word, as in the game
void G_RunPlayerVehicleThinks() {
    title_global<uint32_t>(0x0095F684) = 1;
    if (title_global<uint16_t>(kVehicleCount) == 0) {
        title_global<uint32_t>(0x0095F684) = 0;
        return;
    }
    for (int32_t i = 0; i < int32_t(title_global<uint16_t>(kVehicleCount)); i++) {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(i) * 0x340 + 0x170);
        if (handle == 0) continue;
        const uint32_t ent = HandleEnt(handle);
        if (at<uint8_t>(ent, 0x297) != 2) continue;
        CallReg(&X86Context::esi, ent, kRunThink, {t_ctx->ebx});
    }
    title_global<uint32_t>(0x0095F684) = 0;
}

// a push on a vehicle entity (+0x248): the push against its forward and right axes (from its angles +0xe0) into
// +0x1e8 / +0x1ec (normalised unless 0), +0x1f0 = 1, +0x1f4 = 0, then scaled by its def's +0x54 / +0x58 and by
// scale (kept from 0 to 1, in its argument slot, slot); +0x1f8 = the entity's +0x2fc * a3, +0x1fc = a4
void Vehicle_ApplyPush(uint32_t ent, uint32_t dir, float scale, float a3, uint32_t a4, uint32_t slot) {
    const uint32_t v = at<uint32_t>(ent, 0x248);
    if (v == 0) return;
    const uint32_t def = title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(at<int16_t>(v, 0x178))) * 4);
    if (0.0f > scale) {
        scale = 0.0f;
        title_global<float>(slot) = scale;
    } else if (scale > g(0x0083EB20)) {
        scale = g(0x0083EB20);
        title_global<float>(slot) = scale;
    }
    GuestArray<float, 9> axes({});  // forward, right, up
    const uint32_t forward = axes.addr(), right = axes.addr() + 12;
    CallRegs(0x002A2AF0, {{&X86Context::edi, right}, {&X86Context::esi, axes.addr() + 24}}, {v + 0xE0, forward});
    const float dx = at<float>(dir, 0), dy = at<float>(dir, 4), dz = at<float>(dir, 8);
    float f = dz * g(forward + 8);
    const float fy = dy * g(forward + 4);
    f = f + fy;
    const float fx = dx * g(forward);
    f = f + fx;
    at<float>(v, 0x1E8) = f;
    const float rz = dz * (0.0f - g(right + 8));
    const float ry = dy * (0.0f - g(right + 4));
    const float rx = dx * (0.0f - g(right));
    float r = rz + ry;
    r = r + rx;
    at<float>(v, 0x1EC) = 0.0f - r;
    at<float>(v, 0x1F0) = g(0x0083EB20);
    at<float>(v, 0x1F4) = 0.0f;
    const float a = at<float>(v, 0x1E8), b = at<float>(v, 0x1EC);
    const float aa = a * a;
    const float bb = b * b;
    const float sum = aa + bb;
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(sum));
    Call(0x0033ACF4, {});
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    if (!(double(length) == double(g(0x0083EAFC)))) {
        const float inverse = g(0x0083EB20) / length;
        at<float>(v, 0x1E8) = at<float>(v, 0x1E8) * inverse;
        at<float>(v, 0x1EC) = inverse * at<float>(v, 0x1EC);
    }
    float push = at<float>(def, 0x54) * at<float>(v, 0x1E8);
    at<float>(v, 0x1E8) = push * scale;
    push = at<float>(def, 0x58) * at<float>(v, 0x1EC);
    at<float>(v, 0x1EC) = push * scale;
    at<float>(v, 0x1F8) = at<float>(ent, 0x2FC) * a3;
    at<uint32_t>(v, 0x1FC) = a4;
}

// a vehicle's pain: bullets and grenades push it along the damage direction (arg 5)
void Vehicle_Pain(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x10);
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// a vehicle's death: its +0x200 cleared, its effects stopped, its driver (+0x1a0) put out (0x00260480, edi the
// driver, esi the vehicle), and bullets and grenades push the wreck along the damage direction (arg 7)
void Vehicle_Die(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x18);
    frame.Push(t_ctx->esi);
    at<uint32_t>(at<uint32_t>(self, 0x248), 0x200) = 0;
    frame.Push(t_ctx->edi);
    CallReg(&X86Context::eax, self, 0x002511C0, {});
    const uint32_t driver = at<uint32_t>(self, 0x1A0);
    if (driver != 0)
        CallRegs(0x00260480, {{&X86Context::eax, driver & 0xFFF}, {&X86Context::edi, HandleEnt(driver)}, {&X86Context::esi, self}}, {});
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// each vehicle's collision brush model: the script_vehicle_collmap named by its def (+0x258 -> +0x48) gives the
// entity its model (+6), it is linked (0x002d87a0) and its contents set (0x800000, 0xa00000 with spawnflag 1)
void Vehicle_InitBrushModels() {
    if (title_global<uint16_t>(kVehicleCount) == 0) return;
    Pushed edi(t_ctx->edi);
    Pushed esi(t_ctx->esi);
    int16_t i = 0;
    do {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(int32_t(i)) * 0x340 + 0x170);
        if (handle != 0) {
            const uint32_t ent = Call(0x0024C330, {handle});
            Pushed arg(handle);
            const uint32_t collmap = Call(0x0024C2C0, {at<uint32_t>(at<uint32_t>(ent, 0x258), 0x48)});
            if (collmap != 0 && at<uint16_t>(collmap, 6) != 0) {
                at<uint16_t>(ent, 6) = at<uint16_t>(collmap, 6);
                CallReg(&X86Context::eax, ent, 0x002D87A0, {});
                at<uint32_t>(ent, 0x134) = 0x800000;
                if (at<uint8_t>(ent, 0x2A0) & 1) at<uint32_t>(ent, 0x134) = 0xA00000;
            }
        }
        i = int16_t(i + 1);
    } while (int32_t(i) < int32_t(title_global<uint16_t>(kVehicleCount)));
}

// the turret's user (+0x1a0) stops using it: a client through 0x0025b3f0 (eax the turret), an actor (+0x240)
// through 0x00205ef0 (esi the actor); then the turret is free (+0x297 0, its info byte and pointer +0x24c cleared)
void G_ReleaseTurretUser(uint32_t turret) {
    const uint32_t user = HandleEnt(at<uint32_t>(turret, 0x1A0));
    if (user != 0) {
        if (at<uint32_t>(user, 0x23C) != 0) {
            CallReg(&X86Context::eax, turret, 0x0025B3F0, {});
        } else if (at<uint32_t>(user, 0x240) != 0) {
            Pushed esi(t_ctx->esi);
            CallReg(&X86Context::esi, at<uint32_t>(user, 0x240), 0x00205EF0, {});
        }
    }
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    at<uint8_t>(turret, 0x297) = 0;
    at<uint8_t>(info, 0) = 0;
    at<uint32_t>(turret, 0x24C) = 0;
}

// a vehicle's bone controller: the body's pitch and roll (+0x280, +0x288) on tag +0x2bc, the turret's yaw (+0x294)
// on tag +0x2c0 and pitch (+0x290) on tag +0x2c4 (DObj_SetControlTagAngles 0x002de420; tags below 0 skipped), the
// angles in the game's own stack places
void Vehicle_Controller(uint32_t self) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x18;
    const uint32_t body = ctx.esp, turret = ctx.esp + 0x0C;
    ctx.esp -= 8;
    title_global<uint32_t>(ctx.esp + 4) = ctx.esi;
    title_global<uint32_t>(ctx.esp) = ctx.edi;
    const uint32_t v = at<uint32_t>(self, 0x248);
    title_global<float>(body) = at<float>(v, 0x280);
    title_global<float>(body + 4) = 0.0f;
    title_global<float>(body + 8) = at<float>(v, 0x288);
    const int32_t body_tag = at<int32_t>(v, 0x2BC);
    if (body_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(body_tag), 0});
    title_global<float>(body + 4) = at<float>(v, 0x294);
    title_global<float>(body) = 0.0f;
    title_global<float>(body + 8) = 0.0f;
    title_global<float>(turret) = at<float>(v, 0x290);
    title_global<float>(turret + 4) = 0.0f;
    title_global<float>(turret + 8) = 0.0f;
    const int32_t yaw_tag = at<int32_t>(v, 0x2C0);
    if (yaw_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(yaw_tag), 0});
    const int32_t pitch_tag = at<int32_t>(v, 0x2C4);
    if (pitch_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, turret, uint32_t(pitch_tag), 0});
    ctx.esp = entry;
}

// gives the player state the weapon and its alternates (+0x718 chain, until one it has): each registered
// (G_RegisterWeapon, precache), its bit set in +0x3f0 and the weapon's own bit cleared in +0x400, the weapon into a
// free slot by its slot type (the game's jump table); false when it has it or it is a turret or class 9
bool BG_GivePlayerWeapon(uint32_t ps, uint32_t weapon) {
    const uint32_t bit = 1u << (weapon & 31);
    const uint32_t word = uint32_t(int32_t(weapon) >> 5) * 4;
    if (at<uint32_t>(ps, 0x3F0 + word) & bit) return false;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), weapon * 4);
    const uint32_t cls = at<uint32_t>(def, 0x98);
    if (cls == 7 || cls == 9) return false;
    CallReg(&X86Context::ecx, weapon, 0x0024ACC0, {1});
    at<uint32_t>(ps, 0x3F0 + word) |= bit;
    at<uint32_t>(ps, 0x400 + word) &= ~bit;
    const uint32_t type = at<uint32_t>(def, 0x9C);
    if (type - 1 <= 5) {
        if (title_global<uint32_t>(0x002B57D0 + (type - 1) * 4) == 0x002B571C) {
            if (at<uint8_t>(ps, 0x3F9) == 0) at<uint8_t>(ps, 0x3F9) = uint8_t(weapon);
            else if (at<uint8_t>(ps, 0x3FA) == 0) at<uint8_t>(ps, 0x3FA) = uint8_t(weapon);
        } else if (at<uint8_t>(ps, 0x3F8 + type) == 0) {
            at<uint8_t>(ps, 0x3F8 + type) = uint8_t(weapon);
        }
    }
    for (uint32_t alt = at<uint32_t>(def, 0x718); alt != 0;) {
        const uint32_t alt_bit = 1u << (alt & 31);
        const uint32_t alt_word = uint32_t(int32_t(alt) >> 5) * 4;
        if (at<uint32_t>(ps, 0x3F0 + alt_word) & alt_bit) break;
        CallReg(&X86Context::ecx, alt, 0x0024ACC0, {1});
        at<uint32_t>(ps, 0x3F0 + alt_word) |= alt_bit;
        at<uint32_t>(ps, 0x400 + word) &= ~bit;
        alt = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F4D8), alt * 4), 0x718);
    }
    return true;
}

// Vehicle_ApproachProportional: the value in xmm0 moved toward the goal in xmm3 by the difference times the
// frame time (stack 1, ms, times 0.001) times the rate (stack 0); xmm0 left alone when the difference is within
// 0.001 or the step is the longer. The step is left in the frame time's slot, the difference in ecx (the game's
// pop of its scratch slot), xmm1 and xmm2 as the game leaves them
void Vehicle_ApproachProportional(X86Context& c) {
    const uint32_t sp = c.esp;
    X86Xmm x1 = c.xmm[1];
    x1.f[0] = float(Wrap(at<uint32_t>(sp, 8)));
    x1.f[0] = x1.f[0] * g(0x0083EB4C);
    X86Xmm x2 = c.xmm[0];
    x2.f[0] = x2.f[0] - c.xmm[3].f[0];
    const float diff = x2.f[0];
    at<float>(sp - 4, 0) = diff;
    x1.f[0] = x1.f[0] * diff;
    x1.f[0] = x1.f[0] * at<float>(sp, 4);
    at<float>(sp, 8) = x1.f[0];
    c.xmm[1] = x1;
    c.xmm[2] = x2;
    c.ecx = Bits(diff);
    const double away = std::fabs(double(diff));
    if (!(away > double(g(0x0083EB88)))) return;
    if (std::fabs(double(x1.f[0])) > away) return;
    c.xmm[0] = x1;
    c.xmm[0].f[0] = x1.f[0] + c.xmm[3].f[0];
}

// Vehicle_ApproachAtRate: the value in xmm0 moved toward the goal in xmm3 by the rate (stack 0) times the frame
// time (0x008ddaa0); xmm0 left alone when the difference is within 0.001 or the step is the longer. xmm1 and xmm2
// as the game leaves them
void Vehicle_ApproachAtRate(X86Context& c) {
    const uint32_t sp = c.esp;
    X86Xmm x2{};
    X86Xmm x1 = c.xmm[0];
    x1.f[0] = x1.f[0] - c.xmm[3].f[0];
    const float diff = x1.f[0];
    at<float>(sp - 4, 0) = diff;
    if (diff > 0.0f) {
        x2.f[0] = g(0x008DDAA0);
        x2.f[0] = x2.f[0] * ArgF(c, 0);
    } else {
        x1 = X86Xmm{};
        x1.f[0] = g(0x008DDAA0);
        x1.f[0] = x1.f[0] * ArgF(c, 0);
        x2.f[0] = x2.f[0] - x1.f[0];
    }
    at<float>(sp - 8, 0) = x2.f[0];
    c.xmm[1] = x1;
    c.xmm[2] = x2;
    const double away = std::fabs(double(diff));
    if (!(away > double(g(0x0083EB88)))) return;
    if (std::fabs(double(x2.f[0])) > away) return;
    c.xmm[0] = x2;
    c.xmm[0].f[0] = x2.f[0] + c.xmm[3].f[0];
}

// Vehicle_GetBodyRock: with a rock amplitude (+0x1f0 of the vehicle record at +0x248) above 0, sin(phase +0x1f4
// in degrees) times the amplitude squared, times the direction (+0x1e8, +0x1ec), added to x and z of the angles in
// ecx (on the x87). eax is the record, xmm0 its amplitude
void Vehicle_GetBodyRock(X86Context& c) {
    const uint32_t rec = at<uint32_t>(c.eax, 0x248);
    c.eax = rec;
    const float amp = at<float>(rec, 0x1F0);
    SetXmmScalar(0, Bits(amp));
    if (!(amp > g(0x0083EAFC))) return;
    double s = X87(double(at<float>(rec, 0x1F4)) * double(g(0x0083ED00)));
    s = X87(s * double(g(0x0083ECFC)));
    s = std::sin(s);
    c.fsw &= ~0x400;
    s = X87(s * double(at<float>(rec, 0x1F0)));
    s = X87(s * double(at<float>(rec, 0x1F0)));
    const uint32_t out = c.ecx;
    double x = X87(s * double(at<float>(rec, 0x1E8)));
    x = X87(x + double(at<float>(out, 0)));
    at<float>(out, 0) = float(x);
    double z = X87(s * double(at<float>(rec, 0x1EC)));
    z = X87(z + double(at<float>(out, 8)));
    at<float>(out, 8) = float(z);
}

// Vehicle_HasDefType1: 1 when the entity is a vehicle (+0x248) whose def is of type 1; ecx the def's index and edx
// the def as the game leaves them
uint32_t Vehicle_HasDefType1(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    if (!rec) return 0;
    c.ecx = uint32_t(int32_t(at<int16_t>(rec, 0x178)));
    c.edx = title_global<uint32_t>(kVehicleDefs + c.ecx * 4);
    return at<uint16_t>(c.edx, 0x20) == 1 ? 1 : 0;
}

// G_EntityWeaponRecordFlag: for an entity of type 2, 1 when its weapon record (+0x3b0, one of the 0x34-byte records
// from 0x0096bd10) has +0x24 equal to 1; the index found by the game's division by 0x34. ecx and edx as it leaves them
uint32_t G_EntityWeaponRecordFlag(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (at<uint8_t>(ent, 0) != 2) return 0;
    const int32_t offset = Wrap(at<uint32_t>(ent, 0x3B0) - 0x0096BD10);
    const int32_t high = int32_t(uint64_t(int64_t(offset) * 0x4EC4EC4F) >> 32) >> 4;
    const uint32_t index = uint32_t(high) + (uint32_t(high) >> 31);
    c.ecx = index * 0x34;
    c.edx = title_global<uint32_t>(c.ecx + 0x0096BD34);
    return c.edx == 1 ? 1 : 0;
}

// G_CheckOtherClientField100: 1 when ent (+0x29c set) is not other, both are clients (+0x23c) and ent's client has
// +0x100 above 0; ecx and edx as the game leaves them
uint32_t G_CheckOtherClientField100(uint32_t ent, uint32_t other) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(ent, 0x29C);
    if (!c.edx || ent == other) return 0;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client) return 0;
    c.edx = at<uint32_t>(other, 0x23C);
    if (!c.edx) return 0;
    c.edx = at<uint32_t>(client, 0x100);
    c.ecx = int32_t(c.edx) > 0 ? 1 : 0;
    return c.ecx;
}

// Vehicle_TakesDamageFromMod: whether a vehicle takes damage from a means of death (1..0x1b, through the game's
// byte table at 0x0024868c into its jump table at 0x00248678): 1 for a mod outside them, 0 for those the table says,
// else 1 when the def's word +0x30, +0x34 or +0x38 is 0. ecx the def and edx as the game leaves them
uint32_t Vehicle_TakesDamageFromMod(uint32_t ent, uint32_t mod) {
    X86Context& c = *t_ctx;
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    c.edx = uint32_t(int32_t(at<int16_t>(rec, 0x178)));
    c.ecx = title_global<uint32_t>(kVehicleDefs + c.edx * 4);
    const uint32_t i = mod - 1;
    if (i > 0x1A) return 1;
    const uint32_t target = title_global<uint32_t>(0x00248678 + uint32_t(title_global<uint8_t>(0x0024868C + i)) * 4);
    switch (target) {
    case 0x0024864C: c.edx = at<uint32_t>(c.ecx, 0x30); return c.edx == 0;
    case 0x00248657: c.edx = at<uint32_t>(c.ecx, 0x34); return c.edx == 0;
    case 0x00248662: c.edx = at<uint32_t>(c.ecx, 0x38); return c.edx == 0;
    case 0x0024866D: return 0;
    default: return 1;
    }
}

// VehPath_GetFlagBlend: how much of a path node's flag (0x30000000 of +0x3c) applies along the segment at edi (its
// node a short at +0, the fraction at +4) to the next node (the low 14 bits of +0x3c, signed): with no next node
// (bit 13) 1 when the node has the flag, else 0; 1 when both have it, the fraction when only the next has it (the
// node's two flag bits 0), 1 - fraction when only the node has it, else 0. In xmm0; eax, ecx, edx as the game leaves
void VehPath_GetFlagBlend(uint32_t seg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kNodes = 0x0095C228;
    const uint32_t node = title_global<uint32_t>(kNodes + uint32_t(int32_t(at<int16_t>(seg, 0))) * 4);
    c.eax = node;
    c.edx = at<uint32_t>(node, 0x3C);
    c.ecx = c.edx << 18;
    float result = 0.0f;
    uint32_t copied = 0;
    bool copy = false;
    if (int32_t(c.ecx) < 0) {
        if (c.edx & 0x30000000) result = g(0x0083EB20);
    } else {
        c.eax = at<uint32_t>(node, 0x3C);
        const int32_t next = int32_t(c.eax << 18) >> 18;
        c.ecx = title_global<uint32_t>(kNodes + uint32_t(next) * 4);
        const bool next_flag = (at<uint32_t>(c.ecx, 0x3C) & 0x30000000) != 0;
        if ((c.eax & 0x30000000) && next_flag) {
            result = g(0x0083EB20);
        } else {
            c.eax = uint32_t(int32_t(c.edx << 2) >> 30);
            if (c.eax == 0) {
                if (next_flag) copied = at<uint32_t>(seg, 4), copy = true;
            } else if (!next_flag) {
                result = g(0x0083EB20) - at<float>(seg, 4);
            }
        }
    }
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = result;
    if (copy) c.xmm[0].u[0] = copied;
}

// Com_HashKeyNoCase as the game inlines it: a name's lower-case hash (each character xored into the hash rotated left
// by 5)
uint32_t HashNoCase(uint32_t name) {
    uint32_t hash = 0;
    for (int8_t ch = at<int8_t>(name, 0); ch != 0; ch = at<int8_t>(++name, 0)) {
        if (ch >= 0x41 && ch <= 0x5A) ch = int8_t(ch + 0x20);
        hash = ((hash << 5) | (hash >> 27)) ^ uint32_t(int32_t(ch));
    }
    return hash;
}

constexpr uint32_t kTagOriginHash = 0x0098B83C;  // the hash of the name at 0x00832b04, made once (bit 1 of 0x0098b840)
constexpr uint32_t kTagOriginMade = 0x0098B840;

// a bone of a model by its name's hash (0x0023a440, the model in eax), -1 when there is no model or name, and 0 for a
// name not found that is the hash of 0x00832b04 (made the first time, Com_HashKeyNoCase 0x00292fe0)
int32_t BoneByHash(uint32_t model, uint32_t name) {
    if (model == 0) return -1;
    const int32_t index = name ? int32_t(CallEax(0x0023A440, model, {name})) : -1;
    if (!(title_global<uint32_t>(kTagOriginMade) & 1)) {
        title_global<uint32_t>(kTagOriginMade) |= 1;
        title_global<uint32_t>(kTagOriginHash) = HashNoCase(0x00832B04);
    }
    if (index < 0 && name == title_global<uint32_t>(kTagOriginHash)) return 0;
    return index;
}

}  // namespace

// the answer in eax
DECOMP_FUNC(002FD650) {
    ctx.eax = decomp::Vehicle_CountActive();
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the index in ax
DECOMP_FUNC(002487D0) {
    ctx.eax = decomp::Vehicle_FindDefIndex(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00249E70) {
    decomp::Vehicle_FreeDefs();
    decomp::ReturnCdecl(ctx);
}

// the index in ebx, the fields and their count on the stack; the def in eax
DECOMP_FUNC(002B5DF0) {
    ctx.eax = decomp::BG_AllocWeaponDef(ctx.ebx, decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// each physics vehicle (list 0x008feb70, count 0x008feb9c): its pose (16 words at +0x170) copied to its entity
// (+0x154 -> +0x160), then the entity's physics frame (0x002ddf80, eax entity)
static void Vehicle_PhysicsPreFrame(X86Context& c) {
    Push(c, c.ebx);  // 002314C0 push ebx
    Push(c, c.ebp);  // 002314C1 push ebp
    c.ebp = R32(0x8FEB9Cu);  // 002314C2 mov ebp, [0x008FEB9C]
    c.ebx = 0x8FEB70u;  // 002314C8 mov ebx, 0x8FEB70
    c.ebp = c.ebp * 4 + 0x8FEB70u;  // 002314CD lea ebp, [ebp*4+0x8FEB70]
    if (c.ebp == c.ebx) goto loc_0023150F;  // 002314D6 jz 0x0023150F
    Push(c, c.esi);  // 002314D8 push esi
    Push(c, c.edi);  // 002314D9 push edi
    c.ebx = c.ebx;  // 002314DA lea ebx, [ebx]
loc_002314E0:
    c.eax = R32(c.ebx);  // 002314E0 mov eax, [ebx]
    c.edi = R32(c.eax + 0x154u);  // 002314E2 mov edi, [eax+0x154]
    c.esi = c.eax + 0x170u;  // 002314E8 lea esi, [eax+0x170]
    c.edi = c.edi + 0x160u;  // 002314EE add edi, 0x160
    c.ecx = 0x10u;  // 002314F4 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 002314F9 rep movsd
    c.eax = R32(c.eax + 0x154u);  // 002314FB mov eax, [eax+0x154]
    CallAt(c, 0x002DDF80, 0x00231506);  // 00231501 call 0x002DDF80
    c.ebx = c.ebx + 0x4u;  // 00231506 add ebx, 0x04
    if (c.ebx != c.ebp) goto loc_002314E0;  // 0023150B jnz 0x002314E0
    c.edi = Pop(c);  // 0023150D pop edi
    c.esi = Pop(c);  // 0023150E pop esi
loc_0023150F:
    c.ebp = Pop(c);  // 0023150F pop ebp
    c.ebx = Pop(c);  // 00231510 pop ebx
    return Ret(c);  // 00231511 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002314C0) { decomp::exact::Vehicle_PhysicsPreFrame(ctx); }

// the player in eax, the turret in ecx; the answer in eax
DECOMP_FUNC(00258A10) {
    ctx.eax = decomp::Turret_IsUsableBy(ctx.eax, ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// self and other on the stack
DECOMP_FUNC(00266470) {
    decomp::Vehicle_Use(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the turret in eax; the game's jump to 0x0025b3f0 runs it in place of this function's own return
namespace decomp::exact {
// a turret entity's use this frame: while its user (+0x1a0) is on a turret (+0x297 1) with health (+0x350), the
// turret's frame through 0x00271b60 (ebx the turret, the user its argument); returns false when the game goes on to
// G_ClientStopUsingTurret (0x0025b3f0, a jump, the turret in eax) instead
static void Player_UpdateTurretUse(X86Context& c) {
    c.edx = R32(c.eax + 0x1A0u);  // 00272360 mov edx, [eax+0x1A0]
    Push(c, c.ebx);  // 00272366 push ebx
    c.ecx = c.edx;  // 00272367 mov ecx, edx
    Push(c, c.esi);  // 00272369 push esi
    c.ecx = c.ecx & 0xFFFu;  // 0027236A and ecx, 0xFFF
    c.esi = 0u;  // 00272370 xor esi, esi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0027238F;  // 00272378 jnl 0x0027238F
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);  // 0027237A mov ebx, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 00272381 shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_0027238F;  // 00272386 jnz 0x0027238F
    c.esi = R32(c.ecx * 8 + 0x97A968u);  // 00272388 mov esi, [ecx*8+0x97A968]
loc_0027238F:
    if (uint32_t(R8(c.esi + 0x297u)) != 0x1u) goto loc_002723B0;  // 00272396 jnz 0x002723B0
    c.ecx = R32(c.esi + 0x350u);  // 00272398 mov ecx, [esi+0x350]
    if (int32_t(c.ecx) <= 0) goto loc_002723B0;  // 002723A0 jle 0x002723B0
    Push(c, c.esi);  // 002723A2 push esi
    c.ebx = c.eax;  // 002723A3 mov ebx, eax
    CallAt(c, 0x00271B60, 0x002723AA);  // 002723A5 call 0x00271B60
    c.esp = c.esp + 0x4u;  // 002723AA add esp, 0x04
    c.esi = Pop(c);  // 002723AD pop esi
    c.ebx = Pop(c);  // 002723AE pop ebx
    return Ret(c);  // 002723AF ret
loc_002723B0:
    c.esi = Pop(c);  // 002723B0 pop esi
    c.ebx = Pop(c);  // 002723B1 pop ebx
    return Jump(c, 0x0025B3F0);  // 002723B2 jmp 0x0025B3F0
}
}  // namespace decomp::exact
DECOMP_FUNC(00272360) { decomp::exact::Player_UpdateTurretUse(ctx); }

DECOMP_FUNC(0024BB70) {
    decomp::G_RunPlayerVehicleThinks();
    decomp::ReturnCdecl(ctx);
}

// ent, push, scale, a3 and a4 on the stack (scale's slot kept clamped)
DECOMP_FUNC(0025A400) {
    using decomp::Arg;
    decomp::Vehicle_ApplyPush(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4), ctx.esp + 12);
    decomp::ReturnCdecl(ctx);
}

// the pain callback's arguments on the stack: self, attacker, ..., the direction sixth
DECOMP_FUNC(0025B810) {
    decomp::Vehicle_Pain(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// the die callback's arguments on the stack: self, inflictor, attacker, ..., the direction eighth
DECOMP_FUNC(00266390) {
    decomp::Vehicle_Die(decomp::Arg(ctx, 0), decomp::Arg(ctx, 2), decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00259D60) {
    decomp::Vehicle_InitBrushModels();
    decomp::ReturnCdecl(ctx);
}

// the turret in edi
DECOMP_FUNC(0025CC60) {
    decomp::G_ReleaseTurretUser(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and msec on the stack
namespace decomp::exact {
// a vehicle's turret this frame: with a turret (+0x1a4), its trigger (+0x2fc) is the player driver's attack button
// (client +0x528 bit 1, off while +0x2c has 0x4000; off without a driver); the fire delay (+0x184) counts down by
// msec and at 0 fires (0x00270560) while triggered and not overheated (+0x19c)
static void Vehicle_UpdateTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00270F90 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00270F91 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00270F95 push esi
    c.esi = R32(c.ebp + 0x248u);  // 00270F96 mov esi, [ebp+0x248]
    c.eax = R32(c.esi + 0x1A4u);  // 00270F9C mov eax, [esi+0x1A4]
    if (c.eax == 0) goto loc_0027105F;  // 00270FA4 jz 0x0027105F
    c.edx = R32(c.ebp + 0x1A0u);  // 00270FAA mov edx, [ebp+0x1A0]
    ua = c.edx;
    c.eax = c.ebp + 0x1A0u;  // 00270FB2 lea eax, [ebp+0x1A0]
    if (ua == 0) goto loc_00271016;  // 00270FB8 jz 0x00271016
    c.ecx = c.edx;  // 00270FBA mov ecx, edx
    Push(c, c.edi);  // 00270FBC push edi
    c.ecx = c.ecx & 0xFFFu;  // 00270FBD and ecx, 0xFFF
    c.edi = 0u;  // 00270FC3 xor edi, edi
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00270FE0;  // 00270FCB jnl 0x00270FE0
    c.edx = c.edx >> 12u;  // 00270FCD shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_00270FE0;  // 00270FD7 jnz 0x00270FE0
    c.edi = R32(c.ecx * 8 + 0x97A968u);  // 00270FD9 mov edi, [ecx*8+0x97A968]
loc_00270FE0:
    c.ecx = R32(0x95F534u);  // 00270FE0 mov ecx, [0x0095F534]
    ua = c.edi; ub = R32(c.ecx + 0x4u);
    c.edi = Pop(c);  // 00270FE9 pop edi
    if (ua != ub) goto loc_00271020;  // 00270FEA jnz 0x00271020
    CallAt(c, 0x00013860, 0x00270FF1);  // 00270FEC call 0x00013860
    c.edx = R32(c.eax + 0x23Cu);  // 00270FF1 mov edx, [eax+0x23C]
    c.ecx = 0u;  // 00270FF7 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x528u)));  // 00270FF9 mov cl, byte ptr [edx+0x528]
    c.ecx = c.ecx & 0x2u;  // 00270FFF and ecx, 0x02
    W32(c.esi + 0x2FCu, c.ecx);  // 00271002 mov [esi+0x2FC], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 00271008 mov edx, [eax+0x23C]
    c.eax = R32(c.edx + 0x2Cu);  // 0027100E mov eax, [edx+0x2C]
    if ((((c.eax >> 8) & 0xFF) & 0x40u) == 0) goto loc_00271020;  // 00271014 jz 0x00271020
loc_00271016:
    W32(c.esi + 0x2FCu, 0x0u);  // 00271016 mov dword ptr [esi+0x2FC], 0x00
loc_00271020:
    c.eax = R32(c.esp + 0x10u);  // 00271020 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x184u);  // 00271024 mov ecx, [esi+0x184]
    c.ecx = c.ecx - c.eax;  // 0027102A sub ecx, eax
    c.eax = c.ecx;  // 0027102C mov eax, ecx
    ua = c.eax;
    W32(c.esi + 0x184u, c.ecx);  // 00271030 mov [esi+0x184], ecx
    if (int32_t(ua) > 0) goto loc_0027105F;  // 00271036 jnle 0x0027105F
    c.eax = R32(c.esi + 0x2FCu);  // 00271038 mov eax, [esi+0x2FC]
    ua = c.eax;
    W32(c.esi + 0x184u, 0x0u);  // 00271040 mov dword ptr [esi+0x184], 0x00
    if (ua == 0) goto loc_0027105F;  // 0027104A jz 0x0027105F
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x19Cu)));  // 0027104C mov al, byte ptr [esi+0x19C]
    if ((c.eax & 0xFF) != 0) goto loc_0027105F;  // 00271054 jnz 0x0027105F
    Push(c, c.ebp);  // 00271056 push ebp
    CallAt(c, 0x00270560, 0x0027105C);  // 00271057 call 0x00270560
    c.esp = c.esp + 0x4u;  // 0027105C add esp, 0x04
loc_0027105F:
    c.esi = Pop(c);  // 0027105F pop esi
    c.ebp = Pop(c);  // 00271060 pop ebp
    return Ret(c);  // 00271061 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00270F90) { decomp::exact::Vehicle_UpdateTurret(ctx); }

// self on the stack
DECOMP_FUNC(0025B950) {
    decomp::Vehicle_Controller(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in esi; whether it was given in eax
DECOMP_FUNC(002B5690) {
    ctx.eax = decomp::BG_GivePlayerWeapon(ctx.esi, ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the turret in ebx, the user on the stack
namespace decomp::exact {
// a used turret's frame (0x0026ce50, then 0x00258a70 for the user): the user's client +0x464 = 1, the refire timer
// (word +4 of the turret info +0x24c) counts down by the frame time (0x008dda9c); when it runs out with the attack
// button held (client +0x594 bit 0) and the turret not overheated (info +0x7c), the heat (+0x78) and 0x0095f648
// grow by the weapon's fire time (+0x5dc) times +0x84c, the timer restarts and the turret fires (0x002712a0); eax and
// xmm0 lane 0 as the game leaves them
static void Turret_UpdateFire(X86Context& c) {
    Push(c, c.ebp);  // 00271B60 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00271B61 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00271B65 push esi
    Push(c, c.edi);  // 00271B66 push edi
    c.edi = R32(c.ebx + 0x24Cu);  // 00271B67 mov edi, [ebx+0x24C]
    Push(c, c.ebp);  // 00271B6D push ebp
    c.eax = c.ebx;  // 00271B6E mov eax, ebx
    CallAt(c, 0x0026CE50, 0x00271B75);  // 00271B70 call 0x0026CE50
    c.esp = c.esp + 0x4u;  // 00271B75 add esp, 0x04
    c.eax = c.ebp;  // 00271B78 mov eax, ebp
    c.esi = c.ebx;  // 00271B7A mov esi, ebx
    CallAt(c, 0x00258A70, 0x00271B81);  // 00271B7C call 0x00258A70
    c.eax = uint32_t(R8(c.ebx + 0x3u));  // 00271B81 movzx eax, byte ptr [ebx+0x03]
    c.ecx = R32(0x95F4D8u);  // 00271B85 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 00271B8B mov eax, [ecx+eax*4]
    c.ecx = R32(c.ebp + 0x23Cu);  // 00271B8E mov ecx, [ebp+0x23C]
    c.edx = 0x1u;  // 00271B94 mov edx, 0x01
    W32(c.ecx + 0x464u, c.edx);  // 00271B99 mov [ecx+0x464], edx
    SetLow16(c.ecx, uint32_t(R16(0x8DDA9Cu)));  // 00271B9F mov cx, word ptr [0x008DDA9C]
    W16(c.edi + 0x4u, uint16_t(uint32_t(R16(c.edi + 0x4u)) - (c.ecx & 0xFFFF)));  // 00271BA6 sub word ptr [edi+0x04], cx
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0x4u)));  // 00271BAA mov cx, word ptr [edi+0x04]
    if (int16_t((c.ecx & 0xFFFF)) > 0) goto loc_00271C2C;  // 00271BB1 jnle 0x00271C2C
    W16(c.edi + 0x4u, uint16_t(0x0u));  // 00271BB3 mov word ptr [edi+0x04], 0x00
    c.ecx = R32(c.ebp + 0x23Cu);  // 00271BB9 mov ecx, [ebp+0x23C]
    if ((uint32_t(R8(c.ecx + 0x594u)) & (c.edx & 0xFF)) == 0) goto loc_00271C2C;  // 00271BC5 jz 0x00271C2C
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x7Cu)));  // 00271BC7 mov cl, byte ptr [edi+0x7C]
    if ((c.ecx & 0xFF) != 0) goto loc_00271C2C;  // 00271BCC jnz 0x00271C2C
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x5DCu)));  // 00271BCE cvtsi2ss xmm0, [eax+0x5DC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x84Cu);  // 00271BD6 mulss xmm0, [eax+0x84C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00271BDE mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x78u);  // 00271BE6 addss xmm0, [edi+0x78]
    W32(c.edi + 0x78u, c.xmm[0].u[0]);  // 00271BEB movss [edi+0x78], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x5DCu)));  // 00271BF0 cvtsi2ss xmm0, [eax+0x5DC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x84Cu);  // 00271BF8 mulss xmm0, [eax+0x84C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB88u);  // 00271C00 mulss xmm0, [0x0083EB88]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95F648u);  // 00271C08 addss xmm0, [0x0095F648]
    W32(0x95F648u, c.xmm[0].u[0]);  // 00271C10 movss [0x0095F648], xmm0
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x5DCu)));  // 00271C18 mov dx, word ptr [eax+0x5DC]
    c.esi = c.ebp;  // 00271C1F mov esi, ebp
    c.eax = c.ebx;  // 00271C21 mov eax, ebx
    W16(c.edi + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 00271C23 mov word ptr [edi+0x04], dx
    CallAt(c, 0x002712A0, 0x00271C2C);  // 00271C27 call 0x002712A0
loc_00271C2C:
    c.edi = Pop(c);  // 00271C2C pop edi
    c.esi = Pop(c);  // 00271C2D pop esi
    c.ebp = Pop(c);  // 00271C2E pop ebp
    return Ret(c);  // 00271C2F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00271B60) { decomp::exact::Turret_UpdateFire(ctx); }

// the turret in eax, the user on the stack
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// the used turret follows its user's view: each of pitch and yaw (the client's +0x9c against the turret's +0x150)
// is kept within the turret info's limits (+0x2c min, +0x34 max) and turns from the turret's angles (+0x90) by at
// most the frame's turn (0x008ddaa0 times 0x0083ed04); the client +0x464 = 1, +0x468 = the turret's number; flag
// 0x800 of the info's +2 moves to the entity's +0x10 bit 8; when held back the user's view is set back
// (0x0024ebf0); then 0x00288df0; eax as the game leaves it
static void Turret_TrackUserView(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 0026CE50 sub esp, 0x30
    Push(c, c.ebx);  // 0026CE53 push ebx
    Push(c, c.ebp);  // 0026CE54 push ebp
    Push(c, c.esi);  // 0026CE55 push esi
    Push(c, c.edi);  // 0026CE56 push edi
    c.edi = c.eax;  // 0026CE57 mov edi, eax
    c.eax = R32(c.esp + 0x44u);  // 0026CE59 mov eax, [esp+0x44]
    c.esi = R32(c.edi + 0x24Cu);  // 0026CE5D mov esi, [edi+0x24C]
    c.ecx = R32(c.eax + 0x23Cu);  // 0026CE63 mov ecx, [eax+0x23C]
    W32(c.ecx + 0x464u, 0x1u);  // 0026CE69 mov dword ptr [ecx+0x464], 0x01
    c.ecx = R32(c.edi + 0x224u);  // 0026CE73 mov ecx, [edi+0x224]
    c.edx = R32(c.eax + 0x23Cu);  // 0026CE79 mov edx, [eax+0x23C]
    W32(c.edx + 0x468u, c.ecx);  // 0026CE7F mov [edx+0x468], ecx
    LoadSS(c, 0, R32(0x8DDAA0u));  // 0026CE85 movss xmm0, dword ptr [0x008DDAA0]
    c.ebx = R32(c.eax + 0x23Cu);  // 0026CE8D mov ebx, [eax+0x23C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED04u);  // 0026CE93 mulss xmm0, [0x0083ED04]
    c.ecx = 0u;  // 0026CE9B xor ecx, ecx
    W32(c.esp + 0x30u, c.esi);  // 0026CE9D mov [esp+0x30], esi
    c.esi = c.esi + 0x2Cu;  // 0026CEA1 add esi, 0x2C
    W32(c.esp + 0x18u, c.ecx);  // 0026CEA4 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.ecx);  // 0026CEA8 mov [esp+0x14], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0026CEAC movss [esp+0x1C], xmm0
    c.ebp = c.edi + 0x90u;  // 0026CEB2 lea ebp, [edi+0x90]
    c.ebx = c.ebx + 0x9Cu;  // 0026CEB8 add ebx, 0x9C
    c.edi = c.edi;  // 0026CEBE mov edi, edi
loc_0026CEC0:
    c.ecx = R32(c.ebx);  // 0026CEC0 mov ecx, [ebx]
    c.eax = R32(c.ebp + 0xC0u);  // 0026CEC2 mov eax, [ebp+0xC0]
    W32(c.esp + 0x20u, c.ecx);  // 0026CEC8 mov [esp+0x20], ecx
    x87_push(c, double(F(c.esp + 0x20u)));  // 0026CECC fld [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0026CED0 mov [esp+0x24], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0026CED4 fsub [esp+0x24]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0026CED8 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0026CEE3);  // 0026CEDE call 0x0033ACDA
    FstpF(c, c.esp + 0x10u);  // 0026CEE3 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CEE7 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 0026CEEB fstp [esp+0x10]
    x87_push(c, double(F(0x83EB60u)));  // 0026CEEF fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0026CEF5 movss xmm0, dword ptr [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CEFB fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026CEFF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026CF01 fstp st0
    if (da > db) {  // 0026CF03 jbe 0x0026CF0D
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0026CF05 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0026CF0D movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0026CF18 jbe 0x0026CF22
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0026CF1A addss xmm0, [0x0083EBCC]
    }
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x8u);
    c.eax = R32(c.esp + 0x14u);  // 0026CF26 mov eax, [esp+0x14]
    W32(c.esp + c.eax * 4 + 0x34u, c.xmm[0].u[0]);  // 0026CF2A movss [esp+eax*4+0x34], xmm0
    if (fa > fb) {  // 0026CF30 jbe 0x0026CF3B
        c.edx = R32(c.esi + 0x8u);  // 0026CF32 mov edx, [esi+0x08]
        W32(c.esp + c.eax * 4 + 0x34u, c.edx);  // 0026CF35 mov [esp+eax*4+0x34], edx
        goto loc_0026CF4A;  // 0026CF39 jmp 0x0026CF4A
    }
    LoadSS(c, 1, R32(c.esi));  // 0026CF3B movss xmm1, dword ptr [esi]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0026CF52;  // 0026CF42 jbe 0x0026CF52
    c.ecx = R32(c.esi);  // 0026CF44 mov ecx, [esi]
    W32(c.esp + c.eax * 4 + 0x34u, c.ecx);  // 0026CF46 mov [esp+eax*4+0x34], ecx
loc_0026CF4A:
    W32(c.esp + 0x18u, 0x1u);  // 0026CF4A mov dword ptr [esp+0x18], 0x01
loc_0026CF52:
    c.eax = R32(c.esp + c.eax * 4 + 0x34u);  // 0026CF52 mov eax, [esp+eax*4+0x34]
    c.edx = R32(c.ebp);  // 0026CF56 mov edx, [ebp]
    W32(c.esp + 0x28u, c.eax);  // 0026CF59 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 0026CF5D fld [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 0026CF61 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0026CF65 fsub [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0026CF69 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0026CF74);  // 0026CF6F call 0x0033ACDA
    FstpF(c, c.esp + 0x10u);  // 0026CF74 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CF78 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 0026CF7C fstp [esp+0x10]
    x87_push(c, double(F(0x83EB60u)));  // 0026CF80 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0026CF86 movss xmm0, dword ptr [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CF8C fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026CF90 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026CF92 fstp st0
    if (da > db) {  // 0026CF94 jbe 0x0026CFA4
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0026CF96 subss xmm0, [0x0083EBCC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026CF9E movss [esp+0x10], xmm0
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0026CFA4 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0026CFAF jbe 0x0026CFBF
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0026CFB1 addss xmm0, [0x0083EBCC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026CFB9 movss [esp+0x10], xmm0
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CFBF fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0026CFC3 fabs
    FstpF(c, c.esp + 0x10u);  // 0026CFC5 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026CFC9 fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0026CFCD fld [esp+0x1C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0026CFD1 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026CFD3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026CFD5 fstp st0
    if (!(da > db)) goto loc_0026D016;  // 0026CFD7 jbe 0x0026D016
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x18u, 0x1u);  // 0026CFE0 mov dword ptr [esp+0x18], 0x01
    if (fa > fb) {  // 0026CFE8 jbe 0x0026D001
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0026CFEA movss xmm0, dword ptr [esp+0x1C]
        c.ecx = R32(c.esp + 0x14u);  // 0026CFF0 mov ecx, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp);  // 0026CFF4 addss xmm0, [ebp]
        W32(c.esp + c.ecx * 4 + 0x34u, c.xmm[0].u[0]);  // 0026CFF9 movss [esp+ecx*4+0x34], xmm0
        goto loc_0026D016;  // 0026CFFF jmp 0x0026D016
    }
    LoadSS(c, 0, R32(c.ebp));  // 0026D001 movss xmm0, dword ptr [ebp]
    c.edx = R32(c.esp + 0x14u);  // 0026D006 mov edx, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0026D00A subss xmm0, [esp+0x1C]
    W32(c.esp + c.edx * 4 + 0x34u, c.xmm[0].u[0]);  // 0026D010 movss [esp+edx*4+0x34], xmm0
loc_0026D016:
    c.eax = R32(c.esp + 0x14u);  // 0026D016 mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 0026D01A inc eax
    c.ebx = c.ebx + 0x4u;  // 0026D01B add ebx, 0x04
    c.esi = c.esi + 0x4u;  // 0026D01E add esi, 0x04
    c.ebp = c.ebp + 0x4u;  // 0026D021 add ebp, 0x04
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x14u, c.eax);  // 0026D027 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0026CEC0;  // 0026D02B jl 0x0026CEC0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0026D031 movss xmm0, dword ptr [esp+0x34]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0026D037 movss xmm1, dword ptr [esp+0x38]
    c.xmm[2] = X86Xmm{};  // 0026D03D xorps xmm2, xmm2
    c.ecx = R32(c.esp + 0x30u);  // 0026D040 mov ecx, [esp+0x30]
    W32(c.edi + 0x90u, c.xmm[0].u[0]);  // 0026D044 movss [edi+0x90], xmm0
    W32(c.edi + 0x94u, c.xmm[1].u[0]);  // 0026D04C movss [edi+0x94], xmm1
    c.eax = 0u;  // 0026D054 xor eax, eax
    W32(c.edi + 0x98u, c.xmm[2].u[0]);  // 0026D056 movss [edi+0x98], xmm2
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));  // 0026D05E mov ax, word ptr [ecx+0x02]
    if ((((c.eax >> 8) & 0xFF) & 0x8u) != 0) {  // 0026D065 jz 0x0026D074
        c.eax = c.eax & 0xF7FFu;  // 0026D067 and eax, 0xF7FF
        W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 0026D06C mov word ptr [ecx+0x02], ax
        W32(c.edi + 0x10u, R32(c.edi + 0x10u) ^ 0x8u);  // 0026D070 xor dword ptr [edi+0x10], 0x08
    }
    c.eax = R32(c.esp + 0x18u);  // 0026D074 mov eax, [esp+0x18]
    if (c.eax != 0) {  // 0026D07A jz 0x0026D0B3
        LoadSS(c, 3, R32(c.edi + 0x150u));  // 0026D07C movss xmm3, dword ptr [edi+0x150]
        c.edx = R32(c.esp + 0x44u);  // 0026D084 mov edx, [esp+0x44]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 0026D088 addss xmm3, xmm0
        LoadSS(c, 0, R32(c.edi + 0x154u));  // 0026D08C movss xmm0, dword ptr [edi+0x154]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026D094 addss xmm0, xmm1
        c.eax = c.esp + 0x34u;  // 0026D098 lea eax, [esp+0x34]
        W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0026D09C movss [esp+0x34], xmm3
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026D0A2 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0026D0A8 movss [esp+0x3C], xmm2
        CallAt(c, 0x0024EBF0, 0x0026D0B3);  // 0026D0AE call 0x0024EBF0
    }
    SetLow8(c.edx, 0x1u);  // 0026D0B3 mov dl, 0x01
    CallAt(c, 0x00288DF0, 0x0026D0BA);  // 0026D0B5 call 0x00288DF0
    c.edi = Pop(c);  // 0026D0BA pop edi
    c.esi = Pop(c);  // 0026D0BB pop esi
    c.ebp = Pop(c);  // 0026D0BC pop ebp
    c.ebx = Pop(c);  // 0026D0BD pop ebx
    c.esp = c.esp + 0x30u;  // 0026D0BE add esp, 0x30
    return Ret(c);  // 0026D0C1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0026CE50) { decomp::exact::Turret_TrackUserView(ctx); }

// the value in xmm0, the goal in xmm3; the rate and the frame time on the stack
DECOMP_FUNC(00249F00) {
    decomp::Vehicle_ApproachProportional(ctx);
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0, the goal in xmm3; the rate on the stack
DECOMP_FUNC(00249F60) {
    decomp::Vehicle_ApproachAtRate(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the angles in ecx
DECOMP_FUNC(00249EB0) {
    decomp::Vehicle_GetBodyRock(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(00248850) {
    ctx.eax = decomp::Vehicle_HasDefType1(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00248E10) {
    ctx.eax = decomp::G_EntityWeaponRecordFlag(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the other in ecx
DECOMP_FUNC(00247AD0) {
    ctx.eax = decomp::G_CheckOtherClientField100(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the means of death on the stack
DECOMP_FUNC(00248620) {
    ctx.eax = decomp::Vehicle_TakesDamageFromMod(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the segment in edi
DECOMP_FUNC(00247D50) {
    decomp::VehPath_GetFlagBlend(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the vehicle on the stack (ret 4)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Vehicle_InitWheelTags: the vehicle's eight wheel bones (+0..+0x1c) found by the names at 0x008db414 in its model
// (the entity +0x440, its model +0x22c); for each found one the model's matrix of that wheel's number (0x00237cd0,
// 12 words then 4 more) kept as a 4x4 at +0x220 + wheel * 0x40, the game's copy shifting its rows by one word
static void Vehicle_InitWheelTags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00226720 push ebp
    c.ebp = c.esp;  // 00226721 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00226723 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00226726 sub esp, 0x54
    Push(c, c.ebx);  // 00226729 push ebx
    Push(c, c.esi);  // 0022672A push esi
    Push(c, c.edi);  // 0022672B push edi
    c.edi = R32(c.ebp + 0x8u);  // 0022672C mov edi, [ebp+0x08]
    c.ebx = 0x8DB414u;  // 0022672F mov ebx, 0x8DB414
    c.esi = c.edi;  // 00226734 mov esi, edi
    c.ebx = c.ebx - c.edi;  // 00226736 sub ebx, edi
    W32(c.esp + 0x14u, 0x8u);  // 00226738 mov dword ptr [esp+0x14], 0x08
loc_00226740:
    c.eax = R32(c.edi + 0x440u);  // 00226740 mov eax, [edi+0x440]
    c.ecx = R32(c.ebx + c.esi * 1);  // 00226746 mov ecx, [ebx+esi*1]
    c.eax = R32(c.eax + 0x22Cu);  // 00226749 mov eax, [eax+0x22C]
    Push(c, c.ecx);  // 0022674F push ecx
    Push(c, c.eax);  // 00226750 push eax
    CallAt(c, 0x0023A340, 0x00226756);  // 00226751 call 0x0023A340
    W32(c.esi, c.eax);  // 00226756 mov [esi], eax
    c.eax = R32(c.esp + 0x14u);  // 00226758 mov eax, [esp+0x14]
    c.esi = c.esi + 0x4u;  // 0022675C add esi, 0x04
    c.eax = c.eax - 1u;  // 0022675F dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00226760 mov [esp+0x14], eax
    if (ua != 0) goto loc_00226740;  // 00226764 jnz 0x00226740
    c.eax = 0u;  // 00226766 xor eax, eax
    W32(c.esp + 0x14u, c.eax);  // 00226768 mov [esp+0x14], eax
    c.ebx = c.edi + 0x240u;  // 0022676C lea ebx, [edi+0x240]
loc_00226772:
    if (int32_t(R32(c.edi + c.eax * 4)) >= int32_t(0x0u)) {  // 00226776 jl 0x00226813
        c.edx = R32(c.edi + 0x440u);  // 0022677C mov edx, [edi+0x440]
        Push(c, c.eax);  // 00226782 push eax
        c.eax = R32(c.edx + 0x22Cu);  // 00226783 mov eax, [edx+0x22C]
        Push(c, c.eax);  // 00226789 push eax
        CallAt(c, 0x00237CD0, 0x0022678F);  // 0022678A call 0x00237CD0
        c.esi = c.eax;  // 0022678F mov esi, eax
        c.ecx = 0x9u;  // 00226791 mov ecx, 0x09
        c.edi = c.esp + 0x3Cu;  // 00226796 lea edi, [esp+0x3C]
        x86_rep_movs(c, kernel::g_base, 4);  // 0022679A rep movsd
        c.ecx = R32(c.esp + 0x3Cu);  // 0022679C mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 002267A0 mov edx, [esp+0x40]
        c.edi = R32(c.ebp + 0x8u);  // 002267A4 mov edi, [ebp+0x08]
        W32(c.esp + 0x18u, c.ecx);  // 002267A7 mov [esp+0x18], ecx
        c.ecx = R32(c.esp + 0x44u);  // 002267AB mov ecx, [esp+0x44]
        W32(c.esp + 0x1Cu, c.edx);  // 002267AF mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x48u);  // 002267B3 mov edx, [esp+0x48]
        W32(c.esp + 0x20u, c.ecx);  // 002267B7 mov [esp+0x20], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 002267BB mov ecx, [esp+0x4C]
        W32(c.esp + 0x24u, c.edx);  // 002267BF mov [esp+0x24], edx
        c.edx = R32(c.esp + 0x50u);  // 002267C3 mov edx, [esp+0x50]
        W32(c.esp + 0x28u, c.ecx);  // 002267C7 mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0x54u);  // 002267CB mov ecx, [esp+0x54]
        W32(c.esp + 0x2Cu, c.edx);  // 002267CF mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0x58u);  // 002267D3 mov edx, [esp+0x58]
        W32(c.esp + 0x30u, c.ecx);  // 002267D7 mov [esp+0x30], ecx
        c.ecx = R32(c.esp + 0x5Cu);  // 002267DB mov ecx, [esp+0x5C]
        W32(c.esp + 0x34u, c.edx);  // 002267DF mov [esp+0x34], edx
        c.edx = c.esp + 0x18u;  // 002267E3 lea edx, [esp+0x18]
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002267E7 movups xmm0, [edx]
        { uint32_t ea = (uint32_t)(c.ebx + 0xFFFFFFE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002267EA movups [ebx-0x20], xmm0
        W32(c.esp + 0x38u, c.ecx);  // 002267EE mov [esp+0x38], ecx
        c.ecx = c.esp + 0x24u;  // 002267F2 lea ecx, [esp+0x24]
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002267F6 movups xmm0, [ecx]
        { uint32_t ea = (uint32_t)(c.ebx + 0xFFFFFFF0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002267F9 movups [ebx-0x10], xmm0
        c.edx = c.esp + 0x30u;  // 002267FD lea edx, [esp+0x30]
        { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226801 movups xmm0, [edx]
        { uint32_t ea = (uint32_t)(c.ebx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226804 movups [ebx], xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226807 movups xmm0, [eax+0x24]
        c.eax = R32(c.esp + 0x14u);  // 0022680B mov eax, [esp+0x14]
        { uint32_t ea = (uint32_t)(c.ebx + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022680F movups [ebx+0x10], xmm0
    }
    c.eax = c.eax + 1u;  // 00226813 inc eax
    c.ebx = c.ebx + 0x40u;  // 00226814 add ebx, 0x40
    ua = c.eax; ub = 0x8u;
    W32(c.esp + 0x14u, c.eax);  // 0022681A mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00226772;  // 0022681E jl 0x00226772
    c.edi = Pop(c);  // 00226824 pop edi
    c.esi = Pop(c);  // 00226825 pop esi
    c.ebx = Pop(c);  // 00226826 pop ebx
    c.esp = c.ebp;  // 00226827 mov esp, ebp
    c.ebp = Pop(c);  // 00226829 pop ebp
    return Ret(c, 0x4);  // 0022682A ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00226720) { decomp::exact::Vehicle_InitWheelTags(ctx); }
// the entity and the target angles on the stack, usespeed in edx
namespace decomp::exact {
// Turret_UpdateTargetAngles: a turret's angles (+0x90 pitch and yaw, +0x98 the pitch offset first added in) turned
// toward the target angles at most by its speeds a frame (the frame time 0x008ddaa0): with usespeed the weapon def's
// pitch and yaw speeds (+0x828, +0x82c; the pitch speed scaled by 0x0083ec9c past the pitch 0x0083eed0, else both by
// 0x0083eb24 unless the turret's owner +0xc has a record +0x244 without +0x30), else 0x0083ef08 for both; a turret with
// both flags 0x300 in +2 turns its pitch at least at 0x0083ebcc. The pitch offset is then taken back out of the turned
// pitch, within the pitch speed. When nothing was held back by a speed the turret is notified (0x0097a834) and 1
// returned, else 0. The game keeps the last difference in the entity's argument slot (ent_slot)
static void Turret_UpdateTargetAngles(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.esp + 0x4u);  // 0024E300 mov eax, [esp+0x04]
    c.esp = c.esp - 0x20u;  // 0024E304 sub esp, 0x20
    if (c.eax == 0) goto loc_0024E5A9;  // 0024E309 jz 0x0024E5A9
    c.ecx = R32(c.eax + 0x24Cu);  // 0024E30F mov ecx, [eax+0x24C]
    if (c.ecx == 0) goto loc_0024E5A9;  // 0024E317 jz 0x0024E5A9
    ua = c.edx;
    LoadSS(c, 0, R32(c.eax + 0x90u));  // 0024E31F movss xmm0, dword ptr [eax+0x90]
    Push(c, c.ebx);  // 0024E327 push ebx
    Push(c, c.ebp);  // 0024E328 push ebp
    Push(c, c.esi);  // 0024E329 push esi
    c.esi = c.eax + 0x90u;  // 0024E32A lea esi, [eax+0x90]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0024E330 movss [esp+0x14], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x98u);  // 0024E336 addss xmm0, [eax+0x98]
    Push(c, c.edi);  // 0024E33E push edi
    W32(c.esp + 0x10u, 0x1u);  // 0024E33F mov dword ptr [esp+0x10], 0x01
    W32(c.esi, c.xmm[0].u[0]);  // 0024E347 movss [esi], xmm0
    if (ua != 0) {  // 0024E34B jz 0x0024E3D6
        c.eax = uint32_t(R8(c.eax + 0x3u));  // 0024E351 movzx eax, byte ptr [eax+0x03]
        c.edx = R32(0x95F4D8u);  // 0024E355 mov edx, [0x0095F4D8]
        c.eax = R32(c.edx + c.eax * 4);  // 0024E35B mov eax, [edx+eax*4]
        LoadSS(c, 0, R32(c.eax + 0x828u));  // 0024E35E movss xmm0, dword ptr [eax+0x828]
        LoadSS(c, 1, R32(c.eax + 0x82Cu));  // 0024E366 movss xmm1, dword ptr [eax+0x82C]
        c.eax = R32(c.esi);  // 0024E36E mov eax, [esi]
        W32(c.esp + 0x14u, c.eax);  // 0024E370 mov [esp+0x14], eax
        x87_push(c, double(F(c.esp + 0x14u)));  // 0024E374 fld [esp+0x14]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0024E378 movss [esp+0x28], xmm0
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0024E37E fabs
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0024E380 movss [esp+0x2C], xmm1
        FstpF(c, c.esp + 0x14u);  // 0024E386 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 0024E38A fld [esp+0x14]
        x87_push(c, double(F(0x83EED0u)));  // 0024E38E fld [0x0083EED0]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0024E394 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024E396 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E398 fstp st0
        if (da > db) {  // 0024E39A jbe 0x0024E3A6
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC9Cu);  // 0024E39C mulss xmm0, [0x0083EC9C]
            goto loc_0024E3E4;  // 0024E3A4 jmp 0x0024E3E4
        }
        c.eax = R32(c.ecx + 0xCu);  // 0024E3A6 mov eax, [ecx+0x0C]
        if (c.eax != 0) {  // 0024E3AB jz 0x0024E3BE
            c.eax = R32(c.eax + 0x244u);  // 0024E3AD mov eax, [eax+0x244]
            if (c.eax == 0) goto loc_0024E3EA;  // 0024E3B5 jz 0x0024E3EA
            c.edx = R32(c.eax + 0x30u);  // 0024E3B7 mov edx, [eax+0x30]
            if (c.edx == 0) goto loc_0024E3EA;  // 0024E3BC jz 0x0024E3EA
        }
        LoadSS(c, 2, R32(0x83EB24u));  // 0024E3BE movss xmm2, dword ptr [0x0083EB24]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0024E3C6 mulss xmm1, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0024E3CA mulss xmm0, xmm2
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0024E3CE movss [esp+0x2C], xmm1
        goto loc_0024E3E4;  // 0024E3D4 jmp 0x0024E3E4
    }
    LoadSS(c, 0, R32(0x83EF08u));  // 0024E3D6 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0024E3DE movss [esp+0x2C], xmm0
loc_0024E3E4:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0024E3E4 movss [esp+0x28], xmm0
loc_0024E3EA:
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));  // 0024E3EA mov ax, word ptr [ecx+0x02]
    if ((((c.eax >> 8) & 0xFF) & 0x2u) == 0) goto loc_0024E40B;  // 0024E3F1 jz 0x0024E40B
    if ((((c.eax >> 8) & 0xFF) & 0x1u) == 0) goto loc_0024E40B;  // 0024E3F6 jz 0x0024E40B
    LoadSS(c, 1, R32(0x83EBCCu));  // 0024E3F8 movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024E40B;  // 0024E403 jbe 0x0024E40B
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0024E405 movss [esp+0x28], xmm1
loc_0024E40B:
    c.ebp = R32(c.esp + 0x38u);  // 0024E40B mov ebp, [esp+0x38]
    c.ecx = c.esp + 0x28u;  // 0024E40F lea ecx, [esp+0x28]
    c.edi = 0u;  // 0024E413 xor edi, edi
    c.ebx = c.esi;  // 0024E415 mov ebx, esi
    c.ebp = c.ebp - c.ecx;  // 0024E417 sub ebp, ecx
    c.esp = c.esp;  // 0024E419 lea esp, [esp]
loc_0024E420:
    c.edx = R32(c.ebx);  // 0024E420 mov edx, [ebx]
    LoadSS(c, 0, R32(c.esp + c.edi * 4 + 0x28u));  // 0024E422 movss xmm0, dword ptr [esp+edi*4+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8DDAA0u);  // 0024E428 mulss xmm0, [0x008DDAA0]
    c.eax = c.ebp + c.edi * 4;  // 0024E430 lea eax, [ebp+edi*4]
    c.ecx = R32(c.esp + c.eax * 1 + 0x28u);  // 0024E434 mov ecx, [esp+eax*1+0x28]
    W32(c.esp + 0x1Cu, c.ecx);  // 0024E438 mov [esp+0x1C], ecx
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0024E43C fld [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 0024E440 mov [esp+0x20], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024E444 fsub [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0024E448 movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0024E44E fld [0x0083ED40]
    W32(c.esp + c.edi * 4 + 0x28u, c.xmm[0].u[0]);  // 0024E454 movss [esp+edi*4+0x28], xmm0
    CallAt(c, 0x0033ACDA, 0x0024E45F);  // 0024E45A call 0x0033ACDA
    FstpF(c, c.esp + 0x14u);  // 0024E45F fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0024E463 fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 0024E467 fstp [esp+0x14]
    x87_push(c, double(F(0x83EB60u)));  // 0024E46B fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0024E471 movss xmm0, dword ptr [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0024E477 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024E47B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E47D fstp st0
    if (da > db) {  // 0024E47F jbe 0x0024E489
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0024E481 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0024E489 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0024E494 jbe 0x0024E49E
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0024E496 addss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0024E49E movss xmm2, dword ptr [esp+0x24]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 0024E4A7 jbe 0x0024E4AE
        c.xmm[0] = c.xmm[2];  // 0024E4A9 movaps xmm0, xmm2
        goto loc_0024E4BD;  // 0024E4AC jmp 0x0024E4BD
    }
    c.xmm[1] = X86Xmm{};  // 0024E4AE xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0024E4B1 subss xmm1, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0024E4C5;  // 0024E4B8 jbe 0x0024E4C5
    c.xmm[0] = c.xmm[1];  // 0024E4BA movaps xmm0, xmm1
loc_0024E4BD:
    W32(c.esp + 0x10u, 0x0u);  // 0024E4BD mov dword ptr [esp+0x10], 0x00
loc_0024E4C5:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx);  // 0024E4C5 addss xmm0, [ebx]
    W32(c.ebx, c.xmm[0].u[0]);  // 0024E4C9 movss [ebx], xmm0
    c.edi = c.edi + 1u;  // 0024E4CD inc edi
    c.ebx = c.ebx + 0x4u;  // 0024E4CE add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x2u)) goto loc_0024E420;  // 0024E4D4 jl 0x0024E420
    LoadSS(c, 0, R32(c.esi));  // 0024E4DA movss xmm0, dword ptr [esi]
    c.edi = R32(c.esp + 0x34u);  // 0024E4DE mov edi, [esp+0x34]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0024E4E2 movss [esp+0x24], xmm0
    x87_push(c, double(F(c.esp + 0x24u)));  // 0024E4E8 fld [esp+0x24]
    W32(c.edi + 0x98u, c.xmm[0].u[0]);  // 0024E4EC movss [edi+0x98], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024E4F4 fsub [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0024E4F8 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0024E503);  // 0024E4FE call 0x0033ACDA
    FstpF(c, c.esp + 0x34u);  // 0024E503 fstp [esp+0x34]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0024E507 fld [esp+0x34]
    FstpF(c, c.esp + 0x34u);  // 0024E50B fstp [esp+0x34]
    x87_push(c, double(F(0x83EB60u)));  // 0024E50F fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0024E515 movss xmm0, dword ptr [esp+0x34]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0024E51B fld [esp+0x34]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024E51F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024E521 fstp st0
    if (da > db) {  // 0024E523 jbe 0x0024E52D
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0024E525 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0024E52D movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0024E538 jbe 0x0024E542
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0024E53A addss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0024E542 movss xmm2, dword ptr [esp+0x28]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 0024E54B jbe 0x0024E554
        c.ebx = 0u;  // 0024E54D xor ebx, ebx
        c.xmm[0] = c.xmm[2];  // 0024E54F movaps xmm0, xmm2
        goto loc_0024E56F;  // 0024E552 jmp 0x0024E56F
    }
    c.xmm[1] = X86Xmm{};  // 0024E554 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0024E557 subss xmm1, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0024E55E jbe 0x0024E56B
        W32(c.esp + 0x10u, 0x0u);  // 0024E560 mov dword ptr [esp+0x10], 0x00
        c.xmm[0] = c.xmm[1];  // 0024E568 movaps xmm0, xmm1
    }
    c.ebx = R32(c.esp + 0x10u);  // 0024E56B mov ebx, [esp+0x10]
loc_0024E56F:
    ua = c.ebx;
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x18u);  // 0024E571 addss xmm0, [esp+0x18]
    W32(c.esi, c.xmm[0].u[0]);  // 0024E577 movss [esi], xmm0
    LoadSS(c, 1, R32(c.edi + 0x98u));  // 0024E57B movss xmm1, dword ptr [edi+0x98]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0024E583 subss xmm1, xmm0
    W32(c.edi + 0x98u, c.xmm[1].u[0]);  // 0024E587 movss [edi+0x98], xmm1
    if (ua != 0) {  // 0024E58F jz 0x0024E59F
        c.edx = R32(0x97A834u);  // 0024E591 mov edx, [0x0097A834]
        Push(c, c.edx);  // 0024E597 push edx
        c.esi = c.edi;  // 0024E598 mov esi, edi
        CallAt(c, 0x002B75C0, 0x0024E59F);  // 0024E59A call 0x002B75C0
    }
    c.edi = Pop(c);  // 0024E59F pop edi
    c.esi = Pop(c);  // 0024E5A0 pop esi
    c.ebp = Pop(c);  // 0024E5A1 pop ebp
    c.eax = c.ebx;  // 0024E5A2 mov eax, ebx
    c.ebx = Pop(c);  // 0024E5A4 pop ebx
    c.esp = c.esp + 0x20u;  // 0024E5A5 add esp, 0x20
    return Ret(c);  // 0024E5A8 ret
loc_0024E5A9:
    c.eax = 0u;  // 0024E5A9 xor eax, eax
    c.esp = c.esp + 0x20u;  // 0024E5AB add esp, 0x20
    return Ret(c);  // 0024E5AE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024E300) { decomp::exact::Turret_UpdateTargetAngles(ctx); }
// the entity on the stack
namespace decomp::exact {
// Vehicle_CacheTags: the bones of a vehicle's model (+0x22c) kept in its vehicle record (+0x248): seven by fixed
// names (+0x2b0..+0x2c8, their hashes made the first time and kept at 0x0098bc28 down to 0x0098bc10 with bits of
// 0x0098bc2c; 0x0023aea0 finds each), then four by the names at 0x009886e8 (+0x2cc) and six by those at 0x009886f8
// (+0x2dc); -1 for each when there is no model. Returns the last one
static void Vehicle_CacheTags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0024DC70 push ecx
    Push(c, c.ebx);  // 0024DC71 push ebx
    c.ebx = R32(0x98BC2Cu);  // 0024DC72 mov ebx, [0x0098BC2C]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.ebp);  // 0024DC7B push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0024DC7C mov ebp, [esp+0x10]
    Push(c, c.esi);  // 0024DC80 push esi
    Push(c, c.edi);  // 0024DC81 push edi
    c.edi = R32(c.ebp + 0x248u);  // 0024DC82 mov edi, [ebp+0x248]
    W32(c.esp + 0x10u, c.edi);  // 0024DC88 mov [esp+0x10], edi
    if ((ua & ub) == 0) {  // 0024DC8C jnz 0x0024DCA6
        c.ebx = c.ebx | 0x1u;  // 0024DC8E or ebx, 0x01
        c.edx = 0x838A54u;  // 0024DC91 mov edx, 0x838A54
        W32(0x98BC2Cu, c.ebx);  // 0024DC96 mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DCA1);  // 0024DC9C call 0x00292FE0
        W32(0x98BC28u, c.eax);  // 0024DCA1 mov [0x0098BC28], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DCA6 mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DCAE jz 0x0024DCBD
        c.esi = R32(0x98BC28u);  // 0024DCB0 mov esi, [0x0098BC28]
        CallAt(c, 0x0023AEA0, 0x0024DCBB);  // 0024DCB6 call 0x0023AEA0
        goto loc_0024DCC0;  // 0024DCBB jmp 0x0024DCC0
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DCBD or eax, 0xFFFFFFFF
loc_0024DCC0:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.edi + 0x2B0u, c.eax);  // 0024DCC3 mov [edi+0x2B0], eax
    if ((ua & ub) == 0) {  // 0024DCC9 jnz 0x0024DCE3
        c.ebx = c.ebx | 0x2u;  // 0024DCCB or ebx, 0x02
        c.edx = 0x839FE0u;  // 0024DCCE mov edx, 0x839FE0
        W32(0x98BC2Cu, c.ebx);  // 0024DCD3 mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DCDE);  // 0024DCD9 call 0x00292FE0
        W32(0x98BC24u, c.eax);  // 0024DCDE mov [0x0098BC24], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DCE3 mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DCEB jz 0x0024DCFA
        c.esi = R32(0x98BC24u);  // 0024DCED mov esi, [0x0098BC24]
        CallAt(c, 0x0023AEA0, 0x0024DCF8);  // 0024DCF3 call 0x0023AEA0
        goto loc_0024DCFD;  // 0024DCF8 jmp 0x0024DCFD
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DCFA or eax, 0xFFFFFFFF
loc_0024DCFD:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.edi + 0x2B4u, c.eax);  // 0024DD00 mov [edi+0x2B4], eax
    if ((ua & ub) == 0) {  // 0024DD06 jnz 0x0024DD20
        c.ebx = c.ebx | 0x4u;  // 0024DD08 or ebx, 0x04
        c.edx = 0x839FD4u;  // 0024DD0B mov edx, 0x839FD4
        W32(0x98BC2Cu, c.ebx);  // 0024DD10 mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DD1B);  // 0024DD16 call 0x00292FE0
        W32(0x98BC20u, c.eax);  // 0024DD1B mov [0x0098BC20], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DD20 mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DD28 jz 0x0024DD37
        c.esi = R32(0x98BC20u);  // 0024DD2A mov esi, [0x0098BC20]
        CallAt(c, 0x0023AEA0, 0x0024DD35);  // 0024DD30 call 0x0023AEA0
        goto loc_0024DD3A;  // 0024DD35 jmp 0x0024DD3A
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DD37 or eax, 0xFFFFFFFF
loc_0024DD3A:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.edi + 0x2B8u, c.eax);  // 0024DD3D mov [edi+0x2B8], eax
    if ((ua & ub) == 0) {  // 0024DD43 jnz 0x0024DD5D
        c.ebx = c.ebx | 0x8u;  // 0024DD45 or ebx, 0x08
        c.edx = 0x83A0E0u;  // 0024DD48 mov edx, 0x83A0E0
        W32(0x98BC2Cu, c.ebx);  // 0024DD4D mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DD58);  // 0024DD53 call 0x00292FE0
        W32(0x98BC1Cu, c.eax);  // 0024DD58 mov [0x0098BC1C], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DD5D mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DD65 jz 0x0024DD74
        c.esi = R32(0x98BC1Cu);  // 0024DD67 mov esi, [0x0098BC1C]
        CallAt(c, 0x0023AEA0, 0x0024DD72);  // 0024DD6D call 0x0023AEA0
        goto loc_0024DD77;  // 0024DD72 jmp 0x0024DD77
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DD74 or eax, 0xFFFFFFFF
loc_0024DD77:
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.edi + 0x2BCu, c.eax);  // 0024DD7A mov [edi+0x2BC], eax
    if ((ua & ub) == 0) {  // 0024DD80 jnz 0x0024DD9A
        c.ebx = c.ebx | 0x10u;  // 0024DD82 or ebx, 0x10
        c.edx = 0x838A48u;  // 0024DD85 mov edx, 0x838A48
        W32(0x98BC2Cu, c.ebx);  // 0024DD8A mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DD95);  // 0024DD90 call 0x00292FE0
        W32(0x98BC18u, c.eax);  // 0024DD95 mov [0x0098BC18], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DD9A mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DDA2 jz 0x0024DDB1
        c.esi = R32(0x98BC18u);  // 0024DDA4 mov esi, [0x0098BC18]
        CallAt(c, 0x0023AEA0, 0x0024DDAF);  // 0024DDAA call 0x0023AEA0
        goto loc_0024DDB4;  // 0024DDAF jmp 0x0024DDB4
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DDB1 or eax, 0xFFFFFFFF
loc_0024DDB4:
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.edi + 0x2C0u, c.eax);  // 0024DDB7 mov [edi+0x2C0], eax
    if ((ua & ub) == 0) {  // 0024DDBD jnz 0x0024DDD7
        c.ebx = c.ebx | 0x20u;  // 0024DDBF or ebx, 0x20
        c.edx = 0x838A28u;  // 0024DDC2 mov edx, 0x838A28
        W32(0x98BC2Cu, c.ebx);  // 0024DDC7 mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DDD2);  // 0024DDCD call 0x00292FE0
        W32(0x98BC14u, c.eax);  // 0024DDD2 mov [0x0098BC14], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DDD7 mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DDDF jz 0x0024DDEE
        c.esi = R32(0x98BC14u);  // 0024DDE1 mov esi, [0x0098BC14]
        CallAt(c, 0x0023AEA0, 0x0024DDEC);  // 0024DDE7 call 0x0023AEA0
        goto loc_0024DDF1;  // 0024DDEC jmp 0x0024DDF1
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DDEE or eax, 0xFFFFFFFF
loc_0024DDF1:
    ua = (c.ebx & 0xFF); ub = 0x40u;
    W32(c.edi + 0x2C4u, c.eax);  // 0024DDF4 mov [edi+0x2C4], eax
    if ((ua & ub) == 0) {  // 0024DDFA jnz 0x0024DE14
        c.ebx = c.ebx | 0x40u;  // 0024DDFC or ebx, 0x40
        c.edx = 0x83872Cu;  // 0024DDFF mov edx, 0x83872C
        W32(0x98BC2Cu, c.ebx);  // 0024DE04 mov [0x0098BC2C], ebx
        CallAt(c, 0x00292FE0, 0x0024DE0F);  // 0024DE0A call 0x00292FE0
        W32(0x98BC10u, c.eax);  // 0024DE0F mov [0x0098BC10], eax
    }
    c.eax = R32(c.ebp + 0x22Cu);  // 0024DE14 mov eax, [ebp+0x22C]
    if (c.eax != 0) {  // 0024DE1C jz 0x0024DE2B
        c.esi = R32(0x98BC10u);  // 0024DE1E mov esi, [0x0098BC10]
        CallAt(c, 0x0023AEA0, 0x0024DE29);  // 0024DE24 call 0x0023AEA0
        goto loc_0024DE2E;  // 0024DE29 jmp 0x0024DE2E
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DE2B or eax, 0xFFFFFFFF
loc_0024DE2E:
    W32(c.edi + 0x2C8u, c.eax);  // 0024DE2E mov [edi+0x2C8], eax
    c.ebx = 0x9886E8u;  // 0024DE34 mov ebx, 0x9886E8
    c.ebp = c.edi + 0x2CCu;  // 0024DE39 lea ebp, [edi+0x2CC]
loc_0024DE40:
    c.eax = R32(c.esp + 0x18u);  // 0024DE40 mov eax, [esp+0x18]
    c.eax = R32(c.eax + 0x22Cu);  // 0024DE44 mov eax, [eax+0x22C]
    ua = c.eax;
    c.esi = R32(c.ebx);  // 0024DE4C mov esi, [ebx]
    if (ua == 0) goto loc_0024DEA2;  // 0024DE4E jz 0x0024DEA2
    if (c.esi != 0) {  // 0024DE52 jz 0x0024DE5E
        Push(c, c.esi);  // 0024DE54 push esi
        CallAt(c, 0x0023A440, 0x0024DE5A);  // 0024DE55 call 0x0023A440
        c.edi = c.eax;  // 0024DE5A mov edi, eax
        goto loc_0024DE61;  // 0024DE5C jmp 0x0024DE61
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 0024DE5E or edi, 0xFFFFFFFF
loc_0024DE61:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) == 0) {  // 0024DE68 jnz 0x0024DE86
        c.eax = R32(0x98B840u);  // 0024DE6A mov eax, [0x0098B840]
        c.eax = c.eax | 0x1u;  // 0024DE6F or eax, 0x01
        c.edx = 0x832B04u;  // 0024DE72 mov edx, 0x832B04
        W32(0x98B840u, c.eax);  // 0024DE77 mov [0x0098B840], eax
        CallAt(c, 0x00292FE0, 0x0024DE81);  // 0024DE7C call 0x00292FE0
        W32(0x98B83Cu, c.eax);  // 0024DE81 mov [0x0098B83C], eax
    }
    if (int32_t(c.edi) >= 0) goto loc_0024DE9A;  // 0024DE88 jnl 0x0024DE9A
    if (c.esi != R32(0x98B83Cu)) goto loc_0024DE9A;  // 0024DE90 jnz 0x0024DE9A
    c.edi = R32(c.esp + 0x10u);  // 0024DE92 mov edi, [esp+0x10]
    c.eax = 0u;  // 0024DE96 xor eax, eax
    goto loc_0024DEA5;  // 0024DE98 jmp 0x0024DEA5
loc_0024DE9A:
    c.eax = c.edi;  // 0024DE9A mov eax, edi
    c.edi = R32(c.esp + 0x10u);  // 0024DE9C mov edi, [esp+0x10]
    goto loc_0024DEA5;  // 0024DEA0 jmp 0x0024DEA5
loc_0024DEA2:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DEA2 or eax, 0xFFFFFFFF
loc_0024DEA5:
    W32(c.ebp, c.eax);  // 0024DEA5 mov [ebp], eax
    c.ebx = c.ebx + 0x4u;  // 0024DEA8 add ebx, 0x04
    c.ebp = c.ebp + 0x4u;  // 0024DEAB add ebp, 0x04
    if (int32_t(c.ebx) < int32_t(0x9886F8u)) goto loc_0024DE40;  // 0024DEB4 jl 0x0024DE40
    c.edi = c.edi + 0x2DCu;  // 0024DEB6 add edi, 0x2DC
    c.ebp = 0x9886F8u;  // 0024DEBC mov ebp, 0x9886F8
    W32(c.esp + 0x10u, c.edi);  // 0024DEC1 mov [esp+0x10], edi
    goto loc_0024DED0;  // 0024DEC5 jmp 0x0024DED0
loc_0024DED0:
    c.ecx = R32(c.esp + 0x18u);  // 0024DED0 mov ecx, [esp+0x18]
    c.eax = R32(c.ecx + 0x22Cu);  // 0024DED4 mov eax, [ecx+0x22C]
    ua = c.eax;
    c.ebx = R32(c.ebp);  // 0024DEDC mov ebx, [ebp]
    if (ua == 0) goto loc_0024DF4A;  // 0024DEDF jz 0x0024DF4A
    if (c.ebx != 0) {  // 0024DEE3 jz 0x0024DEED
        Push(c, c.ebx);  // 0024DEE5 push ebx
        CallAt(c, 0x0023A440, 0x0024DEEB);  // 0024DEE6 call 0x0023A440
        goto loc_0024DEF0;  // 0024DEEB jmp 0x0024DEF0
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DEED or eax, 0xFFFFFFFF
loc_0024DEF0:
    if ((uint32_t(R8(0x98B840u)) & 0x1u) != 0) goto loc_0024DF3A;  // 0024DEF7 jnz 0x0024DF3A
    W32(0x98B840u, R32(0x98B840u) | 0x1u);  // 0024DEF9 or dword ptr [0x0098B840], 0x01
    c.edx = 0u;  // 0024DF00 xor edx, edx
    c.esi = 0x832B04u;  // 0024DF02 mov esi, 0x832B04
    SetLow8(c.ecx, 0x74u);  // 0024DF07 mov cl, 0x74
    c.esp = c.esp;  // 0024DF09 lea esp, [esp]
loc_0024DF10:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_0024DF1D;  // 0024DF13 jl 0x0024DF1D
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_0024DF1D;  // 0024DF18 jnle 0x0024DF1D
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 0024DF1A add cl, 0x20
loc_0024DF1D:
    c.edi = c.edx;  // 0024DF1D mov edi, edx
    c.edx = c.edx << 5u;  // 0024DF1F shl edx, 0x05
    c.edi = c.edi >> 27u;  // 0024DF22 shr edi, 0x1B
    c.edi = c.edi | c.edx;  // 0024DF25 or edi, edx
    c.edx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0024DF27 movsx edx, cl
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 0024DF2A mov cl, byte ptr [esi+0x01]
    c.edx = c.edx ^ c.edi;  // 0024DF2D xor edx, edi
    c.esi = c.esi + 1u;  // 0024DF2F inc esi
    if ((c.ecx & 0xFF) != 0) goto loc_0024DF10;  // 0024DF32 jnz 0x0024DF10
    W32(0x98B83Cu, c.edx);  // 0024DF34 mov [0x0098B83C], edx
loc_0024DF3A:
    if (int32_t(c.eax) >= 0) goto loc_0024DF4D;  // 0024DF3C jnl 0x0024DF4D
    if (c.ebx != R32(0x98B83Cu)) goto loc_0024DF4D;  // 0024DF44 jnz 0x0024DF4D
    c.eax = 0u;  // 0024DF46 xor eax, eax
    goto loc_0024DF4D;  // 0024DF48 jmp 0x0024DF4D
loc_0024DF4A:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0024DF4A or eax, 0xFFFFFFFF
loc_0024DF4D:
    c.ecx = R32(c.esp + 0x10u);  // 0024DF4D mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0024DF51 mov [ecx], eax
    c.ebp = c.ebp + 0x4u;  // 0024DF53 add ebp, 0x04
    c.ecx = c.ecx + 0x4u;  // 0024DF56 add ecx, 0x04
    ua = c.ebp; ub = 0x988710u;
    W32(c.esp + 0x10u, c.ecx);  // 0024DF5F mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0024DED0;  // 0024DF63 jl 0x0024DED0
    c.edi = Pop(c);  // 0024DF69 pop edi
    c.esi = Pop(c);  // 0024DF6A pop esi
    c.ebp = Pop(c);  // 0024DF6B pop ebp
    c.ebx = Pop(c);  // 0024DF6C pop ebx
    c.ecx = Pop(c);  // 0024DF6D pop ecx
    return Ret(c);  // 0024DF6E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024DC70) { decomp::exact::Vehicle_CacheTags(ctx); }
namespace decomp::exact {
// BG_InitDefaultWeapon: weapon def 0 made (BG_AllocWeaponDef 0x002b5df0, index 0 in ebx, the fields at 0x008d2440)
// with the name 0x00832430 and its hash (made the first time: 0x0098bc4c, bit 1 of 0x0098bc50), the weapon count
// (0x0095f4d4) cleared, then the name at 0x00835620 passed to 0x00024820 with the callback 0x002bc7d0, as the game
// calls it: in the game's own frame, a local word made from ecx with its low byte cleared, passed both by address and
// by value, and the text as {text, length, callback} on the stack
static void BG_InitDefaultWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002C2AA0 push ecx
    Push(c, c.ebx);  // 002C2AA1 push ebx
    Push(c, c.esi);  // 002C2AA2 push esi
    Push(c, c.edi);  // 002C2AA3 push edi
    Push(c, 0x10Au);  // 002C2AA4 push 0x10A
    Push(c, 0x8D2440u);  // 002C2AA9 push 0x8D2440
    c.ebx = 0u;  // 002C2AAE xor ebx, ebx
    CallAt(c, 0x002B5DF0, 0x002C2AB5);  // 002C2AB0 call 0x002B5DF0
    SetLow8(c.ecx, uint32_t(R8(0x98BC50u)));  // 002C2AB5 mov cl, byte ptr [0x0098BC50]
    c.esi = c.eax;  // 002C2ABB mov esi, eax
    c.eax = 0x1u;  // 002C2ABD mov eax, 0x01
    c.esp = c.esp + 0x8u;  // 002C2AC2 add esp, 0x08
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.edx = 0x832430u;  // 002C2AC7 mov edx, 0x832430
    W32(c.esi + 0x8u, c.edx);  // 002C2ACC mov [esi+0x08], edx
    if ((ua & ub) == 0) {  // 002C2ACF jnz 0x002C2AE1
        W32(0x98BC50u, R32(0x98BC50u) | c.eax);  // 002C2AD1 or [0x0098BC50], eax
        CallAt(c, 0x00292FE0, 0x002C2ADC);  // 002C2AD7 call 0x00292FE0
        W32(0x98BC4Cu, c.eax);  // 002C2ADC mov [0x0098BC4C], eax
    }
    c.eax = R32(0x98BC4Cu);  // 002C2AE1 mov eax, [0x0098BC4C]
    W32(c.esi + 0x4u, c.eax);  // 002C2AE6 mov [esi+0x04], eax
    c.edx = 0x835620u;  // 002C2AE9 mov edx, 0x835620
    c.ebx = 0u;  // 002C2AEE xor ebx, ebx
    c.eax = c.edx;  // 002C2AF0 mov eax, edx
    W32(0x95F4D4u, c.ebx);  // 002C2AF2 mov [0x0095F4D4], ebx
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 002C2AF8 mov byte ptr [esp+0x0C], bl
    c.esi = 0x2BC7D0u;  // 002C2AFC mov esi, 0x2BC7D0
    c.edi = c.eax + 0x1u;  // 002C2B01 lea edi, [eax+0x01]
loc_002C2B04:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C2B04 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C2B06 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C2B04;  // 002C2B09 jnz 0x002C2B04
    c.ecx = R32(c.esp + 0xCu);  // 002C2B0B mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002C2B0F push ecx
    c.esp = c.esp - 0xCu;  // 002C2B10 sub esp, 0x0C
    c.ecx = c.esp;  // 002C2B13 mov ecx, esp
    W32(c.ecx, c.edx);  // 002C2B15 mov [ecx], edx
    c.eax = c.eax - c.edi;  // 002C2B17 sub eax, edi
    W32(c.ecx + 0x4u, c.eax);  // 002C2B19 mov [ecx+0x04], eax
    c.eax = R32(0x95F5D4u);  // 002C2B1C mov eax, [0x0095F5D4]
    c.edx = c.esp + 0x1Cu;  // 002C2B21 lea edx, [esp+0x1C]
    W32(c.ecx + 0x8u, c.esi);  // 002C2B25 mov [ecx+0x08], esi
    c.ecx = R32(0x95F638u);  // 002C2B28 mov ecx, [0x0095F638]
    Push(c, c.edx);  // 002C2B2E push edx
    c.edx = R32(c.ecx + 0x34u);  // 002C2B2F mov edx, [ecx+0x34]
    Push(c, c.eax);  // 002C2B32 push eax
    CallAt(c, 0x00024820, 0x002C2B38);  // 002C2B33 call 0x00024820
    c.edi = Pop(c);  // 002C2B38 pop edi
    c.esi = Pop(c);  // 002C2B39 pop esi
    c.ebx = Pop(c);  // 002C2B3A pop ebx
    c.ecx = Pop(c);  // 002C2B3B pop ecx
    return Ret(c);  // 002C2B3C ret
}
}  // namespace decomp::exact
DECOMP_HOOKED_FUNC(002C2AA0) { decomp::exact::BG_InitDefaultWeapon(ctx); }

// ---- from g_vehicle_input.cpp ----
// The server game's vehicles, the driver's stick: Vehicle_PlayerInputToMove, a player's movement command turned into
// the vehicle's yaw and its speed along it.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function keeps its values in xmm registers and its x87 temporaries in its own frame and argument slots the
// way the game's code does (the callees and the caller see them), so the code below works on the thread's xmm and
// x87 registers by name, in the game's order, and keeps eax, ecx, edx and ebx as the game has them at each call.
namespace decomp {
namespace {
constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kDirectSteer = 0x0095BBA4;    // nonzero: the stick steers and drives directly (no camera steering)
constexpr uint32_t kSteerRate = 0x0095F680;      // the steering rate of the last frame, degrees per second

constexpr uint32_t kDeadzone = 0x008FF004;   // the stick's dead zone (20)
constexpr uint32_t k128 = 0x0083EBE8;        // the stick's full range
constexpr uint32_t k90 = 0x0083EB64, k180 = 0x0083EB60, kMinus180 = 0x0083EBD0, k360 = 0x0083EBCC;
constexpr uint32_t k50 = 0x0083EC30, k105 = 0x0083F04C;  // the turn beyond which the vehicle backs: 50 * forward + 105
constexpr uint32_t kMsecToSec = 0x0083EB4C;  // 0.001
constexpr uint32_t kToShort = 0x0083EBD8;    // 65536 / 360
constexpr uint32_t kToDeg = 0x0083EBD4;      // 360 / 65536
constexpr uint32_t kDegToRad = 0x0083EDD8;
constexpr uint32_t kMinusOne = 0x0083EB34;
constexpr uint32_t k07 = 0x0083ED28;   // 0.7 of the top speed: below it, a hard turn slows the vehicle
constexpr uint32_t k85 = 0x0083F048;   // the turn from which the vehicle only creeps
constexpr uint32_t k08 = 0x0083EBC0, k01 = 0x0083EBF8;  // the speed factor 0.8 * ((85 - turn) / 85)^2 + 0.1

constexpr uint32_t kCrtSqrt = 0x0033ACF4;  // __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kVecToYaw = 0x002A1830;  // vectoyaw(ecx vec) -> xmm0
constexpr uint32_t kSinCos = 0x000110F0;    // SinCos(eax sin, ecx cos, radians)

uint32_t R32_g_vehicle_input(uint32_t a) { return kernel::R32(a); }
void W32_g_vehicle_input(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32(uint32_t a) { return kernel::G<float>(a); }
void WF32(uint32_t a, float v) { kernel::G<float>(a) = v; }

// movss xmm, m32: the value in the low lane, the others cleared
void Load(X86Context& c, int r, float v) {
    c.xmm[r] = {};
    c.xmm[r].f[0] = v;
}
void Zero(X86Context& c, int r) { c.xmm[r] = {}; }               // xorps xmm, xmm
void Copy(X86Context& c, int d, int s) { c.xmm[d] = c.xmm[s]; }  // movaps

// the x87 registers as the game's code uses them: fld m32, fabs, fstp m32 and the compare pair
// fcomip st0, st1; fstp st0 (true when st0 is above st1, false when below, equal or unordered: the game's jbe)
double& St(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
void Fld(X86Context& c, float v) { x87_push(c, double(v)); }
void Fabs(X86Context& c) { St(c, 0) = std::fabs(St(c, 0)); }
float Fstp(X86Context& c, uint32_t addr) {
    const float v = float(St(c, 0));
    WF32(addr, v);
    x87_pop(c);
    return v;
}
bool AbovePop2(X86Context& c) {
    const bool above = St(c, 0) > St(c, 1);
    x87_pop(c);
    x87_pop(c);
    return above;
}

// a call from the game's frame: the arguments pushed below `esp`, the game's return address, the registers as the
// caller set them in c; the callee leaves eax, ecx, edx, the xmm and the x87 registers as it does
void FrameCall(X86Context& c, uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_g_vehicle_input(c.esp, *--p);
    }
    c.esp -= 4;
    W32_g_vehicle_input(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// One stick axis (the command's byte at `cmd`) as -1..1 into `out`: zero inside the dead zone, else
// sign * (|v| - 20) / (128 - 20), worked on the x87 through the argument slot `tmp` and the local `v_slot`.
// al takes the byte (eax keeps its upper bytes), ecx the byte widened; edx and eax as the game's code leaves them.
void StickAxis(X86Context& c, uint32_t cmd, uint32_t tmp, uint32_t v_slot, uint32_t out, bool clear_bl) {
    float& x1 = c.xmm[1].f[0];
    c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(cmd);
    const int8_t b = int8_t(c.eax);
    c.ecx = uint32_t(int32_t(b));
    x1 = float(int32_t(c.ecx));
    WF32(tmp, x1);
    if (clear_bl) c.ebx &= 0xFFFFFF00u;
    Fld(c, F32(tmp));
    WF32(v_slot, x1);
    Fabs(c);
    Fstp(c, tmp);
    Fld(c, F32(tmp));
    Fld(c, g(kDeadzone));
    if (AbovePop2(c)) {  // inside the dead zone: xmm0 (zero)
        W32_g_vehicle_input(out, c.xmm[0].u[0]);
        return;
    }
    if (b > 0) {
        W32_g_vehicle_input(tmp, 1);
    } else {
        c.edx = (b >= 0 ? 1u : 0u) - 1u;  // xor edx, edx; setnl dl; dec edx
        W32_g_vehicle_input(tmp, c.edx);
    }
    c.eax = R32_g_vehicle_input(v_slot);
    W32_g_vehicle_input(v_slot, c.eax);
    Fld(c, F32(v_slot));
    Fabs(c);
    Fstp(c, v_slot);
    Fld(c, F32(v_slot));
    St(c, 0) = X87(St(c, 0) - double(g(kDeadzone)));
    Fld(c, g(k128));
    St(c, 0) = X87(St(c, 0) - double(g(kDeadzone)));
    St(c, 1) = X87(St(c, 1) / St(c, 0));  // fdivp st1, st0
    x87_pop(c);
    x87_push(c, double(int32_t(R32_g_vehicle_input(tmp))));  // fild: the sign
    Fstp(c, tmp);
    St(c, 0) = X87(St(c, 0) * double(F32(tmp)));
    Fstp(c, out);
}
}  // namespace

// Vehicle_PlayerInputToMove(eax vehicle entity; cmd, msec). The stick (the command's forward and right bytes, each
// -1..1 past the dead zone) asks for a heading and a speed. With direct steering ([0x95BBA4] set) the right stick
// turns at the def's top turn rate (+0x4c) and forward drives at its top speed (+0x44). Otherwise the heading is the
// stick's direction from the driver's view yaw (the entity of the handle at +0x1a0, its client's +0xa0), the turn the
// difference from the vehicle's yaw (slot +0xe4) wrapped to -180..180; beyond 50 * forward + 105 degrees the vehicle
// backs (the turn reversed by 180, the speed negated); the speed asked is the top speed times the stick's length,
// cut while below 0.7 of the top speed and turning hard. The steering rate ([0x95F680]) moves toward the turn by at
// most the def's +0x50 per second and stays within +-0x4c; the yaw (+0xe4) and +0x294 step by it, as shorts; the
// speed along the new heading (the old velocity's, signed) moves toward the one asked by at most +0x48 per second;
// the velocity (+0x100, +0x104) is that speed along the yaw.
void Vehicle_PlayerInputToMove(X86Context& c, uint32_t ent) {
    float &x0 = c.xmm[0].f[0], &x1 = c.xmm[1].f[0], &x2 = c.xmm[2].f[0], &x3 = c.xmm[3].f[0];
    float &x4 = c.xmm[4].f[0], &x5 = c.xmm[5].f[0], &x6 = c.xmm[6].f[0];

    // the frame: sub esp, 0x18; push ebx, ebp, esi, edi (F: esp after them; the argument slots at F+0x2c, F+0x30)
    const uint32_t entry = c.esp;
    const uint32_t F = entry - 0x28;
    const uint32_t cmd = R32_g_vehicle_input(entry + 4);
    const uint32_t view_yaw = F + 0x10, stick = F + 0x14, limit = F + 0x18, dt_slot = F + 0x1C;
    const uint32_t right = F + 0x20, forward = F + 0x24, a0 = F + 0x2C, a1 = F + 0x30;
    Zero(c, 0);
    W32_g_vehicle_input(entry - 0x1C, c.ebx);
    W32_g_vehicle_input(entry - 0x20, c.ebp);
    c.ebp = cmd;
    W32_g_vehicle_input(entry - 0x24, c.esi);
    const uint32_t veh = R32_g_vehicle_input(ent + 0x248);
    c.esi = veh;
    c.ecx = uint32_t(int32_t(kernel::G<int16_t>(veh + 0x178)));
    W32_g_vehicle_input(entry - 0x28, c.edi);
    const uint32_t def = R32_g_vehicle_input(kVehicleDefs + c.ecx * 4);
    c.edi = def;

    // the driver's view yaw, when the handle at +0x1a0 names a live entity
    c.ecx = R32_g_vehicle_input(ent + 0x1A0);
    c.eax = c.ecx & 0xFFF;
    W32_g_vehicle_input(view_yaw, c.xmm[0].u[0]);
    if (int32_t(c.eax) < 0x540) {
        c.ebx = R32_g_vehicle_input(kEntityHandles + 4 + c.eax * 8);
        c.edx = c.ecx >> 12;
        if (c.edx == c.ebx) {
            c.edx = R32_g_vehicle_input(kEntityHandles + c.eax * 8);
            if (c.edx != 0) {
                // G_EntityFromHandle again, inlined: the same entity
                c.eax = c.ecx & 0xFFF;
                c.edx = 0;
                if (int32_t(c.eax) < 0x540) {
                    c.ebx = R32_g_vehicle_input(kEntityHandles + 4 + c.eax * 8);
                    c.ecx >>= 12;
                    if (c.ecx == c.ebx) c.edx = R32_g_vehicle_input(kEntityHandles + c.eax * 8);
                }
                c.eax = R32_g_vehicle_input(c.edx + 0x23C);
                Load(c, 1, F32(c.eax + 0xA0));
                W32_g_vehicle_input(view_yaw, c.xmm[1].u[0]);
            }
        }
    }

    // the stick: right (byte 1) and forward (byte 0), its length and its direction from the view
    StickAxis(c, cmd + 1, a0, stick, right, true);
    StickAxis(c, cmd, a0, stick, forward, false);
    Fld(c, F32(forward));
    St(c, 0) = X87(St(c, 0) * double(F32(forward)));
    Fld(c, F32(right));
    St(c, 0) = X87(St(c, 0) * double(F32(right)));
    St(c, 1) = X87(St(c, 1) + St(c, 0));  // faddp
    x87_pop(c);
    Fstp(c, a0);
    Fld(c, F32(a0));
    FrameCall(c, F, 0x00254229, kCrtSqrt, {});
    Fstp(c, a0);
    Fld(c, F32(a0));
    c.ecx = right;
    Fstp(c, stick);
    FrameCall(c, F, 0x0025423E, kVecToYaw, {});

    // the turn asked
    c.eax = R32_g_vehicle_input(kDirectSteer);
    Zero(c, 4);
    x0 = x0 + F32(view_yaw);
    x0 = x0 - g(k90);
    Load(c, 3, g(k180));
    Copy(c, 1, 4);
    W32_g_vehicle_input(a0, c.xmm[1].u[0]);
    bool turn_set = true;
    if (c.eax != 0) {
        Load(c, 0, F32(def + 0x4C));
        x0 = x0 * F32(right);
        x1 = x1 - x0;
    } else {
        Load(c, 2, F32(stick));
        // ucomiss xmm2, xmm4; lahf; test ah, 0x44; jnp: a stick of length zero asks no turn
        const bool unordered = std::isnan(x2) || std::isnan(x4);
        const uint32_t zf = (unordered || x2 == x4) ? 1 : 0, pf = unordered ? 1 : 0;
        const uint32_t cf = (unordered || x2 < x4) ? 1 : 0;
        c.eax = (c.eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
        if (zf && !pf) {
            turn_set = false;
        } else {
            x0 = x0 - F32(veh + 0xE4);
            Copy(c, 1, 0);
            Load(c, 0, g(kMinus180));
            if (x0 >= x1) {
                Load(c, 2, g(k360));
                do x1 = x1 + x2;
                while (x0 >= x1);
            } else if (x1 > x3) {
                Load(c, 0, g(k360));
                do x1 = x1 - x0;
                while (x1 > x3);
            }
        }
    }
    if (turn_set) W32_g_vehicle_input(a0, c.xmm[1].u[0]);

    // backing: a turn beyond 50 * forward + 105 is turned by 180 the other way
    Fld(c, F32(forward));
    St(c, 0) = X87(St(c, 0) * double(g(k50)));
    St(c, 0) = X87(St(c, 0) + double(g(k105)));
    Fstp(c, limit);
    Fld(c, F32(a0));
    Fabs(c);
    Fstp(c, view_yaw);
    Fld(c, F32(view_yaw));
    Fld(c, F32(limit));
    std::swap(St(c, 0), St(c, 1));  // fxch st1
    if (AbovePop2(c)) {
        if (x1 > x4)
            c.eax = 1;
        else if (x4 > x1)
            c.eax = 0xFFFFFFFFu;
        else
            c.eax = 0;
        x0 = float(int32_t(c.eax));
        x0 = x0 * x3;
        x1 = x1 - x0;
        W32_g_vehicle_input(a0, c.xmm[1].u[0]);
        c.ebx = (c.ebx & 0xFFFFFF00u) | 1;
    }

    // the steering rate toward the turn, by at most +0x50 a second, within +-0x4c
    x0 = float(int32_t(R32_g_vehicle_input(a1)));
    x0 = x0 * g(kMsecToSec);
    Load(c, 2, F32(def + 0x50));
    Load(c, 5, F32(kSteerRate));
    x2 = x2 * x0;
    Copy(c, 3, 4);
    x1 = x1 - x5;
    x3 = x3 - x2;
    WF32(dt_slot, x0);
    if (x3 > x1)
        Copy(c, 1, 3);
    else if (x1 > x2)
        Copy(c, 1, 2);
    x1 = x1 + x5;
    Copy(c, 2, 4);
    x2 = x2 - F32(def + 0x4C);
    WF32(kSteerRate, x1);
    if (x2 > x1) {
        Copy(c, 1, 2);
        WF32(kSteerRate, x1);
    } else if (x1 > F32(def + 0x4C)) {
        Load(c, 1, F32(def + 0x4C));
        WF32(kSteerRate, x1);
    }

    // the yaw (+0xe4, pitch and roll cleared) and +0x294 stepped by it, as shorts
    Load(c, 2, F32(veh + 0xE4));
    x0 = x0 * x1;
    Load(c, 1, g(kToShort));
    x2 = x2 + x0;
    x2 = x2 * x1;
    c.ecx = uint32_t(sse_cvtt(x2)) & 0xFFFF;
    Load(c, 2, g(kToDeg));
    x3 = float(int32_t(c.ecx));
    x3 = x3 * x2;
    WF32(veh + 0xE4, x3);
    WF32(veh + 0xE0, x4);
    WF32(veh + 0xE8, x4);
    Load(c, 3, F32(veh + 0x294));
    x3 = x3 - x0;
    x3 = x3 * x1;
    c.edx = uint32_t(sse_cvtt(x3)) & 0xFFFF;
    x0 = float(int32_t(c.edx));
    x0 = x0 * x2;
    WF32(veh + 0x294, x0);

    // the new heading's sine and cosine
    Load(c, 0, F32(veh + 0xE4));
    x0 = x0 * g(kDegToRad);
    WF32(a1, x0);
    c.eax = R32_g_vehicle_input(a1);
    c.ecx = view_yaw;
    c.eax = limit;
    FrameCall(c, F, 0x0025444C, kSinCos, {R32_g_vehicle_input(a1)});

    // the speed now: the velocity's length, negative when it points back from the heading
    Load(c, 1, F32(veh + 0x100));
    Load(c, 0, F32(veh + 0x104));
    Copy(c, 2, 1);
    x2 = x2 * x1;
    Copy(c, 1, 0);
    x1 = x1 * x0;
    x2 = x2 + x1;
    WF32(a1, x2);
    Fld(c, F32(a1));
    FrameCall(c, F, 0x00254480, kCrtSqrt, {});
    Fstp(c, a1);
    Fld(c, F32(a1));
    Load(c, 0, F32(veh + 0x104));
    Load(c, 4, F32(limit));
    Load(c, 1, F32(veh + 0x100));
    Load(c, 5, F32(view_yaw));
    Load(c, 2, F32(veh + 0x108));
    x0 = x0 * x4;
    x1 = x1 * x5;
    x0 = x0 + x1;
    Zero(c, 1);
    Fstp(c, a1);
    Load(c, 6, F32(a1));
    x2 = x2 * x1;
    x0 = x0 + x2;
    if (x1 > x0) {
        x6 = x6 * g(kMinusOne);
        WF32(a1, x6);
    }

    // the speed asked
    c.eax = R32_g_vehicle_input(kDirectSteer);
    if (c.eax != 0) {
        Load(c, 0, F32(def + 0x44));
        x0 = x0 * F32(forward);
    } else {
        Load(c, 2, F32(def + 0x44));
        WF32(limit, x2);
        if (uint8_t(c.ebx) != 0) {
            Copy(c, 0, 1);
            x0 = x0 - x2;
        } else {
            Copy(c, 0, 2);
        }
        Fld(c, F32(a1));
        x0 = x0 * F32(stick);
        Fabs(c);
        Fstp(c, a1);
        Fld(c, F32(a1));
        Fld(c, F32(limit));
        St(c, 0) = X87(St(c, 0) * double(g(k07)));
        if (AbovePop2(c)) {  // below 0.7 of the top speed: slowed by a hard turn
            Fld(c, F32(a0));
            Fabs(c);
            Fstp(c, a0);
            Fld(c, F32(a0));
            Fld(c, g(k85));
            if (AbovePop2(c)) {
                Load(c, 3, g(k85));
                Copy(c, 2, 3);
                x2 = x2 - F32(a0);
                x2 = x2 / x3;
                Copy(c, 3, 2);
                x3 = x3 * x2;
                x3 = x3 * g(k08);
                x3 = x3 + g(k01);
                x3 = x3 * x0;
                Copy(c, 0, 3);
            } else {
                x0 = x0 * g(k01);
            }
        }
    }

    // the speed toward it by at most +0x48 a second; the velocity along the heading
    Load(c, 3, F32(def + 0x48));
    Load(c, 2, F32(dt_slot));
    x2 = x2 * x3;
    x0 = x0 - x6;
    x1 = x1 - x2;
    if (x1 > x0)
        Copy(c, 0, 1);
    else if (x0 > x2)
        Copy(c, 0, 2);
    x0 = x0 + x6;
    c.edi = R32_g_vehicle_input(F);
    x5 = x5 * x0;
    WF32(veh + 0x100, x5);
    x4 = x4 * x0;
    WF32(veh + 0x104, x4);
    c.esi = R32_g_vehicle_input(F + 4);
    c.ebp = R32_g_vehicle_input(F + 8);
    c.ebx = R32_g_vehicle_input(F + 12);
    c.esp = entry;
}
}  // namespace

// the vehicle entity in eax; the command and the frame's milliseconds on the stack
DECOMP_FUNC(00254060) {
    decomp::Vehicle_PlayerInputToMove(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_vehicle_move.cpp ----
// The server game's vehicles, their move: Vehicle_SlideMove, the vehicle's body (its vehicle slot, entity +0x248) moved
// by its velocity and kept off the entities around it, then pushed by what it hit; Vehicle_ClipAgainstEntities, a
// probe's end pushed out of those entities, the brushes and the triangles gathered around it; Vehicle_PlaneSlideMove,
// the velocity clipped against the planes it hits, up to five, creasing between two.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kLevelTime = 0x0098540C;            // level.time, in milliseconds
constexpr uint32_t kClipEntities = 0x0098E960;         // the entities gathered for the clip (+0x30 cleared once)
constexpr uint32_t kClipEntitiesOnce = 0x0098EB90;     // bit 1: that list cleared
constexpr uint32_t kChkStk = 0x001F0FB0;               // _chkstk (its return address left below the frame)
constexpr uint32_t kGatherEntities = 0x002529C0;       // the entities within a radius of the vehicle, into two lists
constexpr uint32_t kGetWorldTagMatrix = 0x002E3780;    // G_DObjGetWorldTagMatrix(ent, tag, out 4x4)
constexpr uint32_t kClipAgainstEntities = 0x00259DF0;  // Vehicle_ClipAgainstEntities: a move clipped; al, hit
constexpr uint32_t kVectorNormalize2 = 0x002975C0;     // VectorNormalize2 (in in esi, out in edi)
constexpr uint32_t kApplyPush = 0x0025A400;            // Vehicle_ApplyPush(ent, dir, scale, spin, extra)
constexpr uint32_t kGetEntityMatrix = 0x002DE120;      // G_GetEntityMatrix(ent, out 4x4), stdcall
constexpr uint32_t kPushPointOutOfBrush = 0x002C6400;  // CM_PushPointOutOfBrush(out; brush in eax, point in esi, radius in xmm2): al
constexpr uint32_t kPushSphereOutOfTriangle = 0x002D1F30;  // CM_PushSphereOutOfTriangle(radius, v0, v1, v2, plane; point in eax): al
constexpr uint32_t kGroundPlane = 0x009885B0;          // the vehicle ground trace hit a plane (g_vehicleGroundPlane)
constexpr uint32_t kGroundNormal = 0x00988580;         // its normal (g_vehicleGroundNormal)
constexpr uint32_t kVec4Normalize = 0x002A3240;        // Vec4Normalize(vector in eax, out in esi): the length on the x87
constexpr uint32_t kVec3NormalizeSimd = 0x002A3180;    // a vector (16 bytes, in ecx) normalized in place
constexpr uint32_t kSvTrace = 0x002E9AF0;              // SV_Trace(results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0), ebx start

uint32_t R32_g_vehicle_move(uint32_t a) { return kernel::R32(a); }
void W32_g_vehicle_move(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float F32_g_vehicle_move(uint32_t a) { return title_global<float>(a); }
void WF32_g_vehicle_move(uint32_t a, float v) { title_global<float>(a) = v; }

// four lanes, the way the game's packed SSE code (movaps, mulps, addps, divps) holds them
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32_g_vehicle_move(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32_g_vehicle_move(a + i * 4, v.u[i]);
}
X86Xmm Splat(float f) {
    X86Xmm v;
    for (float& x : v.f) x = f;
    return v;
}
// a movss load (upper lanes zero)
X86Xmm Low(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] * b.f[i];
    return v;
}
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] + b.f[i];
    return v;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] / b.f[i];
    return v;
}
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = a.f[i] - b.f[i];
    return v;
}
// maxps / minps: the second operand when the two are unordered
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_max(a.f[i], b.f[i]);
    return v;
}
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.f[i] = sse_min(a.f[i], b.f[i]);
    return v;
}
// shufps a, b, imm
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm v;
    v.u[0] = a.u[imm & 3];
    v.u[1] = a.u[(imm >> 2) & 3];
    v.u[2] = b.u[(imm >> 4) & 3];
    v.u[3] = b.u[(imm >> 6) & 3];
    return v;
}
// one lane in all four (shufps v, v, lane * 0x55)
X86Xmm Lane(const X86Xmm& a, uint32_t i) {
    X86Xmm v;
    for (uint32_t& x : v.u) x = a.u[i];
    return v;
}
// the sum of the first three lanes into lane 0 (two addss), the other lanes kept
X86Xmm Sum3(X86Xmm v, X86Context& ctx, int r1, int r2) {
    ctx.xmm[r2] = Lane(v, 2);
    ctx.xmm[r1] = Lane(v, 1);
    v.f[0] = v.f[0] + ctx.xmm[r1].f[0];
    v.f[0] = v.f[0] + ctx.xmm[r2].f[0];
    return v;
}

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; eax, ecx, edx, the xmm and x87 registers come back as the callee leaves them, and esp at its arguments (the
// game pops them later, or not at all)
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_g_vehicle_move(c.esp, *--p);
    }
    c.esp -= 4;
    W32_g_vehicle_move(c.esp, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// __CIsqrt of a float the game loads from its frame (fld), its result stored back there (fstp)
float Sqrt(uint32_t esp, uint32_t ret, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(F32_g_vehicle_move(slot)));
    GameCall(esp, ret, kCrtSqrt, {});
    WF32_g_vehicle_move(slot, float(X87_ST(0)));
    x87_pop(ctx);
    return F32_g_vehicle_move(slot);
}
}  // namespace

// Vehicle_ClipAgainstEntities(self, triangles, brushes, entities, point, radius, out): the point (a sphere of radius)
// pushed out of what is around the vehicle, into out (first a copy of the point). Each listed entity (numbers from
// +0x30 of the entities list, its count at +0) still alive, not self, with collision data (+0xdc): the point is taken
// into the entity's space (G_GetEntityMatrix); a box (its +0x134 flag 0x800000) pushes it out to the radius when it is
// within the radius of the box (+0x10 .. +0x20) and below its top along the third axis (closer than 0x83eef8), a
// brush model pushes it out of each of its brushes (+0x04, 0x40 bytes each) it is below the top of
// (CM_PushPointOutOfBrush), and the result goes back to world space. Then the static brushes ({list +0x800, count
// +0x804}) below whose top the point is, and the triangles ({list +0x1000 of {model, triangle}, count +0x1004}) whose
// plane is not near flat (|normal z| up to 0x83ed28) and that the point is not behind
// (CM_PushSphereOutOfTriangle). Returns al: something pushed it. The frame (0x104 bytes, aligned) and its locals, the
// calls and their registers are the game's, as are the registers it leaves
uint32_t Vehicle_ClipAgainstEntities(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x104; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };
    const uint32_t s = aligned - 0x110;
    W32_g_vehicle_move(s + 8, ctx.ebx);
    W32_g_vehicle_move(s + 4, ctx.esi);
    uint8_t& hit = title_global<uint8_t>(s + 0x17);
    // out = point
    {
        const uint32_t point = arg(4);
        ctx.esi = ctx.ecx = arg(6);
        uint32_t w[4];
        for (uint32_t i = 0; i < 4; i++) {
            w[i] = R32_g_vehicle_move(point + i * 4);
            W32_g_vehicle_move(ctx.ecx + i * 4, w[i]);
        }
        ctx.edx = w[2];
    }
    ctx.eax = arg(3);
    W32_g_vehicle_move(s, ctx.edi);
    hit = 0;
    W32_g_vehicle_move(s + 0x4C, 0);

    // the entities
    if (int32_t(R32_g_vehicle_move(ctx.eax)) > 0) {
        ctx.eax += 0x30;
        W32_g_vehicle_move(s + 0x18, ctx.eax);
        do {
            const bool reached = [&] {
                ctx.ecx = R32_g_vehicle_move(R32_g_vehicle_move(s + 0x18));
                ctx.eax = ctx.ecx & 0xFFF;
                if (int32_t(ctx.eax) >= 0x540) return false;
                ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4);
                ctx.ecx >>= 12;
                if (ctx.ecx != ctx.edx) return false;  // a stale handle
                ctx.ebx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
                if (ctx.ebx == 0 || ctx.ebx == arg(0)) return false;
                ctx.eax = at<uint32_t>(ctx.ebx, 0xDC);
                if (ctx.eax == 0) return false;
                // its matrix: axes at s + 0x90, 0xa0, 0xb0, origin at s + 0xc0; a copy of the axes at s + 0xe0
                const uint32_t matrix = s + 0x90;
                ctx.edx = matrix;
                GameCall(s, 0x00259E9E, kGetEntityMatrix, {ctx.ebx, matrix});
                const uint32_t out = ctx.esi;
                ctx.eax = R32_g_vehicle_move(out);
                ctx.ecx = R32_g_vehicle_move(out + 4);
                ctx.edx = R32_g_vehicle_move(out + 8);
                W32_g_vehicle_move(s + 0x50, ctx.eax);
                ctx.eax = R32_g_vehicle_move(out + 12);
                W32_g_vehicle_move(s + 0x54, ctx.ecx);
                for (uint32_t i = 0; i < 0x30; i += 4) W32_g_vehicle_move(s + 0xE0 + i, R32_g_vehicle_move(matrix + i));
                ctx.ecx = 0, ctx.esi = s + 0xC0, ctx.edi = s + 0x110;
                // the axes' columns
                x[5] = Load4(s + 0xF0);
                x[2] = Load4(s + 0xE0);
                x[4] = Load4(s + 0x100);
                const uint32_t model = ctx.edi = at<uint32_t>(ctx.ebx, 0xDC);
                x[0] = Shuf(x[2], x[5], 0x44);
                x[2] = Shuf(x[2], x[5], 0xEE);
                x[1] = x[0];
                x[0] = Shuf(x[0], x[4], 0x5D);
                x[3] = x[0];
                x[1] = Shuf(x[1], x[4], 0x08);
                W32_g_vehicle_move(s + 0x5C, ctx.eax);
                const bool box = (at<uint32_t>(ctx.ebx, 0x134) & 0x800000) != 0;
                x[2] = Shuf(x[2], x[4], 0xA8);
                x[4] = Load4(s + 0xC0);
                W32_g_vehicle_move(s + 0x58, ctx.edx);
                // the point in the entity's space (s + 0x60)
                x[0] = Sub(Load4(s + 0x50), x[4]);
                x[5] = Lane(x[0], 2);
                x[2] = Mul(x[2], x[5]);
                x[5] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[5]);
                x[5] = Lane(x[0], 0);
                x[1] = Mul(x[1], x[5]);
                x[1] = Add(x[1], x[3]);
                x[0] = Add(x[1], x[2]);
                Store4(s + 0x60, x[0]);
                if (box) {
                    // below the box's top along the third axis
                    x[2] = Load4(model + 0x20);
                    x[3] = Load4(s + 0xB0);
                    x[1] = Mul(Sub(x[0], x[2]), x[3]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0xD0, x[1]);
                    x[1] = Low(g(0x0083EEF8));
                    if (!(x[1].f[0] > F32_g_vehicle_move(s + 0xD0))) return true;
                    // the box's nearest point, within the radius (and not at the point)
                    x[1] = Load4(model + 0x10);
                    x[5] = Min(Max(x[0], x[1]), x[2]);
                    x[2] = Sub(x[0], x[5]);
                    x[1] = Mul(x[2], x[2]);
                    x[1] = Sum3(x[1], ctx, 6, 5);
                    Store4(s + 0x80, x[1]);
                    x[1] = Low(F32_g_vehicle_move(frame + 0x1C));
                    x[5] = x[1];
                    x[5].f[0] = x[5].f[0] * x[1].f[0];
                    x[1] = Low(F32_g_vehicle_move(s + 0x80));
                    if (!(x[5].f[0] > x[1].f[0])) return true;
                    if (!(x[1].f[0] > g(0x0083EB4C))) return true;
                    // pushed out along it to the radius (plus 0x83eb94)
                    x87_push(ctx, double(F32_g_vehicle_move(s + 0x80)));
                    ctx.ecx = arg(6);
                    X87_ST(0) = X87(std::sqrt(X87_ST(0)));
                    hit = 1;
                    WF32_g_vehicle_move(s + 0x1C, float(X87_ST(0)));
                    x87_push(ctx, double(F32_g_vehicle_move(frame + 0x1C)));
                    X87_ST(0) = X87(X87_ST(0) - X87_ST(1));
                    x[1] = Splat(F32_g_vehicle_move(s + 0x1C));
                    x[5] = x[1];
                    X87_ST(0) = X87(X87_ST(0) + double(g(0x0083EB94)));
                    x[2] = Div(x[2], x[5]);
                    WF32_g_vehicle_move(s + 0x1C, float(X87_ST(0)));
                    x87_pop(ctx);
                    x[1] = Splat(F32_g_vehicle_move(s + 0x1C));
                    x87_pop(ctx);
                    x[1] = Mul(x[1], x[2]);
                    x[2] = Load4(s + 0xA0);
                    x[0] = Add(x[0], x[1]);
                    // back to world space
                    x[1] = Lane(x[0], 2);
                    x[3] = Mul(x[3], x[1]);
                    x[1] = Lane(x[0], 1);
                    x[2] = Mul(x[2], x[1]);
                    x[1] = Lane(x[0], 0);
                    x[0] = Mul(Load4(s + 0x90), x[1]);
                    x[4] = Add(x[4], x[0]);
                    x[4] = Add(x[4], x[2]);
                    x[4] = Add(x[4], x[3]);
                    Store4(ctx.ecx, x[4]);
                    return true;
                }
                // a brush model: each brush it is below the top of
                ctx.eax = R32_g_vehicle_move(model);
                ctx.ebx = 0;
                W32_g_vehicle_move(s + 0x1C, 0);
                if (ctx.eax != 0) {
                    do {
                        const uint32_t brush = ctx.eax = R32_g_vehicle_move(model + 4) + ctx.ebx;
                        ctx.edx = brush + 0x20;
                        for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(brush + 0x20 + i));
                        ctx.ecx = R32_g_vehicle_move(brush + 0x28);
                        ctx.edx = R32_g_vehicle_move(brush + 0x2C);
                        x[1] = Load4(s + 0x30);
                        ctx.ecx = brush + 0x10;
                        for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(brush + 0x10 + i));
                        ctx.edx = R32_g_vehicle_move(brush + 0x18);
                        ctx.ecx = R32_g_vehicle_move(brush + 0x1C);
                        x[2] = Add(Load4(s + 0x20), x[1]);
                        x[1] = Mul(Sub(x[0], x[2]), Load4(s + 0xB0));
                        x[1] = Sum3(x[1], ctx, 3, 2);
                        Store4(s + 0x70, x[1]);
                        x[1] = Low(g(0x0083EEF8));
                        if (x[1].f[0] > F32_g_vehicle_move(s + 0x70)) {
                            x[2] = Low(F32_g_vehicle_move(frame + 0x1C));
                            ctx.edx = s + 0x60;
                            ctx.esi = ctx.edx;
                            GameCall(s, 0x0025A137, kPushPointOutOfBrush, {s + 0x60});
                            const uint8_t was = hit;
                            x[0] = Load4(s + 0x60);
                            x[4] = Load4(s + 0xC0);
                            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(was | uint8_t(ctx.eax));
                            hit = uint8_t(ctx.ecx);
                        }
                        ctx.eax = R32_g_vehicle_move(s + 0x1C) + 1;
                        ctx.ecx = R32_g_vehicle_move(model);
                        ctx.ebx += 0x40;
                        W32_g_vehicle_move(s + 0x1C, ctx.eax);
                    } while (ctx.eax < ctx.ecx);
                }
                // back to world space
                x[3] = Load4(s + 0xA0);
                ctx.eax = arg(6);
                x[2] = Lane(x[0], 2);
                x[1] = Mul(Load4(s + 0xB0), x[2]);
                x[2] = Lane(x[0], 1);
                x[3] = Mul(x[3], x[2]);
                x[2] = Lane(x[0], 0);
                x[0] = Mul(Load4(s + 0x90), x[2]);
                x[4] = Add(x[4], x[0]);
                x[4] = Add(x[4], x[3]);
                x[4] = Add(x[4], x[1]);
                Store4(ctx.eax, x[4]);
                return true;
            }();
            if (reached) ctx.esi = arg(6);
            ctx.eax = R32_g_vehicle_move(s + 0x4C) + 1;
            ctx.edi = R32_g_vehicle_move(s + 0x18) + 4;
            ctx.ecx = arg(3);
            ctx.edx = R32_g_vehicle_move(ctx.ecx);
            W32_g_vehicle_move(s + 0x4C, ctx.eax);
            W32_g_vehicle_move(s + 0x18, ctx.edi);
        } while (int32_t(ctx.eax) < int32_t(ctx.edx));
    }

    // the static brushes the point is below the top of
    ctx.ebx = arg(2);
    ctx.eax = at<uint32_t>(ctx.ebx, 0x804);
    ctx.edi = 0;
    W32_g_vehicle_move(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t brush = ctx.eax = R32_g_vehicle_move(at<uint32_t>(ctx.ebx, 0x800) + ctx.edi * 4);
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(brush + 0x20 + i));
            x[0] = Load4(s + 0x20);
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(brush + 0x10 + i));
            ctx.ecx = R32_g_vehicle_move(brush + 0x18);
            ctx.edx = R32_g_vehicle_move(brush + 0x1C);
            x[1] = Add(Load4(s + 0x30), x[0]);
            x[0] = Low(at<float>(ctx.esi, 8));
            Store4(s + 0x70, x[1]);
            x[0].f[0] = x[0].f[0] - F32_g_vehicle_move(s + 0x78);
            x[1] = Low(g(0x0083EEF8));
            if (x[1].f[0] > x[0].f[0]) {
                x[2] = Low(F32_g_vehicle_move(frame + 0x1C));
                GameCall(s, 0x0025A26A, kPushPointOutOfBrush, {ctx.esi});
                if (ctx.eax & 0xFF) hit = 1;
            }
            ctx.eax = R32_g_vehicle_move(s + 0x18);
            ctx.edi++;
        } while (int32_t(ctx.edi) < int32_t(ctx.eax));
    }

    // the triangles
    ctx.eax = at<uint32_t>(arg(1), 0x1004);
    ctx.edi = 0;
    W32_g_vehicle_move(s + 0x18, ctx.eax);
    if (int32_t(ctx.eax) > 0) {
        do {
            const uint32_t pair = at<uint32_t>(arg(1), 0x1000) + ctx.edi * 8;
            const uint32_t tris = ctx.ecx = R32_g_vehicle_move(pair);
            const uint32_t tri = ctx.eax = R32_g_vehicle_move(pair + 4);
            ctx.edx = pair;
            // its plane (s + 0x50): not near flat
            const uint32_t plane = (tri << 4) + at<uint32_t>(tris, 0x44);
            W32_g_vehicle_move(s + 0x50, R32_g_vehicle_move(plane));
            W32_g_vehicle_move(s + 0x54, R32_g_vehicle_move(plane + 4));
            ctx.ebx = R32_g_vehicle_move(plane + 8);
            ctx.edx = R32_g_vehicle_move(plane + 12);
            W32_g_vehicle_move(s + 0x58, ctx.ebx);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x58)));
            X87_ST(0) = std::fabs(X87_ST(0));
            W32_g_vehicle_move(s + 0x5C, ctx.edx);
            x87_push(ctx, double(g(0x0083ED28)));
            std::swap(X87_ST(0), X87_ST(1));
            const double nz = X87_ST(0), flat = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (nz > flat) continue;
            // and the point not behind it
            x[1] = Load4(s + 0x50);
            x[0] = Mul(x[1], Load4(ctx.esi));
            x[2] = Lane(x[1], 3);
            x[0] = Sum3(x[0], ctx, 3, 1);
            x[0] = Add(x[0], x[2]);
            Store4(s + 0x70, x[0]);
            x[0] = X86Xmm{};
            if (0.0f > F32_g_vehicle_move(s + 0x70)) continue;
            // its corners (s + 0x60, 0x30, 0x20), six bits each
            const uint32_t corners = R32_g_vehicle_move(at<uint32_t>(tris, 0x3C) + tri * 4);
            const uint32_t verts = at<uint32_t>(tris, 0x34);
            const uint32_t v0 = ((corners & 0x3F) << 4) + verts;
            const uint32_t v1 = (((corners >> 6) & 0x3F) << 4) + verts;
            const uint32_t v2 = (((corners >> 12) & 0x3F) << 4) + verts;
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x60 + i, R32_g_vehicle_move(v0 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x30 + i, R32_g_vehicle_move(v1 + i));
            for (uint32_t i = 0; i < 16; i += 4) W32_g_vehicle_move(s + 0x20 + i, R32_g_vehicle_move(v2 + i));
            ctx.ebx = R32_g_vehicle_move(v1 + 8);
            ctx.edx = s + 0x30;
            ctx.eax = ctx.ecx = ctx.esi;
            GameCall(s, 0x0025A3CD, kPushSphereOutOfTriangle, {arg(5), s + 0x60, s + 0x30, s + 0x20, s + 0x50});
            ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | uint8_t(hit | uint8_t(ctx.eax));
            hit = uint8_t(ctx.ecx);
        } while ((ctx.eax = R32_g_vehicle_move(s + 0x18), int32_t(++ctx.edi) < int32_t(ctx.eax)));
    }

    ctx.eax = (ctx.eax & 0xFFFFFF00u) | hit;
    ctx.edi = R32_g_vehicle_move(s);
    ctx.esi = R32_g_vehicle_move(s + 4);
    ctx.ebx = R32_g_vehicle_move(s + 8);
    ctx.ebp = R32_g_vehicle_move(frame);
    ctx.esp = entry;
    return ctx.eax & 0xFF;
}

// Vehicle_SlideMove(ent in ebx, msec, move, force): the vehicle slot's (ent +0x248) position (+0xc0) moved by its
// velocity (+0x100) over msec when move is set, then kept off the entities within 200 units (gathered into two lists
// in the frame, the static clip list at 0x98e960). Three probes go out from the position along the vehicle's axes (the
// tag matrix of its +0x2bc: forward plus side, side minus forward, side), each as long as the def's (+0x70 scaled less
// +0x68; the last scaled again); the next one starts where a probe stopped, pulled back along it by its length (plus
// one after a hit), and a hit starts the probes over from the second; at most three hits. With move set the new
// position is kept when fewer than three probes hit (or force is set) and its height changed by less than 0x83f01c;
// after a hit a vehicle faster than 0x83ec84 whose +0x304 time is over a second old takes a push (Vehicle_ApplyPush)
// along the last hit's normal, as strong as its speed less 0x83eb5c over 0x83ed04, times one less the velocity's
// direction along that normal (clamped to 0..1), kept in +0x334 with +0x330 set. Returns the hits. The frame (an
// aligned 0x1908 bytes), its locals, the calls and their registers sit where the game's do: the clip keeps pointers
// into the frame
uint32_t Vehicle_SlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = ctx.ebx;
    // push ebp; mov ebp, esp; and esp, -16; _chkstk(0x1908); push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t aligned = frame & ~15u;
    W32_g_vehicle_move(aligned - 4, 0x0025BD20);
    W32_g_vehicle_move(aligned - 8, ctx.ecx);
    const uint32_t s = aligned - 0x1908 - 8;
    W32_g_vehicle_move(s + 4, 0x0025BD20);
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };

    const uint32_t veh = at<uint32_t>(ent, 0x248);
    const float dt = float(int32_t(arg(0)));
    ctx.xmm[0].f[0] = dt;
    const float seconds = dt * g(0x0083EB4C);
    ctx.xmm[0].f[0] = seconds;
    W32_g_vehicle_move(s + 0x18, veh);
    const uint32_t pos = veh + 0xC0;
    const uint32_t def = R32_g_vehicle_move(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    W32_g_vehicle_move(s + 4, ctx.esi);
    W32_g_vehicle_move(s, ctx.edi);
    ctx.esi = def;
    // the start: the position, moved by the velocity over msec
    const uint32_t start = s + 0x40;
    if (arg(1) != 0) {
        float v = at<float>(pos, 0x40) * seconds;
        v = v + at<float>(pos, 0);
        WF32_g_vehicle_move(start, v);
        v = at<float>(pos, 0x44) * seconds;
        v = v + at<float>(pos, 4);
        WF32_g_vehicle_move(start + 4, v);
        v = at<float>(pos, 0x48) * seconds;
        v = v + at<float>(pos, 8);
        WF32_g_vehicle_move(start + 8, v);
        ctx.xmm[1] = Low(v);
    } else {
        W32_g_vehicle_move(start, R32_g_vehicle_move(pos));
        W32_g_vehicle_move(start + 4, R32_g_vehicle_move(pos + 4));
        W32_g_vehicle_move(start + 8, R32_g_vehicle_move(pos + 8));
        ctx.xmm[0] = Low(F32_g_vehicle_move(pos + 8));
    }
    // the two entity lists in the frame: {list, count}
    const uint32_t list_a = s + 0x900, list_b = s + 0xF0;
    W32_g_vehicle_move(s + 0x1904, 0);
    W32_g_vehicle_move(s + 0x8F4, 0);
    W32_g_vehicle_move(s + 0x1900, list_a);
    W32_g_vehicle_move(s + 0x8F0, list_b);
    if (!(title_global<uint8_t>(kClipEntitiesOnce) & 1)) {
        title_global<uint32_t>(kClipEntitiesOnce) |= 1;
        for (uint32_t i = 0; i < 0x200; i += 4) title_global<uint32_t>(kClipEntities + 0x30 + i) = 0;
        ctx.edi = kClipEntitiesOnce;
    }
    ctx.eax = ctx.ecx = ctx.edx = pos;
    GameCall(s, 0x0025BE26, kGatherEntities,
             {ent, 0x43480000, at<uint32_t>(ent, 0x2A8), list_a, list_b, kClipEntities});  // 200.0

    // the vehicle's axes: its tag matrix (rows of 16 bytes)
    const uint32_t matrix = s + 0xB0;
    {
        const uint32_t v = R32_g_vehicle_move(s + 0x18);
        ctx.edx = v;
        ctx.eax = at<uint32_t>(v, 0x2BC);
        ctx.ecx = matrix;
        GameCall(s - 0x18, 0x0025BE3F, kGetWorldTagMatrix, {ent, ctx.eax, matrix});
    }
    const uint32_t forward = s + 0x60, side = s + 0x30;
    for (uint32_t i = 0; i < 12; i += 4) W32_g_vehicle_move(forward + i, R32_g_vehicle_move(matrix + i));
    const float reach0 = at<float>(def, 0x70) * g(0x0083EB24);
    for (uint32_t i = 0; i < 12; i += 4) W32_g_vehicle_move(side + i, R32_g_vehicle_move(matrix + 0x20 + i));
    const float back = at<float>(def, 0x68);
    const float reach = reach0 - back;
    WF32_g_vehicle_move(s + 0x2C, reach);
    // the three probe directions in the matrix's place, each probe's length (s + 0x54)
    const float along = g(0x008FEFFC), across = g(0x008FF000);
    const X86Xmm f4 = Load4(forward), side4 = Mul(Splat(along), Load4(side));
    Store4(matrix, Add(Mul(Splat(across), f4), side4));
    const uint32_t lengths = s + 0x54;
    WF32_g_vehicle_move(lengths, back);
    WF32_g_vehicle_move(lengths + 4, back);
    Store4(matrix + 0x20, side4);
    W32_g_vehicle_move(s + 0x50, 0);
    Store4(matrix + 0x10, Add(Mul(Splat(0.0f - across), f4), side4));
    WF32_g_vehicle_move(lengths + 8, back * g(0x0083F008));

    // the probes
    const uint32_t dir = s + 0x70, end = s + 0x60, stop = s + 0x30, scaled = s + 0x10;
    int32_t hits = 0, probe = 0;
    ctx.esi = 0;
    ctx.edi = 0;
    while (hits < 3) {
        W32_g_vehicle_move(s + 0x1C, R32_g_vehicle_move(lengths + uint32_t(probe) * 4));
        Store4(dir, Load4(matrix + uint32_t(probe) * 16));
        // the direction normalized: 1/sqrt by the rsqrt step (rsqrtss, one Newton step), as the game does it
        const X86Xmm d = Load4(dir);
        X86Xmm sq = Mul(d, d);
        const X86Xmm spread1 = Splat(sq.f[1]);
        float len2 = sq.f[0] + sq.f[1];
        len2 = len2 + sq.f[2];
        sq.f[0] = len2;
        const X86Xmm zero = Load4(0x0082E680);
        Store4(s + 0xA0, sq);
        X86Xmm length = sq;
        if (len2 == zero.f[0] || std::isnan(len2) || std::isnan(zero.f[0])) {
            Store4(s + 0x80, Load4(s + 0xA0));
            length = Load4(s + 0x80);
            ctx.xmm[4] = spread1;
        } else {
            const X86Xmm half = Load4(0x0082E670);
            Store4(s + 0x90, sq);
            const float rs = 1.0f / std::sqrt(len2);
            WF32_g_vehicle_move(s + 0x90, rs);
            const X86Xmm r = Load4(s + 0x90);
            const float a = len2 * r.f[0];
            X86Xmm a2 = sq;
            a2.f[0] = a * r.f[0];
            X86Xmm t = Load4(0x0082E660);
            t.f[0] = t.f[0] - a2.f[0];
            t.f[0] = t.f[0] * a;
            t.f[0] = t.f[0] * half.f[0];
            length = t;
            Store4(s + 0x80, length);
            ctx.xmm[4] = half;
            ctx.xmm[5] = a2;
        }
        const X86Xmm n = Div(d, Splat(length.f[0]));
        Store4(dir, n);
        const float k = probe == 2 ? g(0x0083ED28) : g(0x0083EB20);
        const float step = k * F32_g_vehicle_move(s + 0x2C);
        WF32_g_vehicle_move(scaled, step);
        const X86Xmm offset = Mul(n, Splat(step));
        const X86Xmm to = Add(Load4(start), offset);
        Store4(end, to);
        ctx.xmm[0] = Splat(step);
        ctx.xmm[1] = to;
        ctx.xmm[2] = offset;
        ctx.xmm[3] = Splat(length.f[0]);
        ctx.eax = list_b, ctx.ecx = list_a, ctx.edx = end;
        ctx.esi = uint32_t(hits), ctx.edi = uint32_t(probe);
        GameCall(s, 0x0025C0B4, kClipAgainstEntities, {ent, list_a, list_b, kClipEntities, end, R32_g_vehicle_move(s + 0x1C), stop});
        float pull;
        if (ctx.eax & 0xFF) {
            // the hit's normal (s + 0x20): from the probe's end back to where it stopped
            const float dz = F32_g_vehicle_move(stop + 8) - F32_g_vehicle_move(end + 8);
            const float dy = F32_g_vehicle_move(stop + 4) - F32_g_vehicle_move(end + 4);
            const float dx = F32_g_vehicle_move(stop) - F32_g_vehicle_move(end);
            const float zz = dz * dz;
            WF32_g_vehicle_move(s + 0x28, dz);
            const float yy = dy * dy;
            WF32_g_vehicle_move(s + 0x24, dy);
            float sum = zz + yy;
            const float xx = dx * dx;
            sum = sum + xx;
            WF32_g_vehicle_move(s + 0x14, sum);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            hits++;
            ctx.esi = uint32_t(hits);
            W32_g_vehicle_move(s + 0x50, uint32_t(hits));
            WF32_g_vehicle_move(s + 0x20, dx);
            ctx.xmm[0] = Low(dx);
            ctx.xmm[1] = Low(xx);
            ctx.xmm[2] = Low(yy);
            ctx.xmm[3] = Low(sum);
            GameCall(s, 0x0025C126, kCrtSqrt, {});
            WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
            x87_pop(ctx);
            x87_push(ctx, double(g(0x0083EAFC)));
            x87_push(ctx, double(F32_g_vehicle_move(s + 0x14)));
            const double len = X87_ST(0), none = X87_ST(1);
            x87_pop(ctx);
            x87_pop(ctx);
            if (!(len == none)) {
                const float inv = g(0x0083EB20) / F32_g_vehicle_move(s + 0x14);
                WF32_g_vehicle_move(s + 0x20, inv * F32_g_vehicle_move(s + 0x20));
                const float ny = inv * F32_g_vehicle_move(s + 0x24);
                const float nz = inv * F32_g_vehicle_move(s + 0x28);
                WF32_g_vehicle_move(s + 0x24, ny);
                WF32_g_vehicle_move(s + 0x28, nz);
            }
            pull = g(0x0083EB20);
            probe = 0;
        } else {
            pull = 0.0f;
        }
        // the next start: where the probe stopped, pulled back along it
        pull = pull + F32_g_vehicle_move(scaled);
        const X86Xmm by = Mul(Load4(dir), Splat(0.0f - pull));
        const X86Xmm next = Add(Load4(stop), by);
        Store4(start, next);
        ctx.xmm[0] = by;
        ctx.xmm[1] = next;
        probe++;
        ctx.edi = uint32_t(probe);
        if (probe >= 3) break;
    }

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32_g_vehicle_move(s);
        ctx.esi = R32_g_vehicle_move(s + 4);
        ctx.ebp = R32_g_vehicle_move(frame);
        ctx.esp = entry;
        return eax;
    };
    if (arg(1) == 0) return leave(ctx.esi);
    if (hits < 3 || arg(2) != 0) {
        // the new position kept when its height moved by less than 0x83f01c
        const uint32_t v = R32_g_vehicle_move(s + 0x18);
        WF32_g_vehicle_move(s + 0x10, at<float>(v, 0xC8) - F32_g_vehicle_move(start + 8));
        ctx.edx = R32_g_vehicle_move(s + 0x10) & 0x7FFFFFFF;
        W32_g_vehicle_move(s + 0x10, ctx.edx);
        const float limit = g(0x0083F01C);
        ctx.xmm[0] = Low(limit);
        const float moved = F32_g_vehicle_move(s + 0x10);
        if (limit > moved) {
            ctx.ecx = R32_g_vehicle_move(start + 8), ctx.edx = R32_g_vehicle_move(start + 12);
            at<uint32_t>(v, 0xC0) = R32_g_vehicle_move(start);
            at<uint32_t>(v, 0xC4) = R32_g_vehicle_move(start + 4);
            at<uint32_t>(v, 0xC8) = ctx.ecx;
            at<uint32_t>(v, 0xCC) = ctx.edx;
        }
    }
    if (hits == 0) return leave(ctx.esi);

    // the push of a hit: the speed
    const uint32_t v = R32_g_vehicle_move(s + 0x18), velocity = v + 0x100;
    {
        const float vy = at<float>(v, 0x104), vz = at<float>(v, 0x108), vx = at<float>(velocity, 0);
        const float yy = vy * vy;
        float sum = vz * vz;
        sum = sum + yy;
        const float xx = vx * vx;
        sum = sum + xx;
        WF32_g_vehicle_move(s + 0x10, sum);
        W32_g_vehicle_move(s + 0x2C, velocity);
        WF32_g_vehicle_move(s + 0x1C, sum);
        ctx.eax = velocity;
        ctx.xmm[0] = Low(sum);
        ctx.xmm[1] = Low(xx);
        ctx.xmm[2] = Low(vx);
        ctx.xmm[3] = Low(yy);
    }
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    GameCall(s, 0x0025C288, kCrtSqrt, {});
    WF32_g_vehicle_move(s + 0x10, float(X87_ST(0)));
    x87_pop(ctx);
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    x87_push(ctx, double(g(0x0083EC84)));
    std::swap(X87_ST(0), X87_ST(1));
    const bool fast = X87_ST(0) > X87_ST(1);
    x87_pop(ctx);
    x87_pop(ctx);
    if (!fast) return leave(ctx.esi);
    ctx.eax = title_global<uint32_t>(kLevelTime) + 0xFFFFFC18u;
    ctx.ecx = R32_g_vehicle_move(s + 0x18);
    ctx.edx = at<uint32_t>(ctx.ecx, 0x304);
    if (int32_t(ctx.edx) >= int32_t(ctx.eax)) return leave(ctx.esi);  // pushed in the last second
    ctx.edx = R32_g_vehicle_move(s + 0x1C);
    W32_g_vehicle_move(s + 0x10, ctx.edx);
    Sqrt(s, 0x0025C2CF, s + 0x10);
    x87_push(ctx, double(F32_g_vehicle_move(s + 0x10)));
    ctx.esi = R32_g_vehicle_move(s + 0x2C);
    ctx.edi = lengths;
    X87_ST(0) = X87(X87_ST(0) - double(g(0x0083EB5C)));
    X87_ST(0) = X87(X87_ST(0) / double(g(0x0083ED04)));
    WF32_g_vehicle_move(s + 0x14, float(X87_ST(0)));
    x87_pop(ctx);
    // the velocity's direction (into s + 0x54) against the hit's normal: how much of the move went into it, 0..1
    GameCall(s, 0x0025C2F4, kVectorNormalize2, {});
    const uint32_t vdir = lengths;
    const float n2 = F32_g_vehicle_move(s + 0x28), n1 = F32_g_vehicle_move(s + 0x24), n0 = F32_g_vehicle_move(s + 0x20);
    const float one = g(0x0083EB20);
    const float d1 = F32_g_vehicle_move(vdir + 4) * n1;
    float dot = F32_g_vehicle_move(vdir + 8) * n2;
    dot = dot + d1;
    const float d0 = F32_g_vehicle_move(vdir) * n0;
    dot = dot + d0;
    float into = one - dot;
    if (0.0f > into) into = 0.0f;
    else if (into > one) into = one;
    const float strength = into * F32_g_vehicle_move(s + 0x14);
    ctx.esi = R32_g_vehicle_move(s + 0x18);
    WF32_g_vehicle_move(s + 0x14, strength);
    ctx.eax = R32_g_vehicle_move(s + 0x14);
    ctx.ecx = s + 0x90;
    at<float>(ctx.esi, 0x334) = strength;
    const uint32_t normal = s + 0x30;
    WF32_g_vehicle_move(normal + 12, n0);
    WF32_g_vehicle_move(normal + 8, n2);
    WF32_g_vehicle_move(normal + 4, n1);
    WF32_g_vehicle_move(normal, n0);
    const X86Xmm normal4 = Load4(normal);
    ctx.xmm[0] = normal4;
    ctx.xmm[1] = Low(n0);
    ctx.xmm[2] = Low(one);
    ctx.xmm[3] = Low(0.0f);
    ctx.xmm[4] = Low(n1);
    ctx.xmm[5] = Low(n2);
    Store4(s + 0x90, normal4);
    GameCall(s, 0x0025C3A4, kApplyPush, {ent, s + 0x90, ctx.eax, 0, 0});
    const uint32_t result = R32_g_vehicle_move(s + 0x50);
    at<uint32_t>(ctx.esi, 0x330) = 1;
    return leave(result);
}

// Vehicle_PlaneSlideMove(ent, gravity, msec): Quake's PM_SlideMove on a vehicle slot (ent +0x248): its position (+0xc0)
// moved by its velocity (+0x100) over msec, in up to four traces (SV_Trace with the def's mins +0x1a0 and maxs +0x1b0,
// the entity's number +0x224 and mask +0x2a8), the velocity clipped against each plane hit. With gravity, the end
// velocity (the frame's +0x30) loses 0x83f194 * msec / 1000 from its z, the velocity takes the mean of the two, and
// both are clipped on the ground's normal when the ground trace hit a plane (that normal also the first plane). The
// velocity's own direction is a plane too. A trace that starts solid stops the vehicle's fall and returns 1; a plane
// already in the list nudges the velocity by its normal; a sixth plane, or a crease of two planes the move goes into
// a third, stops the velocity. Clipping scales the dot product by 0x83ee34 into a plane and 0x83ee30 out of it
// (overbounce). With gravity the velocity ends as the end velocity. Returns 1 when a trace hit something and none hit
// an entity whose type (its first byte) is 0x0e or 1, else 0. The frame (an aligned 0x124 bytes), its locals, the
// calls and their registers are the game's, as are the registers it leaves (the original is never called)
uint32_t Vehicle_PlaneSlideMove(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    const X86Xmm zero{};
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x124; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32_g_vehicle_move(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x130;
    auto arg = [&](uint32_t i) { return R32_g_vehicle_move(frame + 8 + i * 4); };
    const uint32_t ent = arg(0);
    const uint32_t veh = at<uint32_t>(ent, 0x248);
    ctx.edx = R32_g_vehicle_move(uint32_t(int32_t(at<int16_t>(veh, 0x178))) * 4 + kVehicleDefs);
    ctx.ecx = arg(1);
    x[0].f[0] = float(int32_t(arg(2)));
    x[0].f[0] = x[0].f[0] * g(0x0083EB4C);
    W32_g_vehicle_move(s + 8, ctx.ebx);
    const uint32_t pos = veh + 0xC0, vel = pos + 0x40;
    ctx.ebx = pos;
    ctx.eax = 0;
    W32_g_vehicle_move(s + 4, ctx.esi);
    W32_g_vehicle_move(s, ctx.edi);
    // the frame: +0x10 the velocity's address, +0x14 the planes, +0x18 the plane clipped against, +0x1c an entity of
    // type 0x0e or 1 hit, +0x20 the def then the next plane's address (+4), +0x24 the time left, +0x28 the bump,
    // +0x2c the second plane, +0x30 the end velocity, +0x40 the clipped velocity, +0x50/+0x54 mins and maxs, +0x58 and
    // +0x5c the first plane's z and y, +0x68 the clipped end velocity's z, +0x70 the crease, +0x80 the trace's end,
    // +0x90 the trace (+0x90 its end position, +0xa0 its normal, +0xb0 the fraction, +0xc0 the entity, +0xcc all
    // solid), +0xd0 the planes (16 bytes each, five at most)
    const uint32_t end_vel = s + 0x30, clip_vel = s + 0x40, end = s + 0x80, trace = s + 0x90, planes = s + 0xD0;
    W32_g_vehicle_move(s + 0x20, ctx.edx);
    W32_g_vehicle_move(trace + 0x30, 0);
    W32_g_vehicle_move(s + 0x1C, 0);
    WF32_g_vehicle_move(s + 0x24, x[0].f[0]);
    // the clip of a dot product (into the plane or out of it), compared with a register holding zero
    auto overclip = [](float zero_reg, float d) { return zero_reg > d ? g(0x0083EE34) : g(0x0083EE30); };

    if (ctx.ecx != 0) {
        // gravity: the end velocity falls, the velocity takes the mean of the two z
        x[1] = Low(F32_g_vehicle_move(vel));
        x[0].f[0] = x[0].f[0] * g(0x0083F194);
        WF32_g_vehicle_move(end_vel, x[1].f[0]);
        x[1] = Low(F32_g_vehicle_move(vel + 4));
        WF32_g_vehicle_move(end_vel + 4, x[1].f[0]);
        x[1] = Low(F32_g_vehicle_move(vel + 8));
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32_g_vehicle_move(end_vel + 8, x[1].f[0]);
        x[1].f[0] = x[1].f[0] + F32_g_vehicle_move(vel + 8);
        x[1].f[0] = x[1].f[0] * g(0x0083EB24);
        WF32_g_vehicle_move(vel + 8, x[1].f[0]);
        if (R32_g_vehicle_move(kGroundPlane) != 0) {
            // the velocity clipped on the ground's normal
            x[0] = Low(F32_g_vehicle_move(vel + 4));
            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(kGroundNormal + 4);
            x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(kGroundNormal + 8);
            x[2] = Low(F32_g_vehicle_move(vel));
            x[0].f[0] = x[0].f[0] + x[1].f[0];
            x[1] = Low(F32_g_vehicle_move(kGroundNormal));
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            x[2] = zero;
            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
            x[2] = x[0];
            x[2].f[0] = x[2].f[0] * x[1].f[0];
            x[1] = Low(F32_g_vehicle_move(vel));
            x[1].f[0] = x[1].f[0] - x[2].f[0];
            WF32_g_vehicle_move(vel, x[1].f[0]);
            x[2] = Low(F32_g_vehicle_move(vel + 4));
            x[1] = x[0];
            x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(kGroundNormal + 4);
            x[2].f[0] = x[2].f[0] - x[1].f[0];
            WF32_g_vehicle_move(vel + 4, x[2].f[0]);
            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(kGroundNormal + 8);
            x[1] = Low(F32_g_vehicle_move(vel + 8));
            x[1].f[0] = x[1].f[0] - x[0].f[0];
            WF32_g_vehicle_move(vel + 8, x[1].f[0]);
        }
    }
    // the planes: the ground's normal, when the ground trace hit a plane, then the velocity's direction
    if (R32_g_vehicle_move(kGroundPlane) != 0) {
        for (uint32_t i = 0; i < 12; i += 4) {
            x[0] = Low(F32_g_vehicle_move(kGroundNormal + i));
            WF32_g_vehicle_move(planes + i, x[0].f[0]);
        }
        ctx.edi = 1;
    } else {
        W32_g_vehicle_move(s + 0x14, 0);
        ctx.edi = 0;
    }
    ctx.ecx = ctx.edi << 4;
    ctx.eax = vel;
    ctx.esi = planes + ctx.ecx;
    W32_g_vehicle_move(s + 0x10, vel);
    GameCall(s, 0x00261372, kVec4Normalize, {});
    x87_pop(ctx);
    ctx.eax = R32_g_vehicle_move(s + 0x20);
    ctx.edx = ctx.eax + 0x1B0;
    ctx.eax += 0x1A0;
    ctx.edi++;
    W32_g_vehicle_move(s + 0x50, ctx.eax);
    ctx.eax = ctx.edi << 4;
    ctx.ecx = planes + 4 + ctx.eax;
    W32_g_vehicle_move(s + 0x28, 0);
    W32_g_vehicle_move(s + 0x54, ctx.edx);
    W32_g_vehicle_move(s + 0x20, ctx.ecx);

    auto leave = [&](uint32_t eax) {
        ctx.eax = eax;
        ctx.edi = R32_g_vehicle_move(s);
        ctx.esi = R32_g_vehicle_move(s + 4);
        ctx.ebx = R32_g_vehicle_move(s + 8);
        ctx.ebp = R32_g_vehicle_move(frame);
        ctx.esp = entry;
        return eax;
    };
    // the velocity stopped: 1 unless an entity of type 0x0e or 1 was hit
    auto stop = [&](uint32_t v, uint32_t reg) {
        x[reg] = zero;
        ctx.ecx = R32_g_vehicle_move(s + 0x1C);
        WF32_g_vehicle_move(pos + 0x48, 0.0f);
        WF32_g_vehicle_move(pos + 0x44, 0.0f);
        WF32_g_vehicle_move(v, 0.0f);
        return leave(ctx.ecx == 0 ? 1u : 0u);
    };

    // the bumps
    for (;;) {
        const uint32_t mask = at<uint32_t>(ent, 0x2A8), number = at<uint32_t>(ent, 0x224);
        x[0] = Low(F32_g_vehicle_move(s + 0x24));
        ctx.esi = R32_g_vehicle_move(s + 0x10);
        ctx.ecx = R32_g_vehicle_move(s + 0x54);
        ctx.edx = R32_g_vehicle_move(s + 0x50);
        for (uint32_t i = 0; i < 12; i += 4) {
            x[1] = Low(F32_g_vehicle_move(ctx.esi + i));
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + F32_g_vehicle_move(pos + i);
            WF32_g_vehicle_move(end + i, x[1].f[0]);
        }
        ctx.eax = trace;
        GameCall(s, 0x00261437, kSvTrace, {trace, ctx.edx, ctx.ecx, end, number, mask, 1, 0, 0, 0, 0});
        ctx.eax = (ctx.eax & ~0xFFu) | title_global<uint8_t>(trace + 0x3C);
        if (ctx.eax & 0xFF) {
            // all in solid: the vehicle stops falling
            x[0] = zero;
            WF32_g_vehicle_move(pos + 0x48, x[0].f[0]);
            return leave(1);
        }
        x[0] = Low(F32_g_vehicle_move(trace + 0x20));
        x[3] = zero;
        if (x[0].f[0] > x[3].f[0]) {
            for (uint32_t i = 0; i < 12; i += 4) {
                x[1] = Low(F32_g_vehicle_move(trace + i));
                WF32_g_vehicle_move(pos + i, x[1].f[0]);
            }
        }
        if (x[0].f[0] == g(0x0083EB20)) break;  // the whole move
        // the entity hit (G_GetEntity of its handle, looked up twice): type 0x0e or 1
        ctx.ecx = R32_g_vehicle_move(trace + 0x30);
        if (ctx.ecx != 0) {
            ctx.eax = ctx.ecx & 0xFFF;
            ctx.edx = 0;
            if (int32_t(ctx.eax) < 0x540) {
                ctx.esi = ctx.ecx >> 12;
                const bool live = ctx.esi == R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4);
                ctx.esi = R32_g_vehicle_move(s + 0x10);
                if (live) ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
            }
            bool hit = title_global<uint8_t>(ctx.edx) == 0x0E;
            if (!hit) {
                ctx.edx = 0;
                if (int32_t(ctx.eax) < 0x540) {
                    ctx.ecx >>= 12;
                    if (ctx.ecx == R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles + 4)) ctx.edx = R32_g_vehicle_move(ctx.eax * 8 + kEntityHandles);
                }
                hit = title_global<uint8_t>(ctx.edx) == 0x01;
            }
            if (hit) W32_g_vehicle_move(s + 0x1C, 1);
        }
        x[1] = Low(F32_g_vehicle_move(s + 0x24));
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        ctx.eax = 0;
        x[1].f[0] = x[1].f[0] - x[0].f[0];
        WF32_g_vehicle_move(s + 0x24, x[1].f[0]);
        if (int32_t(ctx.edi) >= 5) return stop(ctx.esi, 3);  // no room for another plane (x[3] is zero already)

        // the plane hit: one near a plane already in the list nudges the velocity out along it
        x[0] = Low(F32_g_vehicle_move(trace + 0x14));
        x[1] = Low(F32_g_vehicle_move(trace + 0x18));
        x[2] = Low(F32_g_vehicle_move(trace + 0x10));
        bool next = false;
        if (int32_t(ctx.edi) > 0) {
            ctx.ecx = planes + 4;
            do {
                x[4] = Low(F32_g_vehicle_move(ctx.ecx - 4));
                x[5] = Low(F32_g_vehicle_move(ctx.ecx + 4));
                x[5].f[0] = x[5].f[0] * x[1].f[0];
                x[4].f[0] = x[4].f[0] * x[2].f[0];
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                x[5] = x[0];
                x[5].f[0] = x[5].f[0] * F32_g_vehicle_move(ctx.ecx);
                x[4].f[0] = x[4].f[0] + x[5].f[0];
                if (x[4].f[0] > g(0x0083ED08)) {
                    x[4] = Low(F32_g_vehicle_move(ctx.esi));
                    x[4].f[0] = x[4].f[0] + x[2].f[0];
                    WF32_g_vehicle_move(ctx.esi, x[4].f[0]);
                    x[4] = x[0];
                    x[4].f[0] = x[4].f[0] + F32_g_vehicle_move(pos + 0x44);
                    WF32_g_vehicle_move(pos + 0x44, x[4].f[0]);
                    x[4] = x[1];
                    x[4].f[0] = x[4].f[0] + F32_g_vehicle_move(pos + 0x48);
                    WF32_g_vehicle_move(pos + 0x48, x[4].f[0]);
                    next = int32_t(ctx.eax) < int32_t(ctx.edi);
                    break;
                }
                ctx.eax++;
                ctx.ecx += 16;
            } while (int32_t(ctx.eax) < int32_t(ctx.edi));
        }
        if (!next) {
            // a new plane
            ctx.eax = R32_g_vehicle_move(s + 0x20);
            WF32_g_vehicle_move(ctx.eax - 4, x[2].f[0]);
            WF32_g_vehicle_move(ctx.eax, x[0].f[0]);
            ctx.edi++;
            WF32_g_vehicle_move(ctx.eax + 4, x[1].f[0]);
            ctx.eax += 16;
            ctx.ecx = 0;
            W32_g_vehicle_move(s + 0x14, ctx.edi);
            W32_g_vehicle_move(s + 0x20, ctx.eax);
            W32_g_vehicle_move(s + 0x18, ctx.ecx);
            next = int32_t(ctx.edi) <= 0;
        }
        if (!next) {
            // the first plane the velocity goes into (closer than 0x83ebf8)
            ctx.eax = planes + 4;
            bool into = false;
            do {
                x[0] = Low(F32_g_vehicle_move(ctx.eax - 4));
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(ctx.esi);
                x[1] = Low(F32_g_vehicle_move(ctx.eax + 4));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pos + 0x48);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(ctx.eax));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pos + 0x44);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                if (!(x[0].f[0] >= g(0x0083EBF8))) {
                    into = true;
                    break;
                }
                ctx.ecx++;
                ctx.eax += 16;
            } while (int32_t(ctx.ecx) < int32_t(ctx.edi));
            if (!into) W32_g_vehicle_move(s + 0x18, ctx.ecx);
            else {
                // the velocity (x4, x5, x6) and the end velocity (x3, x1, x2) clipped on plane i
                const uint32_t v = ctx.edx = R32_g_vehicle_move(s + 0x10);
                const uint32_t i = ctx.ecx;
                const uint32_t pi = planes + (i << 4);
                x[1] = Low(F32_g_vehicle_move(v + 8));
                ctx.eax = i << 4;
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(pi + 8);
                x[0] = Low(F32_g_vehicle_move(pi + 4));
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(v + 4);
                ctx.edi = pi;
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(pi));
                x[1].f[0] = x[1].f[0] * F32_g_vehicle_move(v);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                W32_g_vehicle_move(s + 0x18, i);
                x[0].f[0] = x[0].f[0] * overclip(x[3].f[0], x[0].f[0]);
                x[1] = Low(F32_g_vehicle_move(pi));
                x[4] = Low(F32_g_vehicle_move(v));
                x[5] = Low(F32_g_vehicle_move(v + 4));
                x[6] = Low(F32_g_vehicle_move(v + 8));
                x[2] = Low(F32_g_vehicle_move(end_vel + 8));
                x[3] = Low(F32_g_vehicle_move(pi + 4));
                x[7] = Low(F32_g_vehicle_move(pi));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[4].f[0] = x[4].f[0] - x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(pi + 4));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pi + 8);
                x[6].f[0] = x[6].f[0] - x[0].f[0];
                x[0] = Low(F32_g_vehicle_move(pi + 8));
                x[5].f[0] = x[5].f[0] - x[1].f[0];
                x[1] = Low(F32_g_vehicle_move(end_vel + 4));
                x[0].f[0] = x[0].f[0] * x[2].f[0];
                x[3].f[0] = x[3].f[0] * x[1].f[0];
                x[0].f[0] = x[0].f[0] + x[3].f[0];
                x[3] = Low(F32_g_vehicle_move(end_vel));
                x[7].f[0] = x[7].f[0] * x[3].f[0];
                x[0].f[0] = x[0].f[0] + x[7].f[0];
                x[7] = zero;
                WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                x[7] = Low(F32_g_vehicle_move(pi));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[3].f[0] = x[3].f[0] - x[7].f[0];
                x[7] = Low(F32_g_vehicle_move(pi + 4));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                x[1].f[0] = x[1].f[0] - x[7].f[0];
                x[7] = Low(F32_g_vehicle_move(pi + 8));
                x[7].f[0] = x[7].f[0] * x[0].f[0];
                ctx.ecx = 0;
                ctx.eax = pi + 4;
                x[2].f[0] = x[2].f[0] - x[7].f[0];
                W32_g_vehicle_move(s + 0x58, pi + 8);
                WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                W32_g_vehicle_move(s + 0x2C, ctx.ecx);
                W32_g_vehicle_move(s + 0x5C, ctx.eax);
                // each other plane j the clipped velocity goes into: clipped on it too
                ctx.esi = planes + 8;
                for (;;) {
                    if (ctx.ecx != R32_g_vehicle_move(s + 0x18)) {
                        const uint32_t pj = ctx.esi - 8;
                        x[2] = Load4(pj);
                        x[0] = Mul(Load4(clip_vel), x[2]);
                        x[2] = Shuf(x[0], x[0], 0xAA);
                        x[7] = Shuf(x[0], x[0], 0x55);
                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                        x[0].f[0] = x[0].f[0] + x[2].f[0];
                        Store4(s + 0x120, x[0]);
                        x[0] = Low(F32_g_vehicle_move(s + 0x120));
                        if (x[0].f[0] >= g(0x0083EBF8)) {
                            x[2] = Low(F32_g_vehicle_move(s + 0x68));
                        } else {
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj);
                            x[2] = x[5];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = x[6];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = zero;
                            x[0].f[0] = x[0].f[0] * overclip(x[2].f[0], x[0].f[0]);
                            for (uint32_t k = 0; k < 3; k++) {
                                x[2] = Low(F32_g_vehicle_move(pj + k * 4));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                x[4 + k].f[0] = x[4 + k].f[0] - x[2].f[0];
                            }
                            x[0] = x[3];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj);
                            x[2] = x[1];
                            x[2].f[0] = x[2].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] + x[2].f[0];
                            x[2] = Low(F32_g_vehicle_move(s + 0x68));
                            x[7] = x[2];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj + 8);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = zero;
                            WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                            WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                            WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                            x[0].f[0] = x[0].f[0] * overclip(x[7].f[0], x[0].f[0]);
                            ctx.eax = R32_g_vehicle_move(s + 0x5C);
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj);
                            x[3].f[0] = x[3].f[0] - x[7].f[0];
                            x[7] = x[0];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(pj + 4);
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pj + 8);
                            x[2].f[0] = x[2].f[0] - x[0].f[0];
                            x[1].f[0] = x[1].f[0] - x[7].f[0];
                            // still going into plane i: slide along the crease of i and j
                            x[0] = x[4];
                            x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(ctx.edi);
                            x[7] = x[5];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.eax);
                            ctx.eax = R32_g_vehicle_move(s + 0x58);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            x[7] = x[6];
                            x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.eax);
                            x[0].f[0] = x[0].f[0] + x[7].f[0];
                            WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                            if (!(x[0].f[0] >= g(0x0083EAFC))) {
                                // the crease: plane i cross plane j, normalized
                                x[1] = Load4(pj);
                                x[0] = Load4(ctx.edi);
                                x[2] = Shuf(x[0], x[0], 0xC9);
                                x[3] = Shuf(x[1], x[1], 0xC9);
                                x[2] = Mul(x[2], x[1]);
                                x[0] = Mul(x[0], x[3]);
                                x[0] = Sub(x[0], x[2]);
                                x[1] = Shuf(x[0], x[0], 0xC9);
                                const uint32_t dir = ctx.ecx = s + 0x70;
                                Store4(dir, x[1]);
                                GameCall(s, 0x002618D9, kVec3NormalizeSimd, {});
                                // the velocity and the end velocity along the crease
                                x[1] = Low(F32_g_vehicle_move(dir + 4));
                                x[2] = Low(F32_g_vehicle_move(dir + 8));
                                ctx.edx = R32_g_vehicle_move(s + 0x10);
                                x[4] = Low(F32_g_vehicle_move(ctx.edx));
                                x[0] = x[1];
                                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(pos + 0x44);
                                x[3] = x[2];
                                x[3].f[0] = x[3].f[0] * F32_g_vehicle_move(pos + 0x48);
                                x[0].f[0] = x[0].f[0] + x[3].f[0];
                                x[3] = Low(F32_g_vehicle_move(dir));
                                x[4].f[0] = x[4].f[0] * x[3].f[0];
                                x[0].f[0] = x[0].f[0] + x[4].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(clip_vel + 8, x[6].f[0]);
                                x[4] = x[3];
                                x[4].f[0] = x[4].f[0] * x[0].f[0];
                                x[5] = x[1];
                                x[5].f[0] = x[5].f[0] * x[0].f[0];
                                x[0] = x[3];
                                x[0].f[0] = x[0].f[0] * F32_g_vehicle_move(end_vel);
                                x[6] = x[1];
                                x[6].f[0] = x[6].f[0] * F32_g_vehicle_move(end_vel + 4);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = x[2];
                                x[6].f[0] = x[6].f[0] * F32_g_vehicle_move(end_vel + 8);
                                x[0].f[0] = x[0].f[0] + x[6].f[0];
                                x[6] = Low(F32_g_vehicle_move(clip_vel + 8));
                                x[2].f[0] = x[2].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(clip_vel, x[4].f[0]);
                                WF32_g_vehicle_move(clip_vel + 4, x[5].f[0]);
                                x[3].f[0] = x[3].f[0] * x[0].f[0];
                                x[1].f[0] = x[1].f[0] * x[0].f[0];
                                WF32_g_vehicle_move(s + 0x68, x[2].f[0]);
                                // a third plane the crease goes into: stop
                                ctx.eax = 0;
                                ctx.ecx = planes + 4;
                                do {
                                    if (ctx.eax != R32_g_vehicle_move(s + 0x18) && ctx.eax != R32_g_vehicle_move(s + 0x2C)) {
                                        x[0] = Low(F32_g_vehicle_move(ctx.ecx - 4));
                                        x[7] = Low(F32_g_vehicle_move(ctx.ecx + 4));
                                        x[7].f[0] = x[7].f[0] * x[6].f[0];
                                        x[0].f[0] = x[0].f[0] * x[4].f[0];
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        x[7] = x[5];
                                        x[7].f[0] = x[7].f[0] * F32_g_vehicle_move(ctx.ecx);
                                        x[0].f[0] = x[0].f[0] + x[7].f[0];
                                        if (!(x[0].f[0] >= g(0x0083EBF8))) return stop(ctx.edx, 0);
                                    }
                                    ctx.eax++;
                                    ctx.ecx += 16;
                                } while (int32_t(ctx.eax) < int32_t(R32_g_vehicle_move(s + 0x14)));
                                ctx.edx = R32_g_vehicle_move(s + 0x10);
                                ctx.ecx = R32_g_vehicle_move(s + 0x2C);
                            }
                        }
                    }
                    ctx.eax = R32_g_vehicle_move(s + 0x14);
                    ctx.ecx++;
                    ctx.esi += 16;
                    W32_g_vehicle_move(s + 0x2C, ctx.ecx);
                    if (!(int32_t(ctx.ecx) < int32_t(ctx.eax))) break;
                }
                WF32_g_vehicle_move(ctx.edx, x[4].f[0]);
                WF32_g_vehicle_move(pos + 0x44, x[5].f[0]);
                WF32_g_vehicle_move(pos + 0x48, x[6].f[0]);
                WF32_g_vehicle_move(end_vel, x[3].f[0]);
                WF32_g_vehicle_move(end_vel + 4, x[1].f[0]);
                WF32_g_vehicle_move(end_vel + 8, x[2].f[0]);
                ctx.edi = ctx.eax;
            }
        }
        // the next bump
        ctx.eax = R32_g_vehicle_move(s + 0x28) + 1;
        W32_g_vehicle_move(s + 0x28, ctx.eax);
        if (!(int32_t(ctx.eax) < 4)) {
            ctx.esi = R32_g_vehicle_move(s + 0x10);
            break;
        }
    }
    // with gravity the velocity ends as the end velocity
    ctx.eax = arg(1);
    if (ctx.eax != 0) {
        x[0] = Low(F32_g_vehicle_move(end_vel));
        WF32_g_vehicle_move(ctx.esi, x[0].f[0]);
        x[0] = Low(F32_g_vehicle_move(end_vel + 4));
        WF32_g_vehicle_move(pos + 0x44, x[0].f[0]);
        x[0] = Low(F32_g_vehicle_move(end_vel + 8));
        WF32_g_vehicle_move(pos + 0x48, x[0].f[0]);
    }
    if (R32_g_vehicle_move(s + 0x1C) != 0) return leave(0);
    return leave(R32_g_vehicle_move(s + 0x28) != 0 ? 1u : 0u);
}
}  // namespace

// self, triangles, brushes, entities, point, radius and out on the stack
DECOMP_FUNC(00259DF0) {
    decomp::Vehicle_ClipAgainstEntities(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity in ebx; msec, move and force on the stack
DECOMP_FUNC(0025BD10) {
    decomp::Vehicle_SlideMove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the entity, gravity and msec on the stack
DECOMP_FUNC(002611E0) {
    decomp::Vehicle_PlaneSlideMove(ctx.esp);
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

// Turret_SetPitchSpeed (002F9710): an entity handle: its turret's (+0x24c) +0x40 set to the float argument
void Turret_SetPitchSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9750;  // 002F9720 jnl 0x002F9750
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9750;  // 002F972E jnz 0x002F9750
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9750;  // 002F9739 jz 0x002F9750
    c.eax = R32(c.eax + 0x24Cu);  // 002F973B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F9750;  // 002F9743 jz 0x002F9750
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9745 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 002F974B movss [eax+0x40], xmm0
loc_002F9750:
    return Ret(c);  // 002F9750 ret
}

// Turret_SetYawSpeed (002F9760): an entity handle: its turret's +0x3c set to the float argument
void Turret_SetYawSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9760 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9764 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9766 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F97A0;  // 002F9770 jnl 0x002F97A0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9772 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9779 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F97A0;  // 002F977E jnz 0x002F97A0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9780 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F97A0;  // 002F9789 jz 0x002F97A0
    c.eax = R32(c.eax + 0x24Cu);  // 002F978B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F97A0;  // 002F9793 jz 0x002F97A0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9795 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 002F979B movss [eax+0x3C], xmm0
loc_002F97A0:
    return Ret(c);  // 002F97A0 ret
}

// Turret_SetRightArc (002F97B0): an entity handle: its turret's +0x34 set to the argument, at least 0
void Turret_SetRightArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F97B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F97B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F97B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F97FD;  // 002F97C0 jnl 0x002F97FD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F97C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F97C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F97FD;  // 002F97CE jnz 0x002F97FD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F97D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F97FD;  // 002F97D9 jz 0x002F97FD
    c.eax = R32(c.eax + 0x24Cu);  // 002F97DB mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F97FD;  // 002F97E3 jz 0x002F97FD
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F97E5 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = X86Xmm{};  // 002F97EB xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F97F1 movss [eax+0x34], xmm0
    if (!(fa > fb)) goto loc_002F97FD;  // 002F97F6 jbe 0x002F97FD
    W32(c.eax + 0x34u, c.xmm[1].u[0]);  // 002F97F8 movss [eax+0x34], xmm1
loc_002F97FD:
    return Ret(c);  // 002F97FD ret
}

// Turret_SetLeftArcNeg (002F9800): an entity handle: its turret's +0x2c set to 0 - the argument
void Turret_SetLeftArcNeg(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9800 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9804 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9806 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9843;  // 002F9810 jnl 0x002F9843
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9812 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9819 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9843;  // 002F981E jnz 0x002F9843
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9820 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9843;  // 002F9829 jz 0x002F9843
    c.eax = R32(c.eax + 0x24Cu);  // 002F982B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F9843;  // 002F9833 jz 0x002F9843
    c.xmm[0] = X86Xmm{};  // 002F9835 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 002F9838 subss xmm0, [esp+0x08]
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002F983E movss [eax+0x2C], xmm0
loc_002F9843:
    return Ret(c);  // 002F9843 ret
}

// Turret_SetTopArc (002F9850): an entity handle: its turret's +0x38 set to the argument, at least 0
void Turret_SetTopArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9850 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9854 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9856 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F989D;  // 002F9860 jnl 0x002F989D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9862 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9869 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F989D;  // 002F986E jnz 0x002F989D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9870 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F989D;  // 002F9879 jz 0x002F989D
    c.eax = R32(c.eax + 0x24Cu);  // 002F987B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F989D;  // 002F9883 jz 0x002F989D
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9885 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = X86Xmm{};  // 002F988B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x38u, c.xmm[0].u[0]);  // 002F9891 movss [eax+0x38], xmm0
    if (!(fa > fb)) goto loc_002F989D;  // 002F9896 jbe 0x002F989D
    W32(c.eax + 0x38u, c.xmm[1].u[0]);  // 002F9898 movss [eax+0x38], xmm1
loc_002F989D:
    return Ret(c);  // 002F989D ret
}

// Turret_SetBottomArc (002F98A0): an entity handle: its turret's +0x30 set to 0 - the argument, at most 0
void Turret_SetBottomArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F98A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F98A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F98A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F98F0;  // 002F98B0 jnl 0x002F98F0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F98B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F98B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F98F0;  // 002F98BE jnz 0x002F98F0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F98C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F98F0;  // 002F98C9 jz 0x002F98F0
    c.eax = R32(c.eax + 0x24Cu);  // 002F98CB mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F98F0;  // 002F98D3 jz 0x002F98F0
    c.xmm[1] = X86Xmm{};  // 002F98D5 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 002F98D8 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 002F98DB subss xmm0, [esp+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002F98E4 movss [eax+0x30], xmm0
    if (!(fa > fb)) goto loc_002F98F0;  // 002F98E9 jbe 0x002F98F0
    W32(c.eax + 0x30u, c.xmm[1].u[0]);  // 002F98EB movss [eax+0x30], xmm1
loc_002F98F0:
    return Ret(c);  // 002F98F0 ret
}

// Turret_GetRange (002FA070): an entity handle: the square root of its turret's +0x48 on the x87 stack; 0 and a va message (not a turret) without one
void Turret_GetRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA070 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA076 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA0C4;  // 002FA080 jnl 0x002FA0C4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA082 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA089 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA0C4;  // 002FA08E jnz 0x002FA0C4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA090 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA0C4;  // 002FA099 jz 0x002FA0C4
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA09B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA0CB;  // 002FA0A3 jnz 0x002FA0CB
    c.eax = R32(c.eax + 0x25Cu);  // 002FA0A5 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA0AD jz 0x002FA0B4
        c.eax = c.eax + 0x6u;  // 002FA0AF add eax, 0x06
        goto loc_002FA0B6;  // 002FA0B2 jmp 0x002FA0B6
    }
    c.eax = 0u;  // 002FA0B4 xor eax, eax
loc_002FA0B6:
    Push(c, c.eax);  // 002FA0B6 push eax
    Push(c, 0x832094u);  // 002FA0B7 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA0C1);  // 002FA0BC call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA0C1 add esp, 0x08
loc_002FA0C4:
    x87_push(c, double(F(0x83EAFCu)));  // 002FA0C4 fld [0x0083EAFC]
    return Ret(c);  // 002FA0CA ret
loc_002FA0CB:
    x87_push(c, double(F(c.ecx + 0x48u)));  // 002FA0CB fld [ecx+0x48]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002FA0CE fsqrt
    return Ret(c);  // 002FA0D0 ret
}

// Turret_SetRange (002FA0E0): an entity handle: its turret's +0x48 set to the argument squared; a va message (jumped to) when not a turret
void Turret_SetRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA0E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA0E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA0E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA158;  // 002FA0F0 jnl 0x002FA158
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA0F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA0F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA158;  // 002FA0FE jnz 0x002FA158
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA100 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA158;  // 002FA109 jz 0x002FA158
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA10B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA113 jnz 0x002FA146
        c.eax = R32(c.eax + 0x25Cu);  // 002FA115 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA11D jz 0x002FA133
            c.eax = c.eax + 0x6u;  // 002FA11F add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA122 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA126 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA12E jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA133 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA135 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA139 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA141 jmp 0x002A93D0
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002FA146 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = c.xmm[0];  // 002FA14C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FA14F mulss xmm1, xmm0
    W32(c.ecx + 0x48u, c.xmm[1].u[0]);  // 002FA153 movss [ecx+0x48], xmm1
loc_002FA158:
    return Ret(c);  // 002FA158 ret
}

// Turret_SetF54 (002FA160): an entity handle: its turret's +0x54 set to the float argument; a va message (jumped to) when not a turret
void Turret_SetF54(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA160 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA164 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA166 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA1D1;  // 002FA170 jnl 0x002FA1D1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA172 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA179 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA1D1;  // 002FA17E jnz 0x002FA1D1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA180 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA1D1;  // 002FA189 jz 0x002FA1D1
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA18B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA193 jnz 0x002FA1C6
        c.eax = R32(c.eax + 0x25Cu);  // 002FA195 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA19D jz 0x002FA1B3
            c.eax = c.eax + 0x6u;  // 002FA19F add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA1A2 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA1A6 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA1AE jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA1B3 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA1B5 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA1B9 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA1C1 jmp 0x002A93D0
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002FA1C6 movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx + 0x54u, c.xmm[0].u[0]);  // 002FA1CC movss [ecx+0x54], xmm0
loc_002FA1D1:
    return Ret(c);  // 002FA1D1 ret
}

// Turret_SetFlag10 (002FA250): an entity handle: its turret's byte +3 bit 0x10 set; a va message when not a turret
void Turret_SetFlag10(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA250 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA254 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA256 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA2BC;  // 002FA260 jnl 0x002FA2BC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA262 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA269 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA2BC;  // 002FA26E jnz 0x002FA2BC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA270 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA2BC;  // 002FA279 jz 0x002FA2BC
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA27B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA283 jnz 0x002FA2B2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA285 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA28D jz 0x002FA2A1
            c.eax = c.eax + 0x6u;  // 002FA28F add eax, 0x06
            Push(c, c.eax);  // 002FA292 push eax
            Push(c, 0x832094u);  // 002FA293 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA29D);  // 002FA298 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA29D add esp, 0x08
            return Ret(c);  // 002FA2A0 ret
        }
        c.eax = 0u;  // 002FA2A1 xor eax, eax
        Push(c, c.eax);  // 002FA2A3 push eax
        Push(c, 0x832094u);  // 002FA2A4 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA2AE);  // 002FA2A9 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA2AE add esp, 0x08
        return Ret(c);  // 002FA2B1 ret
    }
    c.eax = R32(c.eax + 0x24Cu);  // 002FA2B2 mov eax, [eax+0x24C]
    W8(c.eax + 0x3u, uint8_t(uint32_t(R8(c.eax + 0x3u)) | 0x10u));  // 002FA2B8 or byte ptr [eax+0x03], 0x10
loc_002FA2BC:
    return Ret(c);  // 002FA2BC ret
}

// Turret_ClearTarget (002FA3B0): an entity handle: its turret's target +8 cleared; va messages when not a turret
void Turret_ClearTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA3B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA3B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA3B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA419;  // 002FA3C0 jnl 0x002FA419
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA3C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA3C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA419;  // 002FA3CE jnz 0x002FA419
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA3D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA419;  // 002FA3D9 jz 0x002FA419
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA3DB mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA3E3 jnz 0x002FA412
        c.eax = R32(c.eax + 0x25Cu);  // 002FA3E5 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA3ED jz 0x002FA401
            c.eax = c.eax + 0x6u;  // 002FA3EF add eax, 0x06
            Push(c, c.eax);  // 002FA3F2 push eax
            Push(c, 0x832094u);  // 002FA3F3 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA3FD);  // 002FA3F8 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA3FD add esp, 0x08
            return Ret(c);  // 002FA400 ret
        }
        c.eax = 0u;  // 002FA401 xor eax, eax
        Push(c, c.eax);  // 002FA403 push eax
        Push(c, 0x832094u);  // 002FA404 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA40E);  // 002FA409 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA40E add esp, 0x08
        return Ret(c);  // 002FA411 ret
    }
    W32(c.ecx + 0x8u, 0x0u);  // 002FA412 mov dword ptr [ecx+0x08], 0x00
loc_002FA419:
    return Ret(c);  // 002FA419 ret
}

// Turret_SetTarget (002FA420): two entity handles: the first one's turret's target +8 set to the second entity; a va message (jumped to) when not a turret
void Turret_SetTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FA420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA426 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4BA;  // 002FA430 jnl 0x002FA4BA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA436 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA43D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA4BA;  // 002FA442 jnz 0x002FA4BA
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002FA444 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_002FA4BA;  // 002FA44D jz 0x002FA4BA
    c.ecx = R32(c.esp + 0x8u);  // 002FA44F mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002FA453 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA455 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4BA;  // 002FA45F jnl 0x002FA4BA
    Push(c, c.esi);  // 002FA461 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002FA462 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA469 shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 002FA46E pop esi
    if (ua != ub) goto loc_002FA4BA;  // 002FA46F jnz 0x002FA4BA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA471 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA4BA;  // 002FA47A jz 0x002FA4BA
    c.ecx = R32(c.edx + 0x24Cu);  // 002FA47C mov ecx, [edx+0x24C]
    if (c.ecx == 0) {  // 002FA484 jnz 0x002FA4B7
        c.eax = R32(c.edx + 0x25Cu);  // 002FA486 mov eax, [edx+0x25C]
        if (c.eax != 0) {  // 002FA48E jz 0x002FA4A4
            c.eax = c.eax + 0x6u;  // 002FA490 add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA493 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA497 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA49F jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA4A4 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA4A6 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA4AA mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA4B2 jmp 0x002A93D0
    }
    W32(c.ecx + 0x8u, c.eax);  // 002FA4B7 mov [ecx+0x08], eax
loc_002FA4BA:
    return Ret(c);  // 002FA4BA ret
}

// Turret_ClearFlag4 (002FA650): an entity handle: its turret's byte +2 bit 4 cleared; va messages when not a turret
void Turret_ClearFlag4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA6B6;  // 002FA660 jnl 0x002FA6B6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA662 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA669 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA6B6;  // 002FA66E jnz 0x002FA6B6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA670 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA6B6;  // 002FA679 jz 0x002FA6B6
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA67B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA683 jnz 0x002FA6B2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA685 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA68D jz 0x002FA6A1
            c.eax = c.eax + 0x6u;  // 002FA68F add eax, 0x06
            Push(c, c.eax);  // 002FA692 push eax
            Push(c, 0x832094u);  // 002FA693 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA69D);  // 002FA698 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA69D add esp, 0x08
            return Ret(c);  // 002FA6A0 ret
        }
        c.eax = 0u;  // 002FA6A1 xor eax, eax
        Push(c, c.eax);  // 002FA6A3 push eax
        Push(c, 0x832094u);  // 002FA6A4 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA6AE);  // 002FA6A9 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA6AE add esp, 0x08
        return Ret(c);  // 002FA6B1 ret
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) & 0xFBu));  // 002FA6B2 and byte ptr [ecx+0x02], 0xFB
loc_002FA6B6:
    return Ret(c);  // 002FA6B6 ret
}

// Turret_SetFlag4 (002FA6C0): an entity handle: its turret's byte +2 bit 4 set; va messages when not a turret
void Turret_SetFlag4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA6C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA6C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA6C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA726;  // 002FA6D0 jnl 0x002FA726
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA6D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA6D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA726;  // 002FA6DE jnz 0x002FA726
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA6E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA726;  // 002FA6E9 jz 0x002FA726
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA6EB mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA6F3 jnz 0x002FA722
        c.eax = R32(c.eax + 0x25Cu);  // 002FA6F5 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA6FD jz 0x002FA711
            c.eax = c.eax + 0x6u;  // 002FA6FF add eax, 0x06
            Push(c, c.eax);  // 002FA702 push eax
            Push(c, 0x832094u);  // 002FA703 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA70D);  // 002FA708 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA70D add esp, 0x08
            return Ret(c);  // 002FA710 ret
        }
        c.eax = 0u;  // 002FA711 xor eax, eax
        Push(c, c.eax);  // 002FA713 push eax
        Push(c, 0x832094u);  // 002FA714 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA71E);  // 002FA719 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA71E add esp, 0x08
        return Ret(c);  // 002FA721 ret
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) | 0x4u));  // 002FA722 or byte ptr [ecx+0x02], 0x04
loc_002FA726:
    return Ret(c);  // 002FA726 ret
}
}  // namespace
DECOMP_FUNC(002F9710) { decomp::Turret_SetPitchSpeed(ctx); }
DECOMP_FUNC(002F9760) { decomp::Turret_SetYawSpeed(ctx); }
DECOMP_FUNC(002F97B0) { decomp::Turret_SetRightArc(ctx); }
DECOMP_FUNC(002F9800) { decomp::Turret_SetLeftArcNeg(ctx); }
DECOMP_FUNC(002F9850) { decomp::Turret_SetTopArc(ctx); }
DECOMP_FUNC(002F98A0) { decomp::Turret_SetBottomArc(ctx); }
DECOMP_FUNC(002FA070) { decomp::Turret_GetRange(ctx); }
DECOMP_FUNC(002FA0E0) { decomp::Turret_SetRange(ctx); }
DECOMP_FUNC(002FA160) { decomp::Turret_SetF54(ctx); }
DECOMP_FUNC(002FA250) { decomp::Turret_SetFlag10(ctx); }
DECOMP_FUNC(002FA3B0) { decomp::Turret_ClearTarget(ctx); }
DECOMP_FUNC(002FA420) { decomp::Turret_SetTarget(ctx); }
DECOMP_FUNC(002FA650) { decomp::Turret_ClearFlag4(ctx); }
DECOMP_FUNC(002FA6C0) { decomp::Turret_SetFlag4(ctx); }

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

// Vehicle_IsStopped (002F68F0): an entity handle: true when its vehicle (+0x248) has speed +0x180 <= 0 (va message when not player controlled, +0x297 != 2); false without one
void Vehicle_IsStopped(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F68F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F68F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F68F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F694D;  // 002F6900 jnl 0x002F694D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6902 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6909 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F694D;  // 002F690E jnz 0x002F694D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6910 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F694D;  // 002F6919 jz 0x002F694D
    Push(c, c.esi);  // 002F691B push esi
    c.esi = R32(c.eax + 0x248u);  // 002F691C mov esi, [eax+0x248]
    if (c.esi == 0) {  // 002F6924 jnz 0x002F692A
        SetLow8(c.eax, 0u);  // 002F6926 xor al, al
        c.esi = Pop(c);  // 002F6928 pop esi
        return Ret(c);  // 002F6929 ret
    }
    if (uint32_t(R8(c.eax + 0x297u)) != 0x2u) {  // 002F6931 jz 0x002F6940
        Push(c, 0x831888u);  // 002F6933 push 0x831888
        CallAt(c, 0x002A93D0, 0x002F693D);  // 002F6938 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 002F693D add esp, 0x04
    }
    c.eax = R32(c.esi + 0x180u);  // 002F6940 mov eax, [esi+0x180]
    SetLow8(c.eax, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002F6948 setle al
    c.esi = Pop(c);  // 002F694B pop esi
    return Ret(c);  // 002F694C ret
loc_002F694D:
    SetLow8(c.eax, 0u);  // 002F694D xor al, al
    return Ret(c);  // 002F694F ret
}

// Vehicle_ClearOverride (002F6B80): an entity handle: its vehicle's +0x190 cleared
void Vehicle_ClearOverride(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6B80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6B84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6B86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6BBF;  // 002F6B90 jnl 0x002F6BBF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6B92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6B99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6BBF;  // 002F6B9E jnz 0x002F6BBF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6BA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6BBF;  // 002F6BA9 jz 0x002F6BBF
    c.eax = R32(c.eax + 0x248u);  // 002F6BAB mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6BBF;  // 002F6BB3 jz 0x002F6BBF
    W32(c.eax + 0x190u, 0x0u);  // 002F6BB5 mov dword ptr [eax+0x190], 0x00
loc_002F6BBF:
    return Ret(c);  // 002F6BBF ret
}

// Vehicle_SetOverride (002F6BC0): an entity handle: its vehicle's +0x190 set to 1 and +0x194 to the byte argument
void Vehicle_SetOverride(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6BC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6BC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6BC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C0A;  // 002F6BD0 jnl 0x002F6C0A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6BD2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6BD9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C0A;  // 002F6BDE jnz 0x002F6C0A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6BE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6C0A;  // 002F6BE9 jz 0x002F6C0A
    c.eax = R32(c.eax + 0x248u);  // 002F6BEB mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6C0A;  // 002F6BF3 jz 0x002F6C0A
    c.ecx = uint32_t(R8(c.esp + 0x8u));  // 002F6BF5 movzx ecx, byte ptr [esp+0x08]
    W32(c.eax + 0x190u, 0x1u);  // 002F6BFA mov dword ptr [eax+0x190], 0x01
    W32(c.eax + 0x194u, c.ecx);  // 002F6C04 mov [eax+0x194], ecx
loc_002F6C0A:
    return Ret(c);  // 002F6C0A ret
}

// Vehicle_MakeUnusable (002F6C10): an entity handle: use flags cleared (+0x2a0 bit 0, +0x134 0x200000); va message when its owner (+0x1a0) is a live entity
void Vehicle_MakeUnusable(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6C10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6C14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6C16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C97;  // 002F6C20 jnl 0x002F6C97
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6C22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6C29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C97;  // 002F6C2E jnz 0x002F6C97
    Push(c, c.esi);  // 002F6C30 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002F6C31 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002F6C96;  // 002F6C3A jz 0x002F6C96
    c.ecx = R32(c.esi + 0x1A0u);  // 002F6C3C mov ecx, [esi+0x1A0]
    c.eax = c.ecx;  // 002F6C42 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6C44 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6C76;  // 002F6C4E jnl 0x002F6C76
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6C50 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6C57 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6C76;  // 002F6C5C jnz 0x002F6C76
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002F6C5E mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002F6C76;  // 002F6C67 jz 0x002F6C76
    Push(c, 0x83197Cu);  // 002F6C69 push 0x83197C
    CallAt(c, 0x002A93D0, 0x002F6C73);  // 002F6C6E call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002F6C73 add esp, 0x04
loc_002F6C76:
    c.ecx = R32(c.esi + 0x2A0u);  // 002F6C76 mov ecx, [esi+0x2A0]
    c.eax = R32(c.esi + 0x134u);  // 002F6C7C mov eax, [esi+0x134]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 002F6C82 and ecx, 0xFFFFFFFE
    c.eax = c.eax & 0xFFDFFFFFu;  // 002F6C85 and eax, 0xFFDFFFFF
    W32(c.esi + 0x2A0u, c.ecx);  // 002F6C8A mov [esi+0x2A0], ecx
    W32(c.esi + 0x134u, c.eax);  // 002F6C90 mov [esi+0x134], eax
loc_002F6C96:
    c.esi = Pop(c);  // 002F6C96 pop esi
loc_002F6C97:
    return Ret(c);  // 002F6C97 ret
}

// Vehicle_MakeUsable (002F6CA0): an entity handle: use flags set (+0x2a0 bit 0, +0x134 0x200000)
void Vehicle_MakeUsable(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6CA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6CA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6CA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6CEC;  // 002F6CB0 jnl 0x002F6CEC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6CB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6CB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6CEC;  // 002F6CBE jnz 0x002F6CEC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6CC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6CEC;  // 002F6CC9 jz 0x002F6CEC
    c.edx = R32(c.eax + 0x2A0u);  // 002F6CCB mov edx, [eax+0x2A0]
    c.ecx = R32(c.eax + 0x134u);  // 002F6CD1 mov ecx, [eax+0x134]
    c.edx = c.edx | 0x1u;  // 002F6CD7 or edx, 0x01
    c.ecx = c.ecx | 0x200000u;  // 002F6CDA or ecx, 0x200000
    W32(c.eax + 0x2A0u, c.edx);  // 002F6CE0 mov [eax+0x2A0], edx
    W32(c.eax + 0x134u, c.ecx);  // 002F6CE6 mov [eax+0x134], ecx
loc_002F6CEC:
    return Ret(c);  // 002F6CEC ret
}

// Vehicle_SetStopFlag (002F6D30): an entity handle: its vehicle's +0x200 set to 1
void Vehicle_SetStopFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6D30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6D34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6D36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6D6F;  // 002F6D40 jnl 0x002F6D6F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6D49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6D6F;  // 002F6D4E jnz 0x002F6D6F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6D6F;  // 002F6D59 jz 0x002F6D6F
    c.eax = R32(c.eax + 0x248u);  // 002F6D5B mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_002F6D6F;  // 002F6D63 jz 0x002F6D6F
    W32(c.eax + 0x200u, 0x1u);  // 002F6D65 mov dword ptr [eax+0x200], 0x01
loc_002F6D6F:
    return Ret(c);  // 002F6D6F ret
}

// Vehicle_GetSpeedMph (002F6DE0): an entity handle: its speed (+0x2fc) times 1/17.6 (0x83ee80) on the x87 stack, 0 without the entity
void Vehicle_GetSpeedMph(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6DE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6DE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6DE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6E18;  // 002F6DF0 jnl 0x002F6E18
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6DF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6DF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6E18;  // 002F6DFE jnz 0x002F6E18
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6E00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6E18;  // 002F6E09 jz 0x002F6E18
    x87_push(c, double(F(c.eax + 0x2FCu)));  // 002F6E0B fld [eax+0x2FC]
    { uint32_t ea = (uint32_t)(0x83EE80u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002F6E11 fmul [0x0083EE80]
    return Ret(c);  // 002F6E17 ret
loc_002F6E18:
    x87_push(c, double(F(0x83EAFCu)));  // 002F6E18 fld [0x0083EAFC]
    return Ret(c);  // 002F6E1E ret
}

// Vehicle_SetSpeedMph (002F7040): an entity handle: its vehicle's speed +0x17c set to the argument times 17.6 (va message when +0x297 is 2)
void Vehicle_SetSpeedMph(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7040 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7044 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7046 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F70A3;  // 002F7050 jnl 0x002F70A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7052 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7059 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F70A3;  // 002F705E jnz 0x002F70A3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7060 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F70A3;  // 002F7069 jz 0x002F70A3
    Push(c, c.esi);  // 002F706B push esi
    c.esi = R32(c.eax + 0x248u);  // 002F706C mov esi, [eax+0x248]
    if (c.esi != 0) {  // 002F7074 jz 0x002F70A2
        if (uint32_t(R8(c.eax + 0x297u)) == 0x2u) {  // 002F707D jnz 0x002F708C
            Push(c, 0x8319F4u);  // 002F707F push 0x8319F4
            CallAt(c, 0x002A93D0, 0x002F7089);  // 002F7084 call 0x002A93D0
            c.esp = c.esp + 0x4u;  // 002F7089 add esp, 0x04
        }
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F708C movss xmm0, dword ptr [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 002F7092 mulss xmm0, [0x0083EE64]
        W32(c.esi + 0x17Cu, c.xmm[0].u[0]);  // 002F709A movss [esi+0x17C], xmm0
    }
    c.esi = Pop(c);  // 002F70A2 pop esi
loc_002F70A3:
    return Ret(c);  // 002F70A3 ret
}

// Vehicle_AttachPath (002F7120): an entity handle and two handle words (none when -1): 0x24b1a0 run with them (ebx the first, the vehicle and the second pushed); va message when +0x297 is 2
void Vehicle_AttachPath(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7120 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7124 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7126 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7193;  // 002F7130 jnl 0x002F7193
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7132 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7139 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7193;  // 002F713E jnz 0x002F7193
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7140 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7193;  // 002F7149 jz 0x002F7193
    c.ecx = R32(c.esp + 0x8u);  // 002F714B mov ecx, [esp+0x08]
    Push(c, c.ebx);  // 002F714F push ebx
    c.ebx = R32(c.ecx);  // 002F7150 mov ebx, [ecx]
    if (c.ebx != 0xFFFFFFFFu) {  // 002F7155 jz 0x002F7192
        c.edx = R32(c.esp + 0x10u);  // 002F7157 mov edx, [esp+0x10]
        Push(c, c.edi);  // 002F715B push edi
        c.edi = R32(c.edx);  // 002F715C mov edi, [edx]
        if (c.edi != 0xFFFFFFFFu) {  // 002F7161 jz 0x002F7191
            Push(c, c.esi);  // 002F7163 push esi
            c.esi = R32(c.eax + 0x248u);  // 002F7164 mov esi, [eax+0x248]
            if (c.esi != 0) {  // 002F716C jz 0x002F7190
                if (uint32_t(R8(c.eax + 0x297u)) == 0x2u) {  // 002F7175 jnz 0x002F7184
                    Push(c, 0x8319F4u);  // 002F7177 push 0x8319F4
                    CallAt(c, 0x002A93D0, 0x002F7181);  // 002F717C call 0x002A93D0
                    c.esp = c.esp + 0x4u;  // 002F7181 add esp, 0x04
                }
                Push(c, c.edi);  // 002F7184 push edi
                Push(c, c.esi);  // 002F7185 push esi
                c.eax = c.ebx;  // 002F7186 mov eax, ebx
                CallAt(c, 0x0024B1A0, 0x002F718D);  // 002F7188 call 0x0024B1A0
                c.esp = c.esp + 0x8u;  // 002F718D add esp, 0x08
            }
            c.esi = Pop(c);  // 002F7190 pop esi
        }
        c.edi = Pop(c);  // 002F7191 pop edi
    }
    c.ebx = Pop(c);  // 002F7192 pop ebx
loc_002F7193:
    return Ret(c);  // 002F7193 ret
}
}  // namespace
DECOMP_FUNC(002F68F0) { decomp::Vehicle_IsStopped(ctx); }
DECOMP_FUNC(002F6B80) { decomp::Vehicle_ClearOverride(ctx); }
DECOMP_FUNC(002F6BC0) { decomp::Vehicle_SetOverride(ctx); }
DECOMP_FUNC(002F6C10) { decomp::Vehicle_MakeUnusable(ctx); }
DECOMP_FUNC(002F6CA0) { decomp::Vehicle_MakeUsable(ctx); }
DECOMP_FUNC(002F6D30) { decomp::Vehicle_SetStopFlag(ctx); }
DECOMP_FUNC(002F6DE0) { decomp::Vehicle_GetSpeedMph(ctx); }
DECOMP_FUNC(002F7040) { decomp::Vehicle_SetSpeedMph(ctx); }
DECOMP_FUNC(002F7120) { decomp::Vehicle_AttachPath(ctx); }

// ---- from veh_controller.cpp ----
// G_DObjSetBoneRotation: one bone of an entity's skeleton turned and moved by a controller (the vehicles' body,
// turret and barrel bones, from Vehicle_Controller), then the bone's children brought along, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function keeps the game's frame (16-byte aligned, 0x134 bytes) at the game's own esp: several of the rows it
// multiplies are 12-byte rows copied into 16-byte frame slots, whose fourth lane is whatever the frame held there
// (stale stack words from earlier calls, or values of this function's earlier steps). Those lanes reach the bone
// matrices on one path and the xmm registers left on the others, so the copies go through the same slots in the same
// order as the game's, and the callees run at the game's esp so the stack below holds the same words.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kAnglesToAxis = 0x002A45B0;        // AnglesToAxisLeft2(eax angles, axis): 9 floats
constexpr uint32_t kCalcBoneMatrix = 0x002D7850;      // (model, matrices, bone): the bone's matrix made current
constexpr uint32_t kVectorConstruct = 0x00011240;     // eh vector constructor iterator (array, size, count, ctor)
constexpr uint32_t kVec4Ctor = 0x0001B920;            // the 16-byte vector's constructor (returns this)
constexpr uint32_t kGetLodParts = 0x00014260;         // XModel_GetLodParts(edx model, eax lod)
constexpr uint32_t kArray48GetOrFirst = 0x0001EDB0;   // Array48_GetOrFirst(ecx array, eax index)
constexpr uint32_t kCalcBoneChildren = 0x002D7310;    // XModel_CalcBoneChildrenOrtho(model, matrices, parent)
constexpr uint32_t kOne = 0x0083EB20;                 // 1.0f
constexpr uint32_t kDefaultOrigin = 0x0082E290;       // the origin (4 dwords) used when none is given

// v through three rows, each product row first: px = r0 * v.x, py = r1 * v.y, pz = r2 * v.z
struct Combo {
    X86Xmm px, py, pz, sum;
};
}  // namespace

}  // namespace

namespace decomp::exact {
// G_DObjSetBoneRotation (cdecl: ent, origin, angles, bone, local): the entity's DObj (+0x22C) bone `bone` gets the
// controller's rotation (angles to axis, the identity without angles) and origin (the vec4 at 0x82E290 without one)
// as a local matrix M, after the bone's matrix is made current (0x2D7850). With `local` set, the bone's own rows are
// turned by M and its translation moved along them; otherwise the bone's base pose (its 48-byte entry: three 12-byte
// rows and a translation) is turned and moved by M and, for a bone with a parent, put under the parent's matrix.
// Then the bone's children follow (XModel_CalcBoneChildrenOrtho). Exits early, xmm untouched, without a DObj, models,
// matrices or a bone array. Registers as the game leaves them: eax/ecx/edx the last callee's, xmm0-5 the last
// products and sums of the path taken (2D7310 may leave them), xmm7 the origin
static void G_DObjSetBoneRotation(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002DE420 push ebp
    c.ebp = c.esp;  // 002DE421 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DE423 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x134u;  // 002DE426 sub esp, 0x134
    c.eax = R32(c.ebp + 0x8u);  // 002DE42C mov eax, [ebp+0x08]
    c.edx = R32(c.eax + 0x22Cu);  // 002DE42F mov edx, [eax+0x22C]
    ua = c.edx;
    Push(c, c.ebx);  // 002DE437 push ebx
    Push(c, c.esi);  // 002DE438 push esi
    Push(c, c.edi);  // 002DE439 push edi
    if (ua == 0) goto loc_002DF3A1;  // 002DE43A jz 0x002DF3A1
    c.edi = R32(c.edx + 0x38u);  // 002DE440 mov edi, [edx+0x38]
    ua = c.edi;
    W32(c.esp + 0x7Cu, c.edi);  // 002DE445 mov [esp+0x7C], edi
    if (ua == 0) goto loc_002DF3A1;  // 002DE449 jz 0x002DF3A1
    c.esi = R32(c.edi + 0x24u);  // 002DE44F mov esi, [edi+0x24]
    c.ecx = c.edi + 0x24u;  // 002DE452 lea ecx, [edi+0x24]
    c.eax = 0u;  // 002DE455 xor eax, eax
    if (c.esi != 0) goto loc_002DE46B;  // 002DE459 jnz 0x002DE46B
    goto loc_002DE460;  // 002DE45B jmp 0x002DE460
loc_002DE460:
    c.esi = R32(c.ecx + 0x4u);  // 002DE460 mov esi, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002DE463 add ecx, 0x04
    c.eax = c.eax + 1u;  // 002DE466 inc eax
    if (c.esi == 0) goto loc_002DE460;  // 002DE469 jz 0x002DE460
loc_002DE46B:
    c.eax = R32(c.edi + c.eax * 4 + 0x24u);  // 002DE46B mov eax, [edi+eax*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 002DE46F mov eax, [eax+0x08]
    c.ecx = R32(c.ebp + 0x14u);  // 002DE472 mov ecx, [ebp+0x14]
    c.esi = R32(c.eax + 0x10u);  // 002DE475 mov esi, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 002DE478 add eax, 0x10
    if (c.ecx >= c.esi) {  // 002DE47D jb 0x002DE481
        c.ecx = 0u;  // 002DE47F xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 002DE481 mov eax, [eax+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 002DE484 lea ecx, [ecx+ecx*2]
    c.ebx = R32(c.eax + c.ecx * 4 + 0x8u);  // 002DE487 mov ebx, [eax+ecx*4+0x08]
    c.eax = R32(c.edx + 0x20u);  // 002DE48B mov eax, [edx+0x20]
    if (c.eax == 0) goto loc_002DF3A1;  // 002DE490 jz 0x002DF3A1
    c.ecx = uint32_t(R8(c.edx + 0x60u));  // 002DE496 movzx ecx, byte ptr [edx+0x60]
    c.ecx = c.ecx << 6u;  // 002DE49A shl ecx, 0x06
    c.esi = c.ecx + c.eax * 1 + 0x30u;  // 002DE49D lea esi, [ecx+eax*1+0x30]
    ua = c.esi;
    W32(c.esp + 0x5Cu, c.esi);  // 002DE4A3 mov [esp+0x5C], esi
    if (ua == 0) goto loc_002DF3A1;  // 002DE4A7 jz 0x002DF3A1
    c.eax = R32(c.ebp + 0x10u);  // 002DE4AD mov eax, [ebp+0x10]
    if (c.eax == 0) goto loc_002DE574;  // 002DE4B2 jz 0x002DE574
    c.edx = c.esp + 0x80u;  // 002DE4B8 lea edx, [esp+0x80]
    Push(c, c.edx);  // 002DE4BF push edx
    CallAt(c, 0x002A45B0, 0x002DE4C5);  // 002DE4C0 call 0x002A45B0
    c.eax = R32(c.ebp + 0x10u);  // 002DE4C5 mov eax, [ebp+0x10]
    c.esp = c.esp + 0x4u;  // 002DE4C8 add esp, 0x04
    if (c.eax == 0) goto loc_002DE574;  // 002DE4CD jz 0x002DE574
    c.eax = R32(c.esp + 0x80u);  // 002DE4D3 mov eax, [esp+0x80]
    c.ecx = R32(c.esp + 0x84u);  // 002DE4DA mov ecx, [esp+0x84]
    c.edx = R32(c.esp + 0x88u);  // 002DE4E1 mov edx, [esp+0x88]
    W32(c.esp + 0xC0u, c.eax);  // 002DE4E8 mov [esp+0xC0], eax
    c.eax = R32(c.esp + 0x8Cu);  // 002DE4EF mov eax, [esp+0x8C]
    W32(c.esp + 0xC4u, c.ecx);  // 002DE4F6 mov [esp+0xC4], ecx
    c.ecx = R32(c.esp + 0x90u);  // 002DE4FD mov ecx, [esp+0x90]
    W32(c.esp + 0xC8u, c.edx);  // 002DE504 mov [esp+0xC8], edx
    c.edx = R32(c.esp + 0x94u);  // 002DE50B mov edx, [esp+0x94]
    W32(c.esp + 0x40u, c.eax);  // 002DE512 mov [esp+0x40], eax
    c.eax = R32(c.esp + 0x98u);  // 002DE516 mov eax, [esp+0x98]
    W32(c.esp + 0x44u, c.ecx);  // 002DE51D mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 002DE521 mov ecx, [esp+0x9C]
    W32(c.esp + 0x48u, c.edx);  // 002DE528 mov [esp+0x48], edx
    c.edx = R32(c.esp + 0xA0u);  // 002DE52C mov edx, [esp+0xA0]
    W32(c.esp + 0x20u, c.eax);  // 002DE533 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 002DE537 mov [esp+0x24], ecx
    c.eax = c.esp + 0xC0u;  // 002DE53B lea eax, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE542 movups xmm0, [eax]
    W32(c.esp + 0x28u, c.edx);  // 002DE545 mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE549 movaps [esp+0x110], xmm0
    c.ecx = c.esp + 0x40u;  // 002DE551 lea ecx, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE555 movups xmm0, [ecx]
    c.edx = c.esp + 0x20u;  // 002DE558 lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE55C movaps [esp+0x120], xmm0
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE564 movups xmm0, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE567 movaps [esp+0x130], xmm0
    goto loc_002DE686;  // 002DE56F jmp 0x002DE686
loc_002DE574:
    c.xmm[0] = X86Xmm{};  // 002DE574 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 002DE577 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DE57F movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002DE585 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002DE58B movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002DE591 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE597 movaps xmm2, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002DE59C movaps [esp+0x20], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DE5A1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002DE5A7 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002DE5AD movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002DE5B3 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE5B9 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002DE5BE movss [esp+0x1C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002DE5C4 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002DE5CA movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002DE5D0 movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE5D6 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE5DB movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 002DE5E0 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 002DE5E4 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 002DE5E8 mov edx, [esp+0x18]
    W32(c.esp + 0x84u, c.ecx);  // 002DE5EC mov [esp+0x84], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002DE5F3 movaps [esp+0x30], xmm2
    c.ecx = R32(c.esp + 0x30u);  // 002DE5F8 mov ecx, [esp+0x30]
    W32(c.esp + 0x80u, c.eax);  // 002DE5FC mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x1Cu);  // 002DE603 mov eax, [esp+0x1C]
    W32(c.esp + 0x88u, c.edx);  // 002DE607 mov [esp+0x88], edx
    c.edx = R32(c.esp + 0x34u);  // 002DE60E mov edx, [esp+0x34]
    W32(c.esp + 0x90u, c.ecx);  // 002DE612 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002DE619 mov ecx, [esp+0x3C]
    W32(c.esp + 0x8Cu, c.eax);  // 002DE61D mov [esp+0x8C], eax
    c.eax = R32(c.esp + 0x38u);  // 002DE624 mov eax, [esp+0x38]
    W32(c.esp + 0x94u, c.edx);  // 002DE628 mov [esp+0x94], edx
    c.edx = R32(c.esp + 0x20u);  // 002DE62F mov edx, [esp+0x20]
    W32(c.esp + 0x9Cu, c.ecx);  // 002DE633 mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 002DE63A mov ecx, [esp+0x28]
    W32(c.esp + 0x98u, c.eax);  // 002DE63E mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x24u);  // 002DE645 mov eax, [esp+0x24]
    W32(c.esp + 0xA0u, c.edx);  // 002DE649 mov [esp+0xA0], edx
    c.edx = R32(c.esp + 0x2Cu);  // 002DE650 mov edx, [esp+0x2C]
    W32(c.esp + 0xA8u, c.ecx);  // 002DE654 mov [esp+0xA8], ecx
    c.ecx = 0xCu;  // 002DE65B mov ecx, 0x0C
    c.esi = c.esp + 0x80u;  // 002DE660 lea esi, [esp+0x80]
    c.edi = c.esp + 0x110u;  // 002DE667 lea edi, [esp+0x110]
    W32(c.esp + 0xA4u, c.eax);  // 002DE66E mov [esp+0xA4], eax
    W32(c.esp + 0xACu, c.edx);  // 002DE675 mov [esp+0xAC], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002DE67C rep movsd
    c.edi = R32(c.esp + 0x7Cu);  // 002DE67E mov edi, [esp+0x7C]
    c.esi = R32(c.esp + 0x5Cu);  // 002DE682 mov esi, [esp+0x5C]
loc_002DE686:
    c.eax = R32(c.ebp + 0xCu);  // 002DE686 mov eax, [ebp+0x0C]
    if (c.eax != 0) {  // 002DE68B jz 0x002DE697
        { uint32_t ea = (uint32_t)(c.eax); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 002DE68D movups xmm7, [eax]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 002DE690 movaps [esp+0x10], xmm7
        goto loc_002DE6C2;  // 002DE695 jmp 0x002DE6C2
    }
    c.eax = R32(0x82E290u);  // 002DE697 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002DE69C mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 002DE6A2 mov edx, [0x0082E298]
    W32(c.esp + 0x10u, c.eax);  // 002DE6A8 mov [esp+0x10], eax
    c.eax = R32(0x82E29Cu);  // 002DE6AC mov eax, [0x0082E29C]
    W32(c.esp + 0x14u, c.ecx);  // 002DE6B1 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 002DE6B5 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002DE6B9 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 002DE6BD movaps xmm7, [esp+0x10]
loc_002DE6C2:
    c.ecx = R32(c.ebp + 0x14u);  // 002DE6C2 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 002DE6C5 push ecx
    Push(c, c.esi);  // 002DE6C6 push esi
    Push(c, c.edi);  // 002DE6C7 push edi
    CallAt(c, 0x002D7850, 0x002DE6CD);  // 002DE6C8 call 0x002D7850
    c.eax = R32(c.esp + 0x20u);  // 002DE6CD mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 002DE6D1 mov edx, [esp+0x1C]
    c.ecx = 0xCu;  // 002DE6D5 mov ecx, 0x0C
    c.esi = c.esp + 0x11Cu;  // 002DE6DA lea esi, [esp+0x11C]
    c.edi = c.esp + 0xDCu;  // 002DE6E1 lea edi, [esp+0xDC]
    x86_rep_movs(c, kernel::g_base, 4);  // 002DE6E8 rep movsd
    c.ecx = R32(c.esp + 0x24u);  // 002DE6EA mov ecx, [esp+0x24]
    W32(c.esp + 0x110u, c.eax);  // 002DE6EE mov [esp+0x110], eax
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x18u)));  // 002DE6F5 mov al, byte ptr [ebp+0x18]
    W32(c.esp + 0x10Cu, c.edx);  // 002DE6F8 mov [esp+0x10C], edx
    c.edx = R32(c.esp + 0x28u);  // 002DE6FF mov edx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 002DE703 add esp, 0x0C
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x108u, c.ecx);  // 002DE708 mov [esp+0x108], ecx
    W32(c.esp + 0x10Cu, c.edx);  // 002DE70F mov [esp+0x10C], edx
    if (ua != 0) {  // 002DE716 jz 0x002DEA6A
        c.eax = R32(c.ebp + 0x14u);  // 002DE71C mov eax, [ebp+0x14]
        c.ecx = R32(c.esp + 0x5Cu);  // 002DE71F mov ecx, [esp+0x5C]
        c.eax = c.eax << 6u;  // 002DE723 shl eax, 0x06
        c.eax = c.eax + c.ecx;  // 002DE726 add eax, ecx
        c.edx = c.eax;  // 002DE728 mov edx, eax
        c.ecx = R32(c.edx);  // 002DE72A mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 002DE72C mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002DE730 mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 002DE733 mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002DE737 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002DE73A mov edx, [edx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 002DE73D mov [esp+0x28], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE741 movaps xmm0, [esp+0xD0]
        W32(c.esp + 0x2Cu, c.edx);  // 002DE749 mov [esp+0x2C], edx
        c.edx = c.eax + 0x10u;  // 002DE74D lea edx, [eax+0x10]
        c.ecx = c.edx;  // 002DE750 mov ecx, edx
        c.esi = R32(c.ecx);  // 002DE752 mov esi, [ecx]
        W32(c.esp + 0x30u, c.esi);  // 002DE754 mov [esp+0x30], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE758 mov esi, [ecx+0x04]
        W32(c.esp + 0x34u, c.esi);  // 002DE75B mov [esp+0x34], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE75F mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE762 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x3Cu, c.ecx);  // 002DE765 mov [esp+0x3C], ecx
        W32(c.esp + 0x38u, c.esi);  // 002DE769 mov [esp+0x38], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DE76D movaps xmm3, [esp+0x30]
        c.ebx = c.eax + 0x20u;  // 002DE772 lea ebx, [eax+0x20]
        c.ecx = c.ebx;  // 002DE775 mov ecx, ebx
        c.esi = R32(c.ecx);  // 002DE777 mov esi, [ecx]
        W32(c.esp + 0x10u, c.esi);  // 002DE779 mov [esp+0x10], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE77D mov esi, [ecx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 002DE780 mov [esp+0x14], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE784 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE787 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 002DE78A mov [esp+0x1C], ecx
        W32(c.esp + 0x18u, c.esi);  // 002DE78E mov [esp+0x18], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE792 movaps xmm2, [esp+0x10]
        c.xmm[1] = c.xmm[0];  // 002DE797 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DE79A shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DE79E mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 002DE7A1 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DE7A4 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DE7A8 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 002DE7AB movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DE7AE shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE7B2 movaps xmm0, [esp+0x20]
        c.ecx = c.eax;  // 002DE7B7 mov ecx, eax
        c.esi = R32(c.ecx);  // 002DE7B9 mov esi, [ecx]
        W32(c.esp + 0x20u, c.esi);  // 002DE7BB mov [esp+0x20], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE7BF mov esi, [ecx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 002DE7C2 mov [esp+0x24], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE7C6 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE7C9 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 002DE7CC mov [esp+0x2C], ecx
        W32(c.esp + 0x28u, c.esi);  // 002DE7D0 mov [esp+0x28], esi
        c.ecx = c.edx;  // 002DE7D4 mov ecx, edx
        c.esi = R32(c.ecx);  // 002DE7D6 mov esi, [ecx]
        W32(c.esp + 0x30u, c.esi);  // 002DE7D8 mov [esp+0x30], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE7DC mov esi, [ecx+0x04]
        W32(c.esp + 0x34u, c.esi);  // 002DE7DF mov [esp+0x34], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE7E3 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE7E6 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x3Cu, c.ecx);  // 002DE7E9 mov [esp+0x3C], ecx
        W32(c.esp + 0x38u, c.esi);  // 002DE7ED mov [esp+0x38], esi
        c.ecx = c.ebx;  // 002DE7F1 mov ecx, ebx
        c.esi = R32(c.ecx);  // 002DE7F3 mov esi, [ecx]
        W32(c.esp + 0x10u, c.esi);  // 002DE7F5 mov [esp+0x10], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE7F9 mov esi, [ecx+0x04]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DE7FC mulps xmm0, xmm1
        W32(c.esp + 0x14u, c.esi);  // 002DE7FF mov [esp+0x14], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE803 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE806 mov ecx, [ecx+0x0C]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE809 addps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE80C addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE80F movaps [esp+0x40], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE814 movaps xmm0, [esp+0xE0]
        W32(c.esp + 0x18u, c.esi);  // 002DE81C mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.ecx);  // 002DE820 mov [esp+0x1C], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE824 movaps xmm2, [esp+0x10]
        c.xmm[1] = c.xmm[0];  // 002DE829 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DE82C shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DE830 mulps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DE833 movaps xmm3, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 002DE838 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DE83B shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DE83F mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 002DE842 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DE845 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE849 movaps xmm0, [esp+0x20]
        c.ecx = c.eax;  // 002DE84E mov ecx, eax
        c.esi = R32(c.ecx);  // 002DE850 mov esi, [ecx]
        W32(c.esp + 0x20u, c.esi);  // 002DE852 mov [esp+0x20], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE856 mov esi, [ecx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 002DE859 mov [esp+0x24], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE85D mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE860 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 002DE863 mov [esp+0x2C], ecx
        W32(c.esp + 0x28u, c.esi);  // 002DE867 mov [esp+0x28], esi
        c.ecx = c.edx;  // 002DE86B mov ecx, edx
        c.esi = R32(c.ecx);  // 002DE86D mov esi, [ecx]
        W32(c.esp + 0x30u, c.esi);  // 002DE86F mov [esp+0x30], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE873 mov esi, [ecx+0x04]
        W32(c.esp + 0x34u, c.esi);  // 002DE876 mov [esp+0x34], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE87A mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE87D mov ecx, [ecx+0x0C]
        W32(c.esp + 0x3Cu, c.ecx);  // 002DE880 mov [esp+0x3C], ecx
        W32(c.esp + 0x38u, c.esi);  // 002DE884 mov [esp+0x38], esi
        c.ecx = c.ebx;  // 002DE888 mov ecx, ebx
        c.esi = R32(c.ecx);  // 002DE88A mov esi, [ecx]
        W32(c.esp + 0x10u, c.esi);  // 002DE88C mov [esp+0x10], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE890 mov esi, [ecx+0x04]
        W32(c.esp + 0x14u, c.esi);  // 002DE893 mov [esp+0x14], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE897 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE89A mov ecx, [ecx+0x0C]
        W32(c.esp + 0x1Cu, c.ecx);  // 002DE89D mov [esp+0x1C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 002DE8A1 mov ecx, [esp+0x40]
        W32(c.esp + 0x80u, c.ecx);  // 002DE8A5 mov [esp+0x80], ecx
        c.ecx = R32(c.esp + 0x44u);  // 002DE8AC mov ecx, [esp+0x44]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DE8B0 mulps xmm0, xmm1
        W32(c.esp + 0x84u, c.ecx);  // 002DE8B3 mov [esp+0x84], ecx
        c.ecx = R32(c.esp + 0x48u);  // 002DE8BA mov ecx, [esp+0x48]
        W32(c.esp + 0x88u, c.ecx);  // 002DE8BE mov [esp+0x88], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 002DE8C5 mov ecx, [esp+0x4C]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE8C9 addps xmm0, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DE8CC movaps xmm3, [esp+0x30]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE8D1 addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE8D4 movaps [esp+0xC0], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE8DC movaps xmm0, [esp+0xF0]
        W32(c.esp + 0x8Cu, c.ecx);  // 002DE8E4 mov [esp+0x8C], ecx
        c.ecx = R32(c.esp + 0xC0u);  // 002DE8EB mov ecx, [esp+0xC0]
        c.xmm[1] = c.xmm[0];  // 002DE8F2 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DE8F5 shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0x90u, c.ecx);  // 002DE8F9 mov [esp+0x90], ecx
        c.ecx = R32(c.esp + 0xC4u);  // 002DE900 mov ecx, [esp+0xC4]
        W32(c.esp + 0x18u, c.esi);  // 002DE907 mov [esp+0x18], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE90B movaps xmm2, [esp+0x10]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DE910 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 002DE913 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DE916 shufps xmm1, xmm0, 0x55
        W32(c.esp + 0x94u, c.ecx);  // 002DE91A mov [esp+0x94], ecx
        c.ecx = R32(c.esp + 0xC8u);  // 002DE921 mov ecx, [esp+0xC8]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DE928 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 002DE92B movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DE92E shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DE932 movaps xmm0, [esp+0x20]
        W32(c.esp + 0x98u, c.ecx);  // 002DE937 mov [esp+0x98], ecx
        c.ecx = R32(c.esp + 0xCCu);  // 002DE93E mov ecx, [esp+0xCC]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DE945 mulps xmm0, xmm1
        W32(c.esp + 0x9Cu, c.ecx);  // 002DE948 mov [esp+0x9C], ecx
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE94F addps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DE952 addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DE955 movaps [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 002DE95A mov ecx, [esp+0x10]
        W32(c.esp + 0xA0u, c.ecx);  // 002DE95E mov [esp+0xA0], ecx
        c.ecx = R32(c.esp + 0x14u);  // 002DE965 mov ecx, [esp+0x14]
        W32(c.esp + 0xA4u, c.ecx);  // 002DE969 mov [esp+0xA4], ecx
        c.ecx = R32(c.esp + 0x18u);  // 002DE970 mov ecx, [esp+0x18]
        W32(c.esp + 0xA8u, c.ecx);  // 002DE974 mov [esp+0xA8], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002DE97B mov ecx, [esp+0x1C]
        W32(c.esp + 0xACu, c.ecx);  // 002DE97F mov [esp+0xAC], ecx
        c.ecx = 0xCu;  // 002DE986 mov ecx, 0x0C
        c.esi = c.esp + 0x80u;  // 002DE98B lea esi, [esp+0x80]
        c.edi = c.eax;  // 002DE992 mov edi, eax
        x86_rep_movs(c, kernel::g_base, 4);  // 002DE994 rep movsd
        c.ecx = c.eax;  // 002DE996 mov ecx, eax
        c.esi = R32(c.ecx);  // 002DE998 mov esi, [ecx]
        W32(c.esp + 0x20u, c.esi);  // 002DE99A mov [esp+0x20], esi
        c.esi = R32(c.ecx + 0x4u);  // 002DE99E mov esi, [ecx+0x04]
        W32(c.esp + 0x24u, c.esi);  // 002DE9A1 mov [esp+0x24], esi
        c.esi = R32(c.ecx + 0x8u);  // 002DE9A5 mov esi, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DE9A8 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 002DE9AB mov [esp+0x2C], ecx
        c.ecx = R32(c.edx);  // 002DE9AF mov ecx, [edx]
        W32(c.esp + 0x30u, c.ecx);  // 002DE9B1 mov [esp+0x30], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002DE9B5 mov ecx, [edx+0x04]
        W32(c.esp + 0x34u, c.ecx);  // 002DE9B8 mov [esp+0x34], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002DE9BC mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002DE9BF mov edx, [edx+0x0C]
        W32(c.esp + 0x38u, c.ecx);  // 002DE9C2 mov [esp+0x38], ecx
        c.ecx = R32(c.ebx);  // 002DE9C6 mov ecx, [ebx]
        W32(c.esp + 0x10u, c.ecx);  // 002DE9C8 mov [esp+0x10], ecx
        c.ecx = R32(c.ebx + 0x8u);  // 002DE9CC mov ecx, [ebx+0x08]
        W32(c.esp + 0x3Cu, c.edx);  // 002DE9CF mov [esp+0x3C], edx
        c.edx = R32(c.ebx + 0x4u);  // 002DE9D3 mov edx, [ebx+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DE9D6 movaps xmm2, [esp+0x30]
        W32(c.esp + 0x14u, c.edx);  // 002DE9DB mov [esp+0x14], edx
        c.edx = R32(c.ebx + 0xCu);  // 002DE9DF mov edx, [ebx+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 002DE9E2 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 002DE9E6 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DE9EA movaps xmm1, [esp+0x10]
        c.ecx = c.eax + 0x30u;  // 002DE9EF lea ecx, [eax+0x30]
        c.edx = R32(c.ecx);  // 002DE9F2 mov edx, [ecx]
        W32(c.esp + 0x40u, c.edx);  // 002DE9F4 mov [esp+0x40], edx
        c.edx = R32(c.ecx + 0x4u);  // 002DE9F8 mov edx, [ecx+0x04]
        W32(c.esp + 0x44u, c.edx);  // 002DE9FB mov [esp+0x44], edx
        c.edx = R32(c.ecx + 0x8u);  // 002DE9FF mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 002DEA02 mov ecx, [ecx+0x0C]
        c.xmm[0] = c.xmm[7];  // 002DEA05 movaps xmm0, xmm7
        { X86Xmm a = c.xmm[0], b = c.xmm[7]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002DEA08 shufps xmm0, xmm7, 0xAA
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DEA0C mulps xmm1, xmm0
        c.xmm[0] = c.xmm[7];  // 002DEA0F movaps xmm0, xmm7
        { X86Xmm a = c.xmm[0], b = c.xmm[7]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 002DEA12 shufps xmm0, xmm7, 0x55
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DEA16 mulps xmm2, xmm0
        W32(c.esp + 0x28u, c.esi);  // 002DEA19 mov [esp+0x28], esi
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEA1D movaps xmm3, [esp+0x20]
        W32(c.esp + 0x48u, c.edx);  // 002DEA22 mov [esp+0x48], edx
        W32(c.esp + 0x4Cu, c.ecx);  // 002DEA26 mov [esp+0x4C], ecx
        c.xmm[0] = c.xmm[7];  // 002DEA2A movaps xmm0, xmm7
        { X86Xmm a = c.xmm[0], b = c.xmm[7]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DEA2D shufps xmm0, xmm7, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEA31 mulps xmm3, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DEA34 movaps xmm0, [esp+0x40]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEA39 addps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEA3C addps xmm0, xmm2
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEA3F addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DEA42 movaps [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 002DEA47 mov edx, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 002DEA4B mov ecx, [esp+0x14]
        c.eax = c.eax + 0x30u;  // 002DEA4F add eax, 0x30
        W32(c.eax, c.edx);  // 002DEA52 mov [eax], edx
        c.edx = R32(c.esp + 0x18u);  // 002DEA54 mov edx, [esp+0x18]
        W32(c.eax + 0x4u, c.ecx);  // 002DEA58 mov [eax+0x04], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002DEA5B mov ecx, [esp+0x1C]
        W32(c.eax + 0x8u, c.edx);  // 002DEA5F mov [eax+0x08], edx
        W32(c.eax + 0xCu, c.ecx);  // 002DEA62 mov [eax+0x0C], ecx
        goto loc_002DF38B;  // 002DEA65 jmp 0x002DF38B
    }
    if (int32_t(c.ebx) < 0) goto loc_002DF052;  // 002DEA6C jl 0x002DF052
    c.eax = R32(c.esp + 0x7Cu);  // 002DEA72 mov eax, [esp+0x7C]
    c.edx = R32(c.eax + 0x24u);  // 002DEA76 mov edx, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 002DEA79 add eax, 0x24
    c.ecx = 0u;  // 002DEA7C xor ecx, ecx
    if (c.edx != 0) goto loc_002DEA8D;  // 002DEA80 jnz 0x002DEA8D
loc_002DEA82:
    c.edx = R32(c.eax + 0x4u);  // 002DEA82 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002DEA85 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002DEA88 inc ecx
    if (c.edx == 0) goto loc_002DEA82;  // 002DEA8B jz 0x002DEA82
loc_002DEA8D:
    c.edx = R32(c.esp + 0x7Cu);  // 002DEA8D mov edx, [esp+0x7C]
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002DEA91 mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002DEA95 mov ecx, [eax+0x08]
    c.eax = R32(c.ebp + 0x14u);  // 002DEA98 mov eax, [ebp+0x14]
    if (c.eax >= R32(c.ecx)) {  // 002DEA9D jb 0x002DEAA1
        c.eax = 0u;  // 002DEA9F xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002DEAA1 mov edx, [ecx+0x04]
    c.esi = R32(c.esp + 0x5Cu);  // 002DEAA4 mov esi, [esp+0x5C]
    c.edi = c.esi;  // 002DEAA8 mov edi, esi
    c.ecx = c.esp + 0xD0u;  // 002DEAAA lea ecx, [esp+0xD0]
    W32(c.esp + 0xC0u, c.ecx);  // 002DEAB1 mov [esp+0xC0], ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002DEAB8 mov ecx, [ebp+0x14]
    c.eax = c.eax + c.eax * 2;  // 002DEABB lea eax, [eax+eax*2]
    c.ecx = c.ecx << 6u;  // 002DEABE shl ecx, 0x06
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DEAC1 movaps xmm0, [esp+0xD0]
    c.eax = c.eax << 4u;  // 002DEAC9 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 002DEACC add eax, edx
    W32(c.esp + 0xC4u, c.eax);  // 002DEACE mov [esp+0xC4], eax
    c.ebx = c.ebx << 6u;  // 002DEAD5 shl ebx, 0x06
    c.ebx = c.ebx + c.esi;  // 002DEAD8 add ebx, esi
    c.ecx = c.ecx + c.edi;  // 002DEADA add ecx, edi
    W32(c.esp + 0xBCu, c.ecx);  // 002DEADC mov [esp+0xBC], ecx
    c.edx = c.eax;  // 002DEAE3 mov edx, eax
    c.ecx = R32(c.edx);  // 002DEAE5 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 002DEAE7 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DEAEB mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DEAEE mov edx, [edx+0x08]
    W32(c.esp + 0x38u, c.edx);  // 002DEAF1 mov [esp+0x38], edx
    W32(c.esp + 0x34u, c.ecx);  // 002DEAF5 mov [esp+0x34], ecx
    c.ecx = c.eax + 0xCu;  // 002DEAF9 lea ecx, [eax+0x0C]
    c.edx = c.ecx;  // 002DEAFC mov edx, ecx
    c.esi = R32(c.edx);  // 002DEAFE mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 002DEB00 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 002DEB04 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DEB07 mov edx, [edx+0x08]
    W32(c.esp + 0x44u, c.esi);  // 002DEB0A mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.edx);  // 002DEB0E mov [esp+0x48], edx
    c.edx = c.eax + 0x18u;  // 002DEB12 lea edx, [eax+0x18]
    c.esi = c.edx;  // 002DEB15 mov esi, edx
    c.edi = R32(c.esi);  // 002DEB17 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 002DEB19 mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 002DEB1D mov edi, [esi+0x04]
    c.esi = R32(c.esi + 0x8u);  // 002DEB20 mov esi, [esi+0x08]
    W32(c.esp + 0x28u, c.esi);  // 002DEB23 mov [esp+0x28], esi
    W32(c.esp + 0x24u, c.edi);  // 002DEB27 mov [esp+0x24], edi
    c.xmm[1] = c.xmm[0];  // 002DEB2B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DEB2E shufps xmm1, xmm0, 0xAA
    c.esi = c.esp + 0x20u;  // 002DEB32 lea esi, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DEB36 movups xmm2, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DEB39 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002DEB3C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DEB3F shufps xmm1, xmm0, 0x55
    c.esi = c.esp + 0x40u;  // 002DEB43 lea esi, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEB47 movups xmm3, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEB4A mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002DEB4D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DEB50 shufps xmm1, xmm0, 0x00
    c.esi = c.esp + 0x30u;  // 002DEB54 lea esi, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DEB58 movups xmm0, [esi]
    c.esi = c.eax;  // 002DEB5B mov esi, eax
    c.edi = R32(c.esi);  // 002DEB5D mov edi, [esi]
    W32(c.esp + 0x40u, c.edi);  // 002DEB5F mov [esp+0x40], edi
    c.edi = R32(c.esi + 0x4u);  // 002DEB63 mov edi, [esi+0x04]
    c.esi = R32(c.esi + 0x8u);  // 002DEB66 mov esi, [esi+0x08]
    W32(c.esp + 0x48u, c.esi);  // 002DEB69 mov [esp+0x48], esi
    W32(c.esp + 0x44u, c.edi);  // 002DEB6D mov [esp+0x44], edi
    c.esi = c.ecx;  // 002DEB71 mov esi, ecx
    c.edi = R32(c.esi);  // 002DEB73 mov edi, [esi]
    W32(c.esp + 0x20u, c.edi);  // 002DEB75 mov [esp+0x20], edi
    c.edi = R32(c.esi + 0x4u);  // 002DEB79 mov edi, [esi+0x04]
    c.esi = R32(c.esi + 0x8u);  // 002DEB7C mov esi, [esi+0x08]
    W32(c.esp + 0x28u, c.esi);  // 002DEB7F mov [esp+0x28], esi
    W32(c.esp + 0x24u, c.edi);  // 002DEB83 mov [esp+0x24], edi
    c.esi = c.edx;  // 002DEB87 mov esi, edx
    c.edi = R32(c.esi);  // 002DEB89 mov edi, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DEB8B mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DEB8E movaps xmm1, [esp+0xE0]
    W32(c.esp + 0x30u, c.edi);  // 002DEB96 mov [esp+0x30], edi
    c.edi = R32(c.esi + 0x4u);  // 002DEB9A mov edi, [esi+0x04]
    c.esi = R32(c.esi + 0x8u);  // 002DEB9D mov esi, [esi+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEBA0 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEBA3 addps xmm0, xmm2
    W32(c.esp + 0x38u, c.esi);  // 002DEBA6 mov [esp+0x38], esi
    c.xmm[2] = c.xmm[1];  // 002DEBAA movaps xmm2, xmm1
    W32(c.esp + 0x34u, c.edi);  // 002DEBAD mov [esp+0x34], edi
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DEBB1 shufps xmm2, xmm1, 0xAA
    c.esi = c.esp + 0x30u;  // 002DEBB5 lea esi, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEBB9 movups xmm3, [esi]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEBBC mulps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002DEBBF movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002DEBC2 shufps xmm2, xmm1, 0x55
    c.esi = c.esp + 0x20u;  // 002DEBC6 lea esi, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DEBCA movups xmm4, [esi]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DEBCD mulps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 002DEBD0 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DEBD3 shufps xmm2, xmm1, 0x00
    c.esi = c.esp + 0x40u;  // 002DEBD7 lea esi, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DEBDB movups xmm1, [esi]
    c.esi = R32(c.eax);  // 002DEBDE mov esi, [eax]
    W32(c.esp + 0x40u, c.esi);  // 002DEBE0 mov [esp+0x40], esi
    c.esi = R32(c.eax + 0x4u);  // 002DEBE4 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002DEBE7 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 002DEBEA mov [esp+0x48], eax
    c.eax = R32(c.ecx);  // 002DEBEE mov eax, [ecx]
    W32(c.esp + 0x20u, c.eax);  // 002DEBF0 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x4u);  // 002DEBF4 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002DEBF7 mov ecx, [ecx+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 002DEBFA mov [esp+0x28], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DEBFE mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 002DEC01 mov [esp+0x24], eax
    c.eax = R32(c.edx);  // 002DEC05 mov eax, [edx]
    c.edx = R32(c.edx + 0x8u);  // 002DEC07 mov edx, [edx+0x08]
    W32(c.esp + 0x38u, c.edx);  // 002DEC0A mov [esp+0x38], edx
    W32(c.esp + 0x34u, c.ecx);  // 002DEC0E mov [esp+0x34], ecx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DEC12 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DEC15 movaps xmm2, [esp+0xF0]
    W32(c.esp + 0x30u, c.eax);  // 002DEC1D mov [esp+0x30], eax
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEC21 addps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEC24 addps xmm1, xmm3
    c.xmm[3] = c.xmm[2];  // 002DEC27 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002DEC2A shufps xmm3, xmm2, 0xAA
    c.eax = c.esp + 0x30u;  // 002DEC2E lea eax, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DEC32 movups xmm4, [eax]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DEC35 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[2];  // 002DEC38 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002DEC3B shufps xmm3, xmm2, 0x55
    c.ecx = c.esp + 0x20u;  // 002DEC3F lea ecx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002DEC43 movups xmm5, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002DEC46 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 002DEC49 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002DEC4C shufps xmm3, xmm2, 0x00
    W32(c.esp + 0x44u, c.esi);  // 002DEC50 mov [esp+0x44], esi
    c.edx = c.esp + 0x40u;  // 002DEC54 lea edx, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DEC58 movups xmm2, [edx]
    c.eax = c.ebx;  // 002DEC5B mov eax, ebx
    c.ecx = R32(c.eax);  // 002DEC5D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DEC5F mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002DEC62 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002DEC66 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002DEC69 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002DEC6D mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002DEC70 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002DEC74 mov [esp+0x2C], edx
    c.eax = c.ebx + 0x10u;  // 002DEC78 lea eax, [ebx+0x10]
    c.ecx = c.eax;  // 002DEC7B mov ecx, eax
    c.edx = R32(c.ecx);  // 002DEC7D mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 002DEC7F mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DEC83 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002DEC86 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DEC8A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DEC8D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002DEC90 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 002DEC94 mov [esp+0x3C], ecx
    c.ecx = c.ebx + 0x20u;  // 002DEC98 lea ecx, [ebx+0x20]
    c.edx = c.ecx;  // 002DEC9B mov edx, ecx
    c.esi = R32(c.edx);  // 002DEC9D mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002DEC9F mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002DECA3 mov esi, [edx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DECA6 mulps xmm2, xmm3
    W32(c.esp + 0x14u, c.esi);  // 002DECA9 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002DECAD mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DECB0 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002DECB3 addps xmm2, xmm5
    c.xmm[3] = c.xmm[0];  // 002DECB6 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002DECB9 addps xmm2, xmm4
    W32(c.esp + 0x18u, c.esi);  // 002DECBC mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edx);  // 002DECC0 mov [esp+0x1C], edx
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 002DECC4 shufps xmm3, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DECC8 movaps xmm4, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002DECCD movaps xmm5, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DECD2 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[0];  // 002DECD5 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002DECD8 shufps xmm3, xmm0, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002DECDC mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 002DECDF movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002DECE2 shufps xmm3, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DECE6 movaps xmm0, [esp+0x20]
    c.edx = c.ebx;  // 002DECEB mov edx, ebx
    c.esi = R32(c.edx);  // 002DECED mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002DECEF mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002DECF3 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002DECF6 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002DECFA mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DECFD mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002DED00 mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 002DED04 mov [esp+0x28], esi
    c.edx = c.eax;  // 002DED08 mov edx, eax
    c.esi = R32(c.edx);  // 002DED0A mov esi, [edx]
    W32(c.esp + 0x30u, c.esi);  // 002DED0C mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 002DED10 mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 002DED13 mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 002DED17 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DED1A mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 002DED1D mov [esp+0x3C], edx
    W32(c.esp + 0x38u, c.esi);  // 002DED21 mov [esp+0x38], esi
    c.edx = c.ecx;  // 002DED25 mov edx, ecx
    c.esi = R32(c.edx);  // 002DED27 mov esi, [edx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DED29 mulps xmm0, xmm3
    W32(c.esp + 0x10u, c.esi);  // 002DED2C mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002DED30 mov esi, [edx+0x04]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DED33 addps xmm0, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DED36 addps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DED39 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x14u, c.esi);  // 002DED3E mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002DED42 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DED45 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 002DED48 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DED4C movaps [esp+0x40], xmm0
    W32(c.esp + 0x18u, c.esi);  // 002DED51 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DED55 movaps xmm3, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 002DED5A movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002DED5D shufps xmm0, xmm1, 0xAA
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DED61 mulps xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 002DED64 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 002DED67 shufps xmm0, xmm1, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DED6B mulps xmm4, xmm0
    c.xmm[0] = c.xmm[1];  // 002DED6E movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DED71 shufps xmm0, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DED75 movaps xmm1, [esp+0x20]
    c.edx = c.ebx;  // 002DED7A mov edx, ebx
    c.esi = R32(c.edx);  // 002DED7C mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002DED7E mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002DED82 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002DED85 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002DED89 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002DED8C mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002DED8F mov [esp+0x2C], edx
    c.edx = R32(c.eax);  // 002DED93 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 002DED95 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 002DED99 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002DED9C mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 002DEDA0 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002DEDA3 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002DEDA6 mov [esp+0x38], edx
    c.edx = R32(c.ecx);  // 002DEDAA mov edx, [ecx]
    W32(c.esp + 0x3Cu, c.eax);  // 002DEDAC mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x4u);  // 002DEDB0 mov eax, [ecx+0x04]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DEDB3 mulps xmm1, xmm0
    W32(c.esp + 0x10u, c.edx);  // 002DEDB6 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DEDBA mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002DEDBD mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002DEDC1 mov eax, [ecx+0x0C]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEDC4 addps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEDC7 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DEDCA movaps [esp+0x60], xmm1
    W32(c.esp + 0x28u, c.esi);  // 002DEDCF mov [esp+0x28], esi
    W32(c.esp + 0x18u, c.edx);  // 002DEDD3 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002DEDD7 mov [esp+0x1C], eax
    c.xmm[0] = c.xmm[2];  // 002DEDDB movaps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DEDDE movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEDE3 movaps xmm3, [esp+0x30]
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 002DEDE8 shufps xmm0, xmm2, 0xAA
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002DEDEC mulps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 002DEDEF movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 002DEDF2 shufps xmm0, xmm2, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEDF6 mulps xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 002DEDF9 movaps xmm0, xmm2
    Push(c, 0x1B920u);  // 002DEDFC push 0x1B920
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002DEE01 shufps xmm0, xmm2, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DEE05 movaps xmm2, [esp+0x24]
    Push(c, 0x3u);  // 002DEE0A push 0x03
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DEE0C mulps xmm2, xmm0
    Push(c, 0x10u);  // 002DEE0F push 0x10
    c.ecx = c.esp + 0x8Cu;  // 002DEE11 lea ecx, [esp+0x8C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002DEE18 addps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002DEE1B addps xmm2, xmm1
    Push(c, c.ecx);  // 002DEE1E push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002DEE1F movaps [esp+0x20], xmm2
    CallAt(c, 0x00011240, 0x002DEE29);  // 002DEE24 call 0x00011240
    c.eax = R32(c.esp + 0x44u);  // 002DEE29 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 002DEE2D mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x40u);  // 002DEE31 mov edx, [esp+0x40]
    c.edi = R32(c.esp + 0xBCu);  // 002DEE35 mov edi, [esp+0xBC]
    W32(c.esp + 0x80u, c.edx);  // 002DEE3C mov [esp+0x80], edx
    c.edx = R32(c.esp + 0x4Cu);  // 002DEE43 mov edx, [esp+0x4C]
    W32(c.esp + 0x88u, c.ecx);  // 002DEE47 mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x64u);  // 002DEE4E mov ecx, [esp+0x64]
    W32(c.esp + 0x8Cu, c.edx);  // 002DEE52 mov [esp+0x8C], edx
    c.edx = R32(c.esp + 0x68u);  // 002DEE59 mov edx, [esp+0x68]
    W32(c.esp + 0x94u, c.ecx);  // 002DEE5D mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002DEE64 mov ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.eax);  // 002DEE68 mov [esp+0x84], eax
    c.eax = R32(c.esp + 0x60u);  // 002DEE6F mov eax, [esp+0x60]
    W32(c.esp + 0x98u, c.edx);  // 002DEE73 mov [esp+0x98], edx
    c.edx = R32(c.esp + 0x14u);  // 002DEE7A mov edx, [esp+0x14]
    W32(c.esp + 0xA0u, c.ecx);  // 002DEE7E mov [esp+0xA0], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002DEE85 mov ecx, [esp+0x1C]
    W32(c.esp + 0x90u, c.eax);  // 002DEE89 mov [esp+0x90], eax
    c.eax = R32(c.esp + 0x6Cu);  // 002DEE90 mov eax, [esp+0x6C]
    W32(c.esp + 0xA4u, c.edx);  // 002DEE94 mov [esp+0xA4], edx
    W32(c.esp + 0xACu, c.ecx);  // 002DEE9B mov [esp+0xAC], ecx
    W32(c.esp + 0x9Cu, c.eax);  // 002DEEA2 mov [esp+0x9C], eax
    c.eax = R32(c.esp + 0x18u);  // 002DEEA9 mov eax, [esp+0x18]
    W32(c.esp + 0xA8u, c.eax);  // 002DEEAD mov [esp+0xA8], eax
    c.eax = R32(c.esp + 0xC4u);  // 002DEEB4 mov eax, [esp+0xC4]
    c.edx = c.eax;  // 002DEEBB mov edx, eax
    c.ecx = 0xCu;  // 002DEEBD mov ecx, 0x0C
    c.esi = c.esp + 0x80u;  // 002DEEC2 lea esi, [esp+0x80]
    x86_rep_movs(c, kernel::g_base, 4);  // 002DEEC9 rep movsd
    c.ecx = R32(c.edx);  // 002DEECB mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 002DEECD mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DEED1 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DEED4 mov edx, [edx+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 002DEED7 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 002DEEDB mov [esp+0x18], edx
    c.ecx = c.eax + 0xCu;  // 002DEEDF lea ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 002DEEE2 mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 002DEEE4 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DEEE8 mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002DEEEB mov ecx, [ecx+0x08]
    W32(c.esp + 0x44u, c.edx);  // 002DEEEE mov [esp+0x44], edx
    c.edx = c.eax + 0x18u;  // 002DEEF2 lea edx, [eax+0x18]
    W32(c.esp + 0x48u, c.ecx);  // 002DEEF5 mov [esp+0x48], ecx
    c.ecx = R32(c.edx);  // 002DEEF9 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002DEEFB mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002DEEFF mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DEF02 mov edx, [edx+0x08]
    c.eax = c.eax + 0x24u;  // 002DEF05 add eax, 0x24
    W32(c.esp + 0x24u, c.ecx);  // 002DEF08 mov [esp+0x24], ecx
    c.ecx = R32(c.eax);  // 002DEF0C mov ecx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 002DEF0E mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x4u);  // 002DEF12 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002DEF15 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 002DEF18 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 002DEF1C mov [esp+0x34], edx
    c.edx = R32(c.esp + 0xC0u);  // 002DEF20 mov edx, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.edx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DEF27 movaps xmm0, [edx+0x30]
    c.ecx = c.esp + 0x30u;  // 002DEF2B lea ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.eax);  // 002DEF2F mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DEF33 movups xmm1, [ecx]
    c.xmm[2] = c.xmm[0];  // 002DEF36 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DEF39 shufps xmm2, xmm0, 0xAA
    c.eax = c.esp + 0x20u;  // 002DEF3D lea eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEF41 movups xmm3, [eax]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEF44 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002DEF47 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002DEF4A shufps xmm2, xmm0, 0x55
    c.ecx = c.esp + 0x40u;  // 002DEF4E lea ecx, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DEF52 movups xmm4, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DEF55 mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 002DEF58 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DEF5B shufps xmm2, xmm0, 0x00
    c.eax = c.ebx;  // 002DEF5F mov eax, ebx
    c.ecx = R32(c.eax);  // 002DEF61 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 002DEF63 mov [esp+0x30], ecx
    c.edx = c.esp + 0x10u;  // 002DEF67 lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DEF6B movups xmm0, [edx]
    c.edx = R32(c.eax + 0x4u);  // 002DEF6E mov edx, [eax+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002DEF71 mov ecx, [eax+0x08]
    W32(c.esp + 0x34u, c.edx);  // 002DEF74 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 002DEF78 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0x10u);  // 002DEF7B mov eax, [ebx+0x10]
    W32(c.esp + 0x38u, c.ecx);  // 002DEF7E mov [esp+0x38], ecx
    c.ecx = R32(c.ebx + 0x14u);  // 002DEF82 mov ecx, [ebx+0x14]
    W32(c.esp + 0x10u, c.eax);  // 002DEF85 mov [esp+0x10], eax
    c.eax = R32(c.ebx + 0x1Cu);  // 002DEF89 mov eax, [ebx+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 002DEF8C mov [esp+0x3C], edx
    c.edx = R32(c.ebx + 0x18u);  // 002DEF90 mov edx, [ebx+0x18]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DEF93 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEF96 addps xmm1, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DEF99 addps xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 002DEF9C movaps xmm0, xmm1
    W32(c.esp + 0x14u, c.ecx);  // 002DEF9F mov [esp+0x14], ecx
    c.ecx = R32(c.ebx + 0x20u);  // 002DEFA3 mov ecx, [ebx+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DEFA6 addps xmm0, xmm3
    W32(c.esp + 0x1Cu, c.eax);  // 002DEFA9 mov [esp+0x1C], eax
    c.eax = R32(c.ebx + 0x28u);  // 002DEFAD mov eax, [ebx+0x28]
    W32(c.esp + 0x18u, c.edx);  // 002DEFB0 mov [esp+0x18], edx
    c.edx = R32(c.ebx + 0x24u);  // 002DEFB4 mov edx, [ebx+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DEFB7 movaps xmm3, [esp+0x10]
    W32(c.esp + 0x60u, c.ecx);  // 002DEFBC mov [esp+0x60], ecx
    c.ecx = R32(c.ebx + 0x2Cu);  // 002DEFC0 mov ecx, [ebx+0x2C]
    W32(c.esp + 0x68u, c.eax);  // 002DEFC3 mov [esp+0x68], eax
    W32(c.esp + 0x64u, c.edx);  // 002DEFC7 mov [esp+0x64], edx
    W32(c.esp + 0x6Cu, c.ecx);  // 002DEFCB mov [esp+0x6C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DEFCF movaps xmm2, [esp+0x60]
    c.ebx = c.ebx + 0x30u;  // 002DEFD4 add ebx, 0x30
    c.edx = R32(c.ebx);  // 002DEFD7 mov edx, [ebx]
    c.eax = R32(c.ebx + 0x4u);  // 002DEFD9 mov eax, [ebx+0x04]
    c.ecx = R32(c.ebx + 0x8u);  // 002DEFDC mov ecx, [ebx+0x08]
    c.xmm[1] = c.xmm[0];  // 002DEFDF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DEFE2 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DEFE6 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002DEFE9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DEFEC shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DEFF0 mulps xmm3, xmm1
    W32(c.esp + 0x20u, c.edx);  // 002DEFF3 mov [esp+0x20], edx
    c.edx = R32(c.ebx + 0xCu);  // 002DEFF7 mov edx, [ebx+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 002DEFFA mov [esp+0x24], eax
    c.eax = R32(c.esp + 0xBCu);  // 002DEFFE mov eax, [esp+0xBC]
    c.xmm[1] = c.xmm[0];  // 002DF005 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DF008 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF00C movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DF011 mulps xmm0, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 002DF014 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002DF018 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DF01C movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF021 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF024 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF027 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DF02A movaps [esp+0x60], xmm1
    c.ecx = R32(c.esp + 0x60u);  // 002DF02F mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 002DF033 mov edx, [esp+0x64]
    c.eax = c.eax + 0x30u;  // 002DF037 add eax, 0x30
    W32(c.eax, c.ecx);  // 002DF03A mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 002DF03C mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 002DF040 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x6Cu);  // 002DF043 mov edx, [esp+0x6C]
    W32(c.eax + 0x8u, c.ecx);  // 002DF047 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002DF04A mov [eax+0x0C], edx
    goto loc_002DF38B;  // 002DF04D jmp 0x002DF38B
loc_002DF052:
    c.edx = R32(c.esp + 0x7Cu);  // 002DF052 mov edx, [esp+0x7C]
    c.eax = c.eax | 0xFFFFFFFFu;  // 002DF056 or eax, 0xFFFFFFFF
    CallAt(c, 0x00014260, 0x002DF05E);  // 002DF059 call 0x00014260
    c.ecx = c.eax;  // 002DF05E mov ecx, eax
    c.eax = R32(c.ebp + 0x14u);  // 002DF060 mov eax, [ebp+0x14]
    CallAt(c, 0x0001EDB0, 0x002DF068);  // 002DF063 call 0x0001EDB0
    c.edi = R32(c.ebp + 0x14u);  // 002DF068 mov edi, [ebp+0x14]
    c.ebx = c.eax;  // 002DF06B mov ebx, eax
    c.eax = R32(c.esp + 0x5Cu);  // 002DF06D mov eax, [esp+0x5C]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF071 movaps xmm0, [esp+0xD0]
    c.edi = c.edi << 6u;  // 002DF079 shl edi, 0x06
    c.edi = c.edi + c.eax;  // 002DF07C add edi, eax
    c.eax = c.ebx;  // 002DF07E mov eax, ebx
    c.ecx = R32(c.eax);  // 002DF080 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DF082 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002DF085 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002DF088 mov [esp+0x24], edx
    W32(c.esp + 0x20u, c.ecx);  // 002DF08C mov [esp+0x20], ecx
    W32(c.esp + 0x28u, c.eax);  // 002DF090 mov [esp+0x28], eax
    c.eax = c.ebx + 0xCu;  // 002DF094 lea eax, [ebx+0x0C]
    c.ecx = c.eax;  // 002DF097 mov ecx, eax
    c.edx = R32(c.ecx);  // 002DF099 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 002DF09B mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DF09F mov edx, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002DF0A2 mov ecx, [ecx+0x08]
    W32(c.esp + 0x34u, c.edx);  // 002DF0A5 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.ecx);  // 002DF0A9 mov [esp+0x38], ecx
    c.ecx = c.ebx + 0x18u;  // 002DF0AD lea ecx, [ebx+0x18]
    c.edx = c.ecx;  // 002DF0B0 mov edx, ecx
    c.esi = R32(c.edx);  // 002DF0B2 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002DF0B4 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002DF0B8 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DF0BB mov edx, [edx+0x08]
    W32(c.esp + 0x18u, c.edx);  // 002DF0BE mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.esi);  // 002DF0C2 mov [esp+0x14], esi
    c.xmm[1] = c.xmm[0];  // 002DF0C6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DF0C9 shufps xmm1, xmm0, 0xAA
    c.edx = c.esp + 0x10u;  // 002DF0CD lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DF0D1 movups xmm2, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DF0D4 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF0D7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DF0DA shufps xmm1, xmm0, 0x55
    c.edx = c.esp + 0x30u;  // 002DF0DE lea edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DF0E2 movups xmm3, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DF0E5 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF0E8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DF0EB shufps xmm1, xmm0, 0x00
    c.edx = c.esp + 0x20u;  // 002DF0EF lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF0F3 movups xmm0, [edx]
    c.edx = c.ebx;  // 002DF0F6 mov edx, ebx
    c.esi = R32(c.edx);  // 002DF0F8 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002DF0FA mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002DF0FE mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DF101 mov edx, [edx+0x08]
    W32(c.esp + 0x28u, c.edx);  // 002DF104 mov [esp+0x28], edx
    W32(c.esp + 0x24u, c.esi);  // 002DF108 mov [esp+0x24], esi
    c.edx = c.eax;  // 002DF10C mov edx, eax
    c.esi = R32(c.edx);  // 002DF10E mov esi, [edx]
    W32(c.esp + 0x30u, c.esi);  // 002DF110 mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 002DF114 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DF117 mov edx, [edx+0x08]
    W32(c.esp + 0x38u, c.edx);  // 002DF11A mov [esp+0x38], edx
    W32(c.esp + 0x34u, c.esi);  // 002DF11E mov [esp+0x34], esi
    c.edx = c.ecx;  // 002DF122 mov edx, ecx
    c.esi = R32(c.edx);  // 002DF124 mov esi, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DF126 mulps xmm0, xmm1
    W32(c.esp + 0x10u, c.esi);  // 002DF129 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002DF12D mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DF130 mov edx, [edx+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF133 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF136 addps xmm0, xmm2
    W32(c.esp + 0x18u, c.edx);  // 002DF139 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DF13D movaps [esp+0x60], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF142 movaps xmm0, [esp+0xE0]
    c.edx = c.esp + 0x10u;  // 002DF14A lea edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 002DF14E mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DF152 movups xmm2, [edx]
    c.xmm[1] = c.xmm[0];  // 002DF155 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DF158 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0xBCu, c.edi);  // 002DF15C mov [esp+0xBC], edi
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DF163 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF166 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DF169 shufps xmm1, xmm0, 0x55
    c.edx = c.esp + 0x30u;  // 002DF16D lea edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DF171 movups xmm3, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DF174 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF177 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DF17A shufps xmm1, xmm0, 0x00
    c.edx = c.esp + 0x20u;  // 002DF17E lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF182 movups xmm0, [edx]
    c.edx = c.ebx;  // 002DF185 mov edx, ebx
    c.esi = R32(c.edx);  // 002DF187 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002DF189 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002DF18D mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 002DF190 mov edx, [edx+0x08]
    W32(c.esp + 0x28u, c.edx);  // 002DF193 mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 002DF197 mov edx, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DF199 mulps xmm0, xmm1
    W32(c.esp + 0x30u, c.edx);  // 002DF19C mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 002DF1A0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002DF1A3 mov eax, [eax+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF1A6 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF1A9 addps xmm0, xmm2
    W32(c.esp + 0x34u, c.edx);  // 002DF1AC mov [esp+0x34], edx
    c.edx = R32(c.ecx);  // 002DF1B0 mov edx, [ecx]
    W32(c.esp + 0x38u, c.eax);  // 002DF1B2 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x4u);  // 002DF1B6 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 002DF1B9 mov ecx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DF1BC movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF1C1 movaps xmm0, [esp+0xF0]
    W32(c.esp + 0x10u, c.edx);  // 002DF1C9 mov [esp+0x10], edx
    c.xmm[1] = c.xmm[0];  // 002DF1CD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002DF1D0 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x14u, c.eax);  // 002DF1D4 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 002DF1D8 mov [esp+0x18], ecx
    c.edx = c.esp + 0x10u;  // 002DF1DC lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002DF1E0 movups xmm2, [edx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002DF1E3 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF1E6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002DF1E9 shufps xmm1, xmm0, 0x55
    c.eax = c.esp + 0x30u;  // 002DF1ED lea eax, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DF1F1 movups xmm3, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DF1F4 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002DF1F7 movaps xmm1, xmm0
    Push(c, 0x1B920u);  // 002DF1FA push 0x1B920
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002DF1FF shufps xmm1, xmm0, 0x00
    c.ecx = c.esp + 0x24u;  // 002DF203 lea ecx, [esp+0x24]
    Push(c, 0x3u);  // 002DF207 push 0x03
    W32(c.esp + 0x2Cu, c.esi);  // 002DF209 mov [esp+0x2C], esi
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF20D movups xmm0, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DF210 mulps xmm0, xmm1
    Push(c, 0x10u);  // 002DF213 push 0x10
    c.edx = c.esp + 0x8Cu;  // 002DF215 lea edx, [esp+0x8C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF21C addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002DF21F addps xmm0, xmm2
    Push(c, c.edx);  // 002DF222 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DF223 movaps [esp+0x20], xmm0
    CallAt(c, 0x00011240, 0x002DF22D);  // 002DF228 call 0x00011240
    c.eax = R32(c.esp + 0x60u);  // 002DF22D mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 002DF231 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 002DF235 mov edx, [esp+0x68]
    W32(c.esp + 0x80u, c.eax);  // 002DF239 mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x6Cu);  // 002DF240 mov eax, [esp+0x6C]
    W32(c.esp + 0x84u, c.ecx);  // 002DF244 mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x40u);  // 002DF24B mov ecx, [esp+0x40]
    W32(c.esp + 0x88u, c.edx);  // 002DF24F mov [esp+0x88], edx
    c.edx = R32(c.esp + 0x44u);  // 002DF256 mov edx, [esp+0x44]
    W32(c.esp + 0x8Cu, c.eax);  // 002DF25A mov [esp+0x8C], eax
    c.eax = R32(c.esp + 0x48u);  // 002DF261 mov eax, [esp+0x48]
    W32(c.esp + 0x90u, c.ecx);  // 002DF265 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 002DF26C mov ecx, [esp+0x4C]
    W32(c.esp + 0x94u, c.edx);  // 002DF270 mov [esp+0x94], edx
    c.edx = R32(c.esp + 0x10u);  // 002DF277 mov edx, [esp+0x10]
    W32(c.esp + 0x98u, c.eax);  // 002DF27B mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x14u);  // 002DF282 mov eax, [esp+0x14]
    W32(c.esp + 0x9Cu, c.ecx);  // 002DF286 mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002DF28D mov ecx, [esp+0x18]
    W32(c.esp + 0xA0u, c.edx);  // 002DF291 mov [esp+0xA0], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002DF298 mov edx, [esp+0x1C]
    W32(c.esp + 0xA4u, c.eax);  // 002DF29C mov [esp+0xA4], eax
    W32(c.esp + 0xA8u, c.ecx);  // 002DF2A3 mov [esp+0xA8], ecx
    W32(c.esp + 0xACu, c.edx);  // 002DF2AA mov [esp+0xAC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF2B1 movaps xmm0, [esp+0x100]
    c.eax = c.ebx;  // 002DF2B9 mov eax, ebx
    c.ecx = 0xCu;  // 002DF2BB mov ecx, 0x0C
    c.esi = c.esp + 0x80u;  // 002DF2C0 lea esi, [esp+0x80]
    x86_rep_movs(c, kernel::g_base, 4);  // 002DF2C7 rep movsd
    c.ecx = R32(c.eax);  // 002DF2C9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002DF2CB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002DF2CE mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 002DF2D1 mov [esp+0x44], edx
    c.edx = R32(c.ebx + 0x10u);  // 002DF2D5 mov edx, [ebx+0x10]
    W32(c.esp + 0x40u, c.ecx);  // 002DF2D8 mov [esp+0x40], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 002DF2DC mov ecx, [ebx+0x0C]
    W32(c.esp + 0x48u, c.eax);  // 002DF2DF mov [esp+0x48], eax
    c.eax = R32(c.ebx + 0x14u);  // 002DF2E3 mov eax, [ebx+0x14]
    W32(c.esp + 0x24u, c.edx);  // 002DF2E6 mov [esp+0x24], edx
    c.edx = R32(c.ebx + 0x1Cu);  // 002DF2EA mov edx, [ebx+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 002DF2ED mov [esp+0x20], ecx
    c.ecx = R32(c.ebx + 0x18u);  // 002DF2F1 mov ecx, [ebx+0x18]
    W32(c.esp + 0x28u, c.eax);  // 002DF2F4 mov [esp+0x28], eax
    c.eax = R32(c.ebx + 0x20u);  // 002DF2F8 mov eax, [ebx+0x20]
    W32(c.esp + 0x30u, c.ecx);  // 002DF2FB mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 002DF2FF mov [esp+0x34], edx
    c.ebx = c.ebx + 0x24u;  // 002DF303 add ebx, 0x24
    c.ecx = R32(c.ebx);  // 002DF306 mov ecx, [ebx]
    c.edx = R32(c.ebx + 0x4u);  // 002DF308 mov edx, [ebx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002DF30B mov [esp+0x14], edx
    W32(c.esp + 0x38u, c.eax);  // 002DF30F mov [esp+0x38], eax
    c.eax = R32(c.ebx + 0x8u);  // 002DF313 mov eax, [ebx+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 002DF316 mov [esp+0x10], ecx
    W32(c.esp + 0x18u, c.eax);  // 002DF31A mov [esp+0x18], eax
    c.xmm[2] = c.xmm[0];  // 002DF31E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002DF321 shufps xmm2, xmm0, 0xAA
    c.edx = c.esp + 0x30u;  // 002DF325 lea edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002DF329 movups xmm3, [edx]
    c.edx = R32(c.esp + 0xBCu);  // 002DF32C mov edx, [esp+0xBC]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002DF333 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 002DF336 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002DF339 shufps xmm2, xmm0, 0x55
    c.eax = c.esp + 0x20u;  // 002DF33D lea eax, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002DF341 movups xmm4, [eax]
    c.ecx = c.esp + 0x10u;  // 002DF344 lea ecx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002DF348 movups xmm1, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002DF34B mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 002DF34E movaps xmm2, xmm0
    c.ecx = c.esp + 0x40u;  // 002DF351 lea ecx, [esp+0x40]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002DF355 shufps xmm2, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DF359 movups xmm0, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002DF35C mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF35F addps xmm1, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF362 addps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002DF365 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002DF368 movaps [esp+0x60], xmm1
    c.eax = R32(c.esp + 0x60u);  // 002DF36D mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 002DF371 mov ecx, [esp+0x64]
    c.edx = c.edx + 0x30u;  // 002DF375 add edx, 0x30
    W32(c.edx, c.eax);  // 002DF378 mov [edx], eax
    c.eax = R32(c.esp + 0x68u);  // 002DF37A mov eax, [esp+0x68]
    W32(c.edx + 0x4u, c.ecx);  // 002DF37E mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 002DF381 mov ecx, [esp+0x6C]
    W32(c.edx + 0x8u, c.eax);  // 002DF385 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 002DF388 mov [edx+0x0C], ecx
loc_002DF38B:
    c.edx = R32(c.ebp + 0x14u);  // 002DF38B mov edx, [ebp+0x14]
    c.eax = R32(c.esp + 0x5Cu);  // 002DF38E mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x7Cu);  // 002DF392 mov ecx, [esp+0x7C]
    Push(c, c.edx);  // 002DF396 push edx
    Push(c, c.eax);  // 002DF397 push eax
    Push(c, c.ecx);  // 002DF398 push ecx
    CallAt(c, 0x002D7310, 0x002DF39E);  // 002DF399 call 0x002D7310
    c.esp = c.esp + 0xCu;  // 002DF39E add esp, 0x0C
loc_002DF3A1:
    c.edi = Pop(c);  // 002DF3A1 pop edi
    c.esi = Pop(c);  // 002DF3A2 pop esi
    c.ebx = Pop(c);  // 002DF3A3 pop ebx
    c.esp = c.ebp;  // 002DF3A4 mov esp, ebp
    c.ebp = Pop(c);  // 002DF3A6 pop ebp
    return Ret(c);  // 002DF3A7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DE420) { decomp::exact::G_DObjSetBoneRotation(ctx); }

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

// Vehicle_EjectDriver (003053C0): an entity handle: its driver (handle +0x1a0) ejected (0x260480) when it has a client (+0x23c); "No driver to eject" formatted (va, jumped to) for no driver
void Vehicle_EjectDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003053C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003053C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003053C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305462;  // 003053D0 jnl 0x00305462
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003053D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003053DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305462;  // 003053E2 jnz 0x00305462
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003053E4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00305462;  // 003053ED jz 0x00305462
    c.ecx = R32(c.eax + 0x1A0u);  // 003053EF mov ecx, [eax+0x1A0]
    c.eax = c.ecx;  // 003053F5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003053F7 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00305401 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0030541F;  // 00305402 jnl 0x0030541F
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00305404 mov edi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0030540B mov edx, ecx
    c.edx = c.edx >> 12u;  // 0030540D shr edx, 0x0C
    if (c.edx != c.edi) goto loc_0030541F;  // 00305412 jnz 0x0030541F
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00305414 mov edx, [eax*8+0x97A968]
    if (c.edx != 0) goto loc_0030542D;  // 0030541D jnz 0x0030542D
loc_0030541F:
    c.edi = Pop(c);  // 0030541F pop edi
    W32(c.esp + 0x4u, 0x831968u);  // 00305420 mov dword ptr [esp+0x04], 0x831968
    return Jump(c, 0x002A93D0);  // 00305428 jmp 0x002A93D0
loc_0030542D:
    c.eax = c.ecx;  // 0030542D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030542F and eax, 0xFFF
    c.edi = 0u;  // 00305434 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305452;  // 0030543B jnl 0x00305452
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030543D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305444 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305452;  // 00305449 jnz 0x00305452
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0030544B mov edi, [eax*8+0x97A968]
loc_00305452:
    c.eax = R32(c.edi + 0x23Cu);  // 00305452 mov eax, [edi+0x23C]
    if (c.eax != 0) {  // 0030545A jz 0x00305461
        CallAt(c, 0x00260480, 0x00305461);  // 0030545C call 0x00260480
    }
    c.edi = Pop(c);  // 00305461 pop edi
loc_00305462:
    return Ret(c);  // 00305462 ret
}

// Turret_PlayWeaponSound (00305F90): an entity handle and a sound kind 0, 1 or 2: FXCmd_PlayWeaponSound (jumped to) with the turret's weapon (+0x23c +0x80 in 0x96bd10) and sound 0x17, 0x18 or 0x19
void Turret_PlayWeaponSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00305F90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00305F94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305F96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030601F;  // 00305FA0 jnl 0x0030601F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305FA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305FA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030601F;  // 00305FAE jnz 0x0030601F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00305FB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030601F;  // 00305FB9 jz 0x0030601F
    c.ecx = R32(c.eax + 0x23Cu);  // 00305FBB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_0030601F;  // 00305FC3 jz 0x0030601F
    c.ecx = R32(c.ecx + 0x80u);  // 00305FC5 mov ecx, [ecx+0x80]
    c.edx = R32(c.esp + 0x8u);  // 00305FCB mov edx, [esp+0x08]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 00305FCF imul ecx, ecx, 0x34
    c.ecx = c.ecx + 0x96BD10u;  // 00305FD2 add ecx, 0x96BD10
    ua = c.edx; ub = 0x0u;
    c.edx = c.edx - 0x0u;  // 00305FD8 sub edx, 0x00
    if (ua != ub) {  // 00305FDB jz 0x0030600B
        c.edx = c.edx - 1u;  // 00305FDD dec edx
        if (c.edx != 0) {  // 00305FDE jz 0x00305FF7
            c.edx = c.edx - 1u;  // 00305FE0 dec edx
            if (c.edx != 0) goto loc_0030601F;  // 00305FE1 jnz 0x0030601F
            W32(c.esp + 0x8u, 0x19u);  // 00305FE3 mov dword ptr [esp+0x08], 0x19
            c.ecx = R32(c.ecx + 0x4u);  // 00305FEB mov ecx, [ecx+0x04]
            W32(c.esp + 0x4u, c.ecx);  // 00305FEE mov [esp+0x04], ecx
            return Jump(c, 0x002A62D0);  // 00305FF2 jmp 0x002A62D0
        }
        W32(c.esp + 0x8u, 0x18u);  // 00305FF7 mov dword ptr [esp+0x08], 0x18
        c.edx = R32(c.ecx + 0x4u);  // 00305FFF mov edx, [ecx+0x04]
        W32(c.esp + 0x4u, c.edx);  // 00306002 mov [esp+0x04], edx
        return Jump(c, 0x002A62D0);  // 00306006 jmp 0x002A62D0
    }
    W32(c.esp + 0x8u, 0x17u);  // 0030600B mov dword ptr [esp+0x08], 0x17
    c.ecx = R32(c.ecx + 0x4u);  // 00306013 mov ecx, [ecx+0x04]
    W32(c.esp + 0x4u, c.ecx);  // 00306016 mov [esp+0x04], ecx
    return Jump(c, 0x002A62D0);  // 0030601A jmp 0x002A62D0
loc_0030601F:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030601F or eax, 0xFFFFFFFF
    return Ret(c);  // 00306022 ret
}
}  // namespace
DECOMP_FUNC(003053C0) { decomp::Vehicle_EjectDriver(ctx); }
DECOMP_FUNC(00305F90) { decomp::Turret_PlayWeaponSound(ctx); }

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

// Vehicle_GetPartTagName (002F6E20): the tag name of a vehicle part: the name one of six script constants (0x97a7c8..), its entry in the vehicle's +0x150 table, "default" or "none"; an error for a vehicle type without wheels
void Vehicle_GetPartTagName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F6E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6F36;  // 002F6E30 jnl 0x002F6F36
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6E36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6E3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6F36;  // 002F6E42 jnz 0x002F6F36
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6E48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6F36;  // 002F6E51 jz 0x002F6F36
    Push(c, c.edi);  // 002F6E57 push edi
    c.edi = R32(c.eax + 0x248u);  // 002F6E58 mov edi, [eax+0x248]
    if (c.edi == 0) goto loc_002F6F35;  // 002F6E60 jz 0x002F6F35
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x178u)))));  // 002F6E66 movsx eax, word ptr [edi+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 002F6E6D mov ecx, [eax*4+0x950A28]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x20u)));  // 002F6E74 mov ax, word ptr [ecx+0x20]
    Push(c, c.esi);  // 002F6E78 push esi
    c.esi = 0u;  // 002F6E79 xor esi, esi
    if ((c.eax & 0xFFFF) == 0x2u) goto loc_002F6E95;  // 002F6E7F jz 0x002F6E95
    if ((c.eax & 0xFFFF) == 0x1u) goto loc_002F6E95;  // 002F6E85 jz 0x002F6E95
    Push(c, c.ecx);  // 002F6E87 push ecx
    Push(c, 0x831998u);  // 002F6E88 push 0x831998
    CallAt(c, 0x002A93D0, 0x002F6E92);  // 002F6E8D call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F6E92 add esp, 0x08
loc_002F6E95:
    c.eax = R32(c.esp + 0x10u);  // 002F6E95 mov eax, [esp+0x10]
    if (c.eax == R32(0x97A7C8u)) {  // 002F6E9F jnz 0x002F6EA5
        c.esi = 0u;  // 002F6EA1 xor esi, esi
        goto loc_002F6EEE;  // 002F6EA3 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7CCu)) {  // 002F6EAB jnz 0x002F6EB4
        c.esi = 0x1u;  // 002F6EAD mov esi, 0x01
        goto loc_002F6EEE;  // 002F6EB2 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D0u)) {  // 002F6EBA jnz 0x002F6EC3
        c.esi = 0x2u;  // 002F6EBC mov esi, 0x02
        goto loc_002F6EEE;  // 002F6EC1 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D4u)) {  // 002F6EC9 jnz 0x002F6ED2
        c.esi = 0x3u;  // 002F6ECB mov esi, 0x03
        goto loc_002F6EEE;  // 002F6ED0 jmp 0x002F6EEE
    }
    if (c.eax == R32(0x97A7D8u)) {  // 002F6ED8 jnz 0x002F6EE1
        c.esi = 0x4u;  // 002F6EDA mov esi, 0x04
        goto loc_002F6EEE;  // 002F6EDF jmp 0x002F6EEE
    }
    if (c.eax != R32(0x97A7DCu)) goto loc_002F6EEE;  // 002F6EE7 jnz 0x002F6EEE
    c.esi = 0x5u;  // 002F6EE9 mov esi, 0x05
loc_002F6EEE:
    c.eax = R32(c.edi + c.esi * 4 + 0x150u);  // 002F6EEE mov eax, [edi+esi*4+0x150]
    ua = c.eax;
    c.esi = Pop(c);  // 002F6EF7 pop esi
    if (ua == 0) goto loc_002F6F27;  // 002F6EF8 jz 0x002F6F27
    if (int32_t(ua) <= 0) goto loc_002F6F16;  // 002F6EFA jle 0x002F6F16
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_002F6F16;  // 002F6EFF jnl 0x002F6F16
    c.ecx = R32(c.esp + 0x10u);  // 002F6F01 mov ecx, [esp+0x10]
    c.eax = c.eax << 4u;  // 002F6F05 shl eax, 0x04
    c.eax = R32(c.eax + 0x8D4D08u);  // 002F6F08 mov eax, [eax+0x8D4D08]
    Push(c, c.eax);  // 002F6F0E push eax
    CallAt(c, 0x0011DD20, 0x002F6F14);  // 002F6F0F call 0x0011DD20
    c.edi = Pop(c);  // 002F6F14 pop edi
    return Ret(c);  // 002F6F15 ret
loc_002F6F16:
    c.ecx = R32(c.esp + 0x10u);  // 002F6F16 mov ecx, [esp+0x10]
    c.eax = 0x831F70u;  // 002F6F1A mov eax, 0x831F70
    Push(c, c.eax);  // 002F6F1F push eax
    CallAt(c, 0x0011DD20, 0x002F6F25);  // 002F6F20 call 0x0011DD20
    c.edi = Pop(c);  // 002F6F25 pop edi
    return Ret(c);  // 002F6F26 ret
loc_002F6F27:
    c.ecx = R32(c.esp + 0x10u);  // 002F6F27 mov ecx, [esp+0x10]
    Push(c, 0x832430u);  // 002F6F2B push 0x832430
    CallAt(c, 0x0011DD20, 0x002F6F35);  // 002F6F30 call 0x0011DD20
loc_002F6F35:
    c.edi = Pop(c);  // 002F6F35 pop edi
loc_002F6F36:
    return Ret(c);  // 002F6F36 ret
}
}  // namespace
DECOMP_FUNC(002F6E20) { decomp::Vehicle_GetPartTagName(ctx); }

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
}  // namespace

// Turret_FireIfAlive_121320 (00121320): if the entity's health (0x922B90) is above 0: fire (0x9228D4) and play sound 0x8CD4B8 (0x9225D8)
void Turret_FireIfAlive_121320(X86Context& c) {
    Push(c, c.esi);  // 00121320 push esi
    c.esi = R32(c.esp + 0x8u);  // 00121321 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00121325 push esi
    CallAt(c, R32(0x922B90u), 0x0012132C);  // 00121326 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0012132C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00121331 jle 0x0012135B
        Push(c, c.esi);  // 00121333 push esi
        CallAt(c, R32(0x9228D4u), 0x0012133A);  // 00121334 call [0x009228D4]
        c.eax = R32(0x8CD4B8u);  // 0012133A mov eax, [0x008CD4B8]
        Push(c, 0x1u);  // 0012133F push 0x01
        Push(c, 0x3F800000u);  // 00121341 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00121346 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 0012134B push 0x3F800000
        Push(c, c.eax);  // 00121350 push eax
        Push(c, c.esi);  // 00121351 push esi
        CallAt(c, R32(0x9225D8u), 0x00121358);  // 00121352 call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00121358 add esp, 0x1C
    }
    c.esi = Pop(c);  // 0012135B pop esi
    return Ret(c);  // 0012135C ret
}

// Turret_FireIfAliveQuiet_1213C0 (001213C0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_1213C0(X86Context& c) {
    Push(c, c.esi);  // 001213C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001213C1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001213C5 push esi
    CallAt(c, R32(0x922B90u), 0x001213CC);  // 001213C6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001213CC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 001213D1 jle 0x001213DD
        Push(c, c.esi);  // 001213D3 push esi
        CallAt(c, R32(0x9228D4u), 0x001213DA);  // 001213D4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001213DA add esp, 0x04
    }
    c.esi = Pop(c);  // 001213DD pop esi
    return Ret(c);  // 001213DE ret
}

// Turret_FireIfAliveQuiet_1219D0 (001219D0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_1219D0(X86Context& c) {
    Push(c, c.esi);  // 001219D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001219D1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 001219D5 push esi
    CallAt(c, R32(0x922B90u), 0x001219DC);  // 001219D6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001219DC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 001219E1 jle 0x001219ED
        Push(c, c.esi);  // 001219E3 push esi
        CallAt(c, R32(0x9228D4u), 0x001219EA);  // 001219E4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001219EA add esp, 0x04
    }
    c.esi = Pop(c);  // 001219ED pop esi
    return Ret(c);  // 001219EE ret
}

// Turret_FireIfAliveQuiet_122AD0 (00122AD0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_122AD0(X86Context& c) {
    Push(c, c.esi);  // 00122AD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122AD1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00122AD5 push esi
    CallAt(c, R32(0x922B90u), 0x00122ADC);  // 00122AD6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122ADC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00122AE1 jle 0x00122AED
        Push(c, c.esi);  // 00122AE3 push esi
        CallAt(c, R32(0x9228D4u), 0x00122AEA);  // 00122AE4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00122AEA add esp, 0x04
    }
    c.esi = Pop(c);  // 00122AED pop esi
    return Ret(c);  // 00122AEE ret
}

// Turret_FireIfAlive_122D10 (00122D10): if the entity's health (0x922B90) is above 0: fire (0x9228D4) and play sound 0x8CD4B8 (0x9225D8)
void Turret_FireIfAlive_122D10(X86Context& c) {
    Push(c, c.esi);  // 00122D10 push esi
    c.esi = R32(c.esp + 0x8u);  // 00122D11 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00122D15 push esi
    CallAt(c, R32(0x922B90u), 0x00122D1C);  // 00122D16 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00122D1C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00122D21 jle 0x00122D4B
        Push(c, c.esi);  // 00122D23 push esi
        CallAt(c, R32(0x9228D4u), 0x00122D2A);  // 00122D24 call [0x009228D4]
        c.eax = R32(0x8CD4B8u);  // 00122D2A mov eax, [0x008CD4B8]
        Push(c, 0x1u);  // 00122D2F push 0x01
        Push(c, 0x3F800000u);  // 00122D31 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00122D36 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00122D3B push 0x3F800000
        Push(c, c.eax);  // 00122D40 push eax
        Push(c, c.esi);  // 00122D41 push esi
        CallAt(c, R32(0x9225D8u), 0x00122D48);  // 00122D42 call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00122D48 add esp, 0x1C
    }
    c.esi = Pop(c);  // 00122D4B pop esi
    return Ret(c);  // 00122D4C ret
}

// Turret_FireIfAliveQuiet_123BE0 (00123BE0): if the entity's health (0x922B90) is above 0: fire (0x9228D4)
void Turret_FireIfAliveQuiet_123BE0(X86Context& c) {
    Push(c, c.esi);  // 00123BE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00123BE1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00123BE5 push esi
    CallAt(c, R32(0x922B90u), 0x00123BEC);  // 00123BE6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00123BEC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 00123BF1 jle 0x00123BFD
        Push(c, c.esi);  // 00123BF3 push esi
        CallAt(c, R32(0x9228D4u), 0x00123BFA);  // 00123BF4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00123BFA add esp, 0x04
    }
    c.esi = Pop(c);  // 00123BFD pop esi
    return Ret(c);  // 00123BFE ret
}

// Turret_FireLoop_127D30 (00127D30): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_127D30(X86Context& c) {
    Push(c, c.esi);  // 00127D30 push esi
    c.esi = R32(c.esp + 0x8u);  // 00127D31 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00127D35 push esi
    CallAt(c, R32(0x922B90u), 0x00127D3C);  // 00127D36 call [0x00922B90]
    c.ecx = 0u;  // 00127D3C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00127D3E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00127D43 setnle cl
    c.eax = c.ecx;  // 00127D46 mov eax, ecx
    if (c.eax == 0) goto loc_00127DA4;  // 00127D4A jz 0x00127DA4
    c.esp = c.esp;  // 00127D4C lea esp, [esp]
loc_00127D50:
    Push(c, 0x83AA04u);  // 00127D50 push 0x83AA04
    Push(c, c.ecx);  // 00127D55 push ecx
    c.eax = c.esp;  // 00127D56 mov eax, esp
    W32(c.eax, c.esi);  // 00127D58 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00127D5F);  // 00127D5A call 0x0011E750
    Push(c, c.esi);  // 00127D5F push esi
    CallAt(c, R32(0x922B90u), 0x00127D66);  // 00127D60 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00127D66 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00127D6B jle 0x00127D96
        Push(c, c.esi);  // 00127D6D push esi
        CallAt(c, R32(0x9228D4u), 0x00127D74);  // 00127D6E call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 00127D74 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 00127D7A push 0x01
        Push(c, 0x3F800000u);  // 00127D7C push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00127D81 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00127D86 push 0x3F800000
        Push(c, c.edx);  // 00127D8B push edx
        Push(c, c.esi);  // 00127D8C push esi
        CallAt(c, R32(0x9225D8u), 0x00127D93);  // 00127D8D call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00127D93 add esp, 0x1C
    }
    Push(c, c.esi);  // 00127D96 push esi
    CallAt(c, R32(0x922B90u), 0x00127D9D);  // 00127D97 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00127D9D add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00127D50;  // 00127DA2 jnle 0x00127D50
loc_00127DA4:
    c.esi = Pop(c);  // 00127DA4 pop esi
    return Ret(c);  // 00127DA5 ret
}

// Turret_FireLoop_127DB0 (00127DB0): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_127DB0(X86Context& c) {
    Push(c, c.esi);  // 00127DB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00127DB1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00127DB5 push esi
    CallAt(c, R32(0x922B90u), 0x00127DBC);  // 00127DB6 call [0x00922B90]
    c.ecx = 0u;  // 00127DBC xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00127DBE add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00127DC3 setnle cl
    c.eax = c.ecx;  // 00127DC6 mov eax, ecx
    if (c.eax == 0) goto loc_00127E24;  // 00127DCA jz 0x00127E24
    c.esp = c.esp;  // 00127DCC lea esp, [esp]
loc_00127DD0:
    Push(c, 0x83AA04u);  // 00127DD0 push 0x83AA04
    Push(c, c.ecx);  // 00127DD5 push ecx
    c.eax = c.esp;  // 00127DD6 mov eax, esp
    W32(c.eax, c.esi);  // 00127DD8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00127DDF);  // 00127DDA call 0x0011E750
    Push(c, c.esi);  // 00127DDF push esi
    CallAt(c, R32(0x922B90u), 0x00127DE6);  // 00127DE0 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00127DE6 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00127DEB jle 0x00127E16
        Push(c, c.esi);  // 00127DED push esi
        CallAt(c, R32(0x9228D4u), 0x00127DF4);  // 00127DEE call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 00127DF4 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 00127DFA push 0x01
        Push(c, 0x3F800000u);  // 00127DFC push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00127E01 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00127E06 push 0x3F800000
        Push(c, c.edx);  // 00127E0B push edx
        Push(c, c.esi);  // 00127E0C push esi
        CallAt(c, R32(0x9225D8u), 0x00127E13);  // 00127E0D call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 00127E13 add esp, 0x1C
    }
    Push(c, c.esi);  // 00127E16 push esi
    CallAt(c, R32(0x922B90u), 0x00127E1D);  // 00127E17 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00127E1D add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00127DD0;  // 00127E22 jnle 0x00127DD0
loc_00127E24:
    c.esi = Pop(c);  // 00127E24 pop esi
    return Ret(c);  // 00127E25 ret
}

// Turret_FireLoopQuiet_128720 (00128720): while health (0x922B90) is above 0: wait for "turret_fire" and fire (0x9228D4)
void Turret_FireLoopQuiet_128720(X86Context& c) {
    Push(c, c.esi);  // 00128720 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128721 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128725 push esi
    CallAt(c, R32(0x922B90u), 0x0012872C);  // 00128726 call [0x00922B90]
    c.ecx = 0u;  // 0012872C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012872E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128733 setnle cl
    c.eax = c.ecx;  // 00128736 mov eax, ecx
    if (c.eax == 0) goto loc_00128775;  // 0012873A jz 0x00128775
    c.esp = c.esp;  // 0012873C lea esp, [esp]
loc_00128740:
    Push(c, 0x83AA04u);  // 00128740 push 0x83AA04
    Push(c, c.ecx);  // 00128745 push ecx
    c.eax = c.esp;  // 00128746 mov eax, esp
    W32(c.eax, c.esi);  // 00128748 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0012874F);  // 0012874A call 0x0011E750
    Push(c, c.esi);  // 0012874F push esi
    CallAt(c, R32(0x922B90u), 0x00128756);  // 00128750 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00128756 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 0012875B jle 0x00128767
        Push(c, c.esi);  // 0012875D push esi
        CallAt(c, R32(0x9228D4u), 0x00128764);  // 0012875E call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00128764 add esp, 0x04
    }
    Push(c, c.esi);  // 00128767 push esi
    CallAt(c, R32(0x922B90u), 0x0012876E);  // 00128768 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0012876E add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00128740;  // 00128773 jnle 0x00128740
loc_00128775:
    c.esi = Pop(c);  // 00128775 pop esi
    return Ret(c);  // 00128776 ret
}

// Turret_FireLoopQuiet_128780 (00128780): while health (0x922B90) is above 0: wait for "turret_fire" and fire (0x9228D4)
void Turret_FireLoopQuiet_128780(X86Context& c) {
    Push(c, c.esi);  // 00128780 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128781 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128785 push esi
    CallAt(c, R32(0x922B90u), 0x0012878C);  // 00128786 call [0x00922B90]
    c.ecx = 0u;  // 0012878C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012878E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128793 setnle cl
    c.eax = c.ecx;  // 00128796 mov eax, ecx
    if (c.eax == 0) goto loc_001287D5;  // 0012879A jz 0x001287D5
    c.esp = c.esp;  // 0012879C lea esp, [esp]
loc_001287A0:
    Push(c, 0x83AA04u);  // 001287A0 push 0x83AA04
    Push(c, c.ecx);  // 001287A5 push ecx
    c.eax = c.esp;  // 001287A6 mov eax, esp
    W32(c.eax, c.esi);  // 001287A8 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001287AF);  // 001287AA call 0x0011E750
    Push(c, c.esi);  // 001287AF push esi
    CallAt(c, R32(0x922B90u), 0x001287B6);  // 001287B0 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 001287B6 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 001287BB jle 0x001287C7
        Push(c, c.esi);  // 001287BD push esi
        CallAt(c, R32(0x9228D4u), 0x001287C4);  // 001287BE call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 001287C4 add esp, 0x04
    }
    Push(c, c.esi);  // 001287C7 push esi
    CallAt(c, R32(0x922B90u), 0x001287CE);  // 001287C8 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001287CE add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_001287A0;  // 001287D3 jnle 0x001287A0
loc_001287D5:
    c.esi = Pop(c);  // 001287D5 pop esi
    return Ret(c);  // 001287D6 ret
}

// Turret_FireLoop_128860 (00128860): while health (0x922B90) is above 0: wait for "turret_fire", fire (0x9228D4) and play the sound
void Turret_FireLoop_128860(X86Context& c) {
    Push(c, c.esi);  // 00128860 push esi
    c.esi = R32(c.esp + 0x8u);  // 00128861 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00128865 push esi
    CallAt(c, R32(0x922B90u), 0x0012886C);  // 00128866 call [0x00922B90]
    c.ecx = 0u;  // 0012886C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0012886E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00128873 setnle cl
    c.eax = c.ecx;  // 00128876 mov eax, ecx
    if (c.eax == 0) goto loc_001288D4;  // 0012887A jz 0x001288D4
    c.esp = c.esp;  // 0012887C lea esp, [esp]
loc_00128880:
    Push(c, 0x83AA04u);  // 00128880 push 0x83AA04
    Push(c, c.ecx);  // 00128885 push ecx
    c.eax = c.esp;  // 00128886 mov eax, esp
    W32(c.eax, c.esi);  // 00128888 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0012888F);  // 0012888A call 0x0011E750
    Push(c, c.esi);  // 0012888F push esi
    CallAt(c, R32(0x922B90u), 0x00128896);  // 00128890 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00128896 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 0012889B jle 0x001288C6
        Push(c, c.esi);  // 0012889D push esi
        CallAt(c, R32(0x9228D4u), 0x001288A4);  // 0012889E call [0x009228D4]
        c.edx = R32(0x8CD4B8u);  // 001288A4 mov edx, [0x008CD4B8]
        Push(c, 0x1u);  // 001288AA push 0x01
        Push(c, 0x3F800000u);  // 001288AC push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 001288B1 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001288B6 push 0x3F800000
        Push(c, c.edx);  // 001288BB push edx
        Push(c, c.esi);  // 001288BC push esi
        CallAt(c, R32(0x9225D8u), 0x001288C3);  // 001288BD call [0x009225D8]
        c.esp = c.esp + 0x1Cu;  // 001288C3 add esp, 0x1C
    }
    Push(c, c.esi);  // 001288C6 push esi
    CallAt(c, R32(0x922B90u), 0x001288CD);  // 001288C7 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 001288CD add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00128880;  // 001288D2 jnle 0x00128880
loc_001288D4:
    c.esi = Pop(c);  // 001288D4 pop esi
    return Ret(c);  // 001288D5 ret
}
}  // namespace
DECOMP_FUNC(00121320) { decomp::Turret_FireIfAlive_121320(ctx); }
DECOMP_FUNC(001213C0) { decomp::Turret_FireIfAliveQuiet_1213C0(ctx); }
DECOMP_FUNC(001219D0) { decomp::Turret_FireIfAliveQuiet_1219D0(ctx); }
DECOMP_FUNC(00122AD0) { decomp::Turret_FireIfAliveQuiet_122AD0(ctx); }
DECOMP_FUNC(00122D10) { decomp::Turret_FireIfAlive_122D10(ctx); }
DECOMP_FUNC(00123BE0) { decomp::Turret_FireIfAliveQuiet_123BE0(ctx); }
DECOMP_FUNC(00127D30) { decomp::Turret_FireLoop_127D30(ctx); }
DECOMP_FUNC(00127DB0) { decomp::Turret_FireLoop_127DB0(ctx); }
DECOMP_FUNC(00128720) { decomp::Turret_FireLoopQuiet_128720(ctx); }
DECOMP_FUNC(00128780) { decomp::Turret_FireLoopQuiet_128780(ctx); }
DECOMP_FUNC(00128860) { decomp::Turret_FireLoop_128860(ctx); }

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

// Vehicle_EmptyUnused_224EA0 (00224EA0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224EA0(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F70 (00224F70): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F70(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F80 (00224F80): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F80(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F90 (00224F90): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F90(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248820 (00248820): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248820(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248ED0 (00248ED0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248ED0(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248F50 (00248F50): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F50(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248F60 (00248F60): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F60(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_24BEB0 (0024BEB0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_24BEB0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00224EA0) { decomp::Vehicle_EmptyUnused_224EA0(ctx); }
DECOMP_FUNC(00224F70) { decomp::Vehicle_EmptyUnused_224F70(ctx); }
DECOMP_FUNC(00224F80) { decomp::Vehicle_EmptyUnused_224F80(ctx); }
DECOMP_FUNC(00224F90) { decomp::Vehicle_EmptyUnused_224F90(ctx); }
DECOMP_FUNC(00248820) { decomp::Vehicle_EmptyUnused_248820(ctx); }
DECOMP_FUNC(00248ED0) { decomp::Vehicle_EmptyUnused_248ED0(ctx); }
DECOMP_FUNC(00248F50) { decomp::Vehicle_EmptyUnused_248F50(ctx); }
DECOMP_FUNC(00248F60) { decomp::Vehicle_EmptyUnused_248F60(ctx); }
DECOMP_FUNC(0024BEB0) { decomp::Vehicle_EmptyUnused_24BEB0(ctx); }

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

// SP_func_pendulum (0025ABE0): the func_pendulum spawn function: speed (default 30), dmg (2) and phase spawn keys,
// the brush model set, the swing period from the length (at least 8) and g_gravity, the trajectory set from the
// angles
void SP_func_pendulum(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    c.ebx = R32(0x98E920u);
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    Push(c, c.edi);
    if ((ua & ub) == 0) {
        c.ebx = c.ebx | 0x1u;
        c.edx = 0x833A44u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC04);
        W32(0x98E91Cu, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {
        c.ebx = c.ebx | 0x2u;
        c.edx = 0x83B060u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC21);
        W32(0x98E918u, c.eax);
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {
        c.ebx = c.ebx | 0x4u;
        c.edx = 0x83B050u;
        W32(0x98E920u, c.ebx);
        CallAt(c, 0x00292FE0, 0x0025AC3E);
        W32(0x98E914u, c.eax);
    }
    c.edx = R32(0x98E91Cu);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, 0x41F00000u);
    CallAt(c, 0x00249DA0, 0x0025AC58);
    c.esi = R32(c.esp + 0x20u);
    c.edx = R32(0x98E918u);
    c.edi = c.esi + 0x358u;
    Push(c, 0x2u);
    CallAt(c, 0x00249D40, 0x0025AC6F);
    c.edx = R32(0x98E914u);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00249DA0, 0x0025AC81);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AC8B);
    x87_push(c, double(F(c.esi + 0xE8u)));
    { ST_a3_r13(c, 0) = std::fabs(ST_a3_r13(c, 0)); }
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<float>(ea) = (float)ST_a3_r13(c, 0); }
    x87_push(c, double(F(0x83ED78u)));
    da = ST_a3_r13(c, 0); db = ST_a3_r13(c, 1); x87_pop(c);
    { ST_a3_r13(c, 0) = ST_a3_r13(c, 0); x87_pop(c); }
    if (da > db) {
        LoadSS(c, 0, R32(0x83ED78u));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
    }
    x87_push(c, double(F(c.esp + 0x18u)));
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, (d * s)); }
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, (s / d)); }
    { ST_a3_r13(c, 0) = x87_prec(c, std::sqrt(ST_a3_r13(c, 0))); }
    { uint32_t ea = (uint32_t)(0x83F118u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(0x83EB9Cu)));
    { double s = ST_a3_r13(c, 1); double d = ST_a3_r13(c, 0); ST_a3_r13(c, 0) = x87_prec(c, (d / s)); }
    CallAt(c, 0x001F0BF4, 0x0025ACD6);
    { ST_a3_r13(c, 0) = ST_a3_r13(c, 0); x87_pop(c); }
    c.edi = c.eax;
    W32(c.esi + 0x1Cu, c.edi);
    CallAt(c, 0x002583F0, 0x0025ACE2);
    c.edx = R32(c.esi + 0x140u);
    c.ecx = R32(c.esi + 0x148u);
    W32(c.esi + 0x20u, c.edx);
    c.eax = R32(c.esi + 0x144u);
    W32(c.esi + 0x28u, c.ecx);
    c.ecx = R32(c.esi + 0x158u);
    W32(c.esi + 0x24u, c.eax);
    c.edx = R32(c.esi + 0x150u);
    W32(c.esi + 0x44u, c.edx);
    c.eax = R32(c.esi + 0x154u);
    c.xmm[0].f[0] = float(int32_t(c.edi));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);
    W32(c.esi + 0x40u, c.edi);
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    LoadSS(c, 0, R32(c.esp + 0x10u));
    c.edi = Pop(c);
    W32(c.esi + 0x48u, c.eax);
    W32(c.esi + 0x4Cu, c.ecx);
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x38u, 0x4u);
    W32(c.esi + 0x58u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// SP_func_static (0025AF90): the func_static spawn function: the brush model set and the entity initialised
// (0x2583F0), its origin kept as the base position; spawnflag 1 unlinks it; a health key (unless spawnflag 0x10)
// makes it take damage (+0x29C); spawnflags 2 or 4 make it damageable with 9999 health, the scale +0x38C times 1000
// (1000 when unset) and +0x370 4 when unset
void SP_func_static(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AF9D);
    CallAt(c, 0x002583F0, 0x0025AFA2);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2A0u)));
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    c.ebx = 0x1u;
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x33Cu, 0xBu);
    if ((ua & ub) != 0) {
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        CallAt(c, 0x002AACB0, 0x0025AFE7);
    }
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_0025B037;
    if ((uint32_t(R8(0x98E93Cu)) & (c.ebx & 0xFF)) == 0) {
        c.eax = R32(0x98E93Cu);
        c.eax = c.eax | c.ebx;
        c.edx = 0x8367C8u;
        W32(0x98E93Cu, c.eax);
        CallAt(c, 0x00292FE0, 0x0025B00E);
        W32(0x98E938u, c.eax);
    }
    c.edx = R32(0x98E938u);
    Push(c, c.edi);
    Push(c, 0x0u);
    c.edi = c.esp + 0x14u;
    CallAt(c, 0x00249D40, 0x0025B025);
    c.eax = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
    ua = c.eax;
    c.edi = Pop(c);
    if (ua == 0) goto loc_0025B037;
    W32(c.esi + 0x29Cu, c.ebx);
loc_0025B037:
    if ((uint32_t(R8(c.esi + 0x2A0u)) & 0x6u) == 0) goto loc_0025B09B;
    LoadSS(c, 0, R32(c.esi + 0x38Cu));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB9Cu));
        goto loc_0025B06F;
    }
    LoadSS(c, 0, R32(c.esi + 0x38Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);
loc_0025B06F:
    c.eax = R32(c.esi + 0x370u);
    ua = c.eax;
    W32(c.esi + 0x38Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x29Cu, c.ebx);
    W32(c.esi + 0x350u, 0x270Fu);
    if (ua != 0) goto loc_0025B09B;
    W32(c.esi + 0x370u, 0x4u);
loc_0025B09B:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0025ABE0) { decomp::SP_func_pendulum(ctx); }
DECOMP_FUNC(0025AF90) { decomp::SP_func_static(ctx); }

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
namespace decomp::exact {
// Vehicle_ResetCachedBounds (0024F5F0): the first word of every 0x84-byte vehicle record (0x94D95C to 0x95029C)
// cleared
static void Vehicle_ResetCachedBounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0024F5F0 push ebp
    c.ebp = c.esp;  // 0024F5F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0024F5F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0024F5F6 sub esp, 0x34
    c.eax = R32(0x98537Cu);  // 0024F5F9 mov eax, [0x0098537C]
    Push(c, c.ebx);  // 0024F5FE push ebx
    c.edx = 0u;  // 0024F5FF xor edx, edx
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 0024F603 push esi
    Push(c, c.edi);  // 0024F604 push edi
    W32(0x95F68Cu, c.edx);  // 0024F605 mov [0x0095F68C], edx
    if (ua == ub) goto loc_0024F6F8;  // 0024F60B jz 0x0024F6F8
    c.esi = 0u;  // 0024F611 xor esi, esi
    if (uint32_t(R16(0x986000u)) <= (c.edx & 0xFFFF)) goto loc_0024F6F8;  // 0024F61A jbe 0x0024F6F8
    LoadSS(c, 0, R32(0x82EED0u));  // 0024F620 movss xmm0, dword ptr [0x0082EED0]
    goto loc_0024F630;  // 0024F628 jmp 0x0024F630
loc_0024F630:
    c.eax = R32(0x98537Cu);  // 0024F630 mov eax, [0x0098537C]
    c.ecx = R32(c.edx + c.eax * 1 + 0x170u);  // 0024F635 mov ecx, [edx+eax*1+0x170]
    c.eax = c.ecx;  // 0024F63C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024F63E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024F6E2;  // 0024F648 jnl 0x0024F6E2
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0024F64E mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024F655 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0024F6E2;  // 0024F65A jnz 0x0024F6E2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0024F660 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0024F6E2;  // 0024F669 jz 0x0024F6E2
    c.ecx = c.eax + 0x430u;  // 0024F66B lea ecx, [eax+0x430]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0024F671 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024F677 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0024F67D movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0024F683 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0024F689 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0024F68E movaps [esp+0x20], xmm1
    c.ebx = R32(c.esp + 0x20u);  // 0024F693 mov ebx, [esp+0x20]
    c.edi = c.ecx;  // 0024F697 mov edi, ecx
    W32(c.edi, c.ebx);  // 0024F699 mov [edi], ebx
    c.ebx = R32(c.esp + 0x24u);  // 0024F69B mov ebx, [esp+0x24]
    W32(c.edi + 0x4u, c.ebx);  // 0024F69F mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 0024F6A2 mov ebx, [esp+0x28]
    W32(c.edi + 0x8u, c.ebx);  // 0024F6A6 mov [edi+0x08], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0024F6A9 mov ebx, [esp+0x2C]
    W32(c.edi + 0xCu, c.ebx);  // 0024F6AD mov [edi+0x0C], ebx
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0024F6B0 movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0024F6B3 movaps xmm2, [0x0082E0B0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 0024F6BA xorps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0024F6BD movaps [esp+0x30], xmm2
    c.ecx = R32(c.esp + 0x30u);  // 0024F6C2 mov ecx, [esp+0x30]
    c.eax = c.eax + 0x440u;  // 0024F6C6 add eax, 0x440
    W32(c.eax, c.ecx);  // 0024F6CB mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0024F6CD mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.ecx);  // 0024F6D1 mov [eax+0x04], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0024F6D4 mov ecx, [esp+0x38]
    W32(c.eax + 0x8u, c.ecx);  // 0024F6D8 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0024F6DB mov ecx, [esp+0x3C]
    W32(c.eax + 0xCu, c.ecx);  // 0024F6DF mov [eax+0x0C], ecx
loc_0024F6E2:
    c.eax = uint32_t(R16(0x986000u));  // 0024F6E2 movzx eax, word ptr [0x00986000]
    c.esi = c.esi + 1u;  // 0024F6E9 inc esi
    c.edx = c.edx + 0x340u;  // 0024F6EA add edx, 0x340
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024F630;  // 0024F6F2 jl 0x0024F630
loc_0024F6F8:
    c.edi = Pop(c);  // 0024F6F8 pop edi
    c.esi = Pop(c);  // 0024F6F9 pop esi
    c.ebx = Pop(c);  // 0024F6FA pop ebx
    c.esp = c.ebp;  // 0024F6FB mov esp, ebp
    c.ebp = Pop(c);  // 0024F6FD pop ebp
    return Ret(c);  // 0024F6FE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024F5F0) { decomp::exact::Vehicle_ResetCachedBounds(ctx); }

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

// RespawnItem (00258CE0): Q3's RespawnItem: for an item with a team ("RespawnItem: bad teammaster" without a
// master), a random member of the team chain (+0x37C) chosen with the title's rand; that item made solid again
// (contents +0x134 0x407C0008, flags +0x2A4 0x400 and +0xD4 1 cleared), linked (SV_LinkEntity) and its next think
// (+0x328) cleared
void RespawnItem(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = R32(c.edi + 0x2F8u);
    if (c.eax == 0) goto loc_00258D49;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00258D49;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00258D49;
    c.eax = R32(c.edi + 0x380u);
    if (c.eax == 0) {
        Push(c, 0x83B6F0u);
        CallAt(c, 0x00248AF0, 0x00258D0D);
        c.esp = c.esp + 0x4u;
    }
    c.edi = R32(c.edi + 0x380u);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.edi;
    c.eax = c.edi;
    if (ua == 0) goto loc_00258D2B;
loc_00258D20:
    c.eax = R32(c.eax + 0x37Cu);
    c.esi = c.esi + 1u;
    if (c.eax != 0) goto loc_00258D20;
loc_00258D2B:
    CallAt(c, 0x001EFCC0, 0x00258D30);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x258D31, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x258D31, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x258D31, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    if (int32_t(c.edx) <= 0) goto loc_00258D49;
    goto loc_00258D40;
loc_00258D40:
    c.edx = c.edx - 1u;
    ua = c.edx;
    c.edi = R32(c.edi + 0x37Cu);
    if (ua != 0) goto loc_00258D40;
loc_00258D49:
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = R32(c.edi + 0xD4u);
    c.ecx = c.ecx & 0xFFFFFBFFu;
    c.eax = c.eax & 0xFFFFFFFEu;
    W32(c.edi + 0x134u, 0x407C0008u);
    W32(c.edi + 0x2A4u, c.ecx);
    W32(c.edi + 0xD4u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00258D79);
    W32(c.edi + 0x328u, 0x0u);
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00258CE0) { decomp::RespawnItem(ctx); }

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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r8(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r8(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// SP_func_rotating (0025AEC0): a rotating mover spawned (Q3's SP_func_rotating): its speed (+0x2FC, 100 when 0) on
// the axis its spawn flags pick (4 roll +0x58, 8 pitch +0x50, else yaw +0x54), the move type 2, its brush model set
// (SV_SetBrushModel) and mover made (0x2583F0), its position kept, and linked (SV_LinkEntity), or with flag 2 made
// not solid and unlinked
void SP_func_rotating(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    LoadSS(c, 0, R32(c.esi + 0x2FCu));
    SetHigh8(c.eax, LahfOf_a3_r8(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity_a3_r8(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB90u));
        W32(c.esi + 0x2FCu, c.xmm[0].u[0]);
    }
    c.eax = R32(c.esi + 0x2A0u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x38u, 0x2u);
    if ((ua & ub) == 0) goto loc_0025AF22;
    if (((c.eax & 0xFF) & 0x4u) != 0) {
        c.eax = R32(c.esi + 0x2FCu);
        W32(c.esi + 0x58u, c.eax);
        goto loc_0025AF22;
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {
        c.ecx = R32(c.esi + 0x2FCu);
        W32(c.esi + 0x50u, c.ecx);
        goto loc_0025AF22;
    }
    c.edx = R32(c.esi + 0x2FCu);
    W32(c.esi + 0x54u, c.edx);
loc_0025AF22:
    c.eax = R32(c.esi + 0x358u);
    if (c.eax == 0) {
        W32(c.esi + 0x358u, 0x2u);
    }
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x0025AF3D);
    CallAt(c, 0x002583F0, 0x0025AF42);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x2u;
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x28u, c.edx);
    if ((ua & ub) != 0) {
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x10u);
        c.eax = c.esi + 0xD0u;
        W32(c.eax, 0x0u);
        c.esi = Pop(c);
        return Jump(c, 0x002AACB0);
    }
    Push(c, c.edi);
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x0025AF87);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0025AEC0) { decomp::SP_func_rotating(ctx); }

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

// st(i) of the x87 stack
inline double& ST_g_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Vehicle_Thunk_B31F0 (002250D0): a jump to 0xB31F0
void Vehicle_Thunk_B31F0(X86Context& c) {
    return Jump(c, 0x000B31F0);
}

// Vehicle_Thunk_B41A0 (00225510): a jump to 0xB41A0
void Vehicle_Thunk_B41A0(X86Context& c) {
    return Jump(c, 0x000B41A0);
}

// Vehicle_SetWheelState (002259D0): the wheel state (eax) stored at +0x1D34, the vehicle updated (0xB3640, 0xB3050)
// and its +0x1D3C and +0x1D38 cleared (in: ESI, EAX)
void Vehicle_SetWheelState(X86Context& c) {
    c.ecx = c.esi;
    W32(c.esi + 0x1D34u, c.eax);
    CallAt(c, 0x000B3640, 0x002259DD);
    c.ecx = c.esi;
    CallAt(c, 0x000B3050, 0x002259E4);
    c.xmm[0] = X86Xmm{};
    W8(c.esi + 0x1D3Cu, uint8_t(0x0u));
    W32(c.esi + 0x1D38u, c.xmm[0].u[0]);
    return Ret(c);
}

// Vehicle_SetField1D30 (00225A30): ecx stored at eax+0x1D30 (in: EAX, ECX)
void Vehicle_SetField1D30(X86Context& c) {
    W32(c.eax + 0x1D30u, c.ecx);
    return Ret(c);
}

// Vehicle_GetSpeedFactor (00225BC0): the vehicle's speed (|+0x30| over +0x500, x87) clamped to 0..1, and (1 - that)
// times 0x83EBA8, the type's +0x38 and 0x8DB410 (in: ECX, EAX)
void Vehicle_GetSpeedFactor(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x20u;
    c.ecx = c.ecx + 0x30u;
    c.edx = R32(c.ecx);
    W32(c.esp + 0x10u, c.edx);
    x87_push(c, double(F(c.esp + 0x10u)));
    { ST_g_small6(c, 0) = std::fabs(ST_g_small6(c, 0)); }
    c.edx = R32(c.ecx + 0x4u);
    { uint32_t ea = (uint32_t)(c.eax + 0x500u); double s = (double)kernel::G<float>(ea); double d = ST_g_small6(c, 0); ST_g_small6(c, 0) = x87_prec(c, (d / s)); }
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.esp + 0x18u, c.edx);
    W32(c.esp + 0x1Cu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST_g_small6(c, 0); }
    x87_push(c, double(F(0x83EAFCu)));
    da = ST_g_small6(c, 0); db = ST_g_small6(c, 1); x87_pop(c);
    { ST_g_small6(c, 0) = ST_g_small6(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[1] = X86Xmm{};
        goto loc_00225C1E;
    }
    LoadSS(c, 1, R32(c.esp + 0xCu));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00225C1E;
    c.xmm[1] = c.xmm[0];
loc_00225C1E:
    c.edx = R32(c.eax + 0x420u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x38u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8DB410u);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Vehicle_GetDefTable (00248A70): returns 0x950E00
void Vehicle_GetDefTable(X86Context& c) {
    c.eax = 0x950E00u;
    return Ret(c);
}

// Vehicle_GetHandle950230 (00248B50): the word at 0x950230 + eax*4 (in: EAX)
void Vehicle_GetHandle950230(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x950230u);
    return Ret(c);
}

// Vehicle_ClearHandles (00248B60): the 0x100 words at 0x950230 cleared and the first set to 1
void Vehicle_ClearHandles(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0x100u;
    c.eax = 0u;
    c.edi = 0x950230u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x950230u, 0x1u);
    c.edi = Pop(c);
    return Ret(c);
}

// Vehicle_GetDef95C0B0 (00248C30): the word at 0x95C0B0 + eax*4 (in: EAX)
void Vehicle_GetDef95C0B0(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x95C0B0u);
    return Ret(c);
}

// Vehicle_GetPartPtr (00248EC0): eax + 0x198 (in: EAX)
void Vehicle_GetPartPtr(X86Context& c) {
    c.eax = c.eax + 0x198u;
    return Ret(c);
}

// Vehicle_ClearByte01 (00248F40): the byte at eax+1 cleared (in: EAX)
void Vehicle_ClearByte01(X86Context& c) {
    W8(c.eax + 0x1u, uint8_t(0x0u));
    return Ret(c);
}

// Vehicle_FreeTables (00249E10): the tables at 0x95F694 (its count at 0x986000 cleared) and 0x95F690 freed and
// cleared
void Vehicle_FreeTables(X86Context& c) {
    c.eax = R32(0x95F694u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x00249E1F);
        c.esp = c.esp + 0x4u;
        W32(0x95F694u, 0x0u);
        W16(0x986000u, uint16_t(0x0u));
    }
    c.eax = R32(0x95F690u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x00249E44);
        c.esp = c.esp + 0x4u;
        W32(0x95F690u, 0x0u);
    }
    return Ret(c);
}

// Vehicle_FindDefIndexThunk (00249E60): a jump to Vehicle_FindDefIndex
void Vehicle_FindDefIndexThunk(X86Context& c) {
    return Jump(c, 0x002487D0);
}

// AnimTree_GetRootDeltaThunk (0025D000): AnimTree_GetTreeRootDelta of the short argument (in: EDI, ESI)
void AnimTree_GetRootDeltaThunk(X86Context& c) {
    c.ecx = uint32_t(R16(c.esp + 0x4u));
    goto loc_002E7520;
loc_002E7520:
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x60u;
    LoadSS(c, 0, R32(0x83EB20u));
    c.eax = 0x1u;
    Push(c, 0x0u);
    Push(c, c.eax);
    W8(0x929CC8u, uint8_t((c.eax & 0xFF)));
    W32(0x92980Cu, c.eax);
    c.eax = c.esp + 0x8u;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    Push(c, c.eax);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    Push(c, c.ecx);
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    CallAt(c, 0x002E67D0, 0x002E7586);
    c.esp = c.esp + 0x14u;
    c.eax = c.esp;
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    CallAt(c, 0x0001C890, 0x002E7596);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.edi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002250D0) { decomp::Vehicle_Thunk_B31F0(ctx); }
DECOMP_FUNC(00225510) { decomp::Vehicle_Thunk_B41A0(ctx); }
DECOMP_FUNC(002259D0) { decomp::Vehicle_SetWheelState(ctx); }
DECOMP_FUNC(00225A30) { decomp::Vehicle_SetField1D30(ctx); }
DECOMP_FUNC(00225BC0) { decomp::Vehicle_GetSpeedFactor(ctx); }
namespace decomp::exact {
// Vehicle_UpdateThenTick (0022EBD0): 0xB3690 called, then on to 0x22C0F0
static void Vehicle_UpdateThenTick(X86Context& c) {
    CallAt(c, 0x000B3690, 0x0022EBD5);  // 0022EBD0 call 0x000B3690
    return Jump(c, 0x0022C0F0);  // 0022EBD5 jmp 0x0022C0F0
}
}  // namespace decomp::exact
DECOMP_FUNC(0022EBD0) { decomp::exact::Vehicle_UpdateThenTick(ctx); }
DECOMP_FUNC(00248A70) { decomp::Vehicle_GetDefTable(ctx); }
DECOMP_FUNC(00248B50) { decomp::Vehicle_GetHandle950230(ctx); }
DECOMP_FUNC(00248B60) { decomp::Vehicle_ClearHandles(ctx); }
DECOMP_FUNC(00248C30) { decomp::Vehicle_GetDef95C0B0(ctx); }
DECOMP_FUNC(00248EC0) { decomp::Vehicle_GetPartPtr(ctx); }
DECOMP_FUNC(00248F40) { decomp::Vehicle_ClearByte01(ctx); }
DECOMP_FUNC(00249E10) { decomp::Vehicle_FreeTables(ctx); }
DECOMP_FUNC(00249E60) { decomp::Vehicle_FindDefIndexThunk(ctx); }
namespace decomp::exact {
// Turret_PickIdleTarget (0024FCC0): after 0x1194 ms past its last pick (+0x1C), a turret's (edi) random idle angles
// (Q_rand) set at +0x68/+0x6C and aimed (Turret_UpdateTargetAngles) (in: EDI)
static void Turret_PickIdleTarget(X86Context& c) {
    c.ecx = R32(0x98540Cu);  // 0024FCC0 mov ecx, [0x0098540C]
    Push(c, c.esi);  // 0024FCC6 push esi
    c.esi = R32(c.edi + 0x24Cu);  // 0024FCC7 mov esi, [edi+0x24C]
    c.eax = R32(c.esi + 0x1Cu);  // 0024FCCD mov eax, [esi+0x1C]
    c.eax = c.eax + 0x1194u;  // 0024FCD0 add eax, 0x1194
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 0024FCD7 jle 0x0024FD2A
        Push(c, c.ebx);  // 0024FCD9 push ebx
        CallAt(c, 0x001EFCC0, 0x0024FCDF);  // 0024FCDA call 0x001EFCC0
        c.ecx = c.eax;  // 0024FCDF mov ecx, eax
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0024FCE1 cdq
        c.ebx = 0xBB8u;  // 0024FCE2 mov ebx, 0xBB8
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebx; if (!d) x86_trap(c, 0x24FCE7, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FCE7, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FCE7, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0024FCE7 idiv ebx
        c.eax = R32(0x98540Cu);  // 0024FCE9 mov eax, [0x0098540C]
        c.ebx = 0xCu;  // 0024FCEE mov ebx, 0x0C
        c.eax = c.eax - c.edx;  // 0024FCF3 sub eax, edx
        W32(c.esi + 0x1Cu, c.eax);  // 0024FCF5 mov [esi+0x1C], eax
        c.eax = c.ecx;  // 0024FCF8 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0024FCFA cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebx; if (!d) x86_trap(c, 0x24FCFB, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FCFB, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FCFB, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0024FCFB idiv ebx
        c.eax = c.ecx;  // 0024FCFD mov eax, ecx
        c.ecx = 0x28u;  // 0024FCFF mov ecx, 0x28
        c.ebx = Pop(c);  // 0024FD04 pop ebx
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 0024FD05 cvtsi2ss xmm0, edx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0024FD09 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x24FD0A, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x24FD0A, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x24FD0A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0024FD0A idiv ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);  // 0024FD0C subss xmm0, [0x0083ECD0]
        W32(c.esi + 0x68u, c.xmm[0].u[0]);  // 0024FD14 movss [esi+0x68], xmm0
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 0024FD19 cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);  // 0024FD1D subss xmm0, [0x0083EB5C]
        W32(c.esi + 0x6Cu, c.xmm[0].u[0]);  // 0024FD25 movss [esi+0x6C], xmm0
    }
    c.esi = c.esi + 0x68u;  // 0024FD2A add esi, 0x68
    Push(c, c.esi);  // 0024FD2D push esi
    Push(c, c.edi);  // 0024FD2E push edi
    c.edx = 0x1u;  // 0024FD2F mov edx, 0x01
    CallAt(c, 0x0024E300, 0x0024FD39);  // 0024FD34 call 0x0024E300
    c.esp = c.esp + 0x8u;  // 0024FD39 add esp, 0x08
    c.esi = Pop(c);  // 0024FD3C pop esi
    return Ret(c);  // 0024FD3D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024FCC0) { decomp::exact::Turret_PickIdleTarget(ctx); }
DECOMP_FUNC(0025D000) { decomp::AnimTree_GetRootDeltaThunk(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit of the vehicle physics state.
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

// AtExit_9883b0 (00379BC0): at exit: the vehicle physics state 0x9883B0 destroyed (0x27D30)
void AtExit_9883b0(X86Context& c) {
    c.eax = 0x9883B0u;  // 00379BC0 mov eax, 0x9883B0
    return Jump(c, 0x00027D30);  // 00379BC5 jmp 0x00027D30
}
}  // namespace decomp

DECOMP_FUNC(00379BC0) { decomp::AtExit_9883b0(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrVehNode_SetTargetname (00016990): a vehicle node's (0x95C228 table) targetname string (+0) assigned from the string argument, which is then released
void ScrVehNode_SetTargetname(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00016990 mov eax, [esp+0x04]
    c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00016994 mov ecx, [eax*4+0x95C228]
    if (c.ecx == 0) goto loc_000169AE;  // 0001699D jz 0x000169AE
    if (c.eax == 0xFFFFFFFFu) goto loc_000169AE;  // 000169A2 jz 0x000169AE
    c.eax = c.esp + 0x8u;  // 000169A4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000169A8 push eax
    CallAt(c, 0x0011D600, 0x000169AE);  // 000169A9 call 0x0011D600
loc_000169AE:
    c.ecx = c.esp + 0x8u;  // 000169AE lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 000169B2 jmp 0x0011D640
}

// ScrVehNode_SetTarget (00016A00): a vehicle node's target string (+4) assigned from the string argument, which is then released
void ScrVehNode_SetTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016A00 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016A04 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016A21;  // 00016A0D jz 0x00016A21
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016A21;  // 00016A12 jz 0x00016A21
    c.ecx = c.esp + 0x8u;  // 00016A14 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00016A18 push ecx
    c.ecx = c.eax + 0x4u;  // 00016A19 lea ecx, [eax+0x04]
    CallAt(c, 0x0011D600, 0x00016A21);  // 00016A1C call 0x0011D600
loc_00016A21:
    c.ecx = c.esp + 0x8u;  // 00016A21 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016A25 jmp 0x0011D640
}

// ScrVehNode_SetOrigin (00016A70): a vehicle node's origin (+0x14) set from the vector argument
void ScrVehNode_SetOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016A70 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016A74 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016A9B;  // 00016A7D jz 0x00016A9B
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016A9B;  // 00016A82 jz 0x00016A9B
    c.ecx = R32(c.esp + 0x8u);  // 00016A84 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 00016A88 mov edx, [esp+0x0C]
    c.eax = c.eax + 0x14u;  // 00016A8C add eax, 0x14
    W32(c.eax, c.ecx);  // 00016A8F mov [eax], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00016A91 mov ecx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 00016A95 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00016A98 mov [eax+0x08], ecx
loc_00016A9B:
    return Ret(c);  // 00016A9B ret
}

// ScrVehNode_SetAngles (00016AF0): a vehicle node's angles (+0x2C) set from the vector argument
void ScrVehNode_SetAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016AF0 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016AF4 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016B1B;  // 00016AFD jz 0x00016B1B
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016B1B;  // 00016B02 jz 0x00016B1B
    c.ecx = R32(c.esp + 0x8u);  // 00016B04 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 00016B08 mov edx, [esp+0x0C]
    c.eax = c.eax + 0x2Cu;  // 00016B0C add eax, 0x2C
    W32(c.eax, c.ecx);  // 00016B0F mov [eax], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00016B11 mov ecx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 00016B15 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00016B18 mov [eax+0x08], ecx
loc_00016B1B:
    return Ret(c);  // 00016B1B ret
}

// ScrVehNode_SetSpeed (00016B70): a vehicle node's speed (+8) set
void ScrVehNode_SetSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016B70 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016B74 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016B8F;  // 00016B7D jz 0x00016B8F
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016B8F;  // 00016B82 jz 0x00016B8F
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00016B84 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016B8A movss [eax+0x08], xmm0
loc_00016B8F:
    return Ret(c);  // 00016B8F ret
}

// ScrVehNode_GetSpeed (00016B90): a vehicle node's speed (+8) on the x87 stack, else the constant 0x83EAFC
void ScrVehNode_GetSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016B90 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016B94 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016BA8;  // 00016B9D jz 0x00016BA8
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016BA8;  // 00016BA2 jz 0x00016BA8
    x87_push(c, double(F(c.eax + 0x8u)));  // 00016BA4 fld [eax+0x08]
    return Ret(c);  // 00016BA7 ret
loc_00016BA8:
    x87_push(c, double(F(0x83EAFCu)));  // 00016BA8 fld [0x0083EAFC]
    return Ret(c);  // 00016BAE ret
}

// ScrVehNode_SetLookahead (00016BB0): a vehicle node's lookahead (+0xC) set
void ScrVehNode_SetLookahead(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016BB0 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016BB4 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016BCF;  // 00016BBD jz 0x00016BCF
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016BCF;  // 00016BC2 jz 0x00016BCF
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00016BC4 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00016BCA movss [eax+0x0C], xmm0
loc_00016BCF:
    return Ret(c);  // 00016BCF ret
}

// ScrVehNode_GetLookahead (00016BD0): a vehicle node's lookahead (+0xC) on the x87 stack, else the constant 0x83EAFC
void ScrVehNode_GetLookahead(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016BD0 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016BD4 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016BE8;  // 00016BDD jz 0x00016BE8
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016BE8;  // 00016BE2 jz 0x00016BE8
    x87_push(c, double(F(c.eax + 0xCu)));  // 00016BE4 fld [eax+0x0C]
    return Ret(c);  // 00016BE7 ret
loc_00016BE8:
    x87_push(c, double(F(0x83EAFCu)));  // 00016BE8 fld [0x0083EAFC]
    return Ret(c);  // 00016BEE ret
}

// ScrVehNode_SetScriptNoteworthy (00016BF0): a vehicle node's script_noteworthy string (+0x10) assigned from the string argument, which is then released
void ScrVehNode_SetScriptNoteworthy(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00016BF0 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016BF4 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016C11;  // 00016BFD jz 0x00016C11
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016C11;  // 00016C02 jz 0x00016C11
    c.ecx = c.esp + 0x8u;  // 00016C04 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00016C08 push ecx
    c.ecx = c.eax + 0x10u;  // 00016C09 lea ecx, [eax+0x10]
    CallAt(c, 0x0011D600, 0x00016C11);  // 00016C0C call 0x0011D600
loc_00016C11:
    c.ecx = c.esp + 0x8u;  // 00016C11 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016C15 jmp 0x0011D640
}

}  // namespace
}  // namespace
DECOMP_FUNC(00016990) { decomp::ScrVehNode_SetTargetname(ctx); }
DECOMP_FUNC(00016A00) { decomp::ScrVehNode_SetTarget(ctx); }
DECOMP_FUNC(00016A70) { decomp::ScrVehNode_SetOrigin(ctx); }
DECOMP_FUNC(00016AF0) { decomp::ScrVehNode_SetAngles(ctx); }
DECOMP_FUNC(00016B70) { decomp::ScrVehNode_SetSpeed(ctx); }
DECOMP_FUNC(00016B90) { decomp::ScrVehNode_GetSpeed(ctx); }
DECOMP_FUNC(00016BB0) { decomp::ScrVehNode_SetLookahead(ctx); }
DECOMP_FUNC(00016BD0) { decomp::ScrVehNode_GetLookahead(ctx); }
DECOMP_FUNC(00016BF0) { decomp::ScrVehNode_SetScriptNoteworthy(ctx); }

// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrVehNode_GetOrigin (00016AA0): a vehicle node's origin (+0x14) copied to the out vector, else the undefined vector value (0x922EB8)
void ScrVehNode_GetOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00016AA0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016AA4 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016AD0;  // 00016AAD jz 0x00016AD0
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016AD0;  // 00016AB2 jz 0x00016AD0
    c.ecx = c.eax + 0x14u;  // 00016AB4 lea ecx, [eax+0x14]
    c.eax = R32(c.esp + 0x4u);  // 00016AB7 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00016ABB push esi
    c.esi = R32(c.ecx);  // 00016ABC mov esi, [ecx]
    c.edx = c.eax;  // 00016ABE mov edx, eax
    W32(c.edx, c.esi);  // 00016AC0 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00016AC2 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016AC5 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016AC8 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016ACB mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00016ACE pop esi
    return Ret(c);  // 00016ACF ret
loc_00016AD0:
    c.eax = R32(c.esp + 0x4u);  // 00016AD0 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016AD4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 00016ADC movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016AE0 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016AE5 movss [eax+0x08], xmm0
    return Ret(c);  // 00016AEA ret
}

// ScrVehNode_GetAngles (00016B20): a vehicle node's angles (+0x2C) copied to the out vector, else the undefined vector value (0x922EB8)
void ScrVehNode_GetAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00016B20 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 00016B24 mov eax, [ecx*4+0x95C228]
    if (c.eax == 0) goto loc_00016B50;  // 00016B2D jz 0x00016B50
    if (c.ecx == 0xFFFFFFFFu) goto loc_00016B50;  // 00016B32 jz 0x00016B50
    c.ecx = c.eax + 0x2Cu;  // 00016B34 lea ecx, [eax+0x2C]
    c.eax = R32(c.esp + 0x4u);  // 00016B37 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00016B3B push esi
    c.esi = R32(c.ecx);  // 00016B3C mov esi, [ecx]
    c.edx = c.eax;  // 00016B3E mov edx, eax
    W32(c.edx, c.esi);  // 00016B40 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00016B42 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016B45 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016B48 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016B4B mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00016B4E pop esi
    return Ret(c);  // 00016B4F ret
loc_00016B50:
    c.eax = R32(c.esp + 0x4u);  // 00016B50 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016B54 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 00016B5C movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016B60 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016B65 movss [eax+0x08], xmm0
    return Ret(c);  // 00016B6A ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00016AA0) { decomp::ScrVehNode_GetOrigin(ctx); }
DECOMP_FUNC(00016B20) { decomp::ScrVehNode_GetAngles(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: vehicle physics, paths, nodes, treads, heat and movers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// PhysVehicle_WriteWheelBoneMatrices (002257F0): copies the matrices of the 8 wheels (+0x220, 64 bytes each) into the model's bone matrices for each wheel that has a bone (+0 .. +0x1C)
void PhysVehicle_WriteWheelBoneMatrices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(c.eax); ub = 0x0u;
    Push(c, c.esi);  // 002257F3 push esi
    Push(c, c.edi);  // 002257F4 push edi
    if (int32_t(ua) >= int32_t(ub)) {  // 002257F5 jl 0x00225816
        c.ecx = R32(c.eax + 0x440u);  // 002257F7 mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 002257FD mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 00225803 mov edi, [edx+0x20]
        c.esi = c.eax + 0x220u;  // 00225806 lea esi, [eax+0x220]
        c.edi = c.edi + 0x30u;  // 0022580C add edi, 0x30
        c.ecx = 0x10u;  // 0022580F mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 00225814 rep movsd
    }
    c.ecx = R32(c.eax + 0x4u);  // 00225816 mov ecx, [eax+0x04]
    if (int32_t(c.ecx) >= 0) {  // 0022581B jl 0x0022583C
        c.ecx = R32(c.eax + 0x440u);  // 0022581D mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 00225823 mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 00225829 mov edi, [edx+0x20]
        c.esi = c.eax + 0x260u;  // 0022582C lea esi, [eax+0x260]
        c.edi = c.edi + 0x70u;  // 00225832 add edi, 0x70
        c.ecx = 0x10u;  // 00225835 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 0022583A rep movsd
    }
    c.ecx = R32(c.eax + 0x8u);  // 0022583C mov ecx, [eax+0x08]
    if (int32_t(c.ecx) >= 0) {  // 00225841 jl 0x00225865
        c.ecx = R32(c.eax + 0x440u);  // 00225843 mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 00225849 mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 0022584F mov edi, [edx+0x20]
        c.esi = c.eax + 0x2A0u;  // 00225852 lea esi, [eax+0x2A0]
        c.edi = c.edi + 0xB0u;  // 00225858 add edi, 0xB0
        c.ecx = 0x10u;  // 0022585E mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 00225863 rep movsd
    }
    c.ecx = R32(c.eax + 0xCu);  // 00225865 mov ecx, [eax+0x0C]
    if (int32_t(c.ecx) >= 0) {  // 0022586A jl 0x0022588E
        c.ecx = R32(c.eax + 0x440u);  // 0022586C mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 00225872 mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 00225878 mov edi, [edx+0x20]
        c.esi = c.eax + 0x2E0u;  // 0022587B lea esi, [eax+0x2E0]
        c.edi = c.edi + 0xF0u;  // 00225881 add edi, 0xF0
        c.ecx = 0x10u;  // 00225887 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 0022588C rep movsd
    }
    c.ecx = R32(c.eax + 0x10u);  // 0022588E mov ecx, [eax+0x10]
    if (int32_t(c.ecx) >= 0) {  // 00225893 jl 0x002258B7
        c.ecx = R32(c.eax + 0x440u);  // 00225895 mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 0022589B mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 002258A1 mov edi, [edx+0x20]
        c.esi = c.eax + 0x320u;  // 002258A4 lea esi, [eax+0x320]
        c.edi = c.edi + 0x130u;  // 002258AA add edi, 0x130
        c.ecx = 0x10u;  // 002258B0 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 002258B5 rep movsd
    }
    c.ecx = R32(c.eax + 0x14u);  // 002258B7 mov ecx, [eax+0x14]
    if (int32_t(c.ecx) >= 0) {  // 002258BC jl 0x002258E0
        c.ecx = R32(c.eax + 0x440u);  // 002258BE mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 002258C4 mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 002258CA mov edi, [edx+0x20]
        c.esi = c.eax + 0x360u;  // 002258CD lea esi, [eax+0x360]
        c.edi = c.edi + 0x170u;  // 002258D3 add edi, 0x170
        c.ecx = 0x10u;  // 002258D9 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 002258DE rep movsd
    }
    c.ecx = R32(c.eax + 0x18u);  // 002258E0 mov ecx, [eax+0x18]
    if (int32_t(c.ecx) >= 0) {  // 002258E5 jl 0x00225909
        c.ecx = R32(c.eax + 0x440u);  // 002258E7 mov ecx, [eax+0x440]
        c.edx = R32(c.ecx + 0x22Cu);  // 002258ED mov edx, [ecx+0x22C]
        c.edi = R32(c.edx + 0x20u);  // 002258F3 mov edi, [edx+0x20]
        c.esi = c.eax + 0x3A0u;  // 002258F6 lea esi, [eax+0x3A0]
        c.edi = c.edi + 0x1B0u;  // 002258FC add edi, 0x1B0
        c.ecx = 0x10u;  // 00225902 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 00225907 rep movsd
    }
    c.ecx = R32(c.eax + 0x1Cu);  // 00225909 mov ecx, [eax+0x1C]
    if (int32_t(c.ecx) >= 0) {  // 0022590E jl 0x00225932
        c.esi = c.eax + 0x3E0u;  // 00225910 lea esi, [eax+0x3E0]
        c.eax = R32(c.eax + 0x440u);  // 00225916 mov eax, [eax+0x440]
        c.ecx = R32(c.eax + 0x22Cu);  // 0022591C mov ecx, [eax+0x22C]
        c.edi = R32(c.ecx + 0x20u);  // 00225922 mov edi, [ecx+0x20]
        c.edi = c.edi + 0x1F0u;  // 00225925 add edi, 0x1F0
        c.ecx = 0x10u;  // 0022592B mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 00225930 rep movsd
    }
    c.edi = Pop(c);  // 00225932 pop edi
    c.esi = Pop(c);  // 00225933 pop esi
    return Ret(c);  // 00225934 ret
}

// VehiclePhys_GetWheelBounds (00231550): the bounds of a vehicle's wheels from their tag origins (G_DObjGetTagLocalOrigin)
void VehiclePhys_GetWheelBounds(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00231550 push ebp
    c.ebp = c.esp;  // 00231551 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00231553 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00231556 sub esp, 0x24
    c.eax = R32(c.ebp + 0x8u);  // 00231559 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax + 0x248u);  // 0023155C mov ecx, [eax+0x248]
    c.edx = R32(c.ecx + 0x1C0u);  // 00231562 mov edx, [ecx+0x1C0]
    c.eax = R32(c.ebp + 0x18u);  // 00231568 mov eax, [ebp+0x18]
    Push(c, c.ebx);  // 0023156B push ebx
    Push(c, c.esi);  // 0023156C push esi
    Push(c, c.edi);  // 0023156D push edi
    c.edi = R32(c.ebp + 0xCu);  // 0023156E mov edi, [ebp+0x0C]
    W32(c.eax, c.edx);  // 00231571 mov [eax], edx
    c.esi = 0u;  // 00231573 xor esi, esi
loc_00231575:
    c.eax = R32(c.ebp + 0x8u);  // 00231575 mov eax, [ebp+0x08]
    c.ecx = c.esi;  // 00231578 mov ecx, esi
    c.ebx = c.esp + 0x20u;  // 0023157A lea ebx, [esp+0x20]
    CallAt(c, 0x0022D580, 0x00231583);  // 0023157E call 0x0022D580
    c.edx = R32(c.eax);  // 00231583 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EF10u));  // 00231585 movss xmm0, dword ptr [0x0083EF10]
    c.ecx = c.edi;  // 0023158D mov ecx, edi
    W32(c.ecx, c.edx);  // 0023158F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00231591 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00231594 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00231597 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0023159A mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0023159D mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 002315A0 mov [ecx+0x0C], eax
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002315A3 movss [edi+0x08], xmm0
    c.esi = c.esi + 1u;  // 002315A8 inc esi
    c.edi = c.edi + 0x10u;  // 002315A9 add edi, 0x10
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00231575;  // 002315AF jl 0x00231575
    c.eax = R32(c.ebp + 0xCu);  // 002315B1 mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 002315B4 mov ecx, eax
    c.edx = R32(c.ecx);  // 002315B6 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002315B8 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002315BC mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002315BF mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002315C3 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002315C6 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002315C9 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002315CD mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002315D1 movaps xmm0, [esp+0x10]
    c.edx = c.eax;  // 002315D6 mov edx, eax
    c.ecx = R32(c.edx);  // 002315D8 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002315DA mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002315DE mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002315E1 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002315E5 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002315E8 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002315EB mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002315EF mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002315F3 movaps xmm1, [esp+0x20]
    c.eax = c.eax + 0x10u;  // 002315F8 add eax, 0x10
    c.ecx = 0x3u;  // 002315FB mov ecx, 0x03
loc_00231600:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00231600 movaps xmm2, [eax]
    c.eax = c.eax + 0x10u;  // 00231603 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 00231606 dec ecx
    ua = c.ecx;
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 00231607 minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 0023160A maxps xmm1, xmm2
    if (ua != 0) goto loc_00231600;  // 0023160D jnz 0x00231600
    c.eax = R32(c.ebp + 0x10u);  // 0023160F mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0x18u);  // 00231612 mov ecx, [ebp+0x18]
    c.xmm[2] = c.xmm[1];  // 00231615 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00231618 subps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0023161B movaps [eax], xmm2
    LoadSS(c, 2, R32(0x83F09Cu));  // 0023161E movss xmm2, dword ptr [0x0083F09C]
    W32(c.eax + 0x8u, c.xmm[2].u[0]);  // 00231626 movss [eax+0x08], xmm2
    LoadSS(c, 2, R32(c.ecx));  // 0023162B movss xmm2, dword ptr [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EC98u);  // 0023162F mulss xmm2, [0x0083EC98]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 00231637 addss xmm2, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023163B addps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 0023163E movss xmm1, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[2].u[0]);  // 00231646 movss [eax], xmm2
    c.eax = R32(c.ebp + 0x14u);  // 0023164A mov eax, [ebp+0x14]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0023164D shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00231651 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00231654 movaps [eax], xmm1
    LoadSS(c, 0, R32(c.ecx));  // 00231657 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x8u);  // 0023165B addss xmm0, [eax+0x08]
    c.edi = Pop(c);  // 00231660 pop edi
    c.esi = Pop(c);  // 00231661 pop esi
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00231662 movss [eax+0x08], xmm0
    c.ebx = Pop(c);  // 00231667 pop ebx
    c.esp = c.ebp;  // 00231668 mov esp, ebp
    c.ebp = Pop(c);  // 0023166A pop ebp
    return Ret(c);  // 0023166B ret
}

// VehPath_GetLookaheadPos (00247C80): the point a vehicle looks ahead to on its path, the lookahead distance on from its position
void VehPath_GetLookaheadPos(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 00247C80 movsx eax, word ptr [edx]
    c.ecx = R32(c.eax * 4 + 0x95C228u);  // 00247C83 mov ecx, [eax*4+0x95C228]
    c.eax = R32(c.ecx + 0x3Cu);  // 00247C8A mov eax, [ecx+0x3C]
    c.eax = c.eax << 18u;  // 00247C8D shl eax, 0x12
    c.eax = uint32_t(int32_t(c.eax) >> 18u);  // 00247C90 sar eax, 0x12
    if (int32_t(c.eax) < 0) {  // 00247C95 jnl 0x00247CA1
        LoadSS(c, 0, R32(0x83EB98u));  // 00247C97 movss xmm0, dword ptr [0x0083EB98]
        goto loc_00247D17;  // 00247C9F jmp 0x00247D17
    }
    c.eax = R32(c.eax * 4 + 0x95C228u);  // 00247CA1 mov eax, [eax*4+0x95C228]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00247CA8 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00247CAD subss xmm0, [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0x4u);  // 00247CB2 mulss xmm0, [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);  // 00247CB7 addss xmm0, [ecx+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00247CBC movss xmm1, dword ptr [ecx+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edx + 0xCu);  // 00247CC1 mulss xmm0, [edx+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edx + 0x4u);  // 00247CC6 mulss xmm1, [edx+0x04]
    Push(c, c.esi);  // 00247CCB push esi
    Push(c, c.edi);  // 00247CCC push edi
    c.edi = R32(0x94D4D8u);  // 00247CCD mov edi, [0x0094D4D8]
    c.esi = 0u;  // 00247CD3 xor esi, esi
    ua = c.edi;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00247CD7 addss xmm0, xmm1
    if (int32_t(ua) <= 0) goto loc_00247D15;  // 00247CDB jle 0x00247D15
    c.xmm[1] = X86Xmm{};  // 00247CDD xorps xmm1, xmm1
loc_00247CE0:
    c.edx = R32(c.ecx + 0x3Cu);  // 00247CE0 mov edx, [ecx+0x3C]
    c.edx = c.edx << 18u;  // 00247CE3 shl edx, 0x12
    c.edx = uint32_t(int32_t(c.edx) >> 18u);  // 00247CE6 sar edx, 0x12
    c.esi = c.esi + 1u;  // 00247CE9 inc esi
    if (int32_t(c.edx) < 0) goto loc_00247D12;  // 00247CEC jl 0x00247D12
    LoadSS(c, 2, R32(c.ecx + 0x38u));  // 00247CEE movss xmm2, dword ptr [ecx+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00247CF6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00247D12;  // 00247CFA jnp 0x00247D12
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_00247D15;  // 00247CFF jnbe 0x00247D15
    ua = c.esi; ub = c.edi;
    c.ecx = R32(c.edx * 4 + 0x95C228u);  // 00247D03 mov ecx, [edx*4+0x95C228]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00247D0A subss xmm0, xmm2
    if (int32_t(ua) < int32_t(ub)) goto loc_00247CE0;  // 00247D0E jl 0x00247CE0
    goto loc_00247D15;  // 00247D10 jmp 0x00247D15
loc_00247D12:
    c.xmm[0] = c.xmm[1];  // 00247D12 movaps xmm0, xmm1
loc_00247D15:
    c.edi = Pop(c);  // 00247D15 pop edi
    c.esi = Pop(c);  // 00247D16 pop esi
loc_00247D17:
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 00247D17 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00247D1C mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + 0x14u);  // 00247D20 addss xmm1, [ecx+0x14]
    W32(c.ebx, c.xmm[1].u[0]);  // 00247D25 movss [ebx], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00247D29 movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00247D2E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + 0x18u);  // 00247D32 addss xmm1, [ecx+0x18]
    W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 00247D37 movss [ebx+0x04], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00247D3C movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00247D41 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ecx + 0x1Cu);  // 00247D45 addss xmm1, [ecx+0x1C]
    W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 00247D4A movss [ebx+0x08], xmm1
    return Ret(c);  // 00247D4F ret
}

// VehNode_AllocSlot (00248F70): a free vehicle node slot: a new block of 128 (0x2000 bytes) when the current is full, its strings cleared
void VehNode_AllocSlot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R16(c.esi + 0x2u)); ub = 0x0u;
    Push(c, c.edi);  // 00248F75 push edi
    if (ua != ub) {  // 00248F76 jz 0x00248F80
        if (int16_t(uint32_t(R16(c.esi + 0x4u))) < int16_t(0x80u)) goto loc_00248FE2;  // 00248F7E jl 0x00248FE2
    }
    Push(c, c.ebx);  // 00248F80 push ebx
    Push(c, 0x2000u);  // 00248F81 push 0x2000
    Push(c, 0x10u);  // 00248F86 push 0x10
    CallAt(c, 0x00042C50, 0x00248F8D);  // 00248F88 call 0x00042C50
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2u)))));  // 00248F8D movsx ecx, word ptr [esi+0x02]
    W32(c.esi + c.ecx * 4 + 0x8u, c.eax);  // 00248F91 mov [esi+ecx*4+0x08], eax
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2u)))));  // 00248F95 movsx edx, word ptr [esi+0x02]
    c.ebx = R32(c.esi + c.edx * 4 + 0x8u);  // 00248F99 mov ebx, [esi+edx*4+0x08]
    c.esp = c.esp + 0x8u;  // 00248F9D add esp, 0x08
    c.ecx = 0x10u;  // 00248FA0 mov ecx, 0x10
    c.eax = 0u;  // 00248FA5 xor eax, eax
    c.edi = c.ebx;  // 00248FA7 mov edi, ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 00248FA9 rep stosd
    c.edi = 0x80u;  // 00248FAB mov edi, 0x80
loc_00248FB0:
    if (c.ebx != 0) {  // 00248FB2 jz 0x00248FD1
        Push(c, 0x0u);  // 00248FB4 push 0x00
        c.ecx = c.ebx;  // 00248FB6 mov ecx, ebx
        CallAt(c, 0x0011D5D0, 0x00248FBD);  // 00248FB8 call 0x0011D5D0
        Push(c, 0x0u);  // 00248FBD push 0x00
        c.ecx = c.ebx + 0x4u;  // 00248FBF lea ecx, [ebx+0x04]
        CallAt(c, 0x0011D5D0, 0x00248FC7);  // 00248FC2 call 0x0011D5D0
        Push(c, 0x0u);  // 00248FC7 push 0x00
        c.ecx = c.ebx + 0x10u;  // 00248FC9 lea ecx, [ebx+0x10]
        CallAt(c, 0x0011D5D0, 0x00248FD1);  // 00248FCC call 0x0011D5D0
    }
    c.ebx = c.ebx + 0x40u;  // 00248FD1 add ebx, 0x40
    c.edi = c.edi - 1u;  // 00248FD4 dec edi
    if (c.edi != 0) goto loc_00248FB0;  // 00248FD5 jnz 0x00248FB0
    W16(c.esi + 0x2u, uint16_t(uint32_t(R16(c.esi + 0x2u)) + 1u));  // 00248FD7 inc word ptr [esi+0x02]
    W16(c.esi + 0x4u, uint16_t(0x0u));  // 00248FDB mov word ptr [esi+0x04], 0x00
    c.ebx = Pop(c);  // 00248FE1 pop ebx
loc_00248FE2:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x2u)))));  // 00248FE2 movsx edx, word ptr [esi+0x02]
    c.edi = R32(c.esi + c.edx * 4 + 0x4u);  // 00248FE6 mov edi, [esi+edx*4+0x04]
    c.ecx = 0u;  // 00248FEA xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x4u)));  // 00248FEC mov cx, word ptr [esi+0x04]
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 00248FF0 movsx eax, cx
    c.eax = c.eax << 6u;  // 00248FF3 shl eax, 0x06
    c.eax = c.eax + c.edi;  // 00248FF6 add eax, edi
    c.edi = Pop(c);  // 00248FF8 pop edi
    c.ecx = c.ecx + 1u;  // 00248FF9 inc ecx
    W16(c.esi + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 00248FFA mov word ptr [esi+0x04], cx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi)))));  // 00248FFE movsx ecx, word ptr [esi]
    W32(c.ecx * 4 + 0x95C228u, c.eax);  // 00249001 mov [ecx*4+0x95C228], eax
    W16(c.esi, uint16_t(uint32_t(R16(c.esi)) + 1u));  // 00249008 inc word ptr [esi]
    return Ret(c);  // 0024900B ret
}

// Vehicle_UpdateTurnRateAndWheelAngle (0024BD40): moves a vehicle's turn rate toward the wanted one and sets its wheel angle from it
void Vehicle_UpdateTurnRateAndWheelAngle(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 0024BD40 sub esp, 0x08
    Push(c, c.esi);  // 0024BD43 push esi
    c.esi = R32(c.eax + 0x248u);  // 0024BD44 mov esi, [eax+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x178u)))));  // 0024BD4A movsx ecx, word ptr [esi+0x178]
    c.edx = R32(c.ecx * 4 + 0x950A28u);  // 0024BD51 mov edx, [ecx*4+0x950A28]
    c.eax = R32(c.edx + 0x24u);  // 0024BD58 mov eax, [edx+0x24]
    if (c.eax == 0) {  // 0024BD5D jnz 0x0024BD6F
        c.xmm[0] = X86Xmm{};  // 0024BD5F xorps xmm0, xmm0
        W32(c.esi + 0x2A0u, c.xmm[0].u[0]);  // 0024BD62 movss [esi+0x2A0], xmm0
        c.esi = Pop(c);  // 0024BD6A pop esi
        c.esp = c.esp + 0x8u;  // 0024BD6B add esp, 0x08
        return Ret(c);  // 0024BD6E ret
    }
    c.ecx = R32(c.esi + 0xE4u);  // 0024BD6F mov ecx, [esi+0xE4]
    c.eax = R32(c.esi + 0xF4u);  // 0024BD75 mov eax, [esi+0xF4]
    W32(c.esp + 0x4u, c.ecx);  // 0024BD7B mov [esp+0x04], ecx
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024BD7F fld [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 0024BD83 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0024BD87 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0024BD8B fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0024BD96);  // 0024BD91 call 0x0033ACDA
    FstpF(c, c.esp + 0x8u);  // 0024BD96 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0024BD9A fld [esp+0x08]
    FstpF(c, c.esp + 0x4u);  // 0024BD9E fstp [esp+0x04]
    x87_push(c, double(F(0x83EB60u)));  // 0024BDA2 fld [0x0083EB60]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0024BDA8 movss xmm1, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024BDAE fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024BDB2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024BDB4 fstp st0
    if (da > db) {  // 0024BDB6 jbe 0x0024BDC0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBCCu);  // 0024BDB8 subss xmm1, [0x0083EBCC]
    }
    LoadSS(c, 0, R32(0x83EBD0u));  // 0024BDC0 movss xmm0, dword ptr [0x0083EBD0]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0024BDCB jbe 0x0024BDD5
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EBCCu);  // 0024BDCD addss xmm1, [0x0083EBCC]
    }
    c.xmm[2].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 0024BDD5 cvtsi2ss xmm2, [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EB4Cu);  // 0024BDDB mulss xmm2, [0x0083EB4C]
    LoadSS(c, 0, R32(0x8FEFF4u));  // 0024BDE3 movss xmm0, dword ptr [0x008FEFF4]
    c.edx = R32(c.esi + 0x2A0u);  // 0024BDEB mov edx, [esi+0x2A0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0024BDF1 divss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0024BDF5 mulss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EE2Cu));  // 0024BDF9 movss xmm1, dword ptr [0x0083EE2C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x270u, c.edx);  // 0024BE04 mov [esi+0x270], edx
    if (!(fa > fb)) {  // 0024BE0A jnbe 0x0024BE19
        LoadSS(c, 1, R32(0x83EB3Cu));  // 0024BE0C movss xmm1, dword ptr [0x0083EB3C]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0024BE1C;  // 0024BE17 jbe 0x0024BE1C
    }
    c.xmm[0] = c.xmm[1];  // 0024BE19 movaps xmm0, xmm1
loc_0024BE1C:
    W32(c.esi + 0x2A0u, c.xmm[0].u[0]);  // 0024BE1C movss [esi+0x2A0], xmm0
    LoadSS(c, 1, R32(c.esi + 0x100u));  // 0024BE24 movss xmm1, dword ptr [esi+0x100]
    LoadSS(c, 0, R32(c.esi + 0x104u));  // 0024BE2C movss xmm0, dword ptr [esi+0x104]
    c.xmm[2] = c.xmm[1];  // 0024BE34 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0024BE37 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0024BE3B movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0024BE3E mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0024BE42 addss xmm2, xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0024BE46 movss [esp+0x08], xmm2
    x87_push(c, double(F(c.esp + 0x8u)));  // 0024BE4C fld [esp+0x08]
    CallAt(c, 0x0033ACF4, 0x0024BE55);  // 0024BE50 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 0024BE55 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0024BE59 fld [esp+0x08]
    LoadSS(c, 1, R32(c.esi + 0x1C0u));  // 0024BE5D movss xmm1, dword ptr [esi+0x1C0]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EDACu);  // 0024BE65 mulss xmm1, [0x0083EDAC]
    { uint32_t ea = (uint32_t)(0x8DDAA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024BE6D fmul [0x008DDAA0]
    FstpF(c, c.esp + 0x8u);  // 0024BE73 fstp [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0024BE77 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0024BE7D divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x1C4u));  // 0024BE81 movss xmm1, dword ptr [esi+0x1C4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBCCu);  // 0024BE89 mulss xmm0, [0x0083EBCC]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0024BE91 addss xmm1, xmm0
    W32(c.esi + 0x1C4u, c.xmm[1].u[0]);  // 0024BE95 movss [esi+0x1C4], xmm1
    c.esi = Pop(c);  // 0024BE9D pop esi
    c.esp = c.esp + 0x8u;  // 0024BE9E add esp, 0x08
    return Ret(c);  // 0024BEA1 ret
}

// Vehicle_UpdateTreadScroll (00253ED0): scrolls a tank's treads by its forward speed
void Vehicle_UpdateTreadScroll(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x14u;  // 00253ED0 sub esp, 0x14
    Push(c, c.ebx);  // 00253ED3 push ebx
    Push(c, c.ebp);  // 00253ED4 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 00253ED5 mov ebp, [esp+0x20]
    c.ebx = R32(c.ebp + 0x248u);  // 00253ED9 mov ebx, [ebp+0x248]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x178u)))));  // 00253EDF movsx eax, word ptr [ebx+0x178]
    c.eax = R32(c.eax * 4 + 0x950A28u);  // 00253EE6 mov eax, [eax*4+0x950A28]
    c.ecx = R32(c.eax + 0x28u);  // 00253EED mov ecx, [eax+0x28]
    ua = c.ecx;
    W32(c.esp + 0xCu, c.eax);  // 00253EF2 mov [esp+0x0C], eax
    if (ua == 0) {  // 00253EF6 jnz 0x00253F08
        W32(c.ebp + 0xA0u, 0x0u);  // 00253EF8 mov dword ptr [ebp+0xA0], 0x00
        c.ebp = Pop(c);  // 00253F02 pop ebp
        c.ebx = Pop(c);  // 00253F03 pop ebx
        c.esp = c.esp + 0x14u;  // 00253F04 add esp, 0x14
        return Ret(c);  // 00253F07 ret
    }
    LoadSS(c, 0, R32(c.ebp + 0x2FCu));  // 00253F08 movss xmm0, dword ptr [ebp+0x2FC]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00253F17 movss [esp+0x08], xmm0
    if (!(fa > fb)) goto loc_00254026;  // 00253F1D jbe 0x00254026
    Push(c, c.esi);  // 00253F23 push esi
    Push(c, c.edi);  // 00253F24 push edi
    c.edi = c.ebx + 0xE0u;  // 00253F25 lea edi, [ebx+0xE0]
    c.esi = c.esp + 0x18u;  // 00253F2B lea esi, [esp+0x18]
    CallAt(c, 0x00013C60, 0x00253F34);  // 00253F2F call 0x00013C60
    LoadSS(c, 2, R32(c.ebx + 0x104u));  // 00253F34 movss xmm2, dword ptr [ebx+0x104]
    LoadSS(c, 1, R32(c.ebx + 0x100u));  // 00253F3C movss xmm1, dword ptr [ebx+0x100]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00253F44 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00253F4A mulss xmm0, xmm0
    c.xmm[3] = c.xmm[2];  // 00253F4E movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00253F51 mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00253F55 addss xmm0, xmm3
    c.xmm[3] = c.xmm[1];  // 00253F59 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 00253F5C mulss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00253F60 addss xmm0, xmm3
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00253F64 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00253F6A mov ecx, [esp+0x28]
    c.xmm[3] = c.xmm[0];  // 00253F6E movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83EB24u);  // 00253F71 mulss xmm3, [0x0083EB24]
    LoadSS(c, 0, R32(0x83EAF4u));  // 00253F79 movss xmm0, dword ptr [0x0083EAF4]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 00253F81 sar ecx, 0x01
    c.edx = 0x5F3759DFu;  // 00253F83 mov edx, 0x5F3759DF
    c.edx = c.edx - c.ecx;  // 00253F88 sub edx, ecx
    W32(c.esp + 0x28u, c.edx);  // 00253F8A mov [esp+0x28], edx
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 00253F8E movss xmm4, dword ptr [esp+0x28]
    c.xmm[5] = c.xmm[4];  // 00253F94 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 00253F97 mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 00253F9B mulss xmm5, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00253F9F subss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00253FA3 mulss xmm0, xmm4
    c.xmm[3] = c.xmm[0];  // 00253FA7 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 00253FAA mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00253FAE movss xmm1, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00253FB4 mulss xmm0, xmm2
    LoadSS(c, 2, R32(0x954FD0u));  // 00253FB8 movss xmm2, dword ptr [0x00954FD0]
    fa = c.xmm[2].f[0]; fb = F(0x83EAFCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00253FC7 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00253FCB movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00253FD1 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00253FD5 addss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00253FD9 mulss xmm1, [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x2Cu)));  // 00253FDF cvtsi2ss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83F044u);  // 00253FE5 divss xmm1, [0x0083F044]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00253FED mulss xmm0, [0x0083EB4C]
    c.edi = Pop(c);  // 00253FF5 pop edi
    c.esi = Pop(c);  // 00253FF6 pop esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00253FF7 mulss xmm0, xmm1
    if (fa > fb) {  // 00253FFB jbe 0x00254003
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00253FFD mulss xmm0, xmm2
        goto loc_0025400C;  // 00254001 jmp 0x0025400C
    }
    c.eax = R32(c.esp + 0xCu);  // 00254003 mov eax, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x40u);  // 00254007 mulss xmm0, [eax+0x40]
loc_0025400C:
    c.eax = R32(c.ebp + 0xA0u);  // 0025400C mov eax, [ebp+0xA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00254012 mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025401A cvttss2si ecx, xmm0
    c.eax = c.eax + c.ecx;  // 0025401E add eax, ecx
    W32(c.ebp + 0xA0u, c.eax);  // 00254020 mov [ebp+0xA0], eax
loc_00254026:
    LoadSS(c, 0, R32(c.ebx + 0x114u));  // 00254026 movss xmm0, dword ptr [ebx+0x114]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00254035 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00254039 jnp 0x00254055
        c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0xA0u)));  // 0025403B cvtsi2ss xmm0, [ebp+0xA0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x114u);  // 00254043 addss xmm0, [ebx+0x114]
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025404B cvttss2si edx, xmm0
        W32(c.ebp + 0xA0u, c.edx);  // 0025404F mov [ebp+0xA0], edx
    }
    c.ebp = Pop(c);  // 00254055 pop ebp
    c.ebx = Pop(c);  // 00254056 pop ebx
    c.esp = c.esp + 0x14u;  // 00254057 add esp, 0x14
    return Ret(c);  // 0025405A ret
}

// Vehicle_CheckPlayerClip (0025D050): for each client's linked entity: when it clips the vehicle (SV_ClipToEntity), its saved state (0x9883B0, 0x988470) copied over the vehicle's
void Vehicle_CheckPlayerClip(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025D050 push ebp
    c.ebp = c.esp;  // 0025D051 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025D053 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0025D056 sub esp, 0x28
    c.eax = R32(c.ebx + 0x248u);  // 0025D059 mov eax, [ebx+0x248]
    Push(c, c.esi);  // 0025D05F push esi
    Push(c, c.edi);  // 0025D060 push edi
    W32(c.esp + 0xCu, c.eax);  // 0025D061 mov [esp+0x0C], eax
    c.eax = R32(c.ebx + 0xDCu);  // 0025D065 mov eax, [ebx+0xDC]
    c.edi = 0u;  // 0025D06B xor edi, edi
    if (c.eax == c.edi) goto loc_0025D1D4;  // 0025D06F jz 0x0025D1D4
    ua = uint32_t(R16(0x986000u)); ub = (c.edi & 0xFFFF);
    W32(c.esp + 0x8u, c.edi);  // 0025D07C mov [esp+0x08], edi
    if (ua <= ub) goto loc_0025D1D4;  // 0025D080 jbe 0x0025D1D4
    goto loc_0025D090;  // 0025D086 jmp 0x0025D090
loc_0025D090:
    c.ecx = R32(0x95F694u);  // 0025D090 mov ecx, [0x0095F694]
    c.edx = R32(c.edi + c.ecx * 1 + 0x170u);  // 0025D096 mov edx, [edi+ecx*1+0x170]
    if (c.edx == 0) goto loc_0025D181;  // 0025D09F jz 0x0025D181
    if (c.edx == R32(c.ebx + 0x224u)) goto loc_0025D181;  // 0025D0AB jz 0x0025D181
    c.eax = c.edx;  // 0025D0B1 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0025D0B3 and eax, 0xFFF
    c.ecx = 0u;  // 0025D0B8 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025D0D6;  // 0025D0BF jnl 0x0025D0D6
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0025D0C1 mov esi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0025D0C8 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0025D0D6;  // 0025D0CD jnz 0x0025D0D6
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0025D0CF mov ecx, [eax*8+0x97A968]
loc_0025D0D6:
    if (uint32_t(R8(c.ecx + 0x297u)) != 0x2u) goto loc_0025D181;  // 0025D0DD jnz 0x0025D181
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 0025D0E3 movss xmm0, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x988390u);  // 0025D0EB addss xmm0, [0x00988390]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025D0F3 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x144u));  // 0025D0F9 movss xmm0, dword ptr [ecx+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x988394u);  // 0025D101 addss xmm0, [0x00988394]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025D109 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x148u));  // 0025D10F movss xmm0, dword ptr [ecx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x988398u);  // 0025D117 addss xmm0, [0x00988398]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025D11F movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 0025D125 movss xmm0, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x985360u);  // 0025D12D addss xmm0, [0x00985360]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025D135 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x144u));  // 0025D13B movss xmm0, dword ptr [ecx+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x985364u);  // 0025D143 addss xmm0, [0x00985364]
    Push(c, 0x1u);  // 0025D14B push 0x01
    c.edx = c.esp + 0x14u;  // 0025D14D lea edx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025D151 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x148u));  // 0025D157 movss xmm0, dword ptr [ecx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x985368u);  // 0025D15F addss xmm0, [0x00985368]
    Push(c, c.edx);  // 0025D167 push edx
    c.eax = c.esp + 0x28u;  // 0025D168 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0025D16C push eax
    c.esi = c.ebx;  // 0025D16D mov esi, ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025D16F movss [esp+0x24], xmm0
    CallAt(c, 0x002E8270, 0x0025D17A);  // 0025D175 call 0x002E8270
    c.esp = c.esp + 0xCu;  // 0025D17A add esp, 0x0C
    if (c.eax != 0) goto loc_0025D1A5;  // 0025D17F jnz 0x0025D1A5
loc_0025D181:
    c.eax = R32(c.esp + 0x8u);  // 0025D181 mov eax, [esp+0x08]
    c.ecx = uint32_t(R16(0x986000u));  // 0025D185 movzx ecx, word ptr [0x00986000]
    c.eax = c.eax + 1u;  // 0025D18C inc eax
    c.edi = c.edi + 0x340u;  // 0025D18D add edi, 0x340
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x8u, c.eax);  // 0025D195 mov [esp+0x08], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0025D090;  // 0025D199 jl 0x0025D090
    c.edi = Pop(c);  // 0025D19F pop edi
    c.esi = Pop(c);  // 0025D1A0 pop esi
    c.esp = c.ebp;  // 0025D1A1 mov esp, ebp
    c.ebp = Pop(c);  // 0025D1A3 pop ebp
    return Ret(c);  // 0025D1A4 ret
loc_0025D1A5:
    c.eax = R32(c.esp + 0xCu);  // 0025D1A5 mov eax, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 0025D1A9 xorps xmm0, xmm0
    c.ecx = 0x2Eu;  // 0025D1AC mov ecx, 0x2E
    c.esi = 0x9883B0u;  // 0025D1B1 mov esi, 0x9883B0
    c.edi = c.eax;  // 0025D1B6 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 0025D1B8 rep movsd
    c.edi = c.eax + 0xC0u;  // 0025D1BA lea edi, [eax+0xC0]
    c.ecx = 0x2Cu;  // 0025D1C0 mov ecx, 0x2C
    c.esi = 0x988470u;  // 0025D1C5 mov esi, 0x988470
    x86_rep_movs(c, kernel::g_base, 4);  // 0025D1CA rep movsd
    W32(c.ebx + 0x2FCu, c.xmm[0].u[0]);  // 0025D1CC movss [ebx+0x2FC], xmm0
loc_0025D1D4:
    c.edi = Pop(c);  // 0025D1D4 pop edi
    c.esi = Pop(c);  // 0025D1D5 pop esi
    c.esp = c.ebp;  // 0025D1D6 mov esp, ebp
    c.ebp = Pop(c);  // 0025D1D8 pop ebp
    return Ret(c);  // 0025D1D9 ret
}

// Vehicle_UpdateOverheat (00266B30): a vehicle's gun heat: cools or overheats it, playing the sound and notifying
void Vehicle_UpdateOverheat(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00266B30 push ebx
    Push(c, c.ebp);  // 00266B31 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00266B32 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00266B36 push esi
    Push(c, c.edi);  // 00266B37 push edi
    c.edi = R32(c.ebp + 0x248u);  // 00266B38 mov edi, [ebp+0x248]
    c.eax = R32(c.edi + 0x1A4u);  // 00266B3E mov eax, [edi+0x1A4]
    if (c.eax != 0) {  // 00266B46 jz 0x00266B53
        c.ecx = R32(0x95F4D8u);  // 00266B48 mov ecx, [0x0095F4D8]
        c.ebx = R32(c.ecx + c.eax * 4);  // 00266B4E mov ebx, [ecx+eax*4]
        goto loc_00266B5F;  // 00266B51 jmp 0x00266B5F
    }
    c.edx = uint32_t(R8(c.ebp + 0x3u));  // 00266B53 movzx edx, byte ptr [ebp+0x03]
    c.eax = R32(0x95F4D8u);  // 00266B57 mov eax, [0x0095F4D8]
    c.ebx = R32(c.eax + c.edx * 4);  // 00266B5C mov ebx, [eax+edx*4]
loc_00266B5F:
    LoadSS(c, 0, R32(c.edi + 0x198u));  // 00266B5F movss xmm0, dword ptr [edi+0x198]
    if (c.xmm[0].f[0] >= F(0x83EB20u)) {  // 00266B6E jb 0x00266BB7
        W8(c.edi + 0x19Cu, uint8_t(0x1u));  // 00266B70 mov byte ptr [edi+0x19C], 0x01
        c.ecx = R32(c.ebx + 0x8u);  // 00266B77 mov ecx, [ebx+0x08]
        Push(c, 0x2Au);  // 00266B7A push 0x2A
        Push(c, c.ecx);  // 00266B7C push ecx
        c.eax = c.ebp;  // 00266B7D mov eax, ebp
        CallAt(c, 0x002A62D0, 0x00266B84);  // 00266B7F call 0x002A62D0
        c.edx = R32(0x97A888u);  // 00266B84 mov edx, [0x0097A888]
        c.esp = c.esp + 0x8u;  // 00266B8A add esp, 0x08
        Push(c, c.edx);  // 00266B8D push edx
        c.esi = c.ebp;  // 00266B8E mov esi, ebp
        CallAt(c, 0x002B75C0, 0x00266B95);  // 00266B90 call 0x002B75C0
        c.eax = R32(c.edi + 0x1A0u);  // 00266B95 mov eax, [edi+0x1A0]
        if (c.eax == 0) goto loc_00266BF9;  // 00266B9D jz 0x00266BF9
        Push(c, 0x43480000u);  // 00266B9F push 0x43480000
        Push(c, 0x83B284u);  // 00266BA4 push 0x83B284
        Push(c, c.eax);  // 00266BA9 push eax
        c.eax = R32(0x95F5B4u);  // 00266BAA mov eax, [0x0095F5B4]
        Push(c, c.eax);  // 00266BAF push eax
        CallAt(c, 0x00296B80, 0x00266BB5);  // 00266BB0 call 0x00296B80
        goto loc_00266BF9;  // 00266BB5 jmp 0x00266BF9
    }
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x19Cu)));  // 00266BB7 mov al, byte ptr [edi+0x19C]
    if ((c.eax & 0xFF) == 0) goto loc_00266BF9;  // 00266BBF jz 0x00266BF9
    LoadSS(c, 0, R32(0x83EB24u));  // 00266BC1 movss xmm0, dword ptr [0x0083EB24]
    if (!(c.xmm[0].f[0] >= F(c.edi + 0x198u))) goto loc_00266BF9;  // 00266BD0 jb 0x00266BF9
    c.eax = R32(c.edi + 0x1A0u);  // 00266BD2 mov eax, [edi+0x1A0]
    ua = c.eax;
    W8(c.edi + 0x19Cu, uint8_t(0x0u));  // 00266BDA mov byte ptr [edi+0x19C], 0x00
    if (ua == 0) goto loc_00266BF9;  // 00266BE1 jz 0x00266BF9
    c.esi = R32(0x95F5B4u);  // 00266BE3 mov esi, [0x0095F5B4]
    Push(c, c.eax);  // 00266BE9 push eax
    CallAt(c, 0x0029B620, 0x00266BEF);  // 00266BEA call 0x0029B620
    W32(c.edi + 0x1A0u, 0x0u);  // 00266BEF mov dword ptr [edi+0x1A0], 0x00
loc_00266BF9:
    LoadSS(c, 1, R32(c.edi + 0x198u));  // 00266BF9 movss xmm1, dword ptr [edi+0x198]
    c.xmm[0] = X86Xmm{};  // 00266C01 xorps xmm0, xmm0
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00266C07 jbe 0x00266C2D
        c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 00266C09 cvtsi2ss xmm0, [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x850u);  // 00266C0F mulss xmm0, [ebx+0x850]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00266C17 mulss xmm0, [0x0083EB4C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00266C1F subss xmm1, xmm0
        W32(c.edi + 0x198u, c.xmm[1].u[0]);  // 00266C23 movss [edi+0x198], xmm1
        goto loc_00266C35;  // 00266C2B jmp 0x00266C35
    }
    W32(c.edi + 0x198u, c.xmm[0].u[0]);  // 00266C2D movss [edi+0x198], xmm0
loc_00266C35:
    LoadSS(c, 0, R32(c.edi + 0x198u));  // 00266C35 movss xmm0, dword ptr [edi+0x198]
    if (c.xmm[0].f[0] > F(0x83EC24u)) {  // 00266C44 jbe 0x00266C9E
        c.eax = R32(c.edi + 0x1A0u);  // 00266C46 mov eax, [edi+0x1A0]
        if (c.eax == 0) {  // 00266C4E jnz 0x00266C66
            c.ecx = R32(c.ebx + 0x8u);  // 00266C50 mov ecx, [ebx+0x08]
            Push(c, 0x29u);  // 00266C53 push 0x29
            Push(c, c.ecx);  // 00266C55 push ecx
            c.eax = c.ebp;  // 00266C56 mov eax, ebp
            CallAt(c, 0x002A62D0, 0x00266C5D);  // 00266C58 call 0x002A62D0
            c.esp = c.esp + 0x8u;  // 00266C5D add esp, 0x08
            W32(c.edi + 0x1A0u, c.eax);  // 00266C60 mov [edi+0x1A0], eax
        }
        x87_push(c, double(F(c.edi + 0x198u)));  // 00266C66 fld [edi+0x198]
        c.edx = R32(c.edi + 0x1A0u);  // 00266C6C mov edx, [edi+0x1A0]
        { uint32_t ea = (uint32_t)(0x83EE68u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00266C72 fsub [0x0083EE68]
        c.eax = R32(0x95F5B4u);  // 00266C78 mov eax, [0x0095F5B4]
        Push(c, c.ecx);  // 00266C7D push ecx
        { uint32_t ea = (uint32_t)(0x83F1D8u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00266C7E fmul [0x0083F1D8]
        { uint32_t ea = (uint32_t)(0x8FEFECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00266C84 fmul [0x008FEFEC]
        FstpF(c, c.esp);  // 00266C8A fstp [esp]
        Push(c, 0x83B284u);  // 00266C8D push 0x83B284
        Push(c, c.edx);  // 00266C92 push edx
        Push(c, c.eax);  // 00266C93 push eax
        CallAt(c, 0x00296B80, 0x00266C99);  // 00266C94 call 0x00296B80
        c.edi = Pop(c);  // 00266C99 pop edi
        c.esi = Pop(c);  // 00266C9A pop esi
        c.ebp = Pop(c);  // 00266C9B pop ebp
        c.ebx = Pop(c);  // 00266C9C pop ebx
        return Ret(c);  // 00266C9D ret
    }
    c.eax = R32(c.edi + 0x1A0u);  // 00266C9E mov eax, [edi+0x1A0]
    if (c.eax != 0) {  // 00266CA6 jz 0x00266CBE
        c.esi = R32(0x95F5B4u);  // 00266CA8 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00266CAE push eax
        CallAt(c, 0x0029B620, 0x00266CB4);  // 00266CAF call 0x0029B620
        W32(c.edi + 0x1A0u, 0x0u);  // 00266CB4 mov dword ptr [edi+0x1A0], 0x00
    }
    c.edi = Pop(c);  // 00266CBE pop edi
    c.esi = Pop(c);  // 00266CBF pop esi
    c.ebp = Pop(c);  // 00266CC0 pop ebp
    c.ebx = Pop(c);  // 00266CC1 pop ebx
    return Ret(c);  // 00266CC2 ret
}

// Mover_UnstickPlayer (0026A130): a player stuck in a mover: pushed out, moved to a free spot or killed (G_Damage)
void Mover_UnstickPlayer(X86Context& c) {
    Push(c, c.ebp);  // 0026A130 push ebp
    c.ebp = c.esp;  // 0026A131 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026A133 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0026A136 sub esp, 0x24
    Push(c, c.ebx);  // 0026A139 push ebx
    Push(c, c.esi);  // 0026A13A push esi
    c.esi = c.eax;  // 0026A13B mov esi, eax
    c.eax = R32(0x95F534u);  // 0026A13D mov eax, [0x0095F534]
    c.ebx = R32(c.eax + 0x4u);  // 0026A142 mov ebx, [eax+0x04]
    Push(c, c.edi);  // 0026A145 push edi
    c.edi = R32(c.esi + 0x248u);  // 0026A146 mov edi, [esi+0x248]
    c.eax = c.ebx + 0x140u;  // 0026A14C lea eax, [ebx+0x140]
    W32(c.esp + 0xCu, c.eax);  // 0026A152 mov [esp+0x0C], eax
    Push(c, c.eax);  // 0026A156 push eax
    c.eax = c.ebx;  // 0026A157 mov eax, ebx
    c.edi = c.edi + 0xC0u;  // 0026A159 add edi, 0xC0
    CallAt(c, 0x00262BE0, 0x0026A164);  // 0026A15F call 0x00262BE0
    c.esp = c.esp + 0x4u;  // 0026A164 add esp, 0x04
    if (c.eax != c.esi) goto loc_0026A228;  // 0026A169 jnz 0x0026A228
    LoadSS(c, 0, R32(c.edi));  // 0026A16F movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988470u);  // 0026A173 subss xmm0, [0x00988470]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026A17B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0026A181 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988474u);  // 0026A186 subss xmm0, [0x00988474]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026A18E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0026A194 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988478u);  // 0026A199 subss xmm0, [0x00988478]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0026A1A1 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 0026A1A7 movss xmm0, dword ptr [edi+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988490u);  // 0026A1AC subss xmm0, [0x00988490]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026A1B4 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0026A1BA movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988494u);  // 0026A1BF subss xmm0, [0x00988494]
    c.ecx = c.esp + 0x10u;  // 0026A1C7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0026A1CB push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026A1CC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edi + 0x28u));  // 0026A1D2 movss xmm0, dword ptr [edi+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x988498u);  // 0026A1D7 subss xmm0, [0x00988498]
    Push(c, c.esi);  // 0026A1DF push esi
    Push(c, c.ebx);  // 0026A1E0 push ebx
    c.eax = c.esp + 0x2Cu;  // 0026A1E1 lea eax, [esp+0x2C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026A1E5 movss [esp+0x24], xmm0
    CallAt(c, 0x00267020, 0x0026A1F0);  // 0026A1EB call 0x00267020
    c.esp = c.esp + 0xCu;  // 0026A1F0 add esp, 0x0C
    if (c.eax != 0) goto loc_0026A228;  // 0026A1F5 jnz 0x0026A228
    CallAt(c, 0x00261DF0, 0x0026A1FC);  // 0026A1F7 call 0x00261DF0
    if (c.eax != 0) goto loc_0026A228;  // 0026A1FE jnz 0x0026A228
    c.edx = R32(c.ebx + 0x350u);  // 0026A200 mov edx, [ebx+0x350]
    Push(c, 0xFFFFFFFFu);  // 0026A206 push 0xFFFFFFFF
    Push(c, c.eax);  // 0026A208 push eax
    c.eax = R32(c.esp + 0x14u);  // 0026A209 mov eax, [esp+0x14]
    Push(c, 0x11u);  // 0026A20D push 0x11
    Push(c, 0xA0u);  // 0026A20F push 0xA0
    c.edx = c.edx + 0x32u;  // 0026A214 add edx, 0x32
    Push(c, c.edx);  // 0026A217 push edx
    Push(c, 0x82EEC0u);  // 0026A218 push 0x82EEC0
    Push(c, c.esi);  // 0026A21D push esi
    Push(c, c.esi);  // 0026A21E push esi
    Push(c, c.ebx);  // 0026A21F push ebx
    CallAt(c, 0x00250340, 0x0026A225);  // 0026A220 call 0x00250340
    c.esp = c.esp + 0x24u;  // 0026A225 add esp, 0x24
loc_0026A228:
    c.edi = Pop(c);  // 0026A228 pop edi
    c.esi = Pop(c);  // 0026A229 pop esi
    c.ebx = Pop(c);  // 0026A22A pop ebx
    c.esp = c.ebp;  // 0026A22B mov esp, ebp
    c.ebp = Pop(c);  // 0026A22D pop ebp
    return Ret(c);  // 0026A22E ret
}
}  // namespace decomp

DECOMP_FUNC(002257F0) { decomp::PhysVehicle_WriteWheelBoneMatrices(ctx); }
DECOMP_FUNC(00231550) { decomp::VehiclePhys_GetWheelBounds(ctx); }
DECOMP_FUNC(00247C80) { decomp::VehPath_GetLookaheadPos(ctx); }
DECOMP_FUNC(00248F70) { decomp::VehNode_AllocSlot(ctx); }
DECOMP_FUNC(0024BD40) { decomp::Vehicle_UpdateTurnRateAndWheelAngle(ctx); }
DECOMP_FUNC(00253ED0) { decomp::Vehicle_UpdateTreadScroll(ctx); }
DECOMP_FUNC(0025D050) { decomp::Vehicle_CheckPlayerClip(ctx); }
DECOMP_FUNC(00266B30) { decomp::Vehicle_UpdateOverheat(ctx); }
DECOMP_FUNC(0026A130) { decomp::Mover_UnstickPlayer(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: turret use and aim, trigger touches and damage triggers, vehicle driving and weapon fire.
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

// Turret_UpdateAimState (0024FB10): a turret's aim state: whether it is on target, notifying when it changes
void Turret_UpdateAimState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 0024FB10 push ecx
    ua = c.eax;
    Push(c, c.ebx);  // 0024FB13 push ebx
    Push(c, c.ebp);  // 0024FB14 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0024FB15 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0024FB19 push esi
    c.esi = c.ecx;  // 0024FB1A mov esi, ecx
    c.ebx = R32(c.esi + 0x24Cu);  // 0024FB1C mov ebx, [esi+0x24C]
    Push(c, c.edi);  // 0024FB22 push edi
    if (ua == 0) goto loc_0024FC7C;  // 0024FB23 jz 0x0024FC7C
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 0024FB29 movzx eax, byte ptr [ebx+0x01]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0024FB2D sub eax, 0x00
    if (ua != ub) {  // 0024FB30 jz 0x0024FB40
        ua = c.eax; ub = 0x2u;
        c.eax = c.eax - 0x2u;  // 0024FB32 sub eax, 0x02
        if (ua == ub) goto loc_0024FBE0;  // 0024FB35 jz 0x0024FBE0
        goto loc_0024FC99;  // 0024FB3B jmp 0x0024FC99
    }
    c.eax = R32(c.ebx + 0x1Cu);  // 0024FB40 mov eax, [ebx+0x1C]
    c.ecx = R32(0x98540Cu);  // 0024FB43 mov ecx, [0x0098540C]
    c.eax = c.eax + 0xFAu;  // 0024FB49 add eax, 0xFA
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0024FB50 jnl 0x0024FBC3
        c.ecx = R32(c.ebp);  // 0024FB52 mov ecx, [ebp]
        LoadSS(c, 0, R32(c.esi + 0x98u));  // 0024FB55 movss xmm0, dword ptr [esi+0x98]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x90u);  // 0024FB5D addss xmm0, [esi+0x90]
        Push(c, c.ecx);  // 0024FB65 push ecx
        Push(c, c.ecx);  // 0024FB66 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0024FB67 movss [esp], xmm0
        CallAt(c, 0x002974A0, 0x0024FB71);  // 0024FB6C call 0x002974A0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024FB71 movss [esp+0x18], xmm0
        x87_push(c, double(F(c.esp + 0x18u)));  // 0024FB77 fld [esp+0x18]
        c.esp = c.esp + 0x8u;  // 0024FB7B add esp, 0x08
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0024FB7E fabs
        x87_push(c, double(F(0x83ECE8u)));  // 0024FB80 fld [0x0083ECE8]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0024FB86 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024FB88 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024FB8A fstp st0
        if (da >= db) goto loc_0024FC99;  // 0024FB8C jnb 0x0024FC99
        c.edx = R32(c.ebp + 0x4u);  // 0024FB92 mov edx, [ebp+0x04]
        c.eax = R32(c.esi + 0x94u);  // 0024FB95 mov eax, [esi+0x94]
        Push(c, c.edx);  // 0024FB9B push edx
        Push(c, c.eax);  // 0024FB9C push eax
        CallAt(c, 0x002974A0, 0x0024FBA2);  // 0024FB9D call 0x002974A0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024FBA2 movss [esp+0x18], xmm0
        x87_push(c, double(F(c.esp + 0x18u)));  // 0024FBA8 fld [esp+0x18]
        c.esp = c.esp + 0x8u;  // 0024FBAC add esp, 0x08
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0024FBAF fabs
        x87_push(c, double(F(0x83ECE8u)));  // 0024FBB1 fld [0x0083ECE8]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0024FBB7 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024FBB9 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024FBBB fstp st0
        if (da >= db) goto loc_0024FC99;  // 0024FBBD jnb 0x0024FC99
    }
    c.edi = R32(c.esi + 0x24Cu);  // 0024FBC3 mov edi, [esi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0024FBC9 mov al, byte ptr [edi+0x01]
    if ((c.eax & 0xFF) == 0) {  // 0024FBCE jnz 0x0024FBDC
        c.ecx = R32(0x97A860u);  // 0024FBD0 mov ecx, [0x0097A860]
        Push(c, c.ecx);  // 0024FBD6 push ecx
        CallAt(c, 0x002B75C0, 0x0024FBDC);  // 0024FBD7 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t(0x2u));  // 0024FBDC mov byte ptr [edi+0x01], 0x02
loc_0024FBE0:
    c.ecx = R32(c.ebp);  // 0024FBE0 mov ecx, [ebp]
    c.edx = uint32_t(R8(c.esi + 0x3u));  // 0024FBE3 movzx edx, byte ptr [esi+0x03]
    c.eax = R32(0x95F4D8u);  // 0024FBE7 mov eax, [0x0095F4D8]
    LoadSS(c, 0, R32(c.esi + 0x98u));  // 0024FBEC movss xmm0, dword ptr [esi+0x98]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x90u);  // 0024FBF4 addss xmm0, [esi+0x90]
    c.edi = R32(c.eax + c.edx * 4);  // 0024FBFC mov edi, [eax+edx*4]
    Push(c, c.ecx);  // 0024FBFF push ecx
    Push(c, c.ecx);  // 0024FC00 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0024FC01 movss [esp], xmm0
    CallAt(c, 0x002974A0, 0x0024FC0B);  // 0024FC06 call 0x002974A0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024FC0B movss [esp+0x18], xmm0
    x87_push(c, double(F(c.esp + 0x18u)));  // 0024FC11 fld [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0024FC15 add esp, 0x08
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0024FC18 fabs
    x87_push(c, double(F(c.edi + 0x828u)));  // 0024FC1A fld [edi+0x828]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024FC20 fmul [0x0083ECA0]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024FC26 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024FC28 fstp st0
    if (!(da > db)) goto loc_0024FC99;  // 0024FC2A jbe 0x0024FC99
    c.edx = R32(c.ebp + 0x4u);  // 0024FC2C mov edx, [ebp+0x04]
    c.eax = R32(c.esi + 0x94u);  // 0024FC2F mov eax, [esi+0x94]
    Push(c, c.edx);  // 0024FC35 push edx
    Push(c, c.eax);  // 0024FC36 push eax
    CallAt(c, 0x002974A0, 0x0024FC3C);  // 0024FC37 call 0x002974A0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024FC3C movss [esp+0x18], xmm0
    x87_push(c, double(F(c.esp + 0x18u)));  // 0024FC42 fld [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0024FC46 add esp, 0x08
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0024FC49 fabs
    x87_push(c, double(F(c.edi + 0x82Cu)));  // 0024FC4B fld [edi+0x82C]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024FC51 fmul [0x0083ECA0]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0024FC57 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0024FC59 fstp st0
    if (!(da > db)) goto loc_0024FC99;  // 0024FC5B jbe 0x0024FC99
    c.edi = R32(c.esi + 0x24Cu);  // 0024FC5D mov edi, [esi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0024FC63 mov al, byte ptr [edi+0x01]
    if ((c.eax & 0xFF) == 0) {  // 0024FC68 jnz 0x0024FC76
        c.ecx = R32(0x97A860u);  // 0024FC6A mov ecx, [0x0097A860]
        Push(c, c.ecx);  // 0024FC70 push ecx
        CallAt(c, 0x002B75C0, 0x0024FC76);  // 0024FC71 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t(0x1u));  // 0024FC76 mov byte ptr [edi+0x01], 0x01
    goto loc_0024FC99;  // 0024FC7A jmp 0x0024FC99
loc_0024FC7C:
    c.edi = R32(c.esi + 0x24Cu);  // 0024FC7C mov edi, [esi+0x24C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0024FC82 mov al, byte ptr [edi+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0024FC87 jz 0x0024FC95
        c.edx = R32(0x97A860u);  // 0024FC89 mov edx, [0x0097A860]
        Push(c, c.edx);  // 0024FC8F push edx
        CallAt(c, 0x002B75C0, 0x0024FC95);  // 0024FC90 call 0x002B75C0
    }
    W8(c.edi + 0x1u, uint8_t(0x0u));  // 0024FC95 mov byte ptr [edi+0x01], 0x00
loc_0024FC99:
    W8(c.ebx + 0x2u, uint8_t(uint32_t(R8(c.ebx + 0x2u)) | 0x40u));  // 0024FC99 or byte ptr [ebx+0x02], 0x40
    c.eax = R32(c.esp + 0x18u);  // 0024FC9D mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 0024FCA1 mov ecx, [eax]
    W32(c.ebx + 0x10u, c.ecx);  // 0024FCA3 mov [ebx+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0024FCA6 mov edx, [eax+0x04]
    c.edi = Pop(c);  // 0024FCA9 pop edi
    W32(c.ebx + 0x14u, c.edx);  // 0024FCAA mov [ebx+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 0024FCAD mov eax, [eax+0x08]
    c.esi = Pop(c);  // 0024FCB0 pop esi
    c.ebp = Pop(c);  // 0024FCB1 pop ebp
    W32(c.ebx + 0x18u, c.eax);  // 0024FCB2 mov [ebx+0x18], eax
    c.ebx = Pop(c);  // 0024FCB5 pop ebx
    c.ecx = Pop(c);  // 0024FCB6 pop ecx
    return Ret(c);  // 0024FCB7 ret
}

// turret_use (0025C3D0): a player using a turret: stops using it, or takes it and sets its view angles
void turret_use(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 0025C3D0 sub esp, 0x0C
    Push(c, c.ebx);  // 0025C3D3 push ebx
    Push(c, c.esi);  // 0025C3D4 push esi
    c.esi = R32(c.esp + 0x18u);  // 0025C3D5 mov esi, [esp+0x18]
    c.ebx = R32(c.esi + 0x24Cu);  // 0025C3D9 mov ebx, [esi+0x24C]
    Push(c, c.edi);  // 0025C3DF push edi
    c.edi = R32(c.esp + 0x20u);  // 0025C3E0 mov edi, [esp+0x20]
    ua = c.edi;
    c.edx = 0x6000u;  // 0025C3E6 mov edx, 0x6000
    if (ua == 0) goto loc_0025C40D;  // 0025C3EB jz 0x0025C40D
    c.eax = R32(c.edi + 0x23Cu);  // 0025C3ED mov eax, [edi+0x23C]
    if (c.eax == 0) goto loc_0025C40D;  // 0025C3F5 jz 0x0025C40D
    if ((R32(c.eax + 0xC0u) & c.edx) == 0) goto loc_0025C40D;  // 0025C3FD jz 0x0025C40D
    c.eax = c.esi;  // 0025C3FF mov eax, esi
    CallAt(c, 0x0025B3F0, 0x0025C406);  // 0025C401 call 0x0025B3F0
    c.edi = Pop(c);  // 0025C406 pop edi
    c.esi = Pop(c);  // 0025C407 pop esi
    c.ebx = Pop(c);  // 0025C408 pop ebx
    c.esp = c.esp + 0xCu;  // 0025C409 add esp, 0x0C
    return Ret(c);  // 0025C40C ret
loc_0025C40D:
    c.ecx = 0x1u;  // 0025C40D mov ecx, 0x01
    W8(c.edi + 0x297u, uint8_t((c.ecx & 0xFF)));  // 0025C412 mov byte ptr [edi+0x297], cl
    W8(c.esi + 0x297u, uint8_t((c.ecx & 0xFF)));  // 0025C418 mov byte ptr [esi+0x297], cl
    c.eax = R32(c.edi + 0x224u);  // 0025C41E mov eax, [edi+0x224]
    W32(c.esi + 0x1A0u, c.eax);  // 0025C424 mov [esi+0x1A0], eax
    c.eax = R32(c.edi + 0x23Cu);  // 0025C42A mov eax, [edi+0x23C]
    W32(c.eax + 0x464u, c.ecx);  // 0025C430 mov [eax+0x464], ecx
    c.eax = R32(c.esi + 0x224u);  // 0025C436 mov eax, [esi+0x224]
    Push(c, c.ebp);  // 0025C43C push ebp
    c.ebp = R32(c.edi + 0x23Cu);  // 0025C43D mov ebp, [edi+0x23C]
    W32(c.ebp + 0x468u, c.eax);  // 0025C443 mov [ebp+0x468], eax
    W8(c.ebx + 0x3u, uint8_t(uint32_t(R8(c.ebx + 0x3u)) | 0x8u));  // 0025C449 or byte ptr [ebx+0x03], 0x08
    c.eax = R32(c.edi + 0x140u);  // 0025C44D mov eax, [edi+0x140]
    W32(c.ebx + 0x58u, c.eax);  // 0025C453 mov [ebx+0x58], eax
    c.eax = R32(c.edi + 0x144u);  // 0025C456 mov eax, [edi+0x144]
    W32(c.ebx + 0x5Cu, c.eax);  // 0025C45C mov [ebx+0x5C], eax
    c.eax = R32(c.edi + 0x148u);  // 0025C45F mov eax, [edi+0x148]
    W32(c.ebx + 0x60u, c.eax);  // 0025C465 mov [ebx+0x60], eax
    c.eax = R32(c.edi + 0x23Cu);  // 0025C468 mov eax, [edi+0x23C]
    c.eax = R32(c.eax + 0x2Cu);  // 0025C46E mov eax, [eax+0x2C]
    ua = (c.ecx & 0xFF); ub = (c.eax & 0xFF);
    c.ebp = Pop(c);  // 0025C473 pop ebp
    if ((ua & ub) != 0) {  // 0025C474 jz 0x0025C47C
        W8(c.ebx + 0x51u, uint8_t(0x2u));  // 0025C476 mov byte ptr [ebx+0x51], 0x02
        goto loc_0025C483;  // 0025C47A jmp 0x0025C483
    }
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 0025C47C shr al, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) & (c.ecx & 0xFF));  // 0025C47E and al, cl
    W8(c.ebx + 0x51u, uint8_t((c.eax & 0xFF)));  // 0025C480 mov byte ptr [ebx+0x51], al
loc_0025C483:
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x50u)));  // 0025C483 mov al, byte ptr [ebx+0x50]
    if ((c.eax & 0xFF) == 0x2u) {  // 0025C488 jnz 0x0025C4AE
        c.eax = R32(c.edi + 0x23Cu);  // 0025C48A mov eax, [edi+0x23C]
        W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) | 0x2000u);  // 0025C490 or dword ptr [eax+0xC0], 0x2000
        c.eax = R32(c.edi + 0x23Cu);  // 0025C49A mov eax, [edi+0x23C]
        c.ecx = R32(c.eax + 0xC0u);  // 0025C4A0 mov ecx, [eax+0xC0]
        c.ecx = c.ecx & 0xFFFFBFFFu;  // 0025C4A6 and ecx, 0xFFFFBFFF
        goto loc_0025C4DE;  // 0025C4AC jmp 0x0025C4DE
    }
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.edi + 0x23Cu);  // 0025C4B0 mov eax, [edi+0x23C]
    if (ua == ub) {  // 0025C4B6 jnz 0x0025C4D6
        W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) | 0x4000u);  // 0025C4B8 or dword ptr [eax+0xC0], 0x4000
        c.eax = R32(c.edi + 0x23Cu);  // 0025C4C2 mov eax, [edi+0x23C]
        c.ecx = R32(c.eax + 0xC0u);  // 0025C4C8 mov ecx, [eax+0xC0]
        c.ecx = c.ecx & 0xFFFFDFFFu;  // 0025C4CE and ecx, 0xFFFFDFFF
        goto loc_0025C4DE;  // 0025C4D4 jmp 0x0025C4DE
    }
    c.ecx = R32(c.eax + 0xC0u);  // 0025C4D6 mov ecx, [eax+0xC0]
    c.ecx = c.ecx | c.edx;  // 0025C4DC or ecx, edx
loc_0025C4DE:
    W32(c.eax + 0xC0u, c.ecx);  // 0025C4DE mov [eax+0xC0], ecx
    c.ecx = R32(c.esi + 0x150u);  // 0025C4E4 mov ecx, [esi+0x150]
    W32(c.esi + 0x3A0u, c.ecx);  // 0025C4EA mov [esi+0x3A0], ecx
    c.edx = R32(c.esi + 0x154u);  // 0025C4F0 mov edx, [esi+0x154]
    W32(c.esi + 0x3A4u, c.edx);  // 0025C4F6 mov [esi+0x3A4], edx
    c.eax = R32(c.esi + 0x158u);  // 0025C4FC mov eax, [esi+0x158]
    W32(c.esi + 0x3A8u, c.eax);  // 0025C502 mov [esi+0x3A8], eax
    c.edx = R32(c.edi + 0x23Cu);  // 0025C508 mov edx, [edi+0x23C]
    c.eax = R32(c.edx + 0x9Cu);  // 0025C50E mov eax, [edx+0x9C]
    c.ecx = R32(c.esi + 0x150u);  // 0025C514 mov ecx, [esi+0x150]
    W32(c.esp + 0x1Cu, c.eax);  // 0025C51A mov [esp+0x1C], eax
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C51E fld [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 0025C522 mov [esp+0x20], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0025C526 fsub [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0025C52A fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0025C535);  // 0025C530 call 0x0033ACDA
    FstpF(c, c.esp + 0x1Cu);  // 0025C535 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C539 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 0025C53D fstp [esp+0x1C]
    x87_push(c, double(F(0x83EB60u)));  // 0025C541 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0025C547 movss xmm0, dword ptr [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C54D fld [esp+0x1C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025C551 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025C553 fstp st0
    if (da > db) {  // 0025C555 jbe 0x0025C55F
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0025C557 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0025C55F movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0025C56A jbe 0x0025C574
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0025C56C addss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 2, R32(0x83EC9Cu));  // 0025C574 movss xmm2, dword ptr [0x0083EC9C]
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 0025C57C movss [esi+0x90], xmm0
    LoadSS(c, 1, R32(c.ebx + 0x34u));  // 0025C584 movss xmm1, dword ptr [ebx+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0025C589 divss xmm1, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 0025C590 jnbe 0x0025C5A0
        LoadSS(c, 1, R32(c.ebx + 0x2Cu));  // 0025C592 movss xmm1, dword ptr [ebx+0x2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0025C597 divss xmm1, xmm2
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025C5A8;  // 0025C59E jbe 0x0025C5A8
    }
    W32(c.esi + 0x90u, c.xmm[1].u[0]);  // 0025C5A0 movss [esi+0x90], xmm1
loc_0025C5A8:
    c.edx = R32(c.edi + 0x23Cu);  // 0025C5A8 mov edx, [edi+0x23C]
    c.eax = R32(c.edx + 0xA0u);  // 0025C5AE mov eax, [edx+0xA0]
    c.ecx = R32(c.esi + 0x154u);  // 0025C5B4 mov ecx, [esi+0x154]
    W32(c.esp + 0x1Cu, c.eax);  // 0025C5BA mov [esp+0x1C], eax
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C5BE fld [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 0025C5C2 mov [esp+0x20], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0025C5C6 fsub [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0025C5CA fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0025C5D5);  // 0025C5D0 call 0x0033ACDA
    FstpF(c, c.esp + 0x1Cu);  // 0025C5D5 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C5D9 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 0025C5DD fstp [esp+0x1C]
    x87_push(c, double(F(0x83EB60u)));  // 0025C5E1 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0025C5E7 movss xmm0, dword ptr [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0025C5ED fld [esp+0x1C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0025C5F1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0025C5F3 fstp st0
    if (da > db) {  // 0025C5F5 jbe 0x0025C5FF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0025C5F7 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0025C5FF movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0025C60A jbe 0x0025C614
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0025C60C addss xmm0, [0x0083EBCC]
    }
    W32(c.esi + 0x94u, c.xmm[0].u[0]);  // 0025C614 movss [esi+0x94], xmm0
    if (c.xmm[0].f[0] > F(c.ebx + 0x38u)) {  // 0025C620 jbe 0x0025C62D
        c.ecx = R32(c.ebx + 0x38u);  // 0025C622 mov ecx, [ebx+0x38]
        W32(c.esi + 0x94u, c.ecx);  // 0025C625 mov [esi+0x94], ecx
        goto loc_0025C640;  // 0025C62B jmp 0x0025C640
    }
    LoadSS(c, 1, R32(c.ebx + 0x30u));  // 0025C62D movss xmm1, dword ptr [ebx+0x30]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025C640;  // 0025C635 jbe 0x0025C640
    c.edx = R32(c.ebx + 0x30u);  // 0025C637 mov edx, [ebx+0x30]
    W32(c.esi + 0x94u, c.edx);  // 0025C63A mov [esi+0x94], edx
loc_0025C640:
    LoadSS(c, 0, R32(c.esi + 0x150u));  // 0025C640 movss xmm0, dword ptr [esi+0x150]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x90u);  // 0025C648 addss xmm0, [esi+0x90]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0025C650 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x94u));  // 0025C656 movss xmm0, dword ptr [esi+0x94]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x154u);  // 0025C65E addss xmm0, [esi+0x154]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025C666 movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 0025C66C xorps xmm0, xmm0
    c.eax = c.esp + 0xCu;  // 0025C66F lea eax, [esp+0x0C]
    c.edx = c.edi;  // 0025C673 mov edx, edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025C675 movss [esp+0x14], xmm0
    CallAt(c, 0x0024EBF0, 0x0025C680);  // 0025C67B call 0x0024EBF0
    c.eax = R32(0x97A864u);  // 0025C680 mov eax, [0x0097A864]
    Push(c, c.eax);  // 0025C685 push eax
    CallAt(c, 0x002B75C0, 0x0025C68B);  // 0025C686 call 0x002B75C0
    c.edi = Pop(c);  // 0025C68B pop edi
    c.esi = Pop(c);  // 0025C68C pop esi
    c.ebx = Pop(c);  // 0025C68D pop ebx
    c.esp = c.esp + 0xCu;  // 0025C68E add esp, 0x0C
    return Ret(c);  // 0025C691 ret
}

// G_TouchTriggerList (0025D520): touches each trigger of an entity's area list that its box clips, notifying both and running the touch callbacks
void G_TouchTriggerList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025D520 push ebp
    c.ebp = c.esp;  // 0025D521 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025D523 and esp, 0xFFFFFFF0
    c.eax = 0x1528u;  // 0025D526 mov eax, 0x1528
    CallAt(c, 0x001F0FB0, 0x0025D530);  // 0025D52B call 0x001F0FB0
    Push(c, c.esi);  // 0025D530 push esi
    Push(c, c.edi);  // 0025D531 push edi
    c.esi = c.ecx;  // 0025D532 mov esi, ecx
    c.eax = 0u;  // 0025D534 xor eax, eax
    c.ecx = 0x540u;  // 0025D536 mov ecx, 0x540
    c.edi = c.esp + 0x30u;  // 0025D53B lea edi, [esp+0x30]
    x86_rep_stos(c, kernel::g_base, 4);  // 0025D53F rep stosd
    c.eax = R32(c.ebx + 0x3CCu);  // 0025D541 mov eax, [ebx+0x3CC]
    if (c.eax != 0) goto loc_0025D7BB;  // 0025D549 jnz 0x0025D7BB
    if (c.edx != 0) {  // 0025D551 jz 0x0025D5B5
        LoadSS(c, 0, R32(c.edx + 0x10u));  // 0025D553 movss xmm0, dword ptr [edx+0x10]
        c.eax = R32(c.edx);  // 0025D558 mov eax, [edx]
        ua = c.eax;
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025D55C movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.edx + 0x14u));  // 0025D562 movss xmm0, dword ptr [edx+0x14]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025D567 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.edx + 0x18u));  // 0025D56D movss xmm0, dword ptr [edx+0x18]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025D572 movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.edx + 0x20u));  // 0025D578 movss xmm0, dword ptr [edx+0x20]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025D57D movss [esp+0x10], xmm0
        LoadSS(c, 0, R32(c.edx + 0x24u));  // 0025D583 movss xmm0, dword ptr [edx+0x24]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025D588 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.edx + 0x28u));  // 0025D58E movss xmm0, dword ptr [edx+0x28]
        W32(c.esp + 0x8u, c.eax);  // 0025D593 mov [esp+0x08], eax
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025D597 movss [esp+0x18], xmm0
        if (int32_t(ua) <= 0) goto loc_0025D6B0;  // 0025D59D jle 0x0025D6B0
        c.edx = c.edx + 0x30u;  // 0025D5A3 add edx, 0x30
        c.ecx = c.eax;  // 0025D5A6 mov ecx, eax
        c.esi = c.edx;  // 0025D5A8 mov esi, edx
        c.edi = c.esp + 0x30u;  // 0025D5AA lea edi, [esp+0x30]
        x86_rep_movs(c, kernel::g_base, 4);  // 0025D5AE rep movsd
        goto loc_0025D6B0;  // 0025D5B0 jmp 0x0025D6B0
    }
    LoadSS(c, 0, R32(0x83EC84u));  // 0025D5B5 movss xmm0, dword ptr [0x0083EC84]
    LoadSS(c, 1, R32(c.esi));  // 0025D5BD movss xmm1, dword ptr [esi]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 0025D5C1 movss xmm2, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025D5C6 subss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0025D5CA movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0025D5D0 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025D5D5 subss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0025D5D9 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(0x83F158u));  // 0025D5DF movss xmm1, dword ptr [0x0083F158]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0025D5E7 subss xmm2, xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0025D5EB movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.esi));  // 0025D5F1 movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0025D5F5 addss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0025D5F9 movss [esp+0x10], xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0025D5FF movss xmm2, dword ptr [esi+0x04]
    Push(c, 0x800000u);  // 0025D604 push 0x800000
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0025D609 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0025D60D movss xmm0, dword ptr [esi+0x08]
    c.eax = c.esp + 0x34u;  // 0025D612 lea eax, [esp+0x34]
    Push(c, 0x540u);  // 0025D616 push 0x540
    Push(c, c.eax);  // 0025D61B push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0025D61C addss xmm0, xmm1
    c.eax = c.esp + 0x1Cu;  // 0025D620 lea eax, [esp+0x1C]
    c.ecx = c.esp + 0x2Cu;  // 0025D624 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0025D628 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025D62E movss [esp+0x24], xmm0
    CallAt(c, 0x002CC400, 0x0025D639);  // 0025D634 call 0x002CC400
    LoadSS(c, 0, R32(c.ebx + 0xE0u));  // 0025D639 movss xmm0, dword ptr [ebx+0xE0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 0025D641 addss xmm0, [esi]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0025D645 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xE4u));  // 0025D64B movss xmm0, dword ptr [ebx+0xE4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 0025D653 addss xmm0, [esi+0x04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0025D658 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xE8u));  // 0025D65E movss xmm0, dword ptr [ebx+0xE8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 0025D666 addss xmm0, [esi+0x08]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0025D66B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xF0u));  // 0025D671 movss xmm0, dword ptr [ebx+0xF0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 0025D679 addss xmm0, [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025D67D movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xF4u));  // 0025D683 movss xmm0, dword ptr [ebx+0xF4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 0025D68B addss xmm0, [esi+0x04]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025D690 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xF8u));  // 0025D696 movss xmm0, dword ptr [ebx+0xF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 0025D69E addss xmm0, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0025D6A3 add esp, 0x0C
    W32(c.esp + 0x8u, c.eax);  // 0025D6A6 mov [esp+0x08], eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025D6AA movss [esp+0x18], xmm0
loc_0025D6B0:
    c.ecx = 0u;  // 0025D6B0 xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 0025D6B4 mov [esp+0x0C], ecx
    if (int32_t(ua) <= 0) goto loc_0025D7BB;  // 0025D6B8 jle 0x0025D7BB
    c.edi = c.edi;  // 0025D6BE mov edi, edi
loc_0025D6C0:
    c.ecx = R32(c.esp + c.ecx * 4 + 0x30u);  // 0025D6C0 mov ecx, [esp+ecx*4+0x30]
    c.eax = c.ecx;  // 0025D6C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025D6C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025D7A6;  // 0025D6D0 jnl 0x0025D7A6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025D6D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025D6DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025D7A6;  // 0025D6E2 jnz 0x0025D7A6
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0025D6E8 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0025D7A6;  // 0025D6F1 jz 0x0025D7A6
    if ((R32(c.esi + 0x134u) & 0x800000u) == 0) goto loc_0025D7A6;  // 0025D701 jz 0x0025D7A6
    if (uint32_t(R8(c.esi)) != 0xEu) goto loc_0025D7A6;  // 0025D70A jnz 0x0025D7A6
    c.eax = R32(c.esi + 0xDCu);  // 0025D710 mov eax, [esi+0xDC]
    if (c.eax == 0) goto loc_0025D7A6;  // 0025D718 jz 0x0025D7A6
    c.eax = R32(c.esi + 0x338u);  // 0025D71E mov eax, [esi+0x338]
    if (c.eax == 0) {  // 0025D726 jnz 0x0025D732
        c.eax = R32(c.ebx + 0x338u);  // 0025D728 mov eax, [ebx+0x338]
        if (c.eax == 0) goto loc_0025D7A6;  // 0025D730 jz 0x0025D7A6
    }
    Push(c, 0x1u);  // 0025D732 push 0x01
    c.ecx = c.esp + 0x14u;  // 0025D734 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0025D738 push ecx
    c.edx = c.esp + 0x28u;  // 0025D739 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0025D73D push edx
    CallAt(c, 0x002E8270, 0x0025D743);  // 0025D73E call 0x002E8270
    c.esp = c.esp + 0xCu;  // 0025D743 add esp, 0x0C
    if (c.eax == 0) goto loc_0025D7A6;  // 0025D748 jz 0x0025D7A6
    c.eax = R32(0x97A814u);  // 0025D74A mov eax, [0x0097A814]
    Push(c, c.eax);  // 0025D74F push eax
    c.eax = c.ebx;  // 0025D750 mov eax, ebx
    c.edi = c.esi;  // 0025D752 mov edi, esi
    CallAt(c, 0x0024F570, 0x0025D759);  // 0025D754 call 0x0024F570
    c.ecx = R32(0x97A814u);  // 0025D759 mov ecx, [0x0097A814]
    Push(c, c.ecx);  // 0025D75F push ecx
    c.eax = c.esi;  // 0025D760 mov eax, esi
    c.edi = c.ebx;  // 0025D762 mov edi, ebx
    CallAt(c, 0x0024F570, 0x0025D769);  // 0025D764 call 0x0024F570
    c.eax = R32(c.esi + 0x338u);  // 0025D769 mov eax, [esi+0x338]
    c.esp = c.esp + 0x8u;  // 0025D76F add esp, 0x08
    if (c.eax != 0) {  // 0025D774 jz 0x0025D784
        Push(c, 0x1u);  // 0025D776 push 0x01
        Push(c, c.ebx);  // 0025D778 push ebx
        Push(c, c.esi);  // 0025D779 push esi
        CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x0025D781);  // 0025D77A call [eax*4+0x8DA814]
        c.esp = c.esp + 0xCu;  // 0025D781 add esp, 0x0C
    }
    c.eax = R32(c.ebx + 0x240u);  // 0025D784 mov eax, [ebx+0x240]
    if (c.eax == 0) goto loc_0025D7A6;  // 0025D78C jz 0x0025D7A6
    c.eax = R32(c.ebx + 0x338u);  // 0025D78E mov eax, [ebx+0x338]
    if (c.eax == 0) goto loc_0025D7A6;  // 0025D796 jz 0x0025D7A6
    Push(c, 0x1u);  // 0025D798 push 0x01
    Push(c, c.esi);  // 0025D79A push esi
    Push(c, c.ebx);  // 0025D79B push ebx
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x0025D7A3);  // 0025D79C call [eax*4+0x8DA814]
    c.esp = c.esp + 0xCu;  // 0025D7A3 add esp, 0x0C
loc_0025D7A6:
    c.ecx = R32(c.esp + 0xCu);  // 0025D7A6 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0025D7AA mov eax, [esp+0x08]
    c.ecx = c.ecx + 1u;  // 0025D7AE inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 0025D7B1 mov [esp+0x0C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0025D6C0;  // 0025D7B5 jl 0x0025D6C0
loc_0025D7BB:
    c.edi = Pop(c);  // 0025D7BB pop edi
    c.esi = Pop(c);  // 0025D7BC pop esi
    c.esp = c.ebp;  // 0025D7BD mov esp, ebp
    c.ebp = Pop(c);  // 0025D7BF pop ebp
    return Ret(c);  // 0025D7C0 ret
}

// G_MissileActivateDamageTriggers (0025D7D0): activates the damage triggers around a missile's explosion that it can see
void G_MissileActivateDamageTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025D7D0 push ebp
    c.ebp = c.esp;  // 0025D7D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025D7D3 and esp, 0xFFFFFFF0
    c.eax = 0x1534u;  // 0025D7D6 mov eax, 0x1534
    CallAt(c, 0x001F0FB0, 0x0025D7E0);  // 0025D7DB call 0x001F0FB0
    Push(c, c.ebx);  // 0025D7E0 push ebx
    Push(c, c.esi);  // 0025D7E1 push esi
    Push(c, c.edi);  // 0025D7E2 push edi
    c.eax = 0u;  // 0025D7E3 xor eax, eax
    c.ecx = 0x540u;  // 0025D7E5 mov ecx, 0x540
    c.edi = c.esp + 0x40u;  // 0025D7EA lea edi, [esp+0x40]
    x86_rep_stos(c, kernel::g_base, 4);  // 0025D7EE rep stosd
    c.ecx = R32(c.ebp + 0xCu);  // 0025D7F0 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0025D7F3 movaps xmm0, [ecx]
    c.eax = R32(c.ebp + 0x10u);  // 0025D7F6 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0025D7F9 movaps xmm1, [eax]
    Push(c, 0x400000u);  // 0025D7FC push 0x400000
    c.xmm[2] = c.xmm[0];  // 0025D801 movaps xmm2, xmm0
    c.edx = c.esp + 0x44u;  // 0025D804 lea edx, [esp+0x44]
    Push(c, 0x540u);  // 0025D808 push 0x540
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 0025D80D maxps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 0025D810 minps xmm0, xmm1
    Push(c, c.edx);  // 0025D813 push edx
    c.eax = c.esp + 0x3Cu;  // 0025D814 lea eax, [esp+0x3C]
    c.ecx = c.esp + 0x2Cu;  // 0025D818 lea ecx, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0025D81C movaps [esp+0x3C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0025D821 movaps [esp+0x2C], xmm0
    CallAt(c, 0x002CC400, 0x0025D82B);  // 0025D826 call 0x002CC400
    c.ecx = 0u;  // 0025D82B xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 0025D82D add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0025D832 mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 0025D836 mov [esp+0x14], ecx
    if (int32_t(ua) <= 0) goto loc_0025D952;  // 0025D83A jle 0x0025D952
loc_0025D840:
    c.ecx = R32(c.esp + c.ecx * 4 + 0x40u);  // 0025D840 mov ecx, [esp+ecx*4+0x40]
    c.eax = c.ecx;  // 0025D844 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025D846 and eax, 0xFFF
    c.esi = 0u;  // 0025D84B xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025D869;  // 0025D852 jnl 0x0025D869
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025D854 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025D85B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025D869;  // 0025D860 jnz 0x0025D869
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0025D862 mov esi, [eax*8+0x97A968]
loc_0025D869:
    c.eax = R32(c.esi + 0x29Cu);  // 0025D869 mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_0025D93D;  // 0025D871 jz 0x0025D93D
    c.eax = R32(c.esi + 0x260u);  // 0025D877 mov eax, [esi+0x260]
    if (c.eax != R32(0x97A824u)) goto loc_0025D93D;  // 0025D883 jnz 0x0025D93D
    if ((R32(c.esi + 0x2A4u) & 0x40000u) == 0) goto loc_0025D93D;  // 0025D893 jz 0x0025D93D
    c.eax = R32(0x82E290u);  // 0025D899 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 0025D89E mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 0025D8A4 mov edx, [0x0082E298]
    c.edi = R32(0x82E29Cu);  // 0025D8AA mov edi, [0x0082E29C]
    Push(c, 0x1u);  // 0025D8B0 push 0x01
    W32(c.esp + 0x34u, c.eax);  // 0025D8B2 mov [esp+0x34], eax
    W32(c.esp + 0x24u, c.eax);  // 0025D8B6 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x224u);  // 0025D8BA mov eax, [esi+0x224]
    Push(c, 0xFFFFFFFFu);  // 0025D8C0 push 0xFFFFFFFF
    W32(c.esp + 0x3Cu, c.ecx);  // 0025D8C2 mov [esp+0x3C], ecx
    W32(c.esp + 0x2Cu, c.ecx);  // 0025D8C6 mov [esp+0x2C], ecx
    Push(c, c.eax);  // 0025D8CA push eax
    c.ecx = c.esp + 0x2Cu;  // 0025D8CB lea ecx, [esp+0x2C]
    W32(c.esp + 0x44u, c.edx);  // 0025D8CF mov [esp+0x44], edx
    W32(c.esp + 0x34u, c.edx);  // 0025D8D3 mov [esp+0x34], edx
    c.edx = R32(c.ebp + 0xCu);  // 0025D8D7 mov edx, [ebp+0x0C]
    Push(c, c.ecx);  // 0025D8DA push ecx
    W32(c.esp + 0x4Cu, c.edi);  // 0025D8DB mov [esp+0x4C], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0025D8DF mov [esp+0x3C], edi
    c.edi = R32(c.ebp + 0x10u);  // 0025D8E3 mov edi, [ebp+0x10]
    Push(c, c.edx);  // 0025D8E6 push edx
    c.ebx = c.esp + 0x44u;  // 0025D8E7 lea ebx, [esp+0x44]
    CallAt(c, 0x002E75D0, 0x0025D8F0);  // 0025D8EB call 0x002E75D0
    c.esp = c.esp + 0x14u;  // 0025D8F0 add esp, 0x14
    if (c.eax == 0) goto loc_0025D93D;  // 0025D8F5 jz 0x0025D93D
    c.edi = R32(c.ebp + 0x8u);  // 0025D8F7 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x224u);  // 0025D8FA mov eax, [edi+0x224]
    c.ecx = c.esp + 0x1Cu;  // 0025D900 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0025D904 push ecx
    c.edx = c.ebp + 0x14u;  // 0025D905 lea edx, [ebp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 0025D908 mov [esp+0x20], eax
    c.eax = R32(0x97A67Cu);  // 0025D90C mov eax, [0x0097A67C]
    Push(c, c.edx);  // 0025D911 push edx
    Push(c, c.eax);  // 0025D912 push eax
    Push(c, c.esi);  // 0025D913 push esi
    CallAt(c, 0x00026670, 0x0025D919);  // 0025D914 call 0x00026670
    c.ecx = R32(c.ebp + 0x18u);  // 0025D919 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 0025D91C push ecx
    Push(c, c.edi);  // 0025D91D push edi
    c.edi = R32(c.ebp + 0x14u);  // 0025D91E mov edi, [ebp+0x14]
    CallAt(c, 0x002522A0, 0x0025D926);  // 0025D921 call 0x002522A0
    c.eax = R32(c.esi + 0x370u);  // 0025D926 mov eax, [esi+0x370]
    c.esp = c.esp + 0x8u;  // 0025D92C add esp, 0x08
    if (c.eax != 0) goto loc_0025D93D;  // 0025D931 jnz 0x0025D93D
    W32(c.esi + 0x350u, 0x7D00u);  // 0025D933 mov dword ptr [esi+0x350], 0x7D00
loc_0025D93D:
    c.ecx = R32(c.esp + 0x14u);  // 0025D93D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0025D941 mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0025D945 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 0025D948 mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0025D840;  // 0025D94C jl 0x0025D840
loc_0025D952:
    c.edi = Pop(c);  // 0025D952 pop edi
    c.esi = Pop(c);  // 0025D953 pop esi
    c.ebx = Pop(c);  // 0025D954 pop ebx
    c.esp = c.ebp;  // 0025D955 mov esp, ebp
    c.ebp = Pop(c);  // 0025D957 pop ebp
    return Ret(c);  // 0025D958 ret
}

// G_CheckHitTriggerDamage (0025D960): activates the damage triggers a hit lands in
void G_CheckHitTriggerDamage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025D960 push ebp
    c.ebp = c.esp;  // 0025D961 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025D963 and esp, 0xFFFFFFF0
    c.eax = 0x1534u;  // 0025D966 mov eax, 0x1534
    CallAt(c, 0x001F0FB0, 0x0025D970);  // 0025D96B call 0x001F0FB0
    Push(c, c.ebx);  // 0025D970 push ebx
    Push(c, c.esi);  // 0025D971 push esi
    Push(c, c.edi);  // 0025D972 push edi
    c.eax = 0u;  // 0025D973 xor eax, eax
    c.ecx = 0x540u;  // 0025D975 mov ecx, 0x540
    c.edi = c.esp + 0x40u;  // 0025D97A lea edi, [esp+0x40]
    x86_rep_stos(c, kernel::g_base, 4);  // 0025D97E rep stosd
    c.ecx = R32(c.ebp + 0xCu);  // 0025D980 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0025D983 movaps xmm0, [ecx]
    c.eax = R32(c.ebp + 0x10u);  // 0025D986 mov eax, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0025D989 movaps xmm1, [eax]
    Push(c, 0x400000u);  // 0025D98C push 0x400000
    c.xmm[2] = c.xmm[0];  // 0025D991 movaps xmm2, xmm0
    c.edx = c.esp + 0x44u;  // 0025D994 lea edx, [esp+0x44]
    Push(c, 0x540u);  // 0025D998 push 0x540
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 0025D99D minps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 0025D9A0 maxps xmm0, xmm1
    Push(c, c.edx);  // 0025D9A3 push edx
    c.eax = c.esp + 0x3Cu;  // 0025D9A4 lea eax, [esp+0x3C]
    c.ecx = c.esp + 0x2Cu;  // 0025D9A8 lea ecx, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0025D9AC movaps [esp+0x2C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0025D9B1 movaps [esp+0x3C], xmm0
    CallAt(c, 0x002CC400, 0x0025D9BB);  // 0025D9B6 call 0x002CC400
    c.ecx = 0u;  // 0025D9BB xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 0025D9BD add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0025D9C2 mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 0025D9C6 mov [esp+0x14], ecx
    if (int32_t(ua) <= 0) goto loc_0025DAE0;  // 0025D9CA jle 0x0025DAE0
loc_0025D9D0:
    c.ecx = R32(c.esp + c.ecx * 4 + 0x40u);  // 0025D9D0 mov ecx, [esp+ecx*4+0x40]
    c.eax = c.ecx;  // 0025D9D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025D9D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025DACB;  // 0025D9E0 jnl 0x0025DACB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025D9E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025D9ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025DACB;  // 0025D9F2 jnz 0x0025DACB
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0025D9F8 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0025DACB;  // 0025DA01 jz 0x0025DACB
    c.eax = R32(c.esi + 0x29Cu);  // 0025DA07 mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_0025DACB;  // 0025DA0F jz 0x0025DACB
    c.eax = R32(c.esi + 0x260u);  // 0025DA15 mov eax, [esi+0x260]
    if (c.eax != R32(0x97A824u)) goto loc_0025DACB;  // 0025DA21 jnz 0x0025DACB
    c.eax = R32(0x82E290u);  // 0025DA27 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 0025DA2C mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 0025DA32 mov edx, [0x0082E298]
    c.edi = R32(0x82E29Cu);  // 0025DA38 mov edi, [0x0082E29C]
    Push(c, 0x1u);  // 0025DA3E push 0x01
    W32(c.esp + 0x34u, c.eax);  // 0025DA40 mov [esp+0x34], eax
    W32(c.esp + 0x24u, c.eax);  // 0025DA44 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x224u);  // 0025DA48 mov eax, [esi+0x224]
    Push(c, 0xFFFFFFFFu);  // 0025DA4E push 0xFFFFFFFF
    W32(c.esp + 0x3Cu, c.ecx);  // 0025DA50 mov [esp+0x3C], ecx
    W32(c.esp + 0x2Cu, c.ecx);  // 0025DA54 mov [esp+0x2C], ecx
    Push(c, c.eax);  // 0025DA58 push eax
    c.ecx = c.esp + 0x2Cu;  // 0025DA59 lea ecx, [esp+0x2C]
    W32(c.esp + 0x44u, c.edx);  // 0025DA5D mov [esp+0x44], edx
    W32(c.esp + 0x34u, c.edx);  // 0025DA61 mov [esp+0x34], edx
    c.edx = R32(c.ebp + 0xCu);  // 0025DA65 mov edx, [ebp+0x0C]
    Push(c, c.ecx);  // 0025DA68 push ecx
    W32(c.esp + 0x4Cu, c.edi);  // 0025DA69 mov [esp+0x4C], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0025DA6D mov [esp+0x3C], edi
    c.edi = R32(c.ebp + 0x10u);  // 0025DA71 mov edi, [ebp+0x10]
    Push(c, c.edx);  // 0025DA74 push edx
    c.ebx = c.esp + 0x44u;  // 0025DA75 lea ebx, [esp+0x44]
    CallAt(c, 0x002E75D0, 0x0025DA7E);  // 0025DA79 call 0x002E75D0
    c.esp = c.esp + 0x14u;  // 0025DA7E add esp, 0x14
    if (c.eax == 0) goto loc_0025DACB;  // 0025DA83 jz 0x0025DACB
    c.edi = R32(c.ebp + 0x8u);  // 0025DA85 mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x224u);  // 0025DA88 mov eax, [edi+0x224]
    c.ecx = c.esp + 0x1Cu;  // 0025DA8E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0025DA92 push ecx
    c.edx = c.ebp + 0x14u;  // 0025DA93 lea edx, [ebp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 0025DA96 mov [esp+0x20], eax
    c.eax = R32(0x97A67Cu);  // 0025DA9A mov eax, [0x0097A67C]
    Push(c, c.edx);  // 0025DA9F push edx
    Push(c, c.eax);  // 0025DAA0 push eax
    Push(c, c.esi);  // 0025DAA1 push esi
    CallAt(c, 0x00026670, 0x0025DAA7);  // 0025DAA2 call 0x00026670
    c.ecx = R32(c.ebp + 0x18u);  // 0025DAA7 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 0025DAAA push ecx
    Push(c, c.edi);  // 0025DAAB push edi
    c.edi = R32(c.ebp + 0x14u);  // 0025DAAC mov edi, [ebp+0x14]
    CallAt(c, 0x002522A0, 0x0025DAB4);  // 0025DAAF call 0x002522A0
    c.eax = R32(c.esi + 0x370u);  // 0025DAB4 mov eax, [esi+0x370]
    c.esp = c.esp + 0x8u;  // 0025DABA add esp, 0x08
    if (c.eax != 0) goto loc_0025DACB;  // 0025DABF jnz 0x0025DACB
    W32(c.esi + 0x350u, 0x7D00u);  // 0025DAC1 mov dword ptr [esi+0x350], 0x7D00
loc_0025DACB:
    c.ecx = R32(c.esp + 0x14u);  // 0025DACB mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0025DACF mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0025DAD3 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x14u, c.ecx);  // 0025DAD6 mov [esp+0x14], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0025D9D0;  // 0025DADA jl 0x0025D9D0
loc_0025DAE0:
    c.edi = Pop(c);  // 0025DAE0 pop edi
    c.esi = Pop(c);  // 0025DAE1 pop esi
    c.ebx = Pop(c);  // 0025DAE2 pop ebx
    c.esp = c.ebp;  // 0025DAE3 mov esp, ebp
    c.ebp = Pop(c);  // 0025DAE5 pop ebp
    return Ret(c);  // 0025DAE6 ret
}

// Vehicle_PlayerDriveThink (002664A0): a player-driven vehicle's think: input to the move, the ground trace and the ground move
void Vehicle_PlayerDriveThink(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002664A0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002664A1 mov ebp, [esp+0x08]
    c.ecx = R32(c.ebp + 0x1A0u);  // 002664A5 mov ecx, [ebp+0x1A0]
    ua = c.ecx;
    Push(c, c.esi);  // 002664AD push esi
    c.esi = R32(c.ebp + 0x248u);  // 002664AE mov esi, [ebp+0x248]
    Push(c, c.edi);  // 002664B4 push edi
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 002664B5 mov byte ptr [esp+0x10], 0x00
    W8(c.esp + 0x11u, uint8_t(0x0u));  // 002664BA mov byte ptr [esp+0x11], 0x00
    W8(c.esp + 0x12u, uint8_t(0x0u));  // 002664BF mov byte ptr [esp+0x12], 0x00
    if (ua == 0) goto loc_00266594;  // 002664C4 jz 0x00266594
    c.eax = c.ecx;  // 002664CA mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002664CC and eax, 0xFFF
    c.edx = 0u;  // 002664D1 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002664EF;  // 002664D8 jnl 0x002664EF
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002664DA mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002664E1 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002664EF;  // 002664E6 jnz 0x002664EF
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002664E8 mov edx, [eax*8+0x97A968]
loc_002664EF:
    c.ecx = R32(c.esi + 0x174u);  // 002664EF mov ecx, [esi+0x174]
    c.eax = c.ecx;  // 002664F5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002664F7 and eax, 0xFFF
    c.edi = 0u;  // 002664FC xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00266518;  // 00266503 jnl 0x00266518
    c.ecx = c.ecx >> 12u;  // 00266505 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_00266518;  // 0026650F jnz 0x00266518
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00266511 mov edi, [eax*8+0x97A968]
loc_00266518:
    c.eax = R32(0x95F534u);  // 00266518 mov eax, [0x0095F534]
    if (c.edi != R32(c.eax + 0x4u)) goto loc_00266594;  // 00266520 jnz 0x00266594
    c.eax = R32(c.edx + 0x23Cu);  // 00266522 mov eax, [edx+0x23C]
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) | 0x200000u);  // 00266528 or dword ptr [eax+0xC0], 0x200000
    c.ecx = R32(c.edx + 0x23Cu);  // 00266532 mov ecx, [edx+0x23C]
    if ((R32(c.ecx + 0xC0u) & 0x400000u) != 0) goto loc_00266580;  // 00266542 jnz 0x00266580
    c.eax = c.ecx;  // 00266544 mov eax, ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 00266546 mov ecx, [eax+0x2C]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) goto loc_00266580;  // 0026654C jnz 0x00266580
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x538u)));  // 0026654E mov cl, byte ptr [eax+0x538]
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 00266554 mov byte ptr [esp+0x10], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x539u)));  // 00266558 mov cl, byte ptr [eax+0x539]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x53Au)));  // 0026655E mov al, byte ptr [eax+0x53A]
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 00266566 mov byte ptr [esp+0x11], cl
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 0026656A mov byte ptr [esp+0x12], al
    if (int8_t(ua) <= 0) goto loc_00266580;  // 0026656E jle 0x00266580
    c.edx = R32(c.edx + 0x23Cu);  // 00266570 mov edx, [edx+0x23C]
    W32(c.edx + 0xC0u, R32(c.edx + 0xC0u) & 0xFFDFFFFFu);  // 00266576 and dword ptr [edx+0xC0], 0xFFDFFFFF
loc_00266580:
    c.edx = R32(c.esp + 0x14u);  // 00266580 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00266584 push edx
    c.eax = c.esp + 0x14u;  // 00266585 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00266589 push eax
    c.eax = c.ebp;  // 0026658A mov eax, ebp
    CallAt(c, 0x00254060, 0x00266591);  // 0026658C call 0x00254060
    c.esp = c.esp + 0x8u;  // 00266591 add esp, 0x08
loc_00266594:
    c.ecx = c.ebp;  // 00266594 mov ecx, ebp
    CallAt(c, 0x00261AC0, 0x0026659B);  // 00266596 call 0x00261AC0
    c.ecx = R32(c.esi + 0x174u);  // 0026659B mov ecx, [esi+0x174]
    c.eax = c.ecx;  // 002665A1 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002665A3 and eax, 0xFFF
    c.edx = 0u;  // 002665A8 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002665C6;  // 002665AF jnl 0x002665C6
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002665B1 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002665B8 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002665C6;  // 002665BD jnz 0x002665C6
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002665BF mov edx, [eax*8+0x97A968]
loc_002665C6:
    c.ecx = R32(0x95F534u);  // 002665C6 mov ecx, [0x0095F534]
    if (c.edx == R32(c.ecx + 0x4u)) {  // 002665CF jnz 0x002665DC
        c.edi = R32(c.esp + 0x14u);  // 002665D1 mov edi, [esp+0x14]
        c.eax = c.ebp;  // 002665D5 mov eax, ebp
        CallAt(c, 0x0025CA60, 0x002665DC);  // 002665D7 call 0x0025CA60
    }
    c.eax = R32(c.ebp + 0x1A0u);  // 002665DC mov eax, [ebp+0x1A0]
    if (c.eax == 0) {  // 002665E4 jnz 0x0026660D
        c.xmm[0] = X86Xmm{};  // 002665E6 xorps xmm0, xmm0
        W32(c.esi + 0x108u, c.xmm[0].u[0]);  // 002665E9 movss [esi+0x108], xmm0
        W32(c.esi + 0x104u, c.xmm[0].u[0]);  // 002665F1 movss [esi+0x104], xmm0
        c.edi = Pop(c);  // 002665F9 pop edi
        W32(c.esi + 0x100u, c.xmm[0].u[0]);  // 002665FA movss [esi+0x100], xmm0
        c.esi = Pop(c);  // 00266602 pop esi
        W32(c.ebp + 0x2FCu, c.xmm[0].u[0]);  // 00266603 movss [ebp+0x2FC], xmm0
        c.ebp = Pop(c);  // 0026660B pop ebp
        return Ret(c);  // 0026660C ret
    }
    x87_push(c, double(F(c.esi + 0x108u)));  // 0026660D fld [esi+0x108]
    c.edi = Pop(c);  // 00266613 pop edi
    x87_push(c, double(F(c.esi + 0x104u)));  // 00266614 fld [esi+0x104]
    x87_push(c, double(F(c.esi + 0x100u)));  // 0026661A fld [esi+0x100]
    c.esi = Pop(c);  // 00266620 pop esi
    { double v = ST(c, 0); x87_push(c, v); }  // 00266621 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00266623 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00266625 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00266627 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00266629 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0026662B fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0026662D fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0026662F faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00266631 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00266633 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00266635 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00266637 fstp st0
    FstpF(c, c.ebp + 0x2FCu);  // 00266639 fstp [ebp+0x2FC]
    c.ebp = Pop(c);  // 0026663F pop ebp
    return Ret(c);  // 00266640 ret
}

// FireWeapon (00270DF0): fires a player's weapon by its type: bullets, grenade launcher, projectile or cluster
void FireWeapon(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x44u;  // 00270DF0 sub esp, 0x44
    Push(c, c.edi);  // 00270DF3 push edi
    c.edi = c.eax;  // 00270DF4 mov edi, eax
    c.eax = R32(c.edi + 0x23Cu);  // 00270DF6 mov eax, [edi+0x23C]
    if ((R32(c.eax + 0xC0u) & 0x106000u) != 0) {  // 00270E06 jz 0x00270E16
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x297u)));  // 00270E08 mov al, byte ptr [edi+0x297]
        if ((c.eax & 0xFF) != 0) goto loc_00270F80;  // 00270E10 jnz 0x00270F80
    }
    c.ecx = R32(0x95F534u);  // 00270E16 mov ecx, [0x0095F534]
    if (c.edi != R32(c.ecx + 0x4u)) goto loc_00270F80;  // 00270E1F jnz 0x00270F80
    c.edx = uint32_t(R8(c.edi + 0x3u));  // 00270E25 movzx edx, byte ptr [edi+0x03]
    Push(c, c.ebx);  // 00270E29 push ebx
    Push(c, c.ebp);  // 00270E2A push ebp
    c.ebp = R32(0x95F4D8u);  // 00270E2B mov ebp, [0x0095F4D8]
    c.eax = R32(c.ebp + c.edx * 4);  // 00270E31 mov eax, [ebp+edx*4]
    c.ecx = c.esp + 0x10u;  // 00270E35 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00270E39 push ecx
    Push(c, c.edi);  // 00270E3A push edi
    W32(c.esp + 0x54u, c.eax);  // 00270E3B mov [esp+0x54], eax
    CallAt(c, 0x0025B780, 0x00270E44);  // 00270E3F call 0x0025B780
    c.eax = R32(c.edi + 0x23Cu);  // 00270E44 mov eax, [edi+0x23C]
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 00270E4A movss xmm0, dword ptr [eax+0x88]
    LoadSS(c, 2, R32(c.eax + 0x5ECu));  // 00270E52 movss xmm2, dword ptr [eax+0x5EC]
    c.esp = c.esp + 0x8u;  // 00270E5A add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 00270E64 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00270E68 jp 0x00270E6E
        SetLow8(c.ebx, 0x1u);  // 00270E6A mov bl, 0x01
        goto loc_00270E70;  // 00270E6C jmp 0x00270E70
    }
    SetLow8(c.ebx, 0u);  // 00270E6E xor bl, bl
loc_00270E70:
    c.eax = R32(0x98540Cu);  // 00270E70 mov eax, [0x0098540C]
    c.ecx = R32(c.edi + 0x23Cu);  // 00270E75 mov ecx, [edi+0x23C]
    Push(c, c.esi);  // 00270E7B push esi
    c.esi = uint32_t(R8(c.edi + 0x3u));  // 00270E7C movzx esi, byte ptr [edi+0x03]
    c.edx = (c.ebx & 0xFF);  // 00270E80 movzx edx, bl
    Push(c, c.edx);  // 00270E83 push edx
    Push(c, c.eax);  // 00270E84 push eax
    c.edx = c.esi;  // 00270E85 mov edx, esi
    CallAt(c, 0x002B4D80, 0x00270E8C);  // 00270E87 call 0x002B4D80
    c.ecx = R32(c.esp + 0x58u);  // 00270E8C mov ecx, [esp+0x58]
    LoadSS(c, 1, R32(c.ecx + 0x658u));  // 00270E90 movss xmm1, dword ptr [ecx+0x658]
    c.eax = R32(c.ecx + 0x94u);  // 00270E98 mov eax, [ecx+0x94]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00270E9E subss xmm1, xmm0
    c.esp = c.esp + 0x8u;  // 00270EA2 add esp, 0x08
    ua = c.eax;
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00270EA7 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00270EAB addss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00270EAF movss [esp+0x10], xmm1
    if (ua != 0) goto loc_00270F01;  // 00270EB5 jnz 0x00270F01
    ua = (c.ebx & 0xFF);
    c.esi = R32(c.ebp + c.esi * 4);  // 00270EB9 mov esi, [ebp+esi*4]
    if (ua != 0) {  // 00270EBD jz 0x00270EC9
        LoadSS(c, 0, R32(c.esi + 0x860u));  // 00270EBF movss xmm0, dword ptr [esi+0x860]
        goto loc_00270ED1;  // 00270EC7 jmp 0x00270ED1
    }
    LoadSS(c, 0, R32(c.esi + 0x85Cu));  // 00270EC9 movss xmm0, dword ptr [esi+0x85C]
loc_00270ED1:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDA8u);  // 00270ED1 mulss xmm0, [0x0083EDA8]
    c.edx = R32(c.esp + 0x10u);  // 00270ED9 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 00270EDD push ecx
    c.ecx = R32(c.ecx + 0x5B8u);  // 00270EDE mov ecx, [ecx+0x5B8]
    W32(c.esp, c.xmm[0].u[0]);  // 00270EE4 movss [esp], xmm0
    Push(c, c.edi);  // 00270EE9 push edi
    Push(c, c.ecx);  // 00270EEA push ecx
    Push(c, c.edx);  // 00270EEB push edx
    Push(c, c.edi);  // 00270EEC push edi
    c.eax = c.esp + 0x28u;  // 00270EED lea eax, [esp+0x28]
    CallAt(c, 0x002704C0, 0x00270EF6);  // 00270EF1 call 0x002704C0
    c.esp = c.esp + 0x14u;  // 00270EF6 add esp, 0x14
    c.esi = Pop(c);  // 00270EF9 pop esi
    c.ebp = Pop(c);  // 00270EFA pop ebp
    c.ebx = Pop(c);  // 00270EFB pop ebx
    c.edi = Pop(c);  // 00270EFC pop edi
    c.esp = c.esp + 0x44u;  // 00270EFD add esp, 0x44
    return Ret(c);  // 00270F00 ret
loc_00270F01:
    if (c.eax == 0x1u) {  // 00270F04 jnz 0x00270F1B
        Push(c, c.esi);  // 00270F06 push esi
        c.eax = c.esp + 0x18u;  // 00270F07 lea eax, [esp+0x18]
        CallAt(c, 0x0025FF10, 0x00270F10);  // 00270F0B call 0x0025FF10
        c.esp = c.esp + 0x4u;  // 00270F10 add esp, 0x04
        c.esi = Pop(c);  // 00270F13 pop esi
        c.ebp = Pop(c);  // 00270F14 pop ebp
        c.ebx = Pop(c);  // 00270F15 pop ebx
        c.edi = Pop(c);  // 00270F16 pop edi
        c.esp = c.esp + 0x44u;  // 00270F17 add esp, 0x44
        return Ret(c);  // 00270F1A ret
    }
    if (c.eax == 0x2u) {  // 00270F1E jnz 0x00270F42
        c.eax = R32(c.esp + 0x10u);  // 00270F20 mov eax, [esp+0x10]
        Push(c, 0x1u);  // 00270F24 push 0x01
        Push(c, 0x41200000u);  // 00270F26 push 0x41200000
        Push(c, c.eax);  // 00270F2B push eax
        c.esi = c.esp + 0x20u;  // 00270F2C lea esi, [esp+0x20]
        c.eax = c.edi;  // 00270F30 mov eax, edi
        CallAt(c, 0x00269A30, 0x00270F37);  // 00270F32 call 0x00269A30
        c.esp = c.esp + 0xCu;  // 00270F37 add esp, 0x0C
        c.esi = Pop(c);  // 00270F3A pop esi
        c.ebp = Pop(c);  // 00270F3B pop ebp
        c.ebx = Pop(c);  // 00270F3C pop ebx
        c.edi = Pop(c);  // 00270F3D pop edi
        c.esp = c.esp + 0x44u;  // 00270F3E add esp, 0x44
        return Ret(c);  // 00270F41 ret
    }
    if (c.eax == 0x3u) {  // 00270F45 jnz 0x00270F61
        c.ecx = R32(c.esp + 0x10u);  // 00270F47 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00270F4B push ecx
        Push(c, c.edi);  // 00270F4C push edi
        c.ebx = c.esp + 0x1Cu;  // 00270F4D lea ebx, [esp+0x1C]
        CallAt(c, 0x00265A40, 0x00270F56);  // 00270F51 call 0x00265A40
        c.esp = c.esp + 0x8u;  // 00270F56 add esp, 0x08
        c.esi = Pop(c);  // 00270F59 pop esi
        c.ebp = Pop(c);  // 00270F5A pop ebp
        c.ebx = Pop(c);  // 00270F5B pop ebx
        c.edi = Pop(c);  // 00270F5C pop edi
        c.esp = c.esp + 0x44u;  // 00270F5D add esp, 0x44
        return Ret(c);  // 00270F60 ret
    }
    if (c.eax == 0x5u) goto loc_00270F7D;  // 00270F64 jz 0x00270F7D
    if (c.eax == 0x4u) goto loc_00270F7D;  // 00270F69 jz 0x00270F7D
    c.edx = R32(c.ecx + 0x8u);  // 00270F6B mov edx, [ecx+0x08]
    Push(c, c.edx);  // 00270F6E push edx
    Push(c, c.eax);  // 00270F6F push eax
    Push(c, 0x839C38u);  // 00270F70 push 0x839C38
    CallAt(c, 0x00248AF0, 0x00270F7A);  // 00270F75 call 0x00248AF0
    c.esp = c.esp + 0xCu;  // 00270F7A add esp, 0x0C
loc_00270F7D:
    c.esi = Pop(c);  // 00270F7D pop esi
    c.ebp = Pop(c);  // 00270F7E pop ebp
    c.ebx = Pop(c);  // 00270F7F pop ebx
loc_00270F80:
    c.edi = Pop(c);  // 00270F80 pop edi
    c.esp = c.esp + 0x44u;  // 00270F81 add esp, 0x44
    return Ret(c);  // 00270F84 ret
}
}  // namespace decomp

DECOMP_FUNC(0024FB10) { decomp::Turret_UpdateAimState(ctx); }
DECOMP_FUNC(0025C3D0) { decomp::turret_use(ctx); }
DECOMP_FUNC(0025D520) { decomp::G_TouchTriggerList(ctx); }
DECOMP_FUNC(0025D7D0) { decomp::G_MissileActivateDamageTriggers(ctx); }
DECOMP_FUNC(0025D960) { decomp::G_CheckHitTriggerDamage(ctx); }
DECOMP_FUNC(002664A0) { decomp::Vehicle_PlayerDriveThink(ctx); }
DECOMP_FUNC(00270DF0) { decomp::FireWeapon(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: vehicle think, touches and ground traces, grenades, projectiles, items and the client end of frame.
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

// Vehicle_SetOriginAndAngles (00255220): sets a vehicle's origin and angles and links it
void Vehicle_SetOriginAndAngles(X86Context& c) {
    Push(c, c.ecx);  // 00255220 push ecx
    Push(c, c.ebx);  // 00255221 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00255222 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00255226 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00255227 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 0025522B push esi
    c.esi = c.eax;  // 0025522C mov esi, eax
    c.eax = R32(c.esi + 0x248u);  // 0025522E mov eax, [esi+0x248]
    W32(c.esp + 0xCu, c.eax);  // 00255234 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0xD0u);  // 00255238 mov eax, [esi+0xD0]
    if (c.eax == 0) goto loc_0025531E;  // 00255240 jz 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00255246 movss xmm0, dword ptr [esi+0x140]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp)));  // 00255252 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 00255256 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 0025525C movss xmm0, dword ptr [esi+0x144]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp + 0x4u)));  // 00255268 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 0025526C jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 00255272 movss xmm0, dword ptr [esi+0x148]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp + 0x8u)));  // 0025527E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 00255282 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 00255288 movss xmm0, dword ptr [esi+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp)));  // 00255291 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 00255295 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 0025529B movss xmm0, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp + 0x4u)));  // 002552A4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552A8 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 002552AA movss xmm0, dword ptr [esi+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebp + 0x8u)));  // 002552B3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552B7 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x150u));  // 002552B9 movss xmm0, dword ptr [esi+0x150]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx)));  // 002552C4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552C8 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 002552CA movss xmm0, dword ptr [esi+0x154]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x4u)));  // 002552D6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552DA jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x158u));  // 002552DC movss xmm0, dword ptr [esi+0x158]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x8u)));  // 002552E8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552EC jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002552EE movss xmm0, dword ptr [esi+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx)));  // 002552F6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 002552FA jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x48u));  // 002552FC movss xmm0, dword ptr [esi+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x4u)));  // 00255305 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025531E;  // 00255309 jp 0x0025531E
    LoadSS(c, 0, R32(c.esi + 0x4Cu));  // 0025530B movss xmm0, dword ptr [esi+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ebx + 0x8u)));  // 00255314 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00255566;  // 00255318 jnp 0x00255566
loc_0025531E:
    c.ecx = R32(c.esi + 0x140u);  // 0025531E mov ecx, [esi+0x140]
    W32(c.esi + 0x20u, c.ecx);  // 00255324 mov [esi+0x20], ecx
    c.edx = R32(c.esi + 0x144u);  // 00255327 mov edx, [esi+0x144]
    W32(c.esi + 0x24u, c.edx);  // 0025532D mov [esi+0x24], edx
    c.eax = R32(c.esi + 0x148u);  // 00255330 mov eax, [esi+0x148]
    W32(c.esi + 0x28u, c.eax);  // 00255336 mov [esi+0x28], eax
    c.ecx = R32(c.ebp);  // 00255339 mov ecx, [ebp]
    W32(c.esi + 0x2Cu, c.ecx);  // 0025533C mov [esi+0x2C], ecx
    c.edx = R32(c.ebp + 0x4u);  // 0025533F mov edx, [ebp+0x04]
    W32(c.esi + 0x30u, c.edx);  // 00255342 mov [esi+0x30], edx
    c.eax = R32(c.ebp + 0x8u);  // 00255345 mov eax, [ebp+0x08]
    W32(c.esi + 0x34u, c.eax);  // 00255348 mov [esi+0x34], eax
    c.ecx = R32(c.ebp);  // 0025534B mov ecx, [ebp]
    W32(c.esi + 0x140u, c.ecx);  // 0025534E mov [esi+0x140], ecx
    c.edx = R32(c.ebp + 0x4u);  // 00255354 mov edx, [ebp+0x04]
    W32(c.esi + 0x144u, c.edx);  // 00255357 mov [esi+0x144], edx
    c.eax = R32(c.ebp + 0x8u);  // 0025535D mov eax, [ebp+0x08]
    W32(c.esi + 0x148u, c.eax);  // 00255360 mov [esi+0x148], eax
    c.ecx = R32(c.esi + 0x150u);  // 00255366 mov ecx, [esi+0x150]
    W32(c.esi + 0x44u, c.ecx);  // 0025536C mov [esi+0x44], ecx
    c.edx = R32(c.esi + 0x154u);  // 0025536F mov edx, [esi+0x154]
    W32(c.esi + 0x48u, c.edx);  // 00255375 mov [esi+0x48], edx
    c.eax = R32(c.esi + 0x158u);  // 00255378 mov eax, [esi+0x158]
    W32(c.esi + 0x4Cu, c.eax);  // 0025537E mov [esi+0x4C], eax
    c.ecx = R32(c.ebx);  // 00255381 mov ecx, [ebx]
    W32(c.esi + 0x50u, c.ecx);  // 00255383 mov [esi+0x50], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00255386 mov edx, [ebx+0x04]
    W32(c.esi + 0x54u, c.edx);  // 00255389 mov [esi+0x54], edx
    c.eax = R32(c.ebx + 0x8u);  // 0025538C mov eax, [ebx+0x08]
    W32(c.esi + 0x58u, c.eax);  // 0025538F mov [esi+0x58], eax
    c.ecx = R32(c.ebx);  // 00255392 mov ecx, [ebx]
    W32(c.esi + 0x150u, c.ecx);  // 00255394 mov [esi+0x150], ecx
    c.edx = R32(c.ebx + 0x4u);  // 0025539A mov edx, [ebx+0x04]
    W32(c.esi + 0x154u, c.edx);  // 0025539D mov [esi+0x154], edx
    c.eax = R32(c.ebx + 0x8u);  // 002553A3 mov eax, [ebx+0x08]
    W32(c.esi + 0x158u, c.eax);  // 002553A6 mov [esi+0x158], eax
    c.eax = 0x1u;  // 002553AC mov eax, 0x01
    Push(c, c.edi);  // 002553B1 push edi
    c.edi = c.esi;  // 002553B2 mov edi, esi
    W32(c.esi + 0x14u, c.eax);  // 002553B4 mov [esi+0x14], eax
    W32(c.esi + 0x38u, c.eax);  // 002553B7 mov [esi+0x38], eax
    CallAt(c, 0x002D7FE0, 0x002553BF);  // 002553BA call 0x002D7FE0
    c.ecx = R32(c.esp + 0x10u);  // 002553BF mov ecx, [esp+0x10]
    c.eax = R32(c.ecx + 0x204u);  // 002553C3 mov eax, [ecx+0x204]
    c.ecx = 0u;  // 002553C9 xor ecx, ecx
    if (c.eax == c.ecx) goto loc_00255495;  // 002553CD jz 0x00255495
    c.edx = c.eax;  // 002553D3 mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 002553D5 and edx, 0xFFF
    c.edi = 0u;  // 002553DB xor edi, edi
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_002553F8;  // 002553E3 jnl 0x002553F8
    c.eax = c.eax >> 12u;  // 002553E5 shr eax, 0x0C
    if (c.eax != R32(c.edx * 8 + 0x97A96Cu)) goto loc_002553F8;  // 002553EF jnz 0x002553F8
    c.edi = R32(c.edx * 8 + 0x97A968u);  // 002553F1 mov edi, [edx*8+0x97A968]
loc_002553F8:
    c.edx = R32(c.ebp);  // 002553F8 mov edx, [ebp]
    c.xmm[0] = X86Xmm{};  // 002553FB xorps xmm0, xmm0
    W32(c.edi + 0x20u, c.edx);  // 002553FE mov [edi+0x20], edx
    c.eax = R32(c.ebp + 0x4u);  // 00255401 mov eax, [ebp+0x04]
    W32(c.edi + 0x24u, c.eax);  // 00255404 mov [edi+0x24], eax
    c.edx = R32(c.ebp + 0x8u);  // 00255407 mov edx, [ebp+0x08]
    W32(c.edi + 0x14u, c.ecx);  // 0025540A mov [edi+0x14], ecx
    W32(c.edi + 0x28u, c.edx);  // 0025540D mov [edi+0x28], edx
    W32(c.edi + 0x18u, c.ecx);  // 00255410 mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.ecx);  // 00255413 mov [edi+0x1C], ecx
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00255416 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0025541B movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00255420 movss [edi+0x2C], xmm0
    c.eax = R32(c.ebp);  // 00255425 mov eax, [ebp]
    W32(c.edi + 0x140u, c.eax);  // 00255428 mov [edi+0x140], eax
    c.edx = R32(c.ebp + 0x4u);  // 0025542E mov edx, [ebp+0x04]
    W32(c.edi + 0x144u, c.edx);  // 00255431 mov [edi+0x144], edx
    c.eax = R32(c.ebp + 0x8u);  // 00255437 mov eax, [ebp+0x08]
    W32(c.edi + 0x148u, c.eax);  // 0025543A mov [edi+0x148], eax
    c.edx = R32(c.ebx);  // 00255440 mov edx, [ebx]
    W32(c.edi + 0x44u, c.edx);  // 00255442 mov [edi+0x44], edx
    c.eax = R32(c.ebx + 0x4u);  // 00255445 mov eax, [ebx+0x04]
    W32(c.edi + 0x48u, c.eax);  // 00255448 mov [edi+0x48], eax
    c.edx = R32(c.ebx + 0x8u);  // 0025544B mov edx, [ebx+0x08]
    W32(c.edi + 0x38u, c.ecx);  // 0025544E mov [edi+0x38], ecx
    W32(c.edi + 0x4Cu, c.edx);  // 00255451 mov [edi+0x4C], edx
    W32(c.edi + 0x3Cu, c.ecx);  // 00255454 mov [edi+0x3C], ecx
    W32(c.edi + 0x40u, c.ecx);  // 00255457 mov [edi+0x40], ecx
    W32(c.edi + 0x58u, c.xmm[0].u[0]);  // 0025545A movss [edi+0x58], xmm0
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 0025545F movss [edi+0x54], xmm0
    W32(c.edi + 0x50u, c.xmm[0].u[0]);  // 00255464 movss [edi+0x50], xmm0
    c.eax = R32(c.ebx);  // 00255469 mov eax, [ebx]
    W32(c.edi + 0x150u, c.eax);  // 0025546B mov [edi+0x150], eax
    c.ecx = R32(c.ebx + 0x4u);  // 00255471 mov ecx, [ebx+0x04]
    W32(c.edi + 0x154u, c.ecx);  // 00255474 mov [edi+0x154], ecx
    c.edx = R32(c.ebx + 0x8u);  // 0025547A mov edx, [ebx+0x08]
    c.eax = 0x1u;  // 0025547D mov eax, 0x01
    W32(c.edi + 0x158u, c.edx);  // 00255482 mov [edi+0x158], edx
    W32(c.edi + 0x14u, c.eax);  // 00255488 mov [edi+0x14], eax
    W32(c.edi + 0x38u, c.eax);  // 0025548B mov [edi+0x38], eax
    CallAt(c, 0x002D7FE0, 0x00255493);  // 0025548E call 0x002D7FE0
    c.ecx = 0u;  // 00255493 xor ecx, ecx
loc_00255495:
    c.eax = R32(c.esp + 0x10u);  // 00255495 mov eax, [esp+0x10]
    c.edx = R32(c.eax + 0x208u);  // 00255499 mov edx, [eax+0x208]
    if (c.edx == c.ecx) goto loc_00255565;  // 002554A1 jz 0x00255565
    c.eax = c.edx;  // 002554A7 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 002554A9 and eax, 0xFFF
    c.edi = 0u;  // 002554AE xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002554CA;  // 002554B5 jnl 0x002554CA
    c.edx = c.edx >> 12u;  // 002554B7 shr edx, 0x0C
    if (c.edx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_002554CA;  // 002554C1 jnz 0x002554CA
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002554C3 mov edi, [eax*8+0x97A968]
loc_002554CA:
    c.edx = R32(c.ebp);  // 002554CA mov edx, [ebp]
    c.xmm[0] = X86Xmm{};  // 002554CD xorps xmm0, xmm0
    W32(c.edi + 0x20u, c.edx);  // 002554D0 mov [edi+0x20], edx
    c.eax = R32(c.ebp + 0x4u);  // 002554D3 mov eax, [ebp+0x04]
    W32(c.edi + 0x24u, c.eax);  // 002554D6 mov [edi+0x24], eax
    c.edx = R32(c.ebp + 0x8u);  // 002554D9 mov edx, [ebp+0x08]
    W32(c.edi + 0x14u, c.ecx);  // 002554DC mov [edi+0x14], ecx
    W32(c.edi + 0x28u, c.edx);  // 002554DF mov [edi+0x28], edx
    W32(c.edi + 0x18u, c.ecx);  // 002554E2 mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.ecx);  // 002554E5 mov [edi+0x1C], ecx
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 002554E8 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 002554ED movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 002554F2 movss [edi+0x2C], xmm0
    c.eax = R32(c.ebp);  // 002554F7 mov eax, [ebp]
    W32(c.edi + 0x140u, c.eax);  // 002554FA mov [edi+0x140], eax
    c.edx = R32(c.ebp + 0x4u);  // 00255500 mov edx, [ebp+0x04]
    W32(c.edi + 0x144u, c.edx);  // 00255503 mov [edi+0x144], edx
    c.eax = R32(c.ebp + 0x8u);  // 00255509 mov eax, [ebp+0x08]
    W32(c.edi + 0x148u, c.eax);  // 0025550C mov [edi+0x148], eax
    c.edx = R32(c.ebx);  // 00255512 mov edx, [ebx]
    W32(c.edi + 0x44u, c.edx);  // 00255514 mov [edi+0x44], edx
    c.eax = R32(c.ebx + 0x4u);  // 00255517 mov eax, [ebx+0x04]
    W32(c.edi + 0x48u, c.eax);  // 0025551A mov [edi+0x48], eax
    c.edx = R32(c.ebx + 0x8u);  // 0025551D mov edx, [ebx+0x08]
    W32(c.edi + 0x38u, c.ecx);  // 00255520 mov [edi+0x38], ecx
    W32(c.edi + 0x4Cu, c.edx);  // 00255523 mov [edi+0x4C], edx
    W32(c.edi + 0x3Cu, c.ecx);  // 00255526 mov [edi+0x3C], ecx
    W32(c.edi + 0x40u, c.ecx);  // 00255529 mov [edi+0x40], ecx
    W32(c.edi + 0x58u, c.xmm[0].u[0]);  // 0025552C movss [edi+0x58], xmm0
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 00255531 movss [edi+0x54], xmm0
    W32(c.edi + 0x50u, c.xmm[0].u[0]);  // 00255536 movss [edi+0x50], xmm0
    c.eax = R32(c.ebx);  // 0025553B mov eax, [ebx]
    W32(c.edi + 0x150u, c.eax);  // 0025553D mov [edi+0x150], eax
    c.ecx = R32(c.ebx + 0x4u);  // 00255543 mov ecx, [ebx+0x04]
    W32(c.edi + 0x154u, c.ecx);  // 00255546 mov [edi+0x154], ecx
    c.edx = R32(c.ebx + 0x8u);  // 0025554C mov edx, [ebx+0x08]
    c.eax = 0x1u;  // 0025554F mov eax, 0x01
    W32(c.edi + 0x158u, c.edx);  // 00255554 mov [edi+0x158], edx
    W32(c.edi + 0x14u, c.eax);  // 0025555A mov [edi+0x14], eax
    W32(c.edi + 0x38u, c.eax);  // 0025555D mov [edi+0x38], eax
    CallAt(c, 0x002D7FE0, 0x00255565);  // 00255560 call 0x002D7FE0
loc_00255565:
    c.edi = Pop(c);  // 00255565 pop edi
loc_00255566:
    if ((R32(c.esi + 0x2A4u) & 0x20000000u) != 0) {  // 00255570 jz 0x00255577
        CallAt(c, 0x0024E690, 0x00255577);  // 00255572 call 0x0024E690
    }
    c.esi = Pop(c);  // 00255577 pop esi
    c.ebp = Pop(c);  // 00255578 pop ebp
    c.ebx = Pop(c);  // 00255579 pop ebx
    c.ecx = Pop(c);  // 0025557A pop ecx
    return Ret(c);  // 0025557B ret
}

// G_TouchEntitiesInBox (0025D230): notifies the entities touching a box
void G_TouchEntitiesInBox(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025D230 push ebp
    c.ebp = c.esp;  // 0025D231 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025D233 and esp, 0xFFFFFFF0
    c.eax = 0x1544u;  // 0025D236 mov eax, 0x1544
    CallAt(c, 0x001F0FB0, 0x0025D240);  // 0025D23B call 0x001F0FB0
    Push(c, c.ebx);  // 0025D240 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0025D241 mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 0025D244 push esi
    Push(c, c.edi);  // 0025D245 push edi
    c.esi = c.ecx;  // 0025D246 mov esi, ecx
    c.eax = 0u;  // 0025D248 xor eax, eax
    c.ecx = 0x540u;  // 0025D24A mov ecx, 0x540
    c.edi = c.esp + 0x50u;  // 0025D24F lea edi, [esp+0x50]
    x86_rep_stos(c, kernel::g_base, 4);  // 0025D253 rep stosd
    c.edi = R32(c.ebp + 0x8u);  // 0025D255 mov edi, [ebp+0x08]
    c.ecx = c.edi;  // 0025D258 mov ecx, edi
    CallAt(c, 0x00248EE0, 0x0025D25F);  // 0025D25A call 0x00248EE0
    ua = c.eax;
    W32(c.esp + 0x4Cu, c.eax);  // 0025D261 mov [esp+0x4C], eax
    if (ua == 0) goto loc_0025D519;  // 0025D265 jz 0x0025D519
    if (c.ebx != 0) {  // 0025D26D jz 0x0025D2CD
        LoadSS(c, 0, R32(c.ebx + 0x10u));  // 0025D26F movss xmm0, dword ptr [ebx+0x10]
        c.ecx = R32(c.ebx);  // 0025D274 mov ecx, [ebx]
        ua = c.ecx;
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0025D278 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x14u));  // 0025D27E movss xmm0, dword ptr [ebx+0x14]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0025D283 movss [esp+0x34], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x18u));  // 0025D289 movss xmm0, dword ptr [ebx+0x18]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0025D28E movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x20u));  // 0025D294 movss xmm0, dword ptr [ebx+0x20]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0025D299 movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x24u));  // 0025D29F movss xmm0, dword ptr [ebx+0x24]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0025D2A4 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x28u));  // 0025D2AA movss xmm0, dword ptr [ebx+0x28]
        W32(c.esp + 0x18u, c.ecx);  // 0025D2AF mov [esp+0x18], ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025D2B3 movss [esp+0x28], xmm0
        if (int32_t(ua) <= 0) goto loc_0025D3C4;  // 0025D2B9 jle 0x0025D3C4
        c.esi = c.ebx + 0x30u;  // 0025D2BF lea esi, [ebx+0x30]
        c.edi = c.esp + 0x50u;  // 0025D2C2 lea edi, [esp+0x50]
        x86_rep_movs(c, kernel::g_base, 4);  // 0025D2C6 rep movsd
        goto loc_0025D3C4;  // 0025D2C8 jmp 0x0025D3C4
    }
    LoadSS(c, 0, R32(0x83EC84u));  // 0025D2CD movss xmm0, dword ptr [0x0083EC84]
    LoadSS(c, 1, R32(c.esi));  // 0025D2D5 movss xmm1, dword ptr [esi]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 0025D2D9 movss xmm2, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025D2DE subss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0025D2E2 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0025D2E8 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0025D2ED subss xmm1, xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0025D2F1 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x83F158u));  // 0025D2F7 movss xmm1, dword ptr [0x0083F158]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0025D2FF subss xmm2, xmm1
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 0025D303 movss [esp+0x38], xmm2
    LoadSS(c, 2, R32(c.esi));  // 0025D309 movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0025D30D addss xmm2, xmm0
    Push(c, c.eax);  // 0025D311 push eax
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0025D312 movss [esp+0x24], xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0025D318 movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0025D31D addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0025D321 movss xmm0, dword ptr [esi+0x08]
    c.eax = c.esp + 0x54u;  // 0025D326 lea eax, [esp+0x54]
    Push(c, 0x540u);  // 0025D32A push 0x540
    Push(c, c.eax);  // 0025D32F push eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0025D330 addss xmm0, xmm1
    c.eax = c.esp + 0x2Cu;  // 0025D334 lea eax, [esp+0x2C]
    c.ecx = c.esp + 0x3Cu;  // 0025D338 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0025D33C movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0025D342 movss [esp+0x34], xmm0
    CallAt(c, 0x002CC400, 0x0025D34D);  // 0025D348 call 0x002CC400
    LoadSS(c, 0, R32(c.edi + 0xE0u));  // 0025D34D movss xmm0, dword ptr [edi+0xE0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 0025D355 addss xmm0, [esi]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0025D359 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.edi + 0xE4u));  // 0025D35F movss xmm0, dword ptr [edi+0xE4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 0025D367 addss xmm0, [esi+0x04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0025D36C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.edi + 0xE8u));  // 0025D372 movss xmm0, dword ptr [edi+0xE8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 0025D37A addss xmm0, [esi+0x08]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0025D37F movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.edi + 0xF0u));  // 0025D385 movss xmm0, dword ptr [edi+0xF0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 0025D38D addss xmm0, [esi]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0025D391 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.edi + 0xF4u));  // 0025D397 movss xmm0, dword ptr [edi+0xF4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 0025D39F addss xmm0, [esi+0x04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0025D3A4 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0xF8u));  // 0025D3AA movss xmm0, dword ptr [edi+0xF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 0025D3B2 addss xmm0, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0025D3B7 add esp, 0x0C
    W32(c.esp + 0x18u, c.eax);  // 0025D3BA mov [esp+0x18], eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025D3BE movss [esp+0x28], xmm0
loc_0025D3C4:
    c.ecx = R32(c.esp + 0x18u);  // 0025D3C4 mov ecx, [esp+0x18]
    c.eax = 0u;  // 0025D3C8 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0025D3CC mov [esp+0x1C], eax
    if (int32_t(ua) <= 0) goto loc_0025D519;  // 0025D3D0 jle 0x0025D519
    goto loc_0025D3E0;  // 0025D3D6 jmp 0x0025D3E0
loc_0025D3E0:
    c.ecx = R32(c.esp + c.eax * 4 + 0x50u);  // 0025D3E0 mov ecx, [esp+eax*4+0x50]
    c.eax = c.ecx;  // 0025D3E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0025D3E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025D504;  // 0025D3F0 jnl 0x0025D504
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0025D3F6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025D3FD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025D504;  // 0025D402 jnz 0x0025D504
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0025D408 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_0025D504;  // 0025D411 jz 0x0025D504
    c.ecx = R32(c.esp + 0x4Cu);  // 0025D417 mov ecx, [esp+0x4C]
    if ((R32(c.ebx + 0x134u) & c.ecx) == 0) goto loc_0025D504;  // 0025D421 jz 0x0025D504
    c.eax = R32(c.ebx + 0x338u);  // 0025D427 mov eax, [ebx+0x338]
    if (c.eax == 0) {  // 0025D42F jnz 0x0025D442
        c.edx = R32(c.ebp + 0x8u);  // 0025D431 mov edx, [ebp+0x08]
        c.eax = R32(c.edx + 0x338u);  // 0025D434 mov eax, [edx+0x338]
        if (c.eax == 0) goto loc_0025D504;  // 0025D43C jz 0x0025D504
    }
    if (uint32_t(R8(c.ebx)) == 0x2u) {  // 0025D445 jnz 0x0025D46D
        c.eax = R32(c.ebp + 0x8u);  // 0025D447 mov eax, [ebp+0x08]
        c.esi = R32(c.eax + 0x23Cu);  // 0025D44A mov esi, [eax+0x23C]
        if (c.esi == 0) goto loc_0025D504;  // 0025D452 jz 0x0025D504
        c.eax = R32(0x98540Cu);  // 0025D458 mov eax, [0x0098540C]
        c.ecx = c.ebx;  // 0025D45D mov ecx, ebx
        CallAt(c, 0x002D6710, 0x0025D464);  // 0025D45F call 0x002D6710
        if (c.eax != 0) goto loc_0025D487;  // 0025D466 jnz 0x0025D487
        goto loc_0025D504;  // 0025D468 jmp 0x0025D504
    }
    Push(c, 0x1u);  // 0025D46D push 0x01
    c.ecx = c.esp + 0x24u;  // 0025D46F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0025D473 push ecx
    c.edx = c.esp + 0x38u;  // 0025D474 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0025D478 push edx
    c.esi = c.ebx;  // 0025D479 mov esi, ebx
    CallAt(c, 0x002E8270, 0x0025D480);  // 0025D47B call 0x002E8270
    c.esp = c.esp + 0xCu;  // 0025D480 add esp, 0x0C
    if (c.eax == 0) goto loc_0025D504;  // 0025D485 jz 0x0025D504
loc_0025D487:
    c.esi = R32(c.ebp + 0x8u);  // 0025D487 mov esi, [ebp+0x08]
    c.edx = R32(0x97A814u);  // 0025D48A mov edx, [0x0097A814]
    c.eax = R32(c.esi + 0x224u);  // 0025D490 mov eax, [esi+0x224]
    c.ecx = c.esp + 0x14u;  // 0025D496 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0025D49A push ecx
    Push(c, c.edx);  // 0025D49B push edx
    c.edi = c.ebx;  // 0025D49C mov edi, ebx
    W32(c.esp + 0x1Cu, c.eax);  // 0025D49E mov [esp+0x1C], eax
    CallAt(c, 0x000265A0, 0x0025D4A7);  // 0025D4A2 call 0x000265A0
    c.edx = R32(0x97A814u);  // 0025D4A7 mov edx, [0x0097A814]
    c.eax = R32(c.ebx + 0x224u);  // 0025D4AD mov eax, [ebx+0x224]
    c.ecx = c.esp + 0x14u;  // 0025D4B3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0025D4B7 push ecx
    Push(c, c.edx);  // 0025D4B8 push edx
    c.edi = c.esi;  // 0025D4B9 mov edi, esi
    W32(c.esp + 0x1Cu, c.eax);  // 0025D4BB mov [esp+0x1C], eax
    CallAt(c, 0x000265A0, 0x0025D4C4);  // 0025D4BF call 0x000265A0
    c.eax = R32(c.ebx + 0x338u);  // 0025D4C4 mov eax, [ebx+0x338]
    if (c.eax != 0) {  // 0025D4CC jz 0x0025D4DC
        Push(c, 0x1u);  // 0025D4CE push 0x01
        Push(c, c.esi);  // 0025D4D0 push esi
        Push(c, c.ebx);  // 0025D4D1 push ebx
        CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x0025D4D9);  // 0025D4D2 call [eax*4+0x8DA814]
        c.esp = c.esp + 0xCu;  // 0025D4D9 add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x240u);  // 0025D4DC mov eax, [esi+0x240]
    if (c.eax == 0) goto loc_0025D504;  // 0025D4E4 jz 0x0025D504
    c.eax = R32(c.ebp + 0x8u);  // 0025D4E6 mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x338u);  // 0025D4E9 mov eax, [eax+0x338]
    if (c.eax == 0) goto loc_0025D504;  // 0025D4F1 jz 0x0025D504
    c.ecx = R32(c.ebp + 0x8u);  // 0025D4F3 mov ecx, [ebp+0x08]
    Push(c, 0x1u);  // 0025D4F6 push 0x01
    Push(c, c.ebx);  // 0025D4F8 push ebx
    Push(c, c.ecx);  // 0025D4F9 push ecx
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x0025D501);  // 0025D4FA call [eax*4+0x8DA814]
    c.esp = c.esp + 0xCu;  // 0025D501 add esp, 0x0C
loc_0025D504:
    c.eax = R32(c.esp + 0x1Cu);  // 0025D504 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0025D508 mov ecx, [esp+0x18]
    c.eax = c.eax + 1u;  // 0025D50C inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 0025D50F mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0025D3E0;  // 0025D513 jl 0x0025D3E0
loc_0025D519:
    c.edi = Pop(c);  // 0025D519 pop edi
    c.esi = Pop(c);  // 0025D51A pop esi
    c.ebx = Pop(c);  // 0025D51B pop ebx
    c.esp = c.ebp;  // 0025D51C mov esp, ebp
    c.ebp = Pop(c);  // 0025D51E pop ebp
    return Ret(c);  // 0025D51F ret
}

// fire_grenade (0025E6E0): spawns a thrown grenade entity
void fire_grenade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0025E6E0 push ecx
    Push(c, c.ebx);  // 0025E6E1 push ebx
    Push(c, c.ebp);  // 0025E6E2 push ebp
    Push(c, c.esi);  // 0025E6E3 push esi
    Push(c, c.edi);  // 0025E6E4 push edi
    c.edi = c.edx;  // 0025E6E5 mov edi, edx
    c.ebx = c.eax;  // 0025E6E7 mov ebx, eax
    c.eax = R32(c.edi + 0x220u);  // 0025E6E9 mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.esi = c.ecx;  // 0025E6F2 mov esi, ecx
    if (ua == ub) {  // 0025E6F4 jnz 0x0025E6FE
        c.eax = R32(0x95F638u);  // 0025E6F6 mov eax, [0x0095F638]
        c.eax = R32(c.eax + 0x34u);  // 0025E6FB mov eax, [eax+0x34]
    }
    CallAt(c, 0x002D7030, 0x0025E703);  // 0025E6FE call 0x002D7030
    c.ebp = c.eax;  // 0025E703 mov ebp, eax
    c.eax = R32(c.edi + 0x23Cu);  // 0025E705 mov eax, [edi+0x23C]
    if (c.eax == 0) goto loc_0025E737;  // 0025E70D jz 0x0025E737
    c.ecx = R32(c.eax + 0x3Cu);  // 0025E70F mov ecx, [eax+0x3C]
    if (c.ecx == 0) goto loc_0025E737;  // 0025E714 jz 0x0025E737
    c.ecx = c.eax;  // 0025E716 mov ecx, eax
    c.eax = R32(0x98540Cu);  // 0025E718 mov eax, [0x0098540C]
    c.edx = R32(c.ecx + 0x3Cu);  // 0025E71D mov edx, [ecx+0x3C]
    c.edx = c.edx + c.eax;  // 0025E720 add edx, eax
    W32(c.ebp + 0x328u, c.edx);  // 0025E722 mov [ebp+0x328], edx
    c.eax = R32(c.edi + 0x23Cu);  // 0025E728 mov eax, [edi+0x23C]
    W32(c.eax + 0x3Cu, 0x0u);  // 0025E72E mov dword ptr [eax+0x3C], 0x00
    goto loc_0025E749;  // 0025E735 jmp 0x0025E749
loc_0025E737:
    c.edx = R32(0x98540Cu);  // 0025E737 mov edx, [0x0098540C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0025E73D mov ecx, [esp+0x1C]
    c.edx = c.edx + c.ecx;  // 0025E741 add edx, ecx
    W32(c.ebp + 0x328u, c.edx);  // 0025E743 mov [ebp+0x328], edx
loc_0025E749:
    W32(c.ebp + 0x32Cu, 0x8u);  // 0025E749 mov dword ptr [ebp+0x32C], 0x08
    W8(c.ebp, uint8_t(0x3u));  // 0025E753 mov byte ptr [ebp], 0x03
    W32(c.ebp + 0xD4u, 0xA0u);  // 0025E757 mov dword ptr [ebp+0xD4], 0xA0
    W8(c.ebp + 0x3u, uint8_t((c.ebx & 0xFF)));  // 0025E761 mov byte ptr [ebp+0x03], bl
    c.eax = R32(c.edi + 0x224u);  // 0025E764 mov eax, [edi+0x224]
    W32(c.ebp + 0x1A0u, c.eax);  // 0025E76A mov [ebp+0x1A0], eax
    c.edi = R32(c.edi + 0x224u);  // 0025E770 mov edi, [edi+0x224]
    c.eax = R32(0x95F4D8u);  // 0025E776 mov eax, [0x0095F4D8]
    W32(c.ebp + 0x2B0u, c.edi);  // 0025E77B mov [ebp+0x2B0], edi
    c.ebx = R32(c.eax + c.ebx * 4);  // 0025E781 mov ebx, [eax+ebx*4]
    c.edi = c.ebp + 0x25Cu;  // 0025E784 lea edi, [ebp+0x25C]
    Push(c, 0x984B64u);  // 0025E78A push 0x984B64
    c.ecx = c.edi;  // 0025E78F mov ecx, edi
    CallAt(c, 0x0011D600, 0x0025E796);  // 0025E791 call 0x0011D600
    c.edi = R32(c.edi);  // 0025E796 mov edi, [edi]
    if (c.edi != 0) {  // 0025E79A jz 0x0025E7A1
        c.edx = c.edi + 0x6u;  // 0025E79C lea edx, [edi+0x06]
        goto loc_0025E7A3;  // 0025E79F jmp 0x0025E7A3
    }
    c.edx = 0u;  // 0025E7A1 xor edx, edx
loc_0025E7A3:
    CallAt(c, 0x00292FE0, 0x0025E7A8);  // 0025E7A3 call 0x00292FE0
    W32(c.ebp + 0x260u, c.eax);  // 0025E7A8 mov [ebp+0x260], eax
    c.ecx = R32(c.ebx + 0x5B8u);  // 0025E7AE mov ecx, [ebx+0x5B8]
    W32(c.ebp + 0x358u, c.ecx);  // 0025E7B4 mov [ebp+0x358], ecx
    c.edx = R32(c.ebx + 0x728u);  // 0025E7BA mov edx, [ebx+0x728]
    W32(c.ebp + 0x35Cu, c.edx);  // 0025E7C0 mov [ebp+0x35C], edx
    c.eax = R32(c.ebx + 0x72Cu);  // 0025E7C6 mov eax, [ebx+0x72C]
    W32(c.ebp + 0x360u, c.eax);  // 0025E7CC mov [ebp+0x360], eax
    c.ecx = R32(c.ebx + 0x724u);  // 0025E7D2 mov ecx, [ebx+0x724]
    c.eax = R32(c.esp + 0x18u);  // 0025E7D8 mov eax, [esp+0x18]
    W32(c.ebp + 0x364u, c.ecx);  // 0025E7DC mov [ebp+0x364], ecx
    W32(c.ebp + 0x368u, 0x3u);  // 0025E7E2 mov dword ptr [ebp+0x368], 0x03
    W32(c.ebp + 0x36Cu, 0x4u);  // 0025E7EC mov dword ptr [ebp+0x36C], 0x04
    W32(c.ebp + 0x10u, 0x3000000u);  // 0025E7F6 mov dword ptr [ebp+0x10], 0x3000000
    W32(c.ebp + 0x2A8u, 0x280E091u);  // 0025E7FD mov dword ptr [ebp+0x2A8], 0x280E091
    W32(c.ebp + 0x14u, 0x5u);  // 0025E807 mov dword ptr [ebp+0x14], 0x05
    c.edx = R32(0x98540Cu);  // 0025E80E mov edx, [0x0098540C]
    W32(c.ebp + 0x18u, c.edx);  // 0025E814 mov [ebp+0x18], edx
    c.ecx = R32(c.eax);  // 0025E817 mov ecx, [eax]
    W32(c.ebp + 0x20u, c.ecx);  // 0025E819 mov [ebp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0025E81C mov edx, [eax+0x04]
    W32(c.ebp + 0x24u, c.edx);  // 0025E81F mov [ebp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0025E822 mov eax, [eax+0x08]
    W32(c.ebp + 0x28u, c.eax);  // 0025E825 mov [ebp+0x28], eax
    c.ecx = R32(c.esi);  // 0025E828 mov ecx, [esi]
    W32(c.ebp + 0x2Cu, c.ecx);  // 0025E82A mov [ebp+0x2C], ecx
    c.edx = R32(c.esi + 0x4u);  // 0025E82D mov edx, [esi+0x04]
    W32(c.ebp + 0x30u, c.edx);  // 0025E830 mov [ebp+0x30], edx
    c.eax = R32(c.esi + 0x8u);  // 0025E833 mov eax, [esi+0x08]
    W32(c.ebp + 0x34u, c.eax);  // 0025E836 mov [ebp+0x34], eax
    W32(c.ebp + 0x38u, 0x2u);  // 0025E839 mov dword ptr [ebp+0x38], 0x02
    c.ecx = R32(0x98540Cu);  // 0025E840 mov ecx, [0x0098540C]
    c.edi = c.ebp + 0x44u;  // 0025E846 lea edi, [ebp+0x44]
    W32(c.ebp + 0x3Cu, c.ecx);  // 0025E849 mov [ebp+0x3C], ecx
    CallAt(c, 0x002A0850, 0x0025E851);  // 0025E84C call 0x002A0850
    c.eax = R32(0x8D5A70u);  // 0025E851 mov eax, [0x008D5A70]
    LoadSS(c, 0, R32(c.edi));  // 0025E856 movss xmm0, dword ptr [edi]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 0025E85A imul eax, eax, 0x343FD
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 0025E860 subss xmm0, [0x0083EB68]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 0025E868 mulss xmm0, [0x0083EBD8]
    c.eax = c.eax + 0x269EC3u;  // 0025E870 add eax, 0x269EC3
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0025E875 cvttss2si edx, xmm0
    c.ecx = c.eax;  // 0025E879 mov ecx, eax
    c.edx = c.edx & 0xFFFFu;  // 0025E87B and edx, 0xFFFF
    c.ecx = c.ecx >> 17u;  // 0025E881 shr ecx, 0x11
    ua = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0025E886 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 0025E88A mulss xmm0, [0x0083EBD4]
    W32(c.esp + 0x10u, c.ecx);  // 0025E892 mov [esp+0x10], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0025E896 fild [esp+0x10]
    W32(c.edi, c.xmm[0].u[0]);  // 0025E89A movss [edi], xmm0
    if (int32_t(ua) < 0) {  // 0025E89E jnl 0x0025E8A6
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0025E8A0 fadd [0x0083EB2C]
    }
    LoadSS(c, 1, R32(0x83EB64u));  // 0025E8A6 movss xmm1, dword ptr [0x0083EB64]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 0025E8AE imul eax, eax, 0x343FD
    FstpF(c, c.esp + 0x10u);  // 0025E8B4 fstp [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025E8B8 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(0x83EBC8u));  // 0025E8BE movss xmm2, dword ptr [0x0083EBC8]
    LoadSS(c, 3, R32(0x83EF1Cu));  // 0025E8C6 movss xmm3, dword ptr [0x0083EF1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0025E8CE mulss xmm0, xmm1
    c.eax = c.eax + 0x269EC3u;  // 0025E8D2 add eax, 0x269EC3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0025E8D7 divss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0025E8DB subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F178u);  // 0025E8DF addss xmm0, [0x0083F178]
    W32(0x8D5A70u, c.eax);  // 0025E8E7 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 0025E8EC shr eax, 0x11
    ua = c.eax;
    W32(c.ebp + 0x50u, c.xmm[0].u[0]);  // 0025E8F1 movss [ebp+0x50], xmm0
    c.xmm[0] = X86Xmm{};  // 0025E8F6 xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.eax);  // 0025E8F9 mov [esp+0x10], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0025E8FD fild [esp+0x10]
    W32(c.ebp + 0x54u, c.xmm[0].u[0]);  // 0025E901 movss [ebp+0x54], xmm0
    if (int32_t(ua) < 0) {  // 0025E906 jnl 0x0025E90E
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0025E908 fadd [0x0083EB2C]
    }
    c.eax = R32(c.esp + 0x18u);  // 0025E90E mov eax, [esp+0x18]
    FstpF(c, c.esp + 0x10u);  // 0025E912 fstp [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0025E916 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0025E91C mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0025E920 divss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0025E924 subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);  // 0025E928 addss xmm0, [0x0083EBCC]
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);  // 0025E930 movss [ebp+0x58], xmm0
    c.edx = R32(c.eax);  // 0025E935 mov edx, [eax]
    W32(c.ebp + 0x140u, c.edx);  // 0025E937 mov [ebp+0x140], edx
    c.ecx = R32(c.eax + 0x4u);  // 0025E93D mov ecx, [eax+0x04]
    W32(c.ebp + 0x144u, c.ecx);  // 0025E940 mov [ebp+0x144], ecx
    c.edx = R32(c.eax + 0x8u);  // 0025E946 mov edx, [eax+0x08]
    W32(c.ebp + 0x148u, c.edx);  // 0025E949 mov [ebp+0x148], edx
    c.eax = R32(c.edi);  // 0025E94F mov eax, [edi]
    W32(c.ebp + 0x150u, c.eax);  // 0025E951 mov [ebp+0x150], eax
    c.ecx = R32(c.ebp + 0x48u);  // 0025E957 mov ecx, [ebp+0x48]
    W32(c.ebp + 0x154u, c.ecx);  // 0025E95A mov [ebp+0x154], ecx
    c.edx = R32(c.ebp + 0x4Cu);  // 0025E960 mov edx, [ebp+0x4C]
    W32(c.ebp + 0x158u, c.edx);  // 0025E963 mov [ebp+0x158], edx
    c.eax = R32(c.ebp + 0x220u);  // 0025E969 mov eax, [ebp+0x220]
    if (c.eax == 0xFFFFFFFFu) {  // 0025E972 jnz 0x0025E97C
        c.eax = R32(0x95F638u);  // 0025E974 mov eax, [0x0095F638]
        c.eax = R32(c.eax + 0x34u);  // 0025E979 mov eax, [eax+0x34]
    }
    c.edx = R32(0x95F6ACu);  // 0025E97C mov edx, [0x0095F6AC]
    Push(c, c.eax);  // 0025E982 push eax
    c.eax = R32(c.ebx + 0x738u);  // 0025E983 mov eax, [ebx+0x738]
    c.ecx = c.esp + 0x1Cu;  // 0025E989 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0025E98D push ecx
    Push(c, c.edx);  // 0025E98E push edx
    CallAt(c, 0x00241F40, 0x0025E994);  // 0025E98F call 0x00241F40
    c.eax = R32(c.eax);  // 0025E994 mov eax, [eax]
    Push(c, c.ebp);  // 0025E996 push ebp
    W32(c.ebp + 0x258u, c.eax);  // 0025E997 mov [ebp+0x258], eax
    CallAt(c, 0x002E8BE0, 0x0025E9A2);  // 0025E99D call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 0025E9A2 add esp, 0x04
    c.edi = Pop(c);  // 0025E9A5 pop edi
    c.esi = Pop(c);  // 0025E9A6 pop esi
    c.eax = c.ebp;  // 0025E9A7 mov eax, ebp
    c.ebp = Pop(c);  // 0025E9A9 pop ebp
    c.ebx = Pop(c);  // 0025E9AA pop ebx
    c.ecx = Pop(c);  // 0025E9AB pop ecx
    return Ret(c);  // 0025E9AC ret
}

// Vehicle_TraceGround (00261AC0): traces a vehicle's capsule against the ground
void Vehicle_TraceGround(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00261AC0 push ebp
    c.ebp = c.esp;  // 00261AC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00261AC3 and esp, 0xFFFFFFF0
    c.eax = 0x18B4u;  // 00261AC6 mov eax, 0x18B4
    CallAt(c, 0x001F0FB0, 0x00261AD0);  // 00261ACB call 0x001F0FB0
    Push(c, c.ebx);  // 00261AD0 push ebx
    Push(c, c.esi);  // 00261AD1 push esi
    c.esi = c.ecx;  // 00261AD2 mov esi, ecx
    c.ebx = R32(c.esi + 0x248u);  // 00261AD4 mov ebx, [esi+0x248]
    c.eax = c.esp + 0x8ACu;  // 00261ADA lea eax, [esp+0x8AC]
    W32(c.esp + 0x18ACu, c.eax);  // 00261AE1 mov [esp+0x18AC], eax
    SetLow8(c.eax, uint32_t(R8(0x98F120u)));  // 00261AE8 mov al, byte ptr [0x0098F120]
    c.edx = 0u;  // 00261AED xor edx, edx
    c.ebx = c.ebx + 0xC0u;  // 00261AEF add ebx, 0xC0
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.ecx = c.esp + 0x9Cu;  // 00261AF7 lea ecx, [esp+0x9C]
    Push(c, c.edi);  // 00261AFE push edi
    W32(c.esp + 0x18B4u, c.edx);  // 00261AFF mov [esp+0x18B4], edx
    W32(c.esp + 0x8A0u, c.ecx);  // 00261B06 mov [esp+0x8A0], ecx
    W32(c.esp + 0x8A4u, c.edx);  // 00261B0D mov [esp+0x8A4], edx
    if ((ua & ub) == 0) {  // 00261B14 jnz 0x00261B2B
        W32(0x98F120u, R32(0x98F120u) | 0x1u);  // 00261B16 or dword ptr [0x0098F120], 0x01
        c.ecx = 0x80u;  // 00261B1D mov ecx, 0x80
        c.eax = 0u;  // 00261B22 xor eax, eax
        c.edi = 0x98EF20u;  // 00261B24 mov edi, 0x98EF20
        x86_rep_stos(c, kernel::g_base, 4);  // 00261B29 rep stosd
    }
    LoadSS(c, 0, R32(c.ebx));  // 00261B2B movss xmm0, dword ptr [ebx]
    c.ecx = R32(c.esi + 0x2A8u);  // 00261B2F mov ecx, [esi+0x2A8]
    LoadSS(c, 1, R32(c.ebx));  // 00261B35 movss xmm1, dword ptr [ebx]
    LoadSS(c, 2, R32(0x83EC30u));  // 00261B39 movss xmm2, dword ptr [0x0083EC30]
    Push(c, 0x98EEF0u);  // 00261B41 push 0x98EEF0
    W32(c.esp + 0x94u, c.edx);  // 00261B46 mov [esp+0x94], edx
    W32(c.esp + 0x98u, c.edx);  // 00261B4D mov [esp+0x98], edx
    c.edx = c.esp + 0xA4u;  // 00261B54 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 00261B5B push edx
    c.edx = R32(0x8DAE84u);  // 00261B5C mov edx, [0x008DAE84]
    c.eax = c.esp + 0x8B8u;  // 00261B62 lea eax, [esp+0x8B8]
    Push(c, c.eax);  // 00261B69 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00261B6A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 00261B70 movss xmm0, dword ptr [ebx+0x04]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00261B75 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 00261B7B movss xmm1, dword ptr [ebx+0x04]
    Push(c, c.ecx);  // 00261B80 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00261B81 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 00261B87 movss xmm0, dword ptr [ebx+0x08]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00261B8C movss [esp+0x44], xmm1
    c.xmm[1] = c.xmm[0];  // 00261B92 movaps xmm1, xmm0
    Push(c, c.edx);  // 00261B95 push edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00261B96 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00261B9A subss xmm1, xmm2
    Push(c, c.esi);  // 00261B9E push esi
    c.eax = c.esp + 0x48u;  // 00261B9F lea eax, [esp+0x48]
    c.ecx = c.esp + 0x38u;  // 00261BA3 lea ecx, [esp+0x38]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00261BA7 movss [esp+0x40], xmm0
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00261BAD movss [esp+0x50], xmm1
    CallAt(c, 0x002529C0, 0x00261BB8);  // 00261BB3 call 0x002529C0
    c.ecx = R32(c.esi + 0x2A8u);  // 00261BB8 mov ecx, [esi+0x2A8]
    c.eax = R32(c.esi + 0x224u);  // 00261BBE mov eax, [esi+0x224]
    LoadSS(c, 0, R32(0x83F19Cu));  // 00261BC4 movss xmm0, dword ptr [0x0083F19C]
    c.xmm[1] = X86Xmm{};  // 00261BCC xorps xmm1, xmm1
    c.ecx = c.ecx & 0xFF7FFFFFu;  // 00261BCF and ecx, 0xFF7FFFFF
    Push(c, c.ecx);  // 00261BD5 push ecx
    Push(c, c.eax);  // 00261BD6 push eax
    c.edx = c.esp + 0x50u;  // 00261BD7 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00261BDB push edx
    c.eax = c.esp + 0x64u;  // 00261BDC lea eax, [esp+0x64]
    Push(c, c.eax);  // 00261BE0 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00261BE1 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00261BE7 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(0x83EE48u));  // 00261BED movss xmm1, dword ptr [0x0083EE48]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00261BF5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00261BFB movss [esp+0x38], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00261C01 movaps xmm0, [esp+0x38]
    c.ecx = c.esp + 0x78u;  // 00261C06 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00261C0A push ecx
    c.edx = c.esp + 0x4Cu;  // 00261C0B lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00261C0F push edx
    c.eax = c.esp + 0x90u;  // 00261C10 lea eax, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261C17 movaps [esp+0x80], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 00261C1F movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.eax);  // 00261C27 push eax
    c.ecx = c.esp + 0xD4u;  // 00261C28 lea ecx, [esp+0xD4]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00261C2F movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00261C35 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00261C3B movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00261C41 movss [esp+0x44], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00261C47 movaps xmm0, [esp+0x44]
    Push(c, c.ecx);  // 00261C4C push ecx
    c.edx = c.esp + 0x8E8u;  // 00261C4D lea edx, [esp+0x8E8]
    Push(c, c.edx);  // 00261C54 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x7Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261C55 movaps [esp+0x7C], xmm0
    CallAt(c, 0x002E95B0, 0x00261C5F);  // 00261C5A call 0x002E95B0
    c.eax = R32(c.esp + 0xD8u);  // 00261C5F mov eax, [esp+0xD8]
    c.esp = c.esp + 0x3Cu;  // 00261C66 add esp, 0x3C
    if ((c.eax & 0xFF) == 0) {  // 00261C6B jnz 0x00261C75
        if (((c.eax >> 8) & 0xFF) == 0) goto loc_00261D19;  // 00261C6F jz 0x00261D19
    }
    c.ecx = R32(c.esi + 0x2A8u);  // 00261C75 mov ecx, [esi+0x2A8]
    c.eax = R32(c.esi + 0x224u);  // 00261C7B mov eax, [esi+0x224]
    LoadSS(c, 0, R32(0x83F198u));  // 00261C81 movss xmm0, dword ptr [0x0083F198]
    c.xmm[1] = X86Xmm{};  // 00261C89 xorps xmm1, xmm1
    c.ecx = c.ecx & 0xFF7FFFFFu;  // 00261C8C and ecx, 0xFF7FFFFF
    Push(c, c.ecx);  // 00261C92 push ecx
    Push(c, c.eax);  // 00261C93 push eax
    c.edx = c.esp + 0x38u;  // 00261C94 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00261C98 push edx
    c.eax = c.esp + 0x4Cu;  // 00261C99 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00261C9D push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00261C9E movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00261CA4 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83EC84u));  // 00261CAA movss xmm1, dword ptr [0x0083EC84]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00261CB2 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00261CB8 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00261CBE movaps xmm0, [esp+0x20]
    c.ecx = c.esp + 0x60u;  // 00261CC3 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00261CC7 push ecx
    c.edx = c.esp + 0x34u;  // 00261CC8 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00261CCC push edx
    c.eax = c.esp + 0x78u;  // 00261CCD lea eax, [esp+0x78]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261CD1 movaps [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00261CD6 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.eax);  // 00261CDE push eax
    c.ecx = c.esp + 0xBCu;  // 00261CDF lea ecx, [esp+0xBC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00261CE6 movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00261CEC movss [esp+0x34], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00261CF2 movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00261CF8 movss [esp+0x2C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00261CFE movaps xmm0, [esp+0x2C]
    Push(c, c.ecx);  // 00261D03 push ecx
    c.edx = c.esp + 0x8D0u;  // 00261D04 lea edx, [esp+0x8D0]
    Push(c, c.edx);  // 00261D0B push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261D0C movaps [esp+0x64], xmm0
    CallAt(c, 0x002E95B0, 0x00261D16);  // 00261D11 call 0x002E95B0
    c.esp = c.esp + 0x24u;  // 00261D16 add esp, 0x24
loc_00261D19:
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00261D19 movss xmm0, dword ptr [esp+0x60]
    c.eax = 0u;  // 00261D1F xor eax, eax
    c.ecx = 0x10u;  // 00261D21 mov ecx, 0x10
    c.esi = c.esp + 0x60u;  // 00261D26 lea esi, [esp+0x60]
    c.edi = 0x988570u;  // 00261D2A mov edi, 0x988570
    x86_rep_movs(c, kernel::g_base, 4);  // 00261D2F rep movsd
    W32(0x9885B0u, c.eax);  // 00261D31 mov [0x009885B0], eax
    W32(0x9885B4u, c.eax);  // 00261D36 mov [0x009885B4], eax
    W32(c.ebx, c.xmm[0].u[0]);  // 00261D3B movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00261D3F movss xmm0, dword ptr [esp+0x64]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00261D45 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00261D4A movss xmm0, dword ptr [esp+0x68]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00261D50 movss [ebx+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 00261D55 movss xmm0, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 00261D65 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00261DDC;  // 00261D69 jnp 0x00261DDC
    LoadSS(c, 0, R32(c.ebx + 0x48u));  // 00261D6B movss xmm0, dword ptr [ebx+0x48]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00261D77 movss xmm0, dword ptr [esp+0x78]
    if (fa > fb) {  // 00261D7D jbe 0x00261DAF
        LoadSS(c, 1, R32(c.ebx + 0x40u));  // 00261D7F movss xmm1, dword ptr [ebx+0x40]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x70u);  // 00261D84 mulss xmm1, [esp+0x70]
        LoadSS(c, 2, R32(c.ebx + 0x44u));  // 00261D8A movss xmm2, dword ptr [ebx+0x44]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x74u);  // 00261D8F mulss xmm2, [esp+0x74]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00261D95 addss xmm1, xmm2
        LoadSS(c, 2, R32(c.ebx + 0x48u));  // 00261D99 movss xmm2, dword ptr [ebx+0x48]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00261D9E mulss xmm2, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00261DA2 addss xmm1, xmm2
        if (c.xmm[1].f[0] > F(0x83EB98u)) goto loc_00261DDC;  // 00261DAD jnbe 0x00261DDC
    }
    LoadSS(c, 1, R32(0x83ED28u));  // 00261DAF movss xmm1, dword ptr [0x0083ED28]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00261DBA jbe 0x00261DCD
        W32(0x9885B0u, 0x1u);  // 00261DBC mov dword ptr [0x009885B0], 0x01
        c.edi = Pop(c);  // 00261DC6 pop edi
        c.esi = Pop(c);  // 00261DC7 pop esi
        c.ebx = Pop(c);  // 00261DC8 pop ebx
        c.esp = c.ebp;  // 00261DC9 mov esp, ebp
        c.ebp = Pop(c);  // 00261DCB pop ebp
        return Ret(c);  // 00261DCC ret
    }
    c.eax = 0x1u;  // 00261DCD mov eax, 0x01
    W32(0x9885B0u, c.eax);  // 00261DD2 mov [0x009885B0], eax
    W32(0x9885B4u, c.eax);  // 00261DD7 mov [0x009885B4], eax
loc_00261DDC:
    c.edi = Pop(c);  // 00261DDC pop edi
    c.esi = Pop(c);  // 00261DDD pop esi
    c.ebx = Pop(c);  // 00261DDE pop ebx
    c.esp = c.ebp;  // 00261DDF mov esp, ebp
    c.ebp = Pop(c);  // 00261DE1 pop ebp
    return Ret(c);  // 00261DE2 ret
}

// FinishSpawningItem (00264B60): drops a spawned item to the floor and links it
void FinishSpawningItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00264B60 push ebp
    c.ebp = c.esp;  // 00264B61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00264B63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 00264B66 sub esp, 0xB4
    Push(c, c.ebx);  // 00264B6C push ebx
    Push(c, c.esi);  // 00264B6D push esi
    Push(c, c.edi);  // 00264B6E push edi
    c.edi = R32(c.ebp + 0x8u);  // 00264B6F mov edi, [ebp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2A0u)));  // 00264B72 mov al, byte ptr [edi+0x2A0]
    c.ecx = 0u;  // 00264B78 xor ecx, ecx
    c.edx = 0x1u;  // 00264B7A mov edx, 0x01
    ua = (c.edx & 0xFF); ub = (c.eax & 0xFF);
    W32(c.esp + 0xB0u, c.ecx);  // 00264B81 mov [esp+0xB0], ecx
    if ((ua & ub) != 0) {  // 00264B88 jz 0x00264BF0
        c.eax = R32(c.edi + 0x140u);  // 00264B8A mov eax, [edi+0x140]
        c.xmm[0] = X86Xmm{};  // 00264B90 xorps xmm0, xmm0
        W32(c.edi + 0x20u, c.eax);  // 00264B93 mov [edi+0x20], eax
        c.edx = R32(c.edi + 0x144u);  // 00264B96 mov edx, [edi+0x144]
        W32(c.edi + 0x24u, c.edx);  // 00264B9C mov [edi+0x24], edx
        c.eax = R32(c.edi + 0x148u);  // 00264B9F mov eax, [edi+0x148]
        W32(c.edi + 0x28u, c.eax);  // 00264BA5 mov [edi+0x28], eax
        W32(c.edi + 0x14u, c.ecx);  // 00264BA8 mov [edi+0x14], ecx
        W32(c.edi + 0x18u, c.ecx);  // 00264BAB mov [edi+0x18], ecx
        W32(c.edi + 0x1Cu, c.ecx);  // 00264BAE mov [edi+0x1C], ecx
        W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00264BB1 movss [edi+0x34], xmm0
        W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 00264BB6 movss [edi+0x30], xmm0
        W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00264BBB movss [edi+0x2C], xmm0
        c.ecx = R32(c.edi + 0x140u);  // 00264BC0 mov ecx, [edi+0x140]
        W32(c.edi + 0x140u, c.ecx);  // 00264BC6 mov [edi+0x140], ecx
        c.edx = R32(c.edi + 0x144u);  // 00264BCC mov edx, [edi+0x144]
        W32(c.edi + 0x144u, c.edx);  // 00264BD2 mov [edi+0x144], edx
        c.eax = R32(c.edi + 0x148u);  // 00264BD8 mov eax, [edi+0x148]
        W32(c.edi + 0x148u, c.eax);  // 00264BDE mov [edi+0x148], eax
        CallAt(c, 0x002D7FE0, 0x00264BE9);  // 00264BE4 call 0x002D7FE0
        c.edi = Pop(c);  // 00264BE9 pop edi
        c.esi = Pop(c);  // 00264BEA pop esi
        c.ebx = Pop(c);  // 00264BEB pop ebx
        c.esp = c.ebp;  // 00264BEC mov esp, ebp
        c.ebp = Pop(c);  // 00264BEE pop ebp
        return Ret(c);  // 00264BEF ret
    }
    c.eax = R32(c.edi + 0x3B0u);  // 00264BF0 mov eax, [edi+0x3B0]
    ua = R32(c.eax + 0x24u); ub = c.edx;
    LoadSS(c, 0, R32(0x83EB34u));  // 00264BF9 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00264C01 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00264C07 movss [esp+0x20], xmm0
    if (ua == ub) {  // 00264C0D jnz 0x00264C2B
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00264C0F movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 00264C15 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00264C1D movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00264C23 movss [esp+0x34], xmm0
        goto loc_00264C50;  // 00264C29 jmp 0x00264C50
    }
    c.xmm[0] = X86Xmm{};  // 00264C2B xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00264C2E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00264C34 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00264C3C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00264C42 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00264C48 movss xmm0, dword ptr [0x0083EBA8]
loc_00264C50:
    c.eax = R32(c.edi + 0x10u);  // 00264C50 mov eax, [edi+0x10]
    c.esi = R32(c.edi + 0xD4u);  // 00264C53 mov esi, [edi+0xD4]
    Push(c, c.ecx);  // 00264C59 push ecx
    Push(c, c.ecx);  // 00264C5A push ecx
    Push(c, c.ecx);  // 00264C5B push ecx
    Push(c, c.ecx);  // 00264C5C push ecx
    Push(c, c.edx);  // 00264C5D push edx
    c.eax = c.eax | 0x10u;  // 00264C5E or eax, 0x10
    W32(c.edi + 0x10u, c.eax);  // 00264C61 mov [edi+0x10], eax
    c.eax = R32(c.edi + 0x224u);  // 00264C64 mov eax, [edi+0x224]
    Push(c, 0x411u);  // 00264C6A push 0x411
    Push(c, c.eax);  // 00264C6F push eax
    c.esi = c.esi | 0x200u;  // 00264C70 or esi, 0x200
    W32(c.edi + 0xD4u, c.esi);  // 00264C76 mov [edi+0xD4], esi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00264C7C movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 00264C82 movss xmm0, dword ptr [edi+0x140]
    c.ecx = c.esp + 0x2Cu;  // 00264C8A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00264C8E push ecx
    c.esi = c.edi + 0x140u;  // 00264C8F lea esi, [edi+0x140]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00264C95 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 00264C9B movss xmm0, dword ptr [edi+0x144]
    c.edx = c.esp + 0x50u;  // 00264CA3 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00264CA7 push edx
    c.eax = c.esp + 0x44u;  // 00264CA8 lea eax, [esp+0x44]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00264CAC movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 00264CB2 movss xmm0, dword ptr [edi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED4Cu);  // 00264CBA subss xmm0, [0x0083ED4C]
    Push(c, c.eax);  // 00264CC2 push eax
    c.ecx = c.esp + 0xA8u;  // 00264CC3 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 00264CCA push ecx
    c.ebx = c.esi;  // 00264CCB mov ebx, esi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00264CCD movss [esp+0x44], xmm0
    CallAt(c, 0x002E9AF0, 0x00264CD8);  // 00264CD3 call 0x002E9AF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xE9u)));  // 00264CD8 mov al, byte ptr [esp+0xE9]
    c.ecx = 0u;  // 00264CDF xor ecx, ecx
    c.esp = c.esp + 0x2Cu;  // 00264CE1 add esp, 0x2C
    if ((c.eax & 0xFF) != (c.ecx & 0xFF)) {  // 00264CE6 jz 0x00264DB1
        LoadSS(c, 0, R32(c.esi));  // 00264CEC movss xmm0, dword ptr [esi]
        c.eax = R32(c.edi + 0x224u);  // 00264CF0 mov eax, [edi+0x224]
        Push(c, c.ecx);  // 00264CF6 push ecx
        Push(c, c.ecx);  // 00264CF7 push ecx
        Push(c, c.ecx);  // 00264CF8 push ecx
        Push(c, c.ecx);  // 00264CF9 push ecx
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00264CFA movss [esp+0x80], xmm0
        LoadSS(c, 0, R32(c.edi + 0x144u));  // 00264D03 movss xmm0, dword ptr [edi+0x144]
        Push(c, 0x1u);  // 00264D0B push 0x01
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00264D0D movss [esp+0x88], xmm0
        LoadSS(c, 0, R32(c.edi + 0x148u));  // 00264D16 movss xmm0, dword ptr [edi+0x148]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF10u);  // 00264D1E subss xmm0, [0x0083EF10]
        Push(c, 0x411u);  // 00264D26 push 0x411
        Push(c, c.eax);  // 00264D2B push eax
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00264D2C movss [esp+0x94], xmm0
        LoadSS(c, 0, R32(c.esi));  // 00264D35 movss xmm0, dword ptr [esi]
        c.edx = c.esp + 0x2Cu;  // 00264D39 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00264D3D push edx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00264D3E movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.edi + 0x144u));  // 00264D44 movss xmm0, dword ptr [edi+0x144]
        c.eax = c.esp + 0x50u;  // 00264D4C lea eax, [esp+0x50]
        Push(c, c.eax);  // 00264D50 push eax
        c.ecx = c.esp + 0x44u;  // 00264D51 lea ecx, [esp+0x44]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00264D55 movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(c.edi + 0x148u));  // 00264D5B movss xmm0, dword ptr [edi+0x148]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED4Cu);  // 00264D63 subss xmm0, [0x0083ED4C]
        Push(c, c.ecx);  // 00264D6B push ecx
        c.edx = c.esp + 0xA8u;  // 00264D6C lea edx, [esp+0xA8]
        Push(c, c.edx);  // 00264D73 push edx
        c.ebx = c.esp + 0x9Cu;  // 00264D74 lea ebx, [esp+0x9C]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00264D7B movss [esp+0x44], xmm0
        CallAt(c, 0x002E9AF0, 0x00264D86);  // 00264D81 call 0x002E9AF0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xE9u)));  // 00264D86 mov al, byte ptr [esp+0xE9]
        c.esp = c.esp + 0x2Cu;  // 00264D8D add esp, 0x2C
        if ((c.eax & 0xFF) != 0) {  // 00264D92 jz 0x00264DAF
            c.eax = c.esi;  // 00264D94 mov eax, esi
            CallAt(c, 0x002B78B0, 0x00264D9B);  // 00264D96 call 0x002B78B0
            c.eax = R32(c.ebp + 0xCu);  // 00264D9B mov eax, [ebp+0x0C]
            Push(c, c.eax);  // 00264D9E push eax
            Push(c, c.edi);  // 00264D9F push edi
            CallAt(c, 0x002BE420, 0x00264DA5);  // 00264DA0 call 0x002BE420
            c.esp = c.esp + 0x8u;  // 00264DA5 add esp, 0x08
            c.edi = Pop(c);  // 00264DA8 pop edi
            c.esi = Pop(c);  // 00264DA9 pop esi
            c.ebx = Pop(c);  // 00264DAA pop ebx
            c.esp = c.ebp;  // 00264DAB mov esp, ebp
            c.ebp = Pop(c);  // 00264DAD pop ebp
            return Ret(c);  // 00264DAE ret
        }
        c.ecx = 0u;  // 00264DAF xor ecx, ecx
    }
    c.xmm[0] = X86Xmm{};  // 00264DB1 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0xB0u);  // 00264DB4 mov edx, [esp+0xB0]
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 00264DBB movss xmm1, dword ptr [esp+0x80]
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 00264DC4 movss xmm2, dword ptr [esp+0x84]
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 00264DCD movss xmm3, dword ptr [esp+0x88]
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00264DD6 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 00264DDB movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00264DE0 movss [edi+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00264DE5 movss xmm0, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xA0u);
    W32(c.edi + 0xCu, c.edx);  // 00264DF5 mov [edi+0x0C], edx
    W32(c.edi + 0x20u, c.xmm[1].u[0]);  // 00264DF8 movss [edi+0x20], xmm1
    W32(c.edi + 0x24u, c.xmm[2].u[0]);  // 00264DFD movss [edi+0x24], xmm2
    W32(c.edi + 0x28u, c.xmm[3].u[0]);  // 00264E02 movss [edi+0x28], xmm3
    W32(c.edi + 0x14u, c.ecx);  // 00264E07 mov [edi+0x14], ecx
    W32(c.edi + 0x18u, c.ecx);  // 00264E0A mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.ecx);  // 00264E0D mov [edi+0x1C], ecx
    W32(c.esi, c.xmm[1].u[0]);  // 00264E10 movss [esi], xmm1
    W32(c.edi + 0x144u, c.xmm[2].u[0]);  // 00264E14 movss [edi+0x144], xmm2
    W32(c.edi + 0x148u, c.xmm[3].u[0]);  // 00264E1C movss [edi+0x148], xmm3
    if (fa > fb) {  // 00264E24 jbe 0x00264F46
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 00264E2A movss xmm0, dword ptr [esp+0x90]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00264E33 movss [esp+0x64], xmm0
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 00264E39 movss xmm0, dword ptr [esp+0x94]
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00264E42 movss [esp+0x68], xmm0
        LoadSS(c, 0, R32(c.esp + 0x98u));  // 00264E48 movss xmm0, dword ptr [esp+0x98]
        c.edi = c.edi + 0x150u;  // 00264E51 add edi, 0x150
        c.esi = c.esp + 0x4Cu;  // 00264E57 lea esi, [esp+0x4C]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00264E5B movss [esp+0x6C], xmm0
        CallAt(c, 0x00013C60, 0x00264E66);  // 00264E61 call 0x00013C60
        LoadSS(c, 3, R32(c.esp + 0x54u));  // 00264E66 movss xmm3, dword ptr [esp+0x54]
        LoadSS(c, 4, R32(c.esp + 0x68u));  // 00264E6C movss xmm4, dword ptr [esp+0x68]
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 00264E72 movss xmm2, dword ptr [esp+0x50]
        LoadSS(c, 5, R32(c.esp + 0x6Cu));  // 00264E78 movss xmm5, dword ptr [esp+0x6C]
        LoadSS(c, 6, R32(c.esp + 0x4Cu));  // 00264E7E movss xmm6, dword ptr [esp+0x4C]
        LoadSS(c, 7, R32(c.esp + 0x64u));  // 00264E84 movss xmm7, dword ptr [esp+0x64]
        c.xmm[0] = c.xmm[3];  // 00264E8A movaps xmm0, xmm3
        c.xmm[1] = c.xmm[2];  // 00264E8D movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00264E90 mulss xmm1, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00264E94 mulss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00264E98 subss xmm0, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[7].f[0];  // 00264E9C mulss xmm3, xmm7
        c.xmm[1] = c.xmm[6];  // 00264EA0 movaps xmm1, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[7].f[0];  // 00264EA3 mulss xmm2, xmm7
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 00264EA7 mulss xmm6, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 00264EAB subss xmm2, xmm6
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00264EAF mulss xmm1, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00264EB3 subss xmm1, xmm3
        c.xmm[6] = c.xmm[2];  // 00264EB7 movaps xmm6, xmm2
        c.xmm[3] = c.xmm[1];  // 00264EBA movaps xmm3, xmm1
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 00264EBD mulss xmm3, xmm5
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 00264EC1 mulss xmm6, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 00264EC5 subss xmm3, xmm6
        W32(c.esp + 0x4Cu, c.xmm[3].u[0]);  // 00264EC9 movss [esp+0x4C], xmm3
        c.xmm[3] = c.xmm[0];  // 00264ECF movaps xmm3, xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00264ED2 movss [esp+0x58], xmm0
        W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00264ED8 movss [esp+0x60], xmm2
        W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00264EDE movss [esp+0x5C], xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[7].f[0];  // 00264EE4 mulss xmm2, xmm7
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[5].f[0];  // 00264EE8 mulss xmm3, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00264EEC mulss xmm0, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 00264EF0 mulss xmm1, xmm7
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00264EF4 subss xmm2, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00264EF8 subss xmm0, xmm1
        c.eax = c.esp + 0x10u;  // 00264EFC lea eax, [esp+0x10]
        c.ecx = c.esi;  // 00264F00 mov ecx, esi
        W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00264F02 movss [esp+0x50], xmm2
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00264F08 movss [esp+0x54], xmm0
        CallAt(c, 0x002A27F0, 0x00264F13);  // 00264F0E call 0x002A27F0
        c.eax = R32(c.ebp + 0x8u);  // 00264F13 mov eax, [ebp+0x08]
        c.ecx = uint32_t(R16(c.eax + 0x6u));  // 00264F16 movzx ecx, word ptr [eax+0x06]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 00264F1A imul ecx, ecx, 0x34
        if (R32(c.ecx + 0x96BD34u) == 0x1u) {  // 00264F24 jnz 0x00264F3A
            LoadSS(c, 0, R32(c.esp + 0x18u));  // 00264F26 movss xmm0, dword ptr [esp+0x18]
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB64u);  // 00264F2C addss xmm0, [0x0083EB64]
            W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00264F34 movss [esp+0x18], xmm0
        }
        c.ecx = c.esp + 0x10u;  // 00264F3A lea ecx, [esp+0x10]
        CallAt(c, 0x002B7690, 0x00264F43);  // 00264F3E call 0x002B7690
        c.edi = R32(c.ebp + 0x8u);  // 00264F43 mov edi, [ebp+0x08]
    }
    CallAt(c, 0x002D7FE0, 0x00264F4B);  // 00264F46 call 0x002D7FE0
    c.edi = Pop(c);  // 00264F4B pop edi
    c.esi = Pop(c);  // 00264F4C pop esi
    c.ebx = Pop(c);  // 00264F4D pop ebx
    c.esp = c.ebp;  // 00264F4E mov esp, ebp
    c.ebp = Pop(c);  // 00264F50 pop ebp
    return Ret(c);  // 00264F51 ret
}

// CanDamage (002650B0): tests whether radius damage can reach an entity
void CanDamage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002650B0 push ebp
    c.ebp = c.esp;  // 002650B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002650B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE8u;  // 002650B6 sub esp, 0xE8
    LoadSS(c, 5, R32(0x83EF10u));  // 002650BC movss xmm5, dword ptr [0x0083EF10]
    Push(c, c.ebx);  // 002650C4 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002650C5 mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x244u);  // 002650C8 mov eax, [ebx+0x244]
    ua = c.eax;
    Push(c, c.esi);  // 002650D0 push esi
    W32(c.esp + 0xCu, c.xmm[5].u[0]);  // 002650D1 movss [esp+0x0C], xmm5
    if (ua == 0) goto loc_002652E2;  // 002650D7 jz 0x002652E2
    c.ecx = R32(c.ebx + 0x23Cu);  // 002650DD mov ecx, [ebx+0x23C]
    if (c.ecx != 0) {  // 002650E5 jz 0x002650F5
        LoadSS(c, 0, R32(0x83ED78u));  // 002650E7 movss xmm0, dword ptr [0x0083ED78]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002650EF movss [esp+0x0C], xmm0
    }
    c.ecx = c.esp + 0x20u;  // 002650F5 lea ecx, [esp+0x20]
    CallAt(c, 0x002066E0, 0x002650FE);  // 002650F9 call 0x002066E0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002650FE movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x148u);  // 00265104 subss xmm0, [ebx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 0026510C mulss xmm0, [0x0083EB24]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00265114 movss xmm1, dword ptr [edi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);  // 00265119 subss xmm1, [ebx+0x144]
    c.xmm[2] = X86Xmm{};  // 00265121 xorps xmm2, xmm2
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00265124 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.edi));  // 0026512A movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);  // 0026512E subss xmm0, [ebx+0x140]
    c.xmm[3] = c.xmm[1];  // 00265136 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 00265139 mulss xmm3, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0026513D movss [esp+0x14], xmm1
    c.xmm[1] = c.xmm[0];  // 00265143 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00265146 mulss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026514A movss [esp+0x10], xmm0
    c.xmm[0] = c.xmm[2];  // 00265150 movaps xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00265153 addss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00265157 mulss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 0026515B addss xmm3, xmm0
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 0026515F movss [esp+0x08], xmm3
    x87_push(c, double(F(c.esp + 0x8u)));  // 00265165 fld [esp+0x08]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00265169 movss [esp+0x18], xmm2
    CallAt(c, 0x0033ACF4, 0x00265174);  // 0026516F call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 00265174 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00265178 fld [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 0026517C fstp [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 00265180 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00265186 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026518A fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026518C fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0026518E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00265192 jnp 0x002651CC
        LoadSS(c, 1, R32(0x83EB20u));  // 00265194 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x8u);  // 0026519C divss xmm1, [esp+0x08]
        c.xmm[0] = c.xmm[1];  // 002651A2 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 002651A5 mulss xmm0, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002651AB movss [esp+0x10], xmm0
        c.xmm[0] = c.xmm[1];  // 002651B1 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 002651B4 mulss xmm0, [esp+0x14]
        c.xmm[2] = c.xmm[0];  // 002651BA movaps xmm2, xmm0
        c.xmm[0] = X86Xmm{};  // 002651BD xorps xmm0, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002651C0 mulss xmm1, xmm0
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002651C4 movss [esp+0x18], xmm1
        goto loc_002651D5;  // 002651CA jmp 0x002651D5
    }
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002651CC movss xmm2, dword ptr [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 002651D2 xorps xmm0, xmm0
loc_002651D5:
    LoadSS(c, 4, R32(0x83EB24u));  // 002651D5 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(c.ebx + 0x140u));  // 002651DD movss xmm1, dword ptr [ebx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x20u);  // 002651E5 addss xmm1, [esp+0x20]
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 002651EB movss xmm3, dword ptr [esp+0x28]
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.ebx + 0x148u);  // 002651F1 addss xmm3, [ebx+0x148]
    c.xmm[6] = c.xmm[0];  // 002651F9 movaps xmm6, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 002651FC subss xmm6, xmm2
    LoadSS(c, 2, R32(c.ebx + 0x144u));  // 00265200 movss xmm2, dword ptr [ebx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x24u);  // 00265208 addss xmm2, [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 0026520E mulss xmm1, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 00265212 mulss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 00265216 mulss xmm2, xmm4
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 0026521A movss xmm4, dword ptr [esp+0x10]
    c.xmm[5] = c.xmm[2];  // 00265220 movaps xmm5, xmm2
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00265223 movss xmm2, dword ptr [esp+0x0C]
    c.xmm[7] = c.xmm[3];  // 00265229 movaps xmm7, xmm3
    W32(c.esp + 0x34u, c.xmm[5].u[0]);  // 0026522C movss [esp+0x34], xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00265232 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[5].f[0];  // 00265236 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 0026523A movss xmm5, dword ptr [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00265240 movss [esp+0x30], xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 00265246 mulss xmm5, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0026524A subss xmm0, xmm2
    c.xmm[3] = c.xmm[6];  // 0026524E movaps xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00265251 mulss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00265255 addss xmm3, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 00265259 addss xmm5, xmm7
    W32(c.esp + 0x38u, c.xmm[7].u[0]);  // 0026525D movss [esp+0x38], xmm7
    LoadSS(c, 7, R32(c.esp + 0x6Cu));  // 00265263 movss xmm7, dword ptr [esp+0x6C]
    c.xmm[1] = c.xmm[5];  // 00265269 movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[7].f[0];  // 0026526C addss xmm1, xmm7
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 00265270 movss [esp+0x3C], xmm3
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00265276 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 0026527C movss [esp+0x48], xmm3
    c.xmm[3] = c.xmm[0];  // 00265282 movaps xmm3, xmm0
    c.xmm[1] = c.xmm[0];  // 00265285 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 00265288 mulss xmm0, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 0026528E addss xmm0, [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00265294 mulss xmm1, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x34u);  // 0026529A addss xmm1, [esp+0x34]
    c.xmm[2] = c.xmm[0];  // 002652A0 movaps xmm2, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 002652A3 mulss xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.esp + 0x30u);  // 002652A7 addss xmm3, [esp+0x30]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 002652AD subss xmm5, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002652B1 subss xmm0, xmm7
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 002652B5 movss [esp+0x4C], xmm4
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 002652BB movss [esp+0x50], xmm5
    W32(c.esp + 0x54u, c.xmm[3].u[0]);  // 002652C1 movss [esp+0x54], xmm3
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002652C7 movss [esp+0x58], xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 002652CD addss xmm2, xmm7
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 002652D1 movss [esp+0x60], xmm3
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 002652D7 movss [esp+0x68], xmm0
    goto loc_00265384;  // 002652DD jmp 0x00265384
loc_002652E2:
    LoadSS(c, 3, R32(0x83EB24u));  // 002652E2 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 0, R32(c.ebx + 0x110u));  // 002652EA movss xmm0, dword ptr [ebx+0x110]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebx + 0x100u);  // 002652F2 addss xmm0, [ebx+0x100]
    LoadSS(c, 1, R32(c.ebx + 0x114u));  // 002652FA movss xmm1, dword ptr [ebx+0x114]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebx + 0x104u);  // 00265302 addss xmm1, [ebx+0x104]
    LoadSS(c, 2, R32(c.ebx + 0x118u));  // 0026530A movss xmm2, dword ptr [ebx+0x118]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ebx + 0x108u);  // 00265312 addss xmm2, [ebx+0x108]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0026531A mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0026531E mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00265322 mulss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 00265326 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[1];  // 00265329 movaps xmm4, xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0026532C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00265332 movss [esp+0x34], xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[5].f[0];  // 00265338 addss xmm3, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0026533C subss xmm0, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[5].f[0];  // 00265340 addss xmm4, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00265344 subss xmm1, xmm5
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00265348 movss [esp+0x38], xmm2
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0026534E movss [esp+0x44], xmm2
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 00265354 movss [esp+0x3C], xmm3
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0026535A movss [esp+0x50], xmm2
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 00265360 movss [esp+0x48], xmm3
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00265366 movss [esp+0x4C], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0026536C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 00265372 movss [esp+0x58], xmm4
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 00265378 movss [esp+0x68], xmm2
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0026537E movss [esp+0x60], xmm0
loc_00265384:
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 00265384 movss [esp+0x40], xmm4
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0026538A movss [esp+0x5C], xmm2
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00265390 movss [esp+0x64], xmm1
    W32(c.esp + 0xCu, 0x0u);  // 00265396 mov dword ptr [esp+0x0C], 0x00
    c.esi = c.esp + 0x34u;  // 0026539E lea esi, [esp+0x34]
    goto loc_002653B0;  // 002653A2 jmp 0x002653B0
loc_002653A4:
    c.ebx = R32(c.ebp + 0x8u);  // 002653A4 mov ebx, [ebp+0x08]
    goto loc_002653B0;  // 002653A7 jmp 0x002653B0
loc_002653B0:
    c.eax = R32(c.ebx + 0x224u);  // 002653B0 mov eax, [ebx+0x224]
    c.edx = R32(0x82E294u);  // 002653B6 mov edx, [0x0082E294]
    c.ecx = R32(0x82E290u);  // 002653BC mov ecx, [0x0082E290]
    LoadSS(c, 0, R32(c.edi));  // 002653C2 movss xmm0, dword ptr [edi]
    LoadSS(c, 1, R32(c.edi + 0x8u));  // 002653C6 movss xmm1, dword ptr [edi+0x08]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 002653CB movss xmm2, dword ptr [edi+0x04]
    c.ebx = R32(0x82E298u);  // 002653D0 mov ebx, [0x0082E298]
    Push(c, 0x0u);  // 002653D6 push 0x00
    Push(c, 0x1u);  // 002653D8 push 0x01
    Push(c, 0x8DA6F0u);  // 002653DA push 0x8DA6F0
    Push(c, 0x1u);  // 002653DF push 0x01
    Push(c, 0x0u);  // 002653E1 push 0x00
    Push(c, 0x280E091u);  // 002653E3 push 0x280E091
    Push(c, c.eax);  // 002653E8 push eax
    W32(c.esp + 0x90u, c.edx);  // 002653E9 mov [esp+0x90], edx
    W32(c.esp + 0xA0u, c.edx);  // 002653F0 mov [esp+0xA0], edx
    W32(c.esp + 0x8Cu, c.ecx);  // 002653F7 mov [esp+0x8C], ecx
    W32(c.esp + 0x9Cu, c.ecx);  // 002653FE mov [esp+0x9C], ecx
    c.ecx = R32(0x82E298u);  // 00265405 mov ecx, [0x0082E298]
    c.edx = c.esp + 0xBCu;  // 0026540B lea edx, [esp+0xBC]
    Push(c, c.edx);  // 00265412 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00265413 movss [esp+0x4C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00265419 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0026541F movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 00265425 movss xmm1, dword ptr [esi+0x04]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0026542A movss [esp+0x44], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00265430 movaps xmm0, [esp+0x40]
    LoadSS(c, 2, R32(c.esi));  // 00265435 movss xmm2, dword ptr [esi]
    c.eax = c.esp + 0x90u;  // 00265439 lea eax, [esp+0x90]
    W32(c.esp + 0x98u, c.ebx);  // 00265440 mov [esp+0x98], ebx
    c.ebx = R32(0x82E29Cu);  // 00265447 mov ebx, [0x0082E29C]
    W32(c.esp + 0xA8u, c.ecx);  // 0026544D mov [esp+0xA8], ecx
    Push(c, c.eax);  // 00265454 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0xC4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00265455 movaps [esp+0xC4], xmm0
    LoadSS(c, 0, R32(c.esi - 0x4u));  // 0026545D movss xmm0, dword ptr [esi-0x04]
    c.ecx = c.esp + 0xA4u;  // 00265462 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 00265469 push ecx
    c.edx = c.esp + 0xD8u;  // 0026546A lea edx, [esp+0xD8]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00265471 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00265477 movss [esp+0x40], xmm1
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0026547D movss [esp+0x3C], xmm2
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00265483 movss [esp+0x38], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00265489 movaps xmm0, [esp+0x38]
    W32(c.esp + 0xA4u, c.ebx);  // 0026548E mov [esp+0xA4], ebx
    W32(c.esp + 0xB4u, c.ebx);  // 00265495 mov [esp+0xB4], ebx
    Push(c, c.edx);  // 0026549C push edx
    c.ebx = c.esp + 0xBCu;  // 0026549D lea ebx, [esp+0xBC]
    { uint32_t ea = (uint32_t)(c.esp + 0xBCu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002654A4 movaps [esp+0xBC], xmm0
    CallAt(c, 0x002E9AF0, 0x002654B1);  // 002654AC call 0x002E9AF0
    x87_push(c, double(F(c.esp + 0xFCu)));  // 002654B1 fld [esp+0xFC]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 002654B8 fld [0x0083EB10]
    c.esp = c.esp + 0x2Cu;  // 002654BE add esp, 0x2C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002654C1 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002654C3 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002654C5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002654C9 jnp 0x002654E8
        c.eax = R32(c.esp + 0xCu);  // 002654CB mov eax, [esp+0x0C]
        c.eax = c.eax + 1u;  // 002654CF inc eax
        c.esi = c.esi + 0xCu;  // 002654D0 add esi, 0x0C
        ua = c.eax; ub = 0x5u;
        W32(c.esp + 0xCu, c.eax);  // 002654D6 mov [esp+0x0C], eax
        if (int32_t(ua) < int32_t(ub)) goto loc_002653A4;  // 002654DA jl 0x002653A4
        c.eax = 0u;  // 002654E0 xor eax, eax
        c.esi = Pop(c);  // 002654E2 pop esi
        c.ebx = Pop(c);  // 002654E3 pop ebx
        c.esp = c.ebp;  // 002654E4 mov esp, ebp
        c.ebp = Pop(c);  // 002654E6 pop ebp
        return Ret(c);  // 002654E7 ret
    }
    c.esi = Pop(c);  // 002654E8 pop esi
    c.eax = 0x1u;  // 002654E9 mov eax, 0x01
    c.ebx = Pop(c);  // 002654EE pop ebx
    c.esp = c.ebp;  // 002654EF mov esp, ebp
    c.ebp = Pop(c);  // 002654F1 pop ebp
    return Ret(c);  // 002654F2 ret
}

// fire_projectile (00267660): spawns a fired projectile entity
void fire_projectile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00267660 sub esp, 0x10
    Push(c, c.ebx);  // 00267663 push ebx
    Push(c, c.ebp);  // 00267664 push ebp
    Push(c, c.esi);  // 00267665 push esi
    c.esi = c.eax;  // 00267666 mov esi, eax
    LoadSS(c, 2, R32(c.esi));  // 00267668 movss xmm2, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 0026766C movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00267671 movss xmm0, dword ptr [esi+0x08]
    c.xmm[3] = c.xmm[2];  // 00267676 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00267679 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0026767D movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00267680 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00267684 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00267687 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0026768B mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 0026768F addss xmm3, xmm1
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00267693 movss [esp+0x0C], xmm3
    x87_push(c, double(F(c.esp + 0xCu)));  // 00267699 fld [esp+0x0C]
    Push(c, c.edi);  // 0026769D push edi
    c.edi = c.ecx;  // 0026769E mov edi, ecx
    CallAt(c, 0x0033ACF4, 0x002676A5);  // 002676A0 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002676A5 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002676A9 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002676AD fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002676B1 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002676B7 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002676BB fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002676BD fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002676BF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002676C3 jnp 0x002676F6
        LoadSS(c, 0, R32(0x83EB20u));  // 002676C5 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 002676CD divss xmm0, [esp+0x10]
        LoadSS(c, 1, R32(c.esi));  // 002676D3 movss xmm1, dword ptr [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002676D7 mulss xmm1, xmm0
        W32(c.esi, c.xmm[1].u[0]);  // 002676DB movss [esi], xmm1
        c.xmm[1] = c.xmm[0];  // 002676DF movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x4u);  // 002676E2 mulss xmm1, [esi+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x8u);  // 002676E7 mulss xmm0, [esi+0x08]
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002676EC movss [esi+0x04], xmm1
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002676F1 movss [esi+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x24u);  // 002676F6 mov eax, [esp+0x24]
    c.ecx = uint32_t(R8(c.eax + 0x3u));  // 002676FA movzx ecx, byte ptr [eax+0x03]
    c.eax = R32(c.eax + 0x220u);  // 002676FE mov eax, [eax+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.edx = R32(0x95F4D8u);  // 00267707 mov edx, [0x0095F4D8]
    c.ebp = R32(c.edx + c.ecx * 4);  // 0026770D mov ebp, [edx+ecx*4]
    if (ua == ub) {  // 00267710 jnz 0x0026771A
        c.eax = R32(0x95F638u);  // 00267712 mov eax, [0x0095F638]
        c.eax = R32(c.eax + 0x34u);  // 00267717 mov eax, [eax+0x34]
    }
    CallAt(c, 0x002D7030, 0x0026771F);  // 0026771A call 0x002D7030
    c.ebx = c.eax;  // 0026771F mov ebx, eax
    c.ecx = c.ebx + 0x25Cu;  // 00267721 lea ecx, [ebx+0x25C]
    Push(c, 0x984BE8u);  // 00267727 push 0x984BE8
    CallAt(c, 0x0011D600, 0x00267731);  // 0026772C call 0x0011D600
    c.eax = R32(c.ebx + 0x25Cu);  // 00267731 mov eax, [ebx+0x25C]
    if (c.eax != 0) {  // 00267739 jz 0x00267740
        c.edx = c.eax + 0x6u;  // 0026773B lea edx, [eax+0x06]
        goto loc_00267742;  // 0026773E jmp 0x00267742
    }
    c.edx = 0u;  // 00267740 xor edx, edx
loc_00267742:
    CallAt(c, 0x00292FE0, 0x00267747);  // 00267742 call 0x00292FE0
    c.edx = R32(c.ebx + 0x10u);  // 00267747 mov edx, [ebx+0x10]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0026774A movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00267750 mulss xmm0, [0x0083EB9C]
    W32(c.ebx + 0x260u, c.eax);  // 00267758 mov [ebx+0x260], eax
    c.xmm[1].f[0] = float(int32_t(R32(0x98540Cu)));  // 0026775E cvtsi2ss xmm1, [0x0098540C]
    c.eax = R32(c.esp + 0x24u);  // 00267766 mov eax, [esp+0x24]
    W32(c.ebx + 0x32Cu, 0x8u);  // 0026776A mov dword ptr [ebx+0x32C], 0x08
    W8(c.ebx, uint8_t(0x3u));  // 00267774 mov byte ptr [ebx], 0x03
    W32(c.ebx + 0xD4u, 0xA0u);  // 00267777 mov dword ptr [ebx+0xD4], 0xA0
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00267781 addss xmm0, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00267785 cvttss2si ecx, xmm0
    W32(c.ebx + 0x328u, c.ecx);  // 00267789 mov [ebx+0x328], ecx
    c.edx = c.edx | 0x8000u;  // 0026778F or edx, 0x8000
    W32(c.ebx + 0x10u, c.edx);  // 00267795 mov [ebx+0x10], edx
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x3u)));  // 00267798 mov dl, byte ptr [eax+0x03]
    W8(c.ebx + 0x3u, uint8_t((c.edx & 0xFF)));  // 0026779B mov byte ptr [ebx+0x03], dl
    c.ecx = R32(0x98540Cu);  // 0026779E mov ecx, [0x0098540C]
    W32(c.ebx + 0x2F0u, c.ecx);  // 002677A4 mov [ebx+0x2F0], ecx
    c.ecx = R32(c.eax + 0x224u);  // 002677AA mov ecx, [eax+0x224]
    W32(c.ebx + 0x1A0u, c.ecx);  // 002677B0 mov [ebx+0x1A0], ecx
    c.eax = R32(c.eax + 0x224u);  // 002677B6 mov eax, [eax+0x224]
    W32(c.ebx + 0x2B0u, c.eax);  // 002677BC mov [ebx+0x2B0], eax
    c.edx = R32(c.ebp + 0x5B8u);  // 002677C2 mov edx, [ebp+0x5B8]
    W32(c.ebx + 0x358u, c.edx);  // 002677C8 mov [ebx+0x358], edx
    c.eax = R32(c.ebp + 0x728u);  // 002677CE mov eax, [ebp+0x728]
    W32(c.ebx + 0x35Cu, c.eax);  // 002677D4 mov [ebx+0x35C], eax
    c.ecx = R32(c.ebp + 0x72Cu);  // 002677DA mov ecx, [ebp+0x72C]
    W32(c.ebx + 0x360u, c.ecx);  // 002677E0 mov [ebx+0x360], ecx
    c.edx = R32(c.ebp + 0x724u);  // 002677E6 mov edx, [ebp+0x724]
    W32(c.ebx + 0x364u, c.edx);  // 002677EC mov [ebx+0x364], edx
    W32(c.ebx + 0x368u, 0x5u);  // 002677F2 mov dword ptr [ebx+0x368], 0x05
    W32(c.ebx + 0x36Cu, 0x6u);  // 002677FC mov dword ptr [ebx+0x36C], 0x06
    W32(c.ebx + 0x2A8u, 0x280E091u);  // 00267806 mov dword ptr [ebx+0x2A8], 0x280E091
    W32(c.ebx + 0x14u, 0x2u);  // 00267810 mov dword ptr [ebx+0x14], 0x02
    c.eax = R32(0x98540Cu);  // 00267817 mov eax, [0x0098540C]
    c.eax = c.eax + 0xFFFFFFCEu;  // 0026781C add eax, 0xFFFFFFCE
    W32(c.ebx + 0x18u, c.eax);  // 0026781F mov [ebx+0x18], eax
    c.ecx = R32(c.edi);  // 00267822 mov ecx, [edi]
    W32(c.ebx + 0x20u, c.ecx);  // 00267824 mov [ebx+0x20], ecx
    c.edx = R32(c.edi + 0x4u);  // 00267827 mov edx, [edi+0x04]
    W32(c.ebx + 0x24u, c.edx);  // 0026782A mov [ebx+0x24], edx
    c.eax = R32(c.edi + 0x8u);  // 0026782D mov eax, [edi+0x08]
    W32(c.ebx + 0x28u, c.eax);  // 00267830 mov [ebx+0x28], eax
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0x730u)));  // 00267833 cvtsi2ss xmm0, [ebp+0x730]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi);  // 0026783B mulss xmm0, [esi]
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 0026783F movss [ebx+0x2C], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0x730u)));  // 00267844 cvtsi2ss xmm0, [ebp+0x730]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x4u);  // 0026784C mulss xmm0, [esi+0x04]
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);  // 00267851 movss [ebx+0x30], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + 0x730u)));  // 00267856 cvtsi2ss xmm0, [ebp+0x730]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x8u);  // 0026785E mulss xmm0, [esi+0x08]
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);  // 00267863 movss [ebx+0x34], xmm0
    c.ecx = R32(c.edi);  // 00267868 mov ecx, [edi]
    W32(c.ebx + 0x140u, c.ecx);  // 0026786A mov [ebx+0x140], ecx
    c.edx = R32(c.edi + 0x4u);  // 00267870 mov edx, [edi+0x04]
    W32(c.ebx + 0x144u, c.edx);  // 00267873 mov [ebx+0x144], edx
    c.eax = R32(c.edi + 0x8u);  // 00267879 mov eax, [edi+0x08]
    c.edi = c.esp + 0x14u;  // 0026787C lea edi, [esp+0x14]
    W32(c.ebx + 0x148u, c.eax);  // 00267880 mov [ebx+0x148], eax
    CallAt(c, 0x002A0850, 0x0026788B);  // 00267886 call 0x002A0850
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0026788B movss xmm0, dword ptr [esp+0x14]
    W32(c.ebx + 0x150u, c.xmm[0].u[0]);  // 00267891 movss [ebx+0x150], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00267899 movss xmm0, dword ptr [esp+0x18]
    W32(c.ebx + 0x154u, c.xmm[0].u[0]);  // 0026789F movss [ebx+0x154], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002678A7 movss xmm0, dword ptr [esp+0x1C]
    W32(c.ebx + 0x158u, c.xmm[0].u[0]);  // 002678AD movss [ebx+0x158], xmm0
    c.ecx = R32(c.ebx + 0x150u);  // 002678B5 mov ecx, [ebx+0x150]
    c.xmm[0] = X86Xmm{};  // 002678BB xorps xmm0, xmm0
    W32(c.ebx + 0x44u, c.ecx);  // 002678BE mov [ebx+0x44], ecx
    c.edx = R32(c.ebx + 0x154u);  // 002678C1 mov edx, [ebx+0x154]
    W32(c.ebx + 0x48u, c.edx);  // 002678C7 mov [ebx+0x48], edx
    c.eax = R32(c.ebx + 0x158u);  // 002678CA mov eax, [ebx+0x158]
    W32(c.ebx + 0x4Cu, c.eax);  // 002678D0 mov [ebx+0x4C], eax
    c.eax = 0u;  // 002678D3 xor eax, eax
    W32(c.ebx + 0x38u, c.eax);  // 002678D5 mov [ebx+0x38], eax
    W32(c.ebx + 0x3Cu, c.eax);  // 002678D8 mov [ebx+0x3C], eax
    W32(c.ebx + 0x40u, c.eax);  // 002678DB mov [ebx+0x40], eax
    W32(c.ebx + 0x58u, c.xmm[0].u[0]);  // 002678DE movss [ebx+0x58], xmm0
    W32(c.ebx + 0x54u, c.xmm[0].u[0]);  // 002678E3 movss [ebx+0x54], xmm0
    W32(c.ebx + 0x50u, c.xmm[0].u[0]);  // 002678E8 movss [ebx+0x50], xmm0
    c.ecx = R32(c.ebx + 0x150u);  // 002678ED mov ecx, [ebx+0x150]
    W32(c.ebx + 0x150u, c.ecx);  // 002678F3 mov [ebx+0x150], ecx
    c.edx = R32(c.ebx + 0x154u);  // 002678F9 mov edx, [ebx+0x154]
    W32(c.ebx + 0x154u, c.edx);  // 002678FF mov [ebx+0x154], edx
    c.eax = R32(c.ebx + 0x158u);  // 00267905 mov eax, [ebx+0x158]
    W32(c.ebx + 0x158u, c.eax);  // 0026790B mov [ebx+0x158], eax
    c.eax = R32(c.ebx + 0x220u);  // 00267911 mov eax, [ebx+0x220]
    if (c.eax == 0xFFFFFFFFu) {  // 0026791A jnz 0x00267925
        c.ecx = R32(0x95F638u);  // 0026791C mov ecx, [0x0095F638]
        c.eax = R32(c.ecx + 0x34u);  // 00267922 mov eax, [ecx+0x34]
    }
    Push(c, c.eax);  // 00267925 push eax
    c.eax = R32(0x95F6ACu);  // 00267926 mov eax, [0x0095F6AC]
    c.edx = c.esp + 0x28u;  // 0026792B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0026792F push edx
    Push(c, c.eax);  // 00267930 push eax
    c.eax = R32(c.ebp + 0x738u);  // 00267931 mov eax, [ebp+0x738]
    CallAt(c, 0x00241F40, 0x0026793C);  // 00267937 call 0x00241F40
    c.ecx = R32(c.eax);  // 0026793C mov ecx, [eax]
    W32(c.ebx + 0x258u, c.ecx);  // 0026793E mov [ebx+0x258], ecx
    if (R32(c.ebp + 0x98u) == 0x6u) {  // 0026794B jnz 0x00267963
        c.edx = R32(c.ebp + 0x8u);  // 0026794D mov edx, [ebp+0x08]
        Push(c, 0x2Bu);  // 00267950 push 0x2B
        Push(c, c.edx);  // 00267952 push edx
        c.eax = c.ebx;  // 00267953 mov eax, ebx
        CallAt(c, 0x002A62D0, 0x0026795A);  // 00267955 call 0x002A62D0
        c.esp = c.esp + 0x8u;  // 0026795A add esp, 0x08
        W32(c.ebx + 0x3B4u, c.eax);  // 0026795D mov [ebx+0x3B4], eax
    }
    Push(c, c.ebx);  // 00267963 push ebx
    CallAt(c, 0x002E8BE0, 0x00267969);  // 00267964 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 00267969 add esp, 0x04
    c.edi = Pop(c);  // 0026796C pop edi
    c.esi = Pop(c);  // 0026796D pop esi
    c.ebp = Pop(c);  // 0026796E pop ebp
    c.eax = c.ebx;  // 0026796F mov eax, ebx
    c.ebx = Pop(c);  // 00267971 pop ebx
    c.esp = c.esp + 0x10u;  // 00267972 add esp, 0x10
    return Ret(c);  // 00267975 ret
}

// Vehicle_Touch (00269E30): a vehicle touching an entity: pushes or damages it
void Vehicle_Touch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00269E30 push ebp
    c.ebp = c.esp;  // 00269E31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00269E33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00269E36 sub esp, 0x44
    c.eax = R32(c.ebp + 0x8u);  // 00269E39 mov eax, [ebp+0x08]
    Push(c, c.ebx);  // 00269E3C push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 00269E3D mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 00269E40 push esi
    Push(c, c.edi);  // 00269E41 push edi
    c.edi = R32(c.eax + 0x248u);  // 00269E42 mov edi, [eax+0x248]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x178u)))));  // 00269E48 movsx ecx, word ptr [edi+0x178]
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00269E4F mov al, byte ptr [ebx]
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.ecx = R32(c.ecx * 4 + 0x950A28u);  // 00269E53 mov ecx, [ecx*4+0x950A28]
    W32(c.esp + 0xCu, c.ecx);  // 00269E5A mov [esp+0x0C], ecx
    if (ua != ub) {  // 00269E5E jz 0x00269E68
        if ((c.eax & 0xFF) != 0xBu) goto loc_0026A11D;  // 00269E62 jnz 0x0026A11D
    }
    c.eax = R32(c.ebx + 0x3CCu);  // 00269E68 mov eax, [ebx+0x3CC]
    if (c.eax != 0) goto loc_0026A11D;  // 00269E70 jnz 0x0026A11D
    c.xmm[0] = X86Xmm{};  // 00269E76 xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(c.ecx + 0x5Cu)) goto loc_0026A11D;  // 00269E7D jnb 0x0026A11D
    x87_push(c, double(F(c.edi + 0x108u)));  // 00269E83 fld [edi+0x108]
    x87_push(c, double(F(c.edi + 0x104u)));  // 00269E89 fld [edi+0x104]
    x87_push(c, double(F(c.edi + 0x100u)));  // 00269E8F fld [edi+0x100]
    { double v = ST(c, 0); x87_push(c, v); }  // 00269E95 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00269E97 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 00269E99 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00269E9B fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00269E9D faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 00269E9F fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00269EA1 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00269EA3 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00269EA5 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00269EA7 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00269EA9 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00269EAB fstp st0
    x87_push(c, double(F(0x83EB20u)));  // 00269EAD fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00269EB3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00269EB5 fstp st0
    if (da > db) {  // 00269EB7 jbe 0x00269ED2
        c.edx = c.ebx + 0x140u;  // 00269EB9 lea edx, [ebx+0x140]
        Push(c, c.edx);  // 00269EBF push edx
        c.eax = c.ebx;  // 00269EC0 mov eax, ebx
        CallAt(c, 0x00262BE0, 0x00269EC7);  // 00269EC2 call 0x00262BE0
        c.esp = c.esp + 0x4u;  // 00269EC7 add esp, 0x04
        if (c.eax == 0) goto loc_0026A11D;  // 00269ECC jz 0x0026A11D
    }
    LoadSS(c, 0, R32(c.edi + 0xC0u));  // 00269ED2 movss xmm0, dword ptr [edi+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xD0u);  // 00269EDA subss xmm0, [edi+0xD0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00269EE2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0xC4u));  // 00269EE8 movss xmm0, dword ptr [edi+0xC4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xD4u);  // 00269EF0 subss xmm0, [edi+0xD4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00269EF8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.edi + 0xC8u));  // 00269EFE movss xmm0, dword ptr [edi+0xC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xD8u);  // 00269F06 subss xmm0, [edi+0xD8]
    c.eax = c.esp + 0x30u;  // 00269F0E lea eax, [esp+0x30]
    c.esi = c.edi + 0xF0u;  // 00269F12 lea esi, [edi+0xF0]
    Push(c, c.eax);  // 00269F18 push eax
    c.edi = c.edi + 0xE0u;  // 00269F19 add edi, 0xE0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00269F1F movss [esp+0x1C], xmm0
    CallAt(c, 0x0029A060, 0x00269F2A);  // 00269F25 call 0x0029A060
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00269F2A movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00269F30 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00269F36 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00269F3C movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00269F42 movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00269F48 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00269F4E movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00269F54 movaps xmm0, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00269F59 add esp, 0x04
    c.esi = c.esp + 0x20u;  // 00269F5C lea esi, [esp+0x20]
    c.eax = c.esp + 0x10u;  // 00269F60 lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00269F64 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00269F69 movaps [esp+0x10], xmm0
    CallAt(c, 0x002A3240, 0x00269F73);  // 00269F6E call 0x002A3240
    x87_push(c, double(F(0x83EB88u)));  // 00269F73 fld [0x0083EB88]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00269F79 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00269F7B fstp st0
    if (da > db) goto loc_0026A11D;  // 00269F7D jnbe 0x0026A11D
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00269F83 movss xmm1, dword ptr [esp+0x38]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00269F89 movss xmm0, dword ptr [esp+0x30]
    c.esi = R32(c.ebp + 0x8u);  // 00269F8F mov esi, [ebp+0x08]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00269F92 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00269F98 movss xmm1, dword ptr [esp+0x34]
    c.ecx = c.esp + 0x30u;  // 00269F9E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00269FA2 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00269FA3 movss [esp+0x20], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00269FA9 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00269FAF movss [esp+0x18], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00269FB5 movaps xmm0, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00269FBA movaps [esp+0x34], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00269FBF movaps xmm0, [esp+0x44]
    Push(c, c.esi);  // 00269FC4 push esi
    Push(c, c.ebx);  // 00269FC5 push ebx
    c.eax = c.esp + 0x4Cu;  // 00269FC6 lea eax, [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00269FCA movaps [esp+0x4C], xmm0
    CallAt(c, 0x00267020, 0x00269FD4);  // 00269FCF call 0x00267020
    c.esp = c.esp + 0xCu;  // 00269FD4 add esp, 0x0C
    if (c.eax == 0) {  // 00269FD9 jnz 0x0026A008
        if (int32_t(R32(c.ebx + 0x350u)) >= int32_t(0x1869Fu)) goto loc_0026A11D;  // 00269FE5 jnl 0x0026A11D
        Push(c, 0xFFFFFFFFu);  // 00269FEB push 0xFFFFFFFF
        Push(c, 0x0u);  // 00269FED push 0x00
        Push(c, 0x10u);  // 00269FEF push 0x10
        Push(c, 0x20u);  // 00269FF1 push 0x20
        Push(c, 0xF423Fu);  // 00269FF3 push 0xF423F
        c.edx = c.esp + 0x34u;  // 00269FF8 lea edx, [esp+0x34]
        c.edi = c.ebx + 0x140u;  // 00269FFC lea edi, [ebx+0x140]
        Push(c, c.edx);  // 0026A002 push edx
        goto loc_0026A105;  // 0026A003 jmp 0x0026A105
    }
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 0026A008 movss xmm0, dword ptr [ebx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 0026A010 subss xmm0, [esi+0x140]
    c.edi = c.ebx + 0x140u;  // 0026A018 lea edi, [ebx+0x140]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026A01E movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 0026A024 movss xmm0, dword ptr [ebx+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 0026A02C subss xmm0, [esi+0x144]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0026A034 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 0026A03A xorps xmm0, xmm0
    c.ecx = c.esp + 0x10u;  // 0026A03D lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026A041 movss [esp+0x18], xmm0
    CallAt(c, 0x002A3180, 0x0026A04C);  // 0026A047 call 0x002A3180
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0026A04C movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0026A052 mulss xmm0, [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0026A058 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);  // 0026A05E mulss xmm1, [esp+0x14]
    LoadSS(c, 3, R32(0x83EBC0u));  // 0026A064 movss xmm3, dword ptr [0x0083EBC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026A06C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0026A070 movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 0026A076 mulss xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026A07C addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_0026A11D;  // 0026A083 jnbe 0x0026A11D
    c.eax = R32(c.ebx + 0x23Cu);  // 0026A089 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_0026A0B9;  // 0026A091 jz 0x0026A0B9
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_0026A0B9;  // 0026A097 jz 0x0026A0B9
    if (int32_t(R32(c.ebx + 0x350u)) >= int32_t(0x1869Fu)) goto loc_0026A11D;  // 0026A0A3 jnl 0x0026A11D
    Push(c, 0xFFFFFFFFu);  // 0026A0A5 push 0xFFFFFFFF
    Push(c, 0x0u);  // 0026A0A7 push 0x00
    Push(c, 0x10u);  // 0026A0A9 push 0x10
    Push(c, 0x20u);  // 0026A0AB push 0x20
    Push(c, 0xF423Fu);  // 0026A0AD push 0xF423F
    c.eax = c.esp + 0x34u;  // 0026A0B2 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0026A0B6 push eax
    goto loc_0026A105;  // 0026A0B7 jmp 0x0026A105
loc_0026A0B9:
    c.eax = R32(c.esp + 0xCu);  // 0026A0B9 mov eax, [esp+0x0C]
    LoadSS(c, 1, R32(c.esi + 0x2FCu));  // 0026A0BD movss xmm1, dword ptr [esi+0x2FC]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.eax + 0x60u);  // 0026A0C5 divss xmm1, [eax+0x60]
    LoadSS(c, 2, R32(0x83EB20u));  // 0026A0CA movss xmm2, dword ptr [0x0083EB20]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0026A0D5 jbe 0x0026A0DA
        c.xmm[1] = c.xmm[2];  // 0026A0D7 movaps xmm1, xmm2
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0026A0DA subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0026A0DE mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F234u);  // 0026A0E2 mulss xmm0, [0x0083F234]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x5Cu);  // 0026A0EA mulss xmm0, [eax+0x5C]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026A0EF cvttss2si eax, xmm0
    if (int32_t(c.eax) <= 0) goto loc_0026A11D;  // 0026A0F5 jle 0x0026A11D
    Push(c, 0xFFFFFFFFu);  // 0026A0F7 push 0xFFFFFFFF
    Push(c, 0x0u);  // 0026A0F9 push 0x00
    Push(c, 0x10u);  // 0026A0FB push 0x10
    Push(c, 0x0u);  // 0026A0FD push 0x00
    Push(c, c.eax);  // 0026A0FF push eax
    c.ecx = c.esp + 0x34u;  // 0026A100 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0026A104 push ecx
loc_0026A105:
    c.eax = c.esi + 0x1A0u;  // 0026A105 lea eax, [esi+0x1A0]
    CallAt(c, 0x00013860, 0x0026A110);  // 0026A10B call 0x00013860
    Push(c, c.eax);  // 0026A110 push eax
    Push(c, c.esi);  // 0026A111 push esi
    c.eax = c.edi;  // 0026A112 mov eax, edi
    Push(c, c.ebx);  // 0026A114 push ebx
    CallAt(c, 0x00250340, 0x0026A11A);  // 0026A115 call 0x00250340
    c.esp = c.esp + 0x24u;  // 0026A11A add esp, 0x24
loc_0026A11D:
    c.edi = Pop(c);  // 0026A11D pop edi
    c.esi = Pop(c);  // 0026A11E pop esi
    c.ebx = Pop(c);  // 0026A11F pop ebx
    c.esp = c.ebp;  // 0026A120 mov esp, ebp
    c.ebp = Pop(c);  // 0026A122 pop ebp
    return Ret(c);  // 0026A123 ret
}

// Vehicle_Think (00271870): a vehicle's think: drive, path, physics, turret and touches
void Vehicle_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 00271870 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00271871 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00271875 push ebp
    c.ebp = R32(c.ebx + 0x248u);  // 00271876 mov ebp, [ebx+0x248]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x178u)))));  // 0027187C movsx eax, word ptr [ebp+0x178]
    Push(c, c.esi);  // 00271883 push esi
    c.esi = R32(c.eax * 4 + 0x950A28u);  // 00271884 mov esi, [eax*4+0x950A28]
    ua = uint32_t(R8(c.ebx + 0x297u)); ub = 0x2u;
    W32(c.esp + 0x10u, c.esi);  // 00271892 mov [esp+0x10], esi
    if (ua != ub) goto loc_002718B1;  // 00271896 jnz 0x002718B1
    c.eax = R32(0x95F684u);  // 00271898 mov eax, [0x0095F684]
    if (c.eax != 0) goto loc_002718B1;  // 0027189F jnz 0x002718B1
    c.ecx = R32(0x98540Cu);  // 002718A1 mov ecx, [0x0098540C]
    c.esi = Pop(c);  // 002718A7 pop esi
    c.ebp = Pop(c);  // 002718A8 pop ebp
    W32(c.ebx + 0x328u, c.ecx);  // 002718A9 mov [ebx+0x328], ecx
    c.ebx = Pop(c);  // 002718AF pop ebx
    return Ret(c);  // 002718B0 ret
loc_002718B1:
    Push(c, c.edi);  // 002718B1 push edi
    c.ecx = c.ebx;  // 002718B2 mov ecx, ebx
    CallAt(c, 0x0024BEC0, 0x002718B9);  // 002718B4 call 0x0024BEC0
    c.eax = 0u;  // 002718B9 xor eax, eax
    c.ecx = 0x14u;  // 002718BB mov ecx, 0x14
    c.edi = 0x988570u;  // 002718C0 mov edi, 0x988570
    x86_rep_stos(c, kernel::g_base, 4);  // 002718C5 rep stosd
    c.eax = R32(c.ebx + 0x1A0u);  // 002718C7 mov eax, [ebx+0x1A0]
    c.edx = 0u;  // 002718CD xor edx, edx
    if (c.eax == c.edx) goto loc_00271938;  // 002718D1 jz 0x00271938
    W32(c.ebp + 0x174u, c.eax);  // 002718D3 mov [ebp+0x174], eax
    c.ecx = R32(c.ebx + 0x1A0u);  // 002718D9 mov ecx, [ebx+0x1A0]
    c.eax = c.ecx;  // 002718DF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002718E1 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00271902;  // 002718EB jnl 0x00271902
    c.edi = c.ecx;  // 002718ED mov edi, ecx
    c.edi = c.edi >> 12u;  // 002718EF shr edi, 0x0C
    if (c.edi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_00271902;  // 002718F9 jnz 0x00271902
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002718FB mov edx, [eax*8+0x97A968]
loc_00271902:
    c.eax = R32(c.edx + 0x350u);  // 00271902 mov eax, [edx+0x350]
    if (int32_t(c.eax) > 0) goto loc_00271946;  // 0027190A jnle 0x00271946
    c.eax = c.ecx;  // 0027190C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027190E and eax, 0xFFF
    c.edi = 0u;  // 00271913 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00271931;  // 0027191A jnl 0x00271931
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0027191C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00271923 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00271931;  // 00271928 jnz 0x00271931
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0027192A mov edi, [eax*8+0x97A968]
loc_00271931:
    CallAt(c, 0x00260480, 0x00271936);  // 00271931 call 0x00260480
    goto loc_00271946;  // 00271936 jmp 0x00271946
loc_00271938:
    if (int32_t(R32(c.ebx + 0x350u)) <= int32_t(c.edx)) goto loc_00271946;  // 0027193E jle 0x00271946
    W32(c.ebp + 0x174u, c.edx);  // 00271940 mov [ebp+0x174], edx
loc_00271946:
    ua = uint32_t(R16(c.esi + 0x20u)); ub = 0x5u;
    c.esi = R32(c.esp + 0x18u);  // 0027194B mov esi, [esp+0x18]
    if (ua == ub) goto loc_00271975;  // 0027194F jz 0x00271975
    c.eax = uint32_t(R8(c.ebx + 0x297u));  // 00271951 movzx eax, byte ptr [ebx+0x297]
    c.eax = c.eax - 1u;  // 00271958 dec eax
    if (c.eax != 0) {  // 00271959 jz 0x0027196A
        c.eax = c.eax - 1u;  // 0027195B dec eax
        if (c.eax != 0) goto loc_00271975;  // 0027195C jnz 0x00271975
        Push(c, c.esi);  // 0027195E push esi
        Push(c, c.ebx);  // 0027195F push ebx
        CallAt(c, 0x002664A0, 0x00271965);  // 00271960 call 0x002664A0
        c.esp = c.esp + 0x8u;  // 00271965 add esp, 0x08
        goto loc_00271975;  // 00271968 jmp 0x00271975
    }
    Push(c, c.ebx);  // 0027196A push ebx
    c.eax = c.esi;  // 0027196B mov eax, esi
    CallAt(c, 0x00252530, 0x00271972);  // 0027196D call 0x00252530
    c.esp = c.esp + 0x4u;  // 00271972 add esp, 0x04
loc_00271975:
    c.edi = R32(c.esp + 0x14u);  // 00271975 mov edi, [esp+0x14]
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x20u)));  // 00271979 mov ax, word ptr [edi+0x20]
    if ((c.eax & 0xFFFF) != 0x1u) {  // 00271981 jz 0x00271989
        if ((c.eax & 0xFFFF) != 0x2u) goto loc_002719C3;  // 00271987 jnz 0x002719C3
    }
    Push(c, c.ebx);  // 00271989 push ebx
    CallAt(c, 0x002AE8F0, 0x0027198F);  // 0027198A call 0x002AE8F0
    if ((c.eax & 0xFF) != 0) {  // 00271991 jz 0x002719BC
        c.edx = R32(c.ebx + 0x248u);  // 00271993 mov edx, [ebx+0x248]
        c.eax = R32(c.edx + 0x300u);  // 00271999 mov eax, [edx+0x300]
        if (c.eax == 0) {  // 002719A1 jnz 0x002719B1
            Push(c, c.esi);  // 002719A3 push esi
            Push(c, 0x1u);  // 002719A4 push 0x01
            Push(c, c.ebx);  // 002719A6 push ebx
            CallAt(c, 0x0026A3C0, 0x002719AC);  // 002719A7 call 0x0026A3C0
            c.esp = c.esp + 0xCu;  // 002719AC add esp, 0x0C
            goto loc_002719C3;  // 002719AF jmp 0x002719C3
        }
        Push(c, c.ebx);  // 002719B1 push ebx
        c.ecx = c.edi;  // 002719B2 mov ecx, edi
        CallAt(c, 0x0025B8A0, 0x002719B9);  // 002719B4 call 0x0025B8A0
        c.esp = c.esp + 0x4u;  // 002719B9 add esp, 0x04
    }
    c.eax = c.ebx;  // 002719BC mov eax, ebx
    CallAt(c, 0x002511C0, 0x002719C3);  // 002719BE call 0x002511C0
loc_002719C3:
    if (uint32_t(R16(c.edi + 0x20u)) == 0x5u) goto loc_002719D8;  // 002719C8 jz 0x002719D8
    if (uint32_t(R8(c.ebx + 0x297u)) != 0x1u) goto loc_002719D8;  // 002719D1 jnz 0x002719D8
    CallAt(c, 0x0025D050, 0x002719D8);  // 002719D3 call 0x0025D050
loc_002719D8:
    if ((R32(c.ebx + 0x2A4u) & 0x400000u) == 0) {  // 002719E2 jnz 0x002719F9
        c.eax = c.ebp + 0xC0u;  // 002719E4 lea eax, [ebp+0xC0]
        c.ecx = c.eax + 0x20u;  // 002719EA lea ecx, [eax+0x20]
        Push(c, c.ecx);  // 002719ED push ecx
        Push(c, c.eax);  // 002719EE push eax
        c.eax = c.ebx;  // 002719EF mov eax, ebx
        CallAt(c, 0x00255220, 0x002719F6);  // 002719F1 call 0x00255220
        c.esp = c.esp + 0x8u;  // 002719F6 add esp, 0x08
    }
    Push(c, 0x0u);  // 002719F9 push 0x00
    c.ecx = c.ebx + 0x140u;  // 002719FB lea ecx, [ebx+0x140]
    Push(c, c.ebx);  // 00271A01 push ebx
    CallAt(c, 0x0025D230, 0x00271A07);  // 00271A02 call 0x0025D230
    c.esp = c.esp + 0x8u;  // 00271A07 add esp, 0x08
    c.edi = c.ebx;  // 00271A0A mov edi, ebx
    W32(c.ebp + 0x1ACu, 0x0u);  // 00271A0C mov dword ptr [ebp+0x1AC], 0x00
    CallAt(c, 0x0025C8D0, 0x00271A1B);  // 00271A16 call 0x0025C8D0
    ua = uint32_t(R8(c.ebx + 0x297u)); ub = 0x2u;
    c.edi = Pop(c);  // 00271A22 pop edi
    if (ua != ub) {  // 00271A23 jz 0x00271A30
        c.edx = R32(c.esp + 0x10u);  // 00271A25 mov edx, [esp+0x10]
        c.eax = R32(c.edx + 0x3Cu);  // 00271A29 mov eax, [edx+0x3C]
        if (c.eax == 0) goto loc_00271A3A;  // 00271A2E jz 0x00271A3A
    }
    Push(c, c.esi);  // 00271A30 push esi
    Push(c, c.ebx);  // 00271A31 push ebx
    CallAt(c, 0x00260810, 0x00271A37);  // 00271A32 call 0x00260810
    c.esp = c.esp + 0x8u;  // 00271A37 add esp, 0x08
loc_00271A3A:
    Push(c, c.ebx);  // 00271A3A push ebx
    CallAt(c, 0x00260B60, 0x00271A40);  // 00271A3B call 0x00260B60
    Push(c, c.esi);  // 00271A40 push esi
    Push(c, c.ebx);  // 00271A41 push ebx
    CallAt(c, 0x00270F90, 0x00271A47);  // 00271A42 call 0x00270F90
    Push(c, c.esi);  // 00271A47 push esi
    Push(c, c.ebx);  // 00271A48 push ebx
    CallAt(c, 0x00266B30, 0x00271A4E);  // 00271A49 call 0x00266B30
    c.eax = R32(c.ebx + 0x248u);  // 00271A4E mov eax, [ebx+0x248]
    LoadSS(c, 0, R32(c.eax + 0x1F0u));  // 00271A54 movss xmm0, dword ptr [eax+0x1F0]
    c.xmm[2] = X86Xmm{};  // 00271A5C xorps xmm2, xmm2
    c.esp = c.esp + 0x14u;  // 00271A5F add esp, 0x14
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00271AD4;  // 00271A65 jbe 0x00271AD4
    LoadSS(c, 1, R32(c.eax + 0x1F0u));  // 00271A67 movss xmm1, dword ptr [eax+0x1F0]
    LoadSS(c, 3, R32(c.eax + 0x1F4u));  // 00271A6F movss xmm3, dword ptr [eax+0x1F4]
    fa = c.xmm[3].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00271A7A cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00271A7E mulss xmm0, [0x0083EB4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00271A86 subss xmm1, xmm0
    W32(c.eax + 0x1F0u, c.xmm[1].u[0]);  // 00271A8A movss [eax+0x1F0], xmm1
    if (!(fa >= fb)) goto loc_00271ABC;  // 00271A92 jb 0x00271ABC
    LoadSS(c, 2, R32(0x83EB64u));  // 00271A94 movss xmm2, dword ptr [0x0083EB64]
    if (!(c.xmm[2].f[0] >= c.xmm[3].f[0])) goto loc_00271ABC;  // 00271A9F jb 0x00271ABC
    if (!(c.xmm[1].f[0] > F(0x83EBA4u))) goto loc_00271ABC;  // 00271AA8 jbe 0x00271ABC
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);  // 00271AAA mulss xmm0, [0x0083EBA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EAF8u);  // 00271AB2 mulss xmm0, [0x0083EAF8]
    goto loc_00271AC4;  // 00271ABA jmp 0x00271AC4
loc_00271ABC:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA0u);  // 00271ABC mulss xmm0, [0x0083EBA0]
loc_00271AC4:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x1F4u);  // 00271AC4 addss xmm0, [eax+0x1F4]
    W32(c.eax + 0x1F4u, c.xmm[0].u[0]);  // 00271ACC movss [eax+0x1F4], xmm0
loc_00271AD4:
    Push(c, c.esi);  // 00271AD4 push esi
    c.eax = c.ebx;  // 00271AD5 mov eax, ebx
    CallAt(c, 0x0024BD40, 0x00271ADC);  // 00271AD7 call 0x0024BD40
    Push(c, c.esi);  // 00271ADC push esi
    Push(c, c.ebx);  // 00271ADD push ebx
    CallAt(c, 0x00253ED0, 0x00271AE3);  // 00271ADE call 0x00253ED0
    c.esp = c.esp + 0xCu;  // 00271AE3 add esp, 0x0C
    c.eax = c.esi;  // 00271AE6 mov eax, esi
    CallAt(c, 0x00266650, 0x00271AED);  // 00271AE8 call 0x00266650
    c.eax = R32(c.esp + 0x10u);  // 00271AED mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax + 0x64u));  // 00271AF1 movss xmm0, dword ptr [eax+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00271AF6 mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00271AFE cvttss2si ecx, xmm0
    W32(c.ebx + 0xA4u, c.ecx);  // 00271B02 mov [ebx+0xA4], ecx
    c.edx = R32(0x98540Cu);  // 00271B08 mov edx, [0x0098540C]
    c.esi = Pop(c);  // 00271B0E pop esi
    c.edx = c.edx + 1u;  // 00271B0F inc edx
    c.ebp = Pop(c);  // 00271B10 pop ebp
    W32(c.ebx + 0x328u, c.edx);  // 00271B11 mov [ebx+0x328], edx
    c.ebx = Pop(c);  // 00271B17 pop ebx
    return Ret(c);  // 00271B18 ret
}

// ClientEndFrame (002723C0): a client's end of frame: turret use, vehicle, links, hints and state
void ClientEndFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 002723C0 sub esp, 0x10
    Push(c, c.ebx);  // 002723C3 push ebx
    Push(c, c.esi);  // 002723C4 push esi
    Push(c, c.edi);  // 002723C5 push edi
    c.edi = c.eax;  // 002723C6 mov edi, eax
    c.eax = R32(c.edi + 0x23Cu);  // 002723C8 mov eax, [edi+0x23C]
    c.ecx = R32(c.eax + 0xC0u);  // 002723CE mov ecx, [eax+0xC0]
    c.esi = 0x6000u;  // 002723D4 mov esi, 0x6000
    if ((c.esi & c.ecx) == 0) goto loc_0027240F;  // 002723DB jz 0x0027240F
    c.edx = R32(c.eax + 0x468u);  // 002723DD mov edx, [eax+0x468]
    c.ecx = c.edx;  // 002723E3 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002723E5 and ecx, 0xFFF
    c.eax = 0u;  // 002723EB xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0027240A;  // 002723F3 jnl 0x0027240A
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);  // 002723F5 mov ebx, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002723FC shr edx, 0x0C
    if (c.edx != c.ebx) goto loc_0027240A;  // 00272401 jnz 0x0027240A
    c.eax = R32(c.ecx * 8 + 0x97A968u);  // 00272403 mov eax, [ecx*8+0x97A968]
loc_0027240A:
    CallAt(c, 0x00272360, 0x0027240F);  // 0027240A call 0x00272360
loc_0027240F:
    c.eax = R32(c.edi + 0x23Cu);  // 0027240F mov eax, [edi+0x23C]
    ua = R32(c.eax + 0xC0u); ub = c.esi;
    c.eax = R32(0x954E0Cu);  // 0027241B mov eax, [0x00954E0C]
    if ((ua & ub) != 0) {  // 00272420 jz 0x0027242F
        if (c.eax != 0) goto loc_00272447;  // 00272424 jnz 0x00272447
        Push(c, 0x1u);  // 00272426 push 0x01
        Push(c, 0x82E058u);  // 00272428 push 0x82E058
        goto loc_0027243A;  // 0027242D jmp 0x0027243A
    }
    if (c.eax == 0) goto loc_00272447;  // 00272431 jz 0x00272447
    Push(c, 0x1u);  // 00272433 push 0x01
    Push(c, 0x82E098u);  // 00272435 push 0x82E098
loc_0027243A:
    Push(c, 0x834300u);  // 0027243A push 0x834300
    CallAt(c, 0x0029C030, 0x00272444);  // 0027243F call 0x0029C030
    c.esp = c.esp + 0xCu;  // 00272444 add esp, 0x0C
loc_00272447:
    c.ebx = R32(c.esp + 0x20u);  // 00272447 mov ebx, [esp+0x20]
    CallAt(c, 0x0024BB70, 0x00272450);  // 0027244B call 0x0024BB70
    c.eax = R32(c.edi + 0x23Cu);  // 00272450 mov eax, [edi+0x23C]
    c.ecx = R32(c.eax + 0x584u);  // 00272456 mov ecx, [eax+0x584]
    c.ebx = 0u;  // 0027245C xor ebx, ebx
    if (c.ecx != c.ebx) goto loc_00272501;  // 00272460 jnz 0x00272501
    if (R32(c.eax + 0x588u) != c.ebx) goto loc_00272501;  // 0027246C jnz 0x00272501
    if (R32(c.edi + 0x3CCu) != c.ebx) {  // 00272478 jz 0x002724C8
        c.edx = R32(c.eax + 0x100u);  // 0027247A mov edx, [eax+0x100]
        c.ecx = 0u;  // 00272480 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.edx) <= int32_t(c.ebx)) ? 1u : 0u);  // 00272484 setle cl
        c.ebx = c.edi;  // 00272487 mov ebx, edi
        c.ecx = c.ecx * 4 + 0x1u;  // 00272489 lea ecx, [ecx*4+0x01]
        W32(c.eax + 0x24u, c.ecx);  // 00272490 mov [eax+0x24], ecx
        CallAt(c, 0x002E38A0, 0x00272498);  // 00272493 call 0x002E38A0
        c.edx = R32(c.edi + 0x23Cu);  // 00272498 mov edx, [edi+0x23C]
        c.eax = R32(c.edi + 0x140u);  // 0027249E mov eax, [edi+0x140]
        W32(c.edx, c.eax);  // 002724A4 mov [edx], eax
        c.ecx = R32(c.edi + 0x23Cu);  // 002724A6 mov ecx, [edi+0x23C]
        c.edx = R32(c.edi + 0x144u);  // 002724AC mov edx, [edi+0x144]
        W32(c.ecx + 0x4u, c.edx);  // 002724B2 mov [ecx+0x04], edx
        c.eax = R32(c.edi + 0x23Cu);  // 002724B5 mov eax, [edi+0x23C]
        c.ecx = R32(c.edi + 0x148u);  // 002724BB mov ecx, [edi+0x148]
        W32(c.eax + 0x8u, c.ecx);  // 002724C1 mov [eax+0x08], ecx
        c.ebx = 0u;  // 002724C4 xor ebx, ebx
        goto loc_00272501;  // 002724C6 jmp 0x00272501
    }
    c.ecx = R32(c.eax + 0x24u);  // 002724C8 mov ecx, [eax+0x24]
    if (c.ecx == 0x1u) goto loc_002724FE;  // 002724CE jz 0x002724FE
    if (c.ecx == 0x5u) goto loc_002724FE;  // 002724D3 jz 0x002724FE
    c.xmm[0] = X86Xmm{};  // 002724D5 xorps xmm0, xmm0
    W32(c.eax + 0x610u, c.xmm[0].u[0]);  // 002724D8 movss [eax+0x610], xmm0
    c.edx = R32(c.edi + 0x23Cu);  // 002724E0 mov edx, [edi+0x23C]
    W32(c.edx + 0x60Cu, c.xmm[0].u[0]);  // 002724E6 movss [edx+0x60C], xmm0
    c.eax = R32(c.edi + 0x23Cu);  // 002724EE mov eax, [edi+0x23C]
    W32(c.eax + 0x608u, c.xmm[0].u[0]);  // 002724F4 movss [eax+0x608], xmm0
    goto loc_00272501;  // 002724FC jmp 0x00272501
loc_002724FE:
    W32(c.eax + 0x24u, R32(c.eax + 0x24u) - 1u);  // 002724FE dec [eax+0x24]
loc_00272501:
    c.ecx = R32(c.edi + 0x244u);  // 00272501 mov ecx, [edi+0x244]
    CallAt(c, 0x00200AD0, 0x0027250C);  // 00272507 call 0x00200AD0
    c.ecx = R32(c.edi + 0x23Cu);  // 0027250C mov ecx, [edi+0x23C]
    if (R32(c.ecx + 0x20u) == c.ebx) goto loc_00272533;  // 00272515 jz 0x00272533
    if (int32_t(R32(0x98540Cu)) <= int32_t(0x1F4u)) goto loc_00272533;  // 00272521 jle 0x00272533
    c.esi = c.edi;  // 00272523 mov esi, edi
    CallAt(c, 0x00263C00, 0x0027252A);  // 00272525 call 0x00263C00
    Push(c, c.edi);  // 0027252A push edi
    CallAt(c, 0x00267E10, 0x00272530);  // 0027252B call 0x00267E10
    c.esp = c.esp + 0x4u;  // 00272530 add esp, 0x04
loc_00272533:
    Push(c, c.edi);  // 00272533 push edi
    CallAt(c, 0x00253B30, 0x00272539);  // 00272534 call 0x00253B30
    c.eax = R32(c.edi + 0x23Cu);  // 00272539 mov eax, [edi+0x23C]
    c.edx = R32(0x98540Cu);  // 0027253F mov edx, [0x0098540C]
    c.esi = R32(c.eax + 0x590u);  // 00272545 mov esi, [eax+0x590]
    c.ecx = R32(c.edi + 0x10u);  // 0027254B mov ecx, [edi+0x10]
    c.edx = c.edx - c.esi;  // 0027254E sub edx, esi
    c.esp = c.esp + 0x4u;  // 00272550 add esp, 0x04
    if (int32_t(c.edx) > int32_t(0x3E8u)) {  // 00272559 jle 0x00272563
        c.ecx = c.ecx | 0x800u;  // 0027255B or ecx, 0x800
        goto loc_00272569;  // 00272561 jmp 0x00272569
    }
    c.ecx = c.ecx & 0xFFFFF7FFu;  // 00272563 and ecx, 0xFFFFF7FF
loc_00272569:
    W32(c.edi + 0x10u, c.ecx);  // 00272569 mov [edi+0x10], ecx
    c.ecx = R32(c.edi + 0x350u);  // 0027256C mov ecx, [edi+0x350]
    W32(c.eax + 0x100u, c.ecx);  // 00272572 mov [eax+0x100], ecx
    c.ecx = R32(c.edi + 0x23Cu);  // 00272578 mov ecx, [edi+0x23C]
    W8(c.edi + 0x1u, uint8_t((c.ebx & 0xFF)));  // 0027257E mov byte ptr [edi+0x01], bl
    c.edx = R32(c.ecx + 0x20u);  // 00272581 mov edx, [ecx+0x20]
    Push(c, c.edx);  // 00272584 push edx
    c.eax = c.edi;  // 00272585 mov eax, edi
    CallAt(c, 0x002BCDF0, 0x0027258C);  // 00272587 call 0x002BCDF0
    c.eax = R32(c.edi + 0x23Cu);  // 0027258C mov eax, [edi+0x23C]
    c.edx = R32(0x95F4D8u);  // 00272592 mov edx, [0x0095F4D8]
    c.ecx = R32(c.eax + 0x80u);  // 00272598 mov ecx, [eax+0x80]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0027259E mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx + 0x94u);  // 002725A1 mov edx, [ecx+0x94]
    c.esp = c.esp + 0x4u;  // 002725A7 add esp, 0x04
    if (c.edx != 0x1u) goto loc_002725CA;  // 002725AD jnz 0x002725CA
    c.ecx = R32(c.eax + 0x3Cu);  // 002725AF mov ecx, [eax+0x3C]
    if (c.ecx == c.ebx) goto loc_002725CA;  // 002725B4 jz 0x002725CA
    if (int32_t(c.ecx) >= int32_t(0xBB8u)) goto loc_002725CA;  // 002725BC jnl 0x002725CA
    Push(c, c.ebx);  // 002725BE push ebx
    Push(c, c.eax);  // 002725BF push eax
    Push(c, 0x7u);  // 002725C0 push 0x07
    Push(c, c.edi);  // 002725C2 push edi
    c.eax = 0u;  // 002725C3 xor eax, eax
    CallAt(c, 0x00214A90, 0x002725CA);  // 002725C5 call 0x00214A90
loc_002725CA:
    Push(c, c.ebp);  // 002725CA push ebp
    c.ebp = R32(c.edi + 0x23Cu);  // 002725CB mov ebp, [edi+0x23C]
    LoadSS(c, 0, R32(c.ebp));  // 002725D1 movss xmm0, dword ptr [ebp]
    LoadSS(c, 1, R32(c.ebp + 0xACu));  // 002725D6 movss xmm1, dword ptr [ebp+0xAC]
    c.edx = R32(c.ebp + 0xA0u);  // 002725DE mov edx, [ebp+0xA0]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002725E4 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 002725EA movss xmm0, dword ptr [ebp+0x04]
    Push(c, 0x41A00000u);  // 002725EF push 0x41A00000
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002725F4 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002725FA movss xmm0, dword ptr [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002725FF addss xmm1, xmm0
    Push(c, 0x41800000u);  // 00272603 push 0x41800000
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00272608 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x4Cu));  // 0027260E movss xmm1, dword ptr [ebp+0x4C]
    Push(c, c.edx);  // 00272613 push edx
    c.esi = c.esp + 0x20u;  // 00272614 lea esi, [esp+0x20]
    CallAt(c, 0x002D9CC0, 0x0027261D);  // 00272618 call 0x002D9CC0
    c.eax = R32(c.ebp + 0x600u);  // 0027261D mov eax, [ebp+0x600]
    Push(c, c.eax);  // 00272623 push eax
    c.ecx = c.esi;  // 00272624 mov ecx, esi
    Push(c, c.ecx);  // 00272626 push ecx
    CallAt(c, 0x00204640, 0x0027262C);  // 00272627 call 0x00204640
    W32(c.ebp + 0x4D0u, c.eax);  // 0027262C mov [ebp+0x4D0], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 00272632 mov ecx, [edi+0x23C]
    c.eax = R32(c.ecx + 0x4D0u);  // 00272638 mov eax, [ecx+0x4D0]
    c.esp = c.esp + 0x14u;  // 0027263E add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.ebp = Pop(c);  // 00272643 pop ebp
    if (ua != ub) {  // 00272644 jz 0x00272660
        c.eax = c.eax & 0x3Fu;  // 00272646 and eax, 0x3F
        c.edx = R32(c.eax * 4 + 0x985384u);  // 00272649 mov edx, [eax*4+0x985384]
        c.eax = R32(c.edx);  // 00272650 mov eax, [edx]
        c.eax = R32(c.eax + 0x224u);  // 00272652 mov eax, [eax+0x224]
        W32(c.ecx + 0x600u, c.eax);  // 00272658 mov [ecx+0x600], eax
        goto loc_00272666;  // 0027265E jmp 0x00272666
    }
    W32(c.ecx + 0x600u, c.ebx);  // 00272660 mov [ecx+0x600], ebx
loc_00272666:
    c.ecx = R32(c.edi + 0x23Cu);  // 00272666 mov ecx, [edi+0x23C]
    W32(c.ecx + 0x4D4u, c.ebx);  // 0027266C mov [ecx+0x4D4], ebx
    c.edi = R32(c.edi + 0x23Cu);  // 00272672 mov edi, [edi+0x23C]
    c.eax = R32(c.edi + 0x4D4u);  // 00272678 mov eax, [edi+0x4D4]
    if (c.eax != c.ebx) {  // 00272680 jz 0x0027269D
        c.eax = c.eax & 0x3Fu;  // 00272682 and eax, 0x3F
        c.esi = c.esp + 0xCu;  // 00272685 lea esi, [esp+0x0C]
        CallAt(c, 0x0024DAD0, 0x0027268E);  // 00272689 call 0x0024DAD0
        c.edx = R32(c.eax);  // 0027268E mov edx, [eax]
        W32(c.edi + 0x604u, c.edx);  // 00272690 mov [edi+0x604], edx
        c.edi = Pop(c);  // 00272696 pop edi
        c.esi = Pop(c);  // 00272697 pop esi
        c.ebx = Pop(c);  // 00272698 pop ebx
        c.esp = c.esp + 0x10u;  // 00272699 add esp, 0x10
        return Ret(c);  // 0027269C ret
    }
    W32(c.edi + 0x604u, c.ebx);  // 0027269D mov [edi+0x604], ebx
    c.edi = Pop(c);  // 002726A3 pop edi
    c.esi = Pop(c);  // 002726A4 pop esi
    c.ebx = Pop(c);  // 002726A5 pop ebx
    c.esp = c.esp + 0x10u;  // 002726A6 add esp, 0x10
    return Ret(c);  // 002726A9 ret
}
}  // namespace decomp

DECOMP_FUNC(00255220) { decomp::Vehicle_SetOriginAndAngles(ctx); }
DECOMP_FUNC(0025D230) { decomp::G_TouchEntitiesInBox(ctx); }
DECOMP_FUNC(0025E6E0) { decomp::fire_grenade(ctx); }
DECOMP_FUNC(00261AC0) { decomp::Vehicle_TraceGround(ctx); }
DECOMP_FUNC(00264B60) { decomp::FinishSpawningItem(ctx); }
DECOMP_FUNC(002650B0) { decomp::CanDamage(ctx); }
DECOMP_FUNC(00267660) { decomp::fire_projectile(ctx); }
DECOMP_FUNC(00269E30) { decomp::Vehicle_Touch(ctx); }
DECOMP_FUNC(00271870) { decomp::Vehicle_Think(ctx); }
DECOMP_FUNC(002723C0) { decomp::ClientEndFrame(ctx); }

// ---- a3 large ----
// Agent 3, the large functions of 0x1E0000 and above (300+ instructions), one at a time.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked in play and with hand-written cases (tools/decomp/tests/a3_large.h) and the branch search (autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Vehicle_UpdateTurretAim (00260B60): cdecl, the vehicle entity: its turret's aim at the target the vehicle info
// (+0x248) holds. With a target (+0x1C8) and health (+0x350) above 0, the aim point is the target entity's origin
// plus an offset (+0x1DC) or the fixed point (+0x1D0); the turret tag's world matrix (+0x2C4, 0x2E3780), the angles
// to the point in the turret's frame (normalized 0x297770, vectoangles 0x2A0850, AnglesToAxis 0x2A45B0, MatrixMultiply
// 0x2956B0, AxisToAngles 0x2A27F0, AnglesNormalize180 0x29A060), and the yaw and pitch (+0x290, +0x294) turned towards
// them at the def's rates (0x24C1D0) and clamped to its arcs (+0xB8..+0xC4).
// The aim state (+0x18C) is set to 2 while an angle is off by 2 or more and its turned angle stopped at 0, else steps
// down (2 to 1, 1 to 0); with both angles off by less than one degree it
// notifies 0x97A834 and, every fourth frame with a target entity, a sight trace from the barrel (G_SightTrace
// 0x2E9840) that is clear notifies 0x97A838. Without a target the state steps down (2 to 1, 1 to 0).
void Vehicle_UpdateTurretAim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00260B60 push ebp
    c.ebp = c.esp;  // 00260B61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00260B63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 00260B66 sub esp, 0x124
    Push(c, c.ebx);  // 00260B6C push ebx
    Push(c, c.esi);  // 00260B6D push esi
    c.esi = R32(c.ebp + 0x8u);  // 00260B6E mov esi, [ebp+0x08]
    c.ebx = R32(c.esi + 0x248u);  // 00260B71 mov ebx, [esi+0x248]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x178u)))));  // 00260B77 movsx eax, word ptr [ebx+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 00260B7E mov ecx, [eax*4+0x950A28]
    c.eax = R32(c.ebx + 0x1C8u);  // 00260B85 mov eax, [ebx+0x1C8]
    Push(c, c.edi);  // 00260B8B push edi
    c.edi = 0u;  // 00260B8C xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x7Cu, c.ecx);  // 00260B90 mov [esp+0x7C], ecx
    if (ua == ub) goto loc_002611AA;  // 00260B94 jz 0x002611AA
    if (int32_t(R32(c.esi + 0x350u)) <= int32_t(c.edi)) goto loc_002611AA;  // 00260BA0 jle 0x002611AA
    c.ecx = R32(c.ebx + 0x1CCu);  // 00260BA6 mov ecx, [ebx+0x1CC]
    ua = c.ecx; ub = c.edi;
    c.eax = c.ebx + 0x1CCu;  // 00260BAE lea eax, [ebx+0x1CC]
    if (ua == ub) {  // 00260BB4 jnz 0x00260BE0
        LoadSS(c, 0, R32(c.ebx + 0x1D0u));  // 00260BB6 movss xmm0, dword ptr [ebx+0x1D0]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00260BBE movss [esp+0x60], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x1D4u));  // 00260BC4 movss xmm0, dword ptr [ebx+0x1D4]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00260BCC movss [esp+0x64], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x1D8u));  // 00260BD2 movss xmm0, dword ptr [ebx+0x1D8]
        W32(c.esp + 0x5Cu, c.edi);  // 00260BDA mov [esp+0x5C], edi
        goto loc_00260C25;  // 00260BDE jmp 0x00260C25
    }
    CallAt(c, 0x00013860, 0x00260BE5);  // 00260BE0 call 0x00013860
    LoadSS(c, 0, R32(c.ebx + 0x1DCu));  // 00260BE5 movss xmm0, dword ptr [ebx+0x1DC]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x140u);  // 00260BED addss xmm0, [eax+0x140]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00260BF5 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1E0u));  // 00260BFB movss xmm0, dword ptr [ebx+0x1E0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x144u);  // 00260C03 addss xmm0, [eax+0x144]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00260C0B movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1E4u));  // 00260C11 movss xmm0, dword ptr [ebx+0x1E4]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x148u);  // 00260C19 addss xmm0, [eax+0x148]
    W32(c.esp + 0x5Cu, c.eax);  // 00260C21 mov [esp+0x5C], eax
loc_00260C25:
    c.eax = R32(c.ebx + 0x2C4u);  // 00260C25 mov eax, [ebx+0x2C4]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00260C2D movss [esp+0x68], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002611D1;  // 00260C33 jl 0x002611D1
    c.edx = c.esp + 0xC8u;  // 00260C39 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 00260C40 push edx
    Push(c, c.eax);  // 00260C41 push eax
    Push(c, c.esi);  // 00260C42 push esi
    CallAt(c, 0x002E3780, 0x00260C48);  // 00260C43 call 0x002E3780
    LoadSS(c, 0, R32(c.ebx + 0xE0u));  // 00260C48 movss xmm0, dword ptr [ebx+0xE0]
    c.ecx = R32(c.esi + 0x1A0u);  // 00260C50 mov ecx, [esi+0x1A0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00260C56 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xE4u));  // 00260C5C movss xmm0, dword ptr [ebx+0xE4]
    c.eax = c.esi + 0x1A0u;  // 00260C64 lea eax, [esi+0x1A0]
    c.esp = c.esp + 0xCu;  // 00260C6A add esp, 0x0C
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00260C6F movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xE8u));  // 00260C75 movss xmm0, dword ptr [ebx+0xE8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00260C7D movss [esp+0x18], xmm0
    if (ua == ub) goto loc_00260D43;  // 00260C83 jz 0x00260D43
    CallAt(c, 0x00013860, 0x00260C8E);  // 00260C89 call 0x00013860
    W32(c.esp + 0x3Cu, c.eax);  // 00260C8E mov [esp+0x3C], eax
    c.eax = R32(c.eax + 0x23Cu);  // 00260C92 mov eax, [eax+0x23C]
    if ((R32(c.eax + 0xC0u) & 0x200000u) != 0) goto loc_00260CBB;  // 00260CA2 jnz 0x00260CBB
    c.ecx = R32(c.esp + 0x7Cu);  // 00260CA4 mov ecx, [esp+0x7C]
    if (R32(c.ecx + 0x3Cu) != c.edi) goto loc_00260CBB;  // 00260CAB jnz 0x00260CBB
    LoadSS(c, 0, R32(c.eax + 0xA0u));  // 00260CAD movss xmm0, dword ptr [eax+0xA0]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00260CB5 movss [esp+0x14], xmm0
loc_00260CBB:
    LoadSS(c, 0, R32(c.ebx + 0x1D0u));  // 00260CBB movss xmm0, dword ptr [ebx+0x1D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xF8u);  // 00260CC3 subss xmm0, [esp+0xF8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00260CCC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1D4u));  // 00260CD2 movss xmm0, dword ptr [ebx+0x1D4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 00260CDA subss xmm0, [esp+0xFC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00260CE3 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1D8u));  // 00260CE9 movss xmm0, dword ptr [ebx+0x1D8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x100u);  // 00260CF1 subss xmm0, [esp+0x100]
    c.esi = c.esp + 0x20u;  // 00260CFA lea esi, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00260CFE movss [esp+0x28], xmm0
    CallAt(c, 0x00297770, 0x00260D09);  // 00260D04 call 0x00297770
    c.edi = c.esp + 0x40u;  // 00260D09 lea edi, [esp+0x40]
    CallAt(c, 0x002A0850, 0x00260D12);  // 00260D0D call 0x002A0850
    c.edx = R32(c.esp + 0x3Cu);  // 00260D12 mov edx, [esp+0x3C]
    c.eax = R32(c.edx + 0x23Cu);  // 00260D16 mov eax, [edx+0x23C]
    LoadSS(c, 0, R32(c.eax + 0xA0u));  // 00260D1C movss xmm0, dword ptr [eax+0xA0]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00260D24 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 00260D2A movss xmm0, dword ptr [eax+0x9C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00260D32 movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00260D38 xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00260D3B movss [esp+0x48], xmm0
    goto loc_00260D94;  // 00260D41 jmp 0x00260D94
loc_00260D43:
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00260D43 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xF8u);  // 00260D49 subss xmm0, [esp+0xF8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00260D52 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00260D58 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 00260D5E subss xmm0, [esp+0xFC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00260D67 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00260D6D movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x100u);  // 00260D73 subss xmm0, [esp+0x100]
    c.esi = c.esp + 0x20u;  // 00260D7C lea esi, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00260D80 movss [esp+0x28], xmm0
    CallAt(c, 0x00297770, 0x00260D8B);  // 00260D86 call 0x00297770
    c.edi = c.esp + 0x40u;  // 00260D8B lea edi, [esp+0x40]
    CallAt(c, 0x002A0850, 0x00260D94);  // 00260D8F call 0x002A0850
loc_00260D94:
    c.eax = c.esp + 0x10Cu;  // 00260D94 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 00260D9B push eax
    c.eax = c.esp + 0x44u;  // 00260D9C lea eax, [esp+0x44]
    CallAt(c, 0x002A45B0, 0x00260DA5);  // 00260DA0 call 0x002A45B0
    c.ecx = c.esp + 0x84u;  // 00260DA5 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 00260DAC push ecx
    c.eax = c.esp + 0x18u;  // 00260DAD lea eax, [esp+0x18]
    CallAt(c, 0x002A45B0, 0x00260DB6);  // 00260DB1 call 0x002A45B0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 00260DB6 movss xmm0, dword ptr [esp+0x88]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00260DBF movss [esp+0xAC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 00260DC8 movss xmm0, dword ptr [esp+0x94]
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00260DD1 movss [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 00260DDA movss xmm0, dword ptr [esp+0xA0]
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00260DE3 movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00260DEC movss xmm0, dword ptr [esp+0x8C]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00260DF5 movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 00260DFE movss xmm0, dword ptr [esp+0x98]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00260E07 movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 00260E10 movss xmm0, dword ptr [esp+0xA4]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00260E19 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 00260E22 movss xmm0, dword ptr [esp+0x90]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00260E2B movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 00260E34 movss xmm0, dword ptr [esp+0x9C]
    c.edx = c.esp + 0x114u;  // 00260E3D lea edx, [esp+0x114]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00260E44 movss [esp+0xC8], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 00260E4D movss xmm0, dword ptr [esp+0xA8]
    Push(c, c.edx);  // 00260E56 push edx
    c.edx = c.esp + 0x8Cu;  // 00260E57 lea edx, [esp+0x8C]
    c.eax = c.esp + 0xB0u;  // 00260E5E lea eax, [esp+0xB0]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00260E65 movss [esp+0xD0], xmm0
    CallAt(c, 0x002956B0, 0x00260E73);  // 00260E6E call 0x002956B0
    c.eax = c.esp + 0x4Cu;  // 00260E73 lea eax, [esp+0x4C]
    c.ecx = c.edx;  // 00260E77 mov ecx, edx
    CallAt(c, 0x002A27F0, 0x00260E7E);  // 00260E79 call 0x002A27F0
    c.eax = R32(c.ebx + 0x290u);  // 00260E7E mov eax, [ebx+0x290]
    c.xmm[0] = X86Xmm{};  // 00260E84 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00260E87 movss xmm1, dword ptr [esp+0x54]
    c.esi = c.ebx + 0x260u;  // 00260E8D lea esi, [ebx+0x260]
    W32(c.esi, c.eax);  // 00260E93 mov [esi], eax
    c.ecx = R32(c.ebx + 0x294u);  // 00260E95 mov ecx, [ebx+0x294]
    W32(c.ebx + 0x264u, c.ecx);  // 00260E9B mov [ebx+0x264], ecx
    W32(c.ebx + 0x268u, c.xmm[0].u[0]);  // 00260EA1 movss [ebx+0x268], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00260EA9 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00260EAF movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00260EB5 movss xmm1, dword ptr [esp+0x50]
    c.edx = c.esp + 0x1Cu;  // 00260EBB lea edx, [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00260EBF movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00260EC5 movss [esp+0x20], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00260ECB movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00260ED1 movaps xmm0, [esp+0x1C]
    Push(c, c.edx);  // 00260ED6 push edx
    c.edi = c.esp + 0x30u;  // 00260ED7 lea edi, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00260EDB movaps [esp+0x30], xmm0
    CallAt(c, 0x0029A060, 0x00260EE5);  // 00260EE0 call 0x0029A060
    x87_push(c, double(F(c.esp + 0x20u)));  // 00260EE5 fld [esp+0x20]
    c.ecx = R32(c.esp + 0x8Cu);  // 00260EE9 mov ecx, [esp+0x8C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00260EF0 fabs
    c.eax = R32(c.ecx + 0xC8u);  // 00260EF2 mov eax, [ecx+0xC8]
    FstpF(c, c.esp + 0x4Cu);  // 00260EF8 fstp [esp+0x4C]
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00260EFC fld [esp+0x4C]
    LoadSS(c, 1, R32(c.esi));  // 00260F00 movss xmm1, dword ptr [esi]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00260F04 movss xmm0, dword ptr [esp+0x50]
    FstpF(c, c.esp + 0x20u);  // 00260F0A fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00260F0E fld [esp+0x24]
    Push(c, c.eax);  // 00260F12 push eax
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00260F13 fabs
    FstpF(c, c.esp + 0x50u);  // 00260F15 fstp [esp+0x50]
    x87_push(c, double(F(c.esp + 0x50u)));  // 00260F19 fld [esp+0x50]
    FstpF(c, c.esp + 0x28u);  // 00260F1D fstp [esp+0x28]
    CallAt(c, 0x0024C1D0, 0x00260F26);  // 00260F21 call 0x0024C1D0
    W32(c.ebx + 0x290u, c.xmm[0].u[0]);  // 00260F26 movss [ebx+0x290], xmm0
    c.edx = R32(c.ecx + 0xC8u);  // 00260F2E mov edx, [ecx+0xC8]
    LoadSS(c, 1, R32(c.ebx + 0x264u));  // 00260F34 movss xmm1, dword ptr [ebx+0x264]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00260F3C movss xmm0, dword ptr [esp+0x58]
    c.esi = c.ebx + 0x290u;  // 00260F42 lea esi, [ebx+0x290]
    Push(c, c.edx);  // 00260F48 push edx
    CallAt(c, 0x0024C1D0, 0x00260F4E);  // 00260F49 call 0x0024C1D0
    c.esp = c.esp + 0x18u;  // 00260F4E add esp, 0x18
    W32(c.ebx + 0x294u, c.xmm[0].u[0]);  // 00260F51 movss [ebx+0x294], xmm0
    LoadSS(c, 1, R32(c.esi));  // 00260F59 movss xmm1, dword ptr [esi]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00260F5D movss [esp+0x20], xmm1
    c.xmm[1] = X86Xmm{};  // 00260F63 xorps xmm1, xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00260F66 movss [esp+0x24], xmm0
    c.xmm[0] = c.xmm[1];  // 00260F6C movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xC0u);  // 00260F6F subss xmm0, [ecx+0xC0]
    fa = c.xmm[0].f[0]; fb = F(c.esi);
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00260F7A movss [esp+0x28], xmm1
    if (fa > fb) goto loc_00260F9D;  // 00260F80 jnbe 0x00260F9D
    LoadSS(c, 0, R32(c.esi));  // 00260F82 movss xmm0, dword ptr [esi]
    if (c.xmm[0].f[0] > F(c.ecx + 0xC4u)) {  // 00260F8D jbe 0x00260F99
        LoadSS(c, 0, R32(c.ecx + 0xC4u));  // 00260F8F movss xmm0, dword ptr [ecx+0xC4]
        goto loc_00260F9D;  // 00260F97 jmp 0x00260F9D
    }
    LoadSS(c, 0, R32(c.esi));  // 00260F99 movss xmm0, dword ptr [esi]
loc_00260F9D:
    W32(c.esi, c.xmm[0].u[0]);  // 00260F9D movss [esi], xmm0
    c.xmm[0] = c.xmm[1];  // 00260FA1 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0xBCu);  // 00260FA4 subss xmm0, [ecx+0xBC]
    if (c.xmm[0].f[0] > F(c.ebx + 0x294u)) goto loc_00260FD8;  // 00260FB3 jnbe 0x00260FD8
    LoadSS(c, 0, R32(c.ebx + 0x294u));  // 00260FB5 movss xmm0, dword ptr [ebx+0x294]
    if (c.xmm[0].f[0] > F(c.ecx + 0xB8u)) {  // 00260FC4 jbe 0x00260FD0
        LoadSS(c, 0, R32(c.ecx + 0xB8u));  // 00260FC6 movss xmm0, dword ptr [ecx+0xB8]
        goto loc_00260FD8;  // 00260FCE jmp 0x00260FD8
    }
    LoadSS(c, 0, R32(c.ebx + 0x294u));  // 00260FD0 movss xmm0, dword ptr [ebx+0x294]
loc_00260FD8:
    c.eax = c.esp + 0x20u;  // 00260FD8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00260FDC push eax
    c.edi = c.eax;  // 00260FDD mov edi, eax
    W32(c.ebx + 0x294u, c.xmm[0].u[0]);  // 00260FDF movss [ebx+0x294], xmm0
    CallAt(c, 0x0029A060, 0x00260FEC);  // 00260FE7 call 0x0029A060
    LoadSS(c, 0, R32(0x83EBA8u));  // 00260FEC movss xmm0, dword ptr [0x0083EBA8]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00260FF4 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00260FFA movss xmm2, dword ptr [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00261000 add esp, 0x04
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 00261006 jnbe 0x0026101B
        LoadSS(c, 3, R32(c.esp + 0x20u));  // 00261008 movss xmm3, dword ptr [esp+0x20]
        SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], F(0x83EAFCu)));  // 00261015 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00261033;  // 00261019 jnp 0x00261033
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0026103F;  // 0026101E jnbe 0x0026103F
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00261020 movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0026102D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026103F;  // 00261031 jp 0x0026103F
loc_00261033:
    W32(c.ebx + 0x18Cu, 0x2u);  // 00261033 mov dword ptr [ebx+0x18C], 0x02
    goto loc_00261065;  // 0026103D jmp 0x00261065
loc_0026103F:
    c.eax = R32(c.ebx + 0x18Cu);  // 0026103F mov eax, [ebx+0x18C]
    if (c.eax == 0x2u) {  // 00261048 jnz 0x00261056
        W32(c.ebx + 0x18Cu, 0x1u);  // 0026104A mov dword ptr [ebx+0x18C], 0x01
        goto loc_00261065;  // 00261054 jmp 0x00261065
    }
    if (c.eax != 0x1u) goto loc_00261065;  // 00261059 jnz 0x00261065
    W32(c.ebx + 0x18Cu, 0x0u);  // 0026105B mov dword ptr [ebx+0x18C], 0x00
loc_00261065:
    LoadSS(c, 0, R32(0x83EB20u));  // 00261065 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002611D1;  // 00261070 jbe 0x002611D1
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002611D1;  // 00261079 jbe 0x002611D1
    c.ecx = R32(0x97A834u);  // 0026107F mov ecx, [0x0097A834]
    c.esi = R32(c.ebp + 0x8u);  // 00261085 mov esi, [ebp+0x08]
    Push(c, c.ecx);  // 00261088 push ecx
    CallAt(c, 0x002B75C0, 0x0026108E);  // 00261089 call 0x002B75C0
    c.eax = R32(c.esp + 0x5Cu);  // 0026108E mov eax, [esp+0x5C]
    if (c.eax == 0) goto loc_002611D1;  // 00261094 jz 0x002611D1
    c.ecx = R32(0x947B0Cu);  // 0026109A mov ecx, [0x00947B0C]
    c.edx = c.esi;  // 002610A0 mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002610A2 sar edx, 0x05
    c.edx = c.edx + c.ecx;  // 002610A5 add edx, ecx
    if (((c.edx & 0xFF) & 0x3u) == 0) goto loc_002611D1;  // 002610AA jz 0x002611D1
    c.eax = R32(0x82E290u);  // 002610B0 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002610B5 mov ecx, [0x0082E294]
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 002610BB movss xmm1, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002610C1 movss xmm0, dword ptr [esp+0x60]
    c.edi = R32(0x82E29Cu);  // 002610C7 mov edi, [0x0082E29C]
    c.edx = R32(0x82E298u);  // 002610CD mov edx, [0x0082E298]
    W32(c.esp + 0x40u, c.eax);  // 002610D3 mov [esp+0x40], eax
    W32(c.esp + 0x20u, c.eax);  // 002610D7 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x5Cu);  // 002610DB mov eax, [esp+0x5C]
    c.eax = R32(c.eax + 0x224u);  // 002610DF mov eax, [eax+0x224]
    Push(c, 0x0u);  // 002610E5 push 0x00
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002610E7 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 002610ED movss xmm1, dword ptr [esp+0x68]
    Push(c, 0x1u);  // 002610F3 push 0x01
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002610F5 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x108u));  // 002610FB movss xmm1, dword ptr [esp+0x108]
    Push(c, c.eax);  // 00261104 push eax
    W32(c.esp + 0x50u, c.ecx);  // 00261105 mov [esp+0x50], ecx
    W32(c.esp + 0x30u, c.ecx);  // 00261109 mov [esp+0x30], ecx
    c.ecx = R32(c.esi + 0x224u);  // 0026110D mov ecx, [esi+0x224]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00261113 movss [esp+0x28], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00261119 movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026111F movaps xmm0, [esp+0x1C]
    Push(c, c.ecx);  // 00261124 push ecx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00261125 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10Cu));  // 0026112B movss xmm1, dword ptr [esp+0x10C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261134 movaps [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x108u));  // 00261139 movss xmm0, dword ptr [esp+0x108]
    c.ecx = c.esp + 0x30u;  // 00261142 lea ecx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00261146 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0026114C movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00261152 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00261158 movaps xmm0, [esp+0x20]
    c.esi = c.ebx + 0x2F4u;  // 0026115D lea esi, [ebx+0x2F4]
    Push(c, c.ecx);  // 00261163 push ecx
    W32(c.esp + 0x60u, c.edi);  // 00261164 mov [esp+0x60], edi
    W32(c.esp + 0x40u, c.edi);  // 00261168 mov [esp+0x40], edi
    Push(c, c.esi);  // 0026116C push esi
    c.eax = c.esp + 0x78u;  // 0026116D lea eax, [esp+0x78]
    c.ebx = c.esp + 0x58u;  // 00261171 lea ebx, [esp+0x58]
    c.edi = c.esp + 0x28u;  // 00261175 lea edi, [esp+0x28]
    W32(c.esp + 0x60u, c.edx);  // 00261179 mov [esp+0x60], edx
    W32(c.esp + 0x40u, c.edx);  // 0026117D mov [esp+0x40], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00261181 movaps [esp+0x28], xmm0
    CallAt(c, 0x002E9840, 0x0026118B);  // 00261186 call 0x002E9840
    c.eax = R32(c.esi);  // 0026118B mov eax, [esi]
    c.esp = c.esp + 0x18u;  // 0026118D add esp, 0x18
    if (c.eax != 0) goto loc_002611D1;  // 00261192 jnz 0x002611D1
    c.edx = R32(0x97A838u);  // 00261194 mov edx, [0x0097A838]
    c.esi = R32(c.ebp + 0x8u);  // 0026119A mov esi, [ebp+0x08]
    Push(c, c.edx);  // 0026119D push edx
    CallAt(c, 0x002B75C0, 0x002611A3);  // 0026119E call 0x002B75C0
    c.edi = Pop(c);  // 002611A3 pop edi
    c.esi = Pop(c);  // 002611A4 pop esi
    c.ebx = Pop(c);  // 002611A5 pop ebx
    c.esp = c.ebp;  // 002611A6 mov esp, ebp
    c.ebp = Pop(c);  // 002611A8 pop ebp
    return Ret(c);  // 002611A9 ret
loc_002611AA:
    c.eax = R32(c.ebx + 0x18Cu);  // 002611AA mov eax, [ebx+0x18C]
    if (c.eax == 0x2u) {  // 002611B3 jnz 0x002611C6
        W32(c.ebx + 0x18Cu, 0x1u);  // 002611B5 mov dword ptr [ebx+0x18C], 0x01
        c.edi = Pop(c);  // 002611BF pop edi
        c.esi = Pop(c);  // 002611C0 pop esi
        c.ebx = Pop(c);  // 002611C1 pop ebx
        c.esp = c.ebp;  // 002611C2 mov esp, ebp
        c.ebp = Pop(c);  // 002611C4 pop ebp
        return Ret(c);  // 002611C5 ret
    }
    if (c.eax != 0x1u) goto loc_002611D1;  // 002611C9 jnz 0x002611D1
    W32(c.ebx + 0x18Cu, c.edi);  // 002611CB mov [ebx+0x18C], edi
loc_002611D1:
    c.edi = Pop(c);  // 002611D1 pop edi
    c.esi = Pop(c);  // 002611D2 pop esi
    c.ebx = Pop(c);  // 002611D3 pop ebx
    c.esp = c.ebp;  // 002611D4 mov esp, ebp
    c.ebp = Pop(c);  // 002611D6 pop ebp
    return Ret(c);  // 002611D7 ret
}
}  // namespace decomp

DECOMP_FUNC(00260B60) { decomp::Vehicle_UpdateTurretAim(ctx); }

namespace decomp {
// Vehicle_UpdateEngineSound (00266650): EAX the frame time (ms), EBX the vehicle entity, its info at +0x248 and its
// def from the table at 0x950A28. The engine's two levels (+0x23C idle, +0x240 drive) move by the frame time: with no
// driver (+0x1A0 = 0) both fall to 0; with one, a slow vehicle (+0x2FC below 1, speed +0x110 under 1) eases them to
// 1 and 0 (0x249F00), else the idle falls to 0 and the drive rises to 1. While the def's sound is on (+0x200) each
// level's loop (+0x20C, +0x210: the def's effects 0x1B and 0x1D, 0x1C and 0x1E with +0x238 set; FXCmd_Type8
// 0x2A5EE0) is started and given its level (0x296B80) while the level is not 0, else stopped (0x29B620) and set to
// -1. Then the turret turning loop (+0x214, effect 0x22) while the aim state (+0x18C) is 2, the turret stop
// (+0x218, effect 0x23) at 1, and a pending one-shot (+0x330, effect 0x27, value +0x334).
void Vehicle_UpdateEngineSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00266650 sub esp, 0x10
    Push(c, c.ebp);  // 00266653 push ebp
    Push(c, c.esi);  // 00266654 push esi
    Push(c, c.edi);  // 00266655 push edi
    c.edi = R32(c.ebx + 0x248u);  // 00266656 mov edi, [ebx+0x248]
    c.esi = c.eax;  // 0026665C mov esi, eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x178u)))));  // 0026665E movsx eax, word ptr [edi+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 00266665 mov ecx, [eax*4+0x950A28]
    c.eax = R32(c.ebx + 0x1A0u);  // 0026666C mov eax, [ebx+0x1A0]
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 00266674 mov [esp+0x0C], ecx
    W8(c.ebx + 0x1u, uint8_t(0x0u));  // 00266678 mov byte ptr [ebx+0x01], 0x00
    if (ua != 0) goto loc_00266775;  // 0026667C jnz 0x00266775
    c.xmm[3] = X86Xmm{};  // 00266682 xorps xmm3, xmm3
    LoadSS(c, 4, R32(c.edi + 0x23Cu));  // 00266685 movss xmm4, dword ptr [edi+0x23C]
    LoadSS(c, 5, R32(0x83100Cu));  // 0026668D movss xmm5, dword ptr [0x0083100C]
    c.xmm[2] = c.xmm[3];  // 00266695 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00266698 subss xmm2, xmm4
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0026669C movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002666A2 fld [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 002666A6 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002666AA mulss xmm0, [0x0083EB4C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002666B2 fabs
    FstpF(c, c.esp + 0x10u);  // 002666B4 fstp [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 002666B8 movaps xmm1, xmm0
    x87_push(c, double(F(0x83EB88u)));  // 002666BB fld [0x0083EB88]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002666C1 mulss xmm1, xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002666C5 fld [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 002666C9 mulss xmm1, xmm5
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002666CD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002666CF fstp st0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002666D1 movss [esp+0x14], xmm1
    if (da > db) {  // 002666D7 jbe 0x002666FD
        x87_push(c, double(F(c.esp + 0x14u)));  // 002666D9 fld [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 002666DD addss xmm1, xmm4
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002666E1 fabs
        FstpF(c, c.esp + 0x14u);  // 002666E3 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002666E7 fld [esp+0x14]
        FstpF(c, c.esp + 0x14u);  // 002666EB fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002666EF fld [esp+0x10]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002666F3 fld [esp+0x14]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002666F7 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002666F9 fstp st0
        if (!(da > db)) goto loc_00266700;  // 002666FB jbe 0x00266700
    }
    c.xmm[1] = c.xmm[3];  // 002666FD movaps xmm1, xmm3
loc_00266700:
    LoadSS(c, 2, R32(c.edi + 0x240u));  // 00266700 movss xmm2, dword ptr [edi+0x240]
    W32(c.edi + 0x23Cu, c.xmm[1].u[0]);  // 00266708 movss [edi+0x23C], xmm1
    c.xmm[1] = c.xmm[3];  // 00266710 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00266713 subss xmm1, xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00266717 movss [esp+0x14], xmm1
    x87_push(c, double(F(c.esp + 0x14u)));  // 0026671D fld [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00266721 mulss xmm0, xmm1
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00266725 fabs
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 00266727 mulss xmm0, xmm5
    FstpF(c, c.esp + 0x10u);  // 0026672B fstp [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0026672F movss [esp+0x18], xmm0
    x87_push(c, double(F(0x83EB88u)));  // 00266735 fld [0x0083EB88]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026673B fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026673F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00266741 fstp st0
    if (da > db) {  // 00266743 jbe 0x0026676D
        x87_push(c, double(F(c.esp + 0x18u)));  // 00266745 fld [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00266749 addss xmm0, xmm2
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0026674D fabs
        FstpF(c, c.esp + 0x18u);  // 0026674F fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x18u)));  // 00266753 fld [esp+0x18]
        FstpF(c, c.esp + 0x18u);  // 00266757 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x10u)));  // 0026675B fld [esp+0x10]
        x87_push(c, double(F(c.esp + 0x18u)));  // 0026675F fld [esp+0x18]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00266763 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00266765 fstp st0
        if (!(da > db)) goto loc_00266918;  // 00266767 jbe 0x00266918
    }
    c.xmm[0] = c.xmm[3];  // 0026676D movaps xmm0, xmm3
    goto loc_00266918;  // 00266770 jmp 0x00266918
loc_00266775:
    LoadSS(c, 6, R32(0x83EB20u));  // 00266775 movss xmm6, dword ptr [0x0083EB20]
    if (c.xmm[6].f[0] > F(c.ebx + 0x2FCu)) {  // 00266784 jbe 0x0026682B
        LoadSS(c, 2, R32(c.edi + 0x110u));  // 0026678A movss xmm2, dword ptr [edi+0x110]
        LoadSS(c, 1, R32(c.edi + 0x114u));  // 00266792 movss xmm1, dword ptr [edi+0x114]
        LoadSS(c, 0, R32(c.edi + 0x118u));  // 0026679A movss xmm0, dword ptr [edi+0x118]
        c.xmm[3] = c.xmm[2];  // 002667A2 movaps xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002667A5 mulss xmm3, xmm2
        c.xmm[2] = c.xmm[1];  // 002667A9 movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002667AC mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 002667B0 movaps xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002667B3 addss xmm3, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002667B7 mulss xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002667BB addss xmm3, xmm1
        W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002667BF movss [esp+0x18], xmm3
        x87_push(c, double(F(c.esp + 0x18u)));  // 002667C5 fld [esp+0x18]
        CallAt(c, 0x0033ACF4, 0x002667CE);  // 002667C9 call 0x0033ACF4
        FstpF(c, c.esp + 0x18u);  // 002667CE fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x18u)));  // 002667D2 fld [esp+0x18]
        x87_push(c, double(F(0x83EB20u)));  // 002667D6 fld [0x0083EB20]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002667DC fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002667DE fstp st0
        if (da > db) {  // 002667E0 jbe 0x00266823
            LoadSS(c, 3, R32(c.edi + 0x23Cu));  // 002667E2 movss xmm3, dword ptr [edi+0x23C]
            LoadSS(c, 0, R32(0x83EB20u));  // 002667EA movss xmm0, dword ptr [0x0083EB20]
            Push(c, c.esi);  // 002667F2 push esi
            Push(c, 0x40800000u);  // 002667F3 push 0x40800000
            CallAt(c, 0x00249F00, 0x002667FD);  // 002667F8 call 0x00249F00
            LoadSS(c, 3, R32(c.edi + 0x240u));  // 002667FD movss xmm3, dword ptr [edi+0x240]
            Push(c, c.esi);  // 00266805 push esi
            W32(c.edi + 0x23Cu, c.xmm[0].u[0]);  // 00266806 movss [edi+0x23C], xmm0
            c.xmm[0] = X86Xmm{};  // 0026680E xorps xmm0, xmm0
            Push(c, 0x40800000u);  // 00266811 push 0x40800000
            CallAt(c, 0x00249F00, 0x0026681B);  // 00266816 call 0x00249F00
            c.esp = c.esp + 0x10u;  // 0026681B add esp, 0x10
            goto loc_00266915;  // 0026681E jmp 0x00266915
        }
        LoadSS(c, 6, R32(0x83EB20u));  // 00266823 movss xmm6, dword ptr [0x0083EB20]
    }
    c.xmm[4] = X86Xmm{};  // 0026682B xorps xmm4, xmm4
    LoadSS(c, 3, R32(c.edi + 0x23Cu));  // 0026682E movss xmm3, dword ptr [edi+0x23C]
    LoadSS(c, 5, R32(0x83100Cu));  // 00266836 movss xmm5, dword ptr [0x0083100C]
    c.xmm[2] = c.xmm[4];  // 0026683E movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 00266841 subss xmm2, xmm3
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00266845 movss [esp+0x18], xmm2
    x87_push(c, double(F(c.esp + 0x18u)));  // 0026684B fld [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0026684F cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00266853 mulss xmm0, [0x0083EB4C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0026685B fabs
    FstpF(c, c.esp + 0x10u);  // 0026685D fstp [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 00266861 movaps xmm1, xmm0
    x87_push(c, double(F(0x83EB88u)));  // 00266864 fld [0x0083EB88]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0026686A mulss xmm1, xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 0026686E fld [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 00266872 mulss xmm1, xmm5
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00266876 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00266878 fstp st0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0026687A movss [esp+0x14], xmm1
    if (da > db) {  // 00266880 jbe 0x002668A6
        x87_push(c, double(F(c.esp + 0x14u)));  // 00266882 fld [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 00266886 addss xmm1, xmm3
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0026688A fabs
        FstpF(c, c.esp + 0x18u);  // 0026688C fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x18u)));  // 00266890 fld [esp+0x18]
        FstpF(c, c.esp + 0x18u);  // 00266894 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x10u)));  // 00266898 fld [esp+0x10]
        x87_push(c, double(F(c.esp + 0x18u)));  // 0026689C fld [esp+0x18]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002668A0 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002668A2 fstp st0
        if (!(da > db)) goto loc_002668A9;  // 002668A4 jbe 0x002668A9
    }
    c.xmm[1] = c.xmm[4];  // 002668A6 movaps xmm1, xmm4
loc_002668A9:
    LoadSS(c, 2, R32(c.edi + 0x240u));  // 002668A9 movss xmm2, dword ptr [edi+0x240]
    W32(c.edi + 0x23Cu, c.xmm[1].u[0]);  // 002668B1 movss [edi+0x23C], xmm1
    c.xmm[1] = c.xmm[6];  // 002668B9 movaps xmm1, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002668BC subss xmm1, xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002668C0 movss [esp+0x18], xmm1
    x87_push(c, double(F(c.esp + 0x18u)));  // 002668C6 fld [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002668CA mulss xmm0, xmm1
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002668CE fabs
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 002668D0 mulss xmm0, xmm5
    FstpF(c, c.esp + 0x10u);  // 002668D4 fstp [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002668D8 movss [esp+0x14], xmm0
    x87_push(c, double(F(0x83EB88u)));  // 002668DE fld [0x0083EB88]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002668E4 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002668E8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002668EA fstp st0
    if (da > db) {  // 002668EC jbe 0x00266912
        x87_push(c, double(F(c.esp + 0x14u)));  // 002668EE fld [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002668F2 addss xmm0, xmm2
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002668F6 fabs
        FstpF(c, c.esp + 0x18u);  // 002668F8 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x18u)));  // 002668FC fld [esp+0x18]
        FstpF(c, c.esp + 0x18u);  // 00266900 fstp [esp+0x18]
        x87_push(c, double(F(c.esp + 0x10u)));  // 00266904 fld [esp+0x10]
        x87_push(c, double(F(c.esp + 0x18u)));  // 00266908 fld [esp+0x18]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0026690C fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0026690E fstp st0
        if (!(da > db)) goto loc_00266915;  // 00266910 jbe 0x00266915
    }
    c.xmm[0] = c.xmm[6];  // 00266912 movaps xmm0, xmm6
loc_00266915:
    c.xmm[3] = X86Xmm{};  // 00266915 xorps xmm3, xmm3
loc_00266918:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x238u)));  // 00266918 mov al, byte ptr [edi+0x238]
    ua = (c.eax & 0xFF);
    W32(c.edi + 0x240u, c.xmm[0].u[0]);  // 00266920 movss [edi+0x240], xmm0
    c.ecx = 0x1Bu;  // 00266928 mov ecx, 0x1B
    W32(c.esp + 0x10u, 0x1Du);  // 0026692D mov dword ptr [esp+0x10], 0x1D
    if (ua != 0) {  // 00266935 jz 0x00266944
        c.ecx = 0x1Cu;  // 00266937 mov ecx, 0x1C
        W32(c.esp + 0x10u, 0x1Eu);  // 0026693C mov dword ptr [esp+0x10], 0x1E
    }
    c.eax = R32(c.edi + 0x200u);  // 00266944 mov eax, [edi+0x200]
    if (c.eax == 0) goto loc_00266A1B;  // 0026694C jz 0x00266A1B
    LoadSS(c, 0, R32(c.edi + 0x23Cu));  // 00266952 movss xmm0, dword ptr [edi+0x23C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0026695D lahf
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0026695E or ebp, 0xFFFFFFFF
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00266964 jnp 0x002669A8
        if (R32(c.edi + 0x20Cu) == c.ebp) {  // 0026696C jnz 0x00266984
            c.edx = R32(c.esp + 0xCu);  // 0026696E mov edx, [esp+0x0C]
            Push(c, c.ecx);  // 00266972 push ecx
            Push(c, c.edx);  // 00266973 push edx
            c.eax = c.ebx;  // 00266974 mov eax, ebx
            CallAt(c, 0x002A5EE0, 0x0026697B);  // 00266976 call 0x002A5EE0
            c.esp = c.esp + 0x8u;  // 0026697B add esp, 0x08
            W32(c.edi + 0x20Cu, c.eax);  // 0026697E mov [edi+0x20C], eax
        }
        c.eax = R32(c.edi + 0x23Cu);  // 00266984 mov eax, [edi+0x23C]
        c.ecx = R32(0x95F5B4u);  // 0026698A mov ecx, [0x0095F5B4]
        Push(c, c.eax);  // 00266990 push eax
        c.eax = R32(c.edi + 0x20Cu);  // 00266991 mov eax, [edi+0x20C]
        Push(c, 0x8379D8u);  // 00266997 push 0x8379D8
        Push(c, c.eax);  // 0026699C push eax
        Push(c, c.ecx);  // 0026699D push ecx
        CallAt(c, 0x00296B80, 0x002669A3);  // 0026699E call 0x00296B80
        c.xmm[3] = X86Xmm{};  // 002669A3 xorps xmm3, xmm3
        goto loc_002669C7;  // 002669A6 jmp 0x002669C7
    }
    c.eax = R32(c.edi + 0x20Cu);  // 002669A8 mov eax, [edi+0x20C]
    if (c.eax != c.ebp) {  // 002669B0 jz 0x002669C1
        c.esi = R32(0x95F5B4u);  // 002669B2 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 002669B8 push eax
        CallAt(c, 0x0029B620, 0x002669BE);  // 002669B9 call 0x0029B620
        c.xmm[3] = X86Xmm{};  // 002669BE xorps xmm3, xmm3
    }
    W32(c.edi + 0x20Cu, c.ebp);  // 002669C1 mov [edi+0x20C], ebp
loc_002669C7:
    LoadSS(c, 0, R32(c.edi + 0x240u));  // 002669C7 movss xmm0, dword ptr [edi+0x240]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002669D2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00266A3A;  // 002669D6 jnp 0x00266A3A
    if (R32(c.edi + 0x210u) == c.ebp) {  // 002669DE jnz 0x002669FA
        c.edx = R32(c.esp + 0x10u);  // 002669E0 mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0xCu);  // 002669E4 mov eax, [esp+0x0C]
        Push(c, c.edx);  // 002669E8 push edx
        Push(c, c.eax);  // 002669E9 push eax
        c.eax = c.ebx;  // 002669EA mov eax, ebx
        CallAt(c, 0x002A5EE0, 0x002669F1);  // 002669EC call 0x002A5EE0
        c.esp = c.esp + 0x8u;  // 002669F1 add esp, 0x08
        W32(c.edi + 0x210u, c.eax);  // 002669F4 mov [edi+0x210], eax
    }
    c.eax = R32(c.edi + 0x240u);  // 002669FA mov eax, [edi+0x240]
    c.ecx = R32(c.edi + 0x210u);  // 00266A00 mov ecx, [edi+0x210]
    c.edx = R32(0x95F5B4u);  // 00266A06 mov edx, [0x0095F5B4]
    Push(c, c.eax);  // 00266A0C push eax
    Push(c, 0x8379D8u);  // 00266A0D push 0x8379D8
    Push(c, c.ecx);  // 00266A12 push ecx
    Push(c, c.edx);  // 00266A13 push edx
    CallAt(c, 0x00296B80, 0x00266A19);  // 00266A14 call 0x00296B80
    goto loc_00266A56;  // 00266A19 jmp 0x00266A56
loc_00266A1B:
    c.eax = R32(c.edi + 0x20Cu);  // 00266A1B mov eax, [edi+0x20C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00266A21 or ebp, 0xFFFFFFFF
    if (c.eax != c.ebp) {  // 00266A26 jz 0x00266A34
        c.esi = R32(0x95F5B4u);  // 00266A28 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00266A2E push eax
        CallAt(c, 0x0029B620, 0x00266A34);  // 00266A2F call 0x0029B620
    }
    W32(c.edi + 0x20Cu, c.ebp);  // 00266A34 mov [edi+0x20C], ebp
loc_00266A3A:
    c.eax = R32(c.edi + 0x210u);  // 00266A3A mov eax, [edi+0x210]
    if (c.eax != c.ebp) {  // 00266A42 jz 0x00266A50
        c.esi = R32(0x95F5B4u);  // 00266A44 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00266A4A push eax
        CallAt(c, 0x0029B620, 0x00266A50);  // 00266A4B call 0x0029B620
    }
    W32(c.edi + 0x210u, c.ebp);  // 00266A50 mov [edi+0x210], ebp
loc_00266A56:
    c.eax = R32(c.edi + 0x18Cu);  // 00266A56 mov eax, [edi+0x18C]
    if (c.eax == 0x2u) {  // 00266A5F jnz 0x00266A82
        if (R32(c.edi + 0x214u) != c.ebp) goto loc_00266AE8;  // 00266A67 jnz 0x00266AE8
        c.eax = R32(c.esp + 0xCu);  // 00266A69 mov eax, [esp+0x0C]
        Push(c, 0x22u);  // 00266A6D push 0x22
        Push(c, c.eax);  // 00266A6F push eax
        c.eax = c.ebx;  // 00266A70 mov eax, ebx
        CallAt(c, 0x002A5EE0, 0x00266A77);  // 00266A72 call 0x002A5EE0
        c.esp = c.esp + 0x8u;  // 00266A77 add esp, 0x08
        W32(c.edi + 0x214u, c.eax);  // 00266A7A mov [edi+0x214], eax
        goto loc_00266AE8;  // 00266A80 jmp 0x00266AE8
    }
    ua = c.eax; ub = 0x1u;
    c.eax = R32(c.edi + 0x214u);  // 00266A85 mov eax, [edi+0x214]
    if (ua == ub) {  // 00266A8B jnz 0x00266AC4
        if (c.eax != c.ebp) {  // 00266A8F jz 0x00266AA3
            c.esi = R32(0x95F5B4u);  // 00266A91 mov esi, [0x0095F5B4]
            Push(c, c.eax);  // 00266A97 push eax
            CallAt(c, 0x0029B620, 0x00266A9D);  // 00266A98 call 0x0029B620
            W32(c.edi + 0x214u, c.ebp);  // 00266A9D mov [edi+0x214], ebp
        }
        if (R32(c.edi + 0x218u) != c.ebp) goto loc_00266AE8;  // 00266AA9 jnz 0x00266AE8
        c.ecx = R32(c.esp + 0xCu);  // 00266AAB mov ecx, [esp+0x0C]
        Push(c, 0x23u);  // 00266AAF push 0x23
        Push(c, c.ecx);  // 00266AB1 push ecx
        c.eax = c.ebx;  // 00266AB2 mov eax, ebx
        CallAt(c, 0x002A5EE0, 0x00266AB9);  // 00266AB4 call 0x002A5EE0
        c.esp = c.esp + 0x8u;  // 00266AB9 add esp, 0x08
        W32(c.edi + 0x218u, c.eax);  // 00266ABC mov [edi+0x218], eax
        goto loc_00266AE8;  // 00266AC2 jmp 0x00266AE8
    }
    if (c.eax != c.ebp) {  // 00266AC6 jz 0x00266ADA
        c.esi = R32(0x95F5B4u);  // 00266AC8 mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 00266ACE push eax
        CallAt(c, 0x0029B620, 0x00266AD4);  // 00266ACF call 0x0029B620
        W32(c.edi + 0x214u, c.ebp);  // 00266AD4 mov [edi+0x214], ebp
    }
    if (R32(c.edi + 0x218u) == c.ebp) goto loc_00266AE8;  // 00266AE0 jz 0x00266AE8
    W32(c.edi + 0x218u, c.ebp);  // 00266AE2 mov [edi+0x218], ebp
loc_00266AE8:
    c.eax = R32(c.edi + 0x330u);  // 00266AE8 mov eax, [edi+0x330]
    if (c.eax != 0) {  // 00266AF0 jz 0x00266B25
        c.edx = R32(c.esp + 0xCu);  // 00266AF2 mov edx, [esp+0x0C]
        Push(c, 0x27u);  // 00266AF6 push 0x27
        Push(c, c.edx);  // 00266AF8 push edx
        c.eax = c.ebx;  // 00266AF9 mov eax, ebx
        CallAt(c, 0x002A5EE0, 0x00266B00);  // 00266AFB call 0x002A5EE0
        c.ecx = R32(c.edi + 0x334u);  // 00266B00 mov ecx, [edi+0x334]
        c.esp = c.esp + 0x8u;  // 00266B06 add esp, 0x08
        Push(c, c.ecx);  // 00266B09 push ecx
        Push(c, 0x8379D8u);  // 00266B0A push 0x8379D8
        Push(c, c.eax);  // 00266B0F push eax
        c.eax = R32(0x95F5B4u);  // 00266B10 mov eax, [0x0095F5B4]
        Push(c, c.eax);  // 00266B15 push eax
        CallAt(c, 0x00296B80, 0x00266B1B);  // 00266B16 call 0x00296B80
        W32(c.edi + 0x330u, 0x0u);  // 00266B1B mov dword ptr [edi+0x330], 0x00
    }
    c.edi = Pop(c);  // 00266B25 pop edi
    c.esi = Pop(c);  // 00266B26 pop esi
    c.ebp = Pop(c);  // 00266B27 pop ebp
    c.esp = c.esp + 0x10u;  // 00266B28 add esp, 0x10
    return Ret(c);  // 00266B2B ret
}
}  // namespace decomp

DECOMP_FUNC(00266650) { decomp::Vehicle_UpdateEngineSound(ctx); }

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

// Think_SpawnNewDoorTrigger (00266D70): spawns the trigger volume for a door from its bounds
void Think_SpawnNewDoorTrigger(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00266D70 push ebp
    c.ebp = c.esp;  // 00266D71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00266D73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00266D76 sub esp, 0x28
    ua = c.ebx;
    Push(c, c.esi);  // 00266D7B push esi
    Push(c, c.edi);  // 00266D7C push edi
    c.eax = c.ebx;  // 00266D7D mov eax, ebx
    c.ecx = 0x1u;  // 00266D7F mov ecx, 0x01
    if (ua == 0) goto loc_00266DA0;  // 00266D84 jz 0x00266DA0
    goto loc_00266D90;  // 00266D86 jmp 0x00266D90
loc_00266D90:
    W32(c.eax + 0x29Cu, c.ecx);  // 00266D90 mov [eax+0x29C], ecx
    c.eax = R32(c.eax + 0x37Cu);  // 00266D96 mov eax, [eax+0x37C]
    if (c.eax != 0) goto loc_00266D90;  // 00266D9E jnz 0x00266D90
loc_00266DA0:
    LoadSS(c, 0, R32(c.ebx + 0x100u));  // 00266DA0 movss xmm0, dword ptr [ebx+0x100]
    c.eax = R32(c.ebx + 0x37Cu);  // 00266DA8 mov eax, [ebx+0x37C]
    ua = c.eax;
    LoadSS(c, 1, R32(c.ebx + 0x110u));  // 00266DB0 movss xmm1, dword ptr [ebx+0x110]
    LoadSS(c, 2, R32(c.ebx + 0x118u));  // 00266DB8 movss xmm2, dword ptr [ebx+0x118]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00266DC0 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x104u));  // 00266DC6 movss xmm0, dword ptr [ebx+0x104]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00266DCE movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x108u));  // 00266DD4 movss xmm0, dword ptr [ebx+0x108]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00266DDC movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x114u));  // 00266DE2 movss xmm0, dword ptr [ebx+0x114]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00266DEA movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00266DF0 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00266DF6 movss [esp+0x18], xmm2
    if (ua == 0) goto loc_00266E50;  // 00266DFC jz 0x00266E50
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00266DFE movaps xmm2, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00266E03 movaps xmm3, [esp+0x10]
    goto loc_00266E10;  // 00266E08 jmp 0x00266E10
loc_00266E10:
    { uint32_t ea = (uint32_t)(c.eax + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00266E10 movaps xmm0, [eax+0x110]
    { uint32_t ea = (uint32_t)(c.eax + 0x100u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00266E17 movaps xmm1, [eax+0x100]
    c.eax = R32(c.eax + 0x37Cu);  // 00266E1E mov eax, [eax+0x37C]
    ua = c.eax;
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 00266E26 minps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 00266E29 maxps xmm3, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 00266E2C minps xmm2, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 00266E2F maxps xmm3, xmm0
    if (ua != 0) goto loc_00266E10;  // 00266E32 jnz 0x00266E10
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00266E34 movaps [esp+0x10], xmm3
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00266E39 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00266E3F movss xmm1, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00266E45 movaps [esp+0x20], xmm2
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00266E4A movss xmm2, dword ptr [esp+0x18]
loc_00266E50:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00266E50 subss xmm0, [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00266E56 subss xmm1, [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 00266E5C subss xmm2, [esp+0x28]
    c.eax = 0u;  // 00266E62 xor eax, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) c.eax = c.ecx;  // 00266E64 comiss xmm1, xmm0; 00266E67 cmovnbe eax, ecx
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x10u));  // 00266E6A movss xmm0, dword ptr [esp+eax*4+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.eax * 4 + 0x20u);  // 00266E70 subss xmm0, [esp+eax*4+0x20]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00266E79 jbe 0x00266E80
        c.eax = 0x2u;  // 00266E7B mov eax, 0x02
    }
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x10u));  // 00266E80 movss xmm1, dword ptr [esp+eax*4+0x10]
    LoadSS(c, 0, R32(0x83EB68u));  // 00266E86 movss xmm0, dword ptr [0x0083EB68]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00266E8E addss xmm1, xmm0
    W32(c.esp + c.eax * 4 + 0x10u, c.xmm[1].u[0]);  // 00266E92 movss [esp+eax*4+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + c.eax * 4 + 0x20u));  // 00266E98 movss xmm1, dword ptr [esp+eax*4+0x20]
    c.eax = c.esp + c.eax * 4 + 0x20u;  // 00266E9E lea eax, [esp+eax*4+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00266EA2 subss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 00266EA6 movss [eax], xmm1
    c.eax = R32(0x95F638u);  // 00266EAA mov eax, [0x0095F638]
    c.esi = R32(c.eax + 0x34u);  // 00266EAF mov esi, [eax+0x34]
    if (c.esi == 0xFFFFFFFFu) goto loc_00266ED8;  // 00266EB5 jz 0x00266ED8
    if (int32_t(c.esi) < 0) goto loc_00266EC6;  // 00266EB9 jl 0x00266EC6
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_00266EC6;  // 00266EBE jnl 0x00266EC6
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 00266EC0 mov ecx, [eax+esi*4+0x38]
    goto loc_00266EC8;  // 00266EC4 jmp 0x00266EC8
loc_00266EC6:
    c.ecx = 0u;  // 00266EC6 xor ecx, ecx
loc_00266EC8:
    Push(c, 0x460u);  // 00266EC8 push 0x460
    Push(c, 0x10u);  // 00266ECD push 0x10
    CallAt(c, 0x0028C0F0, 0x00266ED4);  // 00266ECF call 0x0028C0F0
    if (c.eax != 0) goto loc_00266EEB;  // 00266ED6 jnz 0x00266EEB
loc_00266ED8:
    Push(c, 0x460u);  // 00266ED8 push 0x460
    Push(c, 0x10u);  // 00266EDD push 0x10
    CallAt(c, 0x00042C50, 0x00266EE4);  // 00266EDF call 0x00042C50
    c.esp = c.esp + 0x8u;  // 00266EE4 add esp, 0x08
    if (c.eax == 0) goto loc_00266EF5;  // 00266EE9 jz 0x00266EF5
loc_00266EEB:
    Push(c, c.esi);  // 00266EEB push esi
    CallAt(c, 0x002D6BA0, 0x00266EF1);  // 00266EEC call 0x002D6BA0
    c.esi = c.eax;  // 00266EF1 mov esi, eax
    goto loc_00266EF7;  // 00266EF3 jmp 0x00266EF7
loc_00266EF5:
    c.esi = 0u;  // 00266EF5 xor esi, esi
loc_00266EF7:
    c.edi = R32(0x985374u);  // 00266EF7 mov edi, [0x00985374]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00266EFD movss xmm0, dword ptr [esp+0x20]
    c.edi = c.edi + 1u;  // 00266F03 inc edi
    W32(0x985374u, c.edi);  // 00266F04 mov [0x00985374], edi
    W32(c.esi + 0xE0u, c.xmm[0].u[0]);  // 00266F0A movss [esi+0xE0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00266F12 movss xmm0, dword ptr [esp+0x24]
    W32(c.esi + 0xE4u, c.xmm[0].u[0]);  // 00266F18 movss [esi+0xE4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00266F20 movss xmm0, dword ptr [esp+0x28]
    W32(c.esi + 0xE8u, c.xmm[0].u[0]);  // 00266F26 movss [esi+0xE8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00266F2E movss xmm0, dword ptr [esp+0x10]
    W32(c.esi + 0xF0u, c.xmm[0].u[0]);  // 00266F34 movss [esi+0xF0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00266F3C movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0xF4u, c.xmm[0].u[0]);  // 00266F42 movss [esi+0xF4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00266F4A movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0xF8u, c.xmm[0].u[0]);  // 00266F50 movss [esi+0xF8], xmm0
    c.eax = R32(c.ebx + 0x224u);  // 00266F58 mov eax, [ebx+0x224]
    c.edi = c.esi;  // 00266F5E mov edi, esi
    W32(c.esi + 0x2B0u, c.eax);  // 00266F60 mov [esi+0x2B0], eax
    W32(c.esi + 0x134u, 0x40000000u);  // 00266F66 mov dword ptr [esi+0x134], 0x40000000
    W32(c.esi + 0x338u, 0x8u);  // 00266F70 mov dword ptr [esi+0x338], 0x08
    CallAt(c, 0x002D7FE0, 0x00266F7F);  // 00266F7A call 0x002D7FE0
    c.ecx = R32(0x98540Cu);  // 00266F7F mov ecx, [0x0098540C]
    c.edx = uint32_t(R8(c.ebx + 0x298u));  // 00266F85 movzx edx, byte ptr [ebx+0x298]
    Push(c, c.ecx);  // 00266F8C push ecx
    Push(c, c.edx);  // 00266F8D push edx
    c.edi = c.ebx;  // 00266F8E mov edi, ebx
    CallAt(c, 0x00262BA0, 0x00266F95);  // 00266F90 call 0x00262BA0
    c.esp = c.esp + 0x8u;  // 00266F95 add esp, 0x08
    c.edi = Pop(c);  // 00266F98 pop edi
    c.eax = c.esi;  // 00266F99 mov eax, esi
    c.esi = Pop(c);  // 00266F9B pop esi
    c.esp = c.ebp;  // 00266F9C mov esp, ebp
    c.ebp = Pop(c);  // 00266F9E pop ebp
    return Ret(c);  // 00266F9F ret
}
}  // namespace decomp

DECOMP_FUNC(00266D70) { decomp::Think_SpawnNewDoorTrigger(ctx); }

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
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// SP_func_door (0025B0A0): spawns a sliding door
void SP_func_door(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};  // 0025B0A0 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0025B0A3 sub esp, 0x0C
    Push(c, c.ebx);  // 0025B0A6 push ebx
    Push(c, c.ebp);  // 0025B0A7 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0025B0A8 mov ebp, [esp+0x18]
    LoadSS(c, 1, R32(c.ebp + 0x2FCu));  // 0025B0AC movss xmm1, dword ptr [ebp+0x2FC]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0025B0B7 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x1u;  // 0025B0BB mov ebx, 0x01
    Push(c, c.edi);  // 0025B0C0 push edi
    W32(c.ebp + 0x334u, c.ebx);  // 0025B0C1 mov [ebp+0x334], ebx
    if (!EvenParity_a3r10(ua & ub)) {  // 0025B0C7 jp 0x0025B0D9
        LoadSS(c, 1, R32(0x83F11Cu));  // 0025B0C9 movss xmm1, dword ptr [0x0083F11C]
        W32(c.ebp + 0x2FCu, c.xmm[1].u[0]);  // 0025B0D1 movss [ebp+0x2FC], xmm1
    }
    LoadSS(c, 1, R32(c.ebp + 0x384u));  // 0025B0D9 movss xmm1, dword ptr [ebp+0x384]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0025B0E4 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025B0E8 jp 0x0025B0FA
        LoadSS(c, 0, R32(0x83EBA8u));  // 0025B0EA movss xmm0, dword ptr [0x0083EBA8]
        W32(c.ebp + 0x384u, c.xmm[0].u[0]);  // 0025B0F2 movss [ebp+0x384], xmm0
    }
    LoadSS(c, 0, R32(c.ebp + 0x384u));  // 0025B0FA movss xmm0, dword ptr [ebp+0x384]
    ua = uint32_t(R8(0x98E950u)); ub = (c.ebx & 0xFF);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0025B108 mulss xmm0, [0x0083EB9C]
    W32(c.ebp + 0x384u, c.xmm[0].u[0]);  // 0025B110 movss [ebp+0x384], xmm0
    if ((ua & ub) == 0) {  // 0025B118 jnz 0x0025B135
        c.eax = R32(0x98E950u);  // 0025B11A mov eax, [0x0098E950]
        c.eax = c.eax | c.ebx;  // 0025B11F or eax, ebx
        c.edx = 0x83B068u;  // 0025B121 mov edx, 0x83B068
        W32(0x98E950u, c.eax);  // 0025B126 mov [0x0098E950], eax
        CallAt(c, 0x00292FE0, 0x0025B130);  // 0025B12B call 0x00292FE0
        W32(0x98E94Cu, c.eax);  // 0025B130 mov [0x0098E94C], eax
    }
    c.edx = R32(0x98E94Cu);  // 0025B135 mov edx, [0x0098E94C]
    Push(c, 0x0u);  // 0025B13B push 0x00
    c.edi = c.esp + 0x20u;  // 0025B13D lea edi, [esp+0x20]
    CallAt(c, 0x00249D40, 0x0025B146);  // 0025B141 call 0x00249D40
    c.esp = c.esp + 0x4u;  // 0025B146 add esp, 0x04
    c.eax = 0u - c.eax;  // 0025B149 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0025B14B sbb eax, eax (the carry of the neg: eax was not 0)
    c.eax = 0u - c.eax;  // 0025B14D neg eax
    W32(c.ebp + 0x3B4u, c.eax);  // 0025B14F mov [ebp+0x3B4], eax
    if ((uint32_t(R8(0x98E950u)) & 0x2u) == 0) {  // 0025B15C jnz 0x0025B17A
        c.eax = R32(0x98E950u);  // 0025B15E mov eax, [0x0098E950]
        c.eax = c.eax | 0x2u;  // 0025B163 or eax, 0x02
        c.edx = 0x83B064u;  // 0025B166 mov edx, 0x83B064
        W32(0x98E950u, c.eax);  // 0025B16B mov [0x0098E950], eax
        CallAt(c, 0x00292FE0, 0x0025B175);  // 0025B170 call 0x00292FE0
        W32(0x98E948u, c.eax);  // 0025B175 mov [0x0098E948], eax
    }
    c.edx = R32(0x98E948u);  // 0025B17A mov edx, [0x0098E948]
    c.eax = c.esp + 0x1Cu;  // 0025B180 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0025B184 push eax
    Push(c, 0x41000000u);  // 0025B185 push 0x41000000
    CallAt(c, 0x00249DA0, 0x0025B18F);  // 0025B18A call 0x00249DA0
    SetLow8(c.ecx, uint32_t(R8(0x98E950u)));  // 0025B18F mov cl, byte ptr [0x0098E950]
    c.eax = 0x4u;  // 0025B195 mov eax, 0x04
    c.esp = c.esp + 0x8u;  // 0025B19A add esp, 0x08
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0025B19F jnz 0x0025B1BE
        c.ecx = R32(0x98E950u);  // 0025B1A1 mov ecx, [0x0098E950]
        c.ecx = c.ecx | c.eax;  // 0025B1A7 or ecx, eax
        c.edx = 0x83B060u;  // 0025B1A9 mov edx, 0x83B060
        W32(0x98E950u, c.ecx);  // 0025B1AE mov [0x0098E950], ecx
        CallAt(c, 0x00292FE0, 0x0025B1B9);  // 0025B1B4 call 0x00292FE0
        W32(0x98E944u, c.eax);  // 0025B1B9 mov [0x0098E944], eax
    }
    c.edx = R32(0x98E944u);  // 0025B1BE mov edx, [0x0098E944]
    Push(c, c.esi);  // 0025B1C4 push esi
    c.edi = c.ebp + 0x358u;  // 0025B1C5 lea edi, [ebp+0x358]
    Push(c, 0x2u);  // 0025B1CB push 0x02
    CallAt(c, 0x00249D40, 0x0025B1D2);  // 0025B1CD call 0x00249D40
    c.ecx = R32(c.ebp + 0x140u);  // 0025B1D2 mov ecx, [ebp+0x140]
    W32(c.ebp + 0x2C0u, c.ecx);  // 0025B1D8 mov [ebp+0x2C0], ecx
    c.edx = R32(c.ebp + 0x144u);  // 0025B1DE mov edx, [ebp+0x144]
    W32(c.ebp + 0x2C4u, c.edx);  // 0025B1E4 mov [ebp+0x2C4], edx
    c.eax = R32(c.ebp + 0x148u);  // 0025B1EA mov eax, [ebp+0x148]
    W32(c.ebp + 0x2C8u, c.eax);  // 0025B1F0 mov [ebp+0x2C8], eax
    c.esp = c.esp + 0x4u;  // 0025B1F6 add esp, 0x04
    c.eax = c.ebp;  // 0025B1F9 mov eax, ebp
    CallAt(c, 0x002D87A0, 0x0025B200);  // 0025B1FB call 0x002D87A0
    c.edi = c.ebp + 0x310u;  // 0025B200 lea edi, [ebp+0x310]
    c.esi = c.ebp + 0x150u;  // 0025B206 lea esi, [ebp+0x150]
    CallAt(c, 0x002D70A0, 0x0025B211);  // 0025B20C call 0x002D70A0
    x87_push(c, double(F(c.edi)));  // 0025B211 fld [edi]
    LoadSS(c, 0, R32(c.ebp + 0xF8u));  // 0025B213 movss xmm0, dword ptr [ebp+0xF8]
    { ST_a3r10(c, 0) = std::fabs(ST_a3r10(c, 0)); }  // 0025B21B fabs
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0xE8u);  // 0025B21D subss xmm0, [ebp+0xE8]
    LoadSS(c, 2, R32(c.ebp + 0xF4u));  // 0025B225 movss xmm2, dword ptr [ebp+0xF4]
    LoadSS(c, 1, R32(c.ebp + 0xF0u));  // 0025B22D movss xmm1, dword ptr [ebp+0xF0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebp + 0xE0u);  // 0025B235 subss xmm1, [ebp+0xE0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebp + 0xE4u);  // 0025B23D subss xmm2, [ebp+0xE4]
    FstpF_a3r10(c, c.esp + 0x10u);  // 0025B245 fstp [esp+0x10]
    x87_push(c, double(F(c.ebp + 0x314u)));  // 0025B249 fld [ebp+0x314]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 0025B24F mulss xmm1, [esp+0x10]
    { ST_a3r10(c, 0) = std::fabs(ST_a3r10(c, 0)); }  // 0025B255 fabs
    FstpF_a3r10(c, c.esp + 0x14u);  // 0025B257 fstp [esp+0x14]
    x87_push(c, double(F(c.ebp + 0x318u)));  // 0025B25B fld [ebp+0x318]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14u);  // 0025B261 mulss xmm2, [esp+0x14]
    { ST_a3r10(c, 0) = std::fabs(ST_a3r10(c, 0)); }  // 0025B267 fabs
    FstpF_a3r10(c, c.esp + 0x18u);  // 0025B269 fstp [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0025B26D mulss xmm0, [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0025B273 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0025B277 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0025B27B subss xmm0, [esp+0x20]
    LoadSS(c, 1, R32(c.edi));  // 0025B281 movss xmm1, dword ptr [edi]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025B285 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebp + 0x2C0u);  // 0025B289 addss xmm1, [ebp+0x2C0]
    W32(c.ebp + 0x2D0u, c.xmm[1].u[0]);  // 0025B291 movss [ebp+0x2D0], xmm1
    c.xmm[1] = c.xmm[0];  // 0025B299 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebp + 0x314u);  // 0025B29C mulss xmm1, [ebp+0x314]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.ebp + 0x2C4u);  // 0025B2A4 addss xmm1, [ebp+0x2C4]
    W32(c.ebp + 0x2D4u, c.xmm[1].u[0]);  // 0025B2AC movss [ebp+0x2D4], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0x318u);  // 0025B2B4 mulss xmm0, [ebp+0x318]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x2C8u);  // 0025B2BC addss xmm0, [ebp+0x2C8]
    W32(c.ebp + 0x2D8u, c.xmm[0].u[0]);  // 0025B2C4 movss [ebp+0x2D8], xmm0
    if ((uint32_t(R8(c.ebp + 0x2A0u)) & (c.ebx & 0xFF)) == 0) goto loc_0025B35D;  // 0025B2D2 jz 0x0025B35D
    LoadSS(c, 0, R32(c.ebp + 0x2D0u));  // 0025B2D8 movss xmm0, dword ptr [ebp+0x2D0]
    LoadSS(c, 1, R32(c.ebp + 0x2D4u));  // 0025B2E0 movss xmm1, dword ptr [ebp+0x2D4]
    LoadSS(c, 2, R32(c.ebp + 0x2D8u));  // 0025B2E8 movss xmm2, dword ptr [ebp+0x2D8]
    c.ecx = R32(c.ebp + 0x140u);  // 0025B2F0 mov ecx, [ebp+0x140]
    W32(c.ebp + 0x2D0u, c.ecx);  // 0025B2F6 mov [ebp+0x2D0], ecx
    c.edx = R32(c.ebp + 0x144u);  // 0025B2FC mov edx, [ebp+0x144]
    W32(c.ebp + 0x2D4u, c.edx);  // 0025B302 mov [ebp+0x2D4], edx
    c.eax = R32(c.ebp + 0x148u);  // 0025B308 mov eax, [ebp+0x148]
    W32(c.ebp + 0x2D8u, c.eax);  // 0025B30E mov [ebp+0x2D8], eax
    W32(c.ebp + 0x2C0u, c.xmm[0].u[0]);  // 0025B314 movss [ebp+0x2C0], xmm0
    W32(c.ebp + 0x2C4u, c.xmm[1].u[0]);  // 0025B31C movss [ebp+0x2C4], xmm1
    W32(c.ebp + 0x2C8u, c.xmm[2].u[0]);  // 0025B324 movss [ebp+0x2C8], xmm2
    LoadSS(c, 0, R32(c.ebp + 0x300u));  // 0025B32C movss xmm0, dword ptr [ebp+0x300]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], F(0x83EAFCu)));  // 0025B33B lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025B35D;  // 0025B33F jnp 0x0025B35D
    c.ecx = R32(c.ebp + 0x300u);  // 0025B341 mov ecx, [ebp+0x300]
    LoadSS(c, 0, R32(c.ebp + 0x2FCu));  // 0025B347 movss xmm0, dword ptr [ebp+0x2FC]
    W32(c.ebp + 0x2FCu, c.ecx);  // 0025B34F mov [ebp+0x2FC], ecx
    W32(c.ebp + 0x300u, c.xmm[0].u[0]);  // 0025B355 movss [ebp+0x300], xmm0
loc_0025B35D:
    if ((uint32_t(R8(c.ebp + 0x2A0u)) & 0x2u) != 0) {  // 0025B364 jz 0x0025B370
        W32(c.ebp + 0x2A4u, R32(c.ebp + 0x2A4u) | 0x80u);  // 0025B366 or dword ptr [ebp+0x2A4], 0x80
    }
    c.esi = c.ebp;  // 0025B370 mov esi, ebp
    CallAt(c, 0x002583F0, 0x0025B377);  // 0025B372 call 0x002583F0
    ua = uint32_t(R8(c.ebp + 0x2A4u)); ub = 0x10u;
    c.esi = Pop(c);  // 0025B37E pop esi
    if ((ua & ub) != 0) goto loc_0025B3CF;  // 0025B37F jnz 0x0025B3CF
    SetLow8(c.ecx, uint32_t(R8(0x98E950u)));  // 0025B381 mov cl, byte ptr [0x0098E950]
    c.eax = 0x8u;  // 0025B387 mov eax, 0x08
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0025B38E jnz 0x0025B3AD
        c.ecx = R32(0x98E950u);  // 0025B390 mov ecx, [0x0098E950]
        c.ecx = c.ecx | c.eax;  // 0025B396 or ecx, eax
        c.edx = 0x8367C8u;  // 0025B398 mov edx, 0x8367C8
        W32(0x98E950u, c.ecx);  // 0025B39D mov [0x0098E950], ecx
        CallAt(c, 0x00292FE0, 0x0025B3A8);  // 0025B3A3 call 0x00292FE0
        W32(0x98E940u, c.eax);  // 0025B3A8 mov [0x0098E940], eax
    }
    c.edx = R32(0x98E940u);  // 0025B3AD mov edx, [0x0098E940]
    Push(c, 0x0u);  // 0025B3B3 push 0x00
    c.edi = c.esp + 0x20u;  // 0025B3B5 lea edi, [esp+0x20]
    CallAt(c, 0x00249D40, 0x0025B3BE);  // 0025B3B9 call 0x00249D40
    c.eax = R32(c.esp + 0x20u);  // 0025B3BE mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0025B3C2 add esp, 0x04
    if (c.eax == 0) goto loc_0025B3CF;  // 0025B3C7 jz 0x0025B3CF
    W32(c.ebp + 0x29Cu, c.ebx);  // 0025B3C9 mov [ebp+0x29C], ebx
loc_0025B3CF:
    c.edx = R32(0x98540Cu);  // 0025B3CF mov edx, [0x0098540C]
    c.edx = c.edx + 0x64u;  // 0025B3D5 add edx, 0x64
    c.edi = Pop(c);  // 0025B3D8 pop edi
    W32(c.ebp + 0x328u, c.edx);  // 0025B3D9 mov [ebp+0x328], edx
    W32(c.ebp + 0x32Cu, 0x7u);  // 0025B3DF mov dword ptr [ebp+0x32C], 0x07
    c.ebp = Pop(c);  // 0025B3E9 pop ebp
    c.ebx = Pop(c);  // 0025B3EA pop ebx
    c.esp = c.esp + 0xCu;  // 0025B3EB add esp, 0x0C
    return Ret(c);  // 0025B3EE ret
}

// Vehicle_GroundMove (0025CA60): moves a vehicle over the ground
void Vehicle_GroundMove(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 0025CA60 push ecx
    Push(c, c.ebx);  // 0025CA61 push ebx
    c.ebx = c.eax;  // 0025CA62 mov ebx, eax
    Push(c, c.ebp);  // 0025CA64 push ebp
    c.ebp = R32(c.ebx + 0x248u);  // 0025CA65 mov ebp, [ebx+0x248]
    x87_push(c, double(F(c.ebp + 0x108u)));  // 0025CA6B fld [ebp+0x108]
    Push(c, c.esi);  // 0025CA71 push esi
    x87_push(c, double(F(c.ebp + 0x104u)));  // 0025CA72 fld [ebp+0x104]
    c.esi = c.ebp + 0xC0u;  // 0025CA78 lea esi, [ebp+0xC0]
    x87_push(c, double(F(c.esi + 0x40u)));  // 0025CA7E fld [esi+0x40]
    c.ecx = c.esi + 0x40u;  // 0025CA81 lea ecx, [esi+0x40]
    { double v = ST_a3r10(c, 0); x87_push(c, v); }  // 0025CA84 fld st0
    { double s = ST_a3r10(c, 1); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0025CA86 fmul st0, st1
    { double v = ST_a3r10(c, 2); x87_push(c, v); }  // 0025CA88 fld st2
    { double s = ST_a3r10(c, 3); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0025CA8A fmul st0, st3
    { double s = ST_a3r10(c, 0); double d = ST_a3r10(c, 1); ST_a3r10(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0025CA8C faddp st1, st0
    { double v = ST_a3r10(c, 3); x87_push(c, v); }  // 0025CA8E fld st3
    { double s = ST_a3r10(c, 4); double d = ST_a3r10(c, 0); ST_a3r10(c, 0) = x87_prec(c, (d * s)); }  // 0025CA90 fmul st0, st4
    { double s = ST_a3r10(c, 0); double d = ST_a3r10(c, 1); ST_a3r10(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0025CA92 faddp st1, st0
    { ST_a3r10(c, 0) = x87_prec(c, std::sqrt(ST_a3r10(c, 0))); }  // 0025CA94 fsqrt
    { ST_a3r10(c, 3) = ST_a3r10(c, 0); x87_pop(c); }  // 0025CA96 fstp st3
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 0025CA98 fstp st0
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 0025CA9A fstp st0
    FstpF_a3r10(c, c.esp + 0xCu);  // 0025CA9C fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 0025CAA0 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0025CAA6 fld [esp+0x0C]
    da = ST_a3r10(c, 0); db = ST_a3r10(c, 1); x87_pop(c);  // 0025CAAA fucomip st0, st1
    { ST_a3r10(c, 0) = ST_a3r10(c, 0); x87_pop(c); }  // 0025CAAC fstp st0
    SetHigh8(c.eax, LahfOf_a3r10(da, db));  // 0025CAAE lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025CBA1;  // 0025CAB2 jnp 0x0025CBA1
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0025CAB8 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x988584u);  // 0025CABD mulss xmm0, [0x00988584]
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 0025CAC5 movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x988588u);  // 0025CACA mulss xmm3, [0x00988588]
    LoadSS(c, 4, R32(c.ecx));  // 0025CAD2 movss xmm4, dword ptr [ecx]
    LoadSS(c, 1, R32(c.esi + 0x44u));  // 0025CAD6 movss xmm1, dword ptr [esi+0x44]
    LoadSS(c, 2, R32(c.esi + 0x48u));  // 0025CADB movss xmm2, dword ptr [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0025CAE0 addss xmm0, xmm3
    LoadSS(c, 3, R32(0x988580u));  // 0025CAE4 movss xmm3, dword ptr [0x00988580]
    c.xmm[5] = c.xmm[3];  // 0025CAEC movaps xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0025CAEF mulss xmm5, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 0025CAF3 addss xmm0, xmm5
    c.xmm[5] = X86Xmm{};  // 0025CAF7 xorps xmm5, xmm5
    if (c.xmm[5].f[0] > c.xmm[0].f[0]) {  // 0025CAFD jbe 0x0025CB09
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE34u);  // 0025CAFF mulss xmm0, [0x0083EE34]
        goto loc_0025CB11;  // 0025CB07 jmp 0x0025CB11
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE30u);  // 0025CB09 mulss xmm0, [0x0083EE30]
loc_0025CB11:
    LoadSS(c, 6, R32(c.ecx));  // 0025CB11 movss xmm6, dword ptr [ecx]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0025CB15 mulss xmm3, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0025CB19 subss xmm6, xmm3
    W32(c.ecx, c.xmm[6].u[0]);  // 0025CB1D movss [ecx], xmm6
    LoadSS(c, 3, R32(0x988584u));  // 0025CB21 movss xmm3, dword ptr [0x00988584]
    LoadSS(c, 6, R32(c.ecx + 0x4u));  // 0025CB29 movss xmm6, dword ptr [ecx+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0025CB2E mulss xmm3, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[3].f[0];  // 0025CB32 subss xmm6, xmm3
    W32(c.esi + 0x44u, c.xmm[6].u[0]);  // 0025CB36 movss [esi+0x44], xmm6
    LoadSS(c, 3, R32(0x988588u));  // 0025CB3B movss xmm3, dword ptr [0x00988588]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0025CB43 mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0025CB47 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0025CB4C subss xmm0, xmm3
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0025CB50 movss [esi+0x48], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0025CB55 movss xmm0, dword ptr [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x48u);  // 0025CB59 mulss xmm2, [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0025CB5E mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0025CB62 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 0025CB66 mulss xmm1, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0025CB6A addss xmm0, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_0025CBA1;  // 0025CB71 jbe 0x0025CBA1
    CallAt(c, 0x002A3180, 0x0025CB78);  // 0025CB73 call 0x002A3180
    LoadSS(c, 1, R32(c.ecx));  // 0025CB78 movss xmm1, dword ptr [ecx]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0025CB7C movss xmm0, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025CB82 mulss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 0025CB86 movss [ecx], xmm1
    c.xmm[1] = c.xmm[0];  // 0025CB8A movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x44u);  // 0025CB8D mulss xmm1, [esi+0x44]
    W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 0025CB92 movss [esi+0x44], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x48u);  // 0025CB97 mulss xmm0, [esi+0x48]
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0025CB9C movss [esi+0x48], xmm0
loc_0025CBA1:
    Push(c, 0x0u);  // 0025CBA1 push 0x00
    Push(c, 0x0u);  // 0025CBA3 push 0x00
    Push(c, c.edi);  // 0025CBA5 push edi
    CallAt(c, 0x0025BD10, 0x0025CBAB);  // 0025CBA6 call 0x0025BD10
    c.eax = 0u - c.eax;  // 0025CBAB neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0025CBAD sbb eax, eax (the carry of the neg: eax was not 0)
    c.eax = 0u - c.eax;  // 0025CBAF neg eax
    Push(c, c.eax);  // 0025CBB1 push eax
    Push(c, 0x1u);  // 0025CBB2 push 0x01
    Push(c, c.edi);  // 0025CBB4 push edi
    CallAt(c, 0x0025BD10, 0x0025CBBA);  // 0025CBB5 call 0x0025BD10
    c.esp = c.esp + 0x18u;  // 0025CBBA add esp, 0x18
    if (c.eax == 0) {  // 0025CBBF jnz 0x0025CC0F
        c.eax = R32(0x98540Cu);  // 0025CBC1 mov eax, [0x0098540C]
        W32(c.ebp + 0x308u, c.eax);  // 0025CBC6 mov [ebp+0x308], eax
        c.edx = c.esi;  // 0025CBCC mov edx, esi
        c.eax = R32(c.edx);  // 0025CBCE mov eax, [edx]
        c.ecx = c.ebp + 0x310u;  // 0025CBD0 lea ecx, [ebp+0x310]
        W32(c.ecx, c.eax);  // 0025CBD6 mov [ecx], eax
        c.eax = R32(c.edx + 0x4u);  // 0025CBD8 mov eax, [edx+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 0025CBDB mov [ecx+0x04], eax
        c.eax = R32(c.edx + 0x8u);  // 0025CBDE mov eax, [edx+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 0025CBE1 mov [ecx+0x08], eax
        c.edx = R32(c.edx + 0xCu);  // 0025CBE4 mov edx, [edx+0x0C]
        c.esi = c.esi + 0x20u;  // 0025CBE7 add esi, 0x20
        W32(c.ecx + 0xCu, c.edx);  // 0025CBEA mov [ecx+0x0C], edx
        c.eax = R32(c.esi);  // 0025CBED mov eax, [esi]
        c.ebp = c.ebp + 0x320u;  // 0025CBEF add ebp, 0x320
        W32(c.ebp, c.eax);  // 0025CBF5 mov [ebp], eax
        c.ecx = R32(c.esi + 0x4u);  // 0025CBF8 mov ecx, [esi+0x04]
        W32(c.ebp + 0x4u, c.ecx);  // 0025CBFB mov [ebp+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0025CBFE mov edx, [esi+0x08]
        W32(c.ebp + 0x8u, c.edx);  // 0025CC01 mov [ebp+0x08], edx
        c.eax = R32(c.esi + 0xCu);  // 0025CC04 mov eax, [esi+0x0C]
        c.esi = Pop(c);  // 0025CC07 pop esi
        W32(c.ebp + 0xCu, c.eax);  // 0025CC08 mov [ebp+0x0C], eax
        c.ebp = Pop(c);  // 0025CC0B pop ebp
        c.ebx = Pop(c);  // 0025CC0C pop ebx
        c.ecx = Pop(c);  // 0025CC0D pop ecx
        return Ret(c);  // 0025CC0E ret
    }
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0025CC42;  // 0025CC12 jle 0x0025CC42
    Push(c, 0x0u);  // 0025CC14 push 0x00
    Push(c, 0x0u);  // 0025CC16 push 0x00
    Push(c, c.edi);  // 0025CC18 push edi
    CallAt(c, 0x0025BD10, 0x0025CC1E);  // 0025CC19 call 0x0025BD10
    c.esp = c.esp + 0xCu;  // 0025CC1E add esp, 0x0C
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0025CC42;  // 0025CC24 jle 0x0025CC42
    c.ecx = c.esi + 0x30u;  // 0025CC26 lea ecx, [esi+0x30]
    c.edx = R32(c.ecx);  // 0025CC29 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0025CC2B mov eax, [ecx+0x04]
    c.esi = c.esi + 0x20u;  // 0025CC2E add esi, 0x20
    W32(c.esi, c.edx);  // 0025CC31 mov [esi], edx
    c.edx = R32(c.ecx + 0x8u);  // 0025CC33 mov edx, [ecx+0x08]
    W32(c.esi + 0x4u, c.eax);  // 0025CC36 mov [esi+0x04], eax
    c.eax = R32(c.ecx + 0xCu);  // 0025CC39 mov eax, [ecx+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 0025CC3C mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.eax);  // 0025CC3F mov [esi+0x0C], eax
loc_0025CC42:
    c.ecx = R32(0x98540Cu);  // 0025CC42 mov ecx, [0x0098540C]
    c.esi = Pop(c);  // 0025CC48 pop esi
    W32(c.ebp + 0x304u, c.ecx);  // 0025CC49 mov [ebp+0x304], ecx
    c.ebp = Pop(c);  // 0025CC4F pop ebp
    c.ebx = Pop(c);  // 0025CC50 pop ebx
    c.ecx = Pop(c);  // 0025CC51 pop ecx
    return Ret(c);  // 0025CC52 ret
}

// Vehicle_SetupEntity (0025DAF0): sets up a vehicle entity
void Vehicle_SetupEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0025DAF0 push ebp
    c.ebp = c.esp;  // 0025DAF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0025DAF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0025DAF6 sub esp, 0x18
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0025DAF9 movsx eax, ax
    Push(c, c.esi);  // 0025DAFC push esi
    Push(c, c.edi);  // 0025DAFD push edi
    c.edi = c.ecx;  // 0025DAFE mov edi, ecx
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 0025DB00 mov ecx, [eax*4+0x950A28]
    c.eax = 0x4u;  // 0025DB07 mov eax, 0x04
    W32(c.edi + 0x344u, c.eax);  // 0025DB0C mov [edi+0x344], eax
    W32(c.edi + 0x338u, c.eax);  // 0025DB12 mov [edi+0x338], eax
    c.eax = 0x2u;  // 0025DB18 mov eax, 0x02
    W32(c.edi + 0x34Cu, c.eax);  // 0025DB1D mov [edi+0x34C], eax
    W32(c.edi + 0x348u, c.eax);  // 0025DB23 mov [edi+0x348], eax
    ua = uint32_t(R8(c.edi + 0x2A0u)); ub = 0x1u;
    c.edx = 0x3u;  // 0025DB30 mov edx, 0x03
    W32(c.esp + 0xCu, c.ecx);  // 0025DB35 mov [esp+0x0C], ecx
    W32(c.edi + 0x32Cu, 0x17u);  // 0025DB39 mov dword ptr [edi+0x32C], 0x17
    W32(c.edi + 0x340u, c.edx);  // 0025DB43 mov [edi+0x340], edx
    W32(c.edi + 0x33Cu, c.edx);  // 0025DB49 mov [edi+0x33C], edx
    W32(c.edi + 0xD4u, 0x10u);  // 0025DB4F mov dword ptr [edi+0xD4], 0x10
    W32(c.edi + 0x134u, 0x2080u);  // 0025DB59 mov dword ptr [edi+0x134], 0x2080
    if ((ua & ub) != 0) {  // 0025DB63 jz 0x0025DB6F
        W32(c.edi + 0x134u, 0x202080u);  // 0025DB65 mov dword ptr [edi+0x134], 0x202080
    }
    c.esi = 0u;  // 0025DB6F xor esi, esi
    c.eax = 0x1u;  // 0025DB71 mov eax, 0x01
    c.edx = c.ecx + 0x78u;  // 0025DB76 lea edx, [ecx+0x78]
    ua = c.edx; ub = c.esi;
    W8(c.edi, uint8_t(0xEu));  // 0025DB7B mov byte ptr [edi], 0x0E
    W32(c.edi + 0x10u, c.esi);  // 0025DB7E mov [edi+0x10], esi
    W32(c.edi + 0x14u, c.eax);  // 0025DB81 mov [edi+0x14], eax
    W32(c.edi + 0x38u, c.eax);  // 0025DB84 mov [edi+0x38], eax
    W32(c.edi + 0xA0u, c.esi);  // 0025DB87 mov [edi+0xA0], esi
    W32(c.edi + 0xA4u, c.esi);  // 0025DB8D mov [edi+0xA4], esi
    W8(c.edi + 0x1u, uint8_t(0x0u));  // 0025DB93 mov byte ptr [edi+0x01], 0x00
    if (ua == ub) goto loc_0025DBB2;  // 0025DB97 jz 0x0025DBB2
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0025DBB2;  // 0025DB9C jz 0x0025DBB2
    CallAt(c, 0x00292FE0, 0x0025DBA3);  // 0025DB9E call 0x00292FE0
    c.esi = c.eax;  // 0025DBA3 mov esi, eax
    CallAt(c, 0x002ACB00, 0x0025DBAA);  // 0025DBA5 call 0x002ACB00
    c.ecx = R32(c.esp + 0xCu);  // 0025DBAA mov ecx, [esp+0x0C]
    c.esi = 0u;  // 0025DBAE xor esi, esi
    goto loc_0025DBB4;  // 0025DBB0 jmp 0x0025DBB4
loc_0025DBB2:
    SetLow8(c.eax, 0u);  // 0025DBB2 xor al, al
loc_0025DBB4:
    W8(c.edi + 0x3u, uint8_t((c.eax & 0xFF)));  // 0025DBB4 mov byte ptr [edi+0x03], al
    c.edx = c.ecx + 0x98u;  // 0025DBB7 lea edx, [ecx+0x98]
    W32(c.ebx + 0x1A4u, c.esi);  // 0025DBBD mov [ebx+0x1A4], esi
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0025DBC3 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == 0) goto loc_0025DBEC;  // 0025DBC7 jz 0x0025DBEC
    if (c.edx == c.esi) goto loc_0025DBE1;  // 0025DBCB jz 0x0025DBE1
    if ((c.eax & 0xFF) == 0) goto loc_0025DBE1;  // 0025DBCF jz 0x0025DBE1
    CallAt(c, 0x00292FE0, 0x0025DBD6);  // 0025DBD1 call 0x00292FE0
    c.esi = c.eax;  // 0025DBD6 mov esi, eax
    CallAt(c, 0x002ACB00, 0x0025DBDD);  // 0025DBD8 call 0x002ACB00
    c.esi = 0u;  // 0025DBDD xor esi, esi
    goto loc_0025DBE3;  // 0025DBDF jmp 0x0025DBE3
loc_0025DBE1:
    SetLow8(c.eax, 0u);  // 0025DBE1 xor al, al
loc_0025DBE3:
    c.ecx = (c.eax & 0xFF);  // 0025DBE3 movzx ecx, al
    W32(c.ebx + 0x1A4u, c.ecx);  // 0025DBE6 mov [ebx+0x1A4], ecx
loc_0025DBEC:
    c.xmm[0] = X86Xmm{};  // 0025DBEC xorps xmm0, xmm0
    W32(c.ebx + 0x2A0u, c.xmm[0].u[0]);  // 0025DBEF movss [ebx+0x2A0], xmm0
    W32(c.ebx + 0x298u, c.xmm[0].u[0]);  // 0025DBF7 movss [ebx+0x298], xmm0
    W32(c.ebx + 0x294u, c.xmm[0].u[0]);  // 0025DBFF movss [ebx+0x294], xmm0
    W32(c.ebx + 0x290u, c.xmm[0].u[0]);  // 0025DC07 movss [ebx+0x290], xmm0
    W32(c.ebx + 0x288u, c.xmm[0].u[0]);  // 0025DC0F movss [ebx+0x288], xmm0
    W32(c.ebx + 0x284u, c.xmm[0].u[0]);  // 0025DC17 movss [ebx+0x284], xmm0
    W32(c.ebx + 0x280u, c.xmm[0].u[0]);  // 0025DC1F movss [ebx+0x280], xmm0
    W32(c.ebx + 0x270u, c.xmm[0].u[0]);  // 0025DC27 movss [ebx+0x270], xmm0
    W32(c.ebx + 0x268u, c.xmm[0].u[0]);  // 0025DC2F movss [ebx+0x268], xmm0
    W32(c.ebx + 0x264u, c.xmm[0].u[0]);  // 0025DC37 movss [ebx+0x264], xmm0
    W32(c.ebx + 0x260u, c.xmm[0].u[0]);  // 0025DC3F movss [ebx+0x260], xmm0
    W32(c.ebx + 0x258u, c.xmm[0].u[0]);  // 0025DC47 movss [ebx+0x258], xmm0
    W32(c.ebx + 0x254u, c.xmm[0].u[0]);  // 0025DC4F movss [ebx+0x254], xmm0
    W32(c.ebx + 0x250u, c.xmm[0].u[0]);  // 0025DC57 movss [ebx+0x250], xmm0
    W32(c.ebx + 0x2F8u, c.esi);  // 0025DC5F mov [ebx+0x2F8], esi
    c.ecx = R32(c.edi + 0x2A4u);  // 0025DC65 mov ecx, [edi+0x2A4]
    c.ecx = c.ecx | 0x1000u;  // 0025DC6B or ecx, 0x1000
    W32(c.edi + 0x248u, c.ebx);  // 0025DC71 mov [edi+0x248], ebx
    c.edx = R32(0x98540Cu);  // 0025DC77 mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 0025DC7D inc edx
    W32(c.edi + 0x328u, c.edx);  // 0025DC7E mov [edi+0x328], edx
    W32(c.edi + 0x2A4u, c.ecx);  // 0025DC84 mov [edi+0x2A4], ecx
    W32(c.edi + 0x2FCu, c.xmm[0].u[0]);  // 0025DC8A movss [edi+0x2FC], xmm0
    W32(c.edi + 0x29Cu, 0x1u);  // 0025DC92 mov dword ptr [edi+0x29C], 0x01
    W8(c.edi + 0x297u, uint8_t(0x0u));  // 0025DC9C mov byte ptr [edi+0x297], 0x00
    W32(c.edi + 0x2A8u, 0x810211u);  // 0025DCA3 mov dword ptr [edi+0x2A8], 0x810211
    LoadSS(c, 0, R32(0x82EED0u));  // 0025DCAD movss xmm0, dword ptr [0x0082EED0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025DCB5 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025DCBB movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025DCC1 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025DCC7 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0025DCCD movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0025DCD2 movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0025DCD7 mov edx, [esp+0x10]
    c.eax = c.edi + 0x430u;  // 0025DCDB lea eax, [edi+0x430]
    c.ecx = c.eax;  // 0025DCE1 mov ecx, eax
    W32(c.ecx, c.edx);  // 0025DCE3 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 0025DCE5 mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 0025DCE9 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 0025DCEC mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 0025DCF0 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0025DCF3 mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 0025DCF7 mov [ecx+0x0C], edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0025DCFA movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0025DCFD movaps xmm1, [0x0082E0B0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0025DD04 xorps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0025DD07 movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 0025DD0C mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0025DD10 mov edx, [esp+0x14]
    c.eax = c.edi + 0x440u;  // 0025DD14 lea eax, [edi+0x440]
    W32(c.eax, c.ecx);  // 0025DD1A mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0025DD1C mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0025DD20 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0025DD23 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0025DD27 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0025DD2A mov [eax+0x0C], edx
    if (R32(c.edi + 0x450u) != c.esi) goto loc_0025DD9A;  // 0025DD33 jnz 0x0025DD9A
    c.eax = R32(c.edi + 0x220u);  // 0025DD35 mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 0025DD3E mov ecx, [0x0095F638]
    if (ua == ub) {  // 0025DD44 jnz 0x0025DD4E
        c.eax = R32(c.ecx + 0x34u);  // 0025DD46 mov eax, [ecx+0x34]
        if (c.eax == 0xFFFFFFFFu) goto loc_0025DD71;  // 0025DD4C jz 0x0025DD71
    }
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0025DD5D;  // 0025DD50 jl 0x0025DD5D
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0025DD5D;  // 0025DD55 jnl 0x0025DD5D
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0025DD57 mov eax, [ecx+eax*4+0x38]
    goto loc_0025DD5F;  // 0025DD5B jmp 0x0025DD5F
loc_0025DD5D:
    c.eax = 0u;  // 0025DD5D xor eax, eax
loc_0025DD5F:
    Push(c, 0x1010u);  // 0025DD5F push 0x1010
    Push(c, 0x10u);  // 0025DD64 push 0x10
    c.ecx = c.eax;  // 0025DD66 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x0025DD6D);  // 0025DD68 call 0x0028C0F0
    if (c.eax != c.esi) goto loc_0025DD84;  // 0025DD6F jnz 0x0025DD84
loc_0025DD71:
    Push(c, 0x1010u);  // 0025DD71 push 0x1010
    Push(c, 0x10u);  // 0025DD76 push 0x10
    CallAt(c, 0x00042C50, 0x0025DD7D);  // 0025DD78 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0025DD7D add esp, 0x08
    if (c.eax == c.esi) goto loc_0025DD92;  // 0025DD82 jz 0x0025DD92
loc_0025DD84:
    W32(c.eax + 0x1000u, c.eax);  // 0025DD84 mov [eax+0x1000], eax
    W32(c.eax + 0x1004u, c.esi);  // 0025DD8A mov [eax+0x1004], esi
    goto loc_0025DD94;  // 0025DD90 jmp 0x0025DD94
loc_0025DD92:
    c.eax = 0u;  // 0025DD92 xor eax, eax
loc_0025DD94:
    W32(c.edi + 0x450u, c.eax);  // 0025DD94 mov [edi+0x450], eax
loc_0025DD9A:
    if (R32(c.edi + 0x454u) != c.esi) goto loc_0025DE07;  // 0025DDA0 jnz 0x0025DE07
    c.eax = R32(c.edi + 0x220u);  // 0025DDA2 mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 0025DDAB mov ecx, [0x0095F638]
    if (ua == ub) {  // 0025DDB1 jnz 0x0025DDBB
        c.eax = R32(c.ecx + 0x34u);  // 0025DDB3 mov eax, [ecx+0x34]
        if (c.eax == 0xFFFFFFFFu) goto loc_0025DDDE;  // 0025DDB9 jz 0x0025DDDE
    }
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0025DDCA;  // 0025DDBD jl 0x0025DDCA
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0025DDCA;  // 0025DDC2 jnl 0x0025DDCA
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0025DDC4 mov eax, [ecx+eax*4+0x38]
    goto loc_0025DDCC;  // 0025DDC8 jmp 0x0025DDCC
loc_0025DDCA:
    c.eax = 0u;  // 0025DDCA xor eax, eax
loc_0025DDCC:
    Push(c, 0x810u);  // 0025DDCC push 0x810
    Push(c, 0x10u);  // 0025DDD1 push 0x10
    c.ecx = c.eax;  // 0025DDD3 mov ecx, eax
    CallAt(c, 0x0028C0F0, 0x0025DDDA);  // 0025DDD5 call 0x0028C0F0
    if (c.eax != c.esi) goto loc_0025DDF1;  // 0025DDDC jnz 0x0025DDF1
loc_0025DDDE:
    Push(c, 0x810u);  // 0025DDDE push 0x810
    Push(c, 0x10u);  // 0025DDE3 push 0x10
    CallAt(c, 0x00042C50, 0x0025DDEA);  // 0025DDE5 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0025DDEA add esp, 0x08
    if (c.eax == c.esi) goto loc_0025DDFF;  // 0025DDEF jz 0x0025DDFF
loc_0025DDF1:
    W32(c.eax + 0x800u, c.eax);  // 0025DDF1 mov [eax+0x800], eax
    W32(c.eax + 0x804u, c.esi);  // 0025DDF7 mov [eax+0x804], esi
    goto loc_0025DE01;  // 0025DDFD jmp 0x0025DE01
loc_0025DDFF:
    c.eax = 0u;  // 0025DDFF xor eax, eax
loc_0025DE01:
    W32(c.edi + 0x454u, c.eax);  // 0025DE01 mov [edi+0x454], eax
loc_0025DE07:
    Push(c, c.edi);  // 0025DE07 push edi
    CallAt(c, 0x002E8BE0, 0x0025DE0D);  // 0025DE08 call 0x002E8BE0
    c.eax = R32(c.edi + 0x22Cu);  // 0025DE0D mov eax, [edi+0x22C]
    c.eax = R32(c.eax + 0x38u);  // 0025DE13 mov eax, [eax+0x38]
    c.esp = c.esp + 0x4u;  // 0025DE16 add esp, 0x04
    if (c.eax != c.esi) {  // 0025DE1B jz 0x0025DE3C
        LoadSS(c, 5, R32(c.eax));  // 0025DE1D movss xmm5, dword ptr [eax]
        LoadSS(c, 4, R32(c.eax + 0x4u));  // 0025DE21 movss xmm4, dword ptr [eax+0x04]
        LoadSS(c, 3, R32(c.eax + 0x8u));  // 0025DE26 movss xmm3, dword ptr [eax+0x08]
        LoadSS(c, 2, R32(c.eax + 0x10u));  // 0025DE2B movss xmm2, dword ptr [eax+0x10]
        LoadSS(c, 1, R32(c.eax + 0x14u));  // 0025DE30 movss xmm1, dword ptr [eax+0x14]
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 0025DE35 movss xmm0, dword ptr [eax+0x18]
        goto loc_0025DE60;  // 0025DE3A jmp 0x0025DE60
    }
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0025DE3C movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0025DE42 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0025DE48 movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0025DE4E movss xmm3, dword ptr [esp+0x18]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 0025DE54 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 5, R32(c.esp + 0x10u));  // 0025DE5A movss xmm5, dword ptr [esp+0x10]
loc_0025DE60:
    W32(c.edi + 0xE0u, c.xmm[5].u[0]);  // 0025DE60 movss [edi+0xE0], xmm5
    W32(c.edi + 0xE4u, c.xmm[4].u[0]);  // 0025DE68 movss [edi+0xE4], xmm4
    W32(c.edi + 0xE8u, c.xmm[3].u[0]);  // 0025DE70 movss [edi+0xE8], xmm3
    W32(c.edi + 0xF0u, c.xmm[2].u[0]);  // 0025DE78 movss [edi+0xF0], xmm2
    W32(c.edi + 0xF4u, c.xmm[1].u[0]);  // 0025DE80 movss [edi+0xF4], xmm1
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);  // 0025DE88 movss [edi+0xF8], xmm0
    CallAt(c, 0x002D7FE0, 0x0025DE95);  // 0025DE90 call 0x002D7FE0
    c.ecx = uint32_t(R8(c.edi + 0x3u));  // 0025DE95 movzx ecx, byte ptr [edi+0x03]
    Push(c, 0x1u);  // 0025DE99 push 0x01
    CallAt(c, 0x0024ACC0, 0x0025DEA0);  // 0025DE9B call 0x0024ACC0
    c.esp = c.esp + 0x4u;  // 0025DEA0 add esp, 0x04
    c.edi = Pop(c);  // 0025DEA3 pop edi
    c.esi = Pop(c);  // 0025DEA4 pop esi
    c.esp = c.ebp;  // 0025DEA5 mov esp, ebp
    c.ebp = Pop(c);  // 0025DEA7 pop ebp
    return Ret(c);  // 0025DEA8 ret
}

// SetMoverState (0025E000): sets a mover's state and position
void SetMoverState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 0025E000 push ebx
    Push(c, c.esi);  // 0025E001 push esi
    c.esi = c.ecx;  // 0025E002 mov esi, ecx
    c.ecx = R32(c.esi + 0x2A4u);  // 0025E004 mov ecx, [esi+0x2A4]
    Push(c, c.edi);  // 0025E00A push edi
    c.edi = c.eax;  // 0025E00B mov edi, eax
    c.eax = c.ecx;  // 0025E00D mov eax, ecx
    c.eax = c.eax & 0x100u;  // 0025E00F and eax, 0x100
    c.ebx = 0u;  // 0025E014 xor ebx, ebx
    if ((c.ecx & 0x800u) != 0) c.eax = c.ebx;  // 0025E016 test ch, 0x08; 0025E019 cmovnz eax, ebx
    ua = c.edx; ub = 0xAu;
    W8(c.esi + 0x298u, uint8_t((c.edx & 0xFF)));  // 0025E01F mov byte ptr [esi+0x298], dl
    W32(c.esi + 0x18u, c.edi);  // 0025E025 mov [esi+0x18], edi
    W32(c.esi + 0x3Cu, c.edi);  // 0025E028 mov [esi+0x3C], edi
    if (ua > ub) goto loc_0025E3AA;  // 0025E02B jnbe 0x0025E3AA
    switch (R32(c.edx * 4 + 0x25E41Cu)) {  // 0025E031 jmp [edx*4+0x25E41C]
    case 0x25E038u: goto loc_0025E038;
    case 0x25E05Bu: goto loc_0025E05B;
    case 0x25E07Eu: goto loc_0025E07E;
    case 0x25E158u: goto loc_0025E158;
    case 0x25E1E9u: goto loc_0025E1E9;
    case 0x25E0A1u: goto loc_0025E0A1;
    case 0x25E0FEu: goto loc_0025E0FE;
    case 0x25E260u: goto loc_0025E260;
    case 0x25E283u: goto loc_0025E283;
    case 0x25E309u: goto loc_0025E309;
    default: return Jump(c, R32(c.edx * 4 + 0x25E41Cu));
    }
loc_0025E038:
    c.eax = R32(c.esi + 0x2C0u);  // 0025E038 mov eax, [esi+0x2C0]
    W32(c.esi + 0x20u, c.eax);  // 0025E03E mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2C4u);  // 0025E041 mov ecx, [esi+0x2C4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E047 mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2C8u);  // 0025E04A mov edx, [esi+0x2C8]
    W32(c.esi + 0x28u, c.edx);  // 0025E050 mov [esi+0x28], edx
    W32(c.esi + 0x14u, c.ebx);  // 0025E053 mov [esi+0x14], ebx
    goto loc_0025E3A4;  // 0025E056 jmp 0x0025E3A4
loc_0025E05B:
    c.eax = R32(c.esi + 0x2D0u);  // 0025E05B mov eax, [esi+0x2D0]
    W32(c.esi + 0x20u, c.eax);  // 0025E061 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2D4u);  // 0025E064 mov ecx, [esi+0x2D4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E06A mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2D8u);  // 0025E06D mov edx, [esi+0x2D8]
    W32(c.esi + 0x28u, c.edx);  // 0025E073 mov [esi+0x28], edx
    W32(c.esi + 0x14u, c.ebx);  // 0025E076 mov [esi+0x14], ebx
    goto loc_0025E3AA;  // 0025E079 jmp 0x0025E3AA
loc_0025E07E:
    c.eax = R32(c.esi + 0x2E0u);  // 0025E07E mov eax, [esi+0x2E0]
    W32(c.esi + 0x20u, c.eax);  // 0025E084 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2E4u);  // 0025E087 mov ecx, [esi+0x2E4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E08D mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2E8u);  // 0025E090 mov edx, [esi+0x2E8]
    W32(c.esi + 0x28u, c.edx);  // 0025E096 mov [esi+0x28], edx
    W32(c.esi + 0x14u, c.ebx);  // 0025E099 mov [esi+0x14], ebx
    goto loc_0025E3AA;  // 0025E09C jmp 0x0025E3AA
loc_0025E0A1:
    c.eax = R32(c.esi + 0x2D0u);  // 0025E0A1 mov eax, [esi+0x2D0]
    c.xmm[4].f[0] = float(int32_t(R32(c.esi + 0x1Cu)));  // 0025E0A7 cvtsi2ss xmm4, [esi+0x1C]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0025E0AC movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esi + 0x20u, c.eax);  // 0025E0B4 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2D4u);  // 0025E0B7 mov ecx, [esi+0x2D4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E0BD mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2D8u);  // 0025E0C0 mov edx, [esi+0x2D8]
    W32(c.esi + 0x28u, c.edx);  // 0025E0C6 mov [esi+0x28], edx
    LoadSS(c, 1, R32(c.esi + 0x2E0u));  // 0025E0C9 movss xmm1, dword ptr [esi+0x2E0]
    LoadSS(c, 2, R32(c.esi + 0x2E4u));  // 0025E0D1 movss xmm2, dword ptr [esi+0x2E4]
    LoadSS(c, 3, R32(c.esi + 0x2E8u));  // 0025E0D9 movss xmm3, dword ptr [esi+0x2E8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x2D0u);  // 0025E0E1 subss xmm1, [esi+0x2D0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x2D4u);  // 0025E0E9 subss xmm2, [esi+0x2D4]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x2D8u);  // 0025E0F1 subss xmm3, [esi+0x2D8]
    goto loc_0025E1B8;  // 0025E0F9 jmp 0x0025E1B8
loc_0025E0FE:
    c.eax = R32(c.esi + 0x2E0u);  // 0025E0FE mov eax, [esi+0x2E0]
    c.xmm[4].f[0] = float(int32_t(R32(c.esi + 0x1Cu)));  // 0025E104 cvtsi2ss xmm4, [esi+0x1C]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0025E109 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esi + 0x20u, c.eax);  // 0025E111 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2E4u);  // 0025E114 mov ecx, [esi+0x2E4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E11A mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2E8u);  // 0025E11D mov edx, [esi+0x2E8]
    W32(c.esi + 0x28u, c.edx);  // 0025E123 mov [esi+0x28], edx
    LoadSS(c, 1, R32(c.esi + 0x2D0u));  // 0025E126 movss xmm1, dword ptr [esi+0x2D0]
    LoadSS(c, 2, R32(c.esi + 0x2D4u));  // 0025E12E movss xmm2, dword ptr [esi+0x2D4]
    LoadSS(c, 3, R32(c.esi + 0x2D8u));  // 0025E136 movss xmm3, dword ptr [esi+0x2D8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x2E0u);  // 0025E13E subss xmm1, [esi+0x2E0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x2E4u);  // 0025E146 subss xmm2, [esi+0x2E4]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x2E8u);  // 0025E14E subss xmm3, [esi+0x2E8]
    goto loc_0025E1B8;  // 0025E156 jmp 0x0025E1B8
loc_0025E158:
    c.eax = R32(c.esi + 0x2C0u);  // 0025E158 mov eax, [esi+0x2C0]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0025E15E movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esi + 0x20u, c.eax);  // 0025E166 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2C4u);  // 0025E169 mov ecx, [esi+0x2C4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E16F mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2C8u);  // 0025E172 mov edx, [esi+0x2C8]
    W32(c.esi + 0x28u, c.edx);  // 0025E178 mov [esi+0x28], edx
    LoadSS(c, 1, R32(c.esi + 0x2D0u));  // 0025E17B movss xmm1, dword ptr [esi+0x2D0]
    LoadSS(c, 2, R32(c.esi + 0x2D4u));  // 0025E183 movss xmm2, dword ptr [esi+0x2D4]
    LoadSS(c, 3, R32(c.esi + 0x2D8u));  // 0025E18B movss xmm3, dword ptr [esi+0x2D8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x2C0u);  // 0025E193 subss xmm1, [esi+0x2C0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x2C4u);  // 0025E19B subss xmm2, [esi+0x2C4]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x2C8u);  // 0025E1A3 subss xmm3, [esi+0x2C8]
loc_0025E1AB:
    c.eax = R32(c.esi + 0x320u);  // 0025E1AB mov eax, [esi+0x320]
loc_0025E1B1:
    c.xmm[4].f[0] = float(int32_t(c.eax));  // 0025E1B1 cvtsi2ss xmm4, eax
    W32(c.esi + 0x1Cu, c.eax);  // 0025E1B5 mov [esi+0x1C], eax
loc_0025E1B8:
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 0025E1B8 divss xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 0025E1BC movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0025E1BF mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 0025E1C3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0025E1C6 mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0025E1CA mulss xmm0, xmm3
    W32(c.esi + 0x2Cu, c.xmm[4].u[0]);  // 0025E1CE movss [esi+0x2C], xmm4
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 0025E1D3 movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 0025E1D8 movss [esi+0x34], xmm0
    W32(c.esi + 0x14u, 0x3u);  // 0025E1DD mov dword ptr [esi+0x14], 0x03
    goto loc_0025E3AA;  // 0025E1E4 jmp 0x0025E3AA
loc_0025E1E9:
    c.eax = R32(c.esi + 0x2D0u);  // 0025E1E9 mov eax, [esi+0x2D0]
    LoadSS(c, 0, R32(c.esi + 0x300u));  // 0025E1EF movss xmm0, dword ptr [esi+0x300]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0025E1FE movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esi + 0x20u, c.eax);  // 0025E206 mov [esi+0x20], eax
    c.ecx = R32(c.esi + 0x2D4u);  // 0025E209 mov ecx, [esi+0x2D4]
    W32(c.esi + 0x24u, c.ecx);  // 0025E20F mov [esi+0x24], ecx
    c.edx = R32(c.esi + 0x2D8u);  // 0025E212 mov edx, [esi+0x2D8]
    W32(c.esi + 0x28u, c.edx);  // 0025E218 mov [esi+0x28], edx
    LoadSS(c, 1, R32(c.esi + 0x2C0u));  // 0025E21B movss xmm1, dword ptr [esi+0x2C0]
    LoadSS(c, 2, R32(c.esi + 0x2C4u));  // 0025E223 movss xmm2, dword ptr [esi+0x2C4]
    LoadSS(c, 3, R32(c.esi + 0x2C8u));  // 0025E22B movss xmm3, dword ptr [esi+0x2C8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x2D0u);  // 0025E233 subss xmm1, [esi+0x2D0]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x2D4u);  // 0025E23B subss xmm2, [esi+0x2D4]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x2D8u);  // 0025E243 subss xmm3, [esi+0x2D8]
    SetHigh8(c.eax, LahfOf_a3r10(fa, fb));  // 0025E24B lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0025E1AB;  // 0025E24F jnp 0x0025E1AB
    c.eax = R32(c.esi + 0x324u);  // 0025E255 mov eax, [esi+0x324]
    goto loc_0025E1B1;  // 0025E25B jmp 0x0025E1B1
loc_0025E260:
    c.eax = R32(c.esi + 0x150u);  // 0025E260 mov eax, [esi+0x150]
    W32(c.esi + 0x44u, c.eax);  // 0025E266 mov [esi+0x44], eax
    c.ecx = R32(c.esi + 0x154u);  // 0025E269 mov ecx, [esi+0x154]
    W32(c.esi + 0x48u, c.ecx);  // 0025E26F mov [esi+0x48], ecx
    c.edx = R32(c.esi + 0x158u);  // 0025E272 mov edx, [esi+0x158]
    W32(c.esi + 0x4Cu, c.edx);  // 0025E278 mov [esi+0x4C], edx
    W32(c.esi + 0x38u, c.ebx);  // 0025E27B mov [esi+0x38], ebx
    goto loc_0025E3AA;  // 0025E27E jmp 0x0025E3AA
loc_0025E283:
    c.xmm[0] = X86Xmm{};  // 0025E283 xorps xmm0, xmm0
    ua = c.eax; ub = c.ebx;
    c.eax = R32(c.esi + 0x320u);  // 0025E288 mov eax, [esi+0x320]
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 0025E28E movss [esi+0x4C], xmm0
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0025E293 movss [esi+0x48], xmm0
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 0025E298 movss [esi+0x44], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0025E29D cvtsi2ss xmm0, eax
    if (ua != ub) {  // 0025E2A1 jz 0x0025E2AF
        LoadSS(c, 1, R32(0x83EBECu));  // 0025E2A3 movss xmm1, dword ptr [0x0083EBEC]
        c.eax = c.eax + c.eax;  // 0025E2AB add eax, eax
        goto loc_0025E2B7;  // 0025E2AD jmp 0x0025E2B7
    }
    LoadSS(c, 1, R32(0x83EB9Cu));  // 0025E2AF movss xmm1, dword ptr [0x0083EB9C]
loc_0025E2B7:
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0025E2B7 divss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x2F4u));  // 0025E2BB movss xmm0, dword ptr [esi+0x2F4]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0025E2C3 mulss xmm0, xmm1
    W32(c.esi + 0x40u, c.eax);  // 0025E2C7 mov [esi+0x40], eax
    LoadSS(c, 1, R32(c.esi + 0x390u));  // 0025E2CA movss xmm1, dword ptr [esi+0x390]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025E2D2 mulss xmm1, xmm0
    W32(c.esi + 0x50u, c.xmm[1].u[0]);  // 0025E2D6 movss [esi+0x50], xmm1
    LoadSS(c, 1, R32(c.esi + 0x394u));  // 0025E2DB movss xmm1, dword ptr [esi+0x394]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025E2E3 mulss xmm1, xmm0
    W32(c.esi + 0x54u, c.xmm[1].u[0]);  // 0025E2E7 movss [esi+0x54], xmm1
    LoadSS(c, 1, R32(c.esi + 0x398u));  // 0025E2EC movss xmm1, dword ptr [esi+0x398]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0025E2F4 mulss xmm1, xmm0
    W32(c.esi + 0x58u, c.xmm[1].u[0]);  // 0025E2F8 movss [esi+0x58], xmm1
    W32(c.esi + 0x38u, 0x3u);  // 0025E2FD mov dword ptr [esi+0x38], 0x03
    goto loc_0025E3AA;  // 0025E304 jmp 0x0025E3AA
loc_0025E309:
    ua = c.eax; ub = c.ebx;
    LoadSS(c, 0, R32(c.esi + 0x390u));  // 0025E30B movss xmm0, dword ptr [esi+0x390]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2F4u);  // 0025E313 mulss xmm0, [esi+0x2F4]
    c.ecx = R32(c.esi + 0x320u);  // 0025E31B mov ecx, [esi+0x320]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 0025E321 movss xmm1, dword ptr [0x0083EB9C]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 0025E329 movss [esi+0x44], xmm0
    LoadSS(c, 0, R32(c.esi + 0x394u));  // 0025E32E movss xmm0, dword ptr [esi+0x394]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2F4u);  // 0025E336 mulss xmm0, [esi+0x2F4]
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0025E33E movss [esi+0x48], xmm0
    LoadSS(c, 0, R32(c.esi + 0x398u));  // 0025E343 movss xmm0, dword ptr [esi+0x398]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x2F4u);  // 0025E34B mulss xmm0, [esi+0x2F4]
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 0025E353 movss [esi+0x4C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0025E358 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0025E35C divss xmm1, xmm0
    W32(c.esi + 0x40u, c.ecx);  // 0025E360 mov [esi+0x40], ecx
    if (ua != ub) {  // 0025E363 jz 0x0025E372
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 0025E365 mulss xmm1, [0x0083EB24]
        c.ecx = c.ecx + c.ecx;  // 0025E36D add ecx, ecx
        W32(c.esi + 0x40u, c.ecx);  // 0025E36F mov [esi+0x40], ecx
    }
    c.xmm[0] = X86Xmm{};  // 0025E372 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0025E375 subss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0025E379 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x44u);  // 0025E37C mulss xmm1, [esi+0x44]
    W32(c.esi + 0x50u, c.xmm[1].u[0]);  // 0025E381 movss [esi+0x50], xmm1
    c.xmm[1] = c.xmm[0];  // 0025E386 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x48u);  // 0025E389 mulss xmm1, [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x4Cu);  // 0025E38E mulss xmm0, [esi+0x4C]
    W32(c.esi + 0x54u, c.xmm[1].u[0]);  // 0025E393 movss [esi+0x54], xmm1
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 0025E398 movss [esi+0x58], xmm0
    W32(c.esi + 0x38u, 0x3u);  // 0025E39D mov dword ptr [esi+0x38], 0x03
loc_0025E3A4:
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));  // 0025E3A4 mov byte ptr [esi+0x297], bl
loc_0025E3AA:
    c.eax = R32(0x98540Cu);  // 0025E3AA mov eax, [0x0098540C]
    c.ecx = c.esi + 0x140u;  // 0025E3AF lea ecx, [esi+0x140]
    c.edi = c.esi + 0x14u;  // 0025E3B5 lea edi, [esi+0x14]
    CallAt(c, 0x002D62C0, 0x0025E3BD);  // 0025E3B8 call 0x002D62C0
    if ((uint32_t(R8(c.esi + 0xD4u)) & 0x1u) != 0) {  // 0025E3C4 jz 0x0025E3CE
        if (R32(c.esi + 0x134u) == c.ebx) goto loc_0025E3D5;  // 0025E3CC jz 0x0025E3D5
    }
    c.edi = c.esi;  // 0025E3CE mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0025E3D5);  // 0025E3D0 call 0x002D7FE0
loc_0025E3D5:
    c.eax = R32(c.esi + 0x2A4u);  // 0025E3D5 mov eax, [esi+0x2A4]
    if ((((c.eax >> 8) & 0xFF) & 0x10u) == 0) goto loc_0025E3FC;  // 0025E3DE jz 0x0025E3FC
    c.eax = uint32_t(R8(c.esi + 0x298u));  // 0025E3E0 movzx eax, byte ptr [esi+0x298]
    ua = c.eax; ub = 0x7u;
    c.eax = c.eax - 0x7u;  // 0025E3E7 sub eax, 0x07
    if (ua == ub) goto loc_0025E400;  // 0025E3EA jz 0x0025E400
    c.eax = c.eax - 1u;  // 0025E3EC dec eax
    if (c.eax != 0) goto loc_0025E408;  // 0025E3ED jnz 0x0025E408
loc_0025E3EF:
    c.edx = R32(0x95F4F4u);  // 0025E3EF mov edx, [0x0095F4F4]
    Push(c, c.esi);  // 0025E3F5 push esi
    Push(c, c.edx);  // 0025E3F6 push edx
    CallAt(c, 0x002E8EF0, 0x0025E3FC);  // 0025E3F7 call 0x002E8EF0
loc_0025E3FC:
    c.edi = Pop(c);  // 0025E3FC pop edi
    c.esi = Pop(c);  // 0025E3FD pop esi
    c.ebx = Pop(c);  // 0025E3FE pop ebx
    return Ret(c);  // 0025E3FF ret
loc_0025E400:
    if (R32(c.esi + 0x3B4u) != c.ebx) goto loc_0025E3EF;  // 0025E406 jnz 0x0025E3EF
loc_0025E408:
    c.eax = c.esi;  // 0025E408 mov eax, esi
    c.esi = R32(0x95F4F4u);  // 0025E40A mov esi, [0x0095F4F4]
    CallAt(c, 0x002C5EF0, 0x0025E415);  // 0025E410 call 0x002C5EF0
    c.edi = Pop(c);  // 0025E415 pop edi
    c.esi = Pop(c);  // 0025E416 pop esi
    c.ebx = Pop(c);  // 0025E417 pop ebx
    return Ret(c);  // 0025E418 ret
}

// Turret_GetTargetAimPoint (0025F310): works out where a turret should aim at its target
void Turret_GetTargetAimPoint(X86Context& c) {
    uint32_t jt = 0;
    c.esp = c.esp - 0x58u;  // 0025F310 sub esp, 0x58
    Push(c, c.ebx);  // 0025F313 push ebx
    c.ebx = R32(c.esp + 0x68u);  // 0025F314 mov ebx, [esp+0x68]
    Push(c, c.ebp);  // 0025F318 push ebp
    c.ebp = R32(c.esp + 0x68u);  // 0025F319 mov ebp, [esp+0x68]
    Push(c, c.esi);  // 0025F31D push esi
    Push(c, c.edi);  // 0025F31E push edi
    c.ecx = c.ebx;  // 0025F31F mov ecx, ebx
    c.eax = c.ebp;  // 0025F321 mov eax, ebp
    CallAt(c, 0x002066E0, 0x0025F328);  // 0025F323 call 0x002066E0
    if ((uint32_t(R8(0x98EE4Cu)) & 0x1u) == 0) {  // 0025F32F jnz 0x0025F34D
        c.eax = R32(0x98EE4Cu);  // 0025F331 mov eax, [0x0098EE4C]
        c.eax = c.eax | 0x1u;  // 0025F336 or eax, 0x01
        c.edx = 0x8389C0u;  // 0025F339 mov edx, 0x8389C0
        W32(0x98EE4Cu, c.eax);  // 0025F33E mov [0x0098EE4C], eax
        CallAt(c, 0x00292FE0, 0x0025F348);  // 0025F343 call 0x00292FE0
        W32(0x98EE48u, c.eax);  // 0025F348 mov [0x0098EE48], eax
    }
    c.edi = R32(c.esp + 0x6Cu);  // 0025F34D mov edi, [esp+0x6C]
    c.eax = R32(c.edi + 0x22Cu);  // 0025F351 mov eax, [edi+0x22C]
    if (c.eax == 0) goto loc_0025F50E;  // 0025F359 jz 0x0025F50E
    c.esi = R32(0x98EE48u);  // 0025F35F mov esi, [0x0098EE48]
    CallAt(c, 0x0023AEA0, 0x0025F36A);  // 0025F365 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_0025F50E;  // 0025F36C jl 0x0025F50E
    c.ecx = c.esp + 0x28u;  // 0025F372 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0025F376 push ecx
    Push(c, c.eax);  // 0025F377 push eax
    Push(c, c.edi);  // 0025F378 push edi
    CallAt(c, 0x002E3780, 0x0025F37E);  // 0025F379 call 0x002E3780
    c.eax = R32(c.ebp + 0x30u);  // 0025F37E mov eax, [ebp+0x30]
    c.esp = c.esp + 0xCu;  // 0025F381 add esp, 0x0C
    if (c.eax == 0x1u) goto loc_0025F50E;  // 0025F387 jz 0x0025F50E
    LoadSS(c, 0, R32(c.ebx));  // 0025F38D movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 0025F391 subss xmm0, [esp+0x58]
    c.ebp = R32(c.edi + 0x24Cu);  // 0025F397 mov ebp, [edi+0x24C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025F39D movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0025F3A3 movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 0025F3A8 subss xmm0, [esp+0x5C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025F3AE movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0025F3B4 movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 0025F3B9 subss xmm0, [esp+0x60]
    c.edi = c.esp + 0x1Cu;  // 0025F3BF lea edi, [esp+0x1C]
    c.esi = c.esp + 0x10u;  // 0025F3C3 lea esi, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0025F3C7 movss [esp+0x18], xmm0
    CallAt(c, 0x002A0210, 0x0025F3D2);  // 0025F3CD call 0x002A0210
    c.esi = R32(c.esp + 0x6Cu);  // 0025F3D2 mov esi, [esp+0x6C]
    c.edx = R32(c.esi + 0x154u);  // 0025F3D6 mov edx, [esi+0x154]
    c.eax = R32(c.esp + 0x20u);  // 0025F3DC mov eax, [esp+0x20]
    Push(c, c.edx);  // 0025F3E0 push edx
    Push(c, c.eax);  // 0025F3E1 push eax
    CallAt(c, 0x002974A0, 0x0025F3E7);  // 0025F3E2 call 0x002974A0
    c.edi = R32(c.esp + 0x84u);  // 0025F3E7 mov edi, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 0025F3EE add esp, 0x08
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 0025F3F1 movss [edi+0x04], xmm0
    if (c.xmm[0].f[0] > F(c.ebp + 0x38u)) goto loc_0025F50E;  // 0025F3FA jnbe 0x0025F50E
    LoadSS(c, 1, R32(c.ebp + 0x30u));  // 0025F400 movss xmm1, dword ptr [ebp+0x30]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0025F50E;  // 0025F408 jnbe 0x0025F50E
    c.eax = R32(c.esp + 0x78u);  // 0025F40E mov eax, [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0025F412 movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0025F418 movss xmm1, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 0025F41E movss xmm2, dword ptr [esp+0x60]
    W32(c.eax, c.xmm[0].u[0]);  // 0025F424 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0025F428 movss [eax+0x04], xmm1
    W32(c.eax + 0x8u, c.xmm[2].u[0]);  // 0025F42D movss [eax+0x08], xmm2
    if (uint32_t(R8(c.ebp + 0x1u)) == 0x1u) goto loc_0025F555;  // 0025F436 jz 0x0025F555
    c.ecx = R32(c.esp + 0x70u);  // 0025F43C mov ecx, [esp+0x70]
    c.eax = R32(c.ecx);  // 0025F440 mov eax, [ecx]
    LoadSS(c, 3, R32(c.eax + 0x140u));  // 0025F442 movss xmm3, dword ptr [eax+0x140]
    c.edx = R32(c.esi + 0x150u);  // 0025F44A mov edx, [esi+0x150]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0025F450 subss xmm3, xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0025F454 movss xmm0, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0025F45C subss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025F460 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0025F466 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0025F46E subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBA8u);  // 0025F472 addss xmm0, [0x0083EBA8]
    Push(c, c.edx);  // 0025F47A push edx
    c.esi = c.esp + 0x14u;  // 0025F47B lea esi, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0025F47F movss [esp+0x14], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025F485 movss [esp+0x1C], xmm0
    CallAt(c, 0x002A0EA0, 0x0025F490);  // 0025F48B call 0x002A0EA0
    Push(c, c.ecx);  // 0025F490 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0025F491 movss [esp], xmm0
    CallAt(c, 0x002974A0, 0x0025F49B);  // 0025F496 call 0x002974A0
    c.esp = c.esp + 0x8u;  // 0025F49B add esp, 0x08
    W32(c.edi, c.xmm[0].u[0]);  // 0025F49E movss [edi], xmm0
    if (c.xmm[0].f[0] > F(c.ebp + 0x34u)) {  // 0025F4A6 jbe 0x0025F4AF
        c.esi = 0x1u;  // 0025F4A8 mov esi, 0x01
        goto loc_0025F4BB;  // 0025F4AD jmp 0x0025F4BB
    }
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0025F4AF movss xmm1, dword ptr [ebp+0x2C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025F518;  // 0025F4B7 jbe 0x0025F518
    c.esi = 0u;  // 0025F4B9 xor esi, esi
loc_0025F4BB:
    c.eax = R32(c.esp + 0x6Cu);  // 0025F4BB mov eax, [esp+0x6C]
    c.ecx = R32(c.eax + 0x150u);  // 0025F4BF mov ecx, [eax+0x150]
    c.edx = R32(c.esp + 0x1Cu);  // 0025F4C5 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0025F4C9 push ecx
    Push(c, c.edx);  // 0025F4CA push edx
    CallAt(c, 0x002974A0, 0x0025F4D0);  // 0025F4CB call 0x002974A0
    c.esp = c.esp + 0x8u;  // 0025F4D0 add esp, 0x08
    W32(c.edi, c.xmm[0].u[0]);  // 0025F4D3 movss [edi], xmm0
    if (!(c.xmm[0].f[0] > F(c.ebp + 0x34u))) goto loc_0025F500;  // 0025F4DB jbe 0x0025F500
    jt = c.esi;  // 0025F4DD test esi, esi
loc_0025F4DF:
    if (jt != 0) goto loc_0025F50E;  // 0025F4DF jnz 0x0025F50E (on the test of either path)
loc_0025F4E1:
    c.xmm[0] = X86Xmm{};  // 0025F4E1 xorps xmm0, xmm0
    W32(c.edi, c.xmm[0].u[0]);  // 0025F4E4 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0025F4E8 movss xmm0, dword ptr [esp+0x60]
    c.edi = Pop(c);  // 0025F4EE pop edi
    c.esi = Pop(c);  // 0025F4EF pop esi
    c.ebp = Pop(c);  // 0025F4F0 pop ebp
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0025F4F1 movss [ebx+0x08], xmm0
    c.eax = 0x1u;  // 0025F4F6 mov eax, 0x01
    c.ebx = Pop(c);  // 0025F4FB pop ebx
    c.esp = c.esp + 0x58u;  // 0025F4FC add esp, 0x58
    return Ret(c);  // 0025F4FF ret
loc_0025F500:
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0025F500 movss xmm1, dword ptr [ebp+0x2C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025F548;  // 0025F508 jbe 0x0025F548
    if (c.esi != 0) goto loc_0025F4E1;  // 0025F50C jnz 0x0025F4E1
loc_0025F50E:
    c.edi = Pop(c);  // 0025F50E pop edi
    c.esi = Pop(c);  // 0025F50F pop esi
    c.ebp = Pop(c);  // 0025F510 pop ebp
    c.eax = 0u;  // 0025F511 xor eax, eax
    c.ebx = Pop(c);  // 0025F513 pop ebx
    c.esp = c.esp + 0x58u;  // 0025F514 add esp, 0x58
    return Ret(c);  // 0025F517 ret
loc_0025F518:
    c.eax = R32(c.esp + 0x70u);  // 0025F518 mov eax, [esp+0x70]
    c.ecx = R32(c.eax);  // 0025F51C mov ecx, [eax]
    c.edx = R32(c.ecx + 0x140u);  // 0025F51E mov edx, [ecx+0x140]
    W32(c.ebx, c.edx);  // 0025F524 mov [ebx], edx
    c.ecx = R32(c.eax);  // 0025F526 mov ecx, [eax]
    c.edx = R32(c.ecx + 0x144u);  // 0025F528 mov edx, [ecx+0x144]
    W32(c.ebx + 0x4u, c.edx);  // 0025F52E mov [ebx+0x04], edx
    c.eax = R32(c.eax);  // 0025F531 mov eax, [eax]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0025F533 movss xmm0, dword ptr [eax+0x148]
loc_0025F53B:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBA8u);  // 0025F53B addss xmm0, [0x0083EBA8]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0025F543 movss [ebx+0x08], xmm0
loc_0025F548:
    c.edi = Pop(c);  // 0025F548 pop edi
    c.esi = Pop(c);  // 0025F549 pop esi
    c.ebp = Pop(c);  // 0025F54A pop ebp
    c.eax = 0x1u;  // 0025F54B mov eax, 0x01
    c.ebx = Pop(c);  // 0025F550 pop ebx
    c.esp = c.esp + 0x58u;  // 0025F551 add esp, 0x58
    return Ret(c);  // 0025F554 ret
loc_0025F555:
    c.ecx = R32(c.esi + 0x150u);  // 0025F555 mov ecx, [esi+0x150]
    c.edx = R32(c.esp + 0x1Cu);  // 0025F55B mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0025F55F push ecx
    Push(c, c.edx);  // 0025F560 push edx
    CallAt(c, 0x002974A0, 0x0025F566);  // 0025F561 call 0x002974A0
    c.esp = c.esp + 0x8u;  // 0025F566 add esp, 0x08
    W32(c.edi, c.xmm[0].u[0]);  // 0025F569 movss [edi], xmm0
    if (c.xmm[0].f[0] > F(c.ebp + 0x34u)) {  // 0025F571 jbe 0x0025F57D
        W32(c.esp + 0x6Cu, 0x1u);  // 0025F573 mov dword ptr [esp+0x6C], 0x01
        goto loc_0025F58F;  // 0025F57B jmp 0x0025F58F
    }
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0025F57D movss xmm1, dword ptr [ebp+0x2C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0025F548;  // 0025F585 jbe 0x0025F548
    W32(c.esp + 0x6Cu, 0x0u);  // 0025F587 mov dword ptr [esp+0x6C], 0x00
loc_0025F58F:
    c.eax = R32(c.esp + 0x70u);  // 0025F58F mov eax, [esp+0x70]
    c.eax = R32(c.eax);  // 0025F593 mov eax, [eax]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0025F595 movss xmm0, dword ptr [eax+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 0025F59D subss xmm0, [esp+0x58]
    c.ecx = R32(c.esi + 0x150u);  // 0025F5A3 mov ecx, [esi+0x150]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0025F5A9 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0025F5AF movss xmm0, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 0025F5B7 subss xmm0, [esp+0x5C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0025F5BD movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0025F5C3 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 0025F5CB subss xmm0, [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBA8u);  // 0025F5D1 addss xmm0, [0x0083EBA8]
    Push(c, c.ecx);  // 0025F5D9 push ecx
    c.esi = c.esp + 0x14u;  // 0025F5DA lea esi, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0025F5DE movss [esp+0x1C], xmm0
    CallAt(c, 0x002A0EA0, 0x0025F5E9);  // 0025F5E4 call 0x002A0EA0
    Push(c, c.ecx);  // 0025F5E9 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0025F5EA movss [esp], xmm0
    CallAt(c, 0x002974A0, 0x0025F5F4);  // 0025F5EF call 0x002974A0
    c.esp = c.esp + 0x8u;  // 0025F5F4 add esp, 0x08
    W32(c.edi, c.xmm[0].u[0]);  // 0025F5F7 movss [edi], xmm0
    if (c.xmm[0].f[0] > F(c.ebp + 0x34u)) {  // 0025F5FF jbe 0x0025F60C
        c.eax = R32(c.esp + 0x6Cu);  // 0025F601 mov eax, [esp+0x6C]
        jt = c.eax;  // 0025F605 test eax, eax
        goto loc_0025F4DF;  // 0025F607 jmp 0x0025F4DF
    }
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0025F60C movss xmm1, dword ptr [ebp+0x2C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0025F614 jbe 0x0025F627
        c.eax = R32(c.esp + 0x6Cu);  // 0025F616 mov eax, [esp+0x6C]
        if (c.eax == 0) goto loc_0025F50E;  // 0025F61C jz 0x0025F50E
        goto loc_0025F4E1;  // 0025F622 jmp 0x0025F4E1
    }
    c.eax = R32(c.esp + 0x70u);  // 0025F627 mov eax, [esp+0x70]
    c.edx = R32(c.eax);  // 0025F62B mov edx, [eax]
    c.ecx = R32(c.edx + 0x140u);  // 0025F62D mov ecx, [edx+0x140]
    W32(c.ebx, c.ecx);  // 0025F633 mov [ebx], ecx
    c.edx = R32(c.eax);  // 0025F635 mov edx, [eax]
    c.ecx = R32(c.edx + 0x144u);  // 0025F637 mov ecx, [edx+0x144]
    W32(c.ebx + 0x4u, c.ecx);  // 0025F63D mov [ebx+0x04], ecx
    c.edx = R32(c.eax);  // 0025F640 mov edx, [eax]
    LoadSS(c, 0, R32(c.edx + 0x148u));  // 0025F642 movss xmm0, dword ptr [edx+0x148]
    goto loc_0025F53B;  // 0025F64A jmp 0x0025F53B
}

// Think_DropToFloor (00265630): drops an item to the floor
void Think_DropToFloor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00265630 push ebp
    c.ebp = c.esp;  // 00265631 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00265633 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 00265636 sub esp, 0x68
    Push(c, c.ebx);  // 00265639 push ebx
    Push(c, c.esi);  // 0026563A push esi
    c.esi = R32(c.ebp + 0x8u);  // 0026563B mov esi, [ebp+0x08]
    c.ebx = 0u;  // 0026563E xor ebx, ebx
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x60u, c.ebx);  // 00265642 mov [esp+0x60], ebx
    if (ua == ub) goto loc_002656A3;  // 00265646 jz 0x002656A3
    if (int32_t(R32(c.esi + 0x458u)) >= int32_t(c.ebx)) goto loc_002656A3;  // 0026564E jnl 0x002656A3
    c.eax = c.esi + 0x140u;  // 00265650 lea eax, [esi+0x140]
    c.ecx = R32(c.eax);  // 00265656 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00265658 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0026565B mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0026565F mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 00265662 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00265666 mov edx, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00265669 mov [esp+0x1C], edx
    c.edx = c.esp + 0x10u;  // 0026566D lea edx, [esp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 00265671 mov [esp+0x18], ecx
    CallAt(c, 0x0023CC80, 0x0026567A);  // 00265675 call 0x0023CC80
    ua = c.eax; ub = c.ebx;
    W32(c.esi + 0x458u, c.eax);  // 0026567C mov [esi+0x458], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002656A3;  // 00265682 jnl 0x002656A3
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00265684 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB5Cu);  // 0026568A addss xmm0, [0x0083EB5C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00265692 movss [esp+0x18], xmm0
    CallAt(c, 0x0023CC80, 0x0026569D);  // 00265698 call 0x0023CC80
    W32(c.esi + 0x458u, c.eax);  // 0026569D mov [esi+0x458], eax
loc_002656A3:
    if (R32(0x95BF0Cu) != c.ebx) goto loc_00265735;  // 002656A9 jnz 0x00265735
    c.eax = R32(c.esi + 0x458u);  // 002656AF mov eax, [esi+0x458]
    if (int32_t(c.eax) >= int32_t(c.ebx)) {  // 002656B7 jl 0x002656DB
        c.ecx = R32(0x95F6B8u);  // 002656B9 mov ecx, [0x0095F6B8]
        c.edx = R32(c.ecx + 0x18u);  // 002656BF mov edx, [ecx+0x18]
        c.ecx = R32(c.ecx + 0x1Cu);  // 002656C2 mov ecx, [ecx+0x1C]
        if (c.eax >= c.edx) c.eax = c.ebx;  // 002656C5 cmp eax, edx; 002656C7 cmovnb eax, ebx
        c.eax = c.eax + c.eax * 4;  // 002656CA lea eax, [eax+eax*4]
        c.eax = c.eax << 4u;  // 002656CD shl eax, 0x04
        SetLow8(c.eax, (R32(c.eax + c.ecx * 1 + 0x3Cu) != c.ebx) ? 1u : 0u);  // 002656D4 setnz al
        if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_00265735;  // 002656D9 jnz 0x00265735
    }
    c.edx = R32(c.esi + 0x140u);  // 002656DB mov edx, [esi+0x140]
    c.xmm[0] = X86Xmm{};  // 002656E1 xorps xmm0, xmm0
    W32(c.esi + 0x20u, c.edx);  // 002656E4 mov [esi+0x20], edx
    c.eax = R32(c.esi + 0x144u);  // 002656E7 mov eax, [esi+0x144]
    W32(c.esi + 0x24u, c.eax);  // 002656ED mov [esi+0x24], eax
    c.ecx = R32(c.esi + 0x148u);  // 002656F0 mov ecx, [esi+0x148]
    W32(c.esi + 0x28u, c.ecx);  // 002656F6 mov [esi+0x28], ecx
    W32(c.esi + 0x14u, c.ebx);  // 002656F9 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 002656FC mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 002656FF mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00265702 movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 00265707 movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 0026570C movss [esi+0x2C], xmm0
    c.edx = R32(c.esi + 0x140u);  // 00265711 mov edx, [esi+0x140]
    W32(c.esi + 0x140u, c.edx);  // 00265717 mov [esi+0x140], edx
    c.eax = R32(c.esi + 0x144u);  // 0026571D mov eax, [esi+0x144]
    W32(c.esi + 0x144u, c.eax);  // 00265723 mov [esi+0x144], eax
    c.ecx = R32(c.esi + 0x148u);  // 00265729 mov ecx, [esi+0x148]
    W32(c.esi + 0x148u, c.ecx);  // 0026572F mov [esi+0x148], ecx
loc_00265735:
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00265735 movss xmm0, dword ptr [esi+0x140]
    c.eax = R32(c.esi + 0x224u);  // 0026573D mov eax, [esi+0x224]
    Push(c, c.ebx);  // 00265743 push ebx
    Push(c, c.ebx);  // 00265744 push ebx
    Push(c, c.ebx);  // 00265745 push ebx
    Push(c, c.ebx);  // 00265746 push ebx
    Push(c, 0x1u);  // 00265747 push 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00265749 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 0026574F movss xmm0, dword ptr [esi+0x144]
    Push(c, 0x381C011u);  // 00265757 push 0x381C011
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0026575C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 00265762 movss xmm0, dword ptr [esi+0x148]
    Push(c, c.eax);  // 0026576A push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0026576B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00265771 movss xmm0, dword ptr [esi+0x140]
    c.edx = c.esp + 0x3Cu;  // 00265779 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0026577D push edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026577E movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 00265784 movss xmm0, dword ptr [esi+0x144]
    Push(c, 0x984D00u);  // 0026578C push 0x984D00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00265791 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 00265797 movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBE8u);  // 0026579F addss xmm0, [0x0083EBE8]
    c.eax = c.esp + 0x54u;  // 002657A7 lea eax, [esp+0x54]
    Push(c, 0x97A8A0u);  // 002657AB push 0x97A8A0
    Push(c, c.eax);  // 002657B0 push eax
    c.ebx = c.esp + 0x3Cu;  // 002657B1 lea ebx, [esp+0x3C]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002657B5 movss [esp+0x54], xmm0
    CallAt(c, 0x002E9AF0, 0x002657C0);  // 002657BB call 0x002E9AF0
    c.eax = R32(c.esi + 0x224u);  // 002657C0 mov eax, [esi+0x224]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002657C6 movss xmm0, dword ptr [esp+0x64]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 002657CC movss xmm1, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 002657D2 movss xmm2, dword ptr [esp+0x60]
    Push(c, 0x0u);  // 002657D8 push 0x00
    Push(c, 0x0u);  // 002657DA push 0x00
    Push(c, 0x0u);  // 002657DC push 0x00
    Push(c, 0x0u);  // 002657DE push 0x00
    Push(c, 0x1u);  // 002657E0 push 0x01
    Push(c, 0x381C011u);  // 002657E2 push 0x381C011
    Push(c, c.eax);  // 002657E7 push eax
    c.ecx = c.esp + 0x68u;  // 002657E8 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 002657EC push ecx
    Push(c, 0x984D00u);  // 002657ED push 0x984D00
    c.edx = c.esp + 0x80u;  // 002657F2 lea edx, [esp+0x80]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 002657F9 movss [esp+0x68], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECF4u);  // 002657FF subss xmm0, [0x0083ECF4]
    Push(c, 0x97A8A0u);  // 00265807 push 0x97A8A0
    Push(c, c.edx);  // 0026580C push edx
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0026580D movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 00265813 movss [esp+0x6C], xmm2
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00265819 movss [esp+0x78], xmm1
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 0026581F movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00265825 movss [esp+0x80], xmm0
    CallAt(c, 0x002E9AF0, 0x00265833);  // 0026582E call 0x002E9AF0
    c.eax = R32(c.esp + 0xB8u);  // 00265833 mov eax, [esp+0xB8]
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0026583A movss xmm0, dword ptr [esp+0x88]
    c.esp = c.esp + 0x58u;  // 00265843 add esp, 0x58
    Push(c, 0x0u);  // 00265846 push 0x00
    Push(c, 0x0u);  // 00265848 push 0x00
    Push(c, 0x0u);  // 0026584A push 0x00
    Push(c, 0x0u);  // 0026584C push 0x00
    Push(c, 0x1u);  // 0026584E push 0x01
    Push(c, 0x381C011u);  // 00265850 push 0x381C011
    W32(c.esi + 0xCu, c.eax);  // 00265855 mov [esi+0x0C], eax
    c.eax = R32(c.esi + 0x224u);  // 00265858 mov eax, [esi+0x224]
    Push(c, c.eax);  // 0026585E push eax
    c.ecx = c.ebx;  // 0026585F mov ecx, ebx
    Push(c, c.ecx);  // 00265861 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00265862 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00265868 movss xmm0, dword ptr [esp+0x54]
    Push(c, 0x984D00u);  // 0026586E push 0x984D00
    c.edx = c.esp + 0x54u;  // 00265873 lea edx, [esp+0x54]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00265877 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0026587D movss xmm0, dword ptr [esp+0x5C]
    Push(c, 0x97A8A0u);  // 00265883 push 0x97A8A0
    Push(c, c.edx);  // 00265888 push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00265889 movss [esp+0x44], xmm0
    CallAt(c, 0x002E9AF0, 0x00265894);  // 0026588F call 0x002E9AF0
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 00265894 movss xmm1, dword ptr [esp+0x5C]
    c.esp = c.esp + 0x2Cu;  // 0026589A add esp, 0x2C
    W32(c.esi + 0x20u, c.xmm[1].u[0]);  // 0026589D movss [esi+0x20], xmm1
    c.xmm[0] = X86Xmm{};  // 002658A2 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 002658A5 movss xmm2, dword ptr [esp+0x34]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002658AB movss xmm3, dword ptr [esp+0x38]
    c.eax = 0u;  // 002658B1 xor eax, eax
    W32(c.esi + 0x24u, c.xmm[2].u[0]);  // 002658B3 movss [esi+0x24], xmm2
    W32(c.esi + 0x28u, c.xmm[3].u[0]);  // 002658B8 movss [esi+0x28], xmm3
    W32(c.esi + 0x14u, c.eax);  // 002658BD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 002658C0 mov [esi+0x18], eax
    W32(c.esi + 0x1Cu, c.eax);  // 002658C3 mov [esi+0x1C], eax
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002658C6 movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 002658CB movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 002658D0 movss [esi+0x2C], xmm0
    W32(c.esi + 0x140u, c.xmm[1].u[0]);  // 002658D5 movss [esi+0x140], xmm1
    W32(c.esi + 0x144u, c.xmm[2].u[0]);  // 002658DD movss [esi+0x144], xmm2
    W32(c.esi + 0x148u, c.xmm[3].u[0]);  // 002658E5 movss [esi+0x148], xmm3
    c.esi = Pop(c);  // 002658ED pop esi
    c.ebx = Pop(c);  // 002658EE pop ebx
    c.esp = c.ebp;  // 002658EF mov esp, ebp
    c.ebp = Pop(c);  // 002658F1 pop ebp
    return Ret(c);  // 002658F2 ret
}

// Touch_Item (0026D0D0): handles a player touching an item
void Touch_Item(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0026D0D0 push ecx
    Push(c, c.ebx);  // 0026D0D1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0026D0D2 mov ebx, [esp+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x297u)));  // 0026D0D6 mov al, byte ptr [ebx+0x297]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 0026D0DE push ebp
    c.ebp = 0x94u;  // 0026D0DF mov ebp, 0x94
    W32(c.esp + 0x8u, c.ebp);  // 0026D0E4 mov [esp+0x08], ebp
    if (ua == 0) goto loc_0026D406;  // 0026D0E8 jz 0x0026D406
    Push(c, c.esi);  // 0026D0EE push esi
    c.esi = R32(c.esp + 0x18u);  // 0026D0EF mov esi, [esp+0x18]
    W8(c.ebx + 0x297u, uint8_t(0x0u));  // 0026D0F3 mov byte ptr [ebx+0x297], 0x00
    c.ecx = R32(c.esi + 0x23Cu);  // 0026D0FA mov ecx, [esi+0x23C]
    if (c.ecx == 0) goto loc_0026D405;  // 0026D102 jz 0x0026D405
    if (int32_t(R32(c.esi + 0x350u)) < int32_t(0x1u)) goto loc_0026D405;  // 0026D10F jl 0x0026D405
    if ((R32(c.ecx + 0xC0u) & 0x100000u) != 0) goto loc_0026D405;  // 0026D11F jnz 0x0026D405
    if (R32(c.ebx + 0x14u) == 0x5u) {  // 0026D129 jnz 0x0026D13D
        c.eax = R32(c.esi + 0x224u);  // 0026D12B mov eax, [esi+0x224]
        if (R32(c.ebx + 0x1A0u) == c.eax) goto loc_0026D405;  // 0026D137 jz 0x0026D405
    }
    Push(c, c.edi);  // 0026D13D push edi
    c.edi = R32(c.esp + 0x20u);  // 0026D13E mov edi, [esp+0x20]
    Push(c, c.ecx);  // 0026D142 push ecx
    c.edx = c.edi;  // 0026D143 mov edx, edi
    c.ecx = c.ebx;  // 0026D145 mov ecx, ebx
    CallAt(c, 0x002B68F0, 0x0026D14C);  // 0026D147 call 0x002B68F0
    c.esp = c.esp + 0x4u;  // 0026D14C add esp, 0x04
    if (c.eax != 0) goto loc_0026D253;  // 0026D151 jnz 0x0026D253
    if (c.edi != 0) goto loc_0026D404;  // 0026D159 jnz 0x0026D404
    c.ebx = R32(c.ebx + 0x3B0u);  // 0026D15F mov ebx, [ebx+0x3B0]
    c.eax = R32(c.ebx + 0x24u);  // 0026D165 mov eax, [ebx+0x24]
    c.eax = c.eax - 1u;  // 0026D168 dec eax
    if (c.eax != 0) goto loc_0026D404;  // 0026D169 jnz 0x0026D404
    c.eax = R32(c.esi + 0x23Cu);  // 0026D16F mov eax, [esi+0x23C]
    c.edi = R32(c.ebx + 0x28u);  // 0026D175 mov edi, [ebx+0x28]
    c.eax = c.eax + 0x3F0u;  // 0026D178 add eax, 0x3F0
    Push(c, c.eax);  // 0026D17D push eax
    c.edx = c.edi;  // 0026D17E mov edx, edi
    CallAt(c, 0x002A9890, 0x0026D185);  // 0026D180 call 0x002A9890
    c.esp = c.esp + 0x4u;  // 0026D185 add esp, 0x04
    if (c.eax != 0) {  // 0026D18A jz 0x0026D1B8
        c.ecx = R32(0x95F4D8u);  // 0026D18C mov ecx, [0x0095F4D8]
        c.edi = R32(c.ecx + c.edi * 4);  // 0026D192 mov edi, [ecx+edi*4]
        c.edx = R32(c.edi + 0xCu);  // 0026D195 mov edx, [edi+0x0C]
        c.esi = R32(c.esi + 0x224u);  // 0026D198 mov esi, [esi+0x224]
        Push(c, c.edx);  // 0026D19E push edx
        Push(c, 0x83B6C8u);  // 0026D19F push 0x83B6C8
        CallAt(c, 0x002A93D0, 0x0026D1A9);  // 0026D1A4 call 0x002A93D0
        Push(c, c.esi);  // 0026D1A9 push esi
        CallAt(c, 0x002BFFD0, 0x0026D1AF);  // 0026D1AA call 0x002BFFD0
        c.esp = c.esp + 0xCu;  // 0026D1AF add esp, 0x0C
        c.edi = Pop(c);  // 0026D1B2 pop edi
        c.esi = Pop(c);  // 0026D1B3 pop esi
        c.ebp = Pop(c);  // 0026D1B4 pop ebp
        c.ebx = Pop(c);  // 0026D1B5 pop ebx
        c.ecx = Pop(c);  // 0026D1B6 pop ecx
        return Ret(c);  // 0026D1B7 ret
    }
    c.eax = R32(0x95F4D8u);  // 0026D1B8 mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.edi * 4);  // 0026D1BD mov ecx, [eax+edi*4]
    c.eax = R32(c.ecx + 0x9Cu);  // 0026D1C0 mov eax, [ecx+0x9C]
    c.eax = c.eax - 1u;  // 0026D1C6 dec eax
    if (c.eax > 0x5u) goto loc_0026D404;  // 0026D1CA jnbe 0x0026D404
    switch (R32(c.eax * 4 + 0x26D40Cu)) {  // 0026D1D0 jmp [eax*4+0x26D40C]
    case 0x26D1D7u: goto loc_0026D1D7;
    case 0x26D1F6u: goto loc_0026D1F6;
    case 0x26D215u: goto loc_0026D215;
    case 0x26D404u: goto loc_0026D404;
    case 0x26D234u: goto loc_0026D234;
    default: return Jump(c, R32(c.eax * 4 + 0x26D40Cu));
    }
loc_0026D1D7:
    c.esi = R32(c.esi + 0x224u);  // 0026D1D7 mov esi, [esi+0x224]
    Push(c, 0x83B738u);  // 0026D1DD push 0x83B738
    CallAt(c, 0x002A93D0, 0x0026D1E7);  // 0026D1E2 call 0x002A93D0
    Push(c, c.esi);  // 0026D1E7 push esi
    CallAt(c, 0x002BFFD0, 0x0026D1ED);  // 0026D1E8 call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 0026D1ED add esp, 0x08
    c.edi = Pop(c);  // 0026D1F0 pop edi
    c.esi = Pop(c);  // 0026D1F1 pop esi
    c.ebp = Pop(c);  // 0026D1F2 pop ebp
    c.ebx = Pop(c);  // 0026D1F3 pop ebx
    c.ecx = Pop(c);  // 0026D1F4 pop ecx
    return Ret(c);  // 0026D1F5 ret
loc_0026D1F6:
    c.esi = R32(c.esi + 0x224u);  // 0026D1F6 mov esi, [esi+0x224]
    Push(c, 0x83B6A0u);  // 0026D1FC push 0x83B6A0
    CallAt(c, 0x002A93D0, 0x0026D206);  // 0026D201 call 0x002A93D0
    Push(c, c.esi);  // 0026D206 push esi
    CallAt(c, 0x002BFFD0, 0x0026D20C);  // 0026D207 call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 0026D20C add esp, 0x08
    c.edi = Pop(c);  // 0026D20F pop edi
    c.esi = Pop(c);  // 0026D210 pop esi
    c.ebp = Pop(c);  // 0026D211 pop ebp
    c.ebx = Pop(c);  // 0026D212 pop ebx
    c.ecx = Pop(c);  // 0026D213 pop ecx
    return Ret(c);  // 0026D214 ret
loc_0026D215:
    c.esi = R32(c.esi + 0x224u);  // 0026D215 mov esi, [esi+0x224]
    Push(c, 0x83B678u);  // 0026D21B push 0x83B678
    CallAt(c, 0x002A93D0, 0x0026D225);  // 0026D220 call 0x002A93D0
    Push(c, c.esi);  // 0026D225 push esi
    CallAt(c, 0x002BFFD0, 0x0026D22B);  // 0026D226 call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 0026D22B add esp, 0x08
    c.edi = Pop(c);  // 0026D22E pop edi
    c.esi = Pop(c);  // 0026D22F pop esi
    c.ebp = Pop(c);  // 0026D230 pop ebp
    c.ebx = Pop(c);  // 0026D231 pop ebx
    c.ecx = Pop(c);  // 0026D232 pop ecx
    return Ret(c);  // 0026D233 ret
loc_0026D234:
    c.esi = R32(c.esi + 0x224u);  // 0026D234 mov esi, [esi+0x224]
    Push(c, 0x83B650u);  // 0026D23A push 0x83B650
    CallAt(c, 0x002A93D0, 0x0026D244);  // 0026D23F call 0x002A93D0
    Push(c, c.esi);  // 0026D244 push esi
    CallAt(c, 0x002BFFD0, 0x0026D24A);  // 0026D245 call 0x002BFFD0
    c.esp = c.esp + 0x8u;  // 0026D24A add esp, 0x08
    c.edi = Pop(c);  // 0026D24D pop edi
    c.esi = Pop(c);  // 0026D24E pop esi
    c.ebp = Pop(c);  // 0026D24F pop ebp
    c.ebx = Pop(c);  // 0026D250 pop ebx
    c.ecx = Pop(c);  // 0026D251 pop ecx
    return Ret(c);  // 0026D252 ret
loc_0026D253:
    c.edx = R32(c.ebx + 0x3B0u);  // 0026D253 mov edx, [ebx+0x3B0]
    c.eax = R32(c.edx + 0x24u);  // 0026D259 mov eax, [edx+0x24]
    c.eax = c.eax - 1u;  // 0026D25C dec eax
    if (c.eax > 0x4u) goto loc_0026D404;  // 0026D260 jnbe 0x0026D404
    switch (R32(c.eax * 4 + 0x26D424u)) {  // 0026D266 jmp [eax*4+0x26D424]
    case 0x26D26Du: goto loc_0026D26D;
    case 0x26D282u: goto loc_0026D282;
    case 0x26D294u: goto loc_0026D294;
    case 0x26D28Du: goto loc_0026D28D;
    default: return Jump(c, R32(c.eax * 4 + 0x26D424u));
    }
loc_0026D26D:
    Push(c, c.edi);  // 0026D26D push edi
    c.eax = c.esp + 0x14u;  // 0026D26E lea eax, [esp+0x14]
    Push(c, c.eax);  // 0026D272 push eax
    Push(c, c.esi);  // 0026D273 push esi
    CallAt(c, 0x002688C0, 0x0026D279);  // 0026D274 call 0x002688C0
    c.ebp = R32(c.esp + 0x1Cu);  // 0026D279 mov ebp, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0026D27D add esp, 0x0C
    goto loc_0026D29F;  // 0026D280 jmp 0x0026D29F
loc_0026D282:
    c.eax = c.esi;  // 0026D282 mov eax, esi
    c.ecx = c.ebx;  // 0026D284 mov ecx, ebx
    CallAt(c, 0x002500A0, 0x0026D28B);  // 0026D286 call 0x002500A0
    goto loc_0026D29F;  // 0026D28B jmp 0x0026D29F
loc_0026D28D:
    CallAt(c, 0x0024E740, 0x0026D292);  // 0026D28D call 0x0024E740
    goto loc_0026D29F;  // 0026D292 jmp 0x0026D29F
loc_0026D294:
    Push(c, c.ebx);  // 0026D294 push ebx
    c.edi = c.esi;  // 0026D295 mov edi, esi
    CallAt(c, 0x00268770, 0x0026D29C);  // 0026D297 call 0x00268770
    c.esp = c.esp + 0x4u;  // 0026D29C add esp, 0x04
loc_0026D29F:
    c.edi = c.eax;  // 0026D29F mov edi, eax
    if (c.edi == 0) goto loc_0026D404;  // 0026D2A3 jz 0x0026D404
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x295u)));  // 0026D2A9 mov al, byte ptr [ebx+0x295]
    if ((c.eax & 0xFF) != 0) {  // 0026D2B1 jz 0x0026D2B8
        c.ebp = 0x95u;  // 0026D2B3 mov ebp, 0x95
    }
    c.ecx = uint32_t(R16(c.ebx + 0x6u));  // 0026D2B8 movzx ecx, word ptr [ebx+0x06]
    Push(c, c.ecx);  // 0026D2BC push ecx
    Push(c, c.ebp);  // 0026D2BD push ebp
    c.eax = c.esi;  // 0026D2BE mov eax, esi
    CallAt(c, 0x002A80B0, 0x0026D2C5);  // 0026D2C0 call 0x002A80B0
    LoadSS(c, 0, R32(c.ebx + 0x384u));  // 0026D2C5 movss xmm0, dword ptr [ebx+0x384]
    c.esp = c.esp + 0x8u;  // 0026D2CD add esp, 0x08
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], F(0x83EB34u)));  // 0026D2D7 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0026D2DB jp 0x0026D329
        c.esi = R32(c.ebx + 0x2A4u);  // 0026D2DD mov esi, [ebx+0x2A4]
        c.edx = R32(c.ebx + 0xD4u);  // 0026D2E3 mov edx, [ebx+0xD4]
        c.ecx = R32(c.ebx + 0x10u);  // 0026D2E9 mov ecx, [ebx+0x10]
        c.eax = R32(c.ebx + 0x1A4u);  // 0026D2EC mov eax, [ebx+0x1A4]
        c.esi = c.esi | 0x400u;  // 0026D2F2 or esi, 0x400
        c.edi = Pop(c);  // 0026D2F8 pop edi
        W32(c.ebx + 0x2A4u, c.esi);  // 0026D2F9 mov [ebx+0x2A4], esi
        c.edx = c.edx | 0x1u;  // 0026D2FF or edx, 0x01
        c.ecx = c.ecx | 0x80u;  // 0026D302 or ecx, 0x80
        c.esi = Pop(c);  // 0026D308 pop esi
        c.eax = c.eax | 0x2u;  // 0026D309 or eax, 0x02
        c.ebp = Pop(c);  // 0026D30C pop ebp
        W32(c.ebx + 0xD4u, c.edx);  // 0026D30D mov [ebx+0xD4], edx
        W32(c.ebx + 0x10u, c.ecx);  // 0026D313 mov [ebx+0x10], ecx
        W32(c.ebx + 0x134u, 0x0u);  // 0026D316 mov dword ptr [ebx+0x134], 0x00
        W32(c.ebx + 0x1A4u, c.eax);  // 0026D320 mov [ebx+0x1A4], eax
        c.ebx = Pop(c);  // 0026D326 pop ebx
        c.ecx = Pop(c);  // 0026D327 pop ecx
        return Ret(c);  // 0026D328 ret
    }
    LoadSS(c, 1, R32(c.ebx + 0x384u));  // 0026D329 movss xmm1, dword ptr [ebx+0x384]
    c.xmm[0] = X86Xmm{};  // 0026D331 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0026D337 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0026D33B jnp 0x0026D341
        c.edi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0026D33D cvttss2si edi, xmm1
    }
    LoadSS(c, 1, R32(c.ebx + 0x388u));  // 0026D341 movss xmm1, dword ptr [ebx+0x388]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0026D34C lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026D383;  // 0026D350 jnp 0x0026D383
    CallAt(c, 0x001EFCC0, 0x0026D357);  // 0026D352 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0026D357 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);  // 0026D35B mulss xmm0, [0x0083ECF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0026D363 subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x388u);  // 0026D36B mulss xmm0, [ebx+0x388]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026D373 cvttss2si edx, xmm0
    c.edi = c.edi + c.edx;  // 0026D377 add edi, edx
    if (int32_t(c.edi) >= int32_t(0x1u)) goto loc_0026D383;  // 0026D37C jnl 0x0026D383
    c.edi = 0x1u;  // 0026D37E mov edi, 0x01
loc_0026D383:
    c.eax = R32(c.ebx + 0x2A4u);  // 0026D383 mov eax, [ebx+0x2A4]
    if (((c.eax & 0xFF) & 0x40u) != 0) {  // 0026D38B jz 0x0026D394
        W32(c.ebx + 0x1A4u, R32(c.ebx + 0x1A4u) | 0x1u);  // 0026D38D or dword ptr [ebx+0x1A4], 0x01
    }
    c.esi = R32(c.ebx + 0xD4u);  // 0026D394 mov esi, [ebx+0xD4]
    c.eax = c.eax | 0x400u;  // 0026D39A or eax, 0x400
    W32(c.ebx + 0x2A4u, c.eax);  // 0026D39F mov [ebx+0x2A4], eax
    c.eax = 0u;  // 0026D3A5 xor eax, eax
    c.esi = c.esi | 0x1u;  // 0026D3A7 or esi, 0x01
    ua = c.edi; ub = c.eax;
    W32(c.ebx + 0xD4u, c.esi);  // 0026D3AC mov [ebx+0xD4], esi
    W32(c.ebx + 0x134u, c.eax);  // 0026D3B2 mov [ebx+0x134], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 0026D3B8 jnle 0x0026D3C8
        W32(c.ebx + 0x328u, c.eax);  // 0026D3BA mov [ebx+0x328], eax
        W32(c.ebx + 0x32Cu, c.eax);  // 0026D3C0 mov [ebx+0x32C], eax
        goto loc_0026D3E8;  // 0026D3C6 jmp 0x0026D3E8
    }
    c.edx = R32(0x98540Cu);  // 0026D3C8 mov edx, [0x0098540C]
    c.ecx = c.edi;  // 0026D3CE mov ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3E8u));  // 0026D3D0 imul ecx, ecx, 0x3E8
    c.ecx = c.ecx + c.edx;  // 0026D3D6 add ecx, edx
    W32(c.ebx + 0x328u, c.ecx);  // 0026D3D8 mov [ebx+0x328], ecx
    W32(c.ebx + 0x32Cu, 0x13u);  // 0026D3DE mov dword ptr [ebx+0x32C], 0x13
loc_0026D3E8:
    if (c.edi == 0xFFFFFFFFu) {  // 0026D3EB jnz 0x0026D3FD
        Push(c, c.eax);  // 0026D3ED push eax
        Push(c, c.ebx);  // 0026D3EE push ebx
        CallAt(c, 0x002BE420, 0x0026D3F4);  // 0026D3EF call 0x002BE420
        c.esp = c.esp + 0x8u;  // 0026D3F4 add esp, 0x08
        c.edi = Pop(c);  // 0026D3F7 pop edi
        c.esi = Pop(c);  // 0026D3F8 pop esi
        c.ebp = Pop(c);  // 0026D3F9 pop ebp
        c.ebx = Pop(c);  // 0026D3FA pop ebx
        c.ecx = Pop(c);  // 0026D3FB pop ecx
        return Ret(c);  // 0026D3FC ret
    }
    c.edi = c.ebx;  // 0026D3FD mov edi, ebx
    CallAt(c, 0x002D7FE0, 0x0026D404);  // 0026D3FF call 0x002D7FE0
loc_0026D404:
    c.edi = Pop(c);  // 0026D404 pop edi
loc_0026D405:
    c.esi = Pop(c);  // 0026D405 pop esi
loc_0026D406:
    c.ebp = Pop(c);  // 0026D406 pop ebp
    c.ebx = Pop(c);  // 0026D407 pop ebx
    c.ecx = Pop(c);  // 0026D408 pop ecx
    return Ret(c);  // 0026D409 ret
}

// Cmd_Activate_f (00271300): the activate (use) command
void Cmd_Activate_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00271300 push ebp
    c.ebp = c.esp;  // 00271301 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00271303 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8u;  // 00271306 sub esp, 0x08
    ua = R32(c.esi + 0x2A4u); ub = 0x100000u;
    Push(c, c.ebx);  // 00271313 push ebx
    Push(c, c.edi);  // 00271314 push edi
    W32(c.esp + 0xCu, 0x1u);  // 00271315 mov dword ptr [esp+0x0C], 0x01
    if ((ua & ub) != 0) goto loc_002714AD;  // 0027131D jnz 0x002714AD
    c.eax = R32(c.esi + 0x23Cu);  // 00271323 mov eax, [esi+0x23C]
    c.ecx = c.esi;  // 00271329 mov ecx, esi
    W32(c.eax + 0x628u, 0x0u);  // 0027132B mov dword ptr [eax+0x628], 0x00
    CallAt(c, 0x0024BB30, 0x0027133A);  // 00271335 call 0x0024BB30
    if (c.eax != 0) {  // 0027133C jz 0x0027135C
        c.ecx = R32(c.eax + 0x33Cu);  // 0027133E mov ecx, [eax+0x33C]
        Push(c, c.esi);  // 00271344 push esi
        Push(c, c.esi);  // 00271345 push esi
        Push(c, c.eax);  // 00271346 push eax
        CallAt(c, R32(c.ecx * 4 + 0x8DA840u), 0x0027134E);  // 00271347 call [ecx*4+0x8DA840]
        c.esp = c.esp + 0xCu;  // 0027134E add esp, 0x0C
        c.eax = 0x1u;  // 00271351 mov eax, 0x01
        c.edi = Pop(c);  // 00271356 pop edi
        c.ebx = Pop(c);  // 00271357 pop ebx
        c.esp = c.ebp;  // 00271358 mov esp, ebp
        c.ebp = Pop(c);  // 0027135A pop ebp
        return Ret(c);  // 0027135B ret
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x297u)));  // 0027135C mov al, byte ptr [esi+0x297]
    if ((c.eax & 0xFF) != 0) {  // 00271364 jz 0x0027138F
        c.edx = R32(c.esi + 0x23Cu);  // 00271366 mov edx, [esi+0x23C]
        c.eax = R32(c.edx + 0xC0u);  // 0027136C mov eax, [edx+0xC0]
        c.eax = c.eax & 0x6000u;  // 00271372 and eax, 0x6000
        c.eax = 0u - c.eax;  // 00271377 neg eax
        SetLow8(c.eax, (c.eax != 0) ? 0xFFu : 0u);  // 00271379 sbb al, al (the carry of the neg: eax was not 0)
        c.eax = c.eax & 0x2u;  // 0027137B and eax, 0x02
        W8(c.esi + 0x297u, uint8_t((c.eax & 0xFF)));  // 0027137E mov byte ptr [esi+0x297], al
        c.eax = 0x1u;  // 00271384 mov eax, 0x01
        c.edi = Pop(c);  // 00271389 pop edi
        c.ebx = Pop(c);  // 0027138A pop ebx
        c.esp = c.ebp;  // 0027138B mov esp, ebp
        c.ebp = Pop(c);  // 0027138D pop ebp
        return Ret(c);  // 0027138E ret
    }
    Push(c, c.esi);  // 0027138F push esi
    CallAt(c, 0x00267E10, 0x00271395);  // 00271390 call 0x00267E10
    c.ebx = R32(c.esi + 0x23Cu);  // 00271395 mov ebx, [esi+0x23C]
    c.ecx = R32(c.ebx + 0x4C0u);  // 0027139B mov ecx, [ebx+0x4C0]
    c.eax = c.ebx + 0x4C0u;  // 002713A1 lea eax, [ebx+0x4C0]
    c.esp = c.esp + 0x4u;  // 002713A7 add esp, 0x04
    if (c.ecx == 0) goto loc_002714AD;  // 002713AC jz 0x002714AD
    CallAt(c, 0x00013860, 0x002713B7);  // 002713B2 call 0x00013860
    c.edi = c.eax;  // 002713B7 mov edi, eax
    c.eax = R32(c.edi + 0x240u);  // 002713B9 mov eax, [edi+0x240]
    if (c.eax != 0) {  // 002713C1 jz 0x002713DF
        c.ecx = R32(0x97A818u);  // 002713C3 mov ecx, [0x0097A818]
        Push(c, c.ecx);  // 002713C9 push ecx
        c.eax = c.esi;  // 002713CA mov eax, esi
        CallAt(c, 0x0024F570, 0x002713D1);  // 002713CC call 0x0024F570
        c.esp = c.esp + 0x4u;  // 002713D1 add esp, 0x04
        c.eax = 0x1u;  // 002713D4 mov eax, 0x01
        c.edi = Pop(c);  // 002713D9 pop edi
        c.ebx = Pop(c);  // 002713DA pop ebx
        c.esp = c.ebp;  // 002713DB mov esp, ebp
        c.ebp = Pop(c);  // 002713DD pop ebp
        return Ret(c);  // 002713DE ret
    }
    c.eax = R32(c.edi + 0x25Cu);  // 002713DF mov eax, [edi+0x25C]
    ua = c.eax;
    c.ecx = c.edi + 0x25Cu;  // 002713E7 lea ecx, [edi+0x25C]
    if (ua == 0) goto loc_00271577;  // 002713ED jz 0x00271577
    CallAt(c, 0x00011200, 0x002713F8);  // 002713F3 call 0x00011200
    if ((c.eax & 0xFF) != 0) goto loc_00271577;  // 002713FA jnz 0x00271577
    c.ecx = R32(c.edi + 0x260u);  // 00271400 mov ecx, [edi+0x260]
    if (c.ecx == R32(0x97A6DCu)) goto loc_0027156C;  // 0027140C jz 0x0027156C
    if (c.ecx == R32(0x97A6E0u)) goto loc_0027156C;  // 00271418 jz 0x0027156C
    if (c.ecx == R32(0x97A81Cu)) {  // 00271424 jnz 0x00271451
        c.edx = R32(0x97A818u);  // 00271426 mov edx, [0x0097A818]
        Push(c, c.edx);  // 0027142C push edx
        c.eax = c.esi;  // 0027142D mov eax, esi
        CallAt(c, 0x0024F570, 0x00271434);  // 0027142F call 0x0024F570
        c.eax = R32(c.edi + 0x33Cu);  // 00271434 mov eax, [edi+0x33C]
        Push(c, c.esi);  // 0027143A push esi
        Push(c, c.esi);  // 0027143B push esi
        Push(c, c.edi);  // 0027143C push edi
        CallAt(c, R32(c.eax * 4 + 0x8DA840u), 0x00271444);  // 0027143D call [eax*4+0x8DA840]
        c.eax = R32(c.esp + 0x1Cu);  // 00271444 mov eax, [esp+0x1C]
        c.esp = c.esp + 0x10u;  // 00271448 add esp, 0x10
        c.edi = Pop(c);  // 0027144B pop edi
        c.ebx = Pop(c);  // 0027144C pop ebx
        c.esp = c.ebp;  // 0027144D mov esp, ebp
        c.ebp = Pop(c);  // 0027144F pop ebp
        return Ret(c);  // 00271450 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 00271451 mov al, byte ptr [edi]
    if ((c.eax & 0xFF) == 0xEu) {  // 00271455 jnz 0x00271481
        c.ecx = c.esi;  // 00271457 mov ecx, esi
        c.edx = c.edi;  // 00271459 mov edx, edi
        CallAt(c, 0x0024DC10, 0x00271460);  // 0027145B call 0x0024DC10
        if (c.eax == 0) goto loc_002714AD;  // 00271462 jz 0x002714AD
        c.ecx = R32(c.edi + 0x33Cu);  // 00271464 mov ecx, [edi+0x33C]
        Push(c, c.esi);  // 0027146A push esi
        Push(c, c.esi);  // 0027146B push esi
        Push(c, c.edi);  // 0027146C push edi
        CallAt(c, R32(c.ecx * 4 + 0x8DA840u), 0x00271474);  // 0027146D call [ecx*4+0x8DA840]
        c.eax = R32(c.esp + 0x18u);  // 00271474 mov eax, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00271478 add esp, 0x0C
        c.edi = Pop(c);  // 0027147B pop edi
        c.ebx = Pop(c);  // 0027147C pop ebx
        c.esp = c.ebp;  // 0027147D mov esp, ebp
        c.ebp = Pop(c);  // 0027147F pop ebp
        return Ret(c);  // 00271480 ret
    }
    if ((c.eax & 0xFF) != 0x2u) goto loc_002714F3;  // 00271483 jnz 0x002714F3
    c.eax = c.edi;  // 00271485 mov eax, edi
    CallAt(c, 0x00248E10, 0x0027148C);  // 00271487 call 0x00248E10
    if (c.eax == 0) goto loc_002714B5;  // 0027148E jz 0x002714B5
    c.edi = R32(c.edi + 0x224u);  // 00271490 mov edi, [edi+0x224]
    W32(c.ebx + 0x628u, c.edi);  // 00271496 mov [ebx+0x628], edi
    c.edx = R32(c.esi + 0x23Cu);  // 0027149C mov edx, [esi+0x23C]
    c.eax = R32(0x98540Cu);  // 002714A2 mov eax, [0x0098540C]
    W32(c.edx + 0x62Cu, c.eax);  // 002714A7 mov [edx+0x62C], eax
loc_002714AD:
    c.eax = 0u;  // 002714AD xor eax, eax
    c.edi = Pop(c);  // 002714AF pop edi
    c.ebx = Pop(c);  // 002714B0 pop ebx
    c.esp = c.ebp;  // 002714B1 mov esp, ebp
    c.ebp = Pop(c);  // 002714B3 pop ebp
    return Ret(c);  // 002714B4 ret
loc_002714B5:
    c.ecx = R32(0x97A814u);  // 002714B5 mov ecx, [0x0097A814]
    Push(c, c.ecx);  // 002714BB push ecx
    c.eax = c.esi;  // 002714BC mov eax, esi
    CallAt(c, 0x0024F570, 0x002714C3);  // 002714BE call 0x0024F570
    c.eax = R32(c.edi + 0x338u);  // 002714C3 mov eax, [edi+0x338]
    c.esp = c.esp + 0x4u;  // 002714C9 add esp, 0x04
    if (c.eax == 0) goto loc_0027155A;  // 002714CE jz 0x0027155A
    Push(c, 0x0u);  // 002714D4 push 0x00
    Push(c, c.esi);  // 002714D6 push esi
    Push(c, c.edi);  // 002714D7 push edi
    W8(c.edi + 0x297u, uint8_t(0x1u));  // 002714D8 mov byte ptr [edi+0x297], 0x01
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x002714E6);  // 002714DF call [eax*4+0x8DA814]
    c.eax = R32(c.esp + 0x18u);  // 002714E6 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002714EA add esp, 0x0C
    c.edi = Pop(c);  // 002714ED pop edi
    c.ebx = Pop(c);  // 002714EE pop ebx
    c.esp = c.ebp;  // 002714EF mov esp, ebp
    c.ebp = Pop(c);  // 002714F1 pop ebp
    return Ret(c);  // 002714F2 ret
loc_002714F3:
    if ((c.eax & 0xFF) == 0xAu) {  // 002714F5 jnz 0x00271521
        c.eax = c.esi;  // 002714F7 mov eax, esi
        c.ecx = c.edi;  // 002714F9 mov ecx, edi
        CallAt(c, 0x00258A10, 0x00271500);  // 002714FB call 0x00258A10
        if (c.eax == 0) goto loc_002714AD;  // 00271502 jz 0x002714AD
        c.edx = R32(c.edi + 0x33Cu);  // 00271504 mov edx, [edi+0x33C]
        Push(c, c.esi);  // 0027150A push esi
        Push(c, c.esi);  // 0027150B push esi
        Push(c, c.edi);  // 0027150C push edi
        CallAt(c, R32(c.edx * 4 + 0x8DA840u), 0x00271514);  // 0027150D call [edx*4+0x8DA840]
        c.eax = R32(c.esp + 0x18u);  // 00271514 mov eax, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00271518 add esp, 0x0C
        c.edi = Pop(c);  // 0027151B pop edi
        c.ebx = Pop(c);  // 0027151C pop ebx
        c.esp = c.ebp;  // 0027151D mov esp, ebp
        c.ebp = Pop(c);  // 0027151F pop ebp
        return Ret(c);  // 00271520 ret
    }
    if (c.ecx != R32(0x97A784u)) goto loc_00271577;  // 00271527 jnz 0x00271577
    c.eax = R32(0x97A818u);  // 00271529 mov eax, [0x0097A818]
    Push(c, c.eax);  // 0027152E push eax
    c.eax = c.esi;  // 0027152F mov eax, esi
    CallAt(c, 0x0024F570, 0x00271536);  // 00271531 call 0x0024F570
    c.eax = R32(c.edi + 0x33Cu);  // 00271536 mov eax, [edi+0x33C]
    c.esp = c.esp + 0x4u;  // 0027153C add esp, 0x04
    if (c.eax == 0) goto loc_0027155A;  // 00271541 jz 0x0027155A
    Push(c, c.esi);  // 00271543 push esi
    Push(c, c.esi);  // 00271544 push esi
    Push(c, c.edi);  // 00271545 push edi
    CallAt(c, R32(c.eax * 4 + 0x8DA840u), 0x0027154D);  // 00271546 call [eax*4+0x8DA840]
    c.eax = R32(c.esp + 0x18u);  // 0027154D mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00271551 add esp, 0x0C
    c.edi = Pop(c);  // 00271554 pop edi
    c.ebx = Pop(c);  // 00271555 pop ebx
    c.esp = c.ebp;  // 00271556 mov esp, ebp
    c.ebp = Pop(c);  // 00271558 pop ebp
    return Ret(c);  // 00271559 ret
loc_0027155A:
    W32(c.esp + 0xCu, 0x0u);  // 0027155A mov dword ptr [esp+0x0C], 0x00
    c.eax = R32(c.esp + 0xCu);  // 00271562 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 00271566 pop edi
    c.ebx = Pop(c);  // 00271567 pop ebx
    c.esp = c.ebp;  // 00271568 mov esp, ebp
    c.ebp = Pop(c);  // 0027156A pop ebp
    return Ret(c);  // 0027156B ret
loc_0027156C:
    Push(c, c.esi);  // 0027156C push esi
    c.eax = c.edi;  // 0027156D mov eax, edi
    CallAt(c, 0x002710E0, 0x00271574);  // 0027156F call 0x002710E0
    c.esp = c.esp + 0x4u;  // 00271574 add esp, 0x04
loc_00271577:
    c.eax = R32(c.esp + 0xCu);  // 00271577 mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 0027157B pop edi
    c.ebx = Pop(c);  // 0027157C pop ebx
    c.esp = c.ebp;  // 0027157D mov esp, ebp
    c.ebp = Pop(c);  // 0027157F pop ebp
    return Ret(c);  // 00271580 ret
}

// ClientEvents (00271590): handles a client's player state events
void ClientEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00271590 push ebp
    c.ebp = c.esp;  // 00271591 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00271593 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 00271596 sub esp, 0x64
    Push(c, c.ebx);  // 00271599 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0027159A mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0027159D push esi
    Push(c, c.edi);  // 0027159E push edi
    c.edi = R32(c.ebx + 0x23Cu);  // 0027159F mov edi, [ebx+0x23C]
    c.ecx = R32(c.edi + 0xC4u);  // 002715A5 mov ecx, [edi+0xC4]
    c.edx = c.ecx - 0x4u;  // 002715AB lea edx, [ecx-0x04]
    if (int32_t(c.eax) < int32_t(c.edx)) c.eax = c.edx;  // 002715AE cmp eax, edx; 002715B0 cmovl eax, edx
    ua = c.eax; ub = c.ecx;
    c.edx = c.eax;  // 002715B5 mov edx, eax
    W32(c.esp + 0xCu, c.edx);  // 002715B7 mov [esp+0x0C], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00271813;  // 002715BB jnl 0x00271813
loc_002715C1:
    c.eax = c.edx;  // 002715C1 mov eax, edx
    c.eax = c.eax & 0x3u;  // 002715C3 and eax, 0x03
    c.edx = R32(c.edi + c.eax * 4 + 0xC8u);  // 002715C6 mov edx, [edi+eax*4+0xC8]
    ua = c.edx; ub = 0x74u;
    c.eax = R32(c.edi + c.eax * 4 + 0xD8u);  // 002715D0 mov eax, [edi+eax*4+0xD8]
    if (int32_t(ua) < int32_t(ub)) goto loc_0027165F;  // 002715D7 jl 0x0027165F
    if (int32_t(c.edx) >= int32_t(0x8Bu)) goto loc_0027165F;  // 002715E3 jnl 0x0027165F
    if (uint32_t(R8(c.ebx)) != 0x1u) goto loc_00271813;  // 002715E8 jnz 0x00271813
    if (int32_t(c.eax) >= int32_t(0x64u)) {  // 002715F1 jl 0x002715FD
        LoadSS(c, 0, R32(0x83F278u));  // 002715F3 movss xmm0, dword ptr [0x0083F278]
        goto loc_0027161A;  // 002715FB jmp 0x0027161A
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002715FD cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);  // 00271601 mulss xmm0, [0x0083EB94]
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], F(0x83EAFCu)));  // 00271610 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002717FC;  // 00271614 jnp 0x002717FC
loc_0027161A:
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x108u)));  // 0027161A cvtsi2ss xmm1, [edi+0x108]
    c.eax = R32(0x98540Cu);  // 00271622 mov eax, [0x0098540C]
    c.ecx = R32(c.ebx + 0x23Cu);  // 00271627 mov ecx, [ebx+0x23C]
    Push(c, 0xFFFFFFFFu);  // 0027162D push 0xFFFFFFFF
    Push(c, 0x0u);  // 0027162F push 0x00
    Push(c, 0x14u);  // 00271631 push 0x14
    Push(c, 0x0u);  // 00271633 push 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00271635 mulss xmm1, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00271639 cvttss2si edx, xmm1
    Push(c, c.edx);  // 0027163D push edx
    Push(c, 0x0u);  // 0027163E push 0x00
    c.eax = c.eax + 0xC8u;  // 00271640 add eax, 0xC8
    Push(c, 0x0u);  // 00271645 push 0x00
    W32(c.ecx + 0x634u, c.eax);  // 00271647 mov [ecx+0x634], eax
    Push(c, 0x0u);  // 0027164D push 0x00
    Push(c, c.ebx);  // 0027164F push ebx
    c.eax = 0u;  // 00271650 xor eax, eax
    CallAt(c, 0x00250340, 0x00271657);  // 00271652 call 0x00250340
    c.esp = c.esp + 0x24u;  // 00271657 add esp, 0x24
    goto loc_002717FC;  // 0027165A jmp 0x002717FC
loc_0027165F:
    c.eax = c.edx - 0x8Bu;  // 0027165F lea eax, [edx-0x8B]
    if (c.eax > 0x3Bu) goto loc_002716D6;  // 00271668 jnbe 0x002716D6
    c.eax = uint32_t(R8(c.eax + 0x271830u));  // 0027166A movzx eax, byte ptr [eax+0x271830]
    switch (R32(c.eax * 4 + 0x27181Cu)) {  // 00271671 jmp [eax*4+0x27181C]
    case 0x2717FCu: goto loc_002717FC;
    case 0x271678u: goto loc_00271678;
    case 0x271684u: goto loc_00271684;
    case 0x27168Eu: goto loc_0027168E;
    case 0x2716D6u: goto loc_002716D6;
    default: return Jump(c, R32(c.eax * 4 + 0x27181Cu));
    }
loc_00271678:
    c.eax = c.ebx;  // 00271678 mov eax, ebx
    CallAt(c, 0x00270DF0, 0x0027167F);  // 0027167A call 0x00270DF0
    goto loc_002717FC;  // 0027167F jmp 0x002717FC
loc_00271684:
    CallAt(c, 0x00269700, 0x00271689);  // 00271684 call 0x00269700
    goto loc_002717FC;  // 00271689 jmp 0x002717FC
loc_0027168E:
    c.eax = R32(c.ebx + 0x23Cu);  // 0027168E mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002717FC;  // 00271696 jz 0x002717FC
    if ((uint32_t(R8(c.ebx + 0x2A4u)) & 0x1u) != 0) goto loc_002717FC;  // 002716A3 jnz 0x002717FC
    c.ecx = 0u;  // 002716A9 xor ecx, ecx
    Push(c, c.ecx);  // 002716AB push ecx
    Push(c, c.ecx);  // 002716AC push ecx
    Push(c, c.ecx);  // 002716AD push ecx
    W32(c.ebx + 0x350u, c.ecx);  // 002716AE mov [ebx+0x350], ecx
    W32(c.eax + 0x100u, c.ecx);  // 002716B4 mov [eax+0x100], ecx
    c.ecx = uint32_t(R8(c.ebx + 0x3u));  // 002716BA movzx ecx, byte ptr [ebx+0x03]
    Push(c, c.ecx);  // 002716BE push ecx
    Push(c, 0x15u);  // 002716BF push 0x15
    Push(c, 0x186A0u);  // 002716C1 push 0x186A0
    Push(c, c.ebx);  // 002716C6 push ebx
    Push(c, c.ebx);  // 002716C7 push ebx
    Push(c, c.ebx);  // 002716C8 push ebx
    CallAt(c, 0x00269450, 0x002716CE);  // 002716C9 call 0x00269450
    c.esp = c.esp + 0x24u;  // 002716CE add esp, 0x24
    goto loc_002717FC;  // 002716D1 jmp 0x002717FC
loc_002716D6:
    c.eax = R32(c.ebx + 0x23Cu);  // 002716D6 mov eax, [ebx+0x23C]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x2u) != 0) goto loc_002717FC;  // 002716E0 jnz 0x002717FC
    if ((uint32_t(R8(c.eax + 0x528u)) & 0x10u) != 0) goto loc_002717FC;  // 002716ED jnz 0x002717FC
    if (int32_t(c.edx) >= int32_t(0x1u)) {  // 002716F6 jl 0x002716FF
        if (int32_t(c.edx) < int32_t(0x18u)) goto loc_00271736;  // 002716FB jl 0x00271736
        goto loc_00271704;  // 002716FD jmp 0x00271704
    }
    if (int32_t(c.edx) < int32_t(0x18u)) goto loc_00271709;  // 00271702 jl 0x00271709
loc_00271704:
    if (int32_t(c.edx) < int32_t(0x2Fu)) goto loc_00271736;  // 00271707 jl 0x00271736
loc_00271709:
    if (int32_t(c.edx) >= int32_t(0x46u)) {  // 0027170C jl 0x00271715
        if (int32_t(c.edx) < int32_t(0x5Du)) goto loc_00271736;  // 00271711 jl 0x00271736
        goto loc_0027171A;  // 00271713 jmp 0x0027171A
    }
    if (int32_t(c.edx) < int32_t(0x5Du)) goto loc_00271721;  // 00271718 jl 0x00271721
loc_0027171A:
    if (int32_t(c.edx) < int32_t(0x74u)) goto loc_00271736;  // 0027171D jl 0x00271736
    goto loc_0027172A;  // 0027171F jmp 0x0027172A
loc_00271721:
    if (int32_t(c.edx) < int32_t(0x74u)) goto loc_002717FC;  // 00271724 jl 0x002717FC
loc_0027172A:
    if (int32_t(c.edx) >= int32_t(0x8Bu)) goto loc_002717FC;  // 00271730 jnl 0x002717FC
loc_00271736:
    c.eax = R32(c.ebx + 0x244u);  // 00271736 mov eax, [ebx+0x244]
    if (c.eax == 0) goto loc_002717FC;  // 0027173E jz 0x002717FC
    c.ecx = R32(c.eax + 0x4u);  // 00271744 mov ecx, [eax+0x04]
    c.esi = 0u;  // 00271747 xor esi, esi
    W32(c.esp + 0x5Cu, c.esi);  // 00271749 mov [esp+0x5C], esi
    W32(c.esp + 0x60u, 0x2u);  // 0027174D mov dword ptr [esp+0x60], 0x02
    W32(c.esp + 0x64u, 0x1u);  // 00271755 mov dword ptr [esp+0x64], 0x01
    W32(c.esp + 0x68u, c.esi);  // 0027175D mov [esp+0x68], esi
    W32(c.esp + 0x6Cu, c.esi);  // 00271761 mov [esp+0x6C], esi
    c.ecx = R32(c.esp + c.ecx * 4 + 0x5Cu);  // 00271765 mov ecx, [esp+ecx*4+0x5C]
    if (c.ecx == c.esi) goto loc_002717FC;  // 0027176B jz 0x002717FC
    c.esi = 0x1u;  // 00271771 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00271776 shl esi, cl
    ua = c.edx; ub = 0x18u;
    c.ecx = R32(c.eax);  // 0027177B mov ecx, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 0027177D movss xmm0, dword ptr [ecx+0x140]
    LoadSS(c, 1, R32(c.ecx + 0x144u));  // 00271785 movss xmm1, dword ptr [ecx+0x144]
    LoadSS(c, 2, R32(c.ecx + 0x148u));  // 0027178D movss xmm2, dword ptr [ecx+0x148]
    if (int32_t(ua) < int32_t(ub)) goto loc_002717C9;  // 00271795 jl 0x002717C9
    if (int32_t(c.edx) >= int32_t(0x2Fu)) goto loc_002717C9;  // 0027179A jnl 0x002717C9
    Push(c, 0x0u);  // 0027179C push 0x00
    c.edx = c.esp + 0x34u;  // 0027179E lea edx, [esp+0x34]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002717A2 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002717A8 movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002717AE movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002717B4 movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002717BA movaps xmm0, [esp+0x14]
    Push(c, c.edx);  // 002717BF push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002717C0 movaps [esp+0x38], xmm0
    Push(c, 0x3u);  // 002717C5 push 0x03
    goto loc_002717F4;  // 002717C7 jmp 0x002717F4
loc_002717C9:
    Push(c, 0x0u);  // 002717C9 push 0x00
    c.eax = c.esp + 0x44u;  // 002717CB lea eax, [esp+0x44]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002717CF movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002717D5 movss [esp+0x2C], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002717DB movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002717E1 movss [esp+0x24], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002717E7 movaps xmm0, [esp+0x24]
    Push(c, c.eax);  // 002717EC push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002717ED movaps [esp+0x48], xmm0
    Push(c, 0x2u);  // 002717F2 push 0x02
loc_002717F4:
    c.eax = c.esi;  // 002717F4 mov eax, esi
    Push(c, c.ebx);  // 002717F6 push ebx
    CallAt(c, 0x00214A90, 0x002717FC);  // 002717F7 call 0x00214A90
loc_002717FC:
    c.edx = R32(c.esp + 0xCu);  // 002717FC mov edx, [esp+0x0C]
    c.eax = R32(c.edi + 0xC4u);  // 00271800 mov eax, [edi+0xC4]
    c.edx = c.edx + 1u;  // 00271806 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0xCu, c.edx);  // 00271809 mov [esp+0x0C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002715C1;  // 0027180D jl 0x002715C1
loc_00271813:
    c.edi = Pop(c);  // 00271813 pop edi
    c.esi = Pop(c);  // 00271814 pop esi
    c.ebx = Pop(c);  // 00271815 pop ebx
    c.esp = c.ebp;  // 00271816 mov esp, ebp
    c.ebp = Pop(c);  // 00271818 pop ebp
    return Ret(c);  // 00271819 ret
}
}  // namespace decomp

DECOMP_FUNC(0025B0A0) { decomp::SP_func_door(ctx); }
DECOMP_FUNC(0025CA60) { decomp::Vehicle_GroundMove(ctx); }
DECOMP_FUNC(0025DAF0) { decomp::Vehicle_SetupEntity(ctx); }
DECOMP_FUNC(0025E000) { decomp::SetMoverState(ctx); }
DECOMP_FUNC(0025F310) { decomp::Turret_GetTargetAimPoint(ctx); }
DECOMP_FUNC(00265630) { decomp::Think_DropToFloor(ctx); }
DECOMP_FUNC(0026D0D0) { decomp::Touch_Item(ctx); }
DECOMP_FUNC(00271300) { decomp::Cmd_Activate_f(ctx); }
DECOMP_FUNC(00271590) { decomp::ClientEvents(ctx); }
