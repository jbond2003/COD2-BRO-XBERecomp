// game / g_client: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include <cmath>
#include "decomp/decomp.h"
#include "kernel/memory.h"

// ---- from ai_live_small4.cpp ----
// Small actor, path, sentient and Live/voice helpers in 0x200000-0x224FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/ai_live_small4.h) and in play.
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

// Player_RecordEyeHistory (00207C60): the player's eye position written into its ring of recent positions (one per
// frame)
void Player_RecordEyeHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);
    c.edx = R32(0x95F424u);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.edx;
    c.edx = R32(0x94D584u);
    c.esp = c.esp - 0xCu;
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_00207D32;
    c.edx = R32(0x95F428u);
    c.edx = c.edx + 1u;
    c.edx = c.edx & 0x80000001u;
    ua = c.edx;
    W32(0x95F424u, c.eax);
    if (int32_t(ua) < 0) {
        c.edx = c.edx - 1u;
        c.edx = c.edx | 0xFFFFFFFEu;
        c.edx = c.edx + 1u;
    }
    c.eax = R32(c.esp + 0x10u);
    W32(0x95F428u, c.edx);
    c.ecx = R32(c.eax + 0x7Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00207CCD;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00207CCD;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00207CCD:
    c.eax = R32(c.edx + 0x244u);
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x00207CDB);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp));
    c.ecx = c.eax + c.eax * 2;
    W32(c.ecx * 4 + 0x95F42Cu, c.xmm[0].u[0]);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    c.ecx = R32(0x98540Cu);
    c.edx = c.eax + c.eax * 2;
    W32(c.edx * 4 + 0x95F430u, c.xmm[0].u[0]);
    c.eax = R32(0x95F428u);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.eax = c.eax + c.eax * 2;
    W32(c.eax * 4 + 0x95F434u, c.xmm[0].u[0]);
    c.edx = R32(0x95F428u);
    W32(c.edx * 4 + 0x95F444u, c.ecx);
loc_00207D32:
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00207C60) { decomp::Player_RecordEyeHistory(ctx); }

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
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// ClientBegin (00272E90): (cdecl handle): Q3's ClientBegin.
static void ClientBegin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00272E90 sub esp, 0x18
    Push(c, c.ebx);  // 00272E93 push ebx
    Push(c, c.esi);  // 00272E94 push esi
    Push(c, c.edi);  // 00272E95 push edi
    c.edi = R32(c.esp + 0x28u);  // 00272E96 mov edi, [esp+0x28]
    c.esi = c.edi;  // 00272E9A mov esi, edi
    c.esi = c.esi & 0xFFFu;  // 00272E9C and esi, 0xFFF
    c.eax = 0u;  // 00272EA2 xor eax, eax
    if (int32_t(c.esi) >= int32_t(0x540u)) goto loc_00272EC3;  // 00272EAA jnl 0x00272EC3
    c.edx = R32(c.esi * 8 + 0x97A96Cu);  // 00272EAC mov edx, [esi*8+0x97A96C]
    c.ecx = c.edi;  // 00272EB3 mov ecx, edi
    c.ecx = c.ecx >> 12u;  // 00272EB5 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00272EC3;  // 00272EBA jnz 0x00272EC3
    c.eax = R32(c.esi * 8 + 0x97A968u);  // 00272EBC mov eax, [esi*8+0x97A968]
loc_00272EC3:
    c.edx = R32(c.eax + 0x23Cu);  // 00272EC3 mov edx, [eax+0x23C]
    c.eax = c.esp + 0xCu;  // 00272EC9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00272ECD push eax
    c.eax = c.esp + 0x1Cu;  // 00272ECE lea eax, [esp+0x1C]
    W32(c.edx + 0x520u, 0x2u);  // 00272ED2 mov dword ptr [edx+0x520], 0x02
    CallAt(c, 0x0025B6B0, 0x00272EE1);  // 00272EDC call 0x0025B6B0
    c.esp = c.esp + 0x4u;  // 00272EE1 add esp, 0x04
    c.ebx = 0u;  // 00272EE4 xor ebx, ebx
    if (int32_t(c.esi) >= int32_t(0x540u)) goto loc_00272F03;  // 00272EEC jnl 0x00272F03
    c.eax = R32(c.esi * 8 + 0x97A96Cu);  // 00272EEE mov eax, [esi*8+0x97A96C]
    c.edi = c.edi >> 12u;  // 00272EF5 shr edi, 0x0C
    if (c.edi != c.eax) goto loc_00272F03;  // 00272EFA jnz 0x00272F03
    c.ebx = R32(c.esi * 8 + 0x97A968u);  // 00272EFC mov ebx, [esi*8+0x97A968]
loc_00272F03:
    c.eax = c.esp + 0xCu;  // 00272F03 lea eax, [esp+0x0C]
    c.ecx = c.esp + 0x18u;  // 00272F07 lea ecx, [esp+0x18]
    CallAt(c, 0x00272800, 0x00272F10);  // 00272F0B call 0x00272800
    c.edi = Pop(c);  // 00272F10 pop edi
    c.esi = Pop(c);  // 00272F11 pop esi
    c.ebx = Pop(c);  // 00272F12 pop ebx
    c.esp = c.esp + 0x18u;  // 00272F13 add esp, 0x18
    return Ret(c);  // 00272F16 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00272E90) { decomp::exact::ClientBegin(ctx); }

// ---- from g_cursorhints.cpp ----
// The server game's use hints: Player_UpdateCursorHints, each frame the hint shown when the player looks at something
// usable (the player state's hint type +0x47c, the entity it is for +0x480, its string +0x484, the entity's use
// number +0x4c0): a mount point in front of a player holding a mountable weapon, or the first entity of
// Player_GetUseList that offers one (a trigger_use, a turret, an item, a door, an actor, a vehicle).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

using decomp::regs::R16;
using decomp::regs::R32;
using decomp::regs::W32;

constexpr uint32_t kWeaponDefs = 0x0095F4D8;            // bg_weaponDefs: a pointer to the weapon defs' pointers
constexpr uint32_t kLevelPlayer = 0x0095F534;           // +8: the player's own entity
constexpr uint32_t kGameState = 0x0095BF9C;             // 4: no hints (the game is ending)
constexpr uint32_t kItemList = 0x0096BD10;              // bg_itemlist, 0x34 bytes an item
constexpr uint32_t kConstTriggerUse = 0x0097A81C;       // scr_const_trigger_use
constexpr uint32_t kConstDoorRotating = 0x0097A6E0;     // scr_const_func_door_rotating
constexpr uint32_t kConstDoor = 0x0097A6DC;             // scr_const_func_door
constexpr uint32_t kComBitCheck = 0x002A9890;           // Com_BitCheck(array; the bit in edx)
constexpr uint32_t kUpdateLookAtActorInfo = 0x0024FEF0; // Player_UpdateLookAtActorInfo (the player in eax)
constexpr uint32_t kGetUseList = 0x00264060;            // Player_GetUseList(player, out list): the count
constexpr uint32_t kAnglesToForward = 0x00013C60;       // AngleVectors' forward (angles in edi, out in esi)
constexpr uint32_t kFindMountTrigger = 0x002520F0;      // Player_FindMountTrigger(point in ecx, out entnum in ebx)
constexpr uint32_t kTurretIsUsableBy = 0x00258A10;      // the player in eax, the turret in ecx
constexpr uint32_t kPlayerCanUseTurret = 0x0024DC10;    // the player in ecx, the turret in edx
constexpr uint32_t kFrame = 0x2A34;                     // the frame _chkstk makes

inline uint8_t R8_g_cursorhints(uint32_t va) { return at<uint8_t>(va, 0); }
inline void W8_g_cursorhints(uint32_t va, uint8_t v) { at<uint8_t>(va, 0) = v; }
inline float F32(uint32_t va) { return at<float>(va, 0); }
inline void WF32(uint32_t va, float v) { at<float>(va, 0) = v; }
inline uint32_t Lo8(uint32_t r, uint8_t v) { return (r & 0xFFFFFF00u) | v; }

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; eax, ecx, edx and the xmm registers come back as the callee leaves them, esp at the frame again
void GameCall(uint32_t frame, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = frame;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = frame;
}
}  // namespace

// Player_UpdateCursorHints(player): clears the player state's hint (+0x47c, +0x480, +0x4c0); a dead player shows none.
// A player holding an offhand weapon (def +0x94 == 1, +0x6e4 set) still counting down (+0x3c, nonzero and below def
// +0x618) that he owns (the bit in +0x3f0) shows none either. Otherwise Player_UpdateLookAtActorInfo runs, and unless
// the player entity's +0x297 is set or the game state is 4, the hint is worked out: none (string -1), not at all with
// a mountable weapon (class 3) while flag 0x20 of +0x2c is up, or while +0xc0 has 0x100000. With a mountable weapon a
// mount trigger 25 units ahead (on the yaw only, one unit up) gives hint 7 and the weapon's hint string (+0x844 when
// +0x840 is not empty), stored at once. Then the use list is walked, its first entity that answers decides:
//   the player's own entity (level +8): 9 while +0x4b4 bit 3 is up and +0x2c bit 4 down;
//   an actor (+0x240): 11 for a +0x244 of kind 2 or 3, its name string (+0x1380) when not negative;
//   a trigger_use: its hint (+0xc0) and string (+5 unless 0xff);
//   a turret (type 0x0a) the player can use: 6 and the turret weapon's string; the other turret (0x0e): 2 likewise;
//   an item (type 2), by its item type (+0x24): a weapon 0x0b + its index (0x8b + index when the player owns it),
//   ammo 0x8b + index, 3 and 5: 8, 4: 0x8c;
//   a door or rotating door (type 4) that is closed (+0x298 0 or 7) or opening with +0x2a4 bit 7: 4, or 5 when
//   locked (+0x3b4).
// An entity's own hint (+0xc0, when positive) replaces a nonzero one, its string +0x28c the found one. Turrets that
// cannot be used are passed over; any other entity ends the walk. A hint of 0 clears +0x4c0. Registers are left as
// the game leaves them on every exit; the frame (0x2a34 bytes) holds the locals at the game's slots
void Player_UpdateCursorHints(X86Context& c) {
    uint32_t &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi, &ebp = c.ebp;
    const uint32_t entry = c.esp;
    const uint32_t saved_ebx = ebx, saved_ebp = ebp, saved_esi = esi, saved_edi = edi;
    // _chkstk(0x2a34): its return address and the caller's ecx left above the frame, eax its return address
    W32(entry - 4, 0x00267E1A);
    W32(entry - 8, ecx);
    eax = 0x00267E1A;
    const uint32_t top = entry - kFrame;
    W32(top - 4, ebx);
    W32(top - 8, ebp);
    W32(top - 12, edi);
    const uint32_t player = R32(entry + 4);
    ebp = player;
    ebx = R32(player + 0x23C);
    const uint32_t ps = ebx;
    edi = 0;
    W32(ps + 0x47C, 0);
    W32(ps + 0x480, 0);
    W32(ps + 0x4C0, 0);
    const uint32_t s = top - 16;  // esp after the push of esi; the locals:
    const uint32_t hint = s + 0x10, string_set = s + 0x17, string = s + 0x18, hint_ent = s + 0x1C;
    const uint32_t found = s + 0x20, saved_ps = s + 0x24, count = s + 0x28, point = s + 0x2C;
    const uint32_t forward = s + 0x38, list = s + 0x44;
    W32(saved_ps, ps);

    auto leave = [&](bool pushed_esi) {
        if (pushed_esi) esi = saved_esi;
        edi = saved_edi;
        ebp = saved_ebp;
        ebx = saved_ebx;
        c.esp = entry;
    };

    if (int32_t(R32(player + 0x350)) <= 0) return leave(false);  // health
    edx = R32(ps + 0x80);  // the weapon
    eax = R32(R32(kWeaponDefs) + edx * 4);
    W32(s, esi);
    if (R32(eax + 0x94) == 1 && R32(eax + 0x6E4) != 0) {
        ecx = R32(ps + 0x3C);
        if (int32_t(ecx) < int32_t(R32(eax + 0x618)) && ecx != 0) {
            ecx = ps + 0x3F0;
            GameCall(s, 0x00267E89, kComBitCheck, {ecx});
            if (eax != 0) return leave(true);
        }
    }

    eax = ebp;
    GameCall(s, 0x00267E9B, kUpdateLookAtActorInfo, {});
    eax = Lo8(eax, R8_g_cursorhints(player + 0x297));
    if (uint8_t(eax) != 0) return leave(true);
    if (R32(kGameState) == 4) return leave(true);
    ecx = R32(kWeaponDefs);
    eax = 0xFFFFFFFFu;
    W32(ps + 0x47C, edi);
    W32(ps + 0x480, edi);
    W32(ps + 0x484, eax);
    W32(string, eax);
    eax = R32(ebp + 0x23C);
    edx = R32(eax + 0x80);
    edx = R32(ecx + edx * 4);
    esi = R32(edx + 0x98);  // the weapon's class
    W32(hint, edi);
    W32(hint_ent, edi);
    if ((R8_g_cursorhints(eax + 0x2C) & 0x20) != 0 && esi == 3) return leave(true);
    eax = R32(ebp + 0x23C);
    if ((R32(eax + 0xC0) & 0x100000) != 0) return leave(true);
    ecx = list;
    GameCall(s, 0x00267F22, kGetUseList, {ebp, ecx});
    W32(count, eax);

    if (esi == 3) {
        // a mountable weapon: the point 25 units ahead on the player's yaw, one unit up
        edx = R32(ebp + 0x23C);
        X86Xmm* x = c.xmm;
        x[0] = X86Xmm{};
        x[0].u[0] = R32(edx + 0xA0);
        W32(point + 4, x[0].u[0]);
        x[0] = X86Xmm{};
        W32(found, edi);
        esi = forward;
        edi = point;
        W32(point, x[0].u[0]);
        W32(point + 8, x[0].u[0]);
        GameCall(s, 0x00267F66, kAnglesToForward, {});
        x[0] = X86Xmm{};
        x[0].f[0] = g(0x0083EBC4);
        for (uint32_t i = 0; i < 3; i++) {
            x[1] = X86Xmm{};
            x[1].f[0] = F32(forward + i * 4);
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + F32(ebp + 0x140 + i * 4);
            if (i == 2) x[1].f[0] = x[1].f[0] + g(0x0083EB20);
            WF32(point + i * 4, x[1].f[0]);
        }
        ebx = found;
        ecx = point;
        GameCall(s, 0x00267FCB, kFindMountTrigger, {});
        if (eax != 0) {
            eax = R32(found);
            ecx = R32(ebp + 0x23C);
            edx = R32(ecx + 0x80);
            W32(hint_ent, eax);
            eax = R32(R32(kWeaponDefs) + edx * 4);
            ecx = R32(eax + 0x840);
            W32(hint, 7);
            if (R8_g_cursorhints(ecx) != 0) {
                edx = R32(eax + 0x844);
                W32(string, edx);
            }
        }
        eax = R32(saved_ps);
        ecx = R32(hint);
        edx = R32(hint_ent);
        W32(eax + 0x47C, ecx);
        ecx = R32(string);
        W32(eax + 0x480, edx);
        W32(eax + 0x484, ecx);
        ebx = eax;
        eax = R32(count);
        edi = 0;
    }

    if (eax == edi) return leave(true);
    W8_g_cursorhints(string_set, 0);
    if (int32_t(eax) <= 0) return leave(true);

    // the use list: entity, 8 bytes each; the first that answers decides
    for (;;) {
        esi = R32(list + edi * 8);
        edx = R32(esi + 0x224);
        eax = R32(kLevelPlayer);
        W32(ebx + 0x4C0, edx);
        if (esi == R32(eax + 8)) {
            if ((R8_g_cursorhints(ebx + 0x4B4) & 0x08) != 0 && (R8_g_cursorhints(ebx + 0x2C) & 0x10) == 0) W32(hint, 9);
            goto store;
        }
        eax = R32(esi + 0x240);
        if (eax != 0) {
            // an actor
            eax = R32(esi + 0x244);
            if (eax != 0) {
                eax = R32(eax + 4);
                if (eax == 2 || eax == 3) W32(hint, 0x0B);
            }
            ecx = R32(esi + 0x240);
            eax = (eax & 0xFFFF0000u) | R16(ecx + 0x1380);
            if (int16_t(eax) >= 0) {
                edx = uint32_t(int32_t(int16_t(eax)));
                W32(string, edx);
            }
            goto store;
        }
        eax = Lo8(eax, R8_g_cursorhints(esi));  // the entity's type
        if (uint8_t(eax) == 0) {
            // a trigger_use: its hint and string
            eax = R32(esi + 0x260);
            if (eax != R32(kConstTriggerUse)) goto own_hint;
            eax = R32(esi + 0xC0);
            W32(hint, eax);
            if (eax == 0) goto own_hint;
            eax = Lo8(eax, R8_g_cursorhints(esi + 5));
            if (uint8_t(eax) == 0xFF) goto own_hint;
            ecx = uint8_t(eax);
            W32(string, ecx);
            goto own_hint;
        }
        if (uint8_t(eax) == 0x0A) {
            eax = ebp;
            ecx = esi;
            GameCall(s, 0x00268093, kTurretIsUsableBy, {});
            if (eax == 0) goto next;
            edx = R8_g_cursorhints(esi + 3);
            eax = R32(R32(kWeaponDefs) + edx * 4);
            ecx = R32(eax + 0x840);
            W32(hint, 6);
            if (R8_g_cursorhints(ecx) != 0) {
                edx = R32(eax + 0x844);
                W32(string, edx);
            }
            goto own_hint;
        }
        if (uint8_t(eax) == 0x0E) {
            ecx = ebp;
            edx = esi;
            GameCall(s, 0x002680DA, kPlayerCanUseTurret, {});
            if (eax == 0) goto next;
            eax = R8_g_cursorhints(esi + 3);
            ecx = R32(kWeaponDefs);
            eax = R32(ecx + eax * 4);
            edx = R32(eax + 0x840);
            W32(hint, 2);
            if (R8_g_cursorhints(edx) != 0) {
                eax = R32(eax + 0x844);
                W32(string, eax);
            }
            goto own_hint;
        }
        if (uint8_t(eax) == 2) {
            // an item: its bg_itemlist entry from the pointer (the game's divide by 0x34)
            ecx = R32(esi + 0x3B0);
            ecx = ecx - kItemList;
            eax = 0x4EC4EC4Fu;
            const int64_t p = int64_t(int32_t(eax)) * int32_t(ecx);
            eax = uint32_t(p);
            edx = uint32_t(uint64_t(p) >> 32);
            edx = uint32_t(int32_t(edx) >> 4);
            ecx = edx;
            ecx = ecx >> 31;
            ecx = ecx + edx;
            eax = ecx;
            eax = eax * 0x34u;
            eax = eax + kItemList;
            ecx = R32(eax + 0x24);
            ecx = ecx - 1;
            if (ecx > 4) goto own_hint;
            switch (ecx) {
            case 0:  // a weapon: 0x8b + index when the player owns it, else 0x0b + index
                edx = R32(ebp + 0x23C);
                edi = R32(eax + 0x28);
                edx = edx + 0x3F0;
                {
                    const uint32_t bits = edx;
                    edx = edi;
                    GameCall(s, 0x00268243, kComBitCheck, {bits});
                }
                edi = edi + (eax != 0 ? 0x8Bu : 0x0Bu);
                W32(hint, edi);
                break;
            case 1:  // ammo
                eax = R32(eax + 0x28);
                eax = eax + 0x8B;
                W32(hint, eax);
                break;
            case 3:
                W32(hint, 0x8C);
                break;
            default:  // 2 and 4
                W32(hint, 8);
                break;
            }
            goto own_hint;
        }
        if (uint8_t(eax) == 4) {
            // a door: closed, or opening with +0x2a4 bit 7
            eax = R32(esi + 0x260);
            bool usable;
            if (eax == R32(kConstDoorRotating)) {
                eax = Lo8(eax, R8_g_cursorhints(esi + 0x298));
                if (uint8_t(eax) == 7) goto door;
                usable = uint8_t(eax) == 8;
            } else if (eax == R32(kConstDoor)) {
                eax = Lo8(eax, R8_g_cursorhints(esi + 0x298));
                if (uint8_t(eax) == 0) goto door;
                usable = uint8_t(eax) == 1;
            } else {
                goto own_hint;
            }
            if (!usable) goto own_hint;
            eax = Lo8(eax, R8_g_cursorhints(esi + 0x2A4));
            if (int8_t(eax) >= 0) goto own_hint;
        door:
            eax = R32(esi + 0x3B4);
            W32(hint, eax != 0 ? 5 : 4);
        }
        goto own_hint;

    next:
        eax = R32(count);
        edi = edi + 1;
        if (int32_t(edi) < int32_t(eax)) continue;
        return leave(true);
    }

own_hint:
    // the entity's own hint replaces a nonzero one, its own string the found one
    eax = R32(esi + 0xC0);
    if (int32_t(eax) > 0) {
        ecx = R32(hint);
        if (ecx != 0) W32(hint, eax);
    }
    esi = R32(esi + 0x28C);
    if (esi != 0) {
        W32(ebx + 0x484, esi);
        W8_g_cursorhints(string_set, 1);
    }
store:
    ecx = R32(hint_ent);
    eax = R32(hint);
    W32(ebx + 0x480, ecx);
    ecx = Lo8(ecx, R8_g_cursorhints(string_set));
    W32(ebx + 0x47C, eax);
    if (uint8_t(ecx) == 0) {
        edx = R32(string);
        W32(ebx + 0x484, edx);
    }
    if (eax == 0) W32(ebx + 0x4C0, eax);
    return leave(true);
}
}  // namespace

// the player on the stack
DECOMP_FUNC(00267E10) {
    decomp::Player_UpdateCursorHints(ctx);
    decomp::ReturnCdecl(ctx);
}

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
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// ClientThink_RunPendingTouch (00250960): the client's pending touch run and notified
static void ClientThink_RunPendingTouch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00250960 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00250961 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00250965 push esi
    c.esi = R32(c.ebx + 0x23Cu);  // 00250966 mov esi, [ebx+0x23C]
    c.eax = R32(c.esi + 0x628u);  // 0025096C mov eax, [esi+0x628]
    if (c.eax == 0) {  // 00250974 jnz 0x00250979
        c.esi = Pop(c);  // 00250976 pop esi
        c.ebx = Pop(c);  // 00250977 pop ebx
        return Ret(c);  // 00250978 ret
    }
    c.ecx = c.eax;  // 00250979 mov ecx, eax
    c.ecx = c.ecx & 0xFFFu;  // 0025097B and ecx, 0xFFF
    ua = c.ecx; ub = 0x540u;
    Push(c, c.edi);  // 00250987 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00250A08;  // 00250988 jnl 0x00250A08
    c.edx = R32(c.ecx * 8 + 0x97A96Cu);  // 0025098A mov edx, [ecx*8+0x97A96C]
    c.eax = c.eax >> 12u;  // 00250991 shr eax, 0x0C
    if (c.eax != c.edx) goto loc_00250A08;  // 00250996 jnz 0x00250A08
    c.edi = R32(c.ecx * 8 + 0x97A968u);  // 00250998 mov edi, [ecx*8+0x97A968]
    if (c.edi == 0) goto loc_00250A08;  // 002509A1 jz 0x00250A08
    c.eax = c.edi;  // 002509A3 mov eax, edi
    CallAt(c, 0x00248E10, 0x002509AA);  // 002509A5 call 0x00248E10
    if (c.eax == 0) goto loc_00250A08;  // 002509AC jz 0x00250A08
    c.eax = R32(0x98540Cu);  // 002509AE mov eax, [0x0098540C]
    c.edx = R32(c.esi + 0x62Cu);  // 002509B3 mov edx, [esi+0x62C]
    c.ecx = R32(0x95BC34u);  // 002509B9 mov ecx, [0x0095BC34]
    c.eax = c.eax - c.edx;  // 002509BF sub eax, edx
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00250A08;  // 002509C3 jle 0x00250A08
    W32(c.esi + 0x628u, 0x0u);  // 002509C5 mov dword ptr [esi+0x628], 0x00
    c.ecx = R32(0x97A814u);  // 002509CF mov ecx, [0x0097A814]
    Push(c, c.ecx);  // 002509D5 push ecx
    c.eax = c.ebx;  // 002509D6 mov eax, ebx
    CallAt(c, 0x0024F570, 0x002509DD);  // 002509D8 call 0x0024F570
    c.eax = R32(c.edi + 0x338u);  // 002509DD mov eax, [edi+0x338]
    c.esp = c.esp + 0x4u;  // 002509E3 add esp, 0x04
    if (c.eax == 0) goto loc_00250A08;  // 002509E8 jz 0x00250A08
    Push(c, 0x0u);  // 002509EA push 0x00
    Push(c, c.ebx);  // 002509EC push ebx
    Push(c, c.edi);  // 002509ED push edi
    W8(c.edi + 0x297u, uint8_t(0x1u));  // 002509EE mov byte ptr [edi+0x297], 0x01
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x002509FC);  // 002509F5 call [eax*4+0x8DA814]
    c.esp = c.esp + 0xCu;  // 002509FC add esp, 0x0C
    c.edi = Pop(c);  // 002509FF pop edi
    c.esi = Pop(c);  // 00250A00 pop esi
    c.eax = 0x1u;  // 00250A01 mov eax, 0x01
    c.ebx = Pop(c);  // 00250A06 pop ebx
    return Ret(c);  // 00250A07 ret
loc_00250A08:
    c.edi = Pop(c);  // 00250A08 pop edi
    c.esi = Pop(c);  // 00250A09 pop esi
    c.eax = 0u;  // 00250A0A xor eax, eax
    c.ebx = Pop(c);  // 00250A0C pop ebx
    return Ret(c);  // 00250A0D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00250960) { decomp::exact::ClientThink_RunPendingTouch(ctx); }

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

uint32_t R32_g_misc_lists(uint32_t a) { return kernel::R32(a); }
void W32_g_misc_lists(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// Player_CopyViewState (ecx the entity): its view origin and angles (+0x140, +0x150) copied into its client (+0x248,
// at +0xd0 and +0xf0), then the client's first 0x2e words copied to 0x9883b0 and its 0x2c words from +0xc0 to 0x988470
void Player_CopyViewState(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32_g_misc_lists(c.ecx + 0x248);
    c.edx = R32_g_misc_lists(c.ecx + 0x140);
    W32_g_misc_lists(c.eax + 0xD0, c.edx);
    c.edx = R32_g_misc_lists(c.ecx + 0x144);
    W32_g_misc_lists(c.eax + 0xD4, c.edx);
    c.edx = R32_g_misc_lists(c.ecx + 0x148);
    W32_g_misc_lists(c.eax + 0xD8, c.edx);
    c.edx = R32_g_misc_lists(c.ecx + 0x150);
    W32_g_misc_lists(c.eax + 0xF0, c.edx);
    c.edx = R32_g_misc_lists(c.ecx + 0x154);
    W32_g_misc_lists(c.eax + 0xF4, c.edx);
    c.ecx = R32_g_misc_lists(c.ecx + 0x158);
    W32_g_misc_lists(c.eax + 0xF8, c.ecx);
    for (uint32_t i = 0; i < 0x2E; i++) W32_g_misc_lists(0x009883B0 + i * 4, R32_g_misc_lists(c.eax + i * 4));
    for (uint32_t i = 0; i < 0x2C; i++) W32_g_misc_lists(0x00988470 + i * 4, R32_g_misc_lists(c.eax + 0xC0 + i * 4));
    c.ecx = 0;  // rep movsd counts down to 0
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}
}  // namespace
// ecx the entity
DECOMP_FUNC(0024BEC0) { decomp::Player_CopyViewState(ctx); }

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

// Player_Touch (002538F0): the player touches a sentient: an actor's claimed node taken when it is at it
void Player_Touch(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x10u);
    c.edx = c.ebp;
    CallAt(c, 0x0024D3C0, 0x00253902);
    if (c.eax == 0) {
        c.eax = R32(c.edi + 0x23Cu);
        c.ecx = R32(0x98540Cu);
        W32(c.eax + 0x620u, c.ecx);
    }
    c.edx = R32(c.edi + 0x23Cu);
    c.eax = R32(0x98540Cu);
    W32(c.edx + 0x624u, c.eax);
    c.esi = R32(c.ebp + 0x240u);
    if (c.esi == 0) goto loc_002539FE;
    c.eax = R32(c.esi + 0x1390u);
    if (c.eax != 0) goto loc_002539FE;
    c.eax = R32(c.esi + 0x7D8u);
    if (c.eax != 0) goto loc_002539FE;
    if ((R32(c.esi + 0x310u) & 0x2000000u) == 0) goto loc_002539FE;
    Push(c, c.ebx);
    c.edx = c.esi;
    CallAt(c, 0x00201D40, 0x0025396B);
    if (c.eax != 0) {
        c.eax = R32(c.edi + 0x23Cu);
        LoadSS(c, 1, R32(c.eax + 0x5B4u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x144u);
        LoadSS(c, 0, R32(c.eax + 0x5B0u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x140u);
        c.eax = c.eax + 0x5B0u;
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (c.xmm[2].f[0] >= F(0x83EB94u)) goto loc_002539FD;
        c.eax = R32(c.ebp + 0x244u);
        c.ebx = R32(c.edi + 0x244u);
        CallAt(c, 0x002048C0, 0x002539C6);
    }
    c.ecx = R32(c.edi + 0x244u);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x000123D0, 0x002539D5);
    c.ecx = c.eax;
    c.eax = R32(c.ebp + 0x244u);
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.ecx = R32(c.eax + 0x4u);
    c.ebx = 0x1u;
    c.ebx = c.ebx << (c.ecx & 31);
    c.edx = ~c.edx;
    c.esp = c.esp + 0x4u;
    if ((c.ebx & c.edx) == 0) goto loc_002539FD;
    W32(c.esi + 0x1390u, c.edi);
loc_002539FD:
    c.ebx = Pop(c);
loc_002539FE:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_ClientStopUsingTurret (0025B3F0): the player leaves a turret: event, teleport back, view angles, relink and
// notify (in: EAX)
void G_ClientStopUsingTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x1A0u);
    c.ebp = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    Push(c, c.edi);
    c.eax = c.eax & 0xFFFu;
    c.ebx = 0u;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025B429;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0025B429;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0025B429:
    W8(c.esi + 0x1u, uint8_t((c.ebx & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x51u)));
    if ((c.eax & 0xFF) == 0xFFu) goto loc_0025B45D;
    ua = (c.eax & 0xFF); ub = 0x2u;
    Push(c, c.ebx);
    if (ua == ub) {
        Push(c, 0x90u);
        goto loc_0025B44F;
    }
    if ((c.eax & 0xFF) == 0x1u) {
        Push(c, 0x8Fu);
        goto loc_0025B44F;
    }
    Push(c, 0x8Eu);
loc_0025B44F:
    c.eax = c.edi;
    CallAt(c, 0x002A80B0, 0x0025B456);
    c.esp = c.esp + 0x8u;
    W8(c.ebp + 0x51u, uint8_t(0xFFu));
loc_0025B45D:
    c.ecx = c.ebp + 0x58u;
    c.eax = c.edi;
    CallAt(c, 0x0024EEC0, 0x0025B467);
    c.eax = c.edi + 0x150u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x0025B474);
    CallAt(c, 0x002D7FE0, 0x0025B479);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) & 0xFFFF9FFFu);
    c.eax = R32(c.edi + 0x23Cu);
    W32(c.eax + 0x464u, c.ebx);
    c.ecx = R32(c.edi + 0x23Cu);
    W32(c.ecx + 0x468u, c.ebx);
    W8(c.edi + 0x297u, uint8_t((c.ebx & 0xFF)));
    W8(c.esi + 0x297u, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x1A0u, c.ebx);
    W8(c.ebp + 0x3u, uint8_t(uint32_t(R8(c.ebp + 0x3u)) & 0xF7u));
    c.edx = R32(0x97A864u);
    Push(c, c.edx);
    CallAt(c, 0x002B75C0, 0x0025B4C3);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002538F0) { decomp::Player_Touch(ctx); }
DECOMP_FUNC(0025B3F0) { decomp::G_ClientStopUsingTurret(ctx); }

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

// G_ClientImpacts (00251920): ClientImpacts with the argument, the entity's touch count (+0x7C) and list (+0x80)
// (in: EAX)
void G_ClientImpacts(X86Context& c) {
    c.edx = R32(c.eax + 0x7Cu);
    c.ecx = c.eax + 0x80u;
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00250BF0, 0x00251935);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00251920) { decomp::G_ClientImpacts(ctx); }

// ---- from g_uselist.cpp ----
// The server game's use list: Player_GetUseList, the entities a player could use (press the use button on) right
// now, best first. Player_UpdateCursorHints takes the hint from its first entry.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kChkStk = 0x001F0FB0;             // _chkstk (eax the frame size)
constexpr uint32_t kSinCos = 0x000110F0;             // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kAreaEntities = 0x002CC400;       // SV_AreaEntities(list, max, contents; ecx mins, eax maxs)
constexpr uint32_t kCanItemBeGrabbed = 0x002B68F0;   // BG_CanItemBeGrabbed(ecx entity state, edx 0, ps)
constexpr uint32_t kQsort = 0x001EF880;              // qsort(base, count, size, compare)
constexpr uint32_t kCompareUse = 0x00248AA0;         // UseList_CompareScore: the lower score first
constexpr uint32_t kDObjGetBoneIndex = 0x0023A440;   // the bone of a name's hash in a DObj (eax), ret 4
constexpr uint32_t kGetWorldTagMatrix = 0x002E3780;  // G_DObjGetWorldTagMatrix(ent, tag, out 4x4)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;            // __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kSvTrace = 0x002E9AF0;            // SV_Trace(results, mins, maxs, end, pass, mask, 0...), ebx start
constexpr uint32_t kEntHandles = 0x0097A968;         // the entity handles: entity, then its use count (8 bytes)
constexpr uint32_t kHashBits = 0x0098F154;           // bit 1: kTagAimHash made, bit 2: kSecondHash made
constexpr uint32_t kTagAimHash = 0x0098F150;         // the hash of "tag_aim" (0x00839A18)
constexpr uint32_t kSecondHash = 0x0098F14C;         // the hash of "second_88" (0x0083B390)
constexpr uint32_t kOriginBits = 0x0098B840;         // bit 1: kTagOriginHash made
constexpr uint32_t kTagOriginHash = 0x0098B83C;      // the hash of "tag_origin" (0x00832B04)
constexpr uint32_t kDegToRad = 0x0083EDD8;
constexpr uint32_t kZero4 = 0x0082E680;              // 16 bytes of 0.0
constexpr uint32_t kThree4 = 0x0082E660;             // 3.0 x 4
constexpr uint32_t kHalf4 = 0x0082E670;              // 0.5 x 4
constexpr uint32_t kZeroVec = 0x0082E290;            // vec4 (0, 0, 0, 1)
constexpr uint32_t kOne = 0x0083EB20;
constexpr uint32_t kZero = 0x0083EAFC;
constexpr uint32_t kPenalty = 0x0083F0DC;            // 100000: the score of an entity behind something

void LoadPS(X86Xmm& r, uint32_t a) {
    for (uint32_t i = 0; i < 4; i++) r.u[i] = R32(a + i * 4);
}
void StorePS(uint32_t a, const X86Xmm& r) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, r.u[i]);
}
// shufps d, s, imm
void Shufps(X86Xmm& d, const X86Xmm& s, uint32_t imm) {
    const X86Xmm a = d, b = s;
    d.u[0] = a.u[imm & 3];
    d.u[1] = a.u[(imm >> 2) & 3];
    d.u[2] = b.u[(imm >> 4) & 3];
    d.u[3] = b.u[(imm >> 6) & 3];
}

// lahf after ucomiss / fucomip of a with b: ZF, PF, CF of the compare in ah (SF 0, bit 1 set)
void Lahf(X86Context& c, double a, double b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    SetHigh8(c.eax, zf << 6 | pf << 2 | 2u | cf);
}
// test ah, 0x44; jnp: false (the jump taken) when exactly one of ZF and PF is set, that is when equal and ordered
bool AhParityEven(const X86Context& c) { return __builtin_parity(uint8_t(c.eax >> 8) & 0x44) == 0; }

double& St(X86Context& c, uint32_t i) { return c.st[(c.top + i) & 7]; }
void Fld(X86Context& c, uint32_t a) { x87_push(c, double(F(a))); }
void Fstp(X86Context& c, uint32_t a) {
    W32(a, Bits(float(St(c, 0))));
    x87_pop(c);
}

// the game's hash of a name, lower case: h = rotl(h, 5) ^ character. ch holds the character in its low byte (the
// first one already loaded), p points at it; tmp is the register the game rotates in
void HashName(uint32_t& ch, uint32_t& h, uint32_t& tmp, uint32_t& p) {
    do {
        if (int8_t(ch) >= 0x41 && int8_t(ch) <= 0x5A) SetLow8(ch, uint8_t(ch) + 0x20);
        tmp = h;
        h = h << 5;
        tmp = tmp >> 27;
        tmp = tmp | h;
        h = uint32_t(int32_t(int8_t(ch)));
        SetLow8(ch, R8(p + 1));
        h = h ^ tmp;
        p = p + 1;
    } while (uint8_t(ch) != 0);
}
}  // namespace

// Player_GetUseList(player, list): fills list (8 bytes an entry: the entity, its score) with the entities near the
// player he could use, and sorts it by score (lower first); returns how many of them are usable.
// The candidates are SV_AreaEntities' entities (contents 0x204000) in the box 150 units around the eye (96 below it)
// that are not the player: items (type 2), entities with contents 0x200000 (use triggers) and actors whose +0x1374
// is set. One counts if its center (the middle of its absmin/absmax) is no higher than the player's origin + 100, no
// farther from the eye than 100 (128 for a turret, type 0x0e) and in front of the view (the dot of the eye-to-center
// direction with the view's forward is above 0; for a turret at least 0.38). Its score is (1 - (dot - 0.76) / 0.24)
// * 200, 200 less for a trigger_use, 10000 more for an item the player cannot pick up (BG_CanItemBeGrabbed), plus the
// distance. After the first sort the entities but the ungrabbable items are walked in order until one is usable:
// its point is the center (the eye height for a turret 0x0e; the bone tag_aim, or tag_origin, for a turret 0x0a). A
// trigger_use with a cone (+0x90 below 1) that the player does not face (the trigger's yaw +0x94 against the view's
// flat forward, then against an old eye-to-center delta, the game's own leftover) is passed over with 100000 added;
// a "second_88" entity (+0x268) or one whose point lies within 15 units of the player's origin (x and y) is usable;
// otherwise a trace (mask 0x200011) from the eye to the point decides: a clear one or one ending on the entity is
// usable, one stopped before gets 100000 added. The list is sorted again; the count is the walked entities less the
// ones passed over. Registers, the frame and the x87 stack are left as the game leaves them.
void Player_GetUseList(X86Context& c) {
    uint32_t &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi, &ebp = c.ebp;
    X86Xmm* x = c.xmm;
    Push(c, ebp);
    ebp = c.esp;
    c.esp &= 0xFFFFFFF0u;
    eax = 0x1664;
    CallAt(c, kChkStk, 0x00264070);
    Push(c, ebx);
    Push(c, esi);
    Push(c, edi);
    const uint32_t s = c.esp;  // the frame; the locals at s + their offset
    const uint32_t area = s + 0x170;  // SV_AreaEntities' list, 0x540 entity numbers

    // rep stosd: the area list cleared
    eax = 0;
    for (uint32_t i = 0; i < 0x540; i++) W32(area + i * 4, eax);
    ecx = 0;
    edi = area + 0x540 * 4;

    // the view's forward (s+0x54) from the player state's angles (+0x9c pitch, +0xa0 yaw)
    edi = R32(ebp + 8);  // the player
    esi = R32(edi + 0x23C);  // his player state
    LoadSS(c, 0, R32(esi + 0xA0));
    x[0].f[0] = x[0].f[0] * F(kDegToRad);
    ebx = 0;
    Push(c, ecx);  // SinCos' argument slot, esp = s - 4 until SV_AreaEntities
    ecx = s + 0x0C;
    eax = s + 0x18;
    W32(s + 0x160, ebx);
    W32(s + 0x1C, ebx);  // the entries filled
    W32(s + 0x14, ebx);  // the items that cannot be grabbed
    W32(s + 0xAC, esi);
    W32(c.esp, x[0].u[0]);
    CallAt(c, kSinCos, 0x002640C7);  // yaw: sin s+0x18, cos s+0x0c
    LoadSS(c, 0, R32(esi + 0x9C));
    x[0].f[0] = x[0].f[0] * F(kDegToRad);
    ecx = s + 0x20;
    eax = s + 0x10;
    W32(c.esp, x[0].u[0]);
    CallAt(c, kSinCos, 0x002640E9);  // pitch: sin s+0x10, cos s+0x20
    LoadSS(c, 0, R32(s + 0x20));
    LoadSS(c, 5, R32(edi + 0x140));  // xmm5, xmm6, xmm4: the eye, kept through the first walk
    LoadSS(c, 4, R32(esi + 0xAC));
    LoadSS(c, 6, R32(edi + 0x144));
    x[1] = x[0];
    x[0].f[0] = x[0].f[0] * F(s + 0x18);
    x[1].f[0] = x[1].f[0] * F(s + 0x0C);
    W32(s + 0x58, x[0].u[0]);
    x[0] = X86Xmm{};
    x[0].f[0] = x[0].f[0] - F(s + 0x10);
    W32(s + 0x5C, x[0].u[0]);
    LoadSS(c, 0, R32(edi + 0x148));
    W32(s + 0x54, x[1].u[0]);
    x[4].f[0] = x[4].f[0] + x[0].f[0];  // the eye's z: viewheight + origin z

    // the box: mins s+0x80, maxs s+0x60; the eye at s+0xc0
    LoadSS(c, 0, R32(0x0083EBF0));  // 150
    x[1] = x[5];
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    W32(s + 0x80, x[1].u[0]);
    x[1] = x[6];
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    W32(s + 0x84, x[1].u[0]);
    LoadSS(c, 1, R32(0x00830BF0));  // 96
    x[2] = x[4];
    x[2].f[0] = x[2].f[0] - x[1].f[0];
    W32(s + 0x88, x[2].u[0]);
    x[2] = x[5];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    W32(s + 0x60, x[2].u[0]);
    Push(c, 0x00204000);
    x[2] = x[6];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    eax = area;
    Push(c, 0x540);
    x[0] = x[4];
    Push(c, eax);
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    eax = s + 0x60;
    ecx = s + 0x80;
    W32(s + 0xC0, x[5].u[0]);
    W32(s + 0xC4, x[6].u[0]);
    W32(s + 0xC8, x[4].u[0]);
    W32(s + 0x64, x[2].u[0]);
    W32(s + 0x68, x[0].u[0]);
    CallAt(c, kAreaEntities, 0x002641E1);
    c.esp += 0x10;
    esi = 0;
    W32(s + 0x20, eax);  // how many

    // the first walk: each candidate's entry (ebx at its score)
    if (int32_t(eax) > int32_t(ebx)) {
        ebx = R32(ebp + 0xC) + 4;
        do {
            ecx = R32(area + esi * 4);
            eax = ecx & 0xFFF;
            edi = 0;
            if (int32_t(eax) < 0x540) {
                edx = R32(kEntHandles + 4 + eax * 8);
                ecx = ecx >> 12;
                if (ecx == edx) edi = R32(kEntHandles + eax * 8);
            }
            edx = R32(ebp + 8);
            if (edx == edi) goto next1;
            SetLow8(ecx, R8(edi));  // the entity's type, in cl to the end
            if (uint8_t(ecx) != 2 && (R32(edi + 0x134) & 0x200000) == 0) {
                eax = R32(edi + 0x240);  // an actor that can be used
                if (eax == 0) goto next1;
                if (R8(eax + 0x1374) == 0) goto next1;
            }
            LoadSS(c, 0, R32(0x0083EB90));  // the range: 100, 128 for a turret 0x0e
            W32(s + 0x0C, x[0].u[0]);
            if (uint8_t(ecx) == 0x0E) {
                LoadSS(c, 0, R32(0x0083EBE8));
                W32(s + 0x0C, x[0].u[0]);
            }
            // the delta from the eye to the center (absmin +0x100, absmax +0x110), s+0x30
            LoadSS(c, 3, R32(0x0083EB24));  // 0.5
            LoadSS(c, 1, R32(edi + 0x114));
            x[1].f[0] = x[1].f[0] + F(edi + 0x104);
            LoadSS(c, 0, R32(edi + 0x110));
            x[0].f[0] = x[0].f[0] + F(edi + 0x100);
            LoadSS(c, 2, R32(edi + 0x118));
            x[2].f[0] = x[2].f[0] + F(edi + 0x108);
            x[1].f[0] = x[1].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] * x[3].f[0];
            x[1].f[0] = x[1].f[0] - x[6].f[0];
            x[0].f[0] = x[0].f[0] - x[5].f[0];
            W32(s + 0x34, x[1].u[0]);
            LoadSS(c, 1, R32(edx + 0x148));
            x[1].f[0] = x[1].f[0] + F(0x008FF00C);  // 100
            x[2].f[0] = x[2].f[0] * x[3].f[0];
            {
                const bool too_high = x[2].f[0] > x[1].f[0];
                W32(s + 0x30, x[0].u[0]);
                x[0] = x[2];
                x[0].f[0] = x[0].f[0] - x[4].f[0];
                W32(s + 0x38, x[0].u[0]);
                if (too_high) goto next1;
            }
            // its length (s+0x40, rsqrt with one Newton step) and the delta normalized
            LoadPS(x[2], s + 0x30);
            x[1] = x[2];
            for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] * x[2].f[i];
            x[3] = x[1];
            x[7] = x[1];
            Shufps(x[3], x[1], 0xAA);
            Shufps(x[7], x[1], 0x55);
            x[1].f[0] = x[1].f[0] + x[7].f[0];
            x[1].f[0] = x[1].f[0] + x[3].f[0];
            {
                const float a = x[1].f[0], b = F(kZero4);
                const bool zf = a != a || b != b || a == b;
                StorePS(s + 0x70, x[1]);
                if (zf) {
                    eax = R32(s + 0x70);
                    W32(s + 0x40, eax);
                    eax = R32(s + 0x74);
                    W32(s + 0x44, eax);
                    eax = R32(s + 0x78);
                    W32(s + 0x48, eax);
                    eax = R32(s + 0x7C);
                    W32(s + 0x4C, eax);
                } else {
                    StorePS(s + 0x60, x[1]);
                    x[3].f[0] = 1.0f / std::sqrt(x[1].f[0]);
                    W32(s + 0x60, x[3].u[0]);
                    LoadPS(x[3], s + 0x60);
                    x[1].f[0] = x[1].f[0] * x[3].f[0];
                    x[7] = x[1];
                    x[7].f[0] = x[7].f[0] * x[3].f[0];
                    LoadPS(x[3], kThree4);
                    x[3].f[0] = x[3].f[0] - x[7].f[0];
                    x[3].f[0] = x[3].f[0] * x[1].f[0];
                    x[3].f[0] = x[3].f[0] * F(kHalf4);
                    StorePS(s + 0x40, x[3]);
                }
            }
            LoadSS(c, 3, R32(s + 0x40));
            x[1] = X86Xmm{};
            Lahf(c, x[3].f[0], x[1].f[0]);
            if (AhParityEven(c)) {
                x[0].u[0] = x[3].u[0];
                Shufps(x[0], x[0], 0x00);
                x[7] = x[0];
                Shufps(x[7], x[0], 0x00);
                for (int i = 0; i < 4; i++) x[2].f[i] = x[2].f[i] / x[7].f[i];
                StorePS(s + 0x30, x[2]);
                LoadSS(c, 0, R32(s + 0x38));
            }
            if (x[3].f[0] > F(s + 0x0C)) goto next1;  // too far
            // in front: the dot with the forward
            x[0].f[0] = x[0].f[0] * F(s + 0x5C);
            LoadSS(c, 2, R32(s + 0x34));
            x[2].f[0] = x[2].f[0] * F(s + 0x58);
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            LoadSS(c, 2, R32(s + 0x30));
            x[2].f[0] = x[2].f[0] * F(s + 0x54);
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            if (x[1].f[0] >= x[0].f[0]) goto next1;
            if (uint8_t(ecx) == 0x0E) {
                LoadSS(c, 1, R32(0x0083F1AC));  // 0.38
                if (x[1].f[0] > x[0].f[0]) goto next1;
            }
            // the score
            x[0].f[0] = x[0].f[0] - F(0x0083F1A8);  // 0.76
            x[0].f[0] = x[0].f[0] / F(0x0083F1A4);  // 0.24
            LoadSS(c, 1, R32(kOne));
            x[1].f[0] = x[1].f[0] - x[0].f[0];
            LoadSS(c, 0, R32(0x0083EF08));  // 200
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            W32(ebx, x[1].u[0]);
            ecx = R32(edi + 0x260);  // the classname
            if (ecx == R32(kConstTriggerUse)) {
                x[1].f[0] = x[1].f[0] - x[0].f[0];
                W32(ebx, x[1].u[0]);
            }
            if (R8(edi) == 2) {
                edx = R32(edx + 0x23C);
                Push(c, edx);
                edx = 0;
                ecx = edi;
                CallAt(c, kCanItemBeGrabbed, 0x00264466);
                c.esp += 4;
                if (eax == 0) {
                    eax = R32(s + 0x14);
                    LoadSS(c, 0, R32(ebx));
                    x[0].f[0] = x[0].f[0] + F(0x0083F010);  // 10000
                    eax = eax + 1;
                    W32(ebx, x[0].u[0]);
                    W32(s + 0x14, eax);
                }
            }
            ecx = R32(s + 0x1C);
            x[3].f[0] = x[3].f[0] + F(ebx);
            ecx = ecx + 1;
            W32(ebx - 4, edi);
            W32(ebx, x[3].u[0]);
            W32(s + 0x1C, ecx);
            ebx = ebx + 8;
        next1:
            eax = R32(s + 0x20);
            esi = esi + 1;
        } while (int32_t(esi) < int32_t(eax));
    }

    esi = R32(s + 0x1C);
    eax = R32(ebp + 0xC);
    Push(c, kCompareUse);
    Push(c, 8);
    Push(c, esi);
    Push(c, eax);
    CallAt(c, kQsort, 0x002644BF);
    edx = R32(s + 0x14);
    eax = 0;
    esi = esi - edx;  // the ungrabbable items, sorted last, left out
    c.esp += 0x10;
    W32(s + 0x1C, esi);
    W32(s + 0x10, eax);  // the entries passed over
    W32(s + 0x20, eax);  // the index
    if (int32_t(esi) <= int32_t(eax)) goto done;

    // the second walk, in score order, until an entity is usable (edi and s+0x14 at the entry's score)
    edi = R32(ebp + 0xC) + 4;
    W32(s + 0x14, edi);
    for (;;) {
        esi = R32(edi - 4);
        // the point: the center (s+0x40)
        LoadSS(c, 3, R32(0x0083EB24));
        LoadSS(c, 0, R32(esi + 0x110));
        LoadSS(c, 1, R32(esi + 0x114));
        LoadSS(c, 2, R32(esi + 0x118));
        SetLow8(eax, R8(esi));
        x[0].f[0] = x[0].f[0] + F(esi + 0x100);
        x[1].f[0] = x[1].f[0] + F(esi + 0x104);
        x[2].f[0] = x[2].f[0] + F(esi + 0x108);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[1].f[0] = x[1].f[0] * x[3].f[0];
        x[2].f[0] = x[2].f[0] * x[3].f[0];
        W32(s + 0x40, x[0].u[0]);
        W32(s + 0x44, x[1].u[0]);
        W32(s + 0x48, x[2].u[0]);
        if (uint8_t(eax) == 0x0E) {
            LoadSS(c, 0, R32(s + 0xC8));  // at the eye's height
            W32(s + 0x48, x[0].u[0]);
        }
        if (uint8_t(eax) == 0x0A) {
            // a turret: its tag_aim, or tag_origin, when its DObj has one
            SetLow8(eax, R8(kHashBits));
            ebx = 1;
            if ((uint8_t(ebx) & uint8_t(eax)) == 0) {
                W32(kHashBits, R32(kHashBits) | ebx);
                ecx = 0;
                edx = 0x00839A18;
                SetLow8(eax, 0x74);
                HashName(eax, ecx, ebx, edx);
                W32(kTagAimHash, ecx);
                ebx = 1;
            } else {
                ecx = R32(kTagAimHash);
            }
            eax = R32(esi + 0x22C);  // its DObj
            if (eax == 0) {
                eax = 0xFFFFFFFFu;
            } else {
                if (ecx != 0) {
                    Push(c, ecx);
                    CallAt(c, kDObjGetBoneIndex, 0x002645CB);
                } else {
                    eax = 0xFFFFFFFFu;
                }
                if ((uint8_t(ebx) & R8(kOriginBits)) == 0) {
                    W32(kOriginBits, R32(kOriginBits) | ebx);
                    edx = 0;
                    edi = 0x00832B04;
                    SetLow8(ecx, 0x74);
                    HashName(ecx, edx, ebx, edi);
                    edi = R32(s + 0x14);
                    W32(kTagOriginHash, edx);
                }
                if (int32_t(eax) < 0) {
                    ecx = R32(kTagOriginHash);
                    if (R32(kTagAimHash) == ecx) eax = 0;
                }
            }
            if (int32_t(eax) >= 0) {
                edx = s + 0xF0;
                Push(c, edx);
                Push(c, eax);
                Push(c, esi);
                CallAt(c, kGetWorldTagMatrix, 0x00264641);
                LoadSS(c, 0, R32(s + 0x120));
                W32(s + 0x40, x[0].u[0]);
                LoadSS(c, 0, R32(s + 0x124));
                W32(s + 0x44, x[0].u[0]);
                LoadSS(c, 0, R32(s + 0x128));
                c.esp += 0xC;
                W32(s + 0x48, x[0].u[0]);
            }
        }

        // a trigger_use with a cone (+0x90 below 1, its yaw +0x94) the player must face
        eax = R32(esi + 0x260);
        if (eax == R32(kConstTriggerUse)) {
            LoadSS(c, 0, R32(kOne));
            if (x[0].f[0] > F(esi + 0x90)) {
                // the view's forward flat (s+0x24)
                LoadSS(c, 2, R32(s + 0x58));
                LoadSS(c, 1, R32(s + 0x54));
                x[0] = X86Xmm{};
                x[3] = x[2];
                x[3].f[0] = x[3].f[0] * x[2].f[0];
                W32(s + 0x28, x[2].u[0]);
                x[2] = x[1];
                W32(s + 0x2C, x[0].u[0]);
                x[0].f[0] = x[0].f[0] * x[0].f[0];
                x[2].f[0] = x[2].f[0] * x[1].f[0];
                x[3].f[0] = x[3].f[0] + x[2].f[0];
                x[3].f[0] = x[3].f[0] + x[0].f[0];
                W32(s + 0x18, x[3].u[0]);
                Fld(c, s + 0x18);
                W32(s + 0x24, x[1].u[0]);
                W32(s + 0xA0, x[0].u[0]);
                CallAt(c, kCrtSqrt, 0x002646EB);
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                Fstp(c, s + 0x18);
                Fld(c, kZero);
                Fld(c, s + 0x18);
                Lahf(c, St(c, 0), St(c, 1));
                x87_pop(c);
                x87_pop(c);
                if (AhParityEven(c)) {
                    LoadSS(c, 0, R32(kOne));
                    x[0].f[0] = x[0].f[0] / F(s + 0x18);
                    x[1] = x[0];
                    x[1].f[0] = x[1].f[0] * F(s + 0x54);
                    W32(s + 0x24, x[1].u[0]);
                    x[1] = x[0];
                    x[1].f[0] = x[1].f[0] * F(s + 0x58);
                    x[0].f[0] = x[0].f[0] * F(kZero);
                    W32(s + 0x28, x[1].u[0]);
                    W32(s + 0x2C, x[0].u[0]);
                }
                // the trigger's direction (s+0x70)
                LoadSS(c, 0, R32(esi + 0x94));
                x[0].f[0] = x[0].f[0] * F(kDegToRad);
                Push(c, ecx);
                ecx = s + 0x9C;
                eax = s + 0x98;
                W32(c.esp, x[0].u[0]);
                CallAt(c, kSinCos, 0x0026476E);
                x[0] = X86Xmm{};
                x[0].f[0] = x[0].f[0] * F(kDegToRad);
                ecx = s + 0xA8;
                eax = s + 0xA4;
                W32(c.esp, x[0].u[0]);
                CallAt(c, kSinCos, 0x00264791);
                LoadSS(c, 0, R32(s + 0xA8));
                x[2] = X86Xmm{};
                x[1] = x[0];
                x[0].f[0] = x[0].f[0] * F(s + 0x98);
                x[1].f[0] = x[1].f[0] * F(s + 0x9C);
                x[3] = x[0];
                x[0] = x[2];
                x[0].f[0] = x[0].f[0] - F(s + 0xA4);
                W32(s + 0x78, x[0].u[0]);
                x[0].f[0] = x[0].f[0] * F(s + 0x2C);
                W32(s + 0x70, x[1].u[0]);
                x[1].f[0] = x[1].f[0] * F(s + 0x24);
                W32(s + 0x74, x[3].u[0]);
                x[3].f[0] = x[3].f[0] * F(s + 0x28);
                x[0].f[0] = x[0].f[0] + x[3].f[0];
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = x[2];
                c.esp += 4;
                x[1].f[0] = x[1].f[0] - x[0].f[0];
                if (!(x[1].f[0] > F(esi + 0x90))) goto passed_over;
                // again with the flat delta of s+0x30 (the first walk's last one)
                Fld(c, s + 0x34);
                LoadSS(c, 0, R32(s + 0x30));
                St(c, 0) = x87_prec(c, St(c, 0) * double(F(s + 0x34)));
                W32(s + 0x24, x[0].u[0]);
                Fld(c, s + 0x30);
                LoadSS(c, 0, R32(s + 0x34));
                St(c, 0) = x87_prec(c, St(c, 0) * double(F(s + 0x30)));
                W32(s + 0x28, x[0].u[0]);
                W32(s + 0x2C, x[2].u[0]);
                St(c, 1) = x87_prec(c, St(c, 1) + St(c, 0));
                x87_pop(c);
                St(c, 0) = x87_prec(c, St(c, 0) + double(F(s + 0xA0)));
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                CallAt(c, kCrtSqrt, 0x00264848);
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                Fstp(c, s + 0x0C);
                Fld(c, kZero);
                Fld(c, s + 0x0C);
                Lahf(c, St(c, 0), St(c, 1));
                x87_pop(c);
                x87_pop(c);
                if (AhParityEven(c)) {
                    LoadSS(c, 0, R32(kOne));
                    x[0].f[0] = x[0].f[0] / F(s + 0x0C);
                    LoadSS(c, 2, R32(s + 0x30));
                    LoadSS(c, 3, R32(s + 0x34));
                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                    x[3].f[0] = x[3].f[0] * x[0].f[0];
                    x[0].f[0] = x[0].f[0] * F(kZero);
                } else {
                    LoadSS(c, 3, R32(s + 0x28));
                    LoadSS(c, 2, R32(s + 0x24));
                    LoadSS(c, 0, R32(s + 0x2C));
                }
                LoadSS(c, 1, R32(s + 0x78));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                LoadSS(c, 0, R32(s + 0x74));
                x[0].f[0] = x[0].f[0] * x[3].f[0];
                x[1].f[0] = x[1].f[0] + x[0].f[0];
                LoadSS(c, 0, R32(s + 0x70));
                x[0].f[0] = x[0].f[0] * x[2].f[0];
                x[1].f[0] = x[1].f[0] + x[0].f[0];
                x[0] = X86Xmm{};
                x[0].f[0] = x[0].f[0] - x[1].f[0];
                LoadSS(c, 1, R32(esi + 0x90));
                if (x[1].f[0] > x[0].f[0]) {
                passed_over:
                    LoadSS(c, 0, R32(edi));
                    x[0].f[0] = x[0].f[0] + F(kPenalty);
                    W32(edi, x[0].u[0]);
                    goto next2;
                }
            }
        }

        // a "second_88" is usable as it is
        SetLow8(ecx, R8(kHashBits));
        eax = 2;
        if ((uint8_t(eax) & uint8_t(ecx)) == 0) {
            W32(kHashBits, R32(kHashBits) | eax);
            ecx = 0;
            edx = 0x0083B390;
            SetLow8(eax, 0x73);
            HashName(eax, ecx, edi, edx);
            W32(kSecondHash, ecx);
        }
        edx = R32(kSecondHash);
        if (R32(esi + 0x268) == edx) goto done;

        // so is one whose point is within 15 units of the player's origin in x and y
        LoadSS(c, 1, R32(0x0083EF10));  // 15
        x[0] = X86Xmm{};
        ecx = R32(ebp + 8);
        LoadPS(x[3], kZero4);
        W32(s + 0xB8, x[0].u[0]);
        eax = ecx + 0x140;
        ecx = R32(ecx + 0x23C);
        W32(s + 0xBC, x[1].u[0]);
        W32(s + 0xB4, x[1].u[0]);
        W32(s + 0xB0, x[1].u[0]);
        LoadPS(x[0], s + 0xB0);
        x[2] = x[0];
        LoadPS(x[0], eax);
        edx = R32(eax);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[2].f[i];
        LoadSS(c, 2, R32(ecx + 0xAC));
        ecx = R32(eax + 4);
        W32(s + 0xD0, edx);
        edx = R32(eax + 8);
        eax = R32(eax + 0xC);
        W32(s + 0xEC, x[1].u[0]);
        W32(s + 0xE4, x[1].u[0]);
        W32(s + 0xE0, x[1].u[0]);
        W32(s + 0xE8, x[2].u[0]);
        LoadPS(x[2], s + 0xE0);
        W32(s + 0xD4, ecx);
        W32(s + 0xD8, edx);
        W32(s + 0xDC, eax);
        LoadPS(x[1], s + 0xD0);
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] + x[2].f[i];
        LoadPS(x[2], s + 0x40);
        x[4] = x[2];
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[2].f[i];
        for (int i = 0; i < 4; i++) x[4].f[i] = x[4].f[i] - x[1].f[i];
        for (int i = 0; i < 4; i++) x[0].f[i] = sse_max(x[0].f[i], x[4].f[i]);
        for (int i = 0; i < 4; i++) x[0].u[i] = sse_cmp(x[0].f[i], x[3].f[i], 1);
        ecx = (x[0].u[0] >> 31) | (x[0].u[1] >> 31) << 1 | (x[0].u[2] >> 31) << 2 | (x[0].u[3] >> 31) << 3;
        ecx = ecx & 3;
        if (uint8_t(ecx) == 3) goto done;

        // else a trace from the eye (s+0xc0) to the point, a point's size (s+0x60, s+0x80), the player passed
        edx = R32(kZeroVec + 8);
        eax = R32(kZeroVec);
        ecx = R32(kZeroVec + 4);
        edi = R32(kZeroVec + 0xC);
        for (int i = 0; i < 5; i++) Push(c, 0);
        W32(s + 0x88, edx);
        W32(s + 0x68, edx);
        edx = R32(s + 0xAC);
        W32(s + 0x80, eax);
        W32(s + 0x60, eax);
        eax = R32(edx + 0x7C);  // his client number
        Push(c, 0x00200011);
        Push(c, eax);
        eax = s + 0x40;
        Push(c, eax);
        W32(s + 0x84, ecx);
        W32(s + 0x64, ecx);
        ecx = s + 0x80;
        Push(c, ecx);
        edx = s + 0x60;
        Push(c, edx);
        eax = s + 0x130;
        Push(c, eax);
        ebx = s + 0xC0;
        W32(s + 0x8C, edi);
        W32(s + 0x6C, edi);
        CallAt(c, kSvTrace, 0x00264AB8);
        ecx = R32(s + 0x160);  // the entity hit
        eax = ecx & 0xFFF;
        c.esp += 0x2C;
        edx = 0;
        if (int32_t(eax) < 0x540) {
            edi = R32(kEntHandles + 4 + eax * 8);
            ecx = ecx >> 12;
            if (ecx == edi) edx = R32(kEntHandles + eax * 8);
        }
        LoadSS(c, 0, R32(kOne));
        if (!(x[0].f[0] > F(s + 0x150))) goto done;  // clear
        if (edx == esi) goto done;  // stopped on the entity
        eax = R32(s + 0x14);
        LoadSS(c, 0, R32(eax));
        x[0].f[0] = x[0].f[0] + F(kPenalty);
        W32(eax, x[0].u[0]);
        edi = eax;

    next2:
        eax = R32(s + 0x10);
        ecx = R32(s + 0x1C);
        eax = eax + 1;
        W32(s + 0x10, eax);
        eax = R32(s + 0x20);
        eax = eax + 1;
        edi = edi + 8;
        W32(s + 0x20, eax);
        W32(s + 0x14, edi);
        if (int32_t(eax) >= int32_t(ecx)) break;
    }

done:
    esi = R32(s + 0x1C);
    ecx = R32(ebp + 0xC);
    Push(c, kCompareUse);
    Push(c, 8);
    Push(c, esi);
    Push(c, ecx);
    CallAt(c, kQsort, 0x00264B4D);
    ecx = R32(s + 0x10);
    c.esp += 0x10;
    edi = Pop(c);
    eax = esi;
    esi = Pop(c);
    eax = eax - ecx;
    ebx = Pop(c);
    c.esp = ebp;
    ebp = Pop(c);
}
}  // namespace

// the player and the list on the stack
DECOMP_FUNC(00264060) {
    decomp::Player_GetUseList(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_utils.cpp ----
// The server game's entity helpers: entity handles, setting an entity's origin and angles, trigger contents and the
// triggers' use and think functions, finding entities in lists, the entity's events, the client list of 0x00960074,
// traces, spawn vars, a few spawn functions, anim trees, weapon registration and the vehicles' references.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kHandleSlots = 0x0097A968;  // {entity, generation} for each of the 0x540 handle slots
}  // namespace
uint32_t G_EntHandleToEnt(uint32_t handle);
uint32_t HandleToEntRegs(uint32_t handle);
uint32_t VehicleDef(uint32_t rec);

// the client of a player entity (+0x23c) has the vehicle flag (0x100000 in +0xc0) without 0x400000, and the entity
// it rides (its handle at +0x1a0) is a vehicle (+0x248)
uint32_t RidingVehicle(uint32_t ent) {
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client) return 0;
    const uint32_t flags = at<uint32_t>(client, 0xC0);
    if (!(flags & 0x100000) || (flags & 0x400000)) return 0;
    return 1;
}

// G_ClientInVehicle: 1 when the player rides a vehicle whose def is not of type 5 and has no open seat (+0x3c 0);
// ecx and edx as the game leaves them
uint32_t G_ClientInVehicle(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (!RidingVehicle(ent)) return 0;
    if (at<uint32_t>(ent, 0x1A0) == 0) return 0;
    const uint32_t veh = HandleToEntRegs(ent + 0x1A0);
    const uint32_t rec = at<uint32_t>(veh, 0x248);
    if (!rec) return 0;
    const uint32_t def = VehicleDef(rec);
    if (at<uint16_t>(def, 0x20) == 5) return 0;
    c.ecx = at<uint32_t>(def, 0x3C);
    if (c.ecx) return 0;
    return 1;
}
}  // namespace

// the entity in ecx
DECOMP_FUNC(0024BAD0) {
    ctx.eax = decomp::G_ClientInVehicle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from g_vehicle.cpp ----
// The server game's vehicles: the vehicle slots (0x0095f694, 0x340 bytes each, g_vehicleSlotCount a word at
// 0x00986000), the vehicle defs (0x00950a28, their count a word at 0x0095e228), the physics vehicles' frame, the
// vehicle turrets and the use callback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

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
}  // namespace

// Player_GetViewOrigin: a player's eye position into out (edi): the origin (+0x140) raised by the client's view
// height (+0xac), moved by the lean (0x002d9cc0: the client's lean +0x4c in xmm1, its yaw +0xa0, 16 and 20 on the
// stack, the point at esi), then the client's view offset (+0x5c8). eax, ecx, edx end as the client
void Player_GetViewOrigin(uint32_t ent, uint32_t out) {
    X86Context& c = *t_ctx;
    at<uint32_t>(out, 0) = at<uint32_t>(ent, 0x140);
    at<uint32_t>(out, 4) = at<uint32_t>(ent, 0x144);
    at<uint32_t>(out, 8) = at<uint32_t>(ent, 0x148);
    uint32_t client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 8) = at<float>(client, 0xAC) + at<float>(out, 8);
    // the point in the game's locals (below its sub esp, 0x0c), the call made at its esp (ebx and esi pushed)
    const uint32_t e = c.esp;
    const uint32_t v = e - 0xC;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(v, i) = at<uint32_t>(out, i);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(out, 8);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].u[0] = at<uint32_t>(client, 0x4C);
    at<uint32_t>(e - 0x10, 0) = c.ebx;
    at<uint32_t>(e - 0x14, 0) = c.esi;
    c.esp = e - 0x14;
    CallReg(&X86Context::esi, v, 0x002D9CC0, {at<uint32_t>(client, 0xA0), 0x41800000, 0x41A00000});
    c.esp = e;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = at<uint32_t>(v, i);
    client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 0) = at<float>(client, 0x5C8) + at<float>(out, 0);
    client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 4) = at<float>(client, 0x5CC) + at<float>(out, 4);
    client = at<uint32_t>(ent, 0x23C);
    const float z = at<float>(client, 0x5D0) + at<float>(out, 8);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = z;
    at<float>(out, 8) = z;
    c.eax = c.ecx = c.edx = client;
}

// Player_GetViewOriginAndAxis: a player's view (out: the axis from the client's view angles +0x5c0, +0x5c4 and
// +0xa4 through AnglesToAxis 0x002a2af0, then the eye position from Player_GetViewOrigin at +0x24); the game's
// aligned frame keeps the angles where the eye position then goes. xmm0 the position's z, eax, ecx, edx the client
void Player_GetViewOriginAndAxis(uint32_t ent, uint32_t out) {
    X86Context& c = *t_ctx;
    AlignedFrame frame(0x14);
    const uint32_t a = frame.base();
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    at<uint32_t>(a - 0x8, 0) = at<uint32_t>(client, 0xA4);
    at<uint32_t>(a - 0x10, 0) = at<uint32_t>(client, 0x5C0);
    at<uint32_t>(a - 0xC, 0) = at<uint32_t>(client, 0x5C4);
    at<uint32_t>(a - 0x18, 0) = c.ebx;
    at<uint32_t>(a - 0x1C, 0) = c.esi;
    at<uint32_t>(a - 0x20, 0) = c.edi;
    c.esp = a - 0x20;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(client, 0x5C4);
    CallRegs(0x002A2AF0, {{&X86Context::eax, client}, {&X86Context::esi, out + 0x18}, {&X86Context::edi, out + 0xC},
                          {&X86Context::ecx, a - 0x10}}, {a - 0x10, out});
    CallRegs(0x00259090, {{&X86Context::esi, out + 0x18}, {&X86Context::edi, a - 0x10}}, {ent});
    at<uint32_t>(out, 0x24) = at<uint32_t>(a - 0x10, 0);
    at<uint32_t>(out, 0x28) = at<uint32_t>(a - 0xC, 0);
    at<uint32_t>(out, 0x2C) = at<uint32_t>(a - 0x8, 0);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(a - 0x8, 0);
    c.eax = c.ecx = c.edx = at<uint32_t>(ent, 0x23C);
}
}  // namespace

// the entity on the stack, out in edi
DECOMP_FUNC(00259090) {
    decomp::Player_GetViewOrigin(decomp::Arg(ctx, 0), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack
DECOMP_FUNC(0025B780) {
    decomp::Player_GetViewOriginAndAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// Player_SetVehicleHudConfigstrings (0024FEF0): the player's (eax) vehicle HUD config strings: 13 the vehicle's name
// (or "none"), 14 its health fraction (at most 1), 15 its weapon's name; "none" when the player has no vehicle with
// a driver (in: EAX)
static void Player_SetVehicleHudConfigstrings(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0024FEF0 push ecx
    c.ecx = R32(c.eax + 0x23Cu);  // 0024FEF1 mov ecx, [eax+0x23C]
    Push(c, c.esi);  // 0024FEF7 push esi
    c.esi = R32(c.ecx + 0x5F4u);  // 0024FEF8 mov esi, [ecx+0x5F4]
    if (c.esi == 0) goto loc_0024FFEB;  // 0024FF00 jz 0x0024FFEB
    c.eax = R32(c.esi + 0x240u);  // 0024FF06 mov eax, [esi+0x240]
    if (c.eax == 0) goto loc_0024FFEB;  // 0024FF0E jz 0x0024FFEB
    c.ecx = R32(c.eax + 0x2D0u);  // 0024FF14 mov ecx, [eax+0x2D0]
    if (c.ecx == 0) goto loc_0024FFEB;  // 0024FF1C jz 0x0024FFEB
    c.ecx = R32(c.eax + 0xECu);  // 0024FF22 mov ecx, [eax+0xEC]
    if (c.ecx == 0) goto loc_0024FFEB;  // 0024FF2A jz 0x0024FFEB
    c.ecx = c.ecx + 0x6u;  // 0024FF30 add ecx, 0x06
    if (c.ecx == 0) goto loc_0024FFEB;  // 0024FF33 jz 0x0024FFEB
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_0024FFEB;  // 0024FF3C jz 0x0024FFEB
    c.eax = R32(c.eax + 0xECu);  // 0024FF42 mov eax, [eax+0xEC]
    if (c.eax != 0) {  // 0024FF4A jz 0x0024FF51
        c.eax = c.eax + 0x6u;  // 0024FF4C add eax, 0x06
        goto loc_0024FF53;  // 0024FF4F jmp 0x0024FF53
    }
    c.eax = 0u;  // 0024FF51 xor eax, eax
loc_0024FF53:
    Push(c, c.eax);  // 0024FF53 push eax
    Push(c, 0x82DDD4u);  // 0024FF54 push 0x82DDD4
    CallAt(c, 0x002A93D0, 0x0024FF5E);  // 0024FF59 call 0x002A93D0
    Push(c, c.eax);  // 0024FF5E push eax
    Push(c, 0xDu);  // 0024FF5F push 0x0D
    CallAt(c, 0x002BFD80, 0x0024FF66);  // 0024FF61 call 0x002BFD80
    c.xmm[1].f[0] = float(int32_t(R32(c.esi + 0x354u)));  // 0024FF66 cvtsi2ss xmm1, [esi+0x354]
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x350u)));  // 0024FF6E cvtsi2ss xmm0, [esi+0x350]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0024FF76 divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 0024FF7A movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x10u;  // 0024FF82 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0024FF88 movss [esp+0x04], xmm0
    if (fa > fb) {  // 0024FF8E jbe 0x0024FF96
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0024FF90 movss [esp+0x04], xmm1
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024FF96 fld [esp+0x04]
    c.esp = c.esp - 0x8u;  // 0024FF9A sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FF9D fstp [esp]
    Push(c, 0x8325B4u);  // 0024FFA0 push 0x8325B4
    CallAt(c, 0x002A93D0, 0x0024FFAA);  // 0024FFA5 call 0x002A93D0
    Push(c, c.eax);  // 0024FFAA push eax
    Push(c, 0xEu);  // 0024FFAB push 0x0E
    CallAt(c, 0x002BFD80, 0x0024FFB2);  // 0024FFAD call 0x002BFD80
    c.edx = R32(c.esi + 0x240u);  // 0024FFB2 mov edx, [esi+0x240]
    c.esi = R32(c.edx + 0xF0u);  // 0024FFB8 mov esi, [edx+0xF0]
    CallAt(c, 0x002ACB00, 0x0024FFC3);  // 0024FFBE call 0x002ACB00
    c.ecx = R32(0x95F4D8u);  // 0024FFC3 mov ecx, [0x0095F4D8]
    c.eax = (c.eax & 0xFF);  // 0024FFC9 movzx eax, al
    c.eax = R32(c.ecx + c.eax * 4);  // 0024FFCC mov eax, [ecx+eax*4]
    c.edx = R32(c.eax + 0x10u);  // 0024FFCF mov edx, [eax+0x10]
    Push(c, c.edx);  // 0024FFD2 push edx
    Push(c, 0x82DDD4u);  // 0024FFD3 push 0x82DDD4
    CallAt(c, 0x002A93D0, 0x0024FFDD);  // 0024FFD8 call 0x002A93D0
    Push(c, c.eax);  // 0024FFDD push eax
    Push(c, 0xFu);  // 0024FFDE push 0x0F
    CallAt(c, 0x002BFD80, 0x0024FFE5);  // 0024FFE0 call 0x002BFD80
    c.esp = c.esp + 0x24u;  // 0024FFE5 add esp, 0x24
    c.esi = Pop(c);  // 0024FFE8 pop esi
    c.ecx = Pop(c);  // 0024FFE9 pop ecx
    return Ret(c);  // 0024FFEA ret
loc_0024FFEB:
    Push(c, 0x832430u);  // 0024FFEB push 0x832430
    Push(c, 0x82DDD4u);  // 0024FFF0 push 0x82DDD4
    CallAt(c, 0x002A93D0, 0x0024FFFA);  // 0024FFF5 call 0x002A93D0
    Push(c, c.eax);  // 0024FFFA push eax
    Push(c, 0xDu);  // 0024FFFB push 0x0D
    CallAt(c, 0x002BFD80, 0x00250002);  // 0024FFFD call 0x002BFD80
    c.esp = c.esp + 0x10u;  // 00250002 add esp, 0x10
    c.esi = Pop(c);  // 00250005 pop esi
    c.ecx = Pop(c);  // 00250006 pop ecx
    return Ret(c);  // 00250007 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024FEF0) { decomp::exact::Player_SetVehicleHudConfigstrings(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// Player_PushAwayFromEntity (0024D3C0): a player (edi) touching an entity (edx) with contents bits 0xC000, not in a
// blocking move state (+0xC0 bits 0x6000) and not riding (+0x3CC): within 30 units (squared 900) and 1 s of +0x620
// (or past 0.5 s of +0x624), its velocity (+0x10, +0x14 of the client) set to push it away by (30 - the distance)
// times 0x8DDAA0; 1 when pushed (in: EDX, EDI)
static void Player_PushAwayFromEntity(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.edx + 0x134u);  // 0024D3C0 mov eax, [edx+0x134]
    c.esp = c.esp - 0xCu;  // 0024D3C6 sub esp, 0x0C
    if ((((c.eax >> 8) & 0xFF) & 0xC0u) == 0) goto loc_0024D4BB;  // 0024D3CC jz 0x0024D4BB
    c.eax = R32(c.edi + 0x23Cu);  // 0024D3D2 mov eax, [edi+0x23C]
    c.ecx = R32(c.eax + 0xC0u);  // 0024D3D8 mov ecx, [eax+0xC0]
    if ((((c.ecx >> 8) & 0xFF) & 0x60u) != 0) goto loc_0024D4BB;  // 0024D3E1 jnz 0x0024D4BB
    c.ecx = R32(c.edi + 0x3CCu);  // 0024D3E7 mov ecx, [edi+0x3CC]
    if (c.ecx != 0) goto loc_0024D4BB;  // 0024D3EF jnz 0x0024D4BB
    c.ecx = R32(0x98540Cu);  // 0024D3F5 mov ecx, [0x0098540C]
    Push(c, c.esi);  // 0024D3FB push esi
    c.esi = R32(c.eax + 0x624u);  // 0024D3FC mov esi, [eax+0x624]
    c.esi = c.esi + 0x1F4u;  // 0024D402 add esi, 0x1F4
    if (int32_t(c.ecx) < int32_t(c.esi)) {  // 0024D40A jnl 0x0024D41F
        c.eax = R32(c.eax + 0x620u);  // 0024D40C mov eax, [eax+0x620]
        c.eax = c.eax + 0x3E8u;  // 0024D412 add eax, 0x3E8
        if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_0024D4B1;  // 0024D419 jnl 0x0024D4B1
    }
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 0024D41F movss xmm0, dword ptr [edi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x140u);  // 0024D427 subss xmm0, [edx+0x140]
    LoadSS(c, 1, R32(c.edi + 0x144u));  // 0024D42F movss xmm1, dword ptr [edi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x144u);  // 0024D437 subss xmm1, [edx+0x144]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0024D43F movss [esp+0x0C], xmm1
    c.xmm[2] = c.xmm[0];  // 0024D445 movaps xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];  // 0024D448 mulss xmm1, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0024D44C mulss xmm2, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0024D450 addss xmm1, xmm2
    fa = c.xmm[1].f[0]; fb = F(0x83EE3Cu);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0024D45B movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0024D461 movss [esp+0x04], xmm1
    if (fa >= fb) {  // 0024D467 jb 0x0024D470
        c.eax = 0u;  // 0024D469 xor eax, eax
        c.esi = Pop(c);  // 0024D46B pop esi
        c.esp = c.esp + 0xCu;  // 0024D46C add esp, 0x0C
        return Ret(c);  // 0024D46F ret
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024D470 fld [esp+0x04]
    c.esi = c.esp + 0x8u;  // 0024D474 lea esi, [esp+0x08]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0024D478 fsqrt
    { uint32_t ea = (uint32_t)(0x83EE38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0024D47A fsubr [0x0083EE38]
    { uint32_t ea = (uint32_t)(0x8DDAA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024D480 fmul [0x008DDAA0]
    FstpF(c, c.esp + 0x4u);  // 0024D486 fstp [esp+0x04]
    CallAt(c, 0x00297700, 0x0024D48F);  // 0024D48A call 0x00297700
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024D48F fld [esp+0x04]
    c.ecx = R32(c.edi + 0x23Cu);  // 0024D493 mov ecx, [edi+0x23C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024D499 fmul [esp+0x08]
    FstpF(c, c.ecx + 0x10u);  // 0024D49D fstp [ecx+0x10]
    c.edx = R32(c.edi + 0x23Cu);  // 0024D4A0 mov edx, [edi+0x23C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0024D4A6 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0024D4AA fmul [esp+0x0C]
    FstpF(c, c.edx + 0x14u);  // 0024D4AE fstp [edx+0x14]
loc_0024D4B1:
    c.eax = 0x1u;  // 0024D4B1 mov eax, 0x01
    c.esi = Pop(c);  // 0024D4B6 pop esi
    c.esp = c.esp + 0xCu;  // 0024D4B7 add esp, 0x0C
    return Ret(c);  // 0024D4BA ret
loc_0024D4BB:
    c.eax = 0u;  // 0024D4BB xor eax, eax
    c.esp = c.esp + 0xCu;  // 0024D4BD add esp, 0x0C
    return Ret(c);  // 0024D4C0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024D3C0) { decomp::exact::Player_PushAwayFromEntity(ctx); }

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
}  // namespace

// Player_GetNameByNumber (002FB970): out string and a client number: the name (+0x578) of the client with that number (+0x4) in the client list ([0x95f4d8], [0x95f4d4]), following +0x718 to one with a name; else "" and a message
void Player_GetNameByNumber(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FB970 mov ecx, [0x0095F4D4]
    c.edx = R32(0x95F4D8u);  // 002FB976 mov edx, [0x0095F4D8]
    Push(c, c.ebx);  // 002FB97C push ebx
    Push(c, c.esi);  // 002FB97D push esi
    c.eax = 0u;  // 002FB97E xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FB982 push edi
    c.edi = R32(c.esp + 0x14u);  // 002FB983 mov edi, [esp+0x14]
    if (int32_t(ua) < 0) goto loc_002FB99D;  // 002FB987 jl 0x002FB99D
    c.esp = c.esp;  // 002FB989 lea esp, [esp]
loc_002FB990:
    c.esi = R32(c.edx + c.eax * 4);  // 002FB990 mov esi, [edx+eax*4]
    if (c.edi == R32(c.esi + 0x4u)) goto loc_002FB99F;  // 002FB996 jz 0x002FB99F
    c.eax = c.eax + 1u;  // 002FB998 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FB990;  // 002FB99B jle 0x002FB990
loc_002FB99D:
    SetLow8(c.eax, 0u);  // 002FB99D xor al, al
loc_002FB99F:
    c.esi = (c.eax & 0xFF);  // 002FB99F movzx esi, al
    if (c.esi == 0) {  // 002FB9A4 jnz 0x002FB9BE
        if (c.edi == 0xFEFEFEFEu) goto loc_002FB9EA;  // 002FB9AC jz 0x002FB9EA
        if (c.edi == R32(0x97A86Cu)) goto loc_002FB9EA;  // 002FB9B4 jz 0x002FB9EA
        Push(c, c.edi);  // 002FB9B6 push edi
        Push(c, 0x832524u);  // 002FB9B7 push 0x832524
        goto loc_002FB9E2;  // 002FB9BC jmp 0x002FB9E2
    }
    c.eax = c.esi;  // 002FB9BE mov eax, esi
loc_002FB9C0:
    c.ecx = R32(c.edx + c.eax * 4);  // 002FB9C0 mov ecx, [edx+eax*4]
    c.ebx = R32(c.ecx + 0x578u);  // 002FB9C3 mov ebx, [ecx+0x578]
    if (uint32_t(R8(c.ebx)) != 0x0u) goto loc_002FBA00;  // 002FB9CC jnz 0x002FBA00
    c.eax = R32(c.ecx + 0x718u);  // 002FB9CE mov eax, [ecx+0x718]
    if (c.eax != 0) {  // 002FB9D6 jz 0x002FB9DC
        if (c.eax != c.esi) goto loc_002FB9C0;  // 002FB9DA jnz 0x002FB9C0
    }
    Push(c, c.edi);  // 002FB9DC push edi
    Push(c, 0x8324D8u);  // 002FB9DD push 0x8324D8
loc_002FB9E2:
    CallAt(c, 0x002A93D0, 0x002FB9E7);  // 002FB9E2 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FB9E7 add esp, 0x08
loc_002FB9EA:
    c.esi = R32(c.esp + 0x10u);  // 002FB9EA mov esi, [esp+0x10]
    Push(c, 0x82DFEBu);  // 002FB9EE push 0x82DFEB
    c.ecx = c.esi;  // 002FB9F3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FB9FA);  // 002FB9F5 call 0x0011EB50
    c.edi = Pop(c);  // 002FB9FA pop edi
    c.eax = c.esi;  // 002FB9FB mov eax, esi
    c.esi = Pop(c);  // 002FB9FD pop esi
    c.ebx = Pop(c);  // 002FB9FE pop ebx
    return Ret(c);  // 002FB9FF ret
loc_002FBA00:
    c.eax = R32(c.edx + c.eax * 4);  // 002FBA00 mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x578u);  // 002FBA03 mov ecx, [eax+0x578]
    c.esi = R32(c.esp + 0x10u);  // 002FBA09 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 002FBA0D push ecx
    c.ecx = c.esi;  // 002FBA0E mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBA15);  // 002FBA10 call 0x0011EB50
    c.edi = Pop(c);  // 002FBA15 pop edi
    c.eax = c.esi;  // 002FBA16 mov eax, esi
    c.esi = Pop(c);  // 002FBA18 pop esi
    c.ebx = Pop(c);  // 002FBA19 pop ebx
    return Ret(c);  // 002FBA1A ret
}

// Player_GetNameByNumber2 (002FBA20): the same as Player_GetNameByNumber (a second copy of it in the script interface)
void Player_GetNameByNumber2(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FBA20 mov ecx, [0x0095F4D4]
    c.edx = R32(0x95F4D8u);  // 002FBA26 mov edx, [0x0095F4D8]
    Push(c, c.ebx);  // 002FBA2C push ebx
    Push(c, c.esi);  // 002FBA2D push esi
    c.eax = 0u;  // 002FBA2E xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FBA32 push edi
    c.edi = R32(c.esp + 0x14u);  // 002FBA33 mov edi, [esp+0x14]
    if (int32_t(ua) < 0) goto loc_002FBA4D;  // 002FBA37 jl 0x002FBA4D
    c.esp = c.esp;  // 002FBA39 lea esp, [esp]
loc_002FBA40:
    c.esi = R32(c.edx + c.eax * 4);  // 002FBA40 mov esi, [edx+eax*4]
    if (c.edi == R32(c.esi + 0x4u)) goto loc_002FBA4F;  // 002FBA46 jz 0x002FBA4F
    c.eax = c.eax + 1u;  // 002FBA48 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FBA40;  // 002FBA4B jle 0x002FBA40
loc_002FBA4D:
    SetLow8(c.eax, 0u);  // 002FBA4D xor al, al
loc_002FBA4F:
    c.esi = (c.eax & 0xFF);  // 002FBA4F movzx esi, al
    if (c.esi == 0) {  // 002FBA54 jnz 0x002FBA6E
        if (c.edi == 0xFEFEFEFEu) goto loc_002FBA9A;  // 002FBA5C jz 0x002FBA9A
        if (c.edi == R32(0x97A86Cu)) goto loc_002FBA9A;  // 002FBA64 jz 0x002FBA9A
        Push(c, c.edi);  // 002FBA66 push edi
        Push(c, 0x832524u);  // 002FBA67 push 0x832524
        goto loc_002FBA92;  // 002FBA6C jmp 0x002FBA92
    }
    c.eax = c.esi;  // 002FBA6E mov eax, esi
loc_002FBA70:
    c.ecx = R32(c.edx + c.eax * 4);  // 002FBA70 mov ecx, [edx+eax*4]
    c.ebx = R32(c.ecx + 0x578u);  // 002FBA73 mov ebx, [ecx+0x578]
    if (uint32_t(R8(c.ebx)) != 0x0u) goto loc_002FBAB0;  // 002FBA7C jnz 0x002FBAB0
    c.eax = R32(c.ecx + 0x718u);  // 002FBA7E mov eax, [ecx+0x718]
    if (c.eax != 0) {  // 002FBA86 jz 0x002FBA8C
        if (c.eax != c.esi) goto loc_002FBA70;  // 002FBA8A jnz 0x002FBA70
    }
    Push(c, c.edi);  // 002FBA8C push edi
    Push(c, 0x8324D8u);  // 002FBA8D push 0x8324D8
loc_002FBA92:
    CallAt(c, 0x002A93D0, 0x002FBA97);  // 002FBA92 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FBA97 add esp, 0x08
loc_002FBA9A:
    c.esi = R32(c.esp + 0x10u);  // 002FBA9A mov esi, [esp+0x10]
    Push(c, 0x82DFEBu);  // 002FBA9E push 0x82DFEB
    c.ecx = c.esi;  // 002FBAA3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBAAA);  // 002FBAA5 call 0x0011EB50
    c.edi = Pop(c);  // 002FBAAA pop edi
    c.eax = c.esi;  // 002FBAAB mov eax, esi
    c.esi = Pop(c);  // 002FBAAD pop esi
    c.ebx = Pop(c);  // 002FBAAE pop ebx
    return Ret(c);  // 002FBAAF ret
loc_002FBAB0:
    c.eax = R32(c.edx + c.eax * 4);  // 002FBAB0 mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x578u);  // 002FBAB3 mov ecx, [eax+0x578]
    c.esi = R32(c.esp + 0x10u);  // 002FBAB9 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 002FBABD push ecx
    c.ecx = c.esi;  // 002FBABE mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBAC5);  // 002FBAC0 call 0x0011EB50
    c.edi = Pop(c);  // 002FBAC5 pop edi
    c.eax = c.esi;  // 002FBAC6 mov eax, esi
    c.esi = Pop(c);  // 002FBAC8 pop esi
    c.ebx = Pop(c);  // 002FBAC9 pop ebx
    return Ret(c);  // 002FBACA ret
}

// Player_IsField60Set (002FCA90): an entity handle: 1 when its client (+0x23c) has +0x60 set, else 0
void Player_IsField60Set(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCA90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCA94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCA96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCAC5;  // 002FCAA0 jnl 0x002FCAC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCAA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCAA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCAC5;  // 002FCAAE jnz 0x002FCAC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCAB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCAC5;  // 002FCAB9 jz 0x002FCAC5
    c.eax = R32(c.eax + 0x23Cu);  // 002FCABB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002FCAC8;  // 002FCAC3 jnz 0x002FCAC8
loc_002FCAC5:
    c.eax = 0u;  // 002FCAC5 xor eax, eax
    return Ret(c);  // 002FCAC7 ret
loc_002FCAC8:
    c.eax = R32(c.eax + 0x60u);  // 002FCAC8 mov eax, [eax+0x60]
    c.ecx = 0u;  // 002FCACB xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 002FCACF setnz cl
    c.eax = c.ecx;  // 002FCAD2 mov eax, ecx
    return Ret(c);  // 002FCAD4 ret
}

// Player_Call24EBF0 (002FCAE0): an entity handle and a value: for a player entity (client +0x23c), 0x24ebf0 with the value (jumped to)
void Player_Call24EBF0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCAE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCAE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCAE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCB1E;  // 002FCAF0 jnl 0x002FCB1E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCAF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCAF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCB1E;  // 002FCAFE jnz 0x002FCB1E
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002FCB00 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_002FCB1E;  // 002FCB09 jz 0x002FCB1E
    c.eax = R32(c.edx + 0x23Cu);  // 002FCB0B mov eax, [edx+0x23C]
    if (c.eax == 0) goto loc_002FCB1E;  // 002FCB13 jz 0x002FCB1E
    c.eax = R32(c.esp + 0x8u);  // 002FCB15 mov eax, [esp+0x08]
    return Jump(c, 0x0024EBF0);  // 002FCB19 jmp 0x0024EBF0
loc_002FCB1E:
    return Ret(c);  // 002FCB1E ret
}

// Player_Teleport (002FCB20): an entity handle, an origin and angles: TeleportPlayer for a player entity (jumped to)
void Player_Teleport(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCB20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCB24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCB26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCB5E;  // 002FCB30 jnl 0x002FCB5E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCB32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCB39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCB5E;  // 002FCB3E jnz 0x002FCB5E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCB40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCB5E;  // 002FCB49 jz 0x002FCB5E
    c.ecx = R32(c.eax + 0x23Cu);  // 002FCB4B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002FCB5E;  // 002FCB53 jz 0x002FCB5E
    c.ecx = R32(c.esp + 0x8u);  // 002FCB55 mov ecx, [esp+0x08]
    return Jump(c, 0x0024EEC0);  // 002FCB59 jmp 0x0024EEC0
loc_002FCB5E:
    return Ret(c);  // 002FCB5E ret
}

// Player_GiveMaxAmmo (002FCB60): an entity handle and a weapon name: for a player who has the weapon, ammo added (Add_Ammo) up to the ammo type's maximum (0x929818)
void Player_GiveMaxAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCB60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCB64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCB66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCC14;  // 002FCB70 jnl 0x002FCC14
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCB76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCB7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCC14;  // 002FCB82 jnz 0x002FCC14
    Push(c, c.ebx);  // 002FCB88 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002FCB89 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002FCC13;  // 002FCB92 jz 0x002FCC13
    Push(c, c.edi);  // 002FCB94 push edi
    c.edi = R32(c.ebx + 0x23Cu);  // 002FCB95 mov edi, [ebx+0x23C]
    if (c.edi == 0) goto loc_002FCC12;  // 002FCB9D jz 0x002FCC12
    c.eax = R32(c.esp + 0x10u);  // 002FCB9F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FCBA3 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCBA7 push esi
    if (ua == 0) goto loc_002FCBC4;  // 002FCBA8 jz 0x002FCBC4
    c.edx = c.eax + 0x6u;  // 002FCBAA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCBC4;  // 002FCBAF jz 0x002FCBC4
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCBC4;  // 002FCBB4 jz 0x002FCBC4
    CallAt(c, 0x00292FE0, 0x002FCBBB);  // 002FCBB6 call 0x00292FE0
    c.esi = c.eax;  // 002FCBBB mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCBC2);  // 002FCBBD call 0x002ACB00
    goto loc_002FCBC6;  // 002FCBC2 jmp 0x002FCBC6
loc_002FCBC4:
    SetLow8(c.eax, 0u);  // 002FCBC4 xor al, al
loc_002FCBC6:
    c.edx = (c.eax & 0xFF);  // 002FCBC6 movzx edx, al
    c.ecx = c.edx;  // 002FCBC9 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002FCBCB and ecx, 0x1F
    c.eax = 0x1u;  // 002FCBCE mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002FCBD3 shl eax, cl
    c.ecx = c.edx;  // 002FCBD5 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCBD7 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) goto loc_002FCC11;  // 002FCBE1 jz 0x002FCC11
    c.eax = R32(0x95F4D8u);  // 002FCBE3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002FCBE8 mov eax, [eax+edx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCBEB mov ecx, [eax+0x598]
    c.eax = R32(c.ecx * 4 + 0x929818u);  // 002FCBF1 mov eax, [ecx*4+0x929818]
    c.eax = c.eax - R32(c.edi + c.ecx * 4 + 0x110u);  // 002FCBF8 sub eax, [edi+ecx*4+0x110]
    if (int32_t(c.eax) <= 0) goto loc_002FCC11;  // 002FCC01 jle 0x002FCC11
    Push(c, 0x0u);  // 002FCC03 push 0x00
    Push(c, c.eax);  // 002FCC05 push eax
    Push(c, c.edx);  // 002FCC06 push edx
    c.eax = c.ebx;  // 002FCC07 mov eax, ebx
    CallAt(c, 0x0024E7A0, 0x002FCC0E);  // 002FCC09 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCC0E add esp, 0x0C
loc_002FCC11:
    c.esi = Pop(c);  // 002FCC11 pop esi
loc_002FCC12:
    c.edi = Pop(c);  // 002FCC12 pop edi
loc_002FCC13:
    c.ebx = Pop(c);  // 002FCC13 pop ebx
loc_002FCC14:
    return Ret(c);  // 002FCC14 ret
}

// Player_GiveClipAmmo (002FCC20): an entity handle and a weapon name: for a player who has the weapon, ammo added (Add_Ammo) up to the weapon's clip size (+0x590)
void Player_GiveClipAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCC20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCC24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCC26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCCD3;  // 002FCC30 jnl 0x002FCCD3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCC36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCC3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCCD3;  // 002FCC42 jnz 0x002FCCD3
    Push(c, c.ebx);  // 002FCC48 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002FCC49 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002FCCD2;  // 002FCC52 jz 0x002FCCD2
    Push(c, c.edi);  // 002FCC54 push edi
    c.edi = R32(c.ebx + 0x23Cu);  // 002FCC55 mov edi, [ebx+0x23C]
    if (c.edi == 0) goto loc_002FCCD1;  // 002FCC5D jz 0x002FCCD1
    c.eax = R32(c.esp + 0x10u);  // 002FCC5F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FCC63 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCC67 push esi
    if (ua == 0) goto loc_002FCC84;  // 002FCC68 jz 0x002FCC84
    c.edx = c.eax + 0x6u;  // 002FCC6A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCC84;  // 002FCC6F jz 0x002FCC84
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCC84;  // 002FCC74 jz 0x002FCC84
    CallAt(c, 0x00292FE0, 0x002FCC7B);  // 002FCC76 call 0x00292FE0
    c.esi = c.eax;  // 002FCC7B mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCC82);  // 002FCC7D call 0x002ACB00
    goto loc_002FCC86;  // 002FCC82 jmp 0x002FCC86
loc_002FCC84:
    SetLow8(c.eax, 0u);  // 002FCC84 xor al, al
loc_002FCC86:
    c.edx = (c.eax & 0xFF);  // 002FCC86 movzx edx, al
    c.ecx = c.edx;  // 002FCC89 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002FCC8B and ecx, 0x1F
    c.eax = 0x1u;  // 002FCC8E mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002FCC93 shl eax, cl
    c.ecx = c.edx;  // 002FCC95 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCC97 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) goto loc_002FCCD0;  // 002FCCA1 jz 0x002FCCD0
    c.eax = R32(0x95F4D8u);  // 002FCCA3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002FCCA8 mov eax, [eax+edx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCCAB mov ecx, [eax+0x598]
    c.eax = R32(c.eax + 0x590u);  // 002FCCB1 mov eax, [eax+0x590]
    c.eax = c.eax - R32(c.edi + c.ecx * 4 + 0x110u);  // 002FCCB7 sub eax, [edi+ecx*4+0x110]
    if (int32_t(c.eax) <= 0) goto loc_002FCCD0;  // 002FCCC0 jle 0x002FCCD0
    Push(c, 0x0u);  // 002FCCC2 push 0x00
    Push(c, c.eax);  // 002FCCC4 push eax
    Push(c, c.edx);  // 002FCCC5 push edx
    c.eax = c.ebx;  // 002FCCC6 mov eax, ebx
    CallAt(c, 0x0024E7A0, 0x002FCCCD);  // 002FCCC8 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCCCD add esp, 0x0C
loc_002FCCD0:
    c.esi = Pop(c);  // 002FCCD0 pop esi
loc_002FCCD1:
    c.edi = Pop(c);  // 002FCCD1 pop edi
loc_002FCCD2:
    c.ebx = Pop(c);  // 002FCCD2 pop ebx
loc_002FCCD3:
    return Ret(c);  // 002FCCD3 ret
}
}  // namespace
DECOMP_FUNC(002FB970) { decomp::Player_GetNameByNumber(ctx); }
DECOMP_FUNC(002FBA20) { decomp::Player_GetNameByNumber2(ctx); }
DECOMP_FUNC(002FCA90) { decomp::Player_IsField60Set(ctx); }
DECOMP_FUNC(002FCAE0) { decomp::Player_Call24EBF0(ctx); }
DECOMP_FUNC(002FCB20) { decomp::Player_Teleport(ctx); }
DECOMP_FUNC(002FCB60) { decomp::Player_GiveMaxAmmo(ctx); }
DECOMP_FUNC(002FCC20) { decomp::Player_GiveClipAmmo(ctx); }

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

// Pickup_Health (00268770): gives health from a health pickup and prints the pickup message
void Pickup_Health(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00268770 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x3B0u);  // 00268774 mov eax, [edx+0x3B0]
    Push(c, c.ebx);  // 0026877A push ebx
    Push(c, c.ebp);  // 0026877B push ebp
    Push(c, c.esi);  // 0026877C push esi
    c.esi = R32(c.eax + 0x20u);  // 0026877D mov esi, [eax+0x20]
    if (c.esi == 0x5u) goto loc_0026879A;  // 00268783 jz 0x0026879A
    if (c.esi == 0x64u) goto loc_0026879A;  // 00268788 jz 0x0026879A
    c.ebp = R32(c.edi + 0x23Cu);  // 0026878A mov ebp, [edi+0x23C]
    c.eax = R32(c.ebp + 0x108u);  // 00268790 mov eax, [ebp+0x108]
    c.ecx = c.eax;  // 00268796 mov ecx, eax
    goto loc_002687A9;  // 00268798 jmp 0x002687A9
loc_0026879A:
    c.ebp = R32(c.edi + 0x23Cu);  // 0026879A mov ebp, [edi+0x23C]
    c.eax = R32(c.ebp + 0x108u);  // 002687A0 mov eax, [ebp+0x108]
    c.ecx = c.eax + c.eax * 1;  // 002687A6 lea ecx, [eax+eax*1]
loc_002687A9:
    c.edx = R32(c.edx + 0x370u);  // 002687A9 mov edx, [edx+0x370]
    if (c.edx != 0) c.esi = c.edx;  // 002687AF test edx, edx; 002687B1 cmovnz esi, edx
    c.edx = R32(c.edi + 0x350u);  // 002687B4 mov edx, [edi+0x350]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002687BA cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 002687BE cvtsi2ss xmm1, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002687C2 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1ECu);  // 002687C6 mulss xmm0, [0x0083F1EC]
    c.eax = c.edx;  // 002687CE mov eax, edx
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002687D0 cvttss2si ebx, xmm0
    c.eax = c.eax - c.ebx;  // 002687D4 sub eax, ebx
    ua = c.eax; ub = c.ecx;
    W32(c.edi + 0x350u, c.eax);  // 002687D8 mov [edi+0x350], eax
    if (int32_t(ua) > int32_t(ub)) goto loc_0026884C;  // 002687DE jnle 0x0026884C
    c.ecx = R32(c.ebp + 0x108u);  // 002687E0 mov ecx, [ebp+0x108]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x64u));  // 002687E6 imul eax, eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002687E9 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002687ED cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002687F1 divss xmm1, xmm0
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002687F5 cvttss2si ebx, xmm1
    if (int32_t(c.ebx) < int32_t(0x1u)) {  // 002687FC jnl 0x00268805
        c.ebx = 0x1u;  // 002687FE mov ebx, 0x01
        goto loc_0026880F;  // 00268803 jmp 0x0026880F
    }
    if (int32_t(c.ebx) <= int32_t(0x64u)) goto loc_0026880F;  // 00268808 jle 0x0026880F
    c.ebx = 0x64u;  // 0026880A mov ebx, 0x64
loc_0026880F:
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x64u));  // 0026880F imul edx, edx, 0x64
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00268812 cvtsi2ss xmm1, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00268816 divss xmm1, xmm0
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0026881A cvttss2si eax, xmm1
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00268821 jnl 0x00268828
        c.eax = 0x1u;  // 00268823 mov eax, 0x01
    }
    c.eax = c.eax + c.esi;  // 00268828 add eax, esi
    if (int32_t(c.eax) > int32_t(0x64u)) {  // 0026882D jle 0x00268834
        c.eax = 0x64u;  // 0026882F mov eax, 0x64
    }
    if (c.ebx == c.eax) goto loc_00268852;  // 00268836 jz 0x00268852
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 00268838 imul ecx, eax
    c.eax = 0x51EB851Fu;  // 0026883B mov eax, 0x51EB851F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00268840 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00268842 sar edx, 0x05
    c.ecx = c.edx;  // 00268845 mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 00268847 shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 0026884A add ecx, edx
loc_0026884C:
    W32(c.edi + 0x350u, c.ecx);  // 0026884C mov [edi+0x350], ecx
loc_00268852:
    c.edx = R32(c.edi + 0x350u);  // 00268852 mov edx, [edi+0x350]
    Push(c, c.esi);  // 00268858 push esi
    W32(c.ebp + 0x100u, c.edx);  // 00268859 mov [ebp+0x100], edx
    c.ebx = R32(c.edi + 0x224u);  // 0026885F mov ebx, [edi+0x224]
    Push(c, 0x83B71Cu);  // 00268865 push 0x83B71C
    CallAt(c, 0x002A93D0, 0x0026886F);  // 0026886A call 0x002A93D0
    Push(c, c.ebx);  // 0026886F push ebx
    CallAt(c, 0x002BFFD0, 0x00268875);  // 00268870 call 0x002BFFD0
    c.eax = R32(0x97A818u);  // 00268875 mov eax, [0x0097A818]
    c.esi = R32(c.esp + 0x1Cu);  // 0026887A mov esi, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0026887E add esp, 0x0C
    Push(c, c.eax);  // 00268881 push eax
    CallAt(c, 0x002B75C0, 0x00268887);  // 00268882 call 0x002B75C0
    Push(c, 0x0u);  // 00268887 push 0x00
    Push(c, 0xFFFFFFFFu);  // 00268889 push 0xFFFFFFFF
    Push(c, 0x0u);  // 0026888B push 0x00
    Push(c, 0x83B70Cu);  // 0026888D push 0x83B70C
    c.ecx = c.esi;  // 00268892 mov ecx, esi
    CallAt(c, 0x002A6990, 0x00268899);  // 00268894 call 0x002A6990
    c.eax = R32(c.edi + 0x23Cu);  // 00268899 mov eax, [edi+0x23C]
    c.esp = c.esp + 0x10u;  // 0026889F add esp, 0x10
    if (c.eax != 0) {  // 002688A4 jz 0x002688B4
        c.ecx = R32(0x97A758u);  // 002688A6 mov ecx, [0x0097A758]
        Push(c, c.ecx);  // 002688AC push ecx
        c.esi = c.edi;  // 002688AD mov esi, edi
        CallAt(c, 0x002B75C0, 0x002688B4);  // 002688AF call 0x002B75C0
    }
    c.esi = Pop(c);  // 002688B4 pop esi
    c.ebp = Pop(c);  // 002688B5 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 002688B6 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002688B9 pop ebx
    return Ret(c);  // 002688BA ret
}
}  // namespace decomp

DECOMP_FUNC(00268770) { decomp::Pickup_Health(ctx); }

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
}  // namespace

// Drop_Weapon (00268350): drops a weapon from a player
void Drop_Weapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00268350 push ebp
    c.ebp = c.esp;  // 00268351 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00268353 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 00268356 sub esp, 0x68
    c.eax = R32(0x95F4D8u);  // 00268359 mov eax, [0x0095F4D8]
    Push(c, c.ebx);  // 0026835E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0026835F mov ebx, [ebp+0x08]
    c.eax = R32(c.eax + c.ebx * 4);  // 00268362 mov eax, [eax+ebx*4]
    c.ecx = R32(c.eax + 0x6F8u);  // 00268365 mov ecx, [eax+0x6F8]
    ua = c.ecx;
    Push(c, c.esi);  // 0026836D push esi
    if (ua != 0) goto loc_0026875E;  // 0026836E jnz 0x0026875E
    if (R32(c.eax + 0x94u) == 0x4u) goto loc_0026875E;  // 0026837B jz 0x0026875E
    c.ecx = c.ebx;  // 00268381 mov ecx, ebx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 00268383 imul ecx, ecx, 0x34
    c.ecx = c.ecx + 0x96BD10u;  // 00268386 add ecx, 0x96BD10
    Push(c, 0x0u);  // 0026838C push 0x00
    Push(c, c.ecx);  // 0026838E push ecx
    c.eax = 0u;  // 0026838F xor eax, eax
    c.esi = c.edi;  // 00268391 mov esi, edi
    CallAt(c, 0x00264F60, 0x00268398);  // 00268393 call 0x00264F60
    c.esi = R32(0x95F4D8u);  // 00268398 mov esi, [0x0095F4D8]
    W32(c.esp + 0x10u, c.eax);  // 0026839E mov [esp+0x10], eax
    c.eax = R32(c.esi + c.ebx * 4);  // 002683A2 mov eax, [esi+ebx*4]
    c.edx = R32(c.eax + 0x5A0u);  // 002683A5 mov edx, [eax+0x5A0]
    c.ecx = R32(c.eax + 0x598u);  // 002683AB mov ecx, [eax+0x598]
    c.esp = c.esp + 0x8u;  // 002683B1 add esp, 0x08
    ua = R32(c.edi + 0x23Cu); ub = 0x0u;
    W32(c.esp + 0xCu, c.edx);  // 002683BB mov [esp+0x0C], edx
    if (ua != ub) {  // 002683BF jz 0x00268408
        c.eax = R32(c.edi + 0x23Cu);  // 002683C1 mov eax, [edi+0x23C]
        c.esi = R32(c.eax + c.ecx * 4 + 0x110u);  // 002683C7 mov esi, [eax+ecx*4+0x110]
        c.eax = c.eax + c.ecx * 4 + 0x110u;  // 002683CE lea eax, [eax+ecx*4+0x110]
        W32(c.eax, 0x0u);  // 002683D5 mov dword ptr [eax], 0x00
        c.ecx = R32(c.edi + 0x23Cu);  // 002683DB mov ecx, [edi+0x23C]
        c.ebx = R32(c.ecx + c.edx * 4 + 0x280u);  // 002683E1 mov ebx, [ecx+edx*4+0x280]
        c.eax = c.ecx + c.edx * 4 + 0x280u;  // 002683E8 lea eax, [ecx+edx*4+0x280]
        W32(c.eax, 0x0u);  // 002683EF mov dword ptr [eax], 0x00
        c.eax = R32(c.ebp + 0x8u);  // 002683F5 mov eax, [ebp+0x08]
        c.ecx = R32(c.edi + 0x23Cu);  // 002683F8 mov ecx, [edi+0x23C]
        CallAt(c, 0x002B5530, 0x00268403);  // 002683FE call 0x002B5530
        goto loc_002684A0;  // 00268403 jmp 0x002684A0
    }
    c.ebx = R32(c.esi + c.ebx * 4);  // 00268408 mov ebx, [esi+ebx*4]
    c.esi = R32(c.ebx + 0x720u);  // 0026840B mov esi, [ebx+0x720]
    c.ebx = R32(c.ebx + 0x71Cu);  // 00268411 mov ebx, [ebx+0x71C]
    if (int32_t(c.esi) < int32_t(c.ebx)) {  // 00268419 jnl 0x00268423
        c.esi = c.ebx;  // 0026841B mov esi, ebx
        c.ebx = R32(c.eax + 0x720u);  // 0026841D mov ebx, [eax+0x720]
    }
    if (c.esi != 0) goto loc_00268702;  // 00268425 jnz 0x00268702
    if (c.ebx != 0) goto loc_00268711;  // 0026842D jnz 0x00268711
    c.esi = R32(c.edx * 4 + 0x935338u);  // 00268433 mov esi, [edx*4+0x935338]
    CallAt(c, 0x001EFCC0, 0x0026843F);  // 0026843A call 0x001EFCC0
    c.esi = c.esi - 1u;  // 0026843F dec esi
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00268440 cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00268444 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBE0u);  // 00268448 mulss xmm1, [0x0083EBE0]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB20u);  // 00268450 addss xmm1, [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00268458 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0026845C movss xmm0, dword ptr [0x0083EB24]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00268464 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00268468 addss xmm1, xmm0
    c.esi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0026846C cvttss2si esi, xmm1
    c.esi = c.esi + 1u;  // 00268470 inc esi
    CallAt(c, 0x001EFCC0, 0x00268476);  // 00268471 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00268476 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1E8u);  // 0026847A mulss xmm0, [0x0083F1E8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EC24u);  // 00268482 addss xmm0, [0x0083EC24]
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 0026848A cvtsi2ss xmm1, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0026848E mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 00268492 addss xmm0, [0x0083EB24]
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0026849A cvttss2si ebx, xmm0
loc_0026849E:
    c.esi = c.esi - c.ebx;  // 0026849E sub esi, ebx
loc_002684A0:
    c.eax = R32(c.esp + 0x8u);  // 002684A0 mov eax, [esp+0x08]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 002684A4 or ecx, 0xFFFFFFFF
    ua = c.esi;
    W32(c.eax + 0x370u, c.esi);  // 002684A9 mov [eax+0x370], esi
    W32(c.eax + 0x3BCu, c.ebx);  // 002684AF mov [eax+0x3BC], ebx
    if (ua == 0) {  // 002684B5 jnz 0x002684BD
        W32(c.eax + 0x370u, c.ecx);  // 002684B7 mov [eax+0x370], ecx
    }
    if (c.ebx == 0) {  // 002684BF jnz 0x002684C7
        W32(c.eax + 0x3BCu, c.ecx);  // 002684C1 mov [eax+0x3BC], ecx
    }
    c.edx = R32(c.ebp + 0xCu);  // 002684C7 mov edx, [ebp+0x0C]
    if (c.edx == 0) goto loc_00268760;  // 002684CC jz 0x00268760
    SetLow8(c.ebx, uint32_t(R8(0x98F1C0u)));  // 002684D2 mov bl, byte ptr [0x0098F1C0]
    c.ecx = 0x1u;  // 002684D8 mov ecx, 0x01
    if (((c.ecx & 0xFF) & (c.ebx & 0xFF)) == 0) {  // 002684DF jnz 0x002684F5
        W32(0x98F1C0u, R32(0x98F1C0u) | c.ecx);  // 002684E1 or [0x0098F1C0], ecx
        CallAt(c, 0x00292FE0, 0x002684EC);  // 002684E7 call 0x00292FE0
        W32(0x98F1BCu, c.eax);  // 002684EC mov [0x0098F1BC], eax
        c.eax = R32(c.esp + 0x8u);  // 002684F1 mov eax, [esp+0x08]
    }
    c.ecx = R32(c.edi + 0x22Cu);  // 002684F5 mov ecx, [edi+0x22C]
    if (c.ecx != 0) {  // 002684FD jz 0x00268653
        c.esi = R32(0x98F1BCu);  // 00268503 mov esi, [0x0098F1BC]
        c.eax = c.ecx;  // 00268509 mov eax, ecx
        CallAt(c, 0x0023AEA0, 0x00268510);  // 0026850B call 0x0023AEA0
        if (int32_t(c.eax) >= 0) {  // 00268512 jl 0x0026864F
            c.edx = c.esp + 0x30u;  // 00268518 lea edx, [esp+0x30]
            Push(c, c.edx);  // 0026851C push edx
            Push(c, c.eax);  // 0026851D push eax
            Push(c, c.edi);  // 0026851E push edi
            CallAt(c, 0x002E3780, 0x00268524);  // 0026851F call 0x002E3780
            LoadSS(c, 3, R32(0x83EB24u));  // 00268524 movss xmm3, dword ptr [0x0083EB24]
            LoadSS(c, 0, R32(c.edi + 0xF0u));  // 0026852C movss xmm0, dword ptr [edi+0xF0]
            c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0xE0u);  // 00268534 addss xmm0, [edi+0xE0]
            c.eax = R32(c.edi + 0x224u);  // 0026853C mov eax, [edi+0x224]
            LoadSS(c, 1, R32(c.edi + 0xF4u));  // 00268542 movss xmm1, dword ptr [edi+0xF4]
            c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xE4u);  // 0026854A addss xmm1, [edi+0xE4]
            LoadSS(c, 2, R32(c.edi + 0xF8u));  // 00268552 movss xmm2, dword ptr [edi+0xF8]
            c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.edi + 0xE8u);  // 0026855A addss xmm2, [edi+0xE8]
            c.esi = R32(c.esp + 0x14u);  // 00268562 mov esi, [esp+0x14]
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00268566 mulss xmm0, xmm3
            Push(c, 0x411u);  // 0026856A push 0x411
            Push(c, c.eax);  // 0026856F push eax
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00268570 mulss xmm1, xmm3
            c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00268574 mulss xmm2, xmm3
            LoadSS(c, 3, R32(c.edi + 0x140u));  // 00268578 movss xmm3, dword ptr [edi+0x140]
            c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 00268580 addss xmm3, xmm0
            LoadSS(c, 0, R32(c.edi + 0x144u));  // 00268584 movss xmm0, dword ptr [edi+0x144]
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0026858C addss xmm0, xmm1
            LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00268590 movss xmm1, dword ptr [esp+0x7C]
            c.eax = c.esp + 0x24u;  // 00268596 lea eax, [esp+0x24]
            Push(c, c.eax);  // 0026859A push eax
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0026859B movss [esp+0x3C], xmm0
            LoadSS(c, 0, R32(c.edi + 0x148u));  // 002685A1 movss xmm0, dword ptr [edi+0x148]
            c.ecx = c.esi + 0xF0u;  // 002685A9 lea ecx, [esi+0xF0]
            Push(c, c.ecx);  // 002685AF push ecx
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002685B0 addss xmm0, xmm2
            c.edx = c.esi + 0xE0u;  // 002685B4 lea edx, [esi+0xE0]
            W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002685BA movss [esp+0x34], xmm1
            LoadSS(c, 1, R32(c.esp + 0x80u));  // 002685C0 movss xmm1, dword ptr [esp+0x80]
            Push(c, c.edx);  // 002685C9 push edx
            W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002685CA movss [esp+0x48], xmm0
            LoadSS(c, 0, R32(c.esp + 0x80u));  // 002685D0 movss xmm0, dword ptr [esp+0x80]
            c.eax = c.esp + 0x40u;  // 002685D9 lea eax, [esp+0x40]
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002685DD movss [esp+0x3C], xmm0
            W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002685E3 movss [esp+0x34], xmm1
            W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002685E9 movss [esp+0x30], xmm0
            { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002685EF movaps xmm0, [esp+0x30]
            Push(c, c.eax);  // 002685F4 push eax
            c.ecx = c.esp + 0x54u;  // 002685F5 lea ecx, [esp+0x54]
            Push(c, c.ecx);  // 002685F9 push ecx
            W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 002685FA movss [esp+0x48], xmm3
            { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00268600 movaps [esp+0x38], xmm0
            CallAt(c, 0x002601A0, 0x0026860A);  // 00268605 call 0x002601A0
            LoadSS(c, 0, R32(c.esp + 0x58u));  // 0026860A movss xmm0, dword ptr [esp+0x58]
            LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 00268610 movss xmm1, dword ptr [esp+0x5C]
            LoadSS(c, 2, R32(c.esp + 0x60u));  // 00268616 movss xmm2, dword ptr [esp+0x60]
            W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0026861C movss [esi+0x20], xmm0
            W32(c.esi + 0x24u, c.xmm[1].u[0]);  // 00268621 movss [esi+0x24], xmm1
            W32(c.esi + 0x28u, c.xmm[2].u[0]);  // 00268626 movss [esi+0x28], xmm2
            W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 0026862B movss [esi+0x140], xmm0
            W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 00268633 movss [esi+0x144], xmm1
            W32(c.esi + 0x148u, c.xmm[2].u[0]);  // 0026863B movss [esi+0x148], xmm2
            c.edx = R32(0x98540Cu);  // 00268643 mov edx, [0x0098540C]
            c.esp = c.esp + 0x28u;  // 00268649 add esp, 0x28
            W32(c.esi + 0x18u, c.edx);  // 0026864C mov [esi+0x18], edx
        }
        c.eax = R32(c.esp + 0x8u);  // 0026864F mov eax, [esp+0x08]
    }
    c.ecx = c.edi + 0x150u;  // 00268653 lea ecx, [edi+0x150]
    CallAt(c, 0x002B7640, 0x0026865E);  // 00268659 call 0x002B7640
    CallAt(c, 0x001EFCC0, 0x00268663);  // 0026865E call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00268663 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);  // 00268667 mulss xmm0, [0x0083ECF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0026866F subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC30u);  // 00268677 mulss xmm0, [0x0083EC30]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026867F movss [esp+0x10], xmm0
    CallAt(c, 0x001EFCC0, 0x0026868A);  // 00268685 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0026868A cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);  // 0026868E mulss xmm0, [0x0083ECF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00268696 subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC84u);  // 0026869E mulss xmm0, [0x0083EC84]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002686A6 movss [esp+0x14], xmm0
    CallAt(c, 0x001EFCC0, 0x002686B1);  // 002686AC call 0x001EFCC0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002686B1 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002686B7 cvtsi2ss xmm0, eax
    c.eax = R32(c.esp + 0x8u);  // 002686BB mov eax, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);  // 002686BF mulss xmm0, [0x0083ECF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002686C7 subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB3Cu);  // 002686CF mulss xmm0, [0x0083EB3C]
    W32(c.eax + 0x38u, 0x2u);  // 002686D7 mov dword ptr [eax+0x38], 0x02
    c.ecx = R32(0x98540Cu);  // 002686DE mov ecx, [0x0098540C]
    W32(c.eax + 0x50u, c.xmm[1].u[0]);  // 002686E4 movss [eax+0x50], xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 002686E9 movss xmm1, dword ptr [esp+0x14]
    W32(c.eax + 0x3Cu, c.ecx);  // 002686EF mov [eax+0x3C], ecx
    W32(c.eax + 0x54u, c.xmm[1].u[0]);  // 002686F2 movss [eax+0x54], xmm1
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002686F7 movss [eax+0x58], xmm0
    c.esi = Pop(c);  // 002686FC pop esi
    c.ebx = Pop(c);  // 002686FD pop ebx
    c.esp = c.ebp;  // 002686FE mov esp, ebp
    c.ebp = Pop(c);  // 00268700 pop ebp
    return Ret(c);  // 00268701 ret
loc_00268702:
    if (int32_t(c.esi) >= 0) goto loc_0026870D;  // 00268702 jnl 0x0026870D (on 00268423 test esi, esi, the only way here)
    c.esi = 0u;  // 00268704 xor esi, esi
    c.ebx = 0u;  // 00268706 xor ebx, ebx
    goto loc_002684A0;  // 00268708 jmp 0x002684A0
loc_0026870D:
    if (c.esi == c.ebx) goto loc_00268725;  // 0026870F jz 0x00268725
loc_00268711:
    CallAt(c, 0x001EFCC0, 0x00268716);  // 00268711 call 0x001EFCC0
    c.esi = c.esi - c.ebx;  // 00268716 sub esi, ebx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00268718 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x268719, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x268719, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x268719, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00268719 idiv esi
    c.esi = c.edx;  // 0026871B mov esi, edx
    c.edx = R32(c.esp + 0xCu);  // 0026871D mov edx, [esp+0x0C]
    c.esi = c.esi + c.ebx;  // 00268721 add esi, ebx
    goto loc_00268727;  // 00268723 jmp 0x00268727
loc_00268725:
    c.esi = c.ebx;  // 00268725 mov esi, ebx
loc_00268727:
    if (int32_t(c.esi) <= 0) {  // 00268729 jnle 0x00268734
        c.esi = 0u;  // 0026872B xor esi, esi
        c.ebx = 0u;  // 0026872D xor ebx, ebx
        goto loc_002684A0;  // 0026872F jmp 0x002684A0
    }
    c.ebx = R32(c.edx * 4 + 0x935338u);  // 00268734 mov ebx, [edx*4+0x935338]
    if (c.ebx != 0) {  // 0026873D jz 0x0026874B
        CallAt(c, 0x001EFCC0, 0x00268744);  // 0026873F call 0x001EFCC0
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00268744 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebx; if (!d) x86_trap(c, 0x268745, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x268745, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x268745, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00268745 idiv ebx
        c.ebx = c.edx;  // 00268747 mov ebx, edx
        goto loc_0026874D;  // 00268749 jmp 0x0026874D
    }
    c.ebx = 0u;  // 0026874B xor ebx, ebx
loc_0026874D:
    if (int32_t(c.ebx) < int32_t(c.esi)) goto loc_0026849E;  // 0026874F jl 0x0026849E
    c.ebx = c.esi;  // 00268755 mov ebx, esi
    c.esi = 0u;  // 00268757 xor esi, esi
    goto loc_002684A0;  // 00268759 jmp 0x002684A0
loc_0026875E:
    c.eax = 0u;  // 0026875E xor eax, eax
loc_00268760:
    c.esi = Pop(c);  // 00268760 pop esi
    c.ebx = Pop(c);  // 00268761 pop ebx
    c.esp = c.ebp;  // 00268762 mov esp, ebp
    c.ebp = Pop(c);  // 00268764 pop ebp
    return Ret(c);  // 00268765 ret
}
}  // namespace decomp

DECOMP_FUNC(00268350) { decomp::Drop_Weapon(ctx); }
