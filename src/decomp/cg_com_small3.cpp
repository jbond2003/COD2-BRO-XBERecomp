// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Turret_FireForUser (002712A0): (turret in EAX, user in ESI): the turret fires for its user.
void Turret_FireForUser(X86Context& c) {
    if (c.esi == 0) goto loc_002712D3;
    c.ecx = R32(c.esi + 0x23Cu);
    if (c.ecx == 0) goto loc_002712D3;
    c.ecx = R32(c.eax + 0x358u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x00270C10, 0x002712BF);
    c.edx = R32(c.esi + 0x23Cu);
    W32(c.edx + 0x464u, 0x2u);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002712D3:
    c.ecx = R32(c.eax + 0x24Cu);
    c.edx = 0u;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2u)));
    c.ecx = R32(c.eax + 0x358u);
    c.edx = c.edx >> 6u;
    c.edx = c.edx & 0x1u;
    Push(c, c.edx);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x00270C10, 0x002712F4);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Turret_FireForUserOrDriver (00271B20): (turret in EAX, user in ECX): Turret_FireForUser for the user, else the
// turret's driver.
void Turret_FireForUserOrDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.ecx;
    if (c.esi != 0) goto loc_00271B54;
    c.edx = R32(c.eax + 0x1A0u);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0xFFFu;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00271B54;
    Push(c, c.edi);
    c.edi = R32(c.ecx * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);
    if (ua != ub) goto loc_00271B54;
    c.esi = R32(c.ecx * 8 + 0x97A968u);
loc_00271B54:
    CallAt(c, 0x002712A0, 0x00271B59);
    c.esi = Pop(c);
    return Ret(c);
}

// G_SpawnFinished (00272760): Q3's G_SpawnFinished-like end of level spawning.
void G_SpawnFinished(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    W32(0x986018u, 0x1u);
    CallAt(c, 0x0021DFC0, 0x00272770);
    CallAt(c, 0x002E9120, 0x00272775);
    c.eax = R32(0x95F534u);
    W32(0x985FE0u, 0x0u);
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x23Cu);
    c.eax = R32(c.edx + 0x98u);
    if (c.eax == 0) {
        c.eax = R32(0x95F638u);
        c.ecx = R32(c.eax + 0x34u);
        c.eax = R32(0x95F6ACu);
        Push(c, c.ecx);
        c.edx = c.esp + 0x4u;
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = 0x83B300u;
        CallAt(c, 0x00241F40, 0x002727B5);
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x4u);
        c.eax = R32(c.edx + 0x23Cu);
        c.ecx = R32(c.esp);
        W32(c.eax + 0x98u, c.ecx);
    }
    c.eax = R32(0x986004u);
    ua = c.eax;
    c.edx = R32(0x98540Cu);
    W32(0x986018u, 0x0u);
    W32(0x985414u, c.edx);
    if (ua != 0) {
        CallAt(c, 0x00250010, 0x002727F1);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// ClientBegin (00272E90): (cdecl handle): Q3's ClientBegin.
void ClientBegin(X86Context& c) {
    c.esp = c.esp - 0x18u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x28u);
    c.esi = c.edi;
    c.esi = c.esi & 0xFFFu;
    c.eax = 0u;
    if (int32_t(c.esi) >= int32_t(0x540u)) goto loc_00272EC3;
    c.edx = R32(c.esi * 8 + 0x97A96Cu);
    c.ecx = c.edi;
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00272EC3;
    c.eax = R32(c.esi * 8 + 0x97A968u);
loc_00272EC3:
    c.edx = R32(c.eax + 0x23Cu);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    c.eax = c.esp + 0x1Cu;
    W32(c.edx + 0x520u, 0x2u);
    CallAt(c, 0x0025B6B0, 0x00272EE1);
    c.esp = c.esp + 0x4u;
    c.ebx = 0u;
    if (int32_t(c.esi) >= int32_t(0x540u)) goto loc_00272F03;
    c.eax = R32(c.esi * 8 + 0x97A96Cu);
    c.edi = c.edi >> 12u;
    if (c.edi != c.eax) goto loc_00272F03;
    c.ebx = R32(c.esi * 8 + 0x97A968u);
loc_00272F03:
    c.eax = c.esp + 0xCu;
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x00272800, 0x00272F10);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// CG_Error (00277630): Com_Error (ERR_DROP) with the formatted text.
void CG_Error(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.esp = c.esp - 0x400u;
    c.eax = c.esp + 0x408u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    CallAt(c, 0x001EEA95, 0x0027764D);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x00277659);
    c.esp = c.esp + 0x414u;
    return Ret(c);
}

// CL_GetConfigStringText (0027AB20): (index in EAX; called from 0x0032fd80): cl.configstrings[index]'s text (+6),
// null outside 0-0x3ff or for an unset string.
void CL_GetConfigStringText(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_0027AB3A;
    if (int32_t(c.eax) >= int32_t(0x400u)) goto loc_0027AB3A;
    c.eax = R32(c.eax * 4 + 0x9606B8u);
    if (c.eax == 0) goto loc_0027AB3A;
    c.eax = c.eax + 0x6u;
    return Ret(c);
loc_0027AB3A:
    c.eax = 0u;
    return Ret(c);
}

// ZoneGraph_SetViewPosition (0028BBD0): (position in EAX, graph in ECX): the 16 bytes at +0x1a0 (Stream_ParseZbb's
// copy, not inlined).
void ZoneGraph_SetViewPosition(X86Context& c) {
    c.edx = R32(c.eax);
    c.ecx = c.ecx + 0x1A0u;
    W32(c.ecx, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.ecx + 0x4u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.ecx + 0x8u, c.edx);
    c.eax = R32(c.eax + 0xCu);
    W32(c.ecx + 0xCu, c.eax);
    return Ret(c);
}

// FS_ShutdownPackBuffers (0028BC10): File_ShutdownDevices, then the file system memory pointer (0x0095f63c)
// cleared.
void FS_ShutdownPackBuffers(X86Context& c) {
    CallAt(c, 0x000C9910, 0x0028BC15);
    W32(0x95F63Cu, 0x0u);
    return Ret(c);
}

// Nfl_PrintWarning (0028BC20): / 0x0028bc30 (text in EAX): printf "NFL WARNING: %s\n" / "NFL ERROR: %s\n".
void Nfl_PrintWarning(X86Context& c) {
    Push(c, c.eax);
    Push(c, 0x83832Cu);
    CallAt(c, 0x001EFC4D, 0x0028BC2B);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Nfl_PrintError (0028BC30)
void Nfl_PrintError(X86Context& c) {
    Push(c, c.eax);
    Push(c, 0x838340u);
    CallAt(c, 0x001EFC4D, 0x0028BC3B);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// ZoneManagers_OnZoneRemoved (0028BE10): (ZoneManagers vtable slot 1): the current entry +0x58 cleared when its
// zone (+8) is `zone`.
void ZoneManagers_OnZoneRemoved(X86Context& c) {
    c.eax = R32(c.ecx + 0x58u);
    if (c.eax == 0) goto loc_0028BE27;
    c.eax = R32(c.eax + 0x8u);
    if (c.eax != R32(c.esp + 0x4u)) goto loc_0028BE27;
    W32(c.ecx + 0x58u, 0x0u);
loc_0028BE27:
    return Ret(c, 0x4);
}

// Cmd_PakRender_f (0028CD40)
void Cmd_PakRender_f(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax);
    c.ecx = ~c.ecx;
    c.ecx = c.ecx ^ c.edx;
    c.ecx = c.ecx & 0x1u;
    c.edx = c.edx ^ c.ecx;
    W32(c.eax, c.edx);
    return Ret(c);
}

// Stream_AddClipSetToZone (0028E6E0)
void Stream_AddClipSetToZone(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esi;
    CallAt(c, 0x0008EE40, 0x0028E6EB);
    c.ecx = R32(0x95F638u);
    c.eax = R32(c.ecx + 0x374u);
    if (c.eax == 0) {
        c.ecx = c.ecx | 0xFFFFFFFFu;
        goto loc_0028E718;
    }
    c.eax = R32(c.ecx + 0x374u);
    c.eax = c.eax - 1u;
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);
    c.edx = c.edx - 1u;
    c.eax = c.eax & c.edx;
    c.ecx = R32(c.ecx + c.eax * 4 + 0x378u);
loc_0028E718:
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.edi);
    c.edi = R32(c.eax + c.ecx * 4 + 0x5Cu);
    c.ecx = R32(c.esi + 0x10u);
    c.eax = c.esi + 0x14u;
    CallAt(c, 0x000250B0, 0x0028E72C);
    c.ecx = R32(c.eax);
    W32(c.eax, c.esi);
    c.eax = c.ecx;
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// Stream_FindSkel (002901F0)
void Stream_FindSkel(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x98u);
    Push(c, c.esi);
    return Jump(c, 0x00290200);
}

// Stream_FindAnim (002902A0): an anim found by name (ebx) in the streamed zones: 0 while the flag at 0x0095f636 is
// set; otherwise the zones listed into a frame array (0x0028FF70 when the third argument is set and 0x0095f638 is,
// else 0x0028FB10), then each zone's +0x5c map searched (0x00290300 on, see below); 0 when none has it.
void Stream_FindAnim(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F636u)));
    c.esp = c.esp - 0x84u;
    if ((c.eax & 0xFF) != 0) {
        c.eax = 0u;
        c.esp = c.esp + 0x84u;
        return Ret(c, 0x10);
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));
    Push(c, c.ebp);
    c.ebp = 0u;
    ua = (c.eax & 0xFF);
    Push(c, c.esi);
    W32(c.esp + 0x8u, c.ebp);
    if (ua != 0) {
        c.eax = R32(0x95F638u);
        if (c.eax == 0) goto loc_002902F6;
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x0028FF70, 0x002902E0);
        goto loc_002902F2;
    }
    c.edx = R32(c.esp + 0x94u);
    c.esi = c.esp + 0x8u;
    CallAt(c, 0x0028FB10, 0x002902F2);
loc_002902F2:
    c.ebp = R32(c.esp + 0x8u);
loc_002902F6:
    c.esi = 0u;
    ua = c.ebp;
    Push(c, c.edi);
    // 002902FD lea ecx, [ecx] (a no-op): with zones found the game runs on into the search over them, a function
    // the recomp made of 0x290300 (it returns from this frame)
    if (int32_t(ua) > 0) return Jump(c, 0x00290300);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c, 0x10);
}

// Stream_LoadIfl (00290E10)
void Stream_LoadIfl(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, 0x3u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290860, 0x00290E2B);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Stream_LoadDdsmp (00290E30): Ddsmp / 0x00290e50 Dds = Stream_LoadTexture kind 3 / 1 / 0; 0x0028fc60 Fdf =
// Stream_RegisterFont; 0x0028ee00 Stb = StringTable_Load(0x0095f5d8, data, zone); 0x0028ee20 Db / 0x0028ee50 Ib /
// 0x0028ee80 Bmips: the pack ...
void Stream_LoadDdsmp(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290860, 0x00290E4B);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Stream_LoadDds (00290E50)
void Stream_LoadDds(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0xCu);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290860, 0x00290E6B);
    c.esp = c.esp + 0x10u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Stream_LoadBpe (002911C0)
void Stream_LoadBpe(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x20u);
    if (c.edi != 0xFFFFFFFFu) {
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));
        Push(c, c.esi);
        c.esi = R32(0x95F638u);
        W8(0x95F5D1u, uint8_t(0x0u));
        W8(0x95F5D0u, uint8_t(0x1u));
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));
        CallAt(c, 0x0028F6C0, 0x002911F1);
        c.esi = Pop(c);
    }
    c.eax = R32(c.esp + 0x14u);
    c.ecx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x20u);
    c.ebx = c.edi;
    CallAt(c, 0x00291140, 0x0029120D);
    ua = c.edi; ub = 0xFFFFFFFFu;
    c.edi = Pop(c);
    c.ebx = Pop(c);
    if (ua != ub) {
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));
        W8(0x95F5D0u, uint8_t((c.edx & 0xFF)));
        c.edx = R32(0x95F638u);
        W8(0x95F5D1u, uint8_t(0x0u));
        c.esp = c.esp + 0x8u;
        return Jump(c, 0x0028C690);
    }
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Stream_UnloadZoneNow (00291330): (record in EAX): the unload at once (cancelled when loading, cell meshes
// released, managers notified, resources and memory freed).
void Stream_UnloadZoneNow(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    if (R32(c.ebx + 0xDCu) == 0x1u) {
        Push(c, c.ebx);
        CallAt(c, 0x0028F2F0, 0x00291342);
    }
    c.eax = R32(c.ebx + 0x74u);
    c.ecx = R32(0x95F640u);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.ebx + 0xE0u, 0x4u);
    W32(c.ebx + 0xDCu, 0x2u);
    CallAt(c, 0x00290FE0, 0x00291366);
    Push(c, c.ebx);
    CallAt(c, 0x00290F00, 0x0029136C);
    CallAt(c, 0x00290E70, 0x00291371);
    Push(c, c.ebx);
    CallAt(c, 0x0028F1A0, 0x00291377);
    c.ebx = Pop(c);
    return Ret(c);
}

// StreamRequest_OpenFile (00291EB0): (record in ESI): the file (name +8) opened (File_OpenReadEx, handle +0x50,
// size +0x4c) with 0x0095f610 set meanwhile; on failure +0x84/+0xdc = 0; else its read queued (File_QueueRequestEx
// into the shared buffer ...
void StreamRequest_OpenFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F608u);
    Push(c, c.ebx);
    c.ecx = c.esi + 0x4Cu;
    Push(c, c.ecx);
    c.edx = c.esi + 0x8u;
    W32(c.esi + 0x84u, c.eax);
    c.eax = R32(0x95F6F4u);
    Push(c, c.edx);
    Push(c, c.eax);
    W8(0x95F610u, uint8_t(0x1u));
    CallAt(c, 0x000C9D60, 0x00291ED6);
    c.esp = c.esp + 0xCu;
    c.ebx = 0u;
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x50u, c.eax);
    if (ua == ub) {
        W32(c.esi + 0x84u, c.ebx);
        W32(c.esi + 0xDCu, c.ebx);
        W8(0x95F610u, uint8_t((c.ebx & 0xFF)));
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(0x95F60Cu);
    c.edx = R32(c.esi + 0x84u);
    Push(c, 0x291940u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.ebx);
    Push(c, c.eax);
    CallAt(c, 0x000CAE70, 0x00291F11);
    Push(c, c.ebx);
    Push(c, c.eax);
    W32(c.esi + 0x88u, c.eax);
    CallAt(c, 0x000C9DF0, 0x00291F1E);
    c.xmm[0] = X86Xmm{};
    W32(0x95F738u, c.ebx);
    c.esp = c.esp + 0x1Cu;
    W32(0x95F740u, c.xmm[0].u[0]);
    W32(c.esi + 0xE0u, c.ebx);
    c.ebx = Pop(c);
    return Ret(c);
}

// Stream_UpdateRequest (00292C00)
void Stream_UpdateRequest(X86Context& c) {
    c.ecx = R32(c.eax + 0xDCu);
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) {
        c.ecx = c.ecx - 1u;
        if (c.ecx != 0) goto loc_00292C17;
        return Jump(c, 0x00290F70);
    }
    Push(c, c.eax);
    CallAt(c, 0x002926C0, 0x00292C17);
loc_00292C17:
    return Ret(c);
}

// HeapAllocator_Free (00293020): (HeapAllocator vtable slot 2; the second argument unused): Heap_FreeIn(the heap
// at +8, mem).
void HeapAllocator_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.ecx = c.ecx + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x00042710, 0x0029302E);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x8);
}

// HeapAllocator_Alloc (00293040): (vtable 0x008376c4 +0x04, ret 4): null when +0x490 + size exceeds 1 MB, else
// Heap_AllocAligned(16, size) in the allocator's heap (+8 made current, the previous one restored).
void HeapAllocator_Alloc(X86Context& c) {
    c.eax = R32(c.ecx + 0x490u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = c.eax + c.edi;
    if (c.eax > 0x100000u) {
        c.eax = 0u;
        c.edi = Pop(c);
        return Ret(c, 0x4);
    }
    c.ecx = c.ecx + 0x8u;
    Push(c, c.esi);
    Push(c, c.ecx);
    CallAt(c, 0x00042CA0, 0x00293064);
    Push(c, c.edi);
    Push(c, 0x10u);
    c.esi = c.eax;
    CallAt(c, 0x00042AF0, 0x0029306E);
    Push(c, c.esi);
    c.edi = c.eax;
    CallAt(c, 0x00042CA0, 0x00293076);
    c.esp = c.esp + 0x10u;
    c.esi = Pop(c);
    c.eax = c.edi;
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// FxParticleComponent_StopAfter (00293120): / 0x00293150 (slot 7): flags +0x2a |= 3 and both timers (+0x18, +0x1c)
// = delay; the particle one also stops its system (definition +0x2c, system +4).
void FxParticleComponent_StopAfter(X86Context& c) {
    W8(c.ecx + 0x2Au, uint8_t(uint32_t(R8(c.ecx + 0x2Au)) | 0x3u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0x2Cu);
    if (c.ecx == 0) goto loc_00293147;
    c.ecx = R32(c.ecx + 0x4u);
    if (c.ecx == 0) goto loc_00293147;
    CallAt(c, 0x00094800, 0x00293147);
loc_00293147:
    return Ret(c, 0x4);
}

// FxSoundComponent_StopAfter (00293150)
void FxSoundComponent_StopAfter(X86Context& c) {
    W8(c.ecx + 0x2Au, uint8_t(uint32_t(R8(c.ecx + 0x2Au)) | 0x3u));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);
    return Ret(c, 0x4);
}

// FxComponentB_ClearSlot (00293530)
void FxComponentB_ClearSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);
    return Ret(c, 0x4);
}

// SCR_RedrawFrontBuffer (00293720): the front buffer redrawn as a 640x480 quad (an empty frame first, then one
// with clear flags 0xf3).
void SCR_RedrawFrontBuffer(X86Context& c) {
    c.eax = c.esp - 0x64u;
    c.esp = c.esp - 0x64u;
    Push(c, c.eax);
    CallAt(c, 0x0005DDB0, 0x0029372D);
    CallAt(c, 0x00064690, 0x00293732);
    Push(c, 0x0u);
    CallAt(c, 0x0005E430, 0x00293739);
    CallAt(c, 0x00064EC0, 0x0029373E);
    CallAt(c, 0x00064660, 0x00293743);
    CallAt(c, 0x0006AAB0, 0x00293748);
    Push(c, c.eax);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    CallAt(c, 0x0005DE20, 0x00293753);
    Push(c, 0x43F00000u);
    Push(c, 0x44200000u);
    Push(c, 0x0u);
    c.edx = c.esp + 0x1Cu;
    Push(c, 0x0u);
    Push(c, c.edx);
    CallAt(c, 0x0005DED0, 0x0029376B);
    CallAt(c, 0x00064690, 0x00293770);
    Push(c, 0xF3u);
    CallAt(c, 0x0005E430, 0x0029377A);
    c.eax = c.esp + 0x28u;
    Push(c, c.eax);
    CallAt(c, 0x0005E270, 0x00293784);
    CallAt(c, 0x00064EC0, 0x00293789);
    CallAt(c, 0x00064660, 0x0029378E);
    c.esp = c.esp + 0x90u;
    return Ret(c);
}

// FS_Flush (00295BF0): (f in EAX): fflush of the handle's FILE.
void FS_Flush(X86Context& c) {
    c.eax = c.eax + c.eax * 8;
    c.eax = c.eax << 5u;
    c.ecx = R32(c.eax + 0x9477A0u);
    Push(c, c.ecx);
    CallAt(c, 0x001EFEFE, 0x00295C02);
    c.ecx = Pop(c);
    return Ret(c);
}

// MemHook_FreeIndirect (002968E0)
void MemHook_FreeIndirect(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax);
    W32(c.esp + 0x4u, c.ecx);
    return Jump(c, 0x000428D0);
}

// FxParticleComponent_SetValue (00296940): (FxParticleComponent vtable slot 9): +0x14 = value, also +8 of the
// object at +0x2c when set.
void FxParticleComponent_SetValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    W32(c.ecx + 0x14u, c.eax);
    c.ecx = R32(c.ecx + 0x2Cu);
    if (c.ecx != 0) {
        W32(c.ecx + 0x8u, c.eax);
    }
    return Ret(c, 0x4);
}

// FS_filelength (00298000): (f in EAX): the zip entry's uncompressed size (unz +0x44), else ftell at the end
// (position restored).
void FS_filelength(X86Context& c) {
    c.eax = c.eax + c.eax * 8;
    c.eax = c.eax << 5u;
    c.ecx = R32(c.eax + 0x9477B8u);
    if (c.ecx != 0) {
        c.eax = R32(c.eax + 0x9477A0u);
        c.eax = R32(c.eax + 0x44u);
        return Ret(c);
    }
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x9477A0u);
    Push(c, c.edi);
    Push(c, c.esi);
    CallAt(c, 0x001F062B, 0x00298029);
    Push(c, 0x2u);
    Push(c, 0x0u);
    Push(c, c.esi);
    c.edi = c.eax;
    CallAt(c, 0x001F06FB, 0x00298035);
    Push(c, c.esi);
    CallAt(c, 0x001F062B, 0x0029803B);
    Push(c, 0x0u);
    Push(c, c.edi);
    Push(c, c.esi);
    c.ebx = c.eax;
    CallAt(c, 0x001F06FB, 0x00298046);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c);
}

// Scr_LinkEntityWaitList (002980F0): (list in EAX, entity in ECX): a new entity wait list for the entity, appended
// to the global list; returns it.
void Scr_LinkEntityWaitList(X86Context& c) {
    W32(c.eax, 0x0u);
    W32(c.eax + 0x4u, 0x0u);
    c.edx = R32(c.ecx + 0x224u);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0x14u, 0x0u);
    W32(c.eax + 0xCu, 0x0u);
    c.ecx = c.eax + 0x14u;
    W32(c.eax + 0x10u, c.ecx);
    c.edx = c.eax + 0x10u;
    W32(c.eax + 0x18u, c.edx);
    W32(c.eax + 0x24u, 0x0u);
    W32(c.eax + 0x1Cu, 0x0u);
    c.ecx = c.eax + 0x24u;
    W32(c.eax + 0x20u, c.ecx);
    c.edx = c.eax + 0x20u;
    W32(c.eax + 0x28u, c.edx);
    W32(c.eax, 0x8DDA90u);
    c.ecx = R32(0x8DDA94u);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(0x8DDA94u);
    W32(c.edx, c.eax);
    c.ecx = R32(0x8DDA88u);
    c.ecx = c.ecx + 1u;
    W32(0x8DDA94u, c.eax);
    W32(0x8DDA88u, c.ecx);
    return Ret(c);
}

// FxSoundComponent_IsBusy (002986E0)
void FxSoundComponent_IsBusy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);
    if ((ua & ub) == 0) goto loc_0029874B;
    c.ecx = R32(c.ecx + 0x64u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029874B;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.edx = c.ecx;
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_0029874B;
    c.edx = R32(c.eax * 8 + 0x962860u);
    if (c.edx == 0) goto loc_0029874B;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029873B;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0029873B;
    c.esi = R32(c.eax * 8 + 0x962860u);
loc_0029873B:
    CallAt(c, 0x002B6C80, 0x00298740);
    if ((c.eax & 0xFF) == 0) goto loc_0029874B;
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_0029874B:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// FxSoundComponent_IsState3 (00298750): (sound vtable +0x28): 1 without a live channel, 0 without a voice, else
// voice state 3.
void FxSoundComponent_IsState3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x64u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    ua = c.eax; ub = 0x200u;
    Push(c, c.esi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002987BE;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.edx = c.ecx;
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_002987BE;
    c.eax = R32(c.eax * 8 + 0x962860u);
    if (c.eax == 0) goto loc_002987BE;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002987A2;
    c.esi = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_002987A2;
    c.edx = R32(c.eax * 8 + 0x962860u);
loc_002987A2:
    c.edx = R32(c.edx);
    if (c.edx == 0xFFFFFFFFu) {
        SetLow8(c.eax, 0u);
        c.esi = Pop(c);
        return Ret(c);
    }
    Push(c, c.edx);
    CallAt(c, 0x000C4400, 0x002987B3);
    c.esp = c.esp + 0x4u;
    SetLow8(c.eax, (c.eax == 0x3u) ? 1u : 0u);
    c.esi = Pop(c);
    return Ret(c);
loc_002987BE:
    SetLow8(c.eax, 0x1u);
    c.esi = Pop(c);
    return Ret(c);
}

// SCR_UpdateLoadingIconForced (00299780)
void SCR_UpdateLoadingIconForced(X86Context& c) {
    Push(c, c.ebx);
    SetLow8(c.ebx, 0x1u);
    CallAt(c, 0x00298170, 0x00299788);
    c.ebx = Pop(c);
    return Ret(c);
}

// FxShakeRumbleComponent_ScaleParam (0029AED0): (slot 2): the rumble's (+0x60) scale, when it has one.
void FxShakeRumbleComponent_ScaleParam(X86Context& c) {
    c.eax = R32(c.ecx + 0x60u);
    if (c.eax != 0) {
        c.edx = R32(0x95F5C4u);
        LoadSS(c, 0, R32(c.esp + 0x8u));
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029AEE9);
    }
    return Ret(c, 0x8);
}

// FxShakeRumbleComponent_IsDone (0029AEF0): (shake/rumble): not done while its sound (+0x64) has +0x3c or its
// rumble (+0x60) is active.
void FxShakeRumbleComponent_IsDone(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0029AF23;
    c.eax = R32(c.ecx + 0x64u);
    if (c.eax != 0) {
        c.edx = R32(c.eax + 0x3Cu);
        if (c.edx != 0) goto loc_0029AF20;
    }
    c.ecx = R32(c.ecx + 0x60u);
    c.edx = R32(0x95F5C4u);
    Push(c, c.ecx);
    CallAt(c, 0x00298C50, 0x0029AF16);
    if ((c.eax & 0xFF) != 0) goto loc_0029AF20;
    c.eax = 0x1u;
    return Ret(c);
loc_0029AF20:
    c.eax = 0u;
    return Ret(c);
loc_0029AF23:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Com_Shutdown (0029C5B0): Q3's Com_Shutdown - the ring flag and name cleared, logfile and com_journalFile closed.
void Com_Shutdown(X86Context& c) {
    c.eax = R32(0x95F590u);
    if (c.eax != 0) {
        W32(0x95F590u, 0x0u);
    }
    c.eax = R32(0x965CE8u);
    if (c.eax == 0) goto loc_0029C5E0;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_0029C5E0;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029C5E0;
    c.ecx = 0x965CE8u;
    CallAt(c, 0x0011D660, 0x0029C5E0);
loc_0029C5E0:
    c.eax = R32(0x9476FCu);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x00297D70, 0x0029C5EF);
        c.esp = c.esp + 0x4u;
        W32(0x9476FCu, 0x0u);
    }
    c.eax = R32(0x93FCE0u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x00297D70, 0x0029C60B);
        c.esp = c.esp + 0x4u;
        W32(0x93FCE0u, 0x0u);
    }
    return Ret(c);
}

// FS_FileExists (0029D4A0): (pointer table 0x002f115b only): 1 when fopen(homepath/gamedir/name, "rb") succeeds.
void FS_FileExists(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.edx = R32(0x947798u);
    c.esp = c.esp - 0x80u;
    Push(c, 0x0u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.edx + 0x4u);
    c.eax = 0x93FC30u;
    CallAt(c, 0x00297EF0, 0x0029D4C5);
    c.eax = c.esp + 0xCu;
    Push(c, 0x838080u);
    Push(c, c.eax);
    CallAt(c, 0x001EFFB3, 0x0029D4D4);
    c.esp = c.esp + 0x14u;
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x001F0790, 0x0029D4E1);
        c.esp = c.esp + 0x4u;
        c.eax = 0x1u;
        c.esp = c.esp + 0x80u;
        return Ret(c);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x80u;
    return Ret(c);
}

// FxSoundComponent_Stop (0029D6E0): (sound vtable +0x10): S_StopChannel on the handle's (+0x64) live channel.
void FxSoundComponent_Stop(X86Context& c) {
    c.ecx = R32(c.ecx + 0x64u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029D738;
    c.edx = c.ecx;
    Push(c, c.edi);
    c.edi = R32(c.eax * 8 + 0x962864u);
    c.edx = c.edx >> 12u;
    if (c.edx != c.edi) goto loc_0029D737;
    c.eax = R32(c.eax * 8 + 0x962860u);
    if (c.eax == 0) goto loc_0029D737;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029D732;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0029D732;
    c.edi = R32(c.eax * 8 + 0x962860u);
loc_0029D732:
    CallAt(c, 0x002C3400, 0x0029D737);
loc_0029D737:
    c.edi = Pop(c);
loc_0029D738:
    return Ret(c);
}

// Cvar_SetFromCvar_f (0029E380): "setfromcvar <name> <cvar>" (exactly two arguments): Cvar_Set2(name, the other
// cvar's value or "", 0).
void Cvar_SetFromCvar_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) != 0x3u) goto loc_0029E3C5;
    c.eax = R32(0x92DF98u);
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029E394);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        c.eax = 0x82DFEBu;
        goto loc_0029E3A5;
    }
    c.eax = R32(c.eax + 0x4u);
loc_0029E3A5:
    ua = R32(0x934248u); ub = 0x1u;
    c.ecx = 0x82DFEBu;
    if (ua > ub) {
        c.ecx = R32(0x92DF94u);
    }
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x0029E3C2);
    c.esp = c.esp + 0xCu;
loc_0029E3C5:
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002712A0) { decomp::Turret_FireForUser(ctx); }
DECOMP_FUNC(00271B20) { decomp::Turret_FireForUserOrDriver(ctx); }
DECOMP_FUNC(00272760) { decomp::G_SpawnFinished(ctx); }
DECOMP_FUNC(00272E90) { decomp::ClientBegin(ctx); }
DECOMP_FUNC(00277630) { decomp::CG_Error(ctx); }
DECOMP_FUNC(0027AB20) { decomp::CL_GetConfigStringText(ctx); }
DECOMP_FUNC(0028BBD0) { decomp::ZoneGraph_SetViewPosition(ctx); }
DECOMP_FUNC(0028BC10) { decomp::FS_ShutdownPackBuffers(ctx); }
DECOMP_FUNC(0028BC20) { decomp::Nfl_PrintWarning(ctx); }
DECOMP_FUNC(0028BC30) { decomp::Nfl_PrintError(ctx); }
DECOMP_FUNC(0028BE10) { decomp::ZoneManagers_OnZoneRemoved(ctx); }
DECOMP_FUNC(0028CD40) { decomp::Cmd_PakRender_f(ctx); }
DECOMP_FUNC(0028E6E0) { decomp::Stream_AddClipSetToZone(ctx); }
DECOMP_FUNC(002901F0) { decomp::Stream_FindSkel(ctx); }
DECOMP_FUNC(002902A0) { decomp::Stream_FindAnim(ctx); }
DECOMP_FUNC(00290E10) { decomp::Stream_LoadIfl(ctx); }
DECOMP_FUNC(00290E30) { decomp::Stream_LoadDdsmp(ctx); }
DECOMP_FUNC(00290E50) { decomp::Stream_LoadDds(ctx); }
DECOMP_FUNC(002911C0) { decomp::Stream_LoadBpe(ctx); }
DECOMP_FUNC(00291330) { decomp::Stream_UnloadZoneNow(ctx); }
DECOMP_FUNC(00291EB0) { decomp::StreamRequest_OpenFile(ctx); }
DECOMP_FUNC(00292C00) { decomp::Stream_UpdateRequest(ctx); }
DECOMP_FUNC(00293020) { decomp::HeapAllocator_Free(ctx); }
DECOMP_FUNC(00293040) { decomp::HeapAllocator_Alloc(ctx); }
DECOMP_FUNC(00293120) { decomp::FxParticleComponent_StopAfter(ctx); }
DECOMP_FUNC(00293150) { decomp::FxSoundComponent_StopAfter(ctx); }
DECOMP_FUNC(00293530) { decomp::FxComponentB_ClearSlot(ctx); }
DECOMP_FUNC(00293720) { decomp::SCR_RedrawFrontBuffer(ctx); }
DECOMP_FUNC(00295BF0) { decomp::FS_Flush(ctx); }
DECOMP_FUNC(002968E0) { decomp::MemHook_FreeIndirect(ctx); }
DECOMP_FUNC(00296940) { decomp::FxParticleComponent_SetValue(ctx); }
DECOMP_FUNC(00298000) { decomp::FS_filelength(ctx); }
DECOMP_FUNC(002980F0) { decomp::Scr_LinkEntityWaitList(ctx); }
DECOMP_FUNC(002986E0) { decomp::FxSoundComponent_IsBusy(ctx); }
DECOMP_FUNC(00298750) { decomp::FxSoundComponent_IsState3(ctx); }
DECOMP_FUNC(00299780) { decomp::SCR_UpdateLoadingIconForced(ctx); }
DECOMP_FUNC(0029AED0) { decomp::FxShakeRumbleComponent_ScaleParam(ctx); }
DECOMP_FUNC(0029AEF0) { decomp::FxShakeRumbleComponent_IsDone(ctx); }
DECOMP_FUNC(0029C5B0) { decomp::Com_Shutdown(ctx); }
DECOMP_FUNC(0029D4A0) { decomp::FS_FileExists(ctx); }
DECOMP_FUNC(0029D6E0) { decomp::FxSoundComponent_Stop(ctx); }
DECOMP_FUNC(0029E380) { decomp::Cvar_SetFromCvar_f(ctx); }
