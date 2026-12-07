// Script-side helpers written register for register: field getters that hand a team's, a class's or a state's name
// to a script string, a free name slot filled with a name's hash, the script entity pool's allocation, a signed
// name hash, an anim tree lookup by name, the scripted entities' handle tests (an entity's script object, its
// sentient, its vehicle), the notify waits' checks and their list walks, and a script string's field index.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
#include "decomp/decomp.h"

namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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

// a tail call (the game's jmp): the callee runs on the caller's return address
void Tail(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
uint16_t R16(uint32_t a) { return kernel::G<uint16_t>(a); }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, serial} pairs by handle & 0xfff (0x540 of them)
constexpr uint32_t kScrStringSet = 0x0011D600;   // a script string set from a text holder (ecx the string; popped)
constexpr uint32_t kScrStringSetText = 0x0011DD20;  // a script string set from a text (ecx the string; popped)
constexpr uint32_t kPoolAlloc = 0x00044850;      // a block from a pool (ecx the pool; size, flags; popped)
constexpr uint32_t kPoolFree = 0x00044910;       // a block given back to its pool (ecx the pool; popped)

// the entity of a handle (ecx) with the registers the game's inline lookup leaves (eax the slot, ecx the handle's
// serial when the slot is in range, edx the slot's serial), or 0 for a stale handle
uint32_t EntityOfHandle(X86Context& c) {
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    c.eax = R32(c.eax * 8 + kEntityHandles);
    return c.eax;
}

// ScrField_GetTeam (entity, _, string): the team's (+4, 1 to 4) name string (0x984cd0 on) set into the script string
void ScrField_GetTeam(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(R32(esp0 + 4) + 4);
    c.eax--;
    if (c.eax > 3) return;
    // the game's jump table (0x2f4d30) picks the case
    switch (R32(0x002F4D30 + c.eax * 4)) {
    case 0x002F4CF4: c.ecx = R32(esp0 + 0x0C); Raw(kScrStringSet, {0x00984CD0}, 0x002F4D02); break;
    case 0x002F4D03: c.ecx = R32(esp0 + 0x0C); Raw(kScrStringSet, {0x00984CD4}, 0x002F4D11); break;
    case 0x002F4D12: c.ecx = R32(esp0 + 0x0C); Raw(kScrStringSet, {0x00984CD8}, 0x002F4D20); break;
    default: c.ecx = R32(esp0 + 0x0C); Raw(kScrStringSet, {0x00984CDC}, 0x002F4D2F); break;
    }
}

// ScrField_GetClassName (entity, _, string): the entity class's (+0x28) name (0x8d3948 table) as the string
void ScrField_GetClassName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 4);
    c.ecx = R32(c.eax + 0x28);
    c.edx = R32(c.ecx * 4 + 0x008D3948);
    c.ecx = R32(esp0 + 0x0C);
    Raw(kScrStringSetText, {c.edx}, 0x002F4D68);
}

// ScrField_GetStateName (entity, _, string): a state (+0x2c0) from 1 to 22 by its name (0x8d4d08, 16-byte entries),
// another nonzero one as 0x831f70; none leaves the string alone
void ScrField_GetStateName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(R32(esp0 + 4) + 0x2C0);
    if (c.eax == 0) return;
    if (int32_t(c.eax) > 0 && int32_t(c.eax) < 0x17) {
        c.ecx = R32(esp0 + 0x0C);
        c.eax <<= 4;
        c.eax = R32(c.eax + 0x008D4D08);
        Raw(kScrStringSetText, {c.eax}, 0x002F4DB8);
        return;
    }
    c.ecx = R32(esp0 + 0x0C);
    c.eax = 0x00831F70;
    Raw(kScrStringSetText, {c.eax}, 0x002F4DC8);
}

// NameSlot_Add (name, value): the first free slot of 0x927170 (52 of {hash, value}) given the name's lower-case
// rotate-left-5 xor hash and the value; none free ends in the debug break (0x42460, a tail jump)
void NameSlot_Add(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esi = 0x00927170;
    c.eax = 0;
    while (R32(c.esi) != 0) {
        c.eax++;
        c.esi += 8;
        if (int32_t(c.eax) >= 0x34) {
            c.esi = esi0;
            Tail(0x00042460);
            return;
        }
    }
    c.edx = R32(esp0 + 4);
    c.ecx = 0;
    if (c.edx != 0) {
        c.eax = SetLow(c.eax, R8(c.edx));
        if (c.eax & 0xFF) {
            W32(esp0 - 8, c.edi);
            const uint32_t edi0 = c.edi;
            do {
                uint8_t al = uint8_t(c.eax);
                if (int8_t(al) >= 0x41 && int8_t(al) <= 0x5A) al = uint8_t(al + 0x20);
                c.eax = SetLow(c.eax, al);
                c.edi = c.ecx;
                c.edi >>= 27;
                c.ecx <<= 5;
                c.edi |= c.ecx;
                c.eax = uint32_t(int32_t(int8_t(al)));
                c.edi ^= c.eax;
                c.eax = SetLow(c.eax, R8(c.edx + 1));
                c.edx++;
                c.ecx = c.edi;
            } while (c.eax & 0xFF);
            c.edi = edi0;
        }
    }
    W32(c.esi, c.ecx);
    c.ecx = R32(esp0 + 8);
    W32(c.esi + 4, c.ecx);
    c.esi = esi0;
}

// ScrEnt_Alloc (size): a block from the script entities' pool (0x947700)
void ScrEnt_Alloc(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 4);
    c.ecx = R32(0x00947700);
    Raw(kPoolAlloc, {c.eax, 0}, 0x002F5432);
}

// String_HashNoCaseSigned (text): rotate-left-5 xor hash with the characters taken signed, upper case folded by the
// C library's isupper/tolower
void String_HashNoCaseSigned(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    c.esi = R32(esp0 + 4);
    c.eax = SetLow(c.eax, R8(c.esi));
    W32(esp0 - 8, c.edi);
    c.edi = 0;
    c.esp = esp0 - 8;
    if (c.eax & 0xFF) {
        do {
            c.eax = uint32_t(int32_t(int8_t(R8(c.esi))));
            Raw(0x001EEF49, {c.eax}, 0x002F5489);
            if (c.eax != 0) {
                c.ecx = uint32_t(int32_t(int8_t(R8(c.esi))));
                Raw(0x001EED48, {c.ecx}, 0x002F5499);
            } else {
                c.eax = SetLow(c.eax, R8(c.esi));
            }
            c.edx = c.edi >> 27;
            c.edi <<= 5;
            c.edx |= c.edi;
            c.eax = uint32_t(int32_t(int8_t(uint8_t(c.eax))));
            c.edx ^= c.eax;
            c.eax = SetLow(c.eax, R8(c.esi + 1));
            c.esi++;
            c.edi = c.edx;
        } while (c.eax & 0xFF);
    }
    c.eax = c.edi;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// G_FindAnimTree (name, out1, out2, out3): the name's index (0x292fe0) looked up in the anim trees (0x2ae080 with the
// tree list 0x95f564) into three words, copied out, or all three cleared when not found
void G_FindAnimTree(X86Context& c) {
    const uint32_t esp0 = c.esp, r = esp0 - 0x0C;
    c.edx = R32(esp0 + 4);
    W32(esp0 - 0x10, c.ebx);
    c.esp = esp0 - 0x10;
    Raw(0x00292FE0, {}, 0x002F5A6D);
    c.edx = R32(0x0095F564);
    c.ebx = r;
    Raw(0x002AE080, {c.eax}, 0x002F5A7D);
    c.eax = R32(r);
    c.ebx = R32(esp0 - 0x10);
    if (c.eax == 0) {
        c.eax = R32(esp0 + 8);
        c.ecx = R32(esp0 + 0x0C);
        c.edx = R32(esp0 + 0x10);
        W32(c.eax, 0);
        W32(c.ecx, 0);
        W32(c.edx, 0);
    } else {
        c.ecx = R32(esp0 + 8);
        c.edx = R32(esp0 + 0x0C);
        W32(c.ecx, c.eax);
        c.eax = R32(r + 4);
        c.ecx = R32(esp0 + 0x10);
        W32(c.edx, c.eax);
        c.edx = R32(r + 8);
        W32(c.ecx, c.edx);
    }
    c.esp = esp0;
}

// ScrField_SetTarget (entity, _, value holder): the entity's target (+0x184) set from the holder: a null holder
// clears it; the "none" value (0x97a764) only when the entity is free to take it (+0x19c set, +0x198 clear, +0x1a0 not
// negative), any other only when it is not
void ScrField_SetTarget(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 4);
    c.ecx = R32(c.eax + 0x19C);
    c.edx = 0;
    if (c.ecx != 0) {
        c.ecx = R32(c.eax + 0x198);
        if (c.ecx == 0) {
            c.ecx = R32(c.eax + 0x1A0);
            if (int32_t(c.ecx) >= 0) c.edx = 1;
        }
    }
    c.ecx = R32(esp0 + 0x0C);
    if (c.ecx == 0) {
        W32(c.eax + 0x184, c.ecx);
        return;
    }
    c.ecx = R32(c.ecx);
    if (c.ecx == R32(0x0097A764)) {
        if (c.edx != 0) W32(c.eax + 0x184, c.ecx);
        return;
    }
    if (c.edx == 0) W32(c.eax + 0x184, c.ecx);
}

// Objective_ClearSlot (index holder): a non-negative objective's state word (0x94cc88, 0x7c each) cleared
void Objective_ClearSlot(X86Context& c) {
    c.eax = R32(R32(c.esp + 4));
    if (int32_t(c.eax) < 0) return;
    c.eax *= 0x7C;
    W32(c.eax + 0x0094CC88, 0);
}

// Scr_IsActorAlive (handle): 1 when the handle's entity has an actor (+0x22c) without the dead flag (+0x9c bit 0)
void Scr_IsActorAlive(X86Context& c) {
    c.ecx = R32(c.esp + 4);
    if (EntityOfHandle(c) == 0) {
        c.eax = 0;
        return;
    }
    c.eax = R32(c.eax + 0x22C);
    if (c.eax != 0 && !(R8(c.eax + 0x9C) & 1)) c.eax = 1;
    else c.eax = 0;
}

// Scr_EntityByHandleTail (handle, ...): the handle's entity passed on in eax to 0x2b7900 (a tail jump)
void Scr_EntityByHandleTail(X86Context& c) {
    c.ecx = R32(c.esp + 4);
    if (EntityOfHandle(c) == 0) return;
    Tail(0x002B7900);
}

// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt(X86Context& c, uint32_t off, uint32_t ret1, uint32_t ret2, uint32_t ret3) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    c.esi = R32(esp0 + 0x0C);
    W32(esp0 - 8, c.edi);
    c.edi = R32(esp0 + 4);
    c.esp = esp0 - 8;
    c.ecx = c.edi + off;
    Raw(kScrStringSet, {c.esi}, ret1);
    c.eax = R32(c.esi);
    if (c.eax != 0) {
        c.edx = c.eax + 6;
        Raw(0x00292FE0, {}, ret2);
    } else {
        c.edx = 0;
        Raw(0x00292FE0, {}, ret3);
    }
    W32(c.edi + off + 4, c.eax);
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// ScrField_SetHealth (entity, _, value holder): a value of 0 or less warned about (0x2a93d0 with the entity's number
// +0x224 and its name +0x264); the health and max health (+0x350, +0x354) set when the health is above 0 or the max
// is 0
void ScrField_SetHealth(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    c.eax = R32(esp0 + 0x0C);
    W32(esp0 - 4, c.esi);
    c.esi = R32(esp0 + 4);
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32(c.eax);
    if (int32_t(c.edi) <= 0) {
        c.eax = R32(c.esi + 0x264);
        if (c.eax == 0 || c.eax + 6 == 0) {
            c.eax = 0x00832314;
        } else {
            c.eax = R32(c.esi + 0x264);
            c.eax = c.eax != 0 ? c.eax + 6 : 0;
        }
        c.ecx = R32(c.esi + 0x224);
        Raw(0x002A93D0, {0x008322C8, c.edi, c.ecx, c.eax}, 0x002FB20A);
    }
    c.eax = R32(c.esi + 0x350);
    bool set = int32_t(c.eax) > 0;
    if (!set) {
        c.eax = R32(c.esi + 0x354);
        set = c.eax == 0;
    }
    if (set) {
        W32(c.esi + 0x354, c.edi);
        W32(c.esi + 0x350, c.edi);
    }
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// Scr_NotifyLevel (name): the level object's (0x8ddaa2c: list +0x28, set +0x2c) notify of the name (0x2f6670)
void Scr_NotifyLevel(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(0x008DDA2C);
    c.ecx = c.eax + 0x2C;
    const uint32_t set = c.ecx;
    c.ecx = R32(c.eax + 0x28);
    c.eax = R32(esp0 + 4);
    Raw(0x002F6670, {set}, 0x002FBEB5);
}

// Scr_EntityNotify (handle, name, arg): the handle's entity's script object (+0x230) notified (0x29acb0); the name
// is copied over the handle's argument slot and passed by address. al 0 when there is no object
void Scr_EntityNotify(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(esp0 + 4);
    c.eax = c.ecx;
    if (EntityOfHandle(c) != 0) {
        c.eax = R32(c.eax + 0x230);
        if (c.eax != 0) {
            c.ecx = R32(esp0 + 8);
            c.edx = R32(esp0 + 0x0C);
            W32(esp0 + 4, c.ecx);
            const uint32_t arg = c.edx;
            c.ecx = esp0 + 4;
            c.edx = c.eax;
            Raw(0x0029ACB0, {c.ecx, arg}, 0x002FBF0E);
            return;
        }
    }
    c.eax = SetLow(c.eax, 0);
}

// Scr_VehicleCall (handle, a, b): the handle's entity's vehicle (+0x234) passed (edx) to 0x2b6e50 with a and b; al 0
// when there is none
void Scr_VehicleCall(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(esp0 + 4);
    c.eax = c.ecx;
    if (EntityOfHandle(c) != 0) {
        c.eax = R32(c.eax + 0x234);
        if (c.eax != 0) {
            c.ecx = R32(esp0 + 0x0C);
            c.edx = R32(esp0 + 8);
            const uint32_t a = c.edx;
            c.edx = c.eax;
            Raw(0x002B6E50, {a, c.ecx}, 0x002FDB66);
            return;
        }
    }
    c.eax = SetLow(c.eax, 0);
}

// ScrWaitAny_Check (ecx the wait, the notify; ret 4): a wait on up to four names (+0x18 on) of the entity (+0x14):
// each not yet seen (bit in +0x28) that the notify (+0x10 bit 7) matches (0x13df0) is either the end (no "all" flag
// +0x2c: done) or marked; all four seen is done too. Done: +0x0c set, the wait's result (+0x10) returned; a gone
// entity: +0x0c set, 3
void ScrWaitAny_Check(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ecx);
    W32(esp0 - 8, c.ebp);
    c.ebp = c.ecx;
    c.ecx = R32(c.ebp + 0x14);
    c.eax = c.ecx;
    if (EntityOfHandle(c) == 0) {
        W8(c.ebp + 0x0C, 1);
        c.eax = 3;
        c.ebp = R32(esp0 - 8);
        c.ecx = R32(esp0 - 4);
        c.esp = esp0 + 8;
        return;
    }
    const uint32_t s = esp0 - 0x14;
    c.ecx = R32(esp0 + 4);
    c.edx = R32(c.ecx + 0x10);
    W32(esp0 - 0x0C, c.ebx);
    c.edx >>= 7;
    W32(esp0 - 0x10, c.esi);
    W32(s, c.edi);
    c.esp = s;
    bool done = false;
    if (c.edx & 1) {
        c.eax = R32(c.eax + 0x230);
        W32(s + 0x10, c.eax);
        if (c.eax != 0) {
            c.ecx = 0;
            W32(s + 0x18, c.ecx);
            c.ebx = c.ebp + 0x18;
            for (;;) {
                if (R32(c.ebx) != 0) {
                    c.edi = R32(c.ebp + 0x28);
                    c.esi = 1u << (c.ecx & 31);
                    if (!(c.esi & c.edi)) {
                        c.edx = c.eax;
                        Raw(0x00013DF0, {c.ebx}, 0x002FC0BB);
                        if (c.eax & 0xFF) {
                            c.eax = SetLow(c.eax, R8(c.ebp + 0x2C));
                            if (!(c.eax & 0xFF)) {
                                done = true;
                                break;
                            }
                            c.edi |= c.esi;
                            W32(c.ebp + 0x28, c.edi);
                            W32(c.ebx, 0);
                        }
                    }
                }
                c.ecx = R32(s + 0x18);
                c.ecx++;
                c.ebx += 4;
                W32(s + 0x18, c.ecx);
                if (int32_t(c.ecx) >= 4) break;
                c.eax = R32(s + 0x10);
            }
            if (!done) {
                c.eax = R32(c.ebp + 0x28);
                c.eax &= 0x0F;
                done = (c.eax & 0xFF) == 0x0F;
            }
        }
    }
    c.edi = R32(s);
    c.esi = R32(s + 4);
    c.ebx = R32(s + 8);
    if (done) {
        c.eax = R32(c.ebp + 0x10);
        W8(c.ebp + 0x0C, 1);
    } else {
        c.eax = 0;
    }
    c.ebp = R32(esp0 - 8);
    c.ecx = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// ScrWaitOne_Check (ecx the wait, the notify; ret 4): a wait on one name (+0x18) of the entity (+0x14): the notify
// (+0x10 bit 7) matching it (0x13df0, the name copied over the argument) ends the wait (+0x0c set, its result +0x10);
// a gone entity: +0x0c set, 3
void ScrWaitOne_Check(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(c.esi + 0x14);
    c.eax = c.ecx;
    if (EntityOfHandle(c) == 0) {
        W8(c.esi + 0x0C, 1);
        c.eax = 3;
        c.esi = esi0;
        c.esp = esp0 + 8;
        return;
    }
    c.ecx = R32(esp0 + 4);
    c.edx = R32(c.ecx + 0x10);
    c.edx >>= 7;
    if (c.edx & 1) {
        c.eax = R32(c.eax + 0x230);
        if (c.eax != 0) {
            c.ecx = R32(c.esi + 0x18);
            c.edx = esp0 + 4;
            const uint32_t arg = c.edx;
            c.edx = c.eax;
            W32(esp0 + 4, c.ecx);
            c.esp = esp0 - 4;
            Raw(0x00013DF0, {arg}, 0x002FC216);
            c.esp = esp0;
            if (c.eax & 0xFF) {
                c.eax = R32(c.esi + 0x10);
                W8(c.esi + 0x0C, 1);
                c.esi = esi0;
                c.esp = esp0 + 8;
                return;
            }
        }
    }
    c.eax = 0;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrWait_Destruct (esi the wait): vtable 0x831800; a wait still listed (+0x1c) is unlinked from its entity's
// script object's list (count +0x1c) when the entity is still there, and its node given back to the pool 0x95f498;
// then the base vtable 0x8317e4
void ScrWait_Destruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32(c.esi + 0x1C);
    W32(c.esi, 0x00831800);
    if (c.edx != 0) {
        c.ecx = R32(c.esi + 0x14);
        c.eax = c.ecx & 0xFFF;
        if (int32_t(c.eax) < 0x540) {
            const uint32_t edi0 = c.edi;
            W32(esp0 - 4, c.edi);
            c.edi = R32(c.eax * 8 + kEntityHandles + 4);
            c.ecx >>= 12;
            if (c.ecx == c.edi) {
                c.eax = R32(c.eax * 8 + kEntityHandles);
                if (c.eax != 0) {
                    c.eax = R32(c.eax + 0x230);
                    if (c.eax != 0) {
                        c.ecx = R32(c.edx);
                        c.edi = R32(c.edx + 4);
                        W32(c.ecx + 4, c.edi);
                        c.ecx = R32(c.edx + 4);
                        c.edx = R32(c.edx);
                        W32(c.ecx, c.edx);
                        W32(c.eax + 0x1C, R32(c.eax + 0x1C) - 1);
                    }
                }
            }
            c.edi = edi0;
        }
        c.eax = R32(c.esi + 0x1C);
        c.ecx = R32(0x0095F498);
        Raw(kPoolFree, {c.eax}, 0x002FC294);
    }
    W32(c.esi, 0x008317E4);
}

// ScrObject_HasWait (edx the script object, esi the wait's owner): a listed wait (+0x1c list, head +0x20) of kind 3
// (+0x0c) for the owner (+0x14). Returns al
void ScrObject_HasWait(X86Context& c) {
    c.eax = R32(c.edx + 0x1C);
    c.ecx = c.eax != 0 ? R32(c.eax) : 0;
    c.edx += 0x20;
    if (c.eax != c.edx && c.ecx != 0) {
        c.edx = 3;
        do {
            if (R32(c.eax + 0x0C) == c.edx && R32(c.eax + 0x14) == c.esi) {
                c.eax = SetLow(c.eax, 1);
                return;
            }
            c.eax = c.ecx;
            c.ecx = R32(c.ecx);
        } while (c.ecx != 0);
    }
    c.eax = SetLow(c.eax, 0);
}

// ScrObject_RunWaits (esi the script object): with its entity (+0x08) there and not frozen (+0x10 bit 6), each
// listed wait (+0x1c, head +0x20) checked through its virtual (+4): 2 or 3 mark the object's flags (+0x10: 3 sets 8
// and 0x40; both set 4 and clear 0x10); a finished wait (+0x0c) is unlinked (count +0x18) and deleted. A gone or
// frozen entity sets 0x40 and 8, and 4 unless bit 0 is set
void ScrObject_RunWaits(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(c.esi + 8);
    c.eax = c.ecx;
    c.esp = esp0 - 8;
    bool gone = EntityOfHandle(c) == 0;
    if (!gone) {
        c.eax = R32(c.esi + 0x10);
        c.eax >>= 6;
        gone = c.eax & 1;
    }
    if (gone) {
        c.edx = R32(c.esi + 0x10);
        c.edx |= 0x40;
        c.ecx = c.edx;
        c.ecx |= 8;
        c.eax = SetLow(c.eax, uint8_t(c.ecx));
        W32(c.esi + 0x10, c.edx);
        W32(c.esi + 0x10, c.ecx);
        if (!(c.eax & 1)) {
            c.eax = c.ecx;
            c.eax |= 4;
            W32(c.esi + 0x10, c.eax);
        }
        c.esp = esp0;
        return;
    }
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp;
    W32(esp0 - 0x0C, c.ebx);
    W32(esp0 - 0x10, c.ebp);
    c.ebp = R32(c.esi + 0x1C);
    c.ebx = c.ebp != 0 ? R32(c.ebp) : 0;
    c.ecx = c.esi + 0x20;
    if (c.ebp != c.ecx && c.ebx != 0) {
        const uint32_t edi0 = c.edi;
        W32(esp0 - 0x14, c.edi);
        c.esp = esp0 - 0x14;
        do {
            c.eax = c.ebp;
            c.ecx = c.ebx;
            if (c.ebx != 0) {
                c.ebp = c.ebx;
                c.ebx = R32(c.ebx);
            }
            c.edx = R32(c.eax - 4);
            c.edi = c.eax - 4;
            W32(esp0 - 4, c.ecx);
            c.ecx = c.edi;
            Raw(R32(c.edx + 4), {c.esi}, 0x002FC4BF);
            c.eax -= 2;
            bool both = c.eax == 0;
            if (!both) {
                c.eax--;
                if (c.eax == 0) {
                    c.ecx = R32(c.esi + 0x10);
                    c.ecx |= 8;
                    c.eax = c.ecx;
                    c.eax |= 0x40;
                    W32(c.esi + 0x10, c.ecx);
                    W32(c.esi + 0x10, c.eax);
                    both = true;
                }
            }
            if (both) {
                c.ecx = R32(c.esi + 0x10);
                c.ecx |= 4;
                c.eax = c.ecx;
                c.eax &= 0xFFFFFFEFu;
                W32(c.esi + 0x10, c.ecx);
                W32(c.esi + 0x10, c.eax);
            }
            c.eax = SetLow(c.eax, R8(c.edi + 0x0C));
            if (c.eax & 0xFF) {
                c.eax = R32(c.edi + 4);
                c.ecx = R32(c.edi + 8);
                W32(c.eax + 4, c.ecx);
                c.edx = R32(c.edi + 8);
                c.eax = R32(c.edi + 4);
                W32(c.edx, c.eax);
                W32(c.esi + 0x18, R32(c.esi + 0x18) - 1);
                c.edx = R32(c.edi);
                c.ecx = c.edi;
                Raw(R32(c.edx), {1}, 0x002FC50C);
            }
        } while (c.ebx != 0);
        c.edi = edi0;
    }
    c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0;
}

// ScrString_GetFieldIndex (string, _, out): a string id's (+0x48: block in the top 7 bits, entry in the low 9) entry
// in the string table (0x95f4f4 blocks +8, entries +0x10, 128 bytes each); the id written out when it has one, else 0
void ScrString_GetFieldIndex(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    c.edx = R32(esp0 + 4);
    const uint16_t ax = R16(c.edx + 0x48);
    c.eax = (c.eax & 0xFFFF0000u) | ax;
    W32(esp0 - 4, c.esi);
    bool ok = false;
    if (ax != 0 && ax != 0xFFFF) {
        c.esi = R32(0x0095F4F4);
        c.ecx = uint16_t(ax >> 9);
        c.ecx--;
        c.ecx &= 0xFFFF;
        c.ecx = R32(c.esi + c.ecx * 4 + 8);
        if (c.ecx != 0) {
            c.esi = R32(c.ecx + 0x10);
            c.eax &= 0x1FF;
            c.eax <<= 7;
            c.eax += c.esi;
            W32(esp0 + 4, c.eax);
            ok = c.eax != 0;
        }
    }
    if (ok) {
        c.edx = R16(c.edx + 0x48);
        c.eax = R32(esp0 + 0x0C);
        W32(c.eax, c.edx);
    } else {
        c.ecx = R32(esp0 + 0x0C);
        W32(c.ecx, 0);
    }
    c.esi = esi0;
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F4CE0) {
    decomp::ScrField_GetTeam(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4D50) {
    decomp::ScrField_GetClassName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4D90) {
    decomp::ScrField_GetStateName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4F90) {
    decomp::NameSlot_Add(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5420) {
    decomp::ScrEnt_Alloc(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5470) {
    decomp::String_HashNoCaseSigned(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5A60) {
    decomp::G_FindAnimTree(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5BB0) {
    decomp::ScrField_SetTarget(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5E40) {
    decomp::Objective_ClearSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F94C0) {
    decomp::Scr_IsActorAlive(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FABF0) {
    decomp::Scr_EntityByHandleTail(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB0E0) {
    decomp::ScrField_SetNameAt(ctx, 0x264, 0x002FB0F6, 0x002FB104, 0x002FB114);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB120) {
    decomp::ScrField_SetNameAt(ctx, 0x274, 0x002FB136, 0x002FB144, 0x002FB154);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB1C0) {
    decomp::ScrField_SetHealth(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FBEA0) {
    decomp::Scr_NotifyLevel(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FBEC0) {
    decomp::Scr_EntityNotify(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDB20) {
    decomp::Scr_VehicleCall(ctx);
    decomp::ReturnCdecl(ctx);
}
// the wait in ecx
DECOMP_FUNC(002FC030) {
    decomp::ScrWaitAny_Check(ctx);
}
DECOMP_FUNC(002FC1B0) {
    decomp::ScrWaitOne_Check(ctx);
}
// the wait in esi
DECOMP_FUNC(002FC230) {
    decomp::ScrWait_Destruct(ctx);
    decomp::ReturnCdecl(ctx);
}
// the object in edx, the owner in esi
DECOMP_FUNC(002FC3C0) {
    decomp::ScrObject_HasWait(ctx);
    decomp::ReturnCdecl(ctx);
}
// the object in esi
DECOMP_FUNC(002FC440) {
    decomp::ScrObject_RunWaits(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD3C0) {
    decomp::ScrString_GetFieldIndex(ctx);
    decomp::ReturnCdecl(ctx);
}
