// The weapon chosen next: by the pad's slots or by number (CG_CycleWeapon), and when the weapon in hand is out of
// ammo (CG_OutOfAmmoChange).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kSnapValid = 0x00971AA8;    // cg.snap (nothing without one)
constexpr uint32_t kWeapon = 0x00947FA4;       // the weapon selected
constexpr uint32_t kWeaponCount = 0x0095F4D4;  // bg_numWeapons
constexpr uint32_t kWeaponDefs = 0x0095F4D8;   // bg_weaponDefs (each: ammo index +0x598, clip index +0x5a0, +0x718 the
                                               // next weapon of its group, +0x9c its class, +0x98 its type, +0xa0)
constexpr uint32_t kWeaponBits = 0x00972940;   // the player's weapons, a bit each
constexpr uint32_t kSlots = 0x00972948;        // the pad's slot weapons (bytes)
constexpr uint32_t kAmmo = 0x00972660;         // ammo by ammo index
constexpr uint32_t kClip = 0x009727D0;         // ammo in clip by clip index
constexpr uint32_t kPs = 0x00972550;           // the player state
constexpr uint32_t kIsOffhand = 0x002B5400;    // (edi ps; weapon, 1): an offhand/grenade weapon
constexpr uint32_t kIsAltWeapon = 0x002B52B0;  // (esi ps, ecx weapon)
constexpr uint32_t kSelectWeapon = 0x002CDE20;  // CG_SelectWeapon(esi weapon)
constexpr uint32_t kFallback1 = 0x0027BFB0;    // (eax, stack)
constexpr uint32_t kFallback2 = 0x0027C060;    // (eax)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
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

uint32_t R(uint32_t a) { return kernel::R32(a); }

// the weapon has ammo (in its clip plus its stock); the sum in reg
bool HasAmmo(X86Context& c, uint32_t def, uint32_t X86Context::*a, uint32_t X86Context::*b) {
    c.*a = R(def + 0x5A0);
    c.*b = R(def + 0x598);
    c.*a = R(c.*a * 4 + kClip);
    c.*a += R(c.*b * 4 + kAmmo);
    return c.*a != 0;
}

// the weapon's bit in the player's weapons (ecx, edx and eax as the game's bit test leaves them)
bool Owned(X86Context& c, uint32_t w) {
    c.ecx = w & 0x1F;
    c.edx = 1u << c.ecx;
    c.eax = uint32_t(int32_t(w) >> 5);
    return (R(c.eax * 4 + kWeaponBits) & c.edx) != 0;
}

void IDiv(X86Context& c, uint32_t divisor) {
    const int32_t n = int32_t(c.eax), d = int32_t(divisor);
    c.edx = uint32_t(n % d);
    c.eax = uint32_t(n / d);
}

}  // namespace

// CG_CycleWeapon (forward on the stack: 1 forward, 0 back; then the "with ammo only" flag): with the weapon in hand
// in one of the pad's 6 slots (0x972948), the next filled slot that way (the fifth skipped while 0x929cd0 is on, an
// empty weapon skipped with the flag) is selected, else the two fallbacks; otherwise the next weapon by number that
// the player has, is first of its group, not an offhand or alternate one, with ammo when asked and not of class 4
// while 0x929cd0 is on, else the fallbacks and, when the weapon in hand is not owned, none.
void CG_CycleWeapon(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi, ebp0 = c.ebp;
    const uint32_t forward = R(esp0 + 4), ammo_only = R(esp0 + 8);
    const uint32_t l = esp0 - 8;  // two locals: the slot count, the weapon count
    const auto done = [&] {
        c.ebx = ebx0, c.esi = esi0, c.edi = edi0, c.ebp = ebp0;
        c.esp = esp0 + 4;
    };
    c.eax = R(kSnapValid);
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    c.eax = forward;
    if (c.eax != 0) {
        c.ebp = 1;
        kernel::W32(l, c.ebp);
        kernel::W32(l + 4, c.ebp);
    } else {
        c.eax = R(kWeaponCount);
        c.ebp = 0xFFFFFFFFu;
        kernel::W32(l, 6);
        kernel::W32(l + 4, c.eax);
    }
    c.ebx = R(kWeapon);
    c.esp = esp0 - 0x18;
    c.edi = kPs;
    c.edi = Raw(kIsOffhand, {c.ebx, 1});
    if (c.edi == 0) {
        c.ecx = c.ebx;
        c.esi = kPs;
        c.edi = Raw(kIsAltWeapon, {});
    }
    c.eax = R(0x009725E0);
    if (c.eax != 0) {
        c.esi = R(0x0095F5B4);
        Raw(0x0029B620, {c.eax});
        c.ebx = R(kWeapon);
    }
    if (c.edi != 0) {
        // by the pad's slots
        c.eax = c.edi + c.ebp + 5;
        c.ecx = 6;
        IDiv(c, c.ecx);
        c.eax = R(l);
        c.edx++;
        if (c.edx != c.eax) {
            c.esi = R(0x00929CD0);
            c.ecx = R(kWeaponDefs);
            do {
                c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.edx + kSlots);
                if (uint8_t(c.eax) != 0) {
                    c.edi = R(c.esi + 0x20);
                    if (!(c.edi != 0 && c.edx == 4)) {
                        c.edi = ammo_only;
                        bool take = c.edi == 0;
                        if (!take) {
                            c.eax = uint32_t(int32_t(int8_t(c.eax)));
                            c.eax = R(c.ecx + c.eax * 4);
                            take = HasAmmo(c, c.eax, &X86Context::edi, &X86Context::eax);
                        }
                        if (take) {
                            c.esi = uint32_t(int32_t(kernel::G<int8_t>(c.edx + kSlots)));
                            Raw(kSelectWeapon, {});
                            done();
                            return;
                        }
                    }
                }
                c.eax = c.edx + c.ebp + 5;
                c.edi = 6;
                IDiv(c, c.edi);
                c.eax = R(l);
                c.edx++;
            } while (c.edx != c.eax);
        }
        c.ebx = ammo_only;
        c.eax = forward;
        if (Raw(kFallback1, {c.ebx}) != 0) {
            done();
            return;
        }
        c.eax = forward;
        Raw(kFallback2, {});
    } else {
        // by number
        c.ecx = R(kWeaponCount);
        c.edx = c.ecx + c.ebp - 1;
        c.ebp = R(kWeaponDefs);
        const uint32_t step = c.edx;
        for (;;) {
            c.eax = step;
            c.eax += c.ebx;
            IDiv(c, R(kWeaponCount));
            c.eax = R(l + 4);
            c.edx++;
            c.ebx = c.edx;
            if (c.ebx == c.eax) break;
            if (!Owned(c, c.ebx)) continue;
            // the first of its group: none of the group before it is the weapon in hand
            c.eax = R(R(c.ebp + c.ebx * 4) + 0x718);
            bool skip = false;
            while (c.eax != 0) {
                if (c.eax == R(kWeapon)) {
                    skip = true;
                    break;
                }
                if (c.eax == c.ebx) break;
                c.ecx = R(c.ebp + c.eax * 4);
                c.eax = R(c.ecx + 0x718);
            }
            if (skip) continue;
            c.edi = kPs;
            if (Raw(kIsOffhand, {c.ebx, 1}) != 0) continue;
            c.ecx = c.ebx;
            c.esi = c.edi;
            if (Raw(kIsAltWeapon, {}) != 0) continue;
            c.eax = ammo_only;
            if (c.eax != 0) {
                c.eax = R(c.ebp + c.ebx * 4);
                c.edx = R(c.eax + 0x5A0);
                c.eax = R(c.eax + 0x598);
                c.ecx = R(c.edx * 4 + kClip);
                c.ecx += R(c.eax * 4 + kAmmo);
                if (c.ecx == 0) continue;
            }
            c.edx = R(0x00929CD0);
            c.eax = R(c.edx + 0x20);
            if (c.eax != 0) {
                c.eax = R(c.ebp + c.ebx * 4);
                if (R(c.eax + 0x9C) == 4) continue;
            }
            c.esi = c.ebx;
            Raw(kSelectWeapon, {});
            done();
            return;
        }
        c.esi = forward;
        c.ebx = ammo_only;
        c.eax = c.esi;
        if (Raw(kFallback2, {}) != 0) {
            done();
            return;
        }
        c.eax = c.esi;
        Raw(kFallback1, {c.ebx});
    }
    // none selected when the weapon in hand is not owned
    if (!Owned(c, R(kWeapon))) {
        c.esi = 0;
        Raw(kSelectWeapon, {});
    }
    done();
}

// CG_OutOfAmmoChange: the weapon in hand is out of ammo: with an alternate class (+0xa0 of the weapon in hand,
// 0x972acc) the first owned weapon of its class with ammo (not of type 5), else for an offhand weapon the first of the
// pad's slots 1 to 4 with ammo (the fourth skipped while 0x929cd0 is on), else the remembered weapon (0x9725e4) when
// it is an offhand one with ammo, else CG_CycleWeapon(1, 1).
void CG_OutOfAmmoChange(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const auto done = [&] {
        c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
        c.esp = esp0 + 4;
    };
    c.eax = R(kSnapValid);
    if (c.eax == 0) {
        c.esp = esp0 + 4;
        return;
    }
    const uint32_t e = esp0 - 0x1C;  // the game's esp: 0x10 of locals, then ebx, esi, edi
    c.edx = R(0x00972ACC);
    c.eax = R(c.edx + 0xA0);
    c.ebx = R(kWeaponDefs);
    c.esp = e;
    if (c.eax != 0) {
        c.edi = R(kWeaponCount);
        for (c.esi = 1; int32_t(c.esi) <= int32_t(c.edi); c.esi++) {
            c.ecx = c.esi & 0x1F;
            c.eax = 1u << c.ecx;
            c.ecx = uint32_t(int32_t(c.esi) >> 5);
            if ((R(c.ecx * 4 + kWeaponBits) & c.eax) == 0) continue;
            c.eax = R(c.ebx + c.esi * 4);
            c.ecx = R(c.eax + 0xA0);
            if (c.ecx == 0) continue;
            if (R(c.eax + 0x98) == 5) continue;
            c.eax = R(c.eax + 0x9C);
            if (c.eax != R(c.edx + 0x9C)) continue;
            c.eax = R(c.ebx + c.esi * 4);
            if (HasAmmo(c, c.eax, &X86Context::ecx, &X86Context::eax)) {
                Raw(kSelectWeapon, {});
                done();
                return;
            }
        }
    }
    c.edx = R(c.edx);
    c.edi = kPs;
    if (Raw(kIsOffhand, {c.edx, 1}) != 0) {
        c.esi = R(0x00929CD0);
        const uint32_t list = e + 0xC;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(list + i * 4, i + 1);
        for (c.edx = 0; c.edx < 4; c.edx++) {
            c.ecx = R(list + c.edx * 4);
            c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.ecx + kSlots);
            if (uint8_t(c.eax) == 0) continue;
            c.edi = R(c.esi + 0x20);
            if (c.edi != 0 && c.ecx == 4) continue;
            c.eax = uint32_t(int32_t(int8_t(c.eax)));
            c.eax = R(c.ebx + c.eax * 4);
            if (HasAmmo(c, c.eax, &X86Context::edi, &X86Context::eax)) {
                c.esi = uint32_t(int32_t(kernel::G<int8_t>(c.ecx + kSlots)));
                Raw(kSelectWeapon, {});
                done();
                return;
            }
        }
    }
    c.esi = R(0x009725E4);
    c.edi = kPs;
    if (Raw(kIsOffhand, {c.esi, 1}) != 0) {
        c.eax = R(c.ebx + c.esi * 4);
        c.ecx = R(c.eax + 0x5A0);
        c.edx = R(c.eax + 0x598);
        c.eax = R(c.ecx * 4 + kClip);
        c.eax += R(c.edx * 4 + kAmmo);
        if (c.eax != 0) {
            Raw(kSelectWeapon, {});
            done();
            return;
        }
    }
    Raw(0x0027DCB0, {1, 1});
    done();
}

}  // namespace decomp

// forward and the ammo flag on the stack
DECOMP_FUNC(0027DCB0) { decomp::CG_CycleWeapon(ctx); }

DECOMP_FUNC(0027DF30) { decomp::CG_OutOfAmmoChange(ctx); }
