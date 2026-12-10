// qcommon / qcommon_fs: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/regs.h"
#include "decomp/decomp.h"
#undef MANAGER_DELETING_DTOR
#include <string>
#include <algorithm>
#undef TREE_ROTATE
#undef TREE_STEP
#undef TREE_END
#include <bit>

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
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

// Sys_QueEvent (00222FA0): (time in EAX): Q3's Sys_QueEvent; a full queue drops (and Z_Frees) the oldest event.
void Sys_QueEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95E7F4u);
    c.edx = R32(0x95EE04u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.ecx;
    c.eax = c.eax & 0x3Fu;
    c.ecx = c.ecx - c.edx;
    ua = c.ecx; ub = 0x40u;
    c.esi = c.eax + c.eax * 2;
    c.esi = c.esi * 8 + 0x95E800u;
    if (int32_t(ua) >= int32_t(ub)) {
        c.eax = R32(c.esi + 0x14u);
        if (c.eax != 0) {
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x00222FD3);
            c.esp = c.esp + 0x4u;
        }
        W32(0x95EE04u, R32(0x95EE04u) + 1u);
    }
    c.ecx = R32(0x95E7F4u);
    c.ecx = c.ecx + 1u;
    ua = c.edi;
    W32(0x95E7F4u, c.ecx);
    if (ua == 0) {
        CallAt(c, 0x002B1CA0, 0x00222FF2);
        c.edi = c.eax;
    }
    c.eax = R32(c.esp + 0xCu);
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.esp + 0x14u);
    W32(c.esi + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x18u);
    W32(c.esi + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    W32(c.esi, c.edi);
    c.edi = Pop(c);
    W32(c.esi + 0xCu, c.edx);
    W32(c.esi + 0x10u, c.eax);
    W32(c.esi + 0x14u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
}

// VehNode_Alloc (002490C0): a new reset vehicle node from the pool at 0x00988520; g_numVehNodes counts it.
void VehNode_Alloc(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x988520u;
    CallAt(c, 0x00248F70, 0x002490CB);
    c.esi = c.eax;
    c.ecx = c.esi;
    CallAt(c, 0x0011D660, 0x002490D4);
    c.ecx = c.esi + 0x4u;
    CallAt(c, 0x0011D660, 0x002490DC);
    c.edx = R32(c.esi + 0x3Cu);
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    W32(c.esi + 0xCu, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.edx = c.edx & 0xCFFFFFFFu;
    W32(c.esi + 0x3Cu, c.edx);
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0x14u, c.xmm[0].u[0]);
    W32(c.esi + 0x28u, c.xmm[0].u[0]);
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(0x8DB094u));
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB098u));
    c.eax = c.edx;
    c.eax = c.eax | 0xFFFFFFFu;
    W32(c.esi + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x8DB09Cu));
    W32(c.esi + 0x3Cu, c.eax);
    W32(0x94D4D8u, R32(0x94D4D8u) + 1u);
    W32(c.esi + 0x34u, c.xmm[1].u[0]);
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Pain_ForwardToOwner (00250B70): pain callback - health back to 99999, the damage to the owner (handle +0x1a0).
void Pain_ForwardToOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    c.ecx = R32(c.eax + 0x1A0u);
    W32(c.eax + 0x350u, 0x1869Fu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250BAB;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);
    if (ua != ub) goto loc_00250BAB;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00250BAB:
    c.eax = R32(c.edx + 0x29Cu);
    if (c.eax != 0) {
        c.eax = R32(c.esp + 0x1Cu);
        c.ecx = R32(c.esp + 0x14u);
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x14u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x24u);
        Push(c, 0x0u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x1Cu);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x30u);
        Push(c, c.edx);
        CallAt(c, 0x00250340, 0x00250BDD);
        c.esp = c.esp + 0x24u;
    }
    return Ret(c);
}

// ClientDeathReload (002518A0): death reload - fade out, g_reloading 1, reload time in 2 s (unless 0x0095bf9c).
void ClientDeathReload(X86Context& c) {
    c.eax = R32(0x95BF9Cu);
    if (c.eax == 0) {
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 0x3E8u;
        Push(c, c.eax);
        Push(c, 0x83BDC4u);
        CallAt(c, 0x002A93D0, 0x002518BE);
        c.esp = c.esp + 0x4u;
        c.ecx = c.esp;
        W32(c.ecx, 0x0u);
        CallAt(c, 0x002BFFD0, 0x002518CE);
        Push(c, 0x1u);
        Push(c, 0x82E058u);
        Push(c, 0x82C89Cu);
        CallAt(c, 0x0029C030, 0x002518DF);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x7D0u;
        Push(c, 0x7D0u);
        Push(c, 0x83BDB4u);
        W32(0x985E28u, c.ecx);
        CallAt(c, 0x002A93D0, 0x00251900);
        c.esp = c.esp + 0x14u;
        c.ecx = c.esp;
        W32(c.ecx, 0x0u);
        CallAt(c, 0x002BFFD0, 0x00251910);
        c.ecx = Pop(c);
    }
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00222FA0) { decomp::Sys_QueEvent(ctx); }
DECOMP_FUNC(002490C0) { decomp::VehNode_Alloc(ctx); }
DECOMP_FUNC(00250B70) { decomp::Pain_ForwardToOwner(ctx); }
DECOMP_FUNC(002518A0) { decomp::ClientDeathReload(ctx); }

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
}  // namespace
}  // namespace
DECOMP_FUNC(0028BC10) { decomp::FS_ShutdownPackBuffers(ctx); }
DECOMP_FUNC(0028BC20) { decomp::Nfl_PrintWarning(ctx); }
DECOMP_FUNC(0028BC30) { decomp::Nfl_PrintError(ctx); }
DECOMP_FUNC(00295BF0) { decomp::FS_Flush(ctx); }
DECOMP_FUNC(00298000) { decomp::FS_filelength(ctx); }
DECOMP_FUNC(0029C5B0) { decomp::Com_Shutdown(ctx); }
DECOMP_FUNC(0029D4A0) { decomp::FS_FileExists(ctx); }

// ---- from cm.cpp ----
// The collision model (Q3's cm_*.c): the clip map's leafs, clusters and areas, the box and point queries through its
// node tree, and the brush and capsule tests of the traces against the temporary box model and the inline models.
// clipMap_t is at 0x0095f6b8: +8 numLeafs, +0xc the leafs and nodes (0x10 bytes each; a node has 0xffff in its first
// word, its plane at +4 and its children at +8/+0xc; a leaf has its cluster at +4 and its area as a word at +8), +0x38
// numAreas, +0x3c the areas {floodnum, floodvalid}, +0x40 / +0x44 the area portal counts, +0x58 numClusters, +0x5c
// floodvalid. Out of range leaf and area numbers read entry 0, as the game's code does. Also the static
// initializers of the constant vectors and matrices, an object's vtable and the C library's empty ones.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// CM_WorldTrees_Construct: the world trees record (0x0095f4fc; vtable 0x00832788, first its base's 0x00838220)
// registered in the list of up to 20 (0x009719f8 count, 0x009719fc the list), its debug draw 0x0001d0d0 on the list of
// up to 32 (0x00988780 count, 0x00988784 the list), the rest (+4 .. +0x19c) zeroed and the command 0x00833520 added
// (Cmd_AddCommand 0x002ba5c0, handler 0x002afb90)
uint32_t CM_WorldTrees_Construct(uint32_t trees) {
    at<uint32_t>(trees, 0) = 0x00838220;
    const int32_t count = title_global<int32_t>(0x009719F8);
    if (count < 20) {
        title_global<uint32_t>(0x009719FC + uint32_t(count) * 4) = trees;
        title_global<int32_t>(0x009719F8) += 1;  // read again: a negative count's slot can be the count itself
    }
    at<uint32_t>(trees, 0) = 0x00832788;
    const int32_t draws = title_global<int32_t>(0x00988780);
    if (draws < 32) {
        title_global<uint32_t>(0x00988784 + uint32_t(draws) * 4) = 0x0001D0D0;
        title_global<int32_t>(0x00988780) += 1;
    }
    at<uint32_t>(trees, 0x0C) = 0;
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(trees, 0x10 + i * 4) = 0;
    at<uint32_t>(trees, 4) = 0;
    at<uint32_t>(trees, 8) = 0;
    Call(0x002BA5C0, {0x00833520, 0x002AFB90});
    return trees;
}

// StaticInit_Mat44: the identity matrix at 0x00909880 (its four rows built on the frame as 0 and 0x0083eb20, then
// copied by the matrix constructor 0x260d0); eax the matrix, ecx and edx the last row's last two words, xmm0 0 and
// xmm1 the one
void StaticInit_Mat44() {
    X86Context& ctx = *t_ctx;
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[1].u[0] = one;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t k = 0; k < 4; k++) title_global<uint32_t>(0x00909880 + r * 16 + k * 4) = r == k ? one : 0;
    ctx.eax = 0x00909880, ctx.ecx = one, ctx.edx = 0;
}
}  // namespace

// the record in esi; it is returned in eax
DECOMP_FUNC(002D8A10) {
    ctx.eax = decomp::CM_WorldTrees_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00378C10) {
    decomp::StaticInit_Mat44();
    decomp::ReturnCdecl(ctx);
}

// StaticInit_Vtable_8bb768: an object's vtable (0x007c4d90) set at 0x008bb768
DECOMP_FUNC(00379DF0) {
    decomp::title_global<uint32_t>(0x008BB768) = 0x007C4D90;
    decomp::ReturnCdecl(ctx);
}

// CrtInitStub_379cc0 to _379d30: the C library's empty static initializers (a bare ret)
DECOMP_FUNC(00379CC0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00379CF0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00379D00) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00379D10) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00379D20) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00379D30) { decomp::ReturnCdecl(ctx); }

// ---- from dobj.cpp ----
// The drawn objects (DObj) and their models (XModel).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Bounds_AddPoints8 (box in edi: min +0, max +0x10; axis in esi; cdecl: bounds): the box's 8 corners turned by the
// axis, each added to the bounds through 0x29380 from the game's aligned frame. xmm3 and xmm4 as the game leaves them
uint32_t Bounds_AddPoints8(uint32_t box, uint32_t axis, uint32_t bounds, uint32_t esp) {
    auto& x = t_ctx->xmm;
    const uint32_t frame = (esp - 4) & ~0x0Fu;
    const uint32_t point = frame - 0x10;
    uint32_t eax = bounds;
    for (uint32_t k = 0; k < 8; k++) {
        const float x2 = at<float>(box, (k & 4) != 0 ? 0x00 : 0x10);
        const float x0 = at<float>(box, (k & 2) != 0 ? 0x04 : 0x14);
        const float x1 = at<float>(box, (k & 1) != 0 ? 0x08 : 0x18);
        float t = at<float>(axis, 0x00) * x2;
        float u = x1 * at<float>(axis, 0x18);
        t = t + u;
        u = x0 * at<float>(axis, 0x0C);
        t = t + u;
        at<float>(point, 0) = t;
        t = at<float>(axis, 0x10) * x0;
        const float x0b = x0 * at<float>(axis, 0x14);
        u = at<float>(axis, 0x1C) * x1;
        t = t + u;
        u = at<float>(axis, 0x04) * x2;
        t = t + u;
        at<float>(point, 4) = t;
        t = at<float>(axis, 0x20) * x1;
        const float x1b = at<float>(axis, 0x08) * x2;
        t = t + x1b;
        t = t + x0b;
        at<float>(point, 8) = t;
        x[3].f[0] = t;
        x[3].u[1] = x[3].u[2] = x[3].u[3] = 0;
        x[4].f[0] = u;
        x[4].u[1] = x[4].u[2] = x[4].u[3] = 0;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame - 0x20;
        eax = CallRegs(0x00029380, {{&X86Context::eax, bounds}, {&X86Context::ecx, point}}, {});
        t_ctx->esp = saved;
    }
    return eax;
}
}  // namespace

// the box in edi, the axis in esi
DECOMP_FUNC(0023C400) {
    ctx.eax = decomp::Bounds_AddPoints8(ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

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

// Msg_Clear (002AA800): (EAX message): its cursor (+0xC) and size (+0x0) cleared (in: EAX)
void Msg_Clear(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);
    W32(c.eax, 0x0u);
    return Ret(c);
}

// Netchan_Process (002B13B0): a received packet: its sequence read and checked against the channel's, out of order
// and duplicate packets dropped (in: EAX, EBX)
void Netchan_Process(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.eax = c.ebx;
    W32(c.ebx + 0x10u, 0x0u);
    CallAt(c, 0x002AA5B0, 0x002B13C2);
    c.edi = c.eax;
    if (R32(c.esi) == 0x1u) {
        W32(c.ebx + 0x10u, R32(c.ebx + 0x10u) + 0x2u);
    }
    c.eax = R32(c.esi + 0x20u);
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_002B141E;
    c.eax = R32(0x935118u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.ecx = R32(0x927C30u);
        c.eax = R32(c.ecx + 0x20u);
        if (c.eax == 0) goto loc_002B1419;
    }
    c.esi = c.esi + 0x8u;
    c.eax = R32(c.esi);
    c.ecx = R32(c.esi + 0x4u);
    c.esp = c.esp - 0x14u;
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.esi + 0x8u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esi + 0xCu);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.esi + 0x10u);
    W32(c.edx + 0xCu, c.ecx);
    W32(c.edx + 0x10u, c.eax);
    CallAt(c, 0x002AA2F0, 0x002B1416);
    c.esp = c.esp + 0x14u;
loc_002B1419:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_002B141E:
    c.ecx = c.edi;
    c.ecx = c.ecx - c.eax;
    c.eax = c.ecx - 0x1u;
    ua = c.eax;
    W32(c.esi + 0x4u, c.eax);
    if (int32_t(ua) <= 0) goto loc_002B1471;
    c.edx = R32(0x935118u);
    c.eax = R32(c.edx + 0x20u);
    if (c.eax == 0) {
        c.eax = R32(0x927C30u);
        c.ecx = R32(c.eax + 0x20u);
        if (c.ecx == 0) goto loc_002B1471;
    }
    c.ecx = c.esi + 0x8u;
    c.eax = R32(c.ecx);
    c.esp = c.esp - 0x14u;
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.eax);
    c.eax = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.ecx + 0xCu);
    c.ecx = R32(c.ecx + 0x10u);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.ecx);
    CallAt(c, 0x002AA2F0, 0x002B146E);
    c.esp = c.esp + 0x14u;
loc_002B1471:
    W32(c.esi + 0x20u, c.edi);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AA800) { decomp::Msg_Clear(ctx); }
DECOMP_FUNC(002B13B0) { decomp::Netchan_Process(ctx); }

// ---- from fe_screens.cpp ----
// The front end's screens shown again (their selection restored): the generic UIMenu one, the mission loading
// screens with their mission ranges, the bonus characters' labels, the special concept art's pages and the chapter
// menu's left and right, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp): +0 the vtable, +4 its items, +0x22 the selected item and +0x24 the one to
// fall back to (16-bit, -1 none), +0x2a flags, +0x32 a byte reset to 0xff. Menu vtable: +0x10 refresh, +0x1c, +0x34
// (nothing selectable), +0x88 select (index, flag), +0x8c. Item vtable: +0x20 enable (flag), +0x24 whether it refuses
// selection (al), +0x30 text, +0x6c text, +0x7c alpha, +0x9c a float. Every call gets the registers the game's code
// leaves at it (the vtable in eax or edx, the object in ecx, the menu in esi, edi or ebx as the game keeps it).
namespace decomp {
namespace {

// the profile's mission totals (Profile_SumMissionStats): 17 counters of each mission record (0x48 bytes from list)
// summed over the missions played ([0x8dce44], all 14 when [0x8dce54] is set), an 18th 0, into out. The game counts
// the missions down in its own first argument's slot, which ends 0 when there were any. eax out
uint32_t Profile_SumMissionStats(uint32_t list, uint32_t out, uint32_t count_slot) {
    uint32_t sums[18] = {};
    const int32_t played = title_global<int32_t>(0x008DCE44);
    if (played >= 1) {
        const int32_t n = title_global<uint8_t>(0x008DCE54) != 0 ? 14 : played;
        if (n > 0) {
            for (int32_t m = 0; m < n; m++) {
                for (uint32_t k = 0; k < 17; k++) sums[k] += at<uint32_t>(list + uint32_t(m) * 0x48, k * 4);
            }
            kernel::W32(count_slot, 0);
        }
    }
    for (uint32_t k = 0; k < 18; k++) at<uint32_t>(out, k * 4) = sums[k];
    return out;
}
}  // namespace
}  // namespace

// the mission totals: stdcall (the list, out), ret 8
DECOMP_FUNC(00312E30) {
    ctx.eax = decomp::Profile_SumMissionStats(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 4 + 8;
}

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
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

// Mem_InitLargeBlockPools (00234A00): the FX pools cleared and the large block pools added, one per size
void Mem_InitLargeBlockPools(X86Context& c) {
    CallAt(c, 0x0009C180, 0x00234A05);
    Push(c, 0x40u);
    Push(c, 0x1F4u);
    CallAt(c, 0x0009C050, 0x00234A11);
    Push(c, 0x80u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00234A20);
    Push(c, 0x100u);
    Push(c, 0x190u);
    CallAt(c, 0x0009C050, 0x00234A2F);
    Push(c, 0x200u);
    Push(c, 0x12Cu);
    CallAt(c, 0x0009C050, 0x00234A3E);
    Push(c, 0x400u);
    Push(c, 0xC8u);
    CallAt(c, 0x0009C050, 0x00234A4D);
    Push(c, 0x800u);
    Push(c, 0x64u);
    CallAt(c, 0x0009C050, 0x00234A59);
    Push(c, 0xC00u);
    Push(c, 0x3Cu);
    CallAt(c, 0x0009C050, 0x00234A65);
    Push(c, 0x1000u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234A71);
    c.esp = c.esp + 0x40u;
    Push(c, 0x1400u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234A80);
    Push(c, 0x1800u);
    Push(c, 0x1Eu);
    CallAt(c, 0x0009C050, 0x00234A8C);
    Push(c, 0x1C00u);
    Push(c, 0x1Eu);
    CallAt(c, 0x0009C050, 0x00234A98);
    Push(c, 0x2000u);
    Push(c, 0x32u);
    CallAt(c, 0x0009C050, 0x00234AA4);
    Push(c, 0x4000u);
    Push(c, 0xFu);
    CallAt(c, 0x0009C050, 0x00234AB0);
    c.esp = c.esp + 0x28u;
    return Ret(c);
}

// ClientConnect (00251730): a client connects: its client cleared and its sentient allocated (an error when there is
// none)
void ClientConnect(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.eax = c.ecx;
    Push(c, c.edi);
    c.eax = c.eax & 0xFFFu;
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025175C;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0025175C;
    c.edi = R32(c.eax * 8 + 0x97A968u);
loc_0025175C:
    c.esi = R32(c.edi + 0x23Cu);
    CallAt(c, 0x00026B60, 0x00251767);
    W32(c.esi + 0x520u, 0x1u);
    LoadSS(c, 0, R32(0x950CE8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    W32(c.esi + 0x580u, c.eax);
    W32(c.esi + 0x108u, c.eax);
    c.eax = R32(c.edi + 0x224u);
    W32(c.esi + 0x7Cu, c.eax);
    W32(c.edi + 0x338u, 0x2u);
    W32(c.edi + 0x340u, 0x0u);
    W32(c.edi + 0x23Cu, c.esi);
    CallAt(c, 0x001FC2F0, 0x002517B9);
    c.ebx = c.eax;
    if (c.ebx == 0) {
        Push(c, 0x83BD98u);
        CallAt(c, 0x00248AF0, 0x002517C9);
        c.esp = c.esp + 0x4u;
    }
    LoadSS(c, 0, R32(0x83EB20u));
    W32(c.edi + 0x244u, c.ebx);
    W32(c.ebx, c.edi);
    W32(c.ebx + 0x4u, 0x2u);
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esi + 0xC0u, 0x10u);
    W32(c.edi + 0xD4u, 0x200u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234A00) { decomp::Mem_InitLargeBlockPools(ctx); }
DECOMP_FUNC(00251730) { decomp::ClientConnect(ctx); }

// ---- from game_mid.cpp ----
// Middle-sized game and front-end functions: weapons, dialogue, waits, spawns and orientation of entities, the
// entity method table, HUD layout and scaling, text lines and wrapping, pictures and panels.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Profile_Copy: a profile copied word for word from one block to another
void Profile_Copy(X86Context& c) {
    Push(c, c.ebx);  // 00312130 push ebx
    Push(c, c.ebp);  // 00312131 push ebp
    Push(c, c.esi);  // 00312132 push esi
    Push(c, c.edi);  // 00312133 push edi
    c.edi = c.ecx;  // 00312134 mov edi, ecx
    c.esi = c.eax;  // 00312136 mov esi, eax
    c.edi = c.edi - c.eax;  // 00312138 sub edi, eax
    c.ebp = 0x10u;  // 0031213A mov ebp, 0x10
loc_00312140:
    SetLow8(c.edx, uint32_t(R8(c.edi + c.esi * 1)));  // 00312140 mov dl, byte ptr [edi+esi*1]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00312143 mov byte ptr [esi], dl
    c.esi = c.esi + 1u;  // 00312145 inc esi
    c.ebp = c.ebp - 1u;  // 00312146 dec ebp
    if (c.ebp != 0) goto loc_00312140;  // 00312147 jnz 0x00312140
    c.edx = R32(c.ecx + 0x10u);  // 00312149 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0031214C mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 0031214F mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00312152 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 00312155 mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 00312158 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0031215B mov edx, [ecx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 0031215E mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x20u);  // 00312161 mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 00312164 mov [eax+0x20], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x24u)));  // 00312167 mov dl, byte ptr [ecx+0x24]
    W8(c.eax + 0x24u, uint8_t((c.edx & 0xFF)));  // 0031216A mov byte ptr [eax+0x24], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x25u)));  // 0031216D mov dl, byte ptr [ecx+0x25]
    W8(c.eax + 0x25u, uint8_t((c.edx & 0xFF)));  // 00312170 mov byte ptr [eax+0x25], dl
    c.edx = R32(c.ecx + 0x28u);  // 00312173 mov edx, [ecx+0x28]
    W32(c.eax + 0x28u, c.edx);  // 00312176 mov [eax+0x28], edx
    c.edx = R32(c.ecx + 0x2Cu);  // 00312179 mov edx, [ecx+0x2C]
    W32(c.eax + 0x2Cu, c.edx);  // 0031217C mov [eax+0x2C], edx
    c.edx = R32(c.ecx + 0x30u);  // 0031217F mov edx, [ecx+0x30]
    W32(c.eax + 0x30u, c.edx);  // 00312182 mov [eax+0x30], edx
    c.edx = R32(c.ecx + 0x34u);  // 00312185 mov edx, [ecx+0x34]
    W32(c.eax + 0x34u, c.edx);  // 00312188 mov [eax+0x34], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x38u)));  // 0031218B mov dl, byte ptr [ecx+0x38]
    W8(c.eax + 0x38u, uint8_t((c.edx & 0xFF)));  // 0031218E mov byte ptr [eax+0x38], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39u)));  // 00312191 mov dl, byte ptr [ecx+0x39]
    W8(c.eax + 0x39u, uint8_t((c.edx & 0xFF)));  // 00312194 mov byte ptr [eax+0x39], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3Au)));  // 00312197 mov dl, byte ptr [ecx+0x3A]
    W8(c.eax + 0x3Au, uint8_t((c.edx & 0xFF)));  // 0031219A mov byte ptr [eax+0x3A], dl
    c.edx = R32(c.ecx + 0x3Cu);  // 0031219D mov edx, [ecx+0x3C]
    W32(c.eax + 0x3Cu, c.edx);  // 003121A0 mov [eax+0x3C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x40u)));  // 003121A3 mov dl, byte ptr [ecx+0x40]
    W8(c.eax + 0x40u, uint8_t((c.edx & 0xFF)));  // 003121A6 mov byte ptr [eax+0x40], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x41u)));  // 003121A9 mov dl, byte ptr [ecx+0x41]
    W8(c.eax + 0x41u, uint8_t((c.edx & 0xFF)));  // 003121AC mov byte ptr [eax+0x41], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x42u)));  // 003121AF mov dl, byte ptr [ecx+0x42]
    W8(c.eax + 0x42u, uint8_t((c.edx & 0xFF)));  // 003121B2 mov byte ptr [eax+0x42], dl
    c.edx = R32(c.ecx + 0x44u);  // 003121B5 mov edx, [ecx+0x44]
    W32(c.eax + 0x44u, c.edx);  // 003121B8 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x48u);  // 003121BB mov edx, [ecx+0x48]
    W32(c.eax + 0x48u, c.edx);  // 003121BE mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x4Cu);  // 003121C1 mov edx, [ecx+0x4C]
    W32(c.eax + 0x4Cu, c.edx);  // 003121C4 mov [eax+0x4C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x50u)));  // 003121C7 mov dl, byte ptr [ecx+0x50]
    W8(c.eax + 0x50u, uint8_t((c.edx & 0xFF)));  // 003121CA mov byte ptr [eax+0x50], dl
    c.edx = R32(c.ecx + 0x54u);  // 003121CD mov edx, [ecx+0x54]
    W32(c.eax + 0x54u, c.edx);  // 003121D0 mov [eax+0x54], edx
    c.edx = R32(c.ecx + 0x58u);  // 003121D3 mov edx, [ecx+0x58]
    W32(c.eax + 0x58u, c.edx);  // 003121D6 mov [eax+0x58], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 003121D9 mov dl, byte ptr [ecx+0x5C]
    W8(c.eax + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 003121DC mov byte ptr [eax+0x5C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Du)));  // 003121DF mov dl, byte ptr [ecx+0x5D]
    W8(c.eax + 0x5Du, uint8_t((c.edx & 0xFF)));  // 003121E2 mov byte ptr [eax+0x5D], dl
    c.edx = R32(c.ecx + 0x60u);  // 003121E5 mov edx, [ecx+0x60]
    W32(c.eax + 0x60u, c.edx);  // 003121E8 mov [eax+0x60], edx
    c.edx = R32(c.ecx + 0x64u);  // 003121EB mov edx, [ecx+0x64]
    W32(c.eax + 0x64u, c.edx);  // 003121EE mov [eax+0x64], edx
    c.edx = R32(c.ecx + 0x68u);  // 003121F1 mov edx, [ecx+0x68]
    W32(c.eax + 0x68u, c.edx);  // 003121F4 mov [eax+0x68], edx
    c.edx = R32(c.ecx + 0x6Cu);  // 003121F7 mov edx, [ecx+0x6C]
    W32(c.eax + 0x6Cu, c.edx);  // 003121FA mov [eax+0x6C], edx
    c.edx = R32(c.ecx + 0x70u);  // 003121FD mov edx, [ecx+0x70]
    W32(c.eax + 0x70u, c.edx);  // 00312200 mov [eax+0x70], edx
    c.edx = R32(c.ecx + 0x74u);  // 00312203 mov edx, [ecx+0x74]
    W32(c.eax + 0x74u, c.edx);  // 00312206 mov [eax+0x74], edx
    c.edx = R32(c.ecx + 0x78u);  // 00312209 mov edx, [ecx+0x78]
    W32(c.eax + 0x78u, c.edx);  // 0031220C mov [eax+0x78], edx
    c.edx = R32(c.ecx + 0x7Cu);  // 0031220F mov edx, [ecx+0x7C]
    W32(c.eax + 0x7Cu, c.edx);  // 00312212 mov [eax+0x7C], edx
    c.edx = R32(c.ecx + 0x80u);  // 00312215 mov edx, [ecx+0x80]
    W32(c.eax + 0x80u, c.edx);  // 0031221B mov [eax+0x80], edx
    c.edx = R32(c.ecx + 0x84u);  // 00312221 mov edx, [ecx+0x84]
    W32(c.eax + 0x84u, c.edx);  // 00312227 mov [eax+0x84], edx
    c.edx = R32(c.ecx + 0x88u);  // 0031222D mov edx, [ecx+0x88]
    W32(c.eax + 0x88u, c.edx);  // 00312233 mov [eax+0x88], edx
    c.edx = R32(c.ecx + 0x8Cu);  // 00312239 mov edx, [ecx+0x8C]
    W32(c.eax + 0x8Cu, c.edx);  // 0031223F mov [eax+0x8C], edx
    c.edx = R32(c.ecx + 0x90u);  // 00312245 mov edx, [ecx+0x90]
    W32(c.eax + 0x90u, c.edx);  // 0031224B mov [eax+0x90], edx
    c.edx = R32(c.ecx + 0x94u);  // 00312251 mov edx, [ecx+0x94]
    W32(c.eax + 0x94u, c.edx);  // 00312257 mov [eax+0x94], edx
    c.edx = R32(c.ecx + 0x98u);  // 0031225D mov edx, [ecx+0x98]
    W32(c.eax + 0x98u, c.edx);  // 00312263 mov [eax+0x98], edx
    c.edx = R32(c.ecx + 0x9Cu);  // 00312269 mov edx, [ecx+0x9C]
    W32(c.eax + 0x9Cu, c.edx);  // 0031226F mov [eax+0x9C], edx
    c.edx = R32(c.ecx + 0xA0u);  // 00312275 mov edx, [ecx+0xA0]
    W32(c.eax + 0xA0u, c.edx);  // 0031227B mov [eax+0xA0], edx
    c.edx = R32(c.ecx + 0xDCu);  // 00312281 mov edx, [ecx+0xDC]
    W32(c.eax + 0xDCu, c.edx);  // 00312287 mov [eax+0xDC], edx
    c.edx = c.eax + 0xA4u;  // 0031228D lea edx, [eax+0xA4]
    c.esi = 0xEu;  // 00312293 mov esi, 0x0E
loc_00312298:
    c.ebx = R32(c.edx + c.edi * 1);  // 00312298 mov ebx, [edx+edi*1]
    W32(c.edx, c.ebx);  // 0031229B mov [edx], ebx
    c.edx = c.edx + 0x4u;  // 0031229D add edx, 0x04
    c.esi = c.esi - 1u;  // 003122A0 dec esi
    if (c.esi != 0) goto loc_00312298;  // 003122A1 jnz 0x00312298
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xE0u)));  // 003122A3 mov dl, byte ptr [ecx+0xE0]
    W8(c.eax + 0xE0u, uint8_t((c.edx & 0xFF)));  // 003122A9 mov byte ptr [eax+0xE0], dl
    c.edx = R32(c.ecx + 0xE4u);  // 003122AF mov edx, [ecx+0xE4]
    c.edi = Pop(c);  // 003122B5 pop edi
    W32(c.eax + 0xE4u, c.edx);  // 003122B6 mov [eax+0xE4], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39Cu)));  // 003122BC mov dl, byte ptr [ecx+0x39C]
    c.esi = Pop(c);  // 003122C2 pop esi
    W8(c.eax + 0x39Cu, uint8_t((c.edx & 0xFF)));  // 003122C3 mov byte ptr [eax+0x39C], dl
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x39Fu)));  // 003122C9 mov cl, byte ptr [ecx+0x39F]
    c.ebp = Pop(c);  // 003122CF pop ebp
    W8(c.eax + 0x39Fu, uint8_t((c.ecx & 0xFF)));  // 003122D0 mov byte ptr [eax+0x39F], cl
    c.ebx = Pop(c);  // 003122D6 pop ebx
    return Ret(c);  // 003122D7 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00312130) { Profile_Copy(ctx); }

// ---- from loc_text.cpp ----
// The localized text's character count, decompiled: the characters a string draws, a double-byte character of the
// Asian languages counted once and colour codes not at all; and the localization cvars made at start up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// Loc_InitCvars: the localization cvars (Cvar_Get 0x29c2d0 of a name, a value and flags; each call's arguments left
// on the stack below the one before, as the game pushes them): the language (0x83349c, kept at 0x93f7fc, and fetched
// once more at the end, its answer dropped) and four more (kept at 0x92efe8, 0x929b4c, 0x93f804, 0x927b2c). Double-byte
// text (0x93e750) is on for a language of 8 to 12. eax the language, ecx and edx as the last Cvar_Get leaves them
void Loc_InitCvars() {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    struct Get {
        uint32_t name, value, flags, out;
    };
    const Get gets[6] = {{0x0083349C, 0x0082E098, 0x21, 0x0093F7FC}, {0x00833484, 0x0082E098, 0, 0x0092EFE8},
                         {0x0083346C, 0x0082E058, 0x20, 0x00929B4C}, {0x00833458, 0x0082E098, 0, 0x0093F804},
                         {0x0083343C, 0x0082E098, 0, 0x00927B2C}, {0x0083349C, 0x0082E098, 0x21, 0}};
    for (uint32_t i = 0; i < 6; i++) {
        c.esp = entry - 0x0C * i;
        const uint32_t args[3] = {gets[i].name, gets[i].value, gets[i].flags};
        for (int k = 2; k >= 0; k--) {
            c.esp -= 4;
            kernel::W32(c.esp, args[k]);
        }
        c.esp -= 4;
        kernel::W32(c.esp, 0xFFFFFFF0u);
        const uint32_t saved[4] = {c.ebx, c.esi, c.edi, c.ebp};
        {
            X86GuestFp guest_fp(c);
            x86_icall(c, kernel::g_base, 0x0029C2D0);
        }
        c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3];
        if (gets[i].out) title_global<uint32_t>(gets[i].out) = c.eax;
    }
    c.esp = entry;
    c.eax = at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20);
    title_global<uint32_t>(0x0093E750) = (int32_t(c.eax) >= 8 && int32_t(c.eax) <= 12) ? 1 : 0;
}
}  // namespace

DECOMP_FUNC(002C5BB0) {
    decomp::Loc_InitCvars();
    decomp::ReturnCdecl(ctx);
}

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

constexpr uint32_t kManagerCount = 0x009719F8;       // the resource managers registered, at most 0x14
constexpr uint32_t kManagers = 0x009719FC;
constexpr uint32_t kResourceManagerVtable = 0x00838220;
constexpr uint32_t kSpgManagerVtable = 0x00832660;
constexpr uint32_t kSpgUnloadHook = 0x00909940;      // the spg manager's unload function, set when it is made
constexpr uint32_t kSpgUnload = 0x002AE1B0;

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
}  // namespace

// SpgManager_Construct: the spg manager registered, its vtable, its 0x20 slots of 0xc bytes emptied (id -1, data 0),
// and its unload function set. ecx past the last slot, edx 0
void SpgManager_Construct(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    ResourceManager_Register(manager);
    at<uint32_t>(manager, 0) = kSpgManagerVtable;
    for (uint32_t i = 0; i < 0x20; i++) {
        at<uint32_t>(manager, 4 + i * 0x0C) = 0xFFFFFFFFu;
        at<uint32_t>(manager, 4 + i * 0x0C + 8) = 0;
    }
    title_global<uint32_t>(kSpgUnloadHook) = kSpgUnload;
    ctx.ecx = manager + 4 + 0x20 * 0x0C;
    ctx.edx = 0;
}

// SpgManager_Unload: the slot holding the id emptied (id -1, data 0). eax and edx that slot, or eax 0x20 and edx
// past the last slot when no slot holds it
void SpgManager_Unload(uint32_t manager, uint32_t id) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < 0x20; i++) {
        const uint32_t slot = manager + 4 + i * 0x0C;
        if (at<uint32_t>(slot, 0) == id) {
            at<uint32_t>(slot, 0) = 0xFFFFFFFFu;
            at<uint32_t>(slot, 8) = 0;
            ctx.eax = slot, ctx.edx = slot;
            return;
        }
    }
    ctx.eax = 0x20, ctx.edx = manager + 4 + 0x20 * 0x0C;
}

// ProfileSave_Dtor: the profile save's vtable, then its four buffers at +0x11c0 and the one at +0x11bc freed
void ProfileSave_Dtor(uint32_t entry, uint32_t save) {
    at<uint32_t>(save, 0) = 0x008287DC;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t block = at<uint32_t>(save, 0x11C0 + i * 4);
        CallAt_managers(entry - 0x0C, kZFree, {{&X86Context::eax, block}}, {block});
    }
    const uint32_t block = at<uint32_t>(save, 0x11BC);
    CallAt_managers(entry - 0x0C, kZFree, {{&X86Context::ecx, block}}, {block});
}
}  // namespace

using decomp::Arg;

// SpgManager_Construct: the manager in eax
DECOMP_FUNC(002B6FC0) {
    decomp::SpgManager_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// SpgManager_Unload: the manager in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(002AE040) {
    decomp::SpgManager_Unload(ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// ProfileSave_Dtor: the save in ecx
DECOMP_FUNC(003124F0) {
    decomp::ProfileSave_Dtor(ctx.esp, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from net_msg.cpp ----
// The common engine's messages and addresses (Q3's msg.c and net_chan.c): a string written into a message, a user
// command written and read against the one before it, a reliable command put into a client's command buffer, and an
// address turned into text, and an out of band text packet sent over the loopback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's esp for calls made below the registers it saved
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};
}  // namespace


// NET_OutOfBandPrint: an out of band text packet sent over the loopback: 0xffffffff then the text printed from the
// format and its arguments (the C library's vsprintf 0x1eea95) in a 0x800-byte buffer on the frame, copied whole
// into the other side's loopback message (0x928590 + (sock ^ 1) * 0x93c: its send count +0x938 stepped, the data at
// +0, its length +0x930). The address is not read. eax the length, ecx 0, edx the message
void NET_OutOfBandPrint(uint32_t sock, uint32_t format, uint32_t args, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t buf = entry - 0x800;
    for (uint32_t i = 0; i < 4; i++) at<uint8_t>(buf, i) = 0xFF;
    {
        GameEsp game(entry - 0x80C);
        CallScratch(0x001EEA95, {}, {buf + 4, format, args});
    }
    uint32_t len = 0;
    while (at<uint8_t>(buf, len)) len++;
    const uint32_t msg = (sock ^ 1) * 0x93C + 0x00928590;
    at<uint32_t>(msg, 0x938) += 1;
    for (uint32_t i = 0; i < len; i++) at<uint8_t>(msg, i) = at<uint8_t>(buf, i);
    at<uint32_t>(msg, 0x930) = len;
    c.eax = len, c.ecx = 0, c.edx = msg;
}
}  // namespace


// the socket in eax; the address (five words), the format and its arguments on the stack
DECOMP_FUNC(002BA530) {
    decomp::NET_OutOfBandPrint(ctx.eax, decomp::Arg(ctx, 5), ctx.esp + 0x1C, ctx.esp);
    decomp::ReturnCdecl(ctx);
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

// MemContext_IsState3 (0028C730): 1 when the context eax (in ecx's table +0x38) is missing or in state 3 (+0xDC),
// else 0 (in: EAX, ECX)
void MemContext_IsState3(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C74E;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    if (c.eax == 0) goto loc_0028C74E;
    c.ecx = R32(c.eax + 0xDCu);
    c.edx = 0u;
    SetLow8(c.edx, (c.ecx == 0x3u) ? 1u : 0u);
    SetLow8(c.eax, (c.edx & 0xFF));
    return Ret(c);
loc_0028C74E:
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// MemContext_GetCurrent (0028CCD0): +0x34 of the context manager (0x95F638)
void MemContext_GetCurrent(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.eax = R32(c.eax + 0x34u);
    return Ret(c);
}

// SetPlaneSignbits (002940C0): the sign bits of the plane normal at ecx into byte +0x11 (in: ECX)
void SetPlaneSignbits(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    SetLow8(c.eax, 0u);
    if (c.xmm[0].f[0] > F(c.ecx)) {
        SetLow8(c.eax, 0x1u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x8u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);
    }
    W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// ProjectPointOnPlane (002940E0): the point at ecx projected onto the plane with the normal at eax, into edx (in:
// EAX, ECX, EDX)
void ProjectPointOnPlane(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    LoadSS(c, 1, R32(c.eax + 0x8u));
    LoadSS(c, 0, R32(c.eax));
    LoadSS(c, 4, R32(c.ecx));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];
    W32(c.edx, c.xmm[4].u[0]);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// Plane_Negate (002942C0): the plane at ecx negated (normal and copy of the distance word) into eax (in: ECX, EAX)
void Plane_Negate(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    W32(c.eax, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.ecx + 0xCu);
    W32(c.eax + 0xCu, c.ecx);
    return Ret(c);
}

// InvTransformPoint (002943D0): the point at edx less the origin +0x24 through the transposed axis at eax, into ecx
// (in: EDX, EAX, ECX)
void InvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2Cu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// Vec2DistanceSquared (00295970): the 2D squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void Vec2DistanceSquared(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// DistanceSquared (002959A0): the squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void DistanceSquared(X86Context& c) {
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[3];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// Rand_NextSeed (00295BE0): the seed at ecx times 0x10DCD plus 1 (in: ECX)
void Rand_NextSeed(X86Context& c) {
    c.eax = R32(c.ecx);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x10DCDu));
    c.eax = c.eax + 1u;
    W32(c.ecx, c.eax);
    return Ret(c);
}

// FS_GetHandleFile (00295F20): the file word of handle eax (288-byte entries at 0x9477A0) (in: EAX)
void FS_GetHandleFile(X86Context& c) {
    c.eax = c.eax + c.eax * 8;
    c.eax = c.eax << 5u;
    c.eax = R32(c.eax + 0x9477A0u);
    return Ret(c);
}

// FS_BuildOSPathNoGame (0029AB80): FS_BuildOSPath with ecx, the argument, eax and 0
void FS_BuildOSPathNoGame(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    CallAt(c, 0x00297EF0, 0x0029AB91);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0028C730) { decomp::MemContext_IsState3(ctx); }
DECOMP_FUNC(0028CCD0) { decomp::MemContext_GetCurrent(ctx); }
DECOMP_FUNC(002940C0) { decomp::SetPlaneSignbits(ctx); }
DECOMP_FUNC(002940E0) { decomp::ProjectPointOnPlane(ctx); }
DECOMP_FUNC(002942C0) { decomp::Plane_Negate(ctx); }
DECOMP_FUNC(002943D0) { decomp::InvTransformPoint(ctx); }
DECOMP_FUNC(00295970) { decomp::Vec2DistanceSquared(ctx); }
DECOMP_FUNC(002959A0) { decomp::DistanceSquared(ctx); }
DECOMP_FUNC(00295BE0) { decomp::Rand_NextSeed(ctx); }
DECOMP_FUNC(00295F20) { decomp::FS_GetHandleFile(ctx); }
DECOMP_FUNC(0029AB80) { decomp::FS_BuildOSPathNoGame(ctx); }

// ---- from qcommon.cpp ----
// The common engine's small helpers: the command line's arguments, bit arrays, string compares and copies, lower
// case, the parser's white space, file names' paths and extensions, and the file and cvar name hashes; also the byte
// order setup, comma-separated tokens and the text tokenizer (COM_ParseExt), an info string's value for a key and the
// loopback packets; a vmCvar's update, a cvar set from a vmCvar's handle or to a number, a key taken out of an info
// string and the console's filter match; console and server commands added and removed, and the seta and sets commands;
// a file name added to a list.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the C library's __CIsqrt (0x0033acf4) of a float, its argument and result on the x87 stack, the result stored back
// to a float as the game's fstp does; eax, ecx and edx as it leaves them
float CrtSqrt(float x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(x));
    CallScratch(0x0033ACF4, {}, {});
    const float result = float(X87_ST(0));
    x87_pop(ctx);
    return result;
}

// ah set as lahf leaves it after an x87 compare of a with b (fucomip): 0x47 unordered, 0x42 equal, 0x03 less,
// 0x02 greater
void LahfCompare(float a, float b) {
    X86Context& c = *t_ctx;
    const uint32_t ah = (a != a || b != b) ? 0x47 : a == b ? 0x42 : a < b ? 0x03 : 0x02;
    c.eax = (c.eax & ~0xFF00u) | (ah << 8);
}

// xmm0 set to a float with its other lanes cleared (a movss load)
void SetXmm0(float v) {
    X86Context& c = *t_ctx;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = v;
}
}  // namespace

// Long64Swap: a 64-bit value's bytes reversed (low word on the stack first); the result's low word in eax, high in
// edx, ecx the low word's high half as the game leaves it
uint32_t Long64Swap(uint32_t low, uint32_t high) {
    X86Context& c = *t_ctx;
    c.ecx = low >> 16;
    c.edx = __builtin_bswap32(low);
    return __builtin_bswap32(high);
}

// LongSwap: a word's bytes reversed; ecx its top byte and edx its third, as the game leaves them
uint32_t LongSwap(uint32_t l) {
    X86Context& c = *t_ctx;
    c.ecx = l >> 24;
    c.edx = (l >> 16) & 0xFF;
    return (((((l >> 8) & 0xFF) + ((l & 0xFF) << 8)) << 8) + c.edx) << 8 | c.ecx;
}

// ShortSwap: a half word's two bytes swapped; ecx the low byte shifted up as the game leaves it
uint32_t ShortSwap(uint32_t l) {
    X86Context& c = *t_ctx;
    c.ecx = (l & 0xFF) << 8;
    return ((l >> 8) & 0xFF) + c.ecx;
}

// Q_strncmp: two strings compared for at most n characters (signed): 0 when they match, else -1 or 1 by the first
// two that differ. ecx the last character of s1 read and edx (the place reached in s2, or the result) as the game
// leaves them
int32_t Q_strncmp(int32_t n, uint32_t s1, uint32_t s2) {
    X86Context& c = *t_ctx;
    for (;;) {
        const int32_t c2 = at<int8_t>(s2, 0), c1 = at<int8_t>(s1, 0);
        s2++, s1++;
        c.ecx = uint32_t(c1);
        c.edx = s2;
        if (n-- == 0) return 0;
        if (c2 != c1) {
            c.edx = c2 >= c1 ? 1u : 0xFFFFFFFFu;
            return int32_t(c.edx);
        }
        if (c2 == 0) return 0;
    }
}

// Com_DirName: a path copied into a static buffer (0x0098b2a0) and cut at its last \ or / (the later of the two, by
// the C library's strrchr), and returned; ecx and edx as the second strrchr leaves them
uint32_t Com_DirName(uint32_t path) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kBuffer = 0x0098B2A0;
    constexpr uint32_t kStrrchr = 0x001EFD40;
    c.edx = kBuffer - path;
    uint32_t i = 0;
    do {
        at<uint8_t>(kBuffer, i) = at<uint8_t>(path, i);
    } while (at<uint8_t>(path, i++) != 0);
    c.ecx &= ~0xFFu;
    c.eax = path + i;
    const uint32_t back = CallScratch(kStrrchr, {}, {kBuffer, 0x5C});
    uint32_t cut = CallScratch(kStrrchr, {}, {kBuffer, 0x2F});
    if (back > cut) cut = back;
    if (cut != 0) at<uint8_t>(cut, 0) = 0;
    return kBuffer;
}

// AxisCopy: a 3x3 axis copied; ecx the last float and edx the one before it, as the game leaves them
void AxisCopy(uint32_t in, uint32_t out) {
    X86Context& c = *t_ctx;
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = at<uint32_t>(in, i * 4);
        at<uint32_t>(out, i * 4) = c.edx;
    }
    c.ecx = at<uint32_t>(in, 0x20);
    at<uint32_t>(out, 0x20) = c.ecx;
}

// MatrixTranspose: a 3x3 matrix transposed into out (copied in the game's order); ecx the last float and edx the one
// before it, as the game leaves them
void MatrixTranspose(uint32_t in, uint32_t out) {
    X86Context& c = *t_ctx;
    static constexpr uint32_t kFrom[8] = {0, 3, 6, 1, 4, 7, 2, 5};
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = at<uint32_t>(in, kFrom[i] * 4);
        at<uint32_t>(out, i * 4) = c.edx;
    }
    c.ecx = at<uint32_t>(in, 0x20);
    at<uint32_t>(out, 0x20) = c.ecx;
}

// FS_IsCfgMenuOrDatFile: whether a file extension (past a leading dot) is "cfg" (by the C library's compare at
// 0x001f1443), "menu" or "dat" (Q_stricmpn, without case). ecx and edx as the last call leaves them
uint32_t FS_IsCfgMenuOrDatFile(uint32_t name) {
    if (at<uint8_t>(name, 0) == 0x2E) name++;
    if (CallScratch(0x001F1443, {}, {name, 0x00837FC0}) == 0) return 1;
    if (name == 0) return 0;
    if (CallScratch(0x000441C0, {}, {name, 0x00837FB8, 99999}) == 0) return 1;
    return CallScratch(0x000441C0, {}, {name, 0x00837FB4, 99999}) == 0 ? 1 : 0;
}

// vtos: a vector printed as three whole numbers (truncated) into the next of eight static buffers of 0x20 bytes
// (0x0098ba68, the next one's index at 0x0098bb68) and returned; ecx and edx as Com_sprintf leaves them
uint32_t vtos(uint32_t v) {
    const uint32_t index = title_global<uint32_t>(0x0098BB68);
    const int32_t y = sse_cvtt(at<float>(v, 4));
    const uint32_t buffer = 0x0098BA68 + index * 0x20;
    title_global<uint32_t>(0x0098BB68) = (index + 1) & 7;
    const int32_t z = sse_cvtt(at<float>(v, 8));
    const int32_t x = sse_cvtt(at<float>(v, 0));
    X86Context& c = *t_ctx;
    c.esp -= 8;  // the game's frame (esi and edi saved)
    CallScratch(0x002A9460, {{&X86Context::eax, uint32_t(x)}, {&X86Context::ecx, uint32_t(z)}, {&X86Context::edx, uint32_t(y)},
                             {&X86Context::edi, buffer}, {&X86Context::esi, 0x20}},
                {0x00832864, uint32_t(x), uint32_t(y), uint32_t(z)});  // "(%i %i %i)"
    c.esp += 8;
    return buffer;
}

// AnglesToAxisLeft: angles made into an axis by AngleVectors (forward, right into the game's frame, up), the axis's
// second row the right vector negated (0 - each); xmm0 and xmm1 hold the last two negations as the game leaves them,
// eax, ecx and edx as AngleVectors leaves them
void AnglesToAxisLeft(uint32_t angles, uint32_t axis) {
    X86Context& c = *t_ctx;
    const uint32_t esp0 = c.esp;
    const uint32_t right = esp0 - 0x0C;
    c.esp = esp0 - 0x18;
    CallScratch(0x002A2AF0, {{&X86Context::ebx, axis}, {&X86Context::esi, axis + 0x18}, {&X86Context::edi, right}},
                {angles, axis});
    c.esp = esp0;
    const float zero = 0.0f;
    at<float>(axis, 0x0C) = zero - at<float>(right, 0);
    const float y = zero - at<float>(right, 4);
    const float z = zero - at<float>(right, 8);
    at<float>(axis, 0x10) = y;
    at<float>(axis, 0x14) = z;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0, c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = z;
    c.xmm[1].f[0] = y;
}

// AngleNormalize180Quantized: an angle (xmm0) cut to a short (360 / 65536 steps, 0x0083ebd8 and 0x0083ebd4) and put in
// (-180, 180]; eax the short, as the game leaves it
void AngleNormalize180Quantized() {
    X86Context& c = *t_ctx;
    float a = c.xmm[0].f[0] * g(0x0083EBD8);
    c.eax = uint32_t(sse_cvtt(a)) & 0xFFFF;
    a = float(int32_t(c.eax));
    a = a * g(0x0083EBD4);
    if (a > g(0x0083EB60)) a = a - g(0x0083EBCC);
    c.xmm[0].f[0] = a;
}

// AngleDeltaQuantized: xmm0 minus the angle on the stack, quantized and normalized as above
void AngleDeltaQuantized(float b) {
    X86Context& c = *t_ctx;
    c.xmm[0].f[0] = c.xmm[0].f[0] - b;
    AngleNormalize180Quantized();
}

// Rand_StepSeed: the game's random seed (0x008d5a70) stepped (times 0x343fd plus 0x269ec3) and its bits 17 to 31 used
// for a value between xmm1 and xmm0: xmm1 + (xmm0 - xmm1) * r / 32768 (0x0083ebc8); eax r, ecx r as a float
void Rand_StepSeed() {
    X86Context& c = *t_ctx;
    uint32_t& seed = title_global<uint32_t>(0x008D5A70);
    seed = seed * 0x343FDu + 0x269EC3u;
    c.eax = seed >> 17;
    const float r = float(int32_t(c.eax));
    c.ecx = Bits(r);  // popped from the slot r was stored in
    float v = c.xmm[0].f[0] - c.xmm[1].f[0];
    v = v * r;
    v = v / g(0x0083EBC8);
    c.xmm[0].f[0] = v + c.xmm[1].f[0];
}

// the length of a vector for the normalizers: the sum of the squares (x*x + y*y, then + z*z), its square root
float NormLength(uint32_t v, int n) {
    const float x = at<float>(v, 0), y = at<float>(v, 4);
    float sum = x * x;
    const float yy = y * y;
    sum = sum + yy;
    if (n == 3) {
        const float z = at<float>(v, 8);
        const float zz = z * z;
        sum = sum + zz;
    }
    return CrtSqrt(sum);
}

// VectorNormalize: v (esi) scaled to length 1 (1 / length, 0x0083eb20) unless its length is 0 (0x0083eafc); the
// length in xmm0, eax as the game leaves it (ah from its compare)
void VectorNormalize(uint32_t v) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    at<float>(v, 0) = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    const float z = inv * at<float>(v, 8);
    at<float>(v, 4) = y;
    at<float>(v, 8) = z;
}

// VectorNormalize2: v (esi) scaled to length 1 into out (edi), out 0 when its length is 0; the length in xmm0
void VectorNormalize2(uint32_t v, uint32_t out) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) {
        at<float>(out, 8) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 0) = 0.0f;
        return;
    }
    const float inv = g(0x0083EB20) / len;
    at<float>(out, 0) = at<float>(v, 0) * inv;
    at<float>(out, 4) = inv * at<float>(v, 4);
    at<float>(out, 8) = inv * at<float>(v, 8);
}

// Vec2Normalize: a 2D vector (esi) scaled to length 1 unless its length is 0; the length in xmm0
void Vec2Normalize(uint32_t v) {
    const float len = NormLength(v, 2);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    const float x = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    at<float>(v, 0) = x;
    at<float>(v, 4) = y;
}

// ByteToDir: one of the 162 normals of the direction table (0x008d52d8) copied to out, 0 0 0 for a byte out of range
// (xmm0 cleared); eax and edx as the game leaves them
void ByteToDir(int32_t b, uint32_t out) {
    X86Context& c = *t_ctx;
    if (b < 0 || b >= 0xA2) {
        for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
        at<float>(out, 0) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 8) = 0.0f;
        return;
    }
    const uint32_t e = 0x008D52D8 + uint32_t(b) * 12;
    at<uint32_t>(out, 0) = title_global<uint32_t>(e);
    c.edx = title_global<uint32_t>(e + 4);
    at<uint32_t>(out, 4) = c.edx;
    c.eax = title_global<uint32_t>(e + 8);
    at<uint32_t>(out, 8) = c.eax;
}

// Com_Filter: whether name matches the filter: "*" a run of anything up to the next literal part (found with
// Com_FilterFind 0x00293d20), "?" any one character, "[...]" one of a set of characters and ranges ("[[" a literal
// "["), others themselves; without casesensitive the characters are compared by the C library's toupper
// (0x001efd6d). The literal part after "*" is copied to a frame buffer as the game does
uint32_t Com_Filter(uint32_t filter, uint32_t name, uint32_t casesensitive) {
    auto upper = [](uint8_t ch) { return Wrap(CallScratch(0x001EFD6D, {}, {uint32_t(int32_t(int8_t(ch)))})); };
    auto same = [&](uint8_t a, uint8_t b) { return casesensitive ? a == b : upper(a) == upper(b); };
    while (at<uint8_t>(filter, 0) != 0) {
        const uint8_t f = at<uint8_t>(filter, 0);
        if (f == '*') {
            filter++;
            GuestArray<uint32_t, 0x40> buf({});
            uint32_t n = 0;
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0 && ch != '*' && ch != '?'; ch = at<uint8_t>(++filter, 0))
                at<uint8_t>(buf.addr(), n++) = ch;
            at<uint8_t>(buf.addr(), n) = 0;
            if (n == 0) continue;
            const uint32_t found = CallScratch(0x00293D20, {}, {name, buf.addr(), casesensitive});
            if (found == 0) return 0;
            name = found + n;
            continue;
        }
        if (f == '?') {
            filter++, name++;
            continue;
        }
        if (f == '[') {
            filter++;
            if (at<uint8_t>(filter, 0) == '[') continue;
            bool found = false;
            while (!found) {
                const uint8_t ch = at<uint8_t>(filter, 0);
                if (ch == 0) return 0;
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') return 0;
                const uint8_t hi = at<uint8_t>(filter, 2);
                if (at<uint8_t>(filter, 1) == '-' && hi != 0 && (hi != ']' || at<uint8_t>(filter, 3) == ']')) {
                    const uint8_t c = at<uint8_t>(name, 0);
                    if (casesensitive) {
                        found = int8_t(c) >= int8_t(ch) && int8_t(c) <= int8_t(hi);
                    } else {
                        const int32_t lo_u = upper(ch), c_u = upper(c);
                        if (c_u >= lo_u) {
                            const int32_t hi_u = upper(hi), c_u2 = upper(c);
                            found = c_u2 <= hi_u;
                        }
                    }
                    filter += 3;
                } else {
                    found = same(ch, at<uint8_t>(name, 0));
                    filter++;
                }
            }
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0; ch = at<uint8_t>(++filter, 0))
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') break;
            filter++, name++;
            continue;
        }
        if (!same(f, at<uint8_t>(name, 0))) return 0;
        filter++, name++;
    }
    return 1;
}
}  // namespace

// the value's low and high words on the stack
DECOMP_FUNC(002A9710) {
    ctx.eax = decomp::Long64Swap(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the value on the stack
DECOMP_FUNC(002A9780) {
    ctx.eax = decomp::LongSwap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value on the stack
DECOMP_FUNC(002A97C0) {
    ctx.eax = decomp::ShortSwap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// n in eax, s1 in ecx, s2 in edx
DECOMP_FUNC(002A9570) {
    ctx.eax = uint32_t(decomp::Q_strncmp(int32_t(ctx.eax), ctx.ecx, ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the path in eax
DECOMP_FUNC(002A8AE0) {
    ctx.eax = decomp::Com_DirName(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00294190) {
    decomp::AxisCopy(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00295020) {
    decomp::MatrixTranspose(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(0029AB20) {
    ctx.eax = decomp::FS_IsCfgMenuOrDatFile(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the vector in eax
DECOMP_FUNC(002B78B0) {
    ctx.eax = decomp::vtos(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack (AnglesToAxisLeft2, the same code twice)
DECOMP_FUNC(002A45B0) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack
DECOMP_FUNC(002A4610) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angle in xmm0
DECOMP_FUNC(00297470) {
    decomp::AngleNormalize180Quantized();
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b on the stack
DECOMP_FUNC(0029A020) {
    decomp::AngleDeltaQuantized(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the range in xmm0 and xmm1
DECOMP_FUNC(00293E10) {
    decomp::Rand_StepSeed();
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297770) {
    decomp::VectorNormalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out in edi
DECOMP_FUNC(002975C0) {
    decomp::VectorNormalize2(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297700) {
    decomp::Vec2Normalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the byte in eax, out in ecx
DECOMP_FUNC(00295B40) {
    decomp::ByteToDir(int32_t(ctx.eax), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Com_Filter: the filter in eax, the name and casesensitive on the stack
DECOMP_FUNC(00297280) {
    ctx.eax = decomp::Com_Filter(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_arrays.cpp ----
// More of the common engine's container helpers, the C++ library's code and the game's dynamic arrays: std::list head
// and node allocation and a node inserted before another, a vector's storage given back, a string map's three strings
// destroyed; the word arrays on the script small heap (reserved, resized, zeroed allocations), aligned zeroed
// allocations, and the script arrays from Scr_Alloc (filled allocations, assigned from another, resized, a 16-byte list
// node).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kScrAlloc = 0x002FB3D0;         // Scr_Alloc(size, alignment)
constexpr uint32_t kScrFree = 0x002F5E10;          // Scr_Free(block)
constexpr uint32_t kAllocIntFill = 0x0017AC00;     // DynArray_AllocInt_FillUndefined(count), stdcall
constexpr uint32_t kAllocBoolFill = 0x0017AC40;    // DynArray_AllocBool_FillUndefined(count), stdcall
constexpr uint32_t kUndefinedFloat = 0x00922EB8;   // the value new float slots get
constexpr uint32_t kUndefinedByte = 0x00922ED0;    // the value new byte slots get

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;

// a call into recompiled code with registers set for it, the arguments below the current esp; eax, ecx and edx left
// as the callee leaves them (ebx, esi, edi, ebp and esp put back)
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

// DynArray_Alloc24_FillUndefined: count 24-byte slots from Scr_Alloc, each of their six floats the undefined value
uint32_t Alloc24Fill(uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 24;
    const uint32_t p = CallS(kScrAlloc, {size, 4});
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 0x14;; c.ecx += 0x18) {
        if (c.ecx - 0x14 != 0) {
            for (uint32_t o = 0; o < 0x18; o += 4) {
                c.xmm[0].u[0] = title_global<uint32_t>(kUndefinedFloat);
                c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
                at<uint32_t>(c.ecx - 0x14, o) = c.xmm[0].u[0];
            }
        }
        if (c.ecx + 0x18 - 0x14 == c.edx) break;
    }
    c.ecx += 0x18;
    return p;
}

// DynArray_AllocBool_FillUndefined: count bytes from Scr_Alloc, each the undefined byte
uint32_t AllocBoolFill(uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t p = CallS(kScrAlloc, {count, 4});
    const uint32_t end = count + p;
    for (c.ecx = p; c.ecx != end; c.ecx++) {
        if (c.ecx != 0) {
            c.edx = (c.edx & ~0xFFu) | title_global<uint8_t>(kUndefinedByte);
            at<uint8_t>(c.ecx, 0) = uint8_t(c.edx);
        }
    }
    return p;
}

// DynArray_Assign4 / DynArray_AssignBytes: the array's data given back to Scr_Free, then a copy of `other`: new data
// of its capacity (filled), its count's elements copied; an empty `other` leaves the array cleared
uint32_t Assign(uint32_t array, uint32_t other, bool bytes) {
    X86Context& c = *t_ctx;
    if (const uint32_t old = at<uint32_t>(array, 0); old != 0) CallS(kScrFree, {old}, {{kEax, old}});
    if (at<uint32_t>(other, 8) == 0) {
        at<uint32_t>(array, 0) = 0;
        at<uint32_t>(array, 8) = 0;
        at<uint32_t>(array, 4) = 0;
        return 0;
    }
    const uint32_t data = CallS(bytes ? kAllocBoolFill : kAllocIntFill, {at<uint32_t>(other, 4)}, {{kEcx, array}});
    c.edx = at<uint32_t>(other, 8);
    for (c.ecx = 0; int32_t(c.ecx) < int32_t(c.edx); c.ecx++) {
        if (bytes) {
            c.edx = at<uint32_t>(other, 0);
            c.edx = (c.edx & ~0xFFu) | at<uint8_t>(c.edx, c.ecx);
            at<uint8_t>(data, c.ecx) = uint8_t(c.edx);
        } else {
            c.edx = at<uint32_t>(at<uint32_t>(other, 0), c.ecx * 4);
            at<uint32_t>(data, c.ecx * 4) = c.edx;
        }
        c.edx = at<uint32_t>(other, 8);
    }
    at<uint32_t>(array, 0) = data;
    at<uint32_t>(array, 8) = at<uint32_t>(other, 8);
    c.ecx = at<uint32_t>(other, 4);
    at<uint32_t>(array, 4) = c.ecx;
    return at<uint32_t>(other, 8);
}

// std_list_BuyNode16: a node (next, prev, then the 16-byte value read through `value`) from Scr_Alloc
uint32_t BuyNode16(uint32_t next, uint32_t prev, uint32_t value) {
    X86Context& c = *t_ctx;
    const uint32_t node = CallS(kScrAlloc, {0x18, 4});
    if (node == 0) return 0;
    at<uint32_t>(node, 0) = next;
    at<uint32_t>(node, 4) = prev;
    c.ecx = node + 8;
    for (uint32_t o = 0; o < 0x10; o += 4) at<uint32_t>(c.ecx, o) = at<uint32_t>(value, o);
    c.edx = at<uint32_t>(value, 0xC);
    return node;
}

// DynArray_Resize4: the count set to n; past the capacity, new (unfilled) data of the given capacity from Scr_Alloc,
// the old words copied over and the old data freed; within it, the old count left in the first argument's slot
uint32_t Resize4(uint32_t array, uint32_t n, uint32_t capacity, uint32_t esp0) {
    X86Context& c = *t_ctx;
    if (n <= at<uint32_t>(array, 4)) {
        const uint32_t old = at<uint32_t>(array, 8);
        at<uint32_t>(array, 8) = n;
        kernel::W32(esp0 + 4, old);
        return old;
    }
    const uint32_t data = CallS(kScrAlloc, {capacity * 4, 4});
    for (c.eax = 0;; c.eax++) {
        c.ecx = std::min(at<uint32_t>(array, 8), n);
        if (c.eax >= c.ecx) break;
        c.edx = at<uint32_t>(array, 0);
        c.ecx = at<uint32_t>(c.edx, c.eax * 4);
        at<uint32_t>(data, c.eax * 4) = c.ecx;
    }
    c.eax = at<uint32_t>(array, 0);
    if (c.eax != 0) CallS(kScrFree, {c.eax}, {{kEax, c.eax}});
    at<uint32_t>(array, 4) = capacity;
    at<uint32_t>(array, 0) = data;
    at<uint32_t>(array, 8) = n;
    return c.eax;
}
}  // namespace
}  // namespace

// DynArray_Alloc24_FillUndefined(count, unused): stdcall
DECOMP_FUNC(0017AB70) {
    ctx.eax = decomp::Alloc24Fill(decomp::Arg(ctx, 0));
    ctx.esp += 12;
}

// DynArray_AllocBool_FillUndefined(count): stdcall
DECOMP_FUNC(0017AC40) {
    ctx.eax = decomp::AllocBoolFill(decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// DynArray_Assign4: the array in ecx, the other on the stack (removed by the function)
DECOMP_FUNC(0017BA30) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), false);
    ctx.esp += 8;
}

// DynArray_AssignBytes: the same for bytes
DECOMP_FUNC(0017BB40) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), true);
    ctx.esp += 8;
}

// std_list_BuyNode16(next, prev, value): stdcall
DECOMP_FUNC(0017BC40) {
    ctx.eax = decomp::BuyNode16(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 16;
}

// DynArray_Resize4: the array in ecx, the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017BCA0) {
    ctx.eax = decomp::Resize4(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// ---- from qcommon_cmd.cpp ----
// The common engine's command line and commands: the command line split into lines, its "set" lines run as cvars
// and the rest added to the command buffer, the safe-mode lines, the cvar restart, the event queue's push, a file
// name's base, the vstr command, the parser's next token on the line, and the server's cheat commands (god, noclip,
// notarget, ufo, where, setspawnpt); the command, cvar, network channel and localization setup, and a file list
// freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kStricmpn = 0x000441C0;       // Q_stricmpn(a, b, n)
constexpr uint32_t kAtoi = 0x001EEB81;           // the C library's atoi
constexpr uint32_t kStrncpy = 0x001EED80;        // the C library's strncpy
constexpr uint32_t kCvarSet2 = 0x0029C030;       // Cvar_Set2(name, value, force)
constexpr uint32_t kCvarGet = 0x0029C2D0;        // Cvar_Get(name, default, flags)
constexpr uint32_t kVa = 0x002A93D0;             // va(format, ...)
constexpr uint32_t kTokenize = 0x002AA8B0;       // Cmd_TokenizeString(eax text; 0)
constexpr uint32_t kComParseExt = 0x002B0250;    // COM_ParseExt(data_p, allowLineBreaks)
constexpr uint32_t kVtos = 0x002B78B0;           // vtos(eax vector)
constexpr uint32_t kSendServerCommand = 0x002BFFD0;  // SV_GameSendServerCommand(eax text; client)

constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kSafe = 0x00837D84;           // "safe"
constexpr uint32_t kCvarRestart = 0x00837D74;    // "cvar_restart"

constexpr uint32_t kConsoleLines = 0x0093FCF8;   // com_consoleLines: 0x20 line pointers
constexpr uint32_t kNumConsoleLines = 0x009403E0;
constexpr uint32_t kCmdArgc = 0x00934248;
constexpr uint32_t kCmdArgv = 0x0092DF90;
constexpr uint32_t kSafeModeDefault = 0x0095F594;
constexpr uint32_t kCheats = 0x00954F34;         // whether cheats are allowed
constexpr uint32_t kParseInfo = 0x008D4CA0;      // the parser's current state

uint32_t Argv(uint32_t i) { return title_global<uint32_t>(kCmdArgv + i * 4); }
uint32_t Argc() { return title_global<uint32_t>(kCmdArgc); }
uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// a server command (a print) sent to an entity's client: va(format, arg), then SV_GameSendServerCommand
void SendPrint(uint32_t client, uint32_t format, uint32_t arg, bool has_arg) {
    const uint32_t text = has_arg ? CallScratch(kVa, {}, {format, arg}) : CallScratch(kVa, {}, {format});
    CallScratch(kSendServerCommand, {{&X86Context::eax, text}}, {client});
}
}  // namespace

// Com_SafeMode: whether a console line's command is "safe" or "cvar_restart" (that line then emptied, 1 returned),
// else the default. ecx and edx as the game leaves them
uint32_t Com_SafeMode() {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        CallScratch(kTokenize, {{&X86Context::eax, title_global<uint32_t>(kConsoleLines + i * 4)}}, {0});
        uint32_t cmd = Argc() == 0 ? kEmpty : Argv(0);
        if (cmd != 0) {
            if (CallScratch(kStricmpn, {}, {cmd, kSafe, 0x1869F}) == 0) goto found;
            cmd = Argv(0);
        }
        ctx.ecx = Argc();
        if (ctx.ecx == 0) cmd = kEmpty;
        if (cmd != 0 && CallScratch(kStricmpn, {}, {cmd, kCvarRestart, 0x1869F}) == 0) goto found;
        continue;
    found:
        at<uint8_t>(title_global<uint32_t>(kConsoleLines + i * 4), 0) = 0;
        return 1;
    }
    return title_global<uint32_t>(kSafeModeDefault);
}

// Com_ParseOnLine: the parser's next token on this line: a token put back is given again (its position restored
// when it was saved), else COM_ParseExt without line breaks
uint32_t Com_ParseOnLine(uint32_t data_p) {
    X86Context& ctx = *t_ctx;
    const uint32_t pi = title_global<uint32_t>(kParseInfo);
    ctx.edx = at<uint32_t>(pi, 0x84);
    if (ctx.edx != 0) {
        ctx.edx = at<uint32_t>(pi, 0x88);
        at<uint32_t>(pi, 0x84) = 0;
        if (ctx.edx == 0) return pi;
        ctx.edx = at<uint32_t>(pi, 0x98);
        at<uint32_t>(data_p, 0) = ctx.edx;
        ctx.edx = at<uint32_t>(pi, 0x94);
        at<uint32_t>(pi, 0x80) = ctx.edx;
    }
    return CallScratch(kComParseExt, {}, {data_p, 0});
}

// Cmd_SetSpawnPt_f: "setspawnpt n": the argument copied (0x7f characters at most) into the game's frame and read as
// a number, which nothing keeps
void Cmd_SetSpawnPt_f(uint32_t entry) {
    if (Argc() != 2) {
        t_ctx->eax = Argc();
        return;
    }
    const uint32_t buf = entry - 0x80;
    GameEsp esp(buf);
    CallScratch(kStrncpy, {}, {buf, Argv(1), 0x7F});
    t_ctx->esp = buf - 0x0C;
    at<uint8_t>(buf, 0x7F) = 0;
    CallScratch(kAtoi, {}, {buf});
}

// Cmd_Where_f: the player's origin sent to its client and kept as text (in single player only)
void Cmd_Where_f(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x0093FCD8);
    ctx.ecx = at<uint32_t>(ctx.eax, 0x20);
    if (ctx.ecx != 0) return;
    ctx.eax = at<uint32_t>(ent, 0x23C);
    if (ctx.eax == 0) return;
    const uint32_t client = at<uint32_t>(ent, 0x224);
    const uint32_t text = CallScratch(kVtos, {{&X86Context::eax, ctx.eax}}, {});
    SendPrint(client, 0x0083BCBC, text, true);
    uint32_t src = CallScratch(kVtos, {{&X86Context::eax, at<uint32_t>(ent, 0x23C)}}, {});
    uint32_t dst = 0x00947F18;
    for (;;) {
        const uint8_t c = at<uint8_t>(src, 0);
        ctx.ecx = Lo8(ctx.ecx, c);
        src++;
        at<uint8_t>(dst, 0) = c;
        dst++;
        if (c == 0) break;
    }
    ctx.eax = src, ctx.edx = dst;
}
namespace {
// the cheat commands' common check: cheats allowed and the player alive, else a message why not
bool CheatAllowed(uint32_t ent) {
    if (title_global<uint32_t>(kCheats) == 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD78, 0, false);
        return false;
    }
    if (int32_t(at<uint32_t>(ent, 0x350)) <= 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD58, 0, false);
        return false;
    }
    return true;
}
}  // namespace

// Cmd_UFO_f: the client's ufo flag toggled, with its message
void Cmd_UFO_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x588);
    at<uint32_t>(client, 0x588) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x0083BCD4 : 0x0083BCC8, true);
}

// Cmd_Noclip_f: the client's noclip flag toggled, the global noclip byte set to match, with its message
void Cmd_Noclip_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x584);
    title_global<uint8_t>(0x0095F679) = on ? 0 : 1;
    at<uint32_t>(client, 0x584) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x00831D78 : 0x00831D68, true);
}

// Cmd_Notarget_f: the entity's notarget flag (2) toggled, the global notarget byte set to match, with its message
void Cmd_Notarget_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 2;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F67A) = (flags & 2) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 2) ? 0x0083BCE0 : 0x0083BCF0, true);
}

// Cmd_God_f: the entity's god flag (1) toggled, the global god byte set to match, with its message
void Cmd_God_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 1;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F678) = (flags & 1) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 1) ? 0x0083BD04 : 0x0083BD14, true);
}

// Netchan_Init: the two network cvars made (flags 0x100) and the channel state (0x49e words) cleared. eax and ecx
// 0 as the clear leaves them
void Netchan_Init() {
    X86Context& ctx = *t_ctx;
    title_global<uint32_t>(0x00927C30) = CallScratch(kCvarGet, {}, {0x00833C5C, 0x0082E098, 0x100});
    title_global<uint32_t>(0x00935118) = CallScratch(kCvarGet, {}, {0x00833C50, 0x0082E098, 0x100});
    for (uint32_t i = 0; i < 0x49E; i++) title_global<uint32_t>(0x00928590 + i * 4) = 0;
    ctx.eax = 0, ctx.ecx = 0;
}

// Loc_Init: the localization cvar made, the language flag set for languages 8 to 12, the language cvar set, then
// the localized strings loaded (0x2ca5e0)
void Loc_Init() {
    CallScratch(kCvarGet, {}, {0x0083349C, 0x0082E098, 0x21});
    const int32_t lang = int32_t(at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20));
    title_global<uint32_t>(0x0093E750) = lang >= 8 && lang <= 12 ? 1 : 0;
    CallScratch(kCvarSet2, {}, {0x00833484, 0x0082E058, 1});
    CallScratch(0x002CA5E0, {}, {});
}
}  // namespace

DECOMP_FUNC(002999E0) {
    ctx.eax = decomp::Com_SafeMode();
    decomp::ReturnCdecl(ctx);
}

// the text pointer in ecx
DECOMP_FUNC(002B9080) {
    ctx.eax = decomp::Com_ParseOnLine(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024D200) {
    decomp::Cmd_SetSpawnPt_f(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00250A10) {
    decomp::Cmd_Where_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251450) {
    decomp::Cmd_UFO_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002514F0) {
    decomp::Cmd_Noclip_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002515A0) {
    decomp::Cmd_Notarget_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251640) {
    decomp::Cmd_God_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0CE0) {
    decomp::Netchan_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CA9E0) {
    decomp::Loc_Init();
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_containers.cpp ----
// The common engine's small container helpers, most of them the C++ library's code built into the game: the red-black
// tree of std::map and std::set (rotations, an iterator stepped forward or back, a subtree's first and last node; the
// trees differ only in where a node keeps its "is the head" byte), bit sets of 256 and 512 bits and their iterators,
// a handle table's reset, a key list's search, word copies, a 32-byte hash compare, a vector of strings' size, a 64-bit
// mask's words unpacked, small vector helpers (a test for zero, a copy, a scale) and the identity matrix, the library's
// word fills and copies, and a box grown by a point lane by lane; the dynamic arrays' push, resizes and filled
// allocation, the pointer vector's push and resize, std::list's clear and head node and a range of std::string
// destroyed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a 16-byte load into an SSE register (movaps)
void Load(X86Xmm& x, uint32_t addr) {
    for (int i = 0; i < 4; i++) x.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
}
}  // namespace

// std::fill of words: [first, last) set to *value. eax and ecx last, edx value when anything is filled
void std_Fill4(X86Context& c, uint32_t first, uint32_t last, uint32_t value) {
    c.eax = first, c.ecx = last;
    if (first == last) return;
    c.edx = value;
    for (; c.eax != last; c.eax += 4) at<uint32_t>(c.eax, 0) = at<uint32_t>(value, 0);
}

// std::copy_backward of words (first, last and dest on the stack): returns the copy's start in eax; ecx first and edx
// first too when anything is copied, else ecx last and edx first
uint32_t std_CopyBackward4(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    c.ecx = last, c.edx = first;
    while (c.ecx != first) {
        const uint32_t v = at<uint32_t>(c.ecx, uint32_t(-4));
        c.ecx -= 4;
        dest -= 4;
        at<uint32_t>(dest, 0) = v;
    }
    return dest;
}

// std::uninitialized_copy of words: [first, last) to dest (no stores through a null dest, which still moves on);
// returns dest's end. ecx last and edx last
uint32_t std_UninitializedCopy4(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    c.ecx = first, c.edx = last;
    while (c.ecx != last) {
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(c.ecx, 0);
        c.ecx += 4;
        dest += 4;
    }
    return dest;
}

// std::uninitialized_fill_n of words: count words at dest set to *value (no stores through a null dest); returns
// dest's end, or 0 for no words. ecx 0 and edx value when anything is filled
uint32_t std_UninitializedFillN4(X86Context& c, uint32_t dest, uint32_t count, uint32_t value) {
    if (count == 0) return 0;
    c.edx = value;
    for (c.ecx = count; c.ecx != 0; c.ecx--) {
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(value, 0);
        dest += 4;
    }
    return dest;
}

// Bounds_AddPointSplit: mins (ecx) = minps(mins, p) and maxs (eax) = maxps(maxs, p) for the point p (all three 16
// bytes, aligned) lane by lane, as the SSE instructions do (p's lane when either is NaN or they are equal); xmm0 p and
// xmm1 the new maxs, as the game leaves them
void Bounds_AddPointSplit(X86Context& c, uint32_t mins, uint32_t maxs, uint32_t p) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    Load(x0, p);
    Load(x1, mins);
    for (int i = 0; i < 4; i++) if (!(x1.f[i] < x0.f[i])) x1.u[i] = x0.u[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(mins, uint32_t(i) * 4) = x1.u[i];
    Load(x0, p);
    Load(x1, maxs);
    for (int i = 0; i < 4; i++) if (!(x1.f[i] > x0.f[i])) x1.u[i] = x0.u[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(maxs, uint32_t(i) * 4) = x1.u[i];
    c.edx = p;
}
namespace {
constexpr uint32_t kUndefinedInt = 0x00922EC0;      // the value new int slots get

uint32_t WithLowByte(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// the first min(count, n) words (or bytes) of an array copied to dest (the game's loop: ecx left at the bound, edx
// or dl at the last value copied); eax the index at the end
void CopyHead(X86Context& c, uint32_t array, uint32_t dest, uint32_t n, uint32_t size) {
    uint32_t i = 0;
    for (;;) {
        c.ecx = std::min(at<uint32_t>(array, 8), n);
        if (i >= c.ecx) break;
        if (size == 4) {
            c.edx = at<uint32_t>(at<uint32_t>(array, 0), i * 4);
            at<uint32_t>(dest, i * 4) = c.edx;
        } else {
            c.edx = WithLowByte(c.edx, at<uint8_t>(at<uint32_t>(array, 0), i));
            at<uint8_t>(dest, i) = uint8_t(c.edx);
        }
        i++;
    }
    c.eax = i;
}

// the array's old data given back to Scr_Free (when there is any), then the new data and capacity set
void ReplaceData(X86Context& c, uint32_t array, uint32_t data, uint32_t capacity) {
    c.eax = at<uint32_t>(array, 0);
    if (c.eax != 0) CallScratch(kScrFree, {}, {c.eax});
    at<uint32_t>(array, 4) = capacity;
    at<uint32_t>(array, 0) = data;
}

// DynArray_ResizeInt: the count set to n: new slots set to the undefined value; past the capacity, new data of the
// given capacity (filled), the old words copied over and the old data freed
void DynArray_ResizeInt(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity) {
    if (n > at<uint32_t>(array, 4)) {
        const uint32_t data = CallScratch(kAllocIntFill, {{&X86Context::ecx, array}}, {capacity});
        CopyHead(c, array, data, n, 4);
        ReplaceData(c, array, data, capacity);
    } else {
        c.eax = at<uint32_t>(array, 8);
        if (n > c.eax) {
            c.eax = at<uint32_t>(array, 0) + c.eax * 4;
            c.ecx = at<uint32_t>(array, 0) + n * 4;
            for (; c.eax != c.ecx; c.eax += 4) {
                c.edx = title_global<uint32_t>(kUndefinedInt);
                at<uint32_t>(c.eax, 0) = c.edx;
            }
        }
    }
    at<uint32_t>(array, 8) = n;
}

// DynArray_ResizeBytes: the same for a byte array: new data from Scr_Alloc, all of it set to the undefined byte
void DynArray_ResizeBytes(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity) {
    if (n > at<uint32_t>(array, 4)) {
        const uint32_t data = CallScratch(kScrAlloc, {}, {capacity, 4});
        c.ecx = data + capacity;
        for (c.eax = data; c.eax != c.ecx; c.eax++) {
            c.edx = WithLowByte(c.edx, title_global<uint8_t>(kUndefinedByte));
            at<uint8_t>(c.eax, 0) = uint8_t(c.edx);
        }
        CopyHead(c, array, data, n, 1);
        ReplaceData(c, array, data, capacity);
    } else {
        c.eax = at<uint32_t>(array, 8);
        if (n > c.eax) {
            c.eax += at<uint32_t>(array, 0);
            c.ecx = at<uint32_t>(array, 0) + n;
            for (; c.eax != c.ecx; c.eax++) {
                c.edx = WithLowByte(c.edx, title_global<uint8_t>(kUndefinedByte));
                at<uint8_t>(c.eax, 0) = uint8_t(c.edx);
            }
        }
    }
    at<uint32_t>(array, 8) = n;
}

// DynArray_ResizeBytesNoFill: the count set to n, new data (unfilled) past the capacity; within it, the old count is
// left in the first argument's slot (the game's reuse of it)
void DynArray_ResizeBytesNoFill(X86Context& c, uint32_t array, uint32_t n, uint32_t capacity, uint32_t esp0) {
    if (n <= at<uint32_t>(array, 4)) {
        c.eax = at<uint32_t>(array, 8);
        at<uint32_t>(array, 8) = n;
        kernel::W32(esp0 + 4, c.eax);
        return;
    }
    const uint32_t data = CallScratch(kScrAlloc, {}, {capacity, 4});
    CopyHead(c, array, data, n, 1);
    ReplaceData(c, array, data, capacity);
    at<uint32_t>(array, 8) = n;
}

// DynArray_AllocInt_FillUndefined: count words from Scr_Alloc, each set to the undefined value
uint32_t DynArray_AllocInt_FillUndefined(X86Context& c, uint32_t count) {
    const uint32_t data = CallScratch(kScrAlloc, {}, {count * 4, 4});
    c.edx = data + count * 4;
    for (c.ecx = data; c.ecx != c.edx; c.ecx += 4) at<uint32_t>(c.ecx, 0) = title_global<uint32_t>(kUndefinedInt);
    return data;
}
}  // namespace
}  // namespace

// the array in ecx; the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017B9A0) {
    decomp::DynArray_ResizeInt(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BAA0) {
    decomp::DynArray_ResizeBytes(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BF40) {
    decomp::DynArray_ResizeBytesNoFill(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the count on the stack (removed by the function); ecx not used
DECOMP_FUNC(0017AC00) {
    ctx.eax = decomp::DynArray_AllocInt_FillUndefined(ctx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// std_Fill4: first, last and the value's address on the stack
DECOMP_FUNC(0017B630) {
    decomp::std_Fill4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_CopyBackward4: first, last and dest on the stack
DECOMP_FUNC(0017B650) {
    ctx.eax = decomp::std_CopyBackward4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedCopy4: first, last and dest on the stack
DECOMP_FUNC(0017BBB0) {
    ctx.eax = decomp::std_UninitializedCopy4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedFillN4: dest, the count and the value's address on the stack
DECOMP_FUNC(0017C180) {
    ctx.eax = decomp::std_UninitializedFillN4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_vector_UfillN4: std_UninitializedFillN4 of dest, the count and the value's address on the stack (removed by the
// function); returns dest + count words whatever it returned
DECOMP_FUNC(0017CBE0) {
    using decomp::Arg;
    ctx.ecx = Arg(ctx, 2);  // the game's last mov ecx before the call: kept when nothing is filled
    decomp::std_UninitializedFillN4(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.eax = Arg(ctx, 0) + Arg(ctx, 1) * 4;
    ctx.esp += 0x10;
}

// Bounds_AddPointSplit: mins in ecx, maxs in eax, the point on the stack
DECOMP_FUNC(0029EA20) {
    decomp::Bounds_AddPointSplit(ctx, ctx.ecx, ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

// std_list_BuyHead: a list's head node (0x18 bytes from Scr_Alloc) linked to itself
uint32_t std_list_BuyHead(X86Context& c) {
    const uint32_t node = CallScratch(kScrAlloc, {}, {0x18, 4});
    if (node != 0) at<uint32_t>(node, 0) = node;
    c.ecx = node + 4;
    if (c.ecx != 0) at<uint32_t>(c.ecx, 0) = node;
    return node;
}
}  // namespace
}  // namespace

DECOMP_FUNC(0017BC80) {
    ctx.eax = decomp::std_list_BuyHead(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_cvar.cpp ----
// Console variables: a string copied into the zone, a cvar got (made with its value and flags, or an existing one's
// flags and reset value updated), the cheat cvars put back to their reset values, and the "toggle" and "reset"
// commands.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx (and the stack) as the game leaves them.
namespace decomp {
namespace {
constexpr uint32_t kArgc = 0x00934248;           // cmd_argc
constexpr uint32_t kArgv = 0x0092DF90;           // cmd_argv
constexpr uint32_t kCvarFindVar = 0x00299710;

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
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

uint32_t R(uint32_t a) { return kernel::R32(a); }
uint8_t R8_qcommon_cvar(uint32_t a) { return kernel::G<uint8_t>(a); }
void Wr(uint32_t a, uint32_t v) { kernel::W32(a, v); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

struct Saved {
    X86Context& c;
    uint32_t ebx, esi, edi, ebp;
    explicit Saved(X86Context& c_) : c(c_), ebx(c_.ebx), esi(c_.esi), edi(c_.edi), ebp(c_.ebp) {}
    ~Saved() { c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp; }
};

// the compiler's inline strcmp of eax's text against q's, two bytes a loop, each byte through the low bytes of a and
// of ecx; eax the result (0, or -1 / 1 by the first differing byte)
void InlineStrcmp(X86Context& c, uint32_t X86Context::*q, uint32_t X86Context::*a) {
    for (;;) {
        uint8_t v = R8_qcommon_cvar(c.eax);
        Low(c.*a, v);
        Low(c.ecx, v);
        if (v != R8_qcommon_cvar(c.*q)) {
            c.eax = v < R8_qcommon_cvar(c.*q) ? 0xFFFFFFFFu : 1u;
            return;
        }
        if (v == 0) break;
        v = R8_qcommon_cvar(c.eax + 1);
        Low(c.*a, v);
        Low(c.ecx, v);
        if (v != R8_qcommon_cvar(c.*q + 1)) {
            c.eax = v < R8_qcommon_cvar(c.*q + 1) ? 0xFFFFFFFFu : 1u;
            return;
        }
        c.eax += 2;
        c.*q += 2;
        if (v == 0) break;
    }
    c.eax = 0;
}
}  // namespace

// Cvar_Toggle_f: "toggle <cvar>" sets it to 1 when its integer is 0, else 0 ("%i"); "toggle <cvar> <a> <b> ..." sets
// it to the value after the one it has, or to the first listed when it has none of them (the last listed has none
// after it: "", as the game reads past the arguments). Nothing with no cvar named. The game keeps the cvar's text in
// ecx's pushed slot, so ecx comes back as that text (or as it came in, with one or no arguments).
void Cvar_Toggle_f(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t slot = esp0 - 4;
    Wr(slot, c.ecx);
    c.eax = R(kArgc);
    if (int32_t(c.eax) < 2) {
        c.ecx = R(slot);
        c.esp = esp0 + 4;
        return;
    }
    c.esp = esp0 - 8;
    if (c.eax == 2) {
        c.eax = R(kArgv + 4);
        const uint32_t var = Raw(kCvarFindVar, {c.eax});
        c.xmm[0].u[0] = c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        if (var != 0) c.xmm[0].f[0] = at<float>(var, 0x1C);
        c.ecx = R(kArgc);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.eax = c.eax == 0 ? 1 : 0;
        c.esi = c.ecx > 1 ? R(kArgv + 4) : kEmpty;
        c.esp -= 4;
        Wr(c.esp, 0);  // va's last argument, left as Cvar_Set2's force
        const uint32_t text = Raw(kVa, {0x0082DED4, c.eax});  // "%i"
        Raw(kCvarSet2, {c.esi, text});
        c.esp += 4;
        c.ecx = R(slot);
        c.esp = esp0 + 4;
        return;
    }
    c.eax = c.eax > 1 ? R(kArgv + 4) : kEmpty;
    Raw(kCvarFindVar, {c.eax});
    Wr(slot, c.eax == 0 ? kEmpty : (c.ecx = R(c.eax + 4)));
    c.ebp = R(kArgc);
    c.edi = 2;
    c.edx = c.ebp - 1;
    c.esp = esp0 - 0x14;
    if (int32_t(c.edx) > int32_t(c.edi)) {
        do {
            c.esi = c.edi < c.ebp ? R(c.edi * 4 + kArgv) : kEmpty;
            c.eax = R(slot);
            InlineStrcmp(c, &X86Context::esi, &X86Context::ebx);
            if (c.eax == 0) {
                // the value after the one it has
                c.eax = c.edi + 1;
                c.eax = c.eax < c.ebp ? R(c.eax * 4 + kArgv) : kEmpty;
                c.ecx = c.ebp > 1 ? R(kArgv + 4) : kEmpty;
                Raw(kCvarSet2, {c.ecx, c.eax, 0});
                c.ecx = R(slot);
                c.esp = esp0 + 4;
                return;
            }
            c.edi++;
        } while (int32_t(c.edi) < int32_t(c.edx));
    }
    c.ecx = c.ebp > 2 ? R(kArgv + 8) : kEmpty;
    c.eax = c.ebp > 1 ? R(kArgv + 4) : kEmpty;
    Raw(kCvarSet2, {c.eax, c.ecx, 0});
    c.ecx = R(slot);
    c.esp = esp0 + 4;
}
}  // namespace

DECOMP_FUNC(0029E4D0) { decomp::Cvar_Toggle_f(ctx); }

// ---- from qcommon_fs.cpp ----
// The common engine's byte order helpers (the Xbox's little-endian "no swap" ones), the double-byte character sets'
// lead and trail byte tests the localized text uses (Korean KSC 5601, Japanese Shift-JIS, Chinese Big5 and GB 2312),
// two small constructors, a pak's top zone and its zone by key, the int hash map's lookup of a value, a vector
// scaled, a direction's byte, a string cleaned to lower case, a value taken out of a pointer array, the localization
// file's keywords and extensions, the pak's load progress, state, loaded zones, zones by name and zone stack, the
// axes of a yaw and of angles, and a vector's angles into out; also a 4x4 matrix's axes, the node ring, angles
// wrapped near another, a random point in the unit circle, the plane through three points, a string searched for
// another, a localization line's comment cut, a message's string line read, and 4x3 matrix products; also a
// localized string looked up by name, and a localization file's next line read.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kStdExceptionVtable = 0x00827904;
constexpr uint32_t kIntHashMap = 0x0095FE00;  // the int hash map IntHashMap_FindValue looks in (its end node +8)
constexpr uint32_t kIntHashMapFind = 0x00014E40;
constexpr uint32_t kByteDirs = 0x008D52D8;  // bytedirs: 0xa2 directions of 3 floats
constexpr uint32_t kToLower = 0x001EED48;
constexpr uint32_t kZoneMapFind = 0x000249A0;

// a movss load: the float in lane 0, the others cleared
void LoadSs(X86Xmm& x, uint32_t bits) {
    x.u[0] = bits;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// al set to 1 or 0, the rest of eax kept (the game's mov al / xor al)
uint32_t SetAl(uint32_t eax, bool v) { return (eax & ~0xFFu) | (v ? 1u : 0u); }
}  // namespace

// Loc_IsKsc5601Punct: a KSC 5601 punctuation character (0xa1a1 to 0xa1ad)
bool Loc_IsKsc5601Punct(uint32_t c) { return c > 0xA1A0 && c < 0xA1AE; }

// Loc_IsShiftJisPunct: a Shift-JIS punctuation character (0x8140 to 0x8151)
bool Loc_IsShiftJisPunct(uint32_t c) { return c >= 0x8140 && c < 0x8152; }

// Loc_IsBig5Punct: a Big5 punctuation character (0xa140 to 0xa153)
bool Loc_IsBig5Punct(uint32_t c) { return c >= 0xA140 && c < 0xA154; }

// Loc_IsKsc5601Char: a KSC 5601 Hangul pair: lead 0xb0 to 0xc8, trail 0xa1 to 0xfe
bool Loc_IsKsc5601Char(uint8_t lead, uint8_t trail) {
    return lead >= 0xB0 && lead <= 0xC8 && trail > 0xA0 && trail < 0xFF;
}

// Loc_IsShiftJisChar: a Shift-JIS pair: lead 0x81 to 0x9f or 0xe0 to 0xef, trail 0x40 to 0x7e or 0x80 to 0xfc
bool Loc_IsShiftJisChar(uint8_t lead, uint8_t trail) {
    if (!((lead >= 0x81 && lead <= 0x9F) || (lead >= 0xE0 && lead <= 0xEF))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0x80 && trail <= 0xFC);
}

// Loc_IsBig5Char: a Big5 pair (the character's high byte the lead): lead 0xa1 to 0xc6 or 0xc9 to 0xf9, trail 0x40
// to 0x7e or 0xa1 to 0xfe
bool Loc_IsBig5Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    if (!((lead >= 0xA1 && lead <= 0xC6) || (lead >= 0xC9 && lead <= 0xF9))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0xA1 && trail <= 0xFE);
}

// Loc_IsGb2312Char: a GB 2312 pair (the character's high byte the lead): lead 0xa1 to 0xf7, trail 0xa1 to 0xfe
bool Loc_IsGb2312Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    return lead >= 0xA1 && lead <= 0xF7 && trail > 0xA0 && trail < 0xFF;
}

// Pak_TopZoneId: the last of the pak's zone stack (its count +0x374, the ids from +0x378), -1 when it is empty; edx
// the game's mask (0 when the count is 1)
uint32_t Pak_TopZoneId(X86Context& c, uint32_t pak) {
    if (at<uint32_t>(pak, 0x374) == 0) return 0xFFFFFFFFu;
    const uint32_t last = at<uint32_t>(pak, 0x374) - 1;
    c.edx = int32_t(last) <= 0 ? 0 : 0xFFFFFFFFu;
    return at<uint32_t>(pak + (last & c.edx) * 4, 0x378);
}

// IntHashMap_FindValue: the value (node +0xc) for the key whose address is key in the int hash map at 0x0095fe00, 0
// when it is absent. The lookup (0x00014e40: this in esi, the key's address in ecx, the found node written through
// eax) goes at the game's own esp, the node in the game's local below the two words it pushes. ecx the node (popped
// from that local), edx as the lookup leaves it
uint32_t IntHashMap_FindValue(X86Context& c, uint32_t esp0) {
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ecx);  // push ecx: the local
    kernel::W32(esp0 - 8, c.esi);  // push esi
    c.esp = esp0 - 8;
    CallScratch(kIntHashMapFind,
                {{&X86Context::ecx, esp0 + 4}, {&X86Context::eax, esp0 - 4}, {&X86Context::esi, kIntHashMap}}, {});
    c.esp = entry;
    const uint32_t node = kernel::R32(esp0 - 4);
    c.ecx = node;  // pop ecx: the local
    return node != title_global<uint32_t>(kIntHashMap + 8) ? node + 0x0C : 0;
}

// Vec3_SetScaled: out = (x, y, z) * scale, each product through the game's frame; eax and ecx out, edx the last
// product's bits, xmm0 the scale and xmm1 the last product (movss, the other lanes cleared)
uint32_t Vec3_SetScaled(X86Context& c, uint32_t out, uint32_t x, uint32_t y, uint32_t z, uint32_t scale) {
    LoadSs(c.xmm[0], scale);
    const float s = c.xmm[0].f[0];
    const float px = std::bit_cast<float>(x) * s;
    const float py = std::bit_cast<float>(y) * s;
    const float pz = std::bit_cast<float>(z) * s;
    at<float>(out, 0) = px;
    at<float>(out, 4) = py;
    at<float>(out, 8) = pz;
    LoadSs(c.xmm[1], Bits(pz));
    c.ecx = out;
    c.edx = Bits(pz);
    return out;
}

// DirToByte: the index of the bytedirs table's direction (0x008d52d8, 0xa2 of them) with the largest dot product with
// dir, above 0 (the first wins a tie); 0 for no dir. al the answer (the rest of eax kept), cl 0xa2 and edx past the
// table after the loop, xmm0 the last dot product, xmm1 the best, xmm2 the last term (the other lanes 0)
void DirToByte(X86Context& c, uint32_t dir) {
    c.eax &= ~0xFFu;
    if (dir == 0) return;
    LoadSs(c.xmm[1], 0);
    for (uint32_t i = 0; i < 0xA2; i++) {
        const uint32_t d = kByteDirs + i * 0x0C;
        float dot = at<float>(d, 8) * at<float>(dir, 8);
        float term = at<float>(d, 0) * at<float>(dir, 0);
        dot = dot + term;
        term = at<float>(d, 4) * at<float>(dir, 4);
        dot = dot + term;
        LoadSs(c.xmm[0], Bits(dot));
        LoadSs(c.xmm[2], Bits(term));
        if (dot > c.xmm[1].f[0]) {
            c.xmm[1] = c.xmm[0];
            c.eax = (c.eax & ~0xFFu) | i;
        }
    }
    c.ecx = (c.ecx & ~0xFFu) | 0xA2;
    c.edx = kByteDirs + 4 + 0xA2 * 0x0C;
}

// Q_CleanStrLower: src copied to dest without control characters (below 0x20, signed) and the colour escapes (0x1b
// and the byte after it), each character through tolower (0x001eed48, at the game's esp below its two pushes); dest
// ends in a 0. eax as the game leaves it (the last byte read into its al), ecx and edx as tolower leaves them
void Q_CleanStrLower(X86Context& c, uint32_t dest, uint32_t src, uint32_t esp0) {
    uint32_t eax = dest;
    auto load = [&](uint32_t from) {
        eax = (eax & ~0xFFu) | at<uint8_t>(from, 0);
        return int8_t(eax);
    };
    int8_t ch = load(src);
    while (ch != 0) {
        if (ch == 0x1B) {
            src += 2;
        } else {
            if (ch >= 0x20) {
                const uint32_t entry = c.esp;
                c.esp = esp0 - 8;
                eax = CallScratch(kToLower, {}, {uint32_t(int32_t(ch))});
                c.esp = entry;
                at<uint8_t>(dest, 0) = uint8_t(eax);
                dest++;
            }
            src++;
        }
        ch = load(src);
    }
    at<uint8_t>(dest, 0) = 0;
    c.eax = eax;
}

// PtrArray_RemoveValue: the first item equal to value taken out of the array (data +0, count +8), the ones after it
// moved down; eax, ecx and edx as the game's loops leave them
void PtrArray_RemoveValue(X86Context& c, uint32_t array, uint32_t value) {
    uint32_t p = at<uint32_t>(array, 0);
    uint32_t end = p + at<uint32_t>(array, 8) * 4;
    c.eax = p, c.ecx = end;
    if (p == end) return;
    c.edx = value;
    while (at<uint32_t>(p, 0) != value) {
        p += 4;
        if (p == end) break;
    }
    c.eax = p;
    if (p == end) return;
    end -= 4;
    c.ecx = end;
    while (p != end) {
        c.edx = at<uint32_t>(p, 4);
        at<uint32_t>(p, 0) = c.edx;
        p += 4;
    }
    c.eax = p;
    at<uint32_t>(array, 8) -= 1;
}

// Pak_FindZone: the zone of the pak (in eax) for the key in ecx: its zone map (+0x18; 0 for none) looked up by the
// key's address (0x000249a0, stdcall, the map's +8 in ebx; the key in the game's frame local, the call at the game's
// esp), the found index (0 when not below the map's +0x10) into the map's zones (+0x14); 0 when not found. ecx the
// key back from that local, edx as the lookup leaves it
uint32_t Pak_FindZone(X86Context& c, uint32_t pak, uint32_t key, uint32_t esp0) {
    const uint32_t map = at<uint32_t>(pak, 0x18);
    kernel::W32(esp0 - 4, key);    // push ecx
    kernel::W32(esp0 - 8, c.esi);  // push esi
    if (map == 0) return 0;
    kernel::W32(esp0 - 0x0C, c.ebx);  // push ebx
    const uint32_t entry = c.esp;
    c.esp = esp0 - 0x0C;
    const uint32_t found = CallScratch(kZoneMapFind, {{&X86Context::ebx, map + 8}, {&X86Context::edx, esp0 - 4}},
                                       {esp0 - 4});
    c.esp = entry;
    c.ecx = kernel::R32(esp0 - 4);  // pop ecx: the key's local
    if (found == 0) return 0;
    uint32_t index = at<uint32_t>(found, 0);
    if (!(index < at<uint32_t>(map, 0x10))) index = 0;
    return at<uint32_t>(at<uint32_t>(map, 0x14), index * 4);
}

// Pak_ReportProgress: the pak's progress callback (+0x35c; nothing without one) called with its share of the load:
// 1 - done - start (0x0083eb20, 0x008d9d40, 0x008d9d3c) plus done times fraction, the callback's float argument in
// the slot of the game's push ecx; ecx back from that slot, eax and edx as the callback leaves them, xmm0 and xmm1 as
// the game leaves them
void Pak_ReportProgress(X86Context& c, uint32_t pak, float fraction) {
    const uint32_t cb = at<uint32_t>(pak, 0x35C);
    c.eax = cb;
    if (cb == 0) return;
    const uint32_t esp0 = c.esp;
    float x0 = g(0x008D9D40);
    float x1 = g(0x0083EB20);
    x1 = x1 - x0;
    x1 = x1 - g(0x008D9D3C);
    x0 = x0 * fraction;
    x1 = x1 + x0;
    LoadSs(c.xmm[0], Bits(x0));
    LoadSs(c.xmm[1], Bits(x1));
    CallScratch(cb, {}, {Bits(x1)});
    c.ecx = kernel::R32(esp0 - 4);
}

// Pak_Clear: the pak's state cleared: its flag byte +0x14, +0x1c, +0x24, +0x350, +0x354, +0x358 and the 100-entry
// arrays at +0x38 and +0x1c4. edx 0 and eax past the second array, as the game leaves them
void Pak_Clear(X86Context& c, uint32_t pak) {
    c.edx = 0;
    at<uint8_t>(pak, 0x14) = 0;
    at<uint32_t>(pak, 0x358) = 0;
    at<uint32_t>(pak, 0x1C) = 0;
    at<uint32_t>(pak, 0x24) = 0;
    at<uint32_t>(pak, 0x354) = 0;
    for (uint32_t i = 0; i < 100; i++) {
        at<uint32_t>(pak, 0x38 + i * 4) = 0;
        at<uint32_t>(pak, 0x1C4 + i * 4) = 0;
    }
    at<uint32_t>(pak, 0x350) = 0;
    c.eax = pak + 0x1C4 + 100 * 4;
}

// Loc_MatchKeyword: the text at *cursor starting with keyword (strncmp, 0x001f1486, over the keyword's length): the
// cursor moved past it and the tabs and spaces after it, 1; else 0, with ecx and edx as strncmp leaves them. On a
// match ecx is the new cursor, edx keyword + 1 and al the character there before eax becomes 1. strncmp gets ecx's
// low byte 0, edx keyword + 1 and eax the text, as the game's strlen leaves them
uint32_t Loc_MatchKeyword(X86Context& c, uint32_t keyword, uint32_t cursor) {
    uint32_t len = 0;
    while (at<uint8_t>(keyword, len) != 0) len++;
    c.ecx &= ~0xFFu;  // the strlen loop's last byte
    c.edx = keyword + 1;
    c.eax = at<uint32_t>(cursor, 0);
    if (CallScratch(0x001F1486, {}, {keyword, c.eax, len}) != 0) return 0;
    c.edx = keyword + 1;
    c.ecx = at<uint32_t>(cursor, 0) + len;
    for (;;) {
        at<uint32_t>(cursor, 0) = c.ecx;
        const uint8_t ch = at<uint8_t>(c.ecx, 0);
        if (ch != 0x09 && ch != 0x20) break;
        c.ecx++;
    }
    return 1;
}

// Loc_StripFileExtension: name copied into the static buffer 0x0098b220, its last '.' cut off when it comes after the
// last backslash and the last '/' (strrchr, 0x001efd40, each at the game's esp as its pushes leave it); returns the
// buffer, ecx and edx as the last strrchr leaves them (the first gets the copy loop's eax, ecx and edx)
uint32_t Loc_StripFileExtension(X86Context& c, uint32_t name) {
    constexpr uint32_t kBuf = 0x0098B220;
    c.edx = kBuf - name;
    for (uint32_t i = 0;; i++) {
        const uint8_t ch = at<uint8_t>(name, i);
        at<uint8_t>(kBuf, i) = ch;
        if (ch == 0) {
            c.eax = name + i + 1;
            c.ecx &= ~0xFFu;
            break;
        }
    }
    const uint32_t entry = c.esp;
    kernel::W32(entry - 4, c.esi);  // push esi
    kernel::W32(entry - 8, c.edi);  // push edi
    c.esp = entry - 8;
    const uint32_t dot = CallScratch(0x001EFD40, {}, {kBuf, 0x2E});
    c.esp = entry - 0x10;
    const uint32_t back = CallScratch(0x001EFD40, {}, {kBuf, 0x5C});
    c.esp = entry - 0x18;
    const uint32_t slash = CallScratch(0x001EFD40, {}, {kBuf, 0x2F});
    c.esp = entry;
    if (dot != 0 && (back == 0 || dot > back) && (slash == 0 || dot > slash)) at<uint8_t>(dot, 0) = 0;
    return kBuf;
}

// Pak_CollectLoadedZoneIds: the zone ids (+0x74) of the zone manager's (0x0095f638) loaded zones (its list from
// +0x368, the end at +0x36c; each zone's next at +0) appended to list (count +0, at most 32 ids from +4), stopping at
// the zone whose next is 0 (that one not taken). eax, ecx and edx as the game's walk leaves them
void Pak_CollectLoadedZoneIds(X86Context& c, uint32_t list) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F638);
    c.ecx = mgr;
    if (mgr == 0) return;
    c.edx = at<uint32_t>(mgr, 0x368);
    c.eax = c.edx != 0 ? at<uint32_t>(c.edx, 0) : 0;
    c.ecx = mgr + 0x36C;
    if (c.edx == c.ecx || c.eax == 0) return;
    do {
        c.ecx = at<uint32_t>(list, 0);
        if (int32_t(c.ecx) < 0x20) {
            c.edx = at<uint32_t>(c.edx, 0x74);
            at<uint32_t>(list, c.ecx * 4 + 4) = c.edx;
            at<uint32_t>(list, 0) += 1;
        }
        c.edx = c.eax;
        c.eax = at<uint32_t>(c.eax, 0);
    } while (c.eax != 0);
}

// Pak_FindZoneByName: the zone named name in the pak's zone graph: from the pak's current graph (+0x1cc, -1 for
// none) through each graph's parent (its +0x3c), the graph (+4 + index * 4) whose zone map (+8 of it, 0x000249a0 by
// the name's address, the name kept in the game's argument slot) gives a zone (the index, 0 when not below +0x10, into
// its zones +0x14) that is not 0; 0 when none does. Each lookup at the game's esp below its four pushes; ecx and edx
// as the game leaves them
uint32_t Pak_FindZoneByName(X86Context& c, uint32_t name, uint32_t pak, uint32_t esp0) {
    uint32_t graph = at<uint32_t>(pak, 0x1CC);
    if (graph == 0xFFFFFFFFu) return 0;
    kernel::W32(esp0 + 4, name);  // the name over the pak's argument slot
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ebx);
    kernel::W32(esp0 - 8, c.ebp);
    kernel::W32(esp0 - 0x0C, c.esi);
    kernel::W32(esp0 - 0x10, c.edi);
    do {
        const uint32_t zones = at<uint32_t>(pak, graph * 4 + 4);
        c.ecx = esp0 + 4;
        c.esp = esp0 - 0x10;
        uint32_t found = CallScratch(kZoneMapFind, {{&X86Context::ebx, zones + 8}}, {esp0 + 4});
        c.esp = entry;
        if (found != 0) {
            uint32_t index = at<uint32_t>(found, 0);
            if (!(index < at<uint32_t>(zones, 0x10))) index = 0;
            c.edx = at<uint32_t>(zones, 0x14);
            found = at<uint32_t>(c.edx, index * 4);
            if (found != 0) return found;
        }
        graph = at<uint32_t>(at<uint32_t>(pak, graph * 4 + 4), 0x3C);
    } while (graph != 0xFFFFFFFFu);
    return 0;
}

// Pak_PushZoneIds_r: the zone's children (count +0x1c, their addresses +0x20; an index not below the count read as 0)
// pushed first, then the zone's id (+0x28) onto the pak's zone stack (count +0x374, at most 0x80, the ids from +0x378).
// eax the stack's count before the push, ecx and edx as the game leaves them
void Pak_PushZoneIds_r(X86Context& c, uint32_t pak, uint32_t zone) {
    c.eax = at<uint32_t>(zone, 0x1C);
    for (uint32_t i = 0; i < c.eax;) {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        c.ecx = at<uint32_t>(zone, 0x20);
        c.edx = at<uint32_t>(c.ecx, index * 4);
        c.ecx = pak;
        Pak_PushZoneIds_r(c, pak, c.edx);
        c.eax = at<uint32_t>(zone, 0x1C);
        i++;
    }
    c.eax = at<uint32_t>(pak, 0x374);
    if (int32_t(c.eax) < 0x80) {
        c.ecx = at<uint32_t>(zone, 0x28);
        at<uint32_t>(pak, c.eax * 4 + 0x378) = c.ecx;
        at<uint32_t>(pak, 0x374) += 1;
    }
}

// YawToAxis: the axis of a yaw (degrees, times 0x0083edd8 on the x87 at the game's precision and stored back over
// its argument slot): its sine and cosine (0x000110f0: the angle on the stack, results through eax and ecx, a frame
// pointer, so at the game's esp; one result into the argument slot, the other into the game's local), then out =
// (c, s, 0, 0 - s, 0 - (0 - c), 0 - 0, 0, 0, 1) in the game's order (the first row only for a non-null out). ecx the
// local, eax and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void YawToAxis(X86Context& c, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ecx);  // push ecx: the local
    const float rad = float(X87(double(at<float>(esp0, 4)) * double(g(0x0083EDD8))));
    at<float>(esp0, 4) = rad;
    c.esp = esp0 - 4;
    CallScratch(0x000110F0, {{&X86Context::ecx, esp0 + 4}, {&X86Context::eax, esp0 - 4}}, {Bits(rad)});
    c.esp = entry;
    const float a = at<float>(esp0, 4);   // xmm2
    const float b = at<float>(esp0, uint32_t(-4));  // xmm3
    LoadSs(c.xmm[3], Bits(b));
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    if (out != 0) {
        at<float>(out, 0) = a;
        at<float>(out, 4) = b;
        at<float>(out, 8) = 0.0f;
    }
    const float na = 0.0f - a;
    at<float>(out, 0x20) = g(0x0083EB20);
    const float nb = 0.0f - b;
    at<float>(out, 0x0C) = nb;
    const float nna = 0.0f - na;
    const float zero = 0.0f - 0.0f;
    at<float>(out, 0x18) = 0.0f;
    at<float>(out, 0x1C) = 0.0f;
    at<float>(out, 0x10) = nna;
    at<float>(out, 0x14) = zero;
    LoadSs(c.xmm[1], Bits(zero));
    LoadSs(c.xmm[2], Bits(nna));
    c.ecx = kernel::R32(esp0 - 4);  // pop ecx
}

// AnglesToAxisVec4: the angles' axis (AnglesToAxis, 0x002a2af0: the angles and the forward row on the stack, the right
// and up rows in edi and esi; into the game's frame, at its esp) stored as three rows of 4 floats (the fourth left
// alone): forward, 0 - right, up. eax, ecx and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void AnglesToAxisVec4(X86Context& c, uint32_t angles, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    const uint32_t axis = esp0 - 0x24;
    kernel::W32(esp0 - 0x28, c.esi);  // push esi
    kernel::W32(esp0 - 0x2C, c.edi);  // push edi
    c.esp = esp0 - 0x2C;
    CallScratch(0x002A2AF0, {{&X86Context::esi, axis + 0x18}, {&X86Context::edi, axis + 0x0C}}, {angles, axis});
    c.esp = entry;
    at<float>(out, 0) = at<float>(axis, 0);
    at<float>(out, 4) = at<float>(axis, 4);
    const float r0 = 0.0f - at<float>(axis, 0x0C);
    const float r2 = 0.0f - at<float>(axis, 0x14);
    const float r1 = 0.0f - at<float>(axis, 0x10);
    at<float>(out, 8) = at<float>(axis, 8);
    at<float>(out, 0x10) = r0;
    at<float>(out, 0x14) = r1;
    at<float>(out, 0x18) = r2;
    at<float>(out, 0x20) = at<float>(axis, 0x18);
    at<float>(out, 0x24) = at<float>(axis, 0x1C);
    at<float>(out, 0x28) = at<float>(axis, 0x20);
    LoadSs(c.xmm[3], at<uint32_t>(axis, 8));
    LoadSs(c.xmm[1], Bits(r0));
    LoadSs(c.xmm[2], Bits(r1));
    LoadSs(c.xmm[0], at<uint32_t>(axis, 0x20));
}

// vectoangles_ToOut: vectoangles (0x002a0850: the vector in esi, passed on, the angles through edi) into the game's
// frame local at its esp, then copied to out; xmm0 the last angle (movss), eax, ecx and edx as vectoangles leaves them
void vectoangles_ToOut(X86Context& c, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    const uint32_t angles = esp0 - 0x0C;
    kernel::W32(esp0 - 0x10, c.ebx);  // push ebx
    kernel::W32(esp0 - 0x14, c.edi);  // push edi
    c.esp = esp0 - 0x14;
    CallScratch(0x002A0850, {{&X86Context::ebx, out}, {&X86Context::edi, angles}}, {});
    c.esp = entry;
    at<uint32_t>(out, 0) = at<uint32_t>(angles, 0);
    at<uint32_t>(out, 4) = at<uint32_t>(angles, 4);
    LoadSs(c.xmm[0], at<uint32_t>(angles, 8));
    at<uint32_t>(out, 8) = c.xmm[0].u[0];
}

// MatrixInverse43: the inverse of a rotation and translation (4x3, rows of 3): the rotation transposed, the
// translation turned back through it; read and written in the game's order (in and out may be the same matrix)
void MatrixInverse43(X86Context& ctx, uint32_t out, uint32_t in) {
    static const uint8_t kFrom[9] = {0, 3, 6, 1, 4, 7, 2, 5, 8};  // out[i] = in[kFrom[i]]
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(in, kFrom[i] * 4u);
    ctx.edx = at<uint32_t>(in, 0x20);
    const float x = 0.0f - at<float>(in, 0x24);
    const float z = 0.0f - at<float>(in, 0x2C);
    const float y = 0.0f - at<float>(in, 0x28);
    float a = at<float>(out, 0x0C) * y;
    float b = at<float>(out, 0x18) * z;
    a += b;
    b = at<float>(out, 0x00) * x;
    a += b;
    at<float>(out, 0x24) = a;
    a = at<float>(out, 0x10) * y;
    b = at<float>(out, 0x1C) * z;
    a += b;
    b = x * at<float>(out, 0x04);
    a += b;
    at<float>(out, 0x28) = a;
    const float c = y * at<float>(out, 0x14);
    a = at<float>(out, 0x20) * z;
    b = at<float>(out, 0x08) * x;
    a += b;
    a += c;
    at<float>(out, 0x2C) = a;
    ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
    ctx.xmm[0].f[0] = c, ctx.xmm[1].f[0] = x, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
}

// Mat43_UntransformPoint: a point brought back into a 4x3 matrix's frame (the point less the origin, through the
// transposed rotation)
void Mat43_UntransformPoint(X86Context& ctx, uint32_t m, uint32_t out, uint32_t p) {
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    const float d1 = at<float>(p, 4) - at<float>(m, 0x28);
    const float d2 = at<float>(p, 8) - at<float>(m, 0x2C);
    const float d0 = at<float>(p, 0) - at<float>(m, 0x24);
    for (uint32_t r = 0; r < 3; r++) {
        float a = at<float>(m, r * 12 + 8) * d2;
        const float b = at<float>(m, r * 12 + 4) * d1;
        a += b;
        const float c = at<float>(m, r * 12) * d0;
        a += c;
        at<float>(out, r * 4) = a;
        if (r == 2) {
            ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
            ctx.xmm[0].f[0] = d0, ctx.xmm[1].f[0] = c, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
        }
    }
}

// Vec3NormalizeSimd: an aligned vector divided by its length (all four lanes), left alone when the length is 0; the
// length in xmm0 (the game's stack frame written as it does)
void Vec3NormalizeSimd(X86Context& ctx, uint32_t v) {
    const uint32_t frame = ((ctx.esp - 4) & ~15u) - 0x20;
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    X86Xmm x2;
    X86Xmm sq;
    for (int i = 0; i < 4; i++) {
        x2.f[i] = at<float>(v, i * 4);
        sq.f[i] = x2.f[i] * x2.f[i];
    }
    X86Xmm x3;
    x3.u[0] = x3.u[1] = sq.u[1], x3.u[2] = x3.u[3] = sq.u[1];
    sq.f[0] = sq.f[0] + sq.f[1];
    sq.f[0] = sq.f[0] + sq.f[2];
    const float zero_len = title_global<float>(0x0082E680);
    for (int i = 0; i < 4; i++) at<uint32_t>(frame, 0x10 + i * 4) = sq.u[i];
    X86Xmm x1;
    if (!(sq.f[0] < zero_len || sq.f[0] > zero_len)) {  // ucomiss: equal or unordered
        x1 = sq;
        ctx.eax = sq.u[2], ctx.edx = sq.u[3];  // the game's copy through eax and edx
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = sq.u[i];
    } else {
        for (int i = 0; i < 4; i++) x3.u[i] = title_global<uint32_t>(0x0082E670 + i * 4);
        const float r = 1.0f / std::sqrt(sq.f[0]);
        at<float>(frame, 0x10) = r;
        const float sr = sq.f[0] * r;
        const float srr = sr * r;
        for (int i = 0; i < 4; i++) x1.u[i] = title_global<uint32_t>(0x0082E660 + i * 4);
        x1.f[0] = x1.f[0] - srr;
        x1.f[0] = x1.f[0] * sr;
        x1.f[0] = x1.f[0] * x3.f[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = x1.u[i];
    }
    const float len = x1.f[0];
    // lahf after ucomiss len, 0: ah 0x47 unordered, 0x42 equal, 0x03 less, 0x02 greater
    const uint32_t ah = len != len ? 0x47 : len == 0.0f ? 0x42 : len < 0.0f ? 0x03 : 0x02;
    ctx.eax = (ctx.eax & ~0xFF00u) | (ah << 8);
    if (!(len == 0.0f)) {  // the game's lahf test: divides unless equal to 0 (a NaN length divides)
        for (int i = 0; i < 4; i++) {
            x3.f[i] = len;
            x2.f[i] = x2.f[i] / len;
            at<float>(v, i * 4) = x2.f[i];
        }
    }
    ctx.xmm[0].f[0] = len;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1] = x1, ctx.xmm[2] = x2, ctx.xmm[3] = x3;
}

// HashMap_Find / HashMap_Find_2: the iterator of a key in a hash map (this in ecx: +0x08 the end node, +0x14 the
// buckets' list positions, +0x20 the mask, +0x24 the bucket count; nodes keyed at +0x08, unsigned in the first and
// signed in the second), the bucket's sorted nodes walked to the first not below the key, the end when it is not
// the key; stored at out and returned. The game keeps the node it stopped on in its key argument's slot.
template <bool kSigned>
uint32_t HashMap_FindThis(X86Context& ctx, uint32_t map, uint32_t esp0) {
    const uint32_t out = kernel::R32(esp0 + 4);
    const uint32_t mask = at<uint32_t>(map, 0x20);
    const uint32_t key = at<uint32_t>(kernel::R32(esp0 + 8), 0);
    at<uint32_t>(esp0, -4) = map;  // its pushes of ecx, esi and edi
    at<uint32_t>(esp0, -8) = ctx.esi;
    at<uint32_t>(esp0, -12) = ctx.edi;
    uint32_t bucket = (key ^ 0xDEADBEEFu) & mask;
    if (!(at<uint32_t>(map, 0x24) > bucket)) bucket += 0xFFFFFFFFu - (mask >> 1);
    const uint32_t slot = at<uint32_t>(map, 0x14) + bucket * 4;
    const uint32_t last = at<uint32_t>(slot, 4);
    auto below = [](uint32_t a, uint32_t b) { return kSigned ? int32_t(a) < int32_t(b) : a < b; };
    uint32_t node = at<uint32_t>(slot, 0);
    kernel::W32(esp0 + 8, node);
    if (node != last) {
        for (;;) {
            if (!below(at<uint32_t>(node, 8), key)) {
                kernel::W32(esp0 + 8, node);
                uint32_t found = node;
                if (below(key, at<uint32_t>(node, 8))) {
                    found = at<uint32_t>(map, 8);
                    at<uint32_t>(esp0, -4) = found;
                }
                ctx.edx = last;
                at<uint32_t>(out, 0) = found;
                ctx.ecx = at<uint32_t>(esp0, -4);  // its pop of ecx (the end node over it when the key was missing)
                return out;
            }
            node = at<uint32_t>(node, 0);
            if (node == last) break;
        }
        kernel::W32(esp0 + 8, node);
    }
    ctx.edx = at<uint32_t>(map, 8);
    ctx.ecx = map;
    at<uint32_t>(out, 0) = ctx.edx;
    return out;
}

// MemContext_FindById: a memory context by its id (this in ecx: +0x18 the context list, +0x38 the zone records by
// id, +0x1c4 the contexts found so far by id), through the zone record when it has one, else the list searched for
// the id (+0x28); cached for the next time; 0 for none or id -1
uint32_t MemContext_FindById(X86Context& ctx, uint32_t self, int32_t id, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t list = at<uint32_t>(self, 0x18);
    ctx.edx = list;
    if (list == 0 || id == -1) return 0;
    const uint32_t cache = self + uint32_t(id) * 4 + 0x1C4;
    if (const uint32_t found = at<uint32_t>(cache, 0)) return found;
    at<uint32_t>(esp0, -12) = ctx.esi;
    const uint32_t record = at<uint32_t>(self + uint32_t(id) * 4, 0x38);
    if (record != 0 && at<uint32_t>(record, 0x78) != 0) {
        const uint32_t found = CallScratch(0x0028D8B0, {{&X86Context::esi, record},  // ZoneRecord_GetContext
                                                        {&X86Context::eax, at<uint32_t>(record, 0x78)}}, {});
        at<uint32_t>(cache, 0) = found;
        return found;
    }
    at<uint32_t>(esp0, -16) = ctx.ebp;
    const int32_t count = at<int32_t>(list, 0x10);
    uint32_t i = 0;
    ctx.ecx = 0;
    if (count > 0) {
        do {
            const uint32_t index = i < at<uint32_t>(list, 0x10) ? i : 0;
            const uint32_t entry = at<uint32_t>(at<uint32_t>(list, 0x14), index * 4);
            if (at<int32_t>(entry, 0x28) == id) {
                ctx.ecx = i;
                at<uint32_t>(cache, 0) = entry;
                return entry;
            }
            i++;
            ctx.ecx = i;
        } while (int32_t(i) < count);
    }
    return 0;
}

// std_vector_Erase4: words [first, last) taken out of a vector of words (this in ecx, +0x08 its end), the rest moved
// down; the iterator to where they were, at out
uint32_t std_vector_Erase4(X86Context& ctx, uint32_t vec, uint32_t out, uint32_t first, uint32_t last, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.edi;  // its pushes
    if (first != last) {
        at<uint32_t>(esp0, -8) = ctx.esi;
        const uint32_t end = at<uint32_t>(vec, 8);
        uint32_t dest = first;
        if (last != end) {
            at<uint32_t>(esp0, -12) = ctx.ebx;
            for (uint32_t src = last; src != end; src += 4, dest += 4) at<uint32_t>(dest, 0) = at<uint32_t>(src, 0);
        }
        ctx.edx = dest;
        at<uint32_t>(vec, 8) = dest;
    }
    at<uint32_t>(out, 0) = first;
    return out;
}

// Com_FilterPath: a name matched against a filter (with * and ?) as paths: both copied (at most 127 characters) with
// '\\' and ':' made '/', then Com_Filter (0x00297280: the copied filter in eax; the copied name and the case flag on
// the stack). The copies are the game's frame buffers and the call goes at its esp
uint32_t Com_FilterPath(X86Context& ctx, uint32_t filter, uint32_t name, uint32_t esp0) {
    const uint32_t frame = esp0 - 0x108;  // its esp after sub esp, 0x100 and its pushes of esi and edi
    at<uint32_t>(frame, 4) = ctx.esi;
    at<uint32_t>(frame, 0) = ctx.edi;
    auto copy = [](uint32_t dest, uint32_t src) {
        uint32_t i = 0;
        for (; i < 0x7F; i++) {
            const uint8_t c = at<uint8_t>(src, i);
            if (c == 0) break;
            at<uint8_t>(dest, i) = (c == '\\' || c == ':') ? uint8_t('/') : c;
        }
        at<uint8_t>(dest, i) = 0;
    };
    const uint32_t filter_copy = frame + 0x88, name_copy = frame + 0x08;
    copy(filter_copy, filter);
    copy(name_copy, name);
    const uint32_t entry = ctx.esp;
    ctx.esp = frame;
    const uint32_t r = CallScratch(0x00297280, {{&X86Context::eax, filter_copy}, {&X86Context::ecx, name_copy},
                                                {&X86Context::edx, name_copy - name}},
                                   {name_copy, kernel::R32(esp0 + 4)});
    ctx.esp = entry;
    kernel::W32(frame - 12, 0x00299D41);  // the return address the game's call leaves there
    return r;
}

// Loc_AppendLanguageSuffix: once only, "_" and the language's name (0x008d5a80 by the language index 0x0095f5dc)
// appended to the localization file name (0x0095f828, 31 bytes, its length byte at 0x0095f847) through
// Str_AppendBounded (0x00044330), the length kept in the game's stack slot; the call goes at the game's esp
void Loc_AppendLanguageSuffix(X86Context& ctx, uint32_t esp0) {
    const uint32_t local = esp0 - 4;  // its push of ecx: the slot of the length
    at<uint32_t>(local, 0) = ctx.ecx;
    uint8_t& done = title_global<uint8_t>(0x0098AD11);
    ctx.eax = (ctx.eax & ~0xFFu) | done;
    if (done == 0) {
        uint8_t& len = title_global<uint8_t>(0x0095F847);
        const uint32_t name = 0x0095F828;
        uint8_t n = len;
        done = 1;
        if (n < 0x1E) {
            at<uint8_t>(name, n) = '_';
            n = uint8_t(len + 1);
            len = n;
            at<uint8_t>(name, n) = 0;
            n = len;
        }
        const uint32_t index = title_global<uint32_t>(0x0095F5DC);
        const uint32_t language = at<uint32_t>(index * 4, 0x008D5A80);
        at<uint32_t>(local, 0) = n;
        const uint32_t entry = ctx.esp;
        ctx.esp = local;
        CallScratch(0x00044330, {{&X86Context::eax, index}, {&X86Context::ecx, language}, {&X86Context::edx, local}},
                    {name, local, 0x1F, language});
        ctx.esp = entry;
        kernel::W32(local - 20, 0x0030F454);  // the return address the game's call leaves there
        const uint8_t al = at<uint8_t>(local, 0);
        ctx.eax = (ctx.eax & ~0xFFu) | al;
        len = al;
    }
    ctx.ecx = at<uint32_t>(local, 0);  // its pop of ecx
}

// Mat44_GetAxis: the three axes (rows +0, +0x10, +0x20, their x, y, z) of a 4x4 matrix copied into out's rows (16
// bytes apart). Each row goes through an aligned stack slot with its w taken from the constant at 0x0082eca0, as the
// game does it; xmm0 to xmm2, ecx and edx as the game leaves them
void Mat44_GetAxis(X86Context& ctx, uint32_t out, uint32_t m, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t slot = ((esp0 - 4) & ~15u) - 0x10;
    at<uint32_t>(slot, -0x10) = ctx.esi;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    X86Xmm& x2 = ctx.xmm[2];
    for (uint32_t r = 0; r < 3; r++) {
        const uint32_t row = m + r * 0x10;
        for (int i = 0; i < 4; i++) x1.u[i] = at<uint32_t>(0x0082ECA0, uint32_t(i) * 4);
        for (int i = 0; i < 4; i++) x0.u[i] = at<uint32_t>(row, uint32_t(i) * 4);
        x2.u[0] = x2.u[1] = x0.u[2];
        x2.u[2] = x2.u[3] = x1.u[0];
        x0.u[3] = x1.u[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(slot, uint32_t(i) * 4) = x0.u[i];
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 0x10 + i * 4) = x0.u[i];
        LoadSs(x0, x0.u[2]);
    }
    ctx.edx = at<uint32_t>(m, 0x28);
    ctx.ecx = at<uint32_t>(m, 0x2C);
}

// Com_InitNodeRing: the ring of 0x200 nodes (0x30 bytes each, from 0x00965cfa: the previous node's index +0, the
// next one's +2) linked in order, the ring's two floats and two words cleared and its name (the string object at
// 0x00965ce8) set; eax, ecx and edx as the string's assign leaves them
void Com_InitNodeRing(X86Context& ctx, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;
    for (uint32_t i = 1; i <= 0x200; i++) {
        const uint32_t node = 0x00965CFC + (i - 1) * 0x30;
        at<uint16_t>(node, -2) = uint16_t((i + 0x1FE) & 0x1FF);
        at<uint16_t>(node, 0) = uint16_t(i & 0x1FF);
    }
    title_global<uint32_t>(0x00965D00) = 0;
    title_global<uint32_t>(0x00965D04) = 0;
    title_global<uint16_t>(0x00965D08) = 0;
    title_global<uint16_t>(0x00965D0A) = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;  // xorps
    // the string's assign (thiscall, removing its argument) at the game's esp
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 4;
    CallScratch(0x0011DD20, {{&X86Context::ecx, 0x00965CE8}, {&X86Context::esi, 0}}, {0x00832B28});  // esi as the loop left it
    ctx.esp = esp;
    at<uint32_t>(esp0, -12) = 0x002A8486;  // the call's return address
}

// Com_ResetNodeRing: the ring set up again: its ready flag (0x0095f590) cleared, the ring's name released when it has
// one, the ring linked again, the flag set
void Com_ResetNodeRing(X86Context& ctx, uint32_t esp0) {
    if (title_global<uint32_t>(0x0095F590) != 0) title_global<uint32_t>(0x0095F590) = 0;
    const uint32_t name = title_global<uint32_t>(0x00965CE8);
    if (name != 0 && name + 6 != 0 && at<uint8_t>(name, 6) != 0)
        CallScratch(0x0011D660, {{&X86Context::ecx, 0x00965CE8}}, {});
    at<uint32_t>(esp0, -4) = 0x0029C5A5;  // the call's return address
    Com_InitNodeRing(ctx, esp0 - 4);
    title_global<uint32_t>(0x0095F590) = 1;
}
namespace {
// the wrap of AngleWrapNear and AngleWrapNear2: a moved by whole turns (360, 0x0083ebcc) until a - b is within
// [-180, 180] (0x0083eb60, 0x0083ebd0), as the game's loops do it; t is the scratch register the loops use
void WrapNear(X86Xmm& a, X86Xmm& t, float b) {
    const float half = g(0x0083EB60), full = g(0x0083EBCC);
    t = a;
    t.f[0] = t.f[0] - b;
    while (t.f[0] > half) {
        a.f[0] = a.f[0] - full;
        t = a;
        t.f[0] = t.f[0] - b;
    }
}

// the end of AngleWrapNear and AngleWrapNear2: the angle to 16 bits (cvttss2si of a * 65536 / 360) and back, then
// into (-180, 180]
void AngleShort(X86Context& ctx) {
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = x0.f[0] * g(0x0083EBD8);
    ctx.eax = uint32_t(sse_cvtt(x0.f[0])) & 0xFFFF;
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] * g(0x0083EBD4);
    if (x0.f[0] > ctx.xmm[5].f[0]) x0.f[0] = x0.f[0] - ctx.xmm[4].f[0];
}
}  // namespace

// AngleWrapNear: the angle a (xmm0) brought within a half turn of b (xmm2), then moved toward b by its difference
// times scale * (a constant times the step count), unless that overshoots, and rounded to the game's 16-bit angle;
// returns it in xmm0. The difference is stored in the pushed ecx slot (popped back into ecx) and the step and the
// difference's size into the arguments' slots, as the game does
void AngleWrapNear(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    X86Xmm& x3 = ctx.xmm[3];
    const float b = ctx.xmm[2].f[0];
    LoadSs(ctx.xmm[5], Bits(g(0x0083EB60)));
    LoadSs(ctx.xmm[4], Bits(g(0x0083EBCC)));
    WrapNear(x0, x1, b);
    LoadSs(x1, Bits(g(0x0083EBD0)));
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    while (x1.f[0] > x3.f[0]) {
        x0.f[0] = x0.f[0] + ctx.xmm[4].f[0];
        x3 = x0;
        x3.f[0] = x3.f[0] - b;
    }
    x1.f[0] = float(int32_t(at<uint32_t>(esp0, 8)));
    x1.f[0] = x1.f[0] * g(0x0083EB4C);
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    at<float>(esp0, -4) = x3.f[0];
    x1.f[0] = x1.f[0] * x3.f[0];
    x1.f[0] = x1.f[0] * at<float>(esp0, 4);
    const float diff = std::fabs(x3.f[0]);
    at<float>(esp0, 8) = diff;
    at<float>(esp0, 4) = x1.f[0];
    if (diff > g(0x0083EB88)) {
        const float step = std::fabs(x1.f[0]);
        at<float>(esp0, 4) = step;
        if (!(step > diff)) {
            x1.f[0] = x1.f[0] + b;
            x0 = x1;
        }
    }
    AngleShort(ctx);
    ctx.ecx = at<uint32_t>(esp0, -4);
}

// AngleWrapNear2: the angle a (xmm0) brought within a half turn of b (xmm1), then moved toward b by a fixed step
// (0x008ddaa0) times scale, in the difference's direction, unless that overshoots, and rounded to the game's 16-bit
// angle; returns it in xmm0
void AngleWrapNear2(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x2 = ctx.xmm[2];
    X86Xmm& x3 = ctx.xmm[3];
    const float b = ctx.xmm[1].f[0];
    LoadSs(ctx.xmm[5], Bits(g(0x0083EB60)));
    LoadSs(ctx.xmm[4], Bits(g(0x0083EBCC)));
    WrapNear(x0, x2, b);
    LoadSs(x2, Bits(g(0x0083EBD0)));
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    while (x2.f[0] > x3.f[0]) {
        x0.f[0] = x0.f[0] + ctx.xmm[4].f[0];
        x3 = x0;
        x3.f[0] = x3.f[0] - b;
    }
    for (int i = 0; i < 4; i++) x3.u[i] = 0;
    x2 = x0;
    x2.f[0] = x2.f[0] - b;
    const float d = x2.f[0];
    at<float>(esp0, -4) = d;  // [esp+4] of its 8 bytes
    LoadSs(x2, Bits(g(0x008DDAA0)));
    x2.f[0] = x2.f[0] * at<float>(esp0, 4);
    if (!(d > 0.0f)) {
        x3.f[0] = x3.f[0] - x2.f[0];
        x2 = x3;
    }
    at<float>(esp0, -8) = x2.f[0];  // [esp]
    const float size = std::fabs(d);
    at<float>(esp0, -4) = size;
    if (size > g(0x0083EB88)) {
        const float step = std::fabs(x2.f[0]);
        at<float>(esp0, -8) = step;
        if (!(step > size)) {
            x2.f[0] = x2.f[0] + b;
            x0 = x2;
        }
    }
    AngleShort(ctx);
}

// RandomPointInUnitCircle: an angle (rand() / 0x0083ebc8 * 360) and a radius (rand() / 0x0083ebc8), the point
// (cos, sin) of the angle in radians scaled by the radius into *x and *y; eax and ecx the outputs, as the game leaves
// them
void RandomPointInUnitCircle(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x0C;
    ctx.eax = CallScratch(0x001EFCC0, {}, {});
    kernel::W32(esp0 - 0x10, 0x002A32E8);
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] / g(0x0083EBC8);
    x0.f[0] = x0.f[0] * g(0x0083EBCC);
    at<float>(esp0, -0x0C) = x0.f[0];
    ctx.eax = CallScratch(0x001EFCC0, {}, {});
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] / g(0x0083EBC8);
    at<float>(esp0, -8) = x0.f[0];
    LoadSs(x0, at<uint32_t>(esp0, -0x0C));
    x0.f[0] = x0.f[0] * g(0x0083ED00);
    x0.f[0] = x0.f[0] / g(0x0083EB60);
    // the sine and cosine (ecx and eax the outputs, the angle pushed over the saved ecx slot)
    CallScratch(0x000110F0, {{&X86Context::ecx, esp0 - 0x0C}, {&X86Context::eax, esp0 - 4}}, {Bits(x0.f[0])});
    kernel::W32(esp0 - 0x14, 0x002A3340);
    ctx.esp = esp;
    LoadSs(x0, at<uint32_t>(esp0, -8));
    LoadSs(x1, at<uint32_t>(esp0, -0x0C));
    ctx.eax = at<uint32_t>(esp0, 4);
    ctx.ecx = at<uint32_t>(esp0, 8);
    x1.f[0] = x1.f[0] * x0.f[0];
    at<float>(ctx.eax, 0) = x1.f[0];
    LoadSs(x1, at<uint32_t>(esp0, -4));
    x1.f[0] = x1.f[0] * x0.f[0];
    at<float>(ctx.ecx, 0) = x1.f[0];
}

// PlaneFromPoints: the plane through a (esi), b (eax) and c (ecx): its normal (b - a) x (c - a) normalized and its
// distance a . normal into plane (edi); false when the normal's length (through the C library's square root) is
// 0x0083eafc, the normal then left unnormalized and the distance unset. The xmm registers, ecx and edx as the game
// leaves them
uint32_t PlaneFromPoints(X86Context& ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t plane, uint32_t esp0) {
    X86Xmm* x = ctx.xmm;
    auto ld = [&](int r, uint32_t addr) { LoadSs(x[r], at<uint32_t>(addr, 0)); };
    const uint32_t loc = esp0 - 0x10;  // its 16 bytes of locals
    ld(2, b + 4); x[2].f[0] = x[2].f[0] - at<float>(a, 4);
    ld(1, b + 8); x[1].f[0] = x[1].f[0] - at<float>(a, 8);
    ld(5, c + 4); x[5].f[0] = x[5].f[0] - at<float>(a, 4);
    ld(6, c + 8); x[6].f[0] = x[6].f[0] - at<float>(a, 8);
    ld(0, b); x[0].f[0] = x[0].f[0] - at<float>(a, 0);
    ld(4, c); x[4].f[0] = x[4].f[0] - at<float>(a, 0);
    x[3] = x[2];
    x[7] = x[1];
    x[7].f[0] = x[7].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[4].f[0];
    x[3].f[0] = x[3].f[0] * x[6].f[0];
    x[3].f[0] = x[3].f[0] - x[7].f[0];
    x[7] = x[0];
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] - x[2].f[0];
    x[2] = x[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    at<float>(loc, 0x0C) = x[0].f[0];
    at<float>(plane, 8) = x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[4].f[0];
    x[7].f[0] = x[7].f[0] * x[6].f[0];
    x[1].f[0] = x[1].f[0] - x[7].f[0];
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    x[0] = x[3];
    x[0].f[0] = x[0].f[0] * x[3].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    at<float>(loc, 0) = x[2].f[0];
    at<float>(loc, 4) = x[3].f[0];
    at<float>(plane, 0) = x[3].f[0];
    at<float>(loc, 8) = x[1].f[0];
    at<float>(plane, 4) = x[1].f[0];
    // the length through the C library's square root, at the game's esp
    x87_push(ctx, double(x[2].f[0]));
    const uint32_t esp = ctx.esp;
    ctx.esp = loc;
    CallScratch(0x0033ACF4, {}, {});
    ctx.esp = esp;
    kernel::W32(loc - 4, 0x00299E02);
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(loc, 0) = length;
    const float zero = g(0x0083EAFC);
    if (length == zero) return 0;
    LoadSs(x[0], Bits(g(0x0083EB20)));
    x[0].f[0] = x[0].f[0] / length;
    LoadSs(x[1], at<uint32_t>(loc, 4));
    LoadSs(x[2], at<uint32_t>(loc, 8));
    LoadSs(x[3], at<uint32_t>(loc, 0x0C));
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[0].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[0] = x[3];
    at<float>(plane, 8) = x[0].f[0];
    at<float>(plane, 0) = x[1].f[0];
    at<float>(plane, 4) = x[2].f[0];
    x[0].f[0] = x[0].f[0] * at<float>(a, 8);
    ld(3, a);
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    ld(0, a + 4);
    x[0].f[0] = x[0].f[0] * x[2].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    at<float>(plane, 0x0C) = x[3].f[0];
    return 1;
}

// Com_StringContains: the first place in str where sub appears (compared as is, or through the C library's toupper
// when casesensitive is 0), or 0. The search runs on the game's own argument slot (str moved on by one each step);
// ecx and edx as the game leaves them
uint32_t Com_StringContains(X86Context& ctx, uint32_t esp0) {
    const uint32_t sub = at<uint32_t>(esp0, 8), casesensitive_slot = esp0 + 0x0C;
    at<uint32_t>(esp0, -0x0C) = ctx.ebx;
    at<uint32_t>(esp0, -0x10) = ctx.ebp;
    at<uint32_t>(esp0, -0x14) = ctx.esi;
    at<uint32_t>(esp0, -0x18) = ctx.edi;
    const uint32_t str = at<uint32_t>(esp0, 4);
    uint32_t len_str = 0, len_sub = 0;
    while (at<uint8_t>(str, len_str) != 0) len_str++;
    while (at<uint8_t>(sub, len_sub) != 0) len_sub++;
    ctx.edx = (str + 1) & ~0xFFu;
    ctx.ecx = len_str - len_sub;
    const int32_t diff = int32_t(ctx.ecx);
    at<int32_t>(esp0, -4) = diff;
    at<uint32_t>(esp0, -8) = 0;
    if (diff < 0) return 0;
    uint32_t edi = str - sub;  // str's offset from sub, moved on with the search
    for (int32_t i = 0;;) {
        uint32_t n = 0;
        for (uint32_t c = at<uint8_t>(sub, 0); c != 0; c = at<uint8_t>(sub, n)) {
            const uint32_t p = sub + n;
            bool same;
            if (at<uint32_t>(casesensitive_slot, 0) != 0) {
                same = at<uint8_t>(edi + p, 0) == at<uint8_t>(p, 0);
            } else {
                const uint32_t esp = ctx.esp;
                ctx.esp = esp0 - 0x18;
                ctx.ecx = uint32_t(int32_t(at<int8_t>(edi + p, 0)));
                // the game's registers at its calls: ebx the count matched, esi the place in sub, edi the offset,
                // ebp sub (then the first result)
                const uint32_t a = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, sub}}, {ctx.ecx});
                ctx.esp = esp0 - 0x1C;
                ctx.edx = uint32_t(int32_t(at<int8_t>(p, 0)));
                const uint32_t b = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, a}}, {ctx.edx});
                ctx.esp = esp;
                kernel::W32(esp0 - 0x24, 0x00293D94);  // the second call's return address
                same = a == b;
            }
            if (!same) break;
            n++;
        }
        if (at<uint8_t>(sub, n) == 0) return at<uint32_t>(esp0, 4);
        i++;
        ctx.ecx = uint32_t(diff);
        at<int32_t>(esp0, -8) = i;
        at<uint32_t>(esp0, 4) += 1;
        edi++;
        if (i > diff) return 0;
    }
}

// Loc_StripLineComment: a line of the localization files cut at its first comment mark (0x008333ac) outside double
// quotes (the quotes counted from the line's start through every mark passed over), then its trailing white space (the
// C library's isspace) cleared from the end of the part after the last mark passed over, as the game does it. eax,
// ecx and edx as the game leaves them
void Loc_StripLineComment(X86Context& ctx, uint32_t line, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 8;
    // the game's esi and edi at its calls: the part searched and the quotes counted before it
    auto strstr = [&](uint32_t from, uint32_t count) {
        return CallScratch(0x001EFB10, {{&X86Context::esi, from}, {&X86Context::edi, count}}, {from, 0x008333AC});
    };
    uint32_t seg = line, quotes = 0;
    uint32_t found = strstr(seg, 0);
    kernel::W32(esp0 - 0x14, 0x002A8971);
    for (;;) {
        if (found == 0) {
            ctx.esp = esp;
            return;
        }
        ctx.ecx = found - seg;
        ctx.edx = quotes;
        for (int32_t i = 0; i < int32_t(ctx.ecx); i++)
            if (at<uint8_t>(seg, uint32_t(i)) == 0x22) ctx.edx++;
        if (!(ctx.edx & 1)) break;
        seg = found + 1;
        quotes = ctx.edx;
        found = strstr(seg, quotes);
        kernel::W32(esp0 - 0x14, 0x002A89A5);
    }
    at<uint8_t>(found, 0) = 0;
    ctx.eax = found;
    if (at<uint8_t>(seg, 0) == 0) {
        ctx.esp = esp;
        return;
    }
    uint32_t len = 0;
    while (at<uint8_t>(seg, len) != 0) len++;
    ctx.eax = len;
    ctx.edx = seg + 1;
    ctx.ecx &= ~0xFFu;
    for (int32_t i = int32_t(len) - 1; i >= 0; i--) {
        const uint32_t c = uint32_t(int32_t(at<int8_t>(seg, uint32_t(i))));
        ctx.eax = CallScratch(0x001EEFA0, {{&X86Context::esi, seg}, {&X86Context::edi, uint32_t(i)}}, {c});
        kernel::W32(esp0 - 0x10, 0x002A89DA);
        if (ctx.eax == 0) break;
        at<uint8_t>(seg, uint32_t(i)) = 0;
    }
    ctx.esp = esp;
}

// MSG_ReadStringLine: the string at a message's read position (data +4, read count +0x10) copied into the static
// buffer at 0x0098b3c8 when it is shorter than 0x100 and ends before the message's size (+0xc), the read count moved
// past it and its terminator; else the buffer emptied. Returns the buffer; ecx and edx as the game leaves them
uint32_t MSG_ReadStringLine(X86Context& ctx, uint32_t msg, uint32_t esp0) {
    constexpr uint32_t kBuffer = 0x0098B3C8;
    at<uint32_t>(esp0, -4) = ctx.ebx;
    at<uint32_t>(esp0, -8) = ctx.esi;
    const int32_t read = at<int32_t>(msg, 0x10);
    const uint32_t src = at<uint32_t>(msg, 4) + uint32_t(read);
    int32_t len = 0;
    while (at<uint8_t>(src, uint32_t(len)) != 0) len++;
    ctx.ecx = src;
    ctx.edx &= ~0xFFu;
    if (len >= 0x100 || Wrap(uint32_t(read) + uint32_t(len)) >= at<int32_t>(msg, 0x0C)) {
        title_global<uint8_t>(kBuffer) = 0;
        return kBuffer;
    }
    for (uint32_t i = 0;; i++) {
        const uint8_t c = at<uint8_t>(src, i);
        title_global<uint8_t>(kBuffer + i) = c;
        if (c == 0) break;
    }
    uint32_t copied = 0;
    while (title_global<uint8_t>(kBuffer + copied) != 0) copied++;
    ctx.edx = kBuffer + 1;
    ctx.ecx = uint32_t(at<int32_t>(msg, 0x10)) + copied + 1;
    at<uint32_t>(msg, 0x10) = ctx.ecx;
    return kBuffer;
}

// MatrixMultiply43: out = a * b for 4x3 matrices (three rows of axes, then the translation row: b's translation
// added), each element the sum of its three products in the game's order, element by element in the game's order
// (so out may be one of the inputs as the game allows it); xmm0 and xmm1 the last sum and product
void MatrixMultiply43(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18}, {0x0C, 0x10, 0x0C, 0x0C, 0x00, 0x14, 0x18},
        {0x18, 0x1C, 0x0C, 0x18, 0x00, 0x20, 0x18}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04},
        {0x10, 0x14, 0x1C, 0x10, 0x10, 0x0C, 0x04}, {0x1C, 0x20, 0x1C, 0x1C, 0x10, 0x18, 0x04},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20}, {0x14, 0x14, 0x20, 0x10, 0x14, 0x0C, 0x08},
        {0x20, 0x20, 0x20, 0x1C, 0x14, 0x18, 0x08}, {0x24, 0x28, 0x0C, 0x24, 0x00, 0x2C, 0x18},
        {0x28, 0x2C, 0x1C, 0x28, 0x10, 0x24, 0x04}, {0x2C, 0x2C, 0x20, 0x28, 0x14, 0x24, 0x08},
    };
    float sum = 0.0f, term = 0.0f;
    for (const Element& e : kOrder) {
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.out >= 0x24) sum = sum + at<float>(b, e.out);
        at<float>(out, e.out) = sum;
    }
    LoadSs(ctx.xmm[0], Bits(sum));
    LoadSs(ctx.xmm[1], Bits(term));
    ctx.ecx = a;
}


// Loc_ReadLine: the next line of a localization file's text (the cursor at cursor) copied into out: up to its line
// end (the C library's strchr and strncpy, 0x1ef5e0 and 0x1eed80), the cursor moved to the line end and on past the
// characters of 0x008333a8; or, with no line end, the rest copied and the cursor moved to its end. A copied line has
// its trailing white space (isspace) cleared and its comment cut (Loc_StripLineComment). 0 when the text is used up,
// else 1; ecx and edx as the game leaves them. Its stack argument is not read
uint32_t Loc_ReadLine(X86Context& ctx, uint32_t cursor, uint32_t out, uint32_t esp0) {
    const uint32_t text = at<uint32_t>(cursor, 0);
    if (at<uint8_t>(text, 0) == 0) return 0;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 8;
    const uint32_t nl = CallScratch(0x001EF5E0, {}, {text, 0x0A});
    if (nl) {
        const uint32_t len = nl - text;
        CallScratch(0x001EED80, {}, {out, text, len});
        at<uint8_t>(out, len) = 0;
        ctx.edx = text + len;
        at<uint32_t>(cursor, 0) = ctx.edx;
        ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(ctx.edx, 0);
        while (at<uint8_t>(at<uint32_t>(cursor, 0), 0) != 0) {
            const int8_t ch = at<int8_t>(at<uint32_t>(cursor, 0), 0);
            if (!CallScratch(0x001EF5E0, {}, {0x008333A8, uint32_t(int32_t(ch))})) break;
            ctx.edx = at<uint32_t>(cursor, 0) + 1;
            at<uint32_t>(cursor, 0) = ctx.edx;
        }
    } else {
        uint32_t i = 0;
        for (;;) {
            const uint8_t ch = at<uint8_t>(text, i);
            at<uint8_t>(out, i) = ch;
            i++;
            if (!ch) break;
        }
        ctx.ecx = (text + i) & ~0xFFu;
        ctx.edx = text + (i - 1);
        at<uint32_t>(cursor, 0) = ctx.edx;
    }
    ctx.esp = esp0 - 4;
    if (at<uint8_t>(out, 0) != 0) {
        uint32_t len = 0;
        while (at<uint8_t>(out, len)) len++;
        ctx.ecx &= ~0xFFu;  // the inline strlen's registers
        ctx.edx = out + 1;
        for (int32_t i = int32_t(len) - 1; i >= 0; i--) {
            ctx.ecx = uint32_t(int32_t(at<int8_t>(out, uint32_t(i))));
            if (!CallScratch(0x001EEFA0, {}, {ctx.ecx})) break;
            at<uint8_t>(out, uint32_t(i)) = 0;
        }
        CallScratch(0x002A8960, {{&X86Context::eax, out}}, {});
    }
    ctx.esp = esp;
    return 1;
}
}  // namespace

using decomp::Arg;

// LongNoSwap: the int on the stack, as it is
DECOMP_FUNC(002A9770) {
    ctx.eax = Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// ShortNoSwap: the short on the stack, as it is, into ax (the rest of eax kept)
DECOMP_FUNC(002A97B0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (Arg(ctx, 0) & 0xFFFFu);
    decomp::ReturnCdecl(ctx);
}

// Long64NoSwap: the 64-bit int on the stack, as it is, in edx:eax
DECOMP_FUNC(002A9700) {
    ctx.eax = Arg(ctx, 0);
    ctx.edx = Arg(ctx, 1);
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B40) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsKsc5601Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B80) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisPunct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8BD0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsBig5Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; 1 or 0 in eax
DECOMP_FUNC(002A8C20) {
    ctx.eax = decomp::Loc_IsKsc5601Char(uint8_t(ctx.eax), uint8_t(ctx.ecx)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; the answer in al
DECOMP_FUNC(002A8BA0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisChar(uint8_t(ctx.eax), uint8_t(ctx.ecx)));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; the answer in al, eax's upper bytes from ecx shifted right by 8
DECOMP_FUNC(002A8BF0) {
    ctx.eax = decomp::SetAl(ctx.ecx >> 8, decomp::Loc_IsBig5Char(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; 1 or 0 in eax
DECOMP_FUNC(002AFA40) {
    ctx.eax = decomp::Loc_IsGb2312Char(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// std_exception_Ctor: std::exception with no message (its text and "free it" flag cleared, its vtable set); this in
// ecx, returned
DECOMP_FUNC(001EF700) {
    decomp::at<uint32_t>(ctx.ecx, 4) = 0;
    decomp::at<uint32_t>(ctx.ecx, 8) = 0;
    decomp::at<uint32_t>(ctx.ecx, 0) = decomp::kStdExceptionVtable;
    ctx.eax = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// the pak in ecx
DECOMP_FUNC(0028C700) {
    ctx.eax = decomp::Pak_TopZoneId(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the key on the stack (its address passed on)
DECOMP_FUNC(002F6320) {
    ctx.eax = decomp::IntHashMap_FindValue(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out and the vector's x, y, z and the scale on the stack
DECOMP_FUNC(00182090) {
    ctx.eax = decomp::Vec3_SetScaled(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the direction in esi; the answer in al
DECOMP_FUNC(00295B80) {
    decomp::DirToByte(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the output in eax
DECOMP_FUNC(00248DD0) {
    decomp::Q_CleanStrLower(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the array and the value on the stack
DECOMP_FUNC(0019BA60) {
    decomp::PtrArray_RemoveValue(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the key in ecx
DECOMP_FUNC(0028FAD0) {
    ctx.eax = decomp::Pak_FindZone(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the fraction on the stack (removed by the function)
DECOMP_FUNC(0028BD30) {
    decomp::Pak_ReportProgress(ctx, ctx.eax, decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the pak in ecx
DECOMP_FUNC(0028BDB0) {
    decomp::Pak_Clear(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the keyword in edi, the cursor's address in esi
DECOMP_FUNC(002A89F0) {
    ctx.eax = decomp::Loc_MatchKeyword(ctx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(002A8A80) {
    ctx.eax = decomp::Loc_StripFileExtension(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(0028CCF0) {
    decomp::Pak_CollectLoadedZoneIds(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the pak on the stack (removed by the function; the name left in its slot)
DECOMP_FUNC(0028F5C0) {
    ctx.eax = decomp::Pak_FindZoneByName(ctx, ctx.eax, Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the pak in ecx, the zone on the stack (removed by the function)
DECOMP_FUNC(0028BC50) {
    decomp::Pak_PushZoneIds_r(ctx, ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// out in esi, the yaw on the stack (the game leaves it in radians there)
DECOMP_FUNC(002A4520) {
    decomp::YawToAxis(ctx, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the angles in ecx, out in ebx
DECOMP_FUNC(002DB350) {
    decomp::AnglesToAxisVec4(ctx, ctx.ecx, ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out on the stack
DECOMP_FUNC(002A2C40) {
    decomp::vectoangles_ToOut(ctx, Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(00297500) {
    decomp::MatrixInverse43(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the matrix in eax, out in ecx, the point on the stack
DECOMP_FUNC(002BFC10) {
    ctx.edx = decomp::Arg(ctx, 0);
    decomp::Mat43_UntransformPoint(ctx, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx
DECOMP_FUNC(002A3180) {
    decomp::Vec3NormalizeSimd(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Cmd_NglStats_f, Cmd_Invinc_f, Cmd_List_f, Cmd_Echo_f: commands left empty in this build
DECOMP_FUNC(00248DB0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0024D240) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(002AA870) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(002AAAD0) { decomp::ReturnCdecl(ctx); }

// HashMap_Find: this in ecx, out and the key's address on the stack (removed by the function)
DECOMP_FUNC(0017CB40) {
    ctx.eax = decomp::HashMap_FindThis<false>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// HashMap_Find_2: the same with signed keys
DECOMP_FUNC(001E6330) {
    ctx.eax = decomp::HashMap_FindThis<true>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// this in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(0028E550) {
    ctx.eax = decomp::MemContext_FindById(ctx, ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// this in ecx; out, first and last on the stack (removed by the function)
DECOMP_FUNC(0017CD50) {
    using decomp::Arg;
    ctx.eax = decomp::std_vector_Erase4(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    ctx.esp += 16;
}

// the filter in edx, the name in eax, the case flag on the stack
DECOMP_FUNC(00299CC0) {
    ctx.eax = decomp::Com_FilterPath(ctx, ctx.edx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030F3F0) {
    decomp::Loc_AppendLanguageSuffix(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(0029C8C0) {
    decomp::Mat44_GetAxis(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A8410) {
    decomp::Com_InitNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029C570) {
    decomp::Com_ResetNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b in xmm2, scale and the step count on the stack; returns in xmm0
DECOMP_FUNC(0024C0E0) {
    decomp::AngleWrapNear(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b in xmm1, scale on the stack; returns in xmm0
DECOMP_FUNC(0024C1D0) {
    decomp::AngleWrapNear2(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// x and y on the stack
DECOMP_FUNC(002A32E0) {
    decomp::RandomPointInUnitCircle(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in esi, b in eax, c in ecx, the plane in edi
DECOMP_FUNC(00299D50) {
    ctx.eax = decomp::PlaneFromPoints(ctx, ctx.esi, ctx.eax, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// str, sub and casesensitive on the stack
DECOMP_FUNC(00293D20) {
    ctx.eax = decomp::Com_StringContains(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the line in eax
DECOMP_FUNC(002A8960) {
    decomp::Loc_StripLineComment(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// the message in edi
DECOMP_FUNC(002AA480) {
    ctx.eax = decomp::MSG_ReadStringLine(ctx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// b in eax, out in edx, a on the stack
DECOMP_FUNC(002954A0) {
    decomp::MatrixMultiply43(ctx, decomp::Arg(ctx, 0), ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t kLocStrings = 0x0095F5D8;    // the localized strings' table
constexpr uint32_t kLocHashName = 0x00024440;   // the name's key (the name in eax)
constexpr uint32_t kLocFind = 0x002984F0;       // the table's entry for a key (the table in eax; the key, popped)
constexpr uint32_t kLocMissing = 0x008379B4;    // what an entry with no text gives

// Loc_GetString: the localized text of a name (in esi): the name itself when the table has no entry for it, the
// "missing" text when its entry has none; 0 for 0
uint32_t Loc_GetString(X86Context& c, uint32_t name) {
    if (name == 0) return 0;
    const uint32_t esp0 = c.esp;
    const uint32_t table = title_global<uint32_t>(kLocStrings);
    kernel::W32(esp0 - 4, c.edi);  // push edi
    c.esp = esp0 - 4;
    const uint32_t key = CallScratch(kLocHashName, {{&X86Context::eax, name}}, {});
    const uint32_t entry = CallScratch(kLocFind, {{&X86Context::eax, table}}, {key});
    c.esp = esp0;
    if (entry == 0) return name;
    const uint32_t text = at<uint32_t>(entry, 8);
    return text != 0 ? text : kLocMissing;
}
}  // namespace
}  // namespace

// the name in esi
DECOMP_FUNC(0029D5F0) {
    ctx.eax = decomp::Loc_GetString(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the cursor's address in eax, the line's buffer in ebx; one stack argument, removed by the function
DECOMP_FUNC(002AF930) {
    ctx.eax = decomp::Loc_ReadLine(ctx, ctx.eax, ctx.ebx, ctx.esp);
    ctx.esp += 4 + 4;
}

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
constexpr uint32_t kZMalloc = 0x00042C50;             // Z_Malloc(tag, size)
constexpr uint32_t kMemContextAlloc = 0x0028C0F0;     // MemContext_Alloc(ecx context; tag, size)
constexpr uint32_t kMemContextPush = 0x0028F6C0;      // MemContext_Push(esi context, edi id)
constexpr uint32_t kSkillEasy = 0x002C5200;           // the skill cvars set for each difficulty
constexpr uint32_t kSkillNormal = 0x002C51A0;
constexpr uint32_t kSkillHard = 0x002C5140;
constexpr uint32_t kZoneMemContexts = 0x0095F638;     // the zones' memory contexts
constexpr uint32_t kScopeFlag = 0x0095F5D0;           // whether allocations go to a memory context
constexpr uint32_t kScopeFlagNext = 0x0095F5D1;
}  // namespace

// MemContext_AllocOrHeap: a block from the zone's memory context (id -1 for none; an id outside 0..0x62 asks a null
// context) or, when that gives nothing, from the zone heap. Returns the block; ecx and edx as the last call leaves
// them
uint32_t MemContext_AllocOrHeap(uint32_t entry, uint32_t id, uint32_t contexts, uint32_t tag, uint32_t size) {
    if (id != 0xFFFFFFFFu) {
        const uint32_t context = int32_t(id) >= 0 && int32_t(id) < 0x63 ? at<uint32_t>(contexts, 0x38 + id * 4) : 0;
        if (CallAt_qcommon_glue(entry, kMemContextAlloc, {{&X86Context::ecx, context}}, {tag, size}) != 0) return t_ctx->eax;
    }
    return CallAt_qcommon_glue(entry, kZMalloc, {}, {tag, size});
}

// MemContextScope_Enter: a scope's memory context id kept, and unless it is -1, the scope flag's next value set,
// the old flag kept in the scope and the flag set while the zone's context is pushed. Returns the scope
uint32_t MemContextScope_Enter(uint32_t entry, uint32_t scope, uint32_t id, uint8_t flag) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(scope, 0) = id;
    if (id != 0xFFFFFFFFu) {
        title_global<uint8_t>(kScopeFlagNext) = flag;
        const uint8_t old = title_global<uint8_t>(kScopeFlag);
        const uint32_t contexts = title_global<uint32_t>(kZoneMemContexts);
        title_global<uint8_t>(kScopeFlag) = 1;
        at<uint8_t>(scope, 4) = old;
        CallAt_qcommon_glue(entry - 0x0C, kMemContextPush,
               {{&X86Context::eax, Lo8(ctx.eax, old)}, {&X86Context::ebx, scope}, {&X86Context::esi, contexts},
                {&X86Context::edi, id}},
               {});
    }
    return scope;
}

// Com_Prefetch: for the read modes (0 and 2), a block of up to 0x1000 bytes touched one 0x20-byte line at a time (the
// reads only warm the cache, so nothing is read here). eax 0 for those modes, else mode - 2; ecx 0 after the loop
void Com_Prefetch(uint32_t mode) {
    X86Context& ctx = *t_ctx;
    if (mode != 0 && mode != 2) {
        ctx.eax = mode - 2;
        return;
    }
    ctx.eax = 0;
    ctx.ecx = 0;
}

// Profile_ApplySkill: the skill cvars of the profile's difficulty (+0x20: 0, 1 or 2) set, the difficulty read again
// after each
void Profile_ApplySkill(uint32_t entry, uint32_t profile) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(profile, 0x20);
    if (ctx.eax == 0) CallAt_qcommon_glue(entry, kSkillEasy, {}, {});
    if (at<uint32_t>(profile, 0x20) == 1) CallAt_qcommon_glue(entry, kSkillNormal, {}, {});
    if (at<uint32_t>(profile, 0x20) == 2) CallAt_qcommon_glue(entry, kSkillHard, {}, {});
}
}  // namespace

using decomp::Arg;

// MemContext_AllocOrHeap: the id in eax, the contexts in ecx, the tag in edi, the size in esi
DECOMP_FUNC(0028C560) {
    ctx.eax = decomp::MemContext_AllocOrHeap(ctx.esp, ctx.eax, ctx.ecx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// MemContextScope_Enter: the flag in al, the id in ecx, the scope on the stack (removed by the function)
DECOMP_FUNC(0028FCC0) {
    ctx.eax = decomp::MemContextScope_Enter(ctx.esp, Arg(ctx, 0), ctx.ecx, uint8_t(ctx.eax));
    ctx.esp += 8;
}

// Com_Prefetch: the mode in eax; the block and its size on the stack
DECOMP_FUNC(002939D0) {
    decomp::Com_Prefetch(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Profile_ApplySkill: the profile in esi
DECOMP_FUNC(003304F0) {
    decomp::Profile_ApplySkill(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_math.cpp ----
// The common engine's maths helpers: two bounding spheres merged, a 3x4 rotation matrix from an axis and the sine
// and cosine of its angle, from a rotation vector and between two vectors, a quaternion from a rotation vector, a
// quaternion to a 4x4 matrix and back, a rigid 4x4 matrix inverted, a fast arc cosine, a ray's fraction to a plane,
// angle differences wrapped into [-180, 180] (one angle, two angles against the view's, three against another set),
// 2D and 3D distances, the pitch of a plane along a yaw, a rotation matrix's angles, a general 4x4 matrix inverted,
// a vector's angles (vectoangles, and its copy without the wrap to [0, 360)), the noise tables made, and a
// vector's yaw (two ways) and pitch.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kOne = 0x0083EB20;      // 1.0f
constexpr uint32_t kHalf = 0x0083EB24;     // 0.5f
constexpr uint32_t k180 = 0x0083EB60;      // 180.0f
constexpr uint32_t k360 = 0x0083EBCC;      // 360.0f
constexpr uint32_t kMinus180 = 0x0083EBD0; // -180.0f
constexpr uint32_t k360d = 0x0083ED40;     // 360.0 (double), the fmod divisor
constexpr uint32_t kZero = 0x0083ED20;     // 0.0f
constexpr uint32_t kTwo = 0x0083EBA8;      // 2.0f
constexpr uint32_t k90 = 0x0083EB64;       // 90.0f
constexpr uint32_t k270 = 0x0083EFCC;      // 270.0f
constexpr uint32_t kMinus90 = 0x0083EFC8;  // -90.0f
constexpr uint32_t kHalfPi = 0x0083ED0C;   // pi / 2
constexpr uint32_t kPi = 0x0083ED00;       // pi

// fmod(x, y) through the game's C library (__CIfmod 0x0033acda: x and y on the x87 stack, the result left there);
// eax, ecx and edx as it leaves them
double CrtFmod(double x, double y) {
    X86Context& c = *t_ctx;
    x87_push(c, x);
    x87_push(c, y);
    CallScratch(0x0033ACDA, {}, {});
    const double r = c.st[c.top & 7];
    x87_pop(c);
    return r;
}

// the square root of an x87 value through the game's C library (__CIsqrt 0x0033acf4); eax, ecx and edx as it leaves
// them
double CrtSqrt_qcommon_math(double x) {
    X86Context& c = *t_ctx;
    x87_push(c, x);
    CallScratch(0x0033ACF4, {}, {});
    const double r = c.st[c.top & 7];
    x87_pop(c);
    return r;
}

void SetLanes(X86Xmm& x, float a, float b, float c, float d) {
    x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d;
}

// an angle difference a - b (x87, at the game's precision) taken mod 360 and stored as a float, then brought into
// [-180, 180] by one step of 360 each way (the game's SSE compares); xmm0 the answer and xmm1 -180
float AngleDiff180(float a, float b, float& raw) {
    raw = float(CrtFmod(X87(double(a) - double(b)), title_global<double>(k360d)));
    float v = raw;
    if (v > g(k180)) v = v - g(k360);
    if (g(kMinus180) > v) v = v + g(k360);
    SetLanes(t_ctx->xmm[0], v, 0.0f, 0.0f, 0.0f);
    SetLanes(t_ctx->xmm[1], g(kMinus180), 0.0f, 0.0f, 0.0f);
    return v;
}

// the SSE length of a 4-lane vector's first three lanes as the game takes it: x*x + y*y + z*z, and when that is not
// equal to the constant's first lane (zero), its square root by rsqrtss and one Newton step with the two constants
// (the recompiled rsqrtss is exact, and so is this one); an equal or not-a-number sum is returned as it is
float SseLength(float x, float y, float z, uint32_t zero, uint32_t three, uint32_t half, bool* copied = nullptr) {
    const float xx = x * x, yy = y * y, zz = z * z;
    float sum = xx + yy;
    sum = sum + zz;
    if (copied) *copied = sum == g(zero) || sum != sum;
    if (sum == g(zero) || sum != sum) return sum;
    const float r = 1.0f / std::sqrt(sum);
    const float x0 = sum * r;
    const float x4 = x0 * r;
    float v = g(three) - x4;
    v = v * x0;
    v = v * g(half);
    return v;
}
}  // namespace

// Quat_FromRotationVector: the quaternion of the rotation about v (16 bytes) by its length: the identity (0, 0, 0,
// 1) for a zero length; else the axis times the sine of half the length and the cosine, normalized by their x87
// length (the recompiled fsin and fcos). The out quaternion is written as the game writes it, so an out that is v
// reads the parts already written. ah as lahf leaves it after the zero test
void Quat_FromRotationVector(X86Context& c, uint32_t out, uint32_t v) {
    float vv[4];
    for (int i = 0; i < 4; i++) vv[i] = at<float>(v, i * 4);
    bool copied = false;
    const float len = SseLength(vv[0], vv[1], vv[2], 0x0082E680, 0x0082E660, 0x0082E670, &copied);
    // a zero or not-a-number squared length is copied through the frame, its last lane (w * w) left in eax; then lahf
    // after the ucomiss of the length with 0
    if (copied) c.eax = Bits(vv[3] * vv[3]);
    const uint32_t ah = len != len ? 0x47 : len < 0.0f ? 0x03 : len == 0.0f ? 0x42 : 0x02;
    c.eax = (c.eax & 0xFFFF00FFu) | (ah << 8);
    if (len == 0.0f) {
        at<float>(out, 8) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 0) = 0.0f;
        at<uint32_t>(out, 12) = title_global<uint32_t>(kOne);
        return;
    }
    const double half = X87(double(len) * double(g(kHalf)));
    const float inv = g(kOne) / len;
    const float s = float(std::sin(half));
    const float co = float(std::cos(half));
    const float q0 = s * (vv[0] * inv);
    at<float>(out, 0) = q0;
    const float q1 = s * (at<float>(v, 4) * inv);
    at<float>(out, 4) = q1;
    const float q2 = s * (at<float>(v, 8) * inv);
    double sum = X87(double(q2) * double(q2));
    sum = X87(sum + X87(double(q1) * double(q1)));
    sum = X87(sum + X87(double(co) * double(co)));
    sum = X87(sum + X87(double(q0) * double(q0)));
    const float norm = float(X87(std::sqrt(sum)));
    const float k = g(kOne) / norm;
    at<float>(out, 0) = k * q0;
    at<float>(out, 4) = k * q1;
    at<float>(out, 8) = k * q2;
    at<float>(out, 12) = k * co;
}

// AnglesNormalize180: out = a - b by component (edi a, esi b), each wrapped into [-180, 180]; the last raw
// difference kept in out's stack slot. ecx b's last word, edx a's last word
void AnglesNormalize180(X86Context& c, uint32_t a, uint32_t b, uint32_t slot) {
    const uint32_t out = at<uint32_t>(slot, 0);
    float raw = 0.0f;
    for (uint32_t i = 0; i < 3; i++) {
        const float v = AngleDiff180(at<float>(a, i * 4), at<float>(b, i * 4), raw);
        at<float>(slot, 0) = raw;
        at<float>(out, i * 4) = v;
    }
    c.ecx = at<uint32_t>(b, 8);
}

// Angles2Normalize180: the pitch and yaw (esi) made relative to the view's 0x00972c10 and wrapped into [-180, 180];
// ecx the yaw's raw difference
void Angles2Normalize180(X86Context& c, uint32_t angles) {
    float raw = 0.0f;
    for (uint32_t i = 0; i < 2; i++) {
        const float v = AngleDiff180(at<float>(angles, i * 4), title_global<float>(0x00972C10 + i * 4), raw);
        at<float>(angles, i * 4) = v;
    }
    c.ecx = Bits(raw);
}

// Vec2Distance and Vec3Distance: the distance between a (eax) and b (ecx), the differences stored as floats and their
// squares summed in x87 from the last, the square root through the C library, stored as a float
double VecDistance(uint32_t a, uint32_t b, uint32_t n) {
    float d[3];
    for (uint32_t i = 0; i < n; i++) d[i] = float(X87(double(at<float>(a, i * 4)) - double(at<float>(b, i * 4))));
    double sum = X87(double(d[n - 1]) * double(d[n - 1]));
    for (uint32_t i = n - 1; i-- > 0;) sum = X87(sum + X87(double(d[i]) * double(d[i])));
    return double(float(CrtSqrt_qcommon_math(sum)));
}

// Plane_PitchAlongYaw: the pitch (Vec3_PitchDegrees, in xmm0) of the yaw's direction (FastSinCos of the yaw in
// radians, x87; the radians and the cosine kept in the yaw's stack slot) projected onto the plane of normal n (eax):
// the direction minus n times its dot with n over n's squared length
void Plane_PitchAlongYaw(X86Context& c, uint32_t n, uint32_t slot) {
    at<float>(slot, 0) = float(X87(double(at<float>(slot, 0)) * double(g(0x0083EDD8))));
    GuestArray<float, 4> dir({});
    CallScratch(0x000110F0, {{&X86Context::eax, dir.addr()}, {&X86Context::ecx, slot}}, {at<uint32_t>(slot, 0)});
    const float b = at<float>(dir.addr(), 0), a = at<float>(slot, 0);
    const float n0 = at<float>(n, 0), n1 = at<float>(n, 4), n2 = at<float>(n, 8);
    const float n11 = n1 * n1, n00 = n0 * n0, n22 = n2 * n2;
    float len2 = n00 + n11;
    len2 = len2 + n22;
    const float inv = g(kOne) / len2;
    const float zero = 0.0f;
    float d = n0 * a;
    const float e = b * n1;
    d = d + e;
    const float f = n2 * zero;
    d = d + f;
    d = d * inv;
    float k0 = n0 * inv;
    float k1 = inv * n1;
    float k2 = inv * n2;
    k0 = k0 * d, k1 = k1 * d, k2 = k2 * d;
    at<float>(dir.addr(), 0) = a - k0;
    at<float>(dir.addr(), 4) = b - k1;
    at<float>(dir.addr(), 8) = zero - k2;
    CallScratch(0x002A11F0, {{&X86Context::esi, dir.addr()}}, {});
}

// Quat_ToMat44: the 4x4 matrix of the quaternion q (x, y, z, w; scaled by 0x0083eba8 over its squared length) with
// the translation t (16 bytes; 0x0082e290 when there is none) as its last row; each rotation row's fourth float
// repeats its first, as the game's reused frame slots leave it. eax and edx the last row's last two words, ecx its
// address
void Quat_ToMat44(X86Context& c, uint32_t out, uint32_t t, uint32_t q) {
    const float x = at<float>(q, 0), y = at<float>(q, 4), z = at<float>(q, 8), w = at<float>(q, 12);
    const float ww = w * w, xx = x * x, yy = y * y, zz = z * z;
    float n = ww + xx;
    n = n + yy;
    n = n + zz;
    const float s = g(0x0083EBA8) / n;
    const float XX = xx * s, YY = yy * s, ZZ = zz * s;
    const float yx = y * x, ys = y * s, xs = x * s, sw = s * w;
    const float XY = yx * s, YW = ys * w, XZ = xs * z, XW = xs * w, WZ = sw * z, YZ = ys * z;
    const float zy = ZZ + YY, zx = ZZ + XX, yx2 = YY + XX;
    const float r00 = g(0x0083EB20) - zy;
    const float row0[4] = {r00, WZ + XY, XZ - YW, r00};
    const float a = XY - WZ;
    const float row1[4] = {a, g(0x0083EB20) - zx, YZ + XW, a};
    const float b = YW + XZ;
    const float row2[4] = {b, YZ - XW, g(0x0083EB20) - yx2, b};
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(out, i * 4) = row0[i];
        at<float>(out, 0x10 + i * 4) = row1[i];
        at<float>(out, 0x20 + i * 4) = row2[i];
    }
    const uint32_t src = t ? t : 0x0082E290;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x30 + i * 4) = at<uint32_t>(src, i * 4);
    c.eax = at<uint32_t>(src, 8), c.edx = at<uint32_t>(src, 12), c.ecx = out + 0x30;
}

// Mat44_ToQuatTranslation: the 4x4 matrix's translation (its last row) into t when there is one, and its rotation's
// quaternion into q: from the trace when it is not below 0x0083eafc, else from the largest diagonal term (x87 square
// roots); the trace sum and then the root kept in q's stack slot. Answers whether the quaternion's x87 length is
// within 0x0083ed50 of 1. ecx the first two diagonal terms' sum, edx 0 off the trace path
uint32_t Mat44_ToQuatTranslation(X86Context& c, uint32_t m, uint32_t t, uint32_t slot) {
    const uint32_t q = at<uint32_t>(slot, 0);
    if (t)
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(t, i * 4) = at<uint32_t>(m, 0x30 + i * 4);
    auto M = [&](uint32_t i) { return at<float>(m, i * 4); };
    const float t1 = M(5) + M(10);
    const float tr = t1 + M(0);
    at<float>(slot, 0) = tr;
    const double one = double(g(0x0083EB20)), half = double(g(0x0083EB24));
    // the root of v + 1 kept in the slot, half of it into q[slot_index], and 0.5 over the kept root
    auto root = [&](double v, uint32_t index) {
        const double r = X87(std::sqrt(X87(v + one)));
        at<float>(slot, 0) = float(r);
        at<float>(q, index * 4) = float(X87(r * half));
        return g(0x0083EB24) / at<float>(slot, 0);
    };
    float k = 0.0f, last = 0.0f;
    if (!(tr < g(0x0083EAFC) || tr != tr)) {
        k = root(double(tr), 3);
        at<float>(q, 0) = (M(6) - M(9)) * k;
        at<float>(q, 4) = (M(8) - M(2)) * k;
        last = (M(1) - M(4)) * k;
        at<float>(q, 8) = last;
    } else {
        uint32_t i = M(5) > M(0) ? 1 : 0;
        if (M(10) > M(i * 5)) i = 2;
        c.edx = 0;
        if (i == 2) {
            k = root(X87(double(M(10)) - X87(double(M(5)) + double(M(0)))), 2);
            at<float>(q, 0) = (M(8) + M(2)) * k;
            at<float>(q, 4) = (M(9) + M(6)) * k;
            last = (M(1) - M(4)) * k;
        } else if (i == 1) {
            k = root(X87(double(M(5)) - X87(double(M(0)) + double(M(10)))), 1);
            at<float>(q, 8) = (M(9) + M(6)) * k;
            at<float>(q, 0) = (M(4) + M(1)) * k;
            last = (M(8) - M(2)) * k;
        } else {
            k = root(X87(double(M(0)) - double(t1)), 0);
            at<float>(q, 4) = (M(4) + M(1)) * k;
            at<float>(q, 8) = (M(8) + M(2)) * k;
            last = (M(6) - M(9)) * k;
        }
        at<float>(q, 12) = last;
    }
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0, c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = k, c.xmm[1].f[0] = last;
    const double q0 = at<float>(q, 0), q1 = at<float>(q, 4), q2 = at<float>(q, 8), q3 = at<float>(q, 12);
    double sum = X87(X87(q0 * q0) + X87(q1 * q1));
    sum = X87(sum + X87(q2 * q2));
    sum = X87(sum + X87(q3 * q3));
    const double d = std::fabs(X87(one - X87(std::sqrt(sum))));
    c.ecx = Bits(t1);
    return double(g(0x0083ED50)) > d ? 1 : 0;
}

// MatrixToAngles and AxisToAngles: the angles of a rotation's axes (the forward axis at m, the left axis at
// m + left): pitch and yaw from the forward axis (vectoangles 0x002a0850), then the roll from the left axis turned
// back by the yaw and the pitch (FastSinCos of each in radians, x87, as the game passes them through its frame) and
// its pitch (vectopitch 0x002a0ea0, in xmm0), flipped through 180 when the turned axis points down. eax, ecx and edx
// as vectopitch leaves them
void MatrixToAngles(X86Context& c, uint32_t angles, uint32_t m, uint32_t left) {
    CallScratch(0x002A0850, {{&X86Context::eax, angles}, {&X86Context::ecx, m}, {&X86Context::esi, m},
                             {&X86Context::edi, angles}}, {});
    const float l0 = at<float>(m, left), l1 = at<float>(m, left + 4), l2 = at<float>(m, left + 8);
    const double c_rad = double(g(0x0083ED00)), c_180 = double(g(0x0083EB60));
    GuestArray<float, 4> sc({});  // the frame's two FastSinCos outputs: +0 the first lane, +4 the second
    const uint32_t first = sc.addr(), second = sc.addr() + 4;
    const float yaw = float(X87(X87(-double(at<float>(angles, 4)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(yaw)});
    const float p1 = at<float>(second, 0), p0 = at<float>(first, 0);
    const float a1 = p1 * l0, a2 = p0 * l1, b1 = p1 * l1, b2 = p0 * l0;
    const float u = a1 - a2, v1 = b1 + b2;
    const float pitch = float(X87(X87(-double(at<float>(angles, 0)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(pitch)});
    const float q0 = at<float>(first, 0), q1 = at<float>(second, 0);
    const float e1 = u * q1, e2 = q0 * l2, f1 = q1 * l2, f2 = u * q0;
    GuestArray<float, 4> vec({e1 + e2, v1, f1 - f2});
    CallScratch(0x002A0EA0, {{&X86Context::esi, vec.addr()}}, {});
    const float r = c.xmm[0].f[0];
    for (int i = 0; i < 4; i++) c.xmm[1].u[i] = 0;
    if (0.0f > v1) {
        c.xmm[1].f[0] = 0.0f > r ? g(0x0083EB60) : g(0x0083EBD0);
        c.xmm[1].f[0] = c.xmm[1].f[0] + r;
    } else {
        c.xmm[1].f[0] = 0.0f - r;
    }
    at<float>(angles, 8) = c.xmm[1].f[0];
}
namespace {

// eax after a compare of a with b (ucomiss, or fucomip at double width) and lahf: ah holds ZF, PF, bit 1 and CF
uint32_t LahfCompareD(uint32_t eax, double a, double b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}

// vectoangles' SSE registers xmm0..xmm4: each write fills the low lane and clears the other three, as every write in
// the game's code does (movss from memory, movaps from a register already so, xorps, or a scalar op on one)
struct VecRegs {
    X86Context& c;
    float operator[](int i) const { return c.xmm[i].f[0]; }
    void set(int i, float v) { SetLanes(c.xmm[i], v, 0.0f, 0.0f, 0.0f); }
};

// the arc sine of t (0 <= t < 0.5, 0x0083eb24) by its odd series t + t^3 c3 + t^5 c5 + t^7 c7 (SSE); xmm0 the
// answer, xmm1 to xmm3 as the game leaves them
void AsinSmall(VecRegs& x, float t) {
    x.set(2, t * t);
    x.set(0, x[2] * t);              // t^3
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE9C));
    x.set(1, x[1] * x[2]);           // t^5
    x.set(3, x[1]);
    x.set(1, x[1] * g(0x0083EE98));
    x.set(3, x[3] * x[2]);           // t^7
    x.set(3, x[3] * g(0x0083EE94));
    x.set(1, x[1] + x[3]);
    x.set(0, x[0] + x[1]);
    x.set(0, x[0] + t);
}

// the arc sine of t (t >= 0.5, or not a number) as pi/2 (0x0083ee88) less the series in s = sqrt(|(1 - t) / 2|)
// (x87 for s, through the C library's square root); xmm0 and xmm4 the answer, xmm1 to xmm3 as the game leaves them
void AsinLarge(VecRegs& x, float t) {
    double d = X87(double(g(kOne)) - double(t));
    d = X87(d * double(g(kHalf)));
    const float half_gap = std::fabs(float(d));
    const float s = float(CrtSqrt_qcommon_math(double(half_gap)));
    x.set(2, s);
    x.set(3, s * s);
    x.set(0, x[3] * s);              // s^3
    x.set(2, s * g(kTwo));
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE90));
    x.set(1, x[1] * x[3]);           // s^5
    x.set(4, x[1]);
    x.set(1, x[1] * g(0x0083ED2C));
    x.set(4, x[4] * x[3]);           // s^7
    x.set(4, x[4] * g(0x0083EE8C));
    x.set(4, x[4] - x[1]);
    x.set(4, x[4] - x[0]);
    x.set(4, x[4] - x[2]);
    x.set(4, x[4] + g(0x0083EE88));
    x.set(0, x[4]);
}

// the arc sine of the smaller of a and b (both >= 0) over len, the hypotenuse: t = (1 / len) times it, then the
// series by t's size. When a > b, the angle from b's axis: pi/2 less it. The answer in xmm0 and, when from_b_axis,
// also in xmm1
float AtanFromAsin(VecRegs& x, float a, float b, float len) {
    const float inv = float(X87(double(g(kOne)) / double(len)));
    x.set(0, a);
    x.set(1, b);
    x.set(4, inv);
    const bool from_b_axis = a > b;
    x.set(4, x[4] * (from_b_axis ? b : a));
    const float t = x[4];
    x.set(0, g(kHalf));
    if (g(kHalf) > t) AsinSmall(x, t);
    else AsinLarge(x, t);
    if (from_b_axis) {
        x.set(1, g(kHalfPi));
        x.set(1, x[1] - x[0]);
        x.set(0, x[1]);
    }
    return x[0];
}
}  // namespace

// vectoangles: the pitch, yaw and roll (0) in degrees of the vector v (esi) into angles (edi; it may be v). A
// vector along z (x and y both 0) gets yaw 0 and pitch 270 (up, z > 0) or 90. Otherwise each angle is an arc
// tangent built from the game's arc sine series: the yaw of (x, y), then the pitch of z against the length of (x, y),
// each skipped (0) when the two sizes add to 0 (0x0083ed20), turned into its quadrant, scaled to degrees (180 and
// -180 over pi) and brought to [0, 360). Square roots go through the C library (__CIsqrt), x87 sums at the game's
// precision. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx; edx = z), xmm0
// the yaw, xmm1 0, xmm2 to xmm4 as the series leave them
void VecToAngles(X86Context& c, uint32_t v, uint32_t angles) {
    VecRegs x{c};
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    x.set(0, vy);
    x.set(1, 0.0f);
    c.eax = LahfCompareD(c.eax, vy, 0.0);
    float yaw = 0.0f, pitch;
    bool straight = false;
    if (vy == 0.0f) {
        x.set(0, vx);
        c.eax = LahfCompareD(c.eax, vx, 0.0);
        straight = vx == 0.0f;
    }
    if (straight) {
        x.set(0, vz);
        x.set(0, vz > 0.0f ? g(k270) : g(k90));
        pitch = x[0];
    } else {
        // the yaw: atan2(y, x)
        c.eax = Bits(vx);
        c.ecx = Bits(vy);
        const float ax = float(std::fabs(double(vx)));
        const float ay = float(std::fabs(double(vy)));
        const double sum = X87(double(ay) + double(ax));
        c.eax = LahfCompareD(c.eax, double(g(kZero)), sum);
        if (double(g(kZero)) == sum) {
            x.set(0, x[1]);
        } else {
            const double yy = X87(double(vy) * double(vy));
            const double xx = X87(double(vx) * double(vx));
            const float len = float(CrtSqrt_qcommon_math(X87(yy + xx)));
            x.set(1, AtanFromAsin(x, ay, ax, len));
            x.set(0, 0.0f);
            if (0.0f > vx) {
                x.set(2, g(kPi) - x[1]);
                x.set(1, x[2]);
            }
            if (0.0f > vy) {
                x.set(0, x[0] - x[1]);
                x.set(1, x[0]);
            }
            x.set(0, x[1]);
            x.set(1, 0.0f);
        }
        x.set(0, x[0] * g(k180));
        x.set(0, x[0] / g(kPi));
        yaw = x[0];
        if (x[1] > x[0]) {
            x.set(0, x[0] + g(k360));
            yaw = x[0];
        }
        // the pitch: atan2(z, the length in the plane)
        x.set(0, vy);
        x.set(1, vx);
        x.set(2, x[0]);
        x.set(2, x[2] * x[0]);
        x.set(0, x[1]);
        x.set(0, x[0] * x[1]);
        x.set(2, x[2] + x[0]);
        const float flat = float(CrtSqrt_qcommon_math(double(x[2])));
        c.edx = Bits(vz);
        const float ah = float(std::fabs(double(flat)));
        const float az = float(std::fabs(double(vz)));
        const double sum2 = X87(double(az) + double(ah));
        c.eax = LahfCompareD(c.eax, double(g(kZero)), sum2);
        if (double(g(kZero)) == sum2) {
            x.set(0, 0.0f);
        } else {
            const double zz = X87(double(vz) * double(vz));
            const double ff = X87(double(flat) * double(flat));
            const float len = float(CrtSqrt_qcommon_math(X87(zz + ff)));
            AtanFromAsin(x, az, ah, len);
            x.set(1, 0.0f);
            if (0.0f > flat) {
                x.set(2, g(kPi) - x[0]);
                x.set(0, x[2]);
            }
            if (0.0f > vz) {
                x.set(1, x[1] - x[0]);
                x.set(0, x[1]);
            }
        }
        x.set(0, x[0] * g(kMinus180));
        x.set(0, x[0] / g(kPi));
        x.set(1, 0.0f);
        if (x[1] > x[0]) x.set(0, x[0] + g(k360));
        pitch = x[0];
    }
    at<float>(angles, 0) = pitch;
    x.set(0, yaw);
    at<float>(angles, 4) = yaw;
    at<float>(angles, 8) = x[1];
}

// vectoangles_2: vectoangles (above) without the wrap to [0, 360): the pitch, yaw and roll (0) in degrees of the
// vector v (esi) into angles (edi; it may be v), each in (-180, 180]. A vector along z (x and y both 0) gets yaw 0 and
// pitch -90 (up, z > 0, 0x0083efc8) or 90. The same arc tangents as vectoangles, but the game keeps the vector's y
// in xmm1 and the zero in xmm0 at the start, the yaw on the stack instead of xmm0, and leaves xmm0 0, xmm1 the pitch
// and xmm2 the yaw at the end. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx;
// edx = z), xmm3 and xmm4 as the series leave them
void VecToAngles2(X86Context& c, uint32_t v, uint32_t angles) {
    VecRegs x{c};
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    x.set(1, vy);
    x.set(0, 0.0f);
    c.eax = LahfCompareD(c.eax, vy, 0.0);
    bool straight = false;
    if (vy == 0.0f) {
        x.set(1, vx);
        c.eax = LahfCompareD(c.eax, vx, 0.0);
        straight = vx == 0.0f;
    }
    if (straight) {
        x.set(1, vz);
        x.set(2, x[0]);
        x.set(1, vz > 0.0f ? g(kMinus90) : g(k90));
        at<float>(angles, 0) = x[1];
        at<float>(angles, 4) = x[2];
        at<float>(angles, 8) = x[0];
        return;
    }
    // the yaw: atan2(y, x); xmm0 is still 0 when the two sizes add to 0
    c.eax = Bits(vx);
    c.ecx = Bits(vy);
    const float ax = float(std::fabs(double(vx)));
    const float ay = float(std::fabs(double(vy)));
    const double sum = X87(double(ay) + double(ax));
    c.eax = LahfCompareD(c.eax, double(g(kZero)), sum);
    if (double(g(kZero)) != sum) {
        const double yy = X87(double(vy) * double(vy));
        const double xx = X87(double(vx) * double(vx));
        const float len = float(CrtSqrt_qcommon_math(X87(yy + xx)));
        x.set(1, AtanFromAsin(x, ay, ax, len));
        x.set(0, 0.0f);
        if (0.0f > vx) {
            x.set(2, g(kPi) - x[1]);
            x.set(1, x[2]);
        }
        if (0.0f > vy) {
            x.set(0, x[0] - x[1]);
            x.set(1, x[0]);
        }
        x.set(0, x[1]);
    }
    x.set(0, x[0] * g(k180));
    x.set(0, x[0] / g(kPi));
    const float yaw = x[0];
    // the pitch: atan2(z, the length in the plane)
    x.set(1, vx);
    x.set(0, vy);
    x.set(2, x[0]);
    x.set(2, x[2] * x[0]);
    x.set(0, x[1]);
    x.set(0, x[0] * x[1]);
    x.set(2, x[2] + x[0]);
    const float flat = float(CrtSqrt_qcommon_math(double(x[2])));
    c.edx = Bits(vz);
    const float ah = float(std::fabs(double(flat)));
    const float az = float(std::fabs(double(vz)));
    const double sum2 = X87(double(az) + double(ah));
    c.eax = LahfCompareD(c.eax, double(g(kZero)), sum2);
    if (double(g(kZero)) == sum2) {
        x.set(0, 0.0f);
    } else {
        const double zz = X87(double(vz) * double(vz));
        const double ff = X87(double(flat) * double(flat));
        const float len = float(CrtSqrt_qcommon_math(X87(zz + ff)));
        AtanFromAsin(x, az, ah, len);
        x.set(1, 0.0f);
        if (0.0f > flat) {
            x.set(2, g(kPi) - x[0]);
            x.set(0, x[2]);
        }
        if (0.0f > vz) {
            x.set(1, x[1] - x[0]);
            x.set(0, x[1]);
        }
    }
    x.set(0, x[0] * g(kMinus180));
    x.set(0, x[0] / g(kPi));
    x.set(2, yaw);
    x.set(1, x[0]);
    x.set(0, 0.0f);
    at<float>(angles, 0) = x[1];
    at<float>(angles, 4) = x[2];
    at<float>(angles, 8) = x[0];
}


// Noise_Init: the noise tables, made once (0x95f560): the permutation (0x93e758) 0..255 and the gradients (0x93eff0)
// each a C library rand() % 512 - 256 times 0x83ebe4; the permutation shuffled from the top (each entry swapped with
// rand() % 256), then both tables' first 258 entries copied after their 256 (0x93eb58, 0x93f3f0). eax 0x408, ecx and
// edx the last words copied, xmm0's low lane the last gradient made (cvtsi2ss leaves the rest)
void Noise_Init() {
    X86Context& c = *t_ctx;
    c.eax = title_global<uint32_t>(0x0095F560);
    if (c.eax) return;
    title_global<uint32_t>(0x0095F560) = 1;
    constexpr uint32_t perm = 0x0093E758, grad = 0x0093EFF0;
    for (uint32_t i = 0; i < 0x100; i++) {
        title_global<uint32_t>(perm + i * 4) = i;
        const int32_t r = int32_t(CallScratch(0x001EFCC0, {}, {})) % 512 - 0x100;
        const float v = float(r) * g(0x0083EBE4);
        c.xmm[0].f[0] = v;
        title_global<float>(grad + i * 4) = v;
    }
    for (uint32_t i = 0xFF; i != 0; i--) {
        const uint32_t old = title_global<uint32_t>(perm + i * 4);
        const int32_t r = int32_t(CallScratch(0x001EFCC0, {}, {})) % 256;
        title_global<uint32_t>(perm + i * 4) = title_global<uint32_t>(perm + uint32_t(r) * 4);
        title_global<uint32_t>(perm + uint32_t(r) * 4) = old;
    }
    for (uint32_t k = 0; k < 0x102; k++) {
        title_global<uint32_t>(perm + 0x400 + k * 4) = title_global<uint32_t>(perm + k * 4);
        title_global<uint32_t>(grad + 0x400 + k * 4) = title_global<uint32_t>(grad + k * 4);
    }
    c.eax = 0x408;
    c.ecx = title_global<uint32_t>(grad + 0x404);
    c.edx = title_global<uint32_t>(perm + 0x404);
}
namespace {

// xmm r set to a float with its other lanes cleared
void Ss(int r, float v) {
    X86Xmm& x = t_ctx->xmm[r];
    x.f[0] = v;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// the angle of (x, y) in radians in xmm0 (vectoyaw's and vectopitch's shared body, x and y on its frame): with
// |x| + |y| (x87) equal to 0x83ed20 nothing (false, xmm0 left, ah 0x42 in eax); else the smaller of |x|, |y| over
// the length (x87 through __CIsqrt and 1 / length) taken through the game's arc sine polynomials (small below 0.5,
// else through the square root of (1 - t) / 2), from pi/2 (0x83ed0c) when |y| is the larger, then into the quadrant:
// from pi (0x83ed00) for x below 0, negated for y below 0. xmm1 to xmm4, eax, ecx and edx as the game leaves them
bool VecAtan2(float x, float y) {
    X86Context& ctx = *t_ctx;
    const float ax = float(std::fabs(double(x)));
    const float ay = float(std::fabs(double(y)));
    const double sum = X87(double(ay) + double(ax));
    x87_push(ctx, sum);
    x87_push(ctx, double(g(0x0083ED20)));
    const bool zero = g(0x0083ED20) == sum;
    x87_pop(ctx);
    x87_pop(ctx);
    if (zero) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        return false;
    }
    const double yy = X87(double(y) * double(y));
    const double xx = X87(double(x) * double(x));
    const float len = float(CrtSqrt_qcommon_math(X87(yy + xx)));
    const float inv = float(X87(double(g(0x0083EB20)) / double(len)));
    const bool flip = ay > ax;
    Ss(0, ay);
    Ss(1, ax);
    const float t = inv * (flip ? ax : ay);
    Ss(4, t);
    float angle;
    if (g(0x0083EB24) > t) {
        const float t2 = t * t;
        const float t3 = t2 * t;
        float a = t3 * g(0x0083EE9C);
        const float t5 = t3 * t2;
        float b = t5 * g(0x0083EE98);
        const float t7 = t5 * t2;
        const float c = t7 * g(0x0083EE94);
        b = b + c;
        a = a + b;
        a = a + t;
        Ss(1, b);
        Ss(2, t2);
        Ss(3, c);
        if (flip) {
            Ss(4, a);
            angle = g(0x0083ED0C) - a;
        } else {
            angle = a;
        }
    } else {
        double d = X87(double(g(0x0083EB20)) - double(t));
        d = X87(d * double(g(0x0083EB24)));
        float f = float(d);
        f = float(std::fabs(double(f)));
        const float sq = float(CrtSqrt_qcommon_math(double(f)));
        const float s2 = sq * sq;
        const float s3 = s2 * sq;
        const float k = sq * g(0x0083EBA8);
        const float a = s3 * g(0x0083EE90);
        const float s5 = s3 * s2;
        const float b = s5 * g(0x0083ED2C);
        const float s7 = s5 * s2;
        float r = s7 * g(0x0083EE8C);
        r = r - b;
        r = r - a;
        r = r - k;
        r = r + g(0x0083EE88);
        Ss(1, b);
        Ss(2, k);
        Ss(3, s2);
        Ss(4, r);
        angle = flip ? g(0x0083ED0C) - r : r;
    }
    Ss(0, angle);
    Ss(1, 0.0f);
    if (0.0f > x) {
        angle = g(0x0083ED00) - angle;
        Ss(2, angle);
    }
    if (0.0f > y) {
        angle = 0.0f - angle;
        Ss(1, angle);
    }
    Ss(0, angle);
    return true;
}
}  // namespace

// vectoyaw: a vector's yaw in degrees in [0, 360) (xmm0): 0 for no x and y, or when |x| + |y| is 0x83ed20; else its
// angle (VecAtan2) times 180 (0x83eb60) over pi, 360 (0x83ebcc) added below 0. xmm1 0
void vectoyaw(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    if (y == 0.0f && x == 0.0f) {
        ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
        ctx.xmm[0] = ctx.xmm[1];
        return;
    }
    ctx.eax = at<uint32_t>(v, 0), ctx.ecx = at<uint32_t>(v, 4);
    if (!VecAtan2(x, y)) Ss(0, 0.0f);
    float a = ctx.xmm[0].f[0] * g(0x0083EB60);
    a = a / g(0x0083ED00);
    Ss(1, 0.0f);
    if (0.0f > a) a = a + g(0x0083EBCC);
    Ss(0, a);
}

// vectoyaw_2: the same without the wrap: (-180, 180]. 0 for no x and y (xmm1 left the coordinate last tested), or
// when |x| + |y| is 0x83ed20
void vectoyaw_2(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    Ss(0, 0.0f);
    Ss(1, y);
    if (y == 0.0f) {
        Ss(1, x);
        if (x == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            return;
        }
    }
    ctx.eax = at<uint32_t>(v, 0), ctx.ecx = at<uint32_t>(v, 4);
    if (VecAtan2(x, y)) {
        float a = ctx.xmm[0].f[0] * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    } else {
        float a = 0.0f * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    }
}

// vectopitch: a vector's pitch in degrees (xmm0): straight up or down (0x83efc8 for z above 0, else 0x83eb64) with
// no x and y; else the angle of (forward, z), forward the length of x and y (__CIsqrt), times 0x83ebd0 over pi
void vectopitch(uint32_t v) {
    X86Context& ctx = *t_ctx;
    Ss(0, 0.0f);
    Ss(1, at<float>(v, 4));
    if (at<float>(v, 4) == 0.0f) {
        Ss(1, at<float>(v, 0));
        if (at<float>(v, 0) == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            Ss(1, at<float>(v, 8));
            Ss(0, at<float>(v, 8) > 0.0f ? g(0x0083EFC8) : g(0x0083EB64));
            return;
        }
    }
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    float sq = y * y;
    const float xx = x * x;
    sq = sq + xx;
    Ss(0, xx);
    Ss(1, x);
    Ss(2, sq);
    const float forward = float(CrtSqrt_qcommon_math(double(sq)));
    ctx.eax = at<uint32_t>(v, 8);
    float a = 0.0f;
    if (VecAtan2(forward, at<float>(v, 8))) a = ctx.xmm[0].f[0];
    a = a * g(0x0083EBD0);
    a = a / g(0x0083ED00);
    Ss(0, a);
}
}  // namespace

using decomp::Arg;

// Quat_FromRotationVector: the quaternion in ecx, the vector in edx
DECOMP_FUNC(002C90C0) {
    decomp::Quat_FromRotationVector(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// AnglesNormalize180: a in edi, b in esi, out on the stack
DECOMP_FUNC(0029A060) {
    decomp::AnglesNormalize180(ctx, ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Angles2Normalize180: the angles in esi
DECOMP_FUNC(002789F0) {
    decomp::Angles2Normalize180(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Vec2Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297800) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 2);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Vec3Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297840) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 3);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Plane_PitchAlongYaw: the normal in eax, the yaw on the stack; the answer in xmm0
DECOMP_FUNC(002A4440) {
    decomp::Plane_PitchAlongYaw(ctx, ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Quat_ToMat44: out in ecx, the translation in edx (or 0), the quaternion on the stack (removed by the function)
DECOMP_FUNC(002BDC80) {
    decomp::Quat_ToMat44(ctx, ctx.ecx, ctx.edx, Arg(ctx, 0));
    ctx.esp += 8;
}

// Mat44_ToQuatTranslation: the matrix in eax, the translation out in edx (or 0), the quaternion on the stack (removed
// by the function); the answer in eax
DECOMP_FUNC(002AE350) {
    ctx.eax = decomp::Mat44_ToQuatTranslation(ctx, ctx.eax, ctx.edx, ctx.esp + 4);
    ctx.esp += 8;
}

// MatrixToAngles: the angles in eax, the 4x4 matrix in ecx (its rows 16 bytes apart)
DECOMP_FUNC(002A26A0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}

// AxisToAngles: the angles in eax, the axes in ecx (three vectors of three floats)
DECOMP_FUNC(002A27F0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// vectoangles: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0850) {
    decomp::VecToAngles(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// vectoangles_2: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0210) {
    decomp::VecToAngles2(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A7DA0) {
    decomp::Noise_Init();
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx; the yaw in xmm0
DECOMP_FUNC(002A1830) {
    decomp::vectoyaw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002A1540) {
    decomp::vectoyaw_2(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
// the vector in esi; the pitch in xmm0
DECOMP_FUNC(002A0EA0) {
    decomp::vectopitch(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_misc.cpp ----
// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kComError = 0x002938F0;  // Com_Error(level, format, ...)
}  // namespace

// Com_MemcpyPrefetch: n bytes from src to dst: the source's first 4 KiB touched a cache line at a time, then the
// 32-byte blocks copied from the last one down, then the rest (16, 8, 4, 2 and 1 bytes) forward, as the game's
// copy does it (so overlapping blocks come out as the game's do). eax, ecx and edx as the copy leaves them
void Com_MemcpyPrefetch(uint32_t dst, uint32_t src, int32_t n) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = uint32_t(n);
    if (n == 0) return;
    uint32_t d = dst, s = src;
    uint32_t left = uint32_t(n);
    if (n >= 0x20) {
        for (int32_t off = int32_t((uint32_t(n) & ~31u) - 0x20); off >= 0; off -= 0x20) {
            for (uint32_t i = 0; i < 0x20; i += 8) {
                const uint32_t a = at<uint32_t>(s + uint32_t(off), i);
                const uint32_t b = at<uint32_t>(s + uint32_t(off), i + 4);
                at<uint32_t>(d + uint32_t(off), i) = a;
                at<uint32_t>(d + uint32_t(off), i + 4) = b;
                ctx.eax = a;
            }
        }
        s += uint32_t(n) & ~31u;
        d += uint32_t(n) & ~31u;
        left = uint32_t(n) & 31u;
        ctx.ecx = left;
        ctx.edx = d;
        if (!left) return;
    }
    ctx.edx = d;
    int32_t c = int32_t(left);
    if (c >= 0x10) {
        for (uint32_t i = 0; i < 0x10; i += 4) {
            ctx.eax = at<uint32_t>(s, i);
            at<uint32_t>(d, i) = ctx.eax;
        }
        c -= 0x10, s += 0x10, d += 0x10;
    }
    if (c >= 8) {
        ctx.eax = at<uint32_t>(s, 0);
        at<uint32_t>(d, 0) = ctx.eax;
        ctx.eax = at<uint32_t>(s, 4);
        c -= 8;
        at<uint32_t>(d, 4) = ctx.eax;
        s += 8, d += 8;
    }
    if (c >= 4) {
        ctx.eax = at<uint32_t>(s, 0);
        s += 4, c -= 4;
        at<uint32_t>(d, 0) = ctx.eax;
        d += 4;
    }
    if (c >= 2) {
        ctx.eax = (ctx.eax & 0xFFFF0000u) | at<uint16_t>(s, 0);
        at<uint16_t>(d, 0) = uint16_t(ctx.eax);
        if (c >= 3) {
            ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 2);
            at<uint8_t>(d, 2) = uint8_t(ctx.eax);
        }
    } else if (c >= 1) {
        ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 0);
        at<uint8_t>(d, 0) = uint8_t(ctx.eax);
    }
    ctx.ecx = uint32_t(c);
    ctx.edx = d;
}

// Loc_TranslateString: a localized string's text copied into out: with the translate cvar (0x00929b4c, its integer
// +0x20) set and a name of two characters or more, the string table's text (0x0029d5f0, the name in esi), else the
// name itself; with no text found, a warning (Com_Error 7, 0x008333d4) when the two missing-string cvars (0x0093f804,
// 0x00927b2c) are set and mode is not 1, and the name marked (va 0x00835264) or as it is (va "%s"); mode 1 then
// answers 0 without copying. 1 when copied. ecx and edx as the game leaves them
uint32_t Loc_TranslateString(uint32_t name, uint32_t mode, uint32_t out, uint32_t what) {
    X86Context& ctx = *t_ctx;
    uint32_t text = name;
    const uint32_t cvar = title_global<uint32_t>(0x00929B4C);
    if (cvar) {
        ctx.ecx = at<uint32_t>(cvar, 0x20);
        if (ctx.ecx && at<uint8_t>(name, 0) && at<uint8_t>(name, 1))
            text = CallScratch(0x0029D5F0, {{&X86Context::eax, (cvar & ~0xFFu) | at<uint8_t>(name, 1)},
                                            {&X86Context::esi, name}, {&X86Context::edi, mode}},
                               {});
    }
    if (!text) {
        const uint32_t missing = title_global<uint32_t>(0x0093F804);
        uint32_t format = 0x0082DDD4;  // "%s"
        if (missing && (ctx.ecx = at<uint32_t>(missing, 0x20)) != 0) {
            const uint32_t warn = title_global<uint32_t>(0x00927B2C);
            if (warn && (ctx.ecx = at<uint32_t>(warn, 0x20)) != 0 && mode != 1)
                CallScratch(kComError, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {7, 0x008333D4, what, name});
            format = 0x00835264;
        }
        text = CallScratch(0x002A93D0, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {format, name});
        if (mode == 1) return 0;
    }
    ctx.edx = out - text;
    uint8_t c;
    do {
        c = at<uint8_t>(text, 0);
        at<uint8_t>(text + ctx.edx, 0) = c;
        text++;
    } while (c);
    ctx.ecx &= ~0xFFu;
    return 1;
}

// Save_CheckVersion: whether a save's header (edi) is this game's: its first 0x19 characters against the magic
// (0x0082ab00 when 0x0095e7f8 is set, else 0x0082aaf8; the C library's strncmp, called with the game's registers),
// then its version (+0x3c0) against the game's (0x000d0c80); al 1 when both match. eax, ecx and edx as the game's
// compares leave them
uint32_t Save_CheckVersion(uint32_t header) {
    X86Context& ctx = *t_ctx;
    const uint32_t magic = title_global<uint8_t>(0x0095E7F8) ? 0x0082AB00 : 0x0082AAF8;
    const RegArg regs[] = {{&X86Context::edi, header}};
    if (CallScratch(0x001EEAF0, {regs[0]}, {header, magic, 0x19})) return ctx.eax & ~0xFFu;
    const uint32_t version = CallScratch(0x000D0C80, {regs[0]}, {});
    uint32_t p = header + 0x3C0, q = version;
    uint32_t result = 0;
    for (;;) {
        uint8_t a = at<uint8_t>(p, 0), b = at<uint8_t>(q, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        ctx.ecx = p;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        if (!a) break;
        a = at<uint8_t>(p, 1), b = at<uint8_t>(q, 1);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        p += 2, q += 2;
        ctx.ecx = p;
        if (!a) break;
    }
    return result ? (result & ~0xFFu) : 1u;
}

// FloatSwap: the float on the stack with its bytes reversed, loaded on the x87 stack; the game writes the reversed
// bytes over the argument and leaves the float's bits in eax and ecx and the float in xmm0
float FloatSwap(uint32_t arg_addr) {
    X86Context& ctx = *t_ctx;
    const uint32_t v = at<uint32_t>(arg_addr, 0);
    const uint32_t swapped = __builtin_bswap32(v);
    at<uint32_t>(arg_addr, 0) = swapped;
    ctx.eax = v, ctx.ecx = v;
    ctx.xmm[0].u[0] = v, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return std::bit_cast<float>(swapped);
}
}  // namespace

// the header in edi; the answer in al
DECOMP_FUNC(0030C240) {
    ctx.eax = decomp::Save_CheckVersion(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// dst, src and the count on the stack
DECOMP_FUNC(00293AB0) {
    decomp::Com_MemcpyPrefetch(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), int32_t(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// FloatNoSwap: the float on the stack, as it is, loaded on the x87 stack
DECOMP_FUNC(002A96B0) {
    x87_push(ctx, double(decomp::ArgF(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the float on the stack; the answer on the x87 stack
DECOMP_FUNC(002A96C0) {
    x87_push(ctx, double(decomp::FloatSwap(ctx.esp + 4)));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the mode in edi; out and the warning's subject on the stack; the answer in eax
DECOMP_FUNC(002CA7E0) {
    ctx.eax = decomp::Loc_TranslateString(ctx.eax, ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_small.cpp ----
// The common engine's small pieces: a file path's check before its folders are made, named cvars' values written
// out as text, the script's dynamic arrays of 12, 24 and 52-byte slots (filled allocations and pushes), and a value put
// in the global name map.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
constexpr uint32_t kUndefWord = 0x00922EC0;
constexpr uint32_t kUndefWord2 = 0x00922EB4;
constexpr uint32_t kUndefFloat = 0x00922EAC;
constexpr uint32_t kUndefFloat2 = 0x00922EB8;

void LoadFloat(uint32_t va) {
    X86Context& c = *t_ctx;
    c.xmm[0].u[0] = title_global<uint32_t>(va);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
}

// DynArray_Alloc12_FillUndefined: count 12-byte slots, each {undefined, undefined, 0}
uint32_t Alloc12Fill(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 12;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    for (c.ecx = p; c.ecx != c.edx; c.ecx += 12) {
        if (c.ecx) {
            at<uint32_t>(c.ecx, 0) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(c.ecx, 4) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(c.ecx, 8) = 0;
        }
    }
    return p;
}

// DynArray_Alloc24_FillUndefined_2: count 24-byte slots, each three undefined words, two undefined floats and an
// undefined word
uint32_t Alloc24Fill2(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 24;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 8;; c.ecx += 0x18) {
        const uint32_t slot = c.ecx - 8;
        if (slot == c.edx) break;
        if (slot) {
            at<uint32_t>(slot, 0) = title_global<uint32_t>(kUndefWord2);
            at<uint32_t>(slot, 4) = title_global<uint32_t>(kUndefWord2);
            at<uint32_t>(slot, 8) = title_global<uint32_t>(kUndefWord2);
            LoadFloat(kUndefFloat);
            at<uint32_t>(slot, 0xC) = c.xmm[0].u[0];
            at<uint32_t>(slot, 0x10) = c.xmm[0].u[0];
            at<uint32_t>(slot, 0x14) = title_global<uint32_t>(kUndefWord);
        }
    }
    return p;
}

// DynArray_Alloc52_FillUndefined: count 52-byte slots, each an undefined word, two zeros, an undefined word, three
// undefined floats and six of the second undefined float
uint32_t Alloc52Fill(uint32_t count, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 0x34;
    uint32_t p;
    {
        GameEsp game(entry - 4);
        p = CallScratch(kScrAlloc, {}, {size, 4});
    }
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 0x24;; c.ecx += 0x34) {
        const uint32_t slot = c.ecx - 0x24;
        if (slot == c.edx) break;
        if (slot) {
            at<uint32_t>(slot, 0) = title_global<uint32_t>(kUndefWord);
            at<uint32_t>(slot, 4) = 0;
            at<uint32_t>(slot, 8) = 0;
            at<uint32_t>(slot, 0xC) = title_global<uint32_t>(kUndefWord2);
            LoadFloat(kUndefFloat);
            for (uint32_t o = 0x10; o < 0x1C; o += 4) at<uint32_t>(slot, o) = c.xmm[0].u[0];
            LoadFloat(kUndefFloat2);
            for (uint32_t o = 0x1C; o < 0x34; o += 4) at<uint32_t>(slot, o) = c.xmm[0].u[0];
        }
    }
    return p;
}

// DynArray_PushBack12_2, DynArray_PushBack24, DynArray_PushBack24_2: a slot of n words copied in at the end (eax, ecx
// as the game leaves them: the slot's last word, the new capacity when it grew or else the array)
void PushBackWords(uint32_t array, uint32_t value, uint32_t n, uint32_t alloc, uint32_t entry) {
    X86Context& c = *t_ctx;
    uint32_t local = array;
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t cap = count + 4;
        local = cap;
        uint32_t fresh;
        {
            GameEsp game(entry - 0x10);
            fresh = CallScratch(alloc, {{&X86Context::eax, count + 1}, {&X86Context::ecx, array}, {&X86Context::ebx, cap},
                                        {&X86Context::esi, array}}, {cap, count + 1});
        }
        c.ecx = 0;
        c.eax = at<uint32_t>(array, 8);
        if (c.eax) {
            c.eax = 0;
            for (; c.ecx < at<uint32_t>(array, 8); c.ecx++, c.eax += n * 4) {
                for (uint32_t w = 0; w < n; w++) at<uint32_t>(fresh + c.eax, w * 4) = at<uint32_t>(at<uint32_t>(array, 0) + c.eax, w * 4);
                c.edx = at<uint32_t>(array, 8);
            }
        }
        const uint32_t old = at<uint32_t>(array, 0);
        if (old) {
            GameEsp game(entry - 0x10);
            CallScratch(kScrFree, {{&X86Context::eax, old}, {&X86Context::ebx, cap}, {&X86Context::esi, array},
                                   {&X86Context::edi, fresh}}, {old});
        }
        at<uint32_t>(array, 0) = fresh;
        at<uint32_t>(array, 4) = cap;
    }
    c.edx = at<uint32_t>(array, 0) + at<uint32_t>(array, 8) * n * 4;
    for (uint32_t w = 0; w + 1 < n; w++) at<uint32_t>(c.edx, w * 4) = at<uint32_t>(value, w * 4);
    c.eax = at<uint32_t>(value, (n - 1) * 4);
    at<uint32_t>(c.edx, (n - 1) * 4) = c.eax;
    at<uint32_t>(array, 8) += 1;
    c.ecx = local;
}

// DynArray_Push52: a 52-byte slot copied in at the end; eax the new count, ecx as PushBackWords
void Push52(uint32_t array, uint32_t value, uint32_t entry) {
    X86Context& c = *t_ctx;
    uint32_t local = array;
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t cap = count + 4;
        local = cap;
        uint32_t fresh;
        {
            GameEsp game(entry - 0x14);
            fresh = CallScratch(0x001E5920, {{&X86Context::eax, count + 1}, {&X86Context::ecx, array}, {&X86Context::ebx, array},
                                             {&X86Context::esi, cap}}, {cap, count + 1});
        }
        c.edx = 0;
        if (at<uint32_t>(array, 8)) {
            for (uint32_t off = 0; c.edx < at<uint32_t>(array, 8); c.edx++, off += 0x34)
                for (uint32_t w = 0; w < 0x34; w += 4) at<uint32_t>(fresh + off, w) = at<uint32_t>(at<uint32_t>(array, 0) + off, w);
            c.ecx = at<uint32_t>(array, 8);
            c.eax = c.edx * 0x34;
        } else {
            c.eax = 0;
        }
        const uint32_t old = at<uint32_t>(array, 0);
        if (old) {
            GameEsp game(entry - 0x14);
            CallScratch(kScrFree, {{&X86Context::eax, old}, {&X86Context::ebx, array}, {&X86Context::esi, cap},
                                   {&X86Context::ebp, fresh}}, {old});
        }
        at<uint32_t>(array, 0) = fresh;
        at<uint32_t>(array, 4) = cap;
    }
    const uint32_t slot = at<uint32_t>(array, 8) * 0x34 + at<uint32_t>(array, 0);
    for (uint32_t w = 0; w < 0x34; w += 4) at<uint32_t>(slot, w) = at<uint32_t>(value, w);
    c.eax = at<uint32_t>(array, 8) + 1;
    at<uint32_t>(array, 8) = c.eax;
    c.ecx = local;
}


// NameMap_Insert: a value put in the global name map (0x95fe00, std::map of 32-character names) under a name: the
// name cut to 31 characters into a fixed string on the frame, copied into the pair (value, name) beside it (its
// length written over the caller's value argument, as the game does), and the pair inserted (0x148b0)
uint32_t NameMap_Insert(uint32_t value, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t len = entry - 0x4C, buf = entry - 0x44, pair = entry - 0x24, key = entry - 0x20;
    {
        GameEsp game(entry - 0x50);
        CallScratch(0x000442E0, {{&X86Context::eax, name}, {&X86Context::ecx, len}, {&X86Context::edx, buf}},
                    {buf, len, 0x1F, name});
    }
    const uint8_t n = at<uint8_t>(len, 0);
    at<uint8_t>(buf, 0x1F) = n;
    at<uint32_t>(pair, 0) = value;
    {
        GameEsp game(entry - 0x60);
        CallScratch(0x00044370, {{&X86Context::eax, buf}, {&X86Context::ecx, entry + 4}, {&X86Context::edx, key}},
                    {key, entry + 4, 0x1F, buf, n});
    }
    const uint8_t n2 = at<uint8_t>(entry + 4, 0);
    ctx.eax = (ctx.eax & ~0xFFu) | n2;
    at<uint8_t>(key, 0x1F) = n2;
    GameEsp game(entry - 0x50);
    return CallScratch(0x000148B0, {{&X86Context::ecx, pair}, {&X86Context::edx, len}, {&X86Context::esi, 0x0095FE00}},
                       {len, pair});
}
}  // namespace
// the filled allocations: the count and an unused word on the stack (stdcall)
DECOMP_FUNC(001E4520) {
    ctx.eax = decomp::Alloc12Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E4570) {
    ctx.eax = decomp::Alloc24Fill2(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E5920) {
    ctx.eax = decomp::Alloc52Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

// the pushes: the array in ecx, the slot's value on the stack (the function pops it)
DECOMP_FUNC(001E47E0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 3, 0x001E4520, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(0017BE80) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x0017AB70, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E48F0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x001E4570, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E5E30) {
    decomp::Push52(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}
// the value and the name on the stack; the answer in eax
DECOMP_FUNC(00300B30) {
    ctx.eax = decomp::NameMap_Insert(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_fields.cpp ----
// The script object's named fields (key tables keyed by a name's hash): the small functions the game has one copy of
// for each field, which give a field its "undefined" value when it is missing (an int, a float, a byte, 0, a
// string), and which tell whether a field is set (an int or a float other than the undefined value, a non-empty
// string, a word other than 0). The copies of one kind differ only in the name hash, the undefined value they use and
// their own return addresses, so one function per kind takes those, and the DECOMP_FUNC lines at the bottom are the
// table of copies.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: registers, pushes and the game's return addresses (each copy's start plus the
// same offsets) as in its code. The callees: GScr_GetEntScriptObject (0x11db20, cdecl: the entity's key table or 0),
// ScriptKeyTable_Find (0x11db70, thiscall (key): the value's address or 0), the key table's set (0x11ea10, thiscall
// (key, value)), the entity test through the pointer at 0x922214 (cdecl (ent)), and for strings the key table's
// string get (0x52bd10, thiscall (out, key): out), the string field's default (0x458da0 or another, thiscall (key))
// and ScriptString_Release (0x11d640, thiscall).
namespace decomp {
namespace {
using namespace regs;

constexpr uint32_t kEmptyKeyTable = 0x00922E94;  // the key table of an entity that has none
constexpr uint32_t kGetScriptObject = 0x0011DB20;
constexpr uint32_t kKeyTableFind = 0x0011DB70;
constexpr uint32_t kKeyTableSet = 0x0011EA10;
constexpr uint32_t kKeyTableGetString = 0x0052BD10;
constexpr uint32_t kScriptStringRelease = 0x0011D640;
constexpr uint32_t kEntityTestPtr = 0x00922214;
constexpr uint32_t kUndefinedFloat_scr_fields = 0x00922EAC;

// ---- giving a missing field its undefined value (ent) ----

// the entity's key table into esi (0x11db20 on the argument at [esp+arg]), the empty table when it has none
void TableIntoEsi(X86Context& c, uint32_t arg, uint32_t ret) {
    c.eax = R32(c.esp + arg);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, ret);
    c.esi = c.eax;
    c.esp += 4;
    if (c.esi == 0) c.esi = kEmptyKeyTable;
}

// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        c.eax = R32(def);
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x3B);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero(X86Context& c, uint32_t start, uint32_t hash) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x36);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        LoadSS(c, 0, R32(kUndefinedFloat_scr_fields));
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.ecx = R32(c.esp + 4);
        Push(c, c.ecx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x49);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        SetLow8(c.ecx, R8(kUndefinedByte));
        W8(c.esp + 4, uint8_t(c.ecx));
        c.edx = R32(c.esp + 4);
        Push(c, c.edx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x45);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString(X86Context& c, uint32_t start, uint32_t hash, uint32_t setter) {
    c.eax = R32(c.esp + 4);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, start + 0x0A);
    c.esp += 4;
    if (c.eax == 0) c.eax = kEmptyKeyTable;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, setter, start + 0x22);
    Ret(c);
}

// ---- whether a field is set (out, ent): out gets the answer, eax out ----

// the start of each test: the entity test (through 0x922214) and the key table, with esi saved (and ecx too when
// keep_ecx: a stack slot); false when either fails (out set to false and the function returned)
bool TestTable(X86Context& c, bool keep_ecx, uint32_t start) {
    const uint32_t d = keep_ecx ? 1 : 0;
    if (keep_ecx) Push(c, c.ecx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xC + d * 4);
    Push(c, c.esi);
    CallAt(c, R32(kEntityTestPtr), start + 0x0C + d);
    c.esp += 4;
    if (c.eax != 0) {
        Push(c, c.esi);
        CallAt(c, kGetScriptObject, start + 0x19 + d);
        c.esp += 4;
        if (c.eax != 0) return true;
    }
    c.eax = R32(c.esp + 8 + d * 4);
    W8(c.eax, 0);
    c.esi = Pop(c);
    if (keep_ecx) c.ecx = Pop(c);
    Ret(c);
    return false;
}

// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    if (!TestTable(c, false, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x35);
    c.ecx = R32(def);
    c.eax = c.eax != 0 ? R32(c.eax) : c.ecx;
    const bool set = c.eax != c.ecx;
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, set ? 1 : 0);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, false, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x35);
    c.eax = c.eax != 0 ? R32(c.eax) : 0;
    const bool set = c.eax != 0;
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, set ? 1 : 0);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x37);
    LoadSS(c, 0, R32(kUndefinedFloat_scr_fields));
    if (c.eax != 0) {
        c.eax = R32(c.eax);
    } else {
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 4);
    }
    W32(c.esp + 4, c.eax);
    LoadSS(c, 1, R32(c.esp + 4));
    const float v = c.xmm[1].f[0], u = c.xmm[0].f[0];
    const bool equal = v == u;  // ordered and equal: ZF set, PF clear (a NaN sets both: not equal here)
    c.eax = equal ? 0 : 1;
    c.eax = R32(c.esp + 0xC);
    SetLow8(c.ecx, equal ? 0 : 1);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.esp + 8;
    Push(c, c.ecx);
    c.ecx = c.eax;
    CallAt(c, kKeyTableGetString, start + 0x3C);
    c.ecx = R32(c.eax);
    c.esi = R32(c.esp + 0xC);
    SetLow8(c.edx, c.ecx != 0 ? 1 : 0);
    c.ecx = c.esp + 4;
    W8(c.esi, uint8_t(c.edx));
    CallAt(c, kScriptStringRelease, start + 0x52);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}
constexpr uint32_t kUndefinedInt2 = 0x00922EB4;
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0018E320) { ScrField_InitInt(ctx, 0x0018E320, 0x8BBF13FE, kUndefinedInt); }
DECOMP_FUNC(0018E360) { ScrField_IsIntSet(ctx, 0x0018E360, 0x8BBF13FE, kUndefinedInt); }
DECOMP_FUNC(0018E400) { ScrField_IsIntSet(ctx, 0x0018E400, 0x2EBDBC24, kUndefinedInt); }
DECOMP_FUNC(0018E820) { ScrField_InitInt(ctx, 0x0018E820, 0x8EF2AD7C, kUndefinedInt); }
DECOMP_FUNC(0018EC80) { ScrField_InitString(ctx, 0x0018EC80, 0x1FBF2135, 0x00458DA0); }
DECOMP_FUNC(0018ECB0) { ScrField_IsStringSet(ctx, 0x0018ECB0, 0x1FBF2135); }
DECOMP_FUNC(0018ED50) { ScrField_IsIntSet(ctx, 0x0018ED50, 0xC07C63AA, kUndefinedInt); }
DECOMP_FUNC(0018EDF0) { ScrField_IsIntSet(ctx, 0x0018EDF0, 0x95EC6A8D, kUndefinedInt); }
DECOMP_FUNC(0018F410) { ScrField_InitInt(ctx, 0x0018F410, 0xF3B8DCE5, kUndefinedInt); }
DECOMP_FUNC(0018F450) { ScrField_IsIntSet(ctx, 0x0018F450, 0xF3B8DCE5, kUndefinedInt); }
DECOMP_FUNC(0018F890) { ScrField_InitInt(ctx, 0x0018F890, 0xCE29C482, kUndefinedInt); }
DECOMP_FUNC(0018F8D0) { ScrField_IsIntSet(ctx, 0x0018F8D0, 0xCE29C482, kUndefinedInt); }
DECOMP_FUNC(0018F970) { ScrField_IsIntSet(ctx, 0x0018F970, 0xD66DCF8C, kUndefinedInt); }
DECOMP_FUNC(0018FA70) { ScrField_InitInt(ctx, 0x0018FA70, 0x03375C37, kUndefinedInt); }
DECOMP_FUNC(0018FAB0) { ScrField_IsIntSet(ctx, 0x0018FAB0, 0x03375C37, kUndefinedInt); }
DECOMP_FUNC(0018FB60) { ScrField_IsFloatSet(ctx, 0x0018FB60, 0x6C663F49); }
DECOMP_FUNC(0018FCD0) { ScrField_IsIntSet(ctx, 0x0018FCD0, 0x026E8E55, kUndefinedInt); }
DECOMP_FUNC(0018FE00) { ScrField_IsIntSet(ctx, 0x0018FE00, 0x8BBE4822, kUndefinedInt); }
DECOMP_FUNC(0018FE60) { ScrField_InitFloat(ctx, 0x0018FE60, 0xAFF9C3B8); }
DECOMP_FUNC(0018FEB0) { ScrField_IsFloatSet(ctx, 0x0018FEB0, 0xAFF9C3B8); }
DECOMP_FUNC(0018FF80) { ScrField_IsIntSet(ctx, 0x0018FF80, 0x0BFD0E20, kUndefinedInt); }
DECOMP_FUNC(00190070) { ScrField_InitInt(ctx, 0x00190070, 0x764918AE, kUndefinedInt2); }
DECOMP_FUNC(00190270) { ScrField_InitInt(ctx, 0x00190270, 0x175567A8, kUndefinedInt2); }
DECOMP_FUNC(00190450) { ScrField_InitInt(ctx, 0x00190450, 0x2266F963, kUndefinedInt); }
DECOMP_FUNC(00190490) { ScrField_IsIntSet(ctx, 0x00190490, 0x2266F963, kUndefinedInt); }
DECOMP_FUNC(00190540) { ScrField_IsFloatSet(ctx, 0x00190540, 0x6C663E5F); }
DECOMP_FUNC(00190610) { ScrField_IsIntSet(ctx, 0x00190610, 0x0FEDDBEA, kUndefinedInt); }
DECOMP_FUNC(001909A0) { ScrField_IsIntSet(ctx, 0x001909A0, 0xB7F3F874, kUndefinedInt2); }
DECOMP_FUNC(00190A40) { ScrField_IsIntSet(ctx, 0x00190A40, 0x460BF109, kUndefinedInt); }
DECOMP_FUNC(00190AD0) { ScrField_IsStringSet(ctx, 0x00190AD0, 0x0C4D3FA0); }
DECOMP_FUNC(00190DD0) { ScrField_InitInt(ctx, 0x00190DD0, 0x0CCEE5C1, kUndefinedInt2); }
DECOMP_FUNC(00191230) { ScrField_IsIntSet(ctx, 0x00191230, 0x05A82FED, kUndefinedInt); }
DECOMP_FUNC(001917A0) { ScrField_IsStringSet(ctx, 0x001917A0, 0xE5D3774F); }
DECOMP_FUNC(00191920) { ScrField_InitFloat(ctx, 0x00191920, 0x01757A0E); }
DECOMP_FUNC(00191A30) { ScrField_IsStringSet(ctx, 0x00191A30, 0x9C1519AC); }
DECOMP_FUNC(00191B70) { ScrField_IsIntSet(ctx, 0x00191B70, 0xBF9DC6E4, kUndefinedInt); }
DECOMP_FUNC(00191C10) { ScrField_IsIntSet(ctx, 0x00191C10, 0xDD7E1820, kUndefinedInt); }
DECOMP_FUNC(00191D10) { ScrField_InitInt(ctx, 0x00191D10, 0xBFC60F36, kUndefinedInt2); }
DECOMP_FUNC(00191E80) { ScrField_IsStringSet(ctx, 0x00191E80, 0x210B183C); }
DECOMP_FUNC(00191F20) { ScrField_IsIntSet(ctx, 0x00191F20, 0x7FA1FC35, kUndefinedInt); }
DECOMP_FUNC(001920E0) { ScrField_IsIntSet(ctx, 0x001920E0, 0x77123D19, kUndefinedInt); }
DECOMP_FUNC(001923A0) { ScrField_InitFloat(ctx, 0x001923A0, 0xB3845CC4); }
DECOMP_FUNC(001925B0) { ScrField_InitString(ctx, 0x001925B0, 0xEC0B8919, 0x00458DA0); }
DECOMP_FUNC(001925E0) { ScrField_IsStringSet(ctx, 0x001925E0, 0xEC0B8919); }
DECOMP_FUNC(001927C0) { ScrField_IsFloatSet(ctx, 0x001927C0, 0x14264808); }
DECOMP_FUNC(00192B50) { ScrField_IsStringSet(ctx, 0x00192B50, 0x83048760); }
DECOMP_FUNC(00192BF0) { ScrField_IsIntSet(ctx, 0x00192BF0, 0x4B1FAFE5, kUndefinedInt); }
DECOMP_FUNC(00192C90) { ScrField_IsIntSet(ctx, 0x00192C90, 0xBE5F9A9F, kUndefinedInt); }
DECOMP_FUNC(00192DC0) { ScrField_IsStringSet(ctx, 0x00192DC0, 0x9E8B61C4); }
DECOMP_FUNC(001930F0) { ScrField_IsFloatSet(ctx, 0x001930F0, 0x2D4A70B5); }
DECOMP_FUNC(00193360) { ScrField_IsFloatSet(ctx, 0x00193360, 0xC8B639CE); }
DECOMP_FUNC(001935D0) { ScrField_InitByte(ctx, 0x001935D0, 0xC0BB2676); }
DECOMP_FUNC(001937B0) { ScrField_InitInt(ctx, 0x001937B0, 0xFD6181BD, kUndefinedInt); }
DECOMP_FUNC(00193AD0) { ScrField_IsStringSet(ctx, 0x00193AD0, 0x81EA0DD3); }
DECOMP_FUNC(00193B70) { ScrField_IsIntSet(ctx, 0x00193B70, 0xB61A7388, kUndefinedInt); }
DECOMP_FUNC(00193E30) { ScrField_InitInt(ctx, 0x00193E30, 0x4A3B5A6C, kUndefinedInt); }
DECOMP_FUNC(00193E70) { ScrField_IsIntSet(ctx, 0x00193E70, 0x4A3B5A6C, kUndefinedInt); }
DECOMP_FUNC(00194180) { ScrField_IsIntSet(ctx, 0x00194180, 0x60A41C54, kUndefinedInt); }
DECOMP_FUNC(00194220) { ScrField_IsIntSet(ctx, 0x00194220, 0xE5F891D2, kUndefinedInt); }
DECOMP_FUNC(00194280) { ScrField_InitInt(ctx, 0x00194280, 0x810BB259, kUndefinedInt); }
DECOMP_FUNC(001942C0) { ScrField_IsIntSet(ctx, 0x001942C0, 0x810BB259, kUndefinedInt); }
DECOMP_FUNC(00194490) { ScrField_IsStringSet(ctx, 0x00194490, 0xBF1ECAAA); }
DECOMP_FUNC(00194530) { ScrField_IsIntSet(ctx, 0x00194530, 0x629AFC27, kUndefinedInt); }
DECOMP_FUNC(00194680) { ScrField_IsFloatSet(ctx, 0x00194680, 0xC8B638D8); }
DECOMP_FUNC(00194750) { ScrField_IsIntSet(ctx, 0x00194750, 0x227464A0, kUndefinedInt); }
DECOMP_FUNC(001947B0) { ScrField_InitInt(ctx, 0x001947B0, 0xAA35A0B5, kUndefinedInt); }
DECOMP_FUNC(00194930) { ScrField_IsIntSet(ctx, 0x00194930, 0x0E22C955, kUndefinedInt); }
DECOMP_FUNC(00194C50) { ScrField_IsIntSet(ctx, 0x00194C50, 0x95B9EDC3, kUndefinedInt); }
DECOMP_FUNC(00194E20) { ScrField_IsIntSet(ctx, 0x00194E20, 0x77123C0F, kUndefinedInt); }
DECOMP_FUNC(00194ED0) { ScrField_IsFloatSet(ctx, 0x00194ED0, 0x6A80EC39); }
DECOMP_FUNC(00195040) { ScrField_IsIntSet(ctx, 0x00195040, 0xD4133AF2, kUndefinedInt); }
DECOMP_FUNC(001950A0) { ScrField_InitByte(ctx, 0x001950A0, 0xBE944753); }
DECOMP_FUNC(001951F0) { ScrField_InitInt(ctx, 0x001951F0, 0x2861269A, kUndefinedInt); }
DECOMP_FUNC(00195230) { ScrField_IsIntSet(ctx, 0x00195230, 0x2861269A, kUndefinedInt); }
DECOMP_FUNC(001955D0) { ScrField_IsIntSet(ctx, 0x001955D0, 0xEE885A52, kUndefinedInt); }
DECOMP_FUNC(00195780) { ScrField_IsStringSet(ctx, 0x00195780, 0x9F19950C); }
DECOMP_FUNC(001958B0) { ScrField_IsStringSet(ctx, 0x001958B0, 0xEC05B8E0); }
DECOMP_FUNC(001959E0) { ScrField_IsIntSet(ctx, 0x001959E0, 0x8CB5047A, kUndefinedInt2); }
DECOMP_FUNC(00195A80) { ScrField_IsIntSet(ctx, 0x00195A80, 0x0F865995, kUndefinedInt); }
DECOMP_FUNC(00196060) { ScrField_InitInt(ctx, 0x00196060, 0x1DE0C645, kUndefinedInt2); }
DECOMP_FUNC(00196360) { ScrField_IsIntSet(ctx, 0x00196360, 0x7B1E85BA, kUndefinedInt); }
DECOMP_FUNC(001963F0) { ScrField_IsStringSet(ctx, 0x001963F0, 0xA1763CC1); }
DECOMP_FUNC(00196740) { ScrField_InitInt(ctx, 0x00196740, 0x16246D58, kUndefinedInt); }
DECOMP_FUNC(00196780) { ScrField_IsIntSet(ctx, 0x00196780, 0x16246D58, kUndefinedInt); }
DECOMP_FUNC(00196830) { ScrField_IsFloatSet(ctx, 0x00196830, 0x66DB43F0); }
DECOMP_FUNC(00196C70) { ScrField_InitFloat(ctx, 0x00196C70, 0x6937C3B9); }
DECOMP_FUNC(00196CC0) { ScrField_IsFloatSet(ctx, 0x00196CC0, 0x6937C3B9); }
DECOMP_FUNC(00196E70) { ScrField_IsIntSet(ctx, 0x00196E70, 0x599FDCF6, kUndefinedInt); }
DECOMP_FUNC(00196F80) { ScrField_InitInt(ctx, 0x00196F80, 0xBB50E708, kUndefinedInt2); }
DECOMP_FUNC(00197470) { ScrField_InitByte(ctx, 0x00197470, 0x80BDB846); }
DECOMP_FUNC(00197550) { ScrField_IsStringSet(ctx, 0x00197550, 0xEC02FC10); }
DECOMP_FUNC(001975F0) { ScrField_IsIntSet(ctx, 0x001975F0, 0x4C5A47B9, kUndefinedInt); }
DECOMP_FUNC(00197930) { ScrField_IsIntSet(ctx, 0x00197930, 0xEC5D0F65, kUndefinedInt); }
DECOMP_FUNC(001979D0) { ScrField_IsIntSet(ctx, 0x001979D0, 0xAD8F34A0, kUndefinedInt); }
DECOMP_FUNC(00197D00) { ScrField_IsFloatSet(ctx, 0x00197D00, 0x3DBA7DEA); }
DECOMP_FUNC(00197EF0) { ScrField_IsStringSet(ctx, 0x00197EF0, 0x7A6BF1DD); }
DECOMP_FUNC(00197F50) { ScrField_InitInt(ctx, 0x00197F50, 0x32292CF8, kUndefinedInt); }
DECOMP_FUNC(00198570) { ScrField_IsIntSet(ctx, 0x00198570, 0xEC070BE6, kUndefinedInt); }
DECOMP_FUNC(001A3E30) { ScrField_InitZero(ctx, 0x001A3E30, 0x66A44409); }
DECOMP_FUNC(001A3F10) { ScrField_IsTrue(ctx, 0x001A3F10, 0xAEB1527D); }
DECOMP_FUNC(001A3FB0) { ScrField_IsTrue(ctx, 0x001A3FB0, 0x66973BEE); }
DECOMP_FUNC(001A4050) { ScrField_IsTrue(ctx, 0x001A4050, 0x93348A05); }
DECOMP_FUNC(001A40F0) { ScrField_IsTrue(ctx, 0x001A40F0, 0xB1812439); }
DECOMP_FUNC(001A4190) { ScrField_IsTrue(ctx, 0x001A4190, 0x3D130364); }
DECOMP_FUNC(001A42C0) { ScrField_InitZero(ctx, 0x001A42C0, 0x682EA6E9); }
DECOMP_FUNC(001A43A0) { ScrField_IsTrue(ctx, 0x001A43A0, 0x9A7145F5); }
DECOMP_FUNC(001A44E0) { ScrField_IsTrue(ctx, 0x001A44E0, 0x9DC74345); }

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
}  // namespace
uint32_t Zone_FindUnloadedChild(X86Context& c, uint32_t zone, uint32_t pak);

// Zone_UpdatePriority: the zone's priority, kept per frame (+0x40 the frame, +0x3c the value): the distance (+0x34,
// or +0x30 when that is the largest float); the largest float when +0x34 is -1, or +0x30 is -1 and +0x34 the
// largest; 0 for a zone in a state the game's jump table sends to the slot test (0x28c904, 0x28c8fc) when it has a
// pak slot. eax (ah the last compare's flags), edx and xmm0..xmm3 as the game leaves them
void Zone_UpdatePriority(X86Context& c, uint32_t zone) {
    X86Xmm& x0 = c.xmm[0];
    const uint32_t frame = title_global<uint32_t>(kFrame);
    c.edx = frame;
    if (at<uint32_t>(zone, 0x40) == frame) {
        LoadSs(x0, at<uint32_t>(zone, 0x3C));
        return;
    }
    LoadSs(x0, at<uint32_t>(zone, 0x34));
    LoadSs(c.xmm[2], title_global<uint32_t>(kFltMax));
    if (x0.f[0] == c.xmm[2].f[0]) LoadSs(x0, at<uint32_t>(zone, 0x30));
    LoadSs(c.xmm[3], at<uint32_t>(zone, 0x34));
    LoadSs(c.xmm[1], title_global<uint32_t>(kNoDistance));
    // lahf after each ucomiss: ah 0x42 when the compare that returns the largest float found them equal
    const uint32_t equal_ah = (c.eax & 0xFFFF00FFu) | 0x4200u;
    if (c.xmm[3].f[0] == c.xmm[1].f[0]) {
        x0 = c.xmm[2];
        c.eax = equal_ah;
        return;
    }
    LoadSs(c.xmm[3], at<uint32_t>(zone, 0x30));
    if (c.xmm[3].f[0] == c.xmm[1].f[0]) {
        LoadSs(c.xmm[1], at<uint32_t>(zone, 0x34));
        if (c.xmm[1].f[0] == c.xmm[2].f[0]) {
            x0 = c.xmm[2];
            c.eax = equal_ah;
            return;
        }
    }
    c.eax = at<uint32_t>(zone, 0);
    if (c.eax <= 7) {
        c.eax = title_global<uint8_t>(0x0028C904 + c.eax);
        if (title_global<uint32_t>(0x0028C8FC + c.eax * 4) == 0x0028C8E5 && at<uint32_t>(zone, 0x28) != 0xFFFFFFFFu)
            for (int i = 0; i < 4; i++) x0.u[i] = 0;
    }
    at<uint32_t>(zone, 0x40) = frame;
    at<uint32_t>(zone, 0x3C) = x0.u[0];
}

// Pak_CountActiveSlots: the stream memory slots in use (StreamMem_CountUsed 0x0028d480 of the slot mask at +0x54,
// over the stream memory 0x0095f62c) summed over the pak's zone records (list at +0x368, its head node +0x36c) whose
// priority (Zone_UpdatePriority 0x0028c870 of the record's memory context +0x78, found by its id +0x74 with
// MemContext_FindById over 0x0095f638 the first time) is not 0x0083eafc; the walk stops at a record with no next.
// The calls go at the game's esp
uint32_t Pak_CountActiveSlots(X86Context& ctx, uint32_t pak, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.ebp;
    at<uint32_t>(esp0, -12) = ctx.esi;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    uint32_t total = 0;
    if (node == pak + 0x36C || next == 0) return 0;
    at<uint32_t>(esp0, -16) = ctx.edi;
    const uint32_t entry = ctx.esp;
    const uint32_t saved[4] = {ctx.ebx, ctx.ebp, ctx.esi, ctx.edi};
    ctx.esp = esp0 - 16;
    for (;;) {
        ctx.ebx = next, ctx.ebp = total, ctx.esi = node;  // the game's registers at its calls
        if (at<uint32_t>(node, 0x78) == 0)
            at<uint32_t>(node, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, at<uint32_t>(node, 0x74)},
                                                                {&X86Context::ecx, title_global<uint32_t>(0x0095F638)}},
                                                   {at<uint32_t>(node, 0x74)});
        kernel::W32(esp0 - 24, 0x0028E079);  // the return address the game's call leaves there (below its argument)
        CallScratch(0x0028C870, {{&X86Context::ecx, at<uint32_t>(node, 0x78)}}, {});
        kernel::W32(esp0 - 20, 0x0028E084);  // the return address the game's call leaves there
        const float priority = ctx.xmm[0].f[0];
        if (!(priority == g(0x0083EAFC))) {  // lahf: all but equal (a NaN counts)
            ctx.edi = node + 0x54;
            total += CallScratch(0x0028D480, {{&X86Context::ecx, title_global<uint32_t>(0x0095F62C)}}, {});
            kernel::W32(esp0 - 20, 0x0028E09F);
        }
        node = next;
        next = at<uint32_t>(next, 0);
        if (next == 0) break;
    }
    ctx.esp = entry;
    ctx.ebx = saved[0], ctx.ebp = saved[1], ctx.esi = saved[2], ctx.edi = saved[3];
    return total;
}

// Pak_FindZoneToUnload: of the pak's zone records (list at +0x368, its head node +0x36c; the walk stops at a record
// with no next) the memory context (the record's +0x78, found by its id +0x74 with MemContext_FindById over
// 0x0095f638 the first time) of highest priority (Zone_UpdatePriority; 0 for a context with more than one
// reference, +0x2c), above 0; 0 when none. ecx the best priority's bits, edx and xmm0..xmm3 as the last priority leaves
// them
uint32_t Pak_FindZoneToUnload(X86Context& c, uint32_t pak) {
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    float best = 0.0f;
    uint32_t found = 0;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.ecx = 0;  // the pushed ecx slot holds the best priority, popped back into ecx
    if (node == pak + 0x36C || next == 0) return 0;
    do {
        if (at<uint32_t>(node, 0x78) == 0)
            at<uint32_t>(node, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, at<uint32_t>(node, 0x74)},
                                                                {&X86Context::ecx, title_global<uint32_t>(0x0095F638)}},
                                                   {at<uint32_t>(node, 0x74)});
        c.ecx = at<uint32_t>(node, 0x78);
        Zone_UpdatePriority(c, c.ecx);
        if (at<uint32_t>(c.ecx, 0x2C) > 1)
            for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
        if (c.xmm[0].f[0] > best) {
            best = c.xmm[0].f[0];
            found = c.ecx;
        }
        node = next;
        next = at<uint32_t>(next, 0);
    } while (next != 0);
    c.ecx = Bits(best);
    return found;
}
namespace {
constexpr uint32_t kHeapSetCurrent = 0x00042CA0;
constexpr uint32_t kHeapMallocTagged = 0x00042C50;  // (tag, size) from the current heap
constexpr uint32_t kHeapFreeIn = 0x00042710;        // (heap, block)

// MemContext_Alloc_r: size bytes (-1: 0x400) under a tag from the first of a memory context's heaps (count +0x8c,
// heaps +0x90) with room (each made current for the try), else from its children (count +0xc0, +0xc4) in turn; 0
// when none has room. The game counts its heaps in the size argument's slot
uint32_t MemContext_Alloc_r(X86Context& c, uint32_t mc, uint32_t tag, uint32_t size, uint32_t esp0) {
    const uint32_t ecx0 = c.ecx;
    if (size == 0xFFFFFFFFu) size = 0x400;
    const uint32_t counter = esp0 + 8;
    kernel::W32(counter, 0);
    uint32_t result = 0;
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(mc, 0x8C)); kernel::W32(counter, ++i)) {
        const uint32_t heap = at<uint32_t>(mc, 0x90 + i * 4);
        c.edx = at<uint32_t>(heap, 0x488);
        c.ecx = at<uint32_t>(heap, 0x484);
        if (c.edx + size >= c.ecx || c.ecx == c.edx) continue;
        c.esp = esp0 - 20;  // the game's frame, so the calls' stack sits where the game's does
        const uint32_t old = CallScratch(kHeapSetCurrent, {}, {heap});
        result = CallScratch(kHeapMallocTagged, {}, {tag, size});
        CallScratch(kHeapSetCurrent, {}, {old});
        c.esp = esp0;
        if (result != 0) {
            c.ecx = ecx0;
            return result;
        }
    }
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(mc, 0xC0)); i++) {
        c.edx = tag;
        c.esp = esp0 - 20;
        result = CallScratch(0x0028C0F0, {{&X86Context::ecx, at<uint32_t>(mc, 0xC4 + i * 4)}}, {tag, size});
        c.esp = esp0;
        if (result != 0) {
            c.ecx = ecx0;
            return result;
        }
    }
    c.ecx = ecx0;
    return 0;
}

// MemContext_Free_r: a block freed into the memory context's heap that holds it, else asked of each child in turn;
// al 1 when freed (or the block is 0), else 0
void MemContext_Free_r(X86Context& c, uint32_t mc, uint32_t block, uint32_t esp0) {
    if (block == 0) {
        c.eax = (c.eax & ~0xFFu) | 1;
        return;
    }
    c.ecx = 0;
    for (int32_t i = 0; i < int32_t(at<uint32_t>(mc, 0x8C)); i++) {
        const uint32_t heap = at<uint32_t>(mc, 0x90 + uint32_t(i) * 4);
        c.ecx = uint32_t(i), c.edx = mc + 0x90 + uint32_t(i) * 4;
        if (heap != 0 && block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) {
            c.eax = heap;
            c.esp = esp0 - 16;
            c.eax = CallScratch(kHeapFreeIn, {}, {heap, block});
            c.esp = esp0;
            c.eax = (c.eax & ~0xFFu) | 1;
            return;
        }
    }
    if (const int32_t heaps = int32_t(at<uint32_t>(mc, 0x8C)); heaps > 0) {
        c.ecx = uint32_t(heaps);
        c.edx = mc + 0x90 + uint32_t(heaps) * 4;
    }
    c.eax = at<uint32_t>(mc, 0xC0);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(mc, 0xC0)); i++) {
        c.esp = esp0 - 16;
        c.eax = CallScratch(0x0028BFC0, {{&X86Context::ecx, at<uint32_t>(mc, 0xC4 + uint32_t(i) * 4)}}, {block});
        c.esp = esp0;
        if ((c.eax & 0xFF) != 0) return;
        c.eax = at<uint32_t>(mc, 0xC0);
    }
    c.eax &= ~0xFFu;
}
}  // namespace

// Pak_FindNextZoneToLoad: the pak's (ebx) next zone to load from its search list (the pak's +0x18 list +0x10: count,
// addresses): of the zones with no slot, an empty slot or one in state 3, the one of the smallest priority (starting
// from 0x0082eed0; Zone_UpdatePriority); at an equal priority the new zone wins when it is its own first unloaded
// child and the best so far is not. When the best has a slot in state 0 it is the answer, else its first unloaded
// child, or itself when it has none; 0 when there is none. ecx the best (its frame slot popped), eax, edx and
// xmm0..xmm4 as the game leaves them
uint32_t Pak_FindNextZoneToLoad(X86Context& c, uint32_t pak) {
    auto list = [&]() { return at<uint32_t>(pak, 0x18) + 0x10; };
    LoadSs(c.xmm[4], title_global<uint32_t>(0x0082EED0));
    uint32_t best = 0;
    c.ecx = at<uint32_t>(list(), 0);
    if (!c.ecx) return 0;
    auto priority = [&](uint32_t zone) {
        c.ecx = zone;
        Zone_UpdatePriority(c, zone);
        return c.xmm[0].f[0];
    };
    for (uint32_t i = 0; i < c.ecx; c.ecx = at<uint32_t>(list(), 0)) {
        const uint32_t l = list();
        c.ecx = i < at<uint32_t>(l, 0) ? i : 0;
        const uint32_t zone = at<uint32_t>(at<uint32_t>(l, 4), c.ecx * 4);
        c.eax = at<uint32_t>(zone, 0x28);
        bool wanted = true;
        if (c.eax != 0xFFFFFFFFu) {
            c.eax = at<uint32_t>(pak, c.eax * 4 + 0x38);
            if (c.eax) {
                const bool loaded = at<uint32_t>(c.eax, 0xDC) == 3;
                c.eax = (c.eax & ~0xFFu) | uint32_t(loaded);
                wanted = loaded;
            }
        }
        if (wanted) {
            bool take = !best;
            if (!take) {
                const float p = priority(zone);
                const float b = c.xmm[4].f[0];
                if (b > p) {  // comiss: above
                    take = true;
                } else if ((Zone_UpdatePriority(c, c.ecx), c.xmm[0].f[0] == c.xmm[4].f[0])) {  // ucomiss: equal
                    c.eax = Zone_FindUnloadedChild(c, zone, pak);
                    if (c.eax == zone) {
                        c.eax = Zone_FindUnloadedChild(c, best, pak);
                        c.ecx = best;
                        take = c.eax != best;
                    }
                }
            }
            if (take) {
                priority(zone);
                c.xmm[4] = c.xmm[0];
                best = zone;
            }
        }
        c.eax = list();
        i++;
    }
    if (!best) {
        c.ecx = 0;
        return 0;
    }
    struct EcxBest {  // the frame slot of the best (pushed as ecx) popped back into ecx
        X86Context& c;
        uint32_t best;
        ~EcxBest() { c.ecx = best; }
    } pop{c, best};
    c.eax = at<uint32_t>(best, 0x28);
    if (c.eax != 0xFFFFFFFFu) {
        c.eax = at<uint32_t>(pak, c.eax * 4 + 0x38);
        if (c.eax) {
            c.edx = at<uint32_t>(c.eax, 0xDC);
            const bool idle = c.edx == 0;
            c.eax = (c.eax & ~0xFFu) | uint32_t(idle);
            if (idle) return best;
        }
    }
    const uint32_t child = Zone_FindUnloadedChild(c, best, pak);
    return child ? child : best;
}
}  // namespace

// the memory context in ecx; the tag and the size on the stack (removed by the function)
DECOMP_FUNC(0028C0F0) {
    ctx.eax = decomp::MemContext_Alloc_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the memory context in ecx, the block on the stack (removed by the function)
DECOMP_FUNC(0028BFC0) {
    decomp::MemContext_Free_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

using decomp::Arg;

// the pak in eax
DECOMP_FUNC(0028E040) {
    ctx.eax = decomp::Pak_CountActiveSlots(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Pak_FindZoneToUnload: the pak in eax
DECOMP_FUNC(0028E3E0) {
    ctx.eax = decomp::Pak_FindZoneToUnload(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// Pak_ReleaseCellMeshesForZone / Pak_LoadCellMeshesForZone: every search zone list of the pak (from +0x1cc, each
// list at +4 by its number, the next number at the list's +0x3c, -1 ends) walked, and for each zone (list +0x10
// count, +0x14 addresses) whose record (+0x24) has the zone id at +0x28, each of its cell meshes (+0x30 count, +0x34
// addresses) has its mesh (+0x20) passed to 0x240750 with the flag (1 release, 0 load). eax and ecx -1, edx
// the last list number (as it came when there was none)
void Pak_SetCellMeshesForZone(X86Context& c, uint32_t pak, uint32_t zone_id, uint32_t flag) {
    uint32_t cur = at<uint32_t>(pak, 0x1CC);
    c.eax = cur;
    if (cur == 0xFFFFFFFFu) {
        c.ecx = cur;
        return;
    }
    do {
        const uint32_t list = at<uint32_t>(pak, cur * 4 + 4);
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x10); i++) {
            const uint32_t zone = at<uint32_t>(at<uint32_t>(list, 0x14), (i < at<uint32_t>(list, 0x10) ? i : 0) * 4);
            if (at<uint32_t>(at<uint32_t>(zone, 0x24), 0x28) != zone_id) continue;
            for (uint32_t j = 0; j < at<uint32_t>(zone, 0x30); j++) {
                const uint32_t cell = at<uint32_t>(at<uint32_t>(zone, 0x34), (j < at<uint32_t>(zone, 0x30) ? j : 0) * 4);
                CallScratch(0x00240750, {}, {at<uint32_t>(cell, 0x20), flag});
            }
        }
        c.edx = cur;
        cur = at<uint32_t>(at<uint32_t>(pak, cur * 4 + 4), 0x3C);
    } while (cur != 0xFFFFFFFFu);
    c.eax = cur;
    c.ecx = cur;  // its frame slot (pushed as ecx) popped
}
void LoadBits_Progress(X86Context& c, uint32_t bits);

// Pak_UpdateLoadProgress: the pak's (edx) load progress passed to its callback (+0x35c, none: nothing): over its
// requests (from +0x368 linked by +0, the list's own head +0x36c meaning none; the last one is not counted), a request
// not in state 1 (+0xdc) counts its load bits (LoadBits_Progress of +0x54); one in state 1 reading (+0xe0 2 or 3)
// counts its file entry's items (the 24-byte entry +0x80 of +0x7c's +8: count +0xc, 28-byte items +0x10) flagged 4
// whose size (+0x18) is the stream memory's slot size (0x95f62c +0x14, 1) or half of it (one half). The total over
// the slot count (+0x10, unsigned, x87) times 1 - 0x8d9d3c - 0x8d9d40 is the callback's argument. The registers as the
// callback leaves them
void Pak_UpdateLoadProgress(X86Context& c, uint32_t pak, uint32_t entry) {
    const uint32_t callback = at<uint32_t>(pak, 0x35C);
    if (!callback) return;
    const uint32_t mem = title_global<uint32_t>(0x0095F62C);
    double slots = double(at<int32_t>(mem, 0x10));
    if (at<int32_t>(mem, 0x10) < 0) slots = X87(slots + double(g(0x0083EB2C)));
    const float total = float(slots);
    float sum = 0.0f;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.edx = pak + 0x36C;
    if (node == c.edx) next = 0, node = 0;
    while (next) {
        if (at<uint32_t>(node, 0xDC) != 1) {
            LoadBits_Progress(c, node + 0x54);
            sum = c.xmm[0].f[0] + sum;
            c.xmm[0].f[0] = sum;
        } else if (at<uint32_t>(node, 0xE0) == 2 || at<uint32_t>(node, 0xE0) == 3) {
            const uint32_t file_entry = at<uint32_t>(at<uint32_t>(node, 0x7C), 8) + at<uint32_t>(node, 0x80) * 24;
            const uint32_t count = at<uint16_t>(file_entry, 0xC);
            const uint32_t items = at<uint32_t>(file_entry, 0x10);
            const uint32_t grouped = count >= 4 ? ((count - 4) / 4 + 1) * 4 : 0;  // the game's unrolled part
            c.edx = 0;
            for (uint32_t i = 0; i < count; i++) {
                const uint32_t item = items + i * 0x1C;
                if (i == grouped && grouped) c.edx = grouped;
                if (!(at<uint8_t>(item, 0xC) & 4)) continue;
                const uint32_t size = at<uint32_t>(mem, 0x14);
                c.edx = at<uint32_t>(item, 0x18);
                if (c.edx == size) sum = sum + g(0x0083EB20);
                else if (c.edx == size >> 1) sum = sum + g(0x0083EB24);
            }
            if (grouped && grouped == count) c.edx = grouped;
            if (count >= 4) {
                for (int k = 1; k < 4; k++) c.xmm[1].u[k] = c.xmm[2].u[k] = 0;
                c.xmm[1].f[0] = g(0x0083EB24), c.xmm[2].f[0] = g(0x0083EB20);
            }
            c.xmm[0].f[0] = sum;
        }
        node = next;
        next = at<uint32_t>(node, 0);
    }
    c.eax = node, c.ecx = 0;
    float scale = g(0x0083EB20) - g(0x008D9D3C);
    scale = scale - g(0x008D9D40);
    const float part = c.xmm[0].f[0] / total;
    scale = scale * part;
    c.xmm[0].f[0] = part;
    c.xmm[1].f[0] = scale;
    c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    {
        const uint32_t saved = c.esp;
        c.esp = entry - 0x24;
        CallScratch(callback, {{&X86Context::ebx, mem}, {&X86Context::esi, callback}}, {Bits(scale)});
        c.esp = saved;
    }
}
}  // namespace

// the pak in ebx; the zone in eax
DECOMP_FUNC(0028E460) {
    ctx.eax = decomp::Pak_FindNextZoneToLoad(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the pak and the zone id on the stack, removed by the function
DECOMP_FUNC(00290FE0) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}
DECOMP_FUNC(00291090) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

// the pak in edx
DECOMP_FUNC(0028E180) {
    decomp::Pak_UpdateLoadProgress(ctx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ---- from stream_misc.cpp ----
// The streaming system's smaller pieces: loaders of a zone's sprite groups, skeletons, animations, meshes, textures
// and fonts (each made in its zone), anim trees, decal groups, tree nodes and path data relocated, model parts
// resolved, a zone's records relocated and turned back into offsets, a stream memory context's free blocks, a fixed
// string's base name, a sound bank slot's copy, and zone ids given by name.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {


// Pak_AssignZoneIdsByName: for each name of the zone manager's list (+0x368, ended at +0x36c; walked while a node
// has a next one: its id +0x74, its name +8), every zone (the vector at +0x10 of the manager's +0x18 record) whose
// name (+8) holds it gets that id (+0x28) and its use count (+0x2c) made 1 when it was 0
void Pak_AssignZoneIdsByName(uint32_t mgr, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t node = at<uint32_t>(mgr, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    if (node == mgr + 0x36C) next = 0, node = 0;
    ctx.ecx = next;
    ctx.edx = mgr + 0x36C;
    ctx.eax = node;
    at<uint32_t>(entry - 4, 0) = next;
    if (!next) return;
    GameEsp game(entry - 0x14);
    for (;;) {
        const uint32_t id = at<uint32_t>(node, 0x74);
        const uint32_t name = node + 8;
        for (uint32_t i = 0; i < at<uint32_t>(at<uint32_t>(mgr, 0x18), 0x10); i++) {
            const uint32_t vec = at<uint32_t>(mgr, 0x18);
            const uint32_t zone = at<uint32_t>(at<uint32_t>(vec, 0x14), (i < at<uint32_t>(vec, 0x10) ? i : 0) * 4);
            if (!CallScratch(0x001EFB10, {{&X86Context::eax, at<uint32_t>(zone, 8)}, {&X86Context::ecx, zone},
                                          {&X86Context::ebx, id}, {&X86Context::ebp, name}, {&X86Context::esi, i}},
                             {at<uint32_t>(zone, 8), name}))
                continue;
            at<uint32_t>(zone, 0x28) = id;
            // edx as the game leaves it (the next strstr only writes its low bytes): the old use count, or the
            // vector's data when that count was 0
            ctx.edx = at<uint32_t>(zone, 0x2C);
            if (!ctx.edx) {
                ctx.edx = at<uint32_t>(vec, 0x14);
                at<uint32_t>(zone, 0x2C) += 1;
            }
        }
        const uint32_t vec = at<uint32_t>(mgr, 0x18);
        ctx.ecx = at<uint32_t>(vec, 0x10);
        ctx.eax = vec + 0x10;
        node = at<uint32_t>(entry - 4, 0);
        next = at<uint32_t>(node, 0);
        at<uint32_t>(entry - 4, 0) = next;
        ctx.eax = node, ctx.ecx = next;
        if (!next) return;
    }
}
}  // namespace

// the zone manager in edi
DECOMP_FUNC(0028CB00) {
    decomp::Pak_AssignZoneIdsByName(ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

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

// FS_TouchFile_f (002A2440): console command (exactly one argument) that sets 0x00940280 and opens and closes the
// named file: Q3's FS_TouchFile_f.
void FS_TouchFile_f(X86Context& c) {
    Push(c, c.ecx);
    if (R32(0x934248u) != 0x2u) goto loc_002A247D;
    c.ecx = R32(0x92DF94u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x002A2469);
    c.eax = R32(c.esp + 0x10u);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) goto loc_002A247D;
    Push(c, c.eax);
    CallAt(c, 0x00297D70, 0x002A247A);
    c.esp = c.esp + 0x4u;
loc_002A247D:
    c.ecx = Pop(c);
    return Ret(c);
}

// EntNotifyCallbacks_Init (002ADFE0): (EAX = table): zeroes the 0x3c-byte entity notify-callback table; returns
// it.
void EntNotifyCallbacks_Init(X86Context& c) {
    c.edx = 0u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    c.ecx = c.eax + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.ecx + 0x8u, c.edx);
    W32(c.ecx + 0xCu, c.edx);
    c.ecx = c.ecx + 0x8u;
    W32(c.eax + 0x38u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x14u, c.edx);
    W32(c.eax + 0x1Cu, c.edx);
    W32(c.eax + 0x24u, c.edx);
    W32(c.eax + 0x2Cu, c.edx);
    W32(c.eax + 0x34u, c.edx);
    return Ret(c);
}

// Spg_GetRandomVariant (002AE1B0): (the callback SpgManager_Construct stores at 0x00909940): the first string of
// Spg_FindRandomVariant(rm_spg, key).
void Spg_GetRandomVariant(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.edx = R32(0x95F564u);
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    Push(c, c.eax);
    c.ebx = c.esp + 0x8u;
    CallAt(c, 0x002AE080, 0x002AE1C8);
    c.eax = R32(c.esp + 0x4u);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// FS_LoadFile (002CA590): (path in ECX, optional length out in ESI): FS_ReadFile's buffer, null when the file is
// empty or missing (*length = 0 then).
void FS_LoadFile(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.esi != 0) {
        W32(c.esi, c.edi);
    }
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x002A1FD0, 0x002CA5A5);
    c.ecx = c.eax;
    c.esp = c.esp + 0x8u;
    if (int32_t(c.ecx) > 0) {
        ua = c.esi;
        c.eax = R32(c.esp + 0x4u);
        if (ua == 0) goto loc_002CA5BD;
        W32(c.esi, c.ecx);
        c.edi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = c.edi;
loc_002CA5BD:
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A2440) { decomp::FS_TouchFile_f(ctx); }
DECOMP_FUNC(002ADFE0) { decomp::EntNotifyCallbacks_Init(ctx); }
DECOMP_FUNC(002AE1B0) { decomp::Spg_GetRandomVariant(ctx); }
DECOMP_FUNC(002CA590) { decomp::FS_LoadFile(ctx); }
