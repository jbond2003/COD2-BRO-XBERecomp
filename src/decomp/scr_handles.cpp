// Script builtins and helpers that work on an entity by its handle (the low 12 bits index the handle table 0x97a968,
// {entity, serial} for 0x540 entities, the bits above must match the serial): an actor part check, a byte of the
// entity's render entity, the angles and origin of a tag, the actor's script flags and anim slot, and a few script
// side helpers around them (a string argument passed on as an empty script string, the music call, the anim tree
// update of every BRO function, two entity searches by field, the BRO import slots).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kImports = 0x0095F49C;  // the BRO game import table (pointer)
constexpr uint32_t kWarn = 0x002A93D0;     // the script warning print (format, ...)
constexpr uint32_t kStrInit = 0x0011D5D0;  // the script string made from a text (ecx the string; text, popped)
constexpr uint32_t kStrFree = 0x0011D640;  // the script string released (ecx the string)

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was before the pushes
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

// a script string's text (the rep's +6), or 0 for none
uint32_t Text(uint32_t rep) { return rep != 0 ? rep + 6 : 0; }

}  // namespace

// Ent_IsActor (handle): 1 when the handle's entity has an actor (+0x240), else 0
void Ent_IsActor(X86Context& c) {
    if (!Lookup(c, R32(c.esp + 4))) {
        c.eax = 0;
        return;
    }
    c.ecx = R32(c.eax + 0x240);
    c.eax = c.ecx != 0 ? 1 : 0;
}

// Ent_SetRefEntityByte (handle, value): the byte at +0xee of the entity's render entity (CG_GetEntityRefEntity,
// entity in esi) set
void Ent_SetRefEntityByte(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.eax;
    Raw(0x002BE200, {}, 0x002FD4C3);
    c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(esp0 + 8);
    kernel::G<uint8_t>(c.eax + 0xEE) = uint8_t(c.ecx);
    c.esi = R32(esp0 - 4);
    c.esp = esp0;
}

// Ent_GetTagAngles (handle, out, tag): the tag's matrix (0x303aa0 on the entity's +0x224 model) turned into angles in
// out (MatrixToAngles, out in eax and the matrix in ecx; the game's tail jump); nothing for a missing tag
void Ent_GetTagAngles(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.ecx = R32(esp0 + 0x0C);
    c.eax = R32(c.eax + 0x224);
    Raw(0x00303AA0, {c.eax, c.ecx}, 0x00303CAC);
    c.ecx = c.eax;
    if (c.ecx == 0) return;
    c.eax = R32(esp0 + 8);
    TailJump(0x002A26A0);
}

// Ent_GetTagOrigin (handle, out, tag): the tag's origin (its matrix's +0x30) copied to out; nothing for a missing tag
void Ent_GetTagOrigin(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.ecx = R32(esp0 + 0x0C);
    c.eax = R32(c.eax + 0x224);
    Raw(0x00303AA0, {c.eax, c.ecx}, 0x00303CFC);
    if (c.eax == 0) return;
    c.edx = R32(esp0 + 8);
    c.eax += 0x30;
    c.ecx = R32(c.eax);
    W32(c.edx, c.ecx);
    c.ecx = R32(c.eax + 4);
    W32(c.edx + 4, c.ecx);
    c.eax = R32(c.eax + 8);
    W32(c.edx + 8, c.eax);
}

// Scr_CallWithEmptyString (value): 0x2fd9b0 (value, &string) with a local script string made empty first and released
// after; ecx the local's word left as the game pops it
void Scr_CallWithEmptyString(X86Context& c) {
    const uint32_t esp0 = c.esp, local = esp0 - 4;
    W32(local, c.ecx);
    W32(esp0 - 8, 0);
    c.esp = esp0 - 8;
    c.ecx = local;
    Raw(kStrInit, {}, 0x002FF81C);
    c.esp = local;
    c.ecx = R32(esp0 + 4);
    c.eax = local;
    Raw(0x002FD9B0, {c.ecx, c.eax}, 0x002FF82A);
    c.ecx = local;
    Raw(kStrFree, {}, 0x002FF835);
    c.ecx = R32(local);
    c.esp = esp0;
}

// Scr_PlayMusic (&alias string): Music_Play of the string's text (0 for none), crossfade 0x95f4cc in eax
void Scr_PlayMusic(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(R32(esp0 + 4));
    if (c.eax != 0) {
        c.eax += 6;
        const uint32_t name = c.eax;
        c.eax = R32(0x0095F4CC);
        Raw(0x002CE520, {name}, 0x00300798);
    } else {
        c.eax = 0;
        const uint32_t name = c.eax;
        c.eax = R32(0x0095F4CC);
        Raw(0x002CE520, {name}, 0x003007A6);
    }
    c.esp = esp0;
}

// BroFuncs_UpdateAnimTrees (unused, arg): each BRO function's anim tree entry from 1 up (0x2fc670, the entry in ebx;
// the count re-read each time), the count stored in 0x92716c, then the import table's +0x85c and +0x864 (the game's
// tail jump)
void BroFuncs_UpdateAnimTrees(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(0x00927098);
    W32(esp0 - 4, c.ebx);
    c.ebx = 1;
    const bool skip = int32_t(c.eax) <= int32_t(c.ebx);
    W32(esp0 - 8, c.esi);
    c.esp = esp0 - 8;
    c.esi = R32(esp0 + 8);
    if (!skip) {
        do {
            Raw(0x002FC670, {c.esi}, 0x002FE21A);
            c.eax = R32(0x00927098);
            c.ebx++;
        } while (int32_t(c.ebx) < int32_t(c.eax));
    }
    W32(0x0092716C, c.eax);
    c.eax = R32(kImports);
    Raw(R32(c.eax + 0x85C), {}, 0x002FE237);
    c.ecx = R32(kImports);
    c.esi = R32(esp0 - 8);
    c.ebx = R32(esp0 - 4);
    c.esp = esp0;
    TailJump(R32(c.ecx + 0x864));
}

// G_FindEntsByFieldScr (value, field): the entities whose field (0x278 or 0x260) matches (G_FindEntsByField), in the
// game's 16-aligned ebp frame with a local script value list made (0x2d6ba0, eax the list, -1) and released (0x2eda30)
// around it; eax the count
void G_FindEntsByFieldScr(X86Context& c, uint32_t field, uint32_t ret_make, uint32_t ret_find, uint32_t ret_free) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ebp);
    c.ebp = esp0 - 4;
    const uint32_t s = ((esp0 - 4) & 0xFFFFFFF0u) - 0x46C - 4;  // after the push of esi
    W32(s, c.esi);
    c.esp = s;
    c.eax = s + 0x10;
    Raw(0x002D6BA0, {0xFFFFFFFFu}, ret_make);
    c.esp = s;
    c.eax = R32(c.ebp + 8);
    Raw(0x002F5CB0, {field, c.eax}, ret_find);
    c.ecx = s + 0x10;
    c.esi = c.eax;
    Raw(0x002EDA30, {}, ret_free);
    c.eax = c.esi;
    c.esi = R32(s);
    c.esp = c.ebp;
    c.ebp = R32(c.esp);
    c.esp = esp0;
}

// Scr_CallWithAnimSlot (a0, a1, a2, a3, slot): when the slot's low word is not 0xffff, 0x307460 (a0, a1, a2, a3, slot,
// &string, slot's high word, 1) with a local script string made empty first; the string released after
void Scr_CallWithAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp, local = esp0 - 4;
    W32(local, c.ecx);
    W32(esp0 - 8, 0);
    c.esp = esp0 - 8;
    c.ecx = local;
    Raw(kStrInit, {}, 0x00307CFC);
    c.esp = local;
    c.eax = R32(esp0 + 0x14);
    if (uint16_t(c.eax) != 0xFFFF) {
        c.ecx = c.eax & 0xFFFF0000u;
        const uint32_t hi = c.ecx;
        c.ecx = R32(esp0 + 0x0C);
        c.edx = R32(esp0 + 8);
        const uint32_t slot = c.eax;
        c.eax = R32(esp0 + 0x10);
        const uint32_t a3 = c.eax;
        c.eax = R32(esp0 + 4);
        Raw(0x00307460, {c.eax, c.edx, c.ecx, a3, slot, local, hi, 1}, 0x00307D30);
    }
    c.ecx = local;
    Raw(kStrFree, {}, 0x00307D3B);
    c.ecx = R32(local);
    c.esp = esp0;
}

// Actor_SetAnimSlot (handle, &slot): the actor's (+0x248) anim slot (+0x17a, a word) set and +0x2f8 cleared, with a
// warning when the actor's state (+0x297) is 2; nothing for slot -1
void Actor_SetAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    W32(esp0 - 4, c.edi);
    c.edi = R32(esp0 + 8);
    if (R32(c.edi) != 0xFFFFFFFFu) {
        W32(esp0 - 8, c.esi);
        c.esi = R32(c.eax + 0x248);
        if (c.esi != 0) {
            if (kernel::G<uint8_t>(c.eax + 0x297) == 2) {
                c.esp = esp0 - 8;
                Raw(kWarn, {0x008319F4}, 0x002F7103);
                c.esp = esp0;
            }
            c.eax = (c.eax & 0xFFFF0000u) | kernel::G<uint16_t>(c.edi);
            kernel::G<uint16_t>(c.esi + 0x17A) = uint16_t(c.eax);
            W32(c.esi + 0x2F8, 0);
        }
        c.esi = R32(esp0 - 8);
    }
    c.edi = R32(esp0 - 4);
}

// Actor_StartAnimSlot (handle): the actor's state (+0x297) set to 1, with warnings when it was 2 and when the
// actor's slot word is negative
void Actor_StartAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32(esp0 + 4);
    c.eax = c.ecx & 0xFFF;
    if (c.eax >= 0x540) return;
    c.edx = R32(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return;
    W32(esp0 - 4, c.esi);
    c.esi = R32(kHandles + c.eax * 8);
    if (c.esi != 0) {
        W32(esp0 - 8, c.edi);
        c.edi = R32(c.esi + 0x248);
        if (c.edi != 0) {
            c.esp = esp0 - 8;
            if (kernel::G<uint8_t>(c.esi + 0x297) == 2) Raw(kWarn, {0x008319F4}, 0x002F71EA);
            if (int16_t(kernel::G<uint16_t>(c.edi)) < 0) Raw(kWarn, {0x008319BC}, 0x002F71FD);
            kernel::G<uint8_t>(c.esi + 0x297) = 1;
            c.esp = esp0;
        }
        c.edi = R32(esp0 - 8);
    }
    c.esi = R32(esp0 - 4);
}

// Ent_IsAiActive (handle): al the actor AI's (+0x24c) byte +1 being set; 0 with a warning (the entity's +0x25c name)
// when the entity has no AI, 0 for a handle without an entity
void Ent_IsAiActive(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (Lookup(c, R32(esp0 + 4))) {
        c.ecx = R32(c.eax + 0x24C);
        if (c.ecx != 0) {
            c.eax = (c.eax & 0xFFFFFF00u) | kernel::G<uint8_t>(c.ecx + 1);
            c.eax = (c.eax & 0xFFFFFF00u) | ((c.eax & 0xFF) != 0 ? 1u : 0u);
            return;
        }
        c.eax = Text(R32(c.eax + 0x25C));
        Raw(kWarn, {0x00832094, c.eax}, 0x002F9D81);
    }
    c.eax &= 0xFFFFFF00u;
}

// Ent_ClearAiFlag10 (handle): bit 0x10 of the actor AI's (+0x24c) byte +3 cleared; a warning (the entity's +0x25c
// name) when the entity has no AI
void Ent_ClearAiFlag10(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.ecx = R32(c.eax + 0x24C);
    if (c.ecx == 0) {
        c.eax = R32(c.eax + 0x25C);
        if (c.eax != 0) {
            c.eax += 6;
            Raw(kWarn, {0x00832094, c.eax}, 0x002FA22D);
        } else {
            c.eax = 0;
            Raw(kWarn, {0x00832094, c.eax}, 0x002FA23E);
        }
        return;
    }
    c.eax = R32(c.eax + 0x24C);
    kernel::G<uint8_t>(c.eax + 3) &= 0xEF;
}

// BroScr_SetImports2: fifteen script builtin slots of the BRO import table (+0x15c ... +0x194) filled, the table
// pointer re-read for each in eax, ecx, edx turn
void BroScr_SetImports2(X86Context& c) {
    static const uint32_t kFns[15] = {0x002FEF50, 0x002FEEA0, 0x002FEC10, 0x002FEB50, 0x002FE6F0,
                                      0x002FEE50, 0x002FEAF0, 0x002FC8A0, 0x002FE5E0, 0x002FFB70,
                                      0x00300BA0, 0x002FFB50, 0x002FC7F0, 0x002FE250, 0x002FC710};
    uint32_t X86Context::*const regs[3] = {&X86Context::eax, &X86Context::ecx, &X86Context::edx};
    for (uint32_t i = 0; i < 15; i++) {
        uint32_t& r = c.*regs[i % 3];
        r = R32(kImports);
        W32(r + 0x15C + i * 4, kFns[i]);
    }
}

// Ent_CallWithNames (handle, &a, &b): 0x2e9230 (entity, a's text, b's text) (texts 0 for none) through the game's
// tail jump, its arguments written over this call's
void Ent_CallWithNames(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32(esp0 + 4))) return;
    c.ecx = R32(R32(esp0 + 0x0C));
    c.edx = Text(c.ecx);
    c.ecx = R32(R32(esp0 + 8));
    c.ecx = Text(c.ecx);
    W32(esp0 + 0x0C, c.edx);
    W32(esp0 + 8, c.ecx);
    W32(esp0 + 4, c.eax);
    TailJump(0x002E9230);
}

}  // namespace decomp

// the arguments on the stack
DECOMP_FUNC(002FADB0) {
    decomp::Ent_IsActor(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD490) {
    decomp::Ent_SetRefEntityByte(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303C70) {
    decomp::Ent_GetTagAngles(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303CC0) {
    decomp::Ent_GetTagOrigin(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF810) {
    decomp::Scr_CallWithEmptyString(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00300780) {
    decomp::Scr_PlayMusic(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FE200) {
    decomp::BroFuncs_UpdateAnimTrees(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00307550) {
    decomp::G_FindEntsByFieldScr(ctx, 0x278, 0x00307563, 0x00307576, 0x00307584);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003075D0) {
    decomp::G_FindEntsByFieldScr(ctx, 0x260, 0x003075E3, 0x003075F6, 0x00307604);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00307CF0) {
    decomp::Scr_CallWithAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F70B0) {
    decomp::Actor_SetAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F71A0) {
    decomp::Actor_StartAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F9D30) {
    decomp::Ent_IsAiActive(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FA1E0) {
    decomp::Ent_ClearAiFlag10(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00301DF0) {
    decomp::BroScr_SetImports2(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00305150) {
    decomp::Ent_CallWithNames(ctx);
    decomp::ReturnCdecl(ctx);
}
