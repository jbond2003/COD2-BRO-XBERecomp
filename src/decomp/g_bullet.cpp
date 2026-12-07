// A bullet's path through the world, with its impacts and tracers (Bullet_Trace_r): a point trace from start to end,
// the impact effect where it hit (or a tracer when the surface takes none or the target is on the shooter's team), then
// on through a surface the bullet goes through, or on from an entity it passes (a vehicle's rider, a teammate, a thin
// entity hit from the side) by calling itself.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kBulletTrace_r = 0x0026F0A0;      // this function: its recursion goes through the game's entry
constexpr uint32_t kLocationalTrace = 0x002600C0;    // G_LocationalTrace(results, start, end, pass, mask, priority, a7)
constexpr uint32_t kVectorNormalize = 0x00297770;    // VectorNormalize (v in esi)
constexpr uint32_t kBullet = 0x0028A370;             // CG_Bullet(end, surface type; normal in eax, cent in ecx, weapon in edi)
constexpr uint32_t kMaybeSpawnTracer = 0x0027AB40;   // CG_MaybeSpawnTracer(start, end; weapon in esi)
constexpr uint32_t kEntityHandles = 0x0097A968;      // {entity, its handle's upper bits} per entity number (0x540)
constexpr uint32_t kBulletMask = 0x0280E031;         // the contents a bullet stops at
constexpr uint32_t kPriorityPlayer = 0x008DA6F0;     // the hit location priorities: weapon def +0x6d0 clear
constexpr uint32_t kPriorityOther = 0x008DA704;      // and set
constexpr uint32_t kOne = 0x0083EB20;                // 1.0
constexpr uint32_t kMinusTwo = 0x0083EC5C;           // -2.0, the reflection
constexpr uint32_t kMinCos = 0x0083EC68;             // 0.125: the least -cos of the angle a bullet goes through at
constexpr uint32_t kStep = 0x0083EC24;               // 0.25: how far past the surface it goes on (over that cos)
constexpr uint32_t kSideDistance = 0x0083ED78;       // 8.0: the least sideways offset an entity is passed at

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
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

// Bullet_Trace_r(pass, cent, start, end, a4, depth, bullet, a7, a8): the shooter's centity, start (moved along as the
// bullet goes through surfaces), end; bullet +0x3c its weapon def (+0 the weapon number, +0x6d0 which hit location
// priorities), +0 and +4 the shot's forward x and y; a4 and a7 handed down; a8 handed to the trace, cleared past the
// first surface. Up to depth 12, in a loop:
// - G_LocationalTrace (results at s+0x30: end position, +0x10 normal, +0x20 fraction, +0x24 surface flags, +0x28 its
//   bit 0x10 the surface lets bullets through, +0x30 the entity's handle); the entity hit, when its handle is current.
// - A hit (fraction under 1): its direction reflected about the normal (s+0x24; nothing reads it after). Surface flag
//   4 (no impact), or the entity's team (+0x244, +4) the shooter's (cent +0x240 set, its +0x244): a tracer from start
//   to the hit. Else CG_Bullet at the hit with the surface type (flags bits 20-24; 7 for an entity with +0x29c set that
//   has +0x23c, or a team with surface flags 0). A miss: a tracer from start to end.
// - Bit 0x10 of the result: start is set past the surface (0.25 / -cos along the shot, the hit itself when the shot
//   grazes it, -cos under 0.125), depth one more, a8 cleared, and again.
// - Else an entity hit with +0x29c set is passed by calling itself from the hit with its +0x224 as the pass number:
//   the shooter's vehicle (cent +0x240 set, its +0x3cc pointing at the entity), a teammate, or one whose +0x23c (its
//   origin) is more than 8 units to the side of the shot.
// The frame (0x104 bytes, aligned) and its locals, the calls and their registers are the game's, as are the
// registers it leaves
void Bullet_Trace_r(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    X86Xmm* x = ctx.xmm;
    uint32_t &eax = ctx.eax, &ecx = ctx.ecx, &edx = ctx.edx, &ebx = ctx.ebx, &esi = ctx.esi, &edi = ctx.edi;
    // push ebp; mov ebp, esp; and esp, -16; sub esp, 0x104; push ebx; push esi; push edi
    const uint32_t frame = entry - 4;
    W32(frame, ctx.ebp);
    ctx.ebp = frame;
    const uint32_t s = (frame & ~15u) - 0x110;
    auto arg = [&](uint32_t i) { return R32(frame + 8 + i * 4); };
    W32(s + 8, ebx);
    ebx = arg(2);  // start
    W32(s + 4, esi);
    W32(s, edi);
    ctx.esp = s;

    // the trace results and the entity hit
    const uint32_t trace = s + 0x30, endpos = s + 0x30, normal = s + 0x40, fraction = s + 0x50, flags = s + 0x54;
    const uint32_t hit_ent = s + 0x14;

    bool too_deep = false;
    for (;;) {
        ecx = arg(5);
        eax = 0;
        W32(s + 0x60, 0);
        W32(s + 0x64, 0);
        if (int32_t(ecx) > 12) {
            too_deep = true;
            break;
        }

        // the trace: end at s+0x100, start at s+0xc0 (16-byte vectors whose fourth lane is a copy of x)
        esi = arg(6);
        ecx = R32(esi + 0x3C);
        eax = R32(ecx + 0x6D0) != 0 ? kPriorityOther : kPriorityPlayer;
        edx = arg(8);
        edi = arg(3);
        Ld(x[0], edi);
        Ld(x[1], edi + 8);
        Ld(x[2], edi + 4);
        const uint32_t priority = eax;
        St(s + 0x8C, x[0]);
        St(s + 0x80, x[0]);
        eax = arg(0);
        St(s + 0x88, x[1]);
        Ld(x[1], ebx + 8);
        St(s + 0x84, x[2]);
        x[0] = Load4(s + 0x80);
        Ld(x[2], ebx + 4);
        ecx = s + 0x100;
        Store4(s + 0x100, x[0]);
        Ld(x[0], ebx);
        edx = s + 0xC0;
        St(s + 0xAC, x[0]);
        St(s + 0xA8, x[1]);
        St(s + 0xA4, x[2]);
        St(s + 0xA0, x[0]);
        x[0] = Load4(s + 0xA0);
        eax = trace;
        Store4(s + 0xC0, x[0]);
        GameCall(s, 0x0026F18F, kLocationalTrace, {trace, s + 0xC0, s + 0x100, arg(0), kBulletMask, priority, arg(8)});
        ecx = R32(s + 0x60);
        eax = ecx & 0xFFF;
        ctx.esp = s;
        W32(hit_ent, 0);
        if (int32_t(eax) < 0x540) {
            edx = R32(eax * 8 + kEntityHandles + 4);
            ecx >>= 12;
            if (ecx == edx) {
                ecx = R32(eax * 8 + kEntityHandles);
                W32(hit_ent, ecx);
            }
        }

        x[0].f[0] = g(kOne);  // comiss 1.0, fraction
        const bool hit = x[0].f[0] > F32(fraction);
        Ld(x[0], edi);
        bool tracer;  // a tracer from start to the hit (else the impact)
        if (hit) {
            // the shot's direction, normalized, reflected about the normal
            x[0].f[0] = x[0].f[0] - F32(ebx);
            St(s + 0x24, x[0]);
            Ld(x[0], edi + 4);
            x[0].f[0] = x[0].f[0] - F32(ebx + 4);
            St(s + 0x28, x[0]);
            Ld(x[0], edi + 8);
            x[0].f[0] = x[0].f[0] - F32(ebx + 8);
            esi = s + 0x24;
            St(s + 0x2C, x[0]);
            GameCall(s, 0x0026F20F, kVectorNormalize, {});
            ctx.esp = s;
            Ld(x[6], normal + 8);
            Ld(x[1], s + 0x2C);
            Ld(x[5], normal + 4);
            Ld(x[2], s + 0x28);
            Ld(x[4], normal);
            eax = R32(flags);
            x[0] = x[6];
            x[3] = x[5];
            x[0].f[0] = x[0].f[0] * x[1].f[0];
            x[3].f[0] = x[3].f[0] * x[2].f[0];
            x[0].f[0] = x[0].f[0] + x[3].f[0];
            Ld(x[3], s + 0x24);
            x[7] = x[4];
            x[7].f[0] = x[7].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] + x[7].f[0];
            x[0].f[0] = x[0].f[0] * g(kMinusTwo);
            x[4].f[0] = x[4].f[0] * x[0].f[0];
            x[5].f[0] = x[5].f[0] * x[0].f[0];
            x[6].f[0] = x[6].f[0] * x[0].f[0];
            x[4].f[0] = x[4].f[0] + x[3].f[0];
            x[5].f[0] = x[5].f[0] + x[2].f[0];
            x[6].f[0] = x[6].f[0] + x[1].f[0];
            St(s + 0x24, x[4]);
            St(s + 0x28, x[5]);
            St(s + 0x2C, x[6]);
            tracer = (eax & 4) != 0;  // no impact
            if (!tracer) {
                edx = R32(hit_ent);
                if (edx != 0) {
                    ecx = R32(edx + 0x244);
                    if (ecx != 0) {
                        esi = arg(1);
                        if (R32(esi + 0x240) != 0) {
                            edx = R32(esi + 0x244);
                            esi = R32(ecx + 4);
                            tracer = esi == R32(edx + 4);  // the shooter's team
                            edx = R32(hit_ent);
                        }
                    }
                    if (!tracer) {
                        esi = R32(edx + 0x23C);
                        if (esi != 0 || (ecx != 0 && eax == 0)) {
                            ecx = R32(edx + 0x29C);
                            if (ecx != 0) {
                                eax = 0x700000;
                                W32(flags, eax);
                            }
                        }
                    }
                }
            }
            if (!tracer) {
                // the impact: CG_Bullet(end position, surface type)
                eax = uint32_t(int32_t(eax) >> 20) & 0x1F;
                const uint32_t surface = eax;
                eax = arg(6);
                ecx = R32(eax + 0x3C);
                edi = R32(ecx);
                ecx = arg(1);
                edx = endpos;
                eax = normal;
                GameCall(s, 0x0026F2FF, kBullet, {endpos, surface});
                edi = arg(3);
            } else {
                // start at s+0xf0
                Ld(x[0], ebx);
                Ld(x[1], ebx + 8);
                Ld(x[2], ebx + 4);
                eax = arg(6);
                ecx = R32(eax + 0x3C);
                St(s + 0xBC, x[0]);
                St(s + 0xB8, x[1]);
                St(s + 0xB4, x[2]);
                St(s + 0xB0, x[0]);
                x[0] = Load4(s + 0xB0);
                Store4(s + 0xF0, x[0]);
                edx = endpos;
                eax = s + 0xF0;
            }
        } else {
            // a miss: end at s+0xd0, start at s+0xe0
            tracer = true;
            Ld(x[1], edi + 8);
            Ld(x[2], edi + 4);
            ecx = R32(esi + 0x3C);
            St(s + 0x7C, x[0]);
            St(s + 0x70, x[0]);
            St(s + 0x78, x[1]);
            Ld(x[1], ebx + 8);
            St(s + 0x74, x[2]);
            x[0] = Load4(s + 0x70);
            Ld(x[2], ebx + 4);
            Store4(s + 0xD0, x[0]);
            Ld(x[0], ebx);
            St(s + 0x9C, x[0]);
            St(s + 0x98, x[1]);
            St(s + 0x94, x[2]);
            St(s + 0x90, x[0]);
            x[0] = Load4(s + 0x90);
            Store4(s + 0xE0, x[0]);
            edx = s + 0xD0;
            eax = s + 0xE0;
        }
        if (tracer) {
            esi = R32(ecx);  // the weapon number
            GameCall(s, 0x0026F3EA, kMaybeSpawnTracer, {eax, edx});
        }
        eax = (eax & 0xFFFFFF00u) | title_global<uint8_t>(trace + 0x28);
        ctx.esp = s;
        if (!(eax & 0x10)) break;

        // through the surface: start just past it, along the shot
        Ld(x[0], edi);
        x[0].f[0] = x[0].f[0] - F32(ebx);
        St(s + 0x18, x[0]);
        Ld(x[0], edi + 4);
        x[0].f[0] = x[0].f[0] - F32(ebx + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], edi + 8);
        x[0].f[0] = x[0].f[0] - F32(ebx + 8);
        esi = s + 0x18;
        St(s + 0x20, x[0]);
        GameCall(s, 0x0026F430, kVectorNormalize, {});
        ctx.esp = s;
        Ld(x[3], s + 0x20);
        Ld(x[0], normal + 8);
        Ld(x[4], s + 0x1C);
        Ld(x[1], normal + 4);
        Ld(x[5], s + 0x18);
        x[2] = X86Xmm{};
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        Ld(x[1], normal);
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[0].f[0] = x[0].f[0] + x[1].f[0];
        x[1] = x[2];
        x[1].f[0] = x[1].f[0] - x[0].f[0];  // -cos
        if (x[1].f[0] >= g(kMinCos)) {  // comiss; jb (below or unordered) takes 0
            Ld(x[0], kStep);
            x[0].f[0] = x[0].f[0] / x[1].f[0];
        } else {
            x[0] = x[2];
        }
        eax = arg(5);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[5].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos);
        St(ebx, x[1]);
        x[1] = x[0];
        x[1].f[0] = x[1].f[0] * x[4].f[0];
        x[1].f[0] = x[1].f[0] + F32(endpos + 4);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] + F32(endpos + 8);
        eax++;
        St(ebx + 4, x[1]);
        St(ebx + 8, x[0]);
        St(frame + 0x28, x[2]);  // a8 = 0
        W32(frame + 0x1C, eax);  // depth + 1
    }

    // past an entity: Bullet_Trace_r again from the hit
    if (!too_deep) [&] {
        ebx = R32(hit_ent);
        if (ebx == 0) return;
        eax = R32(ebx + 0x29C);
        if (eax == 0) return;
        eax = arg(1);
        edx = R32(eax + 0x240);
        bool pass = false;
        if (edx != 0) {
            ecx = R32(eax + 0x3CC);
            if (ecx != 0 && R32(ecx) == ebx) {
                // the shooter's vehicle
                edx = arg(4);
                ecx = s + 0x18;
                pass = true;
            }
        }
        if (!pass) {
            ecx = R32(ebx + 0x244);
            if (ecx != 0 && edx != 0) {
                edx = R32(eax + 0x244);
                ecx = R32(ecx + 4);
                pass = ecx == R32(edx + 4);  // a teammate
            }
            if (!pass) {
                // one the shot passes to the side of: |side . (hit - its origin)| over 8, side = (fwd.y, -fwd.x, 0)
                eax = R32(ebx + 0x23C);
                if (eax == 0) return;
                Ld(x[0], endpos);
                x[0].f[0] = x[0].f[0] - F32(eax);
                St(s + 0x24, x[0]);
                Ld(x[0], endpos + 4);
                x[0].f[0] = x[0].f[0] - F32(eax + 4);
                St(s + 0x28, x[0]);
                Ld(x[0], endpos + 8);
                x[0].f[0] = x[0].f[0] - F32(eax + 8);
                eax = arg(6);
                St(s + 0x2C, x[0]);
                Ld(x[0], eax + 4);
                St(s + 0x18, x[0]);
                x[0] = X86Xmm{};
                x[1] = x[0];
                x[1].f[0] = x[1].f[0] - F32(eax);
                esi = s + 0x18;
                St(s + 0x1C, x[1]);
                St(s + 0x20, x[0]);
                GameCall(s, 0x0026F5BF, kVectorNormalize, {});
                ctx.esp = s;
                Ld(x[0], s + 0x20);
                x[0].f[0] = x[0].f[0] * F32(s + 0x2C);
                Ld(x[1], s + 0x1C);
                x[1].f[0] = x[1].f[0] * F32(s + 0x28);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                Ld(x[1], s + 0x18);
                x[1].f[0] = x[1].f[0] * F32(s + 0x24);
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                St(s + 0x14, x[0]);
                eax = R32(s + 0x14) & 0x7FFFFFFF;
                W32(s + 0x14, eax);
                Ld(x[0], s + 0x14);
                if (!(x[0].f[0] > g(kSideDistance))) return;  // comiss; jbe
            }
            eax = arg(1);
            ecx = arg(4);
            edx = s + 0x18;
        }
        // from the hit (s+0x18), the entity's +0x224 as the pass number
        Ld(x[0], endpos);
        ebx = R32(ebx + 0x224);
        St(s + 0x18, x[0]);
        Ld(x[0], endpos + 4);
        St(s + 0x1C, x[0]);
        Ld(x[0], endpos + 8);
        St(s + 0x20, x[0]);
        GameCall(s, 0x0026F65A, kBulletTrace_r,
                 {ebx, eax, s + 0x18, edi, arg(4), arg(5) + 1, arg(6), arg(7), 0});
        ctx.esp = s;
    }();

    ctx.edi = R32(s);
    ctx.esi = R32(s + 4);
    ctx.ebx = R32(s + 8);
    ctx.ebp = R32(frame);
    ctx.esp = entry;
}

}  // namespace decomp

// pass, cent, start, end, a4, depth, bullet, a7, a8 on the stack
DECOMP_FUNC(0026F0A0) {
    decomp::Bullet_Trace_r(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
