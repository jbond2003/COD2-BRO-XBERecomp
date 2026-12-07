// Small script-side functions: the field setters and getters the script's builtins call (a value clamped into a
// structure, an entity's flags through its handle), the waits that count down, a script object's text kept in a
// chain of 0xfc-byte blocks, and the script variable bookkeeping around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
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

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
float RF(uint32_t a) { return kernel::G<float>(a); }
void WF(uint32_t a, float v) { kernel::G<float>(a) = v; }

// movss xmm, m32 (the upper lanes cleared); xorps xmm, xmm; movaps
void LoadSS(X86Context& c, int x, uint32_t va) {
    c.xmm[x].u[0] = R32(va);
    c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0;
}
void Zero(X86Context& c, int x) { c.xmm[x].u[0] = c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0; }

constexpr uint32_t kEntityHandles = 0x0097A968;  // {entity, serial} pairs by handle & 0xfff (0x540 of them)

// the entity of a handle (eax) with the registers the game's inline lookup leaves (ecx the handle's serial when its
// slot is in range, edx the slot's serial), or 0 for a stale handle
uint32_t EntityOfHandle(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    c.eax = R32(c.eax * 8 + kEntityHandles);
    return c.eax;
}

// a tail call (the game's jmp): the callee runs on the caller's return address, as the game's does
void Tail(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

}  // namespace

// ScrWait_TickTime (ecx the wait; one argument, popped): the time left (+0x14) less the frame time (0x8ddaa0); at or
// below 0 the wait is done (+0x0c set) and 2 is returned, else 0
void ScrWait_TickTime(X86Context& c) {
    LoadSS(c, 0, c.ecx + 0x14);
    c.xmm[0].f[0] = c.xmm[0].f[0] - RF(0x008DDAA0);
    Zero(c, 1);
    const float v = c.xmm[0].f[0];
    WF(c.ecx + 0x14, v);
    if (v != v || 0.0f < v) {
        c.eax = 0;
    } else {
        kernel::G<uint8_t>(c.ecx + 0x0C) = 1;
        c.eax = 2;
    }
    c.esp += 8;
}

// ScrWait_TickFrames (ecx the wait; one argument, popped): one frame less to wait (+0x14); at 0 or below the wait is
// done (+0x0c set) and 2 is returned, else 0
void ScrWait_TickFrames(X86Context& c) {
    c.eax = R32(c.ecx + 0x14) - 1;
    W32(c.ecx + 0x14, c.eax);
    if (int32_t(c.eax) > 0) {
        c.eax = 0;
    } else {
        kernel::G<uint8_t>(c.ecx + 0x0C) = 1;
        c.eax = 2;
    }
    c.esp += 8;
}

// ScrWait_Construct (eax the wait, ecx its owner; six arguments, popped): its vtable (0x8317f8), owner (+0x10), the
// first argument (+0x14), four values (+0x18..+0x24) and a byte (+0x2c); +0x28 gets a bit for each of the four that
// is 0
void ScrWait_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    auto arg = [&](uint32_t i) { return R32(esp0 + 4 + i * 4); };
    c.edx = arg(0);
    W32(esp0 - 4, c.ebx);
    const uint32_t w = c.eax;
    W32(w + 4, 0);
    W32(w + 8, 0);
    W32(w + 0x10, c.ecx);
    W32(w + 0x14, c.edx);
    kernel::G<uint8_t>(w + 0x0C) = 0;
    W32(w, 0x008317F8);
    c.edx = w + 0x18;
    W32(w + 0x18, 0);
    W32(w + 0x1C, 0);
    W32(w + 0x20, 0);
    W32(w + 0x24, 0);
    const uint8_t flag = kernel::G<uint8_t>(esp0 + 0x18);
    kernel::G<uint8_t>(w + 0x2C) = flag;
    W32(w + 0x28, 0);
    W32(w + 0x18, arg(1));
    W32(w + 0x1C, arg(2));
    W32(w + 0x20, arg(3));
    c.ecx = arg(4);
    W32(w + 0x24, c.ecx);
    if (R32(w + 0x18) == 0) W32(w + 0x28, R32(w + 0x28) | 1);
    if (R32(w + 0x1C) == 0) W32(w + 0x28, R32(w + 0x28) | 2);
    if (R32(w + 0x20) == 0) W32(w + 0x28, R32(w + 0x28) | 4);
    if (R32(w + 0x24) == 0) W32(w + 0x28, R32(w + 0x28) | 8);
    c.esp = esp0 + 4 + 0x18;
}

// ScrField_SetScaleSquared (object, -, the value's address): the value, raised to 0 and then to 0x83100c when below
// them, in +0x18 and its square in +0x1c
void ScrField_SetScaleSquared(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C);
    Zero(c, 0);
    if (!(0.0f > RF(c.eax))) LoadSS(c, 0, c.eax);
    LoadSS(c, 1, 0x0083100C);
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) c.xmm[0] = c.xmm[1];
    c.eax = R32(esp0 + 4);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    WF(c.eax + 0x18, c.xmm[0].f[0]);
    WF(c.eax + 0x1C, c.xmm[1].f[0]);
}

// ScrField_SetFraction (object, offset, the value's address): the value clamped to 0..0x83eb20 (1) at object+offset
void ScrField_SetFraction(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32(esp0 + 0x0C);
    LoadSS(c, 0, c.edx);
    LoadSS(c, 1, 0x0083EB20);
    c.eax = R32(esp0 + 4);
    c.ecx = R32(esp0 + 8);
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        c.xmm[0] = c.xmm[1];
    } else {
        Zero(c, 1);
        if (0.0f > c.xmm[0].f[0]) c.xmm[0] = c.xmm[1];
    }
    WF(c.eax + c.ecx, c.xmm[0].f[0]);
}

// ScrField_GetEntityNumber (object, -, out): the entity number (+0x224) of the entity the object's +0x3c points at,
// when the object is in use (+0) and has one
void ScrField_GetEntityNumber(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(esp0 + 4);
    c.eax = R32(c.ecx + 0x3C);
    if (R32(c.ecx) == 0 || c.eax == 0) return;
    c.eax = R32(c.eax);
    if (c.eax == 0) return;
    c.eax = R32(c.eax + 0x224);
    c.ecx = R32(esp0 + 0x0C);
    W32(c.ecx, c.eax);
}

// ScrField_SetMilliseconds (object, offset, the seconds' address): the integer seconds times 0x83eb9c (1000) plus
// 0x83eb24 (0.5), truncated, at object+offset
void ScrField_SetMilliseconds(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C);
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * RF(0x0083EB9C);
    c.xmm[0].f[0] = c.xmm[0].f[0] + RF(0x0083EB24);
    c.edx = R32(esp0 + 8);
    c.eax = R32(esp0 + 4);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.eax + c.edx, c.ecx);
}

// Scr_EntitySetFlag400 (handle): the entity's flags (+0x2a4) get 0x400, when the handle is live
void Scr_EntitySetFlag400(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32(c.esp + 4));
    if (ent != 0) W32(ent + 0x2A4, R32(ent + 0x2A4) | 0x400);
}

// Scr_EntityHasPhysics (handle): 1 when the handle is live and its entity has a physics body (+0x244), else 0
void Scr_EntityHasPhysics(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32(c.esp + 4));
    if (ent != 0) {
        c.ecx = R32(ent + 0x244);
        if (c.ecx != 0) {
            c.eax = 1;
            return;
        }
    }
    c.eax = 0;
}

// Scr_EntityIsActive (handle): for a live handle's entity, with an actor (+0x240) whether its +0x2d0 is set,
// without one whether its +0x350 is above 0
void Scr_EntityIsActive(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32(c.esp + 4));
    if (ent != 0) {
        c.ecx = R32(ent + 0x240);
        if (c.ecx != 0) {
            c.eax = R32(c.ecx + 0x2D0);
            if (c.eax != 0) {
                c.eax = 1;
                return;
            }
        } else {
            c.ecx = R32(ent + 0x350);
            if (int32_t(c.ecx) > 0) {
                c.eax = 1;
                return;
            }
        }
    }
    c.eax = 0;
}

// ScrField_Compare (a, b, c): 0x2b9a30 (stdcall, a and c; eax 1 when a's or b's first word is 0, else 0)
void ScrField_Compare(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32(esp0 + 4);
    const uint32_t first = R32(c.edx);
    c.eax = 0;
    c.ecx = R32(esp0 + 8);
    W32(esp0 - 4, c.esi);
    const uint32_t esi0 = c.esi;
    if (first == 0 || R32(c.ecx) == 0) c.eax = 1;
    c.esi = R32(esp0 + 0x0C);
    c.esp = esp0 - 4;
    Raw(0x002B9A30, {c.edx, c.esi}, 0x002FAF36);
    c.esi = esi0;
    c.esp = esp0;
}

// ScrField_SetTextFromEntity (object, -, the script string): an object with a model (+0x22c) whose +0x38 has a text
// (+0x48) sets the string from it (0x11dd20, ecx the string)
void ScrField_SetTextFromEntity(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(R32(esp0 + 4) + 0x22C);
    if (c.eax == 0) return;
    c.eax = R32(c.eax + 0x38);
    if (c.eax == 0) return;
    c.ecx = R32(c.eax + 0x48);
    const uint32_t text = c.ecx;
    c.ecx = R32(esp0 + 0x0C);
    Raw(0x0011DD20, {text}, 0x002FB012);
}

// ScrField_GetIndexOrDefault (out): 0x2f6160's value, or 0x8dda38's when it gives -1
void ScrField_GetIndexOrDefault(X86Context& c) {
    Raw(0x002F6160, {}, 0x002FB605);
    c.ecx = c.eax;
    c.eax = R32(c.esp + 4);
    if (c.ecx == 0xFFFFFFFFu) c.ecx = R32(0x008DDA38);
    W32(c.eax, c.ecx);
}

// ScrString_FromConfigName (out string, name): the out string (0x11eb50, ecx the string) made from the entry 0x2984f0
// finds by name in the table at 0x95f5d8: its +0x08 text, or +0x0c when that is empty, or none. Returns the string
void ScrString_FromConfigName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.eax = R32(esp0 + 8);
    const uint32_t name = c.eax;
    c.eax = R32(0x0095F5D8);
    c.esi = 0;
    Raw(0x002984F0, {name}, 0x002FD752);
    if (c.eax != 0) {
        c.esi = R32(c.eax + 8);
        if (c.esi == 0) c.esi = R32(c.eax + 0x0C);
    }
    const uint32_t text = c.esi;
    c.esi = R32(esp0 + 4);
    c.ecx = c.esi;
    Raw(0x0011EB50, {text}, 0x002FD76C);
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}

// Scr_GetCvarValue (name): the cvar's +0x20 (0x299710 finds it), or 0 when there is none
void Scr_GetCvarValue(X86Context& c) {
    Raw(0x00299710, {R32(c.esp + 4)}, 0x002FDA9A);
    if (c.eax != 0) c.eax = R32(c.eax + 0x20);
}

// ScrObject_GetId (esi the out triple, edi the object): the triple cleared and its third word the object's id
// (+0x14), which a first call gets from the id pool at 0x8dd208 (0x147e0), the object recorded in that id's slot
void ScrObject_GetId(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ecx);
    c.esp = esp0 - 4;
    c.eax = 0;
    W32(c.esi, 0);
    W32(c.esi + 4, 0);
    W32(c.esi + 8, 0);
    if (R32(c.edi + 0x14) == 0) {
        const uint32_t ebx0 = c.ebx;
        W32(esp0 - 8, c.ebx);
        c.esp = esp0 - 8;
        c.ebx = esp0 - 4;
        c.eax = 0x008DD208;
        Raw(0x000147E0, {}, 0x002FDF5F);
        c.ecx = R32(c.eax);
        c.eax = c.ecx & 0xFF;
        c.ebx = ebx0;
        c.esp = esp0 - 4;
        if (int32_t(c.eax) < 0x100) W32(c.eax * 8 + 0x008DD228, c.edi);
        W32(c.edi + 0x14, c.ecx);
    }
    c.eax = R32(c.edi + 0x14);
    W32(c.esi + 8, c.eax);
    c.eax = c.esi;
    c.ecx = R32(esp0 - 4);
    c.esp = esp0;
}

// ScrVar_Free (eax the owner, ecx the variable): the variable unlinked, its owner's count (+0x10 for a variable
// with bit 11 of +0x10 set, +0 otherwise) one less, 0x2fc540 run, and the variable freed into the pool at 0x95f488;
// the owner forgets it as its +0x854
void ScrVar_Free(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t edi0 = c.edi;
    W32(esp0 - 4, c.edi);
    c.esp = esp0 - 4;
    c.edi = c.ecx;
    if (c.edi != 0) {
        if (R32(c.eax + 0x854) == c.edi) W32(c.eax + 0x854, 0);
        c.ecx = R32(c.edi + 0x10);
        c.edx = R32(c.edi);
        c.ecx >>= 11;
        const bool bit = (c.ecx & 1) != 0;
        c.ecx = R32(c.edi + 4);
        W32(c.edx + 4, c.ecx);
        c.ecx = R32(c.edi);
        c.edx = R32(c.edi + 4);
        W32(c.edx, c.ecx);
        if (bit) {
            W32(c.eax + 0x10, R32(c.eax + 0x10) - 1);
            Raw(0x002FC540, {}, 0x002FDFCB);
            c.ecx = R32(0x0095F488);
            Raw(0x00044910, {c.edi}, 0x002FDFD7);
        } else {
            W32(c.eax, R32(c.eax) - 1);
            Raw(0x002FC540, {}, 0x002FDFE0);
            c.ecx = R32(0x0095F488);
            Raw(0x00044910, {c.edi}, 0x002FDFEC);
        }
    }
    c.edi = edi0;
    c.esp = esp0;
}

// ScrText_Read (eax the source {first block, length}, ecx the destination): the text copied out of its chain of
// blocks (0xfc bytes each, the next block's address at +0xfc) a dword at a time; counts a read (0x98ad18)
void ScrText_Read(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t slot = esp0 - 4;
    const uint32_t ebx0 = c.ebx, edi0 = c.edi;
    W32(slot, c.ecx);
    c.edx = R32(c.eax);
    W32(esp0 - 8, c.ebx);
    c.ebx = c.ecx;
    c.ecx = R32(0x0098AD18);
    W32(esp0 - 12, c.edi);
    c.edi = R32(c.eax + 4);
    c.ecx++;
    W32(slot, c.edx);
    W32(0x0098AD18, c.ecx);
    if (c.edi != 0) {
        const uint32_t ebp0 = c.ebp, esi0 = c.esi;
        W32(esp0 - 16, c.ebp);
        W32(esp0 - 20, c.esi);
        for (;;) {
            c.esi = int32_t(c.edi) < 0xFC ? c.edi : 0xFC;
            c.ecx = c.ebx;
            if (int32_t(c.esi) > 0) {
                c.eax = ((c.esi - 1) >> 2) + 1;
                c.edx -= c.ebx;
                do {
                    c.ebp = R32(c.edx + c.ecx);
                    W32(c.ecx, c.ebp);
                    c.ecx += 4;
                } while (--c.eax != 0);
                c.edx = R32(slot);
            }
            c.edi -= c.esi;
            c.ebx += c.esi;
            if (c.edi == 0) break;
            c.edx = R32(c.edx + 0xFC);
            W32(slot, c.edx);
        }
        c.esi = esi0, c.ebp = ebp0;
    }
    c.edi = edi0, c.ebx = ebx0;
    c.ecx = R32(slot);
    c.esp = esp0;
}

// ScrText_Write (eax the source, ecx its end; the destination {first block, length} as the argument, popped): the
// bytes from eax to ecx copied into the destination's chain of 0xfc-byte blocks, a dword at a time, blocks taken
// from the pool at 0x95f490 (0x44850, 0x100 bytes) as needed and the ones left over freed (0x44910); the length set
void ScrText_Write(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t s = esp0 - 0x18;  // esp after its locals and pushes
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    W32(s + 0x0C, c.ebx);
    W32(s + 0x08, c.ebp);
    W32(s + 0x04, c.esi);
    c.esi = R32(esp0 + 4);
    W32(s, c.edi);
    c.esp = s;
    c.edi = c.eax;
    c.eax = R32(c.esi);
    c.ebx = c.ecx - c.edi;
    c.ebp = 0;
    W32(s + 0x14, c.ebx);
    auto block = [&](uint32_t ret) {
        c.ecx = R32(0x0095F490);
        Raw(0x00044850, {0x100, 0}, ret);
        if (c.eax != 0) {
            W32(c.eax + 0xFC, 0);
        } else {
            c.eax = 0;
        }
    };
    if (c.eax == 0) {
        block(0x002F669E);
        W32(c.esi, c.eax);
    }
    c.esi = R32(c.esi);
    W32(s + 0x10, c.edi);
    if (c.ebx != 0) {
        do {
            c.edi = int32_t(c.ebx) < 0xFC ? c.ebx : 0xFC;
            c.ecx = c.esi;
            if (int32_t(c.edi) > 0) {
                c.edx = R32(s + 0x10);
                c.eax = ((c.edi - 1) >> 2) + 1;
                c.edx -= c.esi;
                do {
                    c.ebp = R32(c.edx + c.ecx);
                    W32(c.ecx, c.ebp);
                    c.ecx += 4;
                } while (--c.eax != 0);
                c.ebp = 0;
            }
            c.ecx = R32(s + 0x10);
            c.ebx -= c.edi;
            c.ecx += c.edi;
            W32(s + 0x10, c.ecx);
            if (c.ebx != 0 && R32(c.esi + 0xFC) == 0) {
                block(0x002F6718);
                W32(c.esi + 0xFC, c.eax);
            }
            c.eax = c.esi;
            c.esi = R32(c.esi + 0xFC);
        } while (c.ebx != 0);
        if (c.eax != 0) W32(c.eax + 0xFC, 0);
    }
    if (c.esi != 0) {
        do {
            c.ecx = R32(0x0095F490);
            c.eax = c.esi;
            c.esi = R32(c.esi + 0xFC);
            Raw(0x00044910, {c.eax}, 0x002F6764);
        } while (c.esi != 0);
        c.eax = R32(s + 0x14);
        c.ecx = R32(esp0 + 4);
        W32(c.ecx + 4, c.eax);
    } else {
        c.edx = R32(s + 0x14);
        c.eax = R32(esp0 + 4);
        W32(c.eax + 4, c.edx);
    }
    c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0 + 8;
}

// Scr_EntitySetActorTime (handle, seconds): a live handle's entity with an actor (+0x240) has 0x24afe0 run on it
// (edi the actor, eax the seconds times 0x83eb9c (1000), truncated)
void Scr_EntitySetActorTime(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ent = EntityOfHandle(c, R32(esp0 + 4));
    if (ent == 0) return;
    const uint32_t edi0 = c.edi;
    W32(esp0 - 4, c.edi);
    c.edi = R32(ent + 0x240);
    if (c.edi != 0) {
        LoadSS(c, 0, esp0 + 8);
        c.xmm[0].f[0] = c.xmm[0].f[0] * RF(0x0083EB9C);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.esp = esp0 - 4;
        Raw(0x0024AFE0, {}, 0x002F8F9D);
        c.esp = esp0;
    }
    c.edi = edi0;
}

// Scr_EntitySetFlag2000000 (handle): the entity's flags (+0x2a4) get 0x2000000, when the handle is live
void Scr_EntitySetFlag2000000(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32(c.esp + 4));
    if (ent != 0) W32(ent + 0x2A4, R32(ent + 0x2A4) | 0x2000000);
}

// Scr_EntityModelCall (handle, value): a live handle's entity with a model (+0x22c) goes on to 0x14610 (eax the
// value, edx the model; the game's tail call)
void Scr_EntityModelCall(X86Context& c) {
    const uint32_t ent = EntityOfHandle(c, R32(c.esp + 4));
    if (ent == 0) return;
    c.edx = R32(ent + 0x22C);
    if (c.edx == 0) return;
    c.eax = R32(c.esp + 8);
    Tail(0x00014610);
}

// Scr_EntityAddNotify (handle, name): a live handle's entity gets a notify of that name (a 0x20-byte node from the
// pool at 0x95f494, made by 0x2ffa60) at the end of the current thread's (0x8dda2c) list (+0x20, count +0x18),
// unless 0x2fc3c0 finds it there already; the thread is first brought up to date (0x42460) when its +0x14 is the
// frame's (0x95f49c +0x898)
void Scr_EntityAddNotify(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx;
    W32(esp0 - 4, c.ebx);
    c.ebx = R32(esp0 + 4);
    c.eax = c.ebx & 0xFFF;
    auto out = [&]() {
        c.ebx = ebx0;
    };
    if (int32_t(c.eax) >= 0x540) return out();
    c.edx = R32(c.eax * 8 + kEntityHandles + 4);
    c.ecx = c.ebx >> 12;
    if (c.ecx != c.edx) return out();
    c.eax = R32(c.eax * 8 + kEntityHandles);
    if (c.eax == 0) return out();
    c.edx = R32(0x0095F49C);
    c.ecx = R32(c.edx + 0x898);
    const uint32_t edi0 = c.edi, esi0 = c.esi;
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32(0x008DDA2C);
    c.eax = R32(c.edi + 0x14);
    if (c.eax == c.ecx) Raw(0x00042460, {}, 0x00300801);
    W32(esp0 - 12, c.esi);
    c.esp = esp0 - 12;
    c.esi = R32(esp0 + 8);
    c.edx = c.edi;
    Raw(0x002FC3C0, {}, 0x0030080D);
    if ((c.eax & 0xFF) == 0) {
        c.ecx = R32(0x0095F494);
        Raw(0x00044850, {0x20, 0}, 0x00300820);
        if (c.eax != 0) {
            const uint32_t node = c.eax;
            c.eax = 3;
            c.edx = c.esi;
            Raw(0x002FFA60, {node, c.ebx}, 0x00300832);
        } else {
            c.eax = 0;
        }
        c.eax += 4;
        c.ecx = c.edi + 0x20;
        W32(c.eax, c.ecx);
        c.ecx = R32(c.edi + 0x24);
        W32(c.eax + 4, c.ecx);
        W32(c.ecx, c.eax);
        W32(c.edi + 0x24, c.eax);
        W32(c.edi + 0x18, R32(c.edi + 0x18) + 1);
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0;
    out();
}

// Scr_EntityDropToTeam (handle): a live handle's entity of team 0x97a784 or 0x97a788 (+0x260) is unlinked
// (+0x10 |= 2, +0x134 cleared) and linked again (SV_LinkEntity, 0x2d7fe0); one of team 0x97a78c is left alone; any
// other team is an error message (0x2a93d0 with 0x831e60 in place of the handle; the game's tail call)
void Scr_EntityDropToTeam(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(esp0 + 4);
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return;
    c.edx = R32(c.eax * 8 + kEntityHandles + 4);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return;
    const uint32_t edi0 = c.edi;
    W32(esp0 - 4, c.edi);
    c.edi = R32(c.eax * 8 + kEntityHandles);
    if (c.edi != 0) {
        c.ecx = R32(0x0097A784);
        c.eax = R32(c.edi + 0x260);
        const bool a = c.eax == c.ecx;
        c.ecx = R32(0x0097A78C);
        if (a || c.eax == R32(0x0097A788)) {
            if (c.eax != c.ecx) {
                c.eax = R32(c.edi + 0x10) | 2;
                W32(c.edi + 0x134, 0);
                W32(c.edi + 0x10, c.eax);
                c.esp = esp0 - 4;
                Raw(0x002D7FE0, {}, 0x003026B8);
                c.esp = esp0;
            }
        } else if (c.eax != c.ecx) {
            c.edi = edi0;
            W32(esp0 + 4, 0x00831E60);
            Tail(0x002A93D0);
            return;
        }
    }
    c.edi = edi0;
}

// the two mover set ups (eax the entity; arguments a0..a3): 0x301240 with the entity's fields for this kind of
// move (ebx a0, esi and eax two of the entity's vectors), then the entity linked again (SV_LinkEntity)
void MoverSetup(X86Context& c, std::initializer_list<uint32_t> offs, uint32_t esi_off, uint32_t eax_off,
                uint32_t ret1, uint32_t ret2) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.ebx);
    W32(esp0 - 8, c.esi);
    c.ebx = R32(esp0 + 4);
    W32(esp0 - 12, c.edi);
    c.esp = esp0 - 12;
    c.edi = c.eax;
    const uint32_t* o = offs.begin();  // the six fields, last pushed first
    const uint32_t a1 = R32(esp0 + 8), a2 = R32(esp0 + 0x0C), a3 = R32(esp0 + 0x10);
    c.ecx = a2;
    c.edx = a1;
    c.esi = c.edi + esi_off;
    c.eax = c.edi + eax_off;
    Raw(0x00301240, {a1, a2, a3, c.edi + o[0], c.edi + o[1], c.edi + o[2], c.edi + o[3], c.edi + o[4], c.edi + o[5]},
        ret1);
    Raw(0x002D7FE0, {}, ret2);
    c.edi = edi0, c.esi = esi0, c.ebx = ebx0;
    c.esp = esp0;
}

// Mover_SetupRotate (eax the entity; a0..a3)
void Mover_SetupRotate(X86Context& c) {
    MoverSetup(c, {0x300, 0x2F4, 0x388, 0x310, 0x390, 0x3A0}, 0x150, 0x38, 0x003027F0, 0x003027F8);
}

// Mover_SetupMove (eax the entity; a0..a3)
void Mover_SetupMove(X86Context& c) {
    MoverSetup(c, {0x2FC, 0x384, 0x38C, 0x2C0, 0x2D0, 0x2E0}, 0x140, 0x14, 0x003028C0, 0x003028C8);
}

// Scr_EntitySetOrigin (entity, -, the position's address): the position as the entity's trajectory base (+0x20)
// and current origin (+0x140), its delta (+0x2c) and trajectory type (+0x14..) cleared; its physics body (+0x244)
// gets +0x5a cleared, and a linked entity (+0xd0) is linked again (SV_LinkEntity)
void Scr_EntitySetOrigin(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C);
    LoadSS(c, 0, c.eax);
    LoadSS(c, 1, c.eax + 4);
    LoadSS(c, 2, c.eax + 8);
    Zero(c, 3);
    c.ecx = 0;
    const uint32_t edi0 = c.edi;
    W32(esp0 - 4, c.edi);
    c.edi = R32(esp0 + 4);
    const uint32_t e = c.edi;
    W32(e + 0x20, c.xmm[0].u[0]);
    W32(e + 0x24, c.xmm[1].u[0]);
    W32(e + 0x28, c.xmm[2].u[0]);
    W32(e + 0x14, 0);
    W32(e + 0x18, 0);
    W32(e + 0x1C, 0);
    W32(e + 0x34, 0);
    W32(e + 0x30, 0);
    W32(e + 0x2C, 0);
    W32(e + 0x140, c.xmm[0].u[0]);
    W32(e + 0x144, c.xmm[1].u[0]);
    W32(e + 0x148, c.xmm[2].u[0]);
    c.eax = R32(e + 0x244);
    if (c.eax != 0) kernel::G<uint8_t>(c.eax + 0x5A) = 0;
    if (R32(e + 0xD0) != 0) {
        c.esp = esp0 - 4;
        Raw(0x002D7FE0, {}, 0x00302A75);
        c.esp = esp0;
    }
    c.edi = edi0;
}

// Scr_EntityPrintModel (handle): for a live handle's entity, a message (0x2a93d0, format 0x8320b8) with its model
// name (+0x25c's text, or none); an entity with flag 0x1000 (+0x2a4) has 0x2c5ef0 run instead (esi 0x95f4f4)
void Scr_EntityPrintModel(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ent = EntityOfHandle(c, R32(esp0 + 4));
    if (ent == 0) return;
    c.ecx = R32(ent + 0x2A4);
    if ((c.ecx & 0x1000) != 0) {
        const uint32_t esi0 = c.esi;
        W32(esp0 - 4, c.esi);
        c.esp = esp0 - 4;
        c.esi = R32(0x0095F4F4);
        Raw(0x002C5EF0, {}, 0x002FF18F);
        c.esi = esi0;
        c.esp = esp0;
        return;
    }
    c.eax = R32(ent + 0x25C);
    if (c.eax != 0) {
        c.eax += 6;
        Raw(0x002A93D0, {0x008320B8, c.eax}, 0x002FF16E);
    } else {
        c.eax = 0;
        Raw(0x002A93D0, {0x008320B8, c.eax}, 0x002FF17F);
    }
}

// Scr_SetCvar (name, value): the value copied into a 1 KB frame buffer with '"' turned into '\'' (the copy is not
// used further), then the cvar made (Cvar_Get, flags 0x1000) and set (Cvar_Set2, forced)
void Scr_SetCvar(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t s = esp0 - 0x408;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 0x404, c.esi);
    W32(s, c.edi);
    c.esp = s;
    c.edi = R32(esp0 + 8);
    c.esi = c.edi;
    c.eax = s + 8;
    c.edx = 0;
    c.esi -= c.eax;
    do {
        c.ecx = s + 8 + c.edx;
        const uint8_t ch = kernel::G<uint8_t>(c.esi + c.ecx);
        c.eax = (c.eax & 0xFFFFFF00u) | ch;
        if (ch == 0) break;
        kernel::G<uint8_t>(c.ecx) = ch;
        if (ch == 0x22) kernel::G<uint8_t>(c.ecx) = 0x27;
        c.edx++;
    } while (int32_t(c.edx) < 0x400);
    c.esi = R32(esp0 + 4);
    Raw(0x0029C2D0, {c.esi, c.edi, 0x1000}, 0x002FF9A0);
    c.esp = s - 12;
    Raw(0x0029C030, {c.esi, c.edi, 1}, 0x002FF9A9);
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// the level's name map (0x95f4e0 +0x350): the node 0x14e40 finds for the key (the argument's address in ecx, the
// result's slot in eax), made by 0x14ed0 when there is none. Returns the node
uint32_t NameMapNode(X86Context& c, uint32_t s, uint32_t esp0, uint32_t ret1, uint32_t ret2, bool* made = nullptr) {
    c.esi = R32(0x0095F4E0) + 0x350;
    c.ecx = esp0 + 4;
    c.eax = s + 4;
    Raw(0x00014E40, {}, ret1);
    c.eax = R32(s + 4);
    if (c.eax != R32(c.esi + 8)) return c.eax;
    c.eax = R32(esp0 + 4);
    c.ecx = s + 4;
    c.edx = s + 0x0C;
    W32(s + 4, c.eax);
    W32(s + 8, 0);
    Raw(0x00014ED0, {c.edx, c.ecx}, ret2);
    if (made) *made = true;
    c.eax = R32(c.eax);
    return c.eax;
}

// NameMap_Get (key): the value (+0x0c) of the key's node in the level's name map, made when there is none
void NameMap_Get(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x14, esi0 = c.esi;
    W32(s, c.esi);
    c.esp = s;
    const uint32_t node = NameMapNode(c, s, esp0, 0x003000AD, 0x003000D5);
    c.eax = R32(node + 0x0C);
    c.esi = esi0;
    c.esp = esp0;
}

// NameMap_Set (key, value): the value set in the key's node of the level's name map, made when there is none
void NameMap_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x14, esi0 = c.esi;
    W32(s, c.esi);
    c.esp = s;
    bool made = false;
    const uint32_t node = NameMapNode(c, s, esp0, 0x003000FD, 0x00300125, &made);
    if (made) {
        c.ecx = R32(esp0 + 8);
        W32(node + 0x0C, c.ecx);
    } else {
        c.edx = R32(esp0 + 8);
        W32(node + 0x0C, c.edx);
    }
    c.esi = esi0;
    c.esp = esp0;
}

// Scr_ClearObjective (index's address, name's address): the objective slot (0x7c bytes at 0x94ccb8) cleared; a
// name (the string's text, +6) that is not empty is looked up (0x2c39a0, ebx 0x40) and the result kept in +0x38
void Scr_ClearObjective(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 4);
    Zero(c, 0);
    c.ecx = R32(esp0 + 8);
    const uint32_t esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = R32(c.eax) * 0x7C;
    c.eax = 0;
    for (uint32_t o : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x2Cu, 0x30u, 0x34u, 0x38u})
        W32(c.esi + 0x0094CCB8 + o, 0);
    c.ecx = R32(c.ecx);
    c.ecx = c.ecx != 0 ? c.ecx + 6 : 0;
    if (kernel::G<uint8_t>(c.ecx) != 0) {
        const uint32_t ebx0 = c.ebx;
        W32(esp0 - 8, c.ebx);
        c.esp = esp0 - 8;
        c.ebx = 0x40;
        Raw(0x002C39A0, {c.ecx, 0x293, 1, 0x00832888}, 0x00300620);
        c.ebx = ebx0;
        c.esp = esp0 - 4;
    }
    W32(c.esi + 0x0094CCF0, c.eax);
    c.esi = esi0;
    c.esp = esp0;
}

// ScrNotify_ClearList (list; popped): each node of the list (+0x24, its head +0x28, count +0x20) unlinked; a node
// whose handle (+0x0c) is still a live entity goes on to that entity's free list (its +0x230 block, made from the
// pool at 0x95f570 by 0x2980f0 when it has none), any other has its object (+0x10) released (vtable +0, 1) and is
// freed into the pool at 0x95f56c
void ScrNotify_ClearList(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 0x14, c.ebx);
    W32(esp0 - 0x18, c.ebp);
    c.ebp = R32(esp0 + 4);
    W32(esp0 - 0x1C, c.esi);
    c.esp = esp0 - 0x1C;
    c.esi = R32(c.ebp + 0x24);
    W32(esp0 - 0x10, c.esi);
    c.ebx = c.esi != 0 ? R32(c.esi) : 0;
    c.eax = c.ebp + 0x28;
    if (c.esi != c.eax && c.ebx != 0) {
        const uint32_t s = esp0 - 0x20;
        W32(s, c.edi);
        c.esp = s;
        bool first = true;
        do {
            if (!first) c.esi = R32(s + 0x10);
            first = false;
            c.eax = c.ebx;
            if (c.ebx != 0) {
                W32(s + 0x10, c.ebx);
                c.ebx = R32(c.ebx);
            }
            c.ecx = R32(c.esi);
            c.edx = R32(c.esi + 4);
            W32(c.ecx + 4, c.edx);
            c.ecx = R32(c.esi);
            W32(s + 0x1C, c.eax);
            c.eax = R32(c.esi + 4);
            W32(c.eax, c.ecx);
            W32(c.ebp + 0x20, R32(c.ebp + 0x20) - 1);
            c.ecx = R32(c.esi + 0x0C);
            c.eax = c.ecx & 0xFFF;
            bool live = false;
            if (int32_t(c.eax) < 0x540) {
                c.edx = R32(c.eax * 8 + kEntityHandles + 4);
                c.ecx >>= 12;
                if (c.ecx == c.edx) {
                    c.edi = R32(c.eax * 8 + kEntityHandles);
                    live = c.edi != 0;
                }
            }
            if (live) {
                c.eax = R32(c.edi + 0x230);
                if (c.eax == 0) {
                    c.ecx = R32(0x0095F570);
                    Raw(0x00044850, {0x2C, 0}, 0x002FE08A);
                    if (c.eax != 0) {
                        c.ecx = c.edi;
                        Raw(0x002980F0, {}, 0x002FE095);
                    } else {
                        c.eax = 0;
                    }
                    W32(c.edi + 0x230, c.eax);
                }
                c.eax = R32(c.edi + 0x230) + 0x0C;
                c.edx = c.eax + 8;
                W32(c.esi, c.edx);
                c.ecx = R32(c.eax + 0x0C);
                W32(c.esi + 4, c.ecx);
                W32(c.ecx, c.esi);
                c.ecx = R32(c.eax) + 1;
                W32(c.eax + 0x0C, c.esi);
                W32(c.eax, c.ecx);
            } else {
                c.ecx = R32(c.esi + 0x10);
                if (c.ecx != 0) {
                    c.eax = R32(c.ecx);
                    Raw(R32(c.eax), {1}, 0x002FE0CC);
                }
                c.ecx = R32(0x0095F56C);
                W32(c.esi + 0x10, 0);
                Raw(0x00044910, {c.esi}, 0x002FE0DF);
            }
        } while (c.ebx != 0);
    }
    c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    c.esp = esp0 + 8;
}

}  // namespace decomp

DECOMP_FUNC(002F6400) {
    decomp::ScrWait_TickTime(ctx);
}
DECOMP_FUNC(002F5620) {
    decomp::ScrWait_TickFrames(ctx);
}
DECOMP_FUNC(002F6350) {
    decomp::ScrWait_Construct(ctx);
}
DECOMP_FUNC(002F4CA0) {
    decomp::ScrField_SetScaleSquared(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F4E60) {
    decomp::ScrField_SetFraction(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5B10) {
    decomp::ScrField_GetEntityNumber(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5C10) {
    decomp::ScrField_SetMilliseconds(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FA730) {
    decomp::Scr_EntitySetFlag400(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAD70) {
    decomp::Scr_EntityHasPhysics(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAE30) {
    decomp::Scr_EntityIsActive(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAF10) {
    decomp::ScrField_Compare(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FAFF0) {
    decomp::ScrField_SetTextFromEntity(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB600) {
    decomp::ScrField_GetIndexOrDefault(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD740) {
    decomp::ScrString_FromConfigName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDA90) {
    decomp::Scr_GetCvarValue(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDF40) {
    decomp::ScrObject_GetId(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDF90) {
    decomp::ScrVar_Free(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F6600) {
    decomp::ScrText_Read(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F6670) {
    decomp::ScrText_Write(ctx);
}
DECOMP_FUNC(002F8F50) {
    decomp::Scr_EntitySetActorTime(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9510) {
    decomp::Scr_EntitySetFlag2000000(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9550) {
    decomp::Scr_EntityModelCall(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003007B0) {
    decomp::Scr_EntityAddNotify(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302640) {
    decomp::Scr_EntityDropToTeam(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003027A0) {
    decomp::Mover_SetupRotate(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302870) {
    decomp::Mover_SetupMove(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302A00) {
    decomp::Scr_EntitySetOrigin(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF120) {
    decomp::Scr_EntityPrintModel(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF950) {
    decomp::Scr_SetCvar(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00300090) {
    decomp::NameMap_Get(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003000E0) {
    decomp::NameMap_Set(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003005A0) {
    decomp::Scr_ClearObjective(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FDFF0) {
    decomp::ScrNotify_ClearList(ctx);
}
