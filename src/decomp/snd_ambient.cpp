// The level's ambient sound emitters: S_UpdateAmbientEmitters, each emitter's state machine run once a frame (its
// first delay, the sound alias started as an effect, the trigger it waits for, the random wait between repeats) and
// the running effect's components given the emitter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function is written register for register: its callees take their inputs in registers (the owner entity in
// ecx, the effect list in esi, the id in edi, the range in xmm0 and xmm1), the effect components' update is a call
// through a vtable, and the frame's five locals and the leftover registers reach the callees and the caller as the
// game leaves them, so the code below works on the thread's registers and the guest stack in the game's order.
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kViewEnt = 0x0095F534;     // the view's entity record: its owner entity at +8
constexpr uint32_t kEffectList = 0x0095F5B4;  // the running effects: {count, effect pointers...}
constexpr uint32_t kOne = 0x0083EB20;         // 1.0f, the first delay's step
constexpr uint32_t kHundredth = 0x0083EB94;   // 0.01f, the random wait's bounds are in hundredths of a second

constexpr uint32_t kPlaySoundAlias = 0x002A6990;  // FXCmd_PlaySoundAlias(ecx owner; alias, 0, group, 0) -> id
constexpr uint32_t kFreeEffects = 0x0029B620;     // FX_FreeEffectsById(esi list; id), ret 4
constexpr uint32_t kRandomBetween = 0x00293E10;   // flrand(xmm0 high, xmm1 low) -> xmm0
constexpr uint32_t kFindEffect = 0x00296A80;      // FX_FindEffectById(esi list, edi id) -> eax

constexpr uint32_t kGroups = 99;  // the level's emitter groups, pointers at level +4

// the emitter (0x60 bytes): +0x40 the sound alias, +0x44 the trigger (its key until resolved, then its 12-byte entry
// in level +0x190's table; its +8 nonzero = on), +0x48 bit 0 repeat, +0x4c / +0x4e the shortest and longest wait in
// hundredths, +0x50 the running effect's id, +0x54 the state, +0x58 the time left
enum State : uint32_t { kFirstDelay = 0, kStarted = 1, kRunning = 2, kWaiting = 3, kTriggerOff = 4, kDone = 5 };

// ucomiss a, b; lahf: the flags of the compare in ah (sf 0, zf, pf, the fixed bit 1, cf)
void LahfUcomiss(X86Context& c, float a, float b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    SetHigh8(c.eax, zf << 6 | pf << 2 | 2u | cf);
}

// cvtsi2ss xmm, r32: the low lane only
void CvtSi(X86Context& c, int r, uint32_t v) { c.xmm[r].f[0] = float(int32_t(v)); }

// FXCmd_PlaySoundAlias for the emitter in ebp, from the frame at esp (the group number at +0x10, the owner at +0x14):
// the game's pushes, ecx the owner, eax the alias; the caller pops the four arguments
void PlayAlias(X86Context& c, uint32_t ret, bool set_running) {
    c.ecx = R32(c.esp + 0x10);
    c.eax = R32(c.ebp + 0x40);
    Push(c, 0);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1C);  // +0x14 before the two pushes: the owner
    Push(c, 0);
    Push(c, c.eax);
    if (set_running) W32(c.ebp + 0x54, kRunning);
    CallAt(c, kPlaySoundAlias, ret);
}

}  // namespace

// S_UpdateAmbientEmitters(level, frame time), stdcall. Nothing with a frame time of 0. Else clears level +0x198 and
// +0x19c and, for each of the 99 groups (level +4) with emitters (+0x30 the count, +0x34 the 0x60-byte emitters),
// each emitter not done: finds its running effect by id; then by state
//   0: counts the first delay down by 1.0 a frame; at or below 0 resolves the trigger key into its entry (none found:
//      no trigger), and with the trigger off goes to 4, else starts the alias, keeps the id and goes to 1;
//   1: with the effect running goes to 2, else is done (5);
//   2: running with the trigger off, frees the effect and goes to 4; stopped with the trigger off goes to 4; stopped
//      with it on, repeats (bit 0 of +0x48) after a random wait between +0x4c and +0x4e hundredths (state 3), or at
//      once with a wait of 0, or is done without the repeat bit;
//   3: counts the wait down by the frame time and at or below 0 starts the alias again (state 2);
//   4: with the trigger on, goes to 2.
// A running effect then hands the emitter to each of its components (vtable +0x24).
void S_UpdateAmbientEmitters(X86Context& c) {
    c.xmm[3] = {};
    LoadSS(c, 0, R32(c.esp + 8));
    c.esp -= 0x14;
    LahfUcomiss(c, c.xmm[0].f[0], c.xmm[3].f[0]);
    if (c.xmm[0].f[0] == c.xmm[3].f[0]) {  // test ah, 0x44; jnp: equal and ordered
        c.esp += 0x14;
        return;
    }
    c.eax = R32(c.esp + 0x18);  // level
    c.edx = R32(kViewEnt);
    Push(c, c.ebx);
    c.ecx = 0;
    Push(c, c.ebp);
    W32(c.eax + 0x198, 0);
    W32(c.eax + 0x19C, 0);
    c.edx = R32(c.edx + 8);
    Push(c, c.esi);
    c.esi = R32(kEffectList);
    c.eax += 4;
    Push(c, c.edi);
    // the frame at esp: +0x10 the group number, +0x14 the owner entity, +0x18 the emitter number, +0x1c the group's
    // slot, +0x20 the group; +0x28 the level and +0x2c the frame time (the arguments)
    W32(c.esp + 0x14, c.edx);
    W32(c.esp + 0x10, 0);
    W32(c.esp + 0x1C, c.eax);

    do {
        c.eax = R32(c.eax);  // the group
        W32(c.esp + 0x20, c.eax);
        if (c.eax != 0) {
            c.ecx = R32(c.eax + 0x30);
            c.ebp = 0;
            W32(c.esp + 0x18, 0);
            if (c.ecx != 0) {
                do {
                    // the emitter (number 0 when past the count)
                    if (!(c.ebp < R32(c.eax + 0x30))) c.ebp = 0;
                    c.edx = R32(c.eax + 0x34);
                    c.ebp = c.ebp * 0x60;
                    c.eax = R32(c.ebp + c.edx + 0x54);
                    c.ebp += c.edx;
                    if (c.eax != kDone) {
                        // FX_FindEffectById inline: the running effect with the emitter's id, in ebx (or 0)
                        c.edx = R32(c.esi);
                        c.eax = 0;
                        bool found = false;
                        if (c.edx != 0) {
                            c.edi = R32(c.ebp + 0x50);
                            c.ecx = c.esi + 4;
                            do {
                                c.ebx = R32(c.ecx);
                                if (R32(c.ebx + 0x4C) == c.edi) {
                                    c.ebx = R32(c.esi + c.eax * 4 + 4);
                                    found = true;
                                    break;
                                }
                                c.eax++;
                                c.ecx += 4;
                            } while (c.eax < c.edx);
                        }
                        if (!found) c.ebx = 0;

                        bool next = false;  // straight to the next emitter, past the components' update
                        c.eax = R32(c.ebp + 0x54);
                        switch (c.eax) {
                        case kFirstDelay: {
                            LoadSS(c, 0, R32(c.ebp + 0x58));
                            c.xmm[0].f[0] = c.xmm[0].f[0] - F(kOne);
                            const bool waiting = c.xmm[0].f[0] > c.xmm[3].f[0];  // comiss; jnbe
                            W32(c.ebp + 0x58, c.xmm[0].u[0]);
                            if (waiting) {
                                next = true;
                                break;
                            }
                            // the trigger's key resolved into its entry of level +0x190's table
                            c.edi = R32(c.ebp + 0x44);
                            c.eax = 0;
                            if (c.edi != 0) {
                                c.ecx = R32(c.esp + 0x28);
                                W32(c.ebp + 0x44, c.eax);
                                c.edx = R32(c.ecx + 0x190);
                                if (R32(c.edx) > c.eax) {
                                    for (;;) {
                                        c.ecx = c.eax < R32(c.edx) ? c.eax : 0;
                                        c.esi = R32(c.edx + 4);
                                        c.ecx = c.ecx * 3;
                                        if (R32(c.esi + c.ecx * 4 + 4) == c.edi) {
                                            if (!(c.eax < R32(c.edx))) c.eax = 0;
                                            c.ecx = R32(c.edx + 4);
                                            c.eax = c.eax * 3;
                                            c.edx = c.ecx + c.eax * 4;
                                            W32(c.ebp + 0x44, c.edx);
                                            break;
                                        }
                                        c.ecx = R32(c.esp + 0x28);
                                        c.ecx = R32(c.ecx + 0x190);
                                        c.esi = R32(c.ecx);
                                        c.eax++;
                                        if (!(c.eax < c.esi)) break;
                                    }
                                    c.esi = R32(kEffectList);
                                }
                            }
                            c.eax = R32(c.ebp + 0x44);
                            if (c.eax != 0) {
                                c.ecx = R32(c.eax + 8);
                                if (c.ecx == 0) {  // the trigger is off
                                    W32(c.ebp + 0x54, kTriggerOff);
                                    break;
                                }
                            }
                            PlayAlias(c, 0x002EA65F, false);
                            c.esi = R32(kEffectList);
                            W32(c.ebp + 0x50, c.eax);
                            c.edx = R32(c.esi);
                            c.esp += 0x10;
                            // FX_FindEffectById inline for the new id
                            c.ecx = 0;
                            found = false;
                            if (c.edx != 0) {
                                c.edi = c.esi + 4;
                                do {
                                    c.ebx = R32(c.edi);
                                    if (R32(c.ebx + 0x4C) == c.eax) {
                                        c.ebx = R32(c.esi + c.ecx * 4 + 4);
                                        found = true;
                                        break;
                                    }
                                    c.ecx++;
                                    c.edi += 4;
                                } while (c.ecx < c.edx);
                            }
                            if (!found) c.ebx = 0;
                            W32(c.ebp + 0x54, kStarted);
                            break;
                        }
                        case kStarted:
                            if (c.ebx != 0) {
                                W32(c.ebp + 0x54, kRunning);
                            } else {
                                W32(c.ebp + 0x54, kDone);
                                next = true;
                            }
                            break;
                        case kRunning: {
                            c.eax = R32(c.ebp + 0x44);
                            c.eax = c.eax != 0 ? R32(c.eax + 8) : 1;  // no trigger: on
                            SetLow8(c.eax, c.eax != 0);
                            const bool on = (c.eax & 0xFF) != 0;
                            next = true;
                            if (c.ebx != 0) {
                                if (on) {
                                    next = false;
                                    break;
                                }
                                // running with the trigger off: freed
                                c.edx = R32(c.ebp + 0x50);
                                Push(c, c.edx);
                                CallAt(c, kFreeEffects, 0x002EA72B);
                                c.esi = R32(kEffectList);
                                W32(c.ebp + 0x50, 0);
                                W32(c.ebp + 0x54, kTriggerOff);
                            } else if (!on) {
                                W32(c.ebp + 0x54, kTriggerOff);
                            } else if (!(R8(c.ebp + 0x48) & 1)) {
                                W32(c.ebp + 0x54, kDone);
                            } else {
                                // the random wait before the repeat
                                c.edx = R16(c.ebp + 0x4C);
                                c.eax = R16(c.ebp + 0x4E);
                                LoadSS(c, 2, R32(kHundredth));
                                CvtSi(c, 0, c.eax);
                                CvtSi(c, 1, c.edx);
                                c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
                                c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
                                CallAt(c, kRandomBetween, 0x002EA700);
                                LahfUcomiss(c, c.xmm[0].f[0], c.xmm[3].f[0]);
                                if (!(c.xmm[0].f[0] == c.xmm[3].f[0])) {
                                    W32(c.ebp + 0x54, kWaiting);
                                    W32(c.ebp + 0x58, c.xmm[0].u[0]);
                                } else {
                                    // a wait of 0: started again at once
                                    PlayAlias(c, 0x002EA776, true);
                                    c.esi = R32(kEffectList);
                                    c.esp += 0x10;
                                    c.edi = c.eax;
                                    W32(c.ebp + 0x50, c.eax);
                                    CallAt(c, kFindEffect, 0x002EA789);
                                    c.ebx = c.eax;
                                    next = false;
                                }
                            }
                            break;
                        }
                        case kWaiting: {
                            LoadSS(c, 0, R32(c.ebp + 0x58));
                            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2C);
                            const float zero = c.xmm[3].f[0], left = c.xmm[0].f[0];
                            const bool waiting = zero != zero || left != left || zero < left;  // comiss; jb
                            W32(c.ebp + 0x58, c.xmm[0].u[0]);
                            if (waiting) break;
                            PlayAlias(c, 0x002EA776, true);
                            c.esi = R32(kEffectList);
                            c.esp += 0x10;
                            c.edi = c.eax;
                            W32(c.ebp + 0x50, c.eax);
                            CallAt(c, kFindEffect, 0x002EA789);
                            c.ebx = c.eax;
                            break;
                        }
                        case kTriggerOff:
                            c.eax = R32(c.ebp + 0x44);
                            if (c.eax != 0) {
                                c.ecx = R32(c.eax + 8);
                                if (c.ecx != 0) W32(c.ebp + 0x54, kRunning);
                            }
                            break;
                        default:  // above 4
                            break;
                        }

                        // the running effect's components get the emitter: component->vtable[0x24 / 4](emitter)
                        if (!next && c.ebx != 0) {
                            c.eax = R32(c.ebx);
                            c.edi = 0;
                            if (c.eax != 0) {
                                c.esi = c.ebx + 4;
                                do {
                                    c.ecx = R32(c.esi);
                                    c.edx = R32(c.ecx);
                                    Push(c, c.ebp);
                                    CallAt(c, R32(c.edx + 0x24), 0x002EA7B9);
                                    c.eax = R32(c.ebx);
                                    c.edi++;
                                    c.esi += 4;
                                } while (c.edi < c.eax);
                                c.esi = R32(kEffectList);
                            }
                        }
                    }
                    // the next emitter
                    c.ebp = R32(c.esp + 0x18);
                    c.eax = R32(c.esp + 0x20);
                    c.ecx = R32(c.eax + 0x30);
                    c.xmm[3] = {};
                    c.ebp++;
                    W32(c.esp + 0x18, c.ebp);
                } while (c.ebp < c.ecx);
            }
        }
        // the next group
        c.ecx = R32(c.esp + 0x10) + 1;
        c.eax = R32(c.esp + 0x1C) + 4;
        W32(c.esp + 0x10, c.ecx);
        W32(c.esp + 0x1C, c.eax);
    } while (int32_t(c.ecx) < int32_t(kGroups));
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0x14;
}

}  // namespace decomp

// stdcall (level, frame time): ret 8
DECOMP_FUNC(002EA4F0) {
    decomp::S_UpdateAmbientEmitters(ctx);
    decomp::regs::Ret(ctx, 8);
}
