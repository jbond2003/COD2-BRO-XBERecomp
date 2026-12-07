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
#include "decomp/decomp.h"

#include <cmath>
#include <utility>

namespace decomp {
namespace {

constexpr uint32_t kPm = 0x0092EFF4;             // pm, the pmove running: its turret arcs at +0x64 (centre), +0x70
constexpr uint32_t kLadderArc = 0x009352A4;      // the yaw arc on a ladder, in degrees (an int)
constexpr uint32_t kProneArc = 0x0092E95C;       // the prone yaw arc, in degrees (an int)
constexpr uint32_t kProneArcClass3 = 0x00927DFC;  // the same with a weapon of class 3
constexpr uint32_t kDebugDraw = 0x00950BCC;      // nonzero: a debug line along the view
constexpr uint32_t kWeaponDefs = 0x0095F4D8;     // the weapon defs by number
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

// movss xmm, m32: the value in the low lane, the others cleared
void Load(X86Context& c, int r, float v) {
    c.xmm[r] = {};
    c.xmm[r].f[0] = v;
}
void Zero(X86Context& c, int r) { c.xmm[r] = {}; }                       // xorps xmm, xmm
void Copy(X86Context& c, int d, int s) { c.xmm[d] = c.xmm[s]; }          // movaps
uint32_t Units(float v) { return uint32_t(sse_cvtt(v)) & 0xFFFF; }       // cvttss2si; and 0xffff
float FromUnits(uint32_t units) { return float(int32_t(units)); }        // cvtsi2ss

// up by `full` while below `zero`, else down by it while at or above it (AngleNormalize360's loops)
void Wrap360(float& v, float zero, float full) {
    if (zero > v) {
        do v = v + full;
        while (zero > v);
    } else if (v >= full) {
        do v = v - full;
        while (v >= full);
    }
}

// up by 360 while at or below -180 (`low`), else down by it while above 180 (`high`) (AngleNormalize180's loops)
void Wrap180(float& v, float low, float high, float full) {
    if (low >= v) {
        do v = v + full;
        while (low >= v);
    } else if (v > high) {
        do v = v - full;
        while (v > high);
    }
}

// fld m32; fabs; fstp m32: |v| through the x87 register the game uses, stored to `slot` as a float
float AbsTo(X86Context& c, uint32_t slot, float v) {
    x87_push(c, double(v));
    c.st[c.top] = std::fabs(c.st[c.top]);
    const float r = float(c.st[c.top]);
    kernel::G<float>(slot) = r;
    x87_pop(c);
    return r;
}

// fld a; fld b; (fxch st1;) fcomip st0, st1; fstp st0: the pair compared, left in the x87 registers as the game
// leaves them; st0 is b, or a after the exchange
struct X87Pair {
    double st0, st1;
};
X87Pair X87Compare(X86Context& c, float a, float b, bool exchange) {
    x87_push(c, double(a));
    x87_push(c, double(b));
    if (exchange) std::swap(c.st[c.top], c.st[(c.top + 1) & 7]);
    const X87Pair p{c.st[c.top], c.st[(c.top + 1) & 7]};
    x87_pop(c);
    x87_pop(c);
    return p;
}

// a call from the game's frame: the arguments pushed below `esp`, the game's return address, the registers as the
// caller set them in c; the callee leaves eax, ecx, edx, the xmm and the x87 registers as it does
uint32_t FrameCall(X86Context& c, uint32_t esp, uint32_t ret, uint32_t fn, std::initializer_list<uint32_t> args) {
    c.esp = esp;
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

}  // namespace

// PM_UpdateViewAngles(eax ps; cmd, old cmd, trace). Unless the player is dead or further (pm_type >= 4: then only
// the lean): the pitch is the command's plus delta_angles[0] (+0x54) as shorts, kept within 16000 (on a turret or in
// a vehicle, eFlags 0x100000: 12000, 6000 with +0x4e8 == 2) by moving the delta; the view angles (+0x9c) from the
// shorts. On a turret each angle with an arc of 1 or more (pm +0x70) is kept within it of the arc's centre (pm +0x64)
// by the delta; on a ladder (pm_flags 0x10, +0x60 zero) the yaw within the ladder arc of the ladder's facing
// (vectoyaw of +0x64, + 180). Then, off a turret and vehicle (eFlags 0x106000) and when prone (pm_flags 1, or 0x20
// with a weapon of class 3): a debug line along the view, then the prone yaw (+0x450) turned toward the view when the
// view is near the arc's end or the stick is held, each step checked with PM_CheckProneTurn and BG_CheckProneValid;
// the view yaw brought back toward it while the body cannot turn; the view yaw kept within the prone arc of it; if
// anything moved, pm_flags 0x8000 and 98% of a reversal back; and the pitch kept within 45 of the prone pitch
// (+0x458). Last the sticky aim and, but for pm_types 2 and 3, the lean. Every change of the view moves the matching
// delta angle by the same amount in shorts.
void PM_UpdateViewAngles(X86Context& c, uint32_t ps) {
    float &x0 = c.xmm[0].f[0], &x1 = c.xmm[1].f[0], &x2 = c.xmm[2].f[0], &x3 = c.xmm[3].f[0];
    float &x4 = c.xmm[4].f[0], &x5 = c.xmm[5].f[0], &x6 = c.xmm[6].f[0];

    // the frame: push ebp; mov ebp, esp; and esp, ~15; sub esp, 0x34; push ebx, esi, edi (F: esp after them)
    const uint32_t entry = c.esp, old_ebp = c.ebp;
    const uint32_t cmd = kernel::R32(entry + 4), old_cmd = kernel::R32(entry + 8), trace = kernel::R32(entry + 12);
    kernel::W32(entry - 4, old_ebp);
    c.ebp = entry - 4;
    const uint32_t F = ((entry - 4) & ~15u) - 0x34 - 12;
    kernel::W32(F + 8, c.ebx);
    kernel::W32(F + 4, c.esi);
    kernel::W32(F, c.edi);
    const auto S = [F](uint32_t off) -> float& { return kernel::G<float>(F + off); };
    const auto SU = [F](uint32_t off) -> uint32_t& { return kernel::G<uint32_t>(F + off); };
    c.ebx = cmd;
    c.edi = ps;

    const auto leave = [&] {
        c.edi = kernel::R32(F);
        c.esi = kernel::R32(F + 4);
        c.ebx = kernel::R32(F + 8);
        c.ebp = kernel::R32(entry - 4);
        c.esp = entry;
    };

    if (at<int32_t>(ps, 0x24) >= 4) {
        c.eax = cmd;
        FrameCall(c, F, 0x002E5552, kUpdateLean, {trace});
        leave();
        return;
    }

    // the pitch: the command's plus the delta as shorts, within the limit
    int16_t pitch = int16_t(at<uint16_t>(cmd, 0x08) + at<uint16_t>(ps, 0x54));
    c.edx = at<uint32_t>(ps, 0xC0);
    Load(c, 0, at<float>(ps, 0xA0));
    c.esi = 0x100000;
    S(0x20) = x0;  // the yaw before the command
    int32_t limit = 0x3E80;
    if (c.edx & c.esi) {
        limit = 0x2EE0;
        if (at<int32_t>(ps, 0x4E8) == 2) limit = 0x1770;
    }
    if (pitch > limit) {
        at<uint32_t>(ps, 0x54) = uint32_t(limit) - at<uint32_t>(cmd, 0x08);
        pitch = int16_t(limit);
    } else if (pitch < -limit) {
        at<uint32_t>(ps, 0x54) = 0u - (at<uint32_t>(cmd, 0x08) + uint32_t(limit));
        pitch = int16_t(-limit);
    }

    // the view angles from the shorts
    Load(c, 5, g(kToDeg));
    c.edx = uint32_t(int32_t(pitch));
    c.ebx = ps + 0x9C;
    x0 = FromUnits(c.edx);
    x0 = x0 * x5;
    at<float>(ps, 0x9C) = x0;
    x0 = float(int16_t(at<uint16_t>(cmd, 0x0C) + at<uint16_t>(ps, 0x58)));
    x0 = x0 * x5;
    at<float>(ps, 0xA0) = x0;
    x0 = float(int16_t(at<uint16_t>(ps, 0x5C) + at<uint16_t>(cmd, 0x10)));
    x0 = x0 * x5;
    at<float>(ps, 0xA4) = x0;
    Load(c, 0, at<float>(ps, 0xA0));
    S(0x24) = x0;  // the yaw from the command

    bool arcs_done = false;  // 58E6 (xmm3 cleared) or 58E9
    if (at<uint32_t>(ps, 0xC0) & c.esi) {
        // on a turret or in a vehicle: each angle within its arc of the arc's centre
        const uint32_t pm = title_global<uint32_t>(kPm);
        if (pm == 0) {
            Zero(c, 3);
        } else {
            Load(c, 0, at<float>(pm, 0x70));
            Zero(c, 3);
            c.edx = pm + 0x70;
            bool any = !(x0 == x3);
            if (!any) {
                Load(c, 0, at<float>(pm, 0x74));
                any = !(x0 == x3);
            }
            if (!any) {
                Load(c, 0, at<float>(pm, 0x78));
                any = !(x0 == x3);
            }
            if (any) {
                for (uint32_t i = 0; i < 3; i++) {
                    const uint32_t arc = pm + 0x70 + i * 4, view = ps + 0x9C + i * 4;
                    c.edx = 3 - i;
                    c.esi = kernel::R32(arc);
                    SU(0x14) = c.esi;
                    AbsTo(c, F + 0x10, S(0x14));
                    const X87Pair small = X87Compare(c, S(0x10), g(kOne), false);
                    if (small.st0 > small.st1) continue;  // an arc under 1: free
                    Load(c, 0, kernel::G<float>(arc - 0x0C));
                    x0 = x0 - kernel::G<float>(view);
                    Load(c, 4, g(kToShort));
                    Load(c, 1, g(k360));
                    x0 = x0 * x4;
                    c.esi = Units(x0);
                    x0 = FromUnits(c.esi);
                    x0 = x0 * x5;
                    S(0x18) = x0;
                    if (x0 > g(k180)) {
                        x0 = x0 - x1;
                        S(0x18) = x0;
                    }
                    c.esi = kernel::R32(arc);
                    SU(0x0C) = c.esi;
                    AbsTo(c, F + 0x10, S(0x0C));
                    {
                        x87_push(c, double(S(0x10)));
                        S(0x1C) = float(c.st[c.top]);
                        x87_pop(c);
                    }
                    AbsTo(c, F + 0x10, S(0x18));
                    const X87Pair out = X87Compare(c, S(0x10), S(0x1C), true);
                    if (!(out.st0 > out.st1)) continue;  // within the arc
                    if (x0 > kernel::G<float>(arc)) {
                        x0 = x0 - kernel::G<float>(arc);
                        Copy(c, 2, 0);
                    } else {
                        Load(c, 2, kernel::G<float>(arc));
                        x2 = x2 + x0;
                    }
                    c.ebx = kernel::R32(view - 0x48);
                    Copy(c, 0, 2);
                    x0 = x0 * x4;
                    c.esi = Units(x0);
                    c.ebx += c.esi;
                    kernel::W32(view - 0x48, c.ebx);  // delta_angles[i]
                    if (x2 > x3) {
                        Load(c, 0, kernel::G<float>(arc - 0x0C));
                        x0 = x0 - kernel::G<float>(arc);
                    } else {
                        Load(c, 0, kernel::G<float>(arc));
                        x0 = x0 + kernel::G<float>(arc - 0x0C);
                    }
                    Wrap360(x0, x3, x1);
                    kernel::G<float>(view) = x0;
                }
                c.edx = 0;
            }
        }
        arcs_done = true;
    } else if ((at<uint8_t>(ps, 0x2C) & 0x10) && at<uint32_t>(ps, 0x60) == 0 &&
               (c.esi = title_global<uint32_t>(kLadderArc)) != 0) {
        // on a ladder: the yaw within the ladder arc of the ladder's facing
        c.eax = 0;
        c.ecx = ps + 0x64;
        FrameCall(c, F, 0x002E57EA, kVecToYaw, {});
        Load(c, 5, g(k180));
        Load(c, 4, g(kToShort));
        x0 = x0 + x5;
        Copy(c, 1, 0);
        x1 = x1 - at<float>(ps, 0xA0);
        x1 = x1 * x4;
        c.edx = Units(x1);
        Load(c, 1, g(k360));
        x2 = FromUnits(c.edx);
        x2 = x2 * g(kToDeg);
        if (x2 > x5) x2 = x2 - x1;
        x3 = FromUnits(c.esi);
        bool clamp = x2 > x3;
        if (!clamp) {
            c.esi = 0u - c.esi;
            x6 = FromUnits(c.esi);
            clamp = x6 > x2;
        }
        if (clamp) {
            if (x2 > x3) {
                x2 = x2 - x3;
            } else {
                x3 = x3 + x2;
                Copy(c, 2, 3);
            }
            c.ecx = at<uint32_t>(ps, 0x58);
            Copy(c, 3, 2);
            x3 = x3 * x4;
            c.eax = Units(x3);
            Zero(c, 3);
            c.ecx += c.eax;
            at<uint32_t>(ps, 0x58) = c.ecx;
            const bool positive = x2 > x3;
            x2 = FromUnits(title_global<uint32_t>(kLadderArc));
            if (positive) {
                x0 = x0 - x2;
                Wrap360(x0, x3, x1);
                Zero(c, 3);
                at<float>(ps, 0xA0) = x0;
            } else {
                x2 = x2 + x0;
                Wrap360(x2, x3, x1);
                at<float>(ps, 0xA0) = x2;
                Zero(c, 3);
            }
        } else {
            Zero(c, 3);
        }
    } else {
        Zero(c, 3);
        arcs_done = true;
    }
    if (arcs_done) {
        Load(c, 1, g(k360));
        Load(c, 5, g(k180));
    }

    // prone: off a turret and vehicle, with pm_flags 1, or 0x20 and a weapon of class 3
    bool prone = !(at<uint32_t>(ps, 0xC0) & 0x106000);
    if (prone) {
        c.eax = at<uint32_t>(ps, 0x2C);
        if (!(c.eax & 1)) {
            prone = false;
            if (c.eax & 0x20) {
                c.ecx = at<uint32_t>(ps, 0x80);
                c.edx = title_global<uint32_t>(kWeaponDefs);
                c.eax = kernel::R32(c.edx + c.ecx * 4);
                prone = at<int32_t>(c.eax, 0x98) == 3;
            }
        }
    }
    if (prone) {
        if (title_global<uint32_t>(kDebugDraw) != 0) {
            // a line 18 units along the view from the eye
            Load(c, 0, at<float>(ps, 0));
            Load(c, 1, at<float>(ps, 8));
            S(0x28) = x0;
            Load(c, 0, at<float>(ps, 4));
            S(0x2C) = x0;
            x0 = FromUnits(at<uint32_t>(ps, 0x420));
            x0 = x0 + x1;
            S(0x30) = x0;
            Load(c, 0, at<float>(ps, 0xA0));
            x0 = x0 * g(0x0083EDD8);
            c.ecx = F + 0x18;
            c.eax = F + 0x14;
            FrameCall(c, F - 4, 0x002E5990, kSinCos, {Bits(x0)});
            Load(c, 0, at<float>(ps, 0x9C));
            x0 = x0 * g(0x0083EDD8);
            c.ecx = F + 0x1C;
            c.eax = F + 0x10;
            FrameCall(c, F - 4, 0x002E59B2, kSinCos, {Bits(x0)});
            Load(c, 2, S(0x1C));
            Load(c, 3, g(0x0083EB00));
            Zero(c, 1);
            x1 = x1 - S(0x10);
            Copy(c, 0, 2);
            x0 = x0 * S(0x18);
            x2 = x2 * S(0x14);
            c.ecx = F + 0x28;
            x0 = x0 * x3;
            x0 = x0 + S(0x28);
            x2 = x2 * x3;
            x2 = x2 + S(0x2C);
            x1 = x1 * x3;
            x1 = x1 + S(0x30);
            c.eax = F + 0x34;
            S(0x34) = x0;
            S(0x38) = x2;
            S(0x3C) = x1;
            FrameCall(c, F - 4, 0x002E5A23, kDebugLine, {F + 0x28, 0x0082EB9C, 1, 1, 1, 0});
            Load(c, 1, g(k360));
            Load(c, 5, g(k180));
            Zero(c, 3);
        }

        // how far the prone yaw is from the view, and the arc
        Load(c, 0, at<float>(ps, 0x450));
        x0 = x0 - at<float>(ps, 0xA0);
        x0 = x0 * g(kToShort);
        c.edx = Units(x0);
        x0 = FromUnits(c.edx);
        x0 = x0 * g(kToDeg);
        SU(0x18) = 0;  // anything moved
        S(0x0C) = x0;
        if (x0 > x5) {
            x0 = x0 - x1;
            S(0x0C) = x0;
        }
        c.ecx = title_global<uint32_t>(kWeaponDefs);
        c.eax = at<uint32_t>(ps, 0x80);
        c.edx = kernel::R32(c.ecx + c.eax * 4);
        c.ecx = at<uint32_t>(c.edx, 0x98);
        x4 = FromUnits(title_global<uint32_t>(kProneArc));
        S(0x14) = x4;
        if (c.ecx == 3) {
            x2 = FromUnits(title_global<uint32_t>(kProneArcClass3));
            S(0x14) = x2;
            Copy(c, 4, 2);
        }
        c.eax = at<uint32_t>(ps, 0x2C);
        bool turn = (c.eax & 1) && !(c.ecx == 3 && (c.eax & 0x20));
        if (turn) {
            // near the arc's end, or the stick held with the view off the body
            Copy(c, 2, 4);
            x2 = x2 - g(0x0083ECE8);
            turn = x0 > x2;
            if (!turn) {
                Copy(c, 6, 3);
                x6 = x6 - x2;
                turn = x6 > x0;
            }
            if (!turn) {
                c.eax = cmd;
                c.ecx = (c.ecx & ~0xFFu) | at<uint8_t>(c.eax, 0x14);
                if ((c.ecx & 0xFF) == 0) c.ecx = (c.ecx & ~0xFFu) | at<uint8_t>(c.eax, 0x15);
                turn = (c.ecx & 0xFF) != 0 && !(x0 == x3);
            }
        }
        if (turn) {
            // a step of 55 degrees a second: the yaw to try is the view's when within a step, else a step on
            x87_push(c, double(g(kFrametime)));
            c.st[c.top] = X87(c.st[c.top] * double(g(0x0083F14C)));
            S(0x10) = float(c.st[c.top]);
            x87_pop(c);
            AbsTo(c, F + 0x1C, S(0x0C));
            const X87Pair near = X87Compare(c, S(0x1C), S(0x10), false);
            if (near.st0 > near.st1) {
                Load(c, 0, at<float>(ps, 0xA0));
            } else if (x0 > x3) {
                Load(c, 0, at<float>(ps, 0x450));
                x0 = x0 - S(0x10);
            } else {
                Load(c, 0, S(0x10));
                x0 = x0 + at<float>(ps, 0x450);
            }
            c.ebx = trace;
            c.eax = ps;
            S(0x0C) = x0;
            c.esi = 1;
            bool fits = FrameCall(c, F, 0x002E5B7E, kCheckProneTurn, {c.ebx}) != 0;
            // back toward the prone yaw a degree at a time (the rest at the last) until the body fits
            while (!fits && c.esi != 0) {
                Load(c, 1, at<float>(ps, 0x450));
                Load(c, 0, S(0x0C));
                Load(c, 2, g(k360));
                x1 = x1 - x0;
                x1 = x1 * g(kToShort);
                c.eax = Units(x1);
                x1 = FromUnits(c.eax);
                x1 = x1 * g(kToDeg);
                S(0x10) = x1;
                if (x1 > g(k180)) {
                    x1 = x1 - x2;
                    S(0x10) = x1;
                }
                AbsTo(c, F + 0x1C, S(0x10));
                const X87Pair far = X87Compare(c, S(0x1C), g(kOne), true);
                Zero(c, 3);
                if (far.st0 > far.st1) {
                    c.esi = 1;
                    Load(c, 1, x1 > x3 ? g(kOne) : g(kMinusOne));
                } else {
                    c.esi = 0;
                    SU(0x18) = 1;
                }
                x0 = x0 + x1;
                Wrap360(x0, x3, x2);
                c.eax = ps;
                S(0x0C) = x0;
                fits = FrameCall(c, F, 0x002E5C67, kCheckProneTurn, {c.ebx}) != 0;
            }
            if (fits) {
                // the body may turn to the yaw found if the prone position is valid at both yaws
                c.edx = at<uint32_t>(ps, 0xA0);
                c.eax = 0;
                SU(0x1C) = at<uint32_t>(ps, 0x60);
                bool valid = FrameCall(c, F, 0x002E5C9D, kCheckProneValid,
                                       {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, c.edx, 0, 0, 0, c.ebx,
                                        0x42340000}) != 0;
                if (valid) {
                    c.edx = SU(0x0C);
                    c.eax = 0;
                    SU(0x1C) = at<uint32_t>(ps, 0x60);
                    valid = FrameCall(c, F, 0x002E5CCD, kCheckProneValid,
                                      {at<uint32_t>(ps, 0x7C), ps, 0x41F00000, c.edx, 0, 0, 0, c.ebx,
                                       0x42340000}) != 0;
                }
                if (valid) {
                    Load(c, 0, S(0x0C));
                    at<float>(ps, 0x450) = x0;
                } else {
                    SU(0x18) = 1;
                }
            }
            Load(c, 1, g(k360));
            Load(c, 5, g(k180));
            Zero(c, 3);
            Load(c, 4, S(0x14));
        }

        // the view yaw back toward the prone yaw while the body cannot turn to it
        Load(c, 0, at<float>(ps, 0x450));
        x0 = x0 - at<float>(ps, 0xA0);
        x0 = x0 * g(kToShort);
        c.ecx = Units(x0);
        x0 = FromUnits(c.ecx);
        x0 = x0 * g(kToDeg);
        if (x0 > x5) x0 = x0 - x1;
        S(0x10) = x0;
        bool back = !(x0 == x3) && (at<uint8_t>(ps, 0x2C) & 1);
        if (back) {
            c.eax = title_global<uint32_t>(kWeaponDefs);
            c.edx = at<uint32_t>(ps, 0x80);
            c.ecx = kernel::R32(c.eax + c.edx * 4);
            back = at<int32_t>(c.ecx, 0x98) != 3;
        }
        if (back) {
            Load(c, 0, at<float>(ps, 0x450));
            c.ebx = 1;  // steps left: 0 after the last
            for (bool stop = false; !stop;) {
                S(0x0C) = x0;  // the yaw tried for the body
                for (;;) {
                    c.eax = 0;
                    c.edx = at<uint32_t>(ps, 0x60);
                    SU(0x1C) = c.edx;
                    c.edx = at<uint32_t>(ps, 0x7C);
                    c.esi = FrameCall(c, F, 0x002E5DBC, kCheckProneValid,
                                      {c.edx, ps, 0x41F00000, SU(0x0C), 0, 0, 0, trace, 0x42340000});
                    if (c.esi != 0) {
                        Load(c, 0, S(0x0C));
                        c.eax = ps;
                        if (FrameCall(c, F, 0x002E5DD6, kCheckProneTurn, {trace}) != 0) {
                            Load(c, 0, S(0x0C));
                            at<float>(ps, 0x450) = x0;
                            stop = true;
                            break;
                        }
                    }
                    if (c.ebx == 0) {
                        stop = true;
                        break;
                    }
                    // the view yaw a degree toward the body (the rest at the last)
                    AbsTo(c, F + 0x1C, S(0x10));
                    const X87Pair far = X87Compare(c, S(0x1C), g(kOne), true);
                    if (far.st0 > far.st1) {
                        Load(c, 0, S(0x10));
                        Zero(c, 1);
                        c.ebx = 1;
                        if (x0 > x1) {
                            Load(c, 0, g(kOne));
                        } else {
                            Load(c, 0, g(kMinusOne));
                            S(0x10) = x0;
                            Load(c, 0, S(0x10));
                        }
                    } else {
                        Zero(c, 1);
                        c.ebx = 0;
                        Load(c, 0, S(0x10));
                    }
                    Load(c, 2, g(kToShort));
                    c.eax = at<uint32_t>(ps, 0x58);
                    Copy(c, 3, 0);
                    x0 = x0 + at<float>(ps, 0xA0);
                    x3 = x3 * x2;
                    c.ecx = Units(x3);
                    c.eax += c.ecx;
                    SU(0x18) = 1;
                    at<uint32_t>(ps, 0x58) = c.eax;
                    if (x1 > x0) {
                        do x0 = x0 + g(k360);
                        while (x1 > x0);
                        Load(c, 1, g(k360));
                    } else {
                        Load(c, 1, g(k360));
                        Wrap360(x0, 0.0f, x1);
                    }
                    Load(c, 3, at<float>(ps, 0x450));
                    x3 = x3 - x0;
                    x3 = x3 * x2;
                    c.edx = Units(x3);
                    at<float>(ps, 0xA0) = x0;
                    x0 = FromUnits(c.edx);
                    x0 = x0 * g(kToDeg);
                    if (x0 > g(k180)) x0 = x0 - x1;
                    S(0x10) = x0;  // how far the view is from the body now
                    if (c.esi == 0) break;  // that yaw was not valid: try one moved by what is left
                }
                if (stop) break;
                x0 = x0 + S(0x0C);
                Zero(c, 1);
                if (x1 > x0) {
                    do x0 = x0 + g(k360);
                    while (x1 > x0);
                } else {
                    Load(c, 1, g(k360));
                    Wrap360(x0, 0.0f, x1);
                }
            }
            Load(c, 1, g(k360));
            Load(c, 5, g(k180));
            Load(c, 0, S(0x10));
            Zero(c, 3);
            Load(c, 4, S(0x14));
        }

        // the view yaw within the arc of the prone yaw
        Copy(c, 2, 3);
        bool outside = x0 > x4;
        if (!outside) {
            x2 = x2 - x4;
            outside = x2 > x0;
        }
        Load(c, 6, g(kToShort));
        if (outside) {
            if (x0 > x4) {
                x0 = x0 - x4;
                Copy(c, 2, 0);
            } else {
                Copy(c, 2, 4);
                x2 = x2 + x0;
            }
            c.ecx = at<uint32_t>(ps, 0x58);
            Copy(c, 0, 2);
            x0 = x0 * x6;
            c.eax = Units(x0);
            Load(c, 0, at<float>(ps, 0x450));
            c.ecx += c.eax;
            at<uint32_t>(ps, 0x58) = c.ecx;
            if (x2 > x3)
                x0 = x0 - x4;
            else
                x0 = x0 + x4;
            Wrap360(x0, x3, x1);
            at<float>(ps, 0xA0) = x0;
        }

        // if anything moved: pm_flags 0x8000; a move of at most a degree off the old yaw (S 0x20) that goes the way
        // the command turned (S 0x24) taken back by 98%
        c.eax = SU(0x18);
        Load(c, 4, g(kToDeg));
        if (c.eax != 0) {
            c.ecx = at<uint32_t>(ps, 0x2C);
            Load(c, 0, S(0x20));
            x0 = x0 - at<float>(ps, 0xA0);
            c.ecx |= 0x8000;
            x0 = x0 * x6;
            at<uint32_t>(ps, 0x2C) = c.ecx;
            c.ecx = Units(x0);
            x0 = FromUnits(c.ecx);
            x0 = x0 * x4;
            S(0x18) = x0;
            if (x0 > x5) {
                x0 = x0 - x1;
                S(0x18) = x0;
            }
            AbsTo(c, F + 0x20, S(0x18));
            const X87Pair small = X87Compare(c, S(0x20), g(kOne), false);
            if (small.st0 >= small.st1) {
                Load(c, 2, S(0x24));
                x2 = x2 - at<float>(ps, 0xA0);
                x2 = x2 * x6;
                c.edx = Units(x2);
                x2 = FromUnits(c.edx);
                x2 = x2 * x4;
                if (x2 > x5) x2 = x2 - x1;
                x2 = x2 * x0;
                if (x2 > x3) {
                    x0 = x0 * g(0x0083F148);
                    Copy(c, 2, 0);
                    x0 = x0 + at<float>(ps, 0xA0);
                    Wrap360(x0, x3, x1);
                    c.ecx = at<uint32_t>(ps, 0x58);
                    x2 = x2 * x6;
                    c.eax = Units(x2);
                    c.ecx += c.eax;
                    at<float>(ps, 0xA0) = x0;
                    at<uint32_t>(ps, 0x58) = c.ecx;
                }
            }
        }

        // the pitch within 45 of the prone pitch
        Load(c, 0, at<float>(ps, 0x458));
        x0 = x0 - at<float>(ps, 0x9C);
        x0 = x0 * x6;
        c.ecx = Units(x0);
        x0 = FromUnits(c.ecx);
        x0 = x0 * x4;
        if (x0 > x5) x0 = x0 - x1;
        Load(c, 2, g(k45));
        bool outside_pitch = x0 > x2;
        if (!outside_pitch) {
            Load(c, 4, g(kMinus45));
            outside_pitch = x4 > x0;
        }
        if (outside_pitch) {
            if (x0 > x2)
                x0 = x0 - x2;
            else
                x0 = x0 + x2;
            c.eax = at<uint32_t>(ps, 0x54);
            Copy(c, 4, 0);
            x4 = x4 * x6;
            c.edx = Units(x4);
            c.eax += c.edx;
            const bool positive = x0 > x3;
            Load(c, 0, at<float>(ps, 0x458));
            at<uint32_t>(ps, 0x54) = c.eax;
            if (positive)
                x0 = x0 - x2;
            else
                x0 = x0 + x2;
            Load(c, 2, g(kMinus180));
            Wrap180(x0, x2, x5, x1);
            at<float>(ps, 0x9C) = x0;
        }
    }

    // the sticky aim (through the port's override), then the lean
    c.eax = old_cmd;
    c.esi = cmd;
    c.ecx = ps;
    FrameCall(c, F, 0x002E6230, kStickyAim, {cmd, old_cmd});
    c.eax = at<uint32_t>(ps, 0x24);
    if (c.eax != 3 && c.eax != 2) {
        c.ecx = trace;
        c.eax = c.esi;
        FrameCall(c, F, 0x002E624B, kUpdateLean, {trace});
    }
    leave();
}

}  // namespace decomp

// the player state in eax; the command, the old command and the trace function on the stack
DECOMP_FUNC(002E5530) {
    decomp::PM_UpdateViewAngles(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
