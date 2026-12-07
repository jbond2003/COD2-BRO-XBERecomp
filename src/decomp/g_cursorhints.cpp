// The server game's use hints: Player_UpdateCursorHints, each frame the hint shown when the player looks at something
// usable (the player state's hint type +0x47c, the entity it is for +0x480, its string +0x484, the entity's use
// number +0x4c0): a mount point in front of a player holding a mountable weapon, or the first entity of
// Player_GetUseList that offers one (a trigger_use, a turret, an item, a door, an actor, a vehicle).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

namespace {

using kernel::R16;
using kernel::R32;
using kernel::W32;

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

inline uint8_t R8(uint32_t va) { return at<uint8_t>(va, 0); }
inline void W8(uint32_t va, uint8_t v) { at<uint8_t>(va, 0) = v; }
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
    eax = Lo8(eax, R8(player + 0x297));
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
    if ((R8(eax + 0x2C) & 0x20) != 0 && esi == 3) return leave(true);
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
            if (R8(ecx) != 0) {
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
    W8(string_set, 0);
    if (int32_t(eax) <= 0) return leave(true);

    // the use list: entity, 8 bytes each; the first that answers decides
    for (;;) {
        esi = R32(list + edi * 8);
        edx = R32(esi + 0x224);
        eax = R32(kLevelPlayer);
        W32(ebx + 0x4C0, edx);
        if (esi == R32(eax + 8)) {
            if ((R8(ebx + 0x4B4) & 0x08) != 0 && (R8(ebx + 0x2C) & 0x10) == 0) W32(hint, 9);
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
        eax = Lo8(eax, R8(esi));  // the entity's type
        if (uint8_t(eax) == 0) {
            // a trigger_use: its hint and string
            eax = R32(esi + 0x260);
            if (eax != R32(kConstTriggerUse)) goto own_hint;
            eax = R32(esi + 0xC0);
            W32(hint, eax);
            if (eax == 0) goto own_hint;
            eax = Lo8(eax, R8(esi + 5));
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
            edx = R8(esi + 3);
            eax = R32(R32(kWeaponDefs) + edx * 4);
            ecx = R32(eax + 0x840);
            W32(hint, 6);
            if (R8(ecx) != 0) {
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
            eax = R8(esi + 3);
            ecx = R32(kWeaponDefs);
            eax = R32(ecx + eax * 4);
            edx = R32(eax + 0x840);
            W32(hint, 2);
            if (R8(edx) != 0) {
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
                eax = Lo8(eax, R8(esi + 0x298));
                if (uint8_t(eax) == 7) goto door;
                usable = uint8_t(eax) == 8;
            } else if (eax == R32(kConstDoor)) {
                eax = Lo8(eax, R8(esi + 0x298));
                if (uint8_t(eax) == 0) goto door;
                usable = uint8_t(eax) == 1;
            } else {
                goto own_hint;
            }
            if (!usable) goto own_hint;
            eax = Lo8(eax, R8(esi + 0x2A4));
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
        W8(string_set, 1);
    }
store:
    ecx = R32(hint_ent);
    eax = R32(hint);
    W32(ebx + 0x480, ecx);
    ecx = Lo8(ecx, R8(string_set));
    W32(ebx + 0x47C, eax);
    if (uint8_t(ecx) == 0) {
        edx = R32(string);
        W32(ebx + 0x484, edx);
    }
    if (eax == 0) W32(ebx + 0x4C0, eax);
    return leave(true);
}

}  // namespace decomp

// the player on the stack
DECOMP_FUNC(00267E10) {
    decomp::Player_UpdateCursorHints(ctx);
    decomp::ReturnCdecl(ctx);
}
