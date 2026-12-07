// A melee attack (Weapon_MeleeTrace): the trace from the attacker's eye along its aim, for a player first a search of
// the entities in a box in front of it for one whose bounds come within reach (traced to the nearest point of its
// bounds), then the trace against entities, the hit's effect (a temp entity with the surface's direction as a byte),
// and the damage (the weapon's melee damage plus 0 to 4) with, on the player, a sound, a camera shake and a rumble; or
// a notify to an entity that takes no damage.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kLocationalTrace = 0x002600C0;  // G_LocationalTrace(results, start, end, pass, mask, priority, a7)
constexpr uint32_t kAreaEntities = 0x002CC400;     // SV_AreaEntities(list, max, contents; maxs in eax, mins in ecx)
constexpr uint32_t kEntityTrace = 0x0025D960;      // (ent, start, results, damage, 7): the trace against entities
constexpr uint32_t kTempEntity = 0x002DE2D0;       // G_TempEntity(origin, event)
constexpr uint32_t kNotify = 0x00026670;           // stdcall (ent, string, 0 (s+0x4c), attacker's handle (s+0x2c))
constexpr uint32_t kRand = 0x001EFCC0;             // rand
constexpr uint32_t kDamage = 0x00250340;           // G_Damage(targ, inflictor, attacker, dir, damage, dflags, mod, hit
                                                   // location, -1; trace in eax)
constexpr uint32_t kStringFromText = 0x0011EB50;   // ScriptString_FromCString (thiscall, ret 4)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall)
constexpr uint32_t kStartShakeCamera = 0x0027FE10; // CG_StartShakeCamera(duration, radius; origin in eax, scale xmm0)
constexpr uint32_t kRumbleInit = 0x000146A0;       // ShakeRumbleDesc_Init (desc in esi)
constexpr uint32_t kRumbleStart = 0x0029B1F0;      // ShakeRumble_Start (stdcall (manager, a1, 1.0); desc in ecx)
constexpr uint32_t kRumbleDestroy = 0x00014710;    // ShakeRumbleDesc_Destroy (desc in eax)
constexpr uint32_t kEntityHandles = 0x0097A968;    // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kWeaponDefs = 0x0095F4D8;       // bg_weaponDefs
constexpr uint32_t kLevel = 0x0095F534;            // +4 the player's entity
constexpr uint32_t kGameImport = 0x0095F49C;       // +0x4e4: a sound on an entity (handle, name, volume)
constexpr uint32_t kRumbleManager = 0x0095F5C4;
constexpr uint32_t kNotifyString = 0x0097A67C;
constexpr uint32_t kByteDirs = 0x008D52D8;         // the 162 directions a byte names (x, y, z)
constexpr uint32_t kMeleeMask = 0x0280E031;
constexpr uint32_t kPriority = 0x008DA6F0;
constexpr uint32_t kSoundName = 0x00831F70;
constexpr uint32_t kRange = 0x0083EB64;            // the trace's length along the aim
constexpr uint32_t kBoxDistance = 0x0083EE38;      // the search box's centre along the aim
constexpr uint32_t kBoxHalf = 0x0083EB5C;          // and its half size
constexpr uint32_t kPointDistance = 0x0083EF1C;    // the point bounds are measured from, along the aim
constexpr uint32_t kReach = 0x008FEFE8;            // the reach from that point
constexpr uint32_t kOne = 0x0083EB20;              // 1.0
constexpr uint32_t kHitFraction = 0x0083EB24;      // the fraction given to a hit found by the search
constexpr uint32_t kShakeScale = 0x0083ED28;
constexpr uint32_t kRumbleValue = 0x0083EBF8;

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return title_global<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { title_global<uint8_t>(a) = v; }
float F32(uint32_t a) { return title_global<float>(a); }

// movss loads (the upper lanes cleared) and stores; four lanes for movaps
void Ld(X86Xmm& r, uint32_t a) {
    r.u[0] = R32(a);
    r.u[1] = r.u[2] = r.u[3] = 0;
}
void St(uint32_t a, const X86Xmm& r) { W32(a, r.u[0]); }
X86Xmm Load4(uint32_t a) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void Store4(uint32_t a, const X86Xmm& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}

// ucomiss a, b; lahf: ah as the game leaves it in eax; true when a == b (ordered), where `test ah, 0x44; jnp` jumps
bool UcomissLahf(uint32_t& eax, float a, float b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    eax = (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
    return zf && !pf;
}

// a call at the game's esp with its return address: the arguments pushed below esp, the registers as they stand in
// ctx; they, the xmm and the x87 registers come back as the callee leaves them
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    c.esp = esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

}  // namespace

// Weapon_MeleeTrace(attacker; melee in eax): melee +0 the aim (forward), +0x24 the eye. The trace (results at s+0x50:
// end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x30 the entity's handle, +0x38 hit location)
// goes from the eye to kRange along the aim. For an attacker with a client (+0x23c), first the entities in a box in
// front of it (SV_AreaEntities, contents 0x200c000, up to 0x80): the first current one with a client or +0x240, not the
// attacker, whose bounds (+0x100 mins, +0x110 maxs) come within kReach of the point kPointDistance along the aim, is
// traced to: the nearest point of its bounds, and when the trace reaches it (its handle, or fraction 1) the hit is
// that point at kHitFraction with its handle. Then the trace against entities (the weapon def's +0x5cc damage, 7),
// and a hit (surface flag 0x10 clear, fraction not 1, a current entity): a temp entity at the hit, event 0xab for an
// entity with a client or +0x240 else 0xac, given the handle (+8), the normal as a byte direction (+4) and the weapon
// (+3). An entity with +0x29c takes the damage (mod 7), and the player then hears the sound, its camera shakes and
// the pad rumbles; else one not on the attacker's team is notified.
// The frame (0x2b4 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Weapon_MeleeTrace(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    uint32_t &eax = ctx.eax, &ecx = ctx.ecx, &edx = ctx.edx, &ebx = ctx.ebx, &esi = ctx.esi, &edi = ctx.edi;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x2b4; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x2C0;
    Ld(x[0], kRange);
    W32(s + 8, ebx);
    ebx = R32(frame + 8);  // the attacker
    W32(s + 4, esi);
    esi = eax;  // the melee: +0 aim, +0x24 eye
    eax = R32(ebx + 0x23C);
    Ld(x[3], esi);
    Ld(x[4], esi + 4);
    Ld(x[5], esi + 8);
    ecx = 0;
    const bool client = eax != 0;
    // the end: eye + aim * range
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] + F32(esi + 0x24);
    x[4].f[0] = x[4].f[0] * x[0].f[0];
    x[4].f[0] = x[4].f[0] + F32(esi + 0x28);
    x[5].f[0] = x[5].f[0] * x[0].f[0];
    x[5].f[0] = x[5].f[0] + F32(esi + 0x2C);
    W32(s, edi);
    ctx.esp = s;

    const uint32_t trace = s + 0x50, endpos = s + 0x50, normal = s + 0x60, fraction = s + 0x70, flags = s + 0x74;
    const uint32_t handle = s + 0x80, hit_location = s + 0x88;
    const uint32_t damage = s + 0x4C, temp = s + 0x2C, best = s + 0xF;
    W32(handle, ecx);
    W32(handle + 4, ecx);

    [&] {
        if (!client) {
            // the trace: end at s+0x30, start (the eye) at s+0x10 (16-byte vectors whose fourth lane is a copy of x)
            eax = R32(ebx + 0x224);
            Ld(x[1], esi + 0x2C);
            Ld(x[2], esi + 0x28);
            const uint32_t pass = eax;
            St(s + 0x1C, x[3]);
            St(s + 0x18, x[5]);
            St(s + 0x14, x[4]);
            St(s + 0x10, x[3]);
            x[0] = Load4(s + 0x10);
            eax = s + 0x30;
            Store4(s + 0x30, x[0]);
            Ld(x[0], esi + 0x24);
            ecx = s + 0x10;
            St(s + 0x1C, x[0]);
            St(s + 0x18, x[1]);
            St(s + 0x14, x[2]);
            St(s + 0x10, x[0]);
            x[0] = Load4(s + 0x10);
            edx = trace;
            Store4(s + 0x10, x[0]);
            GameCall(s, 0x00265F7D, kLocationalTrace, {trace, s + 0x10, s + 0x30, pass, kMeleeMask, kPriority, 0});
            ctx.esp = s;
            return;
        }

        // the search box: the attacker's bounds moved kBoxDistance along the aim, kBoxHalf wider each way
        Ld(x[1], kBoxDistance);
        eax = 0;
        x[1].u[1] = x[1].u[2] = x[1].u[3] = x[1].u[0];
        ecx = 0x80;
        edi = s + 0xC0;
        for (uint32_t i = 0; i < 0x80; i++) W32(s + 0xC0 + i * 4, 0);  // rep stosd
        edi = s + 0x2C0;
        ecx = 0;
        Ld(x[0], esi);
        Ld(x[2], esi + 8);
        Ld(x[6], esi + 4);
        St(s + 0x1C, x[0]);
        St(s + 0x10, x[0]);
        St(s + 0x18, x[2]);
        St(s + 0x14, x[6]);
        x[0] = Load4(s + 0x10);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] * x[1].f[i];
        Ld(x[1], kBoxHalf);
        St(s + 0x1C, x[1]);
        St(s + 0x18, x[1]);
        St(s + 0x14, x[1]);
        St(s + 0x10, x[1]);
        x[2] = Load4(s + 0x10);
        eax = ebx + 0x100;
        ecx = R32(eax);
        edx = R32(eax + 4);
        W32(s + 0x10, ecx);
        ecx = R32(eax + 8);
        W32(s + 0x14, edx);
        edx = R32(eax + 0xC);
        W32(s + 0x18, ecx);
        W32(s + 0x1C, edx);
        x[6] = Load4(s + 0x10);
        eax = ebx + 0x110;
        ecx = R32(eax);
        edx = R32(eax + 4);
        W32(s + 0x10, ecx);
        ecx = R32(eax + 8);
        x[1] = x[0];
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] - x[2].f[i];
        for (int i = 0; i < 4; i++) x[6].f[i] = x[6].f[i] + x[1].f[i];
        W32(s + 0x14, edx);
        edx = R32(eax + 0xC);
        W32(s + 0x18, ecx);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] + x[2].f[i];
        W32(s + 0x1C, edx);
        x[1] = Load4(s + 0x10);
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] + x[0].f[i];
        Ld(x[0], kPointDistance);
        Store4(s + 0xB0, x[1]);  // maxs
        // the point: eye + aim * kPointDistance, at s+0x30 (its fourth lane as the stack holds it)
        Ld(x[1], esi);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x24);
        St(s + 0x30, x[1]);
        Ld(x[1], esi + 4);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x28);
        St(s + 0x34, x[1]);
        Ld(x[1], esi + 8);
        x[1].f[0] = x[1].f[0] * x[0].f[0];
        x[1].f[0] = x[1].f[0] + F32(esi + 0x2C);
        eax = s + 0xB0;
        ecx = s + 0xA0;
        Store4(s + 0xA0, x[6]);  // mins
        St(s + 0x38, x[1]);
        GameCall(s, 0x00265E2A, kAreaEntities, {s + 0xC0, 0x80, 0x0200C000});
        edi = eax;  // the count
        ctx.esp = s;
        eax = 0;
        W32(s + 0x90, edi);
        bool found = false;
        if (int32_t(edi) > 0) {
            Ld(x[2], kReach);
            x[6] = Load4(s + 0x30);
            do {
                edx = R32(s + eax * 4 + 0xC0);
                ecx = edx & 0xFFF;
                if (int32_t(ecx) >= 0x540) continue;
                edx >>= 12;
                if (edx != R32(ecx * 8 + kEntityHandles + 4)) continue;
                edi = R32(ecx * 8 + kEntityHandles);
                [&] {
                    if (edi == 0) return;
                    ecx = R32(edi + 0x23C);
                    if (ecx == 0) {
                        ecx = R32(edi + 0x240);
                        if (ecx == 0) return;
                    }
                    if (ebx == edi) return;
                    // the squared distance from the point to the nearest point of the entity's bounds
                    x[1] = Load4(edi + 0x100);
                    x[0] = x[6];
                    for (int i = 0; i < 4; i++) x[0].f[i] = sse_max(x[0].f[i], x[1].f[i]);
                    x[1] = Load4(edi + 0x110);
                    for (int i = 0; i < 4; i++) x[0].f[i] = sse_min(x[0].f[i], x[1].f[i]);
                    x[1] = x[0];
                    x[0] = x[6];
                    for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[1].f[i];
                    for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] * x[0].f[i];
                    x[7] = x[0];
                    Store4(s + 0x30, x[1]);  // the nearest point
                    x[1] = x[0];
                    {
                        const X86Xmm a = x[1], b = x[0];
                        x[1].u[0] = a.u[2], x[1].u[1] = a.u[2], x[1].u[2] = b.u[2], x[1].u[3] = b.u[2];
                    }
                    {
                        const X86Xmm a = x[7], b = x[0];
                        x[7].u[0] = a.u[1], x[7].u[1] = a.u[1], x[7].u[2] = b.u[1], x[7].u[3] = b.u[1];
                    }
                    x[0].f[0] = x[0].f[0] + x[7].f[0];
                    x[0].f[0] = x[0].f[0] + x[1].f[0];
                    Store4(s + 0x10, x[0]);
                    x[0] = x[2];
                    x[0].f[0] = x[0].f[0] * x[2].f[0];
                    found = x[0].f[0] > F32(s + 0x10);  // comiss; jnbe
                }();
                if (found) break;
                edi = R32(s + 0x90);
            } while (++eax, int32_t(eax) < int32_t(edi));
        }

        if (!found) {
            // the trace: end at s+0x10, start (the eye) at s+0x30
            eax = R32(ebx + 0x224);
            Ld(x[1], esi + 0x2C);
            Ld(x[2], esi + 0x28);
            St(s + 0x3C, x[3]);
            St(s + 0x38, x[5]);
            St(s + 0x34, x[4]);
            St(s + 0x30, x[3]);
            x[0] = Load4(s + 0x30);
            const uint32_t pass = eax;
            ecx = s + 0x10;
            Store4(s + 0x10, x[0]);
            Ld(x[0], esi + 0x24);
            edx = s + 0x30;
            St(s + 0x3C, x[0]);
            St(s + 0x38, x[1]);
            St(s + 0x34, x[2]);
            St(s + 0x30, x[0]);
            x[0] = Load4(s + 0x30);
            eax = trace;
            Store4(s + 0x30, x[0]);
            GameCall(s, 0x00265F7D, kLocationalTrace, {trace, s + 0x30, s + 0x10, pass, kMeleeMask, kPriority, 0});
            ctx.esp = s;
            return;
        }

        // the trace to the entity's nearest point (s+0x30), start (the eye) at s+0x10
        eax = R32(ebx + 0x224);
        Ld(x[0], esi + 0x24);
        Ld(x[1], esi + 0x2C);
        Ld(x[2], esi + 0x28);
        const uint32_t pass = eax;
        ecx = s + 0x30;
        edx = s + 0x10;
        St(s + 0x1C, x[0]);
        St(s + 0x18, x[1]);
        St(s + 0x14, x[2]);
        St(s + 0x10, x[0]);
        x[0] = Load4(s + 0x10);
        eax = trace;
        Store4(s + 0x10, x[0]);
        GameCall(s, 0x002660C1, kLocationalTrace, {trace, s + 0x10, s + 0x30, pass, kMeleeMask, kPriority, 0});
        edi = R32(edi + 0x224);  // its handle
        eax = R32(handle);
        ctx.esp = s;
        if (eax != edi) {
            Ld(x[0], fraction);
            if (!UcomissLahf(eax, x[0].f[0], g(kOne))) return;
        }
        // reached: the hit is the nearest point, with the entity's handle
        Ld(x[0], kHitFraction);
        St(fraction, x[0]);
        Ld(x[0], s + 0x30);
        St(endpos, x[0]);
        Ld(x[0], s + 0x34);
        St(endpos + 4, x[0]);
        Ld(x[0], s + 0x38);
        W32(handle, edi);
        St(endpos + 8, x[0]);
    }();

    [&] {
        // the trace against entities: start (the eye) at s+0x30, the weapon's melee damage
        ecx = R8(ebx + 3);
        edx = R32(kWeaponDefs);
        eax = R32(edx + ecx * 4);
        eax = R32(eax + 0x5CC);
        Ld(x[0], esi + 0x24);
        Ld(x[1], esi + 0x2C);
        Ld(x[2], esi + 0x28);
        const uint32_t amount = eax;
        ecx = trace;
        edx = s + 0x30;
        St(s + 0x3C, x[0]);
        St(s + 0x38, x[1]);
        St(s + 0x34, x[2]);
        St(s + 0x30, x[0]);
        x[0] = Load4(s + 0x30);
        W32(damage, eax);
        Store4(s + 0x30, x[0]);
        GameCall(s, 0x00265FDB, kEntityTrace, {ebx, s + 0x30, trace, amount, 7});
        eax = (eax & 0xFFFFFF00u) | R8(flags);
        ctx.esp = s;
        if (eax & 0x10) return;
        Ld(x[0], fraction);
        if (UcomissLahf(eax, x[0].f[0], g(kOne))) return;  // no hit
        ecx = R32(handle);
        eax = ecx & 0xFFF;
        if (int32_t(eax) >= 0x540) return;
        edx = R32(eax * 8 + kEntityHandles + 4);
        ecx >>= 12;
        if (ecx != edx) return;
        edi = R32(eax * 8 + kEntityHandles);  // the entity hit
        if (edi == 0) return;

        // the hit's temp entity: the handle, the normal as a byte direction, the weapon
        uint32_t event;
        eax = R32(edi + 0x23C);
        if (eax == 0) eax = R32(edi + 0x240);
        if (eax != 0) {
            event = 0xAB;
            ecx = endpos;
        } else {
            event = 0xAC;
            eax = endpos;
        }
        GameCall(s, 0x00266139, kTempEntity, {endpos, event});
        edx = R32(handle);
        x[1] = X86Xmm{};
        Ld(x[2], normal + 8);
        Ld(x[3], normal);
        Ld(x[4], normal + 4);
        ctx.esp = s;
        W32(eax + 8, edx);
        W32(temp, eax);
        W8(best, 0);
        ecx &= 0xFFFFFF00u;
        edx = kByteDirs + 8;
        do {
            Ld(x[0], edx - 4);
            Ld(x[5], edx - 8);
            x[5].f[0] = x[5].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] * x[4].f[0];
            x[0].f[0] = x[0].f[0] + x[5].f[0];
            x[5] = x[2];
            x[5].f[0] = x[5].f[0] * F32(edx);
            x[0].f[0] = x[0].f[0] + x[5].f[0];
            if (x[0].f[0] > x[1].f[0]) {  // comiss; jbe
                eax = R32(temp);
                x[1] = x[0];
                W8(best, uint8_t(ecx));
            }
            ecx = (ecx & 0xFFFFFF00u) | uint8_t(ecx + 1);
            edx += 0xC;
        } while (uint8_t(ecx) < 0xA2);
        ecx = (ecx & 0xFFFFFF00u) | R8(best);
        W8(eax + 4, uint8_t(ecx));
        edx = (edx & 0xFFFFFF00u) | R8(ebx + 3);
        W8(eax + 3, uint8_t(edx));
        eax = R32(handle);
        if (eax == 0) return;

        eax = R32(edi + 0x29C);
        if (eax == 0) {
            // no damage: a notify, unless on the attacker's team
            ecx = R32(ebx + 0x244);
            if (ecx != 0) {
                eax = R32(edi + 0x244);
                if (eax != 0) {
                    ecx = R32(ecx + 4);
                    if (ecx == R32(eax + 4)) return;
                }
            }
            edx = R32(ebx + 0x224);
            eax = temp;
            ecx = damage;
            W32(temp, edx);
            edx = R32(kNotifyString);
            W32(damage, 0);
            GameCall(s, 0x0026621A, kNotify, {edi, edx, damage, temp});
            return;
        }

        // the damage: the weapon's plus rand % 5
        GameCall(s, 0x00266226, kRand, {});
        ctx.esp = s;
        {
            const int32_t r = int32_t(eax);
            ecx = 5;
            eax = uint32_t(r / 5);
            edx = uint32_t(r % 5);
        }
        eax = R32(damage);
        eax += edx;
        edx = R32(hit_location);
        {
            const uint32_t amount = eax, location = edx;
            eax = trace;
            GameCall(s, 0x00266250, kDamage, {edi, ebx, ebx, esi, amount, 0, 7, location, 0xFFFFFFFFu});
        }
        eax = R32(kLevel);
        ecx = R32(eax + 4);
        ctx.esp = s;
        if (edi != ecx) return;

        // the player: the sound, the camera shake and the rumble
        ecx = temp;
        GameCall(s, 0x00266271, kStringFromText, {kSoundName});
        eax = R32(edi + 0x224);
        edx = R32(kGameImport);
        ecx = temp;
        GameCall(s, 0x0026628E, R32(edx + 0x4E4), {eax, temp, 0x3E99999Au});
        ctx.esp = s;
        ecx = temp;
        GameCall(s, 0x0026629A, kStringRelease, {});
        ctx.esp = s;
        edi = R32(edi + 0x244);
        eax = R32(edi);
        Ld(x[0], eax + 0x140);
        St(s + 0x10, x[0]);
        Ld(x[0], eax + 0x144);
        St(s + 0x14, x[0]);
        Ld(x[0], eax + 0x148);
        St(s + 0x18, x[0]);
        Ld(x[0], kShakeScale);
        eax = s + 0x10;
        GameCall(s, 0x002662E7, kStartShakeCamera, {0x1F4, 0x447A0000});
        eax = R32(kRumbleManager);
        ctx.esp = s;
        if (eax == 0) return;
        esi = s + 0x50;
        GameCall(s, 0x00266300, kRumbleInit, {});
        ctx.esp = s;
        ecx = R32(kRumbleManager);
        Ld(x[0], kHitFraction);
        x[1] = X86Xmm{};
        Ld(x[2], kShakeScale);
        eax = (eax & 0xFFFFFF00u) | 1;
        W8(s + 0x50, 1);
        W8(s + 0x70, 1);
        St(s + 0x58, x[0]);
        Ld(x[0], kRumbleValue);
        const uint32_t manager = ecx;
        ecx = s + 0x50;
        St(s + 0x60, x[0]);
        St(s + 0x54, x[1]);
        St(s + 0x78, x[2]);
        St(s + 0x74, x[1]);
        St(s + 0x80, x[0]);
        St(s + 0x7C, x[1]);
        St(s + 0x84, x[1]);
        eax = s + 0x4C;
        GameCall(s, 0x0026637E, kRumbleStart, {manager, s + 0x4C, 0x3F800000});
        eax = esi;
        GameCall(s, 0x00266385, kRumbleDestroy, {});
        ctx.esp = s;
    }();

    ctx.edi = R32(s);
    ctx.esi = R32(s + 4);
    ctx.ebx = R32(s + 8);
    ctx.ebp = R32(frame);
    ctx.esp = entry;
}

}  // namespace decomp

// the attacker on the stack, the melee in eax
DECOMP_FUNC(00265C10) {
    decomp::Weapon_MeleeTrace(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
