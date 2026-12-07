// Script helpers around entities and their names: an entity's hashed name set, an entity's lazily made objects (by
// its handle), the level's "loaded_" notify, a weapon's model name hash, a name looked up in the level's name map,
// a cvar's text read into a script string.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, calls are made at
// the game's stack depth, and argument slots the game reuses are written as the game writes them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike)
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }

constexpr uint32_t kHashKeyNoCase = 0x00292FE0;  // Com_HashKeyNoCase (edx the text)
constexpr uint32_t kEntityGen = 0x0097A96C;      // the entity handles' generations (8 bytes apart)
constexpr uint32_t kEntityPtr = 0x0097A968;      // the entities (8 bytes apart)
constexpr uint32_t kGameImport = 0x0095F49C;     // the game's import table

// an entity handle (generation << 12 | index) resolved the game's way: ecx and edx as it leaves them, eax the index;
// the entity, or 0
uint32_t Resolve(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = c.ecx & 0xFFF;
    if (int32_t(c.eax) >= 0x540) return 0;
    c.edx = R32(c.eax * 8 + kEntityGen);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return 0;
    return R32(c.eax * 8 + kEntityPtr);
}

}  // namespace

// G_SetEntityHashedName (entity, unused, name string): the entity's name string (+0x284) assigned and its case-folded
// hash kept (+0x288)
void G_SetEntityHashedName(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esi = R32(esp0 + 0xC);
    c.edi = R32(esp0 + 4);
    c.esp = esp0 - 8;
    c.ecx = c.edi + 0x284;
    Raw(0x0011D600, {c.esi});  // ScriptString_Assign (ecx the string; ret 4)
    c.eax = R32(c.esi);
    c.edx = c.eax != 0 ? c.eax + 6 : 0;
    Raw(kHashKeyNoCase, {});
    W32(c.edi + 0x288, c.eax);
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// G_EntityGetScriptObject (handle): the entity's object at +0x428, made on first use by the game import's +0x804
// (with two zeros) when there is one; 0 for a stale handle
void G_EntityGetScriptObject(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.esp = esp0 - 4;
    c.esi = Resolve(c, R32(esp0 + 4));
    if (c.esi == 0) {
        c.eax = 0;
    } else {
        c.eax = R32(c.esi + 0x428);
        if (c.eax == 0) {
            c.eax = R32(R32(kGameImport) + 0x804);
            if (c.eax != 0) {
                Raw(c.eax, {0, 0});
                W32(c.esi + 0x428, c.eax);
            }
        }
        c.eax = R32(c.esi + 0x428);
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}

// Scr_NotifyLoaded (name): the level entity (the client's +8) notified "loaded_<name>" when there is one
void Scr_NotifyLoaded(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    const uint32_t str = esp0 - 4;  // the script string, the game's local (push ecx)
    W32(str, c.ecx);
    c.esp = esp0 - 0xC;
    c.ecx = str;
    Raw(0x0011EB50, {0x00832344});  // ScriptString_FromText "loaded_"
    c.eax = R32(esp0 + 4);
    c.ecx = str;
    Raw(0x0011EBC0, {c.eax});  // ScriptString_AppendText
    c.ecx = R32(0x0095F534);
    c.esi = R32(c.ecx + 8);
    if (c.esi != 0) {
        c.eax = R32(str);
        W32(esp0 - 0x10, c.ecx);  // a slot pushed, then the hash written into it
        c.edi = esp0 - 0x10;
        c.edx = c.eax != 0 ? c.eax + 6 : 0;
        c.esp = esp0 - 0x10;
        Raw(kHashKeyNoCase, {});
        W32(c.edi, c.eax);
        c.esp = esp0 - 0xC;
        Raw(0x002B75C0, {c.eax});  // Scr_Notify (esi the entity; the hash, ret 4)
    }
    c.ecx = str;
    Raw(0x0011D640, {});  // ScriptString_Release (ecx the string)
    c.ecx = R32(str);     // popped
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// Scr_GetWeaponModelHash (weapon index): the hash of the weapon's model name (+0x57c, through a tail call to
// Com_HashKeyNoCase); weapons 1.. are searched by their index (+4), and only the low byte of the position found is
// kept (so the first weapon is never found); an unknown index other than 0xfefefefe and the level's no weapon
// (0x97a86c) has its warning formatted (not printed). 0 when not found
void Scr_GetWeaponModelHash(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.ecx = R32(0x0095F4D4);
    c.edx = R32(esp0 + 4);
    c.esi = R32(0x0095F4D8);
    c.eax = 0;
    bool found = false;
    if (int32_t(c.ecx) >= 0) {
        do {
            c.edi = R32(c.esi + c.eax * 4);
            if (c.edx == R32(c.edi + 4)) {
                found = true;
                break;
            }
            c.eax++;
        } while (int32_t(c.eax) <= int32_t(c.ecx));
    }
    if (!found) c.eax &= 0xFFFFFF00u;
    c.eax &= 0xFF;
    if (c.eax != 0) {
        c.eax = R32(c.esi + c.eax * 4);
        c.edx = R32(c.eax + 0x57C);
        c.esi = esi0, c.edi = edi0;
        c.esp = esp0;  // a tail call: the callee returns to the caller
        Raw(kHashKeyNoCase, {});
        c.esp = esp0 + 4;
        return;
    }
    c.esp = esp0 - 8;
    if (c.edx != 0xFEFEFEFEu && c.edx != R32(0x0097A86C)) Raw(0x002A93D0, {0x00832550, c.edx});  // va
    c.esi = esi0, c.edi = edi0;
    c.eax = 0;
    c.esp = esp0 + 4;
}

// Scr_LevelNameIndexLookup (name string): the name's text looked up in the level's name map (its +0x18, the map at
// +8; the key passed through the argument slot), and the table entry (+0x14) at the index found, at index 0 when it
// is out of range; 0 when there is no map or the name is not in it
void Scr_LevelNameIndexLookup(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.eax = R32(R32(esp0 + 4));
    c.eax = c.eax != 0 ? c.eax + 6 : 0;
    c.ecx = R32(0x0095F638);
    c.esi = R32(c.ecx + 0x18);
    if (c.esi == 0) {
        c.eax = 0;
    } else {
        c.edx = esp0 + 4;
        c.ebx = c.esi + 8;
        W32(esp0 + 4, c.eax);
        c.esp = esp0 - 8;
        Raw(0x000249A0, {c.edx});  // the map's find (ebx the map; the key's address, ret 4)
        c.ebx = ebx0;
        if (c.eax == 0) {
            c.eax = 0;
        } else {
            c.eax = R32(c.eax);
            if (c.eax >= R32(c.esi + 0x10)) c.eax = 0;
            c.ecx = R32(c.esi + 0x14);
            c.eax = R32(c.ecx + c.eax * 4);
        }
    }
    c.ebx = ebx0, c.esi = esi0;
    c.esp = esp0 + 4;
}

// Scr_GetCvarString (string, cvar name): the string set to the cvar's text (its first 127 characters, through a buffer
// on the stack), or to "" when there is no such cvar
void Scr_GetCvarString(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t buf = esp0 - 0x80;
    c.eax = R32(esp0 + 8);
    c.esp = buf;
    Raw(0x00299710, {c.eax});  // Cvar_FindVar
    if (c.eax == 0) {
        c.ecx = R32(esp0 + 4);
        kernel::G<uint8_t>(buf) = uint8_t(c.eax);
        c.eax = buf;
        Raw(0x0011DD20, {c.eax});  // ScriptString_SetText (ecx the string; ret 4)
    } else {
        c.ecx = R32(c.eax + 4);
        c.edx = buf;
        Raw(0x001EED80, {c.edx, c.ecx, 0x7F});  // strncpy
        c.ecx = R32(esp0 + 4);
        c.eax = buf;
        kernel::G<uint8_t>(buf + 0x7F) = 0;
        Raw(0x0011DD20, {c.eax});
    }
    c.esp = esp0 + 4;
}

// G_EntityCallPathObject (handle, a, b): the entity's object at +0x234, made on first use (0x3c bytes from the small
// heap at 0x95f568, built by 0x2adfe0), called by 0x2b6ea0 with a and b; al 0 for a stale handle
void G_EntityCallPathObject(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.esp = esp0 - 4;
    c.esi = Resolve(c, R32(esp0 + 4));
    if (c.esi == 0) {
        c.eax &= 0xFFFFFF00u;
    } else {
        c.eax = R32(c.esi + 0x234);
        if (c.eax == 0) {
            c.ecx = R32(0x0095F568);
            Raw(0x00044850, {0x3C, 0});  // SmallHeap_Alloc (ecx the heap; ret 8)
            if (c.eax != 0) Raw(0x002ADFE0, {});  // its constructor (eax the object)
            else c.eax = 0;
            W32(c.esi + 0x234, c.eax);
        }
        c.eax = R32(esp0 + 0xC);
        c.ecx = R32(esp0 + 8);
        const uint32_t b = c.eax;
        c.eax = R32(c.esi + 0x234);
        Raw(0x002B6EA0, {c.ecx, b});  // (eax the object; a, b; ret 8)
    }
    c.esi = esi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

// entity, unused, name string on the stack (cdecl)
DECOMP_FUNC(002FB020) { decomp::G_SetEntityHashedName(ctx); }
// the handle on the stack (cdecl)
DECOMP_FUNC(002FB230) { decomp::G_EntityGetScriptObject(ctx); }
// the name on the stack (cdecl)
DECOMP_FUNC(002FB480) { decomp::Scr_NotifyLoaded(ctx); }
// the weapon index on the stack (cdecl)
DECOMP_FUNC(002FBB30) { decomp::Scr_GetWeaponModelHash(ctx); }
// the name string on the stack (cdecl)
DECOMP_FUNC(002FD840) { decomp::Scr_LevelNameIndexLookup(ctx); }
// the string and the cvar name on the stack (cdecl)
DECOMP_FUNC(002FDAB0) { decomp::Scr_GetCvarString(ctx); }
// the handle and two values on the stack (cdecl)
DECOMP_FUNC(002FDB70) { decomp::G_EntityCallPathObject(ctx); }
