// game / bg_pmove: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include <utility>
#include "decomp/regs.h"

// ---- from bg_misc.cpp ----
// Shared player code of the game module: weapon lookups and ammo, the player's inventory slots, the pmove helpers
// (pm at 0x0092eff4, its player state first), player events, the player state copied into its entity state, the move
// scale, weapon spread and a trajectory's position and velocity.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kGravity = 0x0094D450;       // g_gravity's value

// the case of a jump table the game's code takes for an index: the target address in the table
uint32_t JumpTarget(uint32_t table, uint32_t index) { return title_global<uint32_t>(table + index * 4); }
}  // namespace

// a trajectory's position at time into result, by its type (+0; the game's jump table): the stationary ones (0, 1, 8)
// and unknown types their base (+0xc; an unknown one zero), the linear ones base + delta (+0x18) * t (3 stops at the
// end), the sine one base + delta * sin(cycle), the gravity ones linear less gravity (times 1, +0x0083066c or, with t
// once, +0x0083eca0) * t^2 / 2 on z, and two that accelerate (9) or decelerate (10) along the delta's direction at its
// length per duration until the end (start +4, duration +8; t in seconds). Like the game's code it leaves eax, ecx,
// edx and the SSE registers as its branch leaves them, and writes its frame (ebp pushed, esp aligned to 16 less 0x20)
void BG_EvaluateTrajectory(uint32_t tr, int32_t time, uint32_t result) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry_esp = ctx.esp;
    const uint32_t frame = ((entry_esp - 4) & ~15u) - 0x20;
    at<uint32_t>(entry_esp - 4, 0) = ctx.ebp;
    at<uint32_t>(frame, 0) = ctx.esi;
    const uint32_t type = at<uint32_t>(tr, 0);
    ctx.ecx = type;
    const uint32_t target = type > 10 ? 0x002D66C0 : JumpTarget(0x002D66D8, type);
    const auto low = [&](int reg, float v) {  // a movss load: the low lane set, the others cleared
        ctx.xmm[reg].f[0] = v;
        ctx.xmm[reg].u[1] = ctx.xmm[reg].u[2] = ctx.xmm[reg].u[3] = 0;
    };
    const auto seconds = [&](uint32_t elapsed) { return float(Wrap(elapsed)) * g(0x0083EB4C); };
    // result = base + delta * t, one SSE operation at a time
    const auto linear = [&](float t) {
        float v = 0.0f;
        for (uint32_t i = 0; i < 12; i += 4) {
            v = at<float>(tr, 0x18 + i);
            v = v * t;
            v = v + at<float>(tr, 0xC + i);
            at<float>(result, i) = v;
        }
        low(1, v);
    };
    switch (target) {
    case 0x002D62DE:  // stationary: the base, word by word
        ctx.eax = at<uint32_t>(tr, 0xC);
        at<uint32_t>(result, 0) = ctx.eax;
        ctx.ecx = at<uint32_t>(tr, 0x10);
        at<uint32_t>(result, 4) = ctx.ecx;
        ctx.edx = at<uint32_t>(tr, 0x14);
        at<uint32_t>(result, 8) = ctx.edx;
        return;
    case 0x002D62F4: {  // linear
        ctx.eax = uint32_t(time) - at<uint32_t>(tr, 4);
        const float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        linear(t);
        return;
    }
    case 0x002D633E: {  // linear until the end
        const uint32_t start = at<uint32_t>(tr, 4);
        const uint32_t end = at<uint32_t>(tr, 8) + start;
        ctx.edx = start, ctx.ecx = end;
        ctx.xmm[1] = X86Xmm{};
        const int32_t at_time = time > Wrap(end) ? Wrap(end) : time;
        ctx.eax = uint32_t(at_time) - start;
        float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        if (0.0f > t) {
            ctx.xmm[0] = ctx.xmm[1];
            t = ctx.xmm[0].f[0];
        }
        linear(t);
        return;
    }
    case 0x002D6305: {  // sine: the game keeps time - start in its frame (+0xc)
        ctx.eax = uint32_t(time) - at<uint32_t>(tr, 4);
        at<uint32_t>(frame, 0xC) = ctx.eax;
        double v = double(at<int32_t>(frame, 0xC));
        v = X87(v / double(at<int32_t>(tr, 8)));
        v = X87(v * double(g(0x0083EDAC)));
        v = std::sin(v);
        ctx.fsw &= uint16_t(~0x400u);
        for (uint32_t i = 0; i < 12; i += 4) {
            double c = X87(v * double(at<float>(tr, 0x18 + i)));
            c = X87(c + double(at<float>(tr, 0xC + i)));
            at<float>(result, i) = float(c);
        }
        return;
    }
    case 0x002D63A1:  // gravity
    case 0x002D63FB:  // gravity times +0x0083066c
    case 0x002D645A: {  // gravity times +0x0083eca0, t once
        const uint32_t start = at<uint32_t>(tr, 4);
        ctx.ecx = start;
        ctx.eax = uint32_t(time) - start;
        const float t = seconds(ctx.eax);
        ctx.xmm[0].f[0] = t;
        linear(t);
        float fall = g(kGravity);
        if (target == 0x002D63FB) fall = fall * g(0x0083066C);
        if (target == 0x002D645A) fall = fall * g(0x0083ECA0);
        else fall = fall * t;
        fall = fall * t;
        fall = fall * g(0x0083EB24);
        float z = at<float>(result, 8);
        z = z - fall;
        at<float>(result, 8) = z;
        low(0, z);
        low(1, fall);
        return;
    }
    case 0x002D64D2:    // accelerating
    case 0x002D65B6: {  // decelerating
        const bool accelerate = target == 0x002D64D2;
        // the speed: the delta's length (x87) over the duration in seconds
        const double z = at<float>(tr, 0x20);
        const uint32_t duration = at<uint32_t>(tr, 8);
        const double y = at<float>(tr, 0x1C);
        at<uint32_t>(frame, 8) = duration;
        const double x = at<float>(tr, 0x18);
        const uint32_t start = at<uint32_t>(tr, 4);
        const float dz = at<float>(tr, 0x20);
        double sum = X87(x * x);
        const uint32_t end = duration + start;
        const double yy = X87(y * y);
        const int32_t at_time = time > Wrap(end) ? Wrap(end) : time;
        const float t = seconds(uint32_t(at_time) - start);
        sum = X87(sum + yy);
        const double zz = X87(z * z);
        at<float>(frame, 0x18) = dz;
        const float dy = at<float>(tr, 0x1C);
        at<float>(frame, 0xC) = t;
        const float dx = at<float>(tr, 0x18);
        sum = X87(sum + zz);
        at<float>(frame, 0x1C) = dx;
        at<float>(frame, 0x14) = dy;
        at<float>(frame, 0x10) = dx;
        const double length = X87(std::sqrt(sum));
        const double secs = X87(double(at<int32_t>(frame, 8)) * double(g(0x0083EB4C)));
        at<float>(frame, 8) = float(X87(length / secs));
        // the direction into result (all 16 bytes) by Vec4Normalize of the frame's copy of the delta (+0x10)
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(frame, 0x10 + i * 4);
        low(1, dy);
        ctx.eax = frame + 0x10, ctx.ecx = start, ctx.edx = end;
        ctx.esi = result, ctx.ebp = entry_esp - 4, ctx.esp = frame;
        CallRet(accelerate ? 0x002D6562 : 0x002D6646, 0x002A3240, {});
        x87_pop(ctx);
        if (accelerate) {  // base + direction * speed * t^2 / 2
            const float t2 = at<float>(frame, 0xC);
            float s = at<float>(frame, 8);
            s = s * t2;
            s = s * t2;
            s = s * g(0x0083EB24);
            float v = 0.0f;
            for (uint32_t i = 0; i < 8; i += 4) {
                v = s * at<float>(result, i);
                v = v + at<float>(tr, 0xC + i);
                at<float>(result, i) = v;
            }
            float w = s * at<float>(result, 8);
            w = w + at<float>(tr, 0x14);
            at<float>(result, 8) = w;
            low(0, w);
            low(1, v);
        } else {  // base + delta * t + direction * speed * t^2 * +0x0083eb28
            const float t2 = at<float>(frame, 0xC);
            float px = at<float>(tr, 0x18);
            float pz = at<float>(tr, 0x20);
            float s = at<float>(frame, 8);
            s = s * t2;
            s = s * t2;
            s = s * g(0x0083EB28);
            px = px * t2;
            px = px + at<float>(tr, 0xC);
            float py = t2;
            py = py * at<float>(tr, 0x1C);
            py = py + at<float>(tr, 0x10);
            pz = pz * t2;
            pz = pz + at<float>(tr, 0x14);
            float v = s * at<float>(result, 0);
            v = v + px;
            at<float>(result, 0) = v;
            v = s * at<float>(result, 4);
            v = v + py;
            at<float>(result, 4) = v;
            float w = s * at<float>(result, 8);
            w = w + pz;
            at<float>(result, 8) = w;
            low(0, w);
            low(1, py);
            low(2, v);
            low(3, px);
            low(4, pz);
        }
        ctx.esi = at<uint32_t>(frame, 0), ctx.ebp = at<uint32_t>(entry_esp - 4, 0), ctx.esp = entry_esp;
        return;
    }
    default:  // an unknown type: zero
        ctx.xmm[0] = X86Xmm{};
        at<float>(result, 8) = 0.0f;
        at<float>(result, 4) = 0.0f;
        at<float>(result, 0) = 0.0f;
        return;
    }
}
}  // namespace

// the time in eax, the trajectory in edi, the result in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
static void BG_EvaluateTrajectory(X86Context& c) {
    Push(c, c.ebp);  // 002D62C0 push ebp
    c.ebp = c.esp;  // 002D62C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D62C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002D62C6 sub esp, 0x1C
    Push(c, c.esi);  // 002D62C9 push esi
    c.esi = c.ecx;  // 002D62CA mov esi, ecx
    c.ecx = R32(c.edi);  // 002D62CC mov ecx, [edi]
    if (c.ecx > 0xAu) goto loc_002D66C0;  // 002D62D1 jnbe 0x002D66C0
    switch (R32(c.ecx * 4 + 0x2D66D8u)) {  // 002D62D7 jmp [ecx*4+0x2D66D8]
    case 0x2D62DEu: goto loc_002D62DE;
    case 0x2D62F4u: goto loc_002D62F4;
    case 0x2D633Eu: goto loc_002D633E;
    case 0x2D6305u: goto loc_002D6305;
    case 0x2D63A1u: goto loc_002D63A1;
    case 0x2D63FBu: goto loc_002D63FB;
    case 0x2D645Au: goto loc_002D645A;
    case 0x2D64D2u: goto loc_002D64D2;
    case 0x2D65B6u: goto loc_002D65B6;
    default: return Jump(c, R32(c.ecx * 4 + 0x2D66D8u));
    }
loc_002D62DE:
    c.eax = R32(c.edi + 0xCu);  // 002D62DE mov eax, [edi+0x0C]
    W32(c.esi, c.eax);  // 002D62E1 mov [esi], eax
    c.ecx = R32(c.edi + 0x10u);  // 002D62E3 mov ecx, [edi+0x10]
    W32(c.esi + 0x4u, c.ecx);  // 002D62E6 mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x14u);  // 002D62E9 mov edx, [edi+0x14]
    W32(c.esi + 0x8u, c.edx);  // 002D62EC mov [esi+0x08], edx
    c.esi = Pop(c);  // 002D62EF pop esi
    c.esp = c.ebp;  // 002D62F0 mov esp, ebp
    c.ebp = Pop(c);  // 002D62F2 pop ebp
    return Ret(c);  // 002D62F3 ret
loc_002D62F4:
    c.eax = c.eax - R32(c.edi + 0x4u);  // 002D62F4 sub eax, [edi+0x04]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D62F7 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D62FB mulss xmm0, [0x0083EB4C]
    goto loc_002D6364;  // 002D6303 jmp 0x002D6364
loc_002D6305:
    c.eax = c.eax - R32(c.edi + 0x4u);  // 002D6305 sub eax, [edi+0x04]
    W32(c.esp + 0xCu, c.eax);  // 002D6308 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002D630C fild [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edi + 0x8u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002D6310 fidiv [edi+0x08]
    { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6313 fmul [0x0083EDAC]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 002D6319 fsin
    { double v = ST(c, 0); x87_push(c, v); }  // 002D631B fld st0
    { uint32_t ea = (uint32_t)(c.edi + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D631D fmul [edi+0x18]
    { uint32_t ea = (uint32_t)(c.edi + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D6320 fadd [edi+0x0C]
    FstpF(c, c.esi);  // 002D6323 fstp [esi]
    { double v = ST(c, 0); x87_push(c, v); }  // 002D6325 fld st0
    { uint32_t ea = (uint32_t)(c.edi + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6327 fmul [edi+0x1C]
    { uint32_t ea = (uint32_t)(c.edi + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D632A fadd [edi+0x10]
    FstpF(c, c.esi + 0x4u);  // 002D632D fstp [esi+0x04]
    { uint32_t ea = (uint32_t)(c.edi + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6330 fmul [edi+0x20]
    { uint32_t ea = (uint32_t)(c.edi + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 002D6333 fadd [edi+0x14]
    FstpF(c, c.esi + 0x8u);  // 002D6336 fstp [esi+0x08]
    c.esi = Pop(c);  // 002D6339 pop esi
    c.esp = c.ebp;  // 002D633A mov esp, ebp
    c.ebp = Pop(c);  // 002D633C pop ebp
    return Ret(c);  // 002D633D ret
loc_002D633E:
    c.edx = R32(c.edi + 0x4u);  // 002D633E mov edx, [edi+0x04]
    c.ecx = R32(c.edi + 0x8u);  // 002D6341 mov ecx, [edi+0x08]
    c.xmm[1] = X86Xmm{};  // 002D6344 xorps xmm1, xmm1
    c.ecx = c.ecx + c.edx;  // 002D6347 add ecx, edx
    if (int32_t(c.eax) > int32_t(c.ecx)) c.eax = c.ecx;  // 002D634B cmovnle eax, ecx
    c.eax = c.eax - c.edx;  // 002D634E sub eax, edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D6350 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D6354 mulss xmm0, [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002D6364;  // 002D635F jbe 0x002D6364
    c.xmm[0] = c.xmm[1];  // 002D6361 movaps xmm0, xmm1
loc_002D6364:
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 002D6364 movss xmm1, dword ptr [edi+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6369 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xCu);  // 002D636D addss xmm1, [edi+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 002D6372 movss [esi], xmm1
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D6376 movss xmm1, dword ptr [edi+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D637B mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D637F addss xmm1, [edi+0x10]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002D6384 movss [esi+0x04], xmm1
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D6389 movss xmm1, dword ptr [edi+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D638E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x14u);  // 002D6392 addss xmm1, [edi+0x14]
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002D6397 movss [esi+0x08], xmm1
    c.esi = Pop(c);  // 002D639C pop esi
    c.esp = c.ebp;  // 002D639D mov esp, ebp
    c.ebp = Pop(c);  // 002D639F pop ebp
    return Ret(c);  // 002D63A0 ret
loc_002D63A1:
    c.ecx = R32(c.edi + 0x4u);  // 002D63A1 mov ecx, [edi+0x04]
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 002D63A4 movss xmm1, dword ptr [edi+0x18]
    c.eax = c.eax - c.ecx;  // 002D63A9 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D63AB cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D63AF mulss xmm0, [0x0083EB4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D63B7 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xCu);  // 002D63BB addss xmm1, [edi+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 002D63C0 movss [esi], xmm1
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D63C4 movss xmm1, dword ptr [edi+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D63C9 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D63CD addss xmm1, [edi+0x10]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002D63D2 movss [esi+0x04], xmm1
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D63D7 movss xmm1, dword ptr [edi+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D63DC mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x14u);  // 002D63E0 addss xmm1, [edi+0x14]
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002D63E5 movss [esi+0x08], xmm1
    LoadSS(c, 1, R32(0x94D450u));  // 002D63EA movss xmm1, dword ptr [0x0094D450]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D63F2 mulss xmm1, xmm0
    goto loc_002D64B3;  // 002D63F6 jmp 0x002D64B3
loc_002D63FB:
    c.ecx = R32(c.edi + 0x4u);  // 002D63FB mov ecx, [edi+0x04]
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 002D63FE movss xmm1, dword ptr [edi+0x18]
    c.eax = c.eax - c.ecx;  // 002D6403 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D6405 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D6409 mulss xmm0, [0x0083EB4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6411 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xCu);  // 002D6415 addss xmm1, [edi+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 002D641A movss [esi], xmm1
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D641E movss xmm1, dword ptr [edi+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6423 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D6427 addss xmm1, [edi+0x10]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002D642C movss [esi+0x04], xmm1
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D6431 movss xmm1, dword ptr [edi+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6436 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x14u);  // 002D643A addss xmm1, [edi+0x14]
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002D643F movss [esi+0x08], xmm1
    LoadSS(c, 1, R32(0x94D450u));  // 002D6444 movss xmm1, dword ptr [0x0094D450]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83066Cu);  // 002D644C mulss xmm1, [0x0083066C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6454 mulss xmm1, xmm0
    goto loc_002D64B3;  // 002D6458 jmp 0x002D64B3
loc_002D645A:
    c.ecx = R32(c.edi + 0x4u);  // 002D645A mov ecx, [edi+0x04]
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 002D645D movss xmm1, dword ptr [edi+0x18]
    c.eax = c.eax - c.ecx;  // 002D6462 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D6464 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D6468 mulss xmm0, [0x0083EB4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6470 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xCu);  // 002D6474 addss xmm1, [edi+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 002D6479 movss [esi], xmm1
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D647D movss xmm1, dword ptr [edi+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6482 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D6486 addss xmm1, [edi+0x10]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002D648B movss [esi+0x04], xmm1
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D6490 movss xmm1, dword ptr [edi+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D6495 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x14u);  // 002D6499 addss xmm1, [edi+0x14]
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002D649E movss [esi+0x08], xmm1
    LoadSS(c, 1, R32(0x94D450u));  // 002D64A3 movss xmm1, dword ptr [0x0094D450]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ECA0u);  // 002D64AB mulss xmm1, [0x0083ECA0]
loc_002D64B3:
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002D64B3 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002D64B7 movss xmm0, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 002D64BC mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002D64C4 subss xmm0, xmm1
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002D64C8 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002D64CD pop esi
    c.esp = c.ebp;  // 002D64CE mov esp, ebp
    c.ebp = Pop(c);  // 002D64D0 pop ebp
    return Ret(c);  // 002D64D1 ret
loc_002D64D2:
    x87_push(c, double(F(c.edi + 0x20u)));  // 002D64D2 fld [edi+0x20]
    c.edx = R32(c.edi + 0x8u);  // 002D64D5 mov edx, [edi+0x08]
    x87_push(c, double(F(c.edi + 0x1Cu)));  // 002D64D8 fld [edi+0x1C]
    W32(c.esp + 0x8u, c.edx);  // 002D64DB mov [esp+0x08], edx
    x87_push(c, double(F(c.edi + 0x18u)));  // 002D64DF fld [edi+0x18]
    c.ecx = R32(c.edi + 0x4u);  // 002D64E2 mov ecx, [edi+0x04]
    { double v = ST(c, 0); x87_push(c, v); }  // 002D64E5 fld st0
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D64E7 movss xmm1, dword ptr [edi+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D64EC fmul st0, st1
    c.edx = c.edx + c.ecx;  // 002D64EE add edx, ecx
    { double v = ST(c, 2); x87_push(c, v); }  // 002D64F0 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D64F4 fmul st0, st3
    if (int32_t(c.eax) > int32_t(c.edx)) c.eax = c.edx;  // cmovnle eax, edx
    c.eax = c.eax - c.ecx;  // 002D64F9 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D64FB cvtsi2ss xmm0, eax
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002D64FF faddp st1, st0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D6501 mulss xmm0, [0x0083EB4C]
    { double v = ST(c, 3); x87_push(c, v); }  // 002D6509 fld st3
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D650B movss [esp+0x18], xmm1
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6511 fmul st0, st4
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D6513 movss xmm1, dword ptr [edi+0x1C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D6518 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002D651E movss xmm0, dword ptr [edi+0x18]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002D6523 faddp st1, st0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D6525 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002D652B movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D6531 movss [esp+0x10], xmm0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D6537 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D6539 movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 002D653E lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D6542 movaps [esp+0x10], xmm0
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 002D6547 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D6549 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D654B fstp st0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002D654D fild [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6551 fmul [0x0083EB4C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d / s)); x87_pop(c); }  // 002D6557 fdivp st1, st0
    FstpF(c, c.esp + 0x8u);  // 002D6559 fstp [esp+0x08]
    CallAt(c, 0x002A3240, 0x002D6562);  // 002D655D call 0x002A3240
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D6562 fstp st0
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002D6564 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002D656A movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002D6570 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002D6574 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 002D6578 mulss xmm0, [0x0083EB24]
    c.xmm[1] = c.xmm[0];  // 002D6580 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi);  // 002D6583 mulss xmm1, [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0xCu);  // 002D6587 addss xmm1, [edi+0x0C]
    W32(c.esi, c.xmm[1].u[0]);  // 002D658C movss [esi], xmm1
    c.xmm[1] = c.xmm[0];  // 002D6590 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x4u);  // 002D6593 mulss xmm1, [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D6598 addss xmm1, [edi+0x10]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002D659D movss [esi+0x04], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x8u);  // 002D65A2 mulss xmm0, [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x14u);  // 002D65A7 addss xmm0, [edi+0x14]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002D65AC movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002D65B1 pop esi
    c.esp = c.ebp;  // 002D65B2 mov esp, ebp
    c.ebp = Pop(c);  // 002D65B4 pop ebp
    return Ret(c);  // 002D65B5 ret
loc_002D65B6:
    x87_push(c, double(F(c.edi + 0x20u)));  // 002D65B6 fld [edi+0x20]
    c.edx = R32(c.edi + 0x8u);  // 002D65B9 mov edx, [edi+0x08]
    x87_push(c, double(F(c.edi + 0x1Cu)));  // 002D65BC fld [edi+0x1C]
    W32(c.esp + 0x8u, c.edx);  // 002D65BF mov [esp+0x08], edx
    x87_push(c, double(F(c.edi + 0x18u)));  // 002D65C3 fld [edi+0x18]
    c.ecx = R32(c.edi + 0x4u);  // 002D65C6 mov ecx, [edi+0x04]
    { double v = ST(c, 0); x87_push(c, v); }  // 002D65C9 fld st0
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002D65CB movss xmm1, dword ptr [edi+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D65D0 fmul st0, st1
    c.edx = c.edx + c.ecx;  // 002D65D2 add edx, ecx
    { double v = ST(c, 2); x87_push(c, v); }  // 002D65D4 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D65D8 fmul st0, st3
    if (int32_t(c.eax) > int32_t(c.edx)) c.eax = c.edx;  // cmovnle eax, edx
    c.eax = c.eax - c.ecx;  // 002D65DD sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D65DF cvtsi2ss xmm0, eax
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002D65E3 faddp st1, st0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002D65E5 mulss xmm0, [0x0083EB4C]
    { double v = ST(c, 3); x87_push(c, v); }  // 002D65ED fld st3
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D65EF movss [esp+0x18], xmm1
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D65F5 fmul st0, st4
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002D65F7 movss xmm1, dword ptr [edi+0x1C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D65FC movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002D6602 movss xmm0, dword ptr [edi+0x18]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002D6607 faddp st1, st0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D6609 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002D660F movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D6615 movss [esp+0x10], xmm0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002D661B fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D661D movaps xmm0, [esp+0x10]
    c.eax = c.esp + 0x10u;  // 002D6622 lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D6626 movaps [esp+0x10], xmm0
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 002D662B fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D662D fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D662F fstp st0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002D6631 fild [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002D6635 fmul [0x0083EB4C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d / s)); x87_pop(c); }  // 002D663B fdivp st1, st0
    FstpF(c, c.esp + 0x8u);  // 002D663D fstp [esp+0x08]
    CallAt(c, 0x002A3240, 0x002D6646);  // 002D6641 call 0x002A3240
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002D6646 fstp st0
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002D6648 movss xmm2, dword ptr [esp+0x0C]
    LoadSS(c, 3, R32(c.edi + 0x18u));  // 002D664E movss xmm3, dword ptr [edi+0x18]
    LoadSS(c, 4, R32(c.edi + 0x20u));  // 002D6653 movss xmm4, dword ptr [edi+0x20]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002D6658 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002D665E mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002D6662 mulss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB28u);  // 002D6666 mulss xmm0, [0x0083EB28]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002D666E mulss xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.edi + 0xCu);  // 002D6672 addss xmm3, [edi+0x0C]
    c.xmm[1] = c.xmm[2];  // 002D6677 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edi + 0x1Cu);  // 002D667A mulss xmm1, [edi+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edi + 0x10u);  // 002D667F addss xmm1, [edi+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002D6684 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(c.edi + 0x14u);  // 002D6688 addss xmm4, [edi+0x14]
    c.xmm[2] = c.xmm[0];  // 002D668D movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi);  // 002D6690 mulss xmm2, [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 002D6694 addss xmm2, xmm3
    W32(c.esi, c.xmm[2].u[0]);  // 002D6698 movss [esi], xmm2
    c.xmm[2] = c.xmm[0];  // 002D669C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x4u);  // 002D669F mulss xmm2, [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002D66A4 addss xmm2, xmm1
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 002D66A8 movss [esi+0x04], xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x8u);  // 002D66AD mulss xmm0, [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002D66B2 addss xmm0, xmm4
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002D66B6 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002D66BB pop esi
    c.esp = c.ebp;  // 002D66BC mov esp, ebp
    c.ebp = Pop(c);  // 002D66BE pop ebp
    return Ret(c);  // 002D66BF ret
loc_002D66C0:
    c.xmm[0] = X86Xmm{};  // 002D66C0 xorps xmm0, xmm0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002D66C3 movss [esi+0x08], xmm0
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002D66C8 movss [esi+0x04], xmm0
    W32(c.esi, c.xmm[0].u[0]);  // 002D66CD movss [esi], xmm0
    c.esi = Pop(c);  // 002D66D1 pop esi
    c.esp = c.ebp;  // 002D66D2 mov esp, ebp
    c.ebp = Pop(c);  // 002D66D4 pop ebp
    return Ret(c);  // 002D66D5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D62C0) { decomp::exact::BG_EvaluateTrajectory(ctx); }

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
constexpr uint32_t kSurfaceFlags = 0x0095FFE4;  // pml.groundTrace +0x24: the ground's surface flags
constexpr uint32_t kWeaponDef = 0x00960020;     // the current weapon's def
constexpr uint32_t kPmlMsec = 0x0095FFA8;       // pml.msec
constexpr uint32_t kWeaponDefs = 0x0095F4D8;    // bg_weaponDefs: the weapon defs' pointers
constexpr uint32_t kStartLegsAnim = 0x002AC7E0; // PM_StartLegsAnim(ecx anim)

uint32_t Pm() { return title_global<uint32_t>(kPm); }
uint32_t Ps() { return at<uint32_t>(Pm(), 0); }

// the ground's surface type (bits 20 to 24 of its flags), 0 when the flags carry 0x2000 (no surface sounds)
uint32_t SurfaceType() {
    const uint32_t flags = title_global<uint32_t>(kSurfaceFlags);
    if (flags & 0x2000) return 0;
    return uint32_t(int32_t(flags) >> 20) & 0x1F;
}

// an event with no parameter into the player state's four event slots (BG_AddPredictableEventToPlayerstate inlined)
void AddEvent(uint32_t ps, uint32_t event) {
    at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = event;
    at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = 0;
    at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
}

// the legs animation of a weapon held still: 0x17 when aiming down the sights (ps +0x88 above 0x0083ec18), else 0
uint32_t IdleLegsAnim(uint32_t ps) { return at<float>(ps, 0x88) > g(0x0083EC18) ? 0x17 : 0; }
}  // namespace

// how long the view takes to reach a height: 400 ms to the standing height (ps +0x420), to the crouched one (+0x424)
// 400 ms, or 200 with fast set, any other 200 ms
uint32_t PM_ViewHeightLerpTime(uint32_t ps, int32_t height, uint32_t fast) {
    if (height == at<int32_t>(ps, 0x420)) return 0x190;
    if (height == at<int32_t>(ps, 0x424)) return fast ? 0xC8 : 0x190;
    return 0xC8;
}

// the stance of the view height the player is heading for (ps +0xa8): 2 crouched, 1 standing, else 0
uint32_t PM_ViewHeightStance(uint32_t ps) {
    const int32_t target = at<int32_t>(ps, 0xA8);
    if (target == at<int32_t>(ps, 0x424)) return 2;
    return target == at<int32_t>(ps, 0x420) ? 1 : 0;
}

// the jump's event: 0x53 on a ladder (move flag 0x10), else the ground's surface type plus 0x46, 0 with no surface
uint32_t PM_JumpEventForSurface() {
    if (at<uint8_t>(Ps(), 0x2C) & 0x10) return 0x53;
    const uint32_t type = SurfaceType();
    return type ? type + 0x46 : 0;
}


// the player's ammo in the clip of a weapon (ps +0x280 at the def's clip index +0x5a0)
int32_t ClipAmmo(uint32_t ps, uint32_t weapon) {
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    return at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4);
}


// as PM_CancelWeaponState with the legs to the idle animation, and not at all (0) with move flag 0x20 and a weapon
// of class 3
uint32_t PM_CancelWeaponStateToIdle() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    if ((at<uint8_t>(ps, 0x2C) & 0x20) &&
        at<int32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4), 0x98) == 3)
        return 0;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (state == 0 || state == 1 || state == 2 || state == 5 || state == 7 || state == 9 || state == 8 ||
        state == 6 || state == 4)
        return 1;
    if (state == 3 || state == 0x0B) return 0;
    at<uint32_t>(ps, 0x34) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
    return 1;
}

// whether the prone feet fit with the body turned to yaw: the yaw moved back toward ps +0xa0 by the part of the turn
// (as a short angle) over 0x0083eed4, normalized to 0..360, and BG_CheckProneFeet (0x002dc6f0, 30 units) with the
// trace argument and an angle limit lerped between 0x0083eb3c and 0x0083ef1c by that part, on the x87
uint32_t PM_CheckProneTurn(uint32_t ps, float yaw, uint32_t trace) {
    const float full = g(0x0083EBCC);
    const float turn = (yaw - at<float>(ps, 0xA0)) * g(0x0083EBD8);
    float delta = float(uint32_t(sse_cvtt(turn)) & 0xFFFF) * g(0x0083EBD4);
    if (delta > g(0x0083EB60)) delta = delta - full;
    const float size = float(std::fabs(double(delta)));
    const float part = float(X87(double(size) / double(g(0x0083EED4))));
    const float rest = g(0x0083EB20) - part;
    const float back = rest * delta;
    float turned = yaw - back;
    if (0.0f > turned) {
        do turned = turned + full;
        while (0.0f > turned);
    } else if (turned >= full) {
        do turned = turned - full;
        while (turned >= full);
    }
    const double a = X87(double(rest) * double(g(0x0083EB3C)));
    const double b = X87(double(part) * double(g(0x0083EF1C)));
    const float limit = float(X87(a + b));
    return CallEax(0x002DC6F0, 0, {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, Bits(turned), ps + 0x4D8, ps + 0x4DC,
                                   ps + 0x4E0, trace, Bits(limit)});
}


// the breath event: out of breath (flag 0x20000) event 0x8c every 1.7 s (ps +0x44 the last), else ps +0x44 cleared
// 1.7 s after the last
void PM_UpdateStaminaBreathEvent() {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const int32_t last = at<int32_t>(ps, 0x44);
    if (at<uint32_t>(ps, 0x2C) & 0x20000) {
        if (Wrap(uint32_t(last) + 0x6A4) < at<int32_t>(pm, 0x04)) {
            AddEvent(ps, 0x8C);
            at<uint32_t>(at<uint32_t>(pm, 0), 0x44) = at<uint32_t>(pm, 0x04);
        }
        return;
    }
    if (last > 0 && Wrap(uint32_t(last) + 0x6A4) < at<int32_t>(pm, 0x04)) at<uint32_t>(ps, 0x44) = 0;
}

// walking: the velocity's length (on the x87) less 0x0083eb5c; at or below 0x0083eafc the velocity stopped, else the
// velocity (its four floats ps +0x10..+0x1c) normalized by its SSE length (rsqrtss and one Newton step with the
// constants 0x0082e660/0x0082e670; none when it is 0x0082e680) and scaled back to that speed
void PM_ReduceWalkSpeed() {
    if (!title_global<uint32_t>(0x0095FFAC)) return;
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const float x = at<float>(ps, 0x10), y = at<float>(ps, 0x14), z = at<float>(ps, 0x18);
    const double xx = X87(double(x) * double(x));
    const double yy = X87(double(y) * double(y));
    const double xy = X87(xx + yy);
    const double zz = X87(double(z) * double(z));
    const double length = X87(std::sqrt(X87(xy + zz)));
    const double reduced = X87(length - double(g(0x0083EB5C)));
    const float speed = float(reduced);
    if (!(double(g(0x0083EAFC)) < reduced) && !(reduced != reduced)) {
        at<float>(ps, 0x18) = 0.0f;
        at<float>(at<uint32_t>(pm, 0), 0x14) = 0.0f;
        at<float>(at<uint32_t>(pm, 0), 0x10) = 0.0f;
        return;
    }
    const float s0 = x * x, s1 = y * y, s2 = z * z;
    const float s01 = s0 + s1;
    const float sum = s01 + s2;
    float norm = sum;
    if (!(sum == g(0x0082E680) || sum != sum)) {
        const float r = 1.0f / std::sqrt(sum);
        const float a = sum * r;
        const float b = a * r;
        float c = g(0x0082E660) - b;
        c = c * a;
        norm = c * g(0x0082E670);
    }
    if (!(norm == g(0x0083EAFC))) {
        for (uint32_t i = 0; i < 4; i++) at<float>(ps, 0x10 + i * 4) = at<float>(ps, 0x10 + i * 4) / norm;
    }
    uint32_t now = at<uint32_t>(pm, 0);
    at<float>(now, 0x10) = speed * at<float>(now, 0x10);
    now = at<uint32_t>(pm, 0);
    at<float>(now, 0x14) = at<float>(now, 0x14) * speed;
    now = at<uint32_t>(pm, 0);
    at<float>(now, 0x18) = at<float>(now, 0x18) * speed;
}

// whether the player owns a weapon (its bit in ps +0x3f0)
bool Owns(uint32_t ps, uint32_t weapon) {
    return (at<uint32_t>(ps, 0x3F0 + uint32_t(int32_t(weapon) >> 5) * 4) & (1u << (weapon & 0x1F))) != 0;
}

// the start of an ADS raise (state 0xc, legs 0x13, event 0xa0, time def +0x678) or drop (state 0xd, legs 0x14, event
// 0xa1, time +0x67c): not when already in it, nor from the other for a def of class 8; the legs only for a living
// player with a weapon in the command (with the toggle bit flipped unless the def's type is 5)
void PM_BeginAdsChange(uint32_t state, uint32_t other, uint32_t time, uint32_t anim, uint32_t event) {
    const uint32_t pm = Pm();
    const uint32_t ps = at<uint32_t>(pm, 0);
    const uint32_t current = at<uint32_t>(ps, 0x84);
    if (current == other && at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 8) return;
    if (current == state) return;
    at<uint32_t>(ps, 0x84) = state;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(title_global<uint32_t>(kWeaponDef), time);
    const uint32_t now = at<uint32_t>(pm, 0);
    if (at<int32_t>(now, 0x24) < 4 && at<uint8_t>(pm, 0x0A)) {
        if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5)
            at<uint32_t>(now, 0x4EC) = anim;
        else
            at<uint32_t>(now, 0x4EC) = (~at<uint32_t>(now, 0x4EC) & 0x200) | anim;
    }
    AddEvent(at<uint32_t>(pm, 0), event);
}


// a weapon change from the current weapon to another (in range, owned unless none), not while already dropping,
// nor from an aimed (flag 0x20, or ps +0x88 above 0x0083ed50) class 3 weapon: delay cleared, state 2 (dropping),
// rechamber count cleared, move flag 0x400 when prone; from a held weapon still owned and not rechambering: to its
// alternate (def +0x718) event 0x9f, legs 0xf, the alternate's time +0x610 and its slot taken over; else, unless
// an empty weapon of def +0x6ec, event 0x9e and legs 9, and the drop time +0x608
void PM_BeginWeaponChange(int32_t from, int32_t to) {
    if (to < 0 || to > title_global<int32_t>(0x0095F4D4)) return;
    const uint32_t pm = Pm();
    if (to != 0 && !Owns(at<uint32_t>(pm, 0), uint32_t(to))) return;
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) == 2) return;
    if (at<int32_t>(title_global<uint32_t>(kWeaponDef), 0x98) == 3) {
        if (at<uint8_t>(ps, 0x2C) & 0x20) return;
        if (at<float>(ps, 0x88) > g(0x0083ED50)) return;
    }
    at<uint32_t>(ps, 0x38) = 0;
    bool plain = from == 0;
    if (!plain) {
        ps = at<uint32_t>(pm, 0);
        if (!CallReg(&X86Context::edx, uint32_t(from), 0x002A9890, {ps + 0x3F0}) || at<int32_t>(ps, 0x3C) > 0)
            plain = true;
    }
    if (plain) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 2;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x3C) = 0;
        return;
    }
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(from) * 4);
    const bool alternate = to != 0 && to == at<int32_t>(def, 0x718);
    const bool shown = !(at<uint32_t>(def, 0x6EC) && at<int32_t>(ps, 0x280 + at<uint32_t>(def, 0x5A0) * 4) == 0);
    at<uint32_t>(ps, 0x3C) = 0;
    if (alternate) {
        AddEvent(at<uint32_t>(pm, 0), 0x9F);
        CallReg(&X86Context::ecx, 0x0F, kStartLegsAnim, {});
    } else if (shown) {
        AddEvent(at<uint32_t>(pm, 0), 0x9E);
        CallReg(&X86Context::ecx, 0x09, kStartLegsAnim, {});
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 2;
    if (!alternate) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x608);
        return;
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(def, 0x610);
    const uint32_t now = at<uint32_t>(pm, 0);
    const uint32_t slot = CallReg(&X86Context::edi, now, 0x002B5400, {uint32_t(from), 1});
    if (slot) PM_SetSlotWeapon(uint32_t(to), now, slot);
}
// the weapon change's end (state 2): the weapon asked (pm +0xa) when owned, allowed (no 0x10 in ps +0x2c, no
// 0x100000 in ps +0xc0 without 0x400000) and in range, else none; the def set; the same weapon goes back to ready;
// from none a raise (state 1, def +0x60c long, ps +0x4f0 0x0083eb8c, torso 0xa); else the old one kept in ps +0x94
// (not for type 5), a raise with ADS dropped for a type 3, a quick one (def +0x614, legs 0x10) to its alternate
// (+0x718), else event 0x9d and def +0x60c; 1 when done, 0 in another state
uint32_t PM_FinishWeaponChange() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x84) != 2) return 0;
    uint32_t weapon = at<uint8_t>(pm, 0x0A);
    bool ok = false;
    if (!(at<uint8_t>(ps, 0x2C) & 0x10) && Owns(ps, weapon)) {
        const uint32_t flags = at<uint32_t>(ps, 0xC0);
        if ((!(flags & 0x100000) || (flags & 0x400000)) && int32_t(weapon) <= title_global<int32_t>(0x0095F4D4))
            ok = true;
    }
    if (!ok) weapon = 0;
    if (!Owns(ps, weapon)) weapon = 0;
    const uint32_t old = at<uint32_t>(ps, 0x80);
    at<uint32_t>(ps, 0x80) = weapon & 0xFF;
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    title_global<uint32_t>(kWeaponDef) = at<uint32_t>(defs, at<uint32_t>(at<uint32_t>(pm, 0), 0x80) * 4);
    if (old == weapon) {
        ps = at<uint32_t>(pm, 0);
        at<uint32_t>(ps, 0x84) = 0;
        if (at<int32_t>(ps, 0x24) < 4 && at<uint8_t>(pm, 0x0A) != 0) {
            if (at<uint32_t>(title_global<uint32_t>(kWeaponDef), 0x94) == 5) at<uint32_t>(ps, 0x4EC) = 0;
            else at<uint32_t>(ps, 0x4EC) = (~at<uint32_t>(ps, 0x4EC) & 0x200) | IdleLegsAnim(ps);
        }
        return 1;
    }
    if (old == 0) {
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 1;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = at<uint32_t>(at<uint32_t>(defs, weapon * 4), 0x60C);
        at<uint32_t>(at<uint32_t>(pm, 0), 0x4F0) = title_global<uint32_t>(0x0083EB8C);
        ps = at<uint32_t>(pm, 0);
        if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
        return 1;
    }
    const uint32_t from = at<uint32_t>(defs, old * 4);
    if (at<uint32_t>(from, 0x98) != 5) at<uint32_t>(at<uint32_t>(pm, 0), 0x94) = old;
    at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 1;
    ps = at<uint32_t>(pm, 0);
    if (at<uint8_t>(ps, 0x2C) & 1) at<uint32_t>(ps, 0x2C) = at<uint32_t>(ps, 0x2C) | 0x400;
    const uint32_t to = at<uint32_t>(defs, weapon * 4);
    if (at<uint32_t>(to, 0x98) == 3) at<float>(at<uint32_t>(pm, 0), 0x88) = 0.0f;
    const bool alternate = weapon != 0 && weapon == at<uint32_t>(from, 0x718);
    uint32_t time;
    if (alternate) {
        time = at<uint32_t>(to, 0x614);
    } else {
        AddEvent(at<uint32_t>(pm, 0), 0x9D);
        time = at<uint32_t>(to, 0x60C);
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = time;
    if (alternate) {
        ps = at<uint32_t>(pm, 0);
        if (g(0x0083EBE8) > at<float>(ps, 0x4F0)) at<uint32_t>(ps, 0x4F0) = title_global<uint32_t>(0x0083EBE8);
        CallReg(&X86Context::ecx, 0x10, kStartLegsAnim, {});
        return 1;
    }
    at<uint32_t>(at<uint32_t>(pm, 0), 0x4F0) = title_global<uint32_t>(0x0083EB8C);
    return 1;
}
// the C library's sqrt (__CIsqrt, its argument and result on the x87 stack) of a float
static float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    Call(0x0033ACF4, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// the C library's fmod (__CIfmod: x and y on the x87 stack, the result there)
static double CrtFmod(double x, double y) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    x87_push(ctx, y);
    Call(0x0033ACDA, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}


// a lean's eye offset (0x002d9cc0): for a lean amount (0x0083eafc none) the point moved sideways from the yaw by
// (0x0083eba8 - |lean|) * lean * dist, with the roll of that times roll (both by 0x0083edd8 into radians, SinCos)
void PM_LeanOffset(uint32_t point, float lean, float yaw, float roll, float dist) {
    if (lean == g(0x0083EAFC)) return;
    const float size = std::bit_cast<float>(Bits(lean) & 0x7FFFFFFFu);
    float t = g(0x0083EBA8) - size;
    t = t * lean;
    const float tilt = t * roll;
    GuestArray<float, 4> sc({});
    const uint32_t a = sc.addr();
    const float yaw_r = yaw * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, a}, {&X86Context::ecx, a + 4}}, {Bits(yaw_r)});
    const float tilt_r = tilt * g(0x0083EDD8);
    CallRegs(0x000110F0, {{&X86Context::eax, a + 8}, {&X86Context::ecx, a + 12}}, {Bits(tilt_r)});
    const float sin1 = at<float>(a, 0), cos1 = at<float>(a, 4), sin2 = at<float>(a, 8), cos2 = at<float>(a, 12);
    const float fx = cos2 * sin1;
    const float cc = cos2 * cos1;
    const float fy = 0.0f - cc;
    const float fz = 0.0f - sin2;
    const float s = t * dist;
    const float dx = fx * s;
    const float x = dx + at<float>(point, 0);
    const float dy = fy * s;
    const float y = dy + at<float>(point, 4);
    const float dz = fz * s;
    const float z = dz + at<float>(point, 8);
    at<float>(point, 0) = x;
    at<float>(point, 4) = y;
    at<float>(point, 8) = z;
}

// the lean (ps +0x4c): the command's lean buttons (byte 5: 0x10 left, 0x20 right, not with ps +0x2c 0x400000 or
// 0x800000 for each, 0x4000 for both) standing or crouched on the ground or on a ladder; none in a scripted view or
// a set-up bipod; moved at msec times 0x0083f0a0 out or 0x0083f0a4 back, by 0x0083ec24 standing (else 0x0083eb24)
// up to that; then off a ladder a trace (the function given) from the eye to its lean offset (16, 20) cuts it to
// 1 - sqrt(1 - fraction)
void PM_UpdateLean(uint32_t cmd, uint32_t ps, uint32_t trace_fn) {
    const uint8_t buttons = at<uint8_t>(cmd, 0x05);
    int32_t dir = 0;
    if (buttons & 0x30) {
        const uint32_t flags = at<uint32_t>(ps, 0x2C);
        const int32_t stance = at<int32_t>(ps, 0x24);
        if (!(flags & 0x4000) && stance < 4 && (at<uint32_t>(ps, 0x60) != 0 || stance == 1)) {
            if ((buttons & 0x10) && !(flags & 0x400000)) dir = -1;
            if ((buttons & 0x20) && !(flags & 0x800000)) dir++;
        }
    }
    if (at<uint32_t>(ps, 0xC0) & 0x106000) {
        dir = 0;
    } else if (at<uint8_t>(ps, 0x2C) & 0x20) {
        const uint32_t wdef = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), at<uint32_t>(ps, 0x80) * 4);
        if (at<uint32_t>(wdef, 0x98) == 3) dir = 0;
    }
    const uint32_t height = at<uint32_t>(ps, 0xA8);
    float scale = g(0x0083EB24);
    if (height != at<uint32_t>(ps, 0x424) && height == at<uint32_t>(ps, 0x420)) scale = g(0x0083EC24);
    float lean = at<float>(ps, 0x4C);
    const float msec = float(title_global<int32_t>(kPmlMsec));
    if (dir == 0) {
        if (lean > 0.0f) {
            float step = msec * g(0x0083F0A4);
            step = step * scale;
            lean = lean - step;
            if (0.0f > lean) lean = 0.0f;
        } else if (0.0f > lean) {
            float step = msec * g(0x0083F0A4);
            step = step * scale;
            lean = step + lean;
            if (lean > 0.0f) lean = 0.0f;
        }
    } else if (dir > 0) {
        if (scale > lean) {
            float step = msec * g(0x0083F0A0);
            step = step * scale;
            lean = step + lean;
        }
        if (lean > scale) lean = scale;
    } else {
        const float low = 0.0f - scale;
        if (lean > low) {
            float step = msec * g(0x0083F0A0);
            step = step * scale;
            lean = lean - step;
        }
        if (low > lean) lean = low;
    }
    at<float>(ps, 0x4C) = lean;
    if (lean == 0.0f || at<int32_t>(ps, 0x24) == 1) return;
    const float side = float(1 - (int32_t(Bits(lean)) < 0 ? 2 : 0));
    GuestArray<float, 8> start({});
    GuestArray<float, 4> end({});
    GuestArray<float, 4> mins({});
    GuestArray<float, 4> maxs({});
    GuestArray<uint32_t, 14> trace({});
    at<uint32_t>(trace.addr(), 0x30) = 0;
    at<uint32_t>(trace.addr(), 0x34) = 0;
    const float eye = at<float>(ps, 0xAC) + at<float>(ps, 0x08);
    at<float>(start.addr(), 0) = at<float>(ps, 0);
    at<float>(start.addr(), 4) = at<float>(ps, 4);
    at<float>(start.addr(), 8) = eye;
    at<float>(end.addr(), 0) = at<float>(ps, 0);
    at<float>(end.addr(), 4) = at<float>(ps, 4);
    at<float>(end.addr(), 8) = eye;
    PM_LeanOffset(end.addr(), side, std::bit_cast<float>(at<uint32_t>(ps, 0xA0)), 16.0f, 20.0f);
    at<uint32_t>(start.addr(), 12) = at<uint32_t>(start.addr(), 0);
    at<uint32_t>(end.addr(), 12) = at<uint32_t>(end.addr(), 0);
    for (int i = 0; i < 4; i++) {
        at<uint32_t>(mins.addr(), i * 4) = title_global<uint32_t>(0x003F48AC);
        at<uint32_t>(maxs.addr(), i * 4) = title_global<uint32_t>(0x0083ED78);
    }
    Call(trace_fn, {trace.addr(), start.addr(), mins.addr(), maxs.addr(), end.addr(), at<uint32_t>(ps, 0x7C), 0x0381C011});
    const double gap = X87(double(g(0x0083EB20)) - double(at<float>(trace.addr(), 0x20)));
    const double root = X87(std::sqrt(gap));
    const float most = float(X87(double(g(0x0083EB20)) - root));
    const float size = float(std::fabs(double(at<float>(ps, 0x4C))));
    if (size > most) {
        const float sign = float(1 - (int32_t(at<uint32_t>(ps, 0x4C)) < 0 ? 2 : 0));
        at<float>(ps, 0x4C) = sign * most;
    }
}

// the weapon for a command (Q3 PM_Weapon), not while ps +0x2c 0x800: none for a dead player; nothing while ps +0xc0
// 0x6000; in a scripted view (0x100000) the ADS fraction and back to ready, the torso to idle; else the ADS fraction,
// the bar's full mark, a cooked grenade's fuse (def +0x94 1 with +0x6e4: event 0xb7 when lit, counting down by msec
// to the throw (ammo used, event 0xc6, PM_CheckWeaponEmptied), the fire time kept with the button held); then the
// state machine: button flag, ADS transition, weapon change, reload, melee, rechamber, full spread while moving on a
// ladder or prone or in states 0xa and 0xb, and the first of reload end, weapon timers, change end, grenade throw,
// three state pieces (0x002b4b30, 0x002b4ab0, 0x002b4a30), fire release, the check 0x002d5ba0 (not with
// 0x0095bf9c) and the fire itself
void PM_Weapon() {
    const uint32_t pm = Pm();
    uint32_t ps = at<uint32_t>(pm, 0);
    if (at<uint32_t>(ps, 0x2C) & 0x800) return;
    const bool no_fire = title_global<uint32_t>(0x0095BF9C) != 0;
    if (at<int32_t>(ps, 0x24) >= 4) {
        at<uint32_t>(ps, 0x80) = 0;
        return;
    }
    const uint32_t view = at<uint32_t>(ps, 0xC0);
    if (view & 0x6000) return;
    if (view & 0x106000) {
        if (at<uint32_t>(at<uint32_t>(pm, 0), 0x84) != 0) CallReg(&X86Context::ecx, 0, kStartLegsAnim, {});
        at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
        at<uint32_t>(at<uint32_t>(pm, 0), 0x84) = 0;
        if (at<uint8_t>(pm, 0x0A) == 0) return;
        const uint32_t p = at<uint32_t>(pm, 0);
        const uint32_t anim = IdleLegsAnim(p);
        if ((at<uint32_t>(p, 0x4EC) & 0xFFFFFDFFu) == anim) return;
        CallReg(&X86Context::ecx, anim, kStartLegsAnim, {});
        return;
    }
    {
        const uint32_t bar = at<uint32_t>(title_global<uint32_t>(0x0095F8F0), 0x34);
        if (bar) {
            at<float>(bar, 0x24) = g(0x0083EB34);
            at<float>(bar, 0x28) = g(0x0083EB34);
        }
    }
    uint32_t def = title_global<uint32_t>(kWeaponDef);
    if (at<uint32_t>(def, 0x94) == 1) {
        const int32_t shift = title_global<int32_t>(0x008FEF44);
        ps = at<uint32_t>(pm, 0);
        if (at<uint32_t>(def, 0x6E4) && at<int32_t>(ps, 0x3C) >= at<int32_t>(def, 0x618)) {
            at<uint32_t>(ps, 0x3C) = at<uint32_t>(ps, 0x3C) - 10;
            CookBar(at<uint32_t>(pm, 0), title_global<uint32_t>(kWeaponDef), shift);
            AddEvent(at<uint32_t>(pm, 0), 0xB7);
            def = title_global<uint32_t>(kWeaponDef);
        }
        ps = at<uint32_t>(pm, 0);
        const int32_t left = at<int32_t>(ps, 0x3C);
        if (left > 0) {
            if (at<uint32_t>(def, 0x6E4) && left < at<int32_t>(def, 0x618)) {
                at<uint32_t>(ps, 0x3C) = uint32_t(left) - title_global<uint32_t>(kPmlMsec);
                CookBar(at<uint32_t>(pm, 0), title_global<uint32_t>(kWeaponDef), shift);
                def = title_global<uint32_t>(kWeaponDef);
            }
            ps = at<uint32_t>(pm, 0);
            if (at<int32_t>(ps, 0x3C) <= 0) {
                CallReg(&X86Context::ecx, at<uint32_t>(ps, 0x80), 0x002BC630, {1});
                AddEvent(at<uint32_t>(pm, 0), 0xC6);
                at<uint32_t>(at<uint32_t>(pm, 0), 0x38) = 0;
                at<uint32_t>(at<uint32_t>(pm, 0), 0x34) = 0x640;
                PM_CheckWeaponEmptied();
                return;
            }
            if ((at<uint8_t>(pm, 0x08) & 1) && at<uint32_t>(def, 0x9C) != 4) {
                const uint32_t msec = title_global<uint32_t>(kPmlMsec);
                if (Wrap(at<uint32_t>(ps, 0x38) - msec) <= 0) at<uint32_t>(ps, 0x38) = msec + 1;
            }
        }
    }
    const uint32_t held = Call(0x002C24D0, {});
    Call(0x002C25E0, {});
    Call(0x002C2380, {});
    Call(0x002F0530, {});
    Call(0x002DB680, {held});
    if (Call(0x002C28F0, {held})) return;
    const uint32_t now = Pm();
    ps = at<uint32_t>(now, 0);
    const uint32_t flags = at<uint32_t>(ps, 0x2C);
    const bool moving = at<uint8_t>(now, 0x18) != 0 || at<uint8_t>(now, 0x19) != 0;
    const uint32_t state = at<uint32_t>(ps, 0x84);
    if (((flags & 1) && moving) || ((flags & 0x10000) && moving) || state == 0x0A || state == 0x0B)
        at<uint32_t>(ps, 0x4F0) = title_global<uint32_t>(0x0083EB8C);
    if (held == 0 && (at<uint32_t>(ps, 0x34) != 0 || at<uint32_t>(ps, 0x38) != 0)) return;
    if (Call(0x002EE6A0, {held})) return;
    if (Call(0x002C20E0, {})) return;
    if (Call(0x002BBE40, {})) return;
    if (Call(0x002F0AE0, {})) return;
    if (Call(0x002B4B30, {})) return;
    if (Call(0x002B4AB0, {})) return;
    if (Call(0x002B4A30, {})) return;
    if (at<uint32_t>(at<uint32_t>(Pm(), 0), 0x80) == 0) return;
    if (Call(0x002F0EF0, {held})) return;
    if (no_fire) return;
    if (Call(0x002D5BA0, {})) return;
    Call(0x002F0D40, {held});
}
// a bounce off the plane (Q3 PM_ClipVelocity's backoff): the dot product scaled by 0x0083f1bc when below 0, else
// by 0x0083f1b8
static float OverClip(float dot) {
    if (0.0f > dot) return dot * g(0x0083F1BC);
    return dot * g(0x0083F1B8);
}

}  // namespace


namespace decomp::exact {
// with move flag 0x1000000: unless ps +0x3c is set and the weapon (def +0x94) is of type 1, ps +0x3c cleared and
// 0x002531b0 called on the player state, 1; else 0
static void PM_CheckUseFlag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x92EFF4u);  // 002D5BA0 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002D5BA6 mov eax, [ecx]
    if ((R32(c.eax + 0x2Cu) & 0x1000000u) != 0) {  // 002D5BAF jz 0x002D5BD2
        c.edx = R32(c.eax + 0x3Cu);  // 002D5BB1 mov edx, [eax+0x3C]
        if (c.edx == 0) goto loc_002D5BD5;  // 002D5BB6 jz 0x002D5BD5
        c.edx = R32(c.eax + 0x80u);  // 002D5BB8 mov edx, [eax+0x80]
        Push(c, c.esi);  // 002D5BBE push esi
        c.esi = R32(0x95F4D8u);  // 002D5BBF mov esi, [0x0095F4D8]
        c.edx = R32(c.esi + c.edx * 4);  // 002D5BC5 mov edx, [esi+edx*4]
        ua = R32(c.edx + 0x94u); ub = 0x1u;
        c.esi = Pop(c);  // 002D5BCF pop esi
        if (ua != ub) goto loc_002D5BD5;  // 002D5BD0 jnz 0x002D5BD5
    }
    c.eax = 0u;  // 002D5BD2 xor eax, eax
    return Ret(c);  // 002D5BD4 ret
loc_002D5BD5:
    W32(c.eax + 0x3Cu, 0x0u);  // 002D5BD5 mov dword ptr [eax+0x3C], 0x00
    c.eax = R32(c.ecx);  // 002D5BDC mov eax, [ecx]
    CallAt(c, 0x002531B0, 0x002D5BE3);  // 002D5BDE call 0x002531B0
    c.eax = 0x1u;  // 002D5BE3 mov eax, 0x01
    return Ret(c);  // 002D5BE8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D5BA0) { decomp::exact::PM_CheckUseFlag(ctx); }

namespace decomp::exact {
// the velocity (ps +0x10) slowed: below a speed of 1 (its length on the x87, without z when walking) stopped; else
// on the ground (pm +0x121 at most 1, walking, no surface flag 2, no move flag 0x200) by frametime * max(speed,
// 0x0083eb90) * 0x0082e8f8 (that speed scaled by 0x0083066c with move flag 0x100), plus pm +0x121 * frametime * speed
static void PM_Friction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002C2F60 push ebp
    c.ebp = c.esp;  // 002C2F61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C2F63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 002C2F66 sub esp, 0x20
    c.ecx = R32(0x92EFF4u);  // 002C2F69 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002C2F6F mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002C2F71 movss xmm0, dword ptr [eax+0x10]
    c.edx = R32(0x95FFACu);  // 002C2F76 mov edx, [0x0095FFAC]
    ua = c.edx;
    c.xmm[3] = X86Xmm{};  // 002C2F7E xorps xmm3, xmm3
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C2F81 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C2F87 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C2F8C movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002C2F92 movss xmm0, dword ptr [eax+0x18]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C2F97 movss [esp+0x18], xmm0
    if (ua != 0) {  // 002C2F9D jz 0x002C2FA5
        W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002C2F9F movss [esp+0x18], xmm3
    }
    x87_push(c, double(F(c.esp + 0x18u)));  // 002C2FA5 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002C2FA9 fmul [esp+0x18]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002C2FAD fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002C2FB1 fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002C2FB5 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002C2FB7 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002C2FBB fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002C2FBF faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002C2FC1 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002C2FC3 fst [esp+0x0C]
    x87_push(c, double(F(0x83EB20u)));  // 002C2FC7 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C2FCD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C2FCF fstp st0
    if (da > db) {  // 002C2FD1 jbe 0x002C2FE6
        W32(c.eax + 0x18u, c.xmm[3].u[0]);  // 002C2FD3 movss [eax+0x18], xmm3
        W32(c.eax + 0x14u, c.xmm[3].u[0]);  // 002C2FD8 movss [eax+0x14], xmm3
        W32(c.eax + 0x10u, c.xmm[3].u[0]);  // 002C2FDD movss [eax+0x10], xmm3
        c.esp = c.ebp;  // 002C2FE2 mov esp, ebp
        c.ebp = Pop(c);  // 002C2FE4 pop ebp
        return Ret(c);  // 002C2FE5 ret
    }
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x121u)));  // 002C2FE6 mov cl, byte ptr [ecx+0x121]
    ua = (c.ecx & 0xFF); ub = 0x1u;
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002C2FEF movss xmm2, dword ptr [esp+0x0C]
    LoadSS(c, 4, R32(0x95FFA4u));  // 002C2FF5 movss xmm4, dword ptr [0x0095FFA4]
    c.xmm[1] = c.xmm[3];  // 002C2FFD movaps xmm1, xmm3
    if (ua > ub) goto loc_002C3043;  // 002C3000 jnbe 0x002C3043
    if (c.edx == 0) goto loc_002C3043;  // 002C3004 jz 0x002C3043
    if ((uint32_t(R8(0x95FFE4u)) & 0x2u) != 0) goto loc_002C3043;  // 002C300D jnz 0x002C3043
    c.edx = R32(c.eax + 0x2Cu);  // 002C300F mov edx, [eax+0x2C]
    if ((((c.edx >> 8) & 0xFF) & 0x2u) != 0) goto loc_002C3043;  // 002C3015 jnz 0x002C3043
    LoadSS(c, 0, R32(0x83EB90u));  // 002C3017 movss xmm0, dword ptr [0x0083EB90]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) {  // 002C3022 jnbe 0x002C3027
        c.xmm[0] = c.xmm[2];  // 002C3024 movaps xmm0, xmm2
    }
    if ((((c.edx >> 8) & 0xFF) & 0x1u) != 0) {  // 002C302A jz 0x002C3034
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83066Cu);  // 002C302C mulss xmm0, [0x0083066C]
    }
    c.xmm[1] = c.xmm[4];  // 002C3034 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C3037 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x82E8F8u);  // 002C303B mulss xmm1, [0x0082E8F8]
loc_002C3043:
    if ((c.ecx & 0xFF) != 0) {  // 002C3045 jz 0x002C305D
        c.ecx = (c.ecx & 0xFF);  // 002C3047 movzx ecx, cl
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002C304A cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 002C304E mulss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002C3052 mulss xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002C3056 addss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 002C305A movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[2];  // 002C305D movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002C3060 subss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 002C3067 jbe 0x002C306C
        c.xmm[0] = c.xmm[3];  // 002C3069 movaps xmm0, xmm3
    }
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002C306C movss xmm1, dword ptr [eax+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002C3071 divss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C3075 mulss xmm1, xmm0
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002C3079 movss [eax+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002C307E movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C3083 mulss xmm1, xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002C3087 movss [eax+0x14], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x18u);  // 002C308C mulss xmm0, [eax+0x18]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002C3091 movss [eax+0x18], xmm0
    c.esp = c.ebp;  // 002C3096 mov esp, ebp
    c.ebp = Pop(c);  // 002C3098 pop ebp
    return Ret(c);  // 002C3099 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C2F60) { decomp::exact::PM_Friction(ctx); }

namespace decomp::exact {
// the melee's states (not for a weapon of def type 1): the wind-up (0xa) strikes, the recovery (0xb) ends in ready
// with the legs to the idle animation; 1 when one of them was handled
static void PM_FinishWeaponMelee(X86Context& c) {
    c.eax = R32(0x960020u);  // 002C20E0 mov eax, [0x00960020]
    if (R32(c.eax + 0x94u) == 0x1u) {  // 002C20EC jnz 0x002C20F1
        c.eax = 0u;  // 002C20EE xor eax, eax
        return Ret(c);  // 002C20F0 ret
    }
    Push(c, c.esi);  // 002C20F1 push esi
    c.esi = R32(0x92EFF4u);  // 002C20F2 mov esi, [0x0092EFF4]
    c.edx = R32(c.esi);  // 002C20F8 mov edx, [esi]
    c.eax = R32(c.edx + 0x84u);  // 002C20FA mov eax, [edx+0x84]
    if (c.eax == 0xAu) {  // 002C2103 jnz 0x002C2111
        CallAt(c, 0x002BB9E0, 0x002C210A);  // 002C2105 call 0x002BB9E0
        c.eax = 0x1u;  // 002C210A mov eax, 0x01
        c.esi = Pop(c);  // 002C210F pop esi
        return Ret(c);  // 002C2110 ret
    }
    if (c.eax != 0xBu) goto loc_002C215D;  // 002C2114 jnz 0x002C215D
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xAu)));  // 002C2116 mov al, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002C2119 xor ecx, ecx
    if ((c.eax & 0xFF) == 0) goto loc_002C214A;  // 002C211D jz 0x002C214A
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 002C211F movss xmm0, dword ptr [edx+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002C212E jbe 0x002C2135
        c.ecx = 0x17u;  // 002C2130 mov ecx, 0x17
    }
    c.edx = R32(c.edx + 0x4ECu);  // 002C2135 mov edx, [edx+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002C213B and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002C214A;  // 002C2143 jz 0x002C214A
    CallAt(c, 0x002AC7E0, 0x002C214A);  // 002C2145 call 0x002AC7E0
loc_002C214A:
    c.eax = R32(c.esi);  // 002C214A mov eax, [esi]
    W32(c.eax + 0x84u, 0x0u);  // 002C214C mov dword ptr [eax+0x84], 0x00
    c.eax = 0x1u;  // 002C2156 mov eax, 0x01
    c.esi = Pop(c);  // 002C215B pop esi
    return Ret(c);  // 002C215C ret
loc_002C215D:
    c.eax = 0u;  // 002C215D xor eax, eax
    c.esi = Pop(c);  // 002C215F pop esi
    return Ret(c);  // 002C2160 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C20E0) { decomp::exact::PM_FinishWeaponMelee(ctx); }

namespace decomp::exact {
// the weapon's time (ps +0x34) and delay (+0x38) counted down by pml.msec; a weapon time run out with the def's
// +0x6d4, fire held on the commanded weapon and ammo in the clip goes on (time 1; state 4 ready, states 3, 0xa and 0xb
// ready with the legs to idle), else is cleared; 1 when the delay ran out this frame
static void PM_UpdateWeaponTimers(X86Context& c) {
    Push(c, c.esi);  // 002C24D0 push esi
    c.esi = R32(0x92EFF4u);  // 002C24D1 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002C24D7 mov eax, [esi]
    c.ecx = R32(c.eax + 0x34u);  // 002C24D9 mov ecx, [eax+0x34]
    if (c.ecx == 0) goto loc_002C25A9;  // 002C24DE jz 0x002C25A9
    c.edx = R32(c.eax + 0x34u);  // 002C24E4 mov edx, [eax+0x34]
    c.ecx = R32(0x95FFA8u);  // 002C24E7 mov ecx, [0x0095FFA8]
    c.edx = c.edx - c.ecx;  // 002C24ED sub edx, ecx
    W32(c.eax + 0x34u, c.edx);  // 002C24EF mov [eax+0x34], edx
    Push(c, c.edi);  // 002C24F2 push edi
    c.edi = R32(c.esi);  // 002C24F3 mov edi, [esi]
    c.eax = R32(c.edi + 0x34u);  // 002C24F5 mov eax, [edi+0x34]
    if (int32_t(c.eax) > 0) goto loc_002C25A8;  // 002C24FA jnle 0x002C25A8
    c.edx = R32(0x960020u);  // 002C2500 mov edx, [0x00960020]
    c.eax = R32(c.edx + 0x6D4u);  // 002C2506 mov eax, [edx+0x6D4]
    if (c.eax == 0) goto loc_002C25A1;  // 002C250E jz 0x002C25A1
    if ((uint32_t(R8(c.esi + 0x8u)) & 0x1u) == 0) goto loc_002C25A1;  // 002C2518 jz 0x002C25A1
    c.eax = uint32_t(R8(c.esi + 0xAu));  // 002C251E movzx eax, byte ptr [esi+0x0A]
    c.ecx = R32(c.edi + 0x80u);  // 002C2522 mov ecx, [edi+0x80]
    if (c.ecx != c.eax) goto loc_002C25A1;  // 002C252A jnz 0x002C25A1
    CallAt(c, 0x002BC610, 0x002C2531);  // 002C252C call 0x002BC610
    if (c.eax == 0) goto loc_002C25A1;  // 002C2533 jz 0x002C25A1
    W32(c.edi + 0x34u, 0x1u);  // 002C2535 mov dword ptr [edi+0x34], 0x01
    c.edx = R32(c.esi);  // 002C253C mov edx, [esi]
    c.eax = R32(c.edx + 0x84u);  // 002C253E mov eax, [edx+0x84]
    if (c.eax == 0x4u) {  // 002C2547 jnz 0x002C2550
        CallAt(c, 0x002BC570, 0x002C254E);  // 002C2549 call 0x002BC570
        goto loc_002C25A8;  // 002C254E jmp 0x002C25A8
    }
    if (c.eax == 0x3u) goto loc_002C255F;  // 002C2553 jz 0x002C255F
    if (c.eax == 0xAu) goto loc_002C255F;  // 002C2558 jz 0x002C255F
    if (c.eax != 0xBu) goto loc_002C25A8;  // 002C255D jnz 0x002C25A8
loc_002C255F:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xAu)));  // 002C255F mov al, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002C2562 xor ecx, ecx
    if ((c.eax & 0xFF) == 0) goto loc_002C2593;  // 002C2566 jz 0x002C2593
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 002C2568 movss xmm0, dword ptr [edx+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002C2577 jbe 0x002C257E
        c.ecx = 0x17u;  // 002C2579 mov ecx, 0x17
    }
    c.edx = R32(c.edx + 0x4ECu);  // 002C257E mov edx, [edx+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002C2584 and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002C2593;  // 002C258C jz 0x002C2593
    CallAt(c, 0x002AC7E0, 0x002C2593);  // 002C258E call 0x002AC7E0
loc_002C2593:
    c.eax = R32(c.esi);  // 002C2593 mov eax, [esi]
    W32(c.eax + 0x84u, 0x0u);  // 002C2595 mov dword ptr [eax+0x84], 0x00
    goto loc_002C25A8;  // 002C259F jmp 0x002C25A8
loc_002C25A1:
    W32(c.edi + 0x34u, 0x0u);  // 002C25A1 mov dword ptr [edi+0x34], 0x00
loc_002C25A8:
    c.edi = Pop(c);  // 002C25A8 pop edi
loc_002C25A9:
    c.eax = R32(c.esi);  // 002C25A9 mov eax, [esi]
    c.ecx = R32(c.eax + 0x38u);  // 002C25AB mov ecx, [eax+0x38]
    if (c.ecx == 0) goto loc_002C25D7;  // 002C25B0 jz 0x002C25D7
    c.edx = R32(c.eax + 0x38u);  // 002C25B2 mov edx, [eax+0x38]
    c.ecx = R32(0x95FFA8u);  // 002C25B5 mov ecx, [0x0095FFA8]
    c.edx = c.edx - c.ecx;  // 002C25BB sub edx, ecx
    W32(c.eax + 0x38u, c.edx);  // 002C25BD mov [eax+0x38], edx
    c.esi = R32(c.esi);  // 002C25C0 mov esi, [esi]
    c.eax = R32(c.esi + 0x38u);  // 002C25C2 mov eax, [esi+0x38]
    if (int32_t(c.eax) > 0) goto loc_002C25D7;  // 002C25C7 jnle 0x002C25D7
    W32(c.esi + 0x38u, 0x0u);  // 002C25C9 mov dword ptr [esi+0x38], 0x00
    c.eax = 0x1u;  // 002C25D0 mov eax, 0x01
    c.esi = Pop(c);  // 002C25D5 pop esi
    return Ret(c);  // 002C25D6 ret
loc_002C25D7:
    c.eax = 0u;  // 002C25D7 xor eax, eax
    c.esi = Pop(c);  // 002C25D9 pop esi
    return Ret(c);  // 002C25DA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C24D0) { decomp::exact::PM_UpdateWeaponTimers(ctx); }

namespace decomp::exact {
static void PM_SetProneMeleeFlag(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002AD580 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002AD585 mov eax, [eax]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) != 0) {  // 002AD58B jz 0x002AD594
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x400u);  // 002AD58D or dword ptr [eax+0x2C], 0x400
    }
    return Ret(c);  // 002AD594 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AD580) { decomp::exact::PM_SetProneMeleeFlag(ctx); }

namespace decomp::exact {
// the melee: with the use button (0x20) the use check first; a weapon with a melee (def +0x5cc), not with move flag
// 0x20, for a def of type 1 neither fire nor ADS held nor firing, nothing in the argument, and the weapon delay
// clear (or a raise/drop/reload state 5 to 9): without the use button move flag 0x1000 cleared; with it (and flags
// 0x11000 clear) flag 0x1000 set and, in the states the jump tables 0x002db7bc/0x002db7b4 let through, the melee
// started: legs animation 8, event 0xa9, and the wind-up (state 0xa, times from the def) or at once the strike
static void PM_CheckWeaponMelee(X86Context& c) {
    Push(c, c.esi);  // 002DB680 push esi
    c.esi = R32(0x92EFF4u);  // 002DB681 mov esi, [0x0092EFF4]
    if ((uint32_t(R8(c.esi + 0x8u)) & 0x20u) != 0) {  // 002DB68B jz 0x002DB69C
        CallAt(c, 0x002D5BA0, 0x002DB692);  // 002DB68D call 0x002D5BA0
        if (c.eax != 0) goto loc_002DB709;  // 002DB694 jnz 0x002DB709
        c.esi = R32(0x92EFF4u);  // 002DB696 mov esi, [0x0092EFF4]
    }
    c.ecx = R32(0x960020u);  // 002DB69C mov ecx, [0x00960020]
    c.eax = R32(c.ecx + 0x5CCu);  // 002DB6A2 mov eax, [ecx+0x5CC]
    if (c.eax == 0) goto loc_002DB709;  // 002DB6AA jz 0x002DB709
    c.eax = R32(c.esi);  // 002DB6AC mov eax, [esi]
    c.edx = R32(c.eax + 0x2Cu);  // 002DB6AE mov edx, [eax+0x2C]
    if (((c.edx & 0xFF) & 0x20u) != 0) goto loc_002DB709;  // 002DB6B4 jnz 0x002DB709
    if (R32(c.ecx + 0x94u) == 0x1u) {  // 002DB6BD jnz 0x002DB6CE
        if ((uint32_t(R8(c.esi + 0x8u)) & 0x3u) != 0) goto loc_002DB709;  // 002DB6C3 jnz 0x002DB709
        if (R32(c.eax + 0x84u) == 0x3u) goto loc_002DB709;  // 002DB6CC jz 0x002DB709
    }
    c.ecx = R32(c.esp + 0x8u);  // 002DB6CE mov ecx, [esp+0x08]
    if (c.ecx != 0) goto loc_002DB709;  // 002DB6D4 jnz 0x002DB709
    c.ecx = R32(c.eax + 0x38u);  // 002DB6D6 mov ecx, [eax+0x38]
    if (c.ecx == 0) goto loc_002DB6FC;  // 002DB6DB jz 0x002DB6FC
    c.ecx = R32(c.eax + 0x84u);  // 002DB6DD mov ecx, [eax+0x84]
    if (c.ecx == 0x5u) goto loc_002DB6FC;  // 002DB6E6 jz 0x002DB6FC
    if (c.ecx == 0x7u) goto loc_002DB6FC;  // 002DB6EB jz 0x002DB6FC
    if (c.ecx == 0x9u) goto loc_002DB6FC;  // 002DB6F0 jz 0x002DB6FC
    if (c.ecx == 0x8u) goto loc_002DB6FC;  // 002DB6F5 jz 0x002DB6FC
    if (c.ecx != 0x6u) goto loc_002DB709;  // 002DB6FA jnz 0x002DB709
loc_002DB6FC:
    if ((uint32_t(R8(c.esi + 0x8u)) & 0x20u) != 0) goto loc_002DB70B;  // 002DB700 jnz 0x002DB70B
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFEFFFu);  // 002DB702 and dword ptr [eax+0x2C], 0xFFFFEFFF
loc_002DB709:
    c.esi = Pop(c);  // 002DB709 pop esi
    return Ret(c);  // 002DB70A ret
loc_002DB70B:
    if ((c.edx & 0x11000u) != 0) goto loc_002DB709;  // 002DB711 jnz 0x002DB709
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x1000u);  // 002DB713 or dword ptr [eax+0x2C], 0x1000
    c.eax = R32(c.esi);  // 002DB71A mov eax, [esi]
    c.eax = R32(c.eax + 0x84u);  // 002DB71C mov eax, [eax+0x84]
    c.eax = c.eax - 1u;  // 002DB722 dec eax
    if (c.eax > 0xAu) goto loc_002DB736;  // 002DB726 jnbe 0x002DB736
    c.ecx = uint32_t(R8(c.eax + 0x2DB7BCu));  // 002DB728 movzx ecx, byte ptr [eax+0x2DB7BC]
    switch (R32(c.ecx * 4 + 0x2DB7B4u)) {  // 002DB72F jmp [ecx*4+0x2DB7B4]
    case 0x2DB709u: goto loc_002DB709;
    case 0x2DB736u: goto loc_002DB736;
    default: return Jump(c, R32(c.ecx * 4 + 0x2DB7B4u));
    }
loc_002DB736:
    c.ecx = 0x8u;  // 002DB736 mov ecx, 0x08
    CallAt(c, 0x002AC7E0, 0x002DB740);  // 002DB73B call 0x002AC7E0
    c.eax = R32(c.esi);  // 002DB740 mov eax, [esi]
    c.edx = R32(c.eax + 0xC4u);  // 002DB742 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002DB748 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0xA9u);  // 002DB74B mov dword ptr [eax+edx*4+0xC8], 0xA9
    c.ecx = R32(c.eax + 0xC4u);  // 002DB756 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002DB75C and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xD8u, 0x0u);  // 002DB75F mov dword ptr [eax+ecx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002DB76A inc [eax+0xC4]
    c.eax = R32(0x960020u);  // 002DB770 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x5D8u);  // 002DB775 mov ecx, [eax+0x5D8]
    if (c.ecx != 0) {  // 002DB77D jz 0x002DB7AD
        c.edx = R32(c.esi);  // 002DB77F mov edx, [esi]
        c.eax = R32(c.eax + 0x5ECu);  // 002DB781 mov eax, [eax+0x5EC]
        W32(c.edx + 0x34u, c.eax);  // 002DB787 mov [edx+0x34], eax
        c.edx = R32(0x960020u);  // 002DB78A mov edx, [0x00960020]
        c.ecx = R32(c.esi);  // 002DB790 mov ecx, [esi]
        c.eax = R32(c.edx + 0x5D8u);  // 002DB792 mov eax, [edx+0x5D8]
        W32(c.ecx + 0x38u, c.eax);  // 002DB798 mov [ecx+0x38], eax
        c.ecx = R32(c.esi);  // 002DB79B mov ecx, [esi]
        W32(c.ecx + 0x84u, 0xAu);  // 002DB79D mov dword ptr [ecx+0x84], 0x0A
        c.esi = Pop(c);  // 002DB7A7 pop esi
        return Jump(c, 0x002AD580);  // 002DB7A8 jmp 0x002AD580
    }
    c.esi = Pop(c);  // 002DB7AD pop esi
    return Jump(c, 0x002BB9E0);  // 002DB7AE jmp 0x002BB9E0
}
}  // namespace decomp::exact
DECOMP_FUNC(002DB680) { decomp::exact::PM_CheckWeaponMelee(ctx); }

namespace decomp::exact {
// the stamina (ps +0x45c, 0 to 1) while aiming (flag 0x10000, not for pm_type 2 nor with 0x0092e79c): drained by
// msec * 0x0083eb4c * 0x0082e908, the time kept in ps +0x460, out of breath (event 0x8c, flag 0x20000) below
// 0x0083eb24; else, without the ADS button, refilled by msec * 0x0083eb4c * 0x0083ed74 from a second after (nothing
// more within that second), out of breath ending at 1; then the breath event
static void PM_UpdateStaminaMeter(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002C2B40;
loc_002BC860:
    c.ecx = R32(0x92EFF4u);  // 002BC860 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002BC866 mov eax, [ecx]
    ua = R32(c.eax + 0x2Cu); ub = 0x20000u;
    c.edx = R32(c.eax + 0x44u);  // 002BC86F mov edx, [eax+0x44]
    Push(c, c.esi);  // 002BC872 push esi
    if ((ua & ub) != 0) {  // 002BC873 jz 0x002BC8BA
        c.esi = R32(c.ecx + 0x4u);  // 002BC875 mov esi, [ecx+0x04]
        c.edx = c.edx + 0x6A4u;  // 002BC878 add edx, 0x6A4
        if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_002BC8D2;  // 002BC880 jnl 0x002BC8D2
        c.edx = R32(c.eax + 0xC4u);  // 002BC882 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002BC888 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xC8u, 0x8Cu);  // 002BC88B mov dword ptr [eax+edx*4+0xC8], 0x8C
        c.edx = R32(c.eax + 0xC4u);  // 002BC896 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002BC89C and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BC89F mov dword ptr [eax+edx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC8AA inc [eax+0xC4]
        c.eax = R32(c.ecx);  // 002BC8B0 mov eax, [ecx]
        c.ecx = R32(c.ecx + 0x4u);  // 002BC8B2 mov ecx, [ecx+0x04]
        W32(c.eax + 0x44u, c.ecx);  // 002BC8B5 mov [eax+0x44], ecx
        c.esi = Pop(c);  // 002BC8B8 pop esi
        return Ret(c);  // 002BC8B9 ret
    }
    if (int32_t(c.edx) <= 0) goto loc_002BC8D2;  // 002BC8BC jle 0x002BC8D2
    c.esi = R32(c.ecx + 0x4u);  // 002BC8BE mov esi, [ecx+0x04]
    c.edx = c.edx + 0x6A4u;  // 002BC8C1 add edx, 0x6A4
    if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_002BC8D2;  // 002BC8C9 jnl 0x002BC8D2
    W32(c.eax + 0x44u, 0x0u);  // 002BC8CB mov dword ptr [eax+0x44], 0x00
loc_002BC8D2:
    c.esi = Pop(c);  // 002BC8D2 pop esi
    return Ret(c);  // 002BC8D3 ret
loc_002C2B40:
    c.ecx = R32(0x92EFF4u);  // 002C2B40 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002C2B46 mov eax, [ecx]
    if ((R32(c.eax + 0x2Cu) & 0x10000u) == 0) goto loc_002C2C05;  // 002C2B4F jz 0x002C2C05
    if (R32(c.eax + 0x24u) == 0x2u) goto loc_002C2C04;  // 002C2B59 jz 0x002C2C04
    c.edx = R32(0x92E79Cu);  // 002C2B5F mov edx, [0x0092E79C]
    if (c.edx != 0) goto loc_002C2C04;  // 002C2B67 jnz 0x002C2C04
    c.edx = R32(c.ecx + 0x4u);  // 002C2B6D mov edx, [ecx+0x04]
    W32(c.eax + 0x460u, c.edx);  // 002C2B70 mov [eax+0x460], edx
    c.eax = R32(c.ecx);  // 002C2B76 mov eax, [ecx]
    c.xmm[0].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002C2B78 cvtsi2ss xmm0, [0x0095FFA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002C2B80 mulss xmm0, [0x0083EB4C]
    LoadSS(c, 1, R32(c.eax + 0x45Cu));  // 002C2B88 movss xmm1, dword ptr [eax+0x45C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x82E908u);  // 002C2B90 mulss xmm0, [0x0082E908]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002C2B98 subss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002C2B9C movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax + 0x45Cu, c.xmm[1].u[0]);  // 002C2BA4 movss [eax+0x45C], xmm1
    c.eax = R32(c.ecx);  // 002C2BAC mov eax, [ecx]
    if (c.xmm[0].f[0] > F(c.eax + 0x45Cu)) {  // 002C2BB5 jbe 0x002C2BEE
        c.edx = R32(c.eax + 0xC4u);  // 002C2BB7 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002C2BBD and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xC8u, 0x8Cu);  // 002C2BC0 mov dword ptr [eax+edx*4+0xC8], 0x8C
        c.edx = R32(c.eax + 0xC4u);  // 002C2BCB mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002C2BD1 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002C2BD4 mov dword ptr [eax+edx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002C2BDF inc [eax+0xC4]
        c.eax = R32(c.ecx);  // 002C2BE5 mov eax, [ecx]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x20000u);  // 002C2BE7 or dword ptr [eax+0x2C], 0x20000
    }
    c.ecx = R32(c.ecx);  // 002C2BEE mov ecx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002C2BF0 xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] > F(c.ecx + 0x45Cu))) goto loc_002C2C04;  // 002C2BFA jbe 0x002C2C04
    W32(c.ecx + 0x45Cu, c.xmm[0].u[0]);  // 002C2BFC movss [ecx+0x45C], xmm0
loc_002C2C04:
    return Ret(c);  // 002C2C04 ret
loc_002C2C05:
    if ((uint32_t(R8(c.ecx + 0x8u)) & 0x8u) != 0) goto loc_002C2C7B;  // 002C2C09 jnz 0x002C2C7B
    c.edx = R32(c.eax + 0x460u);  // 002C2C0B mov edx, [eax+0x460]
    Push(c, c.esi);  // 002C2C11 push esi
    c.esi = R32(c.ecx + 0x4u);  // 002C2C12 mov esi, [ecx+0x04]
    c.edx = c.edx + 0x3E8u;  // 002C2C15 add edx, 0x3E8
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 002C2C1D pop esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002C2C04;  // 002C2C1E jl 0x002C2C04
    c.xmm[0].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002C2C20 cvtsi2ss xmm0, [0x0095FFA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 002C2C28 mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ED74u);  // 002C2C30 mulss xmm0, [0x0083ED74]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x45Cu);  // 002C2C38 addss xmm0, [eax+0x45C]
    W32(c.eax + 0x45Cu, c.xmm[0].u[0]);  // 002C2C40 movss [eax+0x45C], xmm0
    c.eax = R32(c.ecx);  // 002C2C48 mov eax, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x45Cu));  // 002C2C4A movss xmm1, dword ptr [eax+0x45C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002C2C52 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002C2C7B;  // 002C2C5D jb 0x002C2C7B
    W32(c.eax + 0x45Cu, c.xmm[0].u[0]);  // 002C2C5F movss [eax+0x45C], xmm0
    c.ecx = R32(c.ecx);  // 002C2C67 mov ecx, [ecx]
    c.eax = R32(c.ecx + 0x2Cu);  // 002C2C69 mov eax, [ecx+0x2C]
    if ((c.eax & 0x20000u) == 0) goto loc_002C2C7B;  // 002C2C71 jz 0x002C2C7B
    c.eax = c.eax & 0xFFFDFFFFu;  // 002C2C73 and eax, 0xFFFDFFFF
    W32(c.ecx + 0x2Cu, c.eax);  // 002C2C78 mov [ecx+0x2C], eax
loc_002C2C7B:
    goto loc_002BC860;  // 002C2C7B jmp 0x002BC860
}
}  // namespace decomp::exact
DECOMP_FUNC(002C2B40) { decomp::exact::PM_UpdateStaminaMeter(ctx); }


namespace decomp::exact {
// the weapon change asked by the command: none while a bolt action rechambers (def type 1 with +0x6e4, ps +0x3c
// counting below +0x618) an owned weapon, nor while the weapon is busy (time running in a state other than 4 to 9,
// or firing/melee 3, 0xa, 0xb, or with delay running); on a ladder (flag 0x10) or in a vehicle without eFlags
// 0x400000 the weapon put away; else PM_BeginWeaponChange (0x002bc120) to the command's weapon when it is none or
// owned (not with flag 0x4000 while a weapon is held), and a weapon no longer owned put away
static void PM_CheckWeaponChange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x960020u);  // 002C2380 mov eax, [0x00960020]
    ua = R32(c.eax + 0x94u); ub = 0x1u;
    Push(c, c.esi);  // 002C238C push esi
    c.esi = R32(0x92EFF4u);  // 002C238D mov esi, [0x0092EFF4]
    Push(c, c.edi);  // 002C2393 push edi
    if (ua != ub) goto loc_002C23D3;  // 002C2394 jnz 0x002C23D3
    c.ecx = R32(c.eax + 0x6E4u);  // 002C2396 mov ecx, [eax+0x6E4]
    if (c.ecx == 0) goto loc_002C23D3;  // 002C239E jz 0x002C23D3
    c.edx = R32(c.esi);  // 002C23A0 mov edx, [esi]
    c.ecx = R32(c.edx + 0x3Cu);  // 002C23A2 mov ecx, [edx+0x3C]
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x618u))) goto loc_002C23D3;  // 002C23AB jnl 0x002C23D3
    if (c.ecx == 0) goto loc_002C23D3;  // 002C23AF jz 0x002C23D3
    c.eax = R32(c.edx + 0x80u);  // 002C23B1 mov eax, [edx+0x80]
    c.ecx = c.eax;  // 002C23B7 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002C23B9 and ecx, 0x1F
    c.edi = 0x1u;  // 002C23BC mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002C23C1 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002C23C3 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4 + 0x3F0u) & c.edi) != 0) goto loc_002C24CD;  // 002C23CD jnz 0x002C24CD
loc_002C23D3:
    c.eax = R32(c.esi);  // 002C23D3 mov eax, [esi]
    c.ecx = R32(c.eax + 0x34u);  // 002C23D5 mov ecx, [eax+0x34]
    if (c.ecx == 0) goto loc_002C2426;  // 002C23DA jz 0x002C2426
    c.ecx = R32(c.eax + 0x84u);  // 002C23DC mov ecx, [eax+0x84]
    if (c.ecx == 0x5u) goto loc_002C2426;  // 002C23E5 jz 0x002C2426
    if (c.ecx == 0x7u) goto loc_002C2426;  // 002C23EA jz 0x002C2426
    if (c.ecx == 0x9u) goto loc_002C2426;  // 002C23EF jz 0x002C2426
    if (c.ecx == 0x8u) goto loc_002C2426;  // 002C23F4 jz 0x002C2426
    if (c.ecx == 0x6u) goto loc_002C2426;  // 002C23F9 jz 0x002C2426
    if (c.ecx == 0x4u) goto loc_002C2426;  // 002C23FE jz 0x002C2426
    if (c.ecx == 0x3u) goto loc_002C24CD;  // 002C2403 jz 0x002C24CD
    if (c.ecx == 0xAu) goto loc_002C24CD;  // 002C240C jz 0x002C24CD
    if (c.ecx == 0xBu) goto loc_002C24CD;  // 002C2415 jz 0x002C24CD
    c.ecx = R32(c.eax + 0x38u);  // 002C241B mov ecx, [eax+0x38]
    if (c.ecx != 0) goto loc_002C24CD;  // 002C2420 jnz 0x002C24CD
loc_002C2426:
    Push(c, c.ebx);  // 002C2426 push ebx
    c.ebx = R32(c.eax + 0x2Cu);  // 002C2427 mov ebx, [eax+0x2C]
    if (((c.ebx & 0xFF) & 0x10u) == 0) {  // 002C242D jnz 0x002C2445
        c.ecx = R32(c.eax + 0xC0u);  // 002C242F mov ecx, [eax+0xC0]
        if ((c.ecx & 0x100000u) == 0) goto loc_002C245E;  // 002C243B jz 0x002C245E
        if ((c.ecx & 0x400000u) != 0) goto loc_002C245E;  // 002C2443 jnz 0x002C245E
    }
    c.eax = R32(c.eax + 0x80u);  // 002C2445 mov eax, [eax+0x80]
    if (c.eax == 0) goto loc_002C24CC;  // 002C244D jz 0x002C24CC
    Push(c, 0x0u);  // 002C244F push 0x00
    Push(c, c.eax);  // 002C2451 push eax
    CallAt(c, 0x002BC120, 0x002C2457);  // 002C2452 call 0x002BC120
    c.esp = c.esp + 0x8u;  // 002C2457 add esp, 0x08
    c.ebx = Pop(c);  // 002C245A pop ebx
    c.edi = Pop(c);  // 002C245B pop edi
    c.esi = Pop(c);  // 002C245C pop esi
    return Ret(c);  // 002C245D ret
loc_002C245E:
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xAu)));  // 002C245E mov cl, byte ptr [esi+0x0A]
    c.edx = R32(c.eax + 0x80u);  // 002C2461 mov edx, [eax+0x80]
    c.esi = (c.ecx & 0xFF);  // 002C2467 movzx esi, cl
    if (c.edx == c.esi) goto loc_002C24A3;  // 002C246C jz 0x002C24A3
    if ((((c.ebx >> 8) & 0xFF) & 0x40u) != 0) {  // 002C2471 jz 0x002C2477
        if (c.edx != 0) goto loc_002C24A7;  // 002C2475 jnz 0x002C24A7
    }
    if ((c.ecx & 0xFF) != 0) {  // 002C2479 jz 0x002C2495
        c.ecx = c.esi;  // 002C247B mov ecx, esi
        c.ecx = c.ecx & 0x1Fu;  // 002C247D and ecx, 0x1F
        c.edi = 0x1u;  // 002C2480 mov edi, 0x01
        c.edi = c.edi << (c.ecx & 31);  // 002C2485 shl edi, cl
        c.ecx = c.esi;  // 002C2487 mov ecx, esi
        c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C2489 sar ecx, 0x05
        if ((R32(c.eax + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_002C24A3;  // 002C2493 jz 0x002C24A3
    }
    Push(c, c.esi);  // 002C2495 push esi
    Push(c, c.edx);  // 002C2496 push edx
    CallAt(c, 0x002BC120, 0x002C249C);  // 002C2497 call 0x002BC120
    c.esp = c.esp + 0x8u;  // 002C249C add esp, 0x08
    c.ebx = Pop(c);  // 002C249F pop ebx
    c.edi = Pop(c);  // 002C24A0 pop edi
    c.esi = Pop(c);  // 002C24A1 pop esi
    return Ret(c);  // 002C24A2 ret
loc_002C24A3:
    if (c.edx == 0) goto loc_002C24CC;  // 002C24A5 jz 0x002C24CC
loc_002C24A7:
    c.ecx = c.edx;  // 002C24A7 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002C24A9 and ecx, 0x1F
    c.esi = 0x1u;  // 002C24AC mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002C24B1 shl esi, cl
    c.ecx = c.edx;  // 002C24B3 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C24B5 sar ecx, 0x05
    if ((R32(c.eax + c.ecx * 4 + 0x3F0u) & c.esi) != 0) goto loc_002C24CC;  // 002C24BF jnz 0x002C24CC
    Push(c, 0x0u);  // 002C24C1 push 0x00
    Push(c, c.edx);  // 002C24C3 push edx
    CallAt(c, 0x002BC120, 0x002C24C9);  // 002C24C4 call 0x002BC120
    c.esp = c.esp + 0x8u;  // 002C24C9 add esp, 0x08
loc_002C24CC:
    c.ebx = Pop(c);  // 002C24CC pop ebx
loc_002C24CD:
    c.edi = Pop(c);  // 002C24CD pop edi
    c.esi = Pop(c);  // 002C24CE pop esi
    return Ret(c);  // 002C24CF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C2380) { decomp::exact::PM_CheckWeaponChange(ctx); }

namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// for a scoped weapon (def class 3 or 8), in the states the jump tables 0x002c267c/0x002c2670 allow: with the ADS
// flag (0x20) and the aim not full, the ADS raise; without it and the aim not 0, the ADS drop
static void PM_Weapon_CheckAdsTransition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002C25E0;
loc_002BC310:
    c.eax = R32(0x92EFF4u);  // 002BC310 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002BC315 mov ecx, [eax]
    c.edx = R32(c.ecx + 0x84u);  // 002BC317 mov edx, [ecx+0x84]
    ua = c.edx; ub = 0xCu;
    Push(c, c.esi);  // 002BC320 push esi
    if (ua == ub) {  // 002BC321 jnz 0x002BC336
        c.esi = R32(0x960020u);  // 002BC323 mov esi, [0x00960020]
        if (R32(c.esi + 0x98u) == 0x8u) goto loc_002BC3CB;  // 002BC330 jz 0x002BC3CB
    }
    if (c.edx == 0xDu) goto loc_002BC3CB;  // 002BC339 jz 0x002BC3CB
    W32(c.ecx + 0x84u, 0xDu);  // 002BC33F mov dword ptr [ecx+0x84], 0x0D
    c.edx = R32(0x960020u);  // 002BC349 mov edx, [0x00960020]
    c.ecx = R32(c.eax);  // 002BC34F mov ecx, [eax]
    c.edx = R32(c.edx + 0x67Cu);  // 002BC351 mov edx, [edx+0x67C]
    W32(c.ecx + 0x34u, c.edx);  // 002BC357 mov [ecx+0x34], edx
    c.ecx = R32(c.eax);  // 002BC35A mov ecx, [eax]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002BC39B;  // 002BC360 jnl 0x002BC39B
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));  // 002BC362 mov dl, byte ptr [eax+0x0A]
    if ((c.edx & 0xFF) == 0) goto loc_002BC39B;  // 002BC367 jz 0x002BC39B
    c.edx = R32(0x960020u);  // 002BC369 mov edx, [0x00960020]
    if (R32(c.edx + 0x94u) == 0x5u) {  // 002BC376 jnz 0x002BC384
        W32(c.ecx + 0x4ECu, 0x14u);  // 002BC378 mov dword ptr [ecx+0x4EC], 0x14
        goto loc_002BC39B;  // 002BC382 jmp 0x002BC39B
    }
    c.edx = R32(c.ecx + 0x4ECu);  // 002BC384 mov edx, [ecx+0x4EC]
    c.edx = ~c.edx;  // 002BC38A not edx
    c.edx = c.edx & 0x200u;  // 002BC38C and edx, 0x200
    c.edx = c.edx | 0x14u;  // 002BC392 or edx, 0x14
    W32(c.ecx + 0x4ECu, c.edx);  // 002BC395 mov [ecx+0x4EC], edx
loc_002BC39B:
    c.eax = R32(c.eax);  // 002BC39B mov eax, [eax]
    c.ecx = R32(c.eax + 0xC4u);  // 002BC39D mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BC3A3 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0xA1u);  // 002BC3A6 mov dword ptr [eax+ecx*4+0xC8], 0xA1
    c.edx = R32(c.eax + 0xC4u);  // 002BC3B1 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BC3B7 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BC3BA mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC3C5 inc [eax+0xC4]
loc_002BC3CB:
    c.esi = Pop(c);  // 002BC3CB pop esi
    return Ret(c);  // 002BC3CC ret
loc_002BC3D0:
    c.eax = R32(0x92EFF4u);  // 002BC3D0 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002BC3D5 mov ecx, [eax]
    c.edx = R32(c.ecx + 0x84u);  // 002BC3D7 mov edx, [ecx+0x84]
    ua = c.edx; ub = 0xDu;
    Push(c, c.esi);  // 002BC3E0 push esi
    if (ua == ub) {  // 002BC3E1 jnz 0x002BC3F6
        c.esi = R32(0x960020u);  // 002BC3E3 mov esi, [0x00960020]
        if (R32(c.esi + 0x98u) == 0x8u) goto loc_002BC48B;  // 002BC3F0 jz 0x002BC48B
    }
    if (c.edx == 0xCu) goto loc_002BC48B;  // 002BC3F9 jz 0x002BC48B
    W32(c.ecx + 0x84u, 0xCu);  // 002BC3FF mov dword ptr [ecx+0x84], 0x0C
    c.edx = R32(0x960020u);  // 002BC409 mov edx, [0x00960020]
    c.ecx = R32(c.eax);  // 002BC40F mov ecx, [eax]
    c.edx = R32(c.edx + 0x678u);  // 002BC411 mov edx, [edx+0x678]
    W32(c.ecx + 0x34u, c.edx);  // 002BC417 mov [ecx+0x34], edx
    c.ecx = R32(c.eax);  // 002BC41A mov ecx, [eax]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002BC45B;  // 002BC420 jnl 0x002BC45B
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));  // 002BC422 mov dl, byte ptr [eax+0x0A]
    if ((c.edx & 0xFF) == 0) goto loc_002BC45B;  // 002BC427 jz 0x002BC45B
    c.edx = R32(0x960020u);  // 002BC429 mov edx, [0x00960020]
    if (R32(c.edx + 0x94u) == 0x5u) {  // 002BC436 jnz 0x002BC444
        W32(c.ecx + 0x4ECu, 0x13u);  // 002BC438 mov dword ptr [ecx+0x4EC], 0x13
        goto loc_002BC45B;  // 002BC442 jmp 0x002BC45B
    }
    c.edx = R32(c.ecx + 0x4ECu);  // 002BC444 mov edx, [ecx+0x4EC]
    c.edx = ~c.edx;  // 002BC44A not edx
    c.edx = c.edx & 0x200u;  // 002BC44C and edx, 0x200
    c.edx = c.edx | 0x13u;  // 002BC452 or edx, 0x13
    W32(c.ecx + 0x4ECu, c.edx);  // 002BC455 mov [ecx+0x4EC], edx
loc_002BC45B:
    c.eax = R32(c.eax);  // 002BC45B mov eax, [eax]
    c.ecx = R32(c.eax + 0xC4u);  // 002BC45D mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BC463 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0xA0u);  // 002BC466 mov dword ptr [eax+ecx*4+0xC8], 0xA0
    c.edx = R32(c.eax + 0xC4u);  // 002BC471 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BC477 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BC47A mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BC485 inc [eax+0xC4]
loc_002BC48B:
    c.esi = Pop(c);  // 002BC48B pop esi
    return Ret(c);  // 002BC48C ret
loc_002C25E0:
    c.eax = R32(0x960020u);  // 002C25E0 mov eax, [0x00960020]
    c.eax = R32(c.eax + 0x98u);  // 002C25E5 mov eax, [eax+0x98]
    if (c.eax != 0x3u) {  // 002C25EE jz 0x002C25F5
        if (c.eax != 0x8u) goto loc_002C266D;  // 002C25F3 jnz 0x002C266D
    }
    c.ecx = R32(0x92EFF4u);  // 002C25F5 mov ecx, [0x0092EFF4]
    c.ecx = R32(c.ecx);  // 002C25FB mov ecx, [ecx]
    Push(c, c.esi);  // 002C25FD push esi
    c.esi = R32(c.ecx + 0x84u);  // 002C25FE mov esi, [ecx+0x84]
    c.eax = c.esi - 0x1u;  // 002C2604 lea eax, [esi-0x01]
    if (c.eax > 0xAu) goto loc_002C2620;  // 002C260A jnbe 0x002C2620
    c.edx = uint32_t(R8(c.eax + 0x2C267Cu));  // 002C260C movzx edx, byte ptr [eax+0x2C267C]
    switch (R32(c.edx * 4 + 0x2C2670u)) {  // 002C2613 jmp [edx*4+0x2C2670]
    case 0x2C266Cu: goto loc_002C266C;
    case 0x2C261Au: goto loc_002C261A;
    case 0x2C2620u: goto loc_002C2620;
    default: return Jump(c, R32(c.edx * 4 + 0x2C2670u));
    }
loc_002C261A:
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x20u) != 0) goto loc_002C266C;  // 002C261E jnz 0x002C266C
loc_002C2620:
    c.edx = R32(c.ecx + 0x2Cu);  // 002C2620 mov edx, [ecx+0x2C]
    c.edx = c.edx & 0x20u;  // 002C2623 and edx, 0x20
    if (c.edx == 0) goto loc_002C2648;  // 002C2626 jz 0x002C2648
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002C2628 movss xmm0, dword ptr [ecx+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002C2637 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C2648;  // 002C263B jnp 0x002C2648
    if (c.esi == 0xCu) goto loc_002C2648;  // 002C2640 jz 0x002C2648
    c.esi = Pop(c);  // 002C2642 pop esi
    goto loc_002BC3D0;  // 002C2643 jmp 0x002BC3D0
loc_002C2648:
    if (c.edx != 0) goto loc_002C266C;  // 002C264A jnz 0x002C266C
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002C264C movss xmm0, dword ptr [ecx+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C265B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C266C;  // 002C265F jnp 0x002C266C
    if (c.esi == 0xDu) goto loc_002C266C;  // 002C2664 jz 0x002C266C
    c.esi = Pop(c);  // 002C2666 pop esi
    goto loc_002BC310;  // 002C2667 jmp 0x002BC310
loc_002C266C:
    c.esi = Pop(c);  // 002C266C pop esi
loc_002C266D:
    return Ret(c);  // 002C266D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C25E0) { decomp::exact::PM_Weapon_CheckAdsTransition(ctx); }

namespace decomp::exact {
// the rechamber of a weapon that needs it (def +0x6d8, its bit in ps +0x400): asked to end (the argument) in state 4,
// the bit cleared with event 0xa8 (1 while the weapon time still runs); when the weapon is free, state 4 ends in ready
// and from ready the rechamber starts (state 4, legs 7 aimed or 4, time def +0x5e0, delay +0x5e4 when shorter else
// 1, event 0xa7); 0 otherwise
static void PM_UpdateWeaponRechamber(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x960020u);  // 002C28F0 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x6D8u);  // 002C28F5 mov ecx, [eax+0x6D8]
    ua = c.ecx;
    Push(c, c.ebx);  // 002C28FD push ebx
    Push(c, c.ebp);  // 002C28FE push ebp
    Push(c, c.esi);  // 002C28FF push esi
    if (ua == 0) goto loc_002C2A96;  // 002C2900 jz 0x002C2A96
    c.esi = R32(0x92EFF4u);  // 002C2906 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002C290C mov eax, [esi]
    c.edx = R32(c.eax + 0x80u);  // 002C290E mov edx, [eax+0x80]
    c.ecx = c.edx;  // 002C2914 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002C2916 and ecx, 0x1F
    c.ebx = 0x1u;  // 002C2919 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 002C291E shl ebx, cl
    c.ecx = c.edx;  // 002C2920 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C2922 sar ecx, 0x05
    if ((R32(c.eax + c.ecx * 4 + 0x400u) & c.ebx) == 0) goto loc_002C2A96;  // 002C292C jz 0x002C2A96
    c.ecx = R32(c.eax + 0x84u);  // 002C2932 mov ecx, [eax+0x84]
    c.ebx = 0x4u;  // 002C2938 mov ebx, 0x04
    if (c.ecx != c.ebx) goto loc_002C29B0;  // 002C293F jnz 0x002C29B0
    c.ecx = R32(c.esp + 0x10u);  // 002C2941 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_002C29B0;  // 002C2947 jz 0x002C29B0
    c.ecx = c.edx;  // 002C2949 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C294B sar ecx, 0x05
    c.ebp = R32(c.eax + c.ecx * 4 + 0x400u);  // 002C294E mov ebp, [eax+ecx*4+0x400]
    c.eax = c.eax + c.ecx * 4 + 0x400u;  // 002C2955 lea eax, [eax+ecx*4+0x400]
    c.ecx = c.edx;  // 002C295C mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002C295E and ecx, 0x1F
    c.edx = 0x1u;  // 002C2961 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002C2966 shl edx, cl
    c.edx = ~c.edx;  // 002C2968 not edx
    c.ebp = c.ebp & c.edx;  // 002C296A and ebp, edx
    W32(c.eax, c.ebp);  // 002C296C mov [eax], ebp
    c.eax = R32(c.esi);  // 002C296E mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002C2970 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002C2976 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0xA8u);  // 002C2979 mov dword ptr [eax+ecx*4+0xC8], 0xA8
    c.edx = R32(c.eax + 0xC4u);  // 002C2984 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002C298A and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002C298D mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002C2998 inc [eax+0xC4]
    c.eax = R32(c.esi);  // 002C299E mov eax, [esi]
    c.ecx = R32(c.eax + 0x34u);  // 002C29A0 mov ecx, [eax+0x34]
    if (c.ecx == 0) goto loc_002C29EB;  // 002C29A5 jz 0x002C29EB
    c.esi = Pop(c);  // 002C29A7 pop esi
    c.ebp = Pop(c);  // 002C29A8 pop ebp
    c.eax = 0x1u;  // 002C29A9 mov eax, 0x01
    c.ebx = Pop(c);  // 002C29AE pop ebx
    return Ret(c);  // 002C29AF ret
loc_002C29B0:
    c.ecx = R32(c.eax + 0x34u);  // 002C29B0 mov ecx, [eax+0x34]
    if (c.ecx == 0) goto loc_002C29EB;  // 002C29B5 jz 0x002C29EB
    c.ecx = R32(c.eax + 0x84u);  // 002C29B7 mov ecx, [eax+0x84]
    if (c.ecx == 0x3u) goto loc_002C2A96;  // 002C29C0 jz 0x002C2A96
    if (c.ecx == c.ebx) goto loc_002C2A96;  // 002C29C8 jz 0x002C2A96
    if (c.ecx == 0xAu) goto loc_002C2A96;  // 002C29D1 jz 0x002C2A96
    if (c.ecx == 0xBu) goto loc_002C2A96;  // 002C29DA jz 0x002C2A96
    c.ecx = R32(c.eax + 0x38u);  // 002C29E0 mov ecx, [eax+0x38]
    if (c.ecx != 0) goto loc_002C2A96;  // 002C29E5 jnz 0x002C2A96
loc_002C29EB:
    c.ecx = R32(c.eax + 0x84u);  // 002C29EB mov ecx, [eax+0x84]
    if (c.ecx == c.ebx) {  // 002C29F3 jnz 0x002C2A00
        CallAt(c, 0x002BC570, 0x002C29FA);  // 002C29F5 call 0x002BC570
        c.esi = Pop(c);  // 002C29FA pop esi
        c.ebp = Pop(c);  // 002C29FB pop ebp
        c.eax = 0u;  // 002C29FC xor eax, eax
        c.ebx = Pop(c);  // 002C29FE pop ebx
        return Ret(c);  // 002C29FF ret
    }
    if (c.ecx != 0) goto loc_002C2A96;  // 002C2A02 jnz 0x002C2A96
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002C2A08 movss xmm0, dword ptr [eax+0x88]
    fa = c.xmm[0].f[0]; fb = F(0x83EB58u);
    c.ecx = 0x7u;  // 002C2A17 mov ecx, 0x07
    if (!(fa > fb)) {  // 002C2A1C jnbe 0x002C2A20
        c.ecx = c.ebx;  // 002C2A1E mov ecx, ebx
    }
    CallAt(c, 0x002AC7E0, 0x002C2A25);  // 002C2A20 call 0x002AC7E0
    c.eax = R32(c.esi);  // 002C2A25 mov eax, [esi]
    W32(c.eax + 0x84u, c.ebx);  // 002C2A27 mov [eax+0x84], ebx
    c.edx = R32(0x960020u);  // 002C2A2D mov edx, [0x00960020]
    c.ecx = R32(c.esi);  // 002C2A33 mov ecx, [esi]
    c.eax = R32(c.edx + 0x5E0u);  // 002C2A35 mov eax, [edx+0x5E0]
    W32(c.ecx + 0x34u, c.eax);  // 002C2A3B mov [ecx+0x34], eax
    c.ecx = R32(0x960020u);  // 002C2A3E mov ecx, [0x00960020]
    c.eax = R32(c.ecx + 0x5E4u);  // 002C2A44 mov eax, [ecx+0x5E4]
    if (c.eax == 0) goto loc_002C2A5D;  // 002C2A4C jz 0x002C2A5D
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x5E0u))) goto loc_002C2A5D;  // 002C2A54 jnl 0x002C2A5D
    c.ecx = R32(c.esi);  // 002C2A56 mov ecx, [esi]
    W32(c.ecx + 0x38u, c.eax);  // 002C2A58 mov [ecx+0x38], eax
    goto loc_002C2A66;  // 002C2A5B jmp 0x002C2A66
loc_002C2A5D:
    c.edx = R32(c.esi);  // 002C2A5D mov edx, [esi]
    W32(c.edx + 0x38u, 0x1u);  // 002C2A5F mov dword ptr [edx+0x38], 0x01
loc_002C2A66:
    c.esi = R32(c.esi);  // 002C2A66 mov esi, [esi]
    c.eax = R32(c.esi + 0xC4u);  // 002C2A68 mov eax, [esi+0xC4]
    c.eax = c.eax & 0x3u;  // 002C2A6E and eax, 0x03
    W32(c.esi + c.eax * 4 + 0xC8u, 0xA7u);  // 002C2A71 mov dword ptr [esi+eax*4+0xC8], 0xA7
    c.ecx = R32(c.esi + 0xC4u);  // 002C2A7C mov ecx, [esi+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002C2A82 and ecx, 0x03
    W32(c.esi + c.ecx * 4 + 0xD8u, 0x0u);  // 002C2A85 mov dword ptr [esi+ecx*4+0xD8], 0x00
    W32(c.esi + 0xC4u, R32(c.esi + 0xC4u) + 1u);  // 002C2A90 inc [esi+0xC4]
loc_002C2A96:
    c.esi = Pop(c);  // 002C2A96 pop esi
    c.ebp = Pop(c);  // 002C2A97 pop ebp
    c.eax = 0u;  // 002C2A98 xor eax, eax
    c.ebx = Pop(c);  // 002C2A9A pop ebx
    return Ret(c);  // 002C2A9B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C28F0) { decomp::exact::PM_UpdateWeaponRechamber(ctx); }

namespace decomp::exact {
// the jump: half a second after the last landing (ps +0x70), not with move flag 0x800, not heading for the crouched
// or standing view height, not aiming a class 3 weapon, with an up move (pm +0x1a) of 10 or more (cleared instead
// with flag 8): PM_StartJump(39); off a ladder (flag 0x10) the upward speed scaled by 0x0083eb58 and the velocity
// (0x0083ebe8) along the flat forward (pml +0), first pushed off the ladder's plane (ps +0x64) when facing into it;
// the jump event, and ps +0x4f0 raised by 0x00830c1c up to 0x0083eb8c; 1 when jumping
static void PM_CheckJump(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002C2C80 sub esp, 0x0C
    Push(c, c.ebx);  // 002C2C83 push ebx
    c.ebx = R32(0x92EFF4u);  // 002C2C84 mov ebx, [0x0092EFF4]
    c.eax = R32(c.ebx);  // 002C2C8A mov eax, [ebx]
    c.ecx = R32(c.ebx + 0x4u);  // 002C2C8C mov ecx, [ebx+0x04]
    Push(c, c.esi);  // 002C2C8F push esi
    c.ecx = c.ecx - R32(c.eax + 0x70u);  // 002C2C90 sub ecx, [eax+0x70]
    if (int32_t(c.ecx) < int32_t(0x1F4u)) goto loc_002C2CE5;  // 002C2C99 jl 0x002C2CE5
    c.edx = R32(c.eax + 0x2Cu);  // 002C2C9B mov edx, [eax+0x2C]
    if ((((c.edx >> 8) & 0xFF) & 0x8u) != 0) goto loc_002C2CE5;  // 002C2CA1 jnz 0x002C2CE5
    c.ecx = R32(c.eax + 0xA8u);  // 002C2CA3 mov ecx, [eax+0xA8]
    if (c.ecx == R32(c.eax + 0x424u)) goto loc_002C2CE5;  // 002C2CAF jz 0x002C2CE5
    if (c.ecx == R32(c.eax + 0x420u)) goto loc_002C2CE5;  // 002C2CB7 jz 0x002C2CE5
    if (((c.edx & 0xFF) & 0x20u) != 0) {  // 002C2CBC jz 0x002C2CD6
        c.ecx = R32(0x95F4D8u);  // 002C2CBE mov ecx, [0x0095F4D8]
        c.eax = R32(c.eax + 0x80u);  // 002C2CC4 mov eax, [eax+0x80]
        c.eax = R32(c.ecx + c.eax * 4);  // 002C2CCA mov eax, [ecx+eax*4]
        if (R32(c.eax + 0x98u) == 0x3u) goto loc_002C2CE5;  // 002C2CD4 jz 0x002C2CE5
    }
    if (int8_t(uint32_t(R8(c.ebx + 0x1Au))) < int8_t(0xAu)) goto loc_002C2CE5;  // 002C2CDA jl 0x002C2CE5
    if (((c.edx & 0xFF) & 0x8u) == 0) goto loc_002C2CED;  // 002C2CDF jz 0x002C2CED
    W8(c.ebx + 0x1Au, uint8_t(0x0u));  // 002C2CE1 mov byte ptr [ebx+0x1A], 0x00
loc_002C2CE5:
    c.esi = Pop(c);  // 002C2CE5 pop esi
    c.eax = 0u;  // 002C2CE6 xor eax, eax
    c.ebx = Pop(c);  // 002C2CE8 pop ebx
    c.esp = c.esp + 0xCu;  // 002C2CE9 add esp, 0x0C
    return Ret(c);  // 002C2CEC ret
loc_002C2CED:
    Push(c, 0x421C0000u);  // 002C2CED push 0x421C0000
    CallAt(c, 0x002BCCC0, 0x002C2CF7);  // 002C2CF2 call 0x002BCCC0
    c.eax = R32(c.ebx);  // 002C2CF7 mov eax, [ebx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Cu)));  // 002C2CF9 mov cl, byte ptr [eax+0x2C]
    c.esp = c.esp + 0x4u;  // 002C2CFC add esp, 0x04
    if (((c.ecx & 0xFF) & 0x10u) != 0) {  // 002C2D02 jz 0x002C2E2B
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 002C2D08 movss xmm0, dword ptr [eax+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB58u);  // 002C2D0D mulss xmm0, [0x0083EB58]
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002C2D15 movss [eax+0x18], xmm0
        LoadSS(c, 0, R32(0x95FF80u));  // 002C2D1A movss xmm0, dword ptr [0x0095FF80]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002C2D22 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(0x95FF84u));  // 002C2D28 movss xmm0, dword ptr [0x0095FF84]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002C2D30 movss [esp+0x0C], xmm0
        c.xmm[0] = X86Xmm{};  // 002C2D36 xorps xmm0, xmm0
        Push(c, c.edi);  // 002C2D39 push edi
        c.esi = c.esp + 0xCu;  // 002C2D3A lea esi, [esp+0x0C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C2D3E movss [esp+0x14], xmm0
        CallAt(c, 0x00297770, 0x002C2D49);  // 002C2D44 call 0x00297770
        c.edi = R32(c.ebx);  // 002C2D49 mov edi, [ebx]
        LoadSS(c, 0, R32(c.edi + 0x64u));  // 002C2D4B movss xmm0, dword ptr [edi+0x64]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95FF80u);  // 002C2D50 mulss xmm0, [0x0095FF80]
        LoadSS(c, 1, R32(c.edi + 0x6Cu));  // 002C2D58 movss xmm1, dword ptr [edi+0x6C]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95FF88u);  // 002C2D5D mulss xmm1, [0x0095FF88]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002C2D65 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.edi + 0x68u));  // 002C2D69 movss xmm1, dword ptr [edi+0x68]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x95FF84u);  // 002C2D6E mulss xmm1, [0x0095FF84]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002C2D76 addss xmm0, xmm1
        c.xmm[1] = X86Xmm{};  // 002C2D7A xorps xmm1, xmm1
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002C2D80 jbe 0x002C2DFC
            LoadSS(c, 1, R32(c.esp + 0xCu));  // 002C2D82 movss xmm1, dword ptr [esp+0x0C]
            LoadSS(c, 2, R32(c.esp + 0x14u));  // 002C2D88 movss xmm2, dword ptr [esp+0x14]
            LoadSS(c, 0, R32(c.edi + 0x64u));  // 002C2D8E movss xmm0, dword ptr [edi+0x64]
            LoadSS(c, 3, R32(c.edi + 0x6Cu));  // 002C2D93 movss xmm3, dword ptr [edi+0x6C]
            LoadSS(c, 4, R32(c.edi + 0x68u));  // 002C2D98 movss xmm4, dword ptr [edi+0x68]
            c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002C2D9D mulss xmm0, xmm1
            c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002C2DA1 mulss xmm3, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002C2DA5 addss xmm0, xmm3
            LoadSS(c, 3, R32(c.esp + 0x10u));  // 002C2DA9 movss xmm3, dword ptr [esp+0x10]
            c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 002C2DAF mulss xmm4, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002C2DB3 addss xmm0, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC5Cu);  // 002C2DB7 mulss xmm0, [0x0083EC5C]
            LoadSS(c, 4, R32(c.edi + 0x64u));  // 002C2DBF movss xmm4, dword ptr [edi+0x64]
            c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002C2DC4 mulss xmm4, xmm0
            c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 002C2DC8 addss xmm4, xmm1
            c.xmm[1] = c.xmm[0];  // 002C2DCC movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edi + 0x68u);  // 002C2DCF mulss xmm1, [edi+0x68]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + 0x6Cu);  // 002C2DD4 mulss xmm0, [edi+0x6C]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 002C2DD9 addss xmm1, xmm3
            c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002C2DDD addss xmm0, xmm2
            c.esi = c.esp + 0xCu;  // 002C2DE1 lea esi, [esp+0x0C]
            W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 002C2DE5 movss [esp+0x0C], xmm4
            W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002C2DEB movss [esp+0x10], xmm1
            W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C2DF1 movss [esp+0x14], xmm0
            CallAt(c, 0x00297770, 0x002C2DFC);  // 002C2DF7 call 0x00297770
        }
        LoadSS(c, 2, R32(0x83EBE8u));  // 002C2DFC movss xmm2, dword ptr [0x0083EBE8]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C2E04 movss xmm0, dword ptr [esp+0x0C]
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 002C2E0A movss xmm1, dword ptr [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002C2E10 mulss xmm0, xmm2
        W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C2E14 movss [edi+0x10], xmm0
        c.ecx = R32(c.ebx);  // 002C2E19 mov ecx, [ebx]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002C2E1B mulss xmm1, xmm2
        W32(c.ecx + 0x14u, c.xmm[1].u[0]);  // 002C2E1F movss [ecx+0x14], xmm1
        c.eax = R32(c.ebx);  // 002C2E24 mov eax, [ebx]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002C2E26 and dword ptr [eax+0x2C], 0xFFFFFFEF
        c.edi = Pop(c);  // 002C2E2A pop edi
    }
    CallAt(c, 0x002B6070, 0x002C2E30);  // 002C2E2B call 0x002B6070
    c.ecx = c.eax;  // 002C2E30 mov ecx, eax
    CallAt(c, 0x002B63F0, 0x002C2E37);  // 002C2E32 call 0x002B63F0
    c.eax = R32(c.ebx);  // 002C2E37 mov eax, [ebx]
    LoadSS(c, 0, R32(c.eax + 0x4F0u));  // 002C2E39 movss xmm0, dword ptr [eax+0x4F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);  // 002C2E41 addss xmm0, [0x00830C1C]
    W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 002C2E49 movss [eax+0x4F0], xmm0
    c.ebx = R32(c.ebx);  // 002C2E51 mov ebx, [ebx]
    LoadSS(c, 1, R32(c.ebx + 0x4F0u));  // 002C2E53 movss xmm1, dword ptr [ebx+0x4F0]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002C2E5B movss xmm0, dword ptr [0x0083EB8C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002C2E66 jbe 0x002C2E70
        W32(c.ebx + 0x4F0u, c.xmm[0].u[0]);  // 002C2E68 movss [ebx+0x4F0], xmm0
    }
    c.esi = Pop(c);  // 002C2E70 pop esi
    c.eax = 0x1u;  // 002C2E71 mov eax, 0x01
    c.ebx = Pop(c);  // 002C2E76 pop ebx
    c.esp = c.esp + 0xCu;  // 002C2E77 add esp, 0x0C
    return Ret(c);  // 002C2E7A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C2C80) { decomp::exact::PM_CheckJump(ctx); }


// the command in eax, the player state in edi, the trace function on the stack
namespace decomp::exact {
static void PM_UpdateLean(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002DC3B0 push ebp
    c.ebp = c.esp;  // 002DC3B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DC3B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xACu;  // 002DC3B6 sub esp, 0xAC
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x5u)));  // 002DC3BC mov al, byte ptr [eax+0x05]
    c.ecx = 0u;  // 002DC3BF xor ecx, ecx
    ua = (c.eax & 0xFF); ub = 0x30u;
    Push(c, c.esi);  // 002DC3C3 push esi
    W32(c.esp + 0xA0u, c.ecx);  // 002DC3C4 mov [esp+0xA0], ecx
    W32(c.esp + 0xA4u, c.ecx);  // 002DC3CB mov [esp+0xA4], ecx
    if ((ua & ub) == 0) goto loc_002DC40D;  // 002DC3D2 jz 0x002DC40D
    c.esi = R32(c.edi + 0x2Cu);  // 002DC3D4 mov esi, [edi+0x2C]
    if ((c.esi & 0x4000u) != 0) goto loc_002DC40D;  // 002DC3DD jnz 0x002DC40D
    c.edx = R32(c.edi + 0x24u);  // 002DC3DF mov edx, [edi+0x24]
    if (int32_t(c.edx) >= int32_t(0x4u)) goto loc_002DC40D;  // 002DC3E5 jnl 0x002DC40D
    if (R32(c.edi + 0x60u) == c.ecx) {  // 002DC3EA jnz 0x002DC3F1
        if (c.edx != 0x1u) goto loc_002DC40D;  // 002DC3EF jnz 0x002DC40D
    }
    if (((c.eax & 0xFF) & 0x10u) == 0) goto loc_002DC400;  // 002DC3F3 jz 0x002DC400
    if ((c.esi & 0x400000u) != 0) goto loc_002DC400;  // 002DC3FB jnz 0x002DC400
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 002DC3FD or ecx, 0xFFFFFFFF
loc_002DC400:
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_002DC40D;  // 002DC402 jz 0x002DC40D
    if ((c.esi & 0x800000u) != 0) goto loc_002DC40D;  // 002DC40A jnz 0x002DC40D
    c.ecx = c.ecx + 1u;  // 002DC40C inc ecx
loc_002DC40D:
    if ((R32(c.edi + 0xC0u) & 0x106000u) == 0) {  // 002DC417 jnz 0x002DC436
        if ((uint32_t(R8(c.edi + 0x2Cu)) & 0x20u) == 0) goto loc_002DC438;  // 002DC41D jz 0x002DC438
        c.eax = R32(0x95F4D8u);  // 002DC41F mov eax, [0x0095F4D8]
        c.edx = R32(c.edi + 0x80u);  // 002DC424 mov edx, [edi+0x80]
        c.edx = R32(c.eax + c.edx * 4);  // 002DC42A mov edx, [eax+edx*4]
        if (R32(c.edx + 0x98u) != 0x3u) goto loc_002DC438;  // 002DC434 jnz 0x002DC438
    }
    c.ecx = 0u;  // 002DC436 xor ecx, ecx
loc_002DC438:
    c.eax = R32(c.edi + 0xA8u);  // 002DC438 mov eax, [edi+0xA8]
    if (c.eax != R32(c.edi + 0x424u)) {  // 002DC444 jz 0x002DC456
        ua = c.eax; ub = R32(c.edi + 0x420u);
        LoadSS(c, 2, R32(0x83EC24u));  // 002DC44C movss xmm2, dword ptr [0x0083EC24]
        if (ua == ub) goto loc_002DC45E;  // 002DC454 jz 0x002DC45E
    }
    LoadSS(c, 2, R32(0x83EB24u));  // 002DC456 movss xmm2, dword ptr [0x0083EB24]
loc_002DC45E:
    ua = c.ecx;
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 002DC460 movss xmm0, dword ptr [edi+0x4C]
    c.xmm[3] = X86Xmm{};  // 002DC465 xorps xmm3, xmm3
    if (ua == 0) {  // 002DC468 jnz 0x002DC4C2
        if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002DC46D jbe 0x002DC498
            c.xmm[1].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002DC46F cvtsi2ss xmm1, [0x0095FFA8]
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0A4u);  // 002DC477 mulss xmm1, [0x0083F0A4]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002DC47F mulss xmm1, xmm2
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002DC483 subss xmm0, xmm1
            if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002DC51A;  // 002DC48A jbe 0x002DC51A
            c.xmm[0] = c.xmm[3];  // 002DC490 movaps xmm0, xmm3
            goto loc_002DC51A;  // 002DC493 jmp 0x002DC51A
        }
        if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002DC51A;  // 002DC49B jbe 0x002DC51A
        c.xmm[1].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002DC49D cvtsi2ss xmm1, [0x0095FFA8]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0A4u);  // 002DC4A5 mulss xmm1, [0x0083F0A4]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002DC4AD mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002DC4B1 addss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002DC4B5 movaps xmm0, xmm1
        if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002DC51A;  // 002DC4BB jbe 0x002DC51A
        c.xmm[0] = c.xmm[3];  // 002DC4BD movaps xmm0, xmm3
        goto loc_002DC51A;  // 002DC4C0 jmp 0x002DC51A
    }
    if (int32_t(c.ecx) <= 0) goto loc_002DC4EE;  // 002DC4C2 jle 0x002DC4EE
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002DC4C7 jbe 0x002DC4E4
        c.xmm[1].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002DC4C9 cvtsi2ss xmm1, [0x0095FFA8]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0A0u);  // 002DC4D1 mulss xmm1, [0x0083F0A0]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002DC4D9 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002DC4DD addss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002DC4E1 movaps xmm0, xmm1
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002DC51A;  // 002DC4E7 jbe 0x002DC51A
    c.xmm[0] = c.xmm[2];  // 002DC4E9 movaps xmm0, xmm2
    goto loc_002DC51A;  // 002DC4EC jmp 0x002DC51A
loc_002DC4EE:
    c.xmm[1] = c.xmm[3];  // 002DC4EE movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002DC4F1 subss xmm1, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002DC4F8 jbe 0x002DC512
        c.xmm[4].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002DC4FA cvtsi2ss xmm4, [0x0095FFA8]
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83F0A0u);  // 002DC502 mulss xmm4, [0x0083F0A0]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002DC50A mulss xmm4, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002DC50E subss xmm0, xmm4
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002DC51A;  // 002DC515 jbe 0x002DC51A
    c.xmm[0] = c.xmm[1];  // 002DC517 movaps xmm0, xmm1
loc_002DC51A:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002DC51D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.edi + 0x4Cu, c.xmm[0].u[0]);  // 002DC521 movss [edi+0x4C], xmm0
    if (!EvenParity(ua & ub)) goto loc_002DC6EA;  // 002DC526 jnp 0x002DC6EA
    if (R32(c.edi + 0x24u) == 0x1u) goto loc_002DC6EA;  // 002DC530 jz 0x002DC6EA
    LoadSS(c, 1, R32(c.edi));  // 002DC536 movss xmm1, dword ptr [edi]
    c.edx = R32(c.edi + 0xA0u);  // 002DC53A mov edx, [edi+0xA0]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 002DC540 movss xmm2, dword ptr [edi+0x04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DC545 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 002DC54B mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(c.edi + 0xACu));  // 002DC54F movss xmm0, dword ptr [edi+0xAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x8u);  // 002DC557 addss xmm0, [edi+0x08]
    c.eax = 0u;  // 002DC55C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < 0) ? 1u : 0u);  // 002DC560 setl al
    Push(c, 0x41A00000u);  // 002DC563 push 0x41A00000
    c.ecx = 0x1u;  // 002DC568 mov ecx, 0x01
    Push(c, 0x41800000u);  // 002DC56D push 0x41800000
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002DC572 movss [esp+0x48], xmm1
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002DC578 movss [esp+0x38], xmm1
    Push(c, c.edx);  // 002DC57E push edx
    c.eax = c.eax << 1u;  // 002DC57F shl eax, 0x01
    c.ecx = c.ecx - c.eax;  // 002DC581 sub ecx, eax
    c.esi = c.esp + 0x3Cu;  // 002DC583 lea esi, [esp+0x3C]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 002DC587 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DC58D movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 002DC593 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DC599 movss [esp+0x44], xmm0
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002DC59F cvtsi2ss xmm1, ecx
    CallAt(c, 0x002D9CC0, 0x002DC5A8);  // 002DC5A3 call 0x002D9CC0
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 002DC5A8 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002DC5AE movss xmm0, dword ptr [esp+0x3C]
    c.eax = R32(c.edi + 0x7Cu);  // 002DC5B4 mov eax, [edi+0x7C]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002DC5B7 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 002DC5BD movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DC5C3 movss [esp+0x28], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002DC5C9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002DC5CF movss [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DC5D5 movaps xmm0, [esp+0x1C]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 002DC5DA movss xmm1, dword ptr [esp+0x54]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DC5E0 movaps [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ED78u));  // 002DC5E5 movss xmm0, dword ptr [0x0083ED78]
    Push(c, 0x381C011u);  // 002DC5ED push 0x381C011
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DC5F2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DC5F8 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002DC5FE movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002DC604 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DC60A movaps xmm0, [esp+0x20]
    Push(c, c.eax);  // 002DC60F push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DC610 movaps [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x3F48ACu));  // 002DC615 movss xmm0, dword ptr [0x003F48AC]
    c.ecx = c.esp + 0x44u;  // 002DC61D lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 002DC621 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002DC622 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DC628 movss [esp+0x30], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DC62E movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002DC634 movss [esp+0x28], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DC63A movaps xmm0, [esp+0x28]
    c.edx = c.esp + 0x68u;  // 002DC63F lea edx, [esp+0x68]
    Push(c, c.edx);  // 002DC643 push edx
    c.eax = c.esp + 0x7Cu;  // 002DC644 lea eax, [esp+0x7C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002DC648 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 002DC64E movss xmm1, dword ptr [esp+0x60]
    Push(c, c.eax);  // 002DC654 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DC655 movaps [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002DC65D movss xmm0, dword ptr [esp+0x60]
    c.ecx = c.esp + 0x30u;  // 002DC663 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DC667 movss [esp+0x3C], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002DC66D movss [esp+0x34], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DC673 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DC679 movaps xmm0, [esp+0x30]
    Push(c, c.ecx);  // 002DC67E push ecx
    c.edx = c.esp + 0x94u;  // 002DC67F lea edx, [esp+0x94]
    Push(c, c.edx);  // 002DC686 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DC687 movaps [esp+0x38], xmm0
    CallAt(c, R32(c.ebp + 0x8u), 0x002DC68F);  // 002DC68C call [ebp+0x08]
    x87_push(c, double(F(0x83EB20u)));  // 002DC68F fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 002DC695 fsub [esp+0xB8]
    c.esp = c.esp + 0x28u;  // 002DC69C add esp, 0x28
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002DC69F fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 002DC6A1 fsubr [0x0083EB20]
    FstpF(c, c.esp + 0x2Cu);  // 002DC6A7 fstp [esp+0x2C]
    x87_push(c, double(F(c.edi + 0x4Cu)));  // 002DC6AB fld [edi+0x4C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002DC6AE fabs
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 002DC6B0 fld [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002DC6B4 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002DC6B6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002DC6B8 fstp st0
    if (!(da > db)) goto loc_002DC6EA;  // 002DC6BA jbe 0x002DC6EA
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 002DC6BC movss xmm0, dword ptr [edi+0x4C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DC6C1 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 002DC6C7 mov ecx, [esp+0x4C]
    c.eax = 0u;  // 002DC6CB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < 0) ? 1u : 0u);  // 002DC6CF setl al
    c.ecx = 0x1u;  // 002DC6D2 mov ecx, 0x01
    c.eax = c.eax << 1u;  // 002DC6D7 shl eax, 0x01
    c.ecx = c.ecx - c.eax;  // 002DC6D9 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002DC6DB cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 002DC6DF mulss xmm0, [esp+0x2C]
    W32(c.edi + 0x4Cu, c.xmm[0].u[0]);  // 002DC6E5 movss [edi+0x4C], xmm0
loc_002DC6EA:
    c.esi = Pop(c);  // 002DC6EA pop esi
    c.esp = c.ebp;  // 002DC6EB mov esp, ebp
    c.ebp = Pop(c);  // 002DC6ED pop ebp
    return Ret(c);  // 002DC6EE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DC3B0) { decomp::exact::PM_UpdateLean(ctx); }


// ---- from bg_pmove_view.cpp ----
// The player's view angles for a move: PM_UpdateViewAngles, the user command's angles plus the delta angles, with
// the pitch limit, a turret's or vehicle's arcs, the ladder's yaw arc, the prone yaw and pitch limits, then the
// sticky aim and the lean.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function keeps its values in xmm registers across calls the way the game's code does (the callees read some
// of them, and the sticky aim at the end may leave them as they are for the caller), so the code below works on the
// thread's xmm registers by name, in the game's order, and keeps ebx, esi and edx as the game has them at each call
// (the callees save them in their frames, and edx can reach the caller through the sticky aim's override).
namespace decomp {
namespace {
constexpr uint32_t kLadderArc = 0x009352A4;      // the yaw arc on a ladder, in degrees (an int)
constexpr uint32_t kProneArc = 0x0092E95C;       // the prone yaw arc, in degrees (an int)
constexpr uint32_t kProneArcClass3 = 0x00927DFC;  // the same with a weapon of class 3
constexpr uint32_t kDebugDraw = 0x00950BCC;      // nonzero: a debug line along the view
constexpr uint32_t kFrametime = 0x0095FFA4;      // pml.frametime

constexpr uint32_t kToShort = 0x0083EBD8;  // 65536 / 360
constexpr uint32_t kToDeg = 0x0083EBD4;    // 360 / 65536
constexpr uint32_t k360 = 0x0083EBCC, k180 = 0x0083EB60, kMinus180 = 0x0083EBD0;
constexpr uint32_t kOne = 0x0083EB20, kMinusOne = 0x0083EB34;
constexpr uint32_t k45 = 0x0083EF1C, kMinus45 = 0x0083EF18;

constexpr uint32_t kUpdateLean = 0x002DC3B0;      // PM_UpdateLean(eax cmd, edi ps; trace)
constexpr uint32_t kVecToYaw = 0x002A1830;        // vectoyaw(ecx vec) -> xmm0
constexpr uint32_t kSinCos = 0x000110F0;          // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kDebugLine = 0x002B2F20;       // DebugDraw_AddLine(eax b; a, colour, ...)
constexpr uint32_t kCheckProneTurn = 0x002E2E40;  // PM_CheckProneTurn(eax ps, xmm0 yaw; trace) -> eax
constexpr uint32_t kCheckProneValid = 0x002DC6F0;  // BG_CheckProneValid(eax 0; 9 arguments) -> eax
constexpr uint32_t kStickyAim = 0x002DB7D0;       // the sticky aim (ecx ps; cmd, old cmd), src/game/aim_assist.cpp

// fld a; fld b; (fxch st1;) fcomip st0, st1; fstp st0: the pair compared, left in the x87 registers as the game
// leaves them; st0 is b, or a after the exchange
struct X87Pair {
    double st0, st1;
};

}  // namespace

}  // namespace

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

}  // namespace
}  // namespace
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

// BG_PlayerStateToEntityStateExtraPolate (002BCDF0): the player state copied into an entity state, extrapolated (in:
// EAX, ECX)
void BG_PlayerStateToEntityStateExtraPolate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    W32(c.eax + 0x14u, 0x3u);
    c.edx = R32(c.ecx);
    W32(c.eax + 0x20u, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.eax + 0x24u, c.edx);
    c.edx = R32(c.ecx + 0x8u);
    W32(c.eax + 0x28u, c.edx);
    c.edx = R32(c.ecx + 0x10u);
    W32(c.eax + 0x2Cu, c.edx);
    c.edx = R32(c.ecx + 0x14u);
    W32(c.eax + 0x30u, c.edx);
    c.edx = R32(c.ecx + 0x18u);
    W32(c.eax + 0x34u, c.edx);
    c.edx = R32(c.esp + 0x10u);
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x1Cu, 0x32u);
    W32(c.eax + 0x38u, 0x1u);
    c.edx = R32(c.ecx + 0x9Cu);
    W32(c.eax + 0x44u, c.edx);
    c.edx = R32(c.ecx + 0xA0u);
    W32(c.eax + 0x48u, c.edx);
    c.edx = R32(c.ecx + 0xA4u);
    W32(c.eax + 0x4Cu, c.edx);
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x78u)));
    W32(c.eax + 0x94u, c.xmm[0].u[0]);
    c.edx = R32(c.ecx + 0xC0u);
    W32(c.eax + 0x10u, c.edx);
    c.esi = R32(c.ecx + 0xFCu);
    c.edx = R32(c.ecx + 0xC4u);
    c.edi = c.esi;
    ua = c.edi; ub = c.edx;
    c.edi = c.edi - c.edx;
    if (int32_t(ua - ub) < 0) {
        c.edi = c.edx;
        c.edi = c.edi - c.esi;
        if (int32_t(c.edi) > int32_t(0x4u)) {
            c.edx = c.edx + 0xFFFFFFFCu;
            W32(c.ecx + 0xFCu, c.edx);
        }
        c.edx = R32(c.ecx + 0xFCu);
        c.edx = c.edx & 0x3u;
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 4 + 0xD8u)));
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));
        W32(c.ecx + 0xFCu, R32(c.ecx + 0xFCu) + 1u);
        goto loc_002BCEA6;
    }
    W8(c.eax + 0x4u, uint8_t(0x0u));
loc_002BCEA6:
    c.edx = R32(c.ecx + 0xC4u);
    c.esi = R32(c.ecx + 0xE8u);
    c.esi = c.esi - c.edx;
    if (int32_t(c.esi) > 0) {
        W32(c.ecx + 0xE8u, c.edx);
    }
    c.ebx = R32(c.ecx + 0xE8u);
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x10u, c.ebx);
    if (ua == ub) goto loc_002BCF68;
    Push(c, c.ebp);
    c.ebp = R32(0x8D2188u);
    goto loc_002BCEE0;
loc_002BCEE0:
    c.edi = c.ebx;
    c.edi = c.edi & 0x3u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));
    c.esi = 0u;
    if (int32_t(R32(c.ebp)) <= int32_t(c.esi)) goto loc_002BCF11;
    c.ebx = (c.edx & 0xFF);
    c.edx = R32(c.ebp);
    c.esp = c.esp;
loc_002BCF00:
    if (c.edx != c.ebx) {
        c.edx = R32(c.ebp + c.esi * 4 + 0x4u);
        c.esi = c.esi + 1u;
        if (int32_t(c.edx) > 0) goto loc_002BCF00;
    }
    c.ebx = R32(c.esp + 0x14u);
loc_002BCF11:
    if (int32_t(R32(c.ebp + c.esi * 4)) < int32_t(0x0u)) {
        SetLow8(c.edx, uint32_t(R8(c.ecx + c.edi * 4 + 0xC8u)));
        c.esi = R32(c.eax + 0xB0u);
        c.esi = c.esi & 0x3u;
        W8(c.esi + c.eax * 1 + 0xB4u, uint8_t((c.edx & 0xFF)));
        c.edx = R32(c.eax + 0xB0u);
        W32(c.esp + 0x14u, c.ecx);
        SetLow8(c.ecx, uint32_t(R8(c.ecx + c.edi * 4 + 0xD8u)));
        c.edx = c.edx & 0x3u;
        W8(c.edx + c.eax * 1 + 0xB8u, uint8_t((c.ecx & 0xFF)));
        W32(c.eax + 0xB0u, R32(c.eax + 0xB0u) + 1u);
        c.ecx = R32(c.esp + 0x14u);
    }
    c.edx = R32(c.ecx + 0xC4u);
    c.ebx = c.ebx + 1u;
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x14u, c.ebx);
    if (ua != ub) goto loc_002BCEE0;
    c.ebp = Pop(c);
loc_002BCF68:
    c.edx = R32(c.ecx + 0xC4u);
    W32(c.ecx + 0xE8u, c.edx);
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x80u)));
    c.edi = Pop(c);
    W8(c.eax + 0x3u, uint8_t((c.edx & 0xFF)));
    c.ecx = R32(c.ecx + 0x60u);
    c.esi = Pop(c);
    W32(c.eax + 0xCu, c.ecx);
    W8(c.eax, uint8_t(0x1u));
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// BG_SetupAltWeaponIndices (002ACC10): each weapon's alternate weapon index set up
static void BG_SetupAltWeaponIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4D4u);  // 002ACC10 mov ecx, [0x0095F4D4]
    c.edx = R32(0x95F4D8u);  // 002ACC16 mov edx, [0x0095F4D8]
    c.esp = c.esp - 0x8u;  // 002ACC1C sub esp, 0x08
    c.eax = 0x1u;  // 002ACC1F mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 002ACC26 push esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACC42;  // 002ACC27 jl 0x002ACC42
    c.esp = c.esp;  // 002ACC29 lea esp, [esp]
loc_002ACC30:
    c.esi = R32(c.edx + c.eax * 4);  // 002ACC30 mov esi, [edx+eax*4]
    c.eax = c.eax + 1u;  // 002ACC33 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x718u, 0x0u);  // 002ACC36 mov dword ptr [esi+0x718], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ACC30;  // 002ACC40 jle 0x002ACC30
loc_002ACC42:
    c.eax = 0x1u;  // 002ACC42 mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002ACC49 mov [esp+0x04], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACDA0;  // 002ACC4D jl 0x002ACDA0
    Push(c, c.ebx);  // 002ACC53 push ebx
    Push(c, c.ebp);  // 002ACC54 push ebp
    Push(c, c.edi);  // 002ACC55 push edi
    goto loc_002ACC60;  // 002ACC56 jmp 0x002ACC60
loc_002ACC60:
    c.esi = R32(c.edx + c.eax * 4);  // 002ACC60 mov esi, [edx+eax*4]
    c.edi = R32(c.esi + 0x718u);  // 002ACC63 mov edi, [esi+0x718]
    ua = c.edi;
    c.eax = c.esi + 0x718u;  // 002ACC6B lea eax, [esi+0x718]
    W32(c.esp + 0x14u, c.esi);  // 002ACC71 mov [esp+0x14], esi
    if (ua != 0) goto loc_002ACD8C;  // 002ACC75 jnz 0x002ACD8C
    c.edi = R32(c.esi + 0x714u);  // 002ACC7B mov edi, [esi+0x714]
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_002ACD8C;  // 002ACC84 jz 0x002ACD8C
    if (R32(c.eax) != 0x0u) goto loc_002ACD8C;  // 002ACC8D jnz 0x002ACD8C
    c.ebx = c.eax;  // 002ACC93 mov ebx, eax
    goto loc_002ACCA0;  // 002ACC95 jmp 0x002ACCA0
loc_002ACCA0:
    c.ebp = 0x1u;  // 002ACCA0 mov ebp, 0x01
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_002ACD2E;  // 002ACCA7 jl 0x002ACD2E
    c.ecx = c.ecx;  // 002ACCAD lea ecx, [ecx]
loc_002ACCB0:
    c.eax = R32(0x95F4D8u);  // 002ACCB0 mov eax, [0x0095F4D8]
    c.edi = R32(c.eax + c.ebp * 4);  // 002ACCB5 mov edi, [eax+ebp*4]
    c.ecx = R32(c.edi + 0x8u);  // 002ACCB8 mov ecx, [edi+0x08]
    c.edx = R32(c.esi + 0x714u);  // 002ACCBB mov edx, [esi+0x714]
    Push(c, c.ecx);  // 002ACCC1 push ecx
    Push(c, c.edx);  // 002ACCC2 push edx
    CallAt(c, 0x001F1443, 0x002ACCC8);  // 002ACCC3 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002ACCC8 add esp, 0x08
    if (c.eax != 0) {  // 002ACCCD jz 0x002ACCDC
        c.ecx = R32(0x95F4D4u);  // 002ACCCF mov ecx, [0x0095F4D4]
        c.ebp = c.ebp + 1u;  // 002ACCD5 inc ebp
        if (int32_t(c.ebp) <= int32_t(c.ecx)) goto loc_002ACCB0;  // 002ACCD8 jle 0x002ACCB0
        goto loc_002ACD2E;  // 002ACCDA jmp 0x002ACD2E
    }
    c.eax = R32(c.esi + 0x9Cu);  // 002ACCDC mov eax, [esi+0x9C]
    W32(c.ebx, c.ebp);  // 002ACCE2 mov [ebx], ebp
    if (c.eax != R32(c.edi + 0x9Cu)) {  // 002ACCEA jz 0x002ACD03
        c.ecx = R32(c.edi + 0x8u);  // 002ACCEC mov ecx, [edi+0x08]
        c.edx = R32(c.esi + 0x8u);  // 002ACCEF mov edx, [esi+0x08]
        Push(c, c.ecx);  // 002ACCF2 push ecx
        Push(c, c.edx);  // 002ACCF3 push edx
        Push(c, 0x835510u);  // 002ACCF4 push 0x835510
        Push(c, 0x1u);  // 002ACCF9 push 0x01
        CallAt(c, 0x002938F0, 0x002ACD00);  // 002ACCFB call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002ACD00 add esp, 0x10
    }
    c.eax = R32(c.esi + 0xA0u);  // 002ACD03 mov eax, [esi+0xA0]
    if (c.eax != R32(c.edi + 0xA0u)) {  // 002ACD0F jz 0x002ACD28
        c.ecx = R32(c.edi + 0x8u);  // 002ACD11 mov ecx, [edi+0x08]
        c.edx = R32(c.esi + 0x8u);  // 002ACD14 mov edx, [esi+0x08]
        Push(c, c.ecx);  // 002ACD17 push ecx
        Push(c, c.edx);  // 002ACD18 push edx
        Push(c, 0x8354C0u);  // 002ACD19 push 0x8354C0
        Push(c, 0x1u);  // 002ACD1E push 0x01
        CallAt(c, 0x002938F0, 0x002ACD25);  // 002ACD20 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002ACD25 add esp, 0x10
    }
    c.ecx = R32(0x95F4D4u);  // 002ACD28 mov ecx, [0x0095F4D4]
loc_002ACD2E:
    if (R32(c.ebx) == 0x0u) {  // 002ACD31 jnz 0x002ACD4D
        c.eax = R32(c.esi + 0x8u);  // 002ACD33 mov eax, [esi+0x08]
        c.edx = R32(c.esi + 0x714u);  // 002ACD36 mov edx, [esi+0x714]
        Push(c, c.eax);  // 002ACD3C push eax
        Push(c, c.edx);  // 002ACD3D push edx
        Push(c, 0x835490u);  // 002ACD3E push 0x835490
        Push(c, 0x1u);  // 002ACD43 push 0x01
        CallAt(c, 0x002938F0, 0x002ACD4A);  // 002ACD45 call 0x002938F0
        c.esp = c.esp + 0x10u;  // 002ACD4A add esp, 0x10
    }
    c.edx = R32(0x95F4D8u);  // 002ACD4D mov edx, [0x0095F4D8]
    c.esi = R32(c.edx + c.ebp * 4);  // 002ACD53 mov esi, [edx+ebp*4]
    c.eax = R32(c.esi + 0x718u);  // 002ACD56 mov eax, [esi+0x718]
    ua = c.eax;
    c.ebx = c.esi + 0x718u;  // 002ACD5E lea ebx, [esi+0x718]
    if (ua == 0) goto loc_002ACCA0;  // 002ACD64 jz 0x002ACCA0
    c.eax = R32(c.esp + 0x14u);  // 002ACD6A mov eax, [esp+0x14]
    if (c.esi == c.eax) goto loc_002ACD8C;  // 002ACD70 jz 0x002ACD8C
    c.esi = R32(c.eax + 0x714u);  // 002ACD72 mov esi, [eax+0x714]
    c.eax = R32(c.eax + 0x8u);  // 002ACD78 mov eax, [eax+0x08]
    Push(c, c.esi);  // 002ACD7B push esi
    Push(c, c.eax);  // 002ACD7C push eax
    Push(c, 0x835468u);  // 002ACD7D push 0x835468
    Push(c, 0x1u);  // 002ACD82 push 0x01
    CallAt(c, 0x002938F0, 0x002ACD89);  // 002ACD84 call 0x002938F0
    c.esp = c.esp + 0x10u;  // 002ACD89 add esp, 0x10
loc_002ACD8C:
    c.eax = R32(c.esp + 0x10u);  // 002ACD8C mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 002ACD90 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002ACD93 mov [esp+0x10], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ACC60;  // 002ACD97 jle 0x002ACC60
    c.edi = Pop(c);  // 002ACD9D pop edi
    c.ebp = Pop(c);  // 002ACD9E pop ebp
    c.ebx = Pop(c);  // 002ACD9F pop ebx
loc_002ACDA0:
    c.esi = Pop(c);  // 002ACDA0 pop esi
    c.esp = c.esp + 0x8u;  // 002ACDA1 add esp, 0x08
    return Ret(c);  // 002ACDA4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002ACC10) { decomp::exact::BG_SetupAltWeaponIndices(ctx); }
DECOMP_FUNC(002BCDF0) { decomp::BG_PlayerStateToEntityStateExtraPolate(ctx); }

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

// ClipVelocity (0024BF40): the vector (argument) less the normal (eax) times its dot product, overbounced by 1.01 or
// 1/1.01 by the sign, into edx (in: EAX, EDX)
void ClipVelocity(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE34u);
        goto loc_0024BF82;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE30u);
loc_0024BF82:
    LoadSS(c, 1, R32(c.eax));
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024BF40) { decomp::ClipVelocity(ctx); }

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

// BG_ParseWeaponFile (002BC7D0): (the "WEAPONFILE" asset callback: name, info map): a new weapon def
// (BG_AllocWeaponDef at the next index 0x0095f4d4) named and hashed, its 0x10a fields parsed (custom types up to
// 0xf: 0x002ad160, callback
void BG_ParseWeaponFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = R32(0x95F4D4u);
    Push(c, c.esi);
    c.ebx = c.ebx + 1u;
    Push(c, 0x10Au);
    Push(c, 0x8D2440u);
    W32(0x95F4D4u, c.ebx);
    CallAt(c, 0x002B5DF0, 0x002BC7EE);
    c.edx = R32(c.esp + 0x14u);
    c.esi = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.edx)));
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) {
        W32(c.esi + 0x8u, 0x95F4DDu);
        goto loc_002BC809;
    }
    W32(c.esi + 0x8u, c.edx);
loc_002BC809:
    CallAt(c, 0x00292FE0, 0x002BC80E);
    Push(c, 0x2B5E80u);
    Push(c, 0x2AD160u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x18u);
    Push(c, 0xFu);
    Push(c, c.eax);
    Push(c, 0x10Au);
    Push(c, c.esi);
    c.edx = 0x8D2440u;
    CallAt(c, 0x002B8DC0, 0x002BC832);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) {
        c.eax = R32(0x95F4D4u);
        c.ecx = R32(0x95F4D8u);
        W32(c.ecx + c.eax * 4, 0x0u);
        c.eax = c.eax - 1u;
        W32(0x95F4D4u, c.eax);
    }
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_HOOKED_FUNC(002BC7D0) { decomp::BG_ParseWeaponFile(ctx); }
namespace decomp::exact {
// BG_PlayerInTrajectoryBox (002D6710): (time in EAX, entity in ECX, origin in ESI): 1 when the origin is in the
// box at the entity's trajectory position.
static void BG_PlayerInTrajectoryBox(X86Context& c) {
    Push(c, c.ebp);  // 002D6710 push ebp
    c.ebp = c.esp;  // 002D6711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D6713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002D6716 sub esp, 0x1C
    Push(c, c.edi);  // 002D6719 push edi
    c.edi = c.ecx;  // 002D671A mov edi, ecx
    c.edi = c.edi + 0x14u;  // 002D671C add edi, 0x14
    c.ecx = c.esp + 0x10u;  // 002D671F lea ecx, [esp+0x10]
    CallAt(c, 0x002D62C0, 0x002D6728);  // 002D6723 call 0x002D62C0
    LoadSS(c, 0, R32(c.esi));  // 002D6728 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 002D672C subss xmm0, [esp+0x10]
    LoadSS(c, 2, R32(0x83F01Cu));  // 002D6732 movss xmm2, dword ptr [0x0083F01C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D678C;  // 002D673D jnbe 0x002D678C
    LoadSS(c, 1, R32(0x83F018u));  // 002D673F movss xmm1, dword ptr [0x0083F018]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;  // 002D674A jnbe 0x002D678C
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002D674C movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 002D6751 subss xmm0, [esp+0x14]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002D678C;  // 002D675A jnbe 0x002D678C
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;  // 002D675F jnbe 0x002D678C
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002D6761 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 002D6766 subss xmm0, [esp+0x18]
    if (c.xmm[0].f[0] > F(0x83EB00u)) goto loc_002D678C;  // 002D6773 jnbe 0x002D678C
    LoadSS(c, 1, R32(0x83F014u));  // 002D6775 movss xmm1, dword ptr [0x0083F014]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002D678C;  // 002D6780 jnbe 0x002D678C
    c.eax = 0x1u;  // 002D6782 mov eax, 0x01
    c.edi = Pop(c);  // 002D6787 pop edi
    c.esp = c.ebp;  // 002D6788 mov esp, ebp
    c.ebp = Pop(c);  // 002D678A pop ebp
    return Ret(c);  // 002D678B ret
loc_002D678C:
    c.eax = 0u;  // 002D678C xor eax, eax
    c.edi = Pop(c);  // 002D678E pop edi
    c.esp = c.ebp;  // 002D678F mov esp, ebp
    c.ebp = Pop(c);  // 002D6791 pop ebp
    return Ret(c);  // 002D6792 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D6710) { decomp::exact::BG_PlayerInTrajectoryBox(ctx); }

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

}  // namespace
}  // namespace
// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: prone turning and the player move trace.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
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
}  // namespace

// BG_CheckProneTurned (002E2AC0): checks a prone player can turn to a yaw
void BG_CheckProneTurned(X86Context& c) {
    Push(c, c.ebp);  // 002E2AC0 push ebp
    c.ebp = c.esp;  // 002E2AC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E2AC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002E2AC6 sub esp, 0x1C
    Push(c, c.esi);  // 002E2AC9 push esi
    c.esi = R32(0x92EFF4u);  // 002E2ACA mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002E2AD0 mov eax, [esi]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_002E2E33;  // 002E2AD6 jz 0x002E2E33
    c.ecx = R32(c.eax + 0x60u);  // 002E2ADC mov ecx, [eax+0x60]
    if (c.ecx != 0) goto loc_002E2B96;  // 002E2AE1 jnz 0x002E2B96
    c.edx = R32(0x95FFB0u);  // 002E2AE7 mov edx, [0x0095FFB0]
    if (c.edx != 0) {  // 002E2AEF jz 0x002E2AFB
        W32(c.esp + 0xCu, 0x95FFD0u);  // 002E2AF1 mov dword ptr [esp+0x0C], 0x95FFD0
        goto loc_002E2B03;  // 002E2AF9 jmp 0x002E2B03
    }
    c.edx = c.esp + 0x10u;  // 002E2AFB lea edx, [esp+0x10]
    W32(c.esp + 0xCu, c.edx);  // 002E2AFF mov [esp+0x0C], edx
loc_002E2B03:
    Push(c, 0x42700000u);  // 002E2B03 push 0x42700000
    W32(c.esp + 0x10u, c.ecx);  // 002E2B08 mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0x138u);  // 002E2B0C mov ecx, [esi+0x138]
    Push(c, c.ecx);  // 002E2B12 push ecx
    c.edx = c.eax + 0x4E0u;  // 002E2B13 lea edx, [eax+0x4E0]
    Push(c, c.edx);  // 002E2B19 push edx
    c.ecx = c.eax + 0x4DCu;  // 002E2B1A lea ecx, [eax+0x4DC]
    Push(c, c.ecx);  // 002E2B20 push ecx
    c.ecx = R32(c.eax + 0x450u);  // 002E2B21 mov ecx, [eax+0x450]
    c.edx = c.eax + 0x4D8u;  // 002E2B27 lea edx, [eax+0x4D8]
    Push(c, c.edx);  // 002E2B2D push edx
    c.edx = R32(c.eax + 0x7Cu);  // 002E2B2E mov edx, [eax+0x7C]
    Push(c, c.ecx);  // 002E2B31 push ecx
    Push(c, 0x41F00000u);  // 002E2B32 push 0x41F00000
    Push(c, c.eax);  // 002E2B37 push eax
    Push(c, c.edx);  // 002E2B38 push edx
    c.eax = 0u;  // 002E2B39 xor eax, eax
    CallAt(c, 0x002DC6F0, 0x002E2B40);  // 002E2B3B call 0x002DC6F0
    c.esi = R32(0x92EFF4u);  // 002E2B40 mov esi, [0x0092EFF4]
    c.esp = c.esp + 0x24u;  // 002E2B46 add esp, 0x24
    if (c.eax != 0) {  // 002E2B4B jz 0x002E2B5B
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x121u)));  // 002E2B4D mov al, byte ptr [esi+0x121]
        if ((c.eax & 0xFF) == 0) goto loc_002E2BDF;  // 002E2B55 jz 0x002E2BDF
    }
    c.eax = R32(c.esi);  // 002E2B5B mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002E2B5D mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002E2B63 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x8Fu);  // 002E2B66 mov dword ptr [eax+ecx*4+0xC8], 0x8F
    c.edx = R32(c.eax + 0xC4u);  // 002E2B71 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002E2B77 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002E2B7A mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002E2B85 inc [eax+0xC4]
    c.eax = R32(c.esi);  // 002E2B8B mov eax, [esi]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x8000u);  // 002E2B8D or dword ptr [eax+0x2C], 0x8000
    goto loc_002E2BDF;  // 002E2B94 jmp 0x002E2BDF
loc_002E2B96:
    c.ecx = R32(0x95FFB0u);  // 002E2B96 mov ecx, [0x0095FFB0]
    if (c.ecx == 0) goto loc_002E2C03;  // 002E2B9E jz 0x002E2C03
    LoadSS(c, 0, R32(0x83ED28u));  // 002E2BA0 movss xmm0, dword ptr [0x0083ED28]
    if (!(c.xmm[0].f[0] > F(0x95FFD8u))) goto loc_002E2BDF;  // 002E2BAF jbe 0x002E2BDF
    c.ecx = R32(c.eax + 0xC4u);  // 002E2BB1 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002E2BB7 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x8Fu);  // 002E2BBA mov dword ptr [eax+ecx*4+0xC8], 0x8F
    c.edx = R32(c.eax + 0xC4u);  // 002E2BC5 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002E2BCB and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002E2BCE mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002E2BD9 inc [eax+0xC4]
loc_002E2BDF:
    c.eax = R32(0x95FFB0u);  // 002E2BDF mov eax, [0x0095FFB0]
    if (c.eax == 0) goto loc_002E2C03;  // 002E2BE6 jz 0x002E2C03
    c.eax = R32(c.esi);  // 002E2BE8 mov eax, [esi]
    c.ecx = R32(c.eax + 0x450u);  // 002E2BEA mov ecx, [eax+0x450]
    Push(c, c.ecx);  // 002E2BF0 push ecx
    c.eax = 0x95FFD0u;  // 002E2BF1 mov eax, 0x95FFD0
    CallAt(c, 0x002A4440, 0x002E2BFB);  // 002E2BF6 call 0x002A4440
    c.xmm[5] = X86Xmm{};  // 002E2BFB xorps xmm5, xmm5
    c.esp = c.esp + 0x4u;  // 002E2BFE add esp, 0x04
    goto loc_002E2C09;  // 002E2C01 jmp 0x002E2C09
loc_002E2C03:
    c.xmm[5] = X86Xmm{};  // 002E2C03 xorps xmm5, xmm5
    c.xmm[0] = c.xmm[5];  // 002E2C06 movaps xmm0, xmm5
loc_002E2C09:
    c.ecx = R32(c.esi);  // 002E2C09 mov ecx, [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x454u);  // 002E2C0B subss xmm0, [ecx+0x454]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 002E2C13 mulss xmm0, [0x0083EBD8]
    LoadSS(c, 3, R32(0x83EB60u));  // 002E2C1B movss xmm3, dword ptr [0x0083EB60]
    LoadSS(c, 2, R32(0x83EBCCu));  // 002E2C23 movss xmm2, dword ptr [0x0083EBCC]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E2C2B cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 002E2C2F and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002E2C35 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 002E2C39 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002E2C44 jbe 0x002E2C4A
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E2C46 subss xmm0, xmm2
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002E2C4D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E2D13;  // 002E2C51 jnp 0x002E2D13
    LoadSS(c, 1, R32(0x95FFA4u));  // 002E2C57 movss xmm1, dword ptr [0x0095FFA4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EDA0u);  // 002E2C5F mulss xmm1, [0x0083EDA0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E2C67 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 002E2C6D mov eax, [esp+0x0C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002E2C71 and eax, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.eax);  // 002E2C76 mov [esp+0x0C], eax
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 002E2C7A movss xmm4, dword ptr [esp+0x0C]
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {  // 002E2C83 jbe 0x002E2CB9
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E2C85 movss [esp+0x0C], xmm0
        c.eax = R32(c.esp + 0xCu);  // 002E2C8B mov eax, [esp+0x0C]
        c.edx = 0u;  // 002E2C8F xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 002E2C93 setl dl
        c.eax = 0x1u;  // 002E2C96 mov eax, 0x01
        c.edx = c.edx << 1u;  // 002E2C9B shl edx, 0x01
        c.eax = c.eax - c.edx;  // 002E2C9D sub eax, edx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 002E2C9F cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002E2CA3 mulss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x454u);  // 002E2CA7 addss xmm0, [ecx+0x454]
        W32(c.ecx + 0x454u, c.xmm[0].u[0]);  // 002E2CAF movss [ecx+0x454], xmm0
        goto loc_002E2CCD;  // 002E2CB7 jmp 0x002E2CCD
    }
    LoadSS(c, 1, R32(c.ecx + 0x454u));  // 002E2CB9 movss xmm1, dword ptr [ecx+0x454]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 002E2CC1 addss xmm1, xmm0
    W32(c.ecx + 0x454u, c.xmm[1].u[0]);  // 002E2CC5 movss [ecx+0x454], xmm1
loc_002E2CCD:
    c.eax = R32(c.esi);  // 002E2CCD mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x454u));  // 002E2CCF movss xmm0, dword ptr [eax+0x454]
    LoadSS(c, 4, R32(0x83EBD0u));  // 002E2CD7 movss xmm4, dword ptr [0x0083EBD0]
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_002E2CF7;  // 002E2CE2 jb 0x002E2CF7
loc_002E2CE4:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E2CE4 addss xmm0, xmm2
    if (c.xmm[4].f[0] >= c.xmm[0].f[0]) goto loc_002E2CE4;  // 002E2CEB jnb 0x002E2CE4
    W32(c.eax + 0x454u, c.xmm[0].u[0]);  // 002E2CED movss [eax+0x454], xmm0
    goto loc_002E2D1B;  // 002E2CF5 jmp 0x002E2D1B
loc_002E2CF7:
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002E2D09;  // 002E2CFA jbe 0x002E2D09
    c.esp = c.esp;  // 002E2CFC lea esp, [esp]
loc_002E2D00:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E2D00 subss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002E2D00;  // 002E2D07 jnbe 0x002E2D00
loc_002E2D09:
    W32(c.eax + 0x454u, c.xmm[0].u[0]);  // 002E2D09 movss [eax+0x454], xmm0
    goto loc_002E2D1B;  // 002E2D11 jmp 0x002E2D1B
loc_002E2D13:
    LoadSS(c, 4, R32(0x83EBD0u));  // 002E2D13 movss xmm4, dword ptr [0x0083EBD0]
loc_002E2D1B:
    c.eax = R32(0x95FFB0u);  // 002E2D1B mov eax, [0x0095FFB0]
    if (c.eax != 0) {  // 002E2D22 jz 0x002E2D57
        c.ecx = R32(c.esi);  // 002E2D24 mov ecx, [esi]
        c.edx = R32(c.ecx + 0xA0u);  // 002E2D26 mov edx, [ecx+0xA0]
        Push(c, c.edx);  // 002E2D2C push edx
        c.eax = 0x95FFD0u;  // 002E2D2D mov eax, 0x95FFD0
        CallAt(c, 0x002A4440, 0x002E2D37);  // 002E2D32 call 0x002A4440
        LoadSS(c, 4, R32(0x83EBD0u));  // 002E2D37 movss xmm4, dword ptr [0x0083EBD0]
        LoadSS(c, 2, R32(0x83EBCCu));  // 002E2D3F movss xmm2, dword ptr [0x0083EBCC]
        LoadSS(c, 3, R32(0x83EB60u));  // 002E2D47 movss xmm3, dword ptr [0x0083EB60]
        c.xmm[5] = X86Xmm{};  // 002E2D4F xorps xmm5, xmm5
        c.esp = c.esp + 0x4u;  // 002E2D52 add esp, 0x04
        goto loc_002E2D5A;  // 002E2D55 jmp 0x002E2D5A
    }
    c.xmm[0] = c.xmm[5];  // 002E2D57 movaps xmm0, xmm5
loc_002E2D5A:
    c.ecx = R32(c.esi);  // 002E2D5A mov ecx, [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x458u);  // 002E2D5C subss xmm0, [ecx+0x458]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);  // 002E2D64 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E2D6C cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 002E2D70 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002E2D75 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);  // 002E2D79 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002E2D84 jbe 0x002E2D8A
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E2D86 subss xmm0, xmm2
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002E2D8D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E2E33;  // 002E2D91 jnp 0x002E2E33
    LoadSS(c, 1, R32(0x95FFA4u));  // 002E2D97 movss xmm1, dword ptr [0x0095FFA4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EDA0u);  // 002E2D9F mulss xmm1, [0x0083EDA0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E2DA7 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 002E2DAD mov edx, [esp+0x0C]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002E2DB1 and edx, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.edx);  // 002E2DB7 mov [esp+0x0C], edx
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 002E2DBB movss xmm5, dword ptr [esp+0x0C]
    if (c.xmm[5].f[0] > c.xmm[1].f[0]) {  // 002E2DC4 jbe 0x002E2DE8
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E2DC6 movss [esp+0x0C], xmm0
        c.edx = R32(c.esp + 0xCu);  // 002E2DCC mov edx, [esp+0x0C]
        c.eax = 0u;  // 002E2DD0 xor eax, eax
        SetLow8(c.eax, (int32_t(c.edx) < 0) ? 1u : 0u);  // 002E2DD4 setl al
        c.edx = 0x1u;  // 002E2DD7 mov edx, 0x01
        c.eax = c.eax << 1u;  // 002E2DDC shl eax, 0x01
        c.edx = c.edx - c.eax;  // 002E2DDE sub edx, eax
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 002E2DE0 cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002E2DE4 mulss xmm0, xmm1
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x458u);  // 002E2DE8 addss xmm0, [ecx+0x458]
    W32(c.ecx + 0x458u, c.xmm[0].u[0]);  // 002E2DF0 movss [ecx+0x458], xmm0
    c.esi = R32(c.esi);  // 002E2DF8 mov esi, [esi]
    LoadSS(c, 0, R32(c.esi + 0x458u));  // 002E2DFA movss xmm0, dword ptr [esi+0x458]
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_002E2E1D;  // 002E2E05 jb 0x002E2E1D
loc_002E2E07:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002E2E07 addss xmm0, xmm2
    if (c.xmm[4].f[0] >= c.xmm[0].f[0]) goto loc_002E2E07;  // 002E2E0E jnb 0x002E2E07
    W32(c.esi + 0x458u, c.xmm[0].u[0]);  // 002E2E10 movss [esi+0x458], xmm0
    c.esi = Pop(c);  // 002E2E18 pop esi
    c.esp = c.ebp;  // 002E2E19 mov esp, ebp
    c.ebp = Pop(c);  // 002E2E1B pop ebp
    return Ret(c);  // 002E2E1C ret
loc_002E2E1D:
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002E2E2B;  // 002E2E20 jbe 0x002E2E2B
loc_002E2E22:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E2E22 subss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) goto loc_002E2E22;  // 002E2E29 jnbe 0x002E2E22
loc_002E2E2B:
    W32(c.esi + 0x458u, c.xmm[0].u[0]);  // 002E2E2B movss [esi+0x458], xmm0
loc_002E2E33:
    c.esi = Pop(c);  // 002E2E33 pop esi
    c.esp = c.ebp;  // 002E2E34 mov esp, ebp
    c.ebp = Pop(c);  // 002E2E36 pop ebp
    return Ret(c);  // 002E2E37 ret
}

// PM_PlayerTrace (002EA190): the player move trace: capsule trace through the entities and touches
void PM_PlayerTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002EA190 push ebp
    c.ebp = c.esp;  // 002EA191 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EA193 and esp, 0xFFFFFFF0
    c.eax = 0x1844u;  // 002EA196 mov eax, 0x1844
    CallAt(c, 0x001F0FB0, 0x002EA1A0);  // 002EA19B call 0x001F0FB0
    c.ecx = R32(c.ebp + 0x1Cu);  // 002EA1A0 mov ecx, [ebp+0x1C]
    Push(c, c.ebx);  // 002EA1A3 push ebx
    c.ebx = R32(c.ebp + 0x20u);  // 002EA1A4 mov ebx, [ebp+0x20]
    c.eax = c.ecx;  // 002EA1A7 mov eax, ecx
    Push(c, c.esi);  // 002EA1A9 push esi
    c.eax = c.eax & 0xFFFu;  // 002EA1AA and eax, 0xFFF
    c.edx = 0u;  // 002EA1AF xor edx, edx
    c.esi = 0u;  // 002EA1B1 xor esi, esi
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002EA1B8 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002EA1D0;  // 002EA1B9 jnl 0x002EA1D0
    c.edi = c.ecx;  // 002EA1BB mov edi, ecx
    c.edi = c.edi >> 12u;  // 002EA1BD shr edi, 0x0C
    if (c.edi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_002EA1D0;  // 002EA1C7 jnz 0x002EA1D0
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002EA1C9 mov esi, [eax*8+0x97A968]
loc_002EA1D0:
    ua = c.esi; ub = c.edx;
    c.eax = c.esp + 0x840u;  // 002EA1D2 lea eax, [esp+0x840]
    W32(c.esp + 0x1840u, c.eax);  // 002EA1D9 mov [esp+0x1840], eax
    c.eax = c.esp + 0x30u;  // 002EA1E0 lea eax, [esp+0x30]
    W32(c.esp + 0x1844u, c.edx);  // 002EA1E4 mov [esp+0x1844], edx
    W32(c.esp + 0x830u, c.eax);  // 002EA1EB mov [esp+0x830], eax
    W32(c.esp + 0x834u, c.edx);  // 002EA1F2 mov [esp+0x834], edx
    if (ua == ub) goto loc_002EA3EC;  // 002EA1F9 jz 0x002EA3EC
    if (R32(c.esi + 0x450u) == c.edx) goto loc_002EA3EC;  // 002EA205 jz 0x002EA3EC
    if (R32(c.esi + 0x454u) == c.edx) goto loc_002EA3EC;  // 002EA211 jz 0x002EA3EC
    c.edi = R32(c.ebp + 0x14u);  // 002EA217 mov edi, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x18u);  // 002EA21A mov ecx, [ebp+0x18]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EA21D movaps xmm2, [ecx]
    c.edx = R32(c.ebp + 0xCu);  // 002EA220 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA223 movaps xmm0, [edx]
    c.eax = c.edi;  // 002EA226 mov eax, edi
    c.ecx = R32(c.eax);  // 002EA228 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002EA22A mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002EA22D mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002EA231 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002EA234 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002EA238 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 002EA23B mov eax, [ebp+0x10]
    W32(c.esp + 0x28u, c.ecx);  // 002EA23E mov [esp+0x28], ecx
    c.ecx = R32(c.eax);  // 002EA242 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 002EA244 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x4u);  // 002EA248 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA24B movaps xmm3, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 002EA250 movaps xmm1, xmm0
    W32(c.esp + 0x10u, c.ecx);  // 002EA253 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002EA257 mov ecx, [eax+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002EA25A maxps xmm0, xmm2
    W32(c.esp + 0x14u, c.edx);  // 002EA25D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002EA261 mov edx, [eax+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 002EA264 minps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002EA267 movaps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002EA26A movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x18u, c.ecx);  // 002EA272 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002EA276 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002EA27A movaps xmm4, [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002EA27F shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002EA283 addps xmm4, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 002EA286 mulps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA289 movaps xmm0, [edi]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002EA28C subps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002EA28F movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002EA294 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002EA29A movss xmm3, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002EA2A3 jbe 0x002EA2A8
        c.xmm[0] = c.xmm[3];  // 002EA2A5 movaps xmm0, xmm3
    }
    c.xmm[3] = X86Xmm{};  // 002EA2A8 xorps xmm3, xmm3
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EA2AB movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EA2B1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EA2B7 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EA2BD movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA2C3 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002EA2C8 subps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 002EA2CB movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83100Cu);  // 002EA2CE mulss xmm3, [0x0083100C]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EA2D6 movss [esp+0x18], xmm3
    { uint32_t ea = (uint32_t)(c.esi + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA2DC movaps xmm3, [esi+0x440]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EA2E3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EA2E9 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EA2EF movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA2F5 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002EA2FA addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA2FD movaps xmm0, [0x0082E3C0]
    c.eax = c.esi + 0x440u;  // 002EA304 lea eax, [esi+0x440]
    c.ecx = c.esi + 0x430u;  // 002EA30A lea ecx, [esi+0x430]
    c.xmm[4] = c.xmm[2];  // 002EA310 movaps xmm4, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 002EA313 subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002EA316 movaps xmm3, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002EA319 subps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002EA31C maxps xmm3, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 002EA31F cmpps xmm3, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 002EA323 movmskps edx, xmm3
    c.edx = c.edx & 0x7u;  // 002EA326 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002EA32C movaps [esp+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002EA331 movaps [esp+0x10], xmm2
    if (ua != ub) {  // 002EA336 jz 0x002EA396
        if ((uint32_t(R8(0x98EED0u)) & 0x1u) == 0) {  // 002EA33F jnz 0x002EA363
            c.edx = R32(0x98EED0u);  // 002EA341 mov edx, [0x0098EED0]
            LoadSS(c, 0, R32(0x83EC30u));  // 002EA347 movss xmm0, dword ptr [0x0083EC30]
            c.edx = c.edx | 0x1u;  // 002EA34F or edx, 0x01
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002EA352 shufps xmm0, xmm0, 0x00
            W32(0x98EED0u, c.edx);  // 002EA356 mov [0x0098EED0], edx
            { uint32_t ea = (uint32_t)(0x98EEC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002EA35C movaps [0x0098EEC0], xmm0
        }
        c.edx = R32(c.esi + 0x454u);  // 002EA363 mov edx, [esi+0x454]
        { uint32_t ea = (uint32_t)(0x98EEC0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002EA369 subps xmm1, [0x0098EEC0]
        Push(c, c.edx);  // 002EA370 push edx
        c.edx = R32(c.esi + 0x450u);  // 002EA371 mov edx, [esi+0x450]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002EA377 movups [ecx], xmm1
        { uint32_t ea = (uint32_t)(0x98EEC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EA37A movaps xmm0, [0x0098EEC0]
        Push(c, c.edx);  // 002EA381 push edx
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 002EA382 addps xmm2, xmm0
        Push(c, c.ecx);  // 002EA385 push ecx
        c.edi = c.eax;  // 002EA386 mov edi, eax
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002EA388 movups [eax], xmm2
        CallAt(c, 0x002CB0F0, 0x002EA390);  // 002EA38B call 0x002CB0F0
        c.edi = R32(c.ebp + 0x14u);  // 002EA390 mov edi, [ebp+0x14]
        c.esp = c.esp + 0xCu;  // 002EA393 add esp, 0x0C
    }
    c.ecx = R32(c.esi + 0x450u);  // 002EA396 mov ecx, [esi+0x450]
    c.eax = c.esp + 0x840u;  // 002EA39C lea eax, [esp+0x840]
    Push(c, c.eax);  // 002EA3A3 push eax
    Push(c, c.ecx);  // 002EA3A4 push ecx
    c.ecx = R32(c.esi + 0x454u);  // 002EA3A5 mov ecx, [esi+0x454]
    Push(c, c.ebx);  // 002EA3AB push ebx
    c.edx = c.esp + 0x1Cu;  // 002EA3AC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002EA3B0 push edx
    c.eax = c.esp + 0x30u;  // 002EA3B1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 002EA3B5 push eax
    c.eax = c.esp + 0x44u;  // 002EA3B6 lea eax, [esp+0x44]
    CallAt(c, 0x002C6630, 0x002EA3BF);  // 002EA3BA call 0x002C6630
    c.ecx = R32(c.ebp + 0x1Cu);  // 002EA3BF mov ecx, [ebp+0x1C]
    c.edx = R32(c.ebp + 0x18u);  // 002EA3C2 mov edx, [ebp+0x18]
    c.eax = R32(c.ebp + 0x10u);  // 002EA3C5 mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 002EA3C8 push ebx
    Push(c, c.ecx);  // 002EA3C9 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002EA3CA mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 002EA3CD push edx
    Push(c, c.edi);  // 002EA3CE push edi
    c.edi = R32(c.ebp + 0x8u);  // 002EA3CF mov edi, [ebp+0x08]
    Push(c, c.eax);  // 002EA3D2 push eax
    Push(c, c.ecx);  // 002EA3D3 push ecx
    Push(c, c.edi);  // 002EA3D4 push edi
    c.edx = c.esp + 0x60u;  // 002EA3D5 lea edx, [esp+0x60]
    Push(c, c.edx);  // 002EA3D9 push edx
    c.eax = c.esp + 0x874u;  // 002EA3DA lea eax, [esp+0x874]
    Push(c, c.eax);  // 002EA3E1 push eax
    CallAt(c, 0x002E95B0, 0x002EA3E7);  // 002EA3E2 call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 002EA3E7 add esp, 0x38
    goto loc_002EA413;  // 002EA3EA jmp 0x002EA413
loc_002EA3EC:
    c.edx = R32(c.ebp + 0x14u);  // 002EA3EC mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 002EA3EF mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 002EA3F2 push ebx
    Push(c, c.ecx);  // 002EA3F3 push ecx
    c.ecx = R32(c.ebp + 0x18u);  // 002EA3F4 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 002EA3F7 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002EA3F8 mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 002EA3FB push edx
    c.edx = R32(c.ebp + 0x8u);  // 002EA3FC mov edx, [ebp+0x08]
    Push(c, c.eax);  // 002EA3FF push eax
    c.eax = R32(0x92EFF4u);  // 002EA400 mov eax, [0x0092EFF4]
    Push(c, c.ecx);  // 002EA405 push ecx
    Push(c, c.edx);  // 002EA406 push edx
    CallAt(c, R32(c.eax + 0x130u), 0x002EA40D);  // 002EA407 call [eax+0x130]
    c.edi = R32(c.ebp + 0x8u);  // 002EA40D mov edi, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 002EA410 add esp, 0x1C
loc_002EA413:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x3Du)));  // 002EA413 mov al, byte ptr [edi+0x3D]
    if ((c.eax & 0xFF) == 0) goto loc_002EA4E1;  // 002EA418 jz 0x002EA4E1
    if ((R32(c.edi + 0x28u) & 0x200C000u) == 0) goto loc_002EA4E1;  // 002EA425 jz 0x002EA4E1
    c.ecx = R32(c.edi + 0x30u);  // 002EA42B mov ecx, [edi+0x30]
    Push(c, c.ecx);  // 002EA42E push ecx
    CallAt(c, 0x002BCDA0, 0x002EA434);  // 002EA42F call 0x002BCDA0
    c.eax = R32(0x92EFF4u);  // 002EA434 mov eax, [0x0092EFF4]
    c.edx = R32(c.eax + 0x5Cu);  // 002EA439 mov edx, [eax+0x5C]
    c.edx = c.edx & 0xFDFF3FFFu;  // 002EA43C and edx, 0xFDFF3FFF
    c.esp = c.esp + 0x4u;  // 002EA442 add esp, 0x04
    ua = c.esi;
    W32(c.eax + 0x5Cu, c.edx);  // 002EA447 mov [eax+0x5C], edx
    if (ua == 0) goto loc_002EA4BC;  // 002EA44A jz 0x002EA4BC
    c.ecx = R32(c.esi + 0x450u);  // 002EA44C mov ecx, [esi+0x450]
    if (c.ecx == 0) goto loc_002EA4BC;  // 002EA454 jz 0x002EA4BC
    c.esi = R32(c.esi + 0x454u);  // 002EA456 mov esi, [esi+0x454]
    if (c.esi == 0) goto loc_002EA4BC;  // 002EA45E jz 0x002EA4BC
    c.edx = c.esp + 0x840u;  // 002EA460 lea edx, [esp+0x840]
    Push(c, c.edx);  // 002EA467 push edx
    Push(c, c.ecx);  // 002EA468 push ecx
    c.edi = c.ebx;  // 002EA469 mov edi, ebx
    c.edi = c.edi & 0xFDFF3FFFu;  // 002EA46B and edi, 0xFDFF3FFF
    Push(c, c.edi);  // 002EA471 push edi
    c.eax = c.esp + 0x1Cu;  // 002EA472 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002EA476 push eax
    c.ecx = c.esp + 0x30u;  // 002EA477 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002EA47B push ecx
    c.eax = c.esp + 0x44u;  // 002EA47C lea eax, [esp+0x44]
    c.ecx = c.esi;  // 002EA480 mov ecx, esi
    CallAt(c, 0x002C6630, 0x002EA487);  // 002EA482 call 0x002C6630
    c.edx = R32(c.ebp + 0x1Cu);  // 002EA487 mov edx, [ebp+0x1C]
    c.eax = R32(c.ebp + 0x18u);  // 002EA48A mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 002EA48D mov ecx, [ebp+0x14]
    Push(c, c.edi);  // 002EA490 push edi
    Push(c, c.edx);  // 002EA491 push edx
    c.edx = R32(c.ebp + 0x10u);  // 002EA492 mov edx, [ebp+0x10]
    Push(c, c.eax);  // 002EA495 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002EA496 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 002EA499 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002EA49A mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 002EA49D push edx
    Push(c, c.eax);  // 002EA49E push eax
    Push(c, c.ecx);  // 002EA49F push ecx
    c.edx = c.esp + 0x60u;  // 002EA4A0 lea edx, [esp+0x60]
    Push(c, c.edx);  // 002EA4A4 push edx
    c.eax = c.esp + 0x874u;  // 002EA4A5 lea eax, [esp+0x874]
    Push(c, c.eax);  // 002EA4AC push eax
    CallAt(c, 0x002E95B0, 0x002EA4B2);  // 002EA4AD call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 002EA4B2 add esp, 0x38
    c.edi = Pop(c);  // 002EA4B5 pop edi
    c.esi = Pop(c);  // 002EA4B6 pop esi
    c.ebx = Pop(c);  // 002EA4B7 pop ebx
    c.esp = c.ebp;  // 002EA4B8 mov esp, ebp
    c.ebp = Pop(c);  // 002EA4BA pop ebp
    return Ret(c);  // 002EA4BB ret
loc_002EA4BC:
    c.ecx = R32(c.ebp + 0x1Cu);  // 002EA4BC mov ecx, [ebp+0x1C]
    c.edx = R32(c.ebp + 0x18u);  // 002EA4BF mov edx, [ebp+0x18]
    c.ebx = c.ebx & 0xFDFF3FFFu;  // 002EA4C2 and ebx, 0xFDFF3FFF
    Push(c, c.ebx);  // 002EA4C8 push ebx
    Push(c, c.ecx);  // 002EA4C9 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002EA4CA mov ecx, [ebp+0x14]
    Push(c, c.edx);  // 002EA4CD push edx
    c.edx = R32(c.ebp + 0x10u);  // 002EA4CE mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 002EA4D1 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002EA4D2 mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 002EA4D5 push edx
    Push(c, c.ecx);  // 002EA4D6 push ecx
    Push(c, c.edi);  // 002EA4D7 push edi
    CallAt(c, R32(c.eax + 0x130u), 0x002EA4DE);  // 002EA4D8 call [eax+0x130]
    c.esp = c.esp + 0x1Cu;  // 002EA4DE add esp, 0x1C
loc_002EA4E1:
    c.edi = Pop(c);  // 002EA4E1 pop edi
    c.esi = Pop(c);  // 002EA4E2 pop esi
    c.ebx = Pop(c);  // 002EA4E3 pop ebx
    c.esp = c.ebp;  // 002EA4E4 mov esp, ebp
    c.ebp = Pop(c);  // 002EA4E6 pop ebp
    return Ret(c);  // 002EA4E7 ret
}
}  // namespace decomp

DECOMP_FUNC(002E2AC0) { decomp::BG_CheckProneTurned(ctx); }
DECOMP_FUNC(002EA190) { decomp::PM_PlayerTrace(ctx); }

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

// PM_CheckLadderMove (002EB610): the player move (pm at 0x92EFF4, its player state at +0): whether the player is on a
// ladder (flag 0x10 of the state's +0x2C, the ladder's normal at +0x64). Nothing while mantling (flags 0x300 with
// +0x30), with +0xA8 equal to +0x420 (and not +0x424), or within 300 ms of +0x70; from state +0x24 of 4 up the ladder
// is cleared (with 0x95FFAC and 0x95FFB0). The direction is the last ladder normal reversed (on a ladder) or the
// forward view (0x95FF80, normalized 0x297770), the distance 0x83ED78 (0x83EE38 while 0x95FFAC is clear). The
// player's box (+0x100..+0x118, shrunk by 0x83ECD0) moved that way must overlap a ladder brush (flag 8 of +4) of the
// entity of +0x7C (0x13860: the lists of +0x454 and +0x450, SIMD box tests) unless it lies outside that entity's
// bounds (+0x430, +0x440). A trace (PM_PlayerTrace 0x2EA190) that hits a ladder surface (flag 8) short of its end
// stores the normal; off a ladder a second trace back along it must hit one too before the flag is set.
void PM_CheckLadderMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002EB610 push ebp
    c.ebp = c.esp;  // 002EB611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EB613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 002EB616 sub esp, 0xA4
    Push(c, c.ebx);  // 002EB61C push ebx
    Push(c, c.esi);  // 002EB61D push esi
    Push(c, c.edi);  // 002EB61E push edi
    c.edi = R32(0x92EFF4u);  // 002EB61F mov edi, [0x0092EFF4]
    c.eax = R32(c.edi);  // 002EB625 mov eax, [edi]
    c.ebx = 0u;  // 002EB627 xor ebx, ebx
    W32(c.esp + 0xA0u, c.ebx);  // 002EB629 mov [esp+0xA0], ebx
    W32(c.esp + 0xA4u, c.ebx);  // 002EB630 mov [esp+0xA4], ebx
    if (R32(c.eax + 0x30u) != c.ebx) {  // 002EB63A jz 0x002EB648
        c.ecx = R32(c.eax + 0x2Cu);  // 002EB63C mov ecx, [eax+0x2C]
        if ((((c.ecx >> 8) & 0xFF) & 0x3u) != 0) goto loc_002EBAE2;  // 002EB642 jnz 0x002EBAE2
    }
    ua = R32(0x95FFACu); ub = c.ebx;
    LoadSS(c, 6, R32(0x83ED78u));  // 002EB64E movss xmm6, dword ptr [0x0083ED78]
    if (ua != ub) {  // 002EB656 jz 0x002EB660
        W32(c.esp + 0x2Cu, c.xmm[6].u[0]);  // 002EB658 movss [esp+0x2C], xmm6
        goto loc_002EB66E;  // 002EB65E jmp 0x002EB66E
    }
    LoadSS(c, 0, R32(0x83EE38u));  // 002EB660 movss xmm0, dword ptr [0x0083EE38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002EB668 movss [esp+0x2C], xmm0
loc_002EB66E:
    c.ecx = R32(c.eax + 0x2Cu);  // 002EB66E mov ecx, [eax+0x2C]
    c.ecx = c.ecx >> 4u;  // 002EB671 shr ecx, 0x04
    c.ecx = c.ecx & 0x1u;  // 002EB674 and ecx, 0x01
    ua = c.ecx;
    W32(c.esp + 0x58u, c.ecx);  // 002EB677 mov [esp+0x58], ecx
    if (ua == 0) goto loc_002EB69C;  // 002EB67B jz 0x002EB69C
    if (R32(c.eax + 0x60u) != c.ebx) goto loc_002EB69C;  // 002EB680 jnz 0x002EB69C
    c.xmm[3] = X86Xmm{};  // 002EB682 xorps xmm3, xmm3
    c.xmm[5] = c.xmm[3];  // 002EB685 movaps xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.eax + 0x64u);  // 002EB688 subss xmm5, [eax+0x64]
    c.xmm[4] = c.xmm[3];  // 002EB68D movaps xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.eax + 0x68u);  // 002EB690 subss xmm4, [eax+0x68]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x6Cu);  // 002EB695 subss xmm3, [eax+0x6C]
    goto loc_002EB6E4;  // 002EB69A jmp 0x002EB6E4
loc_002EB69C:
    LoadSS(c, 0, R32(0x95FF80u));  // 002EB69C movss xmm0, dword ptr [0x0095FF80]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EB6A4 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x95FF84u));  // 002EB6AA movss xmm0, dword ptr [0x0095FF84]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EB6B2 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002EB6B8 xorps xmm0, xmm0
    c.esi = c.esp + 0x10u;  // 002EB6BB lea esi, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EB6BF movss [esp+0x18], xmm0
    CallAt(c, 0x00297770, 0x002EB6CA);  // 002EB6C5 call 0x00297770
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002EB6CA movss xmm3, dword ptr [esp+0x18]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002EB6D0 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 5, R32(c.esp + 0x10u));  // 002EB6D6 movss xmm5, dword ptr [esp+0x10]
    LoadSS(c, 6, R32(0x83ED78u));  // 002EB6DC movss xmm6, dword ptr [0x0083ED78]
loc_002EB6E4:
    c.eax = R32(c.edi);  // 002EB6E4 mov eax, [edi]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002EB6E6 and dword ptr [eax+0x2C], 0xFFFFFFEF
    c.eax = R32(c.edi);  // 002EB6EA mov eax, [edi]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) {  // 002EB6F0 jl 0x002EB708
        W32(c.eax + 0x60u, c.ebx);  // 002EB6F2 mov [eax+0x60], ebx
        W32(0x95FFB0u, c.ebx);  // 002EB6F5 mov [0x0095FFB0], ebx
        W32(0x95FFACu, c.ebx);  // 002EB6FB mov [0x0095FFAC], ebx
        c.edi = Pop(c);  // 002EB701 pop edi
        c.esi = Pop(c);  // 002EB702 pop esi
        c.ebx = Pop(c);  // 002EB703 pop ebx
        c.esp = c.ebp;  // 002EB704 mov esp, ebp
        c.ebp = Pop(c);  // 002EB706 pop ebp
        return Ret(c);  // 002EB707 ret
    }
    c.ecx = R32(c.eax + 0xA8u);  // 002EB708 mov ecx, [eax+0xA8]
    if (c.ecx != R32(c.eax + 0x424u)) {  // 002EB714 jz 0x002EB722
        if (c.ecx == R32(c.eax + 0x420u)) goto loc_002EBAE2;  // 002EB71C jz 0x002EBAE2
    }
    c.ecx = R32(c.edi + 0x4u);  // 002EB722 mov ecx, [edi+0x04]
    c.ecx = c.ecx - R32(c.eax + 0x70u);  // 002EB725 sub ecx, [eax+0x70]
    if (int32_t(c.ecx) < int32_t(0x12Cu)) goto loc_002EBAE2;  // 002EB72E jl 0x002EBAE2
    LoadSS(c, 0, R32(c.edi + 0x100u));  // 002EB734 movss xmm0, dword ptr [edi+0x100]
    LoadSS(c, 2, R32(0x83ECD0u));  // 002EB73C movss xmm2, dword ptr [0x0083ECD0]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002EB744 movss [esp+0x60], xmm0
    LoadSS(c, 1, R32(c.edi + 0x104u));  // 002EB74A movss xmm1, dword ptr [edi+0x104]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002EB752 addss xmm0, xmm2
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002EB756 movss [esp+0x60], xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002EB75C addss xmm1, xmm2
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 002EB760 movss [esp+0x64], xmm1
    W32(c.esp + 0x68u, c.xmm[6].u[0]);  // 002EB766 movss [esp+0x68], xmm6
    LoadSS(c, 0, R32(c.edi + 0x110u));  // 002EB76C movss xmm0, dword ptr [edi+0x110]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002EB774 movss [esp+0x40], xmm0
    LoadSS(c, 1, R32(c.edi + 0x114u));  // 002EB77A movss xmm1, dword ptr [edi+0x114]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002EB782 movss [esp+0x44], xmm1
    LoadSS(c, 7, R32(c.edi + 0x118u));  // 002EB788 movss xmm7, dword ptr [edi+0x118]
    fa = c.xmm[6].f[0]; fb = c.xmm[7].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002EB793 subss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002EB797 subss xmm1, xmm2
    W32(c.esp + 0x48u, c.xmm[7].u[0]);  // 002EB79B movss [esp+0x48], xmm7
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002EB7A1 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 002EB7A7 movss [esp+0x44], xmm1
    if (fa > fb) {  // 002EB7AD jbe 0x002EB7B5
        W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 002EB7AF movss [esp+0x48], xmm6
    }
    c.edx = R32(c.edi);  // 002EB7B5 mov edx, [edi]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002EB7B7 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 002EB7BD mulss xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] + F(c.edx);  // 002EB7C1 addss xmm5, [edx]
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 002EB7C5 movss [esp+0x10], xmm5
    c.eax = R32(c.edi);  // 002EB7CB mov eax, [edi]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002EB7CD mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + F(c.eax + 0x4u);  // 002EB7D1 addss xmm4, [eax+0x04]
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002EB7D6 movss [esp+0x14], xmm4
    c.ecx = R32(c.edi);  // 002EB7DC mov ecx, [edi]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 002EB7DE mulss xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + F(c.ecx + 0x8u);  // 002EB7E2 addss xmm3, [ecx+0x08]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002EB7E7 movss [esp+0x18], xmm3
    c.esi = R32(c.edi);  // 002EB7ED mov esi, [edi]
    c.eax = c.esi + 0x7Cu;  // 002EB7EF lea eax, [esi+0x7C]
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 002EB7F2 mov byte ptr [esp+0x0F], 0x00
    W32(c.esp + 0x5Cu, c.esi);  // 002EB7F7 mov [esp+0x5C], esi
    CallAt(c, 0x00013860, 0x002EB800);  // 002EB7FB call 0x00013860
    if (c.eax == c.ebx) goto loc_002EBAE2;  // 002EB802 jz 0x002EBAE2
    c.ebx = R32(c.eax + 0x450u);  // 002EB808 mov ebx, [eax+0x450]
    if (c.ebx == 0) goto loc_002EBAE2;  // 002EB810 jz 0x002EBAE2
    c.edx = R32(c.eax + 0x454u);  // 002EB816 mov edx, [eax+0x454]
    if (c.edx == 0) goto loc_002EBAE2;  // 002EB81E jz 0x002EBAE2
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB824 movaps xmm0, [esi]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB827 movaps xmm2, [esp+0x10]
    LoadSS(c, 3, R32(0x83EB24u));  // 002EB82C movss xmm3, dword ptr [0x0083EB24]
    c.xmm[1] = c.xmm[0];  // 002EB834 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002EB837 maxps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002EB83A movaps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB83D movaps xmm0, [esp+0x60]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 002EB842 minps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB845 movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002EB84A addps xmm0, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 002EB84D shufps xmm3, xmm3, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002EB851 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002EB854 subps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002EB857 movaps [esp+0x30], xmm2
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EB85C movss xmm0, dword ptr [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 002EB862 movss xmm2, dword ptr [esp+0x38]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002EB86B jbe 0x002EB870
        c.xmm[0] = c.xmm[2];  // 002EB86D movaps xmm0, xmm2
    }
    c.xmm[2] = X86Xmm{};  // 002EB870 xorps xmm2, xmm2
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002EB873 movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002EB879 movss [esp+0x3C], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002EB87F movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002EB885 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB88B movaps xmm2, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002EB890 subps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002EB893 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83ECE8u);  // 002EB896 mulss xmm2, [0x0083ECE8]
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002EB89E movss [esp+0x38], xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x440u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB8A4 movaps xmm2, [eax+0x440]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002EB8AB movss [esp+0x3C], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002EB8B1 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002EB8B7 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB8BD movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002EB8C2 addps xmm4, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB8C5 movaps xmm0, [0x0082E3C0]
    c.xmm[3] = c.xmm[4];  // 002EB8CC movaps xmm3, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002EB8CF subps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x430u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB8D2 movaps xmm2, [eax+0x430]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002EB8D9 subps xmm2, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002EB8DC maxps xmm2, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002EB8DF cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002EB8E3 movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 002EB8E6 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002EB992;  // 002EB8EB jnz 0x002EB992
    c.esi = R32(c.edx + 0x804u);  // 002EB8F1 mov esi, [edx+0x804]
    c.ecx = 0u;  // 002EB8F7 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_002EB93C;  // 002EB8FB jle 0x002EB93C
    c.edx = R32(c.edx + 0x800u);  // 002EB8FD mov edx, [edx+0x800]
loc_002EB903:
    c.eax = R32(c.edx);  // 002EB903 mov eax, [edx]
    if ((uint32_t(R8(c.eax + 0x4u)) & 0x8u) != 0) {  // 002EB909 jz 0x002EB92D
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB90B movaps xmm0, [eax+0x10]
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB90F movaps xmm2, [eax+0x20]
        c.xmm[3] = c.xmm[1];  // 002EB913 movaps xmm3, xmm1
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002EB916 subps xmm3, xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002EB919 subps xmm0, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002EB91C maxps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002EB91F cmpps xmm0, xmm2, 0x01
        { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002EB923 movmskps eax, xmm0
        c.eax = c.eax & 0x7u;  // 002EB926 and eax, 0x07
        if ((c.eax & 0xFF) == 0x7u) goto loc_002EB937;  // 002EB92B jz 0x002EB937
    }
    c.ecx = c.ecx + 1u;  // 002EB92D inc ecx
    c.edx = c.edx + 0x4u;  // 002EB92E add edx, 0x04
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_002EB903;  // 002EB933 jl 0x002EB903
    goto loc_002EB93C;  // 002EB935 jmp 0x002EB93C
loc_002EB937:
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 002EB937 mov byte ptr [esp+0x0F], 0x01
loc_002EB93C:
    c.esi = R32(c.ebx + 0x1004u);  // 002EB93C mov esi, [ebx+0x1004]
    c.ecx = 0u;  // 002EB942 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_002EB982;  // 002EB946 jle 0x002EB982
    c.edx = R32(c.ebx + 0x1000u);  // 002EB948 mov edx, [ebx+0x1000]
    c.edi = c.edi;  // 002EB94E mov edi, edi
loc_002EB950:
    c.eax = R32(c.edx);  // 002EB950 mov eax, [edx]
    if ((uint32_t(R8(c.eax + 0x4u)) & 0x8u) != 0) {  // 002EB956 jz 0x002EB97A
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EB958 movaps xmm0, [eax+0x10]
        { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002EB95C movaps xmm2, [eax+0x20]
        c.xmm[3] = c.xmm[1];  // 002EB960 movaps xmm3, xmm1
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 002EB963 subps xmm3, xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002EB966 subps xmm0, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002EB969 maxps xmm0, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002EB96C cmpps xmm0, xmm2, 0x01
        { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002EB970 movmskps eax, xmm0
        c.eax = c.eax & 0x7u;  // 002EB973 and eax, 0x07
        if ((c.eax & 0xFF) == 0x7u) goto loc_002EB98E;  // 002EB978 jz 0x002EB98E
    }
    c.ecx = c.ecx + 1u;  // 002EB97A inc ecx
    c.edx = c.edx + 0x8u;  // 002EB97B add edx, 0x08
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_002EB950;  // 002EB980 jl 0x002EB950
loc_002EB982:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 002EB982 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_002EBAE2;  // 002EB988 jz 0x002EBAE2
loc_002EB98E:
    c.esi = R32(c.esp + 0x5Cu);  // 002EB98E mov esi, [esp+0x5C]
loc_002EB992:
    c.ecx = R32(c.edi + 0x5Cu);  // 002EB992 mov ecx, [edi+0x5C]
    c.edx = R32(c.esi + 0x7Cu);  // 002EB995 mov edx, [esi+0x7C]
    Push(c, c.ecx);  // 002EB998 push ecx
    Push(c, c.edx);  // 002EB999 push edx
    c.eax = c.esp + 0x18u;  // 002EB99A lea eax, [esp+0x18]
    Push(c, c.eax);  // 002EB99E push eax
    c.ecx = c.esp + 0x4Cu;  // 002EB99F lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 002EB9A3 push ecx
    c.edx = c.esp + 0x70u;  // 002EB9A4 lea edx, [esp+0x70]
    Push(c, c.edx);  // 002EB9A8 push edx
    c.eax = c.esp + 0x84u;  // 002EB9A9 lea eax, [esp+0x84]
    Push(c, c.esi);  // 002EB9B0 push esi
    Push(c, c.eax);  // 002EB9B1 push eax
    CallAt(c, 0x002EA190, 0x002EB9B7);  // 002EB9B2 call 0x002EA190
    LoadSS(c, 0, R32(0x83EB20u));  // 002EB9B7 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x1Cu;  // 002EB9BF add esp, 0x1C
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_002EBAE2;  // 002EB9CA jbe 0x002EBAE2
    if ((uint32_t(R8(c.esp + 0x94u)) & 0x8u) == 0) goto loc_002EBAE2;  // 002EB9D8 jz 0x002EBAE2
    c.eax = R32(0x95FFACu);  // 002EB9DE mov eax, [0x0095FFAC]
    ua = c.eax;
    c.eax = R32(0x92EFF4u);  // 002EB9E5 mov eax, [0x0092EFF4]
    if (ua != 0) {  // 002EB9EA jz 0x002EB9F7
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x18u)));  // 002EB9EC mov cl, byte ptr [eax+0x18]
        if (int8_t((c.ecx & 0xFF)) <= 0) goto loc_002EBAE2;  // 002EB9F1 jle 0x002EBAE2
    }
    c.ecx = R32(c.eax);  // 002EB9F7 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 002EB9F9 movss xmm0, dword ptr [esp+0x80]
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);  // 002EBA02 movss [ecx+0x64], xmm0
    c.edx = R32(c.eax);  // 002EBA07 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 002EBA09 movss xmm0, dword ptr [esp+0x84]
    W32(c.edx + 0x68u, c.xmm[0].u[0]);  // 002EBA12 movss [edx+0x68], xmm0
    c.ecx = R32(c.eax);  // 002EBA17 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 002EBA19 movss xmm0, dword ptr [esp+0x88]
    W32(c.ecx + 0x6Cu, c.xmm[0].u[0]);  // 002EBA22 movss [ecx+0x6C], xmm0
    c.ecx = R32(c.esp + 0x58u);  // 002EBA27 mov ecx, [esp+0x58]
    if (c.ecx == 0) {  // 002EBA2D jnz 0x002EBADC
        c.ecx = R32(c.eax);  // 002EBA33 mov ecx, [eax]
        c.xmm[2] = X86Xmm{};  // 002EBA35 xorps xmm2, xmm2
        LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 002EBA38 movss xmm3, dword ptr [esp+0x2C]
        c.xmm[0] = c.xmm[2];  // 002EBA3E movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x64u);  // 002EBA41 subss xmm0, [ecx+0x64]
        c.xmm[1] = c.xmm[2];  // 002EBA46 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x68u);  // 002EBA49 subss xmm1, [ecx+0x68]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x6Cu);  // 002EBA4E subss xmm2, [ecx+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002EBA53 mulss xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);  // 002EBA57 addss xmm0, [ecx]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002EBA5B movss [esp+0x10], xmm0
        c.edx = R32(c.eax);  // 002EBA61 mov edx, [eax]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002EBA63 mulss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + 0x4u);  // 002EBA67 addss xmm1, [edx+0x04]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002EBA6C movss [esp+0x14], xmm1
        c.ecx = R32(c.eax);  // 002EBA72 mov ecx, [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002EBA74 mulss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ecx + 0x8u);  // 002EBA78 addss xmm2, [ecx+0x08]
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 002EBA7D movss [esp+0x18], xmm2
        c.edx = R32(c.eax + 0x5Cu);  // 002EBA83 mov edx, [eax+0x5C]
        c.ecx = R32(c.eax);  // 002EBA86 mov ecx, [eax]
        c.eax = R32(c.ecx + 0x7Cu);  // 002EBA88 mov eax, [ecx+0x7C]
        Push(c, c.edx);  // 002EBA8B push edx
        Push(c, c.eax);  // 002EBA8C push eax
        c.edx = c.esp + 0x18u;  // 002EBA8D lea edx, [esp+0x18]
        Push(c, c.edx);  // 002EBA91 push edx
        c.eax = c.esp + 0x4Cu;  // 002EBA92 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 002EBA96 push eax
        c.edx = c.esp + 0x70u;  // 002EBA97 lea edx, [esp+0x70]
        Push(c, c.edx);  // 002EBA9B push edx
        Push(c, c.ecx);  // 002EBA9C push ecx
        c.eax = c.esp + 0x88u;  // 002EBA9D lea eax, [esp+0x88]
        Push(c, c.eax);  // 002EBAA4 push eax
        CallAt(c, 0x002EA190, 0x002EBAAA);  // 002EBAA5 call 0x002EA190
        LoadSS(c, 0, R32(0x83EB20u));  // 002EBAAA movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x1Cu;  // 002EBAB2 add esp, 0x1C
        if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_002EBAE2;  // 002EBABD jbe 0x002EBAE2
        if ((uint32_t(R8(c.esp + 0x94u)) & 0x8u) == 0) goto loc_002EBAE2;  // 002EBAC7 jz 0x002EBAE2
        c.ecx = R32(0x92EFF4u);  // 002EBAC9 mov ecx, [0x0092EFF4]
        c.eax = R32(c.ecx);  // 002EBACF mov eax, [ecx]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x10u);  // 002EBAD1 or dword ptr [eax+0x2C], 0x10
        c.edi = Pop(c);  // 002EBAD5 pop edi
        c.esi = Pop(c);  // 002EBAD6 pop esi
        c.ebx = Pop(c);  // 002EBAD7 pop ebx
        c.esp = c.ebp;  // 002EBAD8 mov esp, ebp
        c.ebp = Pop(c);  // 002EBADA pop ebp
        return Ret(c);  // 002EBADB ret
    }
    c.eax = R32(c.eax);  // 002EBADC mov eax, [eax]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x10u);  // 002EBADE or dword ptr [eax+0x2C], 0x10
loc_002EBAE2:
    c.edi = Pop(c);  // 002EBAE2 pop edi
    c.esi = Pop(c);  // 002EBAE3 pop esi
    c.ebx = Pop(c);  // 002EBAE4 pop ebx
    c.esp = c.ebp;  // 002EBAE5 mov esp, ebp
    c.ebp = Pop(c);  // 002EBAE7 pop ebp
    return Ret(c);  // 002EBAE8 ret
}
}  // namespace decomp

DECOMP_FUNC(002EB610) { decomp::PM_CheckLadderMove(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// BG_InitWeapons (002CDF00): allocates the weapon table and loads every weapon definition
void BG_InitWeapons(X86Context& c) {
    uint32_t ua = 0;
    goto loc_002CDF00;
loc_002C80B0:
    c.eax = R32(0x95F4D4u);  // 002C80B0 mov eax, [0x0095F4D4]
    Push(c, c.esi);  // 002C80B5 push esi
    c.esi = 0x1u;  // 002C80B6 mov esi, 0x01
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002C8101;  // 002C80BD jl 0x002C8101
loc_002C80C0:
    c.eax = R32(0x95F4D8u);  // 002C80C0 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.esi * 4);  // 002C80C5 mov eax, [eax+esi*4]
    c.ecx = R32(c.eax + 0x840u);  // 002C80C8 mov ecx, [eax+0x840]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002C80F7;  // 002C80D1 jz 0x002C80F7
    Push(c, c.ecx);  // 002C80D3 push ecx
    c.eax = c.eax + 0x844u;  // 002C80D4 add eax, 0x844
    Push(c, c.eax);  // 002C80D9 push eax
    CallAt(c, 0x0024F860, 0x002C80DF);  // 002C80DA call 0x0024F860
    c.esp = c.esp + 0x8u;  // 002C80DF add esp, 0x08
    if (c.eax != 0) goto loc_002C80F7;  // 002C80E4 jnz 0x002C80F7
    Push(c, 0x20u);  // 002C80E6 push 0x20
    Push(c, 0x835410u);  // 002C80E8 push 0x835410
    Push(c, 0x1u);  // 002C80ED push 0x01
    CallAt(c, 0x002938F0, 0x002C80F4);  // 002C80EF call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002C80F4 add esp, 0x0C
loc_002C80F7:
    c.eax = R32(0x95F4D4u);  // 002C80F7 mov eax, [0x0095F4D4]
    c.esi = c.esi + 1u;  // 002C80FC inc esi
    if (int32_t(c.esi) <= int32_t(c.eax)) goto loc_002C80C0;  // 002C80FF jle 0x002C80C0
loc_002C8101:
    c.esi = Pop(c);  // 002C8101 pop esi
    return Ret(c);  // 002C8102 ret
loc_002CDF00:
    SetLow8(c.eax, uint32_t(R8(0x98AD38u)));  // 002CDF00 mov al, byte ptr [0x0098AD38]
    if ((c.eax & 0xFF) != 0) goto loc_002CDFE7;  // 002CDF07 jnz 0x002CDFE7
    c.edx = R32(0x95F59Cu);  // 002CDF0D mov edx, [0x0095F59C]
    ua = c.edx;
    Push(c, c.ebx);  // 002CDF15 push ebx
    c.ebx = 0x1u;  // 002CDF16 mov ebx, 0x01
    Push(c, c.edi);  // 002CDF1B push edi
    W8(0x98AD38u, uint8_t((c.ebx & 0xFF)));  // 002CDF1C mov byte ptr [0x0098AD38], bl
    if (ua != 0) {  // 002CDF22 jz 0x002CDF2F
        c.eax = R32(0x95F5A0u);  // 002CDF24 mov eax, [0x0095F5A0]
        if (c.eax != 0) goto loc_002CDF64;  // 002CDF2B jnz 0x002CDF64
        goto loc_002CDF5E;  // 002CDF2D jmp 0x002CDF5E
    }
    Push(c, 0xCF4u);  // 002CDF2F push 0xCF4
    Push(c, 0x837B7Cu);  // 002CDF34 push 0x837B7C
    Push(c, 0x83534Cu);  // 002CDF39 push 0x83534C
    Push(c, 0x170u);  // 002CDF3E push 0x170
    CallAt(c, 0x00042C20, 0x002CDF48);  // 002CDF43 call 0x00042C20
    c.edx = c.eax;  // 002CDF48 mov edx, eax
    c.esp = c.esp + 0x10u;  // 002CDF4A add esp, 0x10
    c.ecx = 0x5Cu;  // 002CDF4D mov ecx, 0x5C
    c.eax = 0u;  // 002CDF52 xor eax, eax
    c.edi = c.edx;  // 002CDF54 mov edi, edx
    W32(0x95F59Cu, c.edx);  // 002CDF56 mov [0x0095F59C], edx
    x86_rep_stos(c, kernel::g_base, 4);  // 002CDF5C rep stosd
loc_002CDF5E:
    W32(0x95F5A0u, c.ebx);  // 002CDF5E mov [0x0095F5A0], ebx
loc_002CDF64:
    ua = c.edx;
    W32(0x95F4D8u, c.edx);  // 002CDF66 mov [0x0095F4D8], edx
    if (ua == 0) {  // 002CDF6C jnz 0x002CDF7C
        Push(c, 0x8353E8u);  // 002CDF6E push 0x8353E8
        Push(c, c.ebx);  // 002CDF73 push ebx
        CallAt(c, 0x002938F0, 0x002CDF79);  // 002CDF74 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002CDF79 add esp, 0x08
    }
    c.eax = 0u;  // 002CDF7C xor eax, eax
    c.ecx = 0x5Cu;  // 002CDF7E mov ecx, 0x5C
    c.edi = 0x935128u;  // 002CDF83 mov edi, 0x935128
    x86_rep_stos(c, kernel::g_base, 4);  // 002CDF88 rep stosd
    c.edx = 0x832430u;  // 002CDF8A mov edx, 0x832430
    c.ecx = 0x5Cu;  // 002CDF8F mov ecx, 0x5C
    c.edi = 0x928368u;  // 002CDF94 mov edi, 0x928368
    x86_rep_stos(c, kernel::g_base, 4);  // 002CDF99 rep stosd
    W32(0x929818u, c.eax);  // 002CDF9B mov [0x00929818], eax
    W32(0x935128u, c.edx);  // 002CDFA0 mov [0x00935128], edx
    W32(0x92F5ECu, c.ebx);  // 002CDFA6 mov [0x0092F5EC], ebx
    W32(0x935338u, c.eax);  // 002CDFAC mov [0x00935338], eax
    W32(0x928368u, c.edx);  // 002CDFB1 mov [0x00928368], edx
    W32(0x929B14u, c.ebx);  // 002CDFB7 mov [0x00929B14], ebx
    CallAt(c, 0x002C2AA0, 0x002CDFC2);  // 002CDFBD call 0x002C2AA0
    CallAt(c, 0x002ACF50, 0x002CDFC7);  // 002CDFC2 call 0x002ACF50
    CallAt(c, 0x002B5C40, 0x002CDFCC);  // 002CDFC7 call 0x002B5C40
    CallAt(c, 0x002B5A70, 0x002CDFD1);  // 002CDFCC call 0x002B5A70
    CallAt(c, 0x002B5920, 0x002CDFD6);  // 002CDFD1 call 0x002B5920
    CallAt(c, 0x002ACDB0, 0x002CDFDB);  // 002CDFD6 call 0x002ACDB0
    CallAt(c, 0x002ACC10, 0x002CDFE0);  // 002CDFDB call 0x002ACC10
    c.edi = Pop(c);  // 002CDFE0 pop edi
    c.ebx = Pop(c);  // 002CDFE1 pop ebx
    goto loc_002C80B0;  // 002CDFE2 jmp 0x002C80B0
loc_002CDFE7:
    return Ret(c);  // 002CDFE7 ret
}
}  // namespace decomp

DECOMP_FUNC(002CDF00) { decomp::BG_InitWeapons(ctx); }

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

// CL_ApplyFrontEndReturnState (002F0750): applies the state saved for a return from the front end
void CL_ApplyFrontEndReturnState(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x92BDF4u);  // 002F0750 mov ecx, [0x0092BDF4]
    SetLow8(c.eax, uint32_t(R8(0x95EE01u)));  // 002F0756 mov al, byte ptr [0x0095EE01]
    Push(c, c.ebx);  // 002F075B push ebx
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 002F075C and ecx, 0xFFFFFFFD
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 002F0761 push esi
    W32(0x92BDF4u, c.ecx);  // 002F0762 mov [0x0092BDF4], ecx
    c.ebx = 0x1u;  // 002F0768 mov ebx, 0x01
    if (ua == 0) goto loc_002F081E;  // 002F076D jz 0x002F081E
    Push(c, c.edi);  // 002F0773 push edi
    c.edi = 0x8DCE30u;  // 002F0774 mov edi, 0x8DCE30
    CallAt(c, 0x00332E20, 0x002F077E);  // 002F0779 call 0x00332E20
    c.eax = R32(0x8DCE50u);  // 002F077E mov eax, [0x008DCE50]
    ua = c.eax;
    c.edi = Pop(c);  // 002F0785 pop edi
    if (ua == 0) {  // 002F0786 jnz 0x002F078D
        CallAt(c, 0x002C5200, 0x002F078D);  // 002F0788 call 0x002C5200
    }
    if (R32(0x8DCE50u) == c.ebx) {  // 002F0793 jnz 0x002F079A
        CallAt(c, 0x002C51A0, 0x002F079A);  // 002F0795 call 0x002C51A0
    }
    if (R32(0x8DCE50u) == 0x2u) {  // 002F07A1 jnz 0x002F07A8
        CallAt(c, 0x002C5140, 0x002F07A8);  // 002F07A3 call 0x002C5140
    }
    c.eax = R32(0x8DCE48u);  // 002F07A8 mov eax, [0x008DCE48]
    ua = c.eax;
    c.esi = R32(0x95F8FCu);  // 002F07AF mov esi, [0x0095F8FC]
    if (int32_t(ua) <= 0) {  // 002F07B5 jnle 0x002F07DB
        Push(c, c.ebx);  // 002F07B7 push ebx
        Push(c, 0x82E058u);  // 002F07B8 push 0x82E058
        Push(c, 0x82CA00u);  // 002F07BD push 0x82CA00
        W8(0x95F919u, uint8_t((c.ebx & 0xFF)));  // 002F07C2 mov byte ptr [0x0095F919], bl
        CallAt(c, 0x0029C030, 0x002F07CD);  // 002F07C8 call 0x0029C030
        c.eax = R32(c.esi);  // 002F07CD mov eax, [esi]
        c.esp = c.esp + 0xCu;  // 002F07CF add esp, 0x0C
        Push(c, 0x5u);  // 002F07D2 push 0x05
        c.ecx = c.esi;  // 002F07D4 mov ecx, esi
        CallAt(c, R32(c.eax + 0xCu), 0x002F07D9);  // 002F07D6 call [eax+0x0C]
        goto loc_002F0814;  // 002F07D9 jmp 0x002F0814
    }
    if (int32_t(c.eax) <= int32_t(0x5u)) {  // 002F07DE jnle 0x002F0804
        Push(c, c.ebx);  // 002F07E0 push ebx
        Push(c, 0x82E058u);  // 002F07E1 push 0x82E058
        Push(c, 0x82CA00u);  // 002F07E6 push 0x82CA00
        W8(0x95F919u, uint8_t((c.ebx & 0xFF)));  // 002F07EB mov byte ptr [0x0095F919], bl
        CallAt(c, 0x0029C030, 0x002F07F6);  // 002F07F1 call 0x0029C030
        c.edx = R32(c.esi);  // 002F07F6 mov edx, [esi]
        c.esp = c.esp + 0xCu;  // 002F07F8 add esp, 0x0C
        Push(c, 0x3u);  // 002F07FB push 0x03
        c.ecx = c.esi;  // 002F07FD mov ecx, esi
        CallAt(c, R32(c.edx + 0xCu), 0x002F0802);  // 002F07FF call [edx+0x0C]
        goto loc_002F0814;  // 002F0802 jmp 0x002F0814
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F0807 jnle 0x002F080D
        Push(c, 0x4u);  // 002F0809 push 0x04
        goto loc_002F080F;  // 002F080B jmp 0x002F080F
    }
    Push(c, 0x2u);  // 002F080D push 0x02
loc_002F080F:
    CallAt(c, 0x0032DE50, 0x002F0814);  // 002F080F call 0x0032DE50
loc_002F0814:
    c.eax = 0x95F8D0u;  // 002F0814 mov eax, 0x95F8D0
    CallAt(c, 0x0031FF30, 0x002F081E);  // 002F0819 call 0x0031FF30
loc_002F081E:
    SetLow8(c.eax, uint32_t(R8(0x95F918u)));  // 002F081E mov al, byte ptr [0x0095F918]
    if ((c.eax & 0xFF) == 0) goto loc_002F08CF;  // 002F0825 jz 0x002F08CF
    c.ecx = R32(0x95F8F8u);  // 002F082B mov ecx, [0x0095F8F8]
    ua = c.ecx;
    W8(0x95F918u, uint8_t(0x0u));  // 002F0833 mov byte ptr [0x0095F918], 0x00
    if (ua != 0) {  // 002F083A jz 0x002F0841
        c.eax = R32(c.ecx);  // 002F083C mov eax, [ecx]
        Push(c, c.ebx);  // 002F083E push ebx
        CallAt(c, R32(c.eax), 0x002F0841);  // 002F083F call [eax]
    }
    SetLow8(c.eax, uint32_t(R8(0x95EE01u)));  // 002F0841 mov al, byte ptr [0x0095EE01]
    ua = (c.eax & 0xFF);
    W32(0x95F8F8u, 0x0u);  // 002F0848 mov dword ptr [0x0095F8F8], 0x00
    if (ua != 0) goto loc_002F08CF;  // 002F0852 jnz 0x002F08CF
    c.eax = R32(0x8DCE48u);  // 002F0854 mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= 0) {  // 002F085B jnle 0x002F0887
        c.esi = R32(0x95F8FCu);  // 002F085D mov esi, [0x0095F8FC]
        Push(c, c.ebx);  // 002F0863 push ebx
        Push(c, 0x82E058u);  // 002F0864 push 0x82E058
        Push(c, 0x82CA00u);  // 002F0869 push 0x82CA00
        W8(0x95F919u, uint8_t((c.ebx & 0xFF)));  // 002F086E mov byte ptr [0x0095F919], bl
        CallAt(c, 0x0029C030, 0x002F0879);  // 002F0874 call 0x0029C030
        c.edx = R32(c.esi);  // 002F0879 mov edx, [esi]
        c.esp = c.esp + 0xCu;  // 002F087B add esp, 0x0C
        Push(c, 0x5u);  // 002F087E push 0x05
        c.ecx = c.esi;  // 002F0880 mov ecx, esi
        CallAt(c, R32(c.edx + 0xCu), 0x002F0885);  // 002F0882 call [edx+0x0C]
        goto loc_002F08A6;  // 002F0885 jmp 0x002F08A6
    }
    if (int32_t(c.eax) <= int32_t(0x5u)) {  // 002F088A jnle 0x002F0890
        Push(c, 0x3u);  // 002F088C push 0x03
        goto loc_002F089B;  // 002F088E jmp 0x002F089B
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 002F0893 jnle 0x002F0899
        Push(c, 0x4u);  // 002F0895 push 0x04
        goto loc_002F089B;  // 002F0897 jmp 0x002F089B
    }
    Push(c, 0x2u);  // 002F0899 push 0x02
loc_002F089B:
    c.esi = R32(0x95F8FCu);  // 002F089B mov esi, [0x0095F8FC]
    CallAt(c, 0x0032DE50, 0x002F08A6);  // 002F08A1 call 0x0032DE50
loc_002F08A6:
    c.eax = 0x95F8D0u;  // 002F08A6 mov eax, 0x95F8D0
    CallAt(c, 0x0031FF30, 0x002F08B0);  // 002F08AB call 0x0031FF30
    c.eax = R32(0x95F4F0u);  // 002F08B0 mov eax, [0x0095F4F0]
    LoadSS(c, 0, R32(0x82EED0u));  // 002F08B5 movss xmm0, dword ptr [0x0082EED0]
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F08BD movss [eax+0x34], xmm0
    c.ebx = R32(c.eax + 0x28u);  // 002F08C2 mov ebx, [eax+0x28]
    c.eax = R32(0x95F638u);  // 002F08C5 mov eax, [0x0095F638]
    CallAt(c, 0x00292CB0, 0x002F08CF);  // 002F08CA call 0x00292CB0
loc_002F08CF:
    c.esi = Pop(c);  // 002F08CF pop esi
    c.ebx = Pop(c);  // 002F08D0 pop ebx
    return Ret(c);  // 002F08D1 ret
}
}  // namespace decomp

DECOMP_FUNC(002F0750) { decomp::CL_ApplyFrontEndReturnState(ctx); }
