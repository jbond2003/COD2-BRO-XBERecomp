// The HUD's per-frame updates, decompiled: the HUD manager's update of each component, its widescreen placement and
// the ammo counter's texts.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The HUD manager and its components are C++ objects of the game (thiscall: the object in ecx). The manager holds
// its components at +4..+0x40; each component's vtable +8 is its update (the frame time on the stack), +0x18 its
// widescreen placement, and a text element's vtable +0x78 sets its string.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kSprintf = 0x001EE901;            // sprintf(buffer, format, ...)
constexpr uint32_t kEmpty = 0x0082DFEB;              // ""
constexpr uint32_t kWidescreen = 0x00948F64;         // the widescreen setting
constexpr uint32_t kKeyNameForCommand = 0x00319B40;  // the manager's key names looked up (the manager in ebx)

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on)
uint32_t CallLeave(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// a method of a game object by its vtable slot (thiscall: the object in ecx), eax, ecx and edx left as it leaves them
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    t_ctx->ecx = object;
    return CallLeave(at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

}  // namespace

// HudManager_SetWidescreen: each component placed for the widescreen setting (on, the whole word the caller
// pushed): vtable +0x18 with its width, 50 (0x42480000), 590 (0x44138000) or 320 (0x43A00000); +0x3c has none
void HudManager_SetWidescreen(uint32_t self, uint32_t on) {
    static const struct {
        uint32_t offset, width;
    } kParts[] = {{0x04, 0x42480000}, {0x08, 0x42480000}, {0x0C, 0x44138000}, {0x10, 0x44138000},
                  {0x14, 0x44138000}, {0x18, 0x43A00000}, {0x1C, 0x42480000}, {0x20, 0x44138000},
                  {0x24, 0x43A00000}, {0x28, 0x44138000}, {0x2C, 0x44138000}, {0x30, 0x44138000},
                  {0x34, 0x43A00000}, {0x38, 0x42480000}, {0x40, 0x43A00000}};
    for (const auto& p : kParts) {
        const uint32_t part = at<uint32_t>(self, p.offset);
        t_ctx->eax = part != 0 ? at<uint32_t>(part, 0) : 0;  // eax as the game leaves it: the vtable, or 0
        if (part != 0) VCall(part, 0x18, {on, p.width});
    }
}

// HudManager_Update: the key names looked up once (+0x54 clear), each component updated with the frame time
// (+4..+0x18, +0x30..+0x38), the widescreen placement redone when the setting changed (+0x58 the last one), the
// layout's own components (+0x5c: 1 the +0x24 one, 2 the +0x1c one, 3 the +0x28 and +0x2c ones), the fade timer
// +0x60 run up to 0x83ED78 and back to 0 (0x83EB34) once there, and the +0x40 component last
void HudManager_Update(uint32_t self, uint32_t dt) {
    if (at<uint8_t>(self, 0x54) == 0) CallReg(&X86Context::ebx, self, kKeyNameForCommand, {});
    uint32_t ecx = 0;
    for (uint32_t offset : {0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u}) {
        ecx = at<uint32_t>(self, offset);
        if (ecx != 0) {
            VCall(ecx, 8, {dt});
            ecx = t_ctx->ecx;
        }
    }
    const uint32_t widescreen = title_global<uint32_t>(kWidescreen);
    if (at<uint32_t>(self, 0x58) != widescreen) {
        // setnz cl: the low byte of ecx as the last call left it
        HudManager_SetWidescreen(self, (ecx & ~0xFFu) | (widescreen != 0 ? 1u : 0u));
        at<uint32_t>(self, 0x58) = title_global<uint32_t>(kWidescreen);
    }
    if (at<int32_t>(self, 0x5C) == 1) VCall(at<uint32_t>(self, 0x24), 8, {dt});
    if (at<uint32_t>(self, 0x1C) != 0 && at<int32_t>(self, 0x5C) == 2) VCall(at<uint32_t>(self, 0x1C), 8, {dt});
    if (at<int32_t>(self, 0x5C) == 3) {
        if (at<uint32_t>(self, 0x28) != 0) VCall(at<uint32_t>(self, 0x28), 8, {dt});
        if (at<uint32_t>(self, 0x2C) != 0) VCall(at<uint32_t>(self, 0x2C), 8, {dt});
    }
    const float fade = at<float>(self, 0x60);
    const float zero = g(0x0083EB34);
    if (fade > zero) {
        const float next = fade + std::bit_cast<float>(dt);
        at<float>(self, 0x60) = next;
        if (next >= g(0x0083ED78)) at<float>(self, 0x60) = zero;
    }
    if (at<uint32_t>(self, 0x40) != 0) VCall(at<uint32_t>(self, 0x40), 8, {dt});
}

// HudCompAmmo_Update: the ammo counter's texts: nothing while hidden (+4); none (+0x1c set) in a vehicle (pm_flags
// 0x972610 bit 0x100000), without a player (0x971AA8) or a weapon. The weapon is the selected one (0x947FA4) when the
// player owns it (bit set 0x972940, below the weapon count 0x95F4D4), else the player state's (via 0x13860, byte 3).
// A grenade type (+0x98 == 5) is left as it was; else the clip (+0x14: the weapon's +0x5a0 ammo slot 0x9727D0, -1
// when it has +0x6ec) and the reserve (+0x18: BG_GetAmmoNotInClip 0x2B4FD0) capped at 999 and written with "%i"
// formats (0x82DED8, 0x82DED4) into the two texts (+0xc, +0x10); a weapon of type 8 shows no clip, and no reserve
// unless it has +0x6f4
void HudCompAmmo_Update(uint32_t self) {
    if (at<uint8_t>(self, 4) == 0) return;
    const uint32_t player = title_global<uint32_t>(0x00971AA8);
    if ((title_global<uint32_t>(0x00972610) & 0x100000) != 0 || player == 0) {
        at<uint8_t>(self, 0x1C) = 1;
        return;
    }
    int32_t weapon = title_global<int32_t>(0x00947FA4);
    if (weapon < 0 || weapon >= title_global<int32_t>(0x0095F4D4) ||
        (title_global<uint32_t>(0x00972940 + uint32_t(weapon >> 5) * 4) & (1u << (weapon & 0x1F))) == 0)
        weapon = at<uint8_t>(CallEax(0x00013860, player + 0x8C, {}), 3);
    if (weapon == 0) {
        at<uint8_t>(self, 0x1C) = 1;
        return;
    }
    const uint32_t defs = title_global<uint32_t>(0x0095F4D8);
    const uint32_t def = at<uint32_t>(defs, uint32_t(weapon) * 4);
    if (at<int32_t>(def, 0x98) == 5) return;
    const int32_t reserve = int32_t(CallEax(0x002B4FD0, uint32_t(weapon), {0x00972550}));
    at<int32_t>(self, 0x18) = reserve;
    at<int32_t>(self, 0x14) = -1;
    const uint32_t def2 = at<uint32_t>(defs, uint32_t(weapon) * 4);
    if (at<uint32_t>(def2, 0x6EC) == 0)
        at<uint32_t>(self, 0x14) = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def2, 0x5A0) * 4);
    const int32_t clip = at<int32_t>(self, 0x14);
    bool show_clip = clip >= 0;
    bool show_reserve = reserve >= 0;
    if (clip > 999) at<int32_t>(self, 0x14) = 999;
    if (reserve > 999) at<int32_t>(self, 0x18) = 999;
    if (at<int32_t>(def, 0x98) == 8) {
        show_clip = false;
        if (at<uint32_t>(def, 0x6F4) == 0) show_reserve = false;
    }
    // the text buffer where the game's frame has it (esp+0x14 under its four pushes), the calls at its depth
    const uint32_t entry_esp = t_ctx->esp;
    const uint32_t buffer = entry_esp - 0x20;
    t_ctx->esp = entry_esp - 0x34;
    at<uint8_t>(buffer, 0) = 0;
    if (show_clip) {
        Call(kSprintf, {buffer, 0x0082DED8, at<uint32_t>(self, 0x14)});
        VCall(at<uint32_t>(self, 0x0C), 0x78, {buffer});
        if (show_reserve) {
            Call(kSprintf, {buffer, 0x0082DED4, at<uint32_t>(self, 0x18)});
            VCall(at<uint32_t>(self, 0x10), 0x78, {buffer});
        } else {
            VCall(at<uint32_t>(self, 0x10), 0x78, {kEmpty});
        }
    } else if (show_reserve) {
        Call(kSprintf, {buffer, 0x0082DED4, at<uint32_t>(self, 0x18)});
        VCall(at<uint32_t>(self, 0x0C), 0x78, {kEmpty});
        VCall(at<uint32_t>(self, 0x10), 0x78, {buffer});
    }
    t_ctx->esp = entry_esp;
    at<uint8_t>(self, 0x1C) = 0;
}

}  // namespace decomp

// the manager in esi, the setting on the stack (ret 4)
DECOMP_FUNC(00311800) {
    decomp::HudManager_SetWidescreen(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the manager in ecx, the frame time on the stack (ret 4)
DECOMP_FUNC(00319DF0) {
    decomp::HudManager_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx, the frame time on the stack (ret 4, unused)
DECOMP_FUNC(00319110) {
    decomp::HudCompAmmo_Update(ctx.ecx);
    ctx.esp += 4 + 4;
}
