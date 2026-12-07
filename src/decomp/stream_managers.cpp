// The zone managers' finds (texture, mesh file, mesh, anim, skeleton): the wrapped manager asked first (its vtable
// slot 2), and when it has none or finds nothing, the streamed zones (0x95f630) searched by the matching Stream_Find
// function, any zone (-1), its last flag false.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them. The game makes its
// false flag by clearing the low byte of the name's argument slot and pushing the slot; that byte is cleared here too.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kStreams = 0x0095F630;  // the streamed zones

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

enum class Kind { Texture, MeshFile, Mesh, Anim, Skel };

// ecx the manager, the name on the stack (ret 4); the name in the register the game keeps it in (esi or ebx) while it
// asks
void ZoneManager_Find(X86Context& c, Kind kind) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    const uint32_t name = kernel::R32(esp0 + 4);
    const bool in_ebx = kind == Kind::MeshFile || kind == Kind::Anim;
    c.eax = kernel::R32(c.ecx + 4);
    if (in_ebx) c.ebx = name;
    else c.esi = name;
    c.esp = esp0 - 4;
    bool found = false;
    if (c.eax != 0) {
        c.ecx = c.eax;
        c.eax = kernel::R32(c.ecx);
        Raw(kernel::R32(c.eax + 8), {name});
        found = c.eax != 0;
    }
    if (!found) {
        c.edx = kernel::R32(kStreams);
        kernel::G<uint8_t>(esp0 + 4) = 0;
        c.ecx = kernel::R32(esp0 + 4);
        const uint32_t flag = c.ecx;
        switch (kind) {
        case Kind::Texture: Raw(0x00290620, {c.edx, 0xFFFFFFFFu, name, 1, flag}); break;   // Stream_FindTexture
        case Kind::MeshFile: Raw(0x00290400, {c.edx, 0xFFFFFFFFu, 1, flag}); break;        // Stream_FindMeshFile (ebx)
        case Kind::Mesh:                                                                    // Stream_FindInZones
            c.eax = (c.eax & 0xFFFFFF00u) | 1;
            c.ecx = name;
            Raw(0x002904B0, {c.edx, 0xFFFFFFFFu, flag});
            break;
        case Kind::Anim: Raw(0x002902A0, {c.edx, 0xFFFFFFFFu, 1, flag}); break;  // Stream_FindAnim (ebx)
        case Kind::Skel:                                                          // Stream_FindSkel
            c.eax = (c.eax & 0xFFFFFF00u) | 1;
            Raw(0x002901F0, {c.edx, 0xFFFFFFFFu, name, flag});
            break;
        }
    }
    c.ebx = ebx0, c.esi = esi0;
    c.esp = esp0 + 8;
}

}  // namespace
}  // namespace decomp

// ZoneTextureManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025B10) { decomp::ZoneManager_Find(ctx, decomp::Kind::Texture); }
// ZoneMeshFileManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025BB0) { decomp::ZoneManager_Find(ctx, decomp::Kind::MeshFile); }
// ZoneMeshManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025C50) { decomp::ZoneManager_Find(ctx, decomp::Kind::Mesh); }
// ZoneAnimManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025E30) { decomp::ZoneManager_Find(ctx, decomp::Kind::Anim); }
// ZoneSkelManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025ED0) { decomp::ZoneManager_Find(ctx, decomp::Kind::Skel); }
