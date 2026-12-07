// Small game-side helpers: a node list purged of its finished nodes, an entity's physics body let go, the player's
// view state copied out, a value taken out of an entity list, the corpse queue resized to its cvar, an object
// registered and cleared, a box query that keeps the items of one list that overlap a box.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx (and the SSE registers) as the game leaves
// them, and calls are made at the game's stack depth.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike). `ret` is the return address pushed:
// the game's own where the port's code reads it (calls return through the host stack either way)
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret = 0xFFFFFFF0u) {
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

}  // namespace

// NodeList_Purge (ebx the list: a count +0, the first node +4, the end node +8): each node (next +0, previous +4) with
// its done flag (+0x10) is unlinked and counted off; the others are updated by 0x203280 (eax the node). The walk
// stops at the node before the last
void NodeList_Purge(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 0x10;
    c.edi = R32(c.ebx + 4);
    c.esi = c.edi != 0 ? R32(c.edi) : 0;
    c.eax = c.ebx + 8;
    if (c.edi != c.eax && c.esi != 0) {
        do {
            c.eax = c.edi;
            c.ecx = c.esi;
            if (c.esi != 0) {
                c.edi = c.esi;
                c.esi = R32(c.esi);
            }
            W32(esp0 - 4, c.ecx);
            c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(c.eax + 0x10);
            if ((c.ecx & 0xFF) != 0) {
                c.ecx = R32(c.eax);
                c.edx = R32(c.eax + 4);
                W32(c.ecx + 4, c.edx);
                c.ecx = R32(c.eax + 4);
                c.edx = R32(c.eax);
                W32(c.ecx, c.edx);
                W32(c.ebx, R32(c.ebx) - 1);
            } else {
                Raw(0x00203280, {});
            }
        } while (c.esi != 0);
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// Entity_ReleasePhysics (eax the entity): a body in the physics world (+0x244) is let go by 0x22fb30 (esi its +0x238)
// when it has one; otherwise a vehicle (+0x248) whose type is 1 has its body (+0x300) let go by 0x225520 (esi the
// body) and cleared; anything else goes through 0x225ae0
void Entity_ReleasePhysics(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 8;
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x244);
    if (c.eax != 0) {
        c.esi = R32(c.edi + 0x238);
        if (c.esi != 0) Raw(0x0022FB30, {});
    } else {
        c.eax = R32(c.edi + 0x248);
        bool other = c.eax == 0;
        if (!other) {
            c.ecx = uint32_t(int32_t(kernel::G<int16_t>(c.eax + 0x178)));
            c.edx = R32(c.ecx * 4 + 0x00950A28);
            other = kernel::G<uint16_t>(c.edx + 0x20) != 1;
        }
        if (other) {
            Raw(0x00225AE0, {});
        } else {
            c.eax = R32(c.eax + 0x300);
            if (c.eax != 0) {
                c.esi = c.eax;
                Raw(0x00225520, {});
                c.eax = R32(c.edi + 0x248);
                W32(c.eax + 0x300, 0);
            }
        }
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// Player_CopyViewState (ecx the entity): its view origin and angles (+0x140, +0x150) copied into its client (+0x248,
// at +0xd0 and +0xf0), then the client's first 0x2e words copied to 0x9883b0 and its 0x2c words from +0xc0 to 0x988470
void Player_CopyViewState(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32(c.ecx + 0x248);
    c.edx = R32(c.ecx + 0x140);
    W32(c.eax + 0xD0, c.edx);
    c.edx = R32(c.ecx + 0x144);
    W32(c.eax + 0xD4, c.edx);
    c.edx = R32(c.ecx + 0x148);
    W32(c.eax + 0xD8, c.edx);
    c.edx = R32(c.ecx + 0x150);
    W32(c.eax + 0xF0, c.edx);
    c.edx = R32(c.ecx + 0x154);
    W32(c.eax + 0xF4, c.edx);
    c.ecx = R32(c.ecx + 0x158);
    W32(c.eax + 0xF8, c.ecx);
    for (uint32_t i = 0; i < 0x2E; i++) W32(0x009883B0 + i * 4, R32(c.eax + i * 4));
    for (uint32_t i = 0; i < 0x2C; i++) W32(0x00988470 + i * 4, R32(c.eax + 0xC0 + i * 4));
    c.ecx = 0;  // rep movsd counts down to 0
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// EntityList_Remove (value): the value taken out of the list at 0x987a78 (its count at 0x987a80; the last value moved
// into its place) with 0x97a648 counted down when it is not 0 (the list's count itself left as it is); a value not in
// the list goes through 0x280f0 (esi the list, its address on the stack)
void EntityList_Remove(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.edx = R32(0x00987A80);
    c.eax = 0;
    c.esp = esp0 - 4;
    bool found = false;
    if (int32_t(c.edx) > 0) {
        c.esi = R32(esp0 + 4);
        c.ecx = R32(0x00987A78);
        do {
            if (R32(c.ecx + c.eax * 4) == c.esi) {
                found = true;
                break;
            }
            c.eax++;
        } while (int32_t(c.eax) < int32_t(c.edx));
    }
    if (!found) {
        c.eax = esp0 + 4;
        c.esi = 0x00987A78;
        Raw(0x000280F0, {c.eax});  // (ret 4)
    } else {
        c.esi = c.eax + 1;
        if (int32_t(c.esi) < int32_t(c.edx)) {
            c.edx = R32(c.ecx + c.edx * 4 - 4);
            W32(c.ecx + c.eax * 4, c.edx);
        }
        c.eax = R32(0x0097A648);
        if (c.eax != 0) {
            c.eax--;
            W32(0x0097A648, c.eax);
        }
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}

// G_ResizeCorpseQueue: the corpse count cvar (0x950c5c) clamped to 1..16; when it is smaller than the queue's
// size (0x985418), each slot from it to the old size (0x1c bytes from 0x9881c8) that holds an entity has it freed by
// 0x2be420 (the entity from its handle, 0 for a stale one) and is cleared; the size set
void G_ResizeCorpseQueue(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebx = R32(0x00950C5C);
    if (int32_t(c.ebx) < 1) c.ebx = 1;
    else if (int32_t(c.ebx) > 0x10) c.ebx = 0x10;
    c.eax = R32(0x00985418);
    if (c.ebx != c.eax) {
        c.edi = c.ebx;
        if (int32_t(c.ebx) < int32_t(c.eax)) {
            c.esp = esp0 - 0x10;
            c.esi = c.ebx * 0x1C + 0x009881C8;
            do {
                c.ecx = R32(c.esi);
                if (c.ecx != 0) {
                    c.eax = c.ecx & 0xFFF;
                    c.edx = 0;
                    if (int32_t(c.eax) < 0x540) {
                        c.ebp = R32(c.eax * 8 + 0x0097A96C);
                        c.ecx >>= 12;
                        if (c.ecx == c.ebp) c.edx = R32(c.eax * 8 + 0x0097A968);
                    }
                    // G_FreeEntity, with the game's return address: the port's Bodies Stay log names the caller
                    Raw(0x002BE420, {c.edx, 0}, 0x0024FECB);
                    c.eax = R32(0x00985418);
                    W32(c.esi, 0);
                }
                c.edi++;
                c.esi += 0x1C;
            } while (int32_t(c.edi) < int32_t(c.eax));
        }
        W32(0x00985418, c.ebx);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// RegisteredObject_Construct (edx the object, 0x198 bytes): registered in the list at 0x9719fc (up to 20), given its
// vtable (0x832780) and cleared from +4; the flags at 0x986014..16 set to 1, 0, 0. Returns the object
void RegisteredObject_Construct(X86Context& c) {
    W32(c.edx, 0x00838220);
    c.eax = R32(0x009719F8);
    if (int32_t(c.eax) < 0x14) {
        W32(c.eax * 4 + 0x009719FC, c.edx);
        W32(0x009719F8, R32(0x009719F8) + 1);
    }
    c.eax = 0;
    W32(c.edx, 0x00832780);
    W32(c.edx + 4, c.eax);
    W32(c.edx + 0x194, c.eax);
    kernel::G<uint8_t>(0x00986015) = 0;
    kernel::G<uint8_t>(0x00986016) = 0;
    kernel::G<uint8_t>(0x00986014) = 1;
    for (uint32_t i = 0; i < 0x63; i++) W32(c.edx + 8 + i * 4, 0);
    c.ecx = 0;
    c.eax = c.edx;
    c.esp += 4;
}

// CM_BoxFilterList (esi the output, edi the input: up to 0x200 items at +0x800, their count +0x804; mins, maxs,
// contents mask): the input's items whose contents (+8) match the mask and whose box (centre +0x10, half size +0x20)
// overlaps the box on x, y and z, in order
void CM_BoxFilterList(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t mins = R32(esp0 + 4), maxs = R32(esp0 + 8), mask = R32(esp0 + 0xC);
    c.edx = 0;
    W32(c.esi + 0x804, c.edx);
    const uint32_t count = R32(c.edi + 0x804);
    for (; int32_t(c.edx) < int32_t(count); c.edx++) {
        c.eax = R32(R32(c.edi + 0x800) + c.edx * 4);
        c.ecx = mask;
        if ((R32(c.eax + 8) & c.ecx) == 0) continue;
        X86Xmm& x0 = c.xmm[0];
        X86Xmm& x1 = c.xmm[1];
        X86Xmm& x2 = c.xmm[2];
        X86Xmm& x3 = c.xmm[3];
        for (int i = 0; i < 4; i++) {
            x0.u[i] = R32(c.eax + 0x10 + i * 4);
            x1.u[i] = R32(c.eax + 0x20 + i * 4);
        }
        c.eax = mins;
        for (int i = 0; i < 4; i++) x2.u[i] = R32(c.eax + i * 4);
        c.ecx = maxs;
        for (int i = 0; i < 4; i++) x3.u[i] = R32(c.ecx + i * 4);
        for (int i = 0; i < 4; i++) x2.f[i] = x2.f[i] - x0.f[i];  // mins - centre
        for (int i = 0; i < 4; i++) x0.f[i] = x0.f[i] - x3.f[i];  // centre - maxs
        for (int i = 0; i < 4; i++) x0.f[i] = sse_max(x0.f[i], x2.f[i]);
        for (int i = 0; i < 4; i++) x0.u[i] = sse_cmp(x0.f[i], x1.f[i], 1);
        c.eax = (x0.u[0] >> 31) | (x0.u[1] >> 31) << 1 | (x0.u[2] >> 31) << 2 | (x0.u[3] >> 31) << 3;
        c.eax &= 7;
        if ((c.eax & 0xFF) != 7) continue;
        c.eax = R32(c.esi + 0x804);
        if (int32_t(c.eax) >= 0x200) continue;
        c.ecx = R32(c.esi + 0x800) + c.eax * 4;
        c.eax++;
        W32(c.esi + 0x804, c.eax);
        if (c.ecx != 0) {
            c.eax = R32(R32(c.edi + 0x800) + c.edx * 4);
            W32(c.ecx, c.eax);
        }
    }
    c.esp = esp0 + 4;
}

}  // namespace decomp

// ebx the list
DECOMP_FUNC(002040A0) { decomp::NodeList_Purge(ctx); }
// eax the entity
DECOMP_FUNC(00231670) { decomp::Entity_ReleasePhysics(ctx); }
// ecx the entity
DECOMP_FUNC(0024BEC0) { decomp::Player_CopyViewState(ctx); }
// the value on the stack (cdecl)
DECOMP_FUNC(0024CAB0) { decomp::EntityList_Remove(ctx); }
DECOMP_FUNC(0024FE60) { decomp::G_ResizeCorpseQueue(ctx); }
// edx the object
DECOMP_FUNC(002B1190) { decomp::RegisteredObject_Construct(ctx); }
// esi the output, edi the input; mins, maxs and the mask on the stack (cdecl)
DECOMP_FUNC(002C0EC0) { decomp::CM_BoxFilterList(ctx); }
