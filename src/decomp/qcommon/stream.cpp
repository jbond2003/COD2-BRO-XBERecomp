// qcommon / stream: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#undef MANAGER_DELETING_DTOR
#include <bit>

// ---- from cg_com_small3.cpp ----
// Small client game, view, rumble, cvar, string and common helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/cg_com_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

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
}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// ZoneGraph_SetViewPosition (0028BBD0): (position in EAX, graph in ECX): the 16 bytes at +0x1a0 (Stream_ParseZbb's
// copy, not inlined).
static void ZoneGraph_SetViewPosition(X86Context& c) {
    c.edx = R32(c.eax);  // 0028BBD0 mov edx, [eax]
    c.ecx = c.ecx + 0x1A0u;  // 0028BBD2 add ecx, 0x1A0
    W32(c.ecx, c.edx);  // 0028BBD8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0028BBDA mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0028BBDD mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0028BBE0 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0028BBE3 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0028BBE6 mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0028BBE9 mov [ecx+0x0C], eax
    return Ret(c);  // 0028BBEC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BBD0) { decomp::exact::ZoneGraph_SetViewPosition(ctx); }
namespace decomp::exact {
// ZoneManagers_OnZoneRemoved (0028BE10): (ZoneManagers vtable slot 1): the current entry +0x58 cleared when its
// zone (+8) is `zone`.
static void ZoneManagers_OnZoneRemoved(X86Context& c) {
    c.eax = R32(c.ecx + 0x58u);  // 0028BE10 mov eax, [ecx+0x58]
    if (c.eax == 0) goto loc_0028BE27;  // 0028BE15 jz 0x0028BE27
    c.eax = R32(c.eax + 0x8u);  // 0028BE17 mov eax, [eax+0x08]
    if (c.eax != R32(c.esp + 0x4u)) goto loc_0028BE27;  // 0028BE1E jnz 0x0028BE27
    W32(c.ecx + 0x58u, 0x0u);  // 0028BE20 mov dword ptr [ecx+0x58], 0x00
loc_0028BE27:
    return Ret(c, 0x4);  // 0028BE27 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE10) { decomp::exact::ZoneManagers_OnZoneRemoved(ctx); }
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

// ---- from cg_small5.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// Stream_IsLoadedRequest (0028BCB0): 1 when the request's id (+0x20) is edx and its state (+0x10) 1, else 0 (in:
// EAX, EDX)
static void Stream_IsLoadedRequest(X86Context& c) {
    c.ecx = R32(c.eax + 0x20u);  // 0028BCB0 mov ecx, [eax+0x20]
    if (c.ecx != c.edx) goto loc_0028BCC3;  // 0028BCB5 jnz 0x0028BCC3
    if (R32(c.eax + 0x10u) != 0x1u) goto loc_0028BCC3;  // 0028BCBB jnz 0x0028BCC3
    c.eax = 0x1u;  // 0028BCBD mov eax, 0x01
    return Ret(c);  // 0028BCC2 ret
loc_0028BCC3:
    c.eax = 0u;  // 0028BCC3 xor eax, eax
    return Ret(c);  // 0028BCC5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BCB0) { decomp::exact::Stream_IsLoadedRequest(ctx); }
namespace decomp::exact {
// Stream_IsIdleRequest (0028BCD0): 1 when the request's id (+0x20) is edx and its state (+0x10) 0, else 0 (in: EAX,
// EDX)
static void Stream_IsIdleRequest(X86Context& c) {
    c.ecx = R32(c.eax + 0x20u);  // 0028BCD0 mov ecx, [eax+0x20]
    if (c.ecx != c.edx) goto loc_0028BCE4;  // 0028BCD5 jnz 0x0028BCE4
    c.ecx = R32(c.eax + 0x10u);  // 0028BCD7 mov ecx, [eax+0x10]
    if (c.ecx != 0) goto loc_0028BCE4;  // 0028BCDC jnz 0x0028BCE4
    c.eax = 0x1u;  // 0028BCDE mov eax, 0x01
    return Ret(c);  // 0028BCE3 ret
loc_0028BCE4:
    c.eax = 0u;  // 0028BCE4 xor eax, eax
    return Ret(c);  // 0028BCE6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BCD0) { decomp::exact::Stream_IsIdleRequest(ctx); }

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_LoadStb (0028EE00): a string table (.stb) loaded from the stream
void Stream_LoadStb(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0x8u);
    c.edx = R32(0x95F5D8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002963F0, 0x0028EE16);
    return Ret(c);
}

// Zone_FindAssetByName (00298490): (EAX zone index or -1, ECX name hash): the zone's asset of that hash, its loaded
// data (+0x8) or else its default (+0xC); 0 when not found (in: ECX, EAX)
void Zone_FindAssetByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);
    if (ua != ub) {
        c.edx = R32(0x95F5D8u);
        Push(c, c.esi);
        c.esi = R32(c.edx + c.eax * 4 + 0x4u);
        if (c.esi == 0) goto loc_002984E4;
        c.eax = c.esp + 0x8u;
        Push(c, c.eax);
        c.ecx = c.esi + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x000231F0, 0x002984BA);
        if (c.eax == 0) goto loc_002984E4;
        c.eax = R32(c.eax);
        if (c.eax >= R32(c.esi + 0x10u)) {
            c.eax = 0u;
        }
        c.edx = R32(c.esi + 0x14u);
        c.ecx = R32(c.edx + c.eax * 4);
        if (c.ecx == 0) goto loc_002984E4;
        c.eax = R32(c.ecx + 0x8u);
        if (c.eax != 0) goto loc_002984E6;
        c.eax = R32(c.ecx + 0xCu);
        c.esi = Pop(c);
        c.edi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = c.edi;
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002984E4:
    c.eax = c.edi;
loc_002984E6:
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Zone_FindAssetByHash (0029AD80): (EAX hash): the asset found in any zone, its loaded data (+0x8) or else its
// default (+0xC); 0 when not found (in: EAX)
void Zone_FindAssetByHash(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(0x95F5D8u);
    c.esi = 0u;
    CallAt(c, 0x002984F0, 0x0029AD8E);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x8u);
        if (c.ecx == 0) {
            c.eax = R32(c.eax + 0xCu);
            c.esi = Pop(c);
            return Ret(c);
        }
        c.eax = c.ecx;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// SP_worldspawn (002C5E30): spawn of worldspawn: the level's config strings and cvars set, its script strings and
// hashes (in: EAX)
void SP_worldspawn(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x83366Cu);
    Push(c, 0x2u);
    c.esi = c.eax;
    CallAt(c, 0x002BFD80, 0x002C5E40);
    c.eax = R32(c.esi + 0xE0u);
    Push(c, c.eax);
    Push(c, 0x3u);
    CallAt(c, 0x002BFD80, 0x002C5E4E);
    c.ecx = R32(c.esi + 0xE4u);
    Push(c, c.ecx);
    Push(c, 0x4u);
    CallAt(c, 0x002BFD80, 0x002C5E5C);
    c.eax = R32(c.esi + 0xE8u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.eax = 0x833668u;
    }
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x83365Cu);
    CallAt(c, 0x0029C030, 0x002C5E7B);
    c.esi = R32(c.esi + 0xECu);
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) {
        c.esi = 0x82E098u;
    }
    Push(c, c.esi);
    Push(c, 0xBu);
    CallAt(c, 0x002BFD80, 0x002C5E95);
    c.edx = R32(0x95F534u);
    c.esi = R32(c.edx + 0x8u);
    c.esp = c.esp + 0x8u;
    c.edi = c.esi + 0x25Cu;
    Push(c, 0x984C88u);
    c.ecx = c.edi;
    CallAt(c, 0x0011D600, 0x002C5EB3);
    c.edi = R32(c.edi);
    if (c.edi != 0) {
        c.edx = c.edi + 0x6u;
        CallAt(c, 0x00292FE0, 0x002C5EC1);
        W32(c.esi + 0x260u, c.eax);
        CallAt(c, 0x002FB310, 0x002C5ECC);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edx = 0u;
    CallAt(c, 0x00292FE0, 0x002C5ED6);
    W32(c.esi + 0x260u, c.eax);
    CallAt(c, 0x002FB310, 0x002C5EE1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Stream_SkeletonDirName (0028BE30): returns the name "cdSkeletonDirectory"
static void Stream_SkeletonDirName(X86Context& c) {
    c.eax = 0x8383ACu;  // 0028BE30 mov eax, 0x8383AC
    return Ret(c);  // 0028BE35 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE30) { decomp::exact::Stream_SkeletonDirName(ctx); }
namespace decomp::exact {
// Stream_AnimFileDirName (0028BE40): returns the name "cdAnimFileDirectory"
static void Stream_AnimFileDirName(X86Context& c) {
    c.eax = 0x8383C0u;  // 0028BE40 mov eax, 0x8383C0
    return Ret(c);  // 0028BE45 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE40) { decomp::exact::Stream_AnimFileDirName(ctx); }
namespace decomp::exact {
// Stream_SceneAnimDirName (0028BE50): returns the name "cdSceneAnimDirectory"
static void Stream_SceneAnimDirName(X86Context& c) {
    c.eax = 0x8383D4u;  // 0028BE50 mov eax, 0x8383D4
    return Ret(c);  // 0028BE55 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE50) { decomp::exact::Stream_SceneAnimDirName(ctx); }
namespace decomp::exact {
// Stream_AnimDirName (0028BE60): returns the name "cdAnimDirectory"
static void Stream_AnimDirName(X86Context& c) {
    c.eax = 0x8383ECu;  // 0028BE60 mov eax, 0x8383EC
    return Ret(c);  // 0028BE65 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE60) { decomp::exact::Stream_AnimDirName(ctx); }
namespace decomp::exact {
// Stream_MeshDirName (0028BE70): returns the name "cdMeshDirectory"
static void Stream_MeshDirName(X86Context& c) {
    c.eax = 0x8383FCu;  // 0028BE70 mov eax, 0x8383FC
    return Ret(c);  // 0028BE75 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE70) { decomp::exact::Stream_MeshDirName(ctx); }
namespace decomp::exact {
// Stream_MeshFileDirName (0028BE80): returns the name "cdMeshFileDirectory"
static void Stream_MeshFileDirName(X86Context& c) {
    c.eax = 0x83840Cu;  // 0028BE80 mov eax, 0x83840C
    return Ret(c);  // 0028BE85 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE80) { decomp::exact::Stream_MeshFileDirName(ctx); }
namespace decomp::exact {
// Stream_TextureDirName (0028BE90): returns the name "cdTextureDirectory"
static void Stream_TextureDirName(X86Context& c) {
    c.eax = 0x838420u;  // 0028BE90 mov eax, 0x838420
    return Ret(c);  // 0028BE95 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE90) { decomp::exact::Stream_TextureDirName(ctx); }
DECOMP_FUNC(0028EE00) { decomp::Stream_LoadStb(ctx); }
DECOMP_FUNC(00298490) { decomp::Zone_FindAssetByName(ctx); }
DECOMP_FUNC(0029AD80) { decomp::Zone_FindAssetByHash(ctx); }
DECOMP_FUNC(002C5E30) { decomp::SP_worldspawn(ctx); }

// ---- from g_ents_small.cpp ----
// Small game entity and renderer command helpers: trigger touch and use callbacks passed on, damage forwarded to an
// owner, artillery and hurt thinks, turret idle and use checks, anim tree handles, string table and screenshot
// commands, fog values set by script, and a few renderer entry points passed on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Stream_LoadXmbInto (eax file, esi slot, table; ret 4): the file's +0x18 made absolute, 0x55b00 and 0x23cfb0 on
// it, then the file put in the table's slot
static void Stream_LoadXmbInto(X86Context& c) {
    Push(c, c.ebx);  // 0023D040 push ebx
    c.ebx = c.eax;  // 0023D041 mov ebx, eax
    c.edx = R32(c.ebx + 0x18u);  // 0023D043 mov edx, [ebx+0x18]
    c.edx = c.edx + c.ebx;  // 0023D046 add edx, ebx
    Push(c, c.ebx);  // 0023D048 push ebx
    c.ecx = c.edx;  // 0023D049 mov ecx, edx
    W32(c.ebx + 0x18u, c.edx);  // 0023D04B mov [ebx+0x18], edx
    CallAt(c, 0x00055B00, 0x0023D053);  // 0023D04E call 0x00055B00
    Push(c, c.esi);  // 0023D053 push esi
    CallAt(c, 0x0023CFB0, 0x0023D059);  // 0023D054 call 0x0023CFB0
    c.eax = R32(c.esp + 0x8u);  // 0023D059 mov eax, [esp+0x08]
    W32(c.eax + c.esi * 4 + 0x4u, c.ebx);  // 0023D05D mov [eax+esi*4+0x04], ebx
    c.ebx = Pop(c);  // 0023D061 pop ebx
    return Ret(c, 0x4);  // 0023D062 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0023D040) { decomp::exact::Stream_LoadXmbInto(ctx); }

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// Stream_RelocateSkeletonPack (00241F10): the pack's table offset (+0x18) made a pointer and relocated, its
// skeletons resolved, and the pack stored in slot edi of the argument (ret 4) (in: ESI, EDI)
static void Stream_RelocateSkeletonPack(X86Context& c) {
    c.eax = R32(c.esi + 0x18u);  // 00241F10 mov eax, [esi+0x18]
    c.eax = c.eax + c.esi;  // 00241F13 add eax, esi
    Push(c, c.esi);  // 00241F15 push esi
    c.ecx = c.eax;  // 00241F16 mov ecx, eax
    W32(c.esi + 0x18u, c.eax);  // 00241F18 mov [esi+0x18], eax
    CallAt(c, 0x00055B00, 0x00241F20);  // 00241F1B call 0x00055B00
    Push(c, c.edi);  // 00241F20 push edi
    Push(c, c.esi);  // 00241F21 push esi
    CallAt(c, 0x00241D00, 0x00241F27);  // 00241F22 call 0x00241D00
    c.eax = R32(c.esp + 0x4u);  // 00241F27 mov eax, [esp+0x04]
    W32(c.eax + c.edi * 4 + 0x4u, c.esi);  // 00241F2B mov [eax+edi*4+0x04], esi
    return Ret(c, 0x4);  // 00241F2F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00241F10) { decomp::exact::Stream_RelocateSkeletonPack(ctx); }

// ---- from managers.cpp ----
// The resource managers: their creation at start-up (models, xmpb, light grid, anim trees, localized strings, sound
// banks, dialogue, aitb, db, config strings, the level), the sound bank table cleared, the zone graph and the spg
// manager set up, an spg slot unloaded; their destructors and deleting destructors (the managers above, the zone
// managers and each of their texture, mesh file, mesh, clip, clip set, anim and skeleton managers, the zone graph, the
// heap allocator and the profile save); and the memory stream's set-up and teardown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt_managers(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}

constexpr uint32_t kZFree = 0x000428D0;              // Z_Free(block)
constexpr uint32_t kMemAlignedFree = 0x000939B0;     // Mem_AlignedFree(block)
constexpr uint32_t kResourceManagerDestruct = 0x0028D7D0;  // ResourceManager_Destruct(ecx manager)
constexpr uint32_t kCmdAddCommand = 0x002BA5C0;      // Cmd_AddCommand(name, function)
constexpr uint32_t kCmdRemoveCommand = 0x002B1DC0;   // Cmd_RemoveCommand(name)
constexpr uint32_t kNglSetTextureManager = 0x000633B0;
constexpr uint32_t kNglSetMeshFileManager = 0x000673C0;
constexpr uint32_t kNglSetMeshManager = 0x000673E0;

constexpr uint32_t kManagerCount = 0x009719F8;       // the resource managers registered, at most 0x14
constexpr uint32_t kManagers = 0x009719FC;
constexpr uint32_t kResourceManagerVtable = 0x00838220;
constexpr uint32_t kZoneGraphName = 0x00838320;      // "ZoneGraph", its console command
constexpr uint32_t kZoneGraphCommand = 0x0028C430;
constexpr uint32_t kZoneGraphVtable = 0x00838214;
constexpr uint32_t kZoneGraphBaseVtable = 0x00838308;
constexpr uint32_t kFrameCallbackCount = 0x00988780; // functions run each frame, at most 0x20
constexpr uint32_t kFrameCallbacks = 0x00988784;
constexpr uint32_t kZoneGraphFrame = 0x0001B9A0;
constexpr uint32_t kMemStreamVtable = 0x007BAD98;
constexpr uint32_t kMemStreamBaseVtable = 0x007BAD80;
// the zone managers' current managers, as ngl and the stream code find them
constexpr uint32_t kCurrentClipSetManager = 0x00909828;
constexpr uint32_t kCurrentAnimManager = 0x0090982C;
constexpr uint32_t kCurrentClipManager = 0x00909830;
constexpr uint32_t kCurrentSkelManager = 0x00909838;

uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// a resource manager's base made: the base vtable, then the manager put in the registry while it has room (the count
// read again for the increment, as the game does). Returns the count read
uint32_t ResourceManager_Register(uint32_t manager) {
    at<uint32_t>(manager, 0) = kResourceManagerVtable;
    const int32_t count = title_global<int32_t>(kManagerCount);
    if (count < 0x14) {
        title_global<uint32_t>(kManagers + uint32_t(count) * 4) = manager;
        title_global<int32_t>(kManagerCount) += 1;
    }
    return uint32_t(count);
}

// a deleting destructor's end: the object freed (Z_Free or Mem_AlignedFree) when bit 0 of the flags is set; eax the
// object
void DeleteIf(uint32_t entry, uint32_t self, uint32_t flags, uint32_t free_fn) {
    if (flags & 1) CallAt_managers(entry - 4, free_fn, {}, {self});
    t_ctx->eax = self;
}

// a resource manager's deleting destructor: its own vtable (when it has one), ResourceManager_Destruct, the delete
void Manager_DeletingDtor(uint32_t entry, uint32_t self, uint32_t vtable, uint32_t flags) {
    if (vtable) at<uint32_t>(self, 0) = vtable;
    CallAt_managers(entry - 4, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
    DeleteIf(entry, self, flags, kZFree);
}

}  // namespace

// ZoneGraph_Init: the zone graph registered, its 0x63 slots cleared, its vtable, its two -1/0 pairs at +0x1c4, its
// frame function added while the list has room, its list head at +0x190 cleared, and its console command added.
// Returns the graph; ecx and edx as Cmd_AddCommand leaves them
uint32_t ZoneGraph_Init(uint32_t entry, uint32_t graph) {
    ResourceManager_Register(graph);
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(graph, 4 + i * 4) = 0;
    at<uint32_t>(graph, 0) = kZoneGraphVtable;
    at<uint32_t>(graph, 0x1C4) = 0xFFFFFFFFu;
    at<uint32_t>(graph, 0x1C8) = 0;
    at<uint32_t>(graph, 0x1CC) = 0xFFFFFFFFu;
    at<uint32_t>(graph, 0x1D0) = 0;
    const int32_t frames = title_global<int32_t>(kFrameCallbackCount);
    if (frames < 0x20) {
        title_global<uint32_t>(kFrameCallbacks + uint32_t(frames) * 4) = kZoneGraphFrame;
        title_global<int32_t>(kFrameCallbackCount) += 1;
    }
    at<uint32_t>(graph, 0x190) = 0;
    at<uint32_t>(graph, 0x194) = 0;
    at<uint32_t>(graph, 0x190) = at<uint32_t>(graph, 0x190) & ~1u;
    CallAt_managers(entry - 4, kCmdAddCommand, {{&X86Context::eax, graph + 0x190}, {&X86Context::ecx, 0}, {&X86Context::edx, graph + 0x190}},
           {kZoneGraphName, kZoneGraphCommand});
    return graph;
}

// ZoneManagers_Destruct: the zone managers' vtables put back to their bases one by one, the leftover clip set, anim,
// skeleton and clip managers made current, the mesh, mesh file and texture managers handed to ngl, then
// ResourceManager_Destruct (a tail call: eax the texture manager, ecx the managers, edx the mesh file manager)
void ZoneManagers_Destruct(uint32_t entry, uint32_t self) {
    at<uint32_t>(self, 0) = 0x00838300;
    const uint32_t skel = at<uint32_t>(self, 0x50);
    at<uint32_t>(self, 0x4C) = 0x00838294;
    const uint32_t anim = at<uint32_t>(self, 0x44);
    at<uint32_t>(self, 0x40) = 0x008381F0;
    const uint32_t clip_set = at<uint32_t>(self, 0x38);
    at<uint32_t>(self, 0x34) = 0x008380F4;
    at<uint32_t>(self, 0x28) = 0x00838160;
    title_global<uint32_t>(kCurrentAnimManager) = anim;
    const uint32_t mesh = at<uint32_t>(self, 0x20);
    title_global<uint32_t>(kCurrentSkelManager) = skel;
    const uint32_t clip = at<uint32_t>(self, 0x2C);
    title_global<uint32_t>(kCurrentClipSetManager) = clip_set;
    title_global<uint32_t>(kCurrentClipManager) = clip;
    at<uint32_t>(self, 0x1C) = 0x008382B8;
    CallAt_managers(entry, kNglSetMeshManager, {{&X86Context::eax, clip}, {&X86Context::ecx, mesh}, {&X86Context::edx, clip_set}},
           {mesh});
    at<uint32_t>(self, 0x1C) = 0x00838228;
    const uint32_t mesh_file = at<uint32_t>(self, 0x14);
    at<uint32_t>(self, 0x10) = 0x00838184;
    CallAt_managers(entry - 4, kNglSetMeshFileManager, {{&X86Context::edx, mesh_file}}, {mesh_file});
    at<uint32_t>(self, 0x10) = 0x00838270;
    const uint32_t texture = at<uint32_t>(self, 0x08);
    at<uint32_t>(self, 0x04) = 0x0083813C;
    CallAt_managers(entry - 8, kNglSetTextureManager, {{&X86Context::eax, texture}}, {texture});
    at<uint32_t>(self, 0x04) = 0x008381CC;
    CallAt_managers(entry, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
}

// MemStream_Destroy: the memory stream's vtable, its data freed when it owns it, then the base vtable. eax's low byte
// the ownership flag (eax the data, or Z_Free's eax, when it owns data)
void MemStream_Destroy(uint32_t entry, uint32_t stream) {
    X86Context& ctx = *t_ctx;
    const uint8_t owns = at<uint8_t>(stream, 0x10);
    ctx.eax = Lo8(ctx.eax, owns);
    at<uint32_t>(stream, 0) = kMemStreamVtable;
    if (owns != 0) {
        const uint32_t data = at<uint32_t>(stream, 4);
        ctx.eax = data;
        if (data != 0) CallAt_managers(entry - 4, kZFree, {}, {data});
    }
    at<uint32_t>(stream, 0) = kMemStreamBaseVtable;
}
}  // namespace

using decomp::Arg;

// ZoneGraph_Init: the graph in esi
DECOMP_FUNC(0028F620) {
    ctx.eax = decomp::ZoneGraph_Init(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}
#define MANAGER_DELETING_DTOR(addr, vtable)                                        \
    DECOMP_FUNC(addr) {                                                            \
        decomp::Manager_DeletingDtor(ctx.esp, ctx.ecx, vtable, Arg(ctx, 0));       \
        ctx.esp += 8;                                                              \
    }
MANAGER_DELETING_DTOR(00025880, 0x00838308)  // ZoneGraphBase

// ZoneGraph_DeletingDtor: the graph in ecx, the flags on the stack (removed by the function); its vtable, its console
// command removed, the base's vtable, then as a manager
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void CallAt_managers(X86Context& c) {
    Push(c, c.esi);  // 000251C0 push esi
    c.esi = c.ecx;  // 000251C1 mov esi, ecx
    Push(c, 0x838320u);  // 000251C3 push 0x838320
    W32(c.esi, 0x838214u);  // 000251C8 mov dword ptr [esi], 0x838214
    CallAt(c, 0x002B1DC0, 0x000251D3);  // 000251CE call 0x002B1DC0
    c.esp = c.esp + 0x4u;  // 000251D3 add esp, 0x04
    c.ecx = c.esi;  // 000251D6 mov ecx, esi
    W32(c.esi, 0x838308u);  // 000251D8 mov dword ptr [esi], 0x838308
    CallAt(c, 0x0028D7D0, 0x000251E3);  // 000251DE call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000251E8 jz 0x000251F3
        Push(c, c.esi);  // 000251EA push esi
        CallAt(c, 0x000428D0, 0x000251F0);  // 000251EB call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000251F0 add esp, 0x04
    }
    c.eax = c.esi;  // 000251F3 mov eax, esi
    c.esi = Pop(c);  // 000251F5 pop esi
    return Ret(c, 0x4);  // 000251F6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000251C0) { decomp::exact::CallAt_managers(ctx); }

// ZoneManagers_Destruct: the managers in esi
DECOMP_FUNC(0028EB90) {
    decomp::ZoneManagers_Destruct(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ZoneManagers_DeletingDtor: the managers in ecx, the flags on the stack (removed by the function)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void ZoneManagers_Destruct(X86Context& c) {
    Push(c, c.esi);  // 000251A0 push esi
    c.esi = c.ecx;  // 000251A1 mov esi, ecx
    CallAt(c, 0x0028EB90, 0x000251A8);  // 000251A3 call 0x0028EB90
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000251AD jz 0x000251B8
        Push(c, c.esi);  // 000251AF push esi
        CallAt(c, 0x000428D0, 0x000251B5);  // 000251B0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000251B5 add esp, 0x04
    }
    c.eax = c.esi;  // 000251B8 mov eax, esi
    c.esi = Pop(c);  // 000251BA pop esi
    return Ret(c, 0x4);  // 000251BB ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000251A0) { decomp::exact::ZoneManagers_Destruct(ctx); }

// the zone texture, mesh file and mesh managers' deleting destructors: the manager in ecx, the flags on the stack
// (removed by the function)
namespace decomp::exact {
// a zone manager's destructor that hands ngl its leftover manager (the setter's argument in eax): its vtable before
// and after the call, then the aligned delete. ecx and edx as they were unless the delete ran
static void ZoneNglManager_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000258D0 push esi
    c.esi = c.ecx;  // 000258D1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 000258D3 mov eax, [esi+0x04]
    Push(c, c.eax);  // 000258D6 push eax
    W32(c.esi, 0x83813Cu);  // 000258D7 mov dword ptr [esi], 0x83813C
    CallAt(c, 0x000633B0, 0x000258E2);  // 000258DD call 0x000633B0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 000258E2 mov al, byte ptr [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 000258E6 add esp, 0x04
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi, 0x8381CCu);  // 000258EB mov dword ptr [esi], 0x8381CC
    if ((ua & ub) != 0) {  // 000258F1 jz 0x000258FC
        Push(c, c.esi);  // 000258F3 push esi
        CallAt(c, 0x000939B0, 0x000258F9);  // 000258F4 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000258F9 add esp, 0x04
    }
    c.eax = c.esi;  // 000258FC mov eax, esi
    c.esi = Pop(c);  // 000258FE pop esi
    return Ret(c, 0x4);  // 000258FF ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000258D0) { decomp::exact::ZoneNglManager_Destruct(ctx); }
namespace decomp::exact {
static void ZoneNglManager_Destruct_00025930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00025930 push esi
    c.esi = c.ecx;  // 00025931 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00025933 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00025936 push eax
    W32(c.esi, 0x838184u);  // 00025937 mov dword ptr [esi], 0x838184
    CallAt(c, 0x000673C0, 0x00025942);  // 0002593D call 0x000673C0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 00025942 mov al, byte ptr [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00025946 add esp, 0x04
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi, 0x838270u);  // 0002594B mov dword ptr [esi], 0x838270
    if ((ua & ub) != 0) {  // 00025951 jz 0x0002595C
        Push(c, c.esi);  // 00025953 push esi
        CallAt(c, 0x000939B0, 0x00025959);  // 00025954 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025959 add esp, 0x04
    }
    c.eax = c.esi;  // 0002595C mov eax, esi
    c.esi = Pop(c);  // 0002595E pop esi
    return Ret(c, 0x4);  // 0002595F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025930) { decomp::exact::ZoneNglManager_Destruct_00025930(ctx); }
namespace decomp::exact {
static void ZoneNglManager_Destruct_00025990(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00025990 push esi
    c.esi = c.ecx;  // 00025991 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00025993 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00025996 push eax
    W32(c.esi, 0x8382B8u);  // 00025997 mov dword ptr [esi], 0x8382B8
    CallAt(c, 0x000673E0, 0x000259A2);  // 0002599D call 0x000673E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 000259A2 mov al, byte ptr [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 000259A6 add esp, 0x04
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi, 0x838228u);  // 000259AB mov dword ptr [esi], 0x838228
    if ((ua & ub) != 0) {  // 000259B1 jz 0x000259BC
        Push(c, c.esi);  // 000259B3 push esi
        CallAt(c, 0x000939B0, 0x000259B9);  // 000259B4 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000259B9 add esp, 0x04
    }
    c.eax = c.esi;  // 000259BC mov eax, esi
    c.esi = Pop(c);  // 000259BE pop esi
    return Ret(c, 0x4);  // 000259BF ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025990) { decomp::exact::ZoneNglManager_Destruct_00025990(ctx); }

// the zone clip, clip set, anim and skeleton managers' deleting destructors: the manager in ecx, the flags on the
// stack (removed by the function)
namespace decomp::exact {
// a zone manager's destructor that makes its leftover manager the current one: the global, the vtable, the aligned
// delete
static void ZoneCurrentManager_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000259F0 push esi
    c.esi = c.ecx;  // 000259F1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 000259F3 mov eax, [esi+0x04]
    W32(0x909830u, c.eax);  // 000259F6 mov [0x00909830], eax
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x838160u);  // 00025A00 mov dword ptr [esi], 0x838160
    if ((ua & ub) != 0) {  // 00025A06 jz 0x00025A11
        Push(c, c.esi);  // 00025A08 push esi
        CallAt(c, 0x000939B0, 0x00025A0E);  // 00025A09 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025A0E add esp, 0x04
    }
    c.eax = c.esi;  // 00025A11 mov eax, esi
    c.esi = Pop(c);  // 00025A13 pop esi
    return Ret(c, 0x4);  // 00025A14 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000259F0) { decomp::exact::ZoneCurrentManager_Destruct(ctx); }
namespace decomp::exact {
static void ZoneCurrentManager_Destruct_00025A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00025A40 push esi
    c.esi = c.ecx;  // 00025A41 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00025A43 mov eax, [esi+0x04]
    W32(0x909828u, c.eax);  // 00025A46 mov [0x00909828], eax
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8380F4u);  // 00025A50 mov dword ptr [esi], 0x8380F4
    if ((ua & ub) != 0) {  // 00025A56 jz 0x00025A61
        Push(c, c.esi);  // 00025A58 push esi
        CallAt(c, 0x000939B0, 0x00025A5E);  // 00025A59 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025A5E add esp, 0x04
    }
    c.eax = c.esi;  // 00025A61 mov eax, esi
    c.esi = Pop(c);  // 00025A63 pop esi
    return Ret(c, 0x4);  // 00025A64 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025A40) { decomp::exact::ZoneCurrentManager_Destruct_00025A40(ctx); }
namespace decomp::exact {
static void ZoneCurrentManager_Destruct_00025A90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00025A90 push esi
    c.esi = c.ecx;  // 00025A91 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00025A93 mov eax, [esi+0x04]
    W32(0x90982Cu, c.eax);  // 00025A96 mov [0x0090982C], eax
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8381F0u);  // 00025AA0 mov dword ptr [esi], 0x8381F0
    if ((ua & ub) != 0) {  // 00025AA6 jz 0x00025AB1
        Push(c, c.esi);  // 00025AA8 push esi
        CallAt(c, 0x000939B0, 0x00025AAE);  // 00025AA9 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025AAE add esp, 0x04
    }
    c.eax = c.esi;  // 00025AB1 mov eax, esi
    c.esi = Pop(c);  // 00025AB3 pop esi
    return Ret(c, 0x4);  // 00025AB4 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025A90) { decomp::exact::ZoneCurrentManager_Destruct_00025A90(ctx); }
namespace decomp::exact {
static void ZoneCurrentManager_Destruct_00025AE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00025AE0 push esi
    c.esi = c.ecx;  // 00025AE1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00025AE3 mov eax, [esi+0x04]
    W32(0x909838u, c.eax);  // 00025AE6 mov [0x00909838], eax
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x838294u);  // 00025AF0 mov dword ptr [esi], 0x838294
    if ((ua & ub) != 0) {  // 00025AF6 jz 0x00025B01
        Push(c, c.esi);  // 00025AF8 push esi
        CallAt(c, 0x000939B0, 0x00025AFE);  // 00025AF9 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025AFE add esp, 0x04
    }
    c.eax = c.esi;  // 00025B01 mov eax, esi
    c.esi = Pop(c);  // 00025B03 pop esi
    return Ret(c, 0x4);  // 00025B04 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00025AE0) { decomp::exact::ZoneCurrentManager_Destruct_00025AE0(ctx); }

// MemStream_Init: the stream in ecx, the data and its size on the stack (removed by the function); position 0, not
// owning its data. eax the stream, ecx 0, edx the size
DECOMP_FUNC(000554B0) {
    const uint32_t stream = ctx.ecx, data = Arg(ctx, 0), size = Arg(ctx, 1);
    decomp::at<uint32_t>(stream, 4) = data;
    decomp::at<uint32_t>(stream, 0) = decomp::kMemStreamVtable;
    decomp::at<uint32_t>(stream, 8) = size;
    decomp::at<uint32_t>(stream, 0x0C) = 0;
    decomp::at<uint8_t>(stream, 0x10) = 0;
    ctx.eax = stream, ctx.ecx = 0, ctx.edx = size;
    ctx.esp += 12;
}

// MemStream_Destroy: the stream in ecx
DECOMP_FUNC(000554E0) {
    decomp::MemStream_Destroy(ctx.esp, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// MemStream_DeletingDestroy: the stream in ecx, the flags on the stack (removed by the function)
DECOMP_FUNC(000555F0) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::MemStream_Destroy(entry, self);
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// ---- from qcom_small5.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_IsState2 (0028C2B0): +0xE0 equal to 2, in al (in: EAX)
void Stream_IsState2(X86Context& c) {
    SetLow8(c.eax, (R32(c.eax + 0xE0u) == 0x2u) ? 1u : 0u);
    return Ret(c);
}

// RoundToFloat (0028C360): xmm0 plus 0.5 truncated, back as a float (in: XMM0)
void RoundToFloat(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// Stream_GetZoneEntry (0028C3E0): the +0x2C of entry ecx (0 when out of range) in the current zone (+0x1CC) table
// (in: EAX, ECX)
void Stream_GetZoneEntry(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x1Cu);
    c.eax = c.eax + 0x1Cu;
    if (c.ecx >= c.edx) {
        c.ecx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    c.ecx = R32(c.eax + c.ecx * 4);
    c.eax = R32(c.ecx + 0x2Cu);
    return Ret(c);
}

// Stream_GetZoneEntryField24 (0028C400): the +0x24 of the +0x2C of entry ecx in the current zone table (in: EAX,
// ECX)
void Stream_GetZoneEntryField24(X86Context& c) {
    c.edx = R32(c.eax + 0x1CCu);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x1Cu);
    c.eax = c.eax + 0x1Cu;
    if (c.ecx >= c.edx) {
        c.ecx = 0u;
    }
    c.eax = R32(c.eax + 0x4u);
    c.ecx = R32(c.eax + c.ecx * 4);
    c.edx = R32(c.ecx + 0x2Cu);
    c.eax = R32(c.edx + 0x24u);
    return Ret(c);
}

// MemContext_IsIdle (0028C760): 1 when the context eax (in ecx's table +0x38) exists and its state (+0xDC) is 0,
// else 0 (in: EAX, ECX)
void MemContext_IsIdle(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C77D;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    if (c.eax == 0) goto loc_0028C77D;
    c.ecx = R32(c.eax + 0xDCu);
    c.edx = 0u;
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_0028C77D:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Stream_ResetPriority (0028C9F0): +0x34 of eax set to 0x82EED0 (in: EAX)
void Stream_ResetPriority(X86Context& c) {
    LoadSS(c, 0, R32(0x82EED0u));
    W32(c.eax + 0x34u, c.xmm[0].u[0]);
    return Ret(c);
}

// Stream_SetPriority (0028CA00): +0x34 of eax set to xmm0 and the change counter 0x8D9D38 raised, when eax is set
// (in: EAX, XMM0)
void Stream_SetPriority(X86Context& c) {
    if (c.eax != 0) {
        W32(c.eax + 0x34u, c.xmm[0].u[0]);
        W32(0x8D9D38u, R32(0x8D9D38u) + 1u);
    }
    return Ret(c);
}

// Stream_FindRawName (0028CFE0): the name table (+0x58) of eax searched (NameTable_Find); its word stored through
// the second argument and 1 when found, else 0 (ret 8) (in: EAX)
void Stream_FindRawName(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax + 0x58u);
    if (c.eax == 0) goto loc_0028D007;
    Push(c, c.ebx);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.ebx = c.eax + 0xCu;
    CallAt(c, 0x000249A0, 0x0028CFF5);
    ua = c.eax;
    c.ebx = Pop(c);
    if (ua == 0) goto loc_0028D007;
    c.edx = R32(c.eax);
    c.eax = R32(c.esp + 0x8u);
    W32(c.eax, c.edx);
    SetLow8(c.eax, 0x1u);
    return Ret(c, 0x8);
loc_0028D007:
    SetLow8(c.eax, 0u);
    return Ret(c, 0x8);
}

// Stream_ClearZoneSlot (0028D010): slot ecx (+0x5C) of the resource manager (0x95F630) cleared (in: ECX)
void Stream_ClearZoneSlot(X86Context& c) {
    c.eax = R32(0x95F630u);
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);
    return Ret(c);
}

// Stream_FindRawNameGlobal (0028D080): as Stream_FindRawName on the resource manager (0x95F630), the result through
// eax (in: EAX)
void Stream_FindRawNameGlobal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W32(c.esp, c.eax);
    c.eax = R32(c.ecx + 0x58u);
    if (c.eax == 0) goto loc_0028D0B0;
    Push(c, c.ebx);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.ebx = c.eax + 0xCu;
    CallAt(c, 0x000249A0, 0x0028D09F);
    ua = c.eax;
    c.ebx = Pop(c);
    if (ua == 0) goto loc_0028D0B0;
    c.eax = R32(c.eax);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.ecx, c.eax);
    SetLow8(c.eax, 0x1u);
    c.ecx = Pop(c);
    return Ret(c);
loc_0028D0B0:
    SetLow8(c.eax, 0u);
    c.ecx = Pop(c);
    return Ret(c);
}

// MemContext_PopSaved (0028D840): unless the saved context is -1: the saved byte restored to 0x95F5D0 and on into
// MemContext_Pop (in: EAX)
void MemContext_PopSaved(X86Context& c) {
    if (R32(c.eax) != 0xFFFFFFFFu) {
        SetLow8(c.eax, uint32_t(R8(c.eax + 0x4u)));
        c.edx = R32(0x95F638u);
        W8(0x95F5D1u, uint8_t(0x0u));
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));
        return Jump(c, 0x0028C690);
    }
    return Ret(c);
}

// MemContext_GetCount (0028DFD0): +0x10 of the current context's (+0x34) record edx (in: EDX)
void MemContext_GetCount(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.ecx = R32(c.eax + 0x34u);
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);
    c.eax = R32(c.eax + 0x10u);
    return Ret(c);
}

// MemContext_GetEntry (0028DFE0): entry ecx (0 when out of range) of the current context's record (argument) (ret 4)
// (in: ECX)
void MemContext_GetEntry(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.edx = R32(c.eax + 0x34u);
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + c.edx * 4 + 0x4u);
    c.edx = R32(c.eax + 0x10u);
    c.eax = c.eax + 0x10u;
    if (c.ecx >= c.edx) {
        c.edx = R32(c.eax + 0x4u);
        c.ecx = 0u;
        c.eax = R32(c.edx + c.ecx * 4);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.eax + 0x4u);
    c.eax = R32(c.eax + c.ecx * 4);
    return Ret(c, 0x4);
}

// Stream_RelocateRawPack (0028E9D0): the pack (esi): table (+0x14) relocated, its +8 set and stored in +0x58 of the
// first argument (ret 8) (in: ESI)
void Stream_RelocateRawPack(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x14u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028E9DE);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x4u);
    W32(c.esi + 0x8u, c.eax);
    W32(c.ecx + 0x58u, c.esi);
    return Ret(c, 0x8);
}

// Stream_RelocateZonePack (0028E9F0): the pack (esi): table (+0xE8) relocated and stored in slot (second argument)
// of the first (ret 8) (in: ESI)
void Stream_RelocateZonePack(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0xE8u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EA04);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x5Cu, c.esi);
    return Ret(c, 0x8);
}

// Stream_FindZoneRawFileGlobal (0028ED60): Stream_FindZoneRawFile on the resource manager
void Stream_FindZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    CallAt(c, 0x0028EA20, 0x0028ED75);
    return Ret(c);
}

// Stream_AddZoneRawFileGlobal (0028ED80): Stream_AddZoneRawFile on the resource manager
void Stream_AddZoneRawFileGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    CallAt(c, 0x0028EAA0, 0x0028ED96);
    return Ret(c);
}

// Stream_RelocateRawPackGlobal (0028EDA0): as Stream_RelocateRawPack into the resource manager (in: ESI)
void Stream_RelocateRawPackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0x14u);
    Push(c, c.edi);
    c.edi = R32(0x95F630u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x14u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EDB5);
    c.eax = R32(c.esp + 0x8u);
    W32(c.esi + 0x8u, c.eax);
    W32(c.edi + 0x58u, c.esi);
    c.edi = Pop(c);
    return Ret(c);
}

// Stream_RelocateZonePackGlobal (0028EDD0): as Stream_RelocateZonePack into the resource manager (in: ESI)
void Stream_RelocateZonePackGlobal(X86Context& c) {
    c.ecx = R32(c.esi + 0xE8u);
    Push(c, c.edi);
    c.edi = R32(0x95F630u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0xE8u, c.ecx);
    CallAt(c, 0x00055B00, 0x0028EDEB);
    c.eax = R32(c.esp + 0x8u);
    W32(c.edi + c.eax * 4 + 0x5Cu, c.esi);
    c.edi = Pop(c);
    return Ret(c);
}

// Stream_Call28E610 (0028FBC0): 0x28E610 on the resource manager with a cleared byte
void Stream_Call28E610(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0028E610, 0x0028FBD5);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_RegisterFontGlobal (0028FCB0): Stream_RegisterFont on the resource manager
void Stream_RegisterFontGlobal(X86Context& c) {
    c.edx = R32(0x95F630u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0028FBE0, 0x0028FCBE);
    return Ret(c);
}

// MemContext_ListActiveIfAny (00290140): MemContext_ListActive when there is a context manager
void MemContext_ListActiveIfAny(X86Context& c) {
    c.eax = R32(0x95F638u);
    if (c.eax != 0) {
        Push(c, c.ecx);
        CallAt(c, 0x0028FF70, 0x0029014F);
    }
    return Ret(c);
}

// Stream_FindEffectGlobal (00290B10): Stream_FindEffect on the resource manager
void Stream_FindEffectGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290150, 0x00290B2F);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindSkelGlobal (00290B40): Stream_FindSkel on the resource manager
void Stream_FindSkelGlobal(X86Context& c) {
    Push(c, c.ecx);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    c.eax = R32(0x95F630u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x002901F0, 0x00290B58);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindMeshFileGlobal (00290B60): Stream_FindMeshFile on the resource manager
void Stream_FindMeshFileGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00290400, 0x00290B78);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindInZonesGlobal (00290B80): Stream_FindInZones on the resource manager
void Stream_FindInZonesGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x002904B0, 0x00290B9C);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Find290550Global (00290BA0): 0x290550 on the resource manager, al 0
void Stream_Find290550Global(X86Context& c) {
    Push(c, c.ecx);
    c.edx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    SetLow8(c.eax, 0u);
    CallAt(c, 0x00290550, 0x00290BB8);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_FindTextureGlobal (00290BC0): Stream_FindTexture on the resource manager
void Stream_FindTextureGlobal(X86Context& c) {
    Push(c, c.ecx);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    c.eax = R32(0x95F630u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00290620, 0x00290BD8);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Find290550AnyGlobal (00290BE0): 0x290550 on the resource manager with -1, al 1
void Stream_Find290550AnyGlobal(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = R32(0x95F630u);
    W8(c.esp, uint8_t(0x0u));
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.ecx);
    SetLow8(c.eax, 0x1u);
    CallAt(c, 0x00290550, 0x00290BF9);
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_Call291140Global (002911A0): 0x291140 on the resource manager
void Stream_Call291140Global(X86Context& c) {
    c.ecx = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    CallAt(c, 0x00291140, 0x002911B5);
    return Ret(c);
}

// Object837624_Init (00293190): the object (ecx) given the vtable 0x837624 and a cleared +4 (in: ECX)
void Object837624_Init(X86Context& c) {
    W32(c.ecx, 0x837624u);
    W32(c.ecx + 0x4u, 0x0u);
    return Ret(c);
}

// Letter_ToFraction (002931A0): the letter al less 'a' over 25 (in: EAX)
void Letter_ToFraction(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));
    c.eax = c.eax - 0x61u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC4u);
    return Ret(c);
}

// LinearFalloff (002931F0): 1.0 at or below the near distance xmm1 (xmm2 at or above it), 0.0 beyond the far
// argument, else the falloff between (in: XMM2, XMM1)
void LinearFalloff(X86Context& c) {
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) {
        LoadSS(c, 0, R32(0x83EB20u));
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.xmm[0] = X86Xmm{};
        return Ret(c);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    return Ret(c);
}

// TransformPoint (00294470): the point (argument) through the axis at eax plus its origin +0x24, into edx (in: EAX,
// EDX)
void TransformPoint(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x24u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x28u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x2Cu);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Range_Init (00296070): the record at eax: ecx at +8, the two arguments at +0xC and +0x10, the rest zero (ret 8)
// (in: EAX, ECX)
void Range_Init(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax, 0x0u);
    W32(c.eax + 0x4u, 0x0u);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.ecx);
    return Ret(c, 0x8);
}

// NameMap_Lookup (00296610): the value of key (argument) in map eax of the table at ecx (UintMap_Find, index into
// +0x14, 0 when out of range), 0 when missing (ret 4) (in: EAX, ECX)
void NameMap_Lookup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    if (ua == ub) goto loc_00296643;
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_00296643;
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    c.eax = c.esi + 0x8u;
    Push(c, c.eax);
    CallAt(c, 0x000231F0, 0x0029662C);
    if (c.eax == 0) goto loc_00296643;
    c.eax = R32(c.eax);
    if (c.eax >= R32(c.esi + 0x10u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.esi + 0x14u);
    c.eax = R32(c.ecx + c.eax * 4);
    c.esi = Pop(c);
    return Ret(c, 0x4);
loc_00296643:
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// ListPair_Init (00296A20): the record at eax: 1, then two empty list heads (each pointing at its own sentinel) (in:
// EAX)
void ListPair_Init(X86Context& c) {
    W32(c.eax, 0x1u);
    c.ecx = c.eax + 0x4u;
    Push(c, c.esi);
    c.esi = c.ecx + 0x4u;
    c.edx = c.ecx + 0x8u;
    W32(c.ecx + 0xCu, c.esi);
    c.ecx = c.ecx + 0x10u;
    W32(c.ecx - 0x10u, 0x0u);
    W32(c.esi, c.edx);
    W32(c.edx, 0x0u);
    c.esi = c.ecx + 0x4u;
    c.edx = c.ecx + 0x8u;
    W32(c.esi, c.edx);
    W32(c.ecx + 0xCu, c.esi);
    W32(c.ecx, 0x0u);
    W32(c.edx, 0x0u);
    c.esi = Pop(c);
    return Ret(c);
}

// Stream_IsIdleUnflagged (00296CF0): 1 when bit 1 of +0x50 is clear and +0 is 0, else 0 (in: EAX)
void Stream_IsIdleUnflagged(X86Context& c) {
    c.ecx = R32(c.eax + 0x50u);
    c.ecx = c.ecx >> 1u;
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_00296D05;
    if (R32(c.eax) != 0x0u) goto loc_00296D05;
    c.eax = 0x1u;
    return Ret(c);
loc_00296D05:
    c.eax = 0u;
    return Ret(c);
}

// Pack_RelocateIntoSlot2 (00296DC0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot2(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x00296DCE);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// Pack_RelocateIntoSlot3 (00296E30): the same for another pack type (ret 8) (in: ESI)
void Pack_RelocateIntoSlot3(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);
    c.ecx = c.ecx + c.esi;
    Push(c, c.esi);
    W32(c.esi + 0x18u, c.ecx);
    CallAt(c, 0x00055B00, 0x00296E3E);
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);
    return Ret(c, 0x8);
}

// Zone_LookupValue (00298440): the +4 of the entry for key ecx in zone eax of the zone table (0x95F5D8), 0 when
// missing (in: EAX, ECX)
void Zone_LookupValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    W32(c.esp + 0x4u, c.ecx);
    if (ua == ub) goto loc_00298484;
    c.edx = R32(0x95F5D8u);
    c.esi = R32(c.edx + c.eax * 4 + 0x4u);
    if (c.esi == 0) goto loc_00298484;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x8u;
    Push(c, c.ecx);
    CallAt(c, 0x000231F0, 0x00298467);
    if (c.eax == 0) goto loc_00298484;
    c.eax = R32(c.eax);
    if (c.eax >= R32(c.esi + 0x10u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.esi + 0x14u);
    c.eax = R32(c.edx + c.eax * 4);
    if (c.eax == 0) goto loc_00298484;
    c.eax = R32(c.eax + 0x4u);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_00298484:
    c.eax = 0u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// TransformPoint2 (0029A1A0): the point (argument) through the axis at eax plus its origin +0x24, into edx (a second
// copy) (in: EAX, EDX)
void TransformPoint2(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x24u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x28u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x2Cu);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

}  // namespace
}  // namespace

DECOMP_FUNC(0028C2B0) { decomp::Stream_IsState2(ctx); }
DECOMP_FUNC(0028C360) { decomp::RoundToFloat(ctx); }
DECOMP_FUNC(0028C3E0) { decomp::Stream_GetZoneEntry(ctx); }
DECOMP_FUNC(0028C400) { decomp::Stream_GetZoneEntryField24(ctx); }
DECOMP_FUNC(0028C760) { decomp::MemContext_IsIdle(ctx); }
DECOMP_FUNC(0028C9F0) { decomp::Stream_ResetPriority(ctx); }
DECOMP_FUNC(0028CA00) { decomp::Stream_SetPriority(ctx); }
DECOMP_FUNC(0028CFE0) { decomp::Stream_FindRawName(ctx); }
DECOMP_FUNC(0028D010) { decomp::Stream_ClearZoneSlot(ctx); }
DECOMP_FUNC(0028D080) { decomp::Stream_FindRawNameGlobal(ctx); }
DECOMP_FUNC(0028D840) { decomp::MemContext_PopSaved(ctx); }
DECOMP_FUNC(0028DFD0) { decomp::MemContext_GetCount(ctx); }
DECOMP_FUNC(0028DFE0) { decomp::MemContext_GetEntry(ctx); }
DECOMP_FUNC(0028E9D0) { decomp::Stream_RelocateRawPack(ctx); }
DECOMP_FUNC(0028E9F0) { decomp::Stream_RelocateZonePack(ctx); }
DECOMP_FUNC(0028ED60) { decomp::Stream_FindZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028ED80) { decomp::Stream_AddZoneRawFileGlobal(ctx); }
DECOMP_FUNC(0028EDA0) { decomp::Stream_RelocateRawPackGlobal(ctx); }
DECOMP_FUNC(0028EDD0) { decomp::Stream_RelocateZonePackGlobal(ctx); }
DECOMP_FUNC(0028FBC0) { decomp::Stream_Call28E610(ctx); }
DECOMP_FUNC(0028FCB0) { decomp::Stream_RegisterFontGlobal(ctx); }
DECOMP_FUNC(00290140) { decomp::MemContext_ListActiveIfAny(ctx); }
DECOMP_FUNC(00290B10) { decomp::Stream_FindEffectGlobal(ctx); }
DECOMP_FUNC(00290B40) { decomp::Stream_FindSkelGlobal(ctx); }
DECOMP_FUNC(00290B60) { decomp::Stream_FindMeshFileGlobal(ctx); }
DECOMP_FUNC(00290B80) { decomp::Stream_FindInZonesGlobal(ctx); }
DECOMP_FUNC(00290BA0) { decomp::Stream_Find290550Global(ctx); }
DECOMP_FUNC(00290BC0) { decomp::Stream_FindTextureGlobal(ctx); }
DECOMP_FUNC(00290BE0) { decomp::Stream_Find290550AnyGlobal(ctx); }
DECOMP_FUNC(002911A0) { decomp::Stream_Call291140Global(ctx); }
DECOMP_FUNC(00293190) { decomp::Object837624_Init(ctx); }
DECOMP_FUNC(002931A0) { decomp::Letter_ToFraction(ctx); }
DECOMP_FUNC(002931F0) { decomp::LinearFalloff(ctx); }
DECOMP_FUNC(00294470) { decomp::TransformPoint(ctx); }
DECOMP_FUNC(00296070) { decomp::Range_Init(ctx); }
DECOMP_FUNC(00296610) { decomp::NameMap_Lookup(ctx); }
DECOMP_FUNC(00296A20) { decomp::ListPair_Init(ctx); }
DECOMP_FUNC(00296CF0) { decomp::Stream_IsIdleUnflagged(ctx); }
DECOMP_FUNC(00296DC0) { decomp::Pack_RelocateIntoSlot2(ctx); }
DECOMP_FUNC(00296E30) { decomp::Pack_RelocateIntoSlot3(ctx); }
DECOMP_FUNC(00298440) { decomp::Zone_LookupValue(ctx); }
DECOMP_FUNC(0029A1A0) { decomp::TransformPoint2(ctx); }
namespace decomp::exact {
// Zone_FindByName (0029D5C0): the +4 of the zone named eax (hash of the name, Zone_FindByHash on 0x95F5D8), 0 when
// missing (in: EAX)
static void Zone_FindByName(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);  // 0029D5C2 push esi
    c.esi = R32(0x95F5D8u);  // 0029D5C3 mov esi, [0x0095F5D8]
    if (ua == 0) goto loc_0029D5E1;  // 0029D5C9 jz 0x0029D5E1
    CallAt(c, 0x00024440, 0x0029D5D0);  // 0029D5CB call 0x00024440
    Push(c, c.eax);  // 0029D5D0 push eax
    c.eax = c.esi;  // 0029D5D1 mov eax, esi
    CallAt(c, 0x002984F0, 0x0029D5D8);  // 0029D5D3 call 0x002984F0
    if (c.eax == 0) goto loc_0029D5E1;  // 0029D5DA jz 0x0029D5E1
    c.eax = R32(c.eax + 0x4u);  // 0029D5DC mov eax, [eax+0x04]
    c.esi = Pop(c);  // 0029D5DF pop esi
    return Ret(c);  // 0029D5E0 ret
loc_0029D5E1:
    c.eax = 0u;  // 0029D5E1 xor eax, eax
    c.esi = Pop(c);  // 0029D5E3 pop esi
    return Ret(c);  // 0029D5E4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D5C0) { decomp::exact::Zone_FindByName(ctx); }

// ---- from qcommon_glue.cpp ----
// Small engine-core functions that hand their work on: three of the stream's zone loaders (anim trees, dcg, the
// world's collision tree), an allocation from a zone's memory context or the
// heap, a memory context scope entered, the stream memory's slots checked and its table freed, printf into the
// game's fixed strings, a block prefetched, the search path's pack list freed, the skill's cvars from a profile, and
// zlib's init wrappers and its allocator.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt_qcommon_glue(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}
constexpr uint32_t kBreakIfSet = 0x00042460;          // a debug break when the break-on-failure flag is set
constexpr uint32_t kRelocateAnimTrees = 0x002AEAB0;   // Stream_RelocateAnimTrees(esi data; manager)
constexpr uint32_t kRelocateDcg = 0x002CAA40;         // Stream_RelocateDcg(eax data; table, zone)
constexpr uint32_t kLoadWorldTree = 0x002D0C60;       // CM_LoadWorldTree(ebx manager, edi data; zone)

constexpr uint32_t kAnimTreeManager = 0x0095F524;
constexpr uint32_t kDcgTable = 0x0095F500;
constexpr uint32_t kWorldTreeManager = 0x0095F4FC;
}  // namespace

// StreamMem_Free: each of the stream memory's slots checked (a debug break for a slot not in use, or one in use and
// marked in the second map), then its table freed. eax the slot count read last (Z_Free's when it ran), ecx the last
// slot's word index
void StreamMem_Free(uint32_t entry, uint32_t mem) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(mem, 0x10);
    for (uint32_t i = 0; i < ctx.eax; ) {
        const uint32_t bit = 1u << (i & 0x1F);
        const uint32_t word = uint32_t(int32_t(i) >> 5);
        ctx.ecx = word;
        if ((at<uint32_t>(mem, word * 4) & bit) == 0 || (at<uint32_t>(mem, word * 4 + 8) & bit) != 0)
            CallAt_qcommon_glue(entry - 8, kBreakIfSet, {{&X86Context::eax, bit}, {&X86Context::esi, i}, {&X86Context::edi, mem}}, {});
        ctx.eax = at<uint32_t>(mem, 0x10);
        i++;
    }
    const uint32_t table = at<uint32_t>(mem, 0x18);
    if (table != 0) CallAt_qcommon_glue(entry - 8, kZFree, {}, {table});
}
}  // namespace

using decomp::Arg;

// Stream_LoadAtrb: (name, data, size, zone): the anim trees relocated into their manager
DECOMP_HOOKED_FUNC(002AEB70) {
    const uint32_t manager = decomp::title_global<uint32_t>(decomp::kAnimTreeManager);
    decomp::CallAt_qcommon_glue(ctx.esp - 4, decomp::kRelocateAnimTrees, {{&X86Context::eax, manager}, {&X86Context::esi, Arg(ctx, 1)}},
                   {manager});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadDcg: (name, data, size, zone): the dcg relocated into its table at the zone
DECOMP_FUNC(002CABA0) {
    const uint32_t table = decomp::title_global<uint32_t>(decomp::kDcgTable);
    decomp::CallAt_qcommon_glue(ctx.esp, decomp::kRelocateDcg, {{&X86Context::eax, Arg(ctx, 1)}, {&X86Context::ecx, table}},
                   {table, Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCg: (name, data, size, zone): the world's collision tree loaded for the zone
DECOMP_FUNC(002D0D40) {
    decomp::CallAt_qcommon_glue(ctx.esp - 8, decomp::kLoadWorldTree,
                   {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ebx, decomp::title_global<uint32_t>(decomp::kWorldTreeManager)},
                    {&X86Context::edi, Arg(ctx, 1)}},
                   {Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// StreamMem_Free: the stream memory in eax
DECOMP_FUNC(0028EF40) {
    decomp::StreamMem_Free(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_misc.cpp ----
// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.

// Stream_LoadSpace: a zone's space chunk needs no loading: it does nothing
DECOMP_FUNC(0028BEA0) {
    decomp::ReturnCdecl(ctx);
}

// ---- from stream.cpp ----
// The streaming system's small helpers: a point tested against a zone's bounding boxes and the nearest of a volume's
// points, the load progress, the sorted key maps of the zone managers and their empty key, a memory context's stack
// popped, a zone's reference counts over its children, a zone's unloaded child and its priority, a request stepped to
// its next item, the stream memory's slots in use and its free space, a zone record's memory context, ints, floats
// and strings read from a stream in the disc's byte order, and a memory stream's read; also a zone's raw files, the
// search zones' mesh files and +0xa8 maps, and the zones' string maps looked up by name; assets added to the current
// zone's maps (skeletons, clips, anims, mesh files, meshes, textures) and the zone managers' adds, and the pak's zone
// to unload; the pack's relocation chains and tables, a memory context's id push, allocations and frees, the search
// zones listed, and the stream allocation and its free blocks made heaps; the pak's next zone to load, a zone's cell
// meshes released or loaded, a load's progress from its bit masks, the stream memory's use and its n-th block, and
// the pak's load progress passed to its callback, a stream file type's loader, and slots moved between stream
// memories.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFltMax = 0x0082EED0;     // the largest float
constexpr uint32_t kNoDistance = 0x0083EB34;  // -1: a zone with no distance
constexpr uint32_t kFrame = 0x008D9D38;       // the frame counter zones keep their priority by
constexpr uint32_t kSwapBytes = 0x00902269;   // a byte: ints read from streams are byte-swapped
constexpr uint32_t kBreakOnFail = 0x00901AEC;

void Load(X86Xmm& x, uint32_t addr) {
    for (int i = 0; i < 4; i++) x.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
}

// a movss load: the float in lane 0, the others cleared
void LoadSs(X86Xmm& x, uint32_t bits) {
    x.u[0] = bits;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// movmskps: the sign bits of the four lanes
uint32_t SignMask(const X86Xmm& x) {
    uint32_t m = 0;
    for (int i = 0; i < 4; i++) m |= (x.u[i] >> 31) << i;
    return m;
}

// cmpps less than, lane by lane: all ones where a < b (false for NaN)
void CmpLt(X86Xmm& a, const X86Xmm& b) {
    for (int i = 0; i < 4; i++) a.u[i] = a.f[i] < b.f[i] ? 0xFFFFFFFFu : 0;
}
}  // namespace

// Stream_BoundsContainPoint: the point p (16 bytes, aligned) inside the box (min at +0, max at +0x10) on x, y and z;
// returns 1 or 0. x is tested with cmpss less-or-equal (so a NaN fails it), y and z with "not below" (a NaN passes).
// edx the first mask, xmm0..xmm2 as the game leaves them
uint32_t Stream_BoundsContainPoint(X86Context& c, uint32_t p, uint32_t box) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    Load(x0, box);
    Load(x1, p);
    x2 = x1;
    x2.u[0] = x0.f[0] <= x1.f[0] ? 0xFFFFFFFFu : 0;
    c.edx = SignMask(x2);
    if (!(c.edx & 1)) return 0;
    x2 = x1;
    CmpLt(x2, x0);
    if (SignMask(x2) & 6) return 0;
    Load(x0, box + 0x10);
    x2 = x0;
    x2.u[0] = x1.f[0] <= x0.f[0] ? 0xFFFFFFFFu : 0;
    if (!(SignMask(x2) & 1)) return 0;
    CmpLt(x0, x1);
    if (SignMask(x0) & 6) return 0;
    return 1;
}

// Stream_NearestPoint: of the volume's points (count +0x24, their addresses +0x28) the one nearest p (squared
// distance from x, y, z, strictly below the best so far, starting from the largest float); 0 when none is. ecx, edx
// and xmm0..xmm4 as the game leaves them
uint32_t Stream_NearestPoint(X86Context& c, uint32_t volume, uint32_t p) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x3 = c.xmm[3];
    X86Xmm& x4 = c.xmm[4];
    LoadSs(x1, title_global<uint32_t>(kFltMax));
    const uint32_t count = at<uint32_t>(volume, 0x24);
    uint32_t best = 0;
    c.ecx = 0;
    if (count == 0) return best;
    Load(x2, p);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t index = i < at<uint32_t>(volume, 0x24) ? i : 0;
        const uint32_t point = at<uint32_t>(at<uint32_t>(volume, 0x28), index * 4);
        c.edx = point;
        Load(x0, point);
        for (int k = 0; k < 4; k++) {
            const float d = x0.f[k] - x2.f[k];
            x0.f[k] = d * d;
        }
        for (int k = 0; k < 4; k++) x3.u[k] = x0.u[2], x4.u[k] = x0.u[1];
        const float sum = x0.f[0] + x4.f[0];
        LoadSs(x0, Bits(sum + x3.f[0]));
        if (x1.f[0] > x0.f[0]) {
            x1 = x0;
            best = point;
        }
    }
    c.ecx = count;
    return best;
}

// Stream_PickVolumePoint: of the volumes in the list (count +0x24, their addresses +0x28) the nearest point to p of
// the last volume whose box holds p, else 0. The game keeps the answer in its own argument slot (slot). ecx, edx and
// the xmm registers as its calls leave them
uint32_t Stream_PickVolumePoint(X86Context& c, uint32_t list, uint32_t p, uint32_t slot) {
    c.ecx = at<uint32_t>(list, 0x24);
    at<uint32_t>(slot, 0) = 0;
    if (c.ecx == 0) return 0;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0x24); i++) {
        const uint32_t index = i < at<uint32_t>(list, 0x24) ? i : 0;
        const uint32_t volume = at<uint32_t>(at<uint32_t>(list, 0x28), index * 4);
        c.ecx = volume;
        if (Stream_BoundsContainPoint(c, p, volume) & 0xFF) {
            c.edx = p;
            at<uint32_t>(slot, 0) = Stream_NearestPoint(c, volume, p);
        }
    }
    return at<uint32_t>(slot, 0);
}

// Stream_PointInAnyBox: whether p is inside any of the boxes (count +4, 32-byte boxes from the address at +8); the
// result in al over the last test's eax (or the caller's eax when there are none). ecx and edx as the game leaves them
uint32_t Stream_PointInAnyBox(X86Context& c, uint32_t boxes, uint32_t p) {
    const uint32_t count = at<uint32_t>(boxes, 4);
    uint32_t eax = c.eax;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t index = i < count ? i : 0;
        c.ecx = index * 32 + at<uint32_t>(boxes, 8);
        eax = Stream_BoundsContainPoint(c, p, c.ecx);
        if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    }
    return eax & ~0xFFu;
}

// Stream_SetLoadProgress: the record's position (+0) set to value, the load progress in KB (record +4 plus value,
// over 1024) at 0x95f61c and its fraction of the span (+0xc minus +8) at 0x95f618, 0 for an empty span (x87 at the
// game's precision; a negative count gets 2^32 added). eax the bytes (ah the compare's flags), edx the KB, xmm0 the
// span and xmm1 0, as the game leaves them
void Stream_SetLoadProgress(X86Context& c, uint32_t record, uint32_t value) {
    const uint32_t bytes = at<uint32_t>(record, 4) + value;
    at<uint32_t>(record, 0) = value;
    const int32_t kb = Wrap(bytes + ((uint32_t(Wrap(bytes) >> 31) & 0x3FF))) >> 10;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    const float neg = 0.0f - at<float>(record, 8);
    const float span = neg + at<float>(record, 0xC);
    c.xmm[0].f[0] = span;
    title_global<int32_t>(0x0095F61C) = kb;
    if (span == 0.0f) {
        title_global<float>(0x0095F618) = 0.0f;
    } else {
        double v = double(kb);
        if (kb < 0) v = X87(v + double(g(0x0083EB2C)));
        title_global<float>(0x0095F618) = float(X87(v / double(span)));
    }
    // lahf after ucomiss span, 0: ah 0x47 unordered, 0x42 equal, 0x03 less, 0x02 greater
    const uint32_t ah = span != span ? 0x47 : span == 0.0f ? 0x42 : span < 0.0f ? 0x03 : 0x02;
    c.eax = (bytes & 0xFFFF00FFu) | ah << 8, c.edx = uint32_t(kb);
}

// Map_EmptyKey: the shared block of 32 zero bytes the key maps compare their free slots with (cleared on first use);
// a size over 32 breaks into the debugger when that is set
uint32_t Map_EmptyKey(int32_t size) {
    if (size > 0x20) Call(0x00042460, {});
    if (title_global<uint8_t>(0x0090228C) == 0) {
        for (uint32_t a = 0x0090226C; a <= 0x00902288; a += 4) title_global<uint32_t>(a) = 0;
        title_global<uint8_t>(0x0090228C) = 1;
    }
    return 0x0090226C;
}

// UintMap_Find: the value slot of key's entry in the map (count +0, 8-byte entries of key and value from +4, laid out
// as a binary tree in an array: the children of i at 2i+1 and 2i+2, the smaller key to the left); 0 when the search
// meets the end or an empty entry. ecx and edx as the game leaves them
uint32_t UintMap_Find(X86Context& c, uint32_t map, uint32_t key) {
    uint32_t count = at<uint32_t>(map, 0);
    uint32_t i = 0;
    if (count == 0) return 0;
    for (;;) {
        const uint32_t entries = at<uint32_t>(map, 4);
        c.ecx = at<uint32_t>(entries, i * 8);
        c.edx = at<uint32_t>(key, 0);
        if (c.ecx == c.edx) {
            c.ecx = at<uint32_t>(map, 4);
            return c.ecx + i * 8 + 4;
        }
        i = c.ecx < c.edx ? i * 2 + 2 : i * 2 + 1;
        if (i >= count) return 0;
        const uint32_t entry = entries + i * 8;
        const uint32_t empty = Map_EmptyKey(8);
        // repe cmpsd over the entry's two words: ecx the words left, as the game leaves it
        c.ecx = 2;
        bool same = true;
        for (uint32_t k = 0; k < 2 && same; k++) {
            c.ecx--;
            same = at<uint32_t>(entry, k * 4) == at<uint32_t>(empty, k * 4);
        }
        if (same) return 0;
        count = at<uint32_t>(map, 0);
        if (i >= count) return 0;
    }
}

// ZoneTextureMap_Lookup and ZoneMeshFileMap_Lookup: the manager's entry for a name hash (key, or the name's hash
// when key is 0 and there is a name): the address of its record (+4 in the 8-byte records from table, under count)
// or 0; a stored index of -1 is none and an index past the count gives the first. The game keeps the key in its own
// stack slot (slot, below esp). ecx the key and edx as the game leaves them
uint32_t ZoneMap_Lookup(X86Context& c, uint32_t mgr, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot) {
    if (key == 0 && name != 0) key = CallScratch(0x0001D830, {{&X86Context::eax, name}}, {});
    at<uint32_t>(slot, 0) = key;
    uint32_t r = UintMap_Find(c, mgr + map, slot);
    c.ecx = key;
    if (r == 0) return 0;
    r = at<uint32_t>(r, 0);
    if (r == 0xFFFFFFFFu) return 0;
    if (r >= at<uint32_t>(mgr, count)) r = 0;
    c.ecx = at<uint32_t>(mgr, table);
    const uint32_t result = c.ecx + r * 8 + 4;
    c.ecx = key;
    return result;
}

// MemContext_Pop: the top of the context's stack (count +0x374, entries +0x378) returned; then entries popped down to
// and with the -1 mark below them (the index clamped at 0). ecx the count left, as the game leaves it
uint32_t MemContext_Pop(X86Context& c, uint32_t ctx_) {
    auto clamp = [](uint32_t v) { return Wrap(v) <= 0 ? 0u : v; };
    const uint32_t top = at<uint32_t>(ctx_, 0x378 + clamp(at<uint32_t>(ctx_, 0x374) - 1) * 4);
    uint32_t& count = at<uint32_t>(ctx_, 0x374);
    do {
        if (count) count = count - 1;
    } while (at<uint32_t>(ctx_, 0x378 + clamp(count - 1) * 4) != 0xFFFFFFFFu);
    c.ecx = count;
    if (count) c.ecx = count = count - 1;
    return top;
}

// Zone_Release_r (delta -1) and Zone_AddRef_r (+1): the zone's reference count (+0x2c) changed and its children's in
// turn (count +0x1c, their addresses +0x20). eax the child count, ecx and edx as the innermost call leaves them
void Zone_AdjustRefs_r(X86Context& c, uint32_t zone, uint32_t delta) {
    c.ecx = at<uint32_t>(zone, 0x2C) + delta;
    at<uint32_t>(zone, 0x2C) = c.ecx;
    c.eax = at<uint32_t>(zone, 0x1C);
    for (uint32_t i = 0; i < c.eax; i++) {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        c.edx = at<uint32_t>(at<uint32_t>(zone, 0x20), index * 4);
        Zone_AdjustRefs_r(c, c.edx, delta);
        c.eax = at<uint32_t>(zone, 0x1C);
    }
    c.eax = at<uint32_t>(zone, 0x1C);
}

// Zone_FindUnloadedChild: the zone's first child (count +0x1c, addresses +0x20) with no pak slot (+0x28 -1), an
// empty slot in the pak (+0x38 by slot) or a slot whose state (+0xdc) is 3; else 0. ecx and edx (the index) as the
// game leaves them
uint32_t Zone_FindUnloadedChild(X86Context& c, uint32_t zone, uint32_t pak) {
    const uint32_t count = at<uint32_t>(zone, 0x1C);
    c.edx = 0;
    for (; c.edx < count; c.edx++) {
        const uint32_t child = at<uint32_t>(at<uint32_t>(zone, 0x20), (c.edx < count ? c.edx : 0) * 4);
        c.ecx = at<uint32_t>(child, 0x28);
        if (c.ecx == 0xFFFFFFFFu) return child;
        c.ecx = at<uint32_t>(pak, c.ecx * 4 + 0x38);
        if (c.ecx == 0) return child;
        const bool loaded = at<uint32_t>(c.ecx, 0xDC) == 3;
        c.ecx = (c.ecx & ~0xFFu) | uint32_t(loaded);
        if (loaded) return child;
    }
    return 0;
}
void Zone_UpdatePriority(X86Context& c, uint32_t zone);

// Stream_SeekNextItem: the request's place in its file (+0xd8) set to the next item's offset (the item +0xd4 of the
// file's entry +0x80 in the 24-byte entries of +0x7c's +8: the item's 20-byte record and its section's 28-byte base),
// or the request marked done (+0xe0 3, +0xd8 0) past its last item. eax and edx as the game leaves them
void Stream_SeekNextItem(X86Context& c, uint32_t req) {
    const uint32_t off = at<uint32_t>(req, 0x80) * 24;
    const uint32_t item = at<uint32_t>(req, 0xD4);
    const uint32_t file = at<uint32_t>(req, 0x7C);
    if (item == at<uint16_t>(at<uint32_t>(file, 8) + off, 0xE)) {
        at<uint32_t>(req, 0xE0) = 3;
        at<uint32_t>(req, 0xD8) = 0;
        c.eax = off, c.edx = item;
        return;
    }
    const uint32_t entry = at<uint32_t>(file, 8) + off;
    const uint32_t records = at<uint32_t>(entry, 0x14);
    const uint32_t sections = at<uint32_t>(entry, 0x10);
    const uint32_t rec = records + item * 20;
    const uint32_t value = at<uint32_t>(at<uint32_t>(rec, 0xC) * 0x1C + sections, 0x14) + at<uint32_t>(rec, 0x10);
    at<uint32_t>(req, 0xD8) = value;
    c.eax = value, c.edx = rec;
}

// StreamMem_CountUsed: the stream memory's slots (count +0x10) whose bit is set in either of the two bit sets at bits
// (+0 and +8); ecx the last word index and edx the last bit, as the game leaves them
uint32_t StreamMem_CountUsed(X86Context& c, uint32_t mem, uint32_t bits) {
    const uint32_t count = at<uint32_t>(mem, 0x10);
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; i++) {
        c.edx = 1u << (i & 31);
        c.ecx = uint32_t(Wrap(i) >> 5);
        if ((at<uint32_t>(bits, c.ecx * 4) & c.edx) || (at<uint32_t>(bits, c.ecx * 4 + 8) & c.edx)) used++;
    }
    return used;
}

// Stream_ReadInt and Stream_ReadUInt: four bytes read from the stream (its read at vtable +4) into the game's own
// stack slot (slot: the caller's ecx pushed there first, so a short read leaves that), byte-swapped when 0x902269 is
// set. ecx the value and edx as the read and the swap leave them
uint32_t Stream_ReadInt(X86Context& c, uint32_t stream) {
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = slot;
    CallScratch(at<uint32_t>(at<uint32_t>(stream, 0), 4), {{&X86Context::ecx, stream}}, {slot, 4});
    c.esp = entry;
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.edx = (c.edx & ~0xFFu) | ((v >> 16) & 0xFF);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    }
    c.ecx = at<uint32_t>(slot, 0);
    return c.ecx;
}

// Stream_ReadFloat: as Stream_ReadInt, the four bytes then loaded onto the x87 stack (fld). ecx the bits and edx as
// the read and the swap leave them; returns eax as the game leaves it (the read's, its low byte the swap flag or,
// swapped, the value's second byte)
uint32_t Stream_ReadFloat(X86Context& c, uint32_t stream) {
    const uint32_t entry = c.esp;
    const uint32_t slot = entry - 4;
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = slot;
    const uint32_t vt = at<uint32_t>(stream, 0);
    uint32_t eax = CallScratch(at<uint32_t>(vt, 4), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {slot, 4});
    c.esp = entry;
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.edx = (c.edx & ~0xFFu) | ((v >> 16) & 0xFF);
        eax = (eax & ~0xFFu) | ((v >> 8) & 0xFF);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    } else {
        eax &= ~0xFFu;
    }
    c.ecx = at<uint32_t>(slot, 0);
    x87_push(c, double(std::bit_cast<float>(c.ecx)));
    return eax;
}

// Stream_ReadString (buf, len, max): a length read as Stream_ReadInt into the game's own slot (e - 4, the caller's
// ecx first) and stored at *len, then that many bytes read one at a time (into the game's argument slot for len,
// e + 8), the first max kept in buf; buf ended with a 0 when there is room. `e` the stack pointer at entry. Returns
// buf when the 0 was written, else the length (as *len holds it after the last read)
uint32_t Stream_ReadString(X86Context& c, uint32_t stream, uint32_t e) {
    const uint32_t slot = e - 4, byte = e + 8;
    const uint32_t buf = at<uint32_t>(e, 4), len = at<uint32_t>(e, 8);
    const int32_t max = int32_t(at<uint32_t>(e, 12));
    at<uint32_t>(slot, 0) = c.ecx;
    c.esp = e - 20;
    const uint32_t vt = at<uint32_t>(stream, 0);
    CallScratch(at<uint32_t>(vt, 4), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {slot, 4});
    if (title_global<uint8_t>(kSwapBytes)) {
        const uint32_t v = at<uint32_t>(slot, 0);
        c.ecx = (c.ecx & ~0xFFu) | ((v >> 16) & 0xFF);
        c.edx = (c.edx & ~0xFFu) | (v >> 24);
        at<uint32_t>(slot, 0) = __builtin_bswap32(v);
    }
    uint32_t eax = at<uint32_t>(slot, 0);
    at<uint32_t>(len, 0) = eax;
    int32_t i = 0;
    if (int32_t(eax) > 0) {
        do {
            const uint32_t table = at<uint32_t>(stream, 0);
            CallScratch(at<uint32_t>(table, 4), {{&X86Context::eax, byte}, {&X86Context::ecx, stream}, {&X86Context::edx, table}},
                        {byte, 1});
            if (i < max) {
                const uint8_t ch = at<uint8_t>(byte, 0);
                c.ecx = (c.ecx & ~0xFFu) | ch;
                c.edx = buf;
                at<uint8_t>(buf + uint32_t(i), 0) = ch;
            }
            eax = at<uint32_t>(len, 0);
            i++;
        } while (i < int32_t(eax));
    }
    if (i < max) {
        eax = buf;
        at<uint8_t>(buf + uint32_t(i), 0) = 0;
    }
    c.esp = e;
    return eax;
}

// MemStream_Read (buf, n): unless the stream says it is at its end (vtable +8, al), n bytes copied from its data (+4)
// at its position (+0xc) when they fit in its size (+8, compared signed), as rep movsd then rep movsb, and the
// position moved on. `e` the stack pointer at entry. Returns eax as the game leaves it (the end test's at the end, n
// after a copy, the position when the bytes do not fit); ecx and edx as the game leaves them
uint32_t MemStream_Read(X86Context& c, uint32_t stream, uint32_t buf, uint32_t n, uint32_t e) {
    c.esp = e - 4;
    const uint32_t vt = at<uint32_t>(stream, 0);
    const uint32_t eax = CallScratch(at<uint32_t>(vt, 8), {{&X86Context::eax, vt}, {&X86Context::ecx, stream}}, {});
    c.esp = e;
    if (eax & 0xFF) return eax;
    const uint32_t pos = at<uint32_t>(stream, 0xC);
    c.edx = n;
    c.ecx = pos + n;
    if (int32_t(pos + n) > int32_t(at<uint32_t>(stream, 8))) return pos;
    uint32_t src = at<uint32_t>(stream, 4) + pos, dst = buf;
    for (uint32_t k = n >> 2; k; k--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t k = n & 3; k; k--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    at<uint32_t>(stream, 0xC) = pos + n;
    c.ecx = 0;
    return n;
}

// ZoneRecord_GetContext: the zone record's memory context (+0x78), looked up first (0x0028e550 on the manager at
// 0x0095f638, by the record's zone id +0x74) and kept there when it has none; eax, ecx and edx as the lookup leaves
// them when it runs
uint32_t ZoneRecord_GetContext(X86Context& c, uint32_t record) {
    if (at<uint32_t>(record, 0x78) == 0) {
        const uint32_t id = at<uint32_t>(record, 0x74);
        const uint32_t mgr = title_global<uint32_t>(0x0095F638);
        at<uint32_t>(record, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, id}, {&X86Context::ecx, mgr}}, {id});
    }
    return at<uint32_t>(record, 0x78);
}

// StreamMem_HasSpace: the free space of the memory (in edx, passed on) as StreamMem_CountFree (0x0028d150, stdcall)
// writes it into a 16-byte frame local, its +4 compared with the second stack word: the answer in al (0 when the
// size is above it), the rest of eax from the local's address. xmm0 holds the size (movss). The call goes at the
// game's own esp
uint32_t StreamMem_HasSpace(X86Context& c, uint32_t esp0) {
    const uint32_t entry = c.esp;
    c.esp = esp0 - 0x10;
    const uint32_t info = CallScratch(0x0028D150, {}, {esp0 - 0x10});
    c.esp = entry;
    LoadSs(c.xmm[0], kernel::R32(esp0 + 8));
    const bool above = c.xmm[0].f[0] > at<float>(info, 4);
    return (info & ~0xFFu) | (above ? 0u : 1u);
}

// Pack_DecodeRelocWord: a packed relocation word split in two: a negative word is a whole value (bit 30 kept only
// when bit 30 is set) and 0; else its low (31 - bits) bits, sign-extended from their top bit, and the bits above
void Pack_DecodeRelocWord(X86Context& ctx, uint32_t word, uint32_t bits, uint32_t out_low, uint32_t out_high,
                          uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t shift = 0x1Fu - bits;
    if (int32_t(word) < 0) {
        if (!(word & 0x40000000u)) word &= 0x7FFFFFFFu;
        at<uint32_t>(out_low, 0) = word;
        at<uint32_t>(out_high, 0) = 0;
        ctx.eax = out_low, ctx.ecx = out_high;
        return;
    }
    uint32_t low = ((1u << (shift & 31)) - 1) & word;
    const uint32_t sign = ~((1u << ((shift - 1) & 31)) - 1);
    if (low & sign) low |= sign;
    at<uint32_t>(out_low, 0) = low;
    at<uint32_t>(out_high, 0) = (word & 0x7FFFFFFFu) >> (shift & 31);
    ctx.eax = out_high, ctx.ecx = shift, ctx.edx = out_low;
}

// Zone_SetDistance_r: a zone's distance (+0x30) brought down to dist (only when nearer, unless forced), then its child
// zones (+0x1c count, +0x20 list) given the same distance, forced or not by distance; a distance equal to 0x0083eb34
// is passed to the children as 0x0082eed0. Called at the game's own stack positions (esp0 where the return address
// is), as the game writes the distance over its own force argument and passes that slot on.
void Zone_SetDistance_r(X86Context& ctx, uint32_t pak, uint32_t esp0) {
    const uint32_t zone = kernel::R32(esp0 + 4);
    float dist = std::bit_cast<float>(kernel::R32(esp0 + 8));
    const uint8_t force = at<uint8_t>(esp0 + 12, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | force;
    at<uint32_t>(esp0, -4) = ctx.ebp;  // its pushes of ebp and edi
    at<uint32_t>(esp0, -8) = ctx.edi;
    ctx.xmm[0].f[0] = dist;  // movss loads: the lanes above cleared
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (!force && dist > at<float>(zone, 0x30)) return;  // comiss: above
    if (dist > at<float>(zone, 0x30)) dist = at<float>(zone, 0x30);
    at<float>(zone, 0x30) = dist;
    if (dist == g(0x0083EB34)) dist = g(0x0082EED0);  // lahf: equal (not unordered)
    ctx.xmm[0].f[0] = dist;
    at<uint32_t>(esp0, -12) = ctx.esi;
    kernel::W32(esp0 + 12, Bits(dist));
    ctx.eax = at<uint32_t>(zone, 0x1C);
    if (ctx.eax == 0) return;
    at<uint32_t>(esp0, -16) = ctx.ebx;
    const uint32_t child_esp = esp0 - 32;  // its three pushes and the return address
    uint32_t i = 0;
    do {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        ctx.ecx = at<uint32_t>(zone, 0x20);
        ctx.edx = at<uint32_t>(ctx.ecx, index * 4);
        kernel::W32(child_esp + 12, 0);
        kernel::W32(child_esp + 8, Bits(dist));
        kernel::W32(child_esp + 4, ctx.edx);
        kernel::W32(child_esp, 0x0028CA80);
        ctx.ecx = pak;
        const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
        ctx.ebx = Bits(dist), ctx.esi = i, ctx.edi = zone, ctx.ebp = pak;  // the game's registers at its call
        Zone_SetDistance_r(ctx, pak, child_esp);
        ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3];
        ctx.eax = at<uint32_t>(zone, 0x1C);
        i++;
    } while (i < ctx.eax);
    ctx.ecx = pak;
}

// Pak_ResetZoneDistances: every zone of the pak (in esi; +0x18 its zone list: +0x10 count, +0x14 zones) put back to
// the far distance 0x0082eed0 (+0x30), and its second distance (+0x34) too when asked
void Pak_ResetZoneDistances(X86Context& ctx, uint32_t pak, uint8_t both, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    uint32_t list = at<uint32_t>(pak, 0x18) + 0x10;
    ctx.edx = at<uint32_t>(list, 0);
    ctx.ecx = list;
    ctx.eax = 0;
    if (int32_t(ctx.edx) <= 0) return;
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t far = title_global<uint32_t>(0x0082EED0);
    uint32_t i = 0;
    do {
        uint32_t index = i < at<uint32_t>(list, 0) ? i : 0;
        at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x30) = far;
        if (both) {
            list = at<uint32_t>(pak, 0x18) + 0x10;
            index = i < at<uint32_t>(list, 0) ? i : 0;
            at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x34) = far;
        }
        list = at<uint32_t>(pak, 0x18) + 0x10;
        ctx.edx = at<uint32_t>(list, 0);
        i++;
    } while (int32_t(i) < int32_t(ctx.edx));
    ctx.eax = i, ctx.ecx = list;
    ctx.xmm[0].u[0] = far, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// Stream_FindZoneRawFile: a raw file of the pak's zone (the zone's record at pak +0x5c + 4 * zone) found by its
// name's hash (0x0001d830 of the name, 0 for no name) in the zone's file map (+0xd8, found by 0x000231f0): its data
// and size (the record's first two words, the record at +0xe4 + 8 * index + 4, index 0 when out of range +0xe0) into
// *data and *size; false (al 0) for none. The hash is kept in the pushed ecx slot, which the game pops back into ecx
uint32_t Stream_FindZoneRawFile(X86Context& ctx, uint32_t name, uint32_t zone, uint32_t pak, uint32_t esp0) {
    const uint32_t slot = esp0 - 4;
    at<uint32_t>(slot, 0) = zone;
    at<uint32_t>(esp0, -8) = ctx.esi;
    uint32_t eax = name;
    auto fail = [&]() {
        ctx.ecx = at<uint32_t>(slot, 0);
        return eax & ~0xFFu;
    };
    if (zone == 0xFFFFFFFFu) return fail();
    const uint32_t rec = at<uint32_t>(pak + zone * 4, 0x5C);
    if (rec == 0) return fail();
    at<uint32_t>(esp0, -0x0C) = ctx.edi;
    at<uint32_t>(slot, 0) = 0;
    const uint32_t map = rec + 0xD8;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x0C;
    if (name != 0) {
        at<uint32_t>(slot, 0) = CallScratch(0x0001D830, {{&X86Context::eax, name}, {&X86Context::esi, rec},
                                                         {&X86Context::edi, map}}, {});
        kernel::W32(esp0 - 0x10, 0x0028EA47);
    }
    eax = CallScratch(0x000231F0, {{&X86Context::esi, rec}, {&X86Context::edi, map}}, {map, slot});
    ctx.esp = esp;
    kernel::W32(esp0 - 0x18, 0x0028EA56);
    if (eax == 0) return fail();
    eax = at<uint32_t>(eax, 0);
    if (eax == 0xFFFFFFFFu) return fail();
    if (!(eax < at<uint32_t>(rec, 0xE0))) eax = 0;
    ctx.ecx = at<uint32_t>(rec, 0xE4);
    eax = ctx.ecx + eax * 8 + 4;
    if (eax == 0) return fail();
    ctx.edx = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(ctx.edx, 0);
    ctx.edx = at<uint32_t>(esp0, 4);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    eax = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(eax, 4);
    ctx.edx = at<uint32_t>(esp0, 8);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    ctx.ecx = at<uint32_t>(slot, 0);
    return (eax & ~0xFFu) | 1;
}

// Stream_FindMeshFile and Stream_FindMapA8: an asset found by name (ebx: the name's hash +0, its text +4) in the zones
// to search: none while the kind's busy flag is set; the zones listed from the active memory contexts (0x0028ff70, when
// there are any at 0x0095f638) or from the pak's search zones (0x0028fb10 of pak), into the frame's list (its count,
// then up to 0x20 zone ids); then each listed zone's record (zones +0x5c + 4 * id) asked through the kind's finder
// (ecx the hash, eax the text, edi the record). Returns the found entry's first word, or 0; ecx and edx as the game
// leaves them
uint32_t Stream_FindInSearchZones(X86Context& ctx, uint32_t esp0, uint32_t busy, uint32_t finder, uint32_t ret_list,
                                  uint32_t ret_search, uint32_t ret_find) {
    ctx.eax = (ctx.eax & ~0xFFu) | title_global<uint8_t>(busy);
    if (title_global<uint8_t>(busy) != 0) return 0;
    const uint8_t active = at<uint8_t>(esp0, 0x0C);
    ctx.eax = (ctx.eax & ~0xFFu) | active;
    const uint32_t list = esp0 - 0x84;
    at<uint32_t>(esp0, -0x88) = ctx.ebp;
    at<uint32_t>(esp0, -0x8C) = ctx.esi;
    at<uint32_t>(list, 0) = 0;
    int32_t count = 0;
    const uint32_t esp = ctx.esp;
    if (active != 0) {
        ctx.eax = title_global<uint32_t>(0x0095F638);
        if (ctx.eax != 0) {
            ctx.esp = esp0 - 0x8C;
            CallScratch(0x0028FF70, {{&X86Context::ecx, list}, {&X86Context::ebp, 0}}, {list});
            ctx.esp = esp;
            kernel::W32(esp0 - 0x94, ret_list);
            count = at<int32_t>(list, 0);
        }
    } else {
        ctx.esp = esp0 - 0x8C;
        CallScratch(0x0028FB10, {{&X86Context::edx, at<uint32_t>(esp0, 8)}, {&X86Context::esi, list},
                                 {&X86Context::ebp, 0}}, {});
        ctx.esp = esp;
        kernel::W32(esp0 - 0x90, ret_search);
        count = at<int32_t>(list, 0);
    }
    at<uint32_t>(esp0, -0x90) = ctx.edi;
    const uint32_t name = ctx.ebx;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        ctx.edx = at<uint32_t>(esp0, 4);
        const uint32_t rec = at<uint32_t>(ctx.edx + id * 4, 0x5C);
        if (rec == 0) continue;
        ctx.ecx = at<uint32_t>(name, 0);
        ctx.esp = esp0 - 0x90;
        const uint32_t found = CallScratch(finder, {{&X86Context::eax, name + 4}, {&X86Context::edi, rec},
                                                    {&X86Context::esi, uint32_t(i)}, {&X86Context::ebp, uint32_t(count)}}, {});
        ctx.esp = esp;
        kernel::W32(esp0 - 0x94, ret_find);
        if (found != 0) return at<uint32_t>(found, 0);
    }
    return 0;
}

// the zone the active memory context names (0x0095f638: its stack count +0x374, entries +0x378, the top one with the
// index clamped at 0), or -1 when the stack is empty. edx the clamp's mask, as the game leaves it (unchanged when
// the stack is empty)
uint32_t MemContext_CurrentZone(X86Context& c) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F638);
    if (at<uint32_t>(mgr, 0x374) == 0) return 0xFFFFFFFFu;
    const uint32_t top = at<uint32_t>(mgr, 0x374) - 1;
    c.edx = Wrap(top) <= 0 ? 0 : 0xFFFFFFFFu;
    return at<uint32_t>(mgr, 0x378 + (top & c.edx) * 4);
}

// a zone's asset map entry for a key (the name's hash, computed by 0x0001d830 when key is 0 and there is a name):
// the key kept in the game's stack slot, looked up in the map at rec + map (UintMap_Find), and the address of the
// entry's value (+4 in the 8-byte records from rec + table; an index past rec + count gives the first); 0 when the
// key is missing or its index is -1. ecx and edx as the game leaves them
uint32_t ZoneAsset_Slot(X86Context& c, uint32_t rec, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot) {
    at<uint32_t>(slot, 0) = key;
    if (key == 0 && name != 0) at<uint32_t>(slot, 0) = CallScratch(0x0001D830, {{&X86Context::eax, name}}, {});
    uint32_t r = UintMap_Find(c, rec + map, slot);
    if (r == 0) return 0;
    r = at<uint32_t>(r, 0);
    if (r == 0xFFFFFFFFu) return 0;
    if (r >= at<uint32_t>(rec, count)) r = 0;
    c.ecx = at<uint32_t>(rec, table) + r * 8 + 4;
    return c.ecx;
}

// Stream_AddSkelToZone, Stream_AddClipToZone, Stream_AddAnimToZone: the asset (key at asset + key, its name right
// after) put in its kind's map of the current zone's record (pak +0x5c by zone) through the kind's finder (ecx the
// key, eax the name, edi the record); returns the entry's old asset. A missing entry gives a write at address 0, as
// in the game. ecx the old asset, edx as the finder leaves it
uint32_t Stream_AddNamedAssetToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t key, uint32_t finder) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t slot = CallScratch(finder, {{&X86Context::ecx, at<uint32_t>(asset, key)},
                                               {&X86Context::eax, asset + key + 4},
                                               {&X86Context::edi, rec}},
                                      {});
    const uint32_t old = at<uint32_t>(slot, 0);
    at<uint32_t>(slot, 0) = asset;
    c.ecx = old;
    return old;
}

// Stream_AddMeshFileToZone (the asset's key +0, name +4; the map at the record's +0x38), Stream_AddTextureToZone
// (key +0x54, name +0x58; the map at +8) and Stream_AddMeshToZone (the asset by its pointer *ptr, key +0, name +4;
// the map at +0x28): the asset (ptr for a mesh) put in the current zone's map entry, the key kept in the game's
// stack slot; returns the old entry. A missing entry writes at address 0 (a texture just returns 0). ecx the entry
// (0 when missing) and edx as the game leaves them
uint32_t Stream_AddMeshFileToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t slot) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x38, 0x40, 0x44, at<uint32_t>(asset, 0), asset + 4, slot);
    c.ecx = entry;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = asset;
    return old;
}

uint32_t Stream_AddTextureToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t slot) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x08, 0x10, 0x14, at<uint32_t>(asset, 0x54), asset + 0x58, slot);
    if (entry == 0) return 0;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = asset;
    return old;
}

uint32_t Stream_AddMeshToZone(X86Context& c, uint32_t pak, uint32_t ptr, uint32_t slot) {
    const uint32_t asset = at<uint32_t>(ptr, 0);
    const uint32_t key = at<uint32_t>(asset, 0);
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x28, 0x30, 0x34, key, asset + 4, slot);
    c.ecx = entry;
    c.edx = ptr;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = ptr;
    return old;
}

// ZoneTextureManager_Add and the other zone managers' Add: the asset returned as it is while the manager (+9) is not
// keeping per-zone lists; with no current zone (an empty memory context stack or a -1 top) passed on to the
// manager's next handler (+4, its vtable +0xc); else added to the current zone of the pak 0x0095f630 by the kind's
// zone add (pak and asset on the stack, or the pak on the stack and the asset in esi). eax, ecx and edx as the game
// leaves them
uint32_t ZoneManager_Add(X86Context& c, uint32_t mgr, uint32_t asset, uint32_t add, bool asset_in_esi) {
    if (at<uint8_t>(mgr, 9) == 0) return asset;
    const uint32_t ctxmgr = title_global<uint32_t>(0x0095F638);
    c.edx = ctxmgr;
    c.eax = at<uint32_t>(ctxmgr, 0x374);
    bool none = c.eax == 0;
    if (!none) {
        c.eax = c.eax - 1;
        c.ecx = Wrap(c.eax) <= 0 ? 0 : 0xFFFFFFFFu;
        c.eax &= c.ecx;
        none = at<uint32_t>(ctxmgr, 0x378 + c.eax * 4) == 0xFFFFFFFFu;
    }
    if (none) {
        const uint32_t next = at<uint32_t>(mgr, 4);
        c.edx = at<uint32_t>(next, 0);
        return CallScratch(at<uint32_t>(c.edx, 0x0C), {{&X86Context::ecx, next}}, {asset});
    }
    const uint32_t pak = title_global<uint32_t>(0x0095F630);
    if (asset_in_esi) {
        c.ecx = pak;
        return CallScratch(add, {{&X86Context::esi, asset}}, {pak});
    }
    c.ecx = asset, c.edx = pak;
    return CallScratch(add, {}, {pak, asset});
}
namespace {

constexpr uint32_t kDecodeRelocWord = 0x00055B40;   // Pack_DecodeRelocWord(word, bits, &offset, &next)
constexpr uint32_t kRelocateChain = 0x00055AB0;
constexpr uint32_t kMemContextFindById = 0x0028E550; // (ecx context; id)
constexpr uint32_t kMemContextActivate = 0x0028BC50; // (ecx context; zone record)
constexpr uint32_t kHeapSetCurrent = 0x00042CA0;
constexpr uint32_t kHeapMallocTagged = 0x00042C50;  // (tag, size) from the current heap

// Pack_RelocateChain: a chain of words to relocate, from p (in eax) on: each packed word (bits in ebx) says what to
// add to its own address to make it a pointer, and how far on the next word is (0 ends the chain). The game's two
// words of locals are its frame's, below the return address
void Pack_RelocateChain(X86Context& c, uint32_t p, uint32_t bits) {
    const uint32_t esp0 = c.esp;
    const uint32_t offset = esp0 - 8, next = esp0 - 4;
    c.esp = esp0 - 16;  // sub esp, 8; push esi; push edi
    kernel::W32(esp0 - 12, c.esi);
    kernel::W32(esp0 - 16, c.edi);
    const uint32_t esi = c.esi, edi = c.edi;
    c.edi = 0;
    do {
        c.esi = p;
        kernel::W32(offset, 0);
        kernel::W32(next, 0);
        c.edx = at<uint32_t>(p, 0);
        CallScratch(kDecodeRelocWord, {}, {c.edx, bits, offset, next});
        at<uint32_t>(p, 0) = kernel::R32(offset) + p;
        c.eax = kernel::R32(next);
        p += c.eax;
    } while (c.eax != 0);
    c.esp = esp0;
    c.esi = esi, c.edi = edi;
}

// Pack_RelocateTable: a pack's relocation table (count +0, the table +4) moved by base: its address relocated, then
// each chain after the first word (the bits of the packed words) relocated from base on
void Pack_RelocateTable(X86Context& c, uint32_t table, uint32_t base) {
    c.ecx = at<uint32_t>(table, 4) + base;
    at<uint32_t>(table, 4) = c.ecx;
    const uint32_t bits = at<uint32_t>(c.ecx, 0);
    c.eax = at<uint32_t>(table, 0);
    const uint32_t esp0 = c.esp;
    c.esp = esp0 - 16;  // the game's four pushes, so each chain's locals sit where the game's do
    for (uint32_t i = 1; i < c.eax; i++) {
        c.ecx = at<uint32_t>(table, 4);
        const uint32_t chain = at<uint32_t>(c.ecx, i * 4) + base;
        CallScratch(kRelocateChain, {{&X86Context::eax, chain}, {&X86Context::ebx, bits}}, {});
        c.eax = at<uint32_t>(table, 0);
    }
    c.esp = esp0;
}

// MemContext_Push: an id pushed on a memory context's stack (+0x378, count +0x374, 0x80 at most) after a -1 mark;
// an id not already on the stack, when the context has zones (+0x18), makes the id's zone record current instead
// (0x0028e550 finds it, 0x0028bc50 activates it); returns what the game leaves in eax
uint32_t MemContext_Push(X86Context& c, uint32_t mc, uint32_t id) {
    auto push = [&](uint32_t v) {
        c.eax = at<uint32_t>(mc, 0x374);
        if (int32_t(c.eax) < 0x80) {
            at<uint32_t>(mc, 0x378 + c.eax * 4) = v;
            at<uint32_t>(mc, 0x374)++;
        }
    };
    push(0xFFFFFFFFu);
    c.edx = at<uint32_t>(mc, 0x374);
    c.eax = 0;
    bool found = false;
    if (int32_t(c.edx) > 0) {
        for (c.ecx = mc + 0x378;; c.ecx += 4) {
            if (at<uint32_t>(c.ecx, 0) == id) {
                found = true;
                break;
            }
            c.eax++;
            if (int32_t(c.eax) >= int32_t(c.edx)) {
                c.ecx += 4;
                break;
            }
        }
    }
    if (!found) {
        c.eax = at<uint32_t>(mc, 0x18);
        if (c.eax != 0) {
            c.eax = CallScratch(kMemContextFindById, {{&X86Context::ecx, mc}}, {id});
            if (c.eax == 0) return 0;
            return CallScratch(kMemContextActivate, {{&X86Context::ecx, mc}}, {c.eax});
        }
    }
    push(id);
    return c.eax;
}
}  // namespace
}  // namespace

// the chain in eax, the bits in ebx
DECOMP_FUNC(00055AB0) {
    decomp::Pack_RelocateChain(ctx, ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the base on the stack (removed by the function)
DECOMP_FUNC(00055B00) {
    decomp::Pack_RelocateTable(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the memory context in esi, the id in edi
DECOMP_FUNC(0028F6C0) {
    ctx.eax = decomp::MemContext_Push(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

using decomp::Arg;

// the point in eax, the box in ecx
namespace decomp::exact {
static void Stream_BoundsContainPoint(X86Context& c) {
    Push(c, c.ebp);  // 00024CB0 push ebp
    c.ebp = c.esp;  // 00024CB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00024CB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00024CB6 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00024CB9 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00024CBC movaps xmm1, [eax]
    c.xmm[2] = c.xmm[0];  // 00024CBF movaps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00024CC2 movaps [esp], xmm1
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[1].f[0], 2); }  // 00024CC6 cmpss xmm2, xmm1, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 00024CCB movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00024CD0 movaps xmm2, [esp]
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 00024CD4 movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00024D1E;  // 00024CDA jz 0x00024D1E
    c.xmm[2] = c.xmm[1];  // 00024CDC movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 00024CDF cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 00024CE3 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x6u) != 0) goto loc_00024D1E;  // 00024CE8 jnz 0x00024D1E
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00024CEA movaps xmm0, [ecx+0x10]
    c.xmm[2] = c.xmm[1];  // 00024CEE movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00024CF1 movaps [esp], xmm0
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 00024CF5 cmpss xmm2, xmm0, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 00024CFA movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00024CFF movaps xmm2, [esp]
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 00024D03 movmskps eax, xmm2
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00024D1E;  // 00024D08 jz 0x00024D1E
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 00024D0A cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 00024D0E movmskps eax, xmm0
    if (((c.eax & 0xFF) & 0x6u) != 0) goto loc_00024D1E;  // 00024D13 jnz 0x00024D1E
    c.eax = 0x1u;  // 00024D15 mov eax, 0x01
    c.esp = c.ebp;  // 00024D1A mov esp, ebp
    c.ebp = Pop(c);  // 00024D1C pop ebp
    return Ret(c);  // 00024D1D ret
loc_00024D1E:
    c.eax = 0u;  // 00024D1E xor eax, eax
    c.esp = c.ebp;  // 00024D20 mov esp, ebp
    c.ebp = Pop(c);  // 00024D22 pop ebp
    return Ret(c);  // 00024D23 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00024CB0) { decomp::exact::Stream_BoundsContainPoint(ctx); }

// the volume in esi, the point in edx
namespace decomp::exact {
static void Stream_NearestPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00024D30 push ebp
    c.ebp = c.esp;  // 00024D31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00024D33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00024D36 sub esp, 0x18
    LoadSS(c, 1, R32(0x82EED0u));  // 00024D39 movss xmm1, dword ptr [0x0082EED0]
    Push(c, c.ebx);  // 00024D41 push ebx
    Push(c, c.edi);  // 00024D42 push edi
    c.edi = R32(c.esi + 0x24u);  // 00024D43 mov edi, [esi+0x24]
    c.eax = 0u;  // 00024D46 xor eax, eax
    c.ecx = 0u;  // 00024D48 xor ecx, ecx
    if (int32_t(c.edi) == 0) goto loc_00024D99;  // 00024D4C jbe 0x00024D99
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00024D4E movaps xmm2, [edx]
loc_00024D51:
    ua = c.ecx; ub = R32(c.esi + 0x24u);
    c.edx = c.ecx;  // 00024D54 mov edx, ecx
    if (ua >= ub) {  // 00024D56 jb 0x00024D5A
        c.edx = 0u;  // 00024D58 xor edx, edx
    }
    c.ebx = R32(c.esi + 0x28u);  // 00024D5A mov ebx, [esi+0x28]
    c.edx = R32(c.ebx + c.edx * 4);  // 00024D5D mov edx, [ebx+edx*4]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00024D60 movaps xmm0, [edx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00024D63 subps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00024D66 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 00024D69 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 00024D6C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00024D6F shufps xmm3, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00024D73 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00024D77 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00024D7B addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00024D7F movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00024D84 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00024D8D jbe 0x00024D94
        c.xmm[1] = c.xmm[0];  // 00024D8F movaps xmm1, xmm0
        c.eax = c.edx;  // 00024D92 mov eax, edx
    }
    c.ecx = c.ecx + 1u;  // 00024D94 inc ecx
    if (c.ecx < c.edi) goto loc_00024D51;  // 00024D97 jb 0x00024D51
loc_00024D99:
    c.edi = Pop(c);  // 00024D99 pop edi
    c.ebx = Pop(c);  // 00024D9A pop ebx
    c.esp = c.ebp;  // 00024D9B mov esp, ebp
    c.ebp = Pop(c);  // 00024D9D pop ebp
    return Ret(c);  // 00024D9E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00024D30) { decomp::exact::Stream_NearestPoint(ctx); }

// the point in ebx, the list on the stack (removed by the function; the game keeps its answer in that slot)
DECOMP_FUNC(00024DA0) {
    ctx.eax = decomp::Stream_PickVolumePoint(ctx, Arg(ctx, 0), ctx.ebx, ctx.esp + 4);
    ctx.esp += 8;
}

// the boxes in edi, the point on the stack (removed by the function)
DECOMP_FUNC(00024DF0) {
    ctx.eax = decomp::Stream_PointInAnyBox(ctx, ctx.edi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the record in ecx, the value in edx
DECOMP_FUNC(00024E40) {
    decomp::Stream_SetLoadProgress(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// ZoneTextureMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024ED0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x08, 0x10, 0x14, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMeshFileMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024FC0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x38, 0x40, 0x44, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// MemContext_Pop: the context in edx
DECOMP_FUNC(0028C690) {
    ctx.eax = decomp::MemContext_Pop(ctx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Zone_Release_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C780) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 0xFFFFFFFFu);
    ctx.esp += 8;
}

// Zone_AddRef_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C7D0) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 1);
    ctx.esp += 8;
}

// the zone in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028C820) {
    ctx.eax = decomp::Zone_FindUnloadedChild(ctx, ctx.esi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in ecx; the priority in xmm0
DECOMP_FUNC(0028C870) {
    decomp::Zone_UpdatePriority(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the request in ecx
DECOMP_FUNC(0028C240) {
    decomp::Stream_SeekNextItem(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory in ecx, the bit sets in edi
DECOMP_FUNC(0028D480) {
    ctx.eax = decomp::StreamMem_CountUsed(ctx, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadInt: the stream in ecx
DECOMP_FUNC(000557C0) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadFloat: the stream in ecx; the float on the x87 stack
DECOMP_FUNC(00055840) {
    ctx.eax = decomp::Stream_ReadFloat(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadString: the stream in ecx; buf, len and max on the stack (removed by the function)
DECOMP_FUNC(00055880) {
    ctx.eax = decomp::Stream_ReadString(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 4 + 12;
}

// MemStream_Read: the stream in ecx; buf and n on the stack (removed by the function)
DECOMP_FUNC(00055590) {
    using decomp::Arg;
    ctx.eax = decomp::MemStream_Read(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// Stream_ReadUInt: the same code; the stream in ecx
DECOMP_FUNC(00055800) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the zone record in esi
DECOMP_FUNC(0028D8B0) {
    ctx.eax = decomp::ZoneRecord_GetContext(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the memory in edx, four words on the stack (removed by the function)
DECOMP_FUNC(0028D360) {
    ctx.eax = decomp::StreamMem_HasSpace(ctx, ctx.esp);
    ctx.esp += 0x14;
}

// the word, the bit count and the two outputs on the stack
DECOMP_FUNC(00055B40) {
    using decomp::Arg;
    decomp::Pack_DecodeRelocWord(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the pak in ecx; the zone, the distance and the force flag on the stack (removed by the function)
DECOMP_FUNC(0028CA10) {
    decomp::Zone_SetDistance_r(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 16;
}

// the pak in esi, the flag on the stack (removed by the function)
DECOMP_FUNC(0028CA90) {
    decomp::Pak_ResetZoneDistances(ctx, ctx.esi, uint8_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// the name in eax, the zone in ecx, the pak in edx, data and size on the stack (removed by the function)
DECOMP_FUNC(0028EA20) {
    ctx.eax = decomp::Stream_FindZoneRawFile(ctx, ctx.eax, ctx.ecx, ctx.edx, ctx.esp);
    ctx.esp += 12;
}
// Stream_FindMeshFile, Stream_FindMapA8: the name in ebx; the zones, the pak and the active flag on the stack (four
// arguments, removed by the function)
DECOMP_FUNC(00290400) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F635, 0x00024FC0, 0x00290440, 0x00290452,
                                               0x00290482);
    ctx.esp += 0x14;
}

DECOMP_FUNC(00290350) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F636, 0x000250B0, 0x00290390, 0x002903A2,
                                               0x002903D2);
    ctx.esp += 0x14;
}
// the zone in edx; the zones, out, the key (by its slot), one more word and the zone out on the stack (removed by
// the function)
namespace decomp::exact {
// ZoneStringMap_Lookup: a name (the string at key) looked up in the string maps (+8: count, then 8-byte entries of
// name and index; 0x000249a0) of the zones to search from zone (0x0028fb10, into the frame's list); the first found
// gives *out = the record's table (+0x14) at its index (index 0 when out of range +0x10), and *zone_out (when not 0)
// the zone it was found in; else *out = 0. Returns out; ecx and edx as the game leaves them
static void ZoneStringMap_Lookup(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x84u;  // 0002BF80 sub esp, 0x84
    if (c.edx == 0xFFFFFFFFu) {  // 0002BF89 jnz 0x0002BFA1
        c.eax = R32(c.esp + 0x8Cu);  // 0002BF8B mov eax, [esp+0x8C]
        W32(c.eax, 0x0u);  // 0002BF92 mov dword ptr [eax], 0x00
        c.esp = c.esp + 0x84u;  // 0002BF98 add esp, 0x84
        return Ret(c, 0x14);  // 0002BF9E ret 0x14
    }
    Push(c, c.ebx);  // 0002BFA1 push ebx
    Push(c, c.ebp);  // 0002BFA2 push ebp
    Push(c, c.esi);  // 0002BFA3 push esi
    c.ebp = 0u;  // 0002BFA4 xor ebp, ebp
    Push(c, c.edi);  // 0002BFA6 push edi
    c.esi = c.esp + 0x10u;  // 0002BFA7 lea esi, [esp+0x10]
    W32(c.esp + 0x10u, c.ebp);  // 0002BFAB mov [esp+0x10], ebp
    CallAt(c, 0x0028FB10, 0x0002BFB4);  // 0002BFAF call 0x0028FB10
    if (int32_t(R32(c.esp + 0x10u)) <= int32_t(c.ebp)) goto loc_0002BFF5;  // 0002BFB8 jle 0x0002BFF5
    c.ebx = c.ebx;  // 0002BFBA lea ebx, [ebx]
loc_0002BFC0:
    c.edi = R32(c.esp + c.ebp * 4 + 0x14u);  // 0002BFC0 mov edi, [esp+ebp*4+0x14]
    if (c.edi == 0xFFFFFFFFu) goto loc_0002BFEC;  // 0002BFC7 jz 0x0002BFEC
    c.eax = R32(c.esp + 0x98u);  // 0002BFC9 mov eax, [esp+0x98]
    c.esi = R32(c.eax + c.edi * 4 + 0x4u);  // 0002BFD0 mov esi, [eax+edi*4+0x04]
    if (c.esi == 0) goto loc_0002BFEC;  // 0002BFD6 jz 0x0002BFEC
    c.ecx = c.esp + 0xA0u;  // 0002BFD8 lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 0002BFDF push ecx
    c.ebx = c.esi + 0x8u;  // 0002BFE0 lea ebx, [esi+0x08]
    CallAt(c, 0x000249A0, 0x0002BFE8);  // 0002BFE3 call 0x000249A0
    if (c.eax != 0) goto loc_0002C00F;  // 0002BFEA jnz 0x0002C00F
loc_0002BFEC:
    c.eax = R32(c.esp + 0x10u);  // 0002BFEC mov eax, [esp+0x10]
    c.ebp = c.ebp + 1u;  // 0002BFF0 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_0002BFC0;  // 0002BFF3 jl 0x0002BFC0
loc_0002BFF5:
    c.eax = R32(c.esp + 0x9Cu);  // 0002BFF5 mov eax, [esp+0x9C]
    c.edi = Pop(c);  // 0002BFFC pop edi
    c.esi = Pop(c);  // 0002BFFD pop esi
    c.ebp = Pop(c);  // 0002BFFE pop ebp
    W32(c.eax, 0x0u);  // 0002BFFF mov dword ptr [eax], 0x00
    c.ebx = Pop(c);  // 0002C005 pop ebx
    c.esp = c.esp + 0x84u;  // 0002C006 add esp, 0x84
    return Ret(c, 0x14);  // 0002C00C ret 0x14
loc_0002C00F:
    c.ecx = R32(c.esp + 0xA8u);  // 0002C00F mov ecx, [esp+0xA8]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 0002C018 mov eax, [eax]
    if (ua != 0) {  // 0002C01A jz 0x0002C01E
        W32(c.ecx, c.edi);  // 0002C01C mov [ecx], edi
    }
    if (c.eax >= R32(c.esi + 0x10u)) {  // 0002C021 jb 0x0002C025
        c.eax = 0u;  // 0002C023 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 0002C025 mov edx, [esi+0x14]
    c.ecx = R32(c.edx + c.eax * 4);  // 0002C028 mov ecx, [edx+eax*4]
    c.eax = R32(c.esp + 0x9Cu);  // 0002C02B mov eax, [esp+0x9C]
    c.edi = Pop(c);  // 0002C032 pop edi
    c.esi = Pop(c);  // 0002C033 pop esi
    c.ebp = Pop(c);  // 0002C034 pop ebp
    W32(c.eax, c.ecx);  // 0002C035 mov [eax], ecx
    c.ebx = Pop(c);  // 0002C037 pop ebx
    c.esp = c.esp + 0x84u;  // 0002C038 add esp, 0x84
    return Ret(c, 0x14);  // 0002C03E ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(0002BF80) { decomp::exact::ZoneStringMap_Lookup(ctx); }

// Stream_AddSkelToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E690) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025100);
    ctx.esp += 8;
}

// Stream_AddClipToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E740) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025060);
    ctx.esp += 8;
}

// Stream_AddAnimToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E790) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x10, 0x00025010);
    ctx.esp += 8;
}

// Stream_AddMeshFileToZone: the pak and the asset on the stack (removed by the function; the key kept in the
// asset's slot)
DECOMP_FUNC(0028E7E0) {
    ctx.eax = decomp::Stream_AddMeshFileToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// Stream_AddMeshToZone: the pak and the asset's pointer on the stack (removed by the function; the key kept in the
// pak's slot)
DECOMP_FUNC(0028E880) {
    ctx.eax = decomp::Stream_AddMeshToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 12;
}

// Stream_AddTextureToZone: the pak and the asset on the stack (removed by the function; the key kept in the asset's
// slot)
DECOMP_FUNC(0028E930) {
    ctx.eax = decomp::Stream_AddTextureToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// ZoneTextureManager_Add, ZoneMeshFileManager_Add, ZoneMeshManager_Add, ZoneClipManager_Add, ZoneAnimManager_Add,
// ZoneSkelManager_Add: the manager in ecx, the asset on the stack
// (removed by the function)
DECOMP_FUNC(00025B50) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E930, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025BF0) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E7E0, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025C90) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E880, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025D30) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E740, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025E70) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E790, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025F10) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E690, true);
    ctx.esp += 8;
}
namespace decomp {
namespace {

constexpr uint32_t kPak = 0x0095F638;                 // the pak (its zone ids +0x28 and +0x2c, -1 for none)
constexpr uint32_t kCollectSearchZones = 0x0028F850;  // Stream_CollectSearchZones_r(zone, list, &seen)

// one of the pak's zone ids added to a list (count +0, 32 ids from +4) unless the 128-bit seen set (on the game's
// frame) has it; ecx and edx as the game leaves them
void AddPakZone(X86Context& c, uint32_t list, uint32_t id, uint32_t seen, uint32_t X86Context::*mask) {
    c.eax = id;
    if (id == 0xFFFFFFFFu) return;
    c.*mask = 1u << (id & 31);
    c.ecx = uint32_t(int32_t(id) >> 5);
    if ((kernel::R32(seen + c.ecx * 4) & (c.*mask)) != 0) return;
    c.ecx = at<uint32_t>(list, 0);
    if (int32_t(c.ecx) >= 0x20) return;
    at<uint32_t>(list, 4 + c.ecx * 4) = id;
    at<uint32_t>(list, 0)++;
}

// Stream_ListSearchZones: the zones to search from a zone (in edx) listed into esi's list: the zone and those it
// reaches (Stream_CollectSearchZones_r), then the pak's two zones unless already seen; without a pak, the zone only
void Stream_ListSearchZones(X86Context& c, uint32_t zone, uint32_t list) {
    const uint32_t esp0 = c.esp;
    c.ecx = title_global<uint32_t>(kPak);
    if (c.ecx == 0) {
        c.eax = at<uint32_t>(list, 0);
        if (int32_t(c.eax) < 0x20) {
            at<uint32_t>(list, 4 + c.eax * 4) = zone;
            at<uint32_t>(list, 0)++;
        }
        return;
    }
    const uint32_t seen = esp0 - 0x10;  // the game's 16 bytes of locals
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(seen + i, 0);
    kernel::W32(esp0 - 0x14, c.edi);  // push edi
    c.esp = esp0 - 0x14;
    c.eax = seen;
    CallScratch(kCollectSearchZones, {}, {zone, list, seen});
    c.esp = esp0;
    const uint32_t edi = c.edi;
    c.edx = title_global<uint32_t>(kPak);
    const uint32_t pak = c.edx;
    AddPakZone(c, list, at<uint32_t>(pak, 0x28), seen, &X86Context::edi);
    c.edi = edi;
    AddPakZone(c, list, at<uint32_t>(pak, 0x2C), seen, &X86Context::edx);
}
}  // namespace
}  // namespace

// the zone in edx, the list in esi
DECOMP_FUNC(0028FB10) {
    decomp::Stream_ListSearchZones(ctx, ctx.edx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t kHeapSelectByIndex = 0x00042AC0;
constexpr uint32_t kSprintf = 0x001EE901;
constexpr uint32_t kAllocFailedFormat = 0x0083844C;  // the out of memory message's format (the size)
constexpr uint32_t kHeapBreak = 0x00042460;          // an int3 when 0x00901aec is set
constexpr uint32_t kStreamSmallHeap = 0x0095F628;    // the small heap a free block's heap record comes from
constexpr uint32_t kSmallHeapAlloc = 0x00044850;     // SmallHeap_Alloc(ecx; size, flags)
constexpr uint32_t kHeapInit = 0x00042470;           // Heap_Init(heap, start, end, next)

}  // namespace

// StreamMem_CountFree: the stream memory's use (edx: the two bit sets +0 and +8, the slot count +0x10) as four floats
// in out: +4 one per slot set in both sets plus one half for the first slot set in only one; +0, +8 and +0xc 0 (the
// game's frame words). eax and ecx out, edx 0, xmm0 the count, xmm1 1 and xmm2 the half
void StreamMem_CountFree(X86Context& c, uint32_t mem, uint32_t out) {
    const float one = g(0x0083EB20), half = g(0x0083EB24);
    float sum = 0.0f;
    bool halved = false;
    const uint32_t count = at<uint32_t>(mem, 0x10);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t word = uint32_t(int32_t(i) >> 5) * 4, bit = 1u << (i & 31);
        const bool a = (at<uint32_t>(mem, word) & bit) != 0, b = (at<uint32_t>(mem, word + 8) & bit) != 0;
        if (a && b) {
            sum = sum + one;
        } else if (a != b && !halved) {
            halved = true;
            sum = sum + half;
        }
    }
    at<uint32_t>(out, 0) = 0;
    at<float>(out, 4) = sum;
    at<uint32_t>(out, 8) = 0;
    at<uint32_t>(out, 0xC) = 0;
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = c.xmm[2].u[i] = 0;
    c.xmm[0].f[0] = sum, c.xmm[1].f[0] = one, c.xmm[2].f[0] = half;
    c.eax = out, c.ecx = out, c.edx = 0;
}

// StreamMem_GetBlock: the n-th block of the stream memory (mem: slot size +0x14, base +0x18, count +0x10; bits in edi:
// sets +0 and +8): counting first the slots set in both sets, then those set in only one; past them all the count
// itself is taken. out gets its address (base + slot * size, plus half a slot when the first set's bit is clear) and
// its size (halved when only one set has the bit). The n argument's slot keeps the half offset. eax out, ecx the
// halving shift, edx the address
void StreamMem_GetBlock(X86Context& c, uint32_t mem, uint32_t out, uint32_t n_slot, uint32_t bits) {
    const uint32_t count = at<uint32_t>(mem, 0x10), n = at<uint32_t>(n_slot, 0);
    auto bit = [&](uint32_t i, uint32_t set) {
        return (at<uint32_t>(bits, uint32_t(int32_t(i) >> 5) * 4 + set) & (1u << (i & 31))) != 0;
    };
    uint32_t slot = 0xFFFFFFFFu;
    bool found = false;
    for (uint32_t i = 0; i < count && !found; i++)
        if (bit(i, 0) && bit(i, 8) && ++slot == n) slot = i, found = true;
    for (uint32_t i = 0; i < count && !found; i++)
        if (bit(i, 8) != bit(i, 0) && ++slot == n) slot = i, found = true;
    const uint32_t word = uint32_t(int32_t(slot) >> 5) * 4, mask = 1u << (slot & 31);
    const bool first = (at<uint32_t>(bits, word) & mask) != 0;
    at<uint32_t>(n_slot, 0) = first ? 0 : at<uint32_t>(mem, 0x14) >> 1;
    const uint32_t size = at<uint32_t>(mem, 0x14);
    c.edx = size * slot + at<uint32_t>(mem, 0x18) + at<uint32_t>(n_slot, 0);
    const bool second = (at<uint32_t>(bits, word + 8) & mask) != 0;
    c.ecx = second != first ? 1 : 0;
    at<uint32_t>(out, 0) = c.edx;
    at<uint32_t>(out, 4) = size >> c.ecx;
    c.eax = out;
}

// Stream_GetLoadHandler: the loader of a stream file type: the type's name (eax) hashed into a key on the frame
// (0x11060, ecx the key), whose hash picks the loader by the game's compare tree; 0 for none. ecx and edx as the
// hash leaves them
uint32_t Stream_GetLoadHandler(X86Context& c, uint32_t name, uint32_t entry) {
    static const uint32_t kLoaders[][2] = {
        {0x00000D42, 0x0028EE50}, {0x00000CE2, 0x0028EE20}, {0x00000C07, 0x002D0D40}, {0x00018665, 0x002911C0},
        {0x000186F2, 0x0023A1B0}, {0x000194E6, 0x0028FC60}, {0x000195E9, 0x0028E030}, {0x00019C07, 0x002CABA0},
        {0x00019CF3, 0x00290E50}, {0x00019DE7, 0x00299250}, {0x0001A8AC, 0x00290E10}, {0x0001C00E, 0x002EE680},
        {0x0001C267, 0x002B7010}, {0x0001C2E2, 0x0028EE00}, {0x0001E422, 0x00291920}, {0x0001EDC2, 0x00290730},
        {0x00312AE2, 0x0028D120}, {0x00315E22, 0x002AEB70}, {0x0037CEE8, 0x002906F0}, {0x003CCEE8, 0x00290DF0},
        {0x003DBA62, 0x00291300}, {0x06172A73, 0x0028EE80}, {0x0673C1D0, 0x00290E30}, {0x06F24544, 0x0028D0E0},
        {0x07098805, 0x0028BEA0}, {0x073134CC, 0x003393F0}, {0xC05242F2, 0x00298570}, {0xF61019EC, 0x00290920},
        {0xF611354D, 0x00290760}, {0xF6171A08, 0x00290920}, {0xF61820CC, 0x002907F0},
    };
    const uint32_t key = entry - 0x20;
    uint32_t hash;
    {
        const uint32_t esp = c.esp;
        c.esp = entry - 0x20;
        hash = at<uint32_t>(CallScratch(0x00011060, {{&X86Context::ecx, key}}, {name}), 0);
        c.esp = esp;
    }
    for (const auto& l : kLoaders)
        if (l[0] == hash) return l[1];
    return 0;
}

// StreamMem_MoveSlots: slots moved from one stream memory's bit sets (edx: +0, +8) to another's (dst; its slot count
// +0x10): with n -1 all of them, else only the n-th counted; first the slots set in both sets (both bits moved), and
// when none of those was the one, the slots set in only one (that bit moved). The flag of a move, then each slot's
// second bit, is kept in the low byte of dst's own argument slot as the game does. eax as the game leaves it, ecx the
// count (the frame slot pushed as ecx)
void StreamMem_MoveSlots(X86Context& c, uint32_t src, uint32_t dst, uint32_t n, uint32_t entry) {
    const uint32_t flag = entry + 4;  // dst's argument slot, its low byte reused
    auto word = [](uint32_t i) { return uint32_t(int32_t(i) >> 5) * 4; };
    uint32_t counter = 0;
    at<uint8_t>(flag, 0) = 0;
    c.eax = at<uint32_t>(dst, 0x10);
    bool second = c.eax != 0;
    if (c.eax) {
        for (uint32_t i = 0; i < at<uint32_t>(dst, 0x10); i++) {
            const uint32_t w = word(i), bit = 1u << (i & 31);
            if (!(at<uint32_t>(src, w) & bit) || !(at<uint32_t>(src, w + 8) & bit)) continue;
            if (n == 0xFFFFFFFFu || counter == n) {
                at<uint32_t>(src, w) &= ~bit;
                at<uint32_t>(dst, w) |= bit;
                at<uint32_t>(src, w + 8) &= ~bit;
                at<uint32_t>(dst, w + 8) |= bit;
                at<uint8_t>(flag, 0) = 1;
            }
            counter++;
        }
        c.eax = at<uint32_t>(dst, 0x10);
        if (at<uint8_t>(flag, 0) && n != 0xFFFFFFFFu) {
            c.eax = (c.eax & ~0xFFu) | 1;
            second = false;
        }
    }
    if (second) {
        for (uint32_t i = 0; i < at<uint32_t>(dst, 0x10); i++) {
            const uint32_t w = word(i), bit = 1u << (i & 31);
            const bool a = (at<uint32_t>(src, w) & bit) != 0, b = (at<uint32_t>(src, w + 8) & bit) != 0;
            at<uint8_t>(flag, 0) = b;
            if (a == b) continue;
            if (n == 0xFFFFFFFFu || counter == n) {
                if (a) {
                    at<uint32_t>(src, w) &= ~bit;
                    at<uint32_t>(dst, w) |= bit;
                }
                if (b) {
                    at<uint32_t>(src, w + 8) &= ~bit;
                    at<uint32_t>(dst, w + 8) |= bit;
                }
            }
            counter++;
        }
        c.eax = at<uint32_t>(dst, 0x10);
    }
    c.ecx = counter;
}
}  // namespace

// the size in ebx
namespace decomp::exact {
// Stream_Alloc: size bytes (in ebx) under tag 0x1000 from the default heap (made current for it); when there is no
// room, the message formatted (on the game's frame) and the heap break; 0 for 0 bytes
static void Stream_Alloc(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 0028BEB0 sub esp, 0x80
    if (c.ebx == 0) {  // 0028BEB8 jnz 0x0028BEC3
        c.eax = 0u;  // 0028BEBA xor eax, eax
        c.esp = c.esp + 0x80u;  // 0028BEBC add esp, 0x80
        return Ret(c);  // 0028BEC2 ret
    }
    Push(c, c.esi);  // 0028BEC3 push esi
    Push(c, c.edi);  // 0028BEC4 push edi
    Push(c, 0x0u);  // 0028BEC5 push 0x00
    CallAt(c, 0x00042AC0, 0x0028BECC);  // 0028BEC7 call 0x00042AC0
    Push(c, c.ebx);  // 0028BECC push ebx
    Push(c, 0x1000u);  // 0028BECD push 0x1000
    c.edi = c.eax;  // 0028BED2 mov edi, eax
    CallAt(c, 0x00042C50, 0x0028BED9);  // 0028BED4 call 0x00042C50
    Push(c, c.edi);  // 0028BED9 push edi
    c.esi = c.eax;  // 0028BEDA mov esi, eax
    CallAt(c, 0x00042CA0, 0x0028BEE1);  // 0028BEDC call 0x00042CA0
    c.esp = c.esp + 0x10u;  // 0028BEE1 add esp, 0x10
    if (c.esi == 0) {  // 0028BEE6 jnz 0x0028BF00
        Push(c, c.ebx);  // 0028BEE8 push ebx
        c.eax = c.esp + 0xCu;  // 0028BEE9 lea eax, [esp+0x0C]
        Push(c, 0x83844Cu);  // 0028BEED push 0x83844C
        Push(c, c.eax);  // 0028BEF2 push eax
        CallAt(c, 0x001EE901, 0x0028BEF8);  // 0028BEF3 call 0x001EE901
        c.esp = c.esp + 0xCu;  // 0028BEF8 add esp, 0x0C
        CallAt(c, 0x00042460, 0x0028BF00);  // 0028BEFB call 0x00042460
    }
    c.edi = Pop(c);  // 0028BF00 pop edi
    c.eax = c.esi;  // 0028BF01 mov eax, esi
    c.esi = Pop(c);  // 0028BF03 pop esi
    c.esp = c.esp + 0x80u;  // 0028BF04 add esp, 0x80
    return Ret(c);  // 0028BF0A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BEB0) { decomp::exact::Stream_Alloc(ctx); }

// the memory context in esi, the block's start in eax, its size on the stack (removed by the function)
namespace decomp::exact {
// Stream_AddFreeBlock: a free block (start in eax, size on the stack) of more than 0x2000 bytes made a heap of the
// memory context (in esi) while it has fewer than 11: its record from the small heap, its region aligned to 32 bytes
// at the start; 0 back
static void Stream_AddFreeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028C1C0 push ebx
    Push(c, c.ebp);  // 0028C1C1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028C1C2 mov ebp, [esp+0x0C]
    ua = c.ebp; ub = 0x2000u;
    c.ebx = c.eax;  // 0028C1CC mov ebx, eax
    if (ua <= ub) goto loc_0028C224;  // 0028C1CE jbe 0x0028C224
    if (int32_t(R32(c.esi + 0x8Cu)) >= int32_t(0xBu)) goto loc_0028C224;  // 0028C1D7 jnl 0x0028C224
    c.ecx = R32(0x95F628u);  // 0028C1D9 mov ecx, [0x0095F628]
    Push(c, c.edi);  // 0028C1DF push edi
    Push(c, 0x0u);  // 0028C1E0 push 0x00
    Push(c, 0x494u);  // 0028C1E2 push 0x494
    CallAt(c, 0x00044850, 0x0028C1EC);  // 0028C1E7 call 0x00044850
    c.edi = c.eax;  // 0028C1EC mov edi, eax
    c.eax = c.ebx + c.ebp * 1;  // 0028C1EE lea eax, [ebx+ebp*1]
    Push(c, 0x0u);  // 0028C1F1 push 0x00
    Push(c, c.eax);  // 0028C1F3 push eax
    c.ebx = c.ebx + 0x1Fu;  // 0028C1F4 add ebx, 0x1F
    c.ebx = c.ebx & 0xFFFFFFE0u;  // 0028C1F7 and ebx, 0xFFFFFFE0
    Push(c, c.ebx);  // 0028C1FA push ebx
    Push(c, c.edi);  // 0028C1FB push edi
    CallAt(c, 0x00042470, 0x0028C201);  // 0028C1FC call 0x00042470
    c.eax = R32(c.esi + 0x8Cu);  // 0028C201 mov eax, [esi+0x8C]
    c.esp = c.esp + 0x10u;  // 0028C207 add esp, 0x10
    if (int32_t(c.eax) < int32_t(0xCu)) {  // 0028C20D jnl 0x0028C21C
        W32(c.esi + c.eax * 4 + 0x90u, c.edi);  // 0028C20F mov [esi+eax*4+0x90], edi
        W32(c.esi + 0x8Cu, R32(c.esi + 0x8Cu) + 1u);  // 0028C216 inc [esi+0x8C]
    }
    c.edi = Pop(c);  // 0028C21C pop edi
    c.ebp = Pop(c);  // 0028C21D pop ebp
    c.eax = 0u;  // 0028C21E xor eax, eax
    c.ebx = Pop(c);  // 0028C220 pop ebx
    return Ret(c, 0x4);  // 0028C221 ret 0x04
loc_0028C224:
    c.ebp = Pop(c);  // 0028C224 pop ebp
    c.eax = 0u;  // 0028C225 xor eax, eax
    c.ebx = Pop(c);  // 0028C227 pop ebx
    return Ret(c, 0x4);  // 0028C228 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0028C1C0) { decomp::exact::Stream_AddFreeBlock(ctx); }

// the memory in edx; out on the stack, removed by the function
DECOMP_FUNC(0028D150) {
    decomp::StreamMem_CountFree(ctx, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the bits in edi; the memory, out and n on the stack, removed by the function
DECOMP_FUNC(0028D390) {
    decomp::StreamMem_GetBlock(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 12, ctx.edi);
    ctx.esp += 4 + 12;
}

// the type's name in eax; the loader in eax
DECOMP_FUNC(00292420) {
    ctx.eax = decomp::Stream_GetLoadHandler(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the source in edx; the destination and n on the stack, removed by the function
DECOMP_FUNC(0028D4C0) {
    decomp::StreamMem_MoveSlots(ctx, ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// ---- from stream_find.cpp ----
// The streaming system's lookups across zones: a file name hashed into a zone key, and an effect, an asset and a
// texture found in the zones that are loaded (or searched from a zone), and the view position that picks the zones to
// load.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kZoneManager = 0x0095F638;       // the zone manager (0 before it is made)
constexpr uint32_t kCollectLoadedZoneIds = 0x0028CCF0;  // Pak_CollectLoadedZoneIds(esi list)
constexpr uint32_t kListActive = 0x0028FF70;         // MemContext_ListActive(list), removing its argument
constexpr uint32_t kListSearchZones = 0x0028FB10;    // Stream_ListSearchZones(edx zone, esi list)
constexpr uint32_t kStrncpyLen = 0x000442E0;         // Q_strncpyLen(dest, length out, max, src)
constexpr uint32_t kBaseName = 0x00025330;           // FixedStr512_BaseName(eax src, esi dest; 1), removing its argument
constexpr uint32_t kZoneKey = 0x00011060;            // the key of a name (this in ecx; name), removing its argument
constexpr uint32_t kHashFileName = 0x0028EEB0;       // Stream_HashFileName(eax name, edi key)

// the game's esp for calls made below a frame of the game's own size
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// MemContext_ListActive: the zones of the manager's stack (count +0x374, the ids from +0x378, read from the top),
// each once (a 128-bit mask in the game's frame), added to list (a count, then at most 0x20 ids), with the
// manager's two base zones (+0x28, +0x2c) pushed on the global zone manager's stack for the walk and popped after
// (MemContext_Push 0x0028f6c0, MemContext_Pop 0x0028c690). eax, ecx and edx as the game leaves them
void MemContext_ListActive(uint32_t manager, uint32_t list, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t mask = entry - 0x10;
    GameEsp esp(entry - 0x20);
    CallScratch(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(kZoneManager)},
                             {&X86Context::edi, at<uint32_t>(manager, 0x28)}}, {});
    CallScratch(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(kZoneManager)},
                             {&X86Context::edi, at<uint32_t>(manager, 0x2C)}}, {});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(mask, i) = 0;
    ctx.eax = at<uint32_t>(manager, 0x374) - 1;
    for (int32_t n = int32_t(ctx.eax); n >= 0; n--) {
        const uint32_t id = at<uint32_t>(manager + uint32_t(n) * 4, 0x378);
        ctx.edx = id;
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t bit = 1u << (id & 31);
        const uint32_t word = mask + uint32_t(int32_t(id) >> 5) * 4;
        ctx.eax = bit, ctx.ecx = uint32_t(int32_t(id) >> 5);
        if (at<uint32_t>(word, 0) & bit) continue;
        const uint32_t set = at<uint32_t>(word, 0) | bit;
        ctx.ecx = word;
        ctx.eax = at<uint32_t>(list, 0);
        at<uint32_t>(word, 0) = set;
        if (int32_t(ctx.eax) < 0x20) {
            at<uint32_t>(list + ctx.eax * 4, 4) = id;
            at<uint32_t>(list, 0) = at<uint32_t>(list, 0) + 1;
        }
    }
    ctx.edx = title_global<uint32_t>(kZoneManager);
    CallScratch(0x0028C690, {}, {});
    CallScratch(0x0028C690, {}, {});
}

// Stream_SetZoneDistancesFromMask: each zone of a set (ebx: count +0x10, the zones +0x14) given its distance
// (Zone_SetDistance_r 0x0028ca10 on the zone manager, the zone's +0x24): the next of the distances (a count, then
// the values; the first when past the count) for a zone whose bit is set in the 64-bit mask, else 0x0082eed0; 1
// (0x0083eb20) when the cvar 0x00833a4c is set. The game keeps the distance in the slot it saved ecx in, so ecx comes
// back as the last one; eax the count, edx as the last call leaves it
void Stream_SetZoneDistancesFromMask(uint32_t set, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t dists = at<uint32_t>(entry, 0xC);
    GameEsp esp(entry - 0x10);
    uint32_t next = 0;
    ctx.eax = at<uint32_t>(set, 0x10);
    for (uint32_t i = 0; i < at<uint32_t>(set, 0x10); i++) {
        float d;
        if (at<uint32_t>(entry + 4 + uint32_t(int32_t(i) >> 5) * 4, 0) & (1u << (i & 31))) {
            ctx.ecx = dists;
            const uint32_t k = next < at<uint32_t>(dists, 0) ? next : 0;
            ctx.edx = at<uint32_t>(dists, 4);
            d = at<float>(ctx.edx + k * 4, 0);
            next++;
        } else {
            d = g(0x0082EED0);
        }
        const uint32_t k = i < at<uint32_t>(set, 0x10) ? i : 0;
        const uint32_t zone = at<uint32_t>(at<uint32_t>(set, 0x14) + k * 4, 0);
        const uint32_t cvar = CallScratch(0x0029C2D0, {}, {0x00833A4C, 0x0082E098, 0});
        if (at<uint32_t>(cvar, 0x20)) d = g(0x0083EB20);
        ctx.xmm[0].f[0] = d, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<float>(entry, uint32_t(-4)) = d;
        CallScratch(0x0028CA10, {{&X86Context::eax, Bits(d)}, {&X86Context::ecx, title_global<uint32_t>(kZoneManager)}},
                    {at<uint32_t>(zone, 0x24), Bits(d), 0});
        ctx.ecx = Bits(d);
        ctx.eax = at<uint32_t>(set, 0x10);
    }
}

// Stream_SetViewPosition: the view's cell (-1: nothing done) and position (copied to +0x1b0) given to the pak: each
// zone graph node from the first (+0x1cc, linked by +0x3c) gets its visible cell (+0x44) from its cell list (+0x20,
// count +0x1c; 0x00024da0 with the position in ebx) and each of its portals (+0x38, count +0x34) its open flag
// (0x00024df0); when anything changed (or the graph changed: +0x1c8 against +0x1d0, or force) the zone distances are
// worked out again (Stream_UpdateZoneDistances 0x0028fdb0). The game keeps its changed flag in the low byte of the
// pak argument's slot, as here. eax, ecx and edx as the game leaves them
void Stream_SetViewPosition(uint32_t pak, uint32_t cell, uint32_t pos, uint32_t entry) {
    X86Context& c = *t_ctx;
    c.ecx = cell;
    if (cell == 0xFFFFFFFFu) return;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(pak + 0x1B0, i) = at<uint32_t>(pos, i);
    c.edx = at<uint32_t>(pos, 0xC);
    c.eax = at<uint32_t>(pak, 0x1D0);
    const uint32_t dirty = entry + 4;  // the low byte of the pak argument's slot
    at<uint8_t>(dirty, 0) = at<uint32_t>(pak, 0x1C8) != c.eax ? 1 : 0;
    uint32_t idx = at<uint32_t>(pak, 0x1CC);
    at<uint32_t>(pak, 0x1C4) = cell;
    at<uint32_t>(pak, 0x1C8) = c.eax;
    at<uint32_t>(entry, uint32_t(-8)) = idx;
    {
        GameEsp esp(entry - 0x18);
        while (idx != 0xFFFFFFFFu) {
            const uint32_t node = at<uint32_t>(pak + idx * 4, 4);
            const uint32_t old = at<uint32_t>(node, 0x44);
            at<uint32_t>(entry, uint32_t(-4)) = old;
            c.eax = cell < at<uint32_t>(node, 0x1C) ? cell : 0;
            c.ecx = at<uint32_t>(node, 0x20);
            c.edx = at<uint32_t>(c.ecx + c.eax * 4, 0);
            at<uint32_t>(node, 0x44) = CallScratch(0x00024DA0,
                                                   {{&X86Context::ebx, pos}, {&X86Context::esi, node},
                                                    {&X86Context::edi, idx}},
                                                   {c.edx});
            c.eax = at<uint32_t>(node, 0x34);
            if (c.eax) {
                uint32_t n = 0;
                do {
                    c.eax = n < at<uint32_t>(node, 0x34) ? n : 0;
                    c.ecx = at<uint32_t>(node, 0x38);
                    c.edx = pos;
                    const uint32_t item = at<uint32_t>(c.ecx + c.eax * 4, 0);
                    const uint8_t open = uint8_t(CallScratch(0x00024DF0,
                                                             {{&X86Context::ebx, n}, {&X86Context::esi, node},
                                                              {&X86Context::edi, item}},
                                                             {pos}));
                    const uint8_t was = at<uint32_t>(item, 0) != 0 ? 1 : 0;
                    c.ecx = (c.ecx & ~0xFFu) | was;
                    c.edx = open;
                    at<uint32_t>(item, 0) = open;
                    if (open != was) at<uint8_t>(dirty, 0) = 1;
                    c.eax = at<uint32_t>(node, 0x34);
                    n++;
                } while (n < at<uint32_t>(node, 0x34));
            }
            c.eax = old;
            if (old != at<uint32_t>(node, 0x44)) at<uint8_t>(dirty, 0) = 1;
            c.ecx = at<uint32_t>(pak + idx * 4, 4);
            c.eax = at<uint32_t>(c.ecx, 0x3C);
            at<uint32_t>(entry, uint32_t(-8)) = c.eax;
            idx = c.eax;
            cell = at<uint32_t>(entry, 8);
        }
    }
    c.eax = (c.eax & ~0xFFu) | at<uint8_t>(dirty, 0);
    if (!(c.eax & 0xFF)) c.eax = (c.eax & ~0xFFu) | at<uint8_t>(entry, 0x10);
    if (c.eax & 0xFF) {
        GameEsp esp(entry - 0xC);
        CallScratch(0x0028FDB0, {}, {pak});
    }
}

// the zones to search into list (a count, then zone ids): with all, the zone manager's active ones (when there is a
// manager), else the ones searched from zone
void ListZones(bool all, uint32_t zone, uint32_t list) {
    if (all) {
        if (title_global<uint32_t>(kZoneManager))
            CallScratch(kListActive, {{&X86Context::eax, title_global<uint32_t>(kZoneManager)}, {&X86Context::ecx, list}},
                        {list});
    } else {
        CallScratch(kListSearchZones, {{&X86Context::edx, zone}, {&X86Context::esi, list}}, {});
    }
}
}  // namespace

// Stream_HashFileName: the zone key of a file name (0x20 bytes into key): the name copied into a 0x200-byte string
// (at most 0x1fe characters, its length kept in the string's last word), its base name taken, and the key made from
// that; the game's frame from the entry esp. Returns key
uint32_t Stream_HashFileName(uint32_t name, uint32_t key, uint32_t entry) {
    const uint32_t path = entry - 0x400, base = entry - 0x200, hash = entry - 0x420, length = entry - 0x424;
    GameEsp esp(entry - 0x428);
    CallScratch(kStrncpyLen, {}, {path, length, 0x1FE, name});
    at<uint16_t>(path, 0x1FE) = at<uint16_t>(length, 0);
    const uint32_t file = CallScratch(kBaseName, {{&X86Context::eax, path}, {&X86Context::esi, base}}, {1});
    CallScratch(kZoneKey, {{&X86Context::ecx, hash}}, {file});
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(key, i) = at<uint32_t>(hash, i);
    t_ctx->ecx = at<uint32_t>(hash, 0x18), t_ctx->edx = at<uint32_t>(hash, 0x1C);
    return key;
}

// Stream_FindEffect: an effect by its key (ebx: its hash +0, name +4) in the pak's zones (their effect maps at
// +0x5c by zone id, looked up by 0x00025150): the loaded zones, then with all the active ones, else those searched
// from zone; the first found (the map's value), else 0
uint32_t Stream_FindEffect(uint32_t key, uint32_t pak, uint32_t zone, bool all, uint32_t entry) {
    const uint32_t list = entry - 0x84;
    GameEsp esp(entry - 0x90);
    at<uint32_t>(list, 0) = 0;
    CallScratch(kCollectLoadedZoneIds, {{&X86Context::esi, list}}, {});
    ListZones(all, zone, list);
    const int32_t count = at<int32_t>(list, 0);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        t_ctx->edx = pak;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00025150,
            {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::edx, pak}, {&X86Context::eax, key + 4},
             {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}

// Stream_FindInZones: an asset by its key (hash +0, name +4) in the pak's zones' maps (+0x5c by zone id, looked up
// by 0x00024f70): with all the active zones, else those searched from zone (no loaded zones first); the map's value,
// else 0
uint32_t Stream_FindInZones(uint32_t key, bool all, uint32_t pak, uint32_t zone, uint32_t entry) {
    const uint32_t list = entry - 0x84;
    GameEsp esp(entry - 0x94);
    at<uint32_t>(list, 0) = 0;
    ListZones(all, zone, list);
    for (int32_t i = 0; i < at<int32_t>(list, 0); i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        t_ctx->edx = pak;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00024F70,
            {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::edx, pak}, {&X86Context::eax, key + 4},
             {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}

// Stream_FindTexture: a texture by its file name (+4 of name) in the pak's zones' texture maps (+0x5c by zone id,
// looked up by ZoneTextureMap_Lookup 0x00024ed0 with the name's zone key): 0 while the streaming is off
// (0x0095f634); with all the active zones (none without a manager), else those searched from zone; the map's value,
// else 0
uint32_t Stream_FindTexture(uint32_t pak, uint32_t zone, uint32_t name, bool all, uint32_t entry) {
    if (title_global<uint8_t>(0x0095F634)) return 0;
    const uint32_t key = entry - 0xA4, list = entry - 0x84;
    GameEsp esp(entry - 0xB4);
    CallScratch(kHashFileName, {{&X86Context::eax, name + 4}, {&X86Context::edi, key}}, {});
    at<uint32_t>(list, 0) = 0;
    int32_t count = 0;
    if (all) {
        if (title_global<uint32_t>(kZoneManager)) {
            CallScratch(kListActive, {{&X86Context::eax, title_global<uint32_t>(kZoneManager)}, {&X86Context::ecx, list}},
                        {list});
            count = at<int32_t>(list, 0);
        }
    } else {
        CallScratch(kListSearchZones, {{&X86Context::edx, zone}, {&X86Context::esi, list}}, {});
        count = at<int32_t>(list, 0);
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00024ED0, {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::eax, key + 4}, {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}
}  // namespace

// the name in eax, the key out in edi; the key in eax
DECOMP_FUNC(0028EEB0) {
    ctx.eax = decomp::Stream_HashFileName(ctx.eax, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the key in ebx; the pak, the zone, the all flag (a byte) and an unused word on the stack, removed on return
DECOMP_FUNC(00290150) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindEffect(ctx.ebx, Arg(ctx, 0), Arg(ctx, 1), (Arg(ctx, 2) & 0xFF) != 0, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// the all flag in al, the key in ecx; the pak, the zone and an unused word on the stack, removed on return
DECOMP_FUNC(002904B0) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindInZones(ctx.ecx, (ctx.eax & 0xFF) != 0, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 0x0C;
}

// the pak, the zone, the name, the all flag (a byte) and an unused word on the stack, removed on return
DECOMP_FUNC(00290620) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindTexture(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), (Arg(ctx, 3) & 0xFF) != 0, ctx.esp);
    ctx.esp += 4 + 0x14;
}

// the pak, the cell, the position and the force flag (a byte) on the stack, removed on return
DECOMP_FUNC(002914F0) {
    decomp::Stream_SetViewPosition(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp);
    ctx.esp += 4 + 0x10;
}

// the manager in eax, the list on the stack (removed by the function)
DECOMP_FUNC(0028FF70) {
    decomp::MemContext_ListActive(ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the zone set in ebx; the mask's two words and the distances on the stack (removed by the function)
DECOMP_FUNC(0028FD00) {
    decomp::Stream_SetZoneDistancesFromMask(ctx.ebx, ctx.esp);
    ctx.esp += 4 + 0x0C;
}

// ---- from stream_load.cpp ----
// The streaming system's loaders of a zone's small files: each file's offsets turned into addresses (relocated
// against the file's own start), its pointer table fixed up, its parts resolved and the file put in its manager's
// slot; and the zone list file (.fli), the bounding boxes (.zbb), the font (.fdf) and the path (.zpth) handed on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kRelocateTable = 0x00055B00;  // PtrTable_Relocate(ecx table; base), removing its argument
uint32_t Reloc(uint32_t data, uint32_t off) {
    const uint32_t v = at<uint32_t>(data, off) + data;
    at<uint32_t>(data, off) = v;
    return v;
}

// a file whose pointer table's offset is at +off: the table relocated against the file
void RelocateTable(uint32_t data, uint32_t off) {
    const uint32_t table = Reloc(data, off);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}}, {data});
}
}  // namespace

// Stream_LoadLgrid: a light grid's four offsets relocated, the grid put in its manager's slot. eax the grid, ecx
// the slot, edx the manager
void Stream_LoadLgrid(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x00);
    Reloc(data, 0x08);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = title_global<uint32_t>(0x0095F6A0);
    ctx.ecx = slot;
    at<uint32_t>(ctx.edx, 4 + slot * 4) = data;
    ctx.eax = data;
}

// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(uint32_t manager_va, uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(manager_va);
    RelocateTable(data, 0x18);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadIb: an index buffer (pointer table at +0xe8) put in the texture manager's slot +0x5c. eax the slot
void Stream_LoadIb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0xE8);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 0x5C + slot * 4) = data;
}

// Stream_LoadBmips: the mip bank (pointer table at +0x14) given its slot (+8) and made the texture manager's
// (+0x58). eax the slot
void Stream_LoadBmips(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0x14);
    t_ctx->eax = slot;
    at<uint32_t>(data, 0x08) = slot;
    at<uint32_t>(manager, 0x58) = data;
}

// Stream_LoadLpth: a path file's four offsets relocated; a type 9 file is made the game's level path (+0x194 of
// the level) and the level's path set up. eax the file (or the setup's result), ecx its type, edx the last offset
void Stream_LoadLpth(uint32_t data) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x14);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = Reloc(data, 0x1C);
    ctx.ecx = at<uint32_t>(data, 0);
    ctx.eax = data;
    if (ctx.ecx == 9) {
        const uint32_t level = title_global<uint32_t>(0x0095F4F4);
        at<uint32_t>(level, 0x194) = data;
        CallScratch(0x002C0B80, {{&X86Context::eax, data}, {&X86Context::esi, level}}, {});
    }
}

// Stream_LoadXmb: a model's table (+0x18) relocated, its parts resolved (Stream_ResolveXmbParts, the model in ebx),
// the model put in its manager's slot
void Stream_LoadXmb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6AC);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {data});
    CallScratch(0x0023CFB0, {{&X86Context::ebx, data}, {&X86Context::esi, manager}, {&X86Context::edi, slot}}, {slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadXmpb: a skinned model's table (+0x18) relocated, its skeletons resolved (Stream_ResolveXmpbSkeletons),
// the model put in its manager's slot
void Stream_LoadXmpb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6B0);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::ebx, table}, {&X86Context::esi, data},
                                 {&X86Context::edi, manager}}, {data});
    CallScratch(0x00241D00, {{&X86Context::ebx, slot}, {&X86Context::esi, data}, {&X86Context::edi, manager}},
                {data, slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}
}  // namespace

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot

DECOMP_FUNC(0028D0E0) {
    decomp::Stream_LoadLgrid(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028D120) {
    decomp::Stream_LoadTabled(0x0095F718, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFli: the list file read for the zone manager (Pak_ParseFli: the file in eax, the zone manager in ecx)
DECOMP_FUNC(0028E030) {
    decomp::CallScratch(0x0028CBD0, {{&X86Context::eax, decomp::Arg(ctx, 1)},
                                     {&X86Context::ecx, decomp::title_global<uint32_t>(0x0095F638)}}, {});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE20) {
    decomp::Stream_LoadTabled(0x0095F5A8, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE50) {
    decomp::Stream_LoadIb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE80) {
    decomp::Stream_LoadBmips(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFdf: the font registered with the texture manager (Stream_RegisterFont, the zone in ebx)
DECOMP_FUNC(0028FC60) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x0028FBE0, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F630)}, {&X86Context::ebx, Arg(ctx, 0)}},
                                  {decomp::title_global<uint32_t>(0x0095F630), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002906F0) {
    decomp::Stream_LoadLpth(decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290730) {
    decomp::Stream_LoadXmb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZpth: the zone's path file handed to the level (0x2c6030: the file in eax, the size in ebx)
DECOMP_FUNC(00290DF0) {
    using decomp::Arg;
    decomp::CallScratch(0x002C6030, {{&X86Context::eax, Arg(ctx, 0)}, {&X86Context::ebx, Arg(ctx, 1)}},
                        {decomp::title_global<uint32_t>(0x0095F4F4)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00291300) {
    decomp::Stream_LoadXmpb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZbb: the zone's bounding boxes parsed (Stream_ParseZbb, removing its arguments)
DECOMP_FUNC(00291920) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x00291610, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F640)}}, {decomp::title_global<uint32_t>(0x0095F640), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCfgstr and Stream_LoadDlg: config strings and dialogs, a pointer table at +0x18, put in their managers'
// slots
DECOMP_FUNC(00298570) {
    decomp::Stream_LoadTabled(0x0095F5D4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00299250) {
    decomp::Stream_LoadTabled(0x0095F5AC, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// ---- from stream_managers.cpp ----
// The zone managers' finds (texture, mesh file, mesh, anim, skeleton): the wrapped manager asked first (its vtable
// slot 2), and when it has none or finds nothing, the streamed zones (0x95f630) searched by the matching Stream_Find
// function, any zone (-1), its last flag false.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them. The game makes its
// false flag by clearing the low byte of the name's argument slot and pushing the slot; that byte is cleared here too.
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
}  // namespace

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

// ---- from stream_misc.cpp ----
// The streaming system's smaller pieces: loaders of a zone's sprite groups, skeletons, animations, meshes, textures
// and fonts (each made in its zone), anim trees, decal groups, tree nodes and path data relocated, model parts
// resolved, a zone's records relocated and turned back into offsets, a stream memory context's free blocks, a fixed
// string's base name, a sound bank slot's copy, and zone ids given by name.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kAssert = 0x00042460;         // the game's assert: int3 when the debug byte is set
constexpr uint32_t kZoneManager_stream_misc = 0x0095F638;

// the zone on top of a zone manager's stack of zones (count +0x374, entries +0x378): the last entry (the first when
// the count is 0 or less after the decrement); ecx and edx as the game's index masking leaves them
uint32_t ZoneStackTop(uint32_t mgr, uint32_t count_off, uint32_t& mask) {
    int32_t i = int32_t(at<uint32_t>(mgr, count_off)) - 1;
    mask = (i <= 0) ? 0u : 0xFFFFFFFFu;
    i &= int32_t(mask);
    return at<uint32_t>(mgr, count_off + 4 + uint32_t(i) * 4);
}
}  // namespace

// Stream_LoadSpg: a sprite group put in the first free one of the 32 entries (12 bytes from +4, -1 free) of its
// table: the slot and the group kept, the group's pointer table (+0x18) relocated against it. With none free the
// game asserts and writes through a null entry
void Stream_LoadSpg(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = title_global<uint32_t>(0x0095F564);
    uint32_t entry = 0;
    uint32_t i = 0;
    for (; int32_t(i) < 0x20; i++) {
        if (at<uint32_t>(table + 4 + i * 12, 0) == 0xFFFFFFFFu) break;
    }
    if (i < 0x20) {
        entry = table + 4 + i * 12;
    } else {
        CallScratch(kAssert, {{&X86Context::eax, i}, {&X86Context::ecx, table + 4 + i * 12}, {&X86Context::edx, table}},
                    {});
        entry = 0;
    }
    at<uint32_t>(entry, 0) = slot;
    at<uint32_t>(entry, 8) = data;
    const uint32_t ptrs = at<uint32_t>(data, 0x18) + data;
    at<uint32_t>(data, 0x18) = ptrs;
    ctx.eax = CallScratch(kRelocateTable, {{&X86Context::eax, data}, {&X86Context::ecx, ptrs}, {&X86Context::edx, ptrs}},
                          {data});
}

// MemContext_AddFreeBlock: a block handed to the context's free list (0x28c1c0, which may make a block record but answers 0);
// the record made is linked after the context's last block record (+0x490 the next) when there is one. The answer the
// new record (eax)
uint32_t MemContext_AddFreeBlock(uint32_t context, uint32_t block, uint32_t edx) {
    X86Context& ctx = *t_ctx;
    uint32_t last = 0;
    uint32_t ecx = ctx.ecx;
    if (at<uint32_t>(context, 0x8C)) last = ZoneStackTop(context, 0x8C, ecx);
    const uint32_t rec = CallScratch(0x0028C1C0, {{&X86Context::eax, block}, {&X86Context::ecx, ecx},
                                                  {&X86Context::edx, edx}, {&X86Context::esi, context},
                                                  {&X86Context::edi, last}}, {edx});
    if (rec && last) {
        ctx.ecx = at<uint32_t>(last, 0x490);
        at<uint32_t>(rec, 0x490) = ctx.ecx;
        at<uint32_t>(last, 0x490) = rec;
    }
    return rec;
}

// FixedStr512_BaseName: a path's base name (0x44500, into a 512-byte string on the stack) copied into the fixed
// string in esi (0x44370, its length word at +0x1fe); the answer esi
uint32_t FixedStr512_BaseName(uint32_t dst, uint32_t src, uint32_t arg, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x208;
    GameEsp esp(frame);
    at<uint16_t>(frame, 0x206) = 0;
    at<uint8_t>(frame, 8) = 0;
    CallScratch(0x00044500, {{&X86Context::eax, frame + 4}, {&X86Context::ecx, frame + 8},
                             {&X86Context::edx, at<uint16_t>(src, 0x1FE)}},
                {frame + 8, frame + 4, src, at<uint16_t>(src, 0x1FE), arg});
    const uint32_t len = at<uint32_t>(frame, 4);
    at<uint16_t>(frame, 0x206) = uint16_t(len);
    CallScratch(0x00044370, {{&X86Context::eax, frame + 8}, {&X86Context::ecx, frame}, {&X86Context::edx, len & 0xFFFF}},
                {dst, frame, 0x1FE, frame + 8, len & 0xFFFF});
    const uint16_t n = at<uint16_t>(frame, 0);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | n;
    at<uint16_t>(dst, 0x1FE) = n;
    return dst;
}
namespace {
// the zone a loader works in made current (esp the game's at the call): the loading flags (0x95f5d0, 0x95f5d1) set
// and the zone pushed on the zone manager's stack (0x28f6c0: the manager in esi, the zone in edi); the old flag byte
// is the answer, eax's low byte as the game's byte load leaves it
uint8_t ZoneBegin(uint32_t esp, uint32_t zone, uint32_t ebx, bool byte_in_ebx) {
    X86Context& ctx = *t_ctx;
    const uint8_t old = title_global<uint8_t>(0x0095F5D0);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = 1;
    if (byte_in_ebx) ebx = (ebx & ~0xFFu) | old;
    GameEsp game(esp);
    CallScratch(0x0028F6C0, {{&X86Context::eax, (ctx.eax & ~0xFFu) | old}, {&X86Context::ebx, ebx},
                             {&X86Context::esi, title_global<uint32_t>(kZoneManager_stream_misc)}, {&X86Context::edi, zone}}, {});
    return old;
}

// the loader's zone popped again (0x28c690: the manager in edx) with the flag byte put back
void ZoneEnd(uint32_t esp, uint8_t old, std::initializer_list<RegArg> regs) {
    X86Context& ctx = *t_ctx;
    ctx.edx = title_global<uint32_t>(kZoneManager_stream_misc);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = old;
    GameEsp game(esp);
    CallScratch(0x0028C690, regs, {});
}
}  // namespace

// Stream_LoadXbskel: a skeleton file loaded (0x8e130), in its zone when it has one (not -1). Without a zone the game
// reads a never-written byte of its frame for the flag byte it then does not use
void Stream_LoadXbskel(uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x14, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 4, 0);
    }
    {
        GameEsp game(entry - 0x10);
        CallScratch(0x0008E130, {{&X86Context::eax, data}, {&X86Context::ebx, ebx}, {&X86Context::edi, zone}}, {data});
    }
    if (zone != 0xFFFFFFFFu) ZoneEnd(entry, uint8_t(ebx), {});
}

// Stream_LoadXbanim: an animation file loaded (0x8dbb0) under its name (0x28eeb0 into a string on the frame), the
// load counter 0x8d508c counted up; in its zone when it has one
void Stream_LoadXbanim(uint32_t name, uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x38, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 0x24, 0);
    }
    const uint32_t buf = entry - 0x20;
    const uint32_t count = title_global<uint32_t>(0x008D508C) + 1;
    title_global<uint32_t>(0x008D508C) = count;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebx, ebx}, {&X86Context::ebp, zone},
                                 {&X86Context::edi, buf}}, {});
        CallScratch(0x0008DBB0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::ebx, ebx},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
    }
    if (zone != 0xFFFFFFFFu)
        ZoneEnd(entry - 0x34, uint8_t(ebx), {{&X86Context::ebx, ebx}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}});
}

// Stream_LoadMeshFile: a mesh file loaded (0x68230) under its name after its data is made read only (0x1e76aa); its
// meshes (+0x138, linked by +0x38) flagged 0x1000000; in its zone when it has one
void Stream_LoadMeshFile(uint32_t name, uint32_t data, uint32_t size, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    uint32_t mesh;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        CallScratch(0x001E76AA, {{&X86Context::eax, size}, {&X86Context::esi, data}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                    {data, size, 0x400});
        const uint32_t file = CallScratch(0x00068230, {{&X86Context::ecx, buf}, {&X86Context::esi, data},
                                                       {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
        mesh = at<uint32_t>(file, 0x138);
    }
    ctx.eax = mesh;
    if (mesh) {
        ctx.ecx = 0x1000000;
        for (; mesh; mesh = at<uint32_t>(mesh, 0x38)) at<uint32_t>(mesh, 4) |= 0x1000000;
        ctx.eax = 0;
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_LoadTexture: a texture loaded (0x635a0) under its name (ebx; a name starting with the three characters at
// 0x83843c gets a 'p' first), the static default name string (0x98bc98) made once; in its zone when it has one
void Stream_LoadTexture(uint32_t zone_arg, uint32_t data, uint32_t zone, uint32_t slot, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    {
        GameEsp game(entry - 0x30);
        if (!CallScratch(0x001EEAF0, {{&X86Context::ebp, zone}}, {name, 0x0083843C, 3})) at<uint8_t>(name, 0) = 0x70;
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        if (!(title_global<uint32_t>(0x0098BCB8) & 1)) {
            title_global<uint32_t>(0x0098BCB8) |= 1;
            CallScratch(0x00011060, {{&X86Context::ecx, 0x0098BC98}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                        {0x00838434});
        }
        CallScratch(0x000635A0, {{&X86Context::eax, buf}, {&X86Context::ecx, zone_arg}, {&X86Context::edx, slot},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, slot, zone_arg, data});
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.ecx = (ctx.ecx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_RegisterFont: a font file loaded (0x658f0) under the zone's name (ebx; 0x28eeb0 into a string on the frame)
// and kept in the texture manager's record of its slot (0x24f20); its name (31 characters) found among the 8 font
// names (0x30f2b0), the font put in that table slot (0x95f8d4) marked loaded (0x95f90c)
uint32_t Stream_RegisterFont(uint32_t manager, uint32_t data, uint32_t slot, uint32_t zone, uint32_t entry) {
    const uint32_t frame = entry - 0x48;
    GameEsp game(frame);
    const uint32_t buf = frame + 8;
    CallScratch(0x0028EEB0, {{&X86Context::eax, zone}, {&X86Context::edi, buf}}, {});
    const uint32_t font = CallScratch(0x000658F0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::edi, buf}},
                                      {buf, data});
    if (!font) return 0;
    const uint32_t rec = at<uint32_t>(manager + slot * 4, 0x5C);
    const uint32_t ptr = CallScratch(0x00024F20, {{&X86Context::eax, frame + 0xC}, {&X86Context::ecx, at<uint32_t>(frame, 8)}, {&X86Context::edx, manager},
                                                  {&X86Context::esi, font}, {&X86Context::edi, rec}}, {});
    at<uint32_t>(ptr, 0) = font;
    const uint32_t name = frame + 0x28;
    CallScratch(0x001EED80, {{&X86Context::eax, ptr}, {&X86Context::ecx, name}, {&X86Context::esi, font},
                             {&X86Context::edi, rec}}, {name, zone, 0x1F});
    at<uint8_t>(frame, 0x47) = 0;
    const uint32_t i = CallScratch(0x0030F2B0, {{&X86Context::eax, name}, {&X86Context::esi, font}, {&X86Context::edi, rec}},
                                   {1});
    if (i != 8) {
        title_global<uint32_t>(0x0095F8D4 + i * 4) = font;
        title_global<uint8_t>(0x0095F90C + i) = 1;
    }
    return i;
}

// Stream_RelocateAnimTrees: an anim tree file (esi): its table (+8) relocated, the file kept at +4 of the given
// record, and every tree's (12 bytes from +4: count +4, nodes +8) nodes (0x38 bytes) given clear +0x24 and +0x28
void Stream_RelocateAnimTrees(uint32_t file, uint32_t rec) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = at<uint32_t>(file, 8) + file;
    at<uint32_t>(file, 8) = table;
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {file});
    ctx.eax = rec;
    at<uint32_t>(rec, 4) = file;
    ctx.ecx = at<uint32_t>(file, 0);
    for (uint32_t i = 0; i < ctx.ecx; i++) {
        const uint32_t tree = at<uint32_t>(file, 4) + i * 12;
        ctx.edx = tree;
        ctx.eax = at<uint32_t>(tree, 4);
        ctx.ecx = 0;
        for (; ctx.ecx < ctx.eax; ctx.ecx++) {
            const uint32_t node = ctx.ecx * 0x38 + at<uint32_t>(tree, 8);
            at<uint32_t>(node, 0x28) = 0;
            at<uint32_t>(node, 0x24) = 0;
            ctx.eax = at<uint32_t>(tree, 4);
        }
        ctx.ecx = at<uint32_t>(file, 0);
    }
}

// Stream_UnrelocateZone: a zone's records (count +0xc, 0x18 bytes from +8) turned back into offsets from the zone:
// each record's entries (count the word +0xe, 0x14 bytes from +0x14; their second pointer kept 0 when 0) and its two
// pointers +0x10 and +0x14, then the records' own pointer. eax and ecx the count of records
void Stream_UnrelocateZone(uint32_t zone) {
    X86Context& ctx = *t_ctx;
    uint32_t k = 0;
    if (at<uint32_t>(zone, 0x0C)) {
        do {
            const uint32_t rec = at<uint32_t>(zone, 8) + k * 0x18;
            for (int32_t n = 0; n < int32_t(at<uint16_t>(rec, 0x0E)); n++) {
                const uint32_t e = at<uint32_t>(rec, 0x14) + uint32_t(n) * 0x14;
                at<uint32_t>(e, 0) = at<uint32_t>(e, 0) - zone;
                uint32_t p = at<uint32_t>(e, 4);
                p = p ? p - zone : 0;
                ctx.edx = p;
                at<uint32_t>(e, 4) = p;
            }
            at<uint32_t>(rec, 0x10) = at<uint32_t>(rec, 0x10) - zone;
            at<uint32_t>(rec, 0x14) = at<uint32_t>(rec, 0x14) - zone;
            k++;
        } while (k < at<uint32_t>(zone, 0x0C));
    }
    at<uint32_t>(zone, 8) = at<uint32_t>(zone, 8) - zone;
    ctx.eax = k;
    ctx.ecx = k;
}


// Stream_RelocateZone: a zone's records (count +0xc, 0x18 bytes from +8, made an address first) turned from offsets
// into addresses: each record's two pointers +0x10 and +0x14; with flag set the entry list +0x14 is cleared instead,
// else each of its entries (count the word +0xe, 0x14 bytes) gets its pointer and its second pointer (kept 0 when 0)
// relocated. eax and ecx the count of records
void Stream_RelocateZone(uint32_t zone, uint8_t flag) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(zone, 8) = at<uint32_t>(zone, 8) + zone;
    uint32_t k = 0;
    ctx.ecx = at<uint32_t>(zone, 8);
    if (at<uint32_t>(zone, 0x0C)) {
        do {
            const uint32_t rec = at<uint32_t>(zone, 8) + k * 0x18;
            at<uint32_t>(rec, 0x10) = at<uint32_t>(rec, 0x10) + zone;
            at<uint32_t>(rec, 0x14) = at<uint32_t>(rec, 0x14) + zone;
            if (flag) {
                at<uint32_t>(rec, 0x14) = 0;
            } else {
                for (int32_t n = 0; n < int32_t(at<uint16_t>(rec, 0x0E)); n++) {
                    const uint32_t e = at<uint32_t>(rec, 0x14) + uint32_t(n) * 0x14;
                    at<uint32_t>(e, 0) = at<uint32_t>(e, 0) + zone;
                    const uint32_t q = at<uint32_t>(e, 4);
                    at<uint32_t>(e, 4) = q ? q + zone : 0;
                }
            }
            k++;
            ctx.ecx = at<uint32_t>(zone, 0x0C);
        } while (k < ctx.ecx);
    }
    ctx.eax = k;
}

// Stream_RelocateDcg: a decal group file relocated (0x1cf50 with an alignment of 8 on the frame), put in its manager's
// slot, and every group's (0x50 bytes from +4) entries (0x40 bytes) given their vtable 0x8325ec and their flags fixed:
// 0x1000000 cleared, then 0x4000 turned into 0x1000000
void Stream_RelocateDcg(uint32_t data, uint32_t manager, uint32_t slot, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = ((entry - 4) & ~15u) - 0x20;
    at<uint32_t>(S, 0x1C) = 8;
    {
        GameEsp game(S);
        CallScratch(0x0001CF50, {{&X86Context::eax, data}, {&X86Context::esi, S + 0x1C}, {&X86Context::edi, data}}, {data});
    }
    at<uint32_t>(manager + slot * 4, 4) = data;
    ctx.eax = 0;
    ctx.ecx = at<uint32_t>(data, 0);
    at<uint32_t>(S, 0x1C) = 0;
    if (!ctx.ecx) return;
    at<uint32_t>(S, 0x18) = 0;
    for (uint32_t i = 0; i < at<uint32_t>(data, 0); i++) {
        const uint32_t group = at<uint32_t>(data, 4) + i * 0x50;
        for (uint32_t j = 0; j < at<uint32_t>(group, 0); j++) {
            const uint32_t e = at<uint32_t>(group, 4) + j * 0x40;
            uint32_t flags = at<uint32_t>(e, 8);
            at<uint32_t>(e, 0) = 0x008325EC;
            if (flags & 0x1000000) {
                flags &= 0xFEFFFFFF;
                at<uint32_t>(e, 8) = flags;
            }
            flags = at<uint32_t>(e, 8);
            if (flags & 0x4000) {
                flags = (flags & 0xFFFFBFFF) | 0x1000000;
                at<uint32_t>(e, 8) = flags;
            }
        }
        at<uint32_t>(S, 0x1C) = i + 1;
        at<uint32_t>(S, 0x18) = (i + 1) * 0x50;
        ctx.eax = i + 1, ctx.edx = (i + 1) * 0x50, ctx.ecx = at<uint32_t>(data, 0);
    }
}


// Stream_ResolveXmbParts: each of a model's parts (+0x10 of them, listed at +0x14): its 5 level slots (+0x24) that are
// set looked up by name in the skinned model manager (0x2bf80 with the slot, a flag word on the frame whose low byte
// is cleared and whose other bytes the game never wrote); the slot's +8 the answer, the part's +0x20 the first answer
void Stream_ResolveXmbParts(uint32_t model, uint32_t slot, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(entry - 0xC, 0) = 0;
    ctx.eax = 0;
    ctx.ecx = at<uint32_t>(model, 0x10);
    if (!ctx.ecx) return;
    GameEsp game(entry - 0x18);
    for (uint32_t i = 0; i < at<uint32_t>(model, 0x10); i++) {
        const uint32_t part = at<uint32_t>(at<uint32_t>(model, 0x14), i * 4);
        for (uint32_t k = 0; k < 5; k++) {
            const uint32_t lod = part + 0x24 + k * 4;
            if (!at<uint32_t>(lod, 0)) continue;
            const uint32_t name = at<uint32_t>(at<uint32_t>(lod, 0), 4);
            at<uint8_t>(entry - 8, 0) = 0;
            const uint32_t flag = at<uint32_t>(entry - 8, 0);
            CallScratch(0x0002BF80, {{&X86Context::eax, name}, {&X86Context::ecx, entry - 4}, {&X86Context::edx, slot},
                                     {&X86Context::esi, lod}, {&X86Context::edi, part}, {&X86Context::ebp, 5 - k}},
                        {title_global<uint32_t>(0x0095F6B0), entry - 4, name, flag, 0});
            ctx.eax = at<uint32_t>(lod, 0);
            ctx.ecx = at<uint32_t>(entry - 4, 0);
            at<uint32_t>(ctx.eax, 8) = ctx.ecx;
            ctx.eax = at<uint32_t>(part, 0x20);
            if (!ctx.eax) {
                ctx.edx = at<uint32_t>(lod, 0);
                ctx.eax = at<uint32_t>(ctx.edx, 8);
                at<uint32_t>(part, 0x20) = ctx.eax;
            }
        }
        at<uint32_t>(entry - 0xC, 0) = i + 1;
        ctx.eax = i + 1;
        ctx.ecx = at<uint32_t>(model, 0x10);
    }
}

// Stream_RelocatePathData: a zone's path file (ebx) for the level: the zone's name (128 characters) cut to its base
// name on the frame; with the level's path set up (+0x194), the file's seven offsets (+0x10 to +0x28) and the
// entries of its +0x28 table (8 bytes, the level path's +0xc of them) turned into addresses, the file's slot found by
// name (0x2c0c50) and a type 2 file put in it (+8) and linked (0x2c09e0)
void Stream_RelocatePathData(uint32_t name, uint32_t data, uint32_t level, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = ((entry - 4) & ~7u) - 0x110;
    GameEsp game(S);
    CallScratch(0x000442E0, {{&X86Context::eax, name}, {&X86Context::ecx, S + 0xC}, {&X86Context::edx, S + 0x10}},
                {S + 0x10, S + 0xC, 0x7F, name});
    at<uint8_t>(S, 0x8F) = at<uint8_t>(S, 0xC);
    ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(S, 0xC);
    const uint32_t base = CallScratch(0x0001F040, {{&X86Context::eax, S + 0x10}, {&X86Context::esi, S + 0x90}}, {1});
    for (uint32_t i = 0; i < 0x80; i += 4) at<uint32_t>(S + 0x10, i) = at<uint32_t>(base, i);
    ctx.ecx = 0;
    ctx.eax = at<uint32_t>(level, 0x194);
    if (!ctx.eax) return;
    for (uint32_t o = 0x10; o <= 0x28; o += 4) at<uint32_t>(data, o) = at<uint32_t>(data, o) + data;
    ctx.ecx = at<uint32_t>(level, 0x194);
    ctx.eax = 0;
    for (; int32_t(ctx.eax) < int32_t(at<uint32_t>(at<uint32_t>(level, 0x194), 0xC)); ctx.eax++) {
        const uint32_t e = at<uint32_t>(data, 0x28) + ctx.eax * 8;
        at<uint32_t>(e, 0) = at<uint32_t>(e, 0) + data;
        ctx.ecx = at<uint32_t>(level, 0x194);
    }
    ctx.edx = at<uint32_t>(at<uint32_t>(level, 0x194), 0xC);
    const uint32_t slot = CallScratch(0x002C0C50, {{&X86Context::ebx, data}, {&X86Context::esi, level},
                                                   {&X86Context::edi, at<uint32_t>(data, 0x28)}, {&X86Context::edx, S + 0x10}},
                                      {level, S + 0x10});
    if (int32_t(slot) < 0 || at<uint32_t>(data, 0) != 2) return;
    at<uint32_t>(level + slot * 4, 8) = data;
    CallScratch(0x002C09E0, {{&X86Context::ebx, data}, {&X86Context::esi, level},
                             {&X86Context::edi, at<uint32_t>(data, 0x28)}}, {level, slot});
}
}  // namespace

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot
DECOMP_FUNC(002B7010) {
    decomp::Stream_LoadSpg(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the context in eax, a value in edx (pushed for the callee), the block on the stack (the function pops it)
DECOMP_FUNC(0028D860) {
    ctx.eax = decomp::MemContext_AddFreeBlock(ctx.eax, decomp::Arg(ctx, 0), ctx.edx);
    ctx.esp += 8;
}

// the source in eax, the destination in esi, one more argument on the stack (the function pops it)
DECOMP_FUNC(00025330) {
    ctx.eax = decomp::FixedStr512_BaseName(ctx.esi, ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot (the zone they are loaded
// in, or -1)
DECOMP_FUNC(002907F0) {
    decomp::Stream_LoadXbskel(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290760) {
    decomp::Stream_LoadXbanim(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290920) {
    decomp::Stream_LoadMeshFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the name in ebx, four arguments on the stack (the third the zone)
DECOMP_FUNC(00290860) {
    using decomp::Arg;
    decomp::Stream_LoadTexture(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the zone in ebx; the texture manager, the font's data and its slot on the stack (the function pops them)
DECOMP_FUNC(0028FBE0) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_RegisterFont(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.ebx, ctx.esp);
    ctx.esp += 16;
}

// the file in esi, the record on the stack (the function pops it)
DECOMP_FUNC(002AEAB0) {
    decomp::Stream_RelocateAnimTrees(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in esi
DECOMP_FUNC(00024B90) {
    decomp::Stream_UnrelocateZone(ctx.esi);
    decomp::ReturnCdecl(ctx);
}
// the zone in edx, the flag on the stack (the function pops it)
DECOMP_FUNC(00024C10) {
    decomp::Stream_RelocateZone(ctx.edx, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 8;
}

// the file in eax; the manager and the slot on the stack (the function pops them)
DECOMP_FUNC(002CAA40) {
    decomp::Stream_RelocateDcg(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the tree in eax
namespace decomp::exact {
// Stream_RelocateBtrNodes: a tree's nodes (count +8, 16 bytes from +0xc): each leaf-linking node (first word 0xffff)
// gets its two child indices (+8, +0xc) and its leaf index (+4, against the leaves at +0x14, count +0x10) turned into
// addresses, an index out of range read as 0. ecx and edx the node count
static void Stream_RelocateBtrNodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x8u);  // 000292A0 mov edx, [eax+0x08]
    c.ecx = 0u;  // 000292A3 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_00029371;  // 000292A7 jbe 0x00029371
    Push(c, c.esi);  // 000292AD push esi
    Push(c, c.edi);  // 000292AE push edi
loc_000292B0:
    ua = c.ecx; ub = R32(c.eax + 0x8u);
    c.edx = c.ecx;  // 000292B3 mov edx, ecx
    if (ua >= ub) {  // 000292B5 jb 0x000292B9
        c.edx = 0u;  // 000292B7 xor edx, edx
    }
    c.esi = R32(c.eax + 0xCu);  // 000292B9 mov esi, [eax+0x0C]
    c.edx = c.edx << 4u;  // 000292BC shl edx, 0x04
    if (uint32_t(R16(c.edx + c.esi * 1)) == 0xFFFFu) {  // 000292C4 jnz 0x00029363
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.edx = c.ecx;  // 000292CD mov edx, ecx
        if (ua >= ub) {  // 000292CF jb 0x000292D3
            c.edx = 0u;  // 000292D1 xor edx, edx
        }
        c.esi = R32(c.eax + 0xCu);  // 000292D3 mov esi, [eax+0x0C]
        c.edx = c.edx << 4u;  // 000292D6 shl edx, 0x04
        c.edx = R32(c.edx + c.esi * 1 + 0x8u);  // 000292D9 mov edx, [edx+esi*1+0x08]
        if (c.edx >= R32(c.eax + 0x8u)) {  // 000292E0 jb 0x000292E4
            c.edx = 0u;  // 000292E2 xor edx, edx
        }
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.esi = c.ecx;  // 000292E7 mov esi, ecx
        if (ua >= ub) {  // 000292E9 jb 0x000292ED
            c.esi = 0u;  // 000292EB xor esi, esi
        }
        c.edi = R32(c.eax + 0xCu);  // 000292ED mov edi, [eax+0x0C]
        c.edx = c.edx << 4u;  // 000292F0 shl edx, 0x04
        c.edx = c.edx + c.edi;  // 000292F3 add edx, edi
        c.esi = c.esi << 4u;  // 000292F5 shl esi, 0x04
        W32(c.esi + c.edi * 1 + 0x8u, c.edx);  // 000292F8 mov [esi+edi*1+0x08], edx
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.edx = c.ecx;  // 000292FF mov edx, ecx
        if (ua >= ub) {  // 00029301 jb 0x00029305
            c.edx = 0u;  // 00029303 xor edx, edx
        }
        c.esi = R32(c.eax + 0xCu);  // 00029305 mov esi, [eax+0x0C]
        c.edx = c.edx << 4u;  // 00029308 shl edx, 0x04
        c.edx = R32(c.edx + c.esi * 1 + 0xCu);  // 0002930B mov edx, [edx+esi*1+0x0C]
        if (c.edx >= R32(c.eax + 0x8u)) {  // 00029312 jb 0x00029316
            c.edx = 0u;  // 00029314 xor edx, edx
        }
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.esi = c.ecx;  // 00029319 mov esi, ecx
        if (ua >= ub) {  // 0002931B jb 0x0002931F
            c.esi = 0u;  // 0002931D xor esi, esi
        }
        c.edi = R32(c.eax + 0xCu);  // 0002931F mov edi, [eax+0x0C]
        c.edx = c.edx << 4u;  // 00029322 shl edx, 0x04
        c.edx = c.edx + c.edi;  // 00029325 add edx, edi
        c.esi = c.esi << 4u;  // 00029327 shl esi, 0x04
        W32(c.esi + c.edi * 1 + 0xCu, c.edx);  // 0002932A mov [esi+edi*1+0x0C], edx
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.edx = c.ecx;  // 00029331 mov edx, ecx
        if (ua >= ub) {  // 00029333 jb 0x00029337
            c.edx = 0u;  // 00029335 xor edx, edx
        }
        c.esi = R32(c.eax + 0xCu);  // 00029337 mov esi, [eax+0x0C]
        c.edx = c.edx << 4u;  // 0002933A shl edx, 0x04
        c.edx = R32(c.edx + c.esi * 1 + 0x4u);  // 0002933D mov edx, [edx+esi*1+0x04]
        if (c.edx >= R32(c.eax + 0x10u)) {  // 00029344 jb 0x00029348
            c.edx = 0u;  // 00029346 xor edx, edx
        }
        ua = c.ecx; ub = R32(c.eax + 0x8u);
        c.esi = c.ecx;  // 0002934B mov esi, ecx
        if (ua >= ub) {  // 0002934D jb 0x00029351
            c.esi = 0u;  // 0002934F xor esi, esi
        }
        c.edi = R32(c.eax + 0x14u);  // 00029351 mov edi, [eax+0x14]
        c.edx = c.edx << 4u;  // 00029354 shl edx, 0x04
        c.edx = c.edx + c.edi;  // 00029357 add edx, edi
        c.edi = R32(c.eax + 0xCu);  // 00029359 mov edi, [eax+0x0C]
        c.esi = c.esi << 4u;  // 0002935C shl esi, 0x04
        W32(c.esi + c.edi * 1 + 0x4u, c.edx);  // 0002935F mov [esi+edi*1+0x04], edx
    }
    c.edx = R32(c.eax + 0x8u);  // 00029363 mov edx, [eax+0x08]
    c.ecx = c.ecx + 1u;  // 00029366 inc ecx
    if (c.ecx < c.edx) goto loc_000292B0;  // 00029369 jb 0x000292B0
    c.edi = Pop(c);  // 0002936F pop edi
    c.esi = Pop(c);  // 00029370 pop esi
loc_00029371:
    return Ret(c);  // 00029371 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000292A0) { decomp::exact::Stream_RelocateBtrNodes(ctx); }

// the model in ebx, the slot on the stack (the function pops it)
DECOMP_FUNC(0023CFB0) {
    decomp::Stream_ResolveXmbParts(ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the zone's name in eax, the file in ebx, the level on the stack (the function pops it)
DECOMP_FUNC(002C6030) {
    decomp::Stream_RelocatePathData(ctx.eax, ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// ---- from stream_unload.cpp ----
// The stream system's zone unloading: a zone's unload started (its read cancelled, its cell meshes released) and the
// steps of an unload (the managers told, the zone's assets released by kind, the zone's memory freed). The zone
// manager (0x0095F630) keeps one asset list per zone at +0x5C (each list a count and an array of 8-byte entries, the
// asset in the second word); the zone record: +0x48 kind, +0x74 id, +0x78 its zone info, +0xDC request state, +0xE0
// unload step. The release helpers return the eax the game leaves: the list's count, or with no list the register the
// manager or the id came in.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kZoneManager_stream_unload = 0x0095F630;  // the zone manager (pointer)
constexpr uint32_t kMemContext = 0x0095F638;  // the stream memory context (pointer)
constexpr uint32_t kCellSystem = 0x0095F640;  // the cell mesh system (pointer)
constexpr uint32_t kUnloadListeners = 0x009719F8;  // count, then the listener objects from 0x009719FC

constexpr uint32_t kReleaseFont = 0x000659F0;  // (font)
constexpr uint32_t kEffectDestroy = 0x00096800;  // ecx the effect
constexpr uint32_t kFree = 0x000428D0;  // (block)
constexpr uint32_t kReleaseSkeleton = 0x0008E2C0;  // (skeleton)
constexpr uint32_t kReleaseMeshFile = 0x00067720;  // (mesh file)
constexpr uint32_t kReleaseTexture = 0x00063630;  // (texture)
constexpr uint32_t kReleaseAnims = 0x00290C00;  // Stream_ReleaseAnims(manager, id), stdcall
constexpr uint32_t kMemContextPush = 0x0028F6C0;  // esi the context, edi the zone id
constexpr uint32_t kMemContextPop = 0x0028C690;  // edx the context
constexpr uint32_t kCodNoteFreeForZone = 0x002C4020;  // ebx the zone id
constexpr uint32_t kZoneScriptsFree = 0x0023B5C0;  // (zone id)
constexpr uint32_t kRequestCancel = 0x0028F2F0;  // StreamRequest_Cancel(record), stdcall
constexpr uint32_t kReleaseCellMeshes = 0x00290FE0;  // Pak_ReleaseCellMeshesForZone(system, id), stdcall
constexpr uint32_t kFreeZoneMemory = 0x0028F1A0;  // Stream_FreeZoneMemory(record), stdcall
constexpr uint32_t kZoneInfo = 0x0028E550;  // ecx the memory context; (zone id): the zone's info
constexpr uint32_t kZoneInfoRelease = 0x002FB420;  // (handle)
constexpr uint32_t kNotifyManagers = 0x00290F00;
constexpr uint32_t kReleaseMeshFiles = 0x0028CE60;  // Stream_ReleaseMeshFiles(manager, id), stdcall
constexpr uint32_t kReleaseFonts = 0x0028CEF0;  // eax the manager, ecx the zone id
constexpr uint32_t kReleaseTextures = 0x0028CF40;  // Stream_ReleaseTextures(manager), eax the zone id, stdcall
constexpr uint32_t kReleaseSkeletons = 0x0028CDE0;  // Stream_ReleaseZoneSkeletons(manager), eax the zone id, stdcall
constexpr uint32_t kReleaseEffects = 0x0028CD60;  // eax the manager, ecx the zone id
constexpr uint32_t kReleaseZoneResources = 0x00290E70;

// a call into recompiled code with the registers given set for it, the arguments pushed below the current esp; eax,
// ecx and edx left as the callee leaves them (ebx, esi, edi, ebp and esp put back, so a stdcall callee is fine)
uint32_t CallS(uint32_t fn, std::initializer_list<uint32_t> args, std::initializer_list<RegArg> regs = {}) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// the asset in entry i of a list (count at `count`, entries at `entries`), the game's index check making an index
// past the count read entry 0
uint32_t& Slot(uint32_t list, uint32_t count, uint32_t entries, uint32_t i) {
    const uint32_t idx = i < at<uint32_t>(list, count) ? i : 0;
    return at<uint32_t>(at<uint32_t>(list, entries), idx * 8 + 4);
}

uint32_t ZoneList(uint32_t manager, uint32_t id) { return at<uint32_t>(manager, id * 4 + 0x5C); }
}  // namespace

// Stream_ReleaseFonts(manager, id): each font of the zone's list (+0x20 count, +0x24 entries) released, its entry
// emptied
uint32_t Stream_ReleaseFonts(uint32_t manager, uint32_t id) {
    const uint32_t list = ZoneList(manager, id);
    if (!list) return manager;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0x20); i++) {
        CallS(kReleaseFont, {Slot(list, 0x20, 0x24, i)});
        Slot(list, 0x20, 0x24, i) = 0;
    }
    return at<uint32_t>(list, 0x20);
}

// Stream_ReleaseEffects(manager, id): each effect of the zone's list (+0xD0, +0xD4) destroyed and freed, its entry
// emptied
uint32_t Stream_ReleaseEffects(uint32_t manager, uint32_t id) {
    const uint32_t list = ZoneList(manager, id);
    if (!list) return manager;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0xD0); i++) {
        if (const uint32_t effect = Slot(list, 0xD0, 0xD4, i); effect != 0) {
            CallS(kEffectDestroy, {}, {{kEcx, effect}});
            CallS(kFree, {effect});
        }
        Slot(list, 0xD0, 0xD4, i) = 0;
    }
    return at<uint32_t>(list, 0xD0);
}

// Stream_ReleaseZoneSkeletons(manager, id): each skeleton of the zone's list (+0xC0, +0xC4) released and its entry
// emptied, with the manager's releasing flag (+0x54) set meanwhile
uint32_t Stream_ReleaseZoneSkeletons(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x54) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0xC0); i++) {
            CallS(kReleaseSkeleton, {Slot(list, 0xC0, 0xC4, i)});
            Slot(list, 0xC0, 0xC4, i) = 0;
        }
        eax = at<uint32_t>(list, 0xC0);
    }
    at<uint8_t>(manager, 0x54) = 0;
    return eax;
}

// Stream_ReleaseMeshFiles(manager, id): each mesh file of the zone's list (+0x40, +0x44) released and its entry
// emptied, then the entries of its second list (+0x30, +0x34) emptied, with the manager's two flags (+0x24, +0x18)
// set meanwhile
uint32_t Stream_ReleaseMeshFiles(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x24) = 1;
    at<uint8_t>(manager, 0x18) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x40); i++) {
            if (const uint32_t mesh = Slot(list, 0x40, 0x44, i); mesh != 0) {
                CallS(kReleaseMeshFile, {mesh});
                Slot(list, 0x40, 0x44, i) = 0;
            }
        }
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x30); i++) Slot(list, 0x30, 0x34, i) = 0;
        eax = at<uint32_t>(list, 0x30);
    }
    at<uint8_t>(manager, 0x24) = 0;
    at<uint8_t>(manager, 0x18) = 0;
    return eax;
}

// Stream_ReleaseTextures(manager, id): each texture of the zone's list (+0x10, +0x14) that is loaded (+0x28 bit 0)
// released, a texture in state 3 (+0xC) with the manager's flag +0xC cleared and +0xE set around it; every entry
// emptied. The manager's flag +0xC is set meanwhile
uint32_t Stream_ReleaseTextures(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x0C) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x10); i++) {
            const uint32_t texture = Slot(list, 0x10, 0x14, i);
            if (texture != 0 && (at<uint8_t>(texture, 0x28) & 1) != 0) {
                const bool pending = at<uint32_t>(texture, 0x0C) == 3;
                if (pending) {
                    at<uint8_t>(manager, 0x0C) = 0;
                    at<uint8_t>(manager, 0x0E) = 1;
                }
                CallS(kReleaseTexture, {texture});
                if (pending) at<uint8_t>(manager, 0x0C) = 1;
            }
            Slot(list, 0x10, 0x14, i) = 0;
        }
        eax = at<uint32_t>(list, 0x10);
    }
    at<uint8_t>(manager, 0x0C) = 0;
    return eax;
}

// Stream_ReleaseZoneResources(record): in the zone's memory context, its mesh files, fonts, textures, animations,
// skeletons and effects released and its asset list dropped; the context left again (a tail call). eax, ecx and edx
// as that leaves them
void Stream_ReleaseZoneResources(uint32_t rec) {
    const uint32_t context = title_global<uint32_t>(kMemContext), zone = at<uint32_t>(rec, 0x74);
    CallS(kMemContextPush, {}, {{kEsi, context}, {kEdi, zone}});
    // each release through the game's dispatch, with the registers the game sets (esi and edi still the context and
    // the zone id)
    auto release = [&](uint32_t fn, std::initializer_list<uint32_t> args, std::initializer_list<RegArg> regs) {
        X86Context& c = *t_ctx;
        const uint32_t esi = c.esi, edi = c.edi;
        c.esi = context, c.edi = zone;
        CallS(fn, args, regs);
        c.esi = esi, c.edi = edi;
    };
    auto manager = [] { return title_global<uint32_t>(kZoneManager_stream_unload); };
    auto id = [&] { return at<uint32_t>(rec, 0x74); };
    release(kReleaseMeshFiles, {manager(), id()}, {{kEax, id()}, {kEcx, manager()}});
    release(kReleaseFonts, {}, {{kEcx, id()}, {kEax, manager()}});
    release(kReleaseTextures, {manager()}, {{kEdx, manager()}, {kEax, id()}});
    release(kReleaseAnims, {manager(), id()}, {{kEax, id()}, {kEcx, manager()}});
    release(kReleaseSkeletons, {manager()}, {{kEdx, manager()}, {kEax, id()}});
    release(kReleaseEffects, {}, {{kEcx, id()}, {kEax, manager()}});
    const uint32_t last = id(), m = manager();
    at<uint32_t>(m, last * 4 + 0x5C) = 0;
    CallS(kMemContextPop, {}, {{kEax, last}, {kEcx, m}, {kEdx, title_global<uint32_t>(kMemContext)}, {kEbx, rec}});
}

// Stream_UnloadNotifyManagers(record): in the zone's memory context, each unload listener told (its second virtual,
// with the zone id), the zone's scripts and code notes freed, the context left again. Returns what the pop leaves
uint32_t Stream_UnloadNotifyManagers(uint32_t rec) {
    CallS(kMemContextPush, {}, {{kEsi, title_global<uint32_t>(kMemContext)}, {kEdi, at<uint32_t>(rec, 0x74)}});
    const uint32_t id = at<uint32_t>(rec, 0x74);
    const uint32_t end = kUnloadListeners + 4 + title_global<uint32_t>(kUnloadListeners) * 4;
    for (uint32_t p = kUnloadListeners + 4; p != end; p += 4) {
        const uint32_t listener = title_global<uint32_t>(p);
        CallS(at<uint32_t>(at<uint32_t>(listener, 0), 4), {id}, {{kEcx, listener}});
    }
    CallS(kZoneScriptsFree, {at<uint32_t>(rec, 0x74)});
    const uint32_t id2 = at<uint32_t>(rec, 0x74);
    CallS(kCodNoteFreeForZone, {}, {{kEbx, id2}});
    return CallS(kMemContextPop, {}, {{kEdx, title_global<uint32_t>(kMemContext)}, {kEbx, id2}});
}

// Stream_BeginZoneUnload(system, index): the zone at that index of the system (+0x38 its records) becomes the one
// unloading (+0x20 the index, +0x10 set, +0x354 its zone info, looked up once and kept), a kind 6 zone taken off the
// system's count (+0x578); its read cancelled if one is running, unload step 4 and request state 2 set, its cell
// meshes released. Returns what that leaves in eax
uint32_t Stream_BeginZoneUnload(uint32_t system, uint32_t index) {
    at<uint32_t>(system, 0x20) = index;
    at<uint32_t>(system, 0x10) = 1;
    const uint32_t rec = at<uint32_t>(system, index * 4 + 0x38);
    if (at<uint32_t>(rec, 0x78) == 0)
        at<uint32_t>(rec, 0x78) = CallS(kZoneInfo, {at<uint32_t>(rec, 0x74)},
                                        {{kEax, at<uint32_t>(rec, 0x74)}, {kEcx, title_global<uint32_t>(kMemContext)}});
    at<uint32_t>(system, 0x354) = at<uint32_t>(rec, 0x78);
    if (at<uint32_t>(rec, 0x48) == 6) at<uint32_t>(system, 0x578) -= 1;
    if (at<uint32_t>(rec, 0xDC) == 1) CallS(kRequestCancel, {rec});
    const uint32_t id = at<uint32_t>(rec, 0x74), cells = title_global<uint32_t>(kCellSystem);
    at<uint32_t>(rec, 0xE0) = 4;
    at<uint32_t>(rec, 0xDC) = 2;
    return CallS(kReleaseCellMeshes, {cells, id}, {{kEcx, id}, {kEdx, cells}});
}

// Stream_UpdateUnload(record): the zone's next unload step: 4 the managers told (then 5), 5 its resources released
// (then 6), 6 its memory freed and its zone info released. eax as the step leaves it (another step: the step less 6)
uint32_t Stream_UpdateUnload(uint32_t rec) {
    switch (at<uint32_t>(rec, 0xE0)) {
    case 4: {
        const uint32_t r = CallS(kNotifyManagers, {rec});
        at<uint32_t>(rec, 0xE0) = 5;
        return r;
    }
    case 5: {
        const uint32_t r = CallS(kReleaseZoneResources, {}, {{kEbx, rec}});
        at<uint32_t>(rec, 0xE0) = 6;
        return r;
    }
    case 6:
        CallS(kFreeZoneMemory, {rec}, {{kEbx, rec}});
        if (at<uint32_t>(rec, 0x78) == 0)
            at<uint32_t>(rec, 0x78) = CallS(kZoneInfo, {at<uint32_t>(rec, 0x74)},
                                            {{kEax, at<uint32_t>(rec, 0x74)}, {kEcx, title_global<uint32_t>(kMemContext)}});
        {
            const uint32_t handle = at<uint32_t>(at<uint32_t>(rec, 0x78), 4);
            return CallS(kZoneInfoRelease, {handle}, {{kEcx, at<uint32_t>(rec, 0x78)}, {kEdx, handle}});
        }
    default:
        return at<uint32_t>(rec, 0xE0) - 6;
    }
}
}  // namespace

// Stream_ReleaseFonts: the manager in eax, the zone id in ecx
DECOMP_FUNC(0028CEF0) {
    ctx.eax = decomp::Stream_ReleaseFonts(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReleaseEffects: the manager in eax, the zone id in ecx
DECOMP_FUNC(0028CD60) {
    ctx.eax = decomp::Stream_ReleaseEffects(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReleaseZoneSkeletons(manager): the zone id in eax; stdcall
DECOMP_FUNC(0028CDE0) {
    ctx.eax = decomp::Stream_ReleaseZoneSkeletons(decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// Stream_ReleaseMeshFiles(manager, id): stdcall
DECOMP_FUNC(0028CE60) {
    ctx.eax = decomp::Stream_ReleaseMeshFiles(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// Stream_ReleaseTextures(manager): the zone id in eax; stdcall
DECOMP_FUNC(0028CF40) {
    ctx.eax = decomp::Stream_ReleaseTextures(decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// Stream_ReleaseZoneResources: the zone record in ebx
DECOMP_FUNC(00290E70) {
    decomp::Stream_ReleaseZoneResources(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// Stream_UnloadNotifyManagers(record): stdcall; eax what the context pop leaves
DECOMP_FUNC(00290F00) {
    ctx.eax = decomp::Stream_UnloadNotifyManagers(decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// Stream_BeginZoneUnload: the system in edi, the zone's index in eax
DECOMP_FUNC(00291280) {
    ctx.eax = decomp::Stream_BeginZoneUnload(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Stream_UpdateUnload: the zone record in eax
DECOMP_FUNC(00290F70) {
    ctx.eax = decomp::Stream_UpdateUnload(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from stream_zonemaps.cpp ----
// The stream manager's name maps: the lookups of the font, animation, skeleton, effect and other maps, each the same
// code as ZoneTextureMap_Lookup (stream.cpp) on its own map, count and record table offsets of the manager.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
// stream.cpp: the manager's entry for a name hash (key, or the name's hash when key is 0 and there is a name), the
// address of its record or 0; the game keeps the key in its own stack slot (slot, below esp)
uint32_t ZoneMap_Lookup(X86Context& c, uint32_t mgr, uint32_t map, uint32_t count, uint32_t table, uint32_t key,
                        uint32_t name, uint32_t slot);
}  // namespace

// each: the manager in edi, the key in ecx, the name in eax; the map, its count and its records at the offsets given

// ZoneFontMap_Lookup
DECOMP_FUNC(00024F20) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x18, 0x20, 0x24, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMap28_Lookup
DECOMP_FUNC(00024F70) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x28, 0x30, 0x34, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneAnimMap_Lookup
DECOMP_FUNC(00025010) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x88, 0x90, 0x94, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMap98_Lookup
DECOMP_FUNC(00025060) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x98, 0xA0, 0xA4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneMapA8_Lookup
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void ZoneMap_Lookup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 000250B0 push ecx
    ua = c.ecx;
    Push(c, c.esi);  // 000250B3 push esi
    W32(c.esp + 0x4u, c.ecx);  // 000250B4 mov [esp+0x04], ecx
    c.esi = c.edi + 0xA8u;  // 000250B8 lea esi, [edi+0xA8]
    if (ua != 0) goto loc_000250CD;  // 000250BE jnz 0x000250CD
    if (c.eax == 0) goto loc_000250CD;  // 000250C2 jz 0x000250CD
    CallAt(c, 0x0001D830, 0x000250C9);  // 000250C4 call 0x0001D830
    W32(c.esp + 0x4u, c.eax);  // 000250C9 mov [esp+0x04], eax
loc_000250CD:
    c.eax = c.esp + 0x4u;  // 000250CD lea eax, [esp+0x04]
    Push(c, c.eax);  // 000250D1 push eax
    Push(c, c.esi);  // 000250D2 push esi
    CallAt(c, 0x000231F0, 0x000250D8);  // 000250D3 call 0x000231F0
    ua = c.eax;
    c.esi = Pop(c);  // 000250DA pop esi
    if (ua != 0) {  // 000250DB jz 0x000250E4
        c.eax = R32(c.eax);  // 000250DD mov eax, [eax]
        if (c.eax != 0xFFFFFFFFu) goto loc_000250E8;  // 000250E2 jnz 0x000250E8
    }
    c.eax = 0u;  // 000250E4 xor eax, eax
    c.ecx = Pop(c);  // 000250E6 pop ecx
    return Ret(c);  // 000250E7 ret
loc_000250E8:
    if (c.eax >= R32(c.edi + 0xB0u)) {  // 000250EE jb 0x000250F2
        c.eax = 0u;  // 000250F0 xor eax, eax
    }
    c.ecx = R32(c.edi + 0xB4u);  // 000250F2 mov ecx, [edi+0xB4]
    c.eax = c.ecx + c.eax * 8 + 0x4u;  // 000250F8 lea eax, [ecx+eax*8+0x04]
    c.ecx = Pop(c);  // 000250FC pop ecx
    return Ret(c);  // 000250FD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000250B0) { decomp::exact::ZoneMap_Lookup(ctx); }
// ZoneSkelMap_Lookup
DECOMP_FUNC(00025100) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xB8, 0xC0, 0xC4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}
// ZoneEffectMap_Lookup
DECOMP_FUNC(00025150) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xC8, 0xD0, 0xD4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ---- from stream_zones.cpp ----
// The streaming system's zone lists: the zones a search starts from collected (each zone, the zones it reaches,
// cached as a bit set), every asset of those zones whose name starts with a prefix handed to a callback, the zones'
// distances worked out again from the view's volumes and flags.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// These functions are written register for register: their callers and callees see eax, ecx and edx (and the stack)
// exactly as the game leaves them, so each keeps the registers the game would and puts the ones it saves back.
namespace decomp {
namespace {
constexpr uint32_t kStrncmp = 0x001EEAF0;              // strncmp(a, b, n)
constexpr uint32_t kGetZoneContext = 0x0028E550;       // the stream system's (ecx) context of a zone id
constexpr uint32_t kZoneAlloc16 = 0x0001B960;          // MemContext_AllocOrHeap16(eax zone, esi size)
constexpr uint32_t kResetZoneDistances = 0x0028CA90;   // Pak_ResetZoneDistances(esi system, flag)
constexpr uint32_t kSetDistancesFromMask = 0x0028FD00;  // Stream_SetZoneDistancesFromMask(ebx selector, 3 words)
constexpr uint32_t kZoneSetDistance = 0x0028CA10;      // Zone_SetDistance_r(ecx system, zone id, distance, force)
constexpr uint32_t kCvarGet = 0x0029C2D0;              // Cvar_Get(name, default, flags)

uint32_t R(uint32_t a) { return kernel::R32(a); }
void Wr(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// the registers a function saves and puts back
struct Saved {
    X86Context& c;
    uint32_t ebx, esi, edi, ebp;
    explicit Saved(X86Context& c_) : c(c_), ebx(c_.ebx), esi(c_.esi), edi(c_.edi), ebp(c_.ebp) {}
    ~Saved() { c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp; }
};

// an id added to a list of zone ids (count +0, at most 32 from +4) when there is room; eax the count
void AppendId(X86Context& c, uint32_t list, uint32_t id) {
    c.eax = R(list);
    if (int32_t(c.eax) >= 0x20) return;
    Wr(list + 4 + c.eax * 4, id);
    Wr(list, R(list) + 1);
}

// an index into a vector (count, items) as the game guards it: past the end reads the first
uint32_t Guard(uint32_t i, uint32_t count) { return i < count ? i : 0; }
}  // namespace

// Stream_CollectSearchZones_r: a zone id (stack) added to a list and its bit to a seen set, then the zones its
// context reaches: from the context's cached bit set (+0x44) the 99 ids not yet seen; without one, every child
// zone's (+0x20, count +0x1c; its id +0x28) zones collected into a local list and set, the set kept in a 16-byte
// block from the context's zone (+0x28) as the cache, and the local ids not yet seen added. ecx the system.
void Stream_CollectSearchZones_r(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t id = R(esp0 + 4), out = R(esp0 + 8), seen = R(esp0 + 12);
    const uint32_t frame = esp0 - 0x9C;  // +0 context, +4 local seen set, +0x14 system, +0x18 local list
    c.edx = id;
    c.esi = c.ecx;
    Wr(frame + 0x14, c.esi);
    if (id == 0xFFFFFFFFu) {
        c.esp = esp0 + 0x10;
        return;
    }
    c.ebx = out;
    AppendId(c, out, id);
    c.ecx = id & 0x1F;
    c.ebp = 1u << c.ecx;
    c.eax = uint32_t(int32_t(id) >> 5);
    c.edi = seen;
    Wr(seen + c.eax * 4, R(seen + c.eax * 4) | c.ebp);
    c.eax = R(c.esi + 0x18);
    c.ebp = 0;
    c.esp = esp0 - 0xAC;
    if (c.eax != 0) {
        c.ecx = c.esi;
        c.esi = Raw(kGetZoneContext, {c.edx});
        const uint32_t context = c.esi;
        Wr(frame, context);
        if (context != 0) {
            if (R(context + 0x44) != 0) {
                // the cached set: each id of 0..98 in it and not yet seen, three at a time as the game unrolls it
                c.ebp = 2;
                do {
                    for (uint32_t k = 0; k < 3; k++) {
                        const uint32_t i = c.ebp - 2 + k;
                        if (k < 2) c.esi = i;
                        c.ecx = i & 0x1F;
                        c.edx = 1u << c.ecx;
                        c.ecx = R(context + 0x44);
                        c.eax = uint32_t(int32_t(i) >> 5);
                        if ((R(c.ecx + c.eax * 4) & c.edx) == 0) continue;
                        c.ecx = R(c.edi + c.eax * 4);
                        if ((c.edx & c.ecx) != 0) continue;
                        if (k < 2) {
                            c.ecx |= c.edx;
                            Wr(c.edi + c.eax * 4, c.ecx);
                        } else {
                            c.esi = c.ecx | c.edx;
                            Wr(c.edi + c.eax * 4, c.esi);
                        }
                        AppendId(c, c.ebx, i);
                    }
                    c.ebp += 3;
                    c.edx = c.ebp - 2;
                } while (int32_t(c.edx) < 0x63);
                c.esp = esp0 + 0x10;
                return;
            }
            // no cache: the children's zones collected into a local list and set
            const uint32_t local_seen = frame + 4, local = frame + 0x18;
            for (uint32_t i = 0; i < 16; i += 4) Wr(local_seen + i, c.ebp);
            Wr(local, c.ebp);
            for (c.eax = R(c.esi + 0x1C); c.eax != 0 && c.ebp < c.eax;) {
                c.eax = Guard(c.ebp, R(c.esi + 0x1C));
                c.ecx = R(c.esi + 0x20);
                c.edx = R(c.ecx + c.eax * 4);
                c.eax = R(c.edx + 0x28);
                c.ecx = c.eax & 0x1F;
                c.edx = 1u << c.ecx;
                c.ecx = uint32_t(int32_t(c.eax) >> 5);
                if ((R(local_seen + c.ecx * 4) & c.edx) == 0) {
                    c.edx = local_seen;
                    c.ecx = R(frame + 0x14);
                    Raw(0x0028F850, {c.eax, local, local_seen});
                }
                c.eax = R(c.esi + 0x1C);
                c.ebp++;
            }
            c.esi = R(c.esi + 0x28);
            if (c.esi != 0) {
                c.eax = c.esi;
                c.esi = 0x10;
                Raw(kZoneAlloc16, {});
                c.ecx = 0;
                if (c.eax != 0) {
                    Wr(c.eax + 0x0C, 0);
                    Wr(c.eax + 0x08, 0);
                    Wr(c.eax + 0x04, 0);
                    Wr(c.eax, 0);
                } else {
                    c.eax = 0;
                }
                // the local set kept as the context's cache (a failed allocation writes through null, as the game)
                c.ecx = R(local_seen);
                c.edx = R(frame);
                Wr(c.edx + 0x44, c.eax);
                Wr(c.eax, c.ecx);
                c.edx = R(local_seen + 4);
                Wr(c.eax + 4, c.edx);
                c.ecx = R(local_seen + 8);
                Wr(c.eax + 8, c.ecx);
                c.edx = R(local_seen + 12);
                Wr(c.eax + 12, c.edx);
            }
            // the local ids added where not yet seen
            c.eax = R(local);
            for (c.esi = 0; int32_t(c.esi) < int32_t(c.eax);) {
                c.edx = R(local + 4 + c.esi * 4);
                c.ecx = c.edx & 0x1F;
                c.eax = 1u << c.ecx;
                c.ecx = uint32_t(int32_t(c.edx) >> 5);
                if ((R(local_seen + c.ecx * 4) & c.eax) != 0) {
                    c.ecx = c.edx & 0x1F;
                    c.eax = 1u << c.ecx;
                    c.ecx = uint32_t(int32_t(c.edx) >> 5);
                    if ((R(c.edi + c.ecx * 4) & c.eax) == 0) {
                        c.ecx = c.edx & 0x1F;
                        c.eax = uint32_t(int32_t(c.edx) >> 5);
                        c.ebp = R(c.edi + c.eax * 4);
                        c.edx = 1u << c.ecx;
                        c.ebp |= c.edx;
                        Wr(c.edi + c.eax * 4, c.ebp);
                        c.eax = R(c.ebx);
                        if (int32_t(c.eax) < 0x20) {
                            c.ecx = R(local + 4 + c.esi * 4);
                            Wr(c.ebx + 4 + c.eax * 4, c.ecx);
                            Wr(c.ebx, R(c.ebx) + 1);
                        }
                    }
                }
                c.eax = R(local);
                c.esi++;
            }
        }
    }
    c.esp = esp0 + 0x10;
}

// Stream_ForEachAssetWithPrefix: the zones to search from a zone (edx) listed, and for each asset of each listed zone
// (the zone table's entry +4 by id; assets +0x14, count +0x10) whose name starts with the prefix (its length on the
// stack), the callback called with the name past the prefix and its separator, and the asset. *out set to 0 and
// returned. The game pops its 6 arguments.
void Stream_ForEachAssetWithPrefix(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t zones = R(esp0 + 4), out = R(esp0 + 8), prefix = R(esp0 + 12), length = R(esp0 + 16),
                   callback = R(esp0 + 20);
    const uint32_t list = esp0 - 0x84;  // the game's local list (count, 32 ids), its loop index just below
    c.esp = esp0 - 0x8C;
    c.esi = list;
    Wr(list, 0);
    Raw(kListSearchZones, {});
    c.eax = R(list);
    c.ecx = 0;
    if (c.eax != 0) {
        c.ebp = length;
        c.esp = esp0 - 0x98;
        uint32_t i = 0;
        do {
            c.eax = R(list + 4 + c.ecx * 4);
            if (c.eax != 0xFFFFFFFFu) {
                c.edx = zones;
                c.edi = R(c.edx + c.eax * 4 + 4);
                if (c.edi != 0) {
                    c.eax = R(c.edi + 0x10);
                    c.ebx = 0;
                    if (c.eax != 0) {
                        do {
                            c.eax = Guard(c.ebx, R(c.edi + 0x10));
                            c.ecx = R(c.edi + 0x14);
                            c.esi = R(c.ecx + c.eax * 4);
                            c.edx = prefix;
                            c.eax = R(c.esi);
                            if (Raw(kStrncmp, {c.eax, c.edx, c.ebp}) == 0) {
                                c.eax = R(c.esi);
                                c.ecx = c.eax + c.ebp + 1;
                                Raw(callback, {c.ecx, c.esi});
                            }
                            c.eax = R(c.edi + 0x10);
                            c.ebx++;
                        } while (c.ebx < c.eax);
                        c.ecx = i;
                    }
                }
            }
            c.eax = R(list);
            i = ++c.ecx;
        } while (c.ecx < c.eax);
    }
    c.eax = out;
    Wr(out, 0);
    c.esp = esp0 + 0x1C;
}

// Stream_UpdateZoneDistances: the stream system's zone distances reset, then for each of the manager's selectors
// (first +0x1cc, each next +0x3c, by index into the manager's table +4): the distances of its picked volume point
// (+0x44), and for each of its flags (+0x38, count +0x34) that is set, the flag's distances, then each of its links
// (+0x20, count +0x1c, 12 bytes: zone +4, distance +8; a distance of 1 with a nonzero cvar at 0x833a4c) lowering its
// zone's distance (+0x30) and the zone's own ids (+0x20, count +0x1c) set to it (0 meaning FLT_MAX). Pops its argument.
void Stream_UpdateZoneDistances(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t manager = R(esp0 + 4);
    c.esp = esp0 - 0x24;
    c.esi = title_global<uint32_t>(kPak);
    Raw(kResetZoneDistances, {0});
    c.eax = manager;
    c.ebp = R(c.eax + 0x1CC);
    uint32_t index = c.ebp;
    if (c.ebp != 0xFFFFFFFFu) {
        c.esp = esp0 - 0x2C;
        for (;;) {
            c.ecx = manager;
            c.edi = R(c.ecx + c.ebp * 4 + 4);
            const uint32_t selector = c.edi;
            c.eax = R(c.edi + 0x44);
            if (c.eax != 0) {
                c.ecx = R(c.eax + 0x1C);
                c.edx = c.eax + 0x20;
                const uint32_t a2 = c.edx;
                c.edx = R(c.eax + 0x18);
                c.ebx = c.edi;
                Raw(kSetDistancesFromMask, {c.edx, c.ecx, a2});
            }
            c.eax = R(c.edi + 0x34);
            c.esi = 0;
            if (c.eax != 0) {
                uint32_t j = 0;
                do {
                    c.eax = Guard(c.esi, R(c.edi + 0x34));
                    c.ecx = R(c.edi + 0x38);
                    c.ebp = R(c.ecx + c.eax * 4);
                    const uint32_t flag = c.ebp;
                    if (R(c.ebp) != 0) {
                        c.eax = R(c.ebp + 0x10);
                        c.ecx = R(c.ebp + 0x0C);
                        c.edx = c.ebp + 0x14;
                        c.ebx = c.edi;
                        Raw(kSetDistancesFromMask, {c.ecx, c.eax, c.edx});
                        c.ecx = R(c.ebp + 0x1C);
                        c.ebx = 0;
                        if (c.ecx != 0) {
                            uint32_t m = 0;
                            do {
                                c.eax = Guard(c.ebx, c.ecx);
                                c.edx = c.eax * 3;
                                c.eax = R(c.ebp + 0x20);
                                const float listed = at<float>(c.eax + c.edx * 4, 8);
                                c.esi = R(c.eax + c.edx * 4 + 4);
                                c.eax = c.eax + c.edx * 4;
                                c.xmm[0].f[0] = listed;
                                Raw(kCvarGet, {0x00833A4C, 0x0082E098, 0});
                                c.ecx = R(c.eax + 0x20);
                                float value = g(0x0083EB20);
                                if (c.ecx == 0) value = listed;
                                c.xmm[0].f[0] = value;
                                const float current = at<float>(c.esi, 0x30);
                                if (!(value > current)) {
                                    if (value > current) value = current;  // the game's second COMISS
                                    // ucomiss/lahf: equal to the constant at 0x83eb34 (not unordered) means FLT_MAX
                                    const float zero = g(0x0083EB34);
                                    const bool unordered = std::isnan(value) || std::isnan(zero);
                                    const bool equal = !unordered && value == zero;
                                    c.eax = (c.eax & 0xFFFF00FFu) |
                                            ((uint32_t(unordered || equal) << 6 | uint32_t(unordered) << 2 | 2u |
                                              uint32_t(unordered || value < zero))
                                             << 8);
                                    at<float>(c.esi, 0x30) = value;
                                    if (equal) c.xmm[0].f[0] = g(0x0082EED0);
                                    else c.xmm[0].f[0] = value;
                                    const uint32_t distance = c.xmm[0].u[0];
                                    c.eax = R(c.esi + 0x1C);
                                    c.edi = 0;
                                    if (c.eax != 0) {
                                        c.ebx = distance;
                                        c.ebp = title_global<uint32_t>(kPak);
                                        do {
                                            c.eax = Guard(c.edi, R(c.esi + 0x1C));
                                            c.ecx = R(c.esi + 0x20);
                                            c.edx = R(c.ecx + c.eax * 4);
                                            c.ecx = c.ebp;
                                            Raw(kZoneSetDistance, {c.edx, c.ebx, 0});
                                            c.eax = R(c.esi + 0x1C);
                                            c.edi++;
                                        } while (c.edi < c.eax);
                                        c.ebx = m;
                                        c.ebp = flag;
                                    }
                                    c.edi = selector;
                                }
                                c.ecx = R(c.ebp + 0x1C);
                                m = ++c.ebx;
                            } while (c.ebx < c.ecx);
                            c.esi = j;
                        }
                    }
                    c.eax = R(c.edi + 0x34);
                    j = ++c.esi;
                } while (c.esi < c.eax);
                c.ebp = index;
            }
            c.eax = manager;
            c.ecx = R(c.eax + c.ebp * 4 + 4);
            c.eax = R(c.ecx + 0x3C);
            index = c.eax;
            if (c.eax == 0xFFFFFFFFu) break;
            c.ebp = index;
        }
    }
    c.esp = esp0 + 8;
}
}  // namespace

// the zone id, the list and the seen set on the stack, the system in ecx (the function pops its arguments)
DECOMP_FUNC(0028F850) { decomp::Stream_CollectSearchZones_r(ctx); }

// the zone in edx, six arguments on the stack (the function pops them)
DECOMP_FUNC(00024820) { decomp::Stream_ForEachAssetWithPrefix(ctx); }

// the manager on the stack (the function pops it)
DECOMP_FUNC(0028FDB0) { decomp::Stream_UpdateZoneDistances(ctx); }

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_LoadScn (002EE680): (load handler): with scn_zoneScenes (0x0095f4f8).
void Stream_LoadScn(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ebx);
    c.ebx = R32(0x95F4F8u);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x18u);
    CallAt(c, 0x002EE600, 0x002EE695);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002EE680) { decomp::Stream_LoadScn(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_EmptyUnused_28C230 (0028C230): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28C230(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28D040 (0028D040): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28D040(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// Stream_EmptyUnused_28BC40 (0028BC40): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
static void Stream_EmptyUnused_28BC40(X86Context& c) {
    return Ret(c);  // 0028BC40 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC40) { decomp::exact::Stream_EmptyUnused_28BC40(ctx); }
namespace decomp::exact {
// Stream_EmptyUnused_28BD90 (0028BD90): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
static void Stream_EmptyUnused_28BD90(X86Context& c) {
    return Ret(c);  // 0028BD90 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BD90) { decomp::exact::Stream_EmptyUnused_28BD90(ctx); }
namespace decomp::exact {
// Stream_EmptyUnused_28BE00 (0028BE00): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
static void Stream_EmptyUnused_28BE00(X86Context& c) {
    return Ret(c);  // 0028BE00 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BE00) { decomp::exact::Stream_EmptyUnused_28BE00(ctx); }
DECOMP_FUNC(0028C230) { decomp::Stream_EmptyUnused_28C230(ctx); }
DECOMP_FUNC(0028D040) { decomp::Stream_EmptyUnused_28D040(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_AddZoneRawFile (0028EAA0): a raw file record {data, size} made (from the zone's memory context, else an
// aligned heap block) and stored under the hash of the name's base name; returns the entry's value address (ret 0xC)
// (in: ECX)
void Stream_AddZoneRawFile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x104u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    c.ebx = c.ecx;
    Push(c, 0x7Fu);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    CallAt(c, 0x000442E0, 0x0028EAC3);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));
    c.esp = c.esp + 0x10u;
    W8(c.esp + 0x8Fu, uint8_t((c.eax & 0xFF)));
    Push(c, 0x1u);
    c.esi = c.esp + 0x94u;
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x0001F040, 0x0028EAE3);
    ua = c.ebx; ub = 0xFFFFFFFFu;
    c.ecx = 0x20u;
    c.esi = c.eax;
    c.edi = c.esp + 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua == ub) goto loc_0028EB19;
    if (int32_t(c.ebx) < 0) goto loc_0028EB0A;
    if (int32_t(c.ebx) >= int32_t(0x63u)) goto loc_0028EB0A;
    c.ecx = R32(0x95F638u);
    c.ecx = R32(c.ecx + c.ebx * 4 + 0x38u);
    goto loc_0028EB0C;
loc_0028EB0A:
    c.ecx = 0u;
loc_0028EB0C:
    Push(c, 0x8u);
    Push(c, 0x10u);
    CallAt(c, 0x0028C0F0, 0x0028EB15);
    if (c.eax != 0) goto loc_0028EB25;
loc_0028EB19:
    Push(c, 0x8u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x0028EB22);
    c.esp = c.esp + 0x8u;
loc_0028EB25:
    c.edx = R32(c.ebp + 0xCu);
    c.ecx = R32(c.ebp + 0x8u);
    c.esi = c.eax;
    c.eax = R32(c.ebp + 0x10u);
    W32(c.esi + 0x4u, c.eax);
    W32(c.esi, c.edx);
    c.edi = R32(c.ecx + c.ebx * 4 + 0x5Cu);
    c.eax = c.esp + 0x10u;
    c.ebx = c.edi + 0xD8u;
    CallAt(c, 0x0001D830, 0x0028EB48);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    CallAt(c, 0x000231F0, 0x0028EB57);
    if (c.eax != 0) {
        c.eax = R32(c.eax);
        if (c.eax != 0xFFFFFFFFu) goto loc_0028EB6F;
    }
    c.eax = 0u;
    W32(c.eax, c.esi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
loc_0028EB6F:
    if (c.eax >= R32(c.edi + 0xE0u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.edi + 0xE4u);
    c.eax = c.ecx + c.eax * 8 + 0x4u;
    c.edi = Pop(c);
    W32(c.eax, c.esi);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0xC);
}

// Stream_RetireRequest (00291850): once the stream system's (esi) request slot is done (state 3, or no slot): it
// unlinked, the current zone released, the slot id cleared for its memory context kind, state 2, and the request
// destroyed and freed (in: ESI)
void Stream_RetireRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x20u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = c.ebp | 0xFFFFFFFFu;
    c.ebx = 0u;
    ua = c.eax; ub = c.ebp;
    Push(c, c.edi);
    if (ua == ub) goto loc_00291879;
    c.ecx = R32(c.esi + c.eax * 4 + 0x38u);
    if (c.ecx == c.ebx) goto loc_00291879;
    SetLow8(c.ecx, (R32(c.ecx + 0xDCu) == 0x3u) ? 1u : 0u);
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0029191B;
loc_00291879:
    c.edi = R32(c.esi + c.eax * 4 + 0x38u);
    c.eax = R32(c.edi);
    c.ecx = R32(c.edi + 0x4u);
    W32(c.eax + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x4u);
    c.eax = R32(c.edi);
    W32(c.edx, c.eax);
    W32(c.esi + 0x364u, R32(c.esi + 0x364u) - 1u);
    c.eax = R32(c.esi + 0x354u);
    if (c.eax != c.ebx) {
        Push(c, c.eax);
        c.ecx = c.esi;
        CallAt(c, 0x0028C780, 0x002918A4);
        c.ecx = R32(c.esi + 0x354u);
        W32(c.ecx + 0x28u, c.ebp);
        W32(c.esi + 0x354u, c.ebx);
    }
    if (R32(c.edi + 0x78u) == c.ebx) {
        c.edx = R32(c.edi + 0x74u);
        c.ecx = R32(0x95F638u);
        Push(c, c.edx);
        CallAt(c, 0x0028E550, 0x002918C7);
        W32(c.edi + 0x78u, c.eax);
    }
    c.eax = R32(c.edi + 0x78u);
    c.eax = R32(c.eax);
    if (c.eax == c.ebx) {
        W32(c.esi + 0x2Cu, c.ebp);
        goto loc_002918EA;
    }
    if (c.eax == 0x7u) {
        W32(c.esi + 0x28u, c.ebp);
        goto loc_002918EA;
    }
    if (c.eax != 0x2u) goto loc_002918EA;
    W32(c.esi + 0x34u, c.ebp);
loc_002918EA:
    c.ecx = R32(c.esi + 0x20u);
    W32(c.esi + c.ecx * 4 + 0x38u, c.ebx);
    c.edx = R32(c.esi + 0x20u);
    W32(c.esi + c.edx * 4 + 0x1C4u, c.ebx);
    c.eax = c.edi;
    W32(c.esi + 0x10u, 0x2u);
    W32(c.esi + 0x20u, c.ebp);
    W32(c.esi + 0x24u, c.ebx);
    CallAt(c, 0x00291380, 0x0029190F);
    c.ecx = R32(0x95F624u);
    Push(c, c.edi);
    CallAt(c, 0x00044910, 0x0029191B);
loc_0029191B:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// StreamRequest_Init (00291FD0): a stream request record (esi) cleared and set up for the name (eax), pak and zone
// id (fixed name string, -1 handles, +0xDC 1, +0xE0 3), the load progress globals zeroed, then started
// (StreamRequest_Start with the 16-byte block); the record returned (ret 0x18) (in: ESI)
void StreamRequest_Init(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.edi);
    Push(c, c.eax);
    Push(c, 0x3Fu);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    c.edi = 0u;
    c.ebx = c.esi + 0x8u;
    Push(c, c.ebx);
    W32(c.esi, c.edi);
    W32(c.esi + 0x4u, c.edi);
    CallAt(c, 0x000442E0, 0x00291FEB);
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x18u)));
    c.eax = R32(c.esp + 0x20u);
    W8(c.ebx + 0x3Fu, uint8_t((c.edx & 0xFF)));
    c.ecx = R32(c.esp + 0x24u);
    W32(c.esi + 0x48u, c.eax);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x4Cu, c.edi);
    c.eax = c.eax | 0xFFFFFFFFu;
    W32(c.esi + 0x50u, c.eax);
    W32(c.esi + 0x58u, c.edi);
    W32(c.esi + 0x54u, c.edi);
    W32(c.esi + 0x60u, c.edi);
    W32(c.esi + 0x5Cu, c.edi);
    W32(c.esi + 0x68u, c.edi);
    W32(c.esi + 0x64u, c.edi);
    W32(c.esi + 0x70u, c.edi);
    W32(c.esi + 0x6Cu, c.edi);
    W32(c.esi + 0x80u, c.eax);
    W32(c.esi + 0x88u, c.eax);
    W32(c.esi + 0x74u, c.ecx);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.esi + 0x78u, c.edi);
    W32(c.esi + 0x7Cu, c.edi);
    W32(c.esi + 0x84u, c.edi);
    W32(c.esi + 0x8Cu, c.edi);
    W32(c.esi + 0xC0u, c.edi);
    W32(c.esi + 0xD4u, c.eax);
    c.eax = R32(c.esp + 0x28u);
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0x30u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x34u);
    W32(c.esi + 0xD8u, c.edi);
    W32(c.esi + 0xDCu, 0x1u);
    W32(c.esi + 0xE0u, 0x3u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = c.esi;
    W32(0x95F618u, c.xmm[0].u[0]);
    W32(0x95F61Cu, c.edi);
    W32(0x95F738u, c.edi);
    W32(0x95F73Cu, c.edi);
    W32(0x95F740u, c.xmm[0].u[0]);
    W32(0x95F744u, c.xmm[0].u[0]);
    W32(c.edx + 0xCu, c.ecx);
    CallAt(c, 0x00291F40, 0x002920B6);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x18);
}

// Stream_IsChunkReady (00292220): 1 in al when the request's (eax) current entry is read (flag 4, or its request
// done) or its read has reached the entry's end; else 0, with the load progress shown (in: EAX)
void Stream_IsChunkReady(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x80u);
    c.edx = R32(c.edi + 0x7Cu);
    c.edx = R32(c.edx + 0x8u);
    c.ecx = c.eax + c.eax * 2;
    c.eax = R32(c.edi + 0xD4u);
    c.ecx = R32(c.edx + c.ecx * 8 + 0x14u);
    c.eax = c.eax + c.eax * 4;
    c.ebx = c.ecx + c.eax * 4;
    CallAt(c, 0x00291960, 0x0029224D);
    c.esi = R32(c.ebx + 0xCu);
    c.eax = R32(c.edi + 0x80u);
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));
    c.edx = c.eax + c.eax * 2;
    c.eax = R32(c.edi + 0x7Cu);
    c.ecx = R32(c.eax + 0x8u);
    c.ebp = R32(c.ecx + c.edx * 8 + 0x10u);
    SetLow8(c.eax, uint32_t(R8(c.esi + c.ebp * 1 + 0xCu)));
    c.esi = c.esi + c.ebp;
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_002922AC;
    c.ebp = R32(c.esi + 0x10u);
    if (c.ebp == 0xFFFFFFFFu) goto loc_002922C0;
    Push(c, c.ebp);
    CallAt(c, 0x000C9DB0, 0x0029227E);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0xFFFFFFFFu) goto loc_002922AC;
    c.edi = R32(c.edi + 0xD8u);
    c.ecx = R32(c.esi + 0x14u);
    c.eax = R32(c.ebx + 0x8u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.edi = c.edi - c.ecx;
    Push(c, c.ebp);
    c.edi = c.edi + c.eax;
    CallAt(c, 0x000C9EA0, 0x002922A1);
    c.edx = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x8u;
    if (c.edx < c.edi) goto loc_002922B6;
loc_002922AC:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_002922B6:
    c.ecx = 0x95F738u;
    CallAt(c, 0x00024E40, 0x002922C0);
loc_002922C0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    SetLow8(c.eax, 0u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0028EAA0) { decomp::Stream_AddZoneRawFile(ctx); }
DECOMP_FUNC(00291850) { decomp::Stream_RetireRequest(ctx); }
DECOMP_FUNC(00291FD0) { decomp::StreamRequest_Init(ctx); }
DECOMP_FUNC(00292220) { decomp::Stream_IsChunkReady(ctx); }

// ---- from a3_r14.cpp ----
// Renderer, stream, file system, effects, sound bank and client functions with loops (batch r14),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r14.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Stream_RemoveFreeBlocks (0028C050): each heap of a zone record (+0x90, count +0x8C) taken off the heap list
// (0x8FF4A8, count 0x8FF5A8, the last moved in), released (0x42560) and its header returned to the header pool; then
// the count 0 (stdcall)
void Stream_RemoveFreeBlocks(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x8Cu);
    c.ebx = 0u;
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0028C0D9;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ebp + 0x90u;
    c.ebx = c.ebx;
loc_0028C070:
    c.ecx = R32(0x8FF5A8u);
    c.esi = R32(c.edi);
    c.eax = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_0028C0A5;
    c.edi = c.edi;
loc_0028C080:
    if (R32(c.eax * 4 + 0x8FF4A8u) != c.esi) {
        c.eax = c.eax + 1u;
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0028C080;
        goto loc_0028C0A5;
    }
    c.edx = R32(c.ecx * 4 + 0x8FF4A4u);
    c.ecx = c.ecx - 1u;
    W32(c.eax * 4 + 0x8FF4A8u, c.edx);
    W32(0x8FF5A8u, c.ecx);
loc_0028C0A5:
    Push(c, c.esi);
    CallAt(c, 0x00042560, 0x0028C0AB);
    c.ecx = R32(0x95F628u);
    c.esp = c.esp + 0x4u;
    Push(c, c.esi);
    CallAt(c, 0x00044910, 0x0028C0BA);
    c.eax = R32(c.ebp + 0x8Cu);
    c.ebx = c.ebx + 1u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0028C070;
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.ebp + 0x8Cu, 0x0u);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_0028C0D9:
    W32(c.ebp + 0x8Cu, c.ebx);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Stream_InitSmallHeaps (0028F4B0): the small heaps 0x95F624 (0xE4-byte blocks, 12 a page) and the heap header pool
// 0x95F628 (0x494-byte headers, 16 a page) set up over Z_Malloc'd objects (0 when that fails)
void Stream_InitSmallHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esp + 0xCu, c.edi);
    c.eax = c.esp + 0x18u;
    c.ecx = 0x10u;
    c.ebx = 0x4u;
    c.ecx = c.ecx;
loc_0028F4D0:
    W32(c.eax - 0x8u, c.edi);
    W32(c.eax - 0x4u, c.ebx);
    W32(c.eax, c.edi);
    c.eax = c.eax + 0xCu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0028F4D0;
    c.eax = R32(c.esp + 0xCu);
    ua = c.eax; ub = 0x10u;
    c.ecx = 0xE4u;
    c.edx = c.ebx;
    c.esi = 0xCu;
    if (int32_t(ua) < int32_t(ub)) {
        c.eax = c.eax + c.eax * 2;
        c.eax = c.esp + c.eax * 4 + 0x10u;
        W32(c.eax, c.ecx);
        W32(c.eax + 0x4u, c.edx);
        W32(c.eax + 0x8u, c.esi);
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);
    }
    Push(c, 0x3Cu);
    CallAt(c, 0x00042C10, 0x0028F50D);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.edi) {
        Push(c, c.edi);
        Push(c, 0x1u);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        c.ecx = c.eax;
        CallAt(c, 0x00044770, 0x0028F523);
        W32(0x95F624u, c.eax);
        goto loc_0028F530;
    }
    W32(0x95F624u, c.edi);
loc_0028F530:
    W32(c.esp + 0xCu, c.edi);
    c.eax = c.esp + 0x18u;
    c.ecx = 0x10u;
    c.ecx = c.ecx;
loc_0028F540:
    W32(c.eax - 0x8u, c.edi);
    W32(c.eax - 0x4u, c.ebx);
    W32(c.eax, c.edi);
    c.eax = c.eax + 0xCu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_0028F540;
    c.eax = R32(c.esp + 0xCu);
    c.esi = 0x10u;
    ua = c.eax; ub = c.esi;
    c.ecx = 0x494u;
    c.edx = c.ebx;
    if (int32_t(ua) < int32_t(ub)) {
        c.eax = c.eax + c.eax * 2;
        c.eax = c.esp + c.eax * 4 + 0x10u;
        W32(c.eax, c.ecx);
        W32(c.eax + 0x4u, c.edx);
        W32(c.eax + 0x8u, c.esi);
        W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);
    }
    Push(c, 0x3Cu);
    CallAt(c, 0x00042C10, 0x0028F57C);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.edi) {
        Push(c, c.edi);
        Push(c, 0x1u);
        c.ecx = c.esp + 0x14u;
        Push(c, c.ecx);
        c.ecx = c.eax;
        CallAt(c, 0x00044770, 0x0028F592);
        c.edi = Pop(c);
        c.esi = Pop(c);
        W32(0x95F628u, c.eax);
        c.ebx = Pop(c);
        c.esp = c.esp + 0xC4u;
        return Ret(c);
    }
    W32(0x95F628u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xC4u;
    return Ret(c);
}

// CodNote_FreeForZone (002C4020): every note of the list 0x8DDA50 (sentinel 0x8DDA54) of the zone (ebx, at +0x24)
// freed (CodNote_Free), the next one read first; the last node is not checked (in: EBX)
void CodNote_FreeForZone(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x8DDA50u);
    if (c.edi != 0) {
        c.esi = R32(c.edi);
        goto loc_002C4035;
    }
    c.esi = 0u;
loc_002C4035:
    if (c.edi == 0x8DDA54u) goto loc_002C4063;
    if (c.esi == 0) goto loc_002C4063;
loc_002C4041:
    ua = c.esi;
    c.eax = c.edi;
    c.ecx = c.esi;
    if (ua != 0) {
        c.edi = c.esi;
        c.esi = R32(c.esi);
    }
    W32(c.esp + 0xCu, c.ecx);
    if (R32(c.eax + 0x24u) == c.ebx) {
        Push(c, c.eax);
        CallAt(c, 0x002BE860, 0x002C405C);
        c.esp = c.esp + 0x4u;
    }
    if (c.esi != 0) goto loc_002C4041;
loc_002C4063:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// ResourceManager_RemoveZone (002C5C60): the zone taken off the active list (ids +0x19C, values +0x10, count +0xC,
// the last moved in); when it was there every used actor's sentient info reset, the view entity's box emptied,
// Vehicle_ResetCachedBounds and the vehicle records cleared (thiscall, ret 4) (in: ECX)
void ResourceManager_RemoveZone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0xCu);
    SetLow8(c.edx, 0u);
    c.eax = 0u;
    ua = c.esi;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_002C5D92;
    c.esi = c.ecx + 0x19Cu;
    c.edi = c.ecx + 0x10u;
loc_002C5C84:
    c.ebx = R32(c.esi);
    if (c.ebx == R32(c.ebp + 0x8u)) {
        c.edx = R32(c.ecx + 0xCu);
        c.ebx = c.edx - 0x1u;
        if (int32_t(c.eax) < int32_t(c.ebx)) {
            c.edx = R32(c.ecx + c.edx * 4 + 0xCu);
            W32(c.edi, c.edx);
            c.edx = R32(c.ecx + 0xCu);
            c.edx = R32(c.ecx + c.edx * 4 + 0x198u);
            W32(c.esi, c.edx);
            c.eax = c.eax - 1u;
            c.edi = c.edi - 0x4u;
            c.esi = c.esi - 0x4u;
        }
        W32(c.ecx + 0xCu, R32(c.ecx + 0xCu) - 1u);
        SetLow8(c.edx, 0x1u);
    }
    c.ebx = R32(c.ecx + 0xCu);
    c.eax = c.eax + 1u;
    c.edi = c.edi + 0x4u;
    c.esi = c.esi + 0x4u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002C5C84;
    if ((c.edx & 0xFF) == 0) goto loc_002C5D92;
    c.esi = 0x985384u;
    c.edi = c.edi;
loc_002C5CD0:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002C5CE0;
    if (R32(c.eax) == 0x0u) goto loc_002C5CE0;
    CallAt(c, 0x00203130, 0x002C5CE0);
loc_002C5CE0:
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x985404u)) goto loc_002C5CD0;
    c.eax = R32(0x95F534u);
    c.eax = R32(c.eax + 0x4u);
    if (c.eax != 0) {
        LoadSS(c, 0, R32(0x82EED0u));
        c.ecx = c.eax + 0x430u;
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
        c.esi = R32(c.esp + 0x10u);
        c.edx = c.ecx;
        W32(c.edx, c.esi);
        c.esi = R32(c.esp + 0x14u);
        W32(c.edx + 0x4u, c.esi);
        c.esi = R32(c.esp + 0x18u);
        W32(c.edx + 0x8u, c.esi);
        c.esi = R32(c.esp + 0x1Cu);
        W32(c.edx + 0xCu, c.esi);
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
        c.ecx = R32(c.esp + 0x10u);
        c.edx = R32(c.esp + 0x14u);
        c.eax = c.eax + 0x440u;
        W32(c.eax, c.ecx);
        c.ecx = R32(c.esp + 0x18u);
        W32(c.eax + 0x4u, c.edx);
        c.edx = R32(c.esp + 0x1Cu);
        W32(c.eax + 0x8u, c.ecx);
        W32(c.eax + 0xCu, c.edx);
    }
    CallAt(c, 0x0024F5F0, 0x002C5D7B);
    c.eax = 0x94D95Cu;
loc_002C5D80:
    W32(c.eax, 0x0u);
    c.eax = c.eax + 0x84u;
    if (int32_t(c.eax) < int32_t(0x95029Cu)) goto loc_002C5D80;
loc_002C5D92:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Scn_LoadZoneData (002EE600): a zone's scene data (eax) relocated (table ebx +0x4C) and stored at table + 4 + zone
// (edi) * 4, its free block handed to the zone's memory context, the byte list cleared, then Scn_SpawnZone and table
// +0x194 set (in: EAX, EBX, EDI)
void Scn_LoadZoneData(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    c.edx = R32(c.esi + 0x4Cu);
    c.edx = c.edx + c.esi;
    Push(c, c.esi);
    c.ecx = c.edx;
    W32(c.esi + 0x4Cu, c.edx);
    CallAt(c, 0x00055B00, 0x002EE613);
    W32(c.ebx + c.edi * 4 + 0x4u, c.esi);
    c.ecx = R32(c.esi + 0x48u);
    if (c.ecx == 0) goto loc_002EE63D;
    if (int32_t(c.edi) < 0) goto loc_002EE632;
    if (int32_t(c.edi) >= int32_t(0x63u)) goto loc_002EE632;
    c.eax = R32(0x95F638u);
    c.eax = R32(c.eax + c.edi * 4 + 0x38u);
    goto loc_002EE634;
loc_002EE632:
    c.eax = 0u;
loc_002EE634:
    c.edx = R32(c.esi + 0x8u);
    Push(c, c.ecx);
    CallAt(c, 0x0028D860, 0x002EE63D);
loc_002EE63D:
    c.ecx = R32(c.esi + 0x40u);
    c.esi = c.esi + 0x40u;
    c.eax = 0u;
    if (int32_t(c.ecx) == 0) goto loc_002EE666;
    c.esp = c.esp;
loc_002EE650:
    ua = c.eax; ub = R32(c.esi);
    c.ecx = c.eax;
    if (ua >= ub) {
        c.ecx = 0u;
    }
    c.edx = R32(c.esi + 0x4u);
    W8(c.ecx + c.edx * 1, uint8_t(0x0u));
    c.ecx = R32(c.esi);
    c.eax = c.eax + 1u;
    if (c.eax < c.ecx) goto loc_002EE650;
loc_002EE666:
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x002EE550, 0x002EE66D);
    if (R32(c.esi) > 0x0u) {
        W32(c.ebx + 0x194u, c.esi);
    }
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0028C050) { decomp::Stream_RemoveFreeBlocks(ctx); }
DECOMP_FUNC(0028F4B0) { decomp::Stream_InitSmallHeaps(ctx); }
namespace decomp::exact {
// SoundBank_AddPart (002C3500): a sound bank part (index) set for the bank with a hashed name (eax) in the table
// (0x84 bytes each, count +8): data at +0x3C + index * 4; a new bank (fewer than 16) is made with that name and zone
// and every other field 0 or -1 (ret 0x10) (in: EAX)
static void SoundBank_AddPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8Cu;  // 002C3500 sub esp, 0x8C
    Push(c, c.ebx);  // 002C3506 push ebx
    Push(c, c.ebp);  // 002C3507 push ebp
    Push(c, c.esi);  // 002C3508 push esi
    Push(c, c.edi);  // 002C3509 push edi
    c.edi = R32(c.esp + 0xA0u);  // 002C350A mov edi, [esp+0xA0]
    c.ecx = R32(c.edi + 0x8u);  // 002C3511 mov ecx, [edi+0x08]
    c.esi = 0u;  // 002C3514 xor esi, esi
    c.ebx = 0u;  // 002C3516 xor ebx, ebx
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x14u, c.ecx);  // 002C351A mov [esp+0x14], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C358B;  // 002C351E jle 0x002C358B
    c.ecx = c.edi + 0xCu;  // 002C3520 lea ecx, [edi+0x0C]
    c.edi = c.edi - c.eax;  // 002C3523 sub edi, eax
    W32(c.esp + 0x10u, c.ecx);  // 002C3525 mov [esp+0x10], ecx
    c.edi = c.edi + 0xCu;  // 002C3529 add edi, 0x0C
    c.esp = c.esp;  // 002C352C lea esp, [esp]
loc_002C3530:
    c.edx = 0u;  // 002C3530 xor edx, edx
    c.ecx = c.eax;  // 002C3532 mov ecx, eax
loc_002C3534:
    c.ebp = R32(c.edi + c.ecx * 1);  // 002C3534 mov ebp, [edi+ecx*1]
    if (c.ebp == R32(c.ecx)) {  // 002C3539 jnz 0x002C3567
        c.edx = c.edx + 1u;  // 002C353B inc edx
        c.ecx = c.ecx + 0x4u;  // 002C353C add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_002C3534;  // 002C3542 jl 0x002C3534
        c.edx = R32(c.esp + 0xACu);  // 002C3544 mov edx, [esp+0xAC]
        c.eax = R32(c.esp + 0x10u);  // 002C354B mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0xA4u);  // 002C354F mov ecx, [esp+0xA4]
        c.edi = Pop(c);  // 002C3556 pop edi
        c.esi = Pop(c);  // 002C3557 pop esi
        c.ebp = Pop(c);  // 002C3558 pop ebp
        W32(c.eax + c.ecx * 4 + 0x3Cu, c.edx);  // 002C3559 mov [eax+ecx*4+0x3C], edx
        c.ebx = Pop(c);  // 002C355D pop ebx
        c.esp = c.esp + 0x8Cu;  // 002C355E add esp, 0x8C
        return Ret(c, 0x10);  // 002C3564 ret 0x10
    }
    c.ebp = R32(c.esp + 0x10u);  // 002C3567 mov ebp, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002C356B mov ecx, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002C356F inc ebx
    c.ebp = c.ebp + 0x84u;  // 002C3570 add ebp, 0x84
    c.edi = c.edi + 0x84u;  // 002C3576 add edi, 0x84
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x10u, c.ebp);  // 002C357E mov [esp+0x10], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_002C3530;  // 002C3582 jl 0x002C3530
    c.edi = R32(c.esp + 0xA0u);  // 002C3584 mov edi, [esp+0xA0]
loc_002C358B:
    c.edx = R32(c.eax);  // 002C358B mov edx, [eax]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 002C358D or ecx, 0xFFFFFFFF
    W32(c.esp + 0x6Cu, c.ecx);  // 002C3590 mov [esp+0x6C], ecx
    W32(c.esp + 0x84u, c.ecx);  // 002C3594 mov [esp+0x84], ecx
    W32(c.esp + 0x70u, c.ecx);  // 002C359B mov [esp+0x70], ecx
    W32(c.esp + 0x88u, c.ecx);  // 002C359F mov [esp+0x88], ecx
    W32(c.esp + 0x74u, c.ecx);  // 002C35A6 mov [esp+0x74], ecx
    W32(c.esp + 0x8Cu, c.ecx);  // 002C35AA mov [esp+0x8C], ecx
    W32(c.esp + 0x78u, c.ecx);  // 002C35B1 mov [esp+0x78], ecx
    W32(c.esp + 0x90u, c.ecx);  // 002C35B5 mov [esp+0x90], ecx
    W32(c.esp + 0x7Cu, c.ecx);  // 002C35BC mov [esp+0x7C], ecx
    W32(c.esp + 0x94u, c.ecx);  // 002C35C0 mov [esp+0x94], ecx
    W32(c.esp + 0x80u, c.ecx);  // 002C35C7 mov [esp+0x80], ecx
    W32(c.esp + 0x98u, c.ecx);  // 002C35CE mov [esp+0x98], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002C35D5 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 002C35D8 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 002C35DC mov edx, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 002C35DF mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0xCu);  // 002C35E3 mov ecx, [eax+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 002C35E6 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x10u);  // 002C35EA mov edx, [eax+0x10]
    W32(c.esp + 0x24u, c.ecx);  // 002C35ED mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x14u);  // 002C35F1 mov ecx, [eax+0x14]
    W32(c.esp + 0x28u, c.edx);  // 002C35F4 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x18u);  // 002C35F8 mov edx, [eax+0x18]
    c.eax = R32(c.eax + 0x1Cu);  // 002C35FB mov eax, [eax+0x1C]
    W32(c.esp + 0x2Cu, c.ecx);  // 002C35FE mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0xA8u);  // 002C3602 mov ecx, [esp+0xA8]
    W32(c.esp + 0x38u, c.ecx);  // 002C3609 mov [esp+0x38], ecx
    c.ecx = R32(c.edi + 0x8u);  // 002C360D mov ecx, [edi+0x08]
    ua = c.ecx; ub = 0x10u;
    W32(c.esp + 0x30u, c.edx);  // 002C3613 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0xA4u);  // 002C3617 mov edx, [esp+0xA4]
    W32(c.esp + 0x34u, c.eax);  // 002C361E mov [esp+0x34], eax
    c.eax = R32(c.esp + 0xACu);  // 002C3622 mov eax, [esp+0xAC]
    W32(c.esp + 0x3Cu, c.esi);  // 002C3629 mov [esp+0x3C], esi
    W32(c.esp + 0x54u, c.esi);  // 002C362D mov [esp+0x54], esi
    W32(c.esp + 0x40u, c.esi);  // 002C3631 mov [esp+0x40], esi
    W32(c.esp + 0x58u, c.esi);  // 002C3635 mov [esp+0x58], esi
    W32(c.esp + 0x44u, c.esi);  // 002C3639 mov [esp+0x44], esi
    W32(c.esp + 0x5Cu, c.esi);  // 002C363D mov [esp+0x5C], esi
    W32(c.esp + 0x48u, c.esi);  // 002C3641 mov [esp+0x48], esi
    W32(c.esp + 0x60u, c.esi);  // 002C3645 mov [esp+0x60], esi
    W32(c.esp + 0x4Cu, c.esi);  // 002C3649 mov [esp+0x4C], esi
    W32(c.esp + 0x64u, c.esi);  // 002C364D mov [esp+0x64], esi
    W32(c.esp + 0x50u, c.esi);  // 002C3651 mov [esp+0x50], esi
    W32(c.esp + 0x68u, c.esi);  // 002C3655 mov [esp+0x68], esi
    W32(c.esp + c.edx * 4 + 0x54u, c.eax);  // 002C3659 mov [esp+edx*4+0x54], eax
    if (int32_t(ua) < int32_t(ub)) {  // 002C365D jnl 0x002C3678
        c.edx = c.ecx;  // 002C365F mov edx, ecx
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x84u));  // 002C3661 imul edx, edx, 0x84
        c.ecx = c.ecx + 1u;  // 002C3667 inc ecx
        W32(c.edi + 0x8u, c.ecx);  // 002C3668 mov [edi+0x08], ecx
        c.eax = c.edx + c.edi * 1 + 0xCu;  // 002C366B lea eax, [edx+edi*1+0x0C]
        c.ecx = c.esp + 0x18u;  // 002C366F lea ecx, [esp+0x18]
        CallAt(c, 0x0001F740, 0x002C3678);  // 002C3673 call 0x0001F740
    }
    c.edi = Pop(c);  // 002C3678 pop edi
    c.esi = Pop(c);  // 002C3679 pop esi
    c.ebp = Pop(c);  // 002C367A pop ebp
    c.ebx = Pop(c);  // 002C367B pop ebx
    c.esp = c.esp + 0x8Cu;  // 002C367C add esp, 0x8C
    return Ret(c, 0x10);  // 002C3682 ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3500) { decomp::exact::SoundBank_AddPart(ctx); }
DECOMP_FUNC(002C4020) { decomp::CodNote_FreeForZone(ctx); }
DECOMP_FUNC(002C5C60) { decomp::ResourceManager_RemoveZone(ctx); }
DECOMP_FUNC(002EE600) { decomp::Scn_LoadZoneData(ctx); }

// ---- from a3_r16.cpp ----
// agent 3, batch r16: vehicle spawn, stream, file system, sound, script and server reload functions,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r16.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Stream_PrintSlotMap (0028C910): best name from what it does (the stream slot map as text): one character per slot
// (count at +0x10 of 0x95F62C): '.' free, '/' or '\' in one of the two bit masks (arguments), 'X' in both (the debug
// break 0x42460 called for each slot when the flag argument is clear), printed as "[%s]" into the buffer (argument);
// returns a float sum that only ever adds 0 (in: EBX)
void Stream_PrintSlotMap(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x404u;
    c.eax = R32(0x95F62Cu);
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x10u);
    c.esi = 0u;
    ua = c.edi;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    if (int32_t(ua) <= 0) goto loc_0028C9AE;
    Push(c, c.ebx);
loc_0028C930:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x428u)));
    ua = (c.eax & 0xFF);
    SetLow8(c.ebx, 0x2Eu);
    if (ua == 0) goto loc_0028C99F;
    c.ecx = c.esi;
    c.ecx = c.ecx & 0x1Fu;
    c.eax = c.esi;
    c.edx = 0x1u;
    c.eax = uint32_t(int32_t(c.eax) >> 5u);
    c.edx = c.edx << (c.ecx & 31);
    c.eax = c.eax << 2u;
    c.ecx = R32(c.esp + c.eax * 1 + 0x418u);
    c.ecx = c.ecx & c.edx;
    if (c.ecx != 0) {
        x87_push(c, double(F(c.esp + 0xCu)));
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        FstpF(c, c.esp + 0xCu);
    }
    c.eax = R32(c.esp + c.eax * 1 + 0x420u);
    c.eax = c.eax & c.edx;
    if (c.eax != 0) {
        x87_push(c, double(F(c.esp + 0xCu)));
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        FstpF(c, c.esp + 0xCu);
    }
    if (c.ecx == 0) goto loc_0028C997;
    if (c.eax != 0) {
        SetLow8(c.ebx, 0x58u);
        goto loc_0028C9A4;
    }
    if (c.ecx == 0) goto loc_0028C997;
    SetLow8(c.ebx, 0x2Fu);
    goto loc_0028C9A4;
loc_0028C997:
    if (c.eax == 0) goto loc_0028C9A4;
    SetLow8(c.ebx, 0x5Cu);
    goto loc_0028C9A4;
loc_0028C99F:
    CallAt(c, 0x00042460, 0x0028C9A4);
loc_0028C9A4:
    W8(c.esp + c.esi * 1 + 0x10u, uint8_t((c.ebx & 0xFF)));
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_0028C930;
    c.ebx = Pop(c);
loc_0028C9AE:
    c.ecx = R32(0x95F62Cu);
    c.eax = c.esp + 0xCu;
    W8(c.esp + c.edi * 1 + 0xCu, uint8_t(0x0u));
    c.edx = R32(c.ecx + 0x10u);
    c.ecx = R32(c.esp + 0x410u);
    Push(c, c.eax);
    Push(c, 0x838364u);
    Push(c, c.ecx);
    W8(c.esp + c.edx * 1 + 0x18u, uint8_t(0x0u));
    CallAt(c, 0x001EE901, 0x0028C9D8);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.esp = c.esp + 0xCu;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x404u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0028C910) { decomp::Stream_PrintSlotMap(ctx); }

// ---- from cg_small6.cpp ----
// Small client game (HUD, view, local entities, events) and stream helpers in 0x270000-0x28BFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/cg_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// Stream_SetField1C0 (0028BBF0): ecx stored at eax+0x1C0 (in: EAX, ECX)
static void Stream_SetField1C0(X86Context& c) {
    W32(c.eax + 0x1C0u, c.ecx);  // 0028BBF0 mov [eax+0x1C0], ecx
    return Ret(c);  // 0028BBF6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BBF0) { decomp::exact::Stream_SetField1C0(ctx); }
namespace decomp::exact {
// Stream_Thunk_CA690 (0028BC00): a jump to 0xCA690
static void Stream_Thunk_CA690(X86Context& c) {
    return Jump(c, 0x000CA690);  // 0028BC00 jmp 0x000CA690
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC00) { decomp::exact::Stream_Thunk_CA690(ctx); }
namespace decomp::exact {
// Stream_ClearField18 (0028BDA0): the word at eax+0x18 cleared (in: EAX)
static void Stream_ClearField18(X86Context& c) {
    W32(c.eax + 0x18u, 0x0u);  // 0028BDA0 mov dword ptr [eax+0x18], 0x00
    return Ret(c);  // 0028BDA7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BDA0) { decomp::exact::Stream_ClearField18(ctx); }
namespace decomp::exact {
// Stream_ClearSlot5C (0028BDF0): the word at eax+0x5C + ecx*4 cleared (in: EAX, ECX)
static void Stream_ClearSlot5C(X86Context& c) {
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);  // 0028BDF0 mov dword ptr [eax+ecx*4+0x5C], 0x00
    return Ret(c);  // 0028BDF8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BDF0) { decomp::exact::Stream_ClearSlot5C(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Res_Destruct_2AEB20 (002AEB20): the vtable set to 0x83261C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2AEB20(X86Context& c) {
    W32(c.ecx, 0x83261Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_2AEB30 (002AEB30): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x83261C and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_2AEB30(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    W32(c.edx, 0x83261Cu);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Zone_FindAssetByNameThunk (002B8980): a jump to Zone_FindAssetByName
void Zone_FindAssetByNameThunk(X86Context& c) {
    return Jump(c, 0x00298490);
}

}  // namespace
}  // namespace
DECOMP_FUNC(002AEB20) { decomp::Res_Destruct_2AEB20(ctx); }
DECOMP_FUNC(002AEB30) { decomp::Res_Construct_2AEB30(ctx); }
DECOMP_FUNC(002B8980) { decomp::Zone_FindAssetByNameThunk(ctx); }
namespace decomp::exact {
// Zone_FindHashValue (002C02A0): the value of a zone entry by its hash (Zone_FindByHash): its +8, or +0xC when that
// is 0; 0 when missing
static void Zone_FindHashValue(X86Context& c) {
    Push(c, c.esi);  // 002C02A0 push esi
    Push(c, c.eax);  // 002C02A1 push eax
    c.eax = R32(0x95F5D8u);  // 002C02A2 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002C02A7 xor esi, esi
    CallAt(c, 0x002984F0, 0x002C02AE);  // 002C02A9 call 0x002984F0
    if (c.eax != 0) {  // 002C02B0 jz 0x002C02C2
        c.ecx = R32(c.eax + 0x8u);  // 002C02B2 mov ecx, [eax+0x08]
        if (c.ecx == 0) {  // 002C02B7 jnz 0x002C02BE
            c.eax = R32(c.eax + 0xCu);  // 002C02B9 mov eax, [eax+0x0C]
            c.esi = Pop(c);  // 002C02BC pop esi
            return Ret(c);  // 002C02BD ret
        }
        c.eax = c.ecx;  // 002C02BE mov eax, ecx
        c.esi = Pop(c);  // 002C02C0 pop esi
        return Ret(c);  // 002C02C1 ret
    }
    c.eax = c.esi;  // 002C02C2 mov eax, esi
    c.esi = Pop(c);  // 002C02C4 pop esi
    return Ret(c);  // 002C02C5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C02A0) { decomp::exact::Zone_FindHashValue(ctx); }

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_qcom_small6(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_qcom_small6(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_qcom_small6(c, 0));
    x87_pop(c);
}

// StreamRequest_GetProgress (0028C2D0): a request's progress on the x87 stack: its done count (+0xD4) over the
// file's size when loading (+0xDC 1, +0xE0 2), 0 while waiting, 1 otherwise (in: EAX)
void StreamRequest_GetProgress(X86Context& c) {
    Push(c, c.ecx);
    if (R32(c.eax + 0xDCu) == 0x1u) {
        if (R32(c.eax + 0xE0u) == 0x2u) {
            c.ecx = R32(c.eax + 0xD4u);
            { uint32_t ea = (uint32_t)(c.eax + 0xD4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
            if (int32_t(c.ecx) < 0) {
                { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_qcom_small6(c, 0); ST_qcom_small6(c, 0) = x87_prec(c, (d + s)); }
            }
            c.ecx = R32(c.eax + 0x80u);
            c.eax = R32(c.eax + 0x7Cu);
            c.edx = c.ecx + c.ecx * 2;
            c.ecx = R32(c.eax + 0x8u);
            c.edx = uint32_t(R16(c.ecx + c.edx * 8 + 0xEu));
            W32(c.esp, c.edx);
            { uint32_t ea = (uint32_t)(c.esp); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST_qcom_small6(c, 0); ST_qcom_small6(c, 0) = x87_prec(c, (d / s)); }
            c.ecx = Pop(c);
            return Ret(c);
        }
        x87_push(c, double(F(0x83EAFCu)));
        c.ecx = Pop(c);
        return Ret(c);
    }
    x87_push(c, double(F(0x83EB20u)));
    c.ecx = Pop(c);
    return Ret(c);
}

// Stream_SetLoadPercent (0028C430): with more than one client (0x934248) bit 0 of the stream's +0x190 set and its
// +0x194 read from a cvar string (0x1EF056); else that bit cleared
void Stream_SetLoadPercent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x934248u);
    ua = c.ecx; ub = 0x1u;
    c.eax = R32(0x95F640u);
    if (int32_t(ua) > int32_t(ub)) {
        Push(c, c.esi);
        c.esi = R32(c.eax + 0x190u);
        c.esi = c.esi | 0x1u;
        ua = c.ecx; ub = 0x1u;
        W32(c.eax + 0x190u, c.esi);
        c.ecx = 0x82DFEBu;
        if (ua > ub) {
            c.ecx = R32(0x92DF94u);
        }
        Push(c, c.ecx);
        c.esi = c.eax;
        CallAt(c, 0x001EF056, 0x0028C468);
        FstpF_qcom_small6(c, c.esi + 0x194u);
        c.esp = c.esp + 0x4u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.eax + 0x190u);
    c.edx = R32(c.eax + 0x190u);
    c.ecx = ~c.ecx;
    c.ecx = c.ecx ^ c.edx;
    c.ecx = c.ecx & 0x1u;
    c.edx = c.edx ^ c.ecx;
    W32(c.eax + 0x190u, c.edx);
    return Ret(c);
}

// Stream_ReleaseEffectsThunk (0028D020): Stream_ReleaseEffects of the resource manager (0x95F630)
void Stream_ReleaseEffectsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);
    return Jump(c, 0x0028CD60);
}

// Stream_ReleaseZoneSkeletonsThunk (0028D030): Stream_ReleaseZoneSkeletons of the resource manager (0x95F630) and
// the argument
void Stream_ReleaseZoneSkeletonsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    CallAt(c, 0x0028CDE0, 0x0028D03F);
    return Ret(c);
}

// Stream_ReleaseMeshFilesThunk (0028D050): Stream_ReleaseMeshFiles of eax and the resource manager (0x95F630)
void Stream_ReleaseMeshFilesThunk(X86Context& c) {
    c.ecx = R32(0x95F630u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0028CE60, 0x0028D05D);
    return Ret(c);
}

// Stream_ReleaseFontsThunk (0028D060): Stream_ReleaseFonts of the resource manager (0x95F630)
void Stream_ReleaseFontsThunk(X86Context& c) {
    c.eax = R32(0x95F630u);
    return Jump(c, 0x0028CEF0);
}

// Stream_ReleaseTexturesThunk (0028D070): Stream_ReleaseTextures of the resource manager (0x95F630) and the argument
void Stream_ReleaseTexturesThunk(X86Context& c) {
    c.eax = R32(0x95F630u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    CallAt(c, 0x0028CF40, 0x0028D07F);
    return Ret(c);
}

// Stream_MoveZoneToHeap (0028D8D0): a zone (ebx+0x7C) copied into a new 16-aligned block (Heap_Alloc16) unrelocated
// and relocated there (Stream_UnrelocateZone, Stream_RelocateZone), the flag at 0x95F610 cleared (in: EBX)
void Stream_MoveZoneToHeap(X86Context& c) {
    c.eax = R32(c.ebx + 0x7Cu);
    c.eax = R32(c.eax + 0x10u);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    CallAt(c, 0x00042C30, 0x0028D8DF);
    c.esi = R32(c.ebx + 0x7Cu);
    c.esp = c.esp + 0x4u;
    c.ebp = c.eax;
    CallAt(c, 0x00024B90, 0x0028D8EC);
    c.esi = R32(c.ebx + 0x7Cu);
    c.ecx = R32(c.esi + 0x10u);
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.edi = c.ebp;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    Push(c, 0x1u);
    c.edx = c.ebp;
    W8(0x95F610u, uint8_t(0x0u));
    W32(c.ebx + 0x84u, c.ebp);
    W32(c.ebx + 0x7Cu, c.ebp);
    CallAt(c, 0x00024C10, 0x0028D91B);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// Res_DestructWithCommand_28E010 (0028E010): the command 0x838320 removed (Cmd_RemoveCommand) and the resource (esi)
// destructed (ResourceManager_Destruct) (in: ESI)
void Res_DestructWithCommand_28E010(X86Context& c) {
    Push(c, 0x838320u);
    W32(c.esi, 0x838214u);
    CallAt(c, 0x002B1DC0, 0x0028E020);
    c.esp = c.esp + 0x4u;
    W32(c.esi, 0x838308u);
    c.ecx = c.esi;
    return Jump(c, 0x0028D7D0);
}

// Stream_ShutdownList (0028E5E0): the command 0x8383A0 removed and the list at 0x95F608 (count 0x95F60C) freed and
// cleared
void Stream_ShutdownList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x8383A0u);
    CallAt(c, 0x002B1DC0, 0x0028E5EA);
    c.eax = R32(0x95F608u);
    c.ecx = 0u;
    c.esp = c.esp + 0x4u;
    ua = c.eax; ub = c.ecx;
    W32(0x95F60Cu, c.ecx);
    W32(0x95F608u, c.ecx);
    if (ua != ub) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0028E60A);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// StreamRequest_Abort (0028F480): a loading request (esi, +0xDC 1) cancelled (StreamRequest_Cancel) and marked done
// (+0xDC 2) and aborted (+0xE0 4) (in: ESI)
void StreamRequest_Abort(X86Context& c) {
    if (R32(c.esi + 0xDCu) == 0x1u) {
        Push(c, c.esi);
        CallAt(c, 0x0028F2F0, 0x0028F48F);
    }
    W32(c.esi + 0xDCu, 0x2u);
    W32(c.esi + 0xE0u, 0x4u);
    return Ret(c);
}

// Stream_CreateResourceManager (0028FC80): the resource manager allocated (0x42C60, 0x1E8 bytes) and constructed
// (ResourceManager_Construct) into 0x95F630, or 0 when that fails
void Stream_CreateResourceManager(X86Context& c) {
    Push(c, 0x1E8u);
    Push(c, 0x4u);
    CallAt(c, 0x00042C60, 0x0028FC8C);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        Push(c, c.esi);
        c.esi = c.eax;
        CallAt(c, 0x0028EC30, 0x0028FC9B);
        W32(0x95F630u, c.eax);
        c.esi = Pop(c);
        return Ret(c);
    }
    W32(0x95F630u, 0x0u);
    return Ret(c);
}

// Stream_ReleaseAnimsThunk (00290DE0): Stream_ReleaseAnims of eax and the resource manager (0x95F630)
void Stream_ReleaseAnimsThunk(X86Context& c) {
    c.ecx = R32(0x95F630u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00290C00, 0x00290DED);
    return Ret(c);
}

// StreamRequest_AbortCellMeshes (00291240): a loading request (esi, +0xDC 1) cancelled, marked done and aborted, and
// its zone's cell meshes released (Pak_ReleaseCellMeshesForZone) (in: ESI)
void StreamRequest_AbortCellMeshes(X86Context& c) {
    if (R32(c.esi + 0xDCu) == 0x1u) {
        Push(c, c.esi);
        CallAt(c, 0x0028F2F0, 0x0029124F);
    }
    c.eax = R32(c.esi + 0x74u);
    c.ecx = R32(0x95F640u);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esi + 0xE0u, 0x4u);
    W32(c.esi + 0xDCu, 0x2u);
    CallAt(c, 0x00290FE0, 0x00291273);
    return Ret(c);
}

// Stream_OnEvent3 (00291940): on event 3 (the argument) 0x33AA20 called with 0x95F8D0
void Stream_OnEvent3(X86Context& c) {
    if (R32(c.esp + 0x4u) == 0x3u) {
        Push(c, 0x95F8D0u);
        CallAt(c, 0x0033AA20, 0x00291951);
    }
    return Ret(c);
}

// StreamRequest_Start (00291F40): a stream request (eax) started: its memory allocated (StreamMem_Alloc) from the
// size rounded to a whole number when positive, its fields filled from the arguments (in: EAX)
void StreamRequest_Start(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {
        c.edx = R32(c.esp + 0x8u);
        c.eax = R32(c.esp + 0xCu);
        c.esp = c.esp - 0x10u;
        c.ecx = c.esp;
        W32(c.ecx, c.edx);
        c.edx = R32(c.esp + 0x20u);
        W32(c.ecx + 0x4u, c.eax);
        c.eax = R32(c.esp + 0x24u);
        W32(c.ecx + 0x8u, c.edx);
        W32(c.ecx + 0xCu, c.eax);
        c.eax = R32(0x95F62Cu);
        c.ecx = c.esp + 0x18u;
        Push(c, c.ecx);
        CallAt(c, 0x0028D5E0, 0x00291F91);
        c.ecx = R32(c.eax);
        c.edx = c.esi + 0x54u;
        W32(c.edx, c.ecx);
        c.ecx = R32(c.eax + 0x4u);
        W32(c.edx + 0x4u, c.ecx);
        c.ecx = R32(c.eax + 0x8u);
        W32(c.edx + 0x8u, c.ecx);
        c.eax = R32(c.eax + 0xCu);
        W32(c.edx + 0xCu, c.eax);
    }
    W32(c.esi + 0xDCu, 0x1u);
    W32(c.esi + 0xE0u, 0x0u);
    CallAt(c, 0x00291EB0, 0x00291FC3);
    c.esi = Pop(c);
    return Ret(c, 0x10);
}

// Zone_FindValueByHash (0029AD60): the value (+4) of the zone entry with the hash eax (Zone_FindByHash), or 0
void Zone_FindValueByHash(X86Context& c) {
    Push(c, c.eax);
    c.eax = R32(0x95F5D8u);
    CallAt(c, 0x002984F0, 0x0029AD6B);
    if (c.eax != 0) {
        c.eax = R32(c.eax + 0x4u);
        return Ret(c);
    }
    c.eax = 0u;
    return Ret(c);
}

// Zone_FindByNameIn (0029ADB0): when the name (eax) is set, its zone entry by its case-free hash (String_HashNoCase,
// Zone_FindByHash) in the argument's table (ret 4) (in: EAX)
void Zone_FindByNameIn(X86Context& c) {
    if (c.eax == 0) {
        return Ret(c, 0x4);
    }
    CallAt(c, 0x00024440, 0x0029ADBC);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    CallAt(c, 0x002984F0, 0x0029ADC6);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace

DECOMP_FUNC(0028C2D0) { decomp::StreamRequest_GetProgress(ctx); }
DECOMP_FUNC(0028C430) { decomp::Stream_SetLoadPercent(ctx); }
DECOMP_FUNC(0028D020) { decomp::Stream_ReleaseEffectsThunk(ctx); }
DECOMP_FUNC(0028D030) { decomp::Stream_ReleaseZoneSkeletonsThunk(ctx); }
DECOMP_FUNC(0028D050) { decomp::Stream_ReleaseMeshFilesThunk(ctx); }
DECOMP_FUNC(0028D060) { decomp::Stream_ReleaseFontsThunk(ctx); }
DECOMP_FUNC(0028D070) { decomp::Stream_ReleaseTexturesThunk(ctx); }
DECOMP_FUNC(0028D8D0) { decomp::Stream_MoveZoneToHeap(ctx); }
DECOMP_FUNC(0028E010) { decomp::Res_DestructWithCommand_28E010(ctx); }
DECOMP_FUNC(0028E5E0) { decomp::Stream_ShutdownList(ctx); }
DECOMP_FUNC(0028F480) { decomp::StreamRequest_Abort(ctx); }
DECOMP_FUNC(0028FC80) { decomp::Stream_CreateResourceManager(ctx); }
DECOMP_FUNC(00290DE0) { decomp::Stream_ReleaseAnimsThunk(ctx); }
DECOMP_FUNC(00291240) { decomp::StreamRequest_AbortCellMeshes(ctx); }
DECOMP_FUNC(00291940) { decomp::Stream_OnEvent3(ctx); }
DECOMP_FUNC(00291F40) { decomp::StreamRequest_Start(ctx); }
DECOMP_FUNC(0029AD60) { decomp::Zone_FindValueByHash(ctx); }
DECOMP_FUNC(0029ADB0) { decomp::Zone_FindByNameIn(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: pak zone lookups and the stream load handler.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Pak_HasZoneNamed (0028E0B0): whether a pak (eax) has a zone named ebx: its zone list (+0x368, end +0x36C) searched, each zone's memory context (+0x78, found by id +0x74 when not yet) compared by name (stricmp); al the answer
void Pak_HasZoneNamed(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0028E0B0 push esi
    c.esi = R32(c.eax + 0x368u);  // 0028E0B1 mov esi, [eax+0x368]
    ua = c.esi;
    Push(c, c.edi);  // 0028E0B9 push edi
    if (ua != 0) {  // 0028E0BA jz 0x0028E0C0
        c.edi = R32(c.esi);  // 0028E0BC mov edi, [esi]
        goto loc_0028E0C2;  // 0028E0BE jmp 0x0028E0C2
    }
    c.edi = 0u;  // 0028E0C0 xor edi, edi
loc_0028E0C2:
    c.eax = c.eax + 0x36Cu;  // 0028E0C2 add eax, 0x36C
    if (c.esi == c.eax) goto loc_0028E105;  // 0028E0C9 jz 0x0028E105
    if (c.edi == 0) goto loc_0028E105;  // 0028E0CD jz 0x0028E105
loc_0028E0D0:
    c.eax = R32(c.esi + 0x78u);  // 0028E0D0 mov eax, [esi+0x78]
    if (c.eax == 0) {  // 0028E0D5 jnz 0x0028E0E9
        c.eax = R32(c.esi + 0x74u);  // 0028E0D7 mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 0028E0DA mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0028E0E0 push eax
        CallAt(c, 0x0028E550, 0x0028E0E6);  // 0028E0E1 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 0028E0E6 mov [esi+0x78], eax
    }
    c.ecx = R32(c.esi + 0x78u);  // 0028E0E9 mov ecx, [esi+0x78]
    c.eax = R32(c.ecx + 0x4u);  // 0028E0EC mov eax, [ecx+0x04]
    Push(c, c.ebx);  // 0028E0EF push ebx
    Push(c, c.eax);  // 0028E0F0 push eax
    CallAt(c, 0x001F1443, 0x0028E0F6);  // 0028E0F1 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0028E0F6 add esp, 0x08
    if (c.eax == 0) goto loc_0028E10A;  // 0028E0FB jz 0x0028E10A
    c.esi = c.edi;  // 0028E0FD mov esi, edi
    c.edi = R32(c.edi);  // 0028E0FF mov edi, [edi]
    if (c.edi != 0) goto loc_0028E0D0;  // 0028E103 jnz 0x0028E0D0
loc_0028E105:
    c.edi = Pop(c);  // 0028E105 pop edi
    SetLow8(c.eax, 0u);  // 0028E106 xor al, al
    c.esi = Pop(c);  // 0028E108 pop esi
    return Ret(c);  // 0028E109 ret
loc_0028E10A:
    c.edi = Pop(c);  // 0028E10A pop edi
    SetLow8(c.eax, 0x1u);  // 0028E10B mov al, 0x01
    c.esi = Pop(c);  // 0028E10D pop esi
    return Ret(c);  // 0028E10E ret
}

// Pak_FindLoadedZoneEntry (0028E610): the first loaded zone (Pak_CollectLoadedZoneIds) of the table in the first argument (+0x5C by id) whose map (ZoneMap98_Lookup) has the key ebx; returns the entry, or 0 (ret 8)
void Pak_FindLoadedZoneEntry(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 0028E610 sub esp, 0x84
    Push(c, c.ebp);  // 0028E616 push ebp
    c.ebp = R32(c.esp + 0x8Cu);  // 0028E617 mov ebp, [esp+0x8C]
    Push(c, c.esi);  // 0028E61E push esi
    Push(c, c.edi);  // 0028E61F push edi
    c.esi = c.esp + 0xCu;  // 0028E620 lea esi, [esp+0x0C]
    W32(c.esp + 0xCu, 0x0u);  // 0028E624 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0028CCF0, 0x0028E631);  // 0028E62C call 0x0028CCF0
    c.eax = R32(c.esp + 0xCu);  // 0028E631 mov eax, [esp+0x0C]
    c.esi = 0u;  // 0028E635 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0028E668;  // 0028E639 jle 0x0028E668
    goto loc_0028E640;  // 0028E63B jmp 0x0028E640
loc_0028E640:
    c.eax = R32(c.esp + c.esi * 4 + 0x10u);  // 0028E640 mov eax, [esp+esi*4+0x10]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028E65F;  // 0028E647 jz 0x0028E65F
    c.edi = R32(c.ebp + c.eax * 4 + 0x5Cu);  // 0028E649 mov edi, [ebp+eax*4+0x5C]
    if (c.edi == 0) goto loc_0028E65F;  // 0028E64F jz 0x0028E65F
    c.ecx = R32(c.ebx);  // 0028E651 mov ecx, [ebx]
    c.eax = c.ebx + 0x4u;  // 0028E653 lea eax, [ebx+0x04]
    CallAt(c, 0x00025060, 0x0028E65B);  // 0028E656 call 0x00025060
    if (c.eax != 0) goto loc_0028E676;  // 0028E65D jnz 0x0028E676
loc_0028E65F:
    c.eax = R32(c.esp + 0xCu);  // 0028E65F mov eax, [esp+0x0C]
    c.esi = c.esi + 1u;  // 0028E663 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0028E640;  // 0028E666 jl 0x0028E640
loc_0028E668:
    c.edi = Pop(c);  // 0028E668 pop edi
    c.esi = Pop(c);  // 0028E669 pop esi
    c.eax = 0u;  // 0028E66A xor eax, eax
    c.ebp = Pop(c);  // 0028E66C pop ebp
    c.esp = c.esp + 0x84u;  // 0028E66D add esp, 0x84
    return Ret(c, 0x8);  // 0028E673 ret 0x08
loc_0028E676:
    c.eax = R32(c.eax);  // 0028E676 mov eax, [eax]
    c.edi = Pop(c);  // 0028E678 pop edi
    c.esi = Pop(c);  // 0028E679 pop esi
    c.ebp = Pop(c);  // 0028E67A pop ebp
    c.esp = c.esp + 0x84u;  // 0028E67B add esp, 0x84
    return Ret(c, 0x8);  // 0028E681 ret 0x08
}

// Stream_RunLoadHandler (00292650): runs the load handler of a file (ebx) by its extension (Stream_GetLoadHandler), with the three arguments, inside the memory context of its request (MemContext_Push and Pop) (ret 0xC)
void Stream_RunLoadHandler(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00292650 push esi
    c.esi = R32(0x95F638u);  // 00292651 mov esi, [0x0095F638]
    Push(c, c.edi);  // 00292657 push edi
    c.edi = R32(c.eax + 0x74u);  // 00292658 mov edi, [eax+0x74]
    CallAt(c, 0x0028F6C0, 0x00292660);  // 0029265B call 0x0028F6C0
    ua = uint32_t(R8(c.ebx)); ub = 0x0u;
    c.edi = Pop(c);  // 00292663 pop edi
    c.eax = c.ebx;  // 00292664 mov eax, ebx
    c.esi = Pop(c);  // 00292666 pop esi
    if (ua == ub) goto loc_00292678;  // 00292667 jz 0x00292678
    c.esp = c.esp;  // 00292669 lea esp, [esp]
loc_00292670:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 00292670 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 00292673 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00292670;  // 00292676 jnz 0x00292670
loc_00292678:
    if (uint32_t(R8(c.eax)) == 0x2Eu) goto loc_0029268D;  // 0029267B jz 0x0029268D
    c.ecx = c.ecx;  // 0029267D lea ecx, [ecx]
loc_00292680:
    if (c.eax <= c.ebx) goto loc_0029268D;  // 00292682 jbe 0x0029268D
    SetLow8(c.ecx, uint32_t(R8(c.eax - 0x1u)));  // 00292684 mov cl, byte ptr [eax-0x01]
    c.eax = c.eax - 1u;  // 00292687 dec eax
    if ((c.ecx & 0xFF) != 0x2Eu) goto loc_00292680;  // 0029268B jnz 0x00292680
loc_0029268D:
    c.eax = c.eax + 1u;  // 0029268D inc eax
    CallAt(c, 0x00292420, 0x00292693);  // 0029268E call 0x00292420
    if (c.eax != 0) {  // 00292695 jz 0x002926AC
        c.ecx = R32(c.esp + 0xCu);  // 00292697 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x8u);  // 0029269B mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0029269F push ecx
        c.ecx = R32(c.esp + 0x8u);  // 002926A0 mov ecx, [esp+0x08]
        Push(c, c.edx);  // 002926A4 push edx
        Push(c, c.ecx);  // 002926A5 push ecx
        Push(c, c.ebx);  // 002926A6 push ebx
        CallAt(c, c.eax, 0x002926A9);  // 002926A7 call eax
        c.esp = c.esp + 0x10u;  // 002926A9 add esp, 0x10
    }
    c.edx = R32(0x95F638u);  // 002926AC mov edx, [0x0095F638]
    CallAt(c, 0x0028C690, 0x002926B7);  // 002926B2 call 0x0028C690
    return Ret(c, 0xC);  // 002926B7 ret 0x0C
}
}  // namespace decomp

DECOMP_FUNC(0028E0B0) { decomp::Pak_HasZoneNamed(ctx); }
DECOMP_FUNC(0028E610) { decomp::Pak_FindLoadedZoneEntry(ctx); }
DECOMP_FUNC(00292650) { decomp::Stream_RunLoadHandler(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the scene zone spawn.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Scn_SpawnZone (002EE550): spawns a scene zone: its static models, model instances and entities, then its update groups
void Scn_SpawnZone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002EE550 mov eax, [esp+0x04]
    Push(c, c.ebp);  // 002EE554 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002EE555 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002EE559 push esi
    c.esi = R32(c.eax + c.ebp * 4 + 0x4u);  // 002EE55A mov esi, [eax+ebp*4+0x04]
    c.eax = R32(c.esi + 0x18u);  // 002EE55E mov eax, [esi+0x18]
    Push(c, c.edi);  // 002EE561 push edi
    c.edi = 0u;  // 002EE562 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EE594;  // 002EE566 jbe 0x002EE594
    Push(c, c.ebx);  // 002EE568 push ebx
    c.esp = c.esp;  // 002EE569 lea esp, [esp]
loc_002EE570:
    ua = c.edi; ub = R32(c.esi + 0x18u);
    c.ebx = c.edi;  // 002EE573 mov ebx, edi
    if (ua >= ub) {  // 002EE575 jb 0x002EE579
        c.ebx = 0u;  // 002EE577 xor ebx, ebx
    }
    c.edx = R32(c.esi + 0x1Cu);  // 002EE579 mov edx, [esi+0x1C]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0xECu));  // 002EE57C imul ebx, ebx, 0xEC
    c.ebx = c.ebx + c.edx;  // 002EE582 add ebx, edx
    c.ecx = c.ebp;  // 002EE584 mov ecx, ebp
    CallAt(c, 0x002D9970, 0x002EE58B);  // 002EE586 call 0x002D9970
    c.eax = R32(c.esi + 0x18u);  // 002EE58B mov eax, [esi+0x18]
    c.edi = c.edi + 1u;  // 002EE58E inc edi
    if (c.edi < c.eax) goto loc_002EE570;  // 002EE591 jb 0x002EE570
    c.ebx = Pop(c);  // 002EE593 pop ebx
loc_002EE594:
    c.eax = R32(c.esi + 0x20u);  // 002EE594 mov eax, [esi+0x20]
    c.edi = 0u;  // 002EE597 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EE5C0;  // 002EE59B jbe 0x002EE5C0
    c.ecx = c.ecx;  // 002EE59D lea ecx, [ecx]
loc_002EE5A0:
    ua = c.edi; ub = R32(c.esi + 0x20u);
    c.eax = c.edi;  // 002EE5A3 mov eax, edi
    if (ua >= ub) {  // 002EE5A5 jb 0x002EE5A9
        c.eax = 0u;  // 002EE5A7 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x24u);  // 002EE5A9 mov ecx, [esi+0x24]
    c.eax = c.eax << 4u;  // 002EE5AC shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002EE5AF add eax, ecx
    Push(c, c.eax);  // 002EE5B1 push eax
    Push(c, c.ebp);  // 002EE5B2 push ebp
    CallAt(c, 0x002D90F0, 0x002EE5B8);  // 002EE5B3 call 0x002D90F0
    c.eax = R32(c.esi + 0x20u);  // 002EE5B8 mov eax, [esi+0x20]
    c.edi = c.edi + 1u;  // 002EE5BB inc edi
    if (c.edi < c.eax) goto loc_002EE5A0;  // 002EE5BE jb 0x002EE5A0
loc_002EE5C0:
    c.eax = R32(0x92BDF0u);  // 002EE5C0 mov eax, [0x0092BDF0]
    if (c.eax != 0x2u) {  // 002EE5C8 jz 0x002EE5CF
        if (c.eax != 0x5u) goto loc_002EE5EC;  // 002EE5CD jnz 0x002EE5EC
    }
    c.eax = R32(c.esi + 0x10u);  // 002EE5CF mov eax, [esi+0x10]
    c.edi = 0u;  // 002EE5D2 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EE5EC;  // 002EE5D6 jbe 0x002EE5EC
loc_002EE5D8:
    c.edx = R32(c.esp + 0x10u);  // 002EE5D8 mov edx, [esp+0x10]
    Push(c, c.ebp);  // 002EE5DC push ebp
    c.ecx = c.edi;  // 002EE5DD mov ecx, edi
    CallAt(c, 0x002EDF30, 0x002EE5E4);  // 002EE5DF call 0x002EDF30
    c.eax = R32(c.esi + 0x10u);  // 002EE5E4 mov eax, [esi+0x10]
    c.edi = c.edi + 1u;  // 002EE5E7 inc edi
    if (c.edi < c.eax) goto loc_002EE5D8;  // 002EE5EA jb 0x002EE5D8
loc_002EE5EC:
    c.ecx = R32(c.esp + 0x10u);  // 002EE5EC mov ecx, [esp+0x10]
    c.edx = c.esi;  // 002EE5F0 mov edx, esi
    CallAt(c, 0x002B8D40, 0x002EE5F7);  // 002EE5F2 call 0x002B8D40
    c.edi = Pop(c);  // 002EE5F7 pop edi
    c.esi = Pop(c);  // 002EE5F8 pop esi
    c.ebp = Pop(c);  // 002EE5F9 pop ebp
    return Ret(c, 0x8);  // 002EE5FA ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(002EE550) { decomp::Scn_SpawnZone(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StreamRequest_Destroy (00291380): a stream request eax freed: by its state (+0xdc) unloaded now (0, Stream_UnloadZoneNow) or a debug break (1, 2); its buffer (+0x84) freed (Z_Free) unless it is the shared one (0x95f608); each of its +0x8c blocks (+0x90) freed to the small heap (0x95f628)
void StreamRequest_Destroy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00291380 push esi
    Push(c, c.edi);  // 00291381 push edi
    c.edi = c.eax;  // 00291382 mov edi, eax
    c.eax = R32(c.edi + 0xDCu);  // 00291384 mov eax, [edi+0xDC]
    c.esi = 0u;  // 0029138A xor esi, esi
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 0029138C sub eax, esi
    if (ua != ub) {  // 0029138E jz 0x0029139D
        c.eax = c.eax - 1u;  // 00291390 dec eax
        if (c.eax != 0) {  // 00291391 jz 0x00291396
            c.eax = c.eax - 1u;  // 00291393 dec eax
            if (c.eax != 0) goto loc_002913A4;  // 00291394 jnz 0x002913A4
        }
        CallAt(c, 0x00042460, 0x0029139B);  // 00291396 call 0x00042460
        goto loc_002913A4;  // 0029139B jmp 0x002913A4
    }
    c.eax = c.edi;  // 0029139D mov eax, edi
    CallAt(c, 0x00291330, 0x002913A4);  // 0029139F call 0x00291330
loc_002913A4:
    c.eax = R32(c.edi + 0x84u);  // 002913A4 mov eax, [edi+0x84]
    if (c.eax != R32(0x95F608u)) {  // 002913B0 jz 0x002913C4
        Push(c, c.eax);  // 002913B2 push eax
        CallAt(c, 0x000428D0, 0x002913B8);  // 002913B3 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002913B8 add esp, 0x04
        W32(c.edi + 0x84u, c.esi);  // 002913BB mov [edi+0x84], esi
        W32(c.edi + 0x7Cu, c.esi);  // 002913C1 mov [edi+0x7C], esi
    }
    c.eax = R32(c.edi + 0x8Cu);  // 002913C4 mov eax, [edi+0x8C]
    c.esi = c.edi + 0x90u;  // 002913CA lea esi, [edi+0x90]
    c.edi = c.edi + c.eax * 4 + 0x90u;  // 002913D0 lea edi, [edi+eax*4+0x90]
    if (c.esi == c.edi) goto loc_002913F5;  // 002913D9 jz 0x002913F5
    goto loc_002913E0;  // 002913DB jmp 0x002913E0
loc_002913E0:
    c.ecx = R32(c.esi);  // 002913E0 mov ecx, [esi]
    Push(c, c.ecx);  // 002913E2 push ecx
    c.ecx = R32(0x95F628u);  // 002913E3 mov ecx, [0x0095F628]
    CallAt(c, 0x00044910, 0x002913EE);  // 002913E9 call 0x00044910
    c.esi = c.esi + 0x4u;  // 002913EE add esi, 0x04
    if (c.esi != c.edi) goto loc_002913E0;  // 002913F3 jnz 0x002913E0
loc_002913F5:
    c.edi = Pop(c);  // 002913F5 pop edi
    c.esi = Pop(c);  // 002913F6 pop esi
    return Ret(c);  // 002913F7 ret
}

// Stream_WaitForLoad (00292CB0): the zone ebx of the streamer eax unloaded (Stream_BeginZoneUnload) and Stream_Update run while its state (+0x10) is 1; when the zone's slot (+0x38) is then empty and a request of the list +0x368 still names it (+0x74), a debug break
void Stream_WaitForLoad(X86Context& c) {
    Push(c, c.edi);  // 00292CB0 push edi
    c.edi = c.eax;  // 00292CB1 mov edi, eax
    c.eax = c.ebx;  // 00292CB3 mov eax, ebx
    CallAt(c, 0x00291280, 0x00292CBA);  // 00292CB5 call 0x00291280
    c.ebx = c.ebx;  // 00292CBA lea ebx, [ebx]
loc_00292CC0:
    c.eax = c.edi;  // 00292CC0 mov eax, edi
    CallAt(c, 0x00292C20, 0x00292CC7);  // 00292CC2 call 0x00292C20
    if (R32(c.edi + 0x10u) == 0x1u) goto loc_00292CC0;  // 00292CCB jz 0x00292CC0
    c.eax = R32(c.edi + c.ebx * 4 + 0x38u);  // 00292CCD mov eax, [edi+ebx*4+0x38]
    if (c.eax != 0) goto loc_00292D04;  // 00292CD3 jnz 0x00292D04
    c.ecx = R32(c.edi + 0x368u);  // 00292CD5 mov ecx, [edi+0x368]
    if (c.ecx != 0) {  // 00292CDD jz 0x00292CE3
        c.eax = R32(c.ecx);  // 00292CDF mov eax, [ecx]
        goto loc_00292CE5;  // 00292CE1 jmp 0x00292CE5
    }
    c.eax = 0u;  // 00292CE3 xor eax, eax
loc_00292CE5:
    c.edi = c.edi + 0x36Cu;  // 00292CE5 add edi, 0x36C
    if (c.ecx == c.edi) goto loc_00292D04;  // 00292CED jz 0x00292D04
    if (c.eax == 0) goto loc_00292D04;  // 00292CF1 jz 0x00292D04
loc_00292CF3:
    if (R32(c.ecx + 0x74u) == c.ebx) goto loc_00292D06;  // 00292CF6 jz 0x00292D06
    if (c.eax == 0) goto loc_00292D04;  // 00292CFA jz 0x00292D04
    c.ecx = c.eax;  // 00292CFC mov ecx, eax
    c.eax = R32(c.eax);  // 00292CFE mov eax, [eax]
    if (c.eax != 0) goto loc_00292CF3;  // 00292D02 jnz 0x00292CF3
loc_00292D04:
    c.edi = Pop(c);  // 00292D04 pop edi
    return Ret(c);  // 00292D05 ret
loc_00292D06:
    c.edi = Pop(c);  // 00292D06 pop edi
    return Jump(c, 0x00042460);  // 00292D07 jmp 0x00042460
}

// Stream_LoadSync (00292D10): a stream load made synchronous: the request (eax the streamer, five arguments, ret 0x18) queued (Stream_QueueLoad) and, unless it failed (-1), Stream_Update run until the streamer's done flag (+0x10) is set; returns the request
void Stream_LoadSync(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 00292D10 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 00292D14 mov edx, [esp+0x10]
    Push(c, c.esi);  // 00292D18 push esi
    Push(c, c.edi);  // 00292D19 push edi
    c.edi = c.eax;  // 00292D1A mov edi, eax
    c.esp = c.esp - 0x10u;  // 00292D1C sub esp, 0x10
    c.eax = c.esp;  // 00292D1F mov eax, esp
    W32(c.eax, c.ecx);  // 00292D21 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00292D23 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00292D27 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x30u);  // 00292D2A mov edx, [esp+0x30]
    W32(c.eax + 0x8u, c.ecx);  // 00292D2E mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 00292D31 mov [eax+0x0C], edx
    c.eax = R32(c.esp + 0x1Cu);  // 00292D34 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00292D38 push eax
    c.eax = R32(c.esp + 0x24u);  // 00292D39 mov eax, [esp+0x24]
    CallAt(c, 0x002920C0, 0x00292D42);  // 00292D3D call 0x002920C0
    c.esi = c.eax;  // 00292D42 mov esi, eax
    if (c.esi == 0xFFFFFFFFu) goto loc_00292D5E;  // 00292D47 jz 0x00292D5E
    c.esp = c.esp;  // 00292D49 lea esp, [esp]
loc_00292D50:
    c.eax = c.edi;  // 00292D50 mov eax, edi
    CallAt(c, 0x00292C20, 0x00292D57);  // 00292D52 call 0x00292C20
    c.eax = R32(c.edi + 0x10u);  // 00292D57 mov eax, [edi+0x10]
    if (c.eax == 0) goto loc_00292D50;  // 00292D5C jz 0x00292D50
loc_00292D5E:
    c.edi = Pop(c);  // 00292D5E pop edi
    c.eax = c.esi;  // 00292D5F mov eax, esi
    c.esi = Pop(c);  // 00292D61 pop esi
    return Ret(c, 0x18);  // 00292D62 ret 0x18
}

// Stream_StartRequest (00292D70): a stream request (the argument, ret 4) for the streamer ecx started unless its zone (+0x28) is already loaded and idle: its progress (+0x34) cleared, the request counter 0x8d9d38 raised, every unloaded child zone (Zone_FindUnloadedChild) started first (recursively), then the load queued (Stream_QueueLoad, the 16 bytes at +0xc) into +0x28 and Stream_Update run until the streamer is done (+0x10); returns +0x28
void Stream_StartRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00292D70 push ebx
    Push(c, c.esi);  // 00292D71 push esi
    c.esi = R32(c.esp + 0xCu);  // 00292D72 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x28u);  // 00292D76 mov eax, [esi+0x28]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 00292D7C push edi
    c.edi = c.ecx;  // 00292D7D mov edi, ecx
    if (ua == ub) goto loc_00292D98;  // 00292D7F jz 0x00292D98
    c.ecx = R32(c.edi + c.eax * 4 + 0x38u);  // 00292D81 mov ecx, [edi+eax*4+0x38]
    if (c.ecx == 0) goto loc_00292D98;  // 00292D87 jz 0x00292D98
    c.ebx = R32(c.ecx + 0xDCu);  // 00292D89 mov ebx, [ecx+0xDC]
    SetLow8(c.ecx, (c.ebx == 0) ? 1u : 0u);  // 00292D91 setz cl
    if ((c.ecx & 0xFF) != 0) goto loc_00292E11;  // 00292D96 jnz 0x00292E11
loc_00292D98:
    c.ebx = R32(0x8D9D38u);  // 00292D98 mov ebx, [0x008D9D38]
    c.xmm[0] = X86Xmm{};  // 00292D9E xorps xmm0, xmm0
    c.ebx = c.ebx + 1u;  // 00292DA1 inc ebx
    Push(c, c.edi);  // 00292DA2 push edi
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00292DA3 movss [esi+0x34], xmm0
    W32(0x8D9D38u, c.ebx);  // 00292DA8 mov [0x008D9D38], ebx
    CallAt(c, 0x0028C820, 0x00292DB3);  // 00292DAE call 0x0028C820
    if (c.eax == 0) goto loc_00292DC9;  // 00292DB5 jz 0x00292DC9
loc_00292DB7:
    Push(c, c.eax);  // 00292DB7 push eax
    c.ecx = c.edi;  // 00292DB8 mov ecx, edi
    CallAt(c, 0x00292D70, 0x00292DBF);  // 00292DBA call 0x00292D70
    Push(c, c.edi);  // 00292DBF push edi
    CallAt(c, 0x0028C820, 0x00292DC5);  // 00292DC0 call 0x0028C820
    if (c.eax != 0) goto loc_00292DB7;  // 00292DC7 jnz 0x00292DB7
loc_00292DC9:
    W32(c.edi + 0x354u, c.esi);  // 00292DC9 mov [edi+0x354], esi
    c.eax = R32(c.esi + 0x8u);  // 00292DCF mov eax, [esi+0x08]
    c.esp = c.esp - 0x10u;  // 00292DD2 sub esp, 0x10
    c.ecx = c.esi + 0xCu;  // 00292DD5 lea ecx, [esi+0x0C]
    c.ebx = R32(c.ecx);  // 00292DD8 mov ebx, [ecx]
    c.edx = c.esp;  // 00292DDA mov edx, esp
    W32(c.edx, c.ebx);  // 00292DDC mov [edx], ebx
    c.ebx = R32(c.ecx + 0x4u);  // 00292DDE mov ebx, [ecx+0x04]
    W32(c.edx + 0x4u, c.ebx);  // 00292DE1 mov [edx+0x04], ebx
    c.ebx = R32(c.ecx + 0x8u);  // 00292DE4 mov ebx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00292DE7 mov ecx, [ecx+0x0C]
    W32(c.edx + 0x8u, c.ebx);  // 00292DEA mov [edx+0x08], ebx
    W32(c.edx + 0xCu, c.ecx);  // 00292DED mov [edx+0x0C], ecx
    c.edx = R32(c.esi);  // 00292DF0 mov edx, [esi]
    Push(c, c.edx);  // 00292DF2 push edx
    CallAt(c, 0x002920C0, 0x00292DF8);  // 00292DF3 call 0x002920C0
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x28u, c.eax);  // 00292DFB mov [esi+0x28], eax
    if (ua == ub) goto loc_00292E0E;  // 00292DFE jz 0x00292E0E
loc_00292E00:
    c.eax = c.edi;  // 00292E00 mov eax, edi
    CallAt(c, 0x00292C20, 0x00292E07);  // 00292E02 call 0x00292C20
    c.eax = R32(c.edi + 0x10u);  // 00292E07 mov eax, [edi+0x10]
    if (c.eax == 0) goto loc_00292E00;  // 00292E0C jz 0x00292E00
loc_00292E0E:
    c.eax = R32(c.esi + 0x28u);  // 00292E0E mov eax, [esi+0x28]
loc_00292E11:
    c.edi = Pop(c);  // 00292E11 pop edi
    c.esi = Pop(c);  // 00292E12 pop esi
    c.ebx = Pop(c);  // 00292E13 pop ebx
    return Ret(c, 0x4);  // 00292E14 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00291380) { decomp::StreamRequest_Destroy(ctx); }
DECOMP_FUNC(00292CB0) { decomp::Stream_WaitForLoad(ctx); }
DECOMP_FUNC(00292D10) { decomp::Stream_LoadSync(ctx); }
DECOMP_FUNC(00292D70) { decomp::Stream_StartRequest(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf_a3r9(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r9(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// Stream_FreeZoneMemory (0028F1A0): frees a stream zone's memory
void Stream_FreeZoneMemory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F638u);  // 0028F1A0 mov ecx, [0x0095F638]
    c.esp = c.esp - 0x8u;  // 0028F1A6 sub esp, 0x08
    Push(c, c.ebx);  // 0028F1A9 push ebx
    Push(c, c.esi);  // 0028F1AA push esi
    c.esi = R32(c.esp + 0x14u);  // 0028F1AB mov esi, [esp+0x14]
    c.eax = R32(c.esi + 0x48u);  // 0028F1AF mov eax, [esi+0x48]
    c.ebx = 0u;  // 0028F1B2 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 0028F1B6 push edi
    if (ua == ub) {  // 0028F1B7 jnz 0x0028F1BC
        W32(c.ecx + 0x18u, c.ebx);  // 0028F1B9 mov [ecx+0x18], ebx
    }
    c.eax = R32(c.esi + 0x78u);  // 0028F1BC mov eax, [esi+0x78]
    if (c.eax == c.ebx) goto loc_0028F1FE;  // 0028F1C1 jz 0x0028F1FE
    c.edi = R32(c.eax + 0x44u);  // 0028F1C3 mov edi, [eax+0x44]
    if (c.edi == c.ebx) goto loc_0028F1FE;  // 0028F1C8 jz 0x0028F1FE
    c.eax = R32(c.esi + 0x74u);  // 0028F1CA mov eax, [esi+0x74]
    if (c.eax == 0xFFFFFFFFu) goto loc_0028F1EF;  // 0028F1D0 jz 0x0028F1EF
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0028F1E1;  // 0028F1D4 jl 0x0028F1E1
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028F1E1;  // 0028F1D9 jnl 0x0028F1E1
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028F1DB mov eax, [ecx+eax*4+0x38]
    goto loc_0028F1E3;  // 0028F1DF jmp 0x0028F1E3
loc_0028F1E1:
    c.eax = 0u;  // 0028F1E1 xor eax, eax
loc_0028F1E3:
    Push(c, c.edi);  // 0028F1E3 push edi
    c.ecx = c.eax;  // 0028F1E4 mov ecx, eax
    CallAt(c, 0x0028BFC0, 0x0028F1EB);  // 0028F1E6 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_0028F1F8;  // 0028F1ED jnz 0x0028F1F8
loc_0028F1EF:
    Push(c, c.edi);  // 0028F1EF push edi
    CallAt(c, 0x000428D0, 0x0028F1F5);  // 0028F1F0 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0028F1F5 add esp, 0x04
loc_0028F1F8:
    c.eax = R32(c.esi + 0x78u);  // 0028F1F8 mov eax, [esi+0x78]
    W32(c.eax + 0x44u, c.ebx);  // 0028F1FB mov [eax+0x44], ebx
loc_0028F1FE:
    Push(c, c.esi);  // 0028F1FE push esi
    CallAt(c, 0x0028C050, 0x0028F204);  // 0028F1FF call 0x0028C050
    c.edx = c.esi + 0x54u;  // 0028F204 lea edx, [esi+0x54]
    c.eax = 0u;  // 0028F207 xor eax, eax
    c.esp = c.esp;  // 0028F209 lea esp, [esp]
loc_0028F210:
    if (R32(c.edx + c.eax * 4) != c.ebx) goto loc_0028F2C8;  // 0028F213 jnz 0x0028F2C8
    c.eax = c.eax + 1u;  // 0028F219 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028F210;  // 0028F21D jl 0x0028F210
    c.eax = 0u;  // 0028F21F xor eax, eax
    c.ecx = c.edx + 0x8u;  // 0028F221 lea ecx, [edx+0x08]
loc_0028F224:
    if (R32(c.ecx) != c.ebx) goto loc_0028F2C8;  // 0028F226 jnz 0x0028F2C8
    c.eax = c.eax + 1u;  // 0028F22C inc eax
    c.ecx = c.ecx + 0x4u;  // 0028F22D add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028F224;  // 0028F233 jl 0x0028F224
    c.edx = R32(c.esi + 0x7Cu);  // 0028F235 mov edx, [esi+0x7C]
    ua = R32(c.edx + 0xCu); ub = c.ebx;
    W32(c.esp + 0x10u, c.ebx);  // 0028F23B mov [esp+0x10], ebx
    if (ua <= ub) goto loc_0028F2B5;  // 0028F23F jbe 0x0028F2B5
    W32(c.esp + 0xCu, c.ebx);  // 0028F241 mov [esp+0x0C], ebx
    Push(c, c.ebp);  // 0028F245 push ebp
loc_0028F246:
    c.eax = R32(c.esi + 0x7Cu);  // 0028F246 mov eax, [esi+0x7C]
    c.edi = R32(c.eax + 0x8u);  // 0028F249 mov edi, [eax+0x08]
    c.edi = c.edi + R32(c.esp + 0x10u);  // 0028F24C add edi, [esp+0x10]
    if (uint32_t(R16(c.edi + 0xCu)) <= (c.ebx & 0xFFFF)) goto loc_0028F296;  // 0028F254 jbe 0x0028F296
    c.ebp = 0u;  // 0028F256 xor ebp, ebp
    goto loc_0028F260;  // 0028F258 jmp 0x0028F260
loc_0028F260:
    c.esi = R32(c.edi + 0x10u);  // 0028F260 mov esi, [edi+0x10]
    SetLow8(c.eax, uint32_t(R8(c.esi + c.ebp * 1 + 0xCu)));  // 0028F263 mov al, byte ptr [esi+ebp*1+0x0C]
    c.esi = c.esi + c.ebp;  // 0028F267 add esi, ebp
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 0028F26B jz 0x0028F284
        c.eax = R32(c.esi + 0x14u);  // 0028F26D mov eax, [esi+0x14]
        if (c.eax != 0) {  // 0028F272 jz 0x0028F27D
            Push(c, c.eax);  // 0028F274 push eax
            CallAt(c, 0x000428D0, 0x0028F27A);  // 0028F275 call 0x000428D0
            c.esp = c.esp + 0x4u;  // 0028F27A add esp, 0x04
        }
        W32(c.esi + 0x14u, 0x0u);  // 0028F27D mov dword ptr [esi+0x14], 0x00
    }
    c.ecx = uint32_t(R16(c.edi + 0xCu));  // 0028F284 movzx ecx, word ptr [edi+0x0C]
    c.ebx = c.ebx + 1u;  // 0028F288 inc ebx
    c.ebp = c.ebp + 0x1Cu;  // 0028F289 add ebp, 0x1C
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_0028F260;  // 0028F28E jl 0x0028F260
    c.esi = R32(c.esp + 0x1Cu);  // 0028F290 mov esi, [esp+0x1C]
    c.ebx = 0u;  // 0028F294 xor ebx, ebx
loc_0028F296:
    c.edx = R32(c.esp + 0x10u);  // 0028F296 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0028F29A mov eax, [esp+0x14]
    c.edx = c.edx + 0x18u;  // 0028F29E add edx, 0x18
    W32(c.esp + 0x10u, c.edx);  // 0028F2A1 mov [esp+0x10], edx
    c.edx = R32(c.esi + 0x7Cu);  // 0028F2A5 mov edx, [esi+0x7C]
    c.ecx = R32(c.edx + 0xCu);  // 0028F2A8 mov ecx, [edx+0x0C]
    c.eax = c.eax + 1u;  // 0028F2AB inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0028F2AE mov [esp+0x14], eax
    if (ua < ub) goto loc_0028F246;  // 0028F2B2 jb 0x0028F246
    c.ebp = Pop(c);  // 0028F2B4 pop ebp
loc_0028F2B5:
    c.edi = Pop(c);  // 0028F2B5 pop edi
    W32(c.esi + 0xDCu, 0x3u);  // 0028F2B6 mov dword ptr [esi+0xDC], 0x03
    c.esi = Pop(c);  // 0028F2C0 pop esi
    c.ebx = Pop(c);  // 0028F2C1 pop ebx
    c.esp = c.esp + 0x8u;  // 0028F2C2 add esp, 0x08
    return Ret(c, 0x4);  // 0028F2C5 ret 0x04
loc_0028F2C8:
    c.ecx = R32(0x95F62Cu);  // 0028F2C8 mov ecx, [0x0095F62C]
    Push(c, 0xFFFFFFFFu);  // 0028F2CE push 0xFFFFFFFF
    Push(c, c.ecx);  // 0028F2D0 push ecx
    CallAt(c, 0x0028D4C0, 0x0028F2D6);  // 0028F2D1 call 0x0028D4C0
    c.edi = Pop(c);  // 0028F2D6 pop edi
    W32(c.esi + 0xDCu, 0x3u);  // 0028F2D7 mov dword ptr [esi+0xDC], 0x03
    c.esi = Pop(c);  // 0028F2E1 pop esi
    c.ebx = Pop(c);  // 0028F2E2 pop ebx
    c.esp = c.esp + 0x8u;  // 0028F2E3 add esp, 0x08
    return Ret(c, 0x4);  // 0028F2E6 ret 0x04
}

// StreamRequest_Cancel (0028F2F0): cancels a pending stream request
void StreamRequest_Cancel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028F2F0 push ebx
    Push(c, c.ebp);  // 0028F2F1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028F2F2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0028F2F6 push esi
    Push(c, c.edi);  // 0028F2F7 push edi
    CallAt(c, 0x000CA690, 0x0028F2FD);  // 0028F2F8 call 0x000CA690
    c.eax = R32(c.ebp + 0x50u);  // 0028F2FD mov eax, [ebp+0x50]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0028F300 or esi, 0xFFFFFFFF
    if (c.eax != c.esi) {  // 0028F305 jz 0x0028F316
        Push(c, c.eax);  // 0028F307 push eax
        CallAt(c, 0x000CAC20, 0x0028F30D);  // 0028F308 call 0x000CAC20
        c.esp = c.esp + 0x4u;  // 0028F30D add esp, 0x04
        W32(c.ebp + 0x88u, c.esi);  // 0028F310 mov [ebp+0x88], esi
    }
    c.ecx = R32(c.ebp + 0x7Cu);  // 0028F316 mov ecx, [ebp+0x7C]
    c.ebx = 0u;  // 0028F319 xor ebx, ebx
    if (c.ecx == c.ebx) goto loc_0028F37C;  // 0028F31D jz 0x0028F37C
    c.eax = R32(c.ebp + 0x80u);  // 0028F31F mov eax, [ebp+0x80]
    c.ecx = R32(c.ecx + 0x8u);  // 0028F325 mov ecx, [ecx+0x08]
    c.eax = c.eax + c.eax * 2;  // 0028F328 lea eax, [eax+eax*2]
    c.edx = 0u;  // 0028F32B xor edx, edx
    if (uint32_t(R16(c.ecx + c.eax * 8 + 0xCu)) <= (c.ebx & 0xFFFF)) goto loc_0028F37C;  // 0028F332 jbe 0x0028F37C
    c.ecx = 0u;  // 0028F334 xor ecx, ecx
    goto loc_0028F340;  // 0028F336 jmp 0x0028F340
loc_0028F340:
    c.eax = R32(c.ebp + 0x80u);  // 0028F340 mov eax, [ebp+0x80]
    c.edi = R32(c.ebp + 0x7Cu);  // 0028F346 mov edi, [ebp+0x7C]
    c.edi = R32(c.edi + 0x8u);  // 0028F349 mov edi, [edi+0x08]
    c.eax = c.eax + c.eax * 2;  // 0028F34C lea eax, [eax+eax*2]
    c.eax = R32(c.edi + c.eax * 8 + 0x10u);  // 0028F34F mov eax, [edi+eax*8+0x10]
    c.edi = R32(c.eax + c.ecx * 1 + 0x10u);  // 0028F353 mov edi, [eax+ecx*1+0x10]
    c.eax = c.eax + c.ecx;  // 0028F357 add eax, ecx
    if (c.edi != c.esi) {  // 0028F35B jz 0x0028F360
        W32(c.eax + 0x10u, c.esi);  // 0028F35D mov [eax+0x10], esi
    }
    c.eax = R32(c.ebp + 0x80u);  // 0028F360 mov eax, [ebp+0x80]
    c.edi = R32(c.ebp + 0x7Cu);  // 0028F366 mov edi, [ebp+0x7C]
    c.edi = R32(c.edi + 0x8u);  // 0028F369 mov edi, [edi+0x08]
    c.eax = c.eax + c.eax * 2;  // 0028F36C lea eax, [eax+eax*2]
    c.eax = uint32_t(R16(c.edi + c.eax * 8 + 0xCu));  // 0028F36F movzx eax, word ptr [edi+eax*8+0x0C]
    c.edx = c.edx + 1u;  // 0028F374 inc edx
    c.ecx = c.ecx + 0x1Cu;  // 0028F375 add ecx, 0x1C
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0028F340;  // 0028F37A jl 0x0028F340
loc_0028F37C:
    c.edx = c.ebp + 0x64u;  // 0028F37C lea edx, [ebp+0x64]
    c.eax = 0u;  // 0028F37F xor eax, eax
loc_0028F381:
    if (R32(c.edx + c.eax * 4) != c.ebx) goto loc_0028F3A0;  // 0028F384 jnz 0x0028F3A0
    c.eax = c.eax + 1u;  // 0028F386 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028F381;  // 0028F38A jl 0x0028F381
    c.eax = 0u;  // 0028F38C xor eax, eax
    c.ecx = c.edx + 0x8u;  // 0028F38E lea ecx, [edx+0x08]
loc_0028F391:
    if (R32(c.ecx) != c.ebx) goto loc_0028F3A0;  // 0028F393 jnz 0x0028F3A0
    c.eax = c.eax + 1u;  // 0028F395 inc eax
    c.ecx = c.ecx + 0x4u;  // 0028F396 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028F391;  // 0028F39C jl 0x0028F391
    goto loc_0028F3AD;  // 0028F39E jmp 0x0028F3AD
loc_0028F3A0:
    c.ecx = R32(0x95F62Cu);  // 0028F3A0 mov ecx, [0x0095F62C]
    Push(c, c.esi);  // 0028F3A6 push esi
    Push(c, c.ecx);  // 0028F3A7 push ecx
    CallAt(c, 0x0028D4C0, 0x0028F3AD);  // 0028F3A8 call 0x0028D4C0
loc_0028F3AD:
    c.eax = R32(c.ebp + 0x80u);  // 0028F3AD mov eax, [ebp+0x80]
    c.edx = c.eax + c.eax * 2;  // 0028F3B3 lea edx, [eax+eax*2]
    c.eax = R32(c.ebp + 0x7Cu);  // 0028F3B6 mov eax, [ebp+0x7C]
    c.ecx = R32(c.eax + 0x8u);  // 0028F3B9 mov ecx, [eax+0x08]
    ua = uint32_t(R16(c.ecx + c.edx * 8 + 0xCu)); ub = (c.ebx & 0xFFFF);
    c.edi = c.ecx + c.edx * 8;  // 0028F3C1 lea edi, [ecx+edx*8]
    W32(c.esp + 0x14u, c.ebx);  // 0028F3C4 mov [esp+0x14], ebx
    if (ua <= ub) goto loc_0028F409;  // 0028F3C8 jbe 0x0028F409
    c.ebx = c.ebx;  // 0028F3CA lea ebx, [ebx]
loc_0028F3D0:
    c.esi = R32(c.edi + 0x10u);  // 0028F3D0 mov esi, [edi+0x10]
    SetLow8(c.eax, uint32_t(R8(c.esi + c.ebx * 1 + 0xCu)));  // 0028F3D3 mov al, byte ptr [esi+ebx*1+0x0C]
    c.esi = c.esi + c.ebx;  // 0028F3D7 add esi, ebx
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 0028F3DB jz 0x0028F3F5
        c.eax = R32(c.esi + 0x14u);  // 0028F3DD mov eax, [esi+0x14]
        if (c.eax != 0) {  // 0028F3E2 jz 0x0028F3ED
            Push(c, c.eax);  // 0028F3E4 push eax
            CallAt(c, 0x000428D0, 0x0028F3EA);  // 0028F3E5 call 0x000428D0
            c.esp = c.esp + 0x4u;  // 0028F3EA add esp, 0x04
        }
        c.eax = 0u;  // 0028F3ED xor eax, eax
        W32(c.esi + 0x14u, c.eax);  // 0028F3EF mov [esi+0x14], eax
        W32(c.esi + 0x18u, c.eax);  // 0028F3F2 mov [esi+0x18], eax
    }
    c.eax = R32(c.esp + 0x14u);  // 0028F3F5 mov eax, [esp+0x14]
    c.edx = uint32_t(R16(c.edi + 0xCu));  // 0028F3F9 movzx edx, word ptr [edi+0x0C]
    c.eax = c.eax + 1u;  // 0028F3FD inc eax
    c.ebx = c.ebx + 0x1Cu;  // 0028F3FE add ebx, 0x1C
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 0028F403 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0028F3D0;  // 0028F407 jl 0x0028F3D0
loc_0028F409:
    c.eax = R32(c.ebp + 0x7Cu);  // 0028F409 mov eax, [ebp+0x7C]
    c.eax = R32(c.eax + 0x10u);  // 0028F40C mov eax, [eax+0x10]
    Push(c, c.eax);  // 0028F40F push eax
    CallAt(c, 0x00042C30, 0x0028F415);  // 0028F410 call 0x00042C30
    c.esi = R32(c.ebp + 0x7Cu);  // 0028F415 mov esi, [ebp+0x7C]
    c.esp = c.esp + 0x4u;  // 0028F418 add esp, 0x04
    c.ebx = c.eax;  // 0028F41B mov ebx, eax
    CallAt(c, 0x00024B90, 0x0028F422);  // 0028F41D call 0x00024B90
    c.esi = R32(c.ebp + 0x7Cu);  // 0028F422 mov esi, [ebp+0x7C]
    c.ecx = R32(c.esi + 0x10u);  // 0028F425 mov ecx, [esi+0x10]
    c.edx = c.ecx;  // 0028F428 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0028F42A shr ecx, 0x02
    c.edi = c.ebx;  // 0028F42D mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 0028F42F rep movsd
    c.ecx = c.edx;  // 0028F431 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0028F433 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0028F436 rep movsb
    Push(c, 0x1u);  // 0028F438 push 0x01
    c.edx = c.ebx;  // 0028F43A mov edx, ebx
    W32(c.ebp + 0x84u, c.ebx);  // 0028F43C mov [ebp+0x84], ebx
    W32(c.ebp + 0x7Cu, c.ebx);  // 0028F442 mov [ebp+0x7C], ebx
    CallAt(c, 0x00024C10, 0x0028F44A);  // 0028F445 call 0x00024C10
    W8(0x95F610u, uint8_t(0x0u));  // 0028F44A mov byte ptr [0x0095F610], 0x00
    CallAt(c, 0x000CA690, 0x0028F456);  // 0028F451 call 0x000CA690
    c.eax = R32(c.ebp + 0x50u);  // 0028F456 mov eax, [ebp+0x50]
    Push(c, c.eax);  // 0028F459 push eax
    CallAt(c, 0x000CAC90, 0x0028F45F);  // 0028F45A call 0x000CAC90
    c.esp = c.esp + 0x4u;  // 0028F45F add esp, 0x04
    c.edi = Pop(c);  // 0028F462 pop edi
    c.esi = Pop(c);  // 0028F463 pop esi
    W32(c.ebp + 0x50u, 0xFFFFFFFFu);  // 0028F464 mov dword ptr [ebp+0x50], 0xFFFFFFFF
    W32(c.ebp + 0xDCu, 0x0u);  // 0028F46B mov dword ptr [ebp+0xDC], 0x00
    c.ebp = Pop(c);  // 0028F475 pop ebp
    c.ebx = Pop(c);  // 0028F476 pop ebx
    return Ret(c, 0x4);  // 0028F477 ret 0x04
}

// Stream_InitBanks (002909D0): sets up the stream banks from num_banks
void Stream_InitBanks(X86Context& c) {
    c.esp = c.esp - 0x94u;  // 002909D0 sub esp, 0x94
    Push(c, c.ebx);  // 002909D6 push ebx
    c.ebx = 0u;  // 002909D7 xor ebx, ebx
    Push(c, c.ebp);  // 002909D9 push ebp
    W32(c.esi + 0x4u, c.ebx);  // 002909DA mov [esi+0x04], ebx
    W32(c.esi, c.ebx);  // 002909DD mov [esi], ebx
    Push(c, c.edi);  // 002909DF push edi
    W32(c.esi + 0xCu, c.ebx);  // 002909E0 mov [esi+0x0C], ebx
    W32(c.esi + 0x8u, c.ebx);  // 002909E3 mov [esi+0x08], ebx
    c.edi = 0x21u;  // 002909E6 mov edi, 0x21
    W32(c.esi + 0x10u, c.ebx);  // 002909EB mov [esi+0x10], ebx
    W32(c.esi + 0x14u, c.ebx);  // 002909EE mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 002909F1 mov [esi+0x18], ebx
    Push(c, c.edi);  // 002909F4 push edi
    c.eax = c.esp + 0x14u;  // 002909F5 lea eax, [esp+0x14]
    W32(c.esi + 0x20u, c.ebx);  // 002909F9 mov [esi+0x20], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 002909FC mov [esi+0x1C], ebx
    Push(c, 0x8325B8u);  // 002909FF push 0x8325B8
    Push(c, c.eax);  // 00290A04 push eax
    W32(c.esi + 0x28u, c.ebx);  // 00290A05 mov [esi+0x28], ebx
    W32(c.esi + 0x24u, c.ebx);  // 00290A08 mov [esi+0x24], ebx
    CallAt(c, 0x001EE901, 0x00290A10);  // 00290A0B call 0x001EE901
    Push(c, 0x10u);  // 00290A10 push 0x10
    c.ecx = c.esp + 0x20u;  // 00290A12 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00290A16 push ecx
    Push(c, 0x838440u);  // 00290A17 push 0x838440
    CallAt(c, 0x0029C2D0, 0x00290A21);  // 00290A1C call 0x0029C2D0
    c.esp = c.esp + 0x18u;  // 00290A21 add esp, 0x18
    if (c.eax == c.ebx) goto loc_00290A31;  // 00290A26 jz 0x00290A31
    c.eax = R32(c.eax + 0x20u);  // 00290A28 mov eax, [eax+0x20]
    if (c.eax == c.ebx) goto loc_00290A31;  // 00290A2D jz 0x00290A31
    c.edi = c.eax;  // 00290A2F mov edi, eax
loc_00290A31:
    Push(c, c.ebx);  // 00290A31 push ebx
    Push(c, 0x82E098u);  // 00290A32 push 0x82E098
    Push(c, 0x833A4Cu);  // 00290A37 push 0x833A4C
    CallAt(c, 0x0029C2D0, 0x00290A41);  // 00290A3C call 0x0029C2D0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00290A41 movss xmm0, dword ptr [eax+0x1C]
    c.esp = c.esp + 0xCu;  // 00290A46 add esp, 0x0C
    SetHigh8(c.eax, LahfOf_a3r9(c.xmm[0].f[0], F(0x83EAFCu)));  // 00290A50 lahf
    if (EvenParity_a3r9(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00290A54 jnp 0x00290A5B
        c.edi = 0xA0u;  // 00290A56 mov edi, 0xA0
    }
    W32(c.esi + 0x10u, c.edi);  // 00290A5B mov [esi+0x10], edi
    W32(c.esi + 0x14u, 0xC0000u);  // 00290A5E mov dword ptr [esi+0x14], 0xC0000
    W32(c.esi + 0x4u, c.ebx);  // 00290A65 mov [esi+0x04], ebx
    W32(c.esi, c.ebx);  // 00290A68 mov [esi], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00290A6A mov [esi+0x0C], ebx
    W32(c.esi + 0x8u, c.ebx);  // 00290A6D mov [esi+0x08], ebx
    c.eax = R32(c.esi + 0x10u);  // 00290A70 mov eax, [esi+0x10]
    c.edx = 0u;  // 00290A73 xor edx, edx
    if (c.eax <= c.ebx) goto loc_00290AA0;  // 00290A77 jbe 0x00290AA0
    c.esp = c.esp;  // 00290A79 lea esp, [esp]
loc_00290A80:
    c.ecx = c.edx;  // 00290A80 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 00290A82 and ecx, 0x1F
    c.eax = c.edx;  // 00290A85 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00290A87 sar eax, 0x05
    c.edi = 0x1u;  // 00290A8A mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00290A8F shl edi, cl
    W32(c.esi + c.eax * 4, R32(c.esi + c.eax * 4) | c.edi);  // 00290A91 or [esi+eax*4], edi
    W32(c.esi + c.eax * 4 + 0x8u, R32(c.esi + c.eax * 4 + 0x8u) | c.edi);  // 00290A94 or [esi+eax*4+0x08], edi
    c.eax = R32(c.esi + 0x10u);  // 00290A98 mov eax, [esi+0x10]
    c.edx = c.edx + 1u;  // 00290A9B inc edx
    if (c.edx < c.eax) goto loc_00290A80;  // 00290A9E jb 0x00290A80
loc_00290AA0:
    c.edi = R32(c.esi + 0x14u);  // 00290AA0 mov edi, [esi+0x14]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(R32(c.esi + 0x10u)));  // 00290AA3 imul edi, [esi+0x10]
    if (c.edi != c.ebx) {  // 00290AA9 jz 0x00290AED
        Push(c, c.ebx);  // 00290AAB push ebx
        CallAt(c, 0x00042AC0, 0x00290AB1);  // 00290AAC call 0x00042AC0
        Push(c, c.edi);  // 00290AB1 push edi
        Push(c, 0x1000u);  // 00290AB2 push 0x1000
        W32(c.esp + 0x18u, c.eax);  // 00290AB7 mov [esp+0x18], eax
        CallAt(c, 0x00042C50, 0x00290AC0);  // 00290ABB call 0x00042C50
        c.edx = R32(c.esp + 0x18u);  // 00290AC0 mov edx, [esp+0x18]
        Push(c, c.edx);  // 00290AC4 push edx
        c.ebp = c.eax;  // 00290AC5 mov ebp, eax
        CallAt(c, 0x00042CA0, 0x00290ACC);  // 00290AC7 call 0x00042CA0
        c.esp = c.esp + 0x10u;  // 00290ACC add esp, 0x10
        if (c.ebp == c.ebx) {  // 00290AD1 jnz 0x00290AEB
            Push(c, c.edi);  // 00290AD3 push edi
            c.eax = c.esp + 0x24u;  // 00290AD4 lea eax, [esp+0x24]
            Push(c, 0x83844Cu);  // 00290AD8 push 0x83844C
            Push(c, c.eax);  // 00290ADD push eax
            CallAt(c, 0x001EE901, 0x00290AE3);  // 00290ADE call 0x001EE901
            c.esp = c.esp + 0xCu;  // 00290AE3 add esp, 0x0C
            CallAt(c, 0x00042460, 0x00290AEB);  // 00290AE6 call 0x00042460
        }
        c.ebx = c.ebp;  // 00290AEB mov ebx, ebp
    }
    c.ecx = R32(c.esi + 0x14u);  // 00290AED mov ecx, [esi+0x14]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(R32(c.esi + 0x10u)));  // 00290AF0 imul ecx, [esi+0x10]
    c.edi = Pop(c);  // 00290AF4 pop edi
    c.ebp = Pop(c);  // 00290AF5 pop ebp
    W32(c.esi + 0x18u, c.ebx);  // 00290AF6 mov [esi+0x18], ebx
    W32(0x947B10u, c.ebx);  // 00290AF9 mov [0x00947B10], ebx
    W32(0x947B14u, c.ecx);  // 00290AFF mov [0x00947B14], ecx
    c.eax = c.esi;  // 00290B05 mov eax, esi
    c.ebx = Pop(c);  // 00290B07 pop ebx
    c.esp = c.esp + 0x94u;  // 00290B08 add esp, 0x94
    return Ret(c);  // 00290B0E ret
}

// Stream_ReleaseAnims (00290C00): releases the animations of a stream
void Stream_ReleaseAnims(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00290C00 mov edx, [esp+0x04]
    SetLow8(c.eax, 0x1u);  // 00290C04 mov al, 0x01
    Push(c, c.ebp);  // 00290C06 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00290C07 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00290C0B push esi
    W8(c.edx + 0x48u, uint8_t((c.eax & 0xFF)));  // 00290C0C mov byte ptr [edx+0x48], al
    W8(c.edx + 0x30u, uint8_t((c.eax & 0xFF)));  // 00290C0F mov byte ptr [edx+0x30], al
    W8(c.edx + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 00290C12 mov byte ptr [edx+0x3C], al
    c.esi = R32(c.edx + c.ebp * 4 + 0x5Cu);  // 00290C15 mov esi, [edx+ebp*4+0x5C]
    if (c.esi == 0) goto loc_00290DC3;  // 00290C1B jz 0x00290DC3
    c.eax = R32(c.esi + 0x90u);  // 00290C21 mov eax, [esi+0x90]
    Push(c, c.ebx);  // 00290C27 push ebx
    c.ebx = 0u;  // 00290C28 xor ebx, ebx
    ua = c.eax;
    Push(c, c.edi);  // 00290C2C push edi
    if (int32_t(ua) == 0) goto loc_00290CA6;  // 00290C2D jbe 0x00290CA6
loc_00290C30:
    ua = c.ebx; ub = R32(c.esi + 0x90u);
    c.eax = c.ebx;  // 00290C36 mov eax, ebx
    if (ua >= ub) {  // 00290C38 jb 0x00290C3C
        c.eax = 0u;  // 00290C3A xor eax, eax
    }
    c.ecx = R32(c.esi + 0x94u);  // 00290C3C mov ecx, [esi+0x94]
    c.ebp = R32(c.ecx + c.eax * 8 + 0x4u);  // 00290C42 mov ebp, [ecx+eax*8+0x04]
    if (c.ebp == 0) goto loc_00290C93;  // 00290C48 jz 0x00290C93
    c.edi = R32(c.ebp + 0x34u);  // 00290C4A mov edi, [ebp+0x34]
    if (c.edi == 0) goto loc_00290C6E;  // 00290C4F jz 0x00290C6E
loc_00290C51:
    c.edx = R32(c.esp + 0x14u);  // 00290C51 mov edx, [esp+0x14]
    c.ecx = R32(c.edx + 0x2Cu);  // 00290C55 mov ecx, [edx+0x2C]
    c.eax = R32(c.ecx);  // 00290C58 mov eax, [ecx]
    Push(c, c.edi);  // 00290C5A push edi
    CallAt(c, R32(c.eax + 0x10u), 0x00290C5E);  // 00290C5B call [eax+0x10]
    Push(c, c.edi);  // 00290C5E push edi
    CallAt(c, 0x002C4AE0, 0x00290C64);  // 00290C5F call 0x002C4AE0
    c.edi = R32(c.edi + 0x4u);  // 00290C64 mov edi, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00290C67 add esp, 0x04
    if (c.edi != 0) goto loc_00290C51;  // 00290C6C jnz 0x00290C51
loc_00290C6E:
    Push(c, c.ebp);  // 00290C6E push ebp
    CallAt(c, 0x0008DCB0, 0x00290C74);  // 00290C6F call 0x0008DCB0
    c.ecx = R32(c.esi + 0x90u);  // 00290C74 mov ecx, [esi+0x90]
    c.esp = c.esp + 0x4u;  // 00290C7A add esp, 0x04
    ua = c.ebx; ub = c.ecx;
    c.eax = c.ebx;  // 00290C7F mov eax, ebx
    if (ua >= ub) {  // 00290C81 jb 0x00290C85
        c.eax = 0u;  // 00290C83 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x94u);  // 00290C85 mov ecx, [esi+0x94]
    W32(c.ecx + c.eax * 8 + 0x4u, 0x0u);  // 00290C8B mov dword ptr [ecx+eax*8+0x04], 0x00
loc_00290C93:
    c.eax = R32(c.esi + 0x90u);  // 00290C93 mov eax, [esi+0x90]
    c.ebx = c.ebx + 1u;  // 00290C99 inc ebx
    if (c.ebx < c.eax) goto loc_00290C30;  // 00290C9C jb 0x00290C30
    c.edx = R32(c.esp + 0x14u);  // 00290C9E mov edx, [esp+0x14]
    c.ebp = R32(c.esp + 0x18u);  // 00290CA2 mov ebp, [esp+0x18]
loc_00290CA6:
    c.ecx = R32(c.esi + 0xA0u);  // 00290CA6 mov ecx, [esi+0xA0]
    c.eax = 0u;  // 00290CAC xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00290CD7;  // 00290CB0 jbe 0x00290CD7
loc_00290CB2:
    ua = c.eax; ub = R32(c.esi + 0xA0u);
    c.ecx = c.eax;  // 00290CB8 mov ecx, eax
    if (ua >= ub) {  // 00290CBA jb 0x00290CBE
        c.ecx = 0u;  // 00290CBC xor ecx, ecx
    }
    c.edi = R32(c.esi + 0xA4u);  // 00290CBE mov edi, [esi+0xA4]
    W32(c.edi + c.ecx * 8 + 0x4u, 0x0u);  // 00290CC4 mov dword ptr [edi+ecx*8+0x04], 0x00
    c.ecx = R32(c.esi + 0xA0u);  // 00290CCC mov ecx, [esi+0xA0]
    c.eax = c.eax + 1u;  // 00290CD2 inc eax
    if (c.eax < c.ecx) goto loc_00290CB2;  // 00290CD5 jb 0x00290CB2
loc_00290CD7:
    c.eax = R32(c.esi + 0xB0u);  // 00290CD7 mov eax, [esi+0xB0]
    c.edi = 0u;  // 00290CDD xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00290D35;  // 00290CE1 jbe 0x00290D35
loc_00290CE3:
    ua = c.edi; ub = R32(c.esi + 0xB0u);
    c.eax = c.edi;  // 00290CE9 mov eax, edi
    if (ua >= ub) {  // 00290CEB jb 0x00290CEF
        c.eax = 0u;  // 00290CED xor eax, eax
    }
    c.edx = R32(c.esi + 0xB4u);  // 00290CEF mov edx, [esi+0xB4]
    c.eax = R32(c.edx + c.eax * 8 + 0x4u);  // 00290CF5 mov eax, [edx+eax*8+0x04]
    if (c.eax != 0) {  // 00290CFB jz 0x00290D22
        Push(c, c.eax);  // 00290CFD push eax
        CallAt(c, 0x0008E060, 0x00290D03);  // 00290CFE call 0x0008E060
        c.ecx = R32(c.esi + 0xB0u);  // 00290D03 mov ecx, [esi+0xB0]
        c.esp = c.esp + 0x4u;  // 00290D09 add esp, 0x04
        ua = c.edi; ub = c.ecx;
        c.eax = c.edi;  // 00290D0E mov eax, edi
        if (ua >= ub) {  // 00290D10 jb 0x00290D14
            c.eax = 0u;  // 00290D12 xor eax, eax
        }
        c.ecx = R32(c.esi + 0xB4u);  // 00290D14 mov ecx, [esi+0xB4]
        W32(c.ecx + c.eax * 8 + 0x4u, 0x0u);  // 00290D1A mov dword ptr [ecx+eax*8+0x04], 0x00
    }
    c.eax = R32(c.esi + 0xB0u);  // 00290D22 mov eax, [esi+0xB0]
    c.edi = c.edi + 1u;  // 00290D28 inc edi
    if (c.edi < c.eax) goto loc_00290CE3;  // 00290D2B jb 0x00290CE3
    c.edx = R32(c.esp + 0x14u);  // 00290D2D mov edx, [esp+0x14]
    c.ebp = R32(c.esp + 0x18u);  // 00290D31 mov ebp, [esp+0x18]
loc_00290D35:
    c.eax = R32(c.esi + 0xE0u);  // 00290D35 mov eax, [esi+0xE0]
    c.edi = 0u;  // 00290D3B xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00290DC1;  // 00290D3F jbe 0x00290DC1
    goto loc_00290D50;  // 00290D45 jmp 0x00290D50
loc_00290D47:
    c.ebp = R32(c.esp + 0x18u);  // 00290D47 mov ebp, [esp+0x18]
    goto loc_00290D50;  // 00290D4B jmp 0x00290D50
loc_00290D50:
    ua = c.edi; ub = R32(c.esi + 0xE0u);
    c.eax = c.edi;  // 00290D56 mov eax, edi
    if (ua >= ub) {  // 00290D58 jb 0x00290D5C
        c.eax = 0u;  // 00290D5A xor eax, eax
    }
    c.edx = R32(c.esi + 0xE4u);  // 00290D5C mov edx, [esi+0xE4]
    c.ebx = R32(c.edx + c.eax * 8 + 0x4u);  // 00290D62 mov ebx, [edx+eax*8+0x04]
    if (c.ebx == 0) goto loc_00290D98;  // 00290D68 jz 0x00290D98
    if (c.ebp == 0xFFFFFFFFu) goto loc_00290D8F;  // 00290D6D jz 0x00290D8F
    if (int32_t(c.ebp) < 0) goto loc_00290D83;  // 00290D71 jl 0x00290D83
    if (int32_t(c.ebp) >= int32_t(0x63u)) goto loc_00290D83;  // 00290D76 jnl 0x00290D83
    c.eax = R32(0x95F638u);  // 00290D78 mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.ebp * 4 + 0x38u);  // 00290D7D mov ecx, [eax+ebp*4+0x38]
    goto loc_00290D85;  // 00290D81 jmp 0x00290D85
loc_00290D83:
    c.ecx = 0u;  // 00290D83 xor ecx, ecx
loc_00290D85:
    Push(c, c.ebx);  // 00290D85 push ebx
    CallAt(c, 0x0028BFC0, 0x00290D8B);  // 00290D86 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_00290D98;  // 00290D8D jnz 0x00290D98
loc_00290D8F:
    Push(c, c.ebx);  // 00290D8F push ebx
    CallAt(c, 0x000428D0, 0x00290D95);  // 00290D90 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00290D95 add esp, 0x04
loc_00290D98:
    ua = c.edi; ub = R32(c.esi + 0xE0u);
    c.eax = c.edi;  // 00290D9E mov eax, edi
    if (ua >= ub) {  // 00290DA0 jb 0x00290DA4
        c.eax = 0u;  // 00290DA2 xor eax, eax
    }
    c.ecx = R32(c.esi + 0xE4u);  // 00290DA4 mov ecx, [esi+0xE4]
    W32(c.ecx + c.eax * 8 + 0x4u, 0x0u);  // 00290DAA mov dword ptr [ecx+eax*8+0x04], 0x00
    c.eax = R32(c.esi + 0xE0u);  // 00290DB2 mov eax, [esi+0xE0]
    c.edi = c.edi + 1u;  // 00290DB8 inc edi
    if (c.edi < c.eax) goto loc_00290D47;  // 00290DBB jb 0x00290D47
    c.edx = R32(c.esp + 0x14u);  // 00290DBD mov edx, [esp+0x14]
loc_00290DC1:
    c.edi = Pop(c);  // 00290DC1 pop edi
    c.ebx = Pop(c);  // 00290DC2 pop ebx
loc_00290DC3:
    c.esi = Pop(c);  // 00290DC3 pop esi
    W8(c.edx + 0x48u, uint8_t(0x0u));  // 00290DC4 mov byte ptr [edx+0x48], 0x00
    W8(c.edx + 0x30u, uint8_t(0x0u));  // 00290DC8 mov byte ptr [edx+0x30], 0x00
    W8(c.edx + 0x3Cu, uint8_t(0x0u));  // 00290DCC mov byte ptr [edx+0x3C], 0x00
    c.ebp = Pop(c);  // 00290DD0 pop ebp
    return Ret(c, 0x8);  // 00290DD1 ret 0x08
}

// Stream_PollChunkReads (00291960): polls the pending chunk reads of the stream
void Stream_PollChunkReads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00291960 push ecx
    Push(c, c.ebx);  // 00291961 push ebx
    Push(c, c.ebp);  // 00291962 push ebp
    Push(c, c.esi);  // 00291963 push esi
    CallAt(c, 0x000CA690, 0x00291969);  // 00291964 call 0x000CA690
    c.eax = R32(c.edi + 0x80u);  // 00291969 mov eax, [edi+0x80]
    c.ecx = R32(c.edi + 0x7Cu);  // 0029196F mov ecx, [edi+0x7C]
    c.edx = R32(c.ecx + 0x8u);  // 00291972 mov edx, [ecx+0x08]
    c.eax = c.eax + c.eax * 2;  // 00291975 lea eax, [eax+eax*2]
    c.ebx = 0u;  // 00291978 xor ebx, ebx
    c.eax = c.edx + c.eax * 8;  // 0029197A lea eax, [edx+eax*8]
    c.ebp = 0u;  // 0029197D xor ebp, ebp
    ua = uint32_t(R16(c.eax + 0xCu)); ub = (c.ebx & 0xFFFF);
    W32(c.esp + 0xCu, c.ebx);  // 00291983 mov [esp+0x0C], ebx
    if (ua <= ub) goto loc_00291A3E;  // 00291987 jbe 0x00291A3E
    c.ecx = c.ecx;  // 0029198D lea ecx, [ecx]
loc_00291990:
    c.esi = R32(c.eax + 0x10u);  // 00291990 mov esi, [eax+0x10]
    c.eax = R32(c.esi + c.ebx * 1 + 0x10u);  // 00291993 mov eax, [esi+ebx*1+0x10]
    c.esi = c.esi + c.ebx;  // 00291997 add esi, ebx
    if (c.eax == 0xFFFFFFFFu) goto loc_00291A10;  // 0029199C jz 0x00291A10
    Push(c, c.eax);  // 0029199E push eax
    CallAt(c, 0x000C9DB0, 0x002919A4);  // 0029199F call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 002919A4 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002919AA jnz 0x00291A0C
        W32(c.esi + 0x10u, c.eax);  // 002919AC mov [esi+0x10], eax
        W32(c.esi + 0xCu, R32(c.esi + 0xCu) | 0x4u);  // 002919AF or dword ptr [esi+0x0C], 0x04
        c.esi = R32(c.esi + 0x4u);  // 002919B3 mov esi, [esi+0x04]
        c.esi = c.esi + 0x7FFFu;  // 002919B6 add esi, 0x7FFF
        c.esi = c.esi & 0xFFFF8000u;  // 002919BC and esi, 0xFFFF8000
        c.edx = c.esi;  // 002919C2 mov edx, esi
        c.ecx = 0x95F738u;  // 002919C4 mov ecx, 0x95F738
        CallAt(c, 0x00024E40, 0x002919CE);  // 002919C9 call 0x00024E40
        c.xmm[0] = X86Xmm{};  // 002919CE xorps xmm0, xmm0
        c.eax = R32(0x95F73Cu);  // 002919D1 mov eax, [0x0095F73C]
        c.xmm[1] = c.xmm[0];  // 002919D6 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x95F740u);  // 002919D9 subss xmm1, [0x0095F740]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x95F744u);  // 002919E1 addss xmm1, [0x0095F744]
        c.eax = c.eax + c.esi;  // 002919E9 add eax, esi
        W32(0x95F744u, c.xmm[1].u[0]);  // 002919EB movss [0x0095F744], xmm1
        W32(0x95F740u, c.xmm[0].u[0]);  // 002919F3 movss [0x0095F740], xmm0
        W32(0x95F73Cu, c.eax);  // 002919FB mov [0x0095F73C], eax
        W32(0x95F738u, 0x0u);  // 00291A00 mov dword ptr [0x0095F738], 0x00
        goto loc_00291A10;  // 00291A0A jmp 0x00291A10
    }
    W32(c.esp + 0xCu, R32(c.esp + 0xCu) + 1u);  // 00291A0C inc [esp+0x0C]
loc_00291A10:
    c.ecx = R32(c.edi + 0x7Cu);  // 00291A10 mov ecx, [edi+0x7C]
    c.eax = R32(c.edi + 0x80u);  // 00291A13 mov eax, [edi+0x80]
    c.edx = R32(c.ecx + 0x8u);  // 00291A19 mov edx, [ecx+0x08]
    c.eax = c.eax + c.eax * 2;  // 00291A1C lea eax, [eax+eax*2]
    c.ecx = uint32_t(R16(c.edx + c.eax * 8 + 0xCu));  // 00291A1F movzx ecx, word ptr [edx+eax*8+0x0C]
    c.eax = c.edx + c.eax * 8;  // 00291A24 lea eax, [edx+eax*8]
    c.ebp = c.ebp + 1u;  // 00291A27 inc ebp
    c.ebx = c.ebx + 0x1Cu;  // 00291A28 add ebx, 0x1C
    if (int32_t(c.ebp) < int32_t(c.ecx)) goto loc_00291990;  // 00291A2D jl 0x00291990
    if (int32_t(R32(c.esp + 0xCu)) >= int32_t(0x1u)) goto loc_00291AF0;  // 00291A38 jnl 0x00291AF0
loc_00291A3E:
    c.eax = R32(c.edi + 0x80u);  // 00291A3E mov eax, [edi+0x80]
    c.edx = c.eax + c.eax * 2;  // 00291A44 lea edx, [eax+eax*2]
    c.eax = R32(c.edi + 0x7Cu);  // 00291A47 mov eax, [edi+0x7C]
    c.ecx = R32(c.eax + 0x8u);  // 00291A4A mov ecx, [eax+0x08]
    c.ebx = 0u;  // 00291A4D xor ebx, ebx
    ua = uint32_t(R16(c.ecx + c.edx * 8 + 0xCu)); ub = (c.ebx & 0xFFFF);
    c.eax = c.ecx + c.edx * 8;  // 00291A54 lea eax, [ecx+edx*8]
    if (ua <= ub) goto loc_00291AF0;  // 00291A57 jbe 0x00291AF0
    c.ebp = 0u;  // 00291A5D xor ebp, ebp
loc_00291A60:
    c.esi = R32(c.eax + 0x10u);  // 00291A60 mov esi, [eax+0x10]
    c.eax = R32(c.esi + c.ebp * 1 + 0x10u);  // 00291A63 mov eax, [esi+ebp*1+0x10]
    c.esi = c.esi + c.ebp;  // 00291A67 add esi, ebp
    if (c.eax != 0xFFFFFFFFu) goto loc_00291AC7;  // 00291A6C jnz 0x00291AC7
    if ((uint32_t(R8(c.esi + 0xCu)) & 0x4u) != 0) goto loc_00291AC7;  // 00291A72 jnz 0x00291AC7
    c.eax = R32(c.esi + 0x4u);  // 00291A74 mov eax, [esi+0x04]
    if (int32_t(c.eax) == 0) goto loc_00291AC7;  // 00291A79 jbe 0x00291AC7
    c.edx = R32(c.esi + 0x14u);  // 00291A7B mov edx, [esi+0x14]
    c.ecx = R32(c.edi + 0x50u);  // 00291A7E mov ecx, [edi+0x50]
    c.eax = c.eax + 0x7FFFu;  // 00291A81 add eax, 0x7FFF
    Push(c, 0x291940u);  // 00291A86 push 0x291940
    c.eax = c.eax & 0xFFFF8000u;  // 00291A8B and eax, 0xFFFF8000
    Push(c, c.eax);  // 00291A90 push eax
    c.eax = R32(c.esi);  // 00291A91 mov eax, [esi]
    Push(c, c.edx);  // 00291A93 push edx
    Push(c, c.eax);  // 00291A94 push eax
    Push(c, c.ecx);  // 00291A95 push ecx
    CallAt(c, 0x000CAE70, 0x00291A9B);  // 00291A96 call 0x000CAE70
    Push(c, 0x0u);  // 00291A9B push 0x00
    Push(c, c.eax);  // 00291A9D push eax
    W32(c.esi + 0x10u, c.eax);  // 00291A9E mov [esi+0x10], eax
    CallAt(c, 0x000C9DF0, 0x00291AA6);  // 00291AA1 call 0x000C9DF0
    c.eax = R32(c.esp + 0x28u);  // 00291AA6 mov eax, [esp+0x28]
    c.xmm[0] = X86Xmm{};  // 00291AAA xorps xmm0, xmm0
    c.esp = c.esp + 0x1Cu;  // 00291AAD add esp, 0x1C
    c.eax = c.eax + 1u;  // 00291AB0 inc eax
    W32(0x95F740u, c.xmm[0].u[0]);  // 00291AB1 movss [0x0095F740], xmm0
    W32(0x95F738u, 0x0u);  // 00291AB9 mov dword ptr [0x0095F738], 0x00
    W32(c.esp + 0xCu, c.eax);  // 00291AC3 mov [esp+0x0C], eax
loc_00291AC7:
    if (R32(c.esp + 0xCu) == 0x1u) goto loc_00291AF0;  // 00291ACC jz 0x00291AF0
    c.eax = R32(c.edi + 0x80u);  // 00291ACE mov eax, [edi+0x80]
    c.edx = c.eax + c.eax * 2;  // 00291AD4 lea edx, [eax+eax*2]
    c.eax = R32(c.edi + 0x7Cu);  // 00291AD7 mov eax, [edi+0x7C]
    c.ecx = R32(c.eax + 0x8u);  // 00291ADA mov ecx, [eax+0x08]
    c.eax = c.ecx + c.edx * 8;  // 00291ADD lea eax, [ecx+edx*8]
    c.edx = uint32_t(R16(c.eax + 0xCu));  // 00291AE0 movzx edx, word ptr [eax+0x0C]
    c.ebx = c.ebx + 1u;  // 00291AE4 inc ebx
    c.ebp = c.ebp + 0x1Cu;  // 00291AE5 add ebp, 0x1C
    if (int32_t(c.ebx) < int32_t(c.edx)) goto loc_00291A60;  // 00291AEA jl 0x00291A60
loc_00291AF0:
    c.esi = Pop(c);  // 00291AF0 pop esi
    c.ebp = Pop(c);  // 00291AF1 pop ebp
    c.ebx = Pop(c);  // 00291AF2 pop ebx
    c.ecx = Pop(c);  // 00291AF3 pop ecx
    return Ret(c);  // 00291AF4 ret
}

// Stream_QueueLoad (002920C0): queues a stream load
void Stream_QueueLoad(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002920C0 sub esp, 0x08
    Push(c, c.ebx);  // 002920C3 push ebx
    Push(c, c.ebp);  // 002920C4 push ebp
    Push(c, c.esi);  // 002920C5 push esi
    c.esi = c.eax;  // 002920C6 mov esi, eax
    c.eax = R32(0x95F6F4u);  // 002920C8 mov eax, [0x0095F6F4]
    Push(c, c.esi);  // 002920CD push esi
    Push(c, c.eax);  // 002920CE push eax
    c.ebx = c.esi;  // 002920CF mov ebx, esi
    W32(c.esp + 0x18u, c.eax);  // 002920D1 mov [esp+0x18], eax
    CallAt(c, 0x000CAE10, 0x002920DA);  // 002920D5 call 0x000CAE10
    c.esp = c.esp + 0x8u;  // 002920DA add esp, 0x08
    if (c.eax != 0) goto loc_0029213A;  // 002920DF jnz 0x0029213A
    c.ebp = R32(c.edi + 0x18u);  // 002920E1 mov ebp, [edi+0x18]
    if (c.ebp == 0) goto loc_00292130;  // 002920E6 jz 0x00292130
    c.eax = c.esp + 0xCu;  // 002920E8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002920EC push eax
    c.ebx = c.ebp + 0x8u;  // 002920ED lea ebx, [ebp+0x08]
    W32(c.esp + 0x10u, c.esi);  // 002920F0 mov [esp+0x10], esi
    CallAt(c, 0x000249A0, 0x002920F9);  // 002920F4 call 0x000249A0
    if (c.eax == 0) goto loc_00292130;  // 002920FB jz 0x00292130
    c.eax = R32(c.eax);  // 002920FD mov eax, [eax]
    if (c.eax >= R32(c.ebp + 0x10u)) {  // 00292102 jb 0x00292106
        c.eax = 0u;  // 00292104 xor eax, eax
    }
    c.ecx = R32(c.ebp + 0x14u);  // 00292106 mov ecx, [ebp+0x14]
    if (R32(c.ecx + c.eax * 4) == 0x0u) goto loc_00292130;  // 0029210D jz 0x00292130
    c.ecx = c.esi;  // 0029210F mov ecx, esi
    c.eax = c.edi;  // 00292111 mov eax, edi
    CallAt(c, 0x0028FAD0, 0x00292118);  // 00292113 call 0x0028FAD0
    c.ebx = R32(c.eax + 0x8u);  // 00292118 mov ebx, [eax+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0029211B mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 0029211F add eax, 0x08
    Push(c, c.ebx);  // 00292122 push ebx
    Push(c, c.edx);  // 00292123 push edx
    CallAt(c, 0x000CAE10, 0x00292129);  // 00292124 call 0x000CAE10
    c.esp = c.esp + 0x8u;  // 00292129 add esp, 0x08
    if (c.eax != 0) goto loc_0029213A;  // 0029212E jnz 0x0029213A
loc_00292130:
    Push(c, 0x95F8D0u);  // 00292130 push 0x95F8D0
    CallAt(c, 0x0033AA20, 0x0029213A);  // 00292135 call 0x0033AA20
loc_0029213A:
    c.ecx = R32(0x95F624u);  // 0029213A mov ecx, [0x0095F624]
    c.ebp = R32(c.edi + 0x1Cu);  // 00292140 mov ebp, [edi+0x1C]
    Push(c, 0x0u);  // 00292143 push 0x00
    Push(c, 0xE4u);  // 00292145 push 0xE4
    CallAt(c, 0x00044850, 0x0029214F);  // 0029214A call 0x00044850
    c.esi = c.eax;  // 0029214F mov esi, eax
    if (c.esi != 0) {  // 00292153 jz 0x00292184
        c.ecx = R32(c.esp + 0x1Cu);  // 00292155 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x20u);  // 00292159 mov edx, [esp+0x20]
        c.esp = c.esp - 0x10u;  // 0029215D sub esp, 0x10
        c.eax = c.esp;  // 00292160 mov eax, esp
        W32(c.eax, c.ecx);  // 00292162 mov [eax], ecx
        c.ecx = R32(c.esp + 0x34u);  // 00292164 mov ecx, [esp+0x34]
        W32(c.eax + 0x4u, c.edx);  // 00292168 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 0029216B mov edx, [esp+0x38]
        W32(c.eax + 0x8u, c.ecx);  // 0029216F mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 00292172 mov [eax+0x0C], edx
        c.eax = R32(c.esp + 0x28u);  // 00292175 mov eax, [esp+0x28]
        Push(c, c.ebp);  // 00292179 push ebp
        Push(c, c.eax);  // 0029217A push eax
        c.eax = c.ebx;  // 0029217B mov eax, ebx
        CallAt(c, 0x00291FD0, 0x00292182);  // 0029217D call 0x00291FD0
        goto loc_00292186;  // 00292182 jmp 0x00292186
    }
    c.eax = 0u;  // 00292184 xor eax, eax
loc_00292186:
    c.ecx = c.edi + 0x36Cu;  // 00292186 lea ecx, [edi+0x36C]
    W32(c.eax, c.ecx);  // 0029218C mov [eax], ecx
    c.ecx = R32(c.edi + 0x370u);  // 0029218E mov ecx, [edi+0x370]
    W32(c.eax + 0x4u, c.ecx);  // 00292194 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 00292197 mov [ecx], eax
    c.edx = R32(c.edi + 0x364u);  // 00292199 mov edx, [edi+0x364]
    c.edx = c.edx + 1u;  // 0029219F inc edx
    W32(c.edi + 0x370u, c.eax);  // 002921A0 mov [edi+0x370], eax
    W32(c.edi + 0x364u, c.edx);  // 002921A6 mov [edi+0x364], edx
    W32(c.edi + c.ebp * 4 + 0x38u, c.eax);  // 002921AC mov [edi+ebp*4+0x38], eax
    if (R32(c.eax + 0x48u) == 0x6u) {  // 002921B4 jnz 0x002921BC
        W32(c.edi + 0x578u, R32(c.edi + 0x578u) + 1u);  // 002921B6 inc [edi+0x578]
    }
    c.edx = R32(c.edi + 0x1Cu);  // 002921BC mov edx, [edi+0x1C]
loc_002921C0:
    c.eax = c.edx + 0x1u;  // 002921C0 lea eax, [edx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002921C3 cdq
    c.ecx = 0x63u;  // 002921C4 mov ecx, 0x63
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x2921C9, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2921C9, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2921C9, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002921C9 idiv ecx
    c.eax = R32(c.edi + c.edx * 4 + 0x38u);  // 002921CB mov eax, [edi+edx*4+0x38]
    if (c.eax != 0) goto loc_002921C0;  // 002921D1 jnz 0x002921C0
    c.eax = R32(c.esp + 0x18u);  // 002921D3 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.edi + 0x1Cu, c.edx);  // 002921D9 mov [edi+0x1C], edx
    W32(c.edi + 0x10u, 0x0u);  // 002921DC mov dword ptr [edi+0x10], 0x00
    W32(c.edi + 0x20u, c.ebp);  // 002921E3 mov [edi+0x20], ebp
    if (ua == 0) {  // 002921E6 jnz 0x002921F6
        W32(c.edi + 0x2Cu, c.ebp);  // 002921E8 mov [edi+0x2C], ebp
        c.eax = c.ebp;  // 002921EB mov eax, ebp
        c.esi = Pop(c);  // 002921ED pop esi
        c.ebp = Pop(c);  // 002921EE pop ebp
        c.ebx = Pop(c);  // 002921EF pop ebx
        c.esp = c.esp + 0x8u;  // 002921F0 add esp, 0x08
        return Ret(c, 0x14);  // 002921F3 ret 0x14
    }
    if (c.eax == 0x7u) {  // 002921F9 jnz 0x00292209
        W32(c.edi + 0x28u, c.ebp);  // 002921FB mov [edi+0x28], ebp
        c.eax = c.ebp;  // 002921FE mov eax, ebp
        c.esi = Pop(c);  // 00292200 pop esi
        c.ebp = Pop(c);  // 00292201 pop ebp
        c.ebx = Pop(c);  // 00292202 pop ebx
        c.esp = c.esp + 0x8u;  // 00292203 add esp, 0x08
        return Ret(c, 0x14);  // 00292206 ret 0x14
    }
    if (c.eax == 0x2u) {  // 0029220C jnz 0x00292211
        W32(c.edi + 0x34u, c.ebp);  // 0029220E mov [edi+0x34], ebp
    }
    c.esi = Pop(c);  // 00292211 pop esi
    c.eax = c.ebp;  // 00292212 mov eax, ebp
    c.ebp = Pop(c);  // 00292214 pop ebp
    c.ebx = Pop(c);  // 00292215 pop ebx
    c.esp = c.esp + 0x8u;  // 00292216 add esp, 0x08
    return Ret(c, 0x14);  // 00292219 ret 0x14
}
}  // namespace decomp

DECOMP_FUNC(0028F1A0) { decomp::Stream_FreeZoneMemory(ctx); }
DECOMP_FUNC(0028F2F0) { decomp::StreamRequest_Cancel(ctx); }
DECOMP_HOOKED_FUNC(002909D0) { decomp::Stream_InitBanks(ctx); }
DECOMP_FUNC(00290C00) { decomp::Stream_ReleaseAnims(ctx); }
DECOMP_FUNC(00291960) { decomp::Stream_PollChunkReads(ctx); }
DECOMP_FUNC(002920C0) { decomp::Stream_QueueLoad(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf_a3r10(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r10(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// StreamMem_Alloc (0028D5E0): allocates from the stream memory
void StreamMem_Alloc(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 0028D5E0 sub esp, 0x10
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0028D5E3 movss xmm3, dword ptr [esp+0x1C]
    Push(c, c.ebp);  // 0028D5E9 push ebp
    Push(c, c.esi);  // 0028D5EA push esi
    c.esi = c.eax;  // 0028D5EB mov esi, eax
    c.ebp = 0u;  // 0028D5ED xor ebp, ebp
    c.eax = c.esp + 0x20u;  // 0028D5EF lea eax, [esp+0x20]
    Push(c, c.eax);  // 0028D5F3 push eax
    c.edx = c.esi;  // 0028D5F4 mov edx, esi
    W32(c.esp + 0x10u, c.ebp);  // 0028D5F6 mov [esp+0x10], ebp
    W32(c.esp + 0xCu, c.ebp);  // 0028D5FA mov [esp+0x0C], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0028D5FE mov [esp+0x18], ebp
    W32(c.esp + 0x14u, c.ebp);  // 0028D602 mov [esp+0x14], ebp
    CallAt(c, 0x0028D150, 0x0028D60B);  // 0028D606 call 0x0028D150
    if (c.xmm[3].f[0] > F(c.eax + 0x4u)) {  // 0028D60F jbe 0x0028D62D
        CallAt(c, 0x00042460, 0x0028D616);  // 0028D611 call 0x00042460
        c.eax = R32(c.esp + 0x1Cu);  // 0028D616 mov eax, [esp+0x1C]
        W32(c.eax + 0x4u, c.ebp);  // 0028D61A mov [eax+0x04], ebp
        W32(c.eax, c.ebp);  // 0028D61D mov [eax], ebp
        c.esi = Pop(c);  // 0028D61F pop esi
        W32(c.eax + 0xCu, c.ebp);  // 0028D620 mov [eax+0x0C], ebp
        W32(c.eax + 0x8u, c.ebp);  // 0028D623 mov [eax+0x08], ebp
        c.ebp = Pop(c);  // 0028D626 pop ebp
        c.esp = c.esp + 0x10u;  // 0028D627 add esp, 0x10
        return Ret(c, 0x14);  // 0028D62A ret 0x14
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0028D62D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0028D635 push ebx
    Push(c, c.edi);  // 0028D636 push edi
    c.edi = 0u;  // 0028D637 xor edi, edi
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_0028D691;  // 0028D63C jb 0x0028D691
    c.edi = c.edi;  // 0028D63E mov edi, edi
loc_0028D640:
    if (c.edi >= R32(c.esi + 0x10u)) goto loc_0028D691;  // 0028D643 jnb 0x0028D691
    c.ecx = c.edi;  // 0028D645 mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0028D647 and ecx, 0x1F
    c.edx = 0x1u;  // 0028D64A mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D64F shl edx, cl
    c.eax = c.edi;  // 0028D651 mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028D653 sar eax, 0x05
    if ((R32(c.esi + c.eax * 4) & c.edx) == 0) goto loc_0028D68B;  // 0028D659 jz 0x0028D68B
    if ((R32(c.esi + c.eax * 4 + 0x8u) & c.edx) == 0) goto loc_0028D68B;  // 0028D65F jz 0x0028D68B
    c.ebx = R32(c.esi + c.eax * 4);  // 0028D661 mov ebx, [esi+eax*4]
    c.ecx = c.edx;  // 0028D664 mov ecx, edx
    c.ecx = ~c.ecx;  // 0028D666 not ecx
    c.ebx = c.ebx & c.ecx;  // 0028D668 and ebx, ecx
    W32(c.esi + c.eax * 4, c.ebx);  // 0028D66A mov [esi+eax*4], ebx
    W32(c.esp + c.eax * 4 + 0x10u, R32(c.esp + c.eax * 4 + 0x10u) | c.edx);  // 0028D66D or [esp+eax*4+0x10], edx
    c.ebx = R32(c.esi + c.eax * 4 + 0x8u);  // 0028D671 mov ebx, [esi+eax*4+0x08]
    c.ebx = c.ebx & c.ecx;  // 0028D675 and ebx, ecx
    c.ecx = R32(c.esp + c.eax * 4 + 0x18u);  // 0028D677 mov ecx, [esp+eax*4+0x18]
    W32(c.esi + c.eax * 4 + 0x8u, c.ebx);  // 0028D67B mov [esi+eax*4+0x08], ebx
    c.eax = c.esp + c.eax * 4 + 0x18u;  // 0028D67F lea eax, [esp+eax*4+0x18]
    c.ecx = c.ecx | c.edx;  // 0028D683 or ecx, edx
    W32(c.eax, c.ecx);  // 0028D685 mov [eax], ecx
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0028D687 subss xmm3, xmm0
loc_0028D68B:
    c.edi = c.edi + 1u;  // 0028D68B inc edi
    if (c.xmm[3].f[0] >= c.xmm[0].f[0]) goto loc_0028D640;  // 0028D68F jnb 0x0028D640
loc_0028D691:
    c.xmm[0] = X86Xmm{};  // 0028D691 xorps xmm0, xmm0
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 0028D697 jbe 0x0028D69D
        SetLow8(c.ebx, 0x1u);  // 0028D699 mov bl, 0x01
        goto loc_0028D69F;  // 0028D69B jmp 0x0028D69F
    }
    SetLow8(c.ebx, 0u);  // 0028D69D xor bl, bl
loc_0028D69F:
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_0028D77D;  // 0028D6A2 jbe 0x0028D77D
    c.ebp = R32(c.esi + 0x10u);  // 0028D6A8 mov ebp, [esi+0x10]
    c.eax = 0u;  // 0028D6AB xor eax, eax
    if (int32_t(c.ebp) == 0) goto loc_0028D6DB;  // 0028D6AF jbe 0x0028D6DB
loc_0028D6B1:
    c.ecx = c.eax;  // 0028D6B1 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 0028D6B3 and ecx, 0x1F
    c.edx = 0x1u;  // 0028D6B6 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D6BB shl edx, cl
    c.edi = c.eax;  // 0028D6BD mov edi, eax
    c.edi = uint32_t(int32_t(c.edi) >> 5u);  // 0028D6BF sar edi, 0x05
    SetLow8(c.ecx, ((R32(c.esi + c.edi * 4) & c.edx) != 0) ? 1u : 0u);  // 0028D6C5 setnz cl
    SetLow8(c.edx, ((R32(c.esi + c.edi * 4 + 0x8u) & c.edx) != 0) ? 1u : 0u);  // 0028D6CC setnz dl
    SetLow8(c.edx, (c.edx & 0xFF) ^ (c.ecx & 0xFF));  // 0028D6CF xor dl, cl
    if ((c.edx & 0xFF) != 0) goto loc_0028D710;  // 0028D6D1 jnz 0x0028D710
    c.ecx = R32(c.esi + 0x10u);  // 0028D6D3 mov ecx, [esi+0x10]
    c.eax = c.eax + 1u;  // 0028D6D6 inc eax
    if (c.eax < c.ecx) goto loc_0028D6B1;  // 0028D6D9 jb 0x0028D6B1
loc_0028D6DB:
    if ((c.ebx & 0xFF) == 0) goto loc_0028D77D;  // 0028D6DD jz 0x0028D77D
    c.edx = 0u;  // 0028D6E3 xor edx, edx
    if (int32_t(c.ebp) == 0) goto loc_0028D77D;  // 0028D6E7 jbe 0x0028D77D
    c.ecx = c.ecx;  // 0028D6ED lea ecx, [ecx]
loc_0028D6F0:
    c.ecx = c.edx;  // 0028D6F0 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028D6F2 and ecx, 0x1F
    c.eax = 0x1u;  // 0028D6F5 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0028D6FA shl eax, cl
    c.ecx = c.edx;  // 0028D6FC mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0028D6FE sar ecx, 0x05
    if ((R32(c.esi + c.ecx * 4) & c.eax) != 0) goto loc_0028D754;  // 0028D704 jnz 0x0028D754
    c.eax = R32(c.esi + 0x10u);  // 0028D706 mov eax, [esi+0x10]
    c.edx = c.edx + 1u;  // 0028D709 inc edx
    if (c.edx < c.eax) goto loc_0028D6F0;  // 0028D70C jb 0x0028D6F0
    goto loc_0028D77D;  // 0028D70E jmp 0x0028D77D
loc_0028D710:
    c.edx = c.eax;  // 0028D710 mov edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0028D712 sar edx, 0x05
    ua = (c.ecx & 0xFF);
    c.ecx = c.eax;  // 0028D717 mov ecx, eax
    c.eax = 0x1u;  // 0028D719 mov eax, 0x01
    if (ua != 0) {  // 0028D71E jz 0x0028D739
        c.edi = R32(c.esi + c.edx * 4);  // 0028D720 mov edi, [esi+edx*4]
        c.ecx = c.ecx & 0x1Fu;  // 0028D723 and ecx, 0x1F
        c.eax = c.eax << (c.ecx & 31);  // 0028D726 shl eax, cl
        c.ecx = c.eax;  // 0028D728 mov ecx, eax
        c.ecx = ~c.ecx;  // 0028D72A not ecx
        c.edi = c.edi & c.ecx;  // 0028D72C and edi, ecx
        c.ecx = c.esp + c.edx * 4 + 0x10u;  // 0028D72E lea ecx, [esp+edx*4+0x10]
        W32(c.esi + c.edx * 4, c.edi);  // 0028D732 mov [esi+edx*4], edi
        W32(c.ecx, R32(c.ecx) | c.eax);  // 0028D735 or [ecx], eax
        goto loc_0028D77D;  // 0028D737 jmp 0x0028D77D
    }
    c.edi = R32(c.esi + c.edx * 4 + 0x8u);  // 0028D739 mov edi, [esi+edx*4+0x08]
    c.ecx = c.ecx & 0x1Fu;  // 0028D73D and ecx, 0x1F
    c.eax = c.eax << (c.ecx & 31);  // 0028D740 shl eax, cl
    c.ecx = c.eax;  // 0028D742 mov ecx, eax
    c.ecx = ~c.ecx;  // 0028D744 not ecx
    c.edi = c.edi & c.ecx;  // 0028D746 and edi, ecx
    c.ecx = c.esp + c.edx * 4 + 0x18u;  // 0028D748 lea ecx, [esp+edx*4+0x18]
    W32(c.esi + c.edx * 4 + 0x8u, c.edi);  // 0028D74C mov [esi+edx*4+0x08], edi
    W32(c.ecx, R32(c.ecx) | c.eax);  // 0028D750 or [ecx], eax
    goto loc_0028D77D;  // 0028D752 jmp 0x0028D77D
loc_0028D754:
    c.ecx = c.edx;  // 0028D754 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0028D756 and ecx, 0x1F
    c.eax = c.edx;  // 0028D759 mov eax, edx
    c.edx = 0x1u;  // 0028D75B mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0028D760 shl edx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0028D762 sar eax, 0x05
    c.edi = R32(c.esi + c.eax * 4);  // 0028D765 mov edi, [esi+eax*4]
    c.ecx = c.edx;  // 0028D768 mov ecx, edx
    c.ecx = ~c.ecx;  // 0028D76A not ecx
    c.edi = c.edi & c.ecx;  // 0028D76C and edi, ecx
    c.ecx = R32(c.esp + c.eax * 4 + 0x10u);  // 0028D76E mov ecx, [esp+eax*4+0x10]
    W32(c.esi + c.eax * 4, c.edi);  // 0028D772 mov [esi+eax*4], edi
    c.eax = c.esp + c.eax * 4 + 0x10u;  // 0028D775 lea eax, [esp+eax*4+0x10]
    c.ecx = c.ecx | c.edx;  // 0028D779 or ecx, edx
    W32(c.eax, c.ecx);  // 0028D77B mov [eax], ecx
loc_0028D77D:
    c.edi = R32(c.esp + 0x10u);  // 0028D77D mov edi, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0028D781 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0028D785 mov ecx, [esp+0x1C]
    c.esi = c.esi + 0x1Cu;  // 0028D789 add esi, 0x1C
    c.eax = c.esi;  // 0028D78C mov eax, esi
    c.esi = R32(c.esp + 0x18u);  // 0028D78E mov esi, [esp+0x18]
    W32(c.eax, c.edi);  // 0028D792 mov [eax], edi
    W32(c.eax + 0x4u, c.edx);  // 0028D794 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.esi);  // 0028D797 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0028D79A mov [eax+0x0C], ecx
    c.eax = R32(c.esp + 0x24u);  // 0028D79D mov eax, [esp+0x24]
    c.ebx = c.eax;  // 0028D7A1 mov ebx, eax
    W32(c.ebx, c.edi);  // 0028D7A3 mov [ebx], edi
    W32(c.ebx + 0x4u, c.edx);  // 0028D7A5 mov [ebx+0x04], edx
    W32(c.ebx + 0x8u, c.esi);  // 0028D7A8 mov [ebx+0x08], esi
    c.edi = Pop(c);  // 0028D7AB pop edi
    W32(c.ebx + 0xCu, c.ecx);  // 0028D7AC mov [ebx+0x0C], ecx
    c.ebx = Pop(c);  // 0028D7AF pop ebx
    c.esi = Pop(c);  // 0028D7B0 pop esi
    c.ebp = Pop(c);  // 0028D7B1 pop ebp
    c.esp = c.esp + 0x10u;  // 0028D7B2 add esp, 0x10
    return Ret(c, 0x14);  // 0028D7B5 ret 0x14
}

// Stream_SetupZoneHeaps (0028EF90): sets up the heaps of a stream zone
void Stream_SetupZoneHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0028EF90 sub esp, 0x08
    Push(c, c.esi);  // 0028EF93 push esi
    c.esi = c.eax;  // 0028EF94 mov esi, eax
    c.eax = 0u;  // 0028EF96 xor eax, eax
loc_0028EF98:
    c.ecx = R32(c.esi + c.eax * 4 + 0x54u);  // 0028EF98 mov ecx, [esi+eax*4+0x54]
    if (c.ecx != 0) goto loc_0028EFC3;  // 0028EF9E jnz 0x0028EFC3
    c.eax = c.eax + 1u;  // 0028EFA0 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028EF98;  // 0028EFA4 jl 0x0028EF98
    c.eax = 0u;  // 0028EFA6 xor eax, eax
    c.ecx = c.esi + 0x5Cu;  // 0028EFA8 lea ecx, [esi+0x5C]
    goto loc_0028EFB0;  // 0028EFAB jmp 0x0028EFB0
loc_0028EFB0:
    if (R32(c.ecx) != 0x0u) goto loc_0028EFC3;  // 0028EFB3 jnz 0x0028EFC3
    c.eax = c.eax + 1u;  // 0028EFB5 inc eax
    c.ecx = c.ecx + 0x4u;  // 0028EFB6 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0028EFB0;  // 0028EFBC jl 0x0028EFB0
    c.esi = Pop(c);  // 0028EFBE pop esi
    c.esp = c.esp + 0x8u;  // 0028EFBF add esp, 0x08
    return Ret(c);  // 0028EFC2 ret
loc_0028EFC3:
    c.eax = R32(c.esi + 0x80u);  // 0028EFC3 mov eax, [esi+0x80]
    c.ecx = R32(c.esi + 0x7Cu);  // 0028EFC9 mov ecx, [esi+0x7C]
    c.edx = R32(c.ecx + 0x8u);  // 0028EFCC mov edx, [ecx+0x08]
    Push(c, c.ebx);  // 0028EFCF push ebx
    c.eax = c.eax + c.eax * 2;  // 0028EFD0 lea eax, [eax+eax*2]
    Push(c, c.ebp);  // 0028EFD3 push ebp
    c.ebp = uint32_t(R16(c.edx + c.eax * 8 + 0xCu));  // 0028EFD4 movzx ebp, word ptr [edx+eax*8+0x0C]
    c.ebp = c.ebp - 1u;  // 0028EFD9 dec ebp
    ua = c.ebp;
    c.eax = c.edx + c.eax * 8;  // 0028EFDA lea eax, [edx+eax*8]
    Push(c, c.edi);  // 0028EFDD push edi
    W32(c.esp + 0x14u, c.eax);  // 0028EFDE mov [esp+0x14], eax
    W32(c.esp + 0x10u, 0x0u);  // 0028EFE2 mov dword ptr [esp+0x10], 0x00
    if (int32_t(ua) < 0) goto loc_0028F06B;  // 0028EFEA js 0x0028F06B
    c.ebx = c.ebp;  // 0028EFEC mov ebx, ebp
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x1Cu));  // 0028EFEE imul ebx, ebx, 0x1C
    goto loc_0028F000;  // 0028EFF1 jmp 0x0028F000
loc_0028EFF3:
    c.eax = R32(c.esp + 0x14u);  // 0028EFF3 mov eax, [esp+0x14]
    goto loc_0028F000;  // 0028EFF7 jmp 0x0028F000
loc_0028F000:
    c.eax = R32(c.eax + 0x10u);  // 0028F000 mov eax, [eax+0x10]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x4u);  // 0028F003 mov ecx, [eax+ebx*1+0x04]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0xCu)));  // 0028F007 mov dl, byte ptr [eax+ebx*1+0x0C]
    c.eax = c.eax + c.ebx;  // 0028F00B add eax, ebx
    c.ecx = c.ecx + 0x7FFFu;  // 0028F00D add ecx, 0x7FFF
    c.ecx = c.ecx & 0xFFFF8000u;  // 0028F013 and ecx, 0xFFFF8000
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_0028F05A;  // 0028F01C jnz 0x0028F05A
    c.edx = R32(c.eax + 0xCu);  // 0028F01E mov edx, [eax+0x0C]
    c.edx = c.edx >> 1u;  // 0028F021 shr edx, 0x01
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_0028F05A;  // 0028F026 jnz 0x0028F05A
    c.edi = R32(c.eax + 0x14u);  // 0028F028 mov edi, [eax+0x14]
    if (c.edi == 0) goto loc_0028F05A;  // 0028F02D jz 0x0028F05A
    c.eax = R32(c.eax + 0x8u);  // 0028F02F mov eax, [eax+0x08]
    c.edx = c.eax;  // 0028F032 mov edx, eax
    c.edx = c.edx - c.ecx;  // 0028F034 sub edx, ecx
    c.ecx = c.ecx + c.edi;  // 0028F036 add ecx, edi
    if (c.eax == 0) goto loc_0028F05A;  // 0028F03A jz 0x0028F05A
    Push(c, c.edx);  // 0028F03C push edx
    c.eax = c.ecx;  // 0028F03D mov eax, ecx
    CallAt(c, 0x0028C1C0, 0x0028F044);  // 0028F03F call 0x0028C1C0
    if (c.eax == 0) goto loc_0028F05A;  // 0028F046 jz 0x0028F05A
    c.ecx = R32(c.esp + 0x10u);  // 0028F048 mov ecx, [esp+0x10]
    if (c.ecx != 0) {  // 0028F04E jz 0x0028F056
        W32(c.ecx + 0x490u, c.eax);  // 0028F050 mov [ecx+0x490], eax
    }
    W32(c.esp + 0x10u, c.eax);  // 0028F056 mov [esp+0x10], eax
loc_0028F05A:
    if (R32(c.esi + 0x8Cu) == 0xCu) goto loc_0028F06B;  // 0028F061 jz 0x0028F06B
    c.ebp = c.ebp - 1u;  // 0028F063 dec ebp
    c.ebx = c.ebx - 0x1Cu;  // 0028F064 sub ebx, 0x1C
    if (int32_t(c.ebp) >= 0) goto loc_0028EFF3;  // 0028F069 jnl 0x0028EFF3
loc_0028F06B:
    c.eax = R32(c.esi + 0x74u);  // 0028F06B mov eax, [esi+0x74]
    c.ecx = R32(0x95F638u);  // 0028F06E mov ecx, [0x0095F638]
    Push(c, c.eax);  // 0028F074 push eax
    CallAt(c, 0x0028E550, 0x0028F07A);  // 0028F075 call 0x0028E550
    c.ecx = R32(c.eax + 0x1Cu);  // 0028F07A mov ecx, [eax+0x1C]
    c.ebp = R32(0x95F638u);  // 0028F07D mov ebp, [0x0095F638]
    c.edi = 0u;  // 0028F083 xor edi, edi
    if (int32_t(c.ecx) == 0) goto loc_0028F0DD;  // 0028F087 jbe 0x0028F0DD
    c.esp = c.esp;  // 0028F089 lea esp, [esp]
loc_0028F090:
    ua = c.edi; ub = R32(c.eax + 0x1Cu);
    c.ecx = c.edi;  // 0028F093 mov ecx, edi
    if (ua >= ub) {  // 0028F095 jb 0x0028F099
        c.ecx = 0u;  // 0028F097 xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x20u);  // 0028F099 mov edx, [eax+0x20]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0028F09C mov ecx, [edx+ecx*4]
    c.ecx = R32(c.ecx + 0x28u);  // 0028F09F mov ecx, [ecx+0x28]
    if (int32_t(c.ecx) < 0) goto loc_0028F0B1;  // 0028F0A4 jl 0x0028F0B1
    if (int32_t(c.ecx) >= int32_t(0x63u)) goto loc_0028F0B1;  // 0028F0A9 jnl 0x0028F0B1
    c.ecx = R32(c.ebp + c.ecx * 4 + 0x38u);  // 0028F0AB mov ecx, [ebp+ecx*4+0x38]
    goto loc_0028F0B3;  // 0028F0AF jmp 0x0028F0B3
loc_0028F0B1:
    c.ecx = 0u;  // 0028F0B1 xor ecx, ecx
loc_0028F0B3:
    c.edx = R32(c.ecx + 0x8Cu);  // 0028F0B3 mov edx, [ecx+0x8C]
    if (c.edx == 0) goto loc_0028F0D5;  // 0028F0BB jz 0x0028F0D5
    c.edx = R32(c.esi + 0xC0u);  // 0028F0BD mov edx, [esi+0xC0]
    if (int32_t(c.edx) >= int32_t(0x4u)) goto loc_0028F0D5;  // 0028F0C6 jnl 0x0028F0D5
    W32(c.esi + c.edx * 4 + 0xC4u, c.ecx);  // 0028F0C8 mov [esi+edx*4+0xC4], ecx
    W32(c.esi + 0xC0u, R32(c.esi + 0xC0u) + 1u);  // 0028F0CF inc [esi+0xC0]
loc_0028F0D5:
    c.ecx = R32(c.eax + 0x1Cu);  // 0028F0D5 mov ecx, [eax+0x1C]
    c.edi = c.edi + 1u;  // 0028F0D8 inc edi
    if (c.edi < c.ecx) goto loc_0028F090;  // 0028F0DB jb 0x0028F090
loc_0028F0DD:
    if (R32(c.esi + 0x48u) != 0x2u) goto loc_0028F18C;  // 0028F0E1 jnz 0x0028F18C
    c.edx = R32(c.esi + 0x8Cu);  // 0028F0E7 mov edx, [esi+0x8C]
    c.edi = R32(0x8FF5A8u);  // 0028F0ED mov edi, [0x008FF5A8]
    c.ecx = 0u;  // 0028F0F3 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0028F11E;  // 0028F0F7 jle 0x0028F11E
    c.edx = c.esi + 0x90u;  // 0028F0F9 lea edx, [esi+0x90]
loc_0028F100:
    c.ebx = R32(c.edx);  // 0028F100 mov ebx, [edx]
    W32(c.edi * 4 + 0x8FF4A8u, c.ebx);  // 0028F102 mov [edi*4+0x8FF4A8], ebx
    c.ebx = R32(c.esi + 0x8Cu);  // 0028F109 mov ebx, [esi+0x8C]
    c.edi = c.edi + 1u;  // 0028F10F inc edi
    c.ecx = c.ecx + 1u;  // 0028F110 inc ecx
    c.edx = c.edx + 0x4u;  // 0028F111 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_0028F100;  // 0028F116 jl 0x0028F100
    W32(0x8FF5A8u, c.edi);  // 0028F118 mov [0x008FF5A8], edi
loc_0028F11E:
    c.ecx = R32(c.eax + 0x1Cu);  // 0028F11E mov ecx, [eax+0x1C]
    c.ebx = 0u;  // 0028F121 xor ebx, ebx
    if (int32_t(c.ecx) == 0) goto loc_0028F18C;  // 0028F125 jbe 0x0028F18C
loc_0028F127:
    ua = c.ebx; ub = R32(c.eax + 0x1Cu);
    c.ecx = c.ebx;  // 0028F12A mov ecx, ebx
    if (ua >= ub) {  // 0028F12C jb 0x0028F130
        c.ecx = 0u;  // 0028F12E xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x20u);  // 0028F130 mov edx, [eax+0x20]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0028F133 mov ecx, [edx+ecx*4]
    c.ecx = R32(c.ecx + 0x28u);  // 0028F136 mov ecx, [ecx+0x28]
    if (int32_t(c.ecx) < 0) goto loc_0028F148;  // 0028F13B jl 0x0028F148
    if (int32_t(c.ecx) >= int32_t(0x63u)) goto loc_0028F148;  // 0028F140 jnl 0x0028F148
    c.esi = R32(c.ebp + c.ecx * 4 + 0x38u);  // 0028F142 mov esi, [ebp+ecx*4+0x38]
    goto loc_0028F14A;  // 0028F146 jmp 0x0028F14A
loc_0028F148:
    c.esi = 0u;  // 0028F148 xor esi, esi
loc_0028F14A:
    c.edx = R32(c.esi + 0x8Cu);  // 0028F14A mov edx, [esi+0x8C]
    c.ecx = 0u;  // 0028F150 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0028F17E;  // 0028F154 jle 0x0028F17E
    c.edx = c.esi + 0x90u;  // 0028F156 lea edx, [esi+0x90]
    c.esp = c.esp;  // 0028F15C lea esp, [esp]
loc_0028F160:
    c.ebp = R32(c.edx);  // 0028F160 mov ebp, [edx]
    W32(c.edi * 4 + 0x8FF4A8u, c.ebp);  // 0028F162 mov [edi*4+0x8FF4A8], ebp
    c.ebp = R32(c.esi + 0x8Cu);  // 0028F169 mov ebp, [esi+0x8C]
    c.edi = c.edi + 1u;  // 0028F16F inc edi
    c.ecx = c.ecx + 1u;  // 0028F170 inc ecx
    c.edx = c.edx + 0x4u;  // 0028F171 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_0028F160;  // 0028F176 jl 0x0028F160
    c.ebp = R32(0x95F638u);  // 0028F178 mov ebp, [0x0095F638]
loc_0028F17E:
    c.ecx = R32(c.eax + 0x1Cu);  // 0028F17E mov ecx, [eax+0x1C]
    c.ebx = c.ebx + 1u;  // 0028F181 inc ebx
    if (c.ebx < c.ecx) goto loc_0028F127;  // 0028F184 jb 0x0028F127
    W32(0x8FF5A8u, c.edi);  // 0028F186 mov [0x008FF5A8], edi
loc_0028F18C:
    c.edi = Pop(c);  // 0028F18C pop edi
    c.ebp = Pop(c);  // 0028F18D pop ebp
    c.ebx = Pop(c);  // 0028F18E pop ebx
    c.esi = Pop(c);  // 0028F18F pop esi
    c.esp = c.esp + 0x8u;  // 0028F190 add esp, 0x08
    return Ret(c);  // 0028F193 ret
}

// Stream_ParseZbb (00291610): parses a zone's ZBB block
void Stream_ParseZbb(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00291610 push ebp
    c.ebp = c.esp;  // 00291611 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00291613 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 00291616 sub esp, 0x34
    Push(c, c.ebx);  // 00291619 push ebx
    Push(c, c.esi);  // 0029161A push esi
    c.esi = R32(c.ebp + 0xCu);  // 0029161B mov esi, [ebp+0x0C]
    c.edx = R32(c.esi + 0x18u);  // 0029161E mov edx, [esi+0x18]
    c.edx = c.edx + c.esi;  // 00291621 add edx, esi
    Push(c, c.edi);  // 00291623 push edi
    Push(c, c.esi);  // 00291624 push esi
    c.ecx = c.edx;  // 00291625 mov ecx, edx
    W32(c.esi + 0x18u, c.edx);  // 00291627 mov [esi+0x18], edx
    CallAt(c, 0x00055B00, 0x0029162F);  // 0029162A call 0x00055B00
    c.eax = R32(c.ebp + 0x10u);  // 0029162F mov eax, [ebp+0x10]
    W32(c.esi + 0x40u, c.eax);  // 00291632 mov [esi+0x40], eax
    c.eax = R32(c.esi + 0x10u);  // 00291635 mov eax, [esi+0x10]
    c.ecx = 0u;  // 00291638 xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 0029163C mov [esp+0x10], ecx
    if (int32_t(ua) == 0) goto loc_002916A6;  // 00291640 jbe 0x002916A6
loc_00291642:
    ua = c.ecx; ub = R32(c.esi + 0x10u);
    c.eax = c.ecx;  // 00291645 mov eax, ecx
    if (ua >= ub) {  // 00291647 jb 0x0029164B
        c.eax = 0u;  // 00291649 xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 0029164B mov edx, [esi+0x14]
    c.eax = R32(c.edx + c.eax * 4);  // 0029164E mov eax, [edx+eax*4]
    c.edx = R32(0x95F638u);  // 00291651 mov edx, [0x0095F638]
    c.edi = R32(c.edx + 0x18u);  // 00291657 mov edi, [edx+0x18]
    ua = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0029165C mov [esp+0x18], eax
    if (ua == 0) {  // 00291660 jnz 0x00291666
        c.edx = 0u;  // 00291662 xor edx, edx
        goto loc_00291697;  // 00291664 jmp 0x00291697
    }
    c.eax = R32(c.eax + 0x20u);  // 00291666 mov eax, [eax+0x20]
    c.ecx = c.esp + 0x14u;  // 00291669 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0029166D push ecx
    c.ebx = c.edi + 0x8u;  // 0029166E lea ebx, [edi+0x08]
    W32(c.esp + 0x18u, c.eax);  // 00291671 mov [esp+0x18], eax
    CallAt(c, 0x000249A0, 0x0029167A);  // 00291675 call 0x000249A0
    if (c.eax != 0) {  // 0029167C jz 0x0029168D
        c.eax = R32(c.eax);  // 0029167E mov eax, [eax]
        if (c.eax >= R32(c.edi + 0x10u)) {  // 00291683 jb 0x00291687
            c.eax = 0u;  // 00291685 xor eax, eax
        }
        c.edx = R32(c.edi + 0x14u);  // 00291687 mov edx, [edi+0x14]
        c.eax = R32(c.edx + c.eax * 4);  // 0029168A mov eax, [edx+eax*4]
    }
    c.ecx = R32(c.esp + 0x10u);  // 0029168D mov ecx, [esp+0x10]
    c.edx = c.eax;  // 00291691 mov edx, eax
    c.eax = R32(c.esp + 0x18u);  // 00291693 mov eax, [esp+0x18]
loc_00291697:
    W32(c.eax + 0x24u, c.edx);  // 00291697 mov [eax+0x24], edx
    c.eax = R32(c.esi + 0x10u);  // 0029169A mov eax, [esi+0x10]
    c.ecx = c.ecx + 1u;  // 0029169D inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 002916A0 mov [esp+0x10], ecx
    if (ua < ub) goto loc_00291642;  // 002916A4 jb 0x00291642
loc_002916A6:
    c.eax = R32(c.esi + 0x34u);  // 002916A6 mov eax, [esi+0x34]
    c.ebx = 0u;  // 002916A9 xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x14u, c.ebx);  // 002916AD mov [esp+0x14], ebx
    if (int32_t(ua) == 0) goto loc_00291751;  // 002916B1 jbe 0x00291751
loc_002916B7:
    ua = c.ebx; ub = R32(c.esi + 0x34u);
    c.eax = c.ebx;  // 002916BA mov eax, ebx
    if (ua >= ub) {  // 002916BC jb 0x002916C0
        c.eax = 0u;  // 002916BE xor eax, eax
    }
    c.ecx = R32(c.esi + 0x38u);  // 002916C0 mov ecx, [esi+0x38]
    c.edi = R32(c.ecx + c.eax * 4);  // 002916C3 mov edi, [ecx+eax*4]
    c.eax = R32(c.edi + 0x1Cu);  // 002916C6 mov eax, [edi+0x1C]
    c.edi = c.edi + 0x1Cu;  // 002916C9 add edi, 0x1C
    c.edx = 0u;  // 002916CC xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002916D0 mov [esp+0x10], edx
    if (int32_t(ua) == 0) goto loc_00291741;  // 002916D4 jbe 0x00291741
loc_002916D6:
    ua = c.edx; ub = c.eax;
    c.ecx = c.edx;  // 002916D8 mov ecx, edx
    if (ua >= ub) {  // 002916DA jb 0x002916DE
        c.ecx = 0u;  // 002916DC xor ecx, ecx
    }
    c.eax = c.ecx + c.ecx * 2;  // 002916DE lea eax, [ecx+ecx*2]
    c.ecx = R32(c.edi + 0x4u);  // 002916E1 mov ecx, [edi+0x04]
    c.eax = c.ecx + c.eax * 4;  // 002916E4 lea eax, [ecx+eax*4]
    c.ecx = R32(0x95F638u);  // 002916E7 mov ecx, [0x0095F638]
    c.esi = R32(c.ecx + 0x18u);  // 002916ED mov esi, [ecx+0x18]
    ua = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 002916F2 mov [esp+0x1C], eax
    if (ua == 0) {  // 002916F6 jnz 0x002916FC
        c.ecx = 0u;  // 002916F8 xor ecx, ecx
        goto loc_00291730;  // 002916FA jmp 0x00291730
    }
    c.edx = R32(c.eax);  // 002916FC mov edx, [eax]
    c.eax = c.esp + 0x18u;  // 002916FE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00291702 push eax
    c.ebx = c.esi + 0x8u;  // 00291703 lea ebx, [esi+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 00291706 mov [esp+0x1C], edx
    CallAt(c, 0x000249A0, 0x0029170F);  // 0029170A call 0x000249A0
    if (c.eax != 0) {  // 00291711 jz 0x00291722
        c.eax = R32(c.eax);  // 00291713 mov eax, [eax]
        if (c.eax >= R32(c.esi + 0x10u)) {  // 00291718 jb 0x0029171C
            c.eax = 0u;  // 0029171A xor eax, eax
        }
        c.ecx = R32(c.esi + 0x14u);  // 0029171C mov ecx, [esi+0x14]
        c.eax = R32(c.ecx + c.eax * 4);  // 0029171F mov eax, [ecx+eax*4]
    }
    c.edx = R32(c.esp + 0x10u);  // 00291722 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x14u);  // 00291726 mov ebx, [esp+0x14]
    c.ecx = c.eax;  // 0029172A mov ecx, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0029172C mov eax, [esp+0x1C]
loc_00291730:
    W32(c.eax + 0x4u, c.ecx);  // 00291730 mov [eax+0x04], ecx
    c.eax = R32(c.edi);  // 00291733 mov eax, [edi]
    c.edx = c.edx + 1u;  // 00291735 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 00291738 mov [esp+0x10], edx
    if (ua < ub) goto loc_002916D6;  // 0029173C jb 0x002916D6
    c.esi = R32(c.ebp + 0xCu);  // 0029173E mov esi, [ebp+0x0C]
loc_00291741:
    c.eax = R32(c.esi + 0x34u);  // 00291741 mov eax, [esi+0x34]
    c.ebx = c.ebx + 1u;  // 00291744 inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.ebx);  // 00291747 mov [esp+0x14], ebx
    if (ua < ub) goto loc_002916B7;  // 0029174B jb 0x002916B7
loc_00291751:
    c.eax = R32(c.ebp + 0x8u);  // 00291751 mov eax, [ebp+0x08]
    c.edx = R32(c.ebp + 0x10u);  // 00291754 mov edx, [ebp+0x10]
    W32(c.eax + c.edx * 4 + 0x4u, c.esi);  // 00291757 mov [eax+edx*4+0x04], esi
    c.ecx = R32(c.eax + 0x1CCu);  // 0029175B mov ecx, [eax+0x1CC]
    if (c.ecx == 0xFFFFFFFFu) {  // 00291764 jnz 0x0029176E
        W32(c.eax + 0x1CCu, c.edx);  // 00291766 mov [eax+0x1CC], edx
        goto loc_00291798;  // 0029176C jmp 0x00291798
    }
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 0029176E mov edx, [eax+ecx*4+0x04]
    c.edx = R32(c.edx + 0x3Cu);  // 00291772 mov edx, [edx+0x3C]
    if (c.edx == 0xFFFFFFFFu) goto loc_0029178E;  // 00291778 jz 0x0029178E
    c.ebx = c.ebx;  // 0029177A lea ebx, [ebx]
loc_00291780:
    c.ecx = c.edx;  // 00291780 mov ecx, edx
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 00291782 mov edx, [eax+ecx*4+0x04]
    c.edx = R32(c.edx + 0x3Cu);  // 00291786 mov edx, [edx+0x3C]
    if (c.edx != 0xFFFFFFFFu) goto loc_00291780;  // 0029178C jnz 0x00291780
loc_0029178E:
    c.ecx = R32(c.eax + c.ecx * 4 + 0x4u);  // 0029178E mov ecx, [eax+ecx*4+0x04]
    c.edx = R32(c.ebp + 0x10u);  // 00291792 mov edx, [ebp+0x10]
    W32(c.ecx + 0x3Cu, c.edx);  // 00291795 mov [ecx+0x3C], edx
loc_00291798:
    W32(c.eax + 0x1D0u, R32(c.eax + 0x1D0u) + 1u);  // 00291798 inc [eax+0x1D0]
    c.ecx = R32(c.esi + 0x24u);  // 0029179E mov ecx, [esi+0x24]
    W32(c.eax + 0x1C0u, c.ecx);  // 002917A1 mov [eax+0x1C0], ecx
    { uint32_t ea = (uint32_t)(c.esi + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002917A7 movups xmm0, [esi+0x28]
    Push(c, 0x0u);  // 002917AB push 0x00
    { uint32_t ea = (uint32_t)(c.eax + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002917AD movups [eax+0x1A0], xmm0
    c.ecx = R32(c.esi + 0x24u);  // 002917B4 mov ecx, [esi+0x24]
    { uint32_t ea = (uint32_t)(c.esi + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002917B7 movups xmm0, [esi+0x28]
    c.edx = c.esp + 0x24u;  // 002917BB lea edx, [esp+0x24]
    Push(c, c.edx);  // 002917BF push edx
    Push(c, c.ecx);  // 002917C0 push ecx
    Push(c, c.eax);  // 002917C1 push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002917C2 movaps [esp+0x30], xmm0
    CallAt(c, 0x002914F0, 0x002917CC);  // 002917C7 call 0x002914F0
    Push(c, 0x8330C0u);  // 002917CC push 0x8330C0
    c.ecx = c.esp + 0x24u;  // 002917D1 lea ecx, [esp+0x24]
    CallAt(c, 0x00011060, 0x002917DA);  // 002917D5 call 0x00011060
    c.edx = R32(0x95F638u);  // 002917DA mov edx, [0x0095F638]
    c.ecx = R32(c.edx + 0x368u);  // 002917E0 mov ecx, [edx+0x368]
    if (c.ecx != 0) {  // 002917E8 jz 0x002917EE
        c.eax = R32(c.ecx);  // 002917EA mov eax, [ecx]
        goto loc_002917F0;  // 002917EC jmp 0x002917F0
    }
    c.eax = 0u;  // 002917EE xor eax, eax
loc_002917F0:
    c.edx = c.edx + 0x36Cu;  // 002917F0 add edx, 0x36C
    if (c.ecx == c.edx) goto loc_00291810;  // 002917F8 jz 0x00291810
    if (c.eax == 0) goto loc_00291810;  // 002917FC jz 0x00291810
    c.edx = 0x2u;  // 002917FE mov edx, 0x02
loc_00291803:
    if (R32(c.ecx + 0x48u) == c.edx) goto loc_0029183D;  // 00291806 jz 0x0029183D
    c.ecx = c.eax;  // 00291808 mov ecx, eax
    c.eax = R32(c.eax);  // 0029180A mov eax, [eax]
    if (c.eax != 0) goto loc_00291803;  // 0029180E jnz 0x00291803
loc_00291810:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00291810 or ecx, 0xFFFFFFFF
loc_00291813:
    c.eax = R32(0x95F630u);  // 00291813 mov eax, [0x0095F630]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00291818 mov byte ptr [esp+0x1C], 0x00
    c.edx = R32(c.esp + 0x1Cu);  // 0029181D mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00291821 push edx
    Push(c, c.ecx);  // 00291822 push ecx
    Push(c, c.eax);  // 00291823 push eax
    SetLow8(c.eax, 0u);  // 00291824 xor al, al
    c.ecx = c.esp + 0x2Cu;  // 00291826 lea ecx, [esp+0x2C]
    CallAt(c, 0x002904B0, 0x0029182F);  // 0029182A call 0x002904B0
    c.edi = Pop(c);  // 0029182F pop edi
    c.esi = Pop(c);  // 00291830 pop esi
    W32(0x988CE0u, c.eax);  // 00291831 mov [0x00988CE0], eax
    c.ebx = Pop(c);  // 00291836 pop ebx
    c.esp = c.ebp;  // 00291837 mov esp, ebp
    c.ebp = Pop(c);  // 00291839 pop ebp
    return Ret(c, 0xC);  // 0029183A ret 0x0C
loc_0029183D:
    c.ecx = R32(c.ecx + 0x74u);  // 0029183D mov ecx, [ecx+0x74]
    goto loc_00291813;  // 00291840 jmp 0x00291813
}

// Stream_BeginZoneLoad (00291B00): starts the load of a stream zone
void Stream_BeginZoneLoad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1C0u;  // 00291B00 sub esp, 0x1C0
    Push(c, c.ebx);  // 00291B06 push ebx
    Push(c, c.ebp);  // 00291B07 push ebp
    Push(c, c.esi);  // 00291B08 push esi
    c.ebx = 0u;  // 00291B09 xor ebx, ebx
    Push(c, c.edi);  // 00291B0B push edi
    W32(c.esp + 0x4Cu, c.ebx);  // 00291B0C mov [esp+0x4C], ebx
    c.eax = c.esp + 0x50u;  // 00291B10 lea eax, [esp+0x50]
    c.ecx = 0x20u;  // 00291B14 mov ecx, 0x20
    c.esp = c.esp;  // 00291B19 lea esp, [esp]
loc_00291B20:
    W32(c.eax, c.ebx);  // 00291B20 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 00291B22 mov [eax+0x04], ebx
    c.eax = c.eax + 0x8u;  // 00291B25 add eax, 0x08
    c.ecx = c.ecx - 1u;  // 00291B28 dec ecx
    if (c.ecx != 0) goto loc_00291B20;  // 00291B29 jnz 0x00291B20
    c.esi = R32(c.esp + 0x1D4u);  // 00291B2B mov esi, [esp+0x1D4]
    c.ecx = R32(c.esi + 0x7Cu);  // 00291B32 mov ecx, [esi+0x7C]
    W32(c.esi + 0x80u, 0xFFFFFFFFu);  // 00291B35 mov dword ptr [esi+0x80], 0xFFFFFFFF
    c.edx = R32(c.ecx + 0xCu);  // 00291B3F mov edx, [ecx+0x0C]
    c.eax = 0u;  // 00291B42 xor eax, eax
    if (c.edx <= c.ebx) goto loc_00291B6D;  // 00291B46 jbe 0x00291B6D
    c.edx = 0u;  // 00291B48 xor edx, edx
    c.ebx = c.ebx;  // 00291B4A lea ebx, [ebx]
loc_00291B50:
    c.edi = R32(c.ecx + 0x8u);  // 00291B50 mov edi, [ecx+0x08]
    if (uint32_t(R8(c.edx + c.edi * 1)) == 0x0u) {  // 00291B57 jnz 0x00291B5F
        W32(c.esi + 0x80u, c.eax);  // 00291B59 mov [esi+0x80], eax
    }
    c.edi = R32(c.esi + 0x7Cu);  // 00291B5F mov edi, [esi+0x7C]
    c.ebp = R32(c.edi + 0xCu);  // 00291B62 mov ebp, [edi+0x0C]
    c.eax = c.eax + 1u;  // 00291B65 inc eax
    c.edx = c.edx + 0x18u;  // 00291B66 add edx, 0x18
    if (c.eax < c.ebp) goto loc_00291B50;  // 00291B6B jb 0x00291B50
loc_00291B6D:
    c.eax = R32(c.esi + 0x80u);  // 00291B6D mov eax, [esi+0x80]
    if (c.eax == 0xFFFFFFFFu) goto loc_00291E98;  // 00291B76 jz 0x00291E98
    c.ecx = R32(c.ecx + 0x8u);  // 00291B7C mov ecx, [ecx+0x08]
    c.eax = c.eax + c.eax * 2;  // 00291B7F lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 8;  // 00291B82 lea edx, [ecx+eax*8]
    W32(c.esp + 0x14u, c.edx);  // 00291B85 mov [esp+0x14], edx
    c.ecx = c.esi + 0x54u;  // 00291B89 lea ecx, [esi+0x54]
    c.eax = 0u;  // 00291B8C xor eax, eax
    c.edi = c.edi;  // 00291B8E mov edi, edi
loc_00291B90:
    if (R32(c.ecx + c.eax * 4) != c.ebx) goto loc_00291BAF;  // 00291B93 jnz 0x00291BAF
    c.eax = c.eax + 1u;  // 00291B95 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00291B90;  // 00291B99 jl 0x00291B90
    c.eax = 0u;  // 00291B9B xor eax, eax
    c.ecx = c.ecx + 0x8u;  // 00291B9D add ecx, 0x08
loc_00291BA0:
    if (R32(c.ecx) != c.ebx) goto loc_00291BAF;  // 00291BA2 jnz 0x00291BAF
    c.eax = c.eax + 1u;  // 00291BA4 inc eax
    c.ecx = c.ecx + 0x4u;  // 00291BA5 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00291BA0;  // 00291BAB jl 0x00291BA0
    goto loc_00291C26;  // 00291BAD jmp 0x00291C26
loc_00291BAF:
    c.ecx = R32(0x95F62Cu);  // 00291BAF mov ecx, [0x0095F62C]
    c.ebp = c.esi + 0x54u;  // 00291BB5 lea ebp, [esi+0x54]
    c.edi = c.ebp;  // 00291BB8 mov edi, ebp
    CallAt(c, 0x0028D480, 0x00291BBF);  // 00291BBA call 0x0028D480
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 00291BC1 mov [esp+0x10], eax
    if (int32_t(ua) <= 0) goto loc_00291C24;  // 00291BC5 jle 0x00291C24
    goto loc_00291BD0;  // 00291BC7 jmp 0x00291BD0
loc_00291BD0:
    c.ecx = R32(0x95F62Cu);  // 00291BD0 mov ecx, [0x0095F62C]
    Push(c, c.ebx);  // 00291BD6 push ebx
    c.eax = c.esp + 0x20u;  // 00291BD7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00291BDB push eax
    Push(c, c.ecx);  // 00291BDC push ecx
    c.edi = c.ebp;  // 00291BDD mov edi, ebp
    CallAt(c, 0x0028D390, 0x00291BE4);  // 00291BDF call 0x0028D390
    c.edi = R32(c.esp + 0x1Cu);  // 00291BE4 mov edi, [esp+0x1C]
    if (c.edi == 0) {  // 00291BEA jnz 0x00291BF1
        CallAt(c, 0x00042460, 0x00291BF1);  // 00291BEC call 0x00042460
    }
    c.eax = R32(c.esp + 0x20u);  // 00291BF1 mov eax, [esp+0x20]
    if (c.eax == 0) {  // 00291BF7 jnz 0x00291BFE
        CallAt(c, 0x00042460, 0x00291BFE);  // 00291BF9 call 0x00042460
    }
    c.eax = R32(c.esp + 0x4Cu);  // 00291BFE mov eax, [esp+0x4C]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 00291C05 jnl 0x00291C1B
        W32(c.esp + c.eax * 8 + 0x50u, c.edi);  // 00291C07 mov [esp+eax*8+0x50], edi
        c.edx = R32(c.esp + 0x4Cu);  // 00291C0B mov edx, [esp+0x4C]
        c.eax = R32(c.esp + 0x20u);  // 00291C0F mov eax, [esp+0x20]
        W32(c.esp + c.edx * 8 + 0x54u, c.eax);  // 00291C13 mov [esp+edx*8+0x54], eax
        W32(c.esp + 0x4Cu, R32(c.esp + 0x4Cu) + 1u);  // 00291C17 inc [esp+0x4C]
    }
    c.eax = R32(c.esp + 0x10u);  // 00291C1B mov eax, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 00291C1F inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00291BD0;  // 00291C22 jl 0x00291BD0
loc_00291C24:
    c.ebx = 0u;  // 00291C24 xor ebx, ebx
loc_00291C26:
    c.ecx = R32(c.esp + 0x14u);  // 00291C26 mov ecx, [esp+0x14]
    c.edi = 0u;  // 00291C2A xor edi, edi
    ua = uint32_t(R16(c.ecx + 0xCu)); ub = (c.ebx & 0xFFFF);
    W32(c.esp + 0x10u, c.edi);  // 00291C30 mov [esp+0x10], edi
    if (ua <= ub) goto loc_00291E1F;  // 00291C34 jbe 0x00291E1F
    W32(c.esp + 0x18u, c.ebx);  // 00291C3A mov [esp+0x18], ebx
    c.edi = c.edi;  // 00291C3E mov edi, edi
loc_00291C40:
    c.edx = R32(c.esp + 0x14u);  // 00291C40 mov edx, [esp+0x14]
    c.ebx = R32(c.esp + 0x18u);  // 00291C44 mov ebx, [esp+0x18]
    c.ebp = R32(c.edx + 0x10u);  // 00291C48 mov ebp, [edx+0x10]
    c.eax = R32(c.ebp + c.ebx * 1 + 0xCu);  // 00291C4B mov eax, [ebp+ebx*1+0x0C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00291C4F mov ecx, [esp+0x4C]
    c.ebp = c.ebp + c.ebx;  // 00291C53 add ebp, ebx
    SetLow8(c.ebx, uint32_t(R8(c.ebp + 0xCu)));  // 00291C55 mov bl, byte ptr [ebp+0x0C]
    c.eax = c.eax >> 1u;  // 00291C58 shr eax, 0x01
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 00291C5A and bl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00291C5D and al, 0x01
    if (int32_t(c.edi) < int32_t(c.ecx)) {  // 00291C61 jnl 0x00291C71
        c.ecx = R32(c.esp + c.edi * 8 + 0x50u);  // 00291C63 mov ecx, [esp+edi*8+0x50]
        c.edx = R32(c.esp + c.edi * 8 + 0x54u);  // 00291C67 mov edx, [esp+edi*8+0x54]
        W32(c.ebp + 0x14u, c.ecx);  // 00291C6B mov [ebp+0x14], ecx
        W32(c.ebp + 0x18u, c.edx);  // 00291C6E mov [ebp+0x18], edx
    }
    c.edx = 0u;  // 00291C71 xor edx, edx
loc_00291C73:
    ua = R32(c.esi + c.edx * 4 + 0x54u); ub = 0x0u;
    c.ecx = c.esi + 0x54u;  // 00291C78 lea ecx, [esi+0x54]
    if (ua != ub) goto loc_00291C98;  // 00291C7B jnz 0x00291C98
    c.edx = c.edx + 1u;  // 00291C7D inc edx
    if (int32_t(c.edx) < int32_t(0x2u)) goto loc_00291C73;  // 00291C81 jl 0x00291C73
    c.edx = 0u;  // 00291C83 xor edx, edx
    c.ecx = c.ecx + 0x8u;  // 00291C85 add ecx, 0x08
loc_00291C88:
    if (R32(c.ecx) != 0x0u) goto loc_00291C98;  // 00291C8B jnz 0x00291C98
    c.edx = c.edx + 1u;  // 00291C8D inc edx
    c.ecx = c.ecx + 0x4u;  // 00291C8E add ecx, 0x04
    if (int32_t(c.edx) < int32_t(0x2u)) goto loc_00291C88;  // 00291C94 jl 0x00291C88
    goto loc_00291CA0;  // 00291C96 jmp 0x00291CA0
loc_00291C98:
    if ((c.ebx & 0xFF) == 0) goto loc_00291DFC;  // 00291C9A jz 0x00291DFC
loc_00291CA0:
    c.esi = 0u;  // 00291CA0 xor esi, esi
    if ((c.eax & 0xFF) != 0) {  // 00291CA4 jz 0x00291CFF
        c.edi = R32(c.ebp + 0x4u);  // 00291CA6 mov edi, [ebp+0x04]
        if (c.edi == 0) {  // 00291CAB jnz 0x00291CB4
            c.eax = 0u;  // 00291CAD xor eax, eax
            goto loc_00291DEB;  // 00291CAF jmp 0x00291DEB
        }
        Push(c, 0x0u);  // 00291CB4 push 0x00
        CallAt(c, 0x00042AC0, 0x00291CBB);  // 00291CB6 call 0x00042AC0
        Push(c, c.edi);  // 00291CBB push edi
        Push(c, 0x1000u);  // 00291CBC push 0x1000
        W32(c.esp + 0x28u, c.eax);  // 00291CC1 mov [esp+0x28], eax
        CallAt(c, 0x00042C50, 0x00291CCA);  // 00291CC5 call 0x00042C50
        c.ebx = c.eax;  // 00291CCA mov ebx, eax
        c.eax = R32(c.esp + 0x28u);  // 00291CCC mov eax, [esp+0x28]
        Push(c, c.eax);  // 00291CD0 push eax
        CallAt(c, 0x00042CA0, 0x00291CD6);  // 00291CD1 call 0x00042CA0
        c.esp = c.esp + 0x10u;  // 00291CD6 add esp, 0x10
        if (c.ebx == 0) {  // 00291CDB jnz 0x00291CF8
            Push(c, c.edi);  // 00291CDD push edi
            c.ecx = c.esp + 0x154u;  // 00291CDE lea ecx, [esp+0x154]
            Push(c, 0x83844Cu);  // 00291CE5 push 0x83844C
            Push(c, c.ecx);  // 00291CEA push ecx
            CallAt(c, 0x001EE901, 0x00291CF0);  // 00291CEB call 0x001EE901
            c.esp = c.esp + 0xCu;  // 00291CF0 add esp, 0x0C
            CallAt(c, 0x00042460, 0x00291CF8);  // 00291CF3 call 0x00042460
        }
        c.eax = c.ebx;  // 00291CF8 mov eax, ebx
        goto loc_00291DEB;  // 00291CFA jmp 0x00291DEB
    }
    if ((c.ebx & 0xFF) == 0) goto loc_00291DD1;  // 00291D01 jz 0x00291DD1
    c.eax = R32(0x95F62Cu);  // 00291D07 mov eax, [0x0095F62C]
    c.edx = R32(c.ebp + 0x4u);  // 00291D0C mov edx, [ebp+0x04]
    if (c.edx >= R32(c.eax + 0x14u)) goto loc_00291DD1;  // 00291D12 jnb 0x00291DD1
    LoadSS(c, 0, R32(0x83EB20u));  // 00291D18 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp - 0x10u;  // 00291D20 sub esp, 0x10
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00291D23 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00291D29 mov edx, [esp+0x34]
    c.ecx = c.esp;  // 00291D2D mov ecx, esp
    W32(c.ecx, c.edx);  // 00291D2F mov [ecx], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00291D31 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 00291D37 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.edx);  // 00291D3B mov [ecx+0x04], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00291D3E movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 00291D44 mov edx, [esp+0x3C]
    c.xmm[0] = X86Xmm{};  // 00291D48 xorps xmm0, xmm0
    W32(c.ecx + 0x8u, c.edx);  // 00291D4B mov [ecx+0x08], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00291D4E movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 00291D54 mov edx, [esp+0x40]
    W32(c.ecx + 0xCu, c.edx);  // 00291D58 mov [ecx+0x0C], edx
    c.ecx = c.esp + 0x4Cu;  // 00291D5B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00291D5F push ecx
    CallAt(c, 0x0028D5E0, 0x00291D65);  // 00291D60 call 0x0028D5E0
    c.esi = R32(c.eax);  // 00291D65 mov esi, [eax]
    c.ecx = R32(c.esp + 0x1D4u);  // 00291D67 mov ecx, [esp+0x1D4]
    c.ecx = c.ecx + 0x64u;  // 00291D6E add ecx, 0x64
    c.edx = c.ecx;  // 00291D71 mov edx, ecx
    W32(c.edx, c.esi);  // 00291D73 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00291D75 mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00291D78 mov [edx+0x04], esi
    c.esi = R32(c.eax + 0x8u);  // 00291D7B mov esi, [eax+0x08]
    W32(c.edx + 0x8u, c.esi);  // 00291D7E mov [edx+0x08], esi
    c.eax = R32(c.eax + 0xCu);  // 00291D81 mov eax, [eax+0x0C]
    W32(c.edx + 0xCu, c.eax);  // 00291D84 mov [edx+0x0C], eax
    c.eax = 0u;  // 00291D87 xor eax, eax
    c.esp = c.esp;  // 00291D89 lea esp, [esp]
loc_00291D90:
    if (R32(c.ecx + c.eax * 4) != 0x0u) goto loc_00291DB1;  // 00291D94 jnz 0x00291DB1
    c.eax = c.eax + 1u;  // 00291D96 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00291D90;  // 00291D9A jl 0x00291D90
    c.eax = 0u;  // 00291D9C xor eax, eax
    c.edx = c.ecx + 0x8u;  // 00291D9E lea edx, [ecx+0x08]
loc_00291DA1:
    if (R32(c.edx) != 0x0u) goto loc_00291DB1;  // 00291DA4 jnz 0x00291DB1
    c.eax = c.eax + 1u;  // 00291DA6 inc eax
    c.edx = c.edx + 0x4u;  // 00291DA7 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00291DA1;  // 00291DAD jl 0x00291DA1
    goto loc_00291DD1;  // 00291DAF jmp 0x00291DD1
loc_00291DB1:
    c.eax = R32(0x95F62Cu);  // 00291DB1 mov eax, [0x0095F62C]
    Push(c, 0x0u);  // 00291DB6 push 0x00
    c.edx = c.esp + 0x38u;  // 00291DB8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00291DBC push edx
    Push(c, c.eax);  // 00291DBD push eax
    c.edi = c.ecx;  // 00291DBE mov edi, ecx
    CallAt(c, 0x0028D390, 0x00291DC5);  // 00291DC0 call 0x0028D390
    c.eax = R32(c.esp + 0x34u);  // 00291DC5 mov eax, [esp+0x34]
    ua = c.eax;
    c.esi = R32(c.esp + 0x38u);  // 00291DCB mov esi, [esp+0x38]
    if (ua != 0) goto loc_00291DEB;  // 00291DCF jnz 0x00291DEB
loc_00291DD1:
    c.esi = R32(c.ebp + 0x4u);  // 00291DD1 mov esi, [ebp+0x04]
    c.esi = c.esi + 0x7FFFu;  // 00291DD4 add esi, 0x7FFF
    c.esi = c.esi & 0xFFFF8000u;  // 00291DDA and esi, 0xFFFF8000
    c.ebx = c.esi;  // 00291DE0 mov ebx, esi
    CallAt(c, 0x0028BEB0, 0x00291DE7);  // 00291DE2 call 0x0028BEB0
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) | 0x8u);  // 00291DE7 or dword ptr [ebp+0x0C], 0x08
loc_00291DEB:
    c.edi = R32(c.esp + 0x10u);  // 00291DEB mov edi, [esp+0x10]
    W32(c.ebp + 0x18u, c.esi);  // 00291DEF mov [ebp+0x18], esi
    c.esi = R32(c.esp + 0x1D4u);  // 00291DF2 mov esi, [esp+0x1D4]
    W32(c.ebp + 0x14u, c.eax);  // 00291DF9 mov [ebp+0x14], eax
loc_00291DFC:
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) + 0x1Cu);  // 00291DFC add dword ptr [esp+0x18], 0x1C
    c.ecx = R32(c.esp + 0x14u);  // 00291E01 mov ecx, [esp+0x14]
    W32(c.ebp + 0x10u, 0xFFFFFFFFu);  // 00291E05 mov dword ptr [ebp+0x10], 0xFFFFFFFF
    c.edx = uint32_t(R16(c.ecx + 0xCu));  // 00291E0C movzx edx, word ptr [ecx+0x0C]
    c.edi = c.edi + 1u;  // 00291E10 inc edi
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.edi);  // 00291E13 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00291C40;  // 00291E17 jl 0x00291C40
    c.ebx = 0u;  // 00291E1D xor ebx, ebx
loc_00291E1F:
    c.edi = c.esi;  // 00291E1F mov edi, esi
    W32(c.esi + 0xE0u, 0x2u);  // 00291E21 mov dword ptr [esi+0xE0], 0x02
    CallAt(c, 0x00291960, 0x00291E30);  // 00291E2B call 0x00291960
    c.eax = R32(c.esi + 0x80u);  // 00291E30 mov eax, [esi+0x80]
    c.ecx = R32(c.esi + 0x7Cu);  // 00291E36 mov ecx, [esi+0x7C]
    W32(c.esi + 0xD4u, c.ebx);  // 00291E39 mov [esi+0xD4], ebx
    c.edx = R32(c.ecx + 0x8u);  // 00291E3F mov edx, [ecx+0x08]
    c.eax = c.eax + c.eax * 2;  // 00291E42 lea eax, [eax+eax*2]
    c.eax = c.eax << 3u;  // 00291E45 shl eax, 0x03
    if (uint32_t(R16(c.eax + c.edx * 1 + 0xEu)) == (c.ebx & 0xFFFF)) {  // 00291E4D jnz 0x00291E73
        c.eax = c.esi;  // 00291E4F mov eax, esi
        W32(c.esi + 0xE0u, 0x3u);  // 00291E51 mov dword ptr [esi+0xE0], 0x03
        W32(c.esi + 0xD8u, c.ebx);  // 00291E5B mov [esi+0xD8], ebx
        CallAt(c, 0x0028EF90, 0x00291E66);  // 00291E61 call 0x0028EF90
        c.edi = Pop(c);  // 00291E66 pop edi
        c.esi = Pop(c);  // 00291E67 pop esi
        c.ebp = Pop(c);  // 00291E68 pop ebp
        c.ebx = Pop(c);  // 00291E69 pop ebx
        c.esp = c.esp + 0x1C0u;  // 00291E6A add esp, 0x1C0
        return Ret(c, 0x4);  // 00291E70 ret 0x04
    }
    c.ecx = R32(c.ecx + 0x8u);  // 00291E73 mov ecx, [ecx+0x08]
    c.eax = c.eax + c.ecx;  // 00291E76 add eax, ecx
    c.ecx = R32(c.eax + 0x14u);  // 00291E78 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx + 0xCu);  // 00291E7B mov edx, [ecx+0x0C]
    c.eax = R32(c.eax + 0x10u);  // 00291E7E mov eax, [eax+0x10]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 00291E81 imul edx, edx, 0x1C
    c.edx = R32(c.edx + c.eax * 1 + 0x14u);  // 00291E84 mov edx, [edx+eax*1+0x14]
    c.edx = c.edx + R32(c.ecx + 0x10u);  // 00291E88 add edx, [ecx+0x10]
    c.eax = c.esi;  // 00291E8B mov eax, esi
    W32(c.esi + 0xD8u, c.edx);  // 00291E8D mov [esi+0xD8], edx
    CallAt(c, 0x0028EF90, 0x00291E98);  // 00291E93 call 0x0028EF90
loc_00291E98:
    c.edi = Pop(c);  // 00291E98 pop edi
    c.esi = Pop(c);  // 00291E99 pop esi
    c.ebp = Pop(c);  // 00291E9A pop ebp
    c.ebx = Pop(c);  // 00291E9B pop ebx
    c.esp = c.esp + 0x1C0u;  // 00291E9C add esp, 0x1C0
    return Ret(c, 0x4);  // 00291EA2 ret 0x04
}

// Stream_Update (00292C20): per-frame update of the stream system
void Stream_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00292C20;
loc_00291400:
    Push(c, c.ebx);  // 00291400 push ebx
    Push(c, c.esi);  // 00291401 push esi
    Push(c, c.edi);  // 00291402 push edi
    c.edi = c.eax;  // 00291403 mov edi, eax
    c.eax = R32(c.edi + 0x18u);  // 00291405 mov eax, [edi+0x18]
    SetLow8(c.ebx, 0u);  // 00291408 xor bl, bl
    if (c.eax == 0) goto loc_0029146E;  // 0029140C jz 0x0029146E
    if (int32_t(R32(c.edi + 0x364u)) <= int32_t(0x2u)) goto loc_0029146E;  // 00291415 jle 0x0029146E
    c.ebx = c.edi;  // 00291417 mov ebx, edi
    CallAt(c, 0x0028E460, 0x0029141E);  // 00291419 call 0x0028E460
    c.esi = c.eax;  // 0029141E mov esi, eax
    if (c.esi != 0) {  // 00291422 jz 0x00291430
        c.ecx = c.esi;  // 00291424 mov ecx, esi
        CallAt(c, 0x0028C870, 0x0029142B);  // 00291426 call 0x0028C870
        c.xmm[4] = c.xmm[0];  // 0029142B movaps xmm4, xmm0
        goto loc_00291438;  // 0029142E jmp 0x00291438
    }
    LoadSS(c, 4, R32(0x82EED0u));  // 00291430 movss xmm4, dword ptr [0x0082EED0]
loc_00291438:
    c.ecx = R32(c.edi + 0x24u);  // 00291438 mov ecx, [edi+0x24]
    if (c.ecx == 0) {  // 0029143D jnz 0x00291445
        c.ecx = R32(c.edi + 0x354u);  // 0029143F mov ecx, [edi+0x354]
    }
    CallAt(c, 0x0028C870, 0x0029144A);  // 00291445 call 0x0028C870
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 0029144D jbe 0x00291453
        SetLow8(c.ebx, 0x1u);  // 0029144F mov bl, 0x01
        goto loc_00291455;  // 00291451 jmp 0x00291455
    }
    SetLow8(c.ebx, 0u);  // 00291453 xor bl, bl
loc_00291455:
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[0].f[0], F(0x83EAFCu)));  // 0029145C lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00291460 jp 0x00291464
        SetLow8(c.ebx, 0u);  // 00291462 xor bl, bl
    }
    if (c.esi != R32(c.edi + 0x354u)) goto loc_0029146E;  // 0029146A jnz 0x0029146E
    SetLow8(c.ebx, 0u);  // 0029146C xor bl, bl
loc_0029146E:
    c.eax = R32(c.edi + 0x20u);  // 0029146E mov eax, [edi+0x20]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(c.edi + c.eax * 4 + 0x38u);  // 00291474 mov ecx, [edi+eax*4+0x38]
    if (ua == ub) goto loc_0029148F;  // 00291478 jz 0x0029148F
    c.eax = c.ecx;  // 0029147A mov eax, ecx
    if (c.eax == 0) goto loc_0029148F;  // 0029147E jz 0x0029148F
    c.esi = R32(c.eax + 0xDCu);  // 00291480 mov esi, [eax+0xDC]
    SetLow8(c.eax, (c.esi == 0) ? 1u : 0u);  // 00291488 setz al
    if ((c.eax & 0xFF) != 0) goto loc_0029149C;  // 0029148D jnz 0x0029149C
loc_0029148F:
    if ((c.ebx & 0xFF) == 0) goto loc_002914E4;  // 00291491 jz 0x002914E4
    if (R32(c.ecx + 0xE0u) != 0x2u) goto loc_002914E4;  // 0029149A jnz 0x002914E4
loc_0029149C:
    c.eax = R32(c.edi + 0x354u);  // 0029149C mov eax, [edi+0x354]
    c.esi = 0u;  // 002914A2 xor esi, esi
    if (c.eax != c.esi) {  // 002914A6 jz 0x002914B0
        Push(c, c.eax);  // 002914A8 push eax
        c.ecx = c.edi;  // 002914A9 mov ecx, edi
        CallAt(c, 0x0028C7D0, 0x002914B0);  // 002914AB call 0x0028C7D0
    }
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.edi + 0x20u);  // 002914B2 mov eax, [edi+0x20]
    if (ua != 0) {  // 002914B5 jz 0x002914C0
        CallAt(c, 0x00291280, 0x002914BC);  // 002914B7 call 0x00291280
        c.edi = Pop(c);  // 002914BC pop edi
        c.esi = Pop(c);  // 002914BD pop esi
        c.ebx = Pop(c);  // 002914BE pop ebx
        return Ret(c);  // 002914BF ret
    }
    c.ecx = R32(0x95F640u);  // 002914C0 mov ecx, [0x0095F640]
    Push(c, c.eax);  // 002914C6 push eax
    Push(c, c.ecx);  // 002914C7 push ecx
    W32(c.edi + 0x354u, c.esi);  // 002914C8 mov [edi+0x354], esi
    CallAt(c, 0x00291090, 0x002914D3);  // 002914CE call 0x00291090
    W32(c.edi + 0x10u, 0x2u);  // 002914D3 mov dword ptr [edi+0x10], 0x02
    W32(c.edi + 0x20u, 0xFFFFFFFFu);  // 002914DA mov dword ptr [edi+0x20], 0xFFFFFFFF
    W32(c.edi + 0x24u, c.esi);  // 002914E1 mov [edi+0x24], esi
loc_002914E4:
    c.edi = Pop(c);  // 002914E4 pop edi
    c.esi = Pop(c);  // 002914E5 pop esi
    c.ebx = Pop(c);  // 002914E6 pop ebx
    return Ret(c);  // 002914E7 ret
loc_002922D0:
    c.ecx = R32(0x8D9D38u);  // 002922D0 mov ecx, [0x008D9D38]
    c.esp = c.esp - 0x24u;  // 002922D6 sub esp, 0x24
    Push(c, c.ebx);  // 002922D9 push ebx
    Push(c, c.ebp);  // 002922DA push ebp
    Push(c, c.esi);  // 002922DB push esi
    Push(c, c.edi);  // 002922DC push edi
    c.edi = c.eax;  // 002922DD mov edi, eax
    c.ecx = c.ecx + 1u;  // 002922DF inc ecx
    c.ebx = c.edi;  // 002922E0 mov ebx, edi
    W32(0x8D9D38u, c.ecx);  // 002922E2 mov [0x008D9D38], ecx
    CallAt(c, 0x0028E460, 0x002922ED);  // 002922E8 call 0x0028E460
    c.esi = c.eax;  // 002922ED mov esi, eax
    c.eax = c.edi;  // 002922EF mov eax, edi
    CallAt(c, 0x0028E3E0, 0x002922F6);  // 002922F1 call 0x0028E3E0
    c.ebx = c.eax;  // 002922F6 mov ebx, eax
    if (c.ebx != 0) {  // 002922FA jz 0x00292308
        c.ecx = c.ebx;  // 002922FC mov ecx, ebx
        CallAt(c, 0x0028C870, 0x00292303);  // 002922FE call 0x0028C870
        c.xmm[4] = c.xmm[0];  // 00292303 movaps xmm4, xmm0
        goto loc_00292310;  // 00292306 jmp 0x00292310
    }
    LoadSS(c, 4, R32(0x82EED0u));  // 00292308 movss xmm4, dword ptr [0x0082EED0]
loc_00292310:
    if (c.esi != 0) {  // 00292312 jz 0x00292320
        c.ecx = c.esi;  // 00292314 mov ecx, esi
        CallAt(c, 0x0028C870, 0x0029231B);  // 00292316 call 0x0028C870
        c.xmm[3] = c.xmm[0];  // 0029231B movaps xmm3, xmm0
        goto loc_00292328;  // 0029231E jmp 0x00292328
    }
    LoadSS(c, 3, R32(0x82EED0u));  // 00292320 movss xmm3, dword ptr [0x0082EED0]
loc_00292328:
    ua = c.ebx;
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0029232A mov byte ptr [esp+0x13], 0x00
    if (ua == 0) goto loc_00292345;  // 0029232F jz 0x00292345
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[4].f[0], F(0x82EED0u)));  // 00292338 lahf
    if (EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00292345;  // 0029233C jp 0x00292345
    SetLow8(c.eax, 0x1u);  // 0029233E mov al, 0x01
    goto loc_002923DB;  // 00292340 jmp 0x002923DB
loc_00292345:
    W32(c.edi + 0x358u, c.esi);  // 00292345 mov [edi+0x358], esi
    SetHigh8(c.eax, LahfOf_a3r10(c.xmm[3].f[0], F(0x82EED0u)));  // 00292352 lahf
    if (!EvenParity_a3r10(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0029240B;  // 00292356 jnp 0x0029240B
    c.ebp = c.esi + 0xCu;  // 0029235C lea ebp, [esi+0x0C]
    c.eax = c.ebp;  // 0029235F mov eax, ebp
    c.ecx = R32(c.eax);  // 00292361 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00292363 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00292366 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0029236A mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.edx);  // 0029236D mov [esp+0x18], edx
    c.edx = R32(c.eax + 0xCu);  // 00292371 mov edx, [eax+0x0C]
    c.eax = c.esp + 0x24u;  // 00292374 lea eax, [esp+0x24]
    W32(c.esp + 0x20u, c.edx);  // 00292378 mov [esp+0x20], edx
    c.edx = R32(0x95F62Cu);  // 0029237C mov edx, [0x0095F62C]
    Push(c, c.eax);  // 00292382 push eax
    W32(c.esp + 0x20u, c.ecx);  // 00292383 mov [esp+0x20], ecx
    CallAt(c, 0x0028D150, 0x0029238C);  // 00292387 call 0x0028D150
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029238C movss xmm0, dword ptr [esp+0x18]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x4u))) {  // 00292396 jnbe 0x002923D7
        W32(c.edi + 0x354u, c.esi);  // 00292398 mov [edi+0x354], esi
        c.edx = R32(c.ebp);  // 0029239E mov edx, [ebp]
        c.eax = R32(c.esi + 0x8u);  // 002923A1 mov eax, [esi+0x08]
        c.esp = c.esp - 0x10u;  // 002923A4 sub esp, 0x10
        c.ecx = c.esp;  // 002923A7 mov ecx, esp
        W32(c.ecx, c.edx);  // 002923A9 mov [ecx], edx
        c.edx = R32(c.ebp + 0x4u);  // 002923AB mov edx, [ebp+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002923AE mov [ecx+0x04], edx
        c.edx = R32(c.ebp + 0x8u);  // 002923B1 mov edx, [ebp+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 002923B4 mov [ecx+0x08], edx
        c.edx = R32(c.ebp + 0xCu);  // 002923B7 mov edx, [ebp+0x0C]
        W32(c.ecx + 0xCu, c.edx);  // 002923BA mov [ecx+0x0C], edx
        c.ecx = R32(c.esi);  // 002923BD mov ecx, [esi]
        Push(c, c.ecx);  // 002923BF push ecx
        CallAt(c, 0x002920C0, 0x002923C5);  // 002923C0 call 0x002920C0
        W32(c.esi + 0x28u, c.eax);  // 002923C5 mov [esi+0x28], eax
        W32(c.edi + 0x24u, c.esi);  // 002923C8 mov [edi+0x24], esi
        W8(c.edi + 0x14u, uint8_t(0x0u));  // 002923CB mov byte ptr [edi+0x14], 0x00
        c.edi = Pop(c);  // 002923CF pop edi
        c.esi = Pop(c);  // 002923D0 pop esi
        c.ebp = Pop(c);  // 002923D1 pop ebp
        c.ebx = Pop(c);  // 002923D2 pop ebx
        c.esp = c.esp + 0x24u;  // 002923D3 add esp, 0x24
        return Ret(c);  // 002923D6 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 002923D7 mov al, byte ptr [esp+0x13]
loc_002923DB:
    if (c.ebx == 0) goto loc_0029240B;  // 002923DD jz 0x0029240B
    if ((c.eax & 0xFF) == 0) {  // 002923E1 jnz 0x002923E8
        if (!(c.xmm[4].f[0] > c.xmm[3].f[0])) goto loc_0029240B;  // 002923E6 jbe 0x0029240B
    }
    W8(c.edi + 0x14u, uint8_t(0x0u));  // 002923E8 mov byte ptr [edi+0x14], 0x00
    W32(c.edi + 0x354u, c.ebx);  // 002923EC mov [edi+0x354], ebx
    c.eax = R32(c.ebx + 0x28u);  // 002923F2 mov eax, [ebx+0x28]
    CallAt(c, 0x00291280, 0x002923FA);  // 002923F5 call 0x00291280
    c.edx = R32(c.ebx + 0x28u);  // 002923FA mov edx, [ebx+0x28]
    W32(c.edi + 0x20u, c.edx);  // 002923FD mov [edi+0x20], edx
    W32(c.edi + 0x24u, c.ebx);  // 00292400 mov [edi+0x24], ebx
    c.edi = Pop(c);  // 00292403 pop edi
    c.esi = Pop(c);  // 00292404 pop esi
    c.ebp = Pop(c);  // 00292405 pop ebp
    c.ebx = Pop(c);  // 00292406 pop ebx
    c.esp = c.esp + 0x24u;  // 00292407 add esp, 0x24
    return Ret(c);  // 0029240A ret
loc_0029240B:
    W8(c.edi + 0x14u, uint8_t(0x1u));  // 0029240B mov byte ptr [edi+0x14], 0x01
    c.edi = Pop(c);  // 0029240F pop edi
    c.esi = Pop(c);  // 00292410 pop esi
    c.ebp = Pop(c);  // 00292411 pop ebp
    c.ebx = Pop(c);  // 00292412 pop ebx
    c.esp = c.esp + 0x24u;  // 00292413 add esp, 0x24
    return Ret(c);  // 00292416 ret
loc_00292C20:
    Push(c, c.esi);  // 00292C20 push esi
    c.esi = c.eax;  // 00292C21 mov esi, eax
    Push(c, c.edi);  // 00292C23 push edi
    c.edx = c.esi;  // 00292C24 mov edx, esi
    W8(0x902B76u, uint8_t(0x1u));  // 00292C26 mov byte ptr [0x00902B76], 0x01
    CallAt(c, 0x0028E180, 0x00292C32);  // 00292C2D call 0x0028E180
    c.eax = R32(c.esi + 0x368u);  // 00292C32 mov eax, [esi+0x368]
    if (c.eax != 0) {  // 00292C3A jz 0x00292C40
        c.edi = R32(c.eax);  // 00292C3C mov edi, [eax]
        goto loc_00292C42;  // 00292C3E jmp 0x00292C42
    }
    c.edi = 0u;  // 00292C40 xor edi, edi
loc_00292C42:
    c.ecx = c.esi + 0x36Cu;  // 00292C42 lea ecx, [esi+0x36C]
    if (c.eax == c.ecx) goto loc_00292C75;  // 00292C4A jz 0x00292C75
    if (c.edi == 0) goto loc_00292C75;  // 00292C4E jz 0x00292C75
loc_00292C50:
    c.ecx = R32(c.eax + 0xDCu);  // 00292C50 mov ecx, [eax+0xDC]
    c.ecx = c.ecx - 1u;  // 00292C56 dec ecx
    if (c.ecx != 0) {  // 00292C57 jz 0x00292C63
        c.ecx = c.ecx - 1u;  // 00292C59 dec ecx
        if (c.ecx != 0) goto loc_00292C69;  // 00292C5A jnz 0x00292C69
        CallAt(c, 0x00290F70, 0x00292C61);  // 00292C5C call 0x00290F70
        goto loc_00292C69;  // 00292C61 jmp 0x00292C69
    }
    Push(c, c.eax);  // 00292C63 push eax
    CallAt(c, 0x002926C0, 0x00292C69);  // 00292C64 call 0x002926C0
loc_00292C69:
    if (c.edi == 0) goto loc_00292C75;  // 00292C6B jz 0x00292C75
    c.eax = c.edi;  // 00292C6D mov eax, edi
    c.edi = R32(c.edi);  // 00292C6F mov edi, [edi]
    if (c.edi != 0) goto loc_00292C50;  // 00292C73 jnz 0x00292C50
loc_00292C75:
    c.eax = R32(c.esi + 0x10u);  // 00292C75 mov eax, [esi+0x10]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00292C78 sub eax, 0x00
    if (ua != ub) {  // 00292C7B jz 0x00292C9A
        c.eax = c.eax - 1u;  // 00292C7D dec eax
        if (c.eax != 0) {  // 00292C7E jz 0x00292C92
            c.eax = c.eax - 1u;  // 00292C80 dec eax
            ua = c.eax;
            c.edi = Pop(c);  // 00292C81 pop edi
            if (ua != 0) {  // 00292C82 jz 0x00292C8A
                c.esi = Pop(c);  // 00292C84 pop esi
                return Jump(c, 0x00042460);  // 00292C85 jmp 0x00042460
            }
            c.eax = c.esi;  // 00292C8A mov eax, esi
            c.esi = Pop(c);  // 00292C8C pop esi
            goto loc_002922D0;  // 00292C8D jmp 0x002922D0
        }
        CallAt(c, 0x00291850, 0x00292C97);  // 00292C92 call 0x00291850
        c.edi = Pop(c);  // 00292C97 pop edi
        c.esi = Pop(c);  // 00292C98 pop esi
        return Ret(c);  // 00292C99 ret
    }
    c.edi = Pop(c);  // 00292C9A pop edi
    c.eax = c.esi;  // 00292C9B mov eax, esi
    c.esi = Pop(c);  // 00292C9D pop esi
    goto loc_00291400;  // 00292C9E jmp 0x00291400
}
}  // namespace decomp

DECOMP_FUNC(0028D5E0) { decomp::StreamMem_Alloc(ctx); }
DECOMP_FUNC(0028EF90) { decomp::Stream_SetupZoneHeaps(ctx); }
DECOMP_FUNC(00291610) { decomp::Stream_ParseZbb(ctx); }
DECOMP_FUNC(00291B00) { decomp::Stream_BeginZoneLoad(ctx); }
DECOMP_FUNC(00292C20) { decomp::Stream_Update(ctx); }

// ---- a1 round 11 ----
// Agent 1, round 11: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ZoneClipSetManager_Add (00025DD0): a zone set manager's add: the argument given back when the manager is off (+9 clear), else handed to the member's add method (+4, vtable slot 3) unless the current zone (0x95F638) has a live entry, when it goes to the stream list (0x28E6E0)
void ZoneClipSetManager_Add(X86Context& c) {
    Push(c, c.esi);  // 00025DD0 push esi
    c.esi = c.ecx;  // 00025DD1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 00025DD3 mov al, byte ptr [esi+0x09]
    if ((c.eax & 0xFF) == 0) {  // 00025DD8 jnz 0x00025DE2
        c.eax = R32(c.esp + 0x8u);  // 00025DDA mov eax, [esp+0x08]
        c.esi = Pop(c);  // 00025DDE pop esi
        return Ret(c, 0x4);  // 00025DDF ret 0x04
    }
    c.edx = R32(0x95F638u);  // 00025DE2 mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x374u);  // 00025DE8 mov eax, [edx+0x374]
    if (c.eax != 0) {  // 00025DF0 jz 0x00025E07
        c.eax = c.eax - 1u;  // 00025DF2 dec eax
        c.ecx = 0u;  // 00025DF3 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 00025DF7 setle cl
        c.ecx = c.ecx - 1u;  // 00025DFA dec ecx
        c.eax = c.eax & c.ecx;  // 00025DFB and eax, ecx
        if (R32(c.edx + c.eax * 4 + 0x378u) != 0xFFFFFFFFu) goto loc_00025E10;  // 00025E05 jnz 0x00025E10
    }
    c.ecx = R32(c.esi + 0x4u);  // 00025E07 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00025E0A mov edx, [ecx]
    c.esi = Pop(c);  // 00025E0C pop esi
    return Jump(c, R32(c.edx + 0xCu));  // 00025E0D jmp [edx+0x0C]
loc_00025E10:
    c.ecx = R32(0x95F630u);  // 00025E10 mov ecx, [0x0095F630]
    c.esi = R32(c.esp + 0x8u);  // 00025E16 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00025E1A push ecx
    CallAt(c, 0x0028E6E0, 0x00025E20);  // 00025E1B call 0x0028E6E0
    c.esi = Pop(c);  // 00025E20 pop esi
    return Ret(c, 0x4);  // 00025E21 ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(00025DD0) { decomp::ZoneClipSetManager_Add(ctx); }

// ---- a3 round 12 ----
// Agent 3, round 12: ngl, stream, unzip and zlib helpers (0x54300 to 0x5E570).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n12.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StreamReader_DeletingDtor (000553B0): the reader's vtable restored and its memory freed when flag 1 is set; eax the object
void StreamReader_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 000553B5 push esi
    c.esi = c.ecx;  // 000553B6 mov esi, ecx
    W32(c.esi, 0x7B7A20u);  // 000553B8 mov dword ptr [esi], 0x7B7A20
    if ((ua & ub) != 0) {  // 000553BE jz 0x000553C9
        Push(c, c.esi);  // 000553C0 push esi
        CallAt(c, 0x000428D0, 0x000553C6);  // 000553C1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000553C6 add esp, 0x04
    }
    c.eax = c.esi;  // 000553C9 mov eax, esi
    c.esi = Pop(c);  // 000553CB pop esi
    return Ret(c, 0x4);  // 000553CC ret 0x04
}

// StreamReader_New (00055430): a stream reader allocated (8 bytes), its vtable and stream set
void StreamReader_New(X86Context& c) {
    Push(c, 0x0u);  // 00055430 push 0x00
    Push(c, 0x4u);  // 00055432 push 0x04
    Push(c, 0x8u);  // 00055434 push 0x08
    CallAt(c, 0x00093950, 0x0005543B);  // 00055436 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0005543B add esp, 0x0C
    if (c.eax != 0) {  // 00055440 jz 0x00055452
        c.ecx = R32(c.esp + 0x4u);  // 00055442 mov ecx, [esp+0x04]
        W32(c.eax, 0x7B7A58u);  // 00055446 mov dword ptr [eax], 0x7B7A58
        W32(c.eax + 0x4u, c.ecx);  // 0005544C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0005544F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 00055452 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00055456 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 00055459 ret 0x04
}

// MemStream2_DeletingDtor (00055460): the memory stream's vtable restored and its memory freed when flag 1 is set; eax the object
void MemStream2_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00055465 push esi
    c.esi = c.ecx;  // 00055466 mov esi, ecx
    W32(c.esi, 0x7BAD80u);  // 00055468 mov dword ptr [esi], 0x7BAD80
    if ((ua & ub) != 0) {  // 0005546E jz 0x00055479
        Push(c, c.esi);  // 00055470 push esi
        CallAt(c, 0x000428D0, 0x00055476);  // 00055471 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00055476 add esp, 0x04
    }
    c.eax = c.esi;  // 00055479 mov eax, esi
    c.esi = Pop(c);  // 0005547B pop esi
    return Ret(c, 0x4);  // 0005547C ret 0x04
}

// MemStream2_Construct (00055480): a memory stream on a buffer: data copied by the helper, size, position 0 and the own flag set
void MemStream2_Construct(X86Context& c) {
    Push(c, c.esi);  // 00055480 push esi
    Push(c, c.edi);  // 00055481 push edi
    c.edi = R32(c.esp + 0xCu);  // 00055482 mov edi, [esp+0x0C]
    c.esi = c.ecx;  // 00055486 mov esi, ecx
    Push(c, c.edi);  // 00055488 push edi
    W32(c.esi, 0x7BAD98u);  // 00055489 mov dword ptr [esi], 0x7BAD98
    CallAt(c, 0x00042C30, 0x00055494);  // 0005548F call 0x00042C30
    c.esp = c.esp + 0x4u;  // 00055494 add esp, 0x04
    W32(c.esi + 0x8u, c.edi);  // 00055497 mov [esi+0x08], edi
    W32(c.esi + 0x4u, c.eax);  // 0005549A mov [esi+0x04], eax
    c.edi = Pop(c);  // 0005549D pop edi
    W32(c.esi + 0xCu, 0x0u);  // 0005549E mov dword ptr [esi+0x0C], 0x00
    W8(c.esi + 0x10u, uint8_t(0x1u));  // 000554A5 mov byte ptr [esi+0x10], 0x01
    c.eax = c.esi;  // 000554A9 mov eax, esi
    c.esi = Pop(c);  // 000554AB pop esi
    return Ret(c, 0x4);  // 000554AC ret 0x04
}

// MemStream2_IsEmpty (00055530): true when the stream's size (+8) is 0
void MemStream2_IsEmpty(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 00055530 mov edx, [ecx+0x08]
    c.eax = 0u;  // 00055533 xor eax, eax
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 00055537 setz al
    return Ret(c);  // 0005553A ret
}

// MemStream2_GetSize (00055540): the stream's size (+8)
void MemStream2_GetSize(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 00055540 mov eax, [ecx+0x08]
    return Ret(c);  // 00055543 ret
}

// MemStream2_GetPos (00055550): the stream's position (+0xC)
void MemStream2_GetPos(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00055550 mov eax, [ecx+0x0C]
    return Ret(c);  // 00055553 ret
}

// MemStream2_SetPos (00055560): the stream's position (+0xC) set
void MemStream2_SetPos(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00055560 mov eax, [esp+0x04]
    W32(c.ecx + 0xCu, c.eax);  // 00055564 mov [ecx+0x0C], eax
    return Ret(c, 0x4);  // 00055567 ret 0x04
}

// MemStream2_Skip (00055570): the stream's position (+0xC) moved on by n
void MemStream2_Skip(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 00055570 mov edx, [ecx+0x0C]
    c.eax = R32(c.esp + 0x4u);  // 00055573 mov eax, [esp+0x04]
    c.edx = c.edx + c.eax;  // 00055577 add edx, eax
    W32(c.ecx + 0xCu, c.edx);  // 00055579 mov [ecx+0x0C], edx
    return Ret(c, 0x4);  // 0005557C ret 0x04
}

// MemStream2_GetData (00055580): the stream's data pointer (+4)
void MemStream2_GetData(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 00055580 mov eax, [ecx+0x04]
    return Ret(c);  // 00055583 ret
}

// MemStream2_GetCurPtr (000555E0): the stream's data pointer plus its position
void MemStream2_GetCurPtr(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 000555E0 mov eax, [ecx+0x0C]
    c.eax = c.eax + R32(c.ecx + 0x4u);  // 000555E3 add eax, [ecx+0x04]
    return Ret(c);  // 000555E6 ret
}

// Stream_NoOp (00055630): does nothing
void Stream_NoOp(X86Context& c) {
    return Ret(c);  // 00055630 ret
}
}  // namespace decomp

DECOMP_FUNC(000553B0) { decomp::StreamReader_DeletingDtor(ctx); }
DECOMP_FUNC(00055430) { decomp::StreamReader_New(ctx); }
DECOMP_FUNC(00055460) { decomp::MemStream2_DeletingDtor(ctx); }
DECOMP_FUNC(00055480) { decomp::MemStream2_Construct(ctx); }
DECOMP_FUNC(00055530) { decomp::MemStream2_IsEmpty(ctx); }
DECOMP_FUNC(00055540) { decomp::MemStream2_GetSize(ctx); }
DECOMP_FUNC(00055550) { decomp::MemStream2_GetPos(ctx); }
DECOMP_FUNC(00055560) { decomp::MemStream2_SetPos(ctx); }
DECOMP_FUNC(00055570) { decomp::MemStream2_Skip(ctx); }
DECOMP_FUNC(00055580) { decomp::MemStream2_GetData(ctx); }
DECOMP_FUNC(000555E0) { decomp::MemStream2_GetCurPtr(ctx); }
DECOMP_FUNC(00055630) { decomp::Stream_NoOp(ctx); }
