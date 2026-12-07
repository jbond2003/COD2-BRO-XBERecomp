// The script's entity field accessors: small functions, one per field, that find an entity by its handle (the low 12
// bits index the handle table 0x97a968, {entity, serial} for 0x540 entities, the bits above must match the serial)
// and read or write one field of it, or of its +0x240 or +0x244 part. When the field callback of the accessor's kind
// is set (0x8d20e8 ... 0x8d2160: a debugger's or a recorder's hook) the value goes through it instead, as
// callback(object, field offset, &value). Also the path node strings of the vehicle paths (0x95c228).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, xmm0 and the x87 stack as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kZero = 0x0083EAFC;     // 0.0f
constexpr uint32_t kVecZero = 0x00922EB8;  // vec3_origin's x (0.0f)
constexpr uint32_t kStrInit = 0x0011D5D0;  // the script string made from a text (ecx the string; text, popped)
constexpr uint32_t kStrCopy = 0x0011D5E0;  // the script string made as a copy (ecx the string; source, popped)
constexpr uint32_t kStrSet = 0x0011D600;   // the script string set to another (ecx the string; source, popped)
constexpr uint32_t kStrFree = 0x0011D640;  // the script string released (ecx the string)
constexpr uint32_t kPathNodes = 0x0095C228;  // the vehicle path nodes (pointers)

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32(c.esp, *--p);
    }
    c.esp -= 4;
    W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// the game's jmp to a function in place of its own ret: the function returns to the caller (esp at the return
// address); esp left there for the wrapper's return
void TailJump(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// the entity of a handle: eax the entity (true), or the game's registers where it gave up (false). ecx the handle's
// serial bits and edx the table's serial once the index is in range
bool Lookup(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    c.edx = R32(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return false;
    c.eax = R32(kHandles + c.eax * 8);
    return c.eax != 0;
}

// the same in the form the direct setters use: esi saved below esp (the game's push and pop around its compare),
// ecx kept as the handle and edx its serial bits; handle 0 refused
bool LookupKeep(X86Context& c, uint32_t handle, uint32_t esp) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    W32(esp - 4, c.esi);
    c.edx = handle >> 12;
    if (c.edx != R32(kHandles + 4 + c.eax * 8)) return false;
    c.eax = R32(kHandles + c.eax * 8);
    if (c.eax == 0) return false;
    return c.ecx != 0;
}

// the entity's part at sub (+0x240 or +0x244) in eax when sub is given; false when it has none
bool Part(X86Context& c, uint32_t sub) {
    if (sub == 0) return true;
    c.eax = R32(c.eax + sub);
    return c.eax != 0;
}

}  // namespace

// Ent_GetInt (handle): the field's word, 0 for a handle without an entity (or part)
void Ent_GetInt(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4)) || !Part(c, sub)) {
        c.eax = 0;
        return;
    }
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        c.eax = R32(esp0 + 4);
        return;
    }
    c.eax = R32(c.eax + off);
}

// Ent_GetFloat (handle): the field's float on the x87 stack, 0 for a handle without an entity (or part)
void Ent_GetFloat(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4)) || !Part(c, sub)) {
        x87_push(c, double(g(kZero)));
        return;
    }
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        x87_push(c, double(kernel::G<float>(esp0 + 4)));
        return;
    }
    x87_push(c, double(kernel::G<float>(c.eax + off)));
}

// Ent_SetInt (handle, value): the field's word set. keep: the direct form (LookupKeep), else the plain lookup
void Ent_SetInt(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.ecx = R32(esp0 + 8);
    W32(c.eax + off, c.ecx);
}

// Ent_SetFloat (handle, value): the field's float set (through xmm0, its upper lanes cleared). keep: the direct form
// (LookupKeep), else the plain lookup
void Ent_SetFloat(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.xmm[0].u[0] = R32(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    W32(c.eax + off, c.xmm[0].u[0]);
}

// Ent_SetVec (handle, x, y, z): the field's three words set. keep: the direct form (LookupKeep), else the plain lookup
void Ent_SetVec(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.ecx = R32(esp0 + 8);
    c.eax += off;
    W32(c.eax, c.ecx);
    c.edx = R32(esp0 + 0x0C);
    W32(c.eax + 4, c.edx);
    c.ecx = R32(esp0 + 0x10);
    W32(c.eax + 8, c.ecx);
}

// Ent_GetVec (out, handle): the field's three words copied to out (through a frame of three when the callback reads
// them), the zero vector for a handle without an entity (or part); eax out
void Ent_GetVec(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp, frame = esp0 - 0x0C;
    if (!Lookup(c, R32(esp0 + 8)) || !Part(c, sub)) {
        c.eax = R32(esp0 + 4);
        c.xmm[0].u[0] = R32(kVecZero);
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        W32(c.eax, c.xmm[0].u[0]);
        W32(c.eax + 4, c.xmm[0].u[0]);
        W32(c.eax + 8, c.xmm[0].u[0]);
        return;
    }
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.xmm[0].u[0] = R32(kVecZero);
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        c.edx = frame;
        c.esp = frame;
        const uint32_t fn = c.ecx, ent = c.eax;
        // the game pushes the arguments, then fills the frame above them
        W32(frame - 4, c.edx);
        W32(frame - 8, off);
        W32(frame - 12, ent);
        W32(frame, c.xmm[0].u[0]);
        W32(frame + 4, c.xmm[0].u[0]);
        W32(frame + 8, c.xmm[0].u[0]);
        c.esp = frame - 12;
        Raw(fn, {}, ret);
        c.eax = R32(esp0 + 4);
        c.edx = R32(frame);
        c.ecx = c.eax;
        W32(c.ecx, c.edx);
        c.edx = R32(frame + 4);
        W32(c.ecx + 4, c.edx);
        c.edx = R32(frame + 8);
        W32(c.ecx + 8, c.edx);
        c.esp = esp0;
        return;
    }
    c.ecx = c.eax + off;
    c.eax = R32(esp0 + 4);
    W32(frame - 4, c.esi);
    c.edx = c.eax;
    W32(c.edx, R32(c.ecx));
    W32(c.edx + 4, R32(c.ecx + 4));
    c.ecx = R32(c.ecx + 8);
    W32(c.edx + 8, c.ecx);
}

// Ent_SetString (handle, string by value): the field's script string set to the argument, which is released after
// (the game's tail jump into the string's release). keep: the direct form (LookupKeep)
void Ent_SetString(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret_cb,
                   uint32_t ret_set) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32(esp0 + 4);
    if ((keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) && Part(c, sub)) {
        c.ecx = R32(cb);
        if (c.ecx != 0) {
            c.edx = esp0 + 8;
            Raw(c.ecx, {c.eax, off, c.edx}, ret_cb);
        } else {
            c.ecx = esp0 + 8;
            const uint32_t field = c.eax + off;
            c.esp = esp0 - 4;
            W32(c.esp, c.ecx);
            c.ecx = field;
            Raw(kStrSet, {}, ret_set);
            c.esp = esp0;
        }
    }
    c.ecx = esp0 + 8;
    TailJump(kStrFree);
}

// Ent_GetString (out, handle): out made as a copy of the field's script string (through a local string the callback
// fills, in the handle's slot), an empty string for a handle without an entity (or part); eax out.
// rets: the return addresses of the local's making, the callback, the copy, the local's release, the direct copy and
// the empty string's making
void Ent_GetString(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, const uint32_t (&rets)[6]) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    // the lookup; without a part the game loads the entity into esi and keeps the index in eax
    bool found = false;
    c.ecx = R32(esp0 + 8);
    c.eax = c.ecx & 0xFFF;
    if (c.eax < 0x540) {
        c.edx = R32(kHandles + 4 + c.eax * 8);
        c.ecx >>= 12;
        if (c.ecx == c.edx) {
            if (sub != 0) {
                c.eax = R32(kHandles + c.eax * 8);
                if (c.eax != 0) {
                    c.esi = R32(c.eax + sub);
                    found = c.esi != 0;
                }
            } else {
                c.esi = R32(kHandles + c.eax * 8);
                found = c.esi != 0;
            }
        }
    }
    if (!found) {
        c.esi = R32(esp0 + 4);
        c.esp = esp0 - 8;
        W32(c.esp, 0);
        c.ecx = c.esi;
        Raw(kStrInit, {}, rets[5]);
        c.eax = c.esi;
        c.esi = esi0;
        c.esp = esp0;
        return;
    }
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32(cb);
    if (c.edi != 0) {
        c.esp = esp0 - 12;
        W32(c.esp, 0);
        c.ecx = esp0 + 8;
        Raw(kStrInit, {}, rets[0]);
        c.esp = esp0 - 8;
        c.eax = esp0 + 8;
        Raw(c.edi, {c.esi, off, c.eax}, rets[1]);
        c.esi = R32(esp0 + 4);
        c.ecx = esp0 + 8;
        c.esp = esp0 - 12;
        W32(c.esp, c.ecx);
        c.ecx = c.esi;
        Raw(kStrCopy, {}, rets[2]);
        c.esp = esp0 - 8;
        c.ecx = esp0 + 8;
        Raw(kStrFree, {}, rets[3]);
    } else {
        c.esi += off;
        c.esp = esp0 - 12;
        W32(c.esp, c.esi);
        c.esi = R32(esp0 + 4);
        c.ecx = c.esi;
        Raw(kStrCopy, {}, rets[4]);
    }
    c.edi = edi0;
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}

// Ent_GetWord (out, handle): the part's word copied to out (the callback reads it into the handle's slot, cleared
// first), 0 for a handle without an entity or part; eax out
void Ent_GetWord(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 8)) || !Part(c, sub)) {
        c.eax = R32(esp0 + 4);
        W32(c.eax, 0);
        return;
    }
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        const uint32_t fn = c.ecx, ent = c.eax;
        W32(esp0 - 4, c.edx);
        W32(esp0 - 8, off);
        W32(esp0 - 12, ent);
        W32(esp0 + 8, 0);
        c.esp = esp0 - 12;
        Raw(fn, {}, ret);
        c.esp = esp0;
        c.eax = R32(esp0 + 4);
        c.ecx = R32(esp0 + 8);
        W32(c.eax, c.ecx);
        return;
    }
    c.edx = R32(c.eax + off);
    c.eax = R32(esp0 + 4);
    W32(c.eax, c.edx);
}

// Ent_SetNarrow (handle, value): the field's byte (size 1) or 16-bit word (size 2) set from the low part of the
// argument (through cl or cx)
void Ent_SetNarrow(X86Context& c, uint32_t size, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4)) || !Part(c, sub)) return;
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    if (size == 1) {
        c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(esp0 + 8);
        kernel::G<uint8_t>(c.eax + off) = uint8_t(c.ecx);
    } else {
        c.ecx = (c.ecx & 0xFFFF0000u) | kernel::G<uint16_t>(esp0 + 8);
        kernel::G<uint16_t>(c.eax + off) = uint16_t(c.ecx);
    }
}

// Ent_GetNarrow (handle): the field's byte (size 1) or 16-bit word (size 2) in al or ax, the rest of eax as the game
// leaves it; 0 for a handle without an entity or part. The callback reads the value into the handle's slot
void Ent_GetNarrow(X86Context& c, uint32_t size, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t mask = size == 1 ? 0xFFu : 0xFFFFu;
    const auto load = [&](uint32_t a) {
        return size == 1 ? uint32_t(kernel::G<uint8_t>(a)) : uint32_t(kernel::G<uint16_t>(a));
    };
    if (!Lookup(c, R32(esp0 + 4)) || !Part(c, sub)) {
        c.eax &= ~mask;
        return;
    }
    c.ecx = R32(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw(c.ecx, {c.eax, off, c.edx}, ret);
        c.eax = (c.eax & ~mask) | load(esp0 + 4);
        return;
    }
    c.eax = (c.eax & ~mask) | load(c.eax + off);
}

// VehPathNode_GetString (out, node index): out made as a copy of the node's script string at off (+4 its name, +0x10
// its target), an empty string for index -1 or a missing node; eax out
void VehPathNode_GetString(X86Context& c, uint32_t off, uint32_t ret_copy, uint32_t ret_empty) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.ecx = R32(esp0 + 8);
    c.eax = R32(c.ecx * 4 + kPathNodes);
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = R32(esp0 + 4);
    if (c.eax != 0 && c.ecx != 0xFFFFFFFFu) {
        c.eax += off;
        c.esp = esp0 - 8;
        W32(c.esp, c.eax);
        c.ecx = c.esi;
        Raw(kStrCopy, {}, ret_copy);
    } else {
        c.esp = esp0 - 8;
        W32(c.esp, 0);
        c.ecx = c.esi;
        Raw(kStrInit, {}, ret_empty);
    }
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}

}  // namespace decomp

// the field accessors: (sub part, callback, field offset, return addresses), the arguments on the stack
#define ENT_GET_INT(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetInt(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);            \
    }
#define ENT_GET_FLOAT(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                        \
        decomp::Ent_GetFloat(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }
#define ENT_SET_INT(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetInt(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                  \
    }
#define ENT_SET_FLOAT(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                              \
        decomp::Ent_SetFloat(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }
#define ENT_SET_VEC(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetVec(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }
#define ENT_GET_VEC(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetVec(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }
#define ENT_SET_STRING(addr, keep, sub, cb, off, ret_cb, ret_set) \
    DECOMP_FUNC(addr) {                                           \
        decomp::Ent_SetString(ctx, keep, sub, cb, off, ret_cb, ret_set); \
        decomp::ReturnCdecl(ctx);                                 \
    }
#define ENT_GET_STRING(addr, sub, cb, off, r0, r1, r2, r3, r4, r5)       \
    DECOMP_FUNC(addr) {                                                  \
        static const uint32_t rets[6] = {r0, r1, r2, r3, r4, r5};        \
        decomp::Ent_GetString(ctx, sub, cb, off, rets);                  \
        decomp::ReturnCdecl(ctx);                                        \
    }
#define ENT_GET_WORD(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                       \
        decomp::Ent_GetWord(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);             \
    }

#define ENT_SET_NARROW(addr, size, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                               \
        decomp::Ent_SetNarrow(ctx, size, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                     \
    }
#define ENT_GET_NARROW(addr, size, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                               \
        decomp::Ent_GetNarrow(ctx, size, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                     \
    }

// the accessors by kind (the getters first), by address
// words
ENT_GET_INT(00017020, 0, 0x008D20E8, 0x2A0, 0x00017062)
ENT_GET_INT(00017710, 0, 0x008D20E8, 0x370, 0x00017752)
ENT_GET_INT(000177D0, 0, 0x008D20E8, 0x350, 0x00017812)
ENT_GET_INT(00017890, 0, 0x008D20E8, 0x358, 0x000178D2)
ENT_GET_INT(00017C90, 0, 0x008D20E8, 0x3B4, 0x00017CD2)
ENT_GET_INT(00018140, 0, 0x008D20E8, 0x354, 0x00018182)
ENT_GET_INT(00018310, 0, 0x008D20E8, 0x290, 0x00018352)
ENT_GET_INT(000183D0, 0, 0x008D2104, 0x29C, 0x00018412)
ENT_GET_INT(00018C90, 0x240, 0x008D20E8, 0x830, 0x00018CDC)
ENT_GET_INT(00018D50, 0x240, 0x008D20E8, 0x7B0, 0x00018D9C)
ENT_GET_INT(00018E10, 0x240, 0x008D20E8, 0x7B4, 0x00018E5C)
ENT_GET_INT(00019140, 0x240, 0x008D20E8, 0x228, 0x0001918C)
ENT_GET_INT(00019200, 0x240, 0x008D20E8, 0x22C, 0x0001924C)
ENT_GET_INT(00019410, 0x240, 0x008D20E8, 0x230, 0x0001945C)
ENT_GET_INT(000194D0, 0x240, 0x008D20E8, 0x240, 0x0001951C)
ENT_GET_INT(00019590, 0x240, 0x008D20E8, 0x194, 0x000195DC)
ENT_GET_INT(000198C0, 0x240, 0x008D20E8, 0x7E8, 0x0001990C)
ENT_GET_INT(00019980, 0x240, 0x008D2128, 0x7EC, 0x000199CC)
ENT_GET_INT(00019A40, 0x240, 0x008D2128, 0x1308, 0x00019A8C)
ENT_GET_INT(00019C30, 0x240, 0x008D20E8, 0x0F0, 0x00019C7C)
ENT_GET_INT(00019CF0, 0x240, 0x008D20E8, 0x0F4, 0x00019D3C)
ENT_GET_INT(00019EE0, 0x240, 0x008D20E8, 0x7D8, 0x00019F2C)
ENT_GET_INT(0001A150, 0x240, 0x008D2130, 0x131C, 0x0001A19C)
ENT_GET_INT(0001A210, 0x240, 0x008D20E8, 0x1328, 0x0001A25C)
ENT_GET_INT(0001A3B0, 0x240, 0x008D20E8, 0x0CC, 0x0001A3FC)
ENT_GET_INT(0001A5F0, 0x240, 0x008D20E8, 0x1378, 0x0001A63C)
ENT_GET_INT(0001A6B0, 0x240, 0x008D20E8, 0x137C, 0x0001A6FC)
ENT_GET_INT(0001AC30, 0x240, 0x008D20E8, 0x184, 0x0001AC7C)
ENT_GET_INT(0001AE00, 0x244, 0x008D20E8, 0x028, 0x0001AE49)
ENT_GET_INT(0001B3A0, 0x244, 0x008D20E8, 0x030, 0x0001B3E9)
ENT_GET_INT(0001B460, 0x244, 0x008D20E8, 0x034, 0x0001B4A9)
ENT_GET_INT(0001B520, 0x244, 0x008D20E8, 0x038, 0x0001B569)
ENT_SET_INT(00016FC0, true, 0, 0x008D20EC, 0x2A0, 0x0001700A)
ENT_SET_INT(000176B0, true, 0, 0x008D20E8, 0x370, 0x000176FA)
ENT_SET_INT(00017770, true, 0, 0x008D20F4, 0x350, 0x000177BA)
ENT_SET_INT(00017830, true, 0, 0x008D20E8, 0x358, 0x0001787A)
ENT_SET_INT(00017C30, true, 0, 0x008D20E8, 0x3B4, 0x00017C7A)
ENT_SET_INT(000180E0, true, 0, 0x008D20E8, 0x354, 0x0001812A)
ENT_SET_INT(000182B0, true, 0, 0x008D20E8, 0x290, 0x000182FA)
ENT_SET_INT(00018370, true, 0, 0x008D2100, 0x29C, 0x000183BA)
ENT_SET_INT(00018C30, false, 0x240, 0x008D20E8, 0x830, 0x00018C7C)
ENT_SET_INT(00018CF0, false, 0x240, 0x008D20E8, 0x7B0, 0x00018D3C)
ENT_SET_INT(00018DB0, false, 0x240, 0x008D20E8, 0x7B4, 0x00018DFC)
ENT_SET_INT(000190E0, false, 0x240, 0x008D20E8, 0x228, 0x0001912C)
ENT_SET_INT(000191A0, false, 0x240, 0x008D211C, 0x22C, 0x000191EC)
ENT_SET_INT(000193B0, false, 0x240, 0x008D211C, 0x230, 0x000193FC)
ENT_SET_INT(00019470, false, 0x240, 0x008D211C, 0x240, 0x000194BC)
ENT_SET_INT(00019530, false, 0x240, 0x008D211C, 0x194, 0x0001957C)
ENT_SET_INT(00019860, false, 0x240, 0x008D20E8, 0x7E8, 0x000198AC)
ENT_SET_INT(00019920, false, 0x240, 0x008D2124, 0x7EC, 0x0001996C)
ENT_SET_INT(000199E0, false, 0x240, 0x008D2124, 0x1308, 0x00019A2C)
ENT_SET_INT(00019BD0, false, 0x240, 0x008D20E8, 0x0F0, 0x00019C1C)
ENT_SET_INT(00019C90, false, 0x240, 0x008D20E8, 0x0F4, 0x00019CDC)
ENT_SET_INT(00019E80, false, 0x240, 0x008D20E8, 0x7D8, 0x00019ECC)
ENT_SET_INT(0001A010, false, 0x240, 0x008D211C, 0x1310, 0x0001A05C)
ENT_SET_INT(0001A0F0, false, 0x240, 0x008D212C, 0x131C, 0x0001A13C)
ENT_SET_INT(0001A1B0, false, 0x240, 0x008D20E8, 0x1328, 0x0001A1FC)
ENT_SET_INT(0001A270, false, 0x240, 0x008D213C, 0x12A0, 0x0001A2BC)
ENT_SET_INT(0001A350, false, 0x240, 0x008D20E8, 0x0CC, 0x0001A39C)
ENT_SET_INT(0001A590, false, 0x240, 0x008D20E8, 0x1378, 0x0001A5DC)
ENT_SET_INT(0001A650, false, 0x240, 0x008D20E8, 0x137C, 0x0001A69C)
ENT_SET_INT(0001ABD0, false, 0x240, 0x008D2138, 0x184, 0x0001AC1C)
ENT_SET_INT(0001ADA0, false, 0x244, 0x008D20E8, 0x028, 0x0001ADE9)
ENT_SET_INT(0001AF20, false, 0x244, 0x008D2144, 0x048, 0x0001AF69)
ENT_SET_INT(0001B000, false, 0x244, 0x008D2144, 0x050, 0x0001B049)
ENT_SET_INT(0001B260, false, 0x244, 0x008D2144, 0x03C, 0x0001B2A9)
ENT_SET_INT(0001B340, false, 0x244, 0x008D20E8, 0x030, 0x0001B389)
ENT_SET_INT(0001B400, false, 0x244, 0x008D20E8, 0x034, 0x0001B449)
ENT_SET_INT(0001B4C0, false, 0x244, 0x008D20E8, 0x038, 0x0001B509)
// floats
ENT_GET_FLOAT(000170E0, 0, 0x008D20E8, 0x2FC, 0x00017122)
ENT_GET_FLOAT(000171A0, 0, 0x008D20E8, 0x300, 0x000171E2)
ENT_GET_FLOAT(00017590, 0, 0x008D20E8, 0x384, 0x000175D2)
ENT_GET_FLOAT(00017650, 0, 0x008D20E8, 0x388, 0x00017692)
ENT_GET_FLOAT(00017BD0, 0, 0x008D20E8, 0x2F4, 0x00017C12)
ENT_GET_FLOAT(00017D50, 0, 0x008D20E8, 0x38C, 0x00017D92)
ENT_GET_FLOAT(00018490, 0x240, 0x008D20E8, 0x0D4, 0x000184DC)
ENT_GET_FLOAT(00018560, 0x240, 0x008D20E8, 0x0D8, 0x000185AC)
ENT_GET_FLOAT(00018A20, 0x240, 0x008D20E8, 0x828, 0x00018A6C)
ENT_GET_FLOAT(00018AF0, 0x240, 0x008D20E8, 0x82C, 0x00018B3C)
ENT_GET_FLOAT(00018BC0, 0x240, 0x008D20E8, 0x824, 0x00018C0C)
ENT_GET_FLOAT(00018FA0, 0x240, 0x008D20E8, 0x7B8, 0x00018FEC)
ENT_GET_FLOAT(00019070, 0x240, 0x008D20E8, 0x7BC, 0x000190BC)
ENT_GET_FLOAT(00019650, 0x240, 0x008D20E8, 0x7A4, 0x0001969C)
ENT_GET_FLOAT(00019720, 0x240, 0x008D20E8, 0x154, 0x0001976C)
ENT_GET_FLOAT(000197F0, 0x240, 0x008D20E8, 0x7E4, 0x0001983C)
ENT_GET_FLOAT(00019FA0, 0x240, 0x008D20E8, 0x130C, 0x00019FEC)
ENT_GET_FLOAT(0001AEC0, 0x244, 0x008D20E8, 0x02C, 0x0001AF09)
ENT_GET_FLOAT(0001B140, 0x244, 0x008D20E8, 0x018, 0x0001B189)
ENT_GET_FLOAT(0001B200, 0x244, 0x008D20E8, 0x024, 0x0001B249)
ENT_SET_FLOAT(00017080, true, 0, 0x008D20E8, 0x2FC, 0x000170CA)
ENT_SET_FLOAT(00017140, true, 0, 0x008D20E8, 0x300, 0x0001718A)
ENT_SET_FLOAT(00017530, true, 0, 0x008D20E8, 0x384, 0x0001757A)
ENT_SET_FLOAT(000175F0, true, 0, 0x008D20E8, 0x388, 0x0001763A)
ENT_SET_FLOAT(00017B70, true, 0, 0x008D20E8, 0x2F4, 0x00017BBA)
ENT_SET_FLOAT(00017CF0, true, 0, 0x008D20E8, 0x38C, 0x00017D3A)
ENT_SET_FLOAT(00018430, false, 0x240, 0x008D20E8, 0x0D4, 0x0001847C)
ENT_SET_FLOAT(00018500, false, 0x240, 0x008D20E8, 0x0D8, 0x0001854C)
ENT_SET_FLOAT(000189C0, false, 0x240, 0x008D2120, 0x828, 0x00018A0C)
ENT_SET_FLOAT(00018A90, false, 0x240, 0x008D20E8, 0x82C, 0x00018ADC)
ENT_SET_FLOAT(00018B60, false, 0x240, 0x008D2120, 0x824, 0x00018BAC)
ENT_SET_FLOAT(00018F40, false, 0x240, 0x008D20E8, 0x7B8, 0x00018F8C)
ENT_SET_FLOAT(00019010, false, 0x240, 0x008D20E8, 0x7BC, 0x0001905C)
ENT_SET_FLOAT(000195F0, false, 0x240, 0x008D20E8, 0x7A4, 0x0001963C)
ENT_SET_FLOAT(000196C0, false, 0x240, 0x008D211C, 0x154, 0x0001970C)
ENT_SET_FLOAT(00019790, false, 0x240, 0x008D20E8, 0x7E4, 0x000197DC)
ENT_SET_FLOAT(00019F40, false, 0x240, 0x008D2120, 0x130C, 0x00019F8C)
ENT_SET_FLOAT(0001AE60, false, 0x244, 0x008D20E8, 0x02C, 0x0001AEA9)
ENT_SET_FLOAT(0001B0E0, false, 0x244, 0x008D2150, 0x018, 0x0001B129)
ENT_SET_FLOAT(0001B1A0, false, 0x244, 0x008D2154, 0x024, 0x0001B1E9)
// bytes and 16-bit words
ENT_GET_NARROW(00018ED0, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018F1C)
ENT_GET_NARROW(0001A470, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A4BC)
ENT_GET_NARROW(0001A530, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A57C)
ENT_SET_NARROW(00018E70, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018EBC)
ENT_SET_NARROW(0001A410, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A45C)
ENT_SET_NARROW(0001A4D0, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A51C)
// vectors
ENT_GET_VEC(00016DE0, 0, 0x008D20E8, 0x140, 0x00016E42)
ENT_GET_VEC(00017960, 0, 0x008D20E8, 0x150, 0x000179C2)
ENT_GET_VEC(00017AA0, 0, 0x008D20E8, 0x390, 0x00017B02)
ENT_GET_VEC(00018640, 0x240, 0x008D20E8, 0x108, 0x000186B0)
ENT_GET_VEC(00018790, 0x240, 0x008D20E8, 0x114, 0x00018800)
ENT_GET_VEC(000188E0, 0x240, 0x008D20E8, 0x120, 0x00018950)
ENT_GET_VEC(000192D0, 0x240, 0x008D20E8, 0x234, 0x00019340)
ENT_SET_VEC(00016D70, true, 0, 0x008D20F0, 0x140, 0x00016DBA)
ENT_SET_VEC(000178F0, true, 0, 0x008D20F8, 0x150, 0x0001793A)
ENT_SET_VEC(00017A30, true, 0, 0x008D20E8, 0x390, 0x00017A7A)
ENT_SET_VEC(000185D0, false, 0x240, 0x008D211C, 0x108, 0x0001861C)
ENT_SET_VEC(00018720, false, 0x240, 0x008D211C, 0x114, 0x0001876C)
ENT_SET_VEC(00018870, false, 0x240, 0x008D211C, 0x120, 0x000188BC)
ENT_SET_VEC(00019260, false, 0x240, 0x008D211C, 0x234, 0x000192AC)
// script strings
ENT_GET_STRING(00016CD0, 0, 0x008D20E8, 0x25C, 0x00016D12, 0x00016D1F, 0x00016D32, 0x00016D3B, 0x00016D52, 0x00016D64)
ENT_GET_STRING(00016F20, 0, 0x008D20FC, 0x258, 0x00016F62, 0x00016F6F, 0x00016F82, 0x00016F8B, 0x00016FA2, 0x00016FB4)
ENT_GET_STRING(00017270, 0, 0x008D20E8, 0x26C, 0x000172B2, 0x000172BF, 0x000172D2, 0x000172DB, 0x000172F2, 0x00017304)
ENT_GET_STRING(00017380, 0, 0x008D20E8, 0x264, 0x000173C2, 0x000173CF, 0x000173E2, 0x000173EB, 0x00017402, 0x00017414)
ENT_GET_STRING(00017490, 0, 0x008D20E8, 0x2F8, 0x000174D2, 0x000174DF, 0x000174F2, 0x000174FB, 0x00017512, 0x00017524)
ENT_GET_STRING(00017E20, 0, 0x008D20E8, 0x3B8, 0x00017E62, 0x00017E6F, 0x00017E82, 0x00017E8B, 0x00017EA2, 0x00017EB4)
ENT_GET_STRING(00017F30, 0, 0x008D20E8, 0x274, 0x00017F72, 0x00017F7F, 0x00017F92, 0x00017F9B, 0x00017FB2, 0x00017FC4)
ENT_GET_STRING(00018040, 0, 0x008D20E8, 0x27C, 0x00018082, 0x0001808F, 0x000180A2, 0x000180AB, 0x000180C2, 0x000180D4)
ENT_GET_STRING(00018210, 0, 0x008D20E8, 0x284, 0x00018252, 0x0001825F, 0x00018272, 0x0001827B, 0x00018292, 0x000182A4)
ENT_GET_STRING(00019B20, 0x240, 0x008D20E8, 0x0EC, 0x00019B6C, 0x00019B79, 0x00019B8C, 0x00019B95, 0x00019BAC, 0x00019BBE)
ENT_GET_STRING(00019DD0, 0x240, 0x008D20E8, 0x0F8, 0x00019E1C, 0x00019E29, 0x00019E3C, 0x00019E45, 0x00019E5C, 0x00019E6E)
ENT_GET_STRING(0001A790, 0x240, 0x008D20E8, 0x1384, 0x0001A7DC, 0x0001A7E9, 0x0001A7FC, 0x0001A805, 0x0001A81C, 0x0001A82E)
ENT_GET_STRING(0001A8C0, 0x240, 0x008D20E8, 0x1388, 0x0001A90C, 0x0001A919, 0x0001A92C, 0x0001A935, 0x0001A94C, 0x0001A95E)
ENT_GET_STRING(0001A9F0, 0x240, 0x008D20E8, 0x138C, 0x0001AA3C, 0x0001AA49, 0x0001AA5C, 0x0001AA65, 0x0001AA7C, 0x0001AA8E)
ENT_GET_STRING(0001AB20, 0x240, 0x008D2134, 0x2C0, 0x0001AB6C, 0x0001AB79, 0x0001AB8C, 0x0001AB95, 0x0001ABAC, 0x0001ABBE)
ENT_GET_STRING(0001AD00, 0x244, 0x008D214C, 0x004, 0x0001AD4C, 0x0001AD56, 0x0001AD69, 0x0001AD72, 0x0001AD86, 0x0001AD98)
ENT_SET_STRING(00016C60, true, 0, 0x008D20EC, 0x25C, 0x00016CAA, 0x00016CC6)
ENT_SET_STRING(00016EB0, true, 0, 0x008D20EC, 0x258, 0x00016EFA, 0x00016F16)
ENT_SET_STRING(00017200, true, 0, 0x008D2108, 0x26C, 0x0001724A, 0x00017266)
ENT_SET_STRING(00017310, true, 0, 0x008D210C, 0x264, 0x0001735A, 0x00017376)
ENT_SET_STRING(00017420, true, 0, 0x008D20E8, 0x2F8, 0x0001746A, 0x00017486)
ENT_SET_STRING(00017DB0, true, 0, 0x008D20E8, 0x3B8, 0x00017DFA, 0x00017E16)
ENT_SET_STRING(00017EC0, true, 0, 0x008D2110, 0x274, 0x00017F0A, 0x00017F26)
ENT_SET_STRING(00017FD0, true, 0, 0x008D2114, 0x27C, 0x0001801A, 0x00018036)
ENT_SET_STRING(000181A0, true, 0, 0x008D2118, 0x284, 0x000181EA, 0x00018206)
ENT_SET_STRING(00019AA0, false, 0x240, 0x008D20E8, 0x0EC, 0x00019AEC, 0x00019B08)
ENT_SET_STRING(00019D50, false, 0x240, 0x008D20E8, 0x0F8, 0x00019D9C, 0x00019DB8)
ENT_SET_STRING(0001A710, false, 0x240, 0x008D211C, 0x1384, 0x0001A75C, 0x0001A778)
ENT_SET_STRING(0001A840, false, 0x240, 0x008D211C, 0x1388, 0x0001A88C, 0x0001A8A8)
ENT_SET_STRING(0001A970, false, 0x240, 0x008D211C, 0x138C, 0x0001A9BC, 0x0001A9D8)
ENT_SET_STRING(0001AAA0, false, 0x240, 0x008D211C, 0x2C0, 0x0001AAEC, 0x0001AB08)
ENT_SET_STRING(0001AC90, false, 0x244, 0x008D2148, 0x004, 0x0001ACD9, 0x0001ACF2)
// words of a part, through an out pointer
ENT_GET_WORD(0001A070, 0x240, 0x008D20E8, 0x1310, 0x0001A0C4)
ENT_GET_WORD(0001A2D0, 0x240, 0x008D2140, 0x12A0, 0x0001A324)
ENT_GET_WORD(0001AF80, 0x244, 0x008D2158, 0x48, 0x0001AFD1)
ENT_GET_WORD(0001B060, 0x244, 0x008D20E8, 0x050, 0x0001B0B1)
ENT_GET_WORD(0001B2C0, 0x244, 0x008D2160, 0x3C, 0x0001B311)

// the vehicle path nodes' strings: (out, node index) on the stack
DECOMP_FUNC(00016A30) {
    decomp::VehPathNode_GetString(ctx, 0x04, 0x00016A54, 0x00016A65);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00016C20) {
    decomp::VehPathNode_GetString(ctx, 0x10, 0x00016C44, 0x00016C55);
    decomp::ReturnCdecl(ctx);
}
