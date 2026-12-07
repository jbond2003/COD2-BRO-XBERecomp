// The server game's movers: G_TryPushingEntity, an entity pushed by a moving and turning pusher (a vehicle), tried at
// its moved and turned place, then in shells of 4 units around it, else left where it was.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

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

}  // namespace decomp

// the move in eax; the entity, the pusher and its amove on the stack
DECOMP_FUNC(00267020) {
    using decomp::Arg;
    ctx.eax = decomp::G_TryPushingEntity(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

